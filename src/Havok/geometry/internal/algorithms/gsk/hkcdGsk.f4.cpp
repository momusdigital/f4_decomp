// Functions of Havok/geometry/internal/algorithms/gsk/hkcdGsk in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hknpCollisionTypes.h"
#include "types/hkcdGsk_Vector4Shape.h"

// @f4 0x14150e680  Havok/geometry/internal/algorithms/gsk/hkcdGsk.cpp:119

class hkFourTransposedPointsf
{
public:
    static void getOriginalVertices(const hkFourTransposedPointsf* points, int numVertices, hkcdVertex* vertices);
};

template <class T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    explicit __forceinline hkLocalArray(int capacity)
        : hkArray<T, hkContainerHeapAllocator>(capacity ? hkAllocateStack<T>(capacity) : 0, 0, capacity),
          m_localMemory(this->begin()), m_localCapacity(capacity)
    {}

    __forceinline ~hkLocalArray()
    {
        hkDeallocateStack(m_localMemory, m_localCapacity);
    }

private:
    T* m_localMemory;
    int m_localCapacity;
};

namespace hkcdGsk
{
    struct RayCastInput;

    struct RayCastOutput
    {
        hkVector4f m_normal;
        hkSimdFloat32 m_fraction;
    };

    bool rayCast(const hkFourTransposedPointsf* points, int numVertices, const RayCastInput& input,
                 RayCastOutput& output);
}


class hkcdGskBase
{
public:
    template <class Shape>
    static bool castRay(const Shape* shape, const hkcdGsk::RayCastInput& input, hkSimdFloat32& fraction,
                        hkVector4f& normal);
};

// src: PC_PDB_2019
bool hkcdGsk::rayCast(const hkFourTransposedPointsf* fours, int numUnTransposed, const RayCastInput& input,
                      RayCastOutput& output)
{
    hkLocalArray<hkcdVertex> vertices((numUnTransposed + 3) & ~3);
    hkFourTransposedPointsf::getOriginalVertices(fours, numUnTransposed, vertices.begin());
    const hkcdGsk_Vector4Shape shape = { vertices.begin(), numUnTransposed };
    return hkcdGskBase::castRay(&shape, input, output.m_fraction, output.m_normal);
}
