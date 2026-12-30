// Functions of Havok/behavior/behavior/generator/hkbGeneratorPartitionInfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hkStringMapOperations.h"
#include "shared/hkBitFieldStorage.h"
#include "shared/hkBitFieldBase.h"
#include "shared/hkCachedHashMap.h"
#include "shared/hkFixedArray.h"
#include "fields/hkbGeneratorPartitionInfo.h"

// @f4 0x141872490  Havok/behavior/behavior/generator/hkbGeneratorPartitionInfo.cpp:20
namespace ns_hkbGeneratorPartitionInfo_ctor {
// src: PC_PDB_2019 0x141872490 (class name, constructor)
// src: PDB 1.10.155 (member names and types)
class hkbGeneratorPartitionInfo
{
public:
    hkbGeneratorPartitionInfo();

    unsigned int m_boneMask[8];
    unsigned int m_partitionMask[1];
    short m_numBones;
    short m_numMaxPartitions;
};

void hkString_memSet(void* dst, const int c, int n);  // hkString::memSet (src: PDB 1.10.155)

hkbGeneratorPartitionInfo::hkbGeneratorPartitionInfo()
    : m_numBones(0), m_numMaxPartitions(0)
{
    hkString_memSet(m_partitionMask, 0, sizeof(m_partitionMask));
    hkString_memSet(m_boneMask, 0, sizeof(m_boneMask));
}
}   // namespace ns_hkbGeneratorPartitionInfo_ctor

// @f4 0x1418724d0  Havok/behavior/behavior/generator/hkbGeneratorPartitionInfo.cpp:28
extern void hkString_memCpy(uint64_t, uint64_t, uint64_t);

int64_t hkbGeneratorPartitionInfo_ctor_2(int64_t self,int64_t partitionInfo)
{
  *(uint16_t *)&((fields::hkbGeneratorPartitionInfo *)self)->m_numBones = *(uint16_t *)(partitionInfo + 0x24);
  *(uint16_t *)&((fields::hkbGeneratorPartitionInfo *)self)->m_numMaxPartitions = *(uint16_t *)(partitionInfo + 0x26);
  hkString_memCpy((uint64_t)(self + 0x20), (uint64_t)(partitionInfo + 0x20), (uint64_t)(4));
  hkString_memCpy((uint64_t)(self), (uint64_t)(partitionInfo), (uint64_t)(0x20));
  return self;
}

// @f4 0x141872530  Havok/behavior/behavior/generator/hkbGeneratorPartitionInfo.cpp:34
namespace ns_hkbGeneratorPartitionInfo_initWithPartitionIndices {
class hkaSkeleton
{
public:
    struct Partition
    {
        void* name;
        short startBoneIndex;
        short numBones;
    };

    uint8_t unknown000[0x78];
    hkArray<Partition, hkContainerHeapAllocator> m_partitions;
};

class hkbGeneratorPartitionInfo
{
public:
    void initWithPartitionIndices(const hkaSkeleton& skeleton, const short* partitionIndices, int numPartitionIndices);

    unsigned int m_boneMask[8];
    unsigned int m_partitionMask[1];
    short m_numBones;
    short m_numMaxPartitions;
};

static void setPartitionBit(unsigned int* words, int idx) { words[idx >> 5] |= 1 << (idx & 31); }

// src: PC_PDB_2019 0x141872530
void hkbGeneratorPartitionInfo::initWithPartitionIndices(const hkaSkeleton& skeleton, const short* partitionIndices, int numPartitionIndices)
{
    m_numMaxPartitions = (short)skeleton.m_partitions.getSize();
    m_partitionMask[0] = 0;
    for (int i = 0; i < 8; ++i)
        m_boneMask[i] = 0;
    m_numBones = 0;

    for (hkLong i = 0; i < numPartitionIndices; ++i)
    {
        short partitionIndex = partitionIndices[i];
        const hkaSkeleton::Partition& partition = skeleton.m_partitions[partitionIndex];
        setPartitionBit(m_partitionMask, partitionIndex);
        const int startBoneIndex = partition.startBoneIndex;
        const int endBoneIndex = startBoneIndex + partition.numBones;
        const int startWord = startBoneIndex >> 5;
        const int endWord = endBoneIndex >> 5;
        const int startMask = -1 << (startBoneIndex & 31);
        const int endMask = ~(-1 << (endBoneIndex & 31));

        if (startWord != endWord)
        {
            m_boneMask[startWord] = (m_boneMask[startWord] & ~startMask) | startMask;
            if (endMask)
                m_boneMask[endWord] = (m_boneMask[endWord] & ~endMask) | endMask;
            hkString::memSet4(&m_boneMask[startWord + 1], -1, endWord - startWord - 1);
        }
        else
        {
            const hkUint32 mask = startMask & endMask;
            if (mask)
                m_boneMask[startWord] = (m_boneMask[startWord] & ~mask) | mask;
        }

        m_numBones += partition.numBones;
    }
}
}   // namespace ns_hkbGeneratorPartitionInfo_initWithPartitionIndices

