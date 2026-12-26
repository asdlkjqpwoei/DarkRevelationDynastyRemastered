#include "Behavior.h"
#include "Desktop.h"
#include <charconv>
#include <sstream>

static bool ValidRules(const TrainerRules& Rules)
{
	for (const HeroBase& Hero : Rules.Heroes)
	{
		for (int Value : Hero.Attributes)
		{
			if (Value < 1 || Value > 999)
			{
				return false;
			}
		}

		for (size_t Index = 0; Index < Hero.Overrides.size(); ++Index)
		{
			const int Value = Hero.Overrides[Index];

			if (Value < -1 || Value > (Index >= 4 ? 100 : 32767) || (!Index && !Value))
			{
				return false;
			}
		}
	}

	for (const EquipmentBase& Item : Rules.Items)
	{
		if (Item.Level < 1 || Item.Level > 99 || Item.Power < 1 || Item.Power > 32767 || Item.Price < 0 ||
			Item.Price > INT32_MAX / 5)
		{
			return false;
		}
	}

	for (const SkillBase& Skill : Rules.Skills)
	{
		if (Skill.Level < 1 || Skill.Level > 99 || Skill.Cost < 0 || Skill.Cost > 32767 || Skill.Growth < 0 ||
			Skill.Growth > 127)
		{
			return false;
		}
	}

	for (const EffectCurve& Curve : Rules.Effects)
	{
		for (int Value : Curve)
		{
			if (Value < 0 || Value > 32767)
			{
				return false;
			}
		}
	}

	return true;
}

static bool ReadTrainerRules(std::istream& Input, TrainerRules& Rules)
{
	std::set<std::string> Seen;
	std::string Line;

	while (std::getline(Input, Line))
	{
		Line.erase(std::min(Line.find('#'), Line.size()));
		const size_t Start = Line.find_first_not_of(" \t\r");

		if (Start == std::string::npos)
		{
			continue;
		}

		const size_t Number = Line.find_first_of("0123456789", Start);
		const size_t Colon = Line.find(':');

		if (Number == std::string::npos || Colon == std::string::npos || Number >= Colon)
		{
			return false;
		}

		const std::string Key = Line.substr(Start, Number - Start);
		size_t Index = 0;
		const std::from_chars_result Result = std::from_chars(Line.data() + Number, Line.data() + Colon, Index);

		if (Result.ec != std::errc{} || Result.ptr != Line.data() + Colon ||
			!Seen.insert(Key + std::to_string(Index)).second)
		{
			return false;
		}

		std::istringstream Row(Line.substr(Colon + 1));
		char Token = 0;

		if (!(Row >> Token) || Token != '[')
		{
			return false;
		}

		std::vector<int> Values;
		int Value = 0;

		while (Row >> Value >> Token)
		{
			Values.push_back(Value);

			if (Token != ',')
			{
				break;
			}
		}

		if (!Row || Token != ']' || (Row >> Token))
		{
			return false;
		}

		if (Key == "Hero" && Index < Rules.Heroes.size() && Values.size() == 10)
		{
			HeroBase& Hero = Rules.Heroes[Index];
			std::copy_n(Values.begin(), 4, Hero.Attributes.begin());
			std::copy_n(Values.begin() + 4, 6, Hero.Overrides.begin());
		}
		else if (Key == "Item" && Index < Rules.Items.size() && Values.size() == 3)
		{
			Rules.Items[Index] = {Values[0], Values[1], Values[2]};
		}
		else if (Key == "Skill" && Index < Rules.Skills.size() && Values.size() == 3)
		{
			Rules.Skills[Index] = {Values[0], Values[1], Values[2]};
		}
		else if (Key == "Effect" && Index < Rules.Effects.size() && Values.size() == EffectCurve{}.size())
		{
			std::copy(Values.begin(), Values.end(), Rules.Effects[Index].begin());
		}
		else
		{
			return false;
		}
	}

	return Input.eof() && !Input.bad() && ValidRules(Rules);
}

