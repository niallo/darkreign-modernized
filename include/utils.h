#pragma once

extern "C" {
void __fastcall Path_CopyBasename(char *destination, const char *path);
void __fastcall Path_CopyDirectory(char *destination, const char *path);
}
