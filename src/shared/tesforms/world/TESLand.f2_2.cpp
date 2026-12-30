// Functions of shared/tesforms/world/TESLand in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <math.h>
#include "MemoryManager.h"
#include "types/BGSMaterialType.h"
#include "types/BGSTerrainChunk.h"

// @f4 0x1403a63a0  shared/tesforms/world/TESLand.cpp:5598
namespace ns_TESObjectLAND_InitDistantTextureBlending {
struct NiPoint2 {
  float x, y;
  NiPoint2(float a, float b) : x(a), y(b) {}
};
struct TexCoord {
  float x, y, z, w;
  TexCoord(const TexCoord &t) : x(t.x), y(t.y), z(t.z), w(t.w) {}
};
struct NiTexture {
  virtual ~NiTexture();
  virtual void DeleteThis();
  volatile long references;
  unsigned long IncRefCount() { return _InterlockedIncrement(&references); }
  unsigned long DecRefCount() {
    unsigned long count = _InterlockedDecrement(&references);
    if (!count)
      DeleteThis();
    return count;
  }
};
struct TextureRef {
  NiTexture *ptr;
  void operator=(NiTexture *texture) {
    NiTexture *previous = ptr;
    if (previous != texture) {
      if (texture)
        texture->IncRefCount();
      ptr = texture;
      if (previous)
        previous->DecRefCount();
    }
  }
};
struct TerrainMaterial {
  char shaderParameters[0x158];
  TextureRef diffuse, normal, noise;
  TexCoord uv;
};
struct ShaderProperty {
  char propertyState[0x58];
  TerrainMaterial *material;
};
struct BSGeometry {
  char geometryState[0x138];
  ShaderProperty *shader;
};
struct SceneObject;
struct ObjectMethods {
  void *objectQueries[8];
  BSGeometry *(*asGeometry)(SceneObject *);
};
struct SceneObject {
  ObjectMethods *methods;
};
struct NiNode {
  char nodeState[0x128];
  SceneObject **m_kChildren_m_pBase;
  unsigned short capacity, extent;
  SceneObject *childAt(unsigned short index) const {
    if (extent <= index)
      return 0;
    return m_kChildren_m_pBase[index];
  }
};
struct LoadedLandData {
  NiNode *quadrants[4];
  char surfaceData[0x6540];
  int cellX, cellY;
};
struct TESObjectLAND {
  char formState[0x40];
  LoadedLandData *data;
    void InitDistantTextureBlending();
};
struct TerrainBlock {
  char blockState[0x40];
  unsigned flags;
  unsigned levelState;
  short x, y;
};
struct TerrainTile {
  TerrainBlock *block;
};
struct TES;
struct WorldSpace;
struct TerrainManager;
extern NiPoint3 NiPoint3_ZERO;
extern NiPoint2 NiPoint2_ZERO;
extern TexCoord NiColorA_BLACK;
extern TES *tes_2;
extern NiTexture *BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;
extern WorldSpace *TES_GetWorldSpace(TES *);
extern TerrainManager *TESWorldSpace_GetTerrainManager(WorldSpace *, bool);
extern TerrainTile *BGSTerrainManager_GetChunkForPoint(TerrainManager *, const NiPoint3 &, unsigned);
extern NiTexture *BGSTerrainChunk_GetTexture(TerrainTile *, unsigned);
extern NiTexture *BGSTerrainChunk_QNoiseTexture();
extern NiTexture *BGSTerrainChunk_QDetailNormalTexture();

void TESObjectLAND::InitDistantTextureBlending() {
  NiPoint3 kcellcenter = NiPoint3_ZERO;
  kcellcenter.x = (this->data->cellX + 0.5f) * 4096.0f;
  kcellcenter.y = (this->data->cellY + 0.5f) * 4096.0f;
  TerrainManager *manager =
      TES_GetWorldSpace(tes_2)
          ? TESWorldSpace_GetTerrainManager(TES_GetWorldSpace(tes_2), false)
          : 0;
  TerrainTile *tile = manager ? BGSTerrainManager_GetChunkForPoint(manager, kcellcenter, 0) : 0;
  NiTexture *diffuse = tile ? BGSTerrainChunk_GetTexture(tile, BGSTerrainChunk::CHUNK_TEXTURE_DIFFUSE) : 0;
  NiTexture *normal = BGSTerrainChunk_QNoiseTexture();
  NiTexture *noise = BGSTerrainChunk_QDetailNormalTexture();
  NiPoint2 kcellOffset = NiPoint2_ZERO;
  for (int i = 0; i < 4; ++i) {
    NiNode *node = this->data->quadrants[i];
    if (!node || !manager)
      continue;
    SceneObject *child = node->childAt(0);
    ShaderProperty *shader = child->methods->asGeometry(child)->shader;
    if (!shader)
      continue;
    TerrainMaterial *material = shader->material;
    if (material->diffuse.ptr && material->diffuse.ptr != BSGraphics_gState_pDefaultTextureNormalMap_m_pObject)
      continue;
    material->diffuse = diffuse;
    if (normal)
      material->normal = normal;
    else
      material->normal = BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;
    if (noise)
      material->noise = noise;
    else
      material->noise = BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;
    TexCoord kbaseCoord = NiColorA_BLACK;
    switch (i) {
    case 0:
      kcellOffset = NiPoint2(0, 0);
      break;
    case 1:
      kcellOffset = NiPoint2(0.5f, 0);
      break;
    case 2:
      kcellOffset = NiPoint2(0, 0.5f);
      break;
    case 3:
      kcellOffset = NiPoint2(0.5f, 0.5f);
      break;
    }
    if (tile) {
      LoadedLandData *data = this->data;
      TerrainBlock *block = tile->block;
      float cx = static_cast<float>(data->cellX),
            cy = static_cast<float>(data->cellY);
      float scale = 1.0f / ((block->flags >> 21) & 0x3fcu);
      kbaseCoord.x = (cx - block->x + kcellOffset.x) * scale;
      kbaseCoord.y = (cy - block->y + kcellOffset.y) * scale;
      while (kbaseCoord.x > 1)
        kbaseCoord.x -= 1;
      while (kbaseCoord.x < 0)
        kbaseCoord.x += 1;
      while (kbaseCoord.y > 1)
        kbaseCoord.y -= 1;
      while (kbaseCoord.y < 0)
        kbaseCoord.y += 1;
      material->uv = kbaseCoord;
    }
  }
}
}   // namespace ns_TESObjectLAND_InitDistantTextureBlending

