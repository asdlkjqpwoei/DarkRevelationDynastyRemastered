#include "Behavior.h"
#include "Symbols.h"
#include "IntegerMath.h"

void HeroStatsLogic::ApplyItemBonuses(Engine& Runtime, GameValue Self, GameValue Item)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ApplyItemBonusesCells = Runtime.Array(Kind::ArrayOfInt, 4);

	for (GameValue NumberIndex = 0; NumberIndex < 4; NumberIndex = IntMath::Add(NumberIndex, 1))
	{
		Runtime.SetAt(ApplyItemBonusesCells, NumberIndex, HeroStatsLogic::SkillRequirement(Runtime, Self, NumberIndex));
	}

	const GameValue ApplyItemBonusesCells2 = Runtime.Array(Kind::ArrayOfInt, 8);

	for (GameValue NumberIndex2 = 0; NumberIndex2 < 8; NumberIndex2 = IntMath::Add(NumberIndex2, 1))
	{
		Runtime.SetAt(ApplyItemBonusesCells2, NumberIndex2, HeroStatsLogic::DisplayStat(Runtime, Self, NumberIndex2));
	}

	SaveGameLogic::EquipItem(Runtime, Item);
	HeroStatsLogic::RecalculateEquipmentStats(Runtime, Self);
	const GameValue MessagePanel = Runtime.New(Kind::MessagePanel);
	MessagePanelLogic::InitializeMessagePanel(Runtime, MessagePanel);

	for (GameValue Index = 0; Index < 4; Index = IntMath::Add(Index, 1))
	{
		const GameValue ColoredRow = Runtime.New(Kind::ColoredRow);
		const GameValue BonusNameEntry =
			Runtime.At(Runtime.Static(Kind::HeroStats, Shared::HeroStatsBonusNames), Index);
		const GameValue ApplyItemBonusesCellEntry = Runtime.At(ApplyItemBonusesCells, Index);
		ColoredRowLogic::InitializeColoredRow(Runtime,
			ColoredRow,
			BonusNameEntry,
			ApplyItemBonusesCellEntry,
			HeroStatsLogic::SkillRequirement(Runtime, Self, Index));
		MessagePanelLogic::AddRow(Runtime, MessagePanel, ColoredRow);
	}

	MessagePanelLogic::BuildRows(Runtime, MessagePanel);

	for (GameValue Index2 = 0; Index2 < 8; Index2 = IntMath::Add(Index2, 1))
	{
		const GameValue ColoredRow = Runtime.New(Kind::ColoredRow);
		const GameValue BonusDescriptions = Runtime.Static(Kind::HeroStats, Shared::HeroStatsBonusDescriptions);
		const GameValue ClassIndexEntry =
			Runtime.At(Runtime.At(BonusDescriptions, Runtime.Field(Self, FieldId::HeroStatsClassIndex)), Index2);
		const GameValue ApplyItemBonusesCellEntry = Runtime.At(ApplyItemBonusesCells2, Index2);
		ColoredRowLogic::InitializeColoredRow(Runtime,
			ColoredRow,
			ClassIndexEntry,
			ApplyItemBonusesCellEntry,
			HeroStatsLogic::DisplayStat(Runtime, Self, Index2));
		MessagePanelLogic::AddRow(Runtime, MessagePanel, ColoredRow);
	}

	SceneLogic::OpenPanel(Runtime, GameLoopLogic::CurrentScene(Runtime), MessagePanel);
}

void HeroStatsLogic::AssignShortcut(Engine& Runtime, GameValue Self, GameValue Slot, GameValue SkillIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	SaveGameLogic::SetShortcut(Runtime, Slot, SkillIndex);
	HeroStatsLogic::RefreshShortcutSkills(Runtime, Self);
}

GameValue HeroStatsLogic::AttackMode(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(Runtime.Field(Self, FieldId::HeroStatsClassIndex)))
	{
		case 1:
		{
			if (Runtime.Field(Self, FieldId::HeroStatsFirstEffectModifier) != 0)
			{
				return 2;
			}

			break;
		}
		case 3:
		{
			if (Runtime.Field(Self, FieldId::HeroStatsAttackModeModifier) != 0)
			{
				return 1;
			}

			break;
		}
		default:
		{
			break;
		}
	}

	return Runtime.Field(Self, FieldId::HeroStatsShortcutModifier);
}

GameValue HeroStatsLogic::AttributeValue(Engine& Runtime, GameValue Index)
{
	Frame Scope(Runtime, Kind::HeroStats, __FUNCTION__);

	return Runtime.At(SaveGameLogic::Attributes(Runtime), Index);
}

GameValue HeroStatsLogic::BaseExtraStat(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

bool HeroStatsLogic::CanLearnSkill(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Index < 0)
	{
		return false;
	}

	const GameValue StatEntry = Runtime.At(Runtime.Field(Self, FieldId::HeroStatsStats), Index);
	return StatEntry >= Runtime.At(Runtime.Static(Kind::GameText, Shared::GameTextSkillCounts), Index);
}

GameValue HeroStatsLogic::CombinedStatFive(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue BaseStatFive = Runtime.Field(Self, FieldId::HeroStatsBaseStatFive);
	return IntMath::Add(BaseStatFive, Runtime.Field(Self, FieldId::HeroStatsBonusStatFive));
}

GameValue HeroStatsLogic::CombinedStatFour(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue BaseStatFour = Runtime.Field(Self, FieldId::HeroStatsBaseStatFour);
	const GameValue AdjustedBaseStatFour =
		IntMath::Add(BaseStatFour, Runtime.Field(Self, FieldId::HeroStatsBonusStatFour));
	return IntMath::Add(AdjustedBaseStatFour, Runtime.Field(Self, FieldId::HeroStatsExtraStatFour));
}

GameValue HeroStatsLogic::CombinedStatSix(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue BonusStatSix = Runtime.Field(Self, FieldId::HeroStatsBonusStatSix);
	return IntMath::Add(BonusStatSix, Runtime.Field(Self, FieldId::HeroStatsExtraStatSix));
}

GameValue HeroStatsLogic::CreateHeroStats(Engine& Runtime, GameValue HeroStatsCode)
{
	Frame Scope(Runtime, Kind::HeroStats, __FUNCTION__);

	const GameValue HeroStats = Runtime.New(Kind::HeroStats);
	HeroStatsLogic::InitializeHeroStats(Runtime, HeroStats, HeroStatsCode);
	return HeroStats;
}

GameValue HeroStatsLogic::CurrentClass(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ClassIds = Runtime.Static(Kind::HeroStats, Shared::HeroStatsClassIds);
	return Runtime.At(ClassIds, Runtime.Field(Self, FieldId::HeroStatsClassIndex));
}

GameValue HeroStatsLogic::CurrentExperience(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::HeroStats, __FUNCTION__);

	return SaveGameLogic::Experience(Runtime);
}

GameValue HeroStatsLogic::CurrentLevelByte(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::HeroStats, __FUNCTION__);

	return SaveGameLogic::CurrentLevel(Runtime);
}

GameValue HeroStatsLogic::DisplayStat(Engine& Runtime, GameValue Self, GameValue StatIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(StatIndex))
	{
		case 0:
		{
			return Runtime.Field(Self, FieldId::HeroStatsMaxHealth);
		}
		case 1:
		{
			return Runtime.Divide(Runtime.Field(Self, FieldId::HeroStatsMaxMana), 100);
		}
		case 2:
		{
			return Runtime.Field(Self, FieldId::HeroStatsAttackPower);
		}
		case 3:
		{
			return Runtime.Field(Self, FieldId::HeroStatsDefensePower);
		}
		case 4:
		{
			return HeroStatsLogic::CombinedStatFour(Runtime, Self);
		}
		case 5:
		{
			return HeroStatsLogic::CombinedStatFive(Runtime, Self);
		}
		case 6:
		{
			return HeroStatsLogic::CombinedStatSix(Runtime, Self);
		}
		case 7:
		{
			return Runtime.Field(Self, FieldId::HeroStatsElementalResistance);
		}
		default:
		{
			return 0;
		}
	}
}

GameValue HeroStatsLogic::ExtraStat(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return IntMath::Add(0, Runtime.Field(Self, FieldId::HeroStatsExtraStat));
}

GameValue HeroStatsLogic::FirstEffectChance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::HeroStatsFirstEffectModifier) == 0)
	{
		return 0;
	}

	return 30;
}

GameValue HeroStatsLogic::FormatStat(Engine& Runtime, GameValue Self, GameValue StatIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(StatIndex))
	{
		case 0:
		{
			return Runtime.NumberText(Runtime.Field(Self, FieldId::HeroStatsMaxHealth));
		}
		case 1:
		{
			return Runtime.NumberText(Runtime.Field(Self, FieldId::HeroStatsMaxMana));
		}
		case 2:
		{
			return Runtime.NumberText(Runtime.Field(Self, FieldId::HeroStatsAttackPower));
		}
		case 3:
		{
			return Runtime.NumberText(Runtime.Field(Self, FieldId::HeroStatsDefensePower));
		}
		case 4:
		{
			const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

			const GameValue TextBuilder =
				Runtime.AppendText(TextBuffer, Runtime.NumberText(HeroStatsLogic::CombinedStatFour(Runtime, Self)));
			return Runtime.FinishText(
				Runtime.AppendText(TextBuilder, Runtime.Intern(GameMessages::StatsPanelDrawLabel)));
		}
		case 5:
		{
			const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

			const GameValue TextBuilder =
				Runtime.AppendText(TextBuffer, Runtime.NumberText(HeroStatsLogic::CombinedStatFive(Runtime, Self)));
			return Runtime.FinishText(
				Runtime.AppendText(TextBuilder, Runtime.Intern(GameMessages::StatsPanelDrawLabel)));
		}
		case 6:
		{
			const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

			const GameValue TextBuilder =
				Runtime.AppendText(TextBuffer, Runtime.NumberText(HeroStatsLogic::CombinedStatSix(Runtime, Self)));
			return Runtime.FinishText(
				Runtime.AppendText(TextBuilder, Runtime.Intern(GameMessages::StatsPanelDrawLabel)));
		}
		case 7:
		{
			const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

			const GameValue TextBuilder = Runtime.AppendText(
				TextBuffer, Runtime.NumberText(Runtime.Field(Self, FieldId::HeroStatsElementalResistance)));
			return Runtime.FinishText(
				Runtime.AppendText(TextBuilder, Runtime.Intern(GameMessages::StatsPanelDrawLabel)));
		}
		default:
		{
			return Runtime.NumberText(0);
		}
	}
}

bool HeroStatsLogic::GainExperience(Engine& Runtime, GameValue Self, GameValue ExperienceGain)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	SaveGameLogic::AddExperience(Runtime, ExperienceGain);
	const GameValue Experience = SaveGameLogic::Experience(Runtime);

	if (Experience < Runtime.Field(Self, FieldId::HeroStatsExperienceThreshold))
	{
		return false;
	}

	GameValue Matches = 0;

	if (SaveGameLogic::CurrentLevel(Runtime) < 99)
	{
		const GameValue Sum = IntMath::Add(SaveGameLogic::CurrentLevel(Runtime), 1);
		SaveGameLogic::SetLevel(Runtime, Sum);
		Runtime.SetField(Self, FieldId::HeroStatsExperienceThreshold, SaveGameLogic::SlotOffset(Runtime, Sum));
		HeroStatsLogic::RecalculateEquipmentStats(Runtime, Self);
		Matches = 1;
	}
	else
	{
		Matches = 0;
	}

	if (Matches == 0)
	{
		return false;
	}

	SaveGameLogic::ClearExperience(Runtime, 0);
	return true;
}

GameValue HeroStatsLogic::GetAttackModeBonus(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsAttackModeBonus);
}

GameValue HeroStatsLogic::GetAttackModifier(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsAttackModifier);
}

GameValue HeroStatsLogic::GetAttackPower(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsAttackPower);
}

GameValue HeroStatsLogic::GetAttributeAt(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.At(Runtime.Field(Self, FieldId::HeroStatsAttributes), Index);
}

GameValue HeroStatsLogic::GetAttributePoints(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsAttributePoints);
}

GameValue HeroStatsLogic::GetClassIndex(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsClassIndex);
}

GameValue HeroStatsLogic::GetCombatLevelBonus(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsCombatLevelBonus);
}

GameValue HeroStatsLogic::GetDefensePower(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsDefensePower);
}

GameValue HeroStatsLogic::GetExperienceThreshold(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsExperienceThreshold);
}

GameValue HeroStatsLogic::GetFirstDamage(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsFirstDamage);
}

GameValue HeroStatsLogic::GetFirstResistance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsElementalResistance);
}

GameValue HeroStatsLogic::GetFirstSkillLevelBonus(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsFirstSkillLevelBonus);
}

GameValue HeroStatsLogic::GetHealth(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsHealth);
}

GameValue HeroStatsLogic::GetHeroAnimation(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsCharacter);
}

GameValue HeroStatsLogic::GetHitModifier(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsHitModifier);
}

GameValue HeroStatsLogic::GetIncomingBonus(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsIncomingBonus);
}

GameValue HeroStatsLogic::GetIncomingModifier(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsIncomingModifier);
}

GameValue HeroStatsLogic::GetItemDropModifier(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsItemDropModifier);
}

GameValue HeroStatsLogic::GetMana(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsMana);
}

GameValue HeroStatsLogic::GetMaxHealth(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsMaxHealth);
}

GameValue HeroStatsLogic::GetMaxMana(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsMaxMana);
}

GameValue HeroStatsLogic::GetOutgoingBonus(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsOutgoingBonus);
}

GameValue HeroStatsLogic::GetOutgoingModifier(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsOutgoingModifier);
}

GameValue HeroStatsLogic::GetPhysicalResistance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsPhysicalResistance);
}

GameValue HeroStatsLogic::GetRewardModifier(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsRewardModifier);
}

