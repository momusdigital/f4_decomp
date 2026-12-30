// Functions of shared/tesforms/world/TESWeather in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "shared/FormFactoryBase.h"
#include "shared/SaveSource.h"
#include "BSFixedString.h"
#include "NiPointer.h"
#include "types/BGSGodRays.h"
#include "types/BGSLensFlare.h"
#include "types/BGSShaderParticleGeometryData.h"
#include "types/BGSReferenceEffect.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/TESImageSpace.h"
#include "types/FORM.h"

// @f4 0x14048c2f0  shared/tesforms/world/TESWeather.cpp:428
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TESWeather_Load {
#define BSTARRAY_SPECIAL_MEMBERS

class TESFile;
class TESObjectSTAT;

extern __declspec(thread) unsigned etMemContextS;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);

struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned category) : previous(etMemContextS) {
    etMemContextS = category;
  }
  ~MemoryContext() { etMemContextS = previous; }
};

enum CHUNK_ID {
  NAM0_ID = 0x304d414e,
  NAM1_ID = 0x314d414e,
  NAM2_ID = 0x324d414e,
  NAM3_ID = 0x334d414e,
  NAM4_ID = 0x344d414e,
  DATA_ID = 0x41544144,
  DALC_ID = 0x434c4144,
  VMAD_ID = 0x44414d56,
  EDID_ID = 0x44494445,
  OBND_ID = 0x444e424f,
  OBTE_ID = 0x4554424f,
  MODL_ID = 0x4c444f4d,
  OBML_ID = 0x4c4d424f,
  ANAM_ID = 0x4d414e41,
  BNAM_ID = 0x4d414e42,
  CNAM_ID = 0x4d414e43,
  DNAM_ID = 0x4d414e44,
  ENAM_ID = 0x4d414e45,
  FNAM_ID = 0x4d414e46,
  GNAM_ID = 0x4d414e47,
  JNAM_ID = 0x4d414e4a,
  LNAM_ID = 0x4d414e4c,
  MNAM_ID = 0x4d414e4d,
  NNAM_ID = 0x4d414e4e,
  ONAM_ID = 0x4d414e4f,
  PNAM_ID = 0x4d414e50,
  QNAM_ID = 0x4d414e51,
  RNAM_ID = 0x4d414e52,
  SNAM_ID = 0x4d414e53,
  TNAM_ID = 0x4d414e54,
  UNAM_ID = 0x4d414e55,
  VNAM_ID = 0x4d414e56,
  WNAM_ID = 0x4d414e57,
  PTRN_ID = 0x4e525450,
  STCP_ID = 0x50435453,
  IMSP_ID = 0x50534d49,
  WGDR_ID = 0x52444757,
  OBLT_ID = 0x544c424f,
  TX00_ID = 0x58543030
};

enum ENUM_FORM_ID { WEATHER_ID = 0x39 };


class TESFile {
public:
  ENUM_FORM_ID GetTESForm();
  CHUNK_ID GetTESChunk();
  bool GetChunkData(void *apData, unsigned int auiMaxSize);
  bool NextChunk();
  template <class T> bool GetChunkDataStructStream(T &aStruct);

  char fileState[0x29c];
  FORM m_currentform;
  CHUNK_ID m_currentchunkID;
  unsigned int m_actualChunkSize;
};

namespace BSStreamer {
class ScrapAllocator {
protected:
  void Allocate();
  void Free();

public:
  char *pBuffer;
  unsigned int uiSize;
};
class ScrapStreamer : public ScrapAllocator {
public:
  ScrapStreamer(unsigned int auiSize) {
    uiSize = auiSize;
    Allocate();
    pCursor = pBuffer;
  }
  ~ScrapStreamer() { Free(); }
  mutable const char *pCursor;
  unsigned short usVersion;
};
}

namespace BGSMod {
namespace Template {
class Items {
public:
  void Load(TESFile *apFile);
};
}
}

