#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "NiAVObject.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiPoint4.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "BSHandleRefObject.h"
#include "BSIntrusiveRefCounted.h"
#include "TESForm.h"
#include "BSPointerHandle.h"
#include "BSTArray.h"
#include "OBJ_REFR.h"
#include "hkcdRay.h"
#include "MemoryManager.h"
#include "Setting.h"
#include <new>
#include <xmmintrin.h>
#include <DirectXMath.h>
#include "MagicTarget.h"
#include "shared/HandleManager.h"
#include "shared/hknpQueryFilterData.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/BGSSaveFormBuffer.h"
#include "types/NiNode.h"
#include "types/TBO_InstanceData.h"
#include "types/EffectItem.h"
#include "types/TESObject.h"
#include "types/hknpCollisionQuery.h"

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x140c67d60 (function name, parameters and locals)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0, I0, ...) are ours; bytes no
// member names are gaps named by their offset)

class TESObjectCELL;
class TESWorldSpace;

// NiPoint3A is in the kit; the transform's player adjust point is named in the PDB.
extern NiPoint3A NiTransform_PlayerAdjust;  // NiTransform::PlayerAdjust (src: PDB 1.10.155)
extern SettingT<GameSettingCollection> fMagicUnitsPerFoot;  // src: PC_PDB_2019 0x14372d320
extern const float fHk2BSScaleSC_MagicCaster;  // fHk2BSScaleSC (src: PC_PDB_2019, this file's copy)
static const float fBS2HkScaleSC_MagicCaster = 1.0f / fHk2BSScaleSC_MagicCaster;  // fBS2HkScaleSC (src: PDB 1.10.155)

// src: PDB 1.10.155 (class CFilter, members, the layer and part enumerations)
enum COL_LAYER
{
    L_UNIDENTIFIED = 0,
    L_STATIC = 1,
    L_ANIMSTATIC = 2,
    L_TRANSPARENT = 3,
    L_CLUTTER = 4,
    L_WEAPON = 5,
    L_PROJECTILE = 6,
    L_SPELL = 7,
    L_BIPED = 8
};
enum BIPED_PART
{
    P_OTHER = 0,
    P_HEAD = 1,
    P_BODY = 2
};
class CFilter
{
public:
    CFilter(COL_LAYER aeLayer, unsigned int auiGroup, BIPED_PART aePart) : uiFilter(static_cast<unsigned int>(aeLayer) | (auiGroup << 16) | (static_cast<unsigned int>(aePart) << 8)) {}
    unsigned short GetGroup() const { return static_cast<unsigned short>(uiFilter >> 16); }

    unsigned int uiFilter;
};

class PlayerCharacter;
class Actor;
class TESObjectREFR;
class CombatController;
class bhkPickData;

// src: PDB 1.10.155 (the handle manager interface, GetSmartPointer; the size, 0x1)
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
    typedef T PointerType;
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}

// src: PDB 1.10.155 (the class template, from its instances over TESObjectREFR and Actor: the constructors, the size, 0x8)
template <class TInterface>
class BSPointerHandleSmartPointer : public NiPointer<typename TInterface::PointerType>
{
public:
    BSPointerHandleSmartPointer() {}
    BSPointerHandleSmartPointer(const BSPointerHandle<typename TInterface::PointerType, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        TInterface::GetSmartPointer(ahHandle, *this);
    }
};


// src: PDB 1.10.155 (TESObjectREFR bases, virtual slots, and members; size 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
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
    virtual MagicTarget* GetMagicTarget();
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
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool abFirstPerson) const;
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
    virtual void unknown560();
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
    virtual bool IsDead(bool abIgnore) const;
    virtual void unknown608();
    virtual void unknown610();
    virtual void unknown618();
    virtual void unknown620();
    virtual void unknown628();

    bool GetInterior() const;
    TESWorldSpace* GetWorldSpace() const;
    float GetDistanceFromPoint(const NiPoint3& arPoint) const;
    float GetDistanceSqFromPoint(const NiPoint3& arPoint) const;
    static TESObjectREFR* FindReferenceFor3D(NiAVObject* ap3D);
    friend class MagicCaster;
