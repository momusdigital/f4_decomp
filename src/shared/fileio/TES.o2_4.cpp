// Functions of shared/fileio/TES in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint2.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "shared/ManagedObject.h"
#include "shared/PolymorphicObject.h"
#include "types/ExtraDataList.h"
#include "enums/IO_TASK_PRIORITY.h"

// @f4 0x1400f41d0  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* TES_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x1400f41f0  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool TES_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::TES_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x1400f4230  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:74
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 hkMath_quadReciprocal_TES(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}

// @f4 0x1400f4250  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* TES_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1400f4260  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TES_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TES_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TES_lambda_3917b636_operator_call

// @f4 0x1400f42b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TES_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TES_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_TES_lambda_4b841932_operator_call

// @f4 0x1400f4320  bsmain/Setting.h:704
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int TES_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}

// @f4 0x1400f4380  bsmain/Setting.h:728
// TES_lambda_8070c6ed_operator_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item;

class Checker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item* a_item);  // 20
};

struct Callback {
    bool*              result;   // 00
    Checker* checker;  // 08

    uint32_t TES_lambda_8070c6ed_operator_call(void* a_key, Item* a_item);
};

uint32_t Callback::TES_lambda_8070c6ed_operator_call(void* a_key, Item* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}

// @f4 0x1400f43c0  shared/fileio/TES.cpp:10884
namespace ns_AddCellGrassTask_ctor {
extern "C" void QueuedFile_ctor(void* self, uint32_t a, uint32_t b, bool c);
extern "C" void TESObjectCELL_GetDataXandY(void* a, void* b, void* c);
extern "C" void* AddCellGrassTask_vftable;

struct AddCellGrassTask {
    void* vtable;
    uint8_t unk08[0x58];
    void* ptr60;
    uint32_t x;
    uint32_t y;
    uint8_t bCancel;
};

extern "C" AddCellGrassTask* AddCellGrassTask_ctor(AddCellGrassTask* self, void* arCell)
{
    QueuedFile_ctor(self, IO_TASK_PRIORITY_LOW, 0, true);
    self->vtable = &AddCellGrassTask_vftable;
    self->ptr60 = arCell;
    self->bCancel = 0;
    TESObjectCELL_GetDataXandY(arCell, &self->x, &self->y);
    return self;
}
}   // namespace ns_AddCellGrassTask_ctor

// @f4 0x1400f45a0  shared/fileio/TES.cpp:10482
namespace ns_AddCellGrassTask_Run {
struct AddCellGrassTask;

struct Member70_Object
{
	char data[0x8];
};

struct AddCellGrassTask
{
	char pad00[0x60];
	unsigned __int64 rCell;
	char pad68[0x8];
	Member70_Object k70;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BGSGrassManager;
void BGSGrassManager_AddCellGrass(unsigned __int64, unsigned __int64, void*);

void AddCellGrassTask_Run(AddCellGrassTask* apThis)
{
	BGSGrassManager_AddCellGrass(BSTSingletonSDMBase_pinstanceS_BGSGrassManager, apThis->rCell, &apThis->k70);
}
}   // namespace ns_AddCellGrassTask_Run

// @f4 0x1400f46d0  shared/fileio/TES.cpp:493
struct Object;
struct Owner;
Owner* LoadingStatusChanged_QEventSource(Object* object);
void BSTEventSource_LoadingStatusChanged_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void LoadingStatusChanged_UnregisterForEvent(Object* object)
{
    BSTEventSource_LoadingStatusChanged_Event_UnregisterSink(LoadingStatusChanged_QEventSource(object), object);
}

// @f4 0x1401082e0  shared/fileio/TES.cpp:10702
struct Target;
void BSTArray_NiPointer_TESObjectREFR_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int CollectReferences_operator_call(Target** slot)
{
    BSTArray_NiPointer_TESObjectREFR_BSScrapArrayAllocator_Add(*slot);
    return 1;
}

// @f4 0x140108300  shared/fileio/TES.cpp:10735
namespace ns_FindClosestReference_operator_call {
// src: PC_PDB_2019 0x140108300
// FindClosestReference::operator(), Shared/FileIO/TES.cpp

namespace BSContainer
{
enum ForEachResult
{
    kBreak = 0,
    kContinue = 1
};
}


// A 16-byte aligned point for SSE work.
struct __declspec(align(16)) NiPoint3A
{
    float x;
    float y;
    float z;

    NiPoint3A() {}
    NiPoint3A(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}

