// Functions of shared/tesforms/world/TESObjectREFR in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdio.h>
#include <stdarg.h>
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <stdlib.h>
#include "MemoryManager.h"
#include "Setting.h"
#include "shared/HandleEntry.h"

// @f4 0x14042fcd0  Havok/common/base/math/vector/sse/hkssevector4comparison.inl:38
// src: Havok hkVector4
struct hkVector4_14042fcd0
{
    void hkVector4fComparison_setAnd(const hkVector4_14042fcd0& a, const hkVector4_14042fcd0& b); // setAnd
    __m128 quad;
};

void hkVector4_14042fcd0::hkVector4fComparison_setAnd(const hkVector4_14042fcd0& a, const hkVector4_14042fcd0& b)
{
    quad = _mm_and_ps(a.quad, b.quad);
}

// @f4 0x14042fce0  Havok/common/base/math/vector/hkVector4f.inl:868
void hkVector4f_setMul4(__m128* result, const __m128* a, const __m128* b)
{
    *result = _mm_mul_ps(*a, *b);
}

// @f4 0x14042fcf0  Havok/geometry/internal/types/hkcdRay.inl:33
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define g_vectorfConstants g_vectorfConstants_2

// src: reasoned name (hkcdRay from the SDK's hkcdRay.h/.inl, members under their real names)
struct hkcdRay
{
    void setEndPoints(hkVector4fParameter start, hkVector4fParameter end, hkSimdFloat32Parameter fraction);
    void setOriginDirection(hkVector4fParameter origin, hkVector4fParameter direction, hkSimdFloat32Parameter fraction);
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

static __forceinline void hkcdRay_setDirection(hkVector4fParameter direction, hkSimdFloat32Parameter fraction, hkcdRay* ray)
{
    hkVector4f directionV;
    directionV.setXYZ_W(direction, fraction);
    directionV.zeroIfTrue(directionV.equalZero());

    hkVector4f invDirection; invDirection.setReciprocal<HK_ACC_MID, HK_DIV_SET_MAX>(directionV);
    invDirection.setInt24W(int(directionV.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
    ray->m_direction = directionV;
    ray->m_invDirection = invDirection;
}

void hkcdRay::setOriginDirection(hkVector4fParameter origin, hkVector4fParameter direction, hkSimdFloat32Parameter fraction)
{
    hkcdRay_setDirection(direction, fraction, this);
    m_origin = origin;
}
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x1429ccdd0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectREFR {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectREFR();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectREFR() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectREFR);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectREFR

// @f4 0x1429cce00  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESObjectREFR()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429cce10  bscore/bstsingleton.h:138
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}

// @f4 0x1429cce60  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectREFR {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectREFR();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectREFR()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectREFR);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectREFR

// @f4 0x1429cce70  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESObjectREFR {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESObjectREFR();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESObjectREFR()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESObjectREFR);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESObjectREFR

// @f4 0x1429cce80  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectREFR {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectREFR();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectREFR()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectREFR);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectREFR

// @f4 0x1429cce90  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TESObjectREFR();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TESObjectREFR()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TESObjectREFR);
}

// @f4 0x1429ccea0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectREFR {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectREFR();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectREFR()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectREFR);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectREFR

// @f4 0x1429cceb0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESObjectREFR {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESObjectREFR();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESObjectREFR()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESObjectREFR);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESObjectREFR

// @f4 0x1429ccec0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TESObjectREFR {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TESObjectREFR();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TESObjectREFR()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TESObjectREFR);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TESObjectREFR

// @f4 0x1429cced0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TESObjectREFR {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TESObjectREFR();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TESObjectREFR()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TESObjectREFR);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TESObjectREFR

// @f4 0x1429ccee0  shared/tesforms/world/TESObjectREFR.cpp:496
namespace ns_init_TESObjectREFR_bPrimitivesOn {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting TESObjectREFR_bPrimitivesOn;   // INISetting "bPrimitivesOn"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_TESObjectREFR_bPrimitivesOn();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bPrimitivesOn": registers it with the INISettingCollection.
// src: STRING "bPrimitivesOn" (the key of the setting at TESObjectREFR_bPrimitivesOn)
void InitINISetting_bPrimitivesOn()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&TESObjectREFR_bPrimitivesOn);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_TESObjectREFR_bPrimitivesOn);
}
}   // namespace ns_init_TESObjectREFR_bPrimitivesOn

// @f4 0x1429ccf40  shared/tesforms/world/TESObjectREFR.cpp:7222
namespace ns_init_CurrentPlaneCollector_cCurrentPlaneID {
class BSFixedString;

extern BSFixedString CurrentPlaneCollector_cCurrentPlaneID;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_CurrentPlaneCollector_cCurrentPlaneID();
extern int atexit_atonexit(void (*cleanup)());

void init_CurrentPlaneCollector_cCurrentPlaneID()
{
    BSFixedString_ctor_char(&CurrentPlaneCollector_cCurrentPlaneID, "CurrentPlane");
    atexit_atonexit(atexit_CurrentPlaneCollector_cCurrentPlaneID);
}
}   // namespace ns_init_CurrentPlaneCollector_cCurrentPlaneID

