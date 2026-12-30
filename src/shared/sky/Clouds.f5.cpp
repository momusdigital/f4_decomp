// Functions of shared/sky/Clouds in the original source (src: PDB 1.10.155).
#define NIPOINT2_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint2.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "Setting.h"
#include "shared/NiColor.h"
#include "types/NiRTTI.h"
#include "types/NiNode.h"

// @f4 0x140645e20  shared/sky/Clouds.cpp:103
#pragma push_macro("NIPOINT2_SPECIAL_MEMBERS")
#define NIPOINT2_SPECIAL_MEMBERS

class NiTexture;
class BSGeometry;
class TESWeather;
class Sky;

class NiColorA
{
public:
    NiColorA() {}
    NiColorA(float afR, float afG, float afB, float afA) : r(afR), g(afG), b(afB), a(afA) {}
    float r;
    float g;
    float b;
    float a;
};


class NiTexture : public NiRefObject
{
};

class DynamicMemoryManagementPol
{
public:
    char* Allocate(unsigned __int64 auiSize)
    {
        return static_cast<char*>(MemoryManager::Instance().Allocate(auiSize, 0, false));
    }

    void Deallocate(char* apMemory)
    {
        MemoryManager::Instance().Deallocate(apMemory, false);
    }
};

template <typename T, int N, typename Alloc>
class BSStringT : public Alloc
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}

    ~BSStringT()
    {
        if (pString)
        {
            this->Deallocate(pString);
            pString = 0;
        }
    }

    bool Set(const T* apString, unsigned __int64 auiLength)
    {
        unsigned __int64 uiSrcLen = 0;
        if (apString)
        {
            while (apString[uiSrcLen])
                ++uiSrcLen;
        }
        unsigned __int64 uiNewMax = auiLength ? auiLength + 1 : uiSrcLen + 1;
        if (uiNewMax > sMaxLen)
        {
            T* pNew = this->Allocate(uiNewMax);
            if (!pNew)
                return false;
            if (pString)
                this->Deallocate(pString);
            pString = pNew;
            sMaxLen = uiNewMax > 0xffff ? 0xffff : static_cast<unsigned short>(uiNewMax);
        }
        if (uiNewMax <= uiSrcLen)
            uiSrcLen = uiNewMax - 1;
        if (pString)
        {
            if (apString)
            {
                for (unsigned __int64 i = 0; i < uiSrcLen; ++i)
                    pString[i] = apString[i];
                pString[uiSrcLen] = 0;
                sLen = uiSrcLen > 0xffff ? 0xffff : static_cast<unsigned short>(uiSrcLen);
            }
            else if (uiNewMax)
            {
                pString[0] = 0;
                sLen = 0;
            }
        }
        return true;
    }

    BSStringT& operator+=(const T* apString)
    {
        if (!apString)
            return *this;
        unsigned __int64 uiAddLen = 0;
        while (apString[uiAddLen])
            ++uiAddLen;
        unsigned __int64 uiCurLen = sLen;
        if (sLen == 0xffff && pString)
        {
            uiCurLen = 0;
            while (pString[uiCurLen])
                ++uiCurLen;
        }
        unsigned __int64 uiTotal = uiCurLen + uiAddLen;
        if (uiTotal >= sMaxLen)
        {
            unsigned __int64 uiNewMax = uiTotal + 1;
            T* pNew = this->Allocate(uiNewMax);
            if (!pNew)
                return *this;
            for (unsigned __int64 i = 0; i < uiCurLen; ++i)
                pNew[i] = pString[i];
            if (pString)
                this->Deallocate(pString);
            pString = pNew;
            sMaxLen = uiNewMax > 0xffff ? 0xffff : static_cast<unsigned short>(uiNewMax);
        }
        if (pString)
        {
            for (unsigned __int64 i = 0; i < uiAddLen; ++i)
                pString[uiCurLen + i] = apString[i];
            pString[uiTotal] = 0;
            sLen = uiTotal > 0xffff ? 0xffff : static_cast<unsigned short>(uiTotal);
        }
        return *this;
    }

    const T* QString() const { return pString ? pString : ""; }

    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

