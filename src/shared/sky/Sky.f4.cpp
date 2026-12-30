// Functions of shared/sky/Sky in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "Setting.h"
#include "TESForm.h"
#include "BSPointerHandle.h"
#include <string.h>
#include <new>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "BaseFormComponent.h"
#include "BSTArray.h"
#include <intrin.h>
#include <utility>
#include "BSSpinLock.h"
#include "shared/NiColor.h"
#include "shared/NiColorA.h"
#include "TESObjectREFR.h"
#include "NiPointer.h"
#include "shared/BGSSaveLoadScrapBuffer.h"
#include "shared/HandleManager.h"
#include "OBJ_REFR.h"

// @f4 0x14064c030  shared/sky/Sky.cpp:4372
namespace ns_Sky_PerformWeatherStateOp {
class Atmosphere;
class BGSLightingTemplate;
class BGSShaderParticleGeometryData;
class BSGeometry;
class BSMultiBoundNode;
class Moon;
class NiNode;
class ScrapHeap;
class SkySound;
class Stars;
class Sun;
class TESClimate;
class TESImageSpace;
class TESRegion;


// Sets the thread's memory context (declared in Setting.h) for its scope and puts the earlier one back.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

__forceinline void* AllocateInContext(uint32_t auiSize, uint32_t auiContext)
{
    MemoryContextScope context(auiContext);
    return MemoryManager::Instance().Allocate(auiSize, 0, false);
}

inline void FreeMemory(void* apMemory)
{
    MemoryManager::Instance().Deallocate(apMemory, false);
}

// A heap block that holds save data. It has no destructor of its own: its owner frees it.
struct BGSSaveLoadBuffer
{
    BGSSaveLoadBuffer() : pBuffer(0) {}

    __forceinline void Free()
    {
        FreeMemory(pBuffer);
        pBuffer = 0;
    }

    char* pBuffer;
};


class BGSSaveGameBuffer
{
public:
    BGSSaveGameBuffer();
    virtual ~BGSSaveGameBuffer();

    BGSSaveLoadBuffer Buffer;  // 0x08
    uint32_t uiBufferSize;     // 0x10
    uint32_t uiBufferPosition; // 0x14, the number of bytes written so far
};

class BGSLoadGameBuffer
{
public:
    BGSLoadGameBuffer();
    virtual ~BGSLoadGameBuffer();

    void CopyBuffer(const char* apBuffer, uint32_t auiSize);

    BGSSaveLoadScrapBuffer Buffer; // 0x08
    uint32_t uiBufferSize;         // 0x20
    uint32_t uiBufferPosition;     // 0x24
};

// A load buffer over a copy of saved bytes; the game gives it a vtable of its own.
class TempLoadGameBuffer : public BGSLoadGameBuffer
{
};

class TESWeather : public TESForm
{
public:
    uint8_t unk020[0xfb8 - 0x20];
    BGSShaderParticleGeometryData* pPrecipitationData; // 0xfb8
};

class Clouds
{
public:
    void SetBaseTexturesFromWeather(const TESWeather& arWeather);
};

class Sky;

// The names of the three floats follow the modding community's layout of this class.
class Precipitation
{
    friend class Sky;

private:
    static void CreatePrecip(NiPointer<BSGeometry>& arspPrecip, const BGSShaderParticleGeometryData& arData,
                             float& arfCubeSize, float& arfParticleDensity);

public:
    uint8_t unk00[0x80];
    NiPointer<BSGeometry> spCurrentPrecip; // 0x80
    NiPointer<BSGeometry> spLastPrecip;    // 0x88
    float fLastCubeSize;                   // 0x90
    float fCurrentParticleDensity;         // 0x94
    float fLastParticleDensity;            // 0x98
};

// PC_PDB_2019 layout, as far as uiFlags (the class is 0x480 bytes).
class Sky
{
public:
    enum SKY_MODE
    {
        SM_NONE = 0
    };

    // The enumerator names are reasoned from what each operation does.
    enum WeatherStateOperation
    {
        WSO_SAVE = 0,
        WSO_LOAD = 1,
        WSO_CLEAR = 2
    };

    enum
    {
        // Bit 22 of uiFlags; its meaning is not known. A weather-state load keeps it across
        // UpdateSkyStaticReferences.
        SKY_FLAG_BIT22 = 0x400000
    };

    virtual ~Sky();

    void SaveGame(BGSSaveGameBuffer* apBuffer);
    void LoadGame(BGSLoadGameBuffer* apBuffer);
    void UpdateSkyStaticReferences();
    void SetMode(SKY_MODE aeMode);

protected:
    void PerformWeatherStateOp(WeatherStateOperation aeOperation);

public:
    NiPointer<BSMultiBoundNode> spRoot;                                         // 0x008
    NiPointer<NiNode> spMoonsRoot;                                              // 0x010
    NiPointer<NiNode> spAuroraRoot;                                             // 0x018
    void* hAurora3d;                                                            // 0x020, a model resource handle
    BGSLightingTemplate* pExtLightingOverride;                                  // 0x028
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hCurrentRoom;  // 0x030
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hPreviousRoom; // 0x034
    float fLightingTransition;                                                  // 0x038
    float fLightingTransitionTimer;                                             // 0x03c
    TESClimate* pCurrentClimate;                                                // 0x040
    TESWeather* pCurrentWeather;                                                // 0x048
    TESWeather* pLastWeather;                                                   // 0x050
    TESWeather* pDefaultWeather;                                                // 0x058
    TESWeather* pOverrideWeather;                                               // 0x060
    TESRegion* pCurrentRegion;                                                  // 0x068
    Atmosphere* pAtmosphere;                                                    // 0x070
    Stars* pStars;                                                              // 0x078
    Sun* pSun;                                                                  // 0x080
    Clouds* pClouds;                                                            // 0x088
    Moon* pMasser;                                                              // 0x090
    Moon* pSecunda;                                                             // 0x098
    Precipitation* pPrecip;                                                     // 0x0a0
    NiColor SkyColor[19];                                                       // 0x0a8
    NiColor PrevSkyColorA[19];                                                  // 0x18c
    NiColor PrevDirAmbColorsA[3][2];                                            // 0x270
    NiColorA PrevSpecTintFres;                                                  // 0x2b8
    TESImageSpace* pPrevImageSpace;                                             // 0x2c8
    float fPrevFogDistancesA[8];                                                // 0x2d0
    float fPrevFogHeight;                                                       // 0x2f0
    float fPrevFogPower;                                                        // 0x2f4
    float fPrevFogClamp;                                                        // 0x2f8
    float fPrevFogHighDensityScale;                                             // 0x2fc
    float fLastExtWetness;                                                      // 0x300
    NiColor WaterFogColor;                                                      // 0x304
    NiColor SunSpecularColor;                                                   // 0x310
    float fWindSpeed;                                                           // 0x31c
    float fWindAngle;                                                           // 0x320
    float fWindTurbulence;                                                      // 0x324
    float fFogDistances[8];                                                     // 0x328
    float fFogHeight;                                                           // 0x348
    float fFogPower;                                                            // 0x34c
    float fFogClamp;                                                            // 0x350
    float fFogHighDensityScale;                                                 // 0x354
    float fCurrentGameHour;                                                     // 0x358
    float fLastWeatherUpdate;                                                   // 0x35c
    float fCurrentWeatherPct;                                                   // 0x360
    float fLastWindDirection;                                                   // 0x364
    float fLastWindDirectionRange;                                              // 0x368
    SKY_MODE eMode;                                                             // 0x36c
    BSSimpleList<SkySound*>* pSkySoundList;                                     // 0x370
    float fFlash;                                                               // 0x378
    uint64_t uiFlashTime;                                                       // 0x380
    uint32_t uiLastMoonPhaseUpdate;                                             // 0x388
    float fWindowReflectionTimer;                                               // 0x38c
    float fAccelBeginPct;                                                       // 0x390
    uint32_t uiFlags;                                                           // 0x394
};

// The function's three local statics. The published symbols do not name them, so they are declared here under their
// addresses: `static BGSSaveLoadBuffer holdBuffer` (the weather state kept between a save and a load), the guard of its
// constructor, and `static unsigned int uibufferSize` (the size of that state).
extern BGSSaveLoadBuffer holdBuffer;
extern uint32_t S26_Sky;
extern uint32_t uibufferSize;

// The cube size the current precipitation is created with.
extern float Precipitation_fCurrentCubeSize;

// Saves the sky's weather state into a held buffer, loads it back from there, or drops it.
// src: PC_PDB_2019 0x14064c030
void Sky::PerformWeatherStateOp(WeatherStateOperation aeOperation)
{
    // static BGSSaveLoadBuffer holdBuffer;
    if (!(S26_Sky & 1))
    {
        S26_Sky |= 1;
        new (&holdBuffer) BGSSaveLoadBuffer();
    }

    switch (aeOperation)
    {
    case WSO_SAVE:
    {
        BGSSaveGameBuffer tempSaveBuffer;
        SaveGame(&tempSaveBuffer);
        BGSSaveLoadBuffer saved = tempSaveBuffer.Buffer;
        holdBuffer.Free();
        uint32_t uiSize = tempSaveBuffer.uiBufferPosition;
        uibufferSize = uiSize;
        holdBuffer.pBuffer = static_cast<char*>(AllocateInContext(uiSize, 0x58));
        memcpy_s(holdBuffer.pBuffer, uiSize, saved.pBuffer, uiSize);
        break;
    }
    case WSO_LOAD:
    {
        char* pHeld = holdBuffer.pBuffer;
        if (pHeld && uibufferSize)
        {
            // Loading sets the mode directly; it is put back so that SetMode sees the change.
            SKY_MODE eOldMode = eMode;
            TempLoadGameBuffer tempLoadBuffer;
            tempLoadBuffer.CopyBuffer(pHeld, uibufferSize);
            LoadGame(&tempLoadBuffer);
            holdBuffer.Free();
            // Q14: with real local statics the game clears the size after it reads the weather; these globals need
            // the read written first.
            TESWeather* pWeather = pLastWeather;
            uibufferSize = 0;
            if (pWeather && pClouds)
            {
                pClouds->SetBaseTexturesFromWeather(*pWeather);
            }
            if (pPrecip)
            {
                if (pCurrentWeather && pCurrentWeather->pPrecipitationData)
                {
                    Precipitation::CreatePrecip(pPrecip->spCurrentPrecip, *pCurrentWeather->pPrecipitationData,
                                                Precipitation_fCurrentCubeSize, pPrecip->fCurrentParticleDensity);
                }
                if (pLastWeather && pLastWeather->pPrecipitationData)
                {
                    Precipitation::CreatePrecip(pPrecip->spLastPrecip, *pLastWeather->pPrecipitationData,
                                                pPrecip->fLastCubeSize, pPrecip->fLastParticleDensity);
                }
            }
            bool bFlagWasSet = (uiFlags >> 22) & 1;
            uiFlags &= ~SKY_FLAG_BIT22;
            UpdateSkyStaticReferences();
            if (bFlagWasSet)
            {
                uiFlags |= SKY_FLAG_BIT22;
            }
            else
            {
                uiFlags &= ~SKY_FLAG_BIT22;
            }
            SKY_MODE eLoadedMode = eMode;
            eMode = eOldMode;
            SetMode(eLoadedMode);
        }
        break;
    }
    case WSO_CLEAR:
        holdBuffer.Free();
        uibufferSize = 0;
        break;
    }
}
}   // namespace ns_Sky_PerformWeatherStateOp

