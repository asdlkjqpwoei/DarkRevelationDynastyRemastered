#include "Behavior.h"
#include "Desktop.h"

static Wide RecordName(const Wide& Key)
{
	if (Key.empty() || Key.size() > 48)
	{
		throw std::runtime_error(Diagnostics::RecordNameLength);
	}

	Wide Digits = L"0123456789ABCDEF", Result = L"slot-";

	for (wchar_t C : Key)
	{
		for (int Shift = 12; Shift >= 0; Shift -= 4)
		{
			Result.push_back(Digits[(C >> Shift) & 15]);
		}
	}

	return Result + L".rms";
}

GameValue Engine::AbsoluteInt(GameValue Number)
{
	return Number < 0 ? int32_t(-Number) : Number;
}

GameValue Engine::AppendCharacter(GameValue Builder, GameValue Character)
{
	Resolve(Builder).String += wchar_t(Character);
	return Builder;
}

void Engine::AppendElement(GameValue List, GameValue Element)
{
	Resolve(List).Data.push_back(Element);
}

void Engine::AppendFormText(GameValue Form, GameValue Line)
{
}

GameValue Engine::AppendNumber(GameValue Builder, GameValue Number)
{
	Resolve(Builder).String += std::to_wstring(Number);
	return Builder;
}

GameValue Engine::AppendRecord(GameValue StoreId, GameValue Data, GameValue Offset, GameValue ByteCount)
{
	const Wide& Name = Resolve(StoreId).String;
	RecordFile& File = Stores.at(Name);

	if (File.Next == INT_MAX)
	{
		Fail(Kind::RecordStoreException);
	}

	const int Id = File.Next;
	File.Rows[Id] = ByteCount ? Copy(Data, Offset, ByteCount) : Bytes{};
	++File.Next;
	Store(Name, File);
	return Id;
}

GameValue Engine::AppendText(GameValue Builder, GameValue Line)
{
	Resolve(Builder).String += ToString(Line);
	return Builder;
}

void Engine::AttachStream(GameValue Wrapper, GameValue Stream)
{
	Object& Target = Resolve(Wrapper);
	Target.Link = Stream;
	Target.Buffer = Resolve(Stream).Buffer;
}

void Engine::BindGameLoop(GameValue Thread, GameValue Loop)
{
	Resolve(Thread).Link = Loop;
}

void Engine::BoxInteger(GameValue Box, GameValue Number)
{
	Resolve(Box).Scalar = Number;
}

GameValue Engine::CharacterAt(GameValue Line, GameValue Index)
{
	const Wide& Content = Resolve(Line).String;

	if (size_t(Index) >= Content.size())
	{
		Fail(Kind::ArrayIndexOutOfBoundsException);
	}

	return Content[size_t(Index)];
}

GameValue Engine::Characters(GameValue Line)
{
	const Wide& Content = Resolve(Line).String;
	GameValue Ref = Array(Kind::ArrayOfChar, GameValue(Content.size()));
	std::copy(Content.begin(), Content.end(), Resolve(Ref).Data.begin());
	return Ref;
}

void Engine::ClearCollection(GameValue Collection)
{
	Object& Target = Resolve(Collection);
	Target.Data.clear();
	Target.Keys.clear();
}

void Engine::ClosePlayer(GameValue Player)
{
	SuspendPlayer(Player, 0);
}

GameValue Engine::ConcatText(GameValue Line, GameValue Suffix)
{
	return String(Resolve(Line).String + ToString(Suffix));
}

void Engine::CopyElements(GameValue List, GameValue Destination)
{
	const std::vector<GameValue>& Items = Resolve(List).Data;

	if (Length(Destination) < GameValue(Items.size()))
	{
		Fail(Kind::ArrayIndexOutOfBoundsException);
	}

	std::copy(Items.begin(), Items.end(), Resolve(Destination).Data.begin());
}

void Engine::CopyRange(GameValue SourceList, GameValue From, GameValue DestinationList, GameValue To, GameValue Size)
{
	const std::vector<GameValue>& Source = Resolve(SourceList).Data;
	std::vector<GameValue>& Destination = Resolve(DestinationList).Data;

	if (From < 0 || To < 0 || Size < 0 || From + Size > GameValue(Source.size()) ||
		To + Size > GameValue(Destination.size()))
	{
		Fail(Kind::ArrayIndexOutOfBoundsException);
	}

	if (Size)
	{
		std::memmove(Destination.data() + To, Source.data() + From, size_t(Size) * sizeof(GameValue));
	}
}

