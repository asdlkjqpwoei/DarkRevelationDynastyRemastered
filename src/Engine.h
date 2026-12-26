#pragma once
#include "Symbols.h"
#include "TrainerRules.h"
#include "Config.h"
#include "Tables.h"
#include <tuple>
#include <algorithm>
#include <array>
#include <chrono>
#include <cstdint>
#include <deque>
#include <filesystem>
#include <fstream>
#include <initializer_list>
#include <map>
#include <memory>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

using GameValue = int64_t;
using Bytes = std::vector<uint8_t>;
using Text = std::string_view;
using Wide = std::wstring;
using Path = std::filesystem::path;

// Original image atlas, map grid and presentation coordinates share this logical surface.
struct CanvasSize
{
	static constexpr int Width = 240;
	static constexpr int Height = 320;
	static constexpr int CenterX = Width / 2;
	static constexpr int CenterY = Height / 2;
};

class Engine;
class Desktop;
class Presentation;

// Preserve left-to-right evaluation when two arguments may modify shared game state.
template <typename Result, typename... Inputs>
Result OrderedCall(
	Result (*Action)(Engine&, Inputs...), Engine& Runtime, const std::array<GameValue, sizeof...(Inputs)>& Parameters)
{
	return std::apply(Action, std::tuple_cat(std::tie(Runtime), Parameters));
}

struct ClassInfo
{
	Text Name;
	int Parent;
	int Slots;
	void (*Initialize)(Engine&);
	std::vector<int> Interfaces;
	bool ArrayType = false;
	bool ExceptionType = false;
};

struct ResourceInfo
{
	std::wstring_view Name;
	size_t Start;
	size_t Length;
	size_t ArtworkStart = 0;
	size_t ArtworkLength = 0;
};

struct GameInfo
{
	std::span<const ClassInfo> Types;
	std::span<const ResourceInfo> Media;
	int Entry;
	int Statics;
	const wchar_t* Project;
	const wchar_t* Title;
};

extern const GameInfo Game;

struct Fault
{
	GameValue ExceptionHandle;
};

struct Finished
{
};

struct Bitmap
{
	int Width = 0;
	int Height = 0;
	std::vector<uint32_t> Pixels;
	bool Immutable = false;
	std::shared_ptr<const Bitmap> Artwork;
};

struct BrushState
{
	int X = 0;
	int Y = 0;
	int Right = 0;
	int Bottom = 0;
	uint32_t Color = 0;
	GameValue Font = 0;
};

enum class SpriteMotion
{
	Articulated,
	Effect,
	Rigid,
	Scenery
};

struct Object
{
	int Type = 0;
	bool Marked = false;
	GameValue Scalar = 0;
	GameValue Link = 0;
	std::vector<GameValue> Data;
	std::vector<GameValue> Keys;
	Wide String;
	std::shared_ptr<Bytes> Buffer;
	size_t Position = 0;
	std::shared_ptr<Bitmap> Picture;
	BrushState Brush;
	int Loop = 1;
};

struct PoseTiming
{
	GameValue Clip = 0;
	int Frame = 0;
	int Elapsed = 0;
	int Hold = 0;
};

struct SpriteAnchor
{
	static constexpr int MaxTravel = Rendering::MaximumSpriteTravel;
	GameValue Actor = 0;
	GameValue Action = 0;
	GameValue Facing = 0;
	GameValue X = 0;
	GameValue Y = 0;
	bool Widget = false;
};

class Frame
{
	public:
		Frame(Engine& InOwner, GameValue Receiver, Text Method, std::span<GameValue* const> InRoots = {});
		Frame(Engine& InOwner, Kind::Index ClassType, Text Method, std::span<GameValue* const> InRoots = {});
		Frame(const Frame&) = delete;
		Frame& operator=(const Frame&) = delete;
		~Frame();

		inline Engine& Runtime() const { return Owner; }

		void RecordMap(GameValue Layer, GameValue Context, GameValue Camera, bool Foreground);
		void SetAnchor(const SpriteAnchor& Pose, SpriteMotion Motion = SpriteMotion::Articulated);

