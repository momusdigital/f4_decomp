// Functions of game/ai/PlayerCharacter_Combat in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "BSHandleRefObject.h"
#include "BSIntrusiveRefCounted.h"
#include "TESForm.h"
#include "BSPointerHandle.h"
#include "BSTArray.h"
#include "OBJ_REFR.h"
#include "MagicTarget.h"
#include "ActorState.h"
#include "Setting.h"
#include "NiTransform.h"
#include <float.h>
#include "hkcdRay.h"
#include "havok_base.h"
#include "Actor.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "BSFixedString.h"
#include "BSTSingletonImplicit.h"
#include <intrin.h>
#include "shared/HandleManager.h"
#include "shared/BGSEquipIndex.h"
#include "types/TESObjectCELL.h"
#include "types/TBO_InstanceData.h"
#include "types/BSInputDeviceManager.h"

// @f4 0x140efb120  game/ai/PlayerCharacter_Combat.cpp:1746
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_PlayerCharacter_UpdateMagnetism {
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140efb120 (function name, parameters and locals)

// The auxiliary methods below reconstruct the same translation unit. Their
// field names and the partial scene, detection, and ray-query layouts are
// inferred from the calls and offsets in GetAutoAimActor (0x140efe5b0),
// ActorTargetFinder (0x140f00900), its actor visitor (0x140f00bd0), and
// CalculateMagnetism (0x140f014f0). The handle lookup follows 0x14000ab60.
class NiNode;
class AIProcess;
class ActorKnowledge;
class CFilter;

// Partial reference layout including the virtual queries used by magnetism.
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();

    virtual ~TESObjectREFR();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2A0();
    virtual void unknown2A8();
    virtual void unknown2B0();
    virtual void unknown2B8();
    virtual void unknown2C0();
    virtual void unknown2C8();
    virtual void unknown2D0();
    virtual void unknown2D8();
    virtual void unknown2E0();
    virtual void unknown2E8();
    virtual void unknown2F0();
    virtual void unknown2F8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3A0();
    virtual void unknown3A8();
    virtual void unknown3B0();
    virtual void unknown3B8();
    virtual void unknown3C0();
    virtual void unknown3C8();
    virtual void unknown3D0();
    virtual void unknown3D8();
    virtual void unknown3E0();
    virtual void unknown3E8();
    virtual void unknown3F0();
    virtual void unknown3F8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual NiNode* Get3D() const;
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual void unknown498();
    virtual void unknown4A0();
    virtual void unknown4A8();
    virtual void unknown4B0();
    virtual void unknown4B8();
    virtual void unknown4C0();
    virtual void unknown4C8();
    virtual void unknown4D0();
    virtual void unknown4D8();
    virtual void unknown4E0();
    virtual void unknown4E8();
    virtual void unknown4F0();
    virtual void unknown4F8();
    virtual void unknown500();
    virtual void unknown508();
    virtual void unknown510();
    virtual void unknown518();
    virtual void unknown520();
    virtual void unknown528();
    virtual void unknown530();
    virtual void unknown538();
    virtual void unknown540();
    virtual void unknown548();
    virtual void unknown550();
    virtual void unknown558();
    virtual void GetLinearVelocity(NiPoint3& arVelocity) const;
    virtual void unknown568();
    virtual void unknown570();
    virtual void unknown578();
    virtual void unknown580();
    virtual void unknown588();
    virtual void unknown590();
    virtual void unknown598();
    virtual void unknown5A0();
    virtual void unknown5A8();
    virtual void unknown5B0();
    virtual void unknown5B8();
    virtual void unknown5C0();
    virtual void unknown5C8();
    virtual void unknown5D0();
    virtual void unknown5D8();
    virtual void unknown5E0();
    virtual void unknown5E8();
    virtual void unknown5F0();
    virtual void unknown5F8();
    virtual bool IsDead(bool abNotEssential) const;
    virtual void unknown608();
    virtual void unknown610();
    virtual void unknown618();
    virtual void unknown620();
    virtual void unknown628();
    virtual void unknown630();
    virtual void unknown638();
    virtual void unknown640();
    virtual void unknown648();
    virtual void unknown650();
    virtual void unknown658();
    virtual void unknown660();
    virtual void unknown668();
    virtual void unknown670();
    virtual void unknown678();
    virtual void unknown680();
    virtual void unknown688();
    virtual void unknown690();
    virtual void unknown698();
    virtual void unknown6A0();
    virtual void unknown6A8();
    virtual void unknown6B0();
    virtual void unknown6B8();
    virtual void unknown6C0();
    virtual void unknown6C8();
    virtual void unknown6D0();
    virtual void unknown6D8();
    virtual void unknown6E0();
    virtual void unknown6E8();
    virtual void unknown6F0();
    virtual void unknown6F8();
    virtual void unknown700();
    virtual void unknown708();
    virtual void unknown710();
    virtual void unknown718();
    virtual void unknown720();
    virtual void unknown728();
    virtual void unknown730();
    virtual void unknown738();

    unsigned char pad030[0x88];
    TESObjectCELL* pParentCell;  // b8
    OBJ_REFR data;  // c0
    unsigned char pad0f0[0x20];
};

// Q14: the weapon type enumeration with our enumerator names (values -1 to 6 are the melee range the code tests)
enum WEAPON_TYPE
{
    WEAPON_TYPE_NONE = -1,
    WEAPON_TYPE_HAND_TO_HAND = 0,
    WEAPON_TYPE_ONE_HAND_SWORD = 1,
    WEAPON_TYPE_ONE_HAND_DAGGER = 2,
    WEAPON_TYPE_ONE_HAND_AXE = 3,
    WEAPON_TYPE_ONE_HAND_MACE = 4,
    WEAPON_TYPE_TWO_HAND_SWORD = 5,
    WEAPON_TYPE_TWO_HAND_AXE = 6,
    WEAPON_TYPE_GUN = 9
};

class TESObjectWEAP
{
public:
    unsigned char pad000[0x2cf];
    signed char cWeaponType;  // 2cf

    // Q14: our helpers, the weapon type as its enumeration and the melee test written as a switch
    WEAPON_TYPE GetWeaponType() const { return static_cast<WEAPON_TYPE>(cWeaponType); }
    bool IsMelee() const
    {
        switch (GetWeaponType())
        {
        case WEAPON_TYPE_NONE:
        case WEAPON_TYPE_HAND_TO_HAND:
        case WEAPON_TYPE_ONE_HAND_SWORD:
        case WEAPON_TYPE_ONE_HAND_DAGGER:
        case WEAPON_TYPE_ONE_HAND_AXE:
        case WEAPON_TYPE_ONE_HAND_MACE:
        case WEAPON_TYPE_TWO_HAND_SWORD:
        case WEAPON_TYPE_TWO_HAND_AXE:
            return true;
        default:
            return false;
        }
    }
};