GameValue HeroStatsLogic::GetSecondDamage(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsSecondDamage);
}

GameValue HeroStatsLogic::GetSecondResistance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsElementalResistance);
}

GameValue HeroStatsLogic::GetSecondSkillLevelBonus(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsSecondSkillLevelBonus);
}

GameValue HeroStatsLogic::GetSkillAt(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.At(Runtime.Field(Self, FieldId::HeroStatsSkills), Index);
}

GameValue HeroStatsLogic::GetSkillLevelBonus(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsSkillLevelBonus);
}

GameValue HeroStatsLogic::GetSkillModifier(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsSkillModifier);
}

GameValue HeroStatsLogic::GetSkillPoints(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsSkillPoints);
}

GameValue HeroStatsLogic::GetSkillStateBonus(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsSkillStateBonus);
}

GameValue HeroStatsLogic::GetStatAt(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.At(Runtime.Field(Self, FieldId::HeroStatsStats), Index);
}

GameValue HeroStatsLogic::GetStateModifier(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsStateModifier);
}

GameValue HeroStatsLogic::GetThirdDamage(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsThirdDamage);
}

GameValue HeroStatsLogic::GetThirdResistance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::HeroStatsElementalResistance);
}

void HeroStatsLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::HeroStats, __FUNCTION__);

	Runtime.SetStatic(
		Kind::HeroStats, Shared::HeroStatsClassOptions, Runtime.LoadTable(GameTables::HeroStatsClassOptions));
	Runtime.SetStatic(Kind::HeroStats, Shared::HeroStatsClassIds, Runtime.LoadTable(GameTables::HeroStatsClassIds));
	Runtime.SetStatic(Kind::HeroStats, Shared::HeroStatsBonusNames, Runtime.LoadTable(GameTables::HeroStatsBonusNames));
	Runtime.SetStatic(
		Kind::HeroStats, Shared::HeroStatsBonusDescriptions, Runtime.LoadTable(GameTables::HeroStatsBonusDescriptions));
}

void HeroStatsLogic::InitializeHeroStats(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::HeroStatsStats, Runtime.Array(Kind::ArrayOfInt, 27));
	Runtime.SetField(Self, FieldId::HeroStatsUnlockedSkills, Runtime.Array(Kind::ArrayOfObject, 27));
	Runtime.SetField(Self, FieldId::HeroStatsClassIndex, Index);
	Runtime.SetField(Self, FieldId::HeroStatsAttributes, Runtime.Array(Kind::ArrayOfShort, 4));
	Runtime.SetField(Self,
		FieldId::HeroStatsExperienceThreshold,
		SaveGameLogic::SlotOffset(Runtime, SaveGameLogic::CurrentLevel(Runtime)));

	if (Runtime.Field(Self, FieldId::HeroStatsSkills) == 0)
	{
		Runtime.SetField(Self, FieldId::HeroStatsSkills, Runtime.Array(Kind::ArrayOfObject, 10));

		for (GameValue Index2 = 0; Index2 < 10; Index2 = IntMath::Add(Index2, 1))
		{
			const GameValue Skills = Runtime.Field(Self, FieldId::HeroStatsSkills);
			const GameValue SkillDefinition = Runtime.New(Kind::SkillDefinition);
			SkillDefinitionLogic::InitializeSkillDefinition(Runtime, SkillDefinition, Index, Index2);
			Runtime.SetAt(Skills, Index2, SkillDefinition);
		}
	}

	for (GameValue Index3 = 0; Index3 < 27; Index3 = IntMath::Add(Index3, 1))
	{
		const GameValue UnlockedSkills = Runtime.Field(Self, FieldId::HeroStatsUnlockedSkills);
		Runtime.SetAt(UnlockedSkills,
			Index3,
			Runtime.Array(
				Kind::ArrayOfBool, Runtime.At(Runtime.Static(Kind::GameText, Shared::GameTextSkillCounts), Index3)));
	}

	const GameValue AnimatedObject = Runtime.New(Kind::AnimatedObject);
	AnimatedObjectLogic::InitializeAnimatedObject(Runtime,
		AnimatedObject,
		Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGamePreviewImages), Index),
		0,
		0,
		0);
	Runtime.SetField(Self, FieldId::HeroStatsCharacter, AnimatedObject);
	Behavior::AnimatedObjectOnAttach(Runtime, Runtime.Field(Self, FieldId::HeroStatsCharacter));
}

bool HeroStatsLogic::IsSkillAvailable(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue SkillTableEntry = HeroStatsLogic::SkillTableEntry(Runtime, Self, Index);

	if (IntMath::Add(SkillTableEntry, Runtime.At(SaveGameLogic::Attributes(Runtime), Index)) >= 99)
	{
		return false;
	}

	SaveGameLogic::SetAttribute(Runtime, Index, IntMath::Add(Runtime.At(SaveGameLogic::Attributes(Runtime), Index), 1));
	HeroStatsLogic::RecalculateEquipmentStats(Runtime, Self);
	return true;
}

bool HeroStatsLogic::IsUnlocked(Engine& Runtime, GameValue Self, GameValue Index, GameValue Index2)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::HeroStatsUnlockedSkills), Index), Index2);
}

void HeroStatsLogic::LearnSkill(Engine& Runtime, GameValue Self, GameValue SkillDefinition)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	SkillDefinitionLogic::IncreaseLevel(Runtime, SkillDefinition);

	if (SkillDefinitionLogic::Level(Runtime, SkillDefinition) == 1 &&
		SkillDefinitionLogic::HasFirstFlag(Runtime, SkillDefinition) != 0)
	{
		GameValue Index = 0;

		while (Index < 4)
		{
			if (SaveGameLogic::Shortcut(Runtime, Index) == -1)
			{
				HeroStatsLogic::AssignShortcut(
					Runtime, Self, Index, SkillDefinitionLogic::GetSkillIndex(Runtime, SkillDefinition));
				break;
			}
			else
			{
				Index = IntMath::Add(Index, 1);
			}
		}
	}

	HeroStatsLogic::RecalculateEquipmentStats(Runtime, Self);
}

GameValue HeroStatsLogic::ManaUnits(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Divide(Runtime.Field(Self, FieldId::HeroStatsMana), 100);
}

GameValue HeroStatsLogic::MaxManaUnits(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Divide(Runtime.Field(Self, FieldId::HeroStatsMaxMana), 100);
}

void HeroStatsLogic::Recalculate(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	HeroStatsLogic::RecalculateEquipmentStats(Runtime, Self);
	HeroStatsLogic::RestoreHealthAndMana(Runtime, Self);
}

