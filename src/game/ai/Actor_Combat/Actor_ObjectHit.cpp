// src: PC_PDB_2019 0x140e060a0 (function name, parameter and local names)
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "NiAVObject.h"
#include "NiPoint3.h"
#include "NiPoint4.h"
#include <xmmintrin.h>
#include <DirectXMath.h>

#include "NiPoint3A.h"
#include "shared/HandleManager.h"
#include "shared/BGSEquipIndex.h"
#include "types/BGSAttackData.h"
#include "types/BGSLocation.h"
#include "AIProcess.h"
#include "types/TBO_InstanceData.h"

// Q14: the game moves these point locals and temporaries with aligned 16-byte moves; the kit NiPoint3A declares no alignment
struct __declspec(align(16)) AlignedPoint3A : public NiPoint3A
{
    AlignedPoint3A() {}
    AlignedPoint3A(const NiPoint3& pt) : NiPoint3A(pt) {}
    AlignedPoint3A(const __m128& kV) : NiPoint3A(kV) {}
    using NiPoint3A::operator=;
};

#include "NiMatrix3.h"

// Q14: the header's out-of-line z rotation, given its body here so that it is inlined: the steps of the engine's kept copy
inline void NiMatrix3::MakeZRotation(float fAngle)
{
    DirectX::XMMATRIX kRot = DirectX::XMMatrixRotationZ(-fAngle);
    _mm_store_ps(m_pEntry[0].m_pt, kRot.r[0]);
    _mm_store_ps(m_pEntry[1].m_pt, kRot.r[1]);
    _mm_store_ps(m_pEntry[2].m_pt, DirectX::g_XMIdentityR2);
}

// src: PC_PDB_2019 0x14013e380 (NiMatrix3::operator*, parameter name); Q14: the header declares it out of line, given its body here so that it is inlined
// Q14: one row of a matrix in SIMD
struct SimdRow
{
    SimdRow(__m128 v) : data(v) {}
    operator __m128() const { return data; }
    SimdRow operator+(SimdRow v) const { return _mm_add_ps(data, v.data); }
    SimdRow operator*(SimdRow v) const { return _mm_mul_ps(data, v.data); }
    template <int lane> SimdRow splat() const { return _mm_shuffle_ps(data, data, _MM_SHUFFLE(lane, lane, lane, lane)); }

    __m128 data;
};
inline NiMatrix3 NiMatrix3::operator*(const NiMatrix3& mat) const
{
    NiMatrix3 kResult;
    SimdRow xAxis(_mm_load_ps(m_pEntry[0].m_pt));
    SimdRow yAxis(_mm_load_ps(m_pEntry[1].m_pt));
    SimdRow zAxis(_mm_load_ps(m_pEntry[2].m_pt));
    SimdRow first(_mm_load_ps(mat.m_pEntry[0].m_pt));
    SimdRow second(_mm_load_ps(mat.m_pEntry[1].m_pt));
    // Q14: the first row's x product is named, so that it is computed before its y product as in the kept copy
    SimdRow firstX = first.splat<0>() * xAxis;
    _mm_store_ps(kResult.m_pEntry[0].m_pt, (first.splat<1>() * yAxis + firstX) + first.splat<2>() * zAxis);
    _mm_store_ps(kResult.m_pEntry[1].m_pt, (second.splat<1>() * yAxis + second.splat<0>() * xAxis) + second.splat<2>() * zAxis);
    SimdRow third(_mm_load_ps(mat.m_pEntry[2].m_pt));
    _mm_store_ps(kResult.m_pEntry[2].m_pt, (third.splat<1>() * yAxis + third.splat<0>() * xAxis) + third.splat<2>() * zAxis);
    return kResult;
}

#include "NiRefObject.h"
#include "NiPointer.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSIntrusiveRefCounted.h"
#include "BSPointerHandle.h"
#include "BSFixedString.h"
#include "Setting.h"
#include <intrin.h>
#include <math.h>

class Actor;
class TESObjectCELL;
class TESRace;
class BGSTextureSet;
class BGSImpactDataSet;
class bhkWorld;
class hknpShape;

namespace BGSBodyPartDefs { enum LIMB_ENUM { LIMB_NONE = -1, LIMB_WEAPON = 19 }; }
enum PLAYER_ACTION { PLAYER_ACTION_DESTROY_OBJECT = 9 };



template<class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspSmartPointerOut);
};

// Q14: stand-in for the engine's handle smart pointer: a NiPointer filled by the handle look-up.
template <class Manager> class BSPointerHandleSmartPointer;
template <> class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle) : NiPointer<TESObjectREFR>()
    {
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arHandle, *this);
    }
};

template<class T0, template<class> class T1> class BSTSmartPointer;
template<class T0> struct BSTSmartPointerIntrusiveRefCount;


template<> struct BSTSmartPointerIntrusiveRefCount<TBO_InstanceData>
{
    static void Release(TBO_InstanceData* apObject)
    {
        if (apObject && apObject->DecRef() == 0)
            delete apObject;
    }
};

// Q14: stand-in for the engine's intrusive smart pointer, one specialisation per pointee type.
template<class T> class BSTSmartPointerStandIn
{
public:
    BSTSmartPointerStandIn() : pPtr(0) {}
    ~BSTSmartPointerStandIn() { BSTSmartPointerIntrusiveRefCount<T>::Release(pPtr); }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;   // 0x0
};

template<> class BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> : public BSTSmartPointerStandIn<TBO_InstanceData>
{
};

// src: PC_PDB_2019 (BGSObjectInstance: the form and its instance data; the out-of-line constructors and assignment)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    BGSObjectInstance(const BGSObjectInstance& arInstance);
    BGSObjectInstance& operator=(const BGSObjectInstance& arInstance);

    // Q14: two instances are the same when their form and instance data are
    bool operator==(const BGSObjectInstance& arInstance) const { return pObject == arInstance.pObject && spInstanceData == arInstance.spInstanceData; }
    bool operator!=(const BGSObjectInstance& arInstance) const { return pObject != arInstance.pObject || spInstanceData != arInstance.spInstanceData; }

    TESForm* pObject;   // 0x0
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;   // 0x8
};

template<class T> class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance(apObject, apInstanceData) {}
    BGSObjectInstanceT(const BGSObjectInstance& arInstance) : BGSObjectInstance(arInstance) {}
    T* operator->() const { return static_cast<T*>(pObject); }
};

// src: PC_PDB_2019 (TESObjectWEAP::InstanceData: the impact data set and the weapon type at their offsets)
class TESObjectWEAP : public TESForm
{
public:
    // Q14: the weapon types, by the order the type byte stores them
    enum WEAPON_TYPE { kHandToHand = 0, kOneHandSword, kOneHandDagger, kOneHandAxe, kOneHandMace, kTwoHandSword, kTwoHandAxe, kBow, kStaff, kGun, kGrenade, kMine };

public:
    class InstanceData : public TBO_InstanceData
    {
    public:
        uint64_t unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048, unk050;
        BGSImpactDataSet* pImpactDataSet;   // 0x58
        uint64_t unk060, unk068, unk070, unk078, unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8,
            unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8, unk100, unk108, unk110, unk118, unk120,
            unk128;
        uint32_t unk130;
        uint8_t unk134, unk135, unk136;
        signed char cType;   // 0x137

        // Q14: the type byte as the weapon type
        WEAPON_TYPE GetType() const { return static_cast<WEAPON_TYPE>(cType); }
    };

    // Q14: the impact data set of a weapon instance: the instance's own, or the form's
    static BGSImpactDataSet* GetImpactDataSet(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon)
    {
        return arWeapon.spInstanceData ? static_cast<InstanceData*>(arWeapon.spInstanceData.pPtr)->pImpactDataSet : arWeapon->weaponData.pImpactDataSet;
    }

    uint64_t unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078, unk080,
        unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8, unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0,
        unk0f8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160,
        unk168, unk170, unk178, unk180, unk188, unk190;
    InstanceData weaponData;   // 0x198
};

