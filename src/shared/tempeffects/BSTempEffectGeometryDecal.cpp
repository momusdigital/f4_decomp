// Functions of shared/tempeffects/BSTempEffectGeometryDecal in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiMatrix3.h"
#include <stdint.h>
#include <intrin.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "TESForm.h"
#include <emmintrin.h>
#include <windows.h>
#include "NiRefObject.h"
#include <string.h>
#include "shared/EntryManager.h"
#include "shared/ManagedObject.h"
#include "shared/OwnerStandIn.h"
#include "NiPointer.h"
#include "NiAVObject.h"
#include "fields/BSTempEffectGeometryDecal.h"
#include "types/BSGeometrySegmentData.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/ScrapHeap.h"
#include "types/MemoryManager.h"
#include "types/NiRTTI.h"
#include "types/BSTempEffectGeometryDecal.h"
#include "types/SkinnedDecalCSData.h"
#include "types/BSGeometry.h"
#include "types/BSTriShape.h"
#include "types/NiNode.h"
#include "enums/TEMP_EFFECT_TYPE.h"

// @f4 0x1407305a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSTempEffectGeometryDecal_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BSTempEffectGeometryDecal_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BSTempEffectGeometryDecal_lambda_3917b636_operator_call

// @f4 0x1407305f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSTempEffectGeometryDecal_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BSTempEffectGeometryDecal_lambda_4b841932_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_BSTempEffectGeometryDecal_lambda_4b841932_operator_call

// @f4 0x140730640  shared/tempeffects/BSTempEffectGeometryDecal.cpp:229
namespace ns_SkinnedDecalCSData_DeleteBuffers {
struct Renderer { char data[8]; };
extern Renderer BSGraphics_gRenderer;

void BSGraphics_Renderer_DecRef_StructuredBuffer(Renderer* pool, void* item);
void NiAlignedFree(void* item);

struct SkinnedDecalCSData
{
    char pad[0x18];
    void* pOutputSkinnedData;
    void* pOutputIndexData;
    void* pOutputPackedData;
    void* pSBOutputSkinnedData;
    void* pSBOutputIndexData;
    void* pSBOutputPackedData;

    void SkinnedDecalCSData_DeleteBuffers();
};

void SkinnedDecalCSData::SkinnedDecalCSData_DeleteBuffers()
{
    BSGraphics_Renderer_DecRef_StructuredBuffer(&BSGraphics_gRenderer, pSBOutputSkinnedData);
    NiAlignedFree(pOutputSkinnedData);
    BSGraphics_Renderer_DecRef_StructuredBuffer(&BSGraphics_gRenderer, pSBOutputIndexData);
    NiAlignedFree(pOutputIndexData);
    BSGraphics_Renderer_DecRef_StructuredBuffer(&BSGraphics_gRenderer, pSBOutputPackedData);
    NiAlignedFree(pOutputPackedData);
}
}   // namespace ns_SkinnedDecalCSData_DeleteBuffers

// @f4 0x1407306a0  shared/tempeffects/BSTempEffectGeometryDecal.cpp:103
namespace ns_BSTempEffectGeometryDecal_ctor {
struct BSTempEffectGeometryDecal;

struct BSTempEffectGeometryDecal
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    SkinnedDecalCSData* pCSData; // +0x30
    void* hBaseTexture; // +0x38
    BSGeometry* spDecalGeometry; // +0x40
    BSTriShape* spGeometry; // +0x48
    void* pOldIndex; // +0x50
    NiNode* spParent; // +0x58
    NiNode* spDecalParent; // +0x60
    uint8_t pad68[0x50];
    __int64 mb8; // +0xb8
    int iBodyParts; // +0xc0
    float fDecalRotation; // +0xc4
    uint8_t SubTex;
    uint8_t bDecalLoaded; // +0xc8
    unsigned char bFading; // +0xca
};

extern unsigned char BSTempEffectGeometryDecal_vftable[];
void BSTempEffect_ctor_TESObjectCELL(void*, int, float);
float BSRandom_FloatTwoPi();

void* BSTempEffectGeometryDecal_ctor(BSTempEffectGeometryDecal* apArg1)
{
    BSTempEffect_ctor_TESObjectCELL(apArg1, 0, 0.0f);
    apArg1->m0 = BSTempEffectGeometryDecal_vftable;
    apArg1->pCSData = 0;
    apArg1->hBaseTexture = 0;
    apArg1->spDecalGeometry = 0;
    apArg1->spGeometry = 0;
    apArg1->pOldIndex = 0;
    apArg1->spParent = 0;
    apArg1->spDecalParent = 0;
    (&apArg1->mb8)[0] = 0x3f800000;
    apArg1->iBodyParts = 0;
    float result2 = BSRandom_FloatTwoPi();
    apArg1->SubTex = 0xff; apArg1->bDecalLoaded = 0x0;
    apArg1->bFading = 0;
    apArg1->fDecalRotation = result2;
    return apArg1;
}
}   // namespace ns_BSTempEffectGeometryDecal_ctor

// @f4 0x140731cf0  shared/tempeffects/BSTempEffectGeometryDecal.cpp:872
namespace ns_BSTempEffectGeometryDecal_GetWaitingOnCSWrite {
extern uint8_t BSGraphics_gRenderer[];
extern uint32_t BSGraphics_Renderer_IsBufferWritePending(uint64_t, uint64_t);

uint8_t BSTempEffectGeometryDecal_GetWaitingOnCSWrite(int64_t self)
{
  char bufferWritePending;

  if (*(int64_t *)&((fields::BSTempEffectGeometryDecal *)self)->pCSData != 0) {
    bufferWritePending = BSGraphics_Renderer_IsBufferWritePending((uint64_t)(BSGraphics_gRenderer), (uint64_t)(*(uint64_t *)(*(int64_t *)&((fields::BSTempEffectGeometryDecal *)self)->pCSData + 0x30)));
    if (bufferWritePending != '\0') {
      bufferWritePending = BSGraphics_Renderer_IsBufferWritePending((uint64_t)(BSGraphics_gRenderer), (uint64_t)(*(uint64_t *)(*(int64_t *)&((fields::BSTempEffectGeometryDecal *)self)->pCSData + 0x38)));
      if (bufferWritePending != '\0') {
        bufferWritePending = BSGraphics_Renderer_IsBufferWritePending((uint64_t)(BSGraphics_gRenderer), (uint64_t)(*(uint64_t *)(*(int64_t *)&((fields::BSTempEffectGeometryDecal *)self)->pCSData + 0x40)));
        if (bufferWritePending != '\0') {
          return 1;
        }
      }
    }
  }
  return 0;
}
}   // namespace ns_BSTempEffectGeometryDecal_GetWaitingOnCSWrite

// @f4 0x140731f90  shared/tempeffects/BSTempEffectGeometryDecal.cpp:1151
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* BSTempEffectGeometryDecal_Get3D(UnkObject* self) {
    return self->unk40;
}

// @f4 0x140731fa0  shared/tempeffects/BSTempEffectGeometryDecal.cpp:1112
namespace ns_BSTempEffectGeometryDecal_StartFading {
struct BSTempEffectGeometryDecal
{
	char pad00[0x10];
	unsigned int fLifetime;
	char pad14[0xc];
	unsigned int fAge;
	char pad24[0xa6];
	unsigned char bFading;
    void StartFading();
};


void BSTempEffectGeometryDecal::StartFading()
{
	fAge = 0;
	fLifetime = 0x3f800000;
	bFading = 1;
}
}   // namespace ns_BSTempEffectGeometryDecal_StartFading

// @f4 0x140732200  shared/tempeffects/BSTempEffectGeometryDecal.cpp:1119
namespace ns_BSTempEffectGeometryDecal_DetachFromWorld {
// addr: 0x140732200
// src: public symbol PC_PDB_2019 0x140732200
// BSTempEffectGeometryDecal::DetachFromWorld()

class NiAVObject;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis() throw();

