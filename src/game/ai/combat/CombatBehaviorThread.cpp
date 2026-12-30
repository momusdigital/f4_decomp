// Functions of game/ai/combat/CombatBehaviorThread in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <new>
#include <cstdint>
#include <intrin.h>
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "BSFixedString.h"
#include "shared/BGSLoadFormData.h"
#include "BSTArray_inst.h"
#include "BSTSingletonImplicit.h"
#include "shared/CombatBehaviorStack.h"
#include "TESForm.h"
#include "types/CombatBehaviorTreeNode.h"
#include "types/CombatController.h"
#include "types/CombatBehaviorController.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/CombatBehaviorThread.h"

// @f4 0x1410c7670  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorThread_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorThread_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatBehaviorThread_lambda_3917b636_operator_call

// @f4 0x1410c76c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorThread_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorThread_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_CombatBehaviorThread_lambda_4b841932_operator_call

// @f4 0x1410c7710  game/ai/combat/CombatBehaviorThread.cpp:29
namespace ns_CombatBehaviorThread_ctor {
class CombatBehaviorController;

void BSTArrayBase_ctor(BSTArrayBase* apArray);     // BSTArrayBase::BSTArrayBase

template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    union {
        void* heap;
        char local[N];
    };
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase {
public:
    BSTSmallArray()
    {
        this->capacity = 0x80000000;
        BSTArrayBase_ctor(this);
    }
};

template <class A, class B>
struct BSTTuple {
    A first;
    B second;
};

class CombatBehaviorStack {
public:
    CombatBehaviorStack() : pBuffer(0), uiSize(0) {}

    void* pBuffer;
    uint64_t uiSize;
};

template <class T>
class CombatFlagsT {
public:
    CombatFlagsT() : iFlags(0) {}

    T iFlags;
};

class CombatBehaviorController {
public:
    uint8_t ResourceMap[0x30];
    uint8_t ThreadArray[0x18];
    uint8_t CurrentThreadStack[0x18];
    class CombatBehaviorThread* pDefaultThread;     // 0x60
    CombatController* pCombatController;                        // 0x68
    uint32_t uiNextThreadID;                        // 0x70

    uint32_t GetNextThreadID() { return uiNextThreadID++; }
};

class CombatBehaviorThread {
public:
    enum STATUS { STATUS_NONE = 0 };
    enum STATE { STATE_NONE = 0, STATE_READY = 2 };

    struct ObjectPtr {
        ObjectPtr() : pObject(0), uiType(0) {}

        void* pObject;
        uint32_t uiType;
    };

    CombatBehaviorThread(CombatBehaviorController* apController, CombatBehaviorThread* apParentThread);
    void AddChildThread(CombatBehaviorThread* apThread);

    CombatBehaviorStack Stack;                                                      // 0x000
    BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16> StackFrameArray;    // 0x010
    uint32_t uiStackPosition;                                                       // 0x120
    ObjectPtr ContextPtr;                                                           // 0x128
    const CombatBehaviorTreeNode* pCurrentNode;                                     // 0x138
    const CombatBehaviorTreeNode* pPreviousNode;                                    // 0x140
    STATUS eStatus;                                                                 // 0x148
    STATE eState;                                                                   // 0x14c
    CombatFlagsT<int> Flags;                                                        // 0x150
    uint32_t uiThreadID;                                                            // 0x154
    CombatBehaviorController* pController;                                          // 0x158
    CombatBehaviorThread* pParentThread;                                            // 0x160
    BSTSmallArray<CombatBehaviorThread*, 4> ChildThreadArray;                       // 0x168
};

// src: PC_PDB_2019 0x1410c7710
CombatBehaviorThread::CombatBehaviorThread(CombatBehaviorController* apController, CombatBehaviorThread* apParentThread)
    : uiStackPosition(0),
      pCurrentNode(0),
      pPreviousNode(0),
      eStatus(STATUS_NONE),
      eState(STATE_READY),
      pController(apController),
      pParentThread(apParentThread)
{
    uiThreadID = apController->GetNextThreadID();
    if (pParentThread) {
        pParentThread->AddChildThread(this);
        ContextPtr = pParentThread->ContextPtr;
    }
}
}   // namespace ns_CombatBehaviorThread_ctor

// @f4 0x1410c7810  game/ai/combat/CombatBehaviorThread.cpp:40
namespace ns_CombatBehaviorThread_dtor {
// src: PC_PDB_2019 0x1410c7810
// Small arrays keep their elements inline when bit 31 of the capacity is set;
// otherwise the field at +8 is a pointer to the heap block.  src: RTTI
class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t capacityAndFlags;
    uint32_t reserved;
    union {
        void* heapData;
        uint8_t inlineData[32];
    };
};

// src: RTTI
template <uint32_t InlineBytes>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
};

// src: RTTI
template <class T, class Allocator>
class BSTArray : public Allocator {
public:
    void Remove(uint32_t index, uint32_t count);

    BSTArrayBase base;
};

class CombatBehaviorStack {
public:
    void* data;
    uint8_t rest[8];
};

class FrameArray {
public:
    BSTSmallArrayHeapAllocatorCore allocator;
    uint8_t remainingInline[0xE0];
    BSTArrayBase base;
    uint8_t padding[4];
};


// src: PC_PDB_2019 0x1410c7810
class CombatBehaviorThread {
public:
    ~CombatBehaviorThread();

    CombatBehaviorStack Stack;
    FrameArray StackFrameArray;
    uint32_t uiStackPosition;
    uint8_t gap[0x34];
    CombatBehaviorController* pController;
    CombatBehaviorThread* pParentThread;
    BSTArray<CombatBehaviorThread*, BSTSmallArrayHeapAllocator<32> > ChildThreadArray;
};


struct MemoryManagerInit : MemoryManager {
    static void Init(char* buffer, uint32_t* fence) { UpdateInitState(buffer, fence); }
};

extern "C" {
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void BSTArrayBase_dtor(void* base);
}

CombatBehaviorThread::~CombatBehaviorThread()
{
    CombatBehaviorThread* parent = pParentThread;
    if (parent) {
        BSTArray<CombatBehaviorThread*, BSTSmallArrayHeapAllocator<32> >& children = parent->ChildThreadArray;
        uint32_t index = 0xFFFFFFFFu;
        for (uint32_t i = 0; i < children.base.size && index == 0xFFFFFFFFu; ++i) {
            CombatBehaviorThread** elements = (children.capacityAndFlags & 0x80000000u)
                ? reinterpret_cast<CombatBehaviorThread**>(children.inlineData)
                : reinterpret_cast<CombatBehaviorThread**>(children.heapData);
            if (elements[i] == this)
                index = i;
        }
        if (index != 0xFFFFFFFFu)
            children.Remove(index, 1);
    }

    BSTArray<CombatBehaviorThread*, BSTSmallArrayHeapAllocator<32> >& children = ChildThreadArray;
    if ((children.capacityAndFlags & 0x80000000u) ? children.inlineData
                                                   : children.heapData) {
        children.Deallocate();
        children.base.size = 0;
    }
    BSTArrayBase_dtor(&children.base);

    FrameArray& frames = this->StackFrameArray;
    if ((frames.allocator.capacityAndFlags & 0x80000000u) ? frames.allocator.inlineData
                                                           : frames.allocator.heapData) {
        frames.allocator.Deallocate();
        frames.base.size = 0;
    }
    BSTArrayBase_dtor(&frames.base);

    void* stack = Stack.data;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManagerInit::Init(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Deallocate(stack, false);
}
}   // namespace ns_CombatBehaviorThread_dtor

// @f4 0x1410c7930  game/ai/combat/CombatBehaviorThread.cpp:59
namespace ns_CombatBehaviorThread_StartUpdate {


// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData
{
};

// src: symbol map (SaveGameWarning)
void SaveGameWarning(const char* format, ...);

// src: symbol map (BSTSmallArrayHeapAllocator<N>); the local buffer is used while bit 31 of the capacity word is set
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t m_capacity;        // 00
    union {
        void* m_heap;
        uint8_t m_local[N];
    };                          // 08
};


// src: symbol map (BSTSmallArray<T, N>)
template <class T, uint32_t N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
public:
    T* GetData() const { return (this->m_capacity & 0x80000000) != 0 ? (T*)this->m_local : (T*)this->m_heap; }
    T& operator[](uint32_t index) const { return GetData()[index]; }
};

// src: symbol map (BSTTuple<T1, T2>)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// src: symbol map (CombatFlagsT<T>)
template <class T>
class CombatFlagsT
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (bit index test)
    bool IsFlagSet(uint32_t bit) const { return (m_flags & (1 << bit)) != 0; }
    // src: reasoned name
    void ClearFlag(uint32_t bit) { m_flags &= ~(1 << bit); }

    T m_flags;
};

class CombatBehaviorThread;

