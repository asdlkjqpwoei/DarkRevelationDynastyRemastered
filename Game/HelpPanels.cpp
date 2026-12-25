#include "Behavior.h"
#include "Symbols.h"
#include "IntegerMath.h"

void AboutPanelLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	InterfaceSkinLogic::Draw6(
		Runtime, Context, 0, 0, PanelLogic::GetWidth(Runtime, Self), LayoutRules::AboutPanelDraw6OriginY);
	const GameValue Text = Runtime.Intern(GameMessages::AboutPanelDrawLabel);
	DrawingContextLogic::DrawStyledText(Runtime,
		Context,
		Text,
		RenderColors::Rgb646464,
		RenderColors::RgbFAFAFA,
		IntMath::ShiftRight(PanelLogic::GetWidth(Runtime, Self), 1),
		LayoutRules::AboutPanelDrawStyledTextY,
		3);
	const GameValue Width = PanelLogic::GetWidth(Runtime, Self);
	InterfaceSkinLogic::Draw6(Runtime,
		Context,
		0,
		LayoutRules::AboutPanelDraw6Y,
		Width,
		IntMath::Subtract(PanelLogic::GetHeight(Runtime, Self), 24));
	DrawingContextLogic::SetColor(Runtime, Context, RenderColors::White);
	const GameValue Index = 32;
	const GameValue CaptureClip = DrawingContextLogic::CaptureClip(Runtime, Context);
	const GameValue Width2 = PanelLogic::GetWidth(Runtime, Self);
	DrawingContextLogic::SetClip(Runtime,
		Context,
		0,
		LayoutRules::AboutPanelDrawSetClipY,
		Width2,
		IntMath::Subtract(PanelLogic::GetHeight(Runtime, Self), 70));
	GameValue Index2 = IntMath::Add(Index, 4);
	DrawingContextLogic::SetColor(Runtime, Context, RenderColors::White);

	for (GameValue DrawPart = 0; DrawPart < Runtime.Length(Runtime.Field(Self, FieldId::AboutPanelCredits));
		DrawPart = IntMath::Add(DrawPart, 1))
	{
		const GameValue CreditEntry = Runtime.At(Runtime.Field(Self, FieldId::AboutPanelCredits), DrawPart);
		DrawingContextLogic::DrawString(Runtime,
			Context,
			CreditEntry,
			LayoutRules::AboutPanelDrawStringX,
			IntMath::Subtract(Index2, Runtime.Field(Self, FieldId::AboutPanelScrollOffset)),
			20);
		Index2 = IntMath::Add(Index2, Runtime.FontHeight(DrawingContextLogic::GetFont(Runtime)));
	}

	DrawingContextLogic::RestoreClip(Runtime, Context, CaptureClip);
	const GameValue Index3 = IntMath::Subtract(PanelLogic::GetHeight(Runtime, Self), 65);

	if (Runtime.Field(Self, FieldId::AboutPanelScrollOffset) > 0)
	{
		InterfaceSkinLogic::Draw3(Runtime,
			Context,
			IntMath::ShiftRight(PanelLogic::GetWidth(Runtime, Self), 1),
			LayoutRules::AboutPanelDraw3Y,
			LayoutRules::AboutPanelDraw3OriginX,
			LayoutRules::AboutPanelDraw3OriginY);
	}

	const GameValue ScrollOffset = Runtime.Field(Self, FieldId::AboutPanelScrollOffset);

	if (ScrollOffset < IntMath::Subtract(Runtime.Field(Self, FieldId::AboutPanelFirstLine), Index3))
	{
		const GameValue ScaledValue = IntMath::ShiftRight(PanelLogic::GetWidth(Runtime, Self), 1);
		InterfaceSkinLogic::Draw3(Runtime,
			Context,
			ScaledValue,
			IntMath::Subtract(PanelLogic::GetHeight(Runtime, Self), 24),
			LayoutRules::AboutPanelDraw3OriginXStep2,
			LayoutRules::AboutPanelDraw3OriginY);
	}

	const GameValue BackButton =
		Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinBackButton);
	const GameValue Width3 = PanelLogic::GetWidth(Runtime, Self);
	DrawingContextLogic::DrawImage(Runtime, Context, BackButton, Width3, PanelLogic::GetHeight(Runtime, Self), 40);
}

bool AboutPanelLogic::HandleHeldKey(Engine& Runtime, GameValue Self, GameValue Button)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const int ButtonCode = int(Button);

	if (ButtonCode == 1 || ButtonCode == 1024)
	{
		Runtime.SetField(Self,
			FieldId::AboutPanelScrollOffset,
			std::max<GameValue>(0, IntMath::Subtract(Runtime.Field(Self, FieldId::AboutPanelScrollOffset), 8)));
		return true;
	}
	else if (ButtonCode == 2 || ButtonCode == 65536)
	{
		const GameValue ScrollOffset = IntMath::Add(Runtime.Field(Self, FieldId::AboutPanelScrollOffset), 8);
		Runtime.SetField(Self,
			FieldId::AboutPanelScrollOffset,
			std::min<GameValue>(ScrollOffset, Runtime.Field(Self, FieldId::AboutPanelScrollStep)));
		return true;
	}
	else
	{
		return PanelLogic::HandleHeldKey(Runtime, Self, Button);
	}
}

bool AboutPanelLogic::HandleKey(Engine& Runtime, GameValue Self, GameValue Button)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(Button))
	{
		case 64:
		{
			Behavior::PanelClose(Runtime, Self);
			return true;
		}
		default:
		{
			return true;
		}
	}
}

void AboutPanelLogic::InitializeAboutPanel(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScreenWidth = GameLoopLogic::ScreenWidth(Runtime);
	PanelLogic::InitializePanelAtPosition(Runtime, Self, 0, 0, ScreenWidth, GameLoopLogic::ScreenHeight(Runtime));
	Runtime.SetField(Self, FieldId::AboutPanelFirstLine, 0);
	Runtime.SetField(Self, FieldId::AboutPanelScrollOffset, 0);
	const GameValue Text = Runtime.Intern(GameMessages::AboutPanelSetupLabel);
	Runtime.SetField(Self,
		FieldId::AboutPanelCredits,
		TextLayoutLogic::WrapText(Runtime, Text, IntMath::Subtract(GameLoopLogic::ScreenWidth(Runtime), 16)));
	const GameValue FirstLine = Runtime.Field(Self, FieldId::AboutPanelFirstLine);
	const GameValue Count = Runtime.Length(Runtime.Field(Self, FieldId::AboutPanelCredits));
	Runtime.SetField(Self,
		FieldId::AboutPanelFirstLine,
		IntMath::Add(FirstLine, IntMath::Multiply(Count, Runtime.FontHeight(DrawingContextLogic::GetFont(Runtime)))));
	Runtime.SetField(
		Self, FieldId::AboutPanelFirstLine, IntMath::Add(Runtime.Field(Self, FieldId::AboutPanelFirstLine), 5));
	const GameValue Difference = IntMath::Subtract(PanelLogic::GetHeight(Runtime, Self), 65);

	if (Runtime.Field(Self, FieldId::AboutPanelFirstLine) <= Difference)
	{
		return;
	}

	Runtime.SetField(Self,
		FieldId::AboutPanelScrollStep,
		IntMath::Subtract(Runtime.Field(Self, FieldId::AboutPanelFirstLine), Difference));
}

