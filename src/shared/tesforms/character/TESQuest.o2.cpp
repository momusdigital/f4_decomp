// Functions of shared/tesforms/character/TESQuest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <type_traits>
#include <stdint.h>
#include <intrin.h>
#include <atomic>
#include "NiRefObject.h"
#include "TESForm.h"
#include <new>
#include "MemoryManager.h"
#include <cstdint>
#include <string.h>
#include <xmmintrin.h>
#include "BSPointerHandle.h"
#include <stdlib.h>
#include <emmintrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/ArrayCount.h"
#include "shared/BSTArrayIterator.h"
#include "shared/BlockTree.h"
#include "shared/Container.h"
#include "shared/Cursor.h"
#include "shared/DispatchView.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashTable.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnedObject.h"
#include "shared/PointerBlockPool.h"
#include "shared/PolymorphicObject.h"
#include "shared/ScatterEntry.h"
#include "shared/SlotBlock.h"
#include "shared/TreeBlock.h"
#include "shared/ValueChainNode.h"
#include "TESObjectREFR.h"
#include "shared/KeyObject.h"
#include "BSFixedString.h"
#include "BSExtraData.h"
#include "BSReadWriteLock.h"
#include "shared/HandleManager.h"
#include "shared/RefPtr.h"
#include "shared/ConditionCheckParams.h"
#include "shared/FixedString.h"
#include "Actor.h"
#include "shared/BGSPackageDataList.h"
#include "shared/TESCondition.h"
#include "BSTArray_inst.h"
#include "AIProcess.h"
#include "types/BGSScene.h"
#include "types/ScrapHeap.h"
#include "types/BGSQuestObjective.h"
#include "enums/BSContainer.h"

// @f4 0x1405edcf0  bscore/bstscrapset.h:48
namespace ns_BSTScrapSet_TESQuest_ctor {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTScrapSet_TESQuest_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTScrapSet_TESQuest_ctor

// @f4 0x1405edd40  bscore/bstscrapset.h:49
namespace ns_BSTScrapSet_ctor_uint {
struct Result
{
    uint8_t unknown000[0x20];
    void* unknown020;
    uint8_t unknown028[0x40];
    uint32_t unknown068;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void BSTObjectArenaScrapAllocBase_ctor(Object* object);
Result* BSTObjectArenaScrapAlloc_Allocate(Object* object, uint32_t size);

Object* BSTScrapSet_ctor_uint(Object* object)
{
    BSTObjectArenaScrapAllocBase_ctor(object);
    object->unknown00c = 8;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = BSTObjectArenaScrapAlloc_Allocate(object, 0x80);
    result->unknown068 = 0;
    result->unknown020 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace ns_BSTScrapSet_ctor_uint

// @f4 0x1405edd90  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_ctor_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_1 {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_ctor_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_1(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    BSTArrayBase_ctor((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace ns_BSTSmallArray_ctor_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_1

// @f4 0x1405ede70  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_TESQuest_80_ctor {
uint64_t IFormFactory_RegisterFormFactory(uint8_t, uint64_t);

extern unsigned char ConcreteFormFactory_TESQuest_80_vftable[];

uint64_t ConcreteFormFactory_TESQuest_80_ctor(uint64_t self, uint64_t apName)
{
    *reinterpret_cast<uint64_t*>(self + 0x8) = apName;
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(ConcreteFormFactory_TESQuest_80_vftable);
    IFormFactory_RegisterFormFactory(0x50, self);
    return self;
}
}   // namespace ns_ConcreteFormFactory_TESQuest_80_ctor

// @f4 0x1405ee010
namespace ns_BGSLocationReferenceIDArray_ctor_TESQuest {

// Assigns the reference-counted pointer member at offset 8 from another object.
void BSTArray_unsigned_int_BSTArrayHeapAllocator_ctor_BGSCombinedCellGeometryDB(RefPtr* self, const RefPtr* rhs);

struct BGSLocationReferenceIDArray {
    int64_t pLocation;
    RefPtr unk08;
};

// Copy assignment: copies the first member and assigns the counted pointer.
BGSLocationReferenceIDArray* BGSLocationReferenceIDArray_ctor(BGSLocationReferenceIDArray* self, const BGSLocationReferenceIDArray& rhs)
{
    self->pLocation = rhs.pLocation;
    BSTArray_unsigned_int_BSTArrayHeapAllocator_ctor_BGSCombinedCellGeometryDB(&self->unk08, &rhs.unk08);
    return self;
}
}   // namespace ns_BGSLocationReferenceIDArray_ctor_TESQuest

// @f4 0x1405ee040
namespace ns_BGSLocationReferenceIDArray_ctor_TESQuest_2 {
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

// The reference IDs of a location.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BGSLocationReferenceIDArray {
public:
    BGSLocationReferenceIDArray();

    uint64_t pLocation;
    BSTArray ids;
};

// src: modding community (Buffout 4 PDB)
BGSLocationReferenceIDArray::BGSLocationReferenceIDArray()
{
}
}   // namespace ns_BGSLocationReferenceIDArray_ctor_TESQuest_2

// @f4 0x1405ee070  shared/tesforms/character/TESQuest.cpp:2401
namespace ns_CheckRefAgainstConditionsFunc_ctor {
extern const unsigned char CheckRefAgainstConditionsFunc_vftable[];

extern "C" void ConditionCheckParams_ctor_TESCondition(void* paramData);


struct CheckRefAgainstConditionsFunc {
    const void* vtable;                 // 0x00
    ConditionCheckParams ParamData;     // 0x08
    void* pGoodDataArray;               // 0x70
    void* pTimer;                       // 0x78
    void* pConditions;                  // 0x80
    void* pTimeOutRef;                  // 0x88
    unsigned int uiTimeOutID;           // 0x90
    bool bAllowDead;                    // 0x94
    bool bAllowDisabled;                // 0x95
    bool bAllowReserved;                // 0x96
    bool bAllowDestroyed;               // 0x97
    bool bContinued;                    // 0x98
};

// src: PDB 1.10.155 -- CheckRefAgainstConditionsFunc constructor
CheckRefAgainstConditionsFunc* CheckRefAgainstConditionsFunc_ctor(CheckRefAgainstConditionsFunc* self)
{
    self->vtable = CheckRefAgainstConditionsFunc_vftable;
    ConditionCheckParams_ctor_TESCondition(&self->ParamData);
    self->pGoodDataArray = nullptr;
    self->pTimer = nullptr;
    self->pConditions = nullptr;
    self->pTimeOutRef = nullptr;
    self->uiTimeOutID = 0;
    self->bAllowDead = false;
    self->bAllowDisabled = false;
    self->bAllowReserved = false;
    self->bAllowDestroyed = false;
    self->bContinued = false;
    return self;
}
}   // namespace ns_CheckRefAgainstConditionsFunc_ctor

// @f4 0x1405ee1c0  shared/tesforms/character/TESQuest.cpp:2542
namespace ns_FindRefConditionalStateData_ctor {
struct ConditionTarget;

struct FindRefConditionalStateData
{
    void* vftable;
    ConditionTarget* target;
    uint8_t pad[0x60];
    void* ConditionChecker_pGoodDataArray;
    void* ConditionChecker_pTimer;
    void* ConditionChecker_pConditions;
    void* ConditionChecker_pTimeOutRef;
    void* m90;
    uint8_t ConditionChecker_bContinued;
    uint8_t pad99[0x7];
    BSTArrayHeapAllocator allocator1;
    uint8_t padb0[8];
    BSTArrayHeapAllocator allocator2;
    uint8_t padc8[0x8];
    void* pTimeOutLoc;
    int32_t md8;
};

extern "C" unsigned char CheckRefAgainstConditionsFunc_vftable[];
extern "C" void ConditionCheckParams_ctor_TESCondition(ConditionTarget*);
extern "C" void BSTArrayBase_ctor(void*);
extern "C" void BSTArrayHeapAllocator_ctor(void*);

void* FindRefConditionalStateData_ctor(FindRefConditionalStateData* self)
{
    void* zero = 0;
    BSTArrayHeapAllocator* allocator1;
    BSTArrayHeapAllocator* allocator2;

    ((void**)&self->vftable)[0] = CheckRefAgainstConditionsFunc_vftable;
    ConditionCheckParams_ctor_TESCondition((ConditionTarget *)(&self->target));

    allocator1 = &self->allocator1;
    allocator2 = &self->allocator2;

    self->ConditionChecker_pGoodDataArray = zero;
    self->ConditionChecker_pTimer = zero;
    self->ConditionChecker_pConditions = zero;
    self->ConditionChecker_pTimeOutRef = zero;
    self->m90 = zero;
    self->ConditionChecker_bContinued = (uint8_t)zero;

    BSTArrayHeapAllocator_ctor(allocator1);
    BSTArrayBase_ctor((uint8_t*)allocator1 + 0x10);
    BSTArrayHeapAllocator_ctor(allocator2);
    BSTArrayBase_ctor((uint8_t*)allocator2 + 0x10);

    self->pTimeOutLoc = zero;
    self->md8 = (int32_t)zero;
    self->ConditionChecker_pGoodDataArray = allocator1;
    return self;
}
}   // namespace ns_FindRefConditionalStateData_ctor

// @f4 0x1405ee2e0  shared/tesforms/character/TESQuest.cpp:2282
namespace ns_FindUnloadedUniqueNPCRefsForAliasVisitor_ctor {
class BGSLocation;
class BGSRefAlias;
class TESQuest;
uint8_t* InitializeFields0And8And10And18And20And28And30And64And38And40And48And50And58And60(uint8_t* fields) throw();

struct NiRefObject
{
    virtual void Dummy0();
    virtual void Destroy() throw();
    volatile long refCount;
};

class ExtraDataList;
struct TESObjectREFR
{
    uint8_t pad[0x20];
    NiRefObject holder;     // 0x20
    uint8_t pad2[0xd0];
    ExtraDataList* spExtraList;
};

struct Held2
{
    uint8_t pad[0x100];
    void* field100;
};

TESObjectREFR* TESQuest_GetAliasTestCharacter() throw();
void ExtraDataList_SetLocation(void* a, void* b) throw();
void ConditionCheckParams_InitFromForm(void* a, void* b) throw();

struct FindUnloadedUniqueNPCRefsForAliasVisitor
{
    void* a;                        // 0x00
    void* b;                        // 0x08
    void* d;                        // 0x10
    void* c;                        // 0x18
    TESObjectREFR* held;           // 0x20
    uint8_t fields[0x40];           // 0x28
};

FindUnloadedUniqueNPCRefsForAliasVisitor* FindUnloadedUniqueNPCRefsForAliasVisitor_ctor(FindUnloadedUniqueNPCRefsForAliasVisitor* self, void* apOutRefArray, BGSRefAlias* apAlias, BGSLocation* apThisLoc, void* apQuest)
{
    TESObjectREFR** h = &self->held;
    self->a = apOutRefArray;
    self->b = apAlias;
    self->c = apThisLoc;
    self->d = apQuest;
    *h = 0;
    InitializeFields0And8And10And18And20And28And30And64And38And40And48And50And58And60(self->fields);
    TESObjectREFR* n = TESQuest_GetAliasTestCharacter();
    TESObjectREFR* old = self->held;
    if (old != n)
    {
        if (n)
            _InterlockedIncrement(&n->holder.refCount);
        self->held = n;
        if (old)
        {
            NiRefObject* h = &old->holder;
            if (((_InterlockedExchangeAdd(&h->refCount, -1) - 1) & 0x3ff) == 0)
                h->Destroy();
        }
    }
    ExtraDataList_SetLocation(self->held->spExtraList, self->c);
    *(void**)self->fields = self->held;
    ConditionCheckParams_InitFromForm(self->fields, self->d);
    return self;
}
}   // namespace ns_FindUnloadedUniqueNPCRefsForAliasVisitor_ctor

// @f4 0x1405ee640
namespace ns_SharedConditionCache_ctor {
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

namespace  {
// Condition results shared between checks.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class SharedConditionCache {
public:
    SharedConditionCache();

