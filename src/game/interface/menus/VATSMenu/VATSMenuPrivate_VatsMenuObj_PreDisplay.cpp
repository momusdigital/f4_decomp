#include "BSIntrusiveRefCounted.h"
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "Actor.h"
#include "BSPathingLocation.h"
#include "BSPointerHandle.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <float.h>
#include <intrin.h>
#include "shared/BGSEquipIndex.h"
#include "types/BGSBodyPart.h"
#include "types/BGSKeyword.h"
#include "types/TBO_InstanceData.h"

class BSPathing;
class BSPathingAvoidNodeArray;
class TESAmmo;

template <class T> inline T NiMax(T a, T b) { return a > b ? a : b; }
template <class T> inline T NiClamp(T v, T lo, T hi) { return v > hi ? hi : (v < lo ? lo : v); }

template <class T> class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    // The old pointer is read inside the inequality test: that order keeps the resolver body below EQUAL at
    // its own address.
    NiPointer& operator=(T* apObject) {
        if (m_pObject != apObject) {
            T* pold = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pold)
                pold->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }
    T* m_pObject;
};

class NiAVObject : public NiRefObject {
public:
    char objectData[0x90];
    NiPoint3 worldTranslate;
};

class TESObjectCELL {
public:
    bool IsAttached() const { return cellState == 8; }
    char cellData[0x44];
    unsigned char cellState;
};

template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    ~BSTSmartPointer() {
        T* pobject = pPtr;
        if (pobject && _InterlockedDecrement(reinterpret_cast<long*>(&pobject->uiRefCount)) == 0)
            delete pobject;
    }
    operator bool() const { return pPtr != nullptr; }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

class BGSProjectile {
public:
    char projectileData[0xc0];
    unsigned int uiFlags;
    char projectileData2[8];
    float fRange;
};
class TESObjectWEAP {
public:
    struct InstanceData : public TBO_InstanceData {
        char instanceData[0x58];
        TESAmmo* pAmmo;
    };
    BGSProjectile* GetProjectile(const TESAmmo* apAmmo, const InstanceData* apData) const;
    char weaponData[0x200];
    TESAmmo* pAmmo;
};

class BGSObjectInstance {
public:
    BGSObjectInstance(const BGSObjectInstance& arRhs);
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
    T* GetObject() const { return reinterpret_cast<T*>(pObject); }
    typename T::InstanceData* GetInstanceData() const {
        return static_cast<typename T::InstanceData*>(spInstanceData.pPtr);
    }
};

extern BGSEquipIndex BGSEquipIndex_DEFAULT;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class ActorCalls {
public:
    BGSObjectInstanceT<TESObjectWEAP> Actor_GetCurrentWeapon(BGSEquipIndex aEquipIndex) const;
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon() const { return Actor_GetCurrentWeapon(BGSEquipIndex_DEFAULT); }
    BGSObjectInstanceT<TESObjectWEAP> Actor_GetUnarmedWeapon() const;
    ObjectRefHandle TESObjectREFR_GetHandle();
};

class PlayerCharacter : public Actor {
public:
    const ActorCalls* Calls() const { return reinterpret_cast<const ActorCalls*>(this); }
    char playerData[0x280];
    NiPoint3 PathingPosition;
};
extern PlayerCharacter* pPlayer_2;
extern const NiPoint3& Actor_GetLocationOnActor(const Actor* self);

class KeywordFormCalls {
public:
    virtual ~KeywordFormCalls();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};
extern BGSKeyword* DogmeatKeyword_pForm;

extern void BSPathingLocation_ctor(BSPathingLocation* self);
extern void BSPathingLocation_dtor(BSPathingLocation* self);
extern BSPathingLocation& BSPathingLocation_operator_assign(BSPathingLocation* self, const BSPathingLocation& arLoc);
class PathingLocation : public BSPathingLocation {
public:
    PathingLocation() { BSPathingLocation_ctor(this); }
    ~PathingLocation() { BSPathingLocation_dtor(this); }
    PathingLocation& operator=(const PathingLocation& arLoc) {
        BSPathingLocation_operator_assign(this, arLoc);
        return *this;
    }
};
class Pathing {
public:
    PathingLocation MakePathingLocation(const NiPoint3& arLocation, TESObjectREFR* apRef);
    PathingLocation MakePathingLocation(const Actor* apActor);
};
extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;
extern BSPathing* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
extern bool BSPathing_ComputeApproximatePathingDistance(BSPathing* self, BSPathingLocation& aStartLocation, BSPathingLocation& aGoalLocation,
                          BSPathingAvoidNodeArray* apAvoidNodeArray, float* apReturnDistance, void* apReturnNodes);

