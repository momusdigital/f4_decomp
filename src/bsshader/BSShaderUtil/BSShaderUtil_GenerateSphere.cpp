#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <math.h>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "NiPoint2.h"
#include "NiPointer.h"

// The engine's global operators route every heap allocation through the memory manager (no shared header has them yet).
inline void *operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
inline void *operator new[](size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
inline void operator delete(void *pMem) { MemoryManager::Instance().Deallocate(pMem, false); }
inline void operator delete[](void *pMem) { MemoryManager::Instance().Deallocate(pMem, false); }

class NiColorA {
public:
  NiColorA(float fR = 0.0f, float fG = 0.0f, float fB = 0.0f, float fA = 0.0f) : r(fR), g(fG), b(fB), a(fA) {}
  float r, g, b, a;
};
class NiRTTI;
class NiStream;
class NiCloningProcess;
class NiUpdateData;
class NiAVObject;
class NiNode;
class NiAlphaProperty;
class BSGeometry;


// Virtual slots in vftable order. Parameter and return types of classes this file does not model are void * (same code).
class NiObject : public NiRefObject {
public:
  virtual const NiRTTI *GetRTTI() const;
  virtual const NiNode *IsNode() const;
  virtual NiNode *IsNode();
  virtual void *IsSwitchNode();
  virtual void *IsFadeNode();
  virtual void *IsMultiBoundNode();
  virtual BSGeometry *IsGeometry();
  virtual void *IsTriStrips();
  virtual void *IsTriShape();
  virtual void *IsDynamicTriShape();
  virtual void *IsSegmentedTriShape();
  virtual void *IsSubIndexTriShape();
  virtual void *IsNiGeometry();
  virtual void *IsNiTriBasedGeom();
  virtual void *IsNiTriShape();
  virtual void *IsParticlesGeom();
  virtual void *IsParticleSystem();
  virtual void *IsLinesGeom();
  virtual void *IsLight();
  virtual void *IsBhkNiCollisionObject();
  virtual void *IsBhkBlendCollisionObject();
  virtual void *IsBhkRigidBody() const;
  virtual void *IsBhkLimitedHingeConstraint();
  virtual void *IsbhkNPCollisionObject();
  virtual NiObject *CreateClone(NiCloningProcess &kCloning);
  virtual void LoadBinary(NiStream &kStream);
  virtual void LinkObject(NiStream &kStream);
  virtual bool RegisterStreamables(NiStream &kStream);
  virtual void SaveBinary(NiStream &kStream);
  virtual bool IsEqual(NiObject *pkObject);
  virtual void ProcessClone(NiCloningProcess &kCloning);
  virtual unsigned int GetBlockAllocationSize() const;
  virtual void PostLinkObject(NiStream &kStream);
  virtual const NiRTTI *GetStreamableRTTI() const;
  virtual void SetGroup(void *pkGroup);
  virtual void *GetGroup() const;
  virtual void *IsNiControllerManager();
  virtual void unresolved_vfunc_39();
  NiObject *Clone(NiCloningProcess &kCloning);
};

class NiTimeController;
class NiExtraDataContainer;
class NiObjectNET : public NiObject {
protected:
  NiObjectNET();
public:
  const char *m_kName;
  NiTimeController* m_spControllers;
  NiExtraDataContainer* pExtra;
};

class NiProperty : public NiObjectNET {
public:
  // The shared NiRefObject declares DeleteThis protected; the property pointer below releases through it.
  friend class NiPointer<NiProperty>;
  NiProperty() {}
  virtual int Type() const;
  virtual void Update(NiUpdateData &UpdateData);
};

class NiShadeProperty : public NiProperty {
public:
  virtual bool SetupGeometry(BSGeometry *pGeom);
};

class BSShaderProperty : public NiShadeProperty {
public:
  void SetFlag(unsigned int aiFlag, bool abSetFlag);
  unsigned char pad_0028[0x88 - 0x28];
};

class BSEffectShaderProperty : public BSShaderProperty {
public:
  BSEffectShaderProperty();
};

template <class T, class Owner> class NiTFlags {
public:
  NiTFlags(T uFlags) : m_uFlags(uFlags) {}
  void SetBit(bool bVal, T uMask) {
    if (bVal)
      m_uFlags |= uMask;
    else
      m_uFlags &= ~uMask;
  }
  void SetField(T uVal, T uMask, T uPos) { m_uFlags = (m_uFlags & ~uMask) | (uVal << uPos); }
  T m_uFlags;
};

class NiAlphaProperty : public NiProperty {
public:
  enum AlphaFunction { ALPHA_SRCALPHA = 6, ALPHA_INVSRCALPHA = 7 };
  NiAlphaProperty() : m_uFlags(0xec), m_ucAlphaTestRef(0) {}
  virtual int Type() const;
  void SetAlphaBlending(bool bAlpha) { m_uFlags.SetBit(bAlpha, 0x0001); }
  void SetSrcBlendMode(AlphaFunction eSrcBlend) { m_uFlags.SetField((unsigned short)eSrcBlend, 0x001e, 1); }
  void SetDestBlendMode(AlphaFunction eDestBlend) { m_uFlags.SetField((unsigned short)eDestBlend, 0x01e0, 5); }
  NiTFlags<unsigned short, NiProperty> m_uFlags;
  unsigned char m_ucAlphaTestRef;
};

class NiAVObject : public NiObjectNET {
public:
  virtual void UpdateControllers(NiUpdateData &arData);
  virtual void PerformOp(void *arOperation);
  virtual void AttachProperty(NiAlphaProperty *apProp);
  virtual void SetDefaultMaterialNeedsUpdateFlag(bool bFlag);
  virtual void unresolved_vfunc_44();
  virtual void SetAppCulled(bool bAppCulled);
  virtual NiAVObject *GetObjectByName(const void *kName);
  virtual void SetSelectiveUpdateFlags(bool &bSelectiveUpdate, bool bSelectiveUpdateTransforms, bool &bRigid);
  virtual void UpdateDownwardPass(NiUpdateData &arData, unsigned int uFlags);
  virtual void UpdateSelectedDownwardPass(NiUpdateData &arData, unsigned int uFlags);
  virtual void UpdateRigidDownwardPass(NiUpdateData &arData, unsigned int uFlags);
  virtual void UpdateWorldBound();
  virtual void UpdateWorldData(NiUpdateData *apData);
  virtual void UpdateTransformAndBounds(NiUpdateData &arData);
  virtual void UpdateTransforms(NiUpdateData &arData);
  virtual void PreAttachUpdate(NiNode *pEventualParent, NiUpdateData &arData);
  virtual void PostAttachUpdate();
  virtual void OnVisible(void *kCuller);
  unsigned char pad_0028[0x120 - 0x28];
};

class NiNode : public NiAVObject {
public:
  NiNode(unsigned int uiChildArraySize);
  // Nodes are allocated 16-byte aligned.
  static void *operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 16, true); }
  virtual void AttachChild(NiAVObject *pkChild, bool bFirstAvail);
  unsigned char pad_0120[0x140 - 0x120];
};

