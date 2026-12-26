// src/f4staging/f4blk_1400c0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <atomic>
#include "BSFixedString.h"
#include "BSSimpleList.h"
#include <string.h>
#include <pshpack1.h>
#include <poppack.h>
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"

// @f4 0x1400c9030
namespace f4m_1400c9030 {
// src: PDB 1.10.155
struct BSExtraData {
    virtual void CompareImpl(const BSExtraData* other) = 0;
    void* next;
    unsigned short flags;
    unsigned char type;
};

// src: PDB 1.10.155
struct AnimGraphManagerPtr;

// src: PDB 1.10.155
struct BSAnimationGraphManager {
    virtual void DeletingDestructor(int flags) = 0;
    volatile long refCount; // +8
};

// src: PDB 1.10.155
struct AnimGraphManagerPtr {
    BSAnimationGraphManager* pPtr; // +0
};

// src: PDB 1.10.155
struct SubgraphHandle {
    unsigned char data[0x20];
};

// src: PDB 1.10.155
struct SubGraphHandleArray {
    SubgraphHandle* pBuffer; // +0
};

// IAnimationGraphManagerHolder vtable order.  src: PDB 1.10.155
struct IAnimationGraphManagerHolder {
    virtual void Destroy() = 0;                                              // +0x00
    virtual bool NotifyAnimationGraphImpl(const void* name) = 0;             // +0x08
    virtual void EventSuccessfullyProcessed() = 0;                           // +0x10
    virtual void ModifyInitialAnimationStateImpl(bool value) = 0;            // +0x18
    virtual bool GetAnimationGraphManagerImpl(AnimGraphManagerPtr* out) = 0;  // +0x20
};

// src: PDB 1.10.155
struct SimpleAnimationGraphManagerHolder : IAnimationGraphManagerHolder {
    AnimGraphManagerPtr spAnimationGraphManager; // +0x08
    void* spLoadingTask;                          // +0x10
};

// AnimationSystemUtils::ReleaseSubGraph  src: PDB 1.10.155
extern void FUN_140803be0(AnimGraphManagerPtr* anim, SubgraphHandle* subgraphs);

// src: PDB 1.10.155
struct ExtraAnimGraphPreload : BSExtraData, SimpleAnimationGraphManagerHolder {
    SubGraphHandleArray SubGraphHandleA; // +0x30
    char pad[0x12C];                     // +0x38
    bool bTaskCompleted;                 // +0x164

    // ReleaseFurnitureSubgraph  src: PDB 1.10.155
    void FUN_1400c9030();
};

void ExtraAnimGraphPreload::FUN_1400c9030()
{
    if (bTaskCompleted)
    {
        AnimGraphManagerPtr spanimGraphMgr;
        spanimGraphMgr.pPtr = nullptr;

        if (GetAnimationGraphManagerImpl(&spanimGraphMgr))
            FUN_140803be0(&spanimGraphMgr, &SubGraphHandleA.pBuffer[5]);

        BSAnimationGraphManager* manager = spanimGraphMgr.pPtr;
        if (manager != nullptr)
        {
            if (_InterlockedDecrement(&manager->refCount) == 0)
                manager->DeletingDestructor(1);
        }
    }
}
}   // namespace f4m_1400c9030

// @f4 0x1400c90a0
namespace f4m_1400c90a0 {
void FUN_140d09eb0(void*, void*, uint32_t, uint32_t, uint32_t);

void FUN_1400c90a0(char* self, void* arg)
{
    FUN_140d09eb0(arg, self + 0x18, 1, 1, 0);
    FUN_140d09eb0(arg, self + 0x19, 1, 1, 0);
}
}   // namespace f4m_1400c90a0

// @f4 0x1400c9100
namespace f4m_1400c9100 {
void FUN_140d06e20(void*, void*, uint32_t, uint32_t);

void FUN_1400c9100(char* self, void* arg)
{
    FUN_140d06e20(arg, self + 0x18, 1, 1);
    FUN_140d06e20(arg, self + 0x19, 1, 1);
}
}   // namespace f4m_1400c9100

// @f4 0x1400c9150
namespace f4m_1400c9150 {
void FUN_140d0a110(void*, uint32_t);

struct S {
    char pad[8];
    char* data;
    uint32_t cap;
    uint32_t pos;
};

void FUN_1400c9150(uint32_t* src, S* arr)
{
    uint32_t pos = arr->pos;
    uint32_t v = src[6];
    uint32_t n = pos + 4;
    if (n > arr->cap)
        FUN_140d0a110(arr, n);
    uint32_t p = arr->pos;
    char* data = arr->data;
    *(uint32_t*)(p + data) = v;
    arr->pos = n;
}
}   // namespace f4m_1400c9150

