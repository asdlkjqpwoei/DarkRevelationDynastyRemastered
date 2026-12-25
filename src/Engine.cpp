#include "Behavior.h"
#include "Desktop.h"
#include <limits>

static constexpr GameValue ObjectTag = 0x5D32000000000000LL;
static constexpr GameValue ReferenceMask = 0x00000000FFFFFFFFLL;

Frame::Frame(Engine& InOwner, GameValue Receiver, Text Method, std::span<GameValue* const> InRoots)
	: Owner(InOwner), Function(Method), Roots(InRoots), Previous(Owner.Top)
{
	Owner.Resolve(Receiver);
	Owner.Top = this;
}

Frame::Frame(Engine& InOwner, Kind::Index ClassType, Text Method, std::span<GameValue* const> InRoots)
	: Owner(InOwner), Function(Method), Roots(InRoots), Previous(Owner.Top)
{
	Owner.Init(ClassType);
	Owner.Top = this;
}

Frame::~Frame()
{
	Owner.Top = Previous;
}

void Frame::RecordMap(GameValue Layer, GameValue Context, GameValue Camera, bool Foreground)
{
	MapRecorded = Owner.RecordMap(Layer, Context, Camera, Foreground);
}

void Frame::SetAnchor(const SpriteAnchor& Pose, SpriteMotion Motion)
{
	Anchor = Pose;
	Movement = Motion;
}

Engine::Engine(Desktop& InHost)
	: Host(InHost), Ready(Game.Types.size()), Globals(Game.Statics),
	  Surface(std::make_shared<Bitmap>(CanvasSize::Width, CanvasSize::Height, std::vector<uint32_t>(240 * 320)))
{
	HRSRC ResourceId = FindResourceW(nullptr, MAKEINTRESOURCEW(101), RT_RCDATA);
	HGLOBAL Data = LoadResource(nullptr, ResourceId);

	if (!Data)
	{
		throw std::runtime_error(Diagnostics::MissingMedia);
	}

	MediaData = {static_cast<const uint8_t*>(LockResource(Data)), SizeofResource(nullptr, ResourceId)};

	for (const ResourceInfo& Item : Game.Media)
	{
		if (Item.Start > MediaData.size() || Item.Length > MediaData.size() - Item.Start ||
			Item.ArtworkStart > MediaData.size() || Item.ArtworkLength > MediaData.size() - Item.ArtworkStart)
		{
			throw std::runtime_error(Diagnostics::InvalidMediaBounds);
		}
	}

	Time = Host.Testing()
		? 1700000000000LL
		: std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch())
			  .count();
	Seed = Time;
	Device = New(Kind::Display);
	DefaultFont = New(Kind::Font);
	Resolve(DefaultFont).Scalar = 14;
	KeyFont = New(Kind::Font);
	Resolve(KeyFont).Scalar = 10;
	Output = New(Kind::Graphics);
	Resolve(Output).Picture = Surface;

	Globals[Shared::SystemPrintStreamOut] = New(Kind::PrintStream);
}

void Engine::Boot()
{
	Midlet = New(Game.Entry);
	DynastyAppLogic::InitializeDynastyApp(*this, Midlet);
	GameLoopLogic::StartApp(*this, Midlet);

	if (!Canvas || !Runner)
	{
		throw std::runtime_error(Diagnostics::CanvasOrLoopDidNotInitialize);
	}

	try
	{
		GameLoopLogic::Run(*this, Runner);
	}

	catch (const Finished&)
	{
		GameLoopLogic::DestroyApp(*this, Midlet, 1);
	}
}

void Engine::CaptureBackdrop(GameValue BitmapHandle)
{
	if (BitmapHandle)
	{
		const std::shared_ptr<Bitmap>& Picture = Resolve(BitmapHandle).Picture;

		if (Picture)
		{
			Host.Video.Backdrop(*Picture);
		}
	}
}

