#include "TrainerWindow.h"
#include "TrainerIds.h"
#include <format>

#pragma comment(linker,                                                                                                \
	"/manifestdependency:\"type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")

static int Number(HWND Window, int Id, bool Optional = false)
{
	const HWND Field = GetDlgItem(Window, Id);
	const int Length = GetWindowTextLengthW(Field);

	if (Optional && !Length)
	{
		return -1;
	}

	wchar_t Input[16]{};

	if (Length < 1 || Length > 10 || GetWindowTextW(Field, Input, int(std::size(Input))) != Length)
	{
		return INT_MIN;
	}

	GameValue Value = 0;

	for (int Index = 0; Index < Length; ++Index)
	{
		if (Input[Index] < L'0' || Input[Index] > L'9')
		{
			return INT_MIN;
		}

		Value = Value * 10 + Input[Index] - L'0';
	}

	return Value <= INT32_MAX ? int(Value) : INT_MIN;
}

static void SetNumber(HWND Window, int Id, int Value)
{
	SetDlgItemTextW(Window, Id, Value < 0 ? L"" : std::to_wstring(Value).c_str());
}

static int Selected(HWND Window, int Id)
{
	const LRESULT Index = SendDlgItemMessageW(Window, Id, CB_GETCURSEL, 0, 0);
	return Index == CB_ERR ? -1 : int(SendDlgItemMessageW(Window, Id, CB_GETITEMDATA, WPARAM(Index), 0));
}

static void AddOption(HWND Window, int Id, const wchar_t* Name, int Index, bool Active)
{
	const LRESULT Row = SendDlgItemMessageW(Window, Id, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(Name));

	if (Row >= 0)
	{
		SendDlgItemMessageW(Window, Id, CB_SETITEMDATA, WPARAM(Row), Index);

		if (Active)
		{
			SendDlgItemMessageW(Window, Id, CB_SETCURSEL, WPARAM(Row), 0);
		}
	}
}

static int CatalogIndex(HWND Window)
{
	const LRESULT Row = SendDlgItemMessageW(Window, CatalogList, LB_GETCURSEL, 0, 0);
	return Row == LB_ERR ? -1 : int(SendDlgItemMessageW(Window, CatalogList, LB_GETITEMDATA, WPARAM(Row), 0));
}

void TrainerWindow::Close()
{
	if (Window)
	{
		DestroyWindow(Window);
		Window = nullptr;
	}

	Closing = false;
	Gear.clear();
	Editor.End();
}

bool TrainerWindow::Handle(MSG& Message, const Controls& Bindings)
{
	if (!Window || (Message.hwnd != Window && !IsChild(Window, Message.hwnd)))
	{
		return false;
	}

	if (Message.message == WM_KEYDOWN)
	{
		const int Key = int(Message.wParam);
		wchar_t Type[24]{};
		GetClassNameW(Message.hwnd, Type, int(std::size(Type)));
		const std::wstring_view Control(Type);
		const bool Field = Control == L"Edit";
		const bool Dropped = Control == L"ComboBox" && SendMessageW(Message.hwnd, CB_GETDROPPEDSTATE, 0, 0);

		if (!Dropped && (Key == VK_ESCAPE || (!Field && Bindings.Lookup(Key, false) == EditValues)))
		{
			Closing = true;
			return true;
		}

		if (Key == VK_RETURN && (Field || Control == L"ListBox"))
		{
			if (!(Message.lParam & (1LL << 30)))
			{
				const int Id = GetDlgCtrlID(Message.hwnd);

				if (Id == SearchEdit || Id == CountEdit || Id == CatalogList)
				{
					Command(GiveButton, BN_CLICKED);
				}
				else
				{
					Trigger(Confirm);
				}
			}

			return true;
		}

		if (Field && Page == CombatTab && (Key == VK_LEFT || Key == VK_RIGHT))
		{
			StepBattle(GetDlgCtrlID(Message.hwnd), Key == VK_LEFT ? -1 : 1);
			return true;
		}

		if (Field && Page == CombatTab && (Key == VK_UP || Key == VK_DOWN))
		{
			Trigger(Key == VK_UP ? Up : Down);
			return true;
		}
	}

	const bool Handled = IsDialogMessageW(Window, &Message) != FALSE;

	if (Handled && Message.message == WM_KEYDOWN && Message.wParam == VK_TAB)
	{
		RevealFocus();
	}

	return Handled;
}

