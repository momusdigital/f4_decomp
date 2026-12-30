// Functions of Havok/cloth/cloth/transformset/hclTransformSet in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141e19a50  Havok/cloth/cloth/transformset/hclTransformSet.cpp:29
namespace ns_hclTransformSet_updateInverseTransposesOrthonormal {
// Base of the Havok memory-allocator hierarchy; only its address is used here.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};


// Memory services shared by the array types.
struct hkArrayUtil
{
    // Grows the storage of an array to at least newCapacity elements of elemSize bytes.
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int newCapacity, int elemSize);
};

// The heap allocator the transform arrays reserve through.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


// The row an affine matrix ends with: 0, 0, 0, 1.
extern __m128 g_vectorfConstants_32_m128_f32_0;

// A 4x4 matrix: four packed columns.
struct hkMatrix4f
{
    hkVector4f m_col[4];

    void transpose();
};


// Growable array: storage pointer, element count and capacity (low 30 bits) plus flags.
template <typename T>
class hkArray
{
public:
    // Sets the element count, growing the storage if the count does not fit.
    void setSize(int n)
    {
        const int capacity = m_capacityAndFlags & 0x3fffffff;
        if (capacity < n)
        {
            int newCapacity = n;
            const int doubled = capacity * 2;
            if (newCapacity < doubled)
                newCapacity = doubled;
            hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, newCapacity, (int)sizeof(T));
        }
        m_size = n;
    }

    T*      m_data;             // +0
    int     m_size;             // +8
    int     m_capacityAndFlags; // +12
};


// The transforms a cloth deforms, plus their cached inverse transposes.
class hclTransformSet : public hkReferencedObject
{
public:
    hkArray<hkMatrix4f> m_transforms;         // +16
    hkArray<hkMatrix4f> m_inverseTransposes;  // +32

    void updateInverseTransposesOrthonormal();
};

// src: PC_PDB_2019 0x141e19a50
void hclTransformSet::updateInverseTransposesOrthonormal()
{
    const int numTransforms = m_transforms.m_size;
    m_inverseTransposes.setSize(numTransforms);
    for (int i = 0; i < numTransforms; ++i)
    {
        ((hkTransformf*)m_inverseTransposes.m_data)[i].setInverse(((const hkTransformf*)m_transforms.m_data)[i]);
        m_inverseTransposes.m_data[i].transpose();
        m_inverseTransposes.m_data[i].m_col[3].m_quad = g_vectorfConstants_32_m128_f32_0;
    }
}
}   // namespace ns_hclTransformSet_updateInverseTransposesOrthonormal

// @f4 0x141e19b20  Havok/cloth/cloth/transformset/hclTransformSet.cpp:17
namespace __hkMatrix4UtilAlgo
{
    hkResult setInverse(const hkMatrix4f& m, hkMatrix4f& out, const hkSimdFloat32& epsilon);
}

class hclTransformSet : public hkReferencedObject
{
public:
    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_transforms;
    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_inverseTransposes;

    void updateInverseTransposesGeneric();
};

// src: PC_PDB_2019 0x141e19b20
void hclTransformSet::updateInverseTransposesGeneric()
{
    const int numTransforms = m_transforms.getSize();
    m_inverseTransposes.setSize(numTransforms);
    for (int i = 0; i < numTransforms; i++)
    {
        hkSimdFloat32 epsilon;
        epsilon.setFromFloat(1e-6f);
        __hkMatrix4UtilAlgo::setInverse(m_transforms[i], m_inverseTransposes[i], epsilon);
        m_inverseTransposes[i].transpose();
    }
}

