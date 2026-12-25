#include "Behavior.h"
#include "Symbols.h"
#include "IntegerMath.h"

void ActionPanelLogic::Cancel(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Behavior::PanelClose(Runtime, Self);
}

void ActionPanelLogic::Confirm(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Behavior::PanelClose(Runtime, Self);
}

bool ActionPanelLogic::HandleKey(Engine& Runtime, GameValue Self, GameValue Button)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const int ButtonCode = int(Button);

	if (ButtonCode == 16 || ButtonCode == 32 || ButtonCode == 8192)
	{
		Behavior::ActionPanelConfirm(Runtime, Self);
		return true;
	}
	else if (ButtonCode == 64)
	{
		Behavior::ActionPanelCancel(Runtime, Self);
		return true;
	}
	else
	{
		return true;
	}
}

void ActionPanelLogic::InitializeActionPanel(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	PanelLogic::InitializePanel(Runtime, Self);
}

void ImagePanelLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Width = PanelLogic::GetWidth(Runtime, Self);
	InterfaceSkinLogic::Draw9(Runtime, Context, 0, 0, Width, PanelLogic::GetHeight(Runtime, Self));
	const GameValue Index = 6;
	const GameValue Background = Runtime.Field(Self, FieldId::ImagePanelBackground);
	DrawingContextLogic::DrawImage(Runtime,
		Context,
		Background,
		IntMath::ShiftRight(PanelLogic::GetWidth(Runtime, Self), 1),
		LayoutRules::ImagePanelDrawImageY,
		17);
	const GameValue Index2 = IntMath::Add(Index, 48);
	DrawingContextLogic::SetColor(Runtime, Context, RenderColors::RgbAA8D60);
	const GameValue Index3 = IntMath::Add(Index2, 2);
	DrawingContextLogic::DrawLine(Runtime,
		Context,
		LayoutRules::ImagePanelDrawLineStartX,
		LayoutRules::ImagePanelDrawLineStartY,
		IntMath::Subtract(PanelLogic::GetWidth(Runtime, Self), 8),
		LayoutRules::ImagePanelDrawLineEndY);
	GameValue Index4 = IntMath::Add(IntMath::Add(Index3, 2), 6);
	const GameValue ScaledValue = IntMath::ShiftRight(PanelLogic::GetWidth(Runtime, Self), 1);
	DrawingContextLogic::SetColor(Runtime, Context, RenderColors::White);

	for (GameValue DrawPart = 0; DrawPart < Runtime.Length(Runtime.Field(Self, FieldId::ImagePanelLabels));
		DrawPart = IntMath::Add(DrawPart, 1))
	{
		DrawingContextLogic::DrawString(Runtime,
			Context,
			Runtime.At(Runtime.Field(Self, FieldId::ImagePanelLabels), DrawPart),
			ScaledValue,
			Index4,
			17);
		Index4 = IntMath::Add(Index4, Runtime.FontHeight(DrawingContextLogic::GetFont(Runtime)));
	}

	const GameValue ConfirmButton =
		Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinConfirmButton);
	DrawingContextLogic::DrawImage(Runtime, Context, ConfirmButton, 0, PanelLogic::GetHeight(Runtime, Self), 36);
	const GameValue BackButton =
		Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinBackButton);
	const GameValue Width2 = PanelLogic::GetWidth(Runtime, Self);
	DrawingContextLogic::DrawImage(Runtime, Context, BackButton, Width2, PanelLogic::GetHeight(Runtime, Self), 40);
}

