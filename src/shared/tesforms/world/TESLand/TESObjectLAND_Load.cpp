#include "f4_common.h"
#include <float.h>
#include <string.h>
#include <math.h>
#include "MemoryManager.h"
#include "TESForm.h"
#include "NiPointer.h"
#include "BSTArray_inst.h"
#include "hknpCollisionTypes.h"
#include "hkPlanarPrelude.h"
#include "shared/TESChildCell.h"

enum LandChunk {
  CHUNK_ATXT = 0x54585441,
  CHUNK_BTXT = 0x54585442,
  CHUNK_DATA = 0x41544144,
  CHUNK_MPCD = 0x4443504d,
  CHUNK_VCLR = 0x524c4356,
  CHUNK_VHGT = 0x54474856,
  CHUNK_VNML = 0x4c4d4e56,
  CHUNK_VTXT = 0x54585456
};
enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_LAND = 5 };

extern __declspec(thread) unsigned etMemContextS;
extern __declspec(thread) bool TESDataHandler_bHotLoading;

struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned id) : previous(etMemContextS) {
    etMemContextS = id;
  }
  ~MemoryContext() { etMemContextS = previous; }
};

class TESFile {
public:
  char fileState[0x2b8];
  unsigned uiChunkSize;
};
extern ENUM_FORM_ID TESFile_GetTESForm(TESFile *self);
extern bool TESFile_GetActive(const TESFile *self);
extern CHUNK_ID TESFile_GetTESChunk(TESFile *self);
extern bool TESFile_GetChunkData_uint(TESFile *self, void *apData, unsigned int auiMaxSize);
extern bool TESFile_NextChunk(TESFile *self);
extern bool TESObjectCELL_GetLoadingTempData();
extern void *operator_new(unsigned __int64 aSize);

extern void TESForm_LoadForm(TESForm *self, TESFile *apFile);
extern void TESForm_AddCompileIndex(unsigned int &aiID, TESFile *apFile);
extern TESForm *TESForm_GetFormByNumericID(unsigned int aiSearchID);
extern void TESForm_SetInitialized(TESForm *self, bool abInit);

class QueuedFile {
public:
  void IncRefCount();
  void DecRefCount();
  QueuedFile(IO_TASK_PRIORITY aePriority, QueuedFile *apParent, bool abFlag);
  static void *operator new(size_t size) { return operator_new(size); }
  char data[0x60];
};
extern NiPointer<QueuedFile>& NiPointer_QueuedFile_operator_assign_ExtraDataObjects(NiPointer<QueuedFile> *self,
                                            QueuedFile *apObject);

class TESLandTexture : public TESForm {
public:
  bool IsQueueable() const { return (iFormFlags >> 3) & 1; }
};
extern void TESLandTexture_QueueTexture(TESLandTexture *self, IO_TASK_PRIORITY aePriority,
                          QueuedFile *apParent);
extern TESLandTexture *pDefText;

typedef BSTArray<hkRefPtr<const hknpShape>, BSTArrayHeapAllocator> HfCollisionArray;
extern void CellHfCollision_LoadChunkData(TESFile &arFile, HfCollisionArray &arLoadHfDataA);

struct LandColor {
  unsigned char r, g, b;
};
struct LandNormal {
  unsigned char x, y, z;
};
struct HeightExtents {
  float fMin, fMax;
};
class TESObjectCELL;

struct OBJ_LAND {
  unsigned iFlags;
  bool TestFlag(unsigned bit) const { return (iFlags >> bit) & 1; }
};
struct VHGT_DATA {
  float fOffset;
  signed char cData[33 * 33];
  char unused[3];
};
union TEX_DATA {
  struct {
    unsigned uiFormID;
    unsigned char cQuadrant;
    unsigned char cPad;
    unsigned short sLayer;
  } fields;
  uint64_t packed;
};
struct VTXT_DATA {
  unsigned short sVertex;
  unsigned short sPad;
  float fPercent;
};

class TESObjectLAND : public TESForm, public TESChildCell {
public:
  struct LoadedLandData;
  OBJ_LAND Data;
  TESObjectCELL *pParentCell;
  NiPointer<QueuedFile> spQueuedTextures;
  LoadedLandData *pLoadedData;

  bool Load(TESFile *pFile) override;
  bool CreateLandscape();
  void SetTexturePercent(unsigned char acBlock, unsigned short asVertIndex,
                     unsigned short asTexIndex, float afPercent);
  void AdjustTextureArrays();
  __forceinline void QueueTexture(TESLandTexture *apTexture) {
    if (!spQueuedTextures)
      NiPointer_QueuedFile_operator_assign_ExtraDataObjects(&spQueuedTextures,
                    new QueuedFile(IO_TASK_PRIORITY_LAND, 0, true));
    TESLandTexture_QueueTexture(apTexture, IO_TASK_PRIORITY_LAND, spQueuedTextures);
  }
};

