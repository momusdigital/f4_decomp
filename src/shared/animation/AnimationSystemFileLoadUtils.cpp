// Functions of shared/animation/AnimationSystemFileLoadUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <type_traits>
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <atomic>
#include <stdint.h>
#include "shared/Group.h"
#include "shared/ManagedObject.h"
#include "shared/OwnerStandIn.h"
#include "shared/FixedLengthMemoryManagementPol.h"

// @f4 0x1407fe8c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_AnimationSystemFileLoadUtils_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool AnimationSystemFileLoadUtils_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_AnimationSystemFileLoadUtils_lambda_3917b636_operator_call

// @f4 0x1407fe910  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AnimationSystemFileLoadUtils_lambda_4b841932_operator_call {
struct Asset
{
    void* vtable;
    uint32_t resourceMetadata;
    volatile uint32_t referenceState;
};

struct AssetRegistry
{
    void* registryState;
};

struct AssetManager
{
    std::aligned_storage<0x100, 8>::type managerState;
    AssetRegistry registry;
};

extern AssetManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(AssetRegistry* registry, Asset* asset);

bool AnimationSystemFileLoadUtils_lambda_4b841932_operator_call(const void*, Asset* const& aHandle)
{
    Asset* asset = aHandle;
    AssetManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    const uint32_t kind = asset->referenceState & 0x70000000u;
    if (kind == 0x10000000u || kind == 0x20000000u)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&manager->registry, asset);
        (void)asset->referenceState;
    }
    return true;
}
}   // namespace ns_AnimationSystemFileLoadUtils_lambda_4b841932_operator_call

// @f4 0x1407fe960  shared/animation/AnimationSystemFileLoadUtils.cpp:25
namespace ns_AnimationSystemUtils_QueuedReferenceAnimationTask_ctor_BSScrapArray {
struct AnimationGraphHolder;
struct AnimationTaskData;

struct TESObjectREFR
{
    unsigned char formState[0x28];
    volatile long references;
    unsigned char referenceState[0x1c];
    const void* animationDispatch;

    AnimationGraphHolder* AnimationGraph()
    {
        return reinterpret_cast<AnimationGraphHolder*>(&animationDispatch);
    }
};

struct ReferencePointer
{
    TESObjectREFR* reference;

    ReferencePointer(const ReferencePointer& source) : reference(source.reference)
    {
        Attach(source.reference);
    }

    void Attach(TESObjectREFR* object)
    {
        if (object)
            _InterlockedIncrement(&object->references);
        reference = object;
    }
};

struct QueuedReferenceAnimationTask;
void IAnimationGraphManagerLoadingTask_ctor_BSScrapArray(QueuedReferenceAnimationTask* task, const AnimationTaskData* data, uint32_t flags);
void IAnimationGraphManagerHolder_ClearAnimationGraphManager(AnimationGraphHolder* holder);
extern const void* AnimationSystemUtils_QueuedReferenceAnimationTask_vftable_QueuedFile[];
extern const void* AnimationSystemUtils_QueuedReferenceAnimationTask_vftable_BSResource[];

struct QueuedReferenceAnimationTask
{
    const void* dispatch;
    unsigned char baseTaskState[0x58];
    const void* secondaryDispatch;
    unsigned char animationState[0x2b0];
    ReferencePointer target;

    QueuedReferenceAnimationTask* AnimationSystemUtils_QueuedReferenceAnimationTask_ctor_BSScrapArray(const ReferencePointer& reference,
                                               const AnimationTaskData* data, uint32_t flags);
};

QueuedReferenceAnimationTask* QueuedReferenceAnimationTask::AnimationSystemUtils_QueuedReferenceAnimationTask_ctor_BSScrapArray(
    const ReferencePointer& aspRefrAnimToLoad, const AnimationTaskData* arProjectFilenameA, uint32_t aePriority)
{
    IAnimationGraphManagerLoadingTask_ctor_BSScrapArray(this, arProjectFilenameA, aePriority);
    dispatch = AnimationSystemUtils_QueuedReferenceAnimationTask_vftable_QueuedFile;
    secondaryDispatch = AnimationSystemUtils_QueuedReferenceAnimationTask_vftable_BSResource;
    target.ReferencePointer::ReferencePointer(aspRefrAnimToLoad);

    TESObjectREFR* object = aspRefrAnimToLoad.reference;
    if (object)
    {
        IAnimationGraphManagerHolder_ClearAnimationGraphManager(object->AnimationGraph());
        return this;
    }
    IAnimationGraphManagerHolder_ClearAnimationGraphManager(0);
    return this;
}
}   // namespace ns_AnimationSystemUtils_QueuedReferenceAnimationTask_ctor_BSScrapArray

