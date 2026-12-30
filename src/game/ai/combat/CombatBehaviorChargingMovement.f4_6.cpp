// Functions of game/ai/combat/CombatBehaviorChargingMovement in the original source (src: PDB 1.10.155).
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "BSPointerHandle.h"
#include "AITimer.h"
#include "AITimeStamp.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include <intrin.h>
#include "shared/HandleManager.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "shared/CombatBehaviorStack.h"
#include "shared/CombatBehaviorEventSink.h"

// @f4 0x14084dd90  game/ai/combat/CombatBehaviorChargingMovement.cpp:3248
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorFlipDynamicObject_ProcessEvent {
// src: PC_PDB_2019 0x14084dd90 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and enumerator names, bases and layouts of the stand-in types)
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

class CombatBehaviorContextChargingMovement;
struct CombatActorHitEvent;
struct CombatMeleeAttackEvent;

// src: PDB 1.10.155 (members, the constructors, the destructor, the assignment from a pointer, the dereference,
// getPtr and the conversion; the bodies as the game's own copies of this instance have them)
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(TObject* apObject)
    {
        if (m_pObject != apObject)
        {
            TObject* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }
    TObject* getPtr() const { return m_pObject; }

protected:
    TObject* Acquire(TObject* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(TObject* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    TObject* m_pObject;
};

// Our stand-in for the handle entry (the entry word, its validity test and the counted object's pointer):
// the PDB's entry is a member type of the handle manager; the layout is unproven beyond the offsets this text uses.
struct BSPointerHandleEntryStandIn
{
    bool IsValid(unsigned int uiAge) const { return ((uiFlags >> 26) & 1) && ((uiFlags & 0x3e00000) == uiAge); }

    unsigned int uiFlags;        // 00
    uint8_t unknown004[0x4];
    BSHandleRefObject* pObject;  // 08
};

extern BSPointerHandleEntryStandIn BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PDB 1.10.155 (the interface: GetSmartPointer and its parameters; the bodies as the game's own copies of
// these instances have them, still called out of line)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits)
        {
            unsigned int uiIndex = aHandle.iBits & 0x1fffff;
            unsigned int uiAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleEntryStandIn& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            T* pObject = rEntry.pObject ? static_cast<T*>(rEntry.pObject) : (T*)0;
            spSmartPointerOut = pObject;
            if (!rEntry.IsValid(uiAge) || (spSmartPointerOut.getPtr()->m_uiRefCount >> 11) != uiIndex)
            {
                aHandle.iBits = 0;
                spSmartPointerOut = (T*)0;
            }
        }
        else
        {
            spSmartPointerOut = (T*)0;
        }
        return spSmartPointerOut.getPtr() != 0;
    }

    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits)
        {
            unsigned int uiIndex = aHandle.iBits & 0x1fffff;
            unsigned int uiAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleEntryStandIn& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            T* pObject = rEntry.pObject ? static_cast<T*>(rEntry.pObject) : (T*)0;
            spSmartPointerOut = pObject;
            if (!rEntry.IsValid(uiAge) || (spSmartPointerOut.getPtr()->m_uiRefCount >> 11) != uiIndex)
            {
                spSmartPointerOut = (T*)0;
            }
        }
        else
        {
            spSmartPointerOut = (T*)0;
        }
        return spSmartPointerOut.getPtr() != 0;
    }
};

// src: PDB 1.10.155 (base, the constructor from a handle and its parameter)
template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        Interface::GetSmartPointer(ahHandle, *this);
    }
};

// src: PDB 1.10.155 (the proxy's members and its constructor from an object and a handle; the default constructor is ours)
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy() : pObject(0), hObject()
    {
    }

    CombatHandlePtrProxy(T* apObject, BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahObject)
        : pObject(apObject), hObject(ahObject)
    {
    }

    T* pObject;                                                      // 00
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject;      // 08
};

// the null handle the smart-pointer resolution falls back on when a proxy already carries its object (src: PDB
// 1.10.155, BSUntypedPointerHandle<21,5>::hNull): a .data global with no name in the shared map
extern const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > BSUntypedPointerHandle_21_5_hNull;

