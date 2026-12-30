#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "Actor.h"
#include "ActorValue.h"
#include "BSIntrusiveRefCounted.h"
#include "NiPointer.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "NiAVObject.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "types/TBO_InstanceData.h"
#include "types/BGSBodyPartData.h"
#include "enums/BGSBodyPartDefs.h"

namespace BGSBodyPartDefs {
}
using BGSBodyPartDefs::CAUSE_OF_DEATH;
class TESRace;
class SpellItem;
class TESBoundObject;
class Explosion;
class ActorValueInfo;
class BGSObjectInstance;
class HitData;

class BGSBodyPart {
  public:
    unsigned char partData[0x114];
    unsigned char flags;
    unsigned char type;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;
class HitData {
  public:
    char hitDetails[0x40];
    ActorHandle hAggressor;
    unsigned pad44;
    ObjectRefHandle hSourceRef;
    char attackDetails[0xc4 - 0x4c];
    unsigned flags;
    unsigned equipIndex;
    unsigned padCC;
    int limb;
    bool IsExplosionHit() const { return ((flags >> 5) & 1) != 0; }
    ActorHandle GetAggressor() const { return hAggressor; }
    ObjectRefHandle GetSourceRef() const { return hSourceRef; }
};

class TESRace {
  public:
    char raceData[0x1d8];
    unsigned flags;
};
struct ReferenceMethods {
    void *formMethods[126];
    bool (*IsEssentialOrProtected)(Actor *);
    void *referenceMethods[12];
    NiAVObject *(*Get3D)(Actor *, bool);
    void *modelMethods[5];
    TESRace *(*GetRace)(Actor *);
    void *raceMethods[34];
    Explosion *(*AsExplosion)(TESObjectREFR *);
};

static inline const ReferenceMethods *Methods(const TESObjectREFR *ref) {
    return *reinterpret_cast<const ReferenceMethods *const *>(ref);
}
static inline bool IsFlag18(const Actor *actor) { return ((actor->uiFlags >> 18) & 1) != 0; }

struct HandleEntry {
    unsigned state;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
    unsigned value = aHandle.iBits;
    if (value) {
        unsigned index = value & 0x1fffff;
        unsigned age = value & 0x3e00000;
        HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        BSHandleRefObject *reference = entry.spPointer;
        spSmartPointerOut = static_cast<Actor *>(reference);
        if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
            (spSmartPointerOut->m_uiRefCount >> 11) != index) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut != 0;
}

// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
    unsigned value = aHandle.iBits;
    if (value) {
        unsigned index = value & 0x1fffff;
        unsigned age = value & 0x3e00000;
        HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        BSHandleRefObject *reference = entry.spPointer;
        spSmartPointerOut = static_cast<TESObjectREFR *>(reference);
        if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
            (spSmartPointerOut->m_uiRefCount >> 11) != index) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut != 0;
}

class BGSObjectInstance {
  public:
    TESForm *object;
    TBO_InstanceData *instanceData;
    BGSObjectInstance(TESForm *apObject, TBO_InstanceData *apInstanceData);
    ~BGSObjectInstance() {
        TBO_InstanceData *pData = instanceData;
        if (pData && !pData->DecRef())
            delete pData;
    }
};
struct WeaponInstance {
    TESBoundObject *object;
    TBO_InstanceData *instanceData;
    ~WeaponInstance() {
        TBO_InstanceData *pData = instanceData;
        if (pData && !pData->DecRef())
            delete pData;
    }
};

