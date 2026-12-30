#include "f4_common.h"
#include <intrin.h>
#include "fields/TESObjectCELL.h"
#include "NiPoint3.h"
#include "types/BGSPrimitive.h"
#include "types/BSMultiBoundNode.h"
#include "types/BSTreeNode.h"
#include "types/NiNode.h"
#include "TESForm.h"
typedef uint64_t vfunc_t(...);

class BGSLoadedReferenceCollection;
class BGSObjectVisibilityManager;
class BGSTerrainManager;
class ExtraDataList;
class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace;
namespace TESObjectREFR_Events { void SendObjectLoaded(unsigned int, bool); }
void TESObjectCELL_DetachRefHelper(uint8_t *self,uint8_t *a1, uint8_t *a2, uint8_t *a3);
class BGSLoadedReferenceCollection {
public:
    void RemoveReference(::TESObjectREFR *);
};
class BGSObjectVisibilityManager {
public:
    void RemoveReference(::TESObjectREFR &);
};
class BGSTerrainManager {
public:
    static ::TESWorldSpace * GetLODWorld(::TESObjectCELL const *);
    void SetClipVolume(::BGSPrimitive *, ::NiPoint3 const &);
};
class ExtraDataList {
public:
    ::BGSPrimitive * GetPrimitive() const;
    ::TESWorldSpace * GetInteriorLODWorldSpace() const;
};
class TESObjectREFR {
public:
    static bool RemoveMasterParticleAddonNodes(::NiNode *);
    void RemoveLight(bool);
    void UnregisterFromPrecomputedVisibility() const;
    void AttachSound(bool);
    void RemoveWaterRefFromWaterSystem();
};
class TESWorldSpace {
public:
    ::BGSTerrainManager * GetTerrainManager(bool);
};

extern uint8_t * pLoadedReferenceCollection;
extern int64_t pLODClipVolume;
extern uint8_t NiPoint3_ZERO;
extern uint8_t BSTreeNode_ms_RTTI;

uint8_t * BSTSingletonImplicit_BGSObjectVisibilityManager_QInstance();

uint8_t * BSTObjectArena_Reserve_NiPointer_TESObjectREFR(uint8_t *);

char TESObjectREFR_IsDragonCrashMarker(uint64_t);

void TESObjectREFR_Events_SendCellAttachDetach(uint8_t *, bool);

inline uint8_t *GetExtra(uint8_t *r) { return *(uint8_t **)(r + 0x100); }
inline bool Bit1(uint8_t *p) { return (p[0x20] >> 1) & 1; }
inline bool OwnerBit1(uint8_t *r) { uint8_t *p = *(uint8_t **)(r + 0xf0); return p ? Bit1(p) : false; }
void TESObjectCELL_DetachRefHelper(uint8_t *self,uint8_t *arspRef, uint8_t *arOutObstaclesToRemove, uint8_t *arOutDoorsToRemove)
{
    uint8_t *v1;
    char v2;
    int64_t v3;
    uint8_t *this_00;
    uint8_t *this_01;
    uint8_t *v4;
    uint8_t *this_02;
    uint8_t *v5;
    uint8_t *this_03;
    int64_t *v6;
    uint8_t *v7;
    uint8_t *v8;

    v3 = (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)arspRef + 0x460)))(*(int64_t **)arspRef);
    if (v3 != 0) {
        ((::TESObjectREFR *)(*(uint8_t **)arspRef))->UnregisterFromPrecomputedVisibility();
    }
    if (*(int64_t *)(*(int64_t *)arspRef + 0xe0) == pLODClipVolume) {
        this_00 = ((uint8_t *)(::BGSTerrainManager::GetLODWorld((::TESObjectCELL const *)(self))));
        if (this_00 == (uint8_t *)0x0) {
            this_00 = ((uint8_t *)(((::ExtraDataList *)(*(uint8_t * *)&((fields::TESObjectCELL *)self)->spExtraList_pPtr))->GetInteriorLODWorldSpace()));
            if (this_00 == (uint8_t *)0x0) goto LAB;
        }
        this_01 = ((uint8_t *)(((::TESWorldSpace *)(this_00))->GetTerrainManager(false)));
        ((::BGSTerrainManager *)(this_01))->SetClipVolume((::BGSPrimitive *)((uint8_t *)0x0), *(::NiPoint3 const *)((uint8_t *)&NiPoint3_ZERO));
    }
