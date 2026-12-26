#include "Behavior.h"
#include "Desktop.h"
#include "TrainerIds.h"

static void CheckMotion(Engine& Session, OfflineEditor& Model)
{
	const GameValue Scene = GameLoopLogic::CurrentScene(Session);
	const GameValue Actor = CombatLogic::GetPlayer(Session, Scene);
	const GameValue Sprite = Session.Field(Actor, FieldId::AnimatedObjectSprite);
	const GameValue Durations = Session.Field(Sprite, FieldId::SpriteResourceFrameDurations);
	const GameValue OriginalAction = AnimatedObjectLogic::GetAction(Session, Actor);
	const GameValue OriginalFrame = AnimatedObjectLogic::GetFrameIndex(Session, Actor);
	const GameValue Elapsed = Session.Field(Actor, FieldId::AnimatedObjectElapsedTicks);
	const GameValue Skip = Session.Field(Actor, FieldId::AnimatedObjectSkipTick);
	BattleEdit Values = Model.Battle();
	const BattleEdit Before = Values;
	Values.Speeds = {100, 150, 300};

	if (!Model.ApplyBattle(Values))
	{
		throw std::runtime_error("Speed edit rejected");
	}

	const GameValue Other = Session.New(Kind::EnemyActor);

	if (Session.MovementDistance(Actor, 0, 3) != 7 || Session.MovementDistance(Actor, 1, 3) != 7 ||
		Session.MovementDistance(Actor, 0, 3) != 8 || Session.MovementDistance(Other, 0, 3) != 3)
	{
		throw std::runtime_error("Movement scaling or actor isolation failed");
	}

	// Use a long first pose to count exactly how many animation ticks each channel receives.
	const int Actions[] = {0, 1, 2, 3, CombatRules::CurseHeroStrength};
	const int Expected[] = {2, 5, 2, 4, 8};

	for (size_t Index = 0; Index < std::size(Actions); ++Index)
	{
		const GameValue Timing = Session.At(Durations, Actions[Index]);
		const GameValue Hold = Session.At(Timing, 0);
		Session.SetAt(Timing, 0, 16);
		Session.SetField(Actor, FieldId::AnimatedObjectAction, Actions[Index]);
		Session.SetField(Actor, FieldId::AnimatedObjectFrameIndex, 0);
		Session.SetField(Actor, FieldId::AnimatedObjectElapsedTicks, 0);
		Session.SetField(Actor, FieldId::AnimatedObjectSkipTick, 0);
		Session.AdvanceBattleAnimation(Actor);
		Session.AdvanceBattleAnimation(Actor);
		Session.SetAt(Timing, 0, Hold);

		if (Session.Field(Actor, FieldId::AnimatedObjectElapsedTicks) != Expected[Index])
		{
			throw std::runtime_error("Attack, movement, casting or unmodified pose duration mismatch");
		}
	}

	Session.SetField(Actor, FieldId::AnimatedObjectAction, OriginalAction);
	Session.SetField(Actor, FieldId::AnimatedObjectFrameIndex, OriginalFrame);
	Session.SetField(Actor, FieldId::AnimatedObjectElapsedTicks, Elapsed);
	Session.SetField(Actor, FieldId::AnimatedObjectSkipTick, Skip);
	Values.Speeds.Cast = 301;
	Values.Gold = 2;

	if (Model.ApplyBattle(Values) || Model.Battle().Gold != Before.Gold || !Model.ApplyBattle(Before) ||
		Session.MovementDistance(Actor, 0, 3) != 3)
	{
		throw std::runtime_error("Invalid combat settings partially committed or speed reset failed");
	}
}

static int FindCatalogItem(const OfflineEditor& Model, int Definition, int Special, int Consumable = -1)
{
	for (size_t Index = 0; Index < Model.Catalog().size(); ++Index)
	{
		const CatalogItem& Choice = Model.Catalog()[Index];

		if (Choice.Definition == Definition && Choice.Special == Special && Choice.Consumable == Consumable)
		{
			return int(Index);
		}
	}

	throw std::runtime_error("Missing equipment or consumable");
}

static GearEdit Owned(const OfflineEditor& Model, int Location)
{
	for (const GearEdit& Item : Model.Inventory())
	{
		if (Item.Location == Location)
		{
			return Item;
		}
	}

	throw std::runtime_error("Missing item in bag");
}

