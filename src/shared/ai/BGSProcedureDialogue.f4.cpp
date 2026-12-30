// Functions of shared/ai/BGSProcedureDialogue in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "Setting.h"
#include "BSFixedString.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"

// @f4 0x1406c8960  shared/ai/BGSProcedureDialogue.cpp:214
namespace ns_BGSProcedureDialogueExecState_ProcessLow {
class Actor;
class BGSProcessContext;

class NiRefObject {
public:
    virtual void release();
    virtual void DeleteThis();
    long m_uiRefCount;
};

class Actor {
public:
    char m_padding[0x20];
    NiRefObject m_handleRef;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer() {
        if (m_pObject != nullptr) {
            NiRefObject* ref = &m_pObject->m_handleRef;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
                ref->DeleteThis();
        }
    }
};

template <int A, int B>
class BSUntypedPointerHandle {
public:
    uint32_t m_bits;
    BSUntypedPointerHandle() : m_bits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : m_bits(other.m_bits) {}
};



class HandleEntry {
public:
    uint32_t m_bits;
    Actor* m_object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

static inline void ReleaseRefObject(Actor* actor)
{
    if (actor == nullptr)
        return;
    NiRefObject* ref = &actor->m_handleRef;
    if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
        ref->DeleteThis();
}

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& out)
    {
        uint32_t bits = handle.m_bits;
        if (bits == 0) {
            Actor* old = out.m_pObject;
            out.m_pObject = nullptr;
            ReleaseRefObject(old);
            return false;
        }
        uint32_t index = bits & 0x1fffff;
        uint32_t age = bits & 0x3e00000;
        HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        Actor* found = entry.m_object;
        if (found != nullptr)
            found = reinterpret_cast<Actor*>(reinterpret_cast<char*>(found) - 0x20);
        Actor* old = out.m_pObject;
        if (old != found) {
            if (found != nullptr)
                _InterlockedIncrement(&found->m_handleRef.m_uiRefCount);
            out.m_pObject = found;
            ReleaseRefObject(old);
        }
        uint32_t stored = entry.m_bits;
        if ((stored & 0x4000000) != 0 && (stored & 0x3e00000) == age &&
            found != nullptr && (found->m_handleRef.m_uiRefCount >> 11) == (long)index)
            return out.m_pObject != nullptr;
        handle.m_bits = 0;
        out.m_pObject = nullptr;
        ReleaseRefObject(found);
        return false;
    }
};

struct ProcessActor {
    char m_padding[0x300];
    void* pCurrentProcess;
};

struct BGSProcessParams {
    ProcessActor* rProcessingActor;
};

class BGSProcessContext {
public:
    BGSProcessParams& rParams;
    void* rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

void BGSProcessContext_SetNodeSucceeded(BGSProcessContext* context);
void Actor_EndInterruptPackage(Actor* actor, bool bUnknown);

class BGSProcedureDialogueExecState {
protected:
    char m_base[8];
    float fEventWaitTimer;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hInitiatingActor;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTargetActor;
    char m_topic[8];
    bool bCompleted;
    void ProcessLow(BGSProcessContext& arContext);
};

// src: PC_PDB_2019 0x1406c8960
void BGSProcedureDialogueExecState::ProcessLow(BGSProcessContext& arContext)
{
    if (arContext.rParams.rProcessingActor->pCurrentProcess != nullptr)
    {
        NiPointer<Actor> spinitiatingActor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hInitiatingActor, spinitiatingActor);
        if (spinitiatingActor.m_pObject != nullptr)
            Actor_EndInterruptPackage(spinitiatingActor.m_pObject, false);

        NiPointer<Actor> sptargetActor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hTargetActor, sptargetActor);
        if (sptargetActor.m_pObject != nullptr)
            Actor_EndInterruptPackage(sptargetActor.m_pObject, false);

        bCompleted = true;
        BGSProcessContext_SetNodeSucceeded(&arContext);
    }
}
}   // namespace ns_BGSProcedureDialogueExecState_ProcessLow

// @f4 0x1406c9250  bssystem/bstcreatefactory.h:110
extern int32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
BSTArrayHeapAllocator* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* base);

struct UnkArray
{
    UnkArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct UnkList
{
    UnkList() { unk18 = false; }

    UnkArray unk00;
    bool unk18;
};

class BGSProcedureBase
{
public:
    void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }
    void operator delete(void* memory);

    BGSProcedureBase() : uiFlags(0), pFlagOverrides(0) {}
    virtual ~BGSProcedureBase();

    UnkList unk08;
    uint32_t uiFlags;
    uint64_t pFlagOverrides;
};

class BGSProcedureDialogue : public BGSProcedureBase
{
public:
    virtual ~BGSProcedureDialogue();
};

BGSProcedureBase* BSTDerivedCreator_BGSProcedureDialogue_IProcedure_Create()
{
    return new BGSProcedureDialogue();
}
