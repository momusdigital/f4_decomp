// Functions of shared/distantterrain/BGSTerrainManager in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <windows.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "types/ExtraDataList.h"
#include "types/BGSTerrainUpdateManager.h"
#include "types/PlayerCamera.h"
#include "types/UI.h"
#include "types/NiUpdateData.h"

// @f4 0x1407c1800  shared/distantterrain/BGSTerrainManager.cpp:311
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BGSTerrainManager_Update {
// src: PC_PDB_2019 0x1407c1800
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

struct NiPoint4 {
    float x, y, z, w;
    void Set(float a, float b, float c, float d) { x=a; y=b; z=c; w=d; }
    const NiPoint4& operator=(const NiPoint4& v) {
        Set(v.x,v.y,v.z,v.w);
        return *this;
    }
};
struct NiMatrix3 { NiPoint4 m_pEntry[3]; };
class TESObjectCELL { public:
    uint8_t pad_00[0x48];
    ExtraDataList* extra;
    bool GetMaxHeightAtPoint(const NiPoint3& pt, float& outHeight) const;
};
class TESWorldSpace { public:
    uint8_t pad_00[0x88];
    uint8_t flags;
    uint8_t pad_89[0x1c0 - 0x89];
    float offX, offY, offZ;
};

class BGSTerrainNode { public:
    uint8_t pad_00[0x40];
    uint32_t uiNodeState;
    enum NodeState { NEEDS_UPDATE = 4096, INTERSECTS_LOADED_RANGE = 16384 };
    bool QState(NodeState bit) const { return (uiNodeState & bit) != 0; }
    void LeaveMapMode();
    void Update(const NiPoint3& pos, TESObjectCELL* cell, uint32_t mode);
    void CheckIntersectsLoadedRange();
};

struct NodeArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    BGSTerrainNode** begin() { return (BGSTerrainNode**)alloc.data; }
    void Clear(bool freeMemory) { if (alloc.data) { if (freeMemory) alloc.Deallocate(); base.size = 0; } }
};

struct TES {
    uint8_t pad_00[0x58];
    TESObjectCELL* interiorCell;
    void GetLoadedAreaRect(struct tagRECT& rect, float f);
    TESWorldSpace* GetWorldSpace() const;
    void InitDistantTextureBlending();
};

struct PlayerCharacter { uint8_t pad_00[0xb8]; TESObjectCELL* parentCell; };
struct DbObj { virtual void s0(); virtual void s1(); virtual void fn(); };

class NiAVObject { public:
    void Update(NiUpdateData&);
    uint8_t pad_00[0x30];
    NiMatrix3 rotation;
    NiPoint3 pos;
};
struct CamHolder { uint8_t pad_00[0x28]; NiAVObject* data; };
class BSDistantObjectInstanceRenderer { public:
    static BSDistantObjectInstanceRenderer& QInstance();
    uint8_t pad_00[0x34];
    NiPoint3 WorldOffset;
    NiMatrix3 WorldRotate;
};

extern NiMatrix3 NiMatrix3_IDENTITY;
extern float real_00800000;
extern float fCameraAboveMaxHeightThreshold_uValue_str;
extern uint8_t BSSubIndexTriShape_bDisableSegmentedTriShapes;
extern uint8_t BGSTerrainManager_bLoadScreen;
extern uint8_t BGSTerrainManager_bCameraAboveMaxHeight;
extern uint8_t BGSTerrainManager_bLockedUpdates;
extern uint8_t BGSTerrainManager_bEnabled;
extern uint8_t bUseNewTerrainSystem_uValue_str;
extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern PlayerCharacter* pPlayer_2;
extern TES* tes_2;
extern BSSpinLock cameraTerrainLock;
extern CamHolder* BGSTerrainManager_spLODRoot;
extern BGSTerrainUpdateManager* BGSTerrainManager_pUpdateManager;
extern DbObj* BSTSingletonSDMBase_pinstanceS_BGSBtrDB;
extern DbObj* BSTSingletonSDMBase_pinstanceS_BGSBttDB;
extern DbObj* BSTSingletonSDMBase_pinstanceS_BGSBtoDB;

class BGSTerrainManager;
extern BGSTerrainManager* BGSTerrainManager_pActiveManager;

const BSFixedString& InterfaceStrings_QMapMenu();
void BGSTerrainChunk_SetMapMode(bool);
void BGSDistantObjectBlock_SetMapMode(bool);
void BGSTerrainManager_Hide();
void BGSTerrainManager_Show();
void BGSTerrainNode_RefreshSettings();
void ExtraDataList_GetInteriorLODWorldSpaceOffset(void* extra, NiPoint3* out);
void BGSTerrainChunk_AllocateStaticData();
void BGSDistantTreeBlock_AllocateStaticData(TESWorldSpace* ws);
void BSShaderManager_SetLoadedRange(tagRECT* rect);