extern TESObjectWEAP* pDefaultUnarmedWeapon;   // the default unarmed weapon

// src: PC_PDB_2019 (TESRace: the unarmed weapon at its offset)
class TESRace : public TESForm
{
public:
    uint64_t unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078, unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8, unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8, unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0, unk1f8, unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278, unk280, unk288, unk290, unk298, unk2a0, unk2a8, unk2b0, unk2b8, unk2c0, unk2c8, unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8, unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378, unk380, unk388, unk390, unk398, unk3a0, unk3a8, unk3b0, unk3b8, unk3c0, unk3c8, unk3d0, unk3d8, unk3e0, unk3e8, unk3f0, unk3f8, unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438, unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478, unk480, unk488, unk490, unk498, unk4a0, unk4a8, unk4b0, unk4b8, unk4c0, unk4c8, unk4d0, unk4d8, unk4e0, unk4e8, unk4f0, unk4f8, unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538, unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578, unk580, unk588, unk590, unk598, unk5a0, unk5a8, unk5b0, unk5b8, unk5c0, unk5c8, unk5d0, unk5d8, unk5e0, unk5e8, unk5f0;
    TESObjectWEAP* pUnarmedWeapon;   // 0x5f8

    // Q14: the race's unarmed weapon, or the default one
    TESObjectWEAP* GetUnarmedWeapon() const { return pUnarmedWeapon ? pUnarmedWeapon : pDefaultUnarmedWeapon; }
};


// src: PDB 1.10.155 (TESObjectREFR: bases, the virtual slots, members at their offsets)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void UnnamedSlot74();
    virtual void UnnamedSlot75();
    virtual void UnnamedSlot76();
    virtual void UnnamedSlot77();
    virtual void UnnamedSlot78();
    virtual void UnnamedSlot79();
    virtual void UnnamedSlot80();
    virtual void UnnamedSlot81();
    virtual void UnnamedSlot82();
    virtual void UnnamedSlot83();
    virtual void UnnamedSlot84();
    virtual void UnnamedSlot85();
    virtual void UnnamedSlot86();
    virtual void UnnamedSlot87();
    virtual void UnnamedSlot88();
    virtual void UnnamedSlot89();
    virtual void UnnamedSlot90();
    virtual void UnnamedSlot91();
    virtual void UnnamedSlot92();
    virtual void UnnamedSlot93();
    virtual void UnnamedSlot94();
    virtual void UnnamedSlot95();
    virtual void UnnamedSlot96();
    virtual void UnnamedSlot97();
    virtual void UnnamedSlot98();
    virtual void UnnamedSlot99();
    virtual void UnnamedSlot100();
    virtual void SetActorCause(void* apCause);   // slot 101 (+0x328)
    virtual void* GetActorCause() const;   // slot 102 (+0x330)
    virtual void UnnamedSlot103();
    virtual void UnnamedSlot104();
    virtual void UnnamedSlot105();
    virtual void UnnamedSlot106();
    virtual void UnnamedSlot107();
    virtual void UnnamedSlot108();
    virtual void UnnamedSlot109();
    virtual void UnnamedSlot110();
    virtual void UnnamedSlot111();
    virtual void UnnamedSlot112();
    virtual void UnnamedSlot113();
    virtual void UnnamedSlot114();
    virtual void UnnamedSlot115();
    virtual void UnnamedSlot116();
    virtual void UnnamedSlot117();
    virtual void UnnamedSlot118();
    virtual void UnnamedSlot119();
    virtual void UnnamedSlot120();
    virtual void UnnamedSlot121();
    virtual void UnnamedSlot122();
    virtual void UnnamedSlot123();
    virtual void UnnamedSlot124();
    virtual void UnnamedSlot125();
    virtual void UnnamedSlot126();
    virtual void UnnamedSlot127();
    virtual void UnnamedSlot128();
    virtual void UnnamedSlot129();
    virtual void UnnamedSlot130();
    virtual void UnnamedSlot131();
    virtual void UnnamedSlot132();
    virtual void UnnamedSlot133();
    virtual void UnnamedSlot134();
    virtual void UnnamedSlot135();
    virtual void UnnamedSlot136();
    virtual void UnnamedSlot137();
    virtual void UnnamedSlot138();
    virtual NiAVObject* Get3D(bool abFirstPerson) const;   // slot 139 (+0x458)
    virtual void UnnamedSlot140();
    virtual void UnnamedSlot141();
    virtual void UnnamedSlot142();
    virtual void UnnamedSlot143();
    virtual void UnnamedSlot144();
    virtual TESRace* GetVisualsRace() const;   // slot 145 (+0x488)
    virtual void UnnamedSlot146();
    virtual void UnnamedSlot147();
    virtual void UnnamedSlot148();
    virtual void UnnamedSlot149();
    virtual void UnnamedSlot150();
    virtual void UnnamedSlot151();
    virtual void UnnamedSlot152();
    virtual void UnnamedSlot153();
    virtual void UnnamedSlot154();
    virtual void UnnamedSlot155();
    virtual void UnnamedSlot156();
    virtual void UnnamedSlot157();
    virtual void UnnamedSlot158();
    virtual void UnnamedSlot159();
    virtual void UnnamedSlot160();
    virtual void UnnamedSlot161();
    virtual void UnnamedSlot162();
    virtual void UnnamedSlot163();
    virtual void UnnamedSlot164();
    virtual void UnnamedSlot165();
    virtual void UnnamedSlot166();
    virtual void UnnamedSlot167();
    virtual void UnnamedSlot168();
    virtual void UnnamedSlot169();
    virtual void UnnamedSlot170();
    virtual void UnnamedSlot171();
    virtual void UnnamedSlot172();
    virtual void UnnamedSlot173();
    virtual void UnnamedSlot174();
    virtual void UnnamedSlot175();
    virtual void UnnamedSlot176();
    virtual void UnnamedSlot177();
    virtual void UnnamedSlot178();
    virtual void UnnamedSlot179();
    virtual void UnnamedSlot180();
    virtual void UnnamedSlot181();
    virtual void UnnamedSlot182();
    virtual void UnnamedSlot183();
    virtual void UnnamedSlot184();
    virtual void UnnamedSlot185();
    virtual void UnnamedSlot186();
    virtual void UnnamedSlot187();
    virtual void UnnamedSlot188();
    virtual void UnnamedSlot189();
    virtual void UnnamedSlot190();
    virtual void UnnamedSlot191();
    virtual bool IsDead(bool abNotEssential) const;   // slot 192 (+0x600)
    virtual void UnnamedSlot193();
    virtual void UnnamedSlot194();
    virtual void UnnamedSlot195();
    virtual void UnnamedSlot196();
    virtual void UnnamedSlot197();
    static TESObjectREFR* FindReferenceFor3D(NiAVObject* apObject);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
    void DamageObject(float afDamage, bool abSkipAnimation);

    // Q14: the player's reference
    static TESObjectREFR* GetPlayerRefr() { return pPlayerRefr; }

    uint64_t unk030, unk038, unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078, unk080, unk088, unk090,
        unk098, unk0a0, unk0a8, unk0b0;
    TESObjectCELL* pParentCell;    // 0xb8

private:
    static TESObjectREFR* pPlayerRefr;
};

// Q14: one bit of a flag word, by its number
inline bool TestBit(unsigned int auiFlags, unsigned int auiBit)
{
    return ((auiFlags >> auiBit) & 1) != 0;
}

// src: PC_PDB_2019 (CFilter: one collision filter word)
class CFilter
{
public:
    CFilter() : uiFilter(0) {}
    // Q14: the filter's system group, its high half
    unsigned short GetSystemGroup() const { return static_cast<unsigned short>(uiFilter >> 16); }

    unsigned int uiFilter;
};

