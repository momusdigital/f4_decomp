#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT2_SPECIAL_MEMBERS
#include <stdint.h>
#include <stddef.h>
#include <math.h>
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiPoint2.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "Setting.h"
#include "NiPointer.h"
#include "NiAVObject.h"
#include "types/ScrapHeap.h"
#include "shared/NiColor.h"
#include "types/TESTexture.h"

class NiColorA
{
public:
    NiColorA() {}
    NiColorA(float fR, float fG, float fB, float fA) { r = fR; g = fG; b = fB; a = fA; }
    float r;
    float g;
    float b;
    float a;
};


namespace BSRandom
{
    float FloatNeg1To1();
    float Float0To1();
    unsigned int UnsignedInt(unsigned int auiMin, unsigned int auiMax);
}

extern float DEG_TO_RAD_BGSShaderParticleGeometryData;   // DEG_TO_RAD
extern float NiPoint3_ZERO_z;
extern NiPoint2 NiPoint2_UNIT_X;


// NiObjectNET::SetName, called with the property and the material name
void NiObjectNET_SetName(void* apObject, const BSFixedString& arName);

class BSGeometry : public NiRefObject
{
public:
    uint64_t m_kName_pData;
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
    uint64_t m_pkParent;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint32_t m_kWorldBound_m_kCenter_z;
    float fAlpha;                                  // +0xbc, set to 1.0 after creation
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t m_spCollisionObject_m_pObject;
    uint64_t uiFlags;                              // +0x108
    uint64_t uiUserData;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    NiPointer<NiRefObject> spProperties[2];        // +0x130
    uint64_t spSkinInstance_m_pObject;
    uint64_t pRendererData;
    uint64_t uiVertexDesc;
    uint64_t unk158;
};

class BSTriShape : public BSGeometry
{
};

namespace BSGraphics { namespace Utility {
    BSTriShape* CreateTriShape(unsigned int auiTriangleCount, unsigned short* apIndices, unsigned int auiVertexCount,
        NiPoint3* apPositions, NiPoint2* apTexCoords, NiColorA* apColors,
        NiPoint3* apParam7, NiPoint3* apParam8, NiPoint3* apParam9,
        NiColorA* apParam10, NiColorA* apParam11, unsigned char* apParam12,
        NiColorA* apParam13, NiColorA* apParam14, float* apParam15, bool abParam16);
} }

class BSParticleShaderEmitter : public NiRefObject
{
public:
    enum EMITTER_TYPE
    {
        kSnow = 3,
        kRain = 4
    };

    virtual NiAVObject* GetBoundsObject() const;
    virtual bool Generate(bool abParam, NiPoint3& arParam, NiPoint3& arParam2) = 0;

    static void* operator new(size_t auiSize)
    {
        return MemoryManager::Instance().Allocate(auiSize, 0, false);
    }

protected:
    BSParticleShaderEmitter(EMITTER_TYPE aeEmitterType);