    uint64_t unknown00;
    BSTArray results;
    BSTArray forms;
};

// src: modding community (Buffout 4 PDB)
SharedConditionCache::SharedConditionCache()
{
}
}
}   // namespace ns_SharedConditionCache_ctor

// @f4 0x1405ee6d0
namespace ns_BSScrapArray_TESQuest_dtor {
struct TESQuest;  // TESQuest
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<TESQuest*, BSScrapArrayAllocator>
struct TESQuestPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_TESQuest_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void TESQuestPtrArrayScrap::BSScrapArray_TESQuest_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_TESQuest_dtor

// @f4 0x1405ee700
namespace ns_BSScrapArray_TESCondition_dtor {
struct TESCondition;  // TESCondition
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<TESCondition*, BSScrapArrayAllocator>
struct TESConditionPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_TESCondition_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void TESConditionPtrArrayScrap::BSScrapArray_TESCondition_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_TESCondition_dtor

// @f4 0x1405ee730  bscore/BSTArray.inl:155
namespace ns_BSTArray_SharedConditionCache_BSTArrayHeapAllocator_dtor {
struct Anonymous_namespace_SharedConditionCache;  // `anonymous_namespace'::SharedConditionCache
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<`anonymous_namespace'::SharedConditionCache*, BSTArrayHeapAllocator>
struct Anonymous_namespace_SharedConditionCachePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_SharedConditionCache_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void Anonymous_namespace_SharedConditionCachePtrArray::BSTArray_SharedConditionCache_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_SharedConditionCache_BSTArrayHeapAllocator_dtor

// @f4 0x1405ee770  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_QuestStatus_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkQuestStatus_Event;  // BSTEventSink<QuestStatus::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<QuestStatus::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkQuestStatus_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_QuestStatus_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkQuestStatus_EventPtrArray::BSTArray_BSTEventSink_QuestStatus_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_QuestStatus_Event_BSTArrayHeapAllocator_dtor

// @f4 0x1405ee7b0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_TESQuestEvent_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkTESQuestEvent_Event;  // BSTEventSink<TESQuestEvent::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESQuestEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_TESQuestEvent_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESQuestEvent_EventPtrArray::BSTArray_BSTEventSink_TESQuestEvent_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_TESQuestEvent_Event_BSTArrayHeapAllocator_dtor

// @f4 0x1405ee7f0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSQuestInstanceText_BSTArrayHeapAllocator_dtor {
struct BGSQuestInstanceText;  // BGSQuestInstanceText
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSQuestInstanceText*, BSTArrayHeapAllocator>
struct BGSQuestInstanceTextPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSQuestInstanceText_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSQuestInstanceTextPtrArray::BSTArray_BGSQuestInstanceText_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSQuestInstanceText_BSTArrayHeapAllocator_dtor

// @f4 0x1405ee830  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSQuestObjective_BSTArrayHeapAllocator_dtor {
struct BGSQuestObjective;  // BGSQuestObjective
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSQuestObjective*, BSTArrayHeapAllocator>
struct BGSQuestObjectivePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSQuestObjective_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSQuestObjectivePtrArray::BSTArray_BGSQuestObjective_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSQuestObjective_BSTArrayHeapAllocator_dtor

// @f4 0x1405ee870  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSScene_BSTArrayHeapAllocator_dtor {
struct BGSScene;  // BGSScene
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSScene*, BSTArrayHeapAllocator>
struct BGSScenePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSScene_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSScenePtrArray::BSTArray_BGSScene_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSScene_BSTArrayHeapAllocator_dtor

// @f4 0x1405ee8b0  bscore/BSTArray.inl:155
namespace ns_BSTArray_TESGlobal_BSTArrayHeapAllocator_dtor {
struct TESGlobal;  // TESGlobal
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TESGlobal*, BSTArrayHeapAllocator>
struct TESGlobalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_TESGlobal_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESGlobalPtrArray::BSTArray_TESGlobal_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_TESGlobal_BSTArrayHeapAllocator_dtor

// @f4 0x1405ee8f0  bscore/BSTArray.inl:155
namespace ns_BSTArray_TESQuest_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_TESQuest_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_TESQuest_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_TESQuest_BSScrapArrayAllocator_dtor

// @f4 0x1405ee920  bscore/BSTArray.inl:155
namespace ns_BSTArray_TESQuestStage_BSTArrayHeapAllocator_dtor {
struct TESQuestStage;  // TESQuestStage
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TESQuestStage*, BSTArrayHeapAllocator>
struct TESQuestStagePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_TESQuestStage_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESQuestStagePtrArray::BSTArray_TESQuestStage_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_TESQuestStage_BSTArrayHeapAllocator_dtor

// @f4 0x1405ee960  bscore/BSTArray.inl:155
namespace ns_BSTArray_TESTopic_BSTArrayHeapAllocator_dtor {
struct TESTopic;  // TESTopic
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TESTopic*, BSTArrayHeapAllocator>
struct TESTopicPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_TESTopic_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESTopicPtrArray::BSTArray_TESTopic_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_TESTopic_BSTArrayHeapAllocator_dtor

// @f4 0x1405ee9a0  bscore/BSTArray.inl:155
namespace ns_BSTArray_TESCondition_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_TESCondition_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_TESCondition_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_TESCondition_BSScrapArrayAllocator_dtor

// @f4 0x1405ee9d0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTTuple_TESFile_unsigned_int_BSTArrayHeapAllocator_dtor {
struct BSTTupleTESFileUint;  // BSTTuple<TESFile*,uint>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<TESFile*,uint>, BSTArrayHeapAllocator>
struct BSTTupleTESFileUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTTuple_TESFile_unsigned_int_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleTESFileUintArray::BSTArray_BSTTuple_TESFile_unsigned_int_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTTuple_TESFile_unsigned_int_BSTArrayHeapAllocator_dtor

// @f4 0x1405eea10  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSLocationReferenceIDArray_BSTArrayHeapAllocator_dtor {
void BSTArrayBase_dtor(BSTArrayBase*) throw();
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*) throw();

struct StoredArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;
    ~StoredArray() throw()
    {
        if (allocator.data) {
            allocator.Deallocate();
            entries.size = 0;
        }
        BSTArrayBase_dtor(&entries);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

struct Element
{
    uint64_t key;                       // 0x00
    StoredArray array;        // 0x08
};

struct Table
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;

    void BSTArray_BGSLocationReferenceIDArray_BSTArrayHeapAllocator_dtor();
};

void Table::BSTArray_BGSLocationReferenceIDArray_BSTArrayHeapAllocator_dtor()
{
    Element* data = (Element*)allocator.data;
    if (data)
    {
        uint32_t n = entries.size;
        if (n)
        {
            Element* e = data;
            uint64_t i = n;
            do
            {
                e->array.~StoredArray();
                ++e;
            } while (--i);
        }
        allocator.Deallocate();
        entries.size = 0;
    }
    BSTArrayBase_dtor(&entries);
    BSTArrayHeapAllocator_dtor(&allocator);
}
}   // namespace ns_BSTArray_BGSLocationReferenceIDArray_BSTArrayHeapAllocator_dtor

// @f4 0x1405eeaa0  bscore/BSTArray.inl:155
namespace ns_BSTArray_UNLOADED_NPC_DATA_BSTArrayHeapAllocator_dtor {
struct Anonymous_namespace_UNLOADED_NPC_DATA;  // `anonymous_namespace'::UNLOADED_NPC_DATA
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<`anonymous_namespace'::UNLOADED_NPC_DATA, BSTArrayHeapAllocator>
struct Anonymous_namespace_UNLOADED_NPC_DATAArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_UNLOADED_NPC_DATA_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void Anonymous_namespace_UNLOADED_NPC_DATAArray::BSTArray_UNLOADED_NPC_DATA_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_UNLOADED_NPC_DATA_BSTArrayHeapAllocator_dtor

// @f4 0x1405eeae0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_TESObjectREFR_4 {
// An array that keeps a few items inline: the top bit of the first word says which storage is live.  src: modding community (BSTSmallArray)
struct SmallArray {
    uint32_t capacity;
    uint32_t unknown004;
    union {
        void* heap;
        char local[8];
    } storage;
    BSTArrayBase base;

    void BSTArray_dtor_TESObjectREFR_4();
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArray* array);
// The count's destructor.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);

// Frees the storage if there is any, empties the array and destroys the count.
void SmallArray::BSTArray_dtor_TESObjectREFR_4()
{
    void* data = (capacity & 0x80000000) ? storage.local : storage.heap;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTArray_dtor_TESObjectREFR_4

// @f4 0x1405eeb20  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTSmallArray_1 {
// src: PC_PDB_2019 0x1405eeb20
// BSTArray<BSTSmallArray<BSPointerHandle<TESObjectREFR>,1>, BSTArrayHeapAllocator>::~BSTArray()
// (Shared/TESForms/Character/TESQuest.cpp): destroys the inner handle arrays, frees the heap block, then the
// BSTArrayBase and BSTArrayHeapAllocator parts.

// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// Storage access and allocator teardown for each allocator kind.
inline void* GetArrayBuffer(const BSTArrayHeapAllocator& arAllocator)
{
    return arAllocator.data;
}

template <unsigned int N>
inline void* GetArrayBuffer(const BSTSmallArrayHeapAllocator<N>& arAllocator)
{
    return arAllocator.GetBuffer();
}

inline void DestroyAllocator(BSTArrayHeapAllocator* apAllocator)
{
    BSTArrayHeapAllocator_dtor(apAllocator);
}

template <unsigned int N>
inline void DestroyAllocator(BSTSmallArrayHeapAllocator<N>*)
{
}

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (GetArrayBuffer(*this)) {
            unsigned int count = this->size;
            T* items = (T*)GetArrayBuffer(*this);
            for (unsigned int i = 0; i < count; ++i) {
                items->~T();
                ++items;
            }
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
        DestroyAllocator(this);
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};


// src: PC_PDB_2019 (BSUntypedPointerHandle<IndexBits, AgeBits>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

// src: PC_PDB_2019 (BSPointerHandle<T, Handle>)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template class BSTArray<BSTSmallArray<BSPointerHandle<TESObjectREFR>, 1>, BSTArrayHeapAllocator>;
}   // namespace ns_BSTArray_dtor_BSTSmallArray_1

// @f4 0x1405eed50  bscore/bstbtree.h:237
namespace ns_BSTBTreePolicy_dtor_TESQuest {
struct Node {
    uint8_t unk00[0x30];
    union {
        void* children[7];
        Node* next;
    };
    uint32_t count;
};

struct Tree;
extern "C" void BSTBTreePolicy_ClearNode_TESQuest(Tree* self, void** child, void* scratch, bool flag);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(Tree* self, void* node);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(Tree* self);

struct Tree {
    uint64_t unk00;
    uint32_t size;
    int32_t cap;
    Node* root;
    Node* freeList;

    void BSTBTreePolicy_dtor_TESQuest();
};

void Tree::BSTBTreePolicy_dtor_TESQuest() {
    Node* r = root;
    if (r != nullptr) {
        uint32_t n = r->count;
        if (n != 0) {
            void** p = r->children;
            uint32_t scratch;
            do {
                BSTBTreePolicy_ClearNode_TESQuest(this, p, &scratch, true);
                ++p;
            } while (--n != 0);
            BSTBTreePolicy_ClearNode_TESQuest(this, p, &scratch, true);
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, r);
        cap -= 6;
    }
    root = nullptr;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    for (Node* cur = freeList; cur != nullptr; ) {
        Node* p = cur;
        cur = cur->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, p);
    }
    size = 0;
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTBTreePolicy_dtor_TESQuest

// @f4 0x1405eee30
namespace ns_BSTEventSource_QuestStatus_Event_dtor {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_QuestStatus_Event_dtor();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_QuestStatus_Event_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_QuestStatus_Event_dtor

// @f4 0x1405eeed0
namespace ns_BSTEventSource_TESQuestEvent_Event_dtor {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_TESQuestEvent_Event_dtor();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_TESQuestEvent_Event_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_TESQuestEvent_Event_dtor

// @f4 0x1405eefc0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_BGSRefAlias_BSTObjectArenaScrapAlloc_128_dtor {
// One block of the arena: 128 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[128];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_BGSRefAlias_BSTObjectArenaScrapAlloc_128_dtor(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 128) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace ns_BSTObjectArena_BGSRefAlias_BSTObjectArenaScrapAlloc_128_dtor

// @f4 0x1405ef100  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSDialogueBranch {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);


struct ScatterEntry
{
    uint32_t key;
    void* value;
    ScatterEntry* next;
};

void BSTScatterTableKernel_NoOpFunctor_BGSDialogueBranch(ScatterEntry* entry, void** value);


inline void ReleaseStorage(void* storage)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
}

struct ScatterTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSlotHint;
    ScatterEntry* chainEnd;
    void* allocator;
    ScatterEntry* entries;

    void BSTScatterTableBase_dtor_BGSDialogueBranch();
};

void ScatterTable::BSTScatterTableBase_dtor_BGSDialogueBranch()
{
    ScatterEntry* entry = entries;
    if (entry)
    {
        for (uint32_t remaining = capacity; remaining; ++entry)
        {
            --remaining;
            if (entry->next)
            {
                BSTScatterTableKernel_NoOpFunctor_BGSDialogueBranch(entry, &entry->value);
                entry->next = 0;

            }
        }
        ReleaseStorage(entries);
        capacity = 0;
        freeCount = 0;
        entries = 0;
        freeSlotHint = 0;
        return;
    }
    capacity = 0;
    freeCount = 0;
    freeSlotHint = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSDialogueBranch

// @f4 0x1405ef1c0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_TESQuest_TESFile {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_TESQuest_TESFile(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_TESQuest_TESFile(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_TESQuest_TESFile(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_TESQuest_TESFile

// @f4 0x1405ef310
namespace ns_BSTSmallArray_dtor_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_1 {
// src: Fallout 4 BSTArray allocator helper; the high bit of the size dword marks
// an inline (non-heap) buffer, in which case data points at the inline storage.
extern "C" {
    void BSTArrayBase_dtor(void* p);
    void BSTSmallArrayHeapAllocatorCore_Deallocate(void* p);
}

struct SmallBuffer {
    uint32_t flags;     // 0x00 - high bit selects inline storage
    uint32_t pad04;     // 0x04
    void*    data;      // 0x08 - heap pointer or inline storage
    uint32_t count;     // 0x10
};

void BSTSmallArray_dtor_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_1(SmallBuffer* a)
{
    void* p = (a->flags & 0x80000000u) ? (void*)&a->data : a->data;
    if (p)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(a);
        a->count = 0;
    }
    BSTArrayBase_dtor(&a->count);
}
}   // namespace ns_BSTSmallArray_dtor_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_1

// @f4 0x1405ef380  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_TESQuest_80_dtor {
class TESQuest;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESQuest, 80>::~ConcreteFormFactory()
{
    UnregisterFormFactory(80);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_TESQuest_80_dtor

// @f4 0x1405ef410
namespace ns_BGSLocationReferenceIDArray_dtor {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void BSTArrayBase_dtor(BSTArrayBase* apThis);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apThis);

void BGSLocationReferenceIDArray_dtor(char* apThis)
{
	Array* pArray = reinterpret_cast<Array*>(apThis + 8);
	if (pArray->kAlloc.data)
	{
		pArray->kAlloc.Deallocate();
		pArray->kBase.size = 0;
	}
	BSTArrayBase_dtor(&pArray->kBase);
	BSTArrayHeapAllocator_dtor(&pArray->kAlloc);
}
}   // namespace ns_BGSLocationReferenceIDArray_dtor

// @f4 0x1405ef4a0
namespace ns_FindRefConditionalStateData_dtor {
void BSTArrayBase_dtor(BSTArrayBase*) throw();
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*) throw();

struct StoredArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;
    ~StoredArray() throw()
    {
        if (allocator.data) {
            allocator.Deallocate();
            entries.size = 0;
        }
        BSTArrayBase_dtor(&entries);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

// src: RTTI (vtable ??_7ILinkedReferenceFunctor@TESObjectREFRDef@@6B@)
struct TESObjectREFRDef
{
    class ILinkedReferenceFunctor
    {
    public:
        virtual ~ILinkedReferenceFunctor() throw() {}
        char pad08[0xa0 - 8];
    };
};

class FindRefConditionalStateData : public TESObjectREFRDef::ILinkedReferenceFunctor
{
public:
    void FindRefConditionalStateData_dtor();

    StoredArray GoodLoadedRefs;        // 0xa0
    StoredArray GoodUnloadedRefs;       // 0xb8
};

void FindRefConditionalStateData::FindRefConditionalStateData_dtor()
{
    GoodUnloadedRefs.~StoredArray();
    GoodLoadedRefs.~StoredArray();
    this->TESObjectREFRDef::ILinkedReferenceFunctor::~ILinkedReferenceFunctor();
}
}   // namespace ns_FindRefConditionalStateData_dtor

// @f4 0x1405ef5a0
namespace ns_QueuedPromoteQuestTask_dtor {
void BSTArray_BGSLocationReferenceIDArray_BSTArrayHeapAllocator_dtor(uint8_t* object);
void QueuedPromoteReferencesTask_dtor(void* object);

struct QueuedPromoteQuestTask
{
    uint8_t unknown000[0x80];
    uint8_t unknown080;
};

void QueuedPromoteQuestTask_dtor(QueuedPromoteQuestTask* object)
{
    BSTArray_BGSLocationReferenceIDArray_BSTArrayHeapAllocator_dtor(&object->unknown080);
    QueuedPromoteReferencesTask_dtor(object);
}
}   // namespace ns_QueuedPromoteQuestTask_dtor

// @f4 0x1405ef640  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_QueuedPromoteQuestTask_operator_assign {
struct IOTask
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

IOTask** NiPointer_QueuedPromoteQuestTask_operator_assign(IOTask** apThis, IOTask* apObject)
{
	IOTask* pOld = *apThis;
	if (pOld != apObject)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace ns_NiPointer_QueuedPromoteQuestTask_operator_assign

// @f4 0x1405efc40  bscore/bstarrayalg.h:114
namespace ns_BSContainer_ArrayElementDeleter_SharedConditionCache_operator_call {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void SharedConditionCache_dtor(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

int BSContainer_ArrayElementDeleter_SharedConditionCache_operator_call(void* apArg1, void* apThing)
{
    if (apThing != 0)
    {
        SharedConditionCache_dtor(apThing, apThing);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apThing, 0);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_ArrayElementDeleter_SharedConditionCache_operator_call

// @f4 0x1405efc90  bscore/bstarrayalg.h:114
namespace ns_BSContainer_ArrayElementDeleter_BGSQuestInstanceText_operator_call {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSQuestInstanceText_dtor(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

int BSContainer_ArrayElementDeleter_BGSQuestInstanceText_operator_call(void* apArg1, void* apThing)
{
    if (apThing != 0)
    {
        BGSQuestInstanceText_dtor(apThing, apThing);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apThing, 0);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_ArrayElementDeleter_BGSQuestInstanceText_operator_call

// @f4 0x1405efce0  bscore/bstarrayalg.h:114
namespace ns_BSContainer_ArrayElementDeleter_BGSQuestObjective_operator_call {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSQuestObjective_dtor(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

int BSContainer_ArrayElementDeleter_BGSQuestObjective_operator_call(void* apArg1, void* apThing)
{
    if (apThing != 0)
    {
        BGSQuestObjective_dtor(apThing, apThing);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apThing, 0);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_ArrayElementDeleter_BGSQuestObjective_operator_call

// @f4 0x1405efd30  bscore/bstarrayalg.h:114
namespace ns_BSContainer_ArrayElementDeleter_TESQuestStage_operator_call {
class OwnedEntry;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);
void TESQuestStage_dtor(OwnedEntry* entry);

// src: reasoned name (destroys the entry and returns its memory to the heap; always returns 1)
uint32_t BSContainer_ArrayElementDeleter_TESQuestStage_operator_call(void* owner, OwnedEntry* apThing)
{
    if (apThing) {
        TESQuestStage_dtor(apThing);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apThing, 0);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_ArrayElementDeleter_TESQuestStage_operator_call

// @f4 0x1405efde0  shared/tesforms/character/TESQuest.h:1047
namespace ns_TESQuest_ForEachTopicFunctor_operator_call_ClearAllSaidOnceInfosFunctor {
struct Item;

void TESTopic_ClearSaidOnceInfos(Item* item) throw();

struct ItemList
{
    Item** data;      // 0x00
    char pad08[8];
    uint32_t size;              // 0x10

    Item** begin() { return size == 0 ? 0 : data; }
    Item** end() { return size == 0 ? 0 : data + size; }
};

int TESQuest_ForEachTopicFunctor_operator_call_ClearAllSaidOnceInfosFunctor(void* unused0, void* unused1, ItemList* apArray)
{
    if (apArray)
    {
        Item** it = apArray->begin();
        Item** last = apArray->end();
        for (; it != last; ++it)
            TESTopic_ClearSaidOnceInfos(*it);
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESQuest_ForEachTopicFunctor_operator_call_ClearAllSaidOnceInfosFunctor

// @f4 0x1405efe40  shared/tesforms/character/TESQuest.h:1047
uint64_t BSTArray_ForEach_ContainsDialogueOfSubtypeFunctor(uint64_t, uint64_t);

uint32_t TESQuest_ForEachTopicFunctor_operator_call_ContainsDialogueOfSubtypeFunctor(uint64_t self, uint64_t arg2, uint64_t apArray)
{
    if (apArray == 0) {
        return 1;
    }
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self);
    BSTArray_ForEach_ContainsDialogueOfSubtypeFunctor(apArray, value1);
    return 1;
}

// @f4 0x1405efe60  shared/tesforms/character/TESQuest.h:1047
namespace ns_TESQuest_ForEachTopicFunctor_operator_call_ContainsKeywordDialogueFunctor {
extern "C" {
    void BSTArray_ForEach_ContainsKeywordDialogueFunctor(void* param_rcx, void* param_rdx);
}

struct TargetObject {
    void* unk_field_0;
};

int32_t TESQuest_ForEachTopicFunctor_operator_call_ContainsKeywordDialogueFunctor(TargetObject* self, void* param_rdx, void* apArray) {
    if (apArray != nullptr) {
        BSTArray_ForEach_ContainsKeywordDialogueFunctor(apArray, self->unk_field_0);
    }

    return BSContainer::Continue;
}
}   // namespace ns_TESQuest_ForEachTopicFunctor_operator_call_ContainsKeywordDialogueFunctor

// @f4 0x1405efe80  shared/tesforms/character/TESQuest.h:1047
namespace ns_TESQuest_ForEachTopicFunctor_operator_call_GetAllMatchingInfosFunctor {
extern "C" {
    void BSTArray_ForEach_GetAllMatchingInfosFunctor(void* param_rcx, void* param_rdx);
}

struct TargetObject {
    void* unk_field_0;
};

int32_t TESQuest_ForEachTopicFunctor_operator_call_GetAllMatchingInfosFunctor(TargetObject* self, void* param_rdx, void* apArray) {
    if (apArray != nullptr) {
        BSTArray_ForEach_GetAllMatchingInfosFunctor(apArray, self->unk_field_0);
    }

    return BSContainer::Continue;
}
}   // namespace ns_TESQuest_ForEachTopicFunctor_operator_call_GetAllMatchingInfosFunctor

// @f4 0x1405eff40  shared/tesforms/character/TESQuest.cpp:2632
struct StepState {
    int32_t current;
    int32_t next;
    int32_t result;
    uint32_t field0c;
    void* source;
    void* target;
    uint8_t started;
};

int32_t TESWorldSpace_ForEachMobilePersistentRef_CheckRefAgainstConditionsFunc(void* item, void* source);
int32_t TESWorldSpace_ForEachFixedPersistentRef_CheckRefAgainstConditionsFunc(void* item, void* source, int32_t index);

// ForEachWorldSpaceFunctor_CheckRefAgainstConditionsFunc_operator_call: advances the step once the target item has been reached.
int32_t ForEachWorldSpaceFunctor_CheckRefAgainstConditionsFunc_operator_call(StepState* self, void* item)
{
    if (!self->started) {
        if (!self->target || self->target == item)
            self->started = 1;
    }
    if (self->started) {
        if (self->current == self->next)
            self->result = TESWorldSpace_ForEachMobilePersistentRef_CheckRefAgainstConditionsFunc(item, self->source);
        if (self->result == 1) {
            self->result = TESWorldSpace_ForEachFixedPersistentRef_CheckRefAgainstConditionsFunc(item, self->source, self->current);
            self->current = self->next;
        }
        return self->result;
    }
    return self->result;
}

// @f4 0x1405effc0  shared/tesforms/character/TESQuest.cpp:6322
namespace ns_TargetsUpdater_TESQuestTarget_BSScrapArrayAllocator_operator_call {
struct BGSKeyword;
struct TESConditionItem;
struct BGSStoryEvent;

// src: reasoned
namespace BSContainer
{
enum ForEachResult
{
	kStop = 0,
	kContinue = 1
};
}


// src: PDB 1.10.155
struct TESQuest : TESForm
{
};


// src: CommonLibF4
class BSScrapArrayAllocator
{
public:
	struct ScrapHeap;

	ScrapHeap* pScrapHeap;    // 00
	void* pData;              // 08
	unsigned int uiCapacity;  // 10
};


// src: PDB 1.10.155
struct TESQuestTarget
{
	struct REF_DATA;

	unsigned char cFlags;        // 00
	TESCondition objConditions;  // 08
	unsigned int uiTargetAlias;  // 10
	BGSKeyword* pKeyword;        // 18
	BSTArray<REF_DATA*, BSTArrayHeapAllocator> TargetA;  // 20
};

// src: PDB 1.10.155
struct BGSQuestObjective
{
	void* pDisplayText;            // 00
	TESQuest* pOwnerQuest;         // 08
	TESQuestTarget** pTargetsA;    // 10
	unsigned int uiNumTargets;     // 18
	unsigned short usIndex;        // 1c
	bool bInitialized;             // 1e
	char cState;                   // 1f
	unsigned int uiFlags;          // 20
};


void ConditionCheckParams_ctor_TESCondition(ConditionCheckParams* apParams);  // ConditionCheckParams::ConditionCheckParams  // src: PC_PDB_2019
void ConditionCheckParams_InitFromForm(ConditionCheckParams* apParams, const TESForm* apForm);  // ConditionCheckParams::InitFromForm  // src: PC_PDB_2019

// TESQuestTarget::UpdateTargetArray  // src: PC_PDB_2019
void TESQuestTarget_UpdateTargetArray(TESQuestTarget* apTarget, TESQuest* apQuest, ConditionCheckParams* apParams, bool abForceRepath);

// IsInArray<TESQuestTarget*>, then BSTArray<TESQuestTarget*, BSScrapArrayAllocator>::Add and ::RemoveFast  // src: PC_PDB_2019
bool IsInArray_TESQuestTarget_BSScrapArrayAllocator_TESQuestTarget(const BSTArray<TESQuestTarget*, BSScrapArrayAllocator>* apTargets, TESQuestTarget* const& arpTarget);
void BSTArray_TESQuestTarget_BSScrapArrayAllocator_Add(BSTArray<TESQuestTarget*, BSScrapArrayAllocator>* apTargets, TESQuestTarget* const& arpTarget);
void BSTArray_TESQuestTarget_BSScrapArrayAllocator_RemoveFast(BSTArray<TESQuestTarget*, BSScrapArrayAllocator>* apTargets, unsigned int aiIndex, unsigned int aiCount);

// src: PDB 1.10.155
struct TargetsUpdater
{
	BSTArray<TESQuestTarget*, BSScrapArrayAllocator>* TargetArray;  // 00
	TESQuest* pQuest;          // 08
	BGSQuestObjective* pObjective;  // 10
	bool bForceRepath;         // 18

	BSContainer::ForEachResult operator()(TESQuestTarget* apTarget);
};

// src: PC_PDB_2019 0x1405effc0
BSContainer::ForEachResult TargetsUpdater::operator()(TESQuestTarget* apTarget)
{
	BSContainer::ForEachResult eResult = BSContainer::kStop;
	TESQuestTarget* pTarget = apTarget;
	if (apTarget != nullptr && this->pObjective != nullptr)
	{
		ConditionCheckParams paramdata;
		ConditionCheckParams_ctor_TESCondition(&paramdata);
		ConditionCheckParams_InitFromForm(&paramdata, this->pQuest);
		// An active objective refreshes the target list and keeps the target when it still has entries.
		if (this->pObjective->cState == 1 &&
			(TESQuestTarget_UpdateTargetArray(pTarget, this->pQuest, &paramdata, this->bForceRepath), pTarget->TargetA.size != 0))
		{
			BSTArray<TESQuestTarget*, BSScrapArrayAllocator>* pTargets = this->TargetArray;
			if (!IsInArray_TESQuestTarget_BSScrapArrayAllocator_TESQuestTarget(pTargets, apTarget))
				BSTArray_TESQuestTarget_BSScrapArrayAllocator_Add(pTargets, apTarget);
		}
		else
		{
			BSTArray<TESQuestTarget*, BSScrapArrayAllocator>* pTargets = this->TargetArray;
			unsigned int uiIndex = 0xFFFFFFFF;
			unsigned int uiCount = pTargets->size;
			unsigned int uiPos = 0;

			// Otherwise the target leaves the list; the scan stops at the first match.
			if (uiCount != 0)
			{
				size_t uiOffset = 0;
			scan:
				if (uiIndex != 0xFFFFFFFF)
					goto remove;
				if (*(TESQuestTarget**)((char*)pTargets->pData + uiOffset) == pTarget)
					uiIndex = uiPos;
				++uiPos;
				uiOffset += sizeof(TESQuestTarget*);
				if (uiPos < uiCount)
					goto scan;
			remove:
				if (uiIndex != 0xFFFFFFFF)
					BSTArray_TESQuestTarget_BSScrapArrayAllocator_RemoveFast(pTargets, uiIndex, 1);
			}
		}
	}
	eResult = this->pObjective != nullptr ? BSContainer::kContinue : BSContainer::kStop;
	return eResult;
}
}   // namespace ns_TargetsUpdater_TESQuestTarget_BSScrapArrayAllocator_operator_call

// @f4 0x1405f00c0  shared/tesforms/character/TESQuest.cpp:6322
namespace ns_TargetsUpdater_TESQuestTarget_BSTArrayHeapAllocator_operator_call {
struct Actor;

struct MovementData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint32_t unk60;
    uint8_t unk64;

    MovementData* ConditionCheckParams_ctor_TESCondition();
    void ConditionCheckParams_InitFromForm(void* source);
};

struct Actor {
    uint32_t GetMovementState() const { return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0x30); }
    void TESQuestTarget_UpdateTargetArray(void* source, MovementData& data, uint8_t flag);
};

struct ActorList : BSTArrayHeapAllocator, BSTArrayBase {
    bool IsInArray_TESQuestTarget_BSTArrayHeapAllocator_TESQuestTarget(Actor* const& actor);
    void BSTArray_TESQuestTarget_BSTArrayHeapAllocator_Add(Actor* const& actor);
    void BSTArray_TESQuestTarget_BSTArrayHeapAllocator_RemoveFast(int index, uint32_t count);
};

struct ActorUpdater {
    ActorList* actors;
    void* source;
    uint8_t* target;
    uint8_t flag;

    bool UpdateMovement(Actor* subject, MovementData& data)
    {
        subject->TESQuestTarget_UpdateTargetArray(source, data, flag);
        return subject->GetMovementState() != 0;
    }
    int TargetsUpdater_TESQuestTarget_BSTArrayHeapAllocator_operator_call(Actor* actor);
};

// Updates the actor from the source; actors left behind are dropped from the list, active ones are added to it.
int ActorUpdater::TargetsUpdater_TESQuestTarget_BSTArrayHeapAllocator_operator_call(Actor* apTarget)
{
    Actor* subject = apTarget;
    if (subject && target) {
        MovementData paramdata;
        paramdata.ConditionCheckParams_ctor_TESCondition();
        paramdata.ConditionCheckParams_InitFromForm(source);
        if (target[0x1f] == 1 && UpdateMovement(subject, paramdata)) {
            ActorList* list = actors;
            if (!list->IsInArray_TESQuestTarget_BSTArrayHeapAllocator_TESQuestTarget(apTarget)) {
                list->BSTArray_TESQuestTarget_BSTArrayHeapAllocator_Add(apTarget);
            }
        } else {
            ActorList* list = actors;
            int index = -1;
            for (int i = 0; static_cast<uint32_t>(i) < list->size && index == -1; ++i) {
                if (static_cast<Actor**>(list->data)[i] == subject) {
                    index = i;
                }
            }
            if (index != -1) {
                list->BSTArray_TESQuestTarget_BSTArrayHeapAllocator_RemoveFast(index, 1);
            }
        }
    }
    return target != 0;
}
}   // namespace ns_TargetsUpdater_TESQuestTarget_BSTArrayHeapAllocator_operator_call

// @f4 0x1405f01c0  shared/tesforms/character/TESQuest.cpp:6773
namespace ns_ActorDialogueChecker_operator_call {

// src: modding community (handle reference count and deletion slot)
struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    enum { kRefCountMask = 0x3FF };
    long refCount;
};

// src: reasoned layout from the reference-count and process accesses
struct Actor {
    uint64_t : 64, : 64, : 64, : 64;
    BSHandleRefObject handleRefObject;

    // The intervening actor members are opaque in this partial layout.
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;

    AIProcess* currentProcess;
};

// src: modding community (intrusive ownership for reference objects)
template <class T>
struct NiPointer {
    T* pointer;

    explicit NiPointer(T* adopted) : pointer(adopted) {}
    ~NiPointer()
    {
        if (pointer) {
            BSHandleRefObject& reference = pointer->handleRefObject;
            const long count = _InterlockedExchangeAdd(&reference.refCount, -1) - 1;
            if ((count & BSHandleRefObject::kRefCountMask) == 0) {
                reference.DeleteThis();
            }
        }
    }
};

// src: reasoned layout of the process record consulted by the scene check
class TESTopicInfo;
struct DialogueItem {
    uint64_t : 64, : 64, : 64;
    const TESTopicInfo* pInfo;
    uint64_t : 64;
    const BGSScene* pQuest;
};

// src: reasoned name for the expected scene and cached check result
struct SceneActorCheck {
    const BGSScene* scene;
    uint8_t result;

    int ActorDialogueChecker_operator_call(const uint32_t* handle);
};

extern "C" bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const uint32_t* handle, Actor** actor);
extern "C" DialogueItem* AIProcess_GetGreetingInfo(AIProcess* process);

// src: reasoned identity check against the actor's current scene
int SceneActorCheck::ActorDialogueChecker_operator_call(const uint32_t* ahActor)
{
    Actor* spactor = nullptr;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ahActor, &spactor);
    const NiPointer<Actor> reference(spactor);
    Actor* const actor = reference.pointer;
    if (actor) {
        AIProcess* process = actor->currentProcess;
        DialogueItem* state;
        result = process && (state = AIProcess_GetGreetingInfo(process)) && state->pInfo
                && state->pQuest == scene
            ? 0
            : 1;
    }

    return result != 0;
}
}   // namespace ns_ActorDialogueChecker_operator_call

// @f4 0x1405f02a0  shared/tesforms/character/TESQuest.cpp:2454
namespace ns_CheckRefAgainstConditionsFunc_operator_call_TESQuest {
// A reference as this visitor reads it: flags at +0x10 and its id at +0x14.
struct TESObjectREFR {
    char unk00[0x10];    // 00
    uint32_t iFormFlags;      // 10 (bit 5: deleted)
    uint32_t iFormID;         // 14
};

// The visitor's state.
struct F02A0Visitor {
    void* unk00;                 // 00
    TESObjectREFR* current;           // 08
    char unk10[0x60];            // 10
    void* collector;             // 70
    void* stopCondition;         // 78
    void* filter;                // 80
    TESObjectREFR* awaited;           // 88
    uint32_t foundId;            // 90
    bool option1;                // 94
    bool option2;                // 95
    bool option3;                // 96
    bool option4;                // 97
    bool awaitedSeen;            // 98
};

extern TESObjectREFR* pPlayer_2;  // the player

bool TESCondition_IsTrue_ConditionCheckParams(void* filter, TESObjectREFR** ref);                                       // whether the filter accepts
bool TESQuest_CanRefBeAlias_TESObjectREFR(TESObjectREFR* ref, bool option1, bool option2, bool option3, bool option4);  // whether the ref qualifies
void* TESObjectREFR_GetHandle(TESObjectREFR* ref, void* handle);                                       // the ref's handle
void BSTArray_Add_ExtraDataObjects(void* collector, void* handle);                                      // collects a handle
bool PeriodicUpdateTimer_CheckStop(void* condition, uint32_t unk);                                      // whether to stop

inline bool F02A0Bit(uint32_t flags, int bit)
{
    return (flags >> bit) & 1;
}

// src: reasoned name (a reference visitor; the real name is not known yet).
// While waiting for a reference, only notes when it comes by. Otherwise collects every qualifying reference (not
// the player, not deleted, accepted by the filter) and stops at the first one that meets the stop condition,
// keeping its id. Returns 1 to continue, 0 to stop.
uint32_t CheckRefAgainstConditionsFunc_operator_call_TESQuest(F02A0Visitor* visitor, TESObjectREFR* apRef)
{
    uint32_t result = 1;
    if (visitor->awaited) {
        if (apRef == visitor->awaited) {
            visitor->foundId = 0;
            visitor->awaited = NULL;
            visitor->awaitedSeen = true;
        }
    } else if (apRef && apRef != pPlayer_2 && !F02A0Bit(apRef->iFormFlags, 5)) {
        visitor->current = apRef;
        if (!visitor->filter || TESCondition_IsTrue_ConditionCheckParams(visitor->filter, &visitor->current)) {
            if (TESQuest_CanRefBeAlias_TESObjectREFR(apRef, visitor->option1, visitor->option2, visitor->option3, visitor->option4)) {
                void* handle;
                BSTArray_Add_ExtraDataObjects(visitor->collector, TESObjectREFR_GetHandle(apRef, &handle));
            }
        }
        if (visitor->stopCondition && PeriodicUpdateTimer_CheckStop(visitor->stopCondition, 5)) {
            visitor->foundId = apRef->iFormID;
            result = 0;
        }
    }
    return result;
}
}   // namespace ns_CheckRefAgainstConditionsFunc_operator_call_TESQuest

// @f4 0x1405f0440  shared/tesforms/character/TESQuest.cpp:2447
namespace ns_CheckRefAgainstConditionsFunc_operator_call_BGSKeyword {
void CheckRefAgainstConditionsFunc_operator_call_TESQuest(void*, void*, void*);

void CheckRefAgainstConditionsFunc_operator_call_BGSKeyword(void* apArg1, void* apArg2, void* apRef)
{
    CheckRefAgainstConditionsFunc_operator_call_TESQuest(apArg1, apRef, apRef);
}
}   // namespace ns_CheckRefAgainstConditionsFunc_operator_call_BGSKeyword

// @f4 0x1405f0450  shared/tesforms/character/TESQuest.cpp:2786
namespace ns_CheckUnloadedRefsFunctor_operator_call {
namespace BSContainer
{
    enum ForEachResult
    {
        FOR_EACH_STOP = 0,
        FOR_EACH_CONTINUE = 1
    };
}




// src: PC_PDB_2019 (TESForm: iFormFlags at 0x10, bit 5 = deleted)
class TESForm
{
public:
    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }

    char cData00[0x10];
    uint32_t iFormFlags;   // 0x10
};

struct UniqueNPCData
{
    char cData[0x18];
};

// src: PC_PDB_2019 (BGSLocation: its unique NPCs at 0x98)
class BGSLocation : public TESForm
{
public:
    template <class Visitor>
    BSContainer::ForEachResult ForEachUniqueNPC(Visitor& arVisitor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::FOR_EACH_CONTINUE;
        const uint32_t uiCount = uiUniqueNPCCount;
        for (uint32_t i = 0; i < uiCount && eResult == BSContainer::FOR_EACH_CONTINUE; ++i)
        {
            const UniqueNPCData* const pData = pUniqueNPCs;
            eResult = arVisitor(pData[i]);
        }
        return eResult;
    }

    char cData14[0x98 - 0x14];
    UniqueNPCData* pUniqueNPCs;     // 0x98
    uint32_t uiUniqueNPCCapacity;   // 0xa0
    uint32_t uiPadA4;
    uint32_t uiUniqueNPCCount;      // 0xa8
};

class BGSRefAlias;
class TESQuest;


// src: PC_PDB_2019 (BSPrecisionTimer)
class BSPrecisionTimer
{
public:
    static __int64 GetTimer() throw();
};

// A time budget: the tick it started at and how many ticks it may run.
struct TimeBudget
{
    __int64 iStart;   // 0x00
    __int64 iLimit;   // 0x08
};

namespace
{
    struct UNLOADED_NPC_DATA;

    // The search for unloaded references: its results, and the location to resume from when it ran out of time.
    struct UnloadedRefSearch
    {
        char cData00[0xb8];
        BSTArray<UNLOADED_NPC_DATA, BSTArrayHeapAllocator> kResults;   // 0xb8
        BGSLocation* pResumeLocation;                                  // 0xd0
    };

    class FindUnloadedUniqueNPCRefsForAliasVisitor
    {
    public:
        FindUnloadedUniqueNPCRefsForAliasVisitor(BSTArray<UNLOADED_NPC_DATA, BSTArrayHeapAllocator>* apResults, BGSRefAlias* apAlias,
            BGSLocation* apLocation, const TESQuest* apQuest) throw();
        BSContainer::ForEachResult operator()(const UniqueNPCData& arData) throw();

    private:
        void* pData[4];
        NiPointer<TESObjectREFR> spRef;   // 0x20
        void* pMore[13];
    };

    // src: PC_PDB_2019 (CheckUnloadedRefsFunctor; member names are descriptive)
    struct CheckUnloadedRefsFunctor
    {
        BSContainer::ForEachResult operator()(TESForm* apForm);

        UnloadedRefSearch* pSearch;   // 0x00
        BGSRefAlias* pAlias;          // 0x08
        const TESQuest* pQuest;       // 0x10
        TimeBudget* pBudget;          // 0x18
    };

    // Collects the unloaded unique NPC references of each location; stops when the time budget runs out and
    // remembers the location to resume from.
    // src: PC_PDB_2019 0x1405f0450
    BSContainer::ForEachResult CheckUnloadedRefsFunctor::operator()(TESForm* apForm)
    {
        BSContainer::ForEachResult eResult = BSContainer::FOR_EACH_CONTINUE;
        if (pSearch->pResumeLocation)
        {
            if (pSearch->pResumeLocation == apForm)
                pSearch->pResumeLocation = 0;
        }
        else if (!apForm->IsDeleted())
        {
            BGSLocation* pLocation = static_cast<BGSLocation*>(apForm);
            FindUnloadedUniqueNPCRefsForAliasVisitor func(&pSearch->kResults, pAlias, pLocation, pQuest);
            pLocation->ForEachUniqueNPC(func);
            const TimeBudget* const pTimeBudget = pBudget;
            if (pTimeBudget && BSPrecisionTimer::GetTimer() - pTimeBudget->iStart > pTimeBudget->iLimit)
            {
                pSearch->pResumeLocation = pLocation;
                eResult = BSContainer::FOR_EACH_STOP;
            }
        }
        return eResult;
    }
}

BSContainer::ForEachResult (CheckUnloadedRefsFunctor::*const pUse)(TESForm*) = &CheckUnloadedRefsFunctor::operator();
}   // namespace ns_CheckUnloadedRefsFunctor_operator_call

// @f4 0x1405f05c0  shared/tesforms/character/TESQuest.cpp:7865
uint64_t BGSBaseAlias_QForceToAlias(uint64_t);

bool FindForceIntoFunc_operator_call(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t callResult171 = BGSBaseAlias_QForceToAlias(arg2);
        const uint32_t value221 = *reinterpret_cast<const uint32_t*>(arg1 + 0x4);
        if (!(static_cast<uint32_t>(callResult171) != value221)) {
            *reinterpret_cast<uint8_t*>(arg1) = 1;
        }
    }
    const uint8_t value321 = *reinterpret_cast<const uint8_t*>(arg1);
    return value321 == static_cast<uint8_t>(0);
}

// @f4 0x1405f0620  shared/tesforms/character/TESQuest.cpp:2359
namespace ns_FindUnloadedSpecialRefsForRefTypeVisitor_operator_call {
uint64_t TESQuest_CanRefBeAlias_SpecialRefData(uint64_t, uint32_t, uint32_t, uint32_t, uint8_t);
uint64_t BSTArray_SpecialRefData_BSTArrayHeapAllocator_Add(uint64_t, uint64_t);

uint32_t FindUnloadedSpecialRefsForRefTypeVisitor_operator_call(uint64_t arg1, uint64_t aData)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(aData);
    if (value2 != value1) {
        return BSContainer::Continue;
    }
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1b);
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1a);
    const uint8_t value5 = *reinterpret_cast<const uint8_t*>(arg1 + 0x19);
    const uint8_t value6 = *reinterpret_cast<const uint8_t*>(arg1 + 0x18);
    const uint64_t callResult1 = TESQuest_CanRefBeAlias_SpecialRefData(aData, static_cast<uint32_t>(value6), static_cast<uint32_t>(value5), static_cast<uint32_t>(value4), static_cast<uint8_t>(static_cast<uint32_t>(value3)));
    if (static_cast<uint8_t>(callResult1) == 0) {
        return BSContainer::Continue;
    }
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg1);
    BSTArray_SpecialRefData_BSTArrayHeapAllocator_Add(value8, aData);
    return BSContainer::Continue;
}
}   // namespace ns_FindUnloadedSpecialRefsForRefTypeVisitor_operator_call

// @f4 0x1405f0680  shared/tesforms/character/TESQuest.cpp:2684
namespace ns_FindUnloadedUniqueActorForAliasVisitor_operator_call {
struct FindUnloadedUniqueActorForAliasVisitor;
struct Object2;
struct Object3;
struct Object4;

struct FindUnloadedUniqueActorForAliasVisitor
{
    Object4* pOutData; // +0x0
    Object2* pAlias; // +0x8
    unsigned char bFound; // +0x10
};

struct Object2
{
    uint8_t pad0[0x1c];
    unsigned int m1c; // +0x1c
    unsigned short m20; // +0x20
    uint8_t pad22[0x6];
    void* m28; // +0x28
};

struct Object3
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

struct Object4
{
    int m0; // +0x0
    uint8_t pad4[0x14];
    void* m18; // +0x18
};

extern void* tes_2;
unsigned short TES_GetDeadCount(void*, void*);
unsigned char BGSLocation_IsRefDisabled(int);
unsigned char TESQuest_IsFormReserved(int);

int FindUnloadedUniqueActorForAliasVisitor_operator_call(FindUnloadedUniqueActorForAliasVisitor* apThis, Object3* aData)
{
    void* value;
    if (apThis->pAlias->m20 == 6)
    {
        value = apThis->pAlias->m28;
    }
    else
    {
        value = 0;
    }
    if (aData->m0 == value)
    {
        if ((((uint8_t)(apThis->pAlias->m1c >> 4) & 1)) != 0 || (TES_GetDeadCount(tes_2, aData->m0)) == 0)
        {
            if ((((uint8_t)(apThis->pAlias->m1c >> 7) & 1)) != 0 || BGSLocation_IsRefDisabled(aData->m8) == 0)
            {
                if ((((uint8_t)(apThis->pAlias->m1c >> 9) & 1)) != 0 || TESQuest_IsFormReserved(aData->m8) == 0)
                {
                    apThis->pOutData->m0 = aData->m8;
                    apThis->pOutData->m18 = aData->m10;
                }
            }
        }
        apThis->bFound = 1;
    }
    return (apThis->bFound == 0);
}
}   // namespace ns_FindUnloadedUniqueActorForAliasVisitor_operator_call

// @f4 0x1405f0740  shared/tesforms/character/TESQuest.cpp:2296
namespace ns_FindUnloadedUniqueNPCRefsForAliasVisitor_operator_call {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Adds a copy of the item at the end; returns its index (-1 when the array could not grow).
    uint32_t Add(const T& arItem)
    {
        BSTArrayAllocatorFunctor<Allocator> kAllocator(this);
        const uint32_t uiIndex = BSTArrayBase::AddUninitialized(kAllocator, Allocator::capacity, sizeof(T));
        if (uiIndex != 0xffffffff)
            new (static_cast<T*>(Allocator::data) + uiIndex) T(arItem);
        return uiIndex;
    }
};

class BGSLocation;

// src: PC_PDB_2019 (TESBoundObject, TESActorBase, TESNPC)
class TESBoundObject : public TESForm
{
};

class TESActorBase : public TESBoundObject
{
};

class TESNPC : public TESActorBase
{
};

// src: PC_PDB_2019 (TESObjectREFR: the virtual functions up to SetObjectReference)
class TESObjectREFR : public TESForm
{
public:
    virtual void unresolved_vfunc_74();   // slot 74 (+0x250)
    virtual void unresolved_vfunc_75();   // slot 75 (+0x258)
    virtual void unresolved_vfunc_76();   // slot 76 (+0x260)
    virtual void unresolved_vfunc_77();   // slot 77 (+0x268)
    virtual void unresolved_vfunc_78();   // slot 78 (+0x270)
    virtual void SetEditorLocation(BGSLocation* apLocation);   // slot 79 (+0x278), named from its body
    virtual void unresolved_vfunc_80();   // slot 80 (+0x280)
    virtual void unresolved_vfunc_81();   // slot 81 (+0x288)
    virtual void unresolved_vfunc_82();   // slot 82 (+0x290)
    virtual void unresolved_vfunc_83();   // slot 83 (+0x298)
    virtual void unresolved_vfunc_84();   // slot 84 (+0x2a0)
    virtual void unresolved_vfunc_85();   // slot 85 (+0x2a8)
    virtual void unresolved_vfunc_86();   // slot 86 (+0x2b0)
    virtual void unresolved_vfunc_87();   // slot 87 (+0x2b8)
    virtual void unresolved_vfunc_88();   // slot 88 (+0x2c0)
    virtual void unresolved_vfunc_89();   // slot 89 (+0x2c8)
    virtual void unresolved_vfunc_90();   // slot 90 (+0x2d0)
    virtual void unresolved_vfunc_91();   // slot 91 (+0x2d8)
    virtual void unresolved_vfunc_92();   // slot 92 (+0x2e0)
    virtual void unresolved_vfunc_93();   // slot 93 (+0x2e8)
    virtual void unresolved_vfunc_94();   // slot 94 (+0x2f0)
    virtual void unresolved_vfunc_95();   // slot 95 (+0x2f8)
    virtual void unresolved_vfunc_96();   // slot 96 (+0x300)
    virtual void unresolved_vfunc_97();   // slot 97 (+0x308)
    virtual void unresolved_vfunc_98();   // slot 98 (+0x310)
    virtual void unresolved_vfunc_99();   // slot 99 (+0x318)
    virtual void unresolved_vfunc_100();   // slot 100 (+0x320)
    virtual void unresolved_vfunc_101();   // slot 101 (+0x328)
    virtual void unresolved_vfunc_102();   // slot 102 (+0x330)
    virtual void unresolved_vfunc_103();   // slot 103 (+0x338)
    virtual void unresolved_vfunc_104();   // slot 104 (+0x340)
    virtual void unresolved_vfunc_105();   // slot 105 (+0x348)
    virtual void unresolved_vfunc_106();   // slot 106 (+0x350)
    virtual void unresolved_vfunc_107();   // slot 107 (+0x358)
    virtual void unresolved_vfunc_108();   // slot 108 (+0x360)
    virtual void unresolved_vfunc_109();   // slot 109 (+0x368)
    virtual void unresolved_vfunc_110();   // slot 110 (+0x370)
    virtual void unresolved_vfunc_111();   // slot 111 (+0x378)
    virtual void unresolved_vfunc_112();   // slot 112 (+0x380)
    virtual void unresolved_vfunc_113();   // slot 113 (+0x388)
    virtual void unresolved_vfunc_114();   // slot 114 (+0x390)
    virtual void unresolved_vfunc_115();   // slot 115 (+0x398)
    virtual void unresolved_vfunc_116();   // slot 116 (+0x3a0)
    virtual void unresolved_vfunc_117();   // slot 117 (+0x3a8)
    virtual void unresolved_vfunc_118();   // slot 118 (+0x3b0)
    virtual void unresolved_vfunc_119();   // slot 119 (+0x3b8)
    virtual void unresolved_vfunc_120();   // slot 120 (+0x3c0)
    virtual void unresolved_vfunc_121();   // slot 121 (+0x3c8)
    virtual void unresolved_vfunc_122();   // slot 122 (+0x3d0)
    virtual void unresolved_vfunc_123();   // slot 123 (+0x3d8)
    virtual void unresolved_vfunc_124();   // slot 124 (+0x3e0)
    virtual void unresolved_vfunc_125();   // slot 125 (+0x3e8)
    virtual void unresolved_vfunc_126();   // slot 126 (+0x3f0)
    virtual void unresolved_vfunc_127();   // slot 127 (+0x3f8)
    virtual void unresolved_vfunc_128();   // slot 128 (+0x400)
    virtual void unresolved_vfunc_129();   // slot 129 (+0x408)
    virtual void unresolved_vfunc_130();   // slot 130 (+0x410)
    virtual void unresolved_vfunc_131();   // slot 131 (+0x418)
    virtual void unresolved_vfunc_132();   // slot 132 (+0x420)
    virtual void unresolved_vfunc_133();   // slot 133 (+0x428)
    virtual void unresolved_vfunc_134();   // slot 134 (+0x430)
    virtual void unresolved_vfunc_135();   // slot 135 (+0x438)
    virtual void unresolved_vfunc_136();   // slot 136 (+0x440)
    virtual void unresolved_vfunc_137();   // slot 137 (+0x448)
    virtual void unresolved_vfunc_138();   // slot 138 (+0x450)
    virtual void unresolved_vfunc_139();   // slot 139 (+0x458)
    virtual void unresolved_vfunc_140();   // slot 140 (+0x460)
    virtual void unresolved_vfunc_141();   // slot 141 (+0x468)
    virtual void unresolved_vfunc_142();   // slot 142 (+0x470)
    virtual void unresolved_vfunc_143();   // slot 143 (+0x478)
    virtual void unresolved_vfunc_144();   // slot 144 (+0x480)
    virtual void unresolved_vfunc_145();   // slot 145 (+0x488)
    virtual void unresolved_vfunc_146();   // slot 146 (+0x490)
    virtual void unresolved_vfunc_147();   // slot 147 (+0x498)
    virtual void unresolved_vfunc_148();   // slot 148 (+0x4a0)
    virtual void unresolved_vfunc_149();   // slot 149 (+0x4a8)
    virtual void unresolved_vfunc_150();   // slot 150 (+0x4b0)
    virtual void unresolved_vfunc_151();   // slot 151 (+0x4b8)
    virtual void unresolved_vfunc_152();   // slot 152 (+0x4c0)
    virtual void unresolved_vfunc_153();   // slot 153 (+0x4c8)
    virtual void unresolved_vfunc_154();   // slot 154 (+0x4d0)
    virtual void unresolved_vfunc_155();   // slot 155 (+0x4d8)
    virtual void unresolved_vfunc_156();   // slot 156 (+0x4e0)
    virtual void unresolved_vfunc_157();   // slot 157 (+0x4e8)
    virtual void unresolved_vfunc_158();   // slot 158 (+0x4f0)
    virtual void unresolved_vfunc_159();   // slot 159 (+0x4f8)
    virtual void unresolved_vfunc_160();   // slot 160 (+0x500)
    virtual void unresolved_vfunc_161();   // slot 161 (+0x508)
    virtual void unresolved_vfunc_162();   // slot 162 (+0x510)
    virtual void unresolved_vfunc_163();   // slot 163 (+0x518)
    virtual void unresolved_vfunc_164();   // slot 164 (+0x520)
    virtual void unresolved_vfunc_165();   // slot 165 (+0x528)
    virtual void unresolved_vfunc_166();   // slot 166 (+0x530)
    virtual void unresolved_vfunc_167();   // slot 167 (+0x538)
    virtual void unresolved_vfunc_168();   // slot 168 (+0x540)
    virtual void unresolved_vfunc_169();   // slot 169 (+0x548)
    virtual void SetObjectReference(TESBoundObject* apObject);   // slot 170 (+0x550)
};

// src: PC_PDB_2019 (BGSLocation)
class BGSLocation
{
public:
    static bool IsRefDisabled(unsigned int auiRefID);
};

// src: PC_PDB_2019 (TESQuest)
class TESQuest
{
public:
    static bool IsFormReserved(unsigned int auiFormID);
};

// src: PC_PDB_2019 (TES)
class TES
{
public:
    unsigned short GetDeadCount(TESActorBase* apActorBase);
};

extern TES* tes_2;   // the world

// src: PC_PDB_2019 (Script)
class Script
{
public:
    static void ClearCachedValues();
};



// src: PC_PDB_2019 (BGSRefAlias: the alias flags at 0x1c, the conditions at 0x40)
class BGSRefAlias
{
public:
    enum Flags
    {
        ALLOW_DEAD = 4,       // bit 0x10
        ALLOW_DISABLED = 7,   // bit 0x80
        ALLOW_RESERVED = 9,   // bit 0x200
    };

    bool GetFlag(Flags aeFlag) const { return (uiFlags >> aeFlag) & 1; }

    char cData00[0x1c];
    unsigned int uiFlags;          // 0x1c
    char cData20[0x40 - 0x20];
    TESCondition* pConditions;     // 0x40
};

// src: PC_PDB_2019 (UniqueNPCData: a unique actor's base, its reference and its editor location)
struct UniqueNPCData
{
    TESNPC* pNPC;              // 0x00
    unsigned int iRefID;       // 0x08
    BGSLocation* pEditorLoc;   // 0x10
};

namespace
{
    // src: PC_PDB_2019 (UNLOADED_NPC_DATA, 32 bytes)
    struct UNLOADED_NPC_DATA
    {
        unsigned int uiRefID;      // 0x00
        TESNPC* pNPC;              // 0x08
        void* pContext;            // 0x10 the visitor's context, copied as is
        BGSLocation* pLocation;    // 0x18
    };

    // Collects the unloaded unique actors that can fill an alias.
    // src: PC_PDB_2019 (FindUnloadedUniqueNPCRefsForAliasVisitor)
    class FindUnloadedUniqueNPCRefsForAliasVisitor
    {
    public:
        BSContainer::ForEachResult operator()(const UniqueNPCData& aData);

        BSTArray<UNLOADED_NPC_DATA>* pResults;   // 0x00
        BGSRefAlias* pAlias;                     // 0x08
        char cData10[8];
        void* pContext;                          // 0x18
        TESObjectREFR* pTestRef;                 // 0x20 stands in for the reference while the conditions are checked
        ConditionCheckParams kParams;            // 0x28
    };
}

// Adds the actor when the alias allows it (dead, disabled, reserved) and its conditions pass with the actor in place.
// src: PC_PDB_2019 0x1405f0740
BSContainer::ForEachResult FindUnloadedUniqueNPCRefsForAliasVisitor::operator()(const UniqueNPCData& aData)
{
    if (aData.pNPC
        && (pAlias->GetFlag(BGSRefAlias::ALLOW_DEAD) || !tes_2->GetDeadCount(aData.pNPC))
        && (pAlias->GetFlag(BGSRefAlias::ALLOW_DISABLED) || !BGSLocation::IsRefDisabled(aData.iRefID))
        && (pAlias->GetFlag(BGSRefAlias::ALLOW_RESERVED) || !TESQuest::IsFormReserved(aData.iRefID)))
    {
        pTestRef->SetObjectReference(aData.pNPC);
        pTestRef->SetFormID(aData.iRefID, true);
        pTestRef->SetEditorLocation(aData.pEditorLoc);
        Script::ClearCachedValues();
        if (!pAlias->pConditions || pAlias->pConditions->IsTrue(kParams))
        {
            UNLOADED_NPC_DATA data;
            data.uiRefID = aData.iRefID;
            data.pNPC = aData.pNPC;
            data.pContext = pContext;
            data.pLocation = aData.pEditorLoc;
            pResults->Add(data);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_FindUnloadedUniqueNPCRefsForAliasVisitor_operator_call

// @f4 0x1405f0ac0  shared/tesforms/character/TESQuest.cpp:2758
namespace ns_LocationUnloadedUniqueActorFunctor_operator_call {
enum VisitResult
{
    Stop,
    Continue
};

struct Entry
{
    void* owner;
    uint32_t id;
    void* value;
};

struct EntryArray
{
    Entry* entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;

    const Entry* GetEntry(uint32_t index) const
    {
        const Entry* entry = entries;
        return entry + index;
    }
};

struct Container
{
    uint8_t state[0x98];
    EntryArray contents;
};

struct FormAction;
struct EntryVisitor
{
    void* result;
    FormAction* action;
    bool found;
};

VisitResult FindUnloadedUniqueActorForAliasVisitor_operator_call(EntryVisitor* visitor, const Entry* entry);

struct ContainerVisitor
{
    EntryVisitor* visitor;
    const Container* foundContainer;

    VisitResult LocationUnloadedUniqueActorFunctor_operator_call(const Container* container);
};

VisitResult ContainerVisitor::LocationUnloadedUniqueActorFunctor_operator_call(const Container* apForm)
{
    const uint32_t count = apForm->contents.count;
    EntryVisitor* entryVisitor = visitor;
    VisitResult result = Continue;
    for (uint32_t index = 0; index < count && result == Continue; ++index)
        result = FindUnloadedUniqueActorForAliasVisitor_operator_call(entryVisitor, apForm->contents.GetEntry(index));

    if (visitor->found)
    {
        foundContainer = apForm;
        return Stop;
    }
    return Continue;
}
}   // namespace ns_LocationUnloadedUniqueActorFunctor_operator_call

// @f4 0x1405f0b80  shared/tesforms/character/TESQuest.cpp:7884
extern "C" void BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_ForEach_FindForceIntoFunc(void* self, void* out);

struct Cls {
    uint8_t unk00[0x18];
    uint32_t f18;
    uint32_t f1c;
};

extern "C" uint32_t SetForcedIntoFunc_operator_call(void** self, Cls* obj)
{
    uint8_t* base = static_cast<uint8_t*>(*self);
    struct {
        uint8_t flag;
        uint32_t value;
    } out;
    out.flag = 0;
    out.value = obj->f18;
    BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_ForEach_FindForceIntoFunc(base + 0x70, &out);
    if (out.flag != 0) {
        obj->f1c |= 0x800;
    } else {
        obj->f1c &= 0xFFFFF7FF;
    }
    return 1;
}

// @f4 0x1405f0bd0  shared/tesforms/character/TESQuest.cpp:440
namespace ns_TextDataClearFunc_operator_call {
// src: PC_PDB_2019 0x1405f0bd0
class ExtraDataList;
struct BGSBaseAlias;
struct TESQuest;
struct SmartPtr;

struct Validated { void* unk00; };

struct Entry {
    uint32_t flags;
    uint32_t unk04;
    union {
        const uint32_t* indirect;
        uint32_t inlineValue;
    };
    uint32_t count;
    uint32_t unk14;
};


struct TESQuest {
    uint8_t pad0[0xb8];
    Entry* entries;
    uint8_t padc0[0x10];
    BSReadWriteLock state;
private:
    uint32_t GetAliasIndex(uint32_t id) const;
    friend struct TextDataClearFunc;
};

struct AliasVtable {
    void* unk00;
    void* unk08;
    void* unk10;
    Validated* (*unk18)(BGSBaseAlias* alias);
};

struct BGSBaseAlias {
    AliasVtable* vtable;
    uint64_t AliasName_pData;
    TESQuest* pOwningQuest;
    uint32_t uiAliasID;
    uint32_t uiFlags;
    uint16_t eFillType;
};

struct RefCounted {
    void** vtable;
    volatile long refCount;
};

struct FoundObject {
    uint8_t pad0[0x20];
    RefCounted counter;
    uint8_t pad30[0xd0];
    ExtraDataList* extraDataList;
};

struct SmartPtr { FoundObject* ptr; };

extern void* BGSRefAlias_Type;
extern void* BGSRefAlias_CollType;
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern uint32_t hPlayer_2;

void* BGSRefAlias_QDisplayName(BGSBaseAlias* alias);
bool ResolveHandle(const uint32_t* handle, SmartPtr& out);
BSExtraData* GetTextDisplayDataExtraData(const ExtraDataList* list);
void AssignStaticFixedString(void* data);

struct TextDataClearFunc {
    int operator()(BGSBaseAlias* apAlias);
};

int TextDataClearFunc::operator()(BGSBaseAlias* apAlias)
{
    if (apAlias == 0)
        return 1;

    Validated* validated = apAlias->vtable->unk18(apAlias);
    if (validated->unk00 != BGSRefAlias_Type) {
        validated = apAlias->vtable->unk18(apAlias);
        if (validated->unk00 != BGSRefAlias_CollType)
            return 1;
    }

    unsigned int shifted = apAlias->uiFlags >> 14;
    bool skipCheck = (shifted & 1u) != 0;
    if (!skipCheck && BGSRefAlias_QDisplayName(apAlias) == 0)
        return 1;

    uint32_t aliasID = apAlias->uiAliasID;
    TESQuest* quest = apAlias->pOwningQuest;
    BSReadWriteLock* lock = &quest->state;

    lock->LockForRead();

    uint32_t handle = BSUntypedPointerHandle_21_5_hNull;
    if (aliasID == 0xfffffffeu) {
        handle = hPlayer_2;
    } else {
        uint32_t index = quest->GetAliasIndex(aliasID);
        if (index != 0xffffffffu) {
            const Entry& entry = quest->entries[index];
            const uint32_t* valuePtr = (entry.count > 0)
                ? ((entry.flags & 0x80000000u) ? &entry.inlineValue : entry.indirect)
                : &BSUntypedPointerHandle_21_5_hNull;
            handle = *valuePtr;
        }
    }

    if (lock != 0)
        lock->UnlockRead();

    SmartPtr spref = { 0 };
    ResolveHandle(&handle, spref);
    FoundObject* found = spref.ptr;
    if (found == 0)
        return 1;

    BSExtraData* textData = GetTextDisplayDataExtraData(found->extraDataList);
    if (textData != 0)
        AssignStaticFixedString(textData);

    RefCounted* counter = &found->counter;
    long remaining = _InterlockedExchangeAdd(&counter->refCount, -1) - 1;
    if ((remaining & 0x3ff) == 0)
        ((void (*)(void*))counter->vtable[1])(counter);

    return 1;
}
}   // namespace ns_TextDataClearFunc_operator_call

// @f4 0x1405f0d30
namespace ns_BSTArray_TESGlobal_BSTArrayHeapAllocator_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_TESGlobal_BSTArrayHeapAllocator_scalar_deleting_dtor(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTArray_TESGlobal_BSTArrayHeapAllocator_scalar_deleting_dtor

// @f4 0x1405f0db0
namespace ns_BSTArray_TESTopic_BSTArrayHeapAllocator_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_TESTopic_BSTArrayHeapAllocator_scalar_deleting_dtor(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTArray_TESTopic_BSTArrayHeapAllocator_scalar_deleting_dtor

// @f4 0x1405f0e30
namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_4 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTArrayBase_IAllocatorFunctor_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_4(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTArrayBase_IAllocatorFunctor_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_4

// @f4 0x1405f0e80
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSDialogueBranch {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSDialogueBranch(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSDialogueBranch

// @f4 0x1405f0ed0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESQuest_TESFile {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* object, bool aligned);

struct PooledObject
{
    void* vtable;
    uint64_t unk08;
    void* data;
};

// Clears the data pointer and releases the object's memory when the delete flag is set.
PooledObject* BSTScatterTableEntry_scalar_deleting_dtor_TESQuest_TESFile(PooledObject* object, unsigned int flags)
{
    object->data = 0;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESQuest_TESFile

// @f4 0x1405f0f20
namespace ns_BSTSmallArray_scalar_deleting_dtor {
// src: PC_PDB_2019 0x1405f0f20
// BSTSmallArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,1>::`scalar deleting destructor'
// Shared/TESForms/Character/TESQuest.cpp

extern "C" {
    extern char MemoryManager_Instance_cbuffer[];        // cbuffer
    extern unsigned int MemoryManager_Instance_uiinitFence;  // uiinitFence
    void MemoryManager_UpdateInitState(char*, unsigned int*);   // MemoryManager::UpdateInitState
    void BSTArrayBase_dtor(void*);                  // BSTArrayBase::~BSTArrayBase
}

class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();
};

// The allocator subobject of BSTSmallArray<T,1>: a capacity word whose top bit
// says the elements live in the inline buffer, then the storage itself.
class SmallAllocator
{
public:
    unsigned int m_uiCapacity;
    union {
        void* m_pHeap;
        char  m_pInline[8];
    };