LAB:
    TESObjectREFR_Events_SendCellAttachDetach(arspRef,false);
    ::TESObjectREFR_Events::SendObjectLoaded(*(uint32_t *)(*(int64_t *)arspRef + 0x14), false);
    ((::TESObjectREFR *)(*(uint8_t **)arspRef))->RemoveLight(false);
    if (((uint8_t)self[0x40] & 1) != 0) {
        v4 = ((uint8_t *)(((::ExtraDataList *)(GetExtra(*(uint8_t **)arspRef)))->GetPrimitive()));
        if (((v4 == (uint8_t *)0x0) || (*(int64_t *)(*(int64_t *)arspRef + 0xe0) == 0)) || (*(char *)(*(int64_t *)(*(int64_t *)arspRef + 0xe0) + 0x1a) != '\x1b')) goto LocalLAB;
    }
    (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)arspRef + 0x420)))(*(int64_t **)arspRef,0);
LocalLAB:
    this_02 = (uint8_t *)(*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)arspRef + 0x460)))(*(int64_t **)arspRef);
    if ((this_02 != (uint8_t *)0x0) && OwnerBit1(*(uint8_t **)arspRef)) {
        v5 = (uint8_t *)(*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)this_02 + 0x20)))(this_02);
        ::TESObjectREFR::RemoveMasterParticleAddonNodes((::NiNode *)(v5));
    }
    ((::BGSLoadedReferenceCollection *)(pLoadedReferenceCollection))->RemoveReference((::TESObjectREFR *)(*(uint8_t **)arspRef));
    v1 = *(uint8_t **)arspRef;
    this_03 = BSTSingletonImplicit_BGSObjectVisibilityManager_QInstance();
    ((::BGSObjectVisibilityManager *)(this_03))->RemoveReference(*(::TESObjectREFR *)(v1));
    v2 = (char)((*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)arspRef + 0x110)))(*(int64_t **)arspRef));
    if (v2 != '\0') {
        v6 = (int64_t *)(BSTObjectArena_Reserve_NiPointer_TESObjectREFR(arOutObstaclesToRemove));
        if (v6 != (int64_t *)0x0) {
            *v6 = *(int64_t *)arspRef;
            v3 = *(int64_t *)arspRef;
            if (v3 != 0) {
                _InterlockedIncrement((long *)&*(int *)(v3 + 0x28));
            }
            *v6 = v3;
        }
    }
    if (*(char *)(*(int64_t *)(*(int64_t *)arspRef + 0xe0) + 0x1a) == ' ') {
        v6 = (int64_t *)(BSTObjectArena_Reserve_NiPointer_TESObjectREFR(arOutDoorsToRemove));
        if (v6 != (int64_t *)0x0) {
            *v6 = *(int64_t *)arspRef;
            v3 = *(int64_t *)arspRef;
            if (v3 != 0) {
                _InterlockedIncrement((long *)&*(int *)(v3 + 0x28));
            }
            *v6 = v3;
        }
    }
    v2 = (char)((*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)arspRef + 0x188)))(*(int64_t **)arspRef));
    if (v2 != '\0') {
        ((::TESObjectREFR *)(*(uint8_t **)arspRef))->RemoveWaterRefFromWaterSystem();
    }
    v2 = TESObjectREFR_IsDragonCrashMarker(*(uint64_t *)arspRef);
    if (v2 != '\0') {
        ((::TESForm *)(*(uint8_t **)arspRef))->SetInGameFormFlags(0x10, false);
    }
    ((::TESObjectREFR *)(*(uint8_t **)arspRef))->AttachSound(false);
    if ((this_02 != (uint8_t *)0x0) && (*(char *)(*(int64_t *)(*(int64_t *)arspRef + 0xe0) + 0x1a) == '(')) { v7 = (uint8_t *)(*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)this_02 + 0x10)))(this_02); if (v7 == &BSTreeNode_ms_RTTI) { v8 = ((uint8_t *)(((::BSTreeNode *)(this_02))->GetMultiBoundNode())); *(uint32_t *)(*(int64_t *)(*(int64_t *)(v8 + 0x140) + 0x18) + 0x10) = 0; } } return; }
