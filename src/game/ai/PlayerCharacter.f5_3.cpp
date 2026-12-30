// Functions of game/ai/PlayerCharacter in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <math.h>
#include <xmmintrin.h>
#include "shared/XMMATRIX.h"
#include "AIProcess.h"
#include "Actor.h"
#include "shared/BSAudioManager.h"
#include "MagicTarget.h"
#include "shared/ProcessLists.h"
#include "TESObjectREFR.h"
#include "shared/BGSEquipIndex.h"
#include "types/BGSEncounterZone.h"
#include "types/BGSTerrainManager.h"
#include "types/BSCullingProcess.h"
#include "types/DynamicNavmesh.h"
#include "types/ImageSpaceManager.h"
#include "types/MoviePlayer.h"
#include "types/ImageSpaceBaseData.h"
#include "enums/EffectArchetypes.h"
#include "enums/IO_TASK_PRIORITY.h"

// @f4 0x140ebc6c0  game/ai/PlayerCharacter.cpp:2041
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("V16")
#pragma push_macro("V4")
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class IOManager;
class NiCamera;
class NiDirectionalLight;
class PlayerCamera;
class PlayerCharacter;
class PlayerControls;
class ShadowSceneNode;
class Sky;
class TES;
class TESObjectCELL;
class TESWorldSpace;
class bhkWorld;
class hknpBSWorld;
class hknpWorld;

#define V4(n) virtual void n##a(); virtual void n##b(); virtual void n##c(); virtual void n##d();
#define V16(n) V4(n##a) V4(n##b) V4(n##c) V4(n##d)

// The per-thread memory context of the allocator, and the flag that says the thread already holds the world lock.
extern __declspec(thread) unsigned int etMemContextS;
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// Tags allocations made in its scope.
struct MemoryContextScope {
    unsigned int uiPrevious;
    MemoryContextScope(unsigned int auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
};

extern void hknpBSWorld_markForWrite(hknpBSWorld const* self); // hknpBSWorld::markForWrite
extern void hknpBSWorld_unmarkForRead(hknpBSWorld const* self); // hknpBSWorld::unmarkForRead
extern void hknpBSWorld_unmarkForWrite(hknpBSWorld const* self); // hknpBSWorld::unmarkForWrite

// Holds the physics world for writing unless the thread already has it.
struct WorldLock {
    enum Mode { Read, Write, None };
    hknpBSWorld* pWorld;
    Mode eMode;
    WorldLock(hknpBSWorld* apWorld) : pWorld(apWorld), eMode(Write)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            if (pWorld)
                hknpBSWorld_markForWrite(pWorld);
        } else {
            pWorld = 0;
            eMode = None;
        }
    }
    ~WorldLock()
    {
        if (pWorld) {
            if (eMode == Read)
                hknpBSWorld_unmarkForRead(pWorld);
            else
                hknpBSWorld_unmarkForWrite(pWorld);
        }
    }
};

extern void DirectX_XMScalarSinCos(float* pSin, float* pCos, float Value); // DirectX::XMScalarSinCos
extern const __m128 DirectX_g_XMNegateX; // (-1, 1, 1, 1)
extern const __m128 DirectX_g_XMIdentityR2; // row 2 of the identity
extern const __m128 DirectX_g_XMIdentityR0; // row 0 of the identity
extern const __m128 DirectX_g_XMNegateY; // (1, -1, 1, 1)

inline XMMATRIX XMMatrixRotationZ(float Angle)
{
    float SinAngle;
    float CosAngle;
    DirectX_XMScalarSinCos(&SinAngle, &CosAngle, Angle);
    __m128 vSin = _mm_set_ss(SinAngle);
    __m128 vCos = _mm_set_ss(CosAngle);
    vCos = _mm_unpacklo_ps(vCos, vSin);
    XMMATRIX M;
    M.r[0] = vCos;
    vCos = _mm_shuffle_ps(vCos, vCos, _MM_SHUFFLE(3, 2, 0, 1));
    vCos = _mm_mul_ps(vCos, DirectX_g_XMNegateX);
    M.r[1] = vCos;
    M.r[2] = DirectX_g_XMIdentityR2;
    M.r[3] = _mm_set_ps(1, 0, 0, 0);
    return M;
}

