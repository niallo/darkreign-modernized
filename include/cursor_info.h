#pragma once

struct CursorDefinition {
    int hotX, hotY;
    int frameCount;
    int *frameList;
};

struct CursorInfo {
    int frameCount;
    unsigned char *frames;
    int cursorCount;
    CursorDefinition *cursors;
};

extern "C" CursorInfo g_cursorInfo;
