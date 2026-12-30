#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_LoadedAreaBound
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include "Actor.h"
#include "BSSpinLock.h"
#include "BSPathingLocation.h"
#include <float.h>
#include "types/TESObjectCELL.h"

class TES;
class TESWorldSpace;

// The primary reference table continues after the form methods.
struct ReferenceLocationTable {
    void* formMethods[74];
    void* predestroy;
    void* preModelLoaderQueueing;
    void* getEditorLocation;
    bool (*GetEditorLocation)(TESObjectREFR*, NiPoint3&, NiPoint3&, TESForm*&, TESForm*);
};

struct FindTriangleForLocationFilter {
    const void* vtable;
};
struct FindTriangleForLocationFilterCheckDeltaZ : FindTriangleForLocationFilter {
    float fMaxDistAbove, fMaxDistBelow;
};
class Pathing {
public:
    BSPathingLocation MakePathingLocation(const NiPoint3&, TESObjectCELL*);
};

extern TES* tes_2;
extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;
extern const char FindTriangleForLocationFilterCheckDeltaZ_vftable;
extern float fBS2HkScaleSC_LoadedAreaBound;
extern const float fHk2BSScaleSC_LoadedAreaBound;
extern TESObjectCELL* TES_GetCellForPoint(TES*, NiPoint3);
extern bool BSPathingLocation_ResolveNavMeshLocation_FindTriangleForLocationFilter(BSPathingLocation*, FindTriangleForLocationFilter&);
extern TESObjectCELL* Actor_GetEditorLocationInteriorCell(Actor*);
extern bool Pathing_GetNavMeshZForLocation(Pathing*, const NiPoint3&, TESObjectCELL*, TESWorldSpace*, float&);
extern void TESObjectCELL_GetCOCPlacementInfo(TESObjectCELL*, NiPoint3&, NiPoint3&, bool);
// The location destructor takes only the address of the returned object.
extern void BSPathingLocation_dtor(BSPathingLocation*);

static __forceinline Actor* AsActor(TESObjectREFR* ref)
{
    return ref->cFormType == 0x41 ? static_cast<Actor*>(ref) : 0;
}

class LoadedAreaBound {
    void* vtable;
    hkAabb bounds;
    TESObjectCELL* cell;
protected:
    void FindWarpLocation(TESObjectREFR*, const NiPoint3&, NiPoint3&, const hkAabb&);
};

// src: PC_PDB_2019 0x140638900
void LoadedAreaBound::FindWarpLocation(TESObjectREFR* apRef, const NiPoint3& arCurLoc,
                                      NiPoint3& arWarpLoc, const hkAabb& arBodyAabb)
{
    TESForm* plocForm = 0;
    TESObjectCELL* parent = apRef ? apRef->pParentCell : 0;
    if (!parent || ((unsigned char)(parent->iFormFlags >> 13) & 1))
        parent = TES_GetCellForPoint(tes_2, arCurLoc);
    if (!parent)
        parent = cell;

    Actor* actor = apRef ? AsActor(apRef) : 0;
    NiPoint3 tmpLoc(arCurLoc);
    NiPoint3 rot;
    bool found = false;
    if (apRef) {
        FindTriangleForLocationFilterCheckDeltaZ filterToUse;
        filterToUse.vtable = &FindTriangleForLocationFilterCheckDeltaZ_vftable;
        filterToUse.fMaxDistAbove = FLT_MAX;
        filterToUse.fMaxDistBelow = FLT_MAX;
        BSPathingLocation pathingLoc = BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(tmpLoc, parent);
        if (BSPathingLocation_ResolveNavMeshLocation_FindTriangleForLocationFilter(&pathingLoc, filterToUse) && pathingLoc.usTriangle != 0xffff) {
            tmpLoc = pathingLoc.Location;
            arWarpLoc = tmpLoc;
            found = true;
        } else if (actor) {
            if (Actor_GetEditorLocationInteriorCell(actor) == cell) {
                arWarpLoc = NiPoint3(actor->EditorLocCoord);
                found = true;
            }
        } else if ((*reinterpret_cast<ReferenceLocationTable**>(apRef))->GetEditorLocation(
                       apRef, tmpLoc, rot, plocForm, 0)) {
            TESObjectCELL* editorCell = TES_GetCellForPoint(tes_2, tmpLoc);
            if (editorCell && editorCell->cCellState == 8) {
                arWarpLoc = tmpLoc;
                found = true;
            }
        }
        BSPathingLocation_dtor(&pathingLoc);
    }
    if (found) {
        hkVector4 warpLoc;
        warpLoc(0) = fBS2HkScaleSC_LoadedAreaBound * arWarpLoc.x;
        warpLoc(1) = fBS2HkScaleSC_LoadedAreaBound * arWarpLoc.y;
        warpLoc(2) = fBS2HkScaleSC_LoadedAreaBound * arWarpLoc.z;
        warpLoc(3) = 0.0f;
        found = bounds.containsPoint(warpLoc) > 0;
    }
    // Clamp the body to the loaded bounds when the preferred location is outside.
    if (!found) {
        hkVector4 low, high, offset;
        low.setSub(bounds.m_min, arBodyAabb.m_min);
        high.setSub(bounds.m_max, arBodyAabb.m_max);
        hkVector4 zero;
        zero.setZero();
        hkVector4Comparison below = low.greater(zero);
        offset.setSelect(below, low, zero);
        offset.setSelect(high.less(zero), high, offset);
        NiPoint3 delta;
        delta.x = offset.getComponent(0).getReal() * fHk2BSScaleSC_LoadedAreaBound;
        delta.y = offset.getComponent(1).getReal() * fHk2BSScaleSC_LoadedAreaBound;
        delta.z = offset.getComponent(2).getReal() * fHk2BSScaleSC_LoadedAreaBound;
        arWarpLoc = arCurLoc + delta;
        if (below.anyIsSet<hkVector4ComparisonMask::MASK_Z>()) {
            tmpLoc = arWarpLoc;
            float fheightNavMesh;
            if (apRef && Pathing_GetNavMeshZForLocation(BSTSingletonSDMBase_pinstanceS_Pathing, arWarpLoc, parent,
                                      (parent->sCellFlags & 1) ? 0 : parent->pWorldSpace, fheightNavMesh))
                arWarpLoc.z = fheightNavMesh + 0.1f;
            else if (parent)
                TESObjectCELL_GetCOCPlacementInfo(parent, arWarpLoc, rot, false);
        }
    }
}
