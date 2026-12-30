// Functions of game/ai/PassengerInteraction in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "MagicTarget.h"
#include "ActorValueOwner.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "NiObject.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "shared/SyncQueueObj.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/HandleManager.h"
#include "NiAVObject.h"
#include "BSTEventSink.h"
#include "BSFixedString.h"
#include "shared/Visitor.h"
#include "types/bhkCharacterController.h"
#include "types/BGSKeyword.h"
#include "types/NiNode.h"
#include "types/TaskQueueInterface.h"
#include "types/bhkNPCollisionObject.h"

// @f4 0x1409c5600  game/ai/PassengerInteraction.cpp:629
namespace ns_PassengerInteraction_InitHavok {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};




// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// src: PC_PDB_2019 (CFilter: a collision filter; the system group is its high 16 bits)
class CFilter
{
public:
    CFilter() {}
    unsigned short GetSystemGroup() const { return reinterpret_cast<const unsigned short*>(&uiFilter)[1]; }

    unsigned int uiFilter;
};


// src: PC_PDB_2019 (Actor: its BSHandleRefObject at 0x20; slot 140 gives its 3D)
class Actor
{
public:
    virtual ~Actor();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15();
    virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17();
    virtual void unresolved_vfunc_18();
    virtual void unresolved_vfunc_19();
    virtual void unresolved_vfunc_20();
    virtual void unresolved_vfunc_21();
    virtual void unresolved_vfunc_22();
    virtual void unresolved_vfunc_23();
    virtual void unresolved_vfunc_24();
    virtual void unresolved_vfunc_25();
    virtual void unresolved_vfunc_26();
    virtual void unresolved_vfunc_27();
    virtual void unresolved_vfunc_28();
    virtual void unresolved_vfunc_29();
    virtual void unresolved_vfunc_30();
    virtual void unresolved_vfunc_31();
    virtual void unresolved_vfunc_32();
    virtual void unresolved_vfunc_33();
    virtual void unresolved_vfunc_34();
    virtual void unresolved_vfunc_35();
    virtual void unresolved_vfunc_36();
    virtual void unresolved_vfunc_37();
    virtual void unresolved_vfunc_38();
    virtual void unresolved_vfunc_39();
    virtual void unresolved_vfunc_40();
    virtual void unresolved_vfunc_41();
    virtual void unresolved_vfunc_42();
    virtual void unresolved_vfunc_43();
    virtual void unresolved_vfunc_44();
    virtual void unresolved_vfunc_45();
    virtual void unresolved_vfunc_46();
    virtual void unresolved_vfunc_47();
    virtual void unresolved_vfunc_48();
    virtual void unresolved_vfunc_49();
    virtual void unresolved_vfunc_50();
    virtual void unresolved_vfunc_51();
    virtual void unresolved_vfunc_52();
    virtual void unresolved_vfunc_53();
    virtual void unresolved_vfunc_54();
    virtual void unresolved_vfunc_55();
    virtual void unresolved_vfunc_56();
    virtual void unresolved_vfunc_57();
    virtual void unresolved_vfunc_58();
    virtual void unresolved_vfunc_59();
    virtual void unresolved_vfunc_60();
    virtual void unresolved_vfunc_61();
    virtual void unresolved_vfunc_62();
    virtual void unresolved_vfunc_63();
    virtual void unresolved_vfunc_64();
    virtual void unresolved_vfunc_65();
    virtual void unresolved_vfunc_66();
    virtual void unresolved_vfunc_67();
    virtual void unresolved_vfunc_68();
    virtual void unresolved_vfunc_69();
    virtual void unresolved_vfunc_70();
    virtual void unresolved_vfunc_71();
    virtual void unresolved_vfunc_72();
    virtual void unresolved_vfunc_73();
    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void unresolved_vfunc_80();
    virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86();
    virtual void unresolved_vfunc_87();
    virtual void unresolved_vfunc_88();
    virtual void unresolved_vfunc_89();
    virtual void unresolved_vfunc_90();
    virtual void unresolved_vfunc_91();
    virtual void unresolved_vfunc_92();
    virtual void unresolved_vfunc_93();
    virtual void unresolved_vfunc_94();
    virtual void unresolved_vfunc_95();
    virtual void unresolved_vfunc_96();
    virtual void unresolved_vfunc_97();
    virtual void unresolved_vfunc_98();
    virtual void unresolved_vfunc_99();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual void unresolved_vfunc_117();
    virtual void unresolved_vfunc_118();
    virtual void unresolved_vfunc_119();
    virtual void unresolved_vfunc_120();
    virtual void unresolved_vfunc_121();
    virtual void unresolved_vfunc_122();
    virtual void unresolved_vfunc_123();
    virtual void unresolved_vfunc_124();
    virtual void unresolved_vfunc_125();
    virtual void unresolved_vfunc_126();
    virtual void unresolved_vfunc_127();
    virtual void unresolved_vfunc_128();
    virtual void unresolved_vfunc_129();
    virtual void unresolved_vfunc_130();
    virtual void unresolved_vfunc_131();
    virtual void unresolved_vfunc_132();
    virtual void unresolved_vfunc_133();
    virtual void unresolved_vfunc_134();
    virtual void unresolved_vfunc_135();
    virtual void unresolved_vfunc_136();
    virtual void unresolved_vfunc_137();
    virtual void unresolved_vfunc_138();
    virtual void unresolved_vfunc_139();
    virtual NiAVObject* Get3D() const;   // slot 140 (+0x460)