    uint64_t pProperty;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t pTextureAnims;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4a0;
    uint64_t unk4a8;
    uint64_t unk4b0;
    uint64_t unk4b8;
    uint64_t unk4c0;
    uint64_t unk4c8;
    uint64_t unk4d0;
    uint64_t unk4d8;
    uint64_t unk4e0;
    uint64_t unk4e8;
    uint64_t unk4f0;
    uint64_t unk4f8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5a0;
    uint64_t unk5a8;
    uint64_t unk5b0;
    uint64_t unk5b8;
    uint64_t unk5c0;
    uint64_t unk5c8;
    uint64_t unk5d0;
    uint64_t unk5d8;
    uint64_t unk5e0;
    uint64_t unk5e8;
    uint64_t unk5f0;
    uint64_t unk5f8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    uint64_t unk690;
    uint64_t unk698;
    uint64_t unk6a0;
    uint64_t unk6a8;
    uint64_t unk6b0;
    uint64_t unk6b8;
    uint64_t unk6c0;
    uint64_t unk6c8;
    uint64_t unk6d0;
    uint64_t unk6d8;
    uint64_t unk6e0;
    uint64_t unk6e8;
    uint64_t unk6f0;
    uint64_t unk6f8;
    uint64_t unk700;
    uint64_t unk708;
    uint64_t unk710;
    uint64_t unk718;
    uint64_t unk720;
    uint64_t unk728;
    uint64_t unk730;
    uint64_t unk738;
    uint64_t unk740;
    uint64_t unk748;
    uint64_t unk750;
    uint64_t unk758;
    uint64_t unk760;
    uint64_t unk768;
    uint64_t unk770;
    uint64_t unk778;
    uint64_t unk780;
    uint64_t unk788;
    uint64_t unk790;
    uint64_t unk798;
    uint64_t unk7a0;
    uint64_t unk7a8;
    uint64_t unk7b0;
    uint64_t unk7b8;
    uint64_t unk7c0;
    uint64_t unk7c8;
    uint64_t unk7d0;
    uint64_t unk7d8;
    uint64_t unk7e0;
    uint64_t unk7e8;
    uint64_t unk7f0;
    uint64_t unk7f8;
    uint64_t unk800;
    uint64_t unk808;
    uint64_t unk810;
    uint64_t unk818;
    uint64_t unk820;
    uint64_t unk828;
    uint64_t unk830;
    uint64_t unk838;
    uint64_t unk840;
    uint64_t unk848;
    uint64_t unk850;
    uint64_t unk858;
    uint64_t unk860;
    uint64_t unk868;
    uint64_t unk870;
    uint64_t unk878;
    uint64_t unk880;
    uint64_t unk888;
    uint64_t unk890;
    uint64_t unk898;
    uint64_t unk8a0;
    uint64_t unk8a8;
    uint64_t unk8b0;
    uint64_t unk8b8;
    uint64_t unk8c0;
    uint64_t unk8c8;
    uint64_t unk8d0;
    uint64_t unk8d8;
    uint64_t unk8e0;
    uint64_t unk8e8;
    uint64_t unk8f0;
    uint64_t unk8f8;
    uint64_t unk900;
    uint64_t unk908;
    uint64_t unk910;
    uint64_t unk918;
    uint64_t unk920;
    uint64_t unk928;
    uint64_t unk930;
    uint64_t unk938;
    uint64_t unk940;
    uint64_t unk948;
    uint64_t unk950;
    uint64_t unk958;
    uint64_t unk960;
    uint64_t unk968;
    uint64_t unk970;
    uint64_t unk978;
    uint64_t unk980;
    uint64_t unk988;
    uint64_t unk990;
    uint64_t unk998;
    uint64_t unk9a0;
    uint64_t unk9a8;
    uint64_t unk9b0;
    uint64_t unk9b8;
    uint64_t unk9c0;
    uint64_t unk9c8;
    uint64_t unk9d0;
    uint64_t unk9d8;
    uint64_t unk9e0;
    uint64_t unk9e8;
    uint64_t unk9f0;
    uint64_t unk9f8;
    uint64_t unka00;
    uint64_t unka08;
    uint64_t unka10;
    uint64_t unka18;
    uint64_t unka20;
    uint64_t unka28;
    uint64_t unka30;
    uint64_t unka38;
    uint64_t unka40;
    uint64_t unka48;
    uint64_t unka50;
    uint64_t unka58;
    uint64_t unka60;
    uint64_t unka68;
    uint64_t unka70;
    uint64_t unka78;
    uint64_t unka80;
    uint64_t unka88;
    uint64_t unka90;
    uint64_t unka98;
    uint64_t unkaa0;
    uint64_t unkaa8;
    uint64_t unkab0;
    uint64_t unkab8;
    uint64_t unkac0;
    uint64_t unkac8;
    uint64_t unkad0;
    uint64_t unkad8;
    uint64_t unkae0;
    uint64_t unkae8;
    uint64_t unkaf0;
    uint64_t unkaf8;
    uint64_t unkb00;
    uint64_t unkb08;
    uint64_t unkb10;
    uint64_t unkb18;
    uint64_t unkb20;
    uint64_t unkb28;
    uint64_t unkb30;
    uint64_t unkb38;
    uint64_t unkb40;
    uint64_t unkb48;
    uint64_t unkb50;
    uint64_t unkb58;
    uint64_t unkb60;
    uint64_t unkb68;
    uint64_t unkb70;
    uint64_t unkb78;
    uint64_t unkb80;
    uint64_t unkb88;
    uint64_t unkb90;
    uint64_t unkb98;
    uint64_t unkba0;
    uint64_t unkba8;
    uint64_t unkbb0;
    uint64_t unkbb8;
    uint64_t unkbc0;
    uint64_t unkbc8;
    uint64_t unkbd0;
    uint64_t unkbd8;
    uint64_t unkbe0;
    uint64_t unkbe8;
    uint64_t unkbf0;
    uint64_t unkbf8;
    uint64_t unkc00;
    uint64_t unkc08;
    uint64_t unkc10;
    uint64_t unkc18;
    uint64_t unkc20;
    uint64_t unkc28;
    uint64_t unkc30;
    uint64_t unkc38;
    uint64_t unkc40;
    uint64_t unkc48;
    uint64_t unkc50;
    uint64_t unkc58;
    uint64_t unkc60;
    uint64_t unkc68;
    uint64_t unkc70;
    uint64_t unkc78;
    uint64_t unkc80;
    uint64_t unkc88;
    uint64_t unkc90;
    uint64_t unkc98;
    uint64_t unkca0;
    uint64_t unkca8;
    uint64_t unkcb0;
    uint64_t unkcb8;
    uint64_t unkcc0;
    uint64_t unkcc8;
    uint64_t unkcd0;
    uint64_t unkcd8;
    uint64_t unkce0;
    uint64_t unkce8;
    uint64_t unkcf0;
    uint64_t unkcf8;
    uint64_t unkd00;
    uint64_t unkd08;
    uint64_t unkd10;
    uint64_t unkd18;
    uint64_t unkd20;
    uint64_t unkd28;
    uint64_t unkd30;
    uint64_t unkd38;
    uint64_t unkd40;
    uint64_t unkd48;
    uint64_t unkd50;
    uint64_t unkd58;
    uint64_t unkd60;
    uint64_t unkd68;
    uint64_t unkd70;
    uint64_t unkd78;
    uint64_t unkd80;
    uint64_t unkd88;
    uint64_t unkd90;
    uint64_t unkd98;
    uint64_t unkda0;
    uint64_t unkda8;
    uint64_t unkdb0;
    uint64_t unkdb8;
    uint64_t unkdc0;
    uint64_t unkdc8;
    uint64_t unkdd0;
    uint64_t unkdd8;
    uint64_t unkde0;
    uint64_t unkde8;
    uint64_t unkdf0;
    uint64_t unkdf8;
    uint64_t unke00;
    uint64_t unke08;
    uint64_t unke10;
    uint64_t unke18;
    uint64_t unke20;
    uint64_t unke28;
    uint64_t unke30;
    uint64_t unke38;
    uint64_t unke40;
    uint64_t unke48;
    uint64_t unke50;
    uint64_t unke58;
    uint64_t unke60;
    uint64_t unke68;
    uint64_t unke70;
    uint64_t unke78;
    uint64_t unke80;
    uint64_t unke88;
    uint64_t unke90;
    uint64_t unke98;
    uint64_t unkea0;
    uint64_t unkea8;
    uint64_t unkeb0;
    uint64_t unkeb8;
    uint64_t unkec0;
    uint64_t unkec8;
};

