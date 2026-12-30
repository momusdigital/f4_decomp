// Functions of game/ai/combat/ChainExplosion in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <new>
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "IAnimationGraphManagerHolder.h"
#include "NiMatrix3.h"
#include "Actor.h"
#include "types/BSAnimationGraphEvent.h"

// @f4 0x140d20130  game/ai/combat/ChainExplosion.cpp:63
namespace ns_ChainExplosion_ctor {
// A data record.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};
class TESForm : public BaseFormComponent {
public:
    uint8_t pad08[0x12];
    uint8_t formType;   // +1A
    uint8_t pad1B[5];
};
struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent {
    struct Event;
}
namespace ActorValueEvents {
    struct ActorValueChangedEvent;
}
struct BeamProjectileImpactEvent;

class Projectile;
// A placed object.  src: PC_PDB_2019 (class name and bases); layout src: modding community (CommonLibF4)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    virtual void VirtualSlot001();
    virtual void VirtualSlot002();
    virtual void VirtualSlot003();
    virtual void VirtualSlot004();
    virtual void VirtualSlot005();
    virtual void VirtualSlot006();
    virtual void VirtualSlot007();
    virtual void VirtualSlot008();
    virtual void VirtualSlot009();
    virtual void VirtualSlot010();
    virtual void VirtualSlot011();
    virtual void VirtualSlot012();
    virtual void VirtualSlot013();
    virtual void VirtualSlot014();
    virtual void VirtualSlot015();
    virtual void VirtualSlot016();
    virtual void VirtualSlot017();
    virtual void VirtualSlot018();
    virtual void VirtualSlot019();
    virtual void VirtualSlot020();
    virtual void VirtualSlot021();
    virtual void VirtualSlot022();
    virtual void VirtualSlot023();
    virtual void VirtualSlot024();
    virtual void VirtualSlot025();
    virtual void VirtualSlot026();
    virtual void VirtualSlot027();
    virtual void VirtualSlot028();
    virtual void VirtualSlot029();
    virtual void VirtualSlot030();
    virtual void VirtualSlot031();
    virtual void VirtualSlot032();
    virtual void VirtualSlot033();
    virtual void VirtualSlot034();
    virtual void VirtualSlot035();
    virtual void VirtualSlot036();
    virtual void VirtualSlot037();
    virtual void VirtualSlot038();
    virtual void VirtualSlot039();
    virtual void VirtualSlot040();
    virtual void VirtualSlot041();
    virtual void VirtualSlot042();
    virtual void VirtualSlot043();
    virtual void VirtualSlot044();
    virtual void VirtualSlot045();
    virtual void VirtualSlot046();
    virtual void VirtualSlot047();
    virtual void VirtualSlot048();
    virtual void VirtualSlot049();
    virtual void VirtualSlot050();
    virtual void VirtualSlot051();
    virtual void VirtualSlot052();
    virtual void VirtualSlot053();
    virtual void VirtualSlot054();
    virtual void VirtualSlot055();
    virtual void VirtualSlot056();
    virtual void VirtualSlot057();
    virtual void VirtualSlot058();
    virtual void VirtualSlot059();
    virtual void VirtualSlot060();
    virtual void VirtualSlot061();
    virtual void VirtualSlot062();
    virtual void VirtualSlot063();
    virtual void VirtualSlot064();
    virtual void VirtualSlot065();
    virtual void VirtualSlot066();
    virtual void VirtualSlot067();
    virtual void VirtualSlot068();
    virtual void VirtualSlot069();
    virtual void VirtualSlot070();
    virtual void VirtualSlot071();
    virtual void VirtualSlot072();
    virtual void VirtualSlot073();
    virtual void VirtualSlot074();
    virtual void VirtualSlot075();
    virtual void VirtualSlot076();
    virtual void VirtualSlot077();
    virtual void VirtualSlot078();
    virtual void VirtualSlot079();
    virtual void VirtualSlot080();
    virtual void VirtualSlot081();
    virtual void VirtualSlot082();
    virtual void VirtualSlot083();
    virtual void VirtualSlot084();
    virtual void VirtualSlot085();
    virtual void VirtualSlot086();
    virtual void VirtualSlot087();
    virtual void VirtualSlot088();
    virtual void VirtualSlot089();
    virtual void VirtualSlot090();
    virtual void VirtualSlot091();
    virtual void VirtualSlot092();
    virtual void VirtualSlot093();
    virtual void VirtualSlot094();
    virtual void VirtualSlot095();
    virtual void VirtualSlot096();
    virtual void VirtualSlot097();
    virtual void VirtualSlot098();
    virtual void VirtualSlot099();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual void VirtualSlot140();
    virtual void VirtualSlot141();
    virtual void VirtualSlot142();
    virtual void VirtualSlot143();
    virtual void VirtualSlot144();
    virtual void VirtualSlot145();
    virtual void VirtualSlot146();
    virtual void VirtualSlot147();
    virtual void VirtualSlot148();
    virtual void VirtualSlot149();
    virtual void VirtualSlot150();
    virtual void VirtualSlot151();
    virtual void VirtualSlot152();
    virtual void VirtualSlot153();
    virtual void VirtualSlot154();
    virtual void VirtualSlot155();
    virtual void VirtualSlot156();
    virtual void VirtualSlot157();
    virtual void VirtualSlot158();
    virtual void VirtualSlot159();
    virtual void VirtualSlot160();
    virtual void VirtualSlot161();
    virtual void VirtualSlot162();
    virtual void VirtualSlot163();
    virtual void VirtualSlot164();
    virtual void VirtualSlot165();
    virtual void VirtualSlot166();
    virtual void VirtualSlot167();
    virtual void VirtualSlot168();
    virtual void VirtualSlot169();
    virtual void VirtualSlot170();
    virtual void VirtualSlot171();
    virtual void VirtualSlot172();
    virtual void VirtualSlot173();
    virtual void VirtualSlot174();
    virtual void VirtualSlot175();
    virtual void VirtualSlot176();
    virtual void VirtualSlot177();
    virtual void VirtualSlot178();
    virtual void VirtualSlot179();
    virtual void VirtualSlot180();
    virtual void VirtualSlot181();
    // The reference as a projectile, or null.  src: reasoned
    virtual Projectile* AsProjectile();
    uint8_t padB8[0x58];
};