int TrainerWindow::Layout(int Width, int Height)
{
	if (!Window || Width <= 0 || Height <= 0)
	{
		return Width;
	}

	const int XBar = GetSystemMetrics(SM_CXVSCROLL);
	const int YBar = GetSystemMetrics(SM_CYHSCROLL);
	const int W = std::min(Width, NaturalWidth + (Height < NaturalHeight ? XBar : 0));
	const int H = std::min(Height, NaturalHeight + (Width < NaturalWidth ? YBar : 0));
	const bool Side = Width >= W + 480 + 16;
	const int Left = Side ? Width - W - 8 : (Width - W) / 2;
	const int OldX = GetScrollPos(Window, SB_HORZ);
	const int OldY = GetScrollPos(Window, SB_VERT);
	SetWindowPos(Window, HWND_TOP, Left, (Height - H) / 2, W, H, SWP_NOACTIVATE | SWP_SHOWWINDOW);
	// Either scroll bar can consume the last few pixels needed by the other axis.
	const bool Horizontal = W < NaturalWidth || (H < NaturalHeight && W < NaturalWidth + XBar);
	const bool Vertical = H < NaturalHeight || (Horizontal && H < NaturalHeight + YBar);
	SCROLLINFO Bar{sizeof(SCROLLINFO),
		SIF_RANGE | SIF_PAGE | SIF_POS,
		0,
		NaturalWidth - 1,
		UINT(std::max(1, W - (Vertical ? XBar : 0))),
		OldX};
	SetScrollInfo(Window, SB_HORZ, &Bar, TRUE);
	Bar.nMax = NaturalHeight - 1;
	Bar.nPage = UINT(std::max(1, H - (Horizontal ? YBar : 0)));
	Bar.nPos = OldY;
	SetScrollInfo(Window, SB_VERT, &Bar, TRUE);
	ScrollWindowEx(Window,
		OldX - GetScrollPos(Window, SB_HORZ),
		OldY - GetScrollPos(Window, SB_VERT),
		nullptr,
		nullptr,
		nullptr,
		nullptr,
		SW_SCROLLCHILDREN | SW_INVALIDATE | SW_ERASE);
	return Side ? Left - 8 : Width;
}

bool TrainerWindow::Start(HWND Parent, Engine& Runtime)
{
	if (Window)
	{
		return false;
	}

	Editor.Begin(Runtime);
	SelectedLocation = -1;
	Window = CreateDialogParamW(GetModuleHandleW(nullptr),
		MAKEINTRESOURCEW(TrainerDialog),
		Parent,
		TrainerProc,
		reinterpret_cast<LPARAM>(this));

	if (!Window)
	{
		Close();
		return false;
	}

	SetWindowLongPtrW(Window, GWLP_ID, TrainerDialog);
	Initialize();
	RECT Size{};
	GetClientRect(Window, &Size);
	NaturalWidth = Size.right;
	NaturalHeight = Size.bottom;
	GetClientRect(Parent, &Size);
	Layout(Size.right, Size.bottom);

	if (IsWindowVisible(Parent) && GetForegroundWindow() == Parent)
	{
		const int Id = Editor.Available() ? GoldEdit : IDCANCEL;
		SetFocus(GetDlgItem(Window, Id));
		SendDlgItemMessageW(Window, Id, EM_SETSEL, 0, -1);
	}

	return true;
}

void TrainerWindow::Trigger(int Action)
{
	if (Action == Back || Action == Pause || Action == EditValues)
	{
		Closing = true;
	}
	else if (Action == Confirm)
	{
		const bool Applied = Submit(false);
		Closing = Applied && Page == CombatTab;
	}
	else if (Action == Up || Action == Down)
	{
		SendMessageW(Window, WM_NEXTDLGCTL, Action == Up, FALSE);
		RevealFocus();
	}
	else if (Action == Left || Action == Right)
	{
		const int Id = GetDlgCtrlID(GetFocus());

		if (Page == CombatTab && Id >= GoldEdit && Id <= CastEdit)
		{
			StepBattle(Id, Action == Left ? -1 : 1);
		}
		else
		{
			ShowPage(CombatTab + (Page - CombatTab + (Action == Left ? 4 : 1)) % 5);
		}
	}
}