bool ImagePanelLogic::HandleKey(Engine& Runtime, GameValue Self, GameValue Button)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const int ButtonCode = int(Button);

	if (ButtonCode == 16 || ButtonCode == 32 || ButtonCode == 8192)
	{
		if (Runtime.Field(Self, FieldId::ImagePanelSelection) == 0)
		{
			GameLoopLogic::RequestScene(Runtime, MovementLogic::CreateMovement(Runtime));
		}
		else
		{
			const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
			const GameValue StagePicker = Runtime.New(Kind::StagePicker);
			StagePickerLogic::InitializeStagePicker(
				Runtime, StagePicker, Runtime.Field(Self, FieldId::ImagePanelImageOrder));
			static_cast<void>(PanelStackLogic::AddPanel(Runtime, CurrentScene, StagePicker));
		}

		Behavior::PanelClose(Runtime, Self);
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

void ImagePanelLogic::InitializeImagePanel(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Difference = IntMath::Subtract(GameLoopLogic::ScreenWidth(Runtime), 32);
	PanelLogic::InitializePanelAtPosition(
		Runtime, Self, 16, 48, Difference, IntMath::Subtract(GameLoopLogic::ScreenHeight(Runtime), 96));
	Runtime.SetField(Self, FieldId::ImagePanelSelection, Index);
	const GameValue Collection = Runtime.New(Kind::Vector);
	Runtime.InitializeList(Collection, 3);

	for (GameValue Index2 = 0;
		Index2 < Runtime.Length(Runtime.Field(
					 Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextStageProgress));
		Index2 = IntMath::Add(Index2, 1))
	{
		if (Runtime.At(
				Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextStageProgress),
				Index2) == Index)
		{
			const GameValue Integer = Runtime.New(Kind::Integer);
			Runtime.BoxInteger(Integer, Index2);
			Runtime.AppendElement(Collection, Integer);
		}
	}

	Runtime.SetField(Self, FieldId::ImagePanelImageOrder, Runtime.Array(Kind::ArrayOfInt, Runtime.Length(Collection)));

	for (GameValue Index3 = 0; Index3 < Runtime.Length(Runtime.Field(Self, FieldId::ImagePanelImageOrder));
		Index3 = IntMath::Add(Index3, 1))
	{
		const GameValue ImageOrder = Runtime.Field(Self, FieldId::ImagePanelImageOrder);
		const GameValue CollectionEntry = Runtime.At(Collection, Index3);
		Runtime.Check(CollectionEntry, Kind::Integer);
		Runtime.SetAt(ImageOrder, Index3, Runtime.UnboxInt(CollectionEntry));
	}

	const GameValue InstanceEntry = Runtime.At(
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextMapLabels), Index);
	Runtime.SetField(Self,
		FieldId::ImagePanelLabels,
		TextLayoutLogic::WrapText(Runtime, InstanceEntry, IntMath::Subtract(PanelLogic::GetWidth(Runtime, Self), 12)));

	try
	{
		GameValue InstanceEntry2 = Runtime.At(
			Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextMapDescriptions),
			Index);

		if (Runtime.Field(Self, FieldId::ImagePanelSelection) == 0)
		{
			InstanceEntry2 = Runtime.Intern(GameMessages::ImagePanelSetupLabel);
		}

		const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

		const GameValue TextBuilder = Runtime.AppendText(
			Runtime.AppendText(TextBuffer, Runtime.Intern(ResourceNames::PathResImgUi)), InstanceEntry2);
		Runtime.SetField(Self,
			FieldId::ImagePanelBackground,
			GameLoopLogic::LoadBitmapResource(
				Runtime, Runtime.FinishText(Runtime.AppendText(TextBuilder, Runtime.Intern(ResourceNames::PathPng)))));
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

void PanelEventsLogic::InitializePanelEvents(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void PanelLogic::Close(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::PanelParentStack) == 0)
	{
		return;
	}

	static_cast<void>(PanelStackLogic::RemovePanel(Runtime, Runtime.Field(Self, FieldId::PanelParentStack), Self));
}

void PanelLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::PanelVisible) == 0)
	{
		return;
	}

	const GameValue Left = Runtime.Field(Self, FieldId::PanelLeft);
	const GameValue Top = Runtime.Field(Self, FieldId::PanelTop);
	DrawingContextLogic::Translate(Runtime, Context, Left, Top);
	Behavior::PanelDrawContent(Runtime, Self, Context);
	const GameValue AdjustedLeft = IntMath::Subtract(0, Left);
	DrawingContextLogic::Translate(Runtime, Context, AdjustedLeft, IntMath::Subtract(0, Top));
}