// src: Havok 2014.1.0 SDK, hknpBodyId
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
    hknpBodyId() {}
    explicit hknpBodyId(int value) : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>(value) {}
    hknpBodyId(const hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>& handle) : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>(handle) {}
};

// src: Havok 2014.1.0 SDK, hknpMotionId
struct hknpMotionIdBaseDiscriminant;
struct hknpMotionId : public hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant>
{
    hknpMotionId() {}
    explicit hknpMotionId(int value) : hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant>(value) {}
    hknpMotionId(const hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant>& handle) : hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant>(handle) {}
};

class bhkNPCollisionObject;

// src: Havok 2014.1.0 SDK, hknpBody (the flags, the filter, the shape and the motion at their offsets)
class hknpBody
{
public:
    hkTransform m_transform;            // 0x00
    hkUint32 m_flags;                   // 0x40
    hkUint32 m_collisionFilterInfo;     // 0x44
    const hknpShape* m_shape;           // 0x48
    hkUint64 m_aabbMin;                 // 0x50
    hkUint64 m_aabbMax;                 // 0x58
    hknpBodyId m_id;                    // 0x60
    hkUint32 m_nextAttachedBodyId;      // 0x64
    hknpMotionId m_motionId;            // 0x68
    hkUint32 unknown06c;
    hkUint64 unknown070, unknown078, unknown080, unknown088;
};

// src: Havok 2014.1.0 SDK, hknpMotion (the inverse inertia at its offset)
struct hknpMotion
{
    hkUint64 unknown000, unknown008, unknown010, unknown018;
    hkHalf m_inverseInertia[4];         // 0x20
    hkUint64 unknown028, unknown030, unknown038, unknown040, unknown048, unknown050, unknown058, unknown060,
        unknown068, unknown070, unknown078;

    // Q14: hknpMotion's inverse mass and mass, forced inline like the header's own accessors
    __forceinline hkSimdFloat32 getInverseMass() const
    {
        hkVector4f kInverseInertia;
        kInverseInertia.load<4>(m_inverseInertia);
        return kInverseInertia.getComponent<3>();
    }
    __forceinline hkSimdFloat32 getMass() const
    {
        hkSimdFloat32 kMass;
        kMass.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(getInverseMass());
        return kMass;
    }
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

// Q14: the read access of a world, held for a scope through a reference to the thread check
class hknpReadAccessScope
{
public:
    hknpReadAccessScope(hknpThreadSafetyCheck& arCheck) : m_check(arCheck) { m_check.acquireReadAccess(); }
    ~hknpReadAccessScope() { m_check.releaseReadAccess(); }

    hknpThreadSafetyCheck& m_check;
};

// src: PC_PDB_2019 (hknpBodyManager, hknpMotionManager: their arrays only); Q14: the look-ups go through the managers, forced inline
class hknpBodyManager
{
public:
    __forceinline const hknpBody& getBody(hknpBodyId aId) const { return m_bodies[aId.value()]; }

    hkArray<hknpBody> m_bodies;
};
class hknpMotionManager
{
public:
    __forceinline const hknpMotion& getMotion(hknpMotionId aId) const { return m_motions[aId.value()]; }

    hkArray<hknpMotion> m_motions;
};

// src: Havok 2014.1.0 SDK, hknpWorld (the bodies, the motions and the thread check at their offsets)
class hknpBSWorld : public hkReferencedObject
{
public:
    // Q14: hknpWorld::getBody with the read access check around it, forced inline as hknpWorld.h declares it (HK_FORCE_INLINE)
    __forceinline const hknpBody& getBody(hknpBodyId aId)
    {
        hknpReadAccessScope kScope(m_threadSafetyCheck);
        return m_bodyManager.getBody(aId);
    }

    // Q14: hknpWorld::getMotion with the read access check around it, forced inline as hknpWorld.h declares it (HK_FORCE_INLINE)
    __forceinline const hknpMotion& getMotion(hknpMotionId aId)
    {
        hknpReadAccessScope kScope(m_threadSafetyCheck);
        return m_motionManager.getMotion(aId);
    }

    void applyBodyImpulseAt(hknpBodyId aBodyId, const hkVector4f& arImpulse, const hkVector4f& arPosition);

    hkUint64 unknown010, unknown018;
    hknpBodyManager m_bodyManager;    // 0x20
    hkUint64 unknown030, unknown038, unknown040, unknown048, unknown050, unknown058, unknown060, unknown068,
        unknown070, unknown078, unknown080, unknown088, unknown090, unknown098, unknown0a0, unknown0a8, unknown0b0,
        unknown0b8, unknown0c0, unknown0c8, unknown0d0, unknown0d8;
    hknpMotionManager m_motionManager;    // 0xe0
    hkUint64 unknown0f0, unknown0f8, unknown100, unknown108, unknown110, unknown118, unknown120, unknown128,
        unknown130, unknown138, unknown140, unknown148, unknown150, unknown158, unknown160, unknown168, unknown170,
        unknown178, unknown180, unknown188, unknown190, unknown198, unknown1a0, unknown1a8, unknown1b0, unknown1b8,
        unknown1c0, unknown1c8, unknown1d0, unknown1d8, unknown1e0, unknown1e8, unknown1f0, unknown1f8, unknown200,
        unknown208, unknown210, unknown218, unknown220, unknown228, unknown230, unknown238, unknown240, unknown248,
        unknown250, unknown258, unknown260, unknown268, unknown270, unknown278, unknown280, unknown288, unknown290,
        unknown298, unknown2a0, unknown2a8, unknown2b0, unknown2b8, unknown2c0, unknown2c8, unknown2d0, unknown2d8,
        unknown2e0, unknown2e8, unknown2f0, unknown2f8, unknown300, unknown308, unknown310, unknown318, unknown320,
        unknown328, unknown330, unknown338, unknown340, unknown348, unknown350, unknown358, unknown360, unknown368,
        unknown370, unknown378, unknown380, unknown388, unknown390, unknown398, unknown3a0, unknown3a8, unknown3b0,
        unknown3b8, unknown3c0, unknown3c8, unknown3d0, unknown3d8, unknown3e0, unknown3e8, unknown3f0, unknown3f8,
        unknown400, unknown408, unknown410, unknown418, unknown420, unknown428, unknown430, unknown438, unknown440,
        unknown448, unknown450, unknown458, unknown460, unknown468, unknown470, unknown478, unknown480, unknown488,
        unknown490, unknown498, unknown4a0, unknown4a8, unknown4b0, unknown4b8, unknown4c0, unknown4c8, unknown4d0,
        unknown4d8, unknown4e0, unknown4e8, unknown4f0, unknown4f8, unknown500, unknown508, unknown510, unknown518,
        unknown520, unknown528, unknown530, unknown538, unknown540, unknown548, unknown550, unknown558, unknown560,
        unknown568, unknown570, unknown578, unknown580, unknown588, unknown590, unknown598, unknown5a0, unknown5a8,
        unknown5b0, unknown5b8, unknown5c0, unknown5c8, unknown5d0, unknown5d8, unknown5e0, unknown5e8, unknown5f0,
        unknown5f8, unknown600, unknown608, unknown610, unknown618, unknown620, unknown628, unknown630, unknown638,
        unknown640, unknown648, unknown650, unknown658, unknown660, unknown668, unknown670, unknown678, unknown680,
        unknown688;
    hknpThreadSafetyCheck m_threadSafetyCheck;   // 0x690
};

void hknpBSWorld_markForWrite(hknpBSWorld* apWorld);   // marks the world for writing
void hknpBSWorld_unmarkForWrite(hknpBSWorld* apWorld);   // hknpBSWorld::unmarkForWrite
void hknpBSWorld_unmarkForRead(hknpBSWorld* apWorld);   // hknpBSWorld::unmarkForRead
void hknpBSWorld_markForRead(hknpBSWorld* apWorld);   // marks the world for reading

// src: PC_PDB_2019 (bhkWorld: the Havok world at its offset)
class bhkWorld
{
public:
    hkUint64 unknown000, unknown008, unknown010, unknown018, unknown020, unknown028, unknown030, unknown038,
        unknown040, unknown048, unknown050, unknown058;
    hknpBSWorld* pWorld;   // 0x60
};

// The thread's flag that the world is already locked for it.
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// Q14: the scoped world lock of the engine
class bhkWorldLock
{
public:
    enum LockType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    bhkWorldLock(bhkWorld* apWorld, LockType aeType) : eType(aeType)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            pWorld = apWorld->pWorld;
            if (pWorld)
            {
                if (eType == kRead)
                    hknpBSWorld_markForRead(pWorld);
                else
                    hknpBSWorld_markForWrite(pWorld);
            }
        }
        else
        {
            pWorld = 0;
            eType = kNone;
        }
    }

    ~bhkWorldLock()
    {
        if (pWorld)
        {
            if (eType == kRead)
                hknpBSWorld_unmarkForRead(pWorld);
            else
                hknpBSWorld_unmarkForWrite(pWorld);
        }
    }

    hknpBSWorld* pWorld;
    LockType eType;
};

