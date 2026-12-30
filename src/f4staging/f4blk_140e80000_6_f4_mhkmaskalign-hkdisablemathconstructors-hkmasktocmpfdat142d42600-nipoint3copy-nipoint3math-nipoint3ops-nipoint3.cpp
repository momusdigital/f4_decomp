// src/f4staging/f4blk_140e80000_6_f4_mhkmaskalign-hkdisablemathconstructors-hkmasktocmpfdat142d42600-nipoint3copy-nipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F DAT_142d42600
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFaceGenAnimationData.h"
#include "NiAVObject.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "ActorValueOwner.h"
#include "IKeywordFormBase.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "Setting.h"
#include "WEAPON_STATE.h"
#include <intrin.h>
#include <atomic>
#include "hkPlanarPrelude.h"

// @f4 0x140e86810
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140e86810 {
// src: PC_PDB_2019 0x140e86810 (function name, parameter names)
// src: PDB 1.10.155 (class, base, member, method, parameter and enumerator names, layouts, virtual slots)
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
// the shared header's opt-ins: the SDK's 16-byte aligned comparison mask table, and where this unit's copy of it sits
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F DAT_142d42600

class ActorX;
class AIProcessX;
class TESObjectREFRX;
class TESRace;
class TESObjectCELL;
class NiCamera;
class BShkbAnimationGraph;
class BSAnimationGraphManager;
class EquippedItem;
class HitData;
class bhkWorld;
class hknpBSWorld;
class hknpShape;
class bhkCharacterController;
class bhkRagdollPenetrationUtil;
struct MiddleHighProcessData;
class BGSAction;
class TESFormX;

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent
{
    struct Event;
}
namespace ActorValueEvents
{
    struct ActorValueChangedEvent;
}

// src: PDB 1.10.155 (enumerators WEAP_ID and ACHR_ID)
enum ENUM_FORM_ID
{
    WEAP_ID = 0x2B,
    ACHR_ID = 0x41
};

// src: PDB 1.10.155 (enumerators SIT_SLEEP_NORMAL to SIT_SLEEP_COUNT)
enum SIT_SLEEP_STATE
{
    SIT_SLEEP_NORMAL = 0,
    SIT_SLEEP_WANT_TO_SIT = 1,
    SIT_SLEEP_WAITING_FOR_SIT_ANIM = 2,
    SIT_SLEEP_IS_SITTING = 3,
    SIT_SLEEP_WANT_TO_STAND = 4,
    SIT_SLEEP_WANT_TO_SLEEP = 5,
    SIT_SLEEP_WAITING_FOR_SLEEP_ANIM = 6,
    SIT_SLEEP_IS_SLEEPING = 7,
    SIT_SLEEP_WANT_TO_WAKE = 8,
    SIT_SLEEP_COUNT = 9,
    SIT_SLEEP_RIDING_MOUNT = 3
};

// src: PDB 1.10.155 (enumerators KNOCK_STATE_NORMAL to KNOCK_STATE_WAIT_FOR_TASK_QUEUE)
enum KNOCK_STATE_ENUM
{
    KNOCK_STATE_NORMAL = 0,
    KNOCK_STATE_EXPLODE = 1,
    KNOCK_STATE_EXPLODE_LEAD_IN = 2,
    KNOCK_STATE_OUT = 3,
    KNOCK_STATE_OUT_LEAD_IN = 4,
    KNOCK_STATE_QUEUED = 5,
    KNOCK_STATE_GET_UP = 6,
    KNOCK_STATE_DOWN = 7,
    KNOCK_STATE_WAIT_FOR_TASK_QUEUE = 8
};

// src: PDB 1.10.155 (enumerator L_BIPED)
enum COL_LAYER
{
    L_BIPED = 8
};

// src: PDB 1.10.155 (enumerators STAGGER_NONE to STAGGER_MAGNITUDE_MAX)
enum STAGGER_MAGNITUDE
{
    STAGGER_NONE = 0,
    STAGGER_SMALL = 1,
    STAGGER_MEDIUM = 2,
    STAGGER_LARGE = 3,
    STAGGER_EXTRA_LARGE = 4,
    STAGGER_MAGNITUDE_COUNT = 5,
    STAGGER_MAGNITUDE_MIN = 0,
    STAGGER_MAGNITUDE_MAX = 4
};

// src: PDB 1.10.155 (enumerator DO_ACTION_STAGGER_START)
enum DEFAULT_OBJECT
{
    DO_ACTION_STAGGER_START = 0x3F
};

// src: PDB 1.10.155 (nested enumerators, PRESET_DYNAMIC)
class hknpMotionPropertiesId
{
public:
    enum Preset
    {
        PRESET_STATIC = 0,
        PRESET_DYNAMIC = 1,
        PRESET_KEYFRAMED = 2,
        PRESET_FROZEN = 3,
        PRESET_DEBRIS = 4
    };
};

// src: PDB 1.10.155 (enumerators Stop, Continue and SkipChildren)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (the game's global fMagicExplosionPowerMax setting, read at its float value)
extern SettingT<GameSettingCollection> DAT_14372d530;
// src: PDB 1.10.155 (the game's global fMagicExplosionIncorporealMult setting, read at its float value)
extern SettingT<GameSettingCollection> DAT_14372d590;
// src: PDB 1.10.155 (the game's global fMagicExplosionIncorporealTime setting, read at its float value)
extern SettingT<GameSettingCollection> DAT_14372d5a8;
// src: PDB 1.10.155 (FixedStrings::strGetUpType)
extern BSFixedString DAT_1458d5248;
// src: PDB 1.10.155 (the game's global const float fBS2HkScaleSC)
extern const float DAT_145ac7990;
// the thread-local byte the world lock tests (offset 0x1539 in the thread block)
extern __declspec(thread) bool DAT_146a8d539;

// src: PDB 1.10.155 (base over the shared NiRefObject, IncRefCount, DecRefCount and QHandleEntryIndex; the low
// ten bits of the count are the references, the bits from eleven up the object's handle entry); a private
// stand-in because the shared header declares no QHandleEntryIndex and its DecRefCount counts plain references
class BSHandleRefObjectX : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

// src: PDB 1.10.155 (Acquire and Release over the object's reference count)
template <class TObject>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(TObject* apObject) { _InterlockedIncrement(reinterpret_cast<long*>(&apObject->uiRefCount)); }
    static void Release(TObject* apObject)
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&apObject->uiRefCount)) == 0)
        {
            __assume(apObject != 0);
            delete apObject;
        }
    }
};

