// Functions of game/ai/combat/GrenadeProjectile in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "NiTransform.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "NiMatrix3.h"
#include "NiPoint3.h"
#include "TESObjectREFR.h"
#include <new>
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include "Setting.h"
#include <intrin.h>
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "shared/CFilter.h"
#include "types/MagicCaster.h"
#include "types/ProjectileLaunchData.h"
#include "types/DECAL_CREATION_DATA.h"
#include "types/ActorCause.h"
#include "types/BGSDecalGroup.h"
#include "types/BSAnimationGraphEvent.h"

// @f4 0x140fb8880  game/ai/combat/GrenadeProjectile.cpp:86
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_GrenadeProjectile_ctor_ProjectileLaunchData {
// The function-local static of this function, written out as the compiler generates it
// (guard bit and construction), because only placeholder storage binds here.

#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class BGSProjectile;


// The projectile form's data block, at 0xc0 in BGSProjectile.
// src: PDB 1.10.155 (struct, the layout up to the explosion proximity)
class TESObjectLIGH;
struct BGSProjectileData
{
    uint32_t flags;                // 0x00
    float gravity;                 // 0x04
    float speed;                   // 0x08
    float range;                   // 0x0c
    TESObjectLIGH* light;                   // 0x10
    TESObjectLIGH* muzzleFlashLight;        // 0x18
    float explosionProximity;      // 0x20
};

// src: PDB 1.10.155 (class, the nested flag enumeration, the flag test, the data member; flat otherwise)
class BGSProjectile
{
public:
    virtual ~BGSProjectile();

    enum BGSProjectileFlags
    {
        HITSCAN = 1,
        EXPLOSION = 2,
        EXPLOSION_ALT_TRIGGER = 4,
        MUZZLE_FlASH = 8,
        BOUNCE_ON_IMPACT = 0x10,
        CAN_TURN_OFF = 0x20,
        CAN_PICKUP = 0x40,
        SUPERSONIC = 0x80,
        PINS_LIMBS = 0x100,
        PASS_SM_TRANSPARENT = 0x200,
        DISABLE_COMBAT_AIM_CORRECTION = 0x400,
        PENETRATES_GEOMETRY = 0x800,
        CONTINUOUS_UPDATE = 0x1000,
        SEEKS_TARGET = 0x2000,
        FIRST_MOTION_BIT = 0x10,
        MOTION_MISSILE = 0x10000,
        MOTION_GRENADE = 0x20000,
        MOTION_BEAM = 0x40000,
        MOTION_FLAMETHROWER = 0x80000,
        MOTION_CONE = 0x100000,
        MOTION_BARRIER = 0x200000,
        MOTION_ARROW = 0x400000,
        MOTIONTYPES = 0x7f0000,
    };

    bool IsFlagSet(BGSProjectileFlags aeFlag) const { return (Data.flags & aeFlag) != 0; }

    unsigned char unknown008[0xb8];
    BGSProjectileData Data;        // 0xc0
};


// src: PDB 1.10.155 (class, the base, the constructor, the destructor and the caster and projectile-base accessors; flat otherwise)
class Projectile : public TESObjectREFR
{
public:
    Projectile(const ProjectileLaunchData& arLaunchData);
    virtual ~Projectile();
    static void operator delete(void* ptr) { MemoryManager::Instance().Deallocate(ptr, true); }
    MagicCaster* DetermineMagicCaster() const;
    BGSProjectile* GetProjectileBase() const;

    unsigned char unknown110[0x160];
};

void TESObjectREFR_SetAngleOnReference(TESObjectREFR* apSelf, const NiPoint3& arAngle);   // TESObjectREFR::SetAngleOnReference

extern float SQRT_2_OVER_2;   // SQRT_2_OVER_2
extern unsigned int S2_GrenadeProjectile;   // guard for SQRT_2_OVER_2


// The decal group a grenade projectile owns: two flags and two arrays.
// src: PDB 1.10.155 (class, members with their element types, the two-flag constructor)
class BGSDecalGroup
{
public:
    BGSDecalGroup(bool abPermanent, bool abManualSaveLoad) : bPermanentGroup(abPermanent), bManualSaveLoad(abManualSaveLoad) {}

    bool bPermanentGroup;   // 0x00
    bool bManualSaveLoad;   // 0x01
    BSTArray<unsigned int, BSTArrayHeapAllocator> kDecalGroupA;    // 0x08
    BSTArray<DECAL_CREATION_DATA*, BSTArrayHeapAllocator> PendingDecalsA;    // 0x20
};

// src: RTTI (GrenadeProjectile; Projectile first)
class GrenadeProjectile : public Projectile
{
public:
    GrenadeProjectile(const ProjectileLaunchData& arLaunchData);
    virtual ~GrenadeProjectile();

    BGSDecalGroup* pDecalGroup;        // 0x270
    bool bCollisionGroupReset;         // 0x278
};

// src: PC_PDB_2019 0x140fb8880
GrenadeProjectile::GrenadeProjectile(const ProjectileLaunchData& arLaunchData) : Projectile(arLaunchData)
{
    bCollisionGroupReset = false;
    cFormType = 0x44;
    MagicCaster* pCaster = DetermineMagicCaster();   // the caster the shot came from, a call result used twice (the PDB lists no such local)
    BGSProjectile* pProjectileBase = GetProjectileBase();   // the projectile form, a call result used for the flag test and the proximity (the PDB lists no such local)
    if (pProjectileBase->IsFlagSet(BGSProjectile::EXPLOSION_ALT_TRIGGER) && pProjectileBase->Data.explosionProximity > 0.0f && pCaster) {
        NiPoint3 refAngle = NiPoint3::ZERO;
        NiMatrix3 rot;
        NiPoint3 pickOrigin;
        if (!(fabsf(arLaunchData.ContactNormal.z) < 1e-06f)) {
            NiPoint3 up = arLaunchData.ContactNormal;   // Q14: the contact normal copy, kept for the bytes (the PDB lists no such local); 1055 B with it (exact), 962 B with the launch data's member spelled at every use
            if ((S2_GrenadeProjectile & 1) == 0) { SQRT_2_OVER_2 = 1.4142135f * 0.5f; S2_GrenadeProjectile |= 1; }
            float fSign = 1.0f;   // the roll sign, flipped when the normal points down (the PDB lists no such local)
            NiPoint3 axis;   // the axis the roll is built around, chosen by the two branches (the PDB lists no such local)
            if (fabsf(up.z) < SQRT_2_OVER_2) {
                axis = NiPoint3::UNIT_Z;
            } else {
                pCaster->GetDefaultProjectileOrigin(pickOrigin, 0);
                axis = arLaunchData.Origin - pickOrigin;
                if (up.z < 0.0f)
                    fSign = -1.0f;
            }
            NiPoint3 r = axis.UnitCross(up);   // the unitized cross product, scaled by the sign and stored as the first row (the PDB lists no such local)
            NiPoint3 second(up.y * r.z - up.z * r.y, up.z * r.x - up.x * r.z, up.x * r.y - up.y * r.x);   // the contact normal crossed with the unitized cross product, the second row (the PDB lists no such local)
            second *= fSign;
            r *= fSign;
            rot.m_pEntry[0].v.x = r.x;
            rot.m_pEntry[0].v.y = r.y;
            rot.m_pEntry[0].v.z = r.z;
            rot.m_pEntry[0].v.w = 0.0f;
            rot.m_pEntry[1].v.x = second.x;
            rot.m_pEntry[1].v.y = second.y;
            rot.m_pEntry[1].v.z = second.z;
            rot.m_pEntry[1].v.w = 0.0f;
            rot.m_pEntry[2].v.x = up.x;
            rot.m_pEntry[2].v.y = up.y;
            rot.m_pEntry[2].v.z = up.z;
            rot.m_pEntry[2].v.w = 0.0f;
            rot.ToEulerAnglesZXY(refAngle.z, refAngle.x, refAngle.y);
        } else {
            refAngle.z = arLaunchData.ContactNormal.GetZAngleFromVector() + 3.1415927f;
            refAngle.x = -1.5707964f;
        }
        TESObjectREFR_SetAngleOnReference(this, refAngle);
    }
    void* pMem = MemoryManager::Instance().Allocate(sizeof(BGSDecalGroup), 0, false);   // the decal group's storage, tested before the placement construction (the PDB lists no such local)
    pDecalGroup = pMem ? new (pMem) BGSDecalGroup(true, true) : 0;
}
}   // namespace ns_GrenadeProjectile_ctor_ProjectileLaunchData
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140fb9e50  game/ai/combat/GrenadeProjectile.cpp:307
namespace ns_GrenadeProjectile_AddImpact {
class HandleManager;
class TESFileArray;
class TESObjectCELL;
class NiNode;
class bhkNPCollisionObject;
class NiLight;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();

