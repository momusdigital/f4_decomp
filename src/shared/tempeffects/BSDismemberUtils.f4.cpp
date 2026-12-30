// Functions of shared/tempeffects/BSDismemberUtils in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include <xmmintrin.h>
#include "NiPoint3A.h"
#include "NiPoint2.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <new>
#include "NiObject.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <stdlib.h>
#include "BSScrapArray.h"
#include "shared/XMMATRIX.h"
#include "NiBound.h"
#include "NiTransform.h"
#include "NiPointer.h"
#include "NiExtraData.h"
#include "shared/NiTFlags.h"
#include "shared/BSTArrayConstIterator.h"
#include "types/BSGeometrySegmentData.h"
#include "types/BSGeometry.h"
#include "types/BSCombinedTriShape.h"
#include "types/BSDynamicTriShape.h"
#include "types/BSFadeNode.h"
#include "types/BSFlattenedBoneTree.h"
#include "types/BSLines.h"
#include "types/BSMergeInstancedTriShape.h"
#include "types/BSMultiBoundNode.h"
#include "types/BSSegmentedTriShape.h"
#include "types/BSSubIndexTriShape.h"
#include "types/BSGeometrySegmentSharedData.h"
#include "types/BSTriShape.h"

// @f4 0x140299a10  shared/tempeffects/BSDismemberUtils.cpp:524
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("VIRTUAL_PAD16")
#pragma push_macro("VIRTUAL_PAD4")
namespace ns_BSDismember_ProcessSegmentFaceCut {
#define NIPOINT3A_SPECIAL_MEMBERS

typedef __m128 XMVECTOR;
struct XMHALF4 {
  unsigned short x, y, z, w;
};
struct XMVECTORF32 {
  union {
    float f[4];
    XMVECTOR v;
  };
};
extern const XMVECTOR DirectX_Internal_PermuteHelper_224_0_1_0_0_Permute_selectMask;
extern const XMVECTOR DirectX_g_XMIdentityR3;
namespace DirectX { namespace PackedVector {
// @f4-second-body 0x140261cc0
float XMConvertHalfToFloat(unsigned short Value) {
  unsigned Mantissa = (unsigned)(Value & 0x03FF);
  unsigned Exponent;
  if ((Value & 0x7C00) != 0) {
    Exponent = (unsigned)((Value >> 10) & 0x1F);
  } else if (Mantissa != 0) {
    Exponent = 1;
    do {
      Exponent--;
      Mantissa <<= 1;
    } while ((Mantissa & 0x0400) == 0);
    Mantissa &= 0x03FF;
  } else {
    Exponent = (unsigned)-112;
  }
  unsigned Result = ((Value & 0x8000) << 16) | ((Exponent + 112) << 23) | (Mantissa << 13);
  float result;
  memcpy(&result, &Result, sizeof(result));
  return result;
}
} }
using DirectX::PackedVector::XMConvertHalfToFloat;

static inline XMVECTOR XMLoadHalf4(const XMHALF4 *pSource) {
  XMVECTORF32 vResult = {XMConvertHalfToFloat(pSource->x), XMConvertHalfToFloat(pSource->y),
                         XMConvertHalfToFloat(pSource->z), XMConvertHalfToFloat(pSource->w)};
  return vResult.v;
}
static inline XMVECTOR XMVectorReplicate(float Value) {
  return _mm_set_ps1(Value);
}
static inline XMVECTOR XMVectorNegate(XMVECTOR V) {
  XMVECTOR Z = _mm_setzero_ps();
  return _mm_sub_ps(Z, V);
}
static inline XMVECTOR XMVectorSubtract(XMVECTOR V1, XMVECTOR V2) {
  return _mm_sub_ps(V1, V2);
}
static inline XMVECTOR XMVectorMin(XMVECTOR V1, XMVECTOR V2) {
  return _mm_min_ps(V1, V2);
}
static inline XMVECTOR XMVectorMax(XMVECTOR V1, XMVECTOR V2) {
  return _mm_max_ps(V1, V2);
}
static inline XMVECTOR XMVector3Dot(XMVECTOR V1, XMVECTOR V2) {
  XMVECTOR vDot = _mm_mul_ps(V1, V2);
  XMVECTOR vTemp = _mm_shuffle_ps(vDot, vDot, _MM_SHUFFLE(2, 1, 2, 1));
  vDot = _mm_add_ss(vDot, vTemp);
  vTemp = _mm_shuffle_ps(vTemp, vTemp, _MM_SHUFFLE(1, 1, 1, 1));
  vDot = _mm_add_ss(vDot, vTemp);
  return _mm_shuffle_ps(vDot, vDot, _MM_SHUFFLE(0, 0, 0, 0));
}
static inline XMVECTOR XMVector3Transform(XMVECTOR V, const XMMATRIX &M) {
  XMVECTOR vResult = _mm_shuffle_ps(V, V, _MM_SHUFFLE(0, 0, 0, 0));
  vResult = _mm_mul_ps(vResult, M.r[0]);
  XMVECTOR vTemp = _mm_shuffle_ps(V, V, _MM_SHUFFLE(1, 1, 1, 1));
  vTemp = _mm_mul_ps(vTemp, M.r[1]);
  vResult = _mm_add_ps(vResult, vTemp);
  vTemp = _mm_shuffle_ps(V, V, _MM_SHUFFLE(2, 2, 2, 2));
  vTemp = _mm_mul_ps(vTemp, M.r[2]);
  vResult = _mm_add_ps(vResult, vTemp);
  vResult = _mm_add_ps(vResult, M.r[3]);
  return vResult;
}
static inline XMVECTOR XMVectorPermute0423(XMVECTOR V1, XMVECTOR V2) {
  XMVECTOR shuffled1 = _mm_shuffle_ps(V1, V1, _MM_SHUFFLE(3, 2, 0, 0));
  XMVECTOR shuffled2 = _mm_shuffle_ps(V2, V2, _MM_SHUFFLE(3, 2, 0, 0));
  XMVECTOR masked1 = _mm_andnot_ps(DirectX_Internal_PermuteHelper_224_0_1_0_0_Permute_selectMask, shuffled1);
  XMVECTOR masked2 = _mm_and_ps(DirectX_Internal_PermuteHelper_224_0_1_0_0_Permute_selectMask, shuffled2);
  return _mm_or_ps(masked1, masked2);
}
static inline XMVECTOR XMVectorPermute0145(XMVECTOR V1, XMVECTOR V2) {
  return _mm_shuffle_ps(V1, V2, _MM_SHUFFLE(1, 0, 1, 0));
}
static inline unsigned XMVector3GreaterR(XMVECTOR V1, XMVECTOR V2) {
  XMVECTOR vTemp = _mm_cmpgt_ps(V1, V2);
  unsigned CR = 0;
  int iTest = _mm_movemask_ps(vTemp) & 7;
  if (iTest == 7)
    CR = 0x80;
  else if (!iTest)
    CR = 0x20;
  return CR;
}
static inline unsigned XMVector3EqualR(XMVECTOR V1, XMVECTOR V2) {
  XMVECTOR vTemp = _mm_cmpeq_ps(V1, V2);
  unsigned CR = 0;
  int iTest = _mm_movemask_ps(vTemp) & 7;
  if (iTest == 7)
    CR = 0x80;
  else if (!iTest)
    CR = 0x20;
  return CR;
}
static inline bool XMComparisonAnyTrue(unsigned CR) {
  return (CR & 0x20) != 0x20;
}
static inline bool XMComparisonAnyFalse(unsigned CR) {
  return (CR & 0x80) != 0x80;
}

class NiColorA {
public:
  float r, g, b, a;
  NiColorA() {}
  NiColorA(float fR, float fG, float fB, float fA)
      : r(fR), g(fG), b(fB), a(fA) {}
};
extern const NiColorA NiColorA_WHITE;
extern const NiPoint2 NiPoint2_ZERO;


#define VIRTUAL_PAD4(n) virtual void Unk##n##0(); virtual void Unk##n##1(); virtual void Unk##n##2(); virtual void Unk##n##3();
#define VIRTUAL_PAD16(n) VIRTUAL_PAD4(n##0) VIRTUAL_PAD4(n##1) VIRTUAL_PAD4(n##2) VIRTUAL_PAD4(n##3)

#undef VIRTUAL_PAD4
#undef VIRTUAL_PAD16

namespace BSDismember {
struct VertexData {
  NiColorA Color;
  NiColorA BoneWeights;
  NiPoint3A Position;
  NiPoint3A Normal;
  NiPoint3A Binormal;
  NiPoint3A Tangent;
  NiPoint2 TexCoord0;
  char pad68[8];
  NiPoint2 TexCoord1;
  char pad78[8];
  unsigned char uiBoneIndex[4];
  char pad84[12];
  unsigned short uiOriginalIndex;
  char pad92[14];
  unsigned short uiMyIndex;
  char pada2[0xe];
  float fEyeData;
  char padB4[12];
  ~VertexData();
};
// The constructor receives the object address and returns it after initializing the vertex.
// @f4-second-body 0x14029fe50
VertexData *BSDismember_VertexData_ctor(VertexData *self) {
  // Both color members are cleared before the vertex defaults are assigned.
  self->Color.r = 0.0f;
  self->Color.g = 0.0f;
  self->Color.b = 0.0f;
  self->Color.a = 0.0f;
  self->BoneWeights.r = 0.0f;
  self->BoneWeights.g = 0.0f;
  self->BoneWeights.b = 0.0f;
  self->BoneWeights.a = 0.0f;
  self->Color = NiColorA_WHITE;
  self->BoneWeights = NiColorA(0.0f, 0.0f, 0.0f, 0.0f);
  self->Tangent = NiPoint3::ZERO;
  self->Position = self->Normal = self->Binormal = _mm_load_ps(&self->Tangent.x);
  self->TexCoord0 = self->TexCoord1 = NiPoint2_ZERO;
  memset(self->uiBoneIndex, 0, sizeof(self->uiBoneIndex));
  self->uiMyIndex = 0xffff;
  self->fEyeData = 0.0f;
  return self;
}

__declspec(align(16)) struct MeatCapData {
  char data[0x347010];
};
class DismembermentData : public MeatCapData {
public:
  XMVECTOR Transform[3];
  char pad347040[0x3470d0 - 0x347040];
  XMVECTOR CutPos;
  XMVECTOR CutNormal;
  XMVECTOR BoundsMin;
  XMVECTOR BoundsMax;
  BSGeometry *pGeometry;
  void *pad347118[2];
  unsigned char *pVertices;
  unsigned short *pIndices;
  void *pad347138;
  unsigned char *pTriFlags;
  unsigned __int64 uiVertexDesc;
  unsigned uiVertexSize;
  unsigned uiSegment;
  unsigned uiSubSegment;
  unsigned uiTriCount;
  void SetTriFlag(unsigned auiTri, unsigned char acFlag) {
    if (auiTri < uiTriCount)
      pTriFlags[auiTri] = acFlag;
  }
};
bool ProcessSegmentFaceCut(DismembermentData *apData, bool abForceBody,
                           bool abForceLimb, bool abForceNoCut,
                           bool &arbIntersected);

void ExtractVertexData(const unsigned char *apVertices, unsigned short auiIndex,
                       unsigned __int64 auiVertexDesc, VertexData &arVD);
void DoFacePlaneCut(const XMVECTOR &arCutPos, const XMVECTOR &arCutNormal,
                    VertexData &arV0, VertexData &arV1, VertexData &arV2,
                    MeatCapData *apMeatCapData);
void StoreTriData(VertexData &arV0, VertexData &arV1, VertexData &arV2,
                  MeatCapData *apMeatCap, unsigned char acFlags);
}

// src: PC_PDB_2019 0x140299a10
bool BSDismember::ProcessSegmentFaceCut(DismembermentData *apData,
                                        bool abForceBody, bool abForceLimb,
                                        bool abForceNoCut,
                                        bool &arbIntersected) {
  bool bAnyBody = false;
  bool bAnyLimb = false;
  const XMVECTOR vZero = XMVectorReplicate(0.0f);
  const XMVECTOR vEpsilon = XMVectorReplicate(5.0f);
  bool bForceBody = abForceBody && !abForceLimb;
  bool bForceLimb = abForceLimb && !abForceBody;
  BSGeometry *pGeometry = apData->pGeometry;
  unsigned uiStart = pGeometry->GetSegmentData()->GetStartIndex(
      apData->uiSegment, apData->uiSubSegment);
  unsigned uiNumPrimitives = pGeometry->GetSegmentData()->GetNumPrimitives(
      apData->uiSegment, apData->uiSubSegment);
  if (uiNumPrimitives < 0x1000) {
    unsigned uiCount = uiNumPrimitives * 3;
    unsigned uiTri = uiStart / 3;
    unsigned uiIndex = uiStart;
    while (uiIndex < uiStart + uiCount) {
      bool bBody = bForceBody;
      bool bLimb = bForceLimb;
      if (!bForceBody && !bForceLimb) {
        unsigned short usIndex0 = apData->pIndices[uiIndex++];
        unsigned short usIndex1 = apData->pIndices[uiIndex++];
        unsigned short usIndex2 = apData->pIndices[uiIndex++];
        unsigned uiVertexSize = apData->uiVertexSize;
        XMVECTOR vPos0 = XMLoadHalf4(reinterpret_cast<const XMHALF4 *>(
            apData->pVertices + usIndex0 * uiVertexSize));
        XMVECTOR vPos1 = XMLoadHalf4(reinterpret_cast<const XMHALF4 *>(
            apData->pVertices + usIndex1 * uiVertexSize));
        XMVECTOR vPos2 = XMLoadHalf4(reinterpret_cast<const XMHALF4 *>(
            apData->pVertices + usIndex2 * uiVertexSize));
        XMVECTOR vDist0 = XMVector3Dot(
            XMVectorSubtract(vPos0, apData->CutPos), apData->CutNormal);
        XMVECTOR vDist1 = XMVector3Dot(
            XMVectorSubtract(vPos1, apData->CutPos), apData->CutNormal);
        XMVECTOR vDist2 = XMVector3Dot(
            XMVectorSubtract(vPos2, apData->CutPos), apData->CutNormal);
        XMVECTOR vDists = XMVectorPermute0145(
            XMVectorPermute0423(vDist0, vDist1), vDist2);
        unsigned uiGreater = XMVector3GreaterR(vDists, vZero);
        unsigned uiEqual = XMVector3EqualR(vDists, vZero);
        bBody = XMComparisonAnyTrue(uiGreater);
        bLimb = XMComparisonAnyFalse(uiGreater);
        bool bOnPlane = XMComparisonAnyTrue(uiEqual);
        bool bNearBody =
            XMComparisonAnyFalse(XMVector3GreaterR(vDists, vEpsilon));
        bool bNearLimb = XMComparisonAnyTrue(
            XMVector3GreaterR(vDists, XMVectorNegate(vEpsilon)));
        if (!abForceNoCut) {
          if ((bBody && bLimb) || bOnPlane) {
            XMMATRIX kTransform;
            kTransform.r[0] = apData->Transform[0];
            kTransform.r[1] = apData->Transform[1];
            kTransform.r[2] = apData->Transform[2];
            kTransform.r[3] = DirectX_g_XMIdentityR3;

            XMVECTOR x0 = _mm_mul_ps(_mm_shuffle_ps(vPos0, vPos0, _MM_SHUFFLE(0, 0, 0, 0)), kTransform.r[0]);
            XMVECTOR y0 = _mm_mul_ps(_mm_shuffle_ps(vPos0, vPos0, _MM_SHUFFLE(1, 1, 1, 1)), kTransform.r[1]);
            XMVECTOR z0 = _mm_mul_ps(_mm_shuffle_ps(vPos0, vPos0, _MM_SHUFFLE(2, 2, 2, 2)), kTransform.r[2]);
            XMVECTOR vWorld0 = _mm_add_ps(_mm_add_ps(_mm_add_ps(x0, y0), z0), kTransform.r[3]);
            XMVECTOR vWorld1 = XMVector3Transform(vPos1, kTransform);
            XMVECTOR vWorld2 = XMVector3Transform(vPos2, kTransform);
            apData->BoundsMin = XMVectorMin(XMVectorMin(XMVectorMin(apData->BoundsMin, vWorld0), vWorld1), vWorld2);
            apData->BoundsMax = XMVectorMax(XMVectorMax(XMVectorMax(apData->BoundsMax, vWorld0), vWorld1), vWorld2);

            VertexData vd0;
            BSDismember_VertexData_ctor(&vd0);
            VertexData vd1;
            BSDismember_VertexData_ctor(&vd1);
            VertexData vd2;
            BSDismember_VertexData_ctor(&vd2);
            ExtractVertexData(apData->pVertices, usIndex0, apData->uiVertexDesc,
                          vd0);
            ExtractVertexData(apData->pVertices, usIndex1, apData->uiVertexDesc,
                          vd1);
            ExtractVertexData(apData->pVertices, usIndex2, apData->uiVertexDesc,
                          vd2);
            _mm_store_ss(&vd0.fEyeData, vDist0);
            _mm_store_ss(&vd1.fEyeData, vDist1);
            _mm_store_ss(&vd2.fEyeData, vDist2);
            DoFacePlaneCut(apData->CutPos, apData->CutNormal, vd0, vd1, vd2,
                          apData);
            apData->SetTriFlag(uiTri, 4);
            arbIntersected = true;
          } else if ((bBody && bNearBody) || (bLimb && bNearLimb)) {

            VertexData vd0;
            BSDismember_VertexData_ctor(&vd0);
            VertexData vd1;
            BSDismember_VertexData_ctor(&vd1);
            VertexData vd2;
            BSDismember_VertexData_ctor(&vd2);
            ExtractVertexData(apData->pVertices, usIndex0, apData->uiVertexDesc,
                          vd0);
            ExtractVertexData(apData->pVertices, usIndex1, apData->uiVertexDesc,
                          vd1);
            ExtractVertexData(apData->pVertices, usIndex2, apData->uiVertexDesc,
                          vd2);
            _mm_store_ss(&vd0.fEyeData, vDist0);
            _mm_store_ss(&vd1.fEyeData, vDist1);
            _mm_store_ss(&vd2.fEyeData, vDist2);
            if (bBody && bNearBody)
              StoreTriData(vd0, vd1, vd2, apData, 8);
            else if (bLimb && bNearLimb)
              StoreTriData(vd0, vd1, vd2, apData, 0x10);
          }
        }
      } else
        uiIndex += 3;
      if (bBody) {
        if (!bLimb)
          apData->SetTriFlag(uiTri, 1);
      } else if (bLimb)
        apData->SetTriFlag(uiTri, 2);
      bAnyBody |= bBody;
      bAnyLimb |= bLimb;
      ++uiTri;
    }
  }
  return bAnyBody && !bAnyLimb;
}
}   // namespace ns_BSDismember_ProcessSegmentFaceCut
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("VIRTUAL_PAD16")
#pragma pop_macro("VIRTUAL_PAD4")

