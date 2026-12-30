// Functions of Havok/common/serialize/data/util/hkDataObjectUtil in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "havok_base.h"
#include "shared/HashSlot.h"
#include "shared/hkDataObject_Handle.h"
#include "shared/hkStringMapOperations.h"
#include "fields/Copier.h"
#include "types/hkClass.h"
#include "types/hkClassNameRegistry.h"
#include "types/hkPackfileData.h"

// @f4 0x1417db800  Havok/common/serialize/data/util/hkDataObjectUtil.cpp:480
namespace ns_hkDataObjectUtil_toResource {
extern void* hkSingleton_hkBuiltinTypeRegistry_s_instance;

void hkDataObjectUtil_toResourceWithRegistry(void* self, void* value, uint32_t index);

struct hkBuiltinTypeRegistry
{
    virtual void unk00();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void getTypeInfoRegistry();
    virtual void* getClassNameRegistry();
};

void hkDataObjectUtil_toResource(void* src, uint32_t destroyOnCopy)
{
    hkBuiltinTypeRegistry* provider = (hkBuiltinTypeRegistry*)hkSingleton_hkBuiltinTypeRegistry_s_instance;
    void* value = provider->getClassNameRegistry();
    return hkDataObjectUtil_toResourceWithRegistry(src, value, destroyOnCopy);
}
}   // namespace ns_hkDataObjectUtil_toResource

// @f4 0x1417dbac0  Havok/common/serialize/data/util/hkDataObjectUtil.cpp:469
namespace ns_hkDataObjectUtil_toObject {
typedef uint64_t (*Callback1R)(uint64_t);
extern int64_t * hkSingleton_hkBuiltinTypeRegistry_s_instance;
extern void hkDataObjectUtil_toObjectWithRegistry(uint64_t, uint64_t, uint64_t, uint64_t);

void hkDataObjectUtil_toObject(uint64_t src,uint32_t destroyOnCopy)
{
  int64_t *value1;
  uint64_t value2;
  uint64_t value3;

  value1 = hkSingleton_hkBuiltinTypeRegistry_s_instance;
  value2 = ((Callback1R)(*(uint64_t *)(*hkSingleton_hkBuiltinTypeRegistry_s_instance + 0x20)))((uint64_t)(hkSingleton_hkBuiltinTypeRegistry_s_instance));
  value3 = ((Callback1R)(*(uint64_t *)(*value1 + 0x28)))((uint64_t)(value1));
  hkDataObjectUtil_toObjectWithRegistry((uint64_t)(src), (uint64_t)(value3), (uint64_t)(value2), (uint64_t)(destroyOnCopy));
  return;
}
}   // namespace ns_hkDataObjectUtil_toObject

// @f4 0x1417dbc10  Havok/common/serialize/data/util/hkDataObjectUtil.cpp:562
namespace ns_hkDataObjectUtil_getBasicType {
class hkTypeManager
{
public:
	struct Type;

	Type* makePointer(Type* type);
	Type* addClass(const char* name);
	Type* makeTuple(Type* type, int size);

	uint8_t unk00[0x10];
	Type* m_homogeneousClass;  // 10
	Type* m_builtInTypes[8];   // 18
};


struct BasicTypeInfo
{
	uint8_t m_kind;       // 00
	uint8_t m_subType;    // 01
	uint8_t m_tupleSize;  // 02
	uint8_t pad03;        // 03
};

extern const BasicTypeInfo s_lut[];  // per hkClassMember::Type

class hkDataObjectUtil
{
public:
	static hkTypeManager::Type* getBasicType(hkTypeManager& typeManager, hkClassMember::Type type, const char* typeName);
};

// src: PC_PDB_2019 0x1417dbc10
hkTypeManager::Type* hkDataObjectUtil::getBasicType(hkTypeManager& typeManager, hkClassMember::Type type, const char* typeName)
{
	const BasicTypeInfo& info = s_lut[type];
	switch (info.m_kind) {
	case 1:
		return typeManager.m_builtInTypes[info.m_subType];
	case 4:
		{
			const unsigned subType = info.m_subType;
			const int tupleSize = info.m_tupleSize;
			return typeManager.makeTuple(typeManager.m_builtInTypes[subType], tupleSize);
		}
	case 5:
		if (typeName)
			return typeManager.makePointer(typeManager.addClass(typeName));
		return typeManager.makePointer(typeManager.m_homogeneousClass);
	case 6:
		return typeManager.addClass(typeName);
	case 7:
		return typeManager.makePointer(typeManager.m_homogeneousClass);
	default:
		return 0;
	}
}
}   // namespace ns_hkDataObjectUtil_getBasicType

// @f4 0x1417dbcd0  Havok/common/serialize/data/util/hkDataObjectUtil.cpp:681
namespace ns_hkDataObjectUtil_getTypeFromMemberType {
namespace hkClassMember
{
enum Type { TYPE_VOID };
}
class hkTypeManager
{
public:
    struct Type;
};
namespace hkDataObjectUtil
{
hkTypeManager::Type* getTypeFromMemberTypeClassName(hkTypeManager& typeManager, hkClassMember::Type mtype, hkClassMember::Type stype, const char* className, int count);
hkTypeManager::Type* getTypeFromMemberType(hkTypeManager& typeManager, hkClassMember::Type mtype, hkClassMember::Type stype, hkClass const* klass, int count);
}
// src: PC_PDB_2019 0x1417dbcd0
hkTypeManager::Type* hkDataObjectUtil::getTypeFromMemberType(hkTypeManager& typeManager, hkClassMember::Type mtype, hkClassMember::Type stype, hkClass const* klass, int count)
{
    hkTypeManager::Type* pType;
    if (klass)
        pType = getTypeFromMemberTypeClassName(typeManager, mtype, stype, klass->getName(), count);
    else
        pType = getTypeFromMemberTypeClassName(typeManager, mtype, stype, 0, count);
    return pType;
}
}   // namespace ns_hkDataObjectUtil_getTypeFromMemberType

// @f4 0x1417dbd20  Havok/common/serialize/data/util/hkDataObjectUtil.cpp:609
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkDataObjectUtil_getTypeFromMemberTypeClassName {
// src: Havok 2014 SDK Common/Serialize/Data/Util/hkDataObjectUtil.h (declaration), Common/Serialize/TypeManager/hkTypeManager.h:109-298; shape and layouts from PDB (PC_PDB_2019 1.10.155)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

// hkTypeManager.h:105-298
class hkTypeManager
{
public:
    enum SubType
    {
        SUB_TYPE_INVALID, SUB_TYPE_VOID, SUB_TYPE_BYTE, SUB_TYPE_REAL, SUB_TYPE_INT, SUB_TYPE_CSTRING,
        SUB_TYPE_CLASS, SUB_TYPE_POINTER, SUB_TYPE_ARRAY, SUB_TYPE_TUPLE, SUB_TYPE_COUNT_OF
    };
    struct Type;
    Type* addClass(const char* clsName);
    Type* getSubType(SubType type) const { return m_builtInTypes[type]; }   // hkTypeManager.h:250
    Type* makePointer(Type* type);
    Type* makeArray(Type* type);
    Type* makeTuple(Type* type, int tupleSize);
    unsigned char m_pad[0x18];
    Type* m_builtInTypes[SUB_TYPE_COUNT_OF];   // 0x18
};

namespace hkDataObjectUtil
{
    hkTypeManager::Type* getBasicType(hkTypeManager& typeManager, hkClassMember::Type type, const char* typeName);
    hkTypeManager::Type* getTypeFromMemberTypeClassName(hkTypeManager& typeManager, hkClassMember::Type mtype, hkClassMember::Type stype, const char* typeName, int count);
}

namespace
{
struct TypeInfo
{
    enum
    {
        TYPE_INVALID,
        TYPE_BASIC,
        TYPE_ARRAY,
        TYPE_ENUM,
        TYPE_TUPLE,
        TYPE_POINTER,
        TYPE_CLASS,
        TYPE_VARIANT,
    };
    unsigned char m_type;
    unsigned char m_subType;
    unsigned char m_tupleSize;
    unsigned char _pad0;
};
}

extern const TypeInfo s_lut[];   // the unit's file-static s_lut

hkTypeManager::Type* hkDataObjectUtil::getTypeFromMemberTypeClassName(hkTypeManager& typeManager, hkClassMember::Type mtype, hkClassMember::Type stype, const char* typeName, int count)
{
    const TypeInfo& info = s_lut[mtype];

    hkTypeManager::Type* type = 0;

    switch (info.m_type)
    {
        case TypeInfo::TYPE_ENUM:
        {
            type = getBasicType(typeManager, stype, 0);
            break;
        }
        case TypeInfo::TYPE_CLASS:
        {
            type = getBasicType(typeManager, mtype, typeName);
            break;
        }
        case TypeInfo::TYPE_POINTER:
        {
            type = typeManager.makePointer(getBasicType(typeManager, stype, typeName));
            break;
        }
        case TypeInfo::TYPE_ARRAY:
        {
            if (stype == hkClassMember::TYPE_STRUCT)
            {
                type = typeManager.addClass(typeName);
            }
            else
            {
                type = getBasicType(typeManager, stype, typeName);
            }

            if (count != 0)
            {
                type = typeManager.makeTuple(type, count);
            }

            return typeManager.makeArray(type);
        }
        case TypeInfo::TYPE_BASIC:
        {
            type = typeManager.getSubType(hkTypeManager::SubType(info.m_subType));
            break;
        }
        case TypeInfo::TYPE_TUPLE:
        {
            type = typeManager.makeTuple(typeManager.getSubType(hkTypeManager::SubType(info.m_subType)), info.m_tupleSize);
            break;
        }
        case TypeInfo::TYPE_VARIANT:
        {
            type = getBasicType(typeManager, mtype, typeName);
            break;
        }
    }

    if (count != 0)
    {
        type = typeManager.makeTuple(type, count);
    }
    return type;
}
}   // namespace ns_hkDataObjectUtil_getTypeFromMemberTypeClassName
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417dbe50  Havok/common/serialize/data/util/hkDataObjectUtil.cpp:693
namespace ns_hkDataObjectUtil_deepCopyWorld {
extern char hkContainerHeapAllocator_s_alloc;

void* hkDataWorldCloner_ctor(void* local);
void hkDataWorldCloner_clone(void* context, void* object);
void hkMapBase_clearAndDeallocate_hkDataObject_Handle_hkMapOperations(void* local, void* data);

void* hkDataObjectUtil_deepCopyWorld(void* object)
{
    uint8_t buffer[0x20];

    void* context = hkDataWorldCloner_ctor(&buffer[0x00]);
    hkDataWorldCloner_clone(context, object);

    hkMapBase_clearAndDeallocate_hkDataObject_Handle_hkMapOperations(&buffer[0x10], &hkContainerHeapAllocator_s_alloc);

    return object;
}
}   // namespace ns_hkDataObjectUtil_deepCopyWorld

// @f4 0x1417dc1c0  Havok/common/base/container/pointermap/hkMap.h:215
namespace ns_hkMap_ctor_hkDataObjectUtil {
extern char hkContainerHeapAllocator_s_alloc;

void hkMapBase_reserve_hkDataObject_Handle_hkMapOperations_hkDataObjectUtil(void* self, const char* name, uint32_t length);

struct State
{
    void* unk00;
    uint32_t unk08;
    uint32_t unk0C;
};

State* hkMap_ctor_hkDataObjectUtil(State* self, uint32_t nelem)
{
    self->unk0C = 0xffffffff;
    self->unk00 = 0;
    self->unk08 = 0;

    if (nelem != 0)
        hkMapBase_reserve_hkDataObject_Handle_hkMapOperations_hkDataObjectUtil(self, &hkContainerHeapAllocator_s_alloc, nelem);

    return self;
}
}   // namespace ns_hkMap_ctor_hkDataObjectUtil

// @f4 0x1417dc200  Havok/common/base/container/pointermap/hkMap.h:215
namespace ns_hkMap_ctor_hkDataObjectUtil_2 {
extern char hkContainerHeapAllocator_s_alloc;

void hkMapBase_reserve_hkDataObject_Handle_hkMapOperations_hkDataObjectUtil_2(void* self, const char* name, uint32_t length);

struct State
{
    void* unk00;
    uint32_t unk08;
    uint32_t unk0C;
};

State* hkMap_ctor_hkDataObjectUtil_2(State* self, uint32_t nelem)
{
    self->unk0C = 0xffffffff;
    self->unk00 = 0;
    self->unk08 = 0;

    if (nelem != 0)
        hkMapBase_reserve_hkDataObject_Handle_hkMapOperations_hkDataObjectUtil_2(self, &hkContainerHeapAllocator_s_alloc, nelem);

    return self;
}
}   // namespace ns_hkMap_ctor_hkDataObjectUtil_2

// @f4 0x1417dc240  Havok/common/base/container/pointermap/hkMap.h:220
void hkMapBase_ctor_hkDataObjectUtil(void*);

void* hkMap_ctor_hkDataObjectUtil_3(void* apArg1)
{
    hkMapBase_ctor_hkDataObjectUtil(apArg1);
    return apArg1;
}

