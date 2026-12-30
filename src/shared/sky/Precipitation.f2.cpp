// Functions of shared/sky/Precipitation in the original source (src: PDB 1.10.155).
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "Setting.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include <xmmintrin.h>
#include "types/BSGeometry.h"
#include "types/BGSSaveLoadGame.h"
#include "types/ShadowSceneNode.h"
#include "types/TESWaterSystem.h"

// @f4 0x140649480  shared/sky/Precipitation.cpp:411
namespace ns_Precipitation_Update {

template <class T> class NiPointer {
public:
  T *m_pObject;
  void operator=(const NiPointer &rhs) {
    T *old = m_pObject;
    T *p = rhs.m_pObject;
    if (old != p) {
      if (p)
        p->IncRefCount();
      m_pObject = p;
      if (old)
        old->DecRefCount();
    }
  }
  void operator=(T *p) {
    T *old = m_pObject;
    if (old != p) {
      if (p)
        p->IncRefCount();
      m_pObject = p;
      if (old)
        old->DecRefCount();
    }
  }
};

class NiNode {
public:
  struct Dispatch {
    void *inherited[61];
    void (*DetachChild)(NiNode *, BSGeometry *);
  } *methods;
};

template <class T, class Alloc> class BSTArray : public Alloc, public BSTArrayBase {
public:
  const T &operator[](unsigned i) const { return static_cast<const T *>(this->data)[i]; }
};

class BGSShaderParticleGeometryData : public TESForm {
public:
  enum { ParticleType = 9 };
  BSTArray<SETTING_VALUE, BSTArrayHeapAllocator> Data;
  bool IsRain() const { return Data[ParticleType].i == 0; }
};

class TESWeather : public TESForm {
public:
  char pad20[0xa6c - 0x20];
  enum { PrecipitationBeginFadeIn = 6, PrecipitationEndFadeOut = 7 };
  unsigned char ucWeatherData[20];
  char padA80[0x538];
  BGSShaderParticleGeometryData *pPrecipitationData;
  BGSShaderParticleGeometryData *GetPrecipitationData() const { return pPrecipitationData; }
};
class Sky {
public:
  char pad00[0x48];
  TESWeather *pCurrentWeather;
  TESWeather *pLastWeather;
  char pad58[0x308];
  float fCurrentWeatherPct;
  char pad364[8];
  unsigned eMode;
  char pad370[0x24];
  unsigned uiFlags;
  bool HasFlag(unsigned flag) const { return (uiFlags & flag) > 0u; }
  bool HidePrecipitation() const { return eMode != 3 || HasFlag(4); }
  static Sky *GetInstance();
};
extern BGSSaveLoadGame *pSaveLoadGame;
extern ShadowSceneNode *BSShaderManager_St;
extern TESWaterSystem *BSTSingletonSDMBase_pinstanceS_TESWaterSystem;
extern NiNode *Main_spWeatherRoot;

extern float fWetSpeed_uValue_str, fDrySpeed_uValue_str, Precipitation_fCurrentCubeSize;
extern bool bEnableWetnessMaterials_uValue_str, Precipitation_bRainOcclusion;

class Precipitation {
  char pad00[0x80];
  NiPointer<BSGeometry> spCurrentPrecip, spLastPrecip;
  float fLastCubeSize, fCurrentParticleDensity, fLastParticleDensity, PrevWetness;
  void Update(float);
  static void CreatePrecip(NiPointer<BSGeometry> &, const BGSShaderParticleGeometryData &, float &, float &);
  void UpdateRainOcclusionData(const BGSShaderParticleGeometryData *);

public:
  void UpdateWetnessEnvMap();
};
extern void UpdateParticles(BSGeometry *, float, float, float);

// src: PC_PDB_2019 0x140649480
void Precipitation::Update(float afSecondsPassed) {
  Sky *sky = Sky::GetInstance();
  bool hidden = sky->HidePrecipitation();
  TESWeather *current = sky->pCurrentWeather;
  TESWeather *last = sky->pLastWeather;
  BGSShaderParticleGeometryData *data = current ? current->GetPrecipitationData() : 0;
  float weatherPct = sky->fCurrentWeatherPct;
  float start =
      current ? current->ucWeatherData[TESWeather::PrecipitationBeginFadeIn] / 255.0f * 0.999f : 0.0f;
  float end =
      last ? last->ucWeatherData[TESWeather::PrecipitationEndFadeOut] / 255.0f * 0.999f + 0.001f : 0.001f;

  bool loading = (pSaveLoadGame->iGlobalFlags & 2) != 0;
  BGSShaderParticleGeometryData *oldData = last ? last->GetPrecipitationData() : 0;
  bool wasRain = oldData && oldData->IsRain();
  bool rain = data && data->IsRain();
  ShadowSceneNode *scene = BSShaderManager_St;
  if ((rain ^ wasRain) && (weatherPct < 1.0f || !BSTSingletonSDMBase_pinstanceS_TESWaterSystem->bWaterRipplesEnabled)) {
    float threshold = rain ? start : 1.0f - end;
    float progress = rain ? weatherPct : 1.0f - weatherPct;
    float rippleStart = threshold + 0.2f;
    float fade = (progress - rippleStart) / (1.0f - rippleStart);
    if (fade > 1.0f)
      fade = 1.0f;
    if (fade > 0.0f)
      BSTSingletonSDMBase_pinstanceS_TESWaterSystem->ToggleWaterRipples(true, fade);
    float level = (progress - threshold) / (1.0f - threshold);
    if (level > 1.0f)
      level = 1.0f;
    else if (level < 0.0f)
      level = 0.0f;
    scene->fWorldRainLevel = level;
  } else if (BSTSingletonSDMBase_pinstanceS_TESWaterSystem->bWaterRipplesEnabled && !rain && !wasRain) {
    BSTSingletonSDMBase_pinstanceS_TESWaterSystem->ToggleWaterRipples(false, 0.0f);
    scene->fWorldRainLevel = 0.0f;
  } else if (rain && scene->fWorldRainLevel == 0.0f) {
    BSTSingletonSDMBase_pinstanceS_TESWaterSystem->ToggleWaterRipples(true, 1.0f);
    scene->fWorldRainLevel = 1.0f;
  }
  float wetness = PrevWetness;
  if (rain && BSTSingletonSDMBase_pinstanceS_TESWaterSystem->bWaterRipplesEnabled) {
    if (wetness < 1.0f) {
      float increased = afSecondsPassed * fWetSpeed_uValue_str + wetness;
      wetness = increased < 1.0f ? increased : 1.0f;
    }
  } else if (wetness > 0.0f) {
    wetness -= fDrySpeed_uValue_str * afSecondsPassed;
    if (wetness <= 0.0f)
      wetness = 0.0f;
  }
  if (hidden || (!rain && !wasRain))
    wetness = 0.0f;
  if (!bEnableWetnessMaterials_uValue_str)
    wetness = 0.0f;
  scene->fWorldWetnessLevel = wetness;
  if (hidden)
    scene->fWorldWetnessLevel = scene->fWorldRainLevel = 0.0f;

  if (weatherPct >= 1.0f && spLastPrecip.m_pObject) {
    if (Main_spWeatherRoot)
      Main_spWeatherRoot->methods->DetachChild(Main_spWeatherRoot, spLastPrecip.m_pObject);
    spLastPrecip = 0;
  }
  if ((sky->HasFlag(3) || loading) && current) {
    spLastPrecip = spCurrentPrecip;
    if (loading) {
      float level = data && !hidden ? 1.0f : 0.0f;
      scene->fWorldWetnessLevel = bEnableWetnessMaterials_uValue_str ? level : 0.0f;
      scene->fWorldRainLevel = level;
    }
    fLastCubeSize = Precipitation_fCurrentCubeSize;
    fLastParticleDensity = fCurrentParticleDensity;
    if (data)
      CreatePrecip(spCurrentPrecip, *data, Precipitation_fCurrentCubeSize, fCurrentParticleDensity);
    else if (spCurrentPrecip.m_pObject) {
      if (spCurrentPrecip.m_pObject != spLastPrecip.m_pObject && Main_spWeatherRoot)
        Main_spWeatherRoot->methods->DetachChild(Main_spWeatherRoot, spCurrentPrecip.m_pObject);
      spCurrentPrecip = 0;
    }
  }
  data = current ? current->GetPrecipitationData() : 0;
  if (rain && Precipitation_bRainOcclusion)
    UpdateRainOcclusionData(data);
  float density =
      !hidden && weatherPct > start ? fCurrentParticleDensity * (weatherPct - start) / (1.0f - start) : 0.0f;
  UpdateParticles(spCurrentPrecip.m_pObject, density, afSecondsPassed, Precipitation_fCurrentCubeSize);
  density = !hidden && weatherPct < end ? (1.0f - weatherPct / end) * fLastParticleDensity : 0.0f;
  UpdateParticles(spLastPrecip.m_pObject, density, afSecondsPassed, fLastCubeSize);
  UpdateWetnessEnvMap();
  Precipitation_bRainOcclusion = (rain || wasRain) && scene->fWorldRainLevel > 0.0f;
  PrevWetness = scene->fWorldWetnessLevel;
}
}   // namespace ns_Precipitation_Update

