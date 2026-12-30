// Functions of shared/speedtree/BSTreeManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include <new>
#include <stdexcept>
#include <vector>
#include "MemoryManager.h"
#include <string.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "shared/CountedList.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/ManagedObject.h"
#include "shared/OwnerStandIn.h"
#include "shared/RefBase.h"
#include "shared/SortedRange.h"
#include "shared/VtableObject.h"
#include "NiPoint2.h"
#include "NiPointer.h"
#include "NiAVObject.h"
#include "shared/ArrayEqualFunctor.h"
#include "BSTArray_inst.h"
#include "Setting.h"
#include "types/BSLeafAnimNode.h"
#include "types/OBJ_TREE.h"
#include "types/BSTreeNode.h"
#include "types/BSTreeManager.h"

// @f4 0x140694e90  shared/speedtree/BSTreeManager.cpp:98
namespace ns_BSTreeManager_ctor {
// addr: 0x140694e90
// src: reasoned; PC_PDB_2019 0x140694e90 (BSTreeManager constructor)

extern __declspec(thread) uint32_t etMemContextS;

struct MemContextScope
{
    uint32_t saved;
    MemContextScope(uint32_t ctx) throw() : saved(etMemContextS) { etMemContextS = ctx; }
    ~MemContextScope() throw() { etMemContextS = saved; }
};

struct Settings
{
    char pad00[0x328];
    float value;
};

extern class LocalBSTreeManager* BSTSingletonSDMBase_pinstanceS_BSTreeManager;
extern bool BSTreeManager_bForceFullDetail_uValue_str;
extern bool BSTreeManager_bEnableTrees_uValue_str;
extern bool BSTreeManager_bEnableTreeAnimations_uValue_str;
extern Settings* BSShaderManager_St;

extern "C" void BSTArrayBase_ctor(void*);
extern "C" void BSTArrayHeapAllocator_ctor(void*);

struct LocalBSTArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    LocalBSTArray() throw() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
};


template <class T>
struct BSTSingletonExplicit
{
    BSTSingletonExplicit() throw() { BSTSingletonSDMBase_pinstanceS_BSTreeManager = static_cast<T*>(this); }
};

struct SpinLock
{
    BSSpinLock lock;
    SpinLock() throw() { lock.owningThread = 0; lock.lockCount = 0; (void)lock; }
};

class LocalBSTreeManager : public BSTSingletonExplicit<LocalBSTreeManager>
{
public:
    LocalBSTreeManager();

    char pad00;
    bool bTreesEnabled;
    bool bTreeAnimationsEnabled;
    bool m_bForceFullDetail;
    void* pICamera;
    SpinLock kSkinnedLock;
    SpinLock kTreeLock;
    LocalBSTArray skinned;
    LocalBSTArray sorted;
    LocalBSTArray tree;
    char pad68[8];
    NiPoint2 kWindDir;
    float fWindStrength;
    float fLastUpdateTime;
    float fLodDistSqr;
};

LocalBSTreeManager::LocalBSTreeManager() : pICamera(0)
{
    kWindDir.x = 0.0f;
    kWindDir.y = 1.0f;
    MemContextScope scope(0x47);
    m_bForceFullDetail = BSTreeManager_bForceFullDetail_uValue_str;
    fWindStrength = 0.0300000012f;
    BSShaderManager_St->value = 3.0f;
    bTreesEnabled = BSTreeManager_bEnableTrees_uValue_str;
    bTreeAnimationsEnabled = BSTreeManager_bEnableTreeAnimations_uValue_str;
    fLodDistSqr = 3.402823466e+38F;
}
}   // namespace ns_BSTreeManager_ctor

// @f4 0x140694ff0  shared/speedtree/BSTreeManager.cpp:122
namespace ns_BSTreeManager_SetCullingCamera {
struct BSTreeManager {
    uint64_t unk00;
    void* pICamera;
    void SetCullingCamera(void* value);
};

void BSTreeManager::SetCullingCamera(void* apICamera) {
    pICamera = apICamera;
}
}   // namespace ns_BSTreeManager_SetCullingCamera

// @f4 0x140695940  shared/speedtree/BSTreeManager.cpp:608
namespace ns_BSTreeManager_RemoveAllTrees {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  T &operator[](unsigned i) { return static_cast<T *>(this->data)[i]; }
  void Remove(unsigned aiIndex, unsigned aiHowMany) throw();
  void DestructItems(unsigned aiStartIndex, unsigned aiCount) throw() {
    T *next = static_cast<T *>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
      next->~T();
  }
  void Clear() throw() {
    if (this->data) {
      DestructItems(0, size);
      this->Deallocate();
      size = 0;
    }
  }
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned *apuiInitFence) throw();

class BaseTreeData {
public:
  long refCount;
  ~BaseTreeData() throw();
  static void operator delete(void *apMem) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer)->Deallocate(apMem, false);
  }
};
class TESBoundObject {
public:
  char boundModelNameAndProduce[0x108];
};
class TESObjectTREE : public TESBoundObject {
public:
  BaseTreeData *pBaseData;
};
class TESObjectREFR {
public:
  char referenceState[0xe0];
  TESBoundObject *objectReference;
  TESBoundObject *GetObjectReference() const { return objectReference; }
};
class NiAVObject : public NiRefObject {
public:
  char objectData[0x110 - 0x10];
  TESObjectREFR *uiUserData;
};
class BSTreeNode : public NiAVObject {};

class BSTreeManager {
public:
  struct IQueryCullingCamera;
  char singleton;
  bool bTreesEnabled;
  bool bTreeAnimationsEnabled;
  bool m_bForceFullDetail;
  IQueryCullingCamera *pICamera;
  BSSpinLock kSkinnedLock;
  BSSpinLock kTreeLock;
  BSTArray<NiPointer<BSTreeNode> > kSkinnedTreeList;
  BSTArray<BSTreeNode *> kSortedVisibleTreeA;
  BSTArray<NiPointer<BSLeafAnimNode> > kTreeList;
  void RemoveAllTrees();
};

// src: PC_PDB_2019 0x140695940
void BSTreeManager::RemoveAllTrees() {
  {
    BSAutoLock<BSSpinLock> lock(kSkinnedLock);
    for (int i = kSkinnedTreeList.size - 1; i >= 0; --i) {
      BSTreeNode *node = kSkinnedTreeList[i];
      kSkinnedTreeList.Remove(i, 1);
      TESObjectTREE *tree =
          node->uiUserData
              ? static_cast<TESObjectTREE *>(node->uiUserData->GetObjectReference())
              : 0;
      if (tree) {
        BaseTreeData *data = tree->pBaseData;
        if (data) {
          unsigned uiCount = _InterlockedDecrement(&data->refCount);
          if (uiCount == 0) {
            tree->pBaseData = 0;
            delete data;
          }
        }
      }
    }
  }
  unsigned thread = GetCurrentThreadId();
  long *count = reinterpret_cast<long *>(const_cast<uint32_t *>(&kTreeLock.lockCount));
  if (kTreeLock.owningThread == thread) {
    _InterlockedIncrement(count);
  } else {
    unsigned spins = 0;
    while (_InterlockedCompareExchange(count, 1, 0)) {
      if (spins < 10000) {
        ++spins;
        Sleep(0);
      } else {
        Sleep(1);
      }
    }
    kTreeLock.owningThread = thread;
    _mm_mfence();
  }
  kTreeList.Clear();
  kTreeLock.Unlock();
}
}   // namespace ns_BSTreeManager_RemoveAllTrees

// @f4 0x140695b20  shared/speedtree/BSTreeManager.cpp:740
namespace ns_BSTreeManager_SortBranches {
class NiAVObject
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98;
    NiPoint3 worldPosition;   // 0xa0
};

