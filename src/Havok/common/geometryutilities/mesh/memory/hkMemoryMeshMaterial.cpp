// Functions of Havok/common/geometryutilities/mesh/memory/hkMemoryMeshMaterial in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include <new>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HkReferencedObject.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "shared/hkRefObj.h"
#include "havok_base.h"
#include "shared/hkbEventBase.h"
#include "shared/hkbEventProperty.h"
#include "types/hkMeshTexture.h"
#include "types/hkMeshMaterial.h"
#include "types/hkbEventPayload.h"

// @f4 0x141f59970  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshMaterial.cpp:21
extern __m128 g_vectorfConstants_3_m128_f32_0;
extern __m128 g_vectorfConstants_32_m128_f32_0;
extern "C" {
    extern void* hkMemoryMeshMaterial_vftable[];
}

void hkStringPtr_ctor_char(void* base);

struct BaseSubobject
{
    uint64_t unk00;
};

struct MeshMaterial
{
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    BaseSubobject base;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
    uint64_t unk28;
    __m128 unk30;
    __m128 unk40;
    __m128 unk50;
    __m128 unk60;
    uint64_t unk70;
    uint64_t unk78;
};

MeshMaterial* hkMemoryMeshMaterial_ctor_char(MeshMaterial* material)
{
    material->vtable = hkMemoryMeshMaterial_vftable;
    material->unk08 = 0xffff0001;
    hkStringPtr_ctor_char(&material->base);
    material->unk24 = 0x80000000;
    memset(&material->unk18, 0, 8);
    material->unk20 = 0;
    memset(&material->unk70, 0, 8);
    memset(&material->unk78, 0, 8);
    material->unk30 = g_vectorfConstants_3_m128_f32_0;
    material->unk40 = g_vectorfConstants_32_m128_f32_0;
    material->unk50 = g_vectorfConstants_32_m128_f32_0;
    material->unk60 = _mm_setzero_ps();
    return material;
}

// @f4 0x141f59b10  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshMaterial.cpp:200
namespace ns_hkMemoryMeshMaterial_operator_assign {
// Assigning a memory mesh material: name, colors, displacement and tessellation settings, then the texture list
// is emptied and refilled with the source's textures.

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};



class hkMemoryMeshMaterial : public hkMeshMaterial
{
public:
    hkMemoryMeshMaterial& operator=(const hkMemoryMeshMaterial& other);

    hkStringPtr m_materialName;
    hkArray<hkRefPtr<hkMeshTexture>, ContainerHeap> m_textures;
    hkVector4f m_diffuseColor;
    hkVector4f m_ambientColor;
    hkVector4f m_specularColor;
    hkVector4f m_emissiveColor;
    hkUlong m_userData;
    hkReal m_tesselationFactor;
    hkReal m_displacementAmount;
};

// src: PC_PDB_2019 0x141f59b10
hkMemoryMeshMaterial& hkMemoryMeshMaterial::operator=(const hkMemoryMeshMaterial& other)
{
    m_materialName = other.m_materialName;
    m_diffuseColor = other.m_diffuseColor;
    m_ambientColor = other.m_ambientColor;
    m_specularColor = other.m_specularColor;
    m_emissiveColor = other.m_emissiveColor;
    m_displacementAmount = other.m_displacementAmount;
    m_tesselationFactor = other.m_tesselationFactor;

    m_textures.setSize(0);
    m_textures.append(other.m_textures);
    return *this;
}
}   // namespace ns_hkMemoryMeshMaterial_operator_assign

// @f4 0x141f59c70  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshMaterial.cpp:39
struct Object;

struct Object
{
    int m0; // +0x0
};

void hkVertexFormat_operator_assign(void*, void*, void*, void*);

void* hkMemoryMeshMaterial_createCompatibleVertexFormat(void* apArg1, Object* apArg2, void* apArg3, void* apArg4)
{
    hkVertexFormat_operator_assign(apArg4, apArg3, apArg3, apArg4);
    apArg2->m0 = 0;
    return apArg2;
}

