#include "Behavior.h"
#include "Symbols.h"
#include "IntegerMath.h"

void LogoSceneLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue FrameSchedule = Runtime.Static(Kind::LogoScene, Shared::LogoSceneFrameSchedule);
	DrawingContextLogic::SetColor(
		Runtime, Context, Runtime.At(FrameSchedule, Runtime.Field(Self, FieldId::LogoSceneDisplayTicks)));
	const GameValue Width = PanelLogic::GetWidth(Runtime, Self);
	DrawingContextLogic::FillRectangle(Runtime, Context, 0, 0, Width, PanelLogic::GetHeight(Runtime, Self));

	switch (int(Runtime.Field(Self, FieldId::LogoSceneDisplayTicks)))
	{
		case 0:
		{
			const GameValue LogoSequenceD = Runtime.Field(Self, FieldId::LogoSceneLogoSequence);
			LogoSequenceLogic::Render(Runtime, LogoSequenceD, DrawingContextLogic::GetGraphics(Runtime, Context));
			return;
		}
		default:
		{
			return;
		}
	}
}

bool LogoSceneLogic::HandleKey(Engine& Runtime, GameValue Self, GameValue Button)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(Runtime.Field(Self, FieldId::LogoSceneDisplayTicks)))
	{
		case 0:
		{
			if (Runtime.Field(Self, FieldId::LogoSceneLogoSequence) == 0)
			{
				return true;
			}

			if (Button == 32)
			{
				if (LogoSequenceLogic::StartAudio(Runtime, Runtime.Field(Self, FieldId::LogoSceneLogoSequence)) == 0)
				{
					return true;
				}

				MusicPlayerLogic::Enable(Runtime);
			}
			else
			{
				if (Button != 64)
				{
					return true;
				}

				if (LogoSequenceLogic::IsComplete(Runtime, Runtime.Field(Self, FieldId::LogoSceneLogoSequence)) == 0)
				{
					return true;
				}

				MusicPlayerLogic::Disable(Runtime);
			}

			return true;
		}
		default:
		{
			return true;
		}
	}
}

void LogoSceneLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::LogoScene, __FUNCTION__);

	Runtime.SetStatic(
		Kind::LogoScene, Shared::LogoSceneFrameSchedule, Runtime.LoadTable(GameTables::LogoSceneFrameSchedule));
}

void LogoSceneLogic::InitializeLogoScene(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	SceneLogic::InitializeScene(Runtime, Self);
}

void LogoSceneLogic::LoadStep(Engine& Runtime, GameValue Self, GameValue StepIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (StepIndex == 9)
	{
		Runtime.SetField(Self,
			FieldId::LogoSceneLogo,
			GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgCoverBackgroundPng)));
		const GameValue LogoSequence = Runtime.New(Kind::LogoSequence);
		const GameValue ScreenWidth = GameLoopLogic::ScreenWidth(Runtime);
		LogoSequenceLogic::InitializeLogoSequence(
			Runtime, LogoSequence, ScreenWidth, GameLoopLogic::ScreenHeight(Runtime));
		Runtime.SetField(Self, FieldId::LogoSceneLogoSequence, LogoSequence);
		const GameValue LogoSequenceD = Runtime.Field(Self, FieldId::LogoSceneLogoSequence);
		LogoSequenceLogic::SetLogo(Runtime, LogoSequenceD, Runtime.Field(Self, FieldId::LogoSceneLogo));
		Runtime.SetField(Self, FieldId::LogoSceneDisplayTicks, 0);
	}

	Runtime.SetStatic(Kind::GameLoop, Shared::GameLoopPauseNotificationEnabled, 0);
}

void LogoSceneLogic::OnSceneEvent(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	SceneLogic::OnSceneEvent(Runtime, Self);
	Runtime.SetStatic(Kind::GameLoop, Shared::GameLoopPauseNotificationEnabled, 1);
}

void LogoSceneLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(Runtime.Field(Self, FieldId::LogoSceneDisplayTicks)))
	{
		case 0:
		{
			if (LogoSequenceLogic::Advance(Runtime, Runtime.Field(Self, FieldId::LogoSceneLogoSequence)) == 0)
			{
				return;
			}

			const GameValue TitleScene = Runtime.New(Kind::TitleScene);
			TitleSceneLogic::InitializeTitleScene(Runtime, TitleScene);
			GameLoopLogic::RequestScene(Runtime, TitleScene);
			return;
		}
		default:
		{
			return;
		}
	}
}

bool LogoSequenceLogic::Advance(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(Runtime.Field(Self, FieldId::LogoSequenceCurrentFrame)))
	{
		case 0:
		{
			const GameValue Now = Runtime.GameTime();

			if (LongMath::Compare(LongMath::Subtract(Now, Runtime.Field(Self, FieldId::LogoSequenceFrameTime)),
					DisplayRules::LogoSequenceAdvanceBase) <= 0)
			{
				return false;
			}

			Runtime.SetField(Self, FieldId::LogoSequenceCurrentFrame, 1);
			Runtime.SetField(Self, FieldId::LogoSequenceFrameTime, Runtime.GameTime());
			return false;
		}
		case 2:
		{
			const GameValue Now = Runtime.GameTime();

			if (LongMath::Compare(LongMath::Subtract(Now, Runtime.Field(Self, FieldId::LogoSequenceFrameTime)), 500) <
				0)
			{
				return false;
			}

			for (GameValue Index = 0; Index < 3; Index = IntMath::Add(Index, 1))
			{
				NineSliceLogic::Advance(
					Runtime, Runtime.At(Runtime.Field(Self, FieldId::LogoSequenceNineSlices), Index));
			}

			if (NineSliceLogic::GetFrame(
					Runtime, Runtime.At(Runtime.Field(Self, FieldId::LogoSequenceNineSlices), 2)) != 3)
			{
				return false;
			}

			if (Runtime.Field(Self, FieldId::LogoSequenceFinished) != 0)
			{
				const GameValue Now2 = Runtime.GameTime();
				return LongMath::Compare(LongMath::Subtract(Now2, Runtime.Field(Self, FieldId::LogoSequenceFrameTime)),
						   DisplayRules::LogoSequenceAdvanceBase) > 0;
			}

			Runtime.SetField(Self, FieldId::LogoSequenceFrameTime, Runtime.GameTime());
			Runtime.SetField(Self, FieldId::LogoSequenceFinished, 1);
			return false;
		}
		default:
		{
			return false;
		}
	}
}

void LogoSequenceLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::LogoSequence, __FUNCTION__);

	Runtime.SetStatic(Kind::LogoSequence, Shared::LogoSequenceInitialized, 0);
	Runtime.SetStatic(
		Kind::LogoSequence, Shared::LogoSequenceFrameOffsets, Runtime.LoadTable(GameTables::LogoSequenceFrameOffsets));
}