template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

template <class T0, template <class> class T1>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer() { T1<T0>::Release(pPtr); }

    T0* pPtr;
};

template <class T>
class BGSObjectInstanceT
{
public:
    T* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};


class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetActorHandle();
    virtual void unknown740();
    virtual void unknown748();
    virtual void unknown750();
    virtual void unknown758();
    virtual void unknown760();
    virtual void unknown768();
    virtual void unknown770();
    virtual void unknown778();
    virtual void unknown780();
    virtual void unknown788();
    virtual void unknown790();
    virtual void unknown798();
    virtual void unknown7A0();
    virtual void unknown7A8();
    virtual void unknown7B0();
    virtual void unknown7B8();
    virtual void unknown7C0();
    virtual void unknown7C8();
    virtual void unknown7D0();
    virtual void unknown7D8();
    virtual void unknown7E0();
    virtual void unknown7E8();
    virtual void unknown7F0();
    virtual void unknown7F8();
    virtual void unknown800();
    virtual void unknown808();
    virtual void unknown810();
    virtual void unknown818();
    virtual void unknown820();
    virtual void unknown828();
    virtual void unknown830();
    virtual void unknown838();
    virtual void unknown840();
    virtual void unknown848();
    virtual void unknown850();
    virtual void unknown858();
    virtual void unknown860();
    virtual void unknown868();
    virtual void unknown870();
    virtual void unknown878();
    virtual void unknown880();
    virtual void unknown888();
    virtual void unknown890();
    virtual NiPoint3 GetPoint(int which) const;
    ActorKnowledge* GetActorKnowledge(Actor* actor);
    float GetHeight() const;
    CFilter GetCollisionFilter() const;
    float Actor_GetWidth() const;
    bool GetHostileToActor(Actor* apActor);
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aEquipIndex) const;

    // Q14: our helpers, the gun state test (sighted or firing sighted) and the weapon state as its enumeration
    bool IsInSights() const { return nGunState == 6 || nGunState == 8; }
    WEAPON_STATE GetWeaponState() const { return static_cast<WEAPON_STATE>(nWeaponState); }

    unsigned char pad138[0x1c8];
    AIProcess* process;
    unsigned char pad308[0x188];
};

class PlayerCharacter : public Actor
{
public:
    void GetAutoAimActor(NiPointer<Actor>&) const;
    NiPoint3 UpdateMagnetism(const NiPoint3&, const NiPoint3& arAngleDeltaRad);

    unsigned char pad490[0x6cc];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hGrabbedObject;  // b5c
    unsigned char padb60[0xf8];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > autoAimActor;
    unsigned char padc5c[0xfc];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hMagnetismActor;  // d58
    NiPoint3 kMagnetismActorPos;  // d5c
    unsigned char padd68[0x98];
    unsigned char ucFlagsE00;  // e00
    unsigned char ucFlagsE01;  // e01
    unsigned char pade02[0x0e];
};

extern NiPointer<PlayerCharacter> pPlayer;

template <class T, class TAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { T* pbuffer = static_cast<T*>(QBuffer()); return pbuffer[auiIndex]; }
};

class ProcessLists
{
public:
    unsigned char pad000[0x40];
    BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> highActorHandles;  // 40
};

class MenuTopicManager
{
public:
    unsigned char pad000[0x14];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hSpeaker;  // 14
    unsigned char pad018[0x14];
    float fTimer2c;  // 2c
    unsigned char pad030[0x1c];
    bool bFlag4c;  // 4c
};

class ViewCasterBase
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QMagnetismRef() const;
};

class ViewCaster : public ViewCasterBase
{
};


template <class HandleType> class BSPointerHandleManager;
template <> class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspSmartPointerOut)
    {
        if (arHandle.iBits)
        {
            const unsigned int uiEntryIndex = arHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = arHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            arspSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (arspSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            {
                arHandle.iBits = 0;
                arspSmartPointerOut = 0;
            }
        }
        else
        {
            arspSmartPointerOut = 0;
        }
        return arspSmartPointerOut != 0;
    }
};

namespace PlayerMagnetismUtil
{
    // src: PC_PDB_2019 class layout (size 0x50)
    class ActorTargetFinder
    {
    public:
        ActorTargetFinder();
        bool operator()(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& ahActor);
        void CalculateMagnetism(float& arfFalloffMult, const NiPoint3& arAngleDelta, Actor* apActor, float afBorderWidth);

        NiPointer<Actor> spActorTarget;   // 00
        NiPointer<Actor> spAutoAimActor;  // 08
        NiPoint3 AimingPos;               // 10
        NiPoint3 AimingDir;               // 1c
        NiPoint3 AimingDirPerpXY;         // 28
        NiPoint3 AimingDirUp;             // 34
        float fBestTargetScore;           // 40
        float fAimingPosProjUp;           // 44
        bool bIsValid;                    // 48
    };
}

namespace MovementUtils
{
    float ComputeHeadingOffsetBetweenVectors(const NiPoint3& arFrom, const NiPoint3& arTo);
}

extern SettingT<INISettingCollection> fMagnetismZeroInputFalloffSec;
extern SettingT<INISettingCollection> fMagnetismFalloffBorderWidth;
extern SettingT<INISettingCollection> fMagnetismSightsFalloffBorderWidth;
extern SettingT<INISettingCollection> fDialogueMagnetismFalloffBorder;
extern SettingT<INISettingCollection> fMagnetismInputRotationTargetMoveYaw;
extern SettingT<INISettingCollection> fMagnetismInputRotationTargetMoveYawLimit;
extern SettingT<INISettingCollection> fMagnetismObjHeadingMult;
extern SettingT<INISettingCollection> fMagnetismObjLookingMult;
extern SettingT<INISettingCollection> fMagnetismStrafeMinDistance;
extern SettingT<INISettingCollection> fDialogueMagnetismInputRotationLimit;
extern SettingT<INISettingCollection> fDialogueMagnetismInputMovementLimit;
extern SettingT<INISettingCollection> fMagnetismMeleeMovementLimit;
extern SettingT<INISettingCollection> fMagnetismMeleeRotationPitchLimit;
extern SettingT<INISettingCollection> fMagnetismMeleeRotationYawLimit;
extern SettingT<INISettingCollection> fMagnetismSightsInputRotationTargetMoveYaw;
extern SettingT<INISettingCollection> fMagnetismSightsMovementLimit;
extern SettingT<INISettingCollection> fMagnetismSightsRotationPitchLimit;
extern SettingT<INISettingCollection> fMagnetismSightsRotationYawLimit;
extern SettingT<INISettingCollection> fMagnetismInputMovementLimit;
extern SettingT<INISettingCollection> fMagnetismInputRotationPitchLimit;
extern SettingT<INISettingCollection> fMagnetismInputRotationYawLimit;