    CFilter GetCollisionFilter() const throw();
    bhkCharacterController* GetCharController() const throw();
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20 - 8];
    BSHandleRefObject kHandleRefObject;   // 0x20
};

enum COL_LAYER
{
    COL_LAYER_PASSENGER = 0x21,
};

// src: PC_PDB_2019 (TaskQueueInterface::QueueHavokCollisionLayerGroupChange)
class TaskQueueInterface
{
public:
    void QueueHavokCollisionLayerGroupChange(NiAVObject* apObject, COL_LAYER aeLayer, unsigned int auiGroup) throw();
};

extern TaskQueueInterface* TaskQueueInterface_pInstance;   // the task queue interface

// src: PC_PDB_2019 (RefrInteraction: the actor's handle at 0x10)
class RefrInteraction
{
public:
    virtual ~RefrInteraction();

    bool GetTargetAsActor(NiPointer<Actor>& arspTarget) const throw();

    char cInteractionData[0x10 - 8];
    BSPointerHandle<Actor> hActor;   // 0x10
};


// src: PC_PDB_2019 (PassengerInteraction, 40 bytes: pSeatKeyword at 0x20)
class PassengerInteraction : public RefrInteraction
{
public:
    virtual void InitHavok();

    char cInteractionData2[0x20 - 0x14];
    const BGSKeyword* pSeatKeyword;   // 0x20
};

// Moves the passenger's 3D into the passenger collision layer of its mount's group and stops its character simulation.
// src: PC_PDB_2019 0x1409c5600
void PassengerInteraction::InitHavok()
{
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spactor);
    if (spactor)
    {
        NiPointer<Actor> spmount;
        NiAVObject* p3D = spactor->Get3D();
        if (GetTargetAsActor(spmount))
        {
            const unsigned int uiGroup = spmount->GetCollisionFilter().GetSystemGroup();
            if (uiGroup)
                TaskQueueInterface_pInstance->QueueHavokCollisionLayerGroupChange(p3D, COL_LAYER_PASSENGER, uiGroup);
        }
        bhkCharacterController* pController = spactor->GetCharController();
        if (pController)
            pController->SetNoSim(true);
    }
}
}   // namespace ns_PassengerInteraction_InitHavok