void Engine::Exercise()
{
	GameValue ArrayId = Array(Kind::ArrayOfByte, 4);
	SetAt(ArrayId, 0, -1);
	SetAt(ArrayId, 3, 77);
	GameValue StoreName = String(L"unit");
	GameValue File = OpenRecordStore(StoreName, 1);
	GameValue Index = AppendRecord(File, ArrayId, 0, 4);
	Stores.clear();
	File = OpenRecordStore(StoreName, 1);
	GameValue Row = ReadRecord(File, Index);

	if (At(Row, 0) != -1 || At(Row, 3) != 77 || Length(Row) != 4 || Div(INT32_MIN, -1, false, false) != INT32_MIN)
	{
		throw std::runtime_error(Diagnostics::RecordRoundtripOrArithmeticFailed);
	}

	bool Caught = false;
	try
	{
		At(Row, -1);
	}

	catch (const Fault& Error)
	{
		Caught = Is(Error.ExceptionHandle, Kind::Exception);
	}

	if (!Caught)
	{
		throw std::runtime_error(Diagnostics::BoundsCheckFailed);
	}

	Resolve(Output).Brush = {0, 0, CanvasSize::Width, CanvasSize::Height, 0, DefaultFont};
	SetBrushColor(Output, 0x4090cd);
	FillRectangle(Output, 4, 3, 2, 2);

	if ((Surface->Pixels[724] & 0xffffff) != 0x4090cd || Surface->Pixels[726] != 0)
	{
		throw std::runtime_error(Diagnostics::RasterBoundsFailed);
	}

	if (Resource(L"/../outside") || Resource(L"/META-INF/MANIFEST.MF") || Resource(L"/cpid.txt"))
	{
		throw std::runtime_error(Diagnostics::UnexpectedResource);
	}

	int Scores = 0;

	for (const ResourceInfo& Item : Game.Media)
	{
		std::span<const uint8_t> Data = MediaData.subspan(Item.Start, Item.Length);

		if (Data.size() >= 4 && Data[0] == 'M' && Data[1] == 'T' && Data[2] == 'h' && Data[3] == 'd')
		{
			MidiPlayer::Exercise(Data);
			++Scores;
		}
	}

	if (Scores != 11)
	{
		throw std::runtime_error(Diagnostics::UnexpectedMidiCoverage);
	}

	Host.Log(L"PASS MIDI tracks " + std::to_wstring(Scores));
	Collect();
}

void Engine::RecordPose(GameValue Actor)
{
	const GameValue Sprite = Field(Actor, FieldId::AnimatedObjectSprite);
	const GameValue Action = Field(Actor, FieldId::AnimatedObjectAction);
	const GameValue Index = Field(Actor, FieldId::AnimatedObjectFrameIndex);
	const GameValue Durations = At(Field(Sprite, FieldId::SpriteResourceFrameDurations), Action);
	const int Hold = std::max(0, int(At(Durations, Index)) - 1);
	Host.Video.RecordPose(Actor, {Sprite, int(Index), int(Field(Actor, FieldId::AnimatedObjectElapsedTicks)), Hold});
}

void Engine::Reward(int Action)
{
	if (Action == 6)
	{
		ReviveEnabled = !ReviveEnabled;
		return;
	}

	if (Action < 3 || Action > 5)
	{
		return;
	}

	GameValue Scene = GameLoopLogic::CurrentScene(*this);

	if (!Scene || !Is(Scene, Kind::Combat) || !SaveGameLogic::CurrentHero(*this))
	{
		return;
	}

	GameValue Panels = SceneLogic::GetPanels(*this, Scene);

	if (Panels && PanelStackLogic::SizeChildren(*this, Panels) > 0)
	{
		return;
	}

	GameValue Dialog = New(Kind::RewardDialog);
	RewardDialogLogic::InitializeRewardDialog(*this, Dialog, Action);
	SceneLogic::OpenPanel(*this, Scene, Dialog);
}