    unsigned int uiRefCount;  // +08
};

// The low 10 bits of the count are references, the rest are handle data.
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3FF) == 0)
            DeleteSelf();
    }
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};


class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

class __declspec(align(16)) NiPoint4
{
public:
    float x;
    float y;
    float z;
    float w;
};



class NiAVObject;

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};



class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};



class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }

struct TESFileContainer { const TESFileArray* pSourceFiles; };  // member name inferred

enum ENUM_FORM_ID
{
    ACHR_ID = 0x41
};

class TESForm
{
public:
    virtual ~TESForm();
    // Placeholders for TESForm virtual slots this function does not use (keep the slot offsets).
    virtual void UnknownVirtual008(), UnknownVirtual010(), UnknownVirtual018(), UnknownVirtual020(), UnknownVirtual028(), UnknownVirtual030();
    virtual void UnknownVirtual038(), UnknownVirtual040(), UnknownVirtual048(), UnknownVirtual050(), UnknownVirtual058(), UnknownVirtual060();
    virtual void UnknownVirtual068(), UnknownVirtual070(), UnknownVirtual078(), UnknownVirtual080(), UnknownVirtual088(), UnknownVirtual090();
    virtual void UnknownVirtual098(), UnknownVirtual0A0(), UnknownVirtual0A8(), UnknownVirtual0B0(), UnknownVirtual0B8(), UnknownVirtual0C0();
    virtual void UnknownVirtual0C8(), UnknownVirtual0D0(), UnknownVirtual0D8(), UnknownVirtual0E0(), UnknownVirtual0E8(), UnknownVirtual0F0();
    virtual void UnknownVirtual0F8(), UnknownVirtual100(), UnknownVirtual108(), UnknownVirtual110(), UnknownVirtual118(), UnknownVirtual120();
    virtual void UnknownVirtual128(), UnknownVirtual130(), UnknownVirtual138(), UnknownVirtual140(), UnknownVirtual148(), UnknownVirtual150();
    virtual void UnknownVirtual158(), UnknownVirtual160(), UnknownVirtual168(), UnknownVirtual170(), UnknownVirtual178(), UnknownVirtual180();
    virtual void UnknownVirtual188(), UnknownVirtual190(), UnknownVirtual198(), UnknownVirtual1A0(), UnknownVirtual1A8(), UnknownVirtual1B0();
    virtual void UnknownVirtual1B8(), UnknownVirtual1C0(), UnknownVirtual1C8(), UnknownVirtual1D0(), UnknownVirtual1D8(), UnknownVirtual1E0();
    virtual void UnknownVirtual1E8(), UnknownVirtual1F0(), UnknownVirtual1F8(), UnknownVirtual200(), UnknownVirtual208(), UnknownVirtual210();
    virtual void UnknownVirtual218(), UnknownVirtual220(), UnknownVirtual228(), UnknownVirtual230(), UnknownVirtual238(), UnknownVirtual240();
    virtual void UnknownVirtual248();

