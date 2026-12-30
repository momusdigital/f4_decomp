// Functions of game/ai/combat/CombatBehaviorResource in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "shared/BSTSmallArrayHeapAllocatorCore.h"
#include "shared/CombatBehaviorAction.h"
#include "NiPointer.h"
#include "shared/BGSLoadFormData.h"
#include "shared/CombatBehaviorStack.h"
#include "types/CombatBehaviorThread.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/CombatBehaviorTreeNode.h"
#include "types/CombatBehaviorResource.h"
#include "types/CombatBehaviorBranch.h"

// @f4 0x1410c5810  game/ai/combat/CombatBehaviorResource.cpp:23
namespace ns_CombatBehaviorResource_ctor {
// BSTArrayHeapAllocator::BSTArrayHeapAllocator and BSTArrayBase::BSTArrayBase (not declared in BSTArray.h yet; see there)
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* pAllocator);
void BSTArrayBase_ctor(BSTArrayBase* pBase);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // The real constructor runs both base constructors; they are called by placeholder (see BSTArray.h).
    // __assume stands in for base-subobject construction, which never null-checks this.
    BSTArray()
    {
        __assume(this != 0);
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(this);
    }
};


extern unsigned int NiRefObject_ms_uiObjects;  // NiRefObject::ms_uiObjects

class NiRefObject
{
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(reinterpret_cast<long*>(&NiRefObject_ms_uiObjects)); }
    virtual ~NiRefObject();

    unsigned int m_uiRefCount;
};


// src: PC_PDB_2019 0x1410c5810
// Game/AI/Combat/CombatBehaviorResource.cpp

class BSFixedString
{
public:
    BSFixedString(const BSFixedString& kOther);

    void* pData;  // BSStringPool::Entry*
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

class CombatBehaviorResource;

class CombatBehaviorController
{
public:
    void AddResource(CombatBehaviorResource* apResource);
};

class CombatBehaviorResource : public NiRefObject
{
public:
    CombatBehaviorResource(CombatBehaviorController* apController, const BSFixedString& arResourceID);

    CombatBehaviorController* pController;
    BSFixedString ResourceID;
    CombatBehaviorThread* pOwner;
    BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator> InterruptedThreadStack;
    BSTArray<BSTTuple<unsigned int, CombatBehaviorThread*>, BSTArrayHeapAllocator> ThreadArray;
};

CombatBehaviorResource::CombatBehaviorResource(CombatBehaviorController* apController, const BSFixedString& arResourceID)
    : pController(apController), ResourceID(arResourceID), pOwner(0)
{
    pController->AddResource(this);
}
}   // namespace ns_CombatBehaviorResource_ctor

// @f4 0x1410c6740  game/ai/combat/CombatBehaviorResource.cpp:349
namespace ns_CombatBehaviorAcquireResource_LoadGame {
// src: PC_PDB_2019 0x1410c6740
// CombatBehaviorAcquireResource::LoadGame

class BGSLoadFormBuffer;
class CombatBehaviorResource;
class CombatBehaviorThread;
class CombatBehaviorController;
class CombatBehaviorTreeNode;

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    const char* data;
};

extern void BGSLoadGameBuffer_LoadStringA_BSFixedString(BGSLoadGameBuffer* buffer, BSFixedString* out);



class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData {
};


template <class T>
struct CombatFlagsT {
    T value;
    void LoadGame(BGSLoadGameBuffer* buffer);
};


class CombatBehaviorController {
public:
    bool GetResource(const BSFixedString& resourceID, NiPointer<CombatBehaviorResource>& resource);
};

class CombatBehaviorThread {
public:
    CombatBehaviorThread(CombatBehaviorController* controller, CombatBehaviorThread* parent);
    void Descend(const CombatBehaviorTreeNode* node);
    static void Load(BGSLoadFormBuffer* buffer, CombatBehaviorThread* thread);