	private:
		friend class Engine;
		Engine& Owner;
		Text Function;
		// Only frames that present a screen need to retain objects across collection.
		std::span<GameValue* const> Roots;
		Frame* Previous;
		SpriteAnchor Anchor;
		SpriteMotion Movement = SpriteMotion::Articulated;
		bool MapRecorded = false;
};

struct RecordFile
{
	int Next = 1;
	std::map<int, Bytes> Rows;
};

struct Glyph
{
	int Width;
	int Height;
	std::vector<uint8_t> Mask;
};

class Engine
{
	public:
		explicit Engine(Desktop& InHost);

		void Boot();
		void CaptureBackdrop(GameValue BitmapHandle);
		void Exercise();
		void ExerciseAttachments();
		void ExerciseRendering();
		bool FinishedIntro();
		bool InStory();
		void Key(int Code, bool Down);
		void RecordPose(GameValue Actor);
		void Reward(int Action);
		void Validate(bool Strict);
		void WaitForTick(GameValue Started, GameValue Interval);

		void AdvanceBattleAnimation(GameValue Actor);
		void ApplyHeroBase(GameValue Hero);
		GameValue ClassHealthBonus(GameValue Profession, GameValue Original) const;
		void LoadTrainerRules();
		GameValue MovementDistance(GameValue Actor, GameValue Direction, GameValue Distance);

		bool Revive(GameValue Actor);
		void UpgradeMenu(GameValue Menus, GameValue Choice);

		inline GameValue ActiveCanvas(GameValue Display) const { return Canvas; }

		inline bool AutoRevive() const { return ReviveEnabled; }

		inline GameValue DisplayDevice(GameValue Application) const { return Device; }

		inline GameValue GameTime() const { return Time; }

		inline const Bitmap& Screen() const { return *Surface; }

		inline bool Skipping() const { return SkipStory; }

		void DrawKey(GameValue Context, GameValue Label, GameValue X, GameValue Y);
		GameValue Hint(std::wstring_view Pattern);
		GameValue SkillHint(GameValue Slot);

		GameValue String(const Wide& Content);
		Wide ToString(GameValue Ref);

		GameValue Array(int Type, GameValue Size);
		GameValue At(GameValue Ref, GameValue Offset);
		GameValue Field(GameValue Ref, int Index);
		void Fill(GameValue Array, GameValue Start, std::initializer_list<GameValue> Values);
		GameValue Intern(std::wstring_view Content);
		GameValue Length(GameValue Ref);
		GameValue LoadTable(std::span<const TableNode> Nodes);
		GameValue Matrix(Kind::Index ElementType, std::initializer_list<GameValue> Shape);
		GameValue New(int Type);
		int ObjectKind(GameValue Receiver);
		void SetAt(GameValue Ref, GameValue Offset, GameValue Element);
		void SetField(GameValue Ref, int Index, GameValue Member);
		void SetStatic(int Type, int Index, GameValue Member);
		GameValue Static(int Type, int Index);

		GameValue Divide(GameValue Left, GameValue Right, bool Long = false);
		GameValue Remainder(GameValue Left, GameValue Right, bool Long = false);

		void Check(GameValue Ref, int Type);
		GameValue Div(GameValue Left, GameValue Right, bool Long, bool Modulo);
		bool Is(GameValue Ref, int Type);

		[[noreturn]] void Raise(GameValue Ref);