void HeroStatsLogic::RecalculateEquipmentStats(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::HeroStatsSkillAttackRate, 0);
	Runtime.SetField(Self, FieldId::HeroStatsSkillDefenseRate, 0);
	Runtime.SetField(Self, FieldId::HeroStatsExtraStat, 0);
	Runtime.SetField(Self, FieldId::HeroStatsStateModifier, 0);
	Runtime.SetField(Self, FieldId::HeroStatsSkillHealthRate, 0);
	Runtime.SetField(Self, FieldId::HeroStatsExtraStatFour, 0);
	Runtime.SetField(Self, FieldId::HeroStatsExtraStatSix, 0);
	Runtime.SetField(Self, FieldId::HeroStatsAttackRateBonus, 0);
	Runtime.SetField(Self, FieldId::HeroStatsFirstDamage, 0);
	Runtime.SetField(Self, FieldId::HeroStatsSecondDamage, 0);
	Runtime.SetField(Self, FieldId::HeroStatsThirdDamage, 0);
	Runtime.SetField(Self, FieldId::HeroStatsWeaponAttack, 0);
	Runtime.SetField(Self, FieldId::HeroStatsArmorDefense, 0);
	Runtime.SetField(Self, FieldId::HeroStatsBonusStatFour, 0);
	Runtime.SetField(Self, FieldId::HeroStatsBonusStatSix, 0);
	Runtime.SetField(Self, FieldId::HeroStatsAttackModeBonus, 0);
	Runtime.SetField(Self, FieldId::HeroStatsBonusStatFive, 0);
	Runtime.SetField(Self, FieldId::HeroStatsHealthRateBonus, 0);
	Runtime.SetField(Self, FieldId::HeroStatsSkillStateBonus, 0);
	Runtime.SetField(Self, FieldId::HeroStatsSkillLevelBonus, 0);
	Runtime.SetField(Self, FieldId::HeroStatsHitModifier, 0);
	Runtime.SetField(Self, FieldId::HeroStatsAttackModifier, 0);
	Runtime.SetField(Self, FieldId::HeroStatsSkillModifier, 0);
	Runtime.SetField(Self, FieldId::HeroStatsItemDropModifier, 0);
	Runtime.SetField(Self, FieldId::HeroStatsRewardModifier, 0);
	Runtime.SetField(Self, FieldId::HeroStatsElementalResistance, 0);
	Runtime.SetField(Self, FieldId::HeroStatsCombatLevelBonus, 0);
	Runtime.SetField(Self, FieldId::HeroStatsIncomingModifier, 0);
	Runtime.SetField(Self, FieldId::HeroStatsIncomingBonus, 0);
	Runtime.SetField(Self, FieldId::HeroStatsOutgoingModifier, 0);
	Runtime.SetField(Self, FieldId::HeroStatsOutgoingBonus, 0);
	Runtime.SetField(Self, FieldId::HeroStatsResetModifierOne, 0);
	Runtime.SetField(Self, FieldId::HeroStatsSkillRateBonus, 0);
	Runtime.SetField(Self, FieldId::HeroStatsResetModifierTwo, 0);
	Runtime.SetField(Self, FieldId::HeroStatsFirstSkillLevelBonus, 0);
	Runtime.SetField(Self, FieldId::HeroStatsSecondSkillLevelBonus, 0);
	Runtime.SetField(Self, FieldId::HeroStatsFirstTierModifier, 0);
	Runtime.SetField(Self, FieldId::HeroStatsSecondEffectModifier, 0);
	Runtime.SetField(Self, FieldId::HeroStatsSecondTierModifier, 0);
	Runtime.SetField(Self, FieldId::HeroStatsFirstEffectModifier, 0);
	Runtime.SetField(Self, FieldId::HeroStatsAttackModeModifier, 0);
	Runtime.SetField(Self, FieldId::HeroStatsThirdTierModifier, 0);
	Runtime.SetField(Self, FieldId::HeroStatsAttributes, Runtime.Array(Kind::ArrayOfShort, 4));

	for (GameValue Index = 0; Index < 27; Index = IntMath::Add(Index, 1))
	{
		for (GameValue Index2 = 0;
			Index2 < Runtime.At(Runtime.Static(Kind::GameText, Shared::GameTextSkillCounts), Index);
			Index2 = IntMath::Add(Index2, 1))
		{
			Runtime.SetAt(Runtime.At(Runtime.Field(Self, FieldId::HeroStatsUnlockedSkills), Index), Index2, int8_t(0));
		}
	}

	for (GameValue Index3 = 0; Index3 < Runtime.Length(Runtime.Field(Self, FieldId::HeroStatsStats));
		Index3 = IntMath::Add(Index3, 1))
	{
		Runtime.SetAt(Runtime.Field(Self, FieldId::HeroStatsStats), Index3, 0);
	}

	const GameValue RecalculateEquipmentStatsCells = Runtime.Array(Kind::ArrayOfInt, 41);
	const GameValue EquippedItems = SaveGameLogic::EquippedItems(Runtime);

	for (GameValue RowIndex = 0; RowIndex < 5; RowIndex = IntMath::Add(RowIndex, 1))
	{
		if (RowIndex > 0)
		{
			const GameValue SkillIndex = Behavior::ItemSkillIndex(Runtime, Runtime.At(EquippedItems, RowIndex));
			const GameValue ItemType = Behavior::ItemItemType(Runtime, Runtime.At(EquippedItems, RowIndex));

			if (SkillIndex >= 0 && ItemType >= 0)
			{
				const GameValue UnlockedSkillEntry =
					Runtime.At(Runtime.Field(Self, FieldId::HeroStatsUnlockedSkills), SkillIndex);
				Runtime.SetAt(UnlockedSkillEntry,
					Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance),
								   FieldId::GameTextBaseSkillModifiers),
						ItemType),
					int8_t(1));
				const GameValue Stats = Runtime.Field(Self, FieldId::HeroStatsStats);
				Runtime.SetAt(Stats, SkillIndex, IntMath::Add(Runtime.At(Stats, SkillIndex), 1));
			}
		}
		else
		{
			const GameValue EquipmentDefaults = Runtime.Static(Kind::GameText, Shared::GameTextEquipmentDefaults);
			const GameValue DefinitionIndex =
				ItemLogic::GetDefinitionIndex(Runtime, Runtime.At(EquippedItems, RowIndex));
			const GameValue EquipmentDefaultEntry = Runtime.At(EquipmentDefaults,
				Runtime.Remainder(DefinitionIndex,
					Runtime.Length(Runtime.Static(Kind::GameText, Shared::GameTextEquipmentDefaults))));
			const GameValue EquipmentLabelEntry =
				Runtime.At(Runtime.Static(Kind::GameText, Shared::GameTextEquipmentLabels), EquipmentDefaultEntry);
			const GameValue AttributeDefaults = Runtime.Static(Kind::GameText, Shared::GameTextAttributeDefaults);

			if (Runtime.At(AttributeDefaults, Runtime.Field(Self, FieldId::HeroStatsClassIndex)) >= 0)
			{
				const GameValue AnimatedObjectAp = Runtime.Field(Self, FieldId::HeroStatsCharacter);
				const GameValue AttributeDefaults2 = Runtime.Static(Kind::GameText, Shared::GameTextAttributeDefaults);

				const GameValue ClassIndexEntry =
					Runtime.At(AttributeDefaults2, Runtime.Field(Self, FieldId::HeroStatsClassIndex));
				AnimatedObjectLogic::SetImage(Runtime,
					AnimatedObjectAp,
					ClassIndexEntry,
					ResourceCacheLogic::LoadImageResource(Runtime, EquipmentLabelEntry));
			}
		}
	}

	for (GameValue Index4 = 0; Index4 < 27; Index4 = IntMath::Add(Index4, 1))
	{
		if (HeroStatsLogic::CanLearnSkill(Runtime, Self, Index4) != 0)
		{
			for (GameValue ObjectTablesBiIndex = 0; ObjectTablesBiIndex <
				Runtime.Length(Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance),
											  FieldId::GameTextObjectLists),
					Index4));
				ObjectTablesBiIndex = IntMath::Add(ObjectTablesBiIndex, 1))
			{
				ObjectListLogic::SetEntries(Runtime,
					Runtime.At(Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance),
											  FieldId::GameTextObjectLists),
								   Index4),
						ObjectTablesBiIndex),
					RecalculateEquipmentStatsCells);
			}
		}
	}

	for (GameValue RowIndex2 = 0; RowIndex2 < 5; RowIndex2 = IntMath::Add(RowIndex2, 1))
	{
		const GameValue WeaponAttack = Runtime.Field(Self, FieldId::HeroStatsWeaponAttack);
		Runtime.SetField(Self,
			FieldId::HeroStatsWeaponAttack,
			IntMath::Add(WeaponAttack, Behavior::ItemAttackPower(Runtime, Runtime.At(EquippedItems, RowIndex2))));
		const GameValue ArmorDefense = Runtime.Field(Self, FieldId::HeroStatsArmorDefense);
		Runtime.SetField(Self,
			FieldId::HeroStatsArmorDefense,
			IntMath::Add(ArmorDefense, Behavior::ItemDefensePower(Runtime, Runtime.At(EquippedItems, RowIndex2))));
		Behavior::ItemApplyBonuses(Runtime, Runtime.At(EquippedItems, RowIndex2), RecalculateEquipmentStatsCells);
	}

	const GameValue RecalculateEquipmentStatsCellEntry = Runtime.At(RecalculateEquipmentStatsCells, 1);
	const GameValue RecalculateEquipmentStatsCellEntry2 = Runtime.At(RecalculateEquipmentStatsCells, 0);
	const GameValue RecalculateEquipmentStatsCellEntry3 = Runtime.At(RecalculateEquipmentStatsCells, 2);
	const GameValue RecalculateEquipmentStatsCellEntry4 = Runtime.At(RecalculateEquipmentStatsCells, 6);
	Runtime.SetField(Self,
		FieldId::HeroStatsBonusStatFour,
		IntMath::Add(RecalculateEquipmentStatsCellEntry4, Runtime.At(RecalculateEquipmentStatsCells, 17)));
	Runtime.SetField(Self, FieldId::HeroStatsBonusStatSix, Runtime.At(RecalculateEquipmentStatsCells, 8));
	Runtime.SetField(Self, FieldId::HeroStatsAttackModeBonus, Runtime.At(RecalculateEquipmentStatsCells, 11));
	Runtime.SetField(Self, FieldId::HeroStatsBonusStatFive, Runtime.At(RecalculateEquipmentStatsCells, 19));
	Runtime.SetField(Self, FieldId::HeroStatsHealthRateBonus, Runtime.At(RecalculateEquipmentStatsCells, 15));
	Runtime.SetField(Self, FieldId::HeroStatsSkillStateBonus, Runtime.At(RecalculateEquipmentStatsCells, 7));
	Runtime.SetField(Self, FieldId::HeroStatsSkillLevelBonus, Runtime.At(RecalculateEquipmentStatsCells, 9));
	Runtime.SetField(Self, FieldId::HeroStatsHitModifier, Runtime.At(RecalculateEquipmentStatsCells, 10));
	Runtime.SetField(Self, FieldId::HeroStatsAttackModifier, Runtime.At(RecalculateEquipmentStatsCells, 12));
	Runtime.SetField(Self, FieldId::HeroStatsSkillModifier, Runtime.At(RecalculateEquipmentStatsCells, 13));
	Runtime.SetField(Self, FieldId::HeroStatsItemDropModifier, Runtime.At(RecalculateEquipmentStatsCells, 16));
	Runtime.SetField(Self, FieldId::HeroStatsRewardModifier, Runtime.At(RecalculateEquipmentStatsCells, 20));
	Runtime.SetField(Self, FieldId::HeroStatsElementalResistance, Runtime.At(RecalculateEquipmentStatsCells, 18));
	Runtime.SetField(Self, FieldId::HeroStatsCombatLevelBonus, Runtime.At(RecalculateEquipmentStatsCells, 21));
	Runtime.SetField(Self, FieldId::HeroStatsIncomingModifier, Runtime.At(RecalculateEquipmentStatsCells, 22));
	Runtime.SetField(Self, FieldId::HeroStatsIncomingBonus, Runtime.At(RecalculateEquipmentStatsCells, 23));
	Runtime.SetField(Self, FieldId::HeroStatsOutgoingModifier, Runtime.At(RecalculateEquipmentStatsCells, 4));
	Runtime.SetField(Self, FieldId::HeroStatsOutgoingBonus, Runtime.At(RecalculateEquipmentStatsCells, 5));
	const GameValue Attributes = Runtime.Field(Self, FieldId::HeroStatsAttributes);
	const GameValue RecalculateEquipmentStatsCellEntry5 = Runtime.At(RecalculateEquipmentStatsCells, 24);
	Runtime.SetAt(Attributes,
		0,
		int16_t(int16_t(
			IntMath::Add(RecalculateEquipmentStatsCellEntry5, Runtime.At(RecalculateEquipmentStatsCells, 28)))));
	const GameValue Attributes2 = Runtime.Field(Self, FieldId::HeroStatsAttributes);
	const GameValue RecalculateEquipmentStatsCellEntry6 = Runtime.At(RecalculateEquipmentStatsCells, 25);
	Runtime.SetAt(Attributes2,
		1,
		int16_t(int16_t(
			IntMath::Add(RecalculateEquipmentStatsCellEntry6, Runtime.At(RecalculateEquipmentStatsCells, 29)))));
	const GameValue Attributes3 = Runtime.Field(Self, FieldId::HeroStatsAttributes);
	const GameValue RecalculateEquipmentStatsCellEntry7 = Runtime.At(RecalculateEquipmentStatsCells, 26);
	Runtime.SetAt(Attributes3,
		2,
		int16_t(int16_t(
			IntMath::Add(RecalculateEquipmentStatsCellEntry7, Runtime.At(RecalculateEquipmentStatsCells, 30)))));
	const GameValue Attributes4 = Runtime.Field(Self, FieldId::HeroStatsAttributes);
	const GameValue RecalculateEquipmentStatsCellEntry8 = Runtime.At(RecalculateEquipmentStatsCells, 27);
	Runtime.SetAt(Attributes4,
		3,
		int16_t(int16_t(
			IntMath::Add(RecalculateEquipmentStatsCellEntry8, Runtime.At(RecalculateEquipmentStatsCells, 31)))));
	Runtime.SetField(Self, FieldId::HeroStatsFirstSkillLevelBonus, Runtime.At(RecalculateEquipmentStatsCells, 32));
	Runtime.SetField(Self, FieldId::HeroStatsSecondSkillLevelBonus, Runtime.At(RecalculateEquipmentStatsCells, 33));
	Runtime.SetField(Self, FieldId::HeroStatsFirstTierModifier, Runtime.At(RecalculateEquipmentStatsCells, 34));
	Runtime.SetField(Self, FieldId::HeroStatsSecondTierModifier, Runtime.At(RecalculateEquipmentStatsCells, 36));
	Runtime.SetField(Self, FieldId::HeroStatsThirdTierModifier, Runtime.At(RecalculateEquipmentStatsCells, 39));
	Runtime.SetField(Self, FieldId::HeroStatsFirstEffectModifier, Runtime.At(RecalculateEquipmentStatsCells, 37));
	Runtime.SetField(Self, FieldId::HeroStatsAttackModeModifier, Runtime.At(RecalculateEquipmentStatsCells, 38));
	Runtime.SetField(Self, FieldId::HeroStatsSecondEffectModifier, Runtime.At(RecalculateEquipmentStatsCells, 35));
	Runtime.SetField(Self,
		FieldId::HeroStatsCombatLevelBonus,
		Runtime.Divide(Runtime.Field(Self, FieldId::HeroStatsCombatLevelBonus), 25));
	Runtime.SetField(Self,
		FieldId::HeroStatsSecondDamage,
		TextLayoutLogic::ScaleRatio(
			Runtime, RecalculateEquipmentStatsCellEntry2, 100, Runtime.Field(Self, FieldId::HeroStatsWeaponAttack)));
	Runtime.SetField(Self,
		FieldId::HeroStatsFirstDamage,
		TextLayoutLogic::ScaleRatio(
			Runtime, RecalculateEquipmentStatsCellEntry, 100, Runtime.Field(Self, FieldId::HeroStatsWeaponAttack)));
	Runtime.SetField(Self,
		FieldId::HeroStatsThirdDamage,
		TextLayoutLogic::ScaleRatio(
			Runtime, RecalculateEquipmentStatsCellEntry3, 100, Runtime.Field(Self, FieldId::HeroStatsWeaponAttack)));

	const int ClassIndex = int(Runtime.Field(Self, FieldId::HeroStatsClassIndex));

	if (ClassIndex == 1 || ClassIndex == 3)
	{
		if (SaveGameLogic::ItemCount(Runtime, 3) > 0)
		{
			Runtime.SetField(
				Self, FieldId::HeroStatsSkillRateBonus, CombatRules::HeroStatsRecalculateEquipmentStatsSkillRateBonus);
		}

		if (SaveGameLogic::ItemCount(Runtime, 4) > 0)
		{
			const GameValue Attributes5 = Runtime.Field(Self, FieldId::HeroStatsAttributes);
			Runtime.SetAt(Attributes5, 1, int16_t(int16_t(IntMath::Add(Runtime.At(Attributes5, 1), 10))));
			const GameValue Attributes6 = Runtime.Field(Self, FieldId::HeroStatsAttributes);
			Runtime.SetAt(Attributes6, 3, int16_t(int16_t(IntMath::Add(Runtime.At(Attributes6, 3), 25))));
		}
	}
	else
	{
		switch (ClassIndex)
		{
			case 0:
			{
				if (SaveGameLogic::ItemCount(Runtime, 3) > 0)
				{
					Runtime.SetField(Self,
						FieldId::HeroStatsSkillRateBonus,
						IntMath::Add(Runtime.Field(Self, FieldId::HeroStatsSkillRateBonus),
							CombatRules::HeroStatsRecalculateEquipmentStatsSkillRateBonusScale));
				}

				if (SaveGameLogic::ItemCount(Runtime, 4) > 0)
				{
					const GameValue Attributes5 = Runtime.Field(Self, FieldId::HeroStatsAttributes);
					Runtime.SetAt(Attributes5, 3, int16_t(int16_t(IntMath::Add(Runtime.At(Attributes5, 3), 40))));
				}

				break;
			}
			case 2:
			{
				if (SaveGameLogic::ItemCount(Runtime, 3) > 0)
				{
					Runtime.SetField(Self,
						FieldId::HeroStatsSkillRateBonus,
						CombatRules::HeroStatsRecalculateEquipmentStatsSkillRateBonusStep2);
				}

				if (SaveGameLogic::ItemCount(Runtime, 4) > 0)
				{
					const GameValue Attributes5 = Runtime.Field(Self, FieldId::HeroStatsAttributes);
					Runtime.SetAt(Attributes5, 2, int16_t(int16_t(IntMath::Add(Runtime.At(Attributes5, 2), 15))));
					const GameValue Attributes6 = Runtime.Field(Self, FieldId::HeroStatsAttributes);
					Runtime.SetAt(Attributes6, 3, int16_t(int16_t(IntMath::Add(Runtime.At(Attributes6, 3), 20))));
				}

				break;
			}
			default:
			{
				break;
			}
		}
	}

	if (SaveGameLogic::ItemCount(Runtime, 5) > 0)
	{
		Runtime.SetField(
			Self, FieldId::HeroStatsAttackRateBonus, CombatRules::HeroStatsRecalculateEquipmentStatsAttackRateBonus);
	}

	switch (int(Runtime.Field(Self, FieldId::HeroStatsClassIndex)))
	{
		case 0:
		{
			if (SkillDefinitionLogic::Level(Runtime, Runtime.At(Runtime.Field(Self, FieldId::HeroStatsSkills), 4)) > 0)
			{
				const GameValue SkillAttackRate2 = Runtime.Field(Self, FieldId::HeroStatsSkillAttackRate);
				Runtime.SetField(Self,
					FieldId::HeroStatsSkillAttackRate,
					IntMath::Add(SkillAttackRate2,
						SkillDefinitionLogic::CurrentEffect(
							Runtime, Runtime.At(Runtime.Field(Self, FieldId::HeroStatsSkills), 4), 0)));
			}

			if (SkillDefinitionLogic::Level(Runtime, Runtime.At(Runtime.Field(Self, FieldId::HeroStatsSkills), 5)) > 0)
			{
				const GameValue SkillDefenseRate = Runtime.Field(Self, FieldId::HeroStatsSkillDefenseRate);
				Runtime.SetField(Self,
					FieldId::HeroStatsSkillDefenseRate,
					IntMath::Add(SkillDefenseRate,
						SkillDefinitionLogic::CurrentEffect(
							Runtime, Runtime.At(Runtime.Field(Self, FieldId::HeroStatsSkills), 5), 0)));
				const GameValue SkillHealthRate = Runtime.Field(Self, FieldId::HeroStatsSkillHealthRate);
				Runtime.SetField(Self,
					FieldId::HeroStatsSkillHealthRate,
					IntMath::Add(SkillHealthRate,
						SkillDefinitionLogic::CurrentEffect(
							Runtime, Runtime.At(Runtime.Field(Self, FieldId::HeroStatsSkills), 5), 1)));
			}

			if (SkillDefinitionLogic::Level(Runtime, Runtime.At(Runtime.Field(Self, FieldId::HeroStatsSkills), 6)) > 0)
			{
				const GameValue ExtraStatFour = Runtime.Field(Self, FieldId::HeroStatsExtraStatFour);
				Runtime.SetField(Self,
					FieldId::HeroStatsExtraStatFour,
					IntMath::Add(ExtraStatFour,
						SkillDefinitionLogic::CurrentEffect(
							Runtime, Runtime.At(Runtime.Field(Self, FieldId::HeroStatsSkills), 6), 0)));
			}

			break;
		}
		case 1:
		{
			if (SkillDefinitionLogic::Level(Runtime, Runtime.At(Runtime.Field(Self, FieldId::HeroStatsSkills), 5)) > 0)
			{
				const GameValue StateModifier = Runtime.Field(Self, FieldId::HeroStatsStateModifier);
				Runtime.SetField(Self,
					FieldId::HeroStatsStateModifier,
					IntMath::Add(StateModifier,
						SkillDefinitionLogic::CurrentEffect(
							Runtime, Runtime.At(Runtime.Field(Self, FieldId::HeroStatsSkills), 5), 1)));
			}

			if (SkillDefinitionLogic::Level(Runtime, Runtime.At(Runtime.Field(Self, FieldId::HeroStatsSkills), 6)) > 0)
			{
				const GameValue SkillAttackRate2 = Runtime.Field(Self, FieldId::HeroStatsSkillAttackRate);
				Runtime.SetField(Self,
					FieldId::HeroStatsSkillAttackRate,
					IntMath::Add(SkillAttackRate2,
						SkillDefinitionLogic::CurrentEffect(
							Runtime, Runtime.At(Runtime.Field(Self, FieldId::HeroStatsSkills), 6), 0)));
			}

			if (SkillDefinitionLogic::Level(Runtime, Runtime.At(Runtime.Field(Self, FieldId::HeroStatsSkills), 8)) > 0)
			{
				const GameValue ExtraStatFour = Runtime.Field(Self, FieldId::HeroStatsExtraStatFour);
				Runtime.SetField(Self,
					FieldId::HeroStatsExtraStatFour,
					IntMath::Add(ExtraStatFour,
						SkillDefinitionLogic::CurrentEffect(
							Runtime, Runtime.At(Runtime.Field(Self, FieldId::HeroStatsSkills), 8), 0)));
			}

			if (SkillDefinitionLogic::Level(Runtime, Runtime.At(Runtime.Field(Self, FieldId::HeroStatsSkills), 9)) > 0)
			{
				const GameValue ExtraStatSix = Runtime.Field(Self, FieldId::HeroStatsExtraStatSix);
				Runtime.SetField(Self,
					FieldId::HeroStatsExtraStatSix,
					IntMath::Add(ExtraStatSix,
						SkillDefinitionLogic::CurrentEffect(
							Runtime, Runtime.At(Runtime.Field(Self, FieldId::HeroStatsSkills), 9), 0)));
			}

			break;
		}
		case 2:
		{
			if (SkillDefinitionLogic::Level(Runtime, Runtime.At(Runtime.Field(Self, FieldId::HeroStatsSkills), 2)) > 0)
			{
				const GameValue SkillAttackRate2 = Runtime.Field(Self, FieldId::HeroStatsSkillAttackRate);
				Runtime.SetField(Self,
					FieldId::HeroStatsSkillAttackRate,
					IntMath::Add(SkillAttackRate2,
						SkillDefinitionLogic::CurrentEffect(
							Runtime, Runtime.At(Runtime.Field(Self, FieldId::HeroStatsSkills), 2), 0)));
			}

			if (SkillDefinitionLogic::Level(Runtime, Runtime.At(Runtime.Field(Self, FieldId::HeroStatsSkills), 5)) > 0)
			{
				const GameValue ExtraStat = Runtime.Field(Self, FieldId::HeroStatsExtraStat);
				Runtime.SetField(Self,
					FieldId::HeroStatsExtraStat,
					IntMath::Add(ExtraStat,
						SkillDefinitionLogic::CurrentEffect(
							Runtime, Runtime.At(Runtime.Field(Self, FieldId::HeroStatsSkills), 5), 0)));
			}

			if (SkillDefinitionLogic::Level(Runtime, Runtime.At(Runtime.Field(Self, FieldId::HeroStatsSkills), 9)) > 0)
			{
				const GameValue StateModifier = Runtime.Field(Self, FieldId::HeroStatsStateModifier);
				Runtime.SetField(Self,
					FieldId::HeroStatsStateModifier,
					IntMath::Add(StateModifier,
						SkillDefinitionLogic::CurrentEffect(
							Runtime, Runtime.At(Runtime.Field(Self, FieldId::HeroStatsSkills), 9), 0)));
			}

			break;
		}
		case 3:
		{
			if (SkillDefinitionLogic::Level(Runtime, Runtime.At(Runtime.Field(Self, FieldId::HeroStatsSkills), 6)) > 0)
			{
				const GameValue SkillAttackRate2 = Runtime.Field(Self, FieldId::HeroStatsSkillAttackRate);
				Runtime.SetField(Self,
					FieldId::HeroStatsSkillAttackRate,
					IntMath::Add(SkillAttackRate2,
						SkillDefinitionLogic::CurrentEffect(
							Runtime, Runtime.At(Runtime.Field(Self, FieldId::HeroStatsSkills), 6), 0)));
			}

			if (SkillDefinitionLogic::Level(Runtime, Runtime.At(Runtime.Field(Self, FieldId::HeroStatsSkills), 8)) > 0)
			{
				const GameValue ExtraStatSix = Runtime.Field(Self, FieldId::HeroStatsExtraStatSix);
				Runtime.SetField(Self,
					FieldId::HeroStatsExtraStatSix,
					IntMath::Add(ExtraStatSix,
						SkillDefinitionLogic::CurrentEffect(
							Runtime, Runtime.At(Runtime.Field(Self, FieldId::HeroStatsSkills), 8), 0)));
			}

			if (SkillDefinitionLogic::Level(Runtime, Runtime.At(Runtime.Field(Self, FieldId::HeroStatsSkills), 9)) > 0)
			{
				const GameValue ExtraStatFour = Runtime.Field(Self, FieldId::HeroStatsExtraStatFour);
				Runtime.SetField(Self,
					FieldId::HeroStatsExtraStatFour,
					IntMath::Add(ExtraStatFour,
						SkillDefinitionLogic::CurrentEffect(
							Runtime, Runtime.At(Runtime.Field(Self, FieldId::HeroStatsSkills), 9), 0)));
			}

			break;
		}
		default:
		{
			break;
		}
	}

	const GameValue Index5 = IntMath::ShiftLeft(Runtime.Field(Self, FieldId::HeroStatsClassIndex), 2);
	GameValue Index6 = 0;
	GameValue Index7 = 0;

	while (true)
	{
		if (Index7 < 4)
		{
			const GameValue Instance = Runtime.Field(
				Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextEquipmentBonuses);
			const GameValue CollectionItem = Runtime.At(Runtime.At(Instance, IntMath::Add(Index5, Index7)), 4);
			Index6 = IntMath::Add(Index6,
				Runtime.Divide(
					IntMath::Multiply(CollectionItem, HeroStatsLogic::SkillRequirement(Runtime, Self, Index7)), 10));
			Index7 = IntMath::Add(Index7, 1);
		}
		else
		{
			break;
		}
	}

	Runtime.SetField(Self, FieldId::HeroStatsBaseHealth, Index6);
	const GameValue Index8 = IntMath::ShiftLeft(Runtime.Field(Self, FieldId::HeroStatsClassIndex), 2);
	const GameValue Instance2 =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextClassBaseValues);
	GameValue ClassIndexEntry2 = Runtime.At(Instance2, Runtime.Field(Self, FieldId::HeroStatsClassIndex));
	GameValue Index9 = 0;

	while (true)
	{
		if (Index9 < 4)
		{
			const GameValue Instance = Runtime.Field(
				Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextEquipmentBonuses);
			const GameValue CollectionItem = Runtime.At(Runtime.At(Instance, IntMath::Add(Index8, Index9)), 5);
			ClassIndexEntry2 = IntMath::Add(ClassIndexEntry2,
				Runtime.Divide(
					IntMath::Multiply(CollectionItem, HeroStatsLogic::SkillRequirement(Runtime, Self, Index9)), 10));
			Index9 = IntMath::Add(Index9, 1);
		}
		else
		{
			break;
		}
	}

	Runtime.SetField(Self, FieldId::HeroStatsMaxMana, IntMath::Multiply(ClassIndexEntry2, 100));
	const GameValue Index10 = IntMath::ShiftLeft(Runtime.Field(Self, FieldId::HeroStatsClassIndex), 2);
	GameValue Index11 = 0;
	GameValue Index12 = 0;

	while (true)
	{
		if (Index12 < 4)
		{
			const GameValue Instance = Runtime.Field(
				Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextEquipmentBonuses);
			const GameValue CollectionItem = Runtime.At(Runtime.At(Instance, IntMath::Add(Index10, Index12)), 0);
			Index11 = IntMath::Add(Index11,
				Runtime.Divide(
					IntMath::Multiply(CollectionItem, HeroStatsLogic::SkillRequirement(Runtime, Self, Index12)), 10));
			Index12 = IntMath::Add(Index12, 1);
		}
		else
		{
			break;
		}
	}

	Runtime.SetField(Self, FieldId::HeroStatsBaseAttack, Index11);
	const GameValue Index13 = IntMath::ShiftLeft(Runtime.Field(Self, FieldId::HeroStatsClassIndex), 2);
	GameValue Index14 = 0;
	GameValue Index15 = 0;

	while (true)
	{
		if (Index15 < 4)
		{
			const GameValue Instance = Runtime.Field(
				Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextEquipmentBonuses);
			const GameValue CollectionItem = Runtime.At(Runtime.At(Instance, IntMath::Add(Index13, Index15)), 1);
			Index14 = IntMath::Add(Index14,
				Runtime.Divide(
					IntMath::Multiply(CollectionItem, HeroStatsLogic::SkillRequirement(Runtime, Self, Index15)), 10));
			Index15 = IntMath::Add(Index15, 1);
		}
		else
		{
			break;
		}
	}

	Runtime.SetField(Self, FieldId::HeroStatsBaseDefense, Index14);
	const GameValue Index16 = IntMath::ShiftLeft(Runtime.Field(Self, FieldId::HeroStatsClassIndex), 2);
	GameValue Index17 = 0;
	GameValue Index18 = 0;

	while (true)
	{
		if (Index18 < 4)
		{
			const GameValue Instance = Runtime.Field(
				Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextEquipmentBonuses);
			const GameValue CollectionItem = Runtime.At(Runtime.At(Instance, IntMath::Add(Index16, Index18)), 2);
			Index17 = IntMath::Add(Index17,
				Runtime.Divide(
					IntMath::Multiply(CollectionItem, HeroStatsLogic::SkillRequirement(Runtime, Self, Index18)), 10));
			Index18 = IntMath::Add(Index18, 1);
		}
		else
		{
			break;
		}
	}

	Runtime.SetField(Self, FieldId::HeroStatsBaseStatFour, Index17);
	const GameValue Index19 = IntMath::ShiftLeft(Runtime.Field(Self, FieldId::HeroStatsClassIndex), 2);
	GameValue Index20 = 0;
	GameValue Index21 = 0;

	while (true)
	{
		if (Index21 < 4)
		{
			const GameValue Instance = Runtime.Field(
				Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextEquipmentBonuses);
			const GameValue CollectionItem = Runtime.At(Runtime.At(Instance, IntMath::Add(Index19, Index21)), 3);
			Index20 = IntMath::Add(Index20,
				Runtime.Divide(
					IntMath::Multiply(CollectionItem, HeroStatsLogic::SkillRequirement(Runtime, Self, Index21)), 10));
			Index21 = IntMath::Add(Index21, 1);
		}
		else
		{
			break;
		}
	}

	Runtime.SetField(Self, FieldId::HeroStatsBaseStatFive, Index20);
	Runtime.ApplyHeroBase(Self);
	HeroStatsLogic::RefreshShortcutSkills(Runtime, Self);
	const GameValue BaseAttack = Runtime.Field(Self, FieldId::HeroStatsBaseAttack);
	Runtime.SetField(Self,
		FieldId::HeroStatsAttackPower,
		IntMath::Add(BaseAttack, Runtime.Field(Self, FieldId::HeroStatsWeaponAttack)));
	const GameValue SkillAttackRate = IntMath::Add(100, Runtime.Field(Self, FieldId::HeroStatsSkillAttackRate));
	const GameValue AdjustedSum = IntMath::Add(SkillAttackRate, Runtime.Field(Self, FieldId::HeroStatsAttackRateBonus));
	Runtime.SetField(Self,
		FieldId::HeroStatsAttackPower,
		TextLayoutLogic::ScaleRatio(Runtime, AdjustedSum, 100, Runtime.Field(Self, FieldId::HeroStatsAttackPower)));
	const GameValue BaseDefense = Runtime.Field(Self, FieldId::HeroStatsBaseDefense);
	const GameValue AdjustedBaseDefense =
		IntMath::Add(BaseDefense, Runtime.Field(Self, FieldId::HeroStatsArmorDefense));
	const GameValue SkillDefenseRate2 = Runtime.Field(Self, FieldId::HeroStatsSkillDefenseRate);
	Runtime.SetField(Self,
		FieldId::HeroStatsDefensePower,
		IntMath::Add(AdjustedBaseDefense,
			TextLayoutLogic::ScaleRatio(
				Runtime, SkillDefenseRate2, 100, Runtime.Field(Self, FieldId::HeroStatsArmorDefense))));
	const GameValue BaseHealth = Runtime.Field(Self, FieldId::HeroStatsBaseHealth);
	const GameValue BaseHealth2 = Runtime.Field(Self, FieldId::HeroStatsBaseHealth);
	const GameValue AdjustedBaseHealth = IntMath::Add(BaseHealth,
		TextLayoutLogic::ScaleRatio(Runtime, BaseHealth2, 100, Runtime.Field(Self, FieldId::HeroStatsHealthRateBonus)));
	const GameValue Instance3 =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextClassHealth);
	const GameValue ClassIndexEntry3 =
		IntMath::Add(Runtime.ClassHealthBonus(ClassIndex, Runtime.At(Instance3, ClassIndex)), AdjustedBaseHealth);
	Runtime.SetField(Self,
		FieldId::HeroStatsMaxHealth,
		IntMath::Add(ClassIndexEntry3,
			TextLayoutLogic::ScaleRatio(
				Runtime, AdjustedBaseHealth, 100, Runtime.Field(Self, FieldId::HeroStatsSkillHealthRate))));
	const GameValue Health = Runtime.Field(Self, FieldId::HeroStatsHealth);
	Runtime.SetField(
		Self, FieldId::HeroStatsHealth, std::min<GameValue>(Health, Runtime.Field(Self, FieldId::HeroStatsMaxHealth)));
	const GameValue DefensePower = IntMath::Multiply(Runtime.Field(Self, FieldId::HeroStatsDefensePower),
		CombatRules::HeroStatsRecalculateEquipmentStatsDefensePowerScale);
	Runtime.SetField(Self,
		FieldId::HeroStatsPhysicalResistance,
		Runtime.Divide(DefensePower,
			IntMath::Add(Runtime.Field(Self, FieldId::HeroStatsDefensePower),
				CombatRules::HeroStatsRecalculateEquipmentStatsDefensePowerScaleStep2)));
	const GameValue Index22 = IntMath::ShiftLeft(SaveGameLogic::CurrentLevel(Runtime), 1);
	GameValue Index23 = 0;
	const GameValue Attributes7 = SaveGameLogic::Attributes(Runtime);
	GameValue RecalculateEquipmentStatsStep3 = 0;

	while (true)
	{
		if (RecalculateEquipmentStatsStep3 < Runtime.Length(Attributes7))
		{
			Index23 = IntMath::Add(Index23, Runtime.At(Attributes7, RecalculateEquipmentStatsStep3));
			RecalculateEquipmentStatsStep3 = IntMath::Add(RecalculateEquipmentStatsStep3, 1);
		}
		else
		{
			break;
		}
	}

	Runtime.SetField(Self, FieldId::HeroStatsAttributePoints, IntMath::Subtract(IntMath::Add(Index22, 0), Index23));
	const GameValue CurrentLevel = SaveGameLogic::CurrentLevel(Runtime);
	const GameValue Index24 = IntMath::Add(CurrentLevel, SaveGameLogic::SlotValue(Runtime));
	GameValue Index25 = 0;
	GameValue Index26 = 0;

	while (true)
	{
		if (Index26 < 10)
		{
			Index25 = IntMath::Add(Index25, SaveGameLogic::SkillLevel(Runtime, Index26));
			Index26 = IntMath::Add(Index26, 1);
		}
		else
		{
			break;
		}
	}

	Runtime.SetField(Self, FieldId::HeroStatsSkillPoints, std::max<GameValue>(0, Index24 + 1 - Index25));
}