// @f4 0x1407fe9f0  shared/animation/AnimationSystemFileLoadUtils.cpp:36
namespace ns_AnimationSystemUtils_QueuedReferenceAnimationTask_ctor_uint {
struct QueuedReferenceAnimationTask;
struct Object2;
struct TESObjectREFR;

struct QueuedReferenceAnimationTask
{
    void* m0; // +0x0
    uint8_t pad8[0x58];
    void* m60; // +0x60
    uint8_t pad68[0x2b0];
    void* m318; // +0x318
};

struct Object2
{
    TESObjectREFR* m0; // +0x0
};

struct TESObjectREFR
{
    uint8_t pad0[0x28];
    int m_uiRefCount; // +0x28
    uint8_t pad2c[0x1c];
    unsigned char m48; // +0x48
};


extern unsigned char AnimationSystemUtils_QueuedReferenceAnimationTask_vftable_QueuedFile[];
extern unsigned char AnimationSystemUtils_QueuedReferenceAnimationTask_vftable_BSResource[];
void IAnimationGraphManagerHolder_ClearAnimationGraphManager(void*);
void IAnimationGraphManagerLoadingTask_ctor_uint(void*, void*, int, int);

void* AnimationSystemUtils_QueuedReferenceAnimationTask_ctor_uint(QueuedReferenceAnimationTask* apArg1, Object2* aspRefrAnimToLoad, void* apProjectFilenameA, unsigned int auiCount, int aePriority)
{
    IAnimationGraphManagerLoadingTask_ctor_uint(apArg1, apProjectFilenameA, auiCount, aePriority);
    apArg1->m0 = AnimationSystemUtils_QueuedReferenceAnimationTask_vftable_QueuedFile;
    apArg1->m60 = AnimationSystemUtils_QueuedReferenceAnimationTask_vftable_BSResource;
    apArg1->m318 = aspRefrAnimToLoad->m0;
    void* value2 = aspRefrAnimToLoad->m0;
    if (aspRefrAnimToLoad->m0 != 0)
    {
        void* value = aspRefrAnimToLoad->m0;
        _InterlockedIncrement((long*)&aspRefrAnimToLoad->m0->m_uiRefCount);
        value2 = value;
    }
    apArg1->m318 = value2;
    if (aspRefrAnimToLoad->m0 != 0)
    {
        IAnimationGraphManagerHolder_ClearAnimationGraphManager(&aspRefrAnimToLoad->m0->m48);
        return apArg1;
    }
    IAnimationGraphManagerHolder_ClearAnimationGraphManager(aspRefrAnimToLoad->m0);
    return apArg1;
}
}   // namespace ns_AnimationSystemUtils_QueuedReferenceAnimationTask_ctor_uint

// @f4 0x1407fea80  shared/animation/AnimationSystemFileLoadUtils.cpp:43
struct TargetObject
{
    uint8_t unk00[0x318];
    void* unk318;
};

extern "C" void* AnimationSystemUtils_QueuedReferenceAnimationTask_GetGraphManagerToLoad(TargetObject* self)
{
    void* ptr = self->unk318;

    if (ptr != nullptr)
    {
        void* adjusted_ptr = (uint8_t*)ptr + 0x48;
        return adjusted_ptr;
    }

    return nullptr;
}