// @f4 0x141872680  Havok/behavior/behavior/generator/hkbGeneratorPartitionInfo.cpp:66
namespace ns_hkbGeneratorPartitionInfo_initWithAllPartitions {
typedef int16_t hkInt16;
typedef int32_t hkInt32;
typedef uint32_t hkUint32;





template<typename T, typename Allocator>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};



typedef hkBitFieldBase<hkBitFieldStorage<hkArray<hkUint32, hkContainerHeapAllocator> > > hkBitField;

class hkaBone;

class hkaSkeleton : public hkReferencedObject
{
public:
    struct LocalFrameOnBone;
    struct Partition;

    hkStringPtr m_name;
    hkArray<hkInt16, hkContainerHeapAllocator> m_parentIndices;
    hkArray<hkaBone, hkContainerHeapAllocator> m_bones;
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_referencePose;
    hkArray<float, hkContainerHeapAllocator> m_referenceFloats;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_floatSlots;
    hkArray<LocalFrameOnBone, hkContainerHeapAllocator> m_localFrames;
    hkArray<Partition, hkContainerHeapAllocator> m_partitions;
};

namespace hkString
{
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void memSet4(void* dst, const int value, int numWords)
    {
        hkUint32* dst32 = reinterpret_cast<hkUint32*>(dst);
        for (int i = numWords - 1; i >= 0; --i)
            *(dst32++) = value;
    }
}

// Sets bits [startBit, startBit + numBits) of a word array (the hkBitField range assignment with bit value 1).
static __forceinline void setBitRange(hkUint32* words, int startBit, int numBits, int bitVal)
{
    const int endBit = startBit + numBits;
    const int startWord = startBit >> 5;
    const int endWord = endBit >> 5;
    const hkUint32 startMask = hkUint32(-1 << (startBit & 31));
    const hkUint32 endMask = ~hkUint32(-1 << (endBit & 31));
    const hkUint32 fillValue = hkUint32(-bitVal);

    if (startWord != endWord)
    {
        words[startWord] = (words[startWord] & ~startMask) | (fillValue & startMask);
        if (endMask)
            words[endWord] = (words[endWord] & ~endMask) | (fillValue & endMask);
        hkString::memSet4(&words[startWord + 1], fillValue, endWord - startWord - 1);
    }
    else
    {
        const hkUint32 mask = startMask & endMask;
        if (mask)
            words[startWord] = (words[startWord] & ~mask) | (fillValue & mask);
    }
}

class hkbGeneratorPartitionInfo
{
public:
    enum
    {
        MAX_NUM_BONES = 256,
        MAX_NUM_PARTITIONS = 32
    };

    void initWithAllPartitions(const hkaSkeleton& skeleton);


    hkUint32 m_boneMask[MAX_NUM_BONES / 32];
    hkUint32 m_partitionMask[MAX_NUM_PARTITIONS / 32];
    hkInt16 m_numBones;
    hkInt16 m_numMaxPartitions;
};

// Marks every bone and every partition of the skeleton as present.
// src: PC_PDB_2019 0x141872680
void hkbGeneratorPartitionInfo::initWithAllPartitions(const hkaSkeleton& skeleton)
{
    m_numMaxPartitions = hkInt16(skeleton.m_partitions.m_size);
    m_numBones = hkInt16(skeleton.m_bones.m_size);
    setBitRange(m_partitionMask, 0, m_numMaxPartitions, 1);
    setBitRange(m_boneMask, 0, m_numBones, 1);
}
}   // namespace ns_hkbGeneratorPartitionInfo_initWithAllPartitions

