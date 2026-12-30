// Functions of Havok/common/serialize/data/dict/hkDataObjectDict in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include "havok_base.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include <windows.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "shared/InternedString.h"
#include "shared/Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object.h"
#include "shared/hkStringMapOperations.h"
#include "shared/Container.h"
#include "types/hkDataArrayImpl.h"
#include "types/hkDataWorld.h"
#include "types/hkDataWorldDict.h"
#include "types/RealArrayView.h"
#include "types/hkDataObjectDict.h"
#include "types/hkDataObjectImpl.h"
#include "types/hkDataClassImpl.h"
#include "types/hkDataRefCounted.h"
#include "types/ArrayOfTuplesImplementation.h"

// @f4 0x1417d4c70  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1663
namespace ns_ArrayOfTuplesImplementation_View_getType {
// src: RTTI (ArrayOfTuplesImplementation::View, virtual function slot 1)

namespace ArrayOfTuplesImplementation {

// The tuple-array accessor held by a View.  Its second virtual slot returns
// the array object.  src: RTTI
class TupleArrayAccess {
public:
    virtual void* First() = 0;
    virtual void* GetArray() = 0;
};

// Header of a tuple array: the element store is kept at +8.  src: RTTI
struct TupleArray {
    char reserved[8];
    void* storage;
};

class View {
public:
    void* GetStorage();

private:
    char reserved[0x10];
    TupleArrayAccess* access;
};

void* View::GetStorage() {
    TupleArray* const array = static_cast<TupleArray*>(access->GetArray());
    return array->storage;
}

} // namespace ArrayOfTuplesImplementation
}   // namespace ns_ArrayOfTuplesImplementation_View_getType

// @f4 0x1417d4c90  Havok/common/serialize/data/dict/hkDataObjectDict.h:91
namespace ns_hkDataWorldDict_getTypeManager {
// src: PC_PDB_2019 0x1417d4c90
class hkTypeManager;
class hkDataWorldDict {
public:
    virtual class hkTypeManager & getTypeManager();
};

class hkTypeManager & hkDataWorldDict::getTypeManager()
{
    return *reinterpret_cast<class hkTypeManager*>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x20);
}
}   // namespace ns_hkDataWorldDict_getTypeManager

// @f4 0x1417d4ca0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1348
namespace ns_VariableIntArrayImplementation_getUnderlyingIntegerSize {
// src: reasoned layout: a flag at +0x18
struct VariableIntArrayImplementation {
    char unk00[0x18];
    int m_arrayType;  // 18
};

// src: reasoned; 8 when the flag is set, else 4 (an element size). Name unknown.
int VariableIntArrayImplementation_getUnderlyingIntegerSize(const VariableIntArrayImplementation* view)
{
    return view->m_arrayType == 0 ? 4 : 8;
}
}   // namespace ns_VariableIntArrayImplementation_getUnderlyingIntegerSize

// @f4 0x1417d4cc0  Havok/common/serialize/data/hkDataObjectImpl.h:125
namespace ns_hkDataArrayImpl_getUnderlyingIntegerSize {
class hkDataArrayImpl
{
public:
    virtual int getUnderlyingIntegerSize() const;
};

// src: PC_PDB_2019 0x1417d4cc0
int hkDataArrayImpl::getUnderlyingIntegerSize() const
{
    return 0;
}
}   // namespace ns_hkDataArrayImpl_getUnderlyingIntegerSize

// @f4 0x1417d4cd0  Havok/common/base/container/pointermap/hkpointermap.h:257
namespace ns_hkPointerMap_hkDataClassDict_int_hkContainerHeapAllocator_getValue {
struct MapStorage
{
    uint8_t unknown000[0x8];
    int32_t value;
    uint8_t unknown00c[0x4];
};

struct PointerMap
{
    MapStorage* storage;
};

int32_t hkPointerMap_hkDataClassDict_int_hkContainerHeapAllocator_getValue(const PointerMap* object, int32_t i)
{
    return object->storage[i].value;
}
}   // namespace ns_hkPointerMap_hkDataClassDict_int_hkContainerHeapAllocator_getValue

// @f4 0x1417d4ce0  Havok/common/base/container/pointermap/hkpointermap.h:257
namespace ns_hkPointerMap_getValue {
struct Table
{
    void** entries;
};

void* hkPointerMap_getValue(Table* table, int i)
{
    return table->entries[i * 2 + 1];
}
}   // namespace ns_hkPointerMap_getValue

// @f4 0x1417d4cf0  Havok/common/serialize/util/hkserializemultimap.h:50
namespace ns_hkSerializeMultiMap_getValue_hkDataObjectDict_2 {
struct Table
{
    void* data;
};

void* hkSerializeMultiMap_getValue_hkDataObjectDict_2(Table* table, int32_t i)
{
    return (uint8_t*)table->data + (int64_t)i * 16;
}
}   // namespace ns_hkSerializeMultiMap_getValue_hkDataObjectDict_2

// @f4 0x1417d4d00  Havok/common/serialize/util/hkserializemultimap.h:50
namespace ns_hkSerializeMultiMap_getValue_hkDataObjectDict {
struct Table
{
    void* data;
};

void* hkSerializeMultiMap_getValue_hkDataObjectDict(Table* table, int32_t i)
{
    return (uint8_t*)table->data + (int64_t)i * 16;
}
}   // namespace ns_hkSerializeMultiMap_getValue_hkDataObjectDict

// @f4 0x1417d4d10  Havok/common/base/container/stringmap/hkstringmap.h:143
namespace ns_hkStringMap_char_hkContainerHeapAllocator_getValue {
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getValue();

void hkStringMap_char_hkContainerHeapAllocator_getValue(void)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getValue();
    return;
}
}   // namespace ns_hkStringMap_char_hkContainerHeapAllocator_getValue

// @f4 0x1417d4d20  Havok/common/base/container/stringmap/hkstringmap.h:143
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getValue();

void hkStringMap_InternedStringRefCounted_hkContainerHeapAllocator_getValue(void)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getValue();
    return;
}

// @f4 0x1417d4d30  Havok/common/base/container/stringmap/hkstringmap.h:143
namespace ns_hkStringMap_hkDataClassDict_hkContainerHeapAllocator_getValue {
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getValue();

void hkStringMap_hkDataClassDict_hkContainerHeapAllocator_getValue(void)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getValue();
    return;
}
}   // namespace ns_hkStringMap_hkDataClassDict_hkContainerHeapAllocator_getValue

// @f4 0x1417d4d40  Havok/common/serialize/data/hkDataObject.inl:28
namespace ns_hkDataClass_getVersion {
struct Object;
struct hkDataClassImpl;

struct Object
{
    hkDataClassImpl* m0; // +0x0
};

struct hkDataClassImpl
{
    virtual void vf0();
    virtual void getWorld();
    virtual void getName();
    virtual void getVersion();
};


void hkDataClass_getVersion(Object* apArg1)
{
    apArg1->m0->getVersion();
}
}   // namespace ns_hkDataClass_getVersion

// @f4 0x1417d4d50  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:452
// src: PC_PDB_2019 0x1417d4d50  virtual int hkDataClassDict::getVersion() const
struct hkDataClassDict_getVersion
{
    uint8_t pad0[0x20];   // 0x00
    int value;                // 0x20
    int get() const;
};

int hkDataClassDict_getVersion::get() const
{
    return value;
}

// @f4 0x1417d4d60  Havok/common/base/container/pointermap/hkpointermap.h:185
void hkMapBase_getWithDefault_uint64(void* a, void* b, int64_t value);

// Forwards with the value widened.
void hkPointerMap_hkDataClassDict_int_hkContainerHeapAllocator_getWithDefault(void* a, void* b, int32_t value)
{
    hkMapBase_getWithDefault_uint64(a, b, value);
}

// @f4 0x1417d4d70  Havok/common/base/container/pointermap/hkpointermap.h:185
namespace ns_hkPointerMap_getWithDefault_hkDataClassDict {
void hkMapBase_getWithDefault_uint64();

void hkPointerMap_getWithDefault_hkDataClassDict(void)
{
    hkMapBase_getWithDefault_uint64();
    return;
}
}   // namespace ns_hkPointerMap_getWithDefault_hkDataClassDict

// @f4 0x1417d4d80  Havok/common/base/container/stringmap/hkstringmap.h:87
void hkCachedHashMap_getWithDefault_hkContainerHeapAllocator();

void hkStringMap_char_hkContainerHeapAllocator_getWithDefault(void)
{
    hkCachedHashMap_getWithDefault_hkContainerHeapAllocator();
    return;
}

// @f4 0x1417d4d90  Havok/common/base/container/stringmap/hkstringmap.h:87
namespace ns_hkStringMap_getWithDefault {
void hkCachedHashMap_getWithDefault_hkContainerHeapAllocator();

void hkStringMap_getWithDefault(void)
{
    hkCachedHashMap_getWithDefault_hkContainerHeapAllocator();
    return;
}
}   // namespace ns_hkStringMap_getWithDefault

// @f4 0x1417d4da0  Havok/common/base/container/stringmap/hkstringmap.h:87
namespace ns_hkStringMap_hkDataClassDict_hkContainerHeapAllocator_getWithDefault {
// src: PC_PDB_2019 0x1417d4da0
class hkDataClassDict;

template <typename Operations, typename Allocator>
class hkCachedHashMap
{
public:
    hkUlong getWithDefault(hkUlong key, hkUlong def) const;
};

template <typename Value, typename Allocator>
class hkStringMap
{
public:
    Value getWithDefault(const char* key, Value def) const;

private:
    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

// src: PC_PDB_2019 0x1417d4da0
template <>
hkDataClassDict* hkStringMap<hkDataClassDict*, hkContainerHeapAllocator>::getWithDefault(
    const char* key, hkDataClassDict* def) const
{
    return reinterpret_cast<hkDataClassDict*>(
        m_map.getWithDefault(reinterpret_cast<hkUlong>(key), reinterpret_cast<hkUlong>(def)));
}
}   // namespace ns_hkStringMap_hkDataClassDict_hkContainerHeapAllocator_getWithDefault

// @f4 0x1417d4db0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1298
namespace ns_BasicArrayImplementation_unsigned_char_getWorld {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* BasicArrayImplementation_unsigned_char_getWorld(UnkObject* self) {
    return self->unk20;
}
}   // namespace ns_BasicArrayImplementation_unsigned_char_getWorld

// @f4 0x1417d4dc0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1298
namespace ns_BasicArrayImplementation_float_getWorld {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* BasicArrayImplementation_float_getWorld(UnkObject* self) {
    return self->unk20;
}
}   // namespace ns_BasicArrayImplementation_float_getWorld

// @f4 0x1417d4dd0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1298
namespace ns_BasicArrayImplementation_char_getWorld {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* BasicArrayImplementation_char_getWorld(UnkObject* self) {
    return self->unk20;
}
}   // namespace ns_BasicArrayImplementation_char_getWorld

// @f4 0x1417d4de0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1298
namespace ns_BasicArrayImplementation_hkDataArrayImpl_getWorld {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* BasicArrayImplementation_hkDataArrayImpl_getWorld(UnkObject* self) {
    return self->unk20;
}
}   // namespace ns_BasicArrayImplementation_hkDataArrayImpl_getWorld

// @f4 0x1417d4df0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1298
namespace ns_BasicArrayImplementation_hkDataObjectImpl_getWorld {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* BasicArrayImplementation_hkDataObjectImpl_getWorld(UnkObject* self) {
    return self->unk20;
}
}   // namespace ns_BasicArrayImplementation_hkDataObjectImpl_getWorld

// @f4 0x1417d4e00  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1804
namespace ns_ArrayOfTuplesImplementation_getWorld {
struct StructArrayStorage;

struct ArrayOfTuplesImplementation {
    const void* dispatch;
    uint64_t arrayType;
    const StructArrayStorage* m_world;

    const StructArrayStorage* ArrayOfTuplesImplementation_getWorld() const;
};

const StructArrayStorage* ArrayOfTuplesImplementation::ArrayOfTuplesImplementation_getWorld() const
{
    return m_world;
}
}   // namespace ns_ArrayOfTuplesImplementation_getWorld

// @f4 0x1417d4e10  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1945

void* RealArrayView_getWorld(const RealArrayView* self) {
    return self->m_world;
}

// @f4 0x1417d4e20  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2638
namespace ns_StructArrayImplementation_getWorld {
class hkDataWorld;
class hkDataWorldDict;
struct StructArrayImplementation {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_memberData_m_data;
    uint64_t unk18;
    uint64_t m_class;
    uint64_t m_type;
    uint64_t unk30;
    hkDataWorldDict* m_world;
};

void* StructArrayImplementation_getWorld(const StructArrayImplementation* self) {
    return self->m_world;
}
}   // namespace ns_StructArrayImplementation_getWorld

// @f4 0x1417d4e30  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1369
namespace ns_VariableIntArrayImplementation_getWorld {
struct VariableIntArrayImplementation {
    uint64_t unk00;
    uint64_t unk08;
    hkDataWorldDict* m_world;
};

void* VariableIntArrayImplementation_getWorld(const VariableIntArrayImplementation* self) {
    return self->m_world;
}
}   // namespace ns_VariableIntArrayImplementation_getWorld

// @f4 0x1417d4e40  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2002
namespace ns_VecArrayImplementation_getWorld {
class hkDataWorld;
class hkDataWorldDict;
struct VecArrayImplementation {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_data_m_data;
    uint64_t unk18;
    hkDataWorldDict* m_world;
};

void* VecArrayImplementation_getWorld(const VecArrayImplementation* self) {
    return self->m_world;
}
}   // namespace ns_VecArrayImplementation_getWorld

// @f4 0x1417d4e50  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1667
namespace ns_ArrayOfTuplesImplementation_View_getWorld {
// ArrayOfTuplesImplementation_View_getWorld: calls virtual function 7 of the object held at +0x10.
// src: reasoned (name unknown)
class ArrayOfTuplesImplementation {
public:
    virtual void Unk00();
    virtual void getType();
    virtual void clear();
    virtual void reserve();
    virtual void setSize();
    virtual void getSize();
    virtual void getClass();
    virtual void getWorld();  // 38
};

struct View {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    ArrayOfTuplesImplementation* inner;  // 10

    void ArrayOfTuplesImplementation_View_getWorld();
};

void View::ArrayOfTuplesImplementation_View_getWorld()
{
    inner->getWorld();
}
}   // namespace ns_ArrayOfTuplesImplementation_View_getWorld

// @f4 0x1417d4e60  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:442
uint64_t hkDataClassDict_getWorld(Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object *object)
{
    return object->unk10;
}

// @f4 0x1417d4e70  Havok/common/base/container/stringmap/hkstringmap.h:75
namespace ns_hkStringMap_hkDataClassDict_hkContainerHeapAllocator_hasKey {
unsigned __int64 hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_findKey(unsigned __int64, unsigned __int64);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned __int64 hkStringMap_hkDataClassDict_hkContainerHeapAllocator_hasKey(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 key)
{
	unsigned __int64 findKey = hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_findKey(auiArg0, key);
	hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(auiArg0, auiArg1, findKey);
	return auiArg1;
}
}   // namespace ns_hkStringMap_hkDataClassDict_hkContainerHeapAllocator_hasKey

// @f4 0x1417d4eb0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2415
namespace ns_StructArrayImplementation_Object_hasMember {
struct _hkDataObject_MemberHandle;
struct hkDataObject_Handle;
struct hkDataClass_MemberInfo;
class hkDataObject_Value;
class hkDataClassImpl;
class hkDataArrayImpl;

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();

protected:
    hkUint16 m_externalCount;
    hkUint16 m_memSize;
    int m_count;
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    virtual hkDataObject_Handle getHandle() const = 0;
    virtual const hkDataClassImpl* getClass() const = 0;
    virtual hkDataObject_Value accessByName(const char* name) = 0;
    virtual unsigned hasMember(const char* name) const = 0;
    virtual int getMemberIterator() const = 0;
    virtual unsigned isValid(int iterator) const = 0;
    virtual int getNextMember(int iterator) const = 0;
    virtual const char* getMemberName(int iterator) const = 0;
    virtual const hkDataObject_Value getMemberValue(int iterator) const = 0;
    virtual hkDataArrayImpl* asArray(const _hkDataObject_MemberHandle* handle) = 0;
    virtual const char* asString(const _hkDataObject_MemberHandle* handle) = 0;
    virtual hkInt64 asInt(const _hkDataObject_MemberHandle* handle) = 0;
    virtual hkDataObjectImpl* asObject(const _hkDataObject_MemberHandle* handle) = 0;
    virtual const hkReal* asVec(const _hkDataObject_MemberHandle* handle, int size) = 0;
    virtual hkReal asReal(const _hkDataObject_MemberHandle* handle) = 0;
    virtual void assign(const _hkDataObject_MemberHandle* handle, hkInt64 value) = 0;
    virtual void assign(const _hkDataObject_MemberHandle* handle, int value) = 0;
    virtual void assign(const _hkDataObject_MemberHandle* handle, const hkReal* value, int size) = 0;
    virtual void assign(const _hkDataObject_MemberHandle* handle, hkHalf value) = 0;
    virtual void assign(const _hkDataObject_MemberHandle* handle, hkReal value) = 0;
    virtual void assign(const _hkDataObject_MemberHandle* handle, const char* value) = 0;
    virtual void assign(const _hkDataObject_MemberHandle* handle, hkDataArrayImpl* value) = 0;
    virtual void assign(const _hkDataObject_MemberHandle* handle, hkDataObjectImpl* value) = 0;
    virtual void assign(const _hkDataObject_MemberHandle* handle, const hkDataObject_Value& value) = 0;
    virtual void getMemberInfo(const _hkDataObject_MemberHandle* handle, hkDataClass_MemberInfo& info) = 0;
    virtual unsigned isSet(const _hkDataObject_MemberHandle* handle) = 0;
    virtual unsigned createdDuringPatching() const = 0;
    virtual void destroy() = 0;
    virtual void destroyMember(const char* name) = 0;
    virtual void getAllMemberHandles(hkArrayBase<const _hkDataObject_MemberHandle*>& handles) const = 0;
};

namespace
{
struct InternedString
{
    const char* m_string;
};
}

class hkDataArrayImpl : public hkDataRefCounted
{};

struct StructArrayImplementation : hkDataArrayImpl
{
    struct Object : hkDataObjectImpl
    {
        virtual unsigned hasMember(const char* name) const;
        virtual InternedString internString(const char* name) const;

        StructArrayImplementation* m_array;
    };

    struct Member
    {
        InternedString m_name;
        hkDataArrayImpl* m_values;
    };

    hkArrayBase<Member> m_members;
};

// src: PC_PDB_2019 0x1417d4eb0
unsigned StructArrayImplementation::Object::hasMember(const char* name) const
{
    const InternedString internedMemberName = internString(name);
    for (int i = 0; i < m_array->m_members.getSize(); ++i)
    {
        if (internedMemberName.m_string == m_array->m_members[i].m_name.m_string)
            return 1;
    }
    return 0;
}
}   // namespace ns_StructArrayImplementation_Object_hasMember

// @f4 0x1417d4f10  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1015
namespace ns_hkDataObjectDict_hasMember_char {
struct hkDataWorldDict
{
    uint64_t unk00;
    uint64_t unk08;
    void* m_tracker;
};

struct hkDataClassDict
{
    uint64_t unk00;
    uint64_t unk08;
    hkDataWorldDict* m_world;
};

struct hkDataObjectDict
{
    uint64_t unk00;
    uint64_t unk08;
    hkDataClassDict* m_class;
};


void* hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(Container* container, void* key, void* unused);
void* hkString_strDup(void* key);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(Container* container, void* key, void* value);
void hkDataObjectDict_hasMember_InternedString(hkDataObjectDict* outer, void* value);

void hkDataObjectDict_hasMember_char(hkDataObjectDict* outer, void* name)
{
    hkDataClassDict* middle = outer->m_class;
    hkDataWorldDict* inner = middle->m_world;
    Container* container = (Container*)inner->m_tracker;

    void* value;
    if (name != 0)
    {
        value = hkCachedHashMap_getWithDefault_hkContainerHeapAllocator((Container*)((uint8_t*)container + 0x78), name, 0);
        if (value == 0)
        {
            void* created = hkString_strDup(name);
            value = created;
            hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert((Container*)((uint8_t*)container + 0x78), created, created);
        }
    }
    else
    {
        value = 0;
    }

    hkDataObjectDict_hasMember_InternedString(outer, value);
}
}   // namespace ns_hkDataObjectDict_hasMember_char

// @f4 0x1417d4ff0  Havok/common/serialize/util/hkserializemultimap.inl:33
namespace ns_hkSerializeMultiMap_insert_hkDataClassDict_hkPointerMap {
struct hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// Open-addressing pointer map: key -> chain head index.
struct IndexMap {
    void* elem;
    int numElems;
    int hashMod;

    uint64_t hkMapBase_getWithDefault_uint64(uint64_t key, uint64_t defaultValue) const;
    int hkMapBase_insert_uint64(hkMemoryAllocator* allocator, uint64_t key, uint64_t value);
};

// One value in a key's chain; next is the index of the following value or -1.
struct ChainValue {
    uint64_t value;
    int next;
};

// A multi-map: each key owns a linked chain of values stored in one array.
struct MultiMap {
    ChainValue* valueChain;
    int size;
    int capacityAndFlags;
    IndexMap indexMap;
    int freeChainStart;

    int hkSerializeMultiMap_getFreeIndex_hkDataObjectDict_2();
    int hkSerializeMultiMap_insert_hkDataClassDict_hkPointerMap(uint64_t key, const uint64_t& value);
};

// Adds value to the front of key's chain.
int MultiMap::hkSerializeMultiMap_insert_hkDataClassDict_hkPointerMap(uint64_t k, const uint64_t& value)
{
    int next = static_cast<int>(indexMap.hkMapBase_getWithDefault_uint64(k, static_cast<uint64_t>(-1)));
    int index = hkSerializeMultiMap_getFreeIndex_hkDataObjectDict_2();
    ChainValue& entry = valueChain[index];
    entry.value = value;
    entry.next = next;
    return indexMap.hkMapBase_insert_uint64(&hkContainerHeapAllocator_s_alloc, k, index);
}
}   // namespace ns_hkSerializeMultiMap_insert_hkDataClassDict_hkPointerMap

// @f4 0x1417d5070  Havok/common/serialize/util/hkserializemultimap.inl:33
namespace ns_hkSerializeMultiMap_insert_hkDataObjectDict {
// hkSerializeMultiMap<hkDataClassDict*,hkDataObjectDict*,hkPointerMap<...> >::insert  // src: PDB 1.10.155

typedef uint64_t hkUint64;
typedef uint32_t hkResult;

class hkDataClassDict;

class hkMemoryAllocator
{
};


extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


template <typename KEY, typename VALUE, typename OPS>
class hkMapBase
{
public:
	VALUE getWithDefault(KEY key, VALUE defaultValue) const;
	hkResult insert(hkMemoryAllocator& allocator, KEY key, VALUE value);
};

template <typename KEY, typename VALUE, typename ALLOCATOR>
class hkPointerMap : public hkMapBase<hkUint64, hkUint64, hkMapOperations<hkUint64> >
{
public:
	typedef hkMapBase<hkUint64, hkUint64, hkMapOperations<hkUint64> > Base;

	hkUint64 getWithDefault(KEY key, VALUE defaultValue) const
	{
		return Base::getWithDefault((hkUint64)key, (hkUint64)defaultValue);
	}

	hkResult insert(hkMemoryAllocator& allocator, KEY key, VALUE value)
	{
		return Base::insert(allocator, (hkUint64)key, (hkUint64)value);
	}
};


template <typename KEY, typename VALUE, typename MAP>
class hkSerializeMultiMap
{
public:
	struct Pair
	{
		VALUE m_value;
		int m_next;
	};