bool AboutPanelLogic::PointerDown(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (PointerY < IntMath::Subtract(GameLoopLogic::ScreenHeight(Runtime), 36))
	{
		return true;
	}

	if (PointerY > GameLoopLogic::ScreenHeight(Runtime))
	{
		return true;
	}

	if (PointerX < IntMath::Subtract(GameLoopLogic::ScreenWidth(Runtime), 36))
	{
		return true;
	}

	if (PointerX > GameLoopLogic::ScreenWidth(Runtime))
	{
		return true;
	}

	static_cast<void>(AboutPanelLogic::HandleKey(Runtime, Self, 64));
	return true;
}

void ClassHelpLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	InterfaceSkinLogic::Draw5(
		Runtime, Context, 0, 0, PanelLogic::GetWidth(Runtime, Self), LayoutRules::ClassHelpDraw5OriginY);
	InterfaceSkinLogic::Draw13(
		Runtime, Context, 0, 0, PanelLogic::GetWidth(Runtime, Self), LayoutRules::ClassHelpDraw13OriginY);
	const GameValue HeroPickerB = Runtime.Field(Self, FieldId::ClassHelpHeroPicker);
	DrawingContextLogic::DrawImage(Runtime,
		Context,
		SlotPanelLogic::GetImageAt(Runtime,
			HeroPickerB,
			SlotPanelLogic::GetSlotIndex(Runtime, Runtime.Field(Self, FieldId::ClassHelpHeroPicker))),
		LayoutRules::ClassHelpDrawImageX,
		LayoutRules::ClassHelpDrawImageY,
		36);
	const GameValue Instance =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextClassMessages);
	DrawingContextLogic::DrawStyledText(Runtime,
		Context,
		Runtime.At(Instance, SlotPanelLogic::GetSlotIndex(Runtime, Runtime.Field(Self, FieldId::ClassHelpHeroPicker))),
		0,
		RenderColors::White,
		LayoutRules::ClassHelpDrawStyledTextX,
		LayoutRules::ClassHelpDrawStyledTextY,
		20);
	const GameValue Hero = SlotPanelLogic::GetSlotIndex(Runtime, HeroPickerB);
	const GameValue Details = Runtime.At(Runtime.Static(Kind::ClassHelp, Shared::ClassHelpDescriptions), Hero);
	const GameValue LineHeight =
		Runtime.FontHeight(DrawingContextLogic::GetFont(Runtime)) + LayoutRules::ClassHelpLineGap;
	DrawingContextLogic::SetColor(Runtime, Context, RenderColors::RgbE8D2AF);

	for (GameValue Row = 0; Row < Runtime.Length(Details); ++Row)
	{
		DrawingContextLogic::DrawString(Runtime,
			Context,
			Runtime.At(Details, Row),
			LayoutRules::ClassHelpDrawStringX,
			LayoutRules::ClassHelpDraw5OriginY - 8 - Row * LineHeight,
			36);
	}

	const GameValue Index3 = 90;
	const GameValue Index4 = IntMath::Subtract(PanelLogic::GetHeight(Runtime, Self), 90);
	InterfaceSkinLogic::Draw5(
		Runtime, Context, 0, LayoutRules::ClassHelpDraw5Y, PanelLogic::GetWidth(Runtime, Self), Index4);
	InterfaceSkinLogic::Draw13(
		Runtime, Context, 0, LayoutRules::ClassHelpDraw13Y, PanelLogic::GetWidth(Runtime, Self), Index4);
	GameValue Index5 = IntMath::Add(Index3, 8);
	DrawingContextLogic::SetColor(Runtime, Context, RenderColors::White);

	for (GameValue DrawPart = 0; DrawPart < Runtime.Length(Runtime.Field(Self, FieldId::ClassHelpClassNames));
		DrawPart = IntMath::Add(DrawPart, 1))
	{
		DrawingContextLogic::DrawString(Runtime,
			Context,
			Runtime.At(Runtime.Field(Self, FieldId::ClassHelpClassNames), DrawPart),
			LayoutRules::ClassHelpDrawStringXStep2,
			Index5,
			20);
		Index5 = IntMath::Add(Index5, Runtime.FontHeight(DrawingContextLogic::GetFont(Runtime)));
	}
}

bool ClassHelpLogic::HandleKey(Engine& Runtime, GameValue Self, GameValue Button)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const int ButtonCode = int(Button);

	if (ButtonCode == 16 || ButtonCode == 32 || ButtonCode == 8192)
	{
		Behavior::PanelClose(Runtime, Self);
		Behavior::PanelClose(Runtime, Runtime.Field(Self, FieldId::ClassHelpHeroPicker));
		const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
		const GameValue CreateSlotPanel = Runtime.New(Kind::CreateSlotPanel);
		CreateSlotPanelLogic::InitializeCreateSlotPanel(Runtime,
			CreateSlotPanel,
			SlotPanelLogic::GetSlotIndex(Runtime, Runtime.Field(Self, FieldId::ClassHelpHeroPicker)));
		static_cast<void>(PanelStackLogic::AddPanel(Runtime, CurrentScene, CreateSlotPanel));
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

void ClassHelpLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::ClassHelp, __FUNCTION__);

	Runtime.SetStatic(
		Kind::ClassHelp, Shared::ClassHelpDescriptions, Runtime.LoadTable(GameTables::ClassHelpDescriptions));
	const GameValue InitializeRows = Runtime.Array(Kind::ArrayOfObject, 3);
	Runtime.Fill(InitializeRows,
		0,
		{Runtime.Intern(GameMessages::ClassHelpInitializeLabel),
			Runtime.Intern(GameMessages::ClassHelpInitializeLabel2),
			Runtime.Intern(GameMessages::ClassHelpInitializeLabel3)});
	const GameValue InitializeRows2 = Runtime.Array(Kind::ArrayOfObject, 4);
	Runtime.Fill(InitializeRows2,
		0,
		{Runtime.Intern(GameMessages::ClassHelpInitializeLabel4),
			Runtime.Intern(GameMessages::ClassHelpInitializeLabel5),
			Runtime.Intern(GameMessages::ClassHelpInitializeLabel6),
			Runtime.Intern(GameMessages::ClassHelpInitializeLabel7)});
	const GameValue InitializeRows3 = Runtime.Array(Kind::ArrayOfObject, 4);
	Runtime.Fill(InitializeRows3,
		0,
		{Runtime.Intern(GameMessages::ClassHelpInitializeLabel8),
			Runtime.Intern(GameMessages::ClassHelpInitializeLabel9),
			Runtime.Intern(GameMessages::ClassHelpInitializeLabel10),
			Runtime.Intern(GameMessages::ClassHelpInitializeLabel9)});
}