inline XMMATRIX XMMatrixRotationX(float Angle)
{
    float SinAngle;
    float CosAngle;
    DirectX_XMScalarSinCos(&SinAngle, &CosAngle, Angle);
    __m128 vSin = _mm_set_ss(SinAngle);
    __m128 vCos = _mm_set_ss(CosAngle);
    vCos = _mm_shuffle_ps(vCos, vSin, _MM_SHUFFLE(3, 0, 0, 3));
    XMMATRIX M;
    M.r[0] = DirectX_g_XMIdentityR0;
    M.r[1] = vCos;
    vCos = _mm_shuffle_ps(vCos, vCos, _MM_SHUFFLE(3, 1, 2, 0));
    vCos = _mm_mul_ps(vCos, DirectX_g_XMNegateY);
    M.r[2] = vCos;
    M.r[3] = _mm_set_ps(1, 0, 0, 0);
    return M;
}

struct NiPoint4 {
    float x;
    float y;
    float z;
    float w;
    NiPoint4& operator=(const NiPoint4& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        w = arOther.w;
        return *this;
    }
};

inline void XMStoreFloat3x4A(NiPoint4* pDestination, const XMMATRIX& M)
{
    _mm_store_ps(&pDestination[0].x, M.r[0]);
    _mm_store_ps(&pDestination[1].x, M.r[1]);
    _mm_store_ps(&pDestination[2].x, M.r[2]);
}

class __declspec(align(16)) NiMatrix3 {
public:
    NiPoint4 entry[3];

    void MakeZRotation(float afAngle) { XMStoreFloat3x4A(entry, XMMatrixRotationZ(-afAngle)); }
    void MakeXRotation(float afAngle) { XMStoreFloat3x4A(entry, XMMatrixRotationX(-afAngle)); }
};

class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    long m_uiRefCount;
    char pad0C[0x24];
    NiMatrix3 kLocalRotate;       // 0x30
};

struct NiUpdateData {
    explicit NiUpdateData(float afTime) : fTime(afTime), pCamera(0), uiFlags(1), uiRenderObjects(0) {}
    float fTime;                  // 0x00
    NiCamera* pCamera;            // 0x08
    unsigned __int64 uiFlags;     // 0x10
    unsigned int uiRenderObjects; // 0x18
};


struct CameraOwner {
    char pad00[0x140];
    NiCamera* pCamera;
};

struct GameState {
    char pad00[0x360];
    unsigned int uiFlags;
    bool QLoading() const { return ((uiFlags >> 1) & 1) != 0; }
};

struct LOADED_REF_DATA {
    char pad00[0x18];
    float fRelevantWaterHeight;
};

class TESObjectCELL {
public:
    bool IsInterior() const { return (cellFlags & 1) != 0; }
    bool QAllowsFollowers() const { return ((formFlags >> 4) & 1) != 0; }
    char pad00[0x10];
    unsigned int formFlags;       // 0x10
    char pad14[0x2c];
    unsigned char cellFlags;      // 0x40
    char pad41[0x87];
    TESWorldSpace* pWorldSpace;   // 0xc8
};

struct bhkWorldData {
    char pad00[0x60];
    hknpBSWorld* pWorld;
};

struct SkyData {
    char pad00[0x394];
    unsigned int uiFlags;
};

