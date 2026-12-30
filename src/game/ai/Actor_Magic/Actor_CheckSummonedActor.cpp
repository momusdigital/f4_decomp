// Source: disassembly of 0x140e15360 + pdb_class ActiveEffectList; shared headers TESObjectREFR.h, MagicTarget.h, Actor.h,
// BSTArray_inst.h, BSPointerHandle.h; MagicTarget vftable slot 7 read from the exe (Actor::GetActiveEffectList 0x140e14d10).
#include "f4_common.h"
#include "TESObjectREFR.h"
#include "ActorState.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "IPostAnimationChannelUpdateFunctor.h"
#include "BSTArray_inst.h"
#include "BSTSmartPointer_ActiveEffect_BSTSmartPointerIntrusiveRefCount.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "shared/BSTArrayIterator.h"

class AIProcess;
class Actor;
class EffectSetting
{
public:
    virtual ~EffectSetting();

    uint64_t uiUnk08;   // 0x8
    uint64_t uiUnk10;   // 0x10
    uint64_t uiUnk18;   // 0x18
    uint64_t uiUnk20;   // 0x20
    uint64_t uiUnk28;   // 0x28
    uint64_t uiUnk30;   // 0x30
    uint64_t uiUnk38;   // 0x38
    uint64_t uiUnk40;   // 0x40
    uint64_t uiUnk48;   // 0x48
    uint64_t uiUnk50;   // 0x50
    uint64_t uiUnk58;   // 0x58
    uint64_t uiUnk60;   // 0x60
    uint64_t uiUnk68;   // 0x68
    uint64_t uiUnk70;   // 0x70
    uint64_t uiUnk78;   // 0x78
    uint64_t uiUnk80;   // 0x80
    uint64_t uiUnk88;   // 0x88
    uint64_t uiUnk90;   // 0x90
    uint64_t uiUnk98;   // 0x98
    uint64_t uiUnkA0;   // 0xa0
    uint64_t uiUnkA8;   // 0xa8
    uint64_t uiUnkB0;   // 0xb0
    uint64_t uiUnkB8;   // 0xb8
    uint64_t uiUnkC0;   // 0xc0
    uint64_t uiUnkC8;   // 0xc8
    unsigned int eArchetype;   // 0xd0 (EffectArchetypes::ArchetypeID)
};


namespace EffectArchetypes
{
    enum ArchetypeID { };
    ENUM_FORM_ID GetAssociatedFormType(ArchetypeID aeArchetype);
}

class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    EffectSetting* QEffectSetting() const;
    void Dispel(bool abForce);
};
class EffectItem;
class MagicItem;
class TESBoundObject;
struct ActorCPMEvent;
struct BSMovementDataChangedEvent;
struct BSSubGraphActivationUpdate;
class BSTransformDeltaEvent;
class MovementMessageUpdateRequestImmediate;
class bhkCharacterMoveFinishEvent;
class bhkCharacterStateChangeEvent;
class bhkNonSupportContactEvent;
class BGSLocation;
namespace PerkValueEvents {
    struct PerkEntryUpdatedEvent;
    struct PerkValueChangedEvent;
}

// Q5 debt: private copies of BSUntypedPointerHandle<21,5> / BSPointerHandle (BSPointerHandle.h is flag-only, layout only):
// iBits 0x0 as the header; the PDB lists 10 / 2 member functions (src: reasoned: default and copy constructors)
template<int V0, int V1> class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arRhs) : iBits(arRhs.iBits) {}
    unsigned int iBits;   // 0x0
};


typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle_t;

class SummonCreatureEffect : public ActiveEffect
{
public:
    uint64_t uiUnk08;   // 0x8
    uint64_t uiUnk10;   // 0x10
    uint64_t uiUnk18;   // 0x18
    uint64_t uiUnk20;   // 0x20
    uint64_t uiUnk28;   // 0x28
    uint64_t uiUnk30;   // 0x30
    uint64_t uiUnk38;   // 0x38
    uint64_t uiUnk40;   // 0x40
    uint64_t uiUnk48;   // 0x48
    uint64_t uiUnk50;   // 0x50
    uint64_t uiUnk58;   // 0x58
    uint64_t uiUnk60;   // 0x60
    uint64_t uiUnk68;   // 0x68
    uint64_t uiUnk70;   // 0x70
    uint64_t uiUnk78;   // 0x78
    uint64_t uiUnk80;   // 0x80
    uint64_t uiUnk88;   // 0x88
    uint64_t uiUnk90;   // 0x90
    uint64_t uiUnk98;   // 0x98
    uint64_t uiUnkA0;   // 0xa0
    uint64_t uiUnkA8;   // 0xa8
    ActorHandle_t hCommandedActor;   // 0xb0
};