void ClassHelpLogic::InitializeClassHelp(Engine& Runtime, GameValue Self, GameValue HeroPicker)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScreenWidth = GameLoopLogic::ScreenWidth(Runtime);
	PanelLogic::InitializePanelAtPosition(Runtime,
		Self,
		0,
		28,
		ScreenWidth,
		IntMath::Subtract(IntMath::Subtract(GameLoopLogic::ScreenHeight(Runtime), 28), 20));
	Runtime.SetField(Self, FieldId::ClassHelpHeroPicker, HeroPicker);
	const GameValue Instance =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextClassLabels);
	const GameValue SlotIndex = Runtime.At(Instance, SlotPanelLogic::GetSlotIndex(Runtime, HeroPicker));
	Runtime.SetField(Self,
		FieldId::ClassHelpClassNames,
		TextLayoutLogic::WrapText(Runtime, SlotIndex, IntMath::Subtract(GameLoopLogic::ScreenWidth(Runtime), 16)));
}

void GameMenuLogic::HandleAction(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (SelectionPanelLogic::IsSingleSelection(Runtime, Self) == 0)
	{
		return;
	}

	const GameValue SelectedText = OptionPanelLogic::SelectedText(Runtime, Self);
	const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);

	if (SelectedText == Runtime.Intern(GameMessages::GameMenuHandleActionLabel))
	{
		const GameValue EquipmentPreview = Runtime.New(Kind::EquipmentPreview);
		EquipmentPreviewLogic::InitializeEquipmentPreview(Runtime, EquipmentPreview);
		SceneLogic::OpenPanel(Runtime, CurrentScene, EquipmentPreview);
	}
	else if (SelectedText == Runtime.Intern(GameMessages::GameMenuHandleActionLabel2))
	{
		const GameValue StatsPanel = Runtime.New(Kind::StatsPanel);
		StatsPanelLogic::InitializeStatsPanel(Runtime, StatsPanel);
		SceneLogic::OpenPanel(Runtime, CurrentScene, StatsPanel);
	}
	else if (SelectedText == Runtime.Intern(GameMessages::GameMenuHandleActionLabel3))
	{
		const GameValue SkillPanel = Runtime.New(Kind::SkillPanel);
		SkillPanelLogic::InitializeSkillPanel(Runtime, SkillPanel);
		SceneLogic::OpenPanel(Runtime, CurrentScene, SkillPanel);
	}
	else if (SelectedText == Runtime.Intern(GameMessages::GameMenuHandleActionLabel4))
	{
		const GameValue HelpPanel = Runtime.New(Kind::HelpPanel);
		HelpPanelLogic::InitializeHelpPanel(Runtime, HelpPanel);
		SceneLogic::OpenPanel(Runtime, CurrentScene, HelpPanel);
	}
	else if (SelectedText == Runtime.Intern(GameMessages::GameMenuHandleActionLabel5))
	{
		const GameValue WorldMapScene = Runtime.New(Kind::WorldMapScene);
		WorldMapSceneLogic::InitializeWorldMapScene(Runtime, WorldMapScene);
		GameLoopLogic::RequestScene(Runtime, WorldMapScene);
	}
	else if (SelectedText == Runtime.Intern(GameMessages::GameMenuHandleActionLabel6))
	{
		GameLoopLogic::RequestScene(Runtime, MovementLogic::CreateMovement(Runtime));
	}
	else if (SelectedText == Runtime.Intern(GameMessages::GameMenuHandleActionLabel7))
	{
		const GameValue VolumePanel = Runtime.New(Kind::VolumePanel);
		VolumePanelLogic::InitializeVolumePanel(Runtime, VolumePanel);
		SceneLogic::OpenPanel(Runtime, CurrentScene, VolumePanel);
	}
	else if (SelectedText == Runtime.Intern(GameMessages::GameMenuHandleActionLabel8))
	{
		const GameValue SaveAction = Runtime.New(Kind::SaveAction);
		SaveActionLogic::InitializeSaveAction(
			Runtime, SaveAction, Self, Runtime.Intern(GameMessages::GameMenuHandleActionLabel9), 1);
		SceneLogic::OpenPanel(Runtime, CurrentScene, SaveAction);
	}
	else if (SelectedText == Runtime.Intern(GameMessages::GameMenuHandleActionLabel10))
	{
		SaveGameLogic::SaveHeroSlots(Runtime);
		SaveGameLogic::SaveInventory(Runtime);
		const GameValue ChoiceAction = Runtime.New(Kind::ChoiceAction);
		ChoiceActionLogic::InitializeChoiceAction(
			Runtime, ChoiceAction, Runtime.Intern(GameMessages::GameMenuHandleActionLabel11), 0);
		SceneLogic::OpenPanel(Runtime, CurrentScene, ChoiceAction);
	}
	else if (SelectedText == Runtime.Intern(GameMessages::GameMenuHandleActionLabel12))
	{
		const GameValue HandleActionCells = Runtime.LoadTable(GameTables::GameMenuHandleActionCells);

		const GameValue TransitionAction = Runtime.New(Kind::TransitionAction);
		const GameValue Text = Runtime.Intern(GameMessages::GameMenuHandleActionLabel13);
		TransitionActionLogic::InitializeTransitionAction(Runtime,
			TransitionAction,
			Self,
			Text,
			0,
			0,
			IntMath::Subtract(Runtime.Length(HandleActionCells), 1),
			HandleActionCells);
		SceneLogic::OpenPanel(Runtime, CurrentScene, TransitionAction);
	}
	else if (SelectedText == Runtime.Intern(GameMessages::GameMenuHandleActionLabel14))
	{
		const GameValue GameMenu = Runtime.New(Kind::GameMenu);
		GameMenuLogic::InitializeGameMenu(Runtime, GameMenu, 1);
		SceneLogic::OpenPanel(Runtime, CurrentScene, GameMenu);
	}
}

void GameMenuLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::GameMenu, __FUNCTION__);

	Runtime.SetStatic(Kind::GameMenu, Shared::GameMenuMenuLabels, Runtime.LoadTable(GameTables::GameMenuMenuLabels));
	Runtime.SetStatic(Kind::GameMenu, Shared::GameMenuActionTable, Runtime.LoadTable(GameTables::GameMenuActionTable));
}

void GameMenuLogic::InitializeGameMenu(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	SelectionPanelLogic::InitializeSelectionPanel(
		Runtime, Self, Runtime.At(Runtime.Static(Kind::GameMenu, Shared::GameMenuMenuLabels), Index));
	Runtime.SetField(Self, FieldId::SelectionPanelSelectedRow, 30);
	Runtime.SetField(Self, FieldId::SelectionPanelSelectionMode, 1);
}

void HelpPanelLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::HelpPanelSelectedTopic) == 0)
	{
		const GameValue Page = Runtime.At(Runtime.Static(Kind::HelpPanel, Shared::HelpPanelTopics), 0);

		if (Runtime.At(Page, 0) != Runtime.Hint(GameMessages::HelpPanelInitializeLabel))
		{
			HelpPanelLogic::SelectTopic(Runtime, Self, 0);
		}
	}

	InterfaceSkinLogic::Draw9(
		Runtime, Context, 0, 0, PanelLogic::GetWidth(Runtime, Self), LayoutRules::HelpPanelDraw9OriginY);
	const GameValue TopicNames = Runtime.Static(Kind::HelpPanel, Shared::HelpPanelTopicNames);
	const GameValue SelectedTopicEntry = Runtime.At(TopicNames, Runtime.Field(Self, FieldId::HelpPanelSelectedTopic));
	DrawingContextLogic::DrawStyledText(Runtime,
		Context,
		SelectedTopicEntry,
		-16777216,
		-1,
		IntMath::ShiftRight(PanelLogic::GetWidth(Runtime, Self), 1),
		LayoutRules::HelpPanelDrawStyledTextY,
		3);
	const GameValue Width = PanelLogic::GetWidth(Runtime, Self);
	InterfaceSkinLogic::Draw9(Runtime,
		Context,
		0,
		LayoutRules::HelpPanelDraw9Y,
		Width,
		IntMath::Subtract(PanelLogic::GetHeight(Runtime, Self), 32));
	const GameValue Difference = IntMath::Subtract(IntMath::Subtract(PanelLogic::GetHeight(Runtime, Self), 32), 24);
	const GameValue CaptureClip = DrawingContextLogic::CaptureClip(Runtime, Context);
	DrawingContextLogic::SetClip(Runtime,
		Context,
		LayoutRules::HelpPanelDrawSetClipX,
		LayoutRules::HelpPanelDrawSetClipY,
		IntMath::Subtract(PanelLogic::GetWidth(Runtime, Self), 16),
		Difference);
	GameValue Index = IntMath::Subtract(40, Runtime.Field(Self, FieldId::HelpPanelFirstLine));

	for (GameValue DrawPart = 0; DrawPart < Runtime.Length(Runtime.Field(Self, FieldId::HelpPanelCurrentPages));
		DrawPart = IntMath::Add(DrawPart, 1))
	{
		DrawingContextLogic::SetColor(Runtime, Context, -1);

		for (GameValue DrawPart2 = 0;
			DrawPart2 < Runtime.Length(Runtime.At(Runtime.Field(Self, FieldId::HelpPanelCurrentPages), DrawPart));
			DrawPart2 = IntMath::Add(DrawPart2, 1))
		{
			DrawingContextLogic::DrawString(Runtime,
				Context,
				Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::HelpPanelCurrentPages), DrawPart), DrawPart2),
				LayoutRules::HelpPanelDrawStringX,
				Index,
				20);
			Index = IntMath::Add(Index, Runtime.FontHeight(DrawingContextLogic::GetFont(Runtime)));
		}

		if (DrawPart < IntMath::Subtract(Runtime.Length(Runtime.Field(Self, FieldId::HelpPanelCurrentPages)), 1))
		{
			const GameValue Index2 = IntMath::Add(Index, 3);
			DrawingContextLogic::SetColor(Runtime, Context, -5599904);
			DrawingContextLogic::DrawLine(Runtime,
				Context,
				LayoutRules::HelpPanelDrawLineStartX,
				Index2,
				IntMath::Subtract(PanelLogic::GetWidth(Runtime, Self), 6),
				Index2);
			Index = IntMath::Add(Index2, 2);
		}
	}

	DrawingContextLogic::RestoreClip(Runtime, Context, CaptureClip);

	if (Runtime.Field(Self, FieldId::HelpPanelFirstLine) > 0)
	{
		InterfaceSkinLogic::Draw3(Runtime,
			Context,
			IntMath::ShiftRight(PanelLogic::GetWidth(Runtime, Self), 1),
			LayoutRules::HelpPanelDraw3Y,
			LayoutRules::HelpPanelDraw3OriginX,
			LayoutRules::HelpPanelDraw3OriginY);
	}

	const GameValue FirstLine = Runtime.Field(Self, FieldId::HelpPanelFirstLine);

	if (FirstLine < IntMath::Subtract(Runtime.Field(Self, FieldId::HelpPanelScrollOffset), Difference))
	{
		const GameValue ScaledValue = IntMath::ShiftRight(PanelLogic::GetWidth(Runtime, Self), 1);
		InterfaceSkinLogic::Draw3(Runtime,
			Context,
			ScaledValue,
			IntMath::Subtract(PanelLogic::GetHeight(Runtime, Self), 8),
			LayoutRules::HelpPanelDraw3OriginXStep2,
			LayoutRules::HelpPanelDraw3OriginY);
	}

	if (Runtime.Field(Self, FieldId::HelpPanelSelectedTopic) > 0)
	{
		InterfaceSkinLogic::Draw3(Runtime,
			Context,
			LayoutRules::HelpPanelDraw3X,
			LayoutRules::HelpPanelDraw3YStep2,
			LayoutRules::HelpPanelDraw3OriginXStep3,
			LayoutRules::HelpPanelDraw3OriginY);
	}

	const GameValue SelectedTopic = Runtime.Field(Self, FieldId::HelpPanelSelectedTopic);

	if (SelectedTopic <
		IntMath::Subtract(Runtime.Length(Runtime.Static(Kind::HelpPanel, Shared::HelpPanelTopicNames)), 1))
	{
		InterfaceSkinLogic::Draw3(Runtime,
			Context,
			IntMath::Subtract(PanelLogic::GetWidth(Runtime, Self), 20),
			LayoutRules::HelpPanelDraw3YStep2,
			0,
			LayoutRules::HelpPanelDraw3OriginY);
	}

	const GameValue BackButton =
		Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinBackButton);
	const GameValue Width2 = PanelLogic::GetWidth(Runtime, Self);
	DrawingContextLogic::DrawImage(Runtime, Context, BackButton, Width2, PanelLogic::GetHeight(Runtime, Self), 40);
}

