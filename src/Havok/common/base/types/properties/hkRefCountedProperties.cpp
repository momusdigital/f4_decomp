// Functions of Havok/common/base/types/properties/hkRefCountedProperties in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <stdint.h>
#include <xmmintrin.h>
#include "shared/HkReferencedObject.h"
#include "havok_base.h"
#include "shared/hkbEventBase.h"
#include "shared/hkbEventProperty.h"
#include "types/hkbEventPayload.h"

// @f4 0x1414d7350  Havok/common/base/types/properties/hkRefCountedProperties.cpp:22
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    int32_t unk08;
    uint32_t unk0c;
};

extern "C" TargetStruct* hkRefCountedProperties_ctor(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk0c = static_cast<int32_t>(0x80000000);

    return self;
}

// @f4 0x1414d7370  Havok/common/base/types/properties/hkRefCountedProperties.cpp:28
namespace ns_hkRefCountedProperties_ctor_2 {
struct hkRefCountedProperties;
struct Arg1;

struct hkRefCountedProperties
{
	unsigned __int64 m_entries_m_data;
	unsigned int m_entries_m_size;
	unsigned int m_entries_m_capacityAndFlags;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned int u8;
};

extern char hkContainerHeapAllocator_s_alloc[];
void hkArrayBase_hkRefCountedProperties_Entry_append(hkRefCountedProperties*, void*, unsigned __int64, unsigned int);

hkRefCountedProperties* hkRefCountedProperties_ctor_2(hkRefCountedProperties* apThis, Arg1* other)
{
	apThis->m_entries_m_capacityAndFlags = 0x80000000;
	apThis->m_entries_m_data = 0;
	apThis->m_entries_m_size = 0;
	hkArrayBase_hkRefCountedProperties_Entry_append(apThis, hkContainerHeapAllocator_s_alloc, other->u0, other->u8);
	return apThis;
}
}   // namespace ns_hkRefCountedProperties_ctor_2

// @f4 0x1414d73b0  Havok/common/base/types/properties/hkRefCountedProperties.cpp:37
// Same code as 0x1400d9fc0 (matched). Original name unknown.
void* hkRefCountedProperties_ctor_hkFinishLoadedObjectFlag(void* value)
{
    return value;
}

// @f4 0x1414d73c0  Havok/common/base/types/properties/hkRefCountedProperties.cpp:43
namespace ns_hkRefCountedProperties_dtor {
// Container heap allocator singleton (hkContainerHeapAllocator::s_alloc). Its vtable's
// fifth entry frees a block. // src: PDB 1.10.155
struct AllocatorVTable {
    void (*unk00)();
    void (*unk08)();
    void (*unk10)();
    void (*unk18)();
    void (*bufFree)(void* allocator, void* block, uint32_t byteCount);
};

struct HeapAllocator {
    AllocatorVTable* vtable;
};

extern HeapAllocator hkContainerHeapAllocator_s_alloc; // hkContainerHeapAllocator::s_alloc // src: PDB 1.10.155


// Reference-counted Havok base object. m_memSizeAndRefCount packs the allocation
// size in its high word and the reference count in its low word; a zero size
// disables reference counting. // src: CommonLibF4, PDB 1.10.155
struct hkReferencedObject : hkBaseObject {
    virtual const void* GetClassType() const { return nullptr; }
    virtual void DeleteThisReferencedObject() const {}
    union {
        volatile long m_memSizeAndRefCount;
        struct {
            uint16_t m_refCount;
            uint16_t m_memSize;
        };
    };
};

// One property slot: a referenced object plus its key and flags. // src: PDB 1.10.155
struct Entry {
    hkReferencedObject* m_object;  // 0x00 (hkRefPtr<hkReferencedObject>::m_pntr)
    uint16_t m_key;                // 0x08
    uint16_t m_flags;              // 0x0a
};

struct PropertyArray {
    Entry* m_data;         // 0x00
    int m_size;                    // 0x08
    int m_capacityAndFlags;        // 0x0c
};

struct hkRefCountedProperties {
    PropertyArray m_entries;
};

// Releases every property object in reverse order, then frees the entry array.
// src: PDB 1.10.155 (hkRefCountedProperties::~hkRefCountedProperties)
void hkRefCountedProperties_dtor(hkRefCountedProperties* properties)
{
    Entry* entries = properties->m_entries.m_data;
    int last = properties->m_entries.m_size - 1;
    __int64 index = last;
    if (last >= 0)
    {
        Entry* entry = &entries[index];
        do
        {
            hkReferencedObject* object = entry->m_object;
            if (object != nullptr && object->m_memSize != 0)
            {
                long previous;
                long updated;
                do
                {
                    previous = object->m_memSizeAndRefCount;
                    updated = previous ^ (((previous - 1) ^ previous) & 0xffff);
                } while (_InterlockedCompareExchange(&object->m_memSizeAndRefCount, updated, previous) != previous);
                if ((uint16_t)updated == 0)
                {
                    object->DeleteThisReferencedObject();
                }
            }
            entry->m_object = nullptr;
            --entry;
            --index;
        } while (index >= 0);
    }

    int capacity = properties->m_entries.m_capacityAndFlags;
    properties->m_entries.m_size = 0;
    if (capacity >= 0)
    {
        hkContainerHeapAllocator_s_alloc.vtable->bufFree(&hkContainerHeapAllocator_s_alloc, properties->m_entries.m_data,
                                      16 * (capacity & 0x3fffffff));
    }
    properties->m_entries.m_data = nullptr;
    properties->m_entries.m_capacityAndFlags = (int)0x80000000;
}
}   // namespace ns_hkRefCountedProperties_dtor

