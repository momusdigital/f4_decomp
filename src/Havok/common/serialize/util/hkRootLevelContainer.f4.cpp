// Functions of Havok/common/serialize/util/hkRootLevelContainer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include "shared/hkbEventBase.h"
#include "shared/hkbEventProperty.h"
#include "types/hkbEventPayload.h"

// @f4 0x141748d10  Havok/common/serialize/util/hkRootLevelContainer.cpp:18
namespace ns_hkRootLevelContainer_NamedVariant_ctor_hkVariant {
struct hkVariant;

extern "C" void hkStringPtr_ctor(void* string);
extern "C" void hkStringPtr_operator_assign_char(void* string, const char* value);
extern "C" void hkRefVariant_ctor(void* variant, const hkVariant* value);
extern "C" const hkClass* hkRefVariant_getClass(const void* variant);
extern "C" const char* hkClass_getName(const hkClass* klass);

struct StringPtrStorage
{
    const char* m_stringAndFlag;

    StringPtrStorage()
    {
        hkStringPtr_ctor(this);
    }

    StringPtrStorage& operator=(const char* value)
    {
        hkStringPtr_operator_assign_char(this, value);
        return *this;
    }
};

struct RefVariantStorage
{
    void* m_object;

    RefVariantStorage() : m_object(0) {}
    RefVariantStorage(const hkVariant& value)
    {
        hkRefVariant_ctor(this, &value);
    }
    RefVariantStorage& operator=(const RefVariantStorage& other)
    {
        if (this != &other)
        {
            hkReferencedObject* object = static_cast<hkReferencedObject*>(other.m_object);
            if (object)
                object->addReference();
            hkReferencedObject* oldObject = static_cast<hkReferencedObject*>(m_object);
            if (oldObject)
                oldObject->removeReference();
            m_object = object;
        }
        return *this;
    }
    ~RefVariantStorage()
    {
        hkReferencedObject* object = static_cast<hkReferencedObject*>(m_object);
        if (object)
            object->removeReference();
    }
    const hkClass* getClass() const
    {
        return hkRefVariant_getClass(this);
    }
};

// src: PC_PDB_2019 0x141748d10
namespace hkRootLevelContainer
{
    class NamedVariant
    {
    public:
        StringPtrStorage m_name;
        StringPtrStorage m_className;
        RefVariantStorage m_variant;

        NamedVariant(const char* name, const hkVariant& value);
    };
}

// src: PC_PDB_2019 0x141748d10
hkRootLevelContainer::NamedVariant::NamedVariant(const char* name, const hkVariant& v)
{
    m_name = name;
    m_variant = v;
    m_className = m_variant.getClass() ? hkClass_getName(m_variant.getClass()) : 0;
}
}   // namespace ns_hkRootLevelContainer_NamedVariant_ctor_hkVariant

// @f4 0x141748e80  Havok/common/serialize/util/hkRootLevelContainer.cpp:24
namespace ns_hkRootLevelContainer_NamedVariant_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x141748e80 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)



namespace hkRootLevelContainer {
class NamedVariant
{
public:
    NamedVariant(hkFinishLoadedObjectFlag);

    hkStringPtr m_name;   // 00
    hkStringPtr m_className;   // 08
    uint8_t m_variant[0x8];   // 10 hkRefVariant
};
}


hkRootLevelContainer::NamedVariant::NamedVariant(hkFinishLoadedObjectFlag f)
    : m_name(f), m_className(f)
{
}
}   // namespace ns_hkRootLevelContainer_NamedVariant_ctor_hkFinishLoadedObjectFlag

// @f4 0x1417490b0  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkRootLevelContainer_NamedVariant {

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;



namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x1417490b0
template <typename T>
void hkArrayUtil::destruct(T* t, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		t[i].~T();
}

class RefHolder
{
public:
	hkReferencedObject* m_p;

	~RefHolder()
	{
		if (m_p != 0)
			m_p->removeReference();
		m_p = 0;
	}
};

struct Elem
{
	hkStringPtr m_a;
	hkStringPtr m_b;
	RefHolder m_ref;
};

template void hkArrayUtil::destruct<Elem>(Elem* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace ns_hkArrayUtil_destruct_hkRootLevelContainer_NamedVariant

// @f4 0x1417491b0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkRootLevelContainer_NamedVariant_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1417491b0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;



class RefHolder
{
public:
	hkReferencedObject* m_p;

	~RefHolder()
	{
		if (m_p != 0)
			m_p->removeReference();
		m_p = 0;
	}
};

struct Elem
{
	hkStringPtr m_a;
	hkStringPtr m_b;
	RefHolder m_ref;
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x1417491b0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArray<Elem, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_hkRootLevelContainer_NamedVariant_hkContainerHeapAllocator_dtor

// @f4 0x1417494a0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkRootLevelContainer_NamedVariant_clearAndDeallocate {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;





namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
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

    // Destroys the elements and frees the buffer (unless it is not owned).
    // src: PC_PDB_2019 0x1417494a0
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








class hkRootLevelContainer
{
public:
    struct NamedVariant
    {
        hkStringPtr  m_name;
        hkStringPtr  m_className;
        hkRefVariant m_variant;
    };
};

template void hkArrayBase<hkRootLevelContainer::NamedVariant>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_hkRootLevelContainer_NamedVariant_clearAndDeallocate

// @f4 0x141749590  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkRootLevelContainer_NamedVariant_clear {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;






namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    // src: PC_PDB_2019 0x141749590
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkRootLevelContainer
{
public:
    struct NamedVariant
    {
        hkStringPtr  m_name;
        hkStringPtr  m_className;
        hkRefVariant m_variant;
    };
};

template void hkArrayBase<hkRootLevelContainer::NamedVariant>::clear();
}   // namespace ns_hkArrayBase_hkRootLevelContainer_NamedVariant_clear

// @f4 0x141749660  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkRootLevelContainer {
// src: PC_PDB_2019 0x141749660
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;



class RefHolder
{
public:
	hkReferencedObject* m_p;

	~RefHolder()
	{
		if (m_p != 0)
			m_p->removeReference();
		m_p = 0;
	}
};

struct Elem
{
	hkStringPtr m_a;
	hkStringPtr m_b;
	RefHolder m_ref;
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x141749660
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArray<Elem, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_clearAndDeallocate_hkRootLevelContainer