INT_PTR CALLBACK TrainerWindow::TrainerProc(HWND Handle, UINT Event, WPARAM Param, LPARAM Data)
{
	TrainerWindow* Owner = reinterpret_cast<TrainerWindow*>(GetWindowLongPtrW(Handle, DWLP_USER));

	if (Event == WM_INITDIALOG)
	{
		Owner = reinterpret_cast<TrainerWindow*>(Data);
		SetWindowLongPtrW(Handle, DWLP_USER, Data);
		Owner->Window = Handle;
		return TRUE;
	}

	if (!Owner)
	{
		return FALSE;
	}

	if (Event == WM_HSCROLL || Event == WM_VSCROLL)
	{
		const int Axis = Event == WM_HSCROLL ? SB_HORZ : SB_VERT;
		SCROLLINFO Bar{sizeof(SCROLLINFO), SIF_ALL};
		GetScrollInfo(Handle, Axis, &Bar);
		int Target = Bar.nPos;

		switch (LOWORD(Param))
		{
			case SB_LINEUP:
			{
				Target -= 20;
				break;
			}
			case SB_LINEDOWN:
			{
				Target += 20;
				break;
			}
			case SB_PAGEUP:
			{
				Target -= int(Bar.nPage);
				break;
			}
			case SB_PAGEDOWN:
			{
				Target += int(Bar.nPage);
				break;
			}
			case SB_THUMBTRACK:
			{
				Target = Bar.nTrackPos;
				break;
			}
			case SB_THUMBPOSITION:
			{
				Target = Bar.nTrackPos;
				break;
			}
			default:
			{
				return FALSE;
			}
		}

		Owner->Scroll(Axis, Target);
		return TRUE;
	}

	switch (Event)
	{
		case WM_MOUSEWHEEL:
		{
			const int Axis = (GET_KEYSTATE_WPARAM(Param) & MK_SHIFT) ? SB_HORZ : SB_VERT;
			Owner->Scroll(Axis, GetScrollPos(Handle, Axis) - GET_WHEEL_DELTA_WPARAM(Param) * 48 / WHEEL_DELTA);
			return TRUE;
		}
		case WM_ERASEBKGND:
		{
			HDC Draw = reinterpret_cast<HDC>(Param);
			const int Offset = GetScrollPos(Handle, SB_VERT);
			RECT Client{};
			GetClientRect(Handle, &Client);
			FillRect(Draw, &Client, GetSysColorBrush(COLOR_BTNFACE));
			RECT Units{0, 0, 256, 31};
			MapDialogRect(Handle, &Units);
			const RECT Strip{0, -Offset, Client.right, Units.bottom - Offset};
			SetDCBrushColor(Draw, RGB(46, 32, 32));
			FillRect(Draw, &Strip, static_cast<HBRUSH>(GetStockObject(DC_BRUSH)));
			return TRUE;
		}
		case WM_COMMAND:
		{
			if (!Owner->Loading)
			{
				Owner->Command(LOWORD(Param), HIWORD(Param));
			}

			return TRUE;
		}
		case WM_CTLCOLORSTATIC:
		{
			const int Id = GetDlgCtrlID(reinterpret_cast<HWND>(Data));

			if (Id == TrainerHeading || Id == HeroCaption)
			{
				HDC Draw = reinterpret_cast<HDC>(Param);
				SetTextColor(Draw, Id == TrainerHeading ? RGB(255, 204, 126) : RGB(255, 245, 229));
				SetBkColor(Draw, RGB(46, 32, 32));
				SetDCBrushColor(Draw, RGB(46, 32, 32));
				return reinterpret_cast<INT_PTR>(GetStockObject(DC_BRUSH));
			}

			if (Id == StatusCaption || (Id >= CombatSection && Id % 100 == 0) || Id == SpeedSection ||
				Id == BaseSection || Id == EffectSection || Id == TemplateSection)
			{
				HDC Draw = reinterpret_cast<HDC>(Param);
				SetTextColor(Draw, Id == StatusCaption ? RGB(38, 83, 100) : RGB(126, 60, 24));
				SetBkColor(Draw, GetSysColor(COLOR_BTNFACE));
				return reinterpret_cast<INT_PTR>(GetSysColorBrush(COLOR_BTNFACE));
			}

			return FALSE;
		}
		case WM_CLOSE:
		{
			Owner->Closing = true;
			return TRUE;
		}
		default:
		{
			return FALSE;
		}
	}
}

