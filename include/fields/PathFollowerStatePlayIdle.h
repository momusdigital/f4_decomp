#pragma once
// The members of PathFollowerStatePlayIdle by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct PathFollowerStatePlayIdle
{
    char pad00[0x8];
    void *spIdleData_pPtr;   // 0x08
    int eState;   // 0x10
    char pad14[0x4];
};
}
