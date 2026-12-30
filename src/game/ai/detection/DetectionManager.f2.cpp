// Functions of game/ai/detection/DetectionManager in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <new>
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "AIProcess.h"
#include "Actor.h"

// @f4 0x140f60810  game/ai/detection/DetectionManager.cpp:76
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_DetectionManager_QueueDetectionRequest {
#define BSTARRAY_SPECIAL_MEMBERS
extern float real_ff7fffff;
extern char BSTArrayBase_IAllocatorFunctor_vftable[], BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

extern __declspec(thread) unsigned etMemContextS;
class MemoryContext {
    unsigned previous;
public:
    explicit MemoryContext(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContext() { etMemContextS = previous; }
};
class AITimeStamp {
public:
    AITimeStamp &operator=(const AITimeStamp &rhs) { fTimeStamp = rhs.fTimeStamp; return *this; }
    float fTimeStamp;
    bool operator<(AITimeStamp rhs) const { return fTimeStamp < rhs.fTimeStamp; }
};
template<class T> class NiPointer {
public:
    void Set(T *p) {
        if (m_pObject != p) {
            T *old = m_pObject;
            if (p) p->IncRefCount();
            m_pObject = p;
            if (old) old->DecRefCount();
        }
    }
    T *m_pObject;
    NiPointer() : m_pObject(0) {}
    NiPointer(T *p) : m_pObject(p) { if (p) p->IncRefCount(); m_pObject = p; }
    NiPointer(const NiPointer &rhs) throw() : m_pObject(rhs.m_pObject) {
        if (rhs.m_pObject) rhs.m_pObject->IncRefCount();
        m_pObject = rhs.m_pObject;
    }
    ~NiPointer() throw() { if (m_pObject) m_pObject->DecRefCount(); }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};


struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;


template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.m_pObject->m_uiRefCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.m_pObject != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;


class ActorKnowledge : public NiRefObject {
public:
    ActorHandle hOwner, hTarget;
    int eFactionFightReaction;
    AITimeStamp fShouldAttackTargetTimeStamp;
    float fDamagePerSecond;
    class DetectionState *spDetectionState;
    struct : BSTArrayHeapAllocator, BSTArrayBase {} ListenerArray;
    int iFlags;
    AITimeStamp fDetectionQueuedTimeStamp;
};
class DetectionQueueHeap : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    struct AllocatorFunctor { const void *vtable; BSTArrayHeapAllocator *allocator; };
    unsigned AppendSlot(AllocatorFunctor &allocator) throw() {
        unsigned allocSize = capacity;
        allocator.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable; allocator.allocator = this;
        unsigned index = AddUninitialized(reinterpret_cast<IAllocatorFunctor &>(allocator), allocSize, sizeof(NiPointer<ActorKnowledge>));
        allocator.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        return index;
    }
};
extern unsigned BSTBinaryHeap_MoveUp_NiPointer(DetectionQueueHeap *, unsigned) throw();
extern unsigned BSTBinaryHeap_MoveDown_NiPointer(DetectionQueueHeap *, unsigned) throw();
class DetectionManager {
    DetectionQueueHeap DetectionQueue;
    BSSpinLock DetectionQueueLock;
protected:
    void QueueDetectionRequest(ActorKnowledge *, AITimeStamp) throw();
};

// src: PC_PDB_2019 0x140f60810
void DetectionManager::QueueDetectionRequest(ActorKnowledge *apActorKnowledge, AITimeStamp afTimeStamp) throw()
{
    MemoryContext context(0x70);
    BSAutoLock<BSSpinLock> lock(DetectionQueueLock);
    if (real_ff7fffff == apActorKnowledge->fDetectionQueuedTimeStamp.fTimeStamp) {
        apActorKnowledge->fDetectionQueuedTimeStamp = afTimeStamp;
        {
            NiPointer<ActorKnowledge> knowledge(apActorKnowledge);
            DetectionQueueHeap::AllocatorFunctor allocator;
            unsigned index = DetectionQueue.AppendSlot(allocator);
            if (index != ~0u) {
                new (static_cast<NiPointer<ActorKnowledge> *>(DetectionQueue.data) + index) NiPointer<ActorKnowledge>(knowledge);
                BSTBinaryHeap_MoveUp_NiPointer(&DetectionQueue, index);
            }
        }
        const ActorHandle handle = apActorKnowledge->hTarget;
        NiPointer<Actor> sptarget;
        ActorManager::GetSmartPointer(handle, sptarget);
        if (sptarget.m_pObject && sptarget.m_pObject->pCurrentProcess)
            sptarget.m_pObject->pCurrentProcess->SetShouldCalculateLight();
    } else if (afTimeStamp < apActorKnowledge->fDetectionQueuedTimeStamp) {
        apActorKnowledge->fDetectionQueuedTimeStamp = afTimeStamp;
        NiPointer<ActorKnowledge> knowledge(apActorKnowledge);
        unsigned index = ~0u;
        for (unsigned i = 0; i < DetectionQueue.size && index == ~0u; ++i)
            if (static_cast<NiPointer<ActorKnowledge> *>(DetectionQueue.data)[i].m_pObject == knowledge.m_pObject)
                index = i;
        if (index < DetectionQueue.size && BSTBinaryHeap_MoveUp_NiPointer(&DetectionQueue, index) == index)
            BSTBinaryHeap_MoveDown_NiPointer(&DetectionQueue, index);
    }
}
}   // namespace ns_DetectionManager_QueueDetectionRequest
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