class TESFileArray;
class TESForm {
public:
  virtual ~TESForm();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void CopyComponent();
    virtual void CopyComponent_6();
    virtual void unresolved_vfunc_7();
    virtual void ClearData();
    virtual bool Load(TESFile *apFile);
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void CheckSaveGame();
    virtual void unresolved_vfunc_16();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void Revert();
    virtual void FinishLoadGame();
    virtual void unresolved_vfunc_21();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound(TESFile *apFile);
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform(TESFile *apFile);
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void IsReference();
    virtual void IsReference_51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual bool SetFormEditorID(const char *apEditorID);
    virtual void IsParentFormTree();
    virtual void unresolved_vfunc_61();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual BGSMod::Template::Items *GetObjectTemplate();

  void LoadForm(TESFile *apFile);
  void SetInitialized(bool abInit);
  void LoadVMData(TESFile *apFile) const;
  void LoadSoundTagComponent(TESFile *apFile);

  TESFileArray* SourceFiles;
  unsigned int iFormFlags;
  unsigned int iFormID;
  unsigned short sInGameFormFlags;
  unsigned char cFormType;
};

class TESTexture {
public:
  virtual ~TESTexture();
  static void LoadTextureChunk(TESTexture *apTexture, TESFile *apFile);
  BSFixedString TextureName;
};

class TESModel {
public:
  virtual ~TESModel();
  static void LoadModelChunk(TESModel *apModel, TESFile *apFile);
  BSFixedString cModel;
  void *pTexturesA;
  void *pMaterialsA;
  unsigned int *pAddonsA;
  unsigned char uiNumTextures;
  unsigned char uiNumTexturesSRGB;
  unsigned char uiNumAddons;
  unsigned char NumMaterials;
  unsigned char cFlags;
};

class BGSDirectionalAmbientLightingColors {
public:
  void Load(TESFile *apFile);
  unsigned int uiColorValuesA[7];
  float fFresnelPower;
};

template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  void Add(const T &arItem) {
    unsigned int uiAllocSize = capacity;
    unsigned int uiIndex =
        AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), uiAllocSize, sizeof(T));
    new (static_cast<T *>(data) + uiIndex) T(arItem);
  }
};

void AverageDataColors(unsigned int *apData, unsigned int auiNumRows, unsigned int auiNumColumns,
                       unsigned int auiDstCol, unsigned int auiSrcCol1, unsigned int auiSrcCol2);
extern void ShuffleData_float(const float *apSrc, unsigned int auiCount, float *apDest, unsigned int auiOldWidth,
                          unsigned int auiNewWidth);
extern void AverageData_float(float *apData, unsigned int auiNumRows, unsigned int auiNumColumns,
                          unsigned int auiDstCol, unsigned int auiSrcCol1, unsigned int auiSrcCol2);

template <class T>
inline void ShuffleData(const T *apSrc, unsigned int auiCount, T *apDest, unsigned int auiOldWidth,
                        unsigned int auiNewWidth) {
  const T *pEnd = apSrc + auiCount;
  while (apSrc != pEnd) {
    for (unsigned int i = 0; i < auiOldWidth; ++i)
      apDest[i] = *apSrc++;
    apDest += auiNewWidth;
  }
}

inline void AverageColor(unsigned int &arDest, unsigned int auiColor1, unsigned int auiColor2) {
  unsigned int uiResult = 0;
  unsigned int uiShift = 24;
  for (unsigned int uiMask = 0xff000000; uiMask; uiMask >>= 8) {
    uiResult = ((((uiMask & auiColor1) >> uiShift) + ((uiMask & auiColor2) >> uiShift)) >> 1) | (uiResult << 8);
    uiShift -= 8;
  }
  arDest = uiResult;
}

class TESWeather : public TESForm {
public:
  enum SpellContext { kSpellContextNone };
  struct SpellData {
    void LoadFrom(const BSStreamer::ScrapStreamer &arStreamer);
    void *pSpell;
    float fThreshold;
  };
  struct WeatherSound {
    WeatherSound() : pSound(0), uiType(0) {}
    BGSSoundDescriptorForm *pSound;
    unsigned int uiType;
  };
  struct WeatherSoundList : BSSimpleList<WeatherSound *> {
    WeatherSoundList(WeatherSound *apItem) {
      m_item = apItem;
      m_pkNext = 0;
    }
  };

  virtual bool Load(TESFile *apFile);