extern BSInputDeviceManager* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;  // BSInputDeviceManager singleton
extern ViewCaster* BSTSingletonSDMBase_pinstanceS_ViewCaster;            // ViewCaster singleton
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;          // ProcessLists singleton
extern MenuTopicManager* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;      // MenuTopicManager singleton
extern const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > BSUntypedPointerHandle_21_5_hNull;  // BSUntypedPointerHandle<21, 5>::hNull
extern BGSEquipIndex BGSEquipIndex_DEFAULT;          // the default equip index
extern float PlayerMagnetismUtil_fZeroInputFalloffSec;                  // the zero-input falloff timer
extern float appTimer_fDelta;                  // the frame time
extern float appTimer_fRealTimeDelta;                  // the frame time
extern const NiPoint3 NiPoint3_INFINITY_POINT3;         // the no-target position
extern const __m128 DirectX_g_XMInfinity;           // DirectX::g_XMInfinity

extern const __m128 DirectX_g_XMMask3;           // mask to clear lane W

class __declspec(align(16)) AlignedPoint : public NiPoint3A
{
public:
    AlignedPoint() {}
    AlignedPoint(const NiPoint3& pt) : NiPoint3A(pt) {}
    AlignedPoint(const __m128& vec) : NiPoint3A(vec) {}
    using NiPoint3A::operator=;
};

inline __m128 Dot3(const __m128& a, const __m128& b)
{
    __m128 prod = _mm_mul_ps(a, b);
    __m128 yz = _mm_shuffle_ps(prod, prod, _MM_SHUFFLE(2,1,2,1));
    prod = _mm_add_ss(prod, yz);
    yz = _mm_shuffle_ps(yz, yz, _MM_SHUFFLE(1,1,1,1));
    prod = _mm_add_ss(prod, yz);
    return _mm_shuffle_ps(prod, prod, 0);
}

inline __m128 Cross3(const __m128& a, const __m128& b)
{
    __m128 ayzx = _mm_shuffle_ps(a, a, _MM_SHUFFLE(3,0,2,1));
    __m128 bzxy = _mm_shuffle_ps(b, b, _MM_SHUFFLE(3,1,0,2));
    __m128 p = _mm_mul_ps(ayzx, bzxy);
    __m128 azxy = _mm_shuffle_ps(ayzx, ayzx, _MM_SHUFFLE(3,0,2,1));
    __m128 byzx = _mm_shuffle_ps(bzxy, bzxy, _MM_SHUFFLE(3,1,0,2));
    return _mm_and_ps(_mm_sub_ps(p, _mm_mul_ps(azxy, byzx)), DirectX_g_XMMask3);
}

// XYZ length used by the target search. Infinite distances contribute zero.
inline float AimDistance(const __m128& v)
{
    __m128 squared = _mm_mul_ps(v, v);
    __m128 zy = _mm_shuffle_ps(squared, squared, _MM_SHUFFLE(1,2,1,2));
    squared = _mm_add_ss(squared, zy);
    squared = _mm_add_ss(squared, _mm_shuffle_ps(zy, zy, _MM_SHUFFLE(1,1,1,1)));
    __m128 length = _mm_sqrt_ps(_mm_shuffle_ps(squared, squared, 0));
    return _mm_cvtss_f32(_mm_and_ps(length, _mm_cmpneq_ps(length, DirectX_g_XMInfinity)));
}

// Q14: our helper, a value limited to a range (the upper bound tested first)
inline float Clamp(float fValue, float fMin, float fMax)
{
    if (fValue > fMax)
        return fMax;
    if (fValue < fMin)
        return fMin;
    return fValue;
}

// Q14: our helper, a value limited to a range, adjusted in place
inline float ClampValue(float fValue, float fMin, float fMax)
{
    if (fValue > fMax)
        fValue = fMax;
    else if (fValue < fMin)
        fValue = fMin;
    return fValue;
}

inline float NiASin(float fValue)
{
    if (-1.0f < fValue)
    {
        if (fValue < 1.0f)
            return asinf(fValue);
        return 1.5707964f;
    }
    return -1.5707964f;
}


class NiNode : public NiRefObject
{
public:
    unsigned char pad010[0x60];
    NiTransform world;
};

class TESCamera
{
public:
    bool GetCameraRoot(NiPointer<NiNode>& root);
};
extern TESCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;

template<> class BSPointerHandleManagerInterface<Actor, HandleManager>
{
public:
    static bool GetSmartPointer(const BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> >&, NiPointer<Actor>&);
};

inline void PlayerCharacter::GetAutoAimActor(NiPointer<Actor>& out) const
{
    NiPointer<Actor> actor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(autoAimActor, actor);
    if (actor && actor->Get3D())
        out = actor;
    else
        out = 0;
}

inline PlayerMagnetismUtil::ActorTargetFinder::ActorTargetFinder()
    : fBestTargetScore(FLT_MAX)
{
    NiPointer<NiNode> root;
    BSTSingletonSDMBase_pinstanceS_PlayerCamera->GetCameraRoot(root);
    if (root)
    {
        AimingPos = root->world.m_Translate;
        const NiPoint4& forward = root->world.m_Rotate.m_pEntry[1];
        AimingDir = NiPoint3(forward.v.x, forward.v.y, forward.v.z);
        AimingDirPerpXY = NiPoint3(-AimingDir.y, AimingDir.x, 0.0f);
        AimingDirPerpXY.Unitize();
        const NiPoint4& up = root->world.m_Rotate.m_pEntry[2];
        AimingDirUp = NiPoint3(up.v.x, up.v.y, up.v.z);
        fAimingPosProjUp = AimingPos.Dot(AimingDirUp);
        pPlayer->GetAutoAimActor(spAutoAimActor);
    }
    else
    {
        AimingPos = AimingDir = AimingDirPerpXY = AimingDirUp = NiPoint3::ZERO;
        fAimingPosProjUp = 0.0f;
    }
    bIsValid = AimingDir != NiPoint3::ZERO;
}