// src: RTTI (CombatBehaviorTreeNode)
class CombatBehaviorTreeNode
{
public:
    virtual ~CombatBehaviorTreeNode();
    virtual void GetName();
    virtual void Enter();
    virtual void Exit();
    virtual void Update();
    virtual void Abort();
    virtual void SaveGame();
    // src: reasoned name (slot 7, loads the node's state for the thread)
    virtual void LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer) const;
    virtual void Validate();
    virtual void GetType();
    // src: reasoned name (slot 10, updates the context object the node keeps on the thread's stack)
    virtual void UpdateContext(CombatBehaviorThread* thread, void* context) const;

    CombatBehaviorTreeNode* FindChild(const BSFixedString& name) const;

    BSFixedString Name;                 // 08
    CombatBehaviorTreeNode* pParent;    // 10
};

// src: symbol map (CombatBehaviorTreeManager)
class CombatBehaviorTreeManager
{
public:
    CombatBehaviorTreeNode* FindRootNode(const BSFixedString& name) const;
};


// src: symbol map (CombatBehaviorController)
class CombatBehaviorController
{
public:
    void QueueThread(CombatBehaviorThread* thread);
    void RemoveThread(CombatBehaviorThread* thread);
};

// the TLS slot that holds the behavior thread being loaded or run (real name unknown)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;


// src: PC_PDB_2019 (CombatBehaviorThread)
class CombatBehaviorThread
{
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    // src: PC_PDB_2019 (CombatBehaviorThread::ObjectPtr)
    struct ObjectPtr
    {
        // src: reasoned name (the thread whose stack holds the object)
        CombatBehaviorThread* pThread;      // 00
        // src: reasoned name (the stack frame of the object)
        uint32_t uiFrame;                   // 08

        // src: reasoned name (the node that owns the object)
        const CombatBehaviorTreeNode* GetNode() const { return pThread->StackFrameArray[uiFrame].first; }
        // src: reasoned name (the object's memory on the thread's stack)
        void* GetObject() const { return pThread->Stack.pBuffer + pThread->StackFrameArray[uiFrame].second; }
    };

    bool StartUpdate();

    CombatBehaviorStack Stack;                                                  // 00
    BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, uint32_t>, 16> StackFrameArray; // 10
    uint32_t uiStackPosition;                                                   // 120
    ObjectPtr ContextPtr;                                                       // 128
    const CombatBehaviorTreeNode* pCurrentNode;                                 // 138
    const CombatBehaviorTreeNode* pPreviousNode;                                // 140
    uint32_t eStatus;                                                           // 148
    uint32_t eState;                                                            // 14c
    CombatFlagsT<int> Flags;                                                    // 150
    uint32_t uiThreadID;                                                        // 154
    CombatBehaviorController* pController;                                      // 158
    CombatBehaviorThread* pParentThread;                                        // 160
    BSTSmallArray<CombatBehaviorThread*, 4> ChildThreadArray;                   // 168
};

// src: PC_PDB_2019 0x1410c7930
bool CombatBehaviorThread::StartUpdate()
{
    const bool update = (Flags.m_flags & 3) == 0;
    Flags.ClearFlag(2);
    CombatBehaviorThread* context = ContextPtr.pThread;
    if (update && context && !context->Flags.IsFlagSet(2) && context->eStatus != ::CombatBehaviorThread::ABORTED) {
        ContextPtr.GetNode()->UpdateContext(context, ContextPtr.GetObject());
        context->Flags.m_flags |= context->eStatus == ::CombatBehaviorThread::ABORTED ? 0xc : 4;
    }
    return update;
}
}   // namespace ns_CombatBehaviorThread_StartUpdate

// @f4 0x1410c79f0  game/ai/combat/CombatBehaviorThread.cpp:80
namespace ns_CombatBehaviorThread_Update {
class BGSSaveFormBuffer;
class BGSLoadFormBuffer;
class CombatBehaviorController;


enum MEM_CONTEXT
{
    MC_AI_COMBAT = 0x71
};

extern __declspec(thread) MEM_CONTEXT etMemContextS;


class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
        : iOldMemContext(etMemContextS)
    {
        etMemContextS = memContext;
    }

    ~AutoMemContext()
    {
        etMemContextS = iOldMemContext;
    }

    MEM_CONTEXT iOldMemContext;
};


template <class TFirst, class TSecond>
struct BSTTuple
{
    BSTTuple() {}
    BSTTuple(const TFirst& arFirst, const TSecond& arSecond) : First(arFirst), Second(arSecond) {}
    BSTTuple(const BSTTuple& arOther) : First(arOther.First), Second(arOther.Second) {}
    BSTTuple& operator=(const BSTTuple& arOther)
    {
        First = arOther.First;
        Second = arOther.Second;
        return *this;
    }

    TFirst First;
    TSecond Second;
};

class BSTSmallArrayHeapAllocatorCore
{
public:
    void Initialize()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }

    unsigned int QAllocSize() const { return uiAllocSize; }

    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }

    void Deallocate();

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};


template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() { ExtendedBuffer.Core.Initialize(); }

    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    void Deallocate() { ExtendedBuffer.Core.Deallocate(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

    unsigned int QSize() const { return size; }

    void RemoveLast() { --size; }
    bool QEmpty() const { return size == 0; }   // src: reasoned
    T& QLast() { return (*this)[size - 1]; }   // src: reasoned

    template <class TFirst, class TSecond>
    unsigned int Add(TFirst aP0, TSecond aP1);
};


template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
public:
    BSTSmallArray() {}
};



class CombatBehaviorThread;


class CombatBehaviorTreeNode
{
public:
    CombatBehaviorTreeNode();

    virtual ~CombatBehaviorTreeNode();
    virtual const BSFixedString& GetName() const;
    virtual void Enter(CombatBehaviorThread*) const;
    virtual void Exit(CombatBehaviorThread*) const;
    virtual void Update(CombatBehaviorThread* apThread) const;
    virtual void Abort(CombatBehaviorThread* apThread) const;
    virtual void SaveGame(CombatBehaviorThread*, BGSSaveFormBuffer*) const;
    virtual void LoadGame(CombatBehaviorThread*, BGSLoadFormBuffer*) const;
    virtual bool Validate(const CombatBehaviorTreeNode*) const;
    virtual const BSFixedString& GetType() const = 0;

    uint8_t unknown008[0x20];
};


template <class T>
class CombatFlagsT
{
public:
    bool Check(int aFlags) const { return (Flags & aFlags) != 0; }

    T Flags;
};

class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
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
        ASCENDING = 0,
        UPDATING = 1,
        DESCENDING = 2,
        RESTARTING = 3
    };

    enum FLAGS
    {
        PAUSED = 1,
        SUSPENDED = 2,
        CONTEXT_UPDATED = 4,
        CONTEXT_ABORTED = 8
    };

    bool QFlag(int aFlags) const { return Flags.Check(aFlags); }

    bool Update() throw();
    void Ascend();
    void Resume();

    CombatBehaviorStack Stack;
    BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16> StackFrameArray;
    unsigned int uiStackPosition;
    uint32_t unknown124;
    ObjectPtr ContextPtr;
    const CombatBehaviorTreeNode* pCurrentNode;
    const CombatBehaviorTreeNode* pPreviousNode;
    STATUS eStatus;
    STATE eState;
    CombatFlagsT<int> Flags;
    unsigned int uiThreadID;
    CombatBehaviorController* pController;
    CombatBehaviorThread* pParentThread;
    BSTSmallArray<CombatBehaviorThread*, 4> ChildThreadArray;
};


// src: PC_PDB_2019 0x1410c79f0
bool CombatBehaviorThread::Update() throw()
{
    AutoMemContext memContext(MC_AI_COMBAT, false, __FILE__, __LINE__);

    if (eState == DESCENDING && eStatus != ABORTED)
    {
        uiStackPosition = Stack.uiSize;
        StackFrameArray.Add(pCurrentNode, uiStackPosition);
        eState = UPDATING;
        pCurrentNode->Enter(this);
    }

    if (eState == UPDATING && !QFlag(PAUSED | SUSPENDED))
    {
        if (eStatus != ABORTED)
            pCurrentNode->Update(this);
        else
            pCurrentNode->Abort(this);
    }

    bool bRestarting = eState == RESTARTING;

    if (eState == ASCENDING || bRestarting)
    {
        eState = UPDATING;
        pPreviousNode->Exit(this);

        StackFrameArray.RemoveLast();
        uiStackPosition = !StackFrameArray.QEmpty() ? StackFrameArray.QLast().Second : 0;

        if (bRestarting)
        {
            const CombatBehaviorTreeNode* pRestartNode = pPreviousNode;
            eState = DESCENDING;
            pPreviousNode = pCurrentNode;
            pCurrentNode = pRestartNode;
        }
    }
    else if (eState == DESCENDING && eStatus == ABORTED)
    {
        Ascend();
        eState = UPDATING;
    }
    else if (eState == UPDATING)
    {
        pPreviousNode = pCurrentNode;
    }

    if (StackFrameArray.QSize() == 0 && !bRestarting)
    {
        pCurrentNode = 0;
        if (pParentThread)
            pParentThread->Resume();
    }

    return pCurrentNode == pPreviousNode || pCurrentNode == 0 || bRestarting;
}
}   // namespace ns_CombatBehaviorThread_Update

