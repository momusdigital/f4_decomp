// TESWaterSystem: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"
#include "NiAVObject.h"
#include "NiPoint2.h"
#include "NiPointer.h"

class BSCullingProcess;
class BSFixedString;
class BSMultiBoundAABB;
class BSMultiBoundNode;
class NiAVObject;
class NiNode;
class NiPlane;
class NiPoint3;
class TESObjectCELL;
class TESWaterDisplacement;
class TESWaterForm;
class TESWaterNormals;
class TESWaterObject;
class TESWaterReflections;
class TESWorldSpace;

class BSGeometryListCullingProcess;
class TESObjectREFR;
class TESWaterSystem : public BSTSingletonSDM<TESWaterSystem,BSTSingletonSDMOpStaticBuffer>
{
public:
    void UpdateWaterSystem(BSCullingProcess *);
    void UpdateWaterDisplacementGeometry();
    void UpdateWaterDisplacementSimulation();
    void AddWaterRecurse(NiAVObject *, TESWaterForm *, float, const BSTArray<NiPointer<BSMultiBoundAABB>,BSTArrayHeapAllocator> *, bool, bool);
    bool AddWater(NiAVObject *, TESWaterForm *, float, const BSTArray<NiPointer<BSMultiBoundAABB>,BSTArrayHeapAllocator> *, bool, bool);
    void RemoveWaterRecurse(NiAVObject *);
    bool RemoveWater(NiAVObject *);
    void DisplayWater(bool, bool, bool);
    NiNode *GetWaterRoot();
    void SetCurrentWaterType(TESWaterForm *);
    bool IsWaterObjectVisible(NiAVObject *);
    bool ComputeWaterVisibility(TESWaterObject *, const NiPoint3 &, BSCullingProcess *);
    TESWaterReflections *FindWaterReflection(const NiPlane &);
    TESWaterReflections *FindWaterReflectionSkyOnly();
    TESWaterReflections *FindWaterReflectionCubeMap(bool);
    TESWaterNormals *FindWaterNormals(const TESWaterForm *);
    TESWaterDisplacement *FindWaterDisplacement(const float, const TESWaterForm *);
    void RemoveLODWater(NiAVObject *, NiNode *, BSMultiBoundNode *);
    bool EnableWaterSystem();
    bool DisableWaterSystem(bool, bool);
    void SetUnderwaterVariables(bool, float);
    void HideAllDisplacementWater();
    void ResetAllStencilBits();
    void ToggleWaterRipples(bool, float);
    NiAVObject *CreateDisplacementGeometry(const NiPoint3 &);

    BSFixedString *pTag;   // 0x8
    int iAccumulationCount;   // 0x10
    int iGlobalGetWaterGeometryCount;   // 0x14
    BSTArray<NiPointer<TESWaterObject>,BSTArrayHeapAllocator> WaterObjects;   // 0x18
    BSTArray<NiPointer<TESWaterReflections>,BSTArrayHeapAllocator> WaterReflections;   // 0x30
    BSTArray<NiPointer<TESWaterNormals>,BSTArrayHeapAllocator> WaterNormals;   // 0x48
    BSTArray<NiPointer<TESWaterDisplacement>,BSTArrayHeapAllocator> WaterDisplacements;   // 0x60
    float fBlendTimer;   // 0x78
    NiPoint2 fLastDisplaceOffset;   // 0x7c
    NiPointer<NiNode> spWaterRoot;   // 0x88
    TESWaterForm *pCurrentWaterType;   // 0x90
    unsigned int uiNumExteriorReflectionsAllowed;   // 0x98
    unsigned int uiNumInteriorReflectionsAllowed;   // 0x9c
    TESWorldSpace *pCustomWorldSpace;   // 0xa0
    bool bWaterEnabled;   // 0xa8
    int iLODWaterObjects;   // 0xac
    bool bUnderWater;   // 0xb0
    bool bPartiallyUnderWater;   // 0xb1
    bool bWaterVisible;   // 0xb2
    unsigned int iLastFrameCounter;   // 0xb4
    float fCameraWaterHeight;   // 0xb8
    bool bForceWaterUpdate;   // 0xbc
    bool bDisplayWaterSoundPlacement;   // 0xbd
    bool bForceWaterSettings;   // 0xbe
    bool bWaterRipplesEnabled;   // 0xbf
    bool bClearDisplacementSimulation;   // 0xc0
    int iMaxActorDisplacement;   // 0xc4
    int iActiveWaterGroups;   // 0xc8
    float fTimeSinceLastRipplePlaced;   // 0xcc
    __declspec(align(8)) uint8_t WadingWaterMap[0x20];   // NiTPointerMap<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,WadingWaterData *>, 0xd0
    __declspec(align(8)) uint8_t ActorsInWaterList[0x18];   // NiTPointerListSingleThread<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >, 0xf0
    bool bSkipNextUpdate;   // 0x108
    TESObjectCELL *pLastWaterCell;   // 0x110
    BSSpinLock WaterLock;   // 0x118
    NiPointer<NiAVObject> spDefaultDisplacementWaterObject;   // 0x120

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void ResetWaterDisplacementSimulation();
    void MoveWater(NiAVObject *);
    void ClearWaterRoot();
    NiAVObject *GetWaterGeometry(TESObjectREFR *);
    bool IsWaterVisible();
    void AddLODWater(NiAVObject *, TESWorldSpace *, NiNode *, BSMultiBoundNode *, bool);
    static void UpdateWaterSystemCallback(BSGeometryListCullingProcess *);
    bool GetWaterEnabled() const;
    TESObjectCELL *GetLastWaterCell();
    void AddRipple(const NiPoint3 &, float);
};   // 0x128