bool HelpPanelLogic::HandleHeldKey(Engine& Runtime, GameValue Self, GameValue Button)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Difference = IntMath::Subtract(IntMath::Subtract(PanelLogic::GetHeight(Runtime, Self), 32), 24);

	const int ButtonCode = int(Button);

	if (ButtonCode == 1 || ButtonCode == 1024)
	{
		if (Runtime.Field(Self, FieldId::HelpPanelScrollOffset) <= Difference)
		{
			return true;
		}

		Runtime.SetField(Self,
			FieldId::HelpPanelFirstLine,
			std::max<GameValue>(0, IntMath::Subtract(Runtime.Field(Self, FieldId::HelpPanelFirstLine), 8)));
		return true;
	}
	else if (ButtonCode == 2 || ButtonCode == 65536)
	{
		if (Runtime.Field(Self, FieldId::HelpPanelScrollOffset) <= Difference)
		{
			return true;
		}

		const GameValue AdjustedDifference =
			IntMath::Subtract(Runtime.Field(Self, FieldId::HelpPanelScrollOffset), Difference);
		Runtime.SetField(Self,
			FieldId::HelpPanelFirstLine,
			std::min<GameValue>(AdjustedDifference, IntMath::Add(Runtime.Field(Self, FieldId::HelpPanelFirstLine), 8)));
		return true;
	}
	else if (ButtonCode == 64)
	{
		Behavior::PanelClose(Runtime, Self);
		return true;
	}
	else
	{
		return PanelLogic::HandleHeldKey(Runtime, Self, Button);
	}
}

bool HelpPanelLogic::HandleKey(Engine& Runtime, GameValue Self, GameValue Button)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const int ButtonCode = int(Button);

	if (ButtonCode == 4 || ButtonCode == 4096)
	{
		if (Runtime.Field(Self, FieldId::HelpPanelSelectedTopic) <= 0)
		{
			return true;
		}

		HelpPanelLogic::SelectTopic(
			Runtime, Self, IntMath::Subtract(Runtime.Field(Self, FieldId::HelpPanelSelectedTopic), 1));
		return true;
	}
	else if (ButtonCode == 8 || ButtonCode == 16384)
	{
		const GameValue SelectedTopic = Runtime.Field(Self, FieldId::HelpPanelSelectedTopic);

		if (SelectedTopic >=
			IntMath::Subtract(Runtime.Length(Runtime.Static(Kind::HelpPanel, Shared::HelpPanelTopicNames)), 1))
		{
			return true;
		}

		HelpPanelLogic::SelectTopic(
			Runtime, Self, IntMath::Add(Runtime.Field(Self, FieldId::HelpPanelSelectedTopic), 1));
		return true;
	}
	else if (ButtonCode == 64)
	{
		Behavior::PanelClose(Runtime, Self);
		return true;
	}
	else
	{
		return PanelLogic::HandleKey(Runtime, Self, Button);
	}
}

void HelpPanelLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::HelpPanel, __FUNCTION__);

	Runtime.SetStatic(Kind::HelpPanel, Shared::HelpPanelTopicNames, Runtime.LoadTable(GameTables::HelpPanelTopicNames));
	const GameValue InitializeStep = Runtime.Array(Kind::ArrayOfObject, 4);
	const GameValue InitializeRows = Runtime.Array(Kind::ArrayOfObject, 1);
	Runtime.SetAt(InitializeRows, 0, Runtime.Intern(GameMessages::HelpPanelInitializeLabel));
	Runtime.SetAt(InitializeStep, 0, InitializeRows);
	const GameValue InitializeRows2 = Runtime.Array(Kind::ArrayOfObject, 1);
	Runtime.SetAt(InitializeRows2, 0, Runtime.Intern(GameMessages::HelpPanelInitializeLabel2));
	Runtime.SetAt(InitializeStep, 1, InitializeRows2);
	const GameValue InitializeRows3 = Runtime.Array(Kind::ArrayOfObject, 3);
	Runtime.Fill(InitializeRows3,
		0,
		{Runtime.Intern(GameMessages::HelpPanelInitializeLabel3),
			Runtime.Intern(GameMessages::HelpPanelInitializeLabel4),
			Runtime.Intern(GameMessages::HelpPanelInitializeLabel5)});
	Runtime.SetAt(InitializeStep, 2, InitializeRows3);
	const GameValue InitializeRows4 = Runtime.Array(Kind::ArrayOfObject, 4);
	Runtime.SetAt(InitializeRows4, 0, Runtime.Intern(GameMessages::HelpPanelInitializeLabel6));
	Runtime.SetAt(InitializeRows4, 1, Runtime.Intern(GameMessages::HelpPanelInitializeLabel7));
	Runtime.SetAt(InitializeRows4, 2, Runtime.Intern(GameMessages::HelpPanelInitializeLabel8));
	Runtime.SetAt(InitializeRows4, 3, Runtime.Intern(GameMessages::HelpPanelInitializeLabel9));
	Runtime.SetAt(InitializeStep, 3, InitializeRows4);
	Runtime.SetStatic(Kind::HelpPanel, Shared::HelpPanelTopics, InitializeStep);
}

void HelpPanelLogic::InitializeHelpPanel(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScreenWidth = GameLoopLogic::ScreenWidth(Runtime);
	PanelLogic::InitializePanelAtPosition(Runtime, Self, 0, 0, ScreenWidth, GameLoopLogic::ScreenHeight(Runtime));
	HelpPanelLogic::SelectTopic(Runtime, Self, 0);
}

