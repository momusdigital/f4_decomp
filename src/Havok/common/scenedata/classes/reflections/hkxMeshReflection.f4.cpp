// Functions of Havok/common/scenedata/classes/reflections/hkxMeshReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "havok_base.h"
#include "shared/hkbEventBase.h"
#include "shared/hkbEventProperty.h"
#include "types/hkbEventPayload.h"

// @f4 0x141a68f50  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkxAttribute {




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

// src: PC_PDB_2019 0x141a68f50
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
	hkStringPtr m_str;
	RefHolder m_ref;
};

template void hkArrayUtil::destruct<Elem>(Elem* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace ns_hkArrayUtil_destruct_hkxAttribute

// @f4 0x141a69050  Havok/common/scenedata/mesh/hkxMesh.h:40
namespace ns_hkxMesh_UserChannelInfo_ctor {
// src: PC_PDB_2019 0x141a69050 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)


class hkxAttributeHolder
{
public:
    virtual ~hkxAttributeHolder();

    uint8_t pad08[0x18];
};


namespace hkxMesh {
class UserChannelInfo : public hkxAttributeHolder
{
public:
    UserChannelInfo(hkFinishLoadedObjectFlag);

    hkStringPtr m_name;   // 20
    hkStringPtr m_className;   // 28
};
}


hkxMesh::UserChannelInfo::UserChannelInfo(hkFinishLoadedObjectFlag f)
    : m_name(f), m_className(f)
{
}
}   // namespace ns_hkxMesh_UserChannelInfo_ctor

// @f4 0x141a690a0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkxAttribute_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x141a690a0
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
	hkStringPtr m_str;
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

// src: PC_PDB_2019 0x141a690a0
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
}   // namespace ns_hkArray_hkxAttribute_hkContainerHeapAllocator_dtor

// @f4 0x141a69250
namespace ns_hkxAttribute_dtor {




// A named attribute of an exported scene object.
class hkxAttribute {
public:
    ~hkxAttribute();

    hkStringPtr m_name;
    hkRefVariant m_value;
};

// src: PC_PDB_2019 0x141a69250
hkxAttribute::~hkxAttribute()
{
}
}   // namespace ns_hkxAttribute_dtor

// @f4 0x141a692b0
// Havok 2014.1 hkxAttribute.h
struct hkxAttribute
{
	hkStringPtr m_name;
	hkRefVariant m_value;
};

// Havok 2014.1 hkxAttributeGroup.h
struct hkxAttributeGroup
{
	~hkxAttributeGroup();

	hkStringPtr m_name;
	hkArray<struct hkxAttribute> m_attributes;
};

// src: PC_PDB_2019 0x141a692b0
hkxAttributeGroup::~hkxAttributeGroup()
{
}

// @f4 0x141a69690  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkxAttribute_clearAndDeallocate {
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
    // src: PC_PDB_2019 0x141a69690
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








struct hkxAttribute
{
    hkStringPtr  m_name;
    hkRefVariant m_value;
};

template void hkArrayBase<hkxAttribute>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_hkxAttribute_clearAndDeallocate

// @f4 0x141a69800  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkxAttribute_clear {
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

    // Destroys the elements.
    // src: PC_PDB_2019 0x141a69800
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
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








struct hkxAttribute
{
    hkStringPtr  m_name;
    hkRefVariant m_value;
};

template void hkArrayBase<hkxAttribute>::clear();
}   // namespace ns_hkArrayBase_hkxAttribute_clear

// @f4 0x141a69920  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkxAttribute_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x141a69920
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
	hkStringPtr m_str;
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

// src: PC_PDB_2019 0x141a69920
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
}   // namespace ns_hkArray_hkxAttribute_hkContainerHeapAllocator_clearAndDeallocate