// @f4 0x1410c7be0  game/ai/combat/CombatBehaviorThread.cpp:133
void CombatBehaviorThread_Ascend(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x138);
    if (!(value1 == 0)) {
        *reinterpret_cast<uint64_t*>(self + 0x140) = value1;
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1 + 0x10);
        *reinterpret_cast<uint32_t*>(self + 0x14c) = 0;
        *reinterpret_cast<uint64_t*>(self + 0x138) = value3;
    }
}

// @f4 0x1410c7c10  game/ai/combat/CombatBehaviorThread.cpp:145
namespace ns_CombatBehaviorThread_Ascend_CombatBehaviorTreeNode {
struct CombatBehaviorThread;

struct CombatBehaviorThread
{
	char pad00[0x138];
	unsigned __int64 pCurrentNode;
	unsigned __int64 pPreviousNode;
	char pad148[0x4];
	unsigned int eState;
    void Ascend(unsigned __int64 auiArg1);
};

void CombatBehaviorThread::Ascend(unsigned __int64 apNode)
{
	unsigned __int64 u1382 = pCurrentNode;
	eState = 0;
	pCurrentNode = apNode;
	pPreviousNode = u1382;
}
}   // namespace ns_CombatBehaviorThread_Ascend_CombatBehaviorTreeNode

// @f4 0x1410c7c40  game/ai/combat/CombatBehaviorThread.cpp:154
struct CombatBehaviorThread_Descend_uint_Struct {
    uint8_t unk00[0x138];
    void* unk138;
    void* unk140;
    uint32_t unk148;
    uint32_t unk14c;
};

extern "C" void CombatBehaviorThread_Descend_uint(CombatBehaviorThread_Descend_uint_Struct* self, uint32_t index)
{
    void* p = self->unk138;

    if (p != nullptr)
    {
        self->unk140 = p;
        void** array = *reinterpret_cast<void***>(reinterpret_cast<uintptr_t>(p) + 0x18);
        self->unk138 = array[index];
        self->unk14c = 2;
    }
}

// @f4 0x1410c7c80  game/ai/combat/CombatBehaviorThread.cpp:166
namespace ns_CombatBehaviorThread_Descend_CombatBehaviorTreeNode {
struct CombatBehaviorThread;

struct CombatBehaviorThread
{
	char pad00[0x138];
	unsigned __int64 pCurrentNode;
	unsigned __int64 pPreviousNode;
	char pad148[0x4];
	unsigned int eState;
    void Descend(unsigned __int64 auiArg1);
};

void CombatBehaviorThread::Descend(unsigned __int64 apNode)
{
	unsigned __int64 u1382 = pCurrentNode;
	eState = 2;
	pCurrentNode = apNode;
	pPreviousNode = u1382;
}
}   // namespace ns_CombatBehaviorThread_Descend_CombatBehaviorTreeNode

// @f4 0x1410c7cb0  game/ai/combat/CombatBehaviorThread.cpp:174
struct CombatBehaviorThread_Restart_Struct {
    uint8_t unk000[0x138];
    void* unk138;
    void* unk140;
    uint8_t unk148[0x4];
    uint32_t unk14c;
};

extern "C" void CombatBehaviorThread_Restart(CombatBehaviorThread_Restart_Struct* self)
{
    void* p = self->unk138;
    if (p != nullptr) {
        self->unk140 = p;
        void* next = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x10);
        self->unk14c = 0;
        self->unk138 = next;
    }
    self->unk14c = 3;
}

// @f4 0x1410c7cf0  game/ai/combat/CombatBehaviorThread.cpp:182
struct TargetStruct
{
    uint8_t unk00[0x138];
    void* unk138;
    uint64_t unk140;
};

struct CompareStruct
{
    uint8_t unk00[0x10];
    uint64_t unk10;
};

extern "C" bool CombatBehaviorThread_GetInitialUpdate(TargetStruct* self)
{
    CompareStruct* comp = (CompareStruct*)self->unk138;
    if (comp != nullptr)
    {
        if (comp->unk10 == self->unk140)
        {
            return true;
        }
    }

    return false;
}

// @f4 0x1410c7d20  game/ai/combat/CombatBehaviorThread.cpp:189
namespace ns_CombatBehaviorThread_GetAscendingUpdate {
struct CombatBehaviorThread;
struct CombatBehaviorTreeNode;

struct CombatBehaviorThread
{
	char pad00[0x138];
	unsigned __int64 pCurrentNode;
	CombatBehaviorTreeNode* pPreviousNode;
    unsigned char GetAscendingUpdate();
};

struct CombatBehaviorTreeNode
{
	char pad00[0x10];
	unsigned __int64 pParent;
};

unsigned char CombatBehaviorThread::GetAscendingUpdate()
{
	unsigned __int64 u1382 = pCurrentNode;
	if (u1382)
	{
	CombatBehaviorTreeNode* p1402 = pPreviousNode;
	if (p1402)
	{
	if (u1382 == p1402->pParent)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace ns_CombatBehaviorThread_GetAscendingUpdate

// @f4 0x1410c7d50  game/ai/combat/CombatBehaviorThread.cpp:197
namespace ns_CombatBehaviorThread_CheckParent {
struct CombatBehaviorThread
{
    uint8_t unknown000[0x160];
    CombatBehaviorThread* pParentThread;
    bool CheckParent(const CombatBehaviorThread* target);
};

bool CombatBehaviorThread::CheckParent(const CombatBehaviorThread* apThread)
{
    CombatBehaviorThread* current = pParentThread;
    if (current != 0)
    {
        do
        {
            if (current == apThread)
                break;
            current = current->pParentThread;
        } while (current != 0);
    }
    return current == apThread;
}
}   // namespace ns_CombatBehaviorThread_CheckParent

// @f4 0x1410c7d80  game/ai/combat/CombatBehaviorThread.cpp:209
inline bool HasBehaviorAncestor(const void *node, const void *ancestor) {
  const uint8_t *current = *reinterpret_cast<const uint8_t *const *>(
      static_cast<const uint8_t *>(node) + 0x160);
  while (current && current != ancestor)
    current = *reinterpret_cast<const uint8_t *const *>(current + 0x160);
  return current == ancestor;
}

// src: reasoned relation between behavior nodes and their ancestor chains.
bool AreBehaviorNodesRelated(const void *first, const void *second) {
  if (second == first || HasBehaviorAncestor(first, second) ||
      HasBehaviorAncestor(second, first))
    return true;
  return false;
}

// @f4 0x1410c7de0  game/ai/combat/CombatBehaviorThread.cpp:217
namespace ns_CombatBehaviorThread_Resume {


// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData
{
};

// src: symbol map (SaveGameWarning)
void SaveGameWarning(const char* format, ...);

// src: symbol map (BSTSmallArrayHeapAllocator<N>); the local buffer is used while bit 31 of the capacity word is set
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t m_capacity;        // 00
    union {
        void* m_heap;
        uint8_t m_local[N];
    };                          // 08
};


// src: symbol map (BSTSmallArray<T, N>)
template <class T, uint32_t N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// src: symbol map (BSTTuple<T1, T2>)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// src: symbol map (CombatFlagsT<T>)
template <class T>
class CombatFlagsT
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (bit index test)
    bool IsFlagSet(uint32_t bit) const { return (m_flags & (1 << bit)) != 0; }
    // src: reasoned name
    void ClearFlag(uint32_t bit) { m_flags &= ~(1 << bit); }

    T m_flags;
};

class CombatBehaviorThread;

// src: RTTI (CombatBehaviorTreeNode)
class CombatBehaviorTreeNode
{
public:
    virtual ~CombatBehaviorTreeNode();
    virtual void GetName();
    virtual void Enter();
    virtual void Exit();
    virtual void Update();
    virtual void Abort();
    virtual void SaveGame();
    // src: reasoned name (slot 7, loads the node's state for the thread)
    virtual void LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer) const;

    CombatBehaviorTreeNode* FindChild(const BSFixedString& name) const;

    BSFixedString Name;                 // 08
    CombatBehaviorTreeNode* pParent;    // 10
};

// src: symbol map (CombatBehaviorTreeManager)
class CombatBehaviorTreeManager
{
public:
    CombatBehaviorTreeNode* FindRootNode(const BSFixedString& name) const;
};


// src: symbol map (CombatBehaviorController)
class CombatBehaviorController
{
public:
    void QueueThread(CombatBehaviorThread* thread);
    void RemoveThread(CombatBehaviorThread* thread);
};

// the TLS slot that holds the behavior thread being loaded or run (real name unknown)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;


// src: PC_PDB_2019 (CombatBehaviorThread)
class CombatBehaviorThread
{
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    void Resume();

    CombatBehaviorStack Stack;                                                  // 00
    BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, uint32_t>, 16> StackFrameArray; // 10
    uint32_t uiStackPosition;                                                   // 120
    uint8_t ContextPtr[0x10];                                                   // 128
    const CombatBehaviorTreeNode* pCurrentNode;                                 // 138
    const CombatBehaviorTreeNode* pPreviousNode;                                // 140
    uint32_t eStatus;                                                           // 148
    uint32_t eState;                                                            // 14c
    CombatFlagsT<int> Flags;                                                    // 150
    uint32_t uiThreadID;                                                        // 154
    CombatBehaviorController* pController;                                      // 158
    CombatBehaviorThread* pParentThread;                                        // 160
    uint8_t ChildThreadArray[0x198 - 0x168];                                    // 168
};

// src: PC_PDB_2019 0x1410c7de0
void CombatBehaviorThread::Resume()
{
    if (Flags.IsFlagSet(0) || CombatBehaviorController_pCurrentThread != this) {
        Flags.ClearFlag(0);
        if (!Flags.IsFlagSet(1))
            pController->QueueThread(this);
    }
}
}   // namespace ns_CombatBehaviorThread_Resume

// @f4 0x1410c7e40  game/ai/combat/CombatBehaviorThread.cpp:229
namespace ns_CombatBehaviorThread_Abort {
uint64_t CombatBehaviorController_QueueThread(uint64_t, uint64_t);
uint64_t CombatBehaviorThread_SetAborted();

extern __declspec(thread) uint64_t CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Abort(uint64_t self)
{
    const uint32_t value61 = *reinterpret_cast<const uint32_t*>(self + 0x148);
    if (!(value61 == 2)) {
        CombatBehaviorThread_SetAborted();
    }
    const uint8_t value231 = *reinterpret_cast<const uint8_t*>(self + 0x150);
    if (!((value231 & 1) != 0)) {
        const uint64_t value561 = CombatBehaviorController_pCurrentThread;
        if (!(value561 == self)) {
            *reinterpret_cast<uint32_t*>(self + 0x150) = (*reinterpret_cast<const uint32_t*>(self + 0x150) & 0xfffffffeu);
            const uint32_t value691 = *reinterpret_cast<const uint32_t*>(self + 0x150);
            if (!((static_cast<uint8_t>((value691 >> 1)) & 1) != 0)) {
                const uint64_t value811 = *reinterpret_cast<const uint64_t*>(self + 0x158);
                CombatBehaviorController_QueueThread(value811, self);
            }
        }
    } else {
        *reinterpret_cast<uint32_t*>(self + 0x150) = (*reinterpret_cast<const uint32_t*>(self + 0x150) & 0xfffffffeu);
        const uint32_t value691 = *reinterpret_cast<const uint32_t*>(self + 0x150);
        if (!((static_cast<uint8_t>((value691 >> 1)) & 1) != 0)) {
            const uint64_t value811 = *reinterpret_cast<const uint64_t*>(self + 0x158);
            CombatBehaviorController_QueueThread(value811, self);
        }
    }
}
}   // namespace ns_CombatBehaviorThread_Abort

// @f4 0x1410c7ec0  game/ai/combat/CombatBehaviorThread.cpp:247
namespace ns_CombatBehaviorThread_Suspend {
struct CombatBehaviorThread {
    char pad[0x150]; unsigned int flags; char pad2[0x14];
    unsigned int childFlags; char pad3[4]; union { CombatBehaviorThread** heap; CombatBehaviorThread* local[4]; }; unsigned int childCount;
    void CombatBehaviorThread_Suspend();
};
void CombatBehaviorThread::CombatBehaviorThread_Suspend() {
    flags |= 2;
    for (unsigned int i = 0; i < childCount; ++i) {
        CombatBehaviorThread** d = (childFlags & 0x80000000) ? local : heap;
        d[i]->CombatBehaviorThread_Suspend();
    }
}
}   // namespace ns_CombatBehaviorThread_Suspend

// @f4 0x1410c7f30  game/ai/combat/CombatBehaviorThread.cpp:256
namespace ns_CombatBehaviorThread_Unsuspend {


// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData
{
};

// src: symbol map (SaveGameWarning)
void SaveGameWarning(const char* format, ...);

// src: symbol map (BSTSmallArrayHeapAllocator<N>); the local buffer is used while bit 31 of the capacity word is set
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t m_capacity;        // 00
    union {
        void* m_heap;
        uint8_t m_local[N];
    };                          // 08
};


// src: symbol map (BSTSmallArray<T, N>)
template <class T, uint32_t N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
public:
    T* GetData() const { return (this->m_capacity & 0x80000000) != 0 ? (T*)this->m_local : (T*)this->m_heap; }
    T& operator[](uint32_t index) const { return GetData()[index]; }
};