// @f4 0x140649b20  shared/sky/Precipitation.cpp:648
namespace ns_Precipitation_CreatePrecip {
struct Weather
{
    uint8_t formAndColorData[0x50];
    uint32_t transitionDuration;
    uint32_t transitionFlags;
    float transitionScale;
};

struct BGSShaderParticleGeometryData
{
    uint8_t sourceState[0x20];
    Weather* Data_pBuffer;
};

struct Sky
{
    uint8_t sceneState[0x31c];
    float searchRadius;
    float searchHeight;
};

struct Selection
{
    void* object;
};

struct SelectionListener;

struct SelectionListenerDispatch
{
    void (*lifecycleAndEventHandlers[0x1d0 / sizeof(void*)])();
    void (*notifySelection)(SelectionListener*, void*, bool);
};

struct SelectionListener
{
    SelectionListenerDispatch* dispatch;
};

extern float fPrecipWindMult_uValue_str;
extern SelectionListener* Main_spWeatherRoot;

Sky* Sky_GetInstance();
void BGSShaderParticleGeometryData_CreateShaderGeometry(BGSShaderParticleGeometryData* source, float radius, float height, Selection* selection);

void Precipitation_CreatePrecip(Selection* arGeom, BGSShaderParticleGeometryData* arData, float* arfCubeSize, float* arfParticleDensity)
{
    const Weather* weather = arData->Data_pBuffer;
    *arfCubeSize = static_cast<float>(weather->transitionDuration);
    float transitionScale = weather->transitionScale;
    *arfParticleDensity = transitionScale;
    if (transitionScale == 0.0f)
        *arfParticleDensity = 1.0f;

    float height = Sky_GetInstance()->searchHeight;
    BGSShaderParticleGeometryData_CreateShaderGeometry(arData, fPrecipWindMult_uValue_str * Sky_GetInstance()->searchRadius, height, arGeom);
    SelectionListener* listener = Main_spWeatherRoot;
    if (listener)
        listener->dispatch->notifySelection(listener, arGeom->object, true);
}
}   // namespace ns_Precipitation_CreatePrecip

