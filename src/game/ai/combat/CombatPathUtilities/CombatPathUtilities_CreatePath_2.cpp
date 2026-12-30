// Source: disassembly of 0x1411f7cb0 (and of its callees 0x1411f7af0 and 0x14000ac90); PDB function facts; PDB class
// layouts of Actor, TESObjectREFR, BSTEventSource<T>, CombatPathDestinationRefs, CombatPathDestinationRef,
// CombatPathDestinationLocation, BGSWorldLocation, BSTTuple<..>, BSScrapArray<..>, CombatFlagsT<__int64>, AITimer;
// shared BSTArray.h / BSScrapArray.h / NiPoint3.h and the other shared headers below; RTTI vtables.
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "TESForm.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "OBJ_REFR.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "ActorState.h"
#include "IPostAnimationChannelUpdateFunctor.h"

class CombatPath;
class HandleManager;
class TESObjectCELL;
class BGSInventoryList;
class ExtraDataList;
struct LOADED_REF_DATA;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }
struct ActorCPMEvent;
struct BSMovementDataChangedEvent;
struct BSSubGraphActivationUpdate;
class BSTransformDeltaEvent;
class MovementMessageUpdateRequestImmediate;
class bhkCharacterMoveFinishEvent;
class bhkCharacterStateChangeEvent;
class bhkNonSupportContactEvent;
namespace PerkValueEvents {
    struct PerkEntryUpdatedEvent;
    struct PerkValueChangedEvent;
}
class CombatPathRequestStandard;
class CombatPathRequestFlight;
class CombatPathRequestMultiGoal;

// src: PC_PDB_2019 BSUntypedPointerHandle<21,5> (flag-only copy of BSUntypedPointerHandle_21_5.h, with its constructor)
template<int V0, int V1> class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    unsigned int iBits;   // 0x0
};

// src: PC_PDB_2019 BSPointerHandle<T,BSUntypedPointerHandle<21,5> > (flag-only copy of BSPointerHandle.h)
template<class T0, class T1> class BSPointerHandle : public T1
{
};

// src: PC_PDB_2019 MagicTarget (flag-only copy of MagicTarget.h: its layout)
class MagicTarget
{
public:
    struct SpellDispelData;
    virtual ~MagicTarget();
    MagicTarget::SpellDispelData* pPostUpdateDispelList;   // 0x8
    unsigned char ucFlags;   // 0x10
};

// src: PC_PDB_2019 bscore/bstarray.h:255 (flag-only copy of BSTArray_inst.h, with the members this function uses)
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019 (map) BSTArray<T,BSTArrayHeapAllocator>::BSTArray<T,BSScrapArrayAllocator>(const BSTArray<T,BSScrapArrayAllocator>&)
    template<class OtherT, class OtherAllocator> BSTArray(const BSTArray<OtherT, OtherAllocator>& arOther);
    // src: PC_PDB_2019 BSTArray::~BSTArray; body from the disassembly
    ~BSTArray() { if (this->QBuffer()) { Allocator::Deallocate(); size = 0; } }
    // src: reasoned (element access)
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

// src: PC_PDB_2019 BSScrapArray<T> (bscore/bsscraparray.h:89, 32 bytes)
template<class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PC_PDB_2019 BSTTuple<T1,T2>
template<class T1, class T2> struct BSTTuple
{
    T1 First;    // 0x0
    T2 Second;   // 0x4
};

// src: PC_PDB_2019 BSTEventSource<T> (flag-only copy of BSTEventSource.h)
template<class T> class BSTEventSource
{
public:
    BSSpinLock mLock;   // 0x0
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> pSinksA;   // 0x8
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> pPendingRegistersA;   // 0x20
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> pPendingUnregistersA;   // 0x38
    unsigned char cNotifying;   // 0x50
};