// Callee declarations. Where a first parameter or a return type departs from the PDB it is a layout-equal stand-in and
// the listing passes the same pointer either way: the player (r14, or the player global) goes to the Actor and
// TESObjectREFR members as PlayerCharacter*; the magic target is this+0x110 passed as a plain pointer; Sky::GetInstance
// returns the stand-in whose flags word the listing ors at +0x394; GetbhkWorld returns the stand-in whose +0x60 is the
// physics world; commitAddBodies takes that same world pointer; BGSTerrainManager::Update takes its update type by
// const reference (the listing passes the address of a stack slot holding 2). TES_SetWorldSpace is not in the PDB mapping
// and is declared from its call site (rcx TES, rdx the cell's world space, r8b 1).
extern void PlayerControls_SetupHeldStatesForForceRelease(PlayerControls* self); // PlayerControls::SetupHeldStatesForForceRelease
extern void PlayerControls_ForceReleaseHeldStateHandlers(PlayerControls* self); // PlayerControls::ForceReleaseHeldStateHandlers
extern void Actor_StopAttack(PlayerCharacter* self, BGSEquipIndex aEquipIndex); // Actor::StopAttack
extern bool BSPrecomputedVisibility_MultiCellVisibilityData_IsPointInBounds(void* self, NiPoint3 const& arPosition, float aBuffer); // MultiCellVisibilityData::IsPointInBounds
extern void BSPrecomputedVisibility_MultiCellVisibilityData_ClearCurrentVisibilityData(void* self); // MultiCellVisibilityData::ClearCurrentVisibilityData
extern void MagicTarget_Dispel_EffectArchetypes(void* self, int aeID, Actor* apCaster); // MagicTarget::Dispel
extern void ProcessLists_RemoveDetectionEventsOnActors(ProcessLists* self); // ProcessLists::RemoveDetectionEventsOnActors
extern void DynamicNavmesh_ForceUpdate(DynamicNavmesh* self); // DynamicNavmesh::ForceUpdate
extern SkyData* Sky_GetInstance(); // Sky::GetInstance
extern TESWorldSpace* TESObjectREFR_GetWorldSpace(PlayerCharacter const* self); // TESObjectREFR::GetWorldSpace
extern void TESWorldSpace_AdjustMapMarkerCoord(TESWorldSpace* self, NiPoint3& aMapCoord, bool abInverse); // TESWorldSpace::AdjustMapMarkerCoord
extern BGSEncounterZone* TESObjectCELL_GetEncounterZone(TESObjectCELL const* self); // TESObjectCELL::GetEncounterZone
extern void SetZoneAttachDetachTimes(BGSEncounterZone* apNewZone); // SetZoneAttachDetachTimes
extern bool MoviePlayer_GetPlayingSequence(MoviePlayer* self); // MoviePlayer::GetPlayingSequence
extern void TESObjectCELL_RemoveReference(TESObjectCELL* self, PlayerCharacter* apRef); // TESObjectCELL::RemoveReference
extern void Actor_SetRotation(PlayerCharacter* self, NiPoint3 const& arRot); // Actor::SetRotation
extern BSAudioManager& BSAudioManager_QInstance(); // BSAudioManager::QPlatformInstance
extern void BSAudioManager_PositionListener(BSAudioManager* self, NiPoint3 const& arNewPosition); // BSAudioManager::PositionListener
extern void BSAudioManager_OrientListener(BSAudioManager* self, NiPoint3 const& arFront, NiPoint3 const& arTop); // BSAudioManager::OrientListener
extern void Main_ResetTextureUpdate(); // Main::ResetTextureUpdate
extern void Main_DoBeforeNewOrLoad(); // Main::DoBeforeNewOrLoad
extern void AIProcess_ClearCachedPathingLocation(AIProcess* self); // AIProcess::ClearCachedPathingLocation
extern void TESObjectREFR_SetParentCell(PlayerCharacter* self, TESObjectCELL* apCell); // TESObjectREFR::SetParentCell
extern void TES_LoadInterior(TES* self, TESObjectCELL* apNewInterior, NiPoint3 const* apPos); // TES::LoadInterior
extern void TES_SetWorldSpace(TES* self, TESWorldSpace* apWorldSpace, bool abFlag); // sets the TES world space
extern void TES_LeaveInterior(TES* self, NiPoint3 const* apPos); // TES::LeaveInterior
extern void Sky_SetFastTravel(SkyData* self, bool abOn); // Sky::SetFastTravel
extern void TESObjectCELL_AddReference_TESObjectCELL_Reference(TESObjectCELL* self, PlayerCharacter* apRef, bool abOnTop); // TESObjectCELL::AddReference
extern void TES_RemoveAllGrass(TES* self); // TES::RemoveAllGrass
extern void TES_LoadAllGrass(TES* self); // TES::LoadAllGrass
extern void IOManager_LoadQueuedPriority(IOManager* self, int aePriority); // IOManager::LoadQueuedPriority
extern float TESObjectREFR_GetRelevantWaterHeight(PlayerCharacter const* self); // TESObjectREFR::GetRelevantWaterHeight
extern bool TESObjectCELL_GetWaterHeight(TESObjectCELL* self, NiPoint3 const& arPos, float& arHeight, void* aphOutWaterRef); // TESObjectCELL::GetWaterHeight
extern void ShadowSceneNode_ProcessQueuedLights(ShadowSceneNode* self, BSCullingProcess* apCullingProcess); // ShadowSceneNode::ProcessQueuedLights
extern bool TESObjectCELL_GetLandHeight(TESObjectCELL* self, NiPoint3 const& arPos, float& arHeight); // TESObjectCELL::GetLandHeight
extern bhkWorldData* TESObjectCELL_GetbhkWorld(TESObjectCELL const* self); // TESObjectCELL::GetbhkWorld
extern void hknpWorld_commitAddBodies(hknpBSWorld* self); // hknpWorld::commitAddBodies
extern bool Actor_SettleActorAtLocation(PlayerCharacter* self); // Actor::SettleActorAtLocation
extern void NiAVObject_Update(NiAVObject* self, NiUpdateData& arData); // NiAVObject::Update
extern void Actor_Update(PlayerCharacter* self, float afDelta); // Actor::Update
extern void PlayerCharacter_UpdateCamera(PlayerCharacter* self); // PlayerCharacter::UpdateCamera
extern TESWorldSpace* BGSTerrainManager_GetLODWorld(TESObjectCELL const* apCurrentCell); // BGSTerrainManager::GetLODWorld
extern BGSTerrainManager* TESWorldSpace_GetTerrainManager(TESWorldSpace* self, bool abAllowCreate); // TESWorldSpace::GetTerrainManager
extern void BGSTerrainManager_Update(BGSTerrainManager* self, NiPoint3 const& aViewPos, int const& aeUpdateType, bool abExteriorPreload); // BGSTerrainManager::Update
extern void ShadowSceneNode_SetLocalSunLight(ShadowSceneNode* self, NiDirectionalLight* apLight); // ShadowSceneNode::SetLocalSunLight
extern void PlayerCharacter_ReAddLights(PlayerCharacter* self); // PlayerCharacter::ReAddLights
extern ImageSpaceBaseData const& TESObjectCELL_GetImageSpaceBaseData(TESObjectCELL* self); // TESObjectCELL::GetImageSpaceBaseData
extern void ImageSpaceManager_SetBaseData(ImageSpaceManager* self, ImageSpaceBaseData const* apBaseData); // ImageSpaceManager::SetUnderwaterBaseData
extern void PlayerCamera_UpdateCameraRigidBodyPos(PlayerCamera* self); // PlayerCamera::UpdateCameraRigidBodyPos
extern void MoviePlayer_WaitForSequenceToEnd(MoviePlayer* self); // MoviePlayer::WaitForSequenceToEnd
extern void TES_SetupTemporaryParticleCache(TES* self); // TES::SetupTemporaryParticleCache
extern bool TESObjectCELL_PlayerFollowersCantWarpHere(TESObjectCELL const* self); // TESObjectCELL::PlayerFollowersCantWarpHere
extern void Actor_WarpFollowers(PlayerCharacter* self, NiPoint3 const& aLocation, float afAngle, float afPitch, TESObjectCELL* apCell, TESWorldSpace* apWorldspace, bool abUseFollowerSpacing, bool abMoveFollowersEvenIfVisible); // Actor::WarpFollowers