GameValue Engine::CreatePlayer(GameValue Stream, GameValue ContentType)
{
	GameValue Player = New(Kind::Player);
	Object& AudioPlayer = Resolve(Player);
	AudioPlayer.Buffer = Resolve(Stream).Buffer;
	AudioPlayer.Scalar = 100;
	AudioPlayer.Position = 85;
	return Player;
}

void Engine::DecodeBuffer(GameValue Line, GameValue Source)
{
	DecodeString(Line, Source, 0, Length(Source));
}

void Engine::DecodeString(GameValue Line, GameValue Source, GameValue Offset, GameValue Count)
{
	const Bytes Buffer = Copy(Source, Offset, Count);
	const char* Data = reinterpret_cast<const char*>(Buffer.data());
	Wide& Content = Resolve(Line).String;
	const int Characters = MultiByteToWideChar(CP_UTF8, 0, Data, int(Buffer.size()), nullptr, 0);
	Content.resize(Characters);

	if (Characters)
	{
		MultiByteToWideChar(CP_UTF8, 0, Data, int(Buffer.size()), Content.data(), Characters);
	}
}

GameValue Engine::EncodeString(GameValue Line)
{
	const Wide& Content = Resolve(Line).String;
	int Size = WideCharToMultiByte(CP_UTF8, 0, Content.data(), int(Content.size()), nullptr, 0, nullptr, nullptr);
	Bytes Buffer(static_cast<size_t>(Size));

	if (Size)
	{
		WideCharToMultiByte(CP_UTF8,
			0,
			Content.data(),
			int(Content.size()),
			reinterpret_cast<char*>(Buffer.data()),
			Size,
			nullptr,
			nullptr);
	}

	return ByteArray(Buffer);
}

GameValue Engine::EnumerateValues(GameValue Table)
{
	GameValue Cursor = New(Kind::Enumeration);
	Resolve(Cursor).Data = Resolve(Table).Data;
	return Cursor;
}

GameValue Engine::ExceptionMessage(GameValue Exception)
{
	return String(ToString(Exception));
}

GameValue Engine::ExitGame(GameValue Application)
{
	throw Finished{};
}

GameValue Engine::FinishText(GameValue Builder)
{
	return String(Resolve(Builder).String);
}

GameValue Engine::FirstElement(GameValue List)
{
	return At(List, 0);
}

GameValue Engine::GameAction(GameValue InputCanvas, GameValue KeyCode)
{
	switch (KeyCode)
	{
		case -1:
		{
			return 1;
		}
		case -2:
		{
			return 6;
		}
		case -3:
		{
			return 2;
		}
		case -4:
		{
			return 5;
		}
		case -5:
		{
			return 8;
		}
		default:
		{
			return 0;
		}
	}
}

GameValue Engine::HasKey(GameValue Table, GameValue Key)
{
	for (GameValue Candidate : Resolve(Table).Keys)
	{
		if (Equal(Candidate, Key))
		{
			return 1;
		}
	}

	return 0;
}

GameValue Engine::HasNext(GameValue Cursor)
{
	const Object& Sequence = Resolve(Cursor);
	return Sequence.Position < Sequence.Data.size();
}

void Engine::InitializeList(GameValue List, GameValue Capacity)
{
	ClearCollection(List);
}

void Engine::InitializeText(GameValue Builder, GameValue Line)
{
	Resolve(Builder).String = ToString(Line);
}

GameValue Engine::InsertText(GameValue Builder, GameValue Position, GameValue Line)
{
	Wide& Content = Resolve(Builder).String;

	if (size_t(Position) > Content.size())
	{
		Fail(Kind::ArrayIndexOutOfBoundsException);
	}

	Content.insert(size_t(Position), ToString(Line));
	return Builder;
}

GameValue Engine::IsEmpty(GameValue List)
{
	return Length(List) == 0;
}