	hkResult insert(KEY key, VALUE& value);

protected:
	int getFreeIndex();

	hkArray<Pair> m_pairs;
	MAP m_map;
};

template <typename KEY, typename VALUE, typename MAP>
hkResult hkSerializeMultiMap<KEY, VALUE, MAP>::insert(KEY key, VALUE& value)
{
	hkUint64 next = m_map.getWithDefault(key, -1);
	int nextIndex = (int)next;
	int index = getFreeIndex();
	Pair& pair = m_pairs[index];
	pair.m_value = value;
	pair.m_next = nextIndex;
	hkResult result = m_map.insert(hkContainerHeapAllocator_s_alloc, key, index);
	return result;
}

typedef hkPointerMap<hkDataClassDict*, int, hkContainerHeapAllocator> hkDataClassDictMap;
typedef hkSerializeMultiMap<hkDataClassDict*, hkDataObjectDict*, hkDataClassDictMap> hkDataClassMultiMap;

template hkResult hkSerializeMultiMap<hkDataClassDict*, hkDataObjectDict*, hkDataClassDictMap>::insert(hkDataClassDict*, hkDataObjectDict*&);
}   // namespace ns_hkSerializeMultiMap_insert_hkDataObjectDict

// @f4 0x1417d5120  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2474
namespace ns_StructArrayImplementation_Object_intern {
struct Object;
struct StructArrayImplementation;
struct hkDataClassDict;
struct hkDataWorldDict;

struct Object
{
	char pad00[0x10];
	StructArrayImplementation* p10;
};

struct StructArrayImplementation
{
	char pad00[0x20];
	hkDataClassDict* p20;
};

struct hkDataClassDict
{
	char pad00[0x10];
	hkDataWorldDict* p10;
};

struct hkDataWorldDict
{
	char pad00[0x10];
	unsigned __int64 u10;
};

void hkDataWorldDict_ObjectTracker_intern(unsigned __int64);

unsigned __int64 StructArrayImplementation_Object_intern(Object* apThis, unsigned __int64 auiArg1)
{
	hkDataWorldDict_ObjectTracker_intern(apThis->p10->p20->p10->u10);
	return auiArg1;
}
}   // namespace ns_StructArrayImplementation_Object_intern

// @f4 0x1417d5150  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:3172
namespace ns_hkDataWorldDict_ObjectTracker_intern {
struct StringTable
{
    void* entries;
};

struct ObjectTracker
{
    uint8_t poolState[0x78];
    StringTable strings;

    InternedString* hkDataWorldDict_ObjectTracker_intern(InternedString* result, const char* text);
};

const char* hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(StringTable* strings, const char* key, const char* fallback);
char* hkString_strDup(const char* text);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(StringTable* strings, const char* key, const char* value);

InternedString* ObjectTracker::hkDataWorldDict_ObjectTracker_intern(InternedString* result, const char* sin)
{
    if (sin)
    {
        const char* interned = hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(&strings, sin, 0);
        if (!interned)
        {
            interned = hkString_strDup(sin);
            hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(&strings, interned, interned);
        }
        result->text = interned;
    }
    else
    {
        result->text = 0;
    }
    return result;
}
}   // namespace ns_hkDataWorldDict_ObjectTracker_intern

// @f4 0x1417d51e0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2209
namespace ns_StructArrayImplementation_intern {
struct StructArrayImplementation;
struct hkDataClassDict;
struct hkDataWorldDict;

struct StructArrayImplementation
{
	char pad00[0x20];
	hkDataClassDict* m_class;
    unsigned __int64 intern(unsigned __int64 auiArg1);
};

struct hkDataClassDict
{
	char pad00[0x10];
	hkDataWorldDict* m_world;
};

struct hkDataWorldDict
{
	char pad00[0x10];
	unsigned __int64 m_tracker;
};

void hkDataWorldDict_ObjectTracker_intern(unsigned __int64);

unsigned __int64 StructArrayImplementation::intern(unsigned __int64 auiArg1)
{
	hkDataWorldDict_ObjectTracker_intern(m_class->m_world->m_tracker);
	return auiArg1;
}
}   // namespace ns_StructArrayImplementation_intern

// @f4 0x1417d5210  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:360
namespace ns_hkDataClassDict_intern {
struct hkDataWorldDict {
    void* unk00;   // 00
    void* unk08;   // 08
    void* m_tracker;    // 10
};

struct hkDataClassDict {
    void* unk00;             // 00
    void* unk08;             // 08
    hkDataWorldDict* m_world;  // 10
    void* intern(void* result) const;
};

void hkDataWorldDict_ObjectTracker_intern(void* data, void* result);

// src: reasoned; hkDataWorldDict_ObjectTracker_intern on the inner object +0x10 data into *result; returns result. Name unknown.
void* hkDataClassDict::intern(void* result) const
{
    hkDataWorldDict_ObjectTracker_intern(m_world->m_tracker, result);
    return result;
}
}   // namespace ns_hkDataClassDict_intern

// @f4 0x1417d5230  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:876
namespace ns_hkDataObjectDict_intern {
struct hkDataObjectDict;
struct hkDataClassDict;
struct hkDataWorldDict;

struct hkDataObjectDict
{
	char pad00[0x10];
	hkDataClassDict* p10;
    unsigned __int64 intern(unsigned __int64 auiArg1);
};

struct hkDataClassDict
{
	char pad00[0x10];
	hkDataWorldDict* p10;
};

struct hkDataWorldDict
{
	char pad00[0x10];
	unsigned __int64 u10;
};

void hkDataWorldDict_ObjectTracker_intern(unsigned __int64);

unsigned __int64 hkDataObjectDict::intern(unsigned __int64 auiArg1)
{
	hkDataWorldDict_ObjectTracker_intern(p10->p10->u10);
	return auiArg1;
}
}   // namespace ns_hkDataObjectDict_intern

// @f4 0x1417d5260  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:3190
namespace ns_hkDataWorldDict_ObjectTracker_internClassNameHandle {
// src: PC_PDB_2019 0x1417d5260

extern "C" void InternedStringHandle_ctor_hkDataObjectDict_2(void* sret);
extern "C" uint64_t hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(void* map, uint64_t key, uint64_t def);
extern "C" void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(void* map, uint64_t key, uint64_t value);
extern "C" char* hkString_strDup(char const* str);
extern "C" void* InternedStringRefCounted_vftable[];

struct RefCounted {
    void* vtable;
    union {
        uint32_t both;
        struct { uint16_t refCount; uint16_t memSize; } parts;
    } count;
    uint8_t pad[4];
    char* string;
};
struct Handle {
    void* object;
    uint64_t pad;
    Handle() { InternedStringHandle_ctor_hkDataObjectDict_2(this); }
};
struct ObjectTracker {
    uint8_t pad00[0x78];
    uint8_t m_interns[0x18];
    uint8_t m_internedClassNames[0x18];
    uint8_t m_arraysFromClass[0x10];
    Handle internClassNameHandle(char const* sin);
};

static inline void addref(RefCounted* o) {
    if (o->count.parts.memSize != 0) {
        long* word = (long*)&o->count.both;
        long oldv, newv;
        do {
            oldv = *word;
            newv = (oldv & 0xffff0000) | ((oldv + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newv, oldv) != oldv);
    }
}
static inline void releaseref(RefCounted* o) {
    if (o->count.parts.memSize != 0) {
        long* word = (long*)&o->count.both;
        long oldv, newv;
        do {
            oldv = *word;
            newv = (oldv & 0xffff0000) | ((oldv - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newv, oldv) != oldv);
        if ((newv & 0xffff) == 0) {
            void** vt = (void**)o->vtable;
            void (__fastcall* destroy)(void*) = (void (__fastcall*)(void*))vt[3];
            destroy(o);
        }
    }
}

Handle ObjectTracker::internClassNameHandle(char const* sin)
{
    Handle result;
    if (sin == 0) return result;
    void* names = &m_internedClassNames;
    RefCounted* obj = (RefCounted*)hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(names, (uint64_t)sin, 0);
    if (obj == 0) {
        hkMemoryRouter* router = hkMemoryRouter::getInstancePtr();
        RefCounted* allocd = (RefCounted*)router->heap().blockAlloc(0x18);
        obj = allocd;
        if (obj != 0) {
            void* interns = &m_interns;
            char* s = (char*)hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(interns, (uint64_t)sin, 0);
            if (s == 0) {
                s = hkString_strDup(sin);
                hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(interns, (uint64_t)s, (uint64_t)s);
            }
            obj->count.both = 0xffff0001u;
            obj->vtable = InternedStringRefCounted_vftable;
            obj->string = s;
        } else {
            obj = 0;
        }
        hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(names, (uint64_t)obj->string, (uint64_t)obj);
    }
    addref(obj);
    if (result.object != 0) releaseref((RefCounted*)result.object);
    result.object = obj;
    return result;
}
}   // namespace ns_hkDataWorldDict_ObjectTracker_internClassNameHandle

// @f4 0x1417d53b0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:365
namespace ns_hkDataClassDict_internClassNameHandle {
struct hkDataWorldDict {
    void* unk00;   // 00
    void* unk08;   // 08
    void* m_tracker;    // 10
};

struct hkDataClassDict {
    void* unk00;             // 00
    void* unk08;             // 08
    hkDataWorldDict* m_world;  // 10
    void* internClassNameHandle(void* result) const;
};

void hkDataWorldDict_ObjectTracker_internClassNameHandle(void* data, void* result);

// src: reasoned; hkDataWorldDict_ObjectTracker_internClassNameHandle on the inner object +0x10 data into *result; returns result. Name unknown.
void* hkDataClassDict::internClassNameHandle(void* result) const
{
    hkDataWorldDict_ObjectTracker_internClassNameHandle(m_world->m_tracker, result);
    return result;
}
}   // namespace ns_hkDataClassDict_internClassNameHandle

// @f4 0x1417d5450  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2427
namespace ns_StructArrayImplementation_Object_isSet {
// A 16-byte slot in the array of struct objects; only the first pointer is
// inspected by the lookup.
struct MemberData {
    void* key;
    void* value;
};

// The array header reached from the object: data pointer then element count.
struct StructArrayImplementation {
    void* allocator;
    void* reserved;
    MemberData* m_memberData_m_data;
    int32_t m_memberData_m_size;
};

// StructArrayImplementation::Object, virtual slot 26: linear search for a key.
struct Object {
    void* reserved0;
    void* reserved1;
    StructArrayImplementation* m_impl;
};

int StructArrayImplementation_Object_isSet(Object* thisPtr, void** handle)
{
    StructArrayImplementation* header = thisPtr->m_impl;
    int64_t index = 0;
    int64_t count = header->m_memberData_m_size;
    if (count <= 0)
        return false;

    void* key = *handle;
    MemberData* entry = header->m_memberData_m_data;
    do {
        if (key == entry->key)
            return true;
        ++index;
        ++entry;
    } while (index < count);
    return false;
}
}   // namespace ns_StructArrayImplementation_Object_isSet

// @f4 0x1417d5480  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1020
namespace ns_hkDataObjectDict_isSet {
struct _hkDataObject_MemberHandle
{
    void* field00;
    uint64_t field08;
    int64_t field10;
    void* field18;
};

struct hkDataObjectDictMemberData
{
    void* field00;
    uint64_t field08;
};

struct LocalHkDataObjectDict
{
    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    hkDataObjectDictMemberData* field18;
    int field20;
    uint32_t field24;
    uint32_t field28;
};

class hkDataObjectDict
{
public:
    // src: PC_PDB_2019 0x1417d5480
    virtual unsigned int isSet(_hkDataObject_MemberHandle const* handle);
};

unsigned int hkDataObjectDict::isSet(_hkDataObject_MemberHandle const* handle)
{
    _hkDataObject_MemberHandle const* memberHandle = handle;
    LocalHkDataObjectDict* obj = reinterpret_cast<LocalHkDataObjectDict*>(this);
    if (memberHandle->field18)
        return 1;

    uint64_t index = 0;
    int64_t count = static_cast<int32_t>((obj->field20));
    if (count > 0)
    {
        void* key = memberHandle->field00;
        hkDataObjectDictMemberData* members;
        members = obj->field18;
        do
        {
            if (members->field00 == key)
                return 1;
            ++index;
            members = reinterpret_cast<hkDataObjectDictMemberData*>(reinterpret_cast<int8_t*>(members) + 0x10);
        } while (static_cast<int64_t>(index) < count);
    }
    return 0;
}
}   // namespace ns_hkDataObjectDict_isSet

// @f4 0x1417d54c0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:462
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkDataClassDict_isSuperClass {
// src: PDB facts layouts (hkDataObjectDict.cpp:462-474, PDB lines); shape follows the 2014 SDK-era design (InternedString value type, tracker intern)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

template<class T0, class T1> class hkCachedHashMap
{
public:
    unsigned __int64 getWithDefault(unsigned __int64 key, unsigned __int64 def) const;
    void insert(unsigned __int64 key, unsigned __int64 val);
    void* m_elem; int m_numElems; int m_hashMod; T0 m_ops;
};
extern "C" char* hkString_strDup(char const* src);   // hkString::strDup

struct InternedString
{
    InternedString() : m_cachedString(0) {}
    explicit InternedString(const char* s) : m_cachedString(s) {}
    const char* getString() const { return m_cachedString; }
    const char* m_cachedString;
};

class hkDataRefCounted { public: virtual ~hkDataRefCounted(); unsigned int m_memSizeAndExternalCount; int m_count; };
class hkDataClassImpl : public hkDataRefCounted
{
public:
    virtual void getWorld();
    virtual const char* getName() const;
    virtual void getVersion();
    virtual hkDataClassImpl* getSuperClass() const;
};
struct ObjectTracker
{
    char pad[0x78]; hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_interns;
    InternedString intern(const char* sin)
    {
        if (sin != 0)
        {
            char* s = (char*)m_interns.getWithDefault((unsigned __int64)sin, 0);
            if (s == 0)
            {
                s = hkString_strDup(sin);
                m_interns.insert((unsigned __int64)s, (unsigned __int64)s);
            }
            return InternedString(s);
        }
        else
        {
            return InternedString();
        }
    }
};
class hkDataWorldDict { public: virtual ~hkDataWorldDict(); virtual void a(); char pad[8]; ObjectTracker* m_tracker; };
struct InternedStringRefCounted { char pad[0x10]; const char* m_str; const char* getString() const { return m_str; } };
class hkDataClassDict : public hkDataClassImpl
{
public:
    hkDataWorldDict* m_world;               // 0x10
    InternedStringRefCounted* m_name;      // 0x18
    InternedString intern(const char* in) const { return m_world->m_tracker->intern(in); }
    virtual hkBool isSuperClass(const hkDataClassImpl* k) const;
};

hkBool hkDataClassDict::isSuperClass(const hkDataClassImpl* k) const
{
    const hkDataClassImpl* c = k;
    while (c)
    {
        InternedString internedClassName = intern(c->getName());
        if (internedClassName.getString() == m_name->getString())
        {
            return true;
        }
        c = c->getSuperClass();
    }
    return false;
}
}   // namespace ns_hkDataClassDict_isSuperClass
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417d55b0  Havok/common/base/container/stringmap/hkstringmap.h:161
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(void*, void*);

void* hkStringMap_char_hkContainerHeapAllocator_isValid(void* apArg1, void* apArg2)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(apArg1, apArg2);
    return apArg2;
}

// @f4 0x1417d55d0  Havok/common/base/container/stringmap/hkstringmap.h:161
namespace ns_hkStringMap_InternedStringRefCounted_hkContainerHeapAllocator_isValid {
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(void*, void*);

void* hkStringMap_InternedStringRefCounted_hkContainerHeapAllocator_isValid(void* apArg1, void* apArg2)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_hkStringMap_InternedStringRefCounted_hkContainerHeapAllocator_isValid

// @f4 0x1417d55f0  Havok/common/base/container/stringmap/hkstringmap.h:161
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(void*, void*);

void* hkStringMap_hkDataClassDict_hkContainerHeapAllocator_isValid(void* apArg1, void* apArg2)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(apArg1, apArg2);
    return apArg2;
}

// @f4 0x1417d5610  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2453
namespace ns_StructArrayImplementation_Object_isValid {
struct Inner {
    char unk00[0x18];
    int count;  // 18
};

struct Object {
    void* unk00;             // 00
    void* unk08;             // 08
    Inner* m_impl;  // 10
};

// src: reasoned; 1 when the index is below the inner count. Name unknown.
int StructArrayImplementation_Object_isValid(const Object* view, int it)
{
    return it < view->m_impl->count;
}
}   // namespace ns_StructArrayImplementation_Object_isValid

// @f4 0x1417d5620  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:849
namespace ns_hkDataObjectDict_isValid {
class hkDataClassDict;


template <typename T>
class hkArrayBase
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkDataObjectDict : public hkDataObjectImpl
{
public:
    struct MemberData;

    virtual unsigned int isValid(int it) const;

    const hkDataClassDict* m_class;
    hkArrayBase<MemberData> m_memberData;
    unsigned int m_createdDuringPatching;
};

// src: PC_PDB_2019 0x1417d5620
// A member iterator is valid while it indexes one of the stored members.
unsigned int hkDataObjectDict::isValid(int it) const
{
    return it < m_memberData.m_size;
}
}   // namespace ns_hkDataObjectDict_isValid

// @f4 0x1417d5630  Havok/common/serialize/typemanager/hkTypeManager.h:146
// src: reasoned; writes whether the first 32-bit value is 1 to *result and returns result. Name unknown.
bool* hkTypeManager_Type_isVoid(const int* value, bool* result)
{
    *result = *value == 1;
    return result;
}

// @f4 0x1417d5640  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkDataClassDict_hkContainerHeapAllocator_pushBack {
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
}   // namespace ns_hkArray_hkDataClassDict_hkContainerHeapAllocator_pushBack

// @f4 0x1417d56a0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkDataObjectDict_hkContainerHeapAllocator_pushBack {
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
}   // namespace ns_hkArray_hkDataObjectDict_hkContainerHeapAllocator_pushBack

// @f4 0x1417d5700  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkDataObjectImpl_hkContainerTempAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerTempAllocator_s_alloc;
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
}   // namespace ns_hkArray_hkDataObjectImpl_hkContainerTempAllocator_pushBack

// @f4 0x1417d57a0  Havok/common/base/container/pointermap/hkpointermap.h:209
void hkMapBase_remove_uint64_hkMapOperations(void*, void*);

void* hkPointerMap_hkDataArrayImpl_int_hkContainerHeapAllocator_remove(void* apArg1, void* apArg2)
{
    hkMapBase_remove_uint64_hkMapOperations(apArg1, apArg2);
    return apArg2;
}

// @f4 0x1417d57d0  Havok/common/base/container/stringmap/hkstringmap.h:112
namespace ns_hkStringMap_InternedStringRefCounted_hkContainerHeapAllocator_remove {
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_remove_uint64(void*, void*);

void* hkStringMap_InternedStringRefCounted_hkContainerHeapAllocator_remove(void* apArg1, void* apArg2)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_remove_uint64(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_hkStringMap_InternedStringRefCounted_hkContainerHeapAllocator_remove

// @f4 0x1417d57f0  Havok/common/base/container/stringmap/hkstringmap.h:112
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_remove_uint64(void*, void*);

void* hkStringMap_hkDataClassDict_hkContainerHeapAllocator_remove(void* apArg1, void* apArg2)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_remove_uint64(apArg1, apArg2);
    return apArg2;
}

// @f4 0x1417d5900  Havok/common/serialize/util/hkserializemultimap.inl:76
namespace ns_hkSerializeMultiMap_removeByIndex_hkDataObjectDict_2 {
typedef unsigned __int64 hkUlong;

class Dummy;







template<typename K, typename V, typename M>
class hkSerializeMultiMap
{
public:
    struct Value
    {
        V   value;
        int next;
    };

    // Unlinks the value at index from the chain of key, recycling a slot. Returns the index that now
    // holds the element which followed it, or -1 when it was the last one.
    // src: PC_PDB_2019 0x1417d5900
    int removeByIndex(K key, int removeIndex)
    {
        int next = m_valueChain[removeIndex].next;
        int freed = next;
        if (next != -1)
        {
            // pull the following element into this slot and recycle its slot instead
            m_valueChain[removeIndex] = m_valueChain[next];
            next = removeIndex;
        }
        else
        {
            typename M::Iterator it = m_indexMap.findKey(key);
            int head = m_indexMap.getValue(it);
            if (head == removeIndex)
            {
                m_indexMap.setValue(it, -1);
                freed = removeIndex;
            }
            else if (m_valueChain[head].next == removeIndex)
            {
                m_valueChain[head].next = -1;
                freed = removeIndex;
            }
            else
            {
                // the chain has three or more links: move the head's value here and drop the head
                m_indexMap.setValue(it, m_valueChain[head].next);
                m_valueChain[removeIndex].value = m_valueChain[head].value;
                freed = head;
            }
        }
        m_valueChain[freed].next = m_freeChainStart;
        m_freeChainStart = freed;
        return next;
    }

    hkArray<Value, hkContainerHeapAllocator> m_valueChain;
    M m_indexMap;
    int m_freeChainStart;
};

class hkDataClassDict;

template int hkSerializeMultiMap<hkDataClassDict*, hkDataClassDict*, hkPointerMap<hkDataClassDict*, int, hkContainerHeapAllocator> >::removeByIndex(hkDataClassDict* key, int index);
}   // namespace ns_hkSerializeMultiMap_removeByIndex_hkDataObjectDict_2

// @f4 0x1417d59e0  Havok/common/serialize/util/hkserializemultimap.inl:76
namespace ns_hkSerializeMultiMap_removeByIndex_hkDataObjectDict {
struct Bucket { uint64_t key; int64_t value; };
struct Node { uint64_t data; int next; int pad; };

struct BucketMap { Bucket* data; };

int hkMapBase_findKey_uint64(BucketMap* map, void* key);

class Table
{
public:
    Node* nodes;      // 0x00
    uint64_t pad08;
    BucketMap map;    // 0x10
    uint64_t pad18;
    int freeHead;               // 0x20

    int hkSerializeMultiMap_removeByIndex_hkDataObjectDict(void* key, int index);
};

int Table::hkSerializeMultiMap_removeByIndex_hkDataObjectDict(void* key, int removeIndex)
{
    Node* node = &nodes[removeIndex];
    int result = node->next;
    int slot = result;
    if (result != -1) {
        *node = nodes[result];
        result = removeIndex;
    } else {
        int b = hkMapBase_findKey_uint64(&map, key);
        Bucket* bucket = &map.data[b];
        slot = (int)bucket->value;
        if (slot == removeIndex) {
            bucket->value = -1;
            slot = removeIndex;
        } else {
            Node* prev = &nodes[slot];
            int prevNext = prev->next;
            if (prevNext == removeIndex) {
                prev->next = -1;
                slot = removeIndex;
            } else {
                bucket->value = prevNext;
                nodes[removeIndex].data = nodes[slot].data;
            }
        }
    }
    nodes[slot].next = freeHead;
    freeHead = slot;
    return result;
}
}   // namespace ns_hkSerializeMultiMap_removeByIndex_hkDataObjectDict

// @f4 0x1417d5ac0  Havok/common/serialize/util/hkserializemultimap.inl:131
namespace ns_hkSerializeMultiMap_removeByValue {
struct TableEntry
{
    void* key;
    int32_t next;
    int32_t unk0C;
};

struct TableOwner
{
    TableEntry* entries;
};

struct KeyRecord
{
    void* key;
};

int32_t hkSerializeMultiMap_getFirstIndex_hkDataClassDict_hkPointerMap(TableOwner* owner, void* key);
void hkSerializeMultiMap_removeByIndex_hkDataObjectDict_2(TableOwner* owner, void* argument, int32_t index);

// Looks up the chain head for the argument, walks the chain for the record's key and applies that entry.
void hkSerializeMultiMap_removeByValue(TableOwner* owner, void* argument, KeyRecord* v)
{
    int32_t index = hkSerializeMultiMap_getFirstIndex_hkDataClassDict_hkPointerMap(owner, argument);
    if (index != -1)
    {
        void* key = v->key;
        TableEntry* entries = owner->entries;
        do
        {
            if (entries[index].key == key)
            {
                hkSerializeMultiMap_removeByIndex_hkDataObjectDict_2(owner, argument, index);
                return;
            }
            index = entries[index].next;
        } while (index != -1);
    }
}
}   // namespace ns_hkSerializeMultiMap_removeByValue

// @f4 0x1417d5b40  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2995
namespace ns_hkDataWorldDict_ObjectTracker_removeClassContent {
// src: RTTI for the data dictionary, stream and allocator types.
// src: Reasoned names for the dictionary member layouts and operations.
class hkDataClassImpl {
public:
    virtual ~hkDataClassImpl();
    virtual hkDataClassImpl* getParent() const;
    virtual const char* getName() const;
};

class hkDataObjectImpl {
public:
    virtual ~hkDataObjectImpl();
    virtual const void* getHandle() const;
    virtual hkDataClassImpl* getClass() const;