class BSParticleShaderCubeEmitter : public BSParticleShaderEmitter
{
public:
    virtual bool Generate(bool abParam, NiPoint3& arParam, NiPoint3& arParam2);

    uint64_t unked0;
    uint64_t unked8;
    uint64_t unkee0;
    uint64_t unkee8;
    uint64_t unkef0;
    uint64_t unkef8;
    uint64_t unkf00;
    uint64_t unkf08;
    NiPoint3 kCameraOffsetVector;      // +0xf10
    NiPoint3 kOffsetVector;            // +0xf1c
    NiPoint3 kCompositeOffsetVector;   // +0xf28
    NiPoint3 kFrameVelocityVector;     // +0xf34
    NiPoint3 kWindVelocity;            // +0xf40
    NiPoint3 kGravityVelocity;         // +0xf4c
    float fRotation;                   // +0xf58
    float fRotationVelocity;           // +0xf5c
    float fDensity;                    // +0xf60
    float fEnvCubeSize;                // +0xf64
    NiPoint3 pInstanceOffset[40];      // +0xf68
    uint64_t unk1148;

protected:
    BSParticleShaderCubeEmitter(EMITTER_TYPE aeEmitterType);
};

class BSParticleShaderSnowEmitter : public BSParticleShaderCubeEmitter
{
public:
    BSParticleShaderSnowEmitter() : BSParticleShaderCubeEmitter(kSnow) {}
};