    NiPoint3A operator-(const NiPoint3A& o) const
    {
        NiPoint3A r;
        _mm_store_ps(&r.x, _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&o.x)));
        return r;
    }

    float SqrLength() const
    {
        __m128 v = _mm_load_ps(&x);
        v = _mm_mul_ps(v, v);
        __m128 t = _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 1, 2, 1));
        v = _mm_add_ss(v, t);
        t = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
        v = _mm_add_ss(v, t);
        return _mm_cvtss_f32(v);
    }
};

// The reference count base inside a reference.
class NiRefObject
{
public:
    virtual void Unused();
    virtual void Delete();

    long m_uiRefCount;
};

class TESObjectREFR
{
public:
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    NiRefObject counted;        // 0x20
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned long long unk40;
    unsigned long long unk48;
    unsigned long long unk50;
    unsigned long long unk58;
    unsigned long long unk60;
    unsigned long long unk68;
    unsigned long long unk70;
    unsigned long long unk78;
    unsigned long long unk80;
    unsigned long long unk88;
    unsigned long long unk90;
    unsigned long long unk98;
    unsigned long long unka0;
    unsigned long long unka8;
    unsigned long long unkb0;
    unsigned long long unkb8;
    unsigned long long unkc0;
    unsigned long long unkc8;
    NiPoint3A position;         // 0xd0
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer& operator=(T* p);
    NiPointer& operator=(const NiPointer& rhs);

    T* m_pObject;
};

template <class T>
NiPointer<T>& NiPointer<T>::operator=(const NiPointer<T>& rhs)
{
    T* old = m_pObject;
    T* p = rhs.m_pObject;
    if (old != p)
    {
        if (p)
            _InterlockedIncrement(&p->counted.m_uiRefCount);
        m_pObject = p;
        if (old)
        {
            NiRefObject* pBase = &old->counted;
            if ((_InterlockedDecrement(&pBase->m_uiRefCount) & 0x3ff) == 0)
                pBase->Delete();
        }
    }
    return *this;
}

template <class T>
NiPointer<T>& NiPointer<T>::operator=(T* p)
{
    if (m_pObject != p)
    {
        if (p)
            _InterlockedIncrement(&p->counted.m_uiRefCount);
        T* old = m_pObject;
        m_pObject = p;
        if (old)
        {
            NiRefObject* pBase = &old->counted;
            if ((_InterlockedDecrement(&pBase->m_uiRefCount) & 0x3ff) == 0)
                pBase->Delete();
        }
    }
    return *this;
}

class FindClosestReference
{
public:
    BSContainer::ForEachResult FindClosestReference_operator_call(NiPointer<TESObjectREFR>& aspRef) const;

    NiPoint3 m_origin;
    mutable float m_fClosestDist;
    NiPointer<TESObjectREFR>* m_pClosest;
};

BSContainer::ForEachResult FindClosestReference::FindClosestReference_operator_call(NiPointer<TESObjectREFR>& aspRef) const
{
    NiPoint3A delta = aspRef.m_pObject->position - NiPoint3A(m_origin);
    float dist = delta.SqrLength();
    if (dist >= m_fClosestDist)
        return BSContainer::kContinue;

    m_fClosestDist = dist;
    *m_pClosest = aspRef;
    return BSContainer::kContinue;
}
}   // namespace ns_FindClosestReference_operator_call

// @f4 0x1401083b0  shared/fileio/TES.cpp:8166
struct Entry;

// src: reasoned name from the eligibility check and pointer append.
int CollectEligibleEntry(BSTArrayHeapAllocator* allocator, Entry* entry)
{
    if (reinterpret_cast<const uint8_t*>(entry)[0x10A] == 1) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(allocator);
        BSTArrayBase* array = reinterpret_cast<BSTArrayBase*>(allocator + 1);
        uint32_t index = array->AddUninitialized(functor, allocator->capacity, sizeof(Entry*));
        if (index != static_cast<uint32_t>(-1)) {
            new (static_cast<Entry**>(allocator->data) + index) Entry*(entry);
        }
    }
    return 1;
}