    int getExternalReferenceCount() const
    {
        return externalReferenceCount;
    }

    unsigned int externalReferenceCount : 16;
    int referenceCount;
};

struct ClassNameMap {
    void* entries;
    int size;
    int hashMask;
    void* stringStorage;
};

template <class T>
struct DictionaryMultiMap {
    struct Entry {
        T* value;
        int next;
    };

    Entry* entries;
    int size;
    int capacityAndFlags;
    void* keyEntries;
    int keyCount;
    int keyMask;
    int firstFree;
};


struct ObjectArray {
    hkDataObjectImpl** data;
    int size;
    int capacityAndFlags;

    enum {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE = (-2147483647 - 1)
    };
};

struct LocalObjectArray : ObjectArray {
    hkDataObjectImpl** localMemory;
    int initialCapacity;
};

struct hkLifoAllocator {
    void* vtable;
    void* slabAllocator;
    int slabSize;
    char* cursor;
    char* end;
    char* firstNonLifoEnd;
};

class hkStreamWriter;
struct hkOstream {
    void* vtable;
    int referenceState;
    hkStreamWriter* writer;
    void* writerStorage;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;
extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
extern const char str_is_about_to_be_removed_and_all_reference[];
extern const char str_from_outside_the_world_and_it_will_lead[];

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern const char* hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(const ClassNameMap* names, const char* name, const char* fallback);
extern int hkSerializeMultiMap_getFirstIndex_hkDataClassDict_hkPointerMap(const DictionaryMultiMap<hkDataClassImpl>* classes, hkDataClassImpl* parent);
extern int hkSerializeMultiMap_getFirstIndex_hkDataObjectDict(const DictionaryMultiMap<hkDataObjectImpl>* objects, const char* name);
extern void hkSerializeMultiMap_removeKey_hkDataObjectDict(DictionaryMultiMap<hkDataObjectImpl>* objects, const char* name);
extern void hkDataObjectDict_selfDestruct(hkDataObjectImpl* object);
extern char* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* allocator, int bytes);
extern void hkLifoAllocator_slowBlockFree(hkLifoAllocator* allocator, char* memory, int bytes);
extern void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, ObjectArray* array, int elementSize);
extern void hkErrStream_ctor(hkOstream* stream, char* buffer, int capacity);
extern void hkErrStream_dtor(hkOstream* stream);
extern hkOstream& hkOstream_operator_shl_char_2(hkOstream& stream, const char* text);
extern hkOstream& hkOstream_operator_shl_int(hkOstream& stream, int value);
extern void hkError_messageWarning(int id, const char* message, const char* file, int line);

class hkDataWorldDict {
public:
    virtual ~hkDataWorldDict();
    void removeClass(hkDataClassImpl* dataClass);

private:
    ClassNameMap classNames;
    DictionaryMultiMap<hkDataClassImpl> subclasses;
    hkDataObjectImpl* worldObject;
    DictionaryMultiMap<hkDataObjectImpl> classObjects;
};

// src: Reasoned name from recursively removing a class's subclasses and instances.
void hkDataWorldDict::removeClass(hkDataClassImpl* klass)
{
    const char* name = klass->getName();
    const char* classKey = name ? hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(&classNames, name, 0) : 0;

    for (int index = hkSerializeMultiMap_getFirstIndex_hkDataClassDict_hkPointerMap(&subclasses, klass); index != -1;
         index = subclasses.entries[index].next) {
        removeClass(subclasses.entries[index].value);
    }

    DictionaryMultiMap<hkDataObjectImpl>& objects = classObjects;
    int index = hkSerializeMultiMap_getFirstIndex_hkDataObjectDict(&objects, classKey);
    if (index == -1) {
        return;
    }

    LocalObjectArray objs;
    objs.data = 0;
    objs.size = 0;
    objs.capacityAndFlags = ObjectArray::DONT_DEALLOCATE;
    const int initialCapacity = 512;
    objs.initialCapacity = initialCapacity;
    hkLifoAllocator* stack = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    char* memory = stack->cursor;
    char* next = memory + initialCapacity * sizeof(hkDataObjectImpl*);
    if (stack->slabSize >= initialCapacity * static_cast<int>(sizeof(hkDataObjectImpl*)) &&
        next <= stack->end) {
        stack->cursor = next;
    } else {
        memory = hkLifoAllocator_allocateFromNewSlab(stack, initialCapacity * sizeof(hkDataObjectImpl*));
    }

    objs.data = reinterpret_cast<hkDataObjectImpl**>(memory);
    objs.localMemory = objs.data;
    objs.capacityAndFlags = initialCapacity | ObjectArray::DONT_DEALLOCATE;
    do {
        hkDataObjectImpl* instance = objects.entries[index].value;
        if (objs.size == (objs.capacityAndFlags & ObjectArray::CAPACITY_MASK)) {
            hkArrayUtil_reserveMore(reinterpret_cast<hkMemoryAllocator&>(hkContainerHeapAllocator_s_alloc), &objs, sizeof(instance));
        }
        objs.data[objs.size] = instance;
        ++objs.size;
        index = objects.entries[index].next;
    } while (index != -1);

    for (int i = 0; i < objs.size; ++i) {
        if (worldObject == objs.data[i]) {
            worldObject = 0;
        }
        const int externalReferences = objs.data[i]->getExternalReferenceCount();
        if (externalReferences > 0) {
            char assertBuf[512];
            hkOstream ostr;
            hkErrStream_ctor(&ostr, assertBuf, sizeof(assertBuf));
            hkDataClassImpl* instanceClass = objs.data[i]->getClass();
            int references = objs.data[i]->getExternalReferenceCount();
            const char* instanceName = instanceClass->getName();
            hkOstream_operator_shl_char_2(
                hkOstream_operator_shl_int(
                    hkOstream_operator_shl_char_2(
                        hkOstream_operator_shl_char_2(hkOstream_operator_shl_char_2(ostr, "The object of class "), instanceName),
                        str_is_about_to_be_removed_and_all_reference),
                    references),
                str_from_outside_the_world_and_it_will_lead);
            hkError_messageWarning(0x760d3794, assertBuf, "Data\\Dict\\hkDataObjectDict.cpp", 3028);
            hkErrStream_dtor(&ostr);
        }
        hkDataObjectDict_selfDestruct(objs.data[i]);
    }

    for (int i = 0; i < objs.size; ++i) {
        hkDataObjectImpl* instance = objs.data[i];
        if (--instance->referenceCount == 0) {
            delete instance;
        }
    }

    hkSerializeMultiMap_removeKey_hkDataObjectDict(&objects, classKey);

    memory = reinterpret_cast<char*>(objs.localMemory);
    objs.size = objs.localMemory == objs.data ? 0 : objs.size;
    unsigned long stackTlsIndex = hkMemoryRouter_s_memoryRouter;
    int allocationSize = (objs.initialCapacity * static_cast<int>(sizeof(hkDataObjectImpl*)) + 127) & -128;
    stack = static_cast<hkLifoAllocator*>(TlsGetValue(stackTlsIndex));
    int alignedSize = (allocationSize + 15) & -16;
    if (allocationSize <= stack->slabSize && memory + alignedSize == stack->cursor &&
        stack->firstNonLifoEnd != memory) {
        stack->cursor = memory;
    } else {
        hkLifoAllocator_slowBlockFree(stack, memory, alignedSize);
    }

    objs.size = 0;
    if (objs.capacityAndFlags >= 0) {
        reinterpret_cast<hkMemoryAllocator&>(hkContainerHeapAllocator_s_alloc).bufFree(objs.data,
                              (objs.capacityAndFlags & ObjectArray::CAPACITY_MASK) *
                                  sizeof(hkDataObjectImpl*));
    }
}
}   // namespace ns_hkDataWorldDict_ObjectTracker_removeClassContent

// @f4 0x1417d5ee0  Havok/common/serialize/util/hkserializemultimap.inl:147
namespace ns_hkSerializeMultiMap_removeKey_hkDataClassDict_hkPointerMap {
// hkSerializeMultiMap_removeKey_hkDataObjectDict_2
// hkSerializeMultiMap<hkDataClassDict * __ptr64,hkDataClassDict * __ptr64,
//   hkPointerMap<hkDataClassDict * __ptr64,int,hkContainerHeapAllocator> >::removeKey
// src: PDB 1.10.155

class Dummy;

template<class T>
struct hkMapOperations {};


struct Entry {
    unsigned __int64 key;
    int value;
    int pad;
};

template<>
struct hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> > {
    Entry* m_data;
    int m_size;
    int m_capacity;
    Dummy* findKey(unsigned __int64 key) const;
    void remove(Dummy* index);
};

struct ValueMap {
    Entry* m_data;
    int m_size;
    int m_capacity;
};

struct MultiMap {
    ValueMap m_values;
    hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> > m_keys;
    int m_firstFree;
};

void hkSerializeMultiMap_removeKey_hkDataObjectDict_2(MultiMap* self, unsigned __int64 key)
{
    Dummy* found = self->m_keys.findKey(key);
    int index = (int)found;
    int valueIndex = (int)self->m_keys.m_data[index].value;
    self->m_keys.remove(found);
    if (valueIndex == -1)
        return;

    Entry* values = self->m_values.m_data;
    int last = valueIndex;
    if (values[last].value != -1) {
        do {
            last = values[last].value;
        } while (values[last].value != -1);
    }
    values[last].value = self->m_firstFree;
    self->m_firstFree = valueIndex;
}
}   // namespace ns_hkSerializeMultiMap_removeKey_hkDataClassDict_hkPointerMap

// @f4 0x1417d5f70  Havok/common/serialize/util/hkserializemultimap.inl:147
namespace ns_hkSerializeMultiMap_removeKey_hkDataObjectDict {
typedef unsigned __int64 hkUlong;

class Dummy;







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
    // src: PC_PDB_2019 0x1417d5f70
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

    hkArray<Value, hkContainerHeapAllocator> m_valueChain;
    M m_indexMap;
    int m_freeChainStart;
};

class hkDataClassDict;

class hkDataObjectDict;

template void hkSerializeMultiMap<hkDataClassDict*, hkDataObjectDict*, hkPointerMap<hkDataClassDict*, int, hkContainerHeapAllocator> >::removeKey(hkDataClassDict* key);
}   // namespace ns_hkSerializeMultiMap_removeKey_hkDataObjectDict

// @f4 0x1417d6000  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2362
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_StructArrayImplementation_removeMember {
// StructArrayImplementation_removeMember: 156 bytes.
// Real name (PC_PDB_2019): StructArrayImplementation::removeMember
// Declaration: void StructArrayImplementation::removeMember(`anonymous namespace'::InternedString s)
// Original source file: Havok/Common/Serialize/Data/Dict/hkDataObjectDict.cpp
// Tag it: // src: PC_PDB_2019 0x1417d6000   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x1417d6000` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`


#define HK_FORCE_INLINE __forceinline

// src: Havok (hkMemUtil::memCpy<ELEMENT_SIZE>: copies whole aligned words, front to back)
namespace hkMemUtil {
template <int ELEMENT_SIZE, class T>
HK_FORCE_INLINE void memCpy(void* dst, const void* src, int nbytes)
{
    T* dstTyped = dst;
    const T* srcTyped = src;
    for (int i = 0, j = 0; i < nbytes; i += ELEMENT_SIZE, j++)
    {
        dstTyped[j] = srcTyped[j];
    }
}
}


// src: Havok (hkDataRefCounted: reference counted, deleted through its virtual destructor)
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();

    void removeReference() const
    {
        if (--m_count == 0)
        {
            delete this;
        }
    }

    int m_externalCount;        // 08
    mutable int m_count;        // 0c
};

class hkDataArrayImpl : public hkDataRefCounted
{
};

namespace {
// src: PC_PDB_2019 (`anonymous namespace'::InternedString: a pooled name, equal when the pointers are)
struct InternedString
{
    bool operator==(const InternedString& other) const { return m_string == other.m_string; }

    const char* m_string;
};
}

// src: PC_PDB_2019 0x1417d6000
struct StructArrayImplementation : public hkDataArrayImpl
{
    struct MemberData
    {
        InternedString m_name;              // 00
        hkDataArrayImpl* m_values;          // 08
    };

    void removeMember(InternedString s);

    hkArrayBase<MemberData> m_memberData;   // 10
};

void StructArrayImplementation::removeMember(InternedString s)
{
    for (int i = 0; i < m_memberData.getSize(); ++i)
    {
        MemberData& member = m_memberData[i];
        if (member.m_name == s)
        {
            member.m_values->removeReference();
            m_memberData.removeAtAndCopy(i);
            return;
        }
    }
}
}   // namespace ns_StructArrayImplementation_removeMember
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x1417d60a0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:635
namespace ns_hkDataClassDict_removeMember {
namespace {
typedef const char* InternedStringHandle;
struct InternedString { InternedStringHandle m_handle; };
}


class hkDataClassDict : public hkDataClassImpl {
    struct Enum;
    struct MemberInfo {
        InternedStringHandle m_name;
        const hkDataClassDict* m_owner;
        const void* m_type;
        const void* m_valuePtr;
    };
    hkDataWorldDict* m_world;
    InternedStringHandle m_name;
    int m_version;
    hkRefPtr<hkDataClassDict> m_parent;
    hkArrayBase<Enum*> m_enums;
    hkArrayBase<MemberInfo> m_memberInfo;
    hkArrayBase<MemberInfo> m_hiddenMemberInfo;

    // Q14: Pass the array to the reverse lookup so its size is reused for removal.
    static int findDeclaredMemberIndex(const hkArrayBase<MemberInfo>& members, InternedString name) {
        for (int i = members.getSize() - 1; i >= 0; --i) {
            if (members[i].m_name == name.m_handle)
                return i;
        }
        return -1;
    }

    const MemberInfo* findMember(InternedString name) const {
        const hkDataClassDict* cls = this;
        do {
            for (int i = 0; i < cls->m_memberInfo.getSize(); ++i) {
                if (cls->m_memberInfo[i].m_name == name.m_handle)
                    return &cls->m_memberInfo[i];
            }
            cls = cls->m_parent;
        } while (cls);
        return 0;
    }
public:
    hkResult removeMember(InternedString name);
};

// src: PC_PDB_2019 0x1417d60a0
hkResult hkDataClassDict::removeMember(InternedString name)
{
    const int index = findDeclaredMemberIndex(m_memberInfo, name);
    m_memberInfo.removeAtAndCopy(index);
    return findMember(name) ? HK_FAILURE : HK_SUCCESS;
}
}   // namespace ns_hkDataClassDict_removeMember

// @f4 0x1417d61a0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:820
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkDataObjectDict_removeMember {
// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 0x1417d61a0, hkDataObjectDict::removeMember(name, destroyStructs), hkDataObjectDict.cpp:820-830); hkArrayBase::removeAt is the kit prelude port of SDK Common/Base/Container/Array/hkArray.inl:195-205 (HK_FORCE_INLINE)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkTypeManager
{
public:
    struct Type
    {
        int m_subType;   // 0x0
        hkTypeManager::Type* m_parent;   // 0x8
        __declspec(align(8)) unsigned char m_extra[0x8];   // 0x10
    };
};

namespace
{
    struct InternedString
    {
        const void* m_handle;
        bool operator==(const InternedString& o) const { return m_handle == o.m_handle; }
    };
    // The callee's mangled name (?clearArray@Union@...@SAXPEAUType@hkTypeManager@@PEAT12@HI@Z) records Union as a union (T), not a struct.
    union Union
    {
        void* m_object;
        static void clearArray(hkTypeManager::Type* type, Union* u, int n, unsigned int destroyStructs);
    };
}

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();   // vptr at 0x0
    mutable unsigned int m_memSizeAndExternalCount;   // 0x8
    mutable int m_count;   // 0xc
};

class hkDataWorldDict;
class hkDataClassDict : public hkDataRefCounted
{
public:
    struct MemberInfo
    {
        InternedString m_name;   // 0x0
        __declspec(align(8)) unsigned char m_default[0x8];   // 0x8
        hkTypeManager::Type* m_type;   // 0x10
        const void* m_valuePtr;   // 0x18
    };

    const MemberInfo* findMember(InternedString name) const
    {
        for (const hkDataClassDict* c = this; c; c = c->m_parent)
        {
            for (int i = 0; i < c->m_memberInfo.getSize(); i++)
            {
                if (c->m_memberInfo[i].m_name == name)
                {
                    return &c->m_memberInfo[i];
                }
            }
        }
        return 0;
    }

    hkDataWorldDict* m_world;   // 0x10
    InternedString m_name;   // 0x18
    int m_version;   // 0x20
    const hkDataClassDict* m_parent;   // 0x28
    hkArrayBase<void*> m_enums;   // 0x30
    hkArrayBase<hkDataClassDict::MemberInfo> m_memberInfo;   // 0x40
};

class hkDataObjectDict : public hkDataRefCounted
{
public:
    struct MemberData
    {
        InternedString m_memberName;   // 0x0
        Union m_value;   // 0x8
    };
    void removeMember(InternedString name, bool destroyStructs);
    const hkDataClassDict* m_class;   // 0x10
    hkArrayBase<hkDataObjectDict::MemberData> m_memberData;   // 0x18
};

void hkDataObjectDict::removeMember(InternedString name, bool destroyStructs)
{
    for (int i = 0; i < m_memberData.getSize(); i++)
    {
        if (m_memberData[i].m_memberName == name)
        {
            const hkDataClassDict::MemberInfo* info = m_class->findMember(m_memberData[i].m_memberName);
            if (info)
            {
                Union::clearArray(info->m_type, &m_memberData[i].m_value, 1, destroyStructs);
            }
            m_memberData.removeAt(i);
            return;
        }
    }
}
}   // namespace ns_hkDataObjectDict_removeMember
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417d6380  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:3206
namespace ns_hkDataWorldDict_ObjectTracker_replaceClassNameInInternHandle {
struct ObjectTracker;
struct Local10;
struct Result0;

struct Member90_Object
{
	char data[0x8];
};

struct ObjectTracker
{
	char pad00[0x90];
	Member90_Object k90;
    void replaceClassNameInInternHandle(unsigned __int64 auiArg1, unsigned __int64 auiArg2);
};

struct Local10
{
	char pad00[0x8];
};

struct Result0
{
	char pad00[0x10];
	unsigned __int64 u10;
};

Result0* hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(void*, unsigned __int64, unsigned int);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_remove_uint64(void*, void*, unsigned __int64);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(void*, unsigned __int64, Result0*);

void ObjectTracker::replaceClassNameInInternHandle(unsigned __int64 auiArg1, unsigned __int64 newName)
{
	Local10 kLocal10;
	if (auiArg1 != newName)
	{
	Result0* hkContainerHeapAllocator = hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(&k90, auiArg1, 0);
	hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_remove_uint64(&k90, &kLocal10, auiArg1);
	hkContainerHeapAllocator->u10 = newName;
	hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(&k90, newName, hkContainerHeapAllocator);
	}
}
}   // namespace ns_hkDataWorldDict_ObjectTracker_replaceClassNameInInternHandle

// @f4 0x1417d63f0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1310
namespace ns_BasicArrayImplementation_unsigned_char_reserve {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h, Common/Base/Types/hkBaseTypes.h





template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    hkResult _reserve(hkMemoryAllocator& alloc, int n);

    uint8_t unknown000[0xc];
    int m_capacityAndFlags;
};

template <typename T>
hkResult hkArrayBase<T>::_reserve(hkMemoryAllocator& alloc, int n)
{
    const int capacity = getCapacity();
    if (capacity < n)
    {
        int cap2 = 2 * capacity;
        int newSize = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
    }

    return HK_SUCCESS;
}

struct hkDataWorldDict
{
    uint8_t unknown000[0x18];
    hkMemoryAllocator* m_allocator;
};

// src: PDB 1.10.155 (member layout: the array's element type)
struct Object
{
    uint8_t unknown000[0x10];
    hkArrayBase<unsigned char> unknown010;
    hkDataWorldDict* unknown020;
};

void BasicArrayImplementation_unsigned_char_reserve(Object* object, int n)
{
    object->unknown010._reserve(*object->unknown020->m_allocator, n);
}
}   // namespace ns_BasicArrayImplementation_unsigned_char_reserve

// @f4 0x1417d6430  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1310
namespace ns_BasicArrayImplementation_float_reserve {
struct hkArray
{
    float* data;                // 0x00
    int size;                   // 0x08
    int capacityAndFlags;       // 0x0c
};

struct Impl_Inner
{
    char pad[0x18];
    void* allocator;            // 0x18
};

void hkArrayUtil_reserve(int* result, void* allocator, hkArray* array, int newCapacity, int elemSize);

class BasicArrayImplementation
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Reserve(int n);

    char pad08[0x10 - 0x8];
    hkArray array;    // 0x10
    Impl_Inner* owner;   // 0x20
};

void BasicArrayImplementation::Reserve(int n)
{
    hkArray* arr = &array;
    int cap = arr->capacityAndFlags & 0x3fffffff;
    if (cap < n)
    {
        int result;
        int doubled = cap * 2;
        int newCap = n < doubled ? doubled : n;
        hkArrayUtil_reserve(&result, owner->allocator, arr, newCap, 4);
    }
}
}   // namespace ns_BasicArrayImplementation_float_reserve

// @f4 0x1417d6470  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1310
namespace ns_BasicArrayImplementation_char_reserve {
void hkArrayUtil_reserve(void* result, hkMemoryAllocator* allocator, void* array, int32_t capacity, int32_t elementSize);

struct hkMemoryRouter {
    uint8_t unk00[0x18];
    hkMemoryAllocator* heap;
};

template <class T>
struct hkArray {
    __forceinline void reserve(hkMemoryAllocator* allocator, int32_t count) {
        int32_t capacity = capacityAndFlags & 0x3fffffff;
        if (capacity < count) {
            int32_t doubled = capacity * 2;
            int32_t result;
            hkArrayUtil_reserve(&result, allocator, this, count < doubled ? doubled : count, sizeof(T));
        }
    }

    T* data;
    int32_t size;
    int32_t capacityAndFlags;
};

struct Container {
    void BasicArrayImplementation_char_reserve(int32_t count);

    uint8_t unk00[0x10];
    hkArray<void*> items;
    hkMemoryRouter* router;
};

// Makes room for count items.
void Container::BasicArrayImplementation_char_reserve(int32_t n) {
    items.reserve(router->heap, n);
}
}   // namespace ns_BasicArrayImplementation_char_reserve