struct TESObjectLAND::LoadedLandData {
  char blockOrigins[0x20];
  float fHeights[4 * 289];
  char vertexData[0x4860 - 0x1230];
  LandColor Colors[4][289];
  LandNormal Normals[4][289];
  HfCollisionArray HfCollision;
  char collisionData[0x40 - sizeof(HfCollisionArray)];
  HeightExtents Extents;
  TESLandTexture *pDefaultTextures[4];
  TESLandTexture *pLayerTextures[4][12];
  char textureData[8];
  float fBaseHeight;
};

struct HeightRowLoader {
  TESObjectLAND *pLand;
  unsigned &uiBlock;
  float &fLastHeight;
  signed char *&pData;
  float &fBlockHeight;
  void TESLand_lambda_1dca6b4e_operator_call(unsigned int auiCount);
};

// The row loader the game keeps out of line (a lambda in the original).
// @f4-second-body 0x1403a9250
void HeightRowLoader::TESLand_lambda_1dca6b4e_operator_call(unsigned int auiCount) {
  float *pheight = &pLand->pLoadedData->fHeights[uiBlock];
  for (unsigned int i = 0; i < auiCount; ++i) {
    fLastHeight += (float)*pData;
    ++pData;
    modff(fLastHeight, &fBlockHeight);
    fBlockHeight *= 8.0f;
    if (fBlockHeight < pLand->pLoadedData->Extents.fMin)
      pLand->pLoadedData->Extents.fMin = fBlockHeight;
    else if (fBlockHeight > pLand->pLoadedData->Extents.fMax)
      pLand->pLoadedData->Extents.fMax = fBlockHeight;
    *pheight++ = fBlockHeight;
  }
}

