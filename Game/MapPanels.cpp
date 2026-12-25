#include "Behavior.h"
#include "Symbols.h"
#include "IntegerMath.h"

void BattlefieldPickerLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScaledValue = IntMath::ShiftRight(PanelLogic::GetWidth(Runtime, Self), 1);
	DrawingContextLogic::DrawRegion(Runtime,
		Context,
		Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinBorderFive),
		0,
		0,
		ScaledValue,
		27,
		0,
		0,
		0,
		0);
	const GameValue BorderFive =
		Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinBorderFive);
	DrawingContextLogic::DrawRegion(
		Runtime, Context, BorderFive, 0, 0, ScaledValue, 27, 2, PanelLogic::GetWidth(Runtime, Self), 0, 24);
	DrawingContextLogic::DrawStyledText(Runtime,
		Context,
		Runtime.Intern(GameMessages::BattlefieldPickerDrawLabel),
		RenderColors::Rgb370801,
		RenderColors::RgbF68517,
		ScaledValue,
		LayoutRules::BattlefieldPickerDrawStyledTextY,
		33);
	DrawingContextLogic::Translate(Runtime, Context, 0, 27);
	const GameValue Width = PanelLogic::GetWidth(Runtime, Self);
	InterfaceSkinLogic::Draw9(
		Runtime, Context, 0, 0, Width, IntMath::Subtract(PanelLogic::GetHeight(Runtime, Self), 27));
	const GameValue Difference = IntMath::Subtract(PanelLogic::GetHeight(Runtime, Self), 27);
	const GameValue ScaledDifference = Runtime.Divide(
		Difference, IntMath::Add(Runtime.Length(Runtime.Static(Kind::Campaign, Shared::CampaignStageNames)), 1));

	GameValue Total = ScaledDifference;

	for (GameValue DrawPart = 0; DrawPart < Runtime.Length(Runtime.Static(Kind::Campaign, Shared::CampaignStageNames));
		DrawPart = IntMath::Add(DrawPart, 1))
	{
		const GameValue CurrentLevel = SaveGameLogic::CurrentLevel(Runtime);
		const GameValue StageOptions = Runtime.Static(Kind::Campaign, Shared::CampaignStageOptions);

		if (CurrentLevel >= Runtime.At(Runtime.At(StageOptions, SaveGameLogic::GetDifficulty(Runtime)), DrawPart))
		{
			DrawingContextLogic::SetColor(Runtime, Context, RenderColors::White);
		}
		else
		{
			DrawingContextLogic::SetColor(Runtime, Context, RenderColors::Rgb646464);
		}

		DrawingContextLogic::DrawString(Runtime,
			Context,
			Runtime.At(Runtime.Static(Kind::Campaign, Shared::CampaignStageNames), DrawPart),
			LayoutRules::BattlefieldPickerDrawStringX,
			Total,
			6);
		const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

		const GameValue TextBuilder =
			Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::BattlefieldPickerDrawLabel2));
		const GameValue StageOptions2 = Runtime.Static(Kind::Campaign, Shared::CampaignStageOptions);
		const GameValue Text = Runtime.FinishText(Runtime.AppendNumber(
			TextBuilder, Runtime.At(Runtime.At(StageOptions2, SaveGameLogic::GetDifficulty(Runtime)), DrawPart)));
		DrawingContextLogic::DrawString(
			Runtime, Context, Text, IntMath::Subtract(PanelLogic::GetWidth(Runtime, Self), 12), Total, 10);
		Total = IntMath::Add(Total, ScaledDifference);
	}

	const GameValue AdjustedScaledDifference = IntMath::Subtract(ScaledDifference, 12);
	const GameValue SelectedStage = IntMath::Add(AdjustedScaledDifference,
		IntMath::Multiply(Runtime.Field(Self, FieldId::BattlefieldPickerSelectedStage), ScaledDifference));
	InterfaceSkinLogic::Draw12(Runtime,
		Context,
		LayoutRules::BattlefieldPickerDraw12X,
		SelectedStage,
		IntMath::Subtract(PanelLogic::GetWidth(Runtime, Self), 8),
		LayoutRules::BattlefieldPickerDraw12OriginY);
	DrawingContextLogic::Translate(Runtime, Context, 0, -27);
	const GameValue Difference2 = IntMath::Subtract(0, PanelLogic::GetLeft(Runtime, Self));
	DrawingContextLogic::Translate(
		Runtime, Context, Difference2, IntMath::Subtract(0, PanelLogic::GetTop(Runtime, Self)));
	const GameValue ConfirmButton =
		Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinConfirmButton);
	DrawingContextLogic::DrawImage(Runtime, Context, ConfirmButton, 0, GameLoopLogic::ScreenHeight(Runtime), 36);
	const GameValue BackButton =
		Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinBackButton);
	const GameValue ScreenWidth = GameLoopLogic::ScreenWidth(Runtime);
	DrawingContextLogic::DrawImage(Runtime, Context, BackButton, ScreenWidth, GameLoopLogic::ScreenHeight(Runtime), 40);
	const GameValue Left = PanelLogic::GetLeft(Runtime, Self);
	DrawingContextLogic::Translate(Runtime, Context, Left, PanelLogic::GetTop(Runtime, Self));
}

bool BattlefieldPickerLogic::HandleKey(Engine& Runtime, GameValue Self, GameValue Button)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const int ButtonCode = int(Button);

	if (ButtonCode == 1 || ButtonCode == 1024)
	{
		if (Runtime.Field(Self, FieldId::BattlefieldPickerSelectedStage) > 0)
		{
			Runtime.SetField(Self,
				FieldId::BattlefieldPickerSelectedStage,
				IntMath::Subtract(Runtime.Field(Self, FieldId::BattlefieldPickerSelectedStage), 1));
			return true;
		}

		Runtime.SetField(Self,
			FieldId::BattlefieldPickerSelectedStage,
			IntMath::Subtract(Runtime.Length(Runtime.Static(Kind::Campaign, Shared::CampaignStageNames)), 1));
		return true;
	}
	else if (ButtonCode == 2 || ButtonCode == 65536)
	{
		const GameValue SelectedStage = Runtime.Field(Self, FieldId::BattlefieldPickerSelectedStage);

		if (SelectedStage <
			IntMath::Subtract(Runtime.Length(Runtime.Static(Kind::Campaign, Shared::CampaignStageNames)), 1))
		{
			Runtime.SetField(Self,
				FieldId::BattlefieldPickerSelectedStage,
				IntMath::Add(Runtime.Field(Self, FieldId::BattlefieldPickerSelectedStage), 1));
		}
		else
		{
			Runtime.SetField(Self, FieldId::BattlefieldPickerSelectedStage, 0);
		}

		return true;
	}
	else if (ButtonCode == 16 || ButtonCode == 32 || ButtonCode == 8192)
	{
		const GameValue CurrentLevel = SaveGameLogic::CurrentLevel(Runtime);
		const GameValue StageOptions = Runtime.Static(Kind::Campaign, Shared::CampaignStageOptions);
		const GameValue Difficulty = Runtime.At(StageOptions, SaveGameLogic::GetDifficulty(Runtime));

		if (CurrentLevel >= Runtime.At(Difficulty, Runtime.Field(Self, FieldId::BattlefieldPickerSelectedStage)))
		{
			Behavior::PanelClose(Runtime, Self);
			const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
			const GameValue QuestPanel = Runtime.New(Kind::QuestPanel);
			QuestPanelLogic::InitializeQuestPanel(
				Runtime, QuestPanel, Runtime.Field(Self, FieldId::BattlefieldPickerSelectedStage));
			SceneLogic::OpenPanel(Runtime, CurrentScene, QuestPanel);
			return true;
		}

		const GameValue CurrentScene2 = GameLoopLogic::CurrentScene(Runtime);
		const GameValue ChoiceAction = Runtime.New(Kind::ChoiceAction);
		ChoiceActionLogic::InitializeChoiceAction(
			Runtime, ChoiceAction, Runtime.Intern(GameMessages::BattlefieldPickerHandleKeyLabel), 0);
		SceneLogic::OpenPanel(Runtime, CurrentScene2, ChoiceAction);
		return true;
	}
	else if (ButtonCode == 64)
	{
		Behavior::PanelClose(Runtime, Self);
		return true;
	}
	else
	{
		static_cast<void>(PanelLogic::HandleKey(Runtime, Self, Button));
		return true;
	}
}

void BattlefieldPickerLogic::InitializeBattlefieldPicker(Engine& Runtime, GameValue Self, GameValue SelectedStage)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Difference = IntMath::Subtract(GameLoopLogic::ScreenWidth(Runtime), 32);
	PanelLogic::InitializePanelAtPosition(
		Runtime, Self, 16, 48, Difference, IntMath::Subtract(GameLoopLogic::ScreenHeight(Runtime), 96));
	Runtime.SetField(Self, FieldId::BattlefieldPickerSelectedStage, SelectedStage);
}

bool BattlefieldPickerLogic::PointerDown(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if ((PointerY >= IntMath::Subtract(GameLoopLogic::ScreenHeight(Runtime), 24)) &&
		(PointerY <= GameLoopLogic::ScreenHeight(Runtime)))
	{
		if ((PointerX >= 0) && (PointerX <= 50))
		{
			static_cast<void>(BattlefieldPickerLogic::HandleKey(Runtime, Self, 16));
			return true;
		}

		if (PointerX < IntMath::Subtract(GameLoopLogic::ScreenWidth(Runtime), 50))
		{
			return true;
		}

		if (PointerX > GameLoopLogic::ScreenWidth(Runtime))
		{
			return true;
		}

		static_cast<void>(BattlefieldPickerLogic::HandleKey(Runtime, Self, 64));
		return true;
	}

	if (PointerX < IntMath::Add(PanelLogic::GetLeft(Runtime, Self), 4))
	{
		return true;
	}

	const GameValue Left = PanelLogic::GetLeft(Runtime, Self);

	if (PointerX > IntMath::Subtract(IntMath::Add(Left, PanelLogic::GetWidth(Runtime, Self)), 4))
	{
		return true;
	}

	const GameValue Difference = IntMath::Subtract(PanelLogic::GetHeight(Runtime, Self), 27);
	const GameValue ScaledDifference = Runtime.Divide(
		Difference, IntMath::Add(Runtime.Length(Runtime.Static(Kind::Campaign, Shared::CampaignStageNames)), 1));
	GameValue Total = IntMath::Add(IntMath::Add(PanelLogic::GetTop(Runtime, Self), 27), ScaledDifference);

	for (GameValue RowIndex = 0; RowIndex < Runtime.Length(Runtime.Static(Kind::Campaign, Shared::CampaignStageNames));
		RowIndex = IntMath::Add(RowIndex, 1))
	{
		if (Runtime.AbsoluteInt(IntMath::Subtract(Total, PointerY)) <= 12)
		{
			if (Runtime.Field(Self, FieldId::BattlefieldPickerSelectedStage) == RowIndex)
			{
				static_cast<void>(BattlefieldPickerLogic::HandleKey(Runtime, Self, 16));
				return true;
			}

			Runtime.SetField(Self, FieldId::BattlefieldPickerSelectedStage, RowIndex);
			return true;
		}

		Total = IntMath::Add(Total, ScaledDifference);
	}

	return true;
}

