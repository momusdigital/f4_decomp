// Functions of game/ai/combat/CombatBehaviorMovementRequest in the original source (src: PDB 1.10.155).
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "BSUntypedPointerHandle_21_5.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include <float.h>
#include "shared/BSTSmallArrayHeapAllocatorCore.h"
#include "shared/CombatBehaviorContextBase.h"
#include "shared/CombatStaticBlackboardMemberArray.h"
#include "shared/BGSSaveGameBuffer.h"
#include "shared/CombatPathController.h"
#include "shared/HandleManager.h"
#include "NiPointer.h"
#include "shared/CombatBehaviorStaticBlackboardBase.h"
#include "BSTSingletonImplicit.h"
#include "shared/CombatStaticBlackboard.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/CombatObjectBase.h"
#include "types/CombatObjectSaveLoadManager.h"
#include "types/CombatObjectSharedSaveLoadManager.h"
#include "types/CombatBehaviorTreeNode.h"
#include "types/BGSLoadFormBuffer.h"
#include "shared/CombatBehaviorStack.h"

// @f4 0x140882b10  game/ai/combat/CombatBehaviorMovementRequest.cpp:229
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace ns_CombatMovementRequestFollowActor_Start {
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140882b10 (function name, the locals)
// src: PDB 1.10.155 (class, struct, member, method, enumeration and layout names of the stand-in types; untouched ranges are gaps named by their offset)

class CombatPath;

// src: PDB 1.10.155 (member, the constructors, the destructor, the assignments, the conversion, the dereference, getPtr, the comparisons, Acquire and Release)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    NiPointer(T* apObject) : m_pObject(apObject) { m_pObject = Acquire(m_pObject); }
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& arPtr)
    {
        if (m_pObject != arPtr.m_pObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(arPtr.m_pObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }
    T* operator->() const { return m_pObject; }
    T* getPtr() const { return m_pObject; }
    bool operator==(const NiPointer& arPtr) const { return m_pObject == arPtr.m_pObject; }
    bool operator==(T* apObject) const { return m_pObject == apObject; }
    bool operator!=(const NiPointer& arPtr) const { return m_pObject != arPtr.m_pObject; }
    bool operator!=(T* apObject) const { return m_pObject != apObject; }

protected:
    T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    T* m_pObject;
};

// Handle-table entry stand-in, size 0x10 (gaps named by offset)
struct HandleEntry
{
    unsigned int hSndHandle_iSoundID;
    unsigned int unknown004;
    void* uiTimestamp;
};

// BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries, the handle entry table (a stand-in: its stride and the object pointer at +8 are measured, the rest is unproven)
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PDB 1.10.155 (the interface: GetSmartPointer with its parameters, both overloads)
template <class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits)
        {
            unsigned int uiIndex = aHandle.iBits & 0x1fffff;
            unsigned int uiAgeBits = aHandle.iBits & 0x3e00000;
            HandleEntry* pEntry = &BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            BSHandleRefObject* pHandleObject = static_cast<BSHandleRefObject*>(pEntry->uiTimestamp);
            T* pObject = pHandleObject ? static_cast<T*>(pHandleObject) : (T*)0;
            spSmartPointerOut = pObject;
            if (((pEntry->hSndHandle_iSoundID >> 26) & 1) == 0 || (pEntry->hSndHandle_iSoundID & 0x3e00000) != uiAgeBits || (spSmartPointerOut->NiRefObject::GetRefCount() >> 11) != uiIndex)
            {
                aHandle.iBits = 0;
                spSmartPointerOut = (T*)0;
            }
        }
        else
            spSmartPointerOut = (T*)0;
        return spSmartPointerOut != (T*)0;
    }
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// BSUntypedPointerHandle<21,5>::hNull (src: PDB 1.10.155), the empty handle: a static member the shared map does not name
extern const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > BSUntypedPointerHandle_21_5_hNull;

// src: PDB 1.10.155 (the proxy class: its constructors with their parameters and its members)
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apObject, BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahObject) : pObject(apObject), hObject(ahObject) {}
    CombatHandlePtrProxy(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahObject) : pObject(0), hObject(ahObject) {}
    CombatHandlePtrProxy(T* apObject) : pObject(apObject), hObject() {}

    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject;
};

