#pragma once
// The members of BGSProcedureHoldPositionExecState by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BGSProcedureHoldPositionExecState
{
    char pad00[0x8];
    void *pHoldLocation;   // 0x08
    void *pHoldPreferredLocation;   // 0x10
    void *pHoldUntilEngagedLocation;   // 0x18
};
}