    char pad0[0x138];
    const CombatBehaviorTreeNode* pRootNode;
    char pad1[0x18];
    CombatBehaviorController* pController;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
extern unsigned int MemoryManager_Instance_uiinitFence;

struct MemoryManager {
    void* Allocate(unsigned __int64 size, unsigned int alignment, bool clear);
    friend class CombatBehaviorAcquireResource;
protected:
    static void UpdateInitState(char* data, unsigned int* fence);
public:
};

extern MemoryManager MemoryManager_Instance_cbuffer;

class CombatBehaviorAcquireResource : public CombatBehaviorBranch {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    NiPointer<CombatBehaviorResource> spResource;
    unsigned int uiPriority;
    CombatFlagsT<int> Flags;
    CombatBehaviorThread* pChildThread;
};

void CombatBehaviorAcquireResource::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    BSFixedString resourceID;
    BGSLoadGameBuffer_LoadStringA_BSFixedString(apLoadGameBuffer, &resourceID);
    apLoadGameBuffer->LoadDataEndian(&uiPriority, 4, 4);
    Flags.LoadGame(apLoadGameBuffer);

    CombatBehaviorThread* currentThread = CombatBehaviorController_pCurrentThread;
    currentThread->pController->GetResource(resourceID, spResource);

    if (Flags.value & 0x80000000) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager::UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);

        void* memory = MemoryManager_Instance_cbuffer.Allocate(0x198, 0, false);
        pChildThread = memory ? new (memory) CombatBehaviorThread(currentThread->pController, currentThread) : 0;
        pChildThread->Descend(currentThread->pRootNode);
        CombatBehaviorThread::Load(apLoadGameBuffer, pChildThread);
    }
}
}   // namespace ns_CombatBehaviorAcquireResource_LoadGame

// @f4 0x1410c6990  game/ai/combat/CombatBehaviorResource.cpp:410
namespace ns_CombatBehaviorResetResource_LoadGame {
// The engine's pooled string handle.  src: f4decomp_symbols.json
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    void* pHandle;
};

// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
public:
    // Reads a pooled string.  src: PC_PDB_2019 0x140d06d40 (BGSLoadGameBuffer::LoadStringA)
    void BGSLoadGameBuffer_LoadStringA_BSFixedString(BSFixedString& arFixedString);
};

// A save game being read, form by form.  src: PC_PDB_2019 BGSLoadFormBuffer
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};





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

class CombatBehaviorController;

// A thread running a combat behavior tree.  src: PC_PDB_2019 CombatBehaviorThread
class CombatBehaviorThread {
public:
    // An object on the stack of a thread.  src: PC_PDB_2019 CombatBehaviorThread::ObjectPtr
    class ObjectPtr {
    public:
        CombatBehaviorThread* pThread;
        uint32_t uiStackIndex;
    };

    CombatBehaviorStack Stack;
    Unknown_FrameArray StackFrameArray;
    uint32_t uiStackPosition;
    ObjectPtr ContextPtr;
    const CombatBehaviorTreeNode* pCurrentNode;
    const CombatBehaviorTreeNode* pPreviousNode;
    int32_t eStatus;
    int32_t eState;
    int32_t Flags;
    uint32_t uiThreadID;
    CombatBehaviorController* pController;
};

// The behavior thread of the current OS thread.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;


// Runs the behavior trees of one actor.  src: PC_PDB_2019 CombatBehaviorController
class CombatBehaviorController {
public:
    bool GetResource(const BSFixedString& arName, NiPointer<CombatBehaviorResource>& arspResource);
};

// A behavior that resets a named resource of the controller.  src: PC_PDB_2019 CombatBehaviorResetResource
class CombatBehaviorResetResource : public CombatBehaviorAction {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    NiPointer<CombatBehaviorResource> spResource;
};

// Reads the resource name from a save game and looks the resource up again.  src: PC_PDB_2019 0x1410c6990
void CombatBehaviorResetResource::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    BSFixedString resourceID;
    apLoadGameBuffer->BGSLoadGameBuffer_LoadStringA_BSFixedString(resourceID);
    CombatBehaviorController_pCurrentThread->pController->GetResource(resourceID, spResource);
}
}   // namespace ns_CombatBehaviorResetResource_LoadGame