// @f4 0x1400c91a0
namespace f4m_1400c91a0 {
void FUN_140d06e20(void* a1, void* a2, uint32_t a3, uint32_t a4);

void FUN_1400c91a0(char* a1, void* a2)
{
    FUN_140d06e20(a2, a1 + 0x18, 4, 4);
}
}   // namespace f4m_1400c91a0

// @f4 0x1400c9410
namespace f4m_1400c9410 {
struct ContainerObject_1400c9410 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* data;
};

void FUN_140d09a20(void* data, int count, int index);

void FUN_1400c9410(ContainerObject_1400c9410* container, void* data) {
    FUN_140d09a20(data, *(int*)((uint8_t*)container->data + 0x14), 0);
}
}   // namespace f4m_1400c9410

// @f4 0x1400c9430
namespace f4m_1400c9430 {
uint64_t FUN_140d06bc0(uint64_t, uint64_t);
uint64_t FUN_140152c90(uint32_t);
uint64_t FUN_142936c62(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_1436d2f18[];
extern unsigned char DAT_1436cb140[];

uint64_t FUN_1400c9430(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    outputValue1 = 0;
    FUN_140d06bc0(arg2, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value3 = outputValue1;
    const uint64_t callResult2 = FUN_140152c90(value3);
    const uint64_t callResult3 = FUN_142936c62(callResult2, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436d2f18), 0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = callResult3;
    return callResult3;
}
}   // namespace f4m_1400c9430

// @f4 0x1400c94c0
namespace f4m_1400c94c0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int FUN_1400c94c0(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1400c94c0

// @f4 0x1400c94f0
namespace f4m_1400c94f0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int FUN_1400c94f0(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1400c94f0

// @f4 0x1400c9530
namespace f4m_1400c9530 {
void FUN_140011500(void*);

int FUN_1400c9530(void** self)
{
    FUN_140011500(*self);
    return true;
}
}   // namespace f4m_1400c9530

// @f4 0x1400c9560
namespace f4m_1400c9560 {
void FUN_1400115b0(void*);

int FUN_1400c9560(void** self)
{
    FUN_1400115b0(*self);
    return true;
}
}   // namespace f4m_1400c9560

// @f4 0x1400c9610
namespace f4m_1400c9610 {
// src: PC_PDB_2019 0x1400c9610

extern "C" bool FUN_140023870(const void* handle, void** out);
extern "C" bool FUN_140da6f10(const void* self, const void* other);

struct Handle { void* opaque; };
struct RefHeader { void** vtable; std::atomic<long> refCount; };
struct Actor { char pad[0x20]; RefHeader hdr; };
struct NiPointer { Actor* ptr; };
struct Closure { Actor* target; };

int FUN_1400c9610(Closure* self, Handle& iter, bool& abRemove)
{
        Handle* piter = &iter;

    unsigned int remove = 0;
    NiPointer spactor;
    spactor.ptr = (Actor*)remove;
    FUN_140023870(&iter, (void**)&spactor);
    Actor* a = spactor.ptr;
    if (a == nullptr || !FUN_140da6f10(a, self->target))
        remove = 1;
    *((unsigned char*)&abRemove) = (unsigned char)remove;
    if (a != nullptr)
    {
        RefHeader* hdr = &a->hdr;
        long prev = hdr->refCount.fetch_sub(1) - 1;
        if ((prev & 0x3ff) == 0) { void** vt=hdr->vtable; ((void(*)(RefHeader*))vt[1])(hdr); }
    }
    return 1;
}
}   // namespace f4m_1400c9610

// @f4 0x1400c9800
namespace f4m_1400c9800 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

class TESObjectREFR;

// The engine's pointer handle.  src: PC_PDB_2019
template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& o) : m_handle(o.m_handle) {}
    unsigned int m_handle;
};

// The typed pointer handle.  src: PC_PDB_2019
template <class T, class H>
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& o) : m_handle(o.m_handle) {}
    H m_handle;
};

// The activate data attached to a reference.  src: PC_PDB_2019
struct REF_ACTIVATE_DATA
{
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActivateRef;   // 0x00
    float fActivateDelay;   // 0x04
};

// The reference.  src: PC_PDB_2019
class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};