// @f4 0x1417d64b0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1310
namespace ns_BasicArrayImplementation_hkDataArrayImpl_reserve {



template <class T>
class hkArray
{
public:
	int getCapacity() const { return m_capacityAndFlags & 0x3FFFFFFF; }

	void reserve(hkMemoryAllocator& alloc, int n)
	{
		const int capacity = getCapacity();
		if (capacity < n)
		{
			int doubled = capacity * 2;
			int newCapacity = n < doubled ? doubled : n;
			hkArrayUtil::_reserve(alloc, this, newCapacity, sizeof(T));
		}
	}

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

class hkDataWorldDict
{
public:
	hkMemoryAllocator& getAllocator() const { return *m_allocator; }

	const void* const* vtable;
	uint32_t m_memSizeAndFlags;
	uint32_t m_referenceCount;
	void* m_unk10;
	hkMemoryAllocator* m_allocator;
};


template <class T>
class BasicArrayImplementation : public hkDataArrayImpl
{
public:
	virtual void reserve(int n);

	hkArray<T> m_data;
	hkDataWorldDict* m_world;
};

// src: PC_PDB_2019 0x1417d64b0
template <>
void BasicArrayImplementation<hkDataArrayImpl*>::reserve(int n)
{
	m_data.reserve(m_world->getAllocator(), n);
}
}   // namespace ns_BasicArrayImplementation_hkDataArrayImpl_reserve

// @f4 0x1417d64f0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1310
namespace ns_BasicArrayImplementation_hkDataObjectImpl_reserve {
struct hkArray
{
    void* data;                 // 0x00
    int size;                   // 0x08
    int capacityAndFlags;       // 0x0c
};

struct Impl_Inner
{
    char pad[0x18];
    void* allocator;            // 0x18
};

void hkArrayUtil_reserve(int* result, void* allocator, hkArray* array, int newCapacity, int elemSize);

class BasicArrayImplementation
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Reserve(int n);

    char pad08[0x10 - 0x8];
    hkArray array;    // 0x10
    Impl_Inner* owner;   // 0x20
};

void BasicArrayImplementation::Reserve(int n)
{
    hkArray* arr = &array;
    int cap = arr->capacityAndFlags & 0x3fffffff;
    if (cap < n)
    {
        int result;
        int doubled = cap * 2;
        int newCap = n < doubled ? doubled : n;
        hkArrayUtil_reserve(&result, owner->allocator, arr, newCap, 8);
    }
}
}   // namespace ns_BasicArrayImplementation_hkDataObjectImpl_reserve

// @f4 0x1417d6530  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_hkDataClassImpl_hkContainerTempAllocator_reserve {
extern "C" extern const void* hkContainerTempAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray32 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArray_hkDataClassImpl_hkContainerTempAllocator_reserve(hkArray32* self, int32_t* res, int size) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, hkContainerTempAllocator_s_alloc, self, (size < cap2) ? cap2 : size, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArray_hkDataClassImpl_hkContainerTempAllocator_reserve

// @f4 0x1417d6590  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_hkDataClass_Cinfo_Member_hkContainerHeapAllocator_reserve {
struct ArrayAllocator;
extern ArrayAllocator hkContainerHeapAllocator_s_alloc;

struct ArrayResult
{
    enum Status { Success, Failure };
    Status status;
};

struct ArrayRecord
{
    uintptr_t key;
    void* value;
    void* context;
};

struct RecordArray
{
    ArrayRecord* entries;
    int32_t size;
    int32_t capacityAndFlags;
};

void hkArrayUtil_reserve(ArrayResult* result, ArrayAllocator* allocator, RecordArray* array,
                   int32_t capacity, int32_t elementSize);

ArrayResult* hkArray_hkDataClass_Cinfo_Member_hkContainerHeapAllocator_reserve(RecordArray* array, ArrayResult* result, int32_t size)
{
    const int32_t capacity = array->capacityAndFlags & 0x3fffffff;
    if (capacity < size)
    {
        const int32_t doubledCapacity = capacity * 2;
        hkArrayUtil_reserve(result, &hkContainerHeapAllocator_s_alloc, array,
                       size < doubledCapacity ? doubledCapacity : size,
                       sizeof(ArrayRecord));
    }
    else
    {
        result->status = ArrayResult::Success;
    }
    return result;
}
}   // namespace ns_hkArray_hkDataClass_Cinfo_Member_hkContainerHeapAllocator_reserve

// @f4 0x1417d65f0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1824
namespace ns_ArrayOfTuplesImplementation_reserve {
class hkDataArrayImpl {
public:
    virtual void Slot00();
    virtual void getType();
    virtual void clear();
    virtual void* reserve(int offset);
};

struct ArrayOfTuplesImplementation {
    char unk00[0x18];
    hkDataArrayImpl* m_impl;  // 18
    int m_tupleCount;                // 20
};

// src: reasoned; slot 3 of the target with the index scaled by the stride. Name unknown.
void* ArrayOfTuplesImplementation_reserve(ArrayOfTuplesImplementation* view, int n)
{
    return view->m_impl->reserve(view->m_tupleCount * n);
}
}   // namespace ns_ArrayOfTuplesImplementation_reserve

// @f4 0x1417d6610  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1948
namespace ns_RealArrayView_reserve {
class RealArrayView;

void RealArrayView_reserve(RealArrayView*)
{
}
}   // namespace ns_RealArrayView_reserve

// @f4 0x1417d6620  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2650
struct Handler {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18(uint32_t arg);
};

struct HandlerEntry {
    uint64_t unk00;
    Handler* handler;
};

struct HandlerList {
    uint64_t unk00;
    uint64_t unk08;
    HandlerEntry* entries;
    uint32_t unk18;
};

void StructArrayImplementation_reserve(HandlerList* list, uint32_t arg)
{
    for (int32_t i = 0; i < (int32_t)list->unk18; ++i) {
        list->entries[i].handler->unk18(arg);
    }
}

// @f4 0x1417d6680  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1374
namespace ns_VariableIntArrayImplementation_reserve {
class hkDataWorldDict {
public:
    hkMemoryAllocator& getAllocator() const
    {
        return **reinterpret_cast<hkMemoryAllocator* const*>(reinterpret_cast<const char*>(this) + 0x18);
    }
};

class hkDataArrayImpl : public hkReferencedObject {};

struct VariableIntArrayImplementation : public hkDataArrayImpl {
    virtual void reserve(int n);

    hkDataWorldDict* m_world;
    int m_arrayType;
    hkArrayBase<int> m_int32Array;
    hkArrayBase<hkInt64> m_int64Array;
    hkBool m_assigned;
};

// src: PC_PDB_2019 0x1417d6680
void VariableIntArrayImplementation::reserve(int n)
{
    switch (m_arrayType) {
    case 0:
        m_int32Array._reserve(m_world->getAllocator(), n);
        break;
    case 1:
        m_int64Array._reserve(m_world->getAllocator(), n);
        break;
    }
}
}   // namespace ns_VariableIntArrayImplementation_reserve

// @f4 0x1417d66f0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2010
namespace ns_VecArrayImplementation_reserve {
// src: PDB 1.10.155
class hkTypeManager
{
public:
    struct Type
    {
        // The type query gives the number of floats in each tuple.
        int getTupleSize() const;
    };
};



// src: PDB 1.10.155
class hkDataWorldDict : public hkReferencedObject
{
public:
    class ObjectTracker;
    ObjectTracker* m_tracker;
    hkMemoryAllocator* m_allocator;

    // src: reasoned. Access to the allocator shared by arrays in this world.
    hkMemoryAllocator& getAllocator() const
    {
        return *m_allocator;
    }
};

// src: PC_PDB_2019 0x1417d66f0
struct VecArrayImplementation : hkDataArrayImpl
{
    hkArrayBase<float> m_data;
    hkDataWorldDict* m_world;
    hkTypeManager::Type* m_type;

    virtual void reserve(int n);
};

// src: PC_PDB_2019 0x1417d66f0
void VecArrayImplementation::reserve(int n)
{
    const int tupleSize = m_type->getTupleSize();
    m_data._reserve(m_world->getAllocator(), n * tupleSize);
}
}   // namespace ns_VecArrayImplementation_reserve

// @f4 0x1417d6750  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1691
// Does nothing (an empty override or callback).
void ArrayOfTuplesImplementation_View_reserve()
{
}

// @f4 0x1417d6760  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:3105
namespace ns_hkDataWorldDict_ObjectTracker_retrackDerivedClass {
struct hkDataClassDict
{
    virtual void unusedSlot0() = 0;
    virtual void unusedSlot1() = 0;
    virtual void unusedSlot2() = 0;
    virtual void unusedSlot3() = 0;
    virtual hkDataClassDict* getParent() = 0;
};

struct hkDataWorldDict;

struct hkPointerMapNode
{
    hkDataClassDict* m_value;
    int m_next;
};

int hkSerializeMultiMap_getFirstIndex_hkDataClassDict_hkPointerMap(void* map, hkDataClassDict* key);
__declspec(noalias) int hkSerializeMultiMap_insert_hkDataClassDict_hkPointerMap(void* map, hkDataClassDict* key, hkDataClassDict* const& value);
int hkSerializeMultiMap_removeByIndex_hkDataObjectDict_2(void* map, hkDataClassDict* key, int index);

struct hkSerializeMultiMap
{
    hkPointerMapNode* m_data;
    int m_count;

    int getFirstIndex(hkDataClassDict* key)
    {
        return hkSerializeMultiMap_getFirstIndex_hkDataClassDict_hkPointerMap(this, key);
    }

    void removeByIndex(hkDataClassDict* key, int index)
    {
        hkSerializeMultiMap_removeByIndex_hkDataObjectDict_2(this, key, index);
    }

    void insert(hkDataClassDict* key, hkDataClassDict* const& value)
    {
        hkSerializeMultiMap_insert_hkDataClassDict_hkPointerMap(this, key, value);
    }
};

struct hkDataWorldDict
{
    struct ObjectTracker
    {
        hkMemoryAllocator* m_allocator;
        char pad08[24];
        hkSerializeMultiMap m_derivedFromParent;

        void retrackDerivedClass(hkDataClassDict* oldParent, hkDataClassDict* klass);
    };
};

// src: PC_PDB_2019 0x1417d6760
void hkDataWorldDict::ObjectTracker::retrackDerivedClass(hkDataClassDict* oldParent, hkDataClassDict* klass)
{
    if (oldParent)
    {
        int index = m_derivedFromParent.getFirstIndex(oldParent);
        if (index != -1)
        {
            hkPointerMapNode* entries = m_derivedFromParent.m_data;
            do
            {
                if (entries[index].m_value == klass)
                {
                    m_derivedFromParent.removeByIndex(oldParent, index);
                    break;
                }
                index = entries[index].m_next;
            } while (index != -1);
        }
    }
    hkDataClassDict* parent = klass->getParent();
    if (parent)
        m_derivedFromParent.insert(parent, klass);
}
}   // namespace ns_hkDataWorldDict_ObjectTracker_retrackDerivedClass

// @f4 0x1417d6800  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:3129
namespace ns_hkDataWorldDict_ObjectTracker_retrackRenamedClass {
// src: Havok 2013.2.0 SDK, Common/Serialize/Data/Dict/hkDataObjectDict.cpp

class hkDataObjectDict;
class hkDataObjectImpl;
class hkDataArrayImpl;
class hkDataClassImpl;
class hkDataClassDict;
class hkDataWorldDict;

// hkCachedHashMap.h, hkStringMap.h (declarations; the shared map names the out-of-line members)
template <typename MapOps, typename MapAlloc>
class hkCachedHashMap
{
public:
    typedef class Dummy* Iterator;

    Iterator findKey(hkUlong key) const;
    hkBool isValid(Iterator i) const;
    void insert(hkUlong key, hkUlong val);
    hkUlong getWithDefault(hkUlong key, hkUlong def) const;
    hkResult remove(hkUlong key);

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
public:
    void insert(const char* key, StoredData val) { m_map.insert(hkUlong(key), hkUlong(val)); }
    hkResult remove(const char* key) { return m_map.remove(hkUlong(key)); }
    StoredData getWithDefault(const char* key, StoredData def) const { return (StoredData)m_map.getWithDefault(hkUlong(key), hkUlong(def)); }

private:
    hkCachedHashMap<hkStringMapOperations, MapAlloc> m_map;
};

// hkSerializeMultiMap.h
template <typename KeyType, typename ItemType, typename IndexMapType = hkPointerMap<KeyType, int> >
class hkSerializeMultiMap
{
public:
    struct Value
    {
        ItemType value;
        int next;
    };

    int getFirstIndex(KeyType k) const;
    const ItemType& getValue(int i) const { return m_valueChain[i].value; }
    int getNextIndex(int i) const { return m_valueChain[i].next; }
    hkBool32 insert(KeyType k, const ItemType& v);

    hkArray<Value> m_valueChain;
    IndexMapType m_indexMap;
    int m_freeChainStart;
};

// hkTypeManager.h
class hkTypeManager : public hkReferencedObject
{
public:
    enum SubType
    {
        SUB_TYPE_INVALID,
        SUB_TYPE_VOID,
        SUB_TYPE_BYTE,
        SUB_TYPE_REAL,
        SUB_TYPE_INT,
        SUB_TYPE_CSTRING,
        SUB_TYPE_CLASS,
        SUB_TYPE_POINTER,
        SUB_TYPE_ARRAY,
        SUB_TYPE_TUPLE,
        SUB_TYPE_COUNT_OF
    };

    struct Type
    {
        hkBool isClass() const { return m_subType == SUB_TYPE_CLASS; }
        hkBool isTuple() const { return m_subType == SUB_TYPE_TUPLE; }
        hkBool isArray() const { return m_subType == SUB_TYPE_ARRAY; }
        hkBool isPointer() const { return m_subType == SUB_TYPE_POINTER; }
        hkBool isReal() const { return m_subType == SUB_TYPE_REAL; }
        Type* getParent() const { return m_parent; }
        int getTupleSize() const;
        SubType getSubType() const { return m_subType; }

        SubType m_subType;
        Type* m_parent;
        union
        {
            const char* m_name;
            int m_size;
        } m_extra;
    };
};

// hkDataObjectDeclarations.h
struct _hkDataObject_MemberHandle;
typedef const _hkDataObject_MemberHandle* hkDataObject_MemberHandle;
typedef hkTypeManager::Type* hkDataObject_Type;

class hkDataObject_Value;

class hkDataObject
{
public:
    typedef hkDataObject_Value Value;
    typedef hkDataObject_Type Type;
    typedef hkDataObject_MemberHandle MemberHandle;
};

// hkDataObjectImpl.h
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();
    void addReference() const { ++m_count; }

    mutable hkUint16 m_memSize;
    mutable hkInt16 m_externalCount;
    mutable hkInt32 m_count;
};

class hkDataClassImpl : public hkDataRefCounted
{
public:
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    typedef hkDataObject_MemberHandle MemberHandle;
};

class hkDataWorld : public hkReferencedObject
{
};

class hkDataWorldDict : public hkDataWorld
{
public:
    class ObjectTracker;

    ObjectTracker* m_tracker;
    hkMemoryAllocator* m_allocator;
};

namespace
{
    struct InternedString
    {
        InternedString() : m_cachedString(0) {}
        explicit InternedString(const char* s) : m_cachedString(s) {}
        inline hkBool32 operator==(const InternedString& o) const { return m_cachedString == o.m_cachedString; }
        inline const char* getString() const { return m_cachedString; }
        const char* m_cachedString;
    };

    class InternedStringRefCounted : public hkReferencedObject
    {
    public:
        const char* m_cachedString;
    };

    struct InternedStringHandle
    {
        hkRefPtr<InternedStringRefCounted> m_cached;
    };

    union Union
    {
        hkInt64 i;
        void* p;
        hkReal r;
        char* s;
        hkDataObjectImpl* o;
        hkDataArrayImpl* a;

        void clear(hkDataObject::Type typeIn, hkBool32 destroyStructs = false);
    };
}

// `anonymous namespace'::Union::clearArray (Union::clear's one-element call). Its name in the shared map carries the
// game's anonymous-namespace hash, which no compile of ours reproduces: called through its placeholder, declared with
// external linkage and not defined.
void Union_clearArray(hkTypeManager::Type* typeIn, Union* u, int n, hkBool32 destroyStructs);

inline void Union::clear(hkDataObject::Type typeIn, hkBool32 destroyStructs)
{
    Union_clearArray(typeIn, this, 1, destroyStructs);
}

class hkDataArrayImpl : public hkDataRefCounted
{
public:
    typedef hkDataObject_Type Type;

    virtual Type getType() const = 0;
    virtual void clear() = 0;
    virtual void reserve(int n) = 0;
    virtual void setSize(int size) = 0;
};

class hkDataClassDict : public hkDataClassImpl
{
public:
    struct MemberInfo
    {
        InternedString m_name;
        Union m_default;
        hkDataObject::Type m_type;
        const void* m_valuePtr;
    };

    struct Enum;

    hkDataWorldDict* m_world;
    InternedStringHandle m_name;
    int m_version;
    hkRefPtr<hkDataClassDict> m_parent;
    hkArrayBase<Enum*> m_enums;
    hkArrayBase<MemberInfo> m_memberInfo;
    hkArrayBase<MemberInfo> m_hiddenMemberInfo;

    inline InternedString intern(const char* in) const;

    const MemberInfo* getMemberInfoByName(InternedString name) const
    {
        const hkDataClassDict* cur = this;
        while (cur)
        {
            for (int i = 0; i < cur->m_memberInfo.getSize(); ++i)
            {
                if (cur->m_memberInfo[i].m_name == name)
                {
                    return cur->m_memberInfo.begin() + i;
                }
            }
            cur = cur->m_parent;
        }
        return 0;
    }

    virtual int getDeclaredMemberIndexByName(const char* nameIn) const;
};

class hkDataWorldDict::ObjectTracker
{
public:
    typedef hkSerializeMultiMap<hkDataClassDict*, hkDataObjectDict*> ObjectsFromClassMap;
    typedef hkSerializeMultiMap<hkDataClassDict*, hkDataClassDict*> DerivedClassFromParentMap;

    inline hkDataClassDict* findTrackedClass(const char* name) const
    {
        return name ? m_classes.getWithDefault(name, 0) : 0;
    }
    void retrackRenamedClass(const char* oldName, const char* newName);
    inline InternedString intern(const char*);

private:
    inline void replaceClassNameInInternHandle(const char* oldName, const char* newName);

    hkMemoryAllocator* m_allocator;
    hkStringMap<hkDataClassDict*> m_classes;
    DerivedClassFromParentMap m_derivedFromParent;
    hkDataObjectDict* m_topLevelObject;
    ObjectsFromClassMap m_objectsFromClass;
    hkStringMap<char*> m_interns;
    hkStringMap<InternedStringRefCounted*> m_internedClassNames;

    typedef hkPointerMap<hkDataArrayImpl*, int> ArrayMap;
    typedef hkPointerMap<hkDataClassDict*, ArrayMap*> ClassToArraysMap;

    ClassToArraysMap m_arraysFromClass;
};

// hkString::strDup (the shared map has no name at this address).
char* hkString_strDup(const char* s);

inline InternedString hkDataWorldDict::ObjectTracker::intern(const char* sin)
{
    if (sin != 0)
    {
        char* s = m_interns.getWithDefault(sin, 0);
        if (s == 0)
        {
            s = hkString_strDup(sin);
            m_interns.insert(s, s);
        }
        return InternedString(s);
    }
    else
    {
        return InternedString();
    }
}

inline InternedString hkDataClassDict::intern(const char* in) const
{
    return m_world->m_tracker->intern(in);
}

inline void hkDataWorldDict::ObjectTracker::replaceClassNameInInternHandle(const char* oldName, const char* newName)
{
    if (oldName != newName)
    {
        InternedStringRefCounted* interned = m_internedClassNames.getWithDefault(oldName, 0);
        m_internedClassNames.remove(oldName);
        interned->m_cachedString = newName;
        m_internedClassNames.insert(newName, interned);
    }
}

void hkDataWorldDict::ObjectTracker::retrackRenamedClass(const char* oldName, const char* newName)
{
    hkDataClassDict* c = findTrackedClass(oldName);
    const char* newNameIntern = intern(newName).getString();
    replaceClassNameInInternHandle(oldName, newNameIntern);
    m_classes.remove(oldName);
    m_classes.insert(newNameIntern, c);
}
}   // namespace ns_hkDataWorldDict_ObjectTracker_retrackRenamedClass

// @f4 0x1417d68f0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:3146
namespace ns_hkDataWorldDict_ObjectTracker_retractCastedObject {
// src: RTTI
class hkDataClassDict;

// src: RTTI
class hkDataObjectDict {
public:
    virtual void unk00();
    virtual void getHandle();
    virtual hkDataClassDict* getClass() const;
};

// src: symbol map
struct hkContainerHeapAllocator;

// src: symbol map
template <class K, class V, class A>
class hkPointerMap;

// src: symbol map
template <class K, class V, class M>
class hkSerializeMultiMap {
public:
    // src: symbol map
    struct Entry {
        V value;
        int next;
    };

    int getNextIndex(int index) const { return m_entries[index].next; }
    V getValue(int index) const { return m_entries[index].value; }
    int removeByIndex(K key, int index);
    unsigned int insert(K key, const V& value);

    Entry* m_entries;
};

// The map's getFirstIndex(key): the map is the first argument.
int hkSerializeMultiMap_getFirstIndex_hkDataObjectDict(void* map, hkDataClassDict* key);

// src: RTTI
class hkDataWorldDict {
public:
    // src: PC_PDB_2019 hkDataWorldDict::ObjectTracker
    class ObjectTracker {
    public:
        void retractCastedObject(hkDataObjectDict* obj, hkDataClassDict* newClass);

        char unk00[0x50];
        hkSerializeMultiMap<hkDataClassDict*, hkDataObjectDict*,
                            hkPointerMap<hkDataClassDict*, int, hkContainerHeapAllocator> > m_objectsFromClass;
    };
};

// src: PC_PDB_2019 0x1417d68f0
void hkDataWorldDict::ObjectTracker::retractCastedObject(hkDataObjectDict* obj, hkDataClassDict* newClass)
{
    // The object being looked for; insert() below takes the parameter itself by reference.
    hkDataObjectDict* const target = obj;
    hkDataClassDict* oldClass = obj->getClass();
    for (int i = hkSerializeMultiMap_getFirstIndex_hkDataObjectDict(&m_objectsFromClass, oldClass); oldClass && i != -1;
         i = m_objectsFromClass.getNextIndex(i)) {
        if (target == m_objectsFromClass.getValue(i)) {
            m_objectsFromClass.removeByIndex(oldClass, i);
            m_objectsFromClass.insert(newClass, obj);
            oldClass = 0;
        }
    }
}
}   // namespace ns_hkDataWorldDict_ObjectTracker_retractCastedObject

// @f4 0x1417d6990  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2475
// Does nothing (an empty override or callback).
void StructArrayImplementation_Object_selfDestruct()
{
}