// @f4 0x14064d560  shared/sky/Sky.cpp:438
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_Sky_Initialize {
#define NIPOINT3COPY_SPECIAL_MEMBERS

class NiNode;
class NiAlphaProperty;
class NiObjectNET;
struct NodeMethods {
    void *destroy;
    void (*deleteThis)(NiObjectNET *);
    void *objectMethods[40];
    void (*attachProperty)(NiNode *, NiAlphaProperty *);
    void *sceneMethods[15];
    void (*attachChild)(NiNode *, NiNode *, bool);
    void *childrenMethods[2];
    void (*detachChild)(NiNode *, NiNode *);
};
class NiObjectNET : public NiRefObject {
protected:
    NiObjectNET();

public:
    void *m_kName, *m_spControllers, *m_ppkExtra;
};

class NiNode : public NiObjectNET {
public:
    NodeMethods *Methods() { return *reinterpret_cast<NodeMethods **>(this); }
    NiNode *parent;
    char transformState[0x60 - 0x30];
    NiPoint3 localTranslate;
    char worldState[0x108 - 0x6c];
    unsigned __int64 flags;
    char childData[0x140 - 0x110];
    NiNode(unsigned capacity);
    static void *operator new(size_t bytes) throw() { return MemoryManager::Instance().Allocate(bytes, 16, true); }
};
class BSMultiBound;
class BSMultiBoundNode : public NiNode {
public:
    BSMultiBound* multiBound;
    unsigned cullingMode;
    BSMultiBoundNode();
};

class NiProperty : public NiObjectNET {
public:
    virtual ~NiProperty();
};
template <class T, class Base> class NiTFlags {
public:
    T m_flags;
    NiTFlags(T f = 0) : m_flags(f) {}
    void SetField(T value, T mask, unsigned pos) { m_flags = (m_flags & ~mask) | (value << pos); }
    void SetBit(bool b, T mask) {
        if (b)
            m_flags |= mask;
        else
            m_flags &= ~mask;
    }
};
class NiAlphaProperty : public NiProperty {
public:
    NiTFlags<unsigned short, NiProperty> m_uFlags;
    unsigned char m_ucAlphaTestRef;
    virtual ~NiAlphaProperty();
    void SetSrcBlendMode(unsigned short mode) { m_uFlags.SetField(mode, 30, 1); }
    void SetDestBlendMode(unsigned short mode) { m_uFlags.SetField(mode, 480, 5); }
    void SetAlphaBlending(bool enable) { m_uFlags.SetBit(enable, 1); }
    void SetNoSorter(bool enable) { m_uFlags.SetBit(enable, 8192); }
    void SetTestRef(unsigned char ref) { m_ucAlphaTestRef = ref; }
    NiAlphaProperty() {
        SetAlphaBlending(false);
        SetSrcBlendMode(6);
        SetDestBlendMode(7);
        SetNoSorter(false);
        SetTestRef(0);
    }
    static void *operator new(size_t bytes) throw() { return MemoryManager::Instance().Allocate(bytes, 0, false); }
};
template <class T> class NiPointer {
public:
    T *m_pObject;
    T *operator->() const { return m_pObject; }
    void Acquire(T *p) {
        if (p)
            p->IncRefCount();
    }
    void Release(T *p) {
        if (p)
            p->DecRefCount();
    }
    NiPointer(T *p) : m_pObject(p) { Acquire(m_pObject); }
    ~NiPointer() { Release(m_pObject); }
    NiPointer &operator=(T *value) {
        T *old = m_pObject;
        if (old != value) {
            if (value)
                value->IncRefCount();
            m_pObject = value;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
};
class SkyObject {
public:
    virtual ~SkyObject();
    static void *operator new(size_t bytes) throw() { return MemoryManager::Instance().Allocate(bytes, 0, false); }
};
class BSFogProperty;
class Atmosphere : public SkyObject {
    char atmosphereState[0x30];

public:
    Atmosphere();
    void Init(NiNode *, BSFogProperty *);
};
class Stars : public SkyObject {
    char starsState[0x18];

public:
    Stars();
    void Init(NiNode *);
};
class Sun : public SkyObject {
    char sunState[0x50];

public:
    Sun();
    void Init(NiNode *);
};
class Clouds : public SkyObject {
    char cloudState[0x510];

public:
    Clouds();
    void Init(NiNode *);
};
class Precipitation : public SkyObject {
    friend class Sky;
    char precipitationState[0x98];
    Precipitation();
};
class Moon;

extern bool bPrecipitation_uValue_str, bPrecipitationOcclusion_uValue_str, Precipitation_bRainOcclusion;
extern float BSSkyShader_pLUMRamp, BSSkyShader_pLUMRamp_1;
extern __declspec(thread) unsigned etMemContextS;
struct SkyMemoryContext {
    unsigned prior;
    SkyMemoryContext() : prior(etMemContextS) { etMemContextS = 90; }
    ~SkyMemoryContext() { etMemContextS = prior; }
};
class Sky {
    void *vtable;
    NiPointer<BSMultiBoundNode> spRoot;
    NiPointer<NiNode> spMoonsRoot;
    char climateData[0x70 - 0x18];
    Atmosphere *pAtmosphere;
    Stars *pStars;
    Sun *pSun;
    Clouds *pClouds;
    Moon *pMasser, *pSecunda;
    Precipitation *pPrecip;
    char weatherState[0x300 - 0xa8];
    float fLastExtWetness;

public:
    void Initialize(BSMultiBoundNode *apRoot, BSFogProperty *apFog);
    void InitMoons();
};
// src: PC_PDB_2019 0x14064d560
void Sky::Initialize(BSMultiBoundNode *apRoot, BSFogProperty *apFog) {
    SkyMemoryContext context;
    if (spRoot.m_pObject) {
        NiNode *parent = spRoot->parent;
        if (parent)
            parent->Methods()->detachChild(parent, spRoot.m_pObject);
        spRoot = 0;
    }
    if (apRoot)
        spRoot = apRoot;
    else {
        spRoot = new BSMultiBoundNode;
        spRoot->cullingMode = 1;
        spRoot->flags |= 1ull << 44;
        spRoot->flags |= 2;
    }
    spRoot->localTranslate = NiPoint3::ZERO;
    delete pAtmosphere;
    pAtmosphere = new Atmosphere;
    pAtmosphere->Init(spRoot.m_pObject, apFog);
    delete pStars;
    pStars = new Stars;
    pStars->Init(spRoot.m_pObject);
    delete pSun;
    pSun = new Sun;
    pSun->Init(spRoot.m_pObject);
    spMoonsRoot = new NiNode(0);
    spRoot->Methods()->attachChild(spRoot.m_pObject, spMoonsRoot.m_pObject, true);
    InitMoons();
    delete pPrecip;
    if (bPrecipitation_uValue_str)
        pPrecip = new Precipitation;
    else
        pPrecip = 0;
    fLastExtWetness = 0.0f;
    delete pClouds;
    pClouds = new Clouds;
    pClouds->Init(spRoot.m_pObject);
    {
        NiAlphaProperty *created = new NiAlphaProperty;
        const NiPointer<BSMultiBoundNode> &root = spRoot;
        NiPointer<NiAlphaProperty> alpha(created);
        // Enable blending with source alpha and inverse source alpha, without sorting.
        alpha->m_uFlags.m_flags &= 0xfeed;
        alpha->m_uFlags.m_flags |= 0x20ed;
        root->Methods()->attachProperty(root.m_pObject, alpha.m_pObject);
    }
    Precipitation_bRainOcclusion = bPrecipitationOcclusion_uValue_str;
    BSSkyShader_pLUMRamp = 1.0f;
    BSSkyShader_pLUMRamp_1 = 1.0f;
}
}   // namespace ns_Sky_Initialize
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x140650f20  shared/sky/Sky.cpp:3582
namespace ns_Sky_UpdateWindowReflections {
// Files the allocations made while it lives under a memory context, and restores the previous one.
class MemoryContextScope
{
public:
    explicit MemoryContextScope(uint32_t auiContext) : uiPreviousContext(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

class NiColor
{
public:
    NiColor operator*(float afScale) const
    {
        NiColor kResult;
        kResult.r = r * afScale;
        kResult.g = g * afScale;
        kResult.b = b * afScale;
        return kResult;
    }

    float r;
    float g;
    float b;
};

class NiAVObject
{
public:
    // NiAVObject's virtual SetAppCulled, slot 45 of its vftable.
    void SetAppCulled(bool abCulled)
    {
        typedef void (*SetAppCulledFunc)(NiAVObject*, bool);
        (*reinterpret_cast<SetAppCulledFunc**>(this))[45](this, abCulled);
    }

    bool GetAppCulled() const { return (*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 0x108) & 1) != 0; }
};

class NiNode : public NiAVObject
{
};

class BSMultiBoundNode;
class BGSLightingTemplate;
class TESClimate;
class TESWeather;
class TESRegion;
class TESImageSpace;
class Stars;
class Sun;
class Moon;
class Precipitation;
class SkySound;
class Sky;

class Atmosphere
{
public:
    virtual ~Atmosphere();
    virtual void Init(NiNode* apRoot);
    virtual void Update(Sky* apSky, float afSecondsPassed);
};

class Clouds
{
public:
    virtual ~Clouds();
    virtual void Init(NiNode* apRoot);
    virtual void Update(Sky* apSky, float afSecondsPassed);
};

namespace BSGraphics
{
    class Renderer
    {
    public:
        void SetClearColor(float afR, float afG, float afB, float afA);
        void RestorePreviousClearColor();
    };
}

extern BSGraphics::Renderer BSGraphics_gRenderer;   // the renderer
extern SettingT<GameSettingCollection> fSecondsBetweenWindowUpdate;
extern char* BSTSingletonSDMBase_pinstanceS_TESWaterSystem;
extern bool bdoneUpdating;
extern char* tes_2;

class Sky
{
public:
    enum SKY_MODE
    {
        SM_NONE,
        SM_INTERIOR,
        SM_SKYDOME_ONLY,
        SM_FULL
    };

    virtual ~Sky();

    void Update(float afSecondsPassed);
    void UpdateColors();
    void UpdateFog();
    void UpdateWindowReflections(float afSecondsPassed);

    BSMultiBoundNode* spRoot;
    NiNode* spMoonsRoot;
    NiNode* spAuroraRoot;
    void* hAurora3d;
    BGSLightingTemplate* pExtLightingOverride;
    unsigned int hCurrentRoom;
    unsigned int hPreviousRoom;
    float fLightingTransition;
    float fLightingTransitionTimer;
    TESClimate* pCurrentClimate;
    TESWeather* pCurrentWeather;
    TESWeather* pLastWeather;
    TESWeather* pDefaultWeather;
    TESWeather* pOverrideWeather;
    TESRegion* pCurrentRegion;
    Atmosphere* pAtmosphere;
    Stars* pStars;
    Sun* pSun;
    Clouds* pClouds;
    Moon* pMasser;
    Moon* pSecunda;
    Precipitation* pPrecip;
    NiColor SkyColor[19];
    NiColor PrevSkyColorA[19];
    NiColor PrevDirAmbColorsA[3][2];
    NiColorA PrevSpecTintFres;
    TESImageSpace* pPrevImageSpace;
    float fPrevFogDistancesA[8];
    float fPrevFogHeight;
    float fPrevFogPower;
    float fPrevFogClamp;
    float fPrevFogHighDensityScale;
    float fLastExtWetness;
    NiColor WaterFogColor;
    NiColor SunSpecularColor;
    float fWindSpeed;
    float fWindAngle;
    float fWindTurbulence;
    float fFogDistances[8];
    float fFogHeight;
    float fFogPower;
    float fFogClamp;
    float fFogHighDensityScale;
    float fCurrentGameHour;
    float fLastWeatherUpdate;
    float fCurrentWeatherPct;
    float fLastWindDirection;
    float fLastWindDirectionRange;
    SKY_MODE eMode;
    void* pSkySoundList;
    float fFlash;
    unsigned __int64 uiFlashTime;
    unsigned int uiLastMoonPhaseUpdate;
    float fWindowReflectionTimer;
};

// src: PC_PDB_2019 0x140650f20
void Sky::UpdateWindowReflections(float afSecondsPassed)
{
    MemoryContextScope kContext(0x5a);

    bool bMoonsCulled = false;
    if (!BSTSingletonSDMBase_pinstanceS_TESWaterSystem[0xb0])
    {
        if (fWindowReflectionTimer >= fSecondsBetweenWindowUpdate.uValue.f || !bdoneUpdating)
        {
            fWindowReflectionTimer = 0.0f;
            const SKY_MODE eOldMode = eMode;
            if (tes_2 && *reinterpret_cast<void**>(tes_2 + 0x58))
            {
                eMode = SM_FULL;
                UpdateColors();
                UpdateFog();
                if (pAtmosphere)
                {
                    pAtmosphere->Update(this, afSecondsPassed);
                }
                if (pClouds)
                {
                    pClouds->Update(this, afSecondsPassed);
                }
                if (spMoonsRoot)
                {
                    bMoonsCulled = spMoonsRoot->GetAppCulled();
                    spMoonsRoot->SetAppCulled(true);
                }
                NiColor kClearColor = SkyColor[8] * 0.5f;
                BSGraphics_gRenderer.SetClearColor(kClearColor.r, kClearColor.g, kClearColor.b, 1.0f);
            }
            if (tes_2 && *reinterpret_cast<void**>(tes_2 + 0x58))
            {
                eMode = eOldMode;
                Update(0.0f);
                if (spMoonsRoot)
                {
                    spMoonsRoot->SetAppCulled(bMoonsCulled);
                }
                BSGraphics_gRenderer.RestorePreviousClearColor();
            }
        }
        else
        {
            fWindowReflectionTimer += afSecondsPassed;
        }
    }
}
}   // namespace ns_Sky_UpdateWindowReflections

// @f4 0x140651570  shared/sky/Sky.cpp:2265
namespace ns_Sky_HandleClimateChange {

extern const char str_empty[];   // the engine's shared empty string (a literal "" does not bind to it here)

// src: PC_PDB_2019 (DynamicMemoryManagementPol<T,N>: the heap policy of the engine's strings; Allocate is protected)
template <class T, int N>
class DynamicMemoryManagementPol
{
protected:
    unsigned __int64 Allocate(unsigned __int64 auiSize, T*& arpString);
};

// src: PC_PDB_2019 0x140043110
// @f4-second-body 0x140043110
template <class T, int N>
unsigned __int64 DynamicMemoryManagementPol<T, N>::Allocate(unsigned __int64 auiSize, T*& arpString)
{
    if (auiSize > static_cast<unsigned __int64>(N))
        auiSize = static_cast<unsigned __int64>(N);
    arpString = static_cast<T*>(MemoryManager::Instance().Allocate(auiSize, 0, false));
    return arpString ? auiSize : 0;
}

// src: PC_PDB_2019 (BSStringT<T,N,Policy>: text, length and capacity; 0xFFFF in the length means "count it")
template <class T, int N, template <class, int> class Policy>
class BSStringT : public Policy<T, N>
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    ~BSStringT()
    {
        if (pString)
            MemoryManager::Instance().Deallocate(pString, false);
    }

    bool Set(const T* apString, unsigned __int64 auiMaxLen = 0);
    BSStringT& operator+=(const T* apString);

    // src: PC_PDB_2019 (BSStringT::QLength: 0xFFFF means the text is longer and is counted)
    unsigned int QLength() const { return sLen == 0xFFFF ? static_cast<unsigned int>(strlen(pString)) : sLen; }

    // src: reasoned name (the empty text when no buffer is allocated)
    operator const T*() const { return pString ? pString : str_empty; }

    T* pString;                // 0x0
    unsigned short sLen;       // 0x8
    unsigned short sMaxLen;    // 0xA
};

// src: PC_PDB_2019 0x140044040 (the parameters apString and auiMaxLen)
// @f4-second-body 0x140044040
template <class T, int N, template <class, int> class Policy>
bool BSStringT<T, N, Policy>::Set(const T* apString, unsigned __int64 auiMaxLen)
{
    unsigned __int64 uiLength = apString ? strlen(apString) : 0;
    // Q14: the zero test first, as the kept copy lays the two blocks out (a ternary or the other order moves them)
    if (!auiMaxLen)
        auiMaxLen = uiLength + 1;
    else
        ++auiMaxLen;
    T* pOldString = pString;
    if (auiMaxLen > sMaxLen)
    {
        const unsigned __int64 uiAllocated = this->Allocate(auiMaxLen, pString);
        sMaxLen = static_cast<unsigned short>(uiAllocated <= 0xFFFF ? uiAllocated : 0xFFFF);
        if (sMaxLen < auiMaxLen)
            auiMaxLen = sMaxLen;
    }
    if (auiMaxLen <= uiLength)
        uiLength = auiMaxLen - 1;
    if (pString)
    {
        if (apString)
        {
            if (sMaxLen >= 1)
            {
                const unsigned __int64 uiDestSize = sMaxLen < uiLength ? sMaxLen : uiLength;
                if (apString + uiLength > pString && pString + uiDestSize > apString)
                    memmove_s(pString, uiDestSize, apString, uiLength);
                else
                    memcpy_s(pString, uiDestSize, apString, uiLength);
                pString[uiLength] = 0;
                sLen = static_cast<unsigned short>(uiLength <= 0xFFFF ? uiLength : 0xFFFF);
            }
            else
            {
                sLen = 0;
            }
        }
        else if (auiMaxLen)
        {
            *pString = 0;
            sLen = 0;
        }
        else
        {
            pString = 0;
            sLen = 0;
            sMaxLen = 0;
        }
        if (pOldString != pString && pOldString)
            MemoryManager::Instance().Deallocate(pOldString, false);
    }
    return uiLength != 0;
}

// src: PC_PDB_2019 0x14006e150
// @f4-second-body 0x14006e150
template <class T, int N, template <class, int> class Policy>
BSStringT<T, N, Policy>& BSStringT<T, N, Policy>::operator+=(const T* apString)
{
    if (apString)
    {
        unsigned __int64 uiCount = strlen(apString);
        unsigned __int64 uiNewLength = QLength() + uiCount;
        if (uiNewLength >= sMaxLen)
        {
            Set(pString, uiNewLength);
            const unsigned __int64 uiMax = static_cast<unsigned __int64>(sMaxLen) - 1;
            uiNewLength = uiNewLength < uiMax ? uiNewLength : uiMax;
            uiCount = uiNewLength - QLength();
        }
        if (pString)
        {
            // Q14: the length kept as QLength's 32-bit value and the free space widened before the subtraction (kept copy)
            const unsigned int uiLength = QLength();
            T* pDest = pString + uiLength;
            const unsigned __int64 uiSpace = static_cast<unsigned __int64>(sMaxLen) - uiLength;
            const unsigned __int64 uiDestSize = uiSpace < uiCount ? uiSpace : uiCount;
            // the kept copy's overlap test ends the destination at pString + uiDestSize, not pDest + uiDestSize
            if (apString + uiCount > pDest && pString + uiDestSize > apString)
                memmove_s(pDest, uiDestSize, apString, uiCount);
            else
                memcpy_s(pDest, uiDestSize, apString, uiCount);
            pString[uiNewLength] = 0;
            sLen = static_cast<unsigned short>(uiNewLength <= 0xFFFF ? uiNewLength : 0xFFFF);
        }
        else
        {
            Set(apString);
        }
    }
    return *this;
}

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// src: Gamebryo NiTexture (reference counted through NiRefObject; nothing else is used here)
class NiTexture : public NiRefObject
{
};

// src: Gamebryo NiTFlags (the flag word with its bit setter)
template <class T, class O>
class NiTFlags
{
public:
    void SetBit(bool bVal, T uMask)
    {
        if (bVal)
            m_uFlags |= uMask;
        else
            m_uFlags &= ~uMask;
    }

    T m_uFlags;
};

// src: PC_PDB_2019 NiAVObject (m_uFlags at 0x108)
class NiAVObject : public NiRefObject
{
public:
    // src: Gamebryo NiAVObject (DISPLAY_OBJECT_MASK)
    enum { DISPLAY_OBJECT_MASK = 0x20 };

    void SetDisplayObject(bool bDisplay) { m_uFlags.SetBit(bDisplay, DISPLAY_OBJECT_MASK); }
    void Update(class NiUpdateData& arData);

    unsigned char pad10[0x108 - 0x10];
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;   // 0x108
};

// src: modding community (BSSkyShaderProperty: its base texture at 0x80)
class BSSkyShaderProperty : public NiRefObject
{
public:
    void SetTexture(unsigned int auiIndex, NiTexture* apTexture);

    unsigned char pad10[0x80 - 0x10];
    NiPointer<NiTexture> spBaseTexture;   // 0x80
};

// src: PC_PDB_2019 BSGeometry (spProperties at 0x130; [1] is the shader property)
class BSGeometry : public NiAVObject
{
public:
    BSSkyShaderProperty* GetShaderProperty() const { return static_cast<BSSkyShaderProperty*>(static_cast<NiRefObject*>(spProperties[1])); }

    unsigned char pad110[0x130 - 0x110];
    NiPointer<NiRefObject> spProperties[2];   // 0x130
};

class TESWeather;
class TESRegion;
class Atmosphere;
class Clouds;
class Moon;

// src: modding community (TESTexture: a texture name with its default folder)
class TESTexture : public BaseFormComponent
{
public:
    virtual unsigned int GetMaxAllowedSize();                // slot 7 (+0x38)
    virtual const char* GetAsNormalFile(BSString& arName) const;   // slot 8 (+0x40)
    virtual const char* GetDefaultPath() const;              // slot 9 (+0x48)

    BSFixedString textureName;   // 0x8
};

// src: modding community (TESModel: GetModel is its first new slot)
class TESModel : public BaseFormComponent
{
public:
    virtual const char* GetModel() const;   // slot 7 (+0x38)

    BSFixedString cModel;   // 0x8
    unsigned char pad10[0x30 - 0x10];
};

// src: modding community (TESClimate: night sky model at 0x20, sun and glare textures at 0x60)
class TESClimate : public TESForm
{
public:
    TESModel mNightSky;             // 0x20
    unsigned char weatherList[0x10];
    TESTexture txSkyObjects[2];     // 0x60: the sun, the sun glare
};

class Stars
{
public:
    void LoadGeometry(const char* apModel);
};

// src: modding community (Sun: billboard nodes at 0x10 and 0x18, base and glare meshes at 0x20 and 0x30)
class Sun
{
public:
    unsigned char skyObject[0x10];
    NiAVObject* spSunBaseNode;    // 0x10
    NiAVObject* spSunGlareNode;   // 0x18
    BSGeometry* spSunBase;        // 0x20
    BSGeometry* spSunQuery;       // 0x28
    BSGeometry* spSunGlare;       // 0x30
};

class BSShaderManager
{
public:
    static void GetTexture(const char* apName, bool abDemand, NiPointer<NiTexture>& arspTexture, bool abForceSRGB, bool abSearch, bool abLoad);
};

class NiCamera;

// src: PC_PDB_2019 (NiUpdateData: the update time, camera and flags)
class NiUpdateData
{
public:
    NiUpdateData(float afTime, unsigned int auiFlags) : fTime(afTime), pCamera(0), Flags(auiFlags), RenderObjects(0), FadeNodeDepth(0) {}

    float fTime;                  // 0x00
    NiCamera* pCamera;            // 0x08
    unsigned int Flags;           // 0x10
    unsigned int RenderObjects;   // 0x14
    unsigned int FadeNodeDepth;   // 0x18
};

// src: PC_PDB_2019 (BSMultiBoundNode, a NiNode; only the non-virtual NiAVObject::Update is used here)
class BSMultiBoundNode : public NiAVObject
{
};

// src: PC_PDB_2019 Sky (fields at their PDB offsets)
class NiNode;
class BGSLightingTemplate;
class Sky
{
public:
    // src: PC_PDB_2019 (Sky::SKY_MODE)
    enum SKY_MODE
    {
        SM_NONE = 0,
        SM_INTERIOR = 1,
        SM_SKYDOME_ONLY = 2,
        SM_FULL = 3
    };

    virtual ~Sky();

    void InitMoons();
    void HandleClimateChange();

    NiPointer<BSMultiBoundNode> spRoot;   // 0x08
    NiNode* spMoonsRoot;                 // 0x10 NiPointer<NiNode>
    NiNode* spAuroraRoot;                // 0x18 NiPointer<NiNode>
    void* hAurora3d;                   // 0x20 BSResource handle
    BGSLightingTemplate* pExtLightingOverride;        // 0x28 BGSLightingTemplate*
    unsigned int hCurrentRoom;         // 0x30 BSPointerHandle<TESObjectREFR>
    unsigned int hPreviousRoom;        // 0x34
    float fLightingTransition;         // 0x38
    float fLightingTransitionTimer;    // 0x3c
    TESClimate* pCurrentClimate;   // 0x40
    TESWeather* pCurrentWeather;   // 0x48
    TESWeather* pLastWeather;      // 0x50
    TESWeather* pDefaultWeather;   // 0x58
    TESWeather* pOverrideWeather;  // 0x60
    TESRegion* pCurrentRegion;     // 0x68
    Atmosphere* pAtmosphere;       // 0x70
    Stars* pStars;                 // 0x78
    Sun* pSun;                     // 0x80
    Clouds* pClouds;               // 0x88
    Moon* pMasser;                 // 0x90
    Moon* pSecunda;                // 0x98
    unsigned char padA0[0x36c - 0xa0];   // the precipitation, colours, fog and wind state (not used here)
    SKY_MODE eMode;                // 0x36c
    unsigned char pad370[0x394 - 0x370];
    unsigned int uiFlags;          // 0x394: bit 6 (0x40) asks for a climate change
};

// src: PC_PDB_2019 0x140651570
void Sky::HandleClimateChange()
{
    if (uiFlags & 0x40)
    {
        if (pStars && (eMode == SM_SKYDOME_ONLY || eMode == SM_FULL))
            pStars->LoadGeometry(pCurrentClimate->mNightSky.GetModel());

        if (pSun && (eMode == SM_SKYDOME_ONLY || eMode == SM_FULL))
        {
            BSSkyShaderProperty* pProperty = pSun->spSunBase->GetShaderProperty();
            BSString strfilename;
            NiTexture* pTexture = 0;
            // Q14: the climate's sun texture taken after the string and the texture pointer are set up (taken first, it
            // holds the zero register's place and rotates rsi, r14 and r15)
            TESTexture* pSkyTexture = &pCurrentClimate->txSkyObjects[0];
            if (pSkyTexture && pSkyTexture->textureName.QLength())
            {
                NiPointer<NiTexture> spTex;
                strfilename.Set(pSkyTexture->GetDefaultPath());
                strfilename += pSkyTexture->textureName.QString();
                BSShaderManager::GetTexture(strfilename, true, spTex, false, true, false);
                // Q14: the texture in its own local, handed on to pTexture after SetTexture (as in the verified
                // Sky::ReloadAllTextures; assigning pTexture first gives it the load's register and rotates three
                // callee-saved registers)
                NiTexture* pNewTexture = spTex;
                if (pNewTexture)
                    pProperty->SetTexture(0, pNewTexture);
                pTexture = pNewTexture;
            }
            pSun->spSunBaseNode->SetDisplayObject(pTexture != 0);

            pProperty = pSun->spSunGlare->GetShaderProperty();
            pSkyTexture = &pCurrentClimate->txSkyObjects[1];
            if (pSkyTexture && pSkyTexture->textureName.QLength())
            {
                strfilename.Set(pSkyTexture->GetDefaultPath());
                strfilename += pSkyTexture->textureName.QString();
                NiPointer<NiTexture> spTex;
                BSShaderManager::GetTexture(strfilename, true, spTex, false, true, false);
                NiTexture* pNewTexture = spTex;   // Q14: as for the sun's base texture
                if (pNewTexture)
                    pProperty->SetTexture(0, pNewTexture);
                pTexture = pNewTexture;
            }
            pSun->spSunGlareNode->SetDisplayObject(pTexture != 0);
        }

        InitMoons();

        NiUpdateData UpdateData(0.0f, 0);
        spRoot->Update(UpdateData);
        uiFlags &= ~0x40u;
    }
}
}   // namespace ns_Sky_HandleClimateChange

// @f4 0x140654220  shared/sky/Sky.cpp:3259
namespace ns_Sky_ReloadAllTextures {
extern __declspec(thread) uint32_t etMemContextS;   // the thread's memory context

// Files the allocations of a scope under one memory context.
struct MemoryContextScope
{
    explicit MemoryContextScope(uint32_t auiContext) : uiPreviousContext(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPreviousContext; }

    uint32_t uiPreviousContext;
};


extern const char str_empty[];   // the engine's shared empty string (a literal "" does not bind to it here)

// src: PC_PDB_2019 (DynamicMemoryManagementPol<T,N>: the heap policy of the engine's strings; Allocate is protected)
template <class T, int N>
class DynamicMemoryManagementPol
{
protected:
    unsigned __int64 Allocate(unsigned __int64 auiSize, T*& arpString);
};

// src: PC_PDB_2019 0x140043110
// @f4-second-body 0x140043110
template <class T, int N>
unsigned __int64 DynamicMemoryManagementPol<T, N>::Allocate(unsigned __int64 auiSize, T*& arpString)
{
    if (auiSize > static_cast<unsigned __int64>(N))
        auiSize = static_cast<unsigned __int64>(N);
    arpString = static_cast<T*>(MemoryManager::Instance().Allocate(auiSize, 0, false));
    return arpString ? auiSize : 0;
}

// src: PC_PDB_2019 (BSStringT<T,N,Policy>: text, length and capacity; 0xFFFF in the length means "count it")
template <class T, int N, template <class, int> class Policy>
class BSStringT : public Policy<T, N>
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    ~BSStringT()
    {
        if (pString)
            MemoryManager::Instance().Deallocate(pString, false);
    }

    bool Set(const T* apString, unsigned __int64 auiMaxLen = 0);
    BSStringT& operator+=(const T* apString);

    // src: PC_PDB_2019 (BSStringT::QLength: 0xFFFF means the text is longer and is counted)
    unsigned int QLength() const { return sLen == 0xFFFF ? static_cast<unsigned int>(strlen(pString)) : sLen; }

    // src: reasoned name (the empty text when no buffer is allocated)
    operator const T*() const { return pString ? pString : str_empty; }

    T* pString;                // 0x0
    unsigned short sLen;       // 0x8
    unsigned short sMaxLen;    // 0xA
};

// src: PC_PDB_2019 0x140044040 (the parameters apString and auiMaxLen)
// @f4-second-body 0x140044040
template <class T, int N, template <class, int> class Policy>
bool BSStringT<T, N, Policy>::Set(const T* apString, unsigned __int64 auiMaxLen)
{
    unsigned __int64 uiLength = apString ? strlen(apString) : 0;
    // Q14: the zero test first, as the kept copy lays the two blocks out (a ternary or the other order moves them)
    if (!auiMaxLen)
        auiMaxLen = uiLength + 1;
    else
        ++auiMaxLen;
    T* pOldString = pString;
    if (auiMaxLen > sMaxLen)
    {
        const unsigned __int64 uiAllocated = this->Allocate(auiMaxLen, pString);
        sMaxLen = static_cast<unsigned short>(uiAllocated <= 0xFFFF ? uiAllocated : 0xFFFF);
        if (sMaxLen < auiMaxLen)
            auiMaxLen = sMaxLen;
    }
    if (auiMaxLen <= uiLength)
        uiLength = auiMaxLen - 1;
    if (pString)
    {
        if (apString)
        {
            if (sMaxLen >= 1)
            {
                const unsigned __int64 uiDestSize = sMaxLen < uiLength ? sMaxLen : uiLength;
                if (apString + uiLength > pString && pString + uiDestSize > apString)
                    memmove_s(pString, uiDestSize, apString, uiLength);
                else
                    memcpy_s(pString, uiDestSize, apString, uiLength);
                pString[uiLength] = 0;
                sLen = static_cast<unsigned short>(uiLength <= 0xFFFF ? uiLength : 0xFFFF);
            }
            else
            {
                sLen = 0;
            }
        }
        else if (auiMaxLen)
        {
            *pString = 0;
            sLen = 0;
        }
        else
        {
            pString = 0;
            sLen = 0;
            sMaxLen = 0;
        }
        if (pOldString != pString && pOldString)
            MemoryManager::Instance().Deallocate(pOldString, false);
    }
    return uiLength != 0;
}

// src: PC_PDB_2019 0x14006e150
// @f4-second-body 0x14006e150
template <class T, int N, template <class, int> class Policy>
BSStringT<T, N, Policy>& BSStringT<T, N, Policy>::operator+=(const T* apString)
{
    if (apString)
    {
        unsigned __int64 uiCount = strlen(apString);
        unsigned __int64 uiNewLength = QLength() + uiCount;
        if (uiNewLength >= sMaxLen)
        {
            Set(pString, uiNewLength);
            const unsigned __int64 uiMax = static_cast<unsigned __int64>(sMaxLen) - 1;
            uiNewLength = uiNewLength < uiMax ? uiNewLength : uiMax;
            uiCount = uiNewLength - QLength();
        }
        if (pString)
        {
            // Q14: the length kept as QLength's 32-bit value and the free space widened before the subtraction (kept copy)
            const unsigned int uiLength = QLength();
            T* pDest = pString + uiLength;
            const unsigned __int64 uiSpace = static_cast<unsigned __int64>(sMaxLen) - uiLength;
            const unsigned __int64 uiDestSize = uiSpace < uiCount ? uiSpace : uiCount;
            // the kept copy's overlap test ends the destination at pString + uiDestSize, not pDest + uiDestSize
            if (apString + uiCount > pDest && pString + uiDestSize > apString)
                memmove_s(pDest, uiDestSize, apString, uiCount);
            else
                memcpy_s(pDest, uiDestSize, apString, uiCount);
            pString[uiNewLength] = 0;
            sLen = static_cast<unsigned short>(uiNewLength <= 0xFFFF ? uiNewLength : 0xFFFF);
        }
        else
        {
            Set(apString);
        }
    }
    return *this;
}

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// src: Gamebryo NiTexture (reference counted through NiRefObject; nothing else is used here)
class NiTexture : public NiRefObject
{
};

// src: Gamebryo NiTFlags (the flag word with its bit setter)
template <class T, class O>
class NiTFlags
{
public:
    void SetBit(bool bVal, T uMask)
    {
        if (bVal)
            m_uFlags |= uMask;
        else
            m_uFlags &= ~uMask;
    }

    T m_uFlags;
};

// src: PC_PDB_2019 NiAVObject (m_uFlags at 0x108)
class NiAVObject : public NiRefObject
{
public:
    // src: Gamebryo NiAVObject (DISPLAY_OBJECT_MASK)
    enum { DISPLAY_OBJECT_MASK = 0x20 };

    void SetDisplayObject(bool bDisplay) { m_uFlags.SetBit(bDisplay, DISPLAY_OBJECT_MASK); }

    unsigned char pad10[0x108 - 0x10];
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;   // 0x108
};

// src: modding community (BSSkyShaderProperty: its base texture at 0x80)
class BSSkyShaderProperty : public NiRefObject
{
public:
    void SetTexture(unsigned int auiIndex, NiTexture* apTexture);

    unsigned char pad10[0x80 - 0x10];
    NiPointer<NiTexture> spBaseTexture;   // 0x80
};

// src: PC_PDB_2019 BSGeometry (spProperties at 0x130; [1] is the shader property)
class BSGeometry : public NiAVObject
{
public:
    BSSkyShaderProperty* GetShaderProperty() const { return static_cast<BSSkyShaderProperty*>(static_cast<NiRefObject*>(spProperties[1])); }

    unsigned char pad110[0x130 - 0x110];
    NiPointer<NiRefObject> spProperties[2];   // 0x130
};

class TESWeather;
class TESRegion;
class Atmosphere;

// src: modding community (TESTexture: a texture name with its default folder)
class TESTexture : public BaseFormComponent
{
public:
    virtual unsigned int GetMaxAllowedSize();                // slot 7 (+0x38)
    virtual const char* GetAsNormalFile(BSString& arName) const;   // slot 8 (+0x40)
    virtual const char* GetDefaultPath() const;              // slot 9 (+0x48)

    BSFixedString textureName;   // 0x8
};

// src: modding community (TESModel: GetModel is its first new slot)
class TESModel : public BaseFormComponent
{
public:
    virtual const char* GetModel() const;   // slot 7 (+0x38)

    BSFixedString cModel;   // 0x8
    unsigned char pad10[0x30 - 0x10];
};

// src: modding community (TESClimate: night sky model at 0x20, sun and glare textures at 0x60)
class TESClimate : public TESForm
{
public:
    TESModel mNightSky;             // 0x20
    unsigned char weatherList[0x10];
    TESTexture txSkyObjects[2];     // 0x60: the sun, the sun glare
};

// src: PC_PDB_2019 Clouds
class Clouds
{
public:
    void SetBaseTexturesFromWeather(const TESWeather& arWeather);
};

class Stars
{
public:
    void LoadGeometry(const char* apModel);
};

// src: modding community (Moon: the meshes at 0x28 and 0x30, the texture update state at 0xd0)
class Moon
{
public:
    enum UpdateStatus { US_NONE, US_UPDATE, US_INITIALIZE };

    unsigned char skyObject[0x28];
    BSGeometry* spMoonMesh;      // 0x28
    BSGeometry* spShadowMesh;    // 0x30
    unsigned char pad38[0xd0 - 0x38];
    UpdateStatus eUpdateMoonTexture;   // 0xd0
};

// src: modding community (Sun: billboard nodes at 0x10 and 0x18, base and glare meshes at 0x20 and 0x30)
class Sun
{
public:
    unsigned char skyObject[0x10];
    NiAVObject* spSunBaseNode;    // 0x10
    NiAVObject* spSunGlareNode;   // 0x18
    BSGeometry* spSunBase;        // 0x20
    BSGeometry* spSunQuery;       // 0x28
    BSGeometry* spSunGlare;       // 0x30
};

// src: PC_PDB_2019 Sky (fields at their PDB offsets)
class BSMultiBoundNode;
class NiNode;
class BGSLightingTemplate;
class Sky
{
public:
    virtual ~Sky();

    void ReloadAllTextures();

    BSMultiBoundNode* spRoot;                      // 0x08 NiPointer<BSMultiBoundNode>
    NiNode* spMoonsRoot;                 // 0x10 NiPointer<NiNode>
    NiNode* spAuroraRoot;                // 0x18 NiPointer<NiNode>
    void* hAurora3d;                   // 0x20 BSResource handle
    BGSLightingTemplate* pExtLightingOverride;        // 0x28 BGSLightingTemplate*
    unsigned int hCurrentRoom;         // 0x30 BSPointerHandle<TESObjectREFR>
    unsigned int hPreviousRoom;        // 0x34
    float fLightingTransition;         // 0x38
    float fLightingTransitionTimer;    // 0x3c
    TESClimate* pCurrentClimate;   // 0x40
    TESWeather* pCurrentWeather;   // 0x48
    TESWeather* pLastWeather;      // 0x50
    TESWeather* pDefaultWeather;   // 0x58
    TESWeather* pOverrideWeather;  // 0x60
    TESRegion* pCurrentRegion;     // 0x68
    Atmosphere* pAtmosphere;       // 0x70
    Stars* pStars;                 // 0x78
    Sun* pSun;                     // 0x80
    Clouds* pClouds;               // 0x88
    Moon* pMasser;                 // 0x90
    Moon* pSecunda;                // 0x98
};

// src: reasoned (the save/load manager: only its global flag word at 0x360 is read; bit 1 is tested)
class BGSSaveLoadGame
{
public:
    unsigned char pad00[0x360];
    unsigned int iGlobalFlags;   // 0x360
};
extern BGSSaveLoadGame* pSaveLoadGame;

class BSShaderManager
{
public:
    static void GetTexture(const char* apName, bool abDemand, NiPointer<NiTexture>& arspTexture, bool abForceSRGB, bool abSearch, bool abLoad);
};

extern const char str_Textures_Sky_MoonShadow_dds[];   // the moons' shadow texture name

// src: PC_PDB_2019 0x140654220
void Sky::ReloadAllTextures()
{
    MemoryContextScope kContext(90);

    if (pClouds && !static_cast<bool>((pSaveLoadGame->iGlobalFlags >> 1) & 1))
    {
        // Q14: the last weather, else the current one, chosen in the condition (a ternary lays the tests out differently)
        TESWeather* pWeather = pLastWeather;
        if (pWeather || (pWeather = pCurrentWeather) != 0)
            pClouds->SetBaseTexturesFromWeather(*pWeather);
    }

    if (pMasser)
    {
        BSSkyShaderProperty* pProperty = pMasser->spShadowMesh->GetShaderProperty();
        NiPointer<NiTexture> spTex;
        BSShaderManager::GetTexture(str_Textures_Sky_MoonShadow_dds, true, spTex, false, true, false);
        NiTexture* pTexture = spTex;   // Q14: read once; the game tests the same value for the property and the flag
        if (pTexture)
            pProperty->spBaseTexture = pTexture;
        pMasser->spShadowMesh->SetDisplayObject(pTexture != 0);
        pMasser->eUpdateMoonTexture = Moon::US_INITIALIZE;
    }

    if (pSecunda)
    {
        BSSkyShaderProperty* pProperty = pSecunda->spShadowMesh->GetShaderProperty();
        NiPointer<NiTexture> spTex;
        BSShaderManager::GetTexture(str_Textures_Sky_MoonShadow_dds, true, spTex, false, true, false);
        NiTexture* pTexture = spTex;   // Q14: as for Masser
        if (pTexture)
            pProperty->spBaseTexture = pTexture;
        pSecunda->spShadowMesh->SetDisplayObject(pTexture != 0);
        pSecunda->eUpdateMoonTexture = Moon::US_INITIALIZE;
    }

    if (pSun && pCurrentClimate)
    {
        BSSkyShaderProperty* pProperty = pSun->spSunBase->GetShaderProperty();
        BSString strfilename;
        NiPointer<NiTexture> spTex;
        NiTexture* pTexture = spTex;
        TESTexture* pSkyTexture = &pCurrentClimate->txSkyObjects[0];
        if (pSkyTexture && pSkyTexture->textureName.QLength())
        {
            strfilename.Set(pSkyTexture->GetDefaultPath());
            strfilename += pSkyTexture->textureName.QString();
            BSShaderManager::GetTexture(strfilename, true, spTex, false, true, false);
            pTexture = spTex;
            if (pTexture)
                pProperty->SetTexture(0, pTexture);
        }
        pSun->spSunBaseNode->SetDisplayObject(pTexture != 0);

        pProperty = pSun->spSunGlare->GetShaderProperty();
        pSkyTexture = &pCurrentClimate->txSkyObjects[1];
        if (pSkyTexture && pSkyTexture->textureName.QLength())
        {
            strfilename.Set(pSkyTexture->GetDefaultPath());
            strfilename += pSkyTexture->textureName.QString();
            NiPointer<NiTexture> spTex2;
            BSShaderManager::GetTexture(strfilename, true, spTex2, false, true, false);
            // Q14: the glare texture in its own local, handed on to pTexture after SetTexture (assigning pTexture
            // first lets the compiler give it the load's register and rotates three callee-saved registers)
            NiTexture* pGlareTexture = spTex2;
            if (pGlareTexture)
                pProperty->SetTexture(0, pGlareTexture);
            pTexture = pGlareTexture;
        }
        pSun->spSunGlareNode->SetDisplayObject(pTexture != 0);
    }

    if (pStars && pCurrentClimate)
        pStars->LoadGeometry(pCurrentClimate->mNightSky.GetModel());
}
}   // namespace ns_Sky_ReloadAllTextures

// @f4 0x140654680  shared/sky/Sky.cpp:3352
namespace ns_Sky_Preload {
class TESObjectCELL;
class TESWeather;
class TESClimate;

class TESForm {
public:
    static TESForm* GetFormByNumericID(unsigned int id);
};

class TESRegion {
public:
    TESWeather* SelectWeather() const;
};

class TESWeatherList {
public:
    TESWeather* GetRandomWeather();
};

class Clouds {
public:
    void SetBaseTexturesFromWeather(const TESWeather& weather);
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
void BSTArrayBase_ctor(BSTArrayBase*);
void BSTArrayBase_dtor(BSTArrayBase*);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);

struct RegionArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;

    RegionArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&elements);
    }

    ~RegionArray() {
        if (allocator.data) {
            allocator.Deallocate();
            elements.size = 0;
        }
        BSTArrayBase_dtor(&elements);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

class PlayerRegionState {
public:
    struct Data {
        RegionArray regions;
        RegionArray regionalSounds;
        TESRegion* weatherRegion;
        TESRegion* musicRegion;
        float weatherBlend;
        float regionWeight;
        bool hasWeather;
        bool hasMusic;

        Data() : weatherRegion(0), musicRegion(0), weatherBlend(0), hasWeather(false), hasMusic(false) {}
    };

    static void DetermineRegionStateFromLocation(TESObjectCELL& cell, const NiPoint3& location, Data& result);
};

class BSMultiBoundNode;
class NiNode;
class BGSLightingTemplate;
class Atmosphere;
class Stars;
class Sun;
class Sky {
public:
    void Preload(TESObjectCELL* apCell, const NiPoint3& arLoc);
    void InitMoons();
    void ReloadAllTextures();

private:
    void* vtable;
    BSMultiBoundNode* spRoot;
    NiNode* spMoonsRoot;
    NiNode* spAuroraRoot;
    void* hAurora3d;
    BGSLightingTemplate* pExtLightingOverride;
    unsigned hCurrentRoom;
    unsigned hPreviousRoom;
    float fLightingTransition;
    float fLightingTransitionTimer;
    TESClimate* pCurrentClimate;
    TESWeather* pCurrentWeather;
    TESWeather* pLastWeather;
    TESWeather* pDefaultWeather;
    TESWeather* pOverrideWeather;
    TESRegion* pCurrentRegion;
    Atmosphere* pAtmosphere;
    Stars* pStars;
    Sun* pSun;
    Clouds* pClouds;
};

// src: PC_PDB_2019 0x140654680
void Sky::Preload(TESObjectCELL* apCell, const NiPoint3& arLoc) {
    if (pClouds && !pCurrentWeather) {
        TESWeather* weather = pOverrideWeather;
        if (!weather) {
            if (apCell) {
                PlayerRegionState::Data regionData;
                PlayerRegionState::DetermineRegionStateFromLocation(*apCell, arLoc, regionData);
                if (regionData.weatherRegion)
                    weather = regionData.weatherRegion->SelectWeather();
            }
            if (!weather && pCurrentClimate) {
                if (!pDefaultWeather) {
                    TESWeatherList* weatherList = reinterpret_cast<TESWeatherList*>(
                        reinterpret_cast<char*>(pCurrentClimate) + 0x50);
                    pDefaultWeather = weatherList->GetRandomWeather();
                    if (!pDefaultWeather)
                        pDefaultWeather = reinterpret_cast<TESWeather*>(TESForm::GetFormByNumericID(0x15e));
                }
                weather = pDefaultWeather;
            }
        }
        if (weather)
            pClouds->SetBaseTexturesFromWeather(*weather);
    }
    InitMoons();
    ReloadAllTextures();
}
}   // namespace ns_Sky_Preload