// @f4 0x14029a410  shared/tempeffects/BSDismemberUtils.cpp:771
namespace ns_BSDismember_ValidateMeatCapData {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class ScrapHeap;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pScrapHeap(nullptr), pBuffer(nullptr), uiAllocSize(0) {}

    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase constructor and destructor.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

// The engine's dynamic array on the scrap heap.  src: PC_PDB_2019 (BSTArray layout)
template <class T, class Allocator>
class BSTArray {
public:
    BSTArray() { BSTArrayBase_ctor(&base); }
    BSTArray(const BSTArray& aCopy);
    ~BSTArray()
    {
        if (allocator.pBuffer) {
            T* item = Data();
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~T();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    T* Data() const { return static_cast<T*>(allocator.pBuffer); }
    T& operator[](uint32_t auiIndex) const { return Data()[auiIndex]; }

    uint32_t Add(const T& aItem)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.uiAllocSize, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (Data() + index) T(aItem);
        }
        return index;
    }

    Allocator allocator;
    BSTArrayBase base;
};

namespace BSDismember {

// A triangle of the cap and the edges that cut it.  src: PC_PDB_2019 BSDismember::ConnectedTRI
struct ConnectedTRI {
    explicit ConnectedTRI(uint64_t auiTriID) : uiMyTriID(auiTriID), bVisited(false) {}
    ConnectedTRI(const ConnectedTRI& aCopy) : uiMyTriID(aCopy.uiMyTriID), EdgeIndex(aCopy.EdgeIndex), bVisited(aCopy.bVisited) {}