namespace BSContainer
{
    // src: reasoned (the visitor's result is compared with 1 to go on)
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

// Smart pointer that holds one reference (NiRefObject style IncRefCount / DecRefCount)
template <class T> class NiPointer
{
public:
    NiPointer(T* pObject = 0) : m_pObject(pObject) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

// BSPointerHandleManager<>::HandleEntry (0x10)
struct HandleEntry {
    unsigned int iBits;            // 0x0
    unsigned int uiPad04;          // 0x4
    BSHandleRefObject* pObject;    // 0x8
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle_t& arHandle, NiPointer<Actor>& arSmartPointer);

template<class T, class M> class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer)
    {
        return BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(arHandle, arSmartPointer);
    }
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};

template<class T>
inline NiPointer<T> GetSmartPointerFromHandle(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle)
{
    NiPointer<T> spResult;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arHandle, spResult);
    return spResult;
}

extern ActorHandle_t BSUntypedPointerHandle_21_5_hNull;   // a handle global with no map name (the not-commanded value)

class AIProcess
{
public:
    ActorHandle_t GetCommandingActor() const;
};

// src: PC_PDB_2019 BSTArrayConstIterator<T> (pCurrent 0x0) / BSTArrayIterator<T> (bscore/bstarray.h:915/963)
template<class T> class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
    ~BSTArrayConstIterator() {}
    const T* pCurrent;
};


// src: PC_PDB_2019 ActiveEffectList (DataA 0x0, ucIterating 0x18)
class ActiveEffectList
{
public:
    BSTArray<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> DataA;
    unsigned char ucIterating;
};

// Q5 debt: private copy of MagicTarget (MagicTarget.h is flag-only): slots and fields as MagicTarget.h, slot 7 named
// from the exe (Actor's MagicTarget vftable slot 7 = Actor::GetActiveEffectList 0x140e14d10, PC_PDB_2019)
class MagicTarget
{
public:
    struct AddTargetData;
    struct SpellDispelData;
    virtual ~MagicTarget();
    virtual bool AddTarget(MagicTarget::AddTargetData& arData);
    virtual TESObjectREFR* GetTargetStatsObject();
    virtual bool MagicTargetIsActor();
    virtual void unresolved_vfunc_4();
    virtual void InvalidateCommandedActorEffect(ActiveEffect* __formal);
    virtual void unresolved_vfunc_6();
    virtual ActiveEffectList* GetActiveEffectList();

    template<class T>
    void ForEachActiveEffect(T& arVisitor)
    {
        ActiveEffectList* pList = GetActiveEffectList();
        if (pList) {
            ++pList->ucIterating;
            typedef BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> Elem_t;
            Elem_t* pFirst = 0;
            if (pList->DataA.size)
                pFirst = (Elem_t*)pList->DataA.data;
            BSTArrayIterator<Elem_t> it(pFirst);
            Elem_t* pLast;
            if (!pList->DataA.size)
                pLast = 0;
            else
                pLast = (Elem_t*)pList->DataA.data + pList->DataA.size;
            BSTArrayIterator<Elem_t> itEnd(pLast);
            for (; it != itEnd; ++it) {
                if (arVisitor(*it) != BSContainer::kContinue)
                    break;
            }
            --pList->ucIterating;
        }
    }

    MagicTarget::SpellDispelData* pPostUpdateDispelList;   // 0x8
    unsigned char ucFlags;   // 0x10
};

