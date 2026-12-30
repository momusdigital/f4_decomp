// Functions of shared/ai/BGSAIWorldLocationRefRadius in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <math.h>
#include <intrin.h>
#include "shared/HandleManager.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "TESFileContainer.h"
#include "TESForm.h"
#include "NiPoint3A.h"
#include "BSTArray_inst.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "IAnimationGraphManagerHolder.h"
#include "OBJ_REFR.h"
#include "TESObjectREFR.h"
#include "shared/IAIWorldLocation.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/TESObjectCELL.h"

// @f4 0x14000b6f0  shared/ai/BGSAIWorldLocationRefRadius.cpp:230

class TESFileArray;









class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};
// One slot of the global reference handle table (names are guesses).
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
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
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
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
                aspObject = 0;
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

class BGSAIWorldLocationRefRadius
{
public:
    virtual ~BGSAIWorldLocationRefRadius();
    virtual IAIWorldLocation* Clone() const;
    virtual void RecycleChildren() const;
    virtual bool UnknownVirtual18(TESObjectREFR*) const; // compares interior cells or worldspaces
    virtual float GetRefDistanceSqFrom(TESObjectREFR*) const; // name inferred from sibling classes
    virtual bool IsRefAt(TESObjectREFR* apThatRef) const;

    BSPointerHandle<TESObjectREFR> hRef;
    float fRadius;
    float fHeight;
};

// src: PC_PDB_2019 0x14000b6f0
bool BGSAIWorldLocationRefRadius::IsRefAt(TESObjectREFR* apThatRef) const
{
    bool atLocation = false;
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spref);
    if (spref && UnknownVirtual18(apThatRef))
    {
        const NiPoint3& that = apThatRef->data.Location;
        const NiPoint3& center = spref->data.Location;
        if (fabsf(that.z - center.z) <= fHeight)
        {
            float dx = that.x - center.x;
            float dy = that.y - center.y;
            atLocation = dx * dx + dy * dy <= fRadius * fRadius;
        }
    }
    return atLocation;
}
