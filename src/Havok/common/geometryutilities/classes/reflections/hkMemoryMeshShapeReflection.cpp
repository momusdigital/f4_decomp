// Functions of Havok/common/geometryutilities/classes/reflections/hkMemoryMeshShapeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"

// @f4 0x141df0320  Havok/common/geometryutilities/classes/reflections/hkMemoryMeshShapeReflection.cpp:80
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkMemoryMeshShapeSection() {
}

// @f4 0x141df0330  Havok/common/geometryutilities/classes/reflections/hkMemoryMeshShapeReflection.cpp:86
void hkMemoryMeshShape_Section_dtor();

void cleanupLoadedObjecthkMemoryMeshShapeSection(void)
{
    hkMemoryMeshShape_Section_dtor();
    return;
}

// @f4 0x141df0340  Havok/common/geometryutilities/classes/reflections/hkMemoryMeshShapeReflection.cpp:137
void hkMemoryMeshShape_ctor(void* object);

void finishLoadedObjecthkMemoryMeshShape(void* object)
{
    if (object != 0)
        hkMemoryMeshShape_ctor(object);
}

// @f4 0x141df0360  Havok/common/geometryutilities/classes/reflections/hkMemoryMeshShapeReflection.cpp:143
namespace ns_cleanupLoadedObjecthkMemoryMeshShape {
struct hkMemoryMeshShape;

struct hkMemoryMeshShape
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkMemoryMeshShape(hkMemoryMeshShape* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkMemoryMeshShape

// @f4 0x141df0370  Havok/common/geometryutilities/classes/reflections/hkMemoryMeshShapeReflection.cpp:147
namespace ns_getVtablehkMemoryMeshShape {
// src: PC_PDB_2019 0x141df0370
// getVtablehkMemoryMeshShape
// Returns the vtable pointer a freshly constructed memory mesh shape carries in its
// first word.


class hkMemoryMeshShape
{
public:
    hkMemoryMeshShape(hkFinishLoadedObjectFlag flag);

    void* m_vtable;                  // 0x00, set by the constructor
    unsigned char m_data[0x48];      // 0x08
};

void* getVtablehkMemoryMeshShape()
{
    hkMemoryMeshShape u((hkFinishLoadedObjectFlag()));
    return u.m_vtable;
}
}   // namespace ns_getVtablehkMemoryMeshShape

// @f4 0x141df03c0  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkMeshMaterial_dtor {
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
}   // namespace ns_hkRefPtr_hkMeshMaterial_dtor

// @f4 0x141df0420  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkMeshVertexBuffer_dtor {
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
}   // namespace ns_hkRefPtr_hkMeshVertexBuffer_dtor

// @f4 0x141df0480
namespace ns_hkMemoryMeshShape_Section_dtor {
class Allocator;

struct hkReferencedObject
{
    virtual void unk00();
    virtual void unk08();
    virtual void getClassType();
    virtual void release();

    union
    {
        uint32_t m_memSizeAndRefCount;
        struct
        {
            uint16_t refCount;
            uint16_t latch;
        } halves;
    };
};

struct TaskVTable
{
    void (*unk00)();
    void (*unk08)();
    void (*getClassType)();
    void (*unk18)();
    void (*unk20)(void* self, void* ptr, uint32_t count);
};

struct TaskManager
{
    TaskVTable* vtable;
};

extern Allocator hkContainerHeapAllocator_s_alloc;

struct Section
{
    hkReferencedObject* m_vertexBuffer;
    hkReferencedObject* m_material;
    void* m_boneMatrixMap_m_mapping_m_data;
    uint32_t m_boneMatrixMap_m_mapping_m_size;
    uint32_t m_boneMatrixMap_m_mapping_m_capacityAndFlags;
};

static inline void ReleaseRef(hkReferencedObject* object)
{
    if (object == 0)
        return;
    if (object->halves.latch == 0)
        return;

    uint32_t oldCount;
    uint32_t newCount;
    do
    {
        oldCount = object->m_memSizeAndRefCount;
        newCount = (((oldCount - 1) ^ oldCount) & 0xffffu) ^ oldCount;
    } while (_InterlockedCompareExchange((long*)&object->m_memSizeAndRefCount, (long)newCount, (long)oldCount) != (long)oldCount);

    if ((newCount & 0xffffu) == 0)
        object->release();
}

void hkMemoryMeshShape_Section_dtor(Section* handle)
{
    uint32_t flags = handle->m_boneMatrixMap_m_mapping_m_capacityAndFlags;
    handle->m_boneMatrixMap_m_mapping_m_size = 0;

    if ((flags & 0x80000000u) == 0)
        (*reinterpret_cast<TaskManager*>(&hkContainerHeapAllocator_s_alloc)).vtable->unk20(&hkContainerHeapAllocator_s_alloc, handle->m_boneMatrixMap_m_mapping_m_data, (flags & 0x3fffffffu) * 2u);

    handle->m_boneMatrixMap_m_mapping_m_data = 0;
    (&handle->m_boneMatrixMap_m_mapping_m_capacityAndFlags)[0] = 0x80000000u;

    ReleaseRef(handle->m_material);
    (&handle->m_material)[0] = 0;

    ReleaseRef(handle->m_vertexBuffer);
    handle->m_vertexBuffer = 0;
}
}   // namespace ns_hkMemoryMeshShape_Section_dtor