    uint64_t uiMyTriID;
    BSTArray<unsigned int, BSScrapArrayAllocator> EdgeIndex;
    bool bVisited;
};

// A texture coordinate.  src: PC_PDB_2019 NiPoint2
struct NiPoint2 {
    float x;
    float y;
};

// A colour with alpha.  src: PC_PDB_2019 NiColorA
struct NiColorA {
    float r;
    float g;
    float b;
    float a;
};

// The geometry of a dismemberment cap.  src: PC_PDB_2019 BSDismember::MeatCapData
struct MeatCapData {
    // An edge cut by the cap and the triangles that share it.  src: PC_PDB_2019 BSDismember::MeatCapData::EdgeIntersect
    struct EdgeIntersect {
        uint64_t uiTriID[64];
        uint16_t uiEdgeVert0;
        uint16_t uiEdgeVert1;
        uint16_t uiIntersectedVert;
        uint16_t uiNumIntersections;
    };

    NiPoint3 VertexA[2048];
    NiPoint3 NormalA[2048];
    NiPoint3 BinormalA[2048];
    NiPoint3 TangentA[2048];
    NiPoint2 TexCoord0A[2048];
    NiPoint2 TexCoord1A[2048];
    NiColorA ColorA[2048];
    NiColorA SkinBoneWeightsA[2048];
    uint8_t SkinBoneIndicesA[8192];
    float EyeData[2048];
    uint16_t IndexA[6144];
    uint16_t OldToNewIndexArray[6144];
    EdgeIntersect EdgeIntersectA[6144];
    uint16_t ucFlags[2048];
    uint16_t uiIndexCount;
    uint16_t uiVertCount;
    uint16_t OldToNewIndexCount;
    uint32_t EdgeIntersectCount;
};

typedef BSTArray<ConnectedTRI, BSScrapArrayAllocator> ConnectedTRIArray;

// Walks the triangles from one to the next across shared edges.  src: PC_PDB_2019 BSDismember::FindLoopFunctor
struct FindLoopFunctor {
    FindLoopFunctor(ConnectedTRIArray& arConnectivityA, MeatCapData* apMeatCapData)
        : rConnectivityA(arConnectivityA), pMeatCapData(apMeatCapData), LastTri(0xffffffff), Connected(0), bLoopFound(false)
    {
    }