    long m_uiRefCount;

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }
};


class NiNode;

class NiAVObject : public NiRefObject
{
public:
    char pad10[0x28 - 0x10];
    NiNode* m_pkParent;
    char pad30[0x108 - 0x30];
    unsigned long long m_uFlags;
    char pad110[0x134 - 0x110];
    unsigned short m_usFadeState;
};

class NiNode : public NiAVObject
{
public:
    virtual void GetRTTI(); virtual void V03(); virtual void V04(); virtual void IsSwitchNode();
    virtual void IsFadeNode(); virtual void IsMultiBoundNode(); virtual void IsGeometry(); virtual void IsTriStrips();
    virtual void IsTriShape(); virtual void IsDynamicTriShape(); virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom(); virtual void IsNiTriShape(); virtual void IsParticlesGeom();
    virtual void IsParticleSystem(); virtual void IsLinesGeom(); virtual void IsLight(); virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody(); virtual void IsBhkLimitedHingeConstraint(); virtual void IsbhkNPCollisionObject();
    virtual void CreateClone(); virtual void LoadBinary(); virtual void LinkObject(); virtual void RegisterStreamables();
    virtual void SaveBinary(); virtual void IsEqual(); virtual void ProcessClone(); virtual void PostLinkObject();
    virtual void StreamCanSkip(); virtual void GetStreamableRTTI(); virtual void GetBlockAllocationSize(); virtual void GetGroup();
    virtual void SetGroup(); virtual void IsNiControllerManager(); virtual void UpdateControllers(); virtual void PerformOp();
    virtual void AttachProperty(); virtual void SetMaterialNeedsUpdate(); virtual void SetDefaultMaterialNeedsUpdateFlag(); virtual void SetAppCulled();
    virtual void GetObjectByName(); virtual void SetSelectiveUpdateFlags(); virtual void UpdateDownwardPass(); virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass(); virtual void UpdateWorldBound(); virtual void UpdateWorldData(); virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms(); virtual void PreAttachUpdate(); virtual void PostAttachUpdate(); virtual void OnVisible();
    virtual void AttachChild(); virtual void InsertChildAt(); virtual void V3C();
    virtual void DetachChild(NiAVObject* pkChild) throw();
};

class BSFadeNode : public NiNode
{
public:
    static BSFadeNode* FindParentFadeNode(NiAVObject* pkObject) throw();
    bool AtomicUpdateGeomArray(bool bForce) throw();
};

class BSTempEffectGeometryDecal
{
public:
    void BSTempEffectGeometryDecal_DetachFromWorld();

    char pad00[0x40];
    NiPointer<NiAVObject> spGeometry;
    char pad48[0x60 - 0x48];
    NiPointer<NiNode> spAttachNode;
};

void BSTempEffectGeometryDecal::BSTempEffectGeometryDecal_DetachFromWorld()
{
    spAttachNode->DetachChild(spGeometry);
    BSFadeNode* spFadeNode = BSFadeNode::FindParentFadeNode(spAttachNode);
    if (spFadeNode)
        spFadeNode->IncRefCount();
    NiNode* pkNode = spAttachNode;
    NiNode* pkParent = pkNode->m_pkParent;
    if (pkParent && pkNode->m_usFadeState == 0)
        pkParent->DetachChild(pkNode);
    if (spFadeNode)
    {
        spFadeNode->m_uFlags &= ~0x40000000ULL;
        spFadeNode->AtomicUpdateGeomArray(false);
    }
    spAttachNode = 0;
    spGeometry = 0;
    if (spFadeNode)
    {
        long lCount = _InterlockedDecrement(&spFadeNode->m_uiRefCount);
        if (lCount == 0)
            spFadeNode->DeleteThis();
    }
}
}   // namespace ns_BSTempEffectGeometryDecal_DetachFromWorld

// @f4 0x140732900  shared/tempeffects/BSTempEffectGeometryDecal.cpp:1192
namespace ns_BSTempEffectGeometryDecal_SaveGame {

class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  void SaveFormID(const TESForm *apForm, unsigned aiUnusuedMetaDataArg) throw();
  void SaveData(const NiMatrix3 *, unsigned, unsigned);
  void SaveDataEndian(const void *apData, unsigned auiSize,
                      unsigned auiElementSize, unsigned aiUnusuedMetaDataArg);
  template <class T>
  void SaveData(const T *apData, unsigned auiSize,
                unsigned aiUnusuedMetaDataArg = 0) {
    if (auiSize == sizeof(T)) {
      T value = *apData;
      unsigned end = iBufferPosition + sizeof(T);
      if (end > iBufferSize)
        ExpandBuffer(end);
      *reinterpret_cast<T *>(Buffer + iBufferPosition) = value;
      iBufferPosition = end;
    } else {
      SaveDataEndian(apData, auiSize, sizeof(T), aiUnusuedMetaDataArg);
    }
  }

  __forceinline void SaveData(const NiPoint3 *point, unsigned size,
                              unsigned metadata = 0) {
    const NiPoint3 &aPoint = *point;
    if (size == sizeof(NiPoint3)) {
      unsigned uiEnd = iBufferPosition + sizeof(NiPoint3);
      float fX = aPoint.x;
      float fY = aPoint.y;
      float fZ = aPoint.z;
      if (uiEnd > iBufferSize)
        ExpandBuffer(uiEnd);
      float *pDest = reinterpret_cast<float *>(Buffer + iBufferPosition);
      pDest[0] = fX;
      pDest[1] = fY;
      pDest[2] = fZ;
      iBufferPosition = uiEnd;
    } else {
      SaveDataEndian(point, size, sizeof(float), metadata);
    }
  }

protected:
  void ExpandBuffer(unsigned auiMinSize);

public:
  char *Buffer;
  unsigned iBufferSize;
  unsigned iBufferPosition;
};

class NiTexture {
public:
  char textureState[0x42];
  unsigned char m_bIsDDX : 1;
  unsigned char m_bIsSRGB : 1;
  static unsigned QLoadLevel();
};
namespace BSGraphics {
class Renderer {
public:
  bool IsTextureCubeMap(NiTexture *);
};
} // namespace BSGraphics
extern BSGraphics::Renderer BSGraphics_gRenderer;
namespace BSResource {
struct FileID {
  unsigned uiFile, uiExt;
  FileID(const FileID &other) : uiFile(other.uiFile), uiExt(other.uiExt) {}
};
struct ID : FileID {
  unsigned uiDir;
  ID(const ID &other) : FileID(other), uiDir(other.uiDir) {}
};
} // namespace BSResource

struct TextureEntry {
  BSResource::ID id;
  char entryState[0x14];
  NiTexture *Data;
};
class BSTempEffect {
public:
  virtual void SaveGame(BGSSaveGameBuffer *);
  char effectState[0x10];
  TESForm *pCell;
  char timing[0x10];
};
class BSTempEffectGeometryDecal : public BSTempEffect {
public:
  struct SkinnedDecalCSData *pCSData;
  TextureEntry *hBaseTexture;
  class BSGeometry *spDecalGeometry;
  BSTriShape *spGeometry;
  unsigned short *pOldIndex;
  NiNode *spParent, *spDecalParent;
  NiMatrix3 kProjection;
  NiPoint3 pOrigin, pVector;
  float fScale;
  int iNumVerts;
  unsigned iBodyParts;
  float fDecalRotation;
  unsigned char SubTex;
  bool bDecalLoaded, bFading;
  virtual void SaveGame(BGSSaveGameBuffer *);
};
extern void BSSaveGameAVObject(BGSSaveGameBuffer *, NiAVObject const *, bool,
                               bool, unsigned);

