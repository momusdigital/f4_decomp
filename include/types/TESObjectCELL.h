// TESObjectCELL: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSSimpleList.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "shared/BSStringT.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "types/TESFullName.h"

class Actor;
class AddCellGrassTask;
class BGSEncounterZone;
class BGSGodRays;
class BGSLightingTemplate;
class BGSLoadFormBuffer;
class BGSLocation;
class BGSMusicType;
class BGSSaveFormBuffer;
class BGSTerrainVisibilityData;
class BSFile;
class BSFixedString;
class BSInstanceTriShape;
class BSMultiBoundNode;
class BSPortalGraph;
struct CellGrassData;
class DECAL_CREATION_DATA;
struct EXTERIOR_DATA;
struct FORM;
struct FORM_GROUP;
struct INTERIOR_DATA;
struct ImageSpaceBaseData;
struct ImageSpaceLUTData;
class IntSeenData;
struct LOADED_CELL_DATA;
class NavMeshArray;
class NiAVObject;
class NiColor;
class NiColorA;
class NiMatrix3;
class NiNode;
class NiPoint3;
class NiPoint3A;
struct RunAnimationsParams;
class TESActorBase;
class TESFile;
class TESForm;
class TESImageSpace;
class TESObject;
class TESObjectLAND;
class TESObjectREFR;
class TESRegionList;
class TESWaterForm;
class TESWorldSpace;
class bhkPickData;
class bhkWorld;

class BGSAcousticSpace;
class BGSDirectionalAmbientLightingColors;
class ExtraDataList;
class TESGlobal;
class TESRegion;
class TESRegionObjectBase;
class TESRegionPoint;
class TESObjectCELL : public TESForm, public TESFullName
{
public:
    // src: PC_PDB_2019
    enum CELLNODE
    {
        CN_ACTOR,
        CN_MARKER,
        CN_LAND,
        CN_STATIC,
        CN_DYNAMIC,
        CN_OCCLUSION_PLANE,
        CN_PORTAL,
        CN_MULTIBOUND,
        CN_COLLISION,
        CN_SMALL_OBJECTS,
        CN_LIGHT_MARKER,
        CN_SOUND_MARKER,
    };