// Q5 debt: private copy of Actor (Actor.h has no member decls); bases and fields as Actor.h up to pCurrentProcess
class Actor : public TESObjectREFR, public MagicTarget, public ActorState, public BSTEventSink<BSMovementDataChangedEvent>, public BSTEventSink<BSTransformDeltaEvent>, public BSTEventSink<BSSubGraphActivationUpdate>, public BSTEventSink<bhkCharacterMoveFinishEvent>, public BSTEventSink<bhkNonSupportContactEvent>, public BSTEventSink<bhkCharacterStateChangeEvent>, public IPostAnimationChannelUpdateFunctor, public BSTEventSource<MovementMessageUpdateRequestImmediate>, public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, public BSTEventSource<ActorCPMEvent>
{
public:
    __declspec(align(4)) unsigned char m_uFlags[0x4];   // 0x2d0: NiTFlags<unsigned int,Actor> (as Actor.h)
    float fUpdateTargetTimer;   // 0x2d4
    NiPoint3 EditorLocCoord;   // 0x2d8
    NiPoint3 EditorLocRot;   // 0x2e4
    TESForm* pEditorLocForm;   // 0x2f0
    BGSLocation* pEditorLocation;   // 0x2f8
    AIProcess* pCurrentProcess;   // 0x300

    ActorHandle_t GetCommandingActor() const
    {
        return pCurrentProcess ? ActorHandle_t(pCurrentProcess->GetCommandingActor()) : ActorHandle_t(BSUntypedPointerHandle_21_5_hNull);
    }
    ActiveEffect* CheckSummonedActor(bool abDispel);
};

bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle_t& arHandle, NiPointer<Actor>& arSmartPointer)
{
    const unsigned int uiBits = arHandle.iBits;
    if (uiBits) {
        const unsigned int uiIndex = uiBits & 0x1FFFFF;
        const unsigned int uiAge = uiBits & 0x3E00000;
        HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arSmartPointer = static_cast<Actor*>(rEntry.pObject);
        if (!(rEntry.iBits & 0x4000000) || (rEntry.iBits & 0x3E00000) != uiAge
            || ((arSmartPointer.m_pObject)->m_uiRefCount >> 11) != uiIndex)
            arSmartPointer = 0;
    } else {
        arSmartPointer = 0;
    }
    return arSmartPointer != 0;
}

struct CheckSummonedActorEffect;
typedef BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> ActiveEffectPtr;

// `anonymous namespace'::CheckSummonedActorEffect::operator()
BSContainer::ForEachResult CheckSummonedActorEffect_operator_call(CheckSummonedActorEffect* apVisitor, const ActiveEffectPtr& arEffect);

struct CheckSummonedActorEffect
{
    CheckSummonedActorEffect(Actor* apActor, bool abDispel) : pFound(0), pActor(apActor), bDispel(abDispel) {}
    BSContainer::ForEachResult operator()(const ActiveEffectPtr& arEffect) { return CheckSummonedActorEffect_operator_call(this, arEffect); }
    ActiveEffect* pFound;   // src: reasoned (returned by CheckSummonedActor)
    Actor* pActor;          // src: reasoned (the summoner, this)
    bool bDispel;           // src: reasoned (abDispel)
};

BSContainer::ForEachResult CheckSummonedActorEffect_operator_call(CheckSummonedActorEffect* apVisitor, const ActiveEffectPtr& arEffect)
{
    if (arEffect.pPtr && EffectArchetypes::GetAssociatedFormType(static_cast<EffectArchetypes::ArchetypeID>(arEffect.pPtr->QEffectSetting()->eArchetype)) == NPC__ID) {
        ActorHandle_t hSummoned = arEffect.pPtr ? ActorHandle_t(static_cast<SummonCreatureEffect*>(arEffect.pPtr)->hCommandedActor) : ActorHandle_t(BSUntypedPointerHandle_21_5_hNull);
        NiPointer<Actor> spSummoned;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hSummoned, spSummoned);
        if (spSummoned == apVisitor->pActor) {
            if (apVisitor->bDispel)
                arEffect.pPtr->Dispel(true);
            apVisitor->pFound = arEffect.pPtr;
        }
    }
    return apVisitor->pFound ? BSContainer::kStop : BSContainer::kContinue;
}

// src: PC_PDB_2019 0x140e15360
ActiveEffect* Actor::CheckSummonedActor(bool abDispel)
{
    CheckSummonedActorEffect visitor(this, abDispel);
    {
        NiPointer<Actor> spcommander = GetSmartPointerFromHandle(GetCommandingActor());
        if (spcommander)
            spcommander->ForEachActiveEffect(visitor);
    }
    return visitor.pFound;
}