void PanelLogic::DrawContent(Engine& Runtime, GameValue Self, GameValue DrawContext)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

GameValue PanelLogic::GetHeight(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::PanelHeight);
}

GameValue PanelLogic::GetInsetX(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::PanelInsetX);
}

GameValue PanelLogic::GetInsetY(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::PanelInsetY);
}

GameValue PanelLogic::GetLeft(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::PanelLeft);
}

GameValue PanelLogic::GetParentStack(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::PanelParentStack);
}

GameValue PanelLogic::GetTop(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::PanelTop);
}

GameValue PanelLogic::GetWidth(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::PanelWidth);
}

void PanelLogic::HandleAction(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

bool PanelLogic::HandleHeldKey(Engine& Runtime, GameValue Self, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return false;
}

bool PanelLogic::HandleKey(Engine& Runtime, GameValue Self, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return false;
}

void PanelLogic::InitializePanel(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void PanelLogic::InitializePanelAtPosition(
	Engine& Runtime, GameValue Self, GameValue Left, GameValue Top, GameValue Width, GameValue Height)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::PanelLeft, Left);
	Runtime.SetField(Self, FieldId::PanelTop, Top);
	Runtime.SetField(Self, FieldId::PanelWidth, Width);
	Runtime.SetField(Self, FieldId::PanelHeight, Height);
}

bool PanelLogic::IsVisible(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::PanelVisible);
}

void PanelLogic::OnAttach(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::PanelVisible, 1);
}

void PanelLogic::OnDetach(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::PanelVisible, 0);
}

bool PanelLogic::PointerDown(Engine& Runtime, GameValue Self, GameValue, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return false;
}

bool PanelLogic::PointerUp(Engine& Runtime, GameValue Self, GameValue, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return false;
}

void PanelLogic::SetBounds(
	Engine& Runtime, GameValue Self, GameValue Left, GameValue Top, GameValue Width, GameValue Height)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::PanelLeft, Left);
	Runtime.SetField(Self, FieldId::PanelTop, Top);
	Runtime.SetField(Self, FieldId::PanelWidth, Width);
	Runtime.SetField(Self, FieldId::PanelHeight, Height);
}

void PanelLogic::SetOffset(Engine& Runtime, GameValue Self, GameValue InsetX, GameValue InsetY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::PanelInsetX, InsetX);
	Runtime.SetField(Self, FieldId::PanelInsetY, InsetY);
}

void PanelLogic::SetParentStack(Engine& Runtime, GameValue Self, GameValue PanelStack)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::PanelParentStack, PanelStack);
}

void PanelLogic::SetPosition(Engine& Runtime, GameValue Self, GameValue Position, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Width = Runtime.Field(Self, FieldId::PanelWidth);
	Behavior::PanelSetBounds(Runtime, Self, Position, 0, Width, Runtime.Field(Self, FieldId::PanelHeight));
}

void PanelLogic::SetVisible(Engine& Runtime, GameValue Self, GameValue Enabled)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::PanelVisible, Enabled);
}

void PanelLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