static void CheckGear(Engine& Session, OfflineEditor& Model)
{
	const GameValue Hero = SaveGameLogic::CurrentHero(Session);
	const GameValue Bag = SaveGameLogic::ActiveInventory(Session);
	const int Potion = FindCatalogItem(Model, -1, -1, 0);
	const GameValue Count = SaveGameLogic::ItemCount(Session, 0);
	int Location = -1;

	if (Model.Catalog().size() != 615 || Model.Affixes().size() != 41 || !Model.Give(Potion, 1, Location) ||
		Model.Give(Potion, 100, Location) || SaveGameLogic::ItemCount(Session, 0) != Count + 1)
	{
		throw std::runtime_error("Unexpected catalog or consumable count");
	}

	const int Standard = FindCatalogItem(Model, 1, -1);
	const GameValue First = InventoryLogic::FindFreeSlot(Session, Bag);

	if (Model.Give(Standard, 33, Location) || First != InventoryLogic::FindFreeSlot(Session, Bag) ||
		!Model.Give(Standard, 2, Location))
	{
		throw std::runtime_error("Insufficient space caused a partial grant");
	}

	const int Target = Location;
	GearEdit Edit = Owned(Model, Target);
	const GearEdit Other = Owned(Model, Target + 1);
	Edit.Quality = 3;
	Edit.Power = 567;
	Edit.Upgrade = 8;
	Edit.Modifiers[0] = {3, 100};
	Edit.Modifiers[1] = {24, 25};
	Edit.Modifiers[8] = {6, 16};

	if (!Model.ApplyGear(Edit) || Owned(Model, Target).Total != 567 + Model.Equipment(1).Power ||
		Owned(Model, Target + 1).Power != Other.Power || Owned(Model, Target + 1).Modifiers != Other.Modifiers)
	{
		throw std::runtime_error("Single equipment edit or isolation failed");
	}

	++Edit.Upgrade;
	const GameValue Granted = InventoryLogic::GetItemAt(Session, Bag, First);

	if (!Model.ApplyGear(Edit) || Owned(Model, Target).Power != 567 + EquipmentLogic::SpecialValue(Session, Granted))
	{
		throw std::runtime_error("Enhancement did not update the custom base stat");
	}

	Edit = Owned(Model, Target);
	--Edit.Upgrade;

	if (!Model.ApplyGear(Edit) || Owned(Model, Target).Power != 567)
	{
		throw std::runtime_error("Enhancement reversal did not preserve the base stat");
	}

	Edit.Modifiers[2] = {41, 5};
	Edit.Power = 123;

	if (Model.ApplyGear(Edit) || Owned(Model, Target).Power != 567)
	{
		throw std::runtime_error("Invalid affix partially applied");
	}

	Edit = Owned(Model, Target);
	Edit.Quality = 4;
	Edit.Special = 95;

	if (Model.ApplyGear(Edit))
	{
		throw std::runtime_error("Mismatched special quality accepted");
	}

	Edit.Special = 0;

	if (!Model.ApplyGear(Edit) || Owned(Model, Target).Special != 0 || Owned(Model, Target).Modifiers != Edit.Modifiers)
	{
		throw std::runtime_error("Quality change rerolled the equipment");
	}

	const int Weapon = FindCatalogItem(Model, 8, 84);
	const int Armor = FindCatalogItem(Model, 109, 0);

	if (!Model.Give(Weapon, 1, Location) || Owned(Model, Location).Special != 84 || !Model.Give(Armor, 1, Location) ||
		Owned(Model, Location).Special != 0)
	{
		throw std::runtime_error("Special weapon or set armor was not granted");
	}

	const GearEdit Worn = Owned(Model, 0);
	GearEdit Boost = Worn;
	Boost.Power += 200;
	Boost.Modifiers[0] = {9, 100};
	const GameValue AttackBefore = HeroStatsLogic::GetAttackPower(Session, Hero);

	if (!Model.ApplyGear(Boost) || HeroStatsLogic::GetAttackPower(Session, Hero) <= AttackBefore ||
		Model.Skill(0).Effective != 23 || !Model.ApplyGear(Worn))
	{
		throw std::runtime_error("Equipped stat refresh or skill curve bounds failed");
	}

	SaveGameLogic::SaveInventory(Session);
	ItemLogic::Clear(Session, InventoryLogic::GetItemAt(Session, Bag, First));
	SaveGameLogic::LoadInventory(Session, SaveGameLogic::SelectedSlot(Session));
	const GearEdit Restored = Owned(Model, Target);

	if (Restored.Modifiers != Edit.Modifiers || Restored.Power != 567 || Restored.Upgrade != 8 ||
		Restored.Special != 0 || Restored.Quality != 4)
	{
		throw std::runtime_error("Equipment record round-trip failed");
	}
}

static void CheckTables(Desktop& Host, Engine& Session, OfflineEditor& Model)
{
	const GameValue Loaded = Session.Static(Kind::GameText, Shared::GameTextInstance);
	const GameValue Requirements = Session.Field(Loaded, FieldId::GameTextSkillRequirements);
	const GameValue Curves = Session.Field(Loaded, FieldId::GameTextSkillEffects);
	const GameValue Wolf = Session.At(Curves, Session.At(Session.At(Requirements, 15), 1));
	const GameValue Master = Session.At(Curves, Session.At(Session.At(Requirements, 29), 0));

	for (GameValue Level = 0; Level < Session.Length(Wolf); ++Level)
	{
		if (Wolf == Master || Session.At(Wolf, Level) != Session.At(Master, Level))
		{
			throw std::runtime_error("Shared summon effects must have independent rows with identical defaults");
		}
	}

	const GameValue Hero = SaveGameLogic::CurrentHero(Session);
	const GameValue Entry = HeroStatsLogic::GetSkillAt(Session, Hero, 0);
	const HeroBase Previous = Model.HeroValues();
	const EquipmentBase Template = Model.Equipment(1);
	HeroBase Base = Previous;
	Base.Attributes = {110, 120, 130, 140};
	Base.Overrides = {200, 50, 310, 260, 50, 40};

	if (!Model.ApplyHero(Base, false) || HeroStatsLogic::SkillTableEntry(Session, Hero, 0) != 110 ||
		HeroStatsLogic::GetMaxHealth(Session, Hero) != 200 || HeroStatsLogic::GetHealth(Session, Hero) > 200 ||
		HeroStatsLogic::GetMaxMana(Session, Hero) != 5000 || HeroStatsLogic::GetMana(Session, Hero) > 5000 ||
		Session.Field(Hero, FieldId::HeroStatsBaseAttack) != 310 ||
		Session.Field(Hero, FieldId::HeroStatsBaseDefense) != 260)
	{
		throw std::runtime_error("Hero base or current HP/MP clamp failed");
	}

	Base.Attributes[2] = 1000;

	if (Model.ApplyHero(Base, false) || Model.HeroValues().Attributes[2] != 130 ||
		!Model.ApplyEquipment(1, {411, 2, 300}, false))
	{
		throw std::runtime_error("Table validation or equipment baseline failed");
	}

	const GameValue Item = Session.New(Kind::Equipment);
	EquipmentLogic::InitializeEquipment(Session, Item, 1);

	if (EquipmentLogic::RequiredLevel(Session, Item) != 2 || EquipmentLogic::BasePrice(Session, Item) != 300 ||
		EquipmentLogic::UpgradePercent(Session, Item) != 411)
	{
		throw std::runtime_error("Equipment table did not reach the game");
	}

	SkillEdit Edit = Model.Skill(0, 3);
	const SkillEdit Original = Edit;
	Edit.Base = {2, 12, 3};
	Edit.Rank = 3;
	Edit.Values = {178, 209};

	if (!Model.ApplySkill(Edit, false) || SkillDefinitionLogic::CurrentEffect(Session, Entry, 0) != 178 ||
		SkillDefinitionLogic::CurrentEffect(Session, Entry, 1) != 209 ||
		SkillDefinitionLogic::ManaCost(Session, Entry) != 1800 ||
		SkillDefinitionLogic::RequiredLevel(Session, Entry) != 2)
	{
		throw std::runtime_error("Learned level, effect curve or mana cost mismatch");
	}

	Edit.Values[1] = 32768;
	Edit.Rank = 15;

	if (Model.ApplySkill(Edit, false) || Model.Skill(0).Rank != 3)
	{
		throw std::runtime_error("Invalid skill effect changed learned rank");
	}

	Engine Next(Host);
	const GameValue Data = Next.Static(Kind::GameText, Shared::GameTextInstance);
	GameTextLogic::ReadResource(Next, Data, Next.Intern(ResourceNames::PathResAccessDat));
	Next.LoadTrainerRules();

	if (Next.At(Next.At(Next.Field(Data, FieldId::GameTextSkillLookup), 0), 0) != 110 ||
		Next.At(Next.Field(Data, FieldId::GameTextUpgradePercentages), 1) != 411 ||
		Next.At(Next.Field(Data, FieldId::GameTextSkillCosts), 0) != 12 ||
		Next.At(Next.At(Next.Field(Data, FieldId::GameTextSkillEffects), Edit.Channels[0]), 2) != 178)
	{
		throw std::runtime_error("Independent engine did not reload edited tables");
	}

	if (!Model.ApplyHero({}, true) || Model.HeroValues() != Previous || !Model.ApplyEquipment(1, {}, true) ||
		Model.Equipment(1) != Template || !Model.ApplySkill(Original, true) ||
		Model.Skill(0).Values != Original.Values || Model.Skill(0).Rank != 3)
	{
		throw std::runtime_error("Reset changed unrelated values");
	}

	SaveGameLogic::SetShortcut(Session, 0, 0);
	SaveGameLogic::SaveHeroSlots(Session);
	Edit = Model.Skill(0);
	Edit.Rank = 0;

	if (!Model.ApplySkill(Edit, false) || SaveGameLogic::Shortcut(Session, 0) != -1)
	{
		throw std::runtime_error("Forgotten skill remained on the shortcut bar");
	}

	if (!SaveGameLogic::LoadHeroSlots(Session) || Model.Skill(0).Rank != 3 ||
		SaveGameLogic::Shortcut(Session, 0) != 0 || !Model.ApplySkill(Edit, false))
	{
		throw std::runtime_error("Learned ranks or shortcuts did not round-trip through the hero save");
	}

	Edit.Rank = 1;

	if (!Model.ApplySkill(Edit, false) || SaveGameLogic::Shortcut(Session, 0) != 0)
	{
		throw std::runtime_error("Newly learned skill was not assigned");
	}
}

static void CheckInvalidFile(Desktop& Host, Engine& Session, OfflineEditor& Model)
{
	const Path File = Host.Folder() / L"TableEdits.yaml";
	const EquipmentBase Defaults = Model.Equipment(1);
	const std::string Invalid = "Item1: [75, 1, 100]\nItem1: [80, 2, 110]\n";
	std::ofstream(File) << Invalid;
	Session.LoadTrainerRules();
	const bool Changed = Model.ApplyEquipment(1, {400, 1, 100}, false);
	std::ifstream Input(File);
	const std::string Contents{std::istreambuf_iterator<char>(Input), std::istreambuf_iterator<char>()};

	if (Changed || Model.Equipment(1) != Defaults || Contents != Invalid)
	{
		throw std::runtime_error("Invalid table overrides were applied or overwritten");
	}

	Input.close();
	std::ofstream(File) << "# No table overrides\n";
	Session.LoadTrainerRules();
}

static void CheckKeys(Engine& Session, const Controls& Bindings)
{
	const GameValue Canvas = Session.ActiveCanvas(0);
	const int Keys[] = {'U', 'I', 'O', 'P', 'N', 'M'};
	const int Masks[] = {262144, 524288, 131072, 2048, 1048576, 32768};

	for (size_t Index = 0; Index < std::size(Keys); ++Index)
	{
		const int Code = Bindings.Lookup(Keys[Index], false);

		if (GameCanvasLogic::KeyMask(Session, Canvas, Code) != Masks[Index] ||
			(Index < 4 && Session.ToString(Session.SkillHint(Index)) != Wide(1, wchar_t(Keys[Index]))))
		{
			throw std::runtime_error("Incorrect gameplay action or shortcut label");
		}
	}

	for (int Key : {35, 42, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57})
	{
		if (GameCanvasLogic::KeyMask(Session, Canvas, Key))
		{
			throw std::runtime_error("Phone action still bound");
		}
	}
}

