// Functions of Havok/cloth/cloth/transformset/usage/hclTransformSetUsageTracker in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "havok_base.h"
#include "shared/hkbEventBase.h"
#include "shared/hkbEventProperty.h"
#include "types/hkbEventPayload.h"

// @f4 0x141fb13c0  Havok/cloth/cloth/transformset/usage/hclTransformSetUsageTracker.cpp:16
namespace ns_hclTransformSetUsageTracker_trackClothDataTransformSetUsage {
// The container heap allocator's static instance is not in the symbol map, so the arrays reach it through its placeholder.
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

class hclTransformSetUsageTracker;
struct hclTransformSetUsage;

class hclOperator
{
public:
    virtual void v00();
    virtual void v08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void spuSupported();
    virtual void spuElfsSupported();
    virtual void notifyPreExecution();
    virtual void getBufferUsage();
    virtual void fillUsage(hclTransformSetUsageTracker& tracker) const;
};

struct hclTransformSetUsage
{
    struct TransformTracker
    {
        ~TransformTracker();
        uint64_t unk0;
        uint64_t unk8;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
    };
};

struct hclUsedTransformSet
{
    int transformSetIndex;
    int pad04;
    hclTransformSetUsage usage;
    uint8_t tail00;
    uint8_t tail01;
    uint8_t tail02;
    uint8_t tail03;
    uint8_t tail04;
    uint8_t tail05;
    uint8_t tail06;
    uint8_t tail07;
    uint8_t tail08;
    uint8_t tail09;
    uint8_t tail0a;
    uint8_t tail0b;
    uint8_t tail0c;
    uint8_t tail0d;
    uint8_t tail0e;
    uint8_t tail0f;
    uint8_t tail10;
    uint8_t tail11;
    uint8_t tail12;
    uint8_t tail13;
    uint8_t tail14;
    uint8_t tail15;
    uint8_t tail16;
};

struct hclClothState
{
    uint64_t unk0;
    uint64_t unk8;
    uint64_t m_name_m_stringAndFlag;
    hkArray<int, ContainerHeap> m_usedOperators;
    uint64_t m_usedBuffers_m_data;
    uint64_t unk30;
    hkArray<hclUsedTransformSet, ContainerHeap> m_usedTransformSets;
};

class hclClothData
{
public:
    uint64_t unk0;
    uint64_t unk8;
    uint64_t m_name_m_stringAndFlag;
    uint64_t m_simClothDatas_m_data;
    uint64_t unk20;
    uint64_t m_bufferDefinitions_m_data;
    uint64_t unk30;
    uint64_t m_transformSetDefinitions_m_data;
    uint64_t unk40;
    hkArray<hclOperator*, ContainerHeap> m_operators;
    hkArray<hclClothState*, ContainerHeap> m_clothStateDatas;
};

class hclTransformSetUsageTracker
{
public:
    struct ComponentTransformTrackers
    {
        hclTransformSetUsage::TransformTracker m_trackers[2];
    };

    static void trackClothDataTransformSetUsage(hclClothData* clothData);

protected:
    hclTransformSetUsageTracker(const hclClothData* clothData);
    void getTransformSetUsageResult(unsigned int transformSetIndex, hclTransformSetUsage& usage) const;

    const hclClothData* m_clothData;
    hkArray<ComponentTransformTrackers, ContainerHeap> m_transformSetTransformUsage;
};

// src: PC_PDB_2019 0x141fb13c0
void hclTransformSetUsageTracker::trackClothDataTransformSetUsage(hclClothData* clothData)
{
    for (int s = 0; s < clothData->m_clothStateDatas.getSize(); ++s)
    {
        hclClothState* state = clothData->m_clothStateDatas[s];
        hclTransformSetUsageTracker tracker(clothData);
        for (int i = 0; i < state->m_usedOperators.getSize(); ++i)
        {
            clothData->m_operators[state->m_usedOperators[i]]->fillUsage(tracker);
        }
        for (int i = 0; i < state->m_usedTransformSets.getSize(); ++i)
        {
            hclUsedTransformSet& u = state->m_usedTransformSets[i];
            tracker.getTransformSetUsageResult(u.transformSetIndex, u.usage);
        }
    }
}
}   // namespace ns_hclTransformSetUsageTracker_trackClothDataTransformSetUsage