void HelpPanelLogic::SelectTopic(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Index == 0)
	{
		const GameValue Page = Runtime.At(Runtime.Static(Kind::HelpPanel, Shared::HelpPanelTopics), 0);
		Runtime.SetAt(Page, 0, Runtime.Hint(GameMessages::HelpPanelInitializeLabel));
	}

	Runtime.SetField(Self, FieldId::HelpPanelSelectedTopic, Index);
	Runtime.SetField(Self, FieldId::HelpPanelFirstLine, 0);
	Runtime.SetField(Self, FieldId::HelpPanelScrollOffset, 0);
	Runtime.SetField(Self,
		FieldId::HelpPanelCurrentPages,
		Runtime.Array(Kind::ArrayOfObject,
			Runtime.Length(Runtime.At(Runtime.Static(Kind::HelpPanel, Shared::HelpPanelTopics), Index))));

	for (GameValue RowIndex = 0; RowIndex < Runtime.Length(Runtime.Field(Self, FieldId::HelpPanelCurrentPages));
		RowIndex = IntMath::Add(RowIndex, 1))
	{
		const GameValue CurrentPages = Runtime.Field(Self, FieldId::HelpPanelCurrentPages);
		const GameValue TopicEntry =
			Runtime.At(Runtime.At(Runtime.Static(Kind::HelpPanel, Shared::HelpPanelTopics), Index), RowIndex);
		Runtime.SetAt(CurrentPages,
			RowIndex,
			TextLayoutLogic::WrapText(Runtime, TopicEntry, IntMath::Subtract(PanelLogic::GetWidth(Runtime, Self), 16)));
		const GameValue ScrollOffset = Runtime.Field(Self, FieldId::HelpPanelScrollOffset);
		const GameValue Count =
			Runtime.Length(Runtime.At(Runtime.Field(Self, FieldId::HelpPanelCurrentPages), RowIndex));
		Runtime.SetField(Self,
			FieldId::HelpPanelScrollOffset,
			IntMath::Add(
				ScrollOffset, IntMath::Multiply(Count, Runtime.FontHeight(DrawingContextLogic::GetFont(Runtime)))));
		Runtime.SetField(
			Self, FieldId::HelpPanelScrollOffset, IntMath::Add(Runtime.Field(Self, FieldId::HelpPanelScrollOffset), 5));
	}
}

void LevelWarningLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Width = PanelLogic::GetWidth(Runtime, Self);
	InterfaceSkinLogic::Draw9(Runtime, Context, 0, 0, Width, PanelLogic::GetHeight(Runtime, Self));
	const GameValue ScaledValue = IntMath::ShiftRight(PanelLogic::GetWidth(Runtime, Self), 1);
	const GameValue Index = IntMath::Subtract(PanelLogic::GetHeight(Runtime, Self), 156);
	DrawingContextLogic::SetColor(Runtime, Context, 218038272);
	const GameValue Text = Runtime.Intern(GameMessages::LevelWarningDrawLabel);
	DrawingContextLogic::DrawString(
		Runtime, Context, Text, IntMath::ShiftRight(PanelLogic::GetWidth(Runtime, Self), 1), Index, 17);
	DrawingContextLogic::SetColor(Runtime, Context, RenderColors::White);
	const GameValue Index2 = IntMath::Add(Index, 24);
	DrawingContextLogic::DrawString(
		Runtime, Context, Runtime.Intern(GameMessages::LevelWarningDrawLabel2), ScaledValue, Index2, 17);
	const GameValue Index3 = IntMath::Add(Index2, 24);
	DrawingContextLogic::DrawString(
		Runtime, Context, Runtime.Intern(GameMessages::LevelWarningDrawLabel3), ScaledValue, Index3, 17);
	const GameValue Index4 = IntMath::Add(Index3, 24);
	DrawingContextLogic::DrawString(
		Runtime, Context, Runtime.Intern(GameMessages::LevelWarningDrawLabel4), ScaledValue, Index4, 17);
	const GameValue Index5 = IntMath::Add(Index4, 24);
	DrawingContextLogic::DrawString(
		Runtime, Context, Runtime.Intern(GameMessages::LevelWarningDrawLabel5), ScaledValue, Index5, 17);
	const GameValue Index6 = IntMath::Add(Index5, 24);
	DrawingContextLogic::DrawString(
		Runtime, Context, Runtime.Intern(GameMessages::LevelWarningDrawLabel6), ScaledValue, Index6, 17);
	const GameValue ConfirmButton =
		Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinConfirmButton);
	DrawingContextLogic::DrawImage(Runtime, Context, ConfirmButton, 0, PanelLogic::GetHeight(Runtime, Self), 36);
	const GameValue BackButton =
		Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinBackButton);
	const GameValue Width2 = PanelLogic::GetWidth(Runtime, Self);
	DrawingContextLogic::DrawImage(Runtime, Context, BackButton, Width2, PanelLogic::GetHeight(Runtime, Self), 40);
}

bool LevelWarningLogic::HandleKey(Engine& Runtime, GameValue Self, GameValue Button)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(Button))
	{
		case 32:
		{
			const GameValue Options = Runtime.Field(Self, FieldId::LevelWarningOptions);
			GameLoopLogic::RequestScene(Runtime,
				MovementTargetLogic::CreateMovementTarget(
					Runtime, Runtime.At(Options, Runtime.Field(Self, FieldId::LevelWarningSelection))));
			return true;
		}
		case 64:
		{
			Behavior::PanelClose(Runtime, Self);
			return true;
		}
		default:
		{
			return true;
		}
	}
}

void LevelWarningLogic::InitializeLevelWarning(Engine& Runtime, GameValue Self, GameValue Data, GameValue Selection)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScreenWidth = GameLoopLogic::ScreenWidth(Runtime);
	PanelLogic::InitializePanelAtPosition(
		Runtime, Self, 0, 96, ScreenWidth, IntMath::ShiftRight(GameLoopLogic::ScreenHeight(Runtime), 1));
	Runtime.SetField(Self, FieldId::LevelWarningOptions, Data);
	Runtime.SetField(Self, FieldId::LevelWarningSelection, Selection);
}