// @f4 0x1409c5b30  game/ai/PassengerInteraction.cpp:281
namespace ns_PassengerInteraction_BeginInteractionImpl {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    volatile long uiRefCount;
    void DecRefCount() {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <class T> class NiPointer {
public:
    NiPointer() : pObject(0) {}
    ~NiPointer() {
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject) {
        T* pOld = pObject;
        if (pOld != apObject) {
            if (apObject)
                apObject->IncRefCount();
            pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
    T* pObject;
};


class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

class Actor : public TESObjectREFR {
public:
    void SetMountDismount(bool abFlag);
};

extern Actor* TESObjectREFR_pPlayerRefr;

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle {};

struct HandleEntry {
    uint32_t iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.uiHandle;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (static_cast<unsigned int>(spSmartPointerOut.pObject->uiRefCount) >> 11) != iIndex) {
            aHandle.uiHandle = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.pObject != 0;
}

namespace TESObjectREFR_Events {
    void SendOnPlayerEnterVertibird(const NiPointer<TESObjectREFR>& ahRef);
}

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    explicit BSTSmartPointer(T* apObject) : pObject(apObject) {
        if (pObject)
            pObject->IncRef();
    }
    ~BSTSmartPointer() {
        T* pold = pObject;
        if (pold && pold->DecRef() == 0)
            delete pold;
    }
    T* pObject;
};

class TESActionData {
public:
    virtual ~TESActionData();
    virtual void* GetSourceActorState() const;
    virtual void ReleaseRefs();
    virtual void* GetSourceBehaviorGraph() const;
    virtual TESActionData* Clone() const;
    virtual bool Process();
};

class SyncQueueObj {
public:
    enum SYNC_STATUS { SYNC_DONE = 0, SYNC_WAITING = 1, SYNC_FAILED = 2 };
    virtual ~SyncQueueObj();
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    long DecRef() { return _InterlockedDecrement(&uiRefCount); }
    volatile long uiRefCount;
protected:
    virtual SYNC_STATUS BeginInteractionImpl(TESActionData& arActionData, bool abInstant);
};

class ProcessLists {
public:
    void AddToSyncQueue(const BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>& arspQueueObj);
};
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;

enum INTERACTION_EXIT { INTERACTION_EXIT_0, INTERACTION_EXIT_1, INTERACTION_EXIT_CANCEL };

class RefrInteraction : public SyncQueueObj {
public:
    bool GetTargetAsActor(NiPointer<Actor>& arspActor) const;
    static bool EndInteraction(const BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>& arspInteraction, INTERACTION_EXIT aeExitType);

    BSPointerHandle<Actor> hActor;
    BSPointerHandle<TESObjectREFR> hTarget;
    uint32_t uiPad18;
    uint32_t uiPad1C;

protected:
    bool GetTargetHas3D() const;
};

class PassengerInteraction : public RefrInteraction {
protected:
    virtual SYNC_STATUS BeginInteractionImpl(TESActionData& arActionData, bool abInstant);

private:
    void BeginMountState();

    const BGSKeyword* pSeatKeyword;
};

// src: PC_PDB_2019 0x1409c5b30
SyncQueueObj::SYNC_STATUS PassengerInteraction::BeginInteractionImpl(TESActionData& arActionData, bool abInstant)
{
    SYNC_STATUS eStatus = SYNC_FAILED;
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spactor);
    NiPointer<Actor> spmount;
    if (spactor) {
        if (GetTargetAsActor(spmount)) {
            if (spactor == TESObjectREFR_pPlayerRefr) {
                NiPointer<TESObjectREFR> sptarget;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
                TESObjectREFR_Events::SendOnPlayerEnterVertibird(sptarget);
            }
            if (!abInstant && !arActionData.Process()) {
                EndInteraction(BSTSmartPointer<RefrInteraction>(this), INTERACTION_EXIT_CANCEL);
            } else {
                BeginMountState();
                if (!GetTargetHas3D()) {
                    BSTSingletonSDMBase_pinstanceS_ProcessLists->AddToSyncQueue(BSTSmartPointer<SyncQueueObj>(this));
                    eStatus = SYNC_WAITING;
                } else {
                    eStatus = SYNC_DONE;
                }
                if (abInstant) {
                    spactor->SetMountDismount(false);
                    spmount->SetMountDismount(false);
                }
            }
        }
    }
    return eStatus;
}
}   // namespace ns_PassengerInteraction_BeginInteractionImpl

// @f4 0x1409c5d10  game/ai/PassengerInteraction.cpp:331
namespace ns_PassengerInteraction_EndInteractionImpl {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    volatile long uiRefCount;
    void DecRefCount() {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <class T> class NiPointer {
public:
    NiPointer() : pObject(0) {}
    ~NiPointer() {
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject) {
        T* pOld = pObject;
        if (pOld != apObject) {
            if (apObject)
                apObject->IncRefCount();
            pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
    T* pObject;
};


class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

class AIProcess;
class MovementControllerNPC;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    T* pObject;
};

class Actor : public TESObjectREFR {
public:
    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;
    char actorData[0x300 - sizeof(TESObjectREFR)];
    AIProcess* pCurrentProcess;
};

extern Actor* TESObjectREFR_pPlayerRefr;

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle {};

struct HandleEntry {
    uint32_t iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.uiHandle;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (static_cast<unsigned int>(spSmartPointerOut.pObject->uiRefCount) >> 11) != iIndex) {
            aHandle.uiHandle = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.pObject != 0;
}

enum SIT_SLEEP_STATE { SIT_SLEEP_STATE_NORMAL = 0 };
class AIProcess {
public:
    void SetSitSleepState(Actor* apActor, SIT_SLEEP_STATE aeState);
};
class MovementControllerNPC {
public:
    void SetAIDriven();
};
class PlayerCamera {
public:
    void StopFurnitureMode(bool abOnFurnitureEnter);
};
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
class VertibirdMenu {
public:
    static void OnEndFastTravel();
};

class TESActionData {
public:
    virtual ~TESActionData();
    virtual void* GetSourceActorState() const;
    virtual void ReleaseRefs();
    virtual void* GetSourceBehaviorGraph() const;
    virtual TESActionData* Clone() const;
    virtual bool Process();
};

class RefrInteraction : public SyncQueueObj {
public:
    bool GetTargetAsActor(NiPointer<Actor>& arspActor) const;

    BSPointerHandle<Actor> hActor;
    BSPointerHandle<TESObjectREFR> hTarget;
    uint32_t uiPad18;
    uint32_t uiPad1C;

    virtual void QueuedSync();
    virtual void GetTargetActorHandle();
    virtual void QInteractMethod();
    virtual void CanInteractionTeleport();
    virtual void InitHavok();
    virtual void GetFurnMarkerIndex();
    virtual void AssignInteractionImpl();
    virtual void CanBeginInteractionImpl();
    virtual void SyncImpl();
    virtual void DesyncImpl();
    virtual void SaveGameImpl();
    virtual void LoadGameImpl();
    virtual void FinishLoadGameImpl();
    virtual void BeginInteractionFinalizeImpl();
    virtual void EndInteractionFinalizeImpl();
};

class PassengerInteraction : public RefrInteraction {
protected:
    virtual bool EndInteractionImpl(TESActionData& arActionData, bool abInstant);

    const BGSKeyword* pSeatKeyword;
};

// src: PC_PDB_2019 0x1409c5d10
bool PassengerInteraction::EndInteractionImpl(TESActionData& arActionData, bool abInstant)
{
    bool bResult = false;
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spactor);
    NiPointer<Actor> spmount;
    if (spactor) {
        if (GetTargetAsActor(spmount)) {
            if (spactor == TESObjectREFR_pPlayerRefr)
                VertibirdMenu::OnEndFastTravel();
            bResult = arActionData.Process();
            if (spmount->QMovementControllerNPC().pObject)
                spmount->QMovementControllerNPC().pObject->SetAIDriven();
            if (abInstant || !bResult) {
                if (spactor == TESObjectREFR_pPlayerRefr)
                    BSTSingletonSDMBase_pinstanceS_PlayerCamera->StopFurnitureMode(false);
                if (spactor->pCurrentProcess)
                    spactor->pCurrentProcess->SetSitSleepState(spactor, SIT_SLEEP_STATE_NORMAL);
                EndInteractionFinalizeImpl();
            }
        }
    }
    return bResult;
}
}   // namespace ns_PassengerInteraction_EndInteractionImpl

// @f4 0x1409c60c0  game/ai/PassengerInteraction.cpp:446
namespace ns_PassengerInteraction_QueuedSync {
struct BSTSmartPointerIntrusiveRefCount;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};


struct BSHandleEntry
{
    unsigned int uiHandleInfo;
    unsigned int pad04;
    BSHandleRefObject* pObject;
};

extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

struct LOADED_REF_DATA { uint8_t unk[0x20]; uint8_t flags; };

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint64_t unk30[0x18];
    LOADED_REF_DATA* pLoaded;
    uint64_t unkF8[3];
};


class ActorState
{
public:
    virtual ~ActorState();
    uint32_t uiFlags08;
    uint32_t uiFlags0C;
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    int GetProcessLevel();
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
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

bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const BSPointerHandle<Actor>& arHandle, NiPointer<Actor>& arSmartPointer)
{
    unsigned int uiHandle = arHandle.m_handle.m_handle;
    if (uiHandle != 0)
    {
        unsigned int uiIndex = uiHandle & 0x1fffff;
        unsigned int uiAge = uiHandle & 0x3e00000;
        BSHandleEntry* pEntry = &BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        BSHandleRefObject* pRef = pEntry->pObject;
        Actor* pObj = pRef ? static_cast<Actor*>(pRef) : 0;
        arSmartPointer = pObj;
        unsigned int uiInfo = pEntry->uiHandleInfo;
        if (((uiInfo >> 26) & 1) == 0 || (uiInfo & 0x3e00000) != uiAge || (arSmartPointer->m_uiRefCount >> 11) != uiIndex)
        {
            arSmartPointer = 0;
        }
    }
    else
    {
        arSmartPointer = 0;
    }
    return arSmartPointer != 0;
}

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRef();
    }
    ~BSTSmartPointer()
    {
        if (m_pObject)
            m_pObject->DecRef();
    }

    T* m_pObject;
};

