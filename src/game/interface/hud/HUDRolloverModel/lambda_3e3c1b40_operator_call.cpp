#include "f4_common.h"
#include "ActorValueOwner.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "IAnimationGraphManagerHolder.h"
#include "OBJ_REFR.h"
#include "TESForm.h"
#include <new>
#include "types/BGSKeyword.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/LOADED_REF_DATA.h"
#include "types/TBO_InstanceData.h"
#include "types/TESObjectCELL.h"
#include "types/ExtraDataList.h"

namespace ActorValueEvents {
    struct ActorValueChangedEvent;
}
class BGSInventoryList;
struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent {
    struct Event;
}


// Stand-in for IKeywordFormBase: IKeywordFormBase.h leaves slot 1 as unresolved_vfunc_1.
class RolloverKeywordFormBase
{
public:
    virtual ~RolloverKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apInstanceData) const;
};

// Stand-in for TESObjectREFR using RolloverKeywordFormBase at +0x50 and inline GetInstanceData.
class RolloverTargetRef
    : public TESForm
    , public BSHandleRefObject
    , public BSTEventSink<BSActiveGraphIfInactiveEvent>
    , public BSTEventSink<BSAnimationGraphEvent>
    , public BSTEventSink<BGSInventoryListEvent::Event>
    , public IAnimationGraphManagerHolder
    , public RolloverKeywordFormBase
    , public ActorValueOwner
    , public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount> spExtraList;

    TBO_InstanceData* GetInstanceData() const
    {
        return spExtraList.pPtr->GetInstanceData();
    }
};

extern const BGSKeyword* ActivationBlockedKeywordObject_pForm;

// Stand-in for BSTCachedCalculation<lambda> holding BSTOptional<const BGSKeyword*>.
class RolloverKeywordCalc
{
    unsigned char m_Buffer[sizeof(const BGSKeyword*)];
    bool m_bInitialized;

public:
    const BGSKeyword*& operator()()
    {
        if (!m_bInitialized)
        {
            new (m_Buffer) const BGSKeyword*(ActivationBlockedKeywordObject_pForm);
            m_bInitialized = true;
        }
        return *reinterpret_cast<const BGSKeyword**>(m_Buffer);
    }
};

class RolloverTargetRefCalc;
RolloverTargetRef*& BSTCachedCalculation_lambda_074410dc_operator_call(RolloverTargetRefCalc* apCalc);

struct lambda_3e3c1b40f4889abd1319cced6052d502
{
    RolloverKeywordCalc* pKeywordCalc;
    RolloverTargetRefCalc* pTargetRefCalc;

    bool operator()() const;
};

// src: PC_PDB_2019 0x140aba060
bool lambda_3e3c1b40f4889abd1319cced6052d502::operator()() const
{
    return (*pKeywordCalc)() &&
           BSTCachedCalculation_lambda_074410dc_operator_call(pTargetRefCalc)->HasKeyword((*pKeywordCalc)(), BSTCachedCalculation_lambda_074410dc_operator_call(pTargetRefCalc)->GetInstanceData());
}
