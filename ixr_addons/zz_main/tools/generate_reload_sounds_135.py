"""Build x1.35 reload sound copies referenced by the field-upgrade config.

This is an offline asset generator. The game itself has no Python dependency.
Audio is shortened by resampling while keeping the original sample rate, so
duration and pitch both follow the accelerated weapon animation.
"""

from __future__ import annotations

import json
import struct
from pathlib import Path

import numpy as np
import soundfile as sf


TOOLS_DIR = Path(__file__).resolve().parent
ADDON_DIR = TOOLS_DIR.parent
ROOT = ADDON_DIR.parents[1]
MANIFEST = TOOLS_DIR / "reload_sound_135_manifest.json"
OUTPUT_ROOT = ADDON_DIR / "sounds"


def sound_roots() -> list[Path]:
    # The sound references are taken from STCoP weapon configs, so its sound
    # layer is the authoritative first source. Remaining layers are fallbacks.
    preferred = ROOT / "ixr_addons" / "ixray-stcop-wp-3.7-based-r1.0" / "sounds"
    roots = [preferred]
    for addon in sorted((ROOT / "ixr_addons").iterdir()):
        candidate = addon / "sounds"
        if candidate.is_dir() and candidate not in roots and addon != ADDON_DIR:
            roots.append(candidate)
    gamedata = ROOT / "gamedata" / "sounds"
    if gamedata.is_dir():
        roots.append(gamedata)
    return roots


def index_sounds(roots: list[Path]) -> dict[str, Path]:
    result: dict[str, Path] = {}
    for root in reversed(roots):
        for item in root.rglob("*.ogg"):
            relative = item.relative_to(root).with_suffix("")
            result[str(relative).replace("/", "\\").lower()] = item
    return result


def accelerated_samples(data: np.ndarray, speed: float) -> np.ndarray:
    source_frames = data.shape[0]
    target_frames = max(1, round(source_frames / speed))
    if source_frames <= 1:
        return data.copy()
    source_position = np.arange(target_frames, dtype=np.float64) * speed
    source_position = np.minimum(source_position, source_frames - 1)
    left = np.floor(source_position).astype(np.int64)
    right = np.minimum(left + 1, source_frames - 1)
    mix = (source_position - left).astype(np.float32)
    if data.ndim == 2:
        mix = mix[:, None]
    return data[left] * (1.0 - mix) + data[right] * mix


def ogg_crc(data: bytes) -> int:
    """Return the non-reflected CRC used by Ogg page headers."""
    value = 0
    for byte in data:
        value ^= byte << 24
        for _ in range(8):
            value = ((value << 1) ^ (0x04C11DB7 if value & 0x80000000 else 0)) & 0xFFFFFFFF
    return value


def read_ogg_page(data: bytes, offset: int) -> tuple[bytearray, list[int], bytes, int]:
    if data[offset:offset + 4] != b"OggS":
        raise ValueError(f"Invalid Ogg page at byte {offset}")
    segment_count = data[offset + 26]
    segments = list(data[offset + 27:offset + 27 + segment_count])
    page_length = 27 + segment_count + sum(segments)
    header = bytearray(data[offset:offset + 27])
    payload = data[offset + 27 + segment_count:offset + page_length]
    return header, segments, payload, offset + page_length


def leading_packet(segments: list[int], payload: bytes) -> tuple[list[int], bytes, list[int], bytes]:
    packet_segments: list[int] = []
    packet_size = 0
    for segment in segments:
        packet_segments.append(segment)
        packet_size += segment
        if segment < 255:
            break
    else:
        raise ValueError("Vorbis comment packet crosses an Ogg page")
    count = len(packet_segments)
    return packet_segments, payload[:packet_size], segments[count:], payload[packet_size:]


def copy_xray_ogg_comment(source: Path, destination: Path) -> None:
    """Copy STALKER's binary sound-range comment into the resampled Ogg.

    The X-Ray metadata is intentionally not valid UTF-8, so tag libraries lose
    bytes while decoding it. Both encoders place the complete comment packet at
    the start of page two; replace that packet directly and recalculate CRC.
    """
    source_data = source.read_bytes()
    destination_data = destination.read_bytes()
    _, _, _, source_page_two = read_ogg_page(source_data, 0)
    _, _, _, destination_page_two = read_ogg_page(destination_data, 0)
    _, source_segments, source_payload, _ = read_ogg_page(source_data, source_page_two)
    destination_header, destination_segments, destination_payload, destination_after = read_ogg_page(
        destination_data, destination_page_two
    )
    source_comment_segments, source_comment, _, _ = leading_packet(source_segments, source_payload)
    _, destination_comment, remaining_segments, remaining_payload = leading_packet(
        destination_segments, destination_payload
    )
    if not source_comment.startswith(b"\x03vorbis") or not destination_comment.startswith(b"\x03vorbis"):
        raise ValueError(f"Vorbis comment is not the first packet on page two: {source}")

    new_segments = source_comment_segments + remaining_segments
    if len(new_segments) > 255:
        raise ValueError(f"Too many Ogg lacing segments after comment copy: {destination}")
    destination_header[22:26] = b"\0\0\0\0"
    destination_header[26] = len(new_segments)
    page = bytes(destination_header) + bytes(new_segments) + source_comment + remaining_payload
    checksum = ogg_crc(page)
    page = page[:22] + struct.pack("<I", checksum) + page[26:]
    destination.write_bytes(
        destination_data[:destination_page_two] + page + destination_data[destination_after:]
    )


def main() -> None:
    manifest = json.loads(MANIFEST.read_text(encoding="utf-8"))
    speed = float(manifest["speed"])
    sources = index_sounds(sound_roots())
    missing: list[str] = []
    written = 0
    max_ratio_error = 0.0

    for entry in manifest["files"]:
        source_key = str(Path(entry["source"])).replace("/", "\\").lower()
        source = sources.get(source_key)
        if source is None:
            missing.append(entry["source"])
            continue

        destination = OUTPUT_ROOT / Path(entry["output"].replace("\\", "/")).with_suffix(".ogg")
        data, sample_rate = sf.read(source, dtype="float32", always_2d=False)
        result = accelerated_samples(data, speed)
        destination.parent.mkdir(parents=True, exist_ok=True)
        sf.write(destination, result, sample_rate, format="OGG", subtype="VORBIS")
        copy_xray_ogg_comment(source, destination)

        source_duration = len(data) / sample_rate
        result_duration = len(result) / sample_rate
        max_ratio_error = max(max_ratio_error, abs(source_duration / result_duration - speed))
        written += 1

    if missing:
        raise FileNotFoundError("Missing reload sounds:\n" + "\n".join(sorted(set(missing))))

    print(
        f"Generated {written} accelerated reload sounds at x{speed:g}; "
        f"maximum duration-ratio error {max_ratio_error:.6f}"
    )


if __name__ == "__main__":
    main()
