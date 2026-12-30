#include "f4_common.h"
#include "MemoryManager.h"
#include <emmintrin.h>
#include "types/ScrapHeap.h"
#include "NiPoint3.h"
typedef __m128 XMVECTOR;
struct XMMATRIX {
  XMVECTOR r[4];
  XMMATRIX() {}
  XMMATRIX(const XMMATRIX &M) {
    r[0] = M.r[0];
    r[1] = M.r[1];
    r[2] = M.r[2];
    r[3] = M.r[3];
  }
  XMMATRIX &operator=(const XMMATRIX &M) {
    r[0] = M.r[0];
    r[1] = M.r[1];
    r[2] = M.r[2];
    r[3] = M.r[3];
    return *this;
  }
};
struct XMHALF4 {
  unsigned short x, y, z, w;
};

inline XMMATRIX XMMatrixTranspose4(XMVECTOR r0, XMVECTOR r1, XMVECTOR r2, XMVECTOR r3) {
  XMVECTOR temp1 = _mm_shuffle_ps(r0, r1, 0x44);
  XMVECTOR temp3 = _mm_shuffle_ps(r0, r1, 0xee);
  XMVECTOR temp2 = _mm_shuffle_ps(r2, r3, 0x44);
  XMVECTOR temp4 = _mm_shuffle_ps(r2, r3, 0xee);
  XMMATRIX result;
  result.r[0] = _mm_shuffle_ps(temp1, temp2, 0x88);
  result.r[1] = _mm_shuffle_ps(temp1, temp2, 0xdd);
  result.r[2] = _mm_shuffle_ps(temp3, temp4, 0x88);
  result.r[3] = _mm_shuffle_ps(temp3, temp4, 0xdd);
  return result;
}
inline XMMATRIX XMMatrixTranspose(const XMMATRIX &m) {
  return XMMatrixTranspose4(m.r[0], m.r[1], m.r[2], m.r[3]);
}
inline XMMATRIX XMMatrixMultiply(const XMMATRIX &M1, const XMMATRIX &M2) {
  XMMATRIX mResult;
  XMVECTOR vW = M1.r[0];
  XMVECTOR vX = _mm_shuffle_ps(vW, vW, 0x00);
  XMVECTOR vY = _mm_shuffle_ps(vW, vW, 0x55);
  XMVECTOR vZ = _mm_shuffle_ps(vW, vW, 0xaa);
  vW = _mm_shuffle_ps(vW, vW, 0xff);
  vX = _mm_mul_ps(vX, M2.r[0]);
  vY = _mm_mul_ps(vY, M2.r[1]);
  vZ = _mm_mul_ps(vZ, M2.r[2]);
  vW = _mm_mul_ps(vW, M2.r[3]);
  vX = _mm_add_ps(vX, vZ);
  vY = _mm_add_ps(vY, vW);
  vX = _mm_add_ps(vX, vY);
  mResult.r[0] = vX;
  vW = M1.r[1];
  vX = _mm_shuffle_ps(vW, vW, 0x00);
  vY = _mm_shuffle_ps(vW, vW, 0x55);
  vZ = _mm_shuffle_ps(vW, vW, 0xaa);
  vW = _mm_shuffle_ps(vW, vW, 0xff);
  vX = _mm_mul_ps(vX, M2.r[0]);
  vY = _mm_mul_ps(vY, M2.r[1]);
  vZ = _mm_mul_ps(vZ, M2.r[2]);
  vW = _mm_mul_ps(vW, M2.r[3]);
  vX = _mm_add_ps(vX, vZ);
  vY = _mm_add_ps(vY, vW);
  vX = _mm_add_ps(vX, vY);
  mResult.r[1] = vX;
  vW = M1.r[2];
  vX = _mm_shuffle_ps(vW, vW, 0x00);
  vY = _mm_shuffle_ps(vW, vW, 0x55);
  vZ = _mm_shuffle_ps(vW, vW, 0xaa);
  vW = _mm_shuffle_ps(vW, vW, 0xff);
  vX = _mm_mul_ps(vX, M2.r[0]);
  vY = _mm_mul_ps(vY, M2.r[1]);
  vZ = _mm_mul_ps(vZ, M2.r[2]);
  vW = _mm_mul_ps(vW, M2.r[3]);
  vX = _mm_add_ps(vX, vZ);
  vY = _mm_add_ps(vY, vW);
  vX = _mm_add_ps(vX, vY);
  mResult.r[2] = vX;
  vW = M1.r[3];
  vX = _mm_shuffle_ps(vW, vW, 0x00);
  vY = _mm_shuffle_ps(vW, vW, 0x55);
  vZ = _mm_shuffle_ps(vW, vW, 0xaa);
  vW = _mm_shuffle_ps(vW, vW, 0xff);
  vX = _mm_mul_ps(vX, M2.r[0]);
  vY = _mm_mul_ps(vY, M2.r[1]);
  vZ = _mm_mul_ps(vZ, M2.r[2]);
  vW = _mm_mul_ps(vW, M2.r[3]);
  vX = _mm_add_ps(vX, vZ);
  vY = _mm_add_ps(vY, vW);
  vX = _mm_add_ps(vX, vY);
  mResult.r[3] = vX;
  return mResult;
}
inline XMMATRIX XMMatrixMultiplyTranspose(const XMMATRIX &m1,
                                          const XMMATRIX &m2) {
  return XMMatrixTranspose(XMMatrixMultiply(m1, m2));
}
extern const XMVECTOR DirectX_g_XMSelect1110, DirectX_g_XMIdentityR3;
extern const XMVECTOR DirectX_g_XMIdentityR0, DirectX_g_XMIdentityR1, DirectX_g_XMIdentityR2;
extern const XMVECTOR x0y0z0w1C_BSGraphicsUtility;
inline XMMATRIX XMMatrixTranslationFromVector(XMVECTOR position) {
  XMMATRIX offset;
  offset.r[0] = DirectX_g_XMIdentityR0;
  offset.r[1] = DirectX_g_XMIdentityR1;
  offset.r[2] = DirectX_g_XMIdentityR2;
  offset.r[3] = _mm_or_ps(_mm_and_ps(DirectX_g_XMSelect1110, position),
                          _mm_andnot_ps(DirectX_g_XMSelect1110, DirectX_g_XMIdentityR3));
  return offset;
}
inline XMVECTOR XMLoadFloat3(const NiPoint3 *pSource) {
  XMVECTOR x = _mm_load_ss(&pSource->x);
  XMVECTOR y = _mm_load_ss(&pSource->y);
  XMVECTOR z = _mm_load_ss(&pSource->z);
  XMVECTOR xy = _mm_unpacklo_ps(x, y);
  return _mm_movelh_ps(xy, z);
}
inline float XMConvertHalfToFloat(unsigned short Value) {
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
  unsigned Result =
      ((Value & 0x8000) << 16) | ((Exponent + 112) << 23) | (Mantissa << 13);
  return reinterpret_cast<float *>(&Result)[0];
}
union XMVECTORF32 {
  float f[4];
  XMVECTOR v;
};
inline XMVECTOR XMLoadHalf4(const XMHALF4 *pSource) {
  XMVECTORF32 vResult = {
      XMConvertHalfToFloat(pSource->x), XMConvertHalfToFloat(pSource->y),
      XMConvertHalfToFloat(pSource->z), XMConvertHalfToFloat(pSource->w)};
  return vResult.v;
}
inline XMVECTOR XMVectorSetW(XMVECTOR V, float w) {
  XMVECTOR vResult = _mm_shuffle_ps(V, V, 0x27);
  XMVECTOR vTemp = _mm_set_ss(w);
  vResult = _mm_move_ss(vResult, vTemp);
  vResult = _mm_shuffle_ps(vResult, vResult, 0x27);
  return vResult;
}
inline XMVECTOR XMVector4Dot(XMVECTOR V1, XMVECTOR V2) {
  XMVECTOR vTemp2 = V2;
  XMVECTOR vTemp = _mm_mul_ps(V1, vTemp2);
  vTemp2 = _mm_shuffle_ps(vTemp2, vTemp, 0x40);
  vTemp2 = _mm_add_ps(vTemp2, vTemp);
  vTemp = _mm_shuffle_ps(vTemp, vTemp2, 0x30);
  vTemp = _mm_add_ps(vTemp, vTemp2);
  return _mm_shuffle_ps(vTemp, vTemp, 0xaa);
}
inline XMVECTOR XMVectorPermuteMask(XMVECTOR V1, XMVECTOR V2,
                                    XMVECTOR selectMask) {
  XMVECTOR shuffled1 = _mm_shuffle_ps(V1, V1, 0xe4);
  XMVECTOR shuffled2 = _mm_shuffle_ps(V2, V2, 0xe4);
  XMVECTOR masked1 = _mm_andnot_ps(selectMask, shuffled1);
  XMVECTOR masked2 = _mm_and_ps(selectMask, shuffled2);
  return _mm_or_ps(masked1, masked2);
}
extern const XMVECTOR DirectX_Internal_PermuteHelper_228_0_1_1_0_Permute_selectMask, DirectX_Internal_PermuteHelper_228_0_0_1_0_Permute_selectMask, DirectX_Internal_PermuteHelper_228_0_0_0_1_Permute_selectMask;
extern const XMVECTOR DirectX_g_XMOne, xmm_40000000400000004000000040000000, xmm_3f8000003f8000003f8000003f800000;
extern const XMVECTOR DirectX_g_XMInfinity, DirectX_g_XMQNaN;
inline XMVECTOR XMVector3Normalize(XMVECTOR V) {
  XMVECTOR vLengthSq = _mm_mul_ps(V, V);
  XMVECTOR vTemp = _mm_shuffle_ps(vLengthSq, vLengthSq, 0x99);
  vLengthSq = _mm_add_ss(vLengthSq, vTemp);
  vTemp = _mm_shuffle_ps(vTemp, vTemp, 0x55);
  vLengthSq = _mm_add_ss(vLengthSq, vTemp);
  vLengthSq = _mm_shuffle_ps(vLengthSq, vLengthSq, 0);
  XMVECTOR vResult = _mm_sqrt_ps(vLengthSq);
  XMVECTOR vZeroMask = _mm_setzero_ps();
  vZeroMask = _mm_cmpneq_ps(vZeroMask, vResult);
  vLengthSq = _mm_cmpneq_ps(vLengthSq, DirectX_g_XMInfinity);
  vResult = _mm_div_ps(V, vResult);
  vResult = _mm_and_ps(vResult, vZeroMask);
  XMVECTOR vTemp1 = _mm_andnot_ps(vLengthSq, DirectX_g_XMQNaN);
  XMVECTOR vTemp2 = _mm_and_ps(vResult, vLengthSq);
  vResult = _mm_or_ps(vTemp1, vTemp2);
  return vResult;
}
inline XMVECTOR XMVector3TransformNormal(XMVECTOR V, const XMMATRIX &M) {
  XMVECTOR vResult = _mm_shuffle_ps(V, V, 0);
  vResult = _mm_mul_ps(vResult, M.r[0]);
  XMVECTOR vTemp = _mm_shuffle_ps(V, V, 0x55);
  vTemp = _mm_mul_ps(vTemp, M.r[1]);
  vResult = _mm_add_ps(vResult, vTemp);
  vTemp = _mm_shuffle_ps(V, V, 0xaa);
  vTemp = _mm_mul_ps(vTemp, M.r[2]);
  vResult = _mm_add_ps(vResult, vTemp);
  return vResult;
}

