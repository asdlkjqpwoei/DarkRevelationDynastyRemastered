#include "Behavior.h"
#include "Symbols.h"
#include "IntegerMath.h"

bool DiagnosticsLogic::Equals(Engine& Runtime, GameValue Self, GameValue IncomingObject)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue PrintStreamOut = Runtime.Static(Kind::System, Shared::SystemPrintStreamOut);
	static_cast<void>(Runtime.Divide(1, 0));
	return false;
}

void DiagnosticsLogic::InitializeDiagnostics(Engine& Runtime, GameValue Self, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void DiagnosticsLogic::InitializeDiagnosticsDefaults(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	DiagnosticsLogic::InitializeDiagnostics(Runtime, Self, 0);
}

GameValue FrameTimingLogic::FrameDuration(Engine& Runtime, GameValue Index, GameValue Index2)
{
	Frame Scope(Runtime, Kind::FrameTiming, __FUNCTION__);

	return Runtime.At(Runtime.At(Runtime.Static(Kind::FrameTiming, Shared::FrameTimingFrameDurations), Index), Index2);
}

void FrameTimingLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::FrameTiming, __FUNCTION__);

	const GameValue InitializeRows = Runtime.Array(Kind::ArrayOfObject, 2);
	const GameValue InitializeCells = Runtime.LoadTable(GameTables::FrameTimingInitializeCells);
	Runtime.SetAt(InitializeRows, 0, InitializeCells);
	const GameValue InitializeCells2 = Runtime.LoadTable(GameTables::FrameTimingInitializeCells2);
	Runtime.SetAt(InitializeRows, 1, InitializeCells2);
	Runtime.SetStatic(
		Kind::FrameTiming, Shared::FrameTimingFrameDurations, Runtime.LoadTable(GameTables::FrameTimingFrameDurations));
}

void FrameTimingLogic::InitializeFrameTiming(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

bool FrameTimingLogic::IsLongFrame(Engine& Runtime, GameValue FrameIndex)
{
	Frame Scope(Runtime, Kind::FrameTiming, __FUNCTION__);

	return FrameIndex >= 4;
}

void GameCanvasLogic::HideNotify(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameLoopLogic::Suspend(Runtime, GameLoopLogic::GetInstance(Runtime));
}

void GameCanvasLogic::InitializeGameCanvas(Engine& Runtime, GameValue Self, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::GameCanvasStartTime, Runtime.GameTime());
	Runtime.SetField(Self, FieldId::GameCanvasLastFrameTime, 1);
}

void GameCanvasLogic::InitializeGameCanvasDefaults(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameCanvasLogic::InitializeGameCanvas(Runtime, Self, 0);
}

GameValue GameCanvasLogic::KeyMask(Engine& Runtime, GameValue Self, GameValue KeyCode)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Behavior::GameLoopIsConfirm(Runtime, GameLoopLogic::GetInstance(Runtime), KeyCode) != 0)
	{
		return 32;
	}

	if (Behavior::GameLoopIsBack(Runtime, GameLoopLogic::GetInstance(Runtime), KeyCode) != 0)
	{
		return 64;
	}

	switch (int(Runtime.GameAction(Self, KeyCode)))
	{
		case 1:
		{
			return 1;
		}
		case 2:
		{
			return 4;
		}
		case 5:
		{
			return 8;
		}
		case 6:
		{
			return 2;
		}
		case 8:
		{
			return 16;
		}
		default:
		{
			switch (int(KeyCode))
			{
				case 35:
				{
					return 524288;
				}
				case 42:
				{
					return 1048576;
				}
				case 48:
				{
					return 262144;
				}
				case 49:
				{
					return 512;
				}
				case 50:
				{
					return 1024;
				}
				case 51:
				{
					return 2048;
				}
				case 52:
				{
					return 4096;
				}
				case 53:
				{
					return 8192;
				}
				case 54:
				{
					return 16384;
				}
				case 55:
				{
					return 32768;
				}
				case 56:
				{
					return 65536;
				}
				case 57:
				{
					return 131072;
				}
				default:
				{
					return 0;
				}
			}
		}
	}
}

void GameCanvasLogic::KeyPressed(Engine& Runtime, GameValue Self, GameValue Key)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Instance = GameLoopLogic::GetInstance(Runtime);
	GameLoopLogic::PressKey(Runtime, Instance, GameCanvasLogic::KeyMask(Runtime, Self, Key));
}

void GameCanvasLogic::KeyReleased(Engine& Runtime, GameValue Self, GameValue Key)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Instance = GameLoopLogic::GetInstance(Runtime);
	GameLoopLogic::ReleaseKey(Runtime, Instance, GameCanvasLogic::KeyMask(Runtime, Self, Key));
}