GameValue Engine::LastElement(GameValue List)
{
	return At(List, Length(List) - 1);
}

void Engine::LogException(GameValue Exception)
{
	if (LastFault < 40 && Host.Testing())
	{
		Host.Log(DesktopMessages::LibraryNotice + ToString(Exception));
	}
}

void Engine::LogGameError(GameValue Printer, GameValue Message)
{
	if (Host.Testing())
	{
		const Wide Line = ToString(Message);

		if (Line.find(DesktopMessages::LibraryNotice2) != Wide::npos ||
			Line.find(DesktopMessages::LibraryNotice3) != Wide::npos)
		{
			Host.Log(Line);
		}
	}
}

GameValue Engine::LookupEntry(GameValue Table, GameValue Key)
{
	Object& Map = Resolve(Table);

	for (size_t Index = 0; Index < Map.Keys.size(); ++Index)
	{
		if (!Equal(Map.Keys[Index], Key))
		{
			continue;
		}

		return Map.Data[Index];
	}

	return 0;
}

GameValue Engine::LookupMediaClass(GameValue ClassName)
{
	Wide Name = ToString(ClassName);

	if (Name == L"javax.microedition.media.Player" || Name == L"javax.microedition.media.control.VolumeControl")
	{
		return New(Kind::Class);
	}

	Fail(Kind::ClassNotFoundException, Name);
}

GameValue Engine::NextElement(GameValue Cursor)
{
	return At(Cursor, Resolve(Cursor).Position++);
}

GameValue Engine::NextRandomInt(GameValue Generator)
{
	GameValue& State = Resolve(Generator).Scalar;
	State = GameValue((uint64_t(State) * 0x5deece66dULL + 11) & 0xffffffffffffULL);
	return int32_t(State >> 16);
}

GameValue Engine::NumberText(GameValue Number)
{
	return String(std::to_wstring(Number));
}

GameValue Engine::ObjectText(GameValue ObjectId)
{
	return String(ToString(ObjectId));
}

void Engine::OpenByteInput(GameValue Stream, GameValue Source)
{
	Resolve(Stream).Buffer = std::make_shared<Bytes>(Copy(Source, 0, Length(Source)));
}

void Engine::OpenByteOutput(GameValue Stream)
{
	Resolve(Stream).Buffer = std::make_shared<Bytes>();
}

GameValue Engine::OpenRecordStore(GameValue StoreName, GameValue CreateIfMissing)
{
	const Wide Name = RecordName(ToString(StoreName));
	const Path Destination = Host.Folder() / Name;

	if (!Stores.contains(Name))
	{
		RecordFile Loaded;
		std::ifstream File(Destination, std::ios::binary);

		if (File)
		{
			int Count = 0;
			File.read(reinterpret_cast<char*>(&Loaded.Next), 4);
			File.read(reinterpret_cast<char*>(&Count), 4);

			if (!File || Loaded.Next <= 0 || Count < 0 || Count > 4096 ||
				std::filesystem::file_size(Destination) > 16777216)
			{
				throw std::runtime_error(Diagnostics::InvalidSaveFileHeader);
			}

			for (int RowIndex = 0; RowIndex < Count; ++RowIndex)
			{
				int Id = 0, Length = 0;
				File.read(reinterpret_cast<char*>(&Id), 4);
				File.read(reinterpret_cast<char*>(&Length), 4);

				if (!File || Length < 0 || Length > 8388608 || Id <= 0 || Id >= Loaded.Next)
				{
					throw std::runtime_error(Diagnostics::InvalidRecordSize);
				}

				Bytes& Buffer = Loaded.Rows[Id];
				Buffer.resize(Length);

				if (!File.read(reinterpret_cast<char*>(Buffer.data()), Length))
				{
					throw std::runtime_error(Diagnostics::TruncatedSave);
				}
			}
		}
		else if (std::filesystem::exists(Destination))
		{
			throw std::runtime_error(Diagnostics::CouldNotReadSave);
		}
		else if (!CreateIfMissing)
		{
			Fail(Kind::RecordStoreNotFoundException);
		}

		Stores.emplace(Name, std::move(Loaded));
	}

	GameValue Ref = New(Kind::RecordStore);
	Resolve(Ref).String = Name;
	return Ref;
}