void LogoSequenceLogic::InitializeLogoSequence(
	Engine& Runtime, GameValue Self, GameValue PositionX, GameValue PositionY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::LogoSequencePositionX, PositionX);
	Runtime.SetField(Self, FieldId::LogoSequencePositionY, PositionY);
	Runtime.SetField(Self, FieldId::LogoSequenceImages, Runtime.Array(Kind::ArrayOfObject, 8));

	try
	{
		Runtime.SetField(Self,
			FieldId::LogoSequenceBackground,
			Runtime.OpenBitmapResource(Runtime.Intern(ResourceNames::PathResImgCmLogobgPng)));

		for (GameValue Index = 0; Index < 8; Index = IntMath::Add(Index, 1))
		{
			const GameValue Images = Runtime.Field(Self, FieldId::LogoSequenceImages);
			const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

			const GameValue TextBuilder = Runtime.AppendNumber(
				Runtime.AppendText(TextBuffer, Runtime.Intern(ResourceNames::PathResImgCmLogo)), Index);
			Runtime.SetAt(Images,
				Index,
				Runtime.OpenBitmapResource(
					Runtime.FinishText(Runtime.AppendText(TextBuilder, Runtime.Intern(ResourceNames::PathPng)))));
		}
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

	const GameValue CreateRows = Runtime.Array(Kind::ArrayOfObject, 3);

	Runtime.SetAt(CreateRows, 0, Runtime.At(Runtime.Field(Self, FieldId::LogoSequenceImages), 5));
	Runtime.SetAt(CreateRows, 1, Runtime.At(Runtime.Field(Self, FieldId::LogoSequenceImages), 6));
	Runtime.SetAt(CreateRows, 2, Runtime.At(Runtime.Field(Self, FieldId::LogoSequenceImages), 7));
	Runtime.SetField(Self, FieldId::LogoSequenceNineSlices, Runtime.Array(Kind::ArrayOfObject, 3));
	const GameValue NineSlices = Runtime.Field(Self, FieldId::LogoSequenceNineSlices);
	const GameValue NineSlice = Runtime.New(Kind::NineSlice);
	const GameValue CreateEntry = Runtime.At(Runtime.Field(Self, FieldId::LogoSequenceImages), 0);
	NineSliceLogic::InitializeNineSlice(Runtime,
		NineSlice,
		CreateEntry,
		CreateRows,
		Runtime.At(Runtime.Field(Self, FieldId::LogoSequenceImages), 2),
		0,
		16);
	Runtime.SetAt(NineSlices, 0, NineSlice);
	const GameValue NineSlices2 = Runtime.Field(Self, FieldId::LogoSequenceNineSlices);
	const GameValue NineSlice2 = Runtime.New(Kind::NineSlice);
	const GameValue CreateEntry2 = Runtime.At(Runtime.Field(Self, FieldId::LogoSequenceImages), 2);
	NineSliceLogic::InitializeNineSlice(Runtime,
		NineSlice2,
		CreateEntry2,
		CreateRows,
		Runtime.At(Runtime.Field(Self, FieldId::LogoSequenceImages), 3),
		1,
		20);
	Runtime.SetAt(NineSlices2, 1, NineSlice2);
	const GameValue NineSlices3 = Runtime.Field(Self, FieldId::LogoSequenceNineSlices);
	const GameValue NineSlice3 = Runtime.New(Kind::NineSlice);
	const GameValue CreateEntry3 = Runtime.At(Runtime.Field(Self, FieldId::LogoSequenceImages), 1);
	NineSliceLogic::InitializeNineSlice(Runtime,
		NineSlice3,
		CreateEntry3,
		CreateRows,
		Runtime.At(Runtime.Field(Self, FieldId::LogoSequenceImages), 4),
		2,
		24);
	Runtime.SetAt(NineSlices3, 2, NineSlice3);
	Runtime.SetField(Self, FieldId::LogoSequenceFrameTime, Runtime.GameTime());
}

bool LogoSequenceLogic::IsComplete(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::LogoSequenceCurrentFrame) != 1)
	{
		return false;
	}

	Runtime.SetField(Self, FieldId::LogoSequenceCurrentFrame, 2);
	return true;
}

void LogoSequenceLogic::Render(Engine& Runtime, GameValue Self, GameValue Canvas)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetBrushColor(Canvas, RenderColors::Black);
	const GameValue PositionX = Runtime.Field(Self, FieldId::LogoSequencePositionX);
	Runtime.FillRectangle(Canvas, 0, 0, PositionX, Runtime.Field(Self, FieldId::LogoSequencePositionY));

	const int FrameNumber = int(Runtime.Field(Self, FieldId::LogoSequenceCurrentFrame));

	if (FrameNumber == 0 || FrameNumber == 1)
	{
		const GameValue Width = Runtime.Field(Self, FieldId::LogoSequencePositionX);
		const GameValue Height = Runtime.Field(Self, FieldId::LogoSequencePositionY);
		Runtime.DrawImage(Canvas, Runtime.Field(Self, FieldId::LogoSequenceLogo), Width / 2, Height / 2, 3);

		if (!Runtime.Field(Self, FieldId::LogoSequenceCurrentFrame))
		{
			return;
		}

		const GameValue Top = Height - LayoutRules::MusicPromptBottomOffset;
		const GameValue Inset = LayoutRules::MusicPromptInset;
		Runtime.SetBrushColor(Canvas, RenderColors::RgbAA8D60);
		Runtime.FillRectangle(Canvas, Inset, Top, Width - Inset * 2, 57);
		Runtime.SetBrushColor(Canvas, RenderColors::Rgb1C0201);
		Runtime.FillRectangle(Canvas, Inset + 1, Top + 1, Width - Inset * 2 - 2, 55);
		Runtime.SetBrushColor(Canvas, RenderColors::Rgb4E291A);
		Runtime.FillRectangle(Canvas, Inset + 8, Top + 28, Width - Inset * 2 - 16, 1);
		Runtime.FillRectangle(Canvas, Width / 2, Top + 34, 1, 16);
		Runtime.SetBrushColor(Canvas, RenderColors::RgbFED677);
		Runtime.DrawTextLine(Canvas, Runtime.Intern(GameMessages::LogoSequenceRenderLabel), Width / 2, Top + 8, 17);
		Runtime.SetBrushColor(Canvas, RenderColors::White);
		Runtime.DrawTextLine(
			Canvas, Runtime.Hint(GameMessages::LogoSequenceRenderLabel2), (Width + 2 * Inset) / 4, Top + 36, 17);
		Runtime.DrawTextLine(
			Canvas, Runtime.Hint(GameMessages::LogoSequenceRenderLabel3), (3 * Width - 2 * Inset) / 4, Top + 36, 17);
		return;
	}
	else if (FrameNumber == 2)
	{
		const GameValue PositionX2 = IntMath::ShiftRight(Runtime.Field(Self, FieldId::LogoSequencePositionX), 1);
		const GameValue PositionX3 = IntMath::ShiftRight(Runtime.Field(Self, FieldId::LogoSequencePositionY), 1);
		Runtime.DrawImage(Canvas, Runtime.Field(Self, FieldId::LogoSequenceBackground), PositionX2, PositionX3, 3);

		for (GameValue Index = 0; Index < 3; Index = IntMath::Add(Index, 1))
		{
			const GameValue NineSliceEntry = Runtime.At(Runtime.Field(Self, FieldId::LogoSequenceNineSlices), Index);
			NineSliceLogic::Render(Runtime,
				NineSliceEntry,
				Canvas,
				IntMath::Add(PositionX2,
					Runtime.At(Runtime.Static(Kind::LogoSequence, Shared::LogoSequenceFrameOffsets), Index)),
				PositionX3);
		}

		return;
	}

	return;
}

void LogoSequenceLogic::SetLogo(Engine& Runtime, GameValue Self, GameValue SpriteImage)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::LogoSequenceLogo, SpriteImage);
}

bool LogoSequenceLogic::StartAudio(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::LogoSequenceCurrentFrame) != 1)
	{
		return false;
	}

	try
	{
		const GameValue ResourceOwner = Runtime.New(Kind::Class);
		const GameValue Stream =
			Runtime.OpenResource(ResourceOwner, Runtime.Intern(ResourceNames::PathResImgCmSoundMid));
		Runtime.SetField(Self,
			FieldId::LogoSequencePlayer,
			Runtime.CreatePlayer(Stream, Runtime.Intern(GameMessages::MusicPlayerPlayLabel)));
		Runtime.PrefetchPlayer(Runtime.Field(Self, FieldId::LogoSequencePlayer));
		Runtime.PreparePlayer(Runtime.Field(Self, FieldId::LogoSequencePlayer));
		Runtime.SetLoopCount(Runtime.Field(Self, FieldId::LogoSequencePlayer), 1);
		Runtime.StartPlayer(Runtime.Field(Self, FieldId::LogoSequencePlayer));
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

	Runtime.SetField(Self, FieldId::LogoSequenceCurrentFrame, 2);
	return true;
}

void MissionSceneLogic::InitializeMissionScene(
	Engine& Runtime, GameValue Self, GameValue MovementTarget, GameValue MissionSceneIndex, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	StorySceneLogic::InitializeStoryScene(Runtime, Self, MissionSceneIndex, 1);
	Runtime.SetField(Self, FieldId::MissionSceneMovementTarget, MovementTarget);
}

void MissionSceneLogic::PrepareStory(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue MovementTarget =
		MovementTargetLogic::ResolveRoom(Runtime, Runtime.Field(Self, FieldId::MissionSceneMovementTarget));
	static_cast<void>(MovementTargetLogic::SetTravelFlag(Runtime, MovementTarget, 1));
	GameLoopLogic::RequestScene(Runtime, MovementTarget);
}

