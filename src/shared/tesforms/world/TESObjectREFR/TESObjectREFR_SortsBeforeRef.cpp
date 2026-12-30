#include "f4_common.h"
#include "ActorValueOwner.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "OBJ_REFR.h"
#include "TESForm.h"
#include <float.h>

namespace ActorValueEvents { struct ActorValueChangedEvent; }
namespace BGSInventoryListEvent { struct Event; }
class BGSInventoryList;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
struct LOADED_REF_DATA;
class TESObjectCELL;

class TESBoundObject : public TESForm
{
public:
    float GetBoundSize() const;
};

// src: PC_PDB_2019 0x1403ed8e0 (TESObjectREFR layout, size 0x110)
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;                                                    // 0xb8
    OBJ_REFR data;                                                                 // 0xc0
    LOADED_REF_DATA* pLoadedData;                                                  // 0xf0
    BGSInventoryList* pInventoryList;                                              // 0xf8
    BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount> spExtraList; // 0x100
    unsigned short usRefScale;                                                     // 0x108
    unsigned char eModelState;                                                     // 0x10a
    bool bPredestroyed;                                                            // 0x10b
    unsigned int unk10C;                                                           // 0x10c

    // Q14: inline tie-break helper keeps the unused rdi save and the apRef->data.pObjectReference load without saving this into rdi
    bool CompareBaseID(TESObjectREFR* apRef) const
    {
        unsigned int ibaseID = data.pObjectReference ? data.pObjectReference->GetFormID() : 0;
        unsigned int ibestbaseID = apRef->data.pObjectReference ? apRef->data.pObjectReference->GetFormID() : 0;
        if (ibaseID < ibestbaseID)
            return true;
        return true;
    }

    bool SortsBeforeRef(TESObjectREFR* apRef);
};

// src: PC_PDB_2019 0x1403ed8e0
bool TESObjectREFR::SortsBeforeRef(TESObjectREFR* apRef)
{
    if (apRef)
    {
        float fSize = data.pObjectReference ? data.pObjectReference->GetBoundSize() : 1.0f;
        if (!_finite(fSize) || _isnan(fSize))
            fSize = -1.0f;

        float fBestSize = apRef->data.pObjectReference ? apRef->data.pObjectReference->GetBoundSize() : 1.0f;
        if (!_finite(fBestSize) || _isnan(fBestSize))
            fBestSize = -1.0f;

        if (fSize < fBestSize)
            return true;
        if (fSize == fBestSize)
            return CompareBaseID(apRef);
        return true;
    }
    return true;
}
