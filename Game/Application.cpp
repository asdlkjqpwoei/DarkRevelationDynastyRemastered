#include "Behavior.h"
#include "Symbols.h"
#include "IntegerMath.h"

static void UpdateDynastyScene(Engine& Runtime, GameValue Loop)
{
	if (Runtime.Field(Loop, FieldId::GameLoopPauseOverlayVisible))
	{
		Behavior::OverlayTick(Runtime, Runtime.Field(Loop, FieldId::GameLoopPauseOverlay));
		return;
	}

	MusicPlayerLogic::UpdateTrack(Runtime, Runtime.Field(Loop, FieldId::GameLoopSelectedTrack));

	if (Runtime.Field(Loop, FieldId::GameLoopTransitionActive))
	{
		Behavior::OverlayTick(Runtime, Runtime.Field(Loop, FieldId::GameLoopTransition));
		return;
	}

	if (Runtime.Field(Loop, FieldId::GameLoopScene))
	{
		GameValue Keys = Runtime.Static(Kind::KeyMap, Shared::KeyMapDispatchOrder);

		for (GameValue Index = 0; Index < Runtime.Length(Keys); ++Index)
		{
			GameValue Mask = Runtime.At(Keys, Index);

			if (Runtime.Field(Loop, FieldId::GameLoopPressed) & Mask)
			{
				SceneLogic::DispatchPress(Runtime, Runtime.Field(Loop, FieldId::GameLoopScene), Mask);
			}

			// In the original loop a release opens the gate, but the second callback uses the pressed mask.
			if (Runtime.Field(Loop, FieldId::GameLoopReleased) &&
				(Runtime.Field(Loop, FieldId::GameLoopPressed) & Mask))
			{
				SceneLogic::DispatchRelease(Runtime, Runtime.Field(Loop, FieldId::GameLoopScene), Mask);
			}

			if (Runtime.Field(Loop, FieldId::GameLoopHeld) & Mask)
			{
				SceneLogic::DispatchHeld(Runtime, Runtime.Field(Loop, FieldId::GameLoopScene), Mask);
			}
		}

		Behavior::SceneTick(Runtime, Runtime.Field(Loop, FieldId::GameLoopScene));
	}

	Runtime.SetField(Loop, FieldId::GameLoopPressed, 0);
	Runtime.SetField(Loop, FieldId::GameLoopReleased, 0);
}

GameValue DynastyAppLogic::CreatePauseOverlay(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue SoundPrompt = Runtime.New(Kind::SoundPrompt);
	const GameValue ScreenWidth = GameLoopLogic::ScreenWidth(Runtime);
	SoundPromptLogic::InitializeSoundPrompt(
		Runtime, SoundPrompt, Self, 0, 0, ScreenWidth, GameLoopLogic::ScreenHeight(Runtime));
	return SoundPrompt;
}

GameValue DynastyAppLogic::GetStartupMessages(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::DynastyApp, __FUNCTION__);

	return Runtime.Static(Kind::DynastyApp, Shared::DynastyAppStartupMessages);
}

void DynastyAppLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::DynastyApp, __FUNCTION__);

	Runtime.SetStatic(
		Kind::DynastyApp, Shared::DynastyAppStartupMessages, Runtime.LoadTable(GameTables::DynastyAppStartupMessages));
}

void DynastyAppLogic::InitializeDynastyApp(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameLoopLogic::InitializeGameLoop(Runtime, Self);
	Runtime.SetStatic(Kind::KeyMap, Shared::KeyMapEncodingSupported, 1);
	Runtime.SetStatic(Kind::KeyMap, Shared::KeyMapAlternateKeys, 1);
	Runtime.SetStatic(Kind::KeyMap, Shared::KeyMapKeypadMode, 0);
	GameLoopLogic::CreateDiagnostics(Runtime);
	GameLoopLogic::SetTickRate(Runtime, 16);
}

bool DynastyAppLogic::IsBack(Engine& Runtime, GameValue Self, GameValue KeyCode)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return KeyCode == -7;
}