// @f4 0x140655d40  shared/sky/Sky.cpp:4308
namespace ns_Sky_AddSkyStaticReference {
// Handle resolver adapted from SW2 clm_e297a135935045c1992f and Library L0582 (measured, proposed).

// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public: unsigned char unknown30[176]; TESForm* pBaseObject;
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};


// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    typedef T Object;
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = rEntry.spPointer.m_pObject;
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


template<class Interface> class BSPointerHandleSmartPointer : public NiPointer<typename Interface::Object> {
public:
    typedef typename Interface::Object Object;
    explicit BSPointerHandleSmartPointer(const BSPointerHandle<Object, BSUntypedPointerHandle<21,5> >& handle) {
        Interface::GetSmartPointer(handle, *this);
    }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > ObjectRefHandle;
class BGSStoryEvent {
public:
    unsigned int uiID,uiIndex;
    unsigned __int64 MemberArray[6];
    ObjectRefHandle QRef(unsigned int) const;
};
template<class A,class B> struct BSTTuple { A first; B second; };
template<class T,class Allocator> class BSTArray : public Allocator,public BSTArrayBase { public: template<class A> unsigned int Add(A aP0); T& operator[](unsigned int index){return static_cast<T*>(data)[index];} };
class Sky {
    unsigned char unknown00[916];
public:
    unsigned int uiFlags;
    unsigned char unknown398[208];
    class SkyStaticRefData {public: BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned char> Data;};
    BSTArray<SkyStaticRefData,BSTArrayHeapAllocator> SkyStaticRefDataA;
    bool UpdateSkyStaticReference(SkyStaticRefData&);
    void AddSkyStaticReference(BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > ahRef);
};
// src: PC_PDB_2019 0x140655d40
void Sky::AddSkyStaticReference(BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > ahRef) {
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer(ahRef,spref);
    if(spref && spref->pBaseObject->cFormType==0x24) {
        const unsigned int index=SkyStaticRefDataA.Add(ahRef);
        const bool previous=(uiFlags>>22)&1;
        uiFlags&=~0x400000u;
        UpdateSkyStaticReference(SkyStaticRefDataA[index]);
        if(previous) uiFlags|=0x400000u; else uiFlags&=~0x400000u;
    }
}
}   // namespace ns_Sky_AddSkyStaticReference

