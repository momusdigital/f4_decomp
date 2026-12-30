// Functions of Havok/behavior/behavior/generator/hkbGeneratorPartitionInfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "types/hkLocalFrame.h"

// @f4 0x141872920  Havok/behavior/behavior/generator/hkbGeneratorPartitionInfo.cpp:118
namespace ns_hkbGeneratorPartitionInfo_mergePartitionInfos {
class hkaSkeleton;

class hkbPartitionBitField
{
public:
    hkArray<hkUint32> m_words;
    int m_numBits;

    hkbPartitionBitField(hkUint32* words, int numBits)
        : m_words(words, (numBits + 31) >> 5, (numBits + 31) >> 5)
        , m_numBits(numBits)
    {
    }

    static inline hkUint32 bitwiseOr(hkUint32 a, hkUint32 b)
    {
        return a | b;
    }

    inline void combine(const hkbPartitionBitField& other, hkUint32 (*op)(hkUint32, hkUint32))
    {
        int i = other.m_words.getSize();
        while (i)
        {
            --i;
            m_words[i] = op(m_words[i], other.m_words[i]);
        }
    }

    inline void orWith(const hkbPartitionBitField& other)
    {
        combine(other, &bitwiseOr);
    }

    static __forceinline int countOnes(const hkUint32* bits, int numBits)
    {
        hkUint32 mask = (2u << ((numBits - 1) & 31)) - 1;
        int count = 0;
        for (int i = ((numBits + 31) >> 5) - 1; i >= 0; --i)
        {
            count += hkMath::countBitsSet(bits[i] & mask);
            mask = 0xFFFFFFFF;
        }
        return count;
    }
};

class hkbGeneratorPartitionInfo
{
public:
    void initWithAllPartitions(const hkaSkeleton& skeleton);
    void mergePartitionInfos(const hkaSkeleton& skeleton, const hkbGeneratorPartitionInfo& info);

    hkUint32 m_boneMask[8];
    hkUint32 m_partitionMask[1];
    hkInt16 m_numBones;
    hkInt16 m_numMaxPartitions;
};

// src: PC_PDB_2019 0x141872920
void hkbGeneratorPartitionInfo::mergePartitionInfos(const hkaSkeleton& skeleton, const hkbGeneratorPartitionInfo& info)
{
    // Q14: construct the bitfield view of m_partitionMask before the branch so its address is formed in the entry block
    hkbPartitionBitField partitionMask(m_partitionMask, 32);
    if ((info.m_numMaxPartitions > 0 && m_numMaxPartitions <= 0) ||
        (m_numMaxPartitions > 0 && info.m_numMaxPartitions <= 0))
    {
        initWithAllPartitions(skeleton);
    }
    else
    {
        hkbPartitionBitField otherPartitionMask(const_cast<hkUint32*>(info.m_partitionMask), 32);
        partitionMask.orWith(otherPartitionMask);

        hkbPartitionBitField boneMask(m_boneMask, 256);
        hkbPartitionBitField otherBoneMask(const_cast<hkUint32*>(info.m_boneMask), 256);
        boneMask.orWith(otherBoneMask);

        m_numBones = (hkInt16)hkbPartitionBitField::countOnes(m_boneMask, 256);
    }
}
}   // namespace ns_hkbGeneratorPartitionInfo_mergePartitionInfos