bool DynastyAppLogic::IsConfirm(Engine& Runtime, GameValue Self, GameValue KeyCode)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return KeyCode == -6;
}

void DynastyAppLogic::OnShutdown(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void DynastyAppLogic::OnStart(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	try
	{
		const GameValue OnStartRows = Runtime.Array(Kind::ArrayOfObject, 9);
		Runtime.Fill(OnStartRows,
			0,
			{Runtime.Intern(ResourceNames::PathMidTitleMid),
				Runtime.Intern(ResourceNames::PathMidWorldMid),
				Runtime.Intern(ResourceNames::PathMidTownMid),
				Runtime.Intern(ResourceNames::PathMidGdMid),
				Runtime.Intern(ResourceNames::PathMidSlMid),
				Runtime.Intern(ResourceNames::PathMidDxMid),
				Runtime.Intern(ResourceNames::PathMidYsMid),
				Runtime.Intern(ResourceNames::PathMidRyBlMid),
				Runtime.Intern(ResourceNames::PathMidSdXdMid)});
		MusicPlayerLogic::SetPlaylist(Runtime, OnStartRows);
		const GameValue Instance = Runtime.Static(Kind::GameText, Shared::GameTextInstance);
		GameTextLogic::ReadResource(Runtime, Instance, Runtime.Intern(ResourceNames::PathResAccessDat));
		GameTextLogic::InitializeTables(Runtime, Runtime.Static(Kind::GameText, Shared::GameTextInstance));
		Runtime.LoadTrainerRules();
		ResourceCacheLogic::LoadTiles(Runtime);
		ResourceCacheLogic::LoadSprites(Runtime);
		ResourceCacheLogic::LoadScripts(Runtime);
		ResourceCacheLogic::LoadStoryData(Runtime);
		InterfaceSkinLogic::LoadImages(Runtime);
		SaveGameLogic::InitializeSlots(Runtime);
		static_cast<void>(SaveGameLogic::LoadHeroSlots(Runtime));

		if (SaveGameLogic::LoadReserveInventory(Runtime) == 0)
		{
			SaveGameLogic::SaveReserveInventory(Runtime);
		}

		if (SaveGameLogic::LoadRewardData(Runtime) == 0)
		{
			SaveGameLogic::Commit(Runtime);
		}

		const GameValue LogoScene = Runtime.New(Kind::LogoScene);
		LogoSceneLogic::InitializeLogoScene(Runtime, LogoScene);
		GameLoopLogic::RequestScene(Runtime, LogoScene);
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

void DynastyAppLogic::PointerDown(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameLoopLogic::PointerDown(Runtime, Self, PointerX, IntMath::Add(PointerY, 24));
}

void DynastyAppLogic::PointerMove(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameLoopLogic::PointerMove(Runtime, Self, PointerX, IntMath::Add(PointerY, 24));
}

void DynastyAppLogic::PointerUp(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameLoopLogic::PointerUp(Runtime, Self, PointerX, IntMath::Add(PointerY, 24));
}

GameValue GameLoopLogic::AdvanceTransitionStep(Engine& Runtime, GameValue GameLoop)
{
	Frame Scope(Runtime, Kind::GameLoop, __FUNCTION__);

	const GameValue TransitionStep = Runtime.Field(GameLoop, FieldId::GameLoopTransitionStep);
	Runtime.SetField(GameLoop, FieldId::GameLoopTransitionStep, IntMath::Add(TransitionStep, 1));
	return TransitionStep;
}

GameValue GameLoopLogic::AssignHeight(Engine& Runtime, GameValue GameLoop, GameValue Height)
{
	Frame Scope(Runtime, Kind::GameLoop, __FUNCTION__);

	Runtime.SetField(GameLoop, FieldId::GameLoopHeight, Height);
	return Height;
}

GameValue GameLoopLogic::AssignWidth(Engine& Runtime, GameValue GameLoop, GameValue Width)
{
	Frame Scope(Runtime, Kind::GameLoop, __FUNCTION__);

	Runtime.SetField(GameLoop, FieldId::GameLoopWidth, Width);
	return Width;
}

void GameLoopLogic::ClearHeldKey(Engine& Runtime, GameValue Self, GameValue KeyCode)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Held = Runtime.Field(Self, FieldId::GameLoopHeld);
	Runtime.SetField(Self, FieldId::GameLoopHeld, IntMath::And(Held, IntMath::Xor(KeyCode, -1)));
}

bool GameLoopLogic::ClearPauseOverlayVisible(Engine& Runtime, GameValue GameLoop, GameValue)
{
	Frame Scope(Runtime, Kind::GameLoop, __FUNCTION__);

	Runtime.SetField(GameLoop, FieldId::GameLoopPauseOverlayVisible, 0);
	return false;
}

GameValue GameLoopLogic::ClearPendingScene(Engine& Runtime, GameValue GameLoop, GameValue IncomingScene)
{
	Frame Scope(Runtime, Kind::GameLoop, __FUNCTION__);

	Runtime.SetField(GameLoop, FieldId::GameLoopPendingScene, 0);
	return 0;
}

void GameLoopLogic::ClosePauseOverlay(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::GameLoopPauseOverlayVisible, 0);
}

void GameLoopLogic::CreateDiagnostics(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::GameLoop, __FUNCTION__);

	const GameValue Singleton = Runtime.Static(Kind::GameLoop, Shared::GameLoopSingleton);
	const GameValue Diagnostics = Runtime.New(Kind::Diagnostics);
	DiagnosticsLogic::InitializeDiagnosticsDefaults(Runtime, Diagnostics);
	Runtime.SetField(Singleton, FieldId::GameLoopDiagnostics, Diagnostics);
	const GameValue PrintStreamOut = Runtime.Static(Kind::System, Shared::SystemPrintStreamOut);
	Runtime.LogGameError(PrintStreamOut, Runtime.Intern(GameMessages::GameLoopSetupDiagnosticsLabel));
}