GameValue Engine::OpenResource(GameValue ClassObject, GameValue ResourceName)
{
	return Resource(ToString(ResourceName));
}

GameValue Engine::ParseInteger(GameValue Literal, GameValue Radix)
{
	const Wide Number = ToString(Literal);
	wchar_t* End = nullptr;

	if (Radix < 2 || Radix > 36)
	{
		Fail(Kind::NumberFormatException);
	}

	const long Parsed = std::wcstol(Number.c_str(), &End, int(Radix));

	if (Number.empty() || *End)
	{
		Fail(Kind::NumberFormatException);
	}

	return Parsed;
}

GameValue Engine::PlayerControl(GameValue Player, GameValue ControlName)
{
	return Player;
}

void Engine::PrefetchPlayer(GameValue Player)
{
	Resolve(Player).Scalar = 300;
}

void Engine::PreparePlayer(GameValue Player)
{
	Resolve(Player).Scalar = 200;
}

void Engine::PresentCanvas(GameValue InputCanvas)
{
	Present();
}

GameValue Engine::PutEntry(GameValue Table, GameValue Key, GameValue Element)
{
	Object& Map = Resolve(Table);

	for (size_t Index = 0; Index < Map.Keys.size(); ++Index)
	{
		if (!Equal(Map.Keys[Index], Key))
		{
			continue;
		}

		const GameValue Previous = Map.Data[Index];
		Map.Data[Index] = Element;
		return Previous;
	}

	Map.Keys.push_back(Key);
	Map.Data.push_back(Element);
	return 0;
}

uint64_t Engine::ReadBigEndian(GameValue Stream, size_t Width)
{
	Object& Reader = Resolve(Stream);
	const Bytes& Data = StreamData(Stream);
	size_t& Position = Reader.Link ? Resolve(Reader.Link).Position : Reader.Position;

	if (Position > Data.size() || Width > Data.size() - Position)
	{
		Fail(Kind::EOFException);
	}

	uint64_t Result = 0;

	for (size_t ByteIndex = 0; ByteIndex < Width; ++ByteIndex)
	{
		Result = (Result << 8) | Data[Position++];
	}

	return Result;
}

GameValue Engine::ReadBoolean(GameValue Reader)
{
	return bool(ReadBigEndian(Reader, 1));
}

GameValue Engine::ReadByte(GameValue Reader)
{
	return int8_t(ReadBigEndian(Reader, 1));
}

GameValue Engine::ReadInt(GameValue Reader)
{
	return int32_t(ReadBigEndian(Reader, 4));
}

GameValue Engine::ReadLong(GameValue Reader)
{
	return int64_t(ReadBigEndian(Reader, 8));
}

GameValue Engine::ReadModifiedUtf(GameValue Stream)
{
	const size_t ByteCount = ReadBigEndian(Stream, 2);
	Object& Reader = Resolve(Stream);
	size_t& Position = Reader.Link ? Resolve(Reader.Link).Position : Reader.Position;
	const Bytes& Data = StreamData(Stream);

	if (Data.size() - Position < ByteCount)
	{
		Fail(Kind::EOFException);
	}

	Wide DecodedText;
	size_t End = Position + ByteCount;

	while (Position < End)
	{
		unsigned CodeUnit = Data[Position++];
		int ContinuationBytes = CodeUnit < 128 ? 0 : CodeUnit < 224 ? 1 : 2;

		if (ContinuationBytes)
		{
			CodeUnit &= ContinuationBytes == 1 ? 31 : 15;
		}

		for (int Count = 0; Count < ContinuationBytes; ++Count)
		{
			if (Position >= End)
			{
				Fail(Kind::IOException);
			}

			CodeUnit = (CodeUnit << 6) | (Data[Position++] & 63);
		}

		DecodedText.push_back(wchar_t(CodeUnit));
	}

	return String(DecodedText);
}

GameValue Engine::ReadNextByte(GameValue Stream)
{
	Object& Reader = Resolve(Stream);
	const Bytes& Data = StreamData(Stream);
	size_t& Position = Reader.Link ? Resolve(Reader.Link).Position : Reader.Position;
	return Position < Data.size() ? int(Data[Position++]) : -1;
}

