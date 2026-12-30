// Functions of Havok/common/geometryutilities/mesh/skin/hkSkinBinding in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <xmmintrin.h>
#include "shared/DispatchObject.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkMeshShape.h"

// @f4 0x141f625e0  Havok/common/geometryutilities/mesh/skin/hkSkinBinding.cpp:31
extern const char hkSkinBinding_vftable[];

DispatchObject* hkSkinBinding_ctor_hkFinishLoadedObjectFlag(DispatchObject* self)
{
    self->dispatch = hkSkinBinding_vftable;
    return self;
}

// @f4 0x141f62600  Havok/common/geometryutilities/mesh/skin/hkSkinBinding.cpp:37
namespace ns_hkSkinBinding_getNumSections {
struct hkSkinBinding;

struct hkSkinBinding
{
    uint8_t pad0[0x10];
    hkMeshShape* m_skin; // +0x10
};



void hkSkinBinding_getNumSections(const hkSkinBinding* apArg1)
{
    apArg1->m_skin->getNumSections();
}
}   // namespace ns_hkSkinBinding_getNumSections

// @f4 0x141f62620  Havok/common/geometryutilities/mesh/skin/hkSkinBinding.cpp:45
namespace ns_hkSkinBinding_lockSection {
struct hkSkinBinding;
struct hkMeshShape;

struct hkSkinBinding
{
    uint8_t pad0[0x10];
    hkMeshShape* m_skin; // +0x10
};

struct hkMeshShape
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void getNumSections();
    virtual void lockSection();
};


void hkSkinBinding_lockSection(hkSkinBinding* apArg1)
{
    apArg1->m_skin->lockSection();
}
}   // namespace ns_hkSkinBinding_lockSection

// @f4 0x141f62640  Havok/common/geometryutilities/mesh/skin/hkSkinBinding.cpp:54
namespace ns_hkSkinBinding_unlockSection {
struct hkSkinBinding;
struct hkMeshShape;

struct hkSkinBinding
{
    uint8_t pad0[0x10];
    hkMeshShape* m_skin; // +0x10
};

struct hkMeshShape
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void getNumSections();
    virtual void lockSection();
    virtual void unlockSection();
};


void hkSkinBinding_unlockSection(hkSkinBinding* apArg1)
{
    apArg1->m_skin->unlockSection();
}
}   // namespace ns_hkSkinBinding_unlockSection

// @f4 0x141f62660  Havok/common/geometryutilities/mesh/skin/hkSkinBinding.cpp:62
namespace ns_hkSkinBinding_getName {
struct hkSkinBinding;

struct hkSkinBinding
{
    uint8_t pad0[0x10];
    hkMeshShape* m_skin; // +0x10
};



void hkSkinBinding_getName(const hkSkinBinding* apArg1)
{
    apArg1->m_skin->getName();
}
}   // namespace ns_hkSkinBinding_getName

// @f4 0x141f62680  Havok/common/geometryutilities/mesh/skin/hkSkinBinding.cpp:70
namespace ns_hkSkinBinding_setName {
struct hkSkinBinding;
struct hkMeshShape;

struct hkSkinBinding
{
    uint8_t pad0[0x10];
    hkMeshShape* m10; // +0x10
};

struct hkMeshShape
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void getNumSections();
    virtual void lockSection();
    virtual void unlockSection();
    virtual void getName();
    virtual void setName();
};


void hkSkinBinding_setName(hkSkinBinding* apArg1)
{
    apArg1->m10->setName();
}
}   // namespace ns_hkSkinBinding_setName

// @f4 0x141f626a0  Havok/common/geometryutilities/mesh/skin/hkSkinBinding.cpp:78
extern unsigned char hkSkinBindingClass[];

void* hkSkinBinding_getClassType()
{
    return hkSkinBindingClass;
}

// @f4 0x141f626b0  Havok/common/geometryutilities/mesh/skin/hkSkinBinding.cpp:86
// Havok string helpers.
namespace hkString {
    int strCmp(const char* a, const char* b);
}






// A mesh shape with a skeleton binding.  src: PC_PDB_2019
class hkSkinBinding : public hkMeshShape {
public:
    int findBone(const char* name) const;

    hkRefPtr<hkMeshShape> m_skin;
    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_worldFromBoneTransforms;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_boneNames;
};

// src: PC_PDB_2019 0x141f626b0
int hkSkinBinding::findBone(const char* name) const
{
    for (int i = m_boneNames.getSize() - 1; i >= 0; i--) {
        const char* boneName = m_boneNames[i].cString();
        if (boneName && name && hkString::strCmp(boneName, name) == 0)
            return i;
    }
    return -1;
}

// @f4 0x141f62780
namespace ns_hkSkinBinding_dtor {
class LocalAllocator;

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t size);
};

struct hkStringPtr {
    uint64_t m_stringAndFlag;
};

struct hkMatrix4f {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

struct SmallArray {
    hkStringPtr* data;
    uint32_t size;
    uint32_t capacity;
};

struct BigArray {
    hkMatrix4f* data;
    uint32_t size;
    uint32_t capacity;
};

struct hkMeshShape {
    virtual void unk00();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();