extern bool VATS_IsValidGoalLocation(const TESObjectREFR* apTarget, float& arNavmeshZ);
extern bool BGSEntryPoint_HandleEntryPoint(int aeEntryPoint, Actor* apPerkOwner, ...);
extern bool ActionPoints_IsAttackAction(int aeAction);
extern float CombatFormulas_GetVATSChanceToHit(TESObjectREFR& arTarget, BGSObjectInstanceT<TESObjectWEAP> aWeapon,
                           const BGSBodyPart* apTargetedLimb, float afPartPercentVisible);
struct HandleEntry {
  unsigned int iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// The game keeps the resolved pointer in a register across later calls, which cl does only with the resolver's
// body visible. The PDB name is BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer.
// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<TESObjectREFR *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

class ArrayIteratorBase {
public:
    ~ArrayIteratorBase() {}
};
template <class T> class ArrayIterator : public ArrayIteratorBase {
public:
    ArrayIterator(T* apItem) : pItem(apItem) {}
    T& operator*() const { return *pItem; }
    ArrayIterator& operator++() {
        ++pItem;
        return *this;
    }
    bool operator!=(const ArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    T* pItem;
};
template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    ~BSScrapArray() {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
    }
    bool empty() const { return this->size == 0; }
    ArrayIterator<T> begin() { return ArrayIterator<T>(empty() ? nullptr : static_cast<T*>(this->data)); }
    ArrayIterator<T> end() {
        return ArrayIterator<T>(empty() ? nullptr : static_cast<T*>(this->data) + this->size);
    }
};
class BGSSynchronizedAnimationManager {
public:
    bool FindSceneCharacters(const ObjectRefHandle& ahRef, BSScrapArray<ObjectRefHandle>& arCharacterArray) const;
};
extern BGSSynchronizedAnimationManager* BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager;

extern Setting fVATSPartChanceUpdateSec;
extern Setting fVATSPlayerCachedNavmeshLocationMaxDistance;
extern Setting fVATSMeleeMaxDistancePathMult;

template <class T, int N> class BSTSmallArray {
public:
    T* data() { return bLocal ? reinterpret_cast<T*>(local) : pHeap; }
    T& operator[](unsigned int auiIndex) { return data()[auiIndex]; }
    unsigned int size() const { return uiSize; }
    bool empty() const { return uiSize == 0; }
    ArrayIterator<T> begin() { return ArrayIterator<T>(empty() ? nullptr : data()); }
    ArrayIterator<T> end() { return ArrayIterator<T>(empty() ? nullptr : data() + uiSize); }
    unsigned int uiCapacity : 31;
    unsigned int bLocal : 1;
    union {
        T* pHeap;
        char local[sizeof(T) * N];
    };
    unsigned int uiSize;
};

namespace VATSMenuPrivate {
struct PartInfo {
    bool ProcessOcclusionQueries();
    const BGSBodyPart* pBodyPart;
    NiAVObject* spPartObj;
    char data10[8];
    __int64 iQueryResult;
    char data20[8];
    float fPercentVisible;
    float fChanceToHit;
    float fChanceAdjust;
    bool bChanceDirty;
    bool bTargetable;
};
struct ActionInfo {
    TESObjectREFR* pTarget;
    const BGSBodyPart* pBodyPart;
    char data10[8];
    int eAction;
    char data1c[0x1c];
};
class VatsMenuObj {
public:
    void PreDisplay();

private:
    bool GetCurrentTarget(NiPointer<TESObjectREFR>& aspTarget);