// @f4 0x1429ccf70  shared/tesforms/world/TESObjectREFR.cpp:23433
namespace ns_init_ActivationBlockedKeywordObject {
extern unsigned char ActivationBlockedKeywordObject[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_ActivationBlockedKeywordObject();

void init_ActivationBlockedKeywordObject()
{
    BGSDefaultObject_ctor(ActivationBlockedKeywordObject, "ActivationBlockedKeywordObject", 4, "Activation is blocked if the reference has this keyword.");
    atexit_atonexit(atexit_ActivationBlockedKeywordObject);
}
}   // namespace ns_init_ActivationBlockedKeywordObject

// @f4 0x1429ccfb0  shared/tesforms/world/TESObjectREFR.cpp:323
extern unsigned char BobbleheadKeyword_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_BobbleheadKeyword_DO();

void init_BobbleheadKeyword_DO()
{
    BGSDefaultObject_ctor(BobbleheadKeyword_DO, "BobbleheadKeyword_DO", 4, "Keyword designating a bobblehead");
    atexit_atonexit(atexit_BobbleheadKeyword_DO);
}

// @f4 0x1429ccff0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_TESObjectREFR {
extern float DEG_1_TESObjectREFR;
extern float real_41700000;
extern float DEG_15_TESObjectREFR;

void init_DEG_15_TESObjectREFR()
{
	DEG_15_TESObjectREFR = real_41700000 * DEG_1_TESObjectREFR;
}
}   // namespace ns_init_DEG_15_TESObjectREFR

// @f4 0x1429cd010  bscore/bscoremath.h:44
namespace ns_init_DEG_1_TESObjectREFR {
extern float DEG_TO_RAD_TESObjectREFR;
extern float DEG_1_TESObjectREFR;

void init_DEG_1_TESObjectREFR()
{
    DEG_1_TESObjectREFR = DEG_TO_RAD_TESObjectREFR;
}
}   // namespace ns_init_DEG_1_TESObjectREFR

// @f4 0x1429cd030  bscore/bscoremath.h:58
namespace ns_init_DEG_360_TESObjectREFR {
extern float DEG_1_TESObjectREFR;
extern float real_43b40000;
extern float DEG_360_TESObjectREFR;

void init_DEG_360_TESObjectREFR()
{
	DEG_360_TESObjectREFR = real_43b40000 * DEG_1_TESObjectREFR;
}
}   // namespace ns_init_DEG_360_TESObjectREFR