GameValue Engine::ReadRecord(GameValue StoreId, GameValue RowId)
{
	const RecordFile& File = Stores.at(Resolve(StoreId).String);

	if (!File.Rows.contains(int(RowId)))
	{
		Fail(Kind::RecordStoreException, L"row " + std::to_wstring(RowId));
	}

	return ByteArray(File.Rows.at(int(RowId)));
}

GameValue Engine::ReadShort(GameValue Reader)
{
	return int16_t(ReadBigEndian(Reader, 2));
}

GameValue Engine::ReadUnsignedByte(GameValue Reader)
{
	return uint8_t(ReadBigEndian(Reader, 1));
}

GameValue Engine::RecordCount(GameValue StoreId)
{
	return GameValue(Stores.at(Resolve(StoreId).String).Rows.size());
}

void Engine::ReleasePlayer(GameValue Player)
{
	SuspendPlayer(Player, 200);
}

GameValue Engine::RemoveElement(GameValue List, GameValue Element)
{
	std::vector<GameValue>& Items = Resolve(List).Data;

	for (std::vector<GameValue>::iterator Candidate = Items.begin(); Candidate != Items.end(); ++Candidate)
	{
		if (Equal(*Candidate, Element))
		{
			Items.erase(Candidate);
			return 1;
		}
	}

	return 0;
}

void Engine::RemoveElementAt(GameValue List, GameValue Index)
{
	At(List, Index);
	std::vector<GameValue>& Items = Resolve(List).Data;
	Items.erase(Items.begin() + Index);
}

GameValue Engine::RemoveEntry(GameValue Table, GameValue Key)
{
	Object& Map = Resolve(Table);

	for (size_t Index = 0; Index < Map.Keys.size(); ++Index)
	{
		if (!Equal(Map.Keys[Index], Key))
		{
			continue;
		}

		const GameValue Previous = Map.Data[Index];
		Map.Data.erase(Map.Data.begin() + Index);
		Map.Keys.erase(Map.Keys.begin() + Index);
		return Previous;
	}

	return 0;
}

GameValue Engine::ReplaceRecord(
	GameValue StoreId, GameValue RowId, GameValue Data, GameValue Offset, GameValue ByteCount)
{
	const Wide& Name = Resolve(StoreId).String;
	RecordFile& File = Stores.at(Name);
	const int Id = int(RowId);

	if (!File.Rows.contains(Id))
	{
		Fail(Kind::RecordStoreException, L"row " + std::to_wstring(Id));
	}

	File.Rows[Id] = ByteCount ? Copy(Data, Offset, ByteCount) : Bytes{};
	Store(Name, File);
	return Id;
}

void Engine::SeedRandom(GameValue Generator)
{
	Resolve(Generator).Scalar = GameValue((++Seed ^ 0x5deece66dULL) & 0xffffffffffffULL);
}

void Engine::SetCanvas(GameValue DeviceHandle, GameValue NextCanvas)
{
	Canvas = NextCanvas;

	if (Canvas && Is(Canvas, Kind::GameCanvas))
	{
		GameCanvasLogic::SizeChanged(*this, Canvas, CanvasSize::Width, CanvasSize::Height);
	}

	if (Canvas && !Is(Canvas, Kind::GameCanvas))
	{
		throw std::runtime_error(Diagnostics::UnexpectedFormDuringStartup);
	}
}

void Engine::SetElement(GameValue List, GameValue Element, GameValue Index)
{
	SetAt(List, Index, Element);
}

void Engine::SetExceptionMessage(GameValue Exception, GameValue Detail)
{
	Resolve(Exception).String = ToString(Detail);
}

void Engine::SetLoopCount(GameValue Player, GameValue Count)
{
	Resolve(Player).Loop = int(Count);
}

GameValue Engine::SetVolumeLevel(GameValue Player, GameValue Volume)
{
	Resolve(Player).Position = std::clamp<int>(int(Volume), 0, 100);
	return VolumeLevel(Player);
}

void Engine::StartGameLoop(GameValue Thread)
{
	Runner = Resolve(Thread).Link;
}