void NextSceneLogic::InitializeNextScene(
	Engine& Runtime, GameValue Self, GameValue MovementTarget, GameValue SpawnX, GameValue, GameValue StageIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	StorySceneLogic::InitializeStoryScene(Runtime, Self, SpawnX, 0);
	Runtime.SetField(Self, FieldId::NextSceneMovementTarget, MovementTarget);
	Runtime.SetField(Self, FieldId::NextSceneStageIndex, StageIndex);
}

void NextSceneLogic::PrepareStory(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue MovementTargetA = Runtime.Field(Self, FieldId::NextSceneMovementTarget);
	GameLoopLogic::RequestScene(Runtime,
		MovementTargetLogic::SelectRoom2(Runtime, MovementTargetA, Runtime.Field(Self, FieldId::NextSceneStageIndex)));
}

void StageEntrySceneLogic::InitializeStageEntryScene(
	Engine& Runtime, GameValue Self, GameValue StagePicker, GameValue StageEntrySceneIndex, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	StorySceneLogic::InitializeStoryScene(Runtime, Self, StageEntrySceneIndex, 1);
	Runtime.SetField(Self, FieldId::StageEntrySceneStagePicker, StagePicker);
}

void StageEntrySceneLogic::PrepareStory(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue StageOrder =
		StagePickerLogic::GetStageOrder(Runtime, Runtime.Field(Self, FieldId::StageEntrySceneStagePicker));
	GameLoopLogic::RequestScene(Runtime,
		MovementTargetLogic::CreateMovementTarget(Runtime,
			Runtime.At(StageOrder,
				StagePickerLogic::GetStageIndex(Runtime, Runtime.Field(Self, FieldId::StageEntrySceneStagePicker)))));
}

void TitleSceneLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	DrawingContextLogic::SetColor(Runtime, Context, RenderColors::Black);
	const GameValue ScreenWidth = GameLoopLogic::ScreenWidth(Runtime);
	DrawingContextLogic::FillRectangle(Runtime, Context, 0, 0, ScreenWidth, GameLoopLogic::ScreenHeight(Runtime));
	DrawingContextLogic::DrawImage(Runtime, Context, Runtime.Field(Self, FieldId::TitleSceneBackground), 0, 0, 0);

	if (Runtime.Static(Kind::TitleScene, Shared::TitleSceneStarted) != 0)
	{
		if (Runtime.Field(Self, FieldId::TitleSceneInputStep) > 0)
		{
			return;
		}

		if (Runtime.Remainder(Runtime.Static(Kind::GameLoop, Shared::GameLoopFrameNumber), 8) >= 4)
		{
			return;
		}

		const GameValue PressAnyKey = Runtime.Field(Self, FieldId::TitleScenePressAnyKey);
		DrawingContextLogic::DrawImage(Runtime,
			Context,
			PressAnyKey,
			IntMath::ShiftRight(GameLoopLogic::ScreenWidth(Runtime), 1),
			LayoutRules::TitleSceneDrawImageY,
			3);
		return;
	}

	if (Runtime.Field(Self, FieldId::TitleSceneActionIndex) > 0)
	{
		const GameValue ActionIndex = IntMath::Subtract(280, Runtime.Field(Self, FieldId::TitleSceneActionIndex));
		const GameValue ScreenWidth2 = GameLoopLogic::ScreenWidth(Runtime);
		InterfaceSkinLogic::Draw7(Runtime,
			Context,
			0,
			ActionIndex,
			ScreenWidth2,
			IntMath::ShiftLeft(Runtime.Field(Self, FieldId::TitleSceneActionIndex), 1));
		DrawingContextLogic::SetColor(Runtime, Context, RenderColors::RgbAA8D60);
		const GameValue ActionIndex2 = IntMath::Subtract(280, Runtime.Field(Self, FieldId::TitleSceneActionIndex));
		const GameValue ScreenWidth3 = GameLoopLogic::ScreenWidth(Runtime);
		DrawingContextLogic::DrawLine(Runtime,
			Context,
			0,
			ActionIndex2,
			ScreenWidth3,
			IntMath::Subtract(280, Runtime.Field(Self, FieldId::TitleSceneActionIndex)));
		const GameValue ActionIndex3 = IntMath::Add(280, Runtime.Field(Self, FieldId::TitleSceneActionIndex));
		const GameValue ScreenWidth4 = GameLoopLogic::ScreenWidth(Runtime);
		DrawingContextLogic::DrawLine(Runtime,
			Context,
			0,
			ActionIndex3,
			ScreenWidth4,
			IntMath::Add(280, Runtime.Field(Self, FieldId::TitleSceneActionIndex)));
	}

	if (Runtime.Field(Self, FieldId::TitleSceneActionIndex) < 12)
	{
		return;
	}

	const GameValue Entries = Runtime.Static(Kind::TitleScene, Shared::TitleSceneMenuText);
	const GameValue Selected = Runtime.Field(Self, FieldId::TitleSceneSelection);
	const GameValue Center = GameLoopLogic::ScreenWidth(Runtime) / 2;
	const GameValue Row = LayoutRules::TitleSceneDrawRegionY;
	DrawingContextLogic::DrawStyledText(Runtime,
		Context,
		Runtime.At(Entries, Selected),
		RenderColors::Rgb1C0201,
		RenderColors::RgbFED677,
		Center,
		Row,
		3);

	const GameValue Count = Runtime.Length(Entries);

	for (GameValue Index = 0; Index < Count; ++Index)
	{
		const GameValue Left = Center + (Index * 2 - Count) * 5;
		DrawingContextLogic::SetColor(
			Runtime, Context, Index == Selected ? RenderColors::RgbFED677 : RenderColors::Rgb804040);
		DrawingContextLogic::FillRectangle(Runtime, Context, Left + 2, Row + 20, 6, 2);
	}

	const GameValue Remainder =
		Runtime.Remainder(Runtime.Static(Kind::GameLoop, Shared::GameLoopFrameNumber), 8) < 4 ? 0 : 8;
	const GameValue Arrow = Runtime.Field(Self, FieldId::TitleSceneArrow);
	DrawingContextLogic::DrawTransformedImage(Runtime,
		Context,
		Arrow,
		2,
		IntMath::ShiftRight(
			IntMath::Subtract(IntMath::Subtract(GameLoopLogic::ScreenWidth(Runtime), 96), Remainder), 1),
		LayoutRules::TitleSceneDrawTransformedImageY,
		3);
	const GameValue Arrow2 = Runtime.Field(Self, FieldId::TitleSceneArrow);
	DrawingContextLogic::DrawImage(Runtime,
		Context,
		Arrow2,
		IntMath::ShiftRight(IntMath::Add(IntMath::Add(GameLoopLogic::ScreenWidth(Runtime), 96), Remainder), 1),
		LayoutRules::TitleSceneDrawImageY,
		3);
}