// @f4 0x14064a610  shared/sky/Precipitation.cpp:172
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_Precipitation_UpdateRainOcclusionData {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

// src: PC_PDB_2019 (Sky: the wind speed at 0x31C and direction at 0x320)
class Sky
{
public:
    static Sky* GetInstance();

    char cData000[0x31C];
    float fWindSpeed;       // 0x31C
    float fWindDirection;   // 0x320
};

// src: PC_PDB_2019 (BGSShaderParticleGeometryData, 80 bytes: Data, a BSTArray<SETTING_VALUE>, at 0x20)
class BGSShaderParticleGeometryData
{
public:
    static void GetWindVector(float afSpeed, float afDirection, NiPoint3& arWind);

    char cData00[0x20];
    SETTING_VALUE* pData;   // 0x20: the buffer of Data (the gravity velocity first)
};

// src: PC_PDB_2019 (Precipitation)
class Precipitation
{
public:
    void UpdateRainOcclusionData(const BGSShaderParticleGeometryData* apData);
};

extern float fPrecipWindMult_uValue_str;      // the wind speed scale for precipitation
extern NiPoint3 Precipitation_kRainDirection;   // the direction the rain falls in

// Points the rain along the wind plus the particles' fall.
// src: PC_PDB_2019 0x14064a610
void Precipitation::UpdateRainOcclusionData(const BGSShaderParticleGeometryData* apData)
{
    const float fWindSpeed = fPrecipWindMult_uValue_str * Sky::GetInstance()->fWindSpeed;
    const Sky* const pSky = Sky::GetInstance();
    __declspec(align(16)) NiPoint3A gravityVelocity;
    gravityVelocity.x = 0.0f;
    gravityVelocity.y = 0.0f;
    gravityVelocity.z = -apData->pData[0].f;
    __declspec(align(16)) NiPoint3A windVelocity;
    BGSShaderParticleGeometryData::GetWindVector(fWindSpeed, pSky->fWindDirection, windVelocity);
    const __m128 kSum = _mm_add_ps(_mm_load_ps(&windVelocity.x), _mm_load_ps(&gravityVelocity.x));
    __declspec(align(16)) NiPoint3A kRainDirection;
    _mm_store_ps(&kRainDirection.x, kSum);
    const float fLength = kRainDirection.Length();
    if (fLength > 1e-06f)
    {
        const float fRecip = 1.0f / fLength;
        Precipitation_kRainDirection.x = kRainDirection.x * fRecip;
        Precipitation_kRainDirection.y = kRainDirection.y * fRecip;
        Precipitation_kRainDirection.z = kRainDirection.z * fRecip;
    }
    else
    {
        Precipitation_kRainDirection.x = 0.0f;
        Precipitation_kRainDirection.y = 0.0f;
        Precipitation_kRainDirection.z = 0.0f;
    }
}
}   // namespace ns_Precipitation_UpdateRainOcclusionData
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
