#pragma once

extern "C" {
int __fastcall ParseIt_GetInt(void *context, const char *name, int *status);
double __fastcall ParseIt_GetFloat(void *context, const char *name, int *status);
double __fastcall ParseIt_GetDouble(void *context, const char *name, int *status);
}
