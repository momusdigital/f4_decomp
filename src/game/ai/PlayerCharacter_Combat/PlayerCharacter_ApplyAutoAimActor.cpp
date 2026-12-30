#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSPointerHandle.h"
#include "BSFixedString.h"
#include "BSHandleRefObject.h"
#include "BSIntrusiveRefCounted.h"
#include "BSReadWriteLock.h"
#include "NiAVObject.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiPoint4.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "NiPointer.h"
#include "OBJ_REFR.h"
#include "Setting.h"
#include "TESForm.h"
#include <math.h>
#include <float.h>
#include "types/NiNode.h"
#include "types/BGSBodyPartData.h"
#include "types/BGSBodyPart.h"
#include "types/TBO_InstanceData.h"
#include "types/BGSProjectileData.h"

class Actor;
class PlayerCharacter;
class Projectile;
class BGSProjectile;
class TESObjectWEAP;
class TESAmmo;
class MagicItem;
class VATSCommand;
class VATS;

enum ACTOR_LOS_LOCATION { ACTOR_LOS_LOCATION_0 = 0 };
enum DETECTION_PRIORITY { DETECTION_PRIORITY_3 = 3 };
namespace BGSBodyPartDefs { enum LIMB_ENUM { LIMB_NONE = -1 }; }

extern SettingT<GameSettingCollection> fAutoAimMaxDegrees;
extern SettingT<GameSettingCollection> fAutoAimMaxDegrees3rdPerson;
extern SettingT<GameSettingCollection> fAutoAimMaxDegreesVATS;
extern SettingT<GameSettingCollection> fAutoAimMaxDegreesMelee;
extern NiPointer<PlayerCharacter> pPlayer;

extern unsigned int BSUntypedPointerHandle_21_5_hNull;
extern void* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern unsigned int BGSEquipIndex_DEFAULT;
extern VATS* BSTSingletonSDMBase_pinstanceS_VATS;
static const float DEG_180_PlayerCharacter_Combat = acosf(-1.0f);
static const float DEG_360_PlayerCharacter_Combat = DEG_180_PlayerCharacter_Combat * 2.0f;
static const float DEG_1_PlayerCharacter_Combat = DEG_180_PlayerCharacter_Combat / 180.0f;
extern const float CombatUtilities_fWorldGravity;

template<class THandle> class BSPointerHandleManager {
public:
    struct Entry {
        unsigned int uiFlags;
        BSHandleRefObject* pObject;
    };
    static BSReadWriteLock HandleManagerLock;
    static Entry HandleEntries[2097152];
};

class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};

template<class T, class Manager> class BSPointerHandleManagerInterface {
public:
    typedef T ValueType;
    typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;
    static bool GetSmartPointer(const HandleType& arHandle, NiPointer<T>& arOut) {
        const unsigned int uiHandle = arHandle.iBits;
        if (uiHandle != BSUntypedPointerHandle_21_5_hNull) {
            Manager::HandleManagerLock.LockForRead();
            const unsigned int uiIndex = uiHandle & 0x1fffffu;
            const unsigned int uiAge = uiHandle & 0x3e00000u;
            typename Manager::Entry& rEntry = Manager::HandleEntries[uiIndex];
            if ((rEntry.uiFlags & (1u << 26)) && (rEntry.uiFlags & 0x3e00000u) == uiAge && rEntry.pObject) {
                arOut = static_cast<T*>(rEntry.pObject);
                if (arOut && (((static_cast<T*>(arOut))->m_uiRefCount >> 11) != uiIndex))
                    arOut = 0;
            } else {
                arOut = 0;
            }
            Manager::HandleManagerLock.UnlockRead();
        } else {
            arOut = 0;
        }
        return arOut != 0;
    }
    static bool GetSmartPointer(HandleType& arHandle, NiPointer<T>& arOut) {
        const unsigned int uiHandle = arHandle.iBits;
        if (uiHandle != BSUntypedPointerHandle_21_5_hNull) {
            Manager::HandleManagerLock.LockForRead();
            const unsigned int uiIndex = uiHandle & 0x1fffffu;
            const unsigned int uiAge = uiHandle & 0x3e00000u;
            typename Manager::Entry& rEntry = Manager::HandleEntries[uiIndex];
            if ((rEntry.uiFlags & (1u << 26)) && (rEntry.uiFlags & 0x3e00000u) == uiAge && rEntry.pObject) {
                arOut = static_cast<T*>(rEntry.pObject);
                if (arOut && (((static_cast<T*>(arOut))->m_uiRefCount >> 11) != uiIndex)) {
                    arHandle.iBits = BSUntypedPointerHandle_21_5_hNull;
                    arOut = 0;
                }
            } else {
                arHandle.iBits = BSUntypedPointerHandle_21_5_hNull;
                arOut = 0;
            }
            Manager::HandleManagerLock.UnlockRead();
        } else {
            arOut = 0;
        }
        return arOut != 0;
    }
};

