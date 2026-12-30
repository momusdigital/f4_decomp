#pragma once
// The members of ImportantEventData by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct ImportantEventData
{
    void *EventName_pData;   // 0x00
    char pad08[0x10];
    unsigned int ClipGeneratorNameA_iSize;   // 0x18
    char pad1c[0x4];
    bool bMotionDriven;   // 0x20
    char pad21[0x7];
};
}