class TBO_InstanceData;
class TESObjectWEAP : public TESForm {
};
// A form with its instance data.  src: PC_PDB_2019 (class name); layout src: reasoned
class BGSObjectInstance {
public:
    // src: PC_PDB_2019 (bound names)
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    BGSObjectInstance& operator=(const BGSObjectInstance& arOther);
    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};
// The same for one form type.  src: PC_PDB_2019 (class name)
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance(apObject, apInstanceData) {}
};



// The magic system's types.  src: PC_PDB_2019 (namespace name)
namespace MagicSystem {
    // Where a spell is cast from.  src: PC_PDB_2019 (enum name); value names src: modding community (CommonLibF4)
    enum CastingSource {
        kLeftHand = 0,
        kRightHand = 1,
        kOther = 2,
        kInstant = 3,
        kCastingSourceCount = 4,
    };
}

class BGSProjectile;
// A shot in flight.  src: PC_PDB_2019 (class name); layout src: reasoned
class Projectile : public TESObjectREFR {
public:
    // src: PC_PDB_2019 (bound name)
    BGSProjectile* GetProjectileBase() const;
    uint8_t pad110[0xc0];
    MagicSystem::CastingSource eCastingSource;    // +1D0
    uint8_t pad1D4[0x44];
    float fPower;                                 // +218
    uint8_t pad21C[0x1c];
    BGSObjectInstanceT<TESObjectWEAP> kWeaponSource;  // +238
};

class TESObjectCELL;
class MagicItem;
class EffectItem;
// What casts a spell.  src: PC_PDB_2019 (class name); virtual order src: reasoned
class MagicCaster {
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    // src: reasoned
    virtual MagicSystem::CastingSource GetCastingSource() const;
};
// An explosion's base form.  src: PC_PDB_2019 (class name); layout src: reasoned
class BGSExplosion {
public:
    uint8_t pad00[0x100];
    BGSProjectile* pSpawnProjectile;   // +100
};