    __forceinline void* Data() const
    {
        return (m_uiCapacity & 0x80000000u) ? (void*)m_pInline : m_pHeap;
    }
};

// The array object: the allocator sits at offset 0 and the element count follows it.
class SmallArrayOfHandle : public SmallAllocator
{
public:
    unsigned int m_uiSize;
};

extern "C" void* BSTSmallArray_scalar_deleting_dtor(SmallArrayOfHandle* pArray, unsigned int uiFlags)
{
    if (pArray->Data() != 0) {
        ((BSTSmallArrayHeapAllocatorCore*)pArray)->Deallocate();
        pArray->m_uiSize = 0;
    }
    BSTArrayBase_dtor(&pArray->m_uiSize);

    if (uiFlags & 1) {
        MemoryManager* pManager = (MemoryManager*)MemoryManager_Instance_cbuffer;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        pManager->Deallocate(pArray, false);
    }
    return pArray;
}
}   // namespace ns_BSTSmallArray_scalar_deleting_dtor

// @f4 0x1405f0fa0
namespace ns_ConcreteFormFactory_TESQuest_80_scalar_deleting_dtor {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const ConcreteFormFactory_TESQuest_80_vftable[];
void IFormFactory_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteFormFactoryOfTESQuest; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteFormFactoryOfTESQuest(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = ConcreteFormFactory_TESQuest_80_vftable;
    IFormFactory_UnregisterFormFactory(80);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_TESQuest_80_scalar_deleting_dtor

// @f4 0x1405f1010
namespace ns_ConcreteObjectFormFactory_TESQuest_80_46_5_scalar_deleting_dtor {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const ConcreteFormFactory_TESQuest_80_vftable[];
void IFormFactory_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfTESQuest; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfTESQuest(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = ConcreteFormFactory_TESQuest_80_vftable;
    IFormFactory_UnregisterFormFactory(80);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_TESQuest_80_46_5_scalar_deleting_dtor

// @f4 0x1405f1080
namespace ns_BGSLocationReferenceIDArray_scalar_deleting_dtor {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// Stand-ins for destructors that have no shared declaration yet.
class BSTArrayHeapAllocator_dtor_ : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_dtor_() throw();
};

struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};

template <class T>
class LocalBSTArray : public BSTArrayHeapAllocator_dtor_, public BSTArrayBase_dtor_
{
public:
    ~LocalBSTArray() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class Holder
{
public:
    void* BGSLocationReferenceIDArray_scalar_deleting_dtor(uint32_t flags);

    static void operator delete(void* memory) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }

    void* unknown00;                    // 0x00
    LocalBSTArray<void*> items;    // 0x08
};

void* Holder::BGSLocationReferenceIDArray_scalar_deleting_dtor(uint32_t flags)
{
    this->Holder::~Holder();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BGSLocationReferenceIDArray_scalar_deleting_dtor

// @f4 0x1405f1110
namespace ns_BGSQuestInstanceText_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSQuestInstanceText_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSQuestInstanceText_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSQuestInstanceText_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSQuestInstanceText_scalar_deleting_dtor

// @f4 0x1405f1170
namespace ns_BGSQuestObjective_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSQuestObjective_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSQuestObjective_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSQuestObjective_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSQuestObjective_scalar_deleting_dtor

// @f4 0x1405f11d0
namespace ns_CheckRefAgainstConditionsFunc_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char TESObjectREFRDef_ILinkedReferenceFunctor_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* CheckRefAgainstConditionsFunc_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &TESObjectREFRDef_ILinkedReferenceFunctor_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CheckRefAgainstConditionsFunc_scalar_deleting_dtor

// @f4 0x1405f1220
namespace ns_BSTScrapSet_Entry_scalar_deleting_dtor_TESQuest {
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: reasoned name (scalar deleting destructor of a pooled object with an empty destructor)
void* PooledObject_DeletingDestructor(void* object, unsigned int flags)
{
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTScrapSet_Entry_scalar_deleting_dtor_TESQuest

// @f4 0x1405f1270
namespace ns_QueuedPromoteQuestTask_scalar_deleting_dtor {
void BSTArray_BGSLocationReferenceIDArray_BSTArrayHeapAllocator_dtor(void* subobject);
void QueuedPromoteReferencesTask_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI QueuedPromoteQuestTask; REASONED; destroys the object and conditionally releases its storage.
void* DeleteQueuedPromoteQuestTask(void* object, uint32_t flags) {
    BSTArray_BGSLocationReferenceIDArray_BSTArrayHeapAllocator_dtor(static_cast<unsigned char*>(object) + 0x80);
    QueuedPromoteReferencesTask_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_QueuedPromoteQuestTask_scalar_deleting_dtor

// @f4 0x1405f12e0
namespace ns_SharedConditionCache_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void SharedConditionCache_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* SharedConditionCache_scalar_deleting_dtor(void* object, uint32_t flags)
{
    SharedConditionCache_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_SharedConditionCache_scalar_deleting_dtor

// @f4 0x1405f1340
namespace ns_TESQuest_scalar_deleting_dtor {
// The engine's heap.  src: modding community (MemoryManager)
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t      MemoryManager_Instance_uiinitFence; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: RTTI
class TESQuest
{
public:
    void* TESQuest_scalar_deleting_dtor(uint32_t flags);
};

void TESQuest_dtor(TESQuest* object); // the destructor proper

// The deleting destructor (vtable slot 0), written out by hand.
void* TESQuest::TESQuest_scalar_deleting_dtor(uint32_t flags)
{
    TESQuest_dtor(this);
    if (flags & 1)
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), this, false);
    return this;
}
}   // namespace ns_TESQuest_scalar_deleting_dtor

// @f4 0x1405f13a0
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESQuestStage_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESQuestStage_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESQuestStage_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}

// @f4 0x1405f1410  bscore/BSTArray.inl:584
namespace ns_BSTArray_SharedConditionCache_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_SharedConditionCache_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_SharedConditionCache_BSTArrayHeapAllocator_Add

// @f4 0x1405f1470  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_QuestStatus_Event_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_QuestStatus_Event_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_BSTEventSink_QuestStatus_Event_BSTArrayHeapAllocator_Add

// @f4 0x1405f14d0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_TESQuestEvent_Event_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_TESQuestEvent_Event_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_BSTEventSink_TESQuestEvent_Event_BSTArrayHeapAllocator_Add

// @f4 0x1405f1530  bscore/BSTArray.inl:584
namespace ns_BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_Add

// @f4 0x1405f1590  bscore/BSTArray.inl:584
namespace ns_BSTArray_BGSLocation_BSScrapArrayAllocator_Add_TESQuest {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_BGSLocation_BSScrapArrayAllocator_Add_TESQuest(ScrapPointerArray* array, void* const& aValue)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(aValue));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BGSLocation_BSScrapArrayAllocator_Add_TESQuest

// @f4 0x1405f15f0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BGSQuestInstanceText_BSTArrayHeapAllocator_Add {
// BGSQuestInstanceText  // src: PDB 1.10.155
struct BGSQuestInstanceText;

// BSTArray<BGSQuestInstanceText *,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct QuestTextArray
{
    BGSQuestInstanceText** pBuffer; // +0x00
    uint32_t iAllocSize;            // +0x08
    uint32_t pad;                   // +0x0c
    BSTArrayBase base;              // +0x10
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct HeapAllocatorFunctor
{
    const void* vftable;
    QuestTextArray* owner;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>::`vftable'  // src: PDB 1.10.155
extern const unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

// BSTArrayBase::AddUninitialized  // src: PDB 1.10.155
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, HeapAllocatorFunctor* functor, uint32_t allocSize, uint32_t itemSize);

// BSTArray<BGSQuestInstanceText *,BSTArrayHeapAllocator>::Add  // src: PDB 1.10.155
uint32_t BSTArray_BGSQuestInstanceText_BSTArrayHeapAllocator_Add(QuestTextArray* array, BGSQuestInstanceText** aValue)
{
    HeapAllocatorFunctor functor;
    functor.vftable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.owner = array;
    uint32_t index = BSTArrayBase_AddUninitialized(&array->base, &functor, array->iAllocSize, 8u);
    if (index != 0xFFFFFFFFu)
    {
        BGSQuestInstanceText** dest = &array->pBuffer[index];
        if (dest != nullptr)
            *dest = *aValue;
    }
    return index;
}
}   // namespace ns_BSTArray_BGSQuestInstanceText_BSTArrayHeapAllocator_Add

// @f4 0x1405f1650  bscore/BSTArray.inl:584
namespace ns_BSTArray_BGSScene_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BGSScene_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_BGSScene_BSTArrayHeapAllocator_Add

// @f4 0x1405f16b0  bscore/BSTArray.inl:602
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t BSTArray_TESGlobal_BSTArrayHeapAllocator_Add(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}

// @f4 0x1405f1710  bscore/BSTArray.inl:584
namespace ns_BSTArray_TESQuest_BSScrapArrayAllocator_Add {
// A scrap-heap array of pointers, laid out as the engine's dynamic array.
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t BSTArray_TESQuest_BSScrapArrayAllocator_Add(void* const& item);
};

// Appends the item and returns its index, or -1 when the array could not grow.
uint32_t ScrapPointerArray::BSTArray_TESQuest_BSScrapArrayAllocator_Add(void* const& aValue)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, capacity, sizeof(void*));
    if (index != 0xFFFFFFFF) {
        new (&static_cast<void**>(data)[index]) void*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_TESQuest_BSScrapArrayAllocator_Add

// @f4 0x1405f1770  bscore/BSTArray.inl:584
namespace ns_BSTArray_TESQuestStage_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_TESQuestStage_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_TESQuestStage_BSTArrayHeapAllocator_Add

// @f4 0x1405f17d0  bscore/BSTArray.inl:584
namespace ns_BSTArray_TESTopic_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_TESTopic_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_TESTopic_BSTArrayHeapAllocator_Add

// @f4 0x1405f1830  bscore/BSTArray.inl:584
namespace ns_BSTArray_BGSLocationReferenceIDArray_BSTArrayHeapAllocator_Add {
extern uint8_t BSTArrayBase_IAllocatorFunctor_vftable;
extern uint8_t BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
uint8_t BSTArray_unsigned_int_BSTArrayHeapAllocator_ctor_BGSCombinedCellGeometryDB(uint8_t *, uint8_t *);
uint32_t BSTArrayBase_AddUninitialized(uint8_t *, uint8_t *, uint32_t, uint32_t);

uint32_t BSTArray_BGSLocationReferenceIDArray_BSTArrayHeapAllocator_Add(uint8_t *self, uint8_t *aValue)
{
    uint32_t addUninitialized;
    uint64_t *v2;
    struct { uint8_t **f0; uint8_t *f1; } m_s18;

    m_s18.f0 = (uint8_t **)(&BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable);
    m_s18.f1 = self;
    addUninitialized = BSTArrayBase_AddUninitialized((uint8_t *)(self + 0x10),(uint8_t *)&m_s18.f0, *(uint32_t *)(self + 8),0x20);
    m_s18.f0 = (uint8_t **)(&BSTArrayBase_IAllocatorFunctor_vftable);
    if ((addUninitialized != 0xffffffff) && (v2 = (uint64_t *)((uint64_t)addUninitialized * 0x20 + *(int64_t *)self), v2 != (uint64_t *)0x0)) {
        *v2 = *(uint64_t *)aValue;
        BSTArray_unsigned_int_BSTArrayHeapAllocator_ctor_BGSCombinedCellGeometryDB((uint8_t *)(v2 + 1),(uint8_t *)(aValue + 8));
    }
    return addUninitialized;
}
}   // namespace ns_BSTArray_BGSLocationReferenceIDArray_BSTArrayHeapAllocator_Add

// @f4 0x1405f18c0  bscore/BSTArray.inl:584
namespace ns_BSTArray_UNLOADED_NPC_DATA_BSTArrayHeapAllocator_Add {
// `anonymous_namespace'::UNLOADED_NPC_DATA
struct UNLOADED_NPC_DATA {
    uint64_t value0;
    uint64_t pNPC;
    uint64_t pLocation;
    uint64_t pEditorLoc;
};

// BSTArray<`anonymous_namespace'::UNLOADED_NPC_DATA, BSTArrayHeapAllocator>
struct Anonymous_namespace_UNLOADED_NPC_DATAArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const UNLOADED_NPC_DATA& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t Anonymous_namespace_UNLOADED_NPC_DATAArray::Add(const UNLOADED_NPC_DATA& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(UNLOADED_NPC_DATA));
    if (index != (uint32_t)-1) {
        new (&static_cast<UNLOADED_NPC_DATA*>(data)[index]) UNLOADED_NPC_DATA(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_UNLOADED_NPC_DATA_BSTArrayHeapAllocator_Add

// @f4 0x1405f1940  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSPointerHandle_4 {
// The block of a BSTSmallArray: N bytes stored inline while the top bit of capacity is set.  src: RTTI
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return (capacity & 0x80000000) ? static_cast<void*>(local) : heap; }

    uint32_t capacity;  // 00
    uint32_t pad04;
    union {
        void* heap;     // 08
        char local[N];
    };
};

// A BSTSmallArray of 4-byte items.
struct SmallArray {
    BSTSmallArrayHeapAllocator<4> allocator;  // 00
    BSTArrayBase base;                        // 10

    uint32_t BSTArray_Add_BSPointerHandle_4(const uint32_t& item);
};

// BSTSmallArray<T>::push_back: append a copy of `item`; returns its index, or -1 when the array could not grow.
uint32_t SmallArray::BSTArray_Add_BSPointerHandle_4(const uint32_t& aValue)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<4> > functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, allocator.capacity & 0x7fffffff, sizeof(uint32_t));
    if (index != 0xffffffff)
    {
        new (static_cast<uint32_t*>(allocator.GetData()) + index) uint32_t(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSPointerHandle_4

// @f4 0x1405f19c0  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_BGSQuestObjective_BSTObjectArenaScrapAlloc_32_Add {
void** BSTObjectArena_BGSQuestObjective_BSTObjectArenaScrapAlloc_32_Reserve(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_BGSQuestObjective_BSTObjectArenaScrapAlloc_32_Add(PointerBlockPool* pool, void* const* arElem)
{
    void** slot = BSTObjectArena_BGSQuestObjective_BSTObjectArenaScrapAlloc_32_Reserve(pool);
    if (slot)
        *slot = *arElem;
    return pool->count - 1;
}
}   // namespace ns_BSTObjectArena_BGSQuestObjective_BSTObjectArenaScrapAlloc_32_Add

// @f4 0x1405f19f0  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_BGSRefAlias_BSTObjectArenaScrapAlloc_128_Add {
void** BSTObjectArena_BGSRefAlias_BSTObjectArenaScrapAlloc_128_Reserve(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_BGSRefAlias_BSTObjectArenaScrapAlloc_128_Add(PointerBlockPool* pool, void* const* arElem)
{
    void** slot = BSTObjectArena_BGSRefAlias_BSTObjectArenaScrapAlloc_128_Reserve(pool);
    if (slot)
        *slot = *arElem;
    return pool->count - 1;
}
}   // namespace ns_BSTObjectArena_BGSRefAlias_BSTObjectArenaScrapAlloc_128_Add

// @f4 0x1405f1a20  shared/tesforms/character/TESQuest.cpp:623
namespace ns_TESQuest_AddAliasedRefAt {
struct TESQuest;

struct TESQuest
{
	char pad00[0xb8];
	unsigned __int64 hAliasedHandlesA_pBuffer;
	char padc0[0x1f0];
	unsigned int uiTotalRefsAliased;
    void AddAliasedRefAt(unsigned int auiArg1, unsigned __int64 auiArg2);
};

void BSTArray_Add_BSPointerHandle_4(unsigned __int64, unsigned __int64);

void TESQuest::AddAliasedRefAt(unsigned int auiAliasIndex, unsigned __int64 ahRef)
{
	BSTArray_Add_BSPointerHandle_4(hAliasedHandlesA_pBuffer + (((unsigned __int64)((unsigned int)auiAliasIndex) * 3) * 8), ahRef);
	++uiTotalRefsAliased;
}
}   // namespace ns_TESQuest_AddAliasedRefAt

// @f4 0x1405f1a60  bscore/BSSimpleList.inl:93
namespace ns_BSSimpleList_TESQuestStageItem_AddHead {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool zeroed);
void MemoryManager_UpdateInitState(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void BSSimpleList_TESQuestStageItem_AddHead(ValueChainNode* head, void** item, ValueChainNode* (*apAllocateFn)(void* value, void* apArg),
                   void* apArg)
{
    void* value = *item;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (apAllocateFn != 0) {
        node = apAllocateFn(head->value, apArg);
    } else {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *item;
}
}   // namespace ns_BSSimpleList_TESQuestStageItem_AddHead

// @f4 0x1405f1ca0  bscore/BSSimpleList.inl:237
namespace ns_BSSimpleList_TESQuestStageItem_AddTail {
struct ListItem;
struct NodeFactoryContext;

struct ListNode
{
    ListItem* item;
    ListNode* next;

    explicit ListNode(ListItem* const& value) : item(value), next(0)
    {
    }
};

typedef ListNode* (*CreateNode)(ListItem* item, NodeFactoryContext* context);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

void BSSimpleList_TESQuestStageItem_AddTail(ListNode* node, ListItem* const& value, CreateNode apAllocateFn,
                   NodeFactoryContext* apArg)
{
    ListItem* item = value;
    if (item)
    {
        while (node->next)
            node = node->next;

        if (node->item)
        {
            if (apAllocateFn)
            {
                node->next = apAllocateFn(item, apArg);
            }
            else
            {
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ListNode), 0, false);
                node->next = memory ? new (memory) ListNode(value) : 0;
            }
        }
        else
        {
            node->item = item;
        }
    }
}
}   // namespace ns_BSSimpleList_TESQuestStageItem_AddTail

// @f4 0x1405f1d70  bscore/BSTArray.inl:731
namespace ns_BSTArray_SharedConditionCache_BSTArrayHeapAllocator_AddUninitialized {
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_SharedConditionCache_BSTArrayHeapAllocator_AddUninitialized(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}
}   // namespace ns_BSTArray_SharedConditionCache_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1405f1db0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_QuestStatus {
struct BSTEventSinkQuestStatus_Event;  // BSTEventSink<QuestStatus::Event>

// BSTArray<BSTEventSink<QuestStatus::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkQuestStatus_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkQuestStatus_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkQuestStatus_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_QuestStatus

// @f4 0x1405f1df0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESQuestEvent {
struct BSTEventSinkTESQuestEvent_Event;  // BSTEventSink<TESQuestEvent::Event>

// BSTArray<BSTEventSink<TESQuestEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESQuestEvent_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESQuestEvent_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESQuestEvent

// @f4 0x1405f1e30  bscore/BSTArray.inl:731
namespace ns_BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_AddUninitialized {
struct BGSBaseAlias;  // BGSBaseAlias

// BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>
struct BGSBaseAliasPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSBaseAliasPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSBaseAlias*));
}
}   // namespace ns_BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1405f1e70  bscore/BSTArray.inl:731
namespace ns_BSTArray_BGSQuestInstanceText_BSTArrayHeapAllocator_AddUninitialized {
struct BGSQuestInstanceText;  // BGSQuestInstanceText

// BSTArray<BGSQuestInstanceText*, BSTArrayHeapAllocator>
struct BGSQuestInstanceTextPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSQuestInstanceTextPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSQuestInstanceText*));
}
}   // namespace ns_BSTArray_BGSQuestInstanceText_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1405f1eb0  bscore/BSTArray.inl:731
namespace ns_BSTArray_BGSScene_BSTArrayHeapAllocator_AddUninitialized {
struct BGSScene;  // BGSScene

// BSTArray<BGSScene*, BSTArrayHeapAllocator>
struct BGSScenePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSScenePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSScene*));
}
}   // namespace ns_BSTArray_BGSScene_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1405f1ef0  bscore/BSTArray.inl:731
namespace ns_BSTArray_TESGlobal_BSTArrayHeapAllocator_AddUninitialized {
struct TESGlobal;  // TESGlobal

// BSTArray<TESGlobal*, BSTArrayHeapAllocator>
struct TESGlobalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESGlobalPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESGlobal*));
}
}   // namespace ns_BSTArray_TESGlobal_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1405f1f30  bscore/BSTArray.inl:731
namespace ns_BSTArray_TESQuest_BSScrapArrayAllocator_AddUninitialized {
struct TESQuest;  // TESQuest
class ScrapHeap;

// BSTArray<TESQuest*, BSScrapArrayAllocator>
struct TESQuestPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESQuestPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESQuest*));
}
}   // namespace ns_BSTArray_TESQuest_BSScrapArrayAllocator_AddUninitialized

// @f4 0x1405f1f70  bscore/BSTArray.inl:731
namespace ns_BSTArray_TESQuestStage_BSTArrayHeapAllocator_AddUninitialized {
struct TESQuestStage;  // TESQuestStage

// BSTArray<TESQuestStage*, BSTArrayHeapAllocator>
struct TESQuestStagePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESQuestStagePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESQuestStage*));
}
}   // namespace ns_BSTArray_TESQuestStage_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1405f1fb0  bscore/BSTArray.inl:731
namespace ns_BSTArray_TESTopic_BSTArrayHeapAllocator_AddUninitialized {
struct TESTopic;  // TESTopic

// BSTArray<TESTopic*, BSTArrayHeapAllocator>
struct TESTopicPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESTopicPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESTopic*));
}
}   // namespace ns_BSTArray_TESTopic_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1405f1ff0  bscore/BSTArray.inl:731
namespace ns_BSTArray_TESCondition_BSScrapArrayAllocator_AddUninitialized {
struct TESCondition;  // TESCondition
class ScrapHeap;

// BSTArray<TESCondition*, BSScrapArrayAllocator>
struct TESConditionPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESConditionPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESCondition*));
}
}   // namespace ns_BSTArray_TESCondition_BSScrapArrayAllocator_AddUninitialized

// @f4 0x1405f2030  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESFile_uint {
struct BSTTupleTESFileUint;  // BSTTuple<TESFile*,uint>

// BSTArray<BSTTuple<TESFile*,uint>, BSTArrayHeapAllocator>
struct BSTTupleTESFileUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleTESFileUintArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<TESFile*,uint>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_TESFile_uint

// @f4 0x1405f2070  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BGSLocationReferenceIDArray {
struct BGSLocationReferenceIDArray;  // BGSLocationReferenceIDArray

// BSTArray<BGSLocationReferenceIDArray, BSTArrayHeapAllocator>
struct BGSLocationReferenceIDArrayArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSLocationReferenceIDArrayArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(BGSLocationReferenceIDArray) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BGSLocationReferenceIDArray