// src: PDB 1.10.155 (the constructors, the destructor, the conversion and the dereference)
template <class TObject, template <class> class TRefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& arRhs) : pObject(arRhs.pObject)
    {
        if (arRhs.pObject)
            TRefManager<TObject>::Acquire(arRhs.pObject);
    }
    ~BSTSmartPointer()
    {
        if (pObject)
            TRefManager<TObject>::Release(pObject);
    }
    TObject* operator->() const { return pObject; }
    operator bool() const { return pObject != 0; }

    TObject* pObject;
};

// src: PDB 1.10.155 (the virtual destructor, member template ForEachAnimationGraph and its parameter, member
// uiRefCount at its offset)
class BSAnimationGraphManager
{
public:
    virtual ~BSAnimationGraphManager();

    template <class Functor>
    void ForEachAnimationGraph(Functor& arFunctor);

    unsigned int uiRefCount;
    uint8_t unknown00C[0x4];
};

// src: PDB 1.10.155 (the virtual destructor, GetAnimationGraphManagerImpl in slot 4 and
// GetAnimationGraphManager; the int SetGraphVariable overload has no map name and keeps its FUN_ placeholder)
class IAnimationGraphManagerHolderX
{
public:
    virtual ~IAnimationGraphManagerHolderX();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& arspManager) const;

    bool GetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager>& arspManager) const
    {
        return GetAnimationGraphManagerImpl(arspManager);
    }

    // IAnimationGraphManagerHolderX::SetGraphVariable (src: PDB 1.10.155 0x14081d3f0)
    bool FUN_14081d3f0(const BSFixedString& arVariable, int aiValue);
};

// src: PDB 1.10.155 (size 0x10, members at their offsets, the constructor and its parameters)
class NiUpdateData
{
public:
    NiUpdateData(float aTime, unsigned int aFlags) : fTime(aTime), pCamera(0), Flags(aFlags), RenderObjects(0), FadeNodeDepth(0) {}

    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

// src: PDB 1.10.155 (the virtual destructor, member cFormType; the size, 0x20); its other slots by their offset
class TESFormX
{
public:
    virtual ~TESFormX();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0A0();
    virtual void unknown0A8();
    virtual void unknown0B0();
    virtual void unknown0B8();
    virtual void unknown0C0();
    virtual void unknown0C8();
    virtual void unknown0D0();
    virtual void unknown0D8();
    virtual void unknown0E0();
    virtual void unknown0E8();
    virtual void unknown0F0();
    virtual void unknown0F8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1A0();
    virtual void unknown1A8();
    virtual void unknown1B0();
    virtual void unknown1B8();
    virtual void unknown1C0();
    virtual void unknown1C8();
    virtual void unknown1D0();
    virtual void unknown1D8();
    virtual void unknown1E0();
    virtual void unknown1E8();
    virtual void unknown1F0();
    virtual void unknown1F8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();

private:
    uint8_t unknown008[0x12];
    unsigned char cFormType;
    uint8_t unknown01B[0x5];
};

// src: PDB 1.10.155 (base, the static member template QInstance)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: PDB 1.10.155 (bases, member pObjectArray, GetDefaultObject and its parameter; the size, 0xE00)
class BGSDefaultObjectManager : public TESFormX, public BSTSingletonImplicit<BGSDefaultObjectManager>
{
public:
    static TESFormX* GetDefaultObject(DEFAULT_OBJECT aeObject) { return QInstance().pObjectArray[aeObject]; }