void TrainerWindow::ChooseGear()
{
	const int Index = Selected(Window, ItemList);

	if (size_t(Index) >= Gear.size())
	{
		EnableWindow(GetDlgItem(Window, ApplyButton), FALSE);
		return;
	}

	const GearEdit& Item = Gear[Index];
	SelectedLocation = Item.Location;
	SendDlgItemMessageW(Window, QualityList, CB_RESETCONTENT, 0, 0);
	constexpr const wchar_t* Qualities[] = {L"普通", L"优秀", L"精良", L"史诗"};

	for (int Rank = 0; Rank < 4; ++Rank)
	{
		AddOption(Window, QualityList, Qualities[Rank], Rank, Item.Quality == Rank);
	}

	for (const CatalogItem& Choice : Editor.Catalog())
	{
		if (Choice.Special >= 0 && Choice.Definition == Item.Definition)
		{
			AddOption(Window,
				QualityList,
				Choice.Name.c_str(),
				Choice.Special + 4,
				Item.Quality == 4 && Item.Special == Choice.Special);
		}
	}

	SetNumber(Window, PowerEdit, Item.Power);
	SetNumber(Window, UpgradeEdit, Item.Upgrade);
	SetDlgItemTextW(Window, ItemSummary, std::format(L"当前攻防  {}", Item.Total).c_str());

	for (int Row = 0; Row < int(Item.Modifiers.size()); ++Row)
	{
		const ModifierEdit& Modifier = Item.Modifiers[Row];
		SendDlgItemMessageW(Window, AffixFirst + Row, CB_SETCURSEL, Modifier.Type + 1, 0);
		SetNumber(Window, ValueFirst + Row, Modifier.Type < 0 ? -1 : std::max(0, Modifier.Value));
		EnableWindow(GetDlgItem(Window, ValueFirst + Row), Modifier.Type >= 0);
	}

	EnableWindow(GetDlgItem(Window, ApplyButton), TRUE);
}

void TrainerWindow::ChooseSkill(bool CurveOnly)
{
	const int Index = Selected(Window, SkillList);

	if (Index < 0)
	{
		return;
	}

	const SkillEdit Edit = Editor.Skill(Index, CurveOnly ? Selected(Window, CurveList) : 0);

	if (!CurveOnly)
	{
		SetNumber(Window, RankEdit, Edit.Rank);
		SetNumber(Window, RequiredEdit, Edit.Base.Level);
		SetNumber(Window, CostEdit, Edit.Base.Cost);
		SetNumber(Window, GrowthEdit, Edit.Base.Growth);
		SendDlgItemMessageW(Window, CurveList, CB_SETCURSEL, Edit.Level - 1, 0);
	}

	for (int Channel = 0; Channel < 2; ++Channel)
	{
		const bool Used = Edit.Channels[Channel] >= 0;
		SetNumber(Window, EffectFirst + Channel, Used ? Edit.Values[Channel] : -1);
		EnableWindow(GetDlgItem(Window, EffectFirst + Channel), Used);
	}

	SetDlgItemTextW(Window, SkillDescription, Edit.Description.c_str());
	const Wide Status = std::format(L"生效 {} 级   ·   下方为 {} 级的效果", Edit.Effective, Edit.Level);
	SetDlgItemTextW(Window, SkillStatus, Status.c_str());
}