void HeroStatsLogic::RefreshShortcutSkills(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(Runtime.Field(Self, FieldId::HeroStatsClassIndex)))
	{
		case 0:
		{
			Runtime.SetField(Self, FieldId::HeroStatsShortcutModifier, 0);

			for (GameValue Index = 0; Index < 4; Index = IntMath::Add(Index, 1))
			{
				switch (int(SaveGameLogic::Shortcut(Runtime, Index)))
				{
					case 7:
					{
						Runtime.SetField(Self,
							FieldId::HeroStatsShortcutModifier,
							IntMath::Or(Runtime.Field(Self, FieldId::HeroStatsShortcutModifier), 1));
						break;
					}
					case 8:
					{
						Runtime.SetField(Self,
							FieldId::HeroStatsShortcutModifier,
							IntMath::Or(Runtime.Field(Self, FieldId::HeroStatsShortcutModifier), 2));
						break;
					}
					case 9:
					{
						Runtime.SetField(Self,
							FieldId::HeroStatsShortcutModifier,
							IntMath::Or(Runtime.Field(Self, FieldId::HeroStatsShortcutModifier), 4));
						break;
					}
					default:
					{
						break;
					}
				}
			}

			return;
		}
		default:
		{
			return;
		}
	}
}

void HeroStatsLogic::ResetShortcuts(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::HeroStats, __FUNCTION__);

	for (GameValue Index = 0; Index < 10; Index = IntMath::Add(Index, 1))
	{
		SaveGameLogic::ResetSkill(Runtime, Index, 0);
	}

	for (GameValue Index2 = 0; Index2 < 4; Index2 = IntMath::Add(Index2, 1))
	{
		SaveGameLogic::SetAttribute(Runtime, Index2, 0);
	}

	for (GameValue Index3 = 0; Index3 < 4; Index3 = IntMath::Add(Index3, 1))
	{
		SaveGameLogic::SetShortcut(Runtime, Index3, -1);
	}
}