// @f4 0x1405f20b0  bscore/BSTArray.inl:731
namespace ns_BSTArray_UNLOADED_NPC_DATA_BSTArrayHeapAllocator_AddUninitialized {
struct Anonymous_namespace_UNLOADED_NPC_DATA;  // `anonymous_namespace'::UNLOADED_NPC_DATA

// BSTArray<`anonymous_namespace'::UNLOADED_NPC_DATA, BSTArrayHeapAllocator>
struct Anonymous_namespace_UNLOADED_NPC_DATAArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_UNLOADED_NPC_DATAArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(`anonymous_namespace'::UNLOADED_NPC_DATA) */);
}
}   // namespace ns_BSTArray_UNLOADED_NPC_DATA_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1405f20f0  bscore/BSTArray.inl:731
extern const void* const BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_4_vftable[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendInlineEntryOfSize4(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields) & 0x7fffffff;
    const void* callback[] = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_4_vftable, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x4);
}

// @f4 0x1405f2130  shared/tesforms/character/TESQuest.cpp:638
namespace ns_TESQuest_AddUniqueAliasedRefAt {
struct Record
{
    uint32_t flags;
    uint32_t unk04;
    uint32_t* data;
    uint32_t count;
    uint32_t unk14;
};

struct TESQuest
{
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t strFullName;
    uint64_t InstanceDataA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t FileOffsetA_pBuffer;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t pAliasesA_pBuffer;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t pAliasedLocMap_pTerminator;
    uint64_t unkA8;
    uint64_t pAliasedLocMap_pTable;
    Record* hAliasedHandlesA_pBuffer;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t AliasAccessLock;
    uint64_t pNonDormantLocation;
    uint64_t pQuestCompleteXPGlobal;
    uint64_t cSWFFile;
    uint64_t data;
    uint64_t unkF8;
    uint64_t m_listStages_pBuffer;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t m_listObjectives_pBuffer;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t StageTable_pTableA;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t ObjectiveTable_pTableA;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t AliasesTable_pTableA;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t objConditions;
    uint64_t StoryManagerConditions;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t ScenesA_pBuffer;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t pTextGlobalA;
    uint32_t uiTotalRefsAliased;
    uint32_t unk2B4;
    bool AddUniqueAliasedRefAt(uint32_t index, uint32_t* value);
};

void BSTArray_Add_BSPointerHandle_4(Record* record, uint32_t* value);

bool TESQuest::AddUniqueAliasedRefAt(uint32_t auiAliasIndex, uint32_t* ahRef)
{
    Record* record = &hAliasedHandlesA_pBuffer[auiAliasIndex];
    uint32_t count = record->count;
    uint32_t found = UINT32_MAX;

    for (uint32_t i = 0; i < count && found == UINT32_MAX; ++i)
    {
        uint32_t* entries = (record->flags & 0x80000000)
            ? (uint32_t*)&record->data
            : record->data;
        if (entries[i] == *ahRef)
            found = i;
    }

    bool notFound = (found == UINT32_MAX);
    if (notFound)
    {
        BSTArray_Add_BSPointerHandle_4(record, ahRef);
        ++uiTotalRefsAliased;
    }
    return notFound;
}
}   // namespace ns_TESQuest_AddUniqueAliasedRefAt

// @f4 0x1405f21c0  bscore/bstbtree.h:151
namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_TESQuest {
struct EntryTable {
    uint64_t keys[6];
    void* values[7];
};

struct Entry {
    uint64_t key;
    void* next;
};

// Copies the key at index into entry and links it to the value that follows it.
void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_TESQuest(Entry* entry, EntryTable* apNode, uint32_t auiIndex) {
    memcpy_s(entry, sizeof(entry->key), &apNode->keys[auiIndex], sizeof(entry->key));
    entry->next = apNode->values[auiIndex + 1];
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_TESQuest

// @f4 0x1405f2210  bscore/BSTArray.h:838
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_4_Allocate(Obj* self, int b, int c) { BSTSmallArrayHeapAllocatorCore_Allocate(self->m_value, b, c, 4); }

// @f4 0x1405f2220  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSDialogueBranch {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSDialogueBranch(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSDialogueBranch

// @f4 0x1405f2270  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSBaseAlias_BSTArray {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSBaseAlias_BSTArray(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSBaseAlias_BSTArray

// @f4 0x1405f22c0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_TESQuest_TESFile {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_TESQuest_TESFile(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_TESQuest_TESFile

// @f4 0x1405f2320  bscore/BSTSmallIndexScatterTable.h:115
namespace ns_BSTSmallIndexScatterTable_BaseInsert_BGSBaseAlias {
// Inserts an index into a small scatter table: each slot holds (index << 16) | next, 0xFFFFFFFF marks a free slot.

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }
};


class BGSBaseAlias
{
public:
    virtual ~BGSBaseAlias();

    uint64_t AliasName_pData;
    uint64_t pOwningQuest;
    uint32_t uiAliasID;
};

class TESQuest
{
public:
    struct AliasesAccess
    {
        // src: reasoned name
        static uint32_t GetHash(const BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>& aliases, unsigned int index) { return aliases[index]->uiAliasID; }
    };
};

template <class Container, class Access>
struct BSTSmallIndexScatterTableTraits
{
    typedef Container ContainerType;
    typedef Access AccessType;
};

template <class Traits>
class BSTSmallIndexScatterTable
{
public:
    typedef typename Traits::ContainerType Container;
    typedef typename Traits::AccessType Access;

    enum
    {
        kEmpty = 0xFFFFFFFF,
        kEndOfChain = 0xFFFF
    };

private:
    bool BaseInsert(unsigned int index, const Container& container);

    uint64_t unk00;
    uint32_t* table;
    uint32_t size;
    uint32_t mask;
    uint32_t freeCount;
    uint32_t freeCursor;
};

// src: PC_PDB_2019 0x1405f2320
template <class Traits>
bool BSTSmallIndexScatterTable<Traits>::BaseInsert(unsigned int auiIndex, const Container& arContainer)
{
    uint32_t hash = Access::GetHash(arContainer, auiIndex) & mask;
    uint32_t& home = table[hash];
    if (home == kEmpty)
    {
        home = (auiIndex << 16) | kEndOfChain;
        --freeCount;
        return true;
    }

    if (freeCount != 0)
    {
        do
        {
            freeCursor = (freeCursor - 1) & mask;
        } while (table[freeCursor] != kEmpty);

        uint32_t slot = freeCursor;

        uint32_t occupant = home;
        uint32_t occupantHash = Access::GetHash(arContainer, occupant >> 16) & mask;
        if (occupantHash == hash)
        {
            table[slot] = (auiIndex << 16) | (occupant & 0xFFFF);
            table[hash] = (table[hash] & 0xFFFF0000) | slot;
        }
        else
        {
            uint32_t prev = occupantHash;
            for (uint32_t next = static_cast<uint16_t>(table[prev]); next != hash; next = static_cast<uint16_t>(table[prev]))
                prev = next;
            table[slot] = occupant;
            table[prev] = (table[prev] & 0xFFFF0000) | slot;
            table[hash] = (auiIndex << 16) | kEndOfChain;
        }
        --freeCount;
        return true;
    }
    return false;
}
typedef BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>, TESQuest::AliasesAccess> > AliasScatterTable;

template bool AliasScatterTable::BaseInsert(unsigned int, const BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>&);
}   // namespace ns_BSTSmallIndexScatterTable_BaseInsert_BGSBaseAlias

// @f4 0x1405f2490  bscore/BSTSmallIndexScatterTable.h:115
namespace ns_BSTSmallIndexScatterTable_BaseInsert_BGSQuestObjective {
// Inserts an index into a small scatter table: each slot holds (index << 16) | next, 0xFFFFFFFF marks a free slot.

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }
};



class TESQuest
{
public:
    struct ListObjectivesAccess
    {
        // src: reasoned name
        static uint32_t GetHash(const BSTArray<BGSQuestObjective*, BSTArrayHeapAllocator>& objectives, unsigned int index) { return objectives[index]->usIndex; }
    };
};

template <class Container, class Access>
struct BSTSmallIndexScatterTableTraits
{
    typedef Container ContainerType;
    typedef Access AccessType;
};

template <class Traits>
class BSTSmallIndexScatterTable
{
public:
    typedef typename Traits::ContainerType Container;
    typedef typename Traits::AccessType Access;

    enum
    {
        kEmpty = 0xFFFFFFFF,
        kEndOfChain = 0xFFFF
    };

private:
    bool BaseInsert(unsigned int index, const Container& container);

    uint64_t strDisplayText_StringData_pData;
    uint32_t* table;
    uint32_t size;
    uint32_t mask;
    uint32_t freeCount;
    uint32_t freeCursor;
};

// src: PC_PDB_2019 0x1405f2490
template <class Traits>
bool BSTSmallIndexScatterTable<Traits>::BaseInsert(unsigned int auiIndex, const Container& arContainer)
{
    uint32_t hash = Access::GetHash(arContainer, auiIndex) & mask;
    uint32_t& home = table[hash];
    if (home == kEmpty)
    {
        home = (auiIndex << 16) | kEndOfChain;
        --freeCount;
        return true;
    }

    if (freeCount != 0)
    {
        do
        {
            freeCursor = (freeCursor - 1) & mask;
        } while (table[freeCursor] != kEmpty);

        uint32_t slot = freeCursor;

        uint32_t occupant = home;
        uint32_t occupantHash = Access::GetHash(arContainer, occupant >> 16) & mask;
        if (occupantHash == hash)
        {
            table[slot] = (auiIndex << 16) | (occupant & 0xFFFF);
            table[hash] = (table[hash] & 0xFFFF0000) | slot;
        }
        else
        {
            uint32_t prev = occupantHash;
            for (uint32_t next = static_cast<uint16_t>(table[prev]); next != hash; next = static_cast<uint16_t>(table[prev]))
                prev = next;
            table[slot] = occupant;
            table[prev] = (table[prev] & 0xFFFF0000) | slot;
            table[hash] = (auiIndex << 16) | kEndOfChain;
        }
        --freeCount;
        return true;
    }
    return false;
}
typedef BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BGSQuestObjective*, BSTArrayHeapAllocator>, TESQuest::ListObjectivesAccess> > ObjectiveScatterTable;

template bool ObjectiveScatterTable::BaseInsert(unsigned int, const BSTArray<BGSQuestObjective*, BSTArrayHeapAllocator>&);
}   // namespace ns_BSTSmallIndexScatterTable_BaseInsert_BGSQuestObjective

// @f4 0x1405f2600  bscore/BSTSmallIndexScatterTable.h:115
namespace ns_BSTSmallIndexScatterTable_BaseInsert_TESQuestStage {
// Inserts an index into a small scatter table: each slot holds (index << 16) | next, 0xFFFFFFFF marks a free slot.

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }
};


class TESQuestStage
{
public:
    uint64_t ListStageItemsA_pBuffer;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t m_Data_usIndex;
};

class TESQuest
{
public:
    struct ListStagesAccess
    {
        // src: reasoned name
        static uint32_t GetHash(const BSTArray<TESQuestStage*, BSTArrayHeapAllocator>& stages, unsigned int index) { return stages[index]->m_Data_usIndex; }
    };
};

template <class Container, class Access>
struct BSTSmallIndexScatterTableTraits
{
    typedef Container ContainerType;
    typedef Access AccessType;
};

template <class Traits>
class BSTSmallIndexScatterTable
{
public:
    typedef typename Traits::ContainerType Container;
    typedef typename Traits::AccessType Access;

    enum
    {
        kEmpty = 0xFFFFFFFF,
        kEndOfChain = 0xFFFF
    };

private:
    bool BaseInsert(unsigned int index, const Container& container);

    uint64_t ListStageItemsA_pBuffer;
    uint32_t* table;
    uint32_t size;
    uint32_t mask;
    uint32_t freeCount;
    uint32_t freeCursor;
};

// src: PC_PDB_2019 0x1405f2600
template <class Traits>
bool BSTSmallIndexScatterTable<Traits>::BaseInsert(unsigned int auiIndex, const Container& arContainer)
{
    uint32_t hash = Access::GetHash(arContainer, auiIndex) & mask;
    uint32_t& home = table[hash];
    if (home == kEmpty)
    {
        home = (auiIndex << 16) | kEndOfChain;
        --freeCount;
        return true;
    }

    if (freeCount != 0)
    {
        do
        {
            freeCursor = (freeCursor - 1) & mask;
        } while (table[freeCursor] != kEmpty);

        uint32_t slot = freeCursor;

        uint32_t occupant = home;
        uint32_t occupantHash = Access::GetHash(arContainer, occupant >> 16) & mask;
        if (occupantHash == hash)
        {
            table[slot] = (auiIndex << 16) | (occupant & 0xFFFF);
            table[hash] = (table[hash] & 0xFFFF0000) | slot;
        }
        else
        {
            uint32_t prev = occupantHash;
            for (uint32_t next = static_cast<uint16_t>(table[prev]); next != hash; next = static_cast<uint16_t>(table[prev]))
                prev = next;
            table[slot] = occupant;
            table[prev] = (table[prev] & 0xFFFF0000) | slot;
            table[hash] = (auiIndex << 16) | kEndOfChain;
        }
        --freeCount;
        return true;
    }
    return false;
}
typedef BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<TESQuestStage*, BSTArrayHeapAllocator>, TESQuest::ListStagesAccess> > StageScatterTable;

template bool StageScatterTable::BaseInsert(unsigned int, const BSTArray<TESQuestStage*, BSTArrayHeapAllocator>&);
}   // namespace ns_BSTSmallIndexScatterTable_BaseInsert_TESQuestStage

// @f4 0x1405f27b0  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_BGSRefAlias_BSTObjectArenaScrapAlloc_128_Begin {
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x400;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_BGSRefAlias_BSTObjectArenaScrapAlloc_128_Begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_BGSRefAlias_BSTObjectArenaScrapAlloc_128_Begin

// @f4 0x1405f28a0  bscore/BSPrecisionTimer.h:98
namespace ns_PeriodicUpdateTimer_CheckStop {
int64_t BSPrecisionTimer_GetTimer();

struct PeriodicUpdateTimer
{
    int64_t iStartTime;
    int64_t iTargetTime;
    uint32_t uiUpdateCount;
    bool bStopped;

    bool PeriodicUpdateTimer_CheckStop(uint32_t checkEvery);
};

bool PeriodicUpdateTimer::PeriodicUpdateTimer_CheckStop(uint32_t auiCount)
{
    if (!bStopped)
    {
        ++uiUpdateCount;
        if (uiUpdateCount >= auiCount)
        {
            uiUpdateCount = 0;
            const int64_t elapsed = BSPrecisionTimer_GetTimer() - iStartTime;
            bStopped = elapsed > iTargetTime;
        }
    }
    return bStopped;
}
}   // namespace ns_PeriodicUpdateTimer_CheckStop

// @f4 0x1405f28e0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_SharedConditionCache_BSTArrayHeapAllocator_Clear {
// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Empties the array; the element pointers need no destructor, so only the
// block is released, and only when freeMemory is set.
void BSTArray_SharedConditionCache_BSTArrayHeapAllocator_Clear(BGSKeywordPtrArray* array, bool abFreeMemory)
{
    if (array->data) {
        if (abFreeMemory) {
            array->Deallocate();
        }
        array->size = 0;
    }
}
}   // namespace ns_BSTArray_SharedConditionCache_BSTArrayHeapAllocator_Clear

// @f4 0x1405f2910  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_QuestStatus_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkQuestStatus_Event;  // BSTEventSink<QuestStatus::Event>

// BSTArray<BSTEventSink<QuestStatus::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkQuestStatus_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkQuestStatus_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_QuestStatus_Event_BSTArrayHeapAllocator_Clear

// @f4 0x1405f2940  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_TESQuestEvent_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkTESQuestEvent_Event;  // BSTEventSink<TESQuestEvent::Event>

// BSTArray<BSTEventSink<TESQuestEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkTESQuestEvent_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_TESQuestEvent_Event_BSTArrayHeapAllocator_Clear

// @f4 0x1405f2970  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSQuestInstanceText_BSTArrayHeapAllocator_Clear {
struct BGSQuestInstanceText;  // BGSQuestInstanceText

// BSTArray<BGSQuestInstanceText*, BSTArrayHeapAllocator>
struct BGSQuestInstanceTextPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSQuestInstanceTextPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSQuestInstanceText_BSTArrayHeapAllocator_Clear

// @f4 0x1405f29a0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSQuestObjective_BSTArrayHeapAllocator_Clear {
struct BGSQuestObjective;  // BGSQuestObjective

// BSTArray<BGSQuestObjective*, BSTArrayHeapAllocator>
struct BGSQuestObjectivePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSQuestObjectivePtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSQuestObjective_BSTArrayHeapAllocator_Clear

// @f4 0x1405f29d0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSScene_BSTArrayHeapAllocator_Clear {
struct BGSScene;  // BGSScene

// BSTArray<BGSScene*, BSTArrayHeapAllocator>
struct BGSScenePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSScenePtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSScene_BSTArrayHeapAllocator_Clear

// @f4 0x1405f2a00  bscore/BSTArray.inl:1188
namespace ns_BSTArray_TESGlobal_BSTArrayHeapAllocator_Clear {
struct TESGlobal;  // TESGlobal

// BSTArray<TESGlobal*, BSTArrayHeapAllocator>
struct TESGlobalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESGlobalPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_TESGlobal_BSTArrayHeapAllocator_Clear

// @f4 0x1405f2a30  bscore/BSTArray.inl:1188
namespace ns_BSTArray_TESQuest_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_TESQuest_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_TESQuest_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_TESQuest_BSScrapArrayAllocator_Clear

// @f4 0x1405f2a60  bscore/BSTArray.inl:1188
namespace ns_BSTArray_TESQuestStage_BSTArrayHeapAllocator_Clear {
struct TESQuestStage;  // TESQuestStage

// BSTArray<TESQuestStage*, BSTArrayHeapAllocator>
struct TESQuestStagePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESQuestStagePtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_TESQuestStage_BSTArrayHeapAllocator_Clear

// @f4 0x1405f2a90  bscore/BSTArray.inl:1188
namespace ns_BSTArray_TESQuestTarget_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_TESQuestTarget_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_TESQuestTarget_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_TESQuestTarget_BSScrapArrayAllocator_Clear

// @f4 0x1405f2ac0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_TESTopic_BSTArrayHeapAllocator_Clear {
struct TESTopic;  // TESTopic

// BSTArray<TESTopic*, BSTArrayHeapAllocator>
struct TESTopicPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESTopicPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_TESTopic_BSTArrayHeapAllocator_Clear

// @f4 0x1405f2af0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_TESCondition_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_TESCondition_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_TESCondition_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_TESCondition_BSScrapArrayAllocator_Clear

// @f4 0x1405f2b20  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTTuple_TESFile_unsigned_int_BSTArrayHeapAllocator_Clear {
struct BSTTupleTESFileUint;  // BSTTuple<TESFile*,uint>

// BSTArray<BSTTuple<TESFile*,uint>, BSTArrayHeapAllocator>
struct BSTTupleTESFileUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleTESFileUintArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTTuple_TESFile_unsigned_int_BSTArrayHeapAllocator_Clear

// @f4 0x1405f2b50  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSLocationReferenceIDArray_BSTArrayHeapAllocator_Clear {
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);

void BSTArray_BGSLocationReferenceIDArray_BSTArrayHeapAllocator_Clear(int64_t *self,char abFreeMemory)

{
  int64_t *value1;
  uint64_t value2;

  if (*self != 0) {
    if (*(uint32_t *)(self + 2) != 0) {
      value1 = (int64_t *)(*self + 8);
      value2 = (uint64_t)*(uint32_t *)(self + 2);
      do {
        if (*value1 != 0) {
          BSTArrayHeapAllocator_Deallocate((uint64_t)(value1));
          *(uint32_t *)(value1 + 2) = 0;
        }
        BSTArrayBase_dtor((uint64_t)(value1 + 2));
        BSTArrayHeapAllocator_dtor((uint64_t)(value1));
        value1 = value1 + 4;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (abFreeMemory != '\0') {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(self));
    }
    *(uint32_t *)(self + 2) = 0;
  }
  return;
}
}   // namespace ns_BSTArray_BGSLocationReferenceIDArray_BSTArrayHeapAllocator_Clear

// @f4 0x1405f2be0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_UNLOADED_NPC_DATA_BSTArrayHeapAllocator_Clear {
struct Anonymous_namespace_UNLOADED_NPC_DATA;  // `anonymous_namespace'::UNLOADED_NPC_DATA

// BSTArray<`anonymous_namespace'::UNLOADED_NPC_DATA, BSTArrayHeapAllocator>
struct Anonymous_namespace_UNLOADED_NPC_DATAArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void Anonymous_namespace_UNLOADED_NPC_DATAArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_UNLOADED_NPC_DATA_BSTArrayHeapAllocator_Clear

// @f4 0x1405f2c10  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_TESObjectREFR_4 {
// BSTArray_Clear_BSPointerHandle_4: empties a small array that has a block: frees the block when asked, and zeroes the count.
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
};

struct SmallArray {
    void BSTArray_Clear_BSPointerHandle_4(bool a_freeMemory);

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 10
};

void SmallArray::BSTArray_Clear_BSPointerHandle_4(bool abFreeMemory)
{
    if (allocator.Data()) {
        if (abFreeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_TESObjectREFR_4

// @f4 0x1405f2c50  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTSmallArray_1 {
struct Elem {
    uint32_t flags;
    uint8_t pad4[0x4];
    void* ptr;
    uint32_t len;
};

class ElemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Clear(bool freeMem);
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(void* p);
void BSTArrayBase_dtor(void* p);

void ElemArray::Clear(bool abFreeMemory)
{
    Elem* e = (Elem*)data;
    if (e) {
        uint32_t count = size;
        if (count) {
            uint64_t n = count;
            do {
                void* p = (e->flags & 0x80000000) ? (void*)&e->ptr : e->ptr;
                if (p) {
                    BSTSmallArrayHeapAllocatorCore_Deallocate(e);
                    e->len = 0;
                }
                BSTArrayBase_dtor(&e->len);
                ++e;
                --n;
            } while (n != 0);
        }
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTSmallArray_1

// @f4 0x1405f2d30  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_BGSRefAlias_BSTObjectArenaScrapAlloc_128_Clear {
// One block of the arena: 128 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[128];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void BSTObjectArena_BGSRefAlias_BSTObjectArenaScrapAlloc_128_Clear(ObjectArena* arena, bool abFreeMemory)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 128) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, abFreeMemory);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, abFreeMemory);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (abFreeMemory) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace ns_BSTObjectArena_BGSRefAlias_BSTObjectArenaScrapAlloc_128_Clear

// @f4 0x1405f2e80  bscore/BSTSmallIndexScatterTable.h:226
namespace ns_BSTSmallIndexScatterTable_Clear_BGSBaseAlias {
extern unsigned char BSTSmallIndexScatterTableUtil_uiInvalidTableA[];

void BSTSmallIndexScatterTableUtil_DeleteTable(unsigned char* pointer);
void BSTSmallIndexScatterTableUtil_InitializeToUnoccupied(unsigned char* pointer, int32_t count);

struct Object
{
    uint8_t unknown000[0x8];
    unsigned char* unknown008;
    int32_t unknown010;
    int32_t unknown014;
    int32_t unknown018;
    int32_t unknown01c;
};

void BSTSmallIndexScatterTable_Clear_BGSBaseAlias(Object* object, bool abFreeMemory)
{
    unsigned char* pointer = object->unknown008;
    if (pointer == BSTSmallIndexScatterTableUtil_uiInvalidTableA)
        return;

    if (abFreeMemory)
    {
        BSTSmallIndexScatterTableUtil_DeleteTable(pointer);
        object->unknown008 = BSTSmallIndexScatterTableUtil_uiInvalidTableA;
        object->unknown014 = 1;
        object->unknown010 = 2;
        object->unknown018 = 0;
        object->unknown01c = 1;
        return;
    }

    BSTSmallIndexScatterTableUtil_InitializeToUnoccupied(pointer, object->unknown010);
    int32_t value = object->unknown010;
    object->unknown018 = value;
    object->unknown01c = value - 1;
}
}   // namespace ns_BSTSmallIndexScatterTable_Clear_BGSBaseAlias

// @f4 0x1405f2ef0  bscore/BSTSmallIndexScatterTable.h:226
namespace ns_BSTSmallIndexScatterTable_Clear_BGSQuestObjective {
extern unsigned char BSTSmallIndexScatterTableUtil_uiInvalidTableA[];

void BSTSmallIndexScatterTableUtil_DeleteTable(unsigned char* pointer);
void BSTSmallIndexScatterTableUtil_InitializeToUnoccupied(unsigned char* pointer, int32_t count);

struct Object
{
    uint8_t unknown000[0x8];
    unsigned char* unknown008;
    int32_t unknown010;
    int32_t unknown014;
    int32_t unknown018;
    int32_t unknown01c;
};

void BSTSmallIndexScatterTable_Clear_BGSQuestObjective(Object* object, bool abFreeMemory)
{
    unsigned char* pointer = object->unknown008;
    if (pointer == BSTSmallIndexScatterTableUtil_uiInvalidTableA)
        return;

    if (abFreeMemory)
    {
        BSTSmallIndexScatterTableUtil_DeleteTable(pointer);
        object->unknown008 = BSTSmallIndexScatterTableUtil_uiInvalidTableA;
        object->unknown014 = 1;
        object->unknown010 = 2;
        object->unknown018 = 0;
        object->unknown01c = 1;
        return;
    }

    BSTSmallIndexScatterTableUtil_InitializeToUnoccupied(pointer, object->unknown010);
    int32_t value = object->unknown010;
    object->unknown018 = value;
    object->unknown01c = value - 1;
}
}   // namespace ns_BSTSmallIndexScatterTable_Clear_BGSQuestObjective

// @f4 0x1405f2f60  bscore/BSTSmallIndexScatterTable.h:226
namespace ns_BSTSmallIndexScatterTable_Clear_TESQuestStage {
extern HashEntry BSTSmallIndexScatterTableUtil_uiInvalidTableA;
void BSTSmallIndexScatterTableUtil_DeleteTable(HashEntry* entries);
void BSTSmallIndexScatterTableUtil_InitializeToUnoccupied(HashEntry* entries, uint32_t capacity);

struct HashTable
{
    void* allocator;
    HashEntry* entries;
    uint32_t capacity;
    uint32_t indexMask;
    uint32_t freeCount;
    uint32_t freeHint;

    void BSTSmallIndexScatterTable_Clear_TESQuestStage(bool releaseStorage);
};

void HashTable::BSTSmallIndexScatterTable_Clear_TESQuestStage(bool abFreeMemory)
{
    if (entries != &BSTSmallIndexScatterTableUtil_uiInvalidTableA)
    {
        if (abFreeMemory)
        {
            BSTSmallIndexScatterTableUtil_DeleteTable(entries);
            entries = &BSTSmallIndexScatterTableUtil_uiInvalidTableA;
            indexMask = 1;
            capacity = 2;
            freeCount = 0;
            freeHint = 1;
        }
        else
        {
            BSTSmallIndexScatterTableUtil_InitializeToUnoccupied(entries, capacity);
            freeCount = capacity;
            freeHint = capacity - 1;
        }
    }
}
}   // namespace ns_BSTSmallIndexScatterTable_Clear_TESQuestStage

// @f4 0x1405f2fd0  shared/tesforms/character/TESQuest.cpp:2499
namespace ns_CheckRefAgainstConditionsFunc_Clear {
struct ConditionCheckParams
{
	char data[0x70];
};

struct CheckRefAgainstConditionsFunc
{
	char pad00[0x8];
	ConditionCheckParams ParamData;
	unsigned __int64 pTimer;
	unsigned __int64 pConditions;
	unsigned __int64 pTimeOutRef;
	unsigned __int64 u90;
	unsigned char bContinued;
    void Clear();
};
void ConditionCheckParams_Clear(void* apThis);

void CheckRefAgainstConditionsFunc::Clear()
{
	ConditionCheckParams_Clear(&ParamData);
	pConditions = 0;
	pTimer = 0;
	u90 = 0;
	pTimeOutRef = 0;
	bContinued = 0;
}
}   // namespace ns_CheckRefAgainstConditionsFunc_Clear

// @f4 0x1405f3010  shared/tesforms/character/TESQuest.cpp:2558
namespace ns_FindRefConditionalStateData_Clear {
struct FindRefConditionalStateData;

struct ConditionCheckParams
{
	char data[0x70];
};

struct FindRefConditionalStateData
{
	char pad00[0x8];
	ConditionCheckParams ConditionChecker_ParamData;
	unsigned __int64 ConditionChecker_pTimer;
	unsigned __int64 ConditionChecker_pConditions;
	unsigned __int64 ConditionChecker_pTimeOutRef;
	unsigned __int64 u90;
	unsigned char ConditionChecker_bContinued;
	char pad99[0x37];
	unsigned __int64 pTimeOutLoc;
    void Clear();
};

unsigned __int64 ConditionCheckParams_Clear(void*);
unsigned __int64 FindRefConditionalStateData_Reset(FindRefConditionalStateData*);

void FindRefConditionalStateData::Clear()
{
	unsigned __int64 r0 = ConditionCheckParams_Clear(&ConditionChecker_ParamData);
	ConditionChecker_pConditions = 0;
	ConditionChecker_pTimer = 0;
	u90 = 0;
	ConditionChecker_pTimeOutRef = 0;
	ConditionChecker_bContinued = 0;
	unsigned __int64 v0 = r0;
	unsigned __int64 reset = FindRefConditionalStateData_Reset(this);
	unsigned __int64 v1 = reset;
	pTimeOutLoc = 0;
}
}   // namespace ns_FindRefConditionalStateData_Clear

// @f4 0x1405f3070  shared/tesforms/character/TESQuest.cpp:669
namespace ns_TESQuest_ClearAliasAtIndex {
// src: PC_PDB_2019 0x1405f3070

extern "C" uint64_t BGSRefAlias_Type;
extern "C" uint64_t BGSRefAlias_CollType;

template <uint32_t Bits = 21, uint32_t Gen = 5>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    Handle handle;
};


class TESObjectREFR {
public:
    uint8_t pad00[0x20];
    BSHandleRefObject m_refObj; // +0x20
};

template <class T>
class NiPointer {
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
};


template <class T, class Mgr = HandleManager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& out);
};

class BGSBaseAlias {
public:
    virtual ~BGSBaseAlias();
    virtual void vfn1();
    virtual void vfn2();
    virtual const uint64_t* GetAliasType() const; // +0x18

    void UpdateLinkedAliases() const;
};

class BGSRefAlias : public BGSBaseAlias {
};

struct SmallHandleArray {
    uint32_t capacity; // +0x00 (bit 31 = inline)
    uint32_t pad04;
    union {
        uint32_t inlineData[2]; // +0x08
        uint32_t* heapData;     // +0x08
    };
    BSTArrayBase base; // +0x10

    uint32_t* Data() {
        return (capacity & 0x80000000u) ? inlineData : heapData;
    }
};

class TESQuest {
public:
    uint8_t pad00[0x70];
    BGSBaseAlias** m_aliases;       // +0x70
    uint8_t pad78[0x40];
    SmallHandleArray* m_aliasRefs;  // +0xB8
    uint8_t padC0[0x1F0];
    uint32_t m_activeRefCount;      // +0x2B0

protected:
    void ClearAliasFromRef(const BGSRefAlias& alias, TESObjectREFR& ref);

private:
    void ClearAliasAtIndex(uint32_t index);
};

void TESQuest::ClearAliasAtIndex(uint32_t index) {
    BGSBaseAlias* alias = m_aliases[index];
    BGSRefAlias* refAlias = 0;
    if (alias) {
        if (*alias->GetAliasType() == BGSRefAlias_Type || *alias->GetAliasType() == BGSRefAlias_CollType) {
            refAlias = static_cast<BGSRefAlias*>(alias);
        }
    }

    SmallHandleArray* arr = &m_aliasRefs[index];
    uint32_t sz = arr->base.size;
    if (sz) {
        BSPointerHandle<TESObjectREFR> h;
        h.handle.handle = (sz > 0 ? arr->Data()[0] : 0);
        NiPointer<TESObjectREFR> spref;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(h, spref);
        TESObjectREFR* refObj = spref.m_pObject;
        if (refObj) {
            ClearAliasFromRef(*refAlias, *refObj);
        }

        SmallHandleArray& a = m_aliasRefs[index];
        uint32_t n = a.base.size;
        if (n == 1) {
            if (a.Data()) {
                a.base.size = 0;
            }
        } else {
            uint32_t count = n - 1;
            a.base.MoveItems(a.Data(), 0, 1, count, 4);
            a.base.size--;
        }

        m_activeRefCount--;
        refAlias->UpdateLinkedAliases();

        if (refObj) {
            refObj->m_refObj.DecRefCount();
        }
    }
}
}   // namespace ns_TESQuest_ClearAliasAtIndex

// @f4 0x1405f3200  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_BGSRefAlias_BSTObjectArenaScrapAlloc_128_ClearFront {
// BSTObjectArena_BGSRefAlias_BSTObjectArenaScrapAlloc_128_ClearFront: drops the oldest slot of a pool that keeps its slots in linked blocks of 128. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotPool
{
    void BSTObjectArena_BGSRefAlias_BSTObjectArenaScrapAlloc_128_ClearFront(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_BGSRefAlias_BSTObjectArenaScrapAlloc_128_ClearFront(bool abFreeMemory)
{
    ++readCursor;
    if (readCursor >= head->slots + 128)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (abFreeMemory)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace ns_BSTObjectArena_BGSRefAlias_BSTObjectArenaScrapAlloc_128_ClearFront

// @f4 0x1405f3290  bscore/bstbtree.h:401
namespace ns_BSTBTreePolicy_ClearImpl_TESQuest {
extern void BSTBTreePolicy_ClearNode_TESQuest(void* self, void* a2, uint32_t* a3, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearImpl_TESQuest(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    BSTBTreePolicy_ClearNode_TESQuest(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearImpl_TESQuest

// @f4 0x1405f3330  bscore/BSTArray.inl:1313
namespace ns_BSTArray_UNLOADED_NPC_DATA_BSTArrayHeapAllocator_ConstructDefaultItems {
struct Element
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
    void* unk18;
};

struct Container
{
    Element* data;
};

void BSTArray_UNLOADED_NPC_DATA_BSTArrayHeapAllocator_ConstructDefaultItems(Container* container, uint32_t aiStartIndex, uint32_t aiCount)
{
    Element* element = &container->data[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        if (element != 0)
        {
            element->unk00 = 0;
            element->unk08 = 0;
            element->unk10 = 0;
            element->unk18 = 0;
        }
        ++element;
    }
}
}   // namespace ns_BSTArray_UNLOADED_NPC_DATA_BSTArrayHeapAllocator_ConstructDefaultItems

// @f4 0x1405f3370  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_BSTSmallArray_1 {
template <unsigned int FreeListBits, unsigned int AgeShift>
class BSUntypedPointerHandle {
    unsigned int value;
};


extern void BSTArrayBase_ctor(BSTArrayBase* array) throw();

template <class T, unsigned int N> class BSTSmallArray {
    unsigned int capacityAndLocalFlag;
    union {
        T* heapStorage;
        unsigned char localStorage[sizeof(T) * N];
    };
    BSTArrayBase array;

public:
    BSTSmallArray() : capacityAndLocalFlag(0x80000000u) {
        BSTArrayBase_ctor(&array);
    }
};

template <class T, class Allocator> class BSTArray;
template <> class BSTArray<BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, 1>, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount);
};

// src: PC_PDB_2019 0x1405f3370
void BSTArray<BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, 1>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    typedef BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, 1> Item;
    Item* item = static_cast<Item*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i, ++item)
        new (item) Item;
}
}   // namespace ns_BSTArray_ConstructDefaultItems_BSTSmallArray_1

// @f4 0x1405f3420  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_TESQuest_80_Create {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}


// TESQuest: a form class (0x2F0 bytes).
class TESQuest {
public:
    // TESQuest::TESQuest  // src: modding community (Buffout 4 PDB)
    TESForm* TESQuest_ctor();
};

// ConcreteFormFactory<TESQuest, 80>: makes the forms of type 80.
class TESQuestFormFactory {
public:
    // ConcreteFormFactory::Create  // src: modding community (Buffout 4 PDB)
    TESForm* Create();
};

// Allocates and constructs a new TESQuest.
TESForm* TESQuestFormFactory::Create()
{
    void* memory = GetMemoryManager().Allocate(0x2F0, 0, false);  // sizeof(TESQuest)
    if (memory) {
        return static_cast<TESQuest*>(memory)->TESQuest_ctor();
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_TESQuest_80_Create

// @f4 0x1405f3470  bscore/BSTArray.h:847
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_4_Deallocate {
class PinnedArrayAllocator;
void BSTSmallArrayHeapAllocatorCore_Deallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_4_Deallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_4_Deallocate()
{
    BSTSmallArrayHeapAllocatorCore_Deallocate(allocator);
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_4_Deallocate

// @f4 0x1405f3480  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSDialogueBranch {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSDialogueBranch(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSDialogueBranch

// @f4 0x1405f34c0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESQuest_TESFile {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_TESQuest_TESFile(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESQuest_TESFile

// @f4 0x1405f3510  bscore/bstbtree.h:1122
namespace ns_BSTBTreePolicy_DeleteNode_TESQuest {
void BSTObjectArenaScrapAlloc_Deallocate(void);

void BSTBTreePolicy_DeleteNode_TESQuest(void* apArg1, void* apNode, uint8_t abFreeMemory)
{
    void* obj = apArg1;
    if (abFreeMemory != 0)
    {
        BSTObjectArenaScrapAlloc_Deallocate();
        *((int32_t*)((uintptr_t)obj + 0xc)) -= 6;
    }
    else
    {
        void* value = *((void**)((uintptr_t)obj + 0x18));
        *((int32_t*)((uintptr_t)apNode + 0x68)) = 0;
        *((void**)((uintptr_t)apNode + 0x30)) = value;
        *((void**)((uintptr_t)obj + 0x18)) = apNode;
    }
}
}   // namespace ns_BSTBTreePolicy_DeleteNode_TESQuest

// @f4 0x1405f3550  bsmain/bspointerhandlemanager.h:383
namespace ns_BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_Destroy_TESQuest {
// Handle table entry: 16 bytes. The first word chains the free entries in bits 0-20, holds
// the generation of the handle that owns the entry in bits 21-25 and an in-use bit.
struct HandleEntry
{
    union
    {
        struct
        {
            uint32_t index : 21;
            uint32_t generation : 5;
            uint32_t allocated : 1;
            uint32_t reserved : 5;
        };
        uint32_t packed;
    };
    uint32_t unk04;     // 04
    void* object;       // 08
};

// Object a handle refers to: a virtual interface and a reference count word.
class NiRefObject
{
public:
    virtual void Unused();
    virtual void DeleteThis();

    long m_uiRefCount;  // 08
};

// The table the handles index into.
struct HandleTable
{
    volatile uint32_t lastFreed;        // 00
    volatile uint32_t freeListHead;     // 04
    BSSpinLock lock;            // 08
    HandleEntry entries[1];     // 10
};

extern HandleTable BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead;

void BSReadWriteLock_LockForWrite(BSSpinLock* lock);
void BSReadWriteLock_UnlockWrite(BSSpinLock* lock);
extern "C" long _InterlockedDecrement(long* value);

void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_Destroy_TESQuest(uint32_t* aHandle)
{
    if (*aHandle == 0)
        return;

    BSReadWriteLock_LockForWrite(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.lock);

    uint32_t id = *aHandle;
    uint32_t index = id & 0x1FFFFF;
    HandleEntry* entry = &BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.entries[index];

    if ((entry->packed & 0x04000000) != 0 && ((entry->packed ^ id) & 0x03E00000) == 0)
    {
        ((NiRefObject*)entry->object)->m_uiRefCount &= 0x3FF;

        NiRefObject* object = (NiRefObject*)entry->object;
        if (object != 0)
        {
            entry->object = 0;
            if ((_InterlockedDecrement(&object->m_uiRefCount) & 0x3FF) == 0)
                object->DeleteThis();
        }

        uint32_t head = BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.freeListHead;
        entry->allocated = 0;
        if (head == 0xFFFFFFFF)
        {
            BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.lastFreed = index;
        }
        else
        {
            BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.entries[BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.freeListHead].index = index;
        }

        entry->index = index;
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.freeListHead = index;
    }

    *aHandle = 0;
    BSReadWriteLock_UnlockWrite(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.lock);
}
}   // namespace ns_BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_Destroy_TESQuest

// @f4 0x1405f3670  bscore/BSTArray.inl:1452
namespace ns_BSTArray_SharedConditionCache_BSTArrayHeapAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_SharedConditionCache_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_SharedConditionCache_BSTArrayHeapAllocator_DestructItems

// @f4 0x1405f3680  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_QuestStatus()
{
}

// @f4 0x1405f3690  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_TESQuestEvent {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_TESQuestEvent()
{
}
}   // namespace ns_BSTArray_DestructItems_TESQuestEvent

// @f4 0x1405f36a0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BGSQuestInstanceText_BSTArrayHeapAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_BGSQuestInstanceText_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_BGSQuestInstanceText_BSTArrayHeapAllocator_DestructItems

// @f4 0x1405f36b0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_BGSQuestObjective_BSTArrayHeapAllocator_DestructItems()
{
}

// @f4 0x1405f36c0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_BGSScene_BSTArrayHeapAllocator_DestructItems()
{
}

// @f4 0x1405f36d0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_TESGlobal_BSTArrayHeapAllocator_DestructItems()
{
}

// @f4 0x1405f36e0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_TESQuest_BSScrapArrayAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_TESQuest_BSScrapArrayAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_TESQuest_BSScrapArrayAllocator_DestructItems

// @f4 0x1405f36f0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_TESQuestStage_BSTArrayHeapAllocator_DestructItems()
{
}

// @f4 0x1405f3700  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_TESTopic_BSTArrayHeapAllocator_DestructItems()
{
}

// @f4 0x1405f3710  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_TESCondition_BSScrapArrayAllocator_DestructItems()
{
}

// @f4 0x1405f3720  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_TESFile {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_TESFile()
{
}
}   // namespace ns_BSTArray_DestructItems_TESFile

// @f4 0x1405f3730  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BGSLocationReferenceIDArray_BSTArrayHeapAllocator_DestructItems {
extern void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator*);
extern void BSTArrayBase_dtor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (this->data) {
            BSTArrayHeapAllocator_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }

private:
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

class BGSLocation;
struct BGSLocationReferenceIDArray {
    BGSLocation* location;
    BSTArray<unsigned, BSTArrayHeapAllocator> referenceIDs;
};

template <>
// src: PC_PDB_2019 0x1405f3730
void BSTArray<BGSLocationReferenceIDArray, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount) {
    BGSLocationReferenceIDArray* next = static_cast<BGSLocationReferenceIDArray*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~BGSLocationReferenceIDArray();
}
}   // namespace ns_BSTArray_BGSLocationReferenceIDArray_BSTArrayHeapAllocator_DestructItems

// @f4 0x1405f37c0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BSTSmallArray_1 {
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);
void BSTArrayBase_dtor(void* arrayBase);

struct ArrayItem
{
    uint32_t flags;
    uint32_t unk04;
    void* data;
    uint32_t size;
    uint32_t unk14;
};

struct ArrayOwner
{
    ArrayItem* items;
};

void BSTArray_DestructItems_BSTSmallArray_1(ArrayOwner* owner, uint32_t aiStartIndex, uint32_t aiCount)
{
    ArrayItem* item = &owner->items[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        void* data;
        if (item->flags & 0x80000000)
            data = &item->data;
        else
            data = item->data;

        if (data != 0)
        {
            BSTSmallArrayHeapAllocatorCore_Deallocate(item);
            item->size = 0;
        }
        BSTArrayBase_dtor(&item->size);
        ++item;
    }
}
}   // namespace ns_BSTArray_DestructItems_BSTSmallArray_1

// @f4 0x1405f3840  shared/tesforms/character/TESQuest.cpp:516
namespace ns_TESQuest_DoGetAliasedRef {
struct SmallU32Arr {
    uint32_t capacity;
    uint32_t pad04;
    union {
        uint32_t* ptr;
        uint32_t inlineData[2];
    };
    uint32_t size;

