// Functions of bspathfinding/MovementError in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray_inst.h"
#include <math.h>
#include <emmintrin.h>
#include "types/MovementErrorFrame.h"

// @f4 0x14256a860  bspathfinding/MovementError.cpp:83
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_MovementErrorTracker_AddFrame {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS


// Layout from PC_PDB_2019 (52 bytes).
struct MovementErrorFrame {
    NiPoint3 predictedLocation;
    NiPoint3 actualLocation;
    NiPoint3 predictedDisplacement;
    NiPoint3 actualDisplacement;
    float frameDelta;
};

class MovementErrorTracker {
public:
    void AddFrame(NiPoint3 const& arPredictedLocation, NiPoint3 const& arActualLocation, float afFrameDelta);

    BSTArray<MovementErrorFrame, BSTArrayHeapAllocator> Frames;
    float fTimeWindow;
    float fTotalTime;
    float fTotalError;
    float fTotalErrorXY;
    float fTotalPredictedDisplacement;
    float fTotalActualDisplacement;
    unsigned short ErrorBufferSize;
    unsigned short ErrorFrameCurrentIndex;
    bool Buffering;

private:
    void AddNewFrameInternal(MovementErrorFrame& arFrame);  // 0x14256acb0
};

// src: PC_PDB_2019 0x14256a860
void MovementErrorTracker::AddFrame(NiPoint3 const& arPredictedLocation, NiPoint3 const& arActualLocation, float afFrameDelta)
{
    const MovementErrorFrame* frames = static_cast<const MovementErrorFrame*>(Frames.data);
    // Q14: The previous sample in the frame buffer is separate from the running totals.
    const NiPoint3* __restrict lastPos = &frames[ErrorFrameCurrentIndex].actualLocation;
    MovementErrorFrame newFrame = {
        arPredictedLocation,
        arActualLocation,
        arPredictedLocation - *lastPos,
        arActualLocation - *lastPos,
        afFrameDelta
    };

    fTotalTime += newFrame.frameDelta;
    fTotalError += (newFrame.predictedLocation - newFrame.actualLocation).Length();
    fTotalErrorXY += (newFrame.predictedLocation - newFrame.actualLocation).XYLength();
    // Q14: Sum the squared components in Y, X, Z order for MSVC 2012.
    fTotalPredictedDisplacement += sqrtf(
        newFrame.predictedDisplacement.y * newFrame.predictedDisplacement.y +
        newFrame.predictedDisplacement.x * newFrame.predictedDisplacement.x +
        newFrame.predictedDisplacement.z * newFrame.predictedDisplacement.z);
    fTotalActualDisplacement += sqrtf(
        newFrame.actualDisplacement.y * newFrame.actualDisplacement.y +
        newFrame.actualDisplacement.x * newFrame.actualDisplacement.x +
        newFrame.actualDisplacement.z * newFrame.actualDisplacement.z);

    AddNewFrameInternal(newFrame);
}
}   // namespace ns_MovementErrorTracker_AddFrame
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14256acb0  bspathfinding/MovementError.cpp:126

class MovementErrorTracker {
public:
    MovementErrorFrame* Frames;
    uint8_t pad[0x10];
    float fTimeWindow;
    float fTotalTime;
    float fTotalError;
    float fTotalErrorXY;
    float fTotalPredictedDisplacement;
    float fTotalActualDisplacement;
    uint16_t ErrorBufferSize;
    uint16_t ErrorFrameCurrentIndex;
    bool Buffering;

private:
    void AddNewFrameInternal(MovementErrorFrame& aNewFrame);
};

uint32_t BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_Add_2(MovementErrorTracker* array, const MovementErrorFrame& frame);

// src: PC_PDB_2019 0x14256acb0
void MovementErrorTracker::AddNewFrameInternal(MovementErrorFrame& aNewFrame)
{
    ++ErrorFrameCurrentIndex;
    if (ErrorFrameCurrentIndex >= ErrorBufferSize) {
        Buffering = true;
        ErrorFrameCurrentIndex = 0;
    }
    if (Buffering)
    {
        MovementErrorFrame& removed = Frames[ErrorFrameCurrentIndex];

        fTotalTime -= removed.fFrameDelta;

        float dx = removed.PredictedLocation.x - removed.ActualLocation.x;
        float dy = removed.PredictedLocation.y - removed.ActualLocation.y;
        float dz = removed.PredictedLocation.z - removed.ActualLocation.z;
        float dist2 = dx * dx;
        dist2 += dy * dy;
        dist2 += dz * dz;
        fTotalError -= sqrtf(dist2);

        float ex = removed.PredictedLocation.x - removed.ActualLocation.x;
        float ey = removed.PredictedLocation.y - removed.ActualLocation.y;
        fTotalErrorXY -= sqrtf(ex * ex + ey * ey);

        float px = removed.PredictedDisplacement.x;
        float py = removed.PredictedDisplacement.y;
        float pz = removed.PredictedDisplacement.z;
        float pred2 = px * px;
        pred2 += py * py;
        pred2 += pz * pz;
        fTotalPredictedDisplacement -= sqrtf(pred2);

        float ay2 = removed.ActualDisplacement.y * removed.ActualDisplacement.y;
        float act2 = removed.ActualDisplacement.x * removed.ActualDisplacement.x;
        act2 += ay2;
        act2 += removed.ActualDisplacement.z * removed.ActualDisplacement.z;
        fTotalActualDisplacement -= sqrtf(act2);

        removed = aNewFrame;
    }
    else
    {
        BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_Add_2(this, aNewFrame);
    }
}

// @f4 0x14256b930  bspathfinding/MovementError.h:180
struct Vec3
{
    float x, y, z;
};

struct Seg
{
    Vec3 a;
    Vec3 b;
};

float MovementErrorFrame_GetErrorAmount(Seg *self)
{
    Vec3 a = self->a;
    Vec3 b = self->b;

    float dx = a.x - b.x;
    float dy = a.y - b.y;
    float dz = a.z - b.z;

    float sum = dy * dy;
    sum += dx * dx;
    sum += dz * dz;
    return sqrtf(sum);
}

// @f4 0x14256b970  bspathfinding/MovementError.h:188
namespace ns_MovementErrorFrame_GetErrorAmountXY {

struct NiPoint2
{
    float x, y;
    float Dot(const NiPoint2& rhs) const { return x * rhs.x + y * rhs.y; }
    float Length() const { return sqrtf(Dot(*this)); }
    NiPoint2 operator-(const NiPoint2& rhs) const { NiPoint2 difference = {x - rhs.x, y - rhs.y}; return difference; }
};
struct NiPoint3
{
    float x, y, z;
    NiPoint2 XY() const { NiPoint2 point = {x, y}; return point; }
};

struct MovementErrorFrame
{
    NiPoint3 PredictedLocation;
    NiPoint3 ActualLocation;
    NiPoint3 PredictedDisplacement;
    NiPoint3 ActualDisplacement;
    float fFrameDelta;

    float GetErrorAmountXY() const;
};

// src: PC_PDB_2019 0x14256b970
float MovementErrorFrame::GetErrorAmountXY() const
{
    return (PredictedLocation.XY() - ActualLocation.XY()).Length();
}

}   // namespace ns_MovementErrorFrame_GetErrorAmountXY