// src: symbol map (BSTTuple<T1, T2>)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// src: symbol map (CombatFlagsT<T>)
template <class T>
class CombatFlagsT
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (bit index test)
    bool IsFlagSet(uint32_t bit) const { return (m_flags & (1 << bit)) != 0; }
    // src: reasoned name
    void ClearFlag(uint32_t bit) { m_flags &= ~(1 << bit); }

    T m_flags;
};

class CombatBehaviorThread;

// src: RTTI (CombatBehaviorTreeNode)
class CombatBehaviorTreeNode
{
public:
    virtual ~CombatBehaviorTreeNode();
    virtual void GetName();
    virtual void Enter();
    virtual void Exit();
    virtual void Update();
    virtual void Abort();
    virtual void SaveGame();
    // src: reasoned name (slot 7, loads the node's state for the thread)
    virtual void LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer) const;

    CombatBehaviorTreeNode* FindChild(const BSFixedString& name) const;

    BSFixedString Name;                 // 08
    CombatBehaviorTreeNode* pParent;    // 10
};

// src: symbol map (CombatBehaviorTreeManager)
class CombatBehaviorTreeManager
{
public:
    CombatBehaviorTreeNode* FindRootNode(const BSFixedString& name) const;
};


// src: symbol map (CombatBehaviorController)
class CombatBehaviorController
{
public:
    void QueueThread(CombatBehaviorThread* thread);
    void RemoveThread(CombatBehaviorThread* thread);
};

// the TLS slot that holds the behavior thread being loaded or run (real name unknown)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;


// src: PC_PDB_2019 (CombatBehaviorThread)
class CombatBehaviorThread
{
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    void Resume();
    void Unsuspend();

    CombatBehaviorStack Stack;                                                  // 00
    BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, uint32_t>, 16> StackFrameArray; // 10
    uint32_t uiStackPosition;                                                   // 120
    uint8_t ContextPtr[0x10];                                                   // 128
    const CombatBehaviorTreeNode* pCurrentNode;                                 // 138
    const CombatBehaviorTreeNode* pPreviousNode;                                // 140
    uint32_t eStatus;                                                           // 148
    uint32_t eState;                                                            // 14c
    CombatFlagsT<int> Flags;                                                    // 150
    uint32_t uiThreadID;                                                        // 154
    CombatBehaviorController* pController;                                      // 158
    CombatBehaviorThread* pParentThread;                                        // 160
    BSTSmallArray<CombatBehaviorThread*, 4> ChildThreadArray;                   // 168
};

// src: PC_PDB_2019 0x1410c7f30
void CombatBehaviorThread::Unsuspend()
{
    if (pParentThread && pParentThread->Flags.IsFlagSet(1))
        return;
    Flags.ClearFlag(1);
    for (uint32_t i = 0; i < ChildThreadArray.size; ++i)
        ChildThreadArray[i]->Unsuspend();
    if (!Flags.IsFlagSet(0))
        pController->QueueThread(this);
}
}   // namespace ns_CombatBehaviorThread_Unsuspend

// @f4 0x1410c7fd0  game/ai/combat/CombatBehaviorThread.cpp:273
// The object carries a small tri-state counter at offset 0x148; values above 1 are terminal.
struct FlagOwner {
    char padding[0x148];
    uint32_t state;
};

// CombatBehaviorThread_SetFailed: while the state counter is still 0 or 1, replace it with the boolean argument.
// src: reasoned name from the two-state guard on the field at 0x148
void CombatBehaviorThread_SetFailed(FlagOwner* owner, bool value) {
    if (owner->state <= 1) {
        owner->state = value ? 1u : 0u;
    }
}

// @f4 0x1410c7ff0  game/ai/combat/CombatBehaviorThread.cpp:282
namespace ns_CombatBehaviorThread_ContainsNode {
class CombatBehaviorTreeNode;
struct Entry {
    uint64_t unk00;
    uint64_t unk08;
};

struct CombatBehaviorThread {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t Stack_uiBufferSize;
    uint32_t Stack_uiSize;
    uint32_t flags;
    uint32_t unk14;
    Entry* StackFrameArray_ExtendedBuffer_Core_Buffer;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint32_t StackFrameArray_iSize;
    bool ContainsNode(const CombatBehaviorTreeNode* value);
};

bool CombatBehaviorThread::ContainsNode(const CombatBehaviorTreeNode* apNode)
{
    uint32_t count = StackFrameArray_iSize;
    uint32_t index = ~0u;
    for (uint32_t i = 0; i < count && index == ~0u; ++i) {
        Entry* entries;
        if (flags & 0x80000000u)
            entries = (Entry*)&StackFrameArray_ExtendedBuffer_Core_Buffer;
        else
            entries = StackFrameArray_ExtendedBuffer_Core_Buffer;
        if ((uint64_t)apNode == entries[i].unk00)
            index = i;
    }
    return index != ~0u;
}
}   // namespace ns_CombatBehaviorThread_ContainsNode