// @f4 0x141f59ca0  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshMaterial.cpp:46
namespace ns_hkMemoryMeshMaterial_createCompatibleVertexBuffer {
class hkMemoryMeshMaterial;
struct hkMeshVertexBuffer
{
    unsigned __int64 m_data;
    unsigned short m_low;
    unsigned short m_state;
};

// src: PC_PDB_2019 0x141f59ca0
hkMeshVertexBuffer* hkMemoryMeshMaterial_createCompatibleVertexBuffer(hkMemoryMeshMaterial* self, hkMeshVertexBuffer* buffer)
{
    if (buffer->m_state != 0)
    {
        long* counter = (long*)&buffer->m_low;
        unsigned long expected;
        unsigned long desired;
        do
        {
            expected = *(unsigned long*)counter;
            unsigned long mixed = (expected + 1) ^ expected;
            desired = (mixed & 0xffff) ^ expected;
        } while (_InterlockedCompareExchange(counter, (long)desired, (long)expected) != (long)expected);
    }
    return buffer;
}
}   // namespace ns_hkMemoryMeshMaterial_createCompatibleVertexBuffer

// @f4 0x141f59ce0  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshMaterial.cpp:53
namespace ns_hkMemoryMeshMaterial_isCompatible {
typedef uint64_t (*Callback1R)(uint64_t);
extern uint8_t hkMemoryMeshVertexBufferClass[];
extern void hkClass_equals(uint64_t, uint64_t);

void hkMemoryMeshMaterial_isCompatible(uint64_t self,int64_t *buffer)
{
  uint64_t value1;

  value1 = ((Callback1R)(*(uint64_t *)(*buffer + 0x10)))((uint64_t)(buffer));
  hkClass_equals((uint64_t)(hkMemoryMeshVertexBufferClass), (uint64_t)(value1));
  return;
}
}   // namespace ns_hkMemoryMeshMaterial_isCompatible

// @f4 0x141f59e50  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshMaterial.cpp:58
namespace ns_hkMemoryMeshMaterial_setName {
struct hkMemoryMeshMaterial;

struct hkMemoryMeshMaterial
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void hkStringPtr_operator_assign_char(void*);

void hkMemoryMeshMaterial_setName(hkMemoryMeshMaterial* apArg1)
{
    hkStringPtr_operator_assign_char(&apArg1->m10);
}
}   // namespace ns_hkMemoryMeshMaterial_setName

// @f4 0x141f59e60  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshMaterial.cpp:63
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

uint64_t hkMemoryMeshMaterial_getName(UnkObject* obj)
{
    return obj->unk10 & ~(uint64_t)1;
}

// @f4 0x141f59e70  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshMaterial.cpp:68
namespace ns_hkMemoryMeshMaterial_getNumTextures {
// src: PC_PDB_2019 0x141f59e70
class hkMemoryMeshMaterial {
public:
    virtual int getNumTextures() const;
};

int hkMemoryMeshMaterial::getNumTextures() const
{
    return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x20);
}
}   // namespace ns_hkMemoryMeshMaterial_getNumTextures

// @f4 0x141f59e80  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshMaterial.cpp:73
struct TableHolder
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void** items;
};

void* hkMemoryMeshMaterial_getTexture(TableHolder* holder, int index)
{
    return holder->items[index];
}

// @f4 0x141f59ea0  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshMaterial.cpp:112
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint64_t hkMemoryMeshMaterial_reserveTextureSlot(void);

void hkMemoryMeshMaterial_addTexture(int64_t *self,uint64_t texture)
{
  uint32_t reserveTextureSlot;

  reserveTextureSlot = (uint32_t)hkMemoryMeshMaterial_reserveTextureSlot();
                     ((Callback3V)(*(uint64_t *)(*self + 0x68)))((uint64_t)(self), (uint64_t)(reserveTextureSlot), (uint64_t)(texture));
  return;
}