// @f4 0x1403a7190  shared/tesforms/world/TESLand.cpp:5778
namespace ns_TESObjectLAND_LoadedLandData_InitSDM {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *) throw();
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool) throw();
extern __declspec(thread) unsigned etMemContextS;
struct AutoMemContext {
  unsigned previous;
  AutoMemContext(unsigned context) throw() : previous(etMemContextS) {
    etMemContextS = context;
  }
  ~AutoMemContext() throw() { etMemContextS = previous; }
};
static inline MemoryManager *GetMemoryManager() throw() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer);
}
static inline void *Allocate(size_t size) throw() {
  return MemoryManager_Allocate(GetMemoryManager(), size, 0, false);
}
template <class T> static inline T *AllocateArray(size_t count) throw() {
  return static_cast<T *>(Allocate(count * sizeof(T)));
}
class BGSTextureSet {
public:
  char data[0x350];
  BGSTextureSet() throw();
  static void *operator new(size_t size) throw() { return Allocate(size); }
};
class TESLandTexture {
public:
  char form[0x20];
  BGSTextureSet *pTextureSet;
  char surfaceData[8];
  BGSMaterialType *pMaterialType;
  char rest[0x18];
  TESLandTexture() throw();
  static void *operator new(size_t size) throw() { return Allocate(size); }
};
class BGSDefaultObjectManager {
public:
  char form[0x10];
  unsigned iFormFlags;
  char objects[0xbc];
  BGSMaterialType *pDefaultMaterial;
  bool IsInitialized() const { return (iFormFlags >> 3) & 1; }
};
struct NiPoint2 {
  float x, y;
  NiPoint2() {}
  NiPoint2(float a, float b) : x(a), y(b) {}
};
struct NiColorA {
  float r, g, b, a;
  NiColorA() throw() : r(0.0f), g(0.0f), b(0.0f), a(0.0f) {}
  NiColorA(float fr, float fg, float fb, float fa) throw()
      : r(fr), g(fg), b(fb), a(fa) {}
  static void *operator new[](size_t size) throw() { return Allocate(size); }
};
extern int BSsprintf_char_uint64(char *, size_t, const char *, ...) throw();
extern void BGSTextureSet_SetBGSTextureFilename(BGSTextureSet *, int, const char *) throw();
extern BGSDefaultObjectManager &BSTSingletonImplicit_BGSDefaultObjectManager_QInstance() throw();
extern const char *TESObjectLAND_sDefaultLandDiffuseTexture_uValue_str, *TESObjectLAND_sDefaultLandNormalTexture_uValue_str, *TESObjectLAND_sDefaultLandSpecularTexture_uValue_str;
extern float fLandTextureTilingMult_uValue_str;
extern unsigned short *pDefTriListBLOCK;
extern NiPoint3 *ppDefVertexBLOCK[4];
extern float pXOffsetBLOCK[4];
extern float pYOffsetBLOCK[4];
extern NiColorA *pDefColorBLOCK;
extern NiPoint3 *pDefNormalBLOCK;
extern NiPoint2 *pDefTextureBLOCK;
extern unsigned char *pDefNormalSetBLOCK;
extern TESLandTexture *pDefText;
extern BGSTextureSet *pDefTextTexSet;
class TESObjectLAND {
public:
  class LoadedLandData {
  public:
    static void InitSDM() throw();
  };
};
// src: PC_PDB_2019 0x1403a7190
void TESObjectLAND::LoadedLandData::InitSDM() throw() {
  AutoMemContext context(0x69);
  if (!pDefText) {
    char strname[260];
    pDefTextTexSet = new BGSTextureSet;
    BSsprintf_char_uint64(strname, 260, "Landscape\\%s", TESObjectLAND_sDefaultLandDiffuseTexture_uValue_str);
    BGSTextureSet_SetBGSTextureFilename(pDefTextTexSet, 0, strname);
    BSsprintf_char_uint64(strname, 260, "Landscape\\%s", TESObjectLAND_sDefaultLandNormalTexture_uValue_str);
    BGSTextureSet_SetBGSTextureFilename(pDefTextTexSet, 1, strname);
    BSsprintf_char_uint64(strname, 260, "Landscape\\%s", TESObjectLAND_sDefaultLandSpecularTexture_uValue_str);
    BGSTextureSet_SetBGSTextureFilename(pDefTextTexSet, 7, strname);
    pDefText = new TESLandTexture;
    pDefText->pTextureSet = pDefTextTexSet;
    if (BSTSingletonImplicit_BGSDefaultObjectManager_QInstance().IsInitialized())
      pDefText->pMaterialType = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance().pDefaultMaterial;
    pDefTriListBLOCK = AllocateArray<unsigned short>(16 * 16 * 6);
    int index = 0;
    for (short y = 0; y < 16; ++y) {
      for (short x = 0; x < 16; ++x) {
        if ((x ^ y) & 1) {
          pDefTriListBLOCK[index++] = (y + 1) * 17 + x;
          pDefTriListBLOCK[index++] = y * 17 + x;
          pDefTriListBLOCK[index++] = y * 17 + x + 1;
          pDefTriListBLOCK[index++] = y * 17 + x + 1;
          pDefTriListBLOCK[index++] = (y + 1) * 17 + x + 1;
          pDefTriListBLOCK[index++] = (y + 1) * 17 + x;
        } else {
          pDefTriListBLOCK[index++] = (y + 1) * 17 + x + 1;
          pDefTriListBLOCK[index++] = (y + 1) * 17 + x;
          pDefTriListBLOCK[index++] = y * 17 + x;
          pDefTriListBLOCK[index++] = y * 17 + x;
          pDefTriListBLOCK[index++] = y * 17 + x + 1;
          pDefTriListBLOCK[index++] = (y + 1) * 17 + x + 1;
        }
      }
    }
    float tiles = fLandTextureTilingMult_uValue_str;
    if (tiles == 0.0f)
      tiles = 16.0f;
    float scale = 4.0f / tiles;
    pDefColorBLOCK = new NiColorA[17 * 17];
    pDefNormalBLOCK = AllocateArray<NiPoint3>(17 * 17);
    pDefNormalSetBLOCK = AllocateArray<unsigned char>(17 * 17);
    pDefTextureBLOCK = AllocateArray<NiPoint2>(17 * 17);
    int vertex = 0;
    for (short y = 0; y < 17; ++y) {
      for (short x = 0; x < 17; ++x) {
        pDefColorBLOCK[vertex] = NiColorA(1.0f, 1.0f, 1.0f, 0.0f);
        NiPoint3 &normal = pDefNormalBLOCK[vertex];
        normal.x = 0.0f;
        normal.y = 0.0f;
        normal.z = 1.0f;
        pDefNormalSetBLOCK[vertex] = 1;
        pDefTextureBLOCK[vertex] = NiPoint2((float)x / scale, (float)y / scale);
        ++vertex;
      }
    }
    pXOffsetBLOCK[0] = -2048.0f;
    pYOffsetBLOCK[0] = -2048.0f;
    pXOffsetBLOCK[1] = 0.0f;
    pYOffsetBLOCK[1] = -2048.0f;
    pXOffsetBLOCK[2] = -2048.0f;
    pYOffsetBLOCK[2] = 0.0f;
    pXOffsetBLOCK[3] = 0.0f;
    pYOffsetBLOCK[3] = 0.0f;
    for (int quad = 0; quad < 4; ++quad) {
      ppDefVertexBLOCK[quad] = AllocateArray<NiPoint3>(17 * 17);
      int quadVertex = 0;
      for (short y = 0; y < 17; ++y) {
        for (short x = 0; x < 17; ++x) {
          NiPoint3 &point = ppDefVertexBLOCK[quad][quadVertex++];
          float fy = (float)(y * 128) + pYOffsetBLOCK[quad];
          float fx = (float)(x * 128) + pXOffsetBLOCK[quad];
          point.y = fy;
          point.z = -2048.0f;
          point.x = fx;
        }
      }
    }
  }
}
}   // namespace ns_TESObjectLAND_LoadedLandData_InitSDM