GameValue GameLoopLogic::CreatePauseOverlay(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue HudPainter = Runtime.New(Kind::HudPainter);
	HudPainterLogic::InitializeHudPainter(Runtime, HudPainter);
	return HudPainter;
}

GameValue GameLoopLogic::CurrentScene(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::GameLoop, __FUNCTION__);

	return Runtime.Field(Runtime.Static(Kind::GameLoop, Shared::GameLoopSingleton), FieldId::GameLoopScene);
}

void GameLoopLogic::DestroyApp(Engine& Runtime, GameValue Self, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Behavior::GameLoopOnShutdown(Runtime, Self);
}

void GameLoopLogic::Draw(Engine& Runtime, GameValue Self, GameValue Context)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::GameLoopPauseOverlayVisible) != 0)
	{
		Behavior::OverlayDraw(Runtime, Runtime.Field(Self, FieldId::GameLoopPauseOverlay), Context);
		return;
	}

	if (Runtime.Field(Self, FieldId::GameLoopTransitionActive) != 0)
	{
		Behavior::OverlayDraw(Runtime, Runtime.Field(Self, FieldId::GameLoopTransition), Context);
		return;
	}

	if (Runtime.Field(Self, FieldId::GameLoopScene) == 0)
	{
		return;
	}

	SceneLogic::UpdatePanels(Runtime, Runtime.Field(Self, FieldId::GameLoopScene));
	SceneLogic::Draw3(Runtime, Runtime.Field(Self, FieldId::GameLoopScene), Context);
}

bool GameLoopLogic::FinishTransition(Engine& Runtime, GameValue GameLoop, GameValue)
{
	Frame Scope(Runtime, Kind::GameLoop, __FUNCTION__);

	Runtime.SetField(GameLoop, FieldId::GameLoopTransitionActive, 0);
	return false;
}