// src: PC_PDB_2019 (bhkNPCollisionObject: the scene object at its offset)
class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* Getbhk(const hknpBody& arBody);
    static bhkNPCollisionObject* GetbhkNPCollisionObject(NiAVObject* apObject);
    CFilter GetCollisionFilterInfo() const;
    bool IsBodyStatic() const;

    uint64_t unk000, unk008;
    NiAVObject* pSceneObject;   // 0x10
};

// src: Havok 2014.1.0 SDK, hknpCollisionResult
struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hkUint16 m_shapeMaterialId;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
        hkPadSpu<hkUint64> m_shapeUserData;
    };

    hknpCollisionResult() { clear(); }

    void clear()
    {
        m_queryType = 0;
        m_position.setZero();
        m_normal.setZero();
        m_hitResult = 0;
        m_fraction = 3.40282e+38f;
        m_queryBodyInfo.m_bodyId = hknpBodyId(hknpBodyId::InvalidValue);
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_queryBodyInfo.m_shapeMaterialId = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_bodyId = hknpBodyId(hknpBodyId::InvalidValue);
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_shapeMaterialId = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
    }

    hkVector4 m_position;
    hkVector4 m_normal;
    hkPadSpu<hkReal> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hkUint32 m_queryType;
    hkPadSpu<hkUint32> m_hitResult;
};

// src: Havok 2014.1.0 SDK, hknpCollisionQueryCollector.h
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    hknpCollisionQueryCollector() : m_hints(0) {}
    virtual ~hknpCollisionQueryCollector() {}
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

// src: Havok 2014.1.0 SDK, hknpClosestHitCollector.h
class hknpClosestHitCollector : public hknpCollisionQueryCollector
{
public:
    hknpClosestHitCollector() { reset(); }
    virtual ~hknpClosestHitCollector() {}

    virtual void reset()
    {
        m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
        m_hit.clear();
        m_hasHit = false;
    }
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const { return m_hasHit; }
    virtual int getNumHits() const { return m_hasHit ? 1 : 0; }
    virtual const hknpCollisionResult* getHits() const { return &m_hit; }

    hknpCollisionResult m_hit;   // 0x20
    hkBool m_hasHit;             // 0x80
};

namespace
{
    // src: PC_PDB_2019 (the unit's own closest-hit collector that ignores the pose bound of actors in furniture)
    class hknpBSIgnorePoseBoundForActorsInFurnitureCollector : public hknpClosestHitCollector
    {
    public:
        hknpBSIgnorePoseBoundForActorsInFurnitureCollector(const hknpBSWorld* apWorld) : pWorld(apWorld) {}

        virtual void addHit(const hknpCollisionResult& hit);

        const hknpBSWorld* pWorld;   // 0x90
    };
}

// src: PC_PDB_2019 (hknpUniqueBodyIdHitCollector: the out-of-line constructor and destructor, the hits at their offset)
class hknpUniqueBodyIdHitCollector : public hknpCollisionQueryCollector
{
public:
    hknpUniqueBodyIdHitCollector();
    virtual ~hknpUniqueBodyIdHitCollector();
    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;

    // Q14: the hits as a plain hkArray
    const hkArray<hknpCollisionResult>& getHitsArray() const { return m_hits; }

    hkInplaceArray<hknpCollisionResult, 10> m_hits;   // 0x20
    hkUint64 m_bodyFilter;   // 0x3f0
};

namespace HitCaster
{
    enum Size
    {
        SIZE_SMALL = 0
    };
    bool CastShape(bhkWorld* apWorld, const NiPoint3A& arOrigin, const NiPoint3A& arDirection, float afLength, unsigned int auiFilter, Size aeSize, hknpCollisionQueryCollector& arCollector);
}

namespace bhkUtilFunctions
{
    unsigned int GetMaterialForShape(const hknpShape* apShape, unsigned int auiShapeKey);
}

namespace BSRandom
{
    float Float(float fMin, float fMax);
    float FloatTwoPi();
}

namespace DecalCaster
{
    enum CUSTOM_PICK
    {
        CUSTOM_PICK_DEFAULT = 0
    };
    unsigned __int64 GenerateDecalLayerCollisions(CUSTOM_PICK ePick, bool bGenerate);
    void GetPenetrations(bhkWorld* apWorld, const NiPoint3A& arPoint, float afRadius, hknpCollisionQueryCollector& arCollector, unsigned __int64 auiLayers);
}

class BSUtilities
{
public:
    static void GetRotationZToVectorTranspose(const NiPoint3A& av3Dir, NiMatrix3& arMat);
};

namespace ActorUtils
{
    NiAVObject* GetBodyPart3D(const Actor& arActor, const BGSBodyPartDefs::LIMB_ENUM& arLimb, bool abFirstPerson, bool abAllowRoot);
}

namespace TESObjectREFR_Events
{
    void SendHit(const NiPointer<TESObjectREFR>& arspTarget, const NiPointer<TESObjectREFR>& arspCause, unsigned int auiSourceID, unsigned int auiProjectileID, const BSFixedString& arMaterial);
}

class TESWeightForm
{
public:
    static float GetFormWeight(const TESForm* apForm, const TBO_InstanceData* apInstanceData);
};

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
    void AddDecal(class DECAL_CREATION_DATA& arDecalData, bool abForceAdd);
};

class TES
{
public:
    TESObjectCELL* GetCellForPoint(NiPoint3 kPoint);
};

extern TES* tes;

// the engine's colour: red, green and blue
class NiColor
{
public:
    NiColor(float afR, float afG, float afB) : r(afR), g(afG), b(afB) {}

    float r;
    float g;
    float b;
};

// src: PC_PDB_2019 (DECAL_CREATION_DATA: members at their offsets, the out-of-line constructor)
class DECAL_CREATION_DATA
{
public:
    DECAL_CREATION_DATA();

    NiMatrix3 kProjection;                  // 0x00
    NiPoint3A pOrigin;                      // 0x30
    NiPoint3A pDirection;                   // 0x40
    NiPoint3A pSurfaceNormal;               // 0x50
    unsigned int hObjRefr;                  // 0x60
    NiPointer<NiAVObject> spAVObj;          // 0x68
    NiAVObject* pClone;                     // 0x70
    BGSTextureSet* pTexSet;                 // 0x78
    BGSTextureSet* pTexSet2;                // 0x80
    int iIndex;                             // 0x88
    float fDecalWidth;                      // 0x8c
    float fDecalHeight;                     // 0x90
    float fDecalDepth;                      // 0x94
    TESObjectCELL* pParentCell;             // 0x98
    float fParallaxOcclusionScale;          // 0xa0
    NiAVObject* pSkinnedDecalNode;          // 0xa8
    float fSpecular;                        // 0xb0
    float fDecalEpsilon;                    // 0xb4
    float fPlacementRadius;                 // 0xb8
    NiColor kVertexColor;                   // 0xbc
    int iBodyParts;                         // 0xc8
    unsigned char cSubTex;                  // 0xcc
    bool bPermanent;                        // 0xcd
    bool bParallaxOcclusionShadows;         // 0xce
    bool bAlphaTesting;                     // 0xcf
    bool bAlphaBlending;                    // 0xd0
    bool bMultiplicativeBlending;           // 0xd1
    unsigned char ucParallaxOcclusionMaxPasses;   // 0xd2
    bool bModelSpace;                       // 0xd3
    bool bForceFade;                        // 0xd4
    bool bTwoSided;                         // 0xd5
    bool bPreprocessed;                     // 0xd6
    bool bManualSaveLoad;                   // 0xd7
    unsigned int uiSceneGraphIndex;         // 0xd8
    float fDecalLifetime;                   // 0xdc
    bool bDynamic;                          // 0xe0
};

