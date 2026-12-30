// Functions of bsmain/BSTableCurve in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "types/BSTableCurve.h"

// @f4 0x141d09570  bsmain/BSTableCurve.cpp:135

// Rounds down to a whole number.
inline float Floor(float afValue)
{
    const float fTruncated = static_cast<float>(static_cast<int>(afValue));
    return afValue - fTruncated < 0.0f ? fTruncated - 1.0f : fTruncated;
}

// src: PC_PDB_2019 0x141d09570
float BSTableCurve::GetSample(float afWeight) const
{
    if (afWeight > 1.0f)
        afWeight = 1.0f;
    else if (afWeight < 0.0f)
        afWeight = 0.0f;
    if (afWeight == 1.0f)
        return pfTableA[uiTableSize - 1];
    const float fPosition = static_cast<float>(uiTableSize - 1) * afWeight;
    const float fFloor = Floor(fPosition);
    const unsigned int uiIndex = static_cast<unsigned int>(fPosition);
    const float fFraction = fPosition - fFloor;
    const float fLow = pfTableA[uiIndex];
    return (pfTableA[uiIndex + 1] - fLow) * fFraction + fLow;
}
