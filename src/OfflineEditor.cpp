#include "OfflineEditor.h"
#include "Behavior.h"
#include <windows.h>

void OfflineEditor::Apply(Engine& Session) const
{
	if (!Hero || CurrentHero(Session) != Hero)
	{
		return;
	}

	// Only change edited values. Offline rewards may already have exceeded a shop stack limit.
	if (Values[0].Value != Values[0].Original)
	{
		SaveGameLogic::AddGold(Session, Values[0].Value - SaveGameLogic::Gold(Session));
	}

	if (Values[1].Value != Values[1].Original)
	{
		HeroStatsLogic::SetHealth(Session, Hero, std::max<GameValue>(1, Values[1].Value));
	}

	if (Values[2].Value != Values[2].Original)
	{
		HeroStatsLogic::SetMana(Session, Hero, Values[2].Value);
	}

	for (int Index = 0; Index < 3; ++Index)
	{
		const EditorRow& Row = Values[3 + Index];

		if (Row.Value != Row.Original)
		{
			SaveGameLogic::AddItemCount(Session, Index, Row.Value - SaveGameLogic::ItemCount(Session, Index));
		}
	}

	if (Session.AutoRevive() != bool(Values.back().Value))
	{
		Session.Reward(6);
	}
}

void OfflineEditor::Begin(Engine& Session)
{
	Selected = 0;
	Typing = false;
	Hero = CurrentHero(Session);

	if (!Hero)
	{
		return;
	}

	Values[0] = {DesktopMessages::EditorGold, SaveGameLogic::Gold(Session), INT32_MAX, 0};
	Values[1] = {DesktopMessages::EditorHealth,
		HeroStatsLogic::GetHealth(Session, Hero),
		HeroStatsLogic::GetMaxHealth(Session, Hero),
		0};
	Values[2] = {DesktopMessages::EditorMana,
		HeroStatsLogic::GetMana(Session, Hero),
		HeroStatsLogic::GetMaxMana(Session, Hero),
		0};
	const GameValue Names = Session.Static(Kind::Consumable, Shared::ConsumableChoices);
	const GameValue Limits = Session.Static(Kind::Consumable, Shared::ConsumableSelectionOrder);

	for (int Index = 0; Index < 3; ++Index)
	{
		Values[3 + Index] = {Session.ToString(Session.At(Names, Index)),
			SaveGameLogic::ItemCount(Session, Index),
			Session.At(Limits, Index),
			0};
	}

	Values.back() = {DesktopMessages::EditorRevive, Session.AutoRevive(), 1, 0};

	for (EditorRow& Row : Values)
	{
		Row.Original = Row.Value;
	}
}

void OfflineEditor::Edit(int Source, int Action)
{
	if (!Hero)
	{
		return;
	}

	EditorRow& Row = Values[Selected];
	const GameValue Minimum = Selected == 1 && Row.Limit > 0 ? 1 : 0;
	int Digit = -1;

	if (Source >= '0' && Source <= '9')
	{
		Digit = Source - '0';
	}
	else if (Source >= VK_NUMPAD0 && Source <= VK_NUMPAD9)
	{
		Digit = Source - VK_NUMPAD0;
	}

	if (Digit >= 0)
	{
		Row.Value = std::clamp<GameValue>((Typing ? Row.Value * 10 : 0) + Digit, Minimum, Row.Limit);
		Typing = true;
		return;
	}

	if (Source == VK_BACK)
	{
		Row.Value = std::max(Minimum, Row.Value / 10);
		Typing = true;
		return;
	}

	Typing = false;

	if (Action == Up || Action == Down)
	{
		Selected = (Selected + (Action == Up ? Values.size() - 1 : 1)) % Values.size();
	}
	else if (Action == Left || Action == Right)
	{
		const GameValue Step = Selected == 0 ? RewardRules::GoldPack : 1;
		Row.Value = std::clamp<GameValue>(Row.Value + (Action == Right ? Step : -Step), Minimum, Row.Limit);
	}
}

GameValue OfflineEditor::CurrentHero(Engine& Session)
{
	const GameValue Loop = GameLoopLogic::GetInstance(Session);

	if (!Loop || Session.Field(Loop, FieldId::GameLoopTransitionActive))
	{
		return 0;
	}

	const GameValue Scene = GameLoopLogic::CurrentScene(Session);

	if (!Scene || !Session.Is(Scene, Kind::Combat) || !CombatLogic::GetPlayer(Session, Scene))
	{
		return 0;
	}

	const GameValue Current = SaveGameLogic::CurrentHero(Session);
	return Current && HeroStatsLogic::GetHealth(Session, Current) > 0 ? Current : 0;
}