enum INTERACTION_EXIT
{
    INTERACTION_EXIT_NORMAL = 0,
    INTERACTION_EXIT_QUICK = 1,
    INTERACTION_EXIT_INSTANT = 2
};

class SyncQueueObj
{
public:
    enum SYNC_STATUS
    {
        SYNC_DONE = 0,
        SYNC_WAIT = 1,
        SYNC_FAILED = 2
    };

    virtual void DeleteThis(unsigned int auiFlags);
    virtual SYNC_STATUS QueuedSync() = 0;

    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    void DecRef()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0)
            DeleteThis(1);
    }

    long uiRefCount;
};

class RefrInteraction : public SyncQueueObj
{
public:
    BSPointerHandle<Actor> GetActorHandle() const { return hActor; }
    bool GetTargetAsActor(NiPointer<Actor>& arspActor) const;
    static bool EndInteraction(const BSTSmartPointer<RefrInteraction>& arspInteraction, INTERACTION_EXIT aeExit);

    BSPointerHandle<Actor> hActor;
    BSPointerHandle<TESObjectREFR> hTargetRefr;
    bool bSynced;
};

class PassengerInteraction : public RefrInteraction
{
protected:
    virtual SYNC_STATUS QueuedSync();

private:
    SYNC_STATUS SyncWithMount(const NiPointer<Actor>& arspActor, const NiPointer<Actor>& arspMount);

public:
    const BGSKeyword* pSeatKeyword;
};


