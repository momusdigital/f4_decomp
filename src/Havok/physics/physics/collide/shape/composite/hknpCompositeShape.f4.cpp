// Functions of Havok/physics/physics/collide/shape/composite/hknpCompositeShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <new>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkRefCountedProperties.h"

// @f4 0x1414e2da0  Havok/physics/physics/collide/shape/composite/hknpCompositeShape.cpp:31
namespace ns_hknpCompositeShape_buildEdgeWeldingMap {
class hknpShape : public hkReferencedObject
{
protected:
    __declspec(align(16)) hkUint16 usUnknown10;
    hkUint8 shapeKeyBitCount;
    hkUint8 ucUnknown13;
    hkReal fUnknown14;
    hkUint64 uiUnknown18;
    hkRefCountedProperties* pUnknown20;
};

namespace hknpSparseCompactMapUtil
{
    struct Entry
    {
        hkUint32 key;
        hkUint32 value;
    };
}

template <class T>
struct hknpSparseCompactMap
{
    hkUint32 uiUnknown00;
    hkUint32 uiUnknown04;
    hkArray<hkUint16> unknownArray08;
    hkArray<T> unknownArray18;

    void buildMap(int, int, int, hknpSparseCompactMapUtil::Entry*, int);
};

class hknpCompositeShape : public hknpShape
{
    hknpSparseCompactMap<hkUint16> m_edgeWeldingMap;
public:
    struct EdgeWeld
    {
        hkUint32 m_shapeKey;
        hkUint8 m_edges;
    };

    void buildEdgeWeldingMap(const EdgeWeld* entries, int numEntries);
};

// src: PC_PDB_2019 0x1414e2da0
void hknpCompositeShape::buildEdgeWeldingMap(const EdgeWeld* entries, int numEntries)
{
    if (numEntries == 0)
        return;

    hkArray<hknpSparseCompactMapUtil::Entry> remapedEntries;
    remapedEntries.reserve(numEntries);
    for (int i = 0; i < numEntries; ++i)
    {
        hknpSparseCompactMapUtil::Entry& entry = remapedEntries.expandOne();
        entry.key = entries[i].m_shapeKey >> (sizeof(entries[i].m_shapeKey) * 8 - shapeKeyBitCount);
        entry.value = entries[i].m_edges;
    }

    int secondaryKeyBits = hkMath::max2(shapeKeyBitCount - 5, 2);
    m_edgeWeldingMap.buildMap(shapeKeyBitCount, secondaryKeyBits, 4, remapedEntries.begin(), numEntries);
}
}   // namespace ns_hknpCompositeShape_buildEdgeWeldingMap

// @f4 0x1414e34a0  Havok/physics/physics/collide/shape/composite/hknpSparseCompactMap.inl:25
namespace ns_hknpSparseCompactMap_unsigned_short_buildMap {
namespace hknpSparseCompactMapUtil
{
    struct Entry
    {
        unsigned int m_key;
        unsigned int m_value;
    };
}

extern "C" void hknpSparseCompactMapUtil_sort(hknpSparseCompactMapUtil::Entry* entries, int numEntries);

template <typename T>
class hknpSparseCompactMap
{
public:
    void buildMap(int keyBits, int primaryKeyBits, int valueBits,
                  hknpSparseCompactMapUtil::Entry* entries, int numEntries);

private:
    unsigned int m_secondaryKeyMask;
    unsigned int m_sencondaryKeyBits;
    hkArray<T, hkContainerHeapAllocator> m_primaryKeyToIndex;
    hkArray<T, hkContainerHeapAllocator> m_valueAndSecondaryKeys;
};

// src: PC_PDB_2019 0x1414e34a0
template <>
void hknpSparseCompactMap<unsigned short>::buildMap(
    int keyBits, int primaryKeyBits, int valueBits,
    hknpSparseCompactMapUtil::Entry* entries, int numEntries)
{
    const int secondaryKeyBits = keyBits - primaryKeyBits;
    const size_t storageBits = 8 * sizeof(unsigned short);
    if (secondaryKeyBits + valueBits > static_cast<int>(storageBits))
    {
        hkStringBuf errorMsg;
        errorMsg.printf("SparseCompactMap cannot hold all the bits required, keyBits(%i)-primaryKeyBits(%i)+valueBits(%i) must be less than %i",
                        keyBits, primaryKeyBits, valueBits, storageBits);
        char assertBuf[512];  // Backing buffer for the error stream.
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << errorMsg.cString();
        if (hkError::messageError(0xaf0ee222, assertBuf,
                                  "E:\\Projects\\Institute\\Havok\\Source\\Physics/Physics/Collide/Shape/Composite/hknpSparseCompactMap.inl",
                                  30))
        {
            __debugbreak();
        }
    }

    m_sencondaryKeyBits = secondaryKeyBits;
    m_secondaryKeyMask = (1u << secondaryKeyBits) - 1;
    const unsigned int numPrimaryKeys = 1u << primaryKeyBits;

    m_primaryKeyToIndex.clear();
    m_primaryKeyToIndex.reserve(numPrimaryKeys + 1);
    m_valueAndSecondaryKeys.clear();
    m_valueAndSecondaryKeys.reserve(numEntries);

    hknpSparseCompactMapUtil_sort(entries, numEntries);

    unsigned short index = 0;
    m_primaryKeyToIndex.pushBackUnchecked(index);
    for (unsigned int primaryKey = 0; primaryKey < numPrimaryKeys; primaryKey++)
    {
        if (index < numEntries)
        {
            do  // Q14: Keep the loop bounds check at the back edge.
            {
                if ((entries[index].m_key >> m_sencondaryKeyBits) > primaryKey)
                    break;
                const unsigned short secondaryKey = static_cast<unsigned short>(entries[index].m_key);
                const unsigned short value = static_cast<unsigned short>(entries[index].m_value);
                m_valueAndSecondaryKeys.pushBackUnchecked(static_cast<unsigned short>(
                    (static_cast<unsigned int>(value) << m_sencondaryKeyBits) | (secondaryKey & m_secondaryKeyMask)));
                ++index;
            } while (index < numEntries);
            m_primaryKeyToIndex.pushBackUnchecked(index);
        }
        else  // Q14: Keep the exhausted-entry append on a separate path.
        {
            m_primaryKeyToIndex.pushBackUnchecked(index);
        }
    }
}
}   // namespace ns_hknpSparseCompactMap_unsigned_short_buildMap