// src: PC_PDB_2019 0x140732900
void BSTempEffectGeometryDecal::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) {
  BSTempEffect::SaveGame(apSaveGameBuffer);
  apSaveGameBuffer->SaveFormID(pCell, 0);
  apSaveGameBuffer->SaveData(&pOrigin, sizeof(pOrigin));
  apSaveGameBuffer->SaveData(&pVector, sizeof(pVector));
  apSaveGameBuffer->SaveData(&fScale, sizeof(fScale));
  apSaveGameBuffer->SaveData(&kProjection, sizeof(kProjection), 0);
  apSaveGameBuffer->SaveData(&iBodyParts, sizeof(iBodyParts));
  apSaveGameBuffer->SaveData(&fDecalRotation, sizeof(fDecalRotation));
  apSaveGameBuffer->SaveData(&SubTex, sizeof(SubTex));
  bool validTexture = hBaseTexture != 0;
  apSaveGameBuffer->SaveData(&validTexture, sizeof(validTexture));
  if (validTexture) {
    BSResource::ID key = hBaseTexture->id;
    unsigned dir = key.uiDir;
    unsigned file = key.uiFile;
    unsigned ext = key.uiExt;
    apSaveGameBuffer->SaveData(&dir, sizeof(dir));
    apSaveGameBuffer->SaveData(&file, sizeof(file));
    apSaveGameBuffer->SaveData(&ext, sizeof(ext));
    NiTexture *texture = hBaseTexture->Data;
    unsigned loadLevel = NiTexture::QLoadLevel();
    apSaveGameBuffer->SaveData(&loadLevel, sizeof(loadLevel));
    bool isSRGB = texture->m_bIsSRGB != 0;
    apSaveGameBuffer->SaveData(&isSRGB, sizeof(isSRGB));
    bool isCubeMap = BSGraphics_gRenderer.IsTextureCubeMap(texture);
    apSaveGameBuffer->SaveData(&isCubeMap, sizeof(isCubeMap));
  }
  BSSaveGameAVObject(apSaveGameBuffer, spGeometry, true, true, 0);
  BSSaveGameAVObject(apSaveGameBuffer, spDecalParent, true, false, 0);
}
}   // namespace ns_BSTempEffectGeometryDecal_SaveGame

// @f4 0x140732c30  shared/tempeffects/BSTempEffectGeometryDecal.cpp:1241
namespace ns_BSTempEffectGeometryDecal_LoadGame {
class TESObjectCELL : public TESForm {};
class NiNode;
class NiAVObject {
public:
  virtual ~NiAVObject();
  virtual void DeleteThis();
  long m_uiRefCount;
  void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
  void DecRefCount() {
    long remaining = _InterlockedDecrement(&m_uiRefCount);
    if (!remaining)
      DeleteThis();
  }
  char namedObjectData[28];
  NiNode *m_pkParent;
};
class BSTriShape : public NiAVObject {};
class NiNode : public NiAVObject {};
template <class T> class NiPointer {
public:
  T *ptr;
  void operator=(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->DecRefCount();
    }
  }
};
class BGSLoadGameBuffer {
public:
  virtual ~BGSLoadGameBuffer();
  virtual unsigned char GetVersion();
  template <class T> bool LoadFormID(T *&form);
  template <class T> void LoadData(T *value, unsigned size);
  void LoadData(NiPoint3 *value, unsigned size);
  void LoadData(NiMatrix3 *value, unsigned size);
};
class BSTempEffect;
extern void BSTempEffect_LoadGame(BSTempEffect *, BGSLoadGameBuffer *);
extern bool BGSLoadGameBuffer_LoadFormID(BGSLoadGameBuffer *, unsigned int &);
extern TESForm *TESForm_GetFormByNumericID(unsigned);
extern void BGSLoadGameBuffer_LoadDataEndian(BGSLoadGameBuffer *, void *, unsigned, unsigned);
extern void BGSLoadGameBuffer_LoadData_NiMatrix3(BGSLoadGameBuffer *, NiMatrix3 *, unsigned);
extern int BSTextureDB_Request_ID(void *, void *, bool, unsigned, unsigned, bool, bool,
                         bool);
extern bool BSLoadGameAVObject_BGSLoadGameBuffer_NiAVObject(BGSLoadGameBuffer *, NiAVObject *&, bool, bool);
template <class T> inline bool BGSLoadGameBuffer::LoadFormID(T *&form) {
  unsigned id = 0;
  bool result = BGSLoadGameBuffer_LoadFormID(this, id);
  form = dynamic_cast<T *>(TESForm_GetFormByNumericID(id));
  return result;
}
template <class T>
inline void BGSLoadGameBuffer::LoadData(T *value, unsigned size) {
  BGSLoadGameBuffer_LoadDataEndian(this, value, size, sizeof(T));
}
inline void BGSLoadGameBuffer::LoadData(NiPoint3 *value, unsigned size) {
  BGSLoadGameBuffer_LoadDataEndian(this, value, size, sizeof(float));
}
inline void BGSLoadGameBuffer::LoadData(NiMatrix3 *value, unsigned size) {
  BGSLoadGameBuffer_LoadData_NiMatrix3(this, value, size);
}
template <class T>
inline bool BSLoadGameAVObject(BGSLoadGameBuffer *buffer, T *&out,
                               bool ignoreDecal, bool ignoreSkinnedDecal) {
  NiAVObject *object = 0;
  bool loaded = BSLoadGameAVObject_BGSLoadGameBuffer_NiAVObject(buffer, object, ignoreDecal, ignoreSkinnedDecal);
  out = dynamic_cast<T *>(object);
  return loaded;
}
template <class T>
inline bool BSLoadGameAVObject(BGSLoadGameBuffer *buffer, NiPointer<T> &out,
                               bool ignoreDecal, bool ignoreSkinnedDecal) {
  T *object = 0;
  bool loaded =
      BSLoadGameAVObject(buffer, object, ignoreDecal, ignoreSkinnedDecal);
  out = object;
  return loaded;
}
namespace BSResource {
class FileID {
public:
  unsigned uiFile, uiExt;
  FileID(unsigned, unsigned);
};
class ID : public FileID {
public:
  unsigned uiDir;
  ID(unsigned dir, unsigned file, unsigned ext)
      : FileID(file, ext), uiDir(dir) {}
};
} // namespace BSResource
struct EffectVTable {
  void (*operations[40])();
  void (*initialize)(BSTempEffect *);
};
class BSTempEffect {
public:
  virtual void LoadGame(BGSLoadGameBuffer *);
  char effectBase[8];
  float fLifetime;
  TESObjectCELL *pCell;
  float fAge;
  bool bInitialized;
  unsigned uiEffectID;
  unsigned reserved;
};
class BSTempEffectGeometryDecal : public BSTempEffect {
public:
  void *pCSData, *hBaseTexture, *spDecalGeometry;
  NiPointer<BSTriShape> spGeometry;
  unsigned short *pOldIndex;
  NiPointer<NiNode> spParent, spDecalParent;
  __declspec(align(16)) NiMatrix3 kProjection;
  NiPoint3 pOrigin, pVector;
  float fScale;
  int iNumVerts;
  unsigned iBodyParts;
  float fDecalRotation;
  unsigned char SubTex;
  bool bDecalLoaded, bFading;
  virtual void LoadGame(BGSLoadGameBuffer *);
};
// src: PC_PDB_2019 0x140732c30
void BSTempEffectGeometryDecal::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
  BSTempEffect_LoadGame(this, apLoadGameBuffer);
  apLoadGameBuffer->LoadFormID(pCell);
  bInitialized = false;
  apLoadGameBuffer->LoadData(&pOrigin, sizeof(pOrigin));
  apLoadGameBuffer->LoadData(&pVector, sizeof(pVector));
  apLoadGameBuffer->LoadData(&fScale, sizeof(fScale));
  apLoadGameBuffer->LoadData(&kProjection, sizeof(kProjection));
  apLoadGameBuffer->LoadData(&iBodyParts, sizeof(iBodyParts));
  apLoadGameBuffer->LoadData(&fDecalRotation, sizeof(fDecalRotation));
  if (apLoadGameBuffer->GetVersion() >= 15)
    apLoadGameBuffer->LoadData(&SubTex, sizeof(SubTex));
  bool validTexture;
  apLoadGameBuffer->LoadData(&validTexture, sizeof(validTexture));
  if (validTexture) {
    unsigned dir, file, ext, loadLevel;
    bool isSRGB, isCubeMap;
    apLoadGameBuffer->LoadData(&dir, sizeof(dir));
    apLoadGameBuffer->LoadData(&file, sizeof(file));
    apLoadGameBuffer->LoadData(&ext, sizeof(ext));
    apLoadGameBuffer->LoadData(&loadLevel, sizeof(loadLevel));
    apLoadGameBuffer->LoadData(&isSRGB, sizeof(isSRGB));
    apLoadGameBuffer->LoadData(&isCubeMap, sizeof(isCubeMap));
    BSResource::ID resource(dir, file, ext);
    BSTextureDB_Request_ID(&resource, &hBaseTexture, isCubeMap, loadLevel, 0, false,
                  isSRGB, true);
  }
  BSLoadGameAVObject(apLoadGameBuffer, spGeometry, true, true);
  if (spGeometry.ptr)
    spParent = spGeometry.ptr->m_pkParent;
  BSLoadGameAVObject(apLoadGameBuffer, spDecalParent, true, false);
  if (spGeometry.ptr && spDecalParent.ptr)
    (*reinterpret_cast<EffectVTable **>(this))->initialize(this);
  bDecalLoaded = true;
}
}   // namespace ns_BSTempEffectGeometryDecal_LoadGame