private:
    static TESObjectREFR* pPlayerRefr;
public:

    uint64_t unk030, unk038, unk040, unk048, unk050, unk058;
    uint64_t unk060, unk068, unk070, unk078, unk080, unk088;
    uint64_t unk090, unk098, unk0a0, unk0a8, unk0b0;
    TESObjectCELL* pParentCell;  // b8
    OBJ_REFR data;  // c0
    uint64_t unk0f0, unk0f8, unk100, unk108;
};

// src: PDB 1.10.155 (Actor base, virtual slots 198-199, non-virtual members, and members; size 0x490)
class Actor : public TESObjectREFR
{
public:
    virtual void unknown630();
    virtual float GetHeading() const;

    CFilter GetCollisionFilter() const;
    float GetLooking() const;
    bool GetGhost() const;

    uint64_t unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168;
    uint64_t unk170, unk178, unk180, unk188, unk190, unk198;
    uint64_t unk1a0, unk1a8, unk1b0, unk1b8, unk1c0, unk1c8;
    uint64_t unk1d0, unk1d8, unk1e0, unk1e8, unk1f0, unk1f8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230, unk238, unk240, unk248, unk250, unk258;
    uint64_t unk260, unk268, unk270, unk278, unk280, unk288;
    uint64_t unk290, unk298, unk2a0, unk2a8, unk2b0, unk2b8;
    uint64_t unk2c0, unk2c8, unk2d0, unk2d8, unk2e0, unk2e8;
    uint64_t unk2f0, unk2f8, unk300, unk308, unk310, unk318;
    uint64_t pInitialPackage;
    CombatController* pCombatController;  // 328

};

class PlayerCharacter : public Actor
{
};

// src: PDB 1.10.155 (class MagicItem and its bases: virtual slots named where the PDB names them, the size)
class TESBoundObject;
namespace MagicSystem
{
    enum CastingType
    {
        CONSTANT_EFFECT = 0,
        FIRE_AND_FORGET = 1,
        CONCENTRATION = 2
    };
    enum Delivery
    {
        SELF = 0,
        TOUCH = 1,
        AIMED = 2,
        TARGET_ACTOR = 3,
        TARGET_LOCATION = 4,
        DELIVERY_COUNT = 5
    };
    enum CastingSource
    {
        SOURCE_NONE = 0
    };
}
// MagicItem's bases are gaps here: only its own slots matter to this function.
class MagicItem : public TESForm
{
public:
    virtual ~MagicItem();
    virtual void IsBoundAnimObject();
    virtual void GetWaterType();
    virtual void IsAutoCalc();
    virtual void SetAutoCalc();
    virtual void unknown270();
    virtual void UnClone3D();
    virtual void IsMarker();
    virtual void IsOcclusionMarker();
    virtual void unknown290();
    virtual void IncRef();
    virtual void DecRef();
    virtual void LoadGraphics();
    virtual void CreateInstanceData();
    virtual void GetBaseInstanceData();
    virtual void GetAttachedMarkersVisible();
    virtual void SetAttachedMarkersVisible();
    virtual void QSupportsCountPerInstance();
    virtual void SetObjectVoiceType();
    virtual void GetObjectVoiceType();
    virtual void GetSoundForTag();
    virtual void unknown2F0();
    virtual void unknown2F8();
    virtual void GetActivateText();
    virtual void CalculateDoFavor();
    virtual void HandleRemoveItemFromContainer();
    virtual void OnRemove3D();
    virtual void OnCheckModels();
    virtual void OnCopyReference();
    virtual void OnFinishScale();
    virtual void GetSpellType();
    virtual void SetCastingType();
    virtual MagicSystem::CastingType GetCastingType() const;
    virtual void SetDelivery();
    virtual MagicSystem::Delivery GetDelivery() const;
    virtual void IsValidDelivery();
    virtual void GetFixedCastDuration();
    virtual float GetRange() const;
};

// src: PDB 1.10.155 (class MagicCaster: bases, virtual slots, the members at their offsets, the size, 0x48)
class MagicCaster
{
public:
    enum State
    {
        STATE_NONE = 0
    };

