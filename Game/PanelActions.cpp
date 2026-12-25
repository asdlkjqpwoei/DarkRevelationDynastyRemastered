#include "Behavior.h"
#include "Symbols.h"
#include "IntegerMath.h"

void ChoiceActionLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Width = PanelLogic::GetWidth(Runtime, Self);
	const GameValue Height = PanelLogic::GetHeight(Runtime, Self);
	InterfaceSkinLogic::Draw7(Runtime, Context, 0, 0, Width, Height);
	InterfaceSkinLogic::Draw13(Runtime, Context, 0, 0, Width, Height);
	DrawingContextLogic::SetColor(Runtime, Context, RenderColors::White);
	RichTextLogic::Draw(Runtime,
		Runtime.Field(Self, FieldId::ChoiceActionRichText),
		Context,
		LayoutRules::ChoiceActionDrawX,
		LayoutRules::ChoiceActionDrawY);
	DrawingContextLogic::SetColor(Runtime, Context, RenderColors::RgbAA8D60);
	const GameValue AdjustedHeight = IntMath::Subtract(Height, LayoutRules::ChoiceActionDrawHeightOffset);
	const GameValue AdjustedWidth = IntMath::Subtract(Width, LayoutRules::ChoiceActionDrawWidthOffset);
	DrawingContextLogic::DrawLine(Runtime,
		Context,
		LayoutRules::ChoiceActionDrawLineStartX,
		AdjustedHeight,
		AdjustedWidth,
		IntMath::Subtract(Height, LayoutRules::ChoiceActionDrawHeightOffset));

	switch (int(Runtime.Field(Self, FieldId::ChoiceActionChoiceIndex)))
	{
		case 0:
		{
			Runtime.DrawKey(Context,
				Runtime.Hint(GameMessages::ChoiceConfirm),
				PanelLogic::GetWidth(Runtime, Self) / 2,
				PanelLogic::GetHeight(Runtime, Self) - 12);
			return;
		}
		case 1:
		{
			const GameValue ConfirmButton =
				Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinConfirmButton);
			DrawingContextLogic::DrawImage(
				Runtime, Context, ConfirmButton, 0, PanelLogic::GetHeight(Runtime, Self), 36);
			const GameValue BackButton =
				Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinBackButton);
			const GameValue Width2 = PanelLogic::GetWidth(Runtime, Self);
			DrawingContextLogic::DrawImage(
				Runtime, Context, BackButton, Width2, PanelLogic::GetHeight(Runtime, Self), 40);
			return;
		}
		default:
		{
			return;
		}
	}
}

void ChoiceActionLogic::InitializeChoiceAction(Engine& Runtime, GameValue Self, GameValue Text, GameValue Code)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ActionPanelLogic::InitializeActionPanel(Runtime, Self);
	Runtime.SetField(Self, FieldId::ChoiceActionChoiceIndex, Code);
	const GameValue Difference = IntMath::Subtract(GameLoopLogic::ScreenWidth(Runtime), 48);
	const GameValue RichText = Runtime.New(Kind::RichText);
	RichTextLogic::InitializeRichText(Runtime, RichText, Text, Difference, 1000);
	Runtime.SetField(Self, FieldId::ChoiceActionRichText, RichText);
	RichTextLogic::SetAnchor(Runtime, Runtime.Field(Self, FieldId::ChoiceActionRichText), 17);
	RichTextLogic::LayoutLines(Runtime, Runtime.Field(Self, FieldId::ChoiceActionRichText));
	const GameValue RichText2 =
		IntMath::Add(RichTextLogic::TextHeight(Runtime, Runtime.Field(Self, FieldId::ChoiceActionRichText)), 8);
	const GameValue ScaledSum =
		IntMath::ShiftRight(IntMath::Subtract(GameLoopLogic::ScreenHeight(Runtime), RichText2), 1);
	const GameValue Difference2 = IntMath::Subtract(GameLoopLogic::ScreenWidth(Runtime), 32);
	Behavior::PanelSetBounds(Runtime, Self, 16, ScaledSum, Difference2, IntMath::Add(RichText2, 20));
}

void ConfirmRewardActionLogic::Confirm(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Behavior::PanelClose(Runtime, Self);
	RewardDialogLogic::AcceptReward(Runtime, Runtime.Field(Self, FieldId::ConfirmRewardActionRewardDialog));
}

void ConfirmRewardActionLogic::InitializeConfirmRewardAction(
	Engine& Runtime, GameValue Self, GameValue RewardDialog, GameValue Text, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ChoiceActionLogic::InitializeChoiceAction(Runtime, Self, Text, 1);
	Runtime.SetField(Self, FieldId::ConfirmRewardActionRewardDialog, RewardDialog);
}