// @f4 0x140658400  shared/sky/Sky.h:216
namespace ns_Sky_GetPreviousRoomLightingTemplate {
// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

class TESObjectCELL;
class TESBoundObject;
class ExtraDataList;
class BGSInventoryList;
struct LOADED_REF_DATA;

// A NiPoint3 aligned to 16 bytes.  src: PC_PDB_2019 NiPoint3A
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
};


// A BSTArray on the heap allocator.  src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator> layout)
template <class T>
struct Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    T& operator[](uint32_t index) { return data[index]; }
};

// An intrusive smart pointer.  src: PC_PDB_2019 BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>
template <class T>
class Unknown_SmartPointer {
public:
    T* operator->() const { return pObj; }
    operator T*() const { return pObj; }

    T* pObj;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases and layout)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    // event sinks and interfaces
    const void* const* activeGraphSinkVtable;
    const void* const* animationGraphSinkVtable;
    const void* const* inventoryListSinkVtable;
    const void* const* animationGraphHolderVtable;
    const void* const* keywordFormBaseVtable;
    const void* const* actorValueOwnerVtable;
    // BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
    BSSpinLock actorValueSourceLock;
    Unknown_Array<void*> actorValueSinks;
    Unknown_Array<void*> actorValuePendingRegisters;
    Unknown_Array<void*> actorValuePendingUnregisters;
    int8_t actorValueNotifying;
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    Unknown_SmartPointer<ExtraDataList> spExtraList;
    uint16_t usRefScale;
    uint8_t eModelState;
    bool bPredestroyed;
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    unsigned int iBits;
};


// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; a null or stale handle gives nothing and a stale one is cleared.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = rEntry.spPointer.m_pObject;
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

class BGSLightingTemplate;
class BSMultiBoundNode;
class NiNode;

// A reference's extra data.  src: PC_PDB_2019 ExtraDataList
class ExtraDataList {
public:
    // src: f4decomp_symbols.json (ExtraDataList::GetRoomLightingTemplate)
    BGSLightingTemplate* GetRoomLightingTemplate() const;
};

// The sky.  src: PC_PDB_2019 Sky (first fields)
class Sky {
public:
    virtual ~Sky();

protected:
    BGSLightingTemplate* GetPreviousRoomLightingTemplate() const;

public:
    NiPointer<BSMultiBoundNode> spRoot;
    NiPointer<NiNode> spMoonsRoot;
    NiPointer<NiNode> spAuroraRoot;
    // BSResource::RHandleType<...> hAurora3d
    void* hAurora3d;
    BGSLightingTemplate* pExtLightingOverride;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hCurrentRoom;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hPreviousRoom;
};

// Returns the lighting template of the room the player was in before, if any.
// src: PC_PDB_2019 0x140658400
BGSLightingTemplate* Sky::GetPreviousRoomLightingTemplate() const
{
    NiPointer<TESObjectREFR> spPreviousRoom;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hPreviousRoom, spPreviousRoom);
    if (spPreviousRoom) {
        return spPreviousRoom->spExtraList->GetRoomLightingTemplate();
    }
    return nullptr;
}
}   // namespace ns_Sky_GetPreviousRoomLightingTemplate

