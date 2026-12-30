// Functions of game/ai/combat/Explosion in the original source (src: PDB 1.10.155).
#define BSSIMPLELIST_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BaseFormComponent.h"
#include "BSSoundHandle.h"
#include "NiTransform.h"
#include "BSSimpleList.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPointer.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiPoint4.h"
#include "hkPlanarPrelude.h"
#include <DirectXMath.h>
#include <intrin.h>
#include <new>
#include "BSTArray_inst.h"
#include "BSPointerHandle.h"
#include "Setting.h"
#include "shared/BGSPreloadable.h"

// @f4 0x140faa9c0  game/ai/combat/Explosion.cpp:426
#pragma push_macro("BSSIMPLELIST_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
namespace ns_Explosion_ctor_SpawnExplosionData {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#define BSSIMPLELIST_SPECIAL_MEMBERS

class TESObjectREFR;
class TESBoundObject;
class TESObjectCELL;
class Actor;
class Projectile;
class TESObjectWEAP;
class TESAmmo;
class MagicItem;
class EffectItem;
class MagicCaster;
class NiNode;
class NiLight;
class ActorCause;
class CombatController;
class TBO_InstanceData;
class ExtraDataList;
class TESFileArray;
class BGSSoundDescriptorForm;
class BGSImpactDataSet;
class TESObjectLIGH;
class BGSProjectile;
class EnchantmentItem;
class TESImageSpaceModifier;

class NiRefObject
{
  public:
    virtual ~NiRefObject();
    virtual void DeleteThis() const;
    mutable unsigned int refCount;
    void IncRefCount() const
    {
        _InterlockedIncrement(reinterpret_cast<long *>(&refCount));
    }
    void DecRefCount() const
    {
        if (_InterlockedDecrement(reinterpret_cast<long *>(&refCount)) == 0)
            DeleteThis();
    }
};
class __declspec(novtable) BSHandleRefObject : public NiRefObject
{
  public:
    virtual ~BSHandleRefObject();
    void DecRefCount() const
    {
        if ((_InterlockedDecrement(reinterpret_cast<long *>(&refCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TBO_InstanceData
{
  public:
    virtual ~TBO_InstanceData();
    mutable unsigned int refCount;
};
class ActorCause : public NiRefObject
{
};
class NiLight : public NiRefObject
{
};
class BSTSmartPointerGamebryoRefCount
{
};
template <class T, class Policy = BSTSmartPointerGamebryoRefCount> class BSTSmartPointer
{
  public:
    T *ptr;
    BSTSmartPointer() : ptr(0)
    {
    }
    ~BSTSmartPointer()
    {
        T *p = ptr;
        if (p && _InterlockedDecrement(reinterpret_cast<long *>(&p->refCount)) == 0)
            delete p;
    }
};
extern "C" void BSTArrayBase_ctor(BSTArrayBase *);
template <unsigned int Bytes> class BSTSmallArrayHeapAllocator
{
  public:
    unsigned int capacityAndFlags;
    union Storage {
        void *heap;
        unsigned char local[Bytes];
    } storage;
    BSTSmallArrayHeapAllocator() : capacityAndFlags(0x80000000u)
    {
    }
};
template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase
{
};
template <class T, unsigned int Bytes>
class BSTArray<T, BSTSmallArrayHeapAllocator<Bytes>> : public BSTSmallArrayHeapAllocator<Bytes>, public BSTArrayBase
{
  public:
    BSTArray()
    {
        BSTArrayBase_ctor(static_cast<BSTArrayBase *>(this));
    }
};
template <class T, unsigned int N> class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N>>
{
};
template <class T> class __declspec(novtable) BSTEventSink
{
  public:
    virtual ~BSTEventSink();
};
template <class T> class BSTEventSource
{
  public:
    BSSpinLock lock;
    BSTArray<BSTEventSink<T> *> sinks;
    BSTArray<BSTEventSink<T> *> pendingRegisters;
    BSTArray<BSTEventSink<T> *> pendingUnregisters;
    bool notifying;
};
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent
{
struct Event;
}
namespace ActorValueEvents
{
class ActorValueChangedEvent;
}
class __declspec(novtable) IAnimationGraphManagerHolder
{
  public:
    virtual ~IAnimationGraphManagerHolder();
};

extern TESObjectREFR *TESObjectREFR_pPlayerRefr;
extern void *BSTSingletonSDMBase_pinstanceS_VATS;
class NiMatrix3
{
  public:
    NiPoint4 m_pEntry[3];
    NiMatrix3()
    {
    }
    NiMatrix3(const __m128 &a, const __m128 &b, const __m128 &c)
    {
        _mm_store_ps(m_pEntry[0].m_pt, a);
        _mm_store_ps(m_pEntry[1].m_pt, b);
        _mm_store_ps(m_pEntry[2].m_pt, c);
    }
    NiMatrix3(const DirectX::XMMATRIX &m)
    {
        _mm_store_ps(m_pEntry[0].m_pt, m.r[0]);
        _mm_store_ps(m_pEntry[1].m_pt, m.r[1]);
        _mm_store_ps(m_pEntry[2].m_pt, m.r[2]);
    }
    static __forceinline __m128 TransformCol0(const float* pCol, __m128 r0, __m128 r1, __m128 r2)
    {
        __m128 V = _mm_load_ps(pCol);
        __m128 s0 = _mm_shuffle_ps(V, V, 0);
        __m128 vResult = _mm_mul_ps(TESObjectREFR_pPlayerRefr ? s0 : s0, r0);
        __m128 vTemp = _mm_shuffle_ps(V, V, 0x55);
        vTemp = _mm_mul_ps(vTemp, r1);
        vResult = _mm_add_ps(vTemp, vResult);
        vTemp = _mm_shuffle_ps(V, V, 0xaa);
        vTemp = _mm_mul_ps(vTemp, r2);
        vResult = _mm_add_ps(vResult, vTemp);
        return vResult;
    }
    static __forceinline __m128 TransformCol(const float* pCol, __m128 r0, __m128 r1, __m128 r2)
    {
        __m128 V = _mm_load_ps(pCol);
        __m128 vResult = _mm_shuffle_ps(V, V, 0);
        vResult = _mm_mul_ps(vResult, r0);
        __m128 vTemp = _mm_shuffle_ps(V, V, 0x55);
        vTemp = _mm_mul_ps(vTemp, r1);
        vResult = _mm_add_ps(vTemp, vResult);
        vTemp = _mm_shuffle_ps(V, V, 0xaa);
        vTemp = _mm_mul_ps(vTemp, r2);
        vResult = _mm_add_ps(vResult, vTemp);
        return vResult;
    }
    NiMatrix3 operator*(const NiMatrix3 &other) const
    {
        __m128 r0 = _mm_load_ps(m_pEntry[0].m_pt);
        __m128 r1 = _mm_load_ps(m_pEntry[1].m_pt);
        __m128 r2 = _mm_load_ps(m_pEntry[2].m_pt);
        NiMatrix3 res;
        __m128 o0 = TransformCol0(other.m_pEntry[0].m_pt, r0, r1, r2);
        __m128 o1 = TransformCol(other.m_pEntry[1].m_pt, r0, r1, r2);
        _mm_store_ps(res.m_pEntry[0].m_pt, o0);
        _mm_store_ps(res.m_pEntry[1].m_pt, o1);
        _mm_store_ps(res.m_pEntry[2].m_pt, TransformCol(other.m_pEntry[2].m_pt, r0, r1, r2));
        return res;
    }
    void SetFromXM(const DirectX::XMMATRIX& m)
    {
        _mm_store_ps(m_pEntry[0].m_pt, m.r[0]);
        _mm_store_ps(m_pEntry[1].m_pt, m.r[1]);
        _mm_store_ps(m_pEntry[2].m_pt, m.r[2]);
    }
    void MakeXRotation(float angle) { SetFromXM(DirectX::XMMatrixRotationX(-angle)); }
    void MakeYRotation(float angle) { SetFromXM(DirectX::XMMatrixRotationY(-angle)); }
    void MakeZRotation(float angle) { SetFromXM(DirectX::XMMatrixRotationZ(-angle)); }
    void FromEulerAnglesZXY(float, float, float);
    bool ToEulerAnglesZXY(float &, float &, float &) const;
};
struct __declspec(align(16)) OBJ_REFR
{
    NiPoint3A angle;
    NiPoint3A location;
    TESBoundObject *objectReference;
};
struct TESFileContainer
{
    TESFileArray *array;
};
class __declspec(novtable) TESForm
{
  public:
    virtual ~TESForm();
    virtual void reservedVirtual1();
    virtual void reservedVirtual2();
    virtual void reservedVirtual3();
    virtual void reservedVirtual4();
    virtual void reservedVirtual5();
    virtual void reservedVirtual6();
    virtual void reservedVirtual7();
    virtual void reservedVirtual8();
    virtual void reservedVirtual9();
    virtual void reservedVirtual10();
    virtual void reservedVirtual11();
    virtual void reservedVirtual12();
    virtual void reservedVirtual13();
    virtual void reservedVirtual14();
    virtual void reservedVirtual15();
    virtual void reservedVirtual16();
    virtual void reservedVirtual17();
    virtual void reservedVirtual18();
    virtual void reservedVirtual19();
    virtual void reservedVirtual20();
    virtual void reservedVirtual21();
    virtual void reservedVirtual22();
    virtual void reservedVirtual23();
    virtual void reservedVirtual24();
    virtual void reservedVirtual25();
    virtual void reservedVirtual26();
    virtual void reservedVirtual27();
    virtual void reservedVirtual28();
    virtual void reservedVirtual29();
    virtual void reservedVirtual30();
    virtual void reservedVirtual31();
    virtual void reservedVirtual32();
    virtual void reservedVirtual33();
    virtual void reservedVirtual34();
    virtual void reservedVirtual35();
    virtual void reservedVirtual36();
    virtual void reservedVirtual37();
    virtual void reservedVirtual38();
    virtual void reservedVirtual39();
    virtual void reservedVirtual40();
    virtual void reservedVirtual41();
    virtual void reservedVirtual42();
    virtual void reservedVirtual43();
    virtual void reservedVirtual44();
    virtual void reservedVirtual45();
    virtual void reservedVirtual46();
    virtual void reservedVirtual47();
    virtual void reservedVirtual48();
    virtual void reservedVirtual49();
    virtual void reservedVirtual50();
    virtual void reservedVirtual51();
    virtual void reservedVirtual52();
    virtual void reservedVirtual53();
    virtual void reservedVirtual54();
    virtual void reservedVirtual55();
    virtual void reservedVirtual56();
    virtual void reservedVirtual57();
    virtual void reservedVirtual58();
    virtual void reservedVirtual59();
    virtual void reservedVirtual60();
    virtual void reservedVirtual61();
    virtual void reservedVirtual62();
    virtual void reservedVirtual63();
    virtual void reservedVirtual64();
    virtual void reservedVirtual65();
    virtual void reservedVirtual66();
    virtual void reservedVirtual67();
    virtual void reservedVirtual68();
    virtual void reservedVirtual69();
    virtual void reservedVirtual70();
    virtual void reservedVirtual71();
    virtual void reservedVirtual72();
    virtual void reservedVirtual73();
    TESFileContainer sourceFiles;
    unsigned int formFlags, formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
    template <class T> T *As()
    {
        return formType == T::FORM_TYPE ? static_cast<T *>(this) : 0;
    }
};
class LOADED_REF_DATA;
class BGSInventoryList;
class __declspec(novtable) TESObjectREFR : public TESForm,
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
    TESObjectREFR();
    virtual ~TESObjectREFR();
    virtual void reservedVirtual74();
    virtual void reservedVirtual75();
    virtual void reservedVirtual76();
    virtual void reservedVirtual77();
    virtual void reservedVirtual78();
    virtual void reservedVirtual79();
    virtual void reservedVirtual80();
    virtual void reservedVirtual81();
    virtual void reservedVirtual82();
    virtual void reservedVirtual83();
    virtual void reservedVirtual84();
    virtual void reservedVirtual85();
    virtual void reservedVirtual86();
    virtual void reservedVirtual87();
    virtual void reservedVirtual88();
    virtual void reservedVirtual89();
    virtual void reservedVirtual90();
    virtual void reservedVirtual91();
    virtual void reservedVirtual92();
    virtual void reservedVirtual93();
    virtual void reservedVirtual94();
    virtual void reservedVirtual95();
    virtual void reservedVirtual96();
    virtual void reservedVirtual97();
    virtual void reservedVirtual98();
    virtual void reservedVirtual99();
    virtual void reservedVirtual100();
    virtual void reservedVirtual101();
    virtual void reservedVirtual102();
    virtual void reservedVirtual103();
    virtual void reservedVirtual104();
    virtual void reservedVirtual105();
    virtual void reservedVirtual106();
    virtual void reservedVirtual107();
    virtual void reservedVirtual108();
    virtual void reservedVirtual109();
    virtual void reservedVirtual110();
    virtual void reservedVirtual111();
    virtual void reservedVirtual112();
    virtual void reservedVirtual113();
    virtual void reservedVirtual114();
    virtual void reservedVirtual115();
    virtual void reservedVirtual116();
    virtual void reservedVirtual117();
    virtual void reservedVirtual118();
    virtual void reservedVirtual119();
    virtual void reservedVirtual120();
    virtual void reservedVirtual121();
    virtual void reservedVirtual122();
    virtual void reservedVirtual123();
    virtual void reservedVirtual124();
    virtual void reservedVirtual125();
    virtual void reservedVirtual126();
    virtual void reservedVirtual127();
    virtual void reservedVirtual128();
    virtual void reservedVirtual129();
    virtual void reservedVirtual130();
    virtual void reservedVirtual131();
    virtual void reservedVirtual132();
    virtual void reservedVirtual133();
    virtual void reservedVirtual134();
    virtual void reservedVirtual135();
    virtual void reservedVirtual136();
    virtual void reservedVirtual137();
    virtual void reservedVirtual138();
    virtual void reservedVirtual139();
    virtual void reservedVirtual140();
    virtual void reservedVirtual141();
    virtual void reservedVirtual142();
    virtual void reservedVirtual143();
    virtual void reservedVirtual144();
    virtual void reservedVirtual145();
    virtual void reservedVirtual146();
    virtual void reservedVirtual147();
    virtual void reservedVirtual148();
    virtual void reservedVirtual149();
    virtual void reservedVirtual150();
    virtual void reservedVirtual151();
    virtual void reservedVirtual152();
    virtual void reservedVirtual153();
    virtual void reservedVirtual154();
    virtual void reservedVirtual155();
    virtual void reservedVirtual156();
    virtual void reservedVirtual157();
    virtual void reservedVirtual158();
    virtual void reservedVirtual159();
    virtual void reservedVirtual160();
    virtual void reservedVirtual161();
    virtual void reservedVirtual162();
    virtual void reservedVirtual163();
    virtual void reservedVirtual164();
    virtual void reservedVirtual165();
    virtual void reservedVirtual166();
    virtual void reservedVirtual167();
    virtual void reservedVirtual168();
    virtual void reservedVirtual169();
    virtual void SetObjectReference(TESBoundObject *);
    virtual void reservedVirtual171();
    virtual void reservedVirtual172();
    virtual void reservedVirtual173();
    virtual void reservedVirtual174();
    virtual void reservedVirtual175();
    virtual void reservedVirtual176();
    virtual void reservedVirtual177();
    virtual void reservedVirtual178();
    virtual void reservedVirtual179();
    virtual void reservedVirtual180();
    virtual void reservedVirtual181();
    virtual Projectile *IsProjectile();
    virtual void reservedVirtual183();
    virtual void reservedVirtual184();
    virtual void reservedVirtual185();
    virtual void reservedVirtual186();
    virtual void reservedVirtual187();
    virtual void reservedVirtual188();
    virtual void reservedVirtual189();
    virtual void reservedVirtual190();
    virtual void reservedVirtual191();
    virtual void reservedVirtual192();
    virtual void reservedVirtual193();
    virtual void reservedVirtual194();
    virtual void reservedVirtual195();
    virtual void reservedVirtual196();
    virtual void reservedVirtual197();
    TESObjectCELL *parentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* loadedData;
    BGSInventoryList* inventoryList;
    BSTSmartPointer<ExtraDataList> extraList;
    unsigned short refScale;
    signed char modelState;
    bool predestroyed;
    void SetLocationOnReference(const NiPoint3 &);
    void SetOrientation(const NiMatrix3 &);
};
class Actor : public TESObjectREFR
{
  public:
    enum
    {
        FORM_TYPE = 0x41
    };
};
class TESObjectCELL
{
  public:
    void AddReference(TESObjectREFR *, bool);
};
class TESObject : public TESForm
{
};
struct BOUND_DATA
{
    short min[3], max[3];
};
namespace BGSMod
{
namespace Template
{
class Items : public BaseFormComponent
{
  public:
    BSTArray<void *> items;
};
} // namespace Template
} // namespace BGSMod
class BGSTransform;
class BGSPreviewTransform : public BaseFormComponent
{
  public:
    BGSTransform* transform;
};
class BGSSoundTagComponent : public BaseFormComponent
{
};
class TESBoundObject : public TESObject
{
  public:
    BOUND_DATA boundData;
    BGSMod::Template::Items objectTemplate;
    BGSPreviewTransform previewTransform;
    BGSSoundTagComponent soundTagComponent;
};
class TESObjectWEAP : public TESBoundObject
{
};
class TESFullName : public BaseFormComponent
{
  public:
    const char *fullName;
};
class TESModel : public BaseFormComponent
{
  public:
    const char *model;
    void *textures;
    void *materials;
    unsigned int *addons;
    signed char numTextures, numTexturesSRGB, numAddons, numMaterials;
    unsigned char modelFlags;
};
class TESEnchantableForm : public BaseFormComponent
{
  public:
    EnchantmentItem *formEnchanting;
    short castingType;
    unsigned short amountOfEnchantment;
};
class TESImageSpaceModifiableForm : public BaseFormComponent
{
  public:
    TESImageSpaceModifier *formImageSpaceModifying;
};
class BGSExplosionData
{
  public:
    TESObjectLIGH *light;
    BGSSoundDescriptorForm *sound01, *sound02;
    BGSImpactDataSet *impactDataSet;
    TESBoundObject *impactPlacedObject;
    BGSProjectile *spawnProjectile;
    NiPoint3 projectileVector;
    float projectileSpread;
    unsigned int projectileCount;
    float force, damage, innerRadius, outerRadius, imageSpaceRadius, verticalOffsetMult;
    struct {
        unsigned int bPad0 : 1;
        unsigned int bAlwaysUseWorldOrientation : 1;
        unsigned int bPad2_5 : 4;
        unsigned int bIgnoreImageSpaceSwap : 1;
    } flags;
    bool IsAlwaysUseWorldOrientation() const { return flags.bAlwaysUseWorldOrientation; }
    bool IsIgnoreImageSpaceSwap() const { return flags.bIgnoreImageSpaceSwap; }
    int soundLevel;
    float placedObjectFadeDelay;
    int staggerMagnitude;
};
class BGSExplosion : public TESBoundObject,
                     public TESFullName,
                     public TESModel,
                     public TESEnchantableForm,
                     public BGSPreloadable,
                     public TESImageSpaceModifiableForm
{
  public:
    BGSExplosionData data;
};
class BGSObjectInstance
{
  public:
    TESForm *object;
    BSTSmartPointer<TBO_InstanceData> instanceData;
    BGSObjectInstance(TESForm *, TBO_InstanceData *);
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance
{
  public:
    BGSObjectInstanceT(T *object = 0, TBO_InstanceData *instance = 0) : BGSObjectInstance(object, instance)
    {
    }
};
template <unsigned int IndexBits, unsigned int AgeBits> class BSUntypedPointerHandle
{
  public:
    unsigned int handle;
    BSUntypedPointerHandle() : handle(0)
    {
    }
    BSUntypedPointerHandle(unsigned int value) : handle(value)
    {
    }
};
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface;
template <class T, class Handle = BSUntypedPointerHandle<21, 5>> class BSPointerHandle
{
  public:
    Handle m_handle;
    BSPointerHandle()
    {
    }
    BSPointerHandle(unsigned int value) : m_handle(value)
    {
    }
    BSPointerHandle(T *ref);
    unsigned int get_handle() const
    {
        return m_handle.handle;
    }
    BSPointerHandle &operator=(T *ref);
};
extern unsigned int BSUntypedPointerHandle_21_5_hNull;
template <class T, class Manager> class BSPointerHandleManagerInterface
{
  public:
    static BSPointerHandle<T> CreateHandle(T *);
    static inline BSPointerHandle<T> GetHandle(T *ref)
    {
        if (ref && (ref->refCount & 0x3ff) == 0)
            return BSPointerHandle<T>(BSUntypedPointerHandle_21_5_hNull);
        return CreateHandle(ref);
    }
};
template <class T, class Handle>
BSPointerHandle<T, Handle>::BSPointerHandle(T *ref)
    : m_handle(BSPointerHandleManagerInterface<T, HandleManager>::GetHandle(ref).get_handle())
{
}
template <class T, class Handle> BSPointerHandle<T, Handle> &BSPointerHandle<T, Handle>::operator=(T *ref)
{
    m_handle.handle = BSPointerHandleManagerInterface<T, HandleManager>::GetHandle(ref).get_handle();
    return *this;
}
class AlchemyItem;
class ProjectileLaunchData
{
  public:
    NiPoint3 origin, contactNormal;
    BGSProjectile *projectileBase;
    TESObjectREFR *shooter;
    CombatController *shooterCombatController;
    BGSObjectInstanceT<TESObjectWEAP> fromWeapon;
    TESAmmo *fromAmmo;
    unsigned int equipIndex;
    float zAngle, xAngle, yAngle;
    TESObjectREFR *homingTarget;
    TESObjectCELL *parentCell;
    MagicItem *spell;
    int castingSource;
    AlchemyItem* poison;
    int area;
    float power, scale, coneOfFireRadiusMult;
    int targetLimb;
    bool alwaysHit, noDamageOutsideCombat, autoAim, useOrigin, deferInitialization, tracer, forceConeOfFire,
        intentionalMiss, allow3D, penetrates, ignoreNearCollisions;
    ProjectileLaunchData();
};
class EffectSetting;
class BSMagicShaderParticles;
class NiAVObject;
class Projectile : public TESObjectREFR
{
  public:
    struct ImpactData;
    BSTArray<ImpactData> impacts;
    NiTransform followOffset;
    NiPointer<NiRefObject> collisionObject;
    NiPointer<TESObjectREFR> droppedRefr;
    NiPoint3 movementDirection, velocity;
    NiPointer<NiLight> light;
    NiPointer<ActorCause> actorCause;
    BSPointerHandle<TESObjectREFR> shooter, desiredTarget;
    BSSoundHandle sndHandle, sndCountdown;
    BGSExplosion *explosion;
    MagicItem *spell;
    int castingSource;
    EffectSetting* avEffect;
    NiPointer<NiRefObject> projectileDBFiles;
    void *muzzleFlashDBHandle;
    NiPointer<NiRefObject> muzzleFlashArt;
    BSMagicShaderParticles* particles;
    int targetLimb;
    NiPointer<NiRefObject> targetLimbObj;
    NiAVObject* clonePoolKey;
    float power, speedMult, range, age, damage, alpha, explosionTimer, blinkTimer;
    BGSObjectInstanceT<TESObjectWEAP> weaponSource;
    TESAmmo *ammoSource;
    unsigned int equipIndex;
    float distanceMoved, movementDelta, scale;
    struct {
        unsigned __int64 bPad0_36 : 37;
        unsigned __int64 bBit37 : 1;
    } flags;
    bool QFlag37() const { return flags.bBit37; }
    bool artRequested, animationsLoaded;
    static BSPointerHandle<Projectile> Launch(const ProjectileLaunchData &);
};
class EffectItem
{
  public:
    int GetArea() const;
    bool IsHostile();
};
class __declspec(novtable) BSExtraData
{
  public:
    virtual ~BSExtraData();
    BSExtraData *next;
    unsigned short flags;
    unsigned char type;
    static void *operator new(size_t n)
    {
        return MemoryManager::Instance().Allocate(n, 0, false);
    }
    static void operator delete(void *);
};
class __declspec(novtable) MagicCaster
{
  public:
    virtual ~MagicCaster();
    BSTArray<BSSoundHandle> sounds;
    BSPointerHandle<TESObjectREFR> desiredTarget;
    MagicItem *currentSpell;
    unsigned int state;
    float castingTimer, currentSpellCost, magnitudeOverride, nextTargetUpdate, projectileTimer;
};
class __declspec(novtable) ExtraMagicCaster : public BSExtraData, public MagicCaster
{
  public:
    ExtraMagicCaster();
    virtual ~ExtraMagicCaster();
};
class NonActorMagicCaster : public ExtraMagicCaster
{
  public:
    TESObjectREFR *ref;
    BSPointerHandle<Actor> blameActor;
    NonActorMagicCaster(TESObjectREFR *owner) : ref(owner)
    {
    }
    virtual ~NonActorMagicCaster();
};
class hknpBodyId
{
  public:
    unsigned int m_value;
};
class hknpMaterialId
{
  public:
    unsigned short m_value;
};
class CFilter
{
  public:
    unsigned int value;
};
class hknpCollisionResult
{
  public:
    class BodyInfo
    {
      public:
        hknpBodyId bodyId;
        hknpMaterialId shapeMaterialId;
        hkPadSpu<unsigned int> shapeKey;
        hkPadSpu<CFilter> shapeCollisionFilterInfo;
        hkPadSpu<unsigned __int64> shapeUserData;
    };
    hkVector4f position, normal;
    hkPadSpu<float> fraction;
    BodyInfo queryBodyInfo, hitBodyInfo;
    int queryType;
    hkPadSpu<unsigned int> hitResult;
};

class __declspec(novtable) hknpCollisionQueryCollector : public hkBaseObject
{
  public:
    virtual ~hknpCollisionQueryCollector();
    virtual void Reset() = 0;
    virtual void AddHit(const hknpCollisionResult &) = 0;
    virtual bool HasHit() const = 0;
    virtual int GetNumHits() const = 0;
    virtual const hknpCollisionResult *GetHits() const = 0;
    int hints;
    hkSimdFloat32 earlyOutThreshold;
};

class __declspec(novtable) hknpAllHitsCollector : public hknpCollisionQueryCollector
{
  public:
    virtual ~hknpAllHitsCollector();
    virtual void Reset();
    virtual void AddHit(const hknpCollisionResult &);
    virtual bool HasHit() const;
    virtual int GetNumHits() const;
    virtual const hknpCollisionResult *GetHits() const;
    hkInplaceArray<hknpCollisionResult, 10> hits;
};
class hknpBSWorld;

class __declspec(novtable) hknpUniqueBodyIdHitCollector : public hknpAllHitsCollector
{
  public:
    virtual ~hknpUniqueBodyIdHitCollector();
    hkRefPtr<hknpBSWorld> latentWorld;
};
class hknpClosestUniqueBodyIdHitCollector : public hknpUniqueBodyIdHitCollector
{
  public:
    hknpClosestUniqueBodyIdHitCollector();
    virtual ~hknpClosestUniqueBodyIdHitCollector();
    hkVector4f center;
};
namespace BSResource
{
template <class T, class Traits> class Entry;
template <class T, class DB> class EntryDBTraits
{
  public:
    class CArgs;
};
template <class T> class EntryDB;
template <class E, class DB> class RHandleType
{
  public:
    E *entry;
    RHandleType() : entry(0)
    {
    }
};
} // namespace BSResource
namespace BSModelDB
{
class DBTraits;
}
struct SpawnExplosionData
{
    BGSExplosion *pExplosionBase;
    TESObjectCELL *pCell;
    TESObjectREFR *pOwnerRef, *pExplodedRef, *pSpawnRef;
    MagicItem *pSpell;
    EffectItem *pEffect;
    MagicCaster *pCaster;
    NiPoint3 Origin;
    NiMatrix3 Rotation;
    float fScale;
};
class Explosion : public TESObjectREFR
{
  public:
    class ExplosionTarget;
    hknpClosestUniqueBodyIdHitCollector Collector;
    BSResource::RHandleType<
        BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<
                                                 BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits>>::CArgs>,
        BSResource::EntryDB<BSModelDB::DBTraits>>
        hExplosionDBHandle;
    float fAge, f3dLifetime, fAudioLifetime, fBuildTime, fInnerRadius, fOuterRadius, fImageSpaceRadius, fDamageMult;
    BSSimpleList<ExplosionTarget *> TargetList;
    BSTSmallArray<BSSoundHandle, 4> SoundHandleA;
    NiPointer<NiLight> spLight;
    BSPointerHandle<TESObjectREFR> hOwner, hExplodedRef, hCreatedRef;
    BSTSmartPointer<ActorCause> spActorCause;
    NonActorMagicCaster *pCaster;
    BGSObjectInstanceT<TESObjectWEAP> WeaponSource;
    int iFrameCount;
    __declspec(align(16)) NiPoint3A ClosestPoint, ClosestPointNormal;
    float fCalculatedDamage, fScale;
    unsigned int uiFlags;
    Explosion(SpawnExplosionData &arData);
    virtual ~Explosion();
};
extern NiMatrix3 NiMatrix3_IDENTITY;
extern NiPoint3 NiPoint3_ZERO;
extern TESObjectREFR *TESObjectREFR_pPlayerRefr;
extern Actor *pPlayer_2;
extern void *BSTSingletonSDMBase_pinstanceS_VATS;
extern float DEG_90_Explosion, DEG_360_Explosion;
extern const float DEG_TO_RAD_Explosion, fMagicUnitsPerFoot_uValue_str;
namespace BSRandom
{
float Float(float, float);
}
class BGSEntryPoint
{
  public:
    enum ENTRY_POINT
    {
        kModifyExplosionScale = 0x64,
        kModifyProjectileExplosionDamage = 0x90
    };
    static bool HandleEntryPoint(ENTRY_POINT, Actor *, ...);
};

// src: PC_PDB_2019 0x140faa9c0
Explosion::Explosion(SpawnExplosionData &arData)
    : fAge(0), f3dLifetime(3), fAudioLifetime(0), fBuildTime(0), fInnerRadius(0), fOuterRadius(0), fImageSpaceRadius(0),
      fDamageMult(1), TargetList(0), iFrameCount(0), fCalculatedDamage(-1), uiFlags(0)
{
    hOwner = BSPointerHandle<TESObjectREFR>(arData.pOwnerRef);
    TESObjectREFR::SetObjectReference(arData.pExplosionBase);
    if (arData.pCell)
        arData.pCell->AddReference(this, false);
    if (arData.pExplosionBase && arData.pExplosionBase->data.IsAlwaysUseWorldOrientation())
        arData.Rotation = NiMatrix3_IDENTITY;
    SetLocationOnReference(arData.Origin);
    SetOrientation(arData.Rotation);
    if (arData.pExplosionBase)
    {
        if ((arData.pOwnerRef && arData.pOwnerRef == TESObjectREFR_pPlayerRefr) ||
            (arData.pSpawnRef && arData.pSpawnRef == TESObjectREFR_pPlayerRefr))
        {
            BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kModifyExplosionScale, pPlayer_2, &arData.fScale);
            NiPointer<Projectile> projectile = arData.pSpawnRef ? arData.pSpawnRef->IsProjectile() : 0;
            // The owning context of this configuration flag is not yet identified.
            if (*reinterpret_cast<const unsigned int *>(static_cast<const char *>(BSTSingletonSDMBase_pinstanceS_VATS) + 64) != 0 &&
                projectile && projectile->QFlag37())
                BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kModifyProjectileExplosionDamage, pPlayer_2,
                                                &fDamageMult);
        }
        fInnerRadius = static_cast<BGSExplosion *>(this->data.objectReference)->data.innerRadius * arData.fScale;
        fOuterRadius = static_cast<BGSExplosion *>(this->data.objectReference)->data.outerRadius * arData.fScale;
        if (arData.pEffect && arData.pEffect->GetArea() > 0)
        {
            const float fAreaMult = fMagicUnitsPerFoot_uValue_str;
            fOuterRadius = arData.pEffect->GetArea() * fAreaMult * arData.fScale;
            fInnerRadius = fInnerRadius < fOuterRadius ? fInnerRadius : fOuterRadius;
        }
        fImageSpaceRadius =
            static_cast<BGSExplosion *>(this->data.objectReference)->data.imageSpaceRadius * arData.fScale;
        if (static_cast<BGSExplosion *>(this->data.objectReference)->data.IsIgnoreImageSpaceSwap())
            uiFlags |= 0x10;
        else
            uiFlags &= ~0x10u;
        if (arData.pExplosionBase->data.spawnProjectile && arData.pExplosionBase->data.projectileCount)
        {
            ProjectileLaunchData data;
            data.origin = arData.Origin;
            data.projectileBase = arData.pExplosionBase->data.spawnProjectile;
            data.shooter = arData.pOwnerRef;
            data.parentCell = arData.pCell;
            data.spell = arData.pSpell;
            data.autoAim = false;
            data.useOrigin = true;
            float x = arData.pExplosionBase->data.projectileVector.x;
            float z = arData.pExplosionBase->data.projectileVector.z;
            const float rotMult = DEG_TO_RAD_Explosion * arData.pExplosionBase->data.projectileSpread;
            NiMatrix3 rot;
            rot.FromEulerAnglesZXY(this->data.angle.z, this->data.angle.x, this->data.angle.y);
            NiMatrix3 rot360;
            if (z != 0.0f)
            {
                rot360.MakeXRotation(-z * DEG_90_Explosion);
                rot = rot * rot360;
            }
            if (x != 0.0f)
            {
                x *= DEG_90_Explosion;
                rot360.MakeZRotation(arData.pCell ? x : x);
                rot = rot * rot360;
            }
            for (unsigned int index = 0; index < arData.pExplosionBase->data.projectileCount; ++index)
            {
                NiMatrix3 projectileRot = rot;
                rot360.MakeXRotation(BSRandom::Float(0.0f, rotMult));
                NiMatrix3 rotation;
                rotation.MakeYRotation(BSRandom::Float(0.0f, DEG_360_Explosion));
                rot360 = rotation * rot360;
                projectileRot = projectileRot * rot360;
                projectileRot.ToEulerAnglesZXY(data.zAngle, data.xAngle, data.yAngle);
                Projectile::Launch(data);
            }
        }
    }
    pCaster = (!arData.pOwnerRef || !arData.pOwnerRef->As<Actor>()) ? new NonActorMagicCaster(this) : 0;
    ClosestPoint = NiPoint3_ZERO;
    ClosestPointNormal = NiPoint3_ZERO;
    fScale = arData.fScale;
    if (arData.pEffect && !arData.pEffect->IsHostile())
        uiFlags |= 0x80;
}

static_assert(sizeof(Explosion) == 1536, "Explosion size");
static_assert(offsetof(Explosion, Collector) == 272, "Explosion Collector");
static_assert(offsetof(Explosion, hExplosionDBHandle) == 1312, "Explosion hExplosionDBHandle");
static_assert(offsetof(Explosion, fAge) == 1320, "Explosion fAge");
static_assert(offsetof(Explosion, f3dLifetime) == 1324, "Explosion f3dLifetime");
static_assert(offsetof(Explosion, fAudioLifetime) == 1328, "Explosion fAudioLifetime");
static_assert(offsetof(Explosion, fBuildTime) == 1332, "Explosion fBuildTime");
static_assert(offsetof(Explosion, fInnerRadius) == 1336, "Explosion fInnerRadius");
static_assert(offsetof(Explosion, fOuterRadius) == 1340, "Explosion fOuterRadius");
static_assert(offsetof(Explosion, fImageSpaceRadius) == 1344, "Explosion fImageSpaceRadius");
static_assert(offsetof(Explosion, fDamageMult) == 1348, "Explosion fDamageMult");
static_assert(offsetof(Explosion, TargetList) == 1352, "Explosion TargetList");
static_assert(offsetof(Explosion, SoundHandleA) == 1368, "Explosion SoundHandleA");
static_assert(offsetof(Explosion, spLight) == 1416, "Explosion spLight");
static_assert(offsetof(Explosion, hOwner) == 1424, "Explosion hOwner");
static_assert(offsetof(Explosion, hExplodedRef) == 1428, "Explosion hExplodedRef");
static_assert(offsetof(Explosion, hCreatedRef) == 1432, "Explosion hCreatedRef");
static_assert(offsetof(Explosion, spActorCause) == 1440, "Explosion spActorCause");
static_assert(offsetof(Explosion, pCaster) == 1448, "Explosion pCaster");
static_assert(offsetof(Explosion, WeaponSource) == 1456, "Explosion WeaponSource");
static_assert(offsetof(Explosion, iFrameCount) == 1472, "Explosion iFrameCount");
static_assert(offsetof(Explosion, ClosestPoint) == 1488, "Explosion ClosestPoint");
static_assert(offsetof(Explosion, ClosestPointNormal) == 1504, "Explosion ClosestPointNormal");
static_assert(offsetof(Explosion, fCalculatedDamage) == 1520, "Explosion fCalculatedDamage");
static_assert(offsetof(Explosion, fScale) == 1524, "Explosion fScale");
static_assert(offsetof(Explosion, uiFlags) == 1528, "Explosion uiFlags");

static_assert(sizeof(SpawnExplosionData) == 144, "SpawnExplosionData size");
static_assert(offsetof(SpawnExplosionData, pExplosionBase) == 0, "SpawnExplosionData pExplosionBase");
static_assert(offsetof(SpawnExplosionData, pCell) == 8, "SpawnExplosionData pCell");
static_assert(offsetof(SpawnExplosionData, pOwnerRef) == 16, "SpawnExplosionData pOwnerRef");
static_assert(offsetof(SpawnExplosionData, pExplodedRef) == 24, "SpawnExplosionData pExplodedRef");
static_assert(offsetof(SpawnExplosionData, pSpawnRef) == 32, "SpawnExplosionData pSpawnRef");
static_assert(offsetof(SpawnExplosionData, pSpell) == 40, "SpawnExplosionData pSpell");
static_assert(offsetof(SpawnExplosionData, pEffect) == 48, "SpawnExplosionData pEffect");
static_assert(offsetof(SpawnExplosionData, pCaster) == 56, "SpawnExplosionData pCaster");
static_assert(offsetof(SpawnExplosionData, Origin) == 64, "SpawnExplosionData Origin");
static_assert(offsetof(SpawnExplosionData, Rotation) == 80, "SpawnExplosionData Rotation");
static_assert(offsetof(SpawnExplosionData, fScale) == 128, "SpawnExplosionData fScale");
static_assert(sizeof(TESForm) == 32, "TESForm size");
static_assert(sizeof(BSHandleRefObject) == 16, "BSHandleRefObject size");
static_assert(sizeof(TESObjectREFR) == 272, "TESObjectREFR size");
static_assert(sizeof(NiPoint3) == 12, "NiPoint3 size");
static_assert(sizeof(NiPoint3A) == 16, "NiPoint3A size");
static_assert(sizeof(NiMatrix3) == 48, "NiMatrix3 size");
static_assert(sizeof(BGSExplosion) == 328, "BGSExplosion size");
static_assert(sizeof(BGSExplosionData) == 112, "BGSExplosionData size");
static_assert(sizeof(ProjectileLaunchData) == 160, "ProjectileLaunchData size");
static_assert(sizeof(Projectile) == 624, "Projectile size");
static_assert(sizeof(ExtraMagicCaster) == 96, "ExtraMagicCaster size");
static_assert(sizeof(NonActorMagicCaster) == 112, "NonActorMagicCaster size");
static_assert(sizeof(BSTEventSource<ActorValueEvents::ActorValueChangedEvent>) == 88,
              "BSTEventSource<ActorValueEvents::ActorValueChangedEvent> size");
static_assert(offsetof(BGSExplosion, data) == 216, "BGSExplosion data");
static_assert(offsetof(Projectile, flags) == 608, "Projectile flags");

static_assert(sizeof(hknpCollisionResult::BodyInfo) == 24, "hknpCollisionResult::BodyInfo size");
static_assert(sizeof(hknpCollisionResult) == 96, "hknpCollisionResult size");
static_assert(sizeof(hknpCollisionQueryCollector) == 32, "hknpCollisionQueryCollector size");
static_assert(sizeof(hkInplaceArray<hknpCollisionResult, 10>) == 976, "hkInplaceArray<hknpCollisionResult,10> size");
static_assert(sizeof(hknpAllHitsCollector) == 1008, "hknpAllHitsCollector size");
static_assert(sizeof(hknpUniqueBodyIdHitCollector) == 1024, "hknpUniqueBodyIdHitCollector size");
static_assert(sizeof(hknpClosestUniqueBodyIdHitCollector) == 1040, "hknpClosestUniqueBodyIdHitCollector size");
static_assert(offsetof(hknpCollisionResult, queryBodyInfo) == 40, "hknpCollisionResult queryBodyInfo");
static_assert(offsetof(hknpCollisionResult, hitBodyInfo) == 64, "hknpCollisionResult hitBodyInfo");
static_assert(offsetof(hknpAllHitsCollector, hits) == 32, "hknpAllHitsCollector hits");
static_assert(offsetof(hknpUniqueBodyIdHitCollector, latentWorld) == 1008, "hknpUniqueBodyIdHitCollector latentWorld");
static_assert(offsetof(hknpClosestUniqueBodyIdHitCollector, center) == 1024,
              "hknpClosestUniqueBodyIdHitCollector center");
static_assert(sizeof(NiRefObject) == 16, "NiRefObject size");
static_assert(sizeof(BSSoundHandle) == 8, "BSSoundHandle size");
static_assert(sizeof(TESBoundObject) == 104, "TESBoundObject size");
static_assert(sizeof(BSExtraData) == 24, "BSExtraData size");
static_assert(sizeof(MagicCaster) == 72, "MagicCaster size");
static_assert(sizeof(BGSObjectInstance) == 16, "BGSObjectInstance size");
static_assert(sizeof(BSTSmallArray<BSSoundHandle, 4>) == 48, "BSTSmallArray<BSSoundHandle,4> size");
static_assert(sizeof(BSSimpleList<Explosion::ExplosionTarget *>) == 16,
              "BSSimpleList<Explosion::ExplosionTarget *> size");
static_assert(offsetof(TESForm, formType) == 26, "TESForm formType offset");
static_assert(offsetof(NiRefObject, refCount) == 8, "NiRefObject refCount offset");
static_assert(offsetof(TESObjectREFR, parentCell) == 184, "TESObjectREFR parentCell offset");
static_assert(offsetof(TESObjectREFR, data) == 192, "TESObjectREFR data offset");
static_assert(offsetof(OBJ_REFR, angle) == 0, "OBJ_REFR angle offset");
static_assert(offsetof(OBJ_REFR, location) == 16, "OBJ_REFR location offset");
static_assert(offsetof(OBJ_REFR, objectReference) == 32, "OBJ_REFR objectReference offset");
static_assert(offsetof(BGSExplosionData, spawnProjectile) == 40, "BGSExplosionData spawnProjectile offset");
static_assert(offsetof(BGSExplosionData, projectileVector) == 48, "BGSExplosionData projectileVector offset");
static_assert(offsetof(BGSExplosionData, projectileSpread) == 60, "BGSExplosionData projectileSpread offset");
static_assert(offsetof(BGSExplosionData, projectileCount) == 64, "BGSExplosionData projectileCount offset");
static_assert(offsetof(BGSExplosionData, innerRadius) == 76, "BGSExplosionData innerRadius offset");
static_assert(offsetof(BGSExplosionData, outerRadius) == 80, "BGSExplosionData outerRadius offset");
static_assert(offsetof(BGSExplosionData, imageSpaceRadius) == 84, "BGSExplosionData imageSpaceRadius offset");
static_assert(offsetof(BGSExplosionData, flags) == 92, "BGSExplosionData flags offset");
static_assert(offsetof(ProjectileLaunchData, origin) == 0, "ProjectileLaunchData origin offset");
static_assert(offsetof(ProjectileLaunchData, projectileBase) == 24, "ProjectileLaunchData projectileBase offset");
static_assert(offsetof(ProjectileLaunchData, shooter) == 32, "ProjectileLaunchData shooter offset");
static_assert(offsetof(ProjectileLaunchData, fromWeapon) == 48, "ProjectileLaunchData fromWeapon offset");
static_assert(offsetof(ProjectileLaunchData, zAngle) == 76, "ProjectileLaunchData zAngle offset");
static_assert(offsetof(ProjectileLaunchData, xAngle) == 80, "ProjectileLaunchData xAngle offset");
static_assert(offsetof(ProjectileLaunchData, yAngle) == 84, "ProjectileLaunchData yAngle offset");
static_assert(offsetof(ProjectileLaunchData, parentCell) == 96, "ProjectileLaunchData parentCell offset");
static_assert(offsetof(ProjectileLaunchData, spell) == 104, "ProjectileLaunchData spell offset");
static_assert(offsetof(ProjectileLaunchData, autoAim) == 150, "ProjectileLaunchData autoAim offset");
static_assert(offsetof(ProjectileLaunchData, useOrigin) == 151, "ProjectileLaunchData useOrigin offset");
static_assert(offsetof(BGSObjectInstance, instanceData) == 8, "BGSObjectInstance instanceData offset");
static_assert(offsetof(TBO_InstanceData, refCount) == 8, "TBO_InstanceData refCount offset");
static_assert(offsetof(NonActorMagicCaster, ref) == 96, "NonActorMagicCaster ref offset");
static_assert(offsetof(NonActorMagicCaster, blameActor) == 104, "NonActorMagicCaster blameActor offset");
static_assert(offsetof(hknpCollisionResult, fraction) == 32, "hknpCollisionResult fraction offset");
static_assert(offsetof(hknpCollisionResult, queryType) == 88, "hknpCollisionResult queryType offset");
static_assert(offsetof(hknpCollisionResult, hitResult) == 92, "hknpCollisionResult hitResult offset");
static_assert(offsetof(hknpCollisionResult::BodyInfo, shapeMaterialId) == 4,
              "hknpCollisionResult::BodyInfo shapeMaterialId offset");
static_assert(offsetof(hknpCollisionResult::BodyInfo, shapeKey) == 8, "hknpCollisionResult::BodyInfo shapeKey offset");
static_assert(offsetof(hknpCollisionResult::BodyInfo, shapeCollisionFilterInfo) == 12,
              "hknpCollisionResult::BodyInfo shapeCollisionFilterInfo offset");
static_assert(offsetof(hknpCollisionResult::BodyInfo, shapeUserData) == 16,
              "hknpCollisionResult::BodyInfo shapeUserData offset");
}   // namespace ns_Explosion_ctor_SpawnExplosionData
#pragma pop_macro("BSSIMPLELIST_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")

// @f4 0x140fb1090  game/ai/combat/Explosion.cpp:2040
namespace ns_Explosion_AddLimbTarget {
class ActorValueInfo;
class TESObjectREFR;

namespace BGSBodyPartDefs {
enum LIMB_ENUM {
    LIMB_NONE = -1
};
}

enum MEM_CONTEXT {
    MEM_CONTEXT_EXPLOSION = 0x5d
};

class AutoMemContext {
public:
    AutoMemContext(MEM_CONTEXT aeContext, bool abForce = false, const char* apFile = 0, int aiLine = 0)
        : eOldContext(etMemContextS) {
        (void)abForce;
        (void)apFile;
        (void)aiLine;
        etMemContextS = static_cast<uint32_t>(aeContext);
    }

    ~AutoMemContext() {
        etMemContextS = eOldContext;
    }

    uint32_t eOldContext;
};

class Explosion {
public:
    struct ExplodedLimb {
        BGSBodyPartDefs::LIMB_ENUM eLimb;
        const ActorValueInfo* pLimbCondition;
        float fDistance;

        bool operator==(const ActorValueInfo* apCondition) const {
            return pLimbCondition == apCondition;
        }
    };

    class ExplosionTarget;

private:
    void AddLimbTarget(ExplosionTarget& arTarget, const ExplodedLimb& arLimb);
};

template <>
class BSTArray<Explosion::ExplodedLimb, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    Explosion::ExplodedLimb* QBuffer() { return static_cast<Explosion::ExplodedLimb*>(data); }
    const Explosion::ExplodedLimb* QBuffer() const { return static_cast<const Explosion::ExplodedLimb*>(data); }
    Explosion::ExplodedLimb& operator[](uint32_t auiIndex) { return QBuffer()[auiIndex]; }
    const Explosion::ExplodedLimb& operator[](uint32_t auiIndex) const { return QBuffer()[auiIndex]; }
    Explosion::ExplodedLimb& GetLast() { return QBuffer()[size - 1]; }
    void RemoveLast() { --size; }
    bool Insert(uint32_t auiIndex, const Explosion::ExplodedLimb& arItem);
};

class Explosion::ExplosionTarget {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
    unsigned int uiFlags;
    float fHitFromExplosionSqrLen;
    BSTArray<Explosion::ExplodedLimb, BSTArrayHeapAllocator> LimbArray;
};

template <class T, class Allocator, class Key>
uint32_t Find(const BSTArray<T, Allocator>& arArray, const Key& arKey, uint32_t auiStart = 0) {
    uint32_t uiFound = 0xFFFFFFFF;
    uint32_t uiCount = arArray.QSize();
    for (uint32_t i = auiStart; i < uiCount && uiFound == 0xFFFFFFFF; ++i) {
        if (arArray[i] == arKey) {
            uiFound = i;
        }
    }
    return uiFound;
}

template <class T, class Compare, class Allocator, class Key>
uint32_t FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Key& arKey, const Compare& arCompare);

template <class T, class Compare, class Allocator>
uint32_t SortedInsert(BSTArray<T, Allocator>& arArray, const T& arItem, const Compare& arCompare) {
    uint32_t uiIndex = FindFirstGreaterEqualSorted(arArray, arItem, arCompare);
    if (uiIndex != 0xFFFFFFFF) {
        arArray.Insert(uiIndex, arItem);
    }
    return uiIndex;
}

int LimbSortFunction(const Explosion::ExplodedLimb& arLhs, const Explosion::ExplodedLimb& arRhs);

// src: PC_PDB_2019 0x140fb1090
void Explosion::AddLimbTarget(ExplosionTarget& arTarget, const ExplodedLimb& arLimb) {
    AutoMemContext memContext(MEM_CONTEXT_EXPLOSION);

    uint32_t uiFound = Find(arTarget.LimbArray, arLimb.pLimbCondition);
    if (uiFound < 0xFFFFFFFF) {
        if (arLimb.fDistance < arTarget.LimbArray[uiFound].fDistance) {
            arTarget.LimbArray[uiFound] = arLimb;
        }
    } else {
        if (arTarget.LimbArray.QSize() >= 2) {
            if (arTarget.LimbArray.GetLast().fDistance > arLimb.fDistance) {
                arTarget.LimbArray.RemoveLast();
                SortedInsert(arTarget.LimbArray, arLimb, LimbSortFunction);
            }
        } else {
            SortedInsert(arTarget.LimbArray, arLimb, LimbSortFunction);
        }
    }
}
}   // namespace ns_Explosion_AddLimbTarget