  SpellContext eContext;
  TESTexture cloudTexture[32];
  unsigned char ucCloudLayerSpeedY[32];
  unsigned char ucCloudLayerSpeedX[32];
  unsigned int uiCloudColorData[32][8];
  float fCloudAlpha[32][8];
  unsigned int uiCloudLayerDisabledBits;
  unsigned char ucWeatherData[20];
  float fFogData[18];
  unsigned int uiColorData[19][8];
  float FogColorScales[4][8];
  SpellData WeatherSpellData[2];
  WeatherSoundList soundList;
  BSTArray<TESObjectSTAT *> SkyStaticsA;
  unsigned int uiNumCloudLayers;
  TESImageSpace *pImageSpace[8];
  BGSGodRays *pGodRaysA[8];
  BGSDirectionalAmbientLightingColors DirectionalAmbientLightingColors[8];
  TESModel Aurora;
  BGSLensFlare *pSunGlareLensFlare;
  float fVolatilityMult;
  float fVisibilityMult;
  BGSShaderParticleGeometryData *pPrecipitationData;
  BGSReferenceEffect *pReferenceEffect;
};

// src: PC_PDB_2019 0x14048c2f0
bool TESWeather::Load(TESFile *apFile) {
  if (static_cast<unsigned char>(apFile->GetTESForm()) != WEATHER_ID)
    return false;
  LoadForm(apFile);
  SetInitialized(false);
  unsigned int uiLightingIndex = 0;
  unsigned int uiLightingCount = 0;
  unsigned int uiTexturesLoaded = 0;
  unsigned int uiChunk = apFile->GetTESChunk();
  while (uiChunk) {
    switch (uiChunk) {
    case NAM0_ID: {
      memset(uiColorData, 0, sizeof(uiColorData));
      unsigned int uiSize = apFile->m_actualChunkSize;
      if (uiSize < 0x220) {
        MemoryManager::AutoScrapBuffer buffer(uiSize, 8);
        unsigned int *pData = static_cast<unsigned int *>(buffer.pPtr);
        apFile->GetChunkData(pData, uiSize);
        ShuffleData(pData, static_cast<unsigned int>(uiSize / sizeof(unsigned int)), &uiColorData[0][0], 4, 8);
        AverageDataColors(&uiColorData[0][0], 19, 8, 4, 3, 0);
        AverageDataColors(&uiColorData[0][0], 19, 8, 5, 0, 1);
        AverageDataColors(&uiColorData[0][0], 19, 8, 6, 1, 2);
        AverageDataColors(&uiColorData[0][0], 19, 8, 7, 2, 3);
        for (unsigned int i = 0; i < 8; ++i) {
          uiColorData[17][i] = uiColorData[1][i];
          uiColorData[18][i] = uiColorData[12][i];
        }
      } else {
        apFile->GetChunkData(uiColorData, sizeof(uiColorData));
        if (uiSize < sizeof(uiColorData)) {
          apFile->GetChunkData(uiColorData, sizeof(uiColorData));
          for (unsigned int i = 0; i < 8; ++i) {
            uiColorData[17][i] = uiColorData[1][i];
            uiColorData[18][i] = uiColorData[12][i];
          }
        }
      }
      break;
    }
    case NAM1_ID:
      apFile->GetChunkData(&uiCloudLayerDisabledBits, 4);
      break;
    case NAM2_ID:
      apFile->GetChunkData(uiColorData[16], 0x20);
      break;
    case NAM3_ID:
      apFile->GetChunkData(uiColorData[15], 0x20);
      break;
    case NAM4_ID:
      apFile->GetChunkData(FogColorScales, sizeof(FogColorScales));
      break;
    case DATA_ID: {
      unsigned int uiSize = apFile->m_actualChunkSize;
      if (uiSize == 20) {
        apFile->GetChunkData(ucWeatherData, uiSize);
      } else if (uiSize == 19) {
        apFile->GetChunkData(ucWeatherData, uiSize);
        ucWeatherData[19] = 0x33;
      } else if (uiSize == 17) {
        apFile->GetChunkData(ucWeatherData, uiSize);
        ucWeatherData[17] = 0;
        ucWeatherData[18] = 0;
      }
      break;
    }
    case DALC_ID:
      ++uiLightingCount;
      DirectionalAmbientLightingColors[uiLightingIndex++].Load(apFile);
      break;
    case VMAD_ID:
      LoadVMData(apFile);
      break;
    case EDID_ID: {
      MemoryContext context(0x62);
      MemoryManager::AutoScrapBuffer buffer(apFile->m_actualChunkSize, 8);
      char *pEditorID = static_cast<char *>(buffer.pPtr);
      apFile->GetChunkData(pEditorID, apFile->m_actualChunkSize);
      SetFormEditorID(pEditorID);
      break;
    }
    case OBND_ID:
      LoadObjectBound(apFile);
      break;
    case MODL_ID:
      TESModel::LoadModelChunk(&Aurora, apFile);
      break;
    case OBTE_ID:
    case OBML_ID:
    case OBLT_ID: {
      BGSMod::Template::Items *pTemplate = GetObjectTemplate();
      if (pTemplate)
        pTemplate->Load(apFile);
      break;
    }
    case ANAM_ID:
      TESTexture::LoadTextureChunk(&cloudTexture[2], apFile);
      uiTexturesLoaded |= 4;
      break;
    case CNAM_ID:
      TESTexture::LoadTextureChunk(&cloudTexture[1], apFile);
      uiTexturesLoaded |= 2;
      break;
    case DNAM_ID:
      TESTexture::LoadTextureChunk(&cloudTexture[0], apFile);
      uiTexturesLoaded |= 1;
      break;
    case BNAM_ID:
      TESTexture::LoadTextureChunk(&cloudTexture[3], apFile);
      uiTexturesLoaded |= 8;
      break;
    case ENAM_ID:
      TESTexture::LoadTextureChunk(&cloudTexture[4], apFile);
      uiTexturesLoaded |= 0x10;
      break;
    case ONAM_ID:
      apFile->GetChunkData(ucCloudLayerSpeedY, 0x20);
      for (unsigned int i = 0; i < 4; ++i)
        ucCloudLayerSpeedY[i] = (ucCloudLayerSpeedY[i] >> 1) + 0x7f;
      break;
    case QNAM_ID:
      apFile->GetChunkData(ucCloudLayerSpeedX, 0x20);
      break;
    case RNAM_ID:
      apFile->GetChunkData(ucCloudLayerSpeedY, 0x20);
      break;
    case PNAM_ID: {
      unsigned int uiSize = apFile->m_actualChunkSize;
      if (uiSize != sizeof(uiCloudColorData)) {
        MemoryManager::AutoScrapBuffer buffer(uiSize, 8);
        unsigned int *pData = static_cast<unsigned int *>(buffer.pPtr);
        apFile->GetChunkData(pData, uiSize);
        ShuffleData(pData, static_cast<unsigned int>(uiSize / sizeof(unsigned int)), &uiCloudColorData[0][0], 4, 8);
        AverageDataColors(&uiCloudColorData[0][0], 32, 8, 4, 3, 0);
        AverageDataColors(&uiCloudColorData[0][0], 32, 8, 5, 0, 1);
        AverageDataColors(&uiCloudColorData[0][0], 32, 8, 6, 1, 2);
        AverageDataColors(&uiCloudColorData[0][0], 32, 8, 7, 2, 3);
      } else {
        apFile->GetChunkData(uiCloudColorData, sizeof(uiCloudColorData));
      }
      break;
    }
    case JNAM_ID: {
      unsigned int uiSize = apFile->m_actualChunkSize;
      if (uiSize != sizeof(fCloudAlpha)) {
        MemoryManager::AutoScrapBuffer buffer(uiSize, 8);
        float *pData = static_cast<float *>(buffer.pPtr);
        apFile->GetChunkData(pData, uiSize);
        ShuffleData_float(pData, uiSize / 4, &fCloudAlpha[0][0], 4, 8);
        AverageData_float(&fCloudAlpha[0][0], 32, 8, 4, 3, 0);
        AverageData_float(&fCloudAlpha[0][0], 32, 8, 5, 0, 1);
        AverageData_float(&fCloudAlpha[0][0], 32, 8, 6, 1, 2);
        AverageData_float(&fCloudAlpha[0][0], 32, 8, 7, 2, 3);
      } else {
        apFile->GetChunkData(fCloudAlpha, sizeof(fCloudAlpha));
      }
      break;
    }
    case FNAM_ID: {
      unsigned int uiSize = apFile->m_actualChunkSize;
      apFile->GetChunkData(fFogData, uiSize);
      if (uiSize != sizeof(fFogData)) {
        fFogData[14] = fFogData[8];
        fFogData[15] = fFogData[9];
        fFogData[16] = fFogData[10];
        fFogData[17] = fFogData[11];
      }
      break;
    }
    case LNAM_ID:
      apFile->GetChunkData(&uiNumCloudLayers, 4);
      break;
    case MNAM_ID: {
      unsigned int uiprecipitationData = 0;
      apFile->GetChunkData(&uiprecipitationData, 4);
      pPrecipitationData = reinterpret_cast<BGSShaderParticleGeometryData *>(static_cast<uintptr_t>(uiprecipitationData));
      break;
    }
    case NNAM_ID: {
      unsigned int itmp;
      apFile->GetChunkData(&itmp, 4);
      pReferenceEffect = reinterpret_cast<BGSReferenceEffect *>(static_cast<uintptr_t>(itmp));
      break;
    }
    case SNAM_ID: {
      WeatherSound *pSound = new WeatherSound;
      apFile->GetChunkDataStructStream(*pSound);
      if (pSound) {
        BSSimpleList<WeatherSound *> *pNode = &soundList;
        while (pNode->m_pkNext)
          pNode = pNode->m_pkNext;
        if (pNode->m_item) {
          if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
          void *pStorage =
              reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer)->Allocate(sizeof(WeatherSoundList), 0, false);
          pNode->m_pkNext = new (pStorage) WeatherSoundList(pSound);
        } else
          pNode->m_item = pSound;
      }
      break;
    }
    case TNAM_ID: {
      unsigned int uiid;
      apFile->GetChunkData(&uiid, 4);
      SkyStaticsA.Add(reinterpret_cast<TESObjectSTAT *>(static_cast<uintptr_t>(uiid)));
      break;
    }
    case GNAM_ID: {
      unsigned int uiid = 0;
      apFile->GetChunkData(&uiid, 4);
      pSunGlareLensFlare = reinterpret_cast<BGSLensFlare *>(static_cast<uintptr_t>(uiid));
      break;
    }
    case UNAM_ID:
      if (apFile->m_currentform.sFormVersion >= 0x82) {
        BSStreamer::ScrapStreamer streamer(apFile->m_actualChunkSize);
        streamer.usVersion = apFile->m_currentform.sFormVersion;
        if (apFile->GetChunkData(streamer.pBuffer, apFile->m_actualChunkSize)) {
          for (unsigned int i = 0; i < 2; ++i)
            WeatherSpellData[i].LoadFrom(streamer);
        }
      } else {
        apFile->GetChunkDataStructStream(WeatherSpellData[0]);
      }
      break;
    case VNAM_ID:
      apFile->GetChunkData(&fVolatilityMult, 4);
      break;
    case WNAM_ID:
      apFile->GetChunkData(&fVisibilityMult, 4);
      break;
    case PTRN_ID:
      LoadPreviewTransform(apFile);
      break;
    case STCP_ID:
      LoadSoundTagComponent(apFile);
      break;
    case IMSP_ID: {
      unsigned int uiimageSpaceIDsA[8];
      unsigned int uiSize = apFile->m_actualChunkSize;
      apFile->GetChunkData(uiimageSpaceIDsA, sizeof(uiimageSpaceIDsA));
      if (uiSize != sizeof(uiimageSpaceIDsA)) {
        uiimageSpaceIDsA[4] = uiimageSpaceIDsA[0];
        uiimageSpaceIDsA[5] = uiimageSpaceIDsA[0];
        uiimageSpaceIDsA[6] = uiimageSpaceIDsA[2];
        uiimageSpaceIDsA[7] = uiimageSpaceIDsA[2];
      }
      for (unsigned int i = 0; i < 8; ++i)
        pImageSpace[i] = reinterpret_cast<TESImageSpace *>(static_cast<uintptr_t>(uiimageSpaceIDsA[i]));
      break;
    }
    case WGDR_ID: {
      unsigned int godRaysIDsA[8];
      apFile->GetChunkData(godRaysIDsA, sizeof(godRaysIDsA));
      for (unsigned int i = 0; i < 8; ++i)
        pGodRaysA[i] = reinterpret_cast<BGSGodRays *>(static_cast<uintptr_t>(godRaysIDsA[i]));
      break;
    }
    default: {
      unsigned int uiLayer = uiChunk - TX00_ID;
      if (uiLayer <= 31) {
        TESTexture::LoadTextureChunk(&cloudTexture[uiLayer], apFile);
        uiTexturesLoaded |= 1 << uiLayer;
      }
      break;
    }
    }
    if (!apFile->NextChunk())
      break;
    uiChunk = apFile->GetTESChunk();
  }
  uiCloudLayerDisabledBits |= ~uiTexturesLoaded;
  if (uiLightingCount < 8) {
    unsigned int *pColor = DirectionalAmbientLightingColors[3].uiColorValuesA;
    for (unsigned int i = 0; i < 7; ++i, ++pColor) {
      AverageColor(pColor[8], pColor[0], pColor[-24]);
      AverageColor(pColor[16], pColor[-24], pColor[-16]);
      AverageColor(pColor[24], pColor[-8], pColor[-16]);
      AverageColor(pColor[32], pColor[0], pColor[-8]);
    }
  }
  return true;
}
}   // namespace ns_TESWeather_Load
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14048e3f0  shared/fileio/TESFile.h:638
// Scrap-heap backed temporary buffer: the size is set first, then the storage is allocated.
struct ScrapBuffer
{
    ScrapBuffer(uint32_t a_size) :
        size(a_size)
    {
        BSStreamer_ScrapAllocator_Allocate();
    }
    ~ScrapBuffer() { BSStreamer_ScrapAllocator_Free(); }