// Finds the activate data for the reference's handle.
// src: PC_PDB_2019 0x1400c9800
REF_ACTIVATE_DATA* GetActivateDataFromList_1400c9800(TESObjectREFR* apRef, BSSimpleList<REF_ACTIVATE_DATA*>* apList)
{
    if (apRef == NULL)
        return NULL;

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > href = apRef->GetHandle();

    if (apList == NULL)
        return NULL;

    BSSimpleList<REF_ACTIVATE_DATA*>* node = apList;
    while (node && (node->m_pkNext || node->m_item))
    {
        REF_ACTIVATE_DATA* item = node->m_item;
        if (item->hActivateRef.m_handle.m_handle == href.m_handle.m_handle)
            return item;
        node = node->m_pkNext;
    }
    return NULL;
}
}   // namespace f4m_1400c9800

// @f4 0x1400c9900
namespace f4m_1400c9900 {
struct RefCounted_1400c9900
{
    void** vtable;             
    long count;                
    uint32_t unk0c;            
    uint32_t unk10;            
};

struct Context_1400c9900
{
    void** source;             
    bool* flag;                
};

uint32_t* FUN_140411410(void* container, uint32_t* key);

int FUN_1400c9900(Context_1400c9900* context, RefCounted_1400c9900** refPtr)
{
    RefCounted_1400c9900* ref = *refPtr;
    if (ref != 0)
    {
        void** source = context->source;
        uint32_t expected = ref->unk10;
        uint32_t key;
        uint32_t* found = FUN_140411410(*source, &key);
        if (expected == *found)
            goto checked;
    }
    *context->flag = false;

checked:
    RefCounted_1400c9900* released = *refPtr;
    int result = (*context->flag != 0);
    if (released != 0)
    {
        if (_InterlockedDecrement(&released->count) == 0)
            ((void (*)(RefCounted_1400c9900*, int))released->vtable[0])(released, 1);
    }
    return result;
}
}   // namespace f4m_1400c9900

// @f4 0x1400c9980
namespace f4m_1400c9980 {
// src: reasoned (a form: id at 0x14)
struct Form_1400c9980
{
    uint8_t  unk00[0x14];
    uint32_t formID; // 0x14
};

// Orders forms by descending form id (0 when either is missing).
int32_t FUN_1400c9980(Form_1400c9980* const* a, Form_1400c9980* const* b)
{
    int32_t result = 0;
    if (*b && *a)
    {
        uint32_t x = (*b)->formID;
        uint32_t y = (*a)->formID;
        if (x > y)
            return -1;
        if (x < y)
            result = 1;
    }
    return result;
}
}   // namespace f4m_1400c9980

// @f4 0x1400c99c0
namespace f4m_1400c99c0 {
struct Item_1400c99c0
{
    char pad[0x14];
    uint32_t key;       // 0x14
};

int FUN_1400c99c0(Item_1400c99c0* lhs, Item_1400c99c0** rhs)
{
    int result = 0;
    if (*rhs && lhs)
    {
        uint32_t a = (*rhs)->key;
        uint32_t b = lhs->key;
        if (a > b)
            return -1;
        if (a < b)
            result = 1;
    }
    return result;
}
}   // namespace f4m_1400c99c0

// @f4 0x1400c9a00
namespace f4m_1400c9a00 {
void* FUN_1400c9a00(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_1400c9a00

// @f4 0x1400c9a10
namespace f4m_1400c9a10 {
// src: PDB 1.10.155 (class, struct, member, method, parameter, enumeration and layout of the stand-in types; untouched ranges are gaps named by their offset)

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (class and its virtual destructor)
class TESForm
{
public:
    virtual ~TESForm();
};

class TESObjectREFR;
class Actor;

namespace BSStringPool
{
    class Entry;
}

// src: PDB 1.10.155 (member, the size, 0x4)
struct BSIntrusiveRefCounted
{
    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (the intrusive reference-count policy: Acquire and Release with their parameters)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr);
    static void Release(T* apPtr);
};

// src: PDB 1.10.155 (class template, member at its offset, the size, 0x8)
template <class T, template <class> class TRefCountPolicy>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

namespace ExtraAnimSounds
{
    // src: PDB 1.10.155 (class, base, members at their offsets, the size, 0x18)
    class SoundData : public BSIntrusiveRefCounted
    {
    public:
        BSFixedString NodeName;
        unsigned int DescriptorID;
    };
}

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (member, the constructors, members at their offsets, the size, 0x3)
struct BGSNumericIDIndex
{
    BGSNumericIDIndex();
    uint8_t cData1;
    uint8_t cData2;
    uint8_t cData3;
};

// src: PDB 1.10.155 (member, the constructors, member at its offset, the size, 0x4)
class BGSChangeFlags
{
public:
    BGSChangeFlags(int aiFlags);
    BGSChangeFlags();

    int iFlags;
};

// src: PDB 1.10.155 (member, the constructor, member at its offset, the size, 0x1)
struct BGSSaveLoadFormInfo
{
    BGSSaveLoadFormInfo();

    unsigned char cData;
};

// src: PDB 1.10.155 (members): the form header is packed, as the PDB lays it out (the change flags at 3)
struct BGSSaveLoadFormHeader
{
    BGSNumericIDIndex FormIDIndex;
    BGSChangeFlags iChangeFlags;
    BGSSaveLoadFormInfo FormInfo;
    unsigned char cVersion;
};

// src: PDB 1.10.155 (base, the virtual destructor, SaveString and its parameters, the SaveSimpleData template,
// ExpandBuffer and its parameter, members at their offsets, the size, 0x18); SaveSimpleData grows the buffer
// when needed, as the game's own copies of it do
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveString(const char* apString, unsigned int aiUnusuedMetaDataArg);
    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize, unsigned int aiUnusuedMetaDataArg);