struct CFilter { uint16_t lo; uint16_t group; };
extern TaskQueueInterface* TaskQueueInterface_pInstance;
extern NiTransform NiTransform_IDENTITY;
void PassengerInteraction_SyncWithMount_qhc(TaskQueueInterface*, NiAVObject*, int, unsigned int);
BGSKeyword* PassengerInteraction_SyncWithMount_dsk(const TESObjectREFR&, const TESObjectREFR&);
NiNode* PassengerInteraction_SyncWithMount_gan(NiAVObject*, const BGSKeyword*);
bool PassengerInteraction_SyncWithMount_add(TESObjectREFR*, TESObjectREFR*, NiAVObject*, const NiTransform&, bool);
CFilter PassengerInteraction_SyncWithMount_gcf(const Actor*);
NiAVObject* PassengerInteraction_SyncWithMount_g3d(Actor*);
NiAVObject* PassengerInteraction_SyncWithMount_g3df(Actor*, bool);

SyncQueueObj::SYNC_STATUS PassengerInteraction_SyncWithMount(PassengerInteraction* self, const NiPointer<Actor>& arspActor, const NiPointer<Actor>& arspMount)
{
    if (!arspActor.m_pObject || !arspMount.m_pObject)
        return SyncQueueObj::SYNC_FAILED;
    NiAVObject* pMount3D = PassengerInteraction_SyncWithMount_g3d(arspMount.m_pObject);
    NiAVObject* pActor3D = PassengerInteraction_SyncWithMount_g3df(arspActor.m_pObject, false);
    if (!pMount3D || !pActor3D)
        return SyncQueueObj::SYNC_WAIT;
    CFilter filter = PassengerInteraction_SyncWithMount_gcf(arspMount.m_pObject);
    if (filter.group != 0)
    {
        LOADED_REF_DATA* pLoaded = arspActor.m_pObject->pLoaded;
        if (pLoaded && (pLoaded->flags & 1))
        {
            PassengerInteraction_SyncWithMount_qhc(TaskQueueInterface_pInstance, pActor3D, 0x21, filter.group);
        }
    }
    if (!self->pSeatKeyword)
    {
        BGSKeyword* pKw = PassengerInteraction_SyncWithMount_dsk(*arspActor.m_pObject, *arspMount.m_pObject);
        if (pKw)
            self->pSeatKeyword = pKw;
    }
    NiAVObject* pAttach = PassengerInteraction_SyncWithMount_gan(pMount3D, self->pSeatKeyword);
    if (!pAttach)
        pAttach = pMount3D;
    if (PassengerInteraction_SyncWithMount_add(arspActor.m_pObject, arspMount.m_pObject, pAttach, NiTransform_IDENTITY, false))
    {
        self->bSynced = true;
        return SyncQueueObj::SYNC_DONE;
    }
    return SyncQueueObj::SYNC_FAILED;
}

// src: PC_PDB_2019 0x1409c60c0
SyncQueueObj::SYNC_STATUS PassengerInteraction::QueuedSync()
{
    SYNC_STATUS eStatus = SYNC_FAILED;
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(GetActorHandle(), spactor);
    NiPointer<Actor> spmount;
    if (spactor)
    {
        if (spactor->GetProcessLevel() <= 1 && GetTargetAsActor(spmount))
        {
            if ((spactor->uiFlags0C & 0xc0000) != 0x80000)
                EndInteraction(BSTSmartPointer<RefrInteraction>(this), INTERACTION_EXIT_INSTANT);
            else
                eStatus = PassengerInteraction_SyncWithMount(this, spactor, spmount);
        }
    }
    return eStatus;
}
}   // namespace ns_PassengerInteraction_QueuedSync

