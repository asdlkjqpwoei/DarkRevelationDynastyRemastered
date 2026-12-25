#include "Behavior.h"
#include "Desktop.h"

void Desktop::TestMenus(Engine& Session, int Frame)
{
	const GameValue Loop = GameLoopLogic::Instance(Session);
	const GameValue Title = GameLoopLogic::CurrentScene(Session);

	if (Frame > 350)
	{
		throw std::runtime_error("Menu regression did not reach normal shutdown");
	}

	if (!Title || Session.Field(Loop, FieldId::GameLoopTransitionActive))
	{
		return;
	}

	if (Session.Is(Title, Kind::LogoScene))
	{
		SceneLogic::DispatchPress(Session, Title, 64);
		return;
	}

	if (!Session.Is(Title, Kind::TitleScene))
	{
		throw std::runtime_error("Unexpected scene before exit");
	}

	if (Session.Static(Kind::TitleScene, Shared::TitleSceneStarted))
	{
		SceneLogic::DispatchPress(Session, Title, 32);
		return;
	}

	if (Session.Field(Title, FieldId::TitleSceneActionIndex) < 12)
	{
		return;
	}

	constexpr std::array<Kind::Index, 6> Panels = {
		Kind::HeroPicker, Kind::LoadSlotPanel, Kind::VolumePanel, Kind::HelpPanel, Kind::AboutPanel, Kind::ExitAction};
	const GameValue Dialogs = SceneLogic::GetPanels(Session, Title);

	if (Session.Length(Session.Static(Kind::TitleScene, Shared::TitleSceneMenuText)) != Panels.size() ||
		Session.Length(DynastyAppLogic::GetStartupMessages(Session)) != 2)
	{
		throw std::runtime_error("Incorrect offline menu size");
	}

	if (MenuStep == 0)
	{
		SceneLogic::DispatchPress(Session, Title, 4);

		if (Session.Field(Title, FieldId::TitleSceneSelection) != 5)
		{
			throw std::runtime_error("Previous did not wrap to exit");
		}

		SceneLogic::DispatchPress(Session, Title, 16384);
	}

	if (MenuStep < 6)
	{
		if (Session.Field(Title, FieldId::TitleSceneSelection) != MenuStep)
		{
			throw std::runtime_error("Menu selection mismatch");
		}

		Video.Compose(1.0);
		Capture(Video.FrameImage(), MenuStep + 1);
		SceneLogic::DispatchPress(Session, Title, 32);
		const GameValue Stack = MenuStep == 1 || MenuStep == 5 ? Dialogs : Title;

		if (PanelStackLogic::SizeChildren(Session, Stack) != 1 ||
			Session.ObjectKind(PanelStackLogic::LastElementChildren(Session, Stack)) != Panels[MenuStep])
		{
			throw std::runtime_error("Wrong title action");
		}

		if (MenuStep < 5)
		{
			Behavior::PanelClose(Session, PanelStackLogic::LastElementChildren(Session, Stack));
			SceneLogic::DispatchPress(Session, Title, 8);
		}
	}
	else if (MenuStep == 6)
	{
		Video.Compose(1.0);
		Capture(Video.FrameImage(), 7);
		SceneLogic::DispatchPress(Session, Title, 64);

		if (!PanelStackLogic::IsEmptyChildren(Session, Dialogs) || Session.Field(Loop, FieldId::GameLoopExitRequested))
		{
			throw std::runtime_error("Cancelling exit changed the scene");
		}

		SceneLogic::DispatchPress(Session, Title, 8192);
	}
	else
	{
		SceneLogic::DispatchPress(Session, Title, 32);

		if (!Session.Field(Loop, FieldId::GameLoopExitRequested) ||
			PanelStackLogic::SizeChildren(Session, Dialogs) != 1)
		{
			throw std::runtime_error("Exit did not immediately stop the loop");
		}

		Log(L"PASS six title actions, wraparound, cancellation and direct shutdown");
	}

	++MenuStep;
}