    void BSStreamer_ScrapAllocator_Allocate();
    void BSStreamer_ScrapAllocator_Free();

    void* data;      // 00
    uint32_t size;   // 08
};

// Scrap buffer plus a write position and the format version it was filled with.
struct VersionedBuffer
{
    VersionedBuffer(uint32_t a_size) :
        buffer(a_size)
    {}

    ScrapBuffer buffer;   // 00
    void* current;        // 10
    uint16_t version;     // 18
};

bool TESFile_GetChunkData_uint(SaveSource* a_source, void* a_data, uint32_t a_size);
void TESWeather_SpellData_LoadFrom(void* a_target, VersionedBuffer* a_buffer);

bool TESFile_GetChunkDataStructStream_TESWeather_SpellData(SaveSource* a_source, void* a_target)
{
    VersionedBuffer buffer(a_source->dataSize);
    buffer.current = buffer.buffer.data;
    buffer.version = a_source->version;
    const bool result = TESFile_GetChunkData_uint(a_source, buffer.buffer.data, buffer.buffer.size);
    if (result) {
        TESWeather_SpellData_LoadFrom(a_target, &buffer);
    }
    return result;
}

// @f4 0x14048e470  shared/fileio/TESFile.h:638
namespace ns_TESFile_GetChunkDataStructStream_TESWeather_WeatherSound {

namespace BSStreamer {
class ScrapAllocator {
protected:
    void Allocate();
    void Free();

public:
    void* pBuffer;      // 0x00
    uint32_t uiSize;    // 0x08
};
}

// Scrap buffer holding one chunk, read back byte by byte.
class ChunkStream : public BSStreamer::ScrapAllocator {
public:
    ChunkStream(uint32_t auiSize, const uint16_t& arVersion)
    {
        uiSize = auiSize;
        Allocate();
        pCursor = static_cast<const char*>(pBuffer);
        usVersion = arVersion;
    }
    ~ChunkStream() { Free(); }

