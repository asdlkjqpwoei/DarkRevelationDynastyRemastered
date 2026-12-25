#include "Behavior.h"
#include "Symbols.h"
#include "IntegerMath.h"
#include <algorithm>

void CombatTutorialLogic::AdvanceLesson(Engine& Runtime, GameValue Scene)
{
	GameValue* Live[] = {&Scene};
	Frame Scope(Runtime, Scene, __FUNCTION__, Live);

	GameValue Lesson = Runtime.Field(Scene, FieldId::CombatTutorialLesson);
	GameValue Remaining = Runtime.Field(Scene, FieldId::CombatTutorialRemainingTicks);

	if (Runtime.At(Remaining, Lesson) > 0 || Lesson >= SkillLesson)
	{
		return;
	}

	++Lesson;
	Runtime.SetField(Scene, FieldId::CombatTutorialLesson, Lesson);

	if (Lesson == SkillLesson)
	{
		GameValue Stats = SaveGameLogic::CurrentHero(Runtime);
		GameValue Skill = HeroStatsLogic::GetSkillAt(Runtime, Stats, 0);
		HeroStatsLogic::LearnSkill(Runtime, Stats, Skill);
	}
}

void CombatTutorialLogic::AwardDrops(Engine& Runtime, GameValue Self, GameValue IncomingCombatActor)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

bool CombatTutorialLogic::CanAwardDrops(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return false;
}

GameValue CombatTutorialLogic::CreateHud(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue InventoryImages = Runtime.New(Kind::InventoryImages);
	InventoryImagesLogic::InitializeInventoryImages(Runtime, InventoryImages, Self);
	return InventoryImages;
}

GameValue CombatTutorialLogic::CreateMap(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue MapObject = Runtime.New(Kind::MapObject);
	MapObjectLogic::InitializeMapObject(
		Runtime, MapObject, Self, Runtime.Intern(GameMessages::CombatTutorialSetupMapLabel));
	return MapObject;
}

GameValue CombatTutorialLogic::CreateMapObject(Engine& Runtime,
	GameValue Scene,
	GameValue Name,
	GameValue RoomIndex,
	GameValue WorldX,
	GameValue WorldY,
	GameValue ActionIndex,
	GameValue Facing)
{
	GameValue* Live[] = {&Scene, &Name};
	Frame Scope(Runtime, Scene, __FUNCTION__, Live);

	// The tutorial arena has no exit until all four enemies are defeated.
	if (Runtime.TextEquals(Name, Runtime.Intern(GameMessages::MovementTargetSetupAnimatedObjectLabel2)) ||
		Runtime.TextEquals(Name, Runtime.Intern(GameMessages::MovementTargetSetupAnimatedObjectLabel)))
	{
		return 0;
	}

	return CombatLogic::CreateAnimatedObject(Runtime, Scene, Name, RoomIndex, WorldX, WorldY, ActionIndex, Facing);
}

