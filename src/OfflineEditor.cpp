#include "OfflineEditor.h"
#include "Behavior.h"
#include <format>

void OfflineEditor::Begin(Engine& Runtime)
{
	End();
	Session = &Runtime;
	Hero = CurrentHero(Runtime);

	if (!Hero)
	{
		return;
	}

	Profession = int(SaveGameLogic::CurrentClass(Runtime));
	BuildCatalog();
}

void OfflineEditor::End()
{
	Session = nullptr;
	Hero = 0;
	Profession = -1;
	Items.clear();
	ModifierNames.clear();
}

bool OfflineEditor::Available() const
{
	return Session && Hero && CurrentHero(*Session) == Hero && SaveGameLogic::CurrentClass(*Session) == Profession;
}

BattleEdit OfflineEditor::Battle() const
{
	Engine& Runtime = *Session;
	BattleEdit Edit;
	Edit.Gold = int(SaveGameLogic::Gold(Runtime));
	Edit.Health = int(HeroStatsLogic::GetHealth(Runtime, Hero));
	Edit.Mana = int(HeroStatsLogic::ManaUnits(Runtime, Hero));

	for (size_t Index = 0; Index < Edit.Counts.size(); ++Index)
	{
		Edit.Counts[Index] = int(SaveGameLogic::ItemCount(Runtime, Index));
	}

	Edit.Revive = Runtime.AutoRevive();
	Edit.Speeds = Runtime.Speeds;
	return Edit;
}

BattleEdit OfflineEditor::BattleLimits() const
{
	Engine& Runtime = *Session;
	BattleEdit Limits;
	Limits.Gold = INT32_MAX;
	Limits.Health = int(HeroStatsLogic::GetMaxHealth(Runtime, Hero));
	Limits.Mana = int(HeroStatsLogic::MaxManaUnits(Runtime, Hero));
	const GameValue Counts = Runtime.Static(Kind::Consumable, Shared::ConsumableSelectionOrder);

	for (size_t Index = 0; Index < Limits.Counts.size(); ++Index)
	{
		Limits.Counts[Index] = int(Runtime.At(Counts, Index));
	}

	return Limits;
}

EquipmentBase OfflineEditor::Equipment(int Definition) const
{
	return Session->CurrentRules.Items.at(Definition);
}

HeroBase OfflineEditor::HeroValues() const
{
	return Session->CurrentRules.Heroes.at(Profession);
}

Wide OfflineEditor::Identity() const
{
	if (!Available())
	{
		return DesktopMessages::EditorUnavailable;
	}

	return std::format(L"{}  ·  Lv.{}     生命 {}/{}     魔法 {}/{}",
		Session->ToString(Session->At(Table(FieldId::GameTextClassNames), Profession)),
		SaveGameLogic::CurrentLevel(*Session),
		HeroStatsLogic::GetHealth(*Session, Hero),
		HeroStatsLogic::GetMaxHealth(*Session, Hero),
		HeroStatsLogic::ManaUnits(*Session, Hero),
		HeroStatsLogic::MaxManaUnits(*Session, Hero));
}

std::vector<GearEdit> OfflineEditor::Inventory() const
{
	Engine& Runtime = *Session;
	std::vector<GearEdit> Gear;
	const GameValue Worn = SaveGameLogic::EquippedItems(Runtime);
	const GameValue Slots = Runtime.Field(SaveGameLogic::ActiveInventory(Runtime), FieldId::InventoryItems);
	const int Count = int(Runtime.Length(Worn));

	for (int Index = 0; Index < Count + Runtime.Length(Slots); ++Index)
	{
		const GameValue Item = GearAt(Index);

		if (!Item || ItemLogic::IsEmpty(Runtime, Item))
		{
			continue;
		}

		GearEdit Edit;
		Edit.Name = std::format(L"{} {:02}   {}",
			Index < Count ? L"身上" : L"背包",
			Index < Count ? Index + 1 : Index - Count + 1,
			Runtime.ToString(EquipmentLogic::DisplayName(Runtime, Item)));
		Edit.Location = Index;
		Edit.Definition = int(ItemLogic::GetDefinitionIndex(Runtime, Item));
		Edit.Quality = int(Runtime.Field(Item, FieldId::EquipmentQuality));
		Edit.Special = Edit.Quality == 4 ? int(Runtime.Field(Item, FieldId::EquipmentSpecialIndex)) : -1;
		Edit.Power = int(ItemLogic::GetQuantity(Runtime, Item));
		Edit.Upgrade = int(Runtime.Field(Item, FieldId::EquipmentUpgradeLevel));
		Edit.Total = int(EquipmentLogic::MainStat(Runtime, Item));

		for (int Row = 0; Row < EquipmentLogic::ModifierCount(Runtime, Item) && Row < int(Edit.Modifiers.size()); ++Row)
		{
			const GameValue Modifier = EquipmentLogic::ModifierAt(Runtime, Item, Row);

			if (Modifier)
			{
				Edit.Modifiers[Row] = {int(Runtime.Field(Modifier, FieldId::ObjectListModifierType)),
					int(Runtime.Field(Modifier, FieldId::ObjectListModifierValue))};
			}
		}

		Gear.push_back(Edit);
	}

	return Gear;
}