extern float fMagnetismFalloffBorderMinRange_uValue_str;
extern float fMagnetismFalloffBorderMaxRange_uValue_str;
extern float fMagnetismMinActorWidth_uValue_str;
extern float fMagnetismFalloffBorderMaxMult_uValue_str;
extern float fMagnetismFalloffBorderMinMult_uValue_str;
extern float fMagnetismFalloffExponent_uValue_str;

// PlayerMagnetismUtil::ActorTargetFinder::CalculateMagnetism, 0x140f014f0
inline void PlayerMagnetismUtil::ActorTargetFinder::CalculateMagnetism(
    float& arfFalloffMult, const NiPoint3& arAngleDelta, Actor* apActor, float afBorderWidth)
{
    arfFalloffMult = 1.0f;
    if (!apActor || !bIsValid)
        return;

    AlignedPoint delta(_mm_sub_ps(apActor->data.Location, AlignedPoint(AimingPos)));
    float distance = Clamp(sqrtf(delta.Dot(delta)), fMagnetismFalloffBorderMinRange_uValue_str, fMagnetismFalloffBorderMaxRange_uValue_str);
    float t = (distance - fMagnetismFalloffBorderMinRange_uValue_str) / (fMagnetismFalloffBorderMaxRange_uValue_str - fMagnetismFalloffBorderMinRange_uValue_str);
    float scale = t * (fMagnetismFalloffBorderMaxMult_uValue_str - fMagnetismFalloffBorderMinMult_uValue_str) + fMagnetismFalloffBorderMinMult_uValue_str;
    float width = apActor->Actor_GetWidth();
    float border = ((width < fMagnetismMinActorWidth_uValue_str ? fMagnetismMinActorWidth_uValue_str : width) * 0.5f + afBorderWidth) * scale;

    if (border > 0.0f)
    {
        NiMatrix3 rotation;
        rotation.FromEulerAnglesZXY(arAngleDelta.z, arAngleDelta.x, 0.0f);
        float side = delta.Dot(rotation * AimingDirPerpXY);
        arfFalloffMult = 1.0f - powf(fabsf(Clamp(side, -border, border)) / border, fMagnetismFalloffExponent_uValue_str);
    }
}


class AIProcess
{
public:
    NiNode* AIProcess_GetHeadNode();
};

class ActorKnowledge
{
public:
    struct Detection
    {
        unsigned char pad00[0x50];
        unsigned int flags;
    };
    unsigned char pad00[0x28];
    Detection* detection;
};

class CFilter
{
public:
    CFilter() : value(0) {}
    unsigned int value;
};

struct bhkCollisionQueryResultHandle
{
    bhkCollisionQueryResultHandle() : value(-1) {}
    __int64 value;
};
class hknpCollisionResult;
struct bhkCollisionQueryResult
{
    bhkCollisionQueryResult() : data(0), size(0), flags(7) {}
    bool HasHit() const;
    hknpCollisionResult* data;
    int size, flags;
};

// Ray input and request use the constructor names in the shared symbol map.
struct Object
{
    void* filter;
    unsigned short material;
    unsigned int filterInfo;
    void* userData;
    unsigned char flags;
    hkcdRay ray;
    unsigned int type;
};
class Object2
{
public:
    Object2(const Object&, unsigned char);
    ~Object2() { if (object) object->removeReference(); }
    unsigned char pad00[0x30];
    unsigned __int64 mask;
    hkReferencedObject* object;
    unsigned int type, flags;
};
class bhkCollisionQueryRequest : public Object2
{
public:
    bhkCollisionQueryRequest(const Object& ray) : Object2(ray, 1) {}
};
namespace bhkCollisionQuery
{
    enum ResultsState { READY = 1, EXPIRED = 3 };
    ResultsState GetResults(const bhkCollisionQueryResultHandle&, bhkCollisionQueryResult&, bhkCollisionQueryRequest*);
    bhkCollisionQueryResultHandle RequestQuery(const bhkCollisionQueryRequest&);
}

