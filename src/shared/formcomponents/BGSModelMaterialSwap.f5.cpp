// Functions of shared/formcomponents/BGSModelMaterialSwap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>

// @f4 0x1400532a0  shared/formcomponents/BGSModelMaterialSwap.cpp:347
class BSFixedString;
extern void BSFixedString_ctor(BSFixedString *);
extern void BSFixedString_ctor_char(BSFixedString *, const char *);
extern void BSFixedString_dtor(BSFixedString *);
extern unsigned BSFixedString_QLength(const BSFixedString *self);
extern const char *BSFixedString_QString(const BSFixedString *self);
extern BSFixedString &BSFixedString_operator_shl(BSFixedString *self, const char *apString);

class BSFixedString {
public:
  const char *entry;
  BSFixedString() { BSFixedString_ctor(this); }
  BSFixedString(const char *apString) { BSFixedString_ctor_char(this, apString); }
  ~BSFixedString() { BSFixedString_dtor(this); }
  unsigned QLength() const { return BSFixedString_QLength(this); }
  const char *QString() const { return BSFixedString_QString(this); }
  BSFixedString &operator=(const char *apString) {
    return BSFixedString_operator_shl(this, apString);
  }
  bool operator!=(const BSFixedString &other) const {
    return entry != other.entry;
  }
};

struct NiRTTI {
  const char *name;
  const NiRTTI *parent;
};
extern NiRTTI BSLightingShaderProperty_ms_RTTI, BSEffectShaderProperty_ms_RTTI;

class NiObject {
public:
  virtual ~NiObject();
  virtual void DeleteThis();
  virtual const NiRTTI *GetRTTI() const;
  virtual void *IsNode();
  virtual const void *IsNodeConst() const;
  virtual void *IsSwitchNode();
  virtual void *IsFadeNode();
  bool IsKindOf(const NiRTTI *type) const {
    for (const NiRTTI *it = GetRTTI(); it; it = it->parent)
      if (it == type)
        return true;
    return false;
  }
};

class NiAVObject : public NiObject {
public:
  unsigned char sceneState[0x100];
  unsigned __int64 flags;
  bool IsFlagged() const { return ((flags >> 23) & 1) != 0; }
};

struct BSShaderMaterial {
  unsigned char state[0x30];
  int uses;
};
struct BSEffectShaderMaterial : BSShaderMaterial {
  unsigned char effectState[0x50];
  float colorRemap;
};
struct BSLightingShaderMaterial : BSShaderMaterial {
  unsigned char lightingState[0x84];
  float colorRemap;
};

class BSShaderProperty;
extern void BSShaderProperty_SetMaterial(BSShaderProperty *self, BSShaderMaterial *apMaterial,
                          bool abUnique);

class BSShaderProperty : public NiObject {
public:
  unsigned char objectState[8];
  BSFixedString name;
  unsigned char propertyState[0x18];
  unsigned __int64 flags;
  unsigned char shaderState[0x20];
  BSShaderMaterial *material;
  void SetMaterial(BSShaderMaterial *apMaterial, bool abUnique) {
    BSShaderProperty_SetMaterial(this, apMaterial, abUnique);
  }
};
class BSLightingShaderProperty : public BSShaderProperty {};
class BSEffectShaderProperty : public BSShaderProperty {};

class BSTextureSet;
class BSShaderData;
class BSGeometry {
public:
  unsigned char geometryState[0x138];
  BSShaderProperty *shaderProperty;
};

struct ID {
  unsigned first;
  unsigned second;
  unsigned third;
};
class BSTextureSet {
public:
  bool GetTextureFileID(int aiType, ID &arResult) const;
};
extern bool BSTextureSet_GetTextureFileID(const BSTextureSet *self, int aiType, ID *arResult);
inline bool BSTextureSet::GetTextureFileID(int aiType, ID &arResult) const {
  return BSTextureSet_GetTextureFileID(this, aiType, &arResult);
}

class BSShaderData {
public:
  unsigned char dataState[0x148];
  unsigned char flag;
  unsigned char moreState[0x87];
  BSTextureSet *textureSet;
};
extern void BSShaderData_ApplyMaterialData(BSShaderData *self, BSGeometry *apTarget, bool abSwap);

