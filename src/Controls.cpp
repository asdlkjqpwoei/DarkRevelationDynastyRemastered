#include "Controls.h"
#include <windows.h>
#include <sstream>
#include <set>

Wide Controls::Expand(std::wstring_view Pattern, bool Controller) const
{
	Wide Result;
	size_t Index = 0;

	while (Index < Pattern.size())
	{
		const size_t Start = Pattern.find(L'{', Index);
		Result.append(Pattern.substr(Index, Start - Index));

		if (Start == std::wstring_view::npos)
		{
			break;
		}

		const size_t End = Pattern.find(L'}', Start + 1);
		const std::wstring_view Action = Pattern.substr(Start + 1, End - Start - 1);
		const std::map<Wide, int, std::less<>>::const_iterator Found = ActionNames.find(Action);

		if (End == std::wstring_view::npos || Found == ActionNames.end())
		{
			throw std::invalid_argument(Diagnostics::UnknownAction);
		}

		Result += Hint(Found->second, Controller);
		Index = End + 1;
	}

	return Result;
}

Wide Controls::Hint(int Code, bool Controller) const
{
	if (Controller && PadNames.contains(Code))
	{
		return PadNames.at(Code);
	}

	if (KeyboardNames.contains(Code))
	{
		return KeyboardNames.at(Code);
	}

	return PadNames.contains(Code) ? PadNames.at(Code) : DesktopMessages::BindingMissing;
}

int Controls::Lookup(int Source, bool Story) const
{
	if (Story && StoryKeys.contains(Source))
	{
		return StoryKeys.at(Source);
	}

	return Normal.contains(Source) ? Normal.at(Source) : 0;
}

bool Controls::Load(const Path& File)
{
	HRSRC Resource = FindResourceW(nullptr, MAKEINTRESOURCEW(103), RT_RCDATA);
	HGLOBAL Loaded = LoadResource(nullptr, Resource);

	if (!Loaded)
	{
		throw std::runtime_error(Diagnostics::MissingControls);
	}

	std::string Defaults(static_cast<const char*>(LockResource(Loaded)), SizeofResource(nullptr, Resource));
	Parse(Defaults);

	if (!std::filesystem::exists(File))
	{
		std::ofstream Output(File, std::ios::binary);
		return bool(Output << Defaults);
	}

	std::ifstream Input(File, std::ios::binary);

	if (!Input || std::filesystem::file_size(File) > 65536)
	{
		return false;
	}

	std::ostringstream Contents;
	Contents << Input.rdbuf();

	try
	{
		Parse(Contents.str());
		return true;
	}

	catch (const std::invalid_argument&)
	{
		return false;
	}
}