// @f4 0x1417dc270  Havok/common/base/container/pointermap/hkMap.h:215
namespace ns_hkMap_ctor_Copier {
extern char hkContainerHeapAllocator_s_alloc;

void hkMapBase_reserve_Copier(void* self, const char* name, uint32_t length);

struct State
{
    void* unk00;
    uint32_t unk08;
    uint32_t unk0C;
};

State* hkMap_ctor_Copier(State* self, uint32_t nelem)
{
    self->unk0C = 0xffffffff;
    self->unk00 = 0;
    self->unk08 = 0;

    if (nelem != 0)
        hkMapBase_reserve_Copier(self, &hkContainerHeapAllocator_s_alloc, nelem);

    return self;
}
}   // namespace ns_hkMap_ctor_Copier

// @f4 0x1417dc2e0  Havok/common/base/container/pointermap/hkMap.cxx:33
namespace ns_hkMapBase_ctor_hkDataObjectUtil {
void hkMapBase_init_hkDataObjectUtil(void*);

void* hkMapBase_ctor_hkDataObjectUtil(void* apArg1)
{
    hkMapBase_init_hkDataObjectUtil(apArg1);
    return apArg1;
}
}   // namespace ns_hkMapBase_ctor_hkDataObjectUtil

// @f4 0x1417dc490  Havok/common/serialize/data/util/hkDataObjectToNative.h:59
namespace ns_hkDataObjectToNative_CopyInfoOut_ctor {
// src: PC_PDB_2019 0x1417dc490
// hkDataObjectToNative::CopyInfoOut::CopyInfoOut() (Havok hkDataObjectUtil.cpp): two empty temp-allocator arrays,
// with room reserved for 32 pointer fix-ups.

class hkMemoryAllocator;


// src: Havok (hkArrayUtil)
class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;   // hkContainerTempAllocator::s_alloc

// src: Havok (hkContainerTempAllocator)
struct hkContainerTempAllocator
{
    struct Allocator
    {
        hkMemoryAllocator& get(const void*) { return hkContainerTempAllocator_s_alloc; }
    };
};


// src: Havok (hkArray<T, Allocator>)
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef typename Allocator::Allocator AllocatorType;

    void reserve(int n)
    {
        const int capacity = this->getCapacity();
        if (capacity < n) {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(AllocatorType().get(this), this, newSize, sizeof(T));
        }
    }
};

class hkDataObjectToNative
{
public:
    // src: Havok (hkDataObjectToNative::PointerInfo), 32 bytes
    struct PointerInfo
    {
        void* addr;
        void* object;
        const char* className;
        bool isVariant;
    };

    // src: Havok (hkDataObjectToNative::Alloc)
    struct Alloc
    {
        void* addr;
        int size;
    };

    struct CopyInfoOut
    {
        CopyInfoOut();

        hkArray<PointerInfo, hkContainerTempAllocator> pointersOut;   // 00
        hkArray<Alloc, hkContainerTempAllocator> allocs;              // 10
    };
};

hkDataObjectToNative::CopyInfoOut::CopyInfoOut()
{
    pointersOut.reserve(32);
}
}   // namespace ns_hkDataObjectToNative_CopyInfoOut_ctor

// @f4 0x1417dc550  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkDataObjectToNative_Alloc_hkContainerTempAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1417dc550)


extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkDataObjectToNative_Alloc_hkContainerTempAllocator_dtor

// @f4 0x1417dc5b0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkDataObjectToNative_PointerInfo_hkContainerTempAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1417dc5b0)


extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkDataObjectToNative_PointerInfo_hkContainerTempAllocator_dtor

// @f4 0x1417dc610  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hkDataObject_Handle {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1417dc610)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[3];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_dtor_hkDataObject_Handle

// @f4 0x1417dc670  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkDataObject_Handle_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1417dc670)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkDataObject_Handle_hkContainerHeapAllocator_dtor

// @f4 0x1417dc770  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkPackfileData_dtor {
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
}   // namespace ns_hkRefPtr_hkPackfileData_dtor

// @f4 0x1417dc7d0
namespace ns_hkSerializeMultiMap_dtor_hkDataObject_Handle {
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern char hkContainerHeapAllocator_s_alloc;

void hkMapBase_clearAndDeallocate_int(void* object, hkMemoryAllocator* allocator);

struct Object {
    void* data;
    uint32_t unk08;
    int32_t count;
    uint8_t blockFree[16];
};

void hkSerializeMultiMap_dtor_hkDataObject_Handle(Object* buffer)
{
    hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc);
    hkMapBase_clearAndDeallocate_int(&buffer->blockFree, allocator);
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t masked = static_cast<uint32_t>(count) & 0x3fffffffu;
        uint32_t scaled = masked + (masked << 1);
        allocator->bufFree(buffer->data, scaled << 3);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkSerializeMultiMap_dtor_hkDataObject_Handle

// @f4 0x1417dc9c0
namespace ns_hkDataObjectToNative_CopyInfoOut_dtor {
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern "C" {
    extern void* hkContainerTempAllocator_s_alloc;
}

struct CountCell {
    int32_t value;
};

struct TailPart {
    void* data;
    uint32_t unk;
    int32_t count;
};

struct HeadPart {
    void* data;
    uint32_t unk;
    int32_t count;
};

struct CopyInfoOut {
    HeadPart head;
    TailPart tail;
};

void hkDataObjectToNative_CopyInfoOut_dtor(CopyInfoOut* buffer)
{
    TailPart* tail = &buffer->tail;
    int32_t count2 = tail->count;
    tail->unk = 0;
    if (count2 >= 0)
    {
        uint32_t bytes2 = static_cast<uint32_t>(count2 & 0x3fffffff) * 16;
        hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc);
        allocator->bufFree(tail->data, bytes2);
    }
    tail->data = 0;
    tail->count = static_cast<int32_t>(0x80000000u);

    HeadPart* head = &buffer->head;
    int32_t count1 = head->count;
    head->unk = 0;
    if (count1 >= 0)
    {
        uint32_t bytes1 = static_cast<uint32_t>(count1 & 0x3fffffff) * 32;
        hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc);
        allocator->bufFree(head->data, bytes1);
    }
    CountCell* countCell = reinterpret_cast<CountCell*>(&head->count);
    countCell->value = static_cast<int32_t>(0x80000000u);
    head->data = 0;
}
}   // namespace ns_hkDataObjectToNative_CopyInfoOut_dtor

// @f4 0x1417dca60  Havok/common/base/container/pointermap/hkMap.h:208
namespace ns_hkMap_operator_new_hkDataObject_Handle_hkMapOperations {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;




void* hkMap_operator_new_hkDataObject_Handle_hkMapOperations()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace ns_hkMap_operator_new_hkDataObject_Handle_hkMapOperations

// @f4 0x1417dcaa0  Havok/common/base/container/pointermap/hkMap.h:57
namespace ns_hkMapBase_operator_new_hkDataObject_Handle_hkMapOperations {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;




void* hkMapBase_operator_new_hkDataObject_Handle_hkMapOperations()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace ns_hkMapBase_operator_new_hkDataObject_Handle_hkMapOperations

// @f4 0x1417dcae0  Havok/common/serialize/resource/hkObjectResource.h:20
namespace ns_hkObjectResource_operator_new {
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

void hkObjectResource_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkObjectResource_operator_new

// @f4 0x1417dcb10  Havok/common/serialize/packfile/hkPackfileData.h:21
namespace ns_hkPackfileData_operator_new {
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

void hkPackfileData_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkPackfileData_operator_new

// @f4 0x1417dcb50  Havok/common/base/container/pointermap/hkMap.h:208
namespace ns_hkMap_operator_delete_hkDataObject_Handle_hkMapOperations {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);



extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;



class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkMap_operator_delete_hkDataObject_Handle_hkMapOperations(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkMap_operator_delete_hkDataObject_Handle_hkMapOperations

// @f4 0x1417dcba0  Havok/common/base/container/pointermap/hkMap.h:57
namespace ns_hkMapBase_operator_delete_hkDataObject_Handle_hkMapOperations {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);



extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;



class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkMapBase_operator_delete_hkDataObject_Handle_hkMapOperations(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkMapBase_operator_delete_hkDataObject_Handle_hkMapOperations

// @f4 0x1417dcbe0  Havok/common/base/types/hkrefptr.inl:109
namespace ns_hkRefPtr_hkPackfileData_operator_assign {

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x1417dcbe0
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
}   // namespace ns_hkRefPtr_hkPackfileData_operator_assign

// @f4 0x1417dcce0  Havok/common/serialize/data/hkDataObject.inl:154
namespace ns_hkDataObject_operator_index_hkDataObjectUtil {
struct Object;
struct hkDataObjectImpl;

struct Object
{
    hkDataObjectImpl* m0; // +0x0
};

struct hkDataObjectImpl
{
    virtual void vf0();
    virtual void getHandle();
    virtual void getClass();
    virtual void accessByName(void*);
};


void* hkDataObject_operator_index_hkDataObjectUtil(Object* apArg1, void* apArg2)
{
    apArg1->m0->accessByName(apArg2);
    return apArg2;
}
}   // namespace ns_hkDataObject_operator_index_hkDataObjectUtil

// @f4 0x1417dcd70  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkDataObjectToNative_Alloc_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1417dcd70)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hkDataObjectToNative_Alloc_clearAndDeallocate

// @f4 0x1417dcdd0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkDataObjectToNative_PointerInfo_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1417dcdd0)


struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hkDataObjectToNative_PointerInfo_clearAndDeallocate

// @f4 0x1417dce30  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_hkDataObject_Handle {
// src: PC_PDB_2019 0x1417dce30

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void v2();
    virtual void bufAlloc();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target(hkArrayBase* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 24u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkDataObject_Handle

// @f4 0x1417dce80  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkDataObject_Handle_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1417dce80)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hkDataObject_Handle_clearAndDeallocate

// @f4 0x1417dcee0  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_expandOne_hkDataObject_Handle {
struct PointerArray;

struct Object
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};

struct Table
{
    Object* entries;
    int32_t size;
    uint32_t capacityBits;
};
void hkArrayUtil_reserveMore(void*,PointerArray*,uint32_t);

Object* hkArrayBase_expandOne_hkDataObject_Handle(Table* table, void* alloc)
{
    if (table->size == (int32_t)(table->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, (PointerArray*)table, 0x18);

    Object* slot = &table->entries[table->size];
    if (slot != 0)
        slot->unk10 = 0xffffffff;

    return &table->entries[table->size++];
}
}   // namespace ns_hkArrayBase_expandOne_hkDataObject_Handle

// @f4 0x1417dcf40  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkPackfileData_Chunk_pushBack {
// addr: 0x1417dcf40
// src: reasoned name -- Havok array push-back for a 16-byte element type


// Grows the array storage when it is full.
void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);

struct Chunk
{
    uint64_t first;
    uint64_t second;
};

struct hkArray
{
    Chunk* data;
    int32_t size;
    uint32_t capacityAndFlags;
};

void hkArrayBase_hkPackfileData_Chunk_pushBack(hkArray* array, hkMemoryAllocator& alloc, const Chunk* t)
{
    if (array->size == (int32_t)(array->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, array, sizeof(Chunk));

    Chunk* slot = array->data + array->size;
    if (slot != 0)
        *slot = *t;

    array->size++;
}
}   // namespace ns_hkArrayBase_hkPackfileData_Chunk_pushBack

// @f4 0x1417dcfa0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkDataObject_Handle_pushBack {
struct PointerArray;


struct TwoQwordEntryArray
{
    hkDataObject_Handle* data;
    int32_t size;
    uint32_t capacityBits;
};
void hkArrayUtil_reserveMore(void*,PointerArray*,uint32_t);

void hkArrayBase_hkDataObject_Handle_pushBack(TwoQwordEntryArray* array, void* alloc, const hkDataObject_Handle* t)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, (PointerArray*)array, 0x10);

    hkDataObject_Handle* slot = array->data + array->size;
    if (slot != 0)
        *slot = *t;