GameValue PanelStackLogic::AddPanel(Engine& Runtime, GameValue Self, GameValue Panel)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue Index = Self;

	if (Runtime.Is(Panel, Kind::PanelStack) != 0)
	{
		while (Index != 0)
		{
			if (Index == Panel)
			{
				const GameValue IllegalArgumentException = Runtime.New(Kind::IllegalArgumentException);
				Runtime.SetExceptionMessage(
					IllegalArgumentException, Runtime.Intern(GameMessages::PanelStackAddPanelLabel));
				Runtime.Raise(IllegalArgumentException);
			}

			Index = PanelLogic::GetParentStack(Runtime, Index);
		}
	}

	if (Runtime.Is(Panel, Kind::Scene) != 0)
	{
		const GameValue IllegalArgumentException = Runtime.New(Kind::IllegalArgumentException);
		Runtime.SetExceptionMessage(IllegalArgumentException, Runtime.Intern(GameMessages::PanelStackAddPanelLabel2));
		Runtime.Raise(IllegalArgumentException);
	}

	if (PanelLogic::GetParentStack(Runtime, Panel) != 0)
	{
		static_cast<void>(PanelStackLogic::RemovePanel(Runtime, PanelLogic::GetParentStack(Runtime, Panel), Panel));
	}

	Runtime.AppendElement(Runtime.Field(Self, FieldId::PanelStackChildren), Panel);
	PanelLogic::SetParentStack(Runtime, Panel, Self);
	PanelLogic::OnAttach(Runtime, Panel);
	return Panel;
}

void PanelStackLogic::DetachChildren(Engine& Runtime, GameValue Stack)
{
	Frame Scope(Runtime, Stack, __FUNCTION__);

	const GameValue Children = Runtime.Field(Stack, FieldId::PanelStackChildren);

	// A callback can close a panel or add another one. Finish the current pass on the original list.
	const GameValue Count = Runtime.Length(Children);
	const GameValue Snapshot = Runtime.Array(Kind::ArrayOfObject, Count);
	Runtime.CopyElements(Children, Snapshot);

	for (GameValue Remaining = Count; Remaining > 0; --Remaining)
	{
		const GameValue Panel = Runtime.At(Snapshot, Remaining - 1);
		Behavior::PanelOnDetach(Runtime, Panel);
		PanelLogic::SetParentStack(Runtime, Panel, 0);
	}
}

void PanelStackLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (PanelLogic::IsVisible(Runtime, Self) == 0)
	{
		return;
	}

	const GameValue Left = PanelLogic::GetLeft(Runtime, Self);
	const GameValue Top = PanelLogic::GetTop(Runtime, Self);
	DrawingContextLogic::Translate(Runtime, Context, Left, Top);
	Behavior::PanelDrawContent(Runtime, Self, Context);
	PanelStackLogic::DrawChildren(Runtime, Self, Context);
	const GameValue AdjustedLeft = IntMath::Subtract(0, Left);
	DrawingContextLogic::Translate(Runtime, Context, AdjustedLeft, IntMath::Subtract(0, Top));
}

void PanelStackLogic::DrawChildren(Engine& Runtime, GameValue Stack, GameValue Context)
{
	Frame Scope(Runtime, Stack, __FUNCTION__);

	const GameValue Children = Runtime.Field(Stack, FieldId::PanelStackChildren);

	if (Runtime.IsEmpty(Children) != 0)
	{
		return;
	}

	// A callback can close a panel or add another one. Finish the current pass on the original list.
	const GameValue Count = Runtime.Length(Children);
	const GameValue Snapshot = Runtime.Array(Kind::ArrayOfObject, Count);
	Runtime.CopyElements(Children, Snapshot);

	for (GameValue Index = 0; Index < Count; ++Index)
	{
		const GameValue Panel = Runtime.At(Snapshot, Index);

		if (Index + 1 < Count && Runtime.ObjectKind(Panel) == Kind::GameMenu)
		{
			continue;
		}

		Behavior::PanelDraw(Runtime, Panel, Context);
	}
}

GameValue PanelStackLogic::ElementAtChildren(Engine& Runtime, GameValue Self, GameValue ElementAtChildrenInput)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ChildrenEntry =
		Runtime.At(Runtime.Field(Self, FieldId::PanelStackChildren), ElementAtChildrenInput);
	Runtime.Check(ChildrenEntry, Kind::Panel);
	return ChildrenEntry;
}

void PanelStackLogic::InitializePanelStack(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	PanelLogic::InitializePanel(Runtime, Self);
	const GameValue Collection = Runtime.New(Kind::Vector);
	Runtime.ClearCollection(Collection);
	Runtime.SetField(Self, FieldId::PanelStackChildren, Collection);
}