// src: reasoned name (sorts the array of NiAVObject pointers in BSTreeManager::AddSkinnedTree)
// Orders the objects by rising height in the world.
int CompareHeight(const NiAVObject* apOp1, const NiAVObject* apOp2)
{
    const float difference = apOp1->worldPosition.z - apOp2->worldPosition.z;
    if (!(difference >= 0.0f))
        return -1;
    return difference > 0.0f;
}
}   // namespace ns_BSTreeManager_SortBranches

// @f4 0x140696110  shared/speedtree/BSTreeManager.cpp:402

// Stores the incoming value into the object's field.
void BSTreeManager::SetTreesEnabled(bool value) { bTreesEnabled = value; }

// @f4 0x140696120  shared/speedtree/BSTreeManager.cpp:762
namespace ns_BSTreeManager_UpdateBranchAnimations {
class BSTreeNode;
class TESObjectTREE;
struct BaseTreeData;
extern "C" void UpdateBranchAnimations_Impl(void* self, void* a2, void* a3, void* a4, float a5);

extern "C" void BSTreeManager_UpdateBranchAnimations(const BSTreeManager* self, void* apTreeNode, void* apTreeRef, void* apBaseData)
{
    float value = self->fWindStrength;
    void* r10 = apBaseData;
    void* p20 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(apBaseData) + 0x20);
    void* p8 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r10) + 8);
    UpdateBranchAnimations_Impl(apTreeNode, reinterpret_cast<uint8_t*>(apTreeRef) + 0xD8, p8, p20, value);
}
}   // namespace ns_BSTreeManager_UpdateBranchAnimations

// @f4 0x1406961c0  shared/speedtree/BSTreeManager.cpp:658
namespace ns_BSTreeManager_SetTreeFlexibility {
// src: PC_PDB_2019 0x1406961c0
struct TESObjectTREE;  // src: PDB 1.10.155

struct BSTreeManager  // src: PDB 1.10.155
{
    enum etTreePart  // src: PDB 1.10.155
    {
        TREE_PART_TRUNK,
        TREE_PART_BRANCH,
        TREE_PART_LEAF,
    };

    void SetTreeFlexibility(TESObjectTREE* apBaseTree, float afValue, etTreePart aeTreePart);
};


struct TESObjectTREE  // src: PDB 1.10.155
{
    char base[216];
    OBJ_TREE Data;
};

void BSTreeManager::SetTreeFlexibility(TESObjectTREE* apBaseTree, float afValue, etTreePart aeTreePart)  // src: PC_PDB_2019 0x1406961c0
{
    switch (aeTreePart)
    {
    case TREE_PART_TRUNK:
        apBaseTree->Data.fTrunkFlexibility = afValue;
        apBaseTree->Data.fTrunkAmplitude = afValue * 0.1f * 0.4f;
        break;

    case TREE_PART_BRANCH:
    {
        float amplitude = 0.4f;
        apBaseTree->Data.fBranchFlexibility = afValue;
        float value = afValue * 0.1f;
        float frequency = 0.0f;
        float scaled = value * 0.4f;
        if (!(scaled > 0.4f))
        {
            amplitude = scaled;
            if (!(scaled >= 0.0f))
                amplitude = 0.0f;
        }
        apBaseTree->Data.fBackAmplitude = amplitude;
        apBaseTree->Data.fFrontAmplitude = amplitude * 0.75f;
        apBaseTree->Data.fSideAmplitude = amplitude * 0.85f;
        float chosen = 5.0f;
        float frequencyScaled = value * chosen;
        if (frequencyScaled > chosen || (chosen = frequencyScaled, frequencyScaled >= 0.0f))
            frequency = chosen;
        apBaseTree->Data.fFrontFrequency = frequency;
        apBaseTree->Data.fBackFrequency = frequency;
        apBaseTree->Data.fSideFrequency = frequency * 0.8f;
        break;
    }

    case TREE_PART_LEAF:
    {
        float amplitude = 10.0f;
        float value = afValue * 0.1f;
        float frequency = 0.0f;
        float scaled = value * 10.0f;
        if (!(scaled > 10.0f))
        {
            amplitude = scaled;
            if (!(scaled >= 0.0f))
                amplitude = 0.0f;
        }
        float chosen = 5.0f;
        float frequencyScaled = value * chosen;
        if (frequencyScaled > chosen || (chosen = frequencyScaled, frequencyScaled >= 0.0f))
            frequency = chosen;
        apBaseTree->Data.fLeafAmplitude = amplitude;
        apBaseTree->Data.fLeafFrequency = frequency;
        break;
    }
    }
}
}   // namespace ns_BSTreeManager_SetTreeFlexibility

// @f4 0x140696fd0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSTreeManager_lambda_e669d7a9_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BSTreeManager_lambda_e669d7a9_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BSTreeManager_lambda_e669d7a9_operator_call

// @f4 0x140697050  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSTreeManager_lambda_14de41dc_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BSTreeManager_lambda_14de41dc_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BSTreeManager_lambda_14de41dc_operator_call

// @f4 0x1406970e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSTreeManager_lambda_b986e69e_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool BSTreeManager_lambda_b986e69e_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BSTreeManager_lambda_b986e69e_operator_call

// @f4 0x140697130  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSTreeManager_lambda_b986e69e_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x1406971b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSTreeManager_lambda_50590b6e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BSTreeManager_lambda_50590b6e_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BSTreeManager_lambda_50590b6e_operator_call

// @f4 0x1406971d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSTreeManager_lambda_50590b6e_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BSTreeManager_lambda_50590b6e_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BSTreeManager_lambda_50590b6e_helper_func_cdecl

// @f4 0x140697200  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_BSLeafAnimNode {
struct BSLeafAnimNode {
    void* field_00;
    unsigned int m_uiRefCount;
};

struct RefPointer {
    RefPointer(BSLeafAnimNode* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->m_uiRefCount));
        }
    }
    BSLeafAnimNode* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_Add_BSLeafAnimNode(RefArray* array, BSLeafAnimNode* aP0)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(aP0);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSLeafAnimNode

// @f4 0x140697270  bscore/BSTArray.inl:629
namespace ns_BSTArray_NiPointer_BSTreeNode_BSTArrayHeapAllocator_Add_BSTreeNode {

struct RefPointer {
    RefPointer(BSTreeNode* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->m_uiRefCount));
        }
    }
    BSTreeNode* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_NiPointer_BSTreeNode_BSTArrayHeapAllocator_Add_BSTreeNode(RefArray* array, BSTreeNode* aP0)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(aP0);
    }
    return index;
}
}   // namespace ns_BSTArray_NiPointer_BSTreeNode_BSTArrayHeapAllocator_Add_BSTreeNode

// @f4 0x140697470  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_NiAVObject_int {

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned index) { return QBuffer()[index]; }
};

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T,A>&, F&, unsigned, unsigned);

typedef NiAVObject* ItemPtr;
typedef int ItemOrder(const NiAVObject*, const NiAVObject*);

// src: PC_PDB_2019 0x140697470
template <>
unsigned ArrayPartitionRecursive<ItemPtr, ItemOrder, BSTArrayHeapAllocator>(
    BSTArray<ItemPtr,BSTArrayHeapAllocator>& arArray, ItemOrder& arFunctor,
    unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const ItemPtr& pivot = arArray[aiLowIndex];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot) > 0)
            --last;
        while (left < last && arFunctor(arArray[left], pivot) <= 0)
            ++left;
        if (left < last) {
            ItemPtr* buffer = arArray.QBuffer();
            ItemPtr* lower = buffer + left;
            ItemPtr* upper = buffer + last;
            ItemPtr temp = *lower;
            *lower = *upper;
            *upper = temp;
        }
    }
    ItemPtr& first = arArray[aiLowIndex];
    ItemPtr& end = arArray[last];
    ItemPtr temp = first;
    first = end;
    end = temp;
    return last;
}
}   // namespace ns_ArrayPartitionRecursive_NiAVObject_int

