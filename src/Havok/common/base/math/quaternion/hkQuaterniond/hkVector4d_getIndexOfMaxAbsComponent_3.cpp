#define hkVector4Comparison_maskToLastIndex hkVector4Comparison_maskToLastIndex_2
#define hkVector4dComparison_maskToComparison_hkcdPlanarGeometry hkVector4dComparison_maskToComparison_hkQuaterniond
extern "C" __declspec(align(16)) const __int64 hkVector4dComparison_maskToComparison_hkQuaterniond[8];
#include "hkPlanarPrelude.h"

// src: PC_PDB_2019 0x141aaf6a0

int getIndexOfMaxAbsComponent3(const hkVector4d& vector)
{
    return vector.getIndexOfMaxAbsComponent<3>();
}
