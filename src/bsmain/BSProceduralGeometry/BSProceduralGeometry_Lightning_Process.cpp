#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT2_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "NiPoint2.h"
#include "NiPoint3.h"
#include <math.h>
#include "shared/BSTArrayConstIterator.h"
#include "types/ScrapHeap.h"


class NiColorA {
public:
  NiColorA(float afR, float afG, float afB, float afA) : r(afR), g(afG), b(afB), a(afA) {}
  float r, g, b, a;
};

class NiBound {
public:
  // Q14: Clear the integer view of the radius and copy the float view on assignment.
  NiBound() : m_kCenter(NiPoint3::ZERO), m_iRadiusAsInt(0) {}
  NiBound &operator=(const NiBound &other) {
    m_kCenter = other.m_kCenter;
    m_fRadius = other.m_fRadius;
    return *this;
  }
  void Merge(const NiBound *pBound);
  NiPoint3 m_kCenter;
  union {
    float m_fRadius;
    int m_iRadiusAsInt;
  };
};
extern const NiPoint2 NiPoint2_ZERO;

namespace BSRandom {
float FloatNeg1To1();
unsigned int UnsignedInt(unsigned int aMin, unsigned int aMax);
} // namespace BSRandom

class NiGeometryData {
public:
  template <class T> class TConstPtrAllocation {
  public:
    T *Ptr;
  };
  template <class T> class TPtrAllocation : public TConstPtrAllocation<T> {};
};


