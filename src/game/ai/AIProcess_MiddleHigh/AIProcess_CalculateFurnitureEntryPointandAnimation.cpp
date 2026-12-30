#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "NiPoint3.h"
#include "Actor.h"
#include "NiPointer.h"
#include "AIProcess.h"
#include "BSScrapArray.h"
#include "BSPathingLocation.h"
#include "BSReadWriteLock.h"
#include <math.h>
#include <float.h>
#include "SEX.h"
#include "types/ExtraDataList.h"

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> Handle;

typedef NiPointer<TESObjectREFR> RefPointer;
struct HandleEntry {
  unsigned state;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

// @f4-second-body 0x14000ab60
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(Handle &aHandle, RefPointer &spSmartPointerOut) {
  unsigned value = aHandle.iBits;
  if (value) {
    unsigned index = value & 0x1fffff;
    unsigned age = value & 0x3e00000;
    HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    spSmartPointerOut = static_cast<TESObjectREFR *>(static_cast<BSHandleRefObject*>(entry.spPointer));
    if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
        (spSmartPointerOut->m_uiRefCount >> 11) != index) {
      aHandle.iBits = 0;
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut != nullptr;
}

// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  unsigned value = aHandle.iBits;
  if (value) {
    unsigned index = value & 0x1fffff;
    unsigned age = value & 0x3e00000;
    HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    spSmartPointerOut = static_cast<Actor *>(static_cast<BSHandleRefObject*>(entry.spPointer));
    if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
        (spSmartPointerOut->m_uiRefCount >> 11) != index) {
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut != nullptr;
}

// The location destructor is called separately for each occupied array element.
extern void BSPathingLocation_dtor(BSPathingLocation* location);
template <class T> static inline void DestroyEntry(T* item) { item->~T(); }
static inline void DestroyEntry(BSPathingLocation* item) { BSPathingLocation_dtor(item); }

float GetAngleDelta(float afStartAngle, float afTargetAngle);
class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }
    BSReadWriteLock* pLock;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    ~BSScrapArray()
    {
        if (data) {
            T* items = static_cast<T*>(data);
            if (size) {
                uint32_t count = size;
                for (uint32_t i = 0; i != count; ++i) {
                    DestroyEntry(items++);
                }
            }
            this->Deallocate();
            size = 0;
        }
    }
    void reserve(uint32_t auiCount)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        InitialReserve(functor, auiCount, sizeof(T));
    }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(data)[auiIndex]; }
};

struct SubgraphIdentifier { const void* id; };
class TESIdleForm;
namespace InteractionUtils {
struct EntryData {
    NiPoint3 Location;
    const TESIdleForm* pFurnitureIdle;
    SubgraphIdentifier subgraph;
    float fHeading;
    float fLeftFootTime;
    float fRightFootTime;
};
struct MarkerData {
    uint32_t uiMarkerIndex;
    BSScrapArray<EntryData> EntryA;
};
}

struct ReferenceMethods {
    void* baseMethods[140];
    void* (*GetFurniture)(TESObjectREFR*);
    void* otherMethods[4];
    const TESRace* (*GetRace)(Actor*);
};
struct PlayerMethods {
    void* baseMethods[225];
    bool (*AllowOverride)(Actor*);
};
struct MovementMethods {
    void* baseMethods[3];
    void (*GetLocation)(const ActorState*, NiPoint3&);
};
// These slots are absent from the shared virtual declarations.
static inline const ReferenceMethods& ReferenceTable(TESObjectREFR& ref) {
    return **reinterpret_cast<const ReferenceMethods* const*>(&ref);
}
static inline void ActorLocation(const Actor& actor, NiPoint3& point) {
    const ActorState* state = &actor;
    (*reinterpret_cast<const MovementMethods* const*>(state))->GetLocation(state, point);
}

