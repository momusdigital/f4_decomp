// src/f4staging/f4blk_1404d0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include <stdint.h>

// @f4 0x1404dd010
namespace f4m_1404dd010 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    void* m8;
    void* m10;
    unsigned char m18;
    uint8_t pad19[0x7];
    void* m20;
    int m28;
    unsigned char m2c;
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    uint8_t pad0[0x8];
    int m8;
};

struct Object4
{
    Object5* m0;
};

struct Object5
{
    uint8_t pad0[0x8];
    int m8;
};

extern unsigned char DAT_142c93850[];
void FUN_141b41d70(void*, void*, Object2*, void*);

Object* FUN_1404dd010(Object* apArg1, void* apArg2, Object2* apArg3, void* apArg4, Object4* apArg5)
{
    apArg1->m8 = apArg2;
    (&apArg1->m0)[0] = &DAT_142c93850;
    apArg1->m10 = apArg3->m0;
    if (apArg3->m0 != 0)
    {
        _InterlockedIncrement((long*)&apArg3->m0->m8);
    }
    FUN_141b41d70(&apArg1->m18, apArg4, apArg3, apArg4);
    apArg1->m20 = apArg5->m0;
    if (apArg5->m0 != 0)
    {
        _InterlockedIncrement((long*)&apArg5->m0->m8);
    }
    apArg1->m28 = 0;
    apArg1->m2c = 0;
    return apArg1;
}
}   // namespace f4m_1404dd010

// @f4 0x1404dd080
namespace f4m_1404dd080 {
struct Object;

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	Member8_Object k8;
	unsigned int u10;
};

extern void* DAT_142c93830[];
void FUN_141b41ca0(void*);

Object* FUN_1404dd080(Object* apThis, unsigned int auiArg1)
{
	apThis->pVtable = DAT_142c93830;
	FUN_141b41ca0(&apThis->k8);
	apThis->u10 = (unsigned int)auiArg1;
	return apThis;
}
}   // namespace f4m_1404dd080

// @f4 0x1404dd0c0
namespace f4m_1404dd0c0 {
// The scrap-heap block of a BSScrapArray.  src: RTTI (BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(NULL), data(NULL), capacity(0) {}

    void* heap;
    void* data;
    uint32_t capacity;
};

// BSTArrayBase constructor (not declared in BSTArray.h yet).
void FUN_141b10d00(BSTArrayBase* array);

// A form; slot 46 says whether it stands for itself (else a form list, type 0x5e, is expanded).
struct Form1404dd0c0 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual bool IsSingleForm();  // 46
    char pad08[0x12];
    uint8_t formType;             // 1A
};

// A BSScrapArray of forms.
struct FormArray1404dd0c0 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18
    char pad1c[4];
    uint32_t flags;                   // 20

    FormArray1404dd0c0* FUN_1404dd0c0(Form1404dd0c0* form);
};
// Append every form of a form list.
void FUN_1404dcb10(Form1404dd0c0* list, FormArray1404dd0c0* array);

// Constructor: the forms `form` stands for (itself, or the contents of a form list).
FormArray1404dd0c0* FormArray1404dd0c0::FUN_1404dd0c0(Form1404dd0c0* form)
{
    allocator.heap = NULL;
    allocator.data = NULL;
    allocator.capacity = 0;
    FUN_141b10d00(&base);
    flags = 0;
    if (form != NULL)
    {
        if (form->IsSingleForm())
        {
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
            uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(Form1404dd0c0*));
            new (static_cast<Form1404dd0c0**>(allocator.data) + index) Form1404dd0c0*(form);
        }
        else if (form->formType == 0x5e)
        {
            FUN_1404dcb10(form, this);
        }
    }
    return this;
}
}   // namespace f4m_1404dd0c0

// @f4 0x1404dd1d0
namespace f4m_1404dd1d0 {
// src: PC_PDB_2019 0x1404dd1d0
// BSTArray<EquippedItem, BSScrapArrayAllocator>::~BSTArray<EquippedItem, BSScrapArrayAllocator>
// Original source file: Shared/TESForms/Gameplay/TESConditionFunctions.cpp
//
// Releases the two handles every entry owns, frees the block through the scrap allocator, clears the
// count, then runs the shared base destructor. The deallocator and the base destructor are bound to
// their own addresses in the shared symbols, so they are called by their placeholder names as free
// functions taking the object pointer, as the shared header convention allows.

// The reference-counted head of every referred object: its own vtable pointer, the destroy routine at
// vtable slot 1, the deleting destructor at slot 0, and the reference count at 8.
class BSReferredObject
{
public:
	virtual ~BSReferredObject();
	virtual void Destroy();

