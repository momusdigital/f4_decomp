#pragma once
// The members of BGSProcedurePatrolExecState by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BGSProcedurePatrolExecState
{
    char pad00[0x8];
    float fStandardPatrolPointRadius;   // 0x08
    char pad0c[0x4];
    void *pPatrolData;   // 0x10
    void *pUseIdleMarkerExecState;   // 0x18
    void *pSitSleepExecState;   // 0x20
    char pad28[0x10];
    unsigned __int64 FurnTarget_NameAndFlags;   // 0x38
    void *FurnTarget_Pointer;   // 0x40
    void *spPathRequest_pPtr;   // 0x48
    void *spNextPathRequest_pPtr;   // 0x50
    void *spNextPath_pPtr;   // 0x58
    void *spToOneAheadMarkerPathRequest_pPtr;   // 0x60
    void *spOneToTwoAheadMarkerPathRequest_pPtr;   // 0x68
    void *spBuildingNextPathQueue_pPtr;   // 0x70
    bool bPathThroughMarker;   // 0x78
    bool bCompleted;   // 0x79
    bool bInitInFlight;   // 0x7a
    char pad7b[0x5];
};
}
