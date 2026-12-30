#define BSTARRAY_SPECIAL_MEMBERS
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include <math.h>
#include <float.h>
#include "types/BSTObjectArenaScrapAlloc.h"

// const float TWOPI  // src: PC_PDB_2019
extern const float TWOPI_AnimationSpeedInformationConcreteClasses;
// const float fDirectionAngleDifferenceToUseBinForSC  // src: PC_PDB_2019
extern const float fDirectionAngleDifferenceToUseBinForSC;

namespace AnimationSpeedInformationTypes
{
// src: PC_PDB_2019
struct RequestedSpeed
{
    float fRequestedSpeed;
};

struct GraphSpeedInput;
}

extern void AnimationSpeedInformationTypes_GraphSpeedInput_ctor(AnimationSpeedInformationTypes::GraphSpeedInput*);

namespace AnimationSpeedInformationTypes
{
// src: PC_PDB_2019
struct GraphSpeedInput
{
    GraphSpeedInput() { AnimationSpeedInformationTypes_GraphSpeedInput_ctor(this); }
    GraphSpeedInput(float afGraphSpeedInput);
    float fGraphSpeedInput;
};

// src: PC_PDB_2019
enum GraphSpeedInputResponse
{
    GraphSpeedInputResponseNone = 0,
    GraphSpeedInputResponseInterpolated = 2
};

// src: PC_PDB_2019
struct AnimationStateAdjustment;
}


// src: PC_PDB_2019
template <class T0, class T1, int I0>
class BSTObjectArena;

// src: PC_PDB_2019
template <class T0, class T1>
struct BSTTuple
{
    T0 First;
    T1 Second;
};

typedef BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed> DirectionalSpeedTuple;
typedef BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16> StateAdjustmentArena;

template <>
class BSTArray<DirectionalSpeedTuple, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    const DirectionalSpeedTuple& operator[](unsigned int uiIndex) const
    {
        return static_cast<const DirectionalSpeedTuple*>(data)[uiIndex];
    }
};

// src: PC_PDB_2019
template <class T0, template <class> class T1>
class BSTSmartPointer;

template <class T0>
struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019
class AnimationSpeedContour : public BSIntrusiveRefCounted
{
public:
    virtual ~AnimationSpeedContour();
    AnimationSpeedInformationTypes::GraphSpeedInputResponse GetGraphSpeedForRequestedSpeedAndDirection(
        const AnimationSpeedInformationTypes::RequestedSpeed& arRequestedSpeed,
        float afDirection,
        const StateAdjustmentArena& arLastStateAdjustementMade,
        AnimationSpeedInformationTypes::GraphSpeedInput& arGraphSpeedInput,
        StateAdjustmentArena& arStateAdjustementToMake) const;

    BSTArray<DirectionalSpeedTuple, BSTArrayHeapAllocator> DirectionMinA;   // 0x10
    BSTArray<DirectionalSpeedTuple, BSTArrayHeapAllocator> DirectionMaxA;   // 0x28
    BSFixedString EventToReachNode;                                         // 0x40
    BSFixedString StateVariableToSet;                                       // 0x48
    int iStateToSet;                                                        // 0x50
    float fMoveStopDistanceSpeedFactor;                                     // 0x54

protected:
    bool AreDirectionsCloseEnoughToUseAsBin(float afFirstDirection, float afSecondDirection) const;
};

template <>
class BSTSmartPointer<AnimationSpeedContour, ::BSTSmartPointerIntrusiveRefCount>
{
public:
    AnimationSpeedContour* operator->() const { return pPtr; }
    AnimationSpeedContour* get() const { return pPtr; }

    AnimationSpeedContour* pPtr;   // 0x0
};

typedef BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount> ContourPointer;

template <>
class BSTArray<ContourPointer, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    const ContourPointer& operator[](unsigned int uiIndex) const
    {
        return static_cast<const ContourPointer*>(data)[uiIndex];
    }
};