    bool FindLoop(uint64_t auiTriID);

    ConnectedTRIArray& rConnectivityA;
    MeatCapData* pMeatCapData;
    uint64_t LastTri;
    uint32_t Connected;
    bool bLoopFound;
};

inline uint32_t FindTri(const ConnectedTRIArray& arConnectivityA, uint64_t auiTriID)
{
    for (uint32_t i = 0; i < arConnectivityA.base.size; ++i) {
        if (arConnectivityA[i].uiMyTriID == auiTriID) {
            return i;
        }
    }
    return 0xffffffff;
}

bool ValidateMeatCapData(MeatCapData* apMeatCapData);

// Checks that the cut edges of the cap form one closed loop of triangles.  src: PC_PDB_2019 0x14029a410
bool ValidateMeatCapData(MeatCapData* apMeatCapData)
{
    ConnectedTRIArray connectivityA;
    if (apMeatCapData->EdgeIntersectCount > 10) {
        for (uint32_t i = 0; i < apMeatCapData->EdgeIntersectCount; ++i) {
            MeatCapData::EdgeIntersect& edge = apMeatCapData->EdgeIntersectA[i];
            for (uint32_t j = 0; j < edge.uiNumIntersections; ++j) {
                uint64_t triID = edge.uiTriID[j];
                uint32_t index = FindTri(connectivityA, triID);
                if (index == 0xffffffff) {
                    ConnectedTRI tri(triID);
                    tri.EdgeIndex.Add(i);
                    connectivityA.Add(tri);
                } else {
                    connectivityA[index].EdgeIndex.Add(i);
                }
            }
        }
    }
    bool result;
    if (connectivityA.base.size) {
        FindLoopFunctor fl(connectivityA, apMeatCapData);
        if (fl.FindLoop(connectivityA[0].uiMyTriID) && fl.Connected == connectivityA.base.size) {
            result = true;
        } else {
            result = false;
        }
    } else {
        result = false;
    }
    return result;
}

}  // namespace BSDismember
}   // namespace ns_BSDismember_ValidateMeatCapData