class BGSMaterialSwap;
extern bool BGSMaterialSwap_GetSwapMaterial(const BGSMaterialSwap *self,
                          const BSFixedString &arcBase,
                          BSFixedString &arcSwap);
extern float BGSMaterialSwap_GetColorRemappingIndex(const BGSMaterialSwap *self,
                           const BSFixedString &arcBaseMaterial);
class BGSMaterialSwap {
public:
  bool GetSwapMaterial(const BSFixedString &arcBase,
                       BSFixedString &arcSwap) const {
    return BGSMaterialSwap_GetSwapMaterial(this, arcBase, arcSwap);
  }
};

struct MaterialEntry {
  unsigned char entryState[0x20];
  BSShaderData *data;
};
struct EntryQueue {
  unsigned char queueState[24];
};
extern void BSResource_EntryQueue_Push_BSShaderData(EntryQueue *self, MaterialEntry *apEntry);
struct MaterialDB {
  unsigned char dbState[0x100700];
  struct {
    EntryQueue Queues[32];
    volatile unsigned uiStep;
    void Push(MaterialEntry *apEntry, unsigned auiStepDelay) {
      auiStepDelay += uiStep;
      auiStepDelay &= 31;
      BSResource_EntryQueue_Push_BSShaderData(&Queues[auiStepDelay], apEntry);
    }
  } ReleaseQueueData;
};
extern MaterialDB *BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(MaterialEntry *apEntry);
struct MaterialHandle {
  MaterialEntry *entry;
  MaterialHandle() : entry(0) {}
  ~MaterialHandle() {
    MaterialEntry *e = entry;
    if (e) {
      MaterialDB *db = BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
      if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(e))
        db->ReleaseQueueData.Push(e, 31);
    }
  }
};
extern int BSMaterialDB_Demand_BSResource(const char *apNameText, MaterialHandle *arResult,
                         bool abForceReload);

class QueuedHandles {
public:
  void AddRequest(const ID &arID, bool abAllowSearch, bool abIsCubeMap,
                  unsigned auiLoadLevel, bool abReplicateCubeMap, bool abIsSRGB,
                  bool aAllowDegrade);
};
extern void BSTextureDB_QueuedHandles_AddRequest_BSResource(QueuedHandles *self, const ID *arID,
                          bool abAllowSearch, bool abIsCubeMap,
                          unsigned auiLoadLevel, bool abReplicateCubeMap,
                          bool abIsSRGB, bool aAllowDegrade);
inline void QueuedHandles::AddRequest(const ID &arID, bool abAllowSearch,
                                      bool abIsCubeMap, unsigned auiLoadLevel,
                                      bool abReplicateCubeMap, bool abIsSRGB,
                                      bool aAllowDegrade) {
  BSTextureDB_QueuedHandles_AddRequest_BSResource(this, &arID, abAllowSearch, abIsCubeMap, auiLoadLevel,
                abReplicateCubeMap, abIsSRGB, aAllowDegrade);
}

extern const char *BSstristr_BGSModelMaterialSwap(const char *apString1, const char *apString2);
extern int BSsprintf_char_uint64(char *apDest, unsigned __int64 auiSize,
                         const char *apFormat, ...);
extern void NiObjectNET_SetName(BSShaderProperty *self, BSFixedString &&amName);
extern bool bRenamePropertiesOnMaterialSwap_uValue_str;

class IRendererResourceManager {
public:
  virtual ~IRendererResourceManager();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3();
  virtual void CreateTriShapeRendererData();
  virtual void CreateSubIndexTriShape();
  virtual void IncRefTriShape();
  virtual void DecRefTriShape();
  virtual void slot8();
  virtual void slot9();
  virtual void IncRefDynamicTriShape();
  virtual void DecRefDynamicTriShape();
  virtual void ConvertBSTriShapeToBSDynamicTriShape();
  virtual void Process(BSGeometry *apGeom);
};
extern IRendererResourceManager *IRendererResourceManager_pInstance;