void DifficultyPickerLogic::HandleAction(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (SelectionPanelLogic::IsSingleSelection(Runtime, Self) == 0)
	{
		return;
	}

	const GameValue Selection = OptionPanelLogic::GetSelection(Runtime, Self);

	if (SaveGameLogic::CurrentProgress(Runtime) >= Selection)
	{
		SaveGameLogic::SetDifficulty(Runtime, Selection);
		SaveGameLogic::LoadInventory(Runtime, SaveGameLogic::SelectedSlot(Runtime));
		GameLoopLogic::RequestScene(Runtime, MovementLogic::CreateMovement(Runtime));
		SelectionPanelLogic::Close(Runtime, Self);
		return;
	}

	const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
	const GameValue ChoiceAction = Runtime.New(Kind::ChoiceAction);
	const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

	const GameValue TextBuilder =
		Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::DifficultyPickerHandleActionLabel));
	const GameValue DifficultyNames = Runtime.Static(Kind::DifficultyPicker, Shared::DifficultyPickerDifficultyNames);
	const GameValue TextBuilder2 =
		Runtime.AppendText(TextBuilder, Runtime.At(DifficultyNames, IntMath::Subtract(Selection, 1)));
	const GameValue Descriptions = Runtime.Static(Kind::DifficultyPicker, Shared::DifficultyPickerDescriptions);
	const GameValue TextBuilder3 =
		Runtime.AppendText(TextBuilder2, Runtime.At(Descriptions, IntMath::Subtract(Selection, 1)));
	const GameValue TextBuilder4 =
		Runtime.AppendText(TextBuilder3, Runtime.Intern(GameMessages::DifficultyPickerHandleActionLabel2));
	const GameValue TextBuilder5 = Runtime.AppendText(TextBuilder4,
		Runtime.At(Runtime.Static(Kind::DifficultyPicker, Shared::DifficultyPickerDifficultyNames), Selection));
	const GameValue TextBuilder6 = Runtime.AppendText(TextBuilder5,
		Runtime.At(Runtime.Static(Kind::DifficultyPicker, Shared::DifficultyPickerDescriptions), Selection));
	ChoiceActionLogic::InitializeChoiceAction(Runtime,
		ChoiceAction,
		Runtime.FinishText(
			Runtime.AppendText(TextBuilder6, Runtime.Intern(GameMessages::DifficultyPickerHandleActionLabel3))),
		0);
	SceneLogic::OpenPanel(Runtime, CurrentScene, ChoiceAction);
}

void DifficultyPickerLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::DifficultyPicker, __FUNCTION__);

	Runtime.SetStatic(Kind::DifficultyPicker,
		Shared::DifficultyPickerDifficultyNames,
		Runtime.LoadTable(GameTables::DifficultyPickerDifficultyNames));
	Runtime.SetStatic(Kind::DifficultyPicker,
		Shared::DifficultyPickerDescriptions,
		Runtime.LoadTable(GameTables::DifficultyPickerDescriptions));
}

void DifficultyPickerLogic::InitializeDifficultyPicker(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	SelectionPanelLogic::InitializeSelectionPanel(
		Runtime, Self, Runtime.Static(Kind::DifficultyPicker, Shared::DifficultyPickerDescriptions));
}

void FastTravelPanelLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	MiniMapPanelLogic::Draw2(Runtime, Self, Context);
	const GameValue Column =
		IntMath::Add(26, IntMath::Multiply(Runtime.Field(Self, FieldId::FastTravelPanelColumn), 52));
	const GameValue Row = IntMath::Add(21, IntMath::Multiply(Runtime.Field(Self, FieldId::FastTravelPanelRow), 42));
	DrawingContextLogic::DrawImage(
		Runtime, Context, Runtime.Field(Self, FieldId::FastTravelPanelMarker), Column, Row, 36);
	const GameValue ActorGroupF = Runtime.Field(Self, FieldId::FastTravelPanelActorGroup);
	const GameValue CombatAura = Runtime.New(Kind::CombatAura);
	const GameValue AdjustedSum = IntMath::Add(Column,
		TextLayoutLogic::RandomInRange(
			Runtime, RandomRules::FastTravelPanelDrawMinimum, RandomRules::FastTravelPanelDrawMaximum));
	CombatAuraLogic::InitializeCombatAura(Runtime,
		CombatAura,
		AdjustedSum,
		IntMath::Add(Row,
			TextLayoutLogic::RandomInRange(
				Runtime, RandomRules::FastTravelPanelDrawMinimum, RandomRules::FastTravelPanelDrawMaximum)),
		0);
	static_cast<void>(ActorGroupLogic::SelectWorldObject(Runtime, ActorGroupF, CombatAura));
	ActorGroupLogic::Tick(Runtime, Runtime.Field(Self, FieldId::FastTravelPanelActorGroup));
	Behavior::WorldObjectDraw(Runtime, Runtime.Field(Self, FieldId::FastTravelPanelActorGroup), Context, 0);
}

bool FastTravelPanelLogic::HandleHeldKey(Engine& Runtime, GameValue Self, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return true;
}

bool FastTravelPanelLogic::HandleKey(Engine& Runtime, GameValue Self, GameValue Button)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const int ButtonCode = int(Button);

	if (ButtonCode == 1 || ButtonCode == 1024)
	{
		if (Runtime.Field(Self, FieldId::FastTravelPanelRow) <= 0)
		{
			return true;
		}

		Runtime.SetField(
			Self, FieldId::FastTravelPanelRow, IntMath::Subtract(Runtime.Field(Self, FieldId::FastTravelPanelRow), 1));
		const GameValue Column2 = Runtime.Field(Self, FieldId::FastTravelPanelColumn);
		MiniMapPanelLogic::SetViewport(Runtime, Self, Column2, Runtime.Field(Self, FieldId::FastTravelPanelRow));
		return true;
	}
	else if (ButtonCode == 2 || ButtonCode == 65536)
	{
		const GameValue Row = Runtime.Field(Self, FieldId::FastTravelPanelRow);

		if (Row >=
			IntMath::Subtract(Behavior::CombatNextRoomIndex(Runtime, MiniMapPanelLogic::GetCombat(Runtime, Self)), 1))
		{
			return true;
		}

		Runtime.SetField(
			Self, FieldId::FastTravelPanelRow, IntMath::Add(Runtime.Field(Self, FieldId::FastTravelPanelRow), 1));
		const GameValue Column2 = Runtime.Field(Self, FieldId::FastTravelPanelColumn);
		MiniMapPanelLogic::SetViewport(Runtime, Self, Column2, Runtime.Field(Self, FieldId::FastTravelPanelRow));
		return true;
	}
	else if (ButtonCode == 4 || ButtonCode == 4096)
	{
		if (Runtime.Field(Self, FieldId::FastTravelPanelColumn) <= 0)
		{
			return true;
		}

		Runtime.SetField(Self,
			FieldId::FastTravelPanelColumn,
			IntMath::Subtract(Runtime.Field(Self, FieldId::FastTravelPanelColumn), 1));
		const GameValue Column2 = Runtime.Field(Self, FieldId::FastTravelPanelColumn);
		MiniMapPanelLogic::SetViewport(Runtime, Self, Column2, Runtime.Field(Self, FieldId::FastTravelPanelRow));
		return true;
	}
	else if (ButtonCode == 8 || ButtonCode == 16384)
	{
		const GameValue Column2 = Runtime.Field(Self, FieldId::FastTravelPanelColumn);

		if (Column2 >=
			IntMath::Subtract(Behavior::CombatExitRoomIndex(Runtime, MiniMapPanelLogic::GetCombat(Runtime, Self)), 1))
		{
			return true;
		}

		Runtime.SetField(
			Self, FieldId::FastTravelPanelColumn, IntMath::Add(Runtime.Field(Self, FieldId::FastTravelPanelColumn), 1));
		const GameValue Column = Runtime.Field(Self, FieldId::FastTravelPanelColumn);
		MiniMapPanelLogic::SetViewport(Runtime, Self, Column, Runtime.Field(Self, FieldId::FastTravelPanelRow));
		return true;
	}
	else if (ButtonCode == 16 || ButtonCode == 32 || ButtonCode == 8192)
	{
		const GameValue CurrentRoom = Runtime.Field(Self, FieldId::FastTravelPanelCurrentRoom);

		if (CurrentRoom == Runtime.Field(Self, FieldId::FastTravelPanelColumn))
		{
			const GameValue SelectedRoom = Runtime.Field(Self, FieldId::FastTravelPanelSelectedRoom);

			if (SelectedRoom == Runtime.Field(Self, FieldId::FastTravelPanelRow))
			{
				return true;
			}
		}

		const GameValue Column2 = Runtime.Field(Self, FieldId::FastTravelPanelColumn);
		const GameValue Combat = MiniMapPanelLogic::GetCombat(Runtime, Self);

		if (Column2 ==
			RoomLayoutLogic::Width(Runtime,
				Behavior::CombatRoomAt(
					Runtime, Combat, Behavior::CombatStartRoom(Runtime, MiniMapPanelLogic::GetCombat(Runtime, Self)))))
		{
			const GameValue Row = Runtime.Field(Self, FieldId::FastTravelPanelRow);
			const GameValue Combat2 = MiniMapPanelLogic::GetCombat(Runtime, Self);

			if (Row ==
				RoomLayoutLogic::Height(Runtime,
					Behavior::CombatRoomAt(Runtime,
						Combat2,
						Behavior::CombatStartRoom(Runtime, MiniMapPanelLogic::GetCombat(Runtime, Self)))))
			{
				return true;
			}
		}

		GameValue StartRoom = Behavior::CombatStartRoom(Runtime, MiniMapPanelLogic::GetCombat(Runtime, Self));

		for (GameValue BattleScene = 0;
			BattleScene < Behavior::CombatRoomCount(Runtime, MiniMapPanelLogic::GetCombat(Runtime, Self));
			BattleScene = IntMath::Add(BattleScene, 1))
		{
			const GameValue Width = RoomLayoutLogic::Width(
				Runtime, Behavior::CombatRoomAt(Runtime, MiniMapPanelLogic::GetCombat(Runtime, Self), BattleScene));

			if (Width == Runtime.Field(Self, FieldId::FastTravelPanelColumn))
			{
				const GameValue SelectedRoom = RoomLayoutLogic::Height(
					Runtime, Behavior::CombatRoomAt(Runtime, MiniMapPanelLogic::GetCombat(Runtime, Self), BattleScene));

				if (SelectedRoom == Runtime.Field(Self, FieldId::FastTravelPanelRow))
				{
					StartRoom = BattleScene;
				}
			}
		}

		const GameValue Instance =
			Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextRoomVariants);

		if (Runtime.At(Instance, MiniMapPanelLogic::GetRoomAt(Runtime, Self, StartRoom)) == 2)
		{
			const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
			const GameValue ChoiceAction = Runtime.New(Kind::ChoiceAction);
			ChoiceActionLogic::InitializeChoiceAction(
				Runtime, ChoiceAction, Runtime.Intern(GameMessages::FastTravelPanelHandleKeyLabel), 0);
			SceneLogic::OpenPanel(Runtime, CurrentScene, ChoiceAction);
			return true;
		}

		Behavior::PanelClose(Runtime, Self);
		SaveGameLogic::AddItemCount(Runtime, 2, -1);
		SceneLogic::ClosePanels(Runtime, MiniMapPanelLogic::GetCombat(Runtime, Self));
		Behavior::CombatEnterRoom(Runtime, MiniMapPanelLogic::GetCombat(Runtime, Self), StartRoom);
		return true;
	}
	else if (ButtonCode == 64)
	{
		Behavior::PanelClose(Runtime, Self);
		return true;
	}
	else
	{
		return true;
	}
}

