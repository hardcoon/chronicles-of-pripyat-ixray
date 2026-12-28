// COP_ENGINE_PATCH: COP-ENG-328. See StaticMask.h. Immutable sidecar data,
// no edits to level buffers, CFORM, the serialized tree or game saves.
#include "StaticMask.h"
#include "../stream_reader.h"
#include <atomic>

namespace StaticMask
{
	namespace
	{
		// COP_ENGINE_PATCH: COP-ENG-333. The worker barrier protects model life.
		// Publish mask (low word) and revision (high) together, so even A-B-A
		// during a CDB query invalidates its result before reuse.
		std::atomic<u64> nextModel{0};
		struct State
		{
			const CDB::MODEL* owner = nullptr;
			xr_vector<Face> faces;
			xr_vector<Part> parts;
			xr_vector<xr_string> names;
			u64 model = 0;
			std::atomic<u64> selection{0};
			u32 defaults = 0;
			bool ready = false;
		};
		// Loading completes before the first scene traversal. Destruction follows
		// the same worker barrier as the static model. No per-query allocations.
		std::atomic<State*> levelState{nullptr};
		std::atomic<const CDB::MODEL*> bound{nullptr};

		u32 fingerprint(const void* ptr, size_t size)
		{
			auto* data = static_cast<const u8*>(ptr);
			u32 h = 2166136261u;
			while (size--) h = (h ^ *data++) * 16777619u;
			return h;
		}

		// Size checks precede every read, including skipped map variants.
		bool decode(State& s, IReader& input, CStreamReader& geom, u32 cformCRC, u32 levelCRC)
		{
			if (input.length() < 12 || input.length() > 8 * 1024 * 1024 || input.r_u32() != 0x314d4650) return false;
			const u32 check = input.r_u32();
			if (fingerprint(input.pointer(), input.elapsed()) != check) return false;
			const u32 variants = input.r_u32();
			if (!variants || variants > 16) return false;
			bool found = false;
			for (u32 v = 0; v < variants; ++v)
			{
				if (input.elapsed() < 20) return false;
				const u32 c0 = input.r_u32(), l0 = input.r_u32(), c1 = input.r_u32(), l1 = input.r_u32();
				const u32 bytes = input.r_u32();
				if (bytes < 4 || bytes > input.elapsed()) return false;
				if (!((c0 == cformCRC && l0 == levelCRC) || (c1 == cformCRC && l1 == levelCRC)))
				{
					input.advance(bytes);
					continue;
				}
				if (found) return false;
				found = true;
				const auto end = input.tell() + bytes;
				const u32 groups = input.r_u32();
				if (!groups || groups > 32) return false;
				for (u32 g = 0; g < groups; ++g)
				{
					if (input.elapsed() < 44) return false;
					char name[32];
					input.r(name, sizeof(name));
					if (!name[0] || name[31]) return false;
					for (const auto& old : s.names) if (old == name) return false;
					s.names.emplace_back(name);
					const u32 bit = 1u << g;
					const u32 enabled = input.r_u32(), nf = input.r_u32(), np = input.r_u32();
					if (enabled > 1 || !nf || s.faces.size() + nf > 262144 ||
						!np || s.parts.size() + np > 512 || nf * 4 > input.elapsed()) return false;
					if (enabled) s.defaults |= bit;
					for (u32 i = 0; i < nf; ++i)
					{
						const u32 id = input.r_u32();
						if (id >= u32(s.owner->get_tris_count())) return false;
						s.faces.push_back({id, bit});
					}
					for (u32 i = 0; i < np; ++i)
					{
						if (input.elapsed() < 60) return false;
						s.parts.emplace_back();
						Part& p = s.parts.back();
						p.id = input.r_u32();
						p.bit = bit;
						input.r(p.container, sizeof(p.container));
						const u32 vo = input.r_u32(), vs = input.r_u32(), vh = input.r_u32();
						const u32 io = input.r_u32(), ih = input.r_u32(), base = input.r_u32();
						const u32 n = input.r_u32(), cut = input.r_u32();
						if (!n || n > 65536 || !cut || cut > n || cut * 4 > input.elapsed() ||
							!vs || vs > 8 * 1024 * 1024 || u64(vo) + vs > u64(geom.length()) ||
							u64(io) + n * 6 > u64(geom.length()) || u64(base) + n * 3 > p.container[5] ||
							!p.container[2] || p.container[2] > 65536) return false;
						xr_vector<u8> vb(vs);
						geom.seek(vo);
						geom.r(vb.data(), vs);
						if (fingerprint(vb.data(), vs) != vh) return false;
						xr_vector<u16> ib(n * 3);
						geom.seek(io);
						geom.r(ib.data(), n * 6);
						if (fingerprint(ib.data(), n * 6) != ih) return false;
						// Only references into this original vertex window are accepted.
						for (u16 index : ib) if (index >= p.container[2]) return false;
						u32 start = 0;
						for (u32 k = 0; k < cut; ++k)
						{
							const u32 tri = input.r_u32();
							if (tri < start || tri >= n) return false;
							p.kept.insert(p.kept.end(), ib.begin() + start * 3, ib.begin() + tri * 3);
							start = tri + 1;
						}
						p.kept.insert(p.kept.end(), ib.begin() + start * 3, ib.end());
					}
				}
				if (input.tell() != end) return false;
			}
			if (!found || input.elapsed() != 0) return false;
			auto byId = [](const auto& a, const auto& b) { return a.id < b.id; };
			auto sameId = [](const auto& a, const auto& b) { return a.id == b.id; };
			std::sort(s.faces.begin(), s.faces.end(), byId);
			std::sort(s.parts.begin(), s.parts.end(), byId);
			return std::adjacent_find(s.faces.begin(), s.faces.end(), sameId) == s.faces.end() &&
				std::adjacent_find(s.parts.begin(), s.parts.end(), sameId) == s.parts.end();
		}
		u32 named(State* s, LPCSTR name)
		{
			if (s && s->ready && name)
				for (u32 i = 0; i < s->names.size(); ++i)
					if (s->names[i] == name) return 1u << i;
			return 0;
		}
	}

