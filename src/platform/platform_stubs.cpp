#include "save_orders.h"
#include "state_views.h"
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include "mp_menu.h"

extern "C" {

// Forward declaration to real timer in win32_compat.cpp
uint32_t timeGetTime(void);

// (Miles Sound System AIL_* -> headless_audio_stubs.cpp or sdl_audio.cpp)

// =========================================================================
// Platform-replaced Tactics / Optical / Debug
// (Video/* -> headless_video_stubs.cpp or sdl_video.cpp;
//  Input/Key/Mouse/Event/* -> headless_input_stubs.cpp or sdl_input.cpp)
// =========================================================================

void Tactics_UpdateSystems(void);
int Orders_TransferPendingToDispatch(void);
int Orders_DispatchNextCommand(void);
void Orders_RebuildTeamUnitLists(void);
int NetSession_IsActive(void);
void Net_Pump(void);
void Orders_EnqueueValidatedByteCommand(unsigned owner);
unsigned NetRound_PollStatus(int *sendOrdersFlag);
void NetRound_CheckTimeouts(void);
void Igizone_PollDeferredNetPause(void);
int IgiMsg_Printf(const char *format, ...);
uint32_t Timer_ReadMilliseconds(void);

extern unsigned g_viewTeam;
extern int g_gameTickStep;
extern int g_tacticsTimingInterval;
extern int provisional_timing_count_34d6c8;
extern int g_tacticsTimingInc;
extern unsigned g_gameLastTick;
extern int g_tacticsNetRoundWaiting;
extern int g_tacticsNetRoundSendOrders;
extern int g_tacticsNetRoundActive;
extern int g_tacticsNetRoundReady;
static unsigned char s_tacticsNetRoundSlowdown = 0;
extern int g_tacticsLastGameSpeed;
extern int g_gameSpeed;

void Tactics_RunSinglePlayerTick() {
    Tactics_UpdateSystems();
    Orders_RebuildTeamUnitLists();
    if (Orders_TransferPendingToDispatch()) {
        while (Orders_DispatchNextCommand()) {}
    }
}

void Tactics_PumpInputMessages(void) {
    Igizone_PollDeferredNetPause();

    if (!NetSession_IsActive()) {
        NativeSave::captureOrders();
        Tactics_RunSinglePlayerTick();
        dr_mp_on_tick();
        return;
    }

    Net_Pump();
    if (g_tacticsNetRoundWaiting) {
        if (g_tacticsNetRoundSendOrders) {
            Orders_EnqueueValidatedByteCommand(g_viewTeam);
            provisional_timing_count_34d6c8 = 0;
        }
        unsigned status = NetRound_PollStatus(&g_tacticsNetRoundSendOrders);
        g_tacticsNetRoundWaiting = (status & 2u) >> 1;
        if (!(status & 1u)) {
            IgiMsg_Printf("Console is now in single player mode");
        }
        if (status & 4u) {
            IgiMsg_Printf("Change in multiplayer game participants");
        }
        if (!g_tacticsNetRoundWaiting) {
            g_tacticsNetRoundReady = 1;
            s_tacticsNetRoundSlowdown = (!g_tacticsNetRoundActive) ? 1 : 0;
        } else if (!g_tacticsNetRoundActive) {
            NetRound_CheckTimeouts();
        }
    }

    if (g_tacticsNetRoundActive) {
        Tactics_UpdateSystems();
        dr_mp_on_tick();
        if (++provisional_timing_count_34d6c8 >= g_gameTickStep) {
            g_tacticsNetRoundActive = 0;
        }
    }

    if (g_tacticsNetRoundReady && !g_tacticsNetRoundActive) {
        g_tacticsNetRoundReady = 0;
        g_tacticsNetRoundActive = 1;

        unsigned now = Timer_ReadMilliseconds();
        int spd = (g_gameSpeed > 0) ? g_gameSpeed : 20;
        if (g_tacticsLastGameSpeed != spd) {
            g_tacticsLastGameSpeed = spd;
            g_gameLastTick = now;
            g_tacticsTimingInc = 10;
            g_tacticsTimingInterval = 1000 / spd;
        }

        int baseInterval = 1000 / spd;
        if (s_tacticsNetRoundSlowdown) {
            g_tacticsTimingInterval += g_tacticsTimingInc;
            int maxInterval = baseInterval * 8;
            if (g_tacticsTimingInterval > maxInterval) g_tacticsTimingInterval = maxInterval;
        } else if (g_tacticsTimingInterval > baseInterval) {
            int step = (g_tacticsTimingInterval - baseInterval + 3) / 4;
            if (step < g_tacticsTimingInc) step = g_tacticsTimingInc;
            g_tacticsTimingInterval -= step;
            if (g_tacticsTimingInterval <= baseInterval) g_tacticsTimingInterval = baseInterval;
        }

        --g_tacticsTimingInc;
        if (g_tacticsTimingInc <= 1) g_tacticsTimingInc = 1;

        Orders_RebuildTeamUnitLists();
        while (Orders_DispatchNextCommand()) {}
        g_tacticsNetRoundWaiting = 1;
        g_tacticsNetRoundSendOrders = 1;
    }
}
uint32_t Timer_ReadMilliseconds(void) { return timeGetTime(); }

int Optical_GetSelectedDrive(void) { return 1; }
void Optical_InitDriveFlags(void) {}
int Optical_ProbeVolumeLabel(int, const char *) { return 1; }

void Debug_CaptureAllocationTrace(void *, uint32_t) {}
uint32_t Debug_GetTrackedPayloadBytes(void) { return 0; }
void Debug_InitializeModuleReport(void) {}
void Debug_RecordCaller(void *) {}
void Debug_ValidateAllocationGuards(void) {}
const char *Game_LookupModuleName(void *) { return "darkreign"; }
void Game_ReportStack(void) {}

// =========================================================================
// Out-of-SP-scope MP / ActiveNet / MapEditor / DirectPlay stubs
// =========================================================================
void ActiveNet_PollCallback(void) {}
void ActiveNet_ShowUpdateProgress(int, int) {}
void ActiveNet_Shutdown(void) {}
void MultiMenu_DefaultIdle(void) {}
int MultiMenu_InitActiveNet(void) { return 0; }
extern int g_runMode;

// (MultiMenu_Run is implemented in port/mp_menu.cpp)
int MultiMenu_ShowConfirmDialog(const char *, const char *) { return 0; }
void MultiMenu_ShowMessage(const char *, const char *) {}
int MapEditor_Run(void) {
    fprintf(stderr, "[darkreign] Map Editor is not implemented in this port; returning to main menu.\n");
    g_shellNextScreen = 3;
    g_runMode = 0;
    return 0;
}

// (dp* ActivNet transport functions are implemented in port/sdl_net_dp.cpp)

void report_score_begin_19f82c(void) {}
void report_score_end_19f820(void) {}
void report_score_field_19f826(void) {}

// =========================================================================
// Remaining unaliased SP helper/data symbols
// =========================================================================
int seemap_count = 0;
void *seemap_head = nullptr;
int seemap_serial = 0;
extern const char provisional_condition_1db5dc[] = "";
extern const char provisional_path_1db5e0[] = "";

// ParseIt_DispatchStatement (RVA 0x20450, unclaimed in src/): full statement dispatcher
// for Dark Reign's ParseIt script engine (shellCFG.h + all AI .aip / aipdef.h scripts).
extern void *Game_Allocate(unsigned size);
extern int ParseIt_ParseFile(const char *filename, void *ctx);
extern int ParseIt_ClassifyChar(char ch);
extern void ParseIt_Normalize(char **text, int (*classify)(char));
typedef char DrParseItToken[80];
extern void ParseIt_Tokenize(const char *text, int *outCount, int *outInts,
                             double *outValues, DrParseItToken *outTokens, int *outTypes);
extern int ParseIt_ParseDefine(void *parser, int tokenCount, int *tokenTypes,
                               double *tokenValues, DrParseItToken *tokens, int *tokenInts);
extern int ParseIt_ParseRecordArray(void *parser, const char *recordTypeName,
                                    int tokenCount, int *tokenTypes,
                                    double *tokenValues, DrParseItToken *tokens, int *tokenInts);
extern int ParseIt_AssignSymbol(void *parser, const char *name,
                                int tokenCount, int *tokenTypes,
                                double *tokenValues, DrParseItToken *tokens, int *tokenInts);
extern int ParseIt_ParseIf(const char *text, int *pos, int textLen, void *ctx, char **stmtBuf);
extern double ParseIt_EvalExpr(void *parser, int startIndex, int endIndex,
                               int *tokenTypes, double *tokenValues,
                               DrParseItToken *tokens, int *tokenInts,
                               int *outIsInt, int *outIntValue, int *outError);

struct DrParseItField {
    int kind;
    char *name;
    int size;
    DrParseItField *next;
};
struct DrParseItRecord {
    char *name;
    int size;
    DrParseItField *fields;
    DrParseItRecord *next;
};
struct DrParseItSymbol {
    int type;
    char *name;
    char *stringValue;
    int intValue;
    double doubleValue;
    DrParseItRecord *record;
    int entryCount;
    int unused20;
    DrParseItSymbol *next;
};
struct DrParseItParser {
    int symbolCount;
    DrParseItSymbol *symbols;
    int recordCount;
    DrParseItRecord *records;
};

extern DrParseItRecord *ParseIt_CreateRecord(const char *name);
extern DrParseItField *ParseIt_CreateField(int type, const char *name);
extern void ParseIt_ParseSizedField(DrParseItRecord *record, int *index,
                                    int count, DrParseItToken *tokens, int kind, int size);

static void dr_parseit_append_field(DrParseItRecord *rec, DrParseItField *field, int size) {
    field->size = size;
    field->next = nullptr;
    if (!rec->fields) {
        rec->fields = field;
    } else {
        DrParseItField *tail = rec->fields;
        while (tail->next) tail = tail->next;
        tail->next = field;
    }
    rec->size += size;
}

int ParseIt_DispatchStatement(const char *text, int *pos, int endPos,
                              void *ctxPtr, int tokenType, const char *token,
                              char **stmtBuf) {
    if (!ctxPtr || !stmtBuf || !*stmtBuf) return 0;
    auto *parser = static_cast<DrParseItParser *>(ctxPtr);

    // #include "filename"
    if (tokenType == 16) {
        const char *p = *stmtBuf;
        while (*p && *p != '"' && *p != '<') ++p;
        if (*p == '"' || *p == '<') {
            char closeCh = (*p == '"') ? '"' : '>';
            ++p;
            const char *start = p;
            while (*p && *p != closeCh && *p != '\r' && *p != '\n') ++p;
            size_t len = static_cast<size_t>(p - start);
            if (len > 0 && len < 255) {
                char incPath[256];
                std::memcpy(incPath, start, len);
                incPath[len] = '\0';
                int rc = ParseIt_ParseFile(incPath, ctxPtr);
                return (rc == 10) ? -1 : rc;
            }
        }
        return 0;
    }

    // if (...)
    if (tokenType == 11) {
        return ParseIt_ParseIf(text, pos, endPos, ctxPtr, stmtBuf);
    }

    // Normalize and tokenize statement
    ParseIt_Normalize(stmtBuf, ParseIt_ClassifyChar);
    constexpr int kMaxToks = 4096;
    auto *tokenInts = static_cast<int *>(std::calloc(kMaxToks, sizeof(int)));
    auto *tokenTypes = static_cast<int *>(std::calloc(kMaxToks, sizeof(int)));
    auto *tokenValues = static_cast<double *>(std::calloc(kMaxToks, sizeof(double)));
    auto *tokens = static_cast<DrParseItToken *>(std::calloc(kMaxToks, sizeof(DrParseItToken)));
    int tokenCount = 0;
    ParseIt_Tokenize(*stmtBuf, &tokenCount, tokenInts, tokenValues, tokens, tokenTypes);

    int rc = 0;
    if (tokenCount > 0) {
        switch (tokenType) {
        case 7:  // #define NAME VALUE
            rc = ParseIt_ParseDefine(ctxPtr, tokenCount, tokenInts, tokenValues, tokens, tokenTypes);
            break;

        case 5: {  // struct NAME { fields... };
            if (tokenCount >= 3) {
                DrParseItRecord *rec = ParseIt_CreateRecord(tokens[0]);
                int idx = 1;
                while (idx < tokenCount && tokens[idx][0] != '{') ++idx;
                if (idx < tokenCount && tokens[idx][0] == '{') ++idx;
                while (idx < tokenCount && tokens[idx][0] != '}') {
                    int fkind = 0, fsize = 0;
                    if (std::strcmp(tokens[idx], "int") == 0) {
                        fkind = 1; fsize = 4;
                    } else if (std::strcmp(tokens[idx], "float") == 0) {
                        fkind = 2; fsize = 4;
                    } else if (std::strcmp(tokens[idx], "double") == 0) {
                        fkind = 3; fsize = 8;
                    } else if (std::strcmp(tokens[idx], "char") == 0) {
                        if (idx + 2 < tokenCount && tokens[idx + 2][0] == '[') {
                            const char *fieldName = tokens[idx + 1];
                            int endBr = idx + 3;
                            while (endBr < tokenCount && tokens[endBr][0] != ']') ++endBr;
                            int isInt = 0, arrSize = 80, evalErr = 0;
                            if (endBr > idx + 3) {
                                ParseIt_EvalExpr(ctxPtr, idx + 3, endBr - 1, tokenInts, tokenValues,
                                                 tokens, tokenTypes, &isInt, &arrSize, &evalErr);
                            }
                            if (arrSize <= 0) arrSize = 80;
                            dr_parseit_append_field(rec, ParseIt_CreateField(10, fieldName), arrSize);
                            idx = endBr + 1;
                            while (idx < tokenCount && tokens[idx][0] != ';') ++idx;
                            if (idx < tokenCount && tokens[idx][0] == ';') ++idx;
                            continue;
                        }
                        fkind = 4; fsize = 1;
                    }
                    if (fkind != 0 && idx + 1 < tokenCount) {
                        dr_parseit_append_field(rec, ParseIt_CreateField(fkind, tokens[idx + 1]), fsize);
                        idx += 2;
                        while (idx < tokenCount && tokens[idx][0] != ';') ++idx;
                        if (idx < tokenCount && tokens[idx][0] == ';') ++idx;
                    } else {
                        ++idx;
                    }
                }
                rec->next = parser->records;
                parser->records = rec;
                parser->recordCount++;
            }
            break;
        }

        case 8:  // RECORD_TYPE varName[SIZE]; #DATA ... #END_DATA
            rc = ParseIt_ParseRecordArray(ctxPtr, token, tokenCount, tokenInts,
                                          tokenValues, tokens, tokenTypes);
            break;

        case 1:  // int
        case 2:  // float
        case 3:  // double
        case 4:  // char
        {
            auto *sym = static_cast<DrParseItSymbol *>(Game_Allocate(sizeof(DrParseItSymbol)));
            std::memset(sym, 0, sizeof(DrParseItSymbol));
            size_t nlen = std::strlen(tokens[0]);
            sym->name = static_cast<char *>(Game_Allocate(static_cast<unsigned>(nlen + 1)));
            std::memcpy(sym->name, tokens[0], nlen + 1);
            sym->type = tokenType;
            sym->next = parser->symbols;
            parser->symbols = sym;
            parser->symbolCount++;
            if (tokenCount >= 3 && tokens[1][0] == '=') {
                int effCount = tokenCount - 1;
                if (effCount > 1 && tokens[effCount][0] == ';') --effCount;
                rc = ParseIt_AssignSymbol(ctxPtr, tokens[0], effCount, tokenInts + 1,
                                          tokenValues + 1, tokens + 1, tokenTypes + 1);
            }
            break;
        }

        case 9: {  // Existing symbol assignment
            int effCount = tokenCount;
            if (effCount > 1 && tokens[effCount - 1][0] == ';') --effCount;
            rc = ParseIt_AssignSymbol(ctxPtr, token, effCount, tokenInts,
                                      tokenValues, tokens, tokenTypes);
            break;
        }

        default:
            break;
        }
    }

    std::free(tokenInts);
    std::free(tokenTypes);
    std::free(tokenValues);
    std::free(tokens);
    return rc;
}
void Zlib_DefaultFree(void *, void *p) { std::free(p); }
void zlib_gen_codes(void *, int, void *) {}
int f_ade00(void) { return 0; }
int f_b0410(void) { return 0; }
void provisional_Me_cpp_routine_at_0xdcc90(void) {}
extern int Engine_WritePalette(const void *entries, int first, int count);
void provisional_apply_14b20(const void *entries, int first, int count) {
    Engine_WritePalette(entries, first, count);
}
int provisional_sub_179170(void) { return 0; }
int provisional_sub_19310(void) { return 0; }
int provisional_sub_44110(void) { return 0; }
int provisional_sub_44e30(void) { return 0; }
uint32_t provisional_sub_71b40(void) { return timeGetTime(); }
int provisional_sub_d837f(void) { return 0; }

}  // extern "C"