GameValue GameLoopLogic::GetActiveScene(Engine& Runtime, GameValue GameLoop)
{
	Frame Scope(Runtime, Kind::GameLoop, __FUNCTION__);

	return Runtime.Field(GameLoop, FieldId::GameLoopScene);
}

GameValue GameLoopLogic::GetInstance(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::GameLoop, __FUNCTION__);

	return Runtime.Static(Kind::GameLoop, Shared::GameLoopSingleton);
}

GameValue GameLoopLogic::GetPendingScene(Engine& Runtime, GameValue GameLoop)
{
	Frame Scope(Runtime, Kind::GameLoop, __FUNCTION__);

	return Runtime.Field(GameLoop, FieldId::GameLoopPendingScene);
}

GameValue GameLoopLogic::GetTransitionStep(Engine& Runtime, GameValue GameLoop)
{
	Frame Scope(Runtime, Kind::GameLoop, __FUNCTION__);

	return Runtime.Field(GameLoop, FieldId::GameLoopTransitionStep);
}

void GameLoopLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::GameLoop, __FUNCTION__);

	Runtime.SetStatic(Kind::GameLoop, Shared::GameLoopInitialized, 0);
	Runtime.SetStatic(Kind::GameLoop, Shared::GameLoopPauseNotificationEnabled, 1);
	Runtime.SetStatic(Kind::GameLoop, Shared::GameLoopFrameNumber, 0);
}

void GameLoopLogic::InitializeGameLoop(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::GameLoopTickMilliseconds, 50);
	Runtime.SetField(Self, FieldId::GameLoopSelectedTrack, -1);
	Runtime.SetStatic(Kind::GameLoop, Shared::GameLoopSingleton, Self);
	ResourceMapLogic::InitializeResourceMap(Runtime, Runtime.New(Kind::ResourceMap));
	static_cast<void>(Runtime.DisplayDevice(Self));
	const GameValue GameCanvas = Runtime.New(Kind::GameCanvas);
	GameCanvasLogic::InitializeGameCanvasDefaults(Runtime, GameCanvas);
	Runtime.SetField(Self, FieldId::GameLoopCanvas, GameCanvas);
	const GameValue SceneTransition = Runtime.New(Kind::SceneTransition);
	SceneTransitionLogic::InitializeSceneTransition(Runtime, SceneTransition);
	Runtime.SetField(Self, FieldId::GameLoopTransition, SceneTransition);
	Runtime.SetField(Self, FieldId::GameLoopPauseOverlay, Behavior::GameLoopCreatePauseOverlay(Runtime, Self));
}

GameValue GameLoopLogic::Instance(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::GameLoop, __FUNCTION__);

	return Runtime.Static(Kind::GameLoop, Shared::GameLoopSingleton);
}

GameValue GameLoopLogic::LoadBitmapResource(Engine& Runtime, GameValue Path)
{
	Frame Scope(Runtime, Kind::GameLoop, __FUNCTION__);

	try
	{
		return Runtime.OpenBitmapResource(Path);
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
		const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

		Runtime.LogGameError(PrintStreamOut,
			Runtime.FinishText(Runtime.AppendText(
				Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::GameLoopLoadBitmapResourceLabel2)), Path)));
		return 0;
	}
}

void GameLoopLogic::OnShutdown(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void GameLoopLogic::OnStart(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void GameLoopLogic::PauseApp(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::GameLoopStarted) == 0)
	{
		return;
	}

	GameLoopLogic::Suspend(Runtime, Self);
}

void GameLoopLogic::PointerDown(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if ((Runtime.Field(Self, FieldId::GameLoopPauseOverlayVisible) != 0) &&
		(Runtime.Field(Self, FieldId::GameLoopPauseOverlay) != 0))
	{
		static_cast<void>(Behavior::OverlayPointerDown(
			Runtime, Runtime.Field(Self, FieldId::GameLoopPauseOverlay), PointerX, PointerY));
	}

	if (Runtime.Field(Self, FieldId::GameLoopTransitionActive) != 0)
	{
		return;
	}

	if (Runtime.Field(Self, FieldId::GameLoopScene) == 0)
	{
		return;
	}

	SceneLogic::PointerDown(Runtime, Runtime.Field(Self, FieldId::GameLoopScene), PointerX, PointerY);
}