bool TitleSceneLogic::HandleKey(Engine& Runtime, GameValue Self, GameValue Button)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Static(Kind::TitleScene, Shared::TitleSceneStarted) != 0)
	{
		if (Runtime.Field(Self, FieldId::TitleSceneInputStep) > 0)
		{
			return true;
		}

		Runtime.SetStatic(Kind::TitleScene, Shared::TitleSceneStarted, 0);
		return true;
	}

	if (Runtime.Field(Self, FieldId::TitleSceneActionIndex) < 12)
	{
		return true;
	}

	const int ButtonCode = int(Button);

	if (ButtonCode == 4 || ButtonCode == 4096)
	{
		if (Runtime.Field(Self, FieldId::TitleSceneSelection) > 0)
		{
			Runtime.SetField(Self,
				FieldId::TitleSceneSelection,
				IntMath::Subtract(Runtime.Field(Self, FieldId::TitleSceneSelection), 1));
			return true;
		}

		Runtime.SetField(Self,
			FieldId::TitleSceneSelection,
			IntMath::Subtract(Runtime.Length(Runtime.Static(Kind::TitleScene, Shared::TitleSceneMenuText)), 1));
		return true;
	}
	else if (ButtonCode == 8 || ButtonCode == 16384)
	{
		const GameValue Selection = Runtime.Field(Self, FieldId::TitleSceneSelection);

		if (Selection <
			IntMath::Subtract(Runtime.Length(Runtime.Static(Kind::TitleScene, Shared::TitleSceneMenuText)), 1))
		{
			Runtime.SetField(
				Self, FieldId::TitleSceneSelection, IntMath::Add(Runtime.Field(Self, FieldId::TitleSceneSelection), 1));
		}
		else
		{
			Runtime.SetField(Self, FieldId::TitleSceneSelection, 0);
		}

		return true;
	}
	else if (ButtonCode == 16 || ButtonCode == 32 || ButtonCode == 8192)
	{
		switch (int(Runtime.Field(Self, FieldId::TitleSceneSelection)))
		{
			case 0:
			{
				const GameValue HeroPicker = Runtime.New(Kind::HeroPicker);
				HeroPickerLogic::InitializeHeroPicker(Runtime, HeroPicker, 0);
				static_cast<void>(PanelStackLogic::AddPanel(Runtime, Self, HeroPicker));
				return true;
			}
			case 1:
			{
				const GameValue LoadSlotPanel = Runtime.New(Kind::LoadSlotPanel);
				LoadSlotPanelLogic::InitializeLoadSlotPanel(Runtime, LoadSlotPanel, 0);
				SceneLogic::OpenPanel(Runtime, Self, LoadSlotPanel);
				return true;
			}
			case 2:
			{
				const GameValue VolumePanel = Runtime.New(Kind::VolumePanel);
				VolumePanelLogic::InitializeVolumePanel(Runtime, VolumePanel);
				static_cast<void>(PanelStackLogic::AddPanel(Runtime, Self, VolumePanel));
				return true;
			}
			case 3:
			{
				const GameValue HelpPanel = Runtime.New(Kind::HelpPanel);
				HelpPanelLogic::InitializeHelpPanel(Runtime, HelpPanel);
				static_cast<void>(PanelStackLogic::AddPanel(Runtime, Self, HelpPanel));
				return true;
			}
			case 4:
			{
				const GameValue AboutPanel = Runtime.New(Kind::AboutPanel);
				AboutPanelLogic::InitializeAboutPanel(Runtime, AboutPanel);
				static_cast<void>(PanelStackLogic::AddPanel(Runtime, Self, AboutPanel));
				return true;
			}
			case 5:
			{
				const GameValue Exit = Runtime.New(Kind::ExitAction);
				ChoiceActionLogic::InitializeChoiceAction(
					Runtime, Exit, Runtime.Intern(GameMessages::TitleConfirmExit), 1);
				SceneLogic::OpenPanel(Runtime, Self, Exit);
				return true;
			}
			default:
			{
				return true;
			}
		}
	}
	else if (ButtonCode == 64)
	{
		return true;
	}
	else
	{
		return true;
	}
}

void TitleSceneLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::TitleScene, __FUNCTION__);

	Runtime.SetStatic(Kind::TitleScene, Shared::TitleSceneMenuText, Runtime.LoadTable(GameTables::TitleSceneMenuText));
	Runtime.SetStatic(Kind::TitleScene, Shared::TitleSceneStarted, 1);
	const GameValue Bytes = Runtime.LoadTable(GameTables::TitleSceneDefaultsRow);
}

void TitleSceneLogic::InitializeTitleScene(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	SceneLogic::InitializeScene(Runtime, Self);
	Runtime.SetField(Self, FieldId::TitleSceneActionIndex, 0);

	if (Runtime.Static(Kind::TitleScene, Shared::TitleSceneStarted) != 0)
	{
		Runtime.SetField(Self, FieldId::TitleSceneInputStep, 1);
		Runtime.SetField(Self, FieldId::TitleSceneAnimationTicks, CombatRules::TitleSceneAnimationTicks);
		Runtime.SetField(Self, FieldId::TitleSceneActionIndex, 0);
	}
	else
	{
		Runtime.SetField(Self, FieldId::TitleSceneInputStep, 0);
		Runtime.SetField(Self, FieldId::TitleSceneAnimationTicks, 0);
		Runtime.SetField(Self, FieldId::TitleSceneActionIndex, 12);
	}

	GameValue Matches = 0;

	for (GameValue Index = 0; Index < Runtime.Static(Kind::SaveGame, Shared::SaveGameInitialSlot);
		Index = IntMath::Add(Index, 1))
	{
		if (SaveGameLogic::ClassAtSlot(Runtime, Index) >= 0)
		{
			Matches = 1;
		}
	}

	if (Matches == 0)
	{
		return;
	}

	Runtime.SetField(Self, FieldId::TitleSceneSelection, 1);
}

void TitleSceneLogic::LoadStep(Engine& Runtime, GameValue Self, GameValue StepIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(StepIndex))
	{
		case 1:
		{
			Runtime.SetField(Self,
				FieldId::TitleSceneBackground,
				GameLoopLogic::LoadBitmapResource(
					Runtime, Runtime.Intern(ResourceNames::PathResImgCoverBackgroundPng)));
			Runtime.SetField(Self,
				FieldId::TitleScenePressAnyKey,
				GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgCoverAnykeyPng)));
			return;
		}
		case 3:
		{
			Runtime.SetField(Self,
				FieldId::TitleSceneArrow,
				GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgCoverArrowPng)));
			return;
		}
		case 4:
		{
			return;
		}
		case 5:
		{
			Runtime.SetField(Self,
				FieldId::TitleSceneAnimatedObjects,
				Runtime.Array(Kind::ArrayOfObject,
					Runtime.Length(Runtime.Static(Kind::SaveGame, Shared::SaveGamePreviewImages))));
			return;
		}
		case 8:
		{
			for (GameValue RowIndex = 0;
				RowIndex < Runtime.Length(Runtime.Field(Self, FieldId::TitleSceneAnimatedObjects));
				RowIndex = IntMath::Add(RowIndex, 1))
			{
				const GameValue AnimatedObjects = Runtime.Field(Self, FieldId::TitleSceneAnimatedObjects);
				const GameValue AnimatedObject = Runtime.New(Kind::AnimatedObject);
				AnimatedObjectLogic::InitializeAnimatedObject(Runtime,
					AnimatedObject,
					Runtime.At(Runtime.Static(Kind::SaveGame, Shared::SaveGamePreviewImages), RowIndex),
					0,
					0,
					0);
				Runtime.SetAt(AnimatedObjects, RowIndex, AnimatedObject);
				Behavior::AnimatedObjectOnAttach(
					Runtime, Runtime.At(Runtime.Field(Self, FieldId::TitleSceneAnimatedObjects), RowIndex));
			}

			return;
		}
		case 9:
		{
			GameLoopLogic::SelectMusic(Runtime, GameLoopLogic::Instance(Runtime), 0);
			return;
		}
		default:
		{
			return;
		}
	}
}

void TitleSceneLogic::OnSceneEvent(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::TitleSceneAnimatedObjects) != 0)
	{
		for (GameValue RowIndex = 0; RowIndex < Runtime.Length(Runtime.Field(Self, FieldId::TitleSceneAnimatedObjects));
			RowIndex = IntMath::Add(RowIndex, 1))
		{
			if (Runtime.At(Runtime.Field(Self, FieldId::TitleSceneAnimatedObjects), RowIndex) != 0)
			{
				Behavior::AnimatedObjectOnDetach(
					Runtime, Runtime.At(Runtime.Field(Self, FieldId::TitleSceneAnimatedObjects), RowIndex));
			}
		}

		Runtime.SetField(Self, FieldId::TitleSceneAnimatedObjects, 0);
	}

	Runtime.SetField(Self, FieldId::TitleSceneBackground, 0);
}

void TitleSceneLogic::OnTick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Static(Kind::TitleScene, Shared::TitleSceneStarted) != 0)
	{
		if (Runtime.Field(Self, FieldId::TitleSceneAnimationTicks) > 0)
		{
			Runtime.SetField(Self,
				FieldId::TitleSceneAnimationTicks,
				IntMath::Subtract(Runtime.Field(Self, FieldId::TitleSceneAnimationTicks), 1));
			return;
		}

		if (Runtime.Field(Self, FieldId::TitleSceneInputStep) <= 0)
		{
			return;
		}

		Runtime.SetField(Self,
			FieldId::TitleSceneInputStep,
			IntMath::Subtract(Runtime.Field(Self, FieldId::TitleSceneInputStep), 1));
		return;
	}

	if (Runtime.Field(Self, FieldId::TitleSceneActionIndex) >= 12)
	{
		return;
	}

	Runtime.SetField(
		Self, FieldId::TitleSceneActionIndex, IntMath::Add(Runtime.Field(Self, FieldId::TitleSceneActionIndex), 4));
}