void GameCanvasLogic::Paint(Engine& Runtime, GameValue Self, GameValue Canvas)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Now = Runtime.GameTime();
	Runtime.SetField(Self,
		FieldId::GameCanvasLastFrameTime,
		LongMath::Subtract(Now, Runtime.Field(Self, FieldId::GameCanvasStartTime)));
	Runtime.SetField(Self, FieldId::GameCanvasStartTime, Runtime.GameTime());
	static_cast<void>(std::max<GameValue>(1, Runtime.Field(Self, FieldId::GameCanvasLastFrameTime)));
	Runtime.SetBrushFont(Canvas, DrawingContextLogic::GetFont(Runtime));
	const GameValue Instance = GameLoopLogic::GetInstance(Runtime);
	const GameValue DrawingContext = Runtime.New(Kind::DrawingContext);
	DrawingContextLogic::InitializeDrawingContext(Runtime, DrawingContext, Canvas);
	GameLoopLogic::Draw(Runtime, Instance, DrawingContext);
}

void GameCanvasLogic::PointerDragged(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Behavior::GameLoopPointerMove(Runtime, GameLoopLogic::GetInstance(Runtime), PointerX, PointerY);
}

void GameCanvasLogic::PointerPressed(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Behavior::GameLoopPointerDown(Runtime, GameLoopLogic::GetInstance(Runtime), PointerX, PointerY);
}

void GameCanvasLogic::PointerReleased(Engine& Runtime, GameValue Self, GameValue PointerX, GameValue PointerY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Behavior::GameLoopPointerUp(Runtime, GameLoopLogic::GetInstance(Runtime), PointerX, PointerY);
}

void GameCanvasLogic::ShowNotify(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameLoopLogic::Resume(Runtime, GameLoopLogic::GetInstance(Runtime));
}

void GameCanvasLogic::SizeChanged(Engine& Runtime, GameValue Self, GameValue Width, GameValue Height)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	static_cast<void>(GameLoopLogic::AssignWidth(Runtime, GameLoopLogic::GetInstance(Runtime), Width));
	static_cast<void>(GameLoopLogic::AssignHeight(Runtime, GameLoopLogic::GetInstance(Runtime), Height));
}

void MusicPlayerLogic::Disable(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::MusicPlayer, __FUNCTION__);

	Runtime.SetField(Runtime.Static(Kind::MusicPlayer, Shared::MusicPlayerSingleton), FieldId::MusicPlayerEnabled, 0);
}

void MusicPlayerLogic::Enable(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::MusicPlayer, __FUNCTION__);

	Runtime.SetField(Runtime.Static(Kind::MusicPlayer, Shared::MusicPlayerSingleton), FieldId::MusicPlayerEnabled, 1);
}

GameValue MusicPlayerLogic::GetVolume(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::MusicPlayer, __FUNCTION__);

	return Runtime.Field(Runtime.Static(Kind::MusicPlayer, Shared::MusicPlayerSingleton), FieldId::MusicPlayerVolume);
}

void MusicPlayerLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::MusicPlayer, __FUNCTION__);

	const GameValue MusicPlayer = Runtime.New(Kind::MusicPlayer);
	MusicPlayerLogic::InitializeMusicPlayer(Runtime, MusicPlayer);
	Runtime.SetStatic(Kind::MusicPlayer, Shared::MusicPlayerSingleton, MusicPlayer);
}

void MusicPlayerLogic::InitializeMusicPlayer(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::MusicPlayerCurrentTrack, -1);
	Runtime.SetField(Self, FieldId::MusicPlayerVolume, 75);
	Runtime.SetField(Self, FieldId::MusicPlayerEnabled, 1);
}

bool MusicPlayerLogic::IsEnabled(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::MusicPlayer, __FUNCTION__);

	return Runtime.Field(Runtime.Static(Kind::MusicPlayer, Shared::MusicPlayerSingleton), FieldId::MusicPlayerEnabled);
}

