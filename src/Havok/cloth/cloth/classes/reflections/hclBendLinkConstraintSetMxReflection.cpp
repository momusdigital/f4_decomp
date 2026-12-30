// Functions of Havok/cloth/cloth/classes/reflections/hclBendLinkConstraintSetMxReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "shared/Alloc.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141df4790  Havok/cloth/cloth/classes/reflections/hclBendLinkConstraintSetMxReflection.cpp:75
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclBendLinkConstraintSetMxBatch()
{
}

// @f4 0x141df47a0  Havok/cloth/cloth/classes/reflections/hclBendLinkConstraintSetMxReflection.cpp:127
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclBendLinkConstraintSetMxSingle()
{
}

// @f4 0x141df47f0  Havok/cloth/cloth/classes/reflections/hclBendLinkConstraintSetMxReflection.cpp:182
namespace ns_cleanupLoadedObjecthclBendLinkConstraintSetMx {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hclBendLinkConstraintSetMx;

struct hclBendLinkConstraintSetMx
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclBendLinkConstraintSetMx(hclBendLinkConstraintSetMx* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclBendLinkConstraintSetMx

// @f4 0x141df4800  Havok/cloth/cloth/classes/reflections/hclBendLinkConstraintSetMxReflection.cpp:186
namespace ns_getVtablehclBendLinkConstraintSetMx {
// vftables (src: RTTI): hclConstraintSet and hclAntiPinchConstraintSet.
extern const void* const hclConstraintSet_vftable[];
extern const void* const hclBendLinkConstraintSetMx_vftable[];

// hkStringPtr finish-loading constructor (hkFinishLoadedObjectFlag).
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* string, int32_t finishing);

// A finish-loaded hclAntiPinchConstraintSet laid out on the stack.
struct ConstraintSet {
    const void* const* vftable;  // 00
    char pad08[8];
    char name[0x30];             // 10
};

// The vftable of hclAntiPinchConstraintSet, found by finish-constructing a temporary (Havok vtable registry helper).
const void* const* getVtablehclBendLinkConstraintSetMx()
{
    ConstraintSet u;
    u.vftable = hclConstraintSet_vftable;
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(u.name, 0);
    return hclBendLinkConstraintSetMx_vftable;
}
}   // namespace ns_getVtablehclBendLinkConstraintSetMx

// @f4 0x141df4890  Havok/cloth/cloth/constraint/bendlink/hclBendLinkConstraintSetMx.h:107
// The default constructor of hclBendLinkConstraintSetMx: the hclConstraintSet part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (14).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString {
    NameString() { hkStringPtr_ctor_hkFinishLoadedObjectFlag(); }

    void hkStringPtr_ctor_hkFinishLoadedObjectFlag();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet() {}
    virtual ~hclConstraintSet();

    uint64_t           unk08;  // 08
    NameString   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclBendLinkConstraintSetMx : public hclConstraintSet {
public:
    hclBendLinkConstraintSetMx();
    virtual ~hclBendLinkConstraintSetMx();
};

hclBendLinkConstraintSetMx::hclBendLinkConstraintSetMx()
{
    type = 14;
}

// @f4 0x141df48d0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hclBendLinkConstraintSetMx_Batch_hkContainerHeapAllocator_dtor {
extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

struct Array {
    void* data;
    int32_t size;
    int32_t capAndFlags;

    // Resets element count to zero and deallocates owned array storage.
    // src: reasoned name
    void ClearAndDeallocate();
};

void Array::ClearAndDeallocate() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((Alloc*)hkContainerHeapAllocator_s_alloc)->Free(data, (cap & 0x3fffffff) * 0x1c0);
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    } else {
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    }
}
}   // namespace ns_hkArray_hclBendLinkConstraintSetMx_Batch_hkContainerHeapAllocator_dtor

// @f4 0x141df4940  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hclBendLinkConstraintSetMx_Single_hkContainerHeapAllocator_dtor {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_hclBendLinkConstraintSetMx_Single_hkContainerHeapAllocator_dtor(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 28);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_hclBendLinkConstraintSetMx_Single_hkContainerHeapAllocator_dtor