// src: PC_PDB_2019 TESObjectREFR (flag-only copy of TESObjectREFR.h)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;   // 0xb8
    OBJ_REFR data;   // 0xc0
    LOADED_REF_DATA* pLoadedData;   // 0xf0
    BGSInventoryList* pInventoryList;   // 0xf8
    BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount> spExtraList;   // 0x100
    unsigned short usRefScale;   // 0x108
    unsigned char eModelState;   // 0x10a
    bool bPredestroyed;   // 0x10b
};

// src: PC_PDB_2019 Actor (flag-only copy of Actor.h: its bases only)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState, public BSTEventSink<BSMovementDataChangedEvent>, public BSTEventSink<BSTransformDeltaEvent>, public BSTEventSink<BSSubGraphActivationUpdate>, public BSTEventSink<bhkCharacterMoveFinishEvent>, public BSTEventSink<bhkNonSupportContactEvent>, public BSTEventSink<bhkCharacterStateChangeEvent>, public IPostAnimationChannelUpdateFunctor, public BSTEventSource<MovementMessageUpdateRequestImmediate>, public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, public BSTEventSource<ActorCPMEvent>
{
};

// src: PC_PDB_2019 NiPointer<TESObjectREFR>
template<class T> class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(T* apObject)   // src: reasoned (holds the new object, lets go of the old)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* m_pObject;   // 0x0
};

// src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> > (only the entry is needed here)
template<class Handle> class BSPointerHandleManager
{
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry
    {
        unsigned int iHandleEntryBits;   // 0x0
        NiPointer<BSHandleRefObject> spPointer;   // 0x8
    };
};

// src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (static member); the symbol map has no name for it
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PC_PDB_2019 (map) BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer
template<class T, class M> class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<T>& aspOut);
};

// Points the smart pointer at the handle's object, or clears it when the handle is stale.
// src: PC_PDB_2019 0x14000ac90 (a header template in the real code, written here so its body is visible); Q14: with the body visible the found reference stays in a register
// @f4-second-body 0x14000ac90
template<class T, class M>
bool BSPointerHandleManagerInterface<T, M>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<T>& aspOut)
{
    const unsigned int iBits = ahHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;   // src: reasoned (21 bits of entry index)
        const unsigned int iAge = iBits & 0x3e00000;   // src: reasoned (5 bits of age)
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];   // src: reasoned (the handle's entry)
        aspOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (aspOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aspOut = 0;
        }
    } else {
        aspOut = 0;
    }
    return aspOut.m_pObject != 0;
}

// src: PC_PDB_2019 AITimer (flag-only copy of AITimer.h, with its constructor)
class AITimer
{
public:
    AITimer() : fStartTime(-3.402823466e+38f), fTargetTime(-3.402823466e+38f) {}
    float fStartTime;    // 0x0
    float fTargetTime;   // 0x4
};

// src: PC_PDB_2019 CombatFlagsT<__int64> (game/ai/combat/combatdefs.h:34)
template<class T> class CombatFlagsT
{
public:
    CombatFlagsT& SetFlag(int aiFlag) { Flags |= (T(1) << aiFlag); return *this; }   // src: reasoned (sets one flag bit)
    T Flags;   // 0x0
};

extern const NiPoint3 NiPoint3_ZERO;   // src: reasoned (the default world location point)
extern const float CombatPath_DEFAULT_RADIUS;      // src: reasoned (the default destination radius)

// src: PC_PDB_2019 BGSWorldLocation (shared/tesforms/world/bgsworldlocation.h:33, 24 bytes)
class BGSWorldLocation
{
public:
    BGSWorldLocation() : Point(NiPoint3_ZERO), pSpace(0) {}
    NiPoint3 Point;   // 0x0
    TESForm* pSpace;   // 0x10
};

// src: PC_PDB_2019 CombatPathDestination (game/ai/combat/combatpath.h:500)
class CombatPathDestination
{
};

// src: PC_PDB_2019 CombatPathDestinationLocation (game/ai/combat/combatpath.h:524, 32 bytes)
class CombatPathDestinationLocation : public CombatPathDestination
{
public:
    CombatPathDestinationLocation() : fRadius(CombatPath_DEFAULT_RADIUS) {}
    BGSWorldLocation Destination;   // 0x0
    float fRadius;   // 0x18
};

