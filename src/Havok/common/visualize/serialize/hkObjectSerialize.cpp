// Functions of Havok/common/visualize/serialize/hkObjectSerialize in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include "shared/HashSlot.h"
#include "shared/ValueBuffer.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141a9c9e0  Havok/common/serialize/resource/hkResource.inl:16
namespace ns_hkResource_getContents_hkReferencedObject {
struct hkBuiltinTypeRegistry;
struct hkResource;
struct Object3;

struct hkBuiltinTypeRegistry
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void* getTypeInfoRegistry();
};

struct hkResource
{
    Object3* m0; // +0x0
    void getContents();
};

struct Object3
{
    uint8_t pad0[0x38];
    void* m38; // +0x38
};

extern hkBuiltinTypeRegistry* hkSingleton_hkBuiltinTypeRegistry_s_instance;
void* hkClass_getName(void*);
void* hkReferencedObject_staticClass();

void hkResource::getContents()
{
    void* result = hkSingleton_hkBuiltinTypeRegistry_s_instance->getTypeInfoRegistry();
    Object3* value2 = m0;
    void* result2 = hkReferencedObject_staticClass();
    void* result3 = hkClass_getName(result2);
    ((void (*)(void*, void*, void*))value2->m38)(this, result3, result);
}
}   // namespace ns_hkResource_getContents_hkReferencedObject

// @f4 0x141a9ca80  Havok/common/serialize/packfile/hkPackfileWriter.h:61
namespace ns_hkPackfileWriter_Options_ctor_hkObjectSerialize {
// src: PC_PDB_2019 0x141a9ca80

typedef unsigned char hkBool;

// A serialized-object layout rule set, stored as one packed 32-bit word. Only the default
// constructor is needed here; it is defined in its own translation unit.
class hkStructureLayout
{
public:
	hkStructureLayout();

	unsigned int m_rules;
};



namespace hkPackfileWriter
{

struct Options
{
	Options();

	unsigned int m_userTag;
	hkStructureLayout m_layout;
	hkBool m_writeMetaInfo;
	hkBool m_writeSerializedFalse;
	const char* m_contentsVersion;
	hkArray<unsigned short, hkContainerHeapAllocator> m_truePredicates;
};

Options::Options()
	: m_userTag(0)
	, m_layout()
	, m_writeMetaInfo(false)
	, m_writeSerializedFalse(false)
	, m_contentsVersion(0)
	, m_truePredicates()
{
}

}
}   // namespace ns_hkPackfileWriter_Options_ctor_hkObjectSerialize

// @f4 0x141a9cac0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkObjectSerialize_LocalFixup_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141a9cac0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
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
}   // namespace ns_hkArray_hkObjectSerialize_LocalFixup_hkContainerHeapAllocator_dtor

// @f4 0x141a9cb60  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkObjectSerialize_LocalFixup_clearAndDeallocate {
// addr: 0x141505ed0
// src: reasoned name

class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

void hkArrayBase_hkObjectSerialize_LocalFixup_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        alloc->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hkObjectSerialize_LocalFixup_clearAndDeallocate

// @f4 0x141a9cbc0  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkObjectSerialize_GlobalFixup_expandOne {

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

namespace hkObjectSerialize
{
	struct GlobalFixup
	{
		char m_pad[24];
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141a9cbc0
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<hkObjectSerialize::GlobalFixup>;
}   // namespace ns_hkArrayBase_hkObjectSerialize_GlobalFixup_expandOne

// @f4 0x141a9cc10  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkObjectSerialize_GlobalFixup_reserve {
struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArrayBase_hkObjectSerialize_GlobalFixup_reserve(HashTable* table, HashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve(slot, alloc, table, n, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkObjectSerialize_GlobalFixup_reserve

// @f4 0x141a9cc60  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkObjectSerialize_LocalFixup_reserve {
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

LocalHashSlot* hkArrayBase_hkObjectSerialize_LocalFixup_reserve(LocalHashTable* table, LocalHashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve((HashSlot*)slot, alloc, (HashTable*)table, n, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkObjectSerialize_LocalFixup_reserve

// @f4 0x141a9ccb0  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkObjectSerialize_GlobalFixup_setSize {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[24];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141a9ccb0
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_hkObjectSerialize_GlobalFixup_setSize

// @f4 0x141a9cd10  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkObjectSerialize_LocalFixup_setSize {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141a9cd10
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_hkObjectSerialize_LocalFixup_setSize

// @f4 0x141a9cd80  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_LocalFixup {
// src: PC_PDB_2019 0x140060630 (twin 0x141a9cd80)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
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
}   // namespace ns_hkArray_clearAndDeallocate_LocalFixup

// @f4 0x141a9cde0  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_hkObjectSerialize_GlobalFixup_hkContainerHeapAllocator_expandOne {
class hkObjectSerialize
{
public:
    struct GlobalFixup
    {
        int fromOffset;
        unsigned __int64 toID;
        unsigned __int64 toClassID;
    };
};

class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};


template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    Element& expandOne();
};

// src: PC_PDB_2019 0x141a9cde0
template <>
hkObjectSerialize::GlobalFixup& hkArray<hkObjectSerialize::GlobalFixup, hkContainerHeapAllocator>::expandOne()
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkObjectSerialize::GlobalFixup));
    return m_data[m_size++];
}
}   // namespace ns_hkArray_hkObjectSerialize_GlobalFixup_hkContainerHeapAllocator_expandOne

// @f4 0x141a9ce50  Havok/common/base/container/pointermap/hkpointermap.h:179
namespace ns_hkPointerMap_void_hkClass_hkContainerHeapAllocator_hasKey {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};

struct Object2
{
    unsigned char m0; // +0x0
};

int hkMapBase_findKey_uint64(void*, void*, void*);

void* hkPointerMap_void_hkClass_hkContainerHeapAllocator_hasKey(Object* apArg1, Object2* apArg2, void* key)
{
    apArg2->m0 = (hkMapBase_findKey_uint64(apArg1, key, key) <= apArg1->mc);
    return apArg2;
}
}   // namespace ns_hkPointerMap_void_hkClass_hkContainerHeapAllocator_hasKey

// @f4 0x141a9ce80  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_hkObjectSerialize_GlobalFixup_hkContainerHeapAllocator_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[24];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x141a9ce80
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
}   // namespace ns_hkArray_hkObjectSerialize_GlobalFixup_hkContainerHeapAllocator_reserve

// @f4 0x141a9cee0  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hkObjectSerialize_GlobalFixup_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[24];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141a9cee0
template <>
void hkArray<Elem, LocalAlloc>::setSize(int size) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = size;
}
}   // namespace ns_hkArray_hkObjectSerialize_GlobalFixup_hkContainerHeapAllocator_setSize

// @f4 0x141a9cf40  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hkObjectSerialize_LocalFixup_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[8];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141a9cf40
template <>
void hkArray<Elem, LocalAlloc>::setSize(int size) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = size;
}
}   // namespace ns_hkArray_hkObjectSerialize_LocalFixup_hkContainerHeapAllocator_setSize
