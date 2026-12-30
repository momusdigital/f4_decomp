#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "enums/BSContainer.h"

extern "C" const char BSTScatterTableKernel_deadbeef_uint_BSFixedString[];
extern "C" const BSFixedString BSGeometrySegmentFlagData_SegmentBoneDefaultC;
extern "C" const BSFixedString BSGeometrySegmentFlagData_SegmentBoneDisabledC;

void BSFixedString_ctor(BSFixedString* string);
void BSFixedString_dtor(BSFixedString* string);
bool operator!=(const BSFixedString& lhs, const char* rhs);

struct SegmentBoneNames;
void BSTScatterTableBase_dtor_uint_BSFixedString(SegmentBoneNames* names);

struct SegmentBoneNames
{
    SegmentBoneNames() : size(0), freeCount(0), lastFree(0), terminator(BSTScatterTableKernel_deadbeef_uint_BSFixedString), entries(0) {}
    ~SegmentBoneNames() { BSTScatterTableBase_dtor_uint_BSFixedString(this); }

    uint32_t allocatorData;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    const void* terminator;
    uint64_t allocatorState;
    void* entries;
};

struct SegmentBaseBone
{
    SegmentBaseBone() { BSFixedString_ctor(&name); }
    ~SegmentBaseBone() { BSFixedString_dtor(&name); }

    BSFixedString name;
};

class BSGeometrySegmentData;

class BSGeometrySegmentFlagData
{
public:
    BSGeometrySegmentFlagData& operator=(const BSGeometrySegmentFlagData& rhs);
    void SetAllSegmentBoneNames(const BSFixedString& name);
    const char* GetSegmentBoneName(uint32_t segmentID) const;
    void SetSegmentBoneName(uint32_t segmentID, const BSFixedString& name);
    void ApplyTo(BSGeometrySegmentData& segmentData) const;

    uint64_t reserved;
    SegmentBoneNames segmentBones;
    SegmentBaseBone baseBone;
};

class BSGeometrySegmentData : public NiRefObject
{
public:
    bool GetSegmentEnabled(uint32_t segment, uint32_t subSegment) const;
    uint32_t GetSubSegmentCount(uint32_t segment) const;
    void StoreSegmentState(BSGeometrySegmentFlagData& flags);

    unsigned char pad10[0x18];
    uint32_t numDraws;
    uint32_t numSegments;
    uint32_t totalNumSegments;
    uint32_t totalNumPrimitives;
    unsigned char pad38[5];
    bool ignoreSegments;

    uint32_t GetSegmentCount() const { return ignoreSegments ? 1 : numSegments; }
    uint32_t GetDrawCount() const { return ignoreSegments && totalNumPrimitives > 0 ? 1 : numDraws; }
};


class VatsEffectTarget
{
public:
    struct GeometrySegmentState
    {
        NiPointer<BSGeometrySegmentData> segment;
        BSGeometrySegmentFlagData flags;
    };

    unsigned char pad00[0x38];
    BSGeometrySegmentFlagData parts;
    unsigned char pad70[0x30];
    bool partiallyLit;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t Add();
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

struct SegmentLightingVisitor
{
    VatsEffectTarget* target;
    BSTArray<VatsEffectTarget::GeometrySegmentState, BSTArrayHeapAllocator>* savedStates;
    uint32_t* drawCount;

    int VatsEffectControl_lambda_8cc7e57c_operator_call(const NiPointer<BSGeometrySegmentData>& aspSegment) const;
};

// src: PC_PDB_2019 0x1401ea3c0
int SegmentLightingVisitor::VatsEffectControl_lambda_8cc7e57c_operator_call(const NiPointer<BSGeometrySegmentData>& aspSegment) const
{
    if (target->partiallyLit)
    {
        const uint32_t stateIndex = savedStates->Add();
        (*savedStates)[stateIndex].segment = aspSegment;
        (*savedStates)[stateIndex].flags.SetAllSegmentBoneNames(BSGeometrySegmentFlagData_SegmentBoneDefaultC);
        aspSegment->StoreSegmentState((*savedStates)[stateIndex].flags);

        const VatsEffectTarget* effectTarget = target;
        BSGeometrySegmentFlagData newMask;
        newMask = effectTarget->parts;

        const uint32_t segmentCount = aspSegment->GetSegmentCount();
        for (uint32_t segment = 0; segment < segmentCount; ++segment)
        {
            const uint8_t segmentByte = static_cast<uint8_t>(segment);
            const uint32_t segmentID = (uint32_t(segmentByte) << 16) | 0xff00;
            const uint32_t subSegmentCount = aspSegment->GetSubSegmentCount(segment);
            if (subSegmentCount != 0)
            {
                const bool restoreBone = BSGeometrySegmentFlagData_SegmentBoneDisabledC != newMask.GetSegmentBoneName(segmentID);
                newMask.SetSegmentBoneName(segmentID, BSGeometrySegmentFlagData_SegmentBoneDisabledC);

                for (uint32_t subSegment = 0; subSegment < subSegmentCount; ++subSegment)
                {
                    const uint32_t subSegmentID =
                        ((uint32_t(segmentByte) << 8) | static_cast<uint8_t>(subSegment)) << 8;
                    const BSFixedString* boneName;
                    if (!aspSegment->GetSegmentEnabled(segment, subSegment))
                        boneName = &BSGeometrySegmentFlagData_SegmentBoneDisabledC;
                    else if (restoreBone)
                        boneName = &BSGeometrySegmentFlagData_SegmentBoneDefaultC;
                    else
                        continue;
                    newMask.SetSegmentBoneName(subSegmentID, *boneName);
                }
            }
        }
        newMask.ApplyTo(*aspSegment);
    }

    *drawCount += aspSegment->GetDrawCount();
    return BSContainer::Continue;
}