    const uint32_t& GetFirst() const {
        return (capacity & 0x80000000u) ? inlineData[0] : ptr[0];
    }
};

class TESQuest;
extern "C" uint32_t* TESQuest_DoGetAliasedRef(const TESQuest* self, uint32_t* out, uint32_t aliasID);

class TESQuest {
    uint32_t GetAliasIndex(uint32_t aliasID) const;
public:
    uint8_t pad00[0xB8];
    SmallU32Arr* aliasHandles;

    friend struct HandleOut;
    friend uint32_t* TESQuest_DoGetAliasedRef(const TESQuest* self, uint32_t* out, uint32_t aliasID);
};

extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull;
extern "C" uint32_t hPlayer_2;

extern "C" uint32_t* TESQuest_DoGetAliasedRef(const TESQuest* self, uint32_t* out, uint32_t auiAliasID) {
    *out = BSUntypedPointerHandle_21_5_hNull;
    if (auiAliasID == 0xFFFFFFFEu) {
        *out = hPlayer_2;
        return out;
    }
    uint32_t idx = self->GetAliasIndex(auiAliasID);
    if (idx != 0xFFFFFFFFu) {
        const SmallU32Arr& arr = self->aliasHandles[idx];
        const uint32_t& ref = (arr.size > 0) ? arr.GetFirst() : BSUntypedPointerHandle_21_5_hNull;
        *out = ref;
    }
    return out;
}
}   // namespace ns_TESQuest_DoGetAliasedRef

// @f4 0x1405f39c0  shared/tesforms/character/TESQuest.cpp:909
extern void* pIOManager_2;
void QueuedPromoteReferencesTask_Finish(void*);
void IOManager_AddPostProcessTask(void*, void*);

void QueuedPromoteQuestTask_Finish(void* apArg1)
{
    QueuedPromoteReferencesTask_Finish(apArg1);
    IOManager_AddPostProcessTask(pIOManager_2, apArg1);
}

// @f4 0x1405f3af0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSDialogueBranch_BSTArray_TESQuest_2 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSDialogueBranch_BSTArray_TESQuest_2(ScatterTable24* table, ScatterEntry24* apTable, uint32_t aHashValue, const uint64_t* aKey)
{
    ScatterEntry24* result = NULL;
    if (apTable) {
        ScatterEntry24* entry = SlotFor(table, apTable, aHashValue);
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSDialogueBranch_BSTArray_TESQuest_2

// @f4 0x1405f3b50  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_TESQuest_2 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_TESQuest_2(ScatterTable24* table, ScatterEntry24* apTable, uint32_t aHashValue, const uint64_t* aKey)
{
    ScatterEntry24* result = NULL;
    if (apTable) {
        ScatterEntry24* entry = SlotFor(table, apTable, aHashValue);
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESQuest_2

// @f4 0x1405f3bb0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESQuest_TESFile_TESQuest_2 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESQuest_TESFile_TESQuest_2(ScatterTable24* table, ScatterEntry24* apTable, uint32_t aHashValue, const uint64_t* aKey)
{
    ScatterEntry24* result = NULL;
    if (apTable) {
        ScatterEntry24* entry = SlotFor(table, apTable, aHashValue);
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESQuest_TESFile_TESQuest_2

// @f4 0x1405f3c10  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BGSDialogueBranch {
void BSCRC32_GenerateCRC_uint64(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_BGSDialogueBranch(HashTable *table, const void **aKey, uint64_t *aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *aValue = found->value;

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSDialogueBranch

// @f4 0x1405f3cb0  bscore/BSTScatterTable.h:1133
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTableBase_GetAtImpl_BGSBaseAlias_uint(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *keyPtr, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *outVal = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}

// @f4 0x1405f3dd0  shared/tesforms/character/TESQuest.cpp:824
namespace ns_QueuedPromoteQuestTask_GetDescription {
extern "C" int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);
extern "C" char str_QueuedPromoteQuestTask_for_s_08X;

class TESQuest;
struct QueuedPromoteQuestTask {
    uint8_t unk00[0x78];
    TESQuest* pQuest;
};

extern "C" bool QueuedPromoteQuestTask_GetDescription(QueuedPromoteQuestTask* self, char* apDescription, uint32_t aiSize, uint32_t id)
{
    void* obj = self->pQuest;
    void** vtable = *reinterpret_cast<void***>(obj);
    uint32_t value = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 0x14);
    typedef const char* (__fastcall *GetNameFn)(void*);
    const char* name = reinterpret_cast<GetNameFn>(vtable[0x1d0 / 8])(obj);
    BSsprintf_char_uint64(apDescription, aiSize, &str_QueuedPromoteQuestTask_for_s_08X, name, value);
    return true;
}
}   // namespace ns_QueuedPromoteQuestTask_GetDescription

// @f4 0x1405f3ea0  shared/tesforms/character/TESQuest.h:728
extern "C" {
    extern uint64_t str_empty;
}

struct TargetStruct {
    uint8_t unk00[0x2b8];
    uint64_t unk2b8;
};

uint64_t TESQuest_GetFormEditorID(TargetStruct* self) {
    uint64_t rdx = self->unk2b8;
    uint64_t rax = (uint64_t)&str_empty;

    if (rdx >= 1) {
        rax = rdx;
    }

    return rax;
}

// @f4 0x1405f3ec0  shared/tesforms/character/TESQuest.h:726
namespace ns_TESQuest_GetFormEditorIDLength {
struct TESQuest
{
    uint8_t unknown000[0x2b8];
    const char* cFormEditorID_pString;
    uint16_t cFormEditorID_sLen;
};

uint64_t TESQuest_GetFormEditorIDLength(const TESQuest* object)
{
    uint16_t character = object->cFormEditorID_sLen;
    if (character == 0xffff)
        return strlen(object->cFormEditorID_pString);
    return character;
}
}   // namespace ns_TESQuest_GetFormEditorIDLength

// @f4 0x1405f3ef0  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_TESQuest_80_GetFormID {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class TESQuest;

const ENUM_FORM_ID kQUST = static_cast<ENUM_FORM_ID>(0x50);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<TESQuest, kQUST>*)
{
    return kQUST;
}
}   // namespace ns_ConcreteFormFactory_TESQuest_80_GetFormID

// @f4 0x1405f3f00  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_TESQuest_80_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_TESQuest_80_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_TESQuest_80_GetFormName

// @f4 0x1405f3f10  bscore/BSTArray.inl:865
namespace ns_BSTArray_BGSScene_BSTArrayHeapAllocator_GetIndex {
int64_t BSTArray_BGSScene_BSTArrayHeapAllocator_GetIndex(uintptr_t rcx, uintptr_t aWhere)
{
    int64_t a = *reinterpret_cast<int64_t*>(aWhere);
    int64_t b = *reinterpret_cast<int64_t*>(rcx);
    return (a - b) >> 3;
}
}   // namespace ns_BSTArray_BGSScene_BSTArrayHeapAllocator_GetIndex

// @f4 0x1405f3f20  shared/tesforms/character/TESQuestStage.h:223
namespace ns_TESQuestStageItem_GetIndex {
struct TESQuestStageItem {
    uint64_t objConditions;
    uint64_t m_pNextQuest;
    uint32_t LogEntry;
    uint8_t m_Data;
    uint8_t ucIndex;
    unsigned int GetIndex();
};

unsigned int TESQuestStageItem::GetIndex() {
    return ucIndex;
}
}   // namespace ns_TESQuestStageItem_GetIndex

// @f4 0x1405f3f30  shared/tesforms/character/TESQuestStage.h:111
namespace ns_TESQuestStage_GetKeepInstance {
struct TESQuestStage
{
    uint32_t TESQuestStage_GetKeepInstance() const;

    uint8_t unk00[0x1A];
    uint8_t unkBits : 3; // 0x1A
    uint8_t flag : 1;    // bit 3
};

// Returns flag bit 3.
uint32_t TESQuestStage::TESQuestStage_GetKeepInstance() const
{
    return flag;
}
}   // namespace ns_TESQuestStage_GetKeepInstance

// @f4 0x1405f3f40  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSDialogueBranch {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_BGSDialogueBranch(ScatterTable24* table, ScatterEntry24* apTable)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &apTable[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSDialogueBranch

// @f4 0x1405f3fa0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSBaseAlias_BSTArray {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_BGSBaseAlias_BSTArray(ScatterTable24* table, ScatterEntry24* apTable)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &apTable[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSBaseAlias_BSTArray

// @f4 0x1405f4000  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_TESQuest_TESFile {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_TESQuest_TESFile(ScatterTable24* table, ScatterEntry24* apTable)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &apTable[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TESQuest_TESFile

// @f4 0x1405f4090  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_TESQuest_80_46_5_GetObjectCategory {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class TESQuest;

const OBJECT_CATEGORY_TYPE kTESQuestObjectCategory = static_cast<OBJECT_CATEGORY_TYPE>(5);
typedef ConcreteObjectFormFactory<
    TESQuest, static_cast<ENUM_FORM_ID>(0x50),
    static_cast<OBJECT_TYPE>(46), kTESQuestObjectCategory> TESQuestObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_CATEGORY_TYPE GetObjectCategory(const TESQuestObjectFactory*)
{
    return kTESQuestObjectCategory;
}
}   // namespace ns_ConcreteObjectFormFactory_TESQuest_80_46_5_GetObjectCategory

// @f4 0x1405f40a0  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_TESQuest_80_46_5_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_TESQuest_80_46_5_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_TESQuest_80_46_5_GetObjectName

// @f4 0x1405f40b0  shared/formcomponents/TESForm.h:234
namespace ns_ConcreteObjectFormFactory_TESQuest_80_46_5_GetObjectType {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class TESQuest;

const OBJECT_TYPE kTESQuestObjectType = static_cast<OBJECT_TYPE>(46);
typedef ConcreteObjectFormFactory<
    TESQuest, static_cast<ENUM_FORM_ID>(0x50),
    kTESQuestObjectType, static_cast<OBJECT_CATEGORY_TYPE>(5)> TESQuestObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const TESQuestObjectFactory*)
{
    return kTESQuestObjectType;
}
}   // namespace ns_ConcreteObjectFormFactory_TESQuest_80_46_5_GetObjectType

// @f4 0x1405f40c0  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_BGSLocation {
// addr: 0x140cd2190
// src: reasoned name

struct Node {
    char pad[0x10];
    void* field10;
};

Node* BSTScatterTableKernel_GetOccupied_BGSLocation(Node* apStart, Node* apEnd)
{
    auto keepGoing = [](Node* c, Node* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(apStart, apEnd))
        apStart = (Node*)((char*)apStart + 0x18);
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_BGSLocation

// @f4 0x1405f40e0  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_BGSDialogueBranch {
// addr: 0x140cd2190
// src: reasoned name

struct Node {
    char pad[0x10];
    void* field10;
};

Node* BSTScatterTableKernel_GetOccupied_BGSDialogueBranch(Node* apStart, Node* apEnd)
{
    auto keepGoing = [](Node* c, Node* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(apStart, apEnd))
        apStart = (Node*)((char*)apStart + 0x18);
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_BGSDialogueBranch

// @f4 0x1405f4100  game/ai/PlayerCharacter.h:755
    struct PlayerCharacter { char m_pad[1];
    PlayerCharacter* GetQuestLog();
};
PlayerCharacter* PlayerCharacter::GetQuestLog() { return (PlayerCharacter*)(this + 0x7c8); }

// @f4 0x1405f4110  shared/tesforms/character/TESQuest.cpp:542
namespace ns_TESQuest_GetRefAliasAt {
struct BSFixedString
{
    const char* data;

    bool operator==(const BSFixedString& other) const
    {
        return data == other.data;
    }
};

extern BSFixedString BGSRefAlias_Type;
extern BSFixedString BGSRefAlias_CollType;

class BGSBaseAlias
{
public:
    virtual ~BGSBaseAlias();
    virtual void Save();
    virtual void Load();
    virtual const BSFixedString& GetTypeString() const;
};

class BGSRefAlias : public BGSBaseAlias
{
};

class TESQuest
{
public:
    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t strFullName_StringData_pData;
    uint64_t InstanceDataA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t FileOffsetA_pBuffer;
    uint64_t unk60;
    uint64_t unk68;
    BGSBaseAlias** pAliasesA;

    BGSRefAlias* GetRefAliasAt(unsigned int auiAliasIndex) const;
};

// src: PC_PDB_2019 0x1405f4110
BGSRefAlias* TESQuest::GetRefAliasAt(unsigned int auiAliasIndex) const
{
    BGSRefAlias* result = 0;
    BGSBaseAlias* alias = pAliasesA[auiAliasIndex];
    if (alias) {
        if (alias->GetTypeString() == BGSRefAlias_Type || alias->GetTypeString() == BGSRefAlias_CollType) {
            result = static_cast<BGSRefAlias*>(alias);
        }
    }
    return result;
}
}   // namespace ns_TESQuest_GetRefAliasAt

// @f4 0x1405f41d0  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_BGSDialogueBranch_Hash {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_BGSDialogueBranch_Hash(Context* context, Key** aKey)
{
    Handle handle;
    BSCRC32_GenerateCRC_uint64(&handle, *aKey, 0);
    return handle.value;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_BGSDialogueBranch_Hash

// @f4 0x1405f42c0  bscore/BSTSmallIndexScatterTable.h:271
namespace ns_BSTSmallIndexScatterTable_InitFrom_BGSBaseAlias {
// src: PC_PDB_2019 0x1405f42c0
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const
    {
        return static_cast<const T*>(this->data)[index];
    }
};

// src: RTTI
class TESQuest {
public:
    struct AliasesAccess; // src: PC_PDB_2019 0x1405f42c0
};

// src: RTTI and reasoned field names
class BGSBaseAlias {
public:
    virtual ~BGSBaseAlias();

    const char* aliasName;
    TESQuest* owningQuest;
    uint32_t aliasID;
};

// src: PC_PDB_2019 0x1405f42c0
struct BSTSmallIndexScatterTableUtil {
    static uint32_t ResizeTable(uint32_t*& table, uint32_t capacity, uint32_t requested);
    static void InitializeToUnoccupied(uint32_t* table, uint32_t capacity);
};

extern uint32_t BSTSmallIndexScatterTableUtil_uiInvalidTableA[];

template <class Container, class Access>
struct BSTSmallIndexScatterTableTraits {
    typedef Container ContainerType;
};

// src: PC_PDB_2019 0x1405f42c0 and reasoned field names
template <class Traits>
class BSTSmallIndexScatterTable {
public:
    void InitFrom(const typename Traits::ContainerType& arContainer, unsigned short ausContainerSize);

private:
    const typename Traits::ContainerType* container;
    uint32_t* entries;
    uint32_t capacity;
    uint32_t mask;
    uint32_t freeCount;
    uint32_t freeIndex;
};

typedef BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator> AliasArray;
typedef BSTSmallIndexScatterTableTraits<AliasArray, TESQuest::AliasesAccess> AliasTableTraits;

// src: PC_PDB_2019 0x1405f42c0
template <>
void BSTSmallIndexScatterTable<AliasTableTraits>::InitFrom(const AliasArray& arContainer, unsigned short ausContainerSize)
{
    if (ausContainerSize) {
        capacity = BSTSmallIndexScatterTableUtil::ResizeTable(entries, capacity, ausContainerSize);
        freeCount = capacity;
        mask = capacity - 1;
        freeIndex = mask;
        for (uint32_t i = 0; i < ausContainerSize; ++i) {
            const BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>& aliases = arContainer;
            const uint32_t bucketMask = mask;
            uint32_t hash = aliases[i]->aliasID & bucketMask;
            uint32_t* slot = &entries[hash];
            if (entries[hash] == 0xFFFFFFFF) {
                *slot = (i << 16) | 0xFFFF;
                --freeCount;
            } else if (freeCount) {
                do {
                    freeIndex = (freeIndex - 1) & bucketMask;
                } while (entries[freeIndex] != 0xFFFFFFFF);
                uint32_t freeIdx = freeIndex;
                uint32_t other = *slot;
                uint32_t otherHash = aliases[other >> 16]->aliasID & bucketMask;
                if (otherHash == hash) {
                    entries[freeIdx] = (i << 16) | (other & 0xFFFF);
                    entries[hash] = (entries[hash] & 0xFFFF0000) | freeIdx;
                } else {
                    uint32_t prev = otherHash;
                    uint32_t next = entries[prev] & 0xFFFF;
                    while (next != hash) {
                        prev = next;
                        next = entries[next] & 0xFFFF;
                    }
                    entries[freeIdx] = other;
                    entries[prev] = (entries[prev] & 0xFFFF0000) | freeIdx;
                    entries[hash] = (i << 16) | 0xFFFF;
                }
                --freeCount;
            }
        }
    } else if (entries != BSTSmallIndexScatterTableUtil_uiInvalidTableA) {
        BSTSmallIndexScatterTableUtil::InitializeToUnoccupied(entries, capacity);
    }
}
}   // namespace ns_BSTSmallIndexScatterTable_InitFrom_BGSBaseAlias

// @f4 0x1405f4480  bscore/BSTSmallIndexScatterTable.h:271
namespace ns_BSTSmallIndexScatterTable_InitFrom_BGSQuestObjective {
struct Objective {
    uint8_t pad0[0x1c];
    uint16_t hashKey;
};

struct ObjectiveArray {
    Objective** data;
};

extern unsigned char BSTSmallIndexScatterTableUtil_uiInvalidTableA[];
extern "C" {
void BSTSmallIndexScatterTableUtil_InitializeToUnoccupied(uint32_t*, uint32_t);
uint32_t BSTSmallIndexScatterTableUtil_ResizeTable(uint32_t**, uint32_t, uint32_t);
}

struct ScatterTable {
    uint8_t pad0[0x8];
    uint32_t* pTable;
    uint32_t uiSize;
    uint32_t uiMask;
    uint32_t uiFree;
    uint32_t uiLastFree;

    void BSTSmallIndexScatterTable_InitFrom_BGSQuestObjective(const ObjectiveArray& arContainer, uint16_t ausContainerSize);
};

void ScatterTable::BSTSmallIndexScatterTable_InitFrom_BGSQuestObjective(const ObjectiveArray& arContainer, uint16_t ausContainerSize) {
    if (ausContainerSize != 0) {
        uint32_t newSize = BSTSmallIndexScatterTableUtil_ResizeTable(&pTable, uiSize, ausContainerSize);
        uiSize = newSize;
        uiFree = newSize;
        uiMask = newSize - 1;
        uiLastFree = newSize - 1;

        for (uint32_t i = 0; i < ausContainerSize; ++i) {
            uint32_t bucket = arContainer.data[i]->hashKey & uiMask;
            if (pTable[bucket] == 0xffffffff) {
                pTable[bucket] = (i << 16) | 0xffff;
                --uiFree;
            } else if (uiFree != 0) {
                do {
                    uiLastFree = (uiLastFree - 1) & uiMask;
                } while (pTable[uiLastFree] != 0xffffffff);

                uint32_t freeIdx = uiLastFree;
                uint32_t existing = pTable[bucket];
                uint32_t existingBucket = arContainer.data[existing >> 16]->hashKey & uiMask;
                if (existingBucket == bucket) {
                    pTable[freeIdx] = (existing & 0xffff) | (i << 16);
                    pTable[bucket] = (pTable[bucket] & 0xffff0000) | freeIdx;
                } else {
                    uint32_t cur = existingBucket;
                    uint32_t next = pTable[cur] & 0xffff;
                    while (next != bucket) {
                        cur = next;
                        next = pTable[cur] & 0xffff;
                    }
                    pTable[freeIdx] = existing;
                    pTable[cur] = (pTable[cur] & 0xffff0000) | freeIdx;
                    pTable[bucket] = (i << 16) | 0xffff;
                }
                --uiFree;
            }
        }
    } else if (pTable != (uint32_t*)BSTSmallIndexScatterTableUtil_uiInvalidTableA) {
        BSTSmallIndexScatterTableUtil_InitializeToUnoccupied(pTable, uiSize);
    }
}
}   // namespace ns_BSTSmallIndexScatterTable_InitFrom_BGSQuestObjective

// @f4 0x1405f4640  bscore/BSTSmallIndexScatterTable.h:271
namespace ns_BSTSmallIndexScatterTable_InitFrom_TESQuestStage {
// src: PC_PDB_2019 0x1405f4640
// void BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<TESQuestStage*,BSTArrayHeapAllocator>,
//     TESQuest::ListStagesAccess> >::InitFrom(const BSTArray<TESQuestStage*,BSTArrayHeapAllocator>& arContainer,
//     unsigned short ausContainerSize) (Shared/TESForms/Character/TESQuest.cpp): rebuilds the quest's stage lookup
// table for the first ausContainerSize stages, or clears it when there are none.

// src: PC_PDB_2019 (BSTArray<T, Allocator>, reduced)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](unsigned int auiIndex) const { return ((T*)this->data)[auiIndex]; }
};

// src: PC_PDB_2019 (TESQuestStage, reduced)
class TESQuestStage
{
public:
    char unk00[0x18];
    unsigned short usIndex;   // 18 (reasoned name: the stage number)
};

class TESQuest
{
public:
    // src: PC_PDB_2019 (TESQuest::ListStagesAccess): reads a stage's key out of the quest's stage list.
    struct ListStagesAccess
    {
        static unsigned int GetKey(const BSTArray<TESQuestStage*, BSTArrayHeapAllocator>& arContainer, unsigned int auiIndex)
        {
            return arContainer[auiIndex]->usIndex;
        }
    };
};

// src: PC_PDB_2019 (BSTSmallIndexScatterTableUtil)
struct BSTSmallIndexScatterTableUtil
{
    static void InitializeToUnoccupied(unsigned int* apTable, unsigned int auiSize);
    static unsigned int ResizeTable(unsigned int*& arpTable, unsigned int auiOldSize, unsigned int auiNewSize);
};

// The shared table every empty BSTSmallIndexScatterTable points at.
extern unsigned int BSTSmallIndexScatterTableUtil_uiInvalidTableA[];

// src: PC_PDB_2019 (BSTSmallIndexScatterTableTraits<Container, Access>)
template <class Container, class Access>
struct BSTSmallIndexScatterTableTraits
{
    typedef Container ContainerType;
    typedef Access AccessType;
};

// src: PC_PDB_2019 (BSTSmallIndexScatterTable<Traits>): buckets hold the item index in the high 16 bits and the
// next bucket of the chain in the low 16 bits; 0xffffffff marks an unoccupied bucket.
template <class Traits>
class BSTSmallIndexScatterTable
{
public:
    typedef typename Traits::ContainerType ContainerType;
    typedef typename Traits::AccessType AccessType;

    enum
    {
        UNOCCUPIED = 0xffffffff,
        INDEX_END = 0xffff
    };

    // InitFrom (named by its address here)
    void InitFrom(const ContainerType& arContainer, unsigned short ausContainerSize);

private:
    bool BaseInsert(unsigned int auiIndex, const ContainerType& arContainer)
    {
        unsigned int uiMask = this->uiMask;
        unsigned int uiBucket = AccessType::GetKey(arContainer, auiIndex) & uiMask;
        unsigned int* pEntry = &pTable[uiBucket];
        if (*pEntry == UNOCCUPIED) {
            *pEntry = (auiIndex << 16) | INDEX_END;
            --uiFree;
            return true;
        }
        if (uiFree == 0)
            return false;

        do {
            uiLastFree = (uiLastFree - 1) & uiMask;
        } while (pTable[uiLastFree] != UNOCCUPIED);
        unsigned int uiFreeBucket = uiLastFree;

        unsigned int uiOccupant = *pEntry;
        unsigned int uiOccupantBucket = AccessType::GetKey(arContainer, uiOccupant >> 16) & uiMask;
        if (uiOccupantBucket == uiBucket) {
            pTable[uiFreeBucket] = (auiIndex << 16) | (uiOccupant & INDEX_END);
            pTable[uiBucket] = (pTable[uiBucket] & 0xffff0000) | uiFreeBucket;
        } else {
            unsigned int uiPrev = uiOccupantBucket;
            unsigned int uiNext;
            while ((uiNext = pTable[uiPrev] & INDEX_END) != uiBucket)
                uiPrev = uiNext;
            pTable[uiFreeBucket] = uiOccupant;
            pTable[uiPrev] = (pTable[uiPrev] & 0xffff0000) | uiFreeBucket;
            pTable[uiBucket] = (auiIndex << 16) | INDEX_END;
        }
        --uiFree;
        return true;
    }

    void* pTraits;              // 00
    unsigned int* pTable;       // 08
    unsigned int uiSize;        // 10
    unsigned int uiMask;        // 14
    unsigned int uiFree;        // 18
    unsigned int uiLastFree;    // 1c
};

template <class Traits>
void BSTSmallIndexScatterTable<Traits>::InitFrom(const ContainerType& arContainer, unsigned short ausContainerSize)
{
    if (ausContainerSize) {
        uiSize = BSTSmallIndexScatterTableUtil::ResizeTable(pTable, uiSize, ausContainerSize);
        uiFree = uiSize;
        uiMask = uiSize - 1;
        uiLastFree = uiSize - 1;
        for (unsigned int i = 0; i < ausContainerSize; ++i)
            BaseInsert(i, arContainer);
    } else if (pTable != BSTSmallIndexScatterTableUtil_uiInvalidTableA) {
        BSTSmallIndexScatterTableUtil::InitializeToUnoccupied(pTable, uiSize);
    }
}

template void BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<TESQuestStage*, BSTArrayHeapAllocator>,
                                                                       TESQuest::ListStagesAccess> >::InitFrom(
    const BSTArray<TESQuestStage*, BSTArrayHeapAllocator>& arContainer, unsigned short ausContainerSize);
}   // namespace ns_BSTSmallIndexScatterTable_InitFrom_TESQuestStage

// @f4 0x1405f4800  bscore/BSTArray.inl:1486
extern const char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView* view, uint32_t index, uint32_t width);

void BSTArray_BGSLocation_BSScrapArrayAllocator_InitialReserve(void* self, uint32_t index)
{
    DispatchView view = { BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x18, &view, index, 8);
}

// @f4 0x1405f48a0  bscore/BSTArray.inl:745
namespace ns_BSTArray_BGSQuestObjective_BSTArrayHeapAllocator_Insert {
// Array object: the allocator (block pointer and capacity) followed by the element count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* block, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool BSTArray_BGSQuestObjective_BSTArrayHeapAllocator_Insert(ItemArray* array, uint32_t aiIndex, void* const* aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool grown = BSTArrayBase_InsertUninitialized(&array->base, functor, array->allocator.data, array->allocator.capacity, aiIndex, sizeof(void*));
    if (grown) {
        void** element = static_cast<void**>(array->allocator.data) + aiIndex;
        if (element != nullptr) {
            *element = *aValue;
        }
    }
    return grown;
}
}   // namespace ns_BSTArray_BGSQuestObjective_BSTArrayHeapAllocator_Insert

// @f4 0x1405f4910  bscore/BSTArray.inl:1024
namespace ns_BSTArray_BGSQuestObjective_BSTArrayHeapAllocator_InsertUninitialized {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_BGSQuestObjective_BSTArrayHeapAllocator_InsertUninitialized(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_BGSQuestObjective_BSTArrayHeapAllocator_InsertUninitialized(uint32_t aiIndex)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, aiIndex, 8);
}
}   // namespace ns_BSTArray_BGSQuestObjective_BSTArrayHeapAllocator_InsertUninitialized

// @f4 0x1405f4950  shared/tesforms/character/BGSLocAlias.h:52
namespace ns_BGSLocAlias_IsLocAlias_TESQuest {
extern "C" void* BGSLocAlias_Type;

struct VTable {
    void* pTraits;
    void* VTMethods_Data_Data;
    void* VTMethods_Data_Size;
    void* (*getType)(void*);
};

struct BGSBaseAlias {
    VTable* vtable;
};

extern "C" void* BGSLocAlias_IsLocAlias_TESQuest(BGSBaseAlias* apBase)
{
    void* result = nullptr;
    if (apBase != nullptr) {
        void* type = apBase->vtable->getType(apBase);
        if (*reinterpret_cast<void**>(type) == BGSLocAlias_Type) {
            result = apBase;
        }
    }
    return result;
}
}   // namespace ns_BGSLocAlias_IsLocAlias_TESQuest

// @f4 0x1405f4990  shared/tesforms/character/BGSRefCollectionAlias.h:45
namespace ns_BGSRefCollectionAlias_IsRefCollectionAlias_TESQuest {
extern "C" void* BGSRefAlias_CollType;

struct VTable {
    void* pTraits;
    void* VTMethods_Data_Data;
    void* VTMethods_Data_Size;
    void* (*getType)(void*);
};

struct BGSBaseAlias {
    VTable* vtable;
};

extern "C" void* BGSRefCollectionAlias_IsRefCollectionAlias_TESQuest(BGSBaseAlias* apBase)
{
    void* result = nullptr;
    if (apBase != nullptr) {
        void* type = apBase->vtable->getType(apBase);
        if (*reinterpret_cast<void**>(type) == BGSRefAlias_CollType) {
            result = apBase;
        }
    }
    return result;
}
}   // namespace ns_BGSRefCollectionAlias_IsRefCollectionAlias_TESQuest

// @f4 0x1405f4b60  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSTEventSink_QuestStatus_Event_BSTArrayHeapAllocator_MoveItems {
struct BSTEventSinkQuestStatus_Event;  // BSTEventSink<QuestStatus::Event>

// BSTArray<BSTEventSink<QuestStatus::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkQuestStatus_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkQuestStatus_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkQuestStatus_Event*));
}
}   // namespace ns_BSTArray_BSTEventSink_QuestStatus_Event_BSTArrayHeapAllocator_MoveItems

// @f4 0x1405f4b90  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_TESQuestEvent {
struct BSTEventSinkTESQuestEvent_Event;  // BSTEventSink<TESQuestEvent::Event>

// BSTArray<BSTEventSink<TESQuestEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkTESQuestEvent_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkTESQuestEvent_Event*));
}
}   // namespace ns_BSTArray_MoveItems_TESQuestEvent

// @f4 0x1405f4bc0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BGSLocation_BSScrapArrayAllocator_MoveItems {
extern "C" {
    void BSTArrayBase_MoveItems(BSTArrayBase* self, void* param_rdx, uint32_t param_r8, uint32_t param_r9, uint32_t param_rsp_20, uint32_t param_rsp_28);
}