// @f4 0x140732f40  shared/tempeffects/BSTempEffectGeometryDecal.cpp:167
namespace ns_ShouldAddTriangle {
typedef __m128 Vector;
typedef const Vector &VectorRef;

extern const Vector xmm_3f8000003f8000003f8000003f800000;
extern const Vector DirectX_g_XMNegativeZero;
extern const Vector DirectX_g_XMFixUnsigned;
extern const __m128i DirectX_g_XMZero;

static inline Vector fromBits(const __m128i &v) { return reinterpret_cast<const Vector &>(v); }
static inline __m128i toBits(VectorRef v) { return reinterpret_cast<const __m128i &>(v); }
static inline Vector bitOr(Vector a, Vector b) { return fromBits(_mm_or_si128(toBits(a), toBits(b))); }
static inline Vector equalBits(VectorRef a, VectorRef b) { return fromBits(_mm_cmpeq_epi32(toBits(a), toBits(b))); }
static inline Vector flagBits(unsigned n) { return fromBits(_mm_set1_epi32(n)); }

static inline Vector selectMask(int a, int b, int c, int d) {
    return fromBits(_mm_cmpgt_epi32(_mm_set_epi32(d, c, b, a), DirectX_g_XMZero));
}
static inline Vector selectLanes(VectorRef a, VectorRef b, VectorRef mask) {
    Vector first = _mm_andnot_ps(mask, a);
    Vector second = _mm_and_ps(b, mask);
    return _mm_or_ps(first, second);
}
static inline Vector laneX(VectorRef v) { return _mm_shuffle_ps(v, v, 0); }
static inline Vector laneY(VectorRef v) { return _mm_shuffle_ps(v, v, 0x55); }
static inline Vector laneZ(VectorRef v) { return _mm_shuffle_ps(v, v, 0xaa); }
static inline Vector absolute(VectorRef v) { return _mm_max_ps(_mm_sub_ps(_mm_setzero_ps(), v), v); }

static inline Vector packAxis(VectorRef a, VectorRef b, VectorRef c) {
    Vector ab = selectLanes(a, b, selectMask(0, 1, 1, 1));
    return selectLanes(ab, c, selectMask(0, 0, 1, 1));
}
static inline bool hasDepth(__m128 flags, __m128 mask) {
    __m128 value = selectLanes(_mm_setzero_ps(), flags, mask);
    __m128 sign = _mm_and_ps(value, DirectX_g_XMNegativeZero);
    __m128 low = _mm_cvtepi32_ps(_mm_castps_si128(_mm_xor_ps(value, sign)));
    __m128 high = _mm_and_ps(_mm_castsi128_ps(_mm_srai_epi32(_mm_castps_si128(sign), 31)), DirectX_g_XMFixUnsigned);
    __m128 number = _mm_mul_ps(_mm_add_ps(high, low), _mm_castsi128_ps(_mm_set1_epi32(0x3f800000)));
    int lanes = _mm_movemask_ps(_mm_cmpgt_ps(number, _mm_setzero_ps())) & 7;
    unsigned condition = lanes == 7 ? 128 : lanes == 0 ? 32 : 0;
    return (condition & 32) == 0;
}

// Test the three vertices against the planar bounds and depth threshold.
bool ShouldAddTriangle(VectorRef arV0, VectorRef arV1, VectorRef arV2) {
    const Vector bothX = flagBits(3);
    const Vector bothY = flagBits(12);
    Vector one = xmm_3f8000003f8000003f8000003f800000;
    Vector zero = _mm_setzero_ps();
    Vector x = packAxis(laneX(arV0), laneX(arV1), laneX(arV2));
    Vector y = packAxis(laneY(arV0), laneY(arV1), laneY(arV2));
    Vector z = packAxis(laneZ(arV0), laneZ(arV1), laneZ(arV2));
    Vector left = _mm_cmplt_ps(x, zero);
    Vector bottom = _mm_cmplt_ps(y, zero);
    Vector right = _mm_cmpgt_ps(x, one);
    Vector top = _mm_cmpgt_ps(y, one);
    Vector outsideDepth = _mm_cmpgt_ps(absolute(z), _mm_set1_ps(0.05f));
    Vector rightFlag = selectLanes(zero, flagBits(2), right);
    Vector leftFlag = selectLanes(zero, flagBits(1), left);
    Vector xFlags = bitOr(leftFlag, rightFlag);
    Vector topFlag = selectLanes(zero, flagBits(8), top);
    Vector bottomFlag = selectLanes(zero, flagBits(4), bottom);
    Vector yFlags = bitOr(bottomFlag, topFlag);
    Vector depth = selectLanes(zero, flagBits(16), outsideDepth);
    Vector flags = bitOr(xFlags, yFlags);
    bool inside = hasDepth(equalBits(flags, zero), depth);
    Vector combined = bitOr(bitOr(laneY(flags), laneZ(flags)), laneX(flags));
    Vector yMask = _mm_and_ps(combined, bothY);
    Vector xMask = _mm_and_ps(combined, bothX);
    bool crossesX = hasDepth(fromBits(_mm_cmpeq_epi32(toBits(xMask), toBits(bothX))), depth);
    bool crossesY = hasDepth(fromBits(_mm_cmpeq_epi32(toBits(yMask), toBits(bothY))), depth);
    return inside | (crossesX | crossesY);
}
}   // namespace ns_ShouldAddTriangle