// @f4 0x141872b60  Havok/behavior/behavior/generator/hkbGeneratorPartitionInfo.cpp:185
namespace ns_hkbGeneratorPartitionInfo_truncateBoneMaskToNumBones {
// src: PC_PDB_2019 0x141872b60

class hkbGeneratorPartitionInfo
{
private:
    void truncateBoneMaskToNumBones(int numBones);
public:
    unsigned int m_boneMask[8];
    unsigned int m_partitionMask[1];
    short m_numBones;
    short m_numMaxPartitions;
};

// src: Havok 2014.1.0 SDK (Common/Base/Container/LocalArray/hkLocalArray.h)
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity)
        : m_initialCapacity(capacity)
    {
        this->m_data = (capacity ? hkAllocateStack<T>(capacity) : 0);
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline hkBool wasReallocated() const
    {
        return m_localMemory != this->m_data;
    }

    __forceinline ~hkLocalArray()
    {
        if (wasReallocated() != true)
        {
            hkArray<T>::clear();
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

// src: Havok 2014.1.0 SDK (Common/Base/Container/BitField/hkBitField.h)
template <class Storage>
struct hkBitFieldStorage
{
    __forceinline hkBitFieldStorage(int startBit, int numBits)
        : m_words((numBits + 31) >> 5)
        , m_numBits(numBits)
    {
        m_words.setSize((numBits + 31) >> 5);
    }

    __forceinline hkBitFieldStorage(hkUint32* ptr, int startBit, int numBits)
        : m_words(ptr, (numBits + 31) >> 5, (numBits + 31) >> 5)
        , m_numBits(numBits)
    {
    }

    __forceinline int getOffset() const { return 0; }

    Storage m_words;
    int m_numBits;
};

// src: Havok 2014.1.0 SDK (Common/Base/Container/BitField/hkBitField.h)
struct hkBitFieldValue
{
    enum Uninitialized
    {
        UNINITIALIZED
    };
};

// src: Havok 2014.1.0 SDK (Common/Base/Container/BitField/hkBitField.h, hkBitField.inl)
template <class Storage>
class hkBitFieldBase
{
public:
    __forceinline hkBitFieldBase(int numBits, hkBitFieldValue::Uninitialized)
        : m_storage(0, numBits)
    {
    }

    __forceinline hkBitFieldBase(hkUint32* ptr, int startBit, int numBits)
        : m_storage(ptr, startBit, numBits)
    {
    }

    inline ~hkBitFieldBase() {}

    template <class S>
    __forceinline void andWith(const hkBitFieldBase<S>& other);

    __forceinline void assignRange(int startBit, int numBits, int bitVal)
    {
        const int endBit = startBit + numBits;
        const int sWord = (startBit >> 5) - m_storage.getOffset();
        const int eWord = (endBit >> 5) - m_storage.getOffset();
        const int sMask = (-1 << (startBit & 31));
        const int eMask = ~(-1 << (endBit & 31));
        const hkUint32 c = (hkUint32)-bitVal;

        hkUint32* __restrict words = m_storage.m_words.begin();
        if (sWord != eWord)
        {
            words[sWord] = (words[sWord] & (~sMask)) | (c & sMask);
            if (eMask)
            {
                words[eWord] = (words[eWord] & (~eMask)) | (c & eMask);
            }

            hkString::memSet4(&words[sWord + 1], -bitVal, eWord - sWord - 1);
        }
        else
        {
            const int mask = sMask & eMask;
            if (mask)
            {
                words[sWord] = (words[sWord] & (~mask)) | (c & mask);
            }
        }
    }

    __forceinline int getNumWords() const { return m_storage.getOffset() + m_storage.m_words.getSize(); }
    __forceinline const hkUint32* getWords() const { return m_storage.m_words.begin(); }
    __forceinline hkUint32* accessWords() { return m_storage.m_words.begin(); }
    __forceinline int getOffset() const { return m_storage.getOffset(); }

    Storage m_storage;
};

namespace hkBitFieldImpl
{
    // src: Havok 2014.1.0 SDK (Common/Base/Container/BitField/hkBitField.inl)
    static __forceinline hkUint32 __cdecl op_and(hkUint32 a, hkUint32 b) { return a & b; }

    // src: Havok 2014.1.0 SDK (Common/Base/Container/BitField/hkBitField.inl)
    template <class T, class U, class Op>
    static __forceinline void __cdecl inplaceBitwiseOp(hkBitFieldBase<U>& ret, const hkBitFieldBase<T>& a, Op op)
    {
        const int deltaOffset = a.getOffset() - ret.getOffset();

        hkUint32* __restrict wThis = &ret.accessWords()[deltaOffset];
        const hkUint32* __restrict wOther = a.getWords();

        int len = a.getNumWords() - a.getOffset();
        while (len--)
        {
            wThis[len] = op(wThis[len], wOther[len]);
        }
    }
}

// src: Havok 2014.1.0 SDK (Common/Base/Container/BitField/hkBitField.inl)
template <class Storage>
template <class S>
__forceinline void hkBitFieldBase<Storage>::andWith(const hkBitFieldBase<S>& other)
{
    hkBitFieldImpl::inplaceBitwiseOp(*this, other, hkBitFieldImpl::op_and);
}

void hkbGeneratorPartitionInfo::truncateBoneMaskToNumBones(int numBones)
{
    hkBitFieldBase<hkBitFieldStorage<hkLocalArray<hkUint32> > > mask(256, hkBitFieldValue::UNINITIALIZED);
    mask.assignRange(0, numBones, 1);
    hkBitFieldBase<hkBitFieldStorage<hkArray<hkUint32> > > boneMask(m_boneMask, 0, 256);
    boneMask.andWith(mask);
}
}   // namespace ns_hkbGeneratorPartitionInfo_truncateBoneMaskToNumBones

// @f4 0x141872c90  Havok/behavior/behavior/generator/hkbGeneratorPartitionInfo.cpp:196
namespace ns_hkbGeneratorPartitionInfo_truncatePartitionMaskToNumBones {
class hkaSkeleton;

class hkbGeneratorPartitionInfo
{
private:
    void truncatePartitionMaskToNumBones(const hkaSkeleton& skeleton, int numBones);
public:
    unsigned int m_boneMask[8];
    unsigned int m_partitionMask[1];
    short m_numBones;
    short m_numMaxPartitions;
};

class hkaBone
{
public:
    hkStringPtr m_name;
    hkBool m_lockTranslation;
};

class hkaSkeleton : public hkReferencedObject
{
public:
    struct LocalFrameOnBone
    {
        hkRefPtr<hkLocalFrame> m_localFrame;
        short m_boneIndex;
    };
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

// src: Havok 2014.1.0 SDK (Common/Base/Container/LocalArray/hkLocalArray.h)
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity)
        : m_initialCapacity(capacity)
    {
        this->m_data = (capacity ? hkAllocateStack<T>(capacity) : 0);
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline hkBool wasReallocated() const
    {
        return m_localMemory != this->m_data;
    }

    __forceinline ~hkLocalArray()
    {
        if (wasReallocated() != true)
        {
            hkArray<T>::clear();
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

// src: Havok 2014.1.0 SDK (Common/Base/Container/BitField/hkBitField.h)
template <class Storage>
struct hkBitFieldStorage
{
    __forceinline hkBitFieldStorage(int startBit, int numBits)
        : m_words((numBits + 31) >> 5)
        , m_numBits(numBits)
    {
        m_words.setSize((numBits + 31) >> 5);
    }

    __forceinline hkBitFieldStorage(hkUint32* ptr, int startBit, int numBits)
        : m_words(ptr, (numBits + 31) >> 5, (numBits + 31) >> 5)
        , m_numBits(numBits)
    {
    }

    __forceinline int getOffset() const { return 0; }

    Storage m_words;
    int m_numBits;
};

// src: Havok 2014.1.0 SDK (Common/Base/Container/BitField/hkBitField.h)
struct hkBitFieldValue
{
    enum Uninitialized
    {
        UNINITIALIZED
    };
};

// src: Havok 2014.1.0 SDK (Common/Base/Container/BitField/hkBitField.h, hkBitField.inl)
template <class Storage>
class hkBitFieldBase
{
public:
    __forceinline hkBitFieldBase(int numBits, hkBitFieldValue::Uninitialized)
        : m_storage(0, numBits)
    {
    }

    __forceinline hkBitFieldBase(hkUint32* ptr, int startBit, int numBits)
        : m_storage(ptr, startBit, numBits)
    {
    }

    inline ~hkBitFieldBase() {}

    __forceinline int get(int index) const
    {
        const int wordIdx = (index >> 5) - m_storage.getOffset();
        return ((m_storage.m_words[wordIdx] >> (index & 31)) & 1);
    }

    template <class S>
    __forceinline void andWith(const hkBitFieldBase<S>& other);

    template <int bitVal>
    __forceinline void assignAll()
    {
        hkString::memSet4(m_storage.m_words.begin(), -bitVal, m_storage.m_words.getSize());
    }

    __forceinline void assignRange(int startBit, int numBits, int bitVal)
    {
        const int endBit = startBit + numBits;
        const int sWord = (startBit >> 5) - m_storage.getOffset();
        const int eWord = (endBit >> 5) - m_storage.getOffset();
        const int sMask = (-1 << (startBit & 31));
        const int eMask = ~(-1 << (endBit & 31));
        const hkUint32 c = (hkUint32)-bitVal;

        hkUint32* __restrict words = m_storage.m_words.begin();
        if (sWord != eWord)
        {
            words[sWord] = (words[sWord] & (~sMask)) | (c & sMask);
            if (eMask)
            {
                words[eWord] = (words[eWord] & (~eMask)) | (c & eMask);
            }

            hkString::memSet4(&words[sWord + 1], -bitVal, eWord - sWord - 1);
        }
        else
        {
            const int mask = sMask & eMask;
            if (mask)
            {
                words[sWord] = (words[sWord] & (~mask)) | (c & mask);
            }
        }
    }

    __forceinline int getNumWords() const { return m_storage.getOffset() + m_storage.m_words.getSize(); }
    __forceinline const hkUint32* getWords() const { return m_storage.m_words.begin(); }
    __forceinline hkUint32* accessWords() { return m_storage.m_words.begin(); }
    __forceinline int getOffset() const { return m_storage.getOffset(); }

    Storage m_storage;
};

namespace hkBitFieldImpl
{
    // src: Havok 2014.1.0 SDK (Common/Base/Container/BitField/hkBitField.inl)
    static __forceinline hkUint32 __cdecl op_and(hkUint32 a, hkUint32 b) { return a & b; }

    // src: Havok 2014.1.0 SDK (Common/Base/Container/BitField/hkBitField.inl)
    template <class T, class U, class Op>
    static __forceinline void __cdecl inplaceBitwiseOp(hkBitFieldBase<U>& ret, const hkBitFieldBase<T>& a, Op op)
    {
        const int deltaOffset = a.getOffset() - ret.getOffset();

        hkUint32* __restrict wThis = &ret.accessWords()[deltaOffset];
        const hkUint32* __restrict wOther = a.getWords();

        int len = a.getNumWords() - a.getOffset();
        while (len--)
        {
            wThis[len] = op(wThis[len], wOther[len]);
        }
    }
}

// src: Havok 2014.1.0 SDK (Common/Base/Container/BitField/hkBitField.inl)
template <class Storage>
template <class S>
__forceinline void hkBitFieldBase<Storage>::andWith(const hkBitFieldBase<S>& other)
{
    hkBitFieldImpl::inplaceBitwiseOp(*this, other, hkBitFieldImpl::op_and);
}

void hkbGeneratorPartitionInfo::truncatePartitionMaskToNumBones(const hkaSkeleton& skeleton, int numBones)
{
    hkBitFieldBase<hkBitFieldStorage<hkArray<hkUint32> > > partitionMask(m_partitionMask, 0, 32);
    int numPartitionsToKeep = 0;
    const int lastBone = numBones - 1;
    for (int i = 0; i < m_numMaxPartitions; i++)
    {
        if (partitionMask.get(i))
        {
            const hkaSkeleton::Partition& partition = skeleton.m_partitions[i];
            const hkInt16 lastBoneInPartition = partition.m_numBones + partition.m_startBoneIndex - 1;
            if (lastBone <= lastBoneInPartition)
            {
                numPartitionsToKeep = i + 1;
                break;
            }
        }
    }

    hkBitFieldBase<hkBitFieldStorage<hkLocalArray<hkUint32> > > mask(32, hkBitFieldValue::UNINITIALIZED);
    mask.assignAll<0>();
    mask.assignRange(0, numPartitionsToKeep, 1);
    partitionMask.andWith(mask);
}
}   // namespace ns_hkbGeneratorPartitionInfo_truncatePartitionMaskToNumBones

// @f4 0x141872f90  Havok/common/base/container/bitfield/hkBitField.inl:23
namespace ns_hkBitFieldBase_hkBitFieldStorage_hkLocalArray_unsigned_int_ctor_Uninitialized {
struct hkBitFieldValue
{
    enum Initialized
    {
        ZERO = 0,
        ONE = 1
    };
    enum Uninitialized
    {
        UNINITIALIZED
    };
};

template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = (capacity ? hkAllocateStack<T>(capacity) : 0);
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    T* m_localMemory;
    int m_initialCapacity;
};

template <class Array>
struct hkBitFieldStorage
{
    __forceinline hkBitFieldStorage(int startBit, int numBits) : m_words((numBits + 31) >> 5), m_numBits(numBits)
    {
        m_words.setSize((numBits + 31) >> 5);
    }

    Array m_words;
    int m_numBits;
};

template <class Storage>
class hkBitFieldBase
{
public:
    hkBitFieldBase(int numBits, hkBitFieldValue::Uninitialized);

    Storage m_storage;
};

typedef hkBitFieldBase<hkBitFieldStorage<hkLocalArray<unsigned int> > > hkLocalBitField;

// Makes a bit field of numBits bits on the stack allocator; the words are left uninitialized.
// src: PC_PDB_2019 0x141872f90
template <>
hkLocalBitField::hkBitFieldBase(int numBits, hkBitFieldValue::Uninitialized)
    : m_storage(0, numBits)
{
}
}   // namespace ns_hkBitFieldBase_hkBitFieldStorage_hkLocalArray_unsigned_int_ctor_Uninitialized