extern float fMagnetismMaxActorDistance_uValue_str;
extern float fMagnetismFalloffBorderWidth_uValue_str;
extern float fMagnetismFalloffBorderHeight_uValue_str;
extern float RAD_TO_DEG_PlayerCharacter_Combat;
extern float fBS2HkScaleSC_PlayerCharacter_Combat;
extern const __m128 vBS2HkScaleSC_PlayerCharacter_Combat;
extern BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > PlayerMagnetismUtil_hLOSCheckActor;
extern bhkCollisionQueryResultHandle PlayerMagnetismUtil_hLOSRaycast;
// Check each high-process actor against the horizontal and vertical aim borders.
inline bool PlayerMagnetismUtil::ActorTargetFinder::operator()(const BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> >& ahActor)
{
    NiPointer<Actor> actor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActor, actor);
    if (!bIsValid || !actor || actor->IsDead(false) || !actor->Get3D())
        return true;

    AlignedPoint delta(_mm_sub_ps(actor->data.Location, AlignedPoint(AimingPos)));
    delta.z += actor->GetHeight() * 0.5f;
    float along = _mm_cvtss_f32(Dot3(AlignedPoint(AimingDir), delta));
    if (along <= 0.0f || delta.Dot(delta) > fMagnetismMaxActorDistance_uValue_str * fMagnetismMaxActorDistance_uValue_str)
        return true;
    float side = _mm_cvtss_f32(Dot3(AlignedPoint(AimingDirPerpXY), delta));
    float width = actor->Actor_GetWidth();
    float radius = (width < fMagnetismMinActorWidth_uValue_str ? fMagnetismMinActorWidth_uValue_str : width) * 0.5f;
    float distance = AimDistance(delta);
    float t = (Clamp(distance, fMagnetismFalloffBorderMinRange_uValue_str, fMagnetismFalloffBorderMaxRange_uValue_str) - fMagnetismFalloffBorderMinRange_uValue_str) / (fMagnetismFalloffBorderMaxRange_uValue_str - fMagnetismFalloffBorderMinRange_uValue_str);
    float scale = t * (fMagnetismFalloffBorderMaxMult_uValue_str - fMagnetismFalloffBorderMinMult_uValue_str) + fMagnetismFalloffBorderMinMult_uValue_str;
    float limit = (fMagnetismFalloffBorderWidth_uValue_str + radius) * scale;
    if (side < -limit || side > limit)
        return true;

    NiPoint3 p = actor->data.Location;
    float margin = scale * fMagnetismFalloffBorderHeight_uValue_str;
    p.z -= margin;
    float bottom = p.Dot(AimingDirUp);
    p.z += 2.0f * margin + actor->GetHeight();
    if (fAimingPosProjUp < bottom || fAimingPosProjUp > p.Dot(AimingDirUp))
        return true;

    // Only the auto-aim actor is eligible for a deferred line-of-sight test.
    ActorKnowledge* knowledge = pPlayer->GetActorKnowledge(actor);
    if (!knowledge || !knowledge->detection || !(knowledge->detection->flags & 8))
    {
        bool visible = false;
        if (actor != spAutoAimActor)
            return true;
        if (!(ahActor == PlayerMagnetismUtil_hLOSCheckActor))
        {
            PlayerMagnetismUtil_hLOSCheckActor = ahActor;
            PlayerMagnetismUtil_hLOSRaycast.value = -1;
        }
        else if (PlayerMagnetismUtil_hLOSRaycast.value != -1)
        {
            bhkCollisionQueryResult result;
            bhkCollisionQuery::ResultsState state = bhkCollisionQuery::GetResults(PlayerMagnetismUtil_hLOSRaycast, result, 0);
            if (state == bhkCollisionQuery::READY)
            {
                visible = !result.HasHit();
                PlayerMagnetismUtil_hLOSRaycast.value = -1;
            }
            else if (state == bhkCollisionQuery::EXPIRED)
                PlayerMagnetismUtil_hLOSRaycast.value = -1;
        }
        if (PlayerMagnetismUtil_hLOSRaycast.value != -1)
            return true;
        {
            NiPointer<NiNode> node = actor->process ? actor->process->AIProcess_GetHeadNode() : 0;
            AlignedPoint end(node ? node->world.m_Translate : actor->GetPoint(3));
            Object ray = {};
            ray.material = 0xffff;
            ray.ray.m_origin.set(AimingPos.x * fBS2HkScaleSC_PlayerCharacter_Combat, AimingPos.y * fBS2HkScaleSC_PlayerCharacter_Combat, AimingPos.z * fBS2HkScaleSC_PlayerCharacter_Combat, 0.0f);
            hkVector4f hit;
            hit.m_quad = _mm_and_ps(_mm_mul_ps(end, vBS2HkScaleSC_PlayerCharacter_Combat), DirectX_g_XMMask3);
            ray.ray.m_direction.setSub(hit, ray.ray.m_origin);
            ray.ray.m_direction.setW(hkSimdReal::getConstant<HK_QUADREAL_1>());
            __m128 dir = ray.ray.m_direction.m_quad;
            ray.ray.m_direction.m_quad = _mm_andnot_ps(_mm_cmpeq_ps(dir, _mm_setzero_ps()), dir);
            ray.ray.m_invDirection.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(ray.ray.m_direction);
            ray.ray.m_invDirection.setInt24W(_mm_movemask_ps(_mm_cmpge_ps(ray.ray.m_direction.m_quad, _mm_setzero_ps())) & 7);
            ray.filterInfo = actor->GetCollisionFilter().value & 0xffff0000;
            bhkCollisionQueryRequest request(ray);
            request.mask = 0x28026617;
            request.flags |= 128;
            PlayerMagnetismUtil_hLOSRaycast = bhkCollisionQuery::RequestQuery(request);
        }
        if (!visible)
            return true;
    }

    float score = 0.0f;
    if (distance > 0.0f)
    {
        float c = along / distance;
        score = (c <= -1.0f ? 3.14159265f : c >= 1.0f ? 0.0f : acosf(c)) * RAD_TO_DEG_PlayerCharacter_Combat;
    }
    if (score < fBestTargetScore)
    {
        fBestTargetScore = score;
        spActorTarget = actor;
    }
    return true;
}

// Keep both the magnitude and the direction for the strafe correction.
struct NormalizedDirection
{
    __m128 length;
    __m128 unit;
    explicit NormalizedDirection(const __m128& v)
    {
        length = _mm_sqrt_ps(Dot3(v, v));
        const __m128 inf = _mm_load_ps(DirectX_g_XMInfinity.m128_f32);
        __m128 valid = _mm_cmpneq_ps(length, _mm_setzero_ps());
        __m128 normalized = _mm_and_ps(_mm_div_ps(v, length), valid);
        __m128 mask = _mm_cmpneq_ps(inf, length);
        unit = _mm_and_ps(normalized, mask);
        length = _mm_and_ps(length, mask);
    }
    float GetLength() const { return _mm_cvtss_f32(length); }
};

