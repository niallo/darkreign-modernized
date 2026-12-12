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
SetupIconFile=modernized.ico
#if Ver >= EncodeVer(6, 6, 0)
WizardStyle=modern dynamic
#else
WizardStyle=modern
#endif
Compression=lzma2
SolidCompression=yes
OutputBaseFilename=DarkReign-Modernized-Windows-x64-Setup
UninstallDisplayIcon={app}\darkreign.exe
VersionInfoDescription=Dark Reign Modernized Setup
VersionInfoVersion={#Version}

[Files]
Source: "{#Stage}\*"; DestDir: "{app}"; Flags: recursesubdirs ignoreversion

[Icons]
Name: "{userdesktop}\Dark Reign Modernized"; Filename: "{app}\darkreign.exe"; Check: CreateDesktopIcon
Name: "{group}\Dark Reign Modernized"; Filename: "{app}\darkreign.exe"
Name: "{group}\Original Game"; Filename: "{app}\darkreign.exe"; Parameters: "--original"
Name: "{group}\Change Game Folder"; Filename: "{app}\darkreign.exe"; Parameters: "--choose-data-dir"

[Run]
Filename: "{app}\darkreign.exe"; Description: "Play Dark Reign Modernized"; Flags: postinstall nowait skipifsilent

[Code]
var
  GamePage: TInputDirWizardPage;
  Status: TNewStaticText;
  Desktop: TNewCheckBox;
  GameRoot: String;

function IsGameRoot(Dir: String): Boolean;
begin
  Result := FileExists(AddBackslash(Dir) + 'TACTICS.CFG') and
            FileExists(AddBackslash(Dir) + 'dark\PACKMAN.CFG');
end;

function ResolveGame(Dir: String): String;
begin
  Result := '';
  Dir := Trim(Dir);
  if (Dir = '') or (ExtractFileDrive(Dir) = '') then Exit;
  Dir := RemoveBackslashUnlessRoot(ExpandFileName(Dir));
  if not IsGameRoot(Dir) then Dir := AddBackslash(Dir) + 'app';
  if IsGameRoot(Dir) then Result := Dir;
end;

function SuggestedGame: String;
var
  Profile, Path: String;
  Saved: AnsiString;
begin
  Profile := ExpandConstant('{localappdata}\DarkReignModernized\');
  Result := '';
  if LoadStringFromFile(Profile + 'data_dir.txt', Saved) then
    Result := ResolveGame(UTF8Decode(Saved));
  if Result = '' then Result := ResolveGame(Profile + 'data');
  if (Result = '') and RegQueryStringValue(HKLM32,
      'SOFTWARE\GOG.com\Games\1207658904', 'path', Path) then
    Result := ResolveGame(Path);
  if (Result = '') and RegQueryStringValue(HKLM32,
      'SOFTWARE\Microsoft\Windows\CurrentVersion\Uninstall\1207658904_is1',
      'InstallLocation', Path) then Result := ResolveGame(Path);
end;

procedure GameChanged(Sender: TObject);
var
  Root: String;
begin
  Root := ResolveGame(GamePage.Values[0]);
  if Root = '' then
    Status.Caption := 'Look for TACTICS.CFG and dark\PACKMAN.CFG in the same installation.'
  else if FileExists(AddBackslash(Root) + 'dark\PackmnEx.cfg') and
          DirExists(AddBackslash(Root) + 'dark\deftxtEx') then
    Status.Caption := 'Found Dark Reign and Rise of the Shadowhand.'
  else
    Status.Caption := 'Found Dark Reign (original game).';
end;

procedure InitializeWizard;
begin
  GamePage := CreateInputDirPage(wpSelectDir, 'Find your game files',
    'Where is your copy of Dark Reign?',
    'Choose your installed GOG or CD game folder. Setup reads the files in place, so keep this folder available after installation.',
    False, '');
  GamePage.Add('&Game folder');
  Status := TNewStaticText.Create(GamePage);
  Status.Parent := GamePage.Surface;
  Status.AutoSize := False;
  Status.WordWrap := True;
  Status.SetBounds(0, GamePage.Edits[0].Top + GamePage.Edits[0].Height + ScaleY(8),
    GamePage.SurfaceWidth, ScaleY(40));
  Desktop := TNewCheckBox.Create(GamePage);
  Desktop.Parent := GamePage.Surface;
  Desktop.SetBounds(0, Status.Top + Status.Height, GamePage.SurfaceWidth, ScaleY(24));
  Desktop.Caption := 'Create a &desktop shortcut';
  Desktop.Checked := not WizardSilent and
    (not FileExists(AddBackslash(WizardDirValue) + 'darkreign.exe') or
     FileExists(ExpandConstant('{userdesktop}\Dark Reign Modernized.lnk')));
  GamePage.Values[0] := ExpandConstant('{param:GAMEDIR|}');
  if not WizardSilent and (GamePage.Values[0] = '') then
    GamePage.Values[0] := SuggestedGame;
  GamePage.Edits[0].OnChange := @GameChanged;
  GameChanged(nil);
end;

function CreateDesktopIcon: Boolean;
begin
  Result := Desktop.Checked;
end;

function ShouldSkipPage(PageID: Integer): Boolean;
begin
  Result := WizardSilent and (PageID = GamePage.ID);
end;

function NextButtonClick(CurPageID: Integer): Boolean;
begin
  Result := True;
  if (CurPageID = GamePage.ID) and not WizardSilent then
  begin
    Result := ResolveGame(GamePage.Values[0]) <> '';
    if not Result then
      MsgBox('Choose the folder containing TACTICS.CFG and dark\PACKMAN.CFG, or its parent if it is named app.' +
        ExpandConstant('{n}{n}') + 'If you have a CD or GOG installer, install the original game first.',
        mbError, MB_OK);
  end;
end;

procedure CurStepChanged(CurStep: TSetupStep);
var
  Code: Integer;
begin
  if (CurStep = ssPostInstall) and (GameRoot <> '') then
    if not Exec(ExpandConstant('{app}\darkreign.exe'),
        '--configure-data-dir "' + AddBackslash(GameRoot) + '."',
        ExpandConstant('{app}'), SW_HIDE, ewWaitUntilTerminated, Code) or (Code <> 0) then
      RaiseException('Could not save your game folder. Check your profile permissions and try again.');
end;

// The installation directory is for the engine and DLLs only. Check at
// install time too, since silent setup skips the directory selection page.
function PrepareToInstall(var NeedsRestart: Boolean): String;
var
  Dir, Parent: String;
begin
  Result := '';
  Dir := RemoveBackslashUnlessRoot(ExpandFileName(WizardDirValue));
  repeat
    if IsGameRoot(Dir) or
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
  // Unattended upgrades without /GAMEDIR leave the current profile alone.
  if WizardSilent and (GamePage.Values[0] = '') then Exit;
  GameRoot := ResolveGame(GamePage.Values[0]);
  if GameRoot = '' then
  begin
    Result := 'Game files missing. Choose a folder containing TACTICS.CFG and dark\PACKMAN.CFG.';
    Log(Result);
  end;
end;