// @f4 0x140108430  shared/fileio/TES.cpp:8458
namespace ns_RunCellTestFunctor_operator_call {
class TESForm;
struct TESFullName;
struct FormMethods {
    void* formOperations[58];
    const char* (*GetFormEditorID)(const TESForm*);
};
struct FullNameMethods {
    void* componentOperations[8];
    const char* (*GetFullName)(const TESFullName*);
};
class TESForm { public: FormMethods* methods; char formState[0x18]; };
struct TESFullName { FullNameMethods* names; void* strFullName; };
struct TESWorldSpace : TESForm, TESFullName {
    char worldData[0x1a8];
    NiPoint2 MinimumCoords, MaximumCoords;
};
class TES;
class TESObjectCELL;
extern TES* tes_2;
extern short uGridsToLoad_uValue_str;
extern void TES_SetWorldSpace(TES*, TESWorldSpace*, bool);
extern TESObjectCELL* TESWorldSpace_GetCellFromKey(const TESWorldSpace*, unsigned);
extern TESObjectCELL* TESWorldSpace_LoadCell(TESWorldSpace*, int, int);
extern void TES_TestCell(TES*, TESObjectCELL*, unsigned, unsigned __int64);

inline short CellCoordinate(float position) {
    float whole = static_cast<float>(static_cast<int>(position));
    float floored = position - whole >= 0.0f ? whole : whole - 1.0f;
    return static_cast<short>(static_cast<int>(floored) >> 12);
}

namespace BSContainer { enum ForEachResult { Stop, Continue }; }
namespace {
class RunCellTestFunctor {
public:
    unsigned __int64 testStartTime;
    unsigned testFlags;
    BSContainer::ForEachResult operator()(TESForm* apForm);
};

// src: PC_PDB_2019 0x140108430
BSContainer::ForEachResult RunCellTestFunctor::operator()(TESForm* apForm) {
    TESWorldSpace* world = static_cast<TESWorldSpace*>(apForm);
    if (world) {
        TES_SetWorldSpace(tes_2, world, true);
        short minX = CellCoordinate(world->MinimumCoords.x);
        short minY = CellCoordinate(world->MinimumCoords.y);
        short maxX = CellCoordinate(world->MaximumCoords.x);
        short maxY = CellCoordinate(world->MaximumCoords.y);
        const char* name = world->names->GetFullName(world);
        if (name && *name) world->methods->GetFormEditorID(world);
        short step = uGridsToLoad_uValue_str;
        for (short x = minX; x < maxX; x += step) {
            for (short y = minY; y < maxY; y += step) {
                unsigned key = (static_cast<unsigned>(x) << 16) | static_cast<unsigned short>(y);
                TESObjectCELL* cell = TESWorldSpace_GetCellFromKey(world, key);
                if (!cell) cell = TESWorldSpace_LoadCell(world, x, y);
                if (cell) TES_TestCell(tes_2, cell, testFlags, testStartTime);
            }
        }
    }
    return BSContainer::Continue;
}
}
}   // namespace ns_RunCellTestFunctor_operator_call

// @f4 0x140108650  shared/fileio/TES.cpp:1021
struct SceneObject;
struct WorldReference;
struct LinkedReference;


struct SceneVTable
{
    void (*destroy)(SceneObject*);
    void (*release)(SceneObject*);
    void (*objectMethods[4])();
    SceneObject* (*GetFadeNode)(SceneObject*);
    void (*sceneMethods[38])();
    void (*SetVisibility)(SceneObject*, uint8_t);
};

struct SceneObject
{
    SceneVTable* vtable;
    long references;
    unsigned char sceneState[0xfc];
    union
    {
        uint64_t flags;
        struct
        {
            uint64_t updateFlags : 14;
            uint64_t fadeEnabled : 1;
        } fadeState;
    };

    bool IsFadeEnabled() const { return fadeState.fadeEnabled != 0; }
    void AddReference() { _InterlockedIncrement(&references); }
    void Release()
    {
        if (_InterlockedDecrement(&references) == 0)
            vtable->release(this);
    }
};

struct WorldReferenceVTable
{
    void (*formMethods[140])();
    SceneObject* (*GetSceneObject)(WorldReference*);
};

struct BaseForm
{
    void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadOrder;
    uint8_t type;
};

struct WorldReference
{
    WorldReferenceVTable* vtable;
    unsigned char referenceState[0xd8];
    BaseForm* baseForm;
    void* parentCell;
    void* loadedData;
    void* referenceData;
    ExtraDataList* extraData;

    ExtraDataList* GetExtraData() const { return extraData; }
    SceneObject* GetSceneObject() { return vtable->GetSceneObject(this); }
};

struct ReferencePtr
{
    WorldReference* reference;

    WorldReference* Get() const { return reference; }
};