		GameValue AbsoluteInt(GameValue Number);
		GameValue AppendCharacter(GameValue Builder, GameValue Character);
		void AppendElement(GameValue List, GameValue Element);
		void AppendFormText(GameValue Form, GameValue Line);
		GameValue AppendNumber(GameValue Builder, GameValue Number);
		GameValue AppendRecord(GameValue StoreId, GameValue Data, GameValue Offset, GameValue ByteCount);
		GameValue AppendText(GameValue Builder, GameValue Line);
		void AttachStream(GameValue Wrapper, GameValue Stream);
		void BindGameLoop(GameValue Thread, GameValue Loop);
		void BoxInteger(GameValue Box, GameValue Number);
		GameValue CharacterAt(GameValue Line, GameValue Index);
		GameValue Characters(GameValue Line);
		void ClearCollection(GameValue Collection);
		void ClosePlayer(GameValue Player);
		GameValue ConcatText(GameValue Line, GameValue Suffix);
		void CopyElements(GameValue List, GameValue Destination);
		void CopyRange(GameValue SourceList, GameValue From, GameValue DestinationList, GameValue To, GameValue Size);
		GameValue CreatePlayer(GameValue Stream, GameValue ContentType);
		void DecodeBuffer(GameValue Line, GameValue Source);
		void DecodeString(GameValue Line, GameValue Source, GameValue Offset, GameValue Count);
		GameValue EncodeString(GameValue Line);
		GameValue EnumerateValues(GameValue Table);
		GameValue ExceptionMessage(GameValue Exception);
		GameValue ExitGame(GameValue Application);
		GameValue FinishText(GameValue Builder);
		GameValue FirstElement(GameValue List);
		GameValue GameAction(GameValue InputCanvas, GameValue KeyCode);
		GameValue HasKey(GameValue Table, GameValue Key);
		GameValue HasNext(GameValue Cursor);
		void InitializeList(GameValue List, GameValue Capacity);
		void InitializeText(GameValue Builder, GameValue Line);
		GameValue InsertText(GameValue Builder, GameValue Position, GameValue Line);
		GameValue IsEmpty(GameValue List);
		GameValue LastElement(GameValue List);
		void LogException(GameValue Exception);
		void LogGameError(GameValue Printer, GameValue Message);
		GameValue LookupEntry(GameValue Table, GameValue Key);
		GameValue LookupMediaClass(GameValue ClassName);
		GameValue NextElement(GameValue Cursor);
		GameValue NextRandomInt(GameValue Generator);
		GameValue NumberText(GameValue Number);
		GameValue ObjectText(GameValue ObjectId);
		void OpenByteInput(GameValue Stream, GameValue Source);
		void OpenByteOutput(GameValue Stream);
		GameValue OpenRecordStore(GameValue StoreName, GameValue CreateIfMissing);
		GameValue OpenResource(GameValue ClassObject, GameValue ResourceName);
		GameValue ParseInteger(GameValue Literal, GameValue Radix);
		GameValue PlayerControl(GameValue Player, GameValue ControlName);
		void PrefetchPlayer(GameValue Player);
		void PreparePlayer(GameValue Player);
		void PresentCanvas(GameValue InputCanvas);
		GameValue PutEntry(GameValue Table, GameValue Key, GameValue Element);
		uint64_t ReadBigEndian(GameValue Stream, size_t Width);
		GameValue ReadBoolean(GameValue Reader);
		GameValue ReadByte(GameValue Reader);
		GameValue ReadInt(GameValue Reader);
		GameValue ReadLong(GameValue Reader);
		GameValue ReadModifiedUtf(GameValue Stream);
		GameValue ReadNextByte(GameValue Stream);
		GameValue ReadRecord(GameValue StoreId, GameValue RowId);
		GameValue ReadShort(GameValue Reader);
		GameValue ReadUnsignedByte(GameValue Reader);
		GameValue RecordCount(GameValue StoreId);
		void ReleasePlayer(GameValue Player);
		GameValue RemoveElement(GameValue List, GameValue Element);
		void RemoveElementAt(GameValue List, GameValue Index);
		GameValue RemoveEntry(GameValue Table, GameValue Key);
		GameValue ReplaceRecord(
			GameValue StoreId, GameValue RowId, GameValue Data, GameValue Offset, GameValue ByteCount);
		void SeedRandom(GameValue Generator);
		void SetCanvas(GameValue DeviceHandle, GameValue NextCanvas);
		void SetElement(GameValue List, GameValue Element, GameValue Index);
		void SetExceptionMessage(GameValue Exception, GameValue Detail);
		void SetLoopCount(GameValue Player, GameValue Count);
		GameValue SetVolumeLevel(GameValue Player, GameValue Volume);
		void StartGameLoop(GameValue Thread);
		void StartPlayer(GameValue PlayerId);
		void StopPlayer(GameValue Player);
		Bytes& StreamData(GameValue Stream);
		GameValue Substring(GameValue Line, GameValue First, GameValue End);
		void SuspendPlayer(GameValue PlayerId, GameValue NextState);
		GameValue TextEquals(GameValue Left, GameValue Right);
		GameValue TextLength(GameValue Line);
		GameValue TotalHeapBytes(GameValue RuntimeObject);
		GameValue UnboxByte(GameValue Box);
		GameValue UnboxInt(GameValue Box);
		GameValue VolumeLevel(GameValue Player);
		void WriteBigEndian(GameValue Stream, GameValue Number, int Width);
		void WriteBoolean(GameValue Writer, GameValue Number);
		void WriteByte(GameValue Writer, GameValue Number);
		void WriteInt(GameValue Writer, GameValue Number);
		void WriteLong(GameValue Writer, GameValue Number);
		void WriteShort(GameValue Writer, GameValue Number);
		GameValue WrittenBytes(GameValue Stream);