    TESFormX* pObjectArray[394];
    uint8_t unknownC70[0xE00 - 0xC70];
};

// src: PDB 1.10.155 (base, Get3D in slots 139 and 140 and IsDead in slot 192, its parameter unnamed there,
// member pParentCell; the size, 0x110); its other slots by their offset
class TESObjectREFRX : public TESFormX, public BSHandleRefObjectX, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolderX, public IKeywordFormBase, public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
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
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool) const;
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
    virtual bool IsDead(bool) const;
    virtual void unknown608();
    virtual void unknown610();
    virtual void unknown618();
    virtual void unknown620();
    virtual void unknown628();

    TESObjectCELL* pParentCell;
    uint8_t unknown0C0[0x110 - 0xC0];
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x18)
class MagicTargetX
{
public:
    virtual ~MagicTargetX();

private:
    uint8_t unknown008[0x10];
};

// src: PDB 1.10.155 (the virtual destructor, DoGetSitSleepState in slot 36, GetSitSleepState and
// SetKnockState with its parameter, the bit fields at their offsets; the size, 0x10); its other slots by
// their offset
class ActorStateX
{
public:
    virtual ~ActorStateX();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0A0();
    virtual void unknown0A8();
    virtual void unknown0B0();
    virtual void unknown0B8();
    virtual void unknown0C0();
    virtual void unknown0C8();
    virtual void unknown0D0();
    virtual void unknown0D8();
    virtual void unknown0E0();
    virtual void unknown0E8();
    virtual void unknown0F0();
    virtual void unknown0F8();
    virtual void unknown100();
    virtual bool SetWeaponMagicDrawn(bool abTF);
    virtual bool SetWeaponState(WEAPON_STATE aeState);
    virtual void unknown118();
    virtual SIT_SLEEP_STATE DoGetSitSleepState() const;
    virtual void unknown128();
    virtual void unknown130();

    SIT_SLEEP_STATE GetSitSleepState() const { return DoGetSitSleepState(); }
    bool SetKnockState(KNOCK_STATE_ENUM aeState)
    {
        nKnockState = aeState;
        return true;
    }

    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bForceSneak : 1;
    unsigned int bHeadTracking : 1;
    unsigned int unknown00C;
};

// src: PDB 1.10.155 (member uiFilter, GetGroup)
class CFilter
{
public:
    unsigned int GetGroup() const { return (uiFilter >> 16) & 0xffff; }

    unsigned int uiFilter;
};

// src: PDB 1.10.155 (base, members, QNoKnockedDowns; the size, 0x6D8); the race data by its members
struct RACE_DATA
{
    float fHeight[2];
    NiPoint3 kWeight[2];
    int iFlags;
    uint8_t unknown024[0x100 - 0x24];
};

// src: PDB 1.10.155 (base, member Data, QNoKnockedDowns; the size, 0x6D8)
class TESRace : public TESFormX
{
public:
    bool QNoKnockedDowns() const { return (Data.iFlags >> 22) & 1; }

private:
    uint8_t unknown020[0x180 - 0x20];
    RACE_DATA Data;
    uint8_t unknown280[0x6D8 - 0x280];
};

// src: PDB 1.10.155 (the flags template and its member)
template <class T, class THolder>
class NiTFlags
{
public:
    bool GetBit(unsigned int auiBit) const { return (Flags >> auiBit) & 1; }

    T Flags;
};

// src: PDB 1.10.155 (members pCurrentProcess and pRace, CanKnockDown, GetCharController, GetRoot3D,
// GetCollisionFilter, StopInteractingQuick, IsImmobile and Stagger with their parameters; the size, 0x490)
class ActorX : public TESObjectREFRX, public MagicTargetX, public ActorStateX
{
public:
    bool CanKnockDown(bool abAllowDeadActors);
    bhkCharacterController* GetCharController() const;
    NiAVObject* GetRoot3D() const;
    CFilter GetCollisionFilter() const;
    void StopInteractingQuick(bool abInstant, bool abMoveActor, bool abUpdate3d);
    bool IsImmobile() const;
    void Stagger(STAGGER_MAGNITUDE aeMagnitude, BGSAction* apAction, const HitData* apHit);
    void TakeRagdollFallDamage();
    bool GetKillQueued() const;
    NiPoint3A GetUnderWaterLocationOnReference() const;
    float GetHeight() const;
    bool IsPointSubmergedMoreThan(const NiPoint3& arPoint, TESObjectCELL* apCell, float afDepth) const;

