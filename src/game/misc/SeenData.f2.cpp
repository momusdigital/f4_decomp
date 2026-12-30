// Functions of game/misc/SeenData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>
#include "types/SeenData.h"

// @f4 0x140d56cd0  game/misc/SeenData.cpp:123
namespace ns_SeenData_UpdateSeenData {
extern unsigned int SeenData_iTotalBitCount;
extern int iNumBitsForFullySeen_uValue_str;
extern float SeenData_fPosSize;
extern float TESObjectCELL_fSeenDataUpdateRadius_uValue_str;

class SeenData {
public:
    virtual ~SeenData();
    unsigned int pSeenBits[8];

    bool IsSeenBitTrue(unsigned int aiPos) {
        unsigned int uiWord = aiPos >> 5;
        unsigned int uiBit = aiPos - (uiWord << 5);
        return (pSeenBits[uiWord] & (1u << uiBit)) != 0;
    }

    bool SetSeenBit(unsigned int aiPos, bool abVal) {
        unsigned int uiWord = aiPos >> 5;
        unsigned int uiBit = aiPos - (uiWord << 5);
        if (abVal)
            pSeenBits[uiWord] |= (1u << uiBit);
        else
            pSeenBits[uiWord] &= ~(1u << uiBit);
        return true;
    }

    static NiPoint3 GetCellPoint(unsigned int auiIndex) {
        NiPoint3 kPoint;
        if (auiIndex < SeenData_iTotalBitCount) {
            kPoint.x = (auiIndex & 0xf) * SeenData_fPosSize;
            kPoint.y = (auiIndex >> 4) * SeenData_fPosSize;
            kPoint.z = 0.0f;
        } else {
            kPoint.x = 3.402823466e+38f;
            kPoint.y = 3.402823466e+38f;
            kPoint.z = 3.402823466e+38f;
        }
        return kPoint;
    }

    bool UpdateSeenData(const NiPoint3& aCoord, const NiPoint3& aSeenStart);
};

// src: PC_PDB_2019 0x140d56cd0
bool SeenData::UpdateSeenData(const NiPoint3& aCoord, const NiPoint3& aSeenStart) {
    int iSeenCount = 0;
    for (unsigned int i = 0; i < SeenData_iTotalBitCount; ++i) {
        if (IsSeenBitTrue(i)) {
            ++iSeenCount;
        } else {
            NiPoint3 kPoint = GetCellPoint(i);
            float fX = kPoint.x + aSeenStart.x - aCoord.x;
            float fY = kPoint.y + aSeenStart.y - aCoord.y;
            float fZ = kPoint.z + aSeenStart.z - aCoord.z;
            if (sqrtf(fY * fY + fX * fX + fZ * fZ) < TESObjectCELL_fSeenDataUpdateRadius_uValue_str) {
                SetSeenBit(i, true);
                ++iSeenCount;
            }
        }
    }
    return iSeenCount >= iNumBitsForFullySeen_uValue_str;
}
}   // namespace ns_SeenData_UpdateSeenData

// @f4 0x140d56e80  game/misc/SeenData.cpp:173
// The side of one seen-data sample in game units. Its real name is not in the published symbols, so it keeps its
// placeholder.
extern float SeenData_fPosSize;

// The largest whole number not above afValue.
inline int Floor(float afValue)
{
    float fWhole = static_cast<float>(static_cast<int>(afValue));
    if (afValue - fWhole >= 0.0f)
        return static_cast<int>(fWhole);
    return static_cast<int>(fWhole - 1.0f);
}


// Snaps a coordinate to the corner of its seen-data sample inside its 4096-unit cell and clears its height.
// src: PC_PDB_2019 0x140d56e80
void SeenData::ShiftCoordToSeenPos(NiPoint3& aCoord)
{
    int iCellX = Floor(aCoord.x);
    int iCellY = Floor(aCoord.y);
    iCellY &= ~0xfff;
    iCellX &= ~0xfff;
    int iLocalY = static_cast<int>(aCoord.y - static_cast<float>(iCellY));
    int iLocalX = static_cast<int>(aCoord.x - static_cast<float>(iCellX));
    int iSampleY = static_cast<int>(static_cast<float>(iLocalY) / SeenData_fPosSize);
    int iSampleX = static_cast<int>(static_cast<float>(iLocalX) / SeenData_fPosSize);
    aCoord.x = static_cast<float>(iSampleX) * SeenData_fPosSize + static_cast<float>(iCellX);
    aCoord.y = static_cast<float>(iSampleY) * SeenData_fPosSize + static_cast<float>(iCellY);
    aCoord.z = 0.0f;
}