		GameValue BitmapContext(GameValue BitmapHandle);
		GameValue BitmapHeight(GameValue BitmapHandle);
		GameValue BitmapWidth(GameValue BitmapHandle);
		GameValue BrushFont(GameValue Context);
		void ChangeClip(GameValue ContextId,
			GameValue OriginX,
			GameValue OriginY,
			GameValue BoxWidth,
			GameValue BoxHeight,
			bool Reset);
		GameValue CharacterWidth(GameValue Font, GameValue Character);
		GameValue ClipHeight(GameValue Context);
		GameValue ClipWidth(GameValue Context);
		GameValue ClipX(GameValue Context);
		GameValue ClipY(GameValue Context);
		GameValue CreateBitmap(GameValue RequestedWidth, GameValue RequestedHeight);
		GameValue DrawArc(GameValue ContextId,
			GameValue OriginX,
			GameValue OriginY,
			GameValue BoxWidth,
			GameValue BoxHeight,
			GameValue StartAngle,
			GameValue SweepAngle);
		GameValue DrawImage(
			GameValue ContextId, GameValue BitmapHandle, GameValue AnchorX, GameValue AnchorY, GameValue Alignment);
		void DrawLetter(
			GameValue ContextId, GameValue Character, GameValue AnchorX, GameValue AnchorY, GameValue Alignment);
		GameValue DrawLine(GameValue ContextId, GameValue StartX, GameValue StartY, GameValue EndX, GameValue EndY);
		GameValue DrawPixels(GameValue ContextId,
			GameValue Pixels,
			GameValue Offset,
			GameValue Stride,
			GameValue DestX,
			GameValue DestY,
			GameValue Width,
			GameValue Height,
			GameValue UseAlpha);
		GameValue DrawRectangle(
			GameValue ContextId, GameValue OriginX, GameValue OriginY, GameValue BoxWidth, GameValue BoxHeight);
		GameValue DrawRegion(GameValue ContextId,
			GameValue BitmapHandle,
			GameValue SourceX,
			GameValue SourceY,
			GameValue Width,
			GameValue Height,
			GameValue Transform,
			GameValue AnchorX,
			GameValue AnchorY,
			GameValue Alignment);
		void DrawTextLine(
			GameValue ContextId, GameValue Caption, GameValue AnchorX, GameValue AnchorY, GameValue Alignment);
		GameValue DrawTransformedImage(GameValue ContextId,
			GameValue BitmapHandle,
			GameValue AnchorX,
			GameValue AnchorY,
			GameValue Alignment,
			GameValue Flags);
		void FillEllipse(GameValue ContextId,
			GameValue OriginX,
			GameValue OriginY,
			GameValue BoxWidth,
			GameValue BoxHeight,
			GameValue StartAngle,
			GameValue SweepAngle);
		GameValue FillRectangle(
			GameValue ContextId, GameValue OriginX, GameValue OriginY, GameValue BoxWidth, GameValue BoxHeight);
		GameValue FontHeight(GameValue Font);
		void IntersectClip(
			GameValue ContextId, GameValue OriginX, GameValue OriginY, GameValue BoxWidth, GameValue BoxHeight);
		GameValue MeasureText(GameValue Font, GameValue Caption);
		GameValue OpenBitmapResource(GameValue ResourceName);
		GameValue SelectFont(GameValue Face, GameValue Style, GameValue Size);
		void SetBrushColor(GameValue Context, GameValue Color);
		void SetBrushFont(GameValue Context, GameValue Font);
		void SetBrushRgb(GameValue ContextId, GameValue Red, GameValue Green, GameValue Blue);
		void SetClip(
			GameValue ContextId, GameValue OriginX, GameValue OriginY, GameValue BoxWidth, GameValue BoxHeight);
		Presentation* TrackDraw(Bitmap& Target, const BrushState& State);