void MessagePanelLogic::AddRow(Engine& Runtime, GameValue Self, GameValue LabelRow)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.AppendElement(Runtime.Field(Self, FieldId::MessagePanelRows), LabelRow);
	const GameValue InsetX = PanelLogic::GetInsetX(Runtime, Self);
	const GameValue Maximum = TextLayoutLogic::Maximum(
		Runtime, TextLayoutLogic::Maximum(Runtime, Behavior::LabelRowMeasureWidth(Runtime, LabelRow), InsetX), 200);
	const GameValue InsetY = PanelLogic::GetInsetY(Runtime, Self);
	const GameValue AdjustedInsetY = IntMath::Add(InsetY, Behavior::LabelRowMeasureHeight(Runtime, LabelRow));
	PanelLogic::SetOffset(Runtime, Self, Maximum, AdjustedInsetY);
	const GameValue Minimum = TextLayoutLogic::Minimum(Runtime, 240, IntMath::Add(AdjustedInsetY, 8));
	const GameValue AdjustedTextLayoutValue = IntMath::Add(Maximum, 8);
	const GameValue ScaledAdjustedTextLayoutValue =
		IntMath::ShiftRight(IntMath::Subtract(GameLoopLogic::ScreenWidth(Runtime), AdjustedTextLayoutValue), 1);
	const GameValue ScaledTextLayoutValue =
		IntMath::ShiftRight(IntMath::Subtract(GameLoopLogic::ScreenHeight(Runtime), Minimum), 1);
	Behavior::PanelSetBounds(
		Runtime, Self, ScaledAdjustedTextLayoutValue, ScaledTextLayoutValue, AdjustedTextLayoutValue, Minimum);
	Runtime.SetField(Self,
		FieldId::MessagePanelContentHeight,
		TextLayoutLogic::Maximum(
			Runtime, 0, IntMath::Add(IntMath::Subtract(AdjustedInsetY, PanelLogic::GetHeight(Runtime, Self)), 8)));
}

void MessagePanelLogic::BuildRows(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	MessagePanelLogic::AddRow(Runtime, Self, Runtime.Static(Kind::MessagePanel, Shared::MessagePanelHighlightRow));
}

void MessagePanelLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Width = PanelLogic::GetWidth(Runtime, Self);
	const GameValue Height = PanelLogic::GetHeight(Runtime, Self);
	const GameValue AdjustedWidth = IntMath::Subtract(Width, LayoutRules::MessagePanelDrawWidthOffset);
	const GameValue Index = IntMath::Subtract(Height, LayoutRules::MessagePanelDrawHeightOffset);
	const GameValue CaptureClip = DrawingContextLogic::CaptureClip(Runtime, Context);
	DrawingContextLogic::SetClip(Runtime, Context, 0, 0, Width, Height);
	InterfaceSkinLogic::Draw9(Runtime, Context, 0, 0, Width, Height);
	GameValue Amount = IntMath::Subtract(0, Runtime.Field(Self, FieldId::MessagePanelScrollOffset));
	DrawingContextLogic::SetClip(Runtime,
		Context,
		LayoutRules::MessagePanelDrawSetClipX,
		LayoutRules::MessagePanelDrawSetClipY,
		AdjustedWidth,
		Index);
	DrawingContextLogic::Translate(Runtime, Context, 4, 4);

	for (GameValue VectorBIndex = 0; VectorBIndex < Runtime.Length(Runtime.Field(Self, FieldId::MessagePanelRows));
		VectorBIndex = IntMath::Add(VectorBIndex, 1))
	{
		const GameValue RowEntry = Runtime.At(Runtime.Field(Self, FieldId::MessagePanelRows), VectorBIndex);
		Runtime.Check(RowEntry, Kind::LabelRow);
		Behavior::LabelRowDraw(Runtime, RowEntry, Context, 0, Amount, AdjustedWidth);
		Amount = IntMath::Add(Amount, Behavior::LabelRowMeasureHeight(Runtime, RowEntry));
	}

	DrawingContextLogic::Translate(Runtime, Context, -4, -4);
	DrawingContextLogic::RestoreClip(Runtime, Context, CaptureClip);
	const GameValue Index2 = Runtime.Remainder(Runtime.Static(Kind::GameLoop, Shared::GameLoopFrameNumber), 8);
	const GameValue InsetY = PanelLogic::GetInsetY(Runtime, Self);
	const GameValue DrawPart = InsetY > IntMath::Subtract(PanelLogic::GetHeight(Runtime, Self), 8);

	if (DrawPart == 0)
	{
		return;
	}

	if (Runtime.Field(Self, FieldId::MessagePanelScrollOffset) > 0)
	{
		const GameValue MenuFive =
			Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinMenuFive);
		const GameValue ScaledWidth = IntMath::ShiftRight(Width, 1);
		const GameValue DrawPart2 = Index2 < 4 ? 4 : 0;
		DrawingContextLogic::DrawImage(Runtime, Context, MenuFive, ScaledWidth, DrawPart2, 33);
	}

	const GameValue ScrollOffset = Runtime.Field(Self, FieldId::MessagePanelScrollOffset);

	if (ScrollOffset >= Runtime.Field(Self, FieldId::MessagePanelContentHeight))
	{
		return;
	}

	const GameValue MenuFive2 = Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinMenuFive);
	const GameValue ScaledWidth2 = IntMath::ShiftRight(Width, 1);
	const GameValue Matches = Index2 >= 4;
	const GameValue DrawPart3 = 1;
	const GameValue DrawPart4 = Matches == 0 ? 4 : 0;
	DrawingContextLogic::DrawTransformedImage(
		Runtime, Context, MenuFive2, DrawPart3, ScaledWidth2, IntMath::Subtract(Height, DrawPart4), 17);
}

bool MessagePanelLogic::HandleHeldKey(Engine& Runtime, GameValue Self, GameValue Button)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const int ButtonCode = int(Button);

	if (ButtonCode == 1 || ButtonCode == 1024)
	{
		Runtime.SetField(Self,
			FieldId::MessagePanelScrollOffset,
			TextLayoutLogic::Maximum(
				Runtime, 0, IntMath::Subtract(Runtime.Field(Self, FieldId::MessagePanelScrollOffset), 8)));
		return true;
	}
	else if (ButtonCode == 2 || ButtonCode == 65536)
	{
		const GameValue ContentHeight = Runtime.Field(Self, FieldId::MessagePanelContentHeight);
		Runtime.SetField(Self,
			FieldId::MessagePanelScrollOffset,
			TextLayoutLogic::Minimum(
				Runtime, ContentHeight, IntMath::Add(Runtime.Field(Self, FieldId::MessagePanelScrollOffset), 8)));
		return true;
	}
	else
	{
		return true;
	}
}

void MessagePanelLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::MessagePanel, __FUNCTION__);

	const GameValue HighlightRow = Runtime.New(Kind::HighlightRow);
	HighlightRowLogic::InitializeHighlightRow(Runtime, HighlightRow);
	Runtime.SetStatic(Kind::MessagePanel, Shared::MessagePanelHighlightRow, HighlightRow);
}

