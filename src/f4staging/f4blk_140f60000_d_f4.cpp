// src/f4staging/f4blk_140f60000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include <intrin.h>
#include "Setting.h"

// @f4 0x140f6d030
namespace f4m_140f6d030 {
// Reference handles and smart pointers, with BSPointerHandleManagerInterface::GetSmartPointer's body visible as in the
// game's headers (its callers are compiled knowing it does not keep the pointer it fills).

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahHandle) : kHandle(ahHandle.kHandle) {}

    BSPointerHandle& operator=(const BSPointerHandle& ahHandle)
    {
        kHandle = ahHandle.kHandle;
        return *this;
    }

    bool operator==(const BSPointerHandle& ahHandle) const { return kHandle.uiHandle == ahHandle.kHandle.uiHandle; }

    Handle kHandle;
};

// NiRefObject's reference count with the handle index above its low ten bits: the object is deleted when they reach zero.
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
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

    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager
{
public:
    // One entry per handle index: the age (bits 21-25) and in-use flag (bit 26) of the handle using it, and the object.
    struct Entry
    {
        unsigned int uiBits;
        BSHandleRefObject* pObject;
    };
};

extern HandleManager::Entry DAT_1438cd030[]; // the handle table

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = DAT_1438cd030[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
            arspPointer = 0;
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

// The same, and a handle that no longer names its object is cleared.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = DAT_1438cd030[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
        {
            ahHandle.kHandle.uiHandle = 0;
            arspPointer = 0;
        }
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

class TESBoundObject;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    bool ActivateRef(TESObjectREFR* apActivator, TESBoundObject* apObjectToGet, int aiCount, bool abDefaultProcessingOnly,
                     bool abFromScript, bool abLooping);
};

// The reference a handle names, or none.
inline NiPointer<TESObjectREFR> GetReference(const BSPointerHandle<TESObjectREFR>& ahHandle)
{
    NiPointer<TESObjectREFR> spReference;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahHandle, spReference);
    return spReference;
}

extern BSPointerHandle<TESObjectREFR> DAT_1438cce04; // the null reference handle

class AIProcess
{
public:
    BSPointerHandle<TESObjectREFR> GetDoorActivated() const;
    void SetDoorActivated(BSPointerHandle<TESObjectREFR> ahDoor, bool abActivated);
    void SetPickNewIdle(bool abPick);
};

class Actor : public TESObjectREFR
{
public:
    // pCurrentProcess (offset 0x300) is not in the shared headers yet.
    AIProcess* QCurrentProcess() const { return *reinterpret_cast<AIProcess* const*>(reinterpret_cast<const char*>(this) + 0x300); }
};

class BSFixedString;

// Handles the animation event that ends an activation: the actor opens the door it was walking through.
class ActionActivateDoneHandler
{
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString&);
};

// src: PC_PDB_2019 0x140f6d030
bool ActionActivateDoneHandler::executeHandler(Actor& arActor, const BSFixedString&)
{
    if (arActor.QCurrentProcess())
    {
        NiPointer<TESObjectREFR> spdoor = GetReference(arActor.QCurrentProcess()->GetDoorActivated());
        arActor.QCurrentProcess()->SetDoorActivated(DAT_1438cce04, false);
        if (spdoor)
            spdoor->ActivateRef(&arActor, 0, 1, false, false, false);
        arActor.QCurrentProcess()->SetPickNewIdle(true);
    }
    return true;
}
}   // namespace f4m_140f6d030

// @f4 0x140f6d3c0
namespace f4m_140f6d3c0 {
class BSStringPool
{
public:
    struct Entry;
};

class NiAVObject;
class bhkWorld;
class AIProcessData;

// The collision filter word: layer in the low half, system group in the high half.
class CFilter
{
public:
    CFilter();
    unsigned int QSystemGroup() const { return uiFilter >> 16; }
    unsigned int uiFilter;
};

class bhkNPCollisionObject
{
public:
    CFilter GetCollisionFilterInfo() const;
};

class bhkCharacterController : public bhkNPCollisionObject
{
};

class BSAnimationGraphManager;

namespace RagdollSystemUtils
{
struct GetRagdollPhysicsWorldFunctor
{
    GetRagdollPhysicsWorldFunctor() : pWorld(0), pUnk08(0), bUnk10(false) {}
    bhkWorld* pWorld;
    void* pUnk08;
    bool bUnk10;
};

struct ResetRagdollFunctor
{
    ResetRagdollFunctor() : bUnk00(false) {}
    bool bUnk00;
};

struct HasRagdollFunctor
{
    HasRagdollFunctor() : bHasRagdoll(false) {}
    bool bHasRagdoll;
};
}

class BSAnimationGraphManager
{
public:
    virtual ~BSAnimationGraphManager();
    template <class Functor>
    void ForEachAnimationGraph(Functor& arFunctor);
    long iRefCount;
};

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer() { Release(pObject); }
    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }
    T* pObject;
};

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};