	unsigned int uiReferenceCount;
};

class SettingStub : public BSReferredObject
{
};

class Form : public BSReferredObject
{
};

// What the player has equipped in one slot: the equipped form and the game setting that owns the slot.
class EquippedItem
{
public:
	Form* pForm;
	void* pPad0[2];
	SettingStub* pGameSetting;
	void* pPad1;
};

// The scrap allocator keeps an eight-byte block header in front of the entries.
class BSScrapBlock
{
public:
	void* pBlockHeader;
	EquippedItem items[1];
};

class BSScrapArrayAllocator
{
public:
	void* pAllocated;
	BSScrapBlock* pBlock;
	void* pPad;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	~BSTArray();
};

extern "C" void FUN_141b114b0(void* pAllocator);   // BSScrapArrayAllocator::Deallocate
extern "C" void FUN_141b10fc0(void* pBase);        // BSTArrayBase::~BSTArrayBase

template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
	if (this->pBlock) {
		if (this->size) {
			EquippedItem* pItem = this->pBlock->items;
			size_t uiRemaining = this->size;
			do {
				SettingStub* pSetting = pItem->pGameSetting;
				if (pSetting) {
					long lCount = _InterlockedDecrement((long*)&pSetting->uiReferenceCount);
					if (lCount == 0) {
						pSetting->Destroy();
					}
				}
				Form* pForm = pItem->pForm;
				if (pForm) {
					long lFormCount = _InterlockedDecrement((long*)&pForm->uiReferenceCount);
					if (lFormCount == 0) {
						delete pForm;
					}
				}
				++pItem;
			} while (--uiRemaining > 0);
		}
		FUN_141b114b0(this);
		this->size = 0;
	}
	FUN_141b10fc0(&this->size);
}

template class BSTArray<EquippedItem, BSScrapArrayAllocator>;
}   // namespace f4m_1404dd1d0

// @f4 0x1404dd260
namespace f4m_1404dd260 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

inline MemoryManager* GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return &DAT_1438cc980;
}

struct Resource1404dd260;

int32_t FUN_1426ed210(Resource1404dd260* resource);
void FUN_1426ebfa0(Resource1404dd260* resource);

// Destroys and frees the held resource once it reports it is no longer in use.
void FUN_1404dd260(Resource1404dd260** holder)
{
    Resource1404dd260* resource = *holder;
    if (resource && FUN_1426ed210(resource) == 0) {
        FUN_1426ebfa0(resource);
        FUN_141b0f2e0(GetMemoryManager(), resource, false);
    }
}
}   // namespace f4m_1404dd260

// @f4 0x1404dd300
namespace f4m_1404dd300 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void FUN_1404dd300();
};

void ObjectStub::FUN_1404dd300()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_1404dd300

// @f4 0x1404dd370
namespace f4m_1404dd370 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_1404dd370(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_1404dd370

// @f4 0x1404dd3b0
namespace f4m_1404dd3b0 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void FUN_1404dd3b0();
};

void ObjectStub::FUN_1404dd3b0()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_1404dd3b0

// @f4 0x1404dd410
namespace f4m_1404dd410 {
struct FUN_1404dd410_RefObject {
    virtual void* Destroy(uint32_t flags);
    volatile long refCount;
};

struct FUN_1404dd410_Object {
    void** vtable;
    void* unused;
    FUN_1404dd410_RefObject* first;
    void* name;
    FUN_1404dd410_RefObject* second;
};

void FUN_141b41e60(void* name);

extern void* DAT_142c51f78[];

// Destructor: releases the two reference-counted members and the name, then resets the vtable.
void FUN_1404dd410(FUN_1404dd410_Object* object)
{
    FUN_1404dd410_RefObject* second = object->second;
    if (second && _InterlockedDecrement(&second->refCount) == 0) {
        second->Destroy(1);
    }
    FUN_141b41e60(&object->name);
    FUN_1404dd410_RefObject* first = object->first;
    if (first && _InterlockedDecrement(&first->refCount) == 0) {
        first->Destroy(1);
    }
    object->vtable = DAT_142c51f78;
}
}   // namespace f4m_1404dd410

