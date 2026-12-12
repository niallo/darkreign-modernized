#include <stdio.h>
#include <string.h>

// Provisional layout matching src/aip.cpp for the Aip configuration block
// reached via [self + 0x48].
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
};

// Provisional owning AI object passed in ECX; only offset 0x48 is observed here.
struct AiStrategyHolder {
    char unknown00[0x48];
    Aip *aip;
};

extern "C" {

void __fastcall Progress_DrawRow(const char *text);

void __fastcall provisional_sub_7a4e0(AiStrategyHolder *self, const char *name, int value) {
    char buf[204];

    if (strcmp(name, "threat_priority") == 0 || strcmp(name, "threat") == 0) {
        sprintf(buf, "Old threat_priority: %d", self->aip->threat_priority);
        Progress_DrawRow(buf);
        self->aip->threat_priority = value;
        sprintf(buf, "New threat_priority: %d", self->aip->threat_priority);
        Progress_DrawRow(buf);
    } else if (strcmp(name, "distance_priority") == 0 || strcmp(name, "distance") == 0) {
        sprintf(buf, "Old distance_priority: %d", self->aip->distance_priority);
        Progress_DrawRow(buf);
        self->aip->distance_priority = value;
        sprintf(buf, "New distance_priority: %d", self->aip->distance_priority);
        Progress_DrawRow(buf);
    } else if (strcmp(name, "recon_period") == 0 || strcmp(name, "recon") == 0) {
        sprintf(buf, "Old recon_period: %d", self->aip->recon_period);
        Progress_DrawRow(buf);
        self->aip->recon_period = value;
        sprintf(buf, "New recon_period: %d", self->aip->recon_period);
        Progress_DrawRow(buf);
    } else if (strcmp(name, "defend") == 0 || strcmp(name, "defend_buildings_priority") == 0) {
        sprintf(buf, "Old Defend Base: %d", self->aip->defend_buildings_priority);
        Progress_DrawRow(buf);
        self->aip->defend_buildings_priority = value;
        sprintf(buf, "New Defend Base: %d", self->aip->defend_buildings_priority);
        Progress_DrawRow(buf);
    } else if (strcmp(name, "perimeter_priority") == 0 || strcmp(name, "perimeter") == 0) {
        sprintf(buf, "Old perimeter_priority:         %d", self->aip->perimeter_priority);
        Progress_DrawRow(buf);
        self->aip->perimeter_priority = value;
        sprintf(buf, "New perimeter_priority:         %d", self->aip->perimeter_priority);
        Progress_DrawRow(buf);
    } else if (strcmp(name, "resource_priority") == 0 || strcmp(name, "resource") == 0) {
        sprintf(buf, "Old resource_priority:         %d", self->aip->resource_priority);
        Progress_DrawRow(buf);
        self->aip->resource_priority = value;
        sprintf(buf, "New resource_priority:         %d", self->aip->resource_priority);
        Progress_DrawRow(buf);
    } else if (strcmp(name, "danger_priority") == 0 || strcmp(name, "danger") == 0) {
        sprintf(buf, "Old danger_priority:         %d", self->aip->danger_priority);
        Progress_DrawRow(buf);
        self->aip->danger_priority = value;
        sprintf(buf, "New danger_priority:         %d", self->aip->danger_priority);
        Progress_DrawRow(buf);
    } else if (strcmp(name, "attack") == 0 || strcmp(name, "attack_enemy_base_priority") == 0) {
        sprintf(buf, "Old Attack Enemy Base:   %d", self->aip->attack_enemy_base_priority);
        Progress_DrawRow(buf);
        self->aip->attack_enemy_base_priority = value;
        sprintf(buf, "New Attack Enemy Base:   %d", self->aip->attack_enemy_base_priority);
        Progress_DrawRow(buf);
    } else if (strcmp(name, "persist") == 0 || strcmp(name, "persistence_priority") == 0) {
        sprintf(buf, "Old Persistence:         %d", self->aip->persistence_priority);
        Progress_DrawRow(buf);
        self->aip->persistence_priority = value;
        sprintf(buf, "New Persistence:         %d", self->aip->persistence_priority);
        Progress_DrawRow(buf);
    } else if (strcmp(name, "exploration") == 0 || strcmp(name, "exploration_priority") == 0) {
        sprintf(buf, "Old Exploration:         %d", self->aip->exploration_priority);
        Progress_DrawRow(buf);
        self->aip->exploration_priority = value;
        sprintf(buf, "New Exploration:         %d", self->aip->exploration_priority);
        Progress_DrawRow(buf);
    } else if (strcmp(name, "scripted") == 0 || strcmp(name, "scripted_priority") == 0) {
        sprintf(buf, "Old Scripted:            %d", self->aip->scripted_priority);
        Progress_DrawRow(buf);
        self->aip->scripted_priority = value;
        sprintf(buf, "New Scripted:            %d", self->aip->scripted_priority);
        Progress_DrawRow(buf);
    } else if (strcmp(name, "min_match") == 0 || strcmp(name, "min_matching_force_ratio") == 0) {
        sprintf(buf, "Old Min Match:           %lf", self->aip->min_matching_force_ratio);
        Progress_DrawRow(buf);
        self->aip->min_matching_force_ratio = (float)value * 0.1f;
        sprintf(buf, "New Min Match:           %lf", self->aip->min_matching_force_ratio);
        Progress_DrawRow(buf);
    } else if (strcmp(name, "max_match") == 0 || strcmp(name, "max_matching_force_ratio") == 0) {
        sprintf(buf, "Old Max Match:           %lf", self->aip->max_matching_force_ratio);
        Progress_DrawRow(buf);
        self->aip->max_matching_force_ratio = (float)value * 0.1f;
        sprintf(buf, "New Max Match:           %lf", self->aip->max_matching_force_ratio);
        Progress_DrawRow(buf);
    } else if (strcmp(name, "min_df") == 0 || strcmp(name, "min_building_defense_force") == 0) {
        sprintf(buf, "Old Min Defend:          %d", self->aip->min_building_defense_force);
        Progress_DrawRow(buf);
        self->aip->min_building_defense_force = value;
        sprintf(buf, "New Min Defend:          %d", self->aip->min_building_defense_force);
        Progress_DrawRow(buf);
    } else if (strcmp(name, "max_df") == 0 || strcmp(name, "max_building_defense_force") == 0) {
        sprintf(buf, "Max Defend:          %d", self->aip->max_building_defense_force);
        Progress_DrawRow(buf);
        self->aip->max_building_defense_force = value;
        sprintf(buf, "Max Defend:          %d", self->aip->max_building_defense_force);
        Progress_DrawRow(buf);
    } else if (strcmp(name, "min_exploration_force") == 0 || strcmp(name, "min_xf") == 0) {
        sprintf(buf, "Old min_exploration_force: %d", self->aip->min_exploration_force);
        Progress_DrawRow(buf);
        self->aip->min_exploration_force = value;
        sprintf(buf, "New min_exploration_force: %d", self->aip->min_exploration_force);
        Progress_DrawRow(buf);
    } else if (strcmp(name, "max_exploration_force") == 0 || strcmp(name, "max_xf") == 0) {
        sprintf(buf, "Old max_exploration_force: %d", self->aip->max_exploration_force);
        Progress_DrawRow(buf);
        self->aip->max_exploration_force = value;
        sprintf(buf, "New max_exploration_force: %d", self->aip->max_exploration_force);
        Progress_DrawRow(buf);
    } else if (strcmp(name, "min_resource_force") == 0 || strcmp(name, "min_rf") == 0) {
        sprintf(buf, "Old min_resource_force: %d", self->aip->min_resource_force);
        Progress_DrawRow(buf);
        self->aip->min_resource_force = value;
        sprintf(buf, "New min_resource_force: %d", self->aip->min_resource_force);
        Progress_DrawRow(buf);
    } else if (strcmp(name, "max_resource_force") == 0 || strcmp(name, "max_rf") == 0) {
        sprintf(buf, "Old max_resource_force: %d", self->aip->max_resource_force);
        Progress_DrawRow(buf);
        self->aip->max_resource_force = value;
        sprintf(buf, "New max_resource_force: %d", self->aip->max_resource_force);
        Progress_DrawRow(buf);
    } else if (strcmp(name, "cycles") == 0 || strcmp(name, "relaxation_cycles") == 0) {
        sprintf(buf, "Old Relax Cycles:        %d", self->aip->relaxation_cycles);
        Progress_DrawRow(buf);
        self->aip->relaxation_cycles = value;
        sprintf(buf, "New Relax Cycles:        %d", self->aip->relaxation_cycles);
        Progress_DrawRow(buf);
    } else if (strcmp(name, "coeff") == 0 || strcmp(name, "relaxation_coefficient") == 0) {
        sprintf(buf, "Old Relax Coefficient:   %f", self->aip->relaxation_coefficient);
        Progress_DrawRow(buf);
        self->aip->relaxation_coefficient = (float)value * 0.1f;
        sprintf(buf, "New Relax Coefficient:   %f", self->aip->relaxation_coefficient);
        Progress_DrawRow(buf);
    } else if (strcmp(name, "ground_unit_threat") == 0 || strcmp(name, "ground") == 0) {
        sprintf(buf, "Old ground_unit_threat: %d", self->aip->ground_unit_threat);
        Progress_DrawRow(buf);
        self->aip->ground_unit_threat = value;
        sprintf(buf, "New ground_unit_threat: %d", self->aip->ground_unit_threat);
        Progress_DrawRow(buf);
    } else if (strcmp(name, "danger_diminishment") == 0 || strcmp(name, "dimin") == 0) {
        sprintf(buf, "Old danger_diminishment:           %lf", self->aip->danger_diminishment);
        Progress_DrawRow(buf);
        self->aip->danger_diminishment = (float)value * 0.1f;
        sprintf(buf, "New danger_diminishment:           %lf", self->aip->danger_diminishment);
        Progress_DrawRow(buf);
    } else if (strcmp(name, "period") == 0 || strcmp(name, "recompute_strategy_period") == 0) {
        sprintf(buf, "Old Recompute Period:   %d cycles", self->aip->recompute_strategy_period);
        Progress_DrawRow(buf);
        self->aip->recompute_strategy_period = value;
        sprintf(buf, "New Recompute Period:   %d cycles", self->aip->recompute_strategy_period);
        Progress_DrawRow(buf);
    }
}

}
