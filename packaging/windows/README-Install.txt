Dark Reign Modernized for Windows x64

Run darkreign.exe. Keep the DLLs beside it. You need your own installed
Dark Reign game files. On first launch, confirm the detected GOG folder
or browse to the folder containing TACTICS.CFG and dark\PACKMAN.CFG.

Keep that folder installed. The game reads it in place. The expansion is
selected automatically when present. Use the Original Game shortcut or
run darkreign.exe --original to play the base game.

Alt+Enter toggles fullscreen. Use the Change Game Folder shortcut or
darkreign.exe --choose-data-dir to choose a different installation.

Saves, settings and logs remain in %LOCALAPPDATA%\DarkReignModernized
when you update or uninstall. The ZIP uses this same profile.

Third-party license notices are in notices\. The included libsmacker
decoder is a replaceable DLL. Its source and LGPL license are included
under notices\libsmacker. To rebuild with MSYS2 CLANG64, run
clang -shared -O2 smacker.c -o libdr_smacker.dll
from that directory.