void Engine::Validate(bool Strict)
{
	bool Ok = true;

	GameValue Scene = GameLoopLogic::CurrentScene(*this);

	if (Scene && Is(Scene, Kind::Combat))
	{
		GameValue Money = SaveGameLogic::Gold(*this);
		GameValue Level = SaveGameLogic::CurrentLevel(*this);
		Host.Log(L"Coins " + std::to_wstring(Money) + L" level " + std::to_wstring(Level));
		Ok = Money >= RewardRules::StartingGold + RewardRules::GoldPack + RewardRules::LevelPackGold &&
			Level >= 1 + RewardRules::LevelPackLevels &&
			UpgradeRatesLogic::DropMultiplier(*this) == RewardRules::DropPercent &&
			UpgradeRatesLogic::BreakableMultiplier(*this) == RewardRules::BreakablePercent;

		if (Strict)
		{
			GameValue Actor = CombatLogic::GetPlayer(*this, Scene);
			GameValue Hero = SaveGameLogic::CurrentHero(*this);
			HeroStatsLogic::SetHealth(*this, Hero, 0);
			HeroActorLogic::CheckRevival(*this, Actor);
			Ok = Ok && HeroActorLogic::Health(*this, Actor) == HeroActorLogic::MaxHealth(*this, Actor) &&
				SaveGameLogic::CurrentLevel(*this) == Level + RewardRules::ReviveLevels;
			SaveGameLogic::AddGold(*this, 11);
			Stores.clear();
			OpenRecordStore(String(L"DKIII"), 0);
			Ok = Ok && SaveGameLogic::LoadHeroSlots(*this) && SaveGameLogic::Gold(*this) == Money &&
				SaveGameLogic::CurrentLevel(*this) == Level;
			Host.Log(L"Restored coins " + std::to_wstring(SaveGameLogic::Gold(*this)) + L" level " +
				std::to_wstring(SaveGameLogic::CurrentLevel(*this)));
		}

		GameValue Menu = New(Kind::UpgradeOptions);
		UpgradeOptionsLogic::InitializeUpgradeOptions(*this, Menu, 4, 0);
		Ok = Ok && ToString(OptionPanelLogic::GetOptionAt(*this, Menu, 2)) == DesktopMessages::EngineNotice;
	}
	else
	{
		Ok = false;
	}

	if (Strict)
	{
		Host.Log(L"Checks " + std::to_wstring(Ok) + L" unexpected faults " + std::to_wstring(Failures));
	}

	if (Strict && (!Ok || Failures))
	{
		throw std::runtime_error(Diagnostics::GameplayOrOfflineContentCheckFailed);
	}
}

// Presentation may already have advanced the game clock. Never spin on a virtual timestamp.
void Engine::WaitForTick(GameValue Started, GameValue Interval)
{
	GameValue Remaining = Interval - (Time - Started);

	if (Remaining > 0)
	{
		int Delay = int(std::min<GameValue>(Remaining, 1000));
		const bool Loading =
			Runner && Field(Runner, FieldId::GameLoopTransitionActive) && Field(Runner, FieldId::GameLoopPendingScene);
		Host.Wait(Loading ? std::min<int>(DisplayRules::LoadingStepMs, Delay) : Delay);
		Time += Delay;
	}

	// Consume input after the final refresh, immediately before the next simulation step.
	if (PendingInput)
	{
		PendingInput = false;

		if (!Host.Testing() || Host.IntroTest)
		{
			Host.Input(*this);
		}

		UpdateStory();
	}
}

bool Engine::Revive(GameValue Actor)
{
	if (!ReviveEnabled || HeroActorLogic::Health(*this, Actor) > 0)
	{
		return false;
	}

	GameValue Hero = SaveGameLogic::CurrentHero(*this);

	for (int Count = 0; Count < RewardRules::ReviveLevels && SaveGameLogic::CurrentLevel(*this) < 99; ++Count)
	{
		HeroActorLogic::AwardExperience(*this, Actor, HeroStatsLogic::GetExperienceThreshold(*this, Hero));
	}

	BattleUnitLogic::Heal(*this, Actor, HeroActorLogic::MaxHealth(*this, Actor));
	BattleUnitLogic::AddMana(*this, Actor, HeroActorLogic::MaxMana(*this, Actor));
	GameValue Potions = SaveGameLogic::ItemCount(*this, 0);

	if (Potions < RewardRules::RevivePotions)
	{
		SaveGameLogic::AddItemCount(*this, 0, RewardRules::RevivePotions - Potions);
	}

	HeroActorLogic::QueueCaption(*this, Actor, String(DesktopMessages::ReviveCaption), RenderColors::ReviveCaption);
	return true;
}

void Engine::UpgradeMenu(GameValue Menus, GameValue Choice)
{
	for (int Index : {4, 10})
	{
		GameValue Options = At(Menus, Index);
		std::vector<GameValue>& Choices = Resolve(Options).Data;
		Choices.insert(Choices.begin() + 2, Choice);
	}
}