class AIProcess
{
public:
    void SetAllowDeathForce(bool abAllow);
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual void Unk_3B();
    virtual void Unk_3C();
    virtual void Unk_3D();
    virtual void Unk_3E();
    virtual void Unk_3F();
    virtual void Unk_40();
    virtual void Unk_41();
    virtual void Unk_42();
    virtual void Unk_43();
    virtual void Unk_44();
    virtual void Unk_45();
    virtual void Unk_46();
    virtual void Unk_47();
    virtual void Unk_48();
    virtual void Unk_49();
    virtual void Unk_4A();
    virtual void Unk_4B();
    virtual void Unk_4C();
    virtual void Unk_4D();
    virtual void Unk_4E();
    virtual void Unk_4F();
    virtual void Unk_50();
    virtual void Unk_51();
    virtual void Unk_52();
    virtual void Unk_53();
    virtual void Unk_54();
    virtual void Unk_55();
    virtual void Unk_56();
    virtual void Unk_57();
    virtual void Unk_58();
    virtual void Unk_59();
    virtual void Unk_5A();
    virtual void Unk_5B();
    virtual void Unk_5C();
    virtual void Unk_5D();
    virtual void Unk_5E();
    virtual void Unk_5F();
    virtual void Unk_60();
    virtual void Unk_61();
    virtual void Unk_62();
    virtual void Unk_63();
    virtual void Unk_64();
    virtual void Unk_65();
    virtual void Unk_66();
    virtual void Unk_67();
    virtual void Unk_68();
    virtual void Unk_69();
    virtual void Unk_6A();
    virtual void Unk_6B();
    virtual void Unk_6C();
    virtual void Unk_6D();
    virtual void Unk_6E();
    virtual void Unk_6F();
    virtual void Unk_70();
    virtual void Unk_71();
    virtual void Unk_72();
    virtual void Unk_73();
    virtual void Unk_74();
    virtual void Unk_75();
    virtual void Unk_76();
    virtual void Unk_77();
    virtual void Unk_78();
    virtual void Unk_79();
    virtual void Unk_7A();
    virtual void Unk_7B();
    virtual void Unk_7C();
    virtual void Unk_7D();
    virtual void Unk_7E();
    virtual void Unk_7F();
    virtual void Unk_80();
    virtual void Unk_81();
    virtual void Unk_82();
    virtual void Unk_83();
    virtual void Unk_84();
    virtual void Unk_85();
    virtual void Unk_86();
    virtual void Unk_87();
    virtual void Unk_88();
    virtual void Unk_89();
    virtual void Unk_8A();
    virtual void Unk_8B();
    virtual NiAVObject* Get3D() const;
    void* pSourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    long m_uiRefCount;
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& arEventName);
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl(bool abFlag);
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& arspManager) const;

    bool GetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager>& arspManager) const
    {
        return GetAnimationGraphManagerImpl(arspManager);
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder
{
public:
    char cUnk50[0x68];
    TESObjectCELL* pParentCell;     // +0xB8
};

class Actor : public TESObjectREFR
{
public:
    bhkCharacterController* GetCharController() const;
    bool QFlag08() const { return (uiFlags >> 8) & 1; }

    char cUnkC0[0x240];
    AIProcess* pCurrentProcess;     // +0x300
    char cUnk308[0x134];
    unsigned int uiFlags;           // +0x43C
};

enum BIPED_PART
{
};

class TaskQueueInterface
{
public:
    void QueueAddRagdollToWorld(Actor* apActor);
    void QueueHavokAdd(NiAVObject* __restrict apObject, bhkWorld* apWorld, unsigned int auiGroup, BIPED_PART aePart);
};

extern TaskQueueInterface* DAT_145ac64f0;

namespace TESHavokUtilities
{
bool NotifyReferenceOfDynamicMovement(const TESObjectREFR& arRef, bool abFlag);
}

template <class Actor, class Payload>
class IHandlerFunctor
{
public:
    virtual ~IHandlerFunctor();
    virtual bool executeHandler(Actor& arActor, const Payload& arPayload) = 0;
    long iRefCount;
};

class AddRagdollHandler : public IHandlerFunctor<Actor, BSFixedString>
{
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString& arPayload);
};

