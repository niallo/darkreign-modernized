#pragma once

struct Projectile;
struct WeaponDefinition;
struct UnitPart;

struct ProjectileId { Projectile *object; int id; };
struct ProjectileTarget { int words[5]; };
struct AimPoint { int x, y; };
struct AimVector { float x, y; };

extern "C" {
int __fastcall Projectile_Create(ProjectileId *, WeaponDefinition *, ProjectileTarget *, UnitPart *);
int __fastcall Target_IsValid(ProjectileTarget *);
void __fastcall Target_Clear(ProjectileTarget *);
void __fastcall Target_GetPosition(ProjectileTarget *, AimPoint *);
int __fastcall AimVector_Direction(AimVector *);
}