// src: PC_PDB_2019
class CollectionAnimationSpeedContour : public AnimationSpeedContour
{
private:
    AnimationSpeedInformationTypes::GraphSpeedInputResponse GetGraphSpeedForRequestedSpeedAndDirectionForDirectionContourHelper(
        const AnimationSpeedInformationTypes::RequestedSpeed& arRequestedSpeedC,
        float afDirectionC,
        const StateAdjustmentArena& arLastStateAdjustementMadeAC,
        AnimationSpeedInformationTypes::GraphSpeedInput& arGraphSpeedInput,
        StateAdjustmentArena& arStateAdjustementToMakeA) const;

public:
    BSTArray<ContourPointer, BSTArrayHeapAllocator> ContourA;   // 0x58
    bool bDirectionCollection;                                  // 0x70
};

static const float NI_PI = 3.1415927f;

// Wraps a value into [afMin, afMax] (no change when the range is empty).
inline void WrapIntoRange(float& arValue, float afMin, float afMax)
{
    if (afMin <= afMax)
    {
        if (arValue > afMax)
            arValue = fmodf(arValue - afMin, afMax - afMin) + afMin;
        else if (arValue < afMin)
            arValue = fmodf(arValue - afMin, afMax - afMin) + afMax;
    }
}

inline float LastMaxDirection(const AnimationSpeedContour* apContour)
{
    return apContour->DirectionMaxA[apContour->DirectionMaxA.size - 1].First;
}

inline float LastMinDirection(const AnimationSpeedContour* apContour)
{
    return apContour->DirectionMinA[apContour->DirectionMinA.size - 1].First;
}