extern const NiPoint3 NiPoint3_UNIT_Z; // NiPoint3::UNIT_Z
extern PlayerControls* BSTSingletonSDMBase_pinstanceS_PlayerControls;
extern BGSEquipIndex BGSEquipIndex_INVALID;
extern PlayerCharacter* pPlayer_2;
extern void* BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;
extern float HALF_CELL_WIDTH_FLOAT;
extern float real_3f000000;
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern DynamicNavmesh* BSTSingletonSDMBase_pinstanceS_DynamicNavmesh;
extern MoviePlayer* pMoviePlayer;
extern float real_41200000;
extern TES* tes_2;
extern GameState* pSaveLoadGame;
extern IOManager* pIOManager_2;
extern float DEG_180_PlayerCharacter;
extern float DEG_360_PlayerCharacter;
extern float real_ff7fffff;
extern ShadowSceneNode* BSShaderManager_St;
extern float real_42000000;
extern CameraOwner* Main_spWorldRoot;
extern float fCellAppTime;
struct NiColor {
    float r;
    float g;
    float b;
    NiColor& operator=(const NiColor& arOther)
    {
        r = arOther.r;
        g = arOther.g;
        b = arOther.b;
        return *this;
    }
};
extern NiColor NiPoint3_ZERO;
extern NiColor BSShaderManager_St_ClipVolume_0_x;
extern NiColor BSShaderManager_St_ClipVolume_1_x;
extern NiAVObject* BSShaderManager_St_spClipVolumeGeom_m_pObject;
extern ImageSpaceManager* ImageSpaceManager_pInstance;
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;