class ChunkQueue : private BSTObjectArenaScrapAllocBase {
  public:
    struct Page {
        int entries[32];
        Page *next;
    };
    Page *head;
    Page **next;
    Page *tail;
    Page *freePages;
    int *endPos;
    int *beginPos;
    unsigned size;
    ChunkQueue() : head(0), next(&head), tail(0), freePages(0), endPos(0), beginPos(0), size(0) {}
    ~ChunkQueue();
    struct Iterator {
        int *value;
        Page *page;
        Iterator(int *apValue, Page *apPage) : value(apValue), page(apPage) {}
        void advance() {
            if (++value >= page->entries + 32) {
                page = page->next;
                if (page)
                    value = page->entries;
            }
        }
    };
    Iterator end() const {
        int *current = endPos;
        if (tail && current >= tail->entries + 32 && tail->next)
            current = tail->next->entries;
        return Iterator(current, 0);
    }
    Iterator begin() const { return beginPos == endPos ? end() : Iterator(head ? beginPos : 0, head); }
    __forceinline bool Contains(int aeLimb) const {
        Iterator it = begin();
        Iterator last = end();
        for (; it.value != last.value; it.advance())
            if (*it.value == aeLimb)
                return true;
        return false;
    }
};

struct ExplodedLimb {
    int limb;
    char limbData[0x14];
};
struct ExplodedLimbArray : BSTArrayHeapAllocator, BSTArrayBase {
    struct Iterator {
        const ExplodedLimb *current;
        Iterator(const ExplodedLimb *value) : current(value) {}
        bool operator!=(const Iterator &rhs) const { return current != rhs.current; }
        Iterator &operator++() {
            ++current;
            return *this;
        }
        const ExplodedLimb &operator*() const { return *current; }
    };
    bool empty() const { return size == 0; }
    Iterator begin() const { return empty() ? 0 : static_cast<const ExplodedLimb *>(data); }
    Iterator end() const { return empty() ? 0 : static_cast<const ExplodedLimb *>(data) + size; }
};

// GetActorHandle writes the handle through the second register and returns its address.
struct ActorAccess {
    ActorHandle *Actor_GetActorHandle(ActorHandle &result);
};
class BGSDismembermentManager {
  public:
    // The manager receives the address returned by GetActorHandle.
    void GatherQueuedBodyPartsForDismemberment(const ActorHandle &ahActor, ChunkQueue &arQueuedBodyParts);
};

struct DismemberBodyPart {
    NiAVObject *&pactorRoot;
    Actor *pthis;
    const HitData &arData;
    bool &bsubsegdmg;
    const BGSObjectInstance &arDeathObject;
    CAUSE_OF_DEATH &aeCause;
    DismemberBodyPart(NiAVObject *&root, Actor *actor, const HitData &hit, bool &subsegmentDamage,
                      const BGSObjectInstance &deathObject, CAUSE_OF_DEATH &cause)
        : pactorRoot(root), pthis(actor), arData(hit), bsubsegdmg(subsegmentDamage),
          arDeathObject(deathObject), aeCause(cause) {}
    void Actor_lambda_7773402c_operator_call(BGSBodyPart *apBodyPart, bool abDismember, bool abExplode, bool abTorso,
                       bool abBloodyMess) const;
};
struct ExplodeLimbs {
    ChunkQueue &queuedBodyParts;
    bool &bsubsegdmg;
    bool &bexplode;
    bool &bdismember;
    bool &bexplodetorso;
    Actor *pthis;
    const HitData &arData;
    const BGSObjectInstance &arDeathObject;
    bool &bbloodymess;
    DismemberBodyPart &dismemberBodyPart;
    ExplodeLimbs(ChunkQueue &queue, bool &subsegmentDamage, bool &explode, bool &dismember,
                 bool &explodeTorso, Actor *actor, const HitData &hit, const BGSObjectInstance &deathObject,
                 bool &bloodyMess, DismemberBodyPart &applyPart)
        : queuedBodyParts(queue), bsubsegdmg(subsegmentDamage), bexplode(explode), bdismember(dismember),
          bexplodetorso(explodeTorso), pthis(actor), arData(hit), arDeathObject(deathObject),
          bbloodymess(bloodyMess), dismemberBodyPart(applyPart) {}
};

extern Actor *TESObjectREFR_pPlayerRefr;
extern BGSBodyPartData *BGSBodyPartData_pPlayerBodyPartData;
extern BGSBodyPartData *BGSBodyPartData_pDefaultBodyPartData;
extern bool bDisableAllGore_uValue_str;
extern BGSDismembermentManager *BSTSingletonSDMBase_pinstanceS_BGSDismembermentManager;
static inline BGSDismembermentManager &GetDismembermentManager() { return *BSTSingletonSDMBase_pinstanceS_BGSDismembermentManager; }