void OptionPanelLogic::ActivateChoice(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Behavior::OptionPanelHandleAction(Runtime, Self);
}

void OptionPanelLogic::Draw(Engine& Runtime, GameValue Self, GameValue DrawContext)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

GameValue OptionPanelLogic::GetOptionAt(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.At(Runtime.Field(Self, FieldId::OptionPanelOptions), Index);
}

GameValue OptionPanelLogic::GetSelection(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::OptionPanelSelection);
}

void OptionPanelLogic::HandleAction(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Behavior::PanelClose(Runtime, Self);
}

bool OptionPanelLogic::HandleKey(Engine& Runtime, GameValue Self, GameValue Button)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const int ButtonCode = int(Button);

	if (ButtonCode == 1 || ButtonCode == 1024)
	{
		if (Runtime.Field(Self, FieldId::OptionPanelSelection) > 0)
		{
			Runtime.SetField(Self,
				FieldId::OptionPanelSelection,
				IntMath::Subtract(Runtime.Field(Self, FieldId::OptionPanelSelection), 1));
		}

		return true;
	}
	else if (ButtonCode == 2 || ButtonCode == 65536)
	{
		const GameValue Selection = Runtime.Field(Self, FieldId::OptionPanelSelection);

		if (Selection < IntMath::Subtract(Runtime.Length(Runtime.Field(Self, FieldId::OptionPanelOptions)), 1))
		{
			Runtime.SetField(Self,
				FieldId::OptionPanelSelection,
				IntMath::Add(Runtime.Field(Self, FieldId::OptionPanelSelection), 1));
		}

		return true;
	}
	else if (ButtonCode == 16 || ButtonCode == 32 || ButtonCode == 8192)
	{
		Behavior::OptionPanelActivateChoice(Runtime, Self);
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

void OptionPanelLogic::InitializeOptionPanel(Engine& Runtime, GameValue Self, GameValue Data)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	PanelLogic::InitializePanel(Runtime, Self);
	Runtime.SetField(Self, FieldId::OptionPanelOptions, Data);
}

GameValue OptionPanelLogic::OptionCount(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Length(Runtime.Field(Self, FieldId::OptionPanelOptions));
}

GameValue OptionPanelLogic::SelectedText(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Options = Runtime.Field(Self, FieldId::OptionPanelOptions);
	return Runtime.At(Options, Runtime.Field(Self, FieldId::OptionPanelSelection));
}

void OptionPanelLogic::SetSelection(Engine& Runtime, GameValue Self, GameValue IntA)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::OptionPanelSelection, IntA);
}

void SaveActionLogic::Confirm(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	SaveGameLogic::SaveHeroSlots(Runtime);
	SaveGameLogic::SaveInventory(Runtime);
	const GameValue TitleScene = Runtime.New(Kind::TitleScene);
	TitleSceneLogic::InitializeTitleScene(Runtime, TitleScene);
	GameLoopLogic::RequestScene(Runtime, TitleScene);
}

void SaveActionLogic::InitializeSaveAction(
	Engine& Runtime, GameValue Self, GameValue IncomingGameMenu, GameValue Text, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ChoiceActionLogic::InitializeChoiceAction(Runtime, Self, Text, 1);
}

void SlotActionLogic::Confirm(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Behavior::PanelClose(Runtime, Self);
	CreateSlotPanelLogic::StartStory(Runtime, Runtime.Field(Self, FieldId::SlotActionCreateSlotPanel));
}

void SlotActionLogic::InitializeSlotAction(
	Engine& Runtime, GameValue Self, GameValue CreateSlotPanel, GameValue Text, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ChoiceActionLogic::InitializeChoiceAction(Runtime, Self, Text, 1);
	Runtime.SetField(Self, FieldId::SlotActionCreateSlotPanel, CreateSlotPanel);
}

void StoryActionLogic::Confirm(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Behavior::PanelClose(Runtime, Self);
}

void StoryActionLogic::InitializeStoryAction(
	Engine& Runtime, GameValue Self, GameValue IncomingCreateSlotPanel, GameValue Text, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ChoiceActionLogic::InitializeChoiceAction(Runtime, Self, Text, 0);
}

void StoryActionLogic::OnDetach(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	PanelLogic::OnDetach(Runtime, Self);
	const GameValue StorySlides = Runtime.New(Kind::StorySlides);
	StorySlidesLogic::InitializeStorySlides(Runtime, StorySlides, 0);
	GameLoopLogic::RequestScene(Runtime, StorySlides);
}

void TransitionActionLogic::Confirm(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Destinations = Runtime.Field(Self, FieldId::TransitionActionDestinations);
	GameLoopLogic::RequestScene(Runtime,
		MovementTargetLogic::CreateMovementTarget2(
			Runtime, Runtime.At(Destinations, QuantityPanelLogic::GetQuantity(Runtime, Self))));
}