void MessagePanelLogic::InitializeMessagePanel(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ActionPanelLogic::InitializeActionPanel(Runtime, Self);
	const GameValue Collection = Runtime.New(Kind::Vector);
	Runtime.InitializeList(Collection, 4);
	Runtime.SetField(Self, FieldId::MessagePanelRows, Collection);
}

bool MessagePanelLogic::PointerDown(Engine& Runtime, GameValue Self, GameValue, GameValue PointerX)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (PointerX >= PanelLogic::GetTop(Runtime, Self))
	{
		const GameValue Top = PanelLogic::GetTop(Runtime, Self);

		if (PointerX <= IntMath::Add(Top, PanelLogic::GetHeight(Runtime, Self)))
		{
			Behavior::PanelClose(Runtime, Self);
			return true;
		}
	}

	if (PointerX < PanelLogic::GetTop(Runtime, Self))
	{
		Runtime.SetField(Self,
			FieldId::MessagePanelScrollOffset,
			TextLayoutLogic::Maximum(
				Runtime, 0, IntMath::Subtract(Runtime.Field(Self, FieldId::MessagePanelScrollOffset), 8)));
	}
	else
	{
		const GameValue Top = PanelLogic::GetTop(Runtime, Self);

		if (PointerX <= IntMath::Add(Top, PanelLogic::GetHeight(Runtime, Self)))
		{
			return true;
		}

		const GameValue ContentHeight = Runtime.Field(Self, FieldId::MessagePanelContentHeight);
		Runtime.SetField(Self,
			FieldId::MessagePanelScrollOffset,
			TextLayoutLogic::Minimum(
				Runtime, ContentHeight, IntMath::Add(Runtime.Field(Self, FieldId::MessagePanelScrollOffset), 8)));
	}

	return true;
}

void VolumePanelLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Width = PanelLogic::GetWidth(Runtime, Self);
	InterfaceSkinLogic::Draw9(Runtime, Context, 0, 0, Width, PanelLogic::GetHeight(Runtime, Self));
	const GameValue Index = IntMath::ShiftLeft(
		IntMath::Subtract(Runtime.Length(Runtime.Static(Kind::VolumePanel, Shared::VolumePanelLabels)), 1), 5);
	GameValue Index2 = IntMath::ShiftRight(IntMath::Subtract(PanelLogic::GetWidth(Runtime, Self), Index), 1);
	const GameValue ScaledValue = IntMath::ShiftRight(PanelLogic::GetHeight(Runtime, Self), 1);

	for (GameValue DrawPart = 0;
		DrawPart < Runtime.Length(Runtime.Static(Kind::VolumePanel, Shared::VolumePanelLabels));
		DrawPart = IntMath::Add(DrawPart, 1))
	{
		if (DrawPart == Runtime.Field(Self, FieldId::VolumePanelSelectedVolume))
		{
			DrawingContextLogic::DrawStyledText(Runtime,
				Context,
				Runtime.At(Runtime.Static(Kind::VolumePanel, Shared::VolumePanelLabels), DrawPart),
				-16777216,
				-1,
				Index2,
				ScaledValue,
				3);
		}
		else
		{
			DrawingContextLogic::SetColor(Runtime, Context, -10197916);
			DrawingContextLogic::DrawString(Runtime,
				Context,
				Runtime.At(Runtime.Static(Kind::VolumePanel, Shared::VolumePanelLabels), DrawPart),
				Index2,
				ScaledValue,
				3);
		}

		Index2 = IntMath::Add(Index2, 32);
	}

	const GameValue BackButton =
		Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinBackButton);
	const GameValue Width2 = PanelLogic::GetWidth(Runtime, Self);
	DrawingContextLogic::DrawImage(Runtime, Context, BackButton, Width2, PanelLogic::GetHeight(Runtime, Self), 40);
}

bool VolumePanelLogic::HandleKey(Engine& Runtime, GameValue Self, GameValue Button)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const int ButtonCode = int(Button);

	if (ButtonCode == 4 || ButtonCode == 4096)
	{
		if (Runtime.Field(Self, FieldId::VolumePanelSelectedVolume) <= 0)
		{
			return true;
		}

		VolumePanelLogic::SetVolume(
			Runtime, Self, IntMath::Subtract(Runtime.Field(Self, FieldId::VolumePanelSelectedVolume), 1));
		return true;
	}
	else if (ButtonCode == 8 || ButtonCode == 16384)
	{
		const GameValue SelectedVolume = Runtime.Field(Self, FieldId::VolumePanelSelectedVolume);

		if (SelectedVolume >=
			IntMath::Subtract(Runtime.Length(Runtime.Static(Kind::VolumePanel, Shared::VolumePanelLabels)), 1))
		{
			return true;
		}

		VolumePanelLogic::SetVolume(
			Runtime, Self, IntMath::Add(Runtime.Field(Self, FieldId::VolumePanelSelectedVolume), 1));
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

void VolumePanelLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::VolumePanel, __FUNCTION__);

	Runtime.SetStatic(Kind::VolumePanel, Shared::VolumePanelLabels, Runtime.LoadTable(GameTables::VolumePanelLabels));
}

void VolumePanelLogic::InitializeVolumePanel(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScaledValue = IntMath::ShiftRight(IntMath::Subtract(GameLoopLogic::ScreenHeight(Runtime), 64), 1);
	PanelLogic::InitializePanelAtPosition(Runtime, Self, 0, ScaledValue, GameLoopLogic::ScreenWidth(Runtime), 64);
	Runtime.SetField(Self, FieldId::VolumePanelPreviousVolume, MusicPlayerLogic::GetVolume(Runtime));
	Runtime.SetField(Self,
		FieldId::VolumePanelSelectedVolume,
		Runtime.Divide(Runtime.Field(Self, FieldId::VolumePanelPreviousVolume), 25));

	if (MusicPlayerLogic::IsEnabled(Runtime) != 0)
	{
		return;
	}

	Runtime.SetField(Self, FieldId::VolumePanelSelectedVolume, 0);
}

void VolumePanelLogic::SetVolume(Engine& Runtime, GameValue Self, GameValue Volume)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::VolumePanelSelectedVolume, Volume);

	if (Runtime.Field(Self, FieldId::VolumePanelSelectedVolume) <= 0)
	{
		MusicPlayerLogic::Disable(Runtime);
		static_cast<void>(MusicPlayerLogic::Stop(Runtime));
		return;
	}

	MusicPlayerLogic::Enable(Runtime);
	static_cast<void>(MusicPlayerLogic::SetVolume(Runtime, IntMath::Multiply(Volume, 25)));
}