// @f4 0x1414d7490  Havok/common/base/types/properties/hkRefCountedProperties.cpp:87
namespace ns_hkRefCountedProperties_removeProperty {
// hkRefCountedProperties::removeProperty
// src: PC_PDB_2019 0x1414d7490

class hkRefCountedProperties {
public:
    typedef hkUint16 PropertyKey;

    struct Entry {
        hkRefPtr<hkReferencedObject> m_object;  // 00
        hkUint16 m_key;                         // 08
        hkUint16 m_flags;                       // 0A
    };

    void removeProperty(PropertyKey key);

    hkArray<Entry> m_entries;  // 00
};

void hkRefCountedProperties::removeProperty(PropertyKey propertyKey)
{
    for (int i = m_entries.getSize() - 1; i >= 0; --i) {
        if (m_entries[i].m_key == propertyKey) {
            m_entries.removeAt(i);
            return;
        }
    }
}
}   // namespace ns_hkRefCountedProperties_removeProperty

// @f4 0x1414d75a0  Havok/common/base/types/properties/hkRefCountedProperties.cpp:102
typedef uint64_t code_t(...);

void hkError_messageWarning(uint32_t a1,uint64_t a2,uint64_t a3,uint32_t a4);
uint64_t * hkErrStream_ctor(uint64_t *a1,int64_t a2,int a3);
void hkErrStream_dtor(uint64_t *a1);
int64_t hkOstream_operator_shl_char_2(int64_t, uint64_t);
int64_t hkOstream_operator_shl_ushort(int64_t a1,uint16_t a2);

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