class BSDynamicTriShape;
class BSTriShape;
class BSGeometry;
namespace BSGraphics {
namespace Utility {
void CalculateBoneMatrices(const BSGeometry &arGeometry);
}
} // namespace BSGraphics

struct Instance {
  unsigned __int64 unk00;
  unsigned __int64 unk08;
  unsigned __int64 BoneA_pBuffer;
  unsigned __int64 unk18;
  unsigned __int64 unk20;
  unsigned __int64 BoneTransA_pBuffer;
  unsigned __int64 unk30;
  unsigned BoneTransA_iSize;
  unsigned unk3c;
  unsigned __int64 spBoneData;
  unsigned __int64 pRootParent;
  unsigned __int64 pScaleA;
  unsigned __int64 ProcessingBonesLock;
  unsigned __int64 unk60;
  unsigned __int64 unk68;
  unsigned __int64 unk70;
  unsigned __int64 unk78;
  unsigned __int64 unk80;
  unsigned __int64 unk88;
  unsigned __int64 unk90;
  unsigned __int64 unk98;
  float *pvBoneMatrices;
};
class BSGeometry {
public:
  virtual ~BSGeometry();
  virtual void unknownVirtual008();
  virtual void unknownVirtual010();
  virtual void unknownVirtual018();
  virtual void unknownVirtual020();
  virtual void unknownVirtual028();
  virtual void unknownVirtual030();
  virtual void unknownVirtual038();
  virtual void unknownVirtual040();
  virtual void unknownVirtual048();
  virtual void unknownVirtual050();
  virtual BSDynamicTriShape *IsDynamicTriShape();
  unsigned __int64 unk08;
  unsigned __int64 m_kName_pData;
  unsigned __int64 m_spControllers_m_pObject;
  unsigned __int64 pExtra;
  unsigned __int64 m_pkParent;
  unsigned __int64 unk30;
  unsigned __int64 unk38;
  unsigned __int64 unk40;
  unsigned __int64 unk48;
  unsigned __int64 unk50;
  unsigned __int64 unk58;
  unsigned __int64 unk60;
  unsigned __int64 unk68;
  unsigned __int64 unk70;
  unsigned __int64 unk78;
  unsigned __int64 unk80;
  unsigned __int64 unk88;
  unsigned __int64 unk90;
  unsigned __int64 unk98;
  NiPoint3 worldTranslate;
  float worldScale;
  unsigned __int64 unk0xb0;
  unsigned __int64 unkb8;
  unsigned __int64 unkc0;
  unsigned __int64 unkc8;
  unsigned __int64 unkd0;
  unsigned __int64 unkd8;
  unsigned __int64 unke0;
  unsigned __int64 unke8;
  unsigned __int64 unkf0;
  unsigned __int64 unkf8;
  unsigned __int64 m_spCollisionObject_m_pObject;
  unsigned __int64 m_uFlags_Flags;
  unsigned __int64 uiUserData;
  unsigned __int64 unk118;
  unsigned __int64 unk120;
  unsigned __int64 unk128;
  unsigned __int64 unk130;
  unsigned __int64 unk138;
  Instance *skin;
  void *rendererData;
  unsigned __int64 vertexDesc;
  unsigned char type;
  unsigned __int64 GetVertexDesc() const;
};
class BSTriShape : public BSGeometry {
public:
  unsigned numTriangles;
  unsigned short numVertices;
};
class BSDynamicTriShape : public BSTriShape {
public:
  void UnlockDynamicData();
};
const void *BSDynamicTriShape_LockDynamicDataForRead(BSDynamicTriShape *apShape);
namespace BSGraphics {
class TriShapeDataAccess {
public:
  void *pQuery;
  void *pBuffer;
  void *pVB;
  void *pIB;
  unsigned int uiVBSize;
  void *pData;
  unsigned short *pIndices;
};
class Renderer {
public:
  void ReleaseTriShapeDataAccess(TriShapeDataAccess *apAccess);
};
extern Renderer gRenderer;
} // namespace BSGraphics
extern BSGraphics::TriShapeDataAccess *BSGraphics_Renderer_GetTriShapeDataAccess_TriShape(BSGraphics::Renderer *,
                                                     void *, bool);
