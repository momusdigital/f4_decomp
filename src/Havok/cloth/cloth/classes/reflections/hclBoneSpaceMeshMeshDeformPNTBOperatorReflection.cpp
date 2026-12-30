// Functions of Havok/cloth/cloth/classes/reflections/hclBoneSpaceMeshMeshDeformPNTBOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <limits.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141df6ad0  Havok/cloth/cloth/classes/reflections/hclBoneSpaceMeshMeshDeformPNTBOperatorReflection.cpp:72
namespace ns_finishLoadedObjecthclBoneSpaceMeshMeshDeformPNTBOperator {
extern const void* const hclOperator_vftable[];
extern const void* const hclBoneSpaceMeshMeshDeformPNTBOperator_vftable[];

struct OperatorSettings;
OperatorSettings* hkStringPtr_ctor_hkFinishLoadedObjectFlag(OperatorSettings* settings);

struct ClothOperator
{
    const void* const* dispatch;
    uint64_t referenceState;

    struct
    {
        uint64_t bindingState;
        uint32_t vertexFormat;
    } settings;
};

void finishLoadedObjecthclBoneSpaceMeshMeshDeformPNTBOperator(ClothOperator* p)
{
    if (p)
    {
        p->dispatch = hclOperator_vftable;
        hkStringPtr_ctor_hkFinishLoadedObjectFlag(reinterpret_cast<OperatorSettings*>(&p->settings));
        p->dispatch = hclBoneSpaceMeshMeshDeformPNTBOperator_vftable;
        p->settings.vertexFormat = 0x1d;
    }
}
}   // namespace ns_finishLoadedObjecthclBoneSpaceMeshMeshDeformPNTBOperator

// @f4 0x141df6b10  Havok/cloth/cloth/classes/reflections/hclBoneSpaceMeshMeshDeformPNTBOperatorReflection.cpp:78
namespace ns_cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPNTBOperator {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hclBoneSpaceMeshMeshDeformPNTBOperator;

struct hclBoneSpaceMeshMeshDeformPNTBOperator
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPNTBOperator(hclBoneSpaceMeshMeshDeformPNTBOperator* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPNTBOperator

// @f4 0x141df6bb0  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformPNTBOperator.h:65
// The default constructor of hclBoneSpaceMeshMeshDeformPNTBOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (29).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString {
    NameString() { hkStringPtr_ctor_hkFinishLoadedObjectFlag(); }

    void hkStringPtr_ctor_hkFinishLoadedObjectFlag();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclBoneSpaceMeshMeshDeformPNTBOperator : public hclOperator {
public:
    hclBoneSpaceMeshMeshDeformPNTBOperator();
    virtual ~hclBoneSpaceMeshMeshDeformPNTBOperator();
};

hclBoneSpaceMeshMeshDeformPNTBOperator::hclBoneSpaceMeshMeshDeformPNTBOperator()
{
    type = 29;
}

// @f4 0x141df6bf0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hclBoneSpaceDeformer_LocalBlockPNTB {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_dtor_hclBoneSpaceDeformer_LocalBlockPNTB(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 640);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_dtor_hclBoneSpaceDeformer_LocalBlockPNTB

// @f4 0x141df6c50  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hclBoneSpaceDeformer_LocalBlockUnpackedPNTB {
typedef void (*BufFreeFn)(void* self, void* p, int numBytes);
struct HeapAllocator { BufFreeFn* vtable; };
extern HeapAllocator hkContainerHeapAllocator_s_alloc;
struct hkArray1024 { void* data; int size; int capacityAndFlags; void clearAndDeallocate(); };
void hkArray1024::clearAndDeallocate() { size = 0; if (capacityAndFlags >= 0) hkContainerHeapAllocator_s_alloc.vtable[4](&hkContainerHeapAllocator_s_alloc, data, (capacityAndFlags & 0x3fffffff) * 1024); data = 0; capacityAndFlags = 0x80000000; }
}   // namespace ns_hkArray_dtor_hclBoneSpaceDeformer_LocalBlockUnpackedPNTB

// @f4 0x141df6ce0  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformPNTBOperator.h:21
namespace ns_hclBoneSpaceMeshMeshDeformPNTBOperator_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hclBoneSpaceMeshMeshDeformPNTBOperator_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclBoneSpaceMeshMeshDeformPNTBOperator_operator_delete

// @f4 0x141df6d30
namespace ns_hclBoneSpaceMeshMeshDeformPNTBOperator_scalar_deleting_dtor {
void hclBoneSpaceMeshMeshDeformPNTBOperator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclBoneSpaceMeshMeshDeformPNTBOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclBoneSpaceMeshMeshDeformPNTBOperator(void* object, uint32_t flags) {
    hclBoneSpaceMeshMeshDeformPNTBOperator_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 184 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hclBoneSpaceMeshMeshDeformPNTBOperator_scalar_deleting_dtor

// @f4 0x141df6d90  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hclBoneSpaceDeformer_LocalBlockPNTB_clearAndDeallocate {

// class key unknown (no RTTI)
class hclBoneSpaceDeformer {
public:
    // class key unknown (no RTTI)
    struct LocalBlockPNTB {
        uint8_t data[0x280];  // src: reasoned (the size the code uses)
    };
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Empties the array and frees its heap block (unless it does not own it).  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hclBoneSpaceDeformer::LocalBlockPNTB>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hclBoneSpaceDeformer::LocalBlockPNTB)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hclBoneSpaceDeformer_LocalBlockPNTB_clearAndDeallocate

// @f4 0x141df6de0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_hclBoneSpaceDeformer_LocalBlockUnpackedPNTB {
class hkMemoryAllocator
{
public:
    virtual void unknown000();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* buffer, int32_t numBytes);
};

struct LocalBlockUnpackedPNTB
{
    unsigned char unknown000[0x400];
};

class hkArray
{
public:
    enum
    {
        kCapacityMask = 0x3FFFFFFF,
        kDontDeallocate = (int32_t)0x80000000
    };