// Summon Wolf and Summoning Master share a curve in the resource. Edits and resets are per skill.
static void SeparateSharedCurves(Engine& Runtime, GameValue Data)
{
	const GameValue Requirements = Runtime.Field(Data, FieldId::GameTextSkillRequirements);
	const GameValue Effects = Runtime.Field(Data, FieldId::GameTextSkillEffects);
	std::set<GameValue> Used;
	std::vector<GameValue> Extra;

	for (GameValue Skill = 0; Skill < Runtime.Length(Requirements); ++Skill)
	{
		const GameValue Channels = Runtime.At(Requirements, Skill);

		for (GameValue Index = 0; Index < Runtime.Length(Channels); ++Index)
		{
			const GameValue Row = Runtime.At(Channels, Index);

			if (Row < 0 || Used.insert(Row).second)
			{
				continue;
			}

			const GameValue Original = Runtime.At(Effects, Row);
			const GameValue Copy = Runtime.Array(Kind::ArrayOfShort, Runtime.Length(Original));
			Runtime.CopyRange(Original, 0, Copy, 0, Runtime.Length(Original));
			Runtime.SetAt(Channels, Index, Runtime.Length(Effects) + GameValue(Extra.size()));
			Extra.push_back(Copy);
		}
	}

	if (!Extra.empty())
	{
		const GameValue Count = Runtime.Length(Effects);
		const GameValue Expanded = Runtime.Array(Kind::ArrayOfObject, Count + GameValue(Extra.size()));
		Runtime.CopyRange(Effects, 0, Expanded, 0, Count);

		for (size_t Index = 0; Index < Extra.size(); ++Index)
		{
			Runtime.SetAt(Expanded, Count + GameValue(Index), Extra[Index]);
		}

		Runtime.SetField(Data, FieldId::GameTextSkillEffects, Expanded);
	}
}