// @f4 0x1410c8050  game/ai/combat/CombatBehaviorThread.cpp:303
namespace ns_CombatBehaviorThread_Save {
extern "C" int BGSSaveGameBuffer_StartVariableSizedValue(void* self);
extern "C" void CombatBehaviorThread_SaveGame(void* self, void* arg);
extern "C" void BGSSaveGameBuffer_SaveVariableSizedValue_2(void* self, uint32_t count, int value);

struct BGSSaveFormBuffer {
    uint8_t unk00[0x14];
    uint32_t iBufferPosition;
};

extern "C" void CombatBehaviorThread_Save(BGSSaveFormBuffer* apSaveGameBuffer, CombatBehaviorThread* apThread)
{
    int value = BGSSaveGameBuffer_StartVariableSizedValue(apSaveGameBuffer);
    uint32_t before = apSaveGameBuffer->iBufferPosition;
    CombatBehaviorThread_SaveGame(apThread, apSaveGameBuffer);
    uint32_t delta = apSaveGameBuffer->iBufferPosition - before;
    BGSSaveGameBuffer_SaveVariableSizedValue_2(apSaveGameBuffer, delta, value);
}
}   // namespace ns_CombatBehaviorThread_Save

// @f4 0x1410c80b0  game/ai/combat/CombatBehaviorThread.cpp:310
namespace ns_CombatBehaviorThread_Load {
extern "C" int BGSLoadGameBuffer_LoadVariableSizedValue(void* self);
extern "C" void CombatBehaviorThread_LoadGame(void* self, void* other);

struct BGSLoadFormBuffer {
    uint8_t unk00[0x24];
    uint32_t iBufferPosition;
};

extern "C" void CombatBehaviorThread_Load(BGSLoadFormBuffer* apLoadGameBuffer, CombatBehaviorThread* apThread)
{
    int n = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
    uint32_t old = apLoadGameBuffer->iBufferPosition;
    CombatBehaviorThread_LoadGame(apThread, apLoadGameBuffer);
    uint32_t total = old + static_cast<uint32_t>(n);
    if (apLoadGameBuffer->iBufferPosition < total) {
        apLoadGameBuffer->iBufferPosition = total;
    }
}
}   // namespace ns_CombatBehaviorThread_Load

// @f4 0x1410c8190  game/ai/combat/CombatBehaviorThread.cpp:238
namespace ns_CombatBehaviorThread_SetAborted {
template <uint32_t BUFFER_SIZE>
class BSTSmallArrayHeapAllocator
{
public:
    void* GetBuffer() { return local ? data.buffer : data.heap; }

    uint32_t capacity : 31;  // 00
    uint32_t local : 1;      // 00
    union {
        void* heap;
        char buffer[BUFFER_SIZE];
    } data;  // 08
};

template <class T, uint32_t N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) { return static_cast<T*>(this->GetBuffer())[index]; }
};

class CombatBehaviorThread
{
public:
    enum THREAD_STATE
    {
        THREAD_STATE_ACTIVE,
        THREAD_STATE_PAUSED,
        THREAD_STATE_ABORTED,
    };

protected:
    void SetAborted();

    char pad000[0x148];
    THREAD_STATE state;  // 148
    char pad14C[0x168 - 0x14C];
    BSTSmallArray<CombatBehaviorThread*, 4> childThreads;  // 168
};

// src: PC_PDB_2019 0x1410c8190
void CombatBehaviorThread::SetAborted()
{
    state = THREAD_STATE_ABORTED;
    for (uint32_t i = 0; i < childThreads.size; ++i) {
        childThreads[i]->SetAborted();
    }
}
}   // namespace ns_CombatBehaviorThread_SetAborted

// @f4 0x1410c8200  game/ai/combat/CombatBehaviorThread.cpp:317
namespace ns_CombatBehaviorThread_SaveGame {
class BGSSaveFormBuffer;


// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveFormID(uint32_t formID, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveString(const char* string, uint32_t flags);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};


#pragma pack(push, 1)
// src: PC_PDB_2019 (BGSSaveLoadFormHeader)
struct BGSSaveLoadFormHeader
{
    uint8_t cFormID[3];         // 00
    uint32_t uiChangeFlags;     // 03
    uint8_t pad07[0x10 - 0x07];
};
#pragma pack(pop)

// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    // src: reasoned name (bit of the change flags saved with the form)
    bool GetChangeFlag(uint32_t bit) const { return (Header.uiChangeFlags >> bit) & 1; }

    BGSSaveLoadFormHeader Header;   // 18
    TESForm* pForm;                 // 28
};

// src: symbol map (BSTSmallArray<T, N>); the local buffer is used while bit 31 of the capacity word is set
template <class T, uint32_t N>
class BSTSmallArray
{
public:
    T* GetData() const { return (m_capacity & 0x80000000) != 0 ? (T*)&m_local : m_heap; }
    T& operator[](uint32_t index) const { return GetData()[index]; }

    uint32_t m_capacity;        // 00
    union {
        T* m_heap;
        uint8_t m_local[N * sizeof(T)];
    };                          // 08
    uint32_t size;              // 08 + N * sizeof(T)
};

// src: symbol map (BSTTuple<T1, T2>)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// src: symbol map (CombatFlagsT<T>)
template <class T>
class CombatFlagsT
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    T m_flags;
};

class CombatBehaviorThread;

// src: RTTI (CombatBehaviorTreeNode)
class CombatBehaviorTreeNode
{
public:
    virtual ~CombatBehaviorTreeNode();
    virtual void GetName();
    virtual void Enter();
    virtual void Exit();
    virtual void Update();
    virtual void Abort();
    // src: reasoned name (slot 6, saves the node's state for the thread)
    virtual void SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer) const;

    BSFixedString Name;         // 08
};

// the TLS slot that holds the behavior thread being saved or run (real name unknown)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// src: PC_PDB_2019 (CombatBehaviorThread)
class CombatBehaviorThread
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    uint8_t Stack[0x10];                                                        // 00
    BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, uint32_t>, 16> StackFrameArray; // 10
    uint32_t uiStackPosition;                                                   // 120
    uint8_t ContextPtr[0x10];                                                   // 128
    const CombatBehaviorTreeNode* pCurrentNode;                                 // 138
    const CombatBehaviorTreeNode* pPreviousNode;                                // 140
    uint32_t eStatus;                                                           // 148
    uint32_t eState;                                                            // 14c
    CombatFlagsT<int> Flags;                                                    // 150
    uint32_t uiThreadID;                                                        // 154
    CombatBehaviorController* pController;                                      // 158
    CombatBehaviorThread* pParentThread;                                        // 160
    uint8_t ChildThreadArray[0x198 - 0x168];                                    // 168
};

// src: PC_PDB_2019 0x1410c8200
void CombatBehaviorThread::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->Write(uiThreadID);
    apSaveGameBuffer->SaveDataEndian(&eStatus, 4, 4, 0);
    apSaveGameBuffer->SaveDataEndian(&eState, 4, 4, 0);
    Flags.SaveGame(apSaveGameBuffer);
    CombatBehaviorThread* savedThread = CombatBehaviorController_pCurrentThread;
    CombatBehaviorController_pCurrentThread = this;
    const uint32_t savedPosition = uiStackPosition;
    const CombatBehaviorTreeNode* savedNode = pCurrentNode;
    apSaveGameBuffer->SaveVariableSizedValue(StackFrameArray.size);
    for (uint32_t i = 0; i < StackFrameArray.size; ++i) {
        pCurrentNode = StackFrameArray[i].first;
        apSaveGameBuffer->SaveString(pCurrentNode->Name.QString(), 0);
        uiStackPosition = StackFrameArray[i].second;
        pCurrentNode->SaveGame(this, apSaveGameBuffer);
    }
    pCurrentNode = savedNode;
    uiStackPosition = savedPosition;
    CombatBehaviorController_pCurrentThread = savedThread;
    if (eState == 2)
        apSaveGameBuffer->SaveString(pCurrentNode->Name.QString(), 0);
}
}   // namespace ns_CombatBehaviorThread_SaveGame

// @f4 0x1410c83c0  game/ai/combat/CombatBehaviorThread.cpp:351
namespace ns_CombatBehaviorThread_LoadGame {
// src: symbol map (BSFixedString)
class BSFixedString
{
public:
    void BSFixedString_ctor();       // constructor (empty string)
    void BSFixedString_dtor();       // destructor
    const char* QString() const;

    const char* m_data;
};

// src: PC_PDB_2019 (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    uint32_t LoadVariableSizedValue();
    void LoadStringA(BSFixedString& string);     // loads a pooled string

    uint8_t pad00[0x28];
};


// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData
{
};

// src: symbol map (SaveGameWarning)
void SaveGameWarning(const char* format, ...);

// src: symbol map (BSTSmallArrayHeapAllocator<N>); the local buffer is used while bit 31 of the capacity word is set
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t m_capacity;        // 00
    union {
        void* m_heap;
        uint8_t m_local[N];
    };                          // 08
};

// src: symbol map (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class A, class B>
    uint32_t Add(A a, B b);
};

