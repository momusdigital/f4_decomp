#pragma once
// The members of CustomActorPackageData by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct CustomActorPackageData
{
    char pad00[0x8];
    void *PackageData_pDataA;   // 0x08
    void *PackageData_pUIDsA;   // 0x10
    unsigned short PackageData_uiDataSize;   // 0x18
    unsigned char PackageData_ucNextUID;   // 0x1a
    char pad1b[0x5];
    void *pProcedureExecState;   // 0x20
};
}
