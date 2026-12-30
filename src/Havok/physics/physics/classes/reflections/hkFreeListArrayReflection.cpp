// Functions of Havok/physics/physics/classes/reflections/hkFreeListArrayReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "shared/ValueBuffer.h"
#include "havok_base.h"

// @f4 0x141994850  Havok/physics/physics/classes/reflections/hkFreeListArrayReflection.cpp:72
void finishLoadedObjecthkFreeListArrayhknpMaterialhknpMaterialId8hknpMaterialFreeListArrayOperations()
{
}

// @f4 0x141994860  Havok/physics/physics/classes/reflections/hkFreeListArrayReflection.cpp:78
// src: PC_PDB_2019 0x141994860

// The container's scalar deleting destructor releases a reflection-loaded object.
extern "C" void hkFreeListArray_scalar_deleting_dtor_hknpMaterial(void* p, int flags);

void cleanupLoadedObjecthkFreeListArrayhknpMaterialhknpMaterialId8hknpMaterialFreeListArrayOperations(void* p)
{
    hkFreeListArray_scalar_deleting_dtor_hknpMaterial(p, 0);
}

// @f4 0x141994870  Havok/physics/physics/classes/reflections/hkFreeListArrayReflection.cpp:126
void finishLoadedObjecthkFreeListArrayhknpMotionPropertieshknpMotionPropertiesId8hknpMotionPropertiesFree()
{
}

// @f4 0x141994880  Havok/physics/physics/classes/reflections/hkFreeListArrayReflection.cpp:132
namespace ns_cleanupLoadedObjecthkFreeListArrayhknpMotionPropertieshknpMotionPropertiesId8hknpMotionPropertiesFre {
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void cleanupLoadedObjecthkFreeListArrayhknpMotionPropertieshknpMotionPropertiesId8hknpMotionPropertiesFre(ValueBuffer* p)
{
    uint32_t* slot = &p->unk08;
    *slot = 0;
    int32_t count = p->count;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 64;
        hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc);
        allocator->bufFree(p->data, bytes);
    }
    p->data = 0;
    p->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_cleanupLoadedObjecthkFreeListArrayhknpMotionPropertieshknpMotionPropertiesId8hknpMotionPropertiesFre

// @f4 0x1419948f0  Havok/physics/physics/classes/reflections/hkFreeListArrayReflection.cpp:180
void finishLoadedObjecthkFreeListArrayhknpShapeInstancehkHandleshort32767hknpShapeInstanceIdDiscriminant8()
{
}

// @f4 0x141994900  Havok/physics/physics/classes/reflections/hkFreeListArrayReflection.cpp:186
namespace ns_cleanupLoadedObjecthkFreeListArrayhknpShapeInstancehkHandleshort32767hknpShapeInstanceIdDiscriminant {
extern void* hkFreeListArray_scalar_deleting_dtor_hknpShapeInstance(void* object, unsigned int flags);
// src: PC_PDB_2019 0x141994900
void cleanupLoadedObjecthkFreeListArrayhknpShapeInstancehkHandleshort32767hknpShapeInstanceIdDiscriminant8hknpShapeInstance(void* p) { hkFreeListArray_scalar_deleting_dtor_hknpShapeInstance(p, 0); }
}   // namespace ns_cleanupLoadedObjecthkFreeListArrayhknpShapeInstancehkHandleshort32767hknpShapeInstanceIdDiscriminant

// @f4 0x141994910  Havok/common/base/container/array/hkarray.h:327
// src: PC_PDB_2019 0x141994910  hkFreeListArray<hknpMaterial,hknpMaterialId,8,hknpMaterial::FreeListArrayOperations>::hkFreeListArray<hknpMaterial,hknpMaterialId,8,hknpMaterial::FreeListArrayOperations>(hkFinishLoadedObjectFlag f)
struct hkArray_ctor_hkFreeListArrayElement
{
    hkArray_ctor_hkFreeListArrayElement();
};

hkArray_ctor_hkFreeListArrayElement::hkArray_ctor_hkFreeListArrayElement()
{
}