void FastTravelPanelLogic::InitializeFastTravelPanel(Engine& Runtime, GameValue Self, GameValue Combat)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	MiniMapPanelLogic::InitializeMiniMapPanel(Runtime, Self, Combat);
	const GameValue ActorGroup = Runtime.New(Kind::ActorGroup);
	ActorGroupLogic::InitializeActorGroup(Runtime, ActorGroup);
	Runtime.SetField(Self, FieldId::FastTravelPanelActorGroup, ActorGroup);
	Runtime.SetField(Self,
		FieldId::FastTravelPanelColumn,
		RoomLayoutLogic::Width(
			Runtime, Behavior::CombatRoomAt(Runtime, Combat, Behavior::CombatStartRoom(Runtime, Combat))));
	Runtime.SetField(Self,
		FieldId::FastTravelPanelRow,
		RoomLayoutLogic::Height(
			Runtime, Behavior::CombatRoomAt(Runtime, Combat, Behavior::CombatStartRoom(Runtime, Combat))));
	Runtime.SetField(Self, FieldId::FastTravelPanelCurrentRoom, Runtime.Field(Self, FieldId::FastTravelPanelColumn));
	Runtime.SetField(Self, FieldId::FastTravelPanelSelectedRoom, Runtime.Field(Self, FieldId::FastTravelPanelRow));

	try
	{
		Runtime.SetField(Self,
			FieldId::FastTravelPanelMarker,
			GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgUiMapMaoPng)));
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

void MiniMapPanelLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScaledValue = IntMath::ShiftRight(PanelLogic::GetWidth(Runtime, Self), 1);
	DrawingContextLogic::DrawImage(Runtime,
		Context,
		Runtime.Field(Self, FieldId::MiniMapPanelWorldLabels),
		ScaledValue,
		LayoutRules::MiniMapPanelDrawImageY,
		40);
	DrawingContextLogic::DrawTransformedImage(Runtime,
		Context,
		Runtime.Field(Self, FieldId::MiniMapPanelWorldLabels),
		2,
		ScaledValue,
		LayoutRules::MiniMapPanelDrawTransformedImageY,
		36);
	const GameValue Sum = IntMath::Add(PanelLogic::GetWidth(Runtime, Self), 16);
	InterfaceSkinLogic::Draw9(Runtime,
		Context,
		LayoutRules::MiniMapPanelDraw9X,
		LayoutRules::MiniMapPanelDraw9Y,
		Sum,
		IntMath::Add(PanelLogic::GetHeight(Runtime, Self), 16));
	DrawingContextLogic::SetColor(Runtime, Context, RenderColors::White);
	const GameValue StageName = Behavior::CombatStageName(Runtime, Runtime.Field(Self, FieldId::MiniMapPanelCombat));
	DrawingContextLogic::DrawString(Runtime,
		Context,
		StageName,
		IntMath::ShiftRight(PanelLogic::GetWidth(Runtime, Self), 1),
		LayoutRules::MiniMapPanelDrawStringY,
		33);
	GameValue DrawPart = 0;
	GameValue DrawPart2 = 0;
	const GameValue Width = PanelLogic::GetWidth(Runtime, Self);
	const GameValue InsetX = Width < PanelLogic::GetInsetX(Runtime, Self);

	const GameValue Height = PanelLogic::GetHeight(Runtime, Self);
	const GameValue InsetY = Height < PanelLogic::GetInsetY(Runtime, Self);

	if (InsetX == 0)
	{
		const GameValue Width2 = PanelLogic::GetWidth(Runtime, Self);
		DrawPart = IntMath::ShiftRight(IntMath::Subtract(Width2, PanelLogic::GetInsetX(Runtime, Self)), 1);
	}

	if (InsetY == 0)
	{
		const GameValue Height2 = PanelLogic::GetHeight(Runtime, Self);
		DrawPart2 = IntMath::ShiftRight(IntMath::Subtract(Height2, PanelLogic::GetInsetY(Runtime, Self)), 1);
	}

	DrawingContextLogic::Translate(Runtime, Context, DrawPart, DrawPart2);
	const GameValue CaptureClip = DrawingContextLogic::CaptureClip(Runtime, Context);
	const GameValue Difference = IntMath::Subtract(PanelLogic::GetWidth(Runtime, Self), 8);
	DrawingContextLogic::SetClip(Runtime,
		Context,
		LayoutRules::MiniMapPanelDrawSetClipX,
		LayoutRules::MiniMapPanelDrawSetClipY,
		Difference,
		IntMath::Subtract(PanelLogic::GetHeight(Runtime, Self), 8));
	const GameValue ScrollX3 = IntMath::Subtract(0, Runtime.Field(Self, FieldId::MiniMapPanelScrollX));
	DrawingContextLogic::Translate(
		Runtime, Context, ScrollX3, IntMath::Subtract(0, Runtime.Field(Self, FieldId::MiniMapPanelScrollY)));
	Behavior::MiniMapPanelDraw2(Runtime, Self, Context);
	const GameValue ScrollX = Runtime.Field(Self, FieldId::MiniMapPanelScrollX);
	DrawingContextLogic::Translate(Runtime, Context, ScrollX, Runtime.Field(Self, FieldId::MiniMapPanelScrollY));
	DrawingContextLogic::RestoreClip(Runtime, Context, CaptureClip);
	const GameValue AdjustedSelectedValue = IntMath::Subtract(0, DrawPart);
	DrawingContextLogic::Translate(Runtime, Context, AdjustedSelectedValue, IntMath::Subtract(0, DrawPart2));

	if (InsetX != 0)
	{
		if (Runtime.Field(Self, FieldId::MiniMapPanelScrollX) > 0)
		{
			InterfaceSkinLogic::Draw3(Runtime,
				Context,
				0,
				IntMath::ShiftRight(PanelLogic::GetHeight(Runtime, Self), 1),
				LayoutRules::MiniMapPanelDraw3OriginX,
				LayoutRules::MiniMapPanelDraw3OriginY);
		}

		const GameValue ScrollX2 = Runtime.Field(Self, FieldId::MiniMapPanelScrollX);

		if (ScrollX2 < Runtime.Field(Self, FieldId::MiniMapPanelHorizontalStep))
		{
			const GameValue Width2 = PanelLogic::GetWidth(Runtime, Self);
			InterfaceSkinLogic::Draw3(Runtime,
				Context,
				Width2,
				IntMath::ShiftRight(PanelLogic::GetHeight(Runtime, Self), 1),
				0,
				LayoutRules::MiniMapPanelDraw3OriginY);
		}
	}

	if (InsetY == 0)
	{
		return;
	}

	if (Runtime.Field(Self, FieldId::MiniMapPanelScrollY) > 0)
	{
		InterfaceSkinLogic::Draw3(Runtime,
			Context,
			IntMath::ShiftRight(PanelLogic::GetWidth(Runtime, Self), 1),
			0,
			LayoutRules::MiniMapPanelDraw3OriginXStep2,
			LayoutRules::MiniMapPanelDraw3OriginY);
	}

	const GameValue ScrollY = Runtime.Field(Self, FieldId::MiniMapPanelScrollY);

	if (ScrollY >= Runtime.Field(Self, FieldId::MiniMapPanelVerticalStep))
	{
		return;
	}

	const GameValue ScaledValue2 = IntMath::ShiftRight(PanelLogic::GetWidth(Runtime, Self), 1);
	InterfaceSkinLogic::Draw3(Runtime,
		Context,
		ScaledValue2,
		PanelLogic::GetHeight(Runtime, Self),
		LayoutRules::MiniMapPanelDraw3OriginXStep3,
		LayoutRules::MiniMapPanelDraw3OriginY);
}