    array->size++;
}
}   // namespace ns_hkArrayBase_hkDataObject_Handle_pushBack

// @f4 0x1417dd000  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkDataObjectToNative_PointerInfo_reserve {
struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArrayBase_hkDataObjectToNative_PointerInfo_reserve(HashTable* table, HashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve(slot, alloc, table, n, 0x20);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkDataObjectToNative_PointerInfo_reserve

// @f4 0x1417dd050  Havok/common/serialize/data/util/hkDataObjectUtil.cpp:329
namespace ns_Copier_abortDeepCopy {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x27];
    unsigned char m38; // +0x38
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void hkMapBase_clear_Copier(void*);
void hkSerializeMultiMap_clear_hkDataObject_Handle(void*, void*);

void* Copier_abortDeepCopy(Object* apArg1, Object2* apArg2)
{
    hkSerializeMultiMap_clear_hkDataObject_Handle(&apArg1->m10, apArg2);
    apArg1->m8 = 0;
    hkMapBase_clear_Copier(&apArg1->m38);
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace ns_Copier_abortDeepCopy

// @f4 0x1417dd0a0  Havok/common/serialize/packfile/hkPackfileData.h:69
namespace ns_hkPackfileData_addAllocation {
struct PointerArray {
    uint64_t* data;
    uint32_t count;
    uint32_t capacityBits;
};

struct hkPackfileData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_topLevelObject;
    uint64_t m_name;
    uint64_t m_trackedObjects_m_map_m_elem;
    uint64_t unk28;
    uint64_t m_trackedTypes_m_map_m_elem;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t m_packfileClassRegistry;
    uint64_t unk50;
    PointerArray m_memory;
    void addAllocation(uint64_t value);
};

extern char hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, PointerArray* array, uint32_t allocatorTag);

void hkPackfileData::addAllocation(uint64_t p)
{
    PointerArray* array = &m_memory;

    if (array->count == (array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 8);

    array->data[(int64_t)(int32_t)array->count] = p;
    array->count++;
}
}   // namespace ns_hkPackfileData_addAllocation

// @f4 0x1417dd0f0  Havok/common/serialize/packfile/hkPackfileData.h:75
namespace ns_hkPackfileData_addChunk {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    void clear() { m_size = 0; }
    void _pushBack(hkMemoryAllocator& alloc, const T& t) {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        ::new ((m_data + m_size)) T(t);
        m_size++;
    }
    void pushBack(const T& t) {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator::get(), this, sizeof(T));
        m_data[m_size++] = t;
    }
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkPackfileData {
public:
    struct Chunk {
        Chunk(void* p, int n, HK_MEMORY_CLASS c) : pointer(p), numBytes(n), memClass(c) {}
        void* pointer;
        int numBytes;
        HK_MEMORY_CLASS memClass;
    };
    void addChunk(void* p, int n, HK_MEMORY_CLASS c);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_topLevelObject;
    uint64_t m_name;
    uint64_t m_trackedObjects_m_map_m_elem;
    uint64_t unk28;
    uint64_t m_trackedTypes_m_map_m_elem;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t m_packfileClassRegistry_m_pntr;
    uint64_t unk50;
    uint64_t m_memory_m_data;
    uint64_t unk60;
    hkArray<Chunk, hkContainerHeapAllocator> m_memory;   // 68
};

// src: PC_PDB_2019 0x1417dd0f0
void hkPackfileData::addChunk(void* p, int n, HK_MEMORY_CLASS c) {
    m_memory._pushBack(hkContainerHeapAllocator::get(), Chunk(p, n, c));
}
}   // namespace ns_hkPackfileData_addChunk

// @f4 0x1417dd160  Havok/common/serialize/data/hkDataObject.inl:215
namespace ns_hkDataObject_Value_asArray {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);

int64_t * hkDataObject_Value_asArray(uint64_t *argument1,int64_t *argument2)
{
  int64_t value1;

  value1 = ((Callback2R)(*(uint64_t *)(*(int64_t *)*argument1 + 0x50)))((uint64_t)((int64_t *)*argument1), (uint64_t)(argument1[1]));
  *argument2 = value1;
  if (value1 != 0) {
    *(short *)(value1 + 8) = *(short *)(value1 + 8) + 1;
    *(int *)(value1 + 0xc) = *(int *)(value1 + 0xc) + 1;
  }
  return argument2;
}
}   // namespace ns_hkDataObject_Value_asArray

// @f4 0x1417dd200  Havok/common/base/container/pointermap/hkMap.cxx:56
void hkMapBase_clear_int(int64_t *self)
{
  int value1;
  int64_t index;
  int64_t value3;

  value1 = *(int *)((int64_t)self + 0xc) + 1;
  value3 = (int64_t)value1;
  if (0 < value1) {
    index = 0;
    do {
      *(uint64_t *)(index + *self) = 0xffffffffffffffff;
      value3 = value3 + -1;
      index = index + 0x18;
    } while (value3 != 0);
  }
  *(uint32_t *)(self + 1) = *(uint32_t *)(self + 1) & 0x80000000;
  return;
}

// @f4 0x1417dd230  Havok/common/base/container/pointermap/hkMap.cxx:56
namespace ns_hkMapBase_clear_hkDataObject_Handle_hkMapOperations {
void hkMapBase_clear_hkDataObject_Handle_hkMapOperations(int64_t *self)
{
  int value1;
  int64_t index;
  int64_t value3;

  value1 = *(int *)((int64_t)self + 0xc) + 1;
  value3 = (int64_t)value1;
  if (0 < value1) {
    index = 0;
    do {
      *(uint64_t *)(index + *self) = 0xffffffffffffffff;
      value3 = value3 + -1;
      index = index + 0x20;
    } while (value3 != 0);
  }
  *(uint32_t *)(self + 1) = *(uint32_t *)(self + 1) & 0x80000000;
  return;
}
}   // namespace ns_hkMapBase_clear_hkDataObject_Handle_hkMapOperations

// @f4 0x1417dd260  Havok/common/base/container/pointermap/hkMap.cxx:56
void hkMapBase_clear_Copier(int64_t *self)
{
  int value1;
  int64_t index;
  int64_t value3;

  value1 = *(int *)((int64_t)self + 0xc) + 1;
  value3 = (int64_t)value1;
  if (0 < value1) {
    index = 0;
    do {
      *(uint64_t *)(index + *self) = 0xffffffffffffffff;
      value3 = value3 + -1;
      index = index + 0x28;
    } while (value3 != 0);
  }
  *(uint32_t *)(self + 1) = *(uint32_t *)(self + 1) & 0x80000000;
  return;
}

// @f4 0x1417dd290  Havok/common/serialize/util/hkserializemultimap.inl:68
namespace ns_hkSerializeMultiMap_clear_hkDataObject_Handle {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    unsigned int m20; // +0x20
};

void hkMapBase_clear_int(void*);

void hkSerializeMultiMap_clear_hkDataObject_Handle(Object* apArg1)
{
    apArg1->m8 = 0;
    hkMapBase_clear_int(&apArg1->m10);
    apArg1->m20 = 0xffffffff;
}
}   // namespace ns_hkSerializeMultiMap_clear_hkDataObject_Handle

// @f4 0x1417dd2c0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_Alloc {
// src: PC_PDB_2019 0x140060630 (twin 0x1417dd2c0)


extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_Alloc

// @f4 0x1417dd320  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_PointerInfo {
// src: PC_PDB_2019 0x140060630 (twin 0x1417dd320)


extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_PointerInfo

// @f4 0x1417dd380  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkDataObject_Handle {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1417dd380)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[3];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hkDataObject_Handle

// @f4 0x1417dd3e0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkDataObject_Handle_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x1417dd3e0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkDataObject_Handle_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1417dd440  Havok/common/base/container/pointermap/hkMap.cxx:67
namespace ns_hkMapBase_clearAndDeallocate_int {
// src: Havok 2014.1.0 SDK, Common/Base/Container/PointerMap/hkMap.h and hkMap.cxx,
// Common/Base/Memory/Allocator/hkMemoryAllocator.h, Common/Serialize/Data/hkDataObjectDeclarations.h



template <typename KEY, typename VAL, typename OPS>
class hkMapBase
{
public:
    // src: PC_PDB_2019 0x1417dd440
    void clearAndDeallocate(hkMemoryAllocator& alloc);

protected:
    enum
    {
        DONT_DEALLOCATE_FLAG = int(0x80000000)
    };

    struct Pair
    {
        KEY key;
        VAL val;
    };

    Pair* m_elem;
    int m_numElems;
    int m_hashMod;
};

// hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle> >::clear (src: PDB 1.10.155)
void hkMapBase_clear_int(hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle> >* map);

// src: PC_PDB_2019 0x1417dd440 (function name)
template <typename KEY, typename VAL, typename OPS>
void hkMapBase<KEY, VAL, OPS>::clearAndDeallocate(hkMemoryAllocator& alloc)
{
    hkMapBase_clear_int(this);
    if ((m_numElems & DONT_DEALLOCATE_FLAG) == 0)
    {
        alloc.blockFree(m_elem, sizeof(Pair) * (m_hashMod + 1));
    }
    m_elem = 0;
    m_numElems = 0;
    m_hashMod = -1;
}

template void hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle> >::clearAndDeallocate(
    hkMemoryAllocator& alloc);
}   // namespace ns_hkMapBase_clearAndDeallocate_int

// @f4 0x1417dd4a0  Havok/common/base/container/pointermap/hkMap.cxx:67
namespace ns_hkMapBase_clearAndDeallocate_hkDataObject_Handle_hkMapOperations {
struct hkMemoryAllocator {
    virtual void unk00();
    virtual void blockAlloc();
    virtual void Append(void* data, uint32_t size);
};

struct Buffer {
    void* data;
    uint32_t flags;
    int count;
};

void hkMapBase_clear_hkDataObject_Handle_hkMapOperations(Buffer* buffer);

void hkMapBase_clearAndDeallocate_hkDataObject_Handle_hkMapOperations(Buffer* buffer, hkMemoryAllocator* alloc)
{
    hkMapBase_clear_hkDataObject_Handle_hkMapOperations(buffer);

    if ((buffer->flags & 0x80000000) == 0) {
        uint32_t elementCount = (uint32_t)buffer->count;
        ++elementCount;
        alloc->Append(buffer->data, elementCount << 5);
    }

    buffer->count = -1;
    buffer->data = 0;
    buffer->flags = 0;
}
}   // namespace ns_hkMapBase_clearAndDeallocate_hkDataObject_Handle_hkMapOperations

// @f4 0x1417dd4f0  Havok/common/base/container/pointermap/hkMap.cxx:67
namespace ns_hkMapBase_clearAndDeallocate_Copier {
struct BuilderState
{
    void* buffer;
    uint32_t flags;
    int32_t count;
};

struct hkMemoryAllocator
{
    virtual void unk00() = 0;
    virtual void blockAlloc() = 0;
    virtual void blockFree(void* buffer, uint32_t bytes) = 0;
};

void hkMapBase_clear_Copier(BuilderState* state, hkMemoryAllocator* sink);

void hkMapBase_clearAndDeallocate_Copier(BuilderState* state, hkMemoryAllocator* alloc)
{
    hkMapBase_clear_Copier(state, alloc);

    if (!(state->flags & 0x80000000))
    {
        uint32_t bytes = ((uint32_t)state->count + 1) * 40u;
        alloc->blockFree(state->buffer, bytes);
    }

    state->count = -1;
    state->buffer = 0;
    state->flags = 0;
}
}   // namespace ns_hkMapBase_clearAndDeallocate_Copier

// @f4 0x1417dd8e0  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_expandOne_hkDataObject_Handle {
struct PointerArray;

struct Object {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};

struct EntryArray {
    Object* items;
    int32_t size;
    uint32_t sizeAndFlags;
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,PointerArray*,uint32_t);

Object* hkArray_expandOne_hkDataObject_Handle(EntryArray* array)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (PointerArray*)array, 0x18);

    Object* slot = &array->items[array->size];
    if (slot != 0)
        slot->unk10 = 0xffffffff;

    Object* result = &array->items[array->size];
    ++array->size;
    return result;
}
}   // namespace ns_hkArray_expandOne_hkDataObject_Handle