// Updates a scene node for the given time and camera, with the allocations it makes tagged. The game inlines it at
// both call sites; the compiler declines to on its own here, so it is forced.
__forceinline void UpdateSceneNode(NiAVObject* apObject, float afTime, NiCamera* apCamera)
{
    MemoryContextScope kMemoryContext(0x66);
    NiUpdateData kData(afTime);
    kData.pCamera = apCamera;
    NiAVObject_Update(apObject, kData);
}

class NiNode;
class PlayerCharacter {
public:
    V16(p0)
    V16(p1)
    V16(p2)
    V16(p3)
    V16(p4)
    V16(p5)
    V16(p6)
    V16(p7)
    V4(p8)
    V4(p9)
    virtual void pAa();
    virtual void pAb();
    virtual void pAc();
    virtual NiAVObject* Get3D1(bool abFirstPerson) const; // slot 139: Get3D(bool)
    virtual NiAVObject* Get3D2() const;                   // slot 140: Get3D()
    V16(pB)
    V16(pC)
    V16(pD)
    V4(pE)
    V4(pF)
    virtual void pGa();
    virtual void pGb();
    virtual float GetHeading() const;                     // slot 199
    virtual void pHa();
    virtual void pHb();
    virtual void SetPosition(const NiPoint3& arPos, bool abUpdate); // slot 202
    V16(pI)
    V16(pJ)
    V16(pK)
    V16(pL)
    V16(pM)
    V4(pN)
    V4(pO)
    V4(pP)
    virtual void pQa();
    virtual void pQb();
    virtual void pQc();
    virtual void Update3DPosition();                      // slot 298

protected:
    void PositionPlayer(const NiPoint3& aPos, const NiPoint3& aAngle, TESObjectCELL* apCell, bool abResetWeather);

public:
    char pad08[0xb0];
    TESObjectCELL* pParentCell;   // 0xb8
    char padC0[0x10];
    NiPoint3 kLocation;           // 0xd0
    char padDC[0x14];
    LOADED_REF_DATA* pLoadedData;   // 0xf0
    char padF8[0x18];
    char kMagicTarget[0x1f0];     // 0x110
    AIProcess* pCurrentProcess;   // 0x300
    char pad308[0x5b0];
    NiPoint3 kExteriorPosition;   // 0x8b8
    char pad8C4[0x2b4];
    NiNode* pBiped;                 // 0xb78
    char padB80[0x10];
    float fEyeHeight;             // 0xb90
};