// @f4 0x1404dd480
namespace f4m_1404dd480 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_1404dd480();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1404dd480()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1404dd480

// @f4 0x1404dd4d0
namespace f4m_1404dd4d0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* counter);

void FUN_1404dd4d0(void* memory)
{
    if (memory == NULL)
        return;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(memory, false);
}
}   // namespace f4m_1404dd4d0

// @f4 0x1404dd520
namespace f4m_1404dd520 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted1404dd520 {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer1404dd520 {
    RefCounted1404dd520* object;

    SmartPointer1404dd520* FUN_1404dd520(const SmartPointer1404dd520& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer1404dd520* SmartPointer1404dd520::FUN_1404dd520(const SmartPointer1404dd520& other)
{
    RefCounted1404dd520* newObject = other.object;
    RefCounted1404dd520* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace f4m_1404dd520

// @f4 0x1404dd700
namespace f4m_1404dd700 {
class Arg1;
struct Object;

class Arg1
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual unsigned char V46();
};

struct Object
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
};

unsigned char FUN_1403fb100(unsigned __int64, Arg1*, unsigned int);

unsigned int FUN_1404dd700(Object* apThis, Arg1* apArg1)
{
	unsigned char r0 = apArg1->V46();
	if ((unsigned char)r0)
	{
	unsigned char r1 = FUN_1403fb100(apThis->u8, apArg1, 0);
	unsigned __int64 v0 = r1;
	if ((unsigned char)v0)
	{
	apThis->u0 = 0x3f800000;
	return 0;
	}
	}
	return 1;
}
}   // namespace f4m_1404dd700

// @f4 0x1404dd760
namespace f4m_1404dd760 {
class MemoryManager;
namespace BSScript {
class Object;
}
int FUN_1404dd760(int64_t a1,int64_t a2);
namespace BSScript {
class Object {
public:
    unsigned int DecRef();
};
}
class MemoryManager {
    friend int FUN_1404dd760(int64_t a1,int64_t a2);
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
uint8_t FUN_1404da810(uint64_t, int64_t, int64_t, uint64_t, int64_t);

void FUN_1426ebfa0(uint8_t *);

int FUN_1404dd760(int64_t a1,int64_t a2)
{
    uint8_t *self;
    uint8_t v1;
    char v2;
    uint32_t v3;
    int64_t *v4;
    uint64_t v5;
    char *v6;
    uint8_t *home_8;

    if (*(int64_t *)(a2 + 0x10) == *(int64_t *)(a1 + 8)) {
        v4 = (int64_t *)(*(uint64_t (**)(int64_t *))(**(int64_t **)(a1 + 0x20) + 0x198))(*(int64_t **)(a1 + 0x20));
        v5 = (*(uint64_t (**)(int64_t *, uint64_t, int64_t))(*v4 + 0x38))(v4,0xa1,a2);
        v3 = ((BSFixedString *)((uint8_t *)(a1 + 0x18)))->QLength();
        if (v3 != 0) {
            v1 = FUN_1404da810(v5,a1 + 0x10,a1 + 0x18,*(uint64_t *)(a1 + 0x20), a1 + 0x28);
            *(uint8_t *)(a1 + 0x2c) = v1;
        }
        else {
            v4 = *(int64_t **)(a1 + 0x20);
            home_8 = (uint8_t *)0x0;
            v6 = ((char *)(((BSFixedString *)((uint8_t *)(*(int64_t *)(a1 + 0x10) + 0x10)))->QString()));
            v2 = (*(char (**)(int64_t *, uint64_t, char *, bool, uint8_t * *, uint8_t))(*v4 + 0xf8))(v4,v5,v6,true,&home_8,0);
            self = home_8;
            *(uint8_t *)(a1 + 0x2c) = ((v2 == '\0') || (v1 = 1, home_8 == (uint8_t *)0x0) ? 0 : v1);
            if ((home_8 != (uint8_t *)0x0) && (v3 = ((BSScript::Object *)(home_8))->DecRef(), v3 == 0)) {
                FUN_1426ebfa0(self);
                if (DAT_1438cce00 != 2) {
                    MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
                }
                ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(self), false);
            }
        }
    }
    return *(char *)(a1 + 0x2c) == '\0';
}
}   // namespace f4m_1404dd760

// @f4 0x1404dd8a0
namespace f4m_1404dd8a0 {
struct TrackedObject;

// BSTArray<TrackedObject*>: the shared heap block followed by the element count.
struct ObjectArray : BSTArrayHeapAllocator, BSTArrayBase
{
    TrackedObject** items() const { return static_cast<TrackedObject**>(data); }