// src: PDB 1.10.155 (the members spObject and pObject, the conversion and the dereference). The constructor from an
// object and its handle and the embedded proxy member are ours: the PDB's constructor takes a proxy, and that form
// measured 379 bytes against the game's 393.
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(T* apObject, const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle)
        : spObject()
    {
        ref.hObject = arHandle;
        ref.pObject = apObject;
        if (ref.hObject.iBits)
        {
            const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& hObject = ref.hObject;
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(hObject, spObject);
            pObject = spObject.getPtr();
        }
        else
        {
            pObject = ref.pObject;
        }
    }

    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
    T& operator*() const { return *pObject; }

    NiPointer<T> spObject;               // 00
    T* pObject;                          // 08
    CombatHandlePtrProxy<T> ref;         // 10
};




// src: PDB 1.10.155 (members)
template <class TFirst, class TSecond>
struct BSTTuple
{
    TFirst First;    // 00
    TSecond Second;  // 08
};

// src: PDB 1.10.155 (the allocator core: its flag word, the buffer union and QBuffer; the bodies as the game's own
// copies of them have them)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[256];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (the buffer union and QBuffer)
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (the array over the allocator and the shared base: QBuffer and operator[])
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
};

// src: PDB 1.10.155 (base)
template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
};

// src: PDB 1.10.155 (members)
class CombatBehaviorTreeNode;


class CombatBehaviorThread;

class CombatController;

// src: PDB 1.10.155 (members, the context pointer and its accessors)
class CombatBehaviorController
{
public:
    uint8_t unknown000[0x68];
    CombatController* pCombatController;  // 68
    uint8_t unknown070[0x8];
};

// src: PDB 1.10.155 (members, GetAttacker and GetTarget; their bodies follow the game's own copies of them)
class CombatController
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker.getPtr(), hAttacker);
    }

    CombatHandlePtrProxy<Actor> GetTarget() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedTarget.getPtr(), hTarget);
    }

    uint8_t unknown000[0x68];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAttacker;  // 68
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;    // 6c
    uint8_t unknown070[0x108];
    NiPointer<Actor> spCachedAttacker;  // 178
    NiPointer<Actor> spCachedTarget;    // 180
    uint8_t unknown188[0x8];
};

// src: PDB 1.10.155 (members, QContext and QStatus; QContextCopy is ours; their bodies follow the game's own copies of
// them, and the size, 0x198)
class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        template <class T>
        T* GetObjectA() const
        {
            return static_cast<T*>(
                static_cast<void*>(pThread->Stack.pBuffer + pThread->StackFrameArray[uiStackIndex].Second));
        }

        CombatBehaviorThread* pThread;   // 00
        unsigned int uiStackIndex;       // 08
    };

    enum STATUS
    {
        NORMAL = 0,
        FAILED = 1,
        ABORTED = 2,
        STATUS_COUNT = 3
    };

    enum STATE
    {
    };

    const ObjectPtr& QContext() const { return ContextPtr; }
    // Ours: the context returned by value (the PDB's QContext returns a reference, which changes eight bytes of
    // the target; the PDB's QCurrentObject returns the stack top).
    ObjectPtr QContextCopy() { return ContextPtr; }
    STATUS QStatus() const { return eStatus; }

    CombatBehaviorStack Stack;                                                     // 00
    BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16> StackFrameArray;  // 10
    unsigned int uiStackPosition;                                                  // 120
    uint32_t unknown124;
    ObjectPtr ContextPtr;                                                          // 128
    const CombatBehaviorTreeNode* pCurrentNode;                                    // 138
    const CombatBehaviorTreeNode* pPreviousNode;                                   // 140
    STATUS eStatus;                                                                // 148
    STATE eState;                                                                  // 14c
    int Flags;                                                                     // 150
    unsigned int uiThreadID;                                                       // 154
    CombatBehaviorController* pController;                                         // 158
    CombatBehaviorThread* pParentThread;                                           // 160
    uint8_t unknown168[0x30];
};