extern BGSBodyPartData *TESRace_GetBodyPartData(const TESRace *self);
extern ActorValue &BSTSingletonImplicit_ActorValue_QInstance();
static inline const ActorValueInfo &GetBloodyMessValue() {
    ActorValue &rActorValue = BSTSingletonImplicit_ActorValue_QInstance();
    return *rActorValue.pBLOODY_MESS;
}
// Both limb queries take the same 32-bit ID from the hit record.
extern bool TESObjectREFR_GetDismembermentAppliedTo3D(TESObjectREFR *self, int aeLimb);
extern BGSBodyPart *BGSBodyPartData_GetBodyPart_BGSBodyPartDefs(const BGSBodyPartData *self, int aType);
extern void CheckLimbExplodeOrDismember(Actor *apActor, const BGSBodyPart *apBodyPart, const HitData &arData,
                          const BGSObjectInstance &arDismemberObject, bool abBloodyMess, bool &arbDismember,
                          bool &arbExplode);
// The entry point ID occupies the first 32-bit argument.
extern bool BGSEntryPoint_HandleEntryPoint(int aeEntryPoint, Actor *apActor, ...);
extern void Actor_ApplySpell(Actor *self, SpellItem *apSpell, Actor *apCaster, TESBoundObject *apSource);
// The returned array holds 24-byte records and a count after the heap allocator.
extern const ExplodedLimbArray *Explosion_GetAffectedLimbArray(Explosion *self, TESObjectREFR *apTarget);
// The traversal takes the address of the captured state as its second argument.
extern void BGSBodyPartData_ForEachPart_lambda_bc9255b1(BGSBodyPartData *self, const ExplodeLimbs &arFunctor);
// The member call passes the result buffer before the four-byte equip index.
struct WeaponSource {
    WeaponInstance Actor_GetCurrentWeapon(unsigned aEquipIndex) const;
};

