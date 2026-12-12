struct UiManager;
struct UiBitmapCache;

extern "C" {

UiManager *g_uiManager = nullptr;
UiBitmapCache *g_uiBitmapCache = nullptr;
int ownerClearStates[9] = {};
extern char g_shellTextBufferA[];
char *g_shellTextCursor = g_shellTextBufferA;
static char emptyDescription[] = "";
char *g_endcondEmptyDescription = emptyDescription;
static unsigned char errorText[] = "Error";
unsigned char *g_mlErrorText = errorText;
static unsigned char bevelPalette[] = {12, 10, 8, 7, 0, 5, 5, 5, 25, 15, 22, 24, 138};
unsigned char *g_tacticsPalette = bevelPalette;
const char *g_reportUnknownModule = "(unknown)";
const char *g_reportKernelModule = "(kernel)";

const char *provisional_build_type_names[] = {
    "NUMBER_TO_HAVE", "NUMBER_TO_BUILD", "RATIO_TO_BUILD", "RATIO_TO_HAVE",
};

const char *g_tfscenTrailModes[] = {
    "Reverse", "Loop", "Stop", nullptr,
};

const char *g_tfscenTrailDirections[] = {
    "Forward", "Reversed",
};

const char *g_ordersCommandNames[] = {
    "QCLEARSELECTED", "QADDSELECTED", "QSTOP", "QMOVE",
    "QROTATE", "QFIREATGROUND", "QFIREATUNIT", "QFIREATBUILDING",
    "QLOCALADDWAYPOINT", "QLOCALCLEAR", "QLOCALEXECUTE", "QGLOBALADDWAYPOINT",
    "QGLOBALCLEAR", "QGLOBALEXECUTE", "QCONSTRUCTBUILDING", "QCONSTRUCTUNIT",
    "QDISEMBARK", "QDISEMBARKBLD", "QSELLBUILDING", "QCANCELBUILDING",
    "QTELEPORT", "QGIVEUNITS", "QGIVECREDITS", "QCHECKSYNC",
    "QCHANGEALLY", "QUPGRADEBUILDING", "QSETTENACITY", "QSETSELFPRESERVATION",
    "QSETAUTONOMY", "QMORPHINTOUNIT", "QMORPHINTOOVL", "QBOARDUNIT",
    "QBOARDBUILDING", "QSCATTER", "QREPAIRBUILDING", "QPAUSECONSTRUCT",
    "QUNPAUSECONSTRUCT", "QCANCELCONSTRUCT", "QPACKBUILDING", "QUNPACKBUILDING",
    "QSETBLDDEST", "QSETCLUSTDEST", "QDUMPLISTS", "QPOWERTOGGLE",
    "QBLEND", "QALTERNATESTATE", "QSELFDESTRUCT", "QSELLRESOURCE",
    "QPHASE", "QUNPHASE", "QGRABUNIT", "QSPY",
    "QSABOTAGEBUILDING", "QUNMORPH", "QDUMPRESOURCES", "QGOTOREPAIR",
    "QGOTOREARM", "QREPAIRSELF", "QREARMSELF", "QSETUPTRANSPORT",
    "QAITAKEOVER", "QGAMESPEED", "QAUTOMOVEON", "QAUTOMOVEOFF",
    "QUNITSPECFUNC", "QTACTICALAI", "QSAVEGAME", "QMPQUIT",
    "QSPEEDORDERS", "QPOWERSPIKE", "QEMPPULSE", "QFLAGMAP",
};

const char *data_20c5d8[] = {
    "punct_1.wav", "punct_2.wav", "punct_3.wav", "punct_4.wav",
    "punct_5.wav", "punct_6.wav", "punct_7.wav", "punct_8.wav",
    "punct_9.wav", "punct_10.wav", "punct_11.wav", "punct_12.wav",
    "punct_13.wav", "punct_14.wav", "t1", "t2",
    "t3", "t4", "m01f", "m02f",
    "m03f", "m04f", "m05f", "m06f",
    "m07f", "m08f", "m09f", "m10f",
    "m11f", "m12f", "m13t", nullptr,
    "t1", "t2", "t3", "t4",
    "m01i", "m02i", "m03i", "m04i",
    "m05i", "m06i", "m07i", "m08i",
    "m09i", "m10i", "m11i", "m12i",
    "m13t", nullptr, "sh1", "sh2",
    "sh3", "sh4", "sh5", "sh6",
    "sh7", nullptr, "fgx1", "fgx2",
    "fgx3", "fgx4", "fgx5", "fgx6",
    "fgx7",
};

extern const char *const zlib_errmsg[] = {
    "need dictionary", "stream end", "", "file error",
    "stream error", "data error", "insufficient memory", "buffer error",
    "incompatible version", "",
};
const char *g_zlibMemErrorMsg = "insufficient memory";
const char *g_uiResourceDir = "";
const char *g_desktopSpinnerChars = "/|\\-";

const char *g_tfscenWaypointKinds[] = {
    "Move", "Fire",
};

} // extern "C"
