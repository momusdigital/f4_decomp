// Functions of game/ai/combat/CombatBehaviorRangedBow in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "AITimer.h"
#include "AITimeStamp.h"
#include "BSPointerHandle.h"
#include "BSUntypedPointerHandle_21_5.h"
#include <new>
#include "shared/BGSEquipIndex.h"
#include "shared/BSTHashMapTraits.h"
#include "shared/BSTScatterTableTraits.h"
#include "shared/CombatBehaviorContextBase.h"
#include "shared/CombatStaticBlackboardMemberArray.h"
#include "BSFixedString.h"
#include "shared/HandleManager.h"
#include "NiPointer.h"
#include "shared/CombatBehaviorStaticBlackboardBase.h"
#include "BSTSingletonImplicit.h"
#include "shared/CombatStaticBlackboard.h"
#include "shared/BGSSaveGameBuffer.h"
#include "types/CombatState.h"
#include "types/CombatGroup.h"
#include "types/CombatInventory.h"
#include "types/CombatBlackboard.h"
#include "types/TESCombatStyle.h"
#include "types/CombatBehaviorTreeNode.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/CombatObjectSaveLoadManager.h"
#include "types/CombatObjectSharedSaveLoadManager.h"
#include "shared/CombatBehaviorStack.h"

// @f4 0x141188770  game/ai/combat/CombatBehaviorRangedBow.cpp:88
namespace ns_CombatBehaviorContextBow_DrawBow {
class HandleManager;


// Only the members this function needs. No virtual function of TESForm is called here.
struct TESFileContainer
{
    class TESFileArray* pFiles; // inferred from TESForm source-file access
};

class TESForm
{
public:
    virtual ~TESForm();

    TESFileContainer SourceFiles;               // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags; // +18
    unsigned char cFormType;          // +1A
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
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
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& ahHandle) : iHandle(ahHandle.iHandle) {}

    unsigned int iHandle;  // guess
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int iBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int iHandle = ahHandle.iHandle;
        if (iHandle)
        {
            unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
            unsigned int uiAge = iHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || (arspObject->m_uiRefCount >> 11) != uiIndex)
                arspObject = 0;
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;  // a null actor handle

// A cached pointer, or the handle to look it up by when there is no cached pointer.
// The class names are from the symbols; the member names are guesses.
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apPointer, BSPointerHandle<T> ahHandle) : pPointer(apPointer), hHandle(apPointer ? BSUntypedPointerHandle_21_5_hNull : ahHandle) {}

    T* pPointer;                 // +00
    BSPointerHandle<T> hHandle;  // +08
};

// Holds the object of a CombatHandlePtrProxy alive while it is used (layout from Add<CombatHandlePtr> at
// 0x1410332f0; the member names are guesses).
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.iHandle)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPointer);
            pPointer = spPointer;
        }
        else
        {
            pPointer = arProxy.pPointer;
        }
    }

    NiPointer<T> spPointer;  // +00
    T* pPointer;             // +08
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

// The heap block of a BSTArray that keeps up to N bytes of elements inside the array object.
// Layout: capacity at +0, its top bit set while the elements use the local buffer at +8.
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiCapacity;
    union Data {
        void* pHeapBuffer;
        char cLocalBuffer[N];
    } kData;
};

template <class T, int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {};
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value>
struct BSTScatterTableEntry : BSTScatterTableDefaultKVStorage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

// Scatter table field names are guesses from their use here; offsets are the real ones.
template <class Key, class Value>
struct BSTScatterTableKernel : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key>
{
    typedef BSTScatterTableEntry<Key, Value> Entry;
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pTerminator;
};

template <class Key, class Value>
struct BSTScatterTableBase : BSTScatterTableKernel<Key, Value>
{
    BSTScatterTableHeapAllocator<Entry> allocator;
    Entry* pTable;
};