	void prepare(const CDB::MODEL* owner, u32 cformCRC)
	{
		if (levelState.load() || !FS.exist("$level$", "level.pfmask")) return;
		IReader* file = FS.r_open("$level$", "level.pfmask");
		IReader* level = FS.r_open("$level$", "level");
		CStreamReader* geom = FS.rs_open("$level$", "level.geom");
		auto* s = new State;
		s->owner = owner;
		const bool ok = file && level && geom && decode(*s, *file, *geom, cformCRC, crc32(level->pointer(), level->length()));
		if (file) FS.r_close(file);
		if (level) FS.r_close(level);
		if (geom) FS.r_close(geom);
		if (ok)
		{
			s->model = ++nextModel;
			levelState.store(s);
			bound.store(owner);
		}
		else
		{
			Msg("! [static masks] incompatible map or invalid selection, original geometry retained");
			xr_delete(s);
		}
	}
	void release(const CDB::MODEL* owner)
	{
		if (bound.load() != owner) return;
		bound.store(nullptr);
		auto* s = levelState.exchange(nullptr);
		xr_delete(s);
	}
	Part* part(u32 visualId)
	{
		auto* s = levelState.load(std::memory_order_acquire);
		if (!s || visualId > s->parts.back().id || visualId < s->parts.front().id) return nullptr;
		auto it = std::lower_bound(s->parts.begin(), s->parts.end(), visualId,
			[](const Part& p, u32 key) { return p.id < key; });
		return it != s->parts.end() && it->id == visualId ? &*it : nullptr;
	}
	void finish()
	{
		auto* s = levelState.load();
		if (!s || s->ready) return;
		for (const auto& p : s->parts)
			if (!p.linked)
			{
				Msg("! [static masks] missing visual %u, original geometry retained", p.id);
				return;
			}
		s->ready = true;
		s->selection.store((u64(1) << 32) | s->defaults);
		Msg("* [static masks] ready: %u groups, %u visuals, %u faces, enabled=%u",
			u32(s->names.size()), u32(s->parts.size()), u32(s->faces.size()), s->defaults);
	}
	Query query(const CDB::MODEL* owner)
	{
		if (bound.load(std::memory_order_acquire) != owner) return {};
		const auto* s = levelState.load(std::memory_order_acquire);
		if (!s) return {};
		return {s->faces.data(), u32(s->faces.size()), u32(s->selection.load(std::memory_order_acquire))};
	}
	RayStamp ray_stamp(const CDB::MODEL* owner)
	{
		if (bound.load(std::memory_order_acquire) != owner) return {};
		const auto* s = levelState.load(std::memory_order_acquire);
		if (!s) return {};
		return {s->model, s->selection.load(std::memory_order_acquire)};
	}
	u32 revision(const CDB::MODEL* owner)
	{
		const auto* s = levelState.load(std::memory_order_acquire);
		return s && bound.load() == owner ? u32(s->selection.load() >> 32) : 0;
	}
	bool active(u32 bit)
	{
		const auto* s = levelState.load(std::memory_order_acquire);
		return s && (s->selection.load() & bit);
	}
	bool hidden(LPCSTR name)
	{
		auto* s = levelState.load();
		const u32 bit = named(s, name);
		return bit && (s->selection.load() & bit);
	}
	bool set(LPCSTR name, bool enabled)
	{
		auto* s = levelState.load();
		const u32 bit = named(s, name);
		if (!bit) return false;
		u64 before = s->selection.load();
		while (bool(before & bit) != enabled)
		{
			const u64 after = (before ^ bit) + (u64(1) << 32);
			if (s->selection.compare_exchange_weak(before, after)) break;
		}
		return true;
	}
}
