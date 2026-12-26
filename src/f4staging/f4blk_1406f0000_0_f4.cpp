// src/f4staging/f4blk_1406f0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>

// @f4 0x1406f0150
namespace f4m_1406f0150 {
extern const BSFixedString kPackageDataRef2TypeName;
class IAITarget;
class PackageTarget;
class IAIWorldLocationHandle {
public:
    virtual void getWorldLocation();
};
class IPackageData {
public:
    virtual void getPackageData();
};
class IProcedureTreeExecState {
public:
    virtual void getExecState();
};

template <class A, class B, const BSFixedString& Name>
class BGSPackageDataPointerTemplate : public IAIWorldLocationHandle, public IPackageData {
public:
    BGSPackageDataPointerTemplate();
    virtual void getWorldLocation();
    virtual void getPackageData();
    char reserved[16];
};

class BGSPackageDataRef : public BGSPackageDataPointerTemplate<IAITarget, PackageTarget, kPackageDataRef2TypeName> {
public:
    BGSPackageDataRef() {}
};

template <class T, class Base>
class BGSTypedItem : public Base {
public:
    BGSTypedItem() {}
};

class PatrolActorPackageData {
public:
    PatrolActorPackageData();
};

extern "C" void FUN_141b0f450(char* buffer, unsigned int* fence);
extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;
extern "C" unsigned int _tls_index;
extern "C" __declspec(thread) unsigned int DAT_146a8c9c0;

class BGSProcedurePatrolExecState : public BGSTypedItem<BGSProcedurePatrolExecState, IProcedureTreeExecState> {
public:
    BGSProcedurePatrolExecState();  // src: PC_PDB_2019 0x1406f0150

    float fStandardPatrolPointRadius;
    void* pPatrolData;
    void* pUseIdleMarkerExecState;
    void* pSitSleepExecState;
    BGSPackageDataRef FurnTarget;
    void* spPathRequest;
    void* spNextPathRequest;
    void* spNextPath;
    void* spToOneAheadMarkerPathRequest;
    void* spOneToTwoAheadMarkerPathRequest;
    void* spBuildingNextPathQueue;
    bool bPathThroughMarker;
    bool bCompleted;
    bool bInitInFlight;
};

BGSProcedurePatrolExecState::BGSProcedurePatrolExecState()
    : fStandardPatrolPointRadius(0.0f)
    , pPatrolData(nullptr)
    , pUseIdleMarkerExecState(nullptr)
    , pSitSleepExecState(nullptr)
    , FurnTarget()
    , spPathRequest(nullptr)
    , spNextPathRequest(nullptr)
    , spNextPath(nullptr)
    , spToOneAheadMarkerPathRequest(nullptr)
    , spOneToTwoAheadMarkerPathRequest(nullptr)
    , spBuildingNextPathQueue(nullptr)
    , bPathThroughMarker(false)
    , bCompleted(false)
    , bInitInFlight(false)
{
    struct Saved { unsigned int value; } saved;
    saved.value = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x70;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    void* raw = reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Allocate(0x40, 0, false);
    PatrolActorPackageData* data = nullptr;
    if (raw)
        data = new (raw) PatrolActorPackageData();
    pPatrolData = data;
    DAT_146a8c9c0 = saved.value;
}
}   // namespace f4m_1406f0150