// @f4 0x1403a9250  shared/tesforms/world/TESLand.cpp:1033
namespace ns_TESLand_lambda_1dca6b4e_operator_call {
// addr: 0x1403a9250
// src: reasoned, PC_PDB_2019 0x1403a9250
// TESLand height loading lambda, accumulates deltas into the height grid and tracks min and max

struct LoadedLandData
{
    char pad00[0x20];
    float fHeights[0x18e6];   // 0x20
    float fMinHeight;         // 0x63b8
    float fMaxHeight;         // 0x63bc
};

class LocalTESLand
{
public:
    char pad00[0x40];
    LoadedLandData* pLoadedData;   // 0x40
};

struct HeightLambda
{
    LocalTESLand* pThis;   // 0x00
    uint32_t* puiIndex;         // 0x08
    float* pfHeight;            // 0x10
    const char** ppData;        // 0x18
    float* pfValue;             // 0x20

    void TESLand_lambda_1dca6b4e_operator_call(uint32_t auiCount) const;
};

void HeightLambda::TESLand_lambda_1dca6b4e_operator_call(uint32_t auiCount) const
{
    float* pDest = &pThis->pLoadedData->fHeights[*puiIndex];
    for (uint32_t i = 0; i < auiCount; ++i)
    {
        *pfHeight += (float)**ppData;
        ++*ppData;
        modff(*pfHeight, pfValue);
        *pfValue *= 8.0f;
        if (*pfValue < pThis->pLoadedData->fMinHeight)
            pThis->pLoadedData->fMinHeight = *pfValue;
        else if (*pfValue > pThis->pLoadedData->fMaxHeight)
            pThis->pLoadedData->fMaxHeight = *pfValue;
        pDest[i] = *pfValue;
    }
}
}   // namespace ns_TESLand_lambda_1dca6b4e_operator_call