// @f4 0x141f59ee0  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshMaterial.cpp:121
namespace ns_hkMemoryMeshMaterial_setTexture {
class hkMeshTexture;
struct hkMemoryMeshMaterial;
struct Object2;

struct hkMemoryMeshMaterial
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

struct Object2
{
    void* m0; // +0x0
};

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

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hkMemoryMeshMaterial_setTexture(hkMemoryMeshMaterial* apArg1, int i, hkMeshTexture* texture)
{
    Object2* value3 = (Object2*)((uint8_t*)apArg1->m18 + (__int64)i * 8);
    if (texture != 0)
    {
        void* value2 = (uint8_t*)apArg1->m18 + (__int64)i * 8;
        HkAddReference(texture);
        value3 = (Object2*)value2;
    }
    if (value3->m0 != 0)
    {
        HkRemoveReference(value3->m0);
    }
    value3->m0 = texture;
}
}   // namespace ns_hkMemoryMeshMaterial_setTexture

// @f4 0x141f59f80  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshMaterial.cpp:126
struct Matrix
{
    uint8_t unk00[0x30];
    __m128 row0;
    __m128 row1;
    __m128 row2;
    __m128 row3;
};

void hkMemoryMeshMaterial_getColors(const Matrix* src, __m128* out0, __m128* out1, __m128* out2, __m128* out3)
{
    *out0 = src->row0;
    *out1 = src->row1;
    *out2 = src->row2;
    *out3 = src->row3;
}

// @f4 0x141f59fb0  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshMaterial.cpp:134
struct Target {
    uint8_t unk00[0x30];
    __m128 a;
    __m128 b;
    __m128 c;
    __m128 d;
};

void hkMemoryMeshMaterial_setColors(Target* target, const __m128* a, const __m128* b,
                   const __m128* c, const __m128* d)
{
    target->a = *a;
    target->b = *b;
    target->c = *c;
    target->d = *d;
}

// @f4 0x141f5a1f0  Havok/common/base/container/array/hkArrayUtil.inl:52
namespace ns_hkArrayUtil_constructWithArray_hkRefPtr_hkMeshTexture {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkPlacementNewArg;
inline void* operator new(size_t, hkPlacementNewArg* p) throw() { return p; }
inline void operator delete(void*, hkPlacementNewArg*) throw() {}

namespace hkTrait
{
    template<bool B>
    struct TraitBool
    {
    };
}






class hkArrayUtil
{
public:
    // Copy-constructs n objects in place from tcopy[0..n).
    // src: PC_PDB_2019 0x141f5a1f0
    template<typename T>
    static void constructWithArray(T* t, int n, const T* tcopy, hkTrait::TraitBool<false>)
    {
        for (int i = 0; i < n; ++i)
        {
            new ((t + i)) T(tcopy[i]);
        }
    }
};

template void hkArrayUtil::constructWithArray<hkRefPtr<hkMeshTexture>>(hkRefPtr<hkMeshTexture>* t, int n, const hkRefPtr<hkMeshTexture>* tcopy, hkTrait::TraitBool<false>);
}   // namespace ns_hkArrayUtil_constructWithArray_hkRefPtr_hkMeshTexture

// @f4 0x141f5a2b0  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkRefPtr_hkMeshTexture {
// hkArrayUtil_destruct_hkRefPtr_hkMeshTexture: destroys a run of reference-counted object pointers from the last to the first, releasing each
// reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for hkRefPtr elements).
// Written after the Havok 2014.1.0 SDK headers (hkArrayUtil, hkRefPtr, hkReferencedObject, hkBaseObject), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.


// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;



// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static void hkArrayUtil_destruct_hkRefPtr_hkMeshTexture(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            t[i].~T();
    }
};

template void hkArrayUtil::hkArrayUtil_destruct_hkRefPtr_hkMeshTexture<hkRefPtr<hkReferencedObject> >(hkRefPtr<hkReferencedObject>* t, int n);
}   // namespace ns_hkArrayUtil_destruct_hkRefPtr_hkMeshTexture

// @f4 0x141f5a480  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkRefPtr_hkMeshTexture_hkContainerHeapAllocator_dtor {
// Havok array of reference-counted pointers: releases every element, newest first, then frees the
// buffer unless the array does not own it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};




namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void clearAndDeallocate();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}