// @f4 0x14029ddd0  shared/tempeffects/BSDismemberUtils.cpp:1339
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_BSDismemberUtils_lambda_8f881acc_operator_call {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// src: PDB 1.10.155 0x14029ddd0 (the target)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots and template arguments of the stand-in types; template parameter names are ours; bytes with no member names are gaps named by their offset)
class NiAVObject;
class NiAlphaProperty;
class NiCloningProcess;
class NiControllerManager;
class NiCullingProcess;
class NiGeometry;
class NiLight;
class NiNode;
class NiObjectGroup;
class NiObjectNET;
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class NiUpdateData;
class PerformOpFunc;
class bhkBlendCollisionObject;   // no PDB type record: the class key is not known
class bhkLimitedHingeConstraint;   // no PDB type record: the class key is not known
class bhkNPCollisionObject;
class bhkNiCollisionObject;   // no PDB type record: the class key is not known
class bhkRigidBody;   // no PDB type record: the class key is not known
namespace BSGraphics
{
    class IndexBuffer;
}
template <class T> class BSTSmartPointerIntrusiveRefCount;
class NiExtraDataContainer;
class NiProperty;
class NiTimeController;
namespace BSSkin
{
    class Instance;
}

// src: PDB 1.10.155 (base, the destructor, the constructors, the copy assignment, virtual slots 2 to 39 (overload groups in descending slot order), static members, the size, 0x10)
// src: PDB 1.10.155 (base, the destructor, the constructor, static members, the size, 0x28, gaps named by their offset)
class NiObjectNET : public NiObject
{
public:
    enum CopyType;

protected:
    NiObjectNET();

public:
    virtual ~NiObjectNET();

    static const NiRTTI ms_RTTI;
    static NiObjectNET::CopyType ms_eCopyType;
    static char ms_cAppendCharacter;

    const BSFixedString& GetName() const { return m_kName; }
    NiExtraData* GetExtraData(const BSFixedString& arKey) const;

    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};

// src: PDB 1.10.155 (base, the destructor, the constructor, virtual slots 40 to 57 (overload groups in descending slot order), parameter names, static members, the size, 0x120, gaps named by their offset)
class NiAVObject : public NiObjectNET
{
protected:
    NiAVObject();

public:
    virtual ~NiAVObject();
    virtual void UpdateControllers(NiUpdateData& arData);
    virtual void PerformOp(PerformOpFunc& arOperation);
    virtual void AttachProperty(NiAlphaProperty*);
    virtual void SetMaterialNeedsUpdate(bool);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual void SetAppCulled(bool bAppCulled);
    virtual NiAVObject* GetObjectByName(const BSFixedString& kName);
    virtual void SetSelectiveUpdateFlags(bool& bSelectiveUpdate, bool bSelectiveUpdateTransforms, bool& bRigid);
    virtual void UpdateDownwardPass(NiUpdateData& arData, unsigned int uFlags);
    virtual void UpdateSelectedDownwardPass(NiUpdateData& arData, unsigned int uFlags);
    virtual void UpdateRigidDownwardPass(NiUpdateData& arData, unsigned int uFlags);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData* apData);
    virtual void UpdateTransformAndBounds(NiUpdateData& arData);
    virtual void UpdateTransforms(NiUpdateData& arData);
    virtual void PreAttachUpdate(NiNode* pEventualParent, NiUpdateData& arData);
    virtual void PostAttachUpdate();
    virtual void OnVisible(NiCullingProcess&);

    static const NiRTTI ms_RTTI;
    static const unsigned __int64 APP_CULLED_MASK;
    static const unsigned __int64 SELECTIVE_UPDATE_MASK;
    static const unsigned __int64 SELECTIVE_XFORMS_MASK;
    static const unsigned __int64 SELECTIVE_CONTROLLER_MASK;
    static const unsigned __int64 SELECTIVE_RIGID_MASK;
    static const unsigned __int64 DISPLAY_OBJECT_MASK;
    static const unsigned __int64 DISABLE_SORTING;
    static const unsigned __int64 SELECTIVE_XFORMS_OVERRIDE_MASK;
    static const unsigned __int64 SAVE_EXTERNAL_GEOMDATA;
    static const unsigned __int64 NO_DECALS;
    static const unsigned __int64 ALWAYS_DRAW;
    static const unsigned __int64 MESH_LOD;
    static const unsigned __int64 FIXED_BOUND;
    static const unsigned __int64 TOP_FADENODE;
    static const unsigned __int64 IGNORE_FADE;
    static const unsigned __int64 NO_ANIMSYNC_X;
    static const unsigned __int64 NO_ANIMSYNC_Y;
    static const unsigned __int64 NO_ANIMSYNC_Z;
    static const unsigned __int64 NO_ANIMSYNC_S;
    static const unsigned __int64 SAVE_FLAG_MASK;
    static const unsigned __int64 NO_DISMEMBER;
    static const unsigned __int64 NO_DISMEMBER_VALIDITY;
    static const unsigned __int64 MATERIALS_APPLIED;
    static const unsigned __int64 OLD_MESH_LOD;
    static const unsigned __int64 HIGH_DETAIL;
    static const unsigned __int64 FORCE_UPDATE;
    static const unsigned __int64 PREPROCESSED_NODE;
    static const unsigned __int64 OBJECT_PREPARED_MASK;
    static const unsigned __int64 MANDATORY_UPDATE;
    static const unsigned __int64 SCENEGRAPH_CHANGE;
    static const unsigned __int64 WORLD_BOUND_CHANGE;
    static const unsigned __int64 MESHLOD_LEVEL_CHANGE;
    static const unsigned __int64 MESHLOD_USE_BOUND_SCALE;
    static const unsigned __int64 NEEDS_LIGHTING_UPDATE;
    static const unsigned __int64 NEEDS_CUSTOM_RENDER;
    static const unsigned __int64 INSTANCED;
    static const unsigned __int64 LOD_FADING_OUT;
    static const unsigned __int64 FADED_IN;
    static const unsigned __int64 FORCE_FADEOUT;
    static const unsigned __int64 NOT_VISIBLE;
    static const unsigned __int64 NOT_SHADOW_CASTER;
    static const unsigned __int64 NEEDS_RENDERER_DATA;
    static const unsigned __int64 ACCUMULATED;
    static const unsigned __int64 ALREADY_TRAVERSED;
    static const unsigned __int64 PICK_OFF;
    static const unsigned __int64 TRANS_IS_IDENTITY;
    static const unsigned __int64 HAS_PROPERTY_CONTROLLER;
    static const unsigned __int64 LOCKED_CHILDREN;
    static const unsigned __int64 NO_OCCLUSION;
    static const unsigned __int64 HAS_MOVING_SOUND;
    static const unsigned __int64 FIRST_PERSON_HIRES;
    static const unsigned __int64 DEFERRED_ATTACHES;
    static const unsigned __int64 FORCE_NO_LIGHTING_UPDATE;
    static NiBound NullBoundS;

    NiNode* GetParent() { return m_pkParent; }
    const NiNode* GetParent() const { return m_pkParent; }
    bool QNoDismember() const { return ((m_uFlags.Flags >> 20) & 1) != 0; }

    NiNode* m_pkParent;
    unsigned char unknown030[0xd8];
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;
    unsigned char unknown110[0x10];
};

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}