void TrainerWindow::ChooseTemplate()
{
	const int Index = CatalogIndex(Window);
	const bool Valid = size_t(Index) < Editor.Catalog().size();
	const bool Regular = Valid && Editor.Catalog()[Index].Definition >= 0 && Editor.Catalog()[Index].Special < 0;
	EnableWindow(GetDlgItem(Window, GiveButton), Valid);

	for (int Id : {TemplatePower, TemplateLevel, TemplatePrice, ResetButton, ApplyButton})
	{
		EnableWindow(GetDlgItem(Window, Id), Regular);
	}

	const EquipmentBase Base = Regular ? Editor.Equipment(Editor.Catalog()[Index].Definition) : EquipmentBase{};
	SetNumber(Window, TemplatePower, Regular ? Base.Power : -1);
	SetNumber(Window, TemplateLevel, Regular ? Base.Level : -1);
	SetNumber(Window, TemplatePrice, Regular ? Base.Price : -1);
}

void TrainerWindow::Command(int Id, int Notice)
{
	if (Id == IDCANCEL)
	{
		Closing = true;
		return;
	}

	if (!Editor.Available())
	{
		return;
	}

	if (Id >= CombatTab && Id <= ItemTab && Notice == BN_CLICKED)
	{
		ShowPage(Id);
	}
	else if (Id == SearchEdit && Notice == EN_CHANGE)
	{
		Filter();
	}
	else if (Id == CatalogList && Notice == LBN_SELCHANGE)
	{
		ChooseTemplate();
	}
	else if (Id == ItemList && Notice == CBN_SELCHANGE)
	{
		ChooseGear();
	}
	else if ((Id == SkillList || Id == CurveList) && Notice == CBN_SELCHANGE)
	{
		ChooseSkill(Id == CurveList);
	}
	else if (Id >= AffixFirst && Id < AffixFirst + 9 && Notice == CBN_SELCHANGE)
	{
		const int Type = Selected(Window, Id);
		const int Value = ValueFirst + Id - AffixFirst;
		EnableWindow(GetDlgItem(Window, Value), Type >= 0);

		if (Type < 0 || Number(Window, Value) < 0)
		{
			SetNumber(Window, Value, Type < 0 ? -1 : 1);
		}
	}
	else if (Id == GiveButton && Notice == BN_CLICKED)
	{
		int Location = -1;
		const bool Given = Editor.Give(CatalogIndex(Window), Number(Window, CountEdit), Location);

		if (Given && Location >= 0)
		{
			SelectedLocation = Location;
			ShowPage(ItemTab);
		}

		SetDlgItemTextW(Window,
			StatusCaption,
			Given ? L"已放入背包。正常保存游戏后保留。" : L"发放失败。请检查数量、背包空位和道具上限。");
	}
	else if (Id == IDOK)
	{
		Trigger(Confirm);
	}
	else if ((Id == ApplyButton || Id == ResetButton) && Notice == BN_CLICKED)
	{
		Submit(Id == ResetButton);
	}
}

void TrainerWindow::Filter()
{
	wchar_t Query[80]{};
	GetDlgItemTextW(Window, SearchEdit, Query, int(std::size(Query)));
	SendDlgItemMessageW(Window, CatalogList, WM_SETREDRAW, FALSE, 0);
	SendDlgItemMessageW(Window, CatalogList, LB_RESETCONTENT, 0, 0);

	for (size_t Index = 0; Index < Editor.Catalog().size(); ++Index)
	{
		const Wide& Name = Editor.Catalog()[Index].Name;

		if (Name.find(Query) == Wide::npos)
		{
			continue;
		}

		const LRESULT Row =
			SendDlgItemMessageW(Window, CatalogList, LB_ADDSTRING, 0, reinterpret_cast<LPARAM>(Name.c_str()));

		if (Row >= 0)
		{
			SendDlgItemMessageW(Window, CatalogList, LB_SETITEMDATA, Row, Index);
		}
	}

	SendDlgItemMessageW(Window, CatalogList, LB_SETCURSEL, 0, 0);
	SendDlgItemMessageW(Window, CatalogList, WM_SETREDRAW, TRUE, 0);
	InvalidateRect(GetDlgItem(Window, CatalogList), nullptr, TRUE);
	ChooseTemplate();
}

