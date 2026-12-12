// GOG 2.1.0.46 decoded RVA [0x5af90,0x5b24a).
// Independent reconstruction; names and node layout remain provisional.
#include "region_stats.h"
#include "region_flood_cell.h"
extern "C" {
extern RegionFloodCell *g_regionCellPool;
extern int g_regionCellCount;
void *__fastcall Game_Allocate(unsigned long size);
}
static inline RegionFloodCell *allocCell() {
    RegionFloodCell *cell;
    if (g_regionCellPool) {
        cell = g_regionCellPool;
        g_regionCellPool = cell->next;
    } else {
        cell = (RegionFloodCell *)Game_Allocate(sizeof(RegionFloodCell));
        ++g_regionCellCount;
    }
    return cell;
}
static inline void pushCell(RegionFloodCell *&head, int row, int column) {
    RegionFloodCell *cell = allocCell();
    cell->row = (unsigned short)row;
    cell->column = (unsigned short)column;
    cell->next = head;
    head = cell;
}
extern "C" void __fastcall RegionLabels_FloodFill(unsigned short **matrix,
    int startRow, int startCol, unsigned short label, int height, int width) {
    matrix[startRow][startCol] = label;
    RegionFloodCell *head = allocCell();
    head->row = (unsigned short)startRow;
    head->column = (unsigned short)startCol;
    head->next = 0;
    while (head) {
        RegionFloodCell *cell = head;
        head = cell->next;
        int col = cell->column;
        int row = cell->row;
        ++g_regionStats[label - 1].cellCount;
        if (col < g_regionStats[label - 1].minColumn)
            g_regionStats[label - 1].minColumn = col;
        if (col > g_regionStats[label - 1].maxColumn)
            g_regionStats[label - 1].maxColumn = col;
        if (row < g_regionStats[label - 1].minRow)
            g_regionStats[label - 1].minRow = row;
        if (row > g_regionStats[label - 1].maxRow)
            g_regionStats[label - 1].maxRow = row;
        g_regionStats[label - 1].rowSum += row;
        g_regionStats[label - 1].columnSum += col;
        // Preserve coordinates observed before the potentially aliasing matrix write.
        int savedCoordinate;
        int neighborCol = cell->column;
        if (neighborCol) {
            savedCoordinate = cell->row;
            if (matrix[savedCoordinate][neighborCol - 1] == 2001) {
                --neighborCol;
                matrix[savedCoordinate][neighborCol] = label;
                pushCell(head, savedCoordinate, neighborCol);
            }
        }
        int neighborRow = cell->row;
        if (neighborRow) {
            savedCoordinate = cell->column;
            if (matrix[neighborRow - 1][savedCoordinate] == 2001) {
                --neighborRow;
                matrix[neighborRow][savedCoordinate] = label;
                pushCell(head, neighborRow, savedCoordinate);
            }
        }
        neighborCol = cell->column;
        if (neighborCol < width - 1) {
            savedCoordinate = cell->row;
            if (matrix[savedCoordinate][neighborCol + 1] == 2001) {
                ++neighborCol;
                matrix[savedCoordinate][neighborCol] = label;
                pushCell(head, savedCoordinate, neighborCol);
            }
        }
        neighborRow = cell->row;
        if (neighborRow < height - 1) {
            savedCoordinate = cell->column;
            if (matrix[neighborRow + 1][savedCoordinate] == 2001) {
                ++neighborRow;
                matrix[neighborRow][savedCoordinate] = label;
                pushCell(head, neighborRow, savedCoordinate);
            }
        }
        cell->next = g_regionCellPool;
        g_regionCellPool = cell;
    }
}