GameValue Engine::String(const Wide& Content)
{
	GameValue Ref = New(Kind::String);
	Resolve(Ref).String = Content;
	return Ref;
}

Wide Engine::ToString(GameValue Ref)
{
	if (!Ref)
	{
		return L"null";
	}

	const Object& Item = Resolve(Ref);

	if (Item.Type == Kind::Integer || Item.Type == Kind::Byte)
	{
		return std::to_wstring(Item.Scalar);
	}

	return Item.String;
}

GameValue Engine::Array(int Type, GameValue Size)
{
	if (Size < 0 || Size > 8388608)
	{
		Fail(Kind::ArrayIndexOutOfBoundsException);
	}

	GameValue Ref = New(Type);
	Resolve(Ref).Data.resize(size_t(Size));
	Allocated += size_t(Size) * sizeof(GameValue);
	return Ref;
}

GameValue Engine::At(GameValue Ref, GameValue Offset)
{
	return CheckedArray(Ref, Offset).Data[size_t(Offset)];
}

GameValue Engine::Field(GameValue Ref, int Index)
{
	return Resolve(Ref).Data.at(Index);
}

void Engine::Fill(GameValue Array, GameValue Start, std::initializer_list<GameValue> Values)
{
	for (GameValue Element : Values)
	{
		SetAt(Array, Start++, Element);
	}
}

GameValue Engine::Intern(std::wstring_view Content)
{
	std::map<Wide, GameValue, std::less<>>::const_iterator Found = Literals.find(Content);

	if (Found != Literals.end())
	{
		return Found->second;
	}

	Wide Key(Content);
	GameValue Ref = String(Key);
	Literals.emplace(std::move(Key), Ref);
	return Ref;
}

GameValue Engine::Length(GameValue Ref)
{
	return GameValue(Resolve(Ref).Data.size());
}

GameValue Engine::LoadTable(std::span<const TableNode> Nodes)
{
	const GameValue Root = ReadTable(Nodes);

	if (!Nodes.empty())
	{
		throw std::runtime_error(Diagnostics::TrailingGameTableData);
	}

	return Root;
}

GameValue Engine::Matrix(Kind::Index ElementType, std::initializer_list<GameValue> Shape)
{
	return AllocateRows(ElementType, Shape);
}

GameValue Engine::New(int Type)
{
	Init(Type);
	size_t Index;

	if (Free.empty())
	{
		Index = Heap.size();
		Heap.push_back(nullptr);
	}
	else
	{
		Index = Free.back();
		Host.Video.Forget(ObjectTag | GameValue(Index));
		Free.pop_back();
	}

	Heap[Index] = std::make_unique<Object>();
	Heap[Index]->Type = Type;
	Heap[Index]->Data.resize(Game.Types[Type].Slots);
	Allocated += sizeof(Object) + Heap[Index]->Data.size() * sizeof(GameValue);
	return ObjectTag | GameValue(Index);
}

int Engine::ObjectKind(GameValue Receiver)
{
	return Resolve(Receiver).Type;
}

void Engine::SetAt(GameValue Ref, GameValue Offset, GameValue Element)
{
	CheckedArray(Ref, Offset).Data[size_t(Offset)] = Element;
}

void Engine::SetField(GameValue Ref, int Index, GameValue Member)
{
	Resolve(Ref).Data.at(Index) = Member;
}

void Engine::SetStatic(int Type, int Index, GameValue Member)
{
	Init(Type);
	Globals.at(Index) = Member;
}

GameValue Engine::Static(int Type, int Index)
{
	Init(Type);
	return Globals.at(Index);
}

GameValue Engine::Divide(GameValue Left, GameValue Right, bool Long)
{
	return Div(Left, Right, Long, false);
}

GameValue Engine::Remainder(GameValue Left, GameValue Right, bool Long)
{
	return Div(Left, Right, Long, true);
}

void Engine::Check(GameValue Ref, int Type)
{
	if (Ref && !Is(Ref, Type))
	{
		Fail(Kind::ClassCastException);
	}
}

GameValue Engine::Div(GameValue Left, GameValue Right, bool Long, bool Modulo)
{
	if (!Right)
	{
		Fail(Kind::ArithmeticException);
	}

	if (Right == -1 && Left == (Long ? INT64_MIN : INT32_MIN))
	{
		return Modulo ? 0 : Left;
	}

	return Modulo ? Left % Right : Left / Right;
}