void hkRefCountedProperties_replaceProperty(int64_t *self,short propertyKey,int64_t newPropertyObject)
{

  int64_t l2;
  int64_t *pl3;
  int i4;
  uint64_t u5;
  int64_t l6;
  int64_t l7;

  uint8_t s238 [32];
  uint8_t s218 [512];

  i4 = (int)self[1] + -1;
  l6 = (int64_t)i4;
  if (i4 >= 0) {
    l7 = l6 << 4;
    do {
      l2 = *self;
      if (*(short *)(l2 + 8 + l7) == propertyKey) {
        if ((newPropertyObject != 0)) {
          HkAddReference((void *)newPropertyObject);
        }
        pl3 = *(int64_t **)(l2 + l7);
        if ((pl3 != (int64_t *)0x0)) {
          HkRemoveReference(pl3);
        }
        *(int64_t *)(l2 + l7) = newPropertyObject;
      }
      l7 = l7 + -0x10;
      l6 = l6 + -1;
    } while (l6 >= 0);
  }
  hkErrStream_ctor((uint64_t *)(s238),(int64_t)(s218),0x200);
  u5 = hkOstream_operator_shl_char_2((int64_t)(s238),(uint64_t)("Failed to locate key "));
  u5 = hkOstream_operator_shl_ushort(u5,propertyKey);
  hkOstream_operator_shl_char_2(u5,(uint64_t)(" among the existing properties!"));
  hkError_messageWarning(0x1d11daed,(uint64_t)(s218),(uint64_t)("Types\\Properties\\hkRefCountedProperties.cpp"),0x70);

  hkErrStream_dtor((uint64_t *)(s238));
}

// @f4 0x1414d7700  Havok/common/base/types/properties/hkRefCountedProperties.cpp:121
namespace ns_hkRefCountedProperties_accessProperty {
// Havok 2014.1 hkRefCountedProperties.h
class hkRefCountedProperties
{
public:
	typedef hkUint16 PropertyKey;

	struct Entry
	{
		hkRefPtr<hkReferencedObject> m_object;
		PropertyKey m_key;
		hkUint16 m_flags;
	};

	hkReferencedObject* accessProperty(PropertyKey propertyKey) const;
	__forceinline int getNumKeys() const { return m_entries.getSize(); }
	__forceinline PropertyKey getKey(int idx) const { return m_entries[idx].m_key; }

protected:
	hkArray<Entry> m_entries;
};

// src: PC_PDB_2019 0x1414d7700
hkReferencedObject* hkRefCountedProperties::accessProperty(PropertyKey propertyKey) const
{
	hkReferencedObject* result = 0;
	const Entry* entries = m_entries.begin();
	for (int k = getNumKeys() - 1; k >= 0; k--)
	{
		if (getKey(k) == propertyKey)
		{
			result = entries[k].m_object;
			break;
		}
	}
	return result;
}
}   // namespace ns_hkRefCountedProperties_accessProperty

// @f4 0x1414d7750  Havok/common/base/types/properties/hkRefCountedProperties.cpp:49
namespace ns_hkRefCountedProperties_addPropertyInternal {
// Havok 2014.1 hkRefCountedProperties.h, only what this function uses.
class hkRefCountedProperties
{
	public:

		typedef hkUint16 PropertyKey;

		struct Entry
		{
			public:

				enum
				{
					INVALID_PROPERTY_KEY	= (PropertyKey)-1,
				};

				Entry()
				:	m_object(0)
				,	m_key(INVALID_PROPERTY_KEY)
				,	m_flags(0)
				{}

				__forceinline PropertyKey getKey() const			{ return m_key; }
				__forceinline void setKey(PropertyKey newKey)		{ m_key = newKey; }

			public:

				hkRefPtr<hkReferencedObject> m_object;
				PropertyKey m_key;
				hkUint16 m_flags;
		};

	protected:

		enum ReferenceCountHandling
		{
			REFERENCE_COUNT_INCREMENT,
			REFERENCE_COUNT_IGNORE,
		};

		void addPropertyInternal(PropertyKey propertyKey, hkReferencedObject* propertyObject, ReferenceCountHandling referenceHandling);

	protected:

		hkArray<Entry> m_entries;
};

// Replaces the object under a key, or appends a new entry for it.
// src: PC_PDB_2019 0x1414d7750
void hkRefCountedProperties::addPropertyInternal(PropertyKey propertyKey, hkReferencedObject* propertyObject, ReferenceCountHandling referenceHandling)
{
	for (int i = m_entries.getSize() - 1; i >= 0; i--)
	{
		Entry& entry = m_entries[i];
		if ( entry.getKey() == propertyKey )
		{
			if ( referenceHandling == REFERENCE_COUNT_INCREMENT )
			{
				entry.m_object = propertyObject;
			}
			else
			{
				entry.m_object = hkRefNew<hkReferencedObject>(propertyObject);
			}
			return;
		}
	}

	Entry& entry = m_entries.expandOne();
	entry.setKey(propertyKey);
	if ( referenceHandling == REFERENCE_COUNT_INCREMENT )
	{
		entry.m_object = propertyObject;
	}
	else
	{
		entry.m_object.setAndDontIncrementRefCount(propertyObject);
	}
}
}   // namespace ns_hkRefCountedProperties_addPropertyInternal

