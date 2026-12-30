#pragma once
// The members of AnimationSpeedInformation by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct AnimationSpeedInformation
{
    char pad00[0xc];
    unsigned int SpeedCountours_uiSize;   // 0x0c
    unsigned int SpeedCountours_uiFree;   // 0x10
    unsigned int SpeedCountours_uiLastFree;   // 0x14
    void *SpeedCountours_pTerminator;   // 0x18
    char pad20[0x8];
    void *SpeedCountours_pTable;   // 0x28
};
}