// @f4 0x1417d69a0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:714
namespace ns_hkDataClassDict_selfDestruct {
struct hkDataClassDict;
struct hkDataWorldDict;
struct hkMemoryAllocator;
struct Object4;
struct Object5;
struct Object6;

struct hkDataClassDict
{
    uint8_t pad0[0x10];
    hkDataWorldDict* m_world;
    unsigned char m18;
    uint8_t pad19[0x17];
    void* m_enums_m_data;
    int m_enums_m_size;
    int m_enums_m_capacityAndFlags;
    void* m_memberInfo_m_data;
    int m_memberInfo_m_size;
    int m_memberInfo_m_capacityAndFlags;
    void selfDestruct();
};

struct hkDataWorldDict
{
    uint8_t pad0[0x18];
    hkMemoryAllocator* m_allocator;
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void* bufFree(void*, int);
};

struct Object4
{
    uint8_t pad0[0x8];
    void* m8;
    int m10;
    int m14;
};

struct Object5
{
    uint8_t pad0[0x58];
    Object6* m58;
};

struct Object6
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void* blockFree(Object4*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
void InternedStringHandle_clear(void*);
extern "C" __declspec(dllimport) Object5* __stdcall TlsGetValue(int);

void hkDataClassDict::selfDestruct()
{
    int value2 = m_memberInfo_m_capacityAndFlags;
    hkMemoryAllocator* value3 = m_world->m_allocator;
    int value4 = 0;
    m_memberInfo_m_size = value4;
    if (value2 >= 0)
    {
        value3->bufFree(m_memberInfo_m_data, (value2 & 0x3fffffff) * 0x20);
    }
    m_memberInfo_m_data = 0;
    m_memberInfo_m_capacityAndFlags = 0x80000000;
    int index = 0;
    if (m_enums_m_size > 0)
    {
        __int64 cur = 0;
        Object4* sub;
        do
        {
            sub = (Object4*)(*(void**)((uint8_t*)m_enums_m_data + cur));
            int value9 = sub->m14;
            sub->m10 = 0;
            if (value9 >= 0)
            {
                value3->bufFree(sub->m8, (value9 & 0x3fffffff) * 0x10);
            }
            sub->m8 = 0;
            sub->m14 = 0x80000000;
            Object5* result3 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
            result3->m58->blockFree(sub, 0x18);
            cur = cur + 8;
            index = index + 1;
        } while (index < m_enums_m_size);
    }
    int value14 = m_enums_m_capacityAndFlags;
    m_enums_m_size = 0;
    if (value14 >= 0)
    {
        value3->bufFree(m_enums_m_data, (value14 & 0x3fffffff) * 8);
    }
    m_enums_m_data = 0;
    m_enums_m_capacityAndFlags = 0x80000000;
    InternedStringHandle_clear(&m18);
}
}   // namespace ns_hkDataClassDict_selfDestruct

// @f4 0x1417d6ad0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:802
namespace ns_hkDataObjectDict_selfDestruct {
// Stand-ins for the Havok 2014 data-dictionary classes (hkDataObjectDict.cpp); layouts from PC_PDB_2019 and the
// game's field accesses.
namespace hkTypeManager
{
	struct Type;
}

class hkDataWorldDict : public hkReferencedObject
{
public:
	hkMemoryAllocator& getAllocator() const { return *m_allocator; }

	void* m_typeManager;               // 10
	hkMemoryAllocator* m_allocator;    // 18
};

class hkDataClassDict : public hkReferencedObject
{
public:
	struct MemberInfo
	{
		const char* m_name;            // 00
		const char* m_typeName;        // 08
		hkTypeManager::Type* m_type;   // 10
		const void* m_valuePtr;        // 18
	};

	hkDataWorldDict* getWorld() const { return m_world; }

	const MemberInfo* getMemberInfoByName(const char* name) const
	{
		for (const hkDataClassDict* c = this; c != 0; c = c->m_parent)
		{
			for (int i = 0; i < c->m_memberInfo.getSize(); i++)
			{
				if (c->m_memberInfo[i].m_name == name)
					return &c->m_memberInfo[i];
			}
		}
		return 0;
	}

	hkDataWorldDict* m_world;                   // 10
	const char* m_name;                         // 18
	int m_version;                              // 20
	hkRefPtr<hkDataClassDict> m_parent;         // 28
	hkArray<const char*> m_interfaces;          // 30
	hkArray<MemberInfo> m_memberInfo;           // 40
};

// Q14: hand-shaped. A by-value aggregate around the member name; it stands for the original's name handle/inline
// layer and makes MSVC colour the name first (rax), as the game's search loop does.
struct NameKey
{
	const char* m_name;
};

namespace
{
	class Union
	{
	public:
		void* m_p;
	};
}

// `anonymous namespace'::Union::clearArray(hkTypeManager::Type*, Union*, int, unsigned int)
void Union_clearArray(hkTypeManager::Type* type, Union* values, int count, unsigned int stride);


class hkDataObjectDict : public hkDataObjectImpl
{
public:
	struct MemberData
	{
		const char* m_memberName;   // 00
		Union m_value;              // 08
	};

	void selfDestruct();

	hkRefPtr<const hkDataClassDict> m_class;    // 10
	hkArrayBase<MemberData> m_memberData;       // 18
	hkUint32 m_createdDuringPatching;           // 28
};

// src: PC_PDB_2019 0x1417d6ad0
// hkDataObjectDict::selfDestruct
void hkDataObjectDict::selfDestruct()
{
	for (int i = 0; i < m_memberData.getSize(); i++)
	{
		const NameKey key = { m_memberData[i].m_memberName };
		const hkDataClassDict::MemberInfo* minfo = m_class->getMemberInfoByName(key.m_name);
		if (minfo)
		{
			Union_clearArray(minfo->m_type, &m_memberData[i].m_value, 1, 0);
		}
	}
	m_memberData._clearAndDeallocate(m_class->getWorld()->getAllocator());
}
}   // namespace ns_hkDataObjectDict_selfDestruct

// @f4 0x1417d6bc0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1639
namespace ns_ByteArrayImplementation_setAll {
class hkMemoryAllocator;

struct hkByteArray
{
    uint8_t* data;
    int32_t size;
    uint32_t capacityAndFlags;
};

void hkArrayUtil_reserve(hkResult* result, hkMemoryAllocator* allocator, void* array, int32_t capacity, int32_t itemSize);

class hkDataWorldDict;
class ByteArrayImplementation
{
public:
    virtual ~ByteArrayImplementation();
    virtual void setAll(const uint8_t* vals, int n);

    uint8_t pad00[0x8];
    hkByteArray bytes;
    hkDataWorldDict* owner;
};

void hkString_memCpy(void* destination, const void* source, int count);

// src: PC_PDB_2019 0x1417d6bc0
void ByteArrayImplementation::setAll(const uint8_t* vals, int n)
{
    hkByteArray& array = bytes;
    int32_t capacity = static_cast<int32_t>(array.capacityAndFlags & 0x3FFFFFFFu);
    if (capacity < n)
    {
        hkResult result;
        int32_t doubled = capacity + capacity;
        int32_t newCapacity = n < doubled ? doubled : n;
        hkArrayUtil_reserve(&result, *reinterpret_cast<hkMemoryAllocator**>(reinterpret_cast<uint8_t*>(owner) + 0x18), &array, newCapacity, 1);
    }
    (&array.size)[0] = n;
    hkString_memCpy(array.data, vals, n);
}
}   // namespace ns_ByteArrayImplementation_setAll

// @f4 0x1417d6c30  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1921
namespace ns_RealArrayImplementation_setAll {


struct hkDataWorldDict
{
	char pad00[0x18];
	hkMemoryAllocator* m_allocator;   // 0x18
};

namespace hkArrayUtil
{
	hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int capacity, int sizeElem);   // hkArrayUtil::_reserve
}

namespace hkString
{
	void hkString_memCpy(void* dst, const void* src, int n);
}

template <class T>
struct hkArray
{
	int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

	void _setSize(hkMemoryAllocator& alloc, int n)
	{
		int cap = getCapacity();
		if (cap < n)
		{
			int cap2 = 2 * cap;
			int newCap = (n < cap2) ? cap2 : n;
			hkArrayUtil::hkArrayUtil_reserve(alloc, this, newCap, sizeof(T));
		}
		m_size = n;
	}

	T* m_data;                  // 0x00
	int m_size;                 // 0x08
	int m_capacityAndFlags;     // 0x0c
};

// src: RTTI (class name)
class RealArrayImplementation
{
public:
	virtual void v0();
	virtual void getType();
	virtual void clear();
	virtual void reserve();
	virtual void setSize();
	virtual void getSize();
	virtual void getClass();
	virtual void getWorld();
	virtual void asStridedBasicArray();
	virtual void getUnderlyingIntegerSize();
	virtual void swizzleObjectMember();
	virtual void asVec();
	virtual void setVec();
	virtual void asString();
	virtual void setString();
	virtual void asReal();
	virtual void setReal();
	virtual void asInt();
	virtual void setInt();
	virtual void asInt64();
	virtual void setInt64();
	virtual void asObject();
	virtual void setObject();
	virtual void asArray();
	virtual void setArray();
	virtual void asHalf();
	virtual void setHalf();
	virtual void v27();
	virtual void setAll(const float* vals, int n);

	char pad08[8];
	hkArray<float> m_data;            // 0x10
	hkDataWorldDict* m_world;    // 0x20
};

// src: PC_PDB_2019 0x1417d6c30
void RealArrayImplementation::setAll(const float* vals, int n)
{
	m_data._setSize(*m_world->m_allocator, n);
	hkString::hkString_memCpy(m_data.m_data, vals, n * sizeof(float));
}
}   // namespace ns_RealArrayImplementation_setAll

// @f4 0x1417d6cb0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1965
namespace ns_RealArrayView_setAll {
void* hkString_memCpy(void* target, void* data, int bytes);


// src: reasoned; hkString_memCpy on the target with the count scaled to bytes (4 per element). Name unknown.
void* RealArrayView_setAll(RealArrayView* view, void* vals, int n)
{
    return hkString_memCpy(view->m_data, vals, n * 4);
}
}   // namespace ns_RealArrayView_setAll

// @f4 0x1417d6cd0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1566
namespace ns_VariableIntArrayImplementation_setAll_short {
// Allocator interface used by the arrays below.
class hkMemoryAllocator {
public:
    virtual void Unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* Allocate(uint32_t* size);
    virtual void Free(void* data, uint32_t size);
    virtual void* Reallocate(void* data, uint32_t oldSize, uint32_t* size);
};

struct hkDataWorldDict {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_tracker;
    hkMemoryAllocator* allocator;
};

// Status returned by the array growth helper.
struct ArrayResult {
    ArrayResult() : failed(0) {}
    int32_t failed;
};

struct ArrayStorage;
ArrayResult hkArrayUtil_reserve(hkMemoryAllocator* allocator, ArrayStorage* array, int32_t capacity, int32_t itemSize);

// Array storage whose capacity carries flags in its top bits; a negative capacity means the buffer is not owned.
struct ArrayStorage {
    void* data;
    int32_t size;
    int32_t capacity;
};

template <class T>
struct FlaggedArray {
    int32_t GetCapacity() const { return storage.capacity & 0x3FFFFFFF; }
    T* GetData() const { return static_cast<T*>(storage.data); }

    void Free(hkMemoryAllocator* allocator)
    {
        storage.size = 0;
        if (storage.capacity >= 0) {
            allocator->Free(storage.data, GetCapacity() * sizeof(T));
        }
        storage.data = nullptr;
        storage.capacity = (int32_t)0x80000000;
    }

    void Reserve(hkMemoryAllocator* allocator, int32_t count)
    {
        int32_t current = GetCapacity();
        if (current < count) {
            int32_t grown = current * 2;
            hkArrayUtil_reserve(allocator, &storage, count < grown ? grown : count, sizeof(T));
        }
    }

    ArrayStorage storage;
};

class VariableIntArrayImplementation {
public:
    virtual void Unk00();
    virtual void getType();
    virtual void clear();
    virtual void reserve();
    virtual void setSize();
    virtual void getSize();
    virtual void getClass();
    virtual void getWorld();
    virtual void asStridedBasicArray();
    virtual void getUnderlyingIntegerSize();
    virtual void swizzleObjectMember();
    virtual void asVec();
    virtual void setVec();
    virtual void asString();
    virtual void setString();
    virtual void asReal();
    virtual void setReal();
    virtual void asInt();
    virtual void SetValue(int32_t index, int32_t value);

    void VariableIntArrayImplementation_setAll_short(const int16_t* values, int32_t count);

    uint64_t unk08;
    hkDataWorldDict* m_world;
    int32_t m_arrayType;
    FlaggedArray<int32_t> values;
    FlaggedArray<uint64_t> extra;
};

void VariableIntArrayImplementation::VariableIntArrayImplementation_setAll_short(const int16_t* in, int32_t count)
{
    if (m_arrayType != 0) {
        m_arrayType = 0;
        extra.Free(m_world->allocator);
    }
    FlaggedArray<int32_t>& array = values;
    array.Reserve(m_world->allocator, count);
    int32_t size = array.storage.size;
    int32_t n = count - size;
    int32_t* p = array.GetData() + size;
    for (int32_t i = 0; i < n; ++i) {
        p[i] = 0;
    }
    array.storage.size = count;
    for (int32_t i = 0; i < count; ++i) {
        SetValue(i, in[i]);
    }
}
}   // namespace ns_VariableIntArrayImplementation_setAll_short

// @f4 0x1417d6dd0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1580
namespace ns_VariableIntArrayImplementation_setAll_ushort {
class hkDataWorldDict {
public:
    hkMemoryAllocator& getAllocator() const { return *m_allocator; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_tracker;
    hkMemoryAllocator* m_allocator;   // 18
};
class hkDataArrayImpl {
public:
    virtual void VUnk000();
    virtual void VUnk001();
    virtual void VUnk002();
    virtual void VUnk003();
    virtual void VUnk004();
    virtual void VUnk005();
    virtual void VUnk006();
    virtual void VUnk007();
    virtual void VUnk008();
    virtual void VUnk009();
    virtual void VUnk010();
    virtual void VUnk011();
    virtual void VUnk012();
    virtual void VUnk013();
    virtual void VUnk014();
    virtual void VUnk015();
    virtual void VUnk016();
    virtual void VUnk017();
    virtual void setInt(int index, int val);

    uint64_t m_externalCount;   // 08
};
struct VariableIntArrayImplementation : public hkDataArrayImpl {
    virtual void setAll(const uint16_t* in, int size);
    hkDataWorldDict* m_world;            // 10
    int m_arrayType;                     // 18
    hkArrayBase<int> m_int32Array;       // 20
    hkArrayBase<int64_t> m_int64Array;   // 30
    bool m_assigned;                     // 40
};

// src: PC_PDB_2019 0x1417d6dd0
void VariableIntArrayImplementation::setAll(const uint16_t* in, int size) {
    if (m_arrayType != 0) {
        m_arrayType = 0;
        m_int64Array._clearAndDeallocate(m_world->getAllocator());
    }
    m_int32Array._setSize(m_world->getAllocator(), size, 0);
    for (int i = 0; i < size; ++i)
        setInt(i, in[i]);
}
}   // namespace ns_VariableIntArrayImplementation_setAll_ushort

// @f4 0x1417d6ed0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1550
namespace ns_VariableIntArrayImplementation_setAll_hkDataObjectDict {


struct hkResult hkArrayUtil_reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elemSize);
void hkString_memCpy(void* dst, const void* src, int size);

template <class T>
struct hkArrayBase
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void Clear(hkMemoryAllocator& allocator)
    {
        int flags = m_capacityAndFlags;
        m_size = 0;
        if (flags >= 0)
        {
            void** vtbl = *(void***)&allocator;
            ((void(__cdecl*)(hkMemoryAllocator*, void*, int))vtbl[4])(&allocator, m_data, (flags & 0x3fffffff) * 8);
        }
    }
};


class hkDataArrayImpl
{
};

class VariableIntArrayImplementation : public hkDataArrayImpl
{
public:
    char pad08[8];
    hkDataWorldDict* m_world;
    int m_arrayType;
    char pad1c[4];
    hkArrayBase<int> m_int32Array;
    hkArrayBase<int64_t> m_int64Array;
    char m_assigned;

    // src: PC_PDB_2019 0x1417d6ed0
    virtual void setAll(const int* in, int size);
};

// src: PC_PDB_2019 0x1417d6ed0
void VariableIntArrayImplementation::setAll(const int* in, int size)
{
    if (m_arrayType)
    {
        hkDataWorldDict* world = m_world;
        m_arrayType = 0;
        hkMemoryAllocator* allocator = world->m_allocator;
        int capacity = m_int64Array.m_capacityAndFlags;
        m_int64Array.Clear(*allocator);
        m_int64Array.m_data = 0;
        m_int64Array.m_capacityAndFlags = 0x80000000;
    }

    hkArrayBase<int>& array = m_int32Array;
    int capacity = array.m_capacityAndFlags & 0x3fffffff;
    if (capacity < size)
    {
        int newCapacity = size;
        if (size < capacity * 2)
            newCapacity = capacity * 2;
        hkMemoryAllocator* allocator = m_world->m_allocator;
        hkArrayUtil_reserve(*allocator, &array, newCapacity, 4);
    }

    int oldSize = array.m_size;
    int remaining = size - oldSize;
    int* end = array.m_data + oldSize;
    for (int i = 0; i < remaining; ++i)
        end[i] = 0;
    int& stored = array.m_size;
    stored = size;
    hkString_memCpy(array.m_data, in, size * 4);
}
}   // namespace ns_VariableIntArrayImplementation_setAll_hkDataObjectDict

// @f4 0x1417d6fb0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1561
namespace ns_VariableIntArrayImplementation_setAll_uint {
struct VariableIntArrayImplementation;

struct VariableIntArrayImplementation
{
    virtual void vf0();
    virtual void getType();
    virtual void clear();
    virtual void reserve();
    virtual void setSize();
    virtual void getSize();
    virtual void getClass();
    virtual void getWorld();
    virtual void asStridedBasicArray();
    virtual void getUnderlyingIntegerSize();
    virtual void swizzleObjectMember();
    virtual void asVec();
    virtual void setVec();
    virtual void asString();
    virtual void setString();
    virtual void asReal();
    virtual void setReal();
    virtual void asInt();
    virtual void setInt();
    virtual void asInt64();
    virtual void setInt64();
    virtual void asObject();
    virtual void setObject();
    virtual void asArray();
    virtual void setArray();
    virtual void asHalf();
    virtual void setHalf();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
};


void VariableIntArrayImplementation_setAll_uint(VariableIntArrayImplementation* apArg1)
{
    apArg1->vf32();
}
}   // namespace ns_VariableIntArrayImplementation_setAll_uint

// @f4 0x1417d6fc0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1536
class VariableIntArrayImplementation_setAll_int64_Writer {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Reserve(int count);
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void WriteItem(int index, uint64_t value);

    void VariableIntArrayImplementation_setAll_int64(const uint64_t* values, int count);
};

// Reserves room for the values, then writes each one in order.
void VariableIntArrayImplementation_setAll_int64_Writer::VariableIntArrayImplementation_setAll_int64(const uint64_t* values, int count)
{
    Reserve(count);
    for (int index = 0; index < count; index++) {
        WriteItem(index, *values);
        values++;
    }
}

// @f4 0x1417d7020  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1545
namespace ns_VariableIntArrayImplementation_setAll_uint64 {
struct VariableIntArrayImplementation;

struct VariableIntArrayImplementation
{
    virtual void vf0();
    virtual void getType();
    virtual void clear();
    virtual void reserve();
    virtual void setSize();
    virtual void getSize();
    virtual void getClass();
    virtual void getWorld();
    virtual void asStridedBasicArray();
    virtual void getUnderlyingIntegerSize();
    virtual void swizzleObjectMember();
    virtual void asVec();
    virtual void setVec();
    virtual void asString();
    virtual void setString();
    virtual void asReal();
    virtual void setReal();
    virtual void asInt();
    virtual void setInt();
    virtual void asInt64();
    virtual void setInt64();
    virtual void asObject();
    virtual void setObject();
    virtual void asArray();
    virtual void setArray();
    virtual void asHalf();
    virtual void setHalf();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
};


void VariableIntArrayImplementation_setAll_uint64(VariableIntArrayImplementation* apArg1)
{
    apArg1->vf30();
}
}   // namespace ns_VariableIntArrayImplementation_setAll_uint64

// @f4 0x1417d7030  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2035
class VecArrayImplementation;

void VecArrayImplementation_setAll_signed(VecArrayImplementation*)
{
}

// @f4 0x1417d7040  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2034
namespace ns_VecArrayImplementation_setAll_char {
class VecArrayImplementation;

void VecArrayImplementation_setAll_char(VecArrayImplementation*)
{
}
}   // namespace ns_VecArrayImplementation_setAll_char

// @f4 0x1417d7050  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2036
class VecArrayImplementation;

void VecArrayImplementation_setAll_uchar(VecArrayImplementation*)
{
}

// @f4 0x1417d7060  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2037
namespace ns_VecArrayImplementation_setAll_short {
class VecArrayImplementation;

void VecArrayImplementation_setAll_short(VecArrayImplementation*)
{
}
}   // namespace ns_VecArrayImplementation_setAll_short

// @f4 0x1417d7070  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2038
class VecArrayImplementation;

void VecArrayImplementation_setAll_ushort(VecArrayImplementation*)
{
}

// @f4 0x1417d7080  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2039
namespace ns_VecArrayImplementation_setAll_hkDataObjectDict {
class VecArrayImplementation;

void VecArrayImplementation_setAll_hkDataObjectDict(VecArrayImplementation*)
{
}
}   // namespace ns_VecArrayImplementation_setAll_hkDataObjectDict

// @f4 0x1417d7090  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2040
class VecArrayImplementation;

void VecArrayImplementation_setAll_uint(VecArrayImplementation*)
{
}

// @f4 0x1417d70a0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2024
namespace ns_VecArrayImplementation_setAll_float {
namespace hkString
{
    void memCpy(void* dst, const void* src, int nbytes);
}

namespace hkTypeManager
{
    struct Type;
}

// Tuple size of an element type: the type's field at +0x10 when its tag (+0x00) is 9, otherwise -1.
int hkTypeManager_Type_getTupleSize(hkTypeManager::Type* type);

// hkDataWorldDict (Havok/Common/Serialize/Data/Dict/hkDataObjectDict.h): the dictionary that owns the array and
// allocates its storage. Only its start is known; the allocator pointer is what this function reads.
struct hkDataWorldDict
{
    void* vtable;                                   // 0x00
    unsigned short m_externalReferenceCount;        // 0x08  decremented by removeExternalReference
    unsigned short unk0A;                           // 0x0A
    int m_referenceCount;                           // 0x0C
    void* m_tracker;                                    // 0x10
    hkMemoryAllocator* m_allocator;                 // 0x18
};

// hkDataArrayImpl: the array interface of the data dictionaries (hkDataRefCounted with the two reference counts,
// then 38 more virtuals in the game's vtable; setAll(const float*, int) is its slot 28). The reference counts
// are all this function needs of it.
class hkDataArrayImpl
{
public:
    virtual ~hkDataArrayImpl();

    unsigned short m_externalReferenceCount;        // 0x08
    unsigned short unk0A;                           // 0x0A
    int m_referenceCount;                           // 0x0C
};

// src: PC_PDB_2019 0x1417d70a0
class VecArrayImplementation : public hkDataArrayImpl
{
public:
    hkArrayBase<float> m_data;                      // 0x10
    hkDataWorldDict* m_world;                       // 0x20
    hkTypeManager::Type* m_type;                    // 0x28

    virtual void setAll(const float* data, int size);
};

// Replaces the array's contents with size tuples of floats (tupleSize floats each), copied from data. New elements
// are zero filled first: the inlined _setSize reserves (doubling the capacity) and appends the default value.
// src: PC_PDB_2019 0x1417d70a0
void VecArrayImplementation::setAll(const float* data, int size)
{
    const int tupleSize = hkTypeManager_Type_getTupleSize(m_type);

    // Q14: the element count is spelled out at both uses. With a named count the compiler keeps the capacity in
    // edx and loads the allocator only after the cmovl of the inlined reserve (the original: ecx, loads first).
    m_data._setSize(*m_world->m_allocator, tupleSize * size, 0.0f);
    hkString::memCpy(m_data.begin(), data, tupleSize * size * sizeof(float));
}
}   // namespace ns_VecArrayImplementation_setAll_float