    TESFileContainer SourceFiles;     // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags;  // +18
    unsigned char cFormType;          // +1A
};

struct OBJ_REFR
{
    NiPoint3A Angle;                  // +00 guess
    NiPoint3A Location;               // +10 guess
    uint64_t uiUnknown20;             // meaning unknown
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    // Placeholders for TESObjectREFR virtual slots this function does not use (keep the slot offsets).
    virtual void UnknownVirtual250(), UnknownVirtual258(), UnknownVirtual260(), UnknownVirtual268(), UnknownVirtual270(), UnknownVirtual278();
    virtual void UnknownVirtual280(), UnknownVirtual288(), UnknownVirtual290(), UnknownVirtual298(), UnknownVirtual2A0(), UnknownVirtual2A8();
    virtual void UnknownVirtual2B0(), UnknownVirtual2B8(), UnknownVirtual2C0(), UnknownVirtual2C8(), UnknownVirtual2D0(), UnknownVirtual2D8();
    virtual void UnknownVirtual2E0(), UnknownVirtual2E8(), UnknownVirtual2F0(), UnknownVirtual2F8(), UnknownVirtual300(), UnknownVirtual308();
    virtual void UnknownVirtual310(), UnknownVirtual318(), UnknownVirtual320(), UnknownVirtual328(), UnknownVirtual330(), UnknownVirtual338();
    virtual void UnknownVirtual340(), UnknownVirtual348(), UnknownVirtual350(), UnknownVirtual358(), UnknownVirtual360(), UnknownVirtual368();
    virtual void UnknownVirtual370(), UnknownVirtual378(), UnknownVirtual380(), UnknownVirtual388(), UnknownVirtual390(), UnknownVirtual398();
    virtual void UnknownVirtual3A0(), UnknownVirtual3A8(), UnknownVirtual3B0(), UnknownVirtual3B8(), UnknownVirtual3C0(), UnknownVirtual3C8();
    virtual void UnknownVirtual3D0(), UnknownVirtual3D8(), UnknownVirtual3E0(), UnknownVirtual3E8(), UnknownVirtual3F0(), UnknownVirtual3F8();
    virtual void UnknownVirtual400(), UnknownVirtual408(), UnknownVirtual410(), UnknownVirtual418(), UnknownVirtual420(), UnknownVirtual428();
    virtual void UnknownVirtual430(), UnknownVirtual438(), UnknownVirtual440(), UnknownVirtual448(), UnknownVirtual450();
    // MSVC places the later-declared overload first: Get3D(bool) at 0x458, Get3D() at 0x460.
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool abBackground) const;
    virtual void UnknownVirtual468(), UnknownVirtual470(), UnknownVirtual478(), UnknownVirtual480(), UnknownVirtual488(), UnknownVirtual490();
    virtual void UnknownVirtual498(), UnknownVirtual4A0(), UnknownVirtual4A8(), UnknownVirtual4B0(), UnknownVirtual4B8(), UnknownVirtual4C0();
    virtual void UnknownVirtual4C8(), UnknownVirtual4D0(), UnknownVirtual4D8(), UnknownVirtual4E0(), UnknownVirtual4E8(), UnknownVirtual4F0();
    virtual void UnknownVirtual4F8(), UnknownVirtual500(), UnknownVirtual508(), UnknownVirtual510(), UnknownVirtual518(), UnknownVirtual520();
    virtual void UnknownVirtual528(), UnknownVirtual530(), UnknownVirtual538(), UnknownVirtual540(), UnknownVirtual548(), UnknownVirtual550();
    virtual void UnknownVirtual558(), UnknownVirtual560(), UnknownVirtual568(), UnknownVirtual570(), UnknownVirtual578(), UnknownVirtual580();
    virtual void UnknownVirtual588(), UnknownVirtual590(), UnknownVirtual598(), UnknownVirtual5A0(), UnknownVirtual5A8(), UnknownVirtual5B0();
    virtual void UnknownVirtual5B8(), UnknownVirtual5C0(), UnknownVirtual5C8(), UnknownVirtual5D0(), UnknownVirtual5D8(), UnknownVirtual5E0();
    virtual void UnknownVirtual5E8(), UnknownVirtual5F0(), UnknownVirtual5F8(), UnknownVirtual600(), UnknownVirtual608(), UnknownVirtual610();
    virtual void UnknownVirtual618(), UnknownVirtual620(), UnknownVirtual628();

    TESObjectCELL* pParentCell;       // +B8
    OBJ_REFR data;                    // +C0
    uint64_t pLoadedData;             // +F0 LOADED_REF_DATA*, not used here
    uint64_t pInventoryList;          // +F8 BGSInventoryList*, not used here
    uint64_t spExtraList;             // +100 BSTSmartPointer<ExtraDataList>, not used here
    unsigned short usRefScale;        // +108
    unsigned char eModelState;        // +10A
    bool bPredestroyed;               // +10B
};