template <class Key, class Value>
class BSTHashMap : public BSTHashMapTraits<Key, Value>, public BSTScatterTableBase<Key, Value>
{
};

class CombatDelegateBase;
class CombatBehaviorTree;
class CombatEventSource
{
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*> delegates; // name inferred
    BSSpinLock lock;
    uint64_t uiUnknown38; // meaning unknown
};

enum COMBAT_STANCE : int;

class CombatController : public CombatEventSource
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker);
    }

    class CombatGroup* pCombatGroup;
    class CombatState* pCombatState;
    class CombatInventory* pCombatInventory;
    class CombatBlackboard* pCombatBlackboard;
    class CombatBehaviorController* pBehaviorController;
    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;
    BSPointerHandle<Actor> hLastTarget;
    COMBAT_STANCE eCurrentStance;
    COMBAT_STANCE eDesiredStance;
    class TESCombatStyle* pCurrentCombatStyle;
    AITimer UpdateTimer;
    float fLowMovementDelta;
    BSTArray<class CombatAimController*> AimControllerArray;
    class CombatAimController* pActiveAimController;
    class CombatAimController* pCurrentAimController;
    BSTArray<class CombatViewController*> ViewControllerArray;
    class CombatViewController* pActiveViewController;
    BSTArray<NiPointer<class CombatArea>> CombatAreaArray;
    class CombatArea* pActiveCombatArea;
    BSTArray<class CombatTargetSelector*> TargetSelectorArray;
    NiPointer<class CombatTargetSelector> spDefaultTargetSelector;
    class CombatTargetSelector* pActiveTargetSelector;
    BSTArray<NiPointer<class CombatObject>> CombatObjectArray;
    BSTHashMap<BSFixedString, const CombatBehaviorTree*> BehaviorTreeMap;
    unsigned int uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
};

class CombatBehaviorThread;
class CombatBehaviorController
{
public:
    BSTHashMap<BSFixedString, class CombatBehaviorResource*> ResourceMap;
    BSTArray<CombatBehaviorThread*> ThreadArray;
    BSTArray<CombatBehaviorThread*> CurrentThreadStack;
    CombatBehaviorThread* pDefaultThread;
    CombatController* pCombatController;
};

class CombatBehaviorStack
{
public:
    char* pBuffer;  // name inferred
    unsigned uiCapacity;  // name inferred from buffer growth
    unsigned uiUsed;  // name inferred from stack allocation
};

template <class T, class U>
struct BSTTuple
{
    T first;
    U second;
};

template <class T>
struct CombatFlagsT
{
    T Flags;  // src: PC_PDB_2019 (CombatFlagsT<__int64>)
};

class CombatBehaviorThread
{
public:
    struct ObjectPtr
    {
        CombatBehaviorThread* pThread;  // name inferred
        size_t uiStackPosition;         // name inferred
    };
    enum STATUS : int;
    enum STATE : int;
    CombatBehaviorStack Stack;
    BSTSmallArray<BSTTuple<const class CombatBehaviorTreeNode*, unsigned>, 16> StackFrameArray;
    unsigned uiStackPosition;
    ObjectPtr ContextPtr;
    const CombatBehaviorTreeNode* pCurrentNode;
    const CombatBehaviorTreeNode* pPreviousNode;
    STATUS eStatus;
    STATE eState;
    CombatFlagsT<int> Flags;
    unsigned uiThreadID;
    CombatBehaviorController* pController;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class BGSEquipIndex
{
public:
    BGSEquipIndex(const BGSEquipIndex& aIndex) : uiIndex(aIndex.uiIndex) {}
    unsigned uiIndex;  // name inferred
};

class ActionInput
{
public:
    struct Data
    {
        Data(BGSEquipIndex aIndex) : uiEquipIndex(aIndex.uiIndex) {}
        unsigned uiEquipIndex;  // name inferred
    };
};

class CombatAnimation
{
public:
    enum ANIM { kDrawBow = 9 };  // name inferred
    static bool Execute(Actor*, ANIM, ActionInput::Data);
};

template <class T> class CombatBehaviorContext {};
class CombatBehaviorContextBow : public CombatBehaviorContext<CombatBehaviorContextBow>
{
public:
    NiPointer<class CombatProjectileAimController> spAimController;
    BGSEquipIndex EquipIndex;
    bool DrawBow();
};

// src: PC_PDB_2019 0x141188770
bool CombatBehaviorContextBow::DrawBow()
{
    CombatHandlePtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());
    return CombatAnimation::Execute(spattacker.pPointer, CombatAnimation::kDrawBow, ActionInput::Data(EquipIndex));
}
}   // namespace ns_CombatBehaviorContextBow_DrawBow

