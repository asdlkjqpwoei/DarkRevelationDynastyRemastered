#include "Behavior.h"
#include "Desktop.h"
#include "Symbols.h"

bool Engine::FinishedIntro()
{
	return Is(GameLoopLogic::CurrentScene(*this), Kind::Combat);
}

bool Engine::InStory()
{
	if (!Canvas)
	{
		return false;
	}

	GameValue Scene = GameLoopLogic::CurrentScene(*this);
	return Scene && (Is(Scene, Kind::StorySlides) || Is(Scene, Kind::StoryScene));
}

void Engine::Key(int Code, bool Down)
{
	if (Code == FastForward)
	{
		AdvanceHeld = Down;

		if (Down)
		{
			StoryTicks = 0;
		}

		return;
	}

	if (Code == Skip)
	{
		Code = Back;
	}

	if (Canvas && Code)
	{
		(Down ? GameCanvasLogic::KeyPressed : GameCanvasLogic::KeyReleased)(*this, Canvas, Code);
	}
}

void Engine::UpdateStory()
{
	if (StoryKey)
	{
		Key(StoryKey, false);
		StoryKey = 0;
	}

	if (!AdvanceHeld && !SkipStory)
	{
		return;
	}

	if (!InStory())
	{
		AdvanceHeld = false;
		SkipStory = false;
		return;
	}

	if (StoryTicks % 8 == 0)
	{
		StoryKey = Attack;
		Key(StoryKey, true);
	}

	++StoryTicks;
}