// src: symbol map (BSTSmallArray<T, N>)
template <class T, uint32_t N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// src: symbol map (BSTTuple<T1, T2>)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// src: symbol map (CombatFlagsT<T>)
template <class T>
class CombatFlagsT
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (bit index test)
    bool IsFlagSet(uint32_t bit) const { return (m_flags & (1 << bit)) != 0; }
    // src: reasoned name
    void ClearFlag(uint32_t bit) { m_flags &= ~(1 << bit); }

    T m_flags;
};

class CombatBehaviorThread;

// src: RTTI (CombatBehaviorTreeNode)
class CombatBehaviorTreeNode
{
public:
    virtual ~CombatBehaviorTreeNode();
    virtual void GetName();
    virtual void Enter();
    virtual void Exit();
    virtual void Update();
    virtual void Abort();
    virtual void SaveGame();
    // src: reasoned name (slot 7, loads the node's state for the thread)
    virtual void LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer) const;

    CombatBehaviorTreeNode* FindChild(const BSFixedString& name) const;

    BSFixedString Name;                 // 08
    CombatBehaviorTreeNode* pParent;    // 10
};

// src: symbol map (CombatBehaviorTreeManager)
class CombatBehaviorTreeManager
{
public:
    CombatBehaviorTreeNode* FindRootNode(const BSFixedString& name) const;
};


// src: symbol map (CombatBehaviorController)
class CombatBehaviorController
{
public:
    void QueueThread(CombatBehaviorThread* thread);
    void RemoveThread(CombatBehaviorThread* thread);
};

// the TLS slot that holds the behavior thread being loaded or run (real name unknown)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;


// src: PC_PDB_2019 (CombatBehaviorThread)
class CombatBehaviorThread
{
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    // src: symbol map (CombatBehaviorThread::Resume); inlined here as in the original
    void Resume()
    {
        if (Flags.IsFlagSet(0) || CombatBehaviorController_pCurrentThread != this) {
            Flags.ClearFlag(0);
            if (!Flags.IsFlagSet(1))
                pController->QueueThread(this);
        }
    }

    CombatBehaviorStack Stack;                                                  // 00
    BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, uint32_t>, 16> StackFrameArray; // 10
    uint32_t uiStackPosition;                                                   // 120
    uint8_t ContextPtr[0x10];                                                   // 128
    const CombatBehaviorTreeNode* pCurrentNode;                                 // 138
    const CombatBehaviorTreeNode* pPreviousNode;                                // 140
    uint32_t eStatus;                                                           // 148
    uint32_t eState;                                                            // 14c
    CombatFlagsT<int> Flags;                                                    // 150
    uint32_t uiThreadID;                                                        // 154
    CombatBehaviorController* pController;                                      // 158
    CombatBehaviorThread* pParentThread;                                        // 160
    uint8_t ChildThreadArray[0x198 - 0x168];                                    // 168
};

// src: PC_PDB_2019 0x1410c83c0
void CombatBehaviorThread::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    apLoadGameBuffer->LoadDataEndian(&uiThreadID, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&eStatus, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&eState, 4, 4);
    Flags.LoadGame(apLoadGameBuffer);
    const uint32_t state = eState;
    const uint32_t count = apLoadGameBuffer->LoadVariableSizedValue();
    CombatBehaviorThread* savedThread = CombatBehaviorController_pCurrentThread;
    CombatBehaviorController_pCurrentThread = this;
    for (uint32_t i = 0; i < count; ++i) {
        pPreviousNode = pCurrentNode;
        BSFixedString nodeID;
        nodeID.BSFixedString_ctor();
        apLoadGameBuffer->LoadStringA(nodeID);
        const CombatBehaviorTreeNode* node = 0;
        if (pPreviousNode)
            node = pPreviousNode->FindChild(nodeID);
        if (!node)
            node = BSTSingletonImplicit<CombatBehaviorTreeManager>::QInstance().FindRootNode(nodeID);
        if (!node) {
            pCurrentNode = i ? pPreviousNode : 0;
            SaveGameWarning("Could not find child node '%s' of node '%s'", nodeID.QString(),
                            pPreviousNode ? pPreviousNode->Name.QString() : "Unknown");
            nodeID.BSFixedString_dtor();
            break;
        }
        uiStackPosition = Stack.uiSize;
        pCurrentNode = node;
        StackFrameArray.Add(node, uiStackPosition);
        pCurrentNode->LoadGame(this, apLoadGameBuffer);
        nodeID.BSFixedString_dtor();
    }
    pPreviousNode = pCurrentNode;
    CombatBehaviorController_pCurrentThread = savedThread;
    if (state == 2) {
        BSFixedString nodeID;
        nodeID.BSFixedString_ctor();
        apLoadGameBuffer->LoadStringA(nodeID);
        if (StackFrameArray.size == count) {
            pPreviousNode = pCurrentNode;
            const CombatBehaviorTreeNode* node = 0;
            if (pPreviousNode)
                node = pPreviousNode->FindChild(nodeID);
            pCurrentNode = node;
            if (!node)
                pCurrentNode = BSTSingletonImplicit<CombatBehaviorTreeManager>::QInstance().FindRootNode(nodeID);
        }
        nodeID.BSFixedString_dtor();
    } else if (eState == 0 || eState == 3) {
        pCurrentNode = pCurrentNode->pParent;
    }
    if (StackFrameArray.size != count) {
        if (eStatus <= 1)
            eStatus = 1;
        if (Flags.IsFlagSet(0)) {
            Flags.ClearFlag(0);
            if (!Flags.IsFlagSet(1))
                pController->QueueThread(this);
        }
        if (StackFrameArray.size == 0) {
            pController->RemoveThread(this);
            if (pParentThread)
                pParentThread->Resume();
        }
    }
}
}   // namespace ns_CombatBehaviorThread_LoadGame

// @f4 0x1410c86f0  game/ai/combat/CombatBehaviorThread.cpp:49
extern "C" void* memset_2(void* dest, int value, size_t count);
extern "C" uint8_t pstring[];

extern "C" uint8_t* Indent(uint32_t index)
{
    uint8_t* base = pstring;
    memset_2(base, 0x20, index);
    base[index] = 0;
    return base;
}

// @f4 0x1410c8740  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorThread_lambda_4e988318_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorThread_lambda_4e988318_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatBehaviorThread_lambda_4e988318_operator_call

// @f4 0x1410c87c0  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorThread_lambda_77098651_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}

// @f4 0x1410c8850  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorThread_lambda_647756bc_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CombatBehaviorThread_lambda_647756bc_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatBehaviorThread_lambda_647756bc_operator_call

// @f4 0x1410c8870  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorThread_lambda_647756bc_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool CombatBehaviorThread_lambda_647756bc_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatBehaviorThread_lambda_647756bc_helper_func_cdecl

// @f4 0x1410c88c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorThread_lambda_024da037_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorThread_lambda_024da037_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_CombatBehaviorThread_lambda_024da037_operator_call

// @f4 0x1410c8910  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorThread_lambda_024da037_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorThread_lambda_024da037_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_CombatBehaviorThread_lambda_024da037_helper_func_cdecl

// @f4 0x1410c8970  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_CombatBehaviorTreeNode {
// The block of a BSTSmallArray: up to N bytes stored inline, else on the heap.  src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    void* GetData() { return (capacity & 0x80000000) ? local : heap; }
    uint32_t GetCapacity() const { return capacity & ~0x80000000; }

    uint32_t capacity;          // 0x00: high bit set = stored inline
    union
    {
        void* heap;
        char local[N];
    };                          // 0x08
};

struct Entry
{
    Entry(void* object, uint32_t value) throw() : object(object), value(value) {}

    void* object;
    uint32_t value;
};

struct EntryArray : public BSTSmallArrayHeapAllocator<0x100>
{
    BSTArrayBase base;          // 0x108
};

// Appends an entry; returns its index, or -1 if the array could not grow.
uint32_t BSTArray_Add_CombatBehaviorTreeNode(EntryArray* array, void* aP0, uint32_t aP1)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x100> > functor(array);
    uint32_t index = array->base.AddUninitialized(functor, array->GetCapacity(), sizeof(Entry));
    if (index != 0xFFFFFFFF)
    {
        Entry* entry = &((Entry*)array->GetData())[index];
        if (entry)
        {
            entry->object = aP0;
            entry->value = aP1;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_CombatBehaviorTreeNode

// @f4 0x1410c8a80  bscore/bstarrayalg.h:197
uint32_t Find_CombatBehaviorThread_ArrayEqualFunctor_BSTSmallArrayHeapAllocator_32(uint8_t* arr, const uint64_t* key, uint32_t start)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 40);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = start; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint64_t* buf = (*reinterpret_cast<uint32_t*>(arr) & 0x80000000)
            ? reinterpret_cast<const uint64_t*>(arr + 8)
            : *reinterpret_cast<const uint64_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx;
}