void GameLoopLogic::PointerMove(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::GameLoopTransitionActive) != 0)
	{
		return;
	}

	if (Runtime.Field(Self, FieldId::GameLoopScene) == 0)
	{
		return;
	}

	SceneLogic::PointerMove(Runtime, Runtime.Field(Self, FieldId::GameLoopScene), PointerX, PointerY);
}

void GameLoopLogic::PointerUp(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::GameLoopTransitionActive) != 0)
	{
		return;
	}

	if (Runtime.Field(Self, FieldId::GameLoopScene) == 0)
	{
		return;
	}

	SceneLogic::PointerUp(Runtime, Runtime.Field(Self, FieldId::GameLoopScene), PointerX, PointerY);
}

void GameLoopLogic::PressKey(Engine& Runtime, GameValue Self, GameValue KeyCode)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::GameLoopHeld, IntMath::Or(Runtime.Field(Self, FieldId::GameLoopHeld), KeyCode));

	if (Runtime.Field(Self, FieldId::GameLoopPauseOverlayVisible) != 0)
	{
		if (Runtime.Field(Self, FieldId::GameLoopPauseOverlay) == 0)
		{
			return;
		}

		static_cast<void>(
			Behavior::OverlayHandleKey(Runtime, Runtime.Field(Self, FieldId::GameLoopPauseOverlay), KeyCode));
		return;
	}

	if (Runtime.Field(Self, FieldId::GameLoopTransitionActive) != 0)
	{
		return;
	}

	Runtime.SetField(
		Self, FieldId::GameLoopPressed, IntMath::Or(Runtime.Field(Self, FieldId::GameLoopPressed), KeyCode));
}

void GameLoopLogic::ReleaseKey(Engine& Runtime, GameValue Self, GameValue KeyCode)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameLoopLogic::ClearHeldKey(Runtime, Self, KeyCode);

	if (Runtime.Field(Self, FieldId::GameLoopPauseOverlayVisible) != 0)
	{
		if (Runtime.Field(Self, FieldId::GameLoopPauseOverlay) == 0)
		{
			return;
		}

		return;
	}

	if (Runtime.Field(Self, FieldId::GameLoopTransitionActive) != 0)
	{
		return;
	}

	Runtime.SetField(
		Self, FieldId::GameLoopReleased, IntMath::Or(Runtime.Field(Self, FieldId::GameLoopReleased), KeyCode));
}

void GameLoopLogic::RequestExit(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::GameLoopStarted) == 0)
	{
		return;
	}

	Runtime.SetField(Self, FieldId::GameLoopExitRequested, 1);
}

void GameLoopLogic::RequestScene(Engine& Runtime, GameValue Scene)
{
	Frame Scope(Runtime, Kind::GameLoop, __FUNCTION__);

	if (Runtime.Field(Runtime.Static(Kind::GameLoop, Shared::GameLoopSingleton), FieldId::GameLoopTransitionActive) !=
		0)
	{
		return;
	}

	if (Scene == 0)
	{
		return;
	}

	Runtime.SetField(Runtime.Static(Kind::GameLoop, Shared::GameLoopSingleton), FieldId::GameLoopPendingScene, Scene);
	Runtime.SetField(Runtime.Static(Kind::GameLoop, Shared::GameLoopSingleton), FieldId::GameLoopTransitionActive, 1);
	Runtime.SetField(Runtime.Static(Kind::GameLoop, Shared::GameLoopSingleton), FieldId::GameLoopTransitionStep, 0);
}

GameValue GameLoopLogic::ResetTransitionStep(Engine& Runtime, GameValue GameLoop, GameValue)
{
	Frame Scope(Runtime, Kind::GameLoop, __FUNCTION__);

	Runtime.SetField(GameLoop, FieldId::GameLoopTransitionStep, 0);
	return 0;
}