bool Engine::Is(GameValue Ref, int Type)
{
	return Ref && Matches(Resolve(Ref).Type, Type);
}

void Engine::Raise(GameValue Ref)
{
	if (!Ref)
	{
		Fail(Kind::NullPointerException);
	}

	throw Fault{Ref};
}

GameValue Engine::AllocateRows(Kind::Index ElementType, std::span<const GameValue> Shape)
{
	if (Shape.empty())
	{
		Fail(Kind::IllegalArgumentException);
	}

	if (Shape.size() == 1)
	{
		return Array(ElementType, Shape.front());
	}

	const GameValue Rows = Array(Kind::ArrayOfObject, Shape.front());

	for (GameValue& Row : Resolve(Rows).Data)
	{
		Row = AllocateRows(ElementType, Shape.subspan(1));
	}

	return Rows;
}

Object& Engine::CheckedArray(GameValue Ref, GameValue Offset)
{
	Object& Item = Resolve(Ref);

	if (uint64_t(Offset) >= Item.Data.size())
	{
		Fail(Kind::ArrayIndexOutOfBoundsException, std::to_wstring(Offset) + L"/" + std::to_wstring(Item.Data.size()));
	}

	return Item;
}

GameValue Engine::ReadTable(std::span<const TableNode>& Nodes)
{
	if (Nodes.empty())
	{
		throw std::runtime_error(Diagnostics::IncompleteGameTable);
	}

	const TableNode& Node = Nodes.front();
	Nodes = Nodes.subspan(1);

	if (Node.Type == Kind::None)
	{
		return 0;
	}

	if (Node.Type == Kind::String)
	{
		return Intern(Node.Label);
	}

	// Each instance owns its mutable rows, including empty child rows.
	const GameValue Result = Array(Node.Type, Node.Count);

	if (Node.Type == Kind::ArrayOfObject)
	{
		for (int Index = 0; Index < Node.Count; ++Index)
		{
			SetAt(Result, Index, ReadTable(Nodes));
		}
	}
	else if (Node.Numbers)
	{
		std::copy_n(Node.Numbers, Node.Count, Resolve(Result).Data.begin());
	}

	return Result;
}

void Engine::Init(int Type)
{
	if (!Type || Ready[Type])
	{
		return;
	}

	Ready[Type] = 1;
	const ClassInfo& Info = Game.Types[Type];
	Init(Info.Parent);

	if (Info.Initialize)
	{
		Info.Initialize(*this);
	}
}

bool Engine::Matches(int Actual, int Target) const
{
	if (Target == Kind::Object || Actual == Target)
	{
		return true;
	}

	if (Game.Types[Actual].ArrayType && Game.Types[Target].ArrayType)
	{
		return true;
	}

	if (Target == Kind::Throwable || Target == Kind::Exception)
	{
		return Game.Types[Actual].ExceptionType;
	}

	if (Target == Kind::IOException && Actual == Kind::EOFException)
	{
		return true;
	}

	if (Target == Kind::VolumeControl && Actual == Kind::Player)
	{
		return true;
	}

	for (int I = Actual; I; I = Game.Types[I].Parent)
	{
		if (I == Target)
		{
			return true;
		}

		for (int Contract : Game.Types[I].Interfaces)
		{
			if (Matches(Contract, Target))
			{
				return true;
			}
		}
	}

	return false;
}

void Engine::Collect()
{
	for (GameValue Ref : {Midlet, Canvas, Runner, Device, Output, DefaultFont, KeyFont, Audio})
	{
		Mark(Ref);
	}

	for (GameValue Ref : Globals)
	{
		Mark(Ref);
	}

	for (const std::pair<const Wide, GameValue>& Literal : Literals)
	{
		Mark(Literal.second);
	}

	for (Frame* Current = Top; Current; Current = Current->Previous)
	{
		for (const GameValue* Root : Current->Roots)
		{
			Mark(*Root);
		}
	}

	while (!Pending.empty())
	{
		Object* Item = Pending.back();
		Pending.pop_back();
		Mark(Item->Link);
		Mark(Item->Brush.Font);

		for (GameValue Ref : Item->Keys)
		{
			Mark(Ref);
		}

		for (GameValue Ref : Item->Data)
		{
			Mark(Ref);
		}
	}

	for (size_t I = 0; I < Heap.size(); ++I)
	{
		if (Heap[I] && !Heap[I]->Marked)
		{
			Heap[I].reset();
			Free.push_back(I);
		}
		else if (Heap[I])
		{
			Heap[I]->Marked = false;
		}
	}

	Allocated = 0;
}