void HeroStatsLogic::RestoreHealthAndMana(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	HeroStatsLogic::SetHealth(Runtime, Self, Runtime.Field(Self, FieldId::HeroStatsMaxHealth));
	const GameValue ClassIndex =
		Runtime.Field(Self, FieldId::HeroStatsClassIndex) == 0 ? 0 : Runtime.Field(Self, FieldId::HeroStatsMaxMana);
	HeroStatsLogic::SetMana(Runtime, Self, ClassIndex);
}

GameValue HeroStatsLogic::SecondEffectChance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::HeroStatsSecondEffectModifier) == 0)
	{
		return 0;
	}

	return 30;
}

void HeroStatsLogic::SetHealth(Engine& Runtime, GameValue Self, GameValue HealthPoints)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (HealthPoints < 0)
	{
		HealthPoints = 0;
	}

	if (HealthPoints > Runtime.Field(Self, FieldId::HeroStatsMaxHealth))
	{
		HealthPoints = Runtime.Field(Self, FieldId::HeroStatsMaxHealth);
	}

	Runtime.SetField(Self, FieldId::HeroStatsHealth, HealthPoints);
}

void HeroStatsLogic::SetMana(Engine& Runtime, GameValue Self, GameValue ManaPoints)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (ManaPoints < 0)
	{
		ManaPoints = 0;
	}

	if (ManaPoints > Runtime.Field(Self, FieldId::HeroStatsMaxMana))
	{
		ManaPoints = Runtime.Field(Self, FieldId::HeroStatsMaxMana);
	}

	Runtime.SetField(Self, FieldId::HeroStatsMana, ManaPoints);
}

GameValue HeroStatsLogic::SkillAt(Engine& Runtime, GameValue Self, GameValue SkillIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (SaveGameLogic::Shortcut(Runtime, SkillIndex) < 0)
	{
		return 0;
	}

	const GameValue Skills = Runtime.Field(Self, FieldId::HeroStatsSkills);
	return Runtime.At(Skills, SaveGameLogic::Shortcut(Runtime, SkillIndex));
}

GameValue HeroStatsLogic::SkillRequirement(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue SkillTableEntry = HeroStatsLogic::SkillTableEntry(Runtime, Self, Index);
	const GameValue AdjustedHeroStatsValue =
		IntMath::Add(SkillTableEntry, Runtime.At(SaveGameLogic::Attributes(Runtime), Index));
	return IntMath::Add(AdjustedHeroStatsValue, Runtime.At(Runtime.Field(Self, FieldId::HeroStatsAttributes), Index));
}

GameValue HeroStatsLogic::SkillTableEntry(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Instance =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextSkillLookup);
	return Runtime.At(Runtime.At(Instance, Runtime.Field(Self, FieldId::HeroStatsClassIndex)), Index);
}

GameValue HeroStatsLogic::StatusTier(Engine& Runtime, GameValue Self, GameValue StatIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(StatIndex))
	{
		case 0:
		{
			if (Runtime.Field(Self, FieldId::HeroStatsFirstTierModifier) == 0)
			{
				return 0;
			}

			return 2;
		}
		case 1:
		{
			if (Runtime.Field(Self, FieldId::HeroStatsSecondTierModifier) == 0)
			{
				return 0;
			}

			return 2;
		}
		case 2:
		{
			if (Runtime.Field(Self, FieldId::HeroStatsThirdTierModifier) == 0)
			{
				return 0;
			}

			return 2;
		}
		default:
		{
			return 0;
		}
	}
}

GameValue SaveGameLogic::ActiveInventory(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	return Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameInventory);
}

void SaveGameLogic::AddExperience(Engine& Runtime, GameValue ExperienceGain)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	const GameValue SelectedSlot =
		Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameSelectedSlot);
	const GameValue Instance =
		Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameExperience);
	Runtime.SetAt(Instance, SelectedSlot, IntMath::Add(Runtime.At(Instance, SelectedSlot), ExperienceGain));
}

void SaveGameLogic::AddGold(Engine& Runtime, GameValue GoldDelta)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	const GameValue SelectedSlot =
		Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameSelectedSlot);
	const GameValue Instance =
		Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameGold);
	const GameValue Balance = Runtime.At(Instance, SelectedSlot);
	Runtime.SetAt(Instance, SelectedSlot, Balance + std::clamp<GameValue>(GoldDelta, -Balance, INT32_MAX - Balance));
}

void SaveGameLogic::AddItemCount(Engine& Runtime, GameValue ItemIndex, GameValue CountDelta)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	const GameValue SelectedSlot =
		Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameSelectedSlot);
	const GameValue AddItemCountEntry =
		Runtime.At(Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameItemCounts),
			SelectedSlot);
	const GameValue AddItemCountCell = Runtime.At(AddItemCountEntry, ItemIndex);
	Runtime.SetAt(AddItemCountEntry, ItemIndex, int8_t(int8_t(IntMath::Add(AddItemCountCell, int8_t(CountDelta)))));
}

GameValue SaveGameLogic::Attributes(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	const GameValue SelectedSlot =
		Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameSelectedSlot);
	return Runtime.At(
		Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameAttributes),
		SelectedSlot);
}

GameValue SaveGameLogic::ClassAtSlot(Engine& Runtime, GameValue Index)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	return Runtime.At(
		Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameClasses), Index);
}

void SaveGameLogic::ClearExperience(Engine& Runtime, GameValue)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	const GameValue Instance = 0;
	const GameValue SelectedSlot =
		Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameSelectedSlot);
	Runtime.SetAt(Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameExperience),
		SelectedSlot,
		Instance);
}

void SaveGameLogic::ClearSlot(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	const GameValue SelectedSlot =
		Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameSelectedSlot);
	Runtime.SetAt(Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameOccupied),
		SelectedSlot,
		int8_t(0));
}

void SaveGameLogic::Commit(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	try
	{
		const GameValue ByteArrayOutputStream = Runtime.New(Kind::ByteArrayOutputStream);
		Runtime.OpenByteOutput(ByteArrayOutputStream);
		const GameValue OutputStream = Runtime.New(Kind::DataOutputStream);
		Runtime.AttachStream(OutputStream, ByteArrayOutputStream);
		UpgradeRatesLogic::WriteRecord(Runtime, OutputStream);
		const GameValue Bytes = Runtime.WrittenBytes(ByteArrayOutputStream);
		const GameValue Store =
			Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameStore);
		Runtime.ReplaceRecord(Store, 7, Bytes, 0, Runtime.Length(Bytes));

		const GameValue PrintStreamOut = Runtime.Static(Kind::System, Shared::SystemPrintStreamOut);
		Runtime.LogGameError(PrintStreamOut, Runtime.Intern(GameMessages::SaveGameCommitLabel));
		return;
	}

	catch (const Fault& Error)
	{
		const GameValue CaughtException = Error.ExceptionHandle;

		if (!Runtime.Is(Error.ExceptionHandle, Kind::Exception))
		{
			throw;
		}

		Runtime.LogException(CaughtException);
		const GameValue PrintStreamOut = Runtime.Static(Kind::System, Shared::SystemPrintStreamOut);
		Runtime.LogGameError(PrintStreamOut, Runtime.Intern(GameMessages::SaveGameCommitLabel2));
		return;
	}
}

GameValue SaveGameLogic::CurrentClass(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	return SaveGameLogic::ClassAtSlot(Runtime,
		Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameSelectedSlot));
}

GameValue SaveGameLogic::CurrentHero(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	return Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameStats);
}

GameValue SaveGameLogic::CurrentLevel(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	return SaveGameLogic::LevelAtSlot(Runtime,
		Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameSelectedSlot));
}

GameValue SaveGameLogic::CurrentLevel2(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	const GameValue SelectedSlot =
		Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameSelectedSlot);

	if (Runtime.At(Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameClasses),
			SelectedSlot) < 0)
	{
		return 0;
	}

	const GameValue LevelTable = Runtime.Static(Kind::SaveGame, Shared::SaveGameLevelTable);
	return Runtime.At(LevelTable,
		Runtime.At(Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameClasses),
			SelectedSlot));
}

GameValue SaveGameLogic::CurrentProgress(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	const GameValue SelectedSlot =
		Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameSelectedSlot);
	return Runtime.At(
		Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameProgress),
		SelectedSlot);
}