    void hkArrayBase_clearAndDeallocate_hclBoneSpaceDeformer(hkMemoryAllocator& allocator);

    LocalBlockUnpackedPNTB* _data;
    int32_t _size;
    int32_t _capacityAndFlags;
};

void hkArray::hkArrayBase_clearAndDeallocate_hclBoneSpaceDeformer(hkMemoryAllocator& alloc)
{
    _size = 0;
    if ((_capacityAndFlags & kDontDeallocate) == 0)
    {
        alloc.bufFree(_data, (_capacityAndFlags & kCapacityMask) * sizeof(LocalBlockUnpackedPNTB));
        _data = 0;
        _capacityAndFlags = kDontDeallocate;
    }
    else
    {
        _data = 0;
        _capacityAndFlags = kDontDeallocate;
    }
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hclBoneSpaceDeformer_LocalBlockUnpackedPNTB

// @f4 0x141df6e60  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hclBoneSpaceDeformer_LocalBlockPNTB {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_clearAndDeallocate_hclBoneSpaceDeformer_LocalBlockPNTB(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 640);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hclBoneSpaceDeformer_LocalBlockPNTB

// @f4 0x141df6ec0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hclBoneSpaceDeformer_LocalBlockUnpackedPNTB {
typedef void (*BufFreeFn)(void* self, void* p, int numBytes);
struct HeapAllocator { BufFreeFn* vtable; };
extern HeapAllocator hkContainerHeapAllocator_s_alloc;
struct hkArray1024 { void* data; int size; int capacityAndFlags; void clearAndDeallocate(); };
void hkArray1024::clearAndDeallocate() { size = 0; if (capacityAndFlags >= 0) hkContainerHeapAllocator_s_alloc.vtable[4](&hkContainerHeapAllocator_s_alloc, data, (capacityAndFlags & 0x3fffffff) * 1024); data = 0; capacityAndFlags = 0x80000000; }
}   // namespace ns_hkArray_clearAndDeallocate_hclBoneSpaceDeformer_LocalBlockUnpackedPNTB

// @f4 0x142b0b4b0  Havok/cloth/cloth/classes/reflections/hclBoneSpaceMeshMeshDeformPNTBOperatorReflection.cpp:62
extern const char hclBoneSpaceMeshMeshDeformPNTBOperatorClass_Members[];
extern unsigned char hclBoneSpaceMeshMeshDeformOperatorClass[];
extern unsigned char hclBoneSpaceMeshMeshDeformPNTBOperatorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclBoneSpaceMeshMeshDeformPNTBOperatorClass()
{
    hkClass_ctor(hclBoneSpaceMeshMeshDeformPNTBOperatorClass, "hclBoneSpaceMeshMeshDeformPNTBOperator", hclBoneSpaceMeshMeshDeformOperatorClass, 184, 0, 0, 0, 0, hclBoneSpaceMeshMeshDeformPNTBOperatorClass_Members, 2, 0, 0, 0, 1);
}

// @f4 0x142b0b520  Havok/cloth/cloth/classes/reflections/hclBoneSpaceMeshMeshDeformPNTBOperatorReflection.cpp:104
extern const void* hclBoneSpaceMeshMeshDeformPNTBOperatorTypeInfo;
extern const void* hclBoneSpaceMeshMeshDeformPNTBOperatorTypeInfo_m_scopedName;
extern void (*hclBoneSpaceMeshMeshDeformPNTBOperatorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hclBoneSpaceMeshMeshDeformPNTBOperatorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hclBoneSpaceMeshMeshDeformPNTBOperatorTypeInfo_m_vtable;
extern unsigned __int64 hclBoneSpaceMeshMeshDeformPNTBOperatorTypeInfo_m_size;
extern char str_hclBoneSpaceMeshMeshDeformPNTBOperator[];
extern char str_hclBoneSpaceMeshMeshDeformPNTBOperator_2[];
void* getVtablehclBoneSpaceMeshMeshDeformPNTBOperator();
void finishLoadedObjecthclBoneSpaceMeshMeshDeformPNTBOperator();
void cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPNTBOperator();

void init_hclBoneSpaceMeshMeshDeformPNTBOperatorTypeInfo()
{
	void* pResult = getVtablehclBoneSpaceMeshMeshDeformPNTBOperator();
	hclBoneSpaceMeshMeshDeformPNTBOperatorTypeInfo = str_hclBoneSpaceMeshMeshDeformPNTBOperator;
	hclBoneSpaceMeshMeshDeformPNTBOperatorTypeInfo_m_scopedName = str_hclBoneSpaceMeshMeshDeformPNTBOperator_2;
	hclBoneSpaceMeshMeshDeformPNTBOperatorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclBoneSpaceMeshMeshDeformPNTBOperator;
	hclBoneSpaceMeshMeshDeformPNTBOperatorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclBoneSpaceMeshMeshDeformPNTBOperator;
	hclBoneSpaceMeshMeshDeformPNTBOperatorTypeInfo_m_vtable = pResult;
	hclBoneSpaceMeshMeshDeformPNTBOperatorTypeInfo_m_size = 0xb8;
}