// @f4 0x1407feaa0  shared/animation/AnimationSystemFileLoadUtils.cpp:52
namespace ns_AnimationSystemUtils_QueueAnimationsForProject_BSAutoQueuedResourceCollection {
extern __declspec(thread) unsigned etMemContextS;
class MemoryContext {
public:
  explicit MemoryContext(unsigned context) : saved(etMemContextS) {
    etMemContextS = context;
  }
  ~MemoryContext() { etMemContextS = saved; }
  unsigned saved;
};
template <class T, unsigned N, class Policy> class BSStringT {
public:
  T buffer[N];
  T *data;
  unsigned short length, capacity;
  BSStringT() : data(0), length(0), capacity(0) {}
  const T *c_str() const { return data ? data : ""; }
  bool Set(const T *string, size_t maxLength) throw();
};
template <unsigned N>
class BSStaticStringT
    : public BSStringT<char, N, FixedLengthMemoryManagementPol> {};
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};
namespace FilePathUtilities {
bool SplitPath(const char *, BSStaticStringT<260> &,
               BSStaticStringT<260> &) throw();
bool SplitExt(const char *, BSStaticStringT<260> &,
              BSStaticStringT<260> &) throw();
bool Join(const char *, const char *, BSStaticStringT<260> &) throw();
bool NormPath(const char *, BSStaticStringT<260> &, bool) throw();
} // namespace FilePathUtilities
extern BSFixedString *BSFixedString_ctor_char(BSFixedString *, const char *) throw();
extern BSFixedString &BSFixedString_operator_assign_2(BSFixedString *, BSFixedString &) throw();
extern void BSFixedString_dtor(BSFixedString *) throw();
extern const char *BSFixedString_QString(const BSFixedString *) throw();
extern const BSTArray<BSFixedString> &
AnimationFileLookupSingleton_GetBehaviorProjectFilenames(const BSFixedString &) throw();
extern const BSFixedString &BShkbHkxDBUtils_QProjecthkxDBDataName() throw();
namespace BShkbHkxDBUtils {
const BSFixedString &QhkxDBDataName() throw();
}
namespace BShkbHkxDB {
class QueuedHandles {
public:
  bool AddRequest(const char *, bool, const BSFixedString &) throw();
};
} // namespace BShkbHkxDB
struct BSTSmartPointerGamebryoRefCount;
template <class T, class Policy> class BSTSmartPointer {
public:
  T *pObject;
  T *operator->() const { return pObject; }
};
template <class T> class BSAutoQueuedResourceCollection {
public:
  const BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> &
  operator->() throw();
};
namespace AnimationSystemUtils {

// src: PC_PDB_2019 0x1407feaa0
bool QueueAnimationsForProject(
    const char *pBehaviorProjectPath,
    BSAutoQueuedResourceCollection<BShkbHkxDB::QueuedHandles> &arHandleQueue,
    BSFixedString &arProjectName) {
  MemoryContext context(0x73);
  arHandleQueue->AddRequest(pBehaviorProjectPath, false, BShkbHkxDBUtils_QProjecthkxDBDataName());
  BSStaticStringT<260> projectName, projectPath, fileInProjectToLoad,
      normFileInProjectToLoad;
  bool success = false;
  if (FilePathUtilities::SplitPath(pBehaviorProjectPath, projectPath,
                                   projectName) &&
      FilePathUtilities::SplitExt(projectName.c_str(), projectName,
                                  fileInProjectToLoad)) {

    BSFixedString name;
    BSFixedString_operator_assign_2(&arProjectName, *BSFixedString_ctor_char(&name, projectName.c_str()));
    BSFixedString_dtor(&name);
    const BSTArray<BSFixedString> &files = AnimationFileLookupSingleton_GetBehaviorProjectFilenames(arProjectName);
    for (unsigned i = 0; i < files.size; ++i) {
      const BSFixedString *filenames =
          static_cast<const BSFixedString *>(files.data);
      const char *filename = BSFixedString_QString(filenames + i);
      if (FilePathUtilities::Join(projectPath.c_str(), filename,
                                  fileInProjectToLoad)) {
        if (!FilePathUtilities::NormPath(fileInProjectToLoad.c_str(),
                                         normFileInProjectToLoad, true))
          normFileInProjectToLoad.Set(fileInProjectToLoad.c_str(), 0);
        const char *normalized = normFileInProjectToLoad.c_str();
        arHandleQueue->AddRequest(normalized, false,
                                  BShkbHkxDBUtils::QhkxDBDataName());
      }
    }
    success = true;
  }
  return success;
}
} // namespace AnimationSystemUtils
}   // namespace ns_AnimationSystemUtils_QueueAnimationsForProject_BSAutoQueuedResourceCollection