class BSParticleShaderRainEmitter : public BSParticleShaderCubeEmitter
{
public:
    BSParticleShaderRainEmitter() : BSParticleShaderCubeEmitter(kRain) {}
};

class BSEffectShaderProperty : public NiRefObject
{
public:
    BSEffectShaderProperty();

    virtual void GetRTTI();
    virtual void Unk018();
    virtual void Unk020();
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
    virtual void Type();
    virtual void Update();
    virtual bool SetupGeometry(BSGeometry* apGeometry);   // slot +0x150

    static void* operator new(size_t auiSize)
    {
        return MemoryManager::Instance().Allocate(auiSize, 0, false);
    }

    uint64_t m_kName_pData;
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
    uint64_t unk028;
    uint64_t ulFlags;
    uint64_t kRenderPassList_pPassList;
    uint64_t kDebugRenderPassList_pPassList;
    uint64_t pFadeNode;
    uint64_t pEffectData;
    uint64_t pMaterial;
    uint64_t unk060;
    uint64_t unk068;
    BSParticleShaderCubeEmitter* pEnvCubeEmitter;   // +0x70
    const NiColor* pExternalEmitColor;                 // +0x78
    unsigned int uiBaseTextureIndex;                // +0x80
    unsigned int unk84;                             // +0x84
};

class BSShaderData
{
public:
    BSShaderData();
    ~BSShaderData();
    void ApplyMaterialData(BSGeometry* apGeometry, bool abParam);

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t rootMaterialPath_pData;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t materialPath_pData;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t pLightingFloatControllerA_pBuffer;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t pLightingUShortControllerA_pBuffer;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t pLightingColorControllerA_pBuffer;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t pEffectFloatControllerA_pBuffer;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t pEffectColorControllerA_pBuffer;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t pAlphaRefTestController;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t spTextureSet_m_pObject;
    uint64_t unk1d8;
};

namespace BSResource
{
    enum ErrorCode
    {
        kSuccess = 0
    };
}

namespace BSMaterialDB
{
    BSResource::ErrorCode Demand(const char* apMaterialPath, BSShaderData& arShaderData, bool abParam);
}


// src: PC_PDB_2019 (class layout: Data +0x20, rParticleTexture +0x38, MaterialName +0x48, size 0x50)
class BGSShaderParticleGeometryData : public TESForm
{
public:
    enum DataID
    {
        kGravity,
        kRotationVelocity,
        kHalfWidth,
        kHalfHeight,
        kMinHeight,
        kMaxHeight,
        kRotationSpread,
        kCellCountV,
        kCellCountU,
        kEmitterKind,
        kBoxSize
    };

    // src: PC_PDB_2019 0x14038ed20
    void CreateShaderGeometry(float afWindMagnitude, float afWindAngle, NiPointer<BSGeometry>& aspOutGeom) const;

    // Access one setting record in Data by DataID.
    const SETTING_VALUE& QData(DataID aeDataID) const { return static_cast<const SETTING_VALUE*>(Data.QBuffer())[aeDataID]; }
    float QDataF(DataID aeDataID) const { return QData(aeDataID).f; }
    unsigned int QDataU(DataID aeDataID) const { return QData(aeDataID).u; }

    BSTArray<SETTING_VALUE, BSTArrayHeapAllocator> Data;
    TESTexture rParticleTexture;
    BSFixedString MaterialName;
};

