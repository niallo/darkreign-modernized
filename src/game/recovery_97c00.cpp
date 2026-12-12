// GOG 2.1.0.46 DKREIGN.EXE RVA 0x97c00..0x97cd8.
// Queue provenance: provisional_sub_97c00. Layout views agree with
// ai_squad_plan_update.cpp; original type and function names remain unknown.
struct AiGridCell {
    unsigned char unknown00[4];
    float rawScore;
    float activeScore;
};
struct AiPlanContext {
    void *teams[9];
    int rows;
    int cols;
};
struct AiGridTeamState {
    unsigned char unknown00[0x60];
    double maxGridScore;
    double minGridScore;
    unsigned char unknown70[0x1c];
    AiGridCell ***grid;
};
extern "C" const float g_squadMatchMinScore;

extern "C" void __fastcall AiSquadPlan_ResetGridScores(
    AiPlanContext *context, AiGridTeamState *team) {
    double minScore = 1000000000.0;
    double maxScore = -1000000000.0;
    for (int row = 0; row < context->rows; ++row) {
        for (int col = 0; col < context->cols; ++col) {
            AiGridCell *cell = team->grid[row][col];
            cell->activeScore = cell->rawScore;
            if (cell->rawScore > g_squadMatchMinScore) {
                double score = cell->activeScore;
                if (score < minScore)
                    minScore = score;
                if (score > maxScore)
                    maxScore = score;
            }
        }
    }
    team->maxGridScore = maxScore;
    team->minGridScore = minScore;
}