// @f4 0x141188c90  game/ai/combat/CombatBehaviorRangedBow.cpp:180
namespace ns_CombatBehaviorBowAttack_Enter {
class CombatBehaviorThread;
class CombatBehaviorController;
class CombatProjectileAimController;

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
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
    T* getPtr() const { return m_pObject; }

protected:
    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    T* m_pObject;
};

struct BSHandleEntry1188c90
{
    unsigned int uiFlags;
    BSHandleRefObject* pObject;
};

extern BSHandleEntry1188c90 BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // @f4-second-body 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointerOut)
    {
        unsigned int uiBits = arHandle.iBits;
        if (uiBits)
        {
            unsigned int uiIndex = uiBits & 0x1fffff;
            unsigned int uiAge = uiBits & 0x3e00000;
            BSHandleEntry1188c90& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arSmartPointerOut = static_cast<T*>(rEntry.pObject);
            unsigned int uiFlags = rEntry.uiFlags;
            if ((uiFlags & 0x04000000) == 0
                || (uiFlags & 0x3e00000) != uiAge
                || (arSmartPointerOut->m_uiRefCount >> 11) != uiIndex)
            {
                arSmartPointerOut = 0;
            }
        }
        else
        {
            arSmartPointerOut = 0;
        }
        return arSmartPointerOut.getPtr() != 0;
    }
};

extern const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > BSUntypedPointerHandle_21_5_hNull;

template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(const NiPointer<T>& apObject, BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahObject)
        : pObject(apObject)
    {
        hObject.iBits = (apObject ? BSUntypedPointerHandle_21_5_hNull : ahObject).iBits;
    }

    T* pObject;
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject;
};

template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy) : spObject()
    {
        if (arProxy.hObject.iBits)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject;
        }
        else
        {
            pObject = arProxy.pObject;
        }
    }

    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    NiPointer<T> spObject;
    T* pObject;
};


class CombatProjectileAimController : public NiRefObject
{
public:
    bool CheckRange();
};

class CombatController
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker); }
    CombatHandlePtrProxy<Actor> GetTarget() const { return CombatHandlePtrProxy<Actor>(spCachedTarget, hTarget); }
    CombatState* GetState() const { return pCombatState; }

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t Map_pTerminator;
    uint64_t unk020;
    uint64_t Map_pTable;
    uint64_t unk030;
    uint64_t unk038;
    CombatGroup* pCombatGroup;
    CombatState* pCombatState;
    CombatInventory* pCombatInventory;
    CombatBlackboard* pCombatBlackboard;
    CombatBehaviorController* pBehaviorController;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAttacker;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hLastTarget;
    unsigned int eCurrentStance;
    unsigned int eDesiredStance;
    unsigned int unk07c;
    TESCombatStyle* pCurrentCombatStyle;
    AITimer UpdateTimer;
    float fLowMovementDelta;
    unsigned int unk094;
    uint64_t AimControllerArray_pBuffer;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t pActiveAimController;
    uint64_t pCurrentAimController;
    uint64_t ViewControllerArray_pBuffer;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t pActiveViewController;
    uint64_t CombatAreaArray_pBuffer;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t pActiveCombatArea;
    uint64_t TargetSelectorArray_pBuffer;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t spDefaultTargetSelector_m_pObject;
    uint64_t pActiveTargetSelector;
    uint64_t CombatObjectArray_pBuffer;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t BehaviorTreeMap_pTerminator;
    uint64_t unk160;
    uint64_t BehaviorTreeMap_pTable;
    unsigned int uiCacheCount;
    unsigned int unk174;
    NiPointer<Actor> spCachedAttacker;
    NiPointer<Actor> spCachedTarget;
};

