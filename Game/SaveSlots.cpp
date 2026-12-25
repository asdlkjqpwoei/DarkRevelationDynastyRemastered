#include "Behavior.h"
#include "Symbols.h"
#include "IntegerMath.h"

void CreateSlotPanelLogic::AddHeroPicker(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Behavior::PanelClose(Runtime, Self);
	const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
	const GameValue HeroPicker = Runtime.New(Kind::HeroPicker);
	HeroPickerLogic::InitializeHeroPicker(Runtime, HeroPicker, SlotPanelLogic::GetSlotIndex(Runtime, Self));
	static_cast<void>(PanelStackLogic::AddPanel(Runtime, CurrentScene, HeroPicker));
}

void CreateSlotPanelLogic::AddSlotAction(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (SaveGameLogic::ClassAtSlot(Runtime, SlotPanelLogic::GetSlotIndex(Runtime, Self)) >= 0)
	{
		const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
		const GameValue SlotAction = Runtime.New(Kind::SlotAction);
		SlotActionLogic::InitializeSlotAction(
			Runtime, SlotAction, Self, Runtime.Intern(GameMessages::SetupSlotPanelAddSlotActionLabel), 1);
		static_cast<void>(PanelStackLogic::AddPanel(Runtime, CurrentScene, SlotAction));
		return;
	}

	CreateSlotPanelLogic::AddStoryAction(Runtime, Self);
}

void CreateSlotPanelLogic::AddStoryAction(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	CombatLogic::ReleaseRoomData(Runtime);
	const GameValue SlotIndex = SlotPanelLogic::GetSlotIndex(Runtime, Self);
	SaveGameLogic::InitializeSlot(Runtime, SlotIndex, Runtime.Field(Self, FieldId::CreateSlotPanelSelectedClass));
	SaveGameLogic::ResetInventory(Runtime);
	SaveGameLogic::LoadSlot(Runtime, SlotPanelLogic::GetSlotIndex(Runtime, Self));
	const GameValue SlotImage =
		CreateSlotPanelLogic::SlotImage(Runtime, Self, SlotPanelLogic::GetSlotIndex(Runtime, Self));
	SlotPanelLogic::SetSlotImage(Runtime, Self, SlotImage, SlotPanelLogic::GetSlotIndex(Runtime, Self));
	const GameValue Text = CreateSlotPanelLogic::SlotText(Runtime, Self, SlotPanelLogic::GetSlotIndex(Runtime, Self));
	SlotPanelLogic::SetSlotText(Runtime, Self, Text, SlotPanelLogic::GetSlotIndex(Runtime, Self));
	const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
	const GameValue StoryAction = Runtime.New(Kind::StoryAction);
	StoryActionLogic::InitializeStoryAction(
		Runtime, StoryAction, Self, Runtime.Intern(GameMessages::SetupSlotPanelAddStoryActionLabel), 0);
	static_cast<void>(PanelStackLogic::AddPanel(Runtime, CurrentScene, StoryAction));
}

GameValue CreateSlotPanelLogic::CreatePreview(Engine& Runtime, GameValue Self, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

void CreateSlotPanelLogic::InitializeCreateSlotPanel(Engine& Runtime, GameValue Self, GameValue SelectedClass)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	SlotPanelLogic::InitializeSlotPanel(Runtime, Self, 0, Runtime.Intern(GameMessages::SetupSlotPanelSetupLabel));
	Runtime.SetField(Self, FieldId::CreateSlotPanelSelectedClass, SelectedClass);
}