// @f4 0x141872770  Havok/behavior/behavior/generator/hkbGeneratorPartitionInfo.cpp:79
namespace ns_hkbGeneratorPartitionInfo_mirror {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?mirror@hkbGeneratorPartitionInfo@@QEAAXAEBVhkaSkeleton@@AEBVhkaMirroredSkeleton@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuBehavior/Behavior/hkbBehavior.h -Gd -TP
// source: Havok/Behavior/Behavior/Generator/hkbGeneratorPartitionInfo.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
template<class T0, class T1> class hkStringMap;
class hkLocalFrame;
class hkaBone;
class hkaMirroredSkeleton;
class hkaSkeleton;
class hkbGeneratorPartitionInfo;
class hkbGeneratorPartitionInfo
{
public:
	void mirror(hkaSkeleton const & skeleton, hkaMirroredSkeleton const & mirroredSkeleton);
	void initWithPartitionIndices(hkaSkeleton const & skeleton, short const * partitionIndices, int numPartitionIndices);
	unsigned int m_boneMask[8];
	unsigned int m_partitionMask[1];
	short m_numBones;
	short m_numMaxPartitions;
};
class hkaSkeleton : public hkReferencedObject
{
public:
	struct LocalFrameOnBone;
	struct Partition;
	hkStringPtr m_name;
	hkArray<short,hkContainerHeapAllocator> m_parentIndices;
	hkArray<hkaBone,hkContainerHeapAllocator> m_bones;
	hkArray<hkQsTransformf,hkContainerHeapAllocator> m_referencePose;
	hkArray<float,hkContainerHeapAllocator> m_referenceFloats;
	hkArray<hkStringPtr,hkContainerHeapAllocator> m_floatSlots;
	hkArray<hkaSkeleton::LocalFrameOnBone,hkContainerHeapAllocator> m_localFrames;
	hkArray<hkaSkeleton::Partition,hkContainerHeapAllocator> m_partitions;
};
template<> class hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>
{
public:
	struct Elem;
	hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>::Elem* m_elem;
	int m_numElems;
	int m_hashMod;
	hkStringMapOperations m_ops;
};
template<> class hkStringMap<char const *,hkContainerHeapAllocator>
{
public:
	hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator> m_map;
};
class hkaMirroredSkeleton : public hkReferencedObject
{
public:
	short getPartitionPair(short pi) const;
	short* m_bonePairMap;
	short* m_partitionPairMap;
	const hkaSkeleton* m_skeleton;
	const short* m_parentIndices;
	int m_numBones;
	hkQuaternionf* m_boneInvariants;
	hkStringMap<char const *,hkContainerHeapAllocator> m_annotationNameMap;
	const hkaSkeleton::Partition* m_partitions;
	short m_numPartitions;
};
struct hkBitFieldLocal
{
    const unsigned int* m_words;
    int m_offset;
    int m_numBits;
    int get(int index) const
    {
        const int wordIdx = (index >> 5) - m_offset;
        return ((m_words[wordIdx] >> (index & 31)) & 1);
    }
};
void hkbGeneratorPartitionInfo::mirror(hkaSkeleton const & skeleton, hkaMirroredSkeleton const & mirroredSkeleton)
{
    const int numMax = m_numMaxPartitions;
    short* indices = hkAllocateStack<short>(numMax);
    int numMirrored = 0;
    const hkBitFieldLocal bits = { m_partitionMask, 0, 32 };
    for (short i = 0; i < m_numMaxPartitions; i++)
    {
        if (bits.get(i))
        {
            indices[numMirrored++] = mirroredSkeleton.getPartitionPair(i);
        }
    }
    initWithPartitionIndices(skeleton, indices, numMirrored);
    hkDeallocateStack(indices, numMax);
}
}   // namespace ns_hkbGeneratorPartitionInfo_mirror

// @f4 0x1418728c0  Havok/behavior/behavior/generator/hkbGeneratorPartitionInfo.cpp:101
extern uint64_t hkBitFieldBase_countOnes(uint64_t, uint32_t);
extern void hkbGeneratorPartitionInfo_truncateBoneMaskToNumBones(uint64_t, uint32_t);
extern void hkbGeneratorPartitionInfo_truncatePartitionMaskToNumBones(uint64_t, uint64_t, uint32_t);