// @f4 0x1414d79a0  Havok/common/base/container/array/hkArrayUtil.inl:52

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct LocalHkRefPtr {
    // Takes a reference.
    LocalHkRefPtr(const LocalHkRefPtr& other)
    {
        if (other.object)
            other.object->addReference();
        object = other.object;
    }
    hkReferencedObject* object;
};

// A reference-counted object with two 16-bit values.  src: reasoned
struct hkRefPtrWithValues {
    // Takes a reference, copies the values.
    hkRefPtrWithValues(const hkRefPtrWithValues& other) : object(other.object), first(other.first), second(other.second) {}
    LocalHkRefPtr object;
    uint16_t first;
    uint16_t second;
};

// src: reasoned name (copy-constructs count elements in place, as hkArrayUtil does)
void CopyConstructHavokReferences(hkRefPtrWithValues* destination, int count, const hkRefPtrWithValues* source)
{
    for (int i = 0; i < count; i++)
        new (&destination[i]) hkRefPtrWithValues(source[i]);
}

// @f4 0x1414d7a20  Havok/common/base/container/array/hkArrayUtil.inl:66
struct HavokClass;
struct StatisticsCollector;

struct HavokObject
{
    virtual ~HavokObject();
    virtual const HavokClass* GetClassType() const;
    virtual void CalculateContentStatistics(StatisticsCollector*) const;
    virtual void DeleteThisReferencedObject() const;

    union ReferenceState
    {
        long word;
        volatile long atomic;
        struct
        {
            uint16_t count;
            uint16_t allocationSize;
        } halves;
        struct
        {
            unsigned long count : 16;
            unsigned long allocationSize : 16;
        } bits;
    } state;

    void RemoveReference()
    {
        if (state.halves.allocationSize)
        {
            long previous;
            uint32_t next;
            do
            {
                previous = state.atomic;
                ReferenceState updated;
                updated.word = previous;
                --updated.bits.count;
                next = updated.word;
            }
            while (_InterlockedCompareExchange(&state.atomic, next, previous) != previous);

            if (!static_cast<uint16_t>(next))
                DeleteThisReferencedObject();
        }
    }
};

struct PhysicsEntry
{
    HavokObject* object;
    uint64_t attributes;
};

void hkArrayUtil_destruct_hkRefCountedProperties_Entry(PhysicsEntry* entries, int32_t count)
{
    ptrdiff_t index = count - 1;
    if (index >= 0)
    {
        PhysicsEntry* entry = entries + index;
        do
        {
            if (entry->object)
                entry->object->RemoveReference();
            entry->object = 0;
            --entry;
        }
        while (--index >= 0);
    }
}

// @f4 0x1414d7c00  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkRefCountedProperties_Entry_hkContainerHeapAllocator_dtor {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& getAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}


struct Entry
{
    hkReferencedObject* object;
    unsigned long long value;
};