// @f4 0x1407332b0  shared/tempeffects/BSTempEffectGeometryDecal.cpp:577
namespace ns_BSTempEffectGeometryDecal_lambda_319744d8_operator_call {
struct Uint16Table {
    uint16_t* entries;
};

struct BufferRef {
    uint8_t* data;
};

struct RecordRef {
    uint8_t* records;
};

struct ModeConfig {
    uint8_t unk00[0xc8];
    uint8_t mode;
};

struct RemapState {
    Uint16Table* volatile sourceTable;
    Uint16Table* destTable;
    uint32_t* outputCount;
    BufferRef* destBuffer;
    uint16_t* nextIndex;
    uint32_t* recordSize;
    BufferRef* srcBuffer;
    uint32_t* elementSize;
    uint32_t* extraOffset;
    ModeConfig* config;
    RecordRef* recordRef;
};

extern "C" const __declspec(align(16)) __m128 subTexMul;
extern "C" const __declspec(align(16)) __m128 subTexAdd1;
extern "C" const __declspec(align(16)) __m128 subTexAdd2;
extern "C" const __declspec(align(16)) __m128 subTexAdd3;

extern "C" uint16_t DirectX_PackedVector_XMConvertFloatToHalf(float value);
// src: PC_PDB_2019 0x1407332b0

// src: PC_PDB_2019 0x1407332b0
void BSTempEffectGeometryDecal_lambda_319744d8_operator_call(RemapState* state, uint16_t aOldIndex)
{
    size_t byteOffset = (size_t)aOldIndex * 2;
    uint16_t mapped = *(uint16_t*)((uint8_t*)state->sourceTable->entries + byteOffset);
    if (mapped != 0xffff)
    {
        state->destTable->entries[*state->outputCount] = mapped;
        ++*state->outputCount;
        return;
    }

    memcpy_s(state->destBuffer->data + (*state->nextIndex) * (*state->recordSize),
             *state->recordSize,
             state->srcBuffer->data + (*state->elementSize) * aOldIndex,
             *state->recordSize);

    uint8_t* output = state->destBuffer->data + *state->extraOffset + (*state->nextIndex) * (*state->recordSize);

    uint8_t mode = state->config->mode;

    if (mode > 3)
    {
        const __m128* first = (const __m128*)(state->recordRef->records + (size_t)aOldIndex * 16);
        *(uint16_t*)output = DirectX_PackedVector_XMConvertFloatToHalf(_mm_cvtss_f32(*first));
        uint16_t result = DirectX_PackedVector_XMConvertFloatToHalf(_mm_cvtss_f32(
            _mm_load_ss((const float*)((const uint8_t*)first + 4))));
        *(uint16_t*)(output + 2) = result;
    }
    else
    {
        const uint64_t* recs = (const uint64_t*)state->recordRef->records;
        __m128 values = *(__m128*)(recs + (size_t)aOldIndex * 2);
        values = _mm_mul_ps(values, subTexMul);
        switch (mode)
        {
        case 1:
            values = _mm_add_ps(values, subTexAdd1);
            break;
        case 2:
            values = _mm_add_ps(values, subTexAdd2);
            break;
        case 3:
            values = _mm_add_ps(values, subTexAdd3);
            break;
        }
        *(uint16_t*)output = DirectX_PackedVector_XMConvertFloatToHalf(_mm_cvtss_f32(values));
        values = _mm_shuffle_ps(values, values, 0x55);
        *(uint16_t*)(output + 2) = DirectX_PackedVector_XMConvertFloatToHalf(_mm_cvtss_f32(values));
    }

    uint16_t* sourceEntries = state->sourceTable->entries;
    uint16_t current = *state->nextIndex;
    *((uint16_t*)((uintptr_t)sourceEntries + byteOffset)) = current;
    state->destTable->entries[*state->outputCount] = current;
    ++*state->outputCount;
    ++*state->nextIndex;
}
}   // namespace ns_BSTempEffectGeometryDecal_lambda_319744d8_operator_call

// @f4 0x1407334a0  shared/tempeffects/BSTempEffectGeometryDecal.cpp:631
namespace ns_BSTempEffectGeometryDecal_lambda_984cb5f7_operator_call {
extern const __m128 DirectX_g_XMMask3;


struct GeometryDecalSegment
{
    BSGeometrySegmentData* segmentData;
};

struct GeometryDecalLambda
{
    GeometryDecalSegment* segment;
    const uint16_t** indices;
    const __m128** vertices;
    const __m128* normals;
    void* shouldAddContext;
    void* markContext;
    uint32_t** output;
    uint32_t* outputCount;

    void operator()(uint32_t aSegment, uint32_t aSubSegment) const;
};

bool ShouldAddTriangle(const float*, const float*, const float*);
void BSTempEffectGeometryDecal_lambda_319744d8_operator_call(void*, uint16_t);

inline __m128 Dot3(__m128 a, __m128 b)
{
    __m128 mul = _mm_mul_ps(a, b);
    __m128 shuf = _mm_shuffle_ps(mul, mul, 0x99);
    mul = _mm_add_ss(mul, shuf);
    shuf = _mm_shuffle_ps(shuf, shuf, 0x55);
    mul = _mm_add_ss(mul, shuf);
    return _mm_shuffle_ps(mul, mul, 0);
}

// src: PC_PDB_2019 0x1407334a0
void GeometryDecalLambda::operator()(uint32_t aSegment, uint32_t aSubSegment) const
{
    uint32_t start = segment->segmentData->GetStartIndex(aSegment, aSubSegment);
    uint32_t count = segment->segmentData->GetNumPrimitives(aSegment, aSubSegment);
    if (count != 0)
    {
        uint64_t remaining = count;
        __m128 zero = _mm_setzero_ps();
        uint32_t cursor = start;

        do
        {
            uint32_t first = (*indices)[cursor++];
            uint32_t second = (*indices)[cursor++];
            uint32_t third = (*indices)[cursor++];

            __m128 ab = _mm_sub_ps((*vertices)[second], (*vertices)[first]);
            __m128 ac = _mm_sub_ps((*vertices)[third], (*vertices)[first]);

            __m128 ab1 = _mm_shuffle_ps(ab, ab, 0xc9);
            __m128 ac1 = _mm_shuffle_ps(ac, ac, 0xd2);
            __m128 ab2 = _mm_shuffle_ps(ab1, ab1, 0xc9);
            __m128 ac2 = _mm_shuffle_ps(ac1, ac1, 0xd2);

            __m128 cross = _mm_mul_ps(ac1, ab1);
            cross = _mm_sub_ps(cross, _mm_mul_ps(ac2, ab2));
            cross = _mm_and_ps(cross, DirectX_g_XMMask3);
            __m128 dot = Dot3(cross, *normals);
            __m128 mask = _mm_cmplt_ps(dot, zero);

            if ((_mm_movemask_ps(mask) & 7) == 7)
            {
                const __m128* triVerts = *(const __m128**)shouldAddContext;
                if (ShouldAddTriangle((const float*)&triVerts[first],
                                  (const float*)&triVerts[second],
                                  (const float*)&triVerts[third]))
                {
                    BSTempEffectGeometryDecal_lambda_319744d8_operator_call(markContext, (uint16_t)first);
                    BSTempEffectGeometryDecal_lambda_319744d8_operator_call(markContext, (uint16_t)second);
                    BSTempEffectGeometryDecal_lambda_319744d8_operator_call(markContext, (uint16_t)third);

                    uint32_t packed = (uint32_t)(uint8_t)aSubSegment;
                    packed |= (uint32_t)(uint8_t)aSegment << 8;
                    packed <<= 8;

                    uint32_t* out = *output;
                    out[*outputCount] = packed;
                    ++*outputCount;
                }
            }
            --remaining;
        } while (remaining != 0);
    }
}
}   // namespace ns_BSTempEffectGeometryDecal_lambda_984cb5f7_operator_call

// @f4 0x140733650  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSTempEffectGeometryDecal_lambda_b2683a3f_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BSTempEffectGeometryDecal_lambda_b2683a3f_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BSTempEffectGeometryDecal_lambda_b2683a3f_operator_call

// @f4 0x1407336d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSTempEffectGeometryDecal_lambda_9af16878_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BSTempEffectGeometryDecal_lambda_9af16878_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BSTempEffectGeometryDecal_lambda_9af16878_operator_call

