// Functions of shared/tesforms/objects/BGSLensFlare in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "shared/RefBase.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "TESForm.h"
#include "shared/IFormFactory.h"
#include "types/BSLensFlareSpriteRenderData.h"

// @f4 0x1402ef740  shared/tesforms/objects/BGSLensFlare.cpp:42
namespace ns_BGSLensFlare_ctor {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
void TESForm_ctor(void* self);

// Stand-in for the base form; its out-of-line constructor does the real work.
class __declspec(novtable) TESForm {
public:
    TESForm() { TESForm_ctor(this); }
    virtual void Unk00();

    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint16_t sInGameFormFlags;
    uint8_t formType;
    uint8_t unk1b;
};

struct BSLensFlareSpriteArray {
    BSLensFlareSpriteArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

union BSSpinLock {
    BSSpinLock()
    {
        first = 0;
        second = 0;
    }

    struct {
        volatile uint32_t first;
        volatile uint32_t second;
    };
    volatile uint64_t whole;
};

class BSLensFlareRenderData {
public:
    BSLensFlareRenderData()
    {
        uiRefCount = 0;
    }

    float fadeDistRadiusScale;
    float colorInfluence;
    BSLensFlareSpriteArray sprites;
    BSSpinLock unk40;
    uint32_t uiRefCount;
};

// src: PC_PDB_2019 0x1402ef740
class BGSLensFlare : public TESForm, public BSLensFlareRenderData {
public:
    BGSLensFlare();
};

BGSLensFlare::BGSLensFlare()
{
    formType = 0x9b;
    fadeDistRadiusScale = 1.0f;
    colorInfluence = 0.0f;
}
}   // namespace ns_BGSLensFlare_ctor

// @f4 0x1402ef7a0  shared/tesforms/objects/BGSLensFlare.cpp:50
namespace ns_BGSLensFlare_dtor {



template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() throw();
    T* GetData() { return static_cast<T*>(this->data); }
    void Clear()
    {
        T* pItems = GetData();
        if (pItems) {
            uint32_t count = this->size;
            if (count) {
                uint64_t remaining = count;
                do {
                    pItems->~T();
                    ++pItems;
                    --remaining;
                } while (remaining);
            }
            this->Deallocate();
            this->size = 0;
        }
    }
};


class BSLensFlareRenderData {
public:
    uint64_t unk00;
    BSTArray<NiPointer<BSLensFlareSpriteRenderData>, BSTArrayHeapAllocator> sprites;
    uint64_t unk20;
    uint64_t unk28;
};

class BGSLensFlare : public TESForm, public BSLensFlareRenderData {
public:
    virtual ~BGSLensFlare() throw();
};

// src: PC_PDB_2019 0x1402ef7a0
BGSLensFlare::~BGSLensFlare() throw()
{
    sprites.Clear();
}
}   // namespace ns_BGSLensFlare_dtor

// @f4 0x1402efbb0  shared/tesforms/objects/BGSLensFlare.cpp:67
namespace ns_BGSLensFlare_ClearData {
// addr: 0x1402efbb0
// src: RTTI (BGSLensFlare, virtual slot 8 ClearData)



struct SpriteArray : BSTArrayHeapAllocator, BSTArrayBase
{
    void Clear()
    {
        NiPointer<NiRefObject>* items = (NiPointer<NiRefObject>*)data;
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items->~NiPointer<NiRefObject>();
                ++items;
            }
            Deallocate();
            size = 0;
        }
    }
};

class BGSLensFlare
{
public:
    virtual ~BGSLensFlare();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();
    virtual void InitializeData();
    virtual void BGSLensFlare_ClearData();

    char unk08[0x28 - 0x08];
    SpriteArray sprites;
};

void BGSLensFlare::BGSLensFlare_ClearData()
{
    sprites.Clear();
}
}   // namespace ns_BGSLensFlare_ClearData

// @f4 0x1402efc20  bscore/BSTArray.inl:629
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_Add_BSLensFlareSpriteRenderData(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}

// @f4 0x1402efcc0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSLensFlareSpriteRenderData {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSLensFlareSpriteRenderData(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSLensFlareSpriteRenderData

// @f4 0x1402efce0  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_BGSLensFlare_155_ctor {
uint64_t IFormFactory_RegisterFormFactory(uint8_t, uint64_t);

extern unsigned char ConcreteFormFactory_BGSLensFlare_155_vftable[];

uint64_t ConcreteFormFactory_BGSLensFlare_155_ctor(uint64_t self, uint64_t apName)
{
    *reinterpret_cast<uint64_t*>(self + 0x8) = apName;
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(ConcreteFormFactory_BGSLensFlare_155_vftable);
    IFormFactory_RegisterFormFactory(0x9b, self);
    return self;
}
}   // namespace ns_ConcreteFormFactory_BGSLensFlare_155_ctor