// The actor arrives first. The shared Actor declaration omits this member.
// src: PC_PDB_2019 0x140d9da90
void DismemberLimbs(Actor *self, const HitData &arData, const BGSObjectInstance &arDeathObject,
                    CAUSE_OF_DEATH aeCause, bool abForceBloodyMess, bool abForceDismember,
                    bool abForceExplode) {
    if (self == TESObjectREFR_pPlayerRefr && !self->nLifeState)
        return;
    NiAVObject *pactorRoot = Methods(self)->Get3D(self, false);
    BGSBodyPartData *pbodyPartData = 0;
    if (BGSBodyPartData_pPlayerBodyPartData && self == TESObjectREFR_pPlayerRefr)
        pbodyPartData = BGSBodyPartData_pPlayerBodyPartData;
    TESRace *prace = Methods(self)->GetRace(self);
    if (!pbodyPartData) {
        if (prace)
            pbodyPartData = TESRace_GetBodyPartData(prace);
        if (!pbodyPartData)
            pbodyPartData = BGSBodyPartData_pDefaultBodyPartData;
    }
    bool bsubsegdmg = ((self->pRace->flags >> 12) & 1) != 0;
    DismemberBodyPart dismemberBodyPart(pactorRoot, self, arData, bsubsegdmg, arDeathObject, aeCause);
    if (!pactorRoot || !pbodyPartData || bDisableAllGore_uValue_str || IsFlag18(self) ||
        Methods(self)->IsEssentialOrProtected(self))
        return;

    NiPointer<Actor> spaggressor;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(arData.GetAggressor(), spaggressor);
    NiPointer<TESObjectREFR> spsourceRef;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(arData.GetSourceRef(), spsourceRef);
    Explosion *pexplosion = spsourceRef ? Methods(spsourceRef)->AsExplosion(spsourceRef) : 0;
    bool bbloodymess =
        abForceBloodyMess || (spaggressor && spaggressor->GetActorValue(GetBloodyMessValue()) > 0.0f);
    bool bexplosionhit = arData.IsExplosionHit();
    ChunkQueue queuedBodyParts;
    ActorHandle handle;
    GetDismembermentManager().GatherQueuedBodyPartsForDismemberment(*reinterpret_cast<ActorAccess *>(self)->Actor_GetActorHandle(handle),
                                            queuedBodyParts);
    bool bapplied = TESObjectREFR_GetDismembermentAppliedTo3D(self, arData.limb);
    bool bexplode;
    bool bdismember;
    if (bexplosionhit && bbloodymess && !bapplied && arData.limb == 0) {
        bool bqueued = queuedBodyParts.Contains(0);
        BGSBodyPart *ptorso = BGSBodyPartData_GetBodyPart_BGSBodyPartDefs(pbodyPartData, BGSBodyPartDefs::LIMB_TORSO);
        bool bexplodetorso = abForceExplode;
        bool dismember = false;
        if (!bqueued)
            CheckLimbExplodeOrDismember(self, ptorso, arData, arDeathObject, bbloodymess, dismember, bexplodetorso);
        const bool bdismembertorso = dismember;
        if (bexplodetorso) {
            BGSBodyPartData_ForEachPart_lambda_bc9255b1(pbodyPartData,
                          ExplodeLimbs(queuedBodyParts, bsubsegdmg, bexplode, bdismember, bexplodetorso, self,
                                       arData, arDeathObject, bbloodymess, dismemberBodyPart));
            bool bvalid = !bsubsegdmg || (ptorso->flags & 0x10);
            if (!bqueued && bvalid)
                dismemberBodyPart.Actor_lambda_7773402c_operator_call(ptorso, bdismembertorso, bexplodetorso, bexplodetorso,
                                                bbloodymess);
            if (spaggressor) {
                SpellItem *pspell = 0;
                BGSObjectInstance thisInstance(self, 0);
                WeaponInstance weapon = reinterpret_cast<WeaponSource *>(spaggressor.operator->())
                                            ->Actor_GetCurrentWeapon(arData.equipIndex);
                BGSEntryPoint_HandleEntryPoint(0x88, spaggressor.operator->(), &weapon, &thisInstance, &pspell);
                if (pspell)
                    Actor_ApplySpell(self, pspell, spaggressor, weapon.object);
            }
        }
    } else if (pexplosion) {
        const ExplodedLimbArray *plimbs = Explosion_GetAffectedLimbArray(pexplosion, self);
        for (const ExplodedLimb &affected : *plimbs) {
            BGSBodyPart *ppart = BGSBodyPartData_GetBodyPart_BGSBodyPartDefs(pbodyPartData, affected.limb);
            if (ppart) {
                bool bqueued = queuedBodyParts.Contains(ppart->type);
                bool bvalid = !bsubsegdmg || (ppart->flags & 0x10);
                if (ppart->type && !bqueued && bvalid) {
                    bexplode = abForceExplode;
                    bdismember = bexplosionhit;
                    CheckLimbExplodeOrDismember(self, ppart, arData, arDeathObject, bbloodymess, bdismember, bexplode);
                    dismemberBodyPart.Actor_lambda_7773402c_operator_call(ppart, bdismember, bexplode, false, bbloodymess);
                }
            }
        }
    } else {
        BGSBodyPart *ppart = BGSBodyPartData_GetBodyPart_BGSBodyPartDefs(pbodyPartData, arData.limb);
        if (ppart) {
            bool bqueued = queuedBodyParts.Contains(ppart->type);
            bool bvalid = !bsubsegdmg || (ppart->flags & 0x10);
            bexplode = abForceExplode;
            bdismember = abForceDismember;
            CheckLimbExplodeOrDismember(self, ppart, arData, arDeathObject, bbloodymess, bdismember, bexplode);
            if ((ppart->type || (bexplode && (ppart->flags & 0x40)) || (bdismember && bvalid)) && !bqueued)
                dismemberBodyPart.Actor_lambda_7773402c_operator_call(ppart, bdismember, bexplode, false, bbloodymess);
        }
    }
}