void MiniMapPanelLogic::Draw2(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	for (GameValue BattleScene = 0;
		BattleScene < Behavior::CombatRoomCount(Runtime, Runtime.Field(Self, FieldId::MiniMapPanelCombat));
		BattleScene = IntMath::Add(BattleScene, 1))
	{
		const GameValue Instance =
			Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextRoomGoals);
		const GameValue RoomEntry =
			Runtime.At(Instance, Runtime.At(Runtime.Field(Self, FieldId::MiniMapPanelRooms), BattleScene));

		if (IntMath::And(RoomEntry, 1) != 0)
		{
			const GameValue PathImage = Runtime.Field(Self, FieldId::MiniMapPanelPathImage);
			const GameValue ConnectionEntry =
				Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::MiniMapPanelConnections), BattleScene), 0);
			DrawingContextLogic::DrawTransformedImage(Runtime,
				Context,
				PathImage,
				6,
				ConnectionEntry,
				IntMath::Subtract(
					Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::MiniMapPanelConnections), BattleScene), 1), 21),
				17);
		}

		if (IntMath::And(RoomEntry, 2) != 0)
		{
			const GameValue PathImage = Runtime.Field(Self, FieldId::MiniMapPanelPathImage);
			const GameValue ConnectionEntry =
				Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::MiniMapPanelConnections), BattleScene), 0);
			DrawingContextLogic::DrawTransformedImage(Runtime,
				Context,
				PathImage,
				4,
				ConnectionEntry,
				IntMath::Add(
					Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::MiniMapPanelConnections), BattleScene), 1), 21),
				33);
		}

		if (IntMath::And(RoomEntry, 4) != 0)
		{
			const GameValue PathImage = Runtime.Field(Self, FieldId::MiniMapPanelPathImage);
			const GameValue ConnectionEntry2 = IntMath::Subtract(
				Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::MiniMapPanelConnections), BattleScene), 0), 26);
			DrawingContextLogic::DrawTransformedImage(Runtime,
				Context,
				PathImage,
				2,
				ConnectionEntry2,
				Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::MiniMapPanelConnections), BattleScene), 1),
				6);
		}

		if (IntMath::And(RoomEntry, 8) != 0)
		{
			const GameValue PathImage = Runtime.Field(Self, FieldId::MiniMapPanelPathImage);
			const GameValue ConnectionEntry2 = IntMath::Add(
				Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::MiniMapPanelConnections), BattleScene), 0), 26);
			DrawingContextLogic::DrawImage(Runtime,
				Context,
				PathImage,
				ConnectionEntry2,
				Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::MiniMapPanelConnections), BattleScene), 1),
				10);
		}
	}

	for (GameValue BattleScene2 = 0;
		BattleScene2 < Behavior::CombatRoomCount(Runtime, Runtime.Field(Self, FieldId::MiniMapPanelCombat));
		BattleScene2 = IntMath::Add(BattleScene2, 1))
	{
		if (Behavior::CombatCanTravelToRoom(Runtime, Runtime.Field(Self, FieldId::MiniMapPanelCombat), BattleScene2) ==
				0 &&
			Behavior::CombatIsRoomKnown(Runtime, Runtime.Field(Self, FieldId::MiniMapPanelCombat), BattleScene2) == 0)
		{
			const GameValue MapImage = Runtime.Field(Self, FieldId::MiniMapPanelMapImage);
			const GameValue Combat = Runtime.Field(Self, FieldId::MiniMapPanelCombat);
			const GameValue ScaledCombat = IntMath::Multiply(
				Behavior::CombatRoomDisplayValue(
					Runtime, Combat, Runtime.At(Runtime.Field(Self, FieldId::MiniMapPanelRooms), BattleScene2)),
				44);
			const GameValue ConnectionEntry =
				Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::MiniMapPanelConnections), BattleScene2), 0);
			DrawingContextLogic::DrawRegion(Runtime,
				Context,
				MapImage,
				ScaledCombat,
				32,
				44,
				32,
				0,
				ConnectionEntry,
				Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::MiniMapPanelConnections), BattleScene2), 1),
				3);
		}
		else
		{
			const GameValue MapImage = Runtime.Field(Self, FieldId::MiniMapPanelMapImage);
			const GameValue Combat = Runtime.Field(Self, FieldId::MiniMapPanelCombat);
			const GameValue ScaledCombat = IntMath::Multiply(
				Behavior::CombatRoomDisplayValue(
					Runtime, Combat, Runtime.At(Runtime.Field(Self, FieldId::MiniMapPanelRooms), BattleScene2)),
				44);
			const GameValue ConnectionEntry =
				Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::MiniMapPanelConnections), BattleScene2), 0);
			DrawingContextLogic::DrawRegion(Runtime,
				Context,
				MapImage,
				ScaledCombat,
				0,
				44,
				32,
				0,
				ConnectionEntry,
				Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::MiniMapPanelConnections), BattleScene2), 1),
				3);
		}
	}

	const GameValue Collection = Runtime.New(Kind::Vector);
	Runtime.InitializeList(Collection, 4);

	for (GameValue BattleScene3 = 0;
		BattleScene3 < Behavior::CombatRoomCount(Runtime, Runtime.Field(Self, FieldId::MiniMapPanelCombat));
		BattleScene3 = IntMath::Add(BattleScene3, 1))
	{
		const GameValue RoomLayout =
			Behavior::CombatRoomAt(Runtime, Runtime.Field(Self, FieldId::MiniMapPanelCombat), BattleScene3);
		Runtime.ClearCollection(Collection);

		if (BattleScene3 == Runtime.Field(Self, FieldId::MiniMapPanelMarkerIndex))
		{
			const GameValue Integer = Runtime.New(Kind::Integer);
			Runtime.BoxInteger(Integer, SaveGameLogic::CurrentClass(Runtime));
			Runtime.AppendElement(Collection, Integer);
		}

		if (Runtime.Field(RoomLayout, FieldId::RoomLayoutEntryFlag) != 0)
		{
			const GameValue Integer = Runtime.New(Kind::Integer);
			Runtime.BoxInteger(Integer, 4);
			Runtime.AppendElement(Collection, Integer);
		}

		if (Runtime.Field(RoomLayout, FieldId::RoomLayoutObjectCount) > 0)
		{
			const GameValue Integer = Runtime.New(Kind::Integer);
			Runtime.BoxInteger(Integer, 6);
			Runtime.AppendElement(Collection, Integer);

			if (Behavior::CombatHasRoomEvent(Runtime, Runtime.Field(Self, FieldId::MiniMapPanelCombat)) != 0)
			{
				const GameValue Integer2 = Runtime.New(Kind::Integer);
				Runtime.BoxInteger(Integer2, 8);
				Runtime.AppendElement(Collection, Integer2);
			}
		}
		else
		{
			if (Runtime.Field(RoomLayout, FieldId::RoomLayoutEntryIndex) > 0)
			{
				const GameValue Integer = Runtime.New(Kind::Integer);
				Runtime.BoxInteger(Integer, 5);
				Runtime.AppendElement(Collection, Integer);
			}
		}

		if (Runtime.IsEmpty(Collection) == 0)
		{
			const GameValue ConnectionEntry =
				Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::MiniMapPanelConnections), BattleScene3), 0);
			GameValue Index = IntMath::Add(ConnectionEntry,
				IntMath::Add(IntMath::Multiply(IntMath::Subtract(0, Runtime.Length(Collection)), 7), 7));

			for (GameValue Index2 = 0; Index2 < Runtime.Length(Collection); Index2 = IntMath::Add(Index2, 1))
			{
				const GameValue IconImage = Runtime.Field(Self, FieldId::MiniMapPanelIconImage);
				const GameValue CollectionEntry = Runtime.At(Collection, Index2);
				Runtime.Check(CollectionEntry, Kind::Integer);
				const GameValue ScaledElement = IntMath::Multiply(Runtime.UnboxInt(CollectionEntry), 14);
				DrawingContextLogic::DrawRegion(Runtime,
					Context,
					IconImage,
					ScaledElement,
					0,
					14,
					14,
					0,
					Index,
					Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::MiniMapPanelConnections), BattleScene3), 1),
					3);
				Index = IntMath::Add(Index, 14);
			}
		}
	}
}

GameValue MiniMapPanelLogic::GetCombat(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::MiniMapPanelCombat);
}

GameValue MiniMapPanelLogic::GetRoomAt(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.At(Runtime.Field(Self, FieldId::MiniMapPanelRooms), Index);
}

bool MiniMapPanelLogic::HandleHeldKey(Engine& Runtime, GameValue Self, GameValue Button)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const int ButtonCode = int(Button);

	if (ButtonCode == 1 || ButtonCode == 1024)
	{
		Runtime.SetField(Self,
			FieldId::MiniMapPanelScrollY,
			TextLayoutLogic::Maximum(
				Runtime, 0, IntMath::Subtract(Runtime.Field(Self, FieldId::MiniMapPanelScrollY), 8)));
		return true;
	}
	else if (ButtonCode == 2 || ButtonCode == 65536)
	{
		const GameValue VerticalStep = Runtime.Field(Self, FieldId::MiniMapPanelVerticalStep);
		Runtime.SetField(Self,
			FieldId::MiniMapPanelScrollY,
			TextLayoutLogic::Minimum(
				Runtime, VerticalStep, IntMath::Add(Runtime.Field(Self, FieldId::MiniMapPanelScrollY), 8)));
		return true;
	}
	else if (ButtonCode == 4 || ButtonCode == 4096)
	{
		Runtime.SetField(Self,
			FieldId::MiniMapPanelScrollX,
			TextLayoutLogic::Maximum(
				Runtime, 0, IntMath::Subtract(Runtime.Field(Self, FieldId::MiniMapPanelScrollX), 8)));
		return true;
	}
	else if (ButtonCode == 8 || ButtonCode == 16384)
	{
		const GameValue HorizontalStep = Runtime.Field(Self, FieldId::MiniMapPanelHorizontalStep);
		Runtime.SetField(Self,
			FieldId::MiniMapPanelScrollX,
			TextLayoutLogic::Minimum(
				Runtime, HorizontalStep, IntMath::Add(Runtime.Field(Self, FieldId::MiniMapPanelScrollX), 8)));
		return true;
	}
	else
	{
		return true;
	}
}

bool MiniMapPanelLogic::HandleKey(Engine& Runtime, GameValue Self, GameValue Button)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const int ButtonCode = int(Button);

	if (ButtonCode == 16 || ButtonCode == 32 || ButtonCode == 64 || ButtonCode == 8192 || ButtonCode == 1048576)
	{
		Behavior::PanelClose(Runtime, Self);
		return true;
	}
	else
	{
		return true;
	}
}

void MiniMapPanelLogic::InitializeCenteredMiniMap(
	Engine& Runtime, GameValue Self, GameValue Combat, GameValue, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScaledValue = IntMath::ShiftRight(IntMath::Subtract(GameLoopLogic::ScreenWidth(Runtime), 208), 1);
	PanelLogic::InitializePanelAtPosition(Runtime,
		Self,
		ScaledValue,
		IntMath::ShiftRight(IntMath::Subtract(GameLoopLogic::ScreenHeight(Runtime), 168), 1),
		208,
		168);
	Runtime.SetField(Self, FieldId::MiniMapPanelCombat, Combat);
	Runtime.SetField(Self, FieldId::MiniMapPanelMarkerIndex, Behavior::CombatStartRoom(Runtime, Combat));

	try
	{
		Runtime.SetField(Self,
			FieldId::MiniMapPanelMapImage,
			GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgUiUiMiniMapPng)));
		Runtime.SetField(Self,
			FieldId::MiniMapPanelPathImage,
			GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgUiUiMiniMapLuPng)));
		Runtime.SetField(Self,
			FieldId::MiniMapPanelIconImage,
			GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgUiUiMiniMapIconPng)));
		Runtime.SetField(Self,
			FieldId::MiniMapPanelWorldLabels,
			GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgMapWorldZidiPng)));
	}

	catch (const Fault& Error)
	{
		const GameValue CaughtException = Error.ExceptionHandle;

		if (!Runtime.Is(Error.ExceptionHandle, Kind::Exception))
		{
			throw;
		}

		Runtime.LogException(CaughtException);
	}

	Runtime.SetField(Self,
		FieldId::MiniMapPanelRooms,
		Runtime.Array(
			Kind::ArrayOfShort, Behavior::CombatRoomCount(Runtime, Runtime.Field(Self, FieldId::MiniMapPanelCombat))));
	Runtime.SetField(Self,
		FieldId::MiniMapPanelConnections,
		Runtime.Matrix(Kind::ArrayOfShort,
			{Behavior::CombatRoomCount(Runtime, Runtime.Field(Self, FieldId::MiniMapPanelCombat)), 2}));

	for (GameValue BattleScene = 0;
		BattleScene < Behavior::CombatRoomCount(Runtime, Runtime.Field(Self, FieldId::MiniMapPanelCombat));
		BattleScene = IntMath::Add(BattleScene, 1))
	{
		const GameValue RoomLayout =
			Behavior::CombatRoomAt(Runtime, Runtime.Field(Self, FieldId::MiniMapPanelCombat), BattleScene);
		const GameValue Rooms = Runtime.Field(Self, FieldId::MiniMapPanelRooms);
		Runtime.SetAt(Rooms, BattleScene, int16_t(int16_t(Runtime.Field(RoomLayout, FieldId::RoomLayoutRoomIndex))));
		const GameValue ConnectionEntry =
			Runtime.At(Runtime.Field(Self, FieldId::MiniMapPanelConnections), BattleScene);
		Runtime.SetAt(ConnectionEntry,
			0,
			int16_t(int16_t(IntMath::Add(26, IntMath::Multiply(RoomLayoutLogic::Width(Runtime, RoomLayout), 52)))));
		const GameValue ConnectionEntry2 =
			Runtime.At(Runtime.Field(Self, FieldId::MiniMapPanelConnections), BattleScene);
		Runtime.SetAt(ConnectionEntry2,
			1,
			int16_t(int16_t(IntMath::Add(21, IntMath::Multiply(RoomLayoutLogic::Height(Runtime, RoomLayout), 42)))));
	}

	const GameValue Combat2 =
		IntMath::Multiply(Behavior::CombatExitRoomIndex(Runtime, Runtime.Field(Self, FieldId::MiniMapPanelCombat)), 52);
	PanelLogic::SetOffset(Runtime,
		Self,
		Combat2,
		IntMath::Multiply(
			Behavior::CombatNextRoomIndex(Runtime, Runtime.Field(Self, FieldId::MiniMapPanelCombat)), 42));
	const GameValue Width = PanelLogic::GetWidth(Runtime, Self);

	if (Width < PanelLogic::GetInsetX(Runtime, Self))
	{
		const GameValue InsetX = PanelLogic::GetInsetX(Runtime, Self);
		Runtime.SetField(
			Self, FieldId::MiniMapPanelHorizontalStep, IntMath::Subtract(InsetX, PanelLogic::GetWidth(Runtime, Self)));
	}

	const GameValue Height = PanelLogic::GetHeight(Runtime, Self);

	if (Height < PanelLogic::GetInsetY(Runtime, Self))
	{
		const GameValue InsetY = PanelLogic::GetInsetY(Runtime, Self);
		Runtime.SetField(
			Self, FieldId::MiniMapPanelVerticalStep, IntMath::Subtract(InsetY, PanelLogic::GetHeight(Runtime, Self)));
	}

	const GameValue Combat3 = Runtime.Field(Self, FieldId::MiniMapPanelCombat);
	const GameValue MarkerIndex = RoomLayoutLogic::Width(
		Runtime, Behavior::CombatRoomAt(Runtime, Combat3, Runtime.Field(Self, FieldId::MiniMapPanelMarkerIndex)));
	const GameValue Combat4 = Runtime.Field(Self, FieldId::MiniMapPanelCombat);
	const GameValue MarkerIndex2 = RoomLayoutLogic::Height(
		Runtime, Behavior::CombatRoomAt(Runtime, Combat4, Runtime.Field(Self, FieldId::MiniMapPanelMarkerIndex)));
	MiniMapPanelLogic::SetViewport(Runtime, Self, MarkerIndex, MarkerIndex2);
}