// src: PC_PDB_2019 0x141f5a480
template <>
hkArray<hkRefPtr<hkMeshTexture>, hkContainerHeapAllocator>::~hkArray()
{
    clearAndDeallocate();
}
}   // namespace ns_hkArray_hkRefPtr_hkMeshTexture_hkContainerHeapAllocator_dtor

// @f4 0x141f5a560  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkMeshTexture_dtor {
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
}   // namespace ns_hkRefPtr_hkMeshTexture_dtor

// @f4 0x141f5a5e0  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshMaterial.h:27
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkMemoryMeshMaterial_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141f5a630  Havok/common/geometryutilities/mesh/hkMeshShape.h:43
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkMeshMaterial_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141f5a680  Havok/common/base/types/hkrefptr.inl:109
namespace ns_hkRefPtr_hkMeshTexture_operator_assign {

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141f5a680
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
}   // namespace ns_hkRefPtr_hkMeshTexture_operator_assign

// @f4 0x141f5a750
namespace ns_hkRefPtr_hkMeshTexture_scalar_deleting_dtor {
// src: PC_PDB_2019 0x141f5a750

struct hkRefPtr {
    hkRefObj* m_pntr;
};

hkRefPtr* target(hkRefPtr* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
    return self;
}
}   // namespace ns_hkRefPtr_hkMeshTexture_scalar_deleting_dtor

// @f4 0x141f5a7c0
namespace ns_hkMemoryMeshMaterial_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkMemoryMeshMaterial_dtor(void* self);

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
    hkMemoryMeshMaterial_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x80 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkMemoryMeshMaterial_scalar_deleting_dtor

// @f4 0x141f5a820
namespace ns_hkMeshMaterial_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;


struct hkMemoryRouter {
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};


class hkReferencedObject : public hkBaseObject {
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class hkMeshMaterial : public hkReferencedObject {};

// src: PC_PDB_2019 0x141f5a820
void* hkMeshMaterial_scalar_deleting_dtor(hkMeshMaterial* self, unsigned int flags) {
    self->hkBaseObject::~hkBaseObject();
    if (flags & 1) {
        int size = (self->m_memSizeAndFlags == 0xFFFF)
                       ? static_cast<int>(sizeof(hkMeshMaterial))
                       : static_cast<int>(self->m_memSizeAndFlags);
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->m_heap->blockFree(self, size);
    }
    return self;
}
}   // namespace ns_hkMeshMaterial_scalar_deleting_dtor