    template <class T>
    void Read(T& arValue)
    {
        char* dest = reinterpret_cast<char*>(&arValue);
        for (uint32_t i = 0; i < sizeof(T); ++i)
            dest[i] = *pCursor++;
    }

    const char* pCursor;    // 0x10
    uint16_t usVersion;     // 0x18
};

class TESWeather {
public:
    enum SoundType {
        ST_DEFAULT = 0
    };

    struct WeatherSound {
        BGSSoundDescriptorForm* pSoundForm;     // 0x00
        SoundType eType;                        // 0x08
    };
};

struct FORM {
    uint32_t form;          // 0x00
    uint32_t length;        // 0x04
    uint32_t flags;         // 0x08
    uint32_t formID;        // 0x0c
    uint32_t versionControl;// 0x10
    uint16_t formVersion;   // 0x14
    uint16_t vcVersion;     // 0x16
};

class TESFile {
public:
    bool GetChunkData(void* apData, uint32_t auiMaxSize);

    template <class T>
    bool GetChunkDataStructStream(T& aStruct);

    uint8_t unk000[0x29c];
    FORM m_currentform;             // 0x29c
    uint32_t m_currentchunkID;      // 0x2b4
    uint32_t m_actualChunkSize;     // 0x2b8
};

// src: PC_PDB_2019 0x14048e470
template <>
bool TESFile::GetChunkDataStructStream<TESWeather::WeatherSound>(TESWeather::WeatherSound& aStruct)
{
    ChunkStream buffer(m_actualChunkSize, m_currentform.formVersion);
    bool result = GetChunkData(buffer.pBuffer, buffer.uiSize);
    if (result) {
        uint32_t formID = 0;
        buffer.Read(formID);
        buffer.Read(aStruct.eType);
        aStruct.pSoundForm = reinterpret_cast<BGSSoundDescriptorForm*>(static_cast<uintptr_t>(formID));
    }
    return result;
}
}   // namespace ns_TESFile_GetChunkDataStructStream_TESWeather_WeatherSound