// @f4 0x1417dd950  Havok/common/base/container/pointermap/hkMap.cxx:149
namespace ns_hkMapBase_findKey_int {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;


template<>
struct hkMapOperations<hkDataObject_Handle>
{
    static hkUint32 hash(const hkDataObject_Handle& key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key.p0) >> 4) * 2654435761U & mod;
    }

    static void invalidate(hkDataObject_Handle& key)
    {
        key.p0 = reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 isValid(const hkDataObject_Handle& key)
    {
        return key.p0 != reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 equal(const hkDataObject_Handle& key0, const hkDataObject_Handle& key1)
    {
        return key0.p0 == key1.p0 && key0.p1 == key1.p1;
    }
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    // The slot holding key, or the end iterator (m_hashMod + 1).
    // src: PC_PDB_2019 0x1417dd950
    Iterator findKey(KEY key) const
    {
        if (m_hashMod > 0)
        {
            for (hkUint32 i = OPS::hash(key, m_hashMod); OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod)
            {
                if (OPS::equal(m_elem[i].key, key))
                {
                    return reinterpret_cast<Iterator>(hkUlong(i));
                }
            }
        }
        return reinterpret_cast<Iterator>(hkUlong(m_hashMod + 1));
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template Dummy* hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle> >::findKey(hkDataObject_Handle key) const;
}   // namespace ns_hkMapBase_findKey_int

// @f4 0x1417dd9b0  Havok/common/base/container/pointermap/hkMap.cxx:149
namespace ns_hkMapBase_findKey_hkDataObject_Handle_hkMapOperations {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

template<typename KEY>
struct hkMapOperations;

template<>
struct hkMapOperations<hkDataObject_Handle>
{
    static hkUint32 hash(const hkDataObject_Handle& key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key.p0) >> 4) * 2654435761U & mod;
    }

    static void invalidate(hkDataObject_Handle& key)
    {
        key.p0 = reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 isValid(const hkDataObject_Handle& key)
    {
        return key.p0 != reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 equal(const hkDataObject_Handle& key0, const hkDataObject_Handle& key1)
    {
        return key0.p0 == key1.p0 && key0.p1 == key1.p1;
    }
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    // The slot holding key, or the end iterator (m_hashMod + 1).
    // src: PC_PDB_2019 0x1417dd9b0
    Iterator findKey(KEY key) const
    {
        if (m_hashMod > 0)
        {
            for (hkUint32 i = OPS::hash(key, m_hashMod); OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod)
            {
                if (OPS::equal(m_elem[i].key, key))
                {
                    return reinterpret_cast<Iterator>(hkUlong(i));
                }
            }
        }
        return reinterpret_cast<Iterator>(hkUlong(m_hashMod + 1));
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template Dummy* hkMapBase<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle> >::findKey(hkDataObject_Handle key) const;
}   // namespace ns_hkMapBase_findKey_hkDataObject_Handle_hkMapOperations

// @f4 0x1417dda10  Havok/common/base/container/pointermap/hkMap.cxx:149
namespace ns_hkMapBase_findKey_Copier {
struct Slot {
    uint64_t key0;
    uint64_t key1;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct HashTable {
    Slot* slots;
    uint32_t unk08;
    int32_t mask;
};

struct Key {
    uint64_t key0;
    uint64_t key1;
};

int64_t hkMapBase_findKey_Copier(HashTable* table, const Key* key)
{
    int32_t mask = table->mask;
    if (mask > 0) {
        uint64_t first = key->key0;
        Slot* slots = table->slots;
        uint32_t index = (uint32_t)(first >> 4) * 0x9E3779B1u & (uint32_t)mask;
        while (slots[index].key0 != (uint64_t)-1) {
            Slot* slot = &slots[index];
            if (slot->key0 == first && slot->key1 == key->key1)
                return index;
            index = (index + 1) & (uint32_t)mask;
        }
    }
    return mask + 1;
}
}   // namespace ns_hkMapBase_findKey_Copier

// @f4 0x1417dda70  Havok/common/base/container/pointermap/hkMap.h:248
namespace ns_hkMap_findOrInsertKey_hkDataObject_Handle_hkMapOperations {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)


class Dummy;


template <typename Key, typename Value, typename Operations>
class hkMapBase
{
public:
    Dummy* findOrInsertKey(hkMemoryAllocator& allocator, hkDataObject_Handle key, hkDataObject_Handle def);
};

template <typename Key, typename Value, typename Operations, typename Allocator>
class hkMap : public hkMapBase<Key, Value, Operations>
{
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

Dummy* hkMap_findOrInsertKey_hkDataObject_Handle_hkMapOperations(hkMap<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>* const object, hkDataObject_Handle key, hkDataObject_Handle def)
{
    hkDataObject_Handle keyCopy = key;
    hkDataObject_Handle defCopy = def;
    return object->hkMapBase<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle> >::findOrInsertKey((hkMemoryAllocator&)hkContainerHeapAllocator_s_alloc, keyCopy, defCopy);
}
}   // namespace ns_hkMap_findOrInsertKey_hkDataObject_Handle_hkMapOperations

// @f4 0x1417ddaa0  Havok/common/base/container/pointermap/hkMap.cxx:167
namespace ns_hkMapBase_findOrInsertKey_hkDataObject_Handle_hkMapOperations {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

namespace hkMath
{
    template<typename T>
    inline T max2(T x, T y)
    {
        return (x > y) ? x : y;
    }
}

template<typename KEY>
struct hkMapOperations;

template<>
struct hkMapOperations<hkDataObject_Handle>
{
    static hkUint32 hash(const hkDataObject_Handle& key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key.p0) >> 4) * 2654435761U & mod;
    }

    static void invalidate(hkDataObject_Handle& key)
    {
        key.p0 = reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 isValid(const hkDataObject_Handle& key)
    {
        return key.p0 != reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 equal(const hkDataObject_Handle& key0, const hkDataObject_Handle& key1)
    {
        return key0.p0 == key1.p0 && key0.p1 == key1.p1;
    }
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        DONT_DEALLOCATE_FLAG = 0x80000000,
        s_minimumCapacity = 8
    };

    enum
    {
        NUM_ELEMS_MASK = 0x7FFFFFFF
    };

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int newcap);

public:
    // The slot of key, inserting it with value def when absent.
    // src: PC_PDB_2019 0x1417ddaa0
    Iterator findOrInsertKey(hkMemoryAllocator& alloc, KEY key, VAL def)
    {
        {
            int numElems = m_numElems & static_cast<int>(NUM_ELEMS_MASK);
            if ((numElems + numElems) > m_hashMod)
            {
                resizeTable(alloc, m_hashMod + m_hashMod + 2);
            }
        }

        hkUint32 i;
        for (i = OPS::hash(key, m_hashMod); true; i = (i + 1) & m_hashMod)
        {
            if (OPS::equal(m_elem[i].key, key))
            {
                return reinterpret_cast<Iterator>(hkUlong(i));
            }
            if (!OPS::isValid(m_elem[i].key))
            {
                break;
            }
        }

        m_elem[i].key = key;
        m_elem[i].val = def;
        m_numElems++;
        return reinterpret_cast<Iterator>(hkUlong(i));
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template Dummy* hkMapBase<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle> >::findOrInsertKey(hkMemoryAllocator& alloc, hkDataObject_Handle key, hkDataObject_Handle def);
}   // namespace ns_hkMapBase_findOrInsertKey_hkDataObject_Handle_hkMapOperations

// @f4 0x1417dde40  Havok/common/base/container/pointermap/hkMap.cxx:200
namespace ns_hkMapBase_get_hkDataObject_Handle_hkMapOperations {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

namespace hkMath
{
    template<typename T>
    inline T max2(T x, T y)
    {
        return (x > y) ? x : y;
    }
}

template<typename KEY>
struct hkMapOperations;

template<>
struct hkMapOperations<hkDataObject_Handle>
{
    static hkUint32 hash(const hkDataObject_Handle& key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key.p0) >> 4) * 2654435761U & mod;
    }

    static void invalidate(hkDataObject_Handle& key)
    {
        key.p0 = reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 isValid(const hkDataObject_Handle& key)
    {
        return key.p0 != reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 equal(const hkDataObject_Handle& key0, const hkDataObject_Handle& key1)
    {
        return key0.p0 == key1.p0 && key0.p1 == key1.p1;
    }
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        DONT_DEALLOCATE_FLAG = 0x80000000,
        s_minimumCapacity = 8
    };

    enum
    {
        NUM_ELEMS_MASK = 0x7FFFFFFF
    };

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int newcap);

public:
    Iterator findKey(KEY key) const;

    bool isValid(Iterator it) const { return static_cast<int>(reinterpret_cast<hkUlong>(it)) <= m_hashMod; }

    VAL getValue(Iterator it) const { return m_elem[static_cast<int>(reinterpret_cast<hkUlong>(it))].val; }

    // Looks key up; on success stores its value in out.
    // src: PC_PDB_2019 0x1417dde40
    hkResult get(KEY key, VAL* out) const
    {
        Iterator it = findKey(key);
        if (isValid(it))
        {
            *out = getValue(it);
            return HK_SUCCESS;
        }
        return HK_FAILURE;
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template hkResult hkMapBase<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle> >::get(hkDataObject_Handle key, hkDataObject_Handle* out) const;
}   // namespace ns_hkMapBase_get_hkDataObject_Handle_hkMapOperations

// @f4 0x1417ddf20  Havok/common/serialize/util/hkserializemultimap.inl:27
namespace ns_hkSerializeMultiMap_getFirstIndex_hkDataObject_Handle {
// src: PC_PDB_2019 0x1417ddf20

class hkMap
{
public:
    void* m_table[2]; // 0x00
};

class hkSerializeMultiMap
{
public:
    void* m_valueChain[2]; // 0x00
    hkMap m_indexMap;      // 0x10
};

extern "C" int hkMapBase_getWithDefault_hkDataObject_Handle(const void*, hkDataObject_Handle, int);

extern "C" int hkSerializeMultiMap_getFirstIndex_hkDataObject_Handle(const hkSerializeMultiMap* self, hkDataObject_Handle k)
{
    return hkMapBase_getWithDefault_hkDataObject_Handle(&self->m_indexMap, k, -1);
}
}   // namespace ns_hkSerializeMultiMap_getFirstIndex_hkDataObject_Handle

// @f4 0x1417ddf50  Havok/common/serialize/util/hkserializemultimap.inl:10
namespace ns_hkSerializeMultiMap_getFreeIndex_hkDataObject_Handle {
class hkMemoryAllocator;

// The container heap allocator object.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkArrayUtil {
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elemSize);
};

struct hkDataObject_Handle {
    void* p0;
};

namespace Copier {
    struct PointerPatch {
        void* p0;
    };
}




template <class T>
class hkContainerArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
};

template <class K, class V, class Map>
class hkSerializeMultiMap {
public:
    struct Value {
        K key;
        V value;
        int next;

        Value() : next(-1) {}
    };

protected:
    int getFreeIndex();

public:
    hkContainerArray<Value> m_valueChain;
    Map m_indexMap;
    int m_freeChainStart;
};

// Takes a value slot from the free chain, or appends a new empty one.
// src: PC_PDB_2019 0x1417ddf50
template <>
int hkSerializeMultiMap<hkDataObject_Handle, Copier::PointerPatch, hkMap<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator> >::getFreeIndex()
{
    int index = m_freeChainStart;
    if (index != -1) {
        m_freeChainStart = m_valueChain.m_data[index].next;
        return index;
    }
    index = m_valueChain.m_size;
    if (index == m_valueChain.getCapacity())
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, &m_valueChain, sizeof(Value));
    new (m_valueChain.m_data + m_valueChain.m_size) Value();
    m_valueChain.m_size++;
    return index;
}
}   // namespace ns_hkSerializeMultiMap_getFreeIndex_hkDataObject_Handle

// @f4 0x1417de200  Havok/common/base/container/pointermap/hkMap.cxx:212
namespace ns_hkMapBase_getWithDefault_int {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

template<typename KEY>
struct hkMapOperations;

template<>
struct hkMapOperations<hkDataObject_Handle>
{
    static hkUint32 hash(const hkDataObject_Handle& key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key.p0) >> 4) * 2654435761U & mod;
    }

    static hkBool32 isValid(const hkDataObject_Handle& key)
    {
        return key.p0 != reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 equal(const hkDataObject_Handle& key0, const hkDataObject_Handle& key1)
    {
        return key0.p0 == key1.p0 && key0.p1 == key1.p1;
    }
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    // The value stored for key, or def when key is absent.
    // src: PC_PDB_2019 0x1417de200
    VAL getWithDefault(KEY key, VAL def) const
    {
        if (m_hashMod > 0)
        {
            for (hkUint32 i = OPS::hash(key, m_hashMod); OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod)
            {
                if (OPS::equal(m_elem[i].key, key))
                {
                    return m_elem[i].val;
                }
            }
        }
        return def;
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template int hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle> >::getWithDefault(
    hkDataObject_Handle key, int def) const;
}   // namespace ns_hkMapBase_getWithDefault_int

// @f4 0x1417de290  Havok/common/base/container/pointermap/hkMap.cxx:212
namespace ns_hkMapBase_getWithDefault_hkDataObject_Handle_hkMapOperations {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

template<typename KEY>
struct hkMapOperations;

template<>
struct hkMapOperations<hkDataObject_Handle>
{
    static hkUint32 hash(const hkDataObject_Handle& key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key.p0) >> 4) * 2654435761U & mod;
    }

    static hkBool32 isValid(const hkDataObject_Handle& key)
    {
        return key.p0 != reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 equal(const hkDataObject_Handle& key0, const hkDataObject_Handle& key1)
    {
        return key0.p0 == key1.p0 && key0.p1 == key1.p1;
    }
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    // The value stored for key, or def when key is absent.
    // src: PC_PDB_2019 0x1417de290
    VAL getWithDefault(KEY key, VAL def) const
    {
        if (m_hashMod > 0)
        {
            for (hkUint32 i = OPS::hash(key, m_hashMod); OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod)
            {
                if (OPS::equal(m_elem[i].key, key))
                {
                    return m_elem[i].val;
                }
            }
        }
        return def;
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template hkDataObject_Handle hkMapBase<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle> >::getWithDefault(
    hkDataObject_Handle key, hkDataObject_Handle def) const;
}   // namespace ns_hkMapBase_getWithDefault_hkDataObject_Handle_hkMapOperations

// @f4 0x1417de350  Havok/common/base/container/pointermap/hkMap.h:125
struct QueryContext
{
    uint64_t unk00;
    uint32_t unk08;
    int32_t limit;
};

extern "C" int hkMapBase_findKey_hkDataObject_Handle_hkMapOperations(QueryContext* context, void* data);

bool* hkMapBase_hasKey_hkDataObject_Handle(QueryContext* context, bool* output, const void* data)
{
    __m128 scratch = _mm_loadu_ps((const float*)data);
    int value = hkMapBase_findKey_hkDataObject_Handle_hkMapOperations(context, &scratch);
    *output = value <= context->limit;
    return output;
}

// @f4 0x1417de3f0  Havok/common/base/container/pointermap/hkMap.cxx:39
namespace ns_hkMapBase_init_hkDataObjectUtil {
struct Slot {
    uint64_t unk00;
    uint8_t unk08[0x18];
};

struct Table {
    Slot* slots;
    uint32_t unk08;
    uint32_t unk0c;
};

void hkMapBase_init_hkDataObjectUtil(Table* table, Slot* ptr, uint32_t sizeInBytes)
{
    uint32_t count = sizeInBytes >> 5;
    table->slots = ptr;
    table->unk08 = 0x80000000;
    uint64_t remaining = count;
    table->unk0c = count - 1;
    if ((int32_t)count > 0)
    {
        uint64_t index = 0;
        do {
            table->slots[index].unk00 = ~0ull;
            ++index;
            --remaining;
        } while (remaining != 0);
    }
}
}   // namespace ns_hkMapBase_init_hkDataObjectUtil

// @f4 0x1417de440  Havok/common/base/container/pointermap/hkMap.h:237
namespace ns_hkMap_insert_int_hkMapOperations {
// src: PC_PDB_2019 0x1417de440

extern char hkContainerHeapAllocator_s_alloc;

extern "C" unsigned int hkMapBase_insert_hkDataObject_Handle(const void*, void*, hkDataObject_Handle, int);

extern "C" unsigned int hkMap_insert_hkMapOperations(const void* self, hkDataObject_Handle key, int val)
{
    return hkMapBase_insert_hkDataObject_Handle(self, &hkContainerHeapAllocator_s_alloc, key, val);
}
}   // namespace ns_hkMap_insert_int_hkMapOperations

// @f4 0x1417de470  Havok/common/base/container/pointermap/hkMap.h:237
namespace ns_hkMap_insert_hkDataObject_Handle_hkMapOperations {
typedef uint32_t hkUint32;
typedef hkUint32 hkBool32;



class Dummy;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};


template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    typedef Dummy* Iterator;

    struct Pair
    {
        KEY key;
        VAL val;
    };

    hkBool32 insert(hkMemoryAllocator& alloc, KEY key, VAL val);

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY>, typename Allocator = hkContainerHeapAllocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
public:
    typedef hkMapBase<KEY, VAL, OPS> ParentType;
    typedef typename ParentType::Iterator Iterator;

    // Inserts or overwrites key; true when key was new.
    // src: PC_PDB_2019 0x1417de470
    hkBool32 insert(KEY key, VAL val)
    {
        return ParentType::insert(Allocator::get(this), key, val);
    }
};

template hkBool32 hkMap<hkDataObject_Handle, hkDataObject_Handle>::insert(hkDataObject_Handle key, hkDataObject_Handle val);
}   // namespace ns_hkMap_insert_hkDataObject_Handle_hkMapOperations

// @f4 0x1417de4a0  Havok/common/base/container/pointermap/hkMap.h:237
namespace ns_hkMap_insert_Copier {
class hkMemoryAllocator {
public:
    virtual void Slot0();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkContainerHeapAllocator {
public:
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

namespace Copier {
struct LiveObjectInfo { hkVariant m_variant; int m_refCount; int m_size; };
}

template <typename K, typename V, typename Ops>
class hkMapBase
{
public:
    unsigned int insert(hkMemoryAllocator& alloc, K key, V val);

    void* m_elem;
    unsigned int m_numElems;
    unsigned int m_hashMod;
};

template <typename K, typename V, typename Ops, typename A>
class hkMap : public hkMapBase<K, V, Ops>
{
public:
    unsigned int insert(K key, V val);
};

// src: PC_PDB_2019 0x1417de4a0
template <>
unsigned int hkMap<hkDataObject_Handle, Copier::LiveObjectInfo, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>::insert(hkDataObject_Handle key, Copier::LiveObjectInfo val)
{
    return hkMapBase<hkDataObject_Handle, Copier::LiveObjectInfo, hkMapOperations<hkDataObject_Handle> >::insert(hkContainerHeapAllocator::get(), key, val);
}
}   // namespace ns_hkMap_insert_Copier

// @f4 0x1417de4e0  Havok/common/base/container/pointermap/hkMap.cxx:87
namespace ns_hkMapBase_insert_int {



template <typename K, typename V, typename Ops>
class hkMapBase
{
public:
    struct Pair
    {
        K key;
        V value;
    };
    unsigned int insert(hkMemoryAllocator& alloc, K key, V val);

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int numElems);

public:
    Pair* m_elem;
    int m_numElems;
    int m_hashMod;
};

static inline bool IsEmpty(const hkDataObject_Handle& k) { return k.p0 == (void*)-1; }
static inline bool Equal(const hkDataObject_Handle& a, const hkDataObject_Handle& b) { return a.p0 == b.p0 && a.p1 == b.p1; }

// src: PC_PDB_2019 0x1417de4e0
template <>
unsigned int hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle> >::insert(hkMemoryAllocator& alloc, hkDataObject_Handle key, int val)
{
    if (((m_numElems & 0x7fffffff) * 2) > m_hashMod)
        resizeTable(alloc, m_hashMod * 2 + 2);
    uint32_t i = (((uint32_t)((uint64_t)key.p0 >> 4)) * 0x9e3779b1u) & m_hashMod;
    unsigned int isNew = 1;
    while (!IsEmpty(m_elem[i].key))
    {
        if (Equal(m_elem[i].key, key))
        {
            isNew = 0;
            break;
        }
        i = (i + 1) & m_hashMod;
    }
    m_numElems += isNew;
    m_elem[i].key = key;
    m_elem[i].value = val;
    return isNew;
}
}   // namespace ns_hkMapBase_insert_int

// @f4 0x1417de5c0  Havok/common/base/container/pointermap/hkMap.cxx:87
namespace ns_hkMapBase_insert_hkDataObject_Handle_hkMapOperations {



template <typename K, typename V, typename Ops>
class hkMapBase
{
public:
    struct Pair
    {
        K key;
        V value;
    };
    unsigned int insert(hkMemoryAllocator& alloc, K key, V val);

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int numElems);

public:
    Pair* m_elem;
    int m_numElems;
    int m_hashMod;
};

static inline bool IsEmpty(const hkDataObject_Handle& k) { return k.p0 == (void*)-1; }
static inline bool Equal(const hkDataObject_Handle& a, const hkDataObject_Handle& b) { return a.p0 == b.p0 && a.p1 == b.p1; }

// src: PC_PDB_2019 0x1417de5c0
template <>
unsigned int hkMapBase<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle> >::insert(hkMemoryAllocator& alloc, hkDataObject_Handle key, hkDataObject_Handle val)
{
    if (((m_numElems & 0x7fffffff) * 2) > m_hashMod)
        resizeTable(alloc, m_hashMod * 2 + 2);
    uint32_t i = (((uint32_t)((uint64_t)key.p0 >> 4)) * 0x9e3779b1u) & m_hashMod;
    unsigned int isNew = 1;
    while (!IsEmpty(m_elem[i].key))
    {
        if (Equal(m_elem[i].key, key))
        {
            isNew = 0;
            break;
        }
        i = (i + 1) & m_hashMod;
    }
    m_numElems += isNew;
    m_elem[i].key = key;
    m_elem[i].value = val;
    return isNew;
}
}   // namespace ns_hkMapBase_insert_hkDataObject_Handle_hkMapOperations

// @f4 0x1417de6a0  Havok/common/base/container/pointermap/hkMap.cxx:87
namespace ns_hkMapBase_insert_Copier {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

namespace hkMath
{
    template<typename T>
    inline T max2(T x, T y)
    {
        return (x > y) ? x : y;
    }
}

template<typename KEY>
struct hkMapOperations;

template<>
struct hkMapOperations<hkDataObject_Handle>
{
    static hkUint32 hash(const hkDataObject_Handle& key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key.p0) >> 4) * 2654435761U & mod;
    }

    static void invalidate(hkDataObject_Handle& key)
    {
        key.p0 = reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 isValid(const hkDataObject_Handle& key)
    {
        return key.p0 != reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 equal(const hkDataObject_Handle& key0, const hkDataObject_Handle& key1)
    {
        return key0.p0 == key1.p0 && key0.p1 == key1.p1;
    }
};

class hkClass;

class Copier
{
public:
    struct LiveObjectInfo
    {
        void* m_object;
        const hkClass* m_class;
        hkUlong m_userData;
    };
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        DONT_DEALLOCATE_FLAG = 0x80000000,
        s_minimumCapacity = 8
    };

    enum
    {
        NUM_ELEMS_MASK = 0x7FFFFFFF
    };

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int newcap);

public:
    // Inserts or overwrites key; returns whether the key was new.
    // src: PC_PDB_2019 0x1417de6a0
    hkUint32 insert(hkMemoryAllocator& alloc, KEY key, VAL val)
    {
        {
            int numElems = m_numElems & static_cast<int>(NUM_ELEMS_MASK);
            if ((numElems + numElems) > m_hashMod)
            {
                resizeTable(alloc, m_hashMod + m_hashMod + 2);
            }
        }

        hkUint32 i;
        hkBool32 isNewKey = true;
        for (i = OPS::hash(key, m_hashMod); OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod)
        {
            if (OPS::equal(m_elem[i].key, key))
            {
                isNewKey = false;
                break;
            }
        }

        m_numElems += isNewKey;

        m_elem[i].key = key;
        m_elem[i].val = val;
        return isNewKey;
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template hkUint32 hkMapBase<hkDataObject_Handle, Copier::LiveObjectInfo, hkMapOperations<hkDataObject_Handle> >::insert(hkMemoryAllocator& alloc, hkDataObject_Handle key, Copier::LiveObjectInfo val);
}   // namespace ns_hkMapBase_insert_Copier

// @f4 0x1417de7b0  Havok/common/serialize/util/hkserializemultimap.inl:33
namespace ns_hkSerializeMultiMap_insert_hkDataObject_Handle {
typedef uint32_t hkUint32;
typedef hkUint32 hkBool32;
typedef unsigned __int64 hkUlong;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};


template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    VAL getWithDefault(KEY key, VAL def) const;

    hkBool32 insert(hkMemoryAllocator& alloc, KEY key, VAL val);

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
public:
    hkBool32 insert(KEY key, VAL val) { return hkMapBase<KEY, VAL, OPS>::insert(Allocator::get(this), key, val); }
};