// src: PDB 1.10.155 (class, the constructors with their parameters, the assignment, the conversions, the dereference, QObject and the members)
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy) : spObject(), pObject(arProxy.pObject)
    {
        const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject = pObject ? BSUntypedPointerHandle_21_5_hNull : arProxy.hObject;
        if (hObject.iBits)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(hObject, spObject);
            pObject = spObject;
        }
    }

    CombatHandlePtr(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahObject) : spObject()
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahObject, spObject);
    }

    CombatHandlePtr() : spObject(), pObject(0) {}

    T* operator=(T* apObject) { return pObject = apObject; }
    operator T*() const { return pObject; }
    operator T&() const { return *spObject; }
    T* operator->() const { return pObject; }
    T& operator*() const { return *pObject; }
    T* QObject() const { return pObject; }

    NiPointer<T> spObject;
    T* pObject;
};

// src: PDB 1.10.155 (class template, members, the constructor with its parameter, the conversion, Check, CheckAll, GetMasked, GetValue, QFlags, Set with its parameters, SetValue with its parameters)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) {}

    operator int() const { return Flags; }
    bool Check(int aFlags) const;
    bool CheckAll(int aFlags) const;
    int GetMasked(int aMask) const;
    int GetValue(unsigned int auiOffset, int aMask) const { return (Flags >> auiOffset) & aMask; }
    int QFlags() const;
    void Set(int aFlags, bool abValue)
    {
        if (abValue)
            Flags |= aFlags;
        else
            Flags &= ~aFlags;
    }
    void SetValue(unsigned int auiOffset, int aMask, int aValue) { Flags = (Flags & ~(aMask << auiOffset)) | ((aValue & aMask) << auiOffset); }

    T Flags;
};

// AITimer::fTimer (src: PDB 1.10.155), the current AI time: a .data float with no name in the shared map
extern float AITimer_fTimer;

// fCombatFollowTargetRetryTime's value (src: PDB 1.10.155): a .rdata float with no name in the shared map
extern float fCombatFollowTargetRetryTime_uValue_str;

// src: PDB 1.10.155 (class, members at their offsets, Reset with its parameter, the size 0x8)
class AITimer
{
public:
    void Reset(float afTargetTime)
    {
        fStartTime = AITimer_fTimer;
        fTargetTime = afTargetTime;
    }

    float fStartTime;
    float fTargetTime;
};



// src: PDB 1.10.155 (the class template over its instance, virtual slots 3 and 4, the size 0x10)
template <class TOMaker, class TMaker, class TSaveBuffer, class TLoadBuffer>
class CombatObjectT : public CombatObjectBase
{
public:
    virtual void SaveGame(TSaveBuffer*) const = 0;
    virtual void LoadGame(TLoadBuffer*) = 0;
};

// src: PDB 1.10.155 (base, the size 0x10)
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
};

// src: PDB 1.10.155 (base, the size 0x10)
class CombatSharedObject : public CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
};

// src: PDB 1.10.155 (class, the enumeration STATE with its enumerators, virtual slots 5 to 7, QState, SetState with its parameter, QPriority, SetPriority, QActive, QFinished, QCompleted, QWaiting, QFailed, QShared, the constructor and the member at its offset, the size 0x18)
class CombatMovementRequest : public CombatSharedObject
{
public:
    enum STATE
    {
        NONE = 0,
        ACTIVE = 1,
        COMPLETED = 2,
        FAILED = 3,
        WAITING = 4,
        STATE_COUNT = 5
    };

    enum PRIORITY
    {
        LOW = 0,
        MEDIUM = 1,
        HIGH = 2,
        PRIORITY_COUNT = 3
    };

    CombatMovementRequest(PRIORITY);

    virtual void SaveGame(BGSSaveGameBuffer*) const;
    virtual void LoadGame(BGSLoadGameBuffer*);
    virtual void Start();
    virtual void Update();
    virtual void Clear();

    PRIORITY QPriority() const;
    void SetPriority(PRIORITY aValue);
    STATE QState() const;
    void SetState(STATE aValue) { Flags.SetValue(29, 7, aValue); }
    bool QActive() const;
    bool QFinished() const;
    bool QCompleted() const;
    bool QWaiting() const;
    bool QFailed() const;
    bool QShared() const;

