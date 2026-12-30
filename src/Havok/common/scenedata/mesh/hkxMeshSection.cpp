// Functions of Havok/common/scenedata/mesh/hkxMeshSection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <intrin.h>
#include <new>
#include "havok_base.h"
#include "types/hkxIndexBuffer.h"

// @f4 0x141a9a8e0  Havok/common/scenedata/mesh/hkxMeshSection.cpp:39
int hkxIndexBuffer_getNumTriangles(void* item);

struct ItemList {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void** items;
    uint32_t unk20;
};

int hkxMeshSection_getNumTriangles(ItemList* list)
{
    int total = 0;
    for (int i = 0; i < (int)list->unk20; ++i) {
        void** items = list->items;
        void* item = items[i];
        total += hkxIndexBuffer_getNumTriangles(item);
    }
    return total;
}

// @f4 0x141a9a940  Havok/common/scenedata/mesh/hkxMeshSection.cpp:54
namespace ns_hkxMeshSection_getTriangleIndices {
// src: PC_PDB_2019 (class names from callee symbols)
class hkxIndexBuffer
{
public:
    int getNumTriangles() const;
    bool getTriangleIndices(unsigned int triIndex, unsigned int& indexAOut, unsigned int& indexBOut, unsigned int& indexCOut);
};

class hkxVertexBuffer;
class hkxMeshSection
{
public:
    void getTriangleIndices(unsigned int triIndex, unsigned int& indexAOut, unsigned int& indexBOut, unsigned int& indexCOut) const;

    void* vtable;                    // 00 hkReferencedObject
    uint32_t memSizeAndFlags;        // 08 // src: modding community
    uint32_t referenceCount;         // 0C // src: modding community
    hkxVertexBuffer* vertexBuffer;              // 10 // src: modding community
    hkxIndexBuffer** indexBuffers;   // 18 // src: modding community
    int numIndexBuffers;             // 20 // src: modding community
    int indexBuffersCapacityAndFlags; // 24 // src: modding community
};

// src: PC_PDB_2019 0x141a9a940
void hkxMeshSection::getTriangleIndices(unsigned int triIndex, unsigned int& indexAOut, unsigned int& indexBOut, unsigned int& indexCOut) const
{
    unsigned int curBase = 0;
    for (int i = 0; i < numIndexBuffers; i++)
    {
        hkxIndexBuffer* indexBuffer = indexBuffers[i];
        unsigned int numTriangles = indexBuffer->getNumTriangles();
        if (triIndex < curBase + numTriangles)
        {
            indexBuffer->getTriangleIndices(triIndex - curBase, indexAOut, indexBOut, indexCOut);
            return;
        }
        curBase += numTriangles;
    }
}
}   // namespace ns_hkxMeshSection_getTriangleIndices

// @f4 0x141a9a9f0  Havok/common/scenedata/mesh/hkxMeshSection.cpp:72
namespace ns_hkxMeshSection_collectVertexPositions {
// Havok scene-data types not supplied by the shared headers.
struct hkxVertexDescription
{
    struct ElementDecl
    {
        unsigned int m_byteOffset;
        unsigned short m_type;
        unsigned short m_usage;
        unsigned int m_byteStride;
        unsigned char m_numElements;
        unsigned char m_reserved[3];
        void* m_channelID;
    };

    hkArrayBase<ElementDecl> m_decls;

    const ElementDecl* getElementDecl(unsigned short usage, int index) const
    {
        int numDecl = 0;
        for (int di = 0; di < m_decls.getSize(); ++di)
        {
            if (m_decls[di].m_usage == usage)
            {
                if (numDecl == index)
                    return &m_decls[di];
                ++numDecl;
            }
        }
        return 0;
    }
};

class hkxVertexBuffer
{
public:
    void* getVertexDataPtr(const hkxVertexDescription::ElementDecl& elem);
    const hkxVertexDescription& getVertexDesc() const { return m_desc; }
    int getNumVertices() const { return static_cast<int>(m_numVerts); }

    unsigned char m_padding[0x60];
    unsigned int m_numVerts;
    unsigned char m_padding2[0x14];
    hkxVertexDescription m_desc;
};

struct hkxMeshSection
{
    void collectVertexPositions(hkArray<hkVector4f, hkContainerHeapAllocator>& verticesInOut) const;

    unsigned char m_padding[0x10];
    hkxVertexBuffer* m_vertexBuffer;
};

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

// src: PC_PDB_2019 0x141a9a9f0
void hkxMeshSection::collectVertexPositions(hkArray<hkVector4f, hkContainerHeapAllocator>& verticesInOut) const
{
    hkxVertexBuffer* buffer = m_vertexBuffer;
    if (!buffer)
        return;

    const hkxVertexDescription::ElementDecl* positionDecl = buffer->getVertexDesc().getElementDecl(1, 0);
    int numVerts = buffer->getNumVertices();
    if (!positionDecl || numVerts <= 0)
        return;

    hkVector4f* vertexData = static_cast<hkVector4f*>(buffer->getVertexDataPtr(*positionDecl));
    int oldSize = verticesInOut.getSize();
    unsigned int byteStride = positionDecl->m_byteStride;
    int newSize = oldSize + numVerts;
    int capacity = verticesInOut.getCapacity();
    if (capacity < newSize)
    {
        int doubled = capacity + capacity;
        int reserveSize = (newSize < doubled) ? doubled : newSize;
        hkResult result;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, &verticesInOut, reserveSize, sizeof(hkVector4f));
        (void)result;
    }