// @f4 0x140733760  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSTempEffectGeometryDecal_lambda_34b05dac_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSTempEffectGeometryDecal_lambda_34b05dac_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BSTempEffectGeometryDecal_lambda_34b05dac_operator_call

// @f4 0x1407337b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSTempEffectGeometryDecal_lambda_34b05dac_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSTempEffectGeometryDecal_lambda_34b05dac_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BSTempEffectGeometryDecal_lambda_34b05dac_helper_func_cdecl

// @f4 0x140733830  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSTempEffectGeometryDecal_lambda_b932c568_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BSTempEffectGeometryDecal_lambda_b932c568_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BSTempEffectGeometryDecal_lambda_b932c568_operator_call

// @f4 0x140733850  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BSTempEffectGeometryDecal_lambda_b932c568_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}

// @f4 0x1407338c0  game/savegame/BGSSaveLoadGlobalFunc.h:40
namespace ns_BSLoadGameAVObject_BSTriShape_BSTempEffectGeometryDecal {



bool BSLoadGameAVObject_BGSLoadGameBuffer_NiAVObject(void* source, NiAVObject** object);

// Looks up an object and returns it as a BSTriShape when it is one.
bool BSLoadGameAVObject_BSTriShape(void* apLoadGameBuffer, BSTriShape** shape)
{
    NiAVObject* object = 0;
    bool result = BSLoadGameAVObject_BGSLoadGameBuffer_NiAVObject(apLoadGameBuffer, &object);
    *shape = dynamic_cast<BSTriShape*>(object);
    return result;
}
}   // namespace ns_BSLoadGameAVObject_BSTriShape_BSTempEffectGeometryDecal

// @f4 0x140733920  game/savegame/BGSSaveLoadGlobalFunc.h:55
namespace ns_BSLoadGameAVObject_BSTriShape_NiPointer {
// Loads a scene object from a save-game buffer through the untyped loader and keeps it in the caller's smart pointer
// only when it is a BSTriShape (an object of another type leaves the pointer empty); answers the loader's result.
// Names from the PDB (src: PDB 1.10.155): BSLoadGameAVObject (the template and the untyped overload, in a comment),
// BGSLoadGameBuffer, NiPointer with m_pObject, NiRefObject with m_uiRefCount and DeleteThis; class names also from
// RTTI. The Ni types are private stand-ins until include/ has them.


// src: RTTI; members and slots from PDB 1.10.155
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }

    uint32_t m_uiRefCount;
};

class NiObject : public NiRefObject {};      // src: RTTI
class NiObjectNET : public NiObject {};      // src: RTTI
class NiAVObject : public NiObjectNET {};    // src: RTTI
class BSGeometry : public NiAVObject {};     // src: RTTI
class BSTriShape : public BSGeometry {};     // src: RTTI


// BSLoadGameAVObject, the untyped loader (src: PDB 1.10.155)
bool BSLoadGameAVObject_BGSLoadGameBuffer_NiAVObject(BGSLoadGameBuffer* buffer, NiAVObject*& object, bool ignoreDecal, bool ignoreSkinnedDecal);

// src: PDB 1.10.155 (function template name)
template <class T>
bool BSLoadGameAVObject(BGSLoadGameBuffer* apLoadGameBuffer, NiPointer<T>& object, bool aIgnoreDecal, bool aIgnoreSkinnedDecal)
{
    NiAVObject* loaded = 0;
    bool result = BSLoadGameAVObject_BGSLoadGameBuffer_NiAVObject(apLoadGameBuffer, loaded, aIgnoreDecal, aIgnoreSkinnedDecal);
    object = dynamic_cast<T*>(loaded);
    return result;
}

template bool BSLoadGameAVObject<BSTriShape>(BGSLoadGameBuffer* buffer, NiPointer<BSTriShape>& object, bool ignoreDecal,
                                             bool ignoreSkinnedDecal);
}   // namespace ns_BSLoadGameAVObject_BSTriShape_NiPointer

// @f4 0x1407339a0  game/savegame/BGSSaveLoadGlobalFunc.h:40
namespace ns_BSLoadGameAVObject_NiNode_BSTempEffectGeometryDecal {
extern "C" void* NiNode_RTTI_Type_Descriptor;
extern "C" void* NiAVObject_RTTI_Type_Descriptor;
extern "C" void* RTDynamicCast(void* obj, void* typeSrc, void* typeDst, void* typeNiNode, int flags);
extern "C" bool BSLoadGameAVObject_BGSLoadGameBuffer_NiAVObject(void* self, void** out);

extern "C" bool BSLoadGameAVObject_NiNode_BSTempEffectGeometryDecal(void* apLoadGameBuffer, void** out)
{
    void* obj = nullptr;
    bool result = BSLoadGameAVObject_BGSLoadGameBuffer_NiAVObject(apLoadGameBuffer, &obj);
    void* casted = RTDynamicCast(obj, nullptr, &NiAVObject_RTTI_Type_Descriptor, &NiNode_RTTI_Type_Descriptor, 0);
    *out = casted;
    return result;
}
}   // namespace ns_BSLoadGameAVObject_NiNode_BSTempEffectGeometryDecal

// @f4 0x140733a00  game/savegame/BGSSaveLoadGlobalFunc.h:55
namespace ns_BSLoadGameAVObject_NiNode_NiPointer {
// Reference-counted engine object.  src: RTTI
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }

    long refCount;  // 0x08
};

class NiObject : public NiRefObject
{
};

// Scene graph object.  src: RTTI
class NiAVObject : public NiObject
{
};

// Scene graph node.  src: RTTI
class NiNode : public NiAVObject
{
};


struct ModelSource;

bool BSLoadGameAVObject_BGSLoadGameBuffer_NiAVObject(ModelSource* source, NiAVObject** object);

// Loads the source's 3D and keeps it when it is a node; returns whether loading worked.
bool BSLoadGameAVObject_NiNode_NiPointer(ModelSource* apLoadGameBuffer, NiPointer<NiNode>* node)
{
    NiAVObject* object = 0;
    bool loaded = BSLoadGameAVObject_BGSLoadGameBuffer_NiAVObject(apLoadGameBuffer, &object);
    *node = dynamic_cast<NiNode*>(object);
    return loaded;
}
}   // namespace ns_BSLoadGameAVObject_NiNode_NiPointer

// @f4 0x140733a80  shared/tempeffects/BSTempEffectGeometryDecal.cpp:66
namespace ns_BSTEAutoScrapPtr_unsigned_char_ctor {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate(void* heap, size_t size, uint32_t alignment);

struct Holder
{
    void* block;
};

Holder* BSTEAutoScrapPtr_unsigned_char_ctor(Holder* self, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    self->block = ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), auiCount, 0x10);
    return self;
}
}   // namespace ns_BSTEAutoScrapPtr_unsigned_char_ctor

