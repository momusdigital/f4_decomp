// Functions of Havok/physics/constraintsolver/vehiclefriction/hkpVehicleFrictionSolver in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <float.h>

// @f4 0x142012970  Havok/physics/constraintsolver/vehiclefriction/hkpVehicleFrictionSolver.cpp:129
// Friction circle description for one axis (type and field names are guesses; offsets from the loop below).
struct AxisDescription
{
    hkReal fYTable[16];     // 00 y scale per x step
    hkReal fXStep;          // 40 x factor per step
    hkReal fXStart;         // 44 x factor at step 0
};

// src: PC_PDB_2019 0x142012970
void hkCalculateFrictionalEllipsoidScale(const AxisDescription& adesc, hkReal xs, hkReal ys, hkReal& scaleXOut, hkReal& scaleYOut)
{
    hkReal fX = xs * adesc.fXStart;
    hkReal fY = ys * adesc.fYTable[0];
    hkReal fLengthSq = fX * fX + fY * fY;

    hkReal fLastX = 0.0f;
    hkReal fLastY = 0.0f;
    hkReal fLastLengthSq = 0.0f;

    int i = 0;
    while (fLengthSq <= 1.0f && ++i < 16)
    {
        fLastLengthSq = fLengthSq;
        fLastY = fY;
        fY = ys * adesc.fYTable[i];
        fLastX = fX;
        fX *= adesc.fXStep;
        fLengthSq = fY * fY + fX * fX;
    }

    hkReal fOver = hkMath::sqrt(fLengthSq) - 1.0f;
    hkReal fLastOver = hkMath::sqrt(fLastLengthSq) - 1.0f;
    hkReal fRange = fOver - fLastOver;
    if (hkMath::equal(fRange, 0.0f, FLT_EPSILON))
    {
        fRange = FLT_EPSILON;
    }
    hkReal fInvRange = 1.0f / fRange;
    hkReal fWeight = -(fInvRange * fLastOver);
    hkReal fLastWeight = fOver * fInvRange;

    hkReal fScaleX = fLastWeight * fLastX + fWeight * fX;
    hkReal fScaleY = fWeight * fY;
    fScaleY += fLastWeight * fLastY;
    scaleXOut = hkMath::clamp(fScaleX, -1.1f, 1.1f);
    scaleYOut = hkMath::clamp(fScaleY, -1.1f, 1.1f);
}