// src: PC_PDB_2019 0x140f6d3c0
bool AddRagdollHandler::executeHandler(Actor& arActor, const BSFixedString&)
{
    bhkWorld* pWorld = arActor.pParentCell ? arActor.pParentCell->GetHavokWorld() : 0;
    bhkCharacterController* pController = arActor.GetCharController();
    const unsigned int uiGroup = pController ? pController->GetCollisionFilterInfo().QSystemGroup() : 0;
    NiAVObject* p3D = arActor.Get3D();
    if (pWorld && p3D)
    {
        RagdollSystemUtils::GetRagdollPhysicsWorldFunctor getRagdollWorldFunc;
        {
            BSTSmartPointer<BSAnimationGraphManager> spManager;
            if (arActor.GetAnimationGraphManager(spManager))
                spManager.pObject->ForEachAnimationGraph(getRagdollWorldFunc);
        }
        if (arActor.pCurrentProcess)
            arActor.pCurrentProcess->SetAllowDeathForce(false);
        if (!getRagdollWorldFunc.pWorld)
        {
            RagdollSystemUtils::ResetRagdollFunctor resetRagdollFunc;
            {
                BSTSmartPointer<BSAnimationGraphManager> spManager;
                if (arActor.GetAnimationGraphManager(spManager))
                    spManager.pObject->ForEachAnimationGraph(resetRagdollFunc);
            }
            DAT_145ac64f0->QueueAddRagdollToWorld(&arActor);
            DAT_145ac64f0->QueueHavokAdd(p3D, pWorld, uiGroup, static_cast<BIPED_PART>(32));
            RagdollSystemUtils::HasRagdollFunctor hasRagdollFunct;
            {
                BSTSmartPointer<BSAnimationGraphManager> spManager;
                if (arActor.GetAnimationGraphManager(spManager))
                    spManager.pObject->ForEachAnimationGraph(hasRagdollFunct);
            }
            if (!hasRagdollFunct.bHasRagdoll && !arActor.QFlag08())
                TESHavokUtilities::NotifyReferenceOfDynamicMovement(arActor, true);
        }
    }
    return true;
}
}   // namespace f4m_140f6d3c0

// @f4 0x140f6d5e0
namespace f4m_140f6d5e0 {
// src: PC_PDB_2019 0x140f6d5e0

// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Acquire(T* apData) { _InterlockedIncrement(&apData->iRefCount); }
    template <class T> static void Release(T* apData)
    {
        if (_InterlockedDecrement(&apData->iRefCount) == 0) {
            delete apData;
        }
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pPtr(aRhs.pPtr) { if (pPtr) RefManager::Acquire(pPtr); }
    ~BSTSmartPointer() { if (pPtr) RefManager::Release(pPtr); }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

class BSFixedString;

class IMovementInterface {
public:
    virtual ~IMovementInterface();
};

// The motion-driven query interface of a movement controller.
class IMovementMotionDrivenControl : public IMovementInterface {
public:
    virtual void Unknown08();
    virtual void ReleaseInterface();      // 0x10
    virtual void Unknown18();
    virtual bool IsMotionDriven();        // 0x20
    virtual void Unknown28();
    virtual bool IsAllowRotation();       // 0x30
};

class MovementControllerNPC {
public:
    virtual ~MovementControllerNPC();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual IMovementInterface* QueryMovementInterface(const void* apID);   // 0x18

    long iRefCount;   // 0x08
};

extern const char DAT_1465946b8;   // the interface's ID

template <class T>
T* QueryMovementInterface(const BSTSmartPointer<MovementControllerNPC>& arspController)
{
    MovementControllerNPC* pController = arspController.pPtr;
    if (pController) _InterlockedIncrement(&pController->iRefCount);
    T* pInterface = 0;
    if (pController) {
        pInterface = static_cast<T*>(pController->QueryMovementInterface(&DAT_1465946b8));
        if (_InterlockedDecrement(&pController->iRefCount) == 0) delete pController;
    }
    return pInterface;
}

class Actor;

class CombatMotionStateChangeEvent {
public:
    CombatMotionStateChangeEvent(Actor* apActor, unsigned int aeState) : pActor(apActor), eNewState(aeState), uiUnknown0C(0) {}
    Actor* pActor;              // 0x00
    unsigned int eNewState;     // 0x08
    unsigned int uiUnknown0C;   // 0x0c
};

class CombatEventSource {
    friend class MotionDrivenHandler;
protected:
    template <class T> bool NotifyInternal(T& arEvent);
};

class Actor {
public:
    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;

    unsigned char unknown0[0x328];
    CombatEventSource* pCombatEventSource;   // 0x328
};

template <class A, class B>
class IHandlerFunctor {
public:
    virtual ~IHandlerFunctor();
    virtual bool executeHandler(A& arActor, const B& arName) = 0;

    long iRefCount;
};

class MotionDrivenHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString&);
};