    uint8_t unknown138[0x2d0 - 0x138];
    NiTFlags<unsigned int, ActorX> m_uFlags;
    uint8_t unknown2d4[0x300 - 0x2d4];
    AIProcessX* pCurrentProcess;
    uint8_t unknown308[0x418 - 0x308];
    TESRace* pRace;
    uint8_t unknown420[0x490 - 0x420];
};

// src: PDB 1.10.155 (base)
class BGSAction : public TESFormX
{
};

// `anonymous namespace'::DoKnockAction (src: PC_PDB_2019 0x140e86550, function and parameter names)
namespace
{
    void DoKnockAction(ActorX& arActor);
}

// src: PDB 1.10.155 (GetCollisionFilterInfo; the base of the character controller)
class bhkNPCollisionObject
{
public:
    CFilter GetCollisionFilterInfo() const;
};

// src: PDB 1.10.155 (GetPosition and its parameter, SetVelocityModifier and its parameters, GetShape,
// CheckLayerForGoodPos and its parameters, the nested CheckGoodType; the size, 0x450)
class bhkCharacterController : public bhkNPCollisionObject
{
public:
    struct CheckGoodType
    {
        CheckGoodType() : bCheckDangerous(false), bCheckActors(false), bCheckGround(true), bCheckEnvironment(true), bUseHitToleranceCheck(false) {}

        bool bCheckDangerous;
        bool bCheckActors;
        bool bCheckGround;
        bool bCheckEnvironment;
        bool bUseHitToleranceCheck;
    };

    void GetPosition(NiPoint3& arPos) const;
    void SetVelocityModifier(const NiPoint3A& arVelocity, float afTime);
    hknpShape* GetShape() const;
    static bool CheckLayerForGoodPos(COL_LAYER aeLayer, const CheckGoodType& arCheckGoodType);

    uint8_t unknown000[0x328];
    float fFallStartHeight;
    uint8_t unknown32c[0x450 - 0x32c];
};

// src: PDB 1.10.155 (Initialize and its parameters); its FUN_ placeholders have no map names
class bhkRagdollPenetrationUtil
{
public:
    bool Initialize(NiAVObject* apRoot, int aiGroup);

private:
    uint8_t unknown000[0x50];
};

// src: PDB 1.10.155 (GetbhkWorld; the size, 0xF0)
class TESObjectCELL
{
public:
    bhkWorld* GetbhkWorld() const;

private:
    uint8_t unknown000[0xF0];
};

// src: PDB 1.10.155 (class hknpThreadSafetyCheck: acquireReadAccess and releaseReadAccess)
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    // src: PDB 1.10.155 (the scoped accessor and its reference member; access 0 is the read access)
    template <int ACCESS>
    struct Accessor
    {
        Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner) { m_owner.acquireReadAccess(); }
        ~Accessor() { m_owner.releaseReadAccess(); }

        hknpThreadSafetyCheck& m_owner;
    };

    uint8_t unknown000[0x38];
};

struct hknpShapeCastQuery;
class hknpCollisionQueryCollector;
class hknpCollisionFilter;

// the smallest stand-in that reaches the collision filter pointer at offset 0x5e8; its full layout is unproven
class hknpModifierManager
{
public:
    uint8_t unknown000[0x5e8];
    hknpCollisionFilter* unknown5E8;
};

// src: PDB 1.10.155 (class hknpWorld: castShape and its parameters, member m_modifierManager at its offset,
// member m_threadSafetyCheck at its offset, getCollisionFilter)
class hknpWorld
{
public:
    void castShape(const hknpShapeCastQuery& arQuery, const hkRotationf& arRotation, hknpCollisionQueryCollector* apCollector,
                   hknpCollisionQueryCollector* apStartCollector) const;

    // Q14: forced inline as the SDK declares it (HK_FORCE_INLINE getCollisionFilter, hknpWorld.h)
    __forceinline hknpCollisionFilter* getCollisionFilter() const
    {
        hknpThreadSafetyCheck::Accessor<0> accessor(m_threadSafetyCheck);
        return m_modifierManager->unknown5E8;
    }

    uint8_t unknown000[0x150];
    hknpModifierManager* m_modifierManager;
    uint8_t unknown158[0x690 - 0x158];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: PDB 1.10.155 (base hknpWorld, markForWrite, markForRead, unmarkForWrite and unmarkForRead; the size, 0x730); their
// map-less names keep their FUN_ placeholders
class hknpBSWorld : public hknpWorld
{
public:
    // hknpBSWorld::markForWrite (src: PDB 1.10.155 0x141d6d890)
    void FUN_141d6d890() const;
    // hknpBSWorld::markForRead (src: PDB 1.10.155 0x141d6d8d0)
    void FUN_141d6d8d0() const;
    // hknpBSWorld::unmarkForWrite (src: PDB 1.10.155 0x141d6d8b0)
    void FUN_141d6d8b0() const;
    // hknpBSWorld::unmarkForRead (src: PDB 1.10.155 0x141d6d8f0)
    void FUN_141d6d8f0() const;

private:
    uint8_t unknown6c8[0x730 - 0x6c8];
};

// src: PDB 1.10.155 (member spWorldNP at its offset, SetMotion and its parameters; the size, 0x180)
class bhkWorld
{
public:
    static bool SetMotion(NiAVObject* apObject, hknpMotionPropertiesId::Preset aeType, bool abRecurse, bool abForce, bool abAllowActivate);