// @f4 0x141994920  Havok/common/base/container/array/hkarray.h:291
// src: PC_PDB_2019 0x141994920  hkArrayBase<hkFreeListArrayElement<hknpMaterial> >::hkArrayBase<hkFreeListArrayElement<hknpMaterial> >(hkFinishLoadedObjectFlag f)
struct hkArrayBase_hkFreeListArrayElement_hknpMaterial_ctor
{
    hkArrayBase_hkFreeListArrayElement_hknpMaterial_ctor();
};

hkArrayBase_hkFreeListArrayElement_hknpMaterial_ctor::hkArrayBase_hkFreeListArrayElement_hknpMaterial_ctor()
{
}

// @f4 0x141994930  Havok/common/base/container/freelistarray/hkfreelistarray.h:78
// src: PC_PDB_2019 0x141994930
struct hkFreeListArray_ctor
{
    hkFreeListArray_ctor();
};

hkFreeListArray_ctor::hkFreeListArray_ctor()
{
}

// @f4 0x141994940  Havok/common/base/container/freelistarray/hkfreelistarray.h:75
// src: PC_PDB_2019 0x141994940  static void* hkFreeListArray<hknpShapeInstance,hkHandle<short,32767,hknpShapeInstanceIdDiscriminant>,8,hknpShapeInstance>::operator new(unsigned __int64, void* p)
void* hkFreeListArray_operator_new_hknpShapeInstance(unsigned __int64 size, void* p)
{
    return p;
}

// @f4 0x141994950  Havok/common/base/container/freelistarray/hkfreelistarray.h:75
// src: PC_PDB_2019 0x141994950  static void* hkFreeListArray<hknpMotionProperties,hknpMotionPropertiesId,8,hknpMotionProperties::FreeListArrayOperations>::operator new(unsigned __int64, void* p)
void* hkFreeListArray_operator_new_hknpMaterial(unsigned __int64 size, void* p)
{
    return p;
}

// @f4 0x141994960  Havok/common/base/container/freelistarray/hkfreelistarray.h:75
// src: PC_PDB_2019 0x141994960  static void* hkFreeListArray<hknpMotionProperties,hknpMotionPropertiesId,8,hknpMotionProperties::FreeListArrayOperations>::operator new(unsigned __int64, void* p)
void* hkFreeListArray_operator_new_hknpMotionProperties(unsigned __int64 size, void* p)
{
    return p;
}

// @f4 0x141994970  Havok/common/base/container/freelistarray/hkfreelistarray.h:75
namespace ns_hkFreeListArray_operator_delete_hknpShapeInstance {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);



extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;