void Engine::Fail(Kind::Index Error, const Wide& Detail)
{
	GameValue Exception = New(Error);
	const Text ErrorName = Game.Types[Error].Name;
	Wide Message = Wide(ErrorName.begin(), ErrorName.end()) + L" " + Detail;
	Resolve(Exception).String = Message;

	if (Error != Kind::IOException && Error != Kind::EOFException && Error != Kind::RecordStoreException &&
		Error != Kind::RecordStoreNotFoundException && Error != Kind::ClassNotFoundException)
	{
		++Failures;
	}

	if (++LastFault < 40 && (Host.Testing() || Failures))
	{
		for (Frame* Position = Top; Position; Position = Position->Previous)
		{
			Text Method = Position->Function;
			Message += L" " + Wide(Method.begin(), Method.end());
		}

		Host.Log(Message);
	}

	if (LastFault > 1024)
	{
		throw std::runtime_error(Diagnostics::RepeatedGameExceptions);
	}

	throw Fault{Exception};
}

void Engine::Mark(GameValue Ref)
{
	if ((Ref & ~ReferenceMask) == ObjectTag)
	{
		size_t Index = size_t(Ref & ReferenceMask);

		if (Index < Heap.size() && Heap[Index] && !Heap[Index]->Marked)
		{
			Heap[Index]->Marked = true;
			Pending.push_back(Heap[Index].get());
		}
	}
}

Object& Engine::Resolve(GameValue Ref)
{
	if (!Ref)
	{
		Fail(Kind::NullPointerException);
	}

	size_t Index = size_t(Ref & ReferenceMask);

	if ((Ref & ~ReferenceMask) != ObjectTag || Index >= Heap.size() || !Heap[Index])
	{
		throw std::runtime_error(Diagnostics::InvalidObjectHandle);
	}

	return *Heap[Index];
}

GameValue Engine::ByteArray(const Bytes& Source)
{
	GameValue Ref = Array(Kind::ArrayOfByte, GameValue(Source.size()));
	std::vector<GameValue>& Target = Resolve(Ref).Data;

	for (size_t I = 0; I < Source.size(); ++I)
	{
		Target[I] = int8_t(Source[I]);
	}

	return Ref;
}

Bytes Engine::Copy(GameValue Ref, GameValue Start, GameValue Size)
{
	const std::vector<GameValue>& Values = Resolve(Ref).Data;

	if (Start < 0 || Size < 0 || Start > GameValue(Values.size()) || Size > GameValue(Values.size()) - Start)
	{
		Fail(Kind::ArrayIndexOutOfBoundsException);
	}

	Bytes Result(static_cast<size_t>(Size));

	for (size_t I = 0; I < Result.size(); ++I)
	{
		Result[I] = uint8_t(Values[size_t(Start) + I]);
	}

	return Result;
}

bool Engine::Equal(GameValue Left, GameValue Right)
{
	if (Left == Right)
	{
		return true;
	}

	if (!Left || !Right || Resolve(Left).Type != Resolve(Right).Type)
	{
		return false;
	}

	if (ObjectKind(Left) == Kind::String)
	{
		return Resolve(Left).String == Resolve(Right).String;
	}

	return (ObjectKind(Left) == Kind::Integer || ObjectKind(Left) == Kind::Byte) &&
		Resolve(Left).Scalar == Resolve(Right).Scalar;
}

GameValue Engine::Resource(Wide Name)
{
	if (!Name.starts_with(L"/"))
	{
		Name.insert(0, 1, L'/');
	}

	for (const ResourceInfo& File : Game.Media)
	{
		if (File.Name == Name)
		{
			GameValue Ref = New(Kind::InputStream);
			std::span<const uint8_t> Slice = MediaData.subspan(File.Start, File.Length);
			Resolve(Ref).Buffer = std::make_shared<Bytes>(Slice.begin(), Slice.end());
			Resolve(Ref).String = Name;
			return Ref;
		}
	}

	if (Host.Testing())
	{
		Host.Log(DesktopMessages::EngineNotice2 + Name);
	}

	return 0;
}

