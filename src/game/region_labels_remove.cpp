// GOG 2.1.0.46 decoded RVA [0x5b250,0x5b46c), 540 bytes.
// Independent reconstruction of @RegionLabels_Remove@24; names and node layout remain provisional.
struct RegionFloodCell {
    unsigned short row;
    unsigned short column;
    RegionFloodCell *next;
};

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

extern "C" void __fastcall RegionLabels_Remove(unsigned short **labels,
    int startRow, int startCol, unsigned short label, int height, int width) {
    labels[startRow][startCol] = 0;
    RegionFloodCell *head = allocCell();
    head->row = (unsigned short)startRow;
    head->column = (unsigned short)startCol;
    head->next = 0;
    while (head) {
        RegionFloodCell *cell = head;
        head = cell->next;
        if (cell->column) {
            int row = cell->row;
            int col = cell->column;
            if (labels[row][col - 1] == label) {
                labels[row][col - 1] = 0;
                pushCell(head, row, col - 1);
            }
        }
        if (cell->row) {
            int row = cell->row;
            int col = cell->column;
            if (labels[row - 1][col] == label) {
                labels[row - 1][col] = 0;
                pushCell(head, row - 1, col);
            }
        }
        if ((int)cell->column < width - 1) {
            int row = cell->row;
            int col = cell->column;
            if (labels[row][col + 1] == label) {
                labels[row][col + 1] = 0;
                pushCell(head, row, col + 1);
            }
        }
        if ((int)cell->row < height - 1) {
            int row = cell->row;
            int col = cell->column;
            if (labels[row + 1][col] == label) {
                labels[row + 1][col] = 0;
                pushCell(head, row + 1, col);
            }
        }
        cell->next = g_regionCellPool;
        g_regionCellPool = cell;
    }
}