bool MotionDrivenHandler::executeHandler(Actor& arActor, const BSFixedString&)
{
    MemoryContextScope Context(0x4c);
    IMovementMotionDrivenControl* pControl = QueryMovementInterface<IMovementMotionDrivenControl>(arActor.QMovementControllerNPC());
    if (pControl) {
        if (arActor.pCombatEventSource && !pControl->IsMotionDriven()) {
            const CombatMotionStateChangeEvent kEvent(&arActor, pControl->IsAllowRotation() ? 2u : 1u);
            arActor.pCombatEventSource->NotifyInternal(kEvent);
        }
        pControl->ReleaseInterface();
    }
    return true;
}
}   // namespace f4m_140f6d5e0

// @f4 0x140f6d6f0
namespace f4m_140f6d6f0 {
// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Acquire(T* apData) { _InterlockedIncrement(&apData->iRefCount); }
    template <class T> static void Release(T* apData)
    {
        if (_InterlockedDecrement(&apData->iRefCount) == 0) {
            delete apData;
        }
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pPtr(aRhs.pPtr) { if (pPtr) RefManager::Acquire(pPtr); }
    ~BSTSmartPointer() { if (pPtr) RefManager::Release(pPtr); }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

class BSFixedString;

class IMovementInterface {
public:
    virtual ~IMovementInterface();
};

// The motion-driven query interface of a movement controller.
class IMovementMotionDrivenControl : public IMovementInterface {
public:
    virtual void EndQuery();              // 0x08
    virtual void ReleaseInterface();      // 0x10
    virtual void Unknown18();
    virtual bool IsMotionDriven();        // 0x20
    virtual bool IsAnimationDriven();     // 0x28
    virtual bool IsAllowRotation();       // 0x30
};

class MovementControllerNPC {
public:
    virtual ~MovementControllerNPC();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual IMovementInterface* QueryMovementInterface(const void* apID);   // 0x18

    long iRefCount;   // 0x08
};

extern const char DAT_1465946b8;   // the interface's ID

template <class T>
T* QueryMovementInterface(const BSTSmartPointer<MovementControllerNPC>& arspController)
{
    MovementControllerNPC* pController = arspController.pPtr;
    if (pController) _InterlockedIncrement(&pController->iRefCount);
    T* pInterface = 0;
    if (pController) {
        pInterface = static_cast<T*>(pController->QueryMovementInterface(&DAT_1465946b8));
        if (_InterlockedDecrement(&pController->iRefCount) == 0) delete pController;
    }
    return pInterface;
}

class Actor;

class CombatMotionStateChangeEvent {
public:
    CombatMotionStateChangeEvent(Actor* apActor, unsigned int aeNewState, unsigned int aeOldState) : pActor(apActor), eNewState(aeNewState), eOldState(aeOldState) {}
    Actor* pActor;              // 0x00
    unsigned int eNewState;     // 0x08
    unsigned int eOldState;     // 0x0c
};

class CombatEventSource {
    friend class AnimationDrivenHandler;
protected:
    template <class T> bool NotifyInternal(T& arEvent);
};

class Actor {
public:
    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;

    unsigned char unknown0[0x328];
    CombatEventSource* pCombatEventSource;   // 0x328
};

template <class A, class B>
class IHandlerFunctor {
public:
    virtual ~IHandlerFunctor();
    virtual bool executeHandler(A& arActor, const B& arName) = 0;

    long iRefCount;
};

class AnimationDrivenHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString&);
};

// src: PC_PDB_2019 0x140f6d6f0
bool AnimationDrivenHandler::executeHandler(Actor& arActor, const BSFixedString&)
{
    MemoryContextScope Context(0x4c);
    IMovementMotionDrivenControl* pControl = QueryMovementInterface<IMovementMotionDrivenControl>(arActor.QMovementControllerNPC());
    if (pControl) {
        if (arActor.pCombatEventSource && !pControl->IsAnimationDriven()) {
            const CombatMotionStateChangeEvent kEvent(&arActor, pControl->IsAllowRotation() ? 2u : 0u, 1u);
            arActor.pCombatEventSource->NotifyInternal(kEvent);
        }
        pControl->EndQuery();
    }
    return true;
}
}   // namespace f4m_140f6d6f0

