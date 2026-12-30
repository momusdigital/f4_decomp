// Functions of Havok/cloth/cloth/buffer/usage/hclBufferUsageTracker in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>
#include "shared/hkBitFieldBase.h"
#include "havok_base.h"

// @f4 0x141fb0740  Havok/cloth/cloth/buffer/usage/hclBufferUsageTracker.cpp:60
namespace ns_hclBufferUsageTracker_ctor {
// src: PC_PDB_2019 0x141fb0740

class hclClothData
{
public:
    struct BufferDefinition
    {
        unsigned char m_padding[0x20];
        int m_numVertices;
    };

    unsigned char m_padding00[0x28];
    hkArray<const BufferDefinition*, hkContainerHeapAllocator> m_bufferDefinitions;
    unsigned char m_padding38[0x48];
};

class hclBufferUsageTracker
{
public:
    struct BufferTracker
    {
        unsigned char m_padding[0x128];

        BufferTracker();
        ~BufferTracker();
        void setNumberOfVertices(unsigned int numVertices);
    };

protected:
    hclBufferUsageTracker(const hclClothData* clothData);

    const hclClothData* m_clothData;
    hkArray<BufferTracker, hkContainerHeapAllocator> m_bufferUsage;
};

hclBufferUsageTracker::hclBufferUsageTracker(const hclClothData* clothData)
    : m_clothData(clothData)
{
    m_bufferUsage.setSize(clothData->m_bufferDefinitions.getSize());

    for (int i = 0; i < clothData->m_bufferDefinitions.getSize(); ++i)
    {
        m_bufferUsage[i].setNumberOfVertices(
            clothData->m_bufferDefinitions[i]->m_numVertices);
    }
}
}   // namespace ns_hclBufferUsageTracker_ctor

// @f4 0x141fb0b50  Havok/common/base/container/array/hkArrayUtil.inl:15
namespace ns_hkArrayUtil_construct_hclBufferUsageTracker_BufferTracker {
struct hkBitFieldStorageA
{
    __forceinline hkBitFieldStorageA() : m_words(0), m_numBits(0) {}
    hkArray<unsigned int,hkContainerHeapAllocator> m_words;
    int m_numBits;
};
class hkBitField : public hkBitFieldBase<hkBitFieldStorageA>
{
public:
    __forceinline hkBitField() : hkBitFieldBase<hkBitFieldStorageA>() {}
};
struct BufferTracker
{
    hkBitField m_componentRead[4];
    hkBitField m_componentReadBeforeWrite[4];
    hkBitField m_componentWritten[4];
    hkBool m_trianglesRead;
};
void hkArrayUtil_construct_hclBufferUsageTracker_BufferTracker(BufferTracker* t, int n)
{
    for (int i = 0; i < n; ++i)
    {
        ::new ((t + i)) BufferTracker;
    }
}
}   // namespace ns_hkArrayUtil_construct_hclBufferUsageTracker_BufferTracker

// @f4 0x141fb0da0
namespace ns_hclBufferUsageTracker_BufferTracker_dtor {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);    // 0x20
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;    // hkContainerHeapAllocator::s_alloc


struct Entry
{
    hkArray<float> values;    // 0x00
    uint64_t unk10;                     // 0x10
};

class Owner_hclBufferUsageTracker_BufferTracker_dtor
{
public:
    ~Owner_hclBufferUsageTracker_BufferTracker_dtor();

    Entry first[4];           // 0x00
    Entry second[4];          // 0x60
    Entry third[4];           // 0xC0
};

Owner_hclBufferUsageTracker_BufferTracker_dtor::~Owner_hclBufferUsageTracker_BufferTracker_dtor()
{
}
}   // namespace ns_hclBufferUsageTracker_BufferTracker_dtor

// @f4 0x141fb1100  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hclBufferUsageTracker_BufferTracker_setSize {
struct Allocator;extern Allocator hkContainerHeapAllocator_s_alloc;
struct BufferTracker {char data[0x128];BufferTracker();void hclBufferUsageTracker_BufferTracker_dtor();~BufferTracker(){hclBufferUsageTracker_BufferTracker_dtor();}};
struct Array_hkArrayBase_hclBufferUsageTracker_BufferTracker_setSize;void hkArrayUtil_reserve(int*,Allocator*,Array_hkArrayBase_hclBufferUsageTracker_BufferTracker_setSize*,int,int);
struct Array_hkArrayBase_hclBufferUsageTracker_BufferTracker_setSize {BufferTracker* data;int count,capacity;void hkArrayBase_hclBufferUsageTracker_BufferTracker_setSize(Allocator*,int);};
void Array_hkArrayBase_hclBufferUsageTracker_BufferTracker_setSize::hkArrayBase_hclBufferUsageTracker_BufferTracker_setSize(Allocator* alloc,int n){int cap=capacity&0x3fffffff;if(cap<n){int twice=cap*2;int next=n<twice?twice:n;int status;hkArrayUtil_reserve(&status,alloc,this,next,296);}int removed=count-n;BufferTracker* end=data+n;while(--removed>=0)end[removed].~BufferTracker();int added=n-count;BufferTracker* first=data+count;for(int i=0;i<added;++i)new(first+i)BufferTracker;count=n;}
}   // namespace ns_hkArrayBase_hclBufferUsageTracker_BufferTracker_setSize

// @f4 0x141fb12e0  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_setSize_hclBufferUsageTracker {

class hkMemoryAllocator;

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

    template <typename T>
    static void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            t[i].~T();
    }

    template <typename T>
    static void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
            ::new ((t + i)) T;
    }
};

struct hclBufferUsageTracker
{
    struct BufferTracker
    {
        BufferTracker();
        ~BufferTracker();
        char data[0x128];
    };
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template <typename T>
class hkArrayBase
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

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

    T* m_data;              // 0x00
    int m_size;             // 0x08
    int m_capacityAndFlags; // 0x0c
};


template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void setSize(int size);
};

// src: PC_PDB_2019 0x141fb12e0
template <>
void hkArray<hclBufferUsageTracker::BufferTracker, hkContainerHeapAllocator>::setSize(int size)
{
    this->_reserve(hkContainerHeapAllocator_s_alloc, size);
    hkArrayUtil::destruct(this->m_data + size, this->m_size - size);
    hkArrayUtil::construct(this->m_data + this->m_size, size - this->m_size);
    this->m_size = size;
}
}   // namespace ns_hkArray_setSize_hclBufferUsageTracker