    union {
        uint32_t m_memSizeAndRefCount;
        struct {
            uint16_t count;
            uint16_t flags;
        };
    };
};

struct hkSkinBinding {
    void* vtable;
    uint64_t unk08;
    hkMeshShape* m_skin;
    BigArray m_worldFromBoneTransforms;
    SmallArray m_boneNames;
};

extern LocalAllocator hkContainerHeapAllocator_s_alloc;
extern "C" uint8_t hkBaseObject_vftable[];

void hkStringPtr_dtor(hkStringPtr* element);

static inline hkMemoryAllocator* GlobalAllocator()
{
    return reinterpret_cast<hkMemoryAllocator*>(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc));
}

void hkSkinBinding_dtor(hkSkinBinding* object)
{
    hkStringPtr* elements = object->m_boneNames.data;
    for (int index = (int)object->m_boneNames.size - 1; index >= 0; --index) {
        hkStringPtr_dtor(&elements[index]);
    }

    uint32_t smallCapacity = object->m_boneNames.capacity;
    object->m_boneNames.size = 0;
    if ((int)smallCapacity >= 0)
        GlobalAllocator()->bufFree(object->m_boneNames.data, (smallCapacity & 0x3fffffff) * 8);
    object->m_boneNames.data = 0;
    (&object->m_boneNames.capacity)[0] = 0x80000000;

    uint32_t bigCapacity = object->m_worldFromBoneTransforms.capacity;
    object->m_worldFromBoneTransforms.size = 0;
    if ((int)bigCapacity >= 0)
        GlobalAllocator()->bufFree(object->m_worldFromBoneTransforms.data, (bigCapacity & 0x3fffffff) * 64);
    object->m_worldFromBoneTransforms.data = 0;
    (&object->m_worldFromBoneTransforms.capacity)[0] = 0x80000000;

    hkMeshShape* refObject = object->m_skin;
    if (refObject != 0 && refObject->flags != 0) {
        uint32_t current;
        uint32_t updated;
        do {
            current = refObject->m_memSizeAndRefCount;
            updated = (current & 0xffff0000u) | ((current - 1) & 0xffffu);
        } while (_InterlockedCompareExchange(&refObject->m_memSizeAndRefCount, (long)updated, (long)current) != (long)current);
        if ((uint16_t)updated == 0)
            refObject->deleteThisReferencedObject();
    }
    object->m_skin = 0;

    (&object->vtable)[0] = hkBaseObject_vftable;
}
}   // namespace ns_hkSkinBinding_dtor

// @f4 0x141f62880  Havok/common/geometryutilities/mesh/skin/hkSkinBinding.h:22
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkSkinBinding_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141f628e0
namespace ns_hkSkinBinding_scalar_deleting_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;


class hkMemoryRouter {
public:
    uint64_t pad00[11];
    hkMemoryAllocator* m_heap;
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    uint16_t m_pad08;
    uint16_t m_memSizeAndFlags;
    uint32_t m_referenceCount;
};

class hkSkinBinding : public hkReferencedObject {
public:
    uint64_t pad10[5];

    virtual ~hkSkinBinding();

    static void operator delete(void* p) {
        hkSkinBinding* obj = static_cast<hkSkinBinding*>(p);
        uint16_t memSize = obj->m_memSizeAndFlags;
        int size = sizeof(hkSkinBinding);
        if (memSize != 0xffff) {
            size = memSize;
        }
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->m_heap->blockFree(obj, size);
    }
};

// src: PC_PDB_2019 0x141f628e0
void* hkSkinBinding_scalar_deleting_dtor(hkSkinBinding* self, unsigned int flags) {
    self->hkSkinBinding::~hkSkinBinding();
    if (flags & 1) {
        hkSkinBinding::operator delete(self);
    }
    return self;
}
}   // namespace ns_hkSkinBinding_scalar_deleting_dtor

// @f4 0x141f62940  Havok/common/base/container/array/hkarray.inl:406
struct Matrix {
    __m128 rows[4];

    void CopyFrom(const Matrix& other) {
        rows[0] = other.rows[0];
        rows[1] = other.rows[1];
        rows[2] = other.rows[2];
        rows[3] = other.rows[3];
    }
};

struct ArrayAllocator;
struct MatrixArray;

struct ReserveResult {
    int32_t status;
};

extern void hkArrayUtil_reserve(ReserveResult* result, ArrayAllocator* allocator,
                         MatrixArray* array, int32_t capacity, uint32_t elementSize);

struct MatrixArray {
    Matrix* values;
    int32_t size;
    int32_t capacityAndFlags;

    void Reserve(ArrayAllocator* allocator, int32_t requestedCapacity) {
        const int32_t capacity = capacityAndFlags & 0x3fffffff;
        if (capacity < requestedCapacity) {
            ReserveResult result;
            const int32_t doubled = capacity * 2;
            hkArrayUtil_reserve(&result, allocator, this,
                         requestedCapacity < doubled ? doubled : requestedCapacity, sizeof(Matrix));
        }
    }

    void hkArrayBase_hkMatrix4f_append(ArrayAllocator* allocator, const Matrix* source, int32_t count);
};

void MatrixArray::hkArrayBase_hkMatrix4f_append(ArrayAllocator* allocator, const Matrix* source, int32_t count) {
    const int32_t newSize = size + count;
    if (newSize > (capacityAndFlags & 0x3fffffff))
        Reserve(allocator, newSize);

    Matrix* destination = values + size;
    for (int32_t index = 0; index < count; ++index)
        destination[index].CopyFrom(source[index]);

    size = newSize;
}