template<class Manager> class BSPointerHandleSmartPointer : public NiPointer<typename Manager::ValueType> {
public:
    typedef typename Manager::ValueType ValueType;
    typedef typename Manager::HandleType HandleType;
    BSPointerHandleSmartPointer(const HandleType& arHandle) { Manager::GetSmartPointer(arHandle, *this); }
    BSPointerHandleSmartPointer(HandleType& arHandle) { Manager::GetSmartPointer(arHandle, *this); }

};

template<class T> struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* apObj) {
        if (apObj && apObj->DecRef() == 0)
            delete apObj;
    }
};

template<> struct BSTSmartPointerIntrusiveRefCount<VATSCommand> {
    static void Release(VATSCommand* apObj);
};

template<class T, template<class> class Policy> class BSTSmartPointer {
public:
    typedef void (*BoolType)();
    static void TrueFunc() {}
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer() { Policy<T>::Release(pObject); }
    T* operator->() const { return pObject; }
    bool operator!() const { return pObject == 0; }
    operator BoolType() const { return pObject ? &TrueFunc : 0; }
    T* pObject;
};

class BGSEquipIndex {
public:
    BGSEquipIndex(unsigned int auiIndex) : uiIndex(auiIndex) {}
    unsigned int uiIndex;
};


class BGSObjectInstance {
public:
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

template<class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
    T* QObject() const { return static_cast<T*>(pObject); }
    T* operator->() const { return QObject(); }
};

class TESObjectWEAP : public TESForm {
public:
    static bool IsMeleeWeapon(int aeType) { return static_cast<unsigned int>(aeType + 1) <= 7; }
    bool IsMeleeWeapon() const { return IsMeleeWeapon(static_cast<int>(eAnimationType)); }
    uint8_t pad020[0x2cf - 0x20];
    int8_t eAnimationType;
    uint8_t pad2d0[0x30];
};



class BSUtilities {
public:
    static NiAVObject* GetObjectByName(NiAVObject* apObject, const BSFixedString& arName, bool abRecursive, bool abExact);
};

class VATSCommand {
public:
    uint8_t pad000[8];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
    BGSBodyPartDefs::LIMB_ENUM eLimb;
};

class VATS {
public:
    bool GetCurrentAction(BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>& arOut) const;
    uint8_t pad000[0x40];
    unsigned int eMode;
};