    char data0[0x210];
    NiPoint3 SavedCameraTranslation;
    char data21c[0xf4];
    BSTSmallArray<PartInfo, 16> TargetBodyPartsA;
    BSTSmallArray<BSTSmallArray<ActionInfo, 3>, 16> QueuedActions;
    char data1230[8];
    int eStateIndex;
    char data123c[0x370];
    float fPartChanceUpdateTimer;
    char data15b0[0xc];
    float MeleeMaxStraightLineDist;
    char data15c0[0xf];
    bool bMeleeAttacking;
};
} // namespace VATSMenuPrivate

// src: PC_PDB_2019 0x140bd6ed0
void VATSMenuPrivate::VatsMenuObj::PreDisplay() {
    if (eStateIndex >= 5)
        return;
    bool bupdateChance = false;
    if (fPartChanceUpdateTimer >= fVATSPartChanceUpdateSec.uValue.f) {
        fPartChanceUpdateTimer = 0.0f;
        bupdateChance = true;
    }
    NiPointer<TESObjectREFR> spcurrentTarget;
    GetCurrentTarget(spcurrentTarget);
    bool bvalidMeleeTarget = true;
    if (bMeleeAttacking) {
        bvalidMeleeTarget = false;
        if (spcurrentTarget && spcurrentTarget->pParentCell && spcurrentTarget->pParentCell->IsAttached()) {
            NiPoint3 targetPos(spcurrentTarget->data.Location);
            NiPoint3 delta(Actor_GetLocationOnActor(pPlayer_2) - targetPos);
            float fnavmeshZ = 0.0f;
            if (delta.Length() <= MeleeMaxStraightLineDist &&
                VATS_IsValidGoalLocation(spcurrentTarget, fnavmeshZ)) {
                targetPos.z = fnavmeshZ;
                PathingLocation playerLoc;
                PlayerCharacter* pplayer = pPlayer_2;
                float fradiusSq = fVATSPlayerCachedNavmeshLocationMaxDistance.uValue.f * fVATSPlayerCachedNavmeshLocationMaxDistance.uValue.f;
                const NiPoint3& rplayerPos = Actor_GetLocationOnActor(pplayer);
                Pathing* ppathing = BSTSingletonSDMBase_pinstanceS_Pathing;
                float fdx = rplayerPos.x - pplayer->PathingPosition.x;
                float fdy = rplayerPos.y - pplayer->PathingPosition.y;
                if (fdy * fdy + fdx * fdx < fradiusSq)
                    playerLoc = ppathing->MakePathingLocation(pPlayer_2->PathingPosition, pPlayer_2);
                else
                    playerLoc = ppathing->MakePathingLocation(pPlayer_2);
                PathingLocation targetLoc(BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(targetPos, spcurrentTarget));
                float fpathingDistance = FLT_MAX;
                if (!BSPathing_ComputeApproximatePathingDistance(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, playerLoc, targetLoc, nullptr, &fpathingDistance, nullptr))
                    fpathingDistance = FLT_MAX;
                bvalidMeleeTarget = fpathingDistance <= fVATSMeleeMaxDistancePathMult.uValue.f * MeleeMaxStraightLineDist;
            }
        }
    }
    float fweaponRangeSq = 100000000.0f;
    float fminPartVisibility = 0.0f;
    if (!bMeleeAttacking) {
        BGSObjectInstanceT<TESObjectWEAP> weapon(pPlayer_2->Calls()->GetCurrentWeapon());
        if (weapon.GetObject()) {
            const TESObjectWEAP::InstanceData* pdata = weapon.GetInstanceData();
            BGSProjectile* pprojectile =
                weapon.GetObject()->GetProjectile(pdata ? pdata->pAmmo : weapon.GetObject()->pAmmo, pdata);
            if (pprojectile) {
                float fweaponRange = pprojectile->fRange;
                fweaponRangeSq = fweaponRange * fweaponRange;
                if (static_cast<unsigned char>(pprojectile->uiFlags >> 11) & 1)
                    BGSEntryPoint_HandleEntryPoint(0x69, pPlayer_2, &weapon, &fminPartVisibility);
            }
        }
    }
    for (unsigned int uiPart = 0; uiPart < TargetBodyPartsA.size(); ++uiPart) {
        PartInfo& rPart = TargetBodyPartsA[uiPart];
        float fprevVisible = rPart.fPercentVisible;
        if (rPart.ProcessOcclusionQueries())
            rPart.iQueryResult = -1;
        bool binRange = true;
        if (!bMeleeAttacking && rPart.spPartObj) {
            NiPoint3 delta = rPart.spPartObj->worldTranslate - SavedCameraTranslation;
            binRange = fweaponRangeSq > delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
        }
        float fchance = -1.0f;
        if (bvalidMeleeTarget && binRange && spcurrentTarget && rPart.fPercentVisible >= 0.0f && rPart.bTargetable) {
            float fadjust = 0.0f;
            if (!bMeleeAttacking) {
                BGSObjectInstanceT<TESObjectWEAP> weapon(
                    pPlayer_2->Calls()->GetCurrentWeapon().pObject
                        ? pPlayer_2->Calls()->GetCurrentWeapon()
                        : pPlayer_2->Calls()->Actor_GetUnarmedWeapon());
                BSScrapArray<ObjectRefHandle> syncSceneCharsA;
                const BGSSynchronizedAnimationManager* psyncManager = BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager;
                if (psyncManager->FindSceneCharacters(
                        reinterpret_cast<ActorCalls*>(spcurrentTarget.m_pObject)->TESObjectREFR_GetHandle(), syncSceneCharsA)) {
                    for (ObjectRefHandle handle : syncSceneCharsA) {
                        NiPointer<TESObjectREFR> spsceneChar;
                        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, spsceneChar);
                        if (spsceneChar &&
                            reinterpret_cast<const KeywordFormCalls*>(
                                static_cast<const IKeywordFormBase*>(spsceneChar.m_pObject))
                                ->HasKeyword(DogmeatKeyword_pForm, nullptr)) {
                            float fholdAdjust = 0.0f;
                            BGSEntryPoint_HandleEntryPoint(0x6f, pPlayer_2, &weapon, &spcurrentTarget, &fholdAdjust);
                            if (fholdAdjust > 0.0f)
                                fadjust = fholdAdjust * 0.01f;
                            break;
                        }
                    }
                }
                int iattackCount = 0;
                for (BSTSmallArray<ActionInfo, 3>& rqueue : QueuedActions) {
                    int iprevCount = iattackCount;
                    for (unsigned int uiAction = 0; uiAction < rqueue.size() && iprevCount == iattackCount;
                         ++uiAction) {
                        ActionInfo& rAction = rqueue[uiAction];
                        if (ActionPoints_IsAttackAction(rAction.eAction) && rAction.pTarget == spcurrentTarget.m_pObject) {
                            if (rAction.pBodyPart == rPart.pBodyPart)
                                ++iattackCount;
                            else
                                iattackCount = 0;
                        }
                    }
                }
                if (iattackCount > 0) {
                    float fchanceAdjust = 0.0f;
                    BGSEntryPoint_HandleEntryPoint(0x6d, pPlayer_2, &weapon, &pPlayer_2, &fchanceAdjust);
                    if (fchanceAdjust > 0.0f)
                        fadjust += fchanceAdjust * 0.01f * static_cast<float>(iattackCount);
                }
            }
            if (rPart.fChanceAdjust != fadjust) {
                rPart.fChanceAdjust = fadjust;
                rPart.bChanceDirty = true;
            }
            float fvisible = NiMax(fminPartVisibility, rPart.fPercentVisible);
            const BGSBodyPart* pbodyPart = rPart.pBodyPart;
            fchance = CombatFormulas_GetVATSChanceToHit(*spcurrentTarget, pPlayer_2->Calls()->GetCurrentWeapon(), pbodyPart, fvisible) +
                      fadjust;
        }
        float fprevChance = rPart.fChanceToHit;
        rPart.fChanceToHit = NiClamp(fchance, 0.0f, 1.0f);
        bool bdirty = (fprevChance > 0.0f && fchance <= 0.0f) || (fprevChance == 0.0f && fchance > 0.0f);
        bdirty = rPart.bChanceDirty || (bupdateChance && fchance >= 0.0f) ||
                 (fprevVisible < 0.0f && rPart.fPercentVisible >= 0.0f) || bdirty;
        rPart.bChanceDirty = bdirty;
    }
}