struct EntryArray
{
    Entry* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArray_hkRefCountedProperties_Entry_hkContainerHeapAllocator_dtor(EntryArray* array)
{
    Entry* data = array->m_data;
    for (long long i = array->m_size - 1; i >= 0; --i)
    {
        hkReferencedObject* object = data[i].object;
        if (object)
        {
            object->removeReference();
        }
        data[i].object = 0;
    }
    array->m_size = 0;
    if (array->m_capacityAndFlags >= 0)
    {
        getAllocator().bufFree(array->m_data, (array->m_capacityAndFlags & 0x3fffffff) * 16);
    }
    array->m_data = 0;
    array->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_hkRefCountedProperties_Entry_hkContainerHeapAllocator_dtor

// @f4 0x1414d7ce0
namespace ns_hkRefCountedProperties_Entry_dtor {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkRefCountedProperties_Entry_dtor

// @f4 0x1414d7d40  Havok/common/base/types/properties/hkRefCountedProperties.h:36
namespace ns_hkRefCountedProperties_Entry_operator_delete {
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




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkRefCountedProperties_Entry_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x10);
    }
}
}   // namespace ns_hkRefCountedProperties_Entry_operator_delete

// @f4 0x1414d7da0
namespace ns_hkRefCountedProperties_Entry_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)




namespace hkRefCountedProperties
{
struct Entry
{
    hkReferencedObject* m_object;
    unsigned short m_key;
    unsigned short m_flags;

    ~Entry() throw()
    {
        if (m_object)
            m_object->removeReference();
        m_object = 0;
    }

    void operator delete(void* p, size_t nbytes)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, (int)nbytes);
    }

    void* hkRefCountedProperties_Entry_scalar_deleting_dtor(uint32_t flags);
};

void* Entry::hkRefCountedProperties_Entry_scalar_deleting_dtor(uint32_t flags)
{
    this->~Entry();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
}
}   // namespace ns_hkRefCountedProperties_Entry_scalar_deleting_dtor

// @f4 0x1414d7f10  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkRefCountedProperties_Entry_clearAndDeallocate {
// _clearAndDeallocate: empties an array of 16-byte entries that each hold a reference-counted object pointer, releasing each
// reference from the last entry to the first, and gives the buffer back to the given allocator unless the array does
// not own it.
// Written after the Havok 2014.1.0 SDK headers (hkArrayBase, hkArrayUtil, hkRefPtr, hkReferencedObject,
// hkMemoryAllocator), whose HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until
// include/ has them.



// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;



// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            t[i].~T();
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = (int)0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
    {
        int numBytes = getCapacity() * sizeof(T);
        alloc.bufFree(m_data, numBytes);
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

struct Entry
{
    hkRefPtr<hkReferencedObject> object;
    uint8_t unknown008[0x8];
};

template void hkArrayBase<Entry>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_hkRefCountedProperties_Entry_clearAndDeallocate

// @f4 0x1414d7fe0  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkRefCountedProperties_Entry_expandOne {
typedef unsigned short hkUint16;


class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    // Default-constructs n elements (the non-POD path).
    template<typename T>
    static void construct(T* t, int n)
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
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one default-constructed element and returns it.
    // src: PC_PDB_2019 0x1414d7fe0
    T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::construct(m_data + m_size, 1);
        return m_data[m_size++];
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};



class hkRefCountedProperties
{
public:
    enum
    {
        INVALID_PROPERTY_KEY = 0xffff
    };

    struct Entry
    {
        Entry() : m_key(INVALID_PROPERTY_KEY), m_flags(0) {}

        hkRefPtr<hkReferencedObject> m_object;
        hkUint16                     m_key;
        hkUint16                     m_flags;
    };
};

template hkRefCountedProperties::Entry& hkArrayBase<hkRefCountedProperties::Entry>::_expandOne(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_hkRefCountedProperties_Entry_expandOne

// @f4 0x1414d8040  Havok/common/base/container/array/hkarray.inl:76
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_hkRefCountedProperties_Entry_reserve(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x10);
        return res;
    }
    *res = 0;
    return res;
}

// @f4 0x1414d80c0  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkRefCountedProperties_Entry_clear {




// class key unknown (no RTTI)
class hkRefCountedProperties {
public:
    // class key unknown (no RTTI)
    struct Entry {
    public:
        hkRefPtr<hkReferencedObject> m_object;  // src: reasoned (the one member with a destructor)
        uint8_t pad08[0x8];  // src: reasoned (the loop step)
    };
};

// Type traits Havok's array code selects on.  src: modding community (Buffout 4 PDB)
namespace hkTrait {
template <int VALUE>
struct TraitBool {
};
}



// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void clear();
    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Destroys every item; keeps the block.  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hkRefCountedProperties::Entry>::clear()
{
    hkRefCountedProperties::Entry* elements = m_data;
    for (int i = m_size - 1; i >= 0; i--) {
        elements[i].~Entry();
    }
    m_size = 0;
}
}   // namespace ns_hkArrayBase_hkRefCountedProperties_Entry_clear

// @f4 0x1414d8170  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkRefCountedProperties {
// One allocator object in .data (hkContainerHeapAllocator::s_alloc); its
// vtable's fifth entry frees a block.  // src: PDB 1.10.155
struct AllocatorVTable {
	void (*unknown00)();
	void (*unknown08)();
	void (*unknown10)();
	void (*unknown18)();
	void (*bufFree)(void* allocator, void* block, uint32_t byteCount);
};

struct HeapAllocator {
	AllocatorVTable* vtable;
};

extern HeapAllocator hkContainerHeapAllocator_s_alloc; // hkContainerHeapAllocator::s_alloc // src: PDB 1.10.155


// Reference-counted Havok base object. m_memSizeAndRefCount packs the
// allocation size in its high word and the reference count in its low word;
// a zero size disables reference counting. // src: PDB 1.10.155
struct hkReferencedObject : hkBaseObject {
	virtual const void* GetClassType() const { return nullptr; }
	virtual void DeleteThisReferencedObject() const {}
	union {
		volatile long m_memSizeAndRefCount;
		struct {
			uint16_t m_refCount;
			uint16_t m_memSize;
		};
	};
};

// Owned pointer that takes part in the reference count. // src: PDB 1.10.155
template <typename T>
struct hkRefPtr {
	T* m_pntr;
};

// One property slot: a referenced object plus its key and flags. // src: PDB 1.10.155
struct hkRefCountedProperties {
	struct Entry {
		hkRefPtr<hkReferencedObject> m_object; // 0x00
		uint16_t m_key;                        // 0x08
		uint16_t m_flags;                      // 0x0a
	};
};

// Havok growable array. m_capacityAndFlags stores the element capacity in its
// low 30 bits; a negative value means inplace storage that must not be freed.
// // src: PDB 1.10.155
template <typename T>
struct hkArrayBase {
	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};


template <typename T, typename A>
struct hkArray : hkArrayBase<T> {
	void clearAndDeallocate();
};

// Empties the array in reverse order, releasing each entry's object, then
// returns the entry storage to the heap. // src: PDB 1.10.155
// (hkArray<hkRefCountedProperties::Entry, hkContainerHeapAllocator>::clearAndDeallocate)
void __fastcall hkArray_clearAndDeallocate_hkRefCountedProperties(hkArray<hkRefCountedProperties::Entry, hkContainerHeapAllocator>* arArray)
{
	int last = arArray->m_size - 1;
	__int64 index = last;
	if (last >= 0)
	{
		hkRefCountedProperties::Entry* entry = &arArray->m_data[index];
		do
		{
			hkReferencedObject* object = entry->m_object.m_pntr;
			if (object != nullptr && object->m_memSize != 0)
			{
				long previous;
				long updated;
				do
				{
					previous = object->m_memSizeAndRefCount;
					updated = previous ^ (((previous - 1) ^ previous) & 0xffff);
				} while (_InterlockedCompareExchange(&object->m_memSizeAndRefCount, updated, previous) != previous);
				if ((uint16_t)updated == 0)
				{
					object->DeleteThisReferencedObject();
				}
			}
			entry->m_object.m_pntr = nullptr;
			--entry;
			--index;
		} while (index >= 0);
	}

	int capacity = arArray->m_capacityAndFlags;
	arArray->m_size = 0;
	if (capacity >= 0)
	{
		hkContainerHeapAllocator_s_alloc.vtable->bufFree(&hkContainerHeapAllocator_s_alloc, arArray->m_data, 16 * (capacity & 0x3fffffff));
	}
	arArray->m_data = nullptr;
	arArray->m_capacityAndFlags = (int)0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkRefCountedProperties

// @f4 0x1414d8240  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_hkRefCountedProperties_Entry_hkContainerHeapAllocator_expandOne {
typedef unsigned short hkUint16;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    // Default-constructs n elements (the non-POD path).
    template<typename T>
    static void construct(T* t, int n)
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
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one default-constructed element and returns it.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::construct(m_data + m_size, 1);
        return m_data[m_size++];
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};