// the thread this behavior runs on (src: PDB 1.10.155, the thread-local current thread): a thread-local pointer with
// no name in the shared map
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// src: PDB 1.10.155 (class, the static accessors)
class CombatBehaviorAccessors
{
public:
    static CombatBehaviorThread* GetThread() { return CombatBehaviorController_pCurrentThread; }
    static CombatHandlePtrProxy<Actor> GetAttacker()
    {
        return GetThread()->pController->pCombatController->GetAttacker();
    }
    static CombatHandlePtrProxy<Actor> GetTarget()
    {
        return GetThread()->pController->pCombatController->GetTarget();
    }
    static void Fail();
};

// src: PDB 1.10.155 (base, member)
class CombatPath
{
public:
    void Stop();
};

// src: PC_PDB_2019 0x140853510
namespace
{
    bool ShouldStopForContactEvent(Actor& arActor);
}

// src: PDB 1.10.155 (base, member, QObstacle; its body follows the game's own copy of it)
class CombatNonSupportContactEvent
{
public:
    const NiPointer<TESObjectREFR>& QObstacle() const { return spObstacle; }

    uint8_t unknown000[0x10];
    NiPointer<TESObjectREFR> spObstacle;  // 10
};

// src: PDB 1.10.155 (base)
template <class TBehaviorContext>
class CombatBehaviorContextAction
{
};


// src: PDB 1.10.155 (members, the enumeration and its enumerators, the size, 0x40)
class CombatBehaviorFlipDynamicObject : public CombatBehaviorContextAction<CombatBehaviorContextChargingMovement>,
                                        public CombatBehaviorEventSink<CombatBehaviorFlipDynamicObject, const CombatNonSupportContactEvent>
{
public:
    enum FLIP_STATE
    {
        FLIP_POP_UP = 0,
        FLIP_THROW = 1
    };

    void ProcessEvent(const CombatNonSupportContactEvent& arEvent);

    NiPointer<CombatPath> spPath;                                        // 08
    uint8_t unknown010[0x8];
    AITimer fFlipTimer;                                                  // 18
    AITimeStamp AllowRecheckPath;                                        // 20
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRefToFlip;  // 24
    FLIP_STATE ePhase;                                                   // 28
    uint8_t unknown02c[0x4];
    NiPoint3A FlipPoint;                                                 // 30
};

// src: PC_PDB_2019 0x14084dd90
void CombatBehaviorFlipDynamicObject::ProcessEvent(const CombatNonSupportContactEvent& arEvent)
{
    bool bShouldProcess = true;  // Q14: kept for the bytes (the PDB lists no such local); 393 B with it (exact), 372 B with the early-return form instead
    if (CombatBehaviorAccessors::GetThread()->QContextCopy().GetObjectA<CombatBehaviorContextChargingMovement>())
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sprefToFlip(hRefToFlip);
        if (sprefToFlip && sprefToFlip.getPtr() == arEvent.QObstacle().getPtr())
            bShouldProcess = false;
    }

    if (bShouldProcess)
    {
        CombatController* pCombatController = CombatBehaviorAccessors::GetThread()->pController->pCombatController;  // the combat controller
        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAttacker = pCombatController->hAttacker;  // Q14: kept for the bytes (the PDB lists no such local); 393 B with it (exact), 383 B with the handle member read directly in the call instead
        Actor* pAttacker = pCombatController->spCachedAttacker.getPtr();  // the cached attacker
        CombatHandlePtr<Actor> spattacker(pAttacker, pAttacker ? BSUntypedPointerHandle_21_5_hNull : hAttacker);
        if (spattacker && spPath && ShouldStopForContactEvent(*spattacker))
        {
            spPath->Stop();
            if (CombatBehaviorAccessors::GetThread()->QStatus() != CombatBehaviorThread::FAILED)
                CombatBehaviorAccessors::Fail();
        }
    }
}
}   // namespace ns_CombatBehaviorFlipDynamicObject_ProcessEvent
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