// @f4 0x1429cd050  shared/tesforms/world/TESObjectREFR.cpp:508
namespace ns_init_DogmeatCanNotCarryKeyword {
extern unsigned char DogmeatCanNotCarryKeyword[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_DogmeatCanNotCarryKeyword();

void init_DogmeatCanNotCarryKeyword()
{
    BGSDefaultObject_ctor(DogmeatCanNotCarryKeyword, "DogmeatCanNotCarryKeyword_DO", 4, "Don't let Dogmeat carry this object.");
    atexit_atonexit(atexit_DogmeatCanNotCarryKeyword);
}
}   // namespace ns_init_DogmeatCanNotCarryKeyword

// @f4 0x1429cd090  shared/tesforms/world/TESObjectREFR.cpp:509
namespace ns_init_DogmeatCanNotRetrieveKeyword {
extern unsigned char DogmeatCanNotRetrieveKeyword[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_DogmeatCanNotRetrieveKeyword();

void init_DogmeatCanNotRetrieveKeyword()
{
    BGSDefaultObject_ctor(DogmeatCanNotRetrieveKeyword, "DogmeatCanNotRetrieveKeyword_DO", 4, "Don't let Dogmeat retrieve this object.");
    atexit_atonexit(atexit_DogmeatCanNotRetrieveKeyword);
}
}   // namespace ns_init_DogmeatCanNotRetrieveKeyword

// @f4 0x1429cd0d0  shared/tesforms/world/TESObjectREFR.cpp:507
namespace ns_init_DogmeatKeyword {
extern unsigned char DogmeatKeyword[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_DogmeatKeyword();

void init_DogmeatKeyword()
{
    BGSDefaultObject_ctor(DogmeatKeyword, "DogmeatKeyword_DO", 4, "This actor is Dogmeat.");
    atexit_atonexit(atexit_DogmeatKeyword);
}
}   // namespace ns_init_DogmeatKeyword

// @f4 0x1429cd110  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TESObjectREFR[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESObjectREFR()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESObjectREFR, 0);
}

// @f4 0x1429cd120  shared/tesforms/world/TESObjectREFR.cpp:522
extern unsigned char FeaturedItem_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_FeaturedItem_DO();

void init_FeaturedItem_DO()
{
    BGSDefaultObject_ctor(FeaturedItem_DO, "FeaturedItem_DO", 4, "Keyword to indicate a reference is a featured item, triggering the inspect menu the first time the player activates it.");
    atexit_atonexit(atexit_FeaturedItem_DO);
}

// @f4 0x1429cd160  shared/tesforms/world/TESObjectREFR.cpp:324
namespace ns_init_FlightAvoidAreaObjDO {
extern unsigned char FlightAvoidAreaObjDO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_FlightAvoidAreaObjDO();

void init_FlightAvoidAreaObjDO()
{
    BGSDefaultObject_ctor(FlightAvoidAreaObjDO, "FlightAvoidAreaObj_DO", 0x1b, "Activator whose primitive should be used as a flight avoidance area.");
    atexit_atonexit(atexit_FlightAvoidAreaObjDO);
}
}   // namespace ns_init_FlightAvoidAreaObjDO

// @f4 0x1429cd1a0  shared/tesforms/world/TESObjectREFR.cpp:524
namespace ns_init_IsAshPile_DO {
extern unsigned char IsAshPile_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_IsAshPile_DO();

void init_IsAshPile_DO()
{
    BGSDefaultObject_ctor(IsAshPile_DO, "IsAshPile_DO", 4, "Keyword on base object to indicate a reference is an AshPile.");
    atexit_atonexit(atexit_IsAshPile_DO);
}
}   // namespace ns_init_IsAshPile_DO

// @f4 0x1429cd1e0  shared/tesforms/world/TESObjectREFR.cpp:322
namespace ns_init_LODLinkDO {
extern unsigned char LODLinkDO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_LODLinkDO();

void init_LODLinkDO()
{
    BGSDefaultObject_ctor(LODLinkDO, "LODLinkDO", 4, "Multiref LOD Object");
    atexit_atonexit(atexit_LODLinkDO);
}
}   // namespace ns_init_LODLinkDO

// @f4 0x1429cd220  shared/tesforms/world/TESObjectREFR.cpp:504
namespace ns_init_LegendaryNPCKeyword {
extern unsigned char LegendaryNPCKeyword[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_LegendaryNPCKeyword();

void init_LegendaryNPCKeyword()
{
    BGSDefaultObject_ctor(LegendaryNPCKeyword, "LegendaryNPCKeyword_DO", 4, "This NPC is Legendary.");
    atexit_atonexit(atexit_LegendaryNPCKeyword);
}
}   // namespace ns_init_LegendaryNPCKeyword

// @f4 0x1429cd260  shared/tesforms/world/TESObjectREFR.cpp:510
namespace ns_init_MustPersistKeyword {
extern unsigned char MustPersistKeyword[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_MustPersistKeyword();

void init_MustPersistKeyword()
{
    BGSDefaultObject_ctor(MustPersistKeyword, "MustPersistKeyword_DO", 4, "Refs to base objects with this keyword will be forced to persist.");
    atexit_atonexit(atexit_MustPersistKeyword);
}
}   // namespace ns_init_MustPersistKeyword

// @f4 0x1429cd2a0  shared/tesforms/world/TESObjectREFR.cpp:511
namespace ns_init_NoLiveDismemberKeyword {
extern unsigned char NoLiveDismemberKeyword[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_NoLiveDismemberKeyword();

void init_NoLiveDismemberKeyword()
{
    BGSDefaultObject_ctor(NoLiveDismemberKeyword, "NoLiveDismemberKeyword_DO", 4, "This actor cannot be dismembered while alive regardless of race setting.");
    atexit_atonexit(atexit_NoLiveDismemberKeyword);
}
}   // namespace ns_init_NoLiveDismemberKeyword

// @f4 0x1429cd2e0  shared/tesforms/world/TESObjectREFR.cpp:505
namespace ns_init_PersistAllLocation {
extern unsigned char PersistAllLocation[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PersistAllLocation();

void init_PersistAllLocation()
{
    BGSDefaultObject_ctor(PersistAllLocation, "PersistAllLocation_DO", 0x6b, "All actors tagged to persist in this location will be flagged as persistent and thus persist in all locations. Should be used only for actors that travle from one location to another.");
    atexit_atonexit(atexit_PersistAllLocation);
}
}   // namespace ns_init_PersistAllLocation

// @f4 0x1429cd320  shared/tesforms/world/TESObjectREFR.cpp:10404
extern int RefActivateLock_uiLockCount;

void init_RefActivateLock()
{
    RefActivateLock_uiLockCount = 0;
}

// @f4 0x1429cd330  shared/tesforms/world/TESObjectREFR.cpp:14767
extern int RefrAudioUtils_RefrLoopLock_uiLockCount;

void init_RefrAudioUtils_RefrLoopLock()
{
    RefrAudioUtils_RefrLoopLock_uiLockCount = 0;
}

// @f4 0x1429cd340  shared/tesforms/world/TESObjectREFR.cpp:14768
namespace ns_init_RefrAudioUtils_RefrLoopingSoundMap {
void atexit_RefrAudioUtils_RefrLoopingSoundMap();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_RefrAudioUtils_RefrLoopingSoundMap()
{
    atexit_atonexit(atexit_RefrAudioUtils_RefrLoopingSoundMap);
}
}   // namespace ns_init_RefrAudioUtils_RefrLoopingSoundMap

// @f4 0x1429cd350  shared/tesforms/world/TESObjectREFR.cpp:506
namespace ns_init_VirtualLocation {
extern unsigned char VirtualLocation[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_VirtualLocation();

void init_VirtualLocation()
{
    BGSDefaultObject_ctor(VirtualLocation, "VirtualLocation_DO", 0x6b, "Actors tagged to this location do not need to actually be inside it in the editor. Should be used for actors we need to be able to find for radiant story but which do not otherwise have a specific location.");
    atexit_atonexit(atexit_VirtualLocation);
}
}   // namespace ns_init_VirtualLocation

// @f4 0x1429cd390  shared/tesforms/world/TESObjectREFR.cpp:515
namespace ns_init_WNPC_Caravan_KW {
extern unsigned char WNPC_Caravan_KW[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WNPC_Caravan_KW();

void init_WNPC_Caravan_KW()
{
    BGSDefaultObject_ctor(WNPC_Caravan_KW, "WNPC_Caravan_KW", 4, "This actor is may be told to lead a caravan during workshop mode.");
    atexit_atonexit(atexit_WNPC_Caravan_KW);
}
}   // namespace ns_init_WNPC_Caravan_KW

// @f4 0x1429cd3d0  shared/tesforms/world/TESObjectREFR.cpp:514
namespace ns_init_WNPC_Command_KW {
extern unsigned char WNPC_Command_KW[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WNPC_Command_KW();

void init_WNPC_Command_KW()
{
    BGSDefaultObject_ctor(WNPC_Command_KW, "WNPC_Command_DO", 4, "This actor is may be commanded during workshop mode.");
    atexit_atonexit(atexit_WNPC_Command_KW);
}
}   // namespace ns_init_WNPC_Command_KW

// @f4 0x1429cd410  shared/tesforms/world/TESObjectREFR.cpp:516
namespace ns_init_WNPC_Move_KW {
extern unsigned char WNPC_Move_KW[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WNPC_Move_KW();

void init_WNPC_Move_KW()
{
    BGSDefaultObject_ctor(WNPC_Move_KW, "WNPC_Move_KW", 4, "This actor is may be told to move between settlements during workshop mode.");
    atexit_atonexit(atexit_WNPC_Move_KW);
}
}   // namespace ns_init_WNPC_Move_KW

// @f4 0x1429cd450  shared/tesforms/world/TESObjectREFR.cpp:513
namespace ns_init_WorkShopObject_DO {
extern unsigned char WorkShopObject_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorkShopObject_DO();

void init_WorkShopObject_DO()
{
    BGSDefaultObject_ctor(WorkShopObject_DO, "WorkShopObject_DO", 4, "Keyword used to flag a ref that an actor can use in workshop command mode");
    atexit_atonexit(atexit_WorkShopObject_DO);
}
}   // namespace ns_init_WorkShopObject_DO

// @f4 0x1429cd490  shared/tesforms/world/TESObjectREFR.cpp:517
extern unsigned char WorkshopAssignCaravan_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorkshopAssignCaravan_DO();

void init_WorkshopAssignCaravan_DO()
{
    BGSDefaultObject_ctor(WorkshopAssignCaravan_DO, "WorkshopAssignCaravan_DO", 4, "Keyword passed to script to signify that we want to assign a caravan to a location.");
    atexit_atonexit(atexit_WorkshopAssignCaravan_DO);
}

// @f4 0x1429cd4d0  shared/tesforms/world/TESObjectREFR.cpp:518
namespace ns_init_WorkshopAssignHome_DO {
extern unsigned char WorkshopAssignHome_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorkshopAssignHome_DO();

void init_WorkshopAssignHome_DO()
{
    BGSDefaultObject_ctor(WorkshopAssignHome_DO, "WorkshopAssignHome_DO", 4, "Keyword passed to script to signify that we want to set a new home for a WNPC to a location.");
    atexit_atonexit(atexit_WorkshopAssignHome_DO);
}
}   // namespace ns_init_WorkshopAssignHome_DO

// @f4 0x1429cd510  shared/tesforms/world/TESObjectREFR.cpp:520
namespace ns_init_WorkshopLocalLeaderPerk_DO {
extern unsigned char WorkshopLocalLeaderPerk_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorkshopLocalLeaderPerk_DO();

void init_WorkshopLocalLeaderPerk_DO()
{
    BGSDefaultObject_ctor(WorkshopLocalLeaderPerk_DO, "WorkshopLocalLeaderPerk_DO", 0x5f, "Perk that enables/disables certain workshop functionalities.");
    atexit_atonexit(atexit_WorkshopLocalLeaderPerk_DO);
}
}   // namespace ns_init_WorkshopLocalLeaderPerk_DO

// @f4 0x1429cd550  shared/tesforms/world/TESObjectREFR.cpp:502
namespace ns_init_bDogmeatDropNonCarryItem {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char bDogmeatDropNonCarryItem[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_bDogmeatDropNonCarryItem();
int atexit_atonexit(void (*callback)());

// src: string bDogmeatDropNonCarryItem; registers the game setting and its exit handler.
int RegisterBDogmeatDropNonCarryItem() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(bDogmeatDropNonCarryItem);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_bDogmeatDropNonCarryItem);
}
}   // namespace ns_init_bDogmeatDropNonCarryItem

// @f4 0x1429cd6d0  shared/tesforms/world/TESObjectREFR.cpp:382
namespace ns_init_cWaterfallCollisionNodeName {
class BSFixedString;

extern BSFixedString cWaterfallCollisionNodeName;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_cWaterfallCollisionNodeName();
extern int atexit_atonexit(void (*cleanup)());

void init_cWaterfallCollisionNodeName()
{
    BSFixedString_ctor_char(&cWaterfallCollisionNodeName, "WaterfallCollisionNode");
    atexit_atonexit(atexit_cWaterfallCollisionNodeName);
}
}   // namespace ns_init_cWaterfallCollisionNodeName

// @f4 0x1429cd700  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESObjectREFR {
extern float fHk2BSScaleSC_TESObjectREFR;
extern float fBS2HkScaleSC_TESObjectREFR;

float init_bhkConvert_fBS2HkScaleSC_TESObjectREFR()
{
    fBS2HkScaleSC_TESObjectREFR = 1.0f / fHk2BSScaleSC_TESObjectREFR;
    return 1.0f / fHk2BSScaleSC_TESObjectREFR;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESObjectREFR

// @f4 0x1429cd720  shared/tesforms/world/TESObjectREFR.cpp:497
namespace ns_init_fDefaultWaterfallCurrentVelocity {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting fDefaultWaterfallCurrentVelocity;
void DestroyINISetting_fDefaultWaterfallCurrentVelocity_HAVOK();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fDefaultWaterfallCurrentVelocity:HAVOK"
void InitINISetting_fDefaultWaterfallCurrentVelocity_HAVOK()
{
    INISettingCollection::Register(&fDefaultWaterfallCurrentVelocity, 6.0f);
    atexit_atonexit(DestroyINISetting_fDefaultWaterfallCurrentVelocity_HAVOK);
}
}   // namespace ns_init_fDefaultWaterfallCurrentVelocity

// @f4 0x1429cd8e0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESObjectREFR {
extern float DEG_15_TESObjectREFR;
extern float fMaxAngleToConsiderForwardC_TESObjectREFR;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESObjectREFR()
{
    fMaxAngleToConsiderForwardC_TESObjectREFR = DEG_15_TESObjectREFR;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESObjectREFR

// @f4 0x1429cd900  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESObjectREFR {
extern float DEG_15_TESObjectREFR;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESObjectREFR;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESObjectREFR()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESObjectREFR = DEG_15_TESObjectREFR;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESObjectREFR

// @f4 0x1429cded0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_TESObjectREFR {
extern float DEG_1_TESObjectREFR;
extern float fSmallAngleS_TESObjectREFR;

void init_Movement_Constants_fSmallAngleS_TESObjectREFR()
{
    fSmallAngleS_TESObjectREFR = DEG_1_TESObjectREFR;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESObjectREFR

// @f4 0x1429cdef0  bspathfinding/MovementDefines.h:208
extern float DEG_1_TESObjectREFR;
extern float fSmallAngleSpeedS_TESObjectREFR;

void init_Movement_Constants_fSmallAngleSpeedS_TESObjectREFR()
{
    fSmallAngleSpeedS_TESObjectREFR = DEG_1_TESObjectREFR;
}

// @f4 0x1429cdf10  shared/tesforms/world/TESObjectREFR.cpp:380
namespace ns_init_sReferenceFactory {
class TESObjectREFRFactory;
extern TESObjectREFRFactory sReferenceFactory;

void IFormFactory_RegisterFormFactory(uint8_t formType, TESObjectREFRFactory* factory);
void atexit_sReferenceFactory();
int atexit_atonexit(void (*callback)());

// src: RTTI (factory type identified by its cleanup routine); reasoned registration name.
void RegisterReferenceFormFactory()
{
    const uint8_t referenceFormType = 0x40;
    IFormFactory_RegisterFormFactory(referenceFormType, &sReferenceFactory);
    atexit_atonexit(atexit_sReferenceFactory);
}
}   // namespace ns_init_sReferenceFactory

// @f4 0x1429cdf40  shared/tesforms/world/TESObjectREFR.cpp:384
namespace ns_init_uiDefaultReferenceSoundFadeTimeMS {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting uiDefaultReferenceSoundFadeTimeMS;   // INISetting "uiDefaultReferenceSoundFadeTimeMS:Audio"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_uiDefaultReferenceSoundFadeTimeMS();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uiDefaultReferenceSoundFadeTimeMS:Audio": registers it with the INISettingCollection.
// src: STRING "uiDefaultReferenceSoundFadeTimeMS:Audio" (the key of the setting at uiDefaultReferenceSoundFadeTimeMS)
void InitINISetting_uiDefaultReferenceSoundFadeTimeMS_Audio()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&uiDefaultReferenceSoundFadeTimeMS);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_uiDefaultReferenceSoundFadeTimeMS);
}
}   // namespace ns_init_uiDefaultReferenceSoundFadeTimeMS

// @f4 0x1429cdfa0  shared/tesforms/world/TESObjectREFR.cpp:385
namespace ns_init_uiParentedMarkerSoundFadeTimeMS {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting uiParentedMarkerSoundFadeTimeMS;   // INISetting "uiParentedMarkerSoundFadeTimeMS:Audio"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_uiParentedMarkerSoundFadeTimeMS();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uiParentedMarkerSoundFadeTimeMS:Audio": registers it with the INISettingCollection.
// src: STRING "uiParentedMarkerSoundFadeTimeMS:Audio" (the key of the setting at uiParentedMarkerSoundFadeTimeMS)
void InitINISetting_uiParentedMarkerSoundFadeTimeMS_Audio()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&uiParentedMarkerSoundFadeTimeMS);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_uiParentedMarkerSoundFadeTimeMS);
}
}   // namespace ns_init_uiParentedMarkerSoundFadeTimeMS

// @f4 0x1429ce000  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_TESObjectREFR {
extern "C" float fBS2HkScaleSC_TESObjectREFR;
extern "C" float vBS2HkScaleSC_TESObjectREFR;
extern "C" float vBS2HkScaleSC_m128_f32_1_TESObjectREFR;
extern "C" float vBS2HkScaleSC_m128_f32_2_TESObjectREFR;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_TESObjectREFR()
{
    float v = fBS2HkScaleSC_TESObjectREFR;
    vBS2HkScaleSC_TESObjectREFR = v;
    vBS2HkScaleSC_m128_f32_1_TESObjectREFR = v;
    vBS2HkScaleSC_m128_f32_2_TESObjectREFR = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TESObjectREFR

// @f4 0x1429ce030  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_TESObjectREFR {
extern "C" float fHk2BSScaleSC_TESObjectREFR;
extern "C" float vHk2BSScaleSC_TESObjectREFR;
extern "C" float vHk2BSScaleSC_m128_f32_1_TESObjectREFR;
extern "C" float vHk2BSScaleSC_m128_f32_2_TESObjectREFR;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_TESObjectREFR()
{
    float v = fHk2BSScaleSC_TESObjectREFR;
    vHk2BSScaleSC_TESObjectREFR = v;
    vHk2BSScaleSC_m128_f32_1_TESObjectREFR = v;
    vHk2BSScaleSC_m128_f32_2_TESObjectREFR = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TESObjectREFR

// @f4 0x142b698d0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectREFR {

// A reference-counted object with a virtual "delete this" at vtable slot 1.
struct NiRefObject {
    virtual void Unused00();
    virtual void DeleteThis();
    uint32_t m_uiRefCount;
};

extern HandleEntry BSTSingletonSDMBase_pinstanceS_Pathing[];

// Releases every object still held by the global handle table.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectREFR()
{
    int i = 0x1FFFFF;
    HandleEntry* slot = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i)
    {
        --slot;
        NiRefObject* object = (NiRefObject*)slot->object;
        if (object && ((uint32_t)_InterlockedDecrement((long*)&object->m_uiRefCount) & 0x3FF) == 0)
            object->DeleteThis();
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectREFR

// @f4 0x142b69930
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectREFR {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectREFR()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectREFR

// @f4 0x142b69940
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESObjectREFR {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESObjectREFR()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESObjectREFR

// @f4 0x142b69950
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectREFR()
{
}

// @f4 0x142b69960
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TESObjectREFR {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TESObjectREFR()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TESObjectREFR

// @f4 0x142b69970
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectREFR {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectREFR()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectREFR

// @f4 0x142b69980
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESObjectREFR {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESObjectREFR()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESObjectREFR

// @f4 0x142b69990
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TESObjectREFR {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TESObjectREFR()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TESObjectREFR

// @f4 0x142b699a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TESObjectREFR {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TESObjectREFR()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TESObjectREFR

// @f4 0x142b699b0
namespace ns_atexit_TESObjectREFR_bPrimitivesOn {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bPrimitivesOn".
extern SettingT<INISettingCollection> TESObjectREFR_bPrimitivesOn;

// Exit-time destructor of the INI setting "bPrimitivesOn".  src: STRING "bPrimitivesOn" (the setting's key)
void DestroyINISetting_bPrimitivesOn()
{
    TESObjectREFR_bPrimitivesOn.~SettingT();
}
}   // namespace ns_atexit_TESObjectREFR_bPrimitivesOn

// @f4 0x142b699f0
namespace ns_atexit_CurrentPlaneCollector_cCurrentPlaneID {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CurrentPlaneCollector_cCurrentPlaneID;
void BSFixedString_dtor(void *object);

void atexit_CurrentPlaneCollector_cCurrentPlaneID() { BSFixedString_dtor(&CurrentPlaneCollector_cCurrentPlaneID); }
}   // namespace ns_atexit_CurrentPlaneCollector_cCurrentPlaneID

// @f4 0x142b69a00
namespace ns_atexit_ActivationBlockedKeywordObject {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ActivationBlockedKeywordObject;
void BGSDefaultObject_dtor(void *object);

void atexit_ActivationBlockedKeywordObject() { BGSDefaultObject_dtor(&ActivationBlockedKeywordObject); }
}   // namespace ns_atexit_ActivationBlockedKeywordObject

// @f4 0x142b69a10
extern "C" void* NiTMap_vftable;
extern "C" void* NiTMapBase_vftable_DFALL;
extern "C" void* anonymous_namespace_SAttach_QAttachMap_AttachMap;
extern "C" void* AttachMap_m_ppkHashTable;
extern "C" void NiTMapBase_RemoveAll_TESObjectREFR(void* self);
extern "C" void NiFree_NiMemoryDefines(void* self);

extern "C" void atexit_anonymous_namespace_SAttach_QAttachMap_AttachMap()
{
    anonymous_namespace_SAttach_QAttachMap_AttachMap = &NiTMap_vftable;
    NiTMapBase_RemoveAll_TESObjectREFR(&anonymous_namespace_SAttach_QAttachMap_AttachMap);
    anonymous_namespace_SAttach_QAttachMap_AttachMap = &NiTMapBase_vftable_DFALL;
    NiTMapBase_RemoveAll_TESObjectREFR(&anonymous_namespace_SAttach_QAttachMap_AttachMap);
    NiFree_NiMemoryDefines(AttachMap_m_ppkHashTable);
}

// @f4 0x142b69a60
namespace ns_atexit_BobbleheadKeyword_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BobbleheadKeyword_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_BobbleheadKeyword_DO() { BGSDefaultObject_dtor(&BobbleheadKeyword_DO); }
}   // namespace ns_atexit_BobbleheadKeyword_DO

// @f4 0x142b69a70
namespace ns_atexit_DogmeatCanNotCarryKeyword {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DogmeatCanNotCarryKeyword;
void BGSDefaultObject_dtor(void *object);

void atexit_DogmeatCanNotCarryKeyword() { BGSDefaultObject_dtor(&DogmeatCanNotCarryKeyword); }
}   // namespace ns_atexit_DogmeatCanNotCarryKeyword

// @f4 0x142b69a80
namespace ns_atexit_DogmeatCanNotRetrieveKeyword {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DogmeatCanNotRetrieveKeyword;
void BGSDefaultObject_dtor(void *object);

void atexit_DogmeatCanNotRetrieveKeyword() { BGSDefaultObject_dtor(&DogmeatCanNotRetrieveKeyword); }
}   // namespace ns_atexit_DogmeatCanNotRetrieveKeyword

// @f4 0x142b69a90
namespace ns_atexit_DogmeatKeyword {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DogmeatKeyword;
void BGSDefaultObject_dtor(void *object);

void atexit_DogmeatKeyword() { BGSDefaultObject_dtor(&DogmeatKeyword); }
}   // namespace ns_atexit_DogmeatKeyword

// @f4 0x142b69aa0
namespace ns_atexit_FeaturedItem_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FeaturedItem_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_FeaturedItem_DO() { BGSDefaultObject_dtor(&FeaturedItem_DO); }
}   // namespace ns_atexit_FeaturedItem_DO

// @f4 0x142b69ab0
namespace ns_atexit_FlightAvoidAreaObjDO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FlightAvoidAreaObjDO;
void BGSDefaultObject_dtor(void *object);

void atexit_FlightAvoidAreaObjDO() { BGSDefaultObject_dtor(&FlightAvoidAreaObjDO); }
}   // namespace ns_atexit_FlightAvoidAreaObjDO

// @f4 0x142b69ac0
namespace ns_atexit_TESObjectREFR_Load3D_GOBO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char GOBO;
void BSFixedString_dtor(void *object);

void atexit_TESObjectREFR_Load3D_GOBO() { BSFixedString_dtor(&GOBO); }
}   // namespace ns_atexit_TESObjectREFR_Load3D_GOBO

// @f4 0x142b69ad0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IsAshPile_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_IsAshPile_DO() { BGSDefaultObject_dtor(&IsAshPile_DO); }

// @f4 0x142b69ae0
namespace ns_atexit_LODLinkDO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LODLinkDO;
void BGSDefaultObject_dtor(void *object);

void atexit_LODLinkDO() { BGSDefaultObject_dtor(&LODLinkDO); }
}   // namespace ns_atexit_LODLinkDO

// @f4 0x142b69af0
namespace ns_atexit_LegendaryNPCKeyword {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LegendaryNPCKeyword;
void BGSDefaultObject_dtor(void *object);

void atexit_LegendaryNPCKeyword() { BGSDefaultObject_dtor(&LegendaryNPCKeyword); }
}   // namespace ns_atexit_LegendaryNPCKeyword

// @f4 0x142b69b00
namespace ns_atexit_MustPersistKeyword {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MustPersistKeyword;
void BGSDefaultObject_dtor(void *object);

void atexit_MustPersistKeyword() { BGSDefaultObject_dtor(&MustPersistKeyword); }
}   // namespace ns_atexit_MustPersistKeyword

// @f4 0x142b69b10
namespace ns_atexit_NoLiveDismemberKeyword {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char NoLiveDismemberKeyword;
void BGSDefaultObject_dtor(void *object);

void atexit_NoLiveDismemberKeyword() { BGSDefaultObject_dtor(&NoLiveDismemberKeyword); }
}   // namespace ns_atexit_NoLiveDismemberKeyword

// @f4 0x142b69b20
namespace ns_atexit_PersistAllLocation {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PersistAllLocation;
void BGSDefaultObject_dtor(void *object);

void atexit_PersistAllLocation() { BGSDefaultObject_dtor(&PersistAllLocation); }
}   // namespace ns_atexit_PersistAllLocation

// @f4 0x142b69b30
namespace ns_atexit_RefrAudioUtils_RefrLoopingSoundMap {
extern unsigned char RefrAudioUtils_RefrLoopingSoundMap_at_8[];
void BSTScatterTableBase_KillTable_RefrAudioUtils_RefrLoopingSoundEntry(void*, void (*)(), unsigned char);
void BSTScatterTableKernel_dtor_RefrAudioUtils(void*);
void BSTScatterTableKernel_NoOpFunctor_RefrAudioUtils();

void atexit_RefrAudioUtils_RefrLoopingSoundMap()
{
    BSTScatterTableBase_KillTable_RefrAudioUtils_RefrLoopingSoundEntry(RefrAudioUtils_RefrLoopingSoundMap_at_8, BSTScatterTableKernel_NoOpFunctor_RefrAudioUtils, 1);
    BSTScatterTableKernel_dtor_RefrAudioUtils(RefrAudioUtils_RefrLoopingSoundMap_at_8);
}
}   // namespace ns_atexit_RefrAudioUtils_RefrLoopingSoundMap

// @f4 0x142b69b60
namespace ns_atexit_VirtualLocation {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char VirtualLocation;
void BGSDefaultObject_dtor(void *object);

void atexit_VirtualLocation() { BGSDefaultObject_dtor(&VirtualLocation); }
}   // namespace ns_atexit_VirtualLocation

// @f4 0x142b69b70
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WNPC_Caravan_KW;
void BGSDefaultObject_dtor(void *object);

void atexit_WNPC_Caravan_KW() { BGSDefaultObject_dtor(&WNPC_Caravan_KW); }

// @f4 0x142b69b80
namespace ns_atexit_WNPC_Command_KW {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WNPC_Command_KW;
void BGSDefaultObject_dtor(void *object);

void atexit_WNPC_Command_KW() { BGSDefaultObject_dtor(&WNPC_Command_KW); }
}   // namespace ns_atexit_WNPC_Command_KW

// @f4 0x142b69b90
namespace ns_atexit_WNPC_Move_KW {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WNPC_Move_KW;
void BGSDefaultObject_dtor(void *object);

void atexit_WNPC_Move_KW() { BGSDefaultObject_dtor(&WNPC_Move_KW); }
}   // namespace ns_atexit_WNPC_Move_KW

// @f4 0x142b69ba0
namespace ns_atexit_WorkShopObject_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkShopObject_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_WorkShopObject_DO() { BGSDefaultObject_dtor(&WorkShopObject_DO); }
}   // namespace ns_atexit_WorkShopObject_DO

// @f4 0x142b69bb0
namespace ns_atexit_WorkshopAssignCaravan_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopAssignCaravan_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_WorkshopAssignCaravan_DO() { BGSDefaultObject_dtor(&WorkshopAssignCaravan_DO); }
}   // namespace ns_atexit_WorkshopAssignCaravan_DO

// @f4 0x142b69bc0
namespace ns_atexit_WorkshopAssignHome_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopAssignHome_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_WorkshopAssignHome_DO() { BGSDefaultObject_dtor(&WorkshopAssignHome_DO); }
}   // namespace ns_atexit_WorkshopAssignHome_DO

// @f4 0x142b69bd0
namespace ns_atexit_WorkshopLocalLeaderPerk_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopLocalLeaderPerk_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_WorkshopLocalLeaderPerk_DO() { BGSDefaultObject_dtor(&WorkshopLocalLeaderPerk_DO); }
}   // namespace ns_atexit_WorkshopLocalLeaderPerk_DO

// @f4 0x142b69be0
namespace ns_atexit_bDogmeatDropNonCarryItem {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "bDogmeatDropNonCarryItem" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *bDogmeatDropNonCarryItem;

void SettingDestructor_bDogmeatDropNonCarryItem()
{
    bDogmeatDropNonCarryItem = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&bDogmeatDropNonCarryItem);