void SaveGameLogic::EquipItem(Engine& Runtime, GameValue Item)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	const GameValue SelectedSlot =
		Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameSelectedSlot);
	const GameValue Slot = Behavior::ItemSlot(Runtime, Item);
	EquipmentLogic::SwapWith(Runtime,
		Runtime.At(Runtime.At(Runtime.Field(
								  Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameEquipped),
					   SelectedSlot),
			Slot),
		Item);
}

GameValue SaveGameLogic::EquippedItems(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	const GameValue SelectedSlot =
		Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameSelectedSlot);
	return Runtime.At(
		Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameEquipped),
		SelectedSlot);
}

GameValue SaveGameLogic::Experience(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	const GameValue SelectedSlot =
		Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameSelectedSlot);
	return Runtime.At(
		Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameExperience),
		SelectedSlot);
}

GameValue SaveGameLogic::GetDifficulty(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	return Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameDifficulty);
}

GameValue SaveGameLogic::Gold(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	const GameValue SelectedSlot =
		Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameSelectedSlot);
	return Runtime.At(
		Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameGold), SelectedSlot);
}

bool SaveGameLogic::HasFlag(Engine& Runtime, GameValue FlagIndex)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	const GameValue SelectedSlot =
		Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameSelectedSlot);
	return Runtime.At(
		Runtime.At(Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameUnlocks),
			SelectedSlot),
		FlagIndex);
}

bool SaveGameLogic::HasSlot(Engine& Runtime, GameValue Index)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	return Runtime.At(
		Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameOccupied), Index);
}

void SaveGameLogic::IncreaseSkill(Engine& Runtime, GameValue SkillIndex)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	const GameValue SelectedSlot =
		Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameSelectedSlot);
	const GameValue IncreaseSkillEntry = Runtime.At(
		Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameSkillLevels),
		SelectedSlot);
	Runtime.SetAt(
		IncreaseSkillEntry, SkillIndex, int8_t(int8_t(IntMath::Add(Runtime.At(IncreaseSkillEntry, SkillIndex), 1))));
}

void SaveGameLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	Runtime.SetStatic(
		Kind::SaveGame, Shared::SaveGameInventoryOrder, Runtime.LoadTable(GameTables::SaveGameInventoryOrder));
	Runtime.SetStatic(
		Kind::SaveGame, Shared::SaveGamePreviewImages, Runtime.LoadTable(GameTables::SaveGamePreviewImages));
	Runtime.SetStatic(Kind::SaveGame, Shared::SaveGameLevelTable, Runtime.LoadTable(GameTables::SaveGameLevelTable));
	Runtime.SetStatic(Kind::SaveGame,
		Shared::SaveGameInitialSlot,
		Runtime.Length(Runtime.Static(Kind::SaveGame, Shared::SaveGamePreviewImages)));
	Runtime.SetStatic(Kind::SaveGame,
		Shared::SaveGameSlotCount,
		int8_t(Runtime.Length(Runtime.Static(Kind::Consumable, Shared::ConsumableSelectionOrder))));
	const GameValue SaveGame = Runtime.New(Kind::SaveGame);
	SaveGameLogic::InitializeSaveGame(Runtime, SaveGame);
	Runtime.SetStatic(Kind::SaveGame, Shared::SaveGameInstance, SaveGame);
}

void SaveGameLogic::InitializeSaveGame(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self,
		FieldId::SaveGameSlotTimes,
		Runtime.Array(Kind::ArrayOfLong, Runtime.Static(Kind::SaveGame, Shared::SaveGameInitialSlot)));
	Runtime.SetField(Self,
		FieldId::SaveGameOccupied,
		Runtime.Array(Kind::ArrayOfBool, Runtime.Static(Kind::SaveGame, Shared::SaveGameInitialSlot)));
	Runtime.SetField(Self,
		FieldId::SaveGameProgress,
		Runtime.Array(Kind::ArrayOfByte, Runtime.Static(Kind::SaveGame, Shared::SaveGameInitialSlot)));
	Runtime.SetField(Self,
		FieldId::SaveGameGold,
		Runtime.Array(Kind::ArrayOfInt, Runtime.Static(Kind::SaveGame, Shared::SaveGameInitialSlot)));
	Runtime.SetField(Self,
		FieldId::SaveGameClasses,
		Runtime.Array(Kind::ArrayOfByte, Runtime.Static(Kind::SaveGame, Shared::SaveGameInitialSlot)));
	Runtime.SetField(Self,
		FieldId::SaveGameLevels,
		Runtime.Array(Kind::ArrayOfByte, Runtime.Static(Kind::SaveGame, Shared::SaveGameInitialSlot)));
	Runtime.SetField(Self,
		FieldId::SaveGameExperience,
		Runtime.Array(Kind::ArrayOfInt, Runtime.Static(Kind::SaveGame, Shared::SaveGameInitialSlot)));
	Runtime.SetField(Self,
		FieldId::SaveGameAttributes,
		Runtime.Matrix(Kind::ArrayOfShort, {Runtime.Static(Kind::SaveGame, Shared::SaveGameInitialSlot), 4}));
	Runtime.SetField(Self,
		FieldId::SaveGameSkillLevels,
		Runtime.Matrix(Kind::ArrayOfByte, {Runtime.Static(Kind::SaveGame, Shared::SaveGameInitialSlot), 10}));
	Runtime.SetField(Self,
		FieldId::SaveGameShortcuts,
		Runtime.Matrix(Kind::ArrayOfByte, {Runtime.Static(Kind::SaveGame, Shared::SaveGameInitialSlot), 4}));
	Runtime.SetField(Self,
		FieldId::SaveGameEquipped,
		Runtime.Matrix(Kind::ArrayOfObject, {Runtime.Static(Kind::SaveGame, Shared::SaveGameInitialSlot), 5}));
	Runtime.SetField(Self,
		FieldId::SaveGameItemCounts,
		Runtime.Matrix(Kind::ArrayOfByte, {Runtime.Static(Kind::SaveGame, Shared::SaveGameInitialSlot), 8}));
	Runtime.SetField(Self,
		FieldId::SaveGameRewards,
		Runtime.Array(Kind::ArrayOfObject, Runtime.Static(Kind::SaveGame, Shared::SaveGameInitialSlot)));
	Runtime.SetField(Self,
		FieldId::SaveGameUnlocks,
		Runtime.Matrix(Kind::ArrayOfBool, {Runtime.Static(Kind::SaveGame, Shared::SaveGameInitialSlot), 5}));
	Runtime.SetField(Self,
		FieldId::SaveGameSlotDefaults,
		Runtime.Array(Kind::ArrayOfInt, Runtime.Static(Kind::SaveGame, Shared::SaveGameInitialSlot)));
}

void SaveGameLogic::InitializeSlot(Engine& Runtime, GameValue Index, GameValue Index2)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	Runtime.SetField(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameDifficulty, 0);
	Runtime.SetAt(Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameOccupied),
		Index,
		int8_t(1));
	Runtime.SetAt(Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameProgress),
		Index,
		int8_t(0));
	Runtime.SetAt(Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameGold),
		Index,
		RewardRules::StartingGold);
	const GameValue Instance =
		Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameClasses);
	Runtime.SetAt(Instance, Index, int8_t(Index2));
	Runtime.SetAt(Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameLevels),
		Index,
		int8_t(1));
	Runtime.SetAt(
		Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameExperience), Index, 0);

	for (GameValue RecordIndex = 0; RecordIndex < 4; RecordIndex = IntMath::Add(RecordIndex, 1))
	{
		Runtime.SetAt(Runtime.At(Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance),
									 FieldId::SaveGameAttributes),
						  Index),
			RecordIndex,
			int16_t(0));
	}

	for (GameValue RecordIndex2 = 0; RecordIndex2 < 5; RecordIndex2 = IntMath::Add(RecordIndex2, 1))
	{
		const GameValue InitializeSlotEntry = Runtime.At(
			Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameEquipped), Index);
		const GameValue Equipment = Runtime.New(Kind::Equipment);
		EquipmentLogic::InitializeEquipmentFromDefinition(Runtime,
			Equipment,
			Runtime.At(Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance),
									  FieldId::GameTextStartingAttributes),
						   Index2),
				RecordIndex2));
		Runtime.SetAt(InitializeSlotEntry, RecordIndex2, Equipment);
	}

	for (GameValue RecordIndex3 = 0; RecordIndex3 < 10; RecordIndex3 = IntMath::Add(RecordIndex3, 1))
	{
		Runtime.SetAt(Runtime.At(Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance),
									 FieldId::SaveGameSkillLevels),
						  Index),
			RecordIndex3,
			int8_t(0));
	}

	for (GameValue RecordIndex4 = 0; RecordIndex4 < 4; RecordIndex4 = IntMath::Add(RecordIndex4, 1))
	{
		Runtime.SetAt(Runtime.At(Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance),
									 FieldId::SaveGameShortcuts),
						  Index),
			RecordIndex4,
			int8_t(-1));
	}

	for (GameValue RecordIndex5 = 0; RecordIndex5 < 5; RecordIndex5 = IntMath::Add(RecordIndex5, 1))
	{
		Runtime.SetAt(Runtime.At(Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance),
									 FieldId::SaveGameUnlocks),
						  Index),
			RecordIndex5,
			int8_t(0));
	}

	const GameValue Instance2 =
		Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameRewards);
	Runtime.SetAt(Instance2, Index, ItemRewardsLogic::CreateItemRewards(Runtime));

	for (GameValue RecordIndex6 = 0;
		RecordIndex6 < Runtime.Length(Runtime.At(Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance),
													 FieldId::SaveGameItemCounts),
						   Index));
		RecordIndex6 = IntMath::Add(RecordIndex6, 1))
	{
		Runtime.SetAt(Runtime.At(Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance),
									 FieldId::SaveGameItemCounts),
						  Index),
			RecordIndex6,
			int8_t(0));
	}

	Runtime.SetAt(
		Runtime.At(Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameItemCounts),
			Index),
		0,
		int8_t(0));
	Runtime.SetAt(
		Runtime.At(Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameItemCounts),
			Index),
		1,
		int8_t(0));
	Runtime.SetAt(
		Runtime.At(Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameItemCounts),
			Index),
		2,
		int8_t(0));
	Runtime.SetAt(
		Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameSlotDefaults),
		Index,
		0);
}

void SaveGameLogic::InitializeSlots(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	for (GameValue RecordIndex = 0; RecordIndex < Runtime.Static(Kind::SaveGame, Shared::SaveGameInitialSlot);
		RecordIndex = IntMath::Add(RecordIndex, 1))
	{
		Runtime.SetAt(
			Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameOccupied),
			RecordIndex,
			int8_t(1));
		Runtime.SetAt(
			Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameProgress),
			RecordIndex,
			int8_t(0));
		Runtime.SetAt(Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameGold),
			RecordIndex,
			0);
		Runtime.SetAt(Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameClasses),
			RecordIndex,
			int8_t(-1));
		Runtime.SetAt(Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameLevels),
			RecordIndex,
			int8_t(1));
		Runtime.SetAt(
			Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameExperience),
			RecordIndex,
			0);

		for (GameValue RecordIndex2 = 0; RecordIndex2 < 4; RecordIndex2 = IntMath::Add(RecordIndex2, 1))
		{
			Runtime.SetAt(Runtime.At(Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance),
										 FieldId::SaveGameAttributes),
							  RecordIndex),
				RecordIndex2,
				int16_t(0));
		}

		for (GameValue RecordIndex3 = 0; RecordIndex3 < 5; RecordIndex3 = IntMath::Add(RecordIndex3, 1))
		{
			const GameValue InitializeSlotsEntry = Runtime.At(
				Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameEquipped),
				RecordIndex);
			const GameValue Equipment = Runtime.New(Kind::Equipment);
			EquipmentLogic::InitializeEquipmentFromDefinition(Runtime,
				Equipment,
				Runtime.At(Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance),
										  FieldId::GameTextStartingAttributes),
							   RecordIndex),
					RecordIndex3));
			Runtime.SetAt(InitializeSlotsEntry, RecordIndex3, Equipment);
		}

		for (GameValue RecordIndex4 = 0; RecordIndex4 < 10; RecordIndex4 = IntMath::Add(RecordIndex4, 1))
		{
			Runtime.SetAt(Runtime.At(Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance),
										 FieldId::SaveGameSkillLevels),
							  RecordIndex),
				RecordIndex4,
				int8_t(0));
		}

		for (GameValue RecordIndex5 = 0; RecordIndex5 < 5; RecordIndex5 = IntMath::Add(RecordIndex5, 1))
		{
			Runtime.SetAt(Runtime.At(Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance),
										 FieldId::SaveGameUnlocks),
							  RecordIndex),
				RecordIndex5,
				int8_t(0));
		}

		Runtime.SetAt(Runtime.At(Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance),
									 FieldId::SaveGameItemCounts),
						  RecordIndex),
			0,
			int8_t(10));
		Runtime.SetAt(Runtime.At(Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance),
									 FieldId::SaveGameItemCounts),
						  RecordIndex),
			1,
			int8_t(3));
		Runtime.SetAt(Runtime.At(Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance),
									 FieldId::SaveGameItemCounts),
						  RecordIndex),
			2,
			int8_t(1));
		const GameValue Instance3 =
			Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameRewards);
		Runtime.SetAt(Instance3, RecordIndex, ItemRewardsLogic::CreateItemRewards(Runtime));
		Runtime.SetAt(
			Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameSlotDefaults),
			RecordIndex,
			0);
	}

	const GameValue Instance = Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance);
	Runtime.SetField(Instance, FieldId::SaveGameReserveInventory, InventoryLogic::CreateInventory(Runtime, 8, 4));

	try
	{
		const GameValue Instance2 = Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance);
		Runtime.SetField(Instance2,
			FieldId::SaveGameStore,
			Runtime.OpenRecordStore(Runtime.Intern(GameMessages::SaveGameInitializeSlotsLabel), 1));
		const GameValue Bytes = Runtime.Array(Kind::ArrayOfByte, 1);

		while (Runtime.RecordCount(
				   Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameStore)) < 8)
		{
			const GameValue RecordStoreAddRecord = Runtime.AppendRecord(
				Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameStore),
				Bytes,
				0,
				1);
			const GameValue PrintStreamOut = Runtime.Static(Kind::System, Shared::SystemPrintStreamOut);
			const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

			Runtime.LogGameError(PrintStreamOut,
				Runtime.FinishText(Runtime.AppendNumber(
					Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::SaveGameInitializeSlotsLabel2)),
					RecordStoreAddRecord)));
		}

		return;
	}

	catch (const Fault& Error)
	{
		const GameValue CaughtException = Error.ExceptionHandle;

		if (!Runtime.Is(Error.ExceptionHandle, Kind::Exception))
		{
			throw;
		}

		Runtime.LogException(CaughtException);
		return;
	}
}