    virtual ~TESObjectCELL();
    virtual void ClearData();
    virtual bool Load(TESFile *);
    void InitItem(BGSLoadFormBuffer &);
    virtual void CreateGroupData(FORM *, FORM_GROUP *);
    unsigned int GetGroupBlockKey();
    unsigned int GetGroupSubBlockKey();
    void UpdateManagedNodes(float);
    void RunAnimations(const RunAnimationsParams &) const;
    virtual bool SetFormEditorID(const char *);
    bool GetPersistentCell() const;
    BGSLocation *GetLocation();
    void SetLowestProcessToMiddleLow(bool);
    bool GetLowestProcessMiddleLow();
    bool IsActorCellOwner(TESObjectREFR *);
    bool IsActorTrespassing(TESObjectREFR *);
    bool IsActorBaseCellOwner(TESActorBase *);
    static bool CheckOwnership(TESActorBase *, TESForm *, int);
    virtual void GetFormDetailedString(char *, unsigned int) const;
    const EXTERIOR_DATA *GetExteriorData() const;
    EXTERIOR_DATA *GetExteriorData();
    const INTERIOR_DATA *GetInteriorData() const;
    INTERIOR_DATA *GetInteriorData();
    void CreateCellData();
    void GetDataDirectionalColor(NiColor &);
    unsigned int GetDataDirectionalXY();
    unsigned int GetDataDirectionalZ();
    void GetDataFogNearColor(NiColor &);
    void GetDataFogHighFarColor(NiColor &);
    float GetDataFogHighNearColorScale();
    float GetDataFogNearPlane();
    float GetDataFogFarPlane();
    float GetDataFogHeightMid();
    float GetDataFogHeightRange();
    float GetDataFogFarHeightMid();
    float GetDataFogFarHeightRange();
    float GetDataFogPower();
    float GetDataFogClamp();
    float GetDataFogHighDensityScale();
    float GetDataClipDist();
    int GetDataX() const;
    int GetDataY() const;
    void GetDataXandY(int &, int &) const;
    void GetWorldXandY(float &, float &) const;
    void SetDataCoord(int, int);
    TESObjectLAND *GetLand();
    void SetLand(TESObjectLAND *);
    NavMeshArray *GetNavMeshArray();
    void SetNavMeshArray(NavMeshArray *);
    void AttachToWorld(NiNode *);
    void AttachToPortalGraph();
    NiNode *Load3D();
    NiNode *Get3D() const;
    void Clear3D();
    TESForm *GetOwner() const;
    int GetOwnershipRank();
    unsigned int GetDetachTime();
    void SetDetachTime();
    void SetDetachTime(unsigned int, bool);
    BGSEncounterZone *GetEncounterZone() const;
    BGSEncounterZone *CalculateEncounterZone() const;
    static TESObjectREFR *IsCombinedObjectRef(unsigned int);
    bool IsCombinedObjectRef(const TESObjectREFR &) const;
    void ReAddCombinedObjectRefs();
    bool HasLoadedCombinedObjects() const;
    bool HasAttachedCombinedObjects() const;
    bool GetHasLockList() const;
    bool GetActorInLockList(Actor &) const;
    bool IsLastLockListActorLeaving(Actor &);
    void QueueCombinedObjectArt();
    void AttachCombinedObjectArt();
    void DetachCombinedObjectArt();
    NiNode *GetAttachedTransitionCell(const BSFixedString &) const;
    void AddAttachedTransitionCell(NiNode *);
    void RegisterCombinedObjectVisibility();
    void UnregisterCombinedObjectVisibility();
    bhkWorld *GetbhkWorld() const;
    void SetupCellHfCollision();
    void FreeCellHfCollision();
    NiAVObject *Pick(bhkPickData &);
    TESRegionList *GetRegionList(bool);
    float GetExteriorWaterHeight();
    bool GetWaterHeight(const NiPoint3 &, float &, void *);
    void SetWaterHeight(float);
    BGSMusicType *GetMusicType();
    TESImageSpace *GetImageSpace() const;
    void SetImageSpace(TESImageSpace *);
    const ImageSpaceBaseData &GetImageSpaceBaseData();
    const ImageSpaceLUTData *GetImageSpaceLUTData(ImageSpaceLUTData *);
    BGSGodRays *GetGodRays() const;
    TESWaterForm *GetWaterType() const;
    bool IsSkyCell() const;
    bool GetInterior() const;
    void SetInterior(bool);
    bool GetPublicState();
    void SetWarnToLeave(bool);
    bool GetOffLimits();
    bool HasWater();
    bool GetCantWaitHere();
    bool PlayerFollowersCantWarpHere() const;
    int GetHideLand(const NiPoint3A &) const;
    int GetHideLand(unsigned int) const;
    static bool CheckRefWants3D(const TESObjectCELL *, const TESObjectREFR *);
    void QueueReferences(bool);
    void UpdateFadeNodes();
    void CollectRefCounts(bool, unsigned int &, unsigned int *);
    void ClearRefList();
    void RemoveReference(TESObjectREFR *);
    void AddReference(TESObjectREFR *, bool);
    void AttachReference3D(TESObjectREFR *, bool, bool);
    bool GetMaxHeightAtPoint(const NiPoint3 &, float &) const;
    bool GetMaxHeight(float &) const;
    void BuildCollectedObjectsForRefs();
    static unsigned int QNonOccluderCombinedObjectBit();
    unsigned int GetCombinedObjectLevelsXY() const;
    unsigned int GetCombinedObjectLevelsZ() const;
    static void QueueAttachChild(TESObjectREFR *, NiNode *, bool);
    static void UnqueueAttachChild(TESObjectREFR *);
    static void PerformQueuedChildAttaches();
    static void QueueAnimatedRefOperation(TESObjectREFR *, bool);
    static void QueueMovingRefOperation(TESObjectREFR *, bool);
    void AddAnimatedRef(TESObjectREFR *);
    void KillRefVelocities(TESObjectREFR &);
    void AddSkyActorRef(Actor *);
    void RemoveAutoWaterFromWaterCollisionManager();
    void *GetWaterRefList();
    BSMultiBoundNode *FindParentMultiBoundNode(TESObjectREFR *);
    void AttachMultiBoundNodes();
    void AddObstaclesAndDoors();
    void RemoveObstaclesAndDoors();
    void UnregisterAllWaterRefs();
    void ChangeProcessLevel(bool, bool);
    static TESObjectREFR *PickRandomTeleportDoorInSpace(TESForm *, TESForm *, TESObjectREFR **);
    void ResetSounds();
    BSSimpleList<TESObjectREFR *> *GetDestructibleObjectList();
    NiAVObject *AddLocationMarker(const NiPoint3 &, const char *, const NiColorA *);
    void SetWaterObjectsDisabled(bool);
    void ClearWaterObjects();
    void ClearReference3D();
    void AttachLights(bool);
    void UpdateReferences3DandProcess();
    void UpdateTrees();
    void AttachModels(bool);
    void CalcRefCenterPoint(NiPoint3 &);
    void UpdateActivateParents();
    void AssignPersistentRefsToCellsInWorld(TESWorldSpace *);
    void AssignPersistentRefsToCell(TESObjectCELL *);
    static bool EnumReferencesCloseToPointFromInterior(TESObjectCELL *, const NiPoint3 &, float, const NiPoint3 &, float, void *, __int64);
    bool EnumReferencesCloseToPoint(const NiPoint3 &, float, const NiPoint3 &, float, void *, __int64);
    TESObjectREFR *GetFirstRefr(TESObject *, bool);
    TESObjectREFR *GetFirstRefr(char *, bool);
    TESObjectREFR *GetFirstRefr();
    void GetCOCPlacementInfo(NiPoint3 &, NiPoint3 &, bool);
    void DetermineCOCPlacement(NiPoint3 &, NiPoint3 &);
    void AddDecal(DECAL_CREATION_DATA &, bool);
    TESWorldSpace *GetWorldSpace() const;
    void SetWorldSpace(TESWorldSpace *);
    void ChangeWorldSpace(TESWorldSpace *);
    unsigned int GetTempDataOffset(TESFile *);
    void HandleExpiredReferences();
    static unsigned int GetHoursToClearCorpses();
    static bool CheckShouldReset(unsigned int, unsigned int, bool);
    void GetLocalMapTexturePath(BSStringT<char,-1,DynamicMemoryManagementPol> &);
    float GetDistanceFromPoint(const NiPoint3 &);
    bool IsPointInCellExterior(const NiPoint3 &);
    virtual bool IsFormTypeChild(unsigned char);
    static bool IsFormCellChild(FORM *);
    virtual void SetAltered(bool);
    void ClearPreCalcedData();
    static bool FindReferenceInFile(TESFile *, unsigned int);
    static bool FindLandDataInFile(TESFile *);
    TESObjectREFR *GetLootBag();
    TESObjectREFR *CreateLootBagAtRef(TESObjectREFR *);
    void FillLootBag(TESObjectREFR *);
    static bool CheckNeedLootBag();
    bool LoadAllTempData();
    bool LoadTempDataFromFile(TESFile *);
    void UnLoadAllTempData();
    bool GetHasTempData();
    void SetHasTempData(bool);
    void GetVisibilityFilename(char *, unsigned int) const;
    void QueueVisibilityData();
    void LoadAndAttachVisibilityData();
    void LoadedVisibleDistantRef(TESObjectREFR *);
    bool QReadyToHideLOD();
    static void SkipVisibleDistantFadeForLoadedCells();
    static bool GetLoadingTempData();
    static void RenderTestCell(TESObjectCELL *, void *, NiPoint3 *);
    static bool RenderTestPos(TESObjectCELL *, const NiPoint3 &, void *);
    static bool RenderTestPosRot(TESObjectCELL *, const NiPoint3 &, const NiMatrix3 &, void *);
    static void LoadRenderFailureData(BSFile *, void *);
    NiNode *GetChildNode(int) const;
    NiNode *ActorNode() const;
    NiNode *StaticNode() const;
    NiNode *DynamicNode() const;
    NiNode *GetLandNode(unsigned int) const;
    NiNode *LightMarkerNode() const;
    NiNode *SoundMarkerNode() const;
    NiNode *CombinedObjectNode() const;
    void CullNonMarkerNodeMarkers(bool);
    int GetState() const;
    bool GetAttached() const;
    void Detach(bool, bool);
    void InitHavok();
    float GetNorthRotation();
    virtual void SaveGame(BGSSaveFormBuffer *);
    virtual void LoadGame(BGSLoadFormBuffer *);
    void AdjustCoordForNorthRotation(const NiPoint3 &, NiPoint3 &, bool);
    void UpdateSeenData(const NiPoint3 &);
    IntSeenData *GetIntSeenSection(char, char, bool);
    static int GetSeenValue(const NiPoint3 &);
    bool IsRefListLocked();
    void UpdateAllRefsLoaded();
    int GetQueuedRefCount() const;
    void IncQueuedRefCount();
    void DecQueuedRefCount();
    int GetCriticalQueuedRefCount() const;
    void IncCriticalQueuedRefCount();
    void DecCriticalQueuedRefCount();
    void IncQueuedDistantRefCount(TESObjectREFR *);
    void DecQueuedDistantRefCount(TESObjectREFR *);
    void AttachObjectToMultibounds(TESObjectREFR *, bool, bool);
    BSPortalGraph *GetPortalGraph() const;
    BSPortalGraph *CreatePortalGraph();
    void ClearPortalGraph();
    void *GetMultiboundRefMap();
    void *GetRefMultiboundMap();
    BGSTerrainVisibilityData *GetVisibilityData();
    void ActivateAllSubmergedReferencesIslands();
    void QueueGrassData();
    bool LoadGrassData();
    CellGrassData *GetGrassData(BSInstanceTriShape *);
    void SetAddGrassTask(AddCellGrassTask *);
    void DetachHavokForReferences();
    void DetachHavokForActors();
    bool GetWaterHeightForLoadedData(LOADED_CELL_DATA *, bhkWorld *, const NiPoint3 &, float &, void *) const;
    void AttachToWorldRefHelper(const NiPointer<TESObjectREFR> &, bool) const;
    bool AttachObjectToRoom(TESObjectREFR *, NiAVObject *, TESObjectREFR *, bool &, bool);
    void PerformCellNodeAttach(TESObjectREFR *, NiNode *, bool);
    void CellRefLockEnter();
    void CellRefLockLeave();
    void CreateLoadedData();
    void FreeLoadedData();
    static void InitStatics();
    static void InitQueuedAttachSystem();
    static void KillQueuedAttachSystem();
    static bhkWorld *CreateWorld(NiPoint3 &, TESObjectCELL *);
    static void MoveExteriorWorld(const NiPoint3 &);
    void DetachHavok(const NiPointer<TESObjectREFR> &) const;
    void DetachHavok();
    void ProcessAddonNodesForRefs(bool);

