// Functions of Havok/common/geometryutilities/mesh/skin/hkSkinnedRefMeshShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <cstdint>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HkReferencedObject.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "havok_base.h"

// @f4 0x141f63330  Havok/common/geometryutilities/mesh/skin/hkSkinnedRefMeshShape.cpp:20
namespace ns_hkSkinnedRefMeshShape_ctor_short {
struct hkSkinnedMeshShape { virtual void Delete(unsigned);virtual void slot1();virtual void getClassType();virtual void Release();
 union {long refs;struct {unsigned short count,flags;};};unsigned unk0c;
 void Add(){if(flags){long old,next;do{old=refs;next=(old&0xffff0000)|((old+1)&0xffff);}while(_InterlockedCompareExchange(&refs,next,old)!=old);}}
 void Drop(){if(flags){long old,next;do{old=refs;next=(old&0xffff0000)|((old-1)&0xffff);}while(_InterlockedCompareExchange(&refs,next,old)!=old);if((unsigned short)next==0)Release();}}
};

extern void* hkSkinnedRefMeshShape_vftable[];extern char hkContainerHeapAllocator_s_alloc[];
struct hkQTransformf{__m128 value;};
struct Bones{short* data;int size,capacity;void Init(){data=0;size=0;capacity=0x80000000;}void hkArrayBase_short_append(void*,const short*,int);};struct Vectors{hkQTransformf* data;int size,capacity;void Init(){data=0;size=0;capacity=0x80000000;}};struct Name{const char* text;void hkStringPtr_ctor_char(const char*);};void hkArrayUtil_reserve(int*,void*,void*,int,int);
struct hkSkinnedRefMeshShape{void** vtable;unsigned refs,unk0c;hkSkinnedMeshShape* skin;Bones bones;Vectors transforms;Name name;hkSkinnedRefMeshShape* hkSkinnedRefMeshShape_ctor_short(hkSkinnedMeshShape*,const short*,const hkQTransformf*,int);};
// src: PC_PDB_2019 0x141f63330
hkSkinnedRefMeshShape* hkSkinnedRefMeshShape::hkSkinnedRefMeshShape_ctor_short(hkSkinnedMeshShape* fullSkin,const short* boneIds,const hkQTransformf* localFromRootTransforms,int numBones){refs=0xffff0001;vtable=hkSkinnedRefMeshShape_vftable;if(fullSkin)fullSkin->Add();skin=fullSkin;bones.Init();transforms.Init();name.hkStringPtr_ctor_char(0);bones.hkArrayBase_short_append(hkContainerHeapAllocator_s_alloc,boneIds,numBones);int added=numBones*2;int old=transforms.size;int next=old+added;int cap=transforms.capacity&0x3fffffff;if(cap<next){int twice=cap*2;int requested=next<twice?twice:next;int status;hkArrayUtil_reserve(&status,hkContainerHeapAllocator_s_alloc,&transforms,requested,16);}transforms.size+=added;hkQTransformf* dst=transforms.data+old;if(added>0){size_t remaining=(unsigned)added;do{hkQTransformf* item=dst++;item->value=localFromRootTransforms++->value;}while(--remaining);}return this;}
}   // namespace ns_hkSkinnedRefMeshShape_ctor_short

// @f4 0x141f63480  Havok/common/geometryutilities/mesh/skin/hkSkinnedRefMeshShape.cpp:38
namespace ns_hkSkinnedRefMeshShape_ctor_hkSkinnedMeshShape {
struct Tag {};
struct hkSkinnedRefMeshShape;

struct hkSkinnedRefMeshShape
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
    unsigned int m24; // +0x24
    void* m28; // +0x28
    int m30; // +0x30
    unsigned int m34; // +0x34
    unsigned char m38; // +0x38
};

extern unsigned char hkSkinnedRefMeshShape_vftable[];
void hkStringPtr_ctor_char(void*, int, void*);

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

void* hkSkinnedRefMeshShape_ctor_hkSkinnedMeshShape(hkSkinnedRefMeshShape* apArg1, void* fullSkin, Tag)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = hkSkinnedRefMeshShape_vftable;
    if (fullSkin != 0)
    {
        HkAddReference(fullSkin);
    }
    (&apArg1->m10)[0] = fullSkin;
    apArg1->m24 = 0x80000000;
    apArg1->m18 = 0;
    (&apArg1->m20)[0] = 0;
    apArg1->m28 = 0;
    apArg1->m30 = 0;
    apArg1->m34 = 0x80000000;
    hkStringPtr_ctor_char(&apArg1->m38, 0, fullSkin);
    return apArg1;
}
}   // namespace ns_hkSkinnedRefMeshShape_ctor_hkSkinnedMeshShape

// @f4 0x141f63510  Havok/common/geometryutilities/mesh/skin/hkSkinnedRefMeshShape.cpp:49
namespace ns_hkSkinnedRefMeshShape_ctor_hkFinishLoadedObjectFlag {
struct hkStringPtr
{
	char data[0x8];
};

struct hkSkinnedRefMeshShape
{
	void** pVtable;
	char pad08[0x30];
	hkStringPtr k38;
};
extern void* hkSkinnedRefMeshShape_vftable[];
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* apThis);

