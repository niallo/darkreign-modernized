#pragma once

struct GraphClipRect;

// Match the list box callback ABI, including the optional text and clip.
extern "C" {
void __fastcall IgiDisp_DrawBuildIcon(int, int, int, char *, void *, int, int, const GraphClipRect *);
void __fastcall IgiDisp_DrawBuildButton(int, int, int, char *, void *, int, int, const GraphClipRect *);
void __fastcall Igidisp_DrawTextListItem(int, int, int, char *, void *, int, int, const GraphClipRect *);
}