class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void padVirt250();
    virtual void padVirt258();
    virtual void padVirt260();
    virtual void padVirt268();
    virtual void padVirt270();
    virtual void padVirt278();
    virtual void padVirt280();
    virtual void padVirt288();
    virtual void padVirt290();
    virtual void padVirt298();
    virtual void padVirt2a0();
    virtual void padVirt2a8();
    virtual void padVirt2b0();
    virtual void padVirt2b8();
    virtual void padVirt2c0();
    virtual void padVirt2c8();
    virtual void padVirt2d0();
    virtual void padVirt2d8();
    virtual void padVirt2e0();
    virtual void padVirt2e8();
    virtual void padVirt2f0();
    virtual void padVirt2f8();
    virtual void padVirt300();
    virtual void padVirt308();
    virtual void padVirt310();
    virtual void padVirt318();
    virtual void padVirt320();
    virtual void padVirt328();
    virtual void padVirt330();
    virtual void padVirt338();
    virtual void padVirt340();
    virtual void padVirt348();
    virtual void padVirt350();
    virtual void padVirt358();
    virtual void padVirt360();
    virtual void padVirt368();
    virtual void padVirt370();
    virtual void padVirt378();
    virtual void padVirt380();
    virtual void padVirt388();
    virtual void padVirt390();
    virtual void padVirt398();
    virtual void padVirt3a0();
    virtual void padVirt3a8();
    virtual void padVirt3b0();
    virtual void padVirt3b8();
    virtual void padVirt3c0();
    virtual void padVirt3c8();
    virtual void padVirt3d0();
    virtual void padVirt3d8();
    virtual void padVirt3e0();
    virtual void padVirt3e8();
    virtual void padVirt3f0();
    virtual void padVirt3f8();
    virtual void padVirt400();
    virtual void padVirt408();
    virtual void padVirt410();
    virtual void padVirt418();
    virtual void padVirt420();
    virtual void padVirt428();
    virtual void padVirt430();
    virtual void padVirt438();
    virtual void padVirt440();
    virtual void padVirt448();
    virtual void padVirt450();
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool abFirstPerson) const;
    virtual void padVirt468();
    virtual bool Is3rdPersonVisible() const;
    virtual void padVirt478();
    virtual void padVirt480();
    virtual void padVirt488();
    virtual void padVirt490();
    virtual void padVirt498();
    virtual void padVirt4a0();
    virtual void padVirt4a8();
    virtual void padVirt4b0();
    virtual void padVirt4b8();
    virtual void padVirt4c0();
    virtual void padVirt4c8();
    virtual void padVirt4d0();
    virtual void padVirt4d8();
    virtual void padVirt4e0();
    virtual void padVirt4e8();
    virtual void padVirt4f0();
    virtual void padVirt4f8();
    virtual void padVirt500();
    virtual void padVirt508();
    virtual void padVirt510();
    virtual void padVirt518();
    virtual void padVirt520();
    virtual void padVirt528();
    virtual void padVirt530();
    virtual void padVirt538();
    virtual void padVirt540();
    virtual void padVirt548();
    virtual void padVirt550();
    virtual void padVirt558();
    virtual void padVirt560();
    virtual void padVirt568();
    virtual void padVirt570();
    virtual void padVirt578();
    virtual void padVirt580();
    virtual void padVirt588();
    virtual void padVirt590();
    virtual void padVirt598();
    virtual void padVirt5a0();
    virtual void padVirt5a8();
    virtual void padVirt5b0();
    virtual void padVirt5b8();
    virtual void padVirt5c0();
    virtual void padVirt5c8();
    virtual void padVirt5d0();
    virtual void padVirt5d8();
    virtual void padVirt5e0();
    virtual void padVirt5e8();
    virtual void padVirt5f0();
    virtual void padVirt5f8();
    virtual void padVirt600();
    virtual void padVirt608();
    virtual void padVirt610();
    virtual void padVirt618();
    virtual void padVirt620();
    virtual void padVirt628();

    uint8_t pad030[0x90];
    OBJ_REFR data;
    uint8_t pad0f0[0x20];
};

class Actor : public TESObjectREFR {
public:
    virtual void padVirt630();
    virtual void padVirt638();
    virtual void padVirt640();
    virtual void padVirt648();
    virtual void padVirt650();
    virtual void padVirt658();
    virtual void padVirt660();
    virtual void padVirt668();
    virtual void padVirt670();
    virtual void padVirt678();
    virtual void padVirt680();
    virtual void padVirt688();
    virtual void padVirt690();
    virtual void padVirt698();
    virtual void padVirt6a0();
    virtual void padVirt6a8();
    virtual void padVirt6b0();
    virtual void padVirt6b8();
    virtual void padVirt6c0();
    virtual void padVirt6c8();
    virtual void padVirt6d0();
    virtual void padVirt6d8();
    virtual void padVirt6e0();
    virtual void padVirt6e8();
    virtual void padVirt6f0();
    virtual void padVirt6f8();
    virtual void padVirt700();
    virtual void padVirt708();
    virtual void padVirt710();
    virtual void padVirt718();
    virtual void padVirt720();
    virtual void padVirt728();
    virtual void padVirt730();
    virtual void padVirt738();
    virtual void padVirt740();
    virtual void padVirt748();
    virtual void padVirt750();
    virtual void padVirt758();
    virtual void padVirt760();
    virtual void padVirt768();
    virtual void padVirt770();
    virtual void padVirt778();
    virtual void padVirt780();
    virtual void padVirt788();
    virtual void padVirt790();
    virtual void padVirt798();
    virtual void padVirt7a0();
    virtual void padVirt7a8();
    virtual void padVirt7b0();
    virtual void padVirt7b8();
    virtual void padVirt7c0();
    virtual void padVirt7c8();
    virtual void padVirt7d0();
    virtual void padVirt7d8();
    virtual void padVirt7e0();
    virtual void padVirt7e8();
    virtual void padVirt7f0();
    virtual void padVirt7f8();
    virtual void padVirt800();
    virtual void padVirt808();
    virtual void padVirt810();
    virtual void padVirt818();
    virtual void padVirt820();
    virtual void padVirt828();
    virtual void padVirt830();
    virtual void padVirt838();
    virtual void padVirt840();
    virtual void padVirt848();
    virtual void padVirt850();
    virtual void padVirt858();
    virtual void padVirt860();
    virtual void padVirt868();
    virtual void padVirt870();
    virtual void padVirt878();
    virtual void padVirt880();
    virtual void padVirt888();
    virtual void padVirt890();
    virtual NiPoint3 CalculateLOSLocation(ACTOR_LOS_LOCATION aeLocation) const;

    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aEquipIndex) const;
    float GetHeight() const;
    BGSBodyPartData* GetBodyPartData() const;
    TESAmmo* GetCurrentAmmo(BGSEquipIndex aEquipIndex) const;
    ACTOR_LOS_LOCATION RequestLOSLocation(Actor* apTarget, DETECTION_PRIORITY aePriority);

    uint8_t pad110[0x380];
};