// @f4 0x141f5a950  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkRefPtr_hkMeshTexture_clearAndDeallocate {
struct hkReferencedObject {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void getClassType() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr {
    const hkReferencedObject* m_pntr;
    ~hkRefPtr() {
        const hkReferencedObject* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};


struct hkArrayBase {
    hkRefPtr* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141f5a950
void hkArrayBase::_clearAndDeallocate(hkMemoryAllocator& alloc) {
    hkRefPtr* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr();
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        alloc.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(hkRefPtr));
    }
    m_data = 0;
    m_capacityAndFlags = (int)0x80000000;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkMeshTexture_clearAndDeallocate

// @f4 0x141f5aa20  Havok/common/base/container/array/hkarray.inl:436
namespace ns_hkArrayBase_hkRefPtr_hkMeshTexture_insertAt_hkMemoryMeshMaterial {
// src: PC_PDB_2019 0x141f5aa20



// The engine's dynamic array base: the storage, its size and its capacity with
// flags.
template <class T>
class hkArrayBase
{
public:
    void _insertAt(hkMemoryAllocator& alloc, int i, T const& t);
    void _insertAt(hkMemoryAllocator& alloc, int i, T const* t, int count);

private:
    T* m_data;              // 0x00
    int m_size;             // 0x08
    int m_capacityAndFlags; // 0x0c
};

// Inserts one element: the reference overload forwards to the counted one.
template <class T>
void hkArrayBase<T>::_insertAt(hkMemoryAllocator& alloc, int i, T const& t)
{
    _insertAt(alloc, i, &t, 1);
}

template void hkArrayBase<hkRefPtr<hkMeshTexture> >::_insertAt(hkMemoryAllocator& alloc, int i,
                                                               hkRefPtr<hkMeshTexture> const& t);
}   // namespace ns_hkArrayBase_hkRefPtr_hkMeshTexture_insertAt_hkMemoryMeshMaterial

// @f4 0x141f5aa40  Havok/common/base/container/array/hkarray.inl:400
namespace ns_hkArrayBase_hkRefPtr_hkMeshTexture_insertAt_hkMemoryMeshMaterial_2 {
// src: PC_PDB_2019 0x141f5aa40
// hkArrayBase<hkRefPtr<hkMeshTexture>>::_insertAt
// Inserts count elements at the given index through the splice path.




template <class T>
class hkArrayBase
{
public:
	void _insertAt(hkMemoryAllocator& alloc, int i, T const* t, int count);
	void _spliceInto(hkMemoryAllocator& alloc, int i, int front, T const* t, int count);
};

template <class T>
void hkArrayBase<T>::_insertAt(hkMemoryAllocator& alloc, int index, T const* p, int numtoinsert)
{
	_spliceInto(alloc, index, 0, p, numtoinsert);
}

template void hkArrayBase<hkRefPtr<hkMeshTexture>>::_insertAt(hkMemoryAllocator& alloc, int i, hkRefPtr<hkMeshTexture> const* t, int count);
}   // namespace ns_hkArrayBase_hkRefPtr_hkMeshTexture_insertAt_hkMemoryMeshMaterial_2

// @f4 0x141f5aa60  Havok/common/base/container/array/hkarray.inl:76
struct HashSlot;
struct HashTable;

struct LocalHashSlot
{
    uint32_t value;
};

struct LocalHashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

LocalHashSlot* hkArrayBase_hkRefPtr_hkMeshTexture_reserve(LocalHashTable* table, LocalHashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot*)slot, key, (HashTable*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}

// @f4 0x141f5aab0  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkRefPtr_hkMeshTexture_setSize_hkMemoryMeshMaterial {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;







class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // src: PC_PDB_2019 0x141f5aab0
    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};







template void hkArrayBase<hkRefPtr<hkMeshTexture> >::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_hkRefPtr_hkMeshTexture_setSize_hkMemoryMeshMaterial

// @f4 0x141f5aba0  Havok/common/base/container/array/hkarray.inl:319
namespace ns_hkArrayBase_hkRefPtr_hkMeshTexture_setSize_hkMemoryMeshMaterial_2 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;







class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Resizes to n elements, destroying removed ones and copy-constructing new ones from fill.
    // src: PC_PDB_2019 0x141f5aba0
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::constructWithCopy(m_data + m_size, n - m_size, fill);
        m_size = n;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};







template void hkArrayBase<hkRefPtr<hkMeshTexture> >::_setSize(hkMemoryAllocator& alloc, int n, const hkRefPtr<hkMeshTexture>& fill);
}   // namespace ns_hkArrayBase_hkRefPtr_hkMeshTexture_setSize_hkMemoryMeshMaterial_2

// @f4 0x141f5ae90  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkRefPtr_hkMeshTexture_clear {
struct hkReferencedObject {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void getClassType() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr {
    const hkReferencedObject* m_pntr;
    ~hkRefPtr() {
        const hkReferencedObject* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};

struct hkArrayBase {
    hkRefPtr* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clear();
};

// src: PC_PDB_2019 0x141f5ae90
void hkArrayBase::clear() {
    hkRefPtr* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr();
    }
    m_size = 0;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkMeshTexture_clear

// @f4 0x141f5af40  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkMeshTexture {
// Havok array of reference-counted pointers: releases every element, newest first, then frees the
// buffer unless the array does not own it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject() const;