// @f4 0x1410c8ae0  bscore/bstarrayalg.h:220
namespace ns_Find_CombatBehaviorThread_BSTSmallArrayHeapAllocator_32_BSTArray {
struct SmallArray {
    unsigned int flags; char pad[4]; union { void** heap; void* local[4]; }; unsigned int size;
    void** Data() { return (flags & 0x80000000) ? local : heap; }
    int Find_CombatBehaviorThread_BSTSmallArrayHeapAllocator_32_BSTArray(void* const& item);
};
int SmallArray::Find_CombatBehaviorThread_BSTSmallArrayHeapAllocator_32_BSTArray(void* const& arValue) {
    int found = -1;
    for (unsigned int i = 0; i < size && found == -1; ++i) {
        void** d = (flags & 0x80000000) ? local : heap;
        if (d[i] == arValue) found = i;
    }
    return found;
}
}   // namespace ns_Find_CombatBehaviorThread_BSTSmallArrayHeapAllocator_32_BSTArray

// @f4 0x1410c8bd0  bscore/bstarrayalg.h:305
struct KeyEntry {
    void* key;
    uint64_t value;
};

struct KeySmallArray {
    __forceinline KeyEntry* GetData() { return (flags & 0x80000000) ? reinterpret_cast<KeyEntry*>(&heapData) : heapData; }

    bool IsInArray_CombatBehaviorTreeNode(void* const* key);

    uint32_t flags;
    uint32_t unk04;
    KeyEntry* heapData;
    uint8_t unk10[0xf8];
    uint32_t count;
};

// True when key is in the array.
bool KeySmallArray::IsInArray_CombatBehaviorTreeNode(void* const* key) {
    int32_t found = -1;
    for (uint32_t i = 0; i < count; ++i) {
        if (found != -1) {
            break;
        }
        if (*key == GetData()[i].key) {
            found = i;
        }
    }
    return found != -1;
}

// @f4 0x1410c8c30  bscore/BSTArray.inl:43
namespace ns_BSTArray_CombatBehaviorThread_BSTSmallArrayHeapAllocator_32_ctor {
// BSTArray<CombatBehaviorThread *, BSTSmallArrayHeapAllocator<32>>::BSTArray  // src: PDB 1.10.155
// Initializes the small-array allocator base and the array-state base.
void BSTArrayBase_ctor(BSTArrayBase* arrayBase);

struct CombatThreadArray {
    uint32_t capacityAndFlags;
    unsigned char reserved[0x24];
    BSTArrayBase base;
};

CombatThreadArray* BSTArray_CombatBehaviorThread_BSTSmallArrayHeapAllocator_32_ctor(CombatThreadArray* self)
{
    self->capacityAndFlags = 0x80000000;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_CombatBehaviorThread_BSTSmallArrayHeapAllocator_32_ctor

// @f4 0x1410c8c60  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_CombatBehaviorTreeNode {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor_CombatBehaviorTreeNode(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x108);
    return apArg1;
}
}   // namespace ns_BSTArray_ctor_CombatBehaviorTreeNode

// @f4 0x1410c8c90  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_CombatBehaviorThread_4_ctor {
struct LockedMember
{
    uint8_t data[0x8];
};

void BSTArrayBase_ctor(LockedMember* member);

// Object whose first field starts at the sign-bit sentinel; the member at 0x28 is set up separately.
struct SentinelObject
{
    uint32_t value;
    uint8_t pad04[0x24];
    LockedMember member;  // 0x28

    SentinelObject* BSTSmallArray_CombatBehaviorThread_4_ctor();
};

// Initialises the value to 0x80000000 and constructs the member at 0x28.
SentinelObject* SentinelObject::BSTSmallArray_CombatBehaviorThread_4_ctor()
{
    value = 0x80000000;
    BSTArrayBase_ctor(&member);
    return this;
}
}   // namespace ns_BSTSmallArray_CombatBehaviorThread_4_ctor

// @f4 0x1410c8cc0  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_BSTTuple_CombatBehaviorTreeNode_unsigned_int_16_ctor {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_BSTTuple_CombatBehaviorTreeNode_unsigned_int_16_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x108);
    return apArg1;
}
}   // namespace ns_BSTSmallArray_BSTTuple_CombatBehaviorTreeNode_unsigned_int_16_ctor

// @f4 0x1410c8d10  bscore/BSTArray.inl:155
namespace ns_BSTArray_CombatBehaviorThread_BSTSmallArrayHeapAllocator_32_dtor {
// BSTArray_CombatBehaviorThread_BSTSmallArrayHeapAllocator_32_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTArray_CombatBehaviorThread_BSTSmallArrayHeapAllocator_32_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 28
};

void SmallArray::BSTArray_CombatBehaviorThread_BSTSmallArrayHeapAllocator_32_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTArray_CombatBehaviorThread_BSTSmallArrayHeapAllocator_32_dtor

// @f4 0x1410c8d50  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_CombatBehaviorTreeNode {
// BSTArray_dtor_CombatBehaviorTreeNode: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
    uint64_t bufferA8;  // A8
    uint64_t bufferB0;  // B0
    uint64_t bufferB8;  // B8
    uint64_t bufferC0;  // C0
    uint64_t bufferC8;  // C8
    uint64_t bufferD0;  // D0
    uint64_t bufferD8;  // D8
    uint64_t bufferE0;  // E0
    uint64_t bufferE8;  // E8
    uint64_t bufferF0;  // F0
    uint64_t bufferF8;  // F8
    uint64_t buffer100;  // 100
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTArray_dtor_CombatBehaviorTreeNode();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 108
};

void SmallArray::BSTArray_dtor_CombatBehaviorTreeNode()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTArray_dtor_CombatBehaviorTreeNode

// @f4 0x1410c8d90
namespace ns_BSTSmallArray_CombatBehaviorThread_4_dtor {
struct Member_BSTArrayBase_dtor
{
    uint32_t count;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(void* self) throw();
void BSTArrayBase_dtor(Member_BSTArrayBase_dtor* self) throw();

struct Obj
{
    uint32_t flags;
    uint32_t pad;
    void* data;                 // 0x8
    char pad10[0x18];
    Member_BSTArrayBase_dtor member;    // 0x28

    void BSTSmallArray_CombatBehaviorThread_4_dtor();
};

void Obj::BSTSmallArray_CombatBehaviorThread_4_dtor()
{
    void* p = (flags & 0x80000000) ? &data : data;
    if (p)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        member.count = 0;
    }
    BSTArrayBase_dtor(&member);
}
}   // namespace ns_BSTSmallArray_CombatBehaviorThread_4_dtor

// @f4 0x1410c8dd0
namespace ns_BSTSmallArray_BSTTuple_CombatBehaviorTreeNode_unsigned_int_16_dtor {
// BSTSmallArray_BSTTuple_CombatBehaviorTreeNode_unsigned_int_16_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
    uint64_t bufferA8;  // A8
    uint64_t bufferB0;  // B0
    uint64_t bufferB8;  // B8
    uint64_t bufferC0;  // C0
    uint64_t bufferC8;  // C8
    uint64_t bufferD0;  // D0
    uint64_t bufferD8;  // D8
    uint64_t bufferE0;  // E0
    uint64_t bufferE8;  // E8
    uint64_t bufferF0;  // F0
    uint64_t bufferF8;  // F8
    uint64_t buffer100;  // 100
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTSmallArray_BSTTuple_CombatBehaviorTreeNode_unsigned_int_16_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 108
};

void SmallArray::BSTSmallArray_BSTTuple_CombatBehaviorTreeNode_unsigned_int_16_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTSmallArray_BSTTuple_CombatBehaviorTreeNode_unsigned_int_16_dtor

// @f4 0x1410c8ea0  bscore/BSTArray.inl:584
namespace ns_BSTArray_CombatBehaviorThread_BSTSmallArrayHeapAllocator_32_Add {
// The allocator of a small array: the capacity in the top bit of the first word, then either the inline
// storage or the heap block the entries were moved to.
// src: RTTI (BSTSmallArrayHeapAllocator class template)
template <int InlineBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndStorage;  // 0x00, bit 31 set while the entries are still inline
    union
    {
        void* inlineEntries[InlineBytes / sizeof(void*)];  // 0x08
        void** heapEntries;                                // 0x08
    };
};

typedef BSTSmallArrayHeapAllocator<32> SmallPointerStorage;
typedef BSTArrayAllocatorFunctor<SmallPointerStorage> SmallPointerAllocator;