class BGSDecalManager
{
public:
    static bool IsValidDecalImpact(TESObjectREFR* apReference);
};

// src: PC_PDB_2019 (DecalData: the sizes, the parallax values, the flags and the colour)
struct DecalData
{
    float fDecalMinWidth;                 // 0x00
    float fDecalMaxWidth;                 // 0x04
    float fDecalMinHeight;                // 0x08
    float fDecalMaxHeight;                // 0x0c
    float fDepth;                         // 0x10
    float fShininess;                     // 0x14
    float fParallaxScale;                 // 0x18
    unsigned char cParallaxPasses;        // 0x1c
    unsigned char cFlags;                 // 0x1d
    unsigned char unknown01E;
    unsigned char unknown01F;
    unsigned char ucColorR;               // 0x20
    unsigned char ucColorG;               // 0x21
    unsigned char ucColorB;               // 0x22
};

// src: PC_PDB_2019 (TESModel: the model name accessor)
class TESModel : public BaseFormComponent
{
public:
    virtual const char* GetModel();   // slot 7 (+0x38)

    uint64_t unk008, unk010, unk018, unk020, unk028;
};

// src: PC_PDB_2019 (BGSImpactData: the model, the duration, the texture sets and DData at their offsets)
class BGSImpactData : public TESForm
{
public:
    TESModel Model;                       // 0x20
    float fEffectDuration;                // 0x50
    int eOrient;                 // 0x54
    float fAngleThreshold;                // 0x58
    float fPlacementRadius;               // 0x5c
    hkUint64 unknown060;
    BGSTextureSet* pDecalTextureSet;      // 0x68
    BGSTextureSet* pDecalTextureSet2;     // 0x70
    hkUint64 unknown078, unknown080, unknown088, unknown090;
    DecalData DData;                      // 0x98
};

class BGSImpactDataSet
{
public:
    BGSImpactData* GetImpactData(const class BGSMaterialType* apMaterial);
};

// src: PC_PDB_2019 (BGSMaterialType: the material name at its offset)
class BGSMaterialType : public TESForm
{
public:
    static BGSMaterialType* GetMaterialFromID(unsigned int auiID);

    uint64_t unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058;
    BSFixedString kMaterialName;   // 0x60
};

// src: PC_PDB_2019 (BGSBlockBashData: the impact data set at its offset)
class BGSBlockBashData
{
public:
    static const BGSBlockBashData* GetBlockBashDataForForm(TESForm* apForm, const TBO_InstanceData* apInstanceData);

    uint64_t unk000;
    BGSImpactDataSet* pImpactDataSet;   // 0x8
};

class BSTempEffectParticle
{
public:
    static BSTempEffectParticle* Spawn(TESObjectCELL* apCell, float afLifetime, const char* apModelName, const NiPoint3& arRotation, const NiPoint3& arPosition, float afScale, unsigned int auiFlags, NiAVObject* apTarget);
};

namespace NVFlex
{
    void SpawnDebrisFromImpact(TESObjectCELL* apCell, const char* apTypeName, float afScale, float afSize, const char* apModelName, const BSFixedString& arMaterial, const NiPoint3& arPosition, const NiPoint3& arNormal);
}

class BGSImpactManager
{
public:
    // src: PC_PDB_2019 (ImpactSoundData: members at their offsets)
    struct ImpactSoundData
    {
        BGSImpactData* pImpactData;     // 0x00
        const NiPoint3A* pLocation;     // 0x08
        NiAVObject* pObject;            // 0x10
        void* pSound1;                  // 0x18
        void* pSound2;                  // 0x20
        bool bPlaySound1;               // 0x28
        bool bPlaySound2;               // 0x29
        bool bSwapSounds;               // 0x2a
        void* pUnk30;                   // 0x30
    };
    struct ImpactSoundDebugData
    {
    };

    bool PlayImpactDataSounds(ImpactSoundData& arData, const ImpactSoundDebugData& arDebugData);
};

extern BGSImpactManager* BSTSingletonSDMBase_pinstanceS_BGSImpactManager;

// src: PC_PDB_2019 (DamageImpactData: the hit's location, normal and velocity)
struct DamageImpactData
{
    NiPoint3A kLocation;          // 0x00
    NiPoint3A kNormal;            // 0x10
    NiPoint3A kVelocity;          // 0x20
    NiPointer<NiAVObject> spColObj;   // 0x30
    uint64_t unk038;
};

// src: PC_PDB_2019 (HitData: members at their offsets; the out-of-line constructor, destructor and set-up)
class SpellItem;
class VATSCommand;
class TESAmmo;
class HitData
{
public:
    HitData();
    ~HitData();
    void InitializeHitData(Actor* apAggressor, Actor* apTarget, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex, bool abSendEvents);
    void ApplyTypedDamageToDestructibleRef(TESObjectREFR* apTarget, float afMult);

    DamageImpactData ImpactData;  // 0x00
    unsigned int hAggressor;      // 0x40
    unsigned int hTarget;         // 0x44
    unsigned int hSourceRef;      // 0x48
    uint32_t unk04c;
    BGSAttackData* spAttackData;           // 0x50
    BGSObjectInstanceT<TESObjectWEAP> Weapon;   // 0x58
    SpellItem* pCriticalEffect;        // 0x68
    SpellItem* pHitEffect;             // 0x70
    VATSCommand* spVATSCommand;          // 0x78
    const TESAmmo* pAmmo;            // 0x80
    void* pDamageTypesA;          // 0x88
    float fHealthDamage;          // 0x90
    float fTotalDamage;           // 0x94
    float fPhysicalDamage;        // 0x98
    float fTargetedLimbDamage;    // 0x9c
    float fPercentBlocked;        // 0xa0
    float fResistedPhysicalDamage;  // 0xa4
    float fResistedTypedDamage;   // 0xa8
    int eStagger;                 // 0xac
    float fSneakAttackBonus;      // 0xb0
    float fBonusHealthDamageMult; // 0xb4
    float fPushBack;              // 0xb8
    float fReflectedDamage;       // 0xbc
    float fCriticalDamageMult;    // 0xc0
    unsigned int uiFlags;         // 0xc4
    BGSEquipIndex EquipIndex;     // 0xc8
    unsigned int uiMaterial;      // 0xcc
    int eDamageLimb;              // 0xd0
    uint32_t unk0d4;
    uint64_t unk0d8;
};