    CombatFlagsT<int> Flags;
    uint8_t unknown014[0x4];
};

// src: PDB 1.10.155 (class, members at their offsets, virtual slots 5 to 7 in the PDB's order, SetFlag with its parameters, the size 0x40)
class CombatPath : public CombatObject
{
public:
    virtual void SaveGame(BGSSaveGameBuffer*) const;
    virtual void LoadGame(BGSLoadGameBuffer*);
    virtual void Update();
    virtual void Queue();
    virtual void Start();

    void SetFlag(int aFlags, bool abValue) { Flags.Set(aFlags, abValue); }

    uint8_t unknown010[0x10];
    AITimer RetryTimer;
    AITimer WaitTimer;
    NiPointer<CombatPathController> spPathController;
    CombatFlagsT<int> Flags;
};

// src: PDB 1.10.155 (class, CreateFollowPath with its parameters)
class CombatPathUtilities
{
public:
    static CombatPath* CreateFollowPath(Actor* apActor, Actor* apTarget, float afDistance, CombatFlagsT<__int64> aParameters);
};

// src: PDB 1.10.155 (base, members at their offsets, virtual slot 5, the constructor and the size 0x30)
class CombatMovementRequestFollowActor : public CombatMovementRequest
{
public:
    CombatMovementRequestFollowActor(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, float, CombatPath*, PRIORITY);
    CombatMovementRequestFollowActor(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, float, PRIORITY);
    CombatMovementRequestFollowActor();

    virtual void Start();

    NiPointer<CombatPath> spPath;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
    float fDistance;
};

// src: PC_PDB_2019 0x140882b10
void CombatMovementRequestFollowActor::Start()
{
    CombatHandlePtr<Actor> spactor(hActor);
    CombatHandlePtr<Actor> sptarget(hTarget);

    if (spactor.spObject && sptarget.spObject)
    {
        CombatPath* pPath = spPath ? spPath.getPtr() : CombatPathUtilities::CreateFollowPath(spactor.spObject.getPtr(), sptarget.spObject.getPtr(), fDistance, 6); // Q14: an existing-or-newly-created path pointer, kept for the bytes (the PDB lists no such local); with a plain conditional assignment instead it is 332 B against 337 B
        spPath = pPath;

        spPath->RetryTimer.Reset(fCombatFollowTargetRetryTime_uValue_str);
        spPath->Flags.Set(0x10, false);
        spPath->Start();
        SetState(ACTIVE);
    }
    else
        SetState(FAILED);
}
}   // namespace ns_CombatMovementRequestFollowActor_Start
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")

// @f4 0x140882c70  game/ai/combat/CombatBehaviorMovementRequest.cpp:246
namespace ns_CombatMovementRequestFollowActor_Update {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    bool operator==(const BSPointerHandle& arOther) const { return kHandle.uiBits == arOther.kHandle.uiBits; }

    Handle kHandle;
};




// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};


// An actor held through its handle: the looked-up smart pointer and the plain pointer.
class ActorPtr
{
public:
    explicit ActorPtr(BSPointerHandle<Actor> ahActor)
    {
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActor, spActor);
        pActor = spActor;
    }
    operator Actor*() const { return pActor; }
    Actor* operator->() const { return pActor; }

    NiPointer<Actor> spActor;
    Actor* pActor;
};

// The path a movement request follows (a reference-counted object; layout after the vtable assumed).
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void Update();   // slot 5

    char cData08[0x14 - 0x08];
    int eStatus;             // 0x14

    bool IsInProgress() const { return (unsigned int)(eStatus - 1) <= 3; }
    bool IsSuccessful() const { return eStatus == 6; }
};

// src: PC_PDB_2019 (CombatMovementRequest)
class CombatMovementRequest
{
public:
    virtual ~CombatMovementRequest();

    unsigned char GetStatus() const { return (unsigned char)((iFlags >> 29) & 7); }
    void SetStatus(unsigned int auiStatus) { iFlags = (iFlags & 0x1fffffff) | (auiStatus << 29); }

