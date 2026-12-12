#include <stdio.h>

// Provisional layout matching src/aip.cpp and src/retail_7a4e0.cpp for the Aip
// configuration block reached via [self + 0x48].
struct Aip {
    int ground_unit_threat;           // 0x00
    int threat_priority;              // 0x04
    int distance_priority;            // 0x08
    int recon_period;                 // 0x0c
    int infiltrator_period;           // 0x10
    int powerup_period;               // 0x14
    int defend_buildings_priority;    // 0x18
    int attack_enemy_base_priority;   // 0x1c
    int persistence_priority;         // 0x20
    int exploration_priority;         // 0x24
    int scripted_priority;            // 0x28
    int perimeter_priority;           // 0x2c
    int resource_priority;            // 0x30
    int danger_priority;              // 0x34
    float danger_diminishment;        // 0x38
    char unknown3c[4];                // 0x3c
    double max_matching_force_ratio;  // 0x40
    double min_matching_force_ratio;  // 0x48
    double generic_ground_ratio;      // 0x50
    int min_perimeter_force;          // 0x58
    int max_perimeter_force;          // 0x5c
    int max_building_defense_force;   // 0x60
    int min_building_defense_force;   // 0x64
    int min_exploration_force;        // 0x68
    int max_exploration_force;        // 0x6c
    int min_resource_force;           // 0x70
    int max_resource_force;           // 0x74
    int relaxation_cycles;            // 0x78
    float relaxation_coefficient;     // 0x7c
    int tactical_ai;                  // 0x80
    int recompute_strategy_period;    // 0x84
    char unknown88[0x1360 - 0x88];    // 0x88
    char filename[0x1490 - 0x1360];   // 0x1360
};

// Provisional owning AI object passed in ECX; only offset 0x48 is observed here.
struct AiStrategyHolder {
    char unknown00[0x48];
    Aip *aip;
};

extern "C" {

void __fastcall Progress_DrawRow(const char *text);

// GOG 2.1.0.46 DKREIGN.EXE [0x7a260, 0x7a4d2) (626 bytes).
// Provisional name: provisional_sub_7a260.
// Called from Ai_debug.c (0x5feb0, call site 0x603a7) on "display" / "dis".
void __fastcall Ai_DisplayAipParameters(AiStrategyHolder *self) {
    char buf[200];

    Progress_DrawRow("AIP Parameters:");
    Progress_DrawRow("---------------");

    sprintf(buf, "Threat:              %d", self->aip->threat_priority);
    Progress_DrawRow(buf);

    sprintf(buf, "Distance:            %d", self->aip->distance_priority);
    Progress_DrawRow(buf);

    sprintf(buf, "Defend Base:         %d", self->aip->defend_buildings_priority);
    Progress_DrawRow(buf);

    sprintf(buf, "Defend Perimeter:    %d", self->aip->perimeter_priority);
    Progress_DrawRow(buf);

    sprintf(buf, "Attack Enemy Base:   %d", self->aip->attack_enemy_base_priority);
    Progress_DrawRow(buf);

    sprintf(buf, "Persistence:         %d", self->aip->persistence_priority);
    Progress_DrawRow(buf);

    sprintf(buf, "Exploration:         %d", self->aip->exploration_priority);
    Progress_DrawRow(buf);

    sprintf(buf, "Scripted:            %d", self->aip->scripted_priority);
    Progress_DrawRow(buf);

    sprintf(buf, "Match:    %lf-> %lf",
            self->aip->min_matching_force_ratio,
            self->aip->max_matching_force_ratio);
    Progress_DrawRow(buf);

    sprintf(buf, "Defend Forces: %d->%d",
            self->aip->min_building_defense_force,
            self->aip->max_building_defense_force);
    Progress_DrawRow(buf);

    sprintf(buf, "Perimeter Frc: %d->%d",
            self->aip->min_perimeter_force,
            self->aip->max_perimeter_force);
    Progress_DrawRow(buf);

    sprintf(buf, "Explore Force: %d->%d",
            self->aip->min_exploration_force,
            self->aip->max_exploration_force);
    Progress_DrawRow(buf);

    sprintf(buf, "Resource Force: %d->%d",
            self->aip->min_resource_force,
            self->aip->max_resource_force);
    Progress_DrawRow(buf);

    sprintf(buf, "Cycles, Coeff: %d, %f",
            self->aip->relaxation_cycles,
            self->aip->relaxation_coefficient);
    Progress_DrawRow(buf);

    sprintf(buf, "Recompute:           %d cycles", self->aip->recompute_strategy_period);
    Progress_DrawRow(buf);

    Progress_DrawRow(self->aip->filename);
}

}