class CombatBehaviorController
{
public:
    CombatController* GetCombatController() const { return pCombatController; }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t ResourceMap_pTerminator;
    uint64_t unk20;
    uint64_t ResourceMap_pTable;
    uint64_t ThreadArray_pBuffer;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t CurrentThreadStack_pBuffer;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t pDefaultThread;
    CombatController* pCombatController;
};

class CombatBehaviorThread
{
public:
    struct StackFrame
    {
        void* pNode;
        uint32_t uiContextOffset;
        uint32_t unk0C;
    };

    StackFrame* QStackFrames()
    {
        if (bLocalFrames)
            return aLocalFrames;
        return pHeapFrames;
    }

    void* pBuffer;
    uint32_t uiCapacity;
    uint32_t uiTop;
    uint32_t uiFrameCapacity : 31;
    uint32_t bLocalFrames : 1;
    uint32_t unk014;
    union
    {
        StackFrame aLocalFrames[16];
        StackFrame* pHeapFrames;
    };
    uint32_t uiDepth;
    uint32_t unk11C;
    uint32_t uiSavedIndex;
    uint32_t unk124;
    CombatBehaviorThread* pContextThread;
    uint32_t uiContextIndex;
    uint32_t unk134;
    CombatBehaviorTreeNode* pCurrentNode;
    CombatBehaviorTreeNode* pPreviousNode;
    uint32_t eStatus;
    uint32_t eState;
    uint32_t uiFlags;
    uint32_t uiThreadID;
    CombatBehaviorController* pController;

    void Ascend();
    void SetFailed(bool abFailed);
    void Fail()
    {
        SetFailed(true);
        Ascend();
    }
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

extern "C" bool Actor_CanRangedAttack(const Actor* apActor, BGSEquipIndex aEquipIndex);

class CombatBehaviorContextBow
{
public:
    NiPointer<CombatProjectileAimController> spAimController;
    BGSEquipIndex EquipIndex;

    bool DrawBow();
};

template <class T>
class CombatBehaviorContextAction
{
public:
    T* GetContext() const
    {
        CombatBehaviorThread* pCurThread = CombatBehaviorController_pCurrentThread;
        CombatBehaviorThread* pCtxThread = pCurThread->pContextThread;
        uint32_t uiOffset = pCtxThread->QStackFrames()[pCurThread->uiContextIndex].uiContextOffset;
        return reinterpret_cast<T*>(static_cast<char*>(pCtxThread->pBuffer) + uiOffset);
    }
};

class CombatBehaviorBowAttack : public CombatBehaviorContextAction<CombatBehaviorContextBow>
{
public:
    AITimer HoldBowTimer;
    AITimeStamp BowDrawnTimeStamp;