    uint8_t unknown000[0x60];
    hknpBSWorld* spWorldNP;
    uint8_t unknown068[0x180 - 0x68];
};

// a scoped lock on the Havok world: it marks the world for write (or read) on entry and unmarks it on exit,
// unless the thread-local byte says the marking is deferred (its member names and its type name are our own
// words; the PDB lists no such local)
class bhkWorldLock
{
public:
    enum LockType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    void Lock()
    {
        if (eType == kRead)
            pWorld->FUN_141d6d8d0();
        else
            pWorld->FUN_141d6d890();
    }

    bhkWorldLock(bhkWorld* apWorld, LockType aeType) : eType(aeType)
    {
        if (!DAT_146a8d539)
        {
            if (apWorld)
            {
                pWorld = apWorld->spWorldNP;
                if (pWorld)
                    Lock();
            }
            else
                pWorld = 0;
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
                pWorld->FUN_141d6d8f0();
            else
                pWorld->FUN_141d6d8b0();
        }
    }

    hknpBSWorld* pWorld;
    LockType eType;
};

// src: PDB 1.10.155 (SetLayer and its parameters, DetachCollisionObjects and its parameters, the nested
// DetachCollisionObjectsMassMode enumeration)
namespace bhkUtilFunctions
{
    class DetachCollisionObjectsMassMode
    {
    public:
        enum Enum
        {
            RESTORE_SYSTEM_MASS = 0,
            KEEP_CURRENT_MASS = 1
        };
    };

    void SetLayer(NiAVObject* apObject, COL_LAYER aeLayer);
    void DetachCollisionObjects(NiAVObject* apObject, DetachCollisionObjectsMassMode::Enum aeMassMode);
}

// src: PDB 1.10.155 (AddExplosionImpulse and its parameters)
namespace TESHavokUtilities
{
    void AddExplosionImpulse(NiAVObject* apObject, hkVector4f& aLocation, float afMagnitude, const HitData* const apHitData);
}

// src: PDB 1.10.155 (CalcStagger and its parameters)
class CombatFormulas
{
public:
    static STAGGER_MAGNITUDE CalcStagger(ActorValueOwner* apAttacker, ActorValueOwner* apTarget, int aiStaggerMagnitude);
};

// src: PDB 1.10.155 (the functors, their constructors and call operators)
namespace RagdollSystemUtils
{
    struct HasRagdollFunctor
    {
        HasRagdollFunctor() : bSuccess(false) {}

        BSContainer::ForEachResult operator()(const BSTSmartPointer<BShkbAnimationGraph>&) const;

        bool bSuccess;
    };

    struct SetPhysicsWorldFunctor
    {
        SetPhysicsWorldFunctor(bhkWorld* apWorld) : pWorld(apWorld), bSuccess(false) {}

        BSContainer::ForEachResult operator()(const BSTSmartPointer<BShkbAnimationGraph>&) const;

        bhkWorld* const pWorld;
        bool bSuccess;
    };

    struct RemoveAttachmentsFromWorldFunctor
    {
        RemoveAttachmentsFromWorldFunctor() : bSuccess(false) {}

        BSContainer::ForEachResult operator()(const BSTSmartPointer<BShkbAnimationGraph>&) const;

        bool bSuccess;
    };

    struct AddRagdollToWorldFunctor
    {
        AddRagdollToWorldFunctor() : bSuccess(false) {}

        BSContainer::ForEachResult operator()(const BSTSmartPointer<BShkbAnimationGraph>&) const;

        bool bSuccess;
    };

    struct RestoreOriginalMassInRagdollFunctor
    {
        RestoreOriginalMassInRagdollFunctor() : bSuccess(false) {}

        BSContainer::ForEachResult operator()(const BSTSmartPointer<BShkbAnimationGraph>&) const;

        bool bSuccess;
    };

    struct UpdateRagdollConstraints
    {
        UpdateRagdollConstraints() : bSuccess(false) {}

        BSContainer::ForEachResult operator()(const BSTSmartPointer<BShkbAnimationGraph>&) const;

        bool bSuccess;
    };
}

// src: PDB 1.10.155 (member template ForEachEquippedItem and its parameters)
struct ReleaseMuzzleFlashFunctor
{
    ReleaseMuzzleFlashFunctor(bool& abReleased) : bReleased(abReleased) {}