void CombatTutorialLogic::Draw(Engine& Runtime, GameValue Scene, GameValue Context)
{
	GameValue* Live[] = {&Scene};
	Frame Scope(Runtime, Scene, __FUNCTION__, Live);

	if (!PanelStackLogic::IsEmptyChildren(Runtime, SceneLogic::GetPanels(Runtime, Scene)))
	{
		CombatLogic::Draw(Runtime, Scene, Context);
		return;
	}

	GameValue Step = Runtime.Field(Scene, FieldId::CombatTutorialPhase);
	GameValue Width = GameLoopLogic::ScreenWidth(Runtime);

	if (Step == Practice)
	{
		GameValue Lesson = Runtime.Field(Scene, FieldId::CombatTutorialLesson);
		const GameValue Instructions = Runtime.Field(Scene, FieldId::CombatTutorialInstructions);
		const GameValue Keys = Runtime.Field(Scene, FieldId::CombatTutorialKeyLabels);
		const GameValue Wrapped = Runtime.Field(Scene, FieldId::CombatTutorialWrappedHints);
		const GameValue Prompt = Runtime.Hint(Runtime.ToString(Runtime.At(Instructions, Lesson)));

		if (Runtime.At(Keys, Lesson) != Prompt)
		{
			Runtime.SetAt(Keys, Lesson, Prompt);
			Runtime.SetAt(Wrapped,
				Lesson,
				TextLayoutLogic::WrapWithFont(Runtime, Prompt, DrawingContextLogic::GetFont(Runtime), Width - 32));
		}

		const GameValue Lines = Runtime.At(Wrapped, Lesson);
		InterfaceSkinLogic::Draw7(
			Runtime, Context, 0, LayoutRules::CombatTutorialDraw7Y, Width, LayoutRules::CombatTutorialDraw7OriginY);
		DrawingContextLogic::SetColor(Runtime, Context, RenderColors::White);
		DrawingContextLogic::DrawString(Runtime,
			Context,
			Runtime.Intern(GameMessages::CombatTutorialDrawLabel),
			LayoutRules::CombatTutorialDrawStringX,
			LayoutRules::CombatTutorialDrawStringY,
			20);

		for (GameValue Line = 0; Line < Runtime.Length(Lines); ++Line)
		{
			DrawingContextLogic::DrawString(Runtime, Context, Runtime.At(Lines, Line), 16, 102 + Line * 20, 20);
		}

		DrawingContextLogic::SetColor(Runtime, Context, RenderColors::HintBorder);
		DrawingContextLogic::FillRectangle(Runtime, Context, 16, 133, Width - 32, 3);
		const GameValue Remaining = Runtime.At(Runtime.Field(Scene, FieldId::CombatTutorialRemainingTicks), Lesson);
		const GameValue Done =
			Lesson == SkillLesson ? Runtime.Field(Scene, FieldId::CombatTutorialSkillTriggered) * 8 : 8 - Remaining;
		DrawingContextLogic::SetColor(Runtime, Context, RenderColors::HintText);
		DrawingContextLogic::FillRectangle(Runtime, Context, 16, 133, (Width - 32) * Done / 8, 3);
	}
	else if (Step == Countdown)
	{
		InterfaceSkinLogic::Draw7(Runtime,
			Context,
			0,
			LayoutRules::CombatTutorialDraw7Y,
			Width,
			LayoutRules::CombatTutorialDraw7OriginYStep2);
		DrawingContextLogic::SetColor(Runtime, Context, RenderColors::White);
		DrawingContextLogic::DrawString(Runtime,
			Context,
			Runtime.Field(Scene, FieldId::CombatTutorialObjective),
			Width / 2,
			LayoutRules::CombatTutorialDrawStringYStep2,
			17);
	}
	else if (Step == OpenMenu)
	{
		InterfaceSkinLogic::Draw7(
			Runtime, Context, 0, LayoutRules::CombatTutorialDraw7Y, Width, LayoutRules::CombatTutorialDraw7OriginY);
		DrawingContextLogic::SetColor(Runtime, Context, -1);
		DrawingContextLogic::DrawString(Runtime,
			Context,
			Runtime.Hint(GameMessages::CombatTutorialDrawLabel2),
			16,
			LayoutRules::CombatTutorialDrawStringY,
			20);
		DrawingContextLogic::DrawString(Runtime,
			Context,
			Runtime.Intern(GameMessages::CombatTutorialDrawLabel3),
			16,
			LayoutRules::CombatTutorialDrawStringYStep3,
			20);
		DrawingContextLogic::DrawString(Runtime,
			Context,
			Runtime.Intern(GameMessages::CombatTutorialDrawLabel4),
			16,
			LayoutRules::CombatTutorialDrawStringYStep4,
			20);
	}

	CombatLogic::Draw(Runtime, Scene, Context);
}

void CombatTutorialLogic::EnemyDefeated(Engine& Runtime, GameValue Scene, GameValue IncomingCombatActor)
{
	GameValue* Live[] = {&Scene};
	Frame Scope(Runtime, Scene, __FUNCTION__, Live);

	CombatLogic::OnActorRemoved(Runtime, Scene, IncomingCombatActor);
	GameValue Remaining = Runtime.Field(Scene, FieldId::CombatTutorialEnemyCount) - 1;
	Runtime.SetField(Scene, FieldId::CombatTutorialEnemyCount, Remaining);

	if (Remaining <= 0)
	{
		GameValue Story = SaveGameLogic::CurrentClass(Runtime) < 2 ? 3 : 29;
		GameValue Next = Runtime.New(Kind::StoryScene);
		StorySceneLogic::InitializeStoryScene(Runtime, Next, Story, 0);
		GameLoopLogic::RequestScene(Runtime, Next);
	}
}