template<typename K, typename V, typename M>
class hkSerializeMultiMap
{
public:
    struct Value
    {
        V   value;
        int next;
    };

    // Adds v to the front of the chain of k.
    // src: PC_PDB_2019 0x1417de7b0
    hkBool32 insert(K k, const V& v)
    {
        int next = m_indexMap.getWithDefault(k, -1);
        int i = getFreeIndex();
        Value& slot = m_valueChain[i];
        slot.value = v;
        slot.next = next;
        return m_indexMap.insert(k, i);
    }

protected:
    int getFreeIndex();

public:
    hkArray<Value, hkContainerHeapAllocator> m_valueChain;
    M m_indexMap;
    int m_freeChainStart;
};


class Copier
{
public:
    struct PointerPatch
    {
        void*  m_addr;
        hkBool m_isVariant;
        hkBool m_isOwning;
    };
};

template hkBool32 hkSerializeMultiMap<hkDataObject_Handle, Copier::PointerPatch, hkMap<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator> >::insert(hkDataObject_Handle k, const Copier::PointerPatch& v);
}   // namespace ns_hkSerializeMultiMap_insert_hkDataObject_Handle

// @f4 0x1417de870  Havok/common/base/container/pointermap/hkMap.cxx:371
namespace ns_hkMapBase_isOk_hkDataObject_Handle_hkMapOperations {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

class hkBool
{
public:
    hkBool(bool b) : m_bool(static_cast<char>(b)) {}

    char m_bool;
};

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

namespace hkMath
{
    template<typename T>
    inline T max2(T x, T y)
    {
        return (x > y) ? x : y;
    }
}

template<typename KEY>
struct hkMapOperations;

template<>
struct hkMapOperations<hkDataObject_Handle>
{
    static hkUint32 hash(const hkDataObject_Handle& key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key.p0) >> 4) * 2654435761U & mod;
    }

    static hkBool32 isValid(const hkDataObject_Handle& key)
    {
        return key.p0 != reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 equal(const hkDataObject_Handle& key0, const hkDataObject_Handle& key1)
    {
        return key0.p0 == key1.p0 && key0.p1 == key1.p1;
    }
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        DONT_DEALLOCATE_FLAG = 0x80000000,
        s_minimumCapacity = 8
    };

    enum
    {
        NUM_ELEMS_MASK = 0x7FFFFFFF
    };

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int newcap);

public:
    Iterator findKey(KEY key) const;

    bool isValid(Iterator it) const { return static_cast<int>(reinterpret_cast<hkUlong>(it)) <= m_hashMod; }

    VAL getValue(Iterator it) const { return m_elem[static_cast<int>(reinterpret_cast<hkUlong>(it))].val; }

    // Checks that every entry can be reached from its hash.
    // src: PC_PDB_2019 0x1417de870
    hkBool isOk() const
    {
        for (int i = 0; i <= m_hashMod; ++i)
        {
            if (OPS::isValid(m_elem[i].key))
            {
                hkUint32 j = OPS::hash(m_elem[i].key, m_hashMod);
                while (!OPS::equal(m_elem[j].key, m_elem[i].key))
                {
                    j = (j + 1) & m_hashMod;
                }
            }
        }
        return true;
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template hkBool hkMapBase<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle> >::isOk() const;
}   // namespace ns_hkMapBase_isOk_hkDataObject_Handle_hkMapOperations

// @f4 0x1417de900  Havok/common/serialize/data/util/hkDataObjectUtil.cpp:115
extern uint8_t hkReferencedObjectClass_2[];
extern uint64_t hkClass_isSuperClass(uint64_t, uint64_t, uint64_t);
extern uint64_t hkClass_hasVtable(uint64_t, uint64_t);

uint64_t Copier_isReferencedObject(uint64_t self,uint64_t klass)
{
  char *value1;
  uint8_t buffer18 [8];
  uint8_t buffer20 [8];

  value1 = (char *)hkClass_hasVtable((uint64_t)(klass), (uint64_t)(buffer18));
  if (*value1 != '\0') {
    value1 = (char *)hkClass_isSuperClass((uint64_t)(hkReferencedObjectClass_2), (uint64_t)(buffer20), (uint64_t)(klass));
    if (*value1 != '\0') {
      return 1;
    }
  }
  return 0;
}