class PlayerCharacter : public Actor {
public:
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon() const { return Actor::GetCurrentWeapon(BGSEquipIndex(BGSEquipIndex_DEFAULT)); }
    TESAmmo* GetCurrentAmmo() const { return Actor::GetCurrentAmmo(BGSEquipIndex(BGSEquipIndex_DEFAULT)); }
    void GetAutoAimActor(NiPointer<Actor>& arOut) const;
    void ApplyAutoAimActor(Projectile* apProjectile, NiAVObject* apReleaseObj, float& apHeading, float& apLooking, NiPoint3* apOrigin, float afStartHeading, float afStartLooking);

    uint8_t pad490[0x720 - 0x490];
    NiPoint3 BulletAutoAim;
    uint8_t pad72c[0xc58 - 0x72c];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAutoAimActor;
    uint8_t padc5c[0xdfc - 0xc5c];
    bool bInsideMemoryHUDMode : 1;
    bool bXPSyncedWithHUDNotification : 1;
    bool bTravelUseDoor : 1;
    bool bTransporting : 1;
    bool bOverAutoAimTarget : 1;
    bool bHostileDetection : 1;
    bool bEscaping : 1;
    uint8_t paddfd[0xe10 - 0xdfd];
};

class Projectile : public TESObjectREFR {
public:
    virtual void padProj630();
    virtual void padProj638();
    virtual void padProj640();
    virtual void padProj648();
    virtual void padProj650();
    virtual void padProj658();
    virtual void padProj660();
    virtual void padProj668();
    virtual void padProj670();
    virtual void padProj678();
    virtual void padProj680();
    virtual void padProj688();
    virtual void padProj690();
    virtual void padProj698();
    virtual void padProj6a0();
    virtual void padProj6a8();
    virtual void padProj6b0();
    virtual void padProj6b8();
    virtual void padProj6c0();
    virtual float GetGravity() const;

    BGSProjectile* GetProjectileBase() const;
    float GetSpeed() const;
    bool IsFlagSet(unsigned __int64 aeFlag) const { return (uiFlags & aeFlag) != 0; }

    uint8_t pad110[0x1c8 - 0x110];
    MagicItem* pSpell;
    uint8_t pad1d0[0x21c - 0x1d0];
    float fSpeedMult;
    uint8_t pad220[0x260 - 0x220];
    unsigned __int64 uiFlags;
};


class BGSProjectile {
public:
    float GetGravity() const { return ((bool)((Data.iFlags >> 17) & 1)) ? 1.0f : Data.fGravity; }
    uint8_t pad000[0xc0];
    BGSProjectileData Data;
};

class CombatUtilities {
public:
    static NiPoint3 GetProjectedPointForTarget(NiPoint3 aStartPos, NiPoint3 aEndPos, NiPoint3 aTargetVel, float afSpeed, float afGravity, bool abExact);
    static bool CalculateProjectileLOS(Actor* apShooter, BGSProjectile* apProjectileBase, float afSpeed, const NiPoint3& arStartPos, const NiPoint3& arTargetPos, NiPoint3* apOutTarget, TESObjectREFR** appHitRef, float* apOutDistance);
    static float FindAngleOfProjectile(NiPoint3 aDirection, float afSpeed, float afGravity, bool abExact);
};