    void* pData08;
    int iFlags;                         // 0x10: the status in the top 3 bits
};

// src: PC_PDB_2019 (CombatMovementRequestFollowActor, 48 bytes: spPath at 0x18, hActor at 0x20, hTarget at 0x24, fDistance at 0x28)
class CombatMovementRequestFollowActor : public CombatMovementRequest
{
public:
    virtual void Update();

    NiPointer<CombatPath> spPath;       // 0x18
    BSPointerHandle<Actor> hActor;      // 0x20
    BSPointerHandle<Actor> hTarget;     // 0x24
    float fDistance;                    // 0x28
};

// Follows the actor while it can move: updates the path and takes over its status (3 when the actor cannot be followed).
// src: PC_PDB_2019 0x140882c70
void CombatMovementRequestFollowActor::Update()
{
    ActorPtr spactor(hActor);
    if (spactor && spactor->IsMobile() && !spactor->GetMobilityCrippled())
    {
        if (GetStatus() == 1)
        {
            spPath->Update();
            int iStatus;
            if (GetStatus() == 1 && spPath->IsInProgress())
                iStatus = 1;
            else
                iStatus = spPath->IsSuccessful() + 2;
            SetStatus(iStatus);
        }
    }
    else
    {
        SetStatus(3);
    }
}
}   // namespace ns_CombatMovementRequestFollowActor_Update

// @f4 0x140883950  game/ai/combat/CombatBehaviorTree.inl:26
namespace ns_CombatBehaviorTree_AddConditionalSequenceNode_CombatBehaviorMemberFunc1 {
// CombatBehaviorTree_AddConditionalSequenceNode_CombatBehaviorMemberFunc1: creates a node with CombatBehaviorTree_CreateConditionalNode_CombatBlackboard, names it "ConditionalNode - <name>", hands it the context, and
// returns the result that CombatBehaviorTree_AddNode fills from the name and the context. The node, its creator, the context and
// the result are private stand-ins in own words; BSFixedString's constructor and destructor and FormatTextBuffer are
// bound by name; the format text is a shared global.

class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();

    void BSFixedString_operator_assign_2(const BSFixedString& other);   // assignment

    uint8_t unknown000[0x8];
};

struct CombatBehaviorTreeNode
{
    uint8_t unknown000[0x8];
    BSFixedString Name;
};

class Result;
class Creator;
class Context;

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
extern const char str_ConditionalNode_s[];   // "ConditionalNode - %s"
CombatBehaviorTreeNode* CombatBehaviorTree_CreateConditionalNode_CombatBlackboard(Creator* creator, int unknown);
void CombatBehaviorTreeNode_AddChild(CombatBehaviorTreeNode* node, Context* context);
void CombatBehaviorTree_AddNode(Result* result, const char* name, Context* context);

Result* CombatBehaviorTree_AddConditionalSequenceNode_CombatBehaviorMemberFunc1(Result* result, const char* apName, Creator* arCondition, Context* apNode)
{
    CombatBehaviorTreeNode* node = CombatBehaviorTree_CreateConditionalNode_CombatBlackboard(arCondition, 0);
    char pname[0x104];
    FormatTextBuffer(pname, sizeof(pname), str_ConditionalNode_s, apName);
    node->Name.BSFixedString_operator_assign_2(BSFixedString(pname));
    CombatBehaviorTreeNode_AddChild(node, apNode);
    CombatBehaviorTree_AddNode(result, apName, apNode);
    return result;
}
}   // namespace ns_CombatBehaviorTree_AddConditionalSequenceNode_CombatBehaviorMemberFunc1