// @f4 0x140f6d800
namespace f4m_140f6d800 {
// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Acquire(T* apData) { _InterlockedIncrement(&apData->iRefCount); }
    template <class T> static void Release(T* apData)
    {
        if (_InterlockedDecrement(&apData->iRefCount) == 0) {
            delete apData;
        }
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pPtr(aRhs.pPtr) { if (pPtr) RefManager::Acquire(pPtr); }
    ~BSTSmartPointer() { if (pPtr) RefManager::Release(pPtr); }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

class BSFixedString;

class IMovementInterface {
public:
    virtual ~IMovementInterface();
};

// The motion-driven query interface of a movement controller.
class IMovementMotionDrivenControl : public IMovementInterface {
public:
    virtual void EndQuery();              // 0x08
    virtual void ReleaseInterface();      // 0x10
    virtual void CancelQuery();           // 0x18
    virtual bool IsMotionDriven();        // 0x20
    virtual bool IsAnimationDriven();     // 0x28
    virtual bool IsAllowRotation();       // 0x30
};

class MovementControllerNPC {
public:
    virtual ~MovementControllerNPC();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual IMovementInterface* QueryMovementInterface(const void* apID);   // 0x18

    long iRefCount;   // 0x08
};

extern const char DAT_1465946b8;   // the interface's ID

template <class T>
T* QueryMovementInterface(const BSTSmartPointer<MovementControllerNPC>& arspController)
{
    MovementControllerNPC* pController = arspController.pPtr;
    if (pController) _InterlockedIncrement(&pController->iRefCount);
    T* pInterface = 0;
    if (pController) {
        pInterface = static_cast<T*>(pController->QueryMovementInterface(&DAT_1465946b8));
        if (_InterlockedDecrement(&pController->iRefCount) == 0) delete pController;
    }
    return pInterface;
}

class Actor;

class CombatMotionStateChangeEvent {
public:
    CombatMotionStateChangeEvent(Actor* apActor, unsigned int aeNewState, unsigned int aeOldState) : pActor(apActor), eNewState(aeNewState), eOldState(aeOldState) {}
    Actor* pActor;              // 0x00
    unsigned int eNewState;     // 0x08
    unsigned int eOldState;     // 0x0c
};

class CombatEventSource {
    friend class AllowRotationHandler;
protected:
    template <class T> bool NotifyInternal(T& arEvent);
};

class Actor {
public:
    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;

    unsigned char unknown0[0x328];
    CombatEventSource* pCombatEventSource;   // 0x328
};

template <class A, class B>
class IHandlerFunctor {
public:
    virtual ~IHandlerFunctor();
    virtual bool executeHandler(A& arActor, const B& arName) = 0;

    long iRefCount;
};

class AllowRotationHandler : public IHandlerFunctor<Actor, BSFixedString> {
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString&);
};

// src: PC_PDB_2019 0x140f6d800
bool AllowRotationHandler::executeHandler(Actor& arActor, const BSFixedString&)
{
    MemoryContextScope Context(0x4c);
    IMovementMotionDrivenControl* pControl = QueryMovementInterface<IMovementMotionDrivenControl>(arActor.QMovementControllerNPC());
    if (pControl) {
        if (arActor.pCombatEventSource && !pControl->IsAllowRotation()) {
            const CombatMotionStateChangeEvent kEvent(&arActor, pControl->IsAnimationDriven() ? 1u : 0u, 2u);
            arActor.pCombatEventSource->NotifyInternal(kEvent);
        }
        pControl->CancelQuery();
    }
    return true;
}
}   // namespace f4m_140f6d800

// @f4 0x140f6d970
namespace f4m_140f6d970 {
class BSStringPool
{
public:
    struct Entry;
};

class NiAVObject;
class AIProcessData;

// The collision filter word: layer in the low half, system group in the high half.
class CFilter
{
public:
    CFilter();
    unsigned int QSystemGroup() const { return uiFilter >> 16; }
    unsigned int uiFilter;
};

class hknpBSWorld;

class bhkNPCollisionObject
{
public:
    CFilter GetCollisionFilterInfo() const;
    // bhkNPCollisionObject::AccessWorld
    hknpBSWorld* FUN_141d7f860();
};

class bhkCharacterController : public bhkNPCollisionObject
{
};

class hknpBSWorld
{
public:
    // the three world access markers (mark for write, unmark for write, unmark for read)
    void FUN_141d6d890();
    void FUN_141d6d8b0();
    void FUN_141d6d8f0();
};

struct hknpMotionPropertiesId
{
    enum Preset
    {
        STATIC,
        DYNAMIC
    };
};

class bhkWorld
{
public:
    static bool SetMotion(NiAVObject* apObject, hknpMotionPropertiesId::Preset aePreset, bool abActivate, bool abRecurse, bool abForce);
    char cUnk00[0x60];
    hknpBSWorld* pWorld;
};

namespace bhkUtilFunctions
{
bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject* apObject);
}