bool PanelStackLogic::IsEmptyChildren(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.IsEmpty(Runtime.Field(Self, FieldId::PanelStackChildren));
}

GameValue PanelStackLogic::LastElementChildren(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue VectorLastElement = Runtime.LastElement(Runtime.Field(Self, FieldId::PanelStackChildren));
	Runtime.Check(VectorLastElement, Kind::Panel);
	return VectorLastElement;
}

void PanelStackLogic::OnTick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

bool PanelStackLogic::RemovePanel(Engine& Runtime, GameValue Self, GameValue Panel)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (PanelLogic::GetParentStack(Runtime, Panel) != Self)
	{
		return false;
	}

	if (Runtime.RemoveElement(Runtime.Field(Self, FieldId::PanelStackChildren), Panel) == 0)
	{
		return false;
	}

	Behavior::PanelOnDetach(Runtime, Panel);
	PanelLogic::SetParentStack(Runtime, Panel, 0);
	return true;
}

GameValue PanelStackLogic::SizeChildren(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Length(Runtime.Field(Self, FieldId::PanelStackChildren));
}

void PanelStackLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Behavior::PanelStackOnTick(Runtime, Self);
	PanelStackLogic::TickChildren(Runtime, Self);
}

void PanelStackLogic::TickChildren(Engine& Runtime, GameValue Stack)
{
	Frame Scope(Runtime, Stack, __FUNCTION__);

	const GameValue Children = Runtime.Field(Stack, FieldId::PanelStackChildren);

	if (Runtime.IsEmpty(Children) != 0)
	{
		return;
	}

	// A callback can close a panel or add another one. Finish the current pass on the original list.
	const GameValue Count = Runtime.Length(Children);
	const GameValue Snapshot = Runtime.Array(Kind::ArrayOfObject, Count);
	Runtime.CopyElements(Children, Snapshot);

	for (GameValue Index = 0; Index < Count; ++Index)
	{
		const GameValue Panel = Runtime.At(Snapshot, Index);
		Behavior::PanelTick(Runtime, Panel);
	}
}

void SelectionPanelLogic::ActivateChoice(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	OptionPanelLogic::ActivateChoice(Runtime, Self);
}

void SelectionPanelLogic::Close(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::SelectionPanelSelectionMode, 2);
}

void SelectionPanelLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Width = PanelLogic::GetWidth(Runtime, Self);
	InterfaceSkinLogic::Draw11(Runtime, Context, Width, PanelLogic::GetHeight(Runtime, Self));
	const GameValue ScaledValue = IntMath::ShiftRight(PanelLogic::GetWidth(Runtime, Self), 1);
	GameValue VisibleRows = SelectionPanelLogic::VisibleRows(Runtime, Self);

	for (GameValue Index = 0; Index < OptionPanelLogic::OptionCount(Runtime, Self); Index = IntMath::Add(Index, 1))
	{
		if (Index == OptionPanelLogic::GetSelection(Runtime, Self))
		{
			DrawingContextLogic::DrawImage(Runtime,
				Context,
				Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinMenuOne),
				ScaledValue,
				VisibleRows,
				24);
			DrawingContextLogic::DrawTransformedImage(Runtime,
				Context,
				Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinMenuOne),
				2,
				ScaledValue,
				VisibleRows,
				20);
		}
		else
		{
			DrawingContextLogic::DrawImage(Runtime,
				Context,
				Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinMenuTwo),
				ScaledValue,
				VisibleRows,
				24);
			DrawingContextLogic::DrawTransformedImage(Runtime,
				Context,
				Runtime.Field(InterfaceSkinLogic::GetInstance(Runtime), FieldId::InterfaceSkinMenuTwo),
				2,
				ScaledValue,
				VisibleRows,
				20);
		}

		const GameValue LabelAtIndex = OptionPanelLogic::GetOptionAt(Runtime, Self, Index);
		InterfaceSkinLogic::Draw14(Runtime, Context, LabelAtIndex, ScaledValue, IntMath::Add(VisibleRows, 15), 3);
		VisibleRows = IntMath::Add(VisibleRows, Runtime.Field(Self, FieldId::SelectionPanelSelectedRow));
	}
}