GameValue CreateSlotPanelLogic::SlotImage(Engine& Runtime, GameValue Self, GameValue SlotImageInput)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (SaveGameLogic::ClassAtSlot(Runtime, SlotImageInput) < 0)
	{
		return 0;
	}

	const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

	const GameValue TextBuilder = Runtime.AppendText(TextBuffer, Runtime.Intern(ResourceNames::PathResImg));
	const GameValue PreviewNames = Runtime.Static(Kind::SlotPanel, Shared::SlotPanelPreviewNames);
	return GameLoopLogic::LoadBitmapResource(Runtime,
		Runtime.FinishText(Runtime.AppendText(
			TextBuilder, Runtime.At(PreviewNames, SaveGameLogic::ClassAtSlot(Runtime, SlotImageInput)))));
}

GameValue CreateSlotPanelLogic::SlotText(Engine& Runtime, GameValue Self, GameValue SlotTextInput)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (SaveGameLogic::ClassAtSlot(Runtime, SlotTextInput) < 0)
	{
		return 0;
	}

	const GameValue SlotTextRows = Runtime.Array(Kind::ArrayOfObject, 2);
	const GameValue Instance =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextClassMessages);
	Runtime.SetAt(SlotTextRows, 0, Runtime.At(Instance, SaveGameLogic::ClassAtSlot(Runtime, SlotTextInput)));
	const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

	const GameValue TextBuilder =
		Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::SetupSlotPanelSlotTextLabel));
	Runtime.SetAt(SlotTextRows,
		1,
		Runtime.FinishText(Runtime.AppendNumber(TextBuilder, SaveGameLogic::LevelAtSlot(Runtime, SlotTextInput))));
	return SlotTextRows;
}

void CreateSlotPanelLogic::StartStory(Engine& Runtime, GameValue CreateSlotPanel)
{
	Frame Scope(Runtime, Kind::CreateSlotPanel, __FUNCTION__);

	CreateSlotPanelLogic::AddStoryAction(Runtime, CreateSlotPanel);
}

void HeroPickerLogic::AddClassHelp(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
	const GameValue ClassHelp = Runtime.New(Kind::ClassHelp);
	ClassHelpLogic::InitializeClassHelp(Runtime, ClassHelp, Self);
	static_cast<void>(PanelStackLogic::AddPanel(Runtime, CurrentScene, ClassHelp));
}

GameValue HeroPickerLogic::CreatePreview(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue MapSprite = Runtime.New(Kind::MapSprite);
	MapSpriteLogic::InitializeMapSprite(Runtime,
		MapSprite,
		Self,
		Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGamePreviewImages), Index),
		0,
		0,
		0);
	return MapSprite;
}

void HeroPickerLogic::InitializeHeroPicker(Engine& Runtime, GameValue Self, GameValue HeroPickerIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	SlotPanelLogic::InitializeSlotPanel(
		Runtime, Self, HeroPickerIndex, Runtime.Intern(GameMessages::HeroPickerSetupLabel));
}

GameValue HeroPickerLogic::SlotImage(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

	const GameValue TextBuilder = Runtime.AppendText(TextBuffer, Runtime.Intern(ResourceNames::PathResImg));
	return GameLoopLogic::LoadBitmapResource(Runtime,
		Runtime.FinishText(Runtime.AppendText(
			TextBuilder, Runtime.At(Runtime.Static(Kind::SlotPanel, Shared::SlotPanelPreviewNames), Index))));
}

GameValue HeroPickerLogic::SlotText(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue SlotTextRows = Runtime.Array(Kind::ArrayOfObject, 2);
	Runtime.SetAt(SlotTextRows,
		0,
		Runtime.At(
			Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextClassMessages),
			Index));
	const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

	const GameValue TextBuilder =
		Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::ClassHelpInitializeLabel));
	Runtime.SetAt(SlotTextRows,
		1,
		Runtime.FinishText(Runtime.AppendText(TextBuilder,
			Runtime.At(
				Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextClassNames),
				Index))));
	return SlotTextRows;
}