    verticesInOut.setSizeUnchecked(newSize);
    for (int i = 0; i < numVerts; ++i)
    {
        verticesInOut[oldSize + i].load4(reinterpret_cast<const float*>(vertexData));
        vertexData = reinterpret_cast<hkVector4f*>(reinterpret_cast<char*>(vertexData) + byteStride);
    }
}
}   // namespace ns_hkxMeshSection_collectVertexPositions

// @f4 0x141a9af70  Havok/common/base/types/hkrefptr.inl:73
namespace ns_hkRefPtr_hkxMaterial_operator_assign {
// src: PC_PDB_2019 0x14165cd30 (twin 0x141a9af70)

struct hkRefObj {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr {
    const hkRefObj* m_pntr;

    void hkRefPtr_hkxMaterial_operator_assign(const hkRefPtr& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call(hkRefPtr* a, const hkRefPtr& b) {
    a->hkRefPtr_hkxMaterial_operator_assign(b);
}
}   // namespace ns_hkRefPtr_hkxMaterial_operator_assign

// @f4 0x141a9b010  Havok/common/base/types/hkrefptr.inl:73
namespace ns_hkRefPtr_hkxVertexBuffer_operator_assign {
// src: PC_PDB_2019 0x14165cd30 (twin 0x141a9b010)

struct hkRefObj {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr {
    const hkRefObj* m_pntr;

    void hkRefPtr_hkxVertexBuffer_operator_assign(const hkRefPtr& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call(hkRefPtr* a, const hkRefPtr& b) {
    a->hkRefPtr_hkxVertexBuffer_operator_assign(b);
}
}   // namespace ns_hkRefPtr_hkxVertexBuffer_operator_assign

// @f4 0x141a9b160  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkRefPtr_hkxIndexBuffer_pushBack {



template <typename T>
class hkRefPtr
{
public:
	T* m_pntr;

	hkRefPtr& operator=(const hkRefPtr& rhs)
	{
		if (rhs.m_pntr)
			rhs.m_pntr->addReference();
		m_pntr = rhs.m_pntr;
		return *this;
	}
};


template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _pushBack(hkMemoryAllocator& alloc, const T& t);
};

template <typename T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T* p = &m_data[m_size];
	if (p)
		*p = t;
	++m_size;
}

template class hkArrayBase<hkRefPtr<hkxIndexBuffer>>;
}   // namespace ns_hkArrayBase_hkRefPtr_hkxIndexBuffer_pushBack

// @f4 0x141a9b1f0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkMeshBoneIndexMapping_reserve {
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141a9b1f0
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hkMeshBoneIndexMapping_reserve

// @f4 0x141a9b240  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkMeshBoneIndexMapping_setSize {


class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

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

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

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

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // src: PC_PDB_2019 0x141a9b240
    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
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
    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

struct hkMeshBoneIndexMapping
{
    hkArray<short, hkContainerHeapAllocator> m_mapping;
};

template void hkArrayBase<hkMeshBoneIndexMapping>::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_hkMeshBoneIndexMapping_setSize

// @f4 0x141a9b340  Havok/common/scenedata/mesh/hkxVertexDescription.inl:37
// src: PC_PDB_2019 0x141a9b340
struct hkxVertexDescription {
  struct ElementDecl { char pad[6]; unsigned short m_usage; char pad2[16]; };
  ElementDecl* m_data;
  int m_size;
  int m_cap;
  ElementDecl* getElementDecl(unsigned short usage, int index);
};
hkxVertexDescription::ElementDecl* hkxVertexDescription::getElementDecl(unsigned short usage, int index)
{
  int found = 0;
  int i = 0;
  for (long long k = 0; k < m_size; i++, k++) {
    if (m_data[i].m_usage == usage) {
      if (found == index) return &m_data[i];
      found++;
    }
  }
  return 0;
}

// @f4 0x141a9b460  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkRefPtr_hkxIndexBuffer_hkContainerHeapAllocator_pushBack {

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkContainerHeapAllocator : public hkMemoryAllocator
{
};


extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;


template <typename T>
class hkRefPtr
{
public:
	T* m_pntr;

	hkRefPtr& operator=(const hkRefPtr& rhs)
	{
		if (rhs.m_pntr != 0)
			rhs.m_pntr->addReference();
		m_pntr = rhs.m_pntr;
		return *this;
	}
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void pushBack(const T& t);
};

// src: PC_PDB_2019 0x141a9b460
template <typename T, typename A>
void hkArray<T, A>::pushBack(const T& e)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
	T* p = &m_data[m_size];
	if (p)
		*p = e;
	++m_size;
}

template class hkArray<hkRefPtr<hkxIndexBuffer>, hkContainerHeapAllocator>;
}   // namespace ns_hkArray_hkRefPtr_hkxIndexBuffer_hkContainerHeapAllocator_pushBack

// @f4 0x141a9b4f0  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hkMeshBoneIndexMapping_hkContainerHeapAllocator_setSize {


class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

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

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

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

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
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
    // src: PC_PDB_2019 0x141a9b4f0
    void setSize(int size)
    {
        this->_setSize(Allocator::get(this), size);
    }

    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

struct hkMeshBoneIndexMapping
{
    hkArray<short, hkContainerHeapAllocator> m_mapping;
};

template void hkArray<hkMeshBoneIndexMapping, hkContainerHeapAllocator>::setSize(int n);
}   // namespace ns_hkArray_hkMeshBoneIndexMapping_hkContainerHeapAllocator_setSize