// src: PDB 1.10.155 (class template over the kit's allocator and base: begin, end and the member template ForEach)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer())); }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size);
    }

    template <class TFunctor>
    BSContainer::ForEachResult ForEach(TFunctor arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (BSTArrayConstIterator<T> iter = begin(), iterEnd = end(); iter != iterEnd; ++iter)
        {
            eResult = arFunctor(*iter);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

// src: PDB 1.10.155 (base, the constructor, the members used, at their offsets, static members, the size, 0xc0, gaps named by their offset)
namespace BSSkin
{
    class Instance : public NiObject
    {
    public:
        Instance();

        static const NiRTTI ms_RTTI;

        BSTArray<NiAVObject const*, BSTArrayHeapAllocator> BoneA;
        BSTArray<NiTransform const*, BSTArrayHeapAllocator> BoneTransA;
        unsigned char unknown040[0x80];
    };
}

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda in FindSkinnedBoneIndex: its captures in their order and its call operator)
class lambda_8f881acc21f704ae5ecdcf7d9954108e
{
public:
    unsigned int operator()(const BSFixedString& arBoneName) const;

    const BSFlattenedBoneTree*& pbonetree;
    BSSkin::Instance*& apSkinInstance;
};

// src: PC_PDB_2019 0x14029df10 (the closure type and its call operator, declared only: the game's instance runs only inside this function)
class BSBoneByTransformFinder
{
public:
    BSContainer::ForEachResult operator()(const NiTransform* const& arTrans) const;

    const BSFlattenedBoneTree*& pbonetree;
    const BSFixedString& arBoneName;
    unsigned int& uiboneindex;
};

// src: PDB 1.10.155 0x14029ddd0 (the lambda's call operator)
unsigned int lambda_8f881acc21f704ae5ecdcf7d9954108e::operator()(const BSFixedString& arBoneName) const
{
    unsigned int uiboneindex = 0;

    if (pbonetree)
    {
        BSBoneByTransformFinder finder = { pbonetree, arBoneName, uiboneindex };
        apSkinInstance->BoneTransA.ForEach(finder);
    }
    else
    {
        for (const NiAVObject* pBone : apSkinInstance->BoneA)
        {
            if (pBone && pBone->GetName().pData == arBoneName.pData)
                break;

            ++uiboneindex;
        }
    }

    return uiboneindex != apSkinInstance->BoneTransA.size ? uiboneindex : 0xffffffff;
}
}   // namespace ns_BSDismemberUtils_lambda_8f881acc_operator_call
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x14029df10  shared/tempeffects/BSDismemberUtils.cpp:1345
namespace ns_BSDismemberUtils_lambda_2964c14f_operator_call {
// Private stand-ins for the Gamebryo types this functor touches (Q5: the shared headers do not define them).

namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

class BSFixedString
{
public:
    BSFixedString(const char* apText) throw();

