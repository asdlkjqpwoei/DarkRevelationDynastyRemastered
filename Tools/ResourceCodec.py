"""Overlay named rows on the original binary format. Record counts and indices are structural."""
from pathlib import Path
import csv
import io
import json
import re
import struct


def ReadNumbers(PathName):
    Result = {}

    for LineNumber, Line in enumerate(PathName.read_text(encoding="utf-8-sig").splitlines(), 1):
        if not Line.strip() or Line.lstrip().startswith("#"):
            continue

        Key, Separator, Content = Line.partition(": ")

        if not Separator or not re.fullmatch(r"[A-Z]\w*(?:\.[A-Z]\w*)?", Key) or Key in Result:
            raise ValueError(f"{PathName}:{LineNumber} invalid or duplicate key {Key}")

        try:
            Result[Key] = json.loads(Content)
        except ValueError as Error:
            raise ValueError(f"{PathName}:{LineNumber} invalid numeric row {Key}") from Error

    return Result


def ReadStrings(PathName):
    Result = {}

    with PathName.open(encoding="utf-8-sig", newline="") as Source:
        Rows = csv.reader(Source, strict=True)

        if next(Rows) != ["Key", "Text"]:
            raise ValueError(f"{PathName} expected Key,Text")

        for Key, Text in Rows:
            if not re.fullmatch(r"[A-Z]\w*", Key, re.ASCII) or Key in Result or "\0" in Text:
                raise ValueError(f"{PathName} invalid or duplicate key {Key}")

            Result[Key] = Text

    return Result


