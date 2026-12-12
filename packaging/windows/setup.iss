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