    void Enter();
};

// src: PC_PDB_2019 0x141188c90
void CombatBehaviorBowAttack::Enter()
{
    CombatHandlePtr<Actor> spattacker = CombatBehaviorController_pCurrentThread->pController->GetCombatController()->GetAttacker();
    CombatHandlePtr<Actor> sptarget = CombatBehaviorController_pCurrentThread->pController->GetCombatController()->GetTarget();
    CombatBehaviorContextBow* pContext = GetContext();

    // Q14: split the CanRangedAttack call across identical arms so the register allocator
    // ranks spattacker above pContext before post-RA tail-merging collapses the branch away
    BGSEquipIndex equipIndex = pContext->EquipIndex;
    bool bCanRanged;
    if (equipIndex.uiIndex != 0)
        bCanRanged = Actor_CanRangedAttack(spattacker, equipIndex);
    else
        bCanRanged = Actor_CanRangedAttack(spattacker, equipIndex);

    if (!bCanRanged
        || !CombatBehaviorController_pCurrentThread->pController->GetCombatController()->GetState()->CheckTargetEngaged()
        || (pContext->spAimController && !pContext->spAimController->CheckRange())
        || !pContext->DrawBow())
    {
        CombatBehaviorController_pCurrentThread->Fail();
    }
}
}   // namespace ns_CombatBehaviorBowAttack_Enter

// @f4 0x14118a170
namespace ns_CombatBehaviorContextBow_dtor {

// A registered member handler: knows the offset of its member inside the owner.
class MemberHandler
{
public:
    virtual ~MemberHandler();
    virtual void GetObjectSize();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Destroy(void* member);

    uint64_t Name_pData;
    uint32_t offset;
};

struct MemberHandlerArray
{
    MemberHandler** data;
    uint64_t unk08;
    uint32_t size;
};

MemberHandlerArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextBow();

class CombatProjectileAimController : public NiRefObject
{
};



template <class T>
class CombatBehaviorContext
{
public:
    ~CombatBehaviorContext()
    {
        MemberHandlerArray* handlers = BSTSingletonImplicit_QInstance_CombatBehaviorContextBow();
        if (handlers->size)
        {
            for (uint32_t i = 0; i < handlers->size; ++i)
            {
                MemberHandler* handler = handlers->data[i];
                handler->Destroy(this + handler->offset);
            }
        }
    }
};

// src: PC_PDB_2019 0x14118a170 (layout)
class CombatBehaviorContextBow : public CombatBehaviorContext<CombatBehaviorContextBow>
{
public:
    ~CombatBehaviorContextBow();

    NiPointer<CombatProjectileAimController> spAimController;  // 00
    BGSEquipIndex EquipIndex;                                   // 08
};

// src: PC_PDB_2019 0x14118a170
CombatBehaviorContextBow::~CombatBehaviorContextBow()
{
}
}   // namespace ns_CombatBehaviorContextBow_dtor