// @f4 0x1417d7150  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2033
namespace ns_VecArrayImplementation_setAll_hkBool {
class VecArrayImplementation;

void VecArrayImplementation_setAll_hkBool(VecArrayImplementation*)
{
}
}   // namespace ns_VecArrayImplementation_setAll_hkBool

// @f4 0x1417d7160  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2043
class VecArrayImplementation;

void VecArrayImplementation_setAll_hkHalf(VecArrayImplementation*)
{
}

// @f4 0x1417d7170  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2041
namespace ns_VecArrayImplementation_setAll_int64 {
class VecArrayImplementation;

void VecArrayImplementation_setAll_int64(VecArrayImplementation*)
{
}
}   // namespace ns_VecArrayImplementation_setAll_int64

// @f4 0x1417d7180  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2042
class VecArrayImplementation;

void VecArrayImplementation_setAll_uint64(VecArrayImplementation*)
{
}

// @f4 0x1417d7190  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1706
namespace ns_ArrayOfTuplesImplementation_View_setAll_uchar {
struct hkDataArrayImpl;

struct Vtable {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void (*unk90)(hkDataArrayImpl* self, uint32_t value, uint8_t code);
};

struct hkDataArrayImpl {
    Vtable* vtable;
};

struct ArrayOfTuplesImplementation {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_world;
    hkDataArrayImpl* m_impl;
};

struct View {
    uint64_t unk00;
    uint64_t unk08;
    ArrayOfTuplesImplementation* unk10;
    uint32_t unk18;
    uint32_t unk1c;
};

void ArrayOfTuplesImplementation_View_setAll_uchar(View* container, const unsigned char* v, int n)
{
    uint32_t offset = 0;
    int64_t i = 0;
    while (i < n) {
        hkDataArrayImpl* vobj = container->unk10->m_impl;
        vobj->vtable->unk90(vobj, container->unk18 + offset, v[i]);
        ++i;
        ++offset;
    }
}
}   // namespace ns_ArrayOfTuplesImplementation_View_setAll_uchar

// @f4 0x1417d7210  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1722
// src: reasoned (the backing array: Set in slot 18)
class Backing
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Set(int32_t index, int32_t value); // slot 18
};

// src: reasoned
struct Impl
{
    uint8_t            unk00[0x18];
    Backing* backing; // 0x18
};

// src: RTTI (ArrayOfTuplesImplementation::View)
struct ArrayOfTuplesView
{
    void ArrayOfTuplesImplementation_View_setAll_hkDataObjectDict(const int32_t* values, int32_t count);

    uint8_t         unk00[0x10];
    Impl* impl;  // 0x10
    int32_t         start; // 0x18
};

// Virtual slot 32: writes the values into the view's range of the backing array.
void ArrayOfTuplesView::ArrayOfTuplesImplementation_View_setAll_hkDataObjectDict(const int32_t* values, int32_t count)
{
    for (int32_t i = 0; i < count; ++i)
    {
        impl->backing->Set(start + i, values[i]);
    }
}

// @f4 0x1417d7290  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1714
namespace ns_ArrayOfTuplesImplementation_View_setAll_float {
// The object that receives one value per tuple.  The called entry is vtable
// slot 16 (offset 0x80).  src: reasoned name
class hkDataArrayImpl {
public:
    virtual void Slot0();
    virtual void getType();
    virtual void clear();
    virtual void reserve();
    virtual void setSize();
    virtual void getSize();
    virtual void getClass();
    virtual void getWorld();
    virtual void asStridedBasicArray();
    virtual void getUnderlyingIntegerSize();
    virtual void swizzleObjectMember();
    virtual void asVec();
    virtual void setVec();
    virtual void asString();
    virtual void setString();
    virtual void asReal();
    virtual void SetValue(int32_t index, float value);
};

// The implementation object behind a tuple view; its +0x18 member is the sink.
// src: reasoned name
struct TupleImpl {
    uint8_t m_pad[0x18];
    hkDataArrayImpl* m_sink;  // +0x18
};

// The tuple view, whose 29th virtual function (slot 28) is below.
// src: RTTI (ArrayOfTuplesImplementation::View)
class View {
public:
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
    virtual void SetValues(const float* values, int32_t count);

    uint8_t m_pad[0x08];
    TupleImpl* m_impl;  // +0x10
    int32_t m_base;     // +0x18
};

// Writes count values through the tuple sink, starting at the view's base index.
// src: reasoned name
void View::SetValues(const float* v, int32_t n)
{
    for (int32_t i = 0; i < n; ++i) {
        hkDataArrayImpl* sink = m_impl->m_sink;
        sink->SetValue(m_base + i, v[i]);
    }
}
}   // namespace ns_ArrayOfTuplesImplementation_View_setAll_float

// @f4 0x1417d7310  Havok/common/serialize/data/hkDataObjectImpl.h:148
namespace ns_hkDataArrayImpl_setAll_signed {
class hkDataArrayImpl
{
public:
    virtual void setAll(unsigned char const* p, int n);
};

// src: PC_PDB_2019 0x1417d7310
void hkDataArrayImpl::setAll(unsigned char const* p, int n)
{
}
}   // namespace ns_hkDataArrayImpl_setAll_signed

// @f4 0x1417d7320  Havok/common/serialize/data/hkDataObjectImpl.h:147
namespace ns_hkDataArrayImpl_setAll_char {
class hkDataArrayImpl
{
public:
    virtual void setAll(char const* p, int n);
};

// src: PC_PDB_2019 0x1417d7320
void hkDataArrayImpl::setAll(char const* p, int n)
{
}
}   // namespace ns_hkDataArrayImpl_setAll_char

// @f4 0x1417d7330  Havok/common/serialize/data/hkDataObjectImpl.h:149
namespace ns_hkDataArrayImpl_setAll_uchar {
class hkDataArrayImpl
{
public:
    virtual void setAll(unsigned short const* p, int n);
};

// src: PC_PDB_2019 0x1417d7330
void hkDataArrayImpl::setAll(unsigned short const* p, int n)
{
}
}   // namespace ns_hkDataArrayImpl_setAll_uchar

// @f4 0x1417d7340  Havok/common/serialize/data/hkDataObjectImpl.h:150

// src: PC_PDB_2019 0x1417d7340
void hkDataArrayImpl::setAll(short const* p, int n)
{
}

// @f4 0x1417d7350  Havok/common/serialize/data/hkDataObjectImpl.h:151

// src: PC_PDB_2019 0x1417d7350
void hkDataArrayImpl::setAll(unsigned int const* p, int n)
{
}

// @f4 0x1417d7360  Havok/common/serialize/data/hkDataObjectImpl.h:152
namespace ns_hkDataArrayImpl_setAll_hkDataObjectDict {
class hkDataArrayImpl
{
public:
    virtual void setAll(int const* p, int n);
};

// src: PC_PDB_2019 0x1417d7360
void hkDataArrayImpl::setAll(int const* p, int n)
{
}
}   // namespace ns_hkDataArrayImpl_setAll_hkDataObjectDict

// @f4 0x1417d7370  Havok/common/serialize/data/hkDataObjectImpl.h:153
namespace ns_hkDataArrayImpl_setAll_uint {
// src: PC_PDB_2019 (hkBool), 1 byte
class hkBool {
public:
    uint8_t m_bValue;
};

// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual void setAll(const hkBool* apValues, int n);
};

// The base data array stores nothing.
// src: PC_PDB_2019 0x1417d7370
void hkDataArrayImpl::setAll(const hkBool* apValues, int n)
{
}
}   // namespace ns_hkDataArrayImpl_setAll_uint

// @f4 0x1417d7380  Havok/common/serialize/data/hkDataObjectImpl.h:156
namespace ns_hkDataArrayImpl_setAll_float {
// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual void setAll(const float* apValues, int n);
};

// The base data array stores nothing.
// src: PC_PDB_2019 0x1417d7380
void hkDataArrayImpl::setAll(const float* apValues, int n)
{
}
}   // namespace ns_hkDataArrayImpl_setAll_float

// @f4 0x1417d7390  Havok/common/serialize/data/hkDataObjectImpl.h:146
namespace ns_hkDataArrayImpl_setAll_hkBool {
// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual void setAll(const __int64* apValues, int n);
};

// The base data array stores nothing.
// src: PC_PDB_2019 0x1417d7390
void hkDataArrayImpl::setAll(const __int64* apValues, int n)
{
}
}   // namespace ns_hkDataArrayImpl_setAll_hkBool

// @f4 0x1417d73a0  Havok/common/serialize/data/hkDataObjectImpl.h:157
namespace ns_hkDataArrayImpl_setAll_hkHalf {
// src: PC_PDB_2019 (hkHalf), 2 bytes
class hkHalf {
public:
    uint16_t m_uiValue;
};

// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual void setAll(const hkHalf* apValues, int n);
};

// The base data array stores nothing.
// src: PC_PDB_2019 0x1417d73a0
void hkDataArrayImpl::setAll(const hkHalf* apValues, int n)
{
}
}   // namespace ns_hkDataArrayImpl_setAll_hkHalf

// @f4 0x1417d73b0  Havok/common/serialize/data/hkDataObjectImpl.h:154
namespace ns_hkDataArrayImpl_setAll_int64 {
// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual void setAll(const unsigned __int64* apValues, int n);
};

// The base data array stores nothing.
// src: PC_PDB_2019 0x1417d73b0
void hkDataArrayImpl::setAll(const unsigned __int64* apValues, int n)
{
}
}   // namespace ns_hkDataArrayImpl_setAll_int64

// @f4 0x1417d73c0  Havok/common/serialize/data/hkDataObjectImpl.h:155
namespace ns_hkDataArrayImpl_setAll_uint64 {
// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual void setAll(const unsigned __int64* apValues, int n);
};

// The base data array stores nothing.
// src: PC_PDB_2019 0x1417d73c0
void hkDataArrayImpl::setAll(const unsigned __int64* apValues, int n)
{
}
}   // namespace ns_hkDataArrayImpl_setAll_uint64

// @f4 0x1417d73d0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2145
namespace ns_ArrayArrayImplementation_setArray {
// hkDataRefCounted: base with vtable and reference count  // src: PDB 1.10.155
class hkDataRefCounted {
public:
    void *__vtable;
    char pad_8[4];
    int32_t m_count;  // offset 0xC
};

// hkDataArrayImpl: array of pointers  // src: PDB 1.10.155
class hkDataArrayImpl : public hkDataRefCounted {
public:
    hkDataArrayImpl **m_data;  // offset 0x10
};

// BasicArrayImplementation<hkDataArrayImpl*> base  // src: PDB 1.10.155
class BasicArrayImplementation_hkDataArrayImpl {
public:
    void *__vtable;
    char pad_8[4];
    int32_t m_count;
    hkDataArrayImpl **m_data;  // offset 0x10
};

// ArrayArrayImplementation  // src: PDB 1.10.155
class ArrayArrayImplementation : public BasicArrayImplementation_hkDataArrayImpl {
public:
    void __fastcall setArray(int index, hkDataArrayImpl *impl);
};

// ArrayArrayImplementation::setArray  // src: PDB 1.10.155
void __fastcall ArrayArrayImplementation::setArray(int index, hkDataArrayImpl *impl)
{
    if (impl != nullptr)
        ++impl->m_count;
    hkDataArrayImpl *old = this->m_data[index];
    if (old != nullptr)
    {
        if (--old->m_count == 0)
        {
            void (**vtable)(hkDataRefCounted *, int) = (void (**)(hkDataRefCounted *, int))old->__vtable;
            vtable[0](old, 1);
        }
    }
    this->m_data[index] = impl;
}
}   // namespace ns_ArrayArrayImplementation_setArray

// @f4 0x1417d7430  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1844
namespace ns_ArrayOfTuplesImplementation_setArray {
class hkDataClassImpl;
class hkDataObjectImpl;
class hkDataWorld;
class hkDataWorldDict;
class hkHalf;
class hkBool;
struct hkResult;
struct hkStridedBasicArray;

// src: PDB 1.10.155 for the type names. The subtype names describe the values copied below.
class hkTypeManager
{
public:
    enum SubType
    {
        SUB_TYPE_BYTE = 2,
        SUB_TYPE_REAL,
        SUB_TYPE_INT,
        SUB_TYPE_CSTRING,
        SUB_TYPE_CLASS,
        SUB_TYPE_POINTER
    };

    struct Type
    {
        SubType m_subType;
    };
};

// src: RTTI and the reference-counted base layout.
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();

private:
    mutable int m_count;
    mutable int m_externalCount;
};

// src: PDB 1.10.155 for the accessors and mutators.
class hkDataArrayImpl : public hkDataRefCounted
{
public:
    virtual const hkTypeManager::Type* getType() const;
    virtual const hkDataClassImpl* getClass() const;
    virtual hkDataWorld* getWorld() const;
    virtual int getSize() const;
    virtual void clear();
    virtual void reserve(int size);
    virtual void setSize(int size);
    virtual const float* asVec(int index) const;
    virtual void setVec(int index, const float* value);
    virtual hkHalf asHalf(int index) const;
    virtual void setHalf(int index, hkHalf value);
    virtual hkResult asStridedBasicArray(hkStridedBasicArray& array);

    virtual const char* asString(int index) const;
    virtual void setString(int index, const char* value);
    virtual float asReal(int index) const;
    virtual void setReal(int index, float value);
    virtual int asInt(int index) const;
    virtual void setInt(int index, int value);
    virtual int64_t asInt64(int index) const;
    virtual void setInt64(int index, int64_t value);
    virtual hkDataObjectImpl* asObject(int index) const;
    virtual void setObject(int index, hkDataObjectImpl* value);
    virtual hkDataArrayImpl* asArray(int index) const;
    virtual void setArray(int index, hkDataArrayImpl* source);

    virtual hkDataArrayImpl* swizzleObjectMember(const char* name) const;
    virtual void setAll(const signed char* values, int size);
    virtual void setAll(const char* values, int size);
    virtual void setAll(const unsigned char* values, int size);
    virtual void setAll(const short* values, int size);
    virtual void setAll(const unsigned short* values, int size);
    virtual void setAll(const int* values, int size);
    virtual void setAll(const unsigned int* values, int size);
    virtual void setAll(const int64_t* values, int size);
    virtual void setAll(const uint64_t* values, int size);
    virtual void setAll(const float* values, int size);
    virtual void setAll(const hkBool* values, int size);
    virtual void setAll(const hkHalf* values, int size);
    virtual void reservedArraySlot();
    virtual int getUnderlyingIntegerSize() const;
};

// src: PC_PDB_2019 0x1417d7430 for the tuple array layout.
struct ArrayOfTuplesImplementation : public hkDataArrayImpl
{
    virtual void setArray(int idx, hkDataArrayImpl* src);

    hkDataWorldDict* m_world;
    hkDataArrayImpl* m_impl;
    int m_tupleCount;
    ArrayOfTuplesImplementation* m_swizzle;
};

// src: PC_PDB_2019 0x1417d7430
void ArrayOfTuplesImplementation::setArray(int idx, hkDataArrayImpl* src)
{
    // Q14: Keep a reference to the tuple width for the start calculation and the loop bounds.
    const int& tupleCount = m_tupleCount;
    // Q14: Use the same local for the incoming tuple index and each element loop.
    int element = idx;
    const int tupleStart = tupleCount * element;
    const int subtype = src->getType()->m_subType;
    switch (subtype)
    {
    case hkTypeManager::SUB_TYPE_BYTE:
        for (element = 0; element < tupleCount; ++element)
        {
            const int value = src->asInt(element);
            m_impl->setInt(tupleStart + element, value);
        }
        break;

    case hkTypeManager::SUB_TYPE_REAL:
        for (element = 0; element < tupleCount; ++element)
        {
            const float value = src->asReal(element);
            m_impl->setReal(tupleStart + element, value);
        }
        break;

    case hkTypeManager::SUB_TYPE_CLASS:
        for (element = 0; element < tupleCount; ++element)
        {
            hkDataObjectImpl* value = src->asObject(element);
            m_impl->setObject(tupleStart + element, value);
        }
        break;

    case hkTypeManager::SUB_TYPE_CSTRING:
        for (element = 0; element < tupleCount; ++element)
        {
            const char* value = src->asString(element);
            m_impl->setString(tupleStart + element, value);
        }
        break;

    case hkTypeManager::SUB_TYPE_POINTER:
        for (element = 0; element < tupleCount; ++element)
        {
            hkDataObjectImpl* value = src->asObject(element);
            m_impl->setObject(tupleStart + element, value);
        }
        break;

    case hkTypeManager::SUB_TYPE_INT:
        for (element = 0; element < tupleCount; ++element)
        {
            if (src->getUnderlyingIntegerSize() == 0)
            {
                const int value = src->asInt(element);
                m_impl->setInt(tupleStart + element, value);
            }
            else
            {
                const int64_t value = src->asInt64(element);
                m_impl->setInt64(tupleStart + element, value);
            }
        }
        break;

    default:
        break;
    }
}
}   // namespace ns_ArrayOfTuplesImplementation_setArray

// @f4 0x1417d7650  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1741
namespace ns_ArrayOfTuplesImplementation_View_setArray {


struct View {
    void* unk00;          // 00
    void* unk08;          // 08
    ArrayOfTuplesImplementation* owner;      // 10
    int base;             // 18
};

// src: reasoned; stores the value through slot 24 of the owner target, with the index offset by this view base. Name unknown.
void ArrayOfTuplesImplementation_View_setArray(const View* view, int index, hkDataArrayImpl* val)
{
    view->owner->m_impl->setArray(index + view->base, val);
}
}   // namespace ns_ArrayOfTuplesImplementation_View_setArray

// @f4 0x1417d7670  Havok/common/serialize/data/hkDataObjectImpl.h:140
namespace ns_hkDataArrayImpl_setArray {
// src: PC_PDB_2019 (hkHalf), 2 bytes
class hkHalf {
public:
    uint16_t m_uiValue;
};

// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual void setHalf(int index, hkHalf val);
};

// The base data array stores nothing.
// src: PC_PDB_2019 0x1417d7670
void hkDataArrayImpl::setHalf(int index, hkHalf val)
{
}
}   // namespace ns_hkDataArrayImpl_setArray

// @f4 0x1417d7680  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1474
namespace ns_VariableIntArrayImplementation_setHalf {
// VariableIntArrayImplementation, virtual function slot 26: writes one element of the array this
// object holds data for, and says nothing back. The index is signed and is not checked, so the
// caller is trusted to stay inside the array; the element count is left alone, which is why this is
// a write into an array that already exists rather than an append.
// src: RTTI (VariableIntArrayImplementation, virtual function slot 26)
// The slot was measured, not taken: this address is the entry 26 slots into the table at
// 0x142dc7fc8, and the complete object locator in the slot before that table names the same class
// (its type descriptor reads ".?AUVariableIntArrayImplementation@@", so the class is a struct). The
// entry holds this address itself rather than a thunk. Nothing in the image words the operation - the
// only symbols for this class are its vtable and its descriptor - so the member keeps its
// placeholder name.

// What the caller hands over to be stored: one value. Only this field is read.
struct hkHalf
{
    uint16_t m_value;
};

// The array, as far as this write reaches: the data pointer, and nothing else. The bytes before it
// are not touched here, so they stay unnamed.
struct VariableIntArrayImplementation
{
    uint8_t unknown00[0x20];   // +0x00
    int* elements;             // +0x20

    void setHalf(int index, hkHalf value);
};

// Puts value into the element at index.
void VariableIntArrayImplementation::setHalf(int index, hkHalf val)
{
    elements[index] = val.m_value;
}
}   // namespace ns_VariableIntArrayImplementation_setHalf

// @f4 0x1417d7690  Havok/common/serialize/data/hkDataObjectImpl.h:143
namespace ns_hkDataArrayImpl_setHalf {
// src: PC_PDB_2019 (hkHalf), 2 bytes
class hkHalf {
public:
    uint16_t m_uiValue;
};

// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual void setHalf(int index, hkHalf val);
};

// The base data array stores nothing.
// src: PC_PDB_2019 0x1417d7690
void hkDataArrayImpl::setHalf(int index, hkHalf val)
{
}
}   // namespace ns_hkDataArrayImpl_setHalf

// @f4 0x1417d76a0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1772
namespace ns_ArrayOfTuplesImplementation_setImpl {
struct ArrayOfTuplesImplementation;

struct hkDataArrayImpl {
    virtual void Release(int flag);
    uint8_t unk08[4];
    long m_count;
};

struct ArrayOfTuplesImplementation {
    uint8_t unk00[0x18];
    hkDataArrayImpl* m_impl;
};

extern "C" void ArrayOfTuplesImplementation_setImpl(ArrayOfTuplesImplementation* self, hkDataArrayImpl* impl)
{
    if (impl != nullptr) {
        ++impl->m_count;
    }
    hkDataArrayImpl* old = self->m_impl;
    if (old != nullptr) {
        if (--old->m_count == 0) {
            old->Release(1);
        }
    }
    self->m_impl = impl;
}
}   // namespace ns_ArrayOfTuplesImplementation_setImpl

// @f4 0x1417d76f0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1625
namespace ns_ByteArrayImplementation_setInt64 {
// src: reasoned layout: an element array at +0x10
struct ByteArrayImplementation {
    void* unk00;  // 00
    void* unk08;  // 08
    unsigned char* m_data_m_data;  // 10
};

// src: reasoned; stores byte i. Name unknown.
void ByteArrayImplementation_setInt64(ByteArrayImplementation* array, int i, unsigned char val)
{
    array->m_data_m_data[i] = val;
}
}   // namespace ns_ByteArrayImplementation_setInt64

// @f4 0x1417d7700  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1524
struct IndexedPointerTable {
    uint8_t unk00[0x18];
    int32_t state;
    uint8_t unk1C[0x14];
    void** entries;
    uint8_t unk38[0x08];
    uint8_t dirty;
};

void VariableIntArrayImplementation_reallocateArray(IndexedPointerTable* table);

void VariableIntArrayImplementation_setInt64(IndexedPointerTable* table, int index, void* value)
{
    IndexedPointerTable& ref = *table;
    if (ref.state != 1)
        VariableIntArrayImplementation_reallocateArray(table);
    ref.dirty = 1;
    void*** slot = &ref.entries;
    size_t offset = static_cast<size_t>(static_cast<int64_t>(index));
    (*slot)[offset] = value;
}

// @f4 0x1417d7740  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1739
namespace ns_ArrayOfTuplesImplementation_View_setInt64 {
// src: reasoned; the object the view forwards to
class hkDataArrayImpl {
public:
    virtual void Slot00();
    virtual void getType();
    virtual void clear();
    virtual void reserve();
    virtual void setSize();
    virtual void getSize();
    virtual void getClass();
    virtual void getWorld();
    virtual void asStridedBasicArray();
    virtual void getUnderlyingIntegerSize();
    virtual void swizzleObjectMember();
    virtual void asVec();
    virtual void setVec();
    virtual void asString();
    virtual void setString();
    virtual void asReal();
    virtual void setReal();
    virtual void asInt();
    virtual void setInt();
    virtual void asInt64();
    virtual void setInt64(int index, void* value);
};

struct ArrayOfTuplesImplementation {
    char unk00[0x18];
    hkDataArrayImpl* m_impl;  // 18
};

struct View {
    void* unk00;          // 00
    void* unk08;          // 08
    ArrayOfTuplesImplementation* owner;      // 10
    int base;             // 18
};

// src: reasoned; stores the value through slot 20 of the owner target, with the index offset by this view base. Name unknown.
void ArrayOfTuplesImplementation_View_setInt64(const View* view, int index, void* val)
{
    view->owner->m_impl->setInt64(index + view->base, val);
}
}   // namespace ns_ArrayOfTuplesImplementation_View_setInt64