void hkbGeneratorPartitionInfo_setNumLodBones(int64_t self,uint64_t skeleton,short numLodBones)
{
  short countOnes;
  int value2;

  value2 = (int)numLodBones;
  countOnes = (short)hkBitFieldBase_countOnes((uint64_t)(self), (uint32_t)(value2));
  if (countOnes != ((fields::hkbGeneratorPartitionInfo *)self)->m_numBones) {
    ((fields::hkbGeneratorPartitionInfo *)self)->m_numBones = countOnes;
    hkbGeneratorPartitionInfo_truncateBoneMaskToNumBones((uint64_t)(self), (uint32_t)(value2));
    hkbGeneratorPartitionInfo_truncatePartitionMaskToNumBones((uint64_t)(self), (uint64_t)(skeleton), (uint32_t)(value2));
  }
  return;
}

// @f4 0x141872a00  Havok/behavior/behavior/generator/hkbGeneratorPartitionInfo.cpp:142
struct hkaBone;

class hkaSkeleton : public hkReferencedObject
{
public:
    struct LocalFrameOnBone;

    struct Partition
    {
        hkStringPtr m_name;
        short m_startBoneIndex;
        short m_numBones;
    };

    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
    hkArray<hkaBone> m_bones;
    hkArray<hkQsTransformf> m_referencePose;
    hkArray<float> m_referenceFloats;
    hkArray<hkStringPtr> m_floatSlots;
    hkArray<LocalFrameOnBone> m_localFrames;
    hkArray<Partition> m_partitions;
};

class hkbGeneratorPartitionInfo
{
public:
    hkUint32 m_boneMask[8];
    hkUint32 m_partitionMask[1];
    short m_numBones;
    short m_numMaxPartitions;

    short getBoneIndexFromTrackIdx(hkaSkeleton const& skeleton, short trackIndex) const;
};

// src: PC_PDB_2019 0x141872a00
short hkbGeneratorPartitionInfo::getBoneIndexFromTrackIdx(hkaSkeleton const& skeleton, short trackIndex) const
{
    short boneIdxOut = trackIndex;
    const hkUint32* partitionMask = m_partitionMask;
    short numTracks = 0;
    for (int i = 0; i < m_numMaxPartitions; ++i)
    {
        if ((partitionMask[i >> 5] >> (i & 0x1f)) & 1)
        {
            const hkaSkeleton::Partition& p = skeleton.m_partitions[i];
            int boneIdx = (int)trackIndex - (int)numTracks + (int)p.m_startBoneIndex;
            if (boneIdx >= p.m_startBoneIndex && boneIdx <= (short)(p.m_startBoneIndex + p.m_numBones - 1))
            {
                boneIdxOut = (short)boneIdx;
                break;
            }
            numTracks += p.m_numBones;
        }
    }
    return boneIdxOut;
}

// @f4 0x141872ae0  Havok/behavior/behavior/generator/hkbGeneratorPartitionInfo.cpp:168
namespace ns_hkbGeneratorPartitionInfo_truncateMasksToLOD {
typedef int16_t hkInt16;
typedef int32_t hkInt32;
typedef uint32_t hkUint32;








typedef hkBitFieldBase<hkBitFieldStorage<hkArray<hkUint32, hkContainerHeapAllocator> > > hkBitField;

class hkaBone;

class hkaSkeleton : public hkReferencedObject
{
public:
    struct LocalFrameOnBone;
    struct Partition;

    hkStringPtr m_name;
    hkArray<hkInt16, hkContainerHeapAllocator> m_parentIndices;
    hkArray<hkaBone, hkContainerHeapAllocator> m_bones;
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_referencePose;
    hkArray<float, hkContainerHeapAllocator> m_referenceFloats;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_floatSlots;
    hkArray<LocalFrameOnBone, hkContainerHeapAllocator> m_localFrames;
    hkArray<Partition, hkContainerHeapAllocator> m_partitions;
};

class hkbGeneratorPartitionInfo
{
public:
    enum
    {
        MAX_NUM_BONES = 256,
        MAX_NUM_PARTITIONS = 32
    };

    void truncateMasksToLOD(const hkaSkeleton& skeleton);

private:
    void truncateBoneMaskToNumBones(int numBones);
    void truncatePartitionMaskToNumBones(const hkaSkeleton& skeleton, int numBones);