    virtual ~MagicCaster();
    virtual void Update();
    virtual void CastSpellImmediate();
    virtual void FindTouchTarget();
    virtual void RequestCastImpl();
    virtual void StartChargeImpl();
    virtual void StartReadyImpl();
    virtual void StartCastImpl();
    virtual void FinishCastImpl();
    virtual void InterruptCastImpl();
    virtual void SpellCast();
    virtual void CheckCast();
    virtual void GetCasterStatsObject();
    virtual Actor* GetCasterAsActor() const;
    virtual TESObjectREFR* GetCasterObjectReference();
    virtual NiNode* GetMagicNode();
    virtual void ClearMagicNode();
    virtual void SetCurrentSpellImpl();
    virtual void SelectSpellImpl();
    virtual void DeselectSpellImpl();
    virtual void SetSkipCheckCast();
    virtual void SetCastingTimerForCharge();
    virtual MagicSystem::CastingSource GetCastingSource() const;
    virtual bool GetIsDualCasting();

protected:
    MagicTarget* FindPickTarget(NiPoint3& atargetLocation, TESObjectCELL** apTargetCell, bhkPickData& arPickData);
public:
    void ExplodeActor(Actor* apTargetActor, NiPoint3 aSourceLoc, EffectItem* apDominantEffect);
    unsigned int GetAimTargetID() const { MagicItem* p = pCurrentSpell; unsigned int s = GetCastingSource(); return s | (p ? p->GetFormID() << 8 : 0); }

    uint64_t unk008, unk010, unk018;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hDesiredTarget;  // 20
    MagicItem* pCurrentSpell;  // 28
    State eState;  // 30
    float fCastingTimer;  // 34
    float fCurrentSpellCost;  // 38
    float fMagnitudeOverride;  // 3c
    float fNextTargetUpdate;  // 40
    float fProjectileTimer;  // 44
};

// src: PDB 1.10.155 (class ViewCasterBase and the view caster singleton: QActivatePickRef)
class ViewCasterBase
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QActivatePickRef() const;
};
class ViewCaster : public ViewCasterBase
{
};
extern ViewCaster* BSTSingletonSDMBase_pinstanceS_ViewCaster;  // the view caster singleton instance (src: PDB 1.10.155)
extern NiPointer<PlayerCharacter> pPlayer;  // src: PC_PDB_2019 0x145aa4388

// src: PDB 1.10.155 (class CombatController, GetAimTarget)
class CombatController
{
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetAimTarget(unsigned int auiAimTargetID) const;
};

// src: PDB 1.10.155 (class BGSObjectInstance: the constructor, the members at their offsets, the size, 0x10)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;  // 00
    ~BGSObjectInstance()
    {
        TBO_InstanceData* pInstanceData = spInstanceData;
        if (pInstanceData && pInstanceData->DecRef() == 0)
            delete pInstanceData;
    }

    TBO_InstanceData* spInstanceData;  // 08: BSTSmartPointer<TBO_InstanceData>
};

// src: PDB 1.10.155 (class BGSEntryPoint: the entry point enumeration and HandleEntryPoint)
class BGSEntryPoint
{
public:
    enum ENTRY_POINT
    {
        MOD_SPELL_RANGE = 0x58
    };

    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apCaster, ...);
};

// src: PDB 1.10.155 (the Havok conversion, HK2NI)
NiPoint3& HK2NI_NiPoint3(NiPoint3& arNiP, const hkVector4f& arhkV);

// src: PDB 1.10.155 (class TESObjectCELL, Pick)
class TESObjectCELL
{
public:
    NiAVObject* Pick(bhkPickData& arPickData);
};

// src: PDB 1.10.155 (class TESWorldSpace, GetCellFromWorldCoord)
class TESWorldSpace
{
public:
    TESObjectCELL* GetCellFromWorldCoord(const NiPoint3& arPoint) const;
};

