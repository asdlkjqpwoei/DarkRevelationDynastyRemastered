"""Validate the checked-in CSV/YAML sources and emit immutable C++20 data."""
from ResourceCodec import ReadNumbers, ReadStrings
from pathlib import Path
import csv
import json
import re
import sys


MessageKeys = {
    "HeroActorDrawContentLabel": "Attack",
    "MovementTargetDrawLabel": "OpenMap",
    "CombatTutorialSetupLabel6": "Up",
    "CombatTutorialSetupLabel7": "Down",
    "CombatTutorialSetupLabel8": "Left",
    "CombatTutorialSetupLabel9": "Right",
    "CombatTutorialSetupLabel10": "Attack",
    "CombatTutorialSetupLabel11": "SkillSlot1",
    "CombatTutorialDrawLabel2": "Back",
    "HelpPanelInitializeLabel": (
        "Up Down Left Right Attack SkillSlot1 SkillSlot2 SkillSlot3 SkillSlot4 OpenMap UsePotion Confirm "
        "Back FastForward Skip Pause GameSpeed EditValues"),
    "StorySceneDraw2Label": "Skip",
    "LogoSequenceRenderLabel2": "Confirm",
    "LogoSequenceRenderLabel3": "Back",
    "ChoiceConfirm": "Confirm",
}

TableKeys = {
    "SkillDefinitionSkillNamesRow0": "SkillSlot1",
    "SkillDefinitionSkillNamesRow1": "SkillSlot2",
    "SkillDefinitionSkillNamesRow2": "SkillSlot3",
    "SkillDefinitionSkillNamesRow3": "SkillSlot4",
}


def ValidateHints(Strings, Expected):
    for Key in Expected:
        if Key not in Strings:
            raise ValueError(f"Missing control hint: {Key}")

    for Key, Text in Strings.items():
        Names = re.findall(r"\{([A-Za-z0-9]+)\}", Text)

        if (Text.count("{") != len(Names) or Text.count("}") != len(Names)
                or sorted(Names) != sorted(Expected.get(Key, "").split())):
            raise ValueError(f"Unexpected control placeholders: {Key}")


def Emit(Output, FileName, Lines):
    Target = Output / FileName
    Data = ("\r\n".join(Lines) + "\r\n").encode("utf-8")

    if not Target.exists() or Target.read_bytes() != Data:
        Target.write_bytes(Data)


def Quote(Text):
    return json.dumps(Text, ensure_ascii=False)


def BuildTables(Folder, Output):
    Numbers = ReadNumbers(Folder / "TableValues.yaml")
    Labels = ReadStrings(Folder / "TableLabels.csv")
    ValidateHints(Labels, TableKeys)
    Limits = {"Byte": (-128, 127), "Short": (-32768, 32767), "Char": (0, 65535),
              "Int": (-2147483648, 2147483647), "Bool": (0, 1)}
    Tables = {}
    Pending = 0
    Previous = None
    Definitions = ['#include "Tables.h"', ""]
    Header = ["#pragma once", '#include "Symbols.h"', "",
              "struct TableNode", "{", "    Kind::Index Type;", "    int Count;",
              "    const int* Numbers;", "    const wchar_t* Label;", "};", "",
              "struct GameTables", "{"]

    with (Folder / "TableLayout.csv").open(encoding="utf-8-sig", newline="") as Source:
        Rows = csv.reader(Source, strict=True)

        if next(Rows) != ["Name", "Type", "Count", "Source"]:
            raise ValueError("Invalid TableLayout.csv header")

        for Name, Field, Width, Key in Rows:
            Count = int(Width)

            if Name != Previous:
                if Pending or Name in Tables or not re.fullmatch(r"[A-Z]\w*", Name, re.ASCII):
                    raise ValueError(f"Missing children or duplicate table at {Name}")

                Pending = 1
                Tables[Name] = []
                Previous = Name

            if Pending <= 0 or not 0 <= Count <= 65535:
                raise ValueError(f"Invalid size or extra row in {Name}")

            Pending -= 1
            Cells = "nullptr"
            Label = "nullptr"
            Tag = "ArrayOf" + Field

            if Field == "Object" and not Key:
                Pending += Count
            elif Field == "None" and not Count and not Key:
                Tag = "None"
            elif Field == "String" and not Count:
                Tag = "String"
                Label = "L" + Quote(Labels.pop(Key))
            elif Field in Limits:
                if Key:
                    Values = Numbers.pop(Key)
                    Low, High = Limits[Field]

                    if type(Values) is not list or len(Values) != Count or not Count:
                        raise ValueError(f"{Key} requires {Count} cells")

                    if any(type(Cell) is not int or not Low <= Cell <= High for Cell in Values):
                        raise ValueError(f"{Key} requires integers between {Low} and {High}")

                    Cells = "Cells" + Key
                    Data = ", ".join(map(str, Values))
                    Definitions.append(f"static constexpr int {Cells}[] = {{{Data}}};")
            else:
                raise ValueError(f"{Name} invalid row {Field}")

            Tables[Name].append(f"    {{Kind::{Tag}, {Count}, {Cells}, {Label}}},")

    if Numbers or Labels or Pending:
        raise ValueError("Unknown table keys or incomplete tree")

    for Name, Entries in Tables.items():
        Header.append(f"    static const TableNode {Name}[{len(Entries)}];")
        Definitions.extend(["", f"const TableNode GameTables::{Name}[] = {{", *Entries, "};"])

    Header.append("};")
    Emit(Output, "Tables.h", Header)
    Emit(Output, "Tables.cpp", Definitions)