// @f4 0x1402efd70  bsshader/shaders/BSImagespaceShaderLensFlare.h:116
namespace ns_BSLensFlareRenderData_ctor {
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

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSReadWriteLock {
    BSReadWriteLock() : writerThread(0), lockCount(0) {}

    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

// What is drawn for one lens flare.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSLensFlareRenderData {
public:
    BSLensFlareRenderData();

    uint64_t unknown00;
    BSTArray sprites;
    BSReadWriteLock lock;
    uint32_t count;
};

// src: modding community (Buffout 4 PDB)
BSLensFlareRenderData::BSLensFlareRenderData() : count(0)
{
}
}   // namespace ns_BSLensFlareRenderData_ctor

// @f4 0x1402efdb0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSLensFlareSpriteRenderData {
struct Elem { RefBase* obj; };

struct ScrapArr {
    Elem* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_dtor_BSLensFlareSpriteRenderData();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr::BSTArray_dtor_BSLensFlareSpriteRenderData() {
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
}   // namespace ns_BSTArray_dtor_BSLensFlareSpriteRenderData

// @f4 0x1402efe20  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_BGSLensFlare_155_dtor {
class BGSLensFlare;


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
ConcreteFormFactory<BGSLensFlare, 155>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(155);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSLensFlare_155_dtor

// @f4 0x1402efeb0
namespace ns_ConcreteFormFactory_BGSLensFlare_155_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// The form factory for BGSLensFlare (form type 0x9b).
struct BGSLensFlareFormFactory {
    const void* vtable;
};

extern const void* const ConcreteFormFactory_BGSLensFlare_155_vftable; // ConcreteFormFactory<BGSLensFlare, 155> vtable
void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(BGSLensFlareFormFactory* factory);

// src: RTTI ConcreteFormFactory<BGSLensFlare,155> (scalar deleting destructor)
BGSLensFlareFormFactory* BGSLensFlareFormFactory_DeletingDestructor(BGSLensFlareFormFactory* factory, unsigned int flags)
{
    factory->vtable = &ConcreteFormFactory_BGSLensFlare_155_vftable;
    IFormFactory_UnregisterFormFactory(0x9b);
    IFormFactory_dtor(factory);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, factory, 0);
    }
    return factory;
}
}   // namespace ns_ConcreteFormFactory_BGSLensFlare_155_scalar_deleting_dtor

// @f4 0x1402eff20
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_BGSLensFlare_155_123_6_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSLensFlare;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<BGSLensFlare, 155>* ConcreteObjectFormFactory_BGSLensFlare_155_123_6_scalar_deleting_dtor(ConcreteFormFactory<BGSLensFlare, 155>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSLensFlare, 155>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSLensFlare_155_123_6_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402eff90
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace ns_NiPointer_BSLensFlareSpriteRenderData_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

NiRefObject** NiPointer_BSLensFlareSpriteRenderData_scalar_deleting_dtor(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_NiPointer_BSLensFlareSpriteRenderData_scalar_deleting_dtor
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x1402f0000
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSLensFlare_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSLensFlare_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSLensFlare_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}

// @f4 0x1402f0070  bscore/BSTArray.inl:731
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_AddUninitialized_BSLensFlareSpriteRenderData(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}

// @f4 0x1402f00b0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSLensFlareSpriteRenderData {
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
    void BSTArray_Clear_BSLensFlareSpriteRenderData(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr::BSTArray_Clear_BSLensFlareSpriteRenderData(bool abFreeMemory) {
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
}   // namespace ns_BSTArray_Clear_BSLensFlareSpriteRenderData

// @f4 0x1402f0130  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_BGSLensFlare_155_Create {
// MemoryManager globals  // src: PDB 1.10.155
extern "C" unsigned char MemoryManager_Instance_cbuffer[];
extern "C" unsigned MemoryManager_Instance_uiinitFence;
// BGSLensFlare's vftable  // src: PDB 1.10.155
extern "C" const unsigned char BGSLensFlare_vftable[];

extern "C" void TESForm_ctor(void* self);                                                        // TESForm::TESForm
extern "C" void* MemoryManager_Allocate(void* buffer, unsigned __int64 size, unsigned int align, bool zeroed);  // MemoryManager::Allocate
extern "C" void MemoryManager_UpdateInitState(void* buffer, unsigned int* fence);                                 // MemoryManager::UpdateInitState
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);                                  // BSTArrayHeapAllocator::BSTArrayHeapAllocator
extern "C" void BSTArrayBase_ctor(BSTArrayBase* arrayBase);                                           // BSTArrayBase::BSTArrayBase

// One BSTArray<NiPointer<BSLensFlareSpriteRenderData>,BSTArrayHeapAllocator> subobject.  // src: PDB 1.10.155
struct LensFlareSpriteArray {
    __forceinline LensFlareSpriteArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// src: PDB 1.10.155 - TESForm, the fields a lens flare form touches
class TESFileArray;
struct TESForm {
    __forceinline TESForm() { TESForm_ctor(this); }

    const void* __vftable;                 // 0x00
    TESFileArray* SourceFiles;                     // 0x08  TESFileContainer
    unsigned int iFormFlags;               // 0x10
    unsigned int iFormID;                  // 0x14
    unsigned short sInGameFormFlags;       // 0x18
    unsigned char cFormType;               // 0x1a
    unsigned char pad_1b[5];               // 0x1b
};

// src: PDB 1.10.155
struct BSLensFlareRenderData {
    __forceinline BSLensFlareRenderData() {
        Lock.owningThread = 0;
        Lock.lockCount = 0;
        (void)lockPair;
        uiRefCount = 0;
    }

    float FadeDistRadiusScale;             // 0x00
    float ColorInfluence;                  // 0x04
    LensFlareSpriteArray Sprites;          // 0x08
    union {
        BSSpinLock Lock;
        volatile unsigned __int64 lockPair;
    };                                     // 0x20
    unsigned int uiRefCount;               // 0x28
};

// src: PDB 1.10.155 - BGSLensFlare : TESForm, BSLensFlareRenderData
struct BGSLensFlare : TESForm, BSLensFlareRenderData {
    __forceinline BGSLensFlare() {
        cFormType = 0x9b;
        __vftable = BGSLensFlare_vftable;
        FadeDistRadiusScale = 1.0f;
        ColorInfluence = 0.0f;
    }
};

// ConcreteFormFactory<BGSLensFlare,155>::Create  // src: PC_PDB_2019 0x1402f0130
TESForm* ConcreteFormFactory_BGSLensFlare_155_Create(void*)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    BGSLensFlare* pForm = (BGSLensFlare*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(BGSLensFlare), 0, false);
    return pForm != nullptr ? new (pForm) BGSLensFlare : nullptr;
}
}   // namespace ns_ConcreteFormFactory_BGSLensFlare_155_Create