void hkFreeListArray_operator_delete_hknpShapeInstance(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkFreeListArray_operator_delete_hknpShapeInstance

// @f4 0x1419949b0  Havok/common/base/container/freelistarray/hkfreelistarray.h:75
namespace ns_hkFreeListArray_operator_delete_hknpMaterial {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);



extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;


void hkFreeListArray_operator_delete_hknpMaterial(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkFreeListArray_operator_delete_hknpMaterial

// @f4 0x1419949f0  Havok/common/base/container/freelistarray/hkfreelistarray.h:75
namespace ns_hkFreeListArray_operator_delete_hknpMotionProperties {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);



extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;


void hkFreeListArray_operator_delete_hknpMotionProperties(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkFreeListArray_operator_delete_hknpMotionProperties

// @f4 0x141994a30
namespace ns_hkFreeListArray_scalar_deleting_dtor_hknpShapeInstance {
extern "C" {
__declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;
}

struct HkAlloc {
    void** vtbl;
    void BlockFree(void* p, int32_t sz) {
        typedef void (*Fn)(HkAlloc*, void*, int32_t);
        ((Fn)vtbl[2])(this, p, sz);
    }
    void BufFree(void* p, int32_t sz) {
        typedef void (*Fn)(HkAlloc*, void*, int32_t);
        ((Fn)vtbl[4])(this, p, sz);
    }
};
extern "C" HkAlloc hkContainerHeapAllocator_s_alloc;

struct HkThreadMem {
    uint8_t pad0[0x58];
    HkAlloc* heapAlloc;
};

struct hknpShape {
    void** vtbl;
    union {
        long raw;
        struct {
            uint16_t memSizeAndFlags;
            uint16_t refCount;
        } s;
    } ref;
    void DeleteThis() {
        typedef void (*Fn)(hknpShape*);
        ((Fn)vtbl[3])(this);
    }
    void RemoveReference() {
        if (ref.s.refCount != 0) {
            long cur, next;
            do {
                cur = ref.raw;
                next = (cur & ~0xffff) | ((cur - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&ref.raw, next, cur) != cur);
            if ((uint16_t)next == 0) {
                DeleteThis();
            }
        }
    }
};

struct ArrayElem {
    uint8_t pad0[0x50];
    hknpShape* obj;
    uint8_t pad58[8];
    uint8_t flag60;
    uint8_t pad61[0x1f];
};

struct ArrayOwner {
    ArrayElem* data;
    int32_t size;
    int32_t capAndFlags;
};

extern "C" ArrayOwner* hkFreeListArray_scalar_deleting_dtor_hknpShapeInstance(ArrayOwner* self, uint32_t flags) {
    for (int32_t i = 0; i < self->size; ++i) {
        ArrayElem* e = &self->data[i];
        if (!e->flag60) {
            if (e->obj) {
                e->obj->RemoveReference();
            }
            e->obj = 0;
        }
    }
    int32_t& sizeRef = self->size;
    sizeRef = 0;
    if ((self->capAndFlags & 0x80000000) == 0) {
        hkContainerHeapAllocator_s_alloc.BufFree(self->data, (self->capAndFlags & 0x3fffffff) * sizeof(ArrayElem));
    }
    self->data = 0;
    self->capAndFlags = 0x80000000;
    if (flags & 1) {
        HkThreadMem* tm = (HkThreadMem*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        tm->heapAlloc->BlockFree(self, 0x18);
    }
    return self;
}
}   // namespace ns_hkFreeListArray_scalar_deleting_dtor_hknpShapeInstance

// @f4 0x141994c10
namespace ns_hkFreeListArray_scalar_deleting_dtor_hknpMotionProperties {
struct hknpMotionProperties;
struct hknpMotionPropertiesId;
struct hkFreeListArrayElement_hknpMotionProperties;
struct hkMemoryAllocator;
struct ThreadContext;
struct Deleter;

struct hkArray_hkFreeListArrayElement_hknpMotionProperties
{
    hkFreeListArrayElement_hknpMotionProperties* m0;
    int m8;
    int mc;
};

struct hkFreeListArray_hknpMotionProperties_hknpMotionPropertiesId_8
{
    hkArray_hkFreeListArrayElement_hknpMotionProperties m_elements;
    int m_firstFree;
    int pad14;
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void* bufFree(void*, int);
};

struct ThreadContext
{
    uint8_t pad0[0x58];
    Deleter* m58;
};

struct Deleter
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void* blockFree(hkFreeListArray_hknpMotionProperties_hknpMotionPropertiesId_8*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkContainerHeapAllocator_s_alloc[];
extern "C" ThreadContext* (__stdcall *imp_TlsGetValue)(int);

// src: PC_PDB_2019 0x141994c10
void* hkFreeListArray_hknpMotionProperties_hknpMotionPropertiesId_8_ScalarDeletingDestructor(hkFreeListArray_hknpMotionProperties_hknpMotionPropertiesId_8* self, unsigned int flags)
{
    int& count = self->m_elements.m8;
    count = 0;
    int capacity = self->m_elements.mc;
    if (capacity >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(self->m_elements.m0, (capacity & 0x3fffffff) * 0x40);
    }
    self->m_elements.m0 = nullptr;
    self->m_elements.mc = 0x80000000;
    if ((flags & 1) != 0)
    {
        ThreadContext* context = imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
        context->m58->blockFree(self, 0x18);
    }
    return self;
}
}   // namespace ns_hkFreeListArray_scalar_deleting_dtor_hknpMotionProperties

// @f4 0x142ae3d00  Havok/physics/physics/classes/reflections/hkFreeListArrayReflection.cpp:66
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hkFreeListArray_Members_hknpMaterial[];
extern char str_hkFreeListArrayhknpMaterialhknpMaterialI[];
extern unsigned char hkFreeListArrayhknpMaterialhknpMaterialId8hknpMaterialFreeListArrayOperationsClass[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hkFreeListArrayhknpMaterialhknpMaterialId8hknpMaterialFreeListArrayOperationsClass()
{
    hkClass_ctor(hkFreeListArrayhknpMaterialhknpMaterialId8hknpMaterialFreeListArrayOperationsClass, str_hkFreeListArrayhknpMaterialhknpMaterialI, 0, 24,
                  0, 0, 0, 0, hkFreeListArray_Members_hknpMaterial, 2, 0, 0, 0, 0);
}

// @f4 0x142ae3d60  Havok/physics/physics/classes/reflections/hkFreeListArrayReflection.cpp:120
namespace ns_init_hkFreeListArrayhknpMotionPropertieshknpMotionPropertiesId8hknpMotionPropertiesFreeListArrayOperationsClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkFreeListArrayhknpMotionPropertieshknpMotionPropertiesId8hknpMotionPropertiesFreeListArrayOperationsClass;
extern hkClassMember const hkFreeListArray_Members_hknpMotionProperties[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkFreeListArrayhknpMotionPropertieshknpMotionPropertiesId8hknpMotionPropertiesFreeListArrayOperations"); named like the bound hkClassInit_ siblings
void hkClassInit_hkFreeListArrayhknpMotionPropertieshknpMotionPropertiesId8hknpMotionPropertiesFreeListArrayOperations()
{
    hkClass_ctor(&hkFreeListArrayhknpMotionPropertieshknpMotionPropertiesId8hknpMotionPropertiesFreeListArrayOperationsClass, "hkFreeListArrayhknpMotionPropertieshknpMotionPropertiesId8hknpMotionPropertiesFreeListArrayOperations", 0, 24, 0, 0, 0, 0, hkFreeListArray_Members_hknpMotionProperties, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkFreeListArrayhknpMotionPropertieshknpMotionPropertiesId8hknpMotionPropertiesFreeListArrayOperationsClass

// @f4 0x142ae3dc0  Havok/physics/physics/classes/reflections/hkFreeListArrayReflection.cpp:174
namespace ns_init_hkFreeListArrayhknpShapeInstancehkHandleshort32767hknpShapeInstanceIdDiscriminant8hknpShapeInstanceClass {
extern char hkFreeListArrayhknpShapeInstancehkHandleshort32767hknpShapeInstanceIdDiscriminant8hknpShapeInstanceClass;
extern char str_hkFreeListArrayhknpShapeInstancehkHandle;
extern char hkFreeListArray_Members_hknpShapeInstance;

extern void hkClass_ctor(
    void*, void*, int, int,
    uint64_t, uint32_t, uint64_t, uint32_t,
    void*, uint32_t, uint64_t, uint64_t,
    uint32_t, uint32_t);

void init_hkFreeListArrayhknpShapeInstancehkHandleshort32767hknpShapeInstanceIdDiscriminant8hknpShapeInstanceClass()
{
    hkClass_ctor(
        &hkFreeListArrayhknpShapeInstancehkHandleshort32767hknpShapeInstanceIdDiscriminant8hknpShapeInstanceClass,
        &str_hkFreeListArrayhknpShapeInstancehkHandle,
        0,
        0x18,
        0,
        0,
        0,
        0,
        &hkFreeListArray_Members_hknpShapeInstance,
        2,
        0,
        0,
        0,
        0);
}
}   // namespace ns_init_hkFreeListArrayhknpShapeInstancehkHandleshort32767hknpShapeInstanceIdDiscriminant8hknpShapeInstanceClass