bool TESObjectREFR_IsMarker(WorldReference* reference);

struct VisibilityVisitor
{
    uint8_t visibility;

    uint32_t SetCullMarkersFunctor_operator_call(const ReferencePtr& target);
};

uint32_t VisibilityVisitor::SetCullMarkersFunctor_operator_call(const ReferencePtr& target)
{
    if (target.Get() && target.Get()->GetSceneObject())
    {
        if (TESObjectREFR_IsMarker(target.Get()) ||
            (target.Get()->GetExtraData()->GetPrimitive() && target.Get()->baseForm &&
             target.Get()->baseForm->type == 0x1b))
        {
            SceneObject* scene = target.Get()->GetSceneObject();
            scene->vtable->SetVisibility(scene, visibility);
        }

        SceneObject* scene = target.Get()->GetSceneObject();
        if (scene->IsFadeEnabled())
        {
            SceneObject* fade = scene->vtable->GetFadeNode(scene);
            if (fade)
            {
                fade->AddReference();
                fade->flags &= ~uint64_t(0x40000000);
                fade->Release();
            }
        }
    }
    return 1;
}

// @f4 0x140108730  shared/fileio/TES.cpp:1064
// addr: 0x140108730
// src: PC_PDB_2019 0x140108730
// src: public symbol name, PC_PDB_2019 0x140108730

struct Markers;
struct Ref {
    char pad0[0xE0];
    void* bound;
};

struct Functor {
    void* key;
    unsigned char flag;
};

struct RefHolder {
    Ref* ref;
};

typedef Markers* (*GetFn)(Ref*);
typedef void (*SetFn)(Markers*, unsigned char);

int SetCullMarkersMultiBoundFunctor_operator_call(Functor* self, RefHolder* h);
int SetCullMarkersMultiBoundFunctor_operator_call(Functor* self, RefHolder* h)
{
    Ref* r = h->ref;
    if (r && (*(GetFn**)r)[140](r) && h->ref->bound == self->key) {
        Markers* m = (*(GetFn**)h->ref)[140](h->ref);
        (*(SetFn**)m)[45](m, self->flag);
    }
    return 1;
}

// @f4 0x1401087a0
namespace ns_BSAutoQueuedResourceCollection_scalar_deleting_dtor_TESModelDB {
extern "C" void* BSAutoQueuedResourceCollection_TESModelDB_TESQueuedHandles_vftable[];
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void MemoryManager_Deallocate(void* mgr, void* ptr, bool zero);
extern "C" void QueuedFile_QueueMe(void* handles);

// Reference-counted handle block owned by a queued resource collection.
struct IOTask {
    virtual void DeleteThis(uint32_t freeMem);
    uint8_t pad08[0x28];
    volatile long refCount;
};

// Queued resource collection (TESQueuedHandles of TESModelDB): vtable at 0, handle block at 8.
struct QueuedCollection {
    void* vtbl;
    IOTask* handles;

    void* DeletingDtor(uint32_t flags);
};

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

// Releases the queued handles, drops the handle block reference and
// optionally frees the collection itself.
// src: reasoned name
void* QueuedCollection::DeletingDtor(uint32_t flags)
{
    vtbl = BSAutoQueuedResourceCollection_TESModelDB_TESQueuedHandles_vftable;
    if (handles) {
        QueuedFile_QueueMe(handles);
    }
    IOTask* block = handles;
    if (block && _InterlockedDecrement(&block->refCount) == 0) {
        block->DeleteThis(1);
    }
    if (flags & 1) {
        MemoryManager_Deallocate(GetMemMgr(), this, false);
    }
    return this;
}
}   // namespace ns_BSAutoQueuedResourceCollection_scalar_deleting_dtor_TESModelDB