namespace BSResource
{
    enum ErrorCode
    {
        kNone = 0
    };

    struct EntryBase
    {
    };

    template <typename T>
    class EntryDB;

    template <typename Traits, typename DB>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    template <typename T, typename CArgs>
    class Entry : public EntryBase
    {
    };

    template <typename EntryType, typename DBType>
    class RHandleType
    {
    public:
        EntryType* pEntry;
    };

    template <typename EntryType>
    class EntryQueue
    {
    public:
        void Push(EntryType* apEntry);

        void* pHead;
        void* pTail;
        void* pExtra;
    };

    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };
}

namespace BSTextureDB
{
    struct DBTraits
    {
    };
}

typedef BSResource::Entry<
    NiPointer<NiTexture>,
    BSResource::EntryDBTraits<
        BSTextureDB::DBTraits,
        BSResource::EntryDB<BSTextureDB::DBTraits>
    >::CArgs
> TextureEntry;

typedef BSResource::RHandleType<
    TextureEntry,
    BSResource::EntryDB<BSTextureDB::DBTraits>
> TextureHandle;

typedef BSResource::EntryQueue<TextureEntry> TextureEntryQueue;

namespace BSTextureDB
{
    BSResource::ErrorCode Request(
        const char* apFilename,
        TextureHandle& arHandle,
        bool abAsync,
        bool abUnknown2,
        unsigned int auiUnknown1,
        unsigned int auiUnknown2,
        bool abUnknown3,
        bool abUnknown4,
        bool abUnknown5);
    void GetTextureFromHandle(NiPointer<NiTexture>& arTexture, TextureHandle& arHandle);
}

struct TextureEntryDB
{
    unsigned char unk000[0x22700];
    TextureEntryQueue queues[64];
    unsigned int uiQueueIndex;

    void QueueForRelease(TextureEntry* apEntry, bool abDelay)
    {
        unsigned int uiIndex = uiQueueIndex;
        if (abDelay)
            uiIndex += 63;
        queues[uiIndex & 63].Push(apEntry);
    }
};

extern SettingT<GameSettingCollection> fWeatherCloudSpeedMax;
extern NiRTTI BSSkyShaderProperty_ms_RTTI;
extern NiPoint2 BSSkyShader_pCloudTexCoordOffset[32];
extern NiTexture* BSGraphics_gState_pDefaultTextureBlack_m_pObject;
extern TextureEntryDB* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

class BSSkyShaderProperty : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;

    void SetBlendColor(const NiColorA& arColor) { kBlendColor = arColor; }
    void SetBaseTexture(NiTexture* apTexture) { spBaseTexture = apTexture; }
    void SetBlendTexture(NiTexture* apTexture) { spBlendTexture = apTexture; }

    unsigned char unk010[0x1C];
    int iLastRenderPassState;
    unsigned char unk030[0x40];
    NiColorA kBlendColor;
    NiPointer<NiTexture> spBaseTexture;
    NiPointer<NiTexture> spBlendTexture;
    unsigned char unk090[0x10];
    float fBlendValue;
};

class BSGeometry : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual void vfunc03();
    virtual void vfunc04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled(bool abCulled);

    unsigned char unk010[0x128];
    BSSkyShaderProperty* pShaderProperty;
};

class TESTexture1024
{
public:
    virtual ~TESTexture1024();
    virtual void GetFormComponentType();
    virtual const NiRTTI* GetRTTI() const;
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vfunc05();
    virtual void vfunc06();
    virtual void GetMaxAllowedSize();
    virtual void GetAsNormalFile();
    virtual const char* GetSearchPath();

    BSFixedString TextureName;
};

class TESWeather
{
public:
    unsigned char unk000[0x28];
    TESTexture1024 cloudTexture[32];
    unsigned char ucCloudLayerSpeedY[32];
    unsigned char ucCloudLayerSpeedX[32];
    unsigned char unk268[0x800];
    unsigned int uiCloudLayerDisabledBits;
    unsigned char unkA6C[0x384];
    unsigned int uiNumCloudLayers;

    NiPoint2 GetCloudLayerSpeed(unsigned int auiLayer) const
    {
        float fMin = -fWeatherCloudSpeedMax.Float();
        unsigned char ucSpeedY = 0x33;
        unsigned char ucSpeedX = 0x33;
        if (uiNumCloudLayers)
        {
            unsigned int uiIdx = auiLayer >= uiNumCloudLayers ? 0 : auiLayer;
            ucSpeedY = ucCloudLayerSpeedY[uiIdx];
            ucSpeedX = ucCloudLayerSpeedX[uiIdx];
        }
        return NiPoint2(
            (float)ucSpeedX / 254.0f * (fWeatherCloudSpeedMax.Float() - fMin) + fMin,
            (float)ucSpeedY / 254.0f * (fWeatherCloudSpeedMax.Float() - fMin) + fMin
        );
    }
};

class Sky
{
public:
    enum SKY_MODE
    {
        SM_NONE = 0,
        SM_INTERIOR = 1,
        SM_SKYDOME_ONLY = 2,
        SM_FULL = 3
    };

    unsigned char unk000[0x48];
    TESWeather* pCurrentWeather;
    TESWeather* pLastWeather;
    unsigned char unk058[0x308];
    float fCurrentWeatherPct;
    unsigned char unk364[0x8];
    SKY_MODE eMode;
    unsigned char unk370[0x24];
    unsigned int uiFlags;
};

class SkyObject
{
public:
    virtual ~SkyObject();
    virtual NiNode* GetRoot() const;
    virtual void Update(Sky* apSky, float afSecondsPassed);

    NiPointer<NiNode> spRoot;
};

class Clouds : public SkyObject
{
public:
    virtual void Update(Sky* apSky, float afSecondsPassed);   // src: PC_PDB_2019 0x140645e20
    void SetBaseTexturesFromWeather(const TESWeather& arWeather);

    NiPointer<BSGeometry> spClouds[32];
    TextureHandle hTransTexture[32];
    NiPointer<NiTexture> spTransTexture[32];
    NiColor pColors[32];
    float fAlpha[32];
    unsigned short usNumLayers;
    bool bForceUpdate;
};

static inline NiPoint2& operator*=(NiPoint2& arLhs, float afScalar)
{
    arLhs.x *= afScalar;
    arLhs.y *= afScalar;
    return arLhs;
}

static inline NiPoint2& operator+=(NiPoint2& arLhs, const NiPoint2& arRhs)
{
    arLhs.x += arRhs.x;
    arLhs.y += arRhs.y;
    return arLhs;
}

static inline void AddCloudTexCoordOffset(unsigned short ausLayer, const NiPoint2& arOffset)
{
    if (ausLayer < 32)
        BSSkyShader_pCloudTexCoordOffset[ausLayer] += arOffset;
}