// @f4 0x1409c61e0  game/ai/PassengerInteraction.cpp:584
namespace ns_PassengerInteraction_FinishLoadGameImpl {
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    volatile long uiRefCount;
    void DecRefCount() {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <class T> class NiPointer {
public:
    NiPointer() : pObject(0) {}
    ~NiPointer() {
        if (pObject)
            pObject->DecRefCount();
    }
    void Set(T* apObject) {
        T* pold = pObject;
        if (pold != apObject) {
            if (apObject)
                apObject->IncRefCount();
            pObject = apObject;
            if (pold)
                pold->DecRefCount();
        }
    }
    T* get() const { return pObject; }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
    T& operator*() const { return *pObject; }
    T* pObject;
};

class CFilter {
public:
    CFilter() {}
    unsigned short GetSystemGroup() const { return static_cast<unsigned short>(uiFilter >> 16); }
    uint32_t uiFilter;
};

class ExtraDataList;

class TESFileArray;

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char refData[0xd0];
    ExtraDataList* extraList;
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
};

class Actor : public TESObjectREFR {
public:
    CFilter GetCollisionFilter() const;
    bhkCharacterController* GetCharController() const;
};

struct ActorVirtuals {
    void* slots[139];
    NiAVObject* (*Get3D)(const Actor*, bool);
};
static inline NiAVObject* Get3D(const Actor* apActor, bool abFirstPerson) {
    return (*reinterpret_cast<ActorVirtuals* const*>(apActor))->Get3D(apActor, abFirstPerson);
}

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle {};

struct HandleEntry {
    uint32_t state;
    BSHandleRefObject* object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        unsigned value = aHandle.uiHandle;
        if (!value) {
            spSmartPointerOut.Set(0);
        } else {
            unsigned index = value & 0x1fffff;
            HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
            spSmartPointerOut.Set(static_cast<T*>(entry.object));
            if (!(entry.state & 0x4000000) || ((entry.state ^ value) & 0x3e00000) != 0 ||
                (static_cast<unsigned>(spSmartPointerOut.get()->uiRefCount) >> 11) != index) {
                aHandle.uiHandle = 0;
                spSmartPointerOut.Set(0);
            }
        }
        return spSmartPointerOut.get() != 0;
    }
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    explicit BSTSmartPointer(T* apObject) : pObject(apObject) {
        if (pObject)
            pObject->IncRef();
    }
    ~BSTSmartPointer() {
        T* pold = pObject;
        if (pold && pold->DecRef() == 0)
            delete pold;
    }
    T* pObject;
};

class RefrInteraction;
class ExtraDataList {
public:
    void AddInteraction(const BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>& arspInteraction);
};

class RefrInteraction {
public:
    virtual ~RefrInteraction();
    bool GetTargetAsActor(NiPointer<Actor>& arspActor) const;
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    long DecRef() { return _InterlockedDecrement(&uiRefCount); }

    volatile long uiRefCount;
    uint32_t uiPad0C;
    BSPointerHandle<Actor> hActor;
    BSPointerHandle<TESObjectREFR> hTarget;
    uint32_t uiPad18;
    uint32_t uiPad1C;

protected:
    virtual void FinishLoadGameImpl();
};

class PassengerInteraction : public RefrInteraction {
public:
    static BGSKeyword* DetermineSeatKeyword(const TESObjectREFR& arRider, const TESObjectREFR& arMount);

protected:
    virtual void FinishLoadGameImpl();

    const BGSKeyword* pSeatKeyword;
};

class hknpBSWorld;
enum COL_LAYER { COL_LAYER_PASSENGER = 0x21 };
namespace bhkUtilFunctions {
    bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject* apObject);
    void SetLayerAndGroup(NiAVObject* apObject, COL_LAYER aeLayer, unsigned int aiGroup);
}
extern hknpBSWorld* bhkNPCollisionObject_GetWorld(const bhkNPCollisionObject* self);
extern void hknpBSWorld_markForWrite(const hknpBSWorld* self);
extern void hknpBSWorld_unmarkForRead(const hknpBSWorld* self);
extern void hknpBSWorld_unmarkForWrite(const hknpBSWorld* self);

struct WorldLock {
    enum Mode { Read, Write, None };
    hknpBSWorld* pWorld;
    Mode eMode;
    WorldLock(hknpBSWorld* apWorld) : eMode(Write) {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            pWorld = apWorld;
            if (pWorld)
                hknpBSWorld_markForWrite(pWorld);
        } else {
            eMode = None;
            pWorld = 0;
        }
    }
    ~WorldLock() {
        if (pWorld) {
            if (eMode == Read)
                hknpBSWorld_unmarkForRead(pWorld);
            else
                hknpBSWorld_unmarkForWrite(pWorld);
        }
    }
};

