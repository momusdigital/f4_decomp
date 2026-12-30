#pragma once
// The members of FindNonExcludedDeliveryFunctor by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct FindNonExcludedDeliveryFunctor
{
    char pad00[0x10];
    unsigned int uiIndexCount;   // 0x10
    char pad14[0x4];
    int eExcludedDelivery;   // 0x18
    char pad1c[0x4];
};
}