extern __declspec(thread) uint32_t etMemContextS;

struct ScopedValue {
    ScopedValue() : saved(etMemContextS) { etMemContextS = 0x51; }
    ~ScopedValue() { etMemContextS = saved; }
    uint32_t saved;
};

class BGSTerrainManager { public:
    enum UPDATE_TYPE : int { NONE, PARTIAL, FULL, CELL_GRID_SHIFT };
    bool bMapMode;
    uint8_t pad_01[7];
    TESWorldSpace* pWorld;
    BGSTerrainNode* pRootNode;
    uint8_t pad_18[0x3c - 0x18];
    bool bInitialUpdateDone;
    bool bHasLOD;
    uint8_t pad_3e[2];
    uint8_t pad_40[0x20];
    bool bStaticDataLoaded;
    uint8_t pad_61[7];
    NodeArray UpdateNodes;
    uint32_t uiNextUpdateNode;
    uint8_t pad_84[4];
    NodeArray ImmediateUpdates;
    BSSpinLock ImmediateUpdateLock;
    uint8_t pad_a8[0xd0 - 0xa8];
    uint32_t uiNodeCount;
    uint32_t LoadedRectUpdateDelay;
    NiPoint3 InteriorAdjustedOffset;
    uint8_t pad_e4[0x100 - 0xe4];

    NiPoint3 GetActiveOffset() {
        NiPoint3 result;
        TES* const& tes = tes_2;
        if (tes->interiorCell) ExtraDataList_GetInteriorLODWorldSpaceOffset(tes->interiorCell->extra, &result);
        else { TESWorldSpace* ws = tes->GetWorldSpace(); result = -NiPoint3(ws->offX,ws->offY,ws->offZ); }
        return result;
    }
    void UpdateNodeFade();
    void UnloadAll(bool a, bool b);
    private:
    void SetupActiveCullState();
    void RunUpdate(BGSTerrainNode* node, const NiPoint3& pos, TESObjectCELL* cell, bool flag);
public:
    void Update(const NiPoint3& aViewPos, const UPDATE_TYPE& aeUpdateType, bool abExteriorPreload);
};

