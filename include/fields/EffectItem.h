#pragma once
// The members of EffectItem by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct EffectItem
{
    float data_fMagnitude;   // 0x00
    int data_iArea;   // 0x04
    int data_iDuration;   // 0x08
    char pad0c[0x4];
    void *pEffectSetting;   // 0x10
    float fRawCost;   // 0x18
    char pad1c[0x4];
    void *Conditions_pHead;   // 0x20
};
}