// @f4 0x14118a540  game/ai/combat/CombatBehaviorTreeNode.inl:260
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextBow_Enter {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        // The object, or none when the pointer has no stack.  src: reasoned
        template <class T>
        T* Get() const { return stack ? reinterpret_cast<T*>(stack->buffer + offset) : 0; }

        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CheckBuffer(uint32_t needed);

    // Puts a copy of value on top of the stack.  src: reasoned
    template <class T>
    void Push(const T& value)
    {
        uint32_t newSize = size + sizeof(T);
        CheckBuffer(newSize);
        T* slot = reinterpret_cast<T*>(buffer + size);
        size = newSize;
        *slot = value;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void Descend(uint32_t child);

    CombatBehaviorStack stack;
    uint8_t pad010[0x108];
    uint32_t lastObjectOffset;  // src: reasoned (the new context is the object at this offset minus one)
    uint8_t pad11c[0xC];
    CombatBehaviorStack::ObjectPtr context;
    CombatBehaviorTreeNode* activeNode;  // src: reasoned (compared before and after the context's Enter)
    uint8_t pad140[0x8];
    uint32_t state;  // src: reasoned (1: do not descend)
};

// The blackboard values a context keeps on the behavior stack.  src: modding community (Buffout 4 PDB, name); layout
// src: reasoned (the data size at +0x18)
template <class Blackboard>
class CombatStaticBlackboardMemberArray {
public:
    uint8_t pad000[0x18];
    uint32_t dataSize;
};

// src: modding community (Buffout 4 PDB)
// src: RTTI (class key)
class CombatBehaviorContextBow;

// src: modding community (Buffout 4 PDB)

typedef CombatBehaviorStaticBlackboardBase<CombatBehaviorContextBow, CombatBehaviorContextBase> ContextBlackboard;


// The singleton holding the context's blackboard layout.  src: modding community (Buffout 4 PDB)
template <>
class BSTSingletonImplicit<CombatStaticBlackboardMemberArray<ContextBlackboard> > {
public:
    // BSTSingletonImplicit<CombatStaticBlackboardMemberArray<...CombatBehaviorContextBow...>>::QInstance(void)  // src: modding
    // community (Buffout 4 PDB)
    static CombatStaticBlackboardMemberArray<ContextBlackboard>* BSTSingletonImplicit_QInstance_CombatBehaviorContextBow();
    static CombatStaticBlackboardMemberArray<ContextBlackboard>* QInstance() { return BSTSingletonImplicit_QInstance_CombatBehaviorContextBow(); }
};


// The context CombatBehaviorContextBow behaviors run in.  src: RTTI (name); layout src: reasoned (16 bytes)
class CombatProjectileAimController;
class CombatBehaviorContextBow : public CombatStaticBlackboard<ContextBlackboard> {
public:
    CombatBehaviorContextBow() : object(0), index(-1) {}

    // Nothing to do here for this context.  src: reasoned
    void Enter() {}
    // Nothing to do here for this context.  src: reasoned
    void Update() {}

    CombatProjectileAimController* object;  // src: reasoned (cleared by the constructor)
    int32_t index;  // src: reasoned (-1: none)
};

// A tree node that makes a new context for its children.  src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode {
public:
    void Enter(CombatBehaviorThread* thread);

    // Saves the thread's context and makes the newest stack object the context. The context starts; unless that
    // changed the thread's node, it updates once and the thread enters the first child.  src: modding community
    // (Buffout 4 PDB)
    void EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object)
    {
        thread->stack.Push(thread->context);
        CombatBehaviorStack::ObjectPtr newContext = { &thread->stack, thread->lastObjectOffset - 1 };
        thread->context = newContext;
        void* node = thread->activeNode;
        Context* context = object.Get<Context>();
        context->Enter();
        if (node == thread->activeNode) {
            context->Update();
            if (thread->state != 1) {
                thread->Descend(0);
            }
        }
    }
};

// Makes the context object (and room for its blackboard) on top of the thread's stack, then enters the context.
// src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBow>::Enter(CombatBehaviorThread* thread)
{
    uint32_t dataSize = (BSTSingletonImplicit<CombatStaticBlackboardMemberArray<ContextBlackboard> >::QInstance()->dataSize + 3) & ~3u;
    uint32_t newSize = thread->stack.size + ((dataSize + sizeof(CombatBehaviorContextBow) + 3) & ~3u);
    thread->stack.CheckBuffer(newSize);
    CombatBehaviorStack::ObjectPtr object = { &thread->stack, thread->stack.size };
    thread->stack.size = newSize;
    new (thread->stack.buffer + object.offset) CombatBehaviorContextBow();
    EnterContext(thread, object);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextBow_Enter

// @f4 0x14118aab0  game/ai/combat/CombatBehaviorTreeNode.inl:367
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextBow_LoadGame {



template <class T>
class CombatStaticBlackboard {
public:
    CombatStaticBlackboard();
    void LoadGame(BGSLoadGameBuffer* apBuffer);
};


class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long uiRefCount;
};

class CombatObject : public NiRefObject {};
class CombatSharedObject : public NiRefObject {};

template <class ObjT, class MgrT, class SaveT, class LoadT>
class CombatObjectT {
public:
    static ObjT* Load(LoadT* apBuffer);
};

template <class T>
class CombatSmartPtr {
public:
    T* pObj;
    __forceinline CombatSmartPtr() : pObj(0) {}
    __forceinline void Set(T* apNew) {
        T* pOld = pObj;
        if (pOld != apNew) {
            if (apNew) {
                _InterlockedIncrement(&apNew->uiRefCount);
            }
            pObj = apNew;
            if (pOld) {
                long c = _InterlockedDecrement(&pOld->uiRefCount);
                if (c == 0) {
                    pOld->DeleteThis();
                }
            }
        }
    }
};

struct SingletonArray { uint64_t aBase[3]; uint32_t uiDataSize; };
SingletonArray* GetSingletonArray();
void LoadFourByteField(uint32_t& aruiVal, BGSLoadGameBuffer* apBuffer);
class CombatBehaviorContextBow : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextBow, CombatBehaviorContextBase> > {
public:
    CombatSmartPtr<CombatObject> spObj;
    uint32_t uiField;
    __forceinline CombatBehaviorContextBow() : spObj(), uiField(0xffffffffU) {}
    __forceinline void LoadGame(BGSLoadFormBuffer* apBuffer) {
        CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextBow, CombatBehaviorContextBase> >::LoadGame(apBuffer);
        LoadFourByteField(uiField, apBuffer);
        spObj.Set(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apBuffer));
    }
};