SkillEdit OfflineEditor::Skill(int Index, int Level) const
{
	Engine& Runtime = *Session;
	const GameValue Entry = HeroStatsLogic::GetSkillAt(Runtime, Hero, Index);
	const int Id = int(SkillDefinitionLogic::DefinitionIndex(Runtime, Entry));
	SkillEdit Edit;
	Edit.Index = Index;
	Edit.Name = Runtime.ToString(Runtime.At(Table(FieldId::GameTextSkillDisplayNames), Id));
	Edit.Rank = int(SkillDefinitionLogic::Level(Runtime, Entry));
	Edit.Effective = int(SkillDefinitionLogic::CurrentLevel(Runtime, Entry));
	Edit.Base = Runtime.CurrentRules.Skills.at(Id);
	Edit.Level = Level ? Level : std::max(1, Edit.Effective);
	Edit.Description = Runtime.ToString(SkillDefinitionLogic::NameForLevel(Runtime, Entry, Edit.Level));

	for (size_t Channel = 0; Channel < Edit.Channels.size(); ++Channel)
	{
		const int Row = int(SkillDefinitionLogic::RequirementAt(Runtime, Entry, Channel));
		Edit.Channels[Channel] = Row;

		if (Row >= 0)
		{
			Edit.Values[Channel] = Runtime.CurrentRules.Effects.at(Row).at(Edit.Level - 1);
		}
	}

	return Edit;
}

Wide OfflineEditor::Totals() const
{
	Engine& Runtime = *Session;
	return std::format(L"攻击 {}    防御 {}    暴击 {}%    回避 {}%\r\n力量 {}    敏捷 {}    智力 {}    耐力 {}",
		HeroStatsLogic::GetAttackPower(Runtime, Hero),
		HeroStatsLogic::GetDefensePower(Runtime, Hero),
		HeroStatsLogic::CombinedStatFour(Runtime, Hero),
		HeroStatsLogic::CombinedStatFive(Runtime, Hero),
		HeroStatsLogic::SkillRequirement(Runtime, Hero, 0),
		HeroStatsLogic::SkillRequirement(Runtime, Hero, 1),
		HeroStatsLogic::SkillRequirement(Runtime, Hero, 2),
		HeroStatsLogic::SkillRequirement(Runtime, Hero, 3));
}

bool OfflineEditor::ApplyBattle(const BattleEdit& Edit)
{
	if (!Available())
	{
		return false;
	}

	const BattleEdit Limits = BattleLimits();

	if (Edit.Gold < 0 || Edit.Health < 1 || Edit.Health > Limits.Health || Edit.Mana < 0 || Edit.Mana > Limits.Mana)
	{
		return false;
	}

	for (int Speed : {Edit.Speeds.Attack, Edit.Speeds.Movement, Edit.Speeds.Cast})
	{
		if (Speed < 0 || Speed > CombatSpeeds::MaximumBonus)
		{
			return false;
		}
	}

	Engine& Runtime = *Session;
	const BattleEdit Previous = Battle();

	for (size_t Index = 0; Index < Edit.Counts.size(); ++Index)
	{
		if (Edit.Counts[Index] != Previous.Counts[Index] &&
			(Edit.Counts[Index] < 0 || Edit.Counts[Index] > Limits.Counts[Index]))
		{
			return false;
		}
	}

	SaveGameLogic::AddGold(Runtime, GameValue(Edit.Gold) - Previous.Gold);
	HeroStatsLogic::SetHealth(Runtime, Hero, Edit.Health);

	if (Edit.Mana != Previous.Mana)
	{
		HeroStatsLogic::SetMana(Runtime, Hero, GameValue(Edit.Mana) * 100);
	}

	for (size_t Index = 0; Index < Edit.Counts.size(); ++Index)
	{
		SaveGameLogic::AddItemCount(Runtime, Index, Edit.Counts[Index] - Previous.Counts[Index]);
	}

	if (Edit.Revive != Previous.Revive)
	{
		Runtime.Reward(6);
	}

	Runtime.SetCombatSpeeds(Edit.Speeds);
	return true;
}

