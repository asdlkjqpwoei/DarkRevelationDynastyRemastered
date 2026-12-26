#pragma once
#include "Controls.h"
#include "OfflineEditor.h"
#include <windows.h>

class TrainerWindow
{
	public:
		inline bool Open() const { return Window != nullptr; }

		inline bool WantsClose() const { return Closing; }

		void Close();
		bool Handle(MSG& Message, const Controls& Bindings);
		int Layout(int Width, int Height);
		bool Start(HWND Parent, Engine& Runtime);
		void Trigger(int Action);

	protected:
		static INT_PTR CALLBACK TrainerProc(HWND Handle, UINT Event, WPARAM Param, LPARAM Data);

		void ChooseGear();
		void ChooseSkill(bool CurveOnly);
		void ChooseTemplate();
		void Command(int Id, int Notice);
		void Filter();
		void Initialize();
		void LoadBattle();
		void LoadGear();
		void LoadHero();
		void RevealFocus();
		void Scroll(int Axis, int Position);
		void ShowPage(int Tab);
		void StepBattle(int Id, int Direction);
		bool Submit(bool Reset);

	private:
		HWND Window = nullptr;
		OfflineEditor Editor;
		int NaturalWidth = 0;
		int NaturalHeight = 0;
		int Page = 0;
		bool Closing = false;
		bool Loading = false;
		int SelectedLocation = -1;
		std::vector<GearEdit> Gear;
};