// @f4 0x140697560  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_BSTreeNode_DoSortTrees_BSTArrayHeapAllocator {
unsigned int ArrayPartitionRecursive_BSTreeNode_DoSortTrees_BSTArrayHeapAllocator(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_BSTreeNode_DoSortTrees_BSTArrayHeapAllocator(SortedRange* arArray, void* arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
    while (aiLowIndex < aiHighIndex) {
        unsigned int split = ArrayPartitionRecursive_BSTreeNode_DoSortTrees_BSTArrayHeapAllocator(arArray, arFunctor, aiLowIndex, aiHighIndex);
        if (split != 0) {
            ArrayQuickSortRecursive_BSTreeNode_DoSortTrees_BSTArrayHeapAllocator(arArray, arFunctor, aiLowIndex, split - 1);
        }
        if (split >= arArray->count - 1) {
            break;
        }
        aiLowIndex = split + 1;
    }
}
}   // namespace ns_ArrayQuickSortRecursive_BSTreeNode_DoSortTrees_BSTArrayHeapAllocator

// @f4 0x1406975f0  bscore/bstarrayalg.inl:75
unsigned int ArrayPartitionRecursive_NiAVObject_int(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_NiAVObject_int(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = ArrayPartitionRecursive_NiAVObject_int(range, items, low, high);
        if (split != 0) {
            ArrayQuickSortRecursive_NiAVObject_int(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}

// @f4 0x140697750  bscore/bstarrayalg.h:197
namespace ns_Find_NiMatrix3 {
struct __declspec(align(16)) NiPoint4 {
    float m_pt[4];

    bool operator==(const NiPoint4& rhs) const {
        enum { allTrue = 0x80, allFalse = 0x20 };
        const int mask = _mm_movemask_ps(_mm_cmpeq_ps(_mm_load_ps(m_pt), _mm_load_ps(rhs.m_pt)));
        const unsigned int conditions = mask == 15 ? allTrue : mask == 0 ? allFalse : 0;
        return (conditions & allTrue) != 0;
    }
};

class NiMatrix3 {
public:
    NiPoint4 m_pEntry[3];

    bool operator==(const NiMatrix3& rhs) const {
        return m_pEntry[0] == rhs.m_pEntry[0] && m_pEntry[1] == rhs.m_pEntry[1] && m_pEntry[2] == rhs.m_pEntry[2];
    }
};


template <class T, class F, class A, class V>
unsigned int Find(const BSTArray<T, A>&, const V&, unsigned int, const F&);

// src: PC_PDB_2019 0x140697750
template <>
unsigned int Find<NiMatrix3, ArrayEqualFunctor<NiMatrix3, NiMatrix3>, BSTArrayHeapAllocator, NiMatrix3>(
    const BSTArray<NiMatrix3, BSTArrayHeapAllocator>& arArray, const NiMatrix3& arValue,
    unsigned int aiStartIndex, const ArrayEqualFunctor<NiMatrix3, NiMatrix3>& arFunctor)
{
    unsigned int found = ~0u;
    const unsigned int size = arArray.size;
    for (unsigned int i = aiStartIndex; i < size && found == ~0u; ++i) {
        if (arFunctor(static_cast<const NiMatrix3*>(arArray.data)[i], arValue))
            found = i;
    }
    return found;
}
}   // namespace ns_Find_NiMatrix3

// @f4 0x140697950  shared/speedtree/BSTreeManager.cpp:80
namespace ns_BSTreeNodeUtils_Iterate_NiPointer {
int64_t BSPrecisionTimer_GetTimer();  // current tick count
extern int64_t BSTreeNodeUtils_kTreeAnimationTimer;  // budget start tick
extern int64_t BSTreeNodeUtils_kTreeAnimationTimer_iTargetTime;  // budget length

struct ItemData
{
	uint8_t unk000[0xE0];
	void*   unkE0;  // E0
};

struct Item
{
	bool IsActive() const { return ((flags >> 42) & 1) != 0; }

	uint8_t   unk000[0xA0];
	float     position[4];  // A0
	uint8_t   unk0B0[0x58];
	uint64_t  flags;        // 108
	ItemData* data;         // 110
	uint8_t   unk118[0xA8];
	float     distanceSq;   // 1C0
	uint32_t  pad1C4;       // 1C4
	uint32_t  pad1C8;       // 1C8
	float     elapsed;      // 1CC
};

struct ItemArray
{
	Item**   data;      // 00
	uint32_t capacity;  // 08
	uint32_t pad0C;     // 0C
	uint32_t size;      // 10
};

struct UpdateTreeAnimationsFunctor
{
	__m128    origin;   // 00
	float     fUpdateTime;    // 10
	uint32_t  pad14;    // 14
	uint32_t* uiNumTreesUpdated;  // 18
};

void BSTreeNodeUtils_Iterate(ItemArray& arContainer, UpdateTreeAnimationsFunctor& arFunc)
{
	for (uint32_t i = 0; i < arContainer.size; ++i) {
		if ((i & 3) == 0 && BSPrecisionTimer_GetTimer() - BSTreeNodeUtils_kTreeAnimationTimer > BSTreeNodeUtils_kTreeAnimationTimer_iTargetTime)
			return;
		Item* item = arContainer.data[i];
		if (item && item->data && item->data->unkE0 && item->IsActive()) {
			item->elapsed += arFunc.fUpdateTime;
			__m128 diff = _mm_sub_ps(_mm_loadu_ps(item->position), arFunc.origin);
			__m128 sq = _mm_mul_ps(diff, diff);
			__m128 yz = _mm_shuffle_ps(sq, sq, _MM_SHUFFLE(2, 1, 2, 1));
			sq = _mm_add_ss(sq, yz);
			yz = _mm_shuffle_ps(yz, yz, _MM_SHUFFLE(1, 1, 1, 1));
			_mm_store_ss(&item->distanceSq, _mm_add_ss(sq, yz));
			++*arFunc.uiNumTreesUpdated;
		}
	}
}
}   // namespace ns_BSTreeNodeUtils_Iterate_NiPointer

// @f4 0x140697a20  bscore/bstarrayalg.inl:99
namespace ns_QuickSort_BSTreeNode_DoSortTrees_BSTArrayHeapAllocator {
uint32_t ArrayPartitionRecursive_BSTreeNode_DoSortTrees_BSTArrayHeapAllocator(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_BSTreeNode_DoSortTrees_BSTArrayHeapAllocator(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_BSTreeNode_DoSortTrees_BSTArrayHeapAllocator(CountedList* arArray, void* arFunctor) {
    uint32_t count = arArray->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_BSTreeNode_DoSortTrees_BSTArrayHeapAllocator(arArray, arFunctor, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_BSTreeNode_DoSortTrees_BSTArrayHeapAllocator(arArray, arFunctor, 0, found - 1);
            }
            if (found < arArray->count - 1) {
                ArrayQuickSortRecursive_BSTreeNode_DoSortTrees_BSTArrayHeapAllocator(arArray, arFunctor, found + 1, last);
            }
        }
    }
}
}   // namespace ns_QuickSort_BSTreeNode_DoSortTrees_BSTArrayHeapAllocator

// @f4 0x140697aa0  bscore/bstarrayalg.inl:99
namespace ns_QuickSort_NiAVObject_int {
uint32_t ArrayPartitionRecursive_NiAVObject_int(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_NiAVObject_int(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_NiAVObject_int(CountedList* arArray, void* arFunctor) {
    uint32_t count = arArray->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_NiAVObject_int(arArray, arFunctor, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_NiAVObject_int(arArray, arFunctor, 0, found - 1);
            }
            if (found < arArray->count - 1) {
                ArrayQuickSortRecursive_NiAVObject_int(arArray, arFunctor, found + 1, last);
            }
        }
    }
}
}   // namespace ns_QuickSort_NiAVObject_int

// @f4 0x140697b20  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTreeNode_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTreeNode_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTreeNode_BSTArrayHeapAllocator_ctor

// @f4 0x140697b40  bscore/BSTArray.inl:72
namespace ns_BSTArray_BoneData_BSTArrayHeapAllocator_ctor {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    int m10; // +0x10
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
void BSTArrayBase_ctor(void*);
unsigned char BSTArrayBase_InitialReserve(void*, void*, int, int);
void BSTArrayHeapAllocator_ctor(void*, int, int);

void* BSTArray_BoneData_BSTArrayHeapAllocator_ctor(Object* apArg1, int aiReserveSize, int aiInitialSize)
{
    StackObj20 tmp;
    BSTArrayHeapAllocator_ctor(apArg1, aiReserveSize, aiInitialSize);
    BSTArrayBase_ctor(&apArg1->m10);
    tmp.m0 = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    apArg1->m10 = 0;
    tmp.m8 = apArg1;
    if ((BSTArrayBase_InitialReserve(&apArg1->m10, &tmp, ((unsigned int)aiReserveSize > (unsigned int)aiInitialSize ? aiReserveSize : aiInitialSize), 0x40)) != 0 && aiInitialSize != 0)
    {
        apArg1->m10 = aiInitialSize;
    }
    return apArg1;
}
}   // namespace ns_BSTArray_BoneData_BSTArrayHeapAllocator_ctor

// @f4 0x140697bd0  bscore/BSTArray.inl:43
namespace ns_BSTArray_NiPointer_BSLeafAnimNode_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_NiPointer_BSLeafAnimNode_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NiPointer_BSLeafAnimNode_BSTArrayHeapAllocator_ctor

// @f4 0x140697bf0  bscore/BSTArray.inl:43
namespace ns_BSTArray_NiPointer_BSTreeNode_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_NiPointer_BSTreeNode_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NiPointer_BSTreeNode_BSTArrayHeapAllocator_ctor

// @f4 0x140697c10  bscore/BSTArray.inl:43
namespace ns_BSTArray_NiMatrix3_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_NiMatrix3_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NiMatrix3_BSTArrayHeapAllocator_ctor

// @f4 0x140697c80  bsshader/BSFadeNodeCuller.h:47
namespace ns_BSFadeNodeCuller_ctor {
extern char BSFadeNodeCuller_vftable;

void NiCullingProcess_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* BSFadeNodeCuller_ctor(VtableObject* object)
{
    NiCullingProcess_ctor(object);
    object->vtable = &BSFadeNodeCuller_vftable;
    return object;
}
}   // namespace ns_BSFadeNodeCuller_ctor

// @f4 0x140697cb0  shared/tesforms/objects/tesobjecttree_defs.h:95
namespace ns_BaseTreeData_ctor {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTArray<BoneData,BSTArrayHeapAllocator>::BSTArray(uint,uint)  // src: modding community (Buffout 4 PDB)
void BSTArray_BoneData_BSTArrayHeapAllocator_ctor(void* array, uint32_t count, uint32_t capacity);

// An array whose first block has a given size.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BoneDataArray {
    BoneDataArray(uint32_t count) { BSTArray_BoneData_BSTArrayHeapAllocator_ctor(this, count, count); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The bones of a tree model.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BaseTreeData {
public:
    BaseTreeData(uint32_t boneCount);

    uint32_t flags;
    BoneDataArray bones;
    BSTArray branches;
};

// src: modding community (Buffout 4 PDB)
BaseTreeData::BaseTreeData(uint32_t auiBranches) : flags(0), bones(auiBranches)
{
}
}   // namespace ns_BaseTreeData_ctor

// @f4 0x140697d60  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTreeNode_BSTArrayHeapAllocator_dtor {
struct BSTreeNode;  // BSTreeNode
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTreeNode*, BSTArrayHeapAllocator>
struct BSTreeNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTreeNode_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTreeNodePtrArray::BSTArray_BSTreeNode_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTreeNode_BSTArrayHeapAllocator_dtor

// @f4 0x140697da0  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiPointer_BSLeafAnimNode_BSTArrayHeapAllocator_dtor {
struct Elem { RefBase* obj; };

struct ScrapArr {
    Elem* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_NiPointer_BSLeafAnimNode_BSTArrayHeapAllocator_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr::BSTArray_NiPointer_BSLeafAnimNode_BSTArrayHeapAllocator_dtor() {
    Elem* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace ns_BSTArray_NiPointer_BSLeafAnimNode_BSTArrayHeapAllocator_dtor

// @f4 0x140697e10  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiPointer_BSTreeNode_BSTArrayHeapAllocator_dtor {
struct Elem { RefBase* obj; };

struct ScrapArr {
    Elem* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_NiPointer_BSTreeNode_BSTArrayHeapAllocator_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr::BSTArray_NiPointer_BSTreeNode_BSTArrayHeapAllocator_dtor() {
    Elem* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace ns_BSTArray_NiPointer_BSTreeNode_BSTArrayHeapAllocator_dtor

// @f4 0x140698010  shared/speedtree/BSTreeManager.cpp:188
namespace ns_UpdateSkinnedTreeAnimationsFunctor_operator_call {
// src: PC_PDB_2019 0x140698010 (declaration types; members are read and written at byte offsets)

void UpdateBranchAnimations_Impl(uint8_t*, uint8_t*, uint8_t*, uint8_t*, float);
void NiAVObject_UpdateSelected(uint8_t*, uint8_t*);

struct Acce0_uint64_t {
    uint8_t pad[0xe0];
    uint64_t f;
    uint64_t Get() const { return f; }
};

void UpdateSkinnedTreeAnimationsFunctor_operator_call(uint8_t* self, uint8_t* apTreeNode)
{
    uint64_t UpdateData[4];
    uint64_t v0;
    uint64_t t0;
    if (((uint64_t)apTreeNode != (uint64_t)0)) {
            v0 = (*(uint64_t*)(apTreeNode + 0x110) != (uint64_t)0) ? ((const Acce0_uint64_t*)(*(uint64_t*)(apTreeNode + 0x110)))->Get() : (uint64_t)0;
        if ((v0 != (uint64_t)0)) {
            t0 = *(uint64_t*)((uint8_t*)(uint8_t*)v0 + 0x108);
            if ((t0 != (uint64_t)0)) {
                *(float*)(apTreeNode + 0x1cc) = (*(float*)(apTreeNode + 0x1cc) + *(float*)(self));
                UpdateBranchAnimations_Impl(apTreeNode, (uint8_t*)(v0 + (uint64_t)0xd8), (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x8), (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x20), *(float*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x10) + 0x78));
                *(uint64_t*)(apTreeNode + 0x108) = (*(uint64_t*)(apTreeNode + 0x108) | (uint64_t)0x10);
                *(float*)(UpdateData) = 0.0f;
                *(uint64_t*)((uint8_t*)UpdateData + 0x8) = (uint64_t)0;
                *(uint64_t*)((uint8_t*)UpdateData + 0x14) = (uint64_t)0;
                *(uint32_t*)((uint8_t*)UpdateData + 0x10) = 0x200;
                NiAVObject_UpdateSelected(apTreeNode, ((uint8_t*)UpdateData));
                *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x8)) = (*(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x8)) + 1);
            }
        }
    }
}
}   // namespace ns_UpdateSkinnedTreeAnimationsFunctor_operator_call

// @f4 0x140698150
namespace ns_NiPointer_BSTreeNode_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* NiPointer_BSTreeNode_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_NiPointer_BSTreeNode_scalar_deleting_dtor

// @f4 0x1406981c0
struct NiCullingProcess;
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void NiCullingProcess_dtor(NiCullingProcess* process);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

NiCullingProcess* BSFadeNodeCuller_scalar_deleting_dtor(NiCullingProcess* process, uint32_t deletionFlags)
{
    NiCullingProcess_dtor(process);
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, process, false);
    }
    return process;
}

// @f4 0x140698230  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTreeNode_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTreeNode_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSTreeNode_BSTArrayHeapAllocator_Add

// @f4 0x140698290  bscore/BSTArray.inl:584
namespace ns_BSTArray_NiMatrix3_BSTArrayHeapAllocator_Add {
// Row data of a 3x3 rotation matrix, stored as three 16-byte rows.  src: PC_PDB_2019 layout
struct __declspec(align(16)) NiPoint4 {
    float x, y, z, w;
};

struct NiMatrix3 {
    NiPoint4 m_pEntry[3];

    NiMatrix3(const NiMatrix3& other)
    {
        _mm_store_ps(&m_pEntry[0].x, _mm_load_ps(&other.m_pEntry[0].x));
        _mm_store_ps(&m_pEntry[1].x, _mm_load_ps(&other.m_pEntry[1].x));
        _mm_store_ps(&m_pEntry[2].x, _mm_load_ps(&other.m_pEntry[2].x));
    }
};

// Private array template until the shared BSTArray lands.  src: PC_PDB_2019 layout
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& aValue);

    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

// src: PC_PDB_2019 0x140698290
template <>
uint32_t BSTArray<NiMatrix3, BSTArrayHeapAllocator>::Add(const NiMatrix3& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t count = capacity;
    uint32_t index = BSTArrayBase::AddUninitialized(functor, count, sizeof(NiMatrix3));
    if (index != 0xFFFFFFFF) {
        new (&(*this)[index]) NiMatrix3(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_NiMatrix3_BSTArrayHeapAllocator_Add

// @f4 0x140698320  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSTreeNode_BSTArrayHeapAllocator_AddUninitialized {
struct BSTreeNode;  // BSTreeNode

// BSTArray<BSTreeNode*, BSTArrayHeapAllocator>
struct BSTreeNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTreeNodePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTreeNode*));
}
}   // namespace ns_BSTArray_BSTreeNode_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140698360  bscore/BSTArray.inl:731
namespace ns_BSTArray_NiPointer_BSLeafAnimNode_BSTArrayHeapAllocator_AddUninitialized {
struct NiPointerBSLeafAnimNode;  // NiPointer<BSLeafAnimNode>

// BSTArray<NiPointer<BSLeafAnimNode>, BSTArrayHeapAllocator>
struct NiPointerBSLeafAnimNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerBSLeafAnimNodeArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<BSLeafAnimNode>) */);
}
}   // namespace ns_BSTArray_NiPointer_BSLeafAnimNode_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1406983a0  bscore/BSTArray.inl:731
namespace ns_BSTArray_NiPointer_BSTreeNode_BSTArrayHeapAllocator_AddUninitialized {
struct NiPointerBSTreeNode;  // NiPointer<BSTreeNode>

// BSTArray<NiPointer<BSTreeNode>, BSTArrayHeapAllocator>
struct NiPointerBSTreeNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerBSTreeNodeArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<BSTreeNode>) */);
}
}   // namespace ns_BSTArray_NiPointer_BSTreeNode_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1406983e0  bscore/BSTArray.inl:731
namespace ns_BSTArray_NiMatrix3_BSTArrayHeapAllocator_AddUninitialized {
struct NiMatrix3;  // NiMatrix3

// BSTArray<NiMatrix3, BSTArrayHeapAllocator>
struct NiMatrix3Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiMatrix3Array::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 48  /* sizeof(NiMatrix3) */);
}
}   // namespace ns_BSTArray_NiMatrix3_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140698420  gamebryo/corelibs/nimain/NiCullingProcess.h:226
extern void (*imp_DebugBreak)(void);