class BSGeometry : public NiAVObject {
public:
  unsigned char kModelBound[0x10];
  NiPointer<NiProperty> spProperties[2];
};
class BSTriShape : public BSGeometry {};

namespace BSGraphics {
namespace Utility {
BSTriShape *CreateTriShape(unsigned int auiNumTriangles, unsigned short *apIndices, unsigned int auiNumVertices,
                           NiPoint3 *apPositions, NiPoint2 *apTexCoords0, NiColorA *apTexCoords1, NiPoint3 *apNormals,
                           NiPoint3 *apBinormals, NiPoint3 *apTangents, NiColorA *apColors,
                           NiColorA *apSkinBoneWeights, unsigned char *apSkinBoneIndices, NiColorA *apLandscapeData1,
                           NiColorA *apLandscapeData2, float *apEyeData, bool aGeneratePositionData);
}
}

// The cloning process's two scatter tables (clone map and processed map): their table destructors, their empty-table
// terminators, and the NiObjectNET copy defaults and unit scale the constructor reads.
extern void BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(void *pTable);
extern void BSTScatterTableBase_dtor_NiObject_bool_256(void *pTable);
extern char BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256;
extern char BSTScatterTableKernel_deadbeef_NiObject_bool_256;
extern unsigned int NiObjectNET_ms_eCopyType;
extern char NiObjectNET_ms_cAppendCharacter;
extern const NiPoint3 NiPoint3_UNIT_ALL;