// src: PDB 1.10.155 (Actor: the virtual slots after the reference's; the members this function calls)
class Actor : public TESObjectREFR
{
public:
    virtual void UnnamedSlot198();
    virtual void UnnamedSlot199();
    virtual void UnnamedSlot200();
    virtual void UnnamedSlot201();
    virtual void UnnamedSlot202();
    virtual void UnnamedSlot203();
    virtual void UnnamedSlot204();
    virtual void UnnamedSlot205();
    virtual void UnnamedSlot206();
    virtual void UnnamedSlot207();
    virtual void UnnamedSlot208();
    virtual void UnnamedSlot209();
    virtual void UnnamedSlot210();
    virtual void UnnamedSlot211();
    virtual void UnnamedSlot212();
    virtual void UnnamedSlot213();
    virtual void UnnamedSlot214();
    virtual void UnnamedSlot215();
    virtual void UnnamedSlot216();
    virtual void UnnamedSlot217();
    virtual void UnnamedSlot218();
    virtual void UnnamedSlot219();
    virtual void UnnamedSlot220();
    virtual void UnnamedSlot221();
    virtual void UnnamedSlot222();
    virtual void UnnamedSlot223();
    virtual void UnnamedSlot224();
    virtual void UnnamedSlot225();
    virtual void UnnamedSlot226();
    virtual void UnnamedSlot227();
    virtual void UnnamedSlot228();
    virtual void UnnamedSlot229();
    virtual void UnnamedSlot230();
    virtual void GetEyeVector(NiPoint3& arOrigin, NiPoint3& arDirection, bool abIncludeCameraOffset) const;   // slot 231 (+0x738)
    template<class T, int FORMTYPE> BGSObjectInstanceT<T> GetCurrentItem(BGSEquipIndex aEquipIndex) const;
    BGSObjectInstance GetEquippedItem(BGSEquipIndex aEquipIndex) const;
    float GetAttackReach(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon) const;
    bool IsOnMount() const;
    CFilter GetCollisionFilter() const;
    unsigned int CalcRestrictions(float afValue);
    const NiPoint3 GetWeaponPosition(BGSEquipIndex aEquipIndex);

    uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8, unk100, unk108, unk110, unk118,
        unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178,
        unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8, unk1c0, unk1c8, unk1d0, unk1d8,
        unk1e0, unk1e8, unk1f0, unk1f8, unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238,
        unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278, unk280, unk288, unk290, unk298,
        unk2a0, unk2a8, unk2b0, unk2b8, unk2c0, unk2c8;
    // src: PC_PDB_2019 (Actor's own members up to the process)
    unsigned int m_uFlags;         // 0x2d0
    float fUpdateTargetTimer;      // 0x2d4
    NiPoint3 EditorLocCoord;       // 0x2d8
    NiPoint3 EditorLocRot;         // 0x2e4
    TESForm* pEditorLocForm;       // 0x2f0
    BGSLocation* pEditorLocation;  // 0x2f8
    AIProcess* pCurrentProcess;    // 0x300

protected:
    Actor* ObjectHit(BGSEquipIndex aEquipIndex);
};

// src: PC_PDB_2019 0x140dffc20 (Actor::GetWeaponMovement, same unit)
// @f4-second-body 0x140dffc20
bool Actor_GetWeaponMovement(Actor* self, BGSEquipIndex aEquipIndex, NiPoint3& arDirection)
{
    arDirection = NiPoint3::ZERO;
    if (self->Get3D(false) && self->pCurrentProcess)
    {
        const NiPoint3& rLastPos = self->pCurrentProcess->GetWeaponLastPos(aEquipIndex);
        arDirection = self->GetWeaponPosition(aEquipIndex) - rLastPos;
        arDirection.Unitize();
        return true;
    }
    return false;
}

// Q14: the reference as an actor when its form type says so
inline Actor* AsActor(TESObjectREFR* apRef)
{
    return apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : 0;
}

float Actor_GetForwardLength(const Actor* apActor);   // the actor's forward length

class PlayerCharacter : public Actor
{
public:
    void AddPlayerAction(PLAYER_ACTION aeAction, TESObjectREFR* apTarget);
};

extern NiPointer<PlayerCharacter> pPlayer;

extern SettingT<GameSettingCollection> iActivatePickLength;   // the default melee reach
extern SettingT<GameSettingCollection> fObjectHitWeaponReach;   // the melee reach of other weapon types
extern SettingT<GameSettingCollection> fObjectHitH2HReach;   // the melee reach of hand to hand
extern SettingT<GameSettingCollection> fObjectHitTwoHandReach;   // the melee reach of the two weapon types 5 and 6
extern SettingT<GameSettingCollection> fWeaponClutterKnockMult;   // the impulse of a swing
extern SettingT<GameSettingCollection> fWeaponClutterKnockMaxWeaponMass;   // the largest weapon mass of an impulse
extern SettingT<GameSettingCollection> fWeaponClutterKnockMinClutterMass;   // the body mass that takes the full impulse
extern SettingT<GameSettingCollection> fWeaponClutterKnockBipedScale;   // the impulse factor of the two layers
extern SettingT<INISettingCollection> bDisableAllGore;    // no particles on actors
extern float appTimer_fDelta;
extern unsigned __int64 customDecalLayerCollision_Actor_Combat;   // ObjectHit's static customDecalLayerCollision
extern unsigned int S37_Actor_Combat;       // its guard
extern const __m128 vHk2BSScaleSC_Actor_Combat;   // vHk2BSScaleSC
extern const __m128 vBS2HkScaleSC_Actor_Combat;   // vBS2HkScaleSC
extern const DirectX::XMVECTORI32 DirectX_g_XMInfinity;   // the infinity of every lane