    void SaveData(const unsigned int* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned int))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned int), aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int uiNewPosition = iBufferPosition + sizeof(T);
        if (uiNewPosition > iBufferSize)
            ExpandBuffer(uiNewPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = uiNewPosition;
    }

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;

protected:
    void ExpandBuffer(unsigned int auiMinSize);
};

// src: PDB 1.10.155 (base, the virtual slots, members at their offsets, the size, 0x30)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    virtual TESForm* GetForm();
    virtual class TESObjectREFR* GetReference();
    virtual Actor* GetActor();

    BGSSaveLoadFormHeader Header;
    TESForm* pForm;
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda capture)
class lambda_16ee2c427cd40dc5fd65c8f5d03528f0
{
public:
    BGSSaveFormBuffer*& apSaveGameBuffer;

    BSContainer::ForEachResult operator()(const BSFixedString& soundKey,
                                          const BSTSmartPointer<ExtraAnimSounds::SoundData, BSTSmartPointerIntrusiveRefCount>& spdata) const;
};

// src: PDB 1.10.155 0x1400c9a10
BSContainer::ForEachResult lambda_16ee2c427cd40dc5fd65c8f5d03528f0::operator()(
    const BSFixedString& soundKey, const BSTSmartPointer<ExtraAnimSounds::SoundData, BSTSmartPointerIntrusiveRefCount>& spdata) const
{
    apSaveGameBuffer->SaveString(soundKey.QString(), 0);
    apSaveGameBuffer->SaveString(spdata->NodeName.QString(), 0);
    apSaveGameBuffer->SaveData(&spdata->DescriptorID, sizeof(spdata->DescriptorID), 0);
    return BSContainer::Continue;
}
}   // namespace f4m_1400c9a10

// @f4 0x1400c9c30
namespace f4m_1400c9c30 {
struct EffectSource;

struct Effect
{
    void* vtable;
    uint64_t flags;
    EffectSource* source;
};

struct EffectWeights
{
    void* owner;
    void* allocator;
    uint64_t flags;
    float* values;
    uint64_t capacity;
    uint32_t count;
};

inline void ClampWeight(float& weight, float minimum, float maximum)
{
    if (weight > maximum)
        weight = maximum;
    else if (!(weight >= minimum))
        weight = minimum;
}

struct WeightVisitor
{
    EffectSource* source;
    uint32_t* index;
    EffectWeights* weights;
    const float* decrement;
    bool* depleted;

    uint32_t FUN_1400c9c30(const Effect* effect);
};

uint32_t WeightVisitor::FUN_1400c9c30(const Effect* effect)
{
    bool found = false;
    if (effect->source == source)
    {
        EffectWeights* array = weights;
        const uint32_t position = *index;
        if (position < array->count && array->values[position] > 0.0f)
        {
            array->values[position] -= *decrement;
            *depleted = weights->values[*index] <= 0.0f;
            float& weight = weights->values[*index];
            const float upper = weights->values[*index];
            ClampWeight(weight, 0.0f, upper);
        }
        found = true;
    }
    else
    {
        ++*index;
    }
    return found ? 1u : 0u;
}
}   // namespace f4m_1400c9c30