// src: PC_PDB_2019 0x1409c61e0
void PassengerInteraction::FinishLoadGameImpl()
{
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spactor);
    if (spactor) {
        NiPointer<Actor> spmount;
        unsigned int uiGroup = 0;
        if (GetTargetAsActor(spmount)) {
            uiGroup = spmount->GetCollisionFilter().GetSystemGroup();
            spmount->extraList->AddInteraction(BSTSmartPointer<RefrInteraction>(this));
        }
        NiAVObject* p3D = Get3D(spactor, false);
        if (p3D && uiGroup) {
            bhkNPCollisionObject* pcollision = bhkUtilFunctions::FindFirstCollisionObject(p3D);
            WorldLock lock(pcollision ? bhkNPCollisionObject_GetWorld(pcollision) : 0);
            bhkUtilFunctions::SetLayerAndGroup(p3D, COL_LAYER_PASSENGER, uiGroup);
        }
        bhkCharacterController* pcontroller = spactor->GetCharController();
        if (pcontroller)
            pcontroller->SetNoSim(true);
        if (spmount) {
            BGSKeyword* pkeyword = DetermineSeatKeyword(*spactor, *spmount);
            if (pkeyword)
                pSeatKeyword = pkeyword;
        }
    }
}
}   // namespace ns_PassengerInteraction_FinishLoadGameImpl

// @f4 0x1409c65f0  game/ai/PassengerInteraction.cpp:546
namespace ns_PassengerInteraction_EndMountState {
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

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
private:
    T* m_pObject;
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
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};


template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};



class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
struct OBJ_REFR
{
    NiPoint3A rotation;                    // +00 guess
    NiPoint3A position;                 // +10 guess
};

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
    void SetLocationOnReference(const NiPoint3&);
    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
};

class bhkCharacterController;
class Actor : public TESObjectREFR {
public:
    bhkCharacterController* GetCharController() const;
    void SetMountDismount(bool);
};
class HandleManager;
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

class NiNode;
class NiTimeController;
class NiExtraDataContainer;
struct BSStringPool { struct Entry; };
class NiObjectNET : public NiObject {
public:
    BSFixedString name;   // field names inferred
    NiPointer<NiTimeController> controllers;
    NiExtraDataContainer* extraData;
};

class __declspec(align(16)) NiPoint4 { public: float x, y, z, w; };
class NiAVObject : public NiObjectNET {
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};

namespace BGSBodyPartDefs { enum LIMB_ENUM { Limb0 }; }
namespace ActorUtils {
NiAVObject* GetBodyPart3D(const Actor&, const BGSBodyPartDefs::LIMB_ENUM&, bool, bool);
}

class TaskQueueInterface {
public:
    void QueueActorMoveCharController(Actor* __restrict, bool);
};
extern TaskQueueInterface* TaskQueueInterface_pInstance;

class SyncQueueObj {
public:
    virtual ~SyncQueueObj();
    long uiRefCount;
};
class RefrInteraction : public SyncQueueObj {
public:
    bool GetTargetAsActor(NiPointer<Actor>&) const;
    static void ClearAllInteractions(TESObjectREFR&);
    BSPointerHandle<Actor> hActor;   // name inferred from handle lookup
};
class PassengerInteraction : public RefrInteraction {
    void EndMountState();
};

// src: PC_PDB_2019 0x1409c65f0
void PassengerInteraction::EndMountState()
{
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spactor);
    if (spactor) {
        if (spactor->GetCharController()) {
            NiAVObject* bodyPart = ActorUtils::GetBodyPart3D(*spactor, BGSBodyPartDefs::Limb0, false, false);
            NiPoint3 pos = spactor->data.position;
            const NiPoint3& location = bodyPart ? bodyPart->m_kWorld.m_Translate : pos;
            pos.x = location.x;
            pos.y = location.y;
            spactor->SetLocationOnReference(pos);
            TaskQueueInterface_pInstance->QueueActorMoveCharController(spactor, true);
        }
        NiPointer<Actor> spmount;
        if (GetTargetAsActor(spmount)) {
            spactor->SetMountDismount(false);
            spmount->SetMountDismount(false);
        }
        ClearAllInteractions(*spactor);
    }
}
}   // namespace ns_PassengerInteraction_EndMountState

// @f4 0x1409c6870  game/ai/PassengerInteraction.cpp:107
namespace ns_PassengerInteraction_lambda_1f95e83f_operator_call {



class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    void* pData;
};

namespace BSConnectPoint {
NiNode* FindOrCreateNode(NiNode* apParent, const BSFixedString& arName, const char* apPrefix, NiNode* apSource,
                         void (*apCallback)(NiAVObject*, NiNode*));
}