// src: PC_PDB_2019 0x14039c5b0
bool TESObjectLAND::Load(TESFile *pFile) {
  MemoryContext context(0x69);
  const unsigned char landFormID = 0x4b;
  if (static_cast<unsigned char>(TESFile_GetTESForm(pFile)) != landFormID)
    return false;
  TESForm_LoadForm(this, pFile);
  int ilayer = -1;
  int iquad = -1;
  bool bcreate = false;
  if (TESFile_GetActive(pFile) || TESObjectCELL_GetLoadingTempData()) {
    if (!Data.TestFlag(10))
      bcreate = true;
  }
  if (TESDataHandler_bHotLoading)
    bcreate = true;
  if (bcreate)
    CreateLandscape();
  bool badjust = false;
  int q, v;
  do {
    switch (static_cast<int>(TESFile_GetTESChunk(pFile))) {
    case CHUNK_DATA: {
      bool bold = Data.TestFlag(10);
      TESFile_GetChunkData_uint(pFile, &Data, sizeof(Data));
      Data.iFlags &= ~8u;
      if (bold)
        Data.iFlags |= 0x400;
      else
        Data.iFlags &= ~0x400u;
      break;
    }
    case CHUNK_VNML:
      if (bcreate && (Data.iFlags & 1)) {
        LandNormal norms[33 * 33];
        TESFile_GetChunkData_uint(pFile, norms, sizeof(norms));
        for (q = 0; q < 4; ++q) {
          int ioffset = (((unsigned)q >> 1) * 33 + (q & 1)) * 16;
          for (v = 0; v < 289; ++v)
            pLoadedData->Normals[q][v] = norms[v / 17 * 33 + v % 17 + ioffset];
        }
      }
      break;
    case CHUNK_VHGT:
      if (bcreate && (Data.iFlags & 1)) {
        VHGT_DATA hgts;
        if (TESFile_GetChunkData_uint(pFile, &hgts, sizeof(hgts))) {
          HeightExtents extents = {FLT_MAX, -FLT_MAX};
          pLoadedData->Extents = extents;
          signed char *pdata = hgts.cData;
          float flastHeight = hgts.fOffset;
          unsigned uisecond = 0;
          for (unsigned uirow = 0; uirow < 33; ++uirow) {
            unsigned uicol = uirow % 17;
            unsigned uiblock = uirow / 17 * 578;
            if (uicol == 0 && uirow / 17 != 0) {
              float *prow = &pLoadedData->fHeights[uiblock];
              // Adjacent quadrants share a row of vertices.
              const float *previous = prow - 306;
              memcpy_s(prow, 17 * sizeof(float), previous, 17 * sizeof(float));
              memcpy_s(prow + 289, 17 * sizeof(float), previous + 289,
                       17 * sizeof(float));
              uisecond = 1;
            }
            uiblock += (uicol + uisecond) * 17;
            float fblockHeight;
            HeightRowLoader docols = {this, uiblock, flastHeight, pdata,
                                      fblockHeight};
            float frowHeight = (float)*pdata + flastHeight;
            docols.TESLand_lambda_1dca6b4e_operator_call(17);
            uiblock += 289;
            pLoadedData->fHeights[uiblock] = fblockHeight;
            ++uiblock;
            docols.TESLand_lambda_1dca6b4e_operator_call(16);
            flastHeight = frowHeight;
          }
          pLoadedData->fBaseHeight =
              (pLoadedData->Extents.fMax + pLoadedData->Extents.fMin) * 0.5f;
          for (int i = 0; i < 4 * 289; ++i)
            pLoadedData->fHeights[i] -= pLoadedData->fBaseHeight;
        }
      }
      break;
    case CHUNK_VCLR:
      if (bcreate && (Data.iFlags & 2)) {
        LandColor clrarray[33 * 33];
        TESFile_GetChunkData_uint(pFile, clrarray, sizeof(clrarray));
        for (q = 0; q < 4; ++q) {
          int ioffset = (((unsigned)q >> 1) * 33 + (q & 1)) * 16;
          for (v = 0; v < 289; ++v) {
            int isrc = ioffset + v / 17 * 33 + v % 17;
            pLoadedData->Colors[q][v].r = clrarray[isrc].r;
            pLoadedData->Colors[q][v].g = clrarray[isrc].g;
            pLoadedData->Colors[q][v].b = clrarray[isrc].b;
          }
        }
      }
      break;
    case CHUNK_BTXT:
      if (bcreate) {
        TEX_DATA texdata;
        memset(&texdata, 0, sizeof(texdata));
        TESFile_GetChunkData_uint(pFile, &texdata, sizeof(texdata));
        TESForm_AddCompileIndex(texdata.fields.uiFormID, pFile);
        pLoadedData->pDefaultTextures[texdata.fields.cQuadrant] =
            dynamic_cast<TESLandTexture *>(TESForm_GetFormByNumericID(texdata.fields.uiFormID));
        TESLandTexture *ptexture =
            pLoadedData->pDefaultTextures[texdata.fields.cQuadrant];
        if (!ptexture)
          badjust = true;
        else if (ptexture->IsQueueable())
          QueueTexture(ptexture);
      }
      break;
    case CHUNK_ATXT:
      if (bcreate) {
        TEX_DATA texdata;
        memset(&texdata, 0, sizeof(texdata));
        TESFile_GetChunkData_uint(pFile, &texdata, sizeof(texdata));
        if (texdata.fields.sLayer > 11) {
          badjust = true;
          texdata.fields.sLayer = 11;
        }
        TESLandTexture *ptexture;
        if (texdata.fields.uiFormID) {
          TESForm_AddCompileIndex(texdata.fields.uiFormID, pFile);
          ptexture =
              dynamic_cast<TESLandTexture *>(TESForm_GetFormByNumericID(texdata.fields.uiFormID));
          if (!ptexture)
            badjust = true;
        } else {
          ptexture = pDefText;
        }
        pLoadedData->pLayerTextures[texdata.fields.cQuadrant][texdata.fields.sLayer] =
            ptexture;
        if (ptexture && ptexture->IsQueueable())
          QueueTexture(ptexture);
        iquad = texdata.fields.cQuadrant;
        ilayer = texdata.fields.sLayer;
      }
      break;
    case CHUNK_VTXT:
      if (bcreate) {
        if (iquad >= 0 && ilayer >= 0) {
          unsigned uisize = pFile->uiChunkSize;
          if (!(uisize & 7)) {
            MemoryManager::AutoScrapBuffer buffer(uisize, 8);
            VTXT_DATA *ptex = reinterpret_cast<VTXT_DATA *>(buffer.pPtr);
            TESFile_GetChunkData_uint(pFile, ptex, uisize);
            unsigned uicount = uisize >> 3;
            for (unsigned i = 0; i < uicount; ++i) {
              if (ptex[i].fPercent > 1.0f)
                ptex[i].fPercent *= 0.01f;
              SetTexturePercent((unsigned char)iquad, ptex[i].sVertex,
                            (unsigned short)ilayer, ptex[i].fPercent);
            }
          } else {
            badjust = true;
          }
        }
        iquad = -1;
        ilayer = -1;
      }
      break;
    case CHUNK_MPCD: {
      MemoryContext collision(0x32);
      if (bcreate && pLoadedData)
        CellHfCollision_LoadChunkData(*pFile, pLoadedData->HfCollision);
      break;
    }
    }
  } while (TESFile_NextChunk(pFile));
  if (badjust)
    AdjustTextureArrays();
  if (bcreate)
    Data.iFlags |= 8;
  else
    Data.iFlags &= ~8u;
  TESForm_SetInitialized(this, true);
  return true;
}