bool TitleSceneLogic::PointerDown(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Static(Kind::TitleScene, Shared::TitleSceneStarted) != 0)
	{
		if (Runtime.Field(Self, FieldId::TitleSceneInputStep) > 0)
		{
			return true;
		}

		Runtime.SetStatic(Kind::TitleScene, Shared::TitleSceneStarted, 0);
		return true;
	}

	if (Runtime.Field(Self, FieldId::TitleSceneActionIndex) < 12)
	{
		return true;
	}

	const GameValue ScaledValue = IntMath::ShiftRight(GameLoopLogic::ScreenWidth(Runtime), 1);
	const GameValue Difference = IntMath::Subtract(GameLoopLogic::ScreenHeight(Runtime), 16);
	GameValue Index = IntMath::Subtract(Difference,
		IntMath::Multiply(Runtime.Length(Runtime.Static(Kind::TitleScene, Shared::TitleSceneMenuText)), 24));

	for (GameValue RowIndex = 0;
		RowIndex < Runtime.Length(Runtime.Static(Kind::TitleScene, Shared::TitleSceneMenuText));
		RowIndex = IntMath::Add(RowIndex, 1))
	{
		if (TextLayoutLogic::AbsoluteValue(Runtime, IntMath::Subtract(ScaledValue, PointerX)) <= 80 &&
			TextLayoutLogic::AbsoluteValue(Runtime, IntMath::Subtract(Index, PointerY)) <= 12)
		{
			if (Runtime.Field(Self, FieldId::TitleSceneSelection) != RowIndex)
			{
				Runtime.SetField(Self, FieldId::TitleSceneSelection, RowIndex);
			}
			else
			{
				static_cast<void>(TitleSceneLogic::HandleKey(Runtime, Self, 16));
			}
		}

		Index = IntMath::Add(Index, 24);
	}

	return true;
}

bool TitleSceneLogic::PointerUp(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Static(Kind::TitleScene, Shared::TitleSceneStarted) != 0)
	{
		return true;
	}

	if (Runtime.Field(Self, FieldId::TitleSceneActionIndex) < 12)
	{
		return true;
	}

	const GameValue ScaledValue = IntMath::ShiftRight(GameLoopLogic::ScreenWidth(Runtime), 1);
	const GameValue Difference = IntMath::Subtract(GameLoopLogic::ScreenHeight(Runtime), 16);
	GameValue Index = IntMath::Subtract(Difference,
		IntMath::Multiply(Runtime.Length(Runtime.Static(Kind::TitleScene, Shared::TitleSceneMenuText)), 24));

	for (GameValue RowIndex = 0;
		RowIndex < Runtime.Length(Runtime.Static(Kind::TitleScene, Shared::TitleSceneMenuText));
		RowIndex = IntMath::Add(RowIndex, 1))
	{
		if ((TextLayoutLogic::AbsoluteValue(Runtime, IntMath::Subtract(ScaledValue, PointerX)) <= 80) &&
			(TextLayoutLogic::AbsoluteValue(Runtime, IntMath::Subtract(Index, PointerY)) <= 12) &&
			(Runtime.Field(Self, FieldId::TitleSceneSelection) != RowIndex))
		{
			Runtime.SetField(Self, FieldId::TitleSceneSelection, RowIndex);
		}

		Index = IntMath::Add(Index, 24);
	}

	return true;
}

void TravelSceneLogic::CreateMovement(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Movement = Runtime.New(Kind::Movement);
	MovementLogic::InitializeMovement(Runtime, Movement, 1);
	GameLoopLogic::RequestScene(Runtime, Movement);
}

void TravelSceneLogic::InitializeTravelScene(
	Engine& Runtime, GameValue Self, GameValue IncomingMovement, GameValue TravelSceneIndex, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	StorySceneLogic::InitializeStoryScene(Runtime, Self, TravelSceneIndex, 1);
}

void WorldMapSceneLogic::CreateCombatAura(Engine& Runtime, GameValue Self, GameValue OffsetX, GameValue OffsetY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ActorGroupE = Runtime.Field(Self, FieldId::WorldMapSceneActorGroup);
	const GameValue CombatAura = Runtime.New(Kind::CombatAura);
	CombatAuraLogic::InitializeCombatAura(Runtime, CombatAura, OffsetX, 0, OffsetY);
	static_cast<void>(ActorGroupLogic::SelectWorldObject(Runtime, ActorGroupE, CombatAura));
}

void WorldMapSceneLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue WorldImage = Runtime.Field(Self, FieldId::WorldMapSceneWorldImage);
	const GameValue MapX = IntMath::Subtract(0, Runtime.Field(Self, FieldId::WorldMapSceneMapX));
	DrawingContextLogic::DrawImage(
		Runtime, Context, WorldImage, MapX, IntMath::Subtract(0, Runtime.Field(Self, FieldId::WorldMapSceneMapY)), 0);
	const GameValue StageMarkers = Runtime.Static(Kind::WorldMapScene, Shared::WorldMapSceneStageMarkers);
	const GameValue FrameNumber = Runtime.Static(Kind::GameLoop, Shared::GameLoopFrameNumber);
	const GameValue StageMarkerEntry = Runtime.At(StageMarkers,
		Runtime.Remainder(
			FrameNumber, Runtime.Length(Runtime.Static(Kind::WorldMapScene, Shared::WorldMapSceneStageMarkers))));
	const GameValue FlagImage = Runtime.Field(Self, FieldId::WorldMapSceneFlagImage);
	const GameValue DrawPart = IntMath::Multiply(StageMarkerEntry, 21);
	const GameValue InstanceEntry = Runtime.At(
		Runtime.At(
			Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextMapCoordinates),
			0),
		0);
	const GameValue AdjustedInstanceEntry =
		IntMath::Subtract(InstanceEntry, Runtime.Field(Self, FieldId::WorldMapSceneMapX));
	const GameValue InstanceEntry2 = Runtime.At(
		Runtime.At(
			Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextMapCoordinates),
			0),
		1);
	DrawingContextLogic::DrawRegion(Runtime,
		Context,
		FlagImage,
		DrawPart,
		0,
		21,
		15,
		0,
		AdjustedInstanceEntry,
		IntMath::Subtract(InstanceEntry2, Runtime.Field(Self, FieldId::WorldMapSceneMapY)),
		36);

	for (GameValue DrawPart2 = 1;
		DrawPart2 < Runtime.Length(Runtime.Field(
						Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextMapNames));
		DrawPart2 = IntMath::Add(DrawPart2, 1))
	{
		if (Runtime.At(Runtime.Field(Self, FieldId::WorldMapSceneUnlockedStages), DrawPart2) == 0)
		{
			const GameValue FlagImage2 = Runtime.Field(Self, FieldId::WorldMapSceneFlagImage);
			const GameValue DrawPart3 = IntMath::Multiply(StageMarkerEntry, 21);
			const GameValue InstanceEntry3 =
				Runtime.At(Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance),
										  FieldId::GameTextMapCoordinates),
							   DrawPart2),
					0);
			const GameValue AdjustedInstanceEntry3 =
				IntMath::Subtract(InstanceEntry3, Runtime.Field(Self, FieldId::WorldMapSceneMapX));
			const GameValue InstanceEntry4 =
				Runtime.At(Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance),
										  FieldId::GameTextMapCoordinates),
							   DrawPart2),
					1);
			DrawingContextLogic::DrawRegion(Runtime,
				Context,
				FlagImage2,
				DrawPart3,
				0,
				21,
				15,
				0,
				AdjustedInstanceEntry3,
				IntMath::Subtract(InstanceEntry4, Runtime.Field(Self, FieldId::WorldMapSceneMapY)),
				36);
		}
	}

	const GameValue ActorGroupE = Runtime.Field(Self, FieldId::WorldMapSceneActorGroup);
	Behavior::WorldObjectDraw(Runtime, ActorGroupE, Context, Runtime.Field(Self, FieldId::WorldMapSceneRangeMath));
	MapImagesLogic::Draw(Runtime, Runtime.Field(Self, FieldId::WorldMapSceneMapImages), Context);

	if (Runtime.Field(Self, FieldId::WorldMapSceneSelectedStage) >= 0)
	{
		if (Runtime.Field(Self, FieldId::WorldMapSceneAnimationTicks) < 98)
		{
			Runtime.SetField(Self,
				FieldId::WorldMapSceneAnimationTicks,
				std::min<GameValue>(98, IntMath::Add(Runtime.Field(Self, FieldId::WorldMapSceneAnimationTicks), 16)));
		}
	}
	else
	{
		if (Runtime.Field(Self, FieldId::WorldMapSceneAnimationTicks) > 0)
		{
			Runtime.SetField(Self,
				FieldId::WorldMapSceneAnimationTicks,
				std::max<GameValue>(
					0, IntMath::Subtract(Runtime.Field(Self, FieldId::WorldMapSceneAnimationTicks), 16)));
		}
	}

	if (Runtime.Field(Self, FieldId::WorldMapSceneAnimationTicks) > 0)
	{
		const GameValue Index = IntMath::ShiftRight(GameLoopLogic::ScreenWidth(Runtime), 1);
		const GameValue CaptureClip = DrawingContextLogic::CaptureClip(Runtime, Context);
		const GameValue AdjustedIndex =
			IntMath::Subtract(Index, Runtime.Field(Self, FieldId::WorldMapSceneAnimationTicks));
		DrawingContextLogic::SetClip(Runtime,
			Context,
			AdjustedIndex,
			LayoutRules::WorldMapSceneDrawSetClipY,
			Runtime.Field(Self, FieldId::WorldMapSceneAnimationTicks),
			LayoutRules::WorldMapSceneDrawSetClipHeight);
		const GameValue StageLabels = Runtime.Field(Self, FieldId::WorldMapSceneStageLabels);
		DrawingContextLogic::DrawImage(Runtime,
			Context,
			StageLabels,
			IntMath::Subtract(Index, Runtime.Field(Self, FieldId::WorldMapSceneAnimationTicks)),
			LayoutRules::WorldMapSceneDrawImageY,
			20);
		DrawingContextLogic::SetClip(Runtime,
			Context,
			Index,
			LayoutRules::WorldMapSceneDrawSetClipY,
			Runtime.Field(Self, FieldId::WorldMapSceneAnimationTicks),
			LayoutRules::WorldMapSceneDrawSetClipHeight);
		const GameValue StageLabels2 = Runtime.Field(Self, FieldId::WorldMapSceneStageLabels);
		DrawingContextLogic::DrawTransformedImage(Runtime,
			Context,
			StageLabels2,
			2,
			IntMath::Add(Index, Runtime.Field(Self, FieldId::WorldMapSceneAnimationTicks)),
			LayoutRules::WorldMapSceneDrawTransformedImageY,
			24);
		DrawingContextLogic::RestoreClip(Runtime, Context, CaptureClip);
	}

	if (Runtime.Field(Self, FieldId::WorldMapSceneAnimationTicks) >= 98 &&
		Runtime.Field(Self, FieldId::WorldMapSceneSelectedStage) >= 0)
	{
		const GameValue Instance =
			Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextMapNames);
		const GameValue SelectedStageEntry =
			Runtime.At(Instance, Runtime.Field(Self, FieldId::WorldMapSceneSelectedStage));
		DrawingContextLogic::DrawStyledText(Runtime,
			Context,
			SelectedStageEntry,
			RenderColors::RgbAA8D60,
			RenderColors::RgbE8D2AF,
			IntMath::ShiftRight(GameLoopLogic::ScreenWidth(Runtime), 1),
			LayoutRules::WorldMapSceneDrawStyledTextY,
			33);
	}

	if (ItemRewardsLogic::RewardType(Runtime, SaveGameLogic::ReadItemRewards(Runtime)) == -1)
	{
		return;
	}

	const GameValue RewardParameter =
		ItemRewardsLogic::RewardParameter(Runtime, SaveGameLogic::ReadItemRewards(Runtime), 0);
	GameValue Index2 = 0;

	if (ItemRewardsLogic::RewardType(Runtime, SaveGameLogic::ReadItemRewards(Runtime)) > 0 &&
		ItemRewardsLogic::RewardType(Runtime, SaveGameLogic::ReadItemRewards(Runtime)) < 4)
	{
		Index2 = Runtime.At(
			Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextStageProgress),
			RewardParameter);
	}

	const GameValue AnimatedObjectH = Runtime.Field(Self, FieldId::WorldMapSceneAnimatedObject);
	const GameValue InstanceEntry5 = Runtime.At(
		Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextMapMarkers),
			Index2),
		0);
	Behavior::WorldObjectSetPosition(Runtime,
		AnimatedObjectH,
		InstanceEntry5,
		0,
		Runtime.At(Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance),
								  FieldId::GameTextMapMarkers),
					   Index2),
			1));
	Behavior::AnimatedObjectTick(Runtime, Runtime.Field(Self, FieldId::WorldMapSceneAnimatedObject));
	const GameValue AnimatedObjectH2 = Runtime.Field(Self, FieldId::WorldMapSceneAnimatedObject);
	Behavior::WorldObjectDraw(Runtime, AnimatedObjectH2, Context, Runtime.Field(Self, FieldId::WorldMapSceneRangeMath));
}

GameValue WorldMapSceneLogic::GetMapX(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::WorldMapSceneMapX);
}

GameValue WorldMapSceneLogic::GetMapY(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.Field(Self, FieldId::WorldMapSceneMapY);
}

bool WorldMapSceneLogic::HandleHeldKey(Engine& Runtime, GameValue Self, GameValue Button)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const int ButtonCode = int(Button);

	if (ButtonCode == 1 || ButtonCode == 1024)
	{
		MapImagesLogic::SelectStage(Runtime, Runtime.Field(Self, FieldId::WorldMapSceneMapImages), 0, -8);
		return true;
	}
	else if (ButtonCode == 2 || ButtonCode == 65536)
	{
		MapImagesLogic::SelectStage(Runtime, Runtime.Field(Self, FieldId::WorldMapSceneMapImages), 0, 8);
		return true;
	}
	else if (ButtonCode == 4 || ButtonCode == 4096)
	{
		MapImagesLogic::SelectStage(Runtime, Runtime.Field(Self, FieldId::WorldMapSceneMapImages), -8, 0);
		return true;
	}
	else if (ButtonCode == 8 || ButtonCode == 16384)
	{
		MapImagesLogic::SelectStage(Runtime, Runtime.Field(Self, FieldId::WorldMapSceneMapImages), 8, 0);
		return true;
	}
	else
	{
		return true;
	}
}

bool WorldMapSceneLogic::HandleKey(Engine& Runtime, GameValue Self, GameValue Button)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const int ButtonCode = int(Button);

	if (ButtonCode == 16 || ButtonCode == 32 || ButtonCode == 8192)
	{
		if (Runtime.Field(Self, FieldId::WorldMapSceneSelectedStage) < 0)
		{
			return true;
		}

		const GameValue UnlockedStages = Runtime.Field(Self, FieldId::WorldMapSceneUnlockedStages);

		if (Runtime.At(UnlockedStages, Runtime.Field(Self, FieldId::WorldMapSceneSelectedStage)) != 0)
		{
			return true;
		}

		const GameValue ImagePanel = Runtime.New(Kind::ImagePanel);
		ImagePanelLogic::InitializeImagePanel(
			Runtime, ImagePanel, Runtime.Field(Self, FieldId::WorldMapSceneSelectedStage));
		static_cast<void>(PanelStackLogic::AddPanel(Runtime, Self, ImagePanel));
		return true;
	}
	else if (ButtonCode == 64)
	{
		const GameValue GameMenu = Runtime.New(Kind::GameMenu);
		GameMenuLogic::InitializeGameMenu(Runtime, GameMenu, 0);
		SceneLogic::OpenPanel(Runtime, Self, GameMenu);
		return true;
	}
	else
	{
		return true;
	}
}

GameValue WorldMapSceneLogic::ImageHeight(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.BitmapHeight(Runtime.Field(Self, FieldId::WorldMapSceneWorldImage));
}

