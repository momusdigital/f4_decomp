#pragma once
// The members of CombatPathingGoalPolicyReturnToCombatArea by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct CombatPathingGoalPolicyReturnToCombatArea
{
    void *pSearch;   // 0x00
    void *Goal_pNavMesh;   // 0x08
    unsigned short Goal_usTriangle;   // 0x10
    char pad12[0x6];
    float Goal_Location_x;   // 0x18
    float Goal_Location_y;   // 0x1c
    float Goal_Location_z;   // 0x20
    char pad24[0x4];
    void *spCombatArea_m_pObject;   // 0x28
    float GoalLocation_x;   // 0x30
    float GoalLocation_y;   // 0x34
    float GoalLocation_z;   // 0x38
    char pad3c[0x4];
};
}
