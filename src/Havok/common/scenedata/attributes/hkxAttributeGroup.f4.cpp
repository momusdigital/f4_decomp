// Functions of Havok/common/scenedata/attributes/hkxAttributeGroup in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hkbEventBase.h"
#include "shared/hkbEventProperty.h"

// @f4 0x141a99930  Havok/common/scenedata/attributes/hkxAttributeGroup.cpp:166
namespace ns_hkxAttributeGroup_getQuaternionValue {
// src: PC_PDB_2019 0x141a99930 (hkxAttributeGroup::getQuaternionValue, Havok/Common/SceneData/Attributes/hkxAttributeGroup.cpp)
// Looks up an animated quaternion attribute by name and copies its first key into quaternionOut;
// warns (when asked to) and fails if the group has no such attribute.

// src: Havok (hkResult)
struct hkResult
{
    hkResult() {}
    hkResult(int e) : m_enum(e) {}

    int m_enum;
};




// src: Havok (hkxAnimatedQuaternion: hkReferencedObject header, then hkArray<hkReal> m_quaternions)
class hkxAnimatedQuaternion
{
public:
    void* m_vtable;              // 00
    int m_memSizeAndRefCount;    // 08
    float* m_quaternions;        // 10 hkArray<hkReal>::m_data
};



// hkError::messageWarning (src: Havok HK_WARN), not bound in the shared symbol map.
int hkError_messageWarning(int id, const char* description, const char* file, int line);

// src: PC_PDB_2019 (hkxAttributeGroup)
struct hkxAttributeGroup
{
    hkResult getQuaternionValue(const char* name, bool warnIfNotFound, hkQuaternionf& quaternionOut) const;

    hkStringPtr m_name;         // 00
};

// hkxAttributeGroup::findQuaternionAttributeByName (src: Havok), not bound in the shared symbol map.
const hkxAnimatedQuaternion* hkxAttributeGroup_findQuaternionAttributeByName(const hkxAttributeGroup* group, const char* name);

hkResult hkxAttributeGroup::getQuaternionValue(const char* name, bool warnIfNotFound, hkQuaternionf& quaternionOut) const
{
    const hkxAnimatedQuaternion* q = hkxAttributeGroup_findQuaternionAttributeByName(this, name);
    if (q)
    {
        quaternionOut.m_vec.load4(q->m_quaternions);
        return hkResult(0);
    }

    if (warnIfNotFound)
    {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << "Quaternion attribute " << name << " not found in " << m_name << " attribute group";
        hkError_messageWarning(0xabbaab81, assertBuf, "Attributes\\hkxAttributeGroup.cpp", 176);
    }
    return hkResult(1);
}
}   // namespace ns_hkxAttributeGroup_getQuaternionValue

// @f4 0x141a99f30  Havok/common/base/container/array/hkArrayUtil.inl:52
namespace ns_hkArrayUtil_constructWithArray_hkxAttribute {



struct hkxAttribute
{
    hkStringPtr m_name;
    hkRefVariant m_value;
};

struct hkTrait { template <int N> struct TraitBool {}; };

struct hkArrayUtil
{
    template <class T>
    static void constructWithArray(T* t, int n, const T* tcopy, hkTrait::TraitBool<0>);
};

// src: PC_PDB_2019 0x141a99f30
template <>
void hkArrayUtil::constructWithArray<hkxAttribute>(hkxAttribute* t, int n, const hkxAttribute* tcopy, hkTrait::TraitBool<0>)
{
    for (int i = 0; i < n; ++i)
        new (t + i) hkxAttribute(tcopy[i]);
}
}   // namespace ns_hkArrayUtil_constructWithArray_hkxAttribute

// @f4 0x141a9a0b0  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkxAttribute_setSize {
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

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // src: PC_PDB_2019 0x141a9a0b0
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



class hkbEventPayload : public hkReferencedObject
{
};





struct hkxAttribute
{
    hkxAttribute();

    hkStringPtr  m_name;
    hkRefVariant m_value;
};

template void hkArrayBase<hkxAttribute>::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_hkxAttribute_setSize

// @f4 0x141a9a1c0  Havok/common/base/container/array/hkarray.inl:382
namespace ns_hkArrayBase_hkxAttribute_spliceInto {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;



namespace hkMemUtil
{
    void memMove(void* dst, const void* src, int nbytes);
}



class hkPlacementNewArg;
inline void* operator new(size_t, hkPlacementNewArg* p) throw() { return p; }
inline void operator delete(void*, hkPlacementNewArg*) throw() {}





struct hkxAttribute
{
    hkStringPtr m_name;
    hkRefVariant m_value;
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline hkResult _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            const int cap2 = 2 * capacity;
            const int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
        return HK_SUCCESS;
    }

    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            t[i].~T();
    }

    static __forceinline void constructWithArray(T* t, int n, const T* tcopy)
    {
        for (int i = 0; i < n; ++i)
            new ((t + i)) T(tcopy[i]);
    }

    // Replaces numdel elements at index with numtoinsert copies from p.
    // src: PC_PDB_2019 0x141a9a1c0
    void _spliceInto(hkMemoryAllocator& alloc, int index, int numdel, const T* p, int numtoinsert)
    {
        const int newsize = m_size + numtoinsert - numdel;
        const int numtomove = m_size - index - numdel;
        if (newsize > getCapacity())
        {
            _reserve(alloc, newsize);
        }
        destruct(m_data + index, numdel);
        hkMemUtil::memMove(m_data + index + numtoinsert, m_data + index + numdel, numtomove * int(sizeof(T)));
        constructWithArray(m_data + index, numtoinsert, p);
        m_size = newsize;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkxAttribute>::_spliceInto(hkMemoryAllocator& alloc, int index, int numdel, const hkxAttribute* p, int numtoinsert);
}   // namespace ns_hkArrayBase_hkxAttribute_spliceInto