extern __declspec(thread) bool DAT_146a8d539;   // set while this thread steps the physics world

// Marks a physics world for writing while it is in scope (nothing to do on the physics thread itself).
class WorldWriteLock
{
public:
    WorldWriteLock(hknpBSWorld* apWorld) : pWorld(apWorld), iMode(1)
    {
        if (!DAT_146a8d539)
        {
            if (pWorld)
                pWorld->FUN_141d6d890();
        }
        else
        {
            pWorld = 0;
            iMode = 2;
        }
    }
    WorldWriteLock(bhkWorld* apWorld) : iMode(1)
    {
        if (!DAT_146a8d539)
        {
            pWorld = apWorld ? apWorld->pWorld : 0;
            if (pWorld)
                pWorld->FUN_141d6d890();
        }
        else
        {
            iMode = 2;
            pWorld = 0;
        }
    }
    ~WorldWriteLock()
    {
        if (pWorld)
        {
            if (iMode == 0)
                pWorld->FUN_141d6d8f0();
            else
                pWorld->FUN_141d6d8b0();
        }
    }
    hknpBSWorld* pWorld;
    int iMode;
};

class BSAnimationGraphManager;

class bhkWorld;

namespace RagdollSystemUtils
{
struct GetRagdollPhysicsWorldFunctor
{
    GetRagdollPhysicsWorldFunctor() : pWorld(0), pRagdollWorld(0), bHasRagdoll(false) {}
    bhkWorld* pWorld;
    bhkWorld* pRagdollWorld;
    bool bHasRagdoll;
};

struct ResetRagdollFunctor
{
    ResetRagdollFunctor() : bUnk00(false) {}
    bool bUnk00;
};

struct HasRagdollFunctor
{
    HasRagdollFunctor() : bHasRagdoll(false) {}
    bool bHasRagdoll;
};

struct SetPhysicsWorldFunctor
{
    SetPhysicsWorldFunctor(bhkWorld* apWorld) : pWorld(apWorld), bUnk08(false) {}
    bhkWorld* pWorld;
    bool bUnk08;
};

struct EaseInRagdollConstraints
{
    EaseInRagdollConstraints(float afTime) : fTime(afTime), bUnk04(false) {}
    float fTime;
    bool bUnk04;
};

struct SetRagdollGraphSyncFunctor
{
    SetRagdollGraphSyncFunctor(bool abSync, bool abUnk01) : bSync(abSync), bUnk01(abUnk01) {}
    bool bSync;
    bool bUnk01;
};
}

class BSAnimationGraphManager
{
public:
    virtual ~BSAnimationGraphManager();
    template <class Functor>
    void ForEachAnimationGraph(Functor& arFunctor);
    long iRefCount;
};

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer() { Release(pObject); }
    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }
    T* pObject;
};

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};