struct TESCameraState : public BSIntrusiveRefCounted {
    uint8_t pad004[0x20 - 0x4];
    unsigned int eStateID;
};

struct PlayerCamera {
    uint8_t pad000[0x28];
    BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> spCurrentState;
    bool GetIsIn3rdPerson() const { return spCurrentState ? spCurrentState->eStateID >= 8 : false; }
    static PlayerCamera* QInstance() { return static_cast<PlayerCamera*>(BSTSingletonSDMBase_pinstanceS_PlayerCamera); }
};


// @f4-second-body
// src: PC_PDB_2019 0x140efe5b0
void PlayerCharacter::GetAutoAimActor(NiPointer<Actor>& arAutoAimActor) const
{
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spautoAim(static_cast<const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >&>(hAutoAimActor));
    if (spautoAim && spautoAim->Get3D())
        arAutoAimActor = spautoAim;
    else
        arAutoAimActor = 0;
}


inline void NiMatrix3::MultiplyTranspose(const NiPoint3& kPt, NiPoint3& kResult) const
{
    float fX = kPt.x * m_pEntry[0].v.x + kPt.y * m_pEntry[0].v.y + kPt.z * m_pEntry[0].v.z;
    float fY = kPt.x * m_pEntry[1].v.x + kPt.y * m_pEntry[1].v.y + kPt.z * m_pEntry[1].v.z;
    float fZ = kPt.x * m_pEntry[2].v.x + kPt.y * m_pEntry[2].v.y + kPt.z * m_pEntry[2].v.z;
    kResult.x = fX;
    kResult.y = fY;
    kResult.z = fZ;
}