GameValue CombatTutorialLogic::GetMenu(Engine& Runtime, GameValue Scene)
{
	GameValue* Live[] = {&Scene};
	Frame Scope(Runtime, Scene, __FUNCTION__, Live);
	GameValue Step = Runtime.Field(Scene, FieldId::CombatTutorialPhase);

	if (Step == Practice)
	{
		GameValue Menu = Runtime.New(Kind::GameMenu);
		GameMenuLogic::InitializeGameMenu(Runtime, Menu, 1);
		return Menu;
	}

	if (Step == OpenMenu)
	{
		Runtime.SetField(Scene, FieldId::CombatTutorialMenuOpened, 1);
	}

	return CombatLogic::GetMenu(Runtime, Scene);
}

bool CombatTutorialLogic::HandleHeldKey(Engine& Runtime, GameValue Scene, GameValue Button)
{
	GameValue* Live[] = {&Scene};
	Frame Scope(Runtime, Scene, __FUNCTION__, Live);

	GameValue Step = Runtime.Field(Scene, FieldId::CombatTutorialPhase);
	bool Confirm = Button == 16 || Button == 32 || Button == 8192;

	if (Step == Welcome && Confirm)
	{
		CombatTutorialLogic::SetPhase(Runtime, Scene, Practice);
	}
	else if (Step == LevelUp && Confirm)
	{
		CombatTutorialLogic::SetPhase(Runtime, Scene, OpenMenu);
		Runtime.SetField(Scene, FieldId::CombatTutorialBattleStartTime, LongMath::Add(Runtime.GameTime(), 2000));
	}
	else if (Step == Practice)
	{
		int Lesson = LessonForButton(Button);

		if (Lesson >= 0 && Lesson == Runtime.Field(Scene, FieldId::CombatTutorialLesson))
		{
			GameValue Remaining = Runtime.Field(Scene, FieldId::CombatTutorialRemainingTicks);
			Runtime.SetAt(Remaining, Lesson, std::max<GameValue>(0, Runtime.At(Remaining, Lesson) - 1));
			CombatTutorialLogic::AdvanceLesson(Runtime, Scene);
		}
	}

	return CombatLogic::HandleHeldKey(Runtime, Scene, Button);
}

bool CombatTutorialLogic::HandleKey(Engine& Runtime, GameValue Scene, GameValue Button)
{
	GameValue* Live[] = {&Scene};
	Frame Scope(Runtime, Scene, __FUNCTION__, Live);

	if (Runtime.Field(Scene, FieldId::CombatTutorialPhase) == Practice &&
		Runtime.Field(Scene, FieldId::CombatTutorialLesson) == SkillLesson && Button == 262144)
	{
		Runtime.SetField(Scene, FieldId::CombatTutorialSkillTriggered, 1);
	}

	return CombatLogic::HandleKey(Runtime, Scene, Button);
}

void CombatTutorialLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::CombatTutorial, __FUNCTION__);

	const GameValue DefaultsRow = Runtime.LoadTable(GameTables::CombatTutorialDefaultsRow);
	const GameValue DefaultsRow2 = Runtime.LoadTable(GameTables::CombatTutorialDefaultsRow2);
}

void CombatTutorialLogic::InitializeCombatTutorial(Engine& Runtime, GameValue Scene)
{
	GameValue* Live[] = {&Scene};
	Frame Scope(Runtime, Scene, __FUNCTION__, Live);

	CombatLogic::InitializeCombat(Runtime, Scene);
	Runtime.SetField(Scene, FieldId::CombatTutorialPhase, Welcome);
	constexpr int Count = SkillLesson + 1;
	constexpr const wchar_t* Instructions[Count] = {GameMessages::CombatTutorialSetupLabel6,
		GameMessages::CombatTutorialSetupLabel7,
		GameMessages::CombatTutorialSetupLabel8,
		GameMessages::CombatTutorialSetupLabel9,
		GameMessages::CombatTutorialSetupLabel10,
		GameMessages::CombatTutorialSetupLabel11};
	GameValue Keys = Runtime.Array(Kind::ArrayOfObject, Count);
	GameValue Hints = Runtime.Array(Kind::ArrayOfObject, Count);
	GameValue Remaining = Runtime.Array(Kind::ArrayOfInt, Count);
	GameValue Lines = Runtime.Array(Kind::ArrayOfObject, Count);
	Runtime.SetField(Scene, FieldId::CombatTutorialKeyLabels, Keys);
	Runtime.SetField(Scene, FieldId::CombatTutorialInstructions, Hints);
	Runtime.SetField(Scene, FieldId::CombatTutorialObjective, Runtime.Intern(GameMessages::CombatTutorialSetupLabel12));
	Runtime.SetField(Scene, FieldId::CombatTutorialRemainingTicks, Remaining);
	Runtime.SetField(Scene, FieldId::CombatTutorialWrappedHints, Lines);

	for (int Index = 0; Index < Count; ++Index)
	{
		Runtime.SetAt(Hints, Index, Runtime.Intern(Instructions[Index]));
		Runtime.SetAt(Remaining, Index, 8);
	}

	GameValue Message = CreateMessage(Runtime, GameMessages::CombatTutorialSetupLabel13);
	SceneLogic::OpenPanel(Runtime, Scene, Message);
}