    BSContainer::ForEachResult operator()(const EquippedItem&) const;

    bool& bReleased;
};

// src: PDB 1.10.155 (member spPenetrationDetectUtil at its offset; the size, 0x4C0)
struct MiddleHighProcessData
{
    uint8_t unknown000[0x3E8];
    BSTSmartPointer<bhkRagdollPenetrationUtil> spPenetrationDetectUtil;
    uint8_t unknown3F0[0x4C0 - 0x3F0];
};

struct MiddleLowProcessData;
struct HighProcessData;

// src: PDB 1.10.155 (members pMiddleLow, pMiddleHigh and pHigh, DoKnockExplosion, ComputeLastTimeProcessed
// and the member template ForEachEquippedItem with their parameters; the size, 0xE8)

class AIProcessX
{
public:
    void DoKnockExplosion(ActorX* apActor, const NiPoint3& aSourceLocation, float afMagnitude);
    void ComputeLastTimeProcessed();
    BSFaceGenAnimationData* GetFaceAnimationData(ActorX& arActor);

    template <class Filter>
    BSContainer::ForEachResult ForEachEquippedItem(unsigned char aeFormType, const Filter& arFunctor) const;

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
    uint8_t unknown018[0xE8 - 0x18];
};

// src: PDB 1.10.155 (member bDead at its offset, SetDead and its parameters; the size, 0x2E8)
// src: PDB 1.10.155 (struct hknpBodyId: the member, the size 0x4)
struct hknpBodyId
{
    unsigned int m_serialAndIndex;
};

// src: PDB 1.10.155 (hknpMaterialId is a handle over unsigned short, the size 0x2)
typedef unsigned short hknpMaterialId;

// src: PDB 1.10.155 (struct hknpCollisionQueryType and its enumeration)
struct hknpCollisionQueryType
{
    enum Enum
    {
        UNDEFINED = 0,
        RAY_CAST = 1,
        SHAPE_CAST = 2,
        POINT_QUERY = 3,
        GET_CLOSEST_POINTS = 4,
        QUERY_AABB = 5
    };
};

// src: PDB 1.10.155 (struct hknpCollisionResult: its nested BodyInfo, the members in their order and
// the size 0x60, and its constructor)
struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        unsigned int m_shapeKey;
        unsigned int m_shapeCollisionFilterInfo;
        unsigned __int64 m_shapeUserData;
    };

    // Q14: the query type set first (it decides the array constructor's element pointer), the rest in member order
    hknpCollisionResult()
    {
        m_queryType = hknpCollisionQueryType::UNDEFINED;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
        m_queryBodyInfo.m_bodyId.m_serialAndIndex = 0x7fffffff;
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_queryBodyInfo.m_shapeMaterialId = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_bodyId.m_serialAndIndex = 0x7fffffff;
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_shapeMaterialId = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_hitResult = 0;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    uint8_t unknown024[4];
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    hkPadSpu<unsigned int> m_hitResult;
};

class hknpCollisionFilter;
class hknpBody;

// src: PDB 1.10.155 (struct hknpQueryFilterData: its members in their order, the size 0x10)
struct hknpQueryFilterData
{
    hknpQueryFilterData() : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<unsigned __int64> m_userData;
};

// src: PDB 1.10.155 (struct hknpCollisionQuery: its members in their order, the size 0x20)
struct hknpCollisionQuery
{
    // Q14: filter and level of detail assigned in the body, after the filter data member is built
    hknpCollisionQuery() { m_filter = 0; m_levelOfDetail = 0; }
    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
    uint8_t unknown019[0x20 - 0x19];
};