void BGSTerrainManager::Update(const NiPoint3& aViewPos, const UPDATE_TYPE& aeUpdateType, bool abExteriorPreload)
{
    ScopedValue sv;
    if (bMapMode) {
        UI* const ui = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
        if (!ui->GetMenuOpen(InterfaceStrings_QMapMenu())) {
            if (bHasLOD) {
                bMapMode = false;
                BSSubIndexTriShape_bDisableSegmentedTriShapes = 0;
                pRootNode->LeaveMapMode();
            }
            BGSTerrainChunk_SetMapMode(false);
            BGSDistantObjectBlock_SetMapMode(false);
        }
        return;
    }
    if (!bHasLOD || (pWorld->flags & 0x40)) {
        if (BGSTerrainManager_pActiveManager == this) {
            BGSTerrainManager_Hide();
            return;
        }
    }
    if (BGSTerrainManager_bLockedUpdates)
        return;

    float fmaxHeight;
    BGSTerrainNode_RefreshSettings();
    BGSTerrainManager_bCameraAboveMaxHeight = 0;
    if (!tes_2->interiorCell) {
        if (!BSTSingletonSDMBase_pinstanceS_PlayerCamera->QCameraEquals(3)) {
            TESObjectCELL* pcell = pPlayer_2->parentCell;
            if (pcell) {
                fmaxHeight = real_00800000;
                if (pcell->GetMaxHeightAtPoint(aViewPos, fmaxHeight)) {
                    BGSTerrainManager_bCameraAboveMaxHeight = (fCameraAboveMaxHeightThreshold_uValue_str + fmaxHeight < aViewPos.z) ? 1 : BGSTerrainManager_bCameraAboveMaxHeight;
                }
            }
        }
    }

    cameraTerrainLock.Lock();
    NiPoint3 viewPos(aViewPos.x, aViewPos.y, aViewPos.z);
    const NiPoint3& offset = tes_2->interiorCell && !abExteriorPreload ? static_cast<const NiPoint3&>(NiPoint3(InteriorAdjustedOffset.x, InteriorAdjustedOffset.y, InteriorAdjustedOffset.z)) : static_cast<const NiPoint3&>(GetActiveOffset());
    const NiPoint3* off = &offset;
    float ox = off->x, oy = off->y, oz = off->z;
    viewPos.x -= ox;
    viewPos.y -= oy;
    viewPos.z -= oz;
    if (!tes_2->interiorCell) {
        NiAVObject* cam = BGSTerrainManager_spLODRoot->data;
        NiPoint3 current(cam->pos.x, cam->pos.y, cam->pos.z);
        if (current.x != ox || current.y != oy || current.z != oz) {
            cam->pos = NiPoint3(ox,oy,oz);
            cam = BGSTerrainManager_spLODRoot->data;
            cam->rotation = NiMatrix3_IDENTITY;
            BSDistantObjectInstanceRenderer& r = BSDistantObjectInstanceRenderer::QInstance();
            r.WorldOffset.x = ox;
            r.WorldOffset.y = oy;
            r.WorldOffset.z = oz;
            r.WorldRotate = NiMatrix3_IDENTITY;
            NiUpdateData upd;
            upd.fTime = 0.0f;
            upd.pCamera = 0;
            upd.Flags = upd.RenderObjects = 0;
            upd.FadeNodeDepth = 0;
            BGSTerrainManager_spLODRoot->data->Update(upd);
        }
    }

    bool isType2 = aeUpdateType == FULL;
    bool isType3 = aeUpdateType == CELL_GRID_SHIFT;
    UpdateNodeFade();
    if (BGSTerrainManager_bEnabled && bUseNewTerrainSystem_uValue_str) {
        BGSTerrainManager* prev = BGSTerrainManager_pActiveManager;
        if (prev && prev != this) {
            prev->UnloadAll(true, false);
            prev->bStaticDataLoaded = false;
        }
        BGSTerrainManager_pActiveManager = this;
        if (!bStaticDataLoaded) {
            BGSTerrainChunk_AllocateStaticData();
            BGSDistantTreeBlock_AllocateStaticData(pWorld);
            bStaticDataLoaded = true;
        }
        if (isType2)
            LoadedRectUpdateDelay = 0;
        if (LoadedRectUpdateDelay == 0) {
            tagRECT kloadedrect;
            tes_2->GetLoadedAreaRect(kloadedrect, 0.0f);
            BSShaderManager_SetLoadedRange(&kloadedrect);
        } else {
            LoadedRectUpdateDelay--;
        }
        if (pRootNode) {
            TESObjectCELL* playerCell = pPlayer_2->parentCell;
            if (isType2 || !bInitialUpdateDone) {
                BGSTerrainManager_Show();
                BGSTerrainNode* root = pRootNode;
                root->Update(viewPos, playerCell, 0xa7);
                BSTSingletonSDMBase_pinstanceS_BGSBtrDB->fn();
                BSTSingletonSDMBase_pinstanceS_BGSBttDB->fn();
                BSTSingletonSDMBase_pinstanceS_BGSBtoDB->fn();
                SetupActiveCullState();
                root->uiNodeState &= 0xffffefff;
                if (!bInitialUpdateDone)
                    bInitialUpdateDone = true;
            } else if (isType3) {
                if (!BGSTerrainManager_bLoadScreen) {
                    pRootNode->Update(viewPos, playerCell, 0xe2);
                    tes_2->InitDistantTextureBlending();
                }
            } else {
                BGSTerrainNode* node = UpdateNodes.begin()[uiNextUpdateNode];
                node->CheckIntersectsLoadedRange();
                RunUpdate(node, viewPos, playerCell, (node->uiNodeState >> 14) & 1);
                uiNextUpdateNode++;
                if (uiNextUpdateNode >= UpdateNodes.base.size)
                    uiNextUpdateNode = 0;
                {
                    ImmediateUpdateLock.Lock();
                    for (uint32_t i = 0; i < ImmediateUpdates.base.size; i++) {
                        BGSTerrainNode* n = ImmediateUpdates.begin()[i];
                        if (n->QState(BGSTerrainNode::NEEDS_UPDATE)) {
                            n->Update(viewPos, playerCell, 0x87);
                            BSTSingletonSDMBase_pinstanceS_BGSBtrDB->fn();
                            BSTSingletonSDMBase_pinstanceS_BGSBttDB->fn();
                            BSTSingletonSDMBase_pinstanceS_BGSBtoDB->fn();
                            SetupActiveCullState();
                            n->uiNodeState &= 0xffffefff;
                        }
                    }
                    ImmediateUpdates.Clear(ImmediateUpdates.base.size > 8);
                    ImmediateUpdateLock.Unlock();
                }

            }
        }
    }
    if (!isType3)
        BGSTerrainManager_pUpdateManager->ProcessUpdates();
    cameraTerrainLock.Unlock();
}
}   // namespace ns_BGSTerrainManager_Update
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