// @f4 0x1417dead0  Havok/common/serialize/data/util/hkDataObjectUtil.cpp:284
namespace ns_Copier_postFinishObjects {
typedef void (*Callback1V)(uint64_t);
extern uint64_t hkClass_getAttribute(uint64_t, uint64_t);

void Copier_postFinishObjects(int64_t self)
{
  uint64_t value1;
  uint64_t *attribute;
  uint64_t *value3;

  value3 = *(uint64_t * *)&((fields::Copier *)self)->m_postFinishObjects_m_data;
  if (value3 < value3 + (int64_t)((fields::Copier *)self)->m_postFinishObjects_m_size * 2) {
    do {
      value1 = *value3;
      attribute = (uint64_t *)hkClass_getAttribute((uint64_t)(value3[1]), (uint64_t)("hk.PostFinish"));
      ((Callback1V)(*(uint64_t *)*attribute))((uint64_t)(value1));
      value3 = value3 + 2;
    } while (value3 < (uint64_t *)
                      ((int64_t)((fields::Copier *)self)->m_postFinishObjects_m_size * 0x10 + *(int64_t *)&((fields::Copier *)self)->m_postFinishObjects_m_data));
  }
  return;
}
}   // namespace ns_Copier_postFinishObjects

// @f4 0x1417deb40  Havok/common/serialize/data/util/hkDataObjectUtil.cpp:300
namespace ns_Copier_processPointersAndAllocations {
// src: Havok 2013.2.0 SDK, Common/Serialize/Data/Util/hkDataObjectUtil.cpp

class hkPackfileData;

// hkDataObjectDeclarations.h
struct hkDataObject_Handle
{
    void* p0;
    void* p1;
    hkBool32 operator==(const hkDataObject_Handle& h) const { return p0 == h.p0 && p1 == h.p1; }
    hkBool32 operator!=(const hkDataObject_Handle& h) const { return p0 != h.p0 || p1 != h.p1; }
};

template <>
struct hkMapOperations<hkDataObject_Handle>
{
    inline static unsigned hash(hkDataObject_Handle key, unsigned mod) { return unsigned(((hkUlong(key.p0) >> 4) * 2654435761U) & (unsigned)(-1)) & mod; }
    inline static void invalidate(hkDataObject_Handle& key) { key.p0 = (void*)(hkUlong)(-1); key.p1 = (void*)(hkUlong)(-1); }
    inline static hkBool32 isValid(hkDataObject_Handle key) { return key.p0 != (void*)(hkUlong)(-1); }
    inline static hkBool32 equal(hkDataObject_Handle key0, hkDataObject_Handle key1) { return key0 == key1; }
};

// hkSerializeMultiMap.h (declarations only)
template <typename KeyType, typename ItemType, typename IndexMapType>
class hkSerializeMultiMap
{
public:
    struct Value
    {
        ItemType value;
        int next;
    };

    hkArray<Value> m_valueChain;
    IndexMapType m_indexMap;
    int m_freeChainStart;
};

// hkCachedHashMap.h, hkStringMap.h (declarations only)
template <typename MapOps, typename MapAlloc>
class hkCachedHashMap
{
protected:
    struct Elem
    {
        hkUlong hash;
        hkUlong key;
        hkUlong value;
    };

    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    MapOps m_ops;
};

template <typename StoredData, typename MapAlloc = hkContainerHeapAllocator>
class hkStringMap
{
private:
    hkCachedHashMap<hkStringMapOperations, MapAlloc> m_map;
};

// hkResource.h, hkPackfileData.h (the members this function touches)
class hkResource : public hkReferencedObject
{
public:
    struct Export
    {
        const char* name;
        void* data;
    };

    struct Import
    {
        const char* name;
        void** location;
    };
};

class hkPackfileData : public hkResource
{
public:
    void addAllocation(void* p) { m_memory.pushBack(p); }
    void addChunk(void* p, int n, HK_MEMORY_CLASS c) { m_chunks.pushBack(Chunk(p, n, c)); }

protected:
    struct Chunk
    {
        Chunk(void* p, int n, HK_MEMORY_CLASS c) : pointer(p), numBytes(n), memClass(c) {}
        Chunk() {}
        void* pointer;
        int numBytes;
        HK_MEMORY_CLASS memClass;
    };

    typedef hkPointerMap<void*, const char*> TrackedObjectMap;
    typedef hkStringMap<const void*> TrackedTypeMap;

    void* m_topLevelObject;
    char* m_name;
    TrackedObjectMap m_trackedObjects;
    mutable TrackedTypeMap m_trackedTypes;
    hkRefPtr<const hkClassNameRegistry> m_packfileClassRegistry;
    hkBool32 m_destructorsEnabled;
    hkArray<void*> m_memory;
    hkArray<Chunk> m_chunks;
    hkArray<Export> m_exports;
    hkArray<Import> m_imports;
    hkArray<hkVariant> m_postFinishObjects;
};

// hkDataObjectToNative.h
class hkDataObjectToNative
{
public:
    struct PointerInfo
    {
        hkDataObject_Handle m_handle;
        void* m_addr;
        hkBool m_isVariant;
        hkBool m_isOwning;
    };

    struct Alloc
    {
        void* m_addr;
        int m_size;
    };

    struct CopyInfoOut
    {
        hkArray<PointerInfo>::Temp pointersOut;
        hkArray<Alloc>::Temp allocs;
    };
};

struct Copier
{
    struct LiveObjectInfo
    {
        hkVariant m_variant;
        int m_refCount;
        int m_size;
    };

    struct PointerPatch
    {
        void* m_addr;
        hkBool m_isVariant;
        hkBool m_isOwning;
    };

    typedef hkMap<hkDataObject_Handle, int> IndexMapType;
    typedef hkMap<hkDataObject_Handle, LiveObjectInfo> LiveObjectInfoFromHandle;

    hkArray<hkDataObject_Handle> m_todos;
    hkSerializeMultiMap<hkDataObject_Handle, PointerPatch, IndexMapType> m_pointerPatchesFromHandle;
    LiveObjectInfoFromHandle m_liveInfoFromHandle;
    hkArray<hkDataObject_Handle> m_copyStack;
    hkArray<hkVariant> m_postFinishObjects;

    hkRefPtr<const hkClassNameRegistry> m_classReg;
    hkRefPtr<hkPackfileData> m_trackedData;
    hkBool32 m_allocatedOnHeap;
    hkBool32 m_destroyOnCopy;

    hkResult resolvePointer(const PointerPatch& patch, const hkDataObject_Handle& handle);
    hkResult processPointersAndAllocations(const hkDataObjectToNative::CopyInfoOut& infoOut);
};

hkResult Copier::processPointersAndAllocations(const hkDataObjectToNative::CopyInfoOut& infoOut)
{
    // remember any allocations
    for (int i = 0; i < infoOut.allocs.getSize(); ++i)
    {
        const hkDataObjectToNative::Alloc& alloc = infoOut.allocs[i];
        if (alloc.m_size != -1)
        {
            m_trackedData->addChunk(alloc.m_addr, alloc.m_size, HK_MEMORY_CLASS_SERIALIZE);
        }
        else
        {
            m_trackedData->addAllocation(alloc.m_addr);
        }
    }

    // handle any pointers
    for (int i = 0; i < infoOut.pointersOut.getSize(); ++i)
    {
        const hkDataObjectToNative::PointerInfo& info = infoOut.pointersOut[i];
        PointerPatch patch = { info.m_addr, info.m_isVariant, info.m_isOwning };
        if (resolvePointer(patch, info.m_handle) == HK_FAILURE)
        {
            return HK_FAILURE; // circular ref
        }
    }
    return HK_SUCCESS;
}
}   // namespace ns_Copier_processPointersAndAllocations

// @f4 0x1417deca0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_void_hkContainerHeapAllocator_pushBack_hkDataObjectUtil {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& e)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, e);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_void_hkContainerHeapAllocator_pushBack_hkDataObjectUtil

// @f4 0x1417ded00  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkPackfileData_Chunk_hkContainerHeapAllocator_pushBack {
struct Chunk
{
    uint64_t pointer;
    uint64_t unknown008;
};

struct Array
{
    Chunk* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_reserveMore(unsigned char* allocator, Array* array, int entrySize);

void hkArray_hkPackfileData_Chunk_hkContainerHeapAllocator_pushBack(Array* array, const Chunk* e)
{
    if (array->count == (array->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, sizeof(Chunk));
    Chunk* entry = array->entries + array->count;
    if (entry != nullptr)
    {
        entry->pointer = e->pointer;
        entry->unknown008 = e->unknown008;
    }
    array->count++;
}
}   // namespace ns_hkArray_hkPackfileData_Chunk_hkContainerHeapAllocator_pushBack

// @f4 0x1417ded60  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkDataObject_Handle_hkContainerHeapAllocator_pushBack {

struct Array
{
    hkDataObject_Handle* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_reserveMore(unsigned char* allocator, Array* array, int entrySize);

void hkArray_hkDataObject_Handle_hkContainerHeapAllocator_pushBack(Array* array, const hkDataObject_Handle* e)
{
    if (array->count == (array->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, sizeof(hkDataObject_Handle));
    hkDataObject_Handle* entry = array->entries + array->count;
    if (entry != nullptr)
    {
        entry->p0 = e->p0;
        entry->p1 = e->p1;
    }
    array->count++;
}
}   // namespace ns_hkArray_hkDataObject_Handle_hkContainerHeapAllocator_pushBack

// @f4 0x1417dedc0  Havok/common/base/container/pointermap/hkMap.cxx:236
namespace ns_hkMapBase_remove_hkDataObject_Handle_int_Dummy {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

template<typename KEY>
struct hkMapOperations;

template<>
struct hkMapOperations<hkDataObject_Handle>
{
    static hkUint32 hash(const hkDataObject_Handle& key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key.p0) >> 4) * 2654435761U & mod;
    }