// src: Havok 2014.1.0 SDK, Geometry/Internal/Types/hkcdRayX.h (its data members and setEndPoints)
struct hkcdRayX
{
    // Q14: forced inline as the SDK declares it (HK_FORCE_INLINE setEndPoints, hkcdRayX.h)
    __forceinline void setEndPoints(const hkVector4f& aStart, const hkVector4f& aEnd, const hkSimdFloat32& aFraction)
    {
        hkVector4f vDirection;
        vDirection.setSub(aEnd, aStart);
        hkVector4f vDirectionV;
        vDirectionV.setXYZ_W(vDirection, aFraction);
        vDirectionV.zeroIfTrue(vDirectionV.equalZero());
        hkVector4f vInvDirection;
        vInvDirection.setReciprocal<HK_ACC_MID, HK_DIV_SET_MAX>(vDirectionV);
        vInvDirection.setInt24W(static_cast<int>(vDirectionV.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
        m_direction = vDirectionV;
        m_invDirection = vInvDirection;
        m_origin = aStart;
    }

    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

// src: PDB 1.10.155 (struct hknpShapeCastQuery: its base, the members in their order, the size 0x80)
struct hknpShapeCastQuery : public hknpCollisionQuery
{
    hknpShapeCastQuery()
        : m_shape(0), m_body(0)
    {
        m_accuracy = 0.001f;
        m_startTolerance = 0.0f;
        m_hitTolerance = 0.0f;
    }

    hknpShapeCastQuery(const hknpShape* apShape, const hkVector4f& aStart, const hkVector4f& aEnd)
        : m_shape(apShape)
    {
        m_ray.setEndPoints(aStart, aEnd, hkSimdFloat32(1.0f));
        m_accuracy = 0.001f;
        m_startTolerance = 0.0f;
        m_hitTolerance = 0.0f;
        m_body = 0;
    }

    hkPadSpu<const hknpShape*> m_shape;
    uint8_t unknown028[8];
    hkcdRayX m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    uint8_t unknown06C[4];
    hkPadSpu<const hknpBody*> m_body;
    uint8_t unknown078[8];
};

extern const __m128 DAT_143828670;

// src: PDB 1.10.155 (class hknpCollisionQueryCollector: its base, the members in their order, the
// virtual functions and its constructor)
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    // Q14: forced inline as the SDK declares them (HK_DECLARE_CLASS_ALLOCATOR expands to HK_FORCE_INLINE operators)
    __forceinline void* __cdecl operator new(hk_size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes)); }
    __forceinline void __cdecl operator delete(void* p, hk_size_t) { if (p) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hknpCollisionQueryCollector)); } }
    __forceinline void* __cdecl operator new(hk_size_t, void* p) { return p; }
    __forceinline void __cdecl operator delete(void*, void*) {}

    hknpCollisionQueryCollector() : m_hints(0), m_earlyOutThreshold()
    {
        m_earlyOutThreshold.m_real = DAT_143828670;
    }

    virtual ~hknpCollisionQueryCollector() {}
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& arResult) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    int m_hints;
    unsigned char unknown00c[4];
    hkSimdFloat32 m_earlyOutThreshold;
};

// src: PDB 1.10.155 (class hknpAllHitsCollector: its base, the hits array and its constructor)
class hknpAllHitsCollector : public hknpCollisionQueryCollector
{
public:
    // Q14: forced inline as the SDK declares them (HK_DECLARE_CLASS_ALLOCATOR and the HK_FORCE_INLINE constructor and
    // destructor in hknpAllHitsCollector.h)
    __forceinline void __cdecl operator delete(void* p, hk_size_t) { if (p) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hknpAllHitsCollector)); } }
    __forceinline hknpAllHitsCollector() { reset(); }
    __forceinline virtual ~hknpAllHitsCollector() { reset(); }
    virtual void reset() { m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>(); m_hits.clear(); }
    virtual void addHit(const hknpCollisionResult& arResult);
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;
    void sortHits();

    hkInplaceArray<hknpCollisionResult, 10, hkContainerHeapAllocator> m_hits;
};

// src: PDB 1.10.155 (members spWorldNP at its offset, in hknpBSWorld; hknpBSWorld is not the world the cast runs on)
extern const float DAT_145ac7990;
extern const float DAT_1437950ac;

namespace
{
    void DoGetUpAction(ActorX& arActor);
}

namespace
{
    // Q14: the game-to-Havok point conversion as a small helper of our own (point taken by value, each lane scaled, w zero)
    inline void SetHavokPoint(hkVector4f& arVector, NiPoint3 arPoint)
    {
        arVector(0) = arPoint.x * DAT_145ac7990;
        arVector(1) = arPoint.y * DAT_145ac7990;
        arVector(2) = arPoint.z * DAT_145ac7990;
        arVector(3) = 0.0f;
    }
}

extern void FUN_140d7a080(ActorX* self);
extern NiAVObject* FUN_140405e50(TESObjectREFRX* self);
extern bool FUN_140d78770(const ActorX* self);
extern BSFaceGenAnimationData* FUN_140e703c0(AIProcessX* self, ActorX& arActor);
extern bhkCharacterController* FUN_140d73a00(const ActorX* self);
extern void FUN_140d703b0(const ActorX* self, NiPoint3A* pResult);
extern float FUN_140d866a0(const ActorX* self);
extern bool FUN_140d86f00(const ActorX* self, const NiPoint3& arPoint, TESObjectCELL* apCell, float afDepth);
extern void FUN_140e86640(ActorX& arActor);