// @f4 0x1417d7760  Havok/common/serialize/data/hkDataObjectImpl.h:138
namespace ns_hkDataArrayImpl_setInt64 {
// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual void setInt64(int index, __int64 val);
};

// The base data array stores nothing.
// src: PC_PDB_2019 0x1417d7760
void hkDataArrayImpl::setInt64(int index, __int64 val)
{
}
}   // namespace ns_hkDataArrayImpl_setInt64

// @f4 0x1417d7770  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1624
namespace ns_ByteArrayImplementation_setInt {
// src: reasoned layout: an element array at +0x10
struct ByteArrayImplementation {
    void* unk00;  // 00
    void* unk08;  // 08
    unsigned char* m_data_m_data;  // 10
};

// src: reasoned; stores byte i (a second accessor). Name unknown.
void ByteArrayImplementation_setInt(ByteArrayImplementation* array, int i, unsigned char val)
{
    array->m_data_m_data[i] = val;
}
}   // namespace ns_ByteArrayImplementation_setInt

// @f4 0x1417d7780  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1494
class DispatchInterface_2a {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual uint64_t Invoke(uint64_t, int64_t) = 0;
};

uint64_t VariableIntArrayImplementation_setInt(uint64_t self, uint64_t index, uint64_t val)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self + 0x18);
    if (!(value1 != 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x20);
        *reinterpret_cast<uint32_t*>(value2 + (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(index)))) * 4)) = static_cast<uint32_t>(val);
        *reinterpret_cast<uint8_t*>(self + 0x40) = 1;
        return value2;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_2a*>(self)->Invoke(index, static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(val))));
    *reinterpret_cast<uint8_t*>(self + 0x40) = 1;
    return callResult1;
}

// @f4 0x1417d77c0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1738
namespace ns_ArrayOfTuplesImplementation_View_setInt {
// src: reasoned; the object the view forwards to
class hkDataArrayImpl {
public:
    virtual void Slot00();
    virtual void getType();
    virtual void clear();
    virtual void reserve();
    virtual void setSize();
    virtual void getSize();
    virtual void getClass();
    virtual void getWorld();
    virtual void asStridedBasicArray();
    virtual void getUnderlyingIntegerSize();
    virtual void swizzleObjectMember();
    virtual void asVec();
    virtual void setVec();
    virtual void asString();
    virtual void setString();
    virtual void asReal();
    virtual void setReal();
    virtual void asInt();
    virtual void setInt(int index, void* value);
};

struct ArrayOfTuplesImplementation {
    char unk00[0x18];
    hkDataArrayImpl* m_impl;  // 18
};

struct View {
    void* unk00;          // 00
    void* unk08;          // 08
    ArrayOfTuplesImplementation* owner;      // 10
    int base;             // 18
};

// src: reasoned; stores the value through slot 18 of the owner target, with the index offset by this view base. Name unknown.
void ArrayOfTuplesImplementation_View_setInt(const View* view, int index, void* val)
{
    view->owner->m_impl->setInt(index + view->base, val);
}
}   // namespace ns_ArrayOfTuplesImplementation_View_setInt

// @f4 0x1417d77e0  Havok/common/serialize/data/hkDataObjectImpl.h:137
namespace ns_hkDataArrayImpl_setInt {
// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual void setInt(int index, int val);
};

// The base data array stores nothing.
// src: PC_PDB_2019 0x1417d77e0
void hkDataArrayImpl::setInt(int index, int val)
{
}
}   // namespace ns_hkDataArrayImpl_setInt

// @f4 0x1417d77f0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:666
namespace ns_hkDataClassDict_setMemberDefault {
struct hkDataClassDict
{
    uint8_t pad0[0x40];
    void* m_memberInfo_m_data;
    int m_memberInfo_m_size;
    void setMemberDefault(void* name, void* valuePtr);
};

struct Object2
{
    void* m0;
};

void hkDataClassDict::setMemberDefault(void* name, void* valuePtr)
{
    int value7;
    int value;
    __int64 value2;
    void* value3;
    int cur;
    __int64 cur2;
    Object2* cur3;
    void* value8;
    value = m_memberInfo_m_size - 1;
    value2 = (__int64)value;
    value3 = (uint8_t*)m_memberInfo_m_data + (value2 << 5);
    if (value >= 0)
    {
        cur = value;
        cur2 = value2;
        cur3 = (Object2*)value3;
        do
        {
            if (cur3->m0 == name)
            {
                value7 = cur;
                goto L_35;
            }
            cur = cur - 1;
            cur2 = cur2 - 1;
            cur3 = (Object2*)((uint8_t*)cur3 - 0x20);
        } while ((cur2) >= 0);
    }
    value7 = -1;
L_35: ;
    value8 = m_memberInfo_m_data;
    (*(void**)((uint8_t*)value8 + ((__int64)value7 << 5) + 0x18)) = valuePtr;
}
}   // namespace ns_hkDataClassDict_setMemberDefault

// @f4 0x1417d7840  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2093

struct PointerArrayImplementation {
    uint8_t unk00[0x10];
    hkDataObjectImpl** m_data_m_data;
};

// Stores a counted object at the index, taking a reference to it and dropping the old one.
void PointerArrayImplementation_setObject(PointerArrayImplementation* array, int32_t index, hkDataObjectImpl* object)
{
    if (object)
        ++object->m_count;
    hkDataObjectImpl* old = array->m_data_m_data[index];
    if (old && --old->m_count == 0)
        delete old;
    array->m_data_m_data[index] = object;
}

// @f4 0x1417d78a0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2621
namespace ns_StructArrayImplementation_setObject {
struct MemberData {
    void* m_memberName;
    void* m_values;
};

struct hkDataObject_Value {
    hkDataObjectImpl* a;
    void* b;
    hkDataObject_Value() {}
    hkDataObject_Value(const hkDataObject_Value& o) : a(o.a), b(o.b) {}
};

struct hkDataObjectImpl {
    virtual void Delete(uint32_t flags);
    virtual void getHandle();
    virtual void getClass();
    virtual hkDataObject_Value Get(void* key);

    uint32_t m_memSizeAndExternalCount;
    int32_t m_count;
};

void hkDataArrayImpl_set(void* target, uint32_t id, const hkDataObject_Value& value);

class StructArrayImplementation {
public:
    char pad00[0x10];
    MemberData* entries;
    int32_t count;

    void StructArrayImplementation_setObject(int id, hkDataObjectImpl* visitor);
};

void StructArrayImplementation::StructArrayImplementation_setObject(int index, hkDataObjectImpl* val)
{
    ++val->m_count;
    for (int i = 0; i < count; ++i) {
        MemberData* e = &entries[i];
        hkDataArrayImpl_set(e->m_values, index, val->Get(e->m_memberName));
    }
    if (--val->m_count == 0)
        val->Delete(1);
}
}   // namespace ns_StructArrayImplementation_setObject

// @f4 0x1417d7950  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1740
namespace ns_ArrayOfTuplesImplementation_View_setObject {
class hkDataObjectImpl;
// src: reasoned; the object the view forwards to
class hkDataArrayImpl {
public:
    virtual void Slot00();
    virtual void getType();
    virtual void clear();
    virtual void reserve();
    virtual void setSize();
    virtual void getSize();
    virtual void getClass();
    virtual void getWorld();
    virtual void asStridedBasicArray();
    virtual void getUnderlyingIntegerSize();
    virtual void swizzleObjectMember();
    virtual void asVec();
    virtual void setVec();
    virtual void asString();
    virtual void setString();
    virtual void asReal();
    virtual void setReal();
    virtual void asInt();
    virtual void setInt();
    virtual void asInt64();
    virtual void setInt64();
    virtual void asObject();
    virtual void setObject(int index, void* value);
};

struct ArrayOfTuplesImplementation {
    char unk00[0x18];
    hkDataArrayImpl* m_impl;  // 18
};

struct View {
    void* unk00;          // 00
    void* unk08;          // 08
    ArrayOfTuplesImplementation* owner;      // 10
    int base;             // 18
};

// src: reasoned; stores the value through slot 22 of the owner target, with the index offset by this view base. Name unknown.
void ArrayOfTuplesImplementation_View_setObject(const View* view, int index, hkDataObjectImpl* val)
{
    view->owner->m_impl->setObject(index + view->base, val);
}
}   // namespace ns_ArrayOfTuplesImplementation_View_setObject

// @f4 0x1417d7970  Havok/common/serialize/data/hkDataObjectImpl.h:139
namespace ns_hkDataArrayImpl_setObject {

// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual void setObject(int index, hkDataObjectImpl* val);
};

// The base data array stores nothing.
// src: PC_PDB_2019 0x1417d7970
void hkDataArrayImpl::setObject(int index, hkDataObjectImpl* val)
{
}
}   // namespace ns_hkDataArrayImpl_setObject

// @f4 0x1417d7980  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:709
namespace ns_hkDataClassDict_setParent {
struct Parent
{
    virtual ~Parent();
    int state;
    int references;
};
class hkDataWorldDict;
struct hkDataClassDict
{
    virtual ~hkDataClassDict();
    void* type;
    hkDataWorldDict* m_world;
    void* m_name;
    void* defaults;
    Parent* m_parent;
    void hkDataClassDict_setParent(Parent* replacement);
};
// src: New Vegas Havok reference-counted parent assignment.
void hkDataClassDict::hkDataClassDict_setParent(Parent* newParent)
{
    if (newParent)
        ++newParent->references;
    Parent* previous = m_parent;
    if (previous && --previous->references == 0)
        delete previous;
    m_parent = newParent;
}
}   // namespace ns_hkDataClassDict_setParent

// @f4 0x1417d79d0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1906
namespace ns_RealArrayImplementation_setReal {
// src: reasoned layout: an element array at +0x10
struct RealArrayImplementation {
    void* unk00;  // 00
    void* unk08;  // 08
    float* m_data_m_data;  // 10
};

// src: reasoned; stores float element i. Name unknown.
void RealArrayImplementation_setReal(RealArrayImplementation* array, int i, float val)
{
    array->m_data_m_data[i] = val;
}
}   // namespace ns_RealArrayImplementation_setReal

// @f4 0x1417d79e0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1939
namespace ns_RealArrayView_setReal {
// src: reasoned layout: an element array at +0x18
class hkDataWorldDict;
struct RealArrayView {
    void* unk00;  // 00
    void* unk08;  // 08
    hkDataWorldDict* m_world;  // 10
    float* m_data;  // 18
};

// src: reasoned; stores float element i. Name unknown.
void RealArrayView_setReal(RealArrayView* array, int i, float val)
{
    array->m_data[i] = val;
}
}   // namespace ns_RealArrayView_setReal

// @f4 0x1417d79f0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1737
namespace ns_ArrayOfTuplesImplementation_View_setReal {
// src: reasoned; the object the view forwards to
class hkDataArrayImpl {
public:
    virtual void Slot00();
    virtual void getType();
    virtual void clear();
    virtual void reserve();
    virtual void setSize();
    virtual void getSize();
    virtual void getClass();
    virtual void getWorld();
    virtual void asStridedBasicArray();
    virtual void getUnderlyingIntegerSize();
    virtual void swizzleObjectMember();
    virtual void asVec();
    virtual void setVec();
    virtual void asString();
    virtual void setString();
    virtual void asReal();
    virtual void setReal(int index, float value);
};

struct ArrayOfTuplesImplementation {
    char unk00[0x18];
    hkDataArrayImpl* m_impl;  // 18
};

struct View {
    void* unk00;          // 00
    void* unk08;          // 08
    ArrayOfTuplesImplementation* owner;      // 10
    int base;             // 18
};

// src: reasoned; stores the value through slot 16 of the owner target, with the index offset by this view base. Name unknown.
void ArrayOfTuplesImplementation_View_setReal(const View* view, int index, float val)
{
    view->owner->m_impl->setReal(index + view->base, val);
}
}   // namespace ns_ArrayOfTuplesImplementation_View_setReal

// @f4 0x1417d7a10  Havok/common/serialize/data/hkDataObjectImpl.h:136
namespace ns_hkDataArrayImpl_setReal {
// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual void setReal(int index, float val);
};

// The base data array stores nothing.
// src: PC_PDB_2019 0x1417d7a10
void hkDataArrayImpl::setReal(int index, float val)
{
}
}   // namespace ns_hkDataArrayImpl_setReal

// @f4 0x1417d7a20  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1314
namespace ns_BasicArrayImplementation_unsigned_char_setSize {
// Resizes the owner's byte array (+0x10) to n, zero-filling new entries, using the allocator its context (+0x20)
// keeps at +0x18. src: Havok (hkArrayBase<T>::_setSize(alloc, n, fill)); the owner's real name is unknown.



// src: Havok (hkArrayUtil::_reserve)
hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

// src: Havok (hkArrayUtil::construct with a fill value)
template <class T>
inline void Construct(T* p, int n, const T& fill)
{
    for (int i = 0; i < n; ++i)
        p[i] = fill;
}

// src: Havok (hkArrayBase<T>)
template <class T>
class LocalHkArrayBase
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

template <class T>
void LocalHkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    if (getCapacity() < n) {
        int capacity2 = 2 * getCapacity();
        int newCapacity = (n < capacity2) ? capacity2 : n;
        hkArrayUtil_reserve(alloc, this, newCapacity, sizeof(T));
    }
    Construct(m_data + m_size, n - m_size, fill);
    m_size = n;
}

struct Context
{
    char unk00[0x18];
    hkMemoryAllocator* allocator;   // 18
};

struct Owner
{
    void Resize(int n);

    char unk00[0x10];
    LocalHkArrayBase<uint8_t> values;   // 10
    Context* context;              // 20
};

void Owner::Resize(int n)
{
    values._setSize(*context->allocator, n, 0);
}
}   // namespace ns_BasicArrayImplementation_unsigned_char_setSize

// @f4 0x1417d7aa0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1314
namespace ns_BasicArrayImplementation_float_setSize {
// Resizes the owner's 32-bit array (+0x10) to n, zero-filling new entries, using the allocator its context (+0x20)
// keeps at +0x18. src: Havok (hkArrayBase<T>::_setSize(alloc, n, fill)); the owner's real name is unknown.



// src: Havok (hkArrayUtil::_reserve)
hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

// src: Havok (hkArrayUtil::construct with a fill value)
template <class T>
inline void Construct(T* p, int n, const T& fill)
{
    for (int i = 0; i < n; ++i)
        p[i] = fill;
}

// src: Havok (hkArrayBase<T>)
template <class T>
class LocalHkArrayBase
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

template <class T>
void LocalHkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    if (getCapacity() < n) {
        int capacity2 = 2 * getCapacity();
        int newCapacity = (n < capacity2) ? capacity2 : n;
        hkArrayUtil_reserve(alloc, this, newCapacity, sizeof(T));
    }
    Construct(m_data + m_size, n - m_size, fill);
    m_size = n;
}

struct Context
{
    char unk00[0x18];
    hkMemoryAllocator* allocator;   // 18
};

struct Owner
{
    void Resize(int n);

    char unk00[0x10];
    LocalHkArrayBase<uint32_t> values;  // 10
    Context* context;              // 20
};

void Owner::Resize(int n)
{
    values._setSize(*context->allocator, n, 0);
}
}   // namespace ns_BasicArrayImplementation_float_setSize

// @f4 0x1417d7b20  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1314
namespace ns_BasicArrayImplementation_char_setSize {
struct Array
{
    uint64_t* data;
    int32_t count;
    int32_t capacityAndFlags;
};

class hkMemoryAllocator;

struct Object
{
    uint8_t unknown000[0x10];
    Array array;
    hkDataWorldDict* holder;
};

extern "C" void hkArrayUtil_reserve(uint32_t* amount, void* allocator, Array* array, int32_t requiredCapacity, int32_t elementSize);

void BasicArrayImplementation_char_setSize(Object* object, int32_t count)
{
    Array* array = &object->array;
    int32_t capacity = array->capacityAndFlags & 0x3fffffff;
    if (capacity < count) {
        int32_t required = count;
        int32_t doubled = capacity + capacity;
        if (count < doubled) required = doubled;
        uint32_t amount;
        void* allocator = object->holder->m_allocator;
        hkArrayUtil_reserve(&amount, allocator, array, required, 8);
    }
    int32_t oldCount = array->count;
    int32_t delta = count - oldCount;
    uint64_t* dest = array->data + oldCount;
    for (int32_t i = 0; i < delta; ++i)
        dest[i] = 0;
    array->count = count;
}
}   // namespace ns_BasicArrayImplementation_char_setSize

// @f4 0x1417d7ba0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1314
namespace ns_BasicArrayImplementation_hkDataArrayImpl_setSize {
struct Array
{
    uint64_t* data;
    int32_t count;
    int32_t capacityAndFlags;
};

class hkMemoryAllocator;
struct hkDataWorldDict
{
    uint8_t unknown000[0x18];
    hkMemoryAllocator* m_allocator;
};

struct Object
{
    uint8_t unknown000[0x10];
    Array array;
    hkDataWorldDict* holder;
};

extern "C" void hkArrayUtil_reserve(uint32_t* amount, void* allocator, Array* array, int32_t requiredCapacity, int32_t elementSize);

void BasicArrayImplementation_hkDataArrayImpl_setSize(Object* object, int32_t count)
{
    Array* array = &object->array;
    int32_t capacity = array->capacityAndFlags & 0x3fffffff;
    if (capacity < count) {
        int32_t required = count;
        int32_t doubled = capacity + capacity;
        if (count < doubled) required = doubled;
        uint32_t amount;
        void* allocator = object->holder->m_allocator;
        hkArrayUtil_reserve(&amount, allocator, array, required, 8);
    }
    int32_t oldCount = array->count;
    int32_t delta = count - oldCount;
    uint64_t* dest = array->data + oldCount;
    for (int32_t i = 0; i < delta; ++i)
        dest[i] = 0;
    array->count = count;
}
}   // namespace ns_BasicArrayImplementation_hkDataArrayImpl_setSize

// @f4 0x1417d7c20  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1314
namespace ns_BasicArrayImplementation_hkDataObjectImpl_setSize {
// Havok growable array base; the low 30 bits of m_capacityAndFlags hold the
// element capacity. // src: PDB 1.10.155
struct hkArrayBaseImpl {
	void** m_data;             // +0x00
	int m_size;                // +0x08
	int m_capacityAndFlags;    // +0x0c
};


// hkArrayUtil::_reserve  // src: PDB 1.10.155
void hkArrayUtil_reserve(hkResult* result, void* allocator, void** ppData, uint32_t capacity, uint32_t itemSize);

class hkMemoryAllocator;

struct BasicArrayImplementationImpl {
	char pad[0x10];
	hkArrayBaseImpl m_data;    // +0x10
	hkDataWorldDict* m_world;        // +0x20
};

// BasicArrayImplementation<hkDataObjectImpl*>::setSize  // src: PDB 1.10.155
void BasicArrayImplementation_hkDataObjectImpl_setSize(BasicArrayImplementationImpl* thisPtr, int size)
{
	hkArrayBaseImpl* p_m_data = &thisPtr->m_data;
	int capacity = p_m_data->m_capacityAndFlags & 0x3FFFFFFF;
	if (capacity < size)
	{
		int doubled = capacity + capacity;
		int newCapacity = size;
		if (size < doubled)
			newCapacity = doubled;
		hkResult result;
		hkArrayUtil_reserve(&result, thisPtr->m_world->m_allocator, (void**)p_m_data, newCapacity, 8);
	}
	int oldSize = p_m_data->m_size;
	int added = size - oldSize;
	void** destination = p_m_data->m_data + oldSize;
	for (int i = 0; i < added; ++i)
		destination[i] = nullptr;
	p_m_data->m_size = size;
}
}   // namespace ns_BasicArrayImplementation_hkDataObjectImpl_setSize

// @f4 0x1417d7ca0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2157
namespace ns_ArrayArrayImplementation_setSize {
// src: PC_PDB_2019 0x1417d7ca0

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() {}
    unsigned short m_memSize;
    unsigned short m_flags;
    mutable int m_count;

    void removeReference() const
    {
        if (--m_count == 0)
        {
            delete this;
        }
    }
};

class hkDataArrayImpl : public hkDataRefCounted
{
};

struct hkDataWorldDict
{
    char m_pad[0x18];
    hkMemoryAllocator* m_allocator;
};

template <class T>
struct BasicArrayImplementation : public hkDataRefCounted
{
    hkArrayBase<T> m_data;       // +0x10
    hkDataWorldDict* m_world;    // +0x20

    virtual void slot1() {}
    virtual void slot2() {}
    virtual void slot3() {}
    virtual void setSize(int n) {}
};

struct ArrayArrayImplementation : public BasicArrayImplementation<hkDataArrayImpl*>
{
    void* m_extra;               // +0x28 (size 48)
    virtual void setSize(int n);
};

void ArrayArrayImplementation::setSize(int n)
{
    int sz = m_data.getSize();
    if (n < sz)
    {
        for (int i = n; i < m_data.getSize(); ++i)
        {
            if (m_data[i])
            {
                m_data[i]->removeReference();
            }
        }
    }
    m_data._setSize(*m_world->m_allocator, n, (hkDataArrayImpl*)0);
}
}   // namespace ns_ArrayArrayImplementation_setSize

// @f4 0x1417d7d70  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1828
namespace ns_ArrayOfTuplesImplementation_setSize {
class hkDataArrayImpl {
public:
    virtual void Slot00();
    virtual void getType();
    virtual void clear();
    virtual void reserve();
    virtual void* setSize(int offset);
};

struct ArrayOfTuplesImplementation {
    char unk00[0x18];
    hkDataArrayImpl* m_impl;  // 18
    int m_tupleCount;                // 20
};

// src: reasoned; slot 4 of the target with the index scaled by the stride. Name unknown.
void* ArrayOfTuplesImplementation_setSize(ArrayOfTuplesImplementation* view, int n)
{
    return view->m_impl->setSize(view->m_tupleCount * n);
}
}   // namespace ns_ArrayOfTuplesImplementation_setSize

// @f4 0x1417d7d90  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1949
namespace ns_RealArrayView_setSize {
class RealArrayView;

void RealArrayView_setSize(RealArrayView*)
{
}
}   // namespace ns_RealArrayView_setSize

// @f4 0x1417d7da0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2657
struct ChildEntry {
    uint64_t unk00;
    void* node;
};

struct ChildContainer {
    uint64_t unk00;
    uint64_t unk08;
    ChildEntry* entries;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t mode;
    uint32_t unk34;
    uint32_t unk38;
};

struct ChildNodeVtable {
    void* slot0;
    void* slot1;
    void* slot2;
    void* slot3;
    void (*apply)(void* self, uint32_t mode);
};

struct ChildNode {
    ChildNodeVtable* vtable;
};

void StructArrayImplementation_setSize(ChildContainer* container, uint32_t mode)
{
    container->mode = mode;
    for (int i = 0; i < (int)container->unk18; ++i) {
        ChildNode* node = (ChildNode*)container->entries[i].node;
        node->vtable->apply(node, mode);
    }
}