// The object whose attach node name is used (vtable slot 58).
class BGSKeyword {
public:
    virtual void Slot00(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent();
    virtual void InitComponent(); virtual void Slot05(); virtual void Slot06(); virtual void InitializeData();
    virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit();
    virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast();
    virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown();
    virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker();
    virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject();
    virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound();
    virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject();
    virtual void IsMagicItem(); virtual void IsWater(); virtual void Slot50(); virtual void Slot51();
    virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup();
    virtual void CreateGroupData(); virtual void GetFormEditorIDLength();
    virtual const char* GetNodeName();
};

// The captureless callback lambda passed to FindOrCreateNode.
void PassengerInteraction_lambda_0511b069_helper_func_cdecl(NiAVObject* apObject, NiNode* apNode);

namespace BSVisit { enum BSVisitControl { kContinue = 0, kStop = 1 }; }

// Closure of the lambda in PassengerInteraction.cpp (all captures by reference): a node visitor that creates the
// passenger attach node under the first node it is given and stops.
struct PassengerAttachLambda {
    BSVisit::BSVisitControl PassengerInteraction_lambda_1f95e83f_operator_call(NiNode* apNode) const;

    NiNode*& rpResult;
    BGSKeyword*& rpSource;
    NiAVObject*& rpAttach;
};

// src: PC_PDB_2019 0x1409c6870
BSVisit::BSVisitControl PassengerAttachLambda::PassengerInteraction_lambda_1f95e83f_operator_call(NiNode* apNode) const
{
    BSVisit::BSVisitControl eResult = BSVisit::kContinue;
    if (apNode) {
        NiNode* pAttach = rpAttach ? rpAttach->IsNode() : 0;
        rpResult = BSConnectPoint::FindOrCreateNode(apNode, BSFixedString(rpSource->GetNodeName()), 0, pAttach, PassengerInteraction_lambda_0511b069_helper_func_cdecl);
        if (rpResult)
            eResult = BSVisit::kStop;
    }
    return eResult;
}
}   // namespace ns_PassengerInteraction_lambda_1f95e83f_operator_call

// @f4 0x1409c7760  game/ai/PassengerInteraction.h:46
namespace ns_PassengerInteraction_ForEachPassengerInteraction_lambda_e11a9f20 {
// PassengerInteraction_ForEachPassengerInteraction_lambda_e11a9f20: looks up the entry with key 0xa9 in the table at +0x8 of the container at +0x100 (BaseExtraList_GetExtraData,
// under the container's read lock) and, when there is one, has the entry's part at +0x18 (BSTArray_ForEach_lambda_6b1d99af) pass its
// elements to the given visitor through a small forwarder, under the global spin lock ExtraInteraction_Lock. Lock scopes
// after CommonLibF4 BSLock.h (BSAutoReadLock, BSAutoLock) over include/BSSpinLock.h; the owner, container and entry
// are private stand-ins named by offset.

void BSSpinLock_Lock(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock& lock) : lock(&lock)
    {
        BSSpinLock_Lock(this->lock, 0);
    }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};


void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);  // BSReadWriteLock::LockForRead (src: F4SE 0.6.23 GameTypes.h)
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);  // BSReadWriteLock::UnlockRead (src: F4SE 0.6.23 GameTypes.h)

// src: CommonLibF4 BSLock.h (BSAutoReadLock: takes the read lock, releases it when the scope ends)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock)
    {
        BSReadWriteLock_LockForRead(lock);
    }

    ~BSAutoReadLock()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }

private:
    BSReadWriteLock* lock;
};

extern BSSpinLock ExtraInteraction_Lock;


// Passes each element on to the visitor it holds.
struct VisitorForwarder
{
    const Visitor& visitor;
};

struct EntryPart
{
    uint32_t BSTArray_ForEach_lambda_6b1d99af(const VisitorForwarder& forwarder);
};

struct Entry
{
    uint8_t unknown000[0x18];
    EntryPart unknown018;
};

struct BaseExtraList
{
    Entry* BaseExtraList_GetExtraData(uint8_t key);
};

struct ExtraDataList
{
    uint8_t unknown000[0x8];
    BaseExtraList ExtraData;
    uint8_t unknown009[0x17];
    BSReadWriteLock unknown020;
};

class TESObjectREFR
{
public:
    void PassengerInteraction_ForEachPassengerInteraction_lambda_e11a9f20(const Visitor& visitor);

    uint8_t unknown000[0x100];
    ExtraDataList* spExtraList;
};

void TESObjectREFR::PassengerInteraction_ForEachPassengerInteraction_lambda_e11a9f20(const Visitor& arFunctor)
{
    ExtraDataList* container = spExtraList;
    Entry* entry;
    {
        BSAutoReadLock lock(&container->unknown020);
        entry = container->ExtraData.BaseExtraList_GetExtraData(0xa9);
    }
    if (entry)
    {
        VisitorForwarder forwarder = { arFunctor };
        AutoLock guard(ExtraInteraction_Lock);
        entry->unknown018.BSTArray_ForEach_lambda_6b1d99af(forwarder);
    }
}
}   // namespace ns_PassengerInteraction_ForEachPassengerInteraction_lambda_e11a9f20