// The land height plus the standing clearance.
inline bool LandHeightAbove(TESObjectCELL* apCell, const NiPoint3& arPos, float& arHeight)
{
    float fLand = 0.0f;
    if (!TESObjectCELL_GetLandHeight(apCell, arPos, fLand))
        return false;
    arHeight = fLand + real_42000000;
    return true;
}
// src: PC_PDB_2019 0x140ebc6c0
void PlayerCharacter::PositionPlayer(const NiPoint3& aPos, const NiPoint3& aAngle, TESObjectCELL* apCell, bool abResetWeather)
{
    NiPoint3 realPos = aPos;
    realPos.z += real_41200000;
    PlayerControls_SetupHeldStatesForForceRelease(BSTSingletonSDMBase_pinstanceS_PlayerControls);
    PlayerControls_ForceReleaseHeldStateHandlers(BSTSingletonSDMBase_pinstanceS_PlayerControls);
    Actor_StopAttack(pPlayer_2, BGSEquipIndex_INVALID);
    if (!BSPrecomputedVisibility_MultiCellVisibilityData_IsPointInBounds(BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData, aPos, real_3f000000 * HALF_CELL_WIDTH_FLOAT))
        BSPrecomputedVisibility_MultiCellVisibilityData_ClearCurrentVisibilityData(BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData);
    MagicTarget_Dispel_EffectArchetypes(kMagicTarget, EffectArchetypes::GUIDE, 0);
    ProcessLists_RemoveDetectionEventsOnActors(BSTSingletonSDMBase_pinstanceS_ProcessLists);

    bool bWasInterior = !pParentCell || pParentCell->IsInterior();
    bool bIsInterior = apCell->IsInterior();
    if (apCell != pParentCell)
        DynamicNavmesh_ForceUpdate(BSTSingletonSDMBase_pinstanceS_DynamicNavmesh);
    if (bIsInterior ^ bWasInterior) {
        Sky_GetInstance()->uiFlags |= 0x1000000;
        if (!bWasInterior && bIsInterior) {
            kExteriorPosition = kLocation;
            TESWorldSpace* pWorldSpace = TESObjectREFR_GetWorldSpace(this);
            if (pWorldSpace)
                TESWorldSpace_AdjustMapMarkerCoord(pWorldSpace, kExteriorPosition, false);
        }
    }
    SetZoneAttachDetachTimes(TESObjectCELL_GetEncounterZone(apCell));
    bool bMoviePlaying = MoviePlayer_GetPlayingSequence(pMoviePlayer);
    if (pParentCell)
        TESObjectCELL_RemoveReference(pParentCell, this);
    SetPosition(realPos, true);
    Actor_SetRotation(this, aAngle);
    float fHeading = GetHeading();
    BSAudioManager_PositionListener(&BSAudioManager_QInstance(), NiPoint3(fEyeHeight * NiPoint3_UNIT_Z.x + realPos.x, fEyeHeight * NiPoint3_UNIT_Z.y + realPos.y, fEyeHeight * NiPoint3_UNIT_Z.z + realPos.z));
    BSAudioManager_OrientListener(&BSAudioManager_QInstance(), NiPoint3(sinf(fHeading), cosf(fHeading), 0.0f), NiPoint3_UNIT_Z);
    Main_ResetTextureUpdate();
    Main_DoBeforeNewOrLoad();
    AIProcess_ClearCachedPathingLocation(pCurrentProcess);
    TESObjectREFR_SetParentCell(this, apCell);
    if (apCell->IsInterior()) {
        TES_LoadInterior(tes_2, apCell, &realPos);
    } else {
        TES_SetWorldSpace(tes_2, apCell->pWorldSpace, true);
        TES_LeaveInterior(tes_2, &realPos);
    }
    if (abResetWeather)
        Sky_SetFastTravel(Sky_GetInstance(), true);
    TESObjectREFR_SetParentCell(this, 0);
    TESObjectCELL_AddReference_TESObjectCELL_Reference(apCell, this, false);
    if (TESObjectREFR_GetWorldSpace(this)) {
        TES_RemoveAllGrass(tes_2);
        TES_LoadAllGrass(tes_2);
    }
    if (!pSaveLoadGame->QLoading())
        IOManager_LoadQueuedPriority(pIOManager_2, IO_TASK_PRIORITY_VERY_LOW);

    float fAngleZ = aAngle.z;
    float fAngleX = aAngle.x;
    float fAngleY = aAngle.y;
    while (fAngleZ > DEG_180_PlayerCharacter)
        fAngleZ -= DEG_360_PlayerCharacter;
    while (fAngleZ < -DEG_180_PlayerCharacter)
        fAngleZ += DEG_360_PlayerCharacter;
    NiMatrix3 rot;
    rot.MakeZRotation(fAngleZ);
    if (fAngleZ >= 0.0f)
        rot.MakeXRotation(fAngleX - fAngleY);
    else
        rot.MakeXRotation(fAngleY + fAngleX);
    if (Get3D2())
        Get3D2()->kLocalRotate = rot;

    float fwaterHeight = real_ff7fffff;
    float fOldWaterHeight = TESObjectREFR_GetRelevantWaterHeight(pPlayer_2);
    if (pPlayer_2->pLoadedData && TESObjectCELL_GetWaterHeight(apCell, kLocation, fwaterHeight, 0))
        pPlayer_2->pLoadedData->fRelevantWaterHeight = fwaterHeight;

    if (pBiped) {
        ShadowSceneNode_ProcessQueuedLights(BSShaderManager_St, 0);
        if (!pSaveLoadGame->QLoading()) {
            NiPoint3 startpos;
            startpos.x = kLocation.x;
            startpos.y = kLocation.y;
            startpos.z = kLocation.z;
            if (!apCell->IsInterior()) {
                float fheight;
                if (LandHeightAbove(apCell, startpos, fheight)) {
                    if (fheight > startpos.z) {
                        startpos.z = fheight;
                        SetPosition(startpos, true);
                    }
                }
            }
            if (pParentCell) {
                bhkWorldData* pbhkWorld = TESObjectCELL_GetbhkWorld(pParentCell);
                if (pbhkWorld) {
                    hknpBSWorld* pWorld = pbhkWorld->pWorld;
                    if (pWorld) {
                        MemoryContextScope kMemoryContext(0x32);
                        WorldLock kLock(pWorld);
                        hknpWorld_commitAddBodies(pWorld);
                    }
                }
            }
            if (!Actor_SettleActorAtLocation(this))
                SetPosition(startpos, true);
        }
        Update3DPosition();
        NiAVObject* pThirdPerson = Get3D1(false);
        NiAVObject* pFirstPerson = Get3D1(true);
        if (pThirdPerson)
            UpdateSceneNode(pThirdPerson, fCellAppTime, Main_spWorldRoot->pCamera);
        if (pFirstPerson)
            UpdateSceneNode(pFirstPerson, fCellAppTime, Main_spWorldRoot->pCamera);
        Actor_Update(this, 0.0f);
        PlayerCharacter_UpdateCamera(this);
        TESWorldSpace* pLODWorld = BGSTerrainManager_GetLODWorld(pParentCell);
        if (pLODWorld && TESWorldSpace_GetTerrainManager(pLODWorld, false)) {
            int eUpdateType = 2;
            BGSTerrainManager_Update(TESWorldSpace_GetTerrainManager(pLODWorld, false), realPos, eUpdateType, false);
        } else {
            BSShaderManager_St_ClipVolume_0_x = NiPoint3_ZERO;
            BSShaderManager_St_ClipVolume_1_x = NiPoint3_ZERO;
            if (BSShaderManager_St_spClipVolumeGeom_m_pObject) {
                NiAVObject* pOld = BSShaderManager_St_spClipVolumeGeom_m_pObject;
                BSShaderManager_St_spClipVolumeGeom_m_pObject = 0;
                if (_InterlockedDecrement(&pOld->m_uiRefCount) == 0)
                    pOld->DeleteThis();
            }
            ShadowSceneNode_SetLocalSunLight(BSShaderManager_St, 0);
        }
    }
    LOADED_REF_DATA* pLoadedData = pPlayer_2->pLoadedData;
    if (pLoadedData)
        pLoadedData->fRelevantWaterHeight = fOldWaterHeight;
    if (!pSaveLoadGame->QLoading())
        PlayerCharacter_ReAddLights(pPlayer_2);
    ImageSpaceManager_SetBaseData(ImageSpaceManager_pInstance, &TESObjectCELL_GetImageSpaceBaseData(apCell));
    PlayerCamera_UpdateCameraRigidBodyPos(BSTSingletonSDMBase_pinstanceS_PlayerCamera);
    if (bMoviePlaying)
        MoviePlayer_WaitForSequenceToEnd(pMoviePlayer);
    TES_SetupTemporaryParticleCache(tes_2);
    if (apCell->QAllowsFollowers() && !TESObjectCELL_PlayerFollowersCantWarpHere(apCell)) {
        TESWorldSpace* pWorldSpace = 0;
        PlayerCharacter* pPlayer = pPlayer_2;
        if (!apCell->IsInterior())
            pWorldSpace = apCell->pWorldSpace;
        Actor_WarpFollowers(pPlayer, pPlayer->kLocation, pPlayer->GetHeading(), 0.0f, apCell, pWorldSpace, true, true);
    }
}
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("V16")
#pragma pop_macro("V4")