// @f4 0x140733ae0  shared/tempeffects/BSTempEffectGeometryDecal.cpp:66
namespace ns_BSTEAutoScrapPtr_unsigned_short_ctor {
class MemoryManager;
uint8_t * BSTEAutoScrapPtr_unsigned_short_ctor(uint8_t *self,uint32_t a1);
class MemoryManager {
    friend uint8_t * BSTEAutoScrapPtr_unsigned_short_ctor(uint8_t *self,uint32_t a1);
public:
    ScrapHeap * GetThreadScrapHeap();
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

uint8_t * BSTEAutoScrapPtr_unsigned_short_ctor(uint8_t *self,uint32_t auiCount)
{
    uint8_t *v1;

    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
    }
    v1 = ((uint8_t *)(((ScrapHeap *)((((uint8_t *)(((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->GetThreadScrapHeap())))))->Allocate((uint64_t)auiCount * 2, 0x10)));
    *(uint8_t **)self = v1;
    return self;
}
}   // namespace ns_BSTEAutoScrapPtr_unsigned_short_ctor

// @f4 0x140733b40  shared/tempeffects/BSTempEffectGeometryDecal.cpp:66
namespace ns_BSTEAutoScrapPtr_unsigned_int_ctor {


extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t alignment);

struct Holder
{
    void* block;
};

Holder* BSTEAutoScrapPtr_unsigned_int_ctor(Holder* self, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    self->block = ScrapHeap_Allocate(MemoryManager_Instance_cbuffer.GetThreadScrapHeap(), (uint64_t)auiCount << 2, 0x10);
    return self;
}
}   // namespace ns_BSTEAutoScrapPtr_unsigned_int_ctor

// @f4 0x140733ba0  shared/tempeffects/BSTempEffectGeometryDecal.cpp:66
namespace ns_BSTEAutoScrapPtr_m128_ctor {


extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t alignment);

struct Holder
{
    void* block;
};

Holder* BSTEAutoScrapPtr_m128_ctor(Holder* self, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    self->block = ScrapHeap_Allocate(MemoryManager_Instance_cbuffer.GetThreadScrapHeap(), (uint64_t)auiCount << 4, 0x10);
    return self;
}
}   // namespace ns_BSTEAutoScrapPtr_m128_ctor

// @f4 0x140733c00  shared/tempeffects/BSTempEffect.h:89
namespace ns_ConcreteTempEffectFactory_BSTempEffectGeometryDecal_3_ctor {
uint64_t ITempEffectFactory_RegisterFactory(uint8_t, uint64_t);

extern unsigned char ConcreteTempEffectFactory_BSTempEffectGeometryDecal_3_vftable[];

uint64_t ConcreteTempEffectFactory_BSTempEffectGeometryDecal_3_ctor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(ConcreteTempEffectFactory_BSTempEffectGeometryDecal_3_vftable);
    ITempEffectFactory_RegisterFactory(3, self);
    return self;
}
}   // namespace ns_ConcreteTempEffectFactory_BSTempEffectGeometryDecal_3_ctor

// @f4 0x140733c30  shared/tempeffects/BSTempEffectGeometryDecal.cpp:67
namespace ns_BSTEAutoScrapPtr_unsigned_char_dtor {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTEAutoScrapPtr_unsigned_char_dtor(void* const* storage)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, *storage);
}
}   // namespace ns_BSTEAutoScrapPtr_unsigned_char_dtor

// @f4 0x140733c80  shared/tempeffects/BSTempEffectGeometryDecal.cpp:67
namespace ns_BSTEAutoScrapPtr_unsigned_short_dtor {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTEAutoScrapPtr_unsigned_short_dtor(void* const* storage)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, *storage);
}
}   // namespace ns_BSTEAutoScrapPtr_unsigned_short_dtor

// @f4 0x140733cd0  shared/tempeffects/BSTempEffectGeometryDecal.cpp:67
namespace ns_BSTEAutoScrapPtr_unsigned_int_dtor {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTEAutoScrapPtr_unsigned_int_dtor(void* const* storage)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, *storage);
}
}   // namespace ns_BSTEAutoScrapPtr_unsigned_int_dtor

// @f4 0x140733d20  shared/tempeffects/BSTempEffectGeometryDecal.cpp:67
namespace ns_BSTEAutoScrapPtr_m128_dtor {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTEAutoScrapPtr_m128_dtor(void* const* storage)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, *storage);
}
}   // namespace ns_BSTEAutoScrapPtr_m128_dtor

// @f4 0x140733d70  shared/tempeffects/BSTempEffect.h:96
namespace ns_ConcreteTempEffectFactory_BSTempEffectGeometryDecal_3_dtor {
uint64_t ITempEffectFactory_UnregisterFactory(uint8_t);

extern unsigned char ConcreteTempEffectFactory_BSTempEffectGeometryDecal_3_vftable[];
extern unsigned char ITempEffectFactory_vftable[];

uint64_t ConcreteTempEffectFactory_BSTempEffectGeometryDecal_3_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(ConcreteTempEffectFactory_BSTempEffectGeometryDecal_3_vftable);
    ITempEffectFactory_UnregisterFactory(3);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(ITempEffectFactory_vftable);
    return reinterpret_cast<uintptr_t>(ITempEffectFactory_vftable);
}
}   // namespace ns_ConcreteTempEffectFactory_BSTempEffectGeometryDecal_3_dtor