// src: PC_PDB_2019 0x140efe680
void PlayerCharacter::ApplyAutoAimActor(Projectile* apProjectile, NiAVObject* apReleaseObj, float& apHeading, float& apLooking, NiPoint3* apOrigin, float afStartHeading, float afStartLooking)
{
    if (apProjectile && !apProjectile->IsFlagSet(0x200000ULL))
        return;

    NiPoint3 startPos = apOrigin ? *apOrigin : (apReleaseObj ? apReleaseObj->m_kWorld.m_Translate : NiPoint3::ZERO);

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hNull;
    hNull.iBits = BSUntypedPointerHandle_21_5_hNull;
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spvatsTargetRef(static_cast<const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >&>(hNull));

    BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spcurrentVATSAction;
    BSTSingletonSDMBase_pinstanceS_VATS->GetCurrentAction(spcurrentVATSAction);

    if (BSTSingletonSDMBase_pinstanceS_VATS->eMode == 1 && spcurrentVATSAction && spcurrentVATSAction->hTarget.iBits != BSUntypedPointerHandle_21_5_hNull) {
        spvatsTargetRef = spcurrentVATSAction->hTarget;
    }

    NiPoint3 kDiff = NiPoint3::ZERO;
    bool bSpell = apProjectile && apProjectile->pSpell;

    if (!bSpell && (!apReleaseObj || !GetCurrentWeapon().QObject() ||
                    GetCurrentWeapon()->IsMeleeWeapon())) {
        NiPointer<Actor> spautoAimActor;
        GetAutoAimActor(spautoAimActor);
        if (spautoAimActor && !bOverAutoAimTarget) {
            __m128 kTmp = _mm_sub_ps(spautoAimActor->data.Location, data.Location);
            kDiff = NiPoint3(kTmp.m128_f32[0], kTmp.m128_f32[1], kTmp.m128_f32[2]);
            kDiff.z += spautoAimActor->GetHeight() - GetHeight();
        } else if (NiPoint3::ZERO != BulletAutoAim && Is3rdPersonVisible()) {
            kDiff = BulletAutoAim - Get3D(false)->m_kWorldBound.m_kCenter;
        }
    } else if (spvatsTargetRef && spcurrentVATSAction) {
        Actor* pTarget = (spvatsTargetRef->cFormType == 0x41) ? static_cast<Actor*>(static_cast<TESObjectREFR*>(spvatsTargetRef)) : 0;
        if (pTarget) {
            NiPoint3 targetPos = NiPoint3::ZERO;
            NiAVObject* pLimbObj = 0;
            if (spcurrentVATSAction->eLimb != BGSBodyPartDefs::LIMB_NONE) {
                BGSBodyPartData* pBodyPartData = pTarget->GetBodyPartData();
                BGSBodyPart* pBodyPart = pBodyPartData ? pBodyPartData->GetBodyPart(spcurrentVATSAction->eLimb) : 0;
                if (pBodyPart) {
                    NiAVObject* p3D = pTarget->Get3D();
                    pLimbObj = BSUtilities::GetObjectByName(p3D, pBodyPart->TargetName, true, true);
                }
            }
            if (!pLimbObj) {
                ACTOR_LOS_LOCATION eLocation = RequestLOSLocation(pTarget, DETECTION_PRIORITY_3);
                targetPos = pTarget->CalculateLOSLocation(eLocation);
            }
            kDiff = (pLimbObj ? pLimbObj->m_kWorld.m_Translate : targetPos) - startPos;
        }
    } else {
        NiPointer<Actor> spautoAimActor;
        GetAutoAimActor(spautoAimActor);
        if (spautoAimActor && !bOverAutoAimTarget) {
            kDiff = spautoAimActor->Get3D()->m_kWorldBound.m_kCenter - startPos;
        } else if (apReleaseObj && NiPoint3::ZERO != BulletAutoAim && Is3rdPersonVisible()) {
            kDiff = BulletAutoAim - startPos;
        }
    }

    bool bHasStartAngles = apProjectile || (afStartLooking != FLT_MIN && afStartHeading != FLT_MIN);

    if (kDiff != NiPoint3::ZERO) {
        NiPoint3 kdirection = kDiff;
        float fDist = kdirection.Length();
        kdirection.Unitize();

        if (!bHasStartAngles) {
            NiMatrix3 gunRot;
            if (apReleaseObj)
                gunRot = apReleaseObj->m_kWorld.m_Rotate;
            else
                gunRot = Get3D(false)->m_kWorld.m_Rotate;
            gunRot.MultiplyTranspose(kdirection, kdirection);
        }

        float fHeadingAngle;
        float fLookingAngle;

        if (kdirection.y == 0.0f) {
            fHeadingAngle = 0.0f;
            fLookingAngle = 0.0f;
        } else {
            if (spvatsTargetRef && apProjectile && apProjectile->GetProjectileBase()->GetGravity() > 0.0f) {
                if (apProjectile->cFormType == 0x44) {
                    float fMinSpeed = sqrtf(fDist * CombatUtilities_fWorldGravity);
                    float fMaxSpeed = apProjectile->GetSpeed() * 1.25f;
                    float fSpeedMult = 0.0f;
                    for (int i = 1; fSpeedMult == 0.0f && i < 2; ++i) {
                        for (float fSpeed = fMinSpeed; fSpeedMult == 0.0f && fSpeed <= fMaxSpeed; fSpeed += (fMaxSpeed - fMinSpeed) * 0.1f) {
                            kDiff.z += 10.0f;
                            NiPoint3 targetedPoint = CombatUtilities::GetProjectedPointForTarget(
                                startPos,
                                startPos + kDiff,
                                NiPoint3::ZERO,
                                fSpeed,
                                CombatUtilities_fWorldGravity,
                                false);
                            TESObjectREFR* phitRef = 0;
                            if (!CombatUtilities::CalculateProjectileLOS(pPlayer, apProjectile->GetProjectileBase(), fSpeed, startPos, targetedPoint, 0, &phitRef, 0) ||
                                phitRef == spvatsTargetRef) {
                                fSpeedMult = fSpeed / apProjectile->GetSpeed();
                            }
                        }
                    }
                    if (fSpeedMult != 0.0f)
                        apProjectile->fSpeedMult = fSpeedMult;
                }
                if (bHasStartAngles) {
                    fHeadingAngle = kdirection.GetZAngleFromVector();
                    fLookingAngle = -CombatUtilities::FindAngleOfProjectile(kDiff, apProjectile->GetSpeed(), apProjectile->GetGravity(), false);
                } else {
                    fHeadingAngle = atanf(kdirection.x / kdirection.y);
                    fLookingAngle = -CombatUtilities::FindAngleOfProjectile(kDiff, apProjectile->GetSpeed(), apProjectile->GetGravity(), false) - apLooking;
                }
            } else {
                if (bHasStartAngles)
                    fHeadingAngle = kdirection.GetZAngleFromVector();
                else
                    fHeadingAngle = atanf(kdirection.x / kdirection.y);
                fLookingAngle = -asinf(kdirection.z);
            }
        }

        float fHeadingDelta;
        float fLookingDelta;
          if (bHasStartAngles) {
              while (fHeadingAngle < -DEG_180_PlayerCharacter_Combat) fHeadingAngle += DEG_360_PlayerCharacter_Combat;
              while (fHeadingAngle > DEG_180_PlayerCharacter_Combat) fHeadingAngle -= DEG_360_PlayerCharacter_Combat;
              float fMaxLook = DEG_1_PlayerCharacter_Combat * 89.0f;
              if (fLookingAngle > fMaxLook) fLookingAngle = fMaxLook;
              float fMinLook = DEG_1_PlayerCharacter_Combat * -89.0f;
              if (fLookingAngle < fMinLook) fLookingAngle = fMinLook;
              float fStartH = afStartHeading;
              float fStartL = afStartLooking;
              while (fStartH < -DEG_180_PlayerCharacter_Combat) fStartH += DEG_360_PlayerCharacter_Combat;
              while (fStartH > DEG_180_PlayerCharacter_Combat) fStartH -= DEG_360_PlayerCharacter_Combat;
              if (fStartL > fMaxLook) fStartL = fMaxLook;
              if (fStartL < fMinLook) fStartL = fMinLook;
              fHeadingDelta = fHeadingAngle - fStartH;
              fLookingDelta = fLookingAngle - fStartL;
          } else {
              fLookingDelta = fLookingAngle;
              fHeadingDelta = fHeadingAngle;
          }

          while (fHeadingDelta < -DEG_180_PlayerCharacter_Combat) fHeadingDelta += DEG_360_PlayerCharacter_Combat;
          while (fHeadingDelta > DEG_180_PlayerCharacter_Combat) fHeadingDelta -= DEG_360_PlayerCharacter_Combat;

          if (!bSpell && (!GetCurrentWeapon().QObject() ||
                          GetCurrentWeapon()->IsMeleeWeapon())) {
              if (fHeadingDelta < 0.0f) fHeadingDelta = 0.0f;
              fLookingDelta = 0.0f;
          }

          float fMaxTurn;
          if (!bSpell && (!GetCurrentWeapon().QObject() ||
                          GetCurrentWeapon()->IsMeleeWeapon())) {
              fMaxTurn = fAutoAimMaxDegreesMelee.Float();
          } else if (spvatsTargetRef) {
              fMaxTurn = fAutoAimMaxDegreesVATS.Float();
          } else {
              if (PlayerCamera::QInstance()->GetIsIn3rdPerson())
                  fMaxTurn = fAutoAimMaxDegrees3rdPerson.Float();
              else
                  fMaxTurn = fAutoAimMaxDegrees.Float();
          }
          fMaxTurn *= DEG_1_PlayerCharacter_Combat;

          if (fHeadingDelta > fMaxTurn) fHeadingDelta = fMaxTurn;
          else if (fHeadingDelta < -fMaxTurn) fHeadingDelta = -fMaxTurn;
          if (fLookingDelta > fMaxTurn) fLookingDelta = fMaxTurn;
          else if (fLookingDelta < -fMaxTurn) fLookingDelta = -fMaxTurn;

          if (!bSpell && fLookingDelta > 0.0f && GetCurrentAmmo())
              fLookingDelta = 0.0f;

          if (bHasStartAngles && afStartLooking != FLT_MIN && afStartHeading != FLT_MIN) {
              apHeading = fHeadingDelta + afStartHeading;
              apLooking = fLookingDelta + afStartLooking;
          } else {
              apHeading += fHeadingDelta;
              apLooking += fLookingDelta;
        }

        while (apHeading < -DEG_180_PlayerCharacter_Combat) apHeading += DEG_360_PlayerCharacter_Combat;
        while (apHeading > DEG_180_PlayerCharacter_Combat) apHeading -= DEG_360_PlayerCharacter_Combat;
        if (DEG_1_PlayerCharacter_Combat * 89.0f < apLooking) apLooking = DEG_1_PlayerCharacter_Combat * 89.0f;
        if (DEG_1_PlayerCharacter_Combat * -89.0f > apLooking) apLooking = DEG_1_PlayerCharacter_Combat * -89.0f;
    }
}