// src: PDB 1.10.155 (struct hknpCollisionResult and the ray cast result: the hit position at its offset, the size, 0x60)
struct hknpCollisionResult
{
    hkVector4f m_position;  // 00
    uint64_t unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058;
};
struct hknpRayCastQueryResult : public hknpCollisionResult
{
};

class hknpCollisionFilter;
// src: PDB 1.10.155 (struct hknpRayCastQuery: the base and the ray at their offsets, the size, 0x60)
struct hknpRayCastQuery : public hknpCollisionQuery
{
    hkcdRay m_ray;  // 20
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
};

// src: PDB 1.10.155 (class bhkPickData: the query, the result and the filter members at their offsets, the size, 0xe0)
class hknpBSWorld;
class hknpCollisionQueryCollector;
class bhkPickData
{
public:
    enum COLLECTOR_TYPE
    {
        COLLECTOR_NONE = 0
    };

    void SetFilter(CFilter aFilter) { npCastQuery.m_filterData.m_collisionFilterInfo = aFilter.uiFilter; }
    hknpRayCastQuery npCastQuery;  // 00
    hknpRayCastQueryResult npResult;  // 60
    hknpBSWorld* spCastWorld;  // c0: hkRefPtr<const hknpBSWorld>
    uint64_t CustomCollideLayers;  // c8
    hknpCollisionQueryCollector* pnpCollector;  // d0
    COLLECTOR_TYPE eCollectorType;  // d8
    bool IncrementPickTime;  // dc
    bool AllowFailedPicks;  // dd
    bool bPickFailed;  // de
};

// src: PC_PDB_2019 0x140187f70
// @f4-second-body 0x140187f70
inline void NiMatrix3::MakeZRotation(float fAngle)
{
    DirectX::XMMATRIX kRotation = DirectX::XMMatrixRotationZ(-fAngle);
    // Q14: the third row of a Z rotation is the identity row, read by name.
    const DirectX::XMVECTOR kRow2 = DirectX::g_XMIdentityR2;
    _mm_store_ps(m_pEntry[0].m_pt, kRotation.r[0]);
    _mm_store_ps(m_pEntry[1].m_pt, kRotation.r[1]);
    _mm_store_ps(m_pEntry[2].m_pt, kRow2);
}

// src: PC_PDB_2019 0x1403db720
// @f4-second-body 0x1403db720
inline void NiMatrix3::MakeXRotation(float fAngle)
{
    DirectX::XMMATRIX kRotation = DirectX::XMMatrixRotationX(-fAngle);
    _mm_store_ps(m_pEntry[0].m_pt, DirectX::g_XMIdentityR0);
    _mm_store_ps(m_pEntry[1].m_pt, kRotation.r[1]);
    _mm_store_ps(m_pEntry[2].m_pt, kRotation.r[2]);
}