struct lambda_c3b424f439fe39a17dbd1b48dabfcd62 {
  float *colorRemap;
  BGSMaterialSwap *const *swap;
  QueuedHandles *const *handles;
  NiAVObject *const *root;
  float *defaultRemap;
  int operator()(BSGeometry *apGeom) const;
};

// src: PC_PDB_2019 0x1400532a0
int lambda_c3b424f439fe39a17dbd1b48dabfcd62::operator()(
    BSGeometry *apGeom) const {
  BSShaderProperty *prop = apGeom->shaderProperty;
  bool isLighting = prop && prop->IsKindOf(&BSLightingShaderProperty_ms_RTTI);
  BSLightingShaderProperty *lighting =
      isLighting ? static_cast<BSLightingShaderProperty *>(prop) : 0;
  bool isEffect = prop && prop->IsKindOf(&BSEffectShaderProperty_ms_RTTI);
  BSEffectShaderProperty *effect =
      isEffect ? static_cast<BSEffectShaderProperty *>(prop) : 0;
  if (lighting || effect) {
    float fRemap = *colorRemap;
    bool bApplied = false;
    if (prop->name.QLength()) {
      if (*swap) {
        const char *base = BSstristr_BGSModelMaterialSwap(prop->name.QString(), "data\\materials\\");
        if (base) {
          base += 15;
        } else {
          base = BSstristr_BGSModelMaterialSwap(prop->name.QString(), "materials\\");
          if (base)
            base += 10;
          else
            base = prop->name.QString();
        }
        if (base) {
          BSFixedString ctest;
          BSFixedString cswap(base);
          BSFixedString cswapMatName;
          char cfileBuf[260];
          if (*swap && (*swap)->GetSwapMaterial(cswap, cswapMatName) &&
              cswap != cswapMatName && cswapMatName.QLength()) {
            BSsprintf_char_uint64(cfileBuf, 260, "data\\materials\\%s",
                          cswapMatName.QString());
            ctest = cfileBuf;
          }
          if (ctest.QLength()) {
            MaterialHandle mathandle;
            if (BSMaterialDB_Demand_BSResource(ctest.QString(), &mathandle, false) == 0 &&
                mathandle.entry->data) {
              BSShaderData *data = mathandle.entry->data;
              if (*handles) {
                for (unsigned i = 0; i < 10; ++i) {
                  ID id;
                  id.first = 0;
                  id.second = 0;
                  id.third = 0;
                  if (data->textureSet->GetTextureFileID(i, id)) {
                    bool bSRGB = false;
                    if (i == 0 || i == 3 || i == 4)
                      bSRGB = true;
                    if (i == 3 && data->flag)
                      bSRGB = false;
                    (*handles)->AddRequest(id, true, false, 0, false, bSRGB,
                                           true);
                  }
                }
              } else {
                BSShaderData_ApplyMaterialData(data, apGeom, true);
                if (bRenamePropertiesOnMaterialSwap_uValue_str)
                  NiObjectNET_SetName(prop, static_cast<BSFixedString &&>(ctest));
                bApplied = true;
              }
            }
          }
          if (fRemap == FLT_MAX)
            fRemap = BGSMaterialSwap_GetColorRemappingIndex(*swap, cswap);
        }
      }
      if (!bApplied) {
        NiAVObject *node = *root;
        if (!node->IsFlagged() && node->IsFadeNode() && !*handles)
          IRendererResourceManager_pInstance->Process(apGeom);
      }
    }
    if (!*handles) {
      if (fRemap == FLT_MAX)
        fRemap = *defaultRemap;
      if (fRemap < FLT_MAX) {
        if (prop->material->uses == 0)
          prop->SetMaterial(prop->material, true);
        if (effect) {
          if (effect->material)
            static_cast<BSEffectShaderMaterial *>(effect->material)->colorRemap =
                fRemap;
        } else if ((lighting->flags & 0x10) > 0) {
          static_cast<BSLightingShaderMaterial *>(lighting->material)
              ->colorRemap = fRemap;
        }
      }
    }
  }
  return 0;
}
