#pragma once
#include "Engine.h"

struct BattleEdit
{
	int Gold = 0;
	int Health = 0;
	int Mana = 0;
	std::array<int, 3> Counts{};
	bool Revive = false;
	CombatSpeeds Speeds;
};

struct CatalogItem
{
	Wide Name;
	int Definition = -1;
	int Special = -1;
	int Consumable = -1;
};

struct ModifierEdit
{
	int Type = -1;
	int Value = 0;
	bool operator==(const ModifierEdit&) const = default;
};

struct GearEdit
{
	Wide Name;
	int Location = -1;
	int Definition = -1;
	int Quality = 0;
	int Special = -1;
	int Power = 0;
	int Upgrade = 0;
	int Total = 0;
	std::array<ModifierEdit, 9> Modifiers{};
};

struct SkillEdit
{
	Wide Name;
	Wide Description;
	int Index = -1;
	int Rank = 0;
	int Effective = 0;
	int Level = 1;
	SkillBase Base;
	std::array<int, 2> Channels{-1, -1};
	std::array<int, 2> Values{};
};

class OfflineEditor
{
	public:
		void Begin(Engine& Runtime);
		void End();

		inline const std::vector<Wide>& Affixes() const { return ModifierNames; }

		bool Available() const;
		BattleEdit Battle() const;
		BattleEdit BattleLimits() const;

		inline const std::vector<CatalogItem>& Catalog() const { return Items; }

		EquipmentBase Equipment(int Definition) const;
		HeroBase HeroValues() const;
		Wide Identity() const;
		std::vector<GearEdit> Inventory() const;
		SkillEdit Skill(int Index, int Level = 0) const;
		Wide Totals() const;

		bool ApplyBattle(const BattleEdit& Edit);
		bool ApplyEquipment(int Definition, const EquipmentBase& Edit, bool Reset);
		bool ApplyGear(const GearEdit& Edit);
		bool ApplyHero(const HeroBase& Edit, bool Reset);
		bool ApplySkill(const SkillEdit& Edit, bool Reset);
		bool Give(int Index, int Count, int& Location);

	protected:
		static GameValue CurrentHero(Engine& Runtime);
		GameValue GearAt(int Location) const;
		GameValue Table(int Field) const;

		void BuildCatalog();
		void Recalculate() const;
		bool ValidQuality(const GearEdit& Edit) const;

	private:
		Engine* Session = nullptr;
		GameValue Hero = 0;
		int Profession = -1;
		std::vector<CatalogItem> Items;
		std::vector<Wide> ModifierNames;
};
