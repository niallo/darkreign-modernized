// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x7b300, 0x7b3be) (190 bytes).
// Original source unit clue: D:\Dev\Projects\DarkReign\Ai_team.c (strategic grid helper).
// Queue symbol provenance: @provisional_sub_7b300@16.
// Dispatches idle squads from all eight neighboring strategic-grid cells
// (NW, W, SW, N, S, NE, E, SE) to reinforce `cell` (or target coordinates
// `(targetX, targetY)`) via Ai_DispatchNeighborSquad (RVA 0x7b260).

struct AiTeamCell;
struct AiTeamGrid;

extern "C" {
void __fastcall Ai_DispatchNeighborSquad(
    AiTeamGrid *grid,
    AiTeamCell *cell,
    int dx,
    int dy,
    int cellDirMask,
    int neighborDirMask,
    int targetX,
    int targetY); // RVA 0x7b260
}

extern "C" void __fastcall Ai_DispatchNeighborSquads(
    AiTeamGrid *grid,
    AiTeamCell *cell,
    int targetX,
    int targetY) {
    Ai_DispatchNeighborSquad(grid, cell, -1, -1, 0x01, 0x80, targetX, targetY);
    Ai_DispatchNeighborSquad(grid, cell, -1,  0, 0x08, 0x10, targetX, targetY);
    Ai_DispatchNeighborSquad(grid, cell, -1,  1, 0x20, 0x04, targetX, targetY);
    Ai_DispatchNeighborSquad(grid, cell,  0, -1, 0x02, 0x40, targetX, targetY);
    Ai_DispatchNeighborSquad(grid, cell,  0,  1, 0x40, 0x02, targetX, targetY);
    Ai_DispatchNeighborSquad(grid, cell,  1, -1, 0x04, 0x20, targetX, targetY);
    Ai_DispatchNeighborSquad(grid, cell,  1,  0, 0x10, 0x08, targetX, targetY);
    Ai_DispatchNeighborSquad(grid, cell,  1,  1, 0x80, 0x01, targetX, targetY);
}