void TrainerWindow::Initialize()
{
	Loading = true;
	SetDlgItemTextW(Window, HeroCaption, Editor.Identity().c_str());

	if (Editor.Available())
	{
		SendDlgItemMessageW(Window, SearchEdit, EM_SETLIMITTEXT, 79, 0);
		SetNumber(Window, CountEdit, 1);

		for (int Index = 0; Index < 10; ++Index)
		{
			AddOption(Window, SkillList, Editor.Skill(Index).Name.c_str(), Index, Index == 0);
		}

		for (int Level = 1; Level <= int(EffectCurve{}.size()); ++Level)
		{
			AddOption(Window, CurveList, std::to_wstring(Level).c_str(), Level, Level == 1);
		}

		for (int Row = 0; Row < 9; ++Row)
		{
			AddOption(Window, AffixFirst + Row, L"无词条", -1, true);

			for (size_t Index = 0; Index < Editor.Affixes().size(); ++Index)
			{
				AddOption(Window, AffixFirst + Row, Editor.Affixes()[Index].c_str(), int(Index), false);
			}
		}
	}

	ShowPage(CombatTab);
	Loading = false;
}

void TrainerWindow::LoadBattle()
{
	const BattleEdit Edit = Editor.Battle();
	SetNumber(Window, GoldEdit, Edit.Gold);
	SetNumber(Window, HealthEdit, Edit.Health);
	SetNumber(Window, ManaEdit, Edit.Mana);

	for (int Index = 0; Index < 3; ++Index)
	{
		SetNumber(Window, PotionEdit + Index, Edit.Counts[Index]);
	}

	CheckDlgButton(Window, ReviveBox, Edit.Revive ? BST_CHECKED : BST_UNCHECKED);
	SetNumber(Window, AttackEdit, Edit.Speeds.Attack);
	SetNumber(Window, MovementEdit, Edit.Speeds.Movement);
	SetNumber(Window, CastEdit, Edit.Speeds.Cast);
}

void TrainerWindow::LoadGear()
{
	Gear = Editor.Inventory();
	SendDlgItemMessageW(Window, ItemList, CB_RESETCONTENT, 0, 0);

	for (size_t Index = 0; Index < Gear.size(); ++Index)
	{
		AddOption(Window, ItemList, Gear[Index].Name.c_str(), int(Index), Gear[Index].Location == SelectedLocation);
	}

	if (Selected(Window, ItemList) < 0)
	{
		SendDlgItemMessageW(Window, ItemList, CB_SETCURSEL, 0, 0);
	}

	ChooseGear();
}

void TrainerWindow::LoadHero()
{
	const HeroBase Base = Editor.HeroValues();

	for (int Index = 0; Index < int(Base.Attributes.size()); ++Index)
	{
		SetNumber(Window, AttributeFirst + Index, Base.Attributes[Index]);
	}

	for (int Index = 0; Index < int(Base.Overrides.size()); ++Index)
	{
		SetNumber(Window, BaseFirst + Index, Base.Overrides[Index]);
	}

	SetDlgItemTextW(Window, HeroTotals, Editor.Totals().c_str());
}

void TrainerWindow::RevealFocus()
{
	HWND Focus = GetFocus();

	if (!IsChild(Window, Focus))
	{
		return;
	}

	RECT Box{}, Client{};
	GetWindowRect(Focus, &Box);
	MapWindowPoints(nullptr, Window, reinterpret_cast<POINT*>(&Box), 2);
	GetClientRect(Window, &Client);
	const int DX = Box.left < 0 ? Box.left : std::max(0L, Box.right - Client.right);
	const int DY = Box.top < 0 ? Box.top : std::max(0L, Box.bottom - Client.bottom);
	Scroll(SB_HORZ, GetScrollPos(Window, SB_HORZ) + DX);
	Scroll(SB_VERT, GetScrollPos(Window, SB_VERT) + DY);
}

void TrainerWindow::Scroll(int Axis, int Position)
{
	const int Previous = GetScrollPos(Window, Axis);
	SetScrollPos(Window, Axis, Position, TRUE);
	const int Shift = Previous - GetScrollPos(Window, Axis);

	if (Shift)
	{
		ScrollWindowEx(Window,
			Axis == SB_HORZ ? Shift : 0,
			Axis == SB_VERT ? Shift : 0,
			nullptr,
			nullptr,
			nullptr,
			nullptr,
			SW_SCROLLCHILDREN | SW_INVALIDATE | SW_ERASE);
	}
}