    Setting_dtor(&bDogmeatDropNonCarryItem);
}
}   // namespace ns_atexit_bDogmeatDropNonCarryItem

// @f4 0x142b69ce0
namespace ns_atexit_cWaterfallCollisionNodeName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char cWaterfallCollisionNodeName;
void BSFixedString_dtor(void *object);

void atexit_cWaterfallCollisionNodeName() { BSFixedString_dtor(&cWaterfallCollisionNodeName); }
}   // namespace ns_atexit_cWaterfallCollisionNodeName

// @f4 0x142b69cf0
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_Activation(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_TESObjectREFR;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_TESObjectREFR;
extern ElementArray evtSource_pSinksA_pBuffer_TESObjectREFR;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_Activation(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_Activation_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_TESObjectREFR);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_TESObjectREFR);
    DestroyArray(&evtSource_pSinksA_pBuffer_TESObjectREFR);
}

// @f4 0x142b69de0
namespace ns_atexit_fDefaultWaterfallCurrentVelocity {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fDefaultWaterfallCurrentVelocity:HAVOK".
extern SettingT<INISettingCollection> fDefaultWaterfallCurrentVelocity;

// Exit-time destructor of the INI setting "fDefaultWaterfallCurrentVelocity:HAVOK".  src: STRING "fDefaultWaterfallCurrentVelocity:HAVOK" (the setting's key)
void DestroyINISetting_fDefaultWaterfallCurrentVelocity_HAVOK()
{
    fDefaultWaterfallCurrentVelocity.~SettingT();
}
}   // namespace ns_atexit_fDefaultWaterfallCurrentVelocity

// @f4 0x142b6a220
extern const unsigned char TESObjectREFRFactory_vftable[];
extern unsigned __int64 sReferenceFactory;

void __cdecl IFormFactory_UnregisterFormFactory(unsigned __int8 flag);
void __fastcall IFormFactory_dtor(unsigned __int64* obj);

// Dynamic atexit destructor for sReferenceFactory // src: PDB 1.10.155
void __cdecl atexit_sReferenceFactory(void)
{
	sReferenceFactory = (unsigned __int64)TESObjectREFRFactory_vftable;
	IFormFactory_UnregisterFormFactory(0x40);
	IFormFactory_dtor(&sReferenceFactory);
}

// @f4 0x142b6a250
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed
struct Shared {
    long references;  // 00
};
extern Shared* spanim_TESObjectREFR;
void BipedAnim_dtor(Shared* object);

// Drops the reference held at 0x1459d7570; on the last one destroys the object (BipedAnim_dtor) and frees it on the engine heap.
void atexit_TESObjectREFR_GetBiped_spanim()
{
    Shared* object = spanim_TESObjectREFR;
    if (object && _InterlockedDecrement(&object->references) == 0) {
        BipedAnim_dtor(object);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
}

// @f4 0x142b6a2b0
namespace ns_atexit_TESObjectREFR_LoadControllerManager_tempNameSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char tempNameSC;
void BSFixedString_dtor(void *object);

void atexit_TESObjectREFR_LoadControllerManager_tempNameSC() { BSFixedString_dtor(&tempNameSC); }
}   // namespace ns_atexit_TESObjectREFR_LoadControllerManager_tempNameSC

// @f4 0x142b6a2c0
namespace ns_atexit_uiDefaultReferenceSoundFadeTimeMS {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "uiDefaultReferenceSoundFadeTimeMS:Audio".
extern SettingT<INISettingCollection> uiDefaultReferenceSoundFadeTimeMS;

// Exit-time destructor of the INI setting "uiDefaultReferenceSoundFadeTimeMS:Audio".  src: STRING "uiDefaultReferenceSoundFadeTimeMS:Audio" (the setting's key)
void DestroyINISetting_uiDefaultReferenceSoundFadeTimeMS_Audio()
{
    uiDefaultReferenceSoundFadeTimeMS.~SettingT();
}
}   // namespace ns_atexit_uiDefaultReferenceSoundFadeTimeMS

// @f4 0x142b6a300
namespace ns_atexit_uiParentedMarkerSoundFadeTimeMS {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "uiParentedMarkerSoundFadeTimeMS:Audio".
extern SettingT<INISettingCollection> uiParentedMarkerSoundFadeTimeMS;

// Exit-time destructor of the INI setting "uiParentedMarkerSoundFadeTimeMS:Audio".  src: STRING "uiParentedMarkerSoundFadeTimeMS:Audio" (the setting's key)
void DestroyINISetting_uiParentedMarkerSoundFadeTimeMS_Audio()
{
    uiParentedMarkerSoundFadeTimeMS.~SettingT();
}
}   // namespace ns_atexit_uiParentedMarkerSoundFadeTimeMS