// @f4 0x1408859f0  game/ai/combat/CombatBehaviorTreeNode.inl:260
namespace ns_CombatBehaviorTreeCreateContextNode_Enter_CombatBehaviorContextMovementRequest {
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
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Puts a copy of value on top of the stack.  src: reasoned
    template <class T>
    void Push(const T& value)
    {
        uint32_t newSize = size + sizeof(T);
        CombatBehaviorStack_CheckBuffer(newSize);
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
    void CombatBehaviorThread_Descend_uint(uint32_t child);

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
class CombatBehaviorContextMovementRequest;

// src: modding community (Buffout 4 PDB)

typedef CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMovementRequest, CombatBehaviorContextBase> ContextBlackboard;


// The singleton holding the context's blackboard layout.  src: modding community (Buffout 4 PDB)
template <>
class BSTSingletonImplicit<CombatStaticBlackboardMemberArray<ContextBlackboard> > {
public:
    // BSTSingletonImplicit<CombatStaticBlackboardMemberArray<...CombatBehaviorContextMovementRequest...>>::QInstance(void)  // src: modding
    // community (Buffout 4 PDB)
    static CombatStaticBlackboardMemberArray<ContextBlackboard>* BSTSingletonImplicit_QInstance_CombatBehaviorContextMovementRequest();
    static CombatStaticBlackboardMemberArray<ContextBlackboard>* QInstance() { return BSTSingletonImplicit_QInstance_CombatBehaviorContextMovementRequest(); }
};


// The context CombatBehaviorContextMovementRequest behaviors run in.  src: RTTI (name); layout src: reasoned (8 bytes)
class CombatMovementRequest;
class CombatBehaviorContextMovementRequest : public CombatStaticBlackboard<ContextBlackboard> {
public:
    CombatBehaviorContextMovementRequest() : object(0) {}

    // Nothing to do here for this context.  src: reasoned
    void Enter() {}
    // Nothing to do here for this context.  src: reasoned
    void Update() {}

    CombatMovementRequest* object;  // src: reasoned (cleared by the constructor)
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
                thread->CombatBehaviorThread_Descend_uint(0);
            }
        }
    }
};