// @f4 0x1400c9cf0
namespace f4m_1400c9cf0 {
void* FUN_1400c9cf0(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_1400c9cf0

// @f4 0x1400c9d00
namespace f4m_1400c9d00 {
extern "C" void FUN_1400c7a00(void* p);
int FUN_1400c9d00(void** a) { FUN_1400c7a00(*a); return 1; }
}   // namespace f4m_1400c9d00

// @f4 0x1400c9d40
namespace f4m_1400c9d40 {
struct WeightSource;

// BSTArray<float>: the shared heap block followed by the element count.
struct FloatArray : BSTArrayHeapAllocator, BSTArrayBase
{
    float* items() const { return static_cast<float*>(data); }

    // Grows the array by one slot and stores the value in it.
    void PushBack(const float& value)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = AddUninitialized(allocator, capacity, sizeof(float));
        if (index != (uint32_t)-1)
            new (&items()[index]) float(value);
    }
};

// Collector of weights.
struct WeightCollector
{
    uint8_t unk00[0x18];
    FloatArray weights;  // 0x18
};

// State shared with the per-item callback.
struct WeightVisit
{
    WeightCollector* collector;
    bool* valid;  // 0x08
};

extern const float DAT_1436d2ea0;

float FUN_141d805c0(WeightSource* source);

// Records the item's scaled weight, or marks the collection invalid for a non-positive weight;
// returns true when the walk should stop.
bool FUN_1400c9d40(WeightVisit* visit, WeightSource* source)
{
    float weight = FUN_141d805c0(source);
    if (weight > 0.0f)
        visit->collector->weights.PushBack(weight * DAT_1436d2ea0);
    else
        *visit->valid = false;
    return *visit->valid == false;
}
}   // namespace f4m_1400c9d40

// @f4 0x1400c9df0
namespace f4m_1400c9df0 {
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_1400c9df0(ScrapPointerArray** self, void* item)
{
    if (item) {
        ScrapPointerArray* a = *self;
        uint32_t capacity = a->allocator.capacity;
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&a->allocator);
        uint32_t index = a->base.AddUninitialized(functor, capacity, 8);
        if (index != (uint32_t)-1) {
            void** slot = static_cast<void**>(a->allocator.data) + index;
            if (slot)
                *slot = item;
        }
    }
    return 0;
}
}   // namespace f4m_1400c9df0

// @f4 0x1400c9e80
namespace f4m_1400c9e80 {
template <class T>
struct BSScrapArray : BSScrapArrayAllocator, BSTArrayBase {
    __forceinline void push_back(const T& value) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xffffffff) {
            new (&static_cast<T*>(data)[index]) T(value);
        }
    }
};

struct TESForm;

struct FormCollector {
    uint32_t FUN_1400c9e80(TESForm* form);

    BSScrapArray<TESForm*>* forms;
};

// Collects the form and continues.
uint32_t FormCollector::FUN_1400c9e80(TESForm* form) {
    forms->push_back(form);
    return 2;
}
}   // namespace f4m_1400c9e80

// @f4 0x1400c9f20
namespace f4m_1400c9f20 {
struct IntArray {
    int* data;
    int size;
    unsigned capacity;
};

struct Holder {
    void** current;
    IntArray* array;
};

extern char DAT_14382a4d0;
int* FUN_141d7f7c0(void* key, void* out);
void FUN_1414d7200(void* table, IntArray* array, int elemSize);

int FUN_1400c9f20(Holder* self, void* key) {
    if (key != *self->current) {
        void* scratch;
        int* value = FUN_141d7f7c0(key, &scratch);
        IntArray* array = self->array;
        if (array->size == (array->capacity & 0x3fffffff))
            FUN_1414d7200(&DAT_14382a4d0, array, 4);
        int* slot = &array->data[array->size];
        if (slot)
            *slot = *value;
        array->size++;
    }
    return 0;
}
}   // namespace f4m_1400c9f20

// @f4 0x1400c9fa0
namespace f4m_1400c9fa0 {
int FUN_1400c9fa0(void* a, void* p) {
    void** vt = *(void***)p;
    void* self = p;
    ((void(*)(void*, int))vt[52])(self, 0);
    return 0;
}
}   // namespace f4m_1400c9fa0

// @f4 0x1400c9fc0
namespace f4m_1400c9fc0 {
int FUN_1400c9fc0(void* p) {
    void** vt = *(void***)p;
    ((void(*)(void*, int))vt[52])(p, 0);
    return 0;
}
}   // namespace f4m_1400c9fc0