    bool operator==(const BSFixedString& arOther) const
    {
        return pData == arOther.pData;
    }
    bool operator!=(const BSFixedString& arOther) const
    {
        return pData != arOther.pData;
    }

    const void* pData;
};


// Gamebryo's reference-counting pointer (after CommonLibF4 NiSmartPointer.h).
template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};


class NiAVObject : public NiRefObject
{
public:
    BSFixedString kName;    // 0x10
};

class BSFlattenedBoneRef;

// src: PC_PDB_2019 B 0x142e14e38
class BSFlattenedBoneTree : public NiAVObject
{
public:
    struct FlattenedBone
    {
        unsigned char ucUnknown00[0x90];
        BSFixedString kName;    // 0x90
        unsigned char ucUnknown98[8];
    };

    // src: PC_PDB_2019 0x141ba13a0: the transform is passed as a const pointer by value.
    static bool GetBoneByTransform(const NiAVObject* apObject, const NiTransform* const apTrans, BSFlattenedBoneRef& arRef);

    unsigned char ucUnknown18[0x148 - 0x18];
    FlattenedBone* pBoneA;    // 0x148
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern char str_empty[];
extern "C" void atexit_BSFixedString_QEmptyString_empty();

// src: PC_PDB_2019 0x143848bf0: a bone found in a flattened tree, or nothing with the -1 index.
class BSFlattenedBoneRef
{
public:
    BSFlattenedBoneRef(NiAVObject* apObject, int aiBone) : spBaseObj(apObject), iBone(aiBone)
    {
    }

    // src: PC_PDB_2019 0x1402a1640: the indexed bone's name when there is one, else the base object's name, else the
    // process-wide empty string, which is constructed on the first call.
    const BSFixedString& GetName() const
    {
        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
        {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            new (&BSFixedString_QEmptyString_empty) BSFixedString(str_empty);
            atexit(atexit_BSFixedString_QEmptyString_empty);
        }
        if (!spBaseObj.m_pObject)
            return BSFixedString_QEmptyString_empty;
        if (iBone >= 0)
            return ((BSFlattenedBoneTree*)spBaseObj.m_pObject)->pBoneA[iBone].kName;
        return spBaseObj.m_pObject->kName;
    }

    NiPointer<NiAVObject> spBaseObj;
    int iBone;
};

// The visitor a BSTArray<NiTransform const*, BSTArrayHeapAllocator>::ForEach runs over a dismemberment's transforms
// (src: PC_PDB_2019 0x14029e760): it looks the bone that owns the transform up, and stops at the first one named like
// the captured name, counting the transforms of every other bone.
struct BSBoneByTransformFinder
{
    const NiAVObject** ppObject;
    const BSFixedString* pName;
    int* piNotFound;

    BSContainer::ForEachResult operator()(const NiTransform* const& arTrans) const;
};

// src: PC_PDB_2019 0x14029df10
BSContainer::ForEachResult BSBoneByTransformFinder::operator()(const NiTransform* const& arTrans) const
{
    BSContainer::ForEachResult eResult = BSContainer::kStop;
    BSFlattenedBoneRef kRef(0, -1);
    BSFlattenedBoneTree::GetBoneByTransform(*ppObject, arTrans, kRef);
    if (!kRef.spBaseObj.m_pObject || kRef.GetName() != *pName)
    {
        eResult = BSContainer::kContinue;
        ++*piNotFound;
    }
    return eResult;
}
}   // namespace ns_BSDismemberUtils_lambda_2964c14f_operator_call