// An array of up to 4 pointers held inline, growing to a heap block as needed.
class SmallPointerArray : public SmallPointerStorage
{
public:
    BSTArrayBase base;  // 0x28
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_CombatBehaviorThread_BSTSmallArrayHeapAllocator_32_Add(SmallPointerArray* array, void* const& aValue)
{
    const uint32_t capacity = array->capacityAndStorage & 0x7fffffff;
    SmallPointerAllocator allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != uint32_t(-1))
    {
        void** entries = array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
        new (entries + index) void*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_CombatBehaviorThread_BSTSmallArrayHeapAllocator_32_Add

// @f4 0x1410c8f20  game/ai/combat/CombatBehaviorThread.h:100
namespace ns_CombatBehaviorThread_AddChildThread {
class CombatBehaviorThread;
extern void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_vftable;

struct Functor {
    void* m_o00;
    void* m_o08;
};

struct SmallArray {
    uint32_t m_o00;
    uint32_t m_o04;
    union {
        void** m_o08_ptr;
        void* m_o08_buf[4];
    };
    uint32_t m_o28;
};

extern uint32_t BSTArrayBase_AddUninitialized(void* a1, Functor* a2, uint32_t a3, uint32_t a4);

void CombatBehaviorThread_AddChildThread(char* self, CombatBehaviorThread* apChildThread) {
    SmallArray* arr = reinterpret_cast<SmallArray*>(self + 0x168);
    Functor functor;
    functor.m_o00 = &BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_vftable;
    functor.m_o08 = arr;
    uint32_t idx = BSTArrayBase_AddUninitialized(&arr->m_o28, &functor, arr->m_o00 & 0x7FFFFFFF, 8);
    if (idx != 0xFFFFFFFF) {
        void** data = (arr->m_o00 & 0x80000000) ? arr->m_o08_buf : arr->m_o08_ptr;
        void** elem = &data[idx];
        if (elem) {
            *elem = apChildThread;
        }
    }
}
}   // namespace ns_CombatBehaviorThread_AddChildThread

// @f4 0x1410c8fa0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_CombatBehaviorThread_32 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x20>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized_CombatBehaviorThread();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized_CombatBehaviorThread()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x20> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace ns_BSTArray_AddUninitialized_CombatBehaviorThread_32

// @f4 0x1410c8fe0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_CombatBehaviorTreeNode {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x100>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized_CombatBehaviorTreeNode();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized_CombatBehaviorTreeNode()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x100> > functor(this);
    return AddUninitialized(functor, oldCapacity, 16);
}
}   // namespace ns_BSTArray_AddUninitialized_CombatBehaviorTreeNode

// @f4 0x1410c9020  bscore/BSTArray.inl:1188
namespace ns_BSTArray_CombatBehaviorThread_BSTSmallArrayHeapAllocator_32_Clear {
// BSTArray_CombatBehaviorThread_BSTSmallArrayHeapAllocator_32_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
};

struct SmallArray {
    void BSTArray_CombatBehaviorThread_BSTSmallArrayHeapAllocator_32_Clear(bool a_freeMemory);

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 28
};

void SmallArray::BSTArray_CombatBehaviorThread_BSTSmallArrayHeapAllocator_32_Clear(bool abFreeMemory)
{
    if (allocator.Data()) {
        if (abFreeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_CombatBehaviorThread_BSTSmallArrayHeapAllocator_32_Clear

// @f4 0x1410c9060  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_CombatBehaviorTreeNode {
// BSTArray_Clear_CombatBehaviorTreeNode: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
    uint64_t bufferA8;  // A8
    uint64_t bufferB0;  // B0
    uint64_t bufferB8;  // B8
    uint64_t bufferC0;  // C0
    uint64_t bufferC8;  // C8
    uint64_t bufferD0;  // D0
    uint64_t bufferD8;  // D8
    uint64_t bufferE0;  // E0
    uint64_t bufferE8;  // E8
    uint64_t bufferF0;  // F0
    uint64_t bufferF8;  // F8
    uint64_t buffer100;  // 100
};

struct SmallArray {
    void BSTArray_Clear_CombatBehaviorTreeNode(bool a_freeMemory);

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 108
};

void SmallArray::BSTArray_Clear_CombatBehaviorTreeNode(bool abFreeMemory)
{
    if (allocator.Data()) {
        if (abFreeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_CombatBehaviorTreeNode

// @f4 0x1410c9160  bscore/BSTArray.inl:1478
// src: REASONED chooses inline or heap data using the storage flag, then moves the requested elements.
void MoveInlineArrayItemsOfSize8(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    void* items = (*reinterpret_cast<const uint32_t*>(array) & 0x80000000u)
        ? array + 8 : *reinterpret_cast<void**>(array + 8);
    reinterpret_cast<BSTArrayBase*>(array + 0x28)->MoveItems(items, dest, source, count, 0x8);
}

// @f4 0x1410c9230  bscore/BSTArray.inl:1040
// src: REASONED chooses inline or heap data, fills the removed range, and updates the element count.
void EraseOrderedInlineRangeOfItemSize8(uint8_t* fields, uint32_t first, uint32_t count) {
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x28);
    uint32_t oldCount = entries->size;
    if (count == oldCount) {
        void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
        if (items) {
            entries->size = 0;
        }
        return;
    }
    uint32_t remaining = oldCount - first - count;
    void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
    entries->MoveItems(items, first, first + count, remaining, 0x8);
    entries->size -= count;
}

// @f4 0x142abbe90  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorThread {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorThread();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorThread() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorThread);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorThread

// @f4 0x142abbec0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorThread()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142abbed0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorThread {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorThread();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorThread()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorThread);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorThread

// @f4 0x142abbee0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorThread {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorThread();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorThread()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorThread);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorThread

// @f4 0x142abbef0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorThread {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorThread();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorThread()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorThread);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorThread

// @f4 0x142abbf00  bscore/bscoremath.h:47
namespace ns_init_DEG_15_CombatBehaviorThread {
extern float DEG_1_CombatBehaviorThread;
extern float DEG_15_CombatBehaviorThread;

// Derives one global setting from another at startup.
void init_DEG_15_CombatBehaviorThread()
{
    DEG_15_CombatBehaviorThread = DEG_1_CombatBehaviorThread * 15.0f;
}
}   // namespace ns_init_DEG_15_CombatBehaviorThread

// @f4 0x142abbf20  bscore/bscoremath.h:44
extern float DEG_TO_RAD_CombatBehaviorThread;
extern float DEG_1_CombatBehaviorThread;

void init_DEG_1_CombatBehaviorThread()
{
    DEG_1_CombatBehaviorThread = DEG_TO_RAD_CombatBehaviorThread;
}

// @f4 0x142abbf40  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CombatBehaviorThread[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorThread()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatBehaviorThread, 0);
}

// @f4 0x142abbf50  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorThread {
extern float fHk2BSScaleSC_CombatBehaviorThread;
extern float fBS2HkScaleSC_CombatBehaviorThread;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CombatBehaviorThread()
{
    fBS2HkScaleSC_CombatBehaviorThread = 1.0f / fHk2BSScaleSC_CombatBehaviorThread;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorThread

// @f4 0x142abbf70  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorThread {
extern float DEG_15_CombatBehaviorThread;
extern float fMaxAngleToConsiderForwardC_CombatBehaviorThread;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorThread()
{
    fMaxAngleToConsiderForwardC_CombatBehaviorThread = DEG_15_CombatBehaviorThread;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorThread

// @f4 0x142abbf90  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorThread {
extern float DEG_1_CombatBehaviorThread;
extern float fSmallAngleS_CombatBehaviorThread;

void init_Movement_Constants_fSmallAngleS_CombatBehaviorThread()
{
    fSmallAngleS_CombatBehaviorThread = DEG_1_CombatBehaviorThread;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorThread

// @f4 0x142abbfb0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorThread {
extern float DEG_1_CombatBehaviorThread;
extern float fSmallAngleSpeedS_CombatBehaviorThread;

void init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorThread()
{
    fSmallAngleSpeedS_CombatBehaviorThread = DEG_1_CombatBehaviorThread;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorThread

// @f4 0x142abbfd0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorThread {
extern float fBS2HkScaleSC_CombatBehaviorThread;
extern float vBS2HkScaleSC_CombatBehaviorThread;
extern float vBS2HkScaleSC_m128_f32_1_CombatBehaviorThread;
extern float vBS2HkScaleSC_m128_f32_2_CombatBehaviorThread;

void init_bhkConvert_vBS2HkScaleSC_CombatBehaviorThread()
{
	vBS2HkScaleSC_CombatBehaviorThread = fBS2HkScaleSC_CombatBehaviorThread;
	vBS2HkScaleSC_m128_f32_1_CombatBehaviorThread = fBS2HkScaleSC_CombatBehaviorThread;
	vBS2HkScaleSC_m128_f32_2_CombatBehaviorThread = fBS2HkScaleSC_CombatBehaviorThread;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorThread

// @f4 0x142abc000  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorThread {
extern float fHk2BSScaleSC_CombatBehaviorThread;
extern float vHk2BSScaleSC_CombatBehaviorThread;
extern float vHk2BSScaleSC_m128_f32_1_CombatBehaviorThread;
extern float vHk2BSScaleSC_m128_f32_2_CombatBehaviorThread;

void init_bhkConvert_vHk2BSScaleSC_CombatBehaviorThread()
{
	vHk2BSScaleSC_CombatBehaviorThread = fHk2BSScaleSC_CombatBehaviorThread;
	vHk2BSScaleSC_m128_f32_1_CombatBehaviorThread = fHk2BSScaleSC_CombatBehaviorThread;
	vHk2BSScaleSC_m128_f32_2_CombatBehaviorThread = fHk2BSScaleSC_CombatBehaviorThread;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorThread

// @f4 0x142beb510
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorThread()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}

// @f4 0x142beb570
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorThread {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorThread()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorThread

// @f4 0x142beb580
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorThread {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorThread()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorThread

// @f4 0x142beb590
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorThread {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorThread()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorThread
