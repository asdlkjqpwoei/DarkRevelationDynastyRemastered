#include "Behavior.h"
#include "Desktop.h"
#include "TrainerIds.h"

void Desktop::TestAdventure(Engine& Session)
{
	OpenWindow(false);
	const GameValue Scene = GameLoopLogic::CurrentScene(Session);
	const GameValue Stack = SceneLogic::GetPanels(Session, Scene);
	const GameValue Previous = PanelStackLogic::SizeChildren(Session, Stack);
	const GameValue Menu = CombatLogic::GetMenu(Session, Scene);
	SceneLogic::OpenPanel(Session, Scene, Menu);
	OptionPanelLogic::SetSelection(Session, Menu, 4);
	SceneLogic::DispatchPress(Session, Scene, 32);
	const GameValue System = PanelStackLogic::LastElementChildren(Session, Stack);

	if (System == Menu || Session.ObjectKind(System) != Kind::GameMenu)
	{
		throw std::runtime_error("System menu did not open");
	}

	SceneLogic::DispatchPress(Session, Scene, 32);

	if (Session.ObjectKind(PanelStackLogic::LastElementChildren(Session, Stack)) != Kind::VolumePanel)
	{
		throw std::runtime_error("Music settings did not open");
	}

	SceneLogic::DispatchPress(Session, Scene, 64);

	if (PanelStackLogic::LastElementChildren(Session, Stack) != System)
	{
		throw std::runtime_error("Back skipped the system menu");
	}

	SceneLogic::DispatchPress(Session, Scene, 64);

	if (PanelStackLogic::LastElementChildren(Session, Stack) != Menu ||
		OptionPanelLogic::GetSelection(Session, Menu) != 4)
	{
		throw std::runtime_error("Parent menu lost its selection");
	}

	SceneLogic::DispatchPress(Session, Scene, 64);

	if (PanelStackLogic::SizeChildren(Session, Stack) != Previous)
	{
		throw std::runtime_error("Back left a hidden menu");
	}

	const GameValue Balance = SaveGameLogic::Gold(Session);

	const int OriginalSpeed = SpeedIndex;

	Route('2', true);
	Route('2', false);
	SetDlgItemTextW(GetDlgItem(Window, TrainerDialog), GoldEdit, L"321");
	Route(VK_ESCAPE, true);
	Route(VK_ESCAPE, false);

	if (SaveGameLogic::Gold(Session) != Balance || SpeedIndex != OriginalSpeed || Paused || Editor.Open() ||
		!Pulses.empty())
	{
		throw std::runtime_error("Editor cancellation leaked a change or input");
	}

	Route('2', true);
	Route('2', false);
	const HWND Dialog = GetDlgItem(Window, TrainerDialog);
	const HWND GoldInput = GetDlgItem(Dialog, GoldEdit);
	SendMessageW(GoldInput, EM_SETSEL, 0, -1);

	for (int Source : {int('8'), int('2'), int('5'), VK_BACK, int('6')})
	{
		SendMessageW(GoldInput, WM_CHAR, Source, 0);
	}

	if (!Editor.Open() || !Paused || !GoldInput || GetDlgItemInt(Dialog, GoldEdit, nullptr, FALSE) != 826)
	{
		throw std::runtime_error("Editor did not accept a numeric value");
	}

	CaptureWindow();
	Route(VK_RETURN, true);
	Route(VK_RETURN, false);

	if (SaveGameLogic::Gold(Session) != 826 || Paused || Editor.Open() || !Pulses.empty())
	{
		throw std::runtime_error("Editor confirmation failed");
	}

	SaveGameLogic::AddGold(Session, Balance - 826);
	TestTrainer(Session);
	const GameValue State = Session.New(Kind::CombatState);
	Session.SetField(State, FieldId::CombatStateStateIndex, 31);
	const GameValue Gold = Session.New(Kind::GoldPickup);
	Session.SetField(Gold, FieldId::GoldPickupCombat, Scene);
	Session.SetField(Gold, FieldId::GoldPickupCombatState, State);
	WorldObjectLogic::SetActive(Session, Gold, 1);
	GoldPickupLogic::TryCollect(Session, Gold);
	GoldPickupLogic::TryCollect(Session, Gold);

	if (SaveGameLogic::Gold(Session) != Balance + 31 || WorldObjectLogic::IsActive(Session, Gold))
	{
		throw std::runtime_error("Gold pickup was lost or repeated");
	}

	SaveGameLogic::AddGold(Session, INT32_MAX);

	if (SaveGameLogic::Gold(Session) != INT32_MAX)
	{
		throw std::runtime_error("Gold overflow");
	}

	const GameValue Entry = Session.New(Kind::CombatEntry);
	const GameValue Pickup = Session.New(Kind::ItemPickup);
	const GameValue Potion = Session.New(Kind::Consumable);
	ConsumableLogic::InitializeConsumable(Session, Potion, 0);
	ItemLogic::SetQuantity(Session, Potion, 2);
	const GameValue Limit = Session.At(Session.Static(Kind::Consumable, Shared::ConsumableSelectionOrder), 0);
	SaveGameLogic::AddItemCount(Session, 0, Limit - SaveGameLogic::ItemCount(Session, 0) - 1);
	Session.SetField(Entry, FieldId::CombatEntryItem, Potion);
	Session.SetField(Entry, FieldId::CombatEntryEntryFlag, 1);
	ItemPickupLogic::InitializeItemPickup(Session, Pickup, Scene, Entry);
	ItemPickupLogic::Tick(Session, Pickup);
	ItemPickupLogic::TryCollect(Session, Pickup);

	if (SaveGameLogic::ItemCount(Session, 0) != Limit || ItemLogic::GetQuantity(Session, Potion) != 1 ||
		!WorldObjectLogic::IsActive(Session, Pickup))
	{
		throw std::runtime_error("Partial stack was lost");
	}

	SaveGameLogic::AddItemCount(Session, 0, -1);
	ItemPickupLogic::TryCollect(Session, Pickup);

	if (SaveGameLogic::ItemCount(Session, 0) != Limit || WorldObjectLogic::IsActive(Session, Pickup))
	{
		throw std::runtime_error("Potion pickup failed to retry");
	}

	const GameValue Inventory = SaveGameLogic::ActiveInventory(Session);
	const GameValue Worn = SaveGameLogic::EquippedItems(Session);
	GameValue Equipment = 0;

	for (GameValue Index = 0; Index < Session.Length(Worn); ++Index)
	{
		const GameValue Candidate = Session.At(Worn, Index);

		if (Candidate && !ItemLogic::IsEmpty(Session, Candidate))
		{
			Equipment = Candidate;
			break;
		}
	}

	if (!Equipment)
	{
		throw std::runtime_error("Missing starter equipment");
	}

	const GameValue Slots = Session.Field(Inventory, FieldId::InventoryItems);

	for (GameValue Index = 0; Index < Session.Length(Slots); ++Index)
	{
		InventoryLogic::InsertItem(Session, Inventory, Equipment);
	}

	Session.SetField(Entry, FieldId::CombatEntryItem, Equipment);
	const GameValue Drop = Session.New(Kind::ItemPickup);
	ItemPickupLogic::InitializeItemPickup(Session, Drop, Scene, Entry);
	ItemPickupLogic::Tick(Session, Drop);

	if (!WorldObjectLogic::IsActive(Session, Drop) || !Session.Field(Drop, FieldId::ItemPickupCollected))
	{
		throw std::runtime_error("Full bag discarded equipment");
	}

	ItemLogic::Clear(Session, Session.At(Slots, 0));
	ItemPickupLogic::TryCollect(Session, Drop);

	if (WorldObjectLogic::IsActive(Session, Drop) || InventoryLogic::FindFreeSlot(Session, Inventory) >= 0)
	{
		throw std::runtime_error("Equipment pickup failed to retry");
	}

	for (int Facing : {0, 2})
	{
		const GameValue Shot = Session.New(Kind::ActorTextEffect);
		const GameValue Origin = Facing == 0 ? 40 : 920;
		Session.SetField(Shot, FieldId::BattleObjectCombat, Scene);
		Session.SetField(Shot, FieldId::ActorTextEffectOriginX, Origin);
		Session.SetField(Shot, FieldId::ActorTextEffectOriginY, 210);
		Session.SetField(Shot, FieldId::ActorTextEffectRoomWidth, 960);
		WorldObjectLogic::SetActive(Session, Shot, 1);
		WorldObjectLogic::SetPosition(Session, Shot, Origin, -40, 210);
		ActorTextEffectLogic::SetFacing(Session, Shot, Facing);

		for (int Tick = 0; Tick < 39; ++Tick)
		{
			if (!WorldObjectLogic::IsActive(Session, Shot))
			{
				throw std::runtime_error("Projectile expired inside room");
			}

			ActorTextEffectLogic::OnTick(Session, Shot);
		}

		const GameValue End = WorldObjectLogic::GetX2(Session, Shot);

		if (WorldObjectLogic::IsActive(Session, Shot) || (Facing == 0 ? End < 960 : End >= 0))
		{
			throw std::runtime_error("Projectile escaped room bounds");
		}

		const GameValue Targets = Session.New(Kind::Vector);
		Session.InitializeList(Targets, 1);
		Session.AppendElement(Targets, CombatLogic::GetPlayer(Session, Scene));
		Session.SetField(Shot, FieldId::ActorEffectTargets, Targets);
		Session.SetField(Shot, FieldId::ActorTextEffectHitActive, 1);
		WorldObjectLogic::SetActive(Session, Shot, 1);
		ActorTextEffectLogic::OnTargetHit(Session, Shot, CombatLogic::GetPlayer(Session, Scene));

		if (!WorldObjectLogic::IsActive(Session, Shot) || Session.Length(Targets))
		{
			throw std::runtime_error("Piercing shot kept an already resolved target");
		}
	}

	Session.ExerciseAttachments();
	Log(L"PASS menu stack, editor, gold, bag, consumables, projectile range and piercing");
}
