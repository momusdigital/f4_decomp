#pragma once
// The members of PackageTarget by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct PackageTarget
{
    unsigned char eTargType;   // 0x00
    char pad01[0x7];
    int eInterruptTarg;   // 0x08
    char pad0c[0x4];
    int iValue;   // 0x10
    char pad14[0x4];
};
}