// Q14: hkcdRay direction and signed reciprocal, including signed saturation for zero lanes, written out in one body.
static inline void SetRayOriginDirection(hkcdRay& ray, const hkVector4f& start, const hkVector4f& source, const hkSimdFloat32& maxFraction)
{
    hkVector4f direction;
    direction.setXYZ_W(source, maxFraction);
    direction.zeroIfTrue(direction.equalZero());
    hkVector4f inv;
    const __m128 equalsZero = direction.equalZero().m_mask;
    const __m128 rb = _mm_rcp_ps(direction.m_quad);
    const __m128 rbr = _mm_mul_ps(direction.m_quad, rb);
    const __m128 d = _mm_sub_ps(*(const __m128*)hkMath::hkSse_floatTwo, rbr);
    const __m128 reciprocal = _mm_mul_ps(rb, d);
    const __m128i sign = _mm_slli_epi32(_mm_srli_epi32(_mm_castps_si128(direction.m_quad), 31), 31);
    const __m128 huge = _mm_xor_ps(_mm_set_ps1(3.40282e+38f), _mm_castsi128_ps(sign));
    inv.m_quad = _mm_or_ps(_mm_and_ps(equalsZero, huge), _mm_andnot_ps(equalsZero, reciprocal));
    inv.setInt24W(direction.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
    ray.m_direction = direction;
    ray.m_invDirection = inv;
    ray.m_origin = start;
}

// Q14: the point conversions are inline helpers with an output parameter.
static inline void NiPoint3ToHkVector(const NiPoint3& arPoint, hkVector4f& arOut)
{
    arOut.m_quad.m128_f32[0] = arPoint.x;
    arOut.m_quad.m128_f32[1] = arPoint.y;
    arOut.m_quad.m128_f32[2] = arPoint.z;
    arOut.m_quad.m128_f32[3] = 0.0f;
}

static inline void ScaleToHkVector(const NiPoint3& arPoint, hkVector4f& arOut)
{
    arOut.m_quad.m128_f32[0] = arPoint.x * fBS2HkScaleSC_MagicCaster;
    arOut.m_quad.m128_f32[1] = arPoint.y * fBS2HkScaleSC_MagicCaster;
    arOut.m_quad.m128_f32[2] = arPoint.z * fBS2HkScaleSC_MagicCaster;
    arOut.m_quad.m128_f32[3] = 0.0f;
}

// Q14: a view of the composed rotation with named elements, laid out like the three padded rows of NiMatrix3.
__declspec(align(16)) struct RotationElements
{
    float m00, m01, m02, m03;
    float m10, m11, m12, m13;
    float m20, m21, m22, m23;
};

// Q14: the two rotations are composed here row by row; each result row sums the left matrix's rows scaled by the
// entries of the right matrix's row.
static inline void ComposeRotations(const NiMatrix3& arLeft, const NiMatrix3& arRight, RotationElements& arOut)
{
    using namespace DirectX;
    const __m128 kRow0 = _mm_load_ps(arLeft.m_pEntry[0].m_pt);
    const __m128 kRow1 = _mm_load_ps(arLeft.m_pEntry[1].m_pt);
    const __m128 kRow2 = _mm_load_ps(arLeft.m_pEntry[2].m_pt);
    const __m128 kIn0 = _mm_load_ps(arRight.m_pEntry[0].m_pt);
    const __m128 kIn1 = _mm_load_ps(arRight.m_pEntry[1].m_pt);
    const __m128 kIn2 = _mm_load_ps(arRight.m_pEntry[2].m_pt);
    _mm_store_ps(&arOut.m00, XMVectorAdd(XMVectorAdd(XMVectorMultiply(XMVectorSplatX(kIn0), kRow0),
        XMVectorMultiply(XMVectorSplatY(kIn0), kRow1)), XMVectorMultiply(XMVectorSplatZ(kIn0), kRow2)));
    _mm_store_ps(&arOut.m10, XMVectorAdd(XMVectorAdd(XMVectorMultiply(XMVectorSplatX(kIn1), kRow0),
        XMVectorMultiply(XMVectorSplatY(kIn1), kRow1)), XMVectorMultiply(XMVectorSplatZ(kIn1), kRow2)));
    _mm_store_ps(&arOut.m20, XMVectorAdd(XMVectorAdd(XMVectorMultiply(XMVectorSplatX(kIn2), kRow0),
        XMVectorMultiply(XMVectorSplatY(kIn2), kRow1)), XMVectorMultiply(XMVectorSplatZ(kIn2), kRow2)));
}

// src: PC_PDB_2019 0x140c67d60
MagicTarget* MagicCaster::FindPickTarget(NiPoint3& atargetLocation, TESObjectCELL** apTargetCell, bhkPickData& arPickData)
{
    MagicTarget* ptarget = 0;
    MagicItem* pspell = pCurrentSpell;
    Actor* pcaster = GetCasterAsActor();
    if (pcaster)
    {
        if (pcaster == TESObjectREFR::pPlayerRefr && GetMagicNode())
        {
            Actor* pactor = 0;
            if (pspell && pspell->GetDelivery() == MagicSystem::TARGET_ACTOR)
            {
                BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sppickRef(BSTSingletonSDMBase_pinstanceS_ViewCaster->QActivatePickRef());
                if (sppickRef) pactor = sppickRef->cFormType == ACHR_ID ? static_cast<Actor*>(static_cast<TESObjectREFR*>(sppickRef)) : 0;
            }
            if (pactor)
            {
                atargetLocation = pactor->data.Location;
                *apTargetCell = pactor->pParentCell;
                ptarget = pactor->GetMagicTarget();
            }
            else
            {
                arPickData.SetFilter(CFilter(L_SPELL, pPlayer->GetCollisionFilter().GetGroup(), P_OTHER));
                NiPoint3 startPos = GetMagicNode()->m_kWorld.m_Translate + NiTransform_PlayerAdjust;
                float flength = pspell ? pspell->GetRange() : 0.0f;
                BGSObjectInstance spellInstance(pspell, 0);
                BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::MOD_SPELL_RANGE, pcaster, &spellInstance, &flength);
                if (!(flength > 0.0f))
                    flength = 5000.0f;
                else
                    flength *= fMagicUnitsPerFoot.Float();
                NiPoint3 dir(0.0f, flength, 0.0f);
                NiMatrix3 playerRot;
                playerRot.MakeZRotation(pPlayer->GetHeading());
                NiMatrix3 rotMod;
                rotMod.MakeXRotation(pPlayer->GetLooking());

                // Q14: the direction is rotated by reading the composed elements as columns, one dot product per component.
                RotationElements krot;
                ComposeRotations(playerRot, rotMod, krot);
                dir = NiPoint3(NiPoint3(krot.m00, krot.m10, krot.m20) * dir,
                               NiPoint3(krot.m01, krot.m11, krot.m21) * dir,
                               NiPoint3(krot.m02, krot.m12, krot.m22) * dir);
                float fpickLength = dir.UnitizeGetLength() * fBS2HkScaleSC_MagicCaster;
                hkVector4f kdirection;
                NiPoint3ToHkVector(dir, kdirection);
                hkSimdFloat32 klength;
                klength.m_real = _mm_set_ps1(fpickLength);
                hkVector4f kstart;
                ScaleToHkVector(startPos, kstart);
                SetRayOriginDirection(arPickData.npCastQuery.m_ray, kstart, kdirection, klength);
                TESObjectCELL* pcell = pPlayer->pParentCell;
                NiAVObject* ppicked = pcell->Pick(arPickData);
                if (ppicked)
                {
                    TESObjectREFR* pref = TESObjectREFR::FindReferenceFor3D(ppicked);
                    if (pref)
                    {
                        NiPointer<TESObjectREFR> sppickRef(pref);
                        Actor* ptargetActor = pref->cFormType == ACHR_ID ? static_cast<Actor*>(pref) : 0;
                        if (ptargetActor)
                        {
                            atargetLocation = pref->data.Location;
                            ptarget = ptargetActor->GetMagicTarget();
                            *apTargetCell = ptargetActor->pParentCell;
                        }
                        else
                        {
                            HK2NI_NiPoint3(atargetLocation, arPickData.npResult.m_position);
                            *apTargetCell = pref->pParentCell;
                        }
                    }
                    else
                    {
                        HK2NI_NiPoint3(atargetLocation, arPickData.npResult.m_position);
                        if (pPlayer->GetInterior())
                        {
                            *apTargetCell = pPlayer->pParentCell;
                        }
                        else
                        {
                            TESWorldSpace* pworld = pPlayer->GetWorldSpace();
                            *apTargetCell = pworld ? pworld->GetCellFromWorldCoord(atargetLocation) : pPlayer->pParentCell;
                        }
                    }
                }
                else
                {
                    // Q14: clear the result explicitly on a missed ray.
                    ptarget = 0;
                }
            }
        }
        else if (pcaster->pCombatController)
        {
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > sptarget(pcaster->pCombatController->GetAimTarget(GetAimTargetID()));
            if (sptarget)
            {
                Actor* ptargetActor = sptarget;
                atargetLocation = ptargetActor->data.Location;
                *apTargetCell = ptargetActor->pParentCell;
                ptarget = ptargetActor->GetMagicTarget();
            }
            else
            {
                // Q14: clear the result explicitly on a failed handle lookup.
                ptarget = 0;
            }
        }
    }
    return ptarget;
}
