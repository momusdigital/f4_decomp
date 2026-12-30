// Functions of shared/ai/BGSProcedureFollow in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "Setting.h"
#include "shared/IPackageData.h"
#include "shared/IProcedureTreeExecState.h"
#include "shared/HandleManager.h"
#include "Actor.h"
#include "shared/BGSPackageDataList.h"
#include "types/BGSVisitProceduresInitActorLocation.h"
#include "NiPointer.h"

// @f4 0x1406dae30  shared/ai/BGSProcedureFollow.cpp:492
namespace ns_BGSProcedureFollowTo_Process {
extern SettingT<GameSettingCollection> fFollowSlowdownZoneWidth;
extern SettingT<GameSettingCollection> fFollowMatchSpeedZoneWidth;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess
    long uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteSelf();
    }
};


class TESFile;
struct TESFileContainer { TESFile** pFiles; };
class TESForm
{
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};

struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

class TESQuest;

class BGSPackageDataBool : public IPackageData
{
public:
    bool GetValue() const { return (uiFlags & 2) != 0; }
    uintptr_t uiFlags; // name inferred
};

class BGSPackageDataFloat : public IPackageData
{
public:
    float GetValue() const { return fValue; }
    uint64_t uiUnknown08; // meaning unknown
    float fValue;         // name inferred
};

class BGSProcessParams
{
public:
    Actor* pActor;
    TESQuest* pQuest;
    BGSPackageDataList* pDataList;

    BGSPackageDataList* GetDataList() const { return pDataList; }
};

class BGSProcessContext
{
public:
    BGSProcessParams& rParams;
    IProcedureTreeExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

class BGSProcedureFollowExecState : public IProcedureTreeExecState
{
public:
    void Process(BGSProcessContext& arContext, bool abProtectLeader);

    BSPointerHandle<TESObjectREFR> hTarget;   // +0x08 name inferred
    uint32_t uiUnknown0C;                     // meaning unknown
    uint64_t uiUnknown10;                    // meaning unknown
    uint64_t uiUnknown18;                    // meaning unknown
    uint64_t uiUnknown20;                    // meaning unknown
    uint64_t uiUnknown28;                    // meaning unknown
    uint64_t uiUnknown30;                    // meaning unknown
    uint64_t uiUnknown38;                    // meaning unknown
    uint64_t uiUnknown40;                    // meaning unknown
    uint64_t uiUnknown48;                    // meaning unknown
    uint64_t uiUnknown50;                    // meaning unknown
    uint32_t uiUnknown58;                     // meaning unknown
    float fSlowdownZoneWidth;                 // +0x5c name inferred
    float fMatchSpeedZoneWidth;               // +0x60 name inferred
};

void* PackageDataArray_GetAt(void* pArray, unsigned int uiIndex, void* pDataList);

class BGSProcedureBase
{
protected:
    class ParameterArray
    {
    public:
        IPackageData* GetParam(unsigned int, const BGSPackageDataList*) const;
    };
    ParameterArray Parameters;

    bool GetBoolParam(BGSProcessContext& context, unsigned int index) const
    {
        const BGSPackageDataBool* value = static_cast<const BGSPackageDataBool*>(
            PackageDataArray_GetAt(const_cast<ParameterArray*>(&Parameters), index, context.rParams.GetDataList()));
        return value ? value->GetValue() : false;
    }

    float GetFloatParam(BGSProcessContext& context, unsigned int index, float afDefault) const
    {
        const BGSPackageDataFloat* value = static_cast<const BGSPackageDataFloat*>(
            PackageDataArray_GetAt(const_cast<ParameterArray*>(&Parameters), index, context.rParams.GetDataList()));
        return value ? value->GetValue() : afDefault;
    }

public:
    virtual ~BGSProcedureBase();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void Load(TESFile*);
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual IProcedureTreeExecState* CreateExecState() const;
    virtual void InitExecState(BGSProcessContext&) const;
    virtual void InitActorLocation(BGSProcessContext&, BGSVisitProceduresInitActorLocation&) const;
    virtual void InitActorAnimPose(BGSProcessContext&) const;
    virtual void Process(BGSProcessContext&) const;
};

class BGSProcedureFollowTo : public BGSProcedureBase
{
public:
    virtual void Process(BGSProcessContext& arContext) const;
};

// src: PC_PDB_2019 0x1406dae30
void BGSProcedureFollowTo::Process(BGSProcessContext& arContext) const
{
    BGSProcedureFollowExecState& state = static_cast<BGSProcedureFollowExecState&>(arContext.rExecState);
    bool bProtect = GetBoolParam(arContext, 5);
    state.fSlowdownZoneWidth = GetFloatParam(arContext, 2, fFollowSlowdownZoneWidth.uValue.f);
    state.fMatchSpeedZoneWidth = GetFloatParam(arContext, 3, fFollowMatchSpeedZoneWidth.uValue.f);
    if (state.fMatchSpeedZoneWidth < state.fSlowdownZoneWidth)
    {
        float fSwap = state.fSlowdownZoneWidth;
        state.fSlowdownZoneWidth = state.fMatchSpeedZoneWidth;
        state.fMatchSpeedZoneWidth = fSwap;
    }
    NiPointer<TESObjectREFR> sptarget;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(state.hTarget, sptarget);
    if (sptarget)
    {
        state.Process(arContext, bProtect);
    }
    else
    {
        InitExecState(arContext);
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(state.hTarget, sptarget);
        if (sptarget)
            state.Process(arContext, bProtect);
    }
}
}   // namespace ns_BGSProcedureFollowTo_Process