GameValue SaveGameLogic::ItemCount(Engine& Runtime, GameValue ItemIndex)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	const GameValue SelectedSlot =
		Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameSelectedSlot);

	if (ItemIndex >= Runtime.Length(Runtime.Static(Kind::Consumable, Shared::ConsumableChoices)))
	{
		return -1;
	}

	return Runtime.At(
		Runtime.At(Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameItemCounts),
			SelectedSlot),
		ItemIndex);
}

GameValue SaveGameLogic::ItemValue(Engine& Runtime, GameValue Item)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	const GameValue SelectedSlot =
		Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameSelectedSlot);

	for (GameValue RowIndex = 0;
		RowIndex < Runtime.Length(Runtime.At(Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance),
												 FieldId::SaveGameEquipped),
					   SelectedSlot));
		RowIndex = IntMath::Add(RowIndex, 1))
	{
		if (Runtime.At(Runtime.At(Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance),
									  FieldId::SaveGameEquipped),
						   SelectedSlot),
				RowIndex) == Item)
		{
			return SelectedSlot;
		}
	}

	return -1;
}

GameValue SaveGameLogic::LevelAtSlot(Engine& Runtime, GameValue Index)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	return Runtime.At(
		Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameLevels), Index);
}

bool SaveGameLogic::LoadHeroSlots(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	try
	{
		const GameValue Store =
			Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameStore);
		const GameValue Record = Runtime.ReadRecord(Store, 1);

		// A single zero byte marks an unused record.
		if (Runtime.Length(Record) == 1 && Runtime.At(Record, 0) == 0)
		{
			return false;
		}

		const GameValue ByteArrayInputStream = Runtime.New(Kind::ByteArrayInputStream);
		Runtime.OpenByteInput(ByteArrayInputStream, Record);
		const GameValue InputStream = Runtime.New(Kind::DataInputStream);
		Runtime.AttachStream(InputStream, ByteArrayInputStream);

		if (Runtime.Length(Record) < 2)
		{
			return false;
		}

		for (GameValue RecordIndex = 0; RecordIndex < Runtime.Static(Kind::SaveGame, Shared::SaveGameInitialSlot);
			RecordIndex = IntMath::Add(RecordIndex, 1))
		{
			const GameValue Instance =
				Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameSlotTimes);
			Runtime.SetAt(Instance, RecordIndex, Runtime.ReadLong(InputStream));
			const GameValue Occupied =
				Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameOccupied);
			Runtime.SetAt(Occupied, RecordIndex, int8_t(Runtime.ReadBoolean(InputStream)));
			const GameValue Instance2 =
				Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameProgress);
			Runtime.SetAt(Instance2, RecordIndex, int8_t(Runtime.ReadByte(InputStream)));
			const GameValue Instance3 =
				Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameGold);
			Runtime.SetAt(Instance3, RecordIndex, Runtime.ReadInt(InputStream));
			const GameValue Instance4 =
				Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameClasses);
			Runtime.SetAt(Instance4, RecordIndex, int8_t(Runtime.ReadByte(InputStream)));
			const GameValue Instance5 =
				Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameLevels);
			Runtime.SetAt(Instance5, RecordIndex, int8_t(Runtime.ReadByte(InputStream)));
			const GameValue Instance6 =
				Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameExperience);
			Runtime.SetAt(Instance6, RecordIndex, Runtime.ReadInt(InputStream));

			for (GameValue RecordIndex2 = 0; RecordIndex2 < 4; RecordIndex2 = IntMath::Add(RecordIndex2, 1))
			{
				const GameValue LoadHeroSlotsEntry =
					Runtime.At(Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance),
								   FieldId::SaveGameAttributes),
						RecordIndex);
				Runtime.SetAt(LoadHeroSlotsEntry, RecordIndex2, int16_t(Runtime.ReadShort(InputStream)));
			}

			for (GameValue RecordIndex3 = 0; RecordIndex3 < 5; RecordIndex3 = IntMath::Add(RecordIndex3, 1))
			{
				const GameValue LoadHeroSlotsEntry = Runtime.At(
					Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameEquipped),
					RecordIndex);
				const GameValue Equipment = Runtime.New(Kind::Equipment);
				EquipmentLogic::InitializeEquipmentFromDataInputStream(Runtime, Equipment, InputStream);
				Runtime.SetAt(LoadHeroSlotsEntry, RecordIndex3, Equipment);
			}

			for (GameValue RecordIndex4 = 0; RecordIndex4 < 10; RecordIndex4 = IntMath::Add(RecordIndex4, 1))
			{
				const GameValue LoadHeroSlotsEntry =
					Runtime.At(Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance),
								   FieldId::SaveGameSkillLevels),
						RecordIndex);
				Runtime.SetAt(LoadHeroSlotsEntry, RecordIndex4, int8_t(Runtime.ReadByte(InputStream)));
			}

			for (GameValue RecordIndex5 = 0; RecordIndex5 < 4; RecordIndex5 = IntMath::Add(RecordIndex5, 1))
			{
				const GameValue LoadHeroSlotsEntry = Runtime.At(
					Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameShortcuts),
					RecordIndex);
				Runtime.SetAt(LoadHeroSlotsEntry, RecordIndex5, int8_t(Runtime.ReadByte(InputStream)));
			}

			for (GameValue RecordIndex6 = 0; RecordIndex6 < 5; RecordIndex6 = IntMath::Add(RecordIndex6, 1))
			{
				const GameValue LoadHeroSlotsEntry = Runtime.At(
					Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameUnlocks),
					RecordIndex);
				Runtime.SetAt(LoadHeroSlotsEntry, RecordIndex6, int8_t(Runtime.ReadBoolean(InputStream)));
			}

			for (GameValue RecordIndex7 = 0; RecordIndex7 < 8; RecordIndex7 = IntMath::Add(RecordIndex7, 1))
			{
				const GameValue LoadHeroSlotsEntry =
					Runtime.At(Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance),
								   FieldId::SaveGameItemCounts),
						RecordIndex);
				Runtime.SetAt(LoadHeroSlotsEntry, RecordIndex7, int8_t(Runtime.ReadByte(InputStream)));
			}

			const GameValue Instance7 =
				Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameRewards);
			Runtime.SetAt(Instance7, RecordIndex, ItemRewardsLogic::ReadRecord(Runtime, InputStream));
			const GameValue Instance8 =
				Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameSlotDefaults);
			Runtime.SetAt(Instance8, RecordIndex, Runtime.ReadInt(InputStream));
		}

		const GameValue PrintStreamOut = Runtime.Static(Kind::System, Shared::SystemPrintStreamOut);
		const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

		const GameValue TextBuilder =
			Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::SaveGameLoadHeroSlotsLabel));
		Runtime.LogGameError(
			PrintStreamOut, Runtime.FinishText(Runtime.AppendNumber(TextBuilder, Runtime.Length(Record))));

		const GameValue PrintStreamOut2 = Runtime.Static(Kind::System, Shared::SystemPrintStreamOut);
		Runtime.LogGameError(PrintStreamOut2, Runtime.Intern(GameMessages::SaveGameLoadHeroSlotsLabel2));
		return true;
	}

	catch (const Fault& Error)
	{
		const GameValue CaughtException = Error.ExceptionHandle;

		if (!Runtime.Is(Error.ExceptionHandle, Kind::Exception))
		{
			throw;
		}

		Runtime.LogException(CaughtException);
		const GameValue PrintStreamOut = Runtime.Static(Kind::System, Shared::SystemPrintStreamOut);
		Runtime.LogGameError(PrintStreamOut, Runtime.Intern(GameMessages::SaveGameLoadHeroSlotsLabel3));
		return false;
	}
}

void SaveGameLogic::LoadInventory(Engine& Runtime, GameValue Index)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	try
	{
		const GameValue ByteArrayInputStream = Runtime.New(Kind::ByteArrayInputStream);
		const GameValue Store =
			Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameStore);
		Runtime.OpenByteInput(ByteArrayInputStream,
			Runtime.ReadRecord(
				Store, Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGameInventoryOrder), Index)));
		const GameValue InputStream = Runtime.New(Kind::DataInputStream);
		Runtime.AttachStream(InputStream, ByteArrayInputStream);
		const GameValue Instance = Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance);
		Runtime.SetField(Instance, FieldId::SaveGameInventory, InventoryLogic::ReadRecord(Runtime, InputStream, 8, 4));

		const GameValue PrintStreamOut = Runtime.Static(Kind::System, Shared::SystemPrintStreamOut);
		Runtime.LogGameError(PrintStreamOut, Runtime.Intern(GameMessages::SaveGameLoadInventoryLabel));
		return;
	}

	catch (const Fault& Error)
	{
		const GameValue CaughtException = Error.ExceptionHandle;

		if (!Runtime.Is(Error.ExceptionHandle, Kind::Exception))
		{
			throw;
		}

		Runtime.LogException(CaughtException);
		const GameValue PrintStreamOut = Runtime.Static(Kind::System, Shared::SystemPrintStreamOut);
		Runtime.LogGameError(PrintStreamOut, Runtime.Intern(GameMessages::SaveGameLoadInventoryLabel2));
		return;
	}
}

bool SaveGameLogic::LoadReserveInventory(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	try
	{
		const GameValue Store =
			Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameStore);
		const GameValue Record = Runtime.ReadRecord(Store, 6);

		// A single zero byte marks an unused record.
		if (Runtime.Length(Record) == 1 && Runtime.At(Record, 0) == 0)
		{
			return false;
		}

		const GameValue ByteArrayInputStream = Runtime.New(Kind::ByteArrayInputStream);
		Runtime.OpenByteInput(ByteArrayInputStream, Record);
		const GameValue InputStream = Runtime.New(Kind::DataInputStream);
		Runtime.AttachStream(InputStream, ByteArrayInputStream);
		const GameValue Instance = Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance);
		Runtime.SetField(
			Instance, FieldId::SaveGameReserveInventory, InventoryLogic::ReadRecord(Runtime, InputStream, 8, 4));

		const GameValue PrintStreamOut = Runtime.Static(Kind::System, Shared::SystemPrintStreamOut);
		Runtime.LogGameError(PrintStreamOut, Runtime.Intern(GameMessages::SaveGameLoadReserveInventoryLabel));
		return true;
	}

	catch (const Fault& Error)
	{
		if (!Runtime.Is(Error.ExceptionHandle, Kind::Exception))
		{
			throw;
		}

		const GameValue PrintStreamOut = Runtime.Static(Kind::System, Shared::SystemPrintStreamOut);
		Runtime.LogGameError(PrintStreamOut, Runtime.Intern(GameMessages::SaveGameLoadReserveInventoryLabel2));
		return false;
	}
}

bool SaveGameLogic::LoadRewardData(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	try
	{
		const GameValue Store =
			Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameStore);
		const GameValue Record = Runtime.ReadRecord(Store, 7);

		// A single zero byte marks an unused record.
		if (Runtime.Length(Record) == 1 && Runtime.At(Record, 0) == 0)
		{
			return false;
		}

		const GameValue ByteArrayInputStream = Runtime.New(Kind::ByteArrayInputStream);
		Runtime.OpenByteInput(ByteArrayInputStream, Record);
		const GameValue InputStream = Runtime.New(Kind::DataInputStream);
		Runtime.AttachStream(InputStream, ByteArrayInputStream);
		UpgradeRatesLogic::ReadRecord(Runtime, InputStream);

		const GameValue PrintStreamOut = Runtime.Static(Kind::System, Shared::SystemPrintStreamOut);
		Runtime.LogGameError(PrintStreamOut, Runtime.Intern(GameMessages::SaveGameLoadRewardDataLabel));
		return true;
	}

	catch (const Fault& Error)
	{
		const GameValue CaughtException = Error.ExceptionHandle;

		if (!Runtime.Is(Error.ExceptionHandle, Kind::Exception))
		{
			throw;
		}

		Runtime.LogException(CaughtException);
		const GameValue PrintStreamOut = Runtime.Static(Kind::System, Shared::SystemPrintStreamOut);
		Runtime.LogGameError(PrintStreamOut, Runtime.Intern(GameMessages::SaveGameLoadRewardDataLabel2));
		return false;
	}
}

void SaveGameLogic::LoadSlot(Engine& Runtime, GameValue Index)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	Runtime.SetField(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameSelectedSlot, Index);
	const GameValue LoadSlotEntry = Runtime.At(
		Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameClasses), Index);
	const GameValue Instance = Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance);
	Runtime.SetField(Instance, FieldId::SaveGameStats, HeroStatsLogic::CreateHeroStats(Runtime, LoadSlotEntry));
	HeroStatsLogic::Recalculate(
		Runtime, Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameStats));
}

GameValue SaveGameLogic::ReadItemRewards(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	const GameValue SelectedSlot =
		Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameSelectedSlot);
	return Runtime.At(Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameRewards),
		SelectedSlot);
}

void SaveGameLogic::ResetInventory(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	const GameValue Instance = Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance);
	Runtime.SetField(Instance, FieldId::SaveGameInventory, InventoryLogic::CreateInventory(Runtime, 8, 4));
}