    // Index of the first slot holding object, or 0xffffffff.
    uint32_t IndexOf(TrackedObject* const& object) const
    {
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < size && index == 0xffffffff; ++i)
        {
            if (items()[i] == object)
                index = i;
        }
        return index;
    }
};

// Keeps a running total over a set of tracked objects.
struct ObjectTally
{
    void* vtable;
    ObjectArray objects;  // 0x08
    uint32_t total;       // 0x20

    int FUN_1404dd8a0(TrackedObject* const& object);
};

int FUN_1401a61d0(TrackedObject* const& object);

// Adds the object's amount to the total when it is one of the tracked objects.
int ObjectTally::FUN_1404dd8a0(TrackedObject* const& object)
{
    TrackedObject* key = object;
    ObjectArray& list = objects;
    if (list.IndexOf(key) < list.size)
        total += FUN_1401a61d0(object);
    return 1;
}
}   // namespace f4m_1404dd8a0

// @f4 0x1404dd900
namespace f4m_1404dd900 {
class BSScrapArrayAllocator {
public:
    void* data;
    uint32_t capacity;
};

struct Item {
    void* vtbl;
};

struct Container {
    void* owner;
    void* data;
    uint32_t capacity;
    uint32_t reserved;
    BSTArrayBase base;
};

typedef bool (*ItemFn)(Item*);

int FUN_1404dd900(Container* self, Item* item)
{
    if (item)
    {
        if ((*(ItemFn**)item)[0x170 / 8](item))
        {
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor((BSScrapArrayAllocator*)self);
            uint32_t idx = self->base.AddUninitialized(functor, self->capacity, 8);
            void** slot = (void**)((uint8_t*)self->data + (uint64_t)idx * 8);
            if (slot)
                *slot = item;
        }
    }
    return 1;
}
}   // namespace f4m_1404dd900

// @f4 0x1404dd980
namespace f4m_1404dd980 {
extern "C" bool FUN_14037fd10(void* self, void* a, uint32_t b);

struct Obj_1404dd980 {
    uint64_t unk00;
    uint32_t unk08;
};

struct Arg_1404dd980 {
    uint8_t unk00[0x1A];
    uint8_t unk1A;
};

extern "C" uint32_t FUN_1404dd980(Obj_1404dd980* self, Arg_1404dd980* arg)
{
    if (arg->unk1A == 0x6B) {
        if (FUN_14037fd10(arg, reinterpret_cast<void*>(self->unk00), 0)) {
            self->unk08 = 0x3F800000;
            return 0;
        }
    }
    return 1;
}
}   // namespace f4m_1404dd980

// @f4 0x1404dd9c0
namespace f4m_1404dd9c0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c972f8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1404dd9c0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c972f8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1404dd9c0

// @f4 0x1404dda10
namespace f4m_1404dda10 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c972f8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1404dda10(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c972f8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1404dda10

// @f4 0x1404dda60
namespace f4m_1404dda60 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
    uint8_t pad10[0x10];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1404dda60(Object* apArg1, int apArg2)
{
    if (apArg1->m20 != 0)
    {
        Object2* value = apArg1->m20;
        long count0 = _InterlockedDecrement((long*)&apArg1->m20->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    if (apArg1->m8 != 0)
    {
        Object3* value2 = apArg1->m8;
        if (_InterlockedDecrement((long*)&apArg1->m8->m8) == 0)
        {
            value2->vf0(1);
        }
    }
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1404dda60

// @f4 0x1404ddaf0
namespace f4m_1404ddaf0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object3* m10; // +0x10
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142c51f78[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b41e60(void*);

void* FUN_1404ddaf0(Object* apArg1, int apArg2)
{
    if (apArg1->m20 != 0)
    {
        Object2* value = apArg1->m20;
        if (_InterlockedDecrement((long*)&apArg1->m20->m8) == 0)
        {
            value->vf0(1);
        }
    }
    FUN_141b41e60(&apArg1->m18);
    if (apArg1->m10 != 0)
    {
        Object3* value4 = apArg1->m10;
        if (_InterlockedDecrement((long*)&apArg1->m10->m8) == 0)
        {
            value4->vf0(1);
        }
    }
    apArg1->m0 = DAT_142c51f78;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1404ddaf0

// @f4 0x1404ddb90
namespace f4m_1404ddb90 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c93808;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1404ddb90(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c93808;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1404ddb90

// @f4 0x1404ddbe0
namespace f4m_1404ddbe0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1426ebfa0(void*, int);

void* FUN_1404ddbe0(void* apArg1, int apArg2)
{
    FUN_1426ebfa0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (apArg1 != 0)
        {
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
        }
    }
    return apArg1;
}
}   // namespace f4m_1404ddbe0

// @f4 0x1404ddc50
namespace f4m_1404ddc50 {
struct SomeObject_1404ddc50 {
    void* unk00;   
    uint64_t target;  
};

int FUN_1404de1a0(SomeObject_1404ddc50* object);

bool FUN_1404ddc50(SomeObject_1404ddc50* object)
{
    bool result = false;
    if (FUN_1404de1a0(object) == 5)
        result = object->target != 0;
    return result;
}
}   // namespace f4m_1404ddc50

// @f4 0x1404ddc80
namespace f4m_1404ddc80 {
extern "C" {
    int32_t FUN_1404de1a0(void* self);
}

struct TargetObject {
    uint64_t unk_field_0;
    float unk_field_8;
};

float FUN_1404ddc80(TargetObject* self) {
    if (FUN_1404de1a0(self) == 4) {
        return self->unk_field_8;
    }
    return 0.0f;
}
}   // namespace f4m_1404ddc80

// @f4 0x1404ddcb0
namespace f4m_1404ddcb0 {
extern "C" {
    int32_t FUN_1404de1a0(void* self);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint32_t unk_field_2;
    uint32_t unk_field_3;
    uint32_t unk_field_4;
    uint32_t unk_field_5;
    uint32_t unk_field_6;
    uint32_t unk_field_7;
    uint32_t unk_field_8;
};

int32_t FUN_1404ddcb0(TargetObject* self) {
    if (FUN_1404de1a0(self) == 3) {
        return (int32_t)self->unk_field_2;
    }
    return 0;
}
}   // namespace f4m_1404ddcb0

// @f4 0x1404ddce0
namespace f4m_1404ddce0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    uint8_t pad10[0x8];
    int m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object3
{
    Object5* m0; // +0x0
    uint8_t pad8[0x10];
    Object4* m18; // +0x18
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object5
{
    virtual void vf0(int);
    int m8; // +0x8
};


void FUN_141b114b0(Object*);

void FUN_1404ddce0(Object* apArg1, unsigned char apArg2)
{
    Object3* value8 = (Object3*)apArg1->m8;
    if (apArg1->m8 != 0)
    {
        Object3* value7 = (Object3*)apArg1->m8;
        if (apArg1->m18 != 0)
        {
            void* value = &apArg1->m8->m8;
            int value2 = apArg1->m18;
            Object3* cur = (Object3*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m18 != 0)
                {
                    Object4* value5 = cur->m18;
                    long count0 = _InterlockedDecrement((long*)&cur->m18->m8);
                    if (count0 == 0)
                    {
                        value5->vf1();
                    }
                }
                if (cur->m0 != 0)
                {
                    Object5* value6 = cur->m0;
                    if (_InterlockedDecrement((long*)&cur->m0->m8) == 0)
                    {
                        value6->vf0(1);
                    }
                }
                cur = (Object3*)((uint8_t*)cur + 0x28);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value7 = cur;
        }
        if (apArg2 != 0)
        {
            FUN_141b114b0(apArg1);
        }
        apArg1->m18 = 0;
        value8 = value7;
    }
}
}   // namespace f4m_1404ddce0

// @f4 0x1404ddd70
namespace f4m_1404ddd70 {
struct Ref1_1404ddd70
{
    virtual void* Delete(uint32_t flags);
    volatile long refCount;         // 0x08
};

struct Ref2_1404ddd70
{
    virtual void Dummy0();
    virtual void Destroy();
    volatile long refCount;         // 0x08
};

struct Element_1404ddd70
{
    uint8_t pad00[8];
    Ref1_1404ddd70* first;          // 0x08
    uint8_t pad10[0x10];
    Ref2_1404ddd70* second;         // 0x20

    ~Element_1404ddd70() throw()
    {
        Ref2_1404ddd70* b = second;
        if (b && _InterlockedDecrement(&b->refCount) == 0)
            b->Destroy();
        Ref1_1404ddd70* a = first;
        if (a && _InterlockedDecrement(&a->refCount) == 0)
            a->Delete(1);
    }
};

struct Array_1404ddd70
{
    uint8_t pad00[8];
    Element_1404ddd70* data;        // 0x08

    void FUN_1404ddd70(uint32_t first, uint32_t count);
};

void Array_1404ddd70::FUN_1404ddd70(uint32_t first, uint32_t count)
{
    Element_1404ddd70* e = &data[first];
    for (uint32_t i = 0; i < count; ++i)
        e[i].~Element_1404ddd70();
}
}   // namespace f4m_1404ddd70

// @f4 0x1404dddf0
namespace f4m_1404dddf0 {
extern "C" {
    int32_t FUN_1404de1a0(void* self);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint32_t unk_field_2;
    uint32_t unk_field_3;
    uint32_t unk_field_4;
    uint32_t unk_field_5;
    uint32_t unk_field_6;
    uint32_t unk_field_7;
    uint32_t unk_field_8;
};

int32_t FUN_1404dddf0(TargetObject* self) {
    if (FUN_1404de1a0(self) == 3) {
        return (int32_t)self->unk_field_2;
    }
    return 0;
}
}   // namespace f4m_1404dddf0

// @f4 0x1404dde20
namespace f4m_1404dde20 {
extern "C" {
    int32_t FUN_1404de1a0(void* self);
}

struct TargetObject {
    uint64_t unk_field_0;
    float unk_field_8;
};

float FUN_1404dde20(TargetObject* self) {
    if (FUN_1404de1a0(self) == 4) {
        return self->unk_field_8;
    }
    return 0.0f;
}
}   // namespace f4m_1404dde20

// @f4 0x1404dde50
namespace f4m_1404dde50 {
namespace BSScript {

// The type of a script value.  src: modding community (Buffout 4 PDB)
class TypeInfo {
public:
    // The raw type codes.  src: reasoned (int 3 and bool 5, read from the code)
    enum RawType { kNone = 0, kObject = 1, kString = 2, kInt = 3, kFloat = 4, kBool = 5 };

    // BSScript::TypeInfo::GetRawType  // src: modding community (Buffout 4 PDB)
    RawType FUN_1404de1a0() const;

    uint64_t data;
};

// A script value: its type and the value.  src: modding community (Buffout 4 PDB)
class Variable {
public:
    TypeInfo varType;
    union {
        int i;
        uint32_t u;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

// src: RTTI (class key)
class IVirtualMachine;

// Moves values between C++ and scripts.  src: modding community (Buffout 4 PDB)
template <class T>
struct TypeTraits {
    static T ExtractFromVariable(Variable& var, IVirtualMachine& vm);
};

// The script value as a bool; false when it is not one.  src: modding community (Buffout 4 PDB)
template <>
bool TypeTraits<bool>::ExtractFromVariable(Variable& var, IVirtualMachine& vm)
{
    bool result = false;
    if (var.varType.FUN_1404de1a0() == TypeInfo::kBool) {
        result = var.value.p != 0;
    }
    return result;
}

}
}   // namespace f4m_1404dde50

// @f4 0x1404ddf60
namespace f4m_1404ddf60 {
uint64_t FUN_1404dc670(uint64_t, uint64_t, uint64_t);

uint32_t FUN_1404ddf60(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint64_t outputValue1;
    outputValue1 = arg3;
    FUN_1404dc670(arg1, arg2, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg3 + 0x18);
    return value3;
}
}   // namespace f4m_1404ddf60

// @f4 0x1404ddf90
namespace f4m_1404ddf90 {
struct Record_1404ddf90
{
    unsigned char unknown[8];
    unsigned value;
};

unsigned FUN_1404ddf90(const Record_1404ddf90* self)
{
    return (self->value >> 0xe) & 7;
}
}   // namespace f4m_1404ddf90

// @f4 0x1404ddfa0
namespace f4m_1404ddfa0 {
// Same code as 0x140dc3af0 (matched). Original name unknown.

struct TargetStruct
{
    uint8_t unk00[8];
    uint32_t unk08;
};

extern "C" bool FUN_1404ddfa0(TargetStruct* self)
{
    uint32_t val = self->unk08;
    uint32_t extracted = (val >> 14) & 7;

    if (extracted != 0 && extracted != 5)
    {
        return true;
    }

    return false;
}
}   // namespace f4m_1404ddfa0