struct CloneMap {
  CloneMap() : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(&BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256), pTable(0) {}
  ~CloneMap() { BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(&uiPad08); }
  unsigned char pad_0000[8];
  unsigned int uiPad08;
  unsigned int uiSize;
  unsigned int uiFree;
  unsigned int uiLastFree;
  void *pTerminator;
  unsigned char pad_0020[8];
  void *pTable;
};
struct ProcessMap {
  ProcessMap() : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(&BSTScatterTableKernel_deadbeef_NiObject_bool_256), pTable(0) {}
  ~ProcessMap() { BSTScatterTableBase_dtor_NiObject_bool_256(&uiPad08); }
  unsigned char pad_0000[8];
  unsigned int uiPad08;
  unsigned int uiSize;
  unsigned int uiFree;
  unsigned int uiLastFree;
  void *pTerminator;
  unsigned char pad_0020[8];
  void *pTable;
};

class NiCloningProcess {
public:
  NiCloningProcess() : m_eCopyType(NiObjectNET_ms_eCopyType), m_cAppendChar(NiObjectNET_ms_cAppendCharacter), m_kScale(NiPoint3_UNIT_ALL) {}
  CloneMap m_kCloneMap;
  ProcessMap m_kProcessMap;
  unsigned int m_eCopyType;
  char m_cAppendChar;
  NiPoint3 m_kScale;
};

class BSShaderUtil {
public:
  static NiNode *GenerateSphere(float afRadius, NiColorA akSphereColor, NiColorA __formal, int aiSlices, int aiStacks);
};