// Makes the context object (and room for its blackboard) on top of the thread's stack, then enters the context.
// src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMovementRequest>::Enter(CombatBehaviorThread* thread)
{
    uint32_t dataSize = (BSTSingletonImplicit<CombatStaticBlackboardMemberArray<ContextBlackboard> >::QInstance()->dataSize + 3) & ~3u;
    uint32_t newSize = thread->stack.size + ((dataSize + sizeof(CombatBehaviorContextMovementRequest) + 3) & ~3u);
    thread->stack.CombatBehaviorStack_CheckBuffer(newSize);
    CombatBehaviorStack::ObjectPtr object = { &thread->stack, thread->stack.size };
    thread->stack.size = newSize;
    new (thread->stack.buffer + object.offset) CombatBehaviorContextMovementRequest();
    EnterContext(thread, object);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_Enter_CombatBehaviorContextMovementRequest

// @f4 0x1408864f0  game/ai/combat/CombatBehaviorTreeNode.inl:367
namespace ns_CombatBehaviorTreeCreateContextNode_LoadGame_CombatBehaviorContextMovementRequest {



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
class CombatBehaviorContextMovementRequest : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMovementRequest, CombatBehaviorContextBase> > {
public:
    CombatSmartPtr<CombatSharedObject> spObj;
    __forceinline CombatBehaviorContextMovementRequest() : spObj() {}
    __forceinline void LoadGame(BGSLoadFormBuffer* apBuffer) {
        CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMovementRequest, CombatBehaviorContextBase> >::LoadGame(apBuffer);
        spObj.Set(CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apBuffer));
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

// src: PC_PDB_2019 0x1408864f0
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMovementRequest>::LoadGame(
    CombatBehaviorThread* apThread, BGSLoadFormBuffer* apBuffer) const
{
    uint32_t uiBBSize = (GetSingletonArray()->uiDataSize + 3) & ~3U;
    uint32_t uiOldOff = apThread->Stack.uiSize;
    uint32_t uiNewSize = uiOldOff + ((uiBBSize + static_cast<uint32_t>(5) + 3) & ~3U);
    apThread->Stack.CheckBuffer(uiNewSize);
    uint32_t uiOff = apThread->Stack.uiSize;
    apThread->Stack.uiSize = uiNewSize;
    new (apThread->Stack.pBuffer + uiOff) CombatBehaviorContextMovementRequest();
    reinterpret_cast<CombatBehaviorContextMovementRequest*>(apThread->Stack.pBuffer + uiOff)->LoadGame(apBuffer);
    uint32_t uiFrameNew = apThread->Stack.uiSize + static_cast<uint32_t>(sizeof(CombatBehaviorThread::ObjectPtr));
    apThread->Stack.CheckBuffer(uiFrameNew);
    uint32_t uiFrameOff = apThread->Stack.uiSize;
    (&apThread->Stack.uiSize)[0] = uiFrameNew;
    CombatBehaviorThread::ObjectPtr* pSaved = reinterpret_cast<CombatBehaviorThread::ObjectPtr*>((&apThread->Stack.pBuffer)[0] + uiFrameOff);
    pSaved->CopyFrom((&apThread->ContextPtr)[0]);
    apThread->ContextPtr = CombatBehaviorThread::ObjectPtr(apThread, apThread->uiStackFrameCount - 1);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_LoadGame_CombatBehaviorContextMovementRequest

// @f4 0x140886650  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementRequest_LoadGame {





// src: PC_PDB_2019 (CombatSharedObject)
class CombatSharedObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatMovementRequest)
class CombatMovementRequest : public CombatSharedObject {
};

// src: PC_PDB_2019 (CombatObjectSharedSaveLoadManager)

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// The stack of behavior objects of one behavior thread.  src: PC_PDB_2019 CombatBehaviorStack
class CombatBehaviorStack {
public:
    // A position on the stack.  src: PC_PDB_2019 CombatBehaviorStack::ObjectPtr
    class ObjectPtr {
    public:
        const CombatBehaviorStack* pStack;
        uint32_t uiPosition;
    };

    void CheckBuffer(uint32_t auiSize);

    template <class T>
    ObjectPtr Allocate()
    {
        uint32_t newSize = uiSize + sizeof(T);
        CheckBuffer(newSize);
        ObjectPtr result;
        result.pStack = this;
        result.uiPosition = uiSize;
        uiSize = newSize;
        new (pBuffer + result.uiPosition) T();
        return result;
    }

    unsigned char* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

class CombatBehaviorTreeNode;

// A BSTTuple<const CombatBehaviorTreeNode*, unsigned int>.  src: PC_PDB_2019 BSTTuple
struct Unknown_FrameTuple {
    const CombatBehaviorTreeNode* first;
    uint32_t second;
};

// A BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>.  src: PC_PDB_2019 BSTSmallArray
class Unknown_FrameArray {
public:
    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        Unknown_FrameTuple* heap;
        Unknown_FrameTuple local[16];
    };
    BSTArrayBase base;
};

// A thread running a combat behavior tree.  src: PC_PDB_2019 CombatBehaviorThread
class CombatBehaviorThread {
public:
    template <class T>
    T* GetCurrentObject()
    {
        return reinterpret_cast<T*>(Stack.pBuffer + uiStackPosition);
    }

    CombatBehaviorStack Stack;
    Unknown_FrameArray StackFrameArray;
    uint32_t uiStackPosition;

    void Abort();
};

// The behavior thread of the current OS thread.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// A node of a combat behavior tree.  src: PC_PDB_2019 CombatBehaviorTreeNode
class CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeNode();
    virtual void LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const;
};

// A tree node that keeps an object of type T on the thread's stack.  src: PC_PDB_2019 CombatBehaviorTreeNodeObjectBase
template <class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
public:
    virtual void LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const;
};

// The behavior context action base of a movement request.  src: PC_PDB_2019 (CombatBehaviorContextAction<CombatBehaviorContextMovementRequest>)
class Unknown_ContextAction {
};

// A behavior that keeps a combat movement request.  src: PC_PDB_2019 CombatBehaviorMovementRequest
class CombatBehaviorMovementRequest : public Unknown_ContextAction {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
    {
        spRequest = static_cast<CombatMovementRequest*>(CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
        if (!spRequest) {
            CombatBehaviorController_pCurrentThread->Abort();
        }
    }

    NiPointer<CombatMovementRequest> spRequest;
};

// Rebuilds the behavior's object on the thread's stack and reads it from a save game.  src: PC_PDB_2019 0x140886650
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorMovementRequest>::LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const
{
    apThread->Stack.Allocate<CombatBehaviorMovementRequest>();
    apThread->GetCurrentObject<CombatBehaviorMovementRequest>()->LoadGame(apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMovementRequest_LoadGame