// @f4 0x141df49c0
namespace ns_hclBendLinkConstraintSetMx_dtor {
struct ArrayAllocator;
struct AllocatorVtable {void* slots[4];void (*FreeArray)(ArrayAllocator*,void*,unsigned);};
struct ArrayAllocator {AllocatorVtable* vtable;void FreeArray(void* data,unsigned size){vtable->FreeArray(this,data,size);}};
extern ArrayAllocator hkContainerHeapAllocator_s_alloc;
struct ArrayStorage {void* data;int count;unsigned capacity;void release(unsigned elementSize){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)hkContainerHeapAllocator_s_alloc.FreeArray(data,(cap&0x3fffffffu)*elementSize);data=0;capacity=0x80000000u;}};
struct hclBendLinkConstraintSetMx{void* field00;void* field08;void* field10;void* field18;ArrayStorage first;ArrayStorage second;void hclConstraintSet_dtor();void hclBendLinkConstraintSetMx_dtor();};void hclBendLinkConstraintSetMx::hclBendLinkConstraintSetMx_dtor(){second.release(28);first.release(448);hclConstraintSet_dtor();}
}   // namespace ns_hclBendLinkConstraintSetMx_dtor

// @f4 0x141df4a70  Havok/cloth/cloth/constraint/bendlink/hclBendLinkConstraintSetMx.h:32
namespace ns_hclBendLinkConstraintSetMx_operator_delete {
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
void hclBendLinkConstraintSetMx_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclBendLinkConstraintSetMx_operator_delete

// @f4 0x141df4ac0
namespace ns_hclBendLinkConstraintSetMx_scalar_deleting_dtor {
void hclBendLinkConstraintSetMx_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclBendLinkConstraintSetMx; REASONED destroys the object and conditionally releases its storage.
void* DeletehclBendLinkConstraintSetMx(void* object, uint32_t flags) {
    hclBendLinkConstraintSetMx_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 64 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hclBendLinkConstraintSetMx_scalar_deleting_dtor

// @f4 0x141df4b20  Havok/common/base/container/array/hkarray.inl:169

// 0x1C0-byte array element.
struct Batch
{
    uint8_t bytes[0x1c0];
};

// Array whose capacity word keeps flag bits at the top; bit 31 means the storage is not owned.
struct LargeElementArray
{
    Batch* data;
    int size;                  // 0x08
    int capacityAndFlags;      // 0x0c

    void hkArrayBase_hclBendLinkConstraintSetMx_Batch_clearAndDeallocate(hkMemoryAllocator& allocator);
};

// Empties the array and frees owned storage, leaving it with no buffer.
void LargeElementArray::hkArrayBase_hclBendLinkConstraintSetMx_Batch_clearAndDeallocate(hkMemoryAllocator& allocator)
{
    size = 0;
    if (capacityAndFlags >= 0)
        allocator.bufFree(data, (capacityAndFlags & 0x3fffffff) * sizeof(Batch));
    data = 0;
    capacityAndFlags = 0x80000000;
}

// @f4 0x141df4b80  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hclBendLinkConstraintSetMx_Single_clearAndDeallocate {

// src: RTTI (class key)
class hclBendLinkConstraintSetMx {
public:
    // class key unknown (no RTTI)
    struct Single {
        uint8_t data[0x1C];  // src: reasoned (the size the code uses)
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
void hkArrayBase<hclBendLinkConstraintSetMx::Single>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hclBendLinkConstraintSetMx::Single)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hclBendLinkConstraintSetMx_Single_clearAndDeallocate

// @f4 0x141df4c00  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hclBendLinkConstraintSetMx_Batch {
extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

struct Array {
    void* data;
    int32_t size;
    int32_t capAndFlags;

    // Resets element count to zero and deallocates owned array storage.
    // src: reasoned name
    void ClearAndDeallocate();
};

void Array::ClearAndDeallocate() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((Alloc*)hkContainerHeapAllocator_s_alloc)->Free(data, (cap & 0x3fffffff) * 0x1c0);
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    } else {
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    }
}
}   // namespace ns_hkArray_clearAndDeallocate_hclBendLinkConstraintSetMx_Batch

// @f4 0x141df4c70  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hclBendLinkConstraintSetMx_Single {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_clearAndDeallocate_hclBendLinkConstraintSetMx(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 28);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hclBendLinkConstraintSetMx_Single

// @f4 0x142b0ad20  Havok/cloth/cloth/classes/reflections/hclBendLinkConstraintSetMxReflection.cpp:65
extern unsigned char hclBendLinkConstraintSetMx_BatchClass_Members[];
extern unsigned char hclBendLinkConstraintSetMxBatchClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclBendLinkConstraintSetMxBatchClass()
{
    hkClass_ctor(hclBendLinkConstraintSetMxBatchClass, "hclBendLinkConstraintSetMxBatch", 0, 448, 0, 0, 0, 0, hclBendLinkConstraintSetMx_BatchClass_Members, 8, 0, 0, 0, 0);
}

// @f4 0x142b0ad80  Havok/cloth/cloth/classes/reflections/hclBendLinkConstraintSetMxReflection.cpp:166
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

void hkClass_ctor(hkClass* klass, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass** implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums, const hkClassMember* declaredMembers,
                   int numDeclaredMembers, const void* defaults, const hkCustomAttributes* attributes,
                   uint32_t flags, uint32_t version);

extern hkClass hclBendLinkConstraintSetMxClass;                // hclBendLinkConstraintSetMxClass
extern hkClass hclConstraintSetClass;                // its parent class
extern const hkClassMember hclBendLinkConstraintSetMxClass_Members[]; // its member table

// src: STRING "hclBendLinkConstraintSetMx" (static construction of its reflection class)
void InitHclBendLinkConstraintSetMxClass()
{
    hkClass_ctor(&hclBendLinkConstraintSetMxClass, "hclBendLinkConstraintSetMx", &hclConstraintSetClass, 0x40, 0, 0, 0, 0, hclBendLinkConstraintSetMxClass_Members, 2, 0,
                  0, 0, 0);
}

// @f4 0x142b0adf0  Havok/cloth/cloth/classes/reflections/hclBendLinkConstraintSetMxReflection.cpp:117
extern unsigned char hclBendLinkConstraintSetMx_SingleClass_Members[];
extern unsigned char hclBendLinkConstraintSetMxSingleClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclBendLinkConstraintSetMxSingleClass()
{
    hkClass_ctor(hclBendLinkConstraintSetMxSingleClass, "hclBendLinkConstraintSetMxSingle", 0, 28, 0, 0, 0, 0, hclBendLinkConstraintSetMx_SingleClass_Members, 8, 0, 0, 0, 0);
}

// @f4 0x142b0ae50  Havok/cloth/cloth/classes/reflections/hclBendLinkConstraintSetMxReflection.cpp:208
namespace ns_init_hclBendLinkConstraintSetMxTypeInfo {
// src: modding community (Havok hkTypeInfo)
struct LocalHkTypeInfo
{
    const char* typeName;       // 0x00
    const char* scopedName;     // 0x08
    void (*finishLoaded)();     // 0x10
    void (*cleanupLoaded)();    // 0x18
    const void* vtable;         // 0x20
    uint64_t    size;           // 0x28
};

extern LocalHkTypeInfo hclBendLinkConstraintSetMxTypeInfo;

const void* getVtablehclBendLinkConstraintSetMx(); // the class's vtable
void        finishLoadedObjecthclBendLinkConstraintSetMx(); // finishes a loaded object
void        cleanupLoadedObjecthclBendLinkConstraintSetMx(); // cleans up a loaded object

// Static initialiser: the type info of hclBendLinkConstraintSetMx.
void init_hclBendLinkConstraintSetMxTypeInfo()
{
    const void* vtable = getVtablehclBendLinkConstraintSetMx();
    hclBendLinkConstraintSetMxTypeInfo.typeName = "hclBendLinkConstraintSetMx";
    hclBendLinkConstraintSetMxTypeInfo.scopedName = "!hclBendLinkConstraintSetMx";
    hclBendLinkConstraintSetMxTypeInfo.finishLoaded = finishLoadedObjecthclBendLinkConstraintSetMx;
    hclBendLinkConstraintSetMxTypeInfo.cleanupLoaded = cleanupLoadedObjecthclBendLinkConstraintSetMx;
    hclBendLinkConstraintSetMxTypeInfo.vtable = vtable;
    hclBendLinkConstraintSetMxTypeInfo.size = 0x40;
}
}   // namespace ns_init_hclBendLinkConstraintSetMxTypeInfo