void LoadSlotPanelLogic::ActivateSlot(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (SaveGameLogic::ClassAtSlot(Runtime, SlotPanelLogic::GetSlotIndex(Runtime, Self)) < 0)
	{
		return;
	}

	CombatLogic::ReleaseRoomData(Runtime);
	SaveGameLogic::SetSelectedSlot(Runtime, SlotPanelLogic::GetSlotIndex(Runtime, Self));
	SaveGameLogic::LoadSlot(Runtime, SlotPanelLogic::GetSlotIndex(Runtime, Self));

	if (SaveGameLogic::HasSlot(Runtime, SlotPanelLogic::GetSlotIndex(Runtime, Self)) != 0)
	{
		SaveGameLogic::LoadInventory(Runtime, SlotPanelLogic::GetSlotIndex(Runtime, Self));
		const GameValue StorySlides = Runtime.New(Kind::StorySlides);
		StorySlidesLogic::InitializeStorySlides(Runtime, StorySlides, 0);
		GameLoopLogic::RequestScene(Runtime, StorySlides);
		return;
	}

	const GameValue CurrentScene = GameLoopLogic::CurrentScene(Runtime);
	const GameValue DifficultyPicker = Runtime.New(Kind::DifficultyPicker);
	DifficultyPickerLogic::InitializeDifficultyPicker(Runtime, DifficultyPicker);
	SceneLogic::OpenPanel(Runtime, CurrentScene, DifficultyPicker);
}

GameValue LoadSlotPanelLogic::CreatePreview(Engine& Runtime, GameValue Self, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

void LoadSlotPanelLogic::InitializeLoadSlotPanel(Engine& Runtime, GameValue Self, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	SlotPanelLogic::InitializeSlotPanel(Runtime, Self, 0, Runtime.Intern(GameMessages::LoadSlotPanelSetupLabel));
}

GameValue LoadSlotPanelLogic::SlotImage(Engine& Runtime, GameValue Self, GameValue SlotImageInput)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (SaveGameLogic::ClassAtSlot(Runtime, SlotImageInput) < 0)
	{
		return 0;
	}

	const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

	const GameValue TextBuilder = Runtime.AppendText(TextBuffer, Runtime.Intern(ResourceNames::PathResImg));
	const GameValue PreviewNames = Runtime.Static(Kind::SlotPanel, Shared::SlotPanelPreviewNames);
	return GameLoopLogic::LoadBitmapResource(Runtime,
		Runtime.FinishText(Runtime.AppendText(
			TextBuilder, Runtime.At(PreviewNames, SaveGameLogic::ClassAtSlot(Runtime, SlotImageInput)))));
}

GameValue LoadSlotPanelLogic::SlotText(Engine& Runtime, GameValue Self, GameValue SlotTextInput)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (SaveGameLogic::ClassAtSlot(Runtime, SlotTextInput) < 0)
	{
		return 0;
	}

	const GameValue SlotTextRows = Runtime.Array(Kind::ArrayOfObject, 2);
	const GameValue Instance =
		Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextClassMessages);
	Runtime.SetAt(SlotTextRows, 0, Runtime.At(Instance, SaveGameLogic::ClassAtSlot(Runtime, SlotTextInput)));
	const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

	const GameValue TextBuilder =
		Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::SetupSlotPanelSlotTextLabel));
	Runtime.SetAt(SlotTextRows,
		1,
		Runtime.FinishText(Runtime.AppendNumber(TextBuilder, SaveGameLogic::LevelAtSlot(Runtime, SlotTextInput))));
	return SlotTextRows;
}