    void removeReference() const
    {
        if ((m_memSizeAndRefCount >> 16) & 0xffff)
        {
            long expected;
            long desired;
            do
            {
                expected = m_memSizeAndRefCount;
                desired = (expected & ~0xffff) | ((expected - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, desired, expected) != expected);
            if ((desired & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    mutable long m_memSizeAndRefCount;
};

template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// A reference to any referenced object (it also keeps its class, not used here).
class hkRefVariant : public hkRefPtr<hkReferencedObject>
{
};

namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void clearAndDeallocate();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

class hkMeshTexture : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x141f5af40
template <>
void hkArray<hkRefPtr<hkMeshTexture>, hkContainerHeapAllocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkRefPtr<hkMeshTexture>));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkMeshTexture

// @f4 0x141f5b020  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshMaterial.h:40
extern unsigned char hkMemoryMeshMaterialClass[];

void* hkMemoryMeshMaterial_getClassType()
{
    return hkMemoryMeshMaterialClass;
}

// @f4 0x141f5b030  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshMaterial.h:83
namespace ns_hkMemoryMeshMaterial_getDisplacementAmount {
struct hkMemoryMeshMaterial {
    float f00, f04, f08, f0c, f10, f14, f18, f1c;
    float f20, f24, f28, f2c, f30, f34, f38, f3c;
    float f40, f44, f48, f4c, f50, f54, f58, f5c;
    float f60, f64, f68, f6c, f70, f74, f78;
    float m_displacementAmount;
};

float hkMemoryMeshMaterial_getDisplacementAmount(const hkMemoryMeshMaterial* p) {
    return p->m_displacementAmount;
}
}   // namespace ns_hkMemoryMeshMaterial_getDisplacementAmount

// @f4 0x141f5b040  Havok/common/geometryutilities/mesh/hkMeshShape.h:91

float hkMeshMaterial::getDisplacementAmount() const
{
    return 0.0f;
}

// @f4 0x141f5b050  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_hkRefPtr_hkMeshTexture_getSize {
struct Obj
{
    char pad[8];
    int f;
};

int hkArrayBase_hkRefPtr_hkMeshTexture_getSize(Obj* p)
{
    return p->f;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkMeshTexture_getSize

// @f4 0x141f5b060  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshMaterial.h:79
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    float value;
};
float hkMemoryMeshMaterial_getTesselationFactor(const Record* record)
{
    return record->value;
}

// @f4 0x141f5b070  Havok/common/geometryutilities/mesh/hkMeshShape.h:87

float hkMeshMaterial::getTesselationFactor() const
{
    return 0.0f;
}

// @f4 0x141f5b080  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshMaterial.h:73
namespace ns_hkMemoryMeshMaterial_getUserData {
class hkMemoryMeshMaterial {
public:
    virtual unsigned __int64 getUserData() const;
};

unsigned __int64 hkMemoryMeshMaterial::getUserData() const
{
    return *reinterpret_cast<const unsigned __int64*>(reinterpret_cast<const char*>(this) + 0x70);
}
}   // namespace ns_hkMemoryMeshMaterial_getUserData

// @f4 0x141f5b090  Havok/common/geometryutilities/mesh/hkMeshShape.h:83
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int hkMeshMaterial_getUserData();
};

int BGSActionData::hkMeshMaterial_getUserData() {
    return 0;
}

// @f4 0x141f5b0a0  Havok/common/base/container/array/hkarray.h:354
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkArrayBase_hkRefPtr_hkMeshTexture_insertAt(void*, void*, int, void*);

void hkArray_hkRefPtr_hkMeshTexture_hkContainerHeapAllocator_insertAt(void* apArg1, int apArg2, void* apArg3)
{
    hkArrayBase_hkRefPtr_hkMeshTexture_insertAt(apArg1, hkContainerHeapAllocator_s_alloc, apArg2, apArg3);
}

// @f4 0x141f5b0c0  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshMaterial.h:84
class hkMemoryMeshMaterial { public: unsigned int prefix[29]; float displacementAmount; virtual void setDisplacementAmount(float f); };
// src: PC_PDB_2019 0x141f5b0c0
void hkMemoryMeshMaterial::setDisplacementAmount(float f) { displacementAmount = f; }

// @f4 0x141f5b0d0  Havok/common/geometryutilities/mesh/hkMeshShape.h:92
// Empty stub: returns immediately without touching any state.
void hkMeshMaterial_setDisplacementAmount() {
}

// @f4 0x141f5b0e0  Havok/common/base/container/array/hkarray.h:348
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkArray_hkRefPtr_hkMeshTexture_hkContainerHeapAllocator_setSize_hkMemoryMeshMaterial {
// src: PC_PDB_2019 0x141f5b0e0 (hkArray<hkRefPtr<hkMeshTexture>,hkContainerHeapAllocator>::setSize,
// Havok/Common/GeometryUtilities/Mesh/Memory/hkMemoryMeshMaterial.cpp)

#define HK_FORCE_INLINE __forceinline

class hkMemoryAllocator;


// src: Havok (hkArrayUtil)
struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

    template <class T>
    HK_FORCE_INLINE static void construct(T* t, int numElements)
    {
        for (int i = 0; i < numElements; ++i)
        {
            ::new ((t + i)) T();
        }
    }

    template <class T>
    HK_FORCE_INLINE static void destruct(T* t, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
};

// hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// src: Havok (hkContainerHeapAllocator)
struct hkContainerHeapAllocator
{
    hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};





// src: PC_PDB_2019 0x141f5b0e0
template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void setSize(int size)
    {
        int cap = this->getCapacity();
        if (cap < size)
        {
            int cap2 = 2 * cap;
            int newCap = (size < cap2) ? cap2 : size;
            hkArrayUtil::_reserve(Allocator().get(), this, newCap, sizeof(T));
        }
        hkArrayUtil::destruct<T>(this->m_data + size, this->m_size - size);
        hkArrayUtil::construct<T>(this->m_data + this->m_size, size - this->m_size);
        this->m_size = size;
    }
};

template void hkArray<hkRefPtr<hkMeshTexture>, hkContainerHeapAllocator>::setSize(int);
}   // namespace ns_hkArray_hkRefPtr_hkMeshTexture_hkContainerHeapAllocator_setSize_hkMemoryMeshMaterial
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141f5b320  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshMaterial.h:80
namespace ns_hkMemoryMeshMaterial_setTesselationFactor {
// Stand-in layout for hkMemoryMeshMaterial (size 128). Only the field written by
// this method is given its real name; the rest keep their offsets.
class hkMemoryMeshMaterial {
public:
    virtual void setTesselationFactor(float f);