// src: PC_PDB_2019 0x14281d300
NiNode *BSShaderUtil::GenerateSphere(float afRadius, NiColorA akSphereColor, NiColorA, int aiSlices, int aiStacks) {
  if (aiSlices > 30)
    aiSlices = 30;
  if (aiStacks > 30)
    aiStacks = 30;
  unsigned short *pIndices = new unsigned short[aiSlices * (aiStacks + 1) * 3 * 3];
  int iNumTris = 0;
  int iMaxVerts = aiSlices * (aiStacks * 6 - 6);
  NiPoint3 *pPositions = new NiPoint3[iMaxVerts];
  NiColorA *pColors = new NiColorA[iMaxVerts];
  float fSliceAngle = 6.2831855f / aiSlices;
  float fStackAngle = 6.2831855f / (aiStacks * 2);
  float fCos = cosf(fStackAngle);
  float fSin = sinf(fStackAngle);
  afRadius = afRadius * (1.0f / cosf(3.1415927f / aiSlices));

  for (int i = aiSlices; i > 0; --i) {
    NiPoint3 *pFace = pPositions + iNumTris * 3;
    pFace[0] = NiPoint3(0.0f, 0.0f, afRadius);
    float fAngle = i * fSliceAngle;
    pFace[2] = NiPoint3(cosf(fAngle) * fSin * afRadius, sinf(fAngle) * fSin * afRadius, fCos * afRadius);
    fAngle = (i - 1) * fSliceAngle;
    pFace[1] = NiPoint3(cosf(fAngle) * fSin * afRadius, sinf(fAngle) * fSin * afRadius, fCos * afRadius);
    pColors[iNumTris * 3 + 2] = akSphereColor;
    pColors[iNumTris * 3 + 1] = akSphereColor;
    pColors[iNumTris * 3] = akSphereColor;
    ++iNumTris;
  }

  for (int iStack = 1; iStack < aiStacks - 1; ++iStack) {
    float fPrevCos = fCos;
    fCos = cosf((iStack + 1) * fStackAngle);
    float fPrevSin = fSin;
    fSin = sinf((iStack + 1) * fStackAngle);
    for (int iSlice = 0; iSlice < aiSlices; ++iSlice) {
      float fUpperZ = fPrevCos * afRadius;
      float fLowerZ = fCos * afRadius;
      float fAngle = iSlice * fSliceAngle;
      float fCosA = cosf(fAngle);
      NiPoint3 kLower;
      kLower.x = fCosA * fSin * afRadius;
      float fSinA = sinf(fAngle);
      kLower.y = fSinA * fSin * afRadius;
      kLower.z = fLowerZ;
      NiPoint3 kUpper(fCosA * fPrevSin * afRadius, fSinA * fPrevSin * afRadius, fUpperZ);
      pPositions[iNumTris * 3] = kLower;
      pPositions[iNumTris * 3 + 2] = kUpper;
      float fNextAngle = (iSlice + 1) * fSliceAngle;
      float fNextCos = cosf(fNextAngle);
      NiPoint3 kNextLower;
      kNextLower.x = fNextCos * fSin * afRadius;
      float fNextSin = sinf(fNextAngle);
      kNextLower.y = fNextSin * fSin * afRadius;
      kNextLower.z = fLowerZ;
      NiPoint3 kNextUpper(fNextCos * fPrevSin * afRadius, fNextSin * fPrevSin * afRadius, fUpperZ);
      pPositions[iNumTris * 3 + 1] = kNextLower;
      pColors[iNumTris * 3 + 2] = akSphereColor;
      pColors[iNumTris * 3 + 1] = akSphereColor;
      pColors[iNumTris * 3] = akSphereColor;
      ++iNumTris;
      pPositions[iNumTris * 3] = kNextUpper;
      pPositions[iNumTris * 3 + 2] = kNextLower;
      pPositions[iNumTris * 3 + 1] = kUpper;
      pColors[iNumTris * 3 + 2] = akSphereColor;
      pColors[iNumTris * 3 + 1] = akSphereColor;
      pColors[iNumTris * 3] = akSphereColor;
      ++iNumTris;
    }
  }

  for (int i = 0; i < aiSlices; ++i) {
    NiPoint3 *pFace = pPositions + iNumTris * 3;
    pFace[0] = NiPoint3(0.0f, 0.0f, -afRadius);
    float fAngle = (i - 1) * fSliceAngle;
    pFace[2] = NiPoint3(cosf(fAngle) * fSin * afRadius, sinf(fAngle) * fSin * afRadius, fCos * afRadius);
    fAngle = i * fSliceAngle;
    pFace[1] = NiPoint3(cosf(fAngle) * fSin * afRadius, sinf(fAngle) * fSin * afRadius, fCos * afRadius);
    pColors[iNumTris * 3 + 2] = akSphereColor;
    pColors[iNumTris * 3 + 1] = akSphereColor;
    pColors[iNumTris * 3] = akSphereColor;
    ++iNumTris;
  }

  int iNumVerts = iNumTris * 3;
  for (int i = 0; i < iNumVerts; ++i)
    pIndices[i] = (unsigned short)i;

  NiNode *pNode = new NiNode(0);
  BSTriShape *pShape = BSGraphics::Utility::CreateTriShape(iNumTris, pIndices, iNumVerts, pPositions, 0, 0, 0, 0, 0,
                                                           pColors, 0, 0, 0, 0, 0, false);
  delete[] pPositions;
  delete[] pColors;
  delete[] pIndices;

  NiAlphaProperty *pAlpha = new NiAlphaProperty;
  pAlpha->SetAlphaBlending(true);
  pAlpha->SetSrcBlendMode(NiAlphaProperty::ALPHA_SRCALPHA);
  pAlpha->SetDestBlendMode(NiAlphaProperty::ALPHA_INVSRCALPHA);
  pShape->AttachProperty(pAlpha);

  BSEffectShaderProperty *pShader = new BSEffectShaderProperty;
  pShader->SetFlag(3, true);
  pShader->SetFlag(31, true);
  pShader->SetFlag(32, false);
  if (pShader)
    pShader->SetupGeometry(pShape);
  pShape->spProperties[1] = pShader;

  NiCloningProcess kcloneproc;
  BSTriShape *pClone = static_cast<BSTriShape *>(pShape->Clone(kcloneproc));
  static_cast<BSShaderProperty *>(static_cast<NiProperty *>(pClone->spProperties[1]))->SetFlag(48, true);
  pNode->AttachChild(pShape, true);
  pNode->AttachChild(pClone, true);
  return pNode;
}