void BSTArray_BGSLocation_BSScrapArrayAllocator_MoveItems(BSTArrayBase* self, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    void* param_rax = self;
    void* param_rdx_deref = *(void**)((uint8_t*)param_rax + 8);

    uint32_t stack_28 = 8;
    uint32_t stack_20 = aiCount;
    uint32_t arg_r8 = aiSrcIndex;
    uint32_t arg_rdx = aiDestIndex;

    BSTArrayBase_MoveItems(
        (BSTArrayBase*)((uint8_t*)self + 0x18),
        param_rdx_deref,
        arg_rdx,
        arg_r8,
        stack_20,
        stack_28
    );
}
}   // namespace ns_BSTArray_BGSLocation_BSScrapArrayAllocator_MoveItems

// @f4 0x1405f4bf0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BGSQuestInstanceText_BSTArrayHeapAllocator_MoveItems {
struct BGSQuestInstanceText;  // BGSQuestInstanceText

// BSTArray<BGSQuestInstanceText*, BSTArrayHeapAllocator>
struct BGSQuestInstanceTextPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSQuestInstanceTextPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BGSQuestInstanceText*));
}
}   // namespace ns_BSTArray_BGSQuestInstanceText_BSTArrayHeapAllocator_MoveItems

// @f4 0x1405f4c20  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BGSScene_BSTArrayHeapAllocator_MoveItems {
struct BGSScene;  // BGSScene

// BSTArray<BGSScene*, BSTArrayHeapAllocator>
struct BGSScenePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSScenePtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BGSScene*));
}
}   // namespace ns_BSTArray_BGSScene_BSTArrayHeapAllocator_MoveItems

// @f4 0x1405f4c50  bscore/BSTArray.inl:1478
namespace ns_BSTArray_TESGlobal_BSTArrayHeapAllocator_MoveItems {
struct TESGlobal;  // TESGlobal

// BSTArray<TESGlobal*, BSTArrayHeapAllocator>
struct TESGlobalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void TESGlobalPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(TESGlobal*));
}
}   // namespace ns_BSTArray_TESGlobal_BSTArrayHeapAllocator_MoveItems

// @f4 0x1405f4c80  bscore/BSTArray.inl:1478
namespace ns_BSTArray_TESTopic_BSTArrayHeapAllocator_MoveItems {
struct TESTopic;  // TESTopic

// BSTArray<TESTopic*, BSTArrayHeapAllocator>
struct TESTopicPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void TESTopicPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(TESTopic*));
}
}   // namespace ns_BSTArray_TESTopic_BSTArrayHeapAllocator_MoveItems

// @f4 0x1405f4cb0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_UNLOADED_NPC_DATA_BSTArrayHeapAllocator_MoveItems {
struct Anonymous_namespace_UNLOADED_NPC_DATA;  // `anonymous_namespace'::UNLOADED_NPC_DATA

// BSTArray<`anonymous_namespace'::UNLOADED_NPC_DATA, BSTArrayHeapAllocator>
struct Anonymous_namespace_UNLOADED_NPC_DATAArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void Anonymous_namespace_UNLOADED_NPC_DATAArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 32  /* sizeof(`anonymous_namespace'::UNLOADED_NPC_DATA) */);
}
}   // namespace ns_BSTArray_UNLOADED_NPC_DATA_BSTArrayHeapAllocator_MoveItems

// @f4 0x1405f4ce0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_TESObjectREFR_4 {
extern "C" void BSTArrayBase_MoveItems(BSTArrayBase* self, void* items, uint32_t destIndex, uint32_t srcIndex, uint32_t count, uint32_t itemSize);

struct Array {
    uint32_t flags;
    uint32_t pad04;
    void* data;
    BSTArrayBase base;
};

extern "C" void BSTArray_MoveItems_BSPointerHandle(Array* self, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    void* items;
    if ((self->flags & 0x80000000U) != 0) {
        items = &self->data;
    } else {
        items = self->data;
    }
    BSTArrayBase_MoveItems(&self->base, items, aiDestIndex, aiSrcIndex, aiCount, 4);
}
}   // namespace ns_BSTArray_MoveItems_TESObjectREFR_4

// @f4 0x1405f4d20  bscore/bstbtree.h:952
// Copies a run of elements to the destination, then the matching run seven elements further on.
void BSTBTreePolicy_MoveToNode_TESQuest(uint64_t* destination, uint32_t destinationIndex, const uint64_t* source, uint32_t sourceIndex, uint32_t count)
{
    if (count != 0) {
        size_t bytes = count * sizeof(uint64_t);
        size_t to = destinationIndex;
        size_t from = sourceIndex;
        memcpy_s(&destination[to], bytes, &source[from], bytes);
        memcpy_s(&destination[to + 7], bytes, &source[from + 7], bytes);
    }
}

// @f4 0x1405f4da0  bscore/bstbtree.h:1100
namespace ns_BSTBTreePolicy_NewNode_TESQuest {
// BSTObjectArenaScrapAlloc::Allocate  // src: PDB 1.10.155
void* BSTObjectArenaScrapAlloc_Allocate(void* arena, unsigned int size);

// BSTScrapSet<TESQuest const *>::Entry  // src: PDB 1.10.155
struct QuestScrapEntry
{
    const void* Elem;
};

// BSTBTreePolicy<...>::Node  // src: PDB 1.10.155
struct QuestBTreeNode
{
    QuestScrapEntry Entries[6];
    QuestBTreeNode* pNodes[7];
    unsigned int uiUsedEntries;
};

// BSTBTreePolicy<...>  // src: PDB 1.10.155
struct QuestBTreePolicy
{
    void* pScrapHeap;
    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
    QuestBTreeNode* pRoot;
    QuestBTreeNode* pAvailNodes;
};

// BSTBTreePolicy<TESQuest const *,TESQuest const *,BSTScrapSet<TESQuest const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::NewNode  // src: PDB 1.10.155
QuestBTreeNode* BSTBTreePolicy_NewNode_TESQuest(QuestBTreePolicy* apPolicy)
{
    QuestBTreeNode* result = apPolicy->pAvailNodes;
    if (result != nullptr)
    {
        apPolicy->pAvailNodes = result->pNodes[0];
    }
    else
    {
        result = (QuestBTreeNode*)BSTObjectArenaScrapAlloc_Allocate(apPolicy, 0x80);
        apPolicy->uiAllocatedSize += 6;
    }
    result->pNodes[0] = nullptr;
    result->uiUsedEntries = 0;
    return result;
}
}   // namespace ns_BSTBTreePolicy_NewNode_TESQuest

// @f4 0x1405f4df0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSDialogueBranch {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSDialogueBranch()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSDialogueBranch

// @f4 0x1405f4e00  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_TESQuest_TESFile {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_TESQuest_TESFile()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_TESQuest_TESFile

// @f4 0x1405f4e10  bscore/bstevent.h:207
namespace ns_BSTEventSource_QuestStatus_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_QuestStatus_Event_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_QuestStatus_Event_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_QuestStatus_Event_Notify

// @f4 0x1405f5110  bscore/bstevent.h:207
namespace ns_BSTEventSource_TESQuestEvent_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1405f5110Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown1405f5110Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent1405f5110;
class Unknown1405f5110;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink1405f5110 {
public:
    virtual ~UnknownSink1405f5110();
    virtual int ProcessEvent(const UnknownEvent1405f5110* event, Unknown1405f5110* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown1405f5110 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink1405f5110*> sinks;
    BSTArray<UnknownSink1405f5110*> pendingRegisters;
    BSTArray<UnknownSink1405f5110*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_TESQuestEvent_Event_Notify(const UnknownEvent1405f5110* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown1405f5110::BSTEventSource_TESQuestEvent_Event_Notify(const UnknownEvent1405f5110* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_TESQuestEvent_Event_Notify

// @f4 0x1405f5410  shared/tesforms/character/TESQuest.cpp:690
namespace ns_TESQuest_OnLocAliasRemoved {
class BGSLocation
{
public:
    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint32_t iFormFlags;
    uint32_t formID;
};

class BGSLocAlias
{
public:
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t uiAliasID;
    uint32_t flags;
};

struct Entry_1405f5410
{
    uint32_t key;
    uint32_t value;
    Entry_1405f5410* next;
};

struct ScatterTable_1405f5410;

extern Entry_1405f5410* TESQuest_ReservedFormMap_pTable;

class TESQuest
{
private:
    // src: PC_PDB_2019 0x1405f5410
    void OnLocAliasRemoved(BGSLocation* apLoc, BGSLocAlias const& arAlias);
};

extern uint32_t TESQuest_ReservedFormMap_uiSize;
extern uint32_t TESQuest_ReservedFormMap_uiFree;
extern Entry_1405f5410* TESQuest_ReservedFormMap_pTerminator;
extern ScatterTable_1405f5410 TESQuest_ReservedFormMap_at_8;

void BSCRC32_GenerateCRC_2(uint32_t& crc, uint32_t value, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSAnimationSubGraphDataSingleton(ScatterTable_1405f5410* table, Entry_1405f5410* entries,
                   uint32_t hash, uint32_t* key, uint32_t* value, uint32_t* crc);
void BSTScatterTableBase_Rehash_BGSAnimationSubGraphDataSingleton(ScatterTable_1405f5410* table);
void BGSBaseAlias_UpdateLinkedAliases(BGSLocAlias* alias);


void TESQuest::OnLocAliasRemoved(BGSLocation* apLoc,
                                 BGSLocAlias const& alias)
{
    if ((alias.flags & 1) != 0 && apLoc != 0)
    {
        uint32_t formID = apLoc->formID;
        uint32_t crcFirst;
        uint32_t count = 0;
        uint32_t uicount;
        uint32_t key[1];
        uint32_t crcSecond[1];

        BSCRC32_GenerateCRC_2(crcFirst, formID, 0);

        Entry_1405f5410* entries = TESQuest_ReservedFormMap_pTable;
        if (entries != 0)
        {
            Entry_1405f5410* entry = entries + ((TESQuest_ReservedFormMap_uiSize - 1) & crcFirst);
            if (entry != 0 && entry->next != 0)
            {
                Entry_1405f5410* sentinel = TESQuest_ReservedFormMap_pTerminator;
                while (entry->key != formID)
                {
                    entry = entry->next;
                    if (entry == 0)
                        break;
                    if (entry != sentinel)
                        continue;
                    entry = 0;
                    break;
                }
                Entry_1405f5410* matched = entry;
                if (matched != 0)
                    count = (&matched->value)[0];
            }
        }
        --count;
        uicount = count;

        if (count == 0)
        {
            formID = apLoc->formID;
            BSCRC32_GenerateCRC_2(crcFirst, formID, 0);
            Entry_1405f5410* entries = TESQuest_ReservedFormMap_pTable;
            if (entries != 0)
            {
                Entry_1405f5410* entry = entries + ((TESQuest_ReservedFormMap_uiSize - 1) & crcFirst);
                if (entry->next != 0)
                {
                    Entry_1405f5410* sentinel = TESQuest_ReservedFormMap_pTerminator;
                    Entry_1405f5410* previous = 0;
                    while (entry->key != formID)
                    {
                        previous = entry;
                        entry = entry->next;
                        if (entry != sentinel)
                            continue;
                        goto done;
                    }
                    Entry_1405f5410* next = entry->next;
                    if (next == sentinel)
                    {
                        if (previous != 0)
                            (&previous->next)[0] = sentinel;
                        (&entry->next)[0] = 0;
                        ++TESQuest_ReservedFormMap_uiFree;
                    }
                    else
                    {
                        (&entry->next)[0] = 0;
                        memcpy_s(entry, sizeof(Entry_1405f5410), next,
                                 sizeof(Entry_1405f5410));
                        (&next->next)[0] = 0;
                        ++TESQuest_ReservedFormMap_uiFree;
                    }
                }
                done: ;
            }
        }
        else
        {
            key[0] = apLoc->formID;
            BSCRC32_GenerateCRC_2(crcSecond[0], key[0], 0);
            uint32_t hash = crcSecond[0];
            for (;;)
            {
                if (BSTScatterTableKernel_SetAt_BGSAnimationSubGraphDataSingleton(&TESQuest_ReservedFormMap_at_8, TESQuest_ReservedFormMap_pTable, hash, key, &uicount, &crcFirst))
                    break;
                BSTScatterTableBase_Rehash_BGSAnimationSubGraphDataSingleton(&TESQuest_ReservedFormMap_at_8);
            }
        }
    }
    BGSBaseAlias_UpdateLinkedAliases(const_cast<BGSLocAlias*>(&alias));
}
}   // namespace ns_TESQuest_OnLocAliasRemoved

// @f4 0x1405f5630  shared/tesforms/character/TESQuest.cpp:917
namespace ns_QueuedPromoteQuestTask_PostProcess {
class TESQuest;

void TESQuest_FinishedLoadingQuestReferences(TESQuest* quest);  // promotes the quest's queued data

// src: RTTI .?AVQueuedPromoteQuestTask@@; slot 6 of its vtable runs the task. Its real name is not known yet.
class QueuedPromoteQuestTask {
public:
    virtual void QueuedPromoteQuestTask_PostProcess();  // vtable slot 6

    uint64_t iKey;
    uint64_t pLeft;
    uint64_t pRight;
    uint64_t ppRoot;
    uint64_t uiParentAndBlack;
    uint32_t iRefCount;
    uint32_t state;  // 34
    uint64_t unk38;
    uint64_t RefDataArray_pBuffer;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t PromotedRefsArray_pBuffer;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t pOwner;
    TESQuest* quest;  // 78
};

// Promotes the quest unless the task is in state 6.
void QueuedPromoteQuestTask::QueuedPromoteQuestTask_PostProcess()
{
    if (state != 6) {
        TESQuest_FinishedLoadingQuestReferences(quest);
    }
}
}   // namespace ns_QueuedPromoteQuestTask_PostProcess

// @f4 0x1405f5650  shared/tesforms/character/BGSBaseAlias.h:100
namespace ns_BGSBaseAlias_QActorsOnly {
struct BGSBaseAlias
{
    uint32_t BGSBaseAlias_QActorsOnly() const;

    uint8_t unk00[0x1C];
    uint32_t unkBits : 18; // 0x1C
    uint32_t flag : 1;    // bit 18
};

// Returns flag bit 18.
uint32_t BGSBaseAlias::BGSBaseAlias_QActorsOnly() const
{
    return flag;
}
}   // namespace ns_BGSBaseAlias_QActorsOnly

// @f4 0x1405f5660  shared/tesforms/character/TESQuest.h:326
namespace ns_TESQuest_QAddIdleToHello {
// An object with packed flags at +0xf4.  src: reasoned name
struct TESQuest {
    char unknown000[0xf4];
    uint16_t data_usFlags;

    uint32_t TESQuest_QAddIdleToHello() const;
};

// The 1-bit field at bit 2.
uint32_t TESQuest::TESQuest_QAddIdleToHello() const
{
    return (data_usFlags >> 2) & 1;
}
}   // namespace ns_TESQuest_QAddIdleToHello

// @f4 0x1405f5670  shared/tesforms/character/BGSRefAlias.h:233
struct BGSRefAlias {
    uint64_t unk00;
    uint64_t AliasName;
    uint64_t pOwningQuest;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t FillData_iData1;
    uint64_t FillData_iData2;
    uint64_t FillData_iData3;
    TESCondition* pConditions;
    TESCondition* QAliasConditions();
};

TESCondition* BGSRefAlias::QAliasConditions() {
    return pConditions;
}

// @f4 0x1405f5680  bscore/BSTArray.inl:367
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1405f5680 {
    uint8_t unknown0[8];
    int value;
};

// Reads the value through argument 1.
int BSTArray_UNLOADED_NPC_DATA_BSTArrayHeapAllocator_QAllocSize(Owner_1405f5680* p) { return p->value; }

// @f4 0x1405f5690  bscore/BSTArray.inl:367
unsigned int BSTArray_QAllocSize_BSTSmallArrayHeapAllocator(const unsigned int* value)
{
    return *value & 0x7fffffff;
}

// @f4 0x1405f56a0  bscore/BSTSmallArray.inl:28
unsigned int BSTSmallArrayHeapAllocator_4_QAllocSize(const unsigned int* value)
{
    return *value & 0x7fffffff;
}

// @f4 0x1405f56b0  shared/tesforms/character/BGSBaseAlias.h:98
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskWordAt1EBy1(const uint16_t* fields) {
    return static_cast<uint32_t>(fields[15]) & 0x1;
}

// @f4 0x1405f56c0  shared/tesforms/character/BGSBaseAlias.h:86
namespace ns_BGSBaseAlias_QAllowDead {
struct BGSBaseAlias
{
    uint32_t BGSBaseAlias_QAllowDead() const;

    uint8_t unk00[0x1C];
    uint32_t unkBits : 4; // 0x1C
    uint32_t flag : 1;    // bit 4
};

// Returns flag bit 4.
uint32_t BGSBaseAlias::BGSBaseAlias_QAllowDead() const
{
    return flag;
}
}   // namespace ns_BGSBaseAlias_QAllowDead

// @f4 0x1405f56d0  shared/tesforms/character/BGSBaseAlias.h:94
struct Object_1405f56d0
{
    uint32_t BGSBaseAlias_QAllowDestroyed() const;

    uint8_t unk00[0x1C];
    uint32_t unkBits : 12; // 0x1C
    uint32_t flag : 1;    // bit 12
};

// Returns flag bit 12.
uint32_t Object_1405f56d0::BGSBaseAlias_QAllowDestroyed() const
{
    return flag;
}

// @f4 0x1405f56e0  shared/tesforms/character/BGSBaseAlias.h:87
namespace ns_BGSBaseAlias_QAllowDisabled {
struct BGSBaseAlias
{
    uint32_t BGSBaseAlias_QAllowDisabled() const;

    uint8_t unk00[0x1C];
    uint32_t unkBits : 7; // 0x1C
    uint32_t flag : 1;    // bit 7
};

// Returns flag bit 7.
uint32_t BGSBaseAlias::BGSBaseAlias_QAllowDisabled() const
{
    return flag;
}
}   // namespace ns_BGSBaseAlias_QAllowDisabled

// @f4 0x1405f56f0  shared/tesforms/character/BGSBaseAlias.h:93
struct FlagHolder {
    uint8_t unk00[0x1c];
    uint32_t flags;  // 1C

    uint32_t BGSBaseAlias_QAllowReserved() const;
};

// Returns bit 9 of the flags word.
uint32_t FlagHolder::BGSBaseAlias_QAllowReserved() const
{
    return (flags >> 9) & 1;
}

// @f4 0x1405f5700  shared/tesforms/character/BGSBaseAlias.h:85
namespace ns_BGSBaseAlias_QAllowReuse {
struct BGSBaseAlias
{
    uint32_t BGSBaseAlias_QAllowReuse() const;

    uint8_t unk00[0x1C];
    uint32_t unkBits : 3; // 0x1C
    uint32_t flag : 1;    // bit 3
};

// Returns flag bit 3.
uint32_t BGSBaseAlias::BGSBaseAlias_QAllowReuse() const
{
    return flag;
}
}   // namespace ns_BGSBaseAlias_QAllowReuse

// @f4 0x1405f5710  bscore/BSTSmallArray.inl:68
// Stand-in (Q5 flagged until include/ has the class).
class Cls1405f5710 {
public:
    uint32_t f00;           // +0x00 flag word (0x80000000 = embedded form)
    uint32_t unk04;         // +0x04 (Q4 debt)
    void* f08;              // +0x08 embedded base or pointer

    void* BSTSmallArrayHeapAllocator_4_QBuffer();
};

void* Cls1405f5710::BSTSmallArrayHeapAllocator_4_QBuffer()
{
    if (f00 & 0x80000000u) {
        return &f08;
    }
    return f08;
}

// @f4 0x1405f5730  shared/tesforms/character/BGSLocAlias.h:91
namespace ns_BGSLocAlias_QClosestToAlias {
struct BGSLocAlias
{
    uint8_t unk00[0x58];
    uint32_t uiClosestToAlias; // 0x58
    uint32_t QClosestToAlias() const;
};

// Returns the 32-bit field at offset 0x58.
uint32_t BGSLocAlias::QClosestToAlias() const
{
    return uiClosestToAlias;
}
}   // namespace ns_BGSLocAlias_QClosestToAlias

// @f4 0x1405f5740  shared/tesforms/character/BGSRefAlias.h:224
// Reasoned: a typed value (16-bit type at 0x20); the payload at 0x28 for type 0, else -1.
struct BGSRefAlias_QClosestToAlias_Value
{
    int32_t BGSRefAlias_QClosestToAlias() const;

    uint8_t  unk00[0x20];
    uint16_t type;  // 0x20
    uint8_t  unk22[6];
    int32_t  value; // 0x28
};

int32_t BGSRefAlias_QClosestToAlias_Value::BGSRefAlias_QClosestToAlias() const
{
    return type == 0 ? value : -1;
}

// @f4 0x1405f5750  shared/tesforms/character/BGSRefAlias.h:465
namespace ns_BGSRefAlias_QConditionalFillData_TESQuest {
// src: REASONED returns the field address only when the tag has the expected value.
uint16_t* GetOffset28IfWordAt20Equals0_1405f5750(uint16_t* fields) {
    if (fields[16] == 0x0) {
        return fields + 20;
    }
    return nullptr;
}
}   // namespace ns_BGSRefAlias_QConditionalFillData_TESQuest

// @f4 0x1405f5760  shared/tesforms/character/BGSLocAlias.h:90
namespace ns_BGSLocAlias_QConditions {
class TESCondition;
struct BGSLocAlias {
    uint64_t unk00;
    uint64_t AliasName;
    uint64_t pOwningQuest;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t pForcedLoc;
    uint64_t pForcedFromAliasFilter;
    uint64_t pExternalQuest;
    TESCondition* pConditions;
    TESCondition* QConditions();
};

TESCondition* BGSLocAlias::QConditions() {
    return pConditions;
}
}   // namespace ns_BGSLocAlias_QConditions

// @f4 0x1405f5770  shared/tesforms/character/TESQuest.h:364
namespace ns_TESQuest_QConditions {
struct TESQuest { char m_pad[1]; };
TESQuest* TESQuest_QConditions(TESQuest* self) { return (TESQuest*)(self + 0x190); }
}   // namespace ns_TESQuest_QConditions

// @f4 0x1405f5780  bscore/bsthashmap.h:216
namespace ns_BSTHashMapBase_QContainsKey_TESQuest {

struct Entry
{
    const KeyObject* key;
    void* value;
    Entry* next;
};

struct ScatterTable
{
    const void* dispatch;
    uint32_t allocatorState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;

    bool BSTHashMapBase_QContainsKey_TESQuest(const KeyObject* const& key) const;
};

bool ScatterTable::BSTHashMapBase_QContainsKey_TESQuest(const KeyObject* const& aKey) const
{
    Entry* result = 0;
    if (entries)
    {
        const KeyObject* wanted = aKey;
        const uint32_t hash = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(wanted) >> 3);
        const size_t bucket = static_cast<size_t>(capacity - 1) & static_cast<size_t>(hash);
        Entry* entry = entries + bucket;
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == wanted)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            }
            while (entry && entry != chainEnd);
        }
    }
    return result ? true : false;
}
}   // namespace ns_BSTHashMapBase_QContainsKey_TESQuest

// @f4 0x1405f57e0  bscore/BSTScatterTable.h:360

struct HashTableHeader_1405f57e0
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_QContainsKey_TESQuest(HashTableHeader_1405f57e0* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}

// @f4 0x1405f58c0  shared/tesforms/character/BGSRefAlias.h:194
namespace ns_BGSRefAlias_QCreateAtAlias {
struct BGSRefAlias
{
    uint64_t unk00;
    uint64_t AliasName;
    uint64_t pOwningQuest;
    uint64_t unk18;
    uint16_t eFillType;
    uint16_t unk22;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
};

extern "C" int32_t BGSRefAlias_QCreateAtAlias(const BGSRefAlias* self)
{
    if (self->eFillType == 4)
    {
        int32_t val = (int32_t)self->unk30;
        return val & 0x7FFFFFFF;
    }

    return -1;
}
}   // namespace ns_BGSRefAlias_QCreateAtAlias

// @f4 0x1405f58e0  shared/tesforms/character/BGSRefAlias.h:203
namespace ns_BGSRefAlias_QCreateLevelMod {
struct BGSRefAlias {
    char m_pad_0x0[0x20];
    unsigned short eFillType;
    char m_pad_0x22[0x16];
    int m_value;
    int QCreateLevelMod();
};

int BGSRefAlias::QCreateLevelMod() { return eFillType == 4 ? m_value : 0; }
}   // namespace ns_BGSRefAlias_QCreateLevelMod

// @f4 0x1405f58f0  shared/events/BGSStoryEventMember.h:54
// Stand-in for the owner class until include/ defines it.
struct Owner_1405f58f0 {
    int value;
};

// Returns the object's value field.
int BGSStoryEventMember_QDataType(Owner_1405f58f0* self) { return self->value; }

// @f4 0x1405f5900  shared/tesforms/character/TESTopic.h:225
namespace ns_TESTopic_QDialogueType {
struct TESTopic_QDialogueType_Info
{
    uint32_t value;
    uint8_t  unk04[0x24];
};

extern const TESTopic_QDialogueType_Info pTopicSubtypeData_0_eType[]; // per-type information (40 bytes each)

// Reasoned: the value from the information of this object's type (0x32).
struct TESTopic
{
    uint32_t TESTopic_QDialogueType() const;

    uint8_t  unk00[0x32];
    uint16_t type; // 0x32
};

uint32_t TESTopic::TESTopic_QDialogueType() const
{
    return pTopicSubtypeData_0_eType[type].value;
}
}   // namespace ns_TESTopic_QDialogueType

// @f4 0x1405f5920  bscore/BSTObjectArena.h:157
namespace ns_BSTObjectArena_BGSRefAlias_BSTObjectArenaScrapAlloc_128_QEmpty {
class NiAVObject {
public:
    bool BSTObjectArena_BGSRefAlias_BSTObjectArenaScrapAlloc_128_QEmpty();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::BSTObjectArena_BGSRefAlias_BSTObjectArenaScrapAlloc_128_QEmpty()
{
    return flags == 0;
}
}   // namespace ns_BSTObjectArena_BGSRefAlias_BSTObjectArenaScrapAlloc_128_QEmpty

// @f4 0x1405f5930  shared/events/BGSStoryEvent.h:62
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1405f5930 {
    uint8_t unknown0[4];
    int value;
};

// Reads the value through argument 1.
int BGSStoryEvent_QEventIndex(Owner_1405f5930* p) { return p->value; }

// @f4 0x1405f5940  shared/tesforms/character/BGSBaseAlias.h:102
namespace ns_BGSBaseAlias_QExternallyLinked {
struct BGSBaseAlias
{
    uint32_t BGSBaseAlias_QExternallyLinked() const;

    uint8_t unk00[0x1C];
    uint32_t unkBits : 20; // 0x1C
    uint32_t flag : 1;    // bit 20
};

// Returns flag bit 20.
uint32_t BGSBaseAlias::BGSBaseAlias_QExternallyLinked() const
{
    return flag;
}
}   // namespace ns_BGSBaseAlias_QExternallyLinked

// @f4 0x1405f5950  shared/tesforms/character/BGSBaseAlias.h:95
struct Object_1405f5950
{
    uint32_t BGSBaseAlias_QFindClosestToPlayer() const;