void MiniMapPanelLogic::InitializeMiniMapPanel(Engine& Runtime, GameValue Self, GameValue Combat)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	MiniMapPanelLogic::InitializeCenteredMiniMap(Runtime, Self, Combat, 208, 168);
}

void MiniMapPanelLogic::SetViewport(
	Engine& Runtime, GameValue Self, GameValue SetViewportInput, GameValue SetViewportInput2)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue TotalSetViewportInput = IntMath::Add(IntMath::Multiply(SetViewportInput, 52), 26);
	Runtime.SetField(Self,
		FieldId::MiniMapPanelScrollX,
		IntMath::Subtract(TotalSetViewportInput, IntMath::ShiftRight(PanelLogic::GetWidth(Runtime, Self), 1)));
	const GameValue AdjustedSetViewportInput2 = IntMath::Add(IntMath::Multiply(SetViewportInput2, 42), 21);
	Runtime.SetField(Self,
		FieldId::MiniMapPanelScrollY,
		IntMath::Subtract(AdjustedSetViewportInput2, IntMath::ShiftRight(PanelLogic::GetHeight(Runtime, Self), 1)));
	const GameValue ScrollX = Runtime.Field(Self, FieldId::MiniMapPanelScrollX);
	Runtime.SetField(Self,
		FieldId::MiniMapPanelScrollX,
		TextLayoutLogic::ClampValue(Runtime, ScrollX, 0, Runtime.Field(Self, FieldId::MiniMapPanelHorizontalStep)));
	const GameValue ScrollY = Runtime.Field(Self, FieldId::MiniMapPanelScrollY);
	Runtime.SetField(Self,
		FieldId::MiniMapPanelScrollY,
		TextLayoutLogic::ClampValue(Runtime, ScrollY, 0, Runtime.Field(Self, FieldId::MiniMapPanelVerticalStep)));
}

GameValue QuestPanelLogic::ColorForValue(Engine& Runtime, GameValue ColorForValueInput)
{
	Frame Scope(Runtime, Kind::QuestPanel, __FUNCTION__);

	const GameValue Index =
		IntMath::Add(32, IntMath::ShiftLeft(Runtime.FontHeight(DrawingContextLogic::GetFont(Runtime)), 1));

	GameValue Index2 = 0;

	if (SaveGameLogic::HasFlag(Runtime, ColorForValueInput) != 0)
	{
		Index2 = IntMath::Add(Index, Runtime.FontHeight(DrawingContextLogic::GetFont(Runtime)));
	}
	else
	{
		Index2 = IntMath::Add(Index, IntMath::ShiftLeft(Runtime.FontHeight(DrawingContextLogic::GetFont(Runtime)), 1));
	}

	return IntMath::Add(Index2, 60);
}

void QuestPanelLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Width = PanelLogic::GetWidth(Runtime, Self);
	InterfaceSkinLogic::Draw9(Runtime, Context, 0, 0, Width, PanelLogic::GetHeight(Runtime, Self));
	const GameValue ScaledValue = IntMath::ShiftRight(PanelLogic::GetWidth(Runtime, Self), 1);
	DrawingContextLogic::SetColor(Runtime, Context, RenderColors::White);
	const GameValue StageNames = Runtime.Static(Kind::Campaign, Shared::CampaignStageNames);
	DrawingContextLogic::DrawString(Runtime,
		Context,
		Runtime.At(StageNames, Runtime.Field(Self, FieldId::QuestPanelSelection)),
		ScaledValue,
		LayoutRules::QuestPanelDrawStringY,
		33);
	DrawingContextLogic::SetColor(Runtime, Context, RenderColors::RgbAA8D60);
	DrawingContextLogic::DrawLine(Runtime,
		Context,
		LayoutRules::QuestPanelDrawLineStartX,
		LayoutRules::QuestPanelDrawLineStartY,
		IntMath::Subtract(PanelLogic::GetWidth(Runtime, Self), 4),
		LayoutRules::QuestPanelDrawLineEndY);
	DrawingContextLogic::DrawImage(Runtime,
		Context,
		Runtime.Field(Self, FieldId::QuestPanelBackground),
		ScaledValue,
		LayoutRules::QuestPanelDrawImageY,
		3);
	const GameValue LevelText =
		Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinLevelText);
	DrawingContextLogic::DrawImage(
		Runtime, Context, LevelText, IntMath::Subtract(ScaledValue, 60), LayoutRules::QuestPanelDrawImageYStep2, 36);
	const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

	const GameValue LevelRanges = Runtime.Static(Kind::Campaign, Shared::CampaignLevelRanges);
	const GameValue Difficulty = Runtime.At(LevelRanges, SaveGameLogic::GetDifficulty(Runtime));
	const GameValue TextBuilder = Runtime.AppendNumber(
		TextBuffer, Runtime.At(Runtime.At(Difficulty, Runtime.Field(Self, FieldId::QuestPanelSelection)), 0));
	const GameValue TextBuilder2 = Runtime.AppendText(TextBuilder, Runtime.Intern(GameMessages::QuestPanelDrawLabel));
	const GameValue LevelRanges2 = Runtime.Static(Kind::Campaign, Shared::CampaignLevelRanges);
	const GameValue Difficulty2 = Runtime.At(LevelRanges2, SaveGameLogic::GetDifficulty(Runtime));
	const GameValue Text = Runtime.FinishText(Runtime.AppendNumber(
		TextBuilder2, Runtime.At(Runtime.At(Difficulty2, Runtime.Field(Self, FieldId::QuestPanelSelection)), 1)));
	InterfaceSkinLogic::Draw4(Runtime,
		Context,
		LayoutRules::QuestPanelDraw4X,
		Text,
		IntMath::Subtract(ScaledValue, 42),
		LayoutRules::QuestPanelDraw4OriginY,
		LayoutRules::QuestPanelDraw4Width);
	DrawingContextLogic::SetColor(Runtime, Context, RenderColors::RgbAA8D60);
	DrawingContextLogic::DrawLine(Runtime,
		Context,
		LayoutRules::QuestPanelDrawLineStartX,
		LayoutRules::QuestPanelDrawLineStartYStep2,
		IntMath::Subtract(PanelLogic::GetWidth(Runtime, Self), 4),
		LayoutRules::QuestPanelDrawLineEndYStep2);

	if (SaveGameLogic::HasFlag(Runtime, Runtime.Field(Self, FieldId::QuestPanelSelection)) != 0)
	{
		DrawingContextLogic::SetColor(Runtime, Context, RenderColors::Red);
		const GameValue Text2 = Runtime.Intern(GameMessages::QuestPanelDrawLabel2);
		DrawingContextLogic::DrawString(Runtime,
			Context,
			Text2,
			IntMath::ShiftRight(PanelLogic::GetWidth(Runtime, Self), 1),
			LayoutRules::QuestPanelDrawStringYStep2,
			17);
	}
	else
	{
		DrawingContextLogic::SetColor(Runtime, Context, RenderColors::White);
		DrawingContextLogic::DrawString(Runtime,
			Context,
			Runtime.Intern(GameMessages::QuestPanelDrawLabel3),
			LayoutRules::QuestPanelDrawStringX,
			LayoutRules::QuestPanelDrawStringYStep2,
			20);
		const GameValue Sum = IntMath::Add(86, Runtime.FontHeight(DrawingContextLogic::GetFont(Runtime)));
		DrawingContextLogic::SetColor(Runtime, Context, RenderColors::RgbF8CC1C);
		const GameValue TextBuffer2 = Runtime.New(Kind::StringBuffer);

		const GameValue TextBuilder3 =
			Runtime.AppendText(TextBuffer2, Runtime.Intern(GameMessages::QuestPanelDrawLabel4));
		const GameValue MarkerX = Runtime.Static(Kind::Campaign, Shared::CampaignMarkerX);
		DrawingContextLogic::DrawString(Runtime,
			Context,
			Runtime.FinishText(Runtime.AppendText(TextBuilder3,
				Runtime.NumberText(Runtime.At(MarkerX, Runtime.Field(Self, FieldId::QuestPanelSelection))))),
			LayoutRules::QuestPanelDrawStringXStep2,
			Sum,
			20);
		GameValue Total = IntMath::Add(Sum, Runtime.FontHeight(DrawingContextLogic::GetFont(Runtime)));
		const GameValue MarkerY = Runtime.Static(Kind::Campaign, Shared::CampaignMarkerY);

		if (Runtime.At(MarkerY, Runtime.Field(Self, FieldId::QuestPanelSelection)) >= 0)
		{
			const GameValue EffectValues = Runtime.Static(Kind::Campaign, Shared::CampaignEffectValues);
			DrawingContextLogic::SetColor(
				Runtime, Context, Runtime.At(EffectValues, Runtime.Field(Self, FieldId::QuestPanelSelection)));
			const GameValue TextBuffer3 = Runtime.New(Kind::StringBuffer);

			const GameValue TextBuilder4 =
				Runtime.AppendText(TextBuffer3, Runtime.Intern(GameMessages::QuestPanelDrawLabel5));
			const GameValue Choices = Runtime.Static(Kind::Consumable, Shared::ConsumableChoices);
			const GameValue MarkerY2 = Runtime.Static(Kind::Campaign, Shared::CampaignMarkerY);
			const GameValue TextBuilder5 = Runtime.AppendText(TextBuilder4,
				Runtime.At(Choices, Runtime.At(MarkerY2, Runtime.Field(Self, FieldId::QuestPanelSelection))));
			const GameValue TextBuilder6 =
				Runtime.AppendText(TextBuilder5, Runtime.Intern(GameMessages::QuestPanelDrawLabel6));
			const GameValue Descriptions = Runtime.Static(Kind::Campaign, Shared::CampaignDescriptions);
			const GameValue CurrentClass = Runtime.At(Descriptions, SaveGameLogic::CurrentClass(Runtime));
			const GameValue TextBuilder7 = Runtime.AppendText(
				TextBuilder6, Runtime.At(CurrentClass, Runtime.Field(Self, FieldId::QuestPanelSelection)));
			const GameValue Text2 = Runtime.FinishText(
				Runtime.AppendText(TextBuilder7, Runtime.Intern(GameMessages::QuestPanelDrawLabel7)));
			const GameValue Text3 =
				TextLayoutLogic::WrapText(Runtime, Text2, IntMath::Subtract(PanelLogic::GetWidth(Runtime, Self), 32));

			for (GameValue TextIndex = 0; TextIndex < Runtime.Length(Text3); TextIndex = IntMath::Add(TextIndex, 1))
			{
				DrawingContextLogic::DrawString(
					Runtime, Context, Runtime.At(Text3, TextIndex), LayoutRules::QuestPanelDrawStringXStep2, Total, 20);
				Total = IntMath::Add(Total, Runtime.FontHeight(DrawingContextLogic::GetFont(Runtime)));
			}
		}
	}

	const GameValue ConfirmButton =
		Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinConfirmButton);
	DrawingContextLogic::DrawImage(Runtime, Context, ConfirmButton, 0, PanelLogic::GetHeight(Runtime, Self), 20);
	const GameValue BackButton =
		Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinBackButton);
	const GameValue Width2 = PanelLogic::GetWidth(Runtime, Self);
	DrawingContextLogic::DrawImage(Runtime, Context, BackButton, Width2, PanelLogic::GetHeight(Runtime, Self), 24);
}

