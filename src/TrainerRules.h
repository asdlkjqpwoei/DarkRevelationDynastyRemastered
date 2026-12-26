#pragma once
#include <array>
#include <vector>

struct CombatSpeeds
{
	static constexpr int MaximumBonus = 300;
	int Attack = 0;
	int Movement = 0;
	int Cast = 0;
	bool operator==(const CombatSpeeds&) const = default;
};

// Table rows use the same indices as the loaded game resources.
struct HeroBase
{
	std::array<int, 4> Attributes{};
	// Health, mana, attack, defense, critical chance and evasion. -1 keeps the formula.
	std::array<int, 6> Overrides{-1, -1, -1, -1, -1, -1};
	bool operator==(const HeroBase&) const = default;
};

struct EquipmentBase
{
	int Power = 0;
	int Level = 1;
	int Price = 0;
	bool operator==(const EquipmentBase&) const = default;
};

struct SkillBase
{
	int Level = 1;
	int Cost = 0;
	int Growth = 0;
	bool operator==(const SkillBase&) const = default;
};

using EffectCurve = std::array<int, 23>;

struct TrainerRules
{
	std::vector<HeroBase> Heroes;
	std::vector<EquipmentBase> Items;
	std::vector<SkillBase> Skills;
	std::vector<EffectCurve> Effects;
	bool operator==(const TrainerRules&) const = default;
};