    static void invalidate(hkDataObject_Handle& key)
    {
        key.p0 = reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 isValid(const hkDataObject_Handle& key)
    {
        return key.p0 != reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 equal(const hkDataObject_Handle& key0, const hkDataObject_Handle& key1)
    {
        return key0.p0 == key1.p0 && key0.p1 == key1.p1;
    }
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    // Removes the entry at it, shifting later entries of the same run back to close the gap.
    // src: PC_PDB_2019 0x1417dedc0
    void remove(Iterator it)
    {
        hkUint32 i = static_cast<hkUint32>(reinterpret_cast<hkUlong>(it));

        --m_numElems;
        OPS::invalidate(m_elem[i].key);

        // find lowest free slot
        hkUint32 lo = (i + m_hashMod) & m_hashMod;
        while (OPS::isValid(m_elem[lo].key))
        {
            lo = (lo + m_hashMod) & m_hashMod;
        }
        lo = (lo + 1) & m_hashMod;

        // the slot which has become empty
        hkUint32 empty = i;

        // shift up, closing any gaps we find
        for (i = (i + 1) & m_hashMod; OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod)
        {
            hkUint32 hash = OPS::hash(m_elem[i].key, m_hashMod);
            if ((i >= lo) && (hash > empty))
            {
                continue;
            }
            else if ((i < empty) && (hash > empty || hash <= i))
            {
                continue;
            }
            else if (hash > empty && hash < lo)
            {
                continue;
            }
            m_elem[empty].key = m_elem[i].key;
            m_elem[empty].val = m_elem[i].val;
            OPS::invalidate(m_elem[i].key);
            empty = i;
        }
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template void hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle> >::remove(Dummy* it);
}   // namespace ns_hkMapBase_remove_hkDataObject_Handle_int_Dummy

// @f4 0x1417deee0  Havok/common/base/container/pointermap/hkMap.cxx:304
namespace ns_hkMapBase_remove_hkDataObject_Handle_hkMapOperations {
// src: Havok 2014.1.0 SDK, Common/Base/Container/PointerMap/hkMap.h and hkMap.cxx,
// Common/Base/Types/hkBaseTypes.h, Common/Base/Types/hkBaseDefs.h, Common/Serialize/Data/hkDataObjectDeclarations.h

typedef unsigned __int64 hkUlong;





template <typename KEY, typename VAL, typename OPS>
class hkMapBase
{
public:
    typedef class Dummy* Iterator;

    hkBool isValid(Iterator it) const;
    // src: PC_PDB_2019 0x1417dd9b0
    Iterator findKey(KEY key) const;
    // src: PC_PDB_2019 0x1417def40
    void remove(Iterator it);
    // src: PC_PDB_2019 0x1417deee0
    hkResult remove(KEY key);

protected:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    Pair* m_elem;
    int m_numElems;
    int m_hashMod;
};

template <typename KEY, typename VAL, typename OPS>
inline hkBool hkMapBase<KEY, VAL, OPS>::isValid(Iterator it) const
{
    int i = static_cast<int>(reinterpret_cast<hkUlong>(it));
    return i <= m_hashMod;
}

// src: PC_PDB_2019 0x1417deee0 (function name)
template <typename KEY, typename VAL, typename OPS>
hkResult hkMapBase<KEY, VAL, OPS>::remove(KEY key)
{
    Iterator it = findKey(key);
    if (isValid(it))
    {
        remove(it);
        return HK_SUCCESS;
    }
    return HK_FAILURE;
}

template hkResult hkMapBase<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle> >::remove(
    hkDataObject_Handle key);
}   // namespace ns_hkMapBase_remove_hkDataObject_Handle_hkMapOperations

// @f4 0x1417def40  Havok/common/base/container/pointermap/hkMap.cxx:236
namespace ns_hkMapBase_remove_hkDataObject_Handle_Dummy {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

template<typename KEY>
struct hkMapOperations;

template<>
struct hkMapOperations<hkDataObject_Handle>
{
    static hkUint32 hash(const hkDataObject_Handle& key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key.p0) >> 4) * 2654435761U & mod;
    }

    static void invalidate(hkDataObject_Handle& key)
    {
        key.p0 = reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 isValid(const hkDataObject_Handle& key)
    {
        return key.p0 != reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 equal(const hkDataObject_Handle& key0, const hkDataObject_Handle& key1)
    {
        return key0.p0 == key1.p0 && key0.p1 == key1.p1;
    }
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    // Removes the entry at it, shifting later entries of the same run back to close the gap.
    // src: PC_PDB_2019 0x1417def40
    void remove(Iterator it)
    {
        hkUint32 i = static_cast<hkUint32>(reinterpret_cast<hkUlong>(it));

        --m_numElems;
        OPS::invalidate(m_elem[i].key);

        // find lowest free slot
        hkUint32 lo = (i + m_hashMod) & m_hashMod;
        while (OPS::isValid(m_elem[lo].key))
        {
            lo = (lo + m_hashMod) & m_hashMod;
        }
        lo = (lo + 1) & m_hashMod;

        // the slot which has become empty
        hkUint32 empty = i;

        // shift up, closing any gaps we find
        for (i = (i + 1) & m_hashMod; OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod)
        {
            hkUint32 hash = OPS::hash(m_elem[i].key, m_hashMod);
            if ((i >= lo) && (hash > empty))
            {
                continue;
            }
            else if ((i < empty) && (hash > empty || hash <= i))
            {
                continue;
            }
            else if (hash > empty && hash < lo)
            {
                continue;
            }
            m_elem[empty].key = m_elem[i].key;
            m_elem[empty].val = m_elem[i].val;
            OPS::invalidate(m_elem[i].key);
            empty = i;
        }
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template void hkMapBase<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle> >::remove(Dummy* it);
}   // namespace ns_hkMapBase_remove_hkDataObject_Handle_Dummy

// @f4 0x1417df060  Havok/common/serialize/util/hkserializemultimap.inl:147
namespace ns_hkSerializeMultiMap_removeKey_hkDataObject_Handle {
typedef uint32_t hkUint32;
typedef hkUint32 hkBool32;
typedef unsigned __int64 hkUlong;

class Dummy;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};



struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}



template<typename K, typename V, typename M>
class hkSerializeMultiMap
{
public:
    struct Value
    {
        V   value;
        int next;
    };

    // Removes key and every value chained to it; the chain goes onto the free list.
    // src: PC_PDB_2019 0x1417df060
    void removeKey(K key)
    {
        typename M::Iterator it = m_indexMap.findKey(key);
        int index = m_indexMap.getValue(it);
        m_indexMap.remove(it);
        if (index != -1)
        {
            int last = index;
            while (m_valueChain[last].next != -1)
            {
                last = m_valueChain[last].next;
            }
            m_valueChain[last].next = m_freeChainStart;
            m_freeChainStart = index;
        }
    }

protected:
    int getFreeIndex();

public:
    hkArray<Value, hkContainerHeapAllocator> m_valueChain;
    M m_indexMap;
    int m_freeChainStart;
};


class Copier
{
public:
    struct PointerPatch
    {
        void*  m_addr;
        hkBool m_isVariant;
        hkBool m_isOwning;
    };
};

template void hkSerializeMultiMap<hkDataObject_Handle, Copier::PointerPatch, hkMap<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator> >::removeKey(hkDataObject_Handle key);
}   // namespace ns_hkSerializeMultiMap_removeKey_hkDataObject_Handle

// @f4 0x1417df100  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_reserve_hkDataObjectToNative {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerTempAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[32];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x1417df100
template <>
hkResult hkArray<Elem, LocalAlloc>::reserve(int size) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        return hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArray_reserve_hkDataObjectToNative

// @f4 0x1417df190  Havok/common/base/container/pointermap/hkMap.cxx:316
namespace ns_hkMapBase_reserve_hkDataObject_Handle_hkMapOperations_hkDataObjectUtil {
// src: PC_PDB_2019 0x1417df190
// Reserves map space by doubling a starting capacity of eight until it covers twice
// the requested element count, then resizes the table through the helper.

struct hkMemoryAllocator
{
    char unused[8];
};

struct Map
{
    char unused[16];
};

extern void hkMapBase_resizeTable_hkDataObject_Handle(Map* self, int* result, hkMemoryAllocator* alloc, int capacity);

void hkMapBase_reserve_hkDataObject_Handle_hkMapOperations_hkDataObjectUtil(Map* self, hkMemoryAllocator* alloc, int numElements)
{
    int wanted = numElements + numElements;
    int capacity = 8;
    if (wanted > capacity)
    {
        do
        {
            capacity += capacity;
        } while (capacity < wanted);
    }
    int result;
    hkMapBase_resizeTable_hkDataObject_Handle(self, &result, alloc, capacity);
}
}   // namespace ns_hkMapBase_reserve_hkDataObject_Handle_hkMapOperations_hkDataObjectUtil

// @f4 0x1417df1c0  Havok/common/base/container/pointermap/hkMap.cxx:316
namespace ns_hkMapBase_reserve_hkDataObject_Handle_hkMapOperations_hkDataObjectUtil_2 {
// hkMapBase: open-addressing hash map; reserve grows the table so that it can hold the
// requested number of elements without rehashing.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void  blockFree(void* p) = 0;
};

struct hkResult
{
    enum Result { RESULT_SUCCESS = 0, RESULT_FAILURE = 1 };

    int m_result;
};

struct hkDataObject_Handle
{
    void* m_object;
    void* m_owner;
};

template <typename T>
struct hkMapOperations
{
    static unsigned int hash(const T& key);
    static bool equal(const T& a, const T& b);
};

template <typename KEY, typename VALUE, typename OPS>
class hkMapBase
{
public:
    struct Pair
    {
        KEY   m_key;
        VALUE m_value;
    };

    void reserve(hkMemoryAllocator& alloc, int numElements);

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int newSize);

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

// src: PC_PDB_2019 0x1417df1c0
template <typename KEY, typename VALUE, typename OPS>
void hkMapBase<KEY, VALUE, OPS>::reserve(hkMemoryAllocator& alloc, int numElements)
{
    numElements *= 2;

    int newSize = 8;
    while (newSize < numElements)
        newSize *= 2;

    resizeTable(alloc, newSize);
}

template void hkMapBase<hkDataObject_Handle, hkDataObject_Handle,
                        hkMapOperations<hkDataObject_Handle> >::reserve(hkMemoryAllocator&, int);
}   // namespace ns_hkMapBase_reserve_hkDataObject_Handle_hkMapOperations_hkDataObjectUtil_2

// @f4 0x1417df1f0  Havok/common/base/container/pointermap/hkMap.cxx:316
namespace ns_hkMapBase_reserve_Copier {
class hkMemoryAllocator;
struct hkResult { hkResult() {} int m_enum; };
namespace Copier { struct LiveObjectInfo; }
template <class K> struct hkMapOperations {};
template <class K, class V, class Ops>
class hkMapBase {
public:
    enum { s_minimumCapacity = 8 };
    void reserve(hkMemoryAllocator& alloc, int numElements);
protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int capacity);
};
typedef hkMapBase<hkDataObject_Handle, Copier::LiveObjectInfo, hkMapOperations<hkDataObject_Handle> > LiveMap;

// src: PC_PDB_2019 0x1417df1f0
template <>
void LiveMap::reserve(hkMemoryAllocator& alloc, int numElements) {
    int minCap = numElements * 2;
    int cap = s_minimumCapacity;
    while (cap < minCap)
        cap *= 2;
    resizeTable(alloc, cap);
}
}   // namespace ns_hkMapBase_reserve_Copier

// @f4 0x1417df220  Havok/common/base/container/pointermap/hkMap.cxx:328
namespace ns_hkMapBase_resizeTable_hkDataObject_Handle_hkMapOperations_hkDataObjectUtil {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;




namespace hkMath
{
    template<typename T>
    inline T max2(T x, T y)
    {
        return (x > y) ? x : y;
    }
}

template<typename KEY>
struct hkMapOperations;

template<>
struct hkMapOperations<hkDataObject_Handle>
{
    static hkUint32 hash(const hkDataObject_Handle& key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key.p0) >> 4) * 2654435761U & mod;
    }

