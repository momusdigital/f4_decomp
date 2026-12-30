// Functions of game/ai/combat/CombatMathUtilities in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <limits.h>
#include <type_traits>
#include <xmmintrin.h>

// @f4 0x1409982d0  game/ai/combat/CombatMathUtilities.cpp:2094
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3_SPECIAL_MEMBERS

extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_Box_2;

// src: PC_PDB_2019 0x1409982d0
template <class Storage>
class CombatFlagsT
{
public:
    typedef typename std::make_unsigned<Storage>::type Mask;

    bool Test(unsigned int index) const
    {
        Storage bits;
        memcpy(&bits, this, sizeof(bits));
        return ((static_cast<unsigned int>(bits) >> index) & 1) != 0;
    }

    CombatFlagsT() : firstBit(0), secondBit(0), remainingBits(0) {}

    void SetSecondBit(bool enabled)
    {
        secondBit = enabled;
    }

    // src: reasoned from the packed second flag and the surrounding mask bits
    Mask firstBit : 1;
    Mask secondBit : 1;
    Mask remainingBits : sizeof(Storage) * CHAR_BIT - 2;
};

namespace CombatMathUtilities
{
// src: reasoned from the condition for combining two sweep displacements
enum { kCombineSweepBit = 1 };

// src: PC_PDB_2019 0x1409982d0
class Shape
{
public:
    explicit Shape(unsigned char type) : usID(0), ucType(type), Flags() {}

    unsigned short usID;
    unsigned char ucType;
    CombatFlagsT<char> Flags;
};

// src: reasoned from the aligned basis and two three-component bounds
class Box : public Shape
{
public:
    // Q14: Copy the bound coordinates individually.
    Box(const Box& box)
        : Shape(box),
          axisX(box.axisX), axisY(box.axisY), axisZ(box.axisZ),
          minimum(box.minimum.x, box.minimum.y, box.minimum.z),
          maximum(box.maximum.x, box.maximum.y, box.maximum.z)
    {}

    __m128 axisX;
    __m128 axisY;
    __m128 axisZ;
    NiPoint3 minimum;
    NiPoint3 maximum;
};

// src: reasoned from the embedded shape and sweep displacement
template <class BaseShape>
class SweptShape : public Shape
{
public:
    // Q14: Copy the sweep displacement by component.
    SweptShape(const BaseShape& shape, const NiPoint3& offset)
        : Shape(CombatMathUtilities_ShapeT_uiShapeType_Box_2), shape(shape), displacement(offset.x, offset.y, offset.z)
    {}

    BaseShape shape;
    NiPoint3 displacement;
};

// src: reasoned from the component-wise relative displacement
inline NiPoint3 operator-(const NiPoint3& first, const NiPoint3& second)
{
    return NiPoint3(first.x - second.x, first.y - second.y, first.z - second.z);
}

// src: PC_PDB_2019 0x1408f0b90
template <class FirstShape, class SecondShape>
float CalculateDistance(const FirstShape& first, const SecondShape& second);

// src: PC_PDB_2019 0x1409982d0
template <class FirstShape, class SecondShape>
struct CalculateDistanceDispatcher
{
    static float CalculateDistance(const Shape& arShape1, const Shape& arShape2);
};

// src: PC_PDB_2019 0x1409982d0
template <>
float CalculateDistanceDispatcher<SweptShape<Box>, SweptShape<SweptShape<Box> > >::CalculateDistance(
    const Shape& arShape1, const Shape& arShape2)
{
    const SweptShape<Box>& first = static_cast<const SweptShape<Box>&>(arShape1);
    const SweptShape<SweptShape<Box> >& second = static_cast<const SweptShape<SweptShape<Box> >&>(arShape2);
    if (first.Flags.Test(kCombineSweepBit) && second.Flags.Test(kCombineSweepBit)) {
        SweptShape<Box> relativeSweep(first.shape, first.displacement - second.displacement);
        relativeSweep.Flags.SetSecondBit(false);
        return CalculateDistanceDispatcher<SweptShape<Box>, SweptShape<Box> >::CalculateDistance(
            relativeSweep, second.shape);
    }

    return CombatMathUtilities::CalculateDistance(first, second);
}
}
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