// @f4 0x140733e10
namespace ns_ConcreteTempEffectFactory_scalar_deleting_dtor_BSTempEffectGeometryDecal {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char ITempEffectFactory_vftable[];
extern unsigned char ConcreteTempEffectFactory_BSTempEffectGeometryDecal_3_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* ITempEffectFactory_UnregisterFactory(unsigned char, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* ConcreteTempEffectFactory_scalar_deleting_dtor_BSTempEffectGeometryDecal(Object* apArg1, int apArg2)
{
    apArg1->m0 = ConcreteTempEffectFactory_BSTempEffectGeometryDecal_3_vftable;
    ITempEffectFactory_UnregisterFactory(3, apArg2);
    apArg1->m0 = ITempEffectFactory_vftable;
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_ConcreteTempEffectFactory_scalar_deleting_dtor_BSTempEffectGeometryDecal

// @f4 0x140733e80
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTempEffectGeometryDecal_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTempEffectGeometryDecal_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTempEffectGeometryDecal_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}

// @f4 0x140733ee0  shared/tempeffects/BSTempEffect.h:104
namespace ns_ConcreteTempEffectFactory_BSTempEffectGeometryDecal_3_Create {
class MemoryManager;
class BSTempEffectGeometryDecal;
enum class TEMP_EFFECT_TYPE : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSTempEffectGeometryDecal* BSTempEffectGeometryDecal_ctor(void* storage);

template <class Effect, TEMP_EFFECT_TYPE Type>
class ConcreteTempEffectFactory;

template <>
class ConcreteTempEffectFactory<BSTempEffectGeometryDecal, static_cast<TEMP_EFFECT_TYPE>(3)> {
public:
    virtual ~ConcreteTempEffectFactory();
    virtual BSTempEffectGeometryDecal* Create();
};

// src: RTTI identifies the factory specialization. Create describes the guarded construction.
BSTempEffectGeometryDecal* ConcreteTempEffectFactory<BSTempEffectGeometryDecal, static_cast<TEMP_EFFECT_TYPE>(3)>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0xd0;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BSTempEffectGeometryDecal_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteTempEffectFactory_BSTempEffectGeometryDecal_3_Create

// @f4 0x140733f40  shared/tempeffects/BSTempEffectGeometryDecal.h:120
extern const NiRTTI BSTempEffectGeometryDecal_ms_RTTI;


// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSTempEffectGeometryDecal::GetRTTI() const
{
    return &BSTempEffectGeometryDecal_ms_RTTI;
}

// @f4 0x140733f50  shared/tempeffects/BSTempEffectGeometryDecal.h:143
namespace ns_BSTempEffectGeometryDecal_GetType {
// src: RTTI .?AVBSTempEffectGeometryDecal@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BSTempEffectGeometryDecal {
public:
    virtual uint32_t GetType();  // vtable slot 47
};

// Returns the constant 3 for this class.
uint32_t BSTempEffectGeometryDecal::GetType()
{
    return TEMP_EFFECT_GEOMETRY_DECAL;
}
}   // namespace ns_BSTempEffectGeometryDecal_GetType

// @f4 0x140733f60  shared/misc/GlobalFunc.h:556
// src: reasoned name

extern unsigned char FixedStrings_strDecal[];

void* FixedStrings_QDecal()
{
    return FixedStrings_strDecal;
}

// @f4 0x140733f70  bsshader/shaders/BSEffectShaderProperty.h:148
struct Inner {
    char pad[0xb4];
    uint8_t value;
};

struct Obj {
    char pad[0x58];
    Inner* inner;
    void BSEffectShaderProperty_SetClampMode(uint8_t v);
};

void Obj::BSEffectShaderProperty_SetClampMode(uint8_t v) {
    inner->value = v;
}

// @f4 0x140733f80  gamebryo/corelibs/nimain/NiAVObject.inl:303
void NiAVObject_SetWorldScale(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0xac) = value;
}

// @f4 0x140733f90  WindowsKits/8.0/include/um/directxmathconvert.inl:124
namespace ns_DirectX_XMConvertVectorUIntToFloat {
// src: PC_PDB_2019 0x140733f90, DirectXMath (DirectXMathConvert.inl), XMConvertVectorUIntToFloat

typedef __m128 XMVECTOR;
typedef const XMVECTOR& FXMVECTOR;

extern const __m128 DirectX_g_XMNegativeZero;   // g_XMNegativeZero
extern const __m128 DirectX_g_XMFixUnsigned;   // g_XMFixUnsigned

namespace DirectX
{
    XMVECTOR XMConvertVectorUIntToFloat(FXMVECTOR VUInt, unsigned int DivExponent)
    {
        // For the values that are higher than 0x7FFFFFFF, a fixup is needed
        XMVECTOR vMask = _mm_and_ps(VUInt, DirectX_g_XMNegativeZero);
        // Force all values positive
        XMVECTOR vResult = _mm_xor_ps(VUInt, vMask);
        // Convert to floats
        vResult = _mm_cvtepi32_ps(_mm_castps_si128(vResult));
        // Convert 0x80000000 -> 0xFFFFFFFF
        __m128i iMask = _mm_srai_epi32(_mm_castps_si128(vMask), 31);
        // For only the ones that are too big, add the fixup
        vMask = _mm_and_ps(_mm_castsi128_ps(iMask), DirectX_g_XMFixUnsigned);
        vResult = _mm_add_ps(vResult, vMask);
        // Apply the divisor 2^-DivExponent
        unsigned int uScale = 0x3F800000U - (DivExponent << 23);
        // Splat
        iMask = _mm_set1_epi32(uScale);
        vResult = _mm_mul_ps(vResult, _mm_castsi128_ps(iMask));
        return vResult;
    }
}
}   // namespace ns_DirectX_XMConvertVectorUIntToFloat

// @f4 0x140733fd0  WindowsKits/8.0/include/um/directxmathconvert.inl:518
// src: Gamebryo NiPoint3
struct LocalNiPoint3
{
    float x, y, z;
};

// Reasoned: a point loaded into a vector (x, y, z, 0).
__m128 DirectX_XMLoadFloat3(const LocalNiPoint3& p)
{
    __m128 xy = _mm_unpacklo_ps(_mm_load_ss(&p.x), _mm_load_ss(&p.y));
    return _mm_movelh_ps(xy, _mm_load_ss(&p.z));
}

// @f4 0x140734220  WindowsKits/8.0/include/um/directxpackedvector.inl:1392
namespace ns_DirectX_PackedVector_XMStoreHalf2 {
struct Vec { float x, y, z, w; };

extern "C" uint16_t DirectX_PackedVector_XMConvertFloatToHalf(float f);

void DirectX_PackedVector_XMStoreHalf2(uint16_t* pDestination, Vec* V)
{
    __m128 v0 = _mm_load_ps(&V->x);
    pDestination[0] = DirectX_PackedVector_XMConvertFloatToHalf(_mm_cvtss_f32(v0));
    __m128 v1 = _mm_load_ss(&V->y);
    pDestination[1] = DirectX_PackedVector_XMConvertFloatToHalf(_mm_cvtss_f32(v1));
}
}   // namespace ns_DirectX_PackedVector_XMStoreHalf2

// @f4 0x142a63f10  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSTempEffectGeometryDecal {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSTempEffectGeometryDecal();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSTempEffectGeometryDecal()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSTempEffectGeometryDecal);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSTempEffectGeometryDecal

// @f4 0x142a63f20  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSTempEffectGeometryDecal {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSTempEffectGeometryDecal();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSTempEffectGeometryDecal()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSTempEffectGeometryDecal);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSTempEffectGeometryDecal

// @f4 0x142a63f30  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSTempEffectGeometryDecal {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSTempEffectGeometryDecal();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSTempEffectGeometryDecal()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSTempEffectGeometryDecal);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSTempEffectGeometryDecal

// @f4 0x142a63f40  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSTempEffectGeometryDecal {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSTempEffectGeometryDecal();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSTempEffectGeometryDecal()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSTempEffectGeometryDecal);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSTempEffectGeometryDecal

// @f4 0x142a63f50  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSTempEffectGeometryDecal();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSTempEffectGeometryDecal()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSTempEffectGeometryDecal);
}

// @f4 0x142a63f60  shared/tempeffects/BSTempEffectGeometryDecal.cpp:55
namespace ns_init_BSTempEffectGeometryDecal_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSTempEffectGeometryDecal_ms_RTTI;
extern TypeInfo BSTempEffect_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSTempEffectGeometryDecal type by name.  src: STRING "BSTempEffectGeometryDecal"
void init_BSTempEffectGeometryDecal_ms_RTTI()
{
    NiRTTI_ctor(&BSTempEffectGeometryDecal_ms_RTTI, "BSTempEffectGeometryDecal", &BSTempEffect_ms_RTTI);
}
}   // namespace ns_init_BSTempEffectGeometryDecal_ms_RTTI

// @f4 0x142a63f80  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BSTempEffectGeometryDecal[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BSTempEffectGeometryDecal()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BSTempEffectGeometryDecal, 0);
}

// @f4 0x142a63ff0  shared/tempeffects/BSTempEffectGeometryDecal.cpp:58
namespace ns_init_sSkinnedDecalTempEffectFactory {
extern unsigned char sSkinnedDecalTempEffectFactory[];
void ITempEffectFactory_RegisterFactory(unsigned char, void*);
void atexit_atonexit(void (*)());
void atexit_sSkinnedDecalTempEffectFactory();

void init_sSkinnedDecalTempEffectFactory()
{
    ITempEffectFactory_RegisterFactory(3, sSkinnedDecalTempEffectFactory);
    atexit_atonexit(atexit_sSkinnedDecalTempEffectFactory);
}
}   // namespace ns_init_sSkinnedDecalTempEffectFactory

// @f4 0x142bbd3e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSTempEffectGeometryDecal {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSTempEffectGeometryDecal()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSTempEffectGeometryDecal

// @f4 0x142bbd3f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSTempEffectGeometryDecal {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSTempEffectGeometryDecal()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSTempEffectGeometryDecal

// @f4 0x142bbd400
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSTempEffectGeometryDecal {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSTempEffectGeometryDecal()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSTempEffectGeometryDecal

// @f4 0x142bbd410
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSTempEffectGeometryDecal {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSTempEffectGeometryDecal()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSTempEffectGeometryDecal

// @f4 0x142bbd420
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSTempEffectGeometryDecal()
{
}

// @f4 0x142bbd470
namespace ns_atexit_sSkinnedDecalTempEffectFactory {
extern unsigned char ITempEffectFactory_vftable[];
extern unsigned char ConcreteTempEffectFactory_BSTempEffectGeometryDecal_3_vftable[];
extern void* sSkinnedDecalTempEffectFactory;
void ITempEffectFactory_UnregisterFactory(unsigned char);

void* atexit_sSkinnedDecalTempEffectFactory()
{
    sSkinnedDecalTempEffectFactory = ConcreteTempEffectFactory_BSTempEffectGeometryDecal_3_vftable;
    ITempEffectFactory_UnregisterFactory(3);
    sSkinnedDecalTempEffectFactory = ITempEffectFactory_vftable;
    return ITempEffectFactory_vftable;
}
}   // namespace ns_atexit_sSkinnedDecalTempEffectFactory
