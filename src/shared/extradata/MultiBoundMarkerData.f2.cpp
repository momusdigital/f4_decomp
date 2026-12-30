// Functions of shared/extradata/MultiBoundMarkerData in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1400dee20  shared/extradata/MultiBoundMarkerData.cpp:91
struct MultiBoundMarkerData
{
    float HalfExtents_x;
    float HalfExtents_y;
    float HalfExtents_z;
};

extern "C" bool MultiBoundMarkerData_Compare(MultiBoundMarkerData* self, MultiBoundMarkerData* apCompare)
{
    if (apCompare != nullptr &&
        self->HalfExtents_x == apCompare->HalfExtents_x &&
        self->HalfExtents_y == apCompare->HalfExtents_y &&
        self->HalfExtents_z == apCompare->HalfExtents_z)
    {
        return false;
    }

    return true;
}

// @f4 0x1400dee70  shared/extradata/MultiBoundMarkerData.cpp:112
// The "not set" sentinel component, 100.0f.
// src: reasoned name
extern "C" const float MultiBoundMarkerData_DefHalfExtents;
extern "C" const float MultiBoundMarkerData_DefHalfExtents_y;
extern "C" const float MultiBoundMarkerData_DefHalfExtents_z;

// Tells whether the vector still holds the sentinel value.
// src: reasoned name
bool Vector_IsUnset(const float* value)
{
    return value[0] == MultiBoundMarkerData_DefHalfExtents &&
           value[1] == MultiBoundMarkerData_DefHalfExtents_y &&
           value[2] == MultiBoundMarkerData_DefHalfExtents_z;
}