namespace BSProceduralGeometry {
// Geometry occupies 80 bytes in the PDB. Its last two flags are at offsets 64 and 65.
class __declspec(align(16)) Geometry {
public:
  unsigned short usNumVerts, usNumTris;
  NiGeometryData::TPtrAllocation<NiPoint3> Verts;
  NiGeometryData::TPtrAllocation<NiPoint2> TexCoords;
  unsigned short *pTriIndices;
  NiGeometryData::TPtrAllocation<NiColorA> VertColors;
  NiGeometryData::TPtrAllocation<NiPoint3> Normals;
  NiBound Bound;
  bool bFreeResources, bTangentSpace;
};

namespace Lightning {
// Q14: Share a named half across the power, width, midpoint and bound calculations.
const float fHalf = 0.5f;

struct ProcessParams {
  float fLength;
  float fLengthVar;
  float fWidth;
  float fChildWidthMultiplier;
  float fArcOffset;
  float fAnimatedArcScale;
  bool bFadeMainBolt;
  bool bFadeChildBolts;
  bool bAnimateArcOffset;
  bool bGenerateRandomArcs;
};

class Instance {
public:
  struct BranchInfo {
    int iParentIndex;
    unsigned short uiVertOffset, usSubdivisions, usNumBranches, usDepth;
  };
  typedef BSTArray<BranchInfo, BSTArrayHeapAllocator> BranchArray;
  Geometry Resources;
  BranchArray Branches;
};

// Q14: Use a value iterator with two null endpoints for an empty branch list.
typedef BSTArrayConstIterator<Instance::BranchInfo> BranchIter;
static inline BranchIter begin(const Instance::BranchArray &array) {
  return array.size == 0 ? 0 : static_cast<Instance::BranchInfo *>(array.data);
}
static inline BranchIter end(const Instance::BranchArray &array) {
  return array.size == 0 ? 0 : static_cast<Instance::BranchInfo *>(array.data) + array.size;
}

void OffsetHelper(NiPoint2 *apOffsets, unsigned short ausLeftIndex, unsigned short ausRightIndex,
                  float afMagnitude);

// BranchArray, BranchIter, fHalf and local names other than updatedBound and branchBound are ours.
// src: PC_PDB_2019 0x141cdb2d0
void Process(const ProcessParams &arParams, Instance &arInstance) {
  NiBound updatedBound;
  if (arParams.bGenerateRandomArcs && arInstance.Resources.Verts.Ptr &&
      arInstance.Resources.pTriIndices && arInstance.Resources.TexCoords.Ptr) {
    // Q14: Copy the three allocations by value and take branch pointers before counting segments.
    const NiGeometryData::TPtrAllocation<NiPoint3> pVertices = arInstance.Resources.Verts;
    const NiGeometryData::TPtrAllocation<NiPoint2> pTexCoords = arInstance.Resources.TexCoords;
    const NiGeometryData::TPtrAllocation<NiColorA> pColors = arInstance.Resources.VertColors;
    for (const Instance::BranchInfo &branch : arInstance.Branches) {
      NiPoint3 *pVerts = &pVertices.Ptr[branch.uiVertOffset];
      NiPoint2 *pTex = &pTexCoords.Ptr[branch.uiVertOffset];
      NiColorA *pCol = &pColors.Ptr[branch.uiVertOffset];
      unsigned short usSegments = 1 << branch.usSubdivisions;
      float fDepth = (float)branch.usDepth;
      float fRandom = BSRandom::FloatNeg1To1();
      float fDepthScale = powf(fHalf, fDepth);
      // Q14: Compute the random variation separately before adding it to the scaled length.
      float fVariation = powf(0.25f, fDepth) * (fRandom * arParams.fLengthVar);
      float fLength = fDepthScale * arParams.fLength + fVariation;
      float fStep = fLength / (float)usSegments;
      float fHalfWidth = powf(arParams.fChildWidthMultiplier, fDepth) * arParams.fWidth * fHalf;

      MemoryManager &manager = MemoryManager::Instance();
      int iNumOffsets = usSegments + 1;
      NiPoint2 *pOffsets = static_cast<NiPoint2 *>(
          manager.GetThreadScrapHeap()->Allocate(sizeof(NiPoint2) * iNumOffsets, 8));
      for (unsigned short i = 0; i < iNumOffsets; ++i)
        pOffsets[i] = NiPoint2_ZERO;
      float fOffset = fDepthScale * arParams.fArcOffset;
      OffsetHelper(pOffsets, 0, usSegments, fOffset);

      // Q14: Keep the three origin coordinates separate across the parent test.
      float originX = NiPoint3::ZERO.x, originY = NiPoint3::ZERO.y, originZ = NiPoint3::ZERO.z;
      if (branch.iParentIndex >= 0) {
        const Instance::BranchInfo &parent = static_cast<Instance::BranchInfo *>(
            arInstance.Branches.data)[(unsigned int)branch.iParentIndex];
        NiPoint3 *pParentVerts = &pVertices.Ptr[parent.uiVertOffset];
        unsigned int uiIndex = BSRandom::UnsignedInt(0, 1 << (parent.usSubdivisions - 1)) * 4;
        NiPoint3 start = (pParentVerts[uiIndex] + pParentVerts[uiIndex + 1]) * fHalf;
        originX = start.x;
        originY = start.y;
        originZ = start.z;
      }

      const NiPoint3 origin(originX, originY, originZ);
      for (unsigned short i = 0; i <= usSegments; ++i) {
        float fY = (float)i * fStep;
        // Q14: Assign all four points directly through their indices.
        pVerts[i * 4] = NiPoint3(pOffsets[i].x - fHalfWidth, fY, pOffsets[i].y) + origin;
        pVerts[i * 4 + 1] = NiPoint3(pOffsets[i].x + fHalfWidth, fY, pOffsets[i].y) + origin;
        pVerts[i * 4 + 2] = NiPoint3(pOffsets[i].x, fY, pOffsets[i].y + fHalfWidth) + origin;
        pVerts[i * 4 + 3] = NiPoint3(pOffsets[i].x, fY, pOffsets[i].y - fHalfWidth) + origin;
      }
      MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pOffsets);

      for (unsigned short i = 0; i <= usSegments; ++i) {
        float fV = (float)i / (float)usSegments;
        pTex[i * 4] = NiPoint2(0.0f, fV);
        pTex[i * 4 + 1] = NiPoint2(1.0f, fV);
        pTex[i * 4 + 2] = NiPoint2(0.0f, fV);
        pTex[i * 4 + 3] = NiPoint2(1.0f, fV);
      }

      // Q14: Reuse one color and change only alpha, including at both ends.
      NiColorA color(1.0f, 1.0f, 1.0f, 1.0f);
      bool bFade = (arParams.bFadeMainBolt && branch.iParentIndex == -1) ||
                   (arParams.bFadeChildBolts && branch.iParentIndex >= 0);
      // Q14: Compute the reciprocal once before the fade loop.
      const float invSquare = 1.0f / (float)(usSegments * usSegments);
      for (unsigned short i = 1; i < usSegments; ++i) {
        if (bFade) {
          float fT = (float)i;
          color.a = 1.0f - fT * invSquare * fT;
        }
        pCol[i * 4] = color;
        pCol[i * 4 + 1] = color;
        pCol[i * 4 + 2] = color;
        pCol[i * 4 + 3] = color;
      }
      color.a = branch.iParentIndex == -1 ? 0.0f : 1.0f;
      pCol[0] = color;
      pCol[1] = color;
      pCol[2] = color;
      pCol[3] = color;
      color.a = 0.0f;
      pCol[usSegments * 4] = color;
      pCol[usSegments * 4 + 1] = color;
      pCol[usSegments * 4 + 2] = color;
      pCol[usSegments * 4 + 3] = color;

      NiBound branchBound;
      float fHalfLength = fLength * fHalf;
      branchBound.m_kCenter = NiPoint3(originX, originY + fHalfLength, originZ);
      float fRadius = fOffset + fHalfWidth;
      float maxRadius = fHalfLength > fRadius ? fHalfLength : fRadius;
      branchBound.m_fRadius = maxRadius;
      updatedBound.Merge(&branchBound);
    }
  } else if (arParams.bAnimateArcOffset) {
    unsigned short usNumQuads = arInstance.Resources.usNumVerts >> 2;
    // Q14: Copy the allocation here too. Bind the second point first and cache only the first x.
    const NiGeometryData::TPtrAllocation<NiPoint3> verts = arInstance.Resources.Verts;
    for (unsigned short i = 0; i < usNumQuads; ++i) {
      NiPoint3 &second = verts.Ptr[i * 4 + 1];
      const NiPoint3 &first = verts.Ptr[i * 4];
      const float x = first.x;
      NiPoint3 center((x + second.x) * fHalf, 0.0f,
                      (first.z + second.z) * fHalf);
      NiPoint3 delta = center * arParams.fAnimatedArcScale - center;
      // Q14: Write through a fresh reference. Read y from first and update z in place.
      NiPoint3 &dest = verts.Ptr[i * 4];
      dest.x = x + delta.x;
      dest.y = first.y + delta.y;
      dest.z += delta.z;
      second += delta;
      verts.Ptr[i * 4 + 2] += delta;
      verts.Ptr[i * 4 + 3] += delta;
    }
    updatedBound = arInstance.Resources.Bound;
    updatedBound.m_fRadius *= arParams.fAnimatedArcScale;
  }
  arInstance.Resources.Bound = updatedBound;
}
} // namespace Lightning
} // namespace BSProceduralGeometry