void BGSShaderParticleGeometryData::CreateShaderGeometry(float afWindMagnitude, float afWindAngle, NiPointer<BSGeometry>& aspOutGeom) const
{
    NiPoint3* pPositions = static_cast<NiPoint3*>(MemoryManager::Instance().GetThreadScrapHeap()->Allocate(4000 * sizeof(NiPoint3), 8));
    NiPoint2* pTexCoords = static_cast<NiPoint2*>(MemoryManager::Instance().GetThreadScrapHeap()->Allocate(4000 * sizeof(NiPoint2), 8));
    NiColorA* pColors = static_cast<NiColorA*>(MemoryManager::Instance().GetThreadScrapHeap()->Allocate(4000 * sizeof(NiColorA), 8));
    unsigned short* pIndices = static_cast<unsigned short*>(MemoryManager::Instance().Allocate(6000 * sizeof(unsigned short), 0, false));

    const float fBoxSize = (float)QDataU(kBoxSize);
    const float fStep = fBoxSize * (1.0f / 9.0f);
    const NiPoint2 koffsetbase[4] =
    {
        NiPoint2(QDataF(kHalfWidth), QDataF(kHalfHeight)),
        NiPoint2(QDataF(kHalfWidth), -QDataF(kHalfHeight)),
        NiPoint2(-QDataF(kHalfWidth), -QDataF(kHalfHeight)),
        NiPoint2(-QDataF(kHalfWidth), QDataF(kHalfHeight))
    };
    const unsigned int uiCellCount = QDataU(kCellCountV) * QDataU(kCellCountU);
    const float fHeightRange = QDataF(kMaxHeight) - QDataF(kMinHeight);
    const float fInvCellV = 1.0f / (float)QDataU(kCellCountV);
    const float fInvCellU = 1.0f / (float)QDataU(kCellCountU);
    const NiPoint2 ktexcoord[4] =
    {
        NiPoint2(fInvCellV, fInvCellU),
        NiPoint2(fInvCellV, 0.0f),
        NiPoint2(0.0f, 0.0f),
        NiPoint2(0.0f, fInvCellU)
    };
    const float fHalfStep = fStep * 0.5f;
    NiPoint2 krot[2];

    for (unsigned int i = 0; i < 10; ++i)
    {
        for (unsigned int j = 0; j < 10; ++j)
        {
            for (unsigned int k = 0; k < 10; ++k)
            {
                const unsigned short usVertex = (unsigned short)(((i * 10 + j) * 10 + k) * 4);
                const unsigned int uiTriIndex = ((i * 10 + j) * 10 + k) * 6;

                NiPoint3 position((float)i * fStep + fBoxSize, (float)j * fStep + fBoxSize, (float)k * fStep + fBoxSize);
                position.x += BSRandom::FloatNeg1To1() * fHalfStep;
                position.y += BSRandom::FloatNeg1To1() * fHalfStep;
                position.z += BSRandom::FloatNeg1To1() * fHalfStep;
                if (i == 0 || i == 9 || j == 0 || j == 9 || k == 0 || k == 9)
                {
                    position.x = fmodf(position.x, fBoxSize) + fBoxSize;
                    position.y = fmodf(position.y, fBoxSize) + fBoxSize;
                    position.z = fmodf(position.z, fBoxSize) + fBoxSize;
                }

                const float fAngle = (BSRandom::Float0To1() - 0.5f) * QDataF(kRotationSpread) * DEG_TO_RAD_BGSShaderParticleGeometryData;
                const float fCos = cosf(fAngle);
                const float fSin = sinf(fAngle);
                krot[0] = NiPoint2(fCos, fSin);
                krot[1] = NiPoint2(-fSin, fCos);

                const float fHeight = BSRandom::Float0To1() * fHeightRange;
                NiPoint2 kScaled0 = NiPoint2_UNIT_X;
                kScaled0.x *= fHeight;
                kScaled0.y *= fHeight;
                const float fWindX = krot[0].x * kScaled0.x + krot[0].y * kScaled0.y;
                NiPoint2 kScaled1 = NiPoint2_UNIT_X;
                kScaled1.x *= fHeight;
                kScaled1.y *= fHeight;
                const float fWindY = krot[1].x * kScaled1.x + krot[1].y * kScaled1.y;

                const unsigned int uiRandom = BSRandom::UnsignedInt(0, uiCellCount);
                const float fTexX = (float)(uiRandom % QDataU(kCellCountV)) * fInvCellV;
                const float fTexY = (float)(uiRandom / QDataU(kCellCountV)) * fInvCellU;

                for (unsigned int c = 0; c < 4; ++c)
                {
                    const unsigned int uiIndex = usVertex + c;
                    pPositions[uiIndex] = position;
                    pColors[uiIndex] = NiColorA(krot[0].x * koffsetbase[c].x + krot[0].y * koffsetbase[c].y, krot[1].x * koffsetbase[c].x + krot[1].y * koffsetbase[c].y, fWindX, fWindY);
                    NiPoint2 texCoord = ktexcoord[c];
                    texCoord.x += fTexX;
                    texCoord.y += fTexY;
                    pTexCoords[uiIndex] = texCoord;
                }
                pIndices[uiTriIndex + 0] = (unsigned short)(usVertex + 1);
                pIndices[uiTriIndex + 1] = usVertex;
                pIndices[uiTriIndex + 2] = (unsigned short)(usVertex + 2);
                pIndices[uiTriIndex + 3] = (unsigned short)(usVertex + 2);
                pIndices[uiTriIndex + 4] = usVertex;
                pIndices[uiTriIndex + 5] = (unsigned short)(usVertex + 3);
            }
        }
    }

    BSTriShape* pGeom = BSGraphics::Utility::CreateTriShape(2000, pIndices, 4000, pPositions, pTexCoords, pColors, 0, 0, 0, 0, 0, 0, 0, 0, 0, false);
    pGeom->uiFlags |= 0x800;
    pGeom->fAlpha = 1.0f;

    MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pPositions);
    MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pTexCoords);
    MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pColors);

    BSEffectShaderProperty* pEffectShader = new BSEffectShaderProperty;
    NiObjectNET_SetName(pEffectShader, MaterialName);
    if (pEffectShader)
        pEffectShader->SetupGeometry(pGeom);
    pGeom->spProperties[1] = pEffectShader;

    BSShaderData shaderData;
    if (BSMaterialDB::Demand(MaterialName.QString(), shaderData, false) == BSResource::kSuccess)
        shaderData.ApplyMaterialData(pGeom, false);

    BSParticleShaderEmitter::EMITTER_TYPE eType;
    switch (QDataU(kEmitterKind))
    {
    case 0:
        eType = BSParticleShaderEmitter::kRain;
        break;
    case 1:
        eType = BSParticleShaderEmitter::kSnow;
        break;
    default:
        eType = BSParticleShaderEmitter::kRain;
        break;
    }
    BSParticleShaderCubeEmitter* pEmitter = (eType == BSParticleShaderEmitter::kSnow)
        ? (new BSParticleShaderSnowEmitter)
        : static_cast<BSParticleShaderCubeEmitter*>(new BSParticleShaderRainEmitter);
    pEffectShader->pEnvCubeEmitter = pEmitter;

    const float fWindSin = sinf(afWindAngle);
    const float fWindCos = cosf(afWindAngle);
    NiPoint3 kWind;
    kWind.z = NiPoint3_ZERO_z;
    kWind.y = fWindSin;
    kWind.x = fWindCos;
    pEmitter->kWindVelocity = kWind * afWindMagnitude;
    pEmitter->kGravityVelocity = NiPoint3(0.0f, 0.0f, -QDataF(kGravity));
    pEmitter->fRotationVelocity = DEG_TO_RAD_BGSShaderParticleGeometryData * QDataF(kRotationVelocity);
    pEmitter->fEnvCubeSize = fBoxSize;
    for (unsigned int i = 0; i < 40; ++i)
    {
        NiPoint3& kOffset = pEmitter->pInstanceOffset[i];
        kOffset = NiPoint3(BSRandom::Float0To1() * fBoxSize, BSRandom::Float0To1() * fBoxSize, BSRandom::Float0To1() * fBoxSize);
    }
    pEmitter->fDensity = 0.0f;

    aspOutGeom = pGeom;
}