void CombatTutorialLogic::InitializeMap(Engine& Runtime, GameValue Scene, GameValue Map)
{
	GameValue* Live[] = {&Scene, &Map};
	Frame Scope(Runtime, Scene, __FUNCTION__, Live);

	CombatLogic::SetMap(Runtime, Scene, Map);
	GameValue Player = CombatLogic::GetPlayer(Runtime, Scene);
	GameValue Center = GameLoopLogic::ScreenWidth(Runtime) / 2;
	GameValue Depth = WorldObjectLogic::GetY2(Runtime, Player);
	BattleUnitLogic::SetWorldPosition(Runtime, Player, Center, 0, Depth);
	HeroActorLogic::EnableMapEntry(Runtime, Player, 1);
	GameValue Camera = InteractiveObjectLogic::GetRange(Runtime, Map);
	RangeMathLogic::SetOwner(Runtime, Camera, 0);
	RangeMathLogic::ClampPosition(Runtime, Camera, 0, 0);
}

void CombatTutorialLogic::LeaveTutorial(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue TitleScene = Runtime.New(Kind::TitleScene);
	TitleSceneLogic::InitializeTitleScene(Runtime, TitleScene);
	GameLoopLogic::RequestScene(Runtime, TitleScene);
}

void CombatTutorialLogic::LoadStep(Engine& Runtime, GameValue Scene, GameValue StepIndex)
{
	GameValue* Live[] = {&Scene};
	Frame Scope(Runtime, Scene, __FUNCTION__, Live);

	if (StepIndex != 8)
	{
		return CombatLogic::LoadStep(Runtime, Scene, StepIndex);
	}

	constexpr int EnemyTypes[] = {4, 4, 4, 6};
	Runtime.SetField(Scene, FieldId::CombatTutorialEnemyCount, std::size(EnemyTypes));

	for (int Type : EnemyTypes)
	{
		GameValue X = 360 +
			TextLayoutLogic::RandomInRange(
				Runtime, RandomRules::CombatTutorialLoadStepMinimum, RandomRules::CombatTutorialLoadStepMaximum);
		GameValue Z = 236 +
			TextLayoutLogic::RandomInRange(Runtime,
				RandomRules::CombatTutorialLoadStepMinimumStep2,
				RandomRules::CombatTutorialLoadStepMaximumStep2);
		GameValue Enemy = CombatActorLogic::CreateCombatActor(Runtime, Scene, Type, 1, X, 0, Z);
		ActorOwnerLogic::SetPhaseFlag(Runtime, Enemy, 1);
		GameValue Strength = CombatActorLogic::MaxHealth(Runtime, Enemy);
		CombatActorLogic::SetHealth(Runtime, Enemy, IntMath::ShiftRight(Strength, 2));
		Behavior::CombatAddEnemy(Runtime, Scene, Enemy);
	}
}