class Actor : public TESObjectREFR
{
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->uiRefCount) >> 11) != uiIndex)
                aspObject = 0;
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

extern const NiPoint3 NiPoint3_ZERO;   // NiPoint3::ZERO

class hknpBSWorld;

class bhkWorld
{
public:
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    hknpBSWorld* spWorldNP;  // +60 hkRefPtr<hknpBSWorld>, read as its raw pointer
};

class TESObjectCELL
{
public:
    bhkWorld* GetbhkWorld() const;
};

void hknpBSWorld_markForWrite(hknpBSWorld* apWorld);   // marks the world for write
void hknpBSWorld_unmarkForWrite(hknpBSWorld* apWorld);   // unmarks the world for write
void hknpBSWorld_unmarkForRead(hknpBSWorld* apWorld);   // unmarks the world for read

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;   // thread flag at TLS offset 0x1539: the world is already locked

namespace bhkUtilFunctions
{
    void AddVelocity(NiAVObject* apObject, const NiPoint3& arVelocity, bool abActivate);
}

class CombatFormulas
{
public:
    static float GetGrenadeBounceTime(ActorValueOwner* apOwner);
};


struct hknpBodyId
{
    uint32_t uiSerialAndIndex;   // name is a guess
};

extern SettingT<GameSettingCollection> fGrenadeLinearDamping;
extern SettingT<GameSettingCollection> fGrenadeAngularDamping;