bool MusicPlayerLogic::Play(Engine& Runtime, GameValue Track)
{
	Frame Scope(Runtime, Kind::MusicPlayer, __FUNCTION__);

	GameValue Music = Runtime.Static(Kind::MusicPlayer, Shared::MusicPlayerSingleton);
	GameValue Tracks = Runtime.Field(Music, FieldId::MusicPlayerTrackPaths);

	if (!Runtime.Field(Music, FieldId::MusicPlayerEnabled) || !Tracks || Track < 0 || Track >= Runtime.Length(Tracks) ||
		Runtime.Field(Music, FieldId::MusicPlayerCurrentTrack) == Track)
	{
		return false;
	}

	try
	{
		MusicPlayerLogic::Stop(Runtime);
		GameValue Path = Runtime.At(Tracks, Track);

		if (!Path)
		{
			return false;
		}

		GameValue Class = Runtime.New(Kind::Class);
		GameValue Stream = Runtime.OpenResource(Class, Path);
		GameValue Player = Runtime.CreatePlayer(Stream, Runtime.Intern(GameMessages::MusicPlayerPlayLabel));
		Runtime.SetField(Music, FieldId::MusicPlayerPlayer, Player);
		Runtime.PreparePlayer(Player);
		Runtime.PrefetchPlayer(Player);
		Runtime.SetLoopCount(Player, -1);

		GameValue Volume = Runtime.PlayerControl(Player, Runtime.Intern(GameMessages::MusicPlayerPlayLabel2));
		Runtime.Check(Volume, Kind::VolumeControl);
		Runtime.SetVolumeLevel(Volume, Runtime.Field(Music, FieldId::MusicPlayerVolume));
		Runtime.StartPlayer(Player);
		Runtime.SetField(Music, FieldId::MusicPlayerCurrentTrack, Track);
		return true;
	}

	catch (const Fault& Error)
	{
		if (!Runtime.Is(Error.ExceptionHandle, Kind::Exception))
		{
			throw;
		}

		Runtime.LogException(Error.ExceptionHandle);
		return false;
	}
}

void MusicPlayerLogic::SetPlaylist(Engine& Runtime, GameValue SetPlaylistData)
{
	Frame Scope(Runtime, Kind::MusicPlayer, __FUNCTION__);

	try
	{
		Runtime.SetField(Runtime.Static(Kind::MusicPlayer, Shared::MusicPlayerSingleton),
			FieldId::MusicPlayerTrackPaths,
			SetPlaylistData);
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

bool MusicPlayerLogic::SetVolume(Engine& Runtime, GameValue Volume)
{
	Frame Scope(Runtime, Kind::MusicPlayer, __FUNCTION__);

	if (Runtime.Field(Runtime.Static(Kind::MusicPlayer, Shared::MusicPlayerSingleton), FieldId::MusicPlayerEnabled) ==
		0)
	{
		return false;
	}

	if (Runtime.Field(
			Runtime.Static(Kind::MusicPlayer, Shared::MusicPlayerSingleton), FieldId::MusicPlayerTrackPaths) == 0)
	{
		return false;
	}

	if (Runtime.Field(
			Runtime.Static(Kind::MusicPlayer, Shared::MusicPlayerSingleton), FieldId::MusicPlayerCurrentTrack) == -1)
	{
		return false;
	}

	if (Runtime.Field(Runtime.Static(Kind::MusicPlayer, Shared::MusicPlayerSingleton), FieldId::MusicPlayerPlayer) == 0)
	{
		return false;
	}

	const GameValue Player =
		Runtime.Field(Runtime.Static(Kind::MusicPlayer, Shared::MusicPlayerSingleton), FieldId::MusicPlayerPlayer);
	const GameValue ControllableGetControl =
		Runtime.PlayerControl(Player, Runtime.Intern(GameMessages::MusicPlayerPlayLabel2));
	Runtime.Check(ControllableGetControl, Kind::VolumeControl);
	static_cast<void>(Runtime.SetVolumeLevel(ControllableGetControl, Volume));
	Runtime.SetField(
		Runtime.Static(Kind::MusicPlayer, Shared::MusicPlayerSingleton), FieldId::MusicPlayerVolume, Volume);
	return true;
}

bool MusicPlayerLogic::Stop(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::MusicPlayer, __FUNCTION__);
	GameValue Music = Runtime.Static(Kind::MusicPlayer, Shared::MusicPlayerSingleton);
	GameValue Player = Runtime.Field(Music, FieldId::MusicPlayerPlayer);

	if (!Player || Runtime.Field(Music, FieldId::MusicPlayerCurrentTrack) == -1)
	{
		return false;
	}

	try
	{
		Runtime.StopPlayer(Player);
		Runtime.ReleasePlayer(Player);
		Runtime.ClosePlayer(Player);
		Runtime.SetField(Music, FieldId::MusicPlayerPlayer, 0);
		Runtime.SetField(Music, FieldId::MusicPlayerCurrentTrack, -1);
		return true;
	}

	catch (const Fault& Error)
	{
		if (!Runtime.Is(Error.ExceptionHandle, Kind::MediaException))
		{
			throw;
		}

		Runtime.LogException(Error.ExceptionHandle);
		return false;
	}
}

void MusicPlayerLogic::UpdateTrack(Engine& Runtime, GameValue Track)
{
	Frame Scope(Runtime, Kind::MusicPlayer, __FUNCTION__);

	GameValue Music = Runtime.Static(Kind::MusicPlayer, Shared::MusicPlayerSingleton);
	bool Enabled = Runtime.Field(Music, FieldId::MusicPlayerEnabled) != 0;

	if (Enabled && Track != -1)
	{
		MusicPlayerLogic::Play(Runtime, Track);
	}
	else if (Enabled || Track != -1)
	{
		MusicPlayerLogic::Stop(Runtime);
	}
}
