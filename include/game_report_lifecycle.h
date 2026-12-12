#pragma once

extern "C" {
void __fastcall Game_OpenReport(const char *directory);
void __fastcall Game_CloseReport();
unsigned __fastcall Game_IsReportInitialized();
}