void SlotPanelLogic::ActivateSlot(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void SlotPanelLogic::Cancel(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Behavior::PanelClose(Runtime, Self);
}

GameValue SlotPanelLogic::CreatePreview(Engine& Runtime, GameValue Self, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

void SlotPanelLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Index = 0;
	const GameValue Width = PanelLogic::GetWidth(Runtime, Self);
	InterfaceSkinLogic::Draw9(Runtime, Context, 0, 0, Width, LayoutRules::SlotPanelDraw9OriginY);
	const GameValue Title = Runtime.Field(Self, FieldId::SlotPanelTitle);
	DrawingContextLogic::DrawStyledText(Runtime,
		Context,
		Title,
		0,
		RenderColors::White,
		IntMath::ShiftRight(PanelLogic::GetWidth(Runtime, Self), 1),
		LayoutRules::SlotPanelDrawStyledTextY,
		33);
	GameValue Index2 = IntMath::Add(Index, 28);

	for (GameValue Index3 = 0; Index3 < Runtime.Static(Kind::SaveGame, Shared::SaveGameInitialSlot);
		Index3 = IntMath::Add(Index3, 1))
	{
		if (Index3 == Runtime.Field(Self, FieldId::SlotPanelSlotIndex))
		{
			DrawingContextLogic::SetColor(Runtime, Context, RenderColors::Red);
			DrawingContextLogic::FillRectangle(
				Runtime, Context, 0, Index2, Width, LayoutRules::SlotPanelDrawFillRectangleHeight);
		}

		InterfaceSkinLogic::Draw9(Runtime, Context, 0, Index2, Width, LayoutRules::SlotPanelDraw9OriginYStep2);

		if (Runtime.At(Runtime.Field(Self, FieldId::SlotPanelImages), Index3) != 0)
		{
			const GameValue CaptureClip = DrawingContextLogic::CaptureClip(Runtime, Context);
			const GameValue AdjustedIndex = IntMath::Add(Index2, 2);
			DrawingContextLogic::SetClip(Runtime,
				Context,
				LayoutRules::SlotPanelDrawSetClipX,
				AdjustedIndex,
				IntMath::Subtract(Width, LayoutRules::SlotPanelDrawWidthOffset),
				LayoutRules::SlotPanelDrawSetClipHeight);
			const GameValue DrawEntry = Runtime.At(Runtime.Field(Self, FieldId::SlotPanelImages), Index3);
			DrawingContextLogic::DrawImage(Runtime,
				Context,
				DrawEntry,
				LayoutRules::SlotPanelDrawImageX,
				IntMath::Add(IntMath::Subtract(IntMath::Add(Index2, 68), 2), 8),
				36);
			DrawingContextLogic::RestoreClip(Runtime, Context, CaptureClip);
		}

		if (Runtime.At(Runtime.Field(Self, FieldId::SlotPanelSlotDescriptions), Index3) != 0)
		{
			DrawingContextLogic::SetColor(Runtime, Context, RenderColors::White);
			const GameValue Count =
				Runtime.Length(Runtime.At(Runtime.Field(Self, FieldId::SlotPanelSlotDescriptions), Index3));
			GameValue Total = IntMath::Add(Index2,
				IntMath::ShiftRight(
					IntMath::Subtract(
						68, IntMath::Multiply(Count, Runtime.FontHeight(DrawingContextLogic::GetFont(Runtime)))),
					1));

			for (GameValue DrawPart = 0;
				DrawPart < Runtime.Length(Runtime.At(Runtime.Field(Self, FieldId::SlotPanelSlotDescriptions), Index3));
				DrawPart = IntMath::Add(DrawPart, 1))
			{
				DrawingContextLogic::DrawString(Runtime,
					Context,
					Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::SlotPanelSlotDescriptions), Index3), DrawPart),
					LayoutRules::SlotPanelDrawStringX,
					Total,
					20);
				Total = IntMath::Add(Total, Runtime.FontHeight(DrawingContextLogic::GetFont(Runtime)));
			}
		}
		else
		{
			const bool Selected = Index3 == SlotPanelLogic::GetSlotIndex(Runtime, Self);
			DrawingContextLogic::SetColor(
				Runtime, Context, Selected ? RenderColors::RgbFED677 : RenderColors::RgbAA8D60);
			DrawingContextLogic::DrawString(Runtime,
				Context,
				Runtime.Intern(GameMessages::EmptySlot),
				Width / 2,
				Index2 + (68 - Runtime.FontHeight(DrawingContextLogic::GetFont(Runtime))) / 2,
				17);
		}

		Index2 = IntMath::Add(Index2, 68);
	}

	GameValue Index4 = 28;

	for (GameValue Index5 = 0; Index5 < Runtime.Static(Kind::SaveGame, Shared::SaveGameInitialSlot);
		Index5 = IntMath::Add(Index5, 1))
	{
		if (Runtime.At(Runtime.Field(Self, FieldId::SlotPanelAnimatedObjects), Index5) != 0)
		{
			const GameValue AdjustedIndex = IntMath::Add(Index4, 68);
			const GameValue AnimatedObjectEntry =
				Runtime.At(Runtime.Field(Self, FieldId::SlotPanelAnimatedObjects), Index5);
			const GameValue AdjustedWidth = IntMath::Subtract(Width, LayoutRules::SlotPanelDrawWidthOffsetStep2);
			Behavior::WorldObjectSetPosition(
				Runtime, AnimatedObjectEntry, AdjustedWidth, IntMath::Subtract(AdjustedIndex, 8), 0);
			Behavior::WorldObjectDraw(
				Runtime, Runtime.At(Runtime.Field(Self, FieldId::SlotPanelAnimatedObjects), Index5), Context, 0);
		}

		Index4 = IntMath::Add(Index4, 68);
	}

	const GameValue Width2 = PanelLogic::GetWidth(Runtime, Self);
	InterfaceSkinLogic::Draw11(Runtime, Context, Width2, PanelLogic::GetHeight(Runtime, Self));
}

