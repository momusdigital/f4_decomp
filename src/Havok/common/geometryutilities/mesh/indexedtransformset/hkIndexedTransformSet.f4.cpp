// Functions of Havok/common/geometryutilities/mesh/indexedtransformset/hkIndexedTransformSet in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <emmintrin.h>
#include <new>
#include "havok_base.h"

// @f4 0x141ab6980  Havok/common/geometryutilities/mesh/indexedtransformset/hkIndexedTransformSet.cpp:36
namespace ns_hkIndexedTransformSet_ctor_hkIndexedTransformSetCinfo {

struct hkAllocatorStorage;
extern hkAllocatorStorage hkContainerHeapAllocator_s_alloc;

__forceinline hkMemoryAllocator& ContainerHeapAllocator()
{
    return *reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc);
}
extern const __m128 g_vectorfConstants_29_m128_f32_0;
extern const __m128 g_vectorfConstants_30_m128_f32_0;
extern const __m128 g_vectorfConstants_31_m128_f32_0;
extern const __m128 g_vectorfConstants_32_m128_f32_0;



template<class T> struct hkArrayElementOperations
{
    static __forceinline void construct(T* data, int count)
    {
        for (int i = 0; i < count; ++i)
            new (data + i) T;
    }
    static __forceinline void destruct(T* data, int count)
    {
        for (int i = count - 1; i >= 0; --i)
            data[i].~T();
    }
};

template<> struct hkArrayElementOperations<short>
{
    static __forceinline void construct(short*, int) {}
    static __forceinline void destruct(short*, int) {}
};
template<> struct hkArrayElementOperations<hkMatrix4f>
{
    static __forceinline void construct(hkMatrix4f*, int) {}
    static __forceinline void destruct(hkMatrix4f*, int) {}
};

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator&, void*, int, int);

    template<class T> static __forceinline void construct(T* data, int count)
    {
        hkArrayElementOperations<T>::construct(data, count);
    }

    template<class T> static __forceinline void destruct(T* data, int count)
    {
        hkArrayElementOperations<T>::destruct(data, count);
    }
};



template<class T>
class hkArrayBase
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline hkArrayBase(T* data, int size, int capacity)
        : m_data(data), m_size(size), m_capacityAndFlags(capacity) {}

    __forceinline void reserve(hkMemoryAllocator& allocator, int size)
    {
        if ((m_capacityAndFlags & 0x3fffffff) < size)
            hkArrayUtil::_reserve(allocator, this, size, sizeof(T));
    }

    __forceinline void setSize(hkMemoryAllocator& allocator, int size)
    {
        reserve(allocator, size);
        setSizeUnchecked(size);
    }

    __forceinline void setSizeUnchecked(int size)
    {
        hkArrayUtil::destruct(m_data + size, m_size - size);
        hkArrayUtil::construct(m_data + m_size, size - m_size);
        m_size = size;
    }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    __forceinline T* begin() { return m_data; }
    __forceinline const T* begin() const { return m_data; }
    __forceinline int getSize() const { return m_size; }
    __forceinline T& operator[](int index) { return m_data[index]; }
    __forceinline const T& operator[](int index) const { return m_data[index]; }

    void _append(hkMemoryAllocator&, const T*, int);

    inline void copyFromArray(hkMemoryAllocator& allocator, const hkArrayBase<T>& other)
    {
        clear();
        _append(allocator, other.m_data, other.m_size);
    }
};