bool QuestPanelLogic::HandleKey(Engine& Runtime, GameValue Self, GameValue Button)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const int ButtonCode = int(Button);

	if (ButtonCode == 16 || ButtonCode == 32 || ButtonCode == 8192)
	{
		const GameValue Campaign = Runtime.New(Kind::Campaign);
		CampaignLogic::InitializeCampaign(Runtime, Campaign, Runtime.Field(Self, FieldId::QuestPanelSelection));
		GameLoopLogic::RequestScene(Runtime, Campaign);
		return true;
	}
	else if (ButtonCode == 64)
	{
		Behavior::PanelClose(Runtime, Self);
		const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
		const GameValue BattlefieldPicker = Runtime.New(Kind::BattlefieldPicker);
		BattlefieldPickerLogic::InitializeBattlefieldPicker(
			Runtime, BattlefieldPicker, Runtime.Field(Self, FieldId::QuestPanelSelection));
		SceneLogic::OpenPanel(Runtime, CurrentScene, BattlefieldPicker);
		return true;
	}
	else
	{
		static_cast<void>(PanelLogic::HandleKey(Runtime, Self, Button));
		return true;
	}
}

void QuestPanelLogic::InitializeQuestPanel(Engine& Runtime, GameValue Self, GameValue Selection)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScreenHeight = GameLoopLogic::ScreenHeight(Runtime);
	const GameValue ScaledScreenHeight =
		IntMath::ShiftRight(IntMath::Subtract(ScreenHeight, QuestPanelLogic::ColorForValue(Runtime, Selection)), 1);
	const GameValue Difference = IntMath::Subtract(GameLoopLogic::ScreenWidth(Runtime), 32);
	PanelLogic::InitializePanelAtPosition(
		Runtime, Self, 16, ScaledScreenHeight, Difference, QuestPanelLogic::ColorForValue(Runtime, Selection));
	Runtime.SetField(Self, FieldId::QuestPanelSelection, Selection);

	try
	{
		Runtime.SetField(Self,
			FieldId::QuestPanelBackground,
			GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgUiPbcPng)));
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

void ShortcutPickerLogic::HandleAction(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue SelectedText = OptionPanelLogic::SelectedText(Runtime, Self);

	if (Runtime.TextEquals(SelectedText, Runtime.Intern(GameMessages::ShortcutPickerHandleActionLabel)) != 0)
	{
		static_cast<void>(
			SkillPanelLogic::EnableSkillMode(Runtime, Runtime.Field(Self, FieldId::ShortcutPickerSkillPanel), 1));
		SelectionPanelLogic::Close(Runtime, Self);
		return;
	}

	SkillActionsLogic::HandleAction(Runtime, Self);
}

void ShortcutPickerLogic::InitializeShortcutPicker(
	Engine& Runtime, GameValue Self, GameValue SkillPanel, GameValue, GameValue SkillDefinition)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	SkillActionsLogic::InitializeSkillActions(Runtime, Self, 1, SkillDefinition);
	Runtime.SetField(Self, FieldId::ShortcutPickerSkillPanel, SkillPanel);
}

void StagePickerLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Height = PanelLogic::GetHeight(Runtime, Self);
	GameValue Index =
		IntMath::ShiftRight(IntMath::Subtract(Height, Runtime.Field(Self, FieldId::StagePickerStageCount)), 1);

	for (GameValue Index2 = 0; Index2 < Runtime.Length(Runtime.Field(Self, FieldId::StagePickerStageOrder));
		Index2 = IntMath::Add(Index2, 1))
	{
		const GameValue Index3 = IntMath::Add(Index, 4);

		InterfaceSkinLogic::Draw9(Runtime,
			Context,
			LayoutRules::StagePickerDraw9X,
			Index3,
			IntMath::Subtract(PanelLogic::GetWidth(Runtime, Self), 48),
			LayoutRules::StagePickerDraw9OriginY);

		if (Index2 == Runtime.Field(Self, FieldId::StagePickerStageIndex))
		{
			DrawingContextLogic::SetColor(Runtime, Context, -10223616);
			const GameValue AdjustedIndex = IntMath::Add(Index3, 2);
			DrawingContextLogic::FillRectangle(Runtime,
				Context,
				LayoutRules::StagePickerDrawFillRectangleX,
				AdjustedIndex,
				IntMath::Subtract(PanelLogic::GetWidth(Runtime, Self), 52),
				LayoutRules::StagePickerDrawFillRectangleHeight);
		}

		const GameValue Index5 = IntMath::Add(Index3, 24);
		const GameValue ScaledValue = IntMath::ShiftRight(PanelLogic::GetWidth(Runtime, Self), 1);
		const GameValue Font = DrawingContextLogic::GetFont(Runtime);
		const GameValue Instance =
			Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextStageNames);
		const GameValue Index6 = IntMath::Add(
			IntMath::Subtract(ScaledValue,
				IntMath::ShiftRight(
					Runtime.MeasureText(Font,
						Runtime.At(Instance, Runtime.At(Runtime.Field(Self, FieldId::StagePickerStageOrder), Index2))),
					1)),
			-8);

		if (ItemRewardsLogic::RewardType(Runtime, SaveGameLogic::ReadItemRewards(Runtime)) > 0)
		{
			const GameValue RewardParameter =
				ItemRewardsLogic::RewardParameter(Runtime, SaveGameLogic::ReadItemRewards(Runtime), 0);

			if (RewardParameter == Runtime.At(Runtime.Field(Self, FieldId::StagePickerStageOrder), Index2))
			{
				Behavior::WorldObjectSetPosition(
					Runtime, Runtime.Field(Self, FieldId::StagePickerAnimatedObject), Index6, Index5, 0);
				Behavior::AnimatedObjectTick(Runtime, Runtime.Field(Self, FieldId::StagePickerAnimatedObject));
				Behavior::WorldObjectDraw(Runtime, Runtime.Field(Self, FieldId::StagePickerAnimatedObject), Context, 0);
			}
		}

		const GameValue Index7 = IntMath::Add(Index5, 2);
		DrawingContextLogic::SetColor(Runtime, Context, RenderColors::RgbAA8D60);
		DrawingContextLogic::DrawLine(Runtime,
			Context,
			LayoutRules::StagePickerDrawLineStartX,
			Index7,
			IntMath::Subtract(PanelLogic::GetWidth(Runtime, Self), 32),
			Index7);
		const GameValue Index8 = IntMath::Add(Index7, 2);
		const GameValue CaptureClip = DrawingContextLogic::CaptureClip(Runtime, Context);
		const GameValue AdjustedIndex2 = IntMath::Add(Index8, 6);
		DrawingContextLogic::SetClip(Runtime,
			Context,
			LayoutRules::StagePickerDrawSetClipX,
			AdjustedIndex2,
			IntMath::Subtract(PanelLogic::GetWidth(Runtime, Self), 60),
			LayoutRules::StagePickerDrawSetClipHeight);
		const GameValue Sum =
			IntMath::Add(30, IntMath::ShiftRight(IntMath::Subtract(PanelLogic::GetWidth(Runtime, Self), 60), 1));
		const GameValue StageImageEntry = Runtime.At(Runtime.Field(Self, FieldId::StagePickerStageImages), Index2);
		DrawingContextLogic::DrawImage(Runtime, Context, StageImageEntry, Sum, IntMath::Subtract(Index8, 2), 20);
		const GameValue StageImageEntry2 = Runtime.At(Runtime.Field(Self, FieldId::StagePickerStageImages), Index2);
		DrawingContextLogic::DrawTransformedImage(
			Runtime, Context, StageImageEntry2, 2, Sum, IntMath::Subtract(Index8, 2), 24);
		const GameValue AdjustedIndex3 = IntMath::Add(Index3, 4);
		DrawingContextLogic::SetClip(Runtime,
			Context,
			LayoutRules::StagePickerDrawSetClipXStep2,
			AdjustedIndex3,
			IntMath::Subtract(PanelLogic::GetWidth(Runtime, Self), 56),
			LayoutRules::StagePickerDrawSetClipHeightStep2);
		const GameValue AnimatedObjectEntry =
			Runtime.At(Runtime.Field(Self, FieldId::StagePickerAnimatedObjects), Index2);
		const GameValue Instance2 =
			Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextStageParameters);
		const GameValue StageOrderEntry =
			Runtime.At(Instance2, Runtime.At(Runtime.Field(Self, FieldId::StagePickerStageOrder), Index2));
		const GameValue Difference = IntMath::Subtract(IntMath::Subtract(PanelLogic::GetWidth(Runtime, Self), 24), 32);
		AnimatedObjectLogic::Draw2(Runtime,
			AnimatedObjectEntry,
			Context,
			StageOrderEntry,
			LayoutRules::StagePickerDraw2Y,
			Difference,
			IntMath::Add(Index8, 48));
		DrawingContextLogic::RestoreClip(Runtime, Context, CaptureClip);
		const GameValue LevelText =
			Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinLevelText);
		const GameValue AdjustedIndex4 = IntMath::Subtract(IntMath::Add(Index3, 80), 2);
		DrawingContextLogic::DrawImage(Runtime,
			Context,
			LevelText,
			LayoutRules::StagePickerDrawImageX,
			IntMath::Subtract(AdjustedIndex4, Runtime.FontHeight(DrawingContextLogic::GetFont(Runtime))),
			36);
		const GameValue Instance3 =
			Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextStageLevels);
		const GameValue StageOrderEntry2 = Runtime.At(
			Runtime.At(Instance3, Runtime.At(Runtime.Field(Self, FieldId::StagePickerStageOrder), Index2)), 1);
		const GameValue LevelFactors = Runtime.Static(Kind::Combat, Shared::CombatLevelFactors);
		const GameValue Index9 =
			IntMath::Add(StageOrderEntry2, Runtime.At(LevelFactors, SaveGameLogic::GetDifficulty(Runtime)));
		const GameValue Text = Runtime.NumberText(Index9);
		const GameValue AdjustedIndex5 = IntMath::Subtract(IntMath::Add(Index3, 80), 2);
		InterfaceSkinLogic::Draw4(Runtime,
			Context,
			LayoutRules::StagePickerDraw4X,
			Text,
			LayoutRules::StagePickerDraw4OriginX,
			IntMath::Subtract(AdjustedIndex5, Runtime.FontHeight(DrawingContextLogic::GetFont(Runtime))),
			LayoutRules::StagePickerDraw4Width);
		const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

		const GameValue TextBuilder =
			Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::StagePickerDrawLabel));
		const GameValue Instance6 =
			Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextActorNames);
		const GameValue Instance4 =
			Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextStageEnemies);
		const GameValue Text2 = Runtime.FinishText(Runtime.AppendText(TextBuilder,
			Runtime.At(Instance6,
				Runtime.At(Instance4, Runtime.At(Runtime.Field(Self, FieldId::StagePickerStageOrder), Index2)))));
		DrawingContextLogic::DrawStyledText(Runtime,
			Context,
			Text2,
			0,
			RenderColors::Red,
			LayoutRules::StagePickerDrawStyledTextX,
			IntMath::Subtract(IntMath::Add(Index3, 80), 2),
			36);
		const GameValue Instance5 =
			Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextStageNames);
		const GameValue StageOrderEntry3 =
			Runtime.At(Instance5, Runtime.At(Runtime.Field(Self, FieldId::StagePickerStageOrder), Index2));
		const GameValue ScaledValue2 = IntMath::ShiftRight(PanelLogic::GetWidth(Runtime, Self), 1);
		DrawingContextLogic::DrawStyledText(Runtime,
			Context,
			StageOrderEntry3,
			RenderColors::RgbAA8D60,
			RenderColors::RgbE8D2AF,
			ScaledValue2,
			IntMath::Subtract(Index8, 2),
			33);
		const GameValue ItemRewardsO = SaveGameLogic::ReadItemRewards(Runtime);

		if (ItemRewardsLogic::HasReward(
				Runtime, ItemRewardsO, Runtime.At(Runtime.Field(Self, FieldId::StagePickerStageOrder), Index2)) != 0)
		{
			const GameValue AdjustedIndex = IntMath::Add(Index3, 2);
			InterfaceSkinLogic::Draw8(Runtime,
				Context,
				LayoutRules::StagePickerDraw8X,
				LayoutRules::StagePickerDraw8Y,
				AdjustedIndex,
				IntMath::Subtract(PanelLogic::GetWidth(Runtime, Self), 52),
				LayoutRules::StagePickerDraw8Width);
			const GameValue LockImage = Runtime.Field(Self, FieldId::StagePickerLockImage);
			const GameValue ScaledValue3 = IntMath::ShiftRight(PanelLogic::GetWidth(Runtime, Self), 1);
			DrawingContextLogic::DrawImage(Runtime, Context, LockImage, ScaledValue3, IntMath::Add(Index3, 40), 3);
		}

		Index = IntMath::Add(Index8, 56);
	}

	const GameValue Width = PanelLogic::GetWidth(Runtime, Self);
	InterfaceSkinLogic::Draw11(Runtime, Context, Width, PanelLogic::GetHeight(Runtime, Self));
}