// @f4 0x1402f01d0  bscore/BSTArray.inl:1452
// A reference-counted object: vtable at offset 0, refcount at offset 8.
// Destroy is the second virtual function (vtable slot 1).
struct RefObject {
    virtual void Reserved() = 0;
    virtual void Destroy() = 0;
    volatile long refCount;
};

// An array-like holder whose first field points at the element array.
struct ArrayHolder {
    RefObject** data;
    uint32_t capacity;
};

// Release a range of intrusive-refcounted pointers held in an array.
// src: reasoned name - BSTArray-style release of a half-open index range
void BSTArray_DestructItems_BSLensFlareSpriteRenderData(ArrayHolder* holder, uint32_t index, uint32_t count)
{
    RefObject** items = holder->data + index;
    for (uint32_t i = 0; i < count; ++i) {
        RefObject* obj = items[i];
        if (obj && _InterlockedDecrement(&obj->refCount) == 0)
            obj->Destroy();
    }
}

// @f4 0x1402f0220  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_BGSLensFlare_155_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSLensFlare factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSLensFlareFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x9b);
}
}   // namespace ns_ConcreteFormFactory_BGSLensFlare_155_GetFormID

// @f4 0x1402f0230  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_BGSLensFlare_155_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_BGSLensFlare_155_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_BGSLensFlare_155_GetFormName

// @f4 0x1402f0240  shared/formcomponents/TESForm.h:235
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSLensFlare factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSLensFlareFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x6);
}

// @f4 0x1402f0250  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_BGSLensFlare_155_123_6_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_BGSLensFlare_155_123_6_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSLensFlare_155_123_6_GetObjectName

// @f4 0x1402f0260  shared/formcomponents/TESForm.h:234
namespace ns_ConcreteObjectFormFactory_BGSLensFlare_155_123_6_GetObjectType {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSLensFlare factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSLensFlareFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x7b);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSLensFlare_155_123_6_GetObjectType

// @f4 0x1402f0270  gamebryo/corelibs/nimain/nismartpointer.h:82
// NiPointer_BSLensFlareSpriteRenderData_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object {
    uint64_t unk00;  // 00

    void NiPointer_BSLensFlareSpriteRenderData_Release(Inner* a_object);
};

void Object::NiPointer_BSLensFlareSpriteRenderData_Release(Inner* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}

// @f4 0x1429c17b0  shared/tesforms/objects/BGSLensFlare.cpp:37
extern void* sLensFlareFactory;
extern void* ConcreteObjectFormFactory_BGSLensFlare_155_123_6_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sLensFlareFactory();
int atexit_atonexit(void (*apFunc)());

void init_sLensFlareFactory()
{
	IFormFactory_RegisterFormFactory(0x9b, &sLensFlareFactory);
	sLensFlareFactory = ConcreteObjectFormFactory_BGSLensFlare_155_123_6_vftable;
	atexit_atonexit(atexit_sLensFlareFactory);
}
