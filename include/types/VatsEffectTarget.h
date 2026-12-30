// VatsEffectTarget: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "types/BSGeometrySegmentFlagData.h"

class BSGeometrySegmentFlagData;
class VatsEffectTarget : public BSIntrusiveRefCounted
{
public:
    void HighlightPart(const unsigned int, const unsigned int);
    void HighlightPart(unsigned int);
    void AddTargetObject(const NiPointer<NiAVObject> &);
    void CreateOcclusionQueries();

    __declspec(align(8)) uint8_t Objects[0x30];   // BSTSmallArray<NiPointer<NiAVObject>,4>, 0x8
    BSGeometrySegmentFlagData Parts;   // 0x38
    __declspec(align(8)) uint8_t SavedSegmentStates[0x18];   // BSTArray<VatsEffectTarget::GeometrySegmentState,BSTArrayHeapAllocator>, 0x70
    void *OcclusionQueries[2];   // BSGraphics::OcclusionQuery *, 0x88
    unsigned int QueryResults[2];   // 0x98
    bool bPartiallyLit;   // 0xa0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void UnhighlightAll();
    bool QPartLit(unsigned int) const;
    const BSGeometrySegmentFlagData &QEnabledParts() const;
    bool QHasOcclusionQueries() const;
    void *QOcclusionQuery(int) const;
    void RetrieveOcclusionResults();
};   // 0xa8