class hkRefCountedProperties
{
public:
    enum
    {
        INVALID_PROPERTY_KEY = 0xffff
    };

    struct Entry
    {
        Entry() : m_key(INVALID_PROPERTY_KEY), m_flags(0) {}

        hkRefPtr<hkReferencedObject> m_object;
        hkUint16                     m_key;
        hkUint16                     m_flags;
    };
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

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x1414d8240
    T& expandOne()
    {
        return this->_expandOne(Allocator::get(this));
    }
};

template hkRefCountedProperties::Entry& hkArray<hkRefCountedProperties::Entry, hkContainerHeapAllocator>::expandOne();
}   // namespace ns_hkArray_hkRefCountedProperties_Entry_hkContainerHeapAllocator_expandOne

// @f4 0x1414d82d0  Havok/common/base/container/array/hkarray.inl:202
namespace ns_hkArrayBase_hkRefCountedProperties_Entry_removeAt {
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

namespace hkMemUtil
{
    // Copies one SIZE-byte object as 64-bit words.
    template<int SIZE, int ALIGN>
    inline void memCpyOneAligned(void* dst, const void* src)
    {
        for (int i = 0; i < SIZE; i += 8)
        {
            *reinterpret_cast<unsigned __int64*>(static_cast<char*>(dst) + i) = *reinterpret_cast<const unsigned __int64*>(static_cast<const char*>(src) + i);
        }
    }
}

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

    // Destroys element index and moves the last element into its place.
    // src: PC_PDB_2019 0x1414d82d0
    void removeAt(int index)
    {
        hkArrayUtil::destruct(m_data + index, 1);
        m_size--;
        if (m_size != index)
        {
            hkMemUtil::memCpyOneAligned<sizeof(T), 8>(m_data + index, m_data + m_size);
        }
    }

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






class hkRefCountedProperties
{
public:
    struct Entry
    {
        hkRefPtr<hkReferencedObject> m_object;
        unsigned short               m_key;
        unsigned short               m_flags;
    };
};

template void hkArrayBase<hkRefCountedProperties::Entry>::removeAt(int index);
}   // namespace ns_hkArrayBase_hkRefCountedProperties_Entry_removeAt

// @f4 0x1414d8390  Havok/common/base/types/hkrefptr.inl:139
// Replaces the held object pointer without adding a reference to the new one; the old object loses a reference
// (the low 16 bits of its count word) and deletes itself when that reaches zero.

struct CountedObject
{
	virtual void Unk00();
	virtual void Unk08();
	virtual void Unk10();
	virtual void DeleteThis();

	uint16_t refCount;  // 08
	uint16_t unk0A;     // 0A
};

struct CountedObjectPtr
{
	void hkRefPtr_hkReferencedObject_setAndDontIncrementRefCount(CountedObject* a_object);

	CountedObject* object;  // 00
};

void CountedObjectPtr::hkRefPtr_hkReferencedObject_setAndDontIncrementRefCount(CountedObject* a_object)
{
	CountedObject* old = object;
	if (old && old != a_object && old->unk0A != 0) {
		long* countWord = (long*)&old->refCount;
		uint32_t expected;
		uint32_t desired;
		do {
			expected = *countWord;
			desired = (expected & 0xFFFF0000) | ((expected - 1) & 0xFFFF);
		} while ((uint32_t)_InterlockedCompareExchange(countWord, desired, expected) != expected);
		if ((uint16_t)desired == 0)
			old->DeleteThis();
	}
	object = a_object;
}