// @f4 0x1407ff150  bsmain/BSQueuedResourceCollection.h:216
namespace ns_AnimationSystemFileLoadUtils_lambda_a08261ca_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool AnimationSystemFileLoadUtils_lambda_a08261ca_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_AnimationSystemFileLoadUtils_lambda_a08261ca_operator_call

// @f4 0x1407ff1d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_AnimationSystemFileLoadUtils_lambda_227f9f1e_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool AnimationSystemFileLoadUtils_lambda_227f9f1e_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_AnimationSystemFileLoadUtils_lambda_227f9f1e_operator_call

// @f4 0x1407ff260  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AnimationSystemFileLoadUtils_lambda_c9ed5910_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AnimationSystemFileLoadUtils_lambda_c9ed5910_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_AnimationSystemFileLoadUtils_lambda_c9ed5910_operator_call

// @f4 0x1407ff2b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AnimationSystemFileLoadUtils_lambda_c9ed5910_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AnimationSystemFileLoadUtils_lambda_c9ed5910_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_AnimationSystemFileLoadUtils_lambda_c9ed5910_helper_func_cdecl

// @f4 0x1407ff330  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AnimationSystemFileLoadUtils_lambda_d8f0bb22_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool AnimationSystemFileLoadUtils_lambda_d8f0bb22_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_AnimationSystemFileLoadUtils_lambda_d8f0bb22_operator_call

// @f4 0x1407ff350  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AnimationSystemFileLoadUtils_lambda_d8f0bb22_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool AnimationSystemFileLoadUtils_lambda_d8f0bb22_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_AnimationSystemFileLoadUtils_lambda_d8f0bb22_helper_func_cdecl

// @f4 0x1407ff420  bsmain/BSQueuedResourceCollection.h:192
namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_a08261ca {
// addr: 0x141c9e280
// src: reasoned name

extern "C" {
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void*, void*, uint32_t);
}
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

struct Element {
    void* item;
    uint64_t unk;
    uint32_t next;
};

struct Item {
    char pad[0xc];
    uint32_t state;
};

uint32_t BSQueuedResourceCollection_ProcessBusyHandles_lambda_a08261ca(Group* self, uint32_t* aFunctor)
{
    uint32_t* link = &self->index;
    uint32_t idx = *link;
    while (idx != 0xffffffffu) {
        std::atomic_thread_fence(std::memory_order_acquire);
        Element* d1 = (self->flags & 0x80000000u) ? (Element*)&self->array : (Element*)self->array;
        void* item = d1[idx].item;
        bool keep = false;
        if (item) {
            uint32_t state = ((Item*)item)->state & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                std::atomic_thread_fence(std::memory_order_acquire);
                Element* d2 = (self->flags & 0x80000000u) ? (Element*)&self->array : (Element*)self->array;
                void* item2 = d2[idx].item;
                if (item2) {
                    BSResource_Streamer_RescheduleEntry_BSAnimationDBData((char*)BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, item2, *aFunctor);
                }
                std::atomic_thread_fence(std::memory_order_acquire);
                Element* d3 = (self->flags & 0x80000000u) ? (Element*)&self->array : (Element*)self->array;
                link = &d3[idx].next;
                keep = true;
            }
        }
        if (!keep) {
            std::atomic_thread_fence(std::memory_order_acquire);
            Element* d4 = (self->flags & 0x80000000u) ? (Element*)&self->array : (Element*)self->array;
            *link = d4[idx].next;
            --self->count;
        }
        idx = *link;
    }
    return self->count;
}
}   // namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_a08261ca

// @f4 0x1407ff540  bsmain/BSQueuedResourceCollection.h:192
namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_c9ed5910 {
struct RefTarget {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile uint32_t flags;
};

struct Slot {
    RefTarget* target;
    uint32_t field_08;
    uint32_t field_0c;
    uint32_t next;
    uint32_t field_14;
};

struct SlotArray {
    uint32_t capacity;
    Slot* heapSlots;

    Slot* at(uint32_t index)
    {
        Slot* base = (capacity & 0x80000000) ? reinterpret_cast<Slot*>(&heapSlots) : heapSlots;
        return base + index;
    }
};

struct SlotTable {
    uint8_t field_00[0x78];
    int32_t count;
    uint8_t field_7c[0xc];
    SlotArray slots;
    uint8_t field_98[0x30];
    uint32_t firstUsed;
};

extern char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* owner, RefTarget* target);