GameValue SlotPanelLogic::GetImageAt(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.At(Runtime.Field(Self, FieldId::SlotPanelImages), Index);
}

GameValue SlotPanelLogic::GetSlotIndex(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::SlotPanelSlotIndex);
}

bool SlotPanelLogic::HandleKey(Engine& Runtime, GameValue Self, GameValue Button)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const int ButtonCode = int(Button);

	if (ButtonCode == 1 || ButtonCode == 1024)
	{
		if (Runtime.Field(Self, FieldId::SlotPanelSlotIndex) <= 0)
		{
			return true;
		}

		SlotPanelLogic::SelectSlot(
			Runtime, Self, IntMath::Subtract(Runtime.Field(Self, FieldId::SlotPanelSlotIndex), 1));
		return true;
	}
	else if (ButtonCode == 2 || ButtonCode == 65536)
	{
		if (Runtime.Field(Self, FieldId::SlotPanelSlotIndex) >= 3)
		{
			return true;
		}

		SlotPanelLogic::SelectSlot(Runtime, Self, IntMath::Add(Runtime.Field(Self, FieldId::SlotPanelSlotIndex), 1));
		return true;
	}
	else if (ButtonCode == 16 || ButtonCode == 32 || ButtonCode == 8192)
	{
		Behavior::SlotPanelActivateSlot(Runtime, Self);
		return true;
	}
	else if (ButtonCode == 64)
	{
		Behavior::SlotPanelCancel(Runtime, Self);
		return true;
	}
	else
	{
		static_cast<void>(PanelLogic::HandleKey(Runtime, Self, Button));
		return true;
	}
}

void SlotPanelLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::SlotPanel, __FUNCTION__);

	Runtime.SetStatic(
		Kind::SlotPanel, Shared::SlotPanelPreviewNames, Runtime.LoadTable(GameTables::SlotPanelPreviewNames));
}