// src: PC_PDB_2019 0x140efb120
NiPoint3 PlayerCharacter::UpdateMagnetism(const NiPoint3&, const NiPoint3& arAngleDeltaRad)
{
    NiPoint3 result(NiPoint3::ZERO);
    uint32_t i = 0;
    if (BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager->IsGamepadConnected())
    {
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hmagnetismRef = BSTSingletonSDMBase_pinstanceS_ViewCaster->QMagnetismRef();
        NiPointer<TESObjectREFR> spmagnetismRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hmagnetismRef, spmagnetismRef);
        Actor* ptarget = 0;
        if (spmagnetismRef && spmagnetismRef->cFormType == 0x41)
            ptarget = static_cast<Actor*>(static_cast<TESObjectREFR*>(spmagnetismRef));
        PlayerMagnetismUtil::ActorTargetFinder targetFinder;
        if (!ptarget && !spmagnetismRef && targetFinder.bIsValid)
        {
            ProcessLists* pprocessLists = BSTSingletonSDMBase_pinstanceS_ProcessLists;
            bool bcontinue = true;
            for (i = 0; i < pprocessLists->highActorHandles.size && bcontinue; ++i)
                bcontinue = targetFinder(pprocessLists->highActorHandles[i]);
            ptarget = targetFinder.spActorTarget;
            if (ptarget)
            {
                spmagnetismRef = targetFinder.spActorTarget;
                hmagnetismRef = targetFinder.spActorTarget->GetHandle();
            }
        }

        if (arAngleDeltaRad == NiPoint3::ZERO)
        {
            float fremaining = PlayerMagnetismUtil_fZeroInputFalloffSec - appTimer_fRealTimeDelta;
            PlayerMagnetismUtil_fZeroInputFalloffSec = fremaining >= 0.0f ? fremaining : 0.0f;
        }
        else
        {
            PlayerMagnetismUtil_fZeroInputFalloffSec = fMagnetismZeroInputFalloffSec.Float();
        }

        if (ptarget)
        {
            MenuTopicManager* ptopicManager = BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
            bool bdialogueTarget = ptopicManager->bFlag4c && ptopicManager->fTimer2c <= 0.0f &&
                ptarget->GetActorHandle() == BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >(ptopicManager->hSpeaker) &&
                (pPlayer->ucFlagsE00 & 0x20);
            bool bsights = IsInSights() && !(ucFlagsE01 & 4);
            if (bdialogueTarget || (!ptarget->IsDead(false) && ptarget->GetHostileToActor(pPlayer) && GetWeaponState() >= 3))
            {
                float ffalloffMult = 0.0f;
                float fborderWidth = bdialogueTarget ? fDialogueMagnetismFalloffBorder.Float() :
                    (bsights ? fMagnetismSightsFalloffBorderWidth.Float() : fMagnetismFalloffBorderWidth.Float());
                targetFinder.CalculateMagnetism(ffalloffMult, arAngleDeltaRad, ptarget, fborderWidth);
                float fzeroInputMult = PlayerMagnetismUtil_fZeroInputFalloffSec / fMagnetismZeroInputFalloffSec.Float();
                ffalloffMult *= (fzeroInputMult > 0.0f ? (fzeroInputMult < 1.0f ? fzeroInputMult : 1.0f) : 0.0f);

                float ftargetMoveYaw = fMagnetismInputRotationTargetMoveYaw.Float();
                float fpitchLimit;
                float fyawLimit;
                float fmovementLimit;
                if (bdialogueTarget)
                {
                    fpitchLimit = fDialogueMagnetismInputRotationLimit.Float();
                    fmovementLimit = fDialogueMagnetismInputMovementLimit.Float();
                    fyawLimit = fDialogueMagnetismInputRotationLimit.Float();
                }
                else
                {
                    BGSObjectInstanceT<TESObjectWEAP> weapon = GetCurrentWeapon(BGSEquipIndex_DEFAULT);
                    if (weapon.pObject && weapon.pObject->IsMelee())
                    {
                        fmovementLimit = fMagnetismMeleeMovementLimit.Float();
                        fpitchLimit = fMagnetismMeleeRotationPitchLimit.Float();
                        fyawLimit = fMagnetismMeleeRotationYawLimit.Float();
                    }
                    else if (bsights)
                    {
                        ftargetMoveYaw = fMagnetismSightsInputRotationTargetMoveYaw.Float();
                        fmovementLimit = fMagnetismSightsMovementLimit.Float();
                        fpitchLimit = fMagnetismSightsRotationPitchLimit.Float();
                        fyawLimit = fMagnetismSightsRotationYawLimit.Float();
                    }
                    else
                    {
                        fmovementLimit = fMagnetismInputMovementLimit.Float();
                        fpitchLimit = fMagnetismInputRotationPitchLimit.Float();
                        fyawLimit = fMagnetismInputRotationYawLimit.Float();
                    }
                }

                AlignedPoint targetDir;
                _mm_store_ps(&targetDir.x, _mm_sub_ps(ptarget->data.Location, data.Location));
                targetDir.z = 0.0f;
                NormalizedDirection normalized(targetDir);
                AlignedPoint unitZ(NiPoint3::UNIT_Z);
                float fdistance = normalized.GetLength();
                targetDir = normalized.unit;
                AlignedPoint targetDirPerp;
                _mm_store_ps(&targetDirPerp.x, Cross3(_mm_load_ps(&targetDir.x), _mm_load_ps(&unitZ.x)));
                AlignedPoint playerMoveDelta;
                GetLinearVelocity(playerMoveDelta);
                playerMoveDelta.z = 0.0f;
                _mm_store_ps(&playerMoveDelta.x, _mm_mul_ps(_mm_load_ps(&playerMoveDelta.x), _mm_set_ps1(appTimer_fDelta)));
                __m128 vstrafe = Dot3(_mm_load_ps(&playerMoveDelta.x), _mm_load_ps(&targetDirPerp.x));
                float fangle = 0.0f;
                if (fdistance > 0.0f)
                {
                    float fminDistance = fMagnetismStrafeMinDistance.Float();
                    fangle = -NiASin(_mm_cvtss_f32(vstrafe) / (fminDistance > fdistance ? fminDistance : fdistance));
                }
                float fmaxMove = fabsf(fangle) * fmovementLimit;
                float fmove = fangle * ffalloffMult;
                result.z += Clamp(fmove, -fmaxMove, fmaxMove);

                if (hMagnetismActor == ptarget->GetActorHandle() && kMagnetismActorPos != NiPoint3_INFINITY_POINT3)
                {
                    NiPoint3 currentTargetDir;
                    NiPoint3 prevTargetDir = kMagnetismActorPos - targetFinder.AimingPos;
                    AlignedPoint kcurrentDelta;
                    __declspec(align(16)) NiPoint3A aimingPos;
                    aimingPos = targetFinder.AimingPos;
                    _mm_store_ps(&kcurrentDelta.x, _mm_sub_ps(ptarget->data.Location, _mm_load_ps(&aimingPos.x)));
                    currentTargetDir = kcurrentDelta;
                    float fheading = MovementUtils::ComputeHeadingOffsetBetweenVectors(prevTargetDir, currentTargetDir) * ftargetMoveYaw;
                    float flimit = fMagnetismInputRotationTargetMoveYawLimit.Float();
                    fheading = ClampValue(fheading, -flimit, flimit);
                    result.z += fheading * ffalloffMult;
                }
                result.z -= fyawLimit * ffalloffMult * arAngleDeltaRad.z;
                result.x -= fpitchLimit * ffalloffMult * arAngleDeltaRad.x;
            }
            hMagnetismActor = ptarget->GetActorHandle();
            kMagnetismActorPos = ptarget->data.Location;
        }
        else
        {
            if (spmagnetismRef && !(hmagnetismRef == hGrabbedObject))
            {
                result.z = -(fMagnetismObjHeadingMult.Float() * arAngleDeltaRad.z);
                result.x = -(fMagnetismObjLookingMult.Float() * arAngleDeltaRad.x);
            }
            hMagnetismActor = BSUntypedPointerHandle_21_5_hNull;
            kMagnetismActorPos = NiPoint3_INFINITY_POINT3;
        }
    }
    return result;
}
}   // namespace ns_PlayerCharacter_UpdateMagnetism
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140efce90  game/ai/PlayerCharacter_Combat.cpp:687
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_PlayerCharacter_UseAmmo {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

extern const unsigned BGSEquipIndex_DEFAULT;
class BGSEquipIndex {
public:
  unsigned uiIndex;
  BGSEquipIndex() : uiIndex(BGSEquipIndex_DEFAULT) {}
};
class TESBoundObject : public TESForm {};
class TESAmmo : public TESBoundObject {
public:
  char formData[0x168 - sizeof(TESBoundObject)];
  unsigned uiHealth;
};
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};
class TESObjectWEAP : public TESBoundObject {
public:
  struct InstanceData : TBO_InstanceData {
    char properties[0x68 - sizeof(TBO_InstanceData)];
    TESAmmo *pAmmo;
    char modifiers[0x110 - 0x70];
    unsigned uiFlags;
    char values[0x130 - 0x114];
    unsigned short usAmmoCapacity;
    unsigned short usAttackDamage;
    unsigned short usRank;
    unsigned char cAccuracyBonus;
    char eType;
  };
  char formData[0x198 - sizeof(TESBoundObject)];
  InstanceData WeaponData;
};
template <class T> class BGSObjectInstanceT {
public:
  T *object;
  TBO_InstanceData *instanceData;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >
    ObjectRefHandle;

namespace BGSInventoryListEvent {
struct Event {
  unsigned short changeType;
  ObjectRefHandle owner;
  void *objAffected;
  unsigned count;
  unsigned stackID;
  Event(unsigned short t, const ObjectRefHandle &h)
      : changeType(t), owner(h), objAffected(0), count(0), stackID(0) {}
};
}

class BGSAction;
class BGSAnimationSequencer;
struct ActionQueue;
class TESIdleForm;
class ActionInput {
public:
  enum ACTIONPRIORITY { Normal = 2 };
  struct Data {
    union {
      float fData;
      int iData;
      unsigned uiData;
    };
    Data(float value) : fData(value) {}
  };
  virtual ~ActionInput();
  virtual ActorState *GetActorState() const;
  virtual ActionQueue *GetActionQueue() const;
  virtual BGSAnimationSequencer *GetAnimationSequencer() const;
  TESObjectREFR *spRef;
  TESObjectREFR *spTargetRef;
  BGSAction *pAction;
  unsigned ePriority;
  Data ActionData;

protected:
  ActionInput(ACTIONPRIORITY, TESObjectREFR *, BGSAction *, TESObjectREFR *,
              Data);
};
class ActionOutput {
public:
  BSFixedString AnimEvent, TargetAnimEvent;
  int iResult;
  TESIdleForm *pSequence;
  const TESIdleForm *pAnimObjIdle;
  unsigned uiSequenceIndex;
  ActionOutput() : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
  virtual ~BGSActionData() {}
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt();
  unsigned uiFlags;
  BGSActionData(ACTIONPRIORITY priority, TESObjectREFR *source,
                BGSAction *action, TESObjectREFR *target, Data data)
      : ActionInput(priority, source, action, target, data), uiFlags(0) {}
};
class TESActionData : public BGSActionData {
public:
  virtual ActorState *GetActorState() const;
  virtual ActionQueue *GetActionQueue() const;
  virtual BGSAnimationSequencer *GetAnimationSequencer() const;
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt();
  TESActionData(ACTIONPRIORITY priority, TESObjectREFR *source,
                BGSAction *action, TESObjectREFR *target, Data data)
      : BGSActionData(priority, source, action, target, data) {}
};

class BGSDefaultObjectManager : public TESForm {
public:
  BGSAction *objects[394];
  BGSAction *GetReload() const { return objects[108]; }
};

class PlayerCharacter;

extern bool PlayerCharacter_IsGodMode();
extern unsigned Actor_UseAmmo(Actor *self,
                              const BGSObjectInstanceT<TESObjectWEAP> &arWeapon,
                              BGSEquipIndex aEquipIndex, unsigned auiShotCount);
extern bool Actor_EquipAmmo(Actor *self, BGSEquipIndex aEquipIndex);
extern void PlayerCharacter_SetCurrentAmmoCount(PlayerCharacter *self, unsigned auiCount,
                          BGSEquipIndex aEquipIndex);
extern bool TESAmmo_GetReloadsWithAmmoRef(const TESAmmo *apAmmo);
// GetHandle receives the address of the return object after this.
extern ObjectRefHandle &TESObjectREFR_GetHandle(TESObjectREFR *self, ObjectRefHandle &result);
extern void BSTEventSource_BGSInventoryListEvent_Event_Notify(BGSInventoryList *self,
                          const BGSInventoryListEvent::Event &arEvent);
extern TESAmmo *Actor_GetCurrentAmmo(const Actor *self, BGSEquipIndex aEquipIndex);
namespace BGSEntryPoint { enum ENTRY_POINT { FillAmmo = 0x91 }; }
extern bool BGSEntryPoint_HandleEntryPoint(BGSEntryPoint::ENTRY_POINT entryPoint, Actor *actor, ...);
extern float BSRandom_Float0To1();
extern void PlayerCharacter_ScopedInventoryChangeMessageContext_ctor(void *self, bool a, bool b);
extern void PlayerCharacter_ScopedInventoryChangeMessageContext_dtor(void *self);

typedef BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> ExtraDataListPtr;
struct INSTANCE_FILTER;
// AddInventoryItem receives the smart pointer by address in its third argument.
extern void TESObjectREFR_AddInventoryItem(TESObjectREFR *self, TESBoundObject *apObj,
                          const ExtraDataListPtr &aspExtra, unsigned auiCount,
                          TESObjectREFR *apOldContainer, const INSTANCE_FILTER *apInstanceFilter,
                          const TESObjectREFR *apOverrideRef);
class PlayerCharacter : public Actor {
public:
  char pad[0xba0 - sizeof(Actor)];
  float fAutoReloadTimer;
  char padba4[0xda0 - 0xba4];
  TESObjectWEAP *pLastUsedThrownWeapon;
  char padda8[0xe01 - 0xda8];
  enum { AutoReload = 2, UsingScopeWithOverlay = 4 };
  unsigned char controlFlags;
  class ScopedInventoryChangeMessageContext {
  public:
    char data[8];
  };
  virtual unsigned UseAmmo(const BGSObjectInstanceT<TESObjectWEAP> &arWeapon,
                           BGSEquipIndex aEquipIndex, unsigned auiShotCount);
};
extern PlayerCharacter *pPlayer_2;

static __forceinline bool HasFlagImpl(unsigned flags, unsigned bit) { return ((flags >> bit) & 1) != 0; }
static __forceinline bool WeaponBit3(const BGSObjectInstanceT<TESObjectWEAP> &w) {
  return w.instanceData
      ? HasFlagImpl(static_cast<TESObjectWEAP::InstanceData *>(w.instanceData)->uiFlags, 3)
      : HasFlagImpl(w.object->WeaponData.uiFlags, 3);
}

// src: PC_PDB_2019 0x140efce90
unsigned PlayerCharacter::UseAmmo(const BGSObjectInstanceT<TESObjectWEAP> &arWeapon,
                                  BGSEquipIndex aEquipIndex,
                                  unsigned auiShotCount) {
  if (PlayerCharacter_IsGodMode())
    return 100;
  unsigned remaining;
  {
    ScopedInventoryChangeMessageContext scopedMessageContext;
    PlayerCharacter_ScopedInventoryChangeMessageContext_ctor(&scopedMessageContext, true, false);
    remaining = Actor_UseAmmo(this, arWeapon, aEquipIndex, auiShotCount);
    PlayerCharacter_ScopedInventoryChangeMessageContext_dtor(&scopedMessageContext);
  }
  if (arWeapon.object && (unsigned char)(arWeapon.object->WeaponData.eType - 10) <= 1) {
    if (remaining == 0)
      pLastUsedThrownWeapon = arWeapon.object;
    return remaining;
  }
  Actor_EquipAmmo(this, aEquipIndex);
  PlayerCharacter_SetCurrentAmmoCount(this, remaining, aEquipIndex);
  if (arWeapon.object) {
    TESAmmo *weaponAmmo = arWeapon.instanceData
        ? static_cast<TESObjectWEAP::InstanceData *>(arWeapon.instanceData)->pAmmo
        : arWeapon.object->WeaponData.pAmmo;
    bool reloadsWithAmmoRef = TESAmmo_GetReloadsWithAmmoRef(weaponAmmo);
    if (reloadsWithAmmoRef) {
      ObjectRefHandle owner;
      BGSInventoryListEvent::Event event(5, TESObjectREFR_GetHandle(this, owner));
      BSTEventSource_BGSInventoryListEvent_Event_Notify(pInventoryList, event);
    }
    TESAmmo *ammo = Actor_GetCurrentAmmo(this, BGSEquipIndex());
    if (aEquipIndex.uiIndex == BGSEquipIndex().uiIndex && remaining == 0 &&
        !reloadsWithAmmoRef && ammo && ammo->uiHealth == 0) {
      float ffillAmmoChance = 0;
      BGSEntryPoint_HandleEntryPoint(BGSEntryPoint::FillAmmo, pPlayer_2, &arWeapon, &ffillAmmoChance);
      float chance = ffillAmmoChance;
      if (BSRandom_Float0To1() <= chance) {
        unsigned short count = arWeapon.instanceData
            ? static_cast<TESObjectWEAP::InstanceData *>(arWeapon.instanceData)->usAmmoCapacity
            : arWeapon.object->WeaponData.usAmmoCapacity;
        ExtraDataListPtr extra = { 0 };
        TESObjectREFR_AddInventoryItem(this, ammo, extra, count, 0, 0, 0);
      }
    }
    const unsigned char controls = controlFlags;
    if ((controls & AutoReload) && remaining == 0 && !WeaponBit3(arWeapon)) {
      if (controls & UsingScopeWithOverlay) {
        fAutoReloadTimer = 0;
      } else {
        TESActionData reloadAction(ActionInput::Normal, this,
            BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().GetReload(),
            0, 0.0f);
        reloadAction.DoIt();
      }
    }
  }
  return remaining;
}
}   // namespace ns_PlayerCharacter_UseAmmo
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x140f00900  game/ai/PlayerCharacter_Combat.cpp:1532
namespace ns_PlayerMagnetismUtil_ActorTargetFinder_ctor {

// NiPoint3::ZERO
extern const NiPoint3 NiPoint3_ZERO;

class NiMatrix3
{
public:
    void GetRow(unsigned int uiRow, NiPoint3& kRow) const
    {
        kRow.x = m_pEntry[uiRow][0];
        kRow.y = m_pEntry[uiRow][1];
        kRow.z = m_pEntry[uiRow][2];
    }