// Q14: the unit vector of a point, zero when its length is zero or infinite
inline AlignedPoint3A GetUnitized(const AlignedPoint3A& arPoint)
{
    __m128 vValue = arPoint;
    __m128 vLengthSq = _mm_mul_ps(vValue, vValue);
    __m128 vTemp = _mm_shuffle_ps(vLengthSq, vLengthSq, _MM_SHUFFLE(2, 1, 2, 1));
    vLengthSq = _mm_add_ss(vLengthSq, vTemp);
    vTemp = _mm_shuffle_ps(vTemp, vTemp, _MM_SHUFFLE(1, 1, 1, 1));
    vLengthSq = _mm_add_ss(vLengthSq, vTemp);
    vLengthSq = _mm_shuffle_ps(vLengthSq, vLengthSq, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 vLength = _mm_sqrt_ps(vLengthSq);
    __m128 vZeroMask = _mm_cmpneq_ps(_mm_setzero_ps(), vLength);
    __m128 vInfMask = _mm_cmpneq_ps(DirectX_g_XMInfinity, vLength);
    vValue = _mm_div_ps(vValue, vLength);
    vValue = _mm_and_ps(vValue, vZeroMask);
    vValue = _mm_and_ps(vValue, vInfMask);
    return AlignedPoint3A(vValue);
}

// Q14: the negated point in SIMD, as a new point
inline AlignedPoint3A Negate(const AlignedPoint3A& arPoint)
{
    AlignedPoint3A kResult;
    _mm_store_ps(&kResult.x, _mm_sub_ps(_mm_setzero_ps(), arPoint));
    return kResult;
}

// Q14: a point scaled by a factor in SIMD, as a new point
inline AlignedPoint3A Scale(const AlignedPoint3A& arPoint, float afScale)
{
    AlignedPoint3A kResult;
    kResult = _mm_mul_ps(_mm_load_ps(&arPoint.x), _mm_set_ps1(afScale));
    return kResult;
}

// Q14: a game vector in Havok units, its w cleared
inline void ToHavok(const AlignedPoint3A& arPoint, hkVector4f& arOut)
{
    arOut.m_quad = _mm_and_ps(_mm_mul_ps(arPoint, vBS2HkScaleSC_Actor_Combat), DirectX::g_XMMask3);
}

// Actor::ObjectHit  src: PC_PDB_2019 0x140e060a0
// Sweeps the melee reach from the actor's eyes. An actor hit in reach is returned to the caller; anything else that
// was hit gets the swing's impulse, the hit event, decals, the impact effect and sound, and damage if destructible.
Actor* Actor::ObjectHit(BGSEquipIndex aEquipIndex)
{
    bool bArmed = false;
    Actor* pHitActor = 0;
    bhkWorld* pWorld = pParentCell ? pParentCell->GetHavokWorld() : 0;
    {
      HitData hitData;
      {
          // Q14: the current weapon is a named local in its own scope, released right after the hit data is set up
          // Q14: the PDB does not list currentWeapon; the name is ours. An unnamed temporary does not match.
          BGSObjectInstanceT<TESObjectWEAP> currentWeapon = GetCurrentItem<TESObjectWEAP, 43>(aEquipIndex);
          hitData.InitializeHitData(this, 0, currentWeapon, aEquipIndex, true);
      }
      BGSObjectInstance item(hitData.Weapon);
      if (!item.pObject)
      {
          if (TestBit(hitData.uiFlags, 15))
              item = GetEquippedItem(aEquipIndex);
          if (!item.pObject)
              item = BGSObjectInstanceT<TESObjectWEAP>(GetVisualsRace()->GetUnarmedWeapon(), 0);
      }
      item.pObject->IsBoundObject();

      float fReach = static_cast<float>(iActivatePickLength.uValue.i);
      if (hitData.Weapon.pObject)
      {
          switch (hitData.Weapon->weaponData.GetType())
          {
          case 0:
              fReach = fObjectHitH2HReach.uValue.f;
              break;
          case 5:
          case 6:
              fReach = fObjectHitTwoHandReach.uValue.f;
              break;
          default:
              fReach = fObjectHitWeaponReach.uValue.f;
              break;
          }
      }
      float fAttackReach = GetAttackReach(hitData.Weapon) + Actor_GetForwardLength(this);
      if (fReach <= fAttackReach)
          fReach = fAttackReach;

      if (pWorld)
      {
          AlignedPoint3A eyeDir;
          AlignedPoint3A eyeOrigin;
          GetEyeVector(eyeOrigin, eyeDir, false);

          unsigned int uiFilter = 0;
          if (IsOnMount() && this == GetPlayerRefr())
          {
              NiAVObject* pWeapon3D = ActorUtils::GetBodyPart3D(*this, BGSBodyPartDefs::LIMB_WEAPON, false, false);
              if (pWeapon3D)
              {
                  bhkNPCollisionObject* pCollisionObject = bhkNPCollisionObject::GetbhkNPCollisionObject(pWeapon3D);
                  if (pCollisionObject)
                      uiFilter = pCollisionObject->GetCollisionFilterInfo().GetSystemGroup();
              }
          }
          if (!uiFilter)
              uiFilter = GetCollisionFilter().GetSystemGroup();

          hknpBSIgnorePoseBoundForActorsInFurnitureCollector hitCollector(pWorld->pWorld);
          if (HitCaster::CastShape(pWorld, eyeOrigin, eyeDir, fReach, uiFilter, HitCaster::SIZE_SMALL, hitCollector))
          {
              const hknpBody& body = pWorld->pWorld->getBody(hitCollector.m_hit.m_hitBodyInfo.m_bodyId);
              bhkNPCollisionObject* pCollisionObject = bhkNPCollisionObject::Getbhk(body);
              NiAVObject* pHit3D = pCollisionObject ? pCollisionObject->pSceneObject : 0;
              NiPointer<TESObjectREFR> spTarget;
              if (pHit3D)
                  spTarget = TESObjectREFR::FindReferenceFor3D(pHit3D);
              pHitActor = spTarget ? AsActor(spTarget) : 0;
              if (pHitActor)
              {
                  if (!pHitActor->IsDead(false))
                  {
                      // Q14: the contact point is assigned after construction, so it is kept in memory
                      AlignedPoint3A contactPoint;
                      contactPoint = _mm_mul_ps(hitCollector.m_hit.m_position.m_quad, vHk2BSScaleSC_Actor_Combat);
                      NiPoint3 kDelta = static_cast<const NiPoint3&>(eyeOrigin) - contactPoint;
                      if (!(kDelta.Dot(kDelta) < fAttackReach * fAttackReach))
                          pHitActor = 0;
                  }
              }
              else
              {
                  float fDamage = hitData.fHealthDamage;
                  unsigned int uiRestrictions = CalcRestrictions(appTimer_fDelta);
                  if (!TestBit(body.m_flags, 4))
                  {
                      bArmed = true;
                      AlignedPoint3A direction(NiPoint3::ZERO);
                      Actor_GetWeaponMovement(this, aEquipIndex, direction);
                      AlignedPoint3A contactPoint(_mm_mul_ps(hitCollector.m_hit.m_position.m_quad, vHk2BSScaleSC_Actor_Combat));
                      float fWeight = 0.0f;
                      if (BGSObjectInstanceT<TESObjectWEAP>(GetVisualsRace()->GetUnarmedWeapon(), 0) != item)
                          fWeight = TESWeightForm::GetFormWeight(item.pObject, item.spInstanceData);
                      else
                          bArmed = false;
                      float fMass = fWeight + 3.0f;
                      unsigned int uiMaterial = bhkUtilFunctions::GetMaterialForShape(body.m_shape, hitCollector.m_hit.m_hitBodyInfo.m_shapeKey);
                      if (fMass >= fWeaponClutterKnockMaxWeaponMass.uValue.f)
                          fMass = fWeaponClutterKnockMaxWeaponMass.uValue.f;
                      AlignedPoint3A forceNI = Scale(Scale(direction, fWeaponClutterKnockMult.uValue.f), fMass);

                      float fBodyMass = pWorld->pWorld->getMotion(body.m_motionId).getMass().getReal();
                      if (fBodyMass < fWeaponClutterKnockMinClutterMass.uValue.f)
                          forceNI = Scale(forceNI, fBodyMass / fWeaponClutterKnockMinClutterMass.uValue.f);
                      unsigned int uiLayer = body.m_collisionFilterInfo & 0x7f;
                      if (uiLayer == 8 || uiLayer - 0x20 <= 1)
                          forceNI = Scale(forceNI, fWeaponClutterKnockBipedScale.uValue.f);

                      hkVector4f forceHK;
                      ToHavok(forceNI, forceHK);
                      {
                          bhkWorldLock lock(pWorld, bhkWorldLock::kWrite);
                          pWorld->pWorld->applyBodyImpulseAt(hitCollector.m_hit.m_hitBodyInfo.m_bodyId, forceHK, hitCollector.m_hit.m_position);
                      }

                      if (spTarget)
                      {
                          unsigned int uiItemID = item.pObject ? item.pObject->iFormID : 0;
                          BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > htarget(spTarget->GetHandle());
                          BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > hrefrCause(GetHandle());
                          TESObjectREFR_Events::SendHit(htarget, hrefrCause, uiItemID, 0, BSFixedString::QEmptyString());
                      }

                      BGSMaterialType* pMaterial = BGSMaterialType::GetMaterialFromID(uiMaterial);
                      // Q14: the PDB does not list weapon; the local and its name are ours.
                      BGSObjectInstanceT<TESObjectWEAP> weapon = item.pObject->cFormType == 0x2b ? BGSObjectInstanceT<TESObjectWEAP>(static_cast<TESObjectWEAP*>(item.pObject), item.spInstanceData) : BGSObjectInstanceT<TESObjectWEAP>(0, 0);
                      BGSImpactDataSet* pImpactDataSet = 0;
                      if (TestBit(hitData.uiFlags, 15) || (weapon.pObject && (weapon->weaponData.cType == 7 || weapon->weaponData.cType == 9)))
                      {
                          const BGSBlockBashData* pBlockBashData = BGSBlockBashData::GetBlockBashDataForForm(item.pObject, item.spInstanceData);
                          // Q14: the PDB does not list unarmed; the name is ours. An unnamed temporary does not match.
                          BGSObjectInstanceT<TESObjectWEAP> unarmed(GetVisualsRace()->GetUnarmedWeapon(), 0);
                          pImpactDataSet = pBlockBashData ? pBlockBashData->pImpactDataSet : TESObjectWEAP::GetImpactDataSet(unarmed);
                      }
                      else if (weapon.pObject)
                          pImpactDataSet = TESObjectWEAP::GetImpactDataSet(weapon);
                      BGSImpactData* pImpactData = pImpactDataSet ? pImpactDataSet->GetImpactData(pMaterial) : 0;
                      BGSTextureSet* pTexSet = pImpactData ? pImpactData->pDecalTextureSet : 0;

                      float fDecalSize = 0.0f;
                      AlignedPoint3A contactNormal;
                      if (pTexSet)
                      {
                          contactNormal = GetUnitized(AlignedPoint3A(hitCollector.m_hit.m_normal.m_quad));
                          fDecalSize = BSRandom::Float(pImpactData->DData.fDecalMinWidth, pImpactData->DData.fDecalMaxWidth);
                          hknpUniqueBodyIdHitCollector collector;
                          // Q14: the function's static customDecalLayerCollision, with its guard written out on the game's addresses
                          unsigned __int64 ullDecalLayers;
                          if (!(S37_Actor_Combat & 1))
                          {
                              S37_Actor_Combat |= 1;
                              ullDecalLayers = DecalCaster::GenerateDecalLayerCollisions(DecalCaster::CUSTOM_PICK_DEFAULT, true);
                              customDecalLayerCollision_Actor_Combat = ullDecalLayers;
                          }
                          else
                              ullDecalLayers = customDecalLayerCollision_Actor_Combat;
                          DecalCaster::GetPenetrations(pWorld, contactPoint, fDecalSize, collector, ullDecalLayers);
                          int iNumHits = collector.getHitsArray().getSize();
                          NiMatrix3 rot;
                          BSUtilities::GetRotationZToVectorTranspose(Negate(contactNormal), rot);
                          NiMatrix3 kzrot;
                          kzrot.MakeZRotation(BSRandom::FloatTwoPi());
                          rot = kzrot * rot;
                          unsigned int uiSubTex = static_cast<unsigned int>(floorf(BSRandom::Float(0.0f, 4.0f)));
                          for (int i = 0; i < iNumHits; ++i)
                          {
                              hknpBSWorld* pDecalWorld = pWorld->pWorld;
                              const hknpCollisionResult& rHit = collector.getHitsArray()[i];
                              const hknpBody& rDecalBody = pDecalWorld->getBody(rHit.m_hitBodyInfo.m_bodyId);
                              if (bhkUtilFunctions::GetMaterialForShape(rDecalBody.m_shape, rHit.m_hitBodyInfo.m_shapeKey) != uiMaterial)
                                  continue;
                              bhkNPCollisionObject* pDecalObject = bhkNPCollisionObject::Getbhk(rDecalBody);
                              NiAVObject* pDecal3D = pDecalObject ? pDecalObject->pSceneObject : 0;
                              // Q14: the filter word is held by reference and its high half (the system group) read as a halfword
                              const unsigned int& rFilterInfo = rDecalBody.m_collisionFilterInfo;
                              bool bDynamic = pDecalObject && !pDecalObject->IsBodyStatic();
                              unsigned short usGroup = reinterpret_cast<const unsigned short*>(&rFilterInfo)[1];
                              bool bAlwaysDecal = usGroup == 1 || usGroup == 7;
                              NiPointer<TESObjectREFR> spDecalRef = TESObjectREFR::FindReferenceFor3D(pDecal3D);
                              if (!bAlwaysDecal && !(spDecalRef && BGSDecalManager::IsValidDecalImpact(spDecalRef)))
 continue;

                              {
                                  TESObjectCELL* pCell = tes->GetCellForPoint(contactPoint);
                                  DECAL_CREATION_DATA data;
                                  data.pOrigin = contactPoint;
                                  data.fDecalWidth = fDecalSize;
                                  data.fDecalHeight = fDecalSize;
                                  data.pDirection = Negate(contactNormal);
                                  data.fDecalDepth = pImpactData->DData.fDepth;
                                  data.spAVObj = bDynamic ? pDecal3D : 0;
                                  data.pTexSet = pTexSet;
                                  data.pTexSet2 = pImpactData->pDecalTextureSet2;
                                  data.kProjection = rot;
                                  data.fParallaxOcclusionScale = pImpactData->DData.fParallaxScale;
                                  data.fDecalEpsilon = pImpactData->fAngleThreshold;
                                  data.cSubTex = (pImpactData->DData.cFlags & 8) ? 0xff : static_cast<unsigned char>(uiSubTex);
                                  data.fSpecular = pImpactData->DData.fShininess;
                                  data.bDynamic = bDynamic;
                                  data.bAlphaBlending = (pImpactData->DData.cFlags >> 1) & 1;
                                  data.bAlphaTesting = (pImpactData->DData.cFlags >> 2) & 1;
                                  data.bMultiplicativeBlending = (pImpactData->DData.cFlags >> 4) & 1;
                                  data.bParallaxOcclusionShadows = pImpactData->DData.cFlags & 1;
                                  data.ucParallaxOcclusionMaxPasses = pImpactData->DData.cParallaxPasses;
                                  data.kVertexColor = NiColor(pImpactData->DData.ucColorR * (1.0f / 255.0f), pImpactData->DData.ucColorG * (1.0f / 255.0f),
                                      pImpactData->DData.ucColorB * (1.0f / 255.0f));
                                  pCell->AddDecal(data, false);
                              }
                          }
                      }

                      if (!(uiRestrictions & 0xe))
                      {
                          bool bSpawn = bArmed;
                          if (bSpawn && spTarget && AsActor(spTarget))
                              bSpawn = !bDisableAllGore.uValue.b;
                          if (bSpawn && pImpactData && pImpactData->Model.GetModel() && *pImpactData->Model.GetModel())
                          {
                              NiPoint3 orientation = static_cast<const NiPoint3&>(direction) - Scale(eyeDir, (direction.x * eyeDir.x + direction.y * eyeDir.y + direction.z * eyeDir.z));
                              orientation.Unitize();
                              TESObjectCELL* pCell = pParentCell;
                              float fDur = pImpactData->fEffectDuration;
                              BSTempEffectParticle::Spawn(pCell, fDur, pImpactData->Model.GetModel(), orientation, contactPoint, 1.0f, 7, 0);
                              const BSFixedString& rMaterialName = pMaterial ? pMaterial->kMaterialName : BSFixedString::QEmptyString();
                              float fScale = fDecalSize != 0.0f ? 6.0f : 2.0f;
                              NiPoint3 spawnNorm = contactNormal;
                              TESForm* pObj = item.pObject;
                              TESObjectCELL* pDebrisCell = pParentCell;
                              const char* pModel = pImpactData->Model.GetModel();
                              NVFlex::SpawnDebrisFromImpact(pDebrisCell, pObj->GetObjectTypeName(), fScale, fDecalSize, pModel, rMaterialName, contactPoint, spawnNorm);
                          }
                      }
                      if (pImpactData && !(uiRestrictions & 9))
                      {
                          BGSImpactManager::ImpactSoundData soundData;
                          soundData.pImpactData = pImpactData;
                          soundData.pLocation = &contactPoint;
                          soundData.pObject = 0;
                          soundData.pSound1 = 0;
                          soundData.pSound2 = 0;
                          soundData.bPlaySound1 = true;
                          soundData.bPlaySound2 = true;
                          soundData.bSwapSounds = false;
                          soundData.pUnk30 = 0;
                          BGSImpactManager::ImpactSoundDebugData debugData;
                          BSTSingletonSDMBase_pinstanceS_BGSImpactManager->PlayImpactDataSounds(soundData, debugData);
                      }

                      if (spTarget)
                      {
                          if (body.m_flags & 5)
                              spTarget->SetActorCause(GetActorCause());
                          hitData.ApplyTypedDamageToDestructibleRef(spTarget, 1.0f);
                          spTarget->DamageObject(fDamage, false);
                          if (TestBit(spTarget->iFormFlags, 23) && this == pPlayer)
                              pPlayer->AddPlayerAction(PLAYER_ACTION_DESTROY_OBJECT, spTarget);
                      }
                  }
              }
          }
      }
    }
    return pHitActor;
}