bool OfflineEditor::ApplyEquipment(int Definition, const EquipmentBase& Edit, bool Reset)
{
	if (!Available() || size_t(Definition) >= Session->CurrentRules.Items.size())
	{
		return false;
	}

	TrainerRules Changed = Session->CurrentRules;
	Changed.Items[Definition] = Reset ? Session->OriginalRules.Items[Definition] : Edit;

	if (!Session->CommitTrainerRules(Changed))
	{
		return false;
	}

	Recalculate();
	return true;
}

bool OfflineEditor::ApplyGear(const GearEdit& Edit)
{
	if (!Available() || Edit.Power < 0 || Edit.Power > 32767 || Edit.Upgrade < 0 || Edit.Upgrade > 20)
	{
		return false;
	}

	Engine& Runtime = *Session;
	const GameValue Item = GearAt(Edit.Location);

	if (!Item || ItemLogic::IsEmpty(Runtime, Item) || ItemLogic::GetDefinitionIndex(Runtime, Item) != Edit.Definition ||
		EquipmentLogic::ModifierCount(Runtime, Item) > GameValue(Edit.Modifiers.size()) || !ValidQuality(Edit))
	{
		return false;
	}

	GameValue Power = Edit.Power;
	const GameValue UpgradeDelta = Edit.Upgrade - Runtime.Field(Item, FieldId::EquipmentUpgradeLevel);

	// Preserve custom stats when changing only the enhancement. A typed base value takes precedence.
	if (UpgradeDelta && Power == ItemLogic::GetQuantity(Runtime, Item))
	{
		Power += UpgradeDelta * EquipmentLogic::SpecialValue(Runtime, Item);

		if (Power < 0 || Power > 32767)
		{
			return false;
		}
	}

	int Count = 0;

	for (const ModifierEdit& Modifier : Edit.Modifiers)
	{
		if (Modifier.Type == -1)
		{
			continue;
		}

		if (size_t(Modifier.Type) >= ModifierNames.size())
		{
			return false;
		}

		const bool Fixed = Modifier.Type == 35 || Modifier.Type == 37 || Modifier.Type == 38;
		const bool Attribute = Modifier.Type >= 24 && Modifier.Type <= 31;
		const int Maximum = Attribute ? 300 : Modifier.Type == 21 ? 100 : 1000;

		if (Modifier.Value < (Fixed ? -1 : 0) || Modifier.Value > Maximum)
		{
			return false;
		}

		++Count;
	}

	// Build a fresh list before swapping it in. Copies of equipment may share their original list.
	const GameValue Modifiers = Runtime.Array(Kind::ArrayOfObject, Count);
	int Row = 0;

	for (const ModifierEdit& Modifier : Edit.Modifiers)
	{
		if (Modifier.Type >= 0)
		{
			const GameValue Entry = Runtime.New(Kind::ObjectList);
			ObjectListLogic::InitializeObjectList(Runtime, Entry, Modifier.Type, Modifier.Value);
			Runtime.SetAt(Modifiers, Row++, Entry);
		}
	}

	Runtime.SetField(Item, FieldId::EquipmentModifiers, Modifiers);
	Runtime.SetField(Item, FieldId::EquipmentQuality, Edit.Quality);
	Runtime.SetField(Item, FieldId::EquipmentSpecialIndex, Edit.Special < 0 ? 0 : Edit.Special);
	Runtime.SetField(Item, FieldId::EquipmentUpgradeLevel, Edit.Upgrade);
	ItemLogic::SetQuantity(Runtime, Item, Power);
	Recalculate();
	return true;
}

bool OfflineEditor::ApplyHero(const HeroBase& Edit, bool Reset)
{
	if (!Available())
	{
		return false;
	}

	TrainerRules Changed = Session->CurrentRules;
	Changed.Heroes[Profession] = Reset ? Session->OriginalRules.Heroes[Profession] : Edit;

	if (!Session->CommitTrainerRules(Changed))
	{
		return false;
	}

	Recalculate();
	return true;
}