// @f4 0x1402a0a70  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSDismember_ConnectedTRI_BSScrapArrayAllocator_Add {
// Appends a copy of an entry to a scrap-heap array and returns its index.

// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // src: PC_PDB_2019 0x14029f6b0
    BSTArray(const BSTArray& other);
};

// One entry of the array: a key, a list of ids and a flag.
struct Unknown_Entry {
    uint64_t key;
    BSTArray<uint32_t, BSScrapArrayAllocator> ids;
    bool flag;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

class Unknown_Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t push_back(const Unknown_Entry& value);
};

uint32_t Unknown_Array::push_back(const Unknown_Entry& aValue)
{
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown_Entry));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xFFFFFFFF) {
        new (static_cast<Unknown_Entry*>(data) + index) Unknown_Entry(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSDismember_ConnectedTRI_BSScrapArrayAllocator_Add

// @f4 0x1402a1460  shared/tempeffects/BSDismemberUtils.cpp:697
namespace ns_BSDismember_FindLoopFunctor_FindLoop {
// src: PC_PDB_2019 0x1402a1460 (the target)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names are ours; bytes with no member names are gaps named by their offset)


// src: PDB 1.10.155 (class template, member, the destructor, the comparison, the dereference and the increment)
template <class T>
class BSTArrayIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    ~BSTArrayIterator() {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayIterator(T* apItem) : pCurrent(apItem) {}

    T* pCurrent;
};

// src: PDB 1.10.155 (class template over the kit's allocator and base: begin and end; the const overloads are declared only)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayConstIterator<T> begin() const;
    BSTArrayConstIterator<T> end() const;

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }
};

// src: PDB 1.10.155 (the class template, base, the size, 0x20)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray(const BSScrapArray<T>& aCopy);
    BSScrapArray(unsigned int auiReserveSize, unsigned int auiInitialSize);
    BSScrapArray(unsigned int auiReserveSize);
    BSScrapArray();
};

namespace BSDismember
{
    struct ConnectedTRI;
    struct MeatCapData;
}

// src: PDB 1.10.155 (the destructor, the constructor, members at their offsets, the size, 0x347010, gaps named by their offset)
namespace BSDismember
{
    struct MeatCapData
    {
        // src: PDB 1.10.155 (the destructor, the constructor, members at their offsets, the size, 0x208)
        struct EdgeIntersect
        {
            EdgeIntersect();
            ~EdgeIntersect();

            unsigned __int64 uiTriID[64];
            unsigned short uiEdgeVert0;
            unsigned short uiEdgeVert1;
            unsigned short uiIntersectedVert;
            unsigned short uiNumIntersections;
        };

        MeatCapData();
        ~MeatCapData();

        unsigned char unknown000[0x3a000];
        BSDismember::MeatCapData::EdgeIntersect EdgeIntersectA[6144];
        unsigned char unknown346000[0x1010];
    };
}

// src: PDB 1.10.155 (the destructor, the constructor, parameter names, members at their offsets, the size, 0x30)
namespace BSDismember
{
    struct ConnectedTRI
    {
        ConnectedTRI(unsigned __int64 auiTriID);
        ~ConnectedTRI();

        unsigned __int64 uiMyTriID;
        BSScrapArray<unsigned int> EdgeIndex;
        bool bVisited;
    };
}

// src: PDB 1.10.155 (the constructor, methods operator=, members at their offsets, the size, 0x20)
namespace BSDismember
{
    class FindLoopFunctor
    {
    public:
        FindLoopFunctor(BSScrapArray<BSDismember::ConnectedTRI>& arConnectivityA, BSDismember::MeatCapData* apMeatCapData);
        BSDismember::FindLoopFunctor& operator=(const BSDismember::FindLoopFunctor&);

        bool FindLoop(unsigned __int64 aTriID);
        unsigned int QConnected() const;

        BSScrapArray<BSDismember::ConnectedTRI>& rConnectivityA;
        BSDismember::MeatCapData* pMeatCapData;
        unsigned __int64 LastTri;
        unsigned int Connected;
        bool bLoopFound;
    };
}

// src: PC_PDB_2019 0x1402a1460 (FindLoop and its parameter)
bool BSDismember::FindLoopFunctor::FindLoop(unsigned __int64 aTriID)
{
    if (!bLoopFound)
    {
        for (BSDismember::ConnectedTRI& rConnectivityTri : rConnectivityA)
        {
            if (rConnectivityTri.uiMyTriID == aTriID)
            {
                if (!rConnectivityTri.bVisited)
                {
                    for (unsigned int uiEdgeIndex : rConnectivityTri.EdgeIndex)
                    {
                        for (unsigned int uiIntersect = 0;
                             uiIntersect < pMeatCapData->EdgeIntersectA[uiEdgeIndex].uiNumIntersections;
                             ++uiIntersect)
                        {
                            unsigned __int64 uiNextTriID = pMeatCapData->EdgeIntersectA[uiEdgeIndex].uiTriID[uiIntersect];

                            if (uiNextTriID != LastTri && uiNextTriID != aTriID)
                            {
                                if (!rConnectivityTri.bVisited)
                                {
                                    rConnectivityTri.bVisited = true;
                                    ++Connected;
                                    LastTri = aTriID;
                                }

                                bLoopFound = FindLoop(uiNextTriID);
                            }

                            if (bLoopFound)
                                break;
                        }

                        if (bLoopFound)
                            break;
                    }
                }
                else
                {
                    bLoopFound = true;
                }

                break;
            }
        }
    }

    return bLoopFound;
}
}   // namespace ns_BSDismember_FindLoopFunctor_FindLoop
