#pragma once
// The members of GetBestWeaponFunctor by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct GetBestWeaponFunctor
{
    char pad00[0x8];
    void *pUser;   // 0x08
    void *BestCandidate_pObject;   // 0x10
    void *BestCandidate_spInstanceData_pPtr;   // 0x18
    unsigned int uiBestCandidateCount;   // 0x20
    float fBestScore;   // 0x24
    int eCombatWeaponType;   // 0x28
    int eWeaponType;   // 0x2c
    int eBipedObject;   // 0x30
    char pad34[0x4];
};
}