// @f4 0x1429da760  shared/sky/Sky.cpp:138
namespace ns_init_bFogEnabled {
// src: PC_PDB_2019 0x1429da760: bFogEnabled. One definition, two functions: its dynamic initializer 0x1429da760 and its atexit
// destructor 0x142b70bd0.
SettingT<INISettingCollection> bFogEnabled("bFogEnabled:Weather", true);
}   // namespace ns_init_bFogEnabled

// @f4 0x1429da7c0  shared/sky/Sky.cpp:137
namespace ns_init_bPrecipitation {
// src: PC_PDB_2019 0x1429da7c0: bPrecipitation. One definition, two functions: its dynamic initializer 0x1429da7c0 and its atexit
// destructor 0x142b70c10.
SettingT<INISettingCollection> bPrecipitation("bPrecipitation:Weather", true);
}   // namespace ns_init_bPrecipitation

// @f4 0x1429da880  shared/sky/Sky.cpp:132
namespace ns_init_fAuroraFadeIn {
// src: PC_PDB_2019 0x1429da880: fAuroraFadeIn. One definition, two functions: its dynamic initializer 0x1429da880 and its atexit
// destructor 0x142b70c90.
SettingT<GameSettingCollection> fAuroraFadeIn("fAutoraFadeIn", 20.0f);
}   // namespace ns_init_fAuroraFadeIn

// @f4 0x1429da8f0  shared/sky/Sky.cpp:131
// src: PC_PDB_2019 0x1429da8f0: fAuroraFadeInStart. One definition, two functions: its dynamic initializer 0x1429da8f0 and its atexit
// destructor 0x142b70cd0.
SettingT<GameSettingCollection> fAuroraFadeInStart("fAuroraFadeInStart", 19.5f);

// @f4 0x1429da960  shared/sky/Sky.cpp:134
namespace ns_init_fAuroraFadeOut {
// src: PC_PDB_2019 0x1429da960: fAuroraFadeOut. One definition, two functions: its dynamic initializer 0x1429da960 and its atexit
// destructor 0x142b70d10.
SettingT<GameSettingCollection> fAuroraFadeOut("fAutoraFadeOut", 5.5f);
}   // namespace ns_init_fAuroraFadeOut

// @f4 0x1429daa80  shared/sky/Sky.cpp:128
namespace ns_init_fLightingTransitionDuration {
// src: PC_PDB_2019 0x1429daa80: fLightingTransitionDuration. One definition, two functions: its dynamic initializer 0x1429daa80 and its atexit
// destructor 0x142b70d90.
SettingT<GameSettingCollection> fLightingTransitionDuration("fRoomLightingTransitionDuration", 3.0f);
}   // namespace ns_init_fLightingTransitionDuration

// @f4 0x1429daaf0  shared/sky/Sky.cpp:95
namespace ns_init_fMasserAngleFadeEnd {
// src: PC_PDB_2019 0x1429daaf0: fMasserAngleFadeEnd. One definition, two functions: its dynamic initializer 0x1429daaf0 and its atexit
// destructor 0x142b70dd0.
SettingT<GameSettingCollection> fMasserAngleFadeEnd("fMasserAngleFadeEnd", 10.0f);
}   // namespace ns_init_fMasserAngleFadeEnd

// @f4 0x1429dabd0  shared/sky/Sky.cpp:96
// src: PC_PDB_2019 0x1429dabd0: fMasserAngleShadowEarlyFade. One definition, two functions: its dynamic initializer 0x1429dabd0 and its atexit
// destructor 0x142b70e50.
SettingT<GameSettingCollection> fMasserAngleShadowEarlyFade("fMasserAngleShadowEarlyFade", 0.5f);

// @f4 0x1429dac40  shared/sky/Sky.cpp:97
namespace ns_init_fMasserSpeed {
// src: PC_PDB_2019 0x1429dac40: fMasserSpeed. One definition, two functions: its dynamic initializer 0x1429dac40 and its atexit
// destructor 0x142b70e90.
SettingT<GameSettingCollection> fMasserSpeed("fMasserSpeed", 0.25f);
}   // namespace ns_init_fMasserSpeed

// @f4 0x1429dacb0  shared/sky/Sky.cpp:98
namespace ns_init_fMasserZOffset {
// src: PC_PDB_2019 0x1429dacb0: fMasserZOffset. One definition, two functions: its dynamic initializer 0x1429dacb0 and its atexit
// destructor 0x142b70ed0.
SettingT<GameSettingCollection> fMasserZOffset("fMasserZOffset", 35.0f);
}   // namespace ns_init_fMasserZOffset

// @f4 0x1429dad40  shared/sky/Sky.cpp:119
namespace ns_init_fSecondsBetweenWindowUpdate {
// src: PC_PDB_2019 0x1429dad40: fSecondsBetweenWindowUpdate. One definition, two functions: its dynamic initializer 0x1429dad40 and its atexit
// destructor 0x142b70f10.
SettingT<GameSettingCollection> fSecondsBetweenWindowUpdate("fSecondsBetweenWindowUpdate", 10.0f);
}   // namespace ns_init_fSecondsBetweenWindowUpdate

// @f4 0x1429dadb0  shared/sky/Sky.cpp:102
// src: PC_PDB_2019 0x1429dadb0: fSecundaAngleFadeEnd. One definition, two functions: its dynamic initializer 0x1429dadb0 and its atexit
// destructor 0x142b70f50.
SettingT<GameSettingCollection> fSecundaAngleFadeEnd("fSecundaAngleFadeEnd", 10.0f);

// @f4 0x1429dae20  shared/sky/Sky.cpp:101
namespace ns_init_fSecundaAngleFadeStart {
// src: PC_PDB_2019 0x1429dae20: fSecundaAngleFadeStart. One definition, two functions: its dynamic initializer 0x1429dae20 and its atexit
// destructor 0x142b70f90.
SettingT<GameSettingCollection> fSecundaAngleFadeStart("fSecundaAngleFadeStart", 5.0f);
}   // namespace ns_init_fSecundaAngleFadeStart

