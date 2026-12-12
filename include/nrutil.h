#pragma once

extern "C" {
unsigned short **__fastcall NR_AllocateWordMatrix(int firstRow, int lastRow,
                                                  int firstColumn, int lastColumn);
void __fastcall NR_FreeWordMatrix(unsigned short **matrix, int firstRow, int lastRow,
                                  int firstColumn, int lastColumn);
}