// Releases every used slot of the table in chain order and returns the remaining count.
int BSQueuedResourceCollection_ProcessBusyHandles_lambda_c9ed5910(SlotTable* table)
{
    uint32_t& head = table->firstUsed;
    uint32_t index = head;
    if (index != 0xffffffff) {
        do {
            RefTarget* first = table->slots.at(index)->target;
            if (first) {
                uint32_t firstKind = first->flags & 0x70000000;
                if (firstKind == 0x10000000 || firstKind == 0x20000000) {
                    RefTarget* target = table->slots.at(index)->target;
                    char* owner = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
                    uint32_t kind = target->flags & 0x70000000;
                    if (kind == 0x10000000 || kind == 0x20000000) {
                        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(owner + 0x100, target);
                        target->flags;
                    }
                }
            }
            index = table->slots.at(index)->next;
            head = index;
            --table->count;
        } while (index != 0xffffffff);
    }
    return table->count;
}
}   // namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_c9ed5910

// @f4 0x1407ff650
namespace ns_AnimationSystemUtils_QueuedReferenceAnimationTask_scalar_deleting_dtor {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

namespace AnimationSystemUtils {

struct AnimationTargetHandle {
    virtual void Slot0();
    virtual void DeleteThis() throw();

    volatile long refCount;
};

struct AnimationTarget {
    char unknown[0x20];
    AnimationTargetHandle handle;
};

struct AnimationTargetPtr {
    AnimationTarget* target;

    ~AnimationTargetPtr() throw()
    {
        if (target) {
            AnimationTargetHandle& handle = target->handle;
            if (((_InterlockedExchangeAdd(&handle.refCount, -1) - 1) & 0x3ff) == 0) {
                handle.DeleteThis();
            }
        }
    }
};

struct IAnimationGraphManagerLoadingTask_dtor_ {
    char unknown[0x318];
    ~IAnimationGraphManagerLoadingTask_dtor_() throw();
};

struct QueuedReferenceAnimationTask : IAnimationGraphManagerLoadingTask_dtor_ {
    AnimationTargetPtr target;

    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }

    void* AnimationSystemUtils_QueuedReferenceAnimationTask_scalar_deleting_dtor(uint32_t flags);
};

void* QueuedReferenceAnimationTask::AnimationSystemUtils_QueuedReferenceAnimationTask_scalar_deleting_dtor(uint32_t flags)
{
    this->QueuedReferenceAnimationTask::~QueuedReferenceAnimationTask();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

}
}   // namespace ns_AnimationSystemUtils_QueuedReferenceAnimationTask_scalar_deleting_dtor

// @f4 0x142a6ba50  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AnimationSystemFileLoadUtils {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AnimationSystemFileLoadUtils;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AnimationSystemFileLoadUtils(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AnimationSystemFileLoadUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AnimationSystemFileLoadUtils

// @f4 0x142a6ba60  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AnimationSystemFileLoadUtils {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AnimationSystemFileLoadUtils;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AnimationSystemFileLoadUtils(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AnimationSystemFileLoadUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AnimationSystemFileLoadUtils

// @f4 0x142a6ba70  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AnimationSystemFileLoadUtils {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AnimationSystemFileLoadUtils;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AnimationSystemFileLoadUtils(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AnimationSystemFileLoadUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AnimationSystemFileLoadUtils

// @f4 0x142a6ba80  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_AnimationSystemFileLoadUtils[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_AnimationSystemFileLoadUtils()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_AnimationSystemFileLoadUtils, 0);
}

// @f4 0x142bc23e0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AnimationSystemFileLoadUtils()
{
}

// @f4 0x142bc23f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AnimationSystemFileLoadUtils {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AnimationSystemFileLoadUtils()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AnimationSystemFileLoadUtils

// @f4 0x142bc2400
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AnimationSystemFileLoadUtils {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AnimationSystemFileLoadUtils()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AnimationSystemFileLoadUtils