    BSSpinLock GrassCreateLock;   // 0x30
    BSSpinLock GrassTaskLock;   // 0x38
    unsigned short sCellFlags;   // 0x40
    unsigned short sCellGameFlags;   // 0x42
    unsigned char cCellState;   // 0x44
    bool bAutoWaterLoaded;   // 0x45
    bool bCellDetached;   // 0x46
    __declspec(align(8)) uint8_t spExtraList[0x8];   // BSTSmartPointer<ExtraDataList,BSTSmartPointerIntrusiveRefCount>, 0x48
    union
    {
        void *pCellData;   // 0x50
        EXTERIOR_DATA *pCellDataExterior;   // 0x50
        INTERIOR_DATA *pCellDataInterior;   // 0x50
    };
    TESObjectLAND *pCellLand;   // 0x58
    float fWaterHeight;   // 0x60
    NavMeshArray *pNavMeshes;   // 0x68
    BSTArray<NiPointer<TESObjectREFR>,BSTArrayHeapAllocator> ReferencesA;   // 0x70
    __declspec(align(8)) uint8_t spAutoWater[0x8];   // BSTSmartPointer<BGSWaterCollisionManager::AutoWater,BSTSmartPointerIntrusiveRefCount>, 0x88
    __declspec(align(8)) uint8_t WaterSet[0x30];   // BSTSet<BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI,BSTSmartPointerIntrusiveR, 0x90
    BSSpinLock kSpinLock;   // 0xc0
    union
    {
        TESWorldSpace *pWorldSpace;   // 0xc8
        unsigned int iTempDataOffset;   // 0xc8
    };
    LOADED_CELL_DATA *pLoadedData;   // 0xd0
    BGSLightingTemplate *pLightingTemplate;   // 0xd8
    __declspec(align(8)) uint8_t hVisibilityData[0x8];   // BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVis, 0xe0
    unsigned int RootVisibilityCellID;   // 0xe8
    unsigned short usVisCalcDate;   // 0xec
    unsigned short usPreCombineDate;   // 0xee

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void GetDataAmbientColor(NiColor &);
    void SetDataDirectionalXY(unsigned int);
    void SetDataDirectionalZ(unsigned int);
    float GetDataDirectionalFade();
    void SetDataDirectionalFade(float);
    unsigned int GetDataFogNear();
    unsigned int GetDataFogFar();
    void GetDataFogFarColor(NiColor &);
    void SetDataFogNear(unsigned int);
    void SetDataFogFar(unsigned int);
    unsigned int GetDataFogHighNear();
    unsigned int GetDataFogHighFar();
    void GetDataFogHighNearColor(NiColor &);
    void SetDataFogNearPlane(float);
    void SetDataFogFarPlane(float);
    void SetDataFogHeightMid(float);
    void SetDataFogHeightRange(float);
    void SetDataFogFarHeightMid(float);
    void SetDataFogFarHeightRange(float);
    void SetDataFogPower(float);
    void SetDataFogClamp(float);
    void SetDataFogHighDensityScale(float);
    void SetDataClipDist(float);
    float GetDataLightFadeStart();
    void SetDataLightFadeStart(float);
    void SetDataLightFadeEnd(float);
    bool GetTransitionCell() const;
    float GetWorldX() const;
    float GetWorldY() const;
    const BGSDirectionalAmbientLightingColors *GetDataDirectionalAmbientColors() const;
    void GetDataDirectionalAmbientColors(void *, NiColor &, float &) const;
    float GetDataAmbientFresnel() const;
    TESGlobal *GetOwnershipGlobal() const;
    void SetCellOwnership(TESForm *);
    bool GetLandHeight(const NiPoint3 &, float &);
    void SetRegionList(TESRegionList *);
    BGSAcousticSpace *GetAcousticSpace();
    TESRegion *GetSkyRegion() const;
    void SetWaterType(TESWaterForm *);
    void CheckSkyCellActorsProcessLevel();
    bool GetShowSky() const;
    bool GetUseSkyLighting() const;
    bool GetSkyLightShadows() const;
    void SetPublic(bool);
    void SetTempPublic(bool);
    bool GetFullySeen();
    void SetFullySeen(bool);
    void SetCantWaitHere(bool);
    bool CantTravelFrom();
    void SetCantTravelFrom(bool);
    void SetPlayerFollowersCantWarpHere(bool);
    void SetHideLand(unsigned int, int);
    bool HasReferences() const;
    bool HasUndeletedReferences() const;
    static void PerformQueuedLoadedRefArrayOperations();
    void RemoveSkyActorRef(Actor *);
    void UpdateAllDecals();
    void ApplyAllDecals();
    void SetDecalsQueued(bool);
    void RegisterAllWaterRefs();
    void ProcessActorsAnimPose();
    void SaveGameTest();
    void SetAutoWater(void *);
    void *QAutoWater() const;
    void AddReferenceSimple(TESObjectREFR *);
    TESObjectREFR *GetFirstRefrType(unsigned char, bool);
    void SetTempDataOffset(TESFile *, unsigned int);
    unsigned int GetInteriorOffset(TESFile *);
    void SetInteriorOffset(TESFile *, unsigned int);
    static unsigned int GetHoursToRespawnCell();
    static unsigned int GetHoursToRespawnCellCleared();
    bool GetLocationCleared();
    void GetExteriorLocalMapTextureName(BSStringT<char,-1,DynamicMemoryManagementPol> &);
    void GetInteriorLocalMapTextureName(BSStringT<char,-1,DynamicMemoryManagementPol> &);
    bool LineSegmentIntersectsCell(const NiPoint3 &, const NiPoint3 &);
    float GetScaleBasedOnLocation(TESRegionPoint *, int, TESRegionObjectBase *);
    bool IsDefault();
    int RemoveDuplicateReferences();
    int RemoveDuplicateReferences(TESObjectREFR *);
    unsigned short QVisCalcDate() const;
    static void DefaultRenderTestCallback(void *, void *);
    static void SaveRenderFailureData(void *);
    NiNode *MarkerNode() const;
    static bool IsNodeCulled(int);
    static void SetNodeCulled(int, bool);
    void ClearPersistentRef3D();
    void ClearSeenData();
    static void UpdateSeenDataForPlayerLoc(const NiPoint3 &, TESObjectCELL *);
    void SetAllRefsLoaded();
    void ClearQueuedRefCount();
    void ClearCriticalQueuedRefCount();
    int GetQueuedDistantRefCount() const;
    void ClearQueuedDistantRefCount();
    void CullChildrenOfMultibounds(bool, int);
    void SetPortalGraph(BSPortalGraph *);
    void SetLightingTemplate(BGSLightingTemplate *);
    BGSLightingTemplate *GetLightingTemplate() const;
    unsigned int GetLightingTemplateInheritanceFlags();
    bool GetLightingTemplateInheritanceFlag(unsigned int) const;
    void SetLightingTemplateInheritanceFlag(unsigned int, bool);
    bool HasPrecomputedVisibilityData() const;
    void ShowGrass(bool);
    NiPoint3 GetAutoWaterLinearVelocity();
    NiPoint3 GetAutoWaterRotationalVelocity();
    const ExtraDataList &QExtra() const;
    ExtraDataList &QExtra();
    static void KillSDM();
    LOADED_CELL_DATA *GetLoadedData();
    static void PerformCellNodeAttachHelper(TESObjectREFR &, NiNode *, bool);
    static void KillStatics();
};   // 0xf0