class ResourceRows:
    Formats = {"B": ">b", "U": ">B", "S": ">h", "I": ">i", "F": ">B"}

    def __init__(self, Folder, Group, Data):
        self.Source = io.BytesIO(Data)
        self.Output = bytearray()
        self.Group = Group
        Numbers = Folder / (Group + ".yaml")
        Labels = Folder / (Group + ".csv")
        self.Numbers = ReadNumbers(Numbers) if Numbers.exists() else {}
        self.Text = ReadStrings(Labels) if Labels.exists() else {}

    def Read(self, Count):
        Result = self.Source.read(Count)

        if len(Result) != Count:
            raise ValueError(f"{self.Group} truncated resource")

        return Result

    def Count(self, Format="S"):
        Raw = self.Read(struct.calcsize(self.Formats[Format]))
        self.Output.extend(Raw)
        return struct.unpack(self.Formats[Format], Raw)[0]

    def Finish(self):
        if self.Source.read(1) or self.Numbers or self.Text:
            raise ValueError(f"{self.Group} unconsumed resource data or unknown keys")

        return bytes(self.Output)

    def String(self, Key, Format):
        if Format == "M":
            self.Read(int.from_bytes(self.Read(2), "big"))
            Units = self.Text.pop(Key).encode("utf-16-be")
            Bytes = b"".join(chr(Unit).encode("utf-8", "surrogatepass") for Unit, in struct.iter_unpack(">H", Units))
            Bytes = Bytes.replace(b"\x00", b"\xc0\x80")
            self.Output.extend(struct.pack(">H", len(Bytes)))
        else:
            self.Read(self.Read(1)[0] * 2)
            Bytes = self.Text.pop(Key).encode("utf-16-be")
            self.Output.extend(struct.pack(">B", len(Bytes) // 2))

        self.Output.extend(Bytes)

    def Row(self, Key, Layout):
        IntegerCount = len(Layout.replace("M", "").replace("T", ""))
        Values = self.Numbers.pop(Key) if IntegerCount else []

        if not isinstance(Values, list) or len(Values) != IntegerCount:
            raise ValueError(f"{self.Group}.{Key} expected {IntegerCount} columns")

        Position = 0
        Label = 0

        for Field in Layout:
            if Field in "MT":
                Label += 1
                self.String(Key + "Text" + str(Label), Field)
                continue

            Format = self.Formats[Field]
            self.Read(struct.calcsize(Format))
            Number = Values[Position]
            Position += 1

            if type(Number) is not int or Field == "F" and Number not in (0, 1):
                raise ValueError(f"{self.Group}.{Key} invalid field {Position}")

            try:
                self.Output.extend(struct.pack(Format, Number))
            except struct.error as Error:
                raise ValueError(f"{self.Group}.{Key} field {Position} out of range") from Error

    def Rows(self, Key, Layout, Width="S", Reverse=False):
        Count = self.Count(Width)

        for Index in (reversed(range(Count)) if Reverse else range(Count)):
            self.Row(f"{Key}Row{Index}", Layout)

        return Count




def CompileResource(Folder, Name, Data):
    Groups = {"res/access.dat": "Definitions", "res/interlude.dat": "Interludes",
              "res/stage.dat": "Stages", "res/tile.dat": "Regions", "res/animation.dat": "Animations"}

    if Name not in Groups:
        return Data

    Table = ResourceRows(Folder, Groups[Name], Data)
    Count = Table.Count()

    if Table.Group == "Definitions":
        Layouts = [
            ("Modifiers", "MMB"),
            ("ModifierRolls", "BSSS"),
            ("Events", "BSMB"),
            ("Classes", "MBBBBBSSSSSMSSSSMMMMM"),
            ("EquipmentBonuses", "BBBBBB"),
            ("Equipment", "MSSSIBSBSBSBSBSBSBSBSBSSB"),
            ("Rewards", "MBMSSSSSBSBSBSBSBSBSBI"),
            ("Items", "MSSSBBISBBBBB"),
            ("EnemyBehavior", "SSBBBBSSBBBBBBBB"),
            ("Enemies", "MSSSBMBSSS"),
            ("EnemyDrops", "IIII"),
            ("EnemyBonuses", "SSS"),
            ("EnemyLimits", "SSS"),
            ("QuestRewards", "BSS"),
            ("Skills", "MMMBSBMBBBBBBBSS"),
            ("SkillEffects", "SSSSSSSSSSSSSSSSSSSSSSS"),
            ("Rooms", "BBBBBB"),
            ("Stages", "MBBBBBBBSSBBMB"),
            ("RoomNames", "MBB"),
            ("Maps", "MSSSSMM"),
        ]

        if Count != len(Layouts):
            raise ValueError("Unexpected definition table count")

        for Prefix, Layout in Layouts:
            Table.Rows(Prefix, Layout, Reverse=True)
    else:
        for Index in range(Count):
            Key = f"Entry{Index}"
            Table.Row(Key + "Name", "M")

            if Table.Group == "Interludes":
                Table.Row(Key + "Scene", "MM")
                Speakers = Table.Rows(Key + "Speaker", "SSS")

                for Line in range(Table.Count()):
                    Table.Row(f"{Key}Line{Line}", "MF" + "SSBBB" * Speakers)
            elif Table.Group == "Stages":
                Table.Row(Key + "File", "M")

                for Layer in range(Table.Count("B")):
                    Prefix = f"{Key}Layer{Layer}"
                    Table.Row(Prefix + "Label", "M")
                    Table.Rows(Prefix + "Action", "MBSSBB")

                Table.Rows(Key + "Trigger", "MFSSSS")
            elif Table.Group == "Regions":
                Table.Row(Key + "Texture", "M")
                Table.Rows(Key + "Tile", "SSSS", Reverse=True)
            elif Table.Group == "Animations":
                Table.Rows(Key + "Texture", "M", "U", True)

                for Frame in reversed(range(Table.Count())):
                    Table.Rows(f"{Key}Frame{Frame}Part", "BSSSB", Reverse=True)

                    for Block in reversed(range(Table.Count("B"))):
                        Table.Row(f"{Key}Frame{Frame}Box{Block}", "SSSSS")

                for Action in reversed(range(Table.Count("B"))):
                    Table.Rows(f"{Key}Action{Action}Pose", "UU", "U", True)

    return Table.Finish()