// @f4 0x141df0580  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshShape.h:31
namespace ns_hkMemoryMeshShape_Section_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkMemoryMeshShape_Section_operator_delete(int64_t p)
{
  int64_t value1;

  if (p != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(p), (uint64_t)(0x38));
  }
  return;
}
}   // namespace ns_hkMemoryMeshShape_Section_operator_delete

// @f4 0x141df05c0
namespace ns_hkMemoryMeshShape_Section_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkMemoryMeshShape_Section_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    hkMemoryMeshShape_Section_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x38);
    }
    return self;
}
}   // namespace ns_hkMemoryMeshShape_Section_scalar_deleting_dtor

// @f4 0x142b05f00  Havok/common/geometryutilities/classes/reflections/hkMemoryMeshShapeReflection.cpp:127
extern unsigned char hkMemoryMeshShape_Members[];
extern unsigned char hkMeshShapeClass[];
extern unsigned char hkMemoryMeshShapeClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkMemoryMeshShapeClass()
{
    hkClass_ctor(hkMemoryMeshShapeClass, "hkMemoryMeshShape", hkMeshShapeClass, 72, 0, 0, 0, 0, hkMemoryMeshShape_Members, 4, 0, 0, 0, 1);
}

// @f4 0x142b05f70  Havok/common/geometryutilities/classes/reflections/hkMemoryMeshShapeReflection.cpp:70
extern unsigned char hkMemoryMeshShape_SectionClass_Members[];
extern unsigned char hkMemoryMeshShapeSectionClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkMemoryMeshShapeSectionClass()
{
    hkClass_ctor(hkMemoryMeshShapeSectionClass, "hkMemoryMeshShapeSection", 0, 56, 0, 0, 0, 0, hkMemoryMeshShape_SectionClass_Members, 9, 0, 0, 0, 0);
}

// @f4 0x142b05fd0  Havok/common/geometryutilities/classes/reflections/hkMemoryMeshShapeReflection.cpp:169
extern const void* hkMemoryMeshShapeTypeInfo;
extern const void* hkMemoryMeshShapeTypeInfo_m_scopedName;
extern void (*hkMemoryMeshShapeTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkMemoryMeshShapeTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkMemoryMeshShapeTypeInfo_m_vtable;
extern unsigned __int64 hkMemoryMeshShapeTypeInfo_m_size;
extern char str_hkMemoryMeshShape[];
extern char str_hkMemoryMeshShape_2[];
void* getVtablehkMemoryMeshShape();
void finishLoadedObjecthkMemoryMeshShape();
void cleanupLoadedObjecthkMemoryMeshShape();

void init_hkMemoryMeshShapeTypeInfo()
{
	void* pResult = getVtablehkMemoryMeshShape();
	hkMemoryMeshShapeTypeInfo = str_hkMemoryMeshShape;
	hkMemoryMeshShapeTypeInfo_m_scopedName = str_hkMemoryMeshShape_2;
	hkMemoryMeshShapeTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkMemoryMeshShape;
	hkMemoryMeshShapeTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkMemoryMeshShape;
	hkMemoryMeshShapeTypeInfo_m_vtable = pResult;
	hkMemoryMeshShapeTypeInfo_m_size = 0x48;
}

// @f4 0x142b06030  Havok/common/geometryutilities/classes/reflections/hkMemoryMeshShapeReflection.cpp:49
extern uint64_t hkMeshSectionPrimitiveTypeEnum;
extern uint64_t hkMemoryMeshShape_SectionClass_Members_3_m_enum;
extern uint64_t hkMeshSectionMeshSectionIndexTypeEnum;
extern uint64_t hkMemoryMeshShape_SectionClass_Members_5_m_enum;

// src: REASONED; Copies two static values in order.
void init_hkMemoryMeshShape_SectionClass_Members() {
    hkMemoryMeshShape_SectionClass_Members_3_m_enum = hkMeshSectionPrimitiveTypeEnum;
    hkMemoryMeshShape_SectionClass_Members_5_m_enum = hkMeshSectionMeshSectionIndexTypeEnum;
}
