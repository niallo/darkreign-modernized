[Setup]
AppId={{D6CC8B6E-DF41-4732-825B-03C598482977}
AppName=Dark Reign Modernized
AppVersion={#Version}
DefaultDirName={localappdata}\Programs\Dark Reign Modernized
DefaultGroupName=Dark Reign Modernized
PrivilegesRequired=lowest
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
MinVersion=10.0.18362
DisableProgramGroupPage=yes
WizardStyle=modern
Compression=lzma2
SolidCompression=yes
OutputBaseFilename=DarkReign-Modernized-Windows-x64-Setup
UninstallDisplayIcon={app}\darkreign.exe
InfoBeforeFile={#Stage}\README-Install.txt

[Files]
Source: "{#Stage}\*"; DestDir: "{app}"; Flags: recursesubdirs ignoreversion

[Icons]
Name: "{group}\Dark Reign Modernized"; Filename: "{app}\darkreign.exe"
Name: "{group}\Original Game"; Filename: "{app}\darkreign.exe"; Parameters: "--original"
Name: "{group}\Change Game Folder"; Filename: "{app}\darkreign.exe"; Parameters: "--choose-data-dir"

[Run]
Filename: "{app}\darkreign.exe"; Description: "Play Dark Reign Modernized"; Flags: postinstall nowait skipifsilent

[Code]
// The installation directory is for the engine and DLLs only. Check at
// install time too, since silent setup skips the directory selection page.
function PrepareToInstall(var NeedsRestart: Boolean): String;
var
  Dir, Parent: String;
begin
  Result := '';
  Dir := RemoveBackslashUnlessRoot(ExpandFileName(WizardDirValue));
  repeat
    if (FileExists(AddBackslash(Dir) + 'TACTICS.CFG') and
        FileExists(AddBackslash(Dir) + 'dark\PACKMAN.CFG')) or
       (CompareText(Dir, ExpandConstant('{localappdata}\DarkReignModernized')) = 0) then
    begin
      Result := 'Choose a separate installation folder outside your original game files and saves.';
      Log(Result);
      Exit;
    end;
    Parent := RemoveBackslashUnlessRoot(ExtractFileDir(Dir));
    if (Parent = '') or (Parent = Dir) then Break;
    Dir := Parent;
  until False;
end;