static void CheckMapAndPotion(Engine& Session, const Controls& Bindings)
{
	const GameValue Canvas = Session.ActiveCanvas(0);
	const GameValue Battle = Session.New(Kind::MovementTarget);
	MovementTargetLogic::InitializeMovementTarget(Session, Battle);
	const GameValue Rooms = Session.Array(Kind::ArrayOfObject, 1);
	Session.SetAt(Rooms, 0, Session.New(Kind::RoomLayout));
	Session.SetField(Battle, FieldId::MovementTargetRooms, Rooms);
	Session.SetField(
		Battle, FieldId::CombatPlayer, CombatLogic::GetPlayer(Session, GameLoopLogic::CurrentScene(Session)));
	const GameValue Panels = SceneLogic::GetPanels(Session, Battle);
	const GameValue Map = GameCanvasLogic::KeyMask(Session, Canvas, Bindings.Lookup('N', false));
	SceneLogic::DispatchPress(Session, Battle, Map);

	if (PanelStackLogic::SizeChildren(Session, Panels) != 1 ||
		!Session.Is(PanelStackLogic::LastElementChildren(Session, Panels), Kind::MiniMapPanel))
	{
		throw std::runtime_error("N did not open the battle map");
	}

	SceneLogic::DispatchPress(Session, Battle, Map);
	const GameValue Hero = SaveGameLogic::CurrentHero(Session);
	const GameValue Health = HeroStatsLogic::GetHealth(Session, Hero);
	const GameValue Count = SaveGameLogic::ItemCount(Session, 0);
	const GameValue Potion = GameCanvasLogic::KeyMask(Session, Canvas, Bindings.Lookup('M', false));
	HeroStatsLogic::SetHealth(Session, Hero, 1);
	SceneLogic::DispatchPress(Session, Battle, Potion);

	if (HeroStatsLogic::GetHealth(Session, Hero) <= 1 || SaveGameLogic::ItemCount(Session, 0) != Count - 1)
	{
		throw std::runtime_error("M did not consume one health potion after closing the map");
	}

	HeroStatsLogic::SetHealth(Session, Hero, Health);
}

static void CheckGrantDialog(Engine& Session, HWND Dialog)
{
	const GameValue Bag = SaveGameLogic::ActiveInventory(Session);
	const GameValue Slot = InventoryLogic::FindFreeSlot(Session, Bag);
	const GameValue Item = InventoryLogic::GetItemAt(Session, Bag, Slot);
	SendDlgItemMessageW(Dialog, CatalogTab, BM_CLICK, 0, 0);
	SendDlgItemMessageW(Dialog, GiveButton, BM_CLICK, 0, 0);

	if (ItemLogic::GetDefinitionIndex(Session, Item) != 1 || IsDlgButtonChecked(Dialog, ItemTab) != BST_CHECKED)
	{
		throw std::runtime_error("Grant button did not select the new item");
	}

	const GameValue Before = ItemLogic::GetQuantity(Session, Item);
	SendDlgItemMessageW(Dialog, QualityList, CB_SETCURSEL, 3, 0);
	SendDlgItemMessageW(Dialog, AffixFirst, CB_SETCURSEL, 25, 0);
	SendMessageW(Dialog, WM_COMMAND, MAKEWPARAM(AffixFirst, CBN_SELCHANGE), LPARAM(GetDlgItem(Dialog, AffixFirst)));
	SetDlgItemTextW(Dialog, ValueFirst, L"46");
	SetDlgItemTextW(Dialog, PowerEdit, L"12x");
	SendDlgItemMessageW(Dialog, ApplyButton, BM_CLICK, 0, 0);

	if (ItemLogic::GetQuantity(Session, Item) != Before || Session.Field(Item, FieldId::EquipmentQuality) == 3)
	{
		throw std::runtime_error("Invalid pasted text partially changed the equipment");
	}

	SetDlgItemTextW(Dialog, PowerEdit, L"532");
	SendDlgItemMessageW(Dialog, ApplyButton, BM_CLICK, 0, 0);
	const GameValue Affix = EquipmentLogic::ModifierAt(Session, Item, 0);

	if (ItemLogic::GetQuantity(Session, Item) != 532 || Session.Field(Item, FieldId::EquipmentQuality) != 3 || !Affix ||
		Session.Field(Affix, FieldId::ObjectListModifierType) != 24 ||
		Session.Field(Affix, FieldId::ObjectListModifierValue) != 46)
	{
		throw std::runtime_error("Equipment controls did not update the granted item");
	}
}

