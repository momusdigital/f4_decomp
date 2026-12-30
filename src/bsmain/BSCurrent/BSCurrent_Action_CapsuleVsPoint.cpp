#include "f4_common.h"
// Use the local vector constants recorded for this routine.
#define g_XMInfinity DirectX_g_XMInfinity
#define g_XMQNaN DirectX_g_XMQNaN
#define NDEBUG
#include <DirectXMath.h>
#undef NDEBUG
#undef g_XMInfinity
#undef g_XMQNaN

extern "C" {
extern const DirectX::XMVECTORI32 ZeroC = {0, 0, 0, 0};  // ZeroC
extern const DirectX::XMVECTORI32 x1y1z0w0C = {-1, -1, 0, 0};  // x1y1z0w0C
extern const DirectX::XMVECTORI32 x0y0z1w0C = {0, 0, -1, 0};  // x0y0z1w0C
}

namespace BSCurrent
{
class Point
{
public:
    __m128 Position;
};

class Velocities
{
    __m128 Linear;
    __m128 Angular;
};

class Action : public Velocities
{
    __m128 ParamA[1];  // variable-length parameter block; capsule end follows in the action buffer

    bool CapsuleVsPoint(const Point& arPoint, __m128& arResult) const;
};
}

// src: PC_PDB_2019 0x141ca9400
bool BSCurrent::Action::CapsuleVsPoint(const Point& arPoint, __m128& arResult) const
{
    using namespace DirectX;

    const __m128 start = ParamA[0];  // Q14: Keep the start vector in one register.
    const XMVECTOR axis = XMVectorAndInt(XMVectorSubtract(ParamA[1], start), x1y1z0w0C);
    const XMVECTOR pointProjection = XMVector2Dot(arPoint.Position, axis);
    const XMVECTOR startProjection = XMVector2Dot(axis, start);
    const XMVECTOR projection = XMVectorSubtract(pointProjection, startProjection);
    const XMVECTOR axisLengthSquared = XMVector2LengthSq(axis);

    const XMVECTOR fraction = XMVectorSelect(
        XMVectorMultiply(XMVectorReciprocal(axisLengthSquared), projection),
        ZeroC, XMVectorEqual(ZeroC, axisLengthSquared));
    XMVECTOR closest = XMVectorMultiplyAdd(fraction, axis, start);
    closest = XMVectorSelect(closest, start, XMVectorLess(projection, ZeroC));
    closest = XMVectorSelect(closest, ParamA[1], XMVectorLess(axisLengthSquared, projection));

    const XMVECTOR delta = XMVectorSubtract(arPoint.Position, XMVectorAndInt(closest, x1y1z0w0C));
    const XMVECTOR normal = XMVector2Normalize(delta);
    const XMVECTOR inverseRadius = XMVectorReciprocal(start);  // Q14: This placement preserves the reciprocal load order.
    const XMVECTOR reach = XMVectorSplatZ(XMVectorSubtract(start, XMVector2Length(delta)));

    uint32_t comparison;
    const XMVECTOR inside = XMVectorGreaterOrEqualR(&comparison, reach, ZeroC);
    const XMVECTOR strength = XMVectorSelect(ZeroC, XMVectorMultiply(reach, inverseRadius), inside);
    const XMVECTOR result = XMVectorPermute(normal, inside, 0, 1, 2, 6);
    arResult = XMVectorSelect(result, strength, x0y0z1w0C);
    return XMComparisonAllTrue(comparison);
}