GameValue StagePickerLogic::GetStageIndex(Engine& Runtime, GameValue StagePicker)
{
	Frame Scope(Runtime, Kind::StagePicker, __FUNCTION__);

	return Runtime.Field(StagePicker, FieldId::StagePickerStageIndex);
}

GameValue StagePickerLogic::GetStageOrder(Engine& Runtime, GameValue StagePicker)
{
	Frame Scope(Runtime, Kind::StagePicker, __FUNCTION__);

	return Runtime.Field(StagePicker, FieldId::StagePickerStageOrder);
}

bool StagePickerLogic::HandleKey(Engine& Runtime, GameValue Self, GameValue Button)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const int ButtonCode = int(Button);

	if (ButtonCode == 1 || ButtonCode == 1024)
	{
		if (Runtime.Field(Self, FieldId::StagePickerStageIndex) <= 0)
		{
			return true;
		}

		const GameValue ItemRewardsO = SaveGameLogic::ReadItemRewards(Runtime);
		const GameValue StageOrder2 = Runtime.Field(Self, FieldId::StagePickerStageOrder);

		if (ItemRewardsLogic::HasReward(Runtime,
				ItemRewardsO,
				Runtime.At(StageOrder2, IntMath::Subtract(Runtime.Field(Self, FieldId::StagePickerStageIndex), 1))) !=
			0)
		{
			return true;
		}

		Runtime.SetField(Self,
			FieldId::StagePickerStageIndex,
			IntMath::Subtract(Runtime.Field(Self, FieldId::StagePickerStageIndex), 1));
		return true;
	}
	else if (ButtonCode == 2 || ButtonCode == 65536)
	{
		const GameValue StageIndex = Runtime.Field(Self, FieldId::StagePickerStageIndex);

		if (StageIndex >= IntMath::Subtract(Runtime.Length(Runtime.Field(Self, FieldId::StagePickerStageOrder)), 1))
		{
			return true;
		}

		const GameValue ItemRewardsO = SaveGameLogic::ReadItemRewards(Runtime);
		const GameValue StageOrder2 = Runtime.Field(Self, FieldId::StagePickerStageOrder);

		if (ItemRewardsLogic::HasReward(Runtime,
				ItemRewardsO,
				Runtime.At(StageOrder2, IntMath::Add(Runtime.Field(Self, FieldId::StagePickerStageIndex), 1))) != 0)
		{
			return true;
		}

		Runtime.SetField(
			Self, FieldId::StagePickerStageIndex, IntMath::Add(Runtime.Field(Self, FieldId::StagePickerStageIndex), 1));
		return true;
	}
	else if (ButtonCode == 16 || ButtonCode == 32 || ButtonCode == 8192)
	{
		const GameValue ItemRewardsO = SaveGameLogic::ReadItemRewards(Runtime);
		const GameValue StageOrder2 = Runtime.Field(Self, FieldId::StagePickerStageOrder);

		if (ItemRewardsLogic::HasReward(Runtime,
				ItemRewardsO,
				Runtime.At(StageOrder2, Runtime.Field(Self, FieldId::StagePickerStageIndex))) != 0)
		{
			const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
			const GameValue ChoiceAction = Runtime.New(Kind::ChoiceAction);
			ChoiceActionLogic::InitializeChoiceAction(
				Runtime, ChoiceAction, Runtime.Intern(GameMessages::StagePickerHandleKeyLabel), 0);
			SceneLogic::OpenPanel(Runtime, CurrentScene, ChoiceAction);
			return true;
		}

		if (ItemRewardsLogic::RewardType(Runtime, SaveGameLogic::ReadItemRewards(Runtime)) == 1)
		{
			const GameValue RewardParameter =
				ItemRewardsLogic::RewardParameter(Runtime, SaveGameLogic::ReadItemRewards(Runtime), 0);
			const GameValue StageOrder3 = Runtime.Field(Self, FieldId::StagePickerStageOrder);

			if (RewardParameter == Runtime.At(StageOrder3, Runtime.Field(Self, FieldId::StagePickerStageIndex)))
			{
				const GameValue StageEntryScene = Runtime.New(Kind::StageEntryScene);
				StageEntrySceneLogic::InitializeStageEntryScene(Runtime,
					StageEntryScene,
					Self,
					ItemRewardsLogic::RewardParameter(Runtime, SaveGameLogic::ReadItemRewards(Runtime), 1),
					1);
				GameLoopLogic::RequestScene(Runtime, StageEntryScene);
				return true;
			}
		}

		const GameValue StageIndex = Runtime.Field(Self, FieldId::StagePickerStageIndex);
		const GameValue Instance =
			Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextStageLevels);
		const GameValue StageOrderEntry = Runtime.At(
			Runtime.At(Instance, Runtime.At(Runtime.Field(Self, FieldId::StagePickerStageOrder), StageIndex)), 1);
		const GameValue LevelFactors = Runtime.Static(Kind::Combat, Shared::CombatLevelFactors);
		const GameValue HandleKeyStep =
			IntMath::Add(StageOrderEntry, Runtime.At(LevelFactors, SaveGameLogic::GetDifficulty(Runtime)));
		const GameValue DeltaHandleKeyStep = IntMath::Subtract(TextLayoutLogic::Minimum(Runtime, 99, HandleKeyStep), 5);
		const GameValue CurrentLevel = SaveGameLogic::CurrentLevel(Runtime) <= DeltaHandleKeyStep;

		if (CurrentLevel != 0)
		{
			const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
			const GameValue LevelWarning = Runtime.New(Kind::LevelWarning);
			const GameValue StageOrder3 = Runtime.Field(Self, FieldId::StagePickerStageOrder);
			LevelWarningLogic::InitializeLevelWarning(
				Runtime, LevelWarning, StageOrder3, Runtime.Field(Self, FieldId::StagePickerStageIndex));
			static_cast<void>(PanelStackLogic::AddPanel(Runtime, CurrentScene, LevelWarning));
			return true;
		}

		const GameValue StageOrder = Runtime.Field(Self, FieldId::StagePickerStageOrder);
		GameLoopLogic::RequestScene(Runtime,
			MovementTargetLogic::CreateMovementTarget(
				Runtime, Runtime.At(StageOrder, Runtime.Field(Self, FieldId::StagePickerStageIndex))));
		return true;
	}
	else if (ButtonCode == 64)
	{
		Behavior::PanelClose(Runtime, Self);
		return true;
	}
	else
	{
		return true;
	}
}

void StagePickerLogic::InitializeStagePicker(Engine& Runtime, GameValue Self, GameValue Data)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScreenWidth = GameLoopLogic::ScreenWidth(Runtime);
	PanelLogic::InitializePanelAtPosition(Runtime, Self, 0, 0, ScreenWidth, GameLoopLogic::ScreenHeight(Runtime));
	Runtime.SetField(Self, FieldId::StagePickerStageOrder, Data);
	Runtime.SetField(Self,
		FieldId::StagePickerStageCount,
		IntMath::Multiply(88, Runtime.Length(Runtime.Field(Self, FieldId::StagePickerStageOrder))));

	try
	{
		Runtime.SetField(Self,
			FieldId::StagePickerLockImage,
			GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgUiStageLockPng)));
		Runtime.SetField(Self,
			FieldId::StagePickerStageImages,
			Runtime.Array(Kind::ArrayOfObject, Runtime.Length(Runtime.Field(Self, FieldId::StagePickerStageOrder))));
		Runtime.SetField(Self,
			FieldId::StagePickerAnimatedObjects,
			Runtime.Array(Kind::ArrayOfObject, Runtime.Length(Runtime.Field(Self, FieldId::StagePickerStageOrder))));

		for (GameValue Index = 0; Index < Runtime.Length(Runtime.Field(Self, FieldId::StagePickerStageOrder));
			Index = IntMath::Add(Index, 1))
		{
			const GameValue StageImages = Runtime.Field(Self, FieldId::StagePickerStageImages);
			const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

			const GameValue TextBuilder = Runtime.AppendText(TextBuffer, Runtime.Intern(ResourceNames::PathResImgUi));
			const GameValue Instance =
				Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextStageLabels);
			const GameValue TextBuilder2 = Runtime.AppendText(TextBuilder,
				Runtime.At(Instance, Runtime.At(Runtime.Field(Self, FieldId::StagePickerStageOrder), Index)));
			Runtime.SetAt(StageImages,
				Index,
				GameLoopLogic::LoadBitmapResource(Runtime,
					Runtime.FinishText(Runtime.AppendText(TextBuilder2, Runtime.Intern(ResourceNames::PathPng)))));
			const GameValue AnimatedObjects = Runtime.Field(Self, FieldId::StagePickerAnimatedObjects);
			const GameValue AnimatedObject = Runtime.New(Kind::AnimatedObject);
			const GameValue Instance3 =
				Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextActorLabels);
			const GameValue Instance2 =
				Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextStageEnemies);
			AnimatedObjectLogic::InitializeAnimatedObject(Runtime,
				AnimatedObject,
				Runtime.At(Instance3,
					Runtime.At(Instance2, Runtime.At(Runtime.Field(Self, FieldId::StagePickerStageOrder), Index))),
				0,
				0,
				0);
			Runtime.SetAt(AnimatedObjects, Index, AnimatedObject);
			Behavior::AnimatedObjectOnAttach(
				Runtime, Runtime.At(Runtime.Field(Self, FieldId::StagePickerAnimatedObjects), Index));
		}

		const GameValue AnimatedObject2 = Runtime.New(Kind::AnimatedObject);
		AnimatedObjectLogic::InitializeAnimatedObject(
			Runtime, AnimatedObject2, Runtime.Intern(GameMessages::StagePickerSetupLabel), 0, 0, 0);
		Runtime.SetField(Self, FieldId::StagePickerAnimatedObject, AnimatedObject2);
		Behavior::AnimatedObjectOnAttach(Runtime, Runtime.Field(Self, FieldId::StagePickerAnimatedObject));
		AnimatedObjectLogic::StartAction(Runtime, Runtime.Field(Self, FieldId::StagePickerAnimatedObject), 1);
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