void Engine::StartPlayer(GameValue PlayerId)
{
	Object& Player = Resolve(PlayerId);

	if (Audio != PlayerId || Player.Scalar != 400)
	{
		Host.Audio(Player.Buffer.get(), Player.Loop);
		Audio = PlayerId;
	}

	Player.Scalar = 400;
}

void Engine::StopPlayer(GameValue Player)
{
	SuspendPlayer(Player, 300);
}

Bytes& Engine::StreamData(GameValue Stream)
{
	Object& Target = Resolve(Stream);

	if (!Target.Buffer)
	{
		Fail(Kind::IOException);
	}

	return *Target.Buffer;
}

GameValue Engine::Substring(GameValue Line, GameValue First, GameValue End)
{
	const Wide& Content = Resolve(Line).String;

	if (First < 0 || End < First || size_t(End) > Content.size())
	{
		Fail(Kind::ArrayIndexOutOfBoundsException);
	}

	return String(Content.substr(size_t(First), size_t(End - First)));
}

void Engine::SuspendPlayer(GameValue PlayerId, GameValue NextState)
{
	if (Audio == PlayerId)
	{
		Host.Audio(nullptr, 0);
		Audio = 0;
	}

	Resolve(PlayerId).Scalar = NextState;
}

GameValue Engine::TextEquals(GameValue Left, GameValue Right)
{
	return Equal(Left, Right);
}

GameValue Engine::TextLength(GameValue Line)
{
	return GameValue(Resolve(Line).String.size());
}

GameValue Engine::TotalHeapBytes(GameValue RuntimeObject)
{
	return 64 * 1024 * 1024;
}

GameValue Engine::UnboxByte(GameValue Box)
{
	return int8_t(Resolve(Box).Scalar);
}

GameValue Engine::UnboxInt(GameValue Box)
{
	return Resolve(Box).Scalar;
}

GameValue Engine::VolumeLevel(GameValue Player)
{
	return GameValue(Resolve(Player).Position);
}

void Engine::WriteBigEndian(GameValue Stream, GameValue Number, int Width)
{
	Bytes& Data = StreamData(Stream);

	for (int ByteIndex = Width - 1; ByteIndex >= 0; --ByteIndex)
	{
		Data.push_back(uint8_t(uint64_t(Number) >> (8 * ByteIndex)));
	}
}

void Engine::WriteBoolean(GameValue Writer, GameValue Number)
{
	WriteBigEndian(Writer, Number, 1);
}

void Engine::WriteByte(GameValue Writer, GameValue Number)
{
	WriteBigEndian(Writer, Number, 1);
}

void Engine::WriteInt(GameValue Writer, GameValue Number)
{
	WriteBigEndian(Writer, Number, 4);
}

void Engine::WriteLong(GameValue Writer, GameValue Number)
{
	WriteBigEndian(Writer, Number, 8);
}

void Engine::WriteShort(GameValue Writer, GameValue Number)
{
	WriteBigEndian(Writer, Number, 2);
}

GameValue Engine::WrittenBytes(GameValue Stream)
{
	return ByteArray(StreamData(Stream));
}

void Engine::Store(const Wide& Name, const RecordFile& File)
{
	const Path Destination = Host.Folder() / Name;
	const Path Temporary = Destination.wstring() + L"." + std::to_wstring(GetCurrentProcessId()) + L".new";
	std::ofstream Stream(Temporary, std::ios::binary | std::ios::trunc);

	if (!Stream)
	{
		throw std::runtime_error(Diagnostics::CouldNotCommitSave);
	}

	int Count = int(File.Rows.size());
	Stream.write(reinterpret_cast<const char*>(&File.Next), 4);
	Stream.write(reinterpret_cast<const char*>(&Count), 4);

	for (const std::pair<const int, Bytes>& Row : File.Rows)
	{
		int Size = int(Row.second.size());
		Stream.write(reinterpret_cast<const char*>(&Row.first), 4);
		Stream.write(reinterpret_cast<const char*>(&Size), 4);
		Stream.write(reinterpret_cast<const char*>(Row.second.data()), Size);
	}

	Stream.close();

	if (!Stream ||
		!MoveFileExW(Temporary.c_str(), Destination.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
	{
		DeleteFileW(Temporary.c_str());
		throw std::runtime_error(Diagnostics::CouldNotCommitSave);
	}
}