void SaveGameLogic::ResetSkill(Engine& Runtime, GameValue SkillIndex, GameValue)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	const GameValue ResetSkillStep = 0;

	const GameValue SelectedSlot =
		Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameSelectedSlot);
	const GameValue ResetSkillEntry = Runtime.At(
		Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameSkillLevels),
		SelectedSlot);
	Runtime.SetAt(ResetSkillEntry, SkillIndex, int8_t(ResetSkillStep));
}

void SaveGameLogic::SaveHeroSlots(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	try
	{
		const GameValue ByteArrayOutputStream = Runtime.New(Kind::ByteArrayOutputStream);
		Runtime.OpenByteOutput(ByteArrayOutputStream);
		const GameValue OutputStream = Runtime.New(Kind::DataOutputStream);
		Runtime.AttachStream(OutputStream, ByteArrayOutputStream);
		const GameValue Instance =
			Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameSlotTimes);
		const GameValue SelectedSlot =
			Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameSelectedSlot);
		Runtime.SetAt(Instance, SelectedSlot, Runtime.GameTime());

		for (GameValue RecordIndex = 0; RecordIndex < Runtime.Static(Kind::SaveGame, Shared::SaveGameInitialSlot);
			RecordIndex = IntMath::Add(RecordIndex, 1))
		{
			Runtime.WriteLong(OutputStream,
				Runtime.At(
					Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameSlotTimes),
					RecordIndex));
			Runtime.WriteBoolean(OutputStream,
				Runtime.At(
					Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameOccupied),
					RecordIndex));
			Runtime.WriteByte(OutputStream,
				Runtime.At(
					Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameProgress),
					RecordIndex));
			Runtime.WriteInt(OutputStream,
				Runtime.At(
					Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameGold),
					RecordIndex));
			Runtime.WriteByte(OutputStream,
				Runtime.At(
					Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameClasses),
					RecordIndex));
			Runtime.WriteByte(OutputStream,
				Runtime.At(
					Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameLevels),
					RecordIndex));
			Runtime.WriteInt(OutputStream,
				Runtime.At(Runtime.Field(
							   Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameExperience),
					RecordIndex));

			for (GameValue RecordIndex2 = 0; RecordIndex2 < 4; RecordIndex2 = IntMath::Add(RecordIndex2, 1))
			{
				Runtime.WriteShort(OutputStream,
					Runtime.At(Runtime.At(Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance),
											  FieldId::SaveGameAttributes),
								   RecordIndex),
						RecordIndex2));
			}

			for (GameValue RecordIndex3 = 0; RecordIndex3 < 5; RecordIndex3 = IntMath::Add(RecordIndex3, 1))
			{
				EquipmentLogic::WriteRecord(Runtime,
					Runtime.At(Runtime.At(Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance),
											  FieldId::SaveGameEquipped),
								   RecordIndex),
						RecordIndex3),
					OutputStream);
			}

			for (GameValue RecordIndex4 = 0; RecordIndex4 < 10; RecordIndex4 = IntMath::Add(RecordIndex4, 1))
			{
				Runtime.WriteByte(OutputStream,
					Runtime.At(Runtime.At(Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance),
											  FieldId::SaveGameSkillLevels),
								   RecordIndex),
						RecordIndex4));
			}

			for (GameValue RecordIndex5 = 0; RecordIndex5 < 4; RecordIndex5 = IntMath::Add(RecordIndex5, 1))
			{
				Runtime.WriteByte(OutputStream,
					Runtime.At(Runtime.At(Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance),
											  FieldId::SaveGameShortcuts),
								   RecordIndex),
						RecordIndex5));
			}

			for (GameValue RecordIndex6 = 0; RecordIndex6 < 5; RecordIndex6 = IntMath::Add(RecordIndex6, 1))
			{
				Runtime.WriteBoolean(OutputStream,
					Runtime.At(Runtime.At(Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance),
											  FieldId::SaveGameUnlocks),
								   RecordIndex),
						RecordIndex6));
			}

			for (GameValue RecordIndex7 = 0; RecordIndex7 < 8; RecordIndex7 = IntMath::Add(RecordIndex7, 1))
			{
				Runtime.WriteByte(OutputStream,
					Runtime.At(Runtime.At(Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance),
											  FieldId::SaveGameItemCounts),
								   RecordIndex),
						RecordIndex7));
			}

			ItemRewardsLogic::WriteRecord(Runtime,
				Runtime.At(
					Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameRewards),
					RecordIndex),
				OutputStream);
			Runtime.WriteInt(OutputStream,
				Runtime.At(Runtime.Field(
							   Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameSlotDefaults),
					RecordIndex));
		}

		const GameValue Bytes = Runtime.WrittenBytes(ByteArrayOutputStream);
		const GameValue PrintStreamOut = Runtime.Static(Kind::System, Shared::SystemPrintStreamOut);
		const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

		const GameValue TextBuilder =
			Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::SaveGameSaveHeroSlotsLabel));
		Runtime.LogGameError(
			PrintStreamOut, Runtime.FinishText(Runtime.AppendNumber(TextBuilder, Runtime.Length(Bytes))));
		const GameValue Store =
			Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameStore);
		Runtime.ReplaceRecord(Store, 1, Bytes, 0, Runtime.Length(Bytes));

		const GameValue PrintStreamOut2 = Runtime.Static(Kind::System, Shared::SystemPrintStreamOut);
		Runtime.LogGameError(PrintStreamOut2, Runtime.Intern(GameMessages::SaveGameSaveHeroSlotsLabel2));
		return;
	}

	catch (const Fault& Error)
	{
		const GameValue CaughtException = Error.ExceptionHandle;

		if (!Runtime.Is(Error.ExceptionHandle, Kind::Exception))
		{
			throw;
		}

		Runtime.LogException(CaughtException);
		const GameValue PrintStreamOut = Runtime.Static(Kind::System, Shared::SystemPrintStreamOut);
		Runtime.LogGameError(PrintStreamOut, Runtime.Intern(GameMessages::SaveGameSaveHeroSlotsLabel3));
		return;
	}
}

void SaveGameLogic::SaveInventory(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	try
	{
		const GameValue ByteArrayOutputStream = Runtime.New(Kind::ByteArrayOutputStream);
		Runtime.OpenByteOutput(ByteArrayOutputStream);
		const GameValue OutputStream = Runtime.New(Kind::DataOutputStream);
		Runtime.AttachStream(OutputStream, ByteArrayOutputStream);
		InventoryLogic::WriteRecord(Runtime,
			Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameInventory),
			OutputStream);
		const GameValue Bytes = Runtime.WrittenBytes(ByteArrayOutputStream);
		const GameValue Store =
			Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameStore);
		const GameValue InventoryOrder = Runtime.Static(Kind::SaveGame, Shared::SaveGameInventoryOrder);
		const GameValue InstanceEntry = Runtime.At(InventoryOrder,
			Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameSelectedSlot));
		Runtime.ReplaceRecord(Store, InstanceEntry, Bytes, 0, Runtime.Length(Bytes));

		const GameValue PrintStreamOut = Runtime.Static(Kind::System, Shared::SystemPrintStreamOut);
		Runtime.LogGameError(PrintStreamOut, Runtime.Intern(GameMessages::SaveGameSaveInventoryLabel));
		return;
	}

	catch (const Fault& Error)
	{
		if (!Runtime.Is(Error.ExceptionHandle, Kind::Exception))
		{
			throw;
		}

		const GameValue PrintStreamOut = Runtime.Static(Kind::System, Shared::SystemPrintStreamOut);
		Runtime.LogGameError(PrintStreamOut, Runtime.Intern(GameMessages::SaveGameSaveInventoryLabel2));
		return;
	}
}

void SaveGameLogic::SaveReserveInventory(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	try
	{
		const GameValue ByteArrayOutputStream = Runtime.New(Kind::ByteArrayOutputStream);
		Runtime.OpenByteOutput(ByteArrayOutputStream);
		const GameValue OutputStream = Runtime.New(Kind::DataOutputStream);
		Runtime.AttachStream(OutputStream, ByteArrayOutputStream);
		InventoryLogic::WriteRecord(Runtime,
			Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameReserveInventory),
			OutputStream);
		const GameValue Bytes = Runtime.WrittenBytes(ByteArrayOutputStream);
		const GameValue Store =
			Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameStore);
		Runtime.ReplaceRecord(Store, 6, Bytes, 0, Runtime.Length(Bytes));

		const GameValue PrintStreamOut = Runtime.Static(Kind::System, Shared::SystemPrintStreamOut);
		Runtime.LogGameError(PrintStreamOut, Runtime.Intern(GameMessages::SaveGameSaveReserveInventoryLabel));
		return;
	}

	catch (const Fault& Error)
	{
		if (!Runtime.Is(Error.ExceptionHandle, Kind::Exception))
		{
			throw;
		}

		const GameValue PrintStreamOut = Runtime.Static(Kind::System, Shared::SystemPrintStreamOut);
		Runtime.LogGameError(PrintStreamOut, Runtime.Intern(GameMessages::SaveGameSaveReserveInventoryLabel2));
		return;
	}
}

GameValue SaveGameLogic::SelectedSlot(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	return Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameSelectedSlot);
}

void SaveGameLogic::SelectSlot(Engine& Runtime, GameValue Slot)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	const GameValue SelectedSlot =
		Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameSelectedSlot);
	Runtime.SetAt(
		Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameSlotDefaults),
		SelectedSlot,
		Slot);
}

void SaveGameLogic::SetAttribute(Engine& Runtime, GameValue AttributeIndex, GameValue Amount)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	const GameValue SelectedSlot =
		Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameSelectedSlot);
	const GameValue SetAttributeEntry =
		Runtime.At(Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameAttributes),
			SelectedSlot);
	Runtime.SetAt(SetAttributeEntry, AttributeIndex, int16_t(Amount));
}

void SaveGameLogic::SetDifficulty(Engine& Runtime, GameValue IntI)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	Runtime.SetField(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameDifficulty, IntI);
}

void SaveGameLogic::SetLevel(Engine& Runtime, GameValue NewLevel)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	const GameValue SelectedSlot =
		Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameSelectedSlot);
	const GameValue Instance =
		Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameLevels);
	Runtime.SetAt(Instance, SelectedSlot, int8_t(NewLevel));
}

void SaveGameLogic::SetProgress(Engine& Runtime, GameValue Progress)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	const GameValue SelectedSlot =
		Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameSelectedSlot);
	const GameValue Instance =
		Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameProgress);
	Runtime.SetAt(Instance, SelectedSlot, int8_t(Progress));
}

void SaveGameLogic::SetSelectedSlot(Engine& Runtime, GameValue IntH)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	Runtime.SetField(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameSelectedSlot, IntH);
}

void SaveGameLogic::SetShortcut(Engine& Runtime, GameValue ShortcutIndex, GameValue SkillIndex)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	const GameValue SelectedSlot =
		Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameSelectedSlot);

	for (GameValue RecordIndex = 0; RecordIndex < 4; RecordIndex = IntMath::Add(RecordIndex, 1))
	{
		if (Runtime.At(Runtime.At(Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance),
									  FieldId::SaveGameShortcuts),
						   SelectedSlot),
				RecordIndex) == SkillIndex)
		{
			Runtime.SetAt(Runtime.At(Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance),
										 FieldId::SaveGameShortcuts),
							  SelectedSlot),
				RecordIndex,
				int8_t(-1));
		}
	}

	const GameValue SetShortcutEntry =
		Runtime.At(Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameShortcuts),
			SelectedSlot);
	Runtime.SetAt(SetShortcutEntry, ShortcutIndex, int8_t(SkillIndex));
}

GameValue SaveGameLogic::Shortcut(Engine& Runtime, GameValue ShortcutIndex)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	const GameValue SelectedSlot =
		Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameSelectedSlot);
	return Runtime.At(
		Runtime.At(Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameShortcuts),
			SelectedSlot),
		ShortcutIndex);
}

GameValue SaveGameLogic::SkillLevel(Engine& Runtime, GameValue SkillIndex)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	const GameValue SelectedSlot =
		Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameSelectedSlot);
	return Runtime.At(Runtime.At(Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance),
									 FieldId::SaveGameSkillLevels),
						  SelectedSlot),
		SkillIndex);
}

GameValue SaveGameLogic::SlotName(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	const GameValue SelectedSlot =
		Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameSelectedSlot);

	if (Runtime.At(Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameClasses),
			SelectedSlot) >= 0)
	{
		const GameValue Instance =
			Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextClassNames);
		return Runtime.At(Instance,
			Runtime.At(
				Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameClasses),
				SelectedSlot));
	}

	return Runtime.Intern(GameMessages::GameLoopSetupDiagnosticsLabel);
}

GameValue SaveGameLogic::SlotOffset(Engine& Runtime, GameValue Slot)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	const GameValue TotalSlot = IntMath::Add(Slot, 1);
	return IntMath::Multiply(IntMath::Multiply(IntMath::Multiply(TotalSlot, TotalSlot), TotalSlot), 100);
}

GameValue SaveGameLogic::SlotValue(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	const GameValue SelectedSlot =
		Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameSelectedSlot);
	return Runtime.At(
		Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameSlotDefaults),
		SelectedSlot);
}

GameValue SaveGameLogic::StoredInventory(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	return Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameReserveInventory);
}

void SaveGameLogic::UnlockFlag(Engine& Runtime, GameValue FlagIndex)
{
	Frame Scope(Runtime, Kind::SaveGame, __FUNCTION__);

	const GameValue SelectedSlot =
		Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameSelectedSlot);
	Runtime.SetAt(
		Runtime.At(Runtime.Field(Runtime.Static(Kind::SaveGame, Shared::SaveGameInstance), FieldId::SaveGameUnlocks),
			SelectedSlot),
		FlagIndex,
		int8_t(1));
}