// src: PC_PDB_2019 0x140645e20
void Clouds::Update(Sky* apSky, float afSecondsPassed)
{
    SkyObject::Update(apSky, afSecondsPassed);

    TESWeather* pCurrentWeather = apSky->pCurrentWeather;
    TESWeather* pLastWeather = apSky->pLastWeather;
    if (!pCurrentWeather)
        return;

    for (int i = 0; i < usNumLayers; ++i)
    {
        if (!spClouds[i])
            return;
    }

    if (apSky->eMode == Sky::SM_SKYDOME_ONLY || apSky->eMode == Sky::SM_FULL)
    {
        for (int i = 0; i < usNumLayers; ++i)
        {
            if (spClouds[i]->pShaderProperty && spClouds[i]->pShaderProperty->GetRTTI() == &BSSkyShaderProperty_ms_RTTI)
            {
                BSSkyShaderProperty* pProp = spClouds[i]->pShaderProperty;
                if (pProp)
                {
                    NiColor kColor = pColors[i];
                    pProp->SetBlendColor(NiColorA(kColor.r, kColor.g, kColor.b, fAlpha[i]));
                }
            }

            NiPoint2 speed = pCurrentWeather->GetCloudLayerSpeed(i);
            if (pLastWeather)
            {
                speed *= apSky->fCurrentWeatherPct;

                NiPoint2 lastcloudspeed;
                lastcloudspeed = pLastWeather->GetCloudLayerSpeed(i);
                lastcloudspeed *= 1.0f - apSky->fCurrentWeatherPct;
                speed += lastcloudspeed;
            }

            speed *= afSecondsPassed * 0.1f;
            AddCloudTexCoordOffset((unsigned short)i, speed);
        }
    }

    if ((apSky->uiFlags & 3) > 0 || bForceUpdate)
    {
        bForceUpdate = false;
        if (pLastWeather)
        {
            for (int i = 0; i < usNumLayers; ++i)
            {
                TESTexture1024* pCloudTexture = &pCurrentWeather->cloudTexture[i];
                if (!(pCurrentWeather->uiCloudLayerDisabledBits & (1 << i)))
                {
                    BSStringT<char, -1, DynamicMemoryManagementPol> strfilename;
                    if (pCloudTexture && pCloudTexture->TextureName.QLength())
                    {
                        strfilename.Set(pCloudTexture->GetSearchPath(), 0);
                        strfilename += pCloudTexture->TextureName.QString();
                        BSTextureDB::Request(
                            strfilename.QString(),
                            hTransTexture[i],
                            true,
                            false,
                            0,
                            0,
                            false,
                            false,
                            false);
                    }
                }
                else if (!(pLastWeather->uiCloudLayerDisabledBits & (1 << i)))
                {
                    spTransTexture[i] = BSGraphics_gState_pDefaultTextureBlack_m_pObject;
                }
            }
        }
        else if (apSky->eMode == Sky::SM_SKYDOME_ONLY || apSky->eMode == Sky::SM_FULL)
        {
            SetBaseTexturesFromWeather(*pCurrentWeather);
        }
    }

    for (int i = 0; i < usNumLayers; ++i)
    {
        BSSkyShaderProperty* pProp = spClouds[i]->pShaderProperty;
        if (!spTransTexture[i])
        {
            BSTextureDB::GetTextureFromHandle(spTransTexture[i], hTransTexture[i]);
            if (!spTransTexture[i])
                continue;
        }

        spClouds[i]->SetAppCulled(
            (pCurrentWeather->uiCloudLayerDisabledBits & (1 << i)) != 0
            && (!pLastWeather || (pLastWeather->uiCloudLayerDisabledBits & (1 << i)) != 0));

        pProp->SetBlendTexture(spTransTexture[i]);

        if (pProp->fBlendValue == 0.0f)
            pProp->iLastRenderPassState = 0x7fffffff;

        pProp->fBlendValue = apSky->fCurrentWeatherPct > 0.001f ? apSky->fCurrentWeatherPct : 0.001f;

        if (!pLastWeather)
        {
            pProp->SetBaseTexture(spTransTexture[i]);

            TextureEntry* pEntry = hTransTexture[i].pEntry;
            if (pEntry)
            {
                hTransTexture[i].pEntry = 0;
                TextureEntryDB* pDB = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
                bool bRelease = BSResource::EntryDBBaseUtil::ReleaseEntryAction(pEntry);
                if (bRelease)
                    pDB->QueueForRelease(pEntry, bRelease); // Q14: match EntryDBBase delayed-release ring index
            }

            spTransTexture[i] = (NiTexture*)0;
            pProp->SetBlendTexture(0);
            pProp->fBlendValue = 0.0f;
            pProp->iLastRenderPassState = 0x7fffffff;
            spClouds[i]->SetAppCulled((pCurrentWeather->uiCloudLayerDisabledBits & (1 << i)) != 0);
        }
    }
}
#pragma pop_macro("NIPOINT2_SPECIAL_MEMBERS")
