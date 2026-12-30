#include <float.h>
#include "MemoryManager.h"

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *apInstanceBuffer, unsigned *apuiInitFence) throw();
extern void *MemoryManager_Allocate(MemoryManager *self, unsigned __int64 aSize, unsigned auiAlignment, bool abAlignmentRequired) throw();

inline void *operator new[](size_t aSize) {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, aSize, 0, false);
}

class BSFixedString;
extern void BSFixedString_ctor(BSFixedString *self) throw();
extern void BSFixedString_ctor_2(BSFixedString *self, const BSFixedString &aRhs) throw();
class BSFixedString {
  const char *pString;

public:
  BSFixedString() { BSFixedString_ctor(this); }
  BSFixedString(const BSFixedString &aRhs) { BSFixedString_ctor_2(this, aRhs); }
};
extern const BSFixedString BSGeometrySegmentFlagData_SegmentBoneDisabledC;
extern const unsigned char BSTScatterTableKernel_deadbeef_uint_BSFixedString;

struct SegmentMap {
  unsigned allocatorState;
  unsigned capacity, freeCount, freeOffset;
  const void *sentinel;
  void *allocator;
  void *entries;
  SegmentMap() : capacity(0), freeCount(0), freeOffset(0), sentinel(&BSTScatterTableKernel_deadbeef_uint_BSFixedString), entries(0) {}
};

class BSGeometrySegmentFlagData {
public:
  BSGeometrySegmentFlagData() : name(BSGeometrySegmentFlagData_SegmentBoneDisabledC) {}
  unsigned char state[8];
  SegmentMap segment;
  BSFixedString name;
};

class BSIntrusiveRefCounted {
public:
  BSIntrusiveRefCounted() : uiRefCount(0) {}
  unsigned uiRefCount;
};

class BSGeometrySegmentSharedData : public BSIntrusiveRefCounted {
public:
  struct PerSegmentSharedData {
    unsigned char header[8];
    float afCutOffsets[8];
  };

  BSGeometrySegmentSharedData(unsigned auiNumSegments, unsigned auiTotalNumSegments);

  BSFixedString SSFFileName;
  unsigned uiNumSegments;
  unsigned uiTotalNumSegments;
  unsigned *pSegmentStarts;
  PerSegmentSharedData *pPerSegmentSharedData;
  BSGeometrySegmentFlagData SegmentsEnabledData;
  bool bProcessedCutOffsets;
};

// src: PC_PDB_2019 0x141b9fa30
BSGeometrySegmentSharedData::BSGeometrySegmentSharedData(unsigned auiNumSegments, unsigned auiTotalNumSegments)
    : uiNumSegments(auiNumSegments), uiTotalNumSegments(auiTotalNumSegments), bProcessedCutOffsets(false) {
  pSegmentStarts = new unsigned[auiNumSegments];
  pPerSegmentSharedData = new PerSegmentSharedData[auiTotalNumSegments];
  for (unsigned i = 0; i < uiTotalNumSegments; ++i) {
    for (unsigned j = 0; j < 8; ++j)
      pPerSegmentSharedData[i].afCutOffsets[j] = FLT_MAX;
  }
}
