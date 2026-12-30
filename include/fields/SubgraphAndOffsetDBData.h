#pragma once
// The members of SubgraphAndOffsetDBData by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct SubgraphAndOffsetDBData
{
    char pad00[0x8];
    unsigned __int64 IdentifierForData_ulIdentifier;   // 0x08
};
}