	protected:
		void ApplyTrainerRules(const TrainerRules& Rules);
		bool CommitTrainerRules(const TrainerRules& Rules);
		void SetCombatSpeeds(const CombatSpeeds& Values);

		GameValue AllocateRows(Kind::Index ElementType, std::span<const GameValue> Shape);
		Object& CheckedArray(GameValue Ref, GameValue Offset);
		GameValue ReadTable(std::span<const TableNode>& Nodes);

		void Init(int Type);
		bool Matches(int Actual, int Target) const;

		void Collect();
		[[noreturn]] void Fail(Kind::Index Error, const Wide& Detail = L"");
		void Mark(GameValue Ref);
		Object& Resolve(GameValue Ref);

		GameValue ByteArray(const Bytes& Source);
		Bytes Copy(GameValue Ref, GameValue Start, GameValue Size);
		bool Equal(GameValue Left, GameValue Right);

		GameValue Resource(Wide Name);

		std::shared_ptr<Bitmap> Decode(std::span<const uint8_t> Data);
		const Glyph& FontGlyph(int Height, wchar_t Letter, bool Smooth = false);
		std::shared_ptr<Bitmap> LoadPicture(Wide Name);
		void Present();
		bool RecordMap(GameValue Layer, GameValue Context, GameValue Camera, bool Foreground);
		void Store(const Wide& Name, const RecordFile& File);
		void UpdateStory();

	private:
		friend class Frame;
		friend class OfflineEditor;
		TrainerRules OriginalRules;
		TrainerRules CurrentRules;
		CombatSpeeds Speeds;
		std::array<int, 3> AnimationRemainders{};
		std::array<int, 2> MovementRemainders{};
		bool TrainerFileValid = true;
		Desktop& Host;
		Frame* Top = nullptr;

		std::vector<uint8_t> Ready;
		std::vector<GameValue> Globals;
		std::map<Wide, GameValue, std::less<>> Literals;
		std::vector<std::unique_ptr<Object>> Heap;
		std::vector<size_t> Free;
		std::vector<Object*> Pending;
		std::map<Wide, RecordFile> Stores;
		std::map<int, Glyph> Glyphs;
		std::map<Wide, std::array<GameValue, 2>, std::less<>> Hints;
		std::map<Wide, std::weak_ptr<Bitmap>> Images;
		std::shared_ptr<Bitmap> Surface;
		std::span<const uint8_t> MediaData;
		GameValue Midlet = 0;
		GameValue Canvas = 0;
		GameValue Runner = 0;
		GameValue Device = 0;
		GameValue Output = 0;
		GameValue DefaultFont = 0;
		GameValue KeyFont = 0;
		GameValue Audio = 0;
		GameValue Time = 0;
		int StoryKey = 0;
		int StoryTicks = 0;
		bool PendingInput = false;
		bool AdvanceHeld = false;
		bool SkipStory = false;
		int FrameNumber = 0;
		int LastFault = 0;
		bool ReviveEnabled = true;
		int Failures = 0;
		size_t Allocated = 0;
		uint64_t Seed = 0;
};