void TrainerWindow::ShowPage(int Tab)
{
	Page = Tab;
	const int Section = (Page - CombatTab + 3) * 100;
	const bool Available = Editor.Available();
	CheckRadioButton(Window, CombatTab, ItemTab, Page);
	int Group = 0;

	for (HWND Child = GetWindow(Window, GW_CHILD); Child; Child = GetWindow(Child, GW_HWNDNEXT))
	{
		const int Id = GetDlgCtrlID(Child);

		if (Id >= CombatSection && Id <= ItemSection && Id % 100 == 0)
		{
			Group = Id;
		}

		if (Id == StatusCaption)
		{
			break;
		}

		if (Group)
		{
			ShowWindow(Child, Group == Section ? SW_SHOWNOACTIVATE : SW_HIDE);
			EnableWindow(Child, Available);
		}
		else if (Id >= CombatTab && Id <= ItemTab)
		{
			EnableWindow(Child, Available);
		}
	}

	EnableWindow(GetDlgItem(Window, ApplyButton), Available);
	EnableWindow(GetDlgItem(Window, ResetButton), Available);

	if (!Available)
	{
		SetDlgItemTextW(Window, StatusCaption, DesktopMessages::EditorUnavailable);
		return;
	}

	static constexpr const wchar_t* Hints[] = {L"输入后按回车应用并返回。Esc 放弃未应用的修改。",
		L"上限与攻防最多 32767，百分比为 0–100。",
		L"应用所选等级的参数。重置保留已学等级。",
		L"可搜编号、名称、职业。模板仅调整普通装备。",
		L"词条按原始数值填写。特殊品质仅列出匹配的装备。"};
	static constexpr const wchar_t* ApplyLabels[] = {
		L"应用战斗与资源", L"应用人物属性", L"应用技能数据", L"应用装备模板", L"应用单件修改"};
	static constexpr const wchar_t* ResetLabels[] = {
		L"恢复原速", L"还原职业基础值", L"还原本技能全等级", L"还原本模板", L"撤销未应用的改动"};
	SetDlgItemTextW(Window, StatusCaption, Hints[Page - CombatTab]);
	SetDlgItemTextW(Window, ApplyButton, ApplyLabels[Page - CombatTab]);
	SetDlgItemTextW(Window, ResetButton, ResetLabels[Page - CombatTab]);

	switch (Page)
	{
		case CombatTab:
		{
			LoadBattle();
			break;
		}
		case HeroTab:
		{
			LoadHero();
			break;
		}
		case SkillsTab:
		{
			ChooseSkill(false);
			break;
		}
		case CatalogTab:
		{
			Filter();
			break;
		}
		case ItemTab:
		{
			LoadGear();
			break;
		}
	}
}

void TrainerWindow::StepBattle(int Id, int Direction)
{
	if (!Editor.Available() || Id < GoldEdit || Id > CastEdit)
	{
		return;
	}

	if (Id == ReviveBox)
	{
		CheckDlgButton(Window, Id, Direction > 0 ? BST_CHECKED : BST_UNCHECKED);
		return;
	}

	const BattleEdit Limits = Editor.BattleLimits();
	const int Maximum[] = {Limits.Gold,
		Limits.Health,
		Limits.Mana,
		Limits.Counts[0],
		Limits.Counts[1],
		Limits.Counts[2],
		1,
		CombatSpeeds::MaximumBonus,
		CombatSpeeds::MaximumBonus,
		CombatSpeeds::MaximumBonus};
	const GameValue Step = Id == GoldEdit ? RewardRules::GoldPack : 1;
	const GameValue Value = std::max(0, Number(Window, Id)) + Direction * Step;
	SetNumber(Window, Id, int(std::clamp<GameValue>(Value, Id == HealthEdit ? 1 : 0, Maximum[Id - GoldEdit])));
	SendDlgItemMessageW(Window, Id, EM_SETSEL, 0, -1);
}