bool OfflineEditor::ApplySkill(const SkillEdit& Edit, bool Reset)
{
	if (!Available() || Edit.Index < 0 || Edit.Index >= 10 || Edit.Rank < 0 || Edit.Rank > 15 || Edit.Level < 1 ||
		Edit.Level > int(EffectCurve{}.size()))
	{
		return false;
	}

	Engine& Runtime = *Session;
	const GameValue SkillRef = HeroStatsLogic::GetSkillAt(Runtime, Hero, Edit.Index);
	const int Id = int(SkillDefinitionLogic::DefinitionIndex(Runtime, SkillRef));
	TrainerRules Changed = Runtime.CurrentRules;
	Changed.Skills[Id] = Reset ? Runtime.OriginalRules.Skills[Id] : Edit.Base;

	for (size_t Channel = 0; Channel < Edit.Values.size(); ++Channel)
	{
		const int Row = int(SkillDefinitionLogic::RequirementAt(Runtime, SkillRef, Channel));

		if (Row < 0)
		{
			continue;
		}

		if (Reset)
		{
			Changed.Effects[Row] = Runtime.OriginalRules.Effects[Row];
		}
		else
		{
			Changed.Effects[Row][Edit.Level - 1] = Edit.Values[Channel];
		}
	}

	if (!Runtime.CommitTrainerRules(Changed))
	{
		return false;
	}

	if (!Reset && SaveGameLogic::SkillLevel(Runtime, Edit.Index) != Edit.Rank)
	{
		const GameValue Save = Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance);
		const GameValue Levels =
			Runtime.At(Runtime.Field(Save, FieldId::SaveGameSkillLevels), SaveGameLogic::SelectedSlot(Runtime));
		const bool NewlyLearned = !Runtime.At(Levels, Edit.Index) && Edit.Rank > 0;
		Runtime.SetAt(Levels, Edit.Index, Edit.Rank);

		for (int Slot = 0; Slot < 4; ++Slot)
		{
			const GameValue Previous = SaveGameLogic::Shortcut(Runtime, Slot);

			if (!Edit.Rank && Previous == Edit.Index)
			{
				SaveGameLogic::SetShortcut(Runtime, Slot, -1);
			}
			else if (NewlyLearned && Previous == -1 && SkillDefinitionLogic::HasFirstFlag(Runtime, SkillRef))
			{
				SaveGameLogic::SetShortcut(Runtime, Slot, Edit.Index);
				break;
			}
		}
	}

	Recalculate();
	return true;
}

bool OfflineEditor::Give(int Index, int Count, int& Location)
{
	Location = -1;

	if (!Available() || size_t(Index) >= Items.size() || Count < 1)
	{
		return false;
	}

	Engine& Runtime = *Session;
	const CatalogItem& Choice = Items[Index];

	if (Choice.Consumable >= 0)
	{
		const GameValue Limits = Runtime.Static(Kind::Consumable, Shared::ConsumableSelectionOrder);
		const GameValue Held = SaveGameLogic::ItemCount(Runtime, Choice.Consumable);

		if (Count > Runtime.At(Limits, Choice.Consumable) - Held)
		{
			return false;
		}

		SaveGameLogic::AddItemCount(Runtime, Choice.Consumable, Count);
		return true;
	}

	const GameValue Bag = SaveGameLogic::ActiveInventory(Runtime);
	const GameValue Slots = Runtime.Field(Bag, FieldId::InventoryItems);
	int Free = 0;

	for (GameValue Slot = 0; Slot < Runtime.Length(Slots); ++Slot)
	{
		if (ItemLogic::IsEmpty(Runtime, Runtime.At(Slots, Slot)))
		{
			++Free;
		}
	}

	if (Count > Free)
	{
		return false;
	}

	for (int Unit = 0; Unit < Count; ++Unit)
	{
		const GameValue Item = Runtime.New(Kind::Equipment);
		EquipmentLogic::InitializeEquipment(Runtime, Item, Choice.Definition);

		if (Choice.Special >= 0)
		{
			EquipmentLogic::SetSpecialItem(Runtime, Item, Choice.Special);
		}

		const GameValue Inserted = InventoryLogic::InsertItem(Runtime, Bag, Item);

		if (Inserted < 0)
		{
			return false;
		}

		if (Unit == 0)
		{
			Location = int(Runtime.Length(SaveGameLogic::EquippedItems(Runtime)) + Inserted);
		}
	}

	return true;
}