    float m_pEntry[3][4];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};



class NiAVObject : public NiRefObject
{
public:
    unsigned char pad10[0x70 - 0x10];
    NiTransform m_kWorld;
};

class NiNode : public NiAVObject
{
};


class TESCamera
{
public:
    bool GetCameraRoot(NiPointer<NiNode>& rspNode);
};

class PlayerCamera : public TESCamera
{
public:
    static PlayerCamera* GetSingleton();
};

extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;

inline PlayerCamera* PlayerCamera::GetSingleton()
{
    return BSTSingletonSDMBase_pinstanceS_PlayerCamera;
}

class PlayerCharacter
{
public:
    static PlayerCharacter* GetSingleton();
    void GetAutoAimActor(NiPointer<Actor>& rspActor) const;
};

extern PlayerCharacter* pPlayer_2;

inline PlayerCharacter* PlayerCharacter::GetSingleton()
{
    return pPlayer_2;
}

namespace PlayerMagnetismUtil
{
// src: PC_PDB_2019 0x140f00900
class ActorTargetFinder
{
public:
    ActorTargetFinder();

    NiPointer<Actor> spActorTarget;
    NiPointer<Actor> spAutoAimActor;
    NiPoint3 AimingPos;
    NiPoint3 AimingDir;
    NiPoint3 AimingDirPerpXY;
    NiPoint3 AimingDirUp;
    float fBestTargetScore;
    float fAimingPosProjUp;
    bool bIsValid;
};

ActorTargetFinder::ActorTargetFinder() : fBestTargetScore(FLT_MAX)
{
    NiPointer<NiNode> spcamRoot;
    PlayerCamera::GetSingleton()->GetCameraRoot(spcamRoot);
    NiNode* pcamRoot = spcamRoot;
    if (pcamRoot)
    {
        AimingPos = pcamRoot->m_kWorld.m_Translate;
        pcamRoot->m_kWorld.m_Rotate.GetRow(1, AimingDir);
        AimingDirPerpXY = NiPoint3(-AimingDir.y, AimingDir.x, 0);
        AimingDirPerpXY.Unitize();
        pcamRoot->m_kWorld.m_Rotate.GetRow(2, AimingDirUp);
        fAimingPosProjUp = AimingDirUp.Dot(AimingPos);
        PlayerCharacter::GetSingleton()->GetAutoAimActor(spAutoAimActor);
    }
    else
    {
        AimingPos = NiPoint3_ZERO;
        AimingDir = NiPoint3_ZERO;
        AimingDirPerpXY = NiPoint3_ZERO;
        AimingDirUp = NiPoint3_ZERO;
        fAimingPosProjUp = 0.0f;
    }
    bIsValid = !(NiPoint3_ZERO == AimingDir);
}
}
}   // namespace ns_PlayerMagnetismUtil_ActorTargetFinder_ctor