    bool getBone(int i) const { return ((m_boneMask[i >> 5] >> (i & 0x1f)) & 1) != 0; }

public:

    hkUint32 m_boneMask[MAX_NUM_BONES / 32];
    hkUint32 m_partitionMask[MAX_NUM_PARTITIONS / 32];
    hkInt16 m_numBones;
    hkInt16 m_numMaxPartitions;
};

// Cuts the masks down to the first m_numBones bones that are set (the skeleton's LOD).
// src: PC_PDB_2019 0x141872ae0
void hkbGeneratorPartitionInfo::truncateMasksToLOD(const hkaSkeleton& skeleton)
{
    int numSet = 0;
    int i = 0;
    do
    {
        if (numSet == m_numBones)
            break;
        numSet += (m_boneMask[i >> 5] >> (i & 0x1f)) & 1;
        i++;
    } while (i < MAX_NUM_BONES);
    truncateBoneMaskToNumBones(i);
    truncatePartitionMaskToNumBones(skeleton, i);
}
}   // namespace ns_hkbGeneratorPartitionInfo_truncateMasksToLOD

// @f4 0x141872e30  Havok/common/base/container/bitfield/hkBitField.inl:209
namespace ns_hkBitFieldImpl_inplaceBitwiseOp_hkbGeneratorPartitionInfo {
struct BitFieldWords {
    unsigned int* m_words;  // 00 (the word array)
    int m_numWords;         // 08
};

// src: PC_PDB_2019 0x141872e30 (hkBitFieldImpl::inplaceBitwiseOp<...>)
// ret = op(ret, a) word by word, from the last word down.
void hkBitFieldImpl_inplaceBitwiseOp_hkbGeneratorPartitionInfo(BitFieldWords* ret, const BitFieldWords* a, unsigned int (*op)(unsigned int, unsigned int))
{
    int i = a->m_numWords;
    unsigned int* retWords = ret->m_words;
    const unsigned int* aWords = a->m_words;
    while (i--) {
        retWords[i] = op(retWords[i], aWords[i]);
    }
}
}   // namespace ns_hkBitFieldImpl_inplaceBitwiseOp_hkbGeneratorPartitionInfo

// @f4 0x141872e90  Havok/common/base/container/bitfield/hkBitField.inl:209
namespace ns_hkBitFieldImpl_inplaceBitwiseOp_hkLocalArray {
struct BitFieldWords {
    unsigned int* m_words;  // 00 (the word array)
    int m_numWords;         // 08
};

// src: PC_PDB_2019 0x141872e90 (hkBitFieldImpl::inplaceBitwiseOp<...>)
// ret = op(ret, a) word by word, from the last word down.
void hkBitFieldImpl_inplaceBitwiseOp_hkLocalArray(BitFieldWords* ret, const BitFieldWords* a, unsigned int (*op)(unsigned int, unsigned int))
{
    int i = a->m_numWords;
    unsigned int* retWords = ret->m_words;
    const unsigned int* aWords = a->m_words;
    while (i--) {
        retWords[i] = op(retWords[i], aWords[i]);
    }
}
}   // namespace ns_hkBitFieldImpl_inplaceBitwiseOp_hkLocalArray

// @f4 0x141872f30  Havok/common/base/container/bitfield/hkBitField.inl:87
struct DataBuffer
{
    uint32_t* data;
    uint32_t count;
};

void hkBitFieldBase_hkBitFieldStorage_hkLocalArray_unsigned_int_assignAll_0(DataBuffer* buffer)
{
    const int32_t count = static_cast<int32_t>(buffer->count);
    uint32_t* data = buffer->data;
    for (int32_t i = count - 1; i >= 0; --i)
        *data++ = 0;
}

// @f4 0x141873070  Havok/common/base/container/localarray/hklocalbuffer.h:69
namespace ns_hkLocalBuffer_short_ctor {
extern void* (__stdcall *imp_TlsGetValue)(unsigned long idx);   // TlsGetValue import slot
extern unsigned long hkMemoryRouter_s_memoryRouter;                          // hkMemoryRouter TLS index

class hkLifoAllocator
{
protected:
    void* allocateFromNewSlab(int size) throw();

public:
    char pad00[0x10];
    int m_slabSize;             // 0x10
    char* m_cur;                // 0x18
    char* m_end;                // 0x20