// src: PC_PDB_2019 CombatPathDestinationRef (56 bytes)
class CombatPathDestinationRef : public CombatPathDestinationLocation
{
public:
    CombatPathDestinationRef() {}
    CombatPathDestinationRef(TESObjectREFR* apRef, float afRadius);   // src: PC_PDB_2019 (map) 0x1411dd830
protected:
    virtual bool UpdateRef(CombatPath* apPath, TESObjectREFR& arRef);   // src: PC_PDB_2019 (map) CombatPathDestinationRef::UpdateRef
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;   // 0x28
    AITimer UpdateRefTimer;   // 0x2c
};

// src: PC_PDB_2019 CombatPathDestinationRefs (80 bytes)
class CombatPathDestinationRefs : public CombatPathDestinationRef
{
public:
    CombatPathDestinationRefs(const BSScrapArray<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, float> >& arReferenceArray) : ReferenceArray(arReferenceArray) {}   // src: PC_PDB_2019 (map) 0x14120dec0
protected:
    virtual bool UpdateRef(CombatPath* apPath, TESObjectREFR& arRef);
public:
    BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, float>, BSTArrayHeapAllocator> ReferenceArray;   // 0x38
};

// src: PC_PDB_2019 CombatPathUtilities (game/ai/combat/combatpathutilities.h:34)
class CombatPathUtilities
{
public:
    static CombatPath* CreatePath(Actor* apActor, TESObjectREFR* apRef, float afRadius, CombatFlagsT<__int64> aParameters);
    static CombatPath* CreatePath(Actor* apActor, const BSScrapArray<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, float> >& arReferenceArray, CombatFlagsT<__int64> aParameters);
protected:
    template<class R, class D> static CombatPath* CreateCombatPath(Actor* apActor, const D& arDestination, CombatFlagsT<__int64> aParameters);
};

// src: reasoned (the actor flies: fly state is neither none nor landed)
inline bool IsFlying(Actor* apActor)
{
    return apActor->nFlyState != 0 && apActor->nFlyState != 5;
}

// src: PC_PDB_2019 0x1411f7af0
// @f4-second-body 0x1411f7af0
inline CombatPath* CombatPathUtilities::CreatePath(Actor* apActor, TESObjectREFR* apRef, float afRadius, CombatFlagsT<__int64> aParameters)
{
    CombatPathDestinationRef Destination(apRef, afRadius);
    CombatPath* pPath;   // Q14: one result for both calls (the game's single join after them)
    if (IsFlying(apActor)) {
        pPath = CreateCombatPath<CombatPathRequestFlight>(apActor, Destination, aParameters);
    } else {
        pPath = CreateCombatPath<CombatPathRequestStandard>(apActor, Destination, aParameters);
    }
    return pPath;
}

// src: PC_PDB_2019 0x1411f7cb0
CombatPath* CombatPathUtilities::CreatePath(Actor* apActor, const BSScrapArray<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, float> >& arReferenceArray, CombatFlagsT<__int64> aParameters)
{
    CombatPath* pPath;   // Q14: one result for both branches (the game releases the reference, then moves the result, then restores)
    if (arReferenceArray.size == 1) {
        CombatFlagsT<__int64> Parameters = aParameters;
        const CombatFlagsT<__int64>& rParameters = Parameters.SetFlag(23);   // src: reasoned (single-goal flag bit); Q14: bound by const& so the flags get their own stack slot
        const BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, float>& rEntry = arReferenceArray[0];
        NiPointer<TESObjectREFR> spRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(rEntry.First, spRef);
        pPath = CreatePath(apActor, spRef.m_pObject, rEntry.Second, rParameters);
    } else {
        CombatPathDestinationRefs Destination(arReferenceArray);
        pPath = CreateCombatPath<CombatPathRequestMultiGoal>(apActor, Destination, aParameters);
    }
    return pPath;
}