class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        uint32_t uiFrameIndex;
        __forceinline ObjectPtr(CombatBehaviorThread* apThread, uint32_t auiFrameIndex)
            : pThread(apThread), uiFrameIndex(auiFrameIndex) {}
        __forceinline void CopyFrom(const ObjectPtr& arOther) {
            *reinterpret_cast<uint64_t*>(this) = *reinterpret_cast<const uint64_t*>(&arOther);
            *(reinterpret_cast<uint64_t*>(this) + 1) = *(reinterpret_cast<const uint64_t*>(&arOther) + 1);
        }
    };

    CombatBehaviorStack Stack;
    uint64_t aStackFrameStorage[33];
    uint32_t uiStackFrameCount;
    uint32_t uiStackFramePad;
    uint64_t uiStackPosition;
    ObjectPtr ContextPtr;
};

template <class CtxT>
class CombatBehaviorTreeCreateContextNode {
public:
    virtual void LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apBuffer) const;
};

// src: PC_PDB_2019 0x14118aab0
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBow>::LoadGame(
    CombatBehaviorThread* apThread, BGSLoadFormBuffer* apBuffer) const
{
    uint32_t uiBBSize = (GetSingletonArray()->uiDataSize + 3) & ~3U;
    uint32_t uiOldOff = apThread->Stack.uiSize;
    uint32_t uiNewSize = uiOldOff + ((uiBBSize + static_cast<uint32_t>(0xd) + 3) & ~3U);
    apThread->Stack.CheckBuffer(uiNewSize);
    uint32_t uiOff = apThread->Stack.uiSize;
    apThread->Stack.uiSize = uiNewSize;
    new (apThread->Stack.pBuffer + uiOff) CombatBehaviorContextBow();
    reinterpret_cast<CombatBehaviorContextBow*>(apThread->Stack.pBuffer + uiOff)->LoadGame(apBuffer);
    uint32_t uiFrameNew = apThread->Stack.uiSize + static_cast<uint32_t>(sizeof(CombatBehaviorThread::ObjectPtr));
    apThread->Stack.CheckBuffer(uiFrameNew);
    uint32_t uiFrameOff = apThread->Stack.uiSize;
    (&apThread->Stack.uiSize)[0] = uiFrameNew;
    CombatBehaviorThread::ObjectPtr* pSaved = reinterpret_cast<CombatBehaviorThread::ObjectPtr*>((&apThread->Stack.pBuffer)[0] + uiFrameOff);
    pSaved->CopyFrom((&apThread->ContextPtr)[0]);
    apThread->ContextPtr = CombatBehaviorThread::ObjectPtr(apThread, apThread->uiStackFrameCount - 1);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextBow_LoadGame