GameValue WorldMapSceneLogic::ImageWidth(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return Runtime.BitmapWidth(Runtime.Field(Self, FieldId::WorldMapSceneWorldImage));
}

void WorldMapSceneLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::WorldMapScene, __FUNCTION__);

	Runtime.SetStatic(Kind::WorldMapScene,
		Shared::WorldMapSceneStageMarkers,
		Runtime.LoadTable(GameTables::WorldMapSceneStageMarkers));
}

void WorldMapSceneLogic::InitializeWorldMapScene(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	SceneLogic::InitializeScene(Runtime, Self);
	const GameValue ActorGroup = Runtime.New(Kind::ActorGroup);
	ActorGroupLogic::InitializeActorGroup(Runtime, ActorGroup);
	Runtime.SetField(Self, FieldId::WorldMapSceneActorGroup, ActorGroup);
	Runtime.SetField(Self,
		FieldId::WorldMapSceneUnlockedStages,
		Runtime.Array(Kind::ArrayOfBool,
			Runtime.Length(
				Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextMapNames))));
	const GameValue AnimatedObject = Runtime.New(Kind::AnimatedObject);
	AnimatedObjectLogic::InitializeAnimatedObject(
		Runtime, AnimatedObject, Runtime.Intern(GameMessages::StagePickerSetupLabel), 0, 0, 0);
	Runtime.SetField(Self, FieldId::WorldMapSceneAnimatedObject, AnimatedObject);
}

void WorldMapSceneLogic::LoadStep(Engine& Runtime, GameValue Self, GameValue StepIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(StepIndex))
	{
		case 1:
		{
			Runtime.SetField(Self,
				FieldId::WorldMapSceneWorldImage,
				GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgMapWorldPng)));
			Runtime.SetField(Self,
				FieldId::WorldMapSceneFlagImage,
				GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgMapFlagPng)));
			Runtime.SetField(Self,
				FieldId::WorldMapSceneStageLabels,
				GameLoopLogic::LoadBitmapResource(Runtime, Runtime.Intern(ResourceNames::PathResImgMapWorldZidiPng)));

			for (GameValue Index = 0; Index < Runtime.Length(Runtime.Field(Self, FieldId::WorldMapSceneUnlockedStages));
				Index = IntMath::Add(Index, 1))
			{
				Runtime.SetAt(Runtime.Field(Self, FieldId::WorldMapSceneUnlockedStages), Index, int8_t(1));
			}

			Runtime.SetAt(Runtime.Field(Self, FieldId::WorldMapSceneUnlockedStages), 0, int8_t(0));

			for (GameValue Index2 = 0;
				Index2 < Runtime.Length(Runtime.Field(
							 Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextStageProgress));
				Index2 = IntMath::Add(Index2, 1))
			{
				if ((ItemRewardsLogic::HasReward(Runtime, SaveGameLogic::ReadItemRewards(Runtime), Index2) == 0) &&
					(Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance),
									FieldId::GameTextStageProgress),
						 Index2) != 0))
				{
					const GameValue UnlockedStages = Runtime.Field(Self, FieldId::WorldMapSceneUnlockedStages);
					Runtime.SetAt(UnlockedStages,
						Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance),
									   FieldId::GameTextStageProgress),
							Index2),
						int8_t(0));
				}
			}

			AnimatedObjectLogic::StartAction(Runtime, Runtime.Field(Self, FieldId::WorldMapSceneAnimatedObject), 1);
			Behavior::AnimatedObjectOnAttach(Runtime, Runtime.Field(Self, FieldId::WorldMapSceneAnimatedObject));
			return;
		}
		case 3:
		{
			const GameValue RangeMath = Runtime.New(Kind::RangeMath);
			const GameValue Bounds = Runtime.New(Kind::Bounds);
			const GameValue ScreenWidth = GameLoopLogic::ScreenWidth(Runtime);
			BoundsLogic::InitializeBounds(Runtime, Bounds, 0, 0, ScreenWidth, GameLoopLogic::ScreenWidth(Runtime));
			const GameValue Bounds2 = Runtime.New(Kind::Bounds);
			const GameValue ImageWidth = Runtime.BitmapWidth(Runtime.Field(Self, FieldId::WorldMapSceneWorldImage));
			BoundsLogic::InitializeBounds(Runtime,
				Bounds2,
				0,
				0,
				ImageWidth,
				Runtime.BitmapHeight(Runtime.Field(Self, FieldId::WorldMapSceneWorldImage)));
			RangeMathLogic::InitializeRangeMath(Runtime, RangeMath, Bounds, Bounds2);
			Runtime.SetField(Self, FieldId::WorldMapSceneRangeMath, RangeMath);
			const GameValue MapImages = Runtime.New(Kind::MapImages);
			const GameValue Instance =
				Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextMapMarkers);
			const GameValue SelectedStageEntry =
				Runtime.At(Runtime.At(Instance, Runtime.Field(Self, FieldId::WorldMapSceneSelectedStage)), 0);
			const GameValue Instance2 =
				Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextMapMarkers);
			MapImagesLogic::InitializeMapImages(Runtime,
				MapImages,
				Self,
				SelectedStageEntry,
				Runtime.At(Runtime.At(Instance2, Runtime.Field(Self, FieldId::WorldMapSceneSelectedStage)), 1));
			Runtime.SetField(Self, FieldId::WorldMapSceneMapImages, MapImages);
			return;
		}
		case 9:
		{
			GameLoopLogic::SelectMusic(Runtime, GameLoopLogic::Instance(Runtime), 1);
			return;
		}
		default:
		{
			return;
		}
	}
}

bool WorldMapSceneLogic::PointerDown(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue MapWidth =
		MapImagesLogic::GetMapWidth(Runtime, Runtime.Field(Self, FieldId::WorldMapSceneMapImages));
	const GameValue AdjustedMapWidth = IntMath::Subtract(MapWidth, Runtime.Field(Self, FieldId::WorldMapSceneMapX));
	const GameValue MapHeight =
		MapImagesLogic::GetMapHeight(Runtime, Runtime.Field(Self, FieldId::WorldMapSceneMapImages));
	const GameValue AdjustedMapHeight = IntMath::Subtract(MapHeight, Runtime.Field(Self, FieldId::WorldMapSceneMapY));
	const GameValue MapImagesA = Runtime.Field(Self, FieldId::WorldMapSceneMapImages);
	const GameValue DeltaPointerX = IntMath::Subtract(PointerX, AdjustedMapWidth);
	MapImagesLogic::SelectStage(Runtime, MapImagesA, DeltaPointerX, IntMath::Subtract(PointerY, AdjustedMapHeight));
	return true;
}

bool WorldMapSceneLogic::PointerUp(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return WorldMapSceneLogic::PointerDown(Runtime, Self, PointerX, PointerY);
}