    static void invalidate(hkDataObject_Handle& key)
    {
        key.p0 = reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 isValid(const hkDataObject_Handle& key)
    {
        return key.p0 != reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 equal(const hkDataObject_Handle& key0, const hkDataObject_Handle& key1)
    {
        return key0.p0 == key1.p0 && key0.p1 == key1.p1;
    }
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        DONT_DEALLOCATE_FLAG = 0x80000000,
        s_minimumCapacity = 8
    };

    hkUint32 insert(hkMemoryAllocator& alloc, KEY key, VAL val);

    // Rehashes into a new table of max(newcap, 8) slots.
    // src: PC_PDB_2019 0x1417df220
    hkResult resizeTable(hkMemoryAllocator& alloc, int newcap)
    {
        newcap = hkMath::max2(newcap, static_cast<int>(s_minimumCapacity));
        Pair* oldelem = m_elem;
        int dontDeallocate = m_numElems & static_cast<int>(DONT_DEALLOCATE_FLAG);
        int oldcap = m_hashMod + 1;
        Pair* newelem = static_cast<Pair*>(alloc.blockAlloc(static_cast<int>(sizeof(Pair)) * newcap));
        if (newelem == 0)
        {
            return HK_FAILURE;
        }
        m_elem = newelem;
        for (int i = 0; i < newcap; i++)
        {
            OPS::invalidate(m_elem[i].key);
        }
        m_numElems = 0;
        m_hashMod = newcap - 1;
        for (int i = 0; i < oldcap; i++)
        {
            if (OPS::isValid(oldelem[i].key))
            {
                insert(alloc, oldelem[i].key, oldelem[i].val);
            }
        }
        if (dontDeallocate == 0)
        {
            alloc.blockFree(oldelem, static_cast<int>(sizeof(Pair)) * oldcap);
        }
        return HK_SUCCESS;
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template hkResult hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle> >::resizeTable(hkMemoryAllocator& alloc, int newcap);
}   // namespace ns_hkMapBase_resizeTable_hkDataObject_Handle_hkMapOperations_hkDataObjectUtil

// @f4 0x1417df340  Havok/common/base/container/pointermap/hkMap.cxx:328
namespace ns_hkMapBase_resizeTable_hkDataObject_Handle_hkMapOperations_hkDataObjectUtil_2 {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;




namespace hkMath
{
    template<typename T>
    inline T max2(T x, T y)
    {
        return (x > y) ? x : y;
    }
}

template<typename KEY>
struct hkMapOperations;

template<>
struct hkMapOperations<hkDataObject_Handle>
{
    static hkUint32 hash(const hkDataObject_Handle& key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key.p0) >> 4) * 2654435761U & mod;
    }

    static void invalidate(hkDataObject_Handle& key)
    {
        key.p0 = reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 isValid(const hkDataObject_Handle& key)
    {
        return key.p0 != reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 equal(const hkDataObject_Handle& key0, const hkDataObject_Handle& key1)
    {
        return key0.p0 == key1.p0 && key0.p1 == key1.p1;
    }
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        DONT_DEALLOCATE_FLAG = 0x80000000,
        s_minimumCapacity = 8
    };

    hkUint32 insert(hkMemoryAllocator& alloc, KEY key, VAL val);

    // Rehashes into a new table of max(newcap, 8) slots.
    // src: PC_PDB_2019 0x1417df340
    hkResult resizeTable(hkMemoryAllocator& alloc, int newcap)
    {
        newcap = hkMath::max2(newcap, static_cast<int>(s_minimumCapacity));
        Pair* oldelem = m_elem;
        int dontDeallocate = m_numElems & static_cast<int>(DONT_DEALLOCATE_FLAG);
        int oldcap = m_hashMod + 1;
        Pair* newelem = static_cast<Pair*>(alloc.blockAlloc(static_cast<int>(sizeof(Pair)) * newcap));
        if (newelem == 0)
        {
            return HK_FAILURE;
        }
        m_elem = newelem;
        for (int i = 0; i < newcap; i++)
        {
            OPS::invalidate(m_elem[i].key);
        }
        m_numElems = 0;
        m_hashMod = newcap - 1;
        for (int i = 0; i < oldcap; i++)
        {
            if (OPS::isValid(oldelem[i].key))
            {
                insert(alloc, oldelem[i].key, oldelem[i].val);
            }
        }
        if (dontDeallocate == 0)
        {
            alloc.blockFree(oldelem, static_cast<int>(sizeof(Pair)) * oldcap);
        }
        return HK_SUCCESS;
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template hkResult hkMapBase<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle> >::resizeTable(hkMemoryAllocator& alloc, int newcap);
}   // namespace ns_hkMapBase_resizeTable_hkDataObject_Handle_hkMapOperations_hkDataObjectUtil_2

// @f4 0x1417df460  Havok/common/base/container/pointermap/hkMap.cxx:328
namespace ns_hkMapBase_resizeTable_Copier {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;




namespace hkMath
{
    template<typename T>
    inline T max2(T x, T y)
    {
        return (x > y) ? x : y;
    }
}

template<typename KEY>
struct hkMapOperations;

template<>
struct hkMapOperations<hkDataObject_Handle>
{
    static hkUint32 hash(const hkDataObject_Handle& key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key.p0) >> 4) * 2654435761U & mod;
    }

    static void invalidate(hkDataObject_Handle& key)
    {
        key.p0 = reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 isValid(const hkDataObject_Handle& key)
    {
        return key.p0 != reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 equal(const hkDataObject_Handle& key0, const hkDataObject_Handle& key1)
    {
        return key0.p0 == key1.p0 && key0.p1 == key1.p1;
    }
};


class Copier
{
public:
    struct LiveObjectInfo
    {
        void* m_object;
        const hkClass* m_class;
        hkUlong m_userData;
    };
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        DONT_DEALLOCATE_FLAG = 0x80000000,
        s_minimumCapacity = 8
    };

    hkUint32 insert(hkMemoryAllocator& alloc, KEY key, VAL val);

    // Rehashes into a new table of max(newcap, 8) slots.
    // src: PC_PDB_2019 0x1417df460
    hkResult resizeTable(hkMemoryAllocator& alloc, int newcap)
    {
        newcap = hkMath::max2(newcap, static_cast<int>(s_minimumCapacity));
        Pair* oldelem = m_elem;
        int dontDeallocate = m_numElems & static_cast<int>(DONT_DEALLOCATE_FLAG);
        int oldcap = m_hashMod + 1;
        Pair* newelem = static_cast<Pair*>(alloc.blockAlloc(static_cast<int>(sizeof(Pair)) * newcap));
        if (newelem == 0)
        {
            return HK_FAILURE;
        }
        m_elem = newelem;
        for (int i = 0; i < newcap; i++)
        {
            OPS::invalidate(m_elem[i].key);
        }
        m_numElems = 0;
        m_hashMod = newcap - 1;
        for (int i = 0; i < oldcap; i++)
        {
            if (OPS::isValid(oldelem[i].key))
            {
                insert(alloc, oldelem[i].key, oldelem[i].val);
            }
        }
        if (dontDeallocate == 0)
        {
            alloc.blockFree(oldelem, static_cast<int>(sizeof(Pair)) * oldcap);
        }
        return HK_SUCCESS;
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template hkResult hkMapBase<hkDataObject_Handle, Copier::LiveObjectInfo, hkMapOperations<hkDataObject_Handle> >::resizeTable(hkMemoryAllocator& alloc, int newcap);
}   // namespace ns_hkMapBase_resizeTable_Copier

// @f4 0x1417df5a0  Havok/common/serialize/data/util/hkDataObjectUtil.cpp:153
namespace ns_Copier_resolvePointer {
struct hkDataObject_Handle {
    void *p0, *p1;
    bool operator==(const hkDataObject_Handle& h) const { return p0 == h.p0 && p1 == h.p1; }
};
class Dummy;
extern Dummy* hkMapBase_findKey_Copier(void*, hkDataObject_Handle);
extern int hkSerializeMultiMap_getFirstIndex_hkDataObject_Handle(void*, hkDataObject_Handle);
extern unsigned hkSerializeMultiMap_insert_hkDataObject_Handle(void*, hkDataObject_Handle, const void*);
struct Copier {
    struct PointerPatch { void* m_addr; hkBool m_isVariant, m_isOwning; };
    struct LiveObjectInfo { hkVariant m_variant; int m_refCount, m_size; };
    struct Pending { PointerPatch value; int next; };
    struct LivePair { hkDataObject_Handle key; LiveObjectInfo value; };
    hkArray<hkDataObject_Handle> m_todos;
    struct { Pending* nodes; char index[32]; } m_pointerPatchesFromHandle;
    struct { LivePair* entries; int size, mask; } m_liveInfoFromHandle;
    hkArray<hkDataObject_Handle> m_copyStack;
    hkArray<hkVariant> m_postFinishObjects;
    hkClassNameRegistry* m_classReg;
    hkPackfileData* m_trackedData;
    unsigned m_allocatedOnHeap, m_destroyOnCopy;
    hkResult resolvePointer(const PointerPatch& patch, const hkDataObject_Handle& handle);
};

// src: PC_PDB_2019 0x1417df5a0
hkResult Copier::resolvePointer(const PointerPatch& patch, const hkDataObject_Handle& handle) {
    if (m_allocatedOnHeap && patch.m_isOwning && m_copyStack.indexOf(handle) != -1) return HK_FAILURE;
    int index = int(hkLong(hkMapBase_findKey_Copier(&m_liveInfoFromHandle, handle)));
    if (index <= m_liveInfoFromHandle.mask) {
        LiveObjectInfo info = m_liveInfoFromHandle.entries[index].value;
        hkVariant* dest = static_cast<hkVariant*>(patch.m_addr);
        if (patch.m_isVariant) *dest = info.m_variant;
        else *static_cast<void**>(patch.m_addr) = info.m_variant.m_object;
        info.m_refCount += patch.m_isOwning;
        m_liveInfoFromHandle.entries[index].value = info;
    } else {
        if (hkSerializeMultiMap_getFirstIndex_hkDataObject_Handle(&m_pointerPatchesFromHandle, handle) == -1) {
            if (patch.m_isOwning) m_todos.pushBack(handle);
        } else if (patch.m_isOwning) {
            int i = hkSerializeMultiMap_getFirstIndex_hkDataObject_Handle(&m_pointerPatchesFromHandle, handle);
            for (; i != -1; i=m_pointerPatchesFromHandle.nodes[i].next)
                if (m_pointerPatchesFromHandle.nodes[i].value.m_isOwning) break;
            if (i == -1) m_todos.pushBack(handle);
        }
        hkSerializeMultiMap_insert_hkDataObject_Handle(&m_pointerPatchesFromHandle, handle, &patch);
    }
    return HK_SUCCESS;
}
}   // namespace ns_Copier_resolvePointer

// @f4 0x1417df7d0  Havok/common/base/types/hkrefptr.inl:139
namespace ns_hkRefPtr_hkPackfileData_setAndDontIncrementRefCount {

struct Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x1417df7d0
template <>
void hkRefPtr<Obj>::setAndDontIncrementRefCount(Obj* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkPackfileData_setAndDontIncrementRefCount

// @f4 0x1417df910  Havok/common/serialize/data/util/hkDataObjectUtil.cpp:418
namespace ns_Copier_toObject {
class hkTypeInfoRegistry;
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* (*imp_TlsGetValue)(uint32_t index);

struct hkMemoryAllocator {
    virtual void* LocalUnk00();
    virtual void* allocate(uint32_t size);
};

struct ThreadData {
    uint8_t unk00[0x58];
    hkMemoryAllocator* allocator;
};

struct hkPackfileData {
    virtual void LocalUnk00();
    virtual void unk08();
    virtual void getClassType();
    virtual void release();

    union {
        uint32_t value;
        struct {
            uint16_t strong;
            uint16_t weak;
        };
    } refCount;
    uint8_t unk0c[0x44];
    uint32_t m_destructorsEnabled;
    uint8_t unk54[0x0c];
    uint32_t m_memory_m_size;
    uint8_t unk64[0x0c];
    uint32_t m_chunks_m_size;
};

struct hkVariant {
    void* m_object;
    hkClass* m_class;
};

struct Copier {
    uint8_t unk00[0x68];
    const hkClassNameRegistry* classReg;
    hkPackfileData* trackedData;
    uint32_t allocatedOnHeap;
    uint32_t destroyOnCopy;
};

struct ObjectResource;

hkPackfileData* hkPackfileData_ctor(void* memory, const void* registry);
void Copier_deepCopyToNative(Copier* copier, hkVariant* result, const void* obj);
void Copier_finishAndRefcountLiveObjects(Copier* copier, const void* typeReg);
void Copier_postFinishObjects(Copier* copier);
ObjectResource* hkObjectResource_ctor(void* memory, const hkVariant* variant);
void hkObjectResource_setClassNameRegistry(ObjectResource* resource, const void* classReg);
void hkObjectResource_setTypeInfoRegistry(ObjectResource* resource, const void* typeReg);

static inline void* AllocateMemory(uint32_t size)
{
    ThreadData* threadData = (ThreadData*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return threadData->allocator->allocate(size);
}

static inline void ReleaseRef(hkPackfileData* object)
{
    uint32_t newValue;
    for (;;) {
        uint32_t oldValue = object->refCount.value;
        uint32_t diff = (oldValue - 1) ^ oldValue;
        newValue = (diff & 0xffffu) ^ oldValue;
        if (_InterlockedCompareExchange((long*)&object->refCount.value, (long)newValue, (long)oldValue) == (long)oldValue)
            break;
    }
    if ((newValue & 0xffffu) == 0)
        object->release();
}

// src: PC_PDB_2019 0x1417df910
ObjectResource* Copier_toObject(Copier* copier, const void* obj, const hkTypeInfoRegistry* typeReg)
{
    void* memory = AllocateMemory(0xa8);
    hkPackfileData* data = memory ? hkPackfileData_ctor(memory, 0) : 0;

    hkPackfileData* oldData = copier->trackedData;
    if (oldData != 0 && oldData != data && oldData->refCount.weak != 0)
        ReleaseRef(oldData);

    copier->trackedData = data;

    hkVariant ret;
    Copier_deepCopyToNative(copier, &ret, obj);

    if (ret.m_object == 0) {
        copier->trackedData->m_destructorsEnabled = 0;
        hkPackfileData* old = copier->trackedData;
        if (old != 0 && old->refCount.weak != 0)
            ReleaseRef(old);
        copier->trackedData = 0;
        return 0;
    }

    Copier_finishAndRefcountLiveObjects(copier, typeReg);
    Copier_postFinishObjects(copier);

    void* resourceMemory = AllocateMemory(0x30);
    ObjectResource* resource = resourceMemory ? hkObjectResource_ctor(resourceMemory, &ret) : 0;

    hkObjectResource_setClassNameRegistry(resource, copier->classReg);
    hkObjectResource_setTypeInfoRegistry(resource, typeReg);

    hkPackfileData* tracked = copier->trackedData;
    tracked->m_destructorsEnabled = 0;
    tracked->m_memory_m_size = 0;
    tracked->m_chunks_m_size = 0;
    oldData = copier->trackedData;
    if (oldData != 0 && oldData->refCount.weak != 0)
        ReleaseRef(oldData);

    copier->trackedData = 0;
    return resource;
}
}   // namespace ns_Copier_toObject

// @f4 0x1417dfcc0  Havok/common/base/container/pointermap/hkMap.h:243
namespace ns_hkMap_tryInsert_hkDataObject_Handle_hkMapOperations {
typedef uint32_t hkUint32;
typedef hkUint32 hkBool32;



class Dummy;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};


template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    typedef Dummy* Iterator;

    struct Pair
    {
        KEY key;
        VAL val;
    };

    hkBool32 tryInsert(hkMemoryAllocator& alloc, KEY key, VAL val, hkResult& res);

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY>, typename Allocator = hkContainerHeapAllocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
public:
    typedef hkMapBase<KEY, VAL, OPS> ParentType;
    typedef typename ParentType::Iterator Iterator;

    // Inserts or overwrites key, reporting allocation failure in res.
    // src: PC_PDB_2019 0x1417dfcc0
    hkBool32 tryInsert(KEY key, VAL val, hkResult& res)
    {
        return ParentType::tryInsert(Allocator::get(this), key, val, res);
    }
};

template hkBool32 hkMap<hkDataObject_Handle, hkDataObject_Handle>::tryInsert(hkDataObject_Handle key, hkDataObject_Handle val, hkResult& res);
}   // namespace ns_hkMap_tryInsert_hkDataObject_Handle_hkMapOperations

// @f4 0x1417dfd00  Havok/common/base/container/pointermap/hkMap.cxx:124
namespace ns_hkMapBase_tryInsert_hkDataObject_Handle_hkMapOperations {
typedef unsigned int hkBool32;





template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    enum
    {
        NUM_ELEMS_MASK = 0x7fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    struct Pair
    {
        KEY key;
        VAL val;
    };

    hkBool32 insert(hkMemoryAllocator& alloc, KEY key, VAL val);

    // Inserts key/val, first growing the table when it is more than half full; res reports the growth.
    // src: PC_PDB_2019 0x1417dfd00
    hkBool32 tryInsert(hkMemoryAllocator& alloc, KEY key, VAL val, hkResult& res)
    {
        if ((m_numElems & static_cast<int>(NUM_ELEMS_MASK)) * 2 > m_hashMod)
        {
            res = resizeTable(alloc, m_hashMod + m_hashMod + 2);
            if (res.m_enum != HK_SUCCESS)
            {
                return 0;
            }
        }
        else
        {
            res = HK_SUCCESS;
        }
        return insert(alloc, key, val);
    }

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int capacity);

public:
    Pair* m_elem;
    int m_numElems;
    int m_hashMod;
};

template hkBool32 hkMapBase<hkDataObject_Handle, hkDataObject_Handle>::tryInsert(hkMemoryAllocator& alloc, hkDataObject_Handle key, hkDataObject_Handle val, hkResult& res);
}   // namespace ns_hkMapBase_tryInsert_hkDataObject_Handle_hkMapOperations