// @f4 0x141fb1c20  Havok/common/base/container/array/hkArrayUtil.inl:66
struct Half_hclTransformSetUsage_TransformTracker_dtor
{
    ~Half_hclTransformSetUsage_TransformTracker_dtor();
    char data[0x48];
};

// An element holding two halves, destroyed last to first.
struct Pair
{
    Half_hclTransformSetUsage_TransformTracker_dtor halves[2];
};

// Destroys count elements in reverse order.
void hkArrayUtil_destruct_hclTransformSetUsageTracker(Pair* elements, int32_t count)
{
    for (int32_t i = count - 1; i >= 0; --i)
        elements[i].~Pair();
}

// @f4 0x141fb1e40
namespace ns_hclTransformSetUsageTracker_dtor {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int size);
    virtual void BlockFree(void* block, int size);
    virtual void* BufAlloc(int& size);
    virtual void BufFree(void* buffer, int size);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct TransformTracker
{
    uint8_t unk00[0x48];

    ~TransformTracker() { hclTransformSetUsage_TransformTracker_dtor(); }
    void hclTransformSetUsage_TransformTracker_dtor();
};

struct ComponentTransformTrackers
{
    TransformTracker parts[2];

};

struct PartPairArray
{
    ComponentTransformTrackers* data;
    int size;
    int capacityAndFlags;
};

class hclClothData;
struct hclTransformSetUsageTracker
{
    hclClothData* m_clothData;
    PartPairArray pairs;

    void hclTransformSetUsageTracker_dtor();
};

void hclTransformSetUsageTracker::hclTransformSetUsageTracker_dtor()
{
    ComponentTransformTrackers* items = pairs.data;
    for (int i = pairs.size - 1; i >= 0; --i)
        items[i].~ComponentTransformTrackers();
    pairs.size = 0;
    if (pairs.capacityAndFlags >= 0)
    {
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->BufFree(pairs.data, (pairs.capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(ComponentTransformTrackers)));
    }
    pairs.data = 0;
    pairs.capacityAndFlags = 0x80000000;
}
}   // namespace ns_hclTransformSetUsageTracker_dtor

// @f4 0x141fb2010  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_hclTransformSetUsageTracker {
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
    // src: PC_PDB_2019 0x141fb2010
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






class hkBitField
{
public:
    unsigned int* m_words;
    int           m_size;
    int           m_capacityAndFlags;
    int           m_numBits;
};

class hclTransformSetUsage
{
public:
    struct TransformTracker
    {
        ~TransformTracker();

        hkBitField m_read;
        hkBitField m_readBeforeWrite;
        hkBitField m_written;
    };
};

class hclTransformSetUsageTracker
{
public:
    struct ComponentTransformTrackers
    {
        hclTransformSetUsage::TransformTracker m_trackers[2];
    };
};

template void hkArrayBase<hclTransformSetUsageTracker::ComponentTransformTrackers>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_clearAndDeallocate_hclTransformSetUsageTracker

// @f4 0x141fb2270  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hclTransformSetUsageTracker_ComponentTransformTrackers_clear {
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
    // src: PC_PDB_2019 0x141fb2270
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






class hkBitField
{
public:
    unsigned int* m_words;
    int           m_size;
    int           m_capacityAndFlags;
    int           m_numBits;
};

class hclTransformSetUsage
{
public:
    struct TransformTracker
    {
        ~TransformTracker();

        hkBitField m_read;
        hkBitField m_readBeforeWrite;
        hkBitField m_written;
    };
};

class hclTransformSetUsageTracker
{
public:
    struct ComponentTransformTrackers
    {
        hclTransformSetUsage::TransformTracker m_trackers[2];
    };
};

template void hkArrayBase<hclTransformSetUsageTracker::ComponentTransformTrackers>::clear();
}   // namespace ns_hkArrayBase_hclTransformSetUsageTracker_ComponentTransformTrackers_clear

// @f4 0x141fb2300  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hclTransformSetUsageTracker {
// src: PC_PDB_2019 0x141fb2300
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

class hclTransformSetUsage
{
public:
	class TransformTracker
	{
	public:
		~TransformTracker() throw();

		char m_pad[0x48];
	};
};

struct Elem
{
	hclTransformSetUsage::TransformTracker m_trackers[2];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x141fb2300
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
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
template void hkArray<Elem, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_clearAndDeallocate_hclTransformSetUsageTracker