// @f4 0x140108830
namespace ns_BSSimpleList_NiPointer_ImageSpaceModifierInstance_scalar_deleting_dtor {
struct MemoryManager;
struct ReferenceList;
struct ReferencedObject;
struct ReferenceLink;

typedef void (*ReferenceLinkCleanup)(ReferenceLink* link, void* context);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSSimpleList_NiPointer_ImageSpaceModifierInstance_RemoveAll(ReferenceList* list, ReferenceLinkCleanup cleanup, void* context);
void NiPointer_ImageSpaceModifierInstance_dtor(ReferenceList* list);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct ReferenceList
{
    ReferencedObject* reference;
    ReferenceLink* head;

    ReferenceList* BSSimpleList_NiPointer_ImageSpaceModifierInstance_scalar_deleting_dtor(uint32_t flags);
};

ReferenceList* ReferenceList::BSSimpleList_NiPointer_ImageSpaceModifierInstance_scalar_deleting_dtor(uint32_t flags)
{
    BSSimpleList_NiPointer_ImageSpaceModifierInstance_RemoveAll(this, 0, 0);
    NiPointer_ImageSpaceModifierInstance_dtor(this);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSSimpleList_NiPointer_ImageSpaceModifierInstance_scalar_deleting_dtor

// @f4 0x1401088a0
namespace ns_BSTArray_BGSDefaultObject_BSTArrayHeapAllocator_scalar_deleting_dtor {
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
void* BSTArray_BGSDefaultObject_BSTArrayHeapAllocator_scalar_deleting_dtor(ArrayObject* object, uint32_t flags)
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
}   // namespace ns_BSTArray_BGSDefaultObject_BSTArrayHeapAllocator_scalar_deleting_dtor

// @f4 0x140108920
namespace ns_BSTEventSink_PositionPlayerEvent_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTEventSink_PositionPlayerEvent_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTEventSink_PositionPlayerEvent_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTEventSink_PositionPlayerEvent_vftable;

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
}   // namespace ns_BSTEventSink_PositionPlayerEvent_scalar_deleting_dtor

// @f4 0x140108970
namespace ns_BSTEventSink_BSResource_Archive2_StreamOpenedEvent_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTEventSink_BSResource_Archive2_StreamOpenedEvent_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTEventSink_BSResource_Archive2_StreamOpenedEvent_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTEventSink_BSResource_Archive2_StreamOpenedEvent_vftable;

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
}   // namespace ns_BSTEventSink_BSResource_Archive2_StreamOpenedEvent_scalar_deleting_dtor

