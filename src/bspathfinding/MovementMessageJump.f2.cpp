// Functions of bspathfinding/MovementMessageJump in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <math.h>

// @f4 0x142538c60  bspathfinding/MovementMessageJump.cpp:121
extern float real_3f800000;
extern float fDropDownLedgeMaxXYJumpDistance_uValue_str;

struct Message {
    uint64_t unk00;
    uint32_t unk08;
    uint8_t unk0c;
};

struct Point {
    __m128 coords;
};

struct BSPathingSolution {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t VirtualPathingNodes_ExtendedBuffer_Core_Buffer;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t CurrentPathingNodes_pBuffer;
    uint64_t unk98;
    uint32_t CurrentPathingNodes_iSize;
};

struct PathFollowerStateUpdateData {
    __m128 unk00;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t spRequest;
    BSPathingSolution* spPath;
    uint64_t rMovementState;
    uint64_t pRegisterInterface;
    uint64_t rCurrentPointOnPath;
    float fCurrentParameter;
};

struct __declspec(align(16)) Delta {
    float x;
    float y;
    float z;
    float w;
};

struct PathFollowerActionExecuteData {
    float fNextParameter;
};

bool BSPathingSolution_ComputeLocationFromParameter(BSPathingSolution* path, float parameter, Point& point);
bool BSPathingSolution_FindPointOnPath(BSPathingSolution* path, float parameter, float maxDistance, bool useExact,
                   float& result, Point& point, float extra);

static inline float Floor(float value)
{
    return floorf(value);
}

bool MovementMessageJump_Execute(Message* self, const PathFollowerStateUpdateData& arUpdateData, PathFollowerActionExecuteData& arOutPrepareData)
{
    __m128 one = _mm_load_ss(&real_3f800000);
    bool useFallback = true;

    if (self->unk0c != 0) {
        float nextParameter = Floor(_mm_cvtss_f32(_mm_add_ss(_mm_load_ss(&arUpdateData.fCurrentParameter), one)));
        Point goalLoc;
        if (BSPathingSolution_ComputeLocationFromParameter(arUpdateData.spPath, nextParameter, goalLoc)) {
            float radius = fDropDownLedgeMaxXYJumpDistance_uValue_str;
            Delta delta;
            _mm_store_ps(reinterpret_cast<float*>(&delta), _mm_sub_ps(arUpdateData.unk00, goalLoc.coords));
            if (radius > 0.0f) {
                float dy = delta.y, dx = delta.x;
                float distance = sqrtf(dx * dx + dy * dy);
                if (distance > radius) {
                    const bool found = BSPathingSolution_FindPointOnPath(arUpdateData.spPath, arUpdateData.fCurrentParameter, radius, true,
                                                     arOutPrepareData.fNextParameter, goalLoc, _mm_cvtss_f32(one));
                    useFallback = !found;
                }
            }
        }
    }

    if (useFallback) {
        float fallback = Floor(_mm_cvtss_f32(_mm_add_ss(_mm_load_ss(&arUpdateData.fCurrentParameter), one)));
        (&arOutPrepareData.fNextParameter)[0] = fallback;
    }

    BSPathingSolution* path = arUpdateData.spPath;
    const float current = arOutPrepareData.fNextParameter;
    const float minimum = arUpdateData.fCurrentParameter;
    const float maximum = (float)((&path->CurrentPathingNodes_iSize)[0] - 1);
    if (current > maximum)
        arOutPrepareData.fNextParameter = maximum;
    else if (!(current >= minimum))
        (&arOutPrepareData.fNextParameter)[0] = minimum;

    return true;
}
