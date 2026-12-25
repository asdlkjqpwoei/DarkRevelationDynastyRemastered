#include "Behavior.h"
#include "Symbols.h"
#include "IntegerMath.h"
#include <algorithm>

void SceneTransitionLogic::Draw(Engine& Runtime, GameValue Transition, GameValue Context)
{
	GameValue* Live[] = {&Transition, &Context};
	Frame Scope(Runtime, Transition, __FUNCTION__, Live);
	GameValue Width = GameLoopLogic::ScreenWidth(Runtime);
	GameValue Height = GameLoopLogic::ScreenHeight(Runtime);
	DrawingContextLogic::SetColor(Runtime, Context, RenderColors::Black);
	DrawingContextLogic::FillRectangle(Runtime, Context, 0, 0, Width, Height);
	GameValue Step = Runtime.Field(Transition, FieldId::SceneTransitionPhase);

	const GameValue Loop = GameLoopLogic::GetInstance(Runtime);

	if (Step == Loading)
	{
		const GameValue Total = std::max<GameValue>(1, Runtime.Static(Kind::KeyMap, Shared::KeyMapSceneLoadSteps));
		const GameValue Loaded = std::clamp<GameValue>(GameLoopLogic::GetTransitionStep(Runtime, Loop), 0, Total);
		const GameValue BarWidth = Width * 2 / 3;
		const GameValue Left = (Width - BarWidth) / 2;
		const GameValue Top = Height / 2 + 8;
		DrawingContextLogic::SetColor(Runtime, Context, RenderColors::RgbE8D2AF);
		DrawingContextLogic::DrawString(
			Runtime, Context, Runtime.Intern(GameMessages::SceneTransitionDrawLabel), Width / 2, Top - 10, 33);
		DrawingContextLogic::SetColor(Runtime, Context, RenderColors::Rgb4E291A);
		DrawingContextLogic::FillRectangle(Runtime, Context, Left, Top, BarWidth, 2);
		DrawingContextLogic::SetColor(Runtime, Context, RenderColors::RgbFED677);
		DrawingContextLogic::FillRectangle(Runtime, Context, Left, Top, BarWidth * Loaded / Total, 2);
		return;
	}

	GameValue Scene = GameLoopLogic::GetActiveScene(Runtime, Loop);

	if (Step == Intro)
	{
		if (Scene)
		{
			Behavior::SceneDrawIntro(Runtime, Scene, Context);
		}

		return;
	}

	if (Scene)
	{
		GameValue Backdrop = SceneLogic::Backdrop(Runtime, Scene);
		DrawingContextLogic::DrawImage(Runtime, Context, Backdrop, 0, 0, 0);
	}

	GameValue Overlay = Runtime.Field(Transition, FieldId::SceneTransitionOverlay);

	if (Overlay)
	{
		for (GameValue Top = 0; Top < Height; Top += StripHeight)
		{
			DrawingContextLogic::DrawPixels(Runtime, Context, Overlay, 0, Width, 0, Top, Width, StripHeight, 1);
		}
	}
}

bool SceneTransitionLogic::HandleKey(Engine& Runtime, GameValue Self, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return false;
}

bool SceneTransitionLogic::HandlePointer(Engine& Runtime, GameValue Self, GameValue, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return false;
}

void SceneTransitionLogic::InitializeSceneTransition(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::SceneTransitionPhase, Begin);
	Runtime.SetField(Self, FieldId::SceneTransitionOpacity, 0);
}