// @f4 0x141a9a3b0  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hkxAttribute_hkContainerHeapAllocator_setSize {
extern "C" long __cdecl _InterlockedCompareExchange(long* dest, long exchange, long comparand);

class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;



class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};



struct hkxAttribute
{
    hkStringPtr m_name;
    hkReferencedObject* m_value;

    hkxAttribute();

    ~hkxAttribute()
    {
        hkReferencedObject** value = &m_value;
        if (*value)
        {
            (*value)->removeReference();
        }
        *value = 0;
    }
};


template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    void setSize(int size);
};

// src: PC_PDB_2019 0x141a9a3b0
template <>
void hkArray<hkxAttribute, hkContainerHeapAllocator>::setSize(int size)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < size)
    {
        int newCapacity = (size < capacity * 2) ? capacity * 2 : size;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, newCapacity, sizeof(hkxAttribute));
    }
    {
        hkxAttribute* first = m_data + size;
        for (int index = m_size - size - 1; index >= 0; --index)
        {
            first[index].~hkxAttribute();
        }
    }
    {
        int count = size - m_size;
        hkxAttribute* dest = m_data + m_size;
        for (int i = 0; i < count; ++i)
        {
            new (dest + i) hkxAttribute();
        }
    }
    m_size = size;
}
}   // namespace ns_hkArray_hkxAttribute_hkContainerHeapAllocator_setSize

// @f4 0x141a99730  Havok/common/scenedata/attributes/hkxAttributeGroup.cpp:132
namespace ns_hkxAttributeGroup_getFloatValue {


int hkError_messageWarning(int id, const char* description, const char* file, int line);     // hkError::messageAssert





struct hkxVectorValue
{
    float m_vec[4];
};

struct hkxAttribute
{
    char pad00[0x10];
    const hkxVectorValue* m_value;  // 0x10
};

struct hkxAttributeGroup
{
    hkResult getFloatValue(const char* name, bool warnIfNotFound, float& floatOut) const;
    hkxAttribute* findFloatAttributeByName(const char* name) const;

    hkStringPtr m_name;             // 0x00
};

// src: PC_PDB_2019 0x141a99730
hkResult hkxAttributeGroup::getFloatValue(const char* name, bool warnIfNotFound, float& floatOut) const
{
    const hkxAttribute* attribute = findFloatAttributeByName(name);
    if (attribute)
    {
        floatOut = attribute->m_value->m_vec[0];
        return HK_SUCCESS;
    }
    if (warnIfNotFound)
    {
        char assertBuf[0x200];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << "Float attribute " << name << " not found in " << m_name << " attribute group";
        hkError_messageWarning(0xabbaab81, assertBuf, "Attributes\\" "hkxAttributeGroup.cpp", 0x8e);
    }
    return HK_FAILURE;
}
}   // namespace ns_hkxAttributeGroup_getFloatValue

// @f4 0x141a99830  Havok/common/scenedata/attributes/hkxAttributeGroup.cpp:149
namespace ns_hkxAttributeGroup_getVectorValue {


int hkError_messageWarning(int id, const char* description, const char* file, int line);     // hkError::messageAssert





struct hkxVectorValue
{
    float m_vec[4];
};

struct hkxAttribute
{
    char pad00[0x10];
    const hkxVectorValue* m_value;  // 0x10
};

struct hkxAttributeGroup
{
    hkResult getVectorValue(const char* name, bool warnIfNotFound, hkVector4f& vectorOut) const;
    hkxAttribute* findVectorAttributeByName(const char* name) const;

    hkStringPtr m_name;             // 0x00
};

// src: PC_PDB_2019 0x141a99830
hkResult hkxAttributeGroup::getVectorValue(const char* name, bool warnIfNotFound, hkVector4f& vectorOut) const
{
    const hkxAttribute* attribute = findVectorAttributeByName(name);
    if (attribute)
    {
        vectorOut.m_quad = _mm_loadu_ps(attribute->m_value->m_vec);
        return HK_SUCCESS;
    }
    if (warnIfNotFound)
    {
        char assertBuf[0x200];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << "Float attribute " << name << " not found in " << m_name << " attribute group";
        hkError_messageWarning(0xabbaab81, assertBuf, "Attributes\\" "hkxAttributeGroup.cpp", 0x9f);
    }
    return HK_FAILURE;
}
}   // namespace ns_hkxAttributeGroup_getVectorValue