hkSkinnedRefMeshShape* hkSkinnedRefMeshShape_ctor_hkFinishLoadedObjectFlag(hkSkinnedRefMeshShape* apThis)
{
	apThis->pVtable = hkSkinnedRefMeshShape_vftable;
	hkStringPtr_ctor_hkFinishLoadedObjectFlag(&apThis->k38);
	return apThis;
}
}   // namespace ns_hkSkinnedRefMeshShape_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f638e0  Havok/common/geometryutilities/mesh/skin/hkSkinnedRefMeshShape.cpp:121
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int hkSkinnedRefMeshShape_getNumSections();
};

int BGSActionData::hkSkinnedRefMeshShape_getNumSections() {
    return 0;
}

// @f4 0x141f638f0  Havok/common/geometryutilities/mesh/skin/hkSkinnedRefMeshShape.cpp:130
// Empty stub: returns immediately without touching any state.
void hkSkinnedRefMeshShape_lockSection() {
}

// @f4 0x141f63900  Havok/common/geometryutilities/mesh/skin/hkSkinnedRefMeshShape.cpp:140
// Empty stub: returns immediately without touching any state.
void hkSkinnedRefMeshShape_unlockSection() {
}

// @f4 0x141f63910  Havok/common/geometryutilities/mesh/skin/hkSkinnedRefMeshShape.cpp:149
// A Havok string: a pointer to the text, with the low bit telling owned text from static text.
class hkStringPtr
{
public:
    const char* GetText() const { return (const char*)((uintptr_t)m_stringAndFlag & ~(uintptr_t)1); }

private:
    uintptr_t m_stringAndFlag;      // 0x00
};

// A shape that refers to a skinned mesh instead of owning one.
class hkSkinnedRefMeshShape
{
public:
    uintptr_t getName() const;

private:
    uint8_t     Storage[0x38];      // the shape state; not touched by this getter
    hkStringPtr Name;               // 0x38
};

// src: RTTI (hkSkinnedRefMeshShape, virtual function slot 7)
uintptr_t hkSkinnedRefMeshShape::getName() const
{
    return (uintptr_t)Name.GetText();
}

// @f4 0x141f63920  Havok/common/geometryutilities/mesh/skin/hkSkinnedRefMeshShape.cpp:157
namespace ns_hkSkinnedRefMeshShape_setName {
struct hkSkinnedRefMeshShape;

struct hkSkinnedRefMeshShape
{
    uint8_t pad0[0x38];
    unsigned char m38; // +0x38
};

void hkStringPtr_operator_assign_char(void*);

void hkSkinnedRefMeshShape_setName(hkSkinnedRefMeshShape* apArg1)
{
    hkStringPtr_operator_assign_char(&apArg1->m38);
}
}   // namespace ns_hkSkinnedRefMeshShape_setName

// @f4 0x141f63930  Havok/common/geometryutilities/mesh/skin/hkSkinnedRefMeshShape.cpp:165
extern unsigned char hkSkinnedRefMeshShapeClass[];

void* hkSkinnedRefMeshShape_getClassType()
{
    return hkSkinnedRefMeshShapeClass;
}

// @f4 0x141f63940  Havok/common/base/types/hkrefptr.inl:49
struct Target
{
    unsigned __int64 m_data;
    unsigned short m_low;
    unsigned short m_state;
};

struct RefPtr
{
    Target* m_ptr;
};

// src: PC_PDB_2019 0x141f63940
RefPtr* hkRefPtr_hkSkinnedMeshShape_ctor_hkSkinnedRefMeshShape(RefPtr* self, Target* value)
{
    RefPtr* result = self;
    if (value && value->m_state != 0)
    {
        long* counter = (long*)&value->m_low;
        unsigned long expected;
        unsigned long desired;
        do
        {
            expected = *(unsigned long*)counter;
            unsigned long mixed = (expected + 1) ^ expected;
            desired = (mixed & 0xffff) ^ expected;
        } while (_InterlockedCompareExchange(counter, (long)desired, (long)expected) != (long)expected);
        result->m_ptr = value;
        return result;
    }
    self->m_ptr = value;
    return result;
}

// @f4 0x141f63990  Havok/common/base/types/hkrefptr.inl:15
namespace ns_hkRefPtr_hkSkinnedMeshShape_ctor_hkFinishLoadedObjectFlag {
struct Obj
{
    void* hkRefPtr_hkSkinnedMeshShape_ctor_hkFinishLoadedObjectFlag();
};

void* Obj::hkRefPtr_hkSkinnedMeshShape_ctor_hkFinishLoadedObjectFlag()
{
    return this;
}
}   // namespace ns_hkRefPtr_hkSkinnedMeshShape_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f639a0  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkSkinnedMeshShape_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hkSkinnedMeshShape_dtor

// @f4 0x141f63a00  Havok/common/geometryutilities/mesh/skin/hkSkinnedRefMeshShape.h:24
namespace ns_hkSkinnedRefMeshShape_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkSkinnedRefMeshShape_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkSkinnedRefMeshShape_operator_new

// @f4 0x141f63a30  Havok/common/geometryutilities/mesh/skin/hkSkinnedRefMeshShape.h:24
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkSkinnedRefMeshShape_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141f63a80  Havok/common/base/types/hkrefptr.inl:109
namespace ns_hkRefPtr_hkSkinnedMeshShape_operator_assign {

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141f63a80
template <>
void hkRefPtr<Obj>::operator=(Obj* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkSkinnedMeshShape_operator_assign

// @f4 0x141f63b20
namespace ns_hkSkinnedRefMeshShape_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkSkinnedRefMeshShape_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkSkinnedRefMeshShape_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x40 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkSkinnedRefMeshShape_scalar_deleting_dtor