void SlotPanelLogic::InitializeSlotPanel(Engine& Runtime, GameValue Self, GameValue SlotIndex, GameValue Text)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ScreenWidth = GameLoopLogic::ScreenWidth(Runtime);
	PanelLogic::InitializePanelAtPosition(Runtime, Self, 0, 0, ScreenWidth, GameLoopLogic::ScreenHeight(Runtime));
	Runtime.SetField(Self, FieldId::SlotPanelSlotIndex, SlotIndex);
	Runtime.SetField(Self, FieldId::SlotPanelTitle, Text);

	try
	{
		Runtime.SetField(Self,
			FieldId::SlotPanelSlotDescriptions,
			Runtime.Array(Kind::ArrayOfObject, Runtime.Static(Kind::SaveGame, Shared::SaveGameInitialSlot)));
		Runtime.SetField(Self,
			FieldId::SlotPanelImages,
			Runtime.Array(Kind::ArrayOfObject, Runtime.Static(Kind::SaveGame, Shared::SaveGameInitialSlot)));
		Runtime.SetField(Self,
			FieldId::SlotPanelAnimatedObjects,
			Runtime.Array(Kind::ArrayOfObject, Runtime.Static(Kind::SaveGame, Shared::SaveGameInitialSlot)));

		for (GameValue Index = 0; Index < Runtime.Static(Kind::SaveGame, Shared::SaveGameInitialSlot);
			Index = IntMath::Add(Index, 1))
		{
			const GameValue SlotDescriptions = Runtime.Field(Self, FieldId::SlotPanelSlotDescriptions);
			Runtime.SetAt(SlotDescriptions, Index, Behavior::SlotPanelSlotText(Runtime, Self, Index));
			const GameValue Images = Runtime.Field(Self, FieldId::SlotPanelImages);
			Runtime.SetAt(Images, Index, Behavior::SlotPanelSlotImage(Runtime, Self, Index));
			const GameValue AnimatedObjects = Runtime.Field(Self, FieldId::SlotPanelAnimatedObjects);
			Runtime.SetAt(AnimatedObjects, Index, Behavior::SlotPanelCreatePreview(Runtime, Self, Index));

			if (Runtime.At(Runtime.Field(Self, FieldId::SlotPanelAnimatedObjects), Index) != 0)
			{
				Behavior::AnimatedObjectSetFacing(
					Runtime, Runtime.At(Runtime.Field(Self, FieldId::SlotPanelAnimatedObjects), Index), 2);
				Behavior::AnimatedObjectOnAttach(
					Runtime, Runtime.At(Runtime.Field(Self, FieldId::SlotPanelAnimatedObjects), Index));
			}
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

void SlotPanelLogic::SelectSlot(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::SlotPanelSlotIndex, Index);

	if (Runtime.At(Runtime.Field(Self, FieldId::SlotPanelAnimatedObjects), Index) == 0)
	{
		return;
	}

	AnimatedObjectLogic::StartAction(
		Runtime, Runtime.At(Runtime.Field(Self, FieldId::SlotPanelAnimatedObjects), Index), 3);
}

void SlotPanelLogic::SetSlotImage(Engine& Runtime, GameValue Self, GameValue SpriteImage, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetAt(Runtime.Field(Self, FieldId::SlotPanelImages), Index, SpriteImage);
}

void SlotPanelLogic::SetSlotText(Engine& Runtime, GameValue Self, GameValue SetSlotTextData, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetAt(Runtime.Field(Self, FieldId::SlotPanelSlotDescriptions), Index, SetSlotTextData);
}

GameValue SlotPanelLogic::SlotImage(Engine& Runtime, GameValue Self, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

GameValue SlotPanelLogic::SlotText(Engine& Runtime, GameValue Self, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return 0;
}

void SlotPanelLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	for (GameValue Index = 0; Index < Runtime.Static(Kind::SaveGame, Shared::SaveGameInitialSlot);
		Index = IntMath::Add(Index, 1))
	{
		if (Runtime.At(Runtime.Field(Self, FieldId::SlotPanelAnimatedObjects), Index) != 0)
		{
			Behavior::AnimatedObjectTick(
				Runtime, Runtime.At(Runtime.Field(Self, FieldId::SlotPanelAnimatedObjects), Index));
		}
	}
}
