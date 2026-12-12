#pragma once

#include <string>

// Automated AI Campaign Player + Feature/Cursor Auditor + State Telemetry
// Strictly confined to port/ (zero changes to src/ or include/).
void dr_ai_campaign_configure(bool enableAi,
                              const std::string &dumpStatePath,
                              unsigned dumpIntervalTicks,
                              bool enableOrderRec);

void dr_ai_campaign_on_tick(unsigned tick);
void dr_ai_campaign_on_shutdown();