extern bool TESObjectREFR_IsPerch(const TESObjectREFR* self);
// The returned handle uses a caller-owned result slot after the object pointer.
extern ActorHandle* TESObjectREFR_GetMarkerUser(const TESObjectREFR* self, ActorHandle* result, unsigned index, bool ignoreReservations);
extern void AIProcess_LoadFurnitureSubGraph(AIProcess* self, const Actor& actor, TESObjectREFR& furniture, bool resetPlayed);
extern void AIProcess_CalculateAndStoreWalkingFurnitureEntryInfo(AIProcess* self, float leftTime, float rightTime);
extern SEX Actor_GetAnimationSex(const Actor* self);
extern bool InteractionUtils_GetAllAvailableEntryPoints(TESObjectREFR& arInteractingObject, const TESRace& arInteractingRace,
                          SEX aInteractingSex, bool abForPlayer, bool abCollideWithPlayer,
                          TESObjectREFR& arInteractionObject, BSScrapArray<InteractionUtils::MarkerData>& arMarkerDataA);

extern Actor* TESObjectREFR_pPlayerRefr;
extern Actor* pPlayer_2;
extern float fApproximateDistanceToWalkSpeedFromStanding_uValue_str;
extern float fFurnitureWalkingEntryMinAcceptableDistance_uValue_str;
extern float DEG_90_AIProcess_MiddleHigh;

struct MiddleHighProcessData {
    char reserved000[0xdc];
    NiPoint3 FurniturePathPoint;
    char reserved0e8[0x2bc];
    Handle hCurrentFurniture;
    char reserved3a8[0x18];
    const TESIdleForm* pFurnitureIdle;
    char reserved3c8[0x50];
    float fFurnitureAngle;
    float fFurnitureEntryFootstepDeltaTarget;
    char reserved420[0x50];
    SubgraphIdentifier CurrentFurnitureSubgraphID;
    uint32_t iCurrentFurnitureMarkerId;
};