void WorldMapSceneLogic::SetViewport(Engine& Runtime, GameValue Self, GameValue Index, GameValue Index2)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue Amount = IntMath::Subtract(Index, IntMath::ShiftRight(GameLoopLogic::ScreenWidth(Runtime), 1));
	GameValue Amount2 = IntMath::Subtract(Index2, IntMath::ShiftRight(GameLoopLogic::ScreenHeight(Runtime), 1));

	if (Amount < 0)
	{
		Amount = 0;
	}

	const GameValue ImageWidth = Runtime.BitmapWidth(Runtime.Field(Self, FieldId::WorldMapSceneWorldImage));

	if (Amount > IntMath::Subtract(ImageWidth, GameLoopLogic::ScreenWidth(Runtime)))
	{
		const GameValue ImageWidth2 = Runtime.BitmapWidth(Runtime.Field(Self, FieldId::WorldMapSceneWorldImage));
		Amount = IntMath::Subtract(ImageWidth2, GameLoopLogic::ScreenWidth(Runtime));
	}

	if (Amount2 < 0)
	{
		Amount2 = 0;
	}

	const GameValue ImageHeight = Runtime.BitmapHeight(Runtime.Field(Self, FieldId::WorldMapSceneWorldImage));

	if (Amount2 > IntMath::Subtract(ImageHeight, GameLoopLogic::ScreenHeight(Runtime)))
	{
		const GameValue ImageHeight2 = Runtime.BitmapHeight(Runtime.Field(Self, FieldId::WorldMapSceneWorldImage));
		Amount2 = IntMath::Subtract(ImageHeight2, GameLoopLogic::ScreenHeight(Runtime));
	}

	Runtime.SetField(Self, FieldId::WorldMapSceneViewportX, Amount);
	Runtime.SetField(Self, FieldId::WorldMapSceneViewportY, Amount2);

	for (GameValue RowIndex = 0;
		RowIndex < Runtime.Length(Runtime.Field(
					   Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextMapNames));
		RowIndex = IntMath::Add(RowIndex, 1))
	{
		if (Runtime.At(Runtime.Field(Self, FieldId::WorldMapSceneUnlockedStages), RowIndex) == 0)
		{
			const GameValue InstanceEntry = TextLayoutLogic::AbsoluteValue(Runtime,
				IntMath::Subtract(
					Runtime.At(Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance),
											  FieldId::GameTextMapMarkers),
								   RowIndex),
						0),
					Index));
			const GameValue InstanceEntry2 = TextLayoutLogic::AbsoluteValue(Runtime,
				IntMath::Subtract(
					Runtime.At(Runtime.At(Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance),
											  FieldId::GameTextMapMarkers),
								   RowIndex),
						1),
					Index2));

			if ((InstanceEntry <= 24) && (InstanceEntry2 <= 24))
			{
				Runtime.SetField(Self, FieldId::WorldMapSceneSelectedStage, RowIndex);
				return;
			}
		}
	}

	Runtime.SetField(Self, FieldId::WorldMapSceneSelectedStage, -1);
}

void WorldMapSceneLogic::Tick(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue MapX = Runtime.Field(Self, FieldId::WorldMapSceneMapX);

	if (MapX != Runtime.Field(Self, FieldId::WorldMapSceneViewportX))
	{
		const GameValue MapX2 = Runtime.Field(Self, FieldId::WorldMapSceneMapX);

		if (MapX2 > Runtime.Field(Self, FieldId::WorldMapSceneViewportX))
		{
			const GameValue ViewportX = Runtime.Field(Self, FieldId::WorldMapSceneViewportX);
			const GameValue MapX3 = Runtime.Field(Self, FieldId::WorldMapSceneMapX);
			const GameValue MapX4 = Runtime.Field(Self, FieldId::WorldMapSceneMapX);
			const GameValue LargerOperand = std::max<GameValue>(ViewportX,
				IntMath::Subtract(MapX3,
					std::max<GameValue>(1,
						IntMath::ShiftRight(Runtime.AbsoluteInt(IntMath::Subtract(
												MapX4, Runtime.Field(Self, FieldId::WorldMapSceneViewportX))),
							2))));
			Runtime.SetField(Self, FieldId::WorldMapSceneMapX, LargerOperand);
		}
		else
		{
			const GameValue ViewportX = Runtime.Field(Self, FieldId::WorldMapSceneViewportX);
			const GameValue MapX3 = Runtime.Field(Self, FieldId::WorldMapSceneMapX);
			const GameValue MapX4 = Runtime.Field(Self, FieldId::WorldMapSceneMapX);
			Runtime.SetField(Self,
				FieldId::WorldMapSceneMapX,
				std::min<GameValue>(ViewportX,
					IntMath::Add(MapX3,
						std::max<GameValue>(1,
							IntMath::ShiftRight(Runtime.AbsoluteInt(IntMath::Subtract(
													MapX4, Runtime.Field(Self, FieldId::WorldMapSceneViewportX))),
								2)))));
		}
	}

	const GameValue MapY = Runtime.Field(Self, FieldId::WorldMapSceneMapY);

	if (MapY != Runtime.Field(Self, FieldId::WorldMapSceneViewportY))
	{
		const GameValue MapY2 = Runtime.Field(Self, FieldId::WorldMapSceneMapY);

		if (MapY2 > Runtime.Field(Self, FieldId::WorldMapSceneViewportY))
		{
			const GameValue ViewportY = Runtime.Field(Self, FieldId::WorldMapSceneViewportY);
			const GameValue MapY3 = Runtime.Field(Self, FieldId::WorldMapSceneMapY);
			const GameValue MapY4 = Runtime.Field(Self, FieldId::WorldMapSceneMapY);
			const GameValue LargerOperand = std::max<GameValue>(ViewportY,
				IntMath::Subtract(MapY3,
					std::max<GameValue>(1,
						IntMath::ShiftRight(Runtime.AbsoluteInt(IntMath::Subtract(
												MapY4, Runtime.Field(Self, FieldId::WorldMapSceneViewportY))),
							2))));
			Runtime.SetField(Self, FieldId::WorldMapSceneMapY, LargerOperand);
		}
		else
		{
			const GameValue ViewportY = Runtime.Field(Self, FieldId::WorldMapSceneViewportY);
			const GameValue MapY3 = Runtime.Field(Self, FieldId::WorldMapSceneMapY);
			const GameValue MapY4 = Runtime.Field(Self, FieldId::WorldMapSceneMapY);
			Runtime.SetField(Self,
				FieldId::WorldMapSceneMapY,
				std::min<GameValue>(ViewportY,
					IntMath::Add(MapY3,
						std::max<GameValue>(1,
							IntMath::ShiftRight(Runtime.AbsoluteInt(IntMath::Subtract(
													MapY4, Runtime.Field(Self, FieldId::WorldMapSceneViewportY))),
								2)))));
		}
	}

	const GameValue RangeMathF = Runtime.Field(Self, FieldId::WorldMapSceneRangeMath);
	const GameValue MapX5 = Runtime.Field(Self, FieldId::WorldMapSceneMapX);
	RangeMathLogic::ClampPosition(Runtime, RangeMathF, MapX5, Runtime.Field(Self, FieldId::WorldMapSceneMapY));

	if (Runtime.Field(Self, FieldId::WorldMapSceneSelectedStage) >= 0)
	{
		const GameValue Instance =
			Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextMapMarkers);
		const GameValue SelectedStageEntry =
			Runtime.At(Runtime.At(Instance, Runtime.Field(Self, FieldId::WorldMapSceneSelectedStage)), 0);
		const GameValue Instance2 =
			Runtime.Field(Runtime.Static(Kind::GameText, Shared::GameTextInstance), FieldId::GameTextMapMarkers);
		const GameValue SelectedStageEntry2 =
			Runtime.At(Runtime.At(Instance2, Runtime.Field(Self, FieldId::WorldMapSceneSelectedStage)), 1);
		const GameValue AdjustedSelectedStageEntry = IntMath::Add(SelectedStageEntry,
			TextLayoutLogic::RandomInRange(
				Runtime, RandomRules::WorldMapSceneTickMinimum, RandomRules::WorldMapSceneTickMaximum));
		WorldMapSceneLogic::CreateCombatAura(Runtime,
			Self,
			AdjustedSelectedStageEntry,
			IntMath::Add(SelectedStageEntry2,
				TextLayoutLogic::RandomInRange(
					Runtime, RandomRules::WorldMapSceneTickMinimum, RandomRules::WorldMapSceneTickMaximum)));
	}
	else
	{
		const GameValue MapWidth =
			MapImagesLogic::GetMapWidth(Runtime, Runtime.Field(Self, FieldId::WorldMapSceneMapImages));
		const GameValue AdjustedMapWidth = IntMath::Add(MapWidth,
			TextLayoutLogic::RandomInRange(
				Runtime, RandomRules::WorldMapSceneTickMinimumStep2, RandomRules::WorldMapSceneTickMaximumStep2));
		const GameValue MapHeight =
			MapImagesLogic::GetMapHeight(Runtime, Runtime.Field(Self, FieldId::WorldMapSceneMapImages));
		WorldMapSceneLogic::CreateCombatAura(Runtime,
			Self,
			AdjustedMapWidth,
			IntMath::Add(MapHeight,
				TextLayoutLogic::RandomInRange(
					Runtime, RandomRules::WorldMapSceneTickMinimumStep2, RandomRules::WorldMapSceneTickMaximumStep2)));
	}

	ActorGroupLogic::Tick(Runtime, Runtime.Field(Self, FieldId::WorldMapSceneActorGroup));
	SceneLogic::Tick(Runtime, Self);
}