// `anonymous namespace'::DoGetUp (src: PC_PDB_2019 0x140e86810, function, parameter and local names)
namespace
{
    void DoGetUp(ActorX& arActor, bool abUsingGraphRagdoll)
    {
        FUN_140d7a080(&arActor);
        int iGetUpType = 1;
        bhkWorld* pWorld = arActor.pParentCell ? arActor.pParentCell->GetbhkWorld() : 0;
        {
            bhkWorldLock worldLock(pWorld, bhkWorldLock::kWrite);
            bhkUtilFunctions::DetachCollisionObjects(FUN_140405e50(&arActor), bhkUtilFunctions::DetachCollisionObjectsMassMode::KEEP_CURRENT_MASS);
            RagdollSystemUtils::RestoreOriginalMassInRagdollFunctor restoreOriginalMassInRagdollFunc;
            BSTSmartPointer<BSAnimationGraphManager> spManager;
            if (arActor.GetAnimationGraphManager(spManager))
                spManager->ForEachAnimationGraph(restoreOriginalMassInRagdollFunc);
        }
        {
            RagdollSystemUtils::UpdateRagdollConstraints updateRagdollConstraintsFunc;
            BSTSmartPointer<BSAnimationGraphManager> spManager;
            if (arActor.GetAnimationGraphManager(spManager))
                spManager->ForEachAnimationGraph(updateRagdollConstraintsFunc);
        }
        if (arActor.IsDead(true))
            return;
        if (FUN_140d78770(&arActor))
            return;
        BSFaceGenAnimationData* pFaceData = FUN_140e703c0(arActor.pCurrentProcess, arActor);
        if (pFaceData && pFaceData->bDead)
            pFaceData->SetDead(false, false);
        bhkCharacterController* pController = FUN_140d73a00(&arActor);
        if (pController && arActor.m_uFlags.GetBit(18))
        {
            TESObjectCELL* pCell = arActor.pParentCell;
            bhkWorld* pHavokWorld = pCell ? pCell->GetbhkWorld() : 0;
            // Q14: the engine's NiPoint3A is a 16-byte aligned type; the shared header does not carry the alignment
            __declspec(align(16)) NiPoint3A actorPos;
            FUN_140d703b0(&arActor, &actorPos);
            NiPoint3 castTo = actorPos;
            NiPoint3 castFrom = actorPos;  // Q14: the raised cast origin as its own copy (the PDB names no such local)
            castFrom.z += FUN_140d866a0(&arActor) * 0.5f;
            if (FUN_140d86f00(&arActor, castTo, pCell, 0.875f))
                iGetUpType = 2;
            else if (pHavokWorld && pHavokWorld->spWorldNP && pController->GetShape())
            {
                hknpAllHitsCollector collector;
                hkVector4f start;
                SetHavokPoint(start, castFrom);
                hkVector4f end;
                SetHavokPoint(end, castTo);
                hknpShapeCastQuery query;
                query.m_shape = pController->GetShape();
                query.m_ray.setEndPoints(start, end, hkSimdFloat32(1.0f));
                query.m_filterData.m_collisionFilterInfo = pController->GetCollisionFilterInfo().uiFilter;
                query.m_filter = pHavokWorld->spWorldNP->getCollisionFilter();
                {
                    bhkWorldLock worldLock(pHavokWorld, bhkWorldLock::kRead);
                    hkRotationf rot = hkRotationf::getIdentity();
                    pHavokWorld->spWorldNP->castShape(query, rot, &collector, 0);
                }
                NiPoint3 groundPos;
                bool bFoundGoodPos = false;
                // Q14: the hit walk nested under the hit test
                if (collector.m_hits.getSize() != 0)
                {
                    collector.sortHits();
                    for (int iHit = 0; iHit < collector.m_hits.getSize();  ++iHit )
                    {
                        if (bFoundGoodPos)
                            break;
                        COL_LAYER eLayer = static_cast<COL_LAYER>(collector.m_hits[iHit].m_hitBodyInfo.m_shapeCollisionFilterInfo & 0x7f);
                        bhkCharacterController::CheckGoodType checkGoodType;
                        bFoundGoodPos = bhkCharacterController::CheckLayerForGoodPos(eLayer, checkGoodType);
                        if (bFoundGoodPos)
                        {
                            float fx = collector.m_hits[iHit].m_position.getComponent(0).getReal();
                            groundPos.x = fx * DAT_1437950ac;
                            float fy = collector.m_hits[iHit].m_position.getComponent(1).getReal();
                            groundPos.y = fy * DAT_1437950ac;
                            float fz = collector.m_hits[iHit].m_position.getComponent(2).getReal();
                            groundPos.z = fz * DAT_1437950ac;
                        }
                    }
                }
                if (!bFoundGoodPos || FUN_140d86f00(&arActor, groundPos, pCell, 0.875f))
                    iGetUpType = 2;
            }
        }
        if (pController)
            pController->fFallStartHeight = 0.0f;
        if (abUsingGraphRagdoll)
        {
            arActor.FUN_14081d3f0(DAT_1458d5248, iGetUpType);
            FUN_140e86640(arActor);
        }
        arActor.SetKnockState(KNOCK_STATE_QUEUED);
    }
}
}   // namespace f4m_140e86810
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