// src: PC_PDB_2019 0x1416f04c0
AnimationSpeedInformationTypes::GraphSpeedInputResponse CollectionAnimationSpeedContour::GetGraphSpeedForRequestedSpeedAndDirectionForDirectionContourHelper(
    const AnimationSpeedInformationTypes::RequestedSpeed& arRequestedSpeedC,
    float afDirectionC,
    const StateAdjustmentArena& arLastStateAdjustementMadeAC,
    AnimationSpeedInformationTypes::GraphSpeedInput& arGraphSpeedInput,
    StateAdjustmentArena& arStateAdjustementToMakeA) const
{
    using namespace AnimationSpeedInformationTypes;
    float fBestError = FLT_MAX;
    unsigned int uiBestIndex = 0xFFFFFFFF;
    unsigned int uiWrapIndex = 0xFFFFFFFF;
    float fDelta = FLT_MAX;
    bool bExactMatch = false;
    float fPreviousDelta = -FLT_MAX;

    for (unsigned int i = 0; i < ContourA.size && !bExactMatch; ++i)
    {
        const AnimationSpeedContour* pContour = ContourA[i].pPtr;
        if (pContour && pContour->DirectionMaxA.size > 0 && pContour->DirectionMinA.size > 0)
        {
            float fFirst = pContour->DirectionMinA[0].First;
            fDelta = afDirectionC - fFirst;
            float fWrapped = fDelta;
            WrapIntoRange(fWrapped, -NI_PI, NI_PI);
            if (pContour->DirectionMaxA.size == 1 && pContour->DirectionMinA.size == 1 && fabsf(fWrapped) <= fDirectionAngleDifferenceToUseBinForSC)
            {
                bExactMatch = true;
                uiBestIndex = i;
            }
            else
            {
                float fDirection = afDirectionC;
                if (fFirst > 0.0f)
                    WrapIntoRange(fDirection, 0.0f, TWOPI_AnimationSpeedInformationConcreteClasses);
                float fOffset = fDirection - fFirst;
                float fSpan = LastMinDirection(ContourA[i].pPtr) - fFirst;
                WrapIntoRange(fSpan, 0.0f, TWOPI_AnimationSpeedInformationConcreteClasses);
                if (fOffset > 0.0f && fOffset < fSpan)
                {
                    float fMiddle = fSpan * 0.5f + fFirst - afDirectionC;
                    WrapIntoRange(fMiddle, -NI_PI, NI_PI);
                    float fError = fabsf(fMiddle);
                    if (fError < fBestError)
                    {
                        fBestError = fError;
                        uiBestIndex = i;
                    }
                }
            }

            if (uiBestIndex == 0xFFFFFFFF)
            {
                if (fDelta < 0.0f && (fPreviousDelta > 0.0f || fPreviousDelta == -FLT_MAX))
                    uiWrapIndex = i;
                fPreviousDelta = fDelta;
            }
        }
    }

    if (uiWrapIndex == 0xFFFFFFFF && fDelta > 0.0f && fDelta != FLT_MAX)
        uiWrapIndex = 0;

    GraphSpeedInputResponse eResponse = GraphSpeedInputResponseNone;
    if (uiBestIndex != 0xFFFFFFFF)
    {
        eResponse = ContourA[uiBestIndex]->GetGraphSpeedForRequestedSpeedAndDirection(arRequestedSpeedC, afDirectionC, arLastStateAdjustementMadeAC, arGraphSpeedInput, arStateAdjustementToMakeA);
    }
    else if (uiWrapIndex != 0xFFFFFFFF)
    {
        const AnimationSpeedContour* pUpper = ContourA[uiWrapIndex].pPtr;
        if (pUpper && pUpper->DirectionMinA.size)
        {
            unsigned int uiLowerIndex = uiWrapIndex == 0 ? ContourA.size - 1 : uiWrapIndex - 1;
            if (uiLowerIndex == uiWrapIndex)
            {
                eResponse = pUpper->GetGraphSpeedForRequestedSpeedAndDirection(arRequestedSpeedC, afDirectionC, arLastStateAdjustementMadeAC, arGraphSpeedInput, arStateAdjustementToMakeA);
            }
            else
            {
                const AnimationSpeedContour* pLower = ContourA[uiLowerIndex].pPtr;
                if (pLower && pLower->DirectionMaxA.size)
                {
                    float fToLower = afDirectionC - LastMaxDirection(ContourA[uiLowerIndex].pPtr);
                    WrapIntoRange(fToLower, -NI_PI, NI_PI);
                    if (fabsf(fToLower) <= fDirectionAngleDifferenceToUseBinForSC)
                    {
                        eResponse = pLower->GetGraphSpeedForRequestedSpeedAndDirection(arRequestedSpeedC, afDirectionC, arLastStateAdjustementMadeAC, arGraphSpeedInput, arStateAdjustementToMakeA);
                    }
                    else
                    {
                        float fLowerDirection = LastMaxDirection(ContourA[uiLowerIndex].pPtr);
                        float fUpperDirection = pUpper->DirectionMinA[0].First;
                        bool bUseLower = AreDirectionsCloseEnoughToUseAsBin(afDirectionC, fLowerDirection);
                        bool bUseUpper = AreDirectionsCloseEnoughToUseAsBin(afDirectionC, fUpperDirection);
                        GraphSpeedInput lowerInput;
                        GraphSpeedInput upperInput;
                        GraphSpeedInputResponse eLower = bUseLower ? ContourA[uiLowerIndex]->GetGraphSpeedForRequestedSpeedAndDirection(arRequestedSpeedC, fLowerDirection, arLastStateAdjustementMadeAC, lowerInput, arStateAdjustementToMakeA) : GraphSpeedInputResponseNone;
                        GraphSpeedInputResponse eUpper = bUseUpper ? ContourA[uiWrapIndex]->GetGraphSpeedForRequestedSpeedAndDirection(arRequestedSpeedC, fUpperDirection, arLastStateAdjustementMadeAC, upperInput, arStateAdjustementToMakeA) : GraphSpeedInputResponseNone;
                        if (eLower != GraphSpeedInputResponseNone && eUpper != GraphSpeedInputResponseNone)
                        {
                            float fSpan = fUpperDirection - fLowerDirection;
                            WrapIntoRange(fSpan, 0.0f, TWOPI_AnimationSpeedInformationConcreteClasses);
                            float fRatio = fSpan > FLT_EPSILON ? (afDirectionC - fLowerDirection) / fSpan : 0.0f;
                            arGraphSpeedInput = GraphSpeedInput((1.0f - fRatio) * lowerInput.fGraphSpeedInput + upperInput.fGraphSpeedInput * fRatio);
                            eResponse = GraphSpeedInputResponseInterpolated;
                        }
                        else if (bUseLower && eLower != GraphSpeedInputResponseNone)
                        {
                            arGraphSpeedInput.fGraphSpeedInput = lowerInput.fGraphSpeedInput;
                            eResponse = GraphSpeedInputResponseInterpolated;
                        }
                        else if (bUseUpper && eUpper != GraphSpeedInputResponseNone)
                        {
                            arGraphSpeedInput.fGraphSpeedInput = upperInput.fGraphSpeedInput;
                            eResponse = GraphSpeedInputResponseInterpolated;
                        }
                    }
                }
            }
        }
    }
    return eResponse;
}
