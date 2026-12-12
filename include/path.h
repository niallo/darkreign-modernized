#pragma once

struct PathNode {
    PathNode *previous, *next;
    unsigned char unknown08[0x28 - 8];
};

struct Path {
    PathNode *head, *tail;
    unsigned count;
};

extern "C" {
void __fastcall Path_Init(Path *path);
void __fastcall Path_Clear(Path *path);
unsigned __fastcall Path_GetLength(const Path *path);
}
