// Functions of bsshader/BSShadowFrustumLight in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include "NiPoint3.h"
#include "shared/NiFrustum.h"
#include "types/BSFadeNode.h"

// @f4 0x1428d9510  bsshader/BSShadowFrustumLight.cpp:62
namespace ns_BSShadowFrustumLight_dtor {
uint64_t BSShadowLight_dtor(uint64_t);
class BSCullingProcess {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

extern unsigned char BSShadowFrustumLight_vftable[];

uint64_t BSShadowFrustumLight_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BSShadowFrustumLight_vftable);
    const uint64_t value191 = *reinterpret_cast<const uint64_t*>(self + 0x198);
    const uint64_t value261 = *reinterpret_cast<const uint64_t*>(value191 + 0x40);
    if (!(value261 == 0)) {
        *reinterpret_cast<uint64_t*>(value191 + 0x40) = 0;
        const uint32_t atomicValue431 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value261 + 0x8)->fetch_sub(1) - 1);
        if (!(atomicValue431 != 0)) {
            const uint64_t value491 = *reinterpret_cast<const uint64_t*>(value261);
            reinterpret_cast<NiRefObject*>(value261)->DeleteThis();
        }
    }
    const uint64_t value551 = *reinterpret_cast<const uint64_t*>(self + 0x198);
    const uint64_t value621 = *reinterpret_cast<const uint64_t*>(value551 + 0xe0);
    if (!(value621 == 0)) {
        const uint64_t value741 = *reinterpret_cast<const uint64_t*>(value621);
        reinterpret_cast<BSCullingProcess*>(value621)->Invoke(1);
    }
    const uint64_t value881 = *reinterpret_cast<const uint64_t*>(self + 0x198);
    *reinterpret_cast<uint64_t*>(value881 + 0xe0) = 0;
    *reinterpret_cast<uint64_t*>(self + 0x140) = 0;
    return BSShadowLight_dtor(self);
}
}   // namespace ns_BSShadowFrustumLight_dtor

// @f4 0x1428d95a0  bsshader/BSShadowFrustumLight.cpp:276
namespace ns_BSShadowFrustumLight_Accumulate {
class BSCullingGroup;
class NiAVObject;

// src: reasoned. The culling accumulator's renderer; vtable slot 45 registers one object.
class BSShaderAccumulator {
public:
    virtual ~BSShaderAccumulator();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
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
    virtual void StartAccumulating();
    virtual void FinishAccumulating();
    virtual void RegisterObjectArray();
    virtual void StartGroupingAlphas();
    virtual void StopGroupingAlphas();
    virtual void RegisterObject(NiAVObject* object);
};

// src: reasoned layout. The camera/accumulator pair the light renders through (accumulator at +0x48).
struct ShadowMapData {
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* spCamera;
    BSShaderAccumulator* spAccumulator;  // 48
};

// src: reasoned layout. One geometry entry of the light's list (32 bytes).
struct ShadowGeometryEntry {
    void* unk00;
    void* unk08;
    NiAVObject* object;  // 10
    uint8_t flags;       // 18
    uint8_t unk19;
    uint16_t unk1A;
    uint32_t unk1C;
};

// src: reasoned layout. The list of geometry the light casts shadows for.
class NiTimeController;
class NiExtraDataContainer;
class NiNode;
class NiCollisionObject;
struct BSFadeNode {
    void* unk000;
    void* unk008;
    void* m_kName;
    NiTimeController* m_spControllers;
    NiExtraDataContainer* pExtra;
    NiNode* m_pkParent;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    NiCollisionObject* m_spCollisionObject;
    void* m_uFlags;
    void* uiUserData;
    void* unk118;
    void* unk120;
    void* m_kChildren_m_pBase;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* kLightData_lLightList_pBuffer;
    void* unk158;
    void* unk160;
    ShadowGeometryEntry* kGeomArray_pBuffer;  // 168
    void* unk170;
    uint32_t kGeomArray_iSize;           // 178
};

// src: RTTI (.?AVBSShadowFrustumLight@@); fields from this function
class NiLight;
class BSPortalGraph;
class BSCullingProcess;
class BSGeometry;
class NiCamera;
class NiTexture;
class BSLensFlareRenderData;
class BSShadowFrustumLight {
public:
    virtual ~BSShadowFrustumLight();

    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* fSpotParam;
    void* unk0A8;
    void* unk0B0;
    NiLight* spLight_m_pObject;
    void* lFadeNodeList_m_pkHead;
    void* lFadeNodeList_m_pkTail;
    void* unk0D0;
    void* lFadeNodeList_pFence;
    void* unk0E0;
    void* kGeomListFence;
    void* kMultiboundRooms_pBuffer;
    void* unk0F8;
    void* unk100;
    void* kPortals_pBuffer;
    void* unk110;
    void* unk118;
    void* kProcessedNodes_pBuffer;
    void* unk128;
    void* unk130;
    BSPortalGraph* pPortalGraph;
    BSCullingProcess* pCullingProcess;
    BSGeometry* spGeometry_m_pObject;
    NiCamera* spCamera_m_pObject;
    NiTexture* spGoboTexture_m_pObject;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    BSLensFlareRenderData* pLensFlare;
    void* unk190;
    ShadowMapData* culling;  // 198
    void* unk1A0;
    void* unk1A8;
    void* unk1B0;
    void* kSceneAccumA_pBuffer;
    void* unk1C0;
    void* unk1C8;
    void* unk1D0;
    void* unk1D8;
    void* unk1E0;
    void* unk1E8;
    void* unk1F0;
    void* unk1F8;
    void* unk200;
    BSFadeNode* geometry;   // 208
};

void BSShadowLight_AccumulateShadowMap(BSShadowFrustumLight* light, ShadowMapData* culling, void* argument);  // the base light's pass

// src: RTTI (slot 9 of BSShadowFrustumLight's vtable) and a reasoned name. With a geometry list, hands every entry not
// flagged as skipped to the accumulator; without one, runs the base light's pass.
void AccumulateShadowGeometry(BSShadowFrustumLight* light, BSCullingGroup* apFullCuller)
{
    BSFadeNode* geometry = light->geometry;
    if (geometry) {
        BSShaderAccumulator* accumulator = light->culling->spAccumulator;
        ShadowGeometryEntry* it = geometry->kGeomArray_iSize == 0 ? 0 : geometry->kGeomArray_pBuffer;
        ShadowGeometryEntry* end = geometry->kGeomArray_iSize == 0 ? 0 : geometry->kGeomArray_pBuffer + geometry->kGeomArray_iSize;
        for (; it != end; ++it) {
            if (!(it->flags & 1)) {
                accumulator->RegisterObject(it->object);
            }
        }
    } else {
        BSShadowLight_AccumulateShadowMap(light, light->culling, apFullCuller);
    }
}
}   // namespace ns_BSShadowFrustumLight_Accumulate