bool TrainerWindow::Submit(bool Reset)
{
	if (!Editor.Available())
	{
		return false;
	}

	bool Saved = false;
	const wchar_t* Error = L"请检查数值范围和 TableEdits.yaml 的读写权限。";

	switch (Page)
	{
		case CombatTab:
		{
			BattleEdit Edit = Editor.Battle();

			if (Reset)
			{
				Edit.Speeds = {};
			}
			else
			{
				Edit.Gold = Number(Window, GoldEdit);
				Edit.Health = Number(Window, HealthEdit);
				Edit.Mana = Number(Window, ManaEdit);

				for (int Index = 0; Index < 3; ++Index)
				{
					Edit.Counts[Index] = Number(Window, PotionEdit + Index);
				}

				Edit.Revive = IsDlgButtonChecked(Window, ReviveBox) == BST_CHECKED;
				Edit.Speeds = {Number(Window, AttackEdit), Number(Window, MovementEdit), Number(Window, CastEdit)};
			}

			Saved = Editor.ApplyBattle(Edit);
			Error = L"请检查生命、魔法、道具上限及速度（0–300）。";
			break;
		}
		case HeroTab:
		{
			HeroBase Base;

			for (int Index = 0; Index < int(Base.Attributes.size()); ++Index)
			{
				Base.Attributes[Index] = Number(Window, AttributeFirst + Index);
			}

			for (int Index = 0; Index < int(Base.Overrides.size()); ++Index)
			{
				Base.Overrides[Index] = Number(Window, BaseFirst + Index, true);
			}

			Saved = Editor.ApplyHero(Base, Reset);
			break;
		}
		case SkillsTab:
		{
			SkillEdit Edit = Editor.Skill(Selected(Window, SkillList), Selected(Window, CurveList));

			if (!Reset)
			{
				Edit.Rank = Number(Window, RankEdit);
				Edit.Base = {Number(Window, RequiredEdit), Number(Window, CostEdit), Number(Window, GrowthEdit)};
				Edit.Values = {Number(Window, EffectFirst), Number(Window, EffectSecond)};
			}

			Saved = Editor.ApplySkill(Edit, Reset);
			break;
		}
		case CatalogTab:
		{
			const int Index = CatalogIndex(Window);

			if (size_t(Index) < Editor.Catalog().size() && Editor.Catalog()[Index].Special < 0)
			{
				const EquipmentBase Base = {
					Number(Window, TemplatePower), Number(Window, TemplateLevel), Number(Window, TemplatePrice)};
				Saved = Editor.ApplyEquipment(Editor.Catalog()[Index].Definition, Base, Reset);
			}

			break;
		}
		case ItemTab:
		{
			const int Index = Selected(Window, ItemList);

			if (size_t(Index) >= Gear.size())
			{
				break;
			}

			GearEdit Edit = Gear[Index];
			const int Quality = Selected(Window, QualityList);
			Edit.Quality = std::min(Quality, 4);
			Edit.Special = Quality < 4 ? -1 : Quality - 4;
			Edit.Power = Number(Window, PowerEdit);
			Edit.Upgrade = Number(Window, UpgradeEdit);

			for (int Row = 0; Row < int(Edit.Modifiers.size()); ++Row)
			{
				const int Type = Selected(Window, AffixFirst + Row);
				const int Value = Number(Window, ValueFirst + Row);
				const ModifierEdit Previous = Edit.Modifiers[Row];

				if (Type != Previous.Type || Previous.Value >= 0 || Value != 0)
				{
					Edit.Modifiers[Row] = {Type, Value};
				}
			}

			Saved = Reset || Editor.ApplyGear(Edit);
			Error = L"基础值 0–32767，强化 0–20，词条请填有效整数。";
			break;
		}
	}

	if (Saved)
	{
		SetDlgItemTextW(Window, HeroCaption, Editor.Identity().c_str());

		if (Page == SkillsTab && !Reset)
		{
			ChooseSkill(true);
		}
		else if (Page == CatalogTab)
		{
			ChooseTemplate();
		}
		else
		{
			ShowPage(Page);
		}
	}

	SetDlgItemTextW(Window, StatusCaption, Saved ? (Reset ? L"已还原。" : L"已应用。") : Error);
	return Saved;
}