class AIProcess
{
public:
    void SetAllowDeathForce(bool abAllow);
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual void Unk_3B();
    virtual void Unk_3C();
    virtual void Unk_3D();
    virtual void Unk_3E();
    virtual void Unk_3F();
    virtual void Unk_40();
    virtual void Unk_41();
    virtual void Unk_42();
    virtual void Unk_43();
    virtual void Unk_44();
    virtual void Unk_45();
    virtual void Unk_46();
    virtual void Unk_47();
    virtual void Unk_48();
    virtual void Unk_49();
    virtual void Unk_4A();
    virtual void Unk_4B();
    virtual void Unk_4C();
    virtual void Unk_4D();
    virtual void Unk_4E();
    virtual void Unk_4F();
    virtual void Unk_50();
    virtual void Unk_51();
    virtual void Unk_52();
    virtual void Unk_53();
    virtual void Unk_54();
    virtual void Unk_55();
    virtual void Unk_56();
    virtual void Unk_57();
    virtual void Unk_58();
    virtual void Unk_59();
    virtual void Unk_5A();
    virtual void Unk_5B();
    virtual void Unk_5C();
    virtual void Unk_5D();
    virtual void Unk_5E();
    virtual void Unk_5F();
    virtual void Unk_60();
    virtual void Unk_61();
    virtual void Unk_62();
    virtual void Unk_63();
    virtual void Unk_64();
    virtual void Unk_65();
    virtual void Unk_66();
    virtual void Unk_67();
    virtual void Unk_68();
    virtual void Unk_69();
    virtual void Unk_6A();
    virtual void Unk_6B();
    virtual void Unk_6C();
    virtual void Unk_6D();
    virtual void Unk_6E();
    virtual void Unk_6F();
    virtual void Unk_70();
    virtual void Unk_71();
    virtual void Unk_72();
    virtual void Unk_73();
    virtual void Unk_74();
    virtual void Unk_75();
    virtual void Unk_76();
    virtual void Unk_77();
    virtual void Unk_78();
    virtual void Unk_79();
    virtual void Unk_7A();
    virtual void Unk_7B();
    virtual void Unk_7C();
    virtual void Unk_7D();
    virtual void Unk_7E();
    virtual void Unk_7F();
    virtual void Unk_80();
    virtual void Unk_81();
    virtual void Unk_82();
    virtual void Unk_83();
    virtual void Unk_84();
    virtual void Unk_85();
    virtual void Unk_86();
    virtual void Unk_87();
    virtual void Unk_88();
    virtual void Unk_89();
    virtual void Unk_8A();
    virtual void Unk_8B();
    virtual NiAVObject* Get3D() const;
    void* pSourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    long m_uiRefCount;
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& arEventName);
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl(bool abFlag);
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& arspManager) const;

    bool GetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager>& arspManager) const
    {
        return GetAnimationGraphManagerImpl(arspManager);
    }
};

class BGSKeyword;
class TBO_InstanceData;

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apInstance) const;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder, public IKeywordFormBase
{
public:
    char cUnk58[0x60];
    TESObjectCELL* pParentCell;     // +0xB8
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahHandle) : kHandle(ahHandle.kHandle) {}
    Handle kHandle;
};

class Actor : public TESObjectREFR
{
public:
    bhkCharacterController* GetCharController() const;
    BSPointerHandle<Actor> GetActorHandle();
    bool QFlag08() const { return (uiFlags >> 8) & 1; }
    // the sit/sleep state bits of ActorState (2 = sitting)
    unsigned int QSitSleepState() const { return (uiActorStateBits >> 18) & 3; }

    char cUnkC0[0x74];
    unsigned int uiActorStateBits;  // +0x134
    char cUnk138[0x1C8];
    AIProcess* pCurrentProcess;     // +0x300
    char cUnk308[0x134];
    unsigned int uiFlags;           // +0x43C
};

enum BIPED_PART
{
};

class TaskQueueInterface
{
public:
    void QueueActorSetWorldCharController(Actor* __restrict apActor, bhkWorld* apWorld);
    void QueueStopInteractingQuick(BSPointerHandle<Actor> ahActor, bool abUnk1, bool abUnk2);
    void QueueAddRagdollToWorld(Actor* apActor);
    void QueueHavokAdd(NiAVObject* __restrict apObject, bhkWorld* apWorld, unsigned int auiGroup, BIPED_PART aePart);
};

extern TaskQueueInterface* DAT_145ac64f0;

namespace InteractionUtils
{
const BGSKeyword* GetStayInFurnitureOnDeathKeyword();
}

namespace TESHavokUtilities
{
bool NotifyReferenceOfDynamicMovement(const TESObjectREFR& arRef, bool abFlag);
}

template <class Actor, class Payload>
class IHandlerFunctor
{
public:
    virtual ~IHandlerFunctor();
    virtual bool executeHandler(Actor& arActor, const Payload& arPayload) = 0;
    long iRefCount;
};

class RagdollStartHandler : public IHandlerFunctor<Actor, BSFixedString>
{
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString& arPayload);
};