void NiCullingProcess_AppendVirtual(void)
{
    imp_DebugBreak();
    return;
}

// @f4 0x140698430  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTreeNode_BSTArrayHeapAllocator_Clear {
struct BSTreeNode;  // BSTreeNode

// BSTArray<BSTreeNode*, BSTArrayHeapAllocator>
struct BSTreeNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTreeNodePtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTreeNode_BSTArrayHeapAllocator_Clear

// @f4 0x140698460  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiPointer_BSLeafAnimNode_BSTArrayHeapAllocator_Clear {
struct Elem8 {
    RefBase* obj;
};
struct Elem16 {
    RefBase* obj;
    uint64_t unk08;
};

struct ScrapArr {
    Elem8* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_NiPointer_BSLeafAnimNode_BSTArrayHeapAllocator_Clear(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr::BSTArray_NiPointer_BSLeafAnimNode_BSTArrayHeapAllocator_Clear(bool abFreeMemory) {
    Elem8* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (abFreeMemory) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NiPointer_BSLeafAnimNode_BSTArrayHeapAllocator_Clear

// @f4 0x1406984e0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiPointer_BSTreeNode_BSTArrayHeapAllocator_Clear {
struct Elem8 {
    RefBase* obj;
};
struct Elem16 {
    RefBase* obj;
    uint64_t unk08;
};

struct ScrapArr {
    Elem8* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_NiPointer_BSTreeNode_BSTArrayHeapAllocator_Clear(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr::BSTArray_NiPointer_BSTreeNode_BSTArrayHeapAllocator_Clear(bool abFreeMemory) {
    Elem8* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (abFreeMemory) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NiPointer_BSTreeNode_BSTArrayHeapAllocator_Clear

// @f4 0x140698580  bscore/BSTArray.inl:1452
namespace ns_BSTArray_NiPointer_BSLeafAnimNode_BSTArrayHeapAllocator_DestructItems {
struct NiRefObject
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long m_uiRefCount;
};

void BSTArray_NiPointer_BSLeafAnimNode_BSTArrayHeapAllocator_DestructItems(NiRefObject*** apThis, unsigned int aiStartIndex, unsigned int aiCount)
{
	NiRefObject** ppEntry = *apThis + aiStartIndex;
	for (unsigned int i = 0; i < aiCount; ++i)
	{
		NiRefObject* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->m_uiRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace ns_BSTArray_NiPointer_BSLeafAnimNode_BSTArrayHeapAllocator_DestructItems

// @f4 0x1406985d0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_NiPointer_BSTreeNode_BSTArrayHeapAllocator_DestructItems {
struct NiRefObject
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long m_uiRefCount;
};

void BSTArray_NiPointer_BSTreeNode_BSTArrayHeapAllocator_DestructItems(NiRefObject*** apThis, unsigned int aiStartIndex, unsigned int aiCount)
{
	NiRefObject** ppEntry = *apThis + aiStartIndex;
	for (unsigned int i = 0; i < aiCount; ++i)
	{
		NiRefObject* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->m_uiRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace ns_BSTArray_NiPointer_BSTreeNode_BSTArrayHeapAllocator_DestructItems

// @f4 0x140698620  bscore/BSPrecisionTimer.h:45
namespace ns_BSPrecisionTimer_ElapsedTime {
struct BSPrecisionTimer;

struct BSPrecisionTimer
{
	unsigned __int64 iStartTime;
    float ElapsedTime();
};

extern float BSPrecisionTimer_fFrequencyMSRecip;
unsigned __int64 BSPrecisionTimer_GetTimer();

float BSPrecisionTimer::ElapsedTime()
{
	unsigned __int64 timer = BSPrecisionTimer_GetTimer();
	return (float)((__int64)(timer - iStartTime)) * BSPrecisionTimer_fFrequencyMSRecip;
}
}   // namespace ns_BSPrecisionTimer_ElapsedTime

// @f4 0x140698690  bsshader/BSFadeNodeCuller.h:42
namespace ns_BSFadeNodeCuller_GetRTTI {
extern void* BSFadeNodeCuller_ms_RTTI;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x146732c90.
void* BSFadeNodeCuller_GetRTTI()
{
    return &BSFadeNodeCuller_ms_RTTI;
}
}   // namespace ns_BSFadeNodeCuller_GetRTTI

// @f4 0x1406986a0  shared/tesforms/objects/TESObjectTREE.h:87
namespace ns_TESObjectTREE_GetTreeType {
struct TESObjectTREE {
    char m_pad[0x110];
    int eType;
    int GetTreeType();
};

int TESObjectTREE::GetTreeType() { return eType; }
}   // namespace ns_TESObjectTREE_GetTreeType

// @f4 0x1406986b0  shared/speedtree/bstreemanager_win32.cxx:230
// src: Havok hkVector4
struct LocalHkVector4
{
    __m128 quad;
};

// Reasoned: an object with four floats at 0xa0 (not 16-byte aligned).
struct UpdateTreeAnimationsFunctor_InitCamV_Object
{
    uint8_t unk00[0xa0];
    float   values[4]; // 0xa0
};

void UpdateTreeAnimationsFunctor_InitCamV(LocalHkVector4& out, const UpdateTreeAnimationsFunctor_InitCamV_Object& object)
{
    out.quad = _mm_loadu_ps(object.values);
}

// @f4 0x1406986c0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_BoneData_BSTArrayHeapAllocator_InitialReserve {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_BoneData_BSTArrayHeapAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_BoneData_BSTArrayHeapAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 64);
}
}   // namespace ns_BSTArray_BoneData_BSTArrayHeapAllocator_InitialReserve

// @f4 0x140698700  bscore/BSTArray.inl:1495
namespace ns_BSTArray_BoneData_BSTArrayHeapAllocator_InitialSetup {
extern const void* const BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED resets the count and reserves at least the new count before restoring it on success.
void ResetAndReserveHeapArrayFor40ByteEntries(uint8_t* fields, uint32_t aiReserveSize, uint32_t aiInitialSize) {
    uint32_t capacity = aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    entries->size = 0;
    const void* callback[] = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, fields};
    if (BSTArrayBase_InitialReserve(entries, callback, capacity, 0x40) && aiInitialSize) {
        entries->size = aiInitialSize;
    }
}
}   // namespace ns_BSTArray_BoneData_BSTArrayHeapAllocator_InitialSetup

// @f4 0x140698760  gamebryo/corelibs/nimain/NiCullingProcess.h:44
class BSFadeNodeCuller;

int NiCullingProcess_IsBhkBlendCollisionObject(const BSFadeNodeCuller*)
{
    return 0;
}

// @f4 0x140698770  gamebryo/corelibs/nimain/NiCullingProcess.h:44
namespace ns_NiCullingProcess_IsBhkLimitedHingeConstraint {
class BSFadeNodeCuller;

int NiCullingProcess_IsBhkLimitedHingeConstraint(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace ns_NiCullingProcess_IsBhkLimitedHingeConstraint

// @f4 0x140698780  gamebryo/corelibs/nimain/NiCullingProcess.h:44
namespace ns_NiCullingProcess_IsBhkNiCollisionObject {
class BSFadeNodeCuller;

int NiCullingProcess_IsBhkNiCollisionObject(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace ns_NiCullingProcess_IsBhkNiCollisionObject

// @f4 0x140698790  gamebryo/corelibs/nimain/NiCullingProcess.h:44
namespace ns_NiCullingProcess_IsBhkRigidBody {
class BSFadeNodeCuller;

int NiCullingProcess_IsBhkRigidBody(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace ns_NiCullingProcess_IsBhkRigidBody

// @f4 0x1406987a0  gamebryo/corelibs/nimain/NiCullingProcess.h:44
class BSFadeNodeCuller;

int NiCullingProcess_IsDynamicTriShape(const BSFadeNodeCuller*)
{
    return 0;
}

// @f4 0x1406987b0  gamebryo/corelibs/nimain/NiCullingProcess.h:44
namespace ns_NiCullingProcess_IsFadeNode {
class BSFadeNodeCuller;

int NiCullingProcess_IsFadeNode(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace ns_NiCullingProcess_IsFadeNode

// @f4 0x1406987c0  gamebryo/corelibs/nimain/NiCullingProcess.h:44
namespace ns_NiCullingProcess_IsGeometry {
class BSFadeNodeCuller;

int NiCullingProcess_IsGeometry(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace ns_NiCullingProcess_IsGeometry

// @f4 0x1406987d0  gamebryo/corelibs/nimain/NiCullingProcess.h:44
namespace ns_NiCullingProcess_IsLight {
class BSFadeNodeCuller;

int NiCullingProcess_IsLight(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace ns_NiCullingProcess_IsLight

// @f4 0x1406987e0  gamebryo/corelibs/nimain/NiCullingProcess.h:44
class BSFadeNodeCuller;

int NiCullingProcess_IsLinesGeom(const BSFadeNodeCuller*)
{
    return 0;
}

// @f4 0x1406987f0  gamebryo/corelibs/nimain/NiCullingProcess.h:44
namespace ns_NiCullingProcess_IsMultiBoundNode {
class BSFadeNodeCuller;

int NiCullingProcess_IsMultiBoundNode(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace ns_NiCullingProcess_IsMultiBoundNode

// @f4 0x140698800  gamebryo/corelibs/nimain/NiCullingProcess.h:44
namespace ns_NiCullingProcess_IsNiGeometry {
class BSFadeNodeCuller;

int NiCullingProcess_IsNiGeometry(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace ns_NiCullingProcess_IsNiGeometry

// @f4 0x140698810  gamebryo/corelibs/nimain/NiCullingProcess.h:44
namespace ns_NiCullingProcess_IsNiTriBasedGeom {
class BSFadeNodeCuller;

int NiCullingProcess_IsNiTriBasedGeom(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace ns_NiCullingProcess_IsNiTriBasedGeom

// @f4 0x140698820  gamebryo/corelibs/nimain/NiCullingProcess.h:44
class BSFadeNodeCuller;

int NiCullingProcess_IsNiTriShape(const BSFadeNodeCuller*)
{
    return 0;
}

// @f4 0x140698830  gamebryo/corelibs/nimain/NiCullingProcess.h:44
namespace ns_NiCullingProcess_IsNode_BSTreeManager {
class BSFadeNodeCuller;

int NiCullingProcess_IsNode_BSTreeManager(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace ns_NiCullingProcess_IsNode_BSTreeManager

// @f4 0x140698840  gamebryo/corelibs/nimain/NiCullingProcess.h:44
namespace ns_NiCullingProcess_IsNode_BSTreeManager_2 {
class BSFadeNodeCuller;

int NiCullingProcess_IsNode_BSTreeManager_2(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace ns_NiCullingProcess_IsNode_BSTreeManager_2

// @f4 0x140698850  gamebryo/corelibs/nimain/NiCullingProcess.h:44
namespace ns_NiCullingProcess_IsParticleSystem {
class BSFadeNodeCuller;

int NiCullingProcess_IsParticleSystem(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace ns_NiCullingProcess_IsParticleSystem

// @f4 0x140698860  gamebryo/corelibs/nimain/NiCullingProcess.h:44
class BSFadeNodeCuller;

int NiCullingProcess_IsParticlesGeom(const BSFadeNodeCuller*)
{
    return 0;
}

// @f4 0x140698870  gamebryo/corelibs/nimain/NiCullingProcess.h:44
namespace ns_NiCullingProcess_IsSegmentedTriShape {
class BSFadeNodeCuller;

int NiCullingProcess_IsSegmentedTriShape(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace ns_NiCullingProcess_IsSegmentedTriShape

// @f4 0x140698880  gamebryo/corelibs/nimain/NiCullingProcess.h:44
namespace ns_NiCullingProcess_IsSubIndexTriShape {
class BSFadeNodeCuller;

int NiCullingProcess_IsSubIndexTriShape(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace ns_NiCullingProcess_IsSubIndexTriShape

// @f4 0x140698890  gamebryo/corelibs/nimain/NiCullingProcess.h:44
namespace ns_NiCullingProcess_IsSwitchNode {
class BSFadeNodeCuller;

int NiCullingProcess_IsSwitchNode(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace ns_NiCullingProcess_IsSwitchNode

// @f4 0x1406988a0  gamebryo/corelibs/nimain/NiCullingProcess.h:44
class BSFadeNodeCuller;

int NiCullingProcess_IsTriShape(const BSFadeNodeCuller*)
{
    return 0;
}

// @f4 0x1406988b0  gamebryo/corelibs/nimain/NiCullingProcess.h:44
namespace ns_NiCullingProcess_IsTriStrips {
class BSFadeNodeCuller;

int NiCullingProcess_IsTriStrips(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace ns_NiCullingProcess_IsTriStrips

// @f4 0x1406988c0  gamebryo/corelibs/nimain/NiCullingProcess.h:44
namespace ns_NiCullingProcess_IsbhkNPCollisionObject {
class BSFadeNodeCuller;

int NiCullingProcess_IsbhkNPCollisionObject(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace ns_NiCullingProcess_IsbhkNPCollisionObject

// @f4 0x1406988d0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_NiPointer_BSLeafAnimNode_BSTArrayHeapAllocator_MoveItems {
struct NiPointerBSLeafAnimNode;  // NiPointer<BSLeafAnimNode>

// BSTArray<NiPointer<BSLeafAnimNode>, BSTArrayHeapAllocator>
struct NiPointerBSLeafAnimNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerBSLeafAnimNodeArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 8  /* sizeof(NiPointer<BSLeafAnimNode>) */);
}
}   // namespace ns_BSTArray_NiPointer_BSLeafAnimNode_BSTArrayHeapAllocator_MoveItems

// @f4 0x140698900  bscore/BSTArray.inl:1478
namespace ns_BSTArray_NiPointer_BSTreeNode_BSTArrayHeapAllocator_MoveItems {
struct NiPointerBSTreeNode;  // NiPointer<BSTreeNode>

// BSTArray<NiPointer<BSTreeNode>, BSTArrayHeapAllocator>
struct NiPointerBSTreeNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerBSTreeNodeArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 8  /* sizeof(NiPointer<BSTreeNode>) */);
}
}   // namespace ns_BSTArray_NiPointer_BSTreeNode_BSTArrayHeapAllocator_MoveItems

// @f4 0x1406989d0  bscore/BSTArray.inl:1040
namespace ns_BSTArray_NiPointer_BSLeafAnimNode_BSTArrayHeapAllocator_Remove {


// BSTArray<NiPointer<BSLeafAnimNode>, BSTArrayHeapAllocator>
struct NiPointerBSLeafAnimNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Remove(uint32_t index, uint32_t count);  // BSTArray::Remove  // src: modding community (Buffout 4 PDB)
};

// src: PC_PDB_2019 0x1406989d0
// Removes count items from index: releases them and closes the gap (removing them all just empties the array).
void NiPointerBSLeafAnimNodeArray::Remove(uint32_t aiIndex, uint32_t aiHowMany)
{
    if (aiHowMany == size) {
        if (data) {
            NiPointer<BSLeafAnimNode>* items = (NiPointer<BSLeafAnimNode>*)data;
            uint32_t total = size;
            for (uint32_t i = 0; i < total; i++) {
                items[i].~NiPointer<BSLeafAnimNode>();
            }
            size = 0;
        }
    } else {
        NiPointer<BSLeafAnimNode>* items = (NiPointer<BSLeafAnimNode>*)data + aiIndex;
        for (uint32_t i = 0; i < aiHowMany; i++) {
            items[i].~NiPointer<BSLeafAnimNode>();
        }
        MoveItems(data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(NiPointer<BSLeafAnimNode>));
        size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_NiPointer_BSLeafAnimNode_BSTArrayHeapAllocator_Remove

// @f4 0x140698ab0  bscore/BSTArray.inl:1040
namespace ns_BSTArray_NiPointer_BSTreeNode_BSTArrayHeapAllocator_Remove {


// BSTArray<NiPointer<BSTreeNode>, BSTArrayHeapAllocator>
struct NiPointerBSTreeNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Remove(uint32_t index, uint32_t count);  // BSTArray::Remove  // src: modding community (Buffout 4 PDB)
};

// src: PC_PDB_2019 0x140698ab0
// Removes count items from index: releases them and closes the gap (removing them all just empties the array).
void NiPointerBSTreeNodeArray::Remove(uint32_t aiIndex, uint32_t aiHowMany)
{
    if (aiHowMany == size) {
        if (data) {
            NiPointer<BSTreeNode>* items = (NiPointer<BSTreeNode>*)data;
            uint32_t total = size;
            for (uint32_t i = 0; i < total; i++) {
                items[i].~NiPointer<BSTreeNode>();
            }
            size = 0;
        }
    } else {
        NiPointer<BSTreeNode>* items = (NiPointer<BSTreeNode>*)data + aiIndex;
        for (uint32_t i = 0; i < aiHowMany; i++) {
            items[i].~NiPointer<BSTreeNode>();
        }
        MoveItems(data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(NiPointer<BSTreeNode>));
        size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_NiPointer_BSTreeNode_BSTArrayHeapAllocator_Remove

// @f4 0x140698e50  WindowsKits/8.0/include/um/directxmathvector.inl:4549
namespace ns_DirectX_XMVectorSinCosEst {
// src: PC_PDB_2019 0x140698e50
// DirectX::XMVectorSinCosEst reduces to [-pi, pi], folds to [-pi/2, pi/2],
// then evaluates the 7/6-degree minimax sine and cosine polynomials.

namespace {
__declspec(align(16)) struct Vec4F { union { float f[4]; __m128 v; }; inline operator __m128() const { return v; } inline operator __m128i() const { return _mm_castps_si128(v); } };
__declspec(align(16)) struct Vec4I { union { int i[4]; __m128 v; }; inline operator __m128() const { return v; } inline operator __m128i() const { return _mm_castps_si128(v); } };
}
extern const Vec4F DirectX_g_XMNoFraction;
extern const Vec4I DirectX_g_XMAbsMask;
extern const Vec4F DirectX_g_XMOne;
extern const Vec4F DirectX_g_XMNegativeOne;
extern const Vec4I DirectX_g_XMNegativeZero;
extern const Vec4F DirectX_g_XMReciprocalTwoPi;
extern const Vec4F DirectX_g_XMTwoPi;
extern const Vec4F DirectX_g_XMPi;
extern const Vec4F DirectX_g_XMHalfPi;
extern const Vec4F DirectX_g_XMSinCoefficients1;
extern const Vec4F DirectX_g_XMCosCoefficients1;

inline __m128 Round(__m128 V)
{
    __m128i vTest = _mm_and_si128(_mm_castps_si128(V), DirectX_g_XMAbsMask);
    vTest = _mm_cmplt_epi32(vTest, DirectX_g_XMNoFraction);
    __m128i vInt = _mm_cvtps_epi32(V);
    __m128 vResult = _mm_cvtepi32_ps(vInt);
    vResult = _mm_and_ps(vResult, _mm_castsi128_ps(vTest));
    vTest = _mm_andnot_si128(vTest, _mm_castps_si128(V));
    return _mm_or_ps(vResult, _mm_castsi128_ps(vTest));
}
inline __m128 ModAngles(__m128 Angles)
{
    __m128 vResult = _mm_mul_ps(Angles, DirectX_g_XMReciprocalTwoPi);
    vResult = Round(vResult);
    vResult = _mm_mul_ps(vResult, DirectX_g_XMTwoPi);
    return _mm_sub_ps(Angles, vResult);
}
namespace DirectX {
void XMVectorSinCosEst(__m128* pSin, __m128* pCos, const __m128& V)
{
    __m128 x = ModAngles(V);
    __m128 sign = _mm_and_ps(x, (__m128)DirectX_g_XMNegativeZero);
    __m128 c = _mm_or_ps(DirectX_g_XMPi, sign);
    __m128 absx = _mm_andnot_ps(sign, x);
    __m128 rflx = _mm_sub_ps(c, x);
    __m128 comp = _mm_cmple_ps(absx, DirectX_g_XMHalfPi);
    __m128 select0 = _mm_and_ps(comp, x);
    __m128 select1 = _mm_andnot_ps(comp, rflx);
    x = _mm_or_ps(select0, select1);
    select0 = _mm_and_ps(comp, DirectX_g_XMOne);
    select1 = _mm_andnot_ps(comp, DirectX_g_XMNegativeOne);
    sign = _mm_or_ps(select0, select1);
    __m128 x2 = _mm_mul_ps(x, x);
    const __m128 SEC = DirectX_g_XMSinCoefficients1;
    __m128 k = _mm_shuffle_ps(SEC, SEC, 0xff);
    __m128 r = _mm_mul_ps(k, x2);
    k = _mm_shuffle_ps(SEC, SEC, 0xaa); r = _mm_add_ps(r, k); r = _mm_mul_ps(r, x2);
    k = _mm_shuffle_ps(SEC, SEC, 0x55); r = _mm_add_ps(r, k); r = _mm_mul_ps(r, x2);
    r = _mm_add_ps(r, DirectX_g_XMOne); r = _mm_mul_ps(r, x); *pSin = r;
    const __m128 CEC = DirectX_g_XMCosCoefficients1;
    k = _mm_shuffle_ps(CEC, CEC, 0xff); r = _mm_mul_ps(k, x2);
    k = _mm_shuffle_ps(CEC, CEC, 0xaa); r = _mm_add_ps(r, k); r = _mm_mul_ps(r, x2);
    k = _mm_shuffle_ps(CEC, CEC, 0x55); r = _mm_add_ps(r, k); r = _mm_mul_ps(r, x2);
    r = _mm_add_ps(r, DirectX_g_XMOne); r = _mm_mul_ps(r, sign); *pCos = r;
}
}
}   // namespace ns_DirectX_XMVectorSinCosEst

// @f4 0x142a54700  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSTreeManager {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSTreeManager;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSTreeManager(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSTreeManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSTreeManager

// @f4 0x142a54710  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSTreeManager;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSTreeManager(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSTreeManager);
}

// @f4 0x142a54720  shared/speedtree/BSTreeManager.cpp:48
namespace ns_init_BSTreeManager_bEnableTreeAnimations {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting BSTreeManager_bEnableTreeAnimations;   // INISetting "bEnableTreeAnimations:Trees"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BSTreeManager_bEnableTreeAnimations();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bEnableTreeAnimations:Trees": registers it with the INISettingCollection.
// src: STRING "bEnableTreeAnimations:Trees" (the key of the setting at BSTreeManager_bEnableTreeAnimations)
void InitINISetting_bEnableTreeAnimations_Trees()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BSTreeManager_bEnableTreeAnimations);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_BSTreeManager_bEnableTreeAnimations);
}
}   // namespace ns_init_BSTreeManager_bEnableTreeAnimations

// @f4 0x142a54780  shared/speedtree/BSTreeManager.cpp:47
namespace ns_init_BSTreeManager_bEnableTrees {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting BSTreeManager_bEnableTrees;   // INISetting "bEnableTrees:Trees"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BSTreeManager_bEnableTrees();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bEnableTrees:Trees": registers it with the INISettingCollection.
// src: STRING "bEnableTrees:Trees" (the key of the setting at BSTreeManager_bEnableTrees)
void InitINISetting_bEnableTrees_Trees()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BSTreeManager_bEnableTrees);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_BSTreeManager_bEnableTrees);
}
}   // namespace ns_init_BSTreeManager_bEnableTrees

// @f4 0x142a547e0  shared/speedtree/BSTreeManager.cpp:49
namespace ns_init_BSTreeManager_bForceFullDetail {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting BSTreeManager_bForceFullDetail;   // INISetting "bForceFullDetail:Trees"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BSTreeManager_bForceFullDetail();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bForceFullDetail:Trees": registers it with the INISettingCollection.
// src: STRING "bForceFullDetail:Trees" (the key of the setting at BSTreeManager_bForceFullDetail)
void InitINISetting_bForceFullDetail_Trees()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BSTreeManager_bForceFullDetail);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_BSTreeManager_bForceFullDetail);
}
}   // namespace ns_init_BSTreeManager_bForceFullDetail

// @f4 0x142a54840  shared/speedtree/BSTreeManager.cpp:50


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting BSTreeManager_bPickSkinnedTrees;   // INISetting "bPickSkinnedTrees:Trees"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BSTreeManager_bPickSkinnedTrees();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bPickSkinnedTrees:Trees": registers it with the INISettingCollection.
// src: STRING "bPickSkinnedTrees:Trees" (the key of the setting at BSTreeManager_bPickSkinnedTrees)
void InitINISetting_bPickSkinnedTrees_Trees()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BSTreeManager_bPickSkinnedTrees);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_BSTreeManager_bPickSkinnedTrees);
}

// @f4 0x142a548a0  bsanimation/BSSubGraphDataTypes.h:71
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BSTreeManager {
extern unsigned char EmptyIdentifierSC_BSTreeManager[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BSTreeManager()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BSTreeManager, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BSTreeManager

// @f4 0x142bb77b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSTreeManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSTreeManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSTreeManager

// @f4 0x142bb77c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSTreeManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSTreeManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSTreeManager

// @f4 0x142bb77d0
namespace ns_atexit_BSTreeManager_bEnableTreeAnimations {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bEnableTreeAnimations:Trees".
extern SettingT<INISettingCollection> BSTreeManager_bEnableTreeAnimations;

// Exit-time destructor of the INI setting "bEnableTreeAnimations:Trees".  src: STRING "bEnableTreeAnimations:Trees" (the setting's key)
void DestroyINISetting_bEnableTreeAnimations_Trees()
{
    BSTreeManager_bEnableTreeAnimations.~SettingT();
}
}   // namespace ns_atexit_BSTreeManager_bEnableTreeAnimations

// @f4 0x142bb7810
namespace ns_atexit_BSTreeManager_bEnableTrees {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bEnableTrees:Trees".
extern SettingT<INISettingCollection> BSTreeManager_bEnableTrees;

// Exit-time destructor of the INI setting "bEnableTrees:Trees".  src: STRING "bEnableTrees:Trees" (the setting's key)
void DestroyINISetting_bEnableTrees_Trees()
{
    BSTreeManager_bEnableTrees.~SettingT();
}
}   // namespace ns_atexit_BSTreeManager_bEnableTrees

// @f4 0x142bb7850
namespace ns_atexit_BSTreeManager_bForceFullDetail {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bForceFullDetail:Trees".
extern SettingT<INISettingCollection> BSTreeManager_bForceFullDetail;

// Exit-time destructor of the INI setting "bForceFullDetail:Trees".  src: STRING "bForceFullDetail:Trees" (the setting's key)
void DestroyINISetting_bForceFullDetail_Trees()
{
    BSTreeManager_bForceFullDetail.~SettingT();
}
}   // namespace ns_atexit_BSTreeManager_bForceFullDetail

// @f4 0x142bb7890
namespace ns_atexit_BSTreeManager_bPickSkinnedTrees {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bPickSkinnedTrees:Trees".
extern SettingT<INISettingCollection> BSTreeManager_bPickSkinnedTrees;

// Exit-time destructor of the INI setting "bPickSkinnedTrees:Trees".  src: STRING "bPickSkinnedTrees:Trees" (the setting's key)
void DestroyINISetting_bPickSkinnedTrees_Trees()
{
    BSTreeManager_bPickSkinnedTrees.~SettingT();
}
}   // namespace ns_atexit_BSTreeManager_bPickSkinnedTrees