GameValue OfflineEditor::CurrentHero(Engine& Runtime)
{
	const GameValue Loop = GameLoopLogic::GetInstance(Runtime);

	if (!Loop || Runtime.Field(Loop, FieldId::GameLoopTransitionActive))
	{
		return 0;
	}

	const GameValue Scene = GameLoopLogic::CurrentScene(Runtime);

	if (!Scene || !Runtime.Is(Scene, Kind::Combat) || !CombatLogic::GetPlayer(Runtime, Scene))
	{
		return 0;
	}

	const GameValue Current = SaveGameLogic::CurrentHero(Runtime);
	return Current && HeroStatsLogic::GetHealth(Runtime, Current) > 0 ? Current : 0;
}

GameValue OfflineEditor::GearAt(int Location) const
{
	const GameValue Worn = SaveGameLogic::EquippedItems(*Session);
	const GameValue Count = Session->Length(Worn);

	if (Location < 0)
	{
		return 0;
	}

	if (Location < Count)
	{
		return Session->At(Worn, Location);
	}

	const GameValue Bag = Session->Field(SaveGameLogic::ActiveInventory(*Session), FieldId::InventoryItems);
	return Location - Count < Session->Length(Bag) ? Session->At(Bag, Location - Count) : 0;
}

GameValue OfflineEditor::Table(int Field) const
{
	return Session->Field(Session->Static(Kind::GameText, Shared::GameTextInstance), Field);
}

void OfflineEditor::BuildCatalog()
{
	Engine& Runtime = *Session;
	const GameValue Classes = Table(FieldId::GameTextClassNames);
	const GameValue Masks = Runtime.Static(Kind::HeroStats, Shared::HeroStatsClassIds);
	const GameValue Names = Runtime.Static(Kind::Consumable, Shared::ConsumableChoices);
	const GameValue Limits = Runtime.Static(Kind::Consumable, Shared::ConsumableSelectionOrder);

	for (int Index = 0; Index < Runtime.Length(Limits); ++Index)
	{
		if (Runtime.At(Limits, Index) > 0)
		{
			Items.push_back({L"道具   " + Runtime.ToString(Runtime.At(Names, Index)), -1, -1, Index});
		}
	}

	for (int Group = 0; Group < 3; ++Group)
	{
		constexpr int NameFields[] = {
			FieldId::GameTextItemNames, FieldId::GameTextEquipmentNames, FieldId::GameTextSpecialNames};
		const GameValue Labels = Table(NameFields[Group]);
		const GameValue Links = Table(Group == 1 ? FieldId::GameTextModifierLimits : FieldId::GameTextRewardValues);

		for (int Index = 0; Index < Runtime.Length(Labels); ++Index)
		{
			const int Id = Group ? int(Runtime.At(Links, Index)) : Index;
			const GameValue ClassMask = Runtime.At(Table(FieldId::GameTextEquipmentClassMasks), Id);
			Wide Jobs;

			for (int Job = 0; Job < Runtime.Length(Classes); ++Job)
			{
				if (ClassMask & Runtime.At(Masks, Job))
				{
					Jobs += Runtime.ToString(Runtime.At(Classes, Job));
				}
			}

			const Wide Name = Runtime.ToString(Runtime.At(Labels, Index));
			const wchar_t* Type = Group == 0 ? L"普通" : Group == 2 ? L"套装" : Index >= 84 ? L"逆天" : L"传奇";
			Items.push_back({std::format(L"{} {:03}   {}   {}", Type, Index, Name, Jobs), Id, Group ? Index : -1});
		}
	}

	const GameValue Labels = Table(FieldId::GameTextModifierNames);

	for (int Index = 0; Index < Runtime.Length(Labels); ++Index)
	{
		Wide Name = Runtime.ToString(Runtime.At(Labels, Index));
		const size_t Token = Name.find(L'|');

		if (Token != Wide::npos)
		{
			Name.replace(Token, 2, Name[Token + 1] == L's' ? L"X%基准值" : L"X");
		}

		ModifierNames.push_back(std::format(L"{:02}   {}", Index, Name));
	}
}

void OfflineEditor::Recalculate() const
{
	HeroStatsLogic::RecalculateEquipmentStats(*Session, Hero);
}

bool OfflineEditor::ValidQuality(const GearEdit& Edit) const
{
	if (Edit.Quality < 4)
	{
		return Edit.Quality >= 0 && Edit.Special == -1;
	}

	const bool Weapon = Session->At(Table(FieldId::GameTextEquipmentTypes), Edit.Definition) == 0;
	const GameValue Links = Table(Weapon ? FieldId::GameTextModifierLimits : FieldId::GameTextRewardValues);
	return Edit.Quality == 4 && Edit.Special >= 0 && Edit.Special < Session->Length(Links) &&
		Session->At(Links, Edit.Special) == Edit.Definition;
}