class Projectile : public TESObjectREFR
{
public:
    struct ImpactData;
    struct ImpactCreation
    {
        NiPoint3A ContactPoint;          // +00
        NiPoint3A ContactNormal;         // +10
        TESObjectREFR* pCollidee;        // +20
        CFilter CollisionFilter;         // +28
        hknpBodyId CollisionBodyId;      // +2C
        unsigned int iCollisionShapeKey; // +30
        bool bSpellCast;                 // +34
        bool bBackface;                  // +35
        bool bTrigger;                   // +36
    };

    // Placeholders for Projectile virtual slots this function does not use (keep the slot offsets).
    virtual void UnknownVirtual630(), UnknownVirtual638(), UnknownVirtual640(), UnknownVirtual648(), UnknownVirtual650(), UnknownVirtual658();
    virtual void UnknownVirtual660(), UnknownVirtual668(), UnknownVirtual670(), UnknownVirtual678(), UnknownVirtual680(), UnknownVirtual688();
    virtual bool IsMine() const;
    virtual void UnknownVirtual698(), UnknownVirtual6A0(), UnknownVirtual6A8(), UnknownVirtual6B0(), UnknownVirtual6B8();
    virtual void UnknownVirtual6C0(), UnknownVirtual6C8(), UnknownVirtual6D0(), UnknownVirtual6D8(), UnknownVirtual6E0(), UnknownVirtual6E8();
    virtual void UnknownVirtual6F0(), UnknownVirtual6F8(), UnknownVirtual700(), UnknownVirtual708(), UnknownVirtual710(), UnknownVirtual718();

protected:
    virtual unsigned int AddImpact(const ImpactCreation& arCData);

    static bool IsValidImpact(TESObjectREFR* apRef, CFilter aFilter, Projectile* apProjectile, hknpBodyId aBodyId);

public:
    BSTArray<ImpactData> ImpactsA;                     // +110
    NiTransform kFollowOffset;                         // +130
    NiPointer<bhkNPCollisionObject> spCollisionObject; // +170
    NiPointer<TESObjectREFR> spDroppedRefr;            // +178
    NiPoint3 MovementDirection;                        // +180
    NiPoint3 Velocity;                                 // +18C
    NiPointer<NiLight> spLight;                        // +198
    NiPointer<ActorCause> spActorCause;                // +1A0
    BSPointerHandle<TESObjectREFR> hShooter;           // +1A8
    BSPointerHandle<TESObjectREFR> hDesiredTarget;     // +1AC
    uint64_t hSndHandle;                               // +1B0 BSSoundHandle, not used here
    uint64_t hSndCountdown;                            // +1B8 BSSoundHandle, not used here
    uint64_t pExplosion;                               // +1C0 BGSExplosion*, not used here
    uint64_t pSpell;                                   // +1C8 MagicItem*, not used here
    uint64_t eCastingSource;                           // +1D0 MagicSystem::CastingSource, not used here
    uint64_t pAVEffect;                                // +1D8 EffectSetting*, not used here
    uint64_t spProjectileDBFiles;                      // +1E0 NiPointer<QueuedFile>, not used here
    uint64_t hMuzzleFlashDBHandle;                     // +1E8 model database handle, not used here
    uint64_t spMuzzleFlashArt;                         // +1F0 NiPointer<NiNode>, not used here
    uint64_t pParticles;                               // +1F8 BSMagicShaderParticles*, not used here
    uint64_t eTargetLimb;                              // +200 BGSBodyPartDefs::LIMB_ENUM, not used here
    uint64_t spTargetLimbObj;                          // +208 NiPointer<NiAVObject>, not used here
    uint64_t pClonePoolKey;                            // +210 NiAVObject*, not used here
    float fPower;                                      // +218
    float fSpeedMult;                                  // +21C
    float fRange;                                      // +220
    float fAge;                                        // +224
    float fDamage;                                     // +228
    float fAlpha;                                      // +22C
    float fExplosionTimer;                             // +230
    float fBlinkTimer;                                 // +234
    uint64_t WeaponSourceObject;                       // +238 BGSObjectInstanceT<TESObjectWEAP>, not used here
    uint64_t WeaponSourceInstanceData;                 // +240 second half of WeaponSource, not used here
    uint64_t pAmmoSource;                              // +248 TESAmmo*, not used here
    unsigned int EquipIndex;                           // +250 BGSEquipIndex, not used here
    float fDistanceMoved;                              // +254
    float fMovementDelta;                              // +258
    float fScale;                                      // +25C
    unsigned __int64 uiFlags;                          // +260
    bool bArtRequested;                                // +268
    bool bAnimationsLoaded;                            // +269
};

