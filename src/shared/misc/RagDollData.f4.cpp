// Functions of shared/misc/RagDollData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "BSTSingletonImplicit.h"
#include "NiPoint3.h"

// @f4 0x1401e4420  bsanimation/BSAnimationGraphManager.h:157
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_HasRagdollFunctor {
extern __declspec(thread) uint32_t etMemContextS;

namespace BSContainer {
    enum ForEachResult {
        kContinue = 1
    };
}

class BShkbAnimationGraph;

template <class T, class RefCount>
class BSTSmartPointer {
public:
    T* ptr;
};

struct BSTSmartPointerIntrusiveRefCount {};

namespace RagdollSystemUtils {
    struct HasRagdollFunctor {
        bool bSuccess;
        BSContainer::ForEachResult operator()(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>& graph);
    };
}

struct GraphSmallArray {
    uint32_t capacity;
    BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>* heapData;
    BSTArrayBase count;

    BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>* GetData() {
        return (capacity & 0x80000000)
            ? reinterpret_cast<BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>*>(&heapData)
            : heapData;
    }
};

class BSAnimationGraphManager {
public:
    template <class Functor>
    void ForEachAnimationGraph(Functor& arFunctor);

    void* unk00;
    void* unk08;
    void* unk10[3];
    void* unk28[3];
    GraphSmallArray spGraphA;
    void* unk58[13];
    uint32_t unkC0;
    uint32_t unkC4;
    BSSpinLock slUpdateLock;
};

struct TagScope {
    uint32_t saved;
    TagScope(uint32_t val) : saved(etMemContextS) { etMemContextS = val; }
    ~TagScope() { etMemContextS = saved; }
};

// src: PC_PDB_2019 0x1401e4420
template <>
void BSAnimationGraphManager::ForEachAnimationGraph<RagdollSystemUtils::HasRagdollFunctor>(RagdollSystemUtils::HasRagdollFunctor& arFunctor)
{
    TagScope tag(0x73);
    BSAutoLock<BSSpinLock> guard(slUpdateLock);
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (uint32_t index = 0; index < spGraphA.count.size && result == BSContainer::kContinue; ++index) {
        result = arFunctor(spGraphA.GetData()[index]);
    }
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_HasRagdollFunctor

// @f4 0x1401e4550  bsanimation/BSAnimationGraphManager.h:157
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_InitRagdollFunctor {
struct Element { void* item; };

struct ElementList {
    uint32_t capacityFlags;
    Element* heapData;
    BSTArrayBase base;

    Element* begin() { return (capacityFlags & 0x80000000) ? reinterpret_cast<Element*>(&heapData) : heapData; }
};

struct BSAnimationGraphManager {
    char field_00[0x40];
    ElementList spGraphA;
    char field_58[0x70];
    BSSpinLock lock;
    void ForEachAnimationGraph(void* context);
};

extern __declspec(thread) uint32_t etMemContextS;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins);
uint32_t RagdollSystemUtils_InitRagdollFunctor_operator_call(void* context, Element* element);

struct AutoLock {
    BSSpinLock* lock;

    AutoLock(BSSpinLock* target) : lock(target) { BSSpinLock_Lock(lock, 0); }
    ~AutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

struct TagScope {
    uint32_t previous;
    TagScope(uint32_t value) { previous = etMemContextS; etMemContextS = value; }
    ~TagScope() { etMemContextS = previous; }
};

// Visits each element of a locked list until a visit reports failure.
void BSAnimationGraphManager::ForEachAnimationGraph(void* arFunctor)
{
    TagScope tag(0x73);
    {
        AutoLock guard(&lock);
        uint32_t result = 1;
        for (uint32_t index = 0; index < spGraphA.base.size && result == 1; ++index)
            result = RagdollSystemUtils_InitRagdollFunctor_operator_call(arFunctor, &spGraphA.begin()[index]);
    }
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_InitRagdollFunctor

// @f4 0x1401e4680  bsanimation/BSAnimationGraphManager.h:157
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_SyncFromTargetFunctor {
struct Element { void* item; };

struct ElementList {
    uint32_t capacityFlags;
    Element* heapData;
    BSTArrayBase base;

    Element* begin() { return (capacityFlags & 0x80000000) ? reinterpret_cast<Element*>(&heapData) : heapData; }
};

struct BSAnimationGraphManager {
    char field_00[0x40];
    ElementList spGraphA;
    char field_58[0x70];
    BSSpinLock lock;
    void ForEachAnimationGraph(void* context);
};

extern __declspec(thread) uint32_t etMemContextS;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins);
uint32_t AnimationSystemUtils_SyncFromTargetFunctor_operator_call(void* context, Element* element);

struct AutoLock {
    BSSpinLock* lock;

    AutoLock(BSSpinLock* target) : lock(target) { BSSpinLock_Lock(lock, 0); }
    ~AutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

struct TagScope {
    uint32_t previous;
    TagScope(uint32_t value) { previous = etMemContextS; etMemContextS = value; }
    ~TagScope() { etMemContextS = previous; }
};

// Visits each element of a locked list until a visit reports failure.
void BSAnimationGraphManager::ForEachAnimationGraph(void* arFunctor)
{
    TagScope tag(0x73);
    {
        AutoLock guard(&lock);
        uint32_t result = 1;
        for (uint32_t index = 0; index < spGraphA.base.size && result == 1; ++index)
            result = AnimationSystemUtils_SyncFromTargetFunctor_operator_call(arFunctor, &spGraphA.begin()[index]);
    }
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_SyncFromTargetFunctor