// @f4 0x1428d9650  bsshader/BSShadowFrustumLight.cpp:301
uint64_t BSGraphics_RenderTargetManager_QShadowMapArrayDepthStencil(uint64_t);
uint64_t BSShadowLight_RenderShadowMap(uint64_t, uint64_t);

extern unsigned char BSGraphics_gRenderTargetManager[];

uint64_t BSShadowFrustumLight_Render(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x198);
    const uint64_t callResult1 = BSGraphics_RenderTargetManager_QShadowMapArrayDepthStencil(reinterpret_cast<uintptr_t>(BSGraphics_gRenderTargetManager));
    *reinterpret_cast<uint32_t*>(value1 + 0x50) = static_cast<uint32_t>(callResult1);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self + 0x198);
    return BSShadowLight_RenderShadowMap(self, value4);
}

// @f4 0x1428d96a0  bsshader/BSShadowFrustumLight.cpp:324
namespace ns_BSShadowFrustumLight_SetLight {
// src: symbol map
class NiPoint4
{
public:
    void Set(float fx, float fy, float fz, float fw)
    {
        x = fx;
        y = fy;
        z = fz;
        w = fw;
    }
    NiPoint4& operator=(const NiPoint4& p)  // src: PC_PDB_2019 0x140042b20
    {
        Set(p.x, p.y, p.z, p.w);
        return *this;
    }
    float x, y, z, w;
};

// src: symbol map
class NiMatrix3
{
public:
    NiMatrix3& operator=(const NiMatrix3& m)  // src: PC_PDB_2019 0x140042ab0
    {
        for (int i = 0; i < 3; i++)
            entry[i] = m.entry[i];
        return *this;
    }
    NiPoint4 entry[3];
};


// src: PC_PDB_2019 0x141ba3be0
class NiUpdateData
{
public:
    NiUpdateData() : fTime(0.0f), pCamera(0), pOwner(0), uiFlags(0) {}
    float fTime;
    NiCamera* pCamera;
    void* pOwner;
    unsigned int uiFlags;
};

// src: PC_PDB_2019 0x141ba3be0
class NiAVObject
{
public:
    void Update(NiUpdateData& kData);  // src: PC_PDB_2019 0x141ba3be0
    char pad00[0x30];
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    char pad6c[0x120 - 0x6c];
};

// src: RTTI
class NiLight : public NiAVObject
{
public:
    char pad120[0x138 - 0x120];
    float m_fRadius;
};

// src: PC_PDB_2019 0x141bac520
class NiCamera : public NiAVObject
{
public:
    void SetViewFrustum(const NiFrustum& kFrustum);  // src: PC_PDB_2019 0x141bac520
    char pad120[0x40];
    NiFrustum m_kViewFrustum;
};

struct ShadowMapData
{
    char pad00[0x40];
    NiCamera* pCamera;
};

// src: PC_PDB_2019 0x14285bc60
class BSLight
{
public:
    virtual ~BSLight();  // src: PC_PDB_2019 0x14285aac0
    virtual void Func1();
    virtual void SetLight(NiLight* apLight);  // src: PC_PDB_2019 0x14285bc60
    char pad08[0xb8 - 0x08];
    NiAVObject* spLight;
};

// src: RTTI
class BSShadowLight : public BSLight
{
public:
    char padc0[0x198 - 0xc0];
    ShadowMapData* pShadowMapData;
    char pad1a0[0x200 - 0x1a0];
};

// src: RTTI
class BSShadowFrustumLight : public BSShadowLight
{
public:
    virtual void SetLight(NiLight* apLight);
    float fNearClip;
    float fFarClip;
    BSFadeNode* pFocusObject;
};

// src: PC_PDB_2019 0x1428d96a0
void BSShadowFrustumLight::SetLight(NiLight* apLight)
{
    BSLight::SetLight(apLight);
    NiCamera* pCamera = pShadowMapData->pCamera;
    NiFrustum kfrustum = pCamera->m_kViewFrustum;
    kfrustum.m_fFar = apLight->m_fRadius;
    kfrustum.m_fNear = fNearClip;
    pCamera->SetViewFrustum(kfrustum);
    pCamera->m_Translate = spLight->m_Translate;
    pCamera->m_Rotate = spLight->m_Rotate;
    NiUpdateData kupdata;
    pCamera->Update(kupdata);
}
}   // namespace ns_BSShadowFrustumLight_SetLight