    unsigned __int64 unk08;          //  8
    unsigned __int64 m_materialName; // 16
    unsigned __int64 m_textures_m_data;          // 24
    unsigned __int64 unk20;          // 32
    unsigned __int64 unk28;          // 40
    unsigned __int64 unk30;          // 48
    unsigned __int64 unk38;          // 56
    unsigned __int64 unk40;          // 64
    unsigned __int64 unk48;          // 72
    unsigned __int64 unk50;          // 80
    unsigned __int64 unk58;          // 88
    unsigned __int64 unk60;          // 96
    unsigned __int64 unk68;          //104
    unsigned __int64 m_userData;     //112
    float m_tesselationFactor;       //120
    float m_displacementAmount;      //124
};

// src: PC_PDB_2019 0x141f5b320
void hkMemoryMeshMaterial::setTesselationFactor(float f)
{
    m_tesselationFactor = f;
}
}   // namespace ns_hkMemoryMeshMaterial_setTesselationFactor

// @f4 0x141f5b330  Havok/common/geometryutilities/mesh/hkMeshShape.h:88
// Empty stub: returns immediately without touching any state.
void hkMeshMaterial_setTesselationFactor() {
}

// @f4 0x141f5b340  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshMaterial.h:76
namespace ns_hkMemoryMeshMaterial_setUserData {
class hkMemoryMeshMaterial {
public:
    virtual void setUserData(unsigned __int64);
};

void hkMemoryMeshMaterial::setUserData(unsigned __int64 userData)
{
    *reinterpret_cast<unsigned __int64*>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x70) = userData;
}
}   // namespace ns_hkMemoryMeshMaterial_setUserData

// @f4 0x141f5b350  Havok/common/geometryutilities/mesh/hkMeshShape.h:84
// Empty stub: returns immediately without touching any state.
void hkMeshMaterial_setUserData() {
}

// @f4 0x141f5b360  Havok/common/base/types/hkrefptr.inl:127
__int64 hkRefPtr_hkMeshTexture_val(const __int64* value)
{
    return *value;
}
