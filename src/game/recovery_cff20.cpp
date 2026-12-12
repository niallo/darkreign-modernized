/*
 * Recovery unit for retail RVA 0xcff20 (size 25 bytes).
 * Queue symbol: provisional_sub_cff20
 * Semantic name: NetCmd_ApplyGameSpeed
 * Profile: vc42-squad
 *
 * Applies the requested game speed (+0x08) via Tactics_SetGameSpeed and
 * notifies IgiEvnt_HandleEvent(0, cmd->eventCode) (+0x06).
 */

struct GameSpeedCommand {
    unsigned char pad00[0x06];
    unsigned char eventCode;
    unsigned char pad07;
    int speed;
};

extern "C" {
void __fastcall Tactics_SetGameSpeed(int speed);              // RVA 0x11280 (@Tactics_SetGameSpeed@4)
void __fastcall IgiEvnt_HandleEvent(int category, int event); // RVA 0xbf8f0 (@IgiEvnt_HandleEvent@8)
}

extern "C" void __fastcall NetCmd_ApplyGameSpeed(GameSpeedCommand *cmd) {
    Tactics_SetGameSpeed(cmd->speed);
    IgiEvnt_HandleEvent(0, cmd->eventCode);
}