void StagePickerLogic::OnDetach(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	PanelLogic::OnDetach(Runtime, Self);

	for (GameValue RowIndex = 0; RowIndex < Runtime.Length(Runtime.Field(Self, FieldId::StagePickerAnimatedObjects));
		RowIndex = IntMath::Add(RowIndex, 1))
	{
		AnimatedObjectLogic::UpdateTiles(
			Runtime, Runtime.At(Runtime.Field(Self, FieldId::StagePickerAnimatedObjects), RowIndex));
		Behavior::AnimatedObjectOnDetach(
			Runtime, Runtime.At(Runtime.Field(Self, FieldId::StagePickerAnimatedObjects), RowIndex));
	}
}

void VictoryPanelLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScaledValue = IntMath::ShiftRight(PanelLogic::GetHeight(Runtime, Self), 1);
	const GameValue ScaledValue2 = IntMath::ShiftRight(PanelLogic::GetWidth(Runtime, Self), 1);
	const GameValue AdjustedScaledValue = IntMath::Subtract(ScaledValue, 24);
	InterfaceSkinLogic::Draw7(Runtime,
		Context,
		0,
		AdjustedScaledValue,
		PanelLogic::GetWidth(Runtime, Self),
		LayoutRules::VictoryPanelDraw7OriginY);

	const int ResultType = int(Runtime.Field(Self, FieldId::VictoryPanelResultType));

	if (ResultType == 0 || ResultType == 1 || ResultType == 2)
	{
		const GameValue CaptureClip = DrawingContextLogic::CaptureClip(Runtime, Context);
		const GameValue Width = PanelLogic::GetWidth(Runtime, Self);
		DrawingContextLogic::SetClip(
			Runtime, Context, 0, 0, Width, IntMath::ShiftRight(PanelLogic::GetHeight(Runtime, Self), 1));
		const GameValue VictoryImage = Runtime.Field(Self, FieldId::VictoryPanelVictoryImage);
		DrawingContextLogic::DrawImage(Runtime,
			Context,
			VictoryImage,
			IntMath::Subtract(ScaledValue2, Runtime.Field(Self, FieldId::VictoryPanelScore)),
			ScaledValue,
			3);
		const GameValue Width2 = PanelLogic::GetWidth(Runtime, Self);
		DrawingContextLogic::SetClip(
			Runtime, Context, 0, ScaledValue, Width2, IntMath::ShiftRight(PanelLogic::GetHeight(Runtime, Self), 1));
		const GameValue VictoryImage2 = Runtime.Field(Self, FieldId::VictoryPanelVictoryImage);
		DrawingContextLogic::DrawImage(Runtime,
			Context,
			VictoryImage2,
			IntMath::Add(ScaledValue2, Runtime.Field(Self, FieldId::VictoryPanelScore)),
			ScaledValue,
			3);
		DrawingContextLogic::RestoreClip(Runtime, Context, CaptureClip);
		return;
	}
	else if (ResultType == 3)
	{
		DrawingContextLogic::SetColor(Runtime, Context, -1);

		if (Runtime.Length(Runtime.Field(Self, FieldId::VictoryPanelRewards)) == 1)
		{
			const GameValue RewardEntry = Runtime.At(Runtime.Field(Self, FieldId::VictoryPanelRewards), 0);
			Runtime.Check(RewardEntry, Kind::String);
			DrawingContextLogic::DrawString(Runtime, Context, RewardEntry, ScaledValue2, ScaledValue, 3);
			return;
		}

		if (Runtime.Length(Runtime.Field(Self, FieldId::VictoryPanelRewards)) != 2)
		{
			return;
		}

		const GameValue RewardEntry2 = Runtime.At(Runtime.Field(Self, FieldId::VictoryPanelRewards), 0);
		Runtime.Check(RewardEntry2, Kind::String);
		DrawingContextLogic::DrawString(
			Runtime, Context, RewardEntry2, ScaledValue2, IntMath::Subtract(ScaledValue, 1), 33);
		const GameValue RewardEntry3 = Runtime.At(Runtime.Field(Self, FieldId::VictoryPanelRewards), 1);
		Runtime.Check(RewardEntry3, Kind::String);
		DrawingContextLogic::DrawString(Runtime, Context, RewardEntry3, ScaledValue2, IntMath::Add(ScaledValue, 1), 17);
		return;
	}

	return;
}

void VictoryPanelLogic::InitializeVictoryPanel(Engine& Runtime, GameValue Self, GameValue Campaign)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScreenWidth = GameLoopLogic::ScreenWidth(Runtime);
	PanelLogic::InitializePanelAtPosition(Runtime, Self, 0, 0, ScreenWidth, GameLoopLogic::ScreenHeight(Runtime));
	const GameValue Collection = Runtime.New(Kind::Vector);
	Runtime.ClearCollection(Collection);
	Runtime.SetField(Self, FieldId::VictoryPanelRewards, Collection);
	Runtime.SetField(Self, FieldId::VictoryPanelCampaign, Campaign);

	try
	{
		Runtime.SetField(Self,
			FieldId::VictoryPanelVictoryImage,
			GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgUiChallengeWinPng)));
	}

	catch (const Fault& Error)
	{
		const GameValue CaughtException = Error.ExceptionHandle;

		if (!Runtime.Is(Error.ExceptionHandle, Kind::Exception))
		{
			throw;
		}

		Runtime.LogException(CaughtException);
	}

	Runtime.SetField(Self, FieldId::VictoryPanelScore, 128);
	Runtime.SetField(
		Self, FieldId::VictoryPanelRewardIndex, IntMath::ShiftLeft(GameLoopLogic::TicksPerSecond(Runtime), 1));
	const GameValue MarkerY = Runtime.Static(Kind::Campaign, Shared::CampaignMarkerY);
	const GameValue CampaignEntry = Runtime.At(
		MarkerY, MovementTargetLogic::GetStageIndex(Runtime, Runtime.Field(Self, FieldId::VictoryPanelCampaign)));
	const GameValue Matches = SaveGameLogic::HasFlag(
		Runtime, MovementTargetLogic::GetStageIndex(Runtime, Runtime.Field(Self, FieldId::VictoryPanelCampaign)));
	GameValue CreateSelection = 0;

	if (CampaignEntry >= 0)
	{
		const GameValue SkillLevel2 = SaveGameLogic::ItemCount(Runtime, CampaignEntry) <= 0;
		CreateSelection = SkillLevel2;
	}

	const GameValue MarkerX = Runtime.Static(Kind::Campaign, Shared::CampaignMarkerX);
	const GameValue CampaignEntry2 = Runtime.At(
		MarkerX, MovementTargetLogic::GetStageIndex(Runtime, Runtime.Field(Self, FieldId::VictoryPanelCampaign)));

	if (Matches == 0)
	{
		Runtime.SetField(Self, FieldId::VictoryPanelShowRewards, 1);
		SaveGameLogic::UnlockFlag(
			Runtime, MovementTargetLogic::GetStageIndex(Runtime, Runtime.Field(Self, FieldId::VictoryPanelCampaign)));
		SaveGameLogic::AddGold(Runtime, CampaignEntry2);
		const GameValue Rewards = Runtime.Field(Self, FieldId::VictoryPanelRewards);
		const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

		const GameValue TextBuilder =
			Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::VictoryPanelSetupLabel));
		Runtime.AppendElement(
			Rewards, Runtime.FinishText(Runtime.AppendText(TextBuilder, Runtime.NumberText(CampaignEntry2))));

		if (CreateSelection != 0)
		{
			SaveGameLogic::AddItemCount(Runtime, CampaignEntry, 1);
			HeroStatsLogic::RecalculateEquipmentStats(Runtime, SaveGameLogic::CurrentHero(Runtime));
			const GameValue Rewards2 = Runtime.Field(Self, FieldId::VictoryPanelRewards);
			const GameValue TextBuffer2 = Runtime.New(Kind::StringBuffer);

			const GameValue TextBuilder2 =
				Runtime.AppendText(TextBuffer2, Runtime.Intern(GameMessages::VictoryPanelSetupLabel2));
			Runtime.AppendElement(Rewards2,
				Runtime.FinishText(Runtime.AppendText(TextBuilder2,
					Runtime.At(Runtime.Static(Kind::Consumable, Shared::ConsumableChoices), CampaignEntry))));
		}
	}
}

void VictoryPanelLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(Runtime.Field(Self, FieldId::VictoryPanelResultType)))
	{
		case 0:
		{
			if (Runtime.Field(Self, FieldId::VictoryPanelScore) > 0)
			{
				Runtime.SetField(Self,
					FieldId::VictoryPanelScore,
					IntMath::Subtract(Runtime.Field(Self, FieldId::VictoryPanelScore), 32));
				return;
			}

			Runtime.SetField(Self, FieldId::VictoryPanelResultType, 1);
			return;
		}
		case 1:
		{
			if (Runtime.Field(Self, FieldId::VictoryPanelRewardIndex) > 0)
			{
				Runtime.SetField(Self,
					FieldId::VictoryPanelRewardIndex,
					IntMath::Subtract(Runtime.Field(Self, FieldId::VictoryPanelRewardIndex), 1));
				return;
			}

			Runtime.SetField(Self, FieldId::VictoryPanelResultType, 2);
			return;
		}
		case 2:
		{
			if (Runtime.Field(Self, FieldId::VictoryPanelScore) < 128)
			{
				Runtime.SetField(Self,
					FieldId::VictoryPanelScore,
					IntMath::Add(Runtime.Field(Self, FieldId::VictoryPanelScore), 32));
				return;
			}

			if (Runtime.Field(Self, FieldId::VictoryPanelShowRewards) != 0)
			{
				Runtime.SetField(Self,
					FieldId::VictoryPanelRewardIndex,
					IntMath::ShiftLeft(GameLoopLogic::TicksPerSecond(Runtime), 1));
				Runtime.SetField(Self, FieldId::VictoryPanelResultType, 3);
				return;
			}

			Behavior::PanelClose(Runtime, Self);
			return;
		}
		case 3:
		{
			if (Runtime.Field(Self, FieldId::VictoryPanelRewardIndex) > 0)
			{
				Runtime.SetField(Self,
					FieldId::VictoryPanelRewardIndex,
					IntMath::Subtract(Runtime.Field(Self, FieldId::VictoryPanelRewardIndex), 1));
				return;
			}

			Behavior::PanelClose(Runtime, Self);
			return;
		}
		default:
		{
			return;
		}
	}
}