// @f4 0x1401089c0
namespace ns_BSResource_Entry_scalar_deleting_dtor_BGSDistantObjectBlock {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSResource_EntryBase_dtor(void* object);

void* BSResource_Entry_scalar_deleting_dtor_BGSDistantObjectBlock(void* object, unsigned int flags)
{
    BSResource_EntryBase_dtor(object);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSResource_Entry_scalar_deleting_dtor_BGSDistantObjectBlock

// @f4 0x140108a20
namespace ns_BSResource_Entry_scalar_deleting_dtor_BGSDistantTreeBlock {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSResource_EntryBase_dtor(void* object);

void* BSResource_Entry_scalar_deleting_dtor_BGSDistantTreeBlock(void* object, unsigned int flags)
{
    BSResource_EntryBase_dtor(object);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSResource_Entry_scalar_deleting_dtor_BGSDistantTreeBlock

// @f4 0x140108a80
namespace ns_BSResource_Entry_scalar_deleting_dtor_BGSTerrainChunk {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSResource_EntryBase_dtor(void* object);

void* BSResource_Entry_scalar_deleting_dtor_BGSTerrainChunk(void* object, unsigned int flags)
{
    BSResource_EntryBase_dtor(object);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSResource_Entry_scalar_deleting_dtor_BGSTerrainChunk

// @f4 0x140108ae0
namespace ns_NiPointer_TESObjectREFR_scalar_deleting_dtor {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

typedef void (*FUN_VTABLE_DTOR)(void*);

struct TESObjectREFR {
    void** vtable;
    volatile long refCount;
};

struct NiPointer_TESObjectREFR_scalar_deleting_dtor_Struct {
    TESObjectREFR* ptr;
};

extern "C" NiPointer_TESObjectREFR_scalar_deleting_dtor_Struct* NiPointer_TESObjectREFR_scalar_deleting_dtor(NiPointer_TESObjectREFR_scalar_deleting_dtor_Struct* self, int flags)
{
    TESObjectREFR* obj = self->ptr;
    if (obj != nullptr) {
        TESObjectREFR* base = reinterpret_cast<TESObjectREFR*>(
            reinterpret_cast<uint8_t*>(obj) + 0x20);
        long prev = _InterlockedExchangeAdd(&base->refCount, -1);
        if (((prev - 1) & 0x3ff) == 0) {
            FUN_VTABLE_DTOR dtor =
                reinterpret_cast<FUN_VTABLE_DTOR>(base->vtable[1]);
            dtor(base);
        }
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_NiPointer_TESObjectREFR_scalar_deleting_dtor

// @f4 0x140108b60
namespace ns_SettingT_INIPrefSettingCollection_scalar_deleting_dtor {
extern "C" void* SettingT_INIPrefSettingCollection_vftable;
extern "C" void SettingT_INIPrefSettingCollection_InitCollection(void* self);
extern "C" void Setting_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* SettingT_INIPrefSettingCollection_pCollection;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct SettingT_INIPrefSettingCollection {
    void* vtable;
};

extern "C" SettingT_INIPrefSettingCollection* SettingT_INIPrefSettingCollection_scalar_deleting_dtor(SettingT_INIPrefSettingCollection* self, uint32_t flags)
{
    self->vtable = &SettingT_INIPrefSettingCollection_vftable;
    SettingT_INIPrefSettingCollection_InitCollection(self);
    void* mgr = SettingT_INIPrefSettingCollection_pCollection;
    void** vt = *reinterpret_cast<void***>(mgr);
    reinterpret_cast<void(*)(void*, void*)>(vt[2])(mgr, self);
    Setting_dtor(self);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_SettingT_INIPrefSettingCollection_scalar_deleting_dtor

// @f4 0x140108be0
namespace ns_AddCellGrassTask_scalar_deleting_dtor {
struct AddCellGrassTask;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void QueuedFile_dtor(AddCellGrassTask* task);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void FreeTaskMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

AddCellGrassTask* AddCellGrassTask_scalar_deleting_dtor(AddCellGrassTask* task, uint32_t deleteFlags)
{
    QueuedFile_dtor(task);
    if (deleteFlags & 1)
        FreeTaskMemory(task);

    return task;
}
}   // namespace ns_AddCellGrassTask_scalar_deleting_dtor

// @f4 0x140108c40
namespace ns_BGSAutoWater_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BGSAutoWater_dtor(void* object);

void* BGSAutoWater_scalar_deleting_dtor(void* object, unsigned int flags)
{
    BGSAutoWater_dtor(object);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BGSAutoWater_scalar_deleting_dtor

// @f4 0x140108ca0
namespace ns_BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_BSMaterialDB {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_BSMaterialDB(void* apArg1, int apArg2)
{
    BSFixedString_dtor((char*)apArg1 + 8, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_BSMaterialDB

// @f4 0x140108d00
namespace ns_INIPrefSettingCollection_scalar_deleting_dtor {
class INIPrefSettingCollection {
public:
    void* INIPrefSettingCollection_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void SettingCollectionList_Setting_dtor(void* object);

void* INIPrefSettingCollection::INIPrefSettingCollection_scalar_deleting_dtor(unsigned int flags)
{
    SettingCollectionList_Setting_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_INIPrefSettingCollection_scalar_deleting_dtor

// @f4 0x140108d60
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ModelLoader_dtor(void* object);

void* ModelLoader_scalar_deleting_dtor(void* object, unsigned int flags)
{
    ModelLoader_dtor(object);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}

// @f4 0x140108dc0
namespace ns_TES_ParticleObjectCache_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void TES_ParticleObjectCache_dtor(void* object);

void* TES_ParticleObjectCache_scalar_deleting_dtor(void* object, unsigned int flags)
{
    TES_ParticleObjectCache_dtor(object);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_TES_ParticleObjectCache_scalar_deleting_dtor

// @f4 0x140108e20
namespace ns_TES_scalar_deleting_dtor {
class TES {
public:
    void* TES_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void TES_dtor(void* object);

void* TES::TES_scalar_deleting_dtor(unsigned int flags)
{
    TES_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_TES_scalar_deleting_dtor

// @f4 0x140108e80
namespace ns_TESDataHandler_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void TESDataHandler_dtor(void* object);

void* TESDataHandler_scalar_deleting_dtor(void* object, unsigned int flags)
{
    TESDataHandler_dtor(object);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_TESDataHandler_scalar_deleting_dtor

// @f4 0x140108ee0
namespace ns_TESIdleManager_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void TESIdleManager_dtor(void* object);

void* TESIdleManager_scalar_deleting_dtor(void* object, unsigned int flags)
{
    TESIdleManager_dtor(object);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_TESIdleManager_scalar_deleting_dtor

// @f4 0x140108f40
namespace ns_TESWaterSystem_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void TESWaterSystem_dtor(void* object);

void* TESWaterSystem_scalar_deleting_dtor(void* object, unsigned int flags)
{
    TESWaterSystem_dtor(object);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_TESWaterSystem_scalar_deleting_dtor