void Desktop::TestTrainer(Engine& Session)
{
	CheckKeys(Session, Bindings);
	// Let themed combo boxes render their selection for WM_PRINT without exposing or activating the test window.
	SetWindowLongPtrW(Window, GWL_EXSTYLE, WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_LAYERED);

	if (!SetLayeredWindowAttributes(Window, 0, 0, LWA_ALPHA))
	{
		throw std::runtime_error("Unable to isolate the trainer window");
	}

	SetWindowPos(Window, HWND_BOTTOM, -4096, -4096, 0, 0, SWP_NOSIZE | SWP_SHOWWINDOW | SWP_NOACTIVATE);
	Route('2', true);
	Route('2', false);
	const HWND Dialog = GetDlgItem(Window, TrainerDialog);

	MSG Arrow{};
	Arrow.hwnd = GetDlgItem(Dialog, GoldEdit);
	Arrow.message = WM_KEYDOWN;
	Arrow.wParam = VK_RIGHT;

	if (!Editor.Handle(Arrow, Bindings) ||
		GetDlgItemInt(Dialog, GoldEdit, nullptr, FALSE) != SaveGameLogic::Gold(Session) + RewardRules::GoldPack)
	{
		throw std::runtime_error("Keyboard adjustment of battle resources failed");
	}

	for (int Tab = CombatTab; Tab <= ItemTab; ++Tab)
	{
		SendDlgItemMessageW(Dialog, Tab, BM_CLICK, 0, 0);

		if (Tab == CatalogTab)
		{
			SetDlgItemTextW(Dialog, SearchEdit, L"普通 001");

			if (SendDlgItemMessageW(Dialog, CatalogList, LB_GETCOUNT, 0, 0) != 1)
			{
				throw std::runtime_error("Catalog search failed");
			}
		}

		if (Tab == ItemTab || Tab == SkillsTab)
		{
			const int List = Tab == ItemTab ? ItemList : SkillList;
			wchar_t Name[128]{};

			if (SendDlgItemMessageW(Dialog, List, CB_GETCURSEL, 0, 0) < 0 ||
				GetDlgItemTextW(Dialog, List, Name, int(std::size(Name))) == 0)
			{
				throw std::runtime_error("Empty skill or gear selection");
			}

			Log(Name);
		}

		CaptureWindow(1 + Tab - CombatTab);
	}

	CheckGrantDialog(Session, Dialog);
	CaptureWindow(6);
	RECT Size{};
	GetWindowRect(Window, &Size);
	const UINT Flags = SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE;
	SetWindowPos(Window, nullptr, 0, 0, 300, 320, Flags);
	SendMessageW(Dialog, WM_VSCROLL, SB_PAGEDOWN, 0);
	SendMessageW(Dialog, WM_HSCROLL, SB_PAGERIGHT, 0);

	if (!GetScrollPos(Dialog, SB_VERT) || !GetScrollPos(Dialog, SB_HORZ))
	{
		throw std::runtime_error("Small trainer window could not scroll");
	}

	SetWindowPos(Window, nullptr, 0, 0, Size.right - Size.left, Size.bottom - Size.top, Flags);
	Route(VK_ESCAPE, true);
	Route(VK_ESCAPE, false);
	ShowWindow(Window, SW_HIDE);
	TogglePause();
	Route('2', true);
	Route('2', false);
	Route(VK_ESCAPE, true);
	Route(VK_ESCAPE, false);

	if (!Paused || Editor.Open() || !Pressed.empty())
	{
		throw std::runtime_error("Reopening the editor lost pause state or held a key");
	}

	TogglePause();
	OfflineEditor Model;
	Model.Begin(Session);
	CheckMotion(Session, Model);
	CheckTables(*this, Session, Model);
	CheckGear(Session, Model);
	CheckMapAndPotion(Session, Bindings);
	CheckInvalidFile(*this, Session, Model);
	Model.End();

	if (Model.Available() || Model.ApplyBattle({}))
	{
		throw std::runtime_error("Closed editor retained an active session");
	}

	Log(L"PASS shortcuts, map, potion, trainer tabs, scrolling, speeds, hero and skill rules, grants and save reload");
}