void SceneTransitionLogic::Tick(Engine& Runtime, GameValue Transition)
{
	GameValue Loop = 0;
	GameValue* Live[] = {&Transition, &Loop};
	Frame Scope(Runtime, Transition, __FUNCTION__, Live);

	try
	{
		Loop = GameLoopLogic::GetInstance(Runtime);
		GameValue Opacity = Runtime.Field(Transition, FieldId::SceneTransitionOpacity);

		switch (Runtime.Field(Transition, FieldId::SceneTransitionPhase))
		{
			case Begin:
			{
				if (!Runtime.Field(Transition, FieldId::SceneTransitionOverlay))
				{
					GameValue Width = GameLoopLogic::ScreenWidth(Runtime);
					Runtime.SetField(Transition,
						FieldId::SceneTransitionOverlay,
						Runtime.Array(Kind::ArrayOfInt, Width * StripHeight));
				}

				bool FirstScene = !GameLoopLogic::GetActiveScene(Runtime, Loop);
				Runtime.SetField(Transition, FieldId::SceneTransitionPhase, FirstScene ? Loading : FadeOut);
				Runtime.SetField(Transition, FieldId::SceneTransitionOpacity, FirstScene ? 255 : 0);
				break;
			}
			case FadeOut:
			{
				if (Opacity + 32 < 255)
				{
					SetOpacity(Runtime, Transition, Opacity + 32);
				}
				else
				{
					Runtime.SetField(Transition, FieldId::SceneTransitionOpacity, 255);
					UnloadScene(Runtime, Loop);
				}

				if (!GameLoopLogic::GetActiveScene(Runtime, Loop))
				{
					Runtime.SetField(Transition, FieldId::SceneTransitionPhase, Loading);
					Runtime.SetField(Transition, FieldId::SceneTransitionOpacity, 255);
				}

				break;
			}
			case Loading:
			{
				LoadScene(Runtime, Transition, Loop);
				break;
			}
			case FadeIn:
			{
				SetOpacity(Runtime, Transition, std::max<GameValue>(0, Opacity - 32));

				if (Opacity <= 32)
				{
					Runtime.SetField(Transition, FieldId::SceneTransitionPhase, Begin);
					GameLoopLogic::FinishTransition(Runtime, Loop, 0);
					Runtime.SetField(Transition, FieldId::SceneTransitionOverlay, 0);
				}

				break;
			}
			case Intro:
			{
				GameValue Scene = GameLoopLogic::GetActiveScene(Runtime, Loop);

				if (Behavior::SceneHasIntro(Runtime, Scene))
				{
					Behavior::SceneAdvanceIntro(Runtime, Scene);
				}
				else
				{
					Runtime.SetField(Transition, FieldId::SceneTransitionPhase, FadeIn);
				}

				break;
			}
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
}

void SceneTransitionLogic::LoadScene(Engine& Runtime, GameValue Transition, GameValue Loop)
{
	GameValue Pending = GameLoopLogic::GetPendingScene(Runtime, Loop);

	if (Pending)
	{
		GameValue Step = GameLoopLogic::GetTransitionStep(Runtime, Loop);

		if (Step < Runtime.Static(Kind::KeyMap, Shared::KeyMapSceneLoadSteps))
		{
			// Each frame runs one loader callback, with the index before the increment.
			GameValue Index = GameLoopLogic::AdvanceTransitionStep(Runtime, Loop);
			Behavior::SceneLoadStep(Runtime, Pending, Index);
		}
		else
		{
			GameValue Width = GameLoopLogic::ScreenWidth(Runtime);
			GameValue Height = GameLoopLogic::ScreenHeight(Runtime);
			SceneLogic::SetBounds(Runtime, Pending, 0, 0, Width, Height);
			PanelLogic::SetVisible(Runtime, Pending, 1);
			GameLoopLogic::SetActiveScene(Runtime, Loop, Pending);
			SceneLogic::DrawInitialFrame(Runtime, Pending);
			GameLoopLogic::ResetTransitionStep(Runtime, Loop, 0);
			GameLoopLogic::ClearPendingScene(Runtime, Loop, 0);
			SetOpacity(Runtime, Transition, Runtime.Field(Transition, FieldId::SceneTransitionOpacity));
		}
	}

	if (!GameLoopLogic::GetPendingScene(Runtime, Loop))
	{
		GameValue Scene = GameLoopLogic::GetActiveScene(Runtime, Loop);
		bool PlayIntro = Behavior::SceneHasIntro(Runtime, Scene) != 0;
		Runtime.SetField(Transition, FieldId::SceneTransitionPhase, PlayIntro ? Intro : FadeIn);
	}
}

void SceneTransitionLogic::SetOpacity(Engine& Runtime, GameValue Transition, GameValue Opacity)
{
	Runtime.SetField(Transition, FieldId::SceneTransitionOpacity, Opacity);
	GameValue Overlay = Runtime.Field(Transition, FieldId::SceneTransitionOverlay);
	GameValue Alpha = IntMath::ShiftLeft(Opacity, 24);
	GameValue Count = Runtime.Length(Overlay);

	for (GameValue Pixel = 0; Pixel < Count; ++Pixel)
	{
		GameValue Color = Runtime.At(Overlay, Pixel) & 0xFFFFFF;
		Runtime.SetAt(Overlay, Pixel, IntMath::Or(Color, Alpha));
	}
}

void SceneTransitionLogic::UnloadScene(Engine& Runtime, GameValue Loop)
{
	GameValue Scene = GameLoopLogic::GetActiveScene(Runtime, Loop);
	PanelLogic::SetVisible(Runtime, Scene, 0);
	SceneLogic::ClosePanels(Runtime, Scene);
	SceneLogic::ReleaseBuffers(Runtime, Scene);
	Behavior::SceneOnSceneEvent(Runtime, Scene);
	GameLoopLogic::SetActiveScene(Runtime, Loop, 0);
	ResourceCacheLogic::Clear(Runtime);
}
