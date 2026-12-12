// GOG 2.1.0.46 DKREIGN.EXE RVA 0xcfa00, 334 retail bytes.
// Original function name unknown (queue provenance: provisional_sub_cfa00).
#include "file_record.h"
#include "team_data.h"
extern "C" {
extern unsigned char g_teamLockRelationships; // RVA 0x34f176
extern int g_viewTeam;                       // RVA 0x34d664
extern void *g_relationshipAllianceChangedEffect;      // RVA 0x3183a4
extern void *g_relationshipNewEnemyEffect;     // RVA 0x3183a8
extern void *g_relationshipPathEffect;    // RVA 0x3183ac
int __fastcall NetSession_IsActive();         // RVA 0x18d400
int __fastcall NetSlot_ForTeam(int);          // RVA 0x1901f0
int __fastcall NetSlot_IsPlayer(int);         // RVA 0x18ff00
int __fastcall Team_GetRelationship(int, int);// RVA 0x1a20
const char *__fastcall provisional_sub_23d0(int); // RVA 0x23d0
void __fastcall provisional_team_1bb0(int, int, int); // RVA 0x1bb0
int __fastcall Effect_PlayAt(void *, int, int); // RVA 0x639c0
int __cdecl Effect_PlayFormattedAt(void *, int, int, ...); // RVA 0x639e0

// FileRecord flags at +6 supplies the initiating team, payload[0] at +8 the
// receiving team, payload[1] at +9 the requested relationship. These meanings
// are specific to this command; use the shared record layout without changing
// its globally named header fields. TeamData value24C/value250 are the existing
// shared fields used as notification coordinates; original field names unknown.
void __fastcall Orders_ApplyRelationship(FileRecord *command) {
    if (!g_teamLockRelationships && command->payload[0] == g_viewTeam &&
        NetSession_IsActive() && NetSlot_IsPlayer(NetSlot_ForTeam(command->flags)) &&
        NetSlot_IsPlayer(NetSlot_ForTeam(command->payload[0]))) {
        int forwardRelationship = Team_GetRelationship(command->flags, command->payload[0]);
        int reverseRelationship = Team_GetRelationship(command->payload[0], command->flags);
        if (forwardRelationship != 4 && reverseRelationship != 4 && command->payload[1] == 4) {
            int sender = command->flags;
            const char *name = provisional_sub_23d0(sender);
            Effect_PlayFormattedAt(g_relationshipAllianceChangedEffect,
                g_teamData[sender].value24C, g_teamData[sender].value250, name);
        }
        if (command->payload[1] == 1) {
            int sender = command->flags;
            Effect_PlayAt(g_relationshipPathEffect,
                g_teamData[sender].value24C, g_teamData[sender].value250);
        } else {
            int sender = command->flags;
            Effect_PlayAt(g_relationshipNewEnemyEffect,
                g_teamData[sender].value24C, g_teamData[sender].value250);
        }
    }
    provisional_team_1bb0(command->flags, command->payload[0], command->payload[1]);
}
}