void SelectionPanelLogic::InitializeSelectionPanel(Engine& Runtime, GameValue Self, GameValue Data)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	OptionPanelLogic::InitializeOptionPanel(Runtime, Self, Data);
	const GameValue ScreenWidth = GameLoopLogic::ScreenWidth(Runtime);
	Behavior::PanelSetBounds(Runtime, Self, 0, 0, ScreenWidth, GameLoopLogic::ScreenHeight(Runtime));
}

bool SelectionPanelLogic::IsSingleSelection(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::SelectionPanelSelectionMode) == 1;
}

bool SelectionPanelLogic::PointerDown(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (PointerY >= IntMath::Subtract(GameLoopLogic::ScreenHeight(Runtime), 24) &&
		PointerY <= GameLoopLogic::ScreenHeight(Runtime))
	{
		if (PointerX >= 0 && PointerX <= 50)
		{
			static_cast<void>(OptionPanelLogic::HandleKey(Runtime, Self, 16));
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

		static_cast<void>(OptionPanelLogic::HandleKey(Runtime, Self, 64));
		return true;
	}

	const GameValue ScaledValue = IntMath::ShiftRight(PanelLogic::GetWidth(Runtime, Self), 1);
	GameValue Total = IntMath::Add(SelectionPanelLogic::VisibleRows(Runtime, Self), 15);

	for (GameValue Index = 0; Index < OptionPanelLogic::OptionCount(Runtime, Self); Index = IntMath::Add(Index, 1))
	{
		if (TextLayoutLogic::AbsoluteValue(Runtime, IntMath::Subtract(ScaledValue, PointerX)) <= 66 &&
			TextLayoutLogic::AbsoluteValue(Runtime, IntMath::Subtract(Total, PointerY)) <= 15)
		{
			if (OptionPanelLogic::GetSelection(Runtime, Self) != Index)
			{
				OptionPanelLogic::SetSelection(Runtime, Self, Index);
			}
			else
			{
				static_cast<void>(OptionPanelLogic::HandleKey(Runtime, Self, 16));
			}
		}

		Total = IntMath::Add(Total, Runtime.Field(Self, FieldId::SelectionPanelSelectedRow));
	}

	return true;
}

void SelectionPanelLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(Runtime.Field(Self, FieldId::SelectionPanelSelectionMode)))
	{
		case 0:
		{
			if (Runtime.Field(Self, FieldId::SelectionPanelSelectedRow) < 30)
			{
				Runtime.SetField(Self,
					FieldId::SelectionPanelSelectedRow,
					std::min<GameValue>(30, IntMath::Add(Runtime.Field(Self, FieldId::SelectionPanelSelectedRow), 7)));
				return;
			}

			Runtime.SetField(Self, FieldId::SelectionPanelSelectionMode, 1);
			return;
		}
		case 2:
		{
			if (Runtime.Field(Self, FieldId::SelectionPanelSelectedRow) > 0)
			{
				Runtime.SetField(Self,
					FieldId::SelectionPanelSelectedRow,
					std::max<GameValue>(
						0, IntMath::Subtract(Runtime.Field(Self, FieldId::SelectionPanelSelectedRow), 7)));
				return;
			}

			PanelLogic::Close(Runtime, Self);
			return;
		}
		default:
		{
			return;
		}
	}
}

GameValue SelectionPanelLogic::VisibleRows(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Height = PanelLogic::GetHeight(Runtime, Self);
	const GameValue Difference = IntMath::Subtract(OptionPanelLogic::OptionCount(Runtime, Self), 1);
	return IntMath::Subtract(
		IntMath::ShiftRight(IntMath::Subtract(Height,
								IntMath::Multiply(Difference, Runtime.Field(Self, FieldId::SelectionPanelSelectedRow))),
			1),
		16);
}