    void* fastBlockAlloc(int numBytes) throw()
    {
        numBytes = (numBytes + 0x7f) & ~0x7f;
        char* p = m_cur;
        char* next = p + numBytes;
        if (numBytes <= m_slabSize && next <= m_end)
        {
            m_cur = next;
            return p;
        }
        return allocateFromNewSlab(numBytes);
    }
};

inline hkLifoAllocator& getLifoAllocator()
{
    return *(hkLifoAllocator*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
}


template <class T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    hkLocalBuffer(int capacity, const char* what);
};

// src: PC_PDB_2019 0x141873070
template <class T>
hkLocalBuffer<T>::hkLocalBuffer(int capacity, const char* what)
{
    int bytes = capacity * (int)sizeof(T);
    this->m_data = (T*)getLifoAllocator().fastBlockAlloc(bytes);
    this->m_size = capacity;
}

template hkLocalBuffer<short>::hkLocalBuffer(int, const char*);
}   // namespace ns_hkLocalBuffer_short_ctor

// @f4 0x1418730e0  Havok/common/base/container/localarray/hklocalbuffer.h:76
namespace ns_hkLocalBuffer_short_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter::s_memoryRouter (the TLS slot)

void hkLifoAllocator_slowBlockFree(void* allocator, void* p, int numBytes);  // hkLifoAllocator::slowBlockFree


struct Element {
    char bytes[0x2];
};

struct Buffer {
    Element* m_p;  // 00
    int m_size;       // 08
};

// src: PC_PDB_2019 0x1418730e0 (hkLocalBuffer<short>::~hkLocalBuffer<short>)
// Frees the buffer's stack (LIFO) allocation: pops it when it is the top block, otherwise the slow path.
void hkLocalBuffer_short_dtor(Buffer* buffer)
{
    void* p = buffer->m_p;
    int numBytes = (buffer->m_size * (int)sizeof(Element) + 127) & ~127;
    ((hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter))->fastBlockFree(p, numBytes);
}
}   // namespace ns_hkLocalBuffer_short_dtor

// @f4 0x141873190  Havok/common/base/container/bitfield/hkBitField.inl:96
namespace ns_hkBitFieldBase_hkBitFieldStorage_hkLocalArray_unsigned_int_assignRange {
typedef uint32_t hkUint32;


template<typename T, typename Allocator>
class hkArray
{
public:
    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};


namespace hkString
{
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void memSet4(void* dst, const int value, int numWords)
    {
        hkUint32* dst32 = reinterpret_cast<hkUint32*>(dst);
        for (int i = numWords - 1; i >= 0; --i)
            *(dst32++) = value;
    }
}


template<typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    T* m_localMemory;
};

template<typename STORAGE>
class hkBitFieldBase
{
public:
    void assignRange(int startBit, int numBits, int bitVal);

    STORAGE m_storage;
};

// Sets bits [startBit, startBit + numBits) to bitVal (0 or 1).
// src: PC_PDB_2019 0x141873190
template<typename STORAGE>
void hkBitFieldBase<STORAGE>::assignRange(int startBit, int numBits, int bitVal)
{
    const int endBit = startBit + numBits;
    const int startWord = startBit >> 5;
    const int endWord = endBit >> 5;
    const hkUint32 startMask = 0xffffffff << (startBit & 31);
    const hkUint32 endMask = ~(0xffffffff << (endBit & 31));
    const hkUint32 fillValue = hkUint32(-bitVal);
    hkUint32* words = m_storage.m_words.m_data;

    if (startWord != endWord)
    {
        words[startWord] = (words[startWord] & ~startMask) | (fillValue & startMask);
        if (endMask)
            words[endWord] = (words[endWord] & ~endMask) | (fillValue & endMask);
        hkString::memSet4(&words[startWord + 1], fillValue, endWord - startWord - 1);
    }
    else
    {
        const hkUint32 mask = startMask & endMask;
        if (mask)
            words[startWord] = (words[startWord] & ~mask) | (fillValue & mask);
    }
}

template void hkBitFieldBase<hkBitFieldStorage<hkLocalArray<hkUint32> > >::assignRange(int startBit, int numBits, int bitVal);
}   // namespace ns_hkBitFieldBase_hkBitFieldStorage_hkLocalArray_unsigned_int_assignRange