// The process object arrives first. Its shared declaration has no entry selection method.
// src: PC_PDB_2019 0x140e75840
bool CalculateFurnitureEntryPointandAnimation(AIProcess* self, Actor& arActor, bool abPreferStandingEnters)
{
    bool bresult = false;
    if (self->pMiddleHigh) {
        NiPointer<TESObjectREFR> spfurniture;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(self->pMiddleHigh->hCurrentFurniture, spfurniture);
        if (spfurniture) {
            if (TESObjectREFR_IsPerch(spfurniture)) {
                bresult = true;
                self->pMiddleHigh->iCurrentFurnitureMarkerId = 0;
                self->pMiddleHigh->CurrentFurnitureSubgraphID.id = 0;
                self->pMiddleHigh->pFurnitureIdle = 0;
                self->pMiddleHigh->FurniturePathPoint = NiPoint3::ZERO;
                self->pMiddleHigh->fFurnitureAngle = 0.0f;
            } else if (ReferenceTable(*spfurniture).GetFurniture(spfurniture)) {
                BSScrapArray<InteractionUtils::MarkerData> markersA;
                bool bplayerOverride = &arActor == TESObjectREFR_pPlayerRefr &&
                    (*reinterpret_cast<PlayerMethods**>(pPlayer_2))->AllowOverride(pPlayer_2);
                BSAutoReadLock locker(spfurniture->spExtraList.pPtr->ExtraRWLock);
                const TESRace* prace = ReferenceTable(arActor).GetRace(&arActor);
                if (prace)
                    InteractionUtils_GetAllAvailableEntryPoints(arActor, *prace, Actor_GetAnimationSex(&arActor), &arActor == TESObjectREFR_pPlayerRefr, false, *spfurniture, markersA);
                if (markersA.size) {
                    float fbestDist = FLT_MAX;
                    uint32_t uiMarker = 0xffffffff;
                    uint32_t uiEntry = 0xffffffff;
                    float fbestTurnDist = FLT_MAX;
                    uint32_t uiTurnMarker = 0xffffffff;
                    uint32_t uiTurnEntry = 0xffffffff;
                    float fbestWalkDist = FLT_MAX;
                    uint32_t uiWalkMarker = 0xffffffff;
                    uint32_t uiWalkEntry = 0xffffffff;
                    BSScrapArray<BSPathingLocation> pathinglocationsArray;
                    pathinglocationsArray.reserve(32);
                    for (uint32_t i = 0; i < markersA.size; ++i) {
                        ActorHandle userHandle;
                        const ActorHandle& user =
                            *TESObjectREFR_GetMarkerUser(spfurniture, &userHandle, markersA[i].uiMarkerIndex, true);
                        NiPointer<Actor> spuser;
                        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(user, spuser);
                        if (!spuser || spuser == &arActor || bplayerOverride) {
                            uint32_t j = 0;
                            if (j < markersA[i].EntryA.size) {
                                do {
                                    const InteractionUtils::EntryData& entry = markersA[i].EntryA[j];
                                    bool bstanding = entry.fLeftFootTime == FLT_MAX && entry.fRightFootTime == FLT_MAX;
                                    bool bwalking = abPreferStandingEnters && !bstanding;
                                    bool bturn = false;
                                    NiPoint3 vactorLoc = NiPoint3::ZERO;
                                    ActorLocation(arActor, vactorLoc);
                                    NiPoint3 vactorToEntry = entry.Location - vactorLoc;
                                    float fdistSq = vactorToEntry.x * vactorToEntry.x;
                                    fdistSq += vactorToEntry.y * vactorToEntry.y;
                                    fdistSq += vactorToEntry.z * vactorToEntry.z;
                                    if (!bstanding) {
                                        float fradius = fFurnitureWalkingEntryMinAcceptableDistance_uValue_str + fApproximateDistanceToWalkSpeedFromStanding_uValue_str;
                                        if (fdistSq < fradius * fradius)
                                            bturn = true;
                                        else if (vactorToEntry.x != 0.0f || vactorToEntry.y != 0.0f)
                                            bturn = fabsf(GetAngleDelta(entry.fHeading,
                                                vactorToEntry.GetZAngleFromVector())) > DEG_90_AIProcess_MiddleHigh;
                                    }
                                    if (bturn || bwalking) {
                                        if (bwalking && fdistSq < fbestWalkDist) {
                                            fbestWalkDist = fdistSq;
                                            uiWalkMarker = i;
                                            uiWalkEntry = j;
                                        }
                                        if (bturn && fdistSq < fbestTurnDist) {
                                            fbestTurnDist = fdistSq;
                                            uiTurnMarker = i;
                                            uiTurnEntry = j;
                                        }
                                    } else if (fdistSq < fbestDist) {
                                        uiMarker = i;
                                        uiEntry = j;
                                        fbestDist = fdistSq;
                                    }
                                } while (++j < markersA[i].EntryA.size);
                            }
                        }
                    }
                    // Prefer a turn over a walking entry when no direct entry is available.
                    if (uiEntry == 0xffffffff && uiTurnEntry != 0xffffffff) {
                        uiMarker = uiTurnMarker;
                        uiEntry = uiTurnEntry;
                    }
                    if (uiEntry == 0xffffffff && uiWalkEntry != 0xffffffff) {
                        uiMarker = uiWalkMarker;
                        uiEntry = uiWalkEntry;
                    }
                    if (uiEntry != 0xffffffff) {
                        if (markersA[uiMarker].EntryA[uiEntry].subgraph.id)
                            AIProcess_LoadFurnitureSubGraph(self, arActor, *spfurniture, true);
                        self->pMiddleHigh->iCurrentFurnitureMarkerId = markersA[uiMarker].uiMarkerIndex;
                        self->pMiddleHigh->CurrentFurnitureSubgraphID = markersA[uiMarker].EntryA[uiEntry].subgraph;
                        self->pMiddleHigh->pFurnitureIdle = markersA[uiMarker].EntryA[uiEntry].pFurnitureIdle;
                        self->pMiddleHigh->FurniturePathPoint = markersA[uiMarker].EntryA[uiEntry].Location;
                        self->pMiddleHigh->fFurnitureAngle = markersA[uiMarker].EntryA[uiEntry].fHeading;
                        const InteractionUtils::EntryData& chosen = markersA[uiMarker].EntryA[uiEntry];
                        if ((chosen.fLeftFootTime != FLT_MAX || chosen.fRightFootTime != FLT_MAX) && !abPreferStandingEnters) {
                            AIProcess_CalculateAndStoreWalkingFurnitureEntryInfo(self, chosen.fLeftFootTime, chosen.fRightFootTime);
                        } else {
                            if (self->pMiddleHigh)
                                self->pMiddleHigh->fFurnitureEntryFootstepDeltaTarget = -1.f;
                        }
                        bresult = true;
                    }
                }
            }
        }
    }
    return bresult;
}