void CombatTutorialLogic::SetPhase(Engine& Runtime, GameValue Scene, GameValue Step)
{
	GameValue* Live[] = {&Scene};
	Frame Scope(Runtime, Scene, __FUNCTION__, Live);

	Runtime.SetField(Scene, FieldId::CombatTutorialPhase, Step);

	if (Step == LevelUp)
	{
		GameValue Message = CreateMessage(Runtime, GameMessages::CombatTutorialSetPhaseLabel);
		PanelStackLogic::AddPanel(Runtime, Scene, Message);
		GameValue Player = CombatLogic::GetPlayer(Runtime, Scene);
		GameValue Stats = SaveGameLogic::CurrentHero(Runtime);
		HeroActorLogic::AwardExperience(Runtime, Player, HeroStatsLogic::GetExperienceThreshold(Runtime, Stats));
	}
	else if (Step == Countdown)
	{
		Runtime.SetField(Scene, FieldId::CombatTutorialBattleStartTime, LongMath::Add(Runtime.GameTime(), 2000));
	}
	else if (Step == Battle)
	{
		GameValue Map = CombatLogic::GetMapObject(Runtime, Scene);
		GameValue Camera = InteractiveObjectLogic::GetRange(Runtime, Map);
		RangeMathLogic::SetOwner(Runtime, Camera, CombatLogic::GetPlayer(Runtime, Scene));

		for (GameValue Index = 0; Index < Runtime.Field(Scene, FieldId::CombatTutorialEnemyCount); ++Index)
		{
			GameValue Enemy = CombatLogic::EnemyAt(Runtime, Scene, Index);
			ActorOwnerLogic::SetPhaseFlag(Runtime, Enemy, 0);
		}
	}
}

void CombatTutorialLogic::ShowTarget(Engine& Runtime, GameValue Self, GameValue Target)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue InterfaceImagesD = CombatLogic::GetInterfaceImages(Runtime, Self);
	Runtime.Check(InterfaceImagesD, Kind::InventoryImages);
	InventoryImagesLogic::ShowActor(Runtime, InterfaceImagesD, Target);
}

void CombatTutorialLogic::UpdateLesson(Engine& Runtime, GameValue Scene)
{
	GameValue* Live[] = {&Scene};
	Frame Scope(Runtime, Scene, __FUNCTION__, Live);

	CombatLogic::OnTick(Runtime, Scene);
	GameValue Step = Runtime.Field(Scene, FieldId::CombatTutorialPhase);

	if (Step == Practice)
	{
		GameValue Player = CombatLogic::GetPlayer(Runtime, Scene);
		BattleUnitLogic::RestoreMana(Runtime, Player);

		if (Runtime.Field(Scene, FieldId::CombatTutorialSkillTriggered) &&
			!AnimatedObjectLogic::GetAction(Runtime, Player))
		{
			CombatTutorialLogic::SetPhase(Runtime, Scene, LevelUp);
		}
	}
	else if (Step == OpenMenu && Runtime.Field(Scene, FieldId::CombatTutorialMenuOpened))
	{
		CombatTutorialLogic::SetPhase(Runtime, Scene, Countdown);
		GameValue Message = CreateMessage(Runtime, GameMessages::CombatTutorialUpdateLessonLabel);
		PanelStackLogic::AddPanel(Runtime, Scene, Message);
	}
	else if (Step == Countdown && Runtime.GameTime() >= Runtime.Field(Scene, FieldId::CombatTutorialBattleStartTime))
	{
		CombatTutorialLogic::SetPhase(Runtime, Scene, Battle);
	}
}

GameValue CombatTutorialLogic::WorldWidth(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::CombatTutorialPhase) < Battle)
	{
		return GameLoopLogic::ScreenWidth(Runtime);
	}

	return CombatLogic::MapWidth(Runtime, Self);
}

GameValue CombatTutorialLogic::CreateMessage(Engine& Runtime, const Wide& Message)
{
	GameValue Dialogue = Runtime.New(Kind::DialoguePanel);
	GameValue Data = Runtime.Static(Kind::GameText, Shared::GameTextInstance);
	GameValue Names = Runtime.Field(Data, FieldId::GameTextClassMessages);
	GameValue Hero = SaveGameLogic::CurrentClass(Runtime);
	OrderedCall(DialoguePanelLogic::InitializeDialoguePanel,
		Runtime,
		{Dialogue, Runtime.Intern(Message), Runtime.At(Names, Hero), 0, -1});
	return Dialogue;
}

int CombatTutorialLogic::LessonForButton(GameValue Button)
{
	switch (Button)
	{
		case 1:
		{
			return 0;
		}
		case 1024:
		{
			return 0;
		}
		case 2:
		{
			return 1;
		}
		case 65536:
		{
			return 1;
		}
		case 4:
		{
			return 2;
		}
		case 4096:
		{
			return 2;
		}
		case 8:
		{
			return 3;
		}
		case 16384:
		{
			return 3;
		}
		case 16:
		{
			return 4;
		}
		case 8192:
		{
			return 4;
		}
		default:
		{
			return -1;
		}
	}
}