// @f4 0x141e19c00  Havok/cloth/cloth/transformset/hclTransformSet.cpp:57
namespace ns_hclTransformSet_updateInverseTransposesOrthonormal_hkBitField {
// src: PC_PDB_2019 0x141e19c00
// void hclTransformSet::updateInverseTransposesOrthonormal(hkBitField& transformsUsed)
// (Havok/Cloth/Cloth/TransformSet/hclTransformSet.cpp): sizes the inverse-transpose array like the transform array and,
// for every used transform, stores the transpose of its (orthonormal) inverse with (0,0,0,1) as the last column.

class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc




// src: Havok (g_vectorfConstants[HK_QUADREAL_0001])
extern const hkVector4f g_vectorfConstants_32_m128_f32_0;


// src: Havok (hkMatrix4f, column major)
class hkMatrix4f
{
public:
    void transpose();
    void setColumn3(const hkVector4f& v) { m_col3 = v; }

    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_col3;
};



// src: Havok (hkBitField)
class hkBitField
{
public:
    int get(int index) const { return (m_words[index >> 5] >> (index & 0x1f)) & 1; }

    hkArray<unsigned int> m_words;   // 00
    int m_numBits;                   // 10
};


// src: PC_PDB_2019 (hclTransformSet)
class hclTransformSet : public hkReferencedObject
{
public:
    void updateInverseTransposesOrthonormal(hkBitField& transformsUsed);

    hkArray<hkMatrix4f> m_transforms;          // 10
    hkArray<hkMatrix4f> m_inverseTransposes;   // 20
};

void hclTransformSet::updateInverseTransposesOrthonormal(hkBitField& transformsUsed)
{
    int numTransforms = m_transforms.getSize();
    m_inverseTransposes.setSize(numTransforms);
    for (int i = 0; i < numTransforms; ++i) {
        if (transformsUsed.get(i)) {
            reinterpret_cast<hkTransformf&>(m_inverseTransposes[i]).setInverse(reinterpret_cast<const hkTransformf&>(m_transforms[i]));
            m_inverseTransposes[i].transpose();
            m_inverseTransposes[i].setColumn3(g_vectorfConstants_32_m128_f32_0);
        }
    }
}
}   // namespace ns_hclTransformSet_updateInverseTransposesOrthonormal_hkBitField

// @f4 0x141e19cf0  Havok/cloth/cloth/transformset/hclTransformSet.cpp:42
namespace ns_hclTransformSet_updateInverseTransposesGeneric_hkBitField {
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

namespace __hkMatrix4UtilAlgo {
hkResult setInverse(const hkMatrix4f& matrix, hkMatrix4f& inverseOut, hkSimdFloat32Parameter epsilon);
}

class hkBitField
{
public:
    bool get(int index) const
    {
        return ((m_words[static_cast<hkLong>(index) >> 5] >> (index & 31)) & 1) != 0;
    }

private:
    hkArray<hkUint32> m_words;
    int m_numBits;
};

class hclTransformSet : public hkReferencedObject
{
public:
    void updateInverseTransposesGeneric(hkBitField& transformsToUpdate);

private:
    hkArray<hkMatrix4f> m_transforms;
    hkArray<hkMatrix4f> m_inverseTransposes;
};

// src: PC_PDB_2019 0x141e19cf0
void hclTransformSet::updateInverseTransposesGeneric(hkBitField& transformsUsed)
{
    const int count = m_transforms.getSize();
    m_inverseTransposes._setSize(hkContainerHeapAllocator_s_alloc, count);
    for (int i = 0; i < count; ++i) {
        if (transformsUsed.get(i)) {
            __hkMatrix4UtilAlgo::setInverse(m_transforms[i], m_inverseTransposes[i], hkSimdFloat32::fromFloat(1e-6f));
            m_inverseTransposes[i].transpose();
        }
    }
}
}   // namespace ns_hclTransformSet_updateInverseTransposesGeneric_hkBitField

// @f4 0x141e19df0  Havok/cloth/cloth/transformset/hclTransformSet.cpp:73
// A four-byte result returned through memory.
struct Result
{
    Result(uint32_t value) : value(value) {}

    uint32_t value;
};

struct Object
{
    Result hclTransformSet_notifyBeginAccess();
};

// Always returns 0.
Result Object::hclTransformSet_notifyBeginAccess()
{
    return Result(0);
}