// @f4 0x1417d7e10  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1409
namespace ns_VariableIntArrayImplementation_setSize {
// A growable array: element block, count and a capacity with flag bits.
struct IntArray
{
    void* data;              // 0x00
    int32_t size;            // 0x08
    uint32_t capacityFlags;  // 0x0c
};

// The variant array: a kind tag and one array per element width.
class hkDataWorldDict;
struct VariableIntArrayImplementation
{
    void* vtable;            // 0x00
    unsigned char pad08[8];
    hkDataWorldDict* allocatorOwner;    // 0x10
    int32_t kind;            // 0x18
    unsigned char pad1c[4];
    IntArray values32;       // 0x20
    IntArray values64;       // 0x30
    unsigned char empty;     // 0x40
};

// Grows the array to at least minCount elements of itemSize bytes.
extern "C" int32_t* hkArrayUtil_reserve(int32_t* result, void* functor, IntArray* array,
                                  int32_t minCount, uint32_t itemSize);

// Resizes one of the two arrays, zero-filling the new elements.
template <class T>
static __forceinline void ResizeArray(VariableIntArrayImplementation* self, IntArray& arrayRef, int32_t newSize)
{
    IntArray* array = &arrayRef;
    int32_t capacity = (int32_t)(array->capacityFlags & 0x3fffffff);
    if (capacity < newSize)
    {
        int32_t minCount = newSize;
        capacity += capacity;
        if (newSize < capacity)
            minCount = capacity;
        int32_t status;
        hkArrayUtil_reserve(&status, *(void**)((char*)self->allocatorOwner + 0x18), array, minCount, sizeof(T));
    }

    int32_t oldSize = array->size;
    int32_t count = newSize - oldSize;
    T* p = (T*)array->data + oldSize;
    for (int32_t i = 0; i < count; ++i)
        p[i] = 0;
    array->size = newSize;
}

// Sets the element count of the active array, growing it when needed.
extern "C" void VariableIntArrayImplementation_setSize(VariableIntArrayImplementation* self, int32_t size)
{
    switch (self->kind)
    {
    case 1:
        ResizeArray<int64_t>(self, self->values64, size);
        break;
    case 0:
        ResizeArray<int32_t>(self, self->values32, size);
        break;
    }

    if (size == 0)
        self->empty = 0;
}
}   // namespace ns_VariableIntArrayImplementation_setSize

// @f4 0x1417d7f10  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2012
namespace ns_VecArrayImplementation_setSize {
// VecArrayImplementation::setSize(int)
// src: PC_PDB_2019 0x1417d7f10 (function name, parameter names)
// src: PDB 1.10.155 (struct, class, member and method names, layouts and virtual slots of the stand-in types below)
// src: Havok 2013.2.0 SDK, Common/Serialize/Data/Dict/hkDataObjectDict.cpp (VecArrayImplementation: getAllocator, _getNumReal, setSize)

// src: Havok 2014.1.0 SDK, Common/Serialize/TypeManager/hkTypeManager.h (private stand-in until include/ has it)
class hkTypeManager
{
public:
    class Type;
};

// hkTypeManager::Type::getTupleSize (src: PDB 1.10.155)
int hkTypeManager_Type_getTupleSize(const hkTypeManager::Type* type);


// src: Havok 2013.2.0 SDK, Common/Serialize/Data/hkDataObjectImpl.h (hkDataArrayImpl: its virtual slots up to setSize, in the SDK's order)
// src: PDB 1.10.155 (the class's layout; the 8 bytes after the table pointer are hkDataRefCounted's counts)
class hkDataArrayImpl
{
public:
    virtual ~hkDataArrayImpl();
    virtual hkTypeManager::Type* getType() const = 0;
    virtual void clear() = 0;
    virtual void reserve(int) = 0;
    virtual void setSize(int) = 0;

    unsigned char unknown008[8];
};

// src: PDB 1.10.155 (struct, base, members m_data, m_world and m_type); Havok 2013.2.0 SDK hkDataObjectDict.cpp
struct VecArrayImplementation : public hkDataArrayImpl
{
    virtual hkTypeManager::Type* getType() const;
    virtual void clear();
    virtual void reserve(int);
    virtual void setSize(int n);

    hkMemoryAllocator& getAllocator() const { return *m_world->m_allocator; }
    int _getNumReal() const { return hkTypeManager_Type_getTupleSize(m_type); }

    hkArrayBase<hkReal> m_data;
    hkDataWorldDict* m_world;
    hkTypeManager::Type* m_type;
};

void VecArrayImplementation::setSize(int n)
{
    m_data._setSize(getAllocator(), n * _getNumReal(), 0);
}
}   // namespace ns_VecArrayImplementation_setSize

// @f4 0x1417d7fb0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1695
// Does nothing (an empty override or callback).
void ArrayOfTuplesImplementation_View_setSize()
{
}

// @f4 0x1417d7fc0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2113
namespace ns_CstringArrayImplementation_setString {
// A string array owned by an implementation object.  src: RTTI (CstringArrayImplementation)
class CstringArrayImplementation
{
public:
    void* m_unknown00;  // +0x00
    void* m_unknown08;  // +0x08
    char** m_pData;     // +0x10

    void SetAt(int aIndex, const char* apValue);  // virtual slot 14
};

extern "C" void hkString_strFree(void* apOld);
extern "C" char* hkString_strDup(const char* apValue);

// Replaces one entry, freeing the old string and duplicating the new one.
// src: reasoned name
void CstringArrayImplementation::SetAt(int i, const char* val)
{
    hkString_strFree(m_pData[i]);
    m_pData[i] = val ? hkString_strDup(val) : 0;
}
}   // namespace ns_CstringArrayImplementation_setString

// @f4 0x1417d8030  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1736
namespace ns_ArrayOfTuplesImplementation_View_setString {
// src: reasoned; the object the view forwards to
class hkDataArrayImpl {
public:
    virtual void Slot00();
    virtual void getType();
    virtual void clear();
    virtual void reserve();
    virtual void setSize();
    virtual void getSize();
    virtual void getClass();
    virtual void getWorld();
    virtual void asStridedBasicArray();
    virtual void getUnderlyingIntegerSize();
    virtual void swizzleObjectMember();
    virtual void asVec();
    virtual void setVec();
    virtual void asString();
    virtual void setString(int index, void* value);
};

struct ArrayOfTuplesImplementation {
    char unk00[0x18];
    hkDataArrayImpl* m_impl;  // 18
};

struct View {
    void* unk00;          // 00
    void* unk08;          // 08
    ArrayOfTuplesImplementation* owner;      // 10
    int base;             // 18
};

// src: reasoned; stores the value through slot 14 of the owner target, with the index offset by this view base. Name unknown.
void ArrayOfTuplesImplementation_View_setString(const View* view, int index, void* val)
{
    view->owner->m_impl->setString(index + view->base, val);
}
}   // namespace ns_ArrayOfTuplesImplementation_View_setString

// @f4 0x1417d8050  Havok/common/serialize/data/hkDataObjectImpl.h:135
void hkDataArrayImpl_setString()
{
}

// @f4 0x1417d8060  Havok/common/base/container/pointermap/hkpointermap.h:263
namespace ns_hkPointerMap_hkDataClassDict_int_hkContainerHeapAllocator_setValue {
// src: reasoned; a 16-byte entry (pointer, then a 64-bit value)
struct Entry {
    void* pointer;    // 00
    long long value;  // 08
};

struct Array {
    Entry* entries;  // 00
};

// src: reasoned; stores the value of entry i. Name unknown.
void hkPointerMap_hkDataClassDict_int_hkContainerHeapAllocator_setValue(Array* array, int i, int val)
{
    array->entries[i].value = val;
}
}   // namespace ns_hkPointerMap_hkDataClassDict_int_hkContainerHeapAllocator_setValue

// @f4 0x1417d8080  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1990
namespace ns_VecArrayImplementation_setVec {
// src: PC_PDB_2019 0x1417d8080 VecArrayImplementation::setVec
struct hkTypeManagerType;
int hkTypeManager_Type_getTupleSize(hkTypeManagerType* t);
struct VecArrayImplementation { char pad[0x10]; float* m_data; int m_size; int m_cap; void* m_world; hkTypeManagerType* m_type; };
void VecArrayImplementation_setVec(VecArrayImplementation* self, int index, const float* val)
{
  int n = hkTypeManager_Type_getTupleSize(self->m_type);
  for (int i = 0; i < n; i++) {
    self->m_data[index * n + i] = val[i];
  }
}
}   // namespace ns_VecArrayImplementation_setVec

// @f4 0x1417d8190  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1735
namespace ns_ArrayOfTuplesImplementation_View_setVec {
// src: reasoned; the object the view forwards to
class hkDataArrayImpl {
public:
    virtual void Slot00();
    virtual void getType();
    virtual void clear();
    virtual void reserve();
    virtual void setSize();
    virtual void getSize();
    virtual void getClass();
    virtual void getWorld();
    virtual void asStridedBasicArray();
    virtual void getUnderlyingIntegerSize();
    virtual void swizzleObjectMember();
    virtual void asVec();
    virtual void setVec(int index, void* value);
};

struct Owner {
    char unk00[0x18];
    hkDataArrayImpl* target;  // 18
};

struct View {
    void* unk00;          // 00
    void* unk08;          // 08
    Owner* owner;      // 10
    int base;             // 18
};

// src: reasoned; stores the value through slot 12 of the owner target, with the index offset by this view base. Name unknown.
void ArrayOfTuplesImplementation_View_setVec(const View* view, int index, void* val)
{
    view->owner->target->setVec(index + view->base, val);
}
}   // namespace ns_ArrayOfTuplesImplementation_View_setVec

// @f4 0x1417d81b0  Havok/common/serialize/data/hkDataObjectImpl.h:134
namespace ns_hkDataArrayImpl_setVec {
struct hkDataArrayImpl
{
    void hkDataArrayImpl_setVec();
};

void hkDataArrayImpl::hkDataArrayImpl_setVec()
{
}
}   // namespace ns_hkDataArrayImpl_setVec

// @f4 0x1417d81c0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:606
namespace ns_hkDataClassDict_setVersion {
struct hkDataClassDict
{
    uint8_t unk00[0x20];
    uint32_t m_version; // 0x20
    void setVersion(int value);
};

// Sets the 32-bit field at offset 0x20.
void hkDataClassDict::setVersion(int v)
{
    m_version = v;
}
}   // namespace ns_hkDataClassDict_setVersion

// @f4 0x1417d81d0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1788
namespace ns_ArrayOfTuplesImplementation_swizzleObjectMember {
class hkDataWorldDict;

class hkDataRefCounted {
public:
    uint16_t m_memSizeAndFlags;
    uint16_t m_externalCount;
    int m_count;

    hkDataRefCounted() : m_memSizeAndFlags(0), m_externalCount(0xffff), m_count(0) {}
    virtual ~hkDataRefCounted();

    void addExternalReference() {
        ++m_count;
    }

    void removeExternalReference() {
        if (--m_count == 0) {
            delete this;
        }
    }

    static void* operator new(size_t nbytes) {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
    }

    static void operator delete(void* p) {
        if (p) {
            hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkDataRefCounted));
        }
    }
};

class hkDataArrayImpl : public hkDataRefCounted {
public:
    virtual void getType();
    virtual void clear();
    virtual void reserve();
    virtual void setSize();
    virtual void getSize();
    virtual void getClass();
    virtual void getWorld();
    virtual void asStridedBasicArray();
    virtual void getUnderlyingIntegerSize();
    virtual hkDataArrayImpl* swizzleObjectMember(const char* name) const = 0;
};

struct ArrayOfTuplesImplementation : public hkDataArrayImpl {
    hkDataWorldDict* m_world;
    hkDataArrayImpl* m_impl;
    int m_tupleCount;
    mutable ArrayOfTuplesImplementation* m_swizzle;

    ArrayOfTuplesImplementation(hkDataWorldDict* world, hkDataArrayImpl* impl, int tupleCount)
        : m_world(world)
        , m_impl(impl)
        , m_tupleCount(tupleCount)
        , m_swizzle(0)
    {}

    void setImpl(hkDataArrayImpl* impl) {
        if (impl) {
            impl->addExternalReference();
        }
        if (m_impl) {
            m_impl->removeExternalReference();
        }
        m_impl = impl;
    }

    virtual hkDataArrayImpl* swizzleObjectMember(const char* name) const;
};

// src: PC_PDB_2019 0x1417d81d0
hkDataArrayImpl* ArrayOfTuplesImplementation::swizzleObjectMember(const char* name) const {
    if (!m_swizzle) {
        m_swizzle = new ArrayOfTuplesImplementation(m_world, 0, m_tupleCount);
        m_swizzle->addExternalReference();
    }
    m_swizzle->setImpl(m_impl->swizzleObjectMember(name));
    return m_swizzle;
}
}   // namespace ns_ArrayOfTuplesImplementation_swizzleObjectMember

// @f4 0x1417d82a0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2682
namespace ns_StructArrayImplementation_swizzleObjectMember {
int StructArrayImplementation_find(void* object);

struct MemberData {
    void* m_memberName;   // 00
    void* m_values;   // 08
};

struct StructArrayImplementation {
    void* unk00;               // 00
    void* unk08;               // 08
    MemberData* m_memberData_m_data;  // 10
};

// src: reasoned; the value of the entry StructArrayImplementation_find selects. Name unknown.
void* StructArrayImplementation_swizzleObjectMember(StructArrayImplementation* object)
{
    return object->m_memberData_m_data[StructArrayImplementation_find(object)].m_values;
}
}   // namespace ns_StructArrayImplementation_swizzleObjectMember

// @f4 0x1417d82d0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1657
namespace ns_ArrayOfTuplesImplementation_View_swizzleObjectMember {
extern void* (__stdcall *imp_TlsGetValue)(unsigned long idx);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter TLS index



class hkDataRefCounted
{
public:
    hkDataRefCounted() : m_memSizeAndRefCount(0xFFFF0000), pad0c(0) {}
    virtual ~hkDataRefCounted() throw();

    void* operator new(size_t nbytes)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc((int)nbytes);
    }

    void* operator new(size_t, void* p) { return p; }

    uint32_t m_memSizeAndRefCount;      // 0x08
    uint32_t pad0c;
};

class ImplBase
{
public:
    virtual void Dummy00();
    virtual void getType();
    virtual void clear();
    virtual void reserve();
    virtual void setSize();
    virtual void getSize();
    virtual void getClass();
    virtual void getWorld();
    virtual void asStridedBasicArray();
    virtual void getUnderlyingIntegerSize();
    virtual void* GetImpl();            // 0x50
};

namespace ArrayOfTuplesImplementation
{
    class View : public hkDataRefCounted
    {
    public:
        View(void* i, uint32_t idx) : impl((ImplBase*)i), index(idx) {}
        virtual ~View();
        virtual void clear();
        virtual void reserve();
        virtual void setSize();
        virtual void getSize();
        virtual void getClass();
        virtual void getWorld();
        virtual void asStridedBasicArray();
        virtual void getUnderlyingIntegerSize();
        virtual void Dummy50();
        virtual View* swizzleObjectMember();  // slot 10

        ImplBase* impl;       // 0x10
        uint32_t index;                 // 0x18
    };
}

ArrayOfTuplesImplementation::View* ArrayOfTuplesImplementation::View::swizzleObjectMember()
{
    void* source = impl->GetImpl();
    void* memory = hkDataRefCounted::operator new(sizeof(View));
    if (memory)
        return new (memory) View(source, index);
    return (View*)memory;
}
}   // namespace ns_ArrayOfTuplesImplementation_View_swizzleObjectMember

// @f4 0x1417d8350  Havok/common/serialize/data/hkDataObjectImpl.h:129
namespace ns_hkDataArrayImpl_swizzleObjectMember {
struct hkDataArrayImpl
{
    void* hkDataArrayImpl_swizzleObjectMember();
};

void* hkDataArrayImpl::hkDataArrayImpl_swizzleObjectMember()
{
    return 0;
}
}   // namespace ns_hkDataArrayImpl_swizzleObjectMember

// @f4 0x1417d8360  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2908
namespace ns_hkDataWorldDict_ObjectTracker_trackClass {
// src: PC_PDB_2019 0x1417d8360

class hkDataWorldDict;

class hkDataClassImpl {
public:
    virtual ~hkDataClassImpl();
    virtual hkDataWorldDict* getWorld() const;
    virtual const char* getName() const;
    virtual int getVersion() const;
    virtual hkDataClassImpl* getParent() const;
};

class hkDataClassDict : public hkDataClassImpl {
};

// src: PC_PDB_2019 0x1417c8ad0
template <typename OPS, typename ALLOC>
class hkCachedHashMap {
public:
    typedef class Dummy* Iterator;

    Iterator findKey(hkUlong key) const;
    hkBool isValid(Iterator it) const;
    void insert(hkUlong key, hkUlong val);

    void* m_elem;
    int m_numElems;
    int m_hashMod;
    int unk10;
};

template <typename V, typename ALLOC = hkContainerHeapAllocator>
class hkStringMap {
public:
    typedef typename hkCachedHashMap<hkStringMapOperations, ALLOC>::Iterator Iterator;

    Iterator findKey(const char* key) const { return m_map.findKey(hkUlong(key)); }
    hkBool isValid(Iterator it) const { return m_map.isValid(it); }
    void insert(const char* key, V val) { m_map.insert(hkUlong(key), hkUlong(val)); }

    hkCachedHashMap<hkStringMapOperations, ALLOC> m_map;
};

// src: PC_PDB_2019 0x1417d4ff0
template <typename K, typename V, typename M>
class hkSerializeMultiMap {
public:
    // Q14: noalias keeps the address-taken parameter in its register across the calls before it (the game's build knew this of the callee)
    unsigned int __declspec(noalias) insert(K k, const V& v);
};

// src: PC_PDB_2019 0x1417d8360
class hkDataWorldDict {
public:
    class ObjectTracker {
    public:
        void trackClass(hkDataClassDict* klass);

        hkMemoryAllocator* m_allocator;
        hkStringMap<hkDataClassDict*> m_classes;
        hkSerializeMultiMap<hkDataClassDict*, hkDataClassDict*, hkPointerMap<hkDataClassDict*, int, hkContainerHeapAllocator> > m_derivedFromParent;
    };
};

// src: PC_PDB_2019 0x1417d8360
void hkDataWorldDict::ObjectTracker::trackClass(hkDataClassDict* klass)
{
    hkDataClassDict* parent = static_cast<hkDataClassDict*>(klass->getParent());
    if (!m_classes.isValid(m_classes.findKey(klass->getName()))) {
        m_classes.insert(klass->getName(), klass);
        if (parent) {
            m_derivedFromParent.insert(parent, klass);
        }
    }
}
}   // namespace ns_hkDataWorldDict_ObjectTracker_trackClass

// @f4 0x1417d83f0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2849
namespace ns_hkDataWorldDict_ObjectTracker_trackObject {
// addr: 0x1417d83f0
// src: reasoned; adds a class dictionary entry for an object and remembers the first object

class hkDataClassDict;
struct hkContainerHeapAllocator;
template <class K, class V, class A> class hkPointerMap;

class DictObjBase
{
public:
    virtual void v0();
    virtual void getHandle();
    virtual hkDataClassDict* getClass();
};

class hkDataObjectDict : public DictObjBase
{
};

class MapBase
{
public:
    void* storage;
};

template <class K, class V, class M>
class hkSerializeMultiMap : public MapBase
{
public:
    unsigned int insert(K key, V const& value);
};

typedef hkSerializeMultiMap<hkDataClassDict*, hkDataObjectDict*, hkPointerMap<hkDataClassDict*, int, hkContainerHeapAllocator> > ClassMap;

struct ObjectTracker
{
    unsigned char unk00[0x48];
    hkDataObjectDict* m_topLevelObject;
    ClassMap map;
    void trackObject(hkDataObjectDict* obj);
};

void ObjectTracker::trackObject(hkDataObjectDict* obj)
{
    hkDataObjectDict* o = obj;
    map.insert(obj->getClass(), obj);
    if (m_topLevelObject == 0)
        m_topLevelObject = o;
}
}   // namespace ns_hkDataWorldDict_ObjectTracker_trackObject

// @f4 0x1417d8440  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2860
namespace ns_hkDataWorldDict_ObjectTracker_trackStructArray {
struct hkDataArrayImpl
{
    virtual void unk00();
    virtual void getType();
    virtual void clear();
    virtual void reserve();
    virtual void setSize();
    virtual void getSize();
    virtual void* getClass();
};

struct Object
{
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

struct ObjectTracker
{
    uint8_t unk00[0xa8];
    uint8_t table[1];
    void* trackStructArray(hkDataArrayImpl* key);
};

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern char hkContainerHeapAllocator_s_alloc;

void* hkMapBase_getWithDefault_uint64(void* map, void* key, uint32_t flags);
void* hkMapBase_insert_uint64(void* map, void* keyType, void* key, Object* entry);

void* ObjectTracker::trackStructArray(hkDataArrayImpl* a)
{
    void* hash = a->getClass();
    Object* entry = (Object*)hkMapBase_getWithDefault_uint64(table, hash, 0);

    if (entry == 0)
    {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* allocator = *(void**)((uint8_t*)tls + 0x58);
        void* vtable = *(void**)allocator;
        typedef void* (__fastcall *AllocFn)(void*, int);
        entry = (Object*)((AllocFn)(*(void**)((uint8_t*)vtable + 8)))(allocator, 0x10);

        if (entry != 0)
        {
            entry->unk00 = 0;
            entry->unk08 = 0;
            entry->unk0c = 0xffffffff;
        }
        else
        {
            entry = 0;
        }

        hkMapBase_insert_uint64(table, &hkContainerHeapAllocator_s_alloc, hash, entry);
    }

    return hkMapBase_insert_uint64(entry, &hkContainerHeapAllocator_s_alloc, a, 0);
}
}   // namespace ns_hkDataWorldDict_ObjectTracker_trackStructArray

// @f4 0x1417d87d0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2875
namespace ns_hkDataWorldDict_ObjectTracker_untrackStructArray {
// addr: 0x1417d87d0
// src: reasoned from the pointer map lookup and removal calls

struct Result
{
    int m_enum;
};

struct PointerMap
{
    unsigned __int64 hkMapBase_getWithDefault_uint64(unsigned __int64 key, unsigned __int64 def) const;
    Result hkMapBase_remove_uint64_hkMapOperations(unsigned __int64 key);
};

struct hkDataArrayImpl
{
    virtual void v00();
    virtual void getType();
    virtual void clear();
    virtual void reserve();
    virtual void setSize();
    virtual void getSize();
    virtual unsigned __int64 getKey();
};

struct ObjectTracker
{
    char pad[0xa8];
    PointerMap m_arraysFromClass;
    void untrackStructArray(hkDataArrayImpl* obj);
};

void ObjectTracker::untrackStructArray(hkDataArrayImpl* a)
{
    PointerMap* inner = (PointerMap*)m_arraysFromClass.hkMapBase_getWithDefault_uint64(a->getKey(), 0);
    inner->hkMapBase_remove_uint64_hkMapOperations((unsigned __int64)a);
}
}   // namespace ns_hkDataWorldDict_ObjectTracker_untrackStructArray

// @f4 0x142ae1e10  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:86
extern uint32_t InternedNullRefCounted_m_memSizeAndRefCount;
extern uint8_t atexit_InternedNullRefCounted;
void atexit_atonexit(uint32_t*);

void init_InternedNullRefCounted()
{
    uint32_t oldValue;
    do {
        oldValue = InternedNullRefCounted_m_memSizeAndRefCount;
    } while (_InterlockedCompareExchange((long*)&InternedNullRefCounted_m_memSizeAndRefCount, (oldValue & 0xFFFF) | 0x180000, oldValue) != oldValue);

    atexit_atonexit((uint32_t*)&atexit_InternedNullRefCounted);
}

// @f4 0x142bfca90
namespace ns_atexit_InternedNullRefCounted {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char hkBaseObject_vftable;
extern void* InternedNullRefCounted;

void atexit_InternedNullRefCounted()
{
    InternedNullRefCounted = &hkBaseObject_vftable;
}
}   // namespace ns_atexit_InternedNullRefCounted
