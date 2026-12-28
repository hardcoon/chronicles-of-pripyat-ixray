#pragma once

// COP_ENGINE_PATCH: COP-ENG-339
#include <cstdint>
#include <cstring>

namespace PFOnline
{
// Owned by the current ALife registry, never serialized. Admission and removal
// run on the game thread. No pointers to entities survive a frame.
class Queue
{
public:
	static constexpr unsigned capacity = 24;
	using Id = std::uint16_t;
	using Frame = std::uint32_t;

	bool empty() const { return count == 0; }

	void cancel(Id id)
	{
		for (unsigned i = 0; i < count; ++i)
		{
			if (ids[i] == id)
			{
				erase(i);
				return;
			}
		}
	}

	// False means use the native path now, including overflow. A repeat visit
	// cannot move a waiting ID to the back or steal the next frame's slot.
	bool defer(Id id, Frame frame)
	{
		if (empty() && available(frame))
		{
			consume(frame);
			return false;
		}
		for (unsigned i = 0; i < count; ++i)
			if (ids[i] == id)
				return true;
		if (count == capacity)
			return false;
		ids[count++] = id;
		return true;
	}

	template <typename Valid>
	bool take(Frame frame, Valid valid)
	{
		if (!available(frame))
			return false;
		while (!empty())
		{
			const Id id = ids[0];
			erase(0);
			if (valid(id))
			{
				consume(frame);
				return true;
			}
		}
		return false;
	}

private:
	void erase(unsigned index)
	{
		--count;
		for (; index < count; ++index)
			ids[index] = ids[index + 1];
	}

	bool available(Frame frame) const { return !started || lastFrame != frame; }
	void consume(Frame frame)
	{
		started = true;
		lastFrame = frame;
	}

	Id ids[capacity]{};
	unsigned count = 0;
	Frame lastFrame = 0;
	bool started = false;
};

// Only the ambient templates. E.g. simulation_stalker_for_a1 has a quest
// target and intentionally fails this test even though its members are generic.
inline bool ambient_squad(const char* section)
{
	if (!section)
		return false;
	static const char* const names[] = {
		"simulation_stalker", "simulation_bandit", "simulation_duty", "simulation_freedom",
		"simulation_killer", "simulation_monolith_squad", "simulation_dog", "simulation_boar",
		"simulation_flesh", "simulation_pseudodog", "simulation_mix_dogs", "simulation_mix_boar_flesh",
		"simulation_bloodsucker", "simulation_snork", "simulation_tushkano"
	};
	for (const char* name : names)
		if (std::strcmp(section, name) == 0)
			return true;

	const char* rank = std::strstr(section, "_sim_squad_");
	if (!rank)
		return false;
	const char* suffix = rank + 11;
	if (std::strcmp(suffix, "novice") && std::strcmp(suffix, "advanced") && std::strcmp(suffix, "veteran"))
		return false;
	const auto length = rank - section;
	static const char* const factions[] = { "stalker", "bandit", "duty", "freedom", "merc", "monolith" };
	for (const char* faction : factions)
		if (std::strlen(faction) == static_cast<std::size_t>(length) && std::strncmp(faction, section, length) == 0)
			return true;
	return false;
}

inline bool ambient_member(const char* section)
{
	if (!section)
		return false;
	static const char* const people[] = { "sim_default_stalker_", "sim_default_bandit_", "sim_default_duty_",
		"sim_default_freedom_", "sim_default_killer_", "sim_default_monolith_" };
	for (const char* base : people)
	{
		const auto length = std::strlen(base);
		if (std::strncmp(section, base, length) == 0)
			return section[length] >= '0' && section[length] <= '4' && !section[length + 1];
	}
	static const char* const mutants[] = { "dog_weak", "dog_normal", "dog_strong", "boar_normal", "boar_strong",
		"flesh_normal", "flesh_strong", "pseudodog_normal", "bloodsucker_weak", "bloodsucker_normal",
		"bloodsucker_strong", "snork_weak", "snork_normal", "snork_strong", "tushkano_normal" };
	for (const char* name : mutants)
		if (std::strcmp(section, name) == 0)
			return true;
	return false;
}
}