// src: PC_PDB_2019 0x140f6d970
bool RagdollStartHandler::executeHandler(Actor& arActor, const BSFixedString&)
{
    RagdollSystemUtils::HasRagdollFunctor hasRagdollFunct;
    {
        BSTSmartPointer<BSAnimationGraphManager> spManager;
        if (arActor.GetAnimationGraphManager(spManager))
            spManager.pObject->ForEachAnimationGraph(hasRagdollFunct);
    }
    if (hasRagdollFunct.bHasRagdoll)
    {
        if (arActor.pCurrentProcess)
            arActor.pCurrentProcess->SetAllowDeathForce(true);
        RagdollSystemUtils::GetRagdollPhysicsWorldFunctor getRagdollWorldFunc;
        {
            BSTSmartPointer<BSAnimationGraphManager> spManager;
            if (arActor.GetAnimationGraphManager(spManager))
                spManager.pObject->ForEachAnimationGraph(getRagdollWorldFunc);
        }
        bhkWorld* pWorld = arActor.pParentCell ? arActor.pParentCell->GetHavokWorld() : 0;
        if (getRagdollWorldFunc.bHasRagdoll && !getRagdollWorldFunc.pRagdollWorld)
        {
            RagdollSystemUtils::SetPhysicsWorldFunctor setRagdollWorldFunc(pWorld);
            BSTSmartPointer<BSAnimationGraphManager> spManager;
            if (arActor.GetAnimationGraphManager(spManager))
                spManager.pObject->ForEachAnimationGraph(setRagdollWorldFunc);
        }
        {
            WorldWriteLock kLock(pWorld);
            RagdollSystemUtils::EaseInRagdollConstraints easeInRagdollFunc(3.0f);
            BSTSmartPointer<BSAnimationGraphManager> spManager;
            if (arActor.GetAnimationGraphManager(spManager))
                spManager.pObject->ForEachAnimationGraph(easeInRagdollFunc);
        }
        RagdollSystemUtils::SetRagdollGraphSyncFunctor syncRagdollFunc(false, true);
        {
            BSTSmartPointer<BSAnimationGraphManager> spManager;
            if (arActor.GetAnimationGraphManager(spManager))
                spManager.pObject->ForEachAnimationGraph(syncRagdollFunc);
        }
        arActor.uiFlags &= ~0x20000000;
        if (arActor.QSitSleepState() == 2 && arActor.HasKeyword(InteractionUtils::GetStayInFurnitureOnDeathKeyword(), 0))
        {
            TaskQueueInterface* pTaskQueue = DAT_145ac64f0;
            pTaskQueue->QueueStopInteractingQuick(arActor.GetActorHandle(), true, false);
        }
        DAT_145ac64f0->QueueActorSetWorldCharController(&arActor, 0);
    }
    else
    {
        NiAVObject* p3D = arActor.Get3D();
        arActor.uiFlags &= ~0x100;
        TESHavokUtilities::NotifyReferenceOfDynamicMovement(arActor, true);
        bhkNPCollisionObject* pCollision = bhkUtilFunctions::FindFirstCollisionObject(p3D);
        WorldWriteLock kLock(pCollision ? pCollision->FUN_141d7f860() : 0);
        bhkWorld::SetMotion(p3D, hknpMotionPropertiesId::DYNAMIC, true, true, true);
    }
    return true;
}
}   // namespace f4m_140f6d970

// @f4 0x140f6dd50
namespace f4m_140f6dd50 {
class BSFixedString;

class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();          // 0x08
	volatile long m_uiRefCount;         // 0x08
};

class BSHandleRefObject : public NiRefObject
{
public:
	void DecRefCount()
	{
		if (((_InterlockedExchangeAdd(&m_uiRefCount, -1) - 1) & 0x3ff) == 0)
			DeleteThis();
	}
};

class Actor : public TESForm, public BSHandleRefObject
{
public:
	bool FUN_140e0f2c0(class NiPointerActor_140f6dd50& arMount) const;   // Actor::GetMount
	void FUN_140d87810(bool abFlag);                                    // Actor::SetMountDismount
};

class NiPointerActor_140f6dd50
{
public:
	NiPointerActor_140f6dd50() : m_pObject(0) {}
	~NiPointerActor_140f6dd50()
	{
		if (m_pObject)
			m_pObject->DecRefCount();
	}
	Actor* operator->() const { return m_pObject; }

	Actor* m_pObject;
};

template <class T, class K>
class IHandlerFunctor
{
public:
	virtual ~IHandlerFunctor();
	virtual bool executeHandler(T& arObject, const K& arKey) = 0;
};

// src: RTTI (class name)
class MountDismountEndHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
	virtual bool executeHandler(Actor& arActor, const BSFixedString&);
};

// src: PC_PDB_2019 0x140f6dd50
bool MountDismountEndHandler::executeHandler(Actor& arActor, const BSFixedString&)
{
	NiPointerActor_140f6dd50 spmount;
	if (arActor.FUN_140e0f2c0(spmount)) {
		arActor.FUN_140d87810(false);
		spmount->FUN_140d87810(false);
	}
	return true;
}
}   // namespace f4m_140f6dd50