static bool WriteTrainerRules(const Path& Folder, const TrainerRules& Defaults, const TrainerRules& Rules)
{
	const Path File = Folder / L"TableEdits.yaml";
	const Path Temporary = Folder / (L"TableEdits-" + std::to_wstring(GetCurrentProcessId()) + L".tmp");
	std::ofstream Output(Temporary);

	if (!Output)
	{
		return false;
	}

	Output << "# Hero: STR, DEX, INT, STA, HP, MP, attack, defense, critical, evasion (-1 = formula)\n"
		   << "# Item: power, level, price. Skill: level, cost, growth. Effect: levels 1-23.\n";

	for (size_t Index = 0; Index < Rules.Heroes.size(); ++Index)
	{
		const HeroBase& Hero = Rules.Heroes[Index];

		if (Hero != Defaults.Heroes[Index])
		{
			Output << "Hero" << Index << ": [";

			for (int Value : Hero.Attributes)
			{
				Output << Value << ", ";
			}

			for (size_t Field = 0; Field < Hero.Overrides.size(); ++Field)
			{
				Output << (Field ? ", " : "") << Hero.Overrides[Field];
			}

			Output << "]\n";
		}
	}

	for (size_t Index = 0; Index < Rules.Items.size(); ++Index)
	{
		const EquipmentBase& Item = Rules.Items[Index];

		if (Item != Defaults.Items[Index])
		{
			Output << "Item" << Index << ": [" << Item.Power << ", " << Item.Level << ", " << Item.Price << "]\n";
		}
	}

	for (size_t Index = 0; Index < Rules.Skills.size(); ++Index)
	{
		const SkillBase& Skill = Rules.Skills[Index];

		if (Skill != Defaults.Skills[Index])
		{
			Output << "Skill" << Index << ": [" << Skill.Level << ", " << Skill.Cost << ", " << Skill.Growth << "]\n";
		}
	}

	for (size_t Index = 0; Index < Rules.Effects.size(); ++Index)
	{
		const EffectCurve& Curve = Rules.Effects[Index];

		if (Curve != Defaults.Effects[Index])
		{
			Output << "Effect" << Index << ": [";

			for (size_t Level = 0; Level < Curve.size(); ++Level)
			{
				Output << (Level ? ", " : "") << Curve[Level];
			}

			Output << "]\n";
		}
	}

	Output.close();

	if (!Output || !MoveFileExW(Temporary.c_str(), File.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
	{
		DeleteFileW(Temporary.c_str());
		return false;
	}

	return true;
}

void Engine::AdvanceBattleAnimation(GameValue Actor)
{
	if (Speeds == CombatSpeeds{} || !Is(Actor, Kind::HeroActor))
	{
		AnimatedObjectLogic::Tick(*this, Actor);
		return;
	}

	const GameValue Action = AnimatedObjectLogic::GetAction(*this, Actor);
	const GameValue Scene = BattleObjectLogic::GetCombat(*this, Actor);

	if (!Scene || CombatLogic::GetPlayer(*this, Scene) != Actor || Action == 0 || Action == 2 ||
		Field(Actor, FieldId::AnimatedObjectSkipTick))
	{
		AnimatedObjectLogic::Tick(*this, Actor);
		return;
	}

	// Attack chains start at 3. Each profession registers its first cast after the last normal attack.
	const int FirstCast = Is(Actor, Kind::CurseHero) ? CombatRules::CurseHeroStrength
		: Is(Actor, Kind::AimingHero)                ? CombatRules::AimingHeroStrength
		: Is(Actor, Kind::CurseCaster)               ? CombatRules::CurseCasterStrength
													 : CombatRules::SkillHeroStrength;
	const int Channel = Action == 1 ? 1 : Action < FirstCast ? 0 : 2;
	const int Bonus = Channel == 1 ? Speeds.Movement : Channel == 0 ? Speeds.Attack : Speeds.Cast;
	int& Remainder = AnimationRemainders[Channel];
	const int Steps = 1 + (Remainder + Bonus) / 100;
	Remainder = (Remainder + Bonus) % 100;

	// Visit every frame callback in order, without repeating cooldowns, enemies or spawned effects.
	for (int Step = 0; Step < Steps; ++Step)
	{
		AnimatedObjectLogic::Tick(*this, Actor);

		if (AnimatedObjectLogic::GetAction(*this, Actor) != Action || Field(Actor, FieldId::AnimatedObjectSkipTick))
		{
			break;
		}

		if (Channel == 0 && Step + 1 < Steps &&
			(Field(GameLoopLogic::GetInstance(*this), FieldId::GameLoopHeld) & 16) &&
			Behavior::CombatCanAct(*this, Scene))
		{
			Behavior::BattleUnitAttack(*this, Actor);

			if (AnimatedObjectLogic::GetAction(*this, Actor) != Action)
			{
				break;
			}
		}
	}
}

void Engine::ApplyHeroBase(GameValue Hero)
{
	const size_t Profession = size_t(Field(Hero, FieldId::HeroStatsClassIndex));

	if (Profession >= CurrentRules.Heroes.size())
	{
		return;
	}

	constexpr int Fields[] = {FieldId::HeroStatsBaseHealth,
		FieldId::HeroStatsMaxMana,
		FieldId::HeroStatsBaseAttack,
		FieldId::HeroStatsBaseDefense,
		FieldId::HeroStatsBaseStatFour,
		FieldId::HeroStatsBaseStatFive};
	const HeroBase& Base = CurrentRules.Heroes[Profession];

	for (size_t Index = 0; Index < Base.Overrides.size(); ++Index)
	{
		const int Value = Base.Overrides[Index];

		if (Value >= 0)
		{
			SetField(Hero, Fields[Index], Index == 1 ? Value * 100 : Value);
		}
	}

	HeroStatsLogic::SetMana(*this, Hero, HeroStatsLogic::GetMana(*this, Hero));
}

GameValue Engine::ClassHealthBonus(GameValue Profession, GameValue Original) const
{
	return size_t(Profession) < CurrentRules.Heroes.size() && CurrentRules.Heroes[Profession].Overrides[0] >= 0
		? 0
		: Original;
}

void Engine::LoadTrainerRules()
{
	const GameValue Data = Static(Kind::GameText, Shared::GameTextInstance);
	SeparateSharedCurves(*this, Data);
	const GameValue Attributes = Field(Data, FieldId::GameTextSkillLookup);
	const GameValue Powers = Field(Data, FieldId::GameTextUpgradePercentages);
	const GameValue Costs = Field(Data, FieldId::GameTextSkillCosts);
	const GameValue Effects = Field(Data, FieldId::GameTextSkillEffects);
	OriginalRules = {};

	for (GameValue Index = 0; Index < Length(Attributes); ++Index)
	{
		HeroBase Base;

		for (size_t Stat = 0; Stat < Base.Attributes.size(); ++Stat)
		{
			Base.Attributes[Stat] = int(At(At(Attributes, Index), Stat));
		}

		OriginalRules.Heroes.push_back(Base);
	}

	for (GameValue Index = 0; Index < Length(Powers); ++Index)
	{
		OriginalRules.Items.push_back({int(At(Powers, Index)),
			int(At(Field(Data, FieldId::GameTextEquipmentLevels), Index)),
			int(At(Field(Data, FieldId::GameTextEquipmentPrices), Index))});
	}

	for (GameValue Index = 0; Index < Length(Costs); ++Index)
	{
		OriginalRules.Skills.push_back({int(At(Field(Data, FieldId::GameTextSkillLevels), Index)),
			int(At(Costs, Index)),
			int(At(Field(Data, FieldId::GameTextSkillCostFactors), Index))});
	}

	for (GameValue Index = 0; Index < Length(Effects); ++Index)
	{
		EffectCurve Curve{};

		for (size_t Level = 0; Level < Curve.size(); ++Level)
		{
			Curve[Level] = int(At(At(Effects, Index), Level));
		}

		OriginalRules.Effects.push_back(Curve);
	}

	CurrentRules = OriginalRules;
	TrainerFileValid = true;
	const Path File = Host.Folder() / L"TableEdits.yaml";
	std::error_code Error;
	const uintmax_t Size = std::filesystem::file_size(File, Error);

	if (Error == std::errc::no_such_file_or_directory)
	{
		return;
	}

	TrainerRules Loaded = OriginalRules;
	std::ifstream Input(File);
	TrainerFileValid = !Error && Size <= 262144 && Input && ReadTrainerRules(Input, Loaded);

	if (TrainerFileValid)
	{
		ApplyTrainerRules(Loaded);
	}
	else
	{
		Host.Log(DesktopMessages::EditorFileError);
	}
}

GameValue Engine::MovementDistance(GameValue Actor, GameValue Direction, GameValue Distance)
{
	if (!Speeds.Movement || !Is(Actor, Kind::HeroActor))
	{
		return Distance;
	}

	const GameValue Scene = BattleObjectLogic::GetCombat(*this, Actor);

	if (!Scene || CombatLogic::GetPlayer(*this, Scene) != Actor)
	{
		return Distance;
	}

	int& Remainder = MovementRemainders[Direction & 1];
	const GameValue Scaled = Distance * (100 + Speeds.Movement) + Remainder;
	Remainder = int(Scaled % 100);
	return Scaled / 100;
}

void Engine::ApplyTrainerRules(const TrainerRules& Rules)
{
	const GameValue Data = Static(Kind::GameText, Shared::GameTextInstance);

	for (size_t Index = 0; Index < Rules.Heroes.size(); ++Index)
	{
		const GameValue Row = At(Field(Data, FieldId::GameTextSkillLookup), Index);

		for (size_t Stat = 0; Stat < Rules.Heroes[Index].Attributes.size(); ++Stat)
		{
			SetAt(Row, Stat, Rules.Heroes[Index].Attributes[Stat]);
		}
	}

	for (size_t Index = 0; Index < Rules.Items.size(); ++Index)
	{
		const EquipmentBase& Item = Rules.Items[Index];
		SetAt(Field(Data, FieldId::GameTextUpgradePercentages), Index, Item.Power);
		SetAt(Field(Data, FieldId::GameTextEquipmentLevels), Index, Item.Level);
		SetAt(Field(Data, FieldId::GameTextEquipmentPrices), Index, Item.Price);
	}

	for (size_t Index = 0; Index < Rules.Skills.size(); ++Index)
	{
		const SkillBase& Skill = Rules.Skills[Index];
		SetAt(Field(Data, FieldId::GameTextSkillLevels), Index, Skill.Level);
		SetAt(Field(Data, FieldId::GameTextSkillCosts), Index, Skill.Cost);
		SetAt(Field(Data, FieldId::GameTextSkillCostFactors), Index, Skill.Growth);
	}

	for (size_t Index = 0; Index < Rules.Effects.size(); ++Index)
	{
		const GameValue Row = At(Field(Data, FieldId::GameTextSkillEffects), Index);

		for (size_t Level = 0; Level < Rules.Effects[Index].size(); ++Level)
		{
			SetAt(Row, Level, Rules.Effects[Index][Level]);
		}
	}

	CurrentRules = Rules;
}

bool Engine::CommitTrainerRules(const TrainerRules& Rules)
{
	if (Rules == CurrentRules)
	{
		return true;
	}

	if (!TrainerFileValid || !ValidRules(Rules) || !WriteTrainerRules(Host.Folder(), OriginalRules, Rules))
	{
		return false;
	}

	ApplyTrainerRules(Rules);
	return true;
}

void Engine::SetCombatSpeeds(const CombatSpeeds& Values)
{
	Speeds = Values;
	AnimationRemainders = {};
	MovementRemainders = {};
}