class GrenadeProjectile : public Projectile
{
public:
    bool IsMine() const;
    bool ProcessBounce();

protected:
    unsigned int AddImpact(const Projectile::ImpactCreation& arCData);

    void SetVelocityDamping(float afLinear, float afAngular);

public:
    BGSDecalGroup* pDecalGroup;      // +270
    bool bCollisionGroupReset;       // +278
};

// src: PC_PDB_2019 0x140fb9e50
unsigned int GrenadeProjectile::AddImpact(const Projectile::ImpactCreation& arCData)
{
    unsigned int uiIndex = (unsigned int)-1;
    if (ImpactsA.size == 0 && IsValidImpact(arCData.pCollidee, arCData.CollisionFilter, this, arCData.CollisionBodyId))
    {
        uiIndex = Projectile::AddImpact(arCData);
        if (uiIndex != (unsigned int)-1)
        {
            TESObjectREFR* pCollidee = arCData.pCollidee;
            Actor* pActor = 0;
            if (pCollidee)
                pActor = pCollidee->cFormType == ACHR_ID ? static_cast<Actor*>(pCollidee) : 0;
            if (pActor && pParentCell)
            {
                bhkWorld* pbhkWorld = pParentCell->GetbhkWorld();
                int eMode = 1;
                hknpBSWorld* pWorld;
                if (!bhkAutoWorldMark_UseEmptyMarks)
                {
                    pWorld = pbhkWorld ? pbhkWorld->spWorldNP : 0;
                    if (pWorld)
                        hknpBSWorld_markForWrite(pWorld);
                }
                else
                {
                    eMode = 2;
                    pWorld = 0;
                }

                bhkUtilFunctions::AddVelocity(Get3D(), NiPoint3_ZERO, true);

                if (pWorld)
                {
                    if (eMode == 0)
                        hknpBSWorld_unmarkForRead(pWorld);
                    else
                        hknpBSWorld_unmarkForWrite(pWorld);
                }
            }
            else if (fAge == 0.0f)
            {
                ProcessBounce();
                uiFlags |= 0x400000;
            }

            if (!IsMine())
            {
                NiPointer<TESObjectREFR> spshooter;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(BSPointerHandle<TESObjectREFR>(hShooter), spshooter);
                Actor* pShooter = 0;
                if (spshooter)
                    pShooter = spshooter->cFormType == ACHR_ID ? static_cast<Actor*>(spshooter.m_pObject) : 0;
                if (pShooter)
                {
                    float fBounceTime = CombatFormulas::GetGrenadeBounceTime(pShooter);
                    if (fBounceTime < fExplosionTimer)
                        fExplosionTimer = fBounceTime;
                }
                SetVelocityDamping(fGrenadeLinearDamping.uValue.f, fGrenadeAngularDamping.uValue.f);
            }
        }
    }
    return uiIndex;
}
}   // namespace ns_GrenadeProjectile_AddImpact