void GameLoopLogic::Resume(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::GameLoopSuspended, 0);
}

void GameLoopLogic::Run(Engine& Runtime, GameValue Loop)
{
	GameValue* Live[] = {&Loop};
	Frame Scope(Runtime, Loop, __FUNCTION__, Live);

	try
	{
		Behavior::GameLoopOnStart(Runtime, Loop);

		while (!Runtime.Field(Loop, FieldId::GameLoopExitRequested))
		{
			const GameValue FrameNumber = Runtime.Static(Kind::GameLoop, Shared::GameLoopFrameNumber);
			Runtime.SetStatic(Kind::GameLoop, Shared::GameLoopFrameNumber, IntMath::Add(FrameNumber, 1));
			GameValue Started = Runtime.GameTime();

			try
			{
				if (!Runtime.Field(Loop, FieldId::GameLoopSuspended))
				{
					UpdateDynastyScene(Runtime, Loop);
					GameValue Canvas = Runtime.Field(Loop, FieldId::GameLoopCanvas);

					Runtime.PresentCanvas(Canvas);
				}
			}

			catch (const Fault& Error)
			{
				if (!Runtime.Is(Error.ExceptionHandle, Kind::Exception))
				{
					throw;
				}

				Runtime.LogException(Error.ExceptionHandle);
			}

			Runtime.WaitForTick(Started, Runtime.Field(Loop, FieldId::GameLoopTickMilliseconds));
		}

		Behavior::GameLoopOnShutdown(Runtime, Loop);
		Runtime.ExitGame(Loop);
	}

	catch (const Fault& Error)
	{
		if (!Runtime.Is(Error.ExceptionHandle, Kind::Exception))
		{
			throw;
		}

		GameValue App = Runtime.Static(Kind::GameLoop, Shared::GameLoopSingleton);
		GameValue Display = Runtime.DisplayDevice(App);

		if (Runtime.ActiveCanvas(Display) == Runtime.Field(App, FieldId::GameLoopCanvas))
		{
			GameValue Form = Runtime.New(Kind::Form);
			Runtime.InitializeText(Form, Runtime.Intern(GameMessages::GameLoopRunLabel));
			Runtime.AppendFormText(Form, Runtime.ExceptionMessage(Error.ExceptionHandle));
			Runtime.SetCanvas(Display, Form);
		}
	}
}

GameValue GameLoopLogic::ScreenHeight(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::GameLoop, __FUNCTION__);

	if (Runtime.Field(Runtime.Static(Kind::GameLoop, Shared::GameLoopSingleton), FieldId::GameLoopHeight) == 0)
	{
		return 320;
	}

	return Runtime.Field(Runtime.Static(Kind::GameLoop, Shared::GameLoopSingleton), FieldId::GameLoopHeight);
}

GameValue GameLoopLogic::ScreenWidth(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::GameLoop, __FUNCTION__);

	if (Runtime.Field(Runtime.Static(Kind::GameLoop, Shared::GameLoopSingleton), FieldId::GameLoopWidth) == 0)
	{
		return 240;
	}

	return Runtime.Field(Runtime.Static(Kind::GameLoop, Shared::GameLoopSingleton), FieldId::GameLoopWidth);
}

void GameLoopLogic::SelectMusic(Engine& Runtime, GameValue Self, GameValue TrackIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::GameLoopSelectedTrack, TrackIndex);
}

GameValue GameLoopLogic::SetActiveScene(Engine& Runtime, GameValue GameLoop, GameValue Scene)
{
	Frame Scope(Runtime, Kind::GameLoop, __FUNCTION__);

	Runtime.SetField(GameLoop, FieldId::GameLoopScene, Scene);
	return Scene;
}