// Accept the flat YAML mapping used by Controls.yaml. Commit only a complete, conflict-free profile.
void Controls::Parse(const std::string& Document)
{
	static const std::map<Text, int> Actions = {{"Attack", Attack},
		{"Confirm", Confirm},
		{"Back", Back},
		{"FastForward", FastForward},
		{"Skip", Skip},
		{"Up", Up},
		{"Down", Down},
		{"Left", Left},
		{"Right", Right},
		{"SkillSlot1", SkillSlot1},
		{"SkillSlot2", SkillSlot2},
		{"SkillSlot3", SkillSlot3},
		{"SkillSlot4", SkillSlot4},
		{"OpenMap", OpenMap},
		{"UsePotion", UsePotion},
		{"Reward1", Reward1},
		{"Reward2", Reward2},
		{"Reward3", Reward3},
		{"Reward4", Reward4},
		{"Pause", Pause},
		{"Mute", Mute},
		{"GameSpeed", GameSpeed},
		{"EditValues", EditValues}};
	// Import desktop bindings from the previous profile by physical shortcut, discarding phone-only rows.
	static const std::map<Text, Text> PreviousNames = {{"Digit9", "SkillSlot1"},
		{"Digit0", "SkillSlot2"},
		{"Star", "SkillSlot3"},
		{"Hash", "SkillSlot4"},
		{"Digit7", "OpenMap"},
		{"Digit3", "UsePotion"}};
	// Reserve the top row before older profiles can assign these keys to movement or story actions.
	Controls Parsed;
	Parsed.Normal.emplace('1', GameSpeed);
	Parsed.Normal.emplace('2', EditValues);
	Parsed.KeyboardNames.emplace(GameSpeed, L"1");
	Parsed.KeyboardNames.emplace(EditValues, L"2");
	std::set<int> Assigned;
	std::istringstream Stream(Document.starts_with("\xEF\xBB\xBF") ? Document.substr(3) : Document);
	std::string Line;

	while (std::getline(Stream, Line))
	{
		Text Row = Trim(Text(Line).substr(0, Line.find('#')));

		if (Row.empty())
		{
			continue;
		}

		size_t Break = Row.find(':');
		Text Name = Trim(Row.substr(0, Break));

		const bool Previous = PreviousNames.contains(Name);

		if (Previous)
		{
			Name = PreviousNames.at(Name);
		}

		if (Break != Text::npos &&
			(Name == "DisplayMode" || Name == "Fullscreen" || Name == "Digit1" || Name == "Digit2" ||
				Name == "Digit4" || Name == "Digit5" || Name == "Digit6" || Name == "Digit8"))
		{
			continue;
		}

		if (Break == Text::npos || !Actions.contains(Name))
		{
			throw std::invalid_argument(Diagnostics::UnknownAction);
		}

		int Action = Actions.at(Name);
		Text List = Trim(Row.substr(Break + 1));

		if (!List.starts_with('[') || !List.ends_with(']') || !Assigned.insert(Action).second)
		{
			throw std::invalid_argument(Diagnostics::ExpectedOneListPerAction);
		}

		std::map<int, int>& Layer = Action == FastForward || Action == Skip ? Parsed.StoryKeys : Parsed.Normal;
		List = Trim(List.substr(1, List.size() - 2));

		while (!List.empty())
		{
			size_t Comma = List.find(',');
			Text Key = Trim(List.substr(0, Comma));
			const int Source = SourceId(Key);
			List = Comma == Text::npos ? Text{} : Trim(List.substr(Comma + 1));

			const bool PhoneKey = (Source >= '0' && Source <= '9') || (Source >= VK_NUMPAD0 && Source <= VK_NUMPAD9);

			if ((Previous && PhoneKey) || Source == '1' || Source == '2' || (Action == GameSpeed && Source == VK_F3) ||
				(Action == EditValues && Source == VK_F9))
			{
				continue;
			}

			Wide Label(Key.begin(), Key.end());

			if (Source >= 400)
			{
				Label.erase(0, 3);

				if (Source <= 403)
				{
					Label = DesktopMessages::DpadPrefix + Wide(1, DesktopMessages::DirectionNames[Source - 400]);
				}

				Parsed.PadNames.try_emplace(Action, Label);
			}
			else
			{
				if (Source == VK_OEM_4 || Source == VK_OEM_6)
				{
					Label = Source == VK_OEM_4 ? DesktopMessages::LeftBracket : DesktopMessages::RightBracket;
				}

				Parsed.KeyboardNames.try_emplace(Action, Label);
			}

			if (!Source || !Layer.emplace(Source, Action).second)
			{
				throw std::invalid_argument(Diagnostics::UnknownOrConflictingBinding);
			}
		}
	}

	// Both actions are available even in profiles predating the desktop shortcuts.
	Assigned.insert(GameSpeed);
	Assigned.insert(EditValues);

	if (Assigned.size() != Actions.size())
	{
		throw std::invalid_argument(Diagnostics::IncompleteControls);
	}

	for (const std::pair<const Text, int>& Action : Actions)
	{
		Parsed.ActionNames.emplace(Wide(Action.first.begin(), Action.first.end()), Action.second);
	}

	*this = std::move(Parsed);
}

int Controls::SourceId(Text Token)
{
	if (Token.size() == 1 && ((Token[0] >= 'A' && Token[0] <= 'Z') || (Token[0] >= '0' && Token[0] <= '9')))
	{
		return Token[0];
	}

	if (Token.size() == 4 && Token.starts_with("Num") && Token[3] >= '0' && Token[3] <= '9')
	{
		return VK_NUMPAD0 + Token[3] - '0';
	}

	for (int Index = 0; Index < 12; ++Index)
	{
		if (Token == "F" + std::to_string(Index + 1))
		{
			return VK_F1 + Index;
		}
	}

	static const std::map<Text, int> Sources = {{"Enter", VK_RETURN},
		{"Esc", VK_ESCAPE},
		{"Space", VK_SPACE},
		{"Tab", VK_TAB},
		{"Backspace", VK_BACK},
		{"Shift", VK_SHIFT},
		{"Ctrl", VK_CONTROL},
		{"Pause", VK_PAUSE},
		{"LeftBracket", VK_OEM_4},
		{"RightBracket", VK_OEM_6},
		{"Up", VK_UP},
		{"Down", VK_DOWN},
		{"Left", VK_LEFT},
		{"Right", VK_RIGHT},
		{"PadUp", 400},
		{"PadDown", 401},
		{"PadLeft", 402},
		{"PadRight", 403},
		{"PadStart", 404},
		{"PadBack", 405},
		{"PadLS", 406},
		{"PadRS", 407},
		{"PadLB", 408},
		{"PadRB", 409},
		{"PadA", 412},
		{"PadB", 413},
		{"PadX", 414},
		{"PadY", 415},
		{"PadLT", 420},
		{"PadRT", 421},
		{"PadLeftUp", 426},
		{"PadLeftDown", 427},
		{"PadLeftLeft", 428},
		{"PadLeftRight", 429},
		{"PadRightUp", 431},
		{"PadRightDown", 432},
		{"PadRightLeft", 433},
		{"PadRightRight", 434},
		{"PadBack+A", 440},
		{"PadBack+B", 441},
		{"PadBack+X", 442},
		{"PadBack+Y", 443},
		{"PadLT+A", 444},
		{"PadLT+B", 445},
		{"PadLT+X", 446},
		{"PadLT+Y", 447}};
	return Sources.contains(Token) ? Sources.at(Token) : 0;
}

Text Controls::Trim(Text Token)
{
	size_t First = Token.find_first_not_of(" \t\r\n");
	return First == Text::npos ? Text{} : Token.substr(First, Token.find_last_not_of(" \t\r\n") - First + 1);
}