// @f4 0x1429dae90  shared/sky/Sky.cpp:103
namespace ns_init_fSecundaAngleShadowEarlyFade {
// src: PC_PDB_2019 0x1429dae90: fSecundaAngleShadowEarlyFade. One definition, two functions: its dynamic initializer 0x1429dae90 and its atexit
// destructor 0x142b70fd0.
SettingT<GameSettingCollection> fSecundaAngleShadowEarlyFade("fSecundaAngleShadowEarlyFade", 0.5f);
}   // namespace ns_init_fSecundaAngleShadowEarlyFade

// @f4 0x1429daf00  shared/sky/Sky.cpp:104
namespace ns_init_fSecundaSpeed {
// src: PC_PDB_2019 0x1429daf00: fSecundaSpeed. One definition, two functions: its dynamic initializer 0x1429daf00 and its atexit
// destructor 0x142b71010.
SettingT<GameSettingCollection> fSecundaSpeed("fSecundaSpeed", 0.3f);
}   // namespace ns_init_fSecundaSpeed

// @f4 0x1429dafe0  shared/sky/Sky.cpp:140
// src: PC_PDB_2019 0x1429dafe0: fSkyStaticFadeLength. One definition, two functions: its dynamic initializer 0x1429dafe0 and its atexit
// destructor 0x142b71090.
SettingT<INISettingCollection> fSkyStaticFadeLength("fSkyStaticFadeLength:Weather", 1000.0f);

// @f4 0x1429db100  shared/sky/Sky.cpp:122
namespace ns_init_fUnderwaterFullDepth {
// src: PC_PDB_2019 0x1429db100: fUnderwaterFullDepth. One definition, two functions: its dynamic initializer 0x1429db100 and its atexit
// destructor 0x142b71110.
SettingT<GameSettingCollection> fUnderwaterFullDepth("fUnderwaterFullDepth", 1000.0f);
}   // namespace ns_init_fUnderwaterFullDepth

// @f4 0x1429db170  shared/sky/Sky.cpp:2526
namespace ns_init_fWeatherDurationMax {
// src: PC_PDB_2019 0x1429db170: fWeatherDurationMax. One definition, two functions: its dynamic initializer 0x1429db170 and its atexit
// destructor 0x142b71150.
SettingT<GameSettingCollection> fWeatherDurationMax("fWeatherDurationMax", 23.0f);
}   // namespace ns_init_fWeatherDurationMax

// @f4 0x1429db1e0  shared/sky/Sky.cpp:2525
namespace ns_init_fWeatherDurationMin {
// src: PC_PDB_2019 0x1429db1e0: fWeatherDurationMin. One definition, two functions: its dynamic initializer 0x1429db1e0 and its atexit
// destructor 0x142b71190.
SettingT<GameSettingCollection> fWeatherDurationMin("fWeatherDurationMin", 1.0f);
}   // namespace ns_init_fWeatherDurationMin

// @f4 0x1429db250  shared/sky/Sky.cpp:116
// src: PC_PDB_2019 0x1429db250: fWeatherFlashAmbient. One definition, two functions: its dynamic initializer 0x1429db250 and its atexit
// destructor 0x142b711d0.
SettingT<GameSettingCollection> fWeatherFlashAmbient("fWeatherFlashAmbient", 0.3f);

// @f4 0x1429db2c0  shared/sky/Sky.cpp:115
namespace ns_init_fWeatherFlashDirectional {
// src: PC_PDB_2019 0x1429db2c0: fWeatherFlashDirectional. One definition, two functions: its dynamic initializer 0x1429db2c0 and its atexit
// destructor 0x142b71210.
SettingT<GameSettingCollection> fWeatherFlashDirectional("fWeatherFlashDirectional", 1.0f);
}   // namespace ns_init_fWeatherFlashDirectional

// @f4 0x1429db330  shared/sky/Sky.cpp:114
namespace ns_init_fWeatherFlashDuration {
// src: PC_PDB_2019 0x1429db330: fWeatherFlashDuration. One definition, two functions: its dynamic initializer 0x1429db330 and its atexit
// destructor 0x142b71250.
SettingT<GameSettingCollection> fWeatherFlashDuration("fWeatherFlashDuration", 0.25f);
}   // namespace ns_init_fWeatherFlashDuration

// @f4 0x1429db3a0  shared/sky/Sky.cpp:111
namespace ns_init_fWeatherTransAccel {
// src: PC_PDB_2019 0x1429db3a0: fWeatherTransAccel. One definition, two functions: its dynamic initializer 0x1429db3a0 and its atexit
// destructor 0x142b71290.
SettingT<GameSettingCollection> fWeatherTransAccel("fWeatherTransAccel", 4.0f);
}   // namespace ns_init_fWeatherTransAccel

// @f4 0x1429db410  shared/sky/Sky.cpp:109
// src: PC_PDB_2019 0x1429db410: fWeatherTransMax. One definition, two functions: its dynamic initializer 0x1429db410 and its atexit
// destructor 0x142b712d0.
SettingT<GameSettingCollection> fWeatherTransMax("fWeatherTransMax", 1.0f);

// @f4 0x1429db480  shared/sky/Sky.cpp:110
namespace ns_init_fWeatherTransMin {
// src: PC_PDB_2019 0x1429db480: fWeatherTransMin. One definition, two functions: its dynamic initializer 0x1429db480 and its atexit
// destructor 0x142b71310.
SettingT<GameSettingCollection> fWeatherTransMin("fWeatherTransMin", 0.01f);
}   // namespace ns_init_fWeatherTransMin

// @f4 0x1429db4f0  shared/sky/Sky.cpp:154
namespace ns_init_fWindHighestFrequency {
// src: PC_PDB_2019 0x1429db4f0: fWindHighestFrequency. One definition, two functions: its dynamic initializer 0x1429db4f0 and its atexit
// destructor 0x142b71350.
SettingT<INISettingCollection> fWindHighestFrequency("fWindHighestFrequency:Weather", 4.0f);
}   // namespace ns_init_fWindHighestFrequency

// @f4 0x1429db560  shared/sky/Sky.cpp:157
namespace ns_init_fWindInteriorCellSpeed {
// src: PC_PDB_2019 0x1429db560: fWindInteriorCellSpeed. One definition, two functions: its dynamic initializer 0x1429db560 and its atexit
// destructor 0x142b71390.
SettingT<INISettingCollection> fWindInteriorCellSpeed("fWindInteriorCellSpeed:Weather", 0.1f);
}   // namespace ns_init_fWindInteriorCellSpeed

// @f4 0x1429db5d0  shared/sky/Sky.cpp:158
// src: PC_PDB_2019 0x1429db5d0: fWindInteriorCellTurbulence. One definition, two functions: its dynamic initializer 0x1429db5d0 and its atexit
// destructor 0x142b713d0.
SettingT<INISettingCollection> fWindInteriorCellTurbulence("fWindInteriorCellTurbulence:Weather", 0.1f);

// @f4 0x1429db640  shared/sky/Sky.cpp:153
namespace ns_init_fWindLowestFrequency {
// src: PC_PDB_2019 0x1429db640: fWindLowestFrequency. One definition, two functions: its dynamic initializer 0x1429db640 and its atexit
// destructor 0x142b71410.
SettingT<INISettingCollection> fWindLowestFrequency("fWindLowestFrequency:Weather", 0.5f);
}   // namespace ns_init_fWindLowestFrequency

// @f4 0x1429db6b0  shared/sky/Sky.cpp:155
namespace ns_init_fWindSpeedHighestHighMultiplier {
// src: PC_PDB_2019 0x1429db6b0: fWindSpeedHighestHighMultiplier. One definition, two functions: its dynamic initializer 0x1429db6b0 and its atexit
// destructor 0x142b71450.
SettingT<INISettingCollection> fWindSpeedHighestHighMultiplier("fWindSpeedHighestHighMultiplier:Weather", 1.5f);
}   // namespace ns_init_fWindSpeedHighestHighMultiplier

// @f4 0x1429db720  shared/sky/Sky.cpp:156
namespace ns_init_fWindSpeedLowestLowMultiplier {
// src: PC_PDB_2019 0x1429db720: fWindSpeedLowestLowMultiplier. One definition, two functions: its dynamic initializer 0x1429db720 and its atexit
// destructor 0x142b71490.
SettingT<INISettingCollection> fWindSpeedLowestLowMultiplier("fWindSpeedLowestLowMultiplier:Weather", 0.0f);
}   // namespace ns_init_fWindSpeedLowestLowMultiplier

// @f4 0x1429db790  shared/sky/Sky.cpp:99
// src: PC_PDB_2019 0x1429db790: iMasserSize. One definition, two functions: its dynamic initializer 0x1429db790 and its atexit
// destructor 0x142b714d0.
SettingT<GameSettingCollection> iMasserSize("iMasserSize", 94);

// @f4 0x1429db7f0  shared/sky/Sky.cpp:106
namespace ns_init_iSecundaSize {
// src: PC_PDB_2019 0x1429db7f0: iSecundaSize. One definition, two functions: its dynamic initializer 0x1429db7f0 and its atexit
// destructor 0x142b71510.
SettingT<GameSettingCollection> iSecundaSize("iSecundaSize", 40);
}   // namespace ns_init_iSecundaSize

// @f4 0x142b70bd0
namespace ns_atexit_bFogEnabled {
// src: PC_PDB_2019 0x1429da760: bFogEnabled. One definition, two functions: its dynamic initializer 0x1429da760 and its atexit
// destructor 0x142b70bd0.
SettingT<INISettingCollection> bFogEnabled("bFogEnabled:Weather", true);
}   // namespace ns_atexit_bFogEnabled

// @f4 0x142b70c10
namespace ns_atexit_bPrecipitation {
// src: PC_PDB_2019 0x1429da7c0: bPrecipitation. One definition, two functions: its dynamic initializer 0x1429da7c0 and its atexit
// destructor 0x142b70c10.
SettingT<INISettingCollection> bPrecipitation("bPrecipitation:Weather", true);
}   // namespace ns_atexit_bPrecipitation

// @f4 0x142b70c90
// src: PC_PDB_2019 0x1429da880: fAuroraFadeIn. One definition, two functions: its dynamic initializer 0x1429da880 and its atexit
// destructor 0x142b70c90.
SettingT<GameSettingCollection> fAuroraFadeIn("fAutoraFadeIn", 20.0f);

// @f4 0x142b70cd0
namespace ns_atexit_fAuroraFadeInStart {
// src: PC_PDB_2019 0x1429da8f0: fAuroraFadeInStart. One definition, two functions: its dynamic initializer 0x1429da8f0 and its atexit
// destructor 0x142b70cd0.
SettingT<GameSettingCollection> fAuroraFadeInStart("fAuroraFadeInStart", 19.5f);
}   // namespace ns_atexit_fAuroraFadeInStart

// @f4 0x142b70d10
namespace ns_atexit_fAuroraFadeOut {
// src: PC_PDB_2019 0x1429da960: fAuroraFadeOut. One definition, two functions: its dynamic initializer 0x1429da960 and its atexit
// destructor 0x142b70d10.
SettingT<GameSettingCollection> fAuroraFadeOut("fAutoraFadeOut", 5.5f);
}   // namespace ns_atexit_fAuroraFadeOut

// @f4 0x142b70d50
// src: PC_PDB_2019 0x1429da9d0: fAuroraFadeOutStart. One definition, two functions: its dynamic initializer 0x1429da9d0 and its atexit
// destructor 0x142b70d50.
SettingT<GameSettingCollection> fAuroraFadeOutStart("fAuroraFadeOutStart", 5.0f);

// @f4 0x142b70d90
// src: PC_PDB_2019 0x1429daa80: fLightingTransitionDuration. One definition, two functions: its dynamic initializer 0x1429daa80 and its atexit
// destructor 0x142b70d90.
SettingT<GameSettingCollection> fLightingTransitionDuration("fRoomLightingTransitionDuration", 3.0f);