def CompileSettings(Folder, Output):
    Header = ["#pragma once"]

    for Group in ("GameMessages", "ResourceNames", "DesktopMessages", "Diagnostics"):
        Header.extend(["", "struct " + Group, "{"])
        CharType, Prefix = ("char", "") if Group == "Diagnostics" else ("wchar_t", "L")

        Strings = ReadStrings(Folder / (Group + ".csv"))

        if Group == "GameMessages":
            ValidateHints(Strings, MessageKeys)
        elif Group == "DesktopMessages":
            ValidateHints(Strings, {"PauseShortcuts": "GameSpeed EditValues"})

        for Key, Text in Strings.items():
            Header.append(f"    static constexpr {CharType} {Key}[] = {Prefix}{Quote(Text)};")

        Header.append("};")

    for Source in sorted(Folder.glob("Rules/*.yaml")):
        Settings = ReadNumbers(Source)

        if Source.stem == "DisplayRules":
            Speeds = [Row[0] for Name, Row in Settings.items() if Name.endswith("SpeedPercent")]

            if len(set(Speeds)) != len(Speeds):
                raise ValueError("DisplayRules speed choices must be distinct")

        if Source.stem == "RandomRules":
            with (Folder / "RandomRanges.csv").open(encoding="utf-8-sig", newline="") as Bounds:
                Rows = csv.reader(Bounds, strict=True)

                if next(Rows) != ["Minimum", "Maximum"]:
                    raise ValueError("Invalid RandomRanges.csv header")

                for Minimum, Maximum in Rows:
                    if Settings[Minimum][0] > Settings[Maximum][0]:
                        raise ValueError(f"{Source} {Minimum} exceeds {Maximum}")

        Header.extend(["", "struct " + Source.stem, "{"])

        for Key, Range in Settings.items():
            if not isinstance(Range, list) or len(Range) != 3 or any(type(Cell) is not int for Cell in Range):
                raise ValueError(f"{Source} {Key} requires [setting, low, high]")

            Number, Low, High = Range

            if not -2147483648 <= Low <= Number <= High <= 2147483647:
                raise ValueError(f"{Source} {Key} out of bounds")

            Header.append(f"    static constexpr int {Key} = {Number};")

        Header.append("};")

    Emit(Output, "Config.h", Header)


def Main():
    Folder = Path(__file__).resolve().parents[1] / "src"
    Output = Path(sys.argv[1])
    Output.mkdir(parents=True, exist_ok=True)
    BuildTables(Folder, Output)
    CompileSettings(Folder, Output)


if __name__ == "__main__":
    Main()