// What an explosion is made from.  src: PC_PDB_2019 (struct name, fields and types)
struct SpawnExplosionData {
    BGSExplosion* pExplosionBase;    // +00
    TESObjectCELL* pCell;            // +08
    TESObjectREFR* pOwnerRef;        // +10
    TESObjectREFR* pExplodedRef;     // +18
    TESObjectREFR* pSpawnRef;        // +20
    MagicItem* pSpell;               // +28
    EffectItem* pEffect;             // +30
    MagicCaster* pCaster;            // +38
    NiPoint3 Origin;                 // +40
    NiMatrix3 Rotation;              // +50
    float fScale;                    // +80
};

// An explosion.  src: PC_PDB_2019 (class name); layout src: reasoned
class Explosion : public TESObjectREFR {
public:
    // src: PC_PDB_2019 (bound name)
    Explosion(SpawnExplosionData& arData);
    uint8_t pad110[0x4f0];
};

// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
// BSTArrayBase::BSTArrayBase  // src: PC_PDB_2019 0x141b10d00 (called by placeholder: BSTArray.h does not declare it)
void BSTArrayBase_ctor(BSTArrayBase* array);
// A dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray {
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    Allocator allocator;
    BSTArrayBase base;
};

// A handle to a reference.  src: PC_PDB_2019 (class names)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iHandle(0) {}
    uint32_t iHandle;
};
template <class T, class Untyped = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Untyped {
};

// An explosion that jumps from target to target.  src: PC_PDB_2019 (class name, bases, fields and types)
class ChainExplosion : public Explosion, public BSTEventSink<BeamProjectileImpactEvent> {
public:
    // src: PC_PDB_2019 (bound name)
    ChainExplosion(SpawnExplosionData& arData);
protected:
    // src: PC_PDB_2019 (bound name)
    void SetCurrentTarget(Actor* apTarget);

    NiPoint3 NextProjectileOrigin;                                         // +608
    BSTArray<BSPointerHandle<Actor>, BSTArrayHeapAllocator> hPastTargetsA; // +618
    BSPointerHandle<Actor> hCurrentTarget;                                 // +630
    BSPointerHandle<Projectile> hProjectile;                               // +634
    BGSProjectile* pOriginalProjectileBase;                                // +638
    MagicItem* pSpell;                                                     // +640
    BGSObjectInstanceT<TESObjectWEAP> SourceWeapon;                        // +648
    MagicSystem::CastingSource eCastingSource;                             // +658
    float fTimer;                                                          // +65C
    float fEffectiveness;                                                  // +660
    float fProjectilePower;                                                // +664
    bool bWaiting;                                                         // +668
};

// The effectiveness one jump takes away.  src: reasoned
extern const float fMagicChainExplosionEffectivenessDelta_uValue_str;

// Copies the spawn data, takes the casting source, power and projectile from the projectile it came from (or the
// caster and the explosion's own projectile), and aims at the exploded actor.  src: PC_PDB_2019 0x140d20130
ChainExplosion::ChainExplosion(SpawnExplosionData& arData) : Explosion(arData), pOriginalProjectileBase(0),
    pSpell(arData.pSpell), SourceWeapon(0, 0), eCastingSource(MagicSystem::kCastingSourceCount), fTimer(0.0f),
    fEffectiveness(1.0f), fProjectilePower(1.0f), bWaiting(false)
{
    NextProjectileOrigin = arData.Origin;
    Projectile* pProjectile;
    if (arData.pSpawnRef && (pProjectile = arData.pSpawnRef->AsProjectile()) != 0) {
        SourceWeapon = pProjectile->kWeaponSource;
        eCastingSource = pProjectile->eCastingSource;
        fProjectilePower = pProjectile->fPower;
        pOriginalProjectileBase = pProjectile->GetProjectileBase();
    } else {
        MagicSystem::CastingSource eSource = MagicSystem::kCastingSourceCount;
        if (arData.pCaster) {
            eSource = arData.pCaster->GetCastingSource();
        }
        eCastingSource = eSource;
        fProjectilePower = 1.0f;
        pOriginalProjectileBase = arData.pExplosionBase->pSpawnProjectile;
    }
    fEffectiveness -= fMagicChainExplosionEffectivenessDelta_uValue_str;
    if (arData.pExplodedRef) {
        // 0x41 is the form type of a placed actor.
        SetCurrentTarget(arData.pExplodedRef->formType == 0x41 ? reinterpret_cast<Actor*>(arData.pExplodedRef) : 0);
    }
}
}   // namespace ns_ChainExplosion_ctor