// @f4 0x14048e870  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_TESWeather_57_55_7_ctor {
// The constructor of ConcreteObjectFormFactory<TESWeather, 57, 55, 7>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 57 (0x39); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESWeather;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) LocalIFormFactory {
public:
    LocalIFormFactory(const char* a_name) : name(a_name) {}
    virtual ~LocalIFormFactory();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, LocalIFormFactory* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public LocalIFormFactory {
public:
    ConcreteFormFactory(const char* a_name) : LocalIFormFactory(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
    virtual ~ConcreteFormFactory();
};

// A form factory for object forms.  src: RTTI
template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE> {
public:
    ConcreteObjectFormFactory(const char* a_name);
    virtual ~ConcreteObjectFormFactory();
};

template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
ConcreteObjectFormFactory<T, FORM_TYPE, A, B>::ConcreteObjectFormFactory(const char* a_name)
    : ConcreteFormFactory<T, FORM_TYPE>(a_name)
{
}

template ConcreteObjectFormFactory<TESWeather, 57, 55, 7>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_TESWeather_57_55_7_ctor

// @f4 0x14048ead0
namespace ns_ConcreteObjectFormFactory_TESWeather_57_55_7_dtor {
// The destructor of ConcreteFormFactory<TESWeather, 57>: clears the factory slot of form type 57 (0x39), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class TESWeather;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_TESWeather_57_55_7_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_TESWeather_57_55_7_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESWeather, 57>::ConcreteObjectFormFactory_TESWeather_57_55_7_dtor();
}   // namespace ns_ConcreteObjectFormFactory_TESWeather_57_55_7_dtor

// @f4 0x14048eb00
namespace ns_ImageSpaceLUTData_dtor {
class BSFixedString
{
public:
    ~BSFixedString();
    const char* data;
};

namespace BSGraphics
{
struct Texture;
}


class NiTexture : public NiRefObject
{
};


class ImageSpaceLUTData
{
public:
    ~ImageSpaceLUTData();

    BSFixedString pFilenameA[4];
    float fWeightA[4];
    NiPointer<NiTexture> spTextureA[4];
    BSGraphics::Texture* pTextureA[4];
};

// src: PC_PDB_2019 0x14048eb00
ImageSpaceLUTData::~ImageSpaceLUTData()
{
}
}   // namespace ns_ImageSpaceLUTData_dtor