template<class T, class Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T>
{
public:
    __forceinline hkArray() : hkArrayBase<T>(0, 0, 0x80000000) {}

    __forceinline void setSize(int size)
    {
        hkArrayBase<T>::setSize(ContainerHeapAllocator(), size);
    }

    __forceinline void reserve(int size)
    {
        hkArrayBase<T>::reserve(ContainerHeapAllocator(), size);
    }

    __forceinline hkArray& operator=(const hkArray& other)
    {
        this->copyFromArray(ContainerHeapAllocator(), other);
        return *this;
    }

    __forceinline ~hkArray()
    {
        this->clear();
        if (this->m_capacityAndFlags >= 0)
            ContainerHeapAllocator().bufFree(this->m_data,
                (this->m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = 0x80000000;
    }
};



struct hkMeshBoneIndexMapping
{
    hkArray<short> m_mapping;
};

struct hkIndexedTransformSetCinfo
{
    const hkMatrix4f* m_inverseMatrices;
    const hkMatrix4f* m_matrices;
    const short* m_matricesOrder;
    const hkStringPtr* m_matricesNames;
    int m_numMatrices;
    unsigned char m_allTransformsAreAffine;
    const hkMeshBoneIndexMapping* m_indexMappings;
    int m_numIndexMappings;
};

class hkIndexedTransformSet : public hkReferencedObject
{
public:
    hkArray<hkMatrix4f> m_matrices;
    hkArray<hkMatrix4f> m_inverseMatrices;
    hkArray<short> m_matricesOrder;
    hkArray<hkStringPtr> m_matricesNames;
    hkArray<hkMeshBoneIndexMapping> m_indexMappings;
    unsigned char m_allMatricesAreAffine;
    hkIndexedTransformSet(const hkIndexedTransformSetCinfo& info);
    virtual ~hkIndexedTransformSet();
};

namespace hkString
{
    __forceinline void memCpy16(void* destination, const void* source, int quads)
    {
        const __m128* input = static_cast<const __m128*>(source);
        __m128* output = static_cast<__m128*>(destination);
        while (quads)
        {
            __m128 value = *input;
            *output = value;
            ++input;
            ++output;
            --quads;
        }
    }
}

void hkString_memCpy(void* destination, const void* source, int bytes);

// src: PC_PDB_2019 0x141ab6980
hkIndexedTransformSet::hkIndexedTransformSet(const hkIndexedTransformSetCinfo& info)
{
    int numMatrices = info.m_numMatrices;
    m_matrices.reserve(numMatrices);
    m_matrices.setSizeUnchecked(numMatrices);
    if (!info.m_matrices)
    {
        for (int index = 0; index < numMatrices; ++index)
            m_matrices[index].setIdentity();
    }
    else
        hkString::memCpy16(m_matrices.begin(), info.m_matrices, static_cast<int>(numMatrices * sizeof(hkMatrix4f) / 16));

    if (info.m_inverseMatrices)
    {
        m_inverseMatrices.reserve(numMatrices);
        m_inverseMatrices.setSizeUnchecked(numMatrices);
        hkString::memCpy16(m_inverseMatrices.begin(), info.m_inverseMatrices,
            static_cast<int>(numMatrices * sizeof(hkMatrix4f) / 16));
    }
    m_allMatricesAreAffine = info.m_allTransformsAreAffine;

    if (info.m_matricesOrder)
    {
        m_matricesOrder.reserve(numMatrices);
        m_matricesOrder.setSizeUnchecked(numMatrices);
        hkString_memCpy(m_matricesOrder.begin(), info.m_matricesOrder, numMatrices * 2);
    }
    if (info.m_matricesNames)
    {
        m_matricesNames.reserve(numMatrices);
        m_matricesNames.setSizeUnchecked(numMatrices);
        for (int index = 0; index < numMatrices; ++index)
            m_matricesNames[index] = info.m_matricesNames[index];
    }
    if (info.m_indexMappings)
    {
        m_indexMappings.reserve(info.m_numIndexMappings);
        m_indexMappings.setSizeUnchecked(info.m_numIndexMappings);
        for (int index = 0; index < info.m_numIndexMappings; ++index)
        {
            m_indexMappings[index] = info.m_indexMappings[index];
        }
    }
}
}   // namespace ns_hkIndexedTransformSet_ctor_hkIndexedTransformSetCinfo

// @f4 0x141ab7d30
// src: PC_PDB_2019 0x141ab7d30

// One bone's mapping into the transform set: a list of bone indices, so the
// outer array's element destructor is itself an hkArray teardown (stride 0x10,
// freeing sizeof(hkInt16) * capacity).
class hkMeshBoneIndexMapping
{
public:
    hkArray<hkInt16, hkContainerHeapAllocator> m_boneIndices;
};

class __declspec(novtable) hkIndexedTransformSet : public hkReferencedObject
{
public:
    virtual ~hkIndexedTransformSet();

private:
    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_matrices;                    // 0x10
    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_inverseMatrices;             // 0x20
    hkArray<hkInt16, hkContainerHeapAllocator> m_matricesOrder;                  // 0x30
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_matricesNames;              // 0x40
    hkArray<hkMeshBoneIndexMapping, hkContainerHeapAllocator> m_indexMappings;   // 0x50
    hkBool m_allMatricesAreAffine;                                               // 0x60
};

hkIndexedTransformSet::~hkIndexedTransformSet()
{
}