extern BSGraphics::TriShapeDataAccess *BSGraphics_Renderer_GetDynamicTriShapeStaticDataAccess(BSGraphics::Renderer *,
                                                     void *, bool);

namespace BSGraphics {
namespace Utility {
// src: PC_PDB_2019 0x141d2a9d0
void ApplySkinningToGeometry(BSTriShape *apTriShape, XMVECTOR *apVerticesOut,
                             XMVECTOR *apNormalsOut,
                             TriShapeDataAccess *apTriShapeDataAccess) {
  Instance *skin = apTriShape->skin;
  if (!skin || !apVerticesOut)
    return;
  const unsigned __int64 &desc = apTriShape->vertexDesc;
  unsigned weightOffset = (unsigned)(desc >> 26) & 60;
  unsigned normalOffset = (unsigned)(desc >> 14) & 60;
  BSDynamicTriShape *dynamicShape =
      apTriShape->IsDynamicTriShape();
  unsigned vertexStride = (unsigned)(apTriShape->GetVertexDesc() << 2) & 60;
  unsigned positionStride = vertexStride;
  if (dynamicShape)
    positionStride =
        static_cast<unsigned>((apTriShape->vertexDesc & 0xf0) >> 2);
  TriShapeDataAccess *acquired =
      apTriShapeDataAccess ? apTriShapeDataAccess
      : apTriShape->type != 4
          ? BSGraphics_Renderer_GetTriShapeDataAccess_TriShape(&gRenderer, apTriShape->rendererData, true)
          : BSGraphics_Renderer_GetDynamicTriShapeStaticDataAccess(&gRenderer, apTriShape->rendererData, true);
  TriShapeDataAccess *access = acquired;
  const unsigned char *positions =
      dynamicShape
          ? static_cast<const unsigned char *>(BSDynamicTriShape_LockDynamicDataForRead(dynamicShape))
          : static_cast<const unsigned char *>(acquired->pData);
  const unsigned char *weights = static_cast<const unsigned char *>(access->pData) + weightOffset;
  const unsigned char *normals = positions + normalOffset;
  CalculateBoneMatrices(*apTriShape);
  const float *matrices = skin->pvBoneMatrices;
  unsigned numBones = skin->BoneTransA_iSize;
  ScrapHeap *heap = MemoryManager::Instance().GetThreadScrapHeap();
  XMMATRIX *boneTransforms = static_cast<XMMATRIX *>(
      heap->Allocate(sizeof(XMMATRIX) * numBones, 8));
  for (unsigned i = 0; i < numBones; ++i) {
    XMMATRIX kbonetransf;
    kbonetransf.r[0] = _mm_load_ps(matrices + i * 12);
    kbonetransf.r[1] = _mm_load_ps(matrices + i * 12 + 4);
    kbonetransf.r[2] = _mm_load_ps(matrices + i * 12 + 8);
    kbonetransf.r[3] = x0y0z0w1C_BSGraphicsUtility;
    kbonetransf = XMMatrixTranspose(kbonetransf);
    XMVECTOR position = XMLoadFloat3(&apTriShape->worldTranslate);
    XMMATRIX offset =
        XMMatrixTranslationFromVector(_mm_sub_ps(_mm_setzero_ps(), position));
    boneTransforms[i] = XMMatrixMultiplyTranspose(kbonetransf, offset);
  }
  unsigned numVertices = apTriShape->numVertices;
  for (unsigned v = 0; v < numVertices; ++v) {
    // The vertex buffers are walked by the byte strides from the vertex descriptor.
    unsigned positionOffset = v * positionStride;
    unsigned vertexOffset = v * vertexStride;
    XMMATRIX skinMatrix;
    skinMatrix.r[0] = _mm_setzero_ps();
    skinMatrix.r[1] = _mm_setzero_ps();
    skinMatrix.r[2] = _mm_setzero_ps();
    XMVECTOR vPosition =
        XMVectorSetW(XMLoadHalf4(reinterpret_cast<const XMHALF4 *>(
                         positions + positionOffset)),
                     1.0f);
    XMVECTOR vboneWeights =
        XMLoadHalf4(reinterpret_cast<const XMHALF4 *>(weights + vertexOffset));
    const unsigned char *boneIndices = weights + (v * vertexStride) + 8;
    float weightSum = 0.0f;
    for (unsigned j = 0; j < 4; ++j) {
      int bone = boneIndices[j];
      float weight;
      if (j != 3) {
        weight = vboneWeights.m128_f32[j];
        weightSum += weight;
      } else {
        weight = 1.0f - weightSum;
      }
      XMVECTOR vWeight = _mm_set_ps1(weight);
      if (weight > 0.0f) {
        skinMatrix.r[0] = _mm_add_ps(
            skinMatrix.r[0], _mm_mul_ps(vWeight, boneTransforms[bone].r[0]));
        skinMatrix.r[1] = _mm_add_ps(
            skinMatrix.r[1], _mm_mul_ps(vWeight, boneTransforms[bone].r[1]));
        skinMatrix.r[2] = _mm_add_ps(
            skinMatrix.r[2], _mm_mul_ps(vWeight, boneTransforms[bone].r[2]));
      }
    }
    XMVECTOR vResult = XMVector4Dot(vPosition, skinMatrix.r[0]);
    vResult = XMVectorPermuteMask(
        vResult, XMVector4Dot(vPosition, skinMatrix.r[1]), DirectX_Internal_PermuteHelper_228_0_1_1_0_Permute_selectMask);
    vResult = XMVectorPermuteMask(
        vResult, XMVector4Dot(vPosition, skinMatrix.r[2]), DirectX_Internal_PermuteHelper_228_0_0_1_0_Permute_selectMask);
    vResult = XMVectorPermuteMask(vResult, _mm_setzero_ps(), DirectX_Internal_PermuteHelper_228_0_0_0_1_Permute_selectMask);
    apVerticesOut[v] = vResult;
    if (apNormalsOut) {
      unsigned packed =
          *reinterpret_cast<const unsigned *>(normals + vertexOffset);
      const unsigned char *pb =
          reinterpret_cast<const unsigned char *>(&packed);
      XMVECTOR vNormal = _mm_mul_ps(
          _mm_div_ps(DirectX_g_XMOne, _mm_set_ps1(255.0f)),
          _mm_set_ps((float)pb[3], (float)pb[2], (float)pb[1], (float)pb[0]));
      vNormal = _mm_sub_ps(_mm_mul_ps(vNormal, xmm_40000000400000004000000040000000), xmm_3f8000003f8000003f8000003f800000);
      apNormalsOut[v] =
          XMVector3Normalize(XMVector3TransformNormal(vNormal, skinMatrix));
    }
  }
  if (dynamicShape)
    dynamicShape->UnlockDynamicData();
  heap->Deallocate(boneTransforms);
  if (!apTriShapeDataAccess)
    gRenderer.ReleaseTriShapeDataAccess(access);
}
} // namespace Utility
} // namespace BSGraphics