void GameLoopLogic::SetTickRate(Engine& Runtime, GameValue)
{
	Frame Scope(Runtime, Kind::GameLoop, __FUNCTION__);

	const GameValue LargerOperand = std::max<GameValue>(1, 16);
	Runtime.SetField(
		Runtime.Static(Kind::GameLoop, Shared::GameLoopSingleton), FieldId::GameLoopTickRate, LargerOperand);
	const GameValue Singleton = Runtime.Static(Kind::GameLoop, Shared::GameLoopSingleton);
	Runtime.SetField(Singleton, FieldId::GameLoopTickMilliseconds, Runtime.Divide(1000, LargerOperand));
}

void GameLoopLogic::StartApp(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::GameLoopStarted) != 0)
	{
		Runtime.SetField(Self, FieldId::GameLoopSuspended, 0);
		return;
	}

	Runtime.SetField(Self, FieldId::GameLoopStarted, 1);
	const GameValue DisplayGetDisplay = Runtime.DisplayDevice(Self);
	Runtime.SetCanvas(DisplayGetDisplay, Runtime.Field(Self, FieldId::GameLoopCanvas));
	const GameValue Thread = Runtime.New(Kind::Thread);
	Runtime.BindGameLoop(Thread, Self);
	Runtime.StartGameLoop(Thread);
}

void GameLoopLogic::Suspend(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	static_cast<void>(MusicPlayerLogic::Stop(Runtime));
	Runtime.SetField(Self, FieldId::GameLoopSuspended, 1);

	if (Runtime.Static(Kind::GameLoop, Shared::GameLoopPauseNotificationEnabled) == 0)
	{
		return;
	}

	Runtime.SetField(Self, FieldId::GameLoopPauseOverlayVisible, 1);
}

GameValue GameLoopLogic::TicksPerSecond(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::GameLoop, __FUNCTION__);

	return Runtime.Field(Runtime.Static(Kind::GameLoop, Shared::GameLoopSingleton), FieldId::GameLoopTickRate);
}

bool KeyMapLogic::CheckEncoding(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::KeyMap, __FUNCTION__);

	if (Runtime.Static(Kind::KeyMap, Shared::KeyMapEncodingSupported) != 0)
	{
		return false;
	}

	try
	{
		const GameValue String = Runtime.New(Kind::String);
		const GameValue Bytes = Runtime.LoadTable(GameTables::KeyMapCheckEncodingRow);
		Runtime.DecodeBuffer(String, Bytes);
		return Runtime.LookupMediaClass(String) != 0;
	}

	catch (const Fault& Error)
	{
		if (!Runtime.Is(Error.ExceptionHandle, Kind::Exception))
		{
			throw;
		}

		return false;
	}
}

bool KeyMapLogic::CheckTextSupport(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::KeyMap, __FUNCTION__);

	if (Runtime.Static(Kind::KeyMap, Shared::KeyMapEncodingSupported) != 0)
	{
		return false;
	}

	try
	{
		const GameValue String = Runtime.New(Kind::String);
		const GameValue Bytes = Runtime.LoadTable(GameTables::KeyMapCheckTextSupportRow);
		Runtime.DecodeBuffer(String, Bytes);

		if (Runtime.LookupMediaClass(String) != 0)
		{
			return true;
		}
	}

	catch (const Fault& Error)
	{
		if (!Runtime.Is(Error.ExceptionHandle, Kind::ClassNotFoundException))
		{
			throw;
		}
	}

	return LongMath::Compare(Runtime.TotalHeapBytes(Runtime.New(Kind::Runtime)), 8000000) == 0;
}

GameValue KeyMapLogic::GetFont(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::KeyMap, __FUNCTION__);

	return Runtime.Static(Kind::KeyMap, Shared::KeyMapFont);
}

void KeyMapLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::KeyMap, __FUNCTION__);

	Runtime.SetStatic(Kind::KeyMap, Shared::KeyMapEncodingSupported, 0);
	Runtime.SetStatic(Kind::KeyMap, Shared::KeyMapInitialized, 0);
	Runtime.SetStatic(Kind::KeyMap, Shared::KeyMapAlternateKeys, 0);
	Runtime.SetStatic(Kind::KeyMap, Shared::KeyMapKeypadMode, 0);
	Runtime.SetStatic(Kind::KeyMap, Shared::KeyMapDispatchOrder, Runtime.LoadTable(GameTables::KeyMapDispatchOrder));
	Runtime.SetStatic(Kind::KeyMap, Shared::KeyMapSceneLoadSteps, 10);
	Runtime.SetStatic(Kind::KeyMap, Shared::KeyMapFont, Runtime.SelectFont(0, 0, 8));
	static_cast<void>(Runtime.CreateBitmap(1, 1));
}

void KeyMapLogic::InitializeKeyMap(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void OfflineClientLogic::BindApplication(Engine& Runtime, GameValue Self, GameValue Application)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void OfflineClientLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::OfflineClient, __FUNCTION__);
}

void OfflineClientLogic::InitializeOfflineClient(Engine& Runtime, GameValue Self, GameValue Application)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void OfflineClientLogic::Shutdown(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

GameValue OfflineClientLogic::UnavailableAlternateRange(Engine& Runtime, GameValue Self, GameValue, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
	return 0;
}

GameValue OfflineClientLogic::UnavailableBytes(Engine& Runtime, GameValue)
{
	Frame Scope(Runtime, Kind::OfflineClient, __FUNCTION__);
	return 0;
}

GameValue OfflineClientLogic::UnavailableFieldB(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::OfflineClient, __FUNCTION__);
	return 0;
}

GameValue OfflineClientLogic::UnavailableFieldC(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::OfflineClient, __FUNCTION__);
	return 0;
}

GameValue OfflineClientLogic::UnavailableFieldD(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::OfflineClient, __FUNCTION__);
	return 0;
}

GameValue OfflineClientLogic::UnavailableFieldE(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::OfflineClient, __FUNCTION__);
	return 0;
}

GameValue OfflineClientLogic::UnavailableName(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::OfflineClient, __FUNCTION__);
	return 0;
}

GameValue OfflineClientLogic::UnavailablePage(Engine& Runtime, GameValue)
{
	Frame Scope(Runtime, Kind::OfflineClient, __FUNCTION__);
	return 0;
}

GameValue OfflineClientLogic::UnavailablePageText(Engine& Runtime, GameValue, GameValue InputText)
{
	Frame Scope(Runtime, Kind::OfflineClient, __FUNCTION__);
	return 0;
}

GameValue OfflineClientLogic::UnavailableRange(Engine& Runtime, GameValue Self, GameValue, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
	return 0;
}

GameValue OfflineClientLogic::UnavailableStatus(Engine& Runtime, GameValue InputText)
{
	Frame Scope(Runtime, Kind::OfflineClient, __FUNCTION__);
	return 0;
}

GameValue OfflineClientLogic::UnavailableText(Engine& Runtime, GameValue InputText)
{
	Frame Scope(Runtime, Kind::OfflineClient, __FUNCTION__);
	return 0;
}

GameValue OfflineClientLogic::UnavailableTextPair(Engine& Runtime, GameValue InputText, GameValue SecondaryText)
{
	Frame Scope(Runtime, Kind::OfflineClient, __FUNCTION__);
	return 0;
}

GameValue OfflineClientLogic::UnavailableValue(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::OfflineClient, __FUNCTION__);
	return 0;
}

void OfflineRequestLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::OfflineRequest, __FUNCTION__);
}

void OfflineRequestLogic::InitializeOfflineRequest(Engine& Runtime, GameValue Self, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

GameValue OfflineRequestLogic::UnavailableFieldB(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
	return 0;
}

GameValue OfflineRequestLogic::UnavailableFieldC(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
	return 0;
}

GameValue OfflineRequestLogic::UnavailableList(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
	return 0;
}

void OfflineServiceLogic::InitializeOfflineService(Engine& Runtime, GameValue Self, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

GameValue OfflineServiceLogic::UnavailableFieldB(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
	return 0;
}

GameValue OfflineServiceLogic::UnavailableFieldC(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
	return 0;
}