// @f4 0x142b70dd0
namespace ns_atexit_fMasserAngleFadeEnd {
// src: PC_PDB_2019 0x1429daaf0: fMasserAngleFadeEnd. One definition, two functions: its dynamic initializer 0x1429daaf0 and its atexit
// destructor 0x142b70dd0.
SettingT<GameSettingCollection> fMasserAngleFadeEnd("fMasserAngleFadeEnd", 10.0f);
}   // namespace ns_atexit_fMasserAngleFadeEnd

// @f4 0x142b70e10
// src: PC_PDB_2019 0x1429dab60: fMasserAngleFadeStart. One definition, two functions: its dynamic initializer 0x1429dab60 and its atexit
// destructor 0x142b70e10.
SettingT<GameSettingCollection> fMasserAngleFadeStart("fMasserAngleFadeStart", 5.0f);

// @f4 0x142b70e50
namespace ns_atexit_fMasserAngleShadowEarlyFade {
// src: PC_PDB_2019 0x1429dabd0: fMasserAngleShadowEarlyFade. One definition, two functions: its dynamic initializer 0x1429dabd0 and its atexit
// destructor 0x142b70e50.
SettingT<GameSettingCollection> fMasserAngleShadowEarlyFade("fMasserAngleShadowEarlyFade", 0.5f);
}   // namespace ns_atexit_fMasserAngleShadowEarlyFade

// @f4 0x142b70e90
// src: PC_PDB_2019 0x1429dac40: fMasserSpeed. One definition, two functions: its dynamic initializer 0x1429dac40 and its atexit
// destructor 0x142b70e90.
SettingT<GameSettingCollection> fMasserSpeed("fMasserSpeed", 0.25f);

// @f4 0x142b70ed0
namespace ns_atexit_fMasserZOffset {
// src: PC_PDB_2019 0x1429dacb0: fMasserZOffset. One definition, two functions: its dynamic initializer 0x1429dacb0 and its atexit
// destructor 0x142b70ed0.
SettingT<GameSettingCollection> fMasserZOffset("fMasserZOffset", 35.0f);
}   // namespace ns_atexit_fMasserZOffset

// @f4 0x142b70f10
namespace ns_atexit_fSecondsBetweenWindowUpdate {
// src: PC_PDB_2019 0x1429dad40: fSecondsBetweenWindowUpdate. One definition, two functions: its dynamic initializer 0x1429dad40 and its atexit
// destructor 0x142b70f10.
SettingT<GameSettingCollection> fSecondsBetweenWindowUpdate("fSecondsBetweenWindowUpdate", 10.0f);
}   // namespace ns_atexit_fSecondsBetweenWindowUpdate

// @f4 0x142b70f50
namespace ns_atexit_fSecundaAngleFadeEnd {
// src: PC_PDB_2019 0x1429dadb0: fSecundaAngleFadeEnd. One definition, two functions: its dynamic initializer 0x1429dadb0 and its atexit
// destructor 0x142b70f50.
SettingT<GameSettingCollection> fSecundaAngleFadeEnd("fSecundaAngleFadeEnd", 10.0f);
}   // namespace ns_atexit_fSecundaAngleFadeEnd

// @f4 0x142b70f90
// src: PC_PDB_2019 0x1429dae20: fSecundaAngleFadeStart. One definition, two functions: its dynamic initializer 0x1429dae20 and its atexit
// destructor 0x142b70f90.
SettingT<GameSettingCollection> fSecundaAngleFadeStart("fSecundaAngleFadeStart", 5.0f);

// @f4 0x142b70fd0
namespace ns_atexit_fSecundaAngleShadowEarlyFade {
// src: PC_PDB_2019 0x1429dae90: fSecundaAngleShadowEarlyFade. One definition, two functions: its dynamic initializer 0x1429dae90 and its atexit
// destructor 0x142b70fd0.
SettingT<GameSettingCollection> fSecundaAngleShadowEarlyFade("fSecundaAngleShadowEarlyFade", 0.5f);
}   // namespace ns_atexit_fSecundaAngleShadowEarlyFade

// @f4 0x142b71010
namespace ns_atexit_fSecundaSpeed {
// src: PC_PDB_2019 0x1429daf00: fSecundaSpeed. One definition, two functions: its dynamic initializer 0x1429daf00 and its atexit
// destructor 0x142b71010.
SettingT<GameSettingCollection> fSecundaSpeed("fSecundaSpeed", 0.3f);
}   // namespace ns_atexit_fSecundaSpeed

// @f4 0x142b71090
namespace ns_atexit_fSkyStaticFadeLength {
// src: PC_PDB_2019 0x1429dafe0: fSkyStaticFadeLength. One definition, two functions: its dynamic initializer 0x1429dafe0 and its atexit
// destructor 0x142b71090.
SettingT<INISettingCollection> fSkyStaticFadeLength("fSkyStaticFadeLength:Weather", 1000.0f);
}   // namespace ns_atexit_fSkyStaticFadeLength

// @f4 0x142b71110
// src: PC_PDB_2019 0x1429db100: fUnderwaterFullDepth. One definition, two functions: its dynamic initializer 0x1429db100 and its atexit
// destructor 0x142b71110.
SettingT<GameSettingCollection> fUnderwaterFullDepth("fUnderwaterFullDepth", 1000.0f);

// @f4 0x142b71150
namespace ns_atexit_fWeatherDurationMax {
// src: PC_PDB_2019 0x1429db170: fWeatherDurationMax. One definition, two functions: its dynamic initializer 0x1429db170 and its atexit
// destructor 0x142b71150.
SettingT<GameSettingCollection> fWeatherDurationMax("fWeatherDurationMax", 23.0f);
}   // namespace ns_atexit_fWeatherDurationMax

// @f4 0x142b71190
namespace ns_atexit_fWeatherDurationMin {
// src: PC_PDB_2019 0x1429db1e0: fWeatherDurationMin. One definition, two functions: its dynamic initializer 0x1429db1e0 and its atexit
// destructor 0x142b71190.
SettingT<GameSettingCollection> fWeatherDurationMin("fWeatherDurationMin", 1.0f);
}   // namespace ns_atexit_fWeatherDurationMin

// @f4 0x142b711d0
namespace ns_atexit_fWeatherFlashAmbient {
// src: PC_PDB_2019 0x1429db250: fWeatherFlashAmbient. One definition, two functions: its dynamic initializer 0x1429db250 and its atexit
// destructor 0x142b711d0.
SettingT<GameSettingCollection> fWeatherFlashAmbient("fWeatherFlashAmbient", 0.3f);
}   // namespace ns_atexit_fWeatherFlashAmbient

// @f4 0x142b71210
// src: PC_PDB_2019 0x1429db2c0: fWeatherFlashDirectional. One definition, two functions: its dynamic initializer 0x1429db2c0 and its atexit
// destructor 0x142b71210.
SettingT<GameSettingCollection> fWeatherFlashDirectional("fWeatherFlashDirectional", 1.0f);

// @f4 0x142b71250
namespace ns_atexit_fWeatherFlashDuration {
// src: PC_PDB_2019 0x1429db330: fWeatherFlashDuration. One definition, two functions: its dynamic initializer 0x1429db330 and its atexit
// destructor 0x142b71250.
SettingT<GameSettingCollection> fWeatherFlashDuration("fWeatherFlashDuration", 0.25f);
}   // namespace ns_atexit_fWeatherFlashDuration

// @f4 0x142b71290
namespace ns_atexit_fWeatherTransAccel {
// src: PC_PDB_2019 0x1429db3a0: fWeatherTransAccel. One definition, two functions: its dynamic initializer 0x1429db3a0 and its atexit
// destructor 0x142b71290.
SettingT<GameSettingCollection> fWeatherTransAccel("fWeatherTransAccel", 4.0f);
}   // namespace ns_atexit_fWeatherTransAccel

// @f4 0x142b712d0
namespace ns_atexit_fWeatherTransMax {
// src: PC_PDB_2019 0x1429db410: fWeatherTransMax. One definition, two functions: its dynamic initializer 0x1429db410 and its atexit
// destructor 0x142b712d0.
SettingT<GameSettingCollection> fWeatherTransMax("fWeatherTransMax", 1.0f);
}   // namespace ns_atexit_fWeatherTransMax

// @f4 0x142b71310
// src: PC_PDB_2019 0x1429db480: fWeatherTransMin. One definition, two functions: its dynamic initializer 0x1429db480 and its atexit
// destructor 0x142b71310.
SettingT<GameSettingCollection> fWeatherTransMin("fWeatherTransMin", 0.01f);

// @f4 0x142b71350
namespace ns_atexit_fWindHighestFrequency {
// src: PC_PDB_2019 0x1429db4f0: fWindHighestFrequency. One definition, two functions: its dynamic initializer 0x1429db4f0 and its atexit
// destructor 0x142b71350.
SettingT<INISettingCollection> fWindHighestFrequency("fWindHighestFrequency:Weather", 4.0f);
}   // namespace ns_atexit_fWindHighestFrequency

// @f4 0x142b71390
namespace ns_atexit_fWindInteriorCellSpeed {
// src: PC_PDB_2019 0x1429db560: fWindInteriorCellSpeed. One definition, two functions: its dynamic initializer 0x1429db560 and its atexit
// destructor 0x142b71390.
SettingT<INISettingCollection> fWindInteriorCellSpeed("fWindInteriorCellSpeed:Weather", 0.1f);
}   // namespace ns_atexit_fWindInteriorCellSpeed

// @f4 0x142b713d0
namespace ns_atexit_fWindInteriorCellTurbulence {
// src: PC_PDB_2019 0x1429db5d0: fWindInteriorCellTurbulence. One definition, two functions: its dynamic initializer 0x1429db5d0 and its atexit
// destructor 0x142b713d0.
SettingT<INISettingCollection> fWindInteriorCellTurbulence("fWindInteriorCellTurbulence:Weather", 0.1f);
}   // namespace ns_atexit_fWindInteriorCellTurbulence

// @f4 0x142b71410
// src: PC_PDB_2019 0x1429db640: fWindLowestFrequency. One definition, two functions: its dynamic initializer 0x1429db640 and its atexit
// destructor 0x142b71410.
SettingT<INISettingCollection> fWindLowestFrequency("fWindLowestFrequency:Weather", 0.5f);

// @f4 0x142b71450
namespace ns_atexit_fWindSpeedHighestHighMultiplier {
// src: PC_PDB_2019 0x1429db6b0: fWindSpeedHighestHighMultiplier. One definition, two functions: its dynamic initializer 0x1429db6b0 and its atexit
// destructor 0x142b71450.
SettingT<INISettingCollection> fWindSpeedHighestHighMultiplier("fWindSpeedHighestHighMultiplier:Weather", 1.5f);
}   // namespace ns_atexit_fWindSpeedHighestHighMultiplier

// @f4 0x142b71490
namespace ns_atexit_fWindSpeedLowestLowMultiplier {
// src: PC_PDB_2019 0x1429db720: fWindSpeedLowestLowMultiplier. One definition, two functions: its dynamic initializer 0x1429db720 and its atexit
// destructor 0x142b71490.
SettingT<INISettingCollection> fWindSpeedLowestLowMultiplier("fWindSpeedLowestLowMultiplier:Weather", 0.0f);
}   // namespace ns_atexit_fWindSpeedLowestLowMultiplier

// @f4 0x142b714d0
namespace ns_atexit_iMasserSize {
// src: PC_PDB_2019 0x1429db790: iMasserSize. One definition, two functions: its dynamic initializer 0x1429db790 and its atexit
// destructor 0x142b714d0.
SettingT<GameSettingCollection> iMasserSize("iMasserSize", 94);
}   // namespace ns_atexit_iMasserSize

// @f4 0x142b71510
// src: PC_PDB_2019 0x1429db7f0: iSecundaSize. One definition, two functions: its dynamic initializer 0x1429db7f0 and its atexit
// destructor 0x142b71510.
SettingT<GameSettingCollection> iSecundaSize("iSecundaSize", 40);