    uint8_t unk00[0x1C];
    uint32_t unkBits : 13; // 0x1C
    uint32_t flag : 1;    // bit 13
};

// Returns flag bit 13.
uint32_t Object_1405f5950::BGSBaseAlias_QFindClosestToPlayer() const
{
    return flag;
}

// @f4 0x1405f5960  shared/tesforms/character/BGSBaseAlias.h:107
namespace ns_BGSBaseAlias_QForceToAlias {
// src: RTTI (class key)
class BGSBaseAlias;


// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void BSCRC32_GenerateCRC_uint64(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the force-to-alias hash table.  src: reasoned (key, value, next: 24 bytes)
struct ForceToAliasEntry {
    const BGSBaseAlias* key;
    uint32_t value;
    ForceToAliasEntry* next;
};

// A hash table from base alias to force to alias.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct ForceToAliasMap {
    ForceToAliasEntry* Find(const BGSBaseAlias* const& key) const
    {
        uint32_t hash;
        BSCRC32::BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        ForceToAliasEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    ForceToAliasEntry* sentinel;
    uint64_t pad20;
    ForceToAliasEntry* entries;
};

// The force to alias of each base alias.  src: reasoned (read by QForceToAlias)
extern ForceToAliasMap BGSBaseAlias_AllForceIntoMap;

// src: RTTI
class BGSBaseAlias {
public:
    uint32_t QForceToAlias() const;
};

// The force to alias of this base alias, or 0xFFFFFFFF when it has none.  src: modding community (Buffout 4 PDB)
uint32_t BGSBaseAlias::QForceToAlias() const
{
    uint32_t result = 0xFFFFFFFF;
    ForceToAliasEntry* entry = BGSBaseAlias_AllForceIntoMap.Find(this);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace ns_BGSBaseAlias_QForceToAlias

// @f4 0x1405f5d90  shared/tesforms/character/TESQuest.cpp:2513
namespace ns_CheckRefAgainstConditionsFunc_ReGetTimedOutRef {
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;

    void Release()
    {
        const uint32_t remaining = _InterlockedExchangeAdd(&m_uiRefCount, -1) - 1;
        if (!(remaining & 0x3ff))
            DeleteThis();
    }
};

struct TESForm;
struct TESObjectREFR;
struct FormMethods {
    void* baseMethods[51];
    TESObjectREFR* (*AsReference)(TESForm*);
};
struct TESForm {
    const FormMethods* methods;
};
struct TESObjectREFR : TESForm {
    unsigned char formState[0x18];
    NiRefObject handle;
};
struct ReferencePointer {
    TESObjectREFR* reference;

    void Reset(TESObjectREFR* resolved)
    {
        TESObjectREFR* previous = reference;
        if (previous != resolved) {
            if (resolved)
                _InterlockedIncrement(&resolved->handle.m_uiRefCount);
            reference = resolved;
            if (previous)
                previous->handle.Release();
        }
    }
};
struct CheckRefAgainstConditionsFunc {
    unsigned char resolverState[0x88];
    TESObjectREFR* pTimeOutRef;
    uint32_t uiTimeOutID;

    void CheckRefAgainstConditionsFunc_ReGetTimedOutRef(ReferencePointer& result);
};

TESForm* TESForm_GetFormByNumericID(uint32_t formId);

void CheckRefAgainstConditionsFunc::CheckRefAgainstConditionsFunc_ReGetTimedOutRef(ReferencePointer& arspOutRef)
{
    TESForm* form = TESForm_GetFormByNumericID(uiTimeOutID);
    TESObjectREFR* resolved = form ? form->methods->AsReference(form) : 0;
    arspOutRef.Reset(resolved);
    pTimeOutRef = arspOutRef.reference;
}
}   // namespace ns_CheckRefAgainstConditionsFunc_ReGetTimedOutRef

// @f4 0x1405f5e50  bscore/BSTSmallArray.inl:50
namespace ns_BSTSmallArrayHeapAllocator_4_Reallocate {
// The part of a small-buffer array block that does not depend on the buffer size.  src: modding community (Buffout 4 PDB)
class BSTSmallArrayHeapAllocatorCore {
public:
    // BSTSmallArrayHeapAllocatorCore::Reallocate  // src: modding community (Buffout 4 PDB)
    bool BSTSmallArrayHeapAllocatorCore_Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
};

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
};

// Moves the items into a block with room for minCount (local or on the heap).  src: modding community (Buffout 4 PDB)
template <>
bool BSTSmallArrayHeapAllocator<4>::Reallocate(uint32_t auiMinNewSizeInItems, uint32_t auiFrontCopyCount, uint32_t auiShiftCount, uint32_t auiBackCopyCount, uint32_t auiElemSize)
{
    return BSTSmallArrayHeapAllocatorCore_Reallocate(auiMinNewSizeInItems, auiFrontCopyCount, auiShiftCount, auiBackCopyCount, auiElemSize, 4);
}
}   // namespace ns_BSTSmallArrayHeapAllocator_4_Reallocate

// @f4 0x1405f5e80  bscore/bstevent.h:131
namespace ns_BSTEventSource_QuestStatus_Event_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_QuestStatus_Event_RegisterSink(RegistrationLists* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(pSink);
	else
		lists->inactive.AddUnique(pSink);
	uint32_t index = lists->pending.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace ns_BSTEventSource_QuestStatus_Event_RegisterSink

// @f4 0x1405f6030  bscore/bstevent.h:131
namespace ns_BSTEventSource_TESQuestEvent_Event_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_TESQuestEvent_Event_RegisterSink(RegistrationLists* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(pSink);
	else
		lists->inactive.AddUnique(pSink);
	uint32_t index = lists->pending.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace ns_BSTEventSource_TESQuestEvent_Event_RegisterSink

// @f4 0x1405f61e0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BGSDialogueBranch {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_BGSDialogueBranch_BSTArray_TESTopic_BSTScatterTableHeapAllocator(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_BGSDialogueBranch();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_BGSDialogueBranch() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BGSDialogueBranch_BSTArray_TESTopic_BSTScatterTableHeapAllocator(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSDialogueBranch

// @f4 0x1405f62f0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BGSBaseAlias_BSTArray {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_BGSBaseAlias_BSTArray_BSTScatterTableHeapAllocator(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_BGSBaseAlias_BSTArray();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_BGSBaseAlias_BSTArray() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BGSBaseAlias_BSTArray_BSTScatterTableHeapAllocator(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSBaseAlias_BSTArray

// @f4 0x1405f6400  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_TESQuest_TESFile {
extern unsigned int MemoryManager_Instance_uiinitFence;      // pool state word
extern unsigned char MemoryManager_Instance_cbuffer[];   // pool lock storage

// Private stand-ins (Q5 debt): scatter table cells — 24 bytes, the chain
// link at +0x10, the entry stored tagged in the first word.
struct ScatterCell {
    unsigned long long entry;    // 0x00
    char pad0008[0x08];
    ScatterCell* next;           // 0x10
};

// Private stand-in (Q5 debt): scatter table header.
struct ScatterMap {
    char pad0000[4];
    unsigned int bucketCount;   // 0x04
    unsigned int field8;        // 0x08
    unsigned int growAt;        // 0x0C
    char pad0010[0x10];
    ScatterCell* buckets;       // 0x20
};

void  MemoryManager_UpdateInitState(void* lock, void* state);
void* MemoryManager_Allocate(void* lock, unsigned long long size, void* a3, void* a4);
void  MemoryManager_Deallocate(void* lock, void* data, unsigned int flags);
void  BSTScatterTableKernel_SetAt_TESQuest_TESFile_BSTScatterTableHeapAllocator(ScatterMap* self, ScatterCell* table,
                    unsigned long long key, ScatterCell* cell);

// Doubles the bucket table (minimum 8 cells of 24 bytes), taking it from the
// guarded pool, clears the chain links, re-inserts the still-linked cells of
// the old table under their untagged key, then hands the old block back.
void BSTScatterTableBase_Rehash_TESQuest_TESFile(ScatterMap* self)
{
    unsigned int oldCount = self->bucketCount;
    ScatterCell* oldTable = self->buckets;
    unsigned int newCount;
    if (oldCount != 0) {
        newCount = oldCount + oldCount;
    } else {
        newCount = 8;
    }

    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    ScatterCell* newTable = (ScatterCell*)MemoryManager_Allocate(
        &MemoryManager_Instance_cbuffer, static_cast<unsigned long long>(newCount) * 0x18,
        NULL, NULL);

    self->bucketCount = newCount;
    self->field8 = newCount;
    self->buckets = newTable;
    self->growAt = newCount;

    if (newTable != NULL && newCount != 0) {
        ScatterCell* cell = newTable;
        do {
            cell->next = NULL;
            ++cell;
            --newCount;
        } while (newCount != 0);
    }

    if (oldTable != NULL) {
        ScatterCell* s = oldTable;
        if (oldCount != 0) {
            while (oldCount != 0) {
                --oldCount;
                if (s->next != NULL) {
                    BSTScatterTableKernel_SetAt_TESQuest_TESFile_BSTScatterTableHeapAllocator(self, self->buckets, s->entry >> 3, s);
                }
                ++s;
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldTable, 0);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TESQuest_TESFile

// @f4 0x1405f6530  bscore/BSTArray.inl:1040
void BSTArray_BGSQuestInstanceText_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}

// @f4 0x1405f6590  bscore/BSTArray.inl:1040
void BSTArray_BGSScene_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}

// @f4 0x1405f65f0  bscore/BSTArray.inl:1040
namespace ns_BSTArray_TESGlobal_BSTArrayHeapAllocator_Remove {
void BSTArray_TESGlobal_BSTArrayHeapAllocator_Remove(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (aiHowMany == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, aiIndex, aiIndex + aiHowMany,
                                  array->elements.size - aiIndex - aiHowMany, 8);
        array->elements.size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_TESGlobal_BSTArrayHeapAllocator_Remove

// @f4 0x1405f6650  bscore/BSTArray.inl:1040
void BSTArray_TESTopic_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}

// @f4 0x1405f66b0  bscore/BSTArray.inl:1040
namespace ns_BSTArray_Remove_BSPointerHandle_4 {
extern "C" void BSTArrayBase_MoveItems(void* self, void* items, uint32_t destIndex, uint32_t srcIndex, uint32_t count, uint32_t itemSize);

struct Array {
    uint32_t flags;
    uint32_t pad04;
    void* data;
    uint32_t size;
};

extern "C" void BSTArray_Remove_BSPointerHandle_4(Array* self, uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t size = self->size;
    if (aiHowMany == size) {
        void* data;
        if ((self->flags & 0x80000000U) != 0) {
            data = &self->data;
        } else {
            data = self->data;
        }
        if (data != nullptr) {
            self->size = 0;
        }
        return;
    }

    uint32_t remaining = size - aiIndex - aiHowMany;
    void* items;
    if ((self->flags & 0x80000000U) != 0) {
        items = &self->data;
    } else {
        items = self->data;
    }
    BSTArrayBase_MoveItems(&self->size, items, aiIndex, aiIndex + aiHowMany, remaining, 4);
    self->size -= aiHowMany;
}
}   // namespace ns_BSTArray_Remove_BSPointerHandle_4

// @f4 0x1405f6730  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_uint_BSTDefaultScatterTable {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BSTScatterTableDefaultKVStorage_AlwaysMatchFunctor(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_uint_BSTDefaultScatterTable(UnkOwner* a_this, const uint32_t* aKey)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_BSTScatterTableDefaultKVStorage_AlwaysMatchFunctor(map, map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_uint_BSTDefaultScatterTable

// @f4 0x1405f6780  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_TESFile {
void BSTScatterTableKernel_ConditionalRemoveAt_TESFile(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void BSTHashMapBase_Remove_TESFile(char* apThis, unsigned __int64* aKey)
{
	void* pOut;
	char* pBase = apThis + 8;
	BSTScatterTableKernel_ConditionalRemoveAt_TESFile(pBase, *reinterpret_cast<void**>(pBase + 0x20), static_cast<unsigned int>(*aKey >> 3), aKey, &pOut);
}
}   // namespace ns_BSTHashMapBase_Remove_TESFile

// @f4 0x1405f67b0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_BSTScatterTableDefaultKVStorage_BSTScatterTableHeapAllocator {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BSTScatterTableDefaultKVStorage_AlwaysMatchFunctor(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BSTScatterTableDefaultKVStorage_BSTScatterTableHeapAllocator(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BSTScatterTableDefaultKVStorage_AlwaysMatchFunctor(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BSTScatterTableDefaultKVStorage_BSTScatterTableHeapAllocator

// @f4 0x1405f67d0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_TESFile {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_TESFile(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_TESFile(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_TESFile(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_TESFile

// @f4 0x1405f67f0  shared/tesforms/character/TESQuest.cpp:580
namespace ns_TESQuest_RemoveAliasedRefAt {
struct Entry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct TESQuest {
    uint8_t unk00[0xb8];
    Entry* hAliasedHandlesA_pBuffer;
    uint8_t unkC0[0x2b0 - 0xc0];
    int32_t uiTotalRefsAliased;
    void RemoveAliasedRefAt(uint32_t index, uint32_t value);
};

void BSTArray_Remove_BSPointerHandle_4(Entry* entry, uint32_t value, int flag);

void TESQuest::RemoveAliasedRefAt(uint32_t auiAliasIndex, uint32_t auiIndex)
{
    BSTArray_Remove_BSPointerHandle_4(&hAliasedHandlesA_pBuffer[auiAliasIndex], auiIndex, 1);
    uiTotalRefsAliased--;
}
}   // namespace ns_TESQuest_RemoveAliasedRefAt

// @f4 0x1405f6830  shared/tesforms/character/TESQuest.cpp:594
namespace ns_TESQuest_RemoveAliasedRefAtFast {
struct SmallArray
{
    uint32_t flags;             // 0x00
    uint32_t pad04;
    union
    {
        void* heapData;         // 0x08
        char inlineData[8];
    };
    BSTArrayBase base;          // 0x10
};

class TESQuest
{
public:
    void TESQuest_RemoveAliasedRefAtFast(uint32_t listIndex, uint32_t index);

    char pad000[0xb8];
    SmallArray* hAliasedHandlesA_pBuffer;    // 0xb8
    char padc0[0x2b0 - 0xc0];
    uint32_t uiTotalRefsAliased;                 // 0x2b0
};

void TESQuest::TESQuest_RemoveAliasedRefAtFast(uint32_t auiAliasIndex, uint32_t auiIndex)
{
    SmallArray& list = hAliasedHandlesA_pBuffer[auiAliasIndex];
    uint32_t count = 1;
    uint32_t tail = list.base.size - auiIndex - 1;
    if (tail < count) count = tail;
    uint32_t newEnd = list.base.size - count;
    void* data = (list.flags & 0x80000000) ? list.inlineData : list.heapData;
    list.base.MoveItems(data, auiIndex, newEnd, count, 4);
    --list.base.size;
    --uiTotalRefsAliased;
}
}   // namespace ns_TESQuest_RemoveAliasedRefAtFast

// @f4 0x1405f68b0  shared/tesforms/character/TESQuest.cpp:609
namespace ns_TESQuest_RemoveAliasedRefAtIfExist {
// Runs the per-element check and returns its result.  src: traced callee
extern "C" bool RemoveFirstEqual_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTSmallArrayHeapAllocator(void* pElement, void* pArgument);

// The array element.  src: reasoned name
struct Element {
    uint8_t m_pad00[0x18];
};

// The object holding the element array and the counter.  src: reasoned name
struct TESQuest {
    uint8_t m_pad000[0xb8];
    Element* hAliasedHandlesA_pBuffer;    // +0xb8
    uint8_t m_pad0c0[0x1f0];
    int32_t uiTotalRefsAliased;  // +0x2b0
    bool RemoveAliasedRefAtIfExist(uint32_t uIndex, void* pArgument);
};

// Checks one element and decrements the counter by the result.
// src: reasoned name
//
// Returning the same bool that is subtracted keeps the result in eax for the
// return and makes cl zero-extend it into edx for the subtraction.
bool TESQuest::RemoveAliasedRefAtIfExist(uint32_t auiAliasIndex, void* ahRef)
{
    Element* pArray = hAliasedHandlesA_pBuffer;

    bool bResult = RemoveFirstEqual_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTSmallArrayHeapAllocator(pArray + auiAliasIndex, ahRef);
    uiTotalRefsAliased -= bResult;

    return bResult;
}
}   // namespace ns_TESQuest_RemoveAliasedRefAtIfExist

// @f4 0x1405f68f0  bscore/BSTArray.inl:1076
namespace ns_BSTArray_BGSScene_BSTArrayHeapAllocator_RemoveAt {
struct ArrayEntry;

class EntryIterator
{
public:
    ArrayEntry** position;

    explicit EntryIterator(ArrayEntry** position) : position(position) {}
    EntryIterator(const EntryIterator& other) : position(other.position) {}
};

void BSTArrayBase_MoveItems(uint32_t* count, ArrayEntry** entries, uint32_t destination,
                   uint32_t source, uint32_t length, uint32_t entrySize);

struct EntryArray
{
    ArrayEntry** entries;
    uint32_t capacity;
    uint32_t growBy;
    uint32_t count;

    uint32_t IndexOf(EntryIterator position) const
    {
        return static_cast<uint32_t>(position.position - entries);
    }

    EntryIterator BSTArray_BGSScene_BSTArrayHeapAllocator_RemoveAt(const EntryIterator& position);
};

EntryIterator EntryArray::BSTArray_BGSScene_BSTArrayHeapAllocator_RemoveAt(const EntryIterator& aWhere)
{
    const uint32_t index = IndexOf(aWhere);
    if (count == 1)
    {
        if (entries)
        {
            count = 0;
        }
    }
    else
    {
        BSTArrayBase_MoveItems(&count, entries, index, index + 1, count - index - 1, sizeof(*entries));
        --count;
    }
    if (count == 0)
    {
        return EntryIterator(0);
    }
    return EntryIterator(entries + index);
}
}   // namespace ns_BSTArray_BGSScene_BSTArrayHeapAllocator_RemoveAt

// @f4 0x1405f6990  bscore/bsthashmap.h:228
namespace ns_BSTHashMapBase_RemoveAt_BGSLocation {
// BSTHashMapBase_RemoveAt_BGSLocation: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_BGSLocation_AlwaysMatchExtractValueFunctor(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_RemoveAt_BGSLocation(const uint32_t& a_key, void* a_value);
};
void Owner::BSTHashMapBase_RemoveAt_BGSLocation(const uint32_t& aKey, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_BGSLocation_AlwaysMatchExtractValueFunctor(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_BGSLocation

// @f4 0x1405f69f0  bscore/bsthashmap.h:228
namespace ns_BSTHashMapBase_RemoveAt_BGSDialogueBranch {
struct Entry;
struct RemovalVisitor;

struct RemovalHandler
{
    RemovalVisitor* visitor;
};

struct Table
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    Entry* sentinel;
    void* allocatorState;
    Entry* entries;

    bool Remove(const uint64_t& key, RemovalVisitor* visitor);
};

struct ResourceCache
{
    void* owner;
    Table table;

    bool BSTHashMapBase_RemoveAt_BGSDialogueBranch(const uint64_t& key, RemovalVisitor* visitor);
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSDialogueBranch(Table* table, Entry* entries, uint32_t hash, const uint64_t& key,
                   const RemovalHandler& handler);

inline bool Table::Remove(const uint64_t& key, RemovalVisitor* visitor)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    const RemovalHandler handler = { visitor };
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSDialogueBranch(this, entries, hash, key, handler);
}

bool ResourceCache::BSTHashMapBase_RemoveAt_BGSDialogueBranch(const uint64_t& aKey, RemovalVisitor* aValue)
{
    return table.Remove(aKey, aValue);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_BGSDialogueBranch

// @f4 0x1405f6a50  bscore/BSTScatterTable.h:681
namespace ns_BSTScatterTableKernel_RemoveAt_BGSLocation {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_BGSLocation_AlwaysMatchExtractValueFunctor(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_BGSLocation(Arg* a, Arg* apTable, Arg* auiHashValue, Arg* aKey, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_BGSLocation_AlwaysMatchExtractValueFunctor(a, apTable, auiHashValue, aKey, &value);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_BGSLocation

// @f4 0x1405f6a80  bscore/BSTScatterTable.h:681
namespace ns_BSTScatterTableKernel_RemoveAt_BGSDialogueBranch {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_BGSDialogueBranch(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_BGSDialogueBranch(Arg* a, Arg* apTable, Arg* auiHashValue, Arg* aKey, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_BGSDialogueBranch(a, apTable, auiHashValue, aKey, &value);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_BGSDialogueBranch

// @f4 0x1405f6ab0  bscore/BSTScatterTable.h:1150
namespace ns_BSTScatterTableBase_RemoveAtImpl_BGSLocation {
// BSTScatterTableBase_RemoveAtImpl_BGSLocation: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_BGSLocation_AlwaysMatchExtractValueFunctor(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl_BGSLocation(const uint32_t& a_key, void* a_value);
};

void Table::BSTScatterTableBase_RemoveAtImpl_BGSLocation(const uint32_t& aKey, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_BGSLocation_AlwaysMatchExtractValueFunctor(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_BGSLocation

// @f4 0x1405f6b10  bscore/BSTScatterTable.h:1150
namespace ns_BSTScatterTableBase_RemoveAtImpl_BGSDialogueBranch {
// BSTScatterTableBase_RemoveAtImpl_BGSDialogueBranch: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_BGSDialogueBranch(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl_BGSDialogueBranch(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_RemoveAtImpl_BGSDialogueBranch(void* const& aKey, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_BGSDialogueBranch(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_BGSDialogueBranch

// @f4 0x1405f6b70  bscore/BSTArray.inl:1146
namespace ns_BSTArray_BSTEventSink_QuestStatus_Event_BSTArrayHeapAllocator_RemoveFast {
void BSTArray_BSTEventSink_QuestStatus_Event_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_BSTEventSink_QuestStatus_Event_BSTArrayHeapAllocator_RemoveFast

// @f4 0x1405f6bd0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_TESQuestEvent {
void BSTArray_RemoveFast_TESQuestEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_TESQuestEvent

// @f4 0x1405f6c30  bscore/BSTArray.inl:1146
void BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}

// @f4 0x1405f6c90  bscore/BSTArray.inl:1146
void BSTArray_BGSLocation_BSScrapArrayAllocator_RemoveFast(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    uint32_t tail = base->size - index - count;
    uint32_t moveCount = (tail < count) ? tail : count;
    base->MoveItems(*reinterpret_cast<void**>(raw + 0x8), index, base->size - moveCount, moveCount, 0x8);
    base->size -= count;
}

// @f4 0x1405f6cf0  bscore/BSTArray.inl:1121
namespace ns_BSTArray_BGSScene_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_BGSScene_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_BGSScene_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(Iterator aWhere)
{
    uint32_t index = IndexOf(aWhere);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(void*));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_BGSScene_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator

// @f4 0x1405f6d80  bscore/BSTArray.inl:1146
namespace ns_BSTArray_BGSScene_BSTArrayHeapAllocator_RemoveFast_uint {
void BSTArray_BGSScene_BSTArrayHeapAllocator_RemoveFast_uint(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_BGSScene_BSTArrayHeapAllocator_RemoveFast_uint

// @f4 0x1405f6de0  bscore/BSTArray.inl:1146
void BSTArray_UNLOADED_NPC_DATA_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 32);
    array->elements.size -= count;
}

// @f4 0x1405f6e40  bscore/BSTArray.inl:1146
// src: REASONED chooses inline or heap data, fills the removed range, and updates the element count.
void EraseInlineRangeByMovingTailOfItemSize4(uint8_t* fields, uint32_t first, uint32_t count) {
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t oldCount = entries->size;
    uint32_t remaining = oldCount - first - count;
    uint32_t moved = remaining < count ? remaining : count;
    uint32_t from = oldCount - moved;
    void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
    entries->MoveItems(items, first, from, moved, 0x4);
    entries->size -= count;
}

// @f4 0x1405f6ea0  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    uint32_t tail = base->size - index - count;
    uint32_t moveCount = (tail < count) ? tail : count;
    base->MoveItems(*reinterpret_cast<void**>(raw + 0x8), index, base->size - moveCount, moveCount, 0x4);
    base->size -= count;
}

// @f4 0x1405f6f00  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_BGSRefAlias_BSTObjectArenaScrapAlloc_128_RemoveHeadPage {
struct Entry
{
    uint8_t unknown000[0x400];
    Entry* parent;
};

struct List
{
    uint8_t unknown000[0x8];
    Entry* head;
    Entry** headLink;
    Entry* tail;
    Entry* unknown020;
    Entry* unknown028;
    Entry* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(List* list, Entry* entry);

void BSTObjectArena_BGSRefAlias_BSTObjectArenaScrapAlloc_128_RemoveHeadPage(List* list, bool abFreeMemory)
{
    Entry** headLink = &list->head;
    Entry* head = *headLink;
    Entry* parent = head->parent;
    if (head == list->tail)
    {
        list->headLink = headLink;
        list->unknown028 = NULL;
        list->unknown030 = NULL;
        list->tail = NULL;
    }
    else
    {
        list->unknown030 = parent;
    }
    if (abFreeMemory)
    {
        BSTObjectArenaScrapAlloc_Deallocate(list, head);
        *headLink = parent;
    }
    else
    {
        Entry* stored = list->unknown020;
        head->parent = stored;
        Entry* previousHead = *headLink;
        *headLink = parent;
        list->unknown020 = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_BGSRefAlias_BSTObjectArenaScrapAlloc_128_RemoveHeadPage

// @f4 0x1405f6f80  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_uint_BSTScatterTableDefaultKVStorage {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_BSTScatterTableDefaultKVStorage_AlwaysMatchFunctor(UnkMap* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_uint_BSTScatterTableDefaultKVStorage(UnkMap* map, const uint32_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_BSTScatterTableDefaultKVStorage_AlwaysMatchFunctor(map, map->entries, hash, aKey, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_uint_BSTScatterTableDefaultKVStorage

// @f4 0x1405f6fd0  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_TESFile {
void BSTScatterTableKernel_ConditionalRemoveAt_TESFile(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void BSTScatterTableBase_RemoveImpl_TESFile(char* apThis, unsigned __int64* aKey)
{
	void* pOut;
	BSTScatterTableKernel_ConditionalRemoveAt_TESFile(apThis, *reinterpret_cast<void**>(apThis + 0x20), static_cast<unsigned int>(*aKey >> 3), aKey, &pOut);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_TESFile

// @f4 0x1405f7040  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_BGSQuestObjective_BSTObjectArenaScrapAlloc_32_Reserve {
struct SlotChunk
{
    void* slots[32];
    SlotChunk** next;
};

struct SlotPool;
SlotChunk* BSTObjectArenaScrapAlloc_Allocate(SlotPool* pool, size_t size);

// Hands out 8-byte slots from a chain of 0x100-byte chunks.
struct SlotPool
{
    uint64_t unk00;
    uint64_t unk08;
    SlotChunk** tailLink;
    SlotChunk* currentChunk;
    SlotChunk* freeChunks;
    void** cursor;
    SlotChunk* firstChunk;
    uint32_t slotCount;

    void** BSTObjectArena_BGSQuestObjective_BSTObjectArenaScrapAlloc_32_Reserve();
};

void** SlotPool::BSTObjectArena_BGSQuestObjective_BSTObjectArenaScrapAlloc_32_Reserve()
{
    if (!currentChunk || cursor == currentChunk->slots + 32)
    {
        SlotChunk* chunk = freeChunks;
        if (chunk)
        {
            freeChunks = (SlotChunk*)chunk->next;
        }
        else
        {
            chunk = BSTObjectArenaScrapAlloc_Allocate(this, sizeof(SlotChunk));
        }
        if (chunk)
        {
            chunk->next = 0;
            *tailLink = chunk;
            tailLink = (SlotChunk**)&chunk->next;
        }
        currentChunk = chunk;
        cursor = chunk->slots;
        if (!firstChunk)
            firstChunk = chunk;
    }
    void** slot = cursor;
    ++slotCount;
    cursor = slot + 1;
    return slot;
}
}   // namespace ns_BSTObjectArena_BGSQuestObjective_BSTObjectArenaScrapAlloc_32_Reserve

// @f4 0x1405f70d0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_BGSRefAlias_BSTObjectArenaScrapAlloc_128_Reserve {
struct SlotQueue {
    char pad[0x10];
    SlotBlock** linkTail;
    SlotBlock* current;
    SlotBlock* spare;
    void** cursor;
    SlotBlock* first;
    unsigned int count;
};

void* BSTObjectArenaScrapAlloc_Allocate(SlotQueue* queue, unsigned long long size);

void** BSTObjectArena_BGSRefAlias_BSTObjectArenaScrapAlloc_128_Reserve(SlotQueue* queue)
{
    if (queue->current == 0 || queue->cursor == queue->current->slots + 128) {
        SlotBlock* block = queue->spare;
        if (block != 0) {
            queue->spare = block->next;
        } else {
            block = static_cast<SlotBlock*>(BSTObjectArenaScrapAlloc_Allocate(queue, sizeof(SlotBlock)));
        }
        if (block != 0) {
            block->next = 0;
            *queue->linkTail = block;
            queue->linkTail = &block->next;
        }
        queue->current = block;
        queue->cursor = block->slots;
        if (queue->first == 0) {
            queue->first = block;
        }
    }
    void** slot = queue->cursor;
    ++queue->count;
    queue->cursor = slot + 1;
    return slot;
}
}   // namespace ns_BSTObjectArena_BGSRefAlias_BSTObjectArenaScrapAlloc_128_Reserve

// @f4 0x1405f7160  shared/tesforms/character/TESQuest.cpp:2547
namespace ns_FindRefConditionalStateData_Reset {
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    inline void Clear()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

struct FindRefConditionalStateData
{
    uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    uint64_t ConditionChecker_ParamData_pScopeEvent; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58;
    uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78;
    uint64_t ConditionChecker_pConditions; uint64_t unk88; uint64_t unk90; uint64_t unk98;
    BSTArray<uint32_t> refsA; // 0xa0
    BSTArray<uint32_t> refsB; // 0xb8
    uint64_t pTimeOutLoc;
    bool bFlagD8;
    bool bFlagD9;
    bool bFlagDA;
    bool bFlagDB;

    void Reset();
};

// src: PC_PDB_2019 0x1405f7160
void FindRefConditionalStateData::Reset()
{
    bFlagD9 = false;
    bFlagDA = false;
    bFlagD8 = false;
    bFlagDB = false;
    refsA.Clear();
    refsB.Clear();
}
}   // namespace ns_FindRefConditionalStateData_Reset

// @f4 0x1405f7450  bscore/BSTArray.inl:451
namespace ns_BSTArray_UNLOADED_NPC_DATA_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_UNLOADED_NPC_DATA_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_UNLOADED_NPC_DATA_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 32);
}
}   // namespace ns_BSTArray_UNLOADED_NPC_DATA_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x1405f7490  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_TESObjectREFR_4 {
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215;  // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSTSmallArrayHeapAllocator<4>>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215ArraySmall4 : BSTSmallArrayHeapAllocator<4>, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSPointerHandleTESObjectREFRBSUntypedPointerHandle215ArraySmall4::SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<4>> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, aiAllocSize, 4  /* sizeof(BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>) */);
}
}   // namespace ns_BSTArray_SetAllocSize_TESObjectREFR_4

// @f4 0x1405f7510  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BGSDialogueBranch_BSTArray_TESTopic_BSTScatterTableHeapAllocator {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSDialogueBranch(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BGSDialogueBranch_BSTArray_TESTopic_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSDialogueBranch(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSDialogueBranch_BSTArray_TESTopic_BSTScatterTableHeapAllocator

// @f4 0x1405f7660  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BGSBaseAlias_BSTArray_BSTScatterTableHeapAllocator {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSBaseAlias_BSTArray(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BGSBaseAlias_BSTArray_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSBaseAlias_BSTArray(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSBaseAlias_BSTArray_BSTScatterTableHeapAllocator

// @f4 0x1405f77b0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_TESQuest_TESFile_BSTScatterTableHeapAllocator {
struct Item {
    uint64_t key;
    uint64_t val;
    uint64_t pad10;
};

struct Entry {
    uint64_t key;
    uint64_t val;
    Entry* next;
};

extern "C" {
    Entry* BSTScatterTableKernel_GetNewEntry_TESQuest_TESFile(void* table, Entry* entries);
}

struct Table {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    Entry* sentinel;

    // Inserts a 24-byte scatter-table entry indexed by shifted pointer key.
    // src: reasoned name
    bool Insert(Entry* entries, uint32_t hash, const Item& item);
};

bool Table::Insert(Entry* apTable, uint32_t auiHashValue, const Item& apEntry) {
    bool inserted = false;
    if (apTable) {
        Entry* slot = &apTable[(capacity - 1) & auiHashValue];
        if (!slot->next) {
            memcpy_s(slot, sizeof(Entry), &apEntry, sizeof(Item));
            slot->next = sentinel;
            --freeCount;
            inserted = true;
        } else {
            Entry* spare = BSTScatterTableKernel_GetNewEntry_TESQuest_TESFile(this, apTable);
            uint32_t homeHash = (uint32_t)(slot->key >> 3);
            Entry* home = &apTable[homeHash & (capacity - 1)];
            if (slot == home) {
                memcpy_s(spare, sizeof(Entry), &apEntry, sizeof(Item));
                spare->next = slot->next;
                slot->next = spare;
            } else {
                Entry* prev = home;
                while (prev->next != slot) {
                    prev = prev->next;
                }
                memcpy_s(spare, sizeof(Entry), slot, sizeof(Entry));
                prev->next = spare;
                memcpy_s(slot, sizeof(Entry), &apEntry, sizeof(Item));
                slot->next = sentinel;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESQuest_TESFile_BSTScatterTableHeapAllocator

// @f4 0x1405f7910  bscore/bstbtree.h:291
namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_TESQuest_BSTScrapSet {
struct TreeNode {
    uint64_t keys[6];
    TreeNode* children[7];
    uint32_t keyCount;
};

struct TreeSplit {
    uint64_t key;
    TreeNode* right;
    TreeSplit() : right(0) {}
};

struct TreePosition {
    uint8_t* slot;
    uint32_t added;
    TreePosition(uint8_t* where) : slot(where), added(1) {}
};

struct Tree;
void* BSTObjectArenaScrapAlloc_Allocate(Tree* tree, uint32_t blockSize);
bool BSTBTreePolicy_InsertEntry_TESQuest_PreviousValueInvokedDetect(Tree* tree, TreeNode* node, uint32_t& splitNeeded,
                   TreeSplit& split, const uint64_t& key, const uint64_t& value,
                   TreePosition& position, bool replace);

struct Tree {
    uint64_t unk00;
    uint32_t count;
    uint32_t capacity;
    TreeNode* root;
    TreeNode* freeList;

    TreeNode* AllocNode() {
        TreeNode* node = freeList;
        if (node) {
            freeList = node->children[0];
        } else {
            node = (TreeNode*)BSTObjectArenaScrapAlloc_Allocate(this, 0x80);
            capacity += 6;
        }
        return node;
    }
};

bool BSTBTreePolicy_SetAtIfNotPresentImpl_TESQuest_BSTScrapSet(Tree* tree, const uint64_t& arKey, const uint64_t& arValue) {
    if (tree->root == 0) {
        TreeNode* first = tree->AllocNode();
        first->keyCount = 0;
        tree->root = first;
        first->children[0] = 0;
    }
    TreeNode* oldRoot = tree->root;
    TreeSplit split;
    uint32_t splitNeeded = 0;
    uint8_t found;
    TreePosition position(&found);
    bool inserted = BSTBTreePolicy_InsertEntry_TESQuest_PreviousValueInvokedDetect(tree, oldRoot, splitNeeded, split, arKey, arValue, position, true);
    if (splitNeeded) {
        TreeNode* newRoot = tree->AllocNode();
        newRoot->keyCount = 1;
        newRoot->children[0] = oldRoot;
        newRoot->keys[0] = split.key;
        newRoot->children[1] = split.right;
        tree->root = newRoot;
    }
    tree->count += position.added;
    return inserted;
}
}   // namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_TESQuest_BSTScrapSet

// @f4 0x1405f7a30  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BGSDialogueBranch_BSTArray_TESTopic_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSDialogueBranch_BSTArray_TESTopic_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSDialogueBranch(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BGSDialogueBranch_BSTArray_TESTopic_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSDialogueBranch_BSTArray_TESTopic_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BGSDialogueBranch(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSDialogueBranch_BSTArray_TESTopic_BSTScatterTableHeapAllocator

// @f4 0x1405f7ac0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BGSBaseAlias_BSTArray_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSBaseAlias_BSTArray_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSBaseAlias_BSTArray(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BGSBaseAlias_BSTArray_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSBaseAlias_BSTArray_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BGSBaseAlias_BSTArray(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSBaseAlias_BSTArray_BSTScatterTableHeapAllocator

// @f4 0x1405f7b50  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_TESQuest_TESFile_BSTScatterTableHeapAllocator {
struct Table {
    char header[0x20];
    void* entries;
};

bool BSTScatterTableKernel_SetAt_TESQuest_TESFile_NoOpPreviousValueFunctor(Table* table, void* entries, uint32_t hash, const uint64_t* key, void* value, void** slot);
void BSTScatterTableBase_Rehash_TESQuest_TESFile(Table* table);

// Inserts a keyed value, growing the table until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_TESQuest_TESFile_BSTScatterTableHeapAllocator(Table* table, const uint64_t* aKey, void* aValue)
{
    void* slot;
    uint32_t hash = (uint32_t)(*aKey >> 3);
    while (!BSTScatterTableKernel_SetAt_TESQuest_TESFile_NoOpPreviousValueFunctor(table, table->entries, hash, aKey, aValue, &slot)) {
        BSTScatterTableBase_Rehash_TESQuest_TESFile(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESQuest_TESFile_BSTScatterTableHeapAllocator

// @f4 0x1405f7c10  shared/tesforms/character/TESQuest.cpp:2414
namespace ns_CheckRefAgainstConditionsFunc_SetEvalData {
struct CheckRefAgainstConditionsFunc;

struct ConditionCheckParams
{
	char data[0x78];
};

struct CheckRefAgainstConditionsFunc
{
	char pad00[0x8];
	ConditionCheckParams ParamData;
	unsigned __int64 pConditions;
	unsigned __int64 pTimeOutRef;
	unsigned int uiTimeOutID;
	unsigned char bAllowDead;
	unsigned char bAllowDisabled;
	unsigned char bAllowReserved;
	unsigned char bAllowDestroyed;
	unsigned char bContinued;
    void SetEvalData(unsigned __int64 auiArg1, unsigned __int64 auiArg2, bool auiArg3, bool auiArg4, bool auiArg5, bool auiArg6);
};

void ConditionCheckParams_InitFromForm(void*, unsigned __int64);

void CheckRefAgainstConditionsFunc::SetEvalData(unsigned __int64 apConditions, unsigned __int64 apQuest, bool abAllowDead, bool abAllowDisabled, bool abAllowReserved, bool abAllowDestroyed)
{
	pConditions = apConditions;
	bAllowDead = (unsigned char)abAllowDead;
	bAllowDisabled = (unsigned char)((unsigned char)abAllowDisabled);
	bAllowReserved = (unsigned char)((unsigned char)abAllowReserved);
	bAllowDestroyed = (unsigned char)((unsigned char)abAllowDestroyed);
	uiTimeOutID = 0;
	pTimeOutRef = 0;
	bContinued = 0;
	ConditionCheckParams_InitFromForm(&ParamData, apQuest);
}
}   // namespace ns_CheckRefAgainstConditionsFunc_SetEvalData

// @f4 0x1405f7c60  shared/tesforms/character/TESQuestStage.h:59
// Reasoned: sets or clears flag bits in the byte at 0x2.
struct QUEST_STAGE_DATA_SetFlag_Object
{
    void QUEST_STAGE_DATA_SetFlag(uint8_t mask, bool on);

    uint8_t unk00[0x2];
    uint8_t flags; // 0x2
};

void QUEST_STAGE_DATA_SetFlag_Object::QUEST_STAGE_DATA_SetFlag(uint8_t mask, bool on)
{
    if (on)
        flags |= mask;
    else
        flags &= ~mask;
}

// @f4 0x1405f7c70  bscore/bstbtree.h:188
namespace ns_BSTBTreePolicy_Node_SetFromAccum_TESQuest {
struct ValuePair
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct Container
{
    uint64_t unknown000[1];
    uint8_t unknown008[0x28];
    uint64_t unknown030[1];
};

void BSTBTreePolicy_Node_SetFromAccum_TESQuest(Container* container, uint32_t auiIndex, const ValuePair* arAccum)
{
    uint64_t* slot = container->unknown000 + auiIndex;
    if (slot != nullptr)
    {
        *slot = arAccum->unknown000;
    }
    uint64_t value = arAccum->unknown008;
    ++auiIndex;
    container->unknown030[auiIndex] = value;
}
}   // namespace ns_BSTBTreePolicy_Node_SetFromAccum_TESQuest

// @f4 0x1405f7c90  shared/tesforms/character/TESQuestStage.h:216
namespace ns_TESQuestStageItem_SetHasLogEntry {
// Stand-in for the owner class until include/ defines it.
struct TESQuestStageItem {
    uint8_t unknown0[22];
    bool m_bHasLogEntry;
    void SetHasLogEntry(bool value);
};

// Stores the incoming value into the object's field.
void TESQuestStageItem::SetHasLogEntry(bool abHasLogEntry) { m_bHasLogEntry = abHasLogEntry; }
}   // namespace ns_TESQuestStageItem_SetHasLogEntry

// @f4 0x1405f7ca0  shared/tesforms/character/TESQuestStage.h:222
namespace ns_TESQuestStageItem_SetIndex {
// Stand-in for the owner class until include/ defines it.
struct TESQuestStageItem {
    uint8_t unknown0[21];
    bool ucIndex;
    void SetIndex(bool value);
};

// Stores the incoming value into the object's field.
void TESQuestStageItem::SetIndex(bool aucIndex) { ucIndex = aucIndex; }
}   // namespace ns_TESQuestStageItem_SetIndex

// @f4 0x1405f7cb0  shared/tesforms/character/BGSBaseAlias.h:105
namespace ns_BGSBaseAlias_SetIsForcedFromAlias {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt1CMask800(uint32_t* fields, bool abVal) {
    if (abVal) {
        fields[7] |= 0x800;
    } else {
        fields[7] &= ~0x800;
    }
}
}   // namespace ns_BGSBaseAlias_SetIsForcedFromAlias

// @f4 0x1405f7cd0  bscore/bstbtree.h:182
// The owning class is not identified yet: six 8-byte fields, then an inline
// array of 8-byte elements.
class Unk_Array
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30[1];

    void BSTBTreePolicy_Node_SetLeftEntryNode_TESQuest(uint32_t index, uint64_t value);
};

static_assert(offsetof(Unk_Array, unk30) == 0x30, "");

void Unk_Array::BSTBTreePolicy_Node_SetLeftEntryNode_TESQuest(uint32_t index, uint64_t value)
{
    unk30[index] = value;
}

// @f4 0x1405f7ce0  shared/tesforms/world/TESObjectREFR.h:1867
// src: REASONED copies the observed fields in order.
void CopyDword0ToD0And4ToD4And8ToD8(uint32_t* dest, const uint32_t* src) {
    dest[52] = src[0];
    dest[53] = src[1];
    dest[54] = src[2];
}

// @f4 0x1405f7d00  shared/tesforms/world/TESObjectREFR.h:1866
class bhkCharRigidBodyControllerCinfo;

// src: RTTI (slot 1 of bhkCharRigidBodyControllerCinfo's vtable); the function's name is not known. Stores the 16-byte
// vector it is given at +0xD0.
void TESObjectREFR_SetLocationOnReferenceSimple(bhkCharRigidBodyControllerCinfo* object, const __m128* value)
{
    *reinterpret_cast<__m128*>(reinterpret_cast<char*>(object) + 0xD0) = *value;
}

// @f4 0x1405f7d10  shared/tesforms/character/BGSBaseAlias.h:80
namespace ns_BGSBaseAlias_SetName {
struct BGSBaseAlias;

struct BGSBaseAlias
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    void SetName();
};

void BSFixedString_operator_assign(void*);

void BGSBaseAlias::SetName()
{
    BSFixedString_operator_assign(&m8);
}
}   // namespace ns_BGSBaseAlias_SetName

// @f4 0x1405f7d20  shared/tesforms/character/TESQuest.cpp:2517
namespace ns_CheckRefAgainstConditionsFunc_SetOutputArray {
struct CheckRefAgainstConditionsFunc {
    uint64_t unk00;
    uint64_t ParamData_pActionRef;
    uint64_t ParamData_pTargetRef;
    uint64_t ParamData_pScopeQuest;
    uint64_t ParamData_pScopeEvent;
    uint64_t ParamData_pScopeActor;
    uint64_t ParamData_pRunningPackageData;
    uint64_t ParamData_pObjectTemplateItem;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    void* pGoodDataArray;
    void SetOutputArray(void* value);
};

void CheckRefAgainstConditionsFunc::SetOutputArray(void* apOutArray) {
    pGoodDataArray = apOutArray;
}
}   // namespace ns_CheckRefAgainstConditionsFunc_SetOutputArray

// @f4 0x1405f7d30  shared/tesforms/character/BGSQuestObjective.h:112
namespace ns_BGSQuestObjective_SetOwner {
class TESQuest;
struct BGSQuestObjective {
    uint64_t strDisplayText;
    void* pOwnerQuest;
    void SetOwner(TESQuest* value);
};

void BGSQuestObjective::SetOwner(TESQuest* apQuest) {
    pOwnerQuest = apQuest;
}
}   // namespace ns_BGSQuestObjective_SetOwner

// @f4 0x1405f7d40  shared/tesforms/character/TESQuest.h:352
namespace ns_TESQuest_SetRepeatsConditions {
// TESQuest_SetRepeatsConditions: sets or clears flag 0x1000 of the 16-bit flags at +0xF4.
// src: reasoned (name unknown)
struct TESQuest {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t strFullName;  // 30
    uint64_t InstanceDataA_pBuffer;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t FileOffsetA_pBuffer;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t pAliasesA_pBuffer;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t pAliasedLocMap_pTerminator;  // A0
    uint64_t unkA8;  // A8
    uint64_t pAliasedLocMap_pTable;  // B0
    uint64_t hAliasedHandlesA_pBuffer;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t AliasAccessLock;  // D0
    uint64_t pNonDormantLocation;  // D8
    uint64_t pQuestCompleteXPGlobal;  // E0
    uint64_t cSWFFile;  // E8
    uint32_t data_fQuestDelayTime;  // F0
    uint16_t data_usFlags;  // F4

    void TESQuest_SetRepeatsConditions(bool a_set);
};

void TESQuest::TESQuest_SetRepeatsConditions(bool abVal)
{
    if (abVal) {
        data_usFlags |= 0x1000;
    } else {
        data_usFlags &= ~0x1000;
    }
}
}   // namespace ns_TESQuest_SetRepeatsConditions

// @f4 0x1405f7d60  bscore/bstbtree.h:186
namespace ns_BSTBTreePolicy_Node_SetRightEntryNode_TESQuest {
void BSTBTreePolicy_Node_SetRightEntryNode_TESQuest(unsigned __int64* values, unsigned int auiEntryIndex, unsigned __int64 apNode)
{
    values[static_cast<unsigned __int64>(auiEntryIndex + 1u) + 6] = apNode;
}
}   // namespace ns_BSTBTreePolicy_Node_SetRightEntryNode_TESQuest

// @f4 0x1405f7d70  shared/tesforms/character/TESQuest.h:357
namespace ns_TESQuest_SetRunOnce {
// TESQuest_SetRunOnce: sets or clears flag 0x100 of the 16-bit flags at +0xF4.
// src: reasoned (name unknown)
struct TESQuest {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t strFullName;  // 30
    uint64_t InstanceDataA_pBuffer;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t FileOffsetA_pBuffer;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t pAliasesA_pBuffer;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t pAliasedLocMap_pTerminator;  // A0
    uint64_t unkA8;  // A8
    uint64_t pAliasedLocMap_pTable;  // B0
    uint64_t hAliasedHandlesA_pBuffer;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t AliasAccessLock;  // D0
    uint64_t pNonDormantLocation;  // D8
    uint64_t pQuestCompleteXPGlobal;  // E0
    uint64_t cSWFFile;  // E8
    uint32_t data_fQuestDelayTime;  // F0
    uint16_t data_usFlags;  // F4

    void TESQuest_SetRunOnce(bool a_set);
};

void TESQuest::TESQuest_SetRunOnce(bool abVal)
{
    if (abVal) {
        data_usFlags |= 0x100;
    } else {
        data_usFlags &= ~0x100;
    }
}
}   // namespace ns_TESQuest_SetRunOnce

// @f4 0x1405f7d90  bscore/BSTArray.inl:380
namespace ns_BSTArray_BGSQuestInstanceText_BSTArrayHeapAllocator_SetSize {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_BGSQuestInstanceText_BSTArrayHeapAllocator_SetSize(PointerArray* array, uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (aiNewSize == array->base.size) {
        ok = true;
    } else if (aiNewSize > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(&array->allocator, aiNewSize, 8);
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(&array->allocator, aiNewSize, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = aiNewSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_BGSQuestInstanceText_BSTArrayHeapAllocator_SetSize

// @f4 0x1405f7e20  bscore/BSTArray.inl:380
namespace ns_BSTArray_UNLOADED_NPC_DATA_BSTArrayHeapAllocator_SetSize {
struct Anonymous_namespace_UNLOADED_NPC_DATA;  // `anonymous_namespace'::UNLOADED_NPC_DATA
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<`anonymous_namespace'::UNLOADED_NPC_DATA, BSTArrayHeapAllocator>
struct Anonymous_namespace_UNLOADED_NPC_DATAArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void BSTArray_UNLOADED_NPC_DATA_BSTArrayHeapAllocator_ConstructDefaultItems(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool Anonymous_namespace_UNLOADED_NPC_DATAArray::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 32  /* sizeof(`anonymous_namespace'::UNLOADED_NPC_DATA) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, 32  /* sizeof(`anonymous_namespace'::UNLOADED_NPC_DATA) */);
        }
        if (result) {
            BSTArray_UNLOADED_NPC_DATA_BSTArrayHeapAllocator_ConstructDefaultItems(size, aiNewSize - size);
        }
    } else if (aiNewSize >= size) {
        BSTArray_UNLOADED_NPC_DATA_BSTArrayHeapAllocator_ConstructDefaultItems(size, aiNewSize - size);
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_UNLOADED_NPC_DATA_BSTArrayHeapAllocator_SetSize

// @f4 0x1405f80a0  bscore/bstbtree.h:883
struct PairedSlots
{
    void* keys[7];
    void* values[7];
};

void BSTBTreePolicy_ShiftRight_TESQuest(PairedSlots* slots, uint32_t first, uint32_t last)
{
    uint32_t count = last - first;
    if (count)
    {
        const size_t index = first;
        const size_t bytes = static_cast<size_t>(count) * sizeof(void*);
        void** keys = slots->keys + index;
        memmove_s(keys + 1, bytes, keys, bytes);
        memmove_s(slots->values + (index + 1), bytes, slots->values + index, bytes);
    }
}

// @f4 0x1405f81a0  shared/tesforms/character/TESQuest.cpp:730
namespace ns_TESQuest_SwapAliasedRefsAt {
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

inline bool operator==(const ObjectRefHandle& a, const ObjectRefHandle& b) { return a.iBits == b.iBits; }

// BSTSmallArray<BSPointerHandle<TESObjectREFR>,1>: one handle kept inline, more on the heap.
class AliasedHandleArray {
public:
    ObjectRefHandle* QBuffer() { return uiUsingInternalBuffer ? reinterpret_cast<ObjectRefHandle*>(&Buffer) : static_cast<ObjectRefHandle*>(Buffer.pExternalBuffer); }
    ObjectRefHandle& operator[](unsigned int auiIndex) { return QBuffer()[auiIndex]; }

    unsigned int uiAllocSize : 31;            // 0x00
    unsigned int uiUsingInternalBuffer : 1;
    union {
        unsigned char InternalBuffer[8];
        void* pExternalBuffer;
    } Buffer;                                 // 0x08
    unsigned int uiSize;                      // 0x10
};

class TESQuest {
public:
    void SwapAliasedRefsAt(unsigned int auiAliasIndex, const ObjectRefHandle& ahOldRef, const ObjectRefHandle& ahNewRef);

    unsigned char ucUnk000[0xb8];
    AliasedHandleArray* hAliasedHandlesA;     // 0xb8: BSTArray<BSTSmallArray<ObjectRefHandle,1>> data
    unsigned int uiAliasedHandlesCapacity;    // 0xc0
    unsigned int uiAliasedHandlesSize;        // 0xc8
};

// src: PC_PDB_2019 0x1405f81a0
void TESQuest::SwapAliasedRefsAt(unsigned int auiAliasIndex, const ObjectRefHandle& ahOldRef, const ObjectRefHandle& ahNewRef)
{
    AliasedHandleArray& kHandles = hAliasedHandlesA[auiAliasIndex];
    unsigned int uiFound = 0xFFFFFFFF;
    for (unsigned int i = 0; i < kHandles.uiSize && uiFound == 0xFFFFFFFF; ++i) {
        if (kHandles[i] == ahOldRef)
            uiFound = i;
    }
    if (uiFound != 0xFFFFFFFF) {
        const ObjectRefHandle kNew = ahNewRef;
        kHandles[uiFound] = kNew;
    }
}
}   // namespace ns_TESQuest_SwapAliasedRefsAt

// @f4 0x1405f8240  bscore/bstevent.h:166
namespace ns_BSTEventSource_QuestStatus_Event_UnregisterSink {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_BSTEventSink_QuestStatus_Event_BSTArrayHeapAllocator_RemoveFast(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_QuestStatus_Event_UnregisterSink(ObjectLists* lists, ListedObject* pSink)
{
    if (!pSink) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = pSink;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_BSTEventSink_QuestStatus_Event_BSTArrayHeapAllocator_RemoveFast(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == pSink) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_QuestStatus_Event_UnregisterSink

// @f4 0x1405f83e0  bscore/bstevent.h:166
namespace ns_BSTEventSource_TESQuestEvent_Event_UnregisterSink {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_TESQuestEvent(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_TESQuestEvent_Event_UnregisterSink(ObjectLists* lists, ListedObject* pSink)
{
    if (!pSink) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = pSink;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast_TESQuestEvent(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == pSink) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_TESQuestEvent_Event_UnregisterSink

// @f4 0x1405f8580  shared/tesforms/character/BGSBaseAlias.h:160
namespace ns_BGSBaseAlias_UpdateLinkedAliases {
// src: PC_PDB_2019 0x141b10830
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, uint64_t value, unsigned int seed);
}

// src: PC_PDB_2019, alias load and owning quest types
class TESFile;
class TESQuest;


// src: PC_PDB_2019 0x1405f8580
class BGSBaseAlias {
public:
    virtual ~BGSBaseAlias();
    virtual bool Load(TESFile* file) = 0;
    virtual void InitItem(TESForm* owner) = 0;
    // src: reasoned names for the base alias virtual slots
    virtual unsigned int GetVMTypeID() const = 0;
    virtual const char* GetTypeString() const = 0;
    virtual void Clear() = 0;
    // src: PC_PDB_2019 0x14057e0f0, reference alias override
    virtual void UpdateFromExternalAlias() const = 0;

    void UpdateLinkedAliases() const;

private:
    BSFixedString AliasName;
    TESQuest* pOwningQuest;
    unsigned int uiAliasID;
    unsigned int uiFlags;
    unsigned short eFillType;
};

// src: PC_PDB_2019 0x140026fa0
template <class T>
struct BSTArrayConstIterator {
    const T& operator*() const { return *element; }
    bool operator!=(const BSTArrayConstIterator& other) const { return element != other.element; }
    BSTArrayConstIterator& operator++()
    {
        ++element;
        return *this;
    }

    const T* element;
};

// src: PC_PDB_2019, linked alias value type
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayConstIterator<T> begin() const
    {
        BSTArrayConstIterator<T> iterator = { nullptr };
        if (size) {
            iterator.element = static_cast<const T*>(this->data);
        }
        return iterator;
    }

    BSTArrayConstIterator<T> end() const
    {
        BSTArrayConstIterator<T> iterator = { nullptr };
        if (size) {
            iterator.element = static_cast<const T*>(this->data) + size;
        }
        return iterator;
    }
};

// src: PC_PDB_2019, linked alias map entry type
typedef BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator> LinkedAliases;

struct LinkedAliasEntry {
    const BGSBaseAlias* source;
    LinkedAliases* aliases;
    LinkedAliasEntry* next;
};

// src: reasoned roles in the linked alias table, bucket count, chain terminator, and buckets
extern unsigned int BGSBaseAlias_AllLinkedExternalMap_uiSize;
extern LinkedAliasEntry* BGSBaseAlias_AllLinkedExternalMap_pTerminator;
extern LinkedAliasEntry* BGSBaseAlias_AllLinkedExternalMap_pTable;

namespace {

// src: reasoned name, pointer hash for the linked alias map
inline unsigned int HashAlias(const BGSBaseAlias* const& alias)
{
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(alias), 0);
    return hash;
}

// src: reasoned name, kernel lookup in the linked alias map
// Q14: Keep the scatter-table kernel lookup inline.
__forceinline const LinkedAliasEntry* FindLinkedAliasEntry(const LinkedAliasEntry* buckets,
    unsigned int bucketCount, unsigned int hash, const BGSBaseAlias* const& alias)
{
    if (!buckets) {
        return nullptr;
    }

    const LinkedAliasEntry* entry = buckets + (static_cast<uint64_t>(bucketCount - 1) & hash);
    if (!entry || !entry->next) {
        return nullptr;
    }

    const LinkedAliasEntry* sentinel = BGSBaseAlias_AllLinkedExternalMap_pTerminator;
    do {
        if (entry->source == alias) {
            break;
        }

        // Q14: The lookup shares the result path for a null link and a matching entry.
        entry = entry->next;
        if (entry && entry == sentinel) {
            return nullptr;
        }
    } while (entry);

    return entry;
}

// src: reasoned name, retrieves the mapped alias array
inline bool GetLinkedAliases(const BGSBaseAlias* const& alias, LinkedAliases*& aliases)
{
    const unsigned int hash = HashAlias(alias);
    const LinkedAliasEntry* entry = FindLinkedAliasEntry(BGSBaseAlias_AllLinkedExternalMap_pTable, BGSBaseAlias_AllLinkedExternalMap_uiSize, hash, alias);
    if (!entry) {
        return false;
    }
    aliases = entry->aliases;
    return true;
}

} // namespace

// src: PC_PDB_2019 0x1405f8580
void BGSBaseAlias::UpdateLinkedAliases() const
{
    LinkedAliases* aliases;
    if (!GetLinkedAliases(this, aliases) || !aliases) {
        return;
    }

    for (BGSBaseAlias* alias : *aliases) {
        if (alias) {
            alias->UpdateFromExternalAlias();
        }
    }
}
}   // namespace ns_BGSBaseAlias_UpdateLinkedAliases

// @f4 0x1405f88e0  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_BGSRefAlias_BSTObjectArenaScrapAlloc_128_begin {
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x400;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_BGSRefAlias_BSTObjectArenaScrapAlloc_128_begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_BGSRefAlias_BSTObjectArenaScrapAlloc_128_begin

// @f4 0x1429d7030  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESQuest {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESQuest();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESQuest() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESQuest);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESQuest

// @f4 0x1429d7060  bsmain/bspointerhandlemanager.h:614
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESQuest {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESQuest(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESQuest

// @f4 0x1429d7070  bscore/BSTScatterTable.h:163
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}

// @f4 0x1429d70c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESQuest {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESQuest;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESQuest(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESQuest);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESQuest

// @f4 0x1429d70d0  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESQuest;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESQuest(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESQuest);
}

// @f4 0x1429d70e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESQuest {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESQuest;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESQuest(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESQuest);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESQuest

// @f4 0x1429d70f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESQuest {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESQuest;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESQuest(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESQuest);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESQuest

// @f4 0x1429d7100  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESQuest {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESQuest;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESQuest(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESQuest);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESQuest

// @f4 0x1429d7110  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESQuest {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESQuest;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESQuest(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESQuest);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESQuest

// @f4 0x1429d7120  shared/tesforms/character/TESQuest.cpp:102
namespace ns_init_TESQuest_ReservedFormMap {
extern uint8_t atexit_TESQuest_ReservedFormMap;
void* atexit_atonexit(void*);

void* init_TESQuest_ReservedFormMap(void) {
    return atexit_atonexit(&atexit_TESQuest_ReservedFormMap);
}
}   // namespace ns_init_TESQuest_ReservedFormMap

// @f4 0x1429d7130  shared/tesforms/character/TESQuest.cpp:105
namespace ns_init_TESQuest_hAliasTestCharacter {
extern int BSUntypedPointerHandle_21_5_hNull;
extern int TESQuest_hAliasTestCharacter;

void init_TESQuest_hAliasTestCharacter()
{
	TESQuest_hAliasTestCharacter = BSUntypedPointerHandle_21_5_hNull;
}
}   // namespace ns_init_TESQuest_hAliasTestCharacter

// @f4 0x1429d7140  shared/tesforms/character/TESQuest.cpp:104
namespace ns_init_TESQuest_pLocationsTestCharacter {
extern uint8_t atexit_TESQuest_pLocationsTestCharacter;
void* atexit_atonexit(void*);

void* init_TESQuest_pLocationsTestCharacter(void) {
    return atexit_atonexit(&atexit_TESQuest_pLocationsTestCharacter);
}
}   // namespace ns_init_TESQuest_pLocationsTestCharacter

// @f4 0x1429d7150  shared/tesforms/character/TESQuest.cpp:191
namespace ns_init_AliasAccessLock {
extern uint8_t AliasAccessLock;
void* BSReadWriteLock_ctor(void*);

void* init_AliasAccessLock(void) {
    return BSReadWriteLock_ctor(&AliasAccessLock);
}
}   // namespace ns_init_AliasAccessLock

// @f4 0x1429d7160  shared/tesforms/character/TESQuest.cpp:1108
namespace ns_init_ConditionCacheA {
extern unsigned char ConditionCacheA[];
extern unsigned char ConditionCacheA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_ConditionCacheA();

void init_ConditionCacheA()
{
    BSTArrayHeapAllocator_ctor(ConditionCacheA);
    BSTArrayBase_ctor(ConditionCacheA_iSize);
    atexit_atonexit(atexit_ConditionCacheA);
}
}   // namespace ns_init_ConditionCacheA

// @f4 0x1429d7190  bscore/bscoremath.h:47
namespace ns_init_DEG_15_TESQuest {
extern float DEG_1_TESQuest;
extern float real_41700000;
extern float DEG_15_TESQuest;

void init_DEG_15_TESQuest()
{
	DEG_15_TESQuest = real_41700000 * DEG_1_TESQuest;
}
}   // namespace ns_init_DEG_15_TESQuest

// @f4 0x1429d71b0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_TESQuest {
extern float DEG_TO_RAD_TESQuest;
extern float DEG_1_TESQuest;

void init_DEG_1_TESQuest()
{
    DEG_1_TESQuest = DEG_TO_RAD_TESQuest;
}
}   // namespace ns_init_DEG_1_TESQuest

// @f4 0x1429d71d0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TESQuest[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESQuest()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESQuest, 0);
}

// @f4 0x1429d71e0  shared/tesforms/character/TESQuest.cpp:118
namespace ns_init_HelloTopicSubtypeKeyword_DO {
extern unsigned char HelloTopicSubtypeKeyword_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_HelloTopicSubtypeKeyword_DO();

void init_HelloTopicSubtypeKeyword_DO()
{
    BGSDefaultObject_ctor(HelloTopicSubtypeKeyword_DO, "HelloTopicSubtypeKeyword_DO", 4, "Keyword indicating infos should be extracted from the hello topic.");
    atexit_atonexit(atexit_HelloTopicSubtypeKeyword_DO);
}
}   // namespace ns_init_HelloTopicSubtypeKeyword_DO

// @f4 0x1429d7220  shared/tesforms/character/TESQuest.cpp:119
namespace ns_init_IdleSubtypeKeyword_DO {
extern unsigned char IdleSubtypeKeyword_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_IdleSubtypeKeyword_DO();

void init_IdleSubtypeKeyword_DO()
{
    BGSDefaultObject_ctor(IdleSubtypeKeyword_DO, "IdleSubtypeKeyword_DO", 4, "Keyword indicating infos should be extracted from the idle topic.");
    atexit_atonexit(atexit_IdleSubtypeKeyword_DO);
}
}   // namespace ns_init_IdleSubtypeKeyword_DO

// @f4 0x1429d7260  shared/tesforms/character/TESQuest.cpp:2577
namespace ns_init_LocalStateData {
extern uint8_t LocalStateData_ConditionChecker_ParamData_pActionRef;
extern __declspec(align(16)) __m128i LocalStateData_ConditionChecker_pGoodDataArray;
extern __declspec(align(16)) __m128i LocalStateData_ConditionChecker_pConditions;
extern uint64_t LocalStateData_ConditionChecker_uiTimeOutID;
extern uint8_t LocalStateData_ConditionChecker_bContinued;
extern uint8_t LocalStateData_GoodLoadedRefs_pBuffer;
extern uint8_t LocalStateData_GoodLoadedRefs_iSize;
extern uint8_t LocalStateData_GoodUnloadedRefs_pBuffer;
extern uint8_t LocalStateData_GoodUnloadedRefs_iSize;
extern uint64_t LocalStateData_pTimeOutLoc;
extern uint32_t LocalStateData_bCheckedLoaded;
extern uint8_t atexit_LocalStateData;

uint8_t* ConditionCheckParams_ctor_TESCondition(uint8_t* fields);
void BSTArrayHeapAllocator_ctor(void* allocator);
void BSTArrayBase_ctor(void* array);
void atexit_atonexit(void* function);

// src: PC_PDB_2019 0x1429d7260
void anonymous_namespace_dynamic_initializer_for_LocalStateData()
{
    ConditionCheckParams_ctor_TESCondition(&LocalStateData_ConditionChecker_ParamData_pActionRef);
    uint8_t* allocator = &LocalStateData_GoodLoadedRefs_pBuffer;
    LocalStateData_ConditionChecker_uiTimeOutID = 0;
    __m128i zeroA = _mm_setzero_si128();
    __m128i zeroB = _mm_set1_epi32(0);
    _mm_store_si128(&LocalStateData_ConditionChecker_pGoodDataArray, zeroA);
    _mm_store_si128(&LocalStateData_ConditionChecker_pConditions, zeroB);
    LocalStateData_ConditionChecker_bContinued = 0;
    BSTArrayHeapAllocator_ctor(allocator);
    BSTArrayBase_ctor(&LocalStateData_GoodLoadedRefs_iSize);
    BSTArrayHeapAllocator_ctor(&LocalStateData_GoodUnloadedRefs_pBuffer);
    BSTArrayBase_ctor(&LocalStateData_GoodUnloadedRefs_iSize);
    LocalStateData_pTimeOutLoc = 0;
    LocalStateData_bCheckedLoaded = 0;
    *(uint8_t**)&LocalStateData_ConditionChecker_pGoodDataArray = allocator;
    atexit_atonexit(&atexit_LocalStateData);
}
}   // namespace ns_init_LocalStateData

// @f4 0x1429d7300  shared/tesforms/character/TESQuest.cpp:216
extern uint8_t atexit_PartialQuestDataFileMap;
void* atexit_atonexit(void*);

void* init_PartialQuestDataFileMap(void) {
    return atexit_atonexit(&atexit_PartialQuestDataFileMap);
}

// @f4 0x1429d7310  shared/tesforms/character/TESQuest.cpp:2576
namespace ns_init_TimedStateData {
// src: PC_PDB_2019 0x1429d7310 (static initialiser of a file-scope object); hand-written, callees by address.


union Block {
    __m128i quad;
    struct {
        void* first;
        uint64_t second;
    };
};

extern uint8_t TimedStateData_ConditionChecker_ParamData_pActionRef;
extern Block TimedStateData_ConditionChecker_pGoodDataArray;
extern Block TimedStateData_ConditionChecker_pConditions;
extern uint64_t TimedStateData_ConditionChecker_uiTimeOutID;
extern uint8_t TimedStateData_ConditionChecker_bContinued;
extern uint8_t TimedStateData_GoodLoadedRefs_pBuffer;
extern uint8_t TimedStateData_GoodLoadedRefs_iSize;
extern uint8_t TimedStateData_GoodUnloadedRefs_pBuffer;
extern uint8_t TimedStateData_GoodUnloadedRefs_iSize;
extern uint64_t TimedStateData_pTimeOutLoc;
extern uint32_t TimedStateData_bCheckedLoaded;

void ConditionCheckParams_ctor_TESCondition(void* params);
void BSTArrayHeapAllocator_ctor(void* allocator);
void BSTArrayBase_ctor(void* base);
void atexit_TimedStateData();

void init_TimedStateData()
{
    ConditionCheckParams_ctor_TESCondition(&TimedStateData_ConditionChecker_ParamData_pActionRef);
    TimedStateData_ConditionChecker_uiTimeOutID = 0;
    TimedStateData_ConditionChecker_pGoodDataArray.quad = _mm_set1_epi32(0);
    TimedStateData_ConditionChecker_pConditions.quad = _mm_setzero_si128();
    TimedStateData_ConditionChecker_bContinued = 0;
    BSTArrayHeapAllocator_ctor(&TimedStateData_GoodLoadedRefs_pBuffer);
    BSTArrayBase_ctor(&TimedStateData_GoodLoadedRefs_iSize);
    BSTArrayHeapAllocator_ctor(&TimedStateData_GoodUnloadedRefs_pBuffer);
    BSTArrayBase_ctor(&TimedStateData_GoodUnloadedRefs_iSize);
    TimedStateData_pTimeOutLoc = 0;
    TimedStateData_bCheckedLoaded = 0;
    TimedStateData_ConditionChecker_pGoodDataArray.first = &TimedStateData_GoodLoadedRefs_pBuffer;
    atexit(atexit_TimedStateData);
}
}   // namespace ns_init_TimedStateData

// @f4 0x1429d73b0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESQuest {
extern float fHk2BSScaleSC_TESQuest;
extern float fBS2HkScaleSC_TESQuest;

float init_bhkConvert_fBS2HkScaleSC_TESQuest()
{
    fBS2HkScaleSC_TESQuest = 1.0f / fHk2BSScaleSC_TESQuest;
    return 1.0f / fHk2BSScaleSC_TESQuest;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESQuest

// @f4 0x1429d73d0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESQuest {
extern float DEG_15_TESQuest;
extern float fMaxAngleToConsiderForwardC_TESQuest;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESQuest()
{
    fMaxAngleToConsiderForwardC_TESQuest = DEG_15_TESQuest;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESQuest

// @f4 0x1429d73f0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESQuest {
extern float DEG_15_TESQuest;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESQuest;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESQuest()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESQuest = DEG_15_TESQuest;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESQuest

// @f4 0x1429d7410  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_TESQuest {
extern float DEG_1_TESQuest;
extern float fSmallAngleS_TESQuest;

void init_Movement_Constants_fSmallAngleS_TESQuest()
{
    fSmallAngleS_TESQuest = DEG_1_TESQuest;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESQuest

// @f4 0x1429d7430  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESQuest {
extern float DEG_1_TESQuest;
extern float fSmallAngleSpeedS_TESQuest;

void init_Movement_Constants_fSmallAngleSpeedS_TESQuest()
{
    fSmallAngleSpeedS_TESQuest = DEG_1_TESQuest;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESQuest

// @f4 0x1429d74b0  shared/tesforms/character/TESQuest.cpp:189
namespace ns_init_sQuestFactory {
extern void* sQuestFactory;
extern void* ConcreteObjectFormFactory_TESQuest_80_46_5_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sQuestFactory();
int atexit_atonexit(void (*apFunc)());

void init_sQuestFactory()
{
	IFormFactory_RegisterFormFactory(0x50, &sQuestFactory);
	sQuestFactory = ConcreteObjectFormFactory_TESQuest_80_46_5_vftable;
	atexit_atonexit(atexit_sQuestFactory);
}
}   // namespace ns_init_sQuestFactory

// @f4 0x1429d74e0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_TESQuest {
// Fills a three-float global (x, y, z) with one value from another global.
// src: reasoned name unknown; kept as the placeholder.

extern float fBS2HkScaleSC_TESQuest;
extern float vBS2HkScaleSC_TESQuest;
extern float vBS2HkScaleSC_m128_f32_1_TESQuest;
extern float vBS2HkScaleSC_m128_f32_2_TESQuest;

void init_bhkConvert_vBS2HkScaleSC_TESQuest()
{
    float value = fBS2HkScaleSC_TESQuest;
    vBS2HkScaleSC_TESQuest = value;
    vBS2HkScaleSC_m128_f32_1_TESQuest = value;
    vBS2HkScaleSC_m128_f32_2_TESQuest = value;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TESQuest

// @f4 0x1429d7510  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_TESQuest {
extern float fHk2BSScaleSC_TESQuest;
extern float vHk2BSScaleSC_TESQuest;
extern float vHk2BSScaleSC_m128_f32_1_TESQuest;
extern float vHk2BSScaleSC_m128_f32_2_TESQuest;

void init_bhkConvert_vHk2BSScaleSC_TESQuest()
{
	vHk2BSScaleSC_TESQuest = fHk2BSScaleSC_TESQuest;
	vHk2BSScaleSC_m128_f32_1_TESQuest = fHk2BSScaleSC_TESQuest;
	vHk2BSScaleSC_m128_f32_2_TESQuest = fHk2BSScaleSC_TESQuest;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TESQuest

// @f4 0x142b6ee40
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESQuest {
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESQuest

// @f4 0x142b6eea0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESQuest {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESQuest()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESQuest

// @f4 0x142b6eeb0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESQuest {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESQuest()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESQuest

// @f4 0x142b6eec0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESQuest {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESQuest()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESQuest

// @f4 0x142b6eed0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESQuest {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESQuest()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESQuest

// @f4 0x142b6eee0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESQuest {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESQuest()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESQuest

// @f4 0x142b6eef0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESQuest {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESQuest()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESQuest

// @f4 0x142b6ef00
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESQuest_ReservedFormMap_at_8;
void BSTScatterTableBase_dtor_BGSAnimationSubGraphDataSingleton(void *object);

void atexit_TESQuest_ReservedFormMap() { BSTScatterTableBase_dtor_BGSAnimationSubGraphDataSingleton(&TESQuest_ReservedFormMap_at_8); }

// @f4 0x142b6ef10
namespace ns_atexit_TESQuest_pLocationsTestCharacter {
// The form part of a game object, in front of its reference count.
class FormPart
{
public:
    virtual ~FormPart();

    uint64_t unk08, unk10, unk18;
};

class ReferenceObject : public FormPart, public BSHandleRefObject
{
};
extern NiPointer<ReferenceObject> TESQuest_pLocationsTestCharacter;

// Exit-time destructor of the global counted pointer: gives back the reference it holds.
void atexit_TESQuest_pLocationsTestCharacter()
{
    TESQuest_pLocationsTestCharacter.~NiPointer<ReferenceObject>();
}
}   // namespace ns_atexit_TESQuest_pLocationsTestCharacter

// @f4 0x142b6ef40
namespace ns_atexit_ConditionCacheA {
struct StaticArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

extern StaticArray ConditionCacheA;

void BSTArray_SharedConditionCache_BSTArrayHeapAllocator_DestructItems(StaticArray* array, uint32_t first, uint32_t count); // destroys a range of items
void BSTArrayBase_dtor(BSTArrayBase* base);                                           // destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);                             // destructor

// Runs at exit: destroys the static array.
void atexit_ConditionCacheA()
{
    if (ConditionCacheA.data)
    {
        BSTArray_SharedConditionCache_BSTArrayHeapAllocator_DestructItems(&ConditionCacheA, 0, ConditionCacheA.size);
        ConditionCacheA.Deallocate();
        ConditionCacheA.size = 0;
    }
    BSTArrayBase_dtor(&ConditionCacheA);
    BSTArrayHeapAllocator_dtor(&ConditionCacheA);
}
}   // namespace ns_atexit_ConditionCacheA

// @f4 0x142b6efa0
namespace ns_atexit_HelloTopicSubtypeKeyword_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HelloTopicSubtypeKeyword_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_HelloTopicSubtypeKeyword_DO() { BGSDefaultObject_dtor(&HelloTopicSubtypeKeyword_DO); }
}   // namespace ns_atexit_HelloTopicSubtypeKeyword_DO

// @f4 0x142b6efb0
namespace ns_atexit_IdleSubtypeKeyword_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IdleSubtypeKeyword_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_IdleSubtypeKeyword_DO() { BGSDefaultObject_dtor(&IdleSubtypeKeyword_DO); }
}   // namespace ns_atexit_IdleSubtypeKeyword_DO

// @f4 0x142b6efc0
namespace ns_atexit_LocalStateData {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LocalStateData;
void FindRefConditionalStateData_dtor(void *object);

void atexit_LocalStateData() { FindRefConditionalStateData_dtor(&LocalStateData); }
}   // namespace ns_atexit_LocalStateData

// @f4 0x142b6efd0
namespace ns_atexit_PartialQuestDataFileMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PartialQuestDataFileMap_at_8;
void BSTScatterTableBase_dtor_TESQuest_TESFile(void *object);

void atexit_PartialQuestDataFileMap() { BSTScatterTableBase_dtor_TESQuest_TESFile(&PartialQuestDataFileMap_at_8); }
}   // namespace ns_atexit_PartialQuestDataFileMap

// @f4 0x142b6efe0
namespace ns_atexit_TimedStateData {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TimedStateData;
void FindRefConditionalStateData_dtor(void *object);

void atexit_TimedStateData() { FindRefConditionalStateData_dtor(&TimedStateData); }
}   // namespace ns_atexit_TimedStateData

// @f4 0x142b6eff0
namespace ns_atexit_QuestStatus_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_QuestStatus(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_TESQuest;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_TESQuest;
extern ElementArray evtSource_pSinksA_pBuffer_TESQuest;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_QuestStatus(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_QuestStatus_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_TESQuest);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_TESQuest);
    DestroyArray(&evtSource_pSinksA_pBuffer_TESQuest);
}
}   // namespace ns_atexit_QuestStatus_anonymous_namespace_QEventSource_evtSource

// @f4 0x142b6f0e0
namespace ns_atexit_TESQuestEvent_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_TESQuestEvent(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_TESQuest_2;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_TESQuest_2;
extern ElementArray evtSource_pSinksA_pBuffer_TESQuest_2;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_TESQuestEvent(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_TESQuestEvent_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_TESQuest_2);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_TESQuest_2);
    DestroyArray(&evtSource_pSinksA_pBuffer_TESQuest_2);
}
}   // namespace ns_atexit_TESQuestEvent_anonymous_namespace_QEventSource_evtSource