// @f4 0x1428da500  bsshader/BSShadowFrustumLight.cpp:284
class Target {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Handle(void* value);  // slot 45
};
struct Item {
    char pad00[0x10];
    void* value;     // 10
    uint32_t flags;  // 18
};

// Hands the item's value to slot 45 of the target unless bit 0 of its flags is set; answers true.
bool BSShadowFrustumLight_lambda_3c24d8d7_operator_call(Target*** holder, Item* item)
{
    if (!(item->flags & 1)) {
        (**holder)->Handle(item->value);
    }
    return true;
}

// @f4 0x1428da540  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSShadowFrustumLight_lambda_95253e34_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool BSShadowFrustumLight_lambda_95253e34_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BSShadowFrustumLight_lambda_95253e34_operator_call

// @f4 0x1428da5d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSShadowFrustumLight_lambda_0b2c2920_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool BSShadowFrustumLight_lambda_0b2c2920_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_BSShadowFrustumLight_lambda_0b2c2920_operator_call

// @f4 0x1428da5f0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool BSShadowFrustumLight_lambda_0b2c2920_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, apArg);
	return true;
}

// @f4 0x1428da620  bsshader/BSFadeNode.h:327
struct Handler
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void Handle(void* key);
};

struct Entry
{
    char pad00[0x10];
    void* key;                      // 0x10
    uint8_t flags;                  // 0x18
    char pad19[7];
};

struct Owner
{
    char pad00[0x168];
    Entry* data;          // 0x168
    char pad170[8];
    uint32_t size;                  // 0x178

    Entry* begin() { return size == 0 ? 0 : data; }
    Entry* end() { return size == 0 ? 0 : data + size; }

    void BSFadeNode_ForEachGeomArrayItem_lambda_3c24d8d7(Handler*** target);
};

void Owner::BSFadeNode_ForEachGeomArrayItem_lambda_3c24d8d7(Handler*** target)
{
    Entry* it = begin();
    Entry* last = end();
    for (; it != last; ++it)
    {
        if (!(it->flags & 1))
            (**target)->Handle(it->key);
    }
}

// @f4 0x1428da6a0
namespace ns_BSShadowFrustumLight_scalar_deleting_dtor {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

struct BSShadowFrustumLight
{
    void BSShadowFrustumLight_dtor();
    BSShadowFrustumLight* BSShadowFrustumLight_scalar_deleting_dtor(uint32_t deletionFlags);
};

BSShadowFrustumLight* BSShadowFrustumLight::BSShadowFrustumLight_scalar_deleting_dtor(uint32_t deletionFlags)
{
    BSShadowFrustumLight_dtor();
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, true);
    }
    return this;
}
}   // namespace ns_BSShadowFrustumLight_scalar_deleting_dtor

// @f4 0x1428da700  bsshader/BSShadowFrustumLight.h:49
namespace ns_BSShadowFrustumLight_GetIsFrustumLight {
class BSShadowFrustumLight;

bool BSShadowFrustumLight_GetIsFrustumLight(const BSShadowFrustumLight*)
{
    return true;
}
}   // namespace ns_BSShadowFrustumLight_GetIsFrustumLight

// @f4 0x1428da710  bsshader/BSLight.h:465
// Store six floats into the record's value block. src: reasoned name

struct BSLight {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38, u40, u48;
    uint64_t u50, u58, u60, u68, u70, u78, u80, u88, u90, u98;  // up to 0xa0
    float value[6];                                              // 0xa0
    void SetShapeCenterAndScale(float a, float b, float c, float d, float e, float f);
};

void BSLight::SetShapeCenterAndScale(float a, float b, float c,
                   float d, float e, float f)
{
    value[0] = a;
    value[1] = b;
    value[2] = c;
    value[3] = d;
    value[4] = e;
    value[5] = f;
}