void TransitionActionLogic::InitializeTransitionAction(Engine& Runtime,
	GameValue Self,
	GameValue IncomingGameMenu,
	GameValue Text,
	GameValue,
	GameValue,
	GameValue TransitionActionIndex,
	GameValue Data)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	QuantityPanelLogic::InitializeQuantityPanelFromText(Runtime, Self, Text, 0, 0, TransitionActionIndex);
	Runtime.SetField(Self, FieldId::TransitionActionDestinations, Data);
}

void TravelActionLogic::Confirm(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Behavior::PanelClose(Runtime, Self);
	const GameValue Rooms =
		MovementTargetLogic::GetRooms(Runtime, Runtime.Field(Self, FieldId::TravelActionMovementTarget));
	const GameValue Room = Runtime.At(Rooms, Runtime.Field(Self, FieldId::TravelActionDestinationX));
	const GameValue EntryIndex = Runtime.Field(Room, FieldId::RoomLayoutEntryIndex);
	Runtime.SetField(Room,
		FieldId::RoomLayoutEntryIndex,
		IntMath::Add(EntryIndex, Runtime.Field(Self, FieldId::TravelActionStageIndex)));
	MovementTargetLogic::InitializeRooms(Runtime, Runtime.Field(Self, FieldId::TravelActionMovementTarget));

	for (GameValue Index = 0; Index < Runtime.Field(Self, FieldId::TravelActionStageIndex);
		Index = IntMath::Add(Index, 1))
	{
		const GameValue ConfirmCells = Runtime.Array(Kind::ArrayOfInt, 3);
		Runtime.SetAt(ConfirmCells,
			0,
			Behavior::MovementTargetStageVariant(Runtime, Runtime.Field(Self, FieldId::TravelActionMovementTarget)));
		Runtime.SetAt(ConfirmCells,
			1,
			Behavior::MovementTargetStageMinimumLevel(
				Runtime, Runtime.Field(Self, FieldId::TravelActionMovementTarget)));
		Runtime.SetAt(ConfirmCells, 2, 1);

		const GameValue Rooms2 =
			MovementTargetLogic::GetRooms(Runtime, Runtime.Field(Self, FieldId::TravelActionMovementTarget));
		Runtime.AppendElement(Runtime.Field(Runtime.At(Rooms2, Runtime.Field(Self, FieldId::TravelActionDestinationX)),
								  FieldId::RoomLayoutExits),
			ConfirmCells);
	}

	const GameValue MovementTargetA = Runtime.Field(Self, FieldId::TravelActionMovementTarget);
	const GameValue RoomIndex = Runtime.Field(Self, FieldId::TravelActionRoomIndex);
	const GameValue DestinationY = Runtime.Field(Self, FieldId::TravelActionDestinationY);
	MovementTargetLogic::CopyLocation(
		Runtime, MovementTargetA, RoomIndex, DestinationY, Runtime.Field(Self, FieldId::TravelActionEntryMode));
}

void TravelActionLogic::InitializeTravelAction(Engine& Runtime,
	GameValue Self,
	GameValue MovementTarget,
	GameValue Text,
	GameValue,
	GameValue DestinationX,
	GameValue StageIndex,
	GameValue RoomIndex,
	GameValue DestinationY,
	GameValue EntryMode)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ChoiceActionLogic::InitializeChoiceAction(Runtime, Self, Text, 1);
	Runtime.SetField(Self, FieldId::TravelActionMovementTarget, MovementTarget);
	Runtime.SetField(Self, FieldId::TravelActionDestinationX, DestinationX);
	Runtime.SetField(Self, FieldId::TravelActionStageIndex, StageIndex);
	Runtime.SetField(Self, FieldId::TravelActionRoomIndex, RoomIndex);
	Runtime.SetField(Self, FieldId::TravelActionDestinationY, DestinationY);
	Runtime.SetField(Self, FieldId::TravelActionEntryMode, EntryMode);
}

void UpgradeActionLogic::Confirm(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Behavior::PanelClose(Runtime, Self);
	UpgradeRatesLogic::EnableService(Runtime);
	const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
	const GameValue PricePanel = Runtime.New(Kind::PricePanel);
	PricePanelLogic::InitializePricePanel(Runtime, PricePanel, Runtime.Field(Self, FieldId::UpgradeActionMessage), 3);
	SceneLogic::OpenPanel(Runtime, CurrentScene, PricePanel);
}

void UpgradeActionLogic::InitializeUpgradeAction(
	Engine& Runtime, GameValue Self, GameValue Text, GameValue, GameValue Text2)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ChoiceActionLogic::InitializeChoiceAction(Runtime, Self, Text, 0);
	Runtime.SetField(Self, FieldId::UpgradeActionMessage, Text2);
}