void Engine::Present()
{
	Object& Context = Resolve(Output);
	Context.Brush = {0, 0, CanvasSize::Width, CanvasSize::Height, 0, DefaultFont};

	Host.Video.Begin(*Surface, Host.RenderScale, GameLoopLogic::CurrentScene(*this));

	try
	{
		GameCanvasLogic::Paint(*this, Canvas, Output);
	}

	catch (...)
	{
		Host.Video.Reset();
		throw;
	}

	Host.Video.End(*Surface);

	if (Allocated > 2 * 1024 * 1024 || FrameNumber % 90 == 0)
	{
		Collect();
	}

	if (FrameNumber % 60 == 0)
	{
		LastFault = 0;
	}

	Host.Present(*this, ++FrameNumber);
	PendingInput = true;
}

// The original circular map buffer is still used for the logical canvas. Record individual
// cells for display so that the two planes can move together without clipping their exposed edges.
bool Engine::RecordMap(GameValue Layer, GameValue Context, GameValue Camera, bool Foreground)
{
	Presentation& Video = Host.Video;
	const Object& Graphics = Resolve(Field(Context, FieldId::DrawingContextGraphics));

	if (!Video.Recording(*Graphics.Picture))
	{
		return false;
	}

	const int Width = int(Field(Layer, FieldId::MapLayerWidth));
	const int Height = int(Field(Layer, FieldId::MapLayerHeight));
	const int Columns = int(Field(Layer, FieldId::MapLayerTileWidth));
	const int Rows = int(Field(Layer, FieldId::MapLayerTileHeight));

	if (Width <= 0 || Height <= 0 || Columns <= 0 || Rows <= 0)
	{
		return false;
	}

	const int X = int(Field(Context, FieldId::DrawingContextOffsetX) - RangeMathLogic::GetX(*this, Camera));
	const int Y = int(Field(Context, FieldId::DrawingContextOffsetY) - RangeMathLogic::GetY(*this, Camera));
	Video.Track({Layer, 0, 0, X, Y, true}, Graphics.Brush, SpriteMotion::Rigid);
	const BrushState Area = Video.SampleBounds();
	const int FirstX = std::max(0, (Area.X - X) / Width);
	const int FirstY = std::max(0, (Area.Y - Y) / Height);
	const int LastX = std::min(Columns, (Area.Right - X + Width - 1) / Width);
	const int LastY = std::min(Rows, (Area.Bottom - Y + Height - 1) / Height);
	const GameValue Planes = Field(Layer, FieldId::MapLayerTileRows);
	const GameValue Flags = Field(Layer, FieldId::MapLayerVisibleLayers);
	const GameValue Sheets = Field(Layer, FieldId::MapLayerLayerImages);

	if (!Foreground)
	{
		Video.Solid(
			FirstX * Width + X, FirstY * Height + Y, (LastX - FirstX) * Width, (LastY - FirstY) * Height, 0xff000000);
	}

	for (GameValue Plane = 0; Plane < Length(Planes); ++Plane)
	{
		if ((At(Flags, Plane) != 0) != Foreground)
		{
			continue;
		}

		const GameValue Cells = At(Planes, Plane);
		const GameValue Image = At(Sheets, Plane);

		if (!Image || !Cells)
		{
			continue;
		}

		const Bitmap& Sheet = *Resolve(Image).Picture;
		const int Across = Sheet.Width / Width;

		if (!Across)
		{
			continue;
		}

		for (int Row = FirstY; Row < LastY; ++Row)
		{
			for (int Col = FirstX; Col < LastX; ++Col)
			{
				const int Cell = int(At(Cells, GameValue(Row) * Columns + Col));

				if (Cell < 0)
				{
					continue;
				}

				const int Tile = Cell & 4095;
				Video.DrawTexture(X + Col * Width,
					Y + Row * Height,
					Sheet,
					{Image, Tile % Across * Width, Tile / Across * Height, Width, Height, (Cell >> 12) & 7});
			}
		}
	}

	return true;
}
