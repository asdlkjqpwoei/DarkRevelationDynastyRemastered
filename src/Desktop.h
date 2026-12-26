#pragma once
#include "Controls.h"
#include "MidiPlayer.h"
#include "TrainerWindow.h"
#include "Presentation.h"
#include <windows.h>
#include <set>
#include <xinput.h>

struct PadModifier
{
	bool Held = false;
	bool Used = false;
};

class Desktop
{
	public:
		explicit Desktop(bool Automated);
		~Desktop();

		inline const Path& Folder() const { return Directory; }

		inline bool Testing() const { return Test; }

		void Audio(const Bytes* Data, int Loops);
		void Log(const Wide& Message);
		void Present(Engine& Session, int Frame);
		int Run(const Wide& Command);
		void Wait(int Delay);

	protected:
		static LRESULT CALLBACK WindowProc(HWND Window, UINT Event, WPARAM W, LPARAM L);

		void ApplyController(const XINPUT_GAMEPAD& Pad);
		void Capture(const Bitmap& CapturedFrame, int Number);
		void CaptureWindow(int Number = 0);
		void CloseEditor();
		void CycleSpeed();
		void Draw(HDC Context);
		void HandleModifier(PadModifier& State, int Source, bool Held, bool FaceDown);
		void Input(Engine& Session);
		void Layout();
		void MeasureDisplay(int Frame);
		void OpenWindow(bool Visible);
		void PollController();
		void Pump();
		void ReadDisplay();
		void ReleaseBuffer();
		void Render(HDC Context, int Width, int Height);
		void ResetTiming();

		void Queue(int Source, int Code, bool IsDown);
		void Route(int Source, bool IsDown);
		void SampleFrame(Engine& Session, int Number);
		void SaveDisplay();
		void Script(Engine& Session, int Frame);
		void TestAdventure(Engine& Session);
		void TestControls();
		void TestDisplay();
		void TestIntro(Engine& Session, int Frame);
		void TestMenus(Engine& Session, int Frame);
		void TestTrainer(Engine& Session);
		void ToggleMute();
		void TogglePause();
		void UpdateTitle();

	private:
		friend class Engine;
		bool Test;
		Presentation Video;
		int SpeedIndex = 0;
		bool Timing = false;
		bool Preview = false;
		bool VerifyDisplay = false;
		bool HighResolutionTimer = false;
		bool RestartClock = true;
		int RenderScale = 2;
		int MotionFrames = 0;
		int PoseFrames = 0;
		int IntermediateFrames = 0;
		int DisplayFrames = 0;
		std::chrono::steady_clock::time_point Refresh;
		std::chrono::steady_clock::time_point TimingStart;
		Path Directory;
		std::ofstream Trace;
		std::ofstream Measurements;
		ULONG_PTR Gdi = 0;
		HWND Window = nullptr;
		HDC BufferContext = nullptr;
		HBITMAP BufferBitmap = nullptr;
		HGDIOBJ PreviousBitmap = nullptr;
		SIZE BufferSize{};
		HFONT Normal = nullptr;
		HFONT Heading = nullptr;
		Engine* Active = nullptr;
		std::map<int, int> Pressed;
		std::set<int> Previous;
		std::set<int> Pulses;
		RECT Area{};
		Controls Bindings;
		std::array<Wide, 2> PauseHints;
		bool Story = false;
		bool ControllerHints = false;
		bool Connected = false;
		TrainerWindow Editor;
		bool WasPaused = false;
		bool Paused = false;
		bool Closed = false;
		bool Muted = false;
		bool Dump = false;
		bool IntroTest = false;
		bool AdventureTest = false;
		bool MenuTest = false;
		int MenuStep = 0;
		bool SeenPixels = false;
		PadModifier BackButton;
		PadModifier Trigger;
		MidiPlayer Music;
		int MaxFrames = 1370;
		int LastFrame = 0;
		int Changes = 0;
		int PixelHash = 0;
		std::map<int, int> Steps;
		std::chrono::steady_clock::time_point Tick;
};
