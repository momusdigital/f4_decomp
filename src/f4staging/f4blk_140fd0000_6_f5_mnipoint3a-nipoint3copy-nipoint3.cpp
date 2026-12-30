// src/f4staging/f4blk_140fd0000_6_f5_mnipoint3a-nipoint3copy-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "Setting.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "NiMatrix3.h"

// @f4 0x140fd64d0
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("VF1")
namespace f4m_140fd64d0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

class BGSExplosion;
class BSFixedString;
class EffectItem;
class EffectSetting;
class MagicItem;
class Explosion;
class TaskQueueInterface;
class BGSStoryEventManager;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectHandle;

static inline void SetRow(NiPoint4& dst, float x, float y, float z, float w) {
    dst.v.x = x;
    dst.v.y = y;
    dst.v.z = z;
    dst.v.w = w;
}

static inline void CopyRow(NiPoint4& dst, const NiPoint4& src) {
    SetRow(dst, src.v.x, src.v.y, src.v.z, src.v.w);
}

class NiAVObject {
public:
    char pad00[0x70];
    NiMatrix3 rotate;
    char padA0[0x108 - 0xa0];
    unsigned char flagsByte;
};

class BGSProjectile {
public:
    char pad00[0xc0];
    unsigned flags;
    char padC4[0xe0 - 0xc4];
    float proximity;
    bool Flag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};

// Each resolver writes one pointer. The later lookups retain that value across calls until release.
extern bool FUN_14000ac90(const ObjectHandle&, TESObjectREFR*&);
template <class T>
struct NiPointer {
    T *p;
    NiPointer() : p(0) {}
    explicit NiPointer(T *ap) : p(ap) {}
    ~NiPointer() { if (p) p->DecRefCount(); }
};

// The mutable handle also resolves to the single pointer owned by the caller.
extern bool FUN_14000ab60(ObjectHandle &aHandle, TESObjectREFR *&spOut);
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
extern bool FUN_140023870(const ActorHandle &aHandle, NiPointer<Actor> &spOut);

class BGSExplosion {
public:
    char pad00[0x100];
    void *unk100;
    char pad108[0x120 - 0x108];
    float unk120;
};

class EffectSetting {
public:
    char pad00[0x128];
    float explosionScale;
};

struct SpawnExplosionData {
    BGSExplosion *pExplosion;
    TESObjectCELL *pCell;
    Actor *pOwner;
    TESObjectREFR *pTarget;
    TESObjectREFR *pSource;
    MagicItem *pSpell;
    EffectItem *pEffect;
    void *pUnk;
    NiPoint3 location;
    float padLoc;
    NiMatrix3 rotation;
    float scale;
    char padTail[12];
};

struct BGSObjectInstance {
    void *pObject;
    void *pInstanceData;
};

class Explosion {
public:
    char pad00[0x5b0];
    BGSObjectInstance weaponSource;
    char pad5c0[0x5e0 - 0x5c0];
    NiPoint3A hitNormal;
};

struct BGSTriggerMineExplosionEvent {
    char pad[8];
    BGSTriggerMineExplosionEvent(TESObjectREFR *apTarget, TESObjectREFR *apMine);
};

struct InventoryKillEvent {
    Actor *victim;
    Actor *killer;
    TESObjectREFR *source;
};

struct ImpactData {
    NiPoint3 location;
    NiPoint3 normal;
    char pad18[8];
    ObjectHandle collidee;
};

struct ImpactArray {
    ImpactData *data;
    unsigned capacity;
    unsigned padC;
    unsigned size;
};

struct GlobalState {
    char pad[0x40];
    int mode;
};

extern bool FUN_140fd6c90(class Projectile *self);
extern bool FUN_141ac8110(BSSoundHandle *self);
extern NiAVObject *FUN_141c93980(NiAVObject *apScene, const BSFixedString &aName, bool bTest, bool abDefer);
extern void FUN_140d5f820(TaskQueueInterface *self, TESObjectREFR &arRef, bool abValue);
extern void FUN_140fd7470(class Projectile *self);
extern bool FUN_140fcf5a0(class Projectile *self, NiAVObject *apRoot, NiPoint3 &arBlastPosition);
extern bool FUN_140070040(const EffectSetting *self);
// The delivery enum is passed as the integer constant 5.
extern EffectItem *FUN_140079080(const MagicItem *self, int aeDelivery, bool abAreaOnly);
extern Explosion *FUN_140fab970(SpawnExplosionData &arData);
extern BGSStoryEventManager &FUN_14038ad70();
extern unsigned FUN_1407ed840(BGSStoryEventManager *self, unsigned auiIndex, const void *apEvent);
extern BGSObjectInstance &FUN_1402f7c20(BGSObjectInstance *self, const BGSObjectInstance &arCopy);
extern void FUN_140fcb600(class Projectile *self);
// The event source address passes directly to Notify as its object pointer.
extern void *FUN_140fd98f0();
extern void FUN_140fde0d0(void *self, const InventoryKillEvent &arEvent);
extern void FUN_140d78330(Actor *self, Actor *apAttacker, float afDamage, bool abSendEvent, bool abRagdollInstant);
extern void FUN_140e37ec0(AIProcess *self, Actor *apActor, const NiPoint3 &arLocation, int aiSoundLevel, TESObjectREFR *apRef);

extern int FUN_1402edb00(const BGSExplosion *self);
extern const float DAT_142c48d68;
extern const float DAT_142c48d60;
extern SettingT<GameSettingCollection> fMinesBlinkMax;
extern SettingT<GameSettingCollection> fMinesBlinkSlow;
extern SettingT<GameSettingCollection> fMinesBlinkFast;
extern unsigned DAT_14374ab10;
extern BSFixedString DAT_1458d4fa0;
extern TaskQueueInterface *DAT_145ac64f0;
extern GlobalState *DAT_1458e2a30;
extern NiMatrix3 DAT_143848810;

static inline Actor *AsActor(TESObjectREFR *p) {
    return p ? (p->cFormType == 0x41 ? static_cast<Actor *>(p) : 0) : 0;
}

struct ActorCause { ActorHandle actor; };

class Projectile : public TESObjectREFR {
public:
    // The reference base ends at slot 73 in the shared declaration.
#define VF1(n) virtual void vf##n();
    VF1(74) VF1(75) VF1(76) VF1(77) VF1(78) VF1(79) VF1(80) VF1(81) VF1(82) VF1(83)
    VF1(84) VF1(85) VF1(86) VF1(87) VF1(88) VF1(89) VF1(90) VF1(91) VF1(92) VF1(93)
    VF1(94) VF1(95) VF1(96) VF1(97) VF1(98) VF1(99) VF1(100) VF1(101) VF1(102) VF1(103)
    VF1(104) VF1(105) VF1(106) VF1(107) VF1(108) VF1(109) VF1(110) VF1(111) VF1(112) VF1(113)
    VF1(114) VF1(115) VF1(116) VF1(117) VF1(118) VF1(119) VF1(120) VF1(121) VF1(122) VF1(123)
    VF1(124) VF1(125) VF1(126) VF1(127) VF1(128) VF1(129) VF1(130) VF1(131) VF1(132) VF1(133)
    VF1(134) VF1(135) VF1(136) VF1(137) VF1(138) VF1(139) virtual NiAVObject *Get3D(); VF1(141) VF1(142) VF1(143)
    VF1(144) VF1(145) VF1(146) VF1(147) VF1(148) VF1(149) VF1(150) VF1(151) VF1(152) VF1(153)
    VF1(154) VF1(155) VF1(156) VF1(157) VF1(158) VF1(159) VF1(160) VF1(161) VF1(162) VF1(163)
    VF1(164) VF1(165) VF1(166) VF1(167) VF1(168) VF1(169) VF1(170) VF1(171) VF1(172) VF1(173)
    VF1(174) VF1(175) VF1(176) VF1(177) VF1(178) VF1(179) VF1(180) VF1(181) VF1(182) VF1(183)
    VF1(184) VF1(185) VF1(186) VF1(187) VF1(188) VF1(189) VF1(190) VF1(191) VF1(192) VF1(193)
    VF1(194) VF1(195) VF1(196) VF1(197) virtual bool vf198(); VF1(199) VF1(200) VF1(201) VF1(202) VF1(203)
    VF1(204) VF1(205) VF1(206) VF1(207) virtual void vf208(); VF1(209) virtual bool vf210();
#undef VF1
    ImpactArray ImpactsA;
    char pad128[0x1a0 - 0x128];
    ActorCause *spActorCause;
    ObjectHandle hShooter;
    ObjectHandle hDesiredTarget;
    BSSoundHandle hSndHandle;
    BSSoundHandle hSndCountdown;
    BGSExplosion *pExplosion;
    MagicItem *pSpell;
    int eCastingSource;
    int padCS;
    EffectSetting *pAVEffect;
    char pad1e0[0x230 - 0x1e0];
    float fExplosionTimer;
    float fBlinkTimer;
    BGSObjectInstance WeaponSource;
    char pad248[0x25c - 0x248];
    float fScale;
    unsigned __int64 uiFlags;
    bool Flag(unsigned bit) const { return ((uiFlags >> bit) & 1) != 0; }
protected:
    Explosion *CheckExplosion(float afDelta);
};

// src: PC_PDB_2019 0x140fd64d0
Explosion *Projectile::CheckExplosion(float afDelta) {
    Explosion *pResult = 0;
    TESObjectCELL *pCell = pParentCell;
    if (pCell && pExplosion && !Flag(9)) {
        bool bExplode = true;
        if (!Flag(30)) {
            BGSProjectile *base = reinterpret_cast<BGSProjectile*>(data.pObjectReference);
            if (base->Flag(2) || Flag(10)) {
                if (fExplosionTimer == DAT_142c48d68 && base->proximity != 0.0f && !FUN_140fd6c90(this)) {
                    FUN_141ac8110(&hSndCountdown);
                    bExplode = false;
                } else {
                    fExplosionTimer -= afDelta;
                    if (fExplosionTimer > 0.0f) {
                        fBlinkTimer -= afDelta;
                        if (!(fBlinkTimer > 0.0f)) {
                            NiAVObject *node = FUN_141c93980(Get3D(), DAT_1458d4fa0, true, true);
                            if (node)
                                FUN_140d5f820(DAT_145ac64f0, *this, (node->flagsByte & 1) != 0);
                            const float time = fExplosionTimer;
                            const float limit = fMinesBlinkMax.Float();
                            if (time > limit)
                                fBlinkTimer = fMinesBlinkSlow.Float();
                            else
                                fBlinkTimer = (fMinesBlinkSlow.Float() - fMinesBlinkFast.Float()) * (time / limit) + fMinesBlinkFast.Float();
                            FUN_140fd7470(this);
                        }
                        if (!vf198() || !pExplosion->unk100 || !ImpactsA.size)
                            bExplode = false;
                    }
                }
            } else if (!ImpactsA.size) {
                bExplode = false;
            }
        }
        if (bExplode) {
            NiPoint3 location = this->data.Location;
            NiMatrix3 &rot = Get3D() ? Get3D()->rotate : DAT_143848810;
            FUN_140fcf5a0(this, Get3D(), location);
            NiPointer<TESObjectREFR> spshooter;
            ObjectHandle shooter = hShooter;
            FUN_14000ac90(shooter, spshooter.p);
            float scale = fScale;
            if (Flag(28) && pAVEffect && !FUN_140070040(pAVEffect))
                scale = pAVEffect->explosionScale;
            TESObjectREFR *target = 0;
            if (ImpactsA.size) {
                NiPointer<TESObjectREFR> spcollidee;
                FUN_14000ab60(ImpactsA.data[0].collidee, spcollidee.p);
                target = AsActor(spcollidee.p);
            }
            SpawnExplosionData data;
            data.pExplosion = pExplosion;
            data.pOwner = 0;
            data.pSource = 0;
            data.pSpell = 0;
            data.pEffect = 0;
            data.pUnk = 0;
            data.scale = DAT_142c48d60;
            data.pTarget = target;
            data.pCell = pCell;
            if (Flag(13) && ImpactsA.size) {
                data.location = ImpactsA.data[0].location;
                data.location.x += ImpactsA.data[0].normal.x;
                data.location.y += ImpactsA.data[0].normal.y;
                data.location.z += ImpactsA.data[0].normal.z;
            } else {
                data.location = location;
            }
            CopyRow(data.rotation.m_pEntry[0], rot.m_pEntry[0]);
            CopyRow(data.rotation.m_pEntry[1], rot.m_pEntry[1]);
            CopyRow(data.rotation.m_pEntry[2], rot.m_pEntry[2]);
            data.pSpell = pSpell;
            data.scale = scale;
            data.pEffect = pSpell ? FUN_140079080(pSpell, 5, true) : 0;
            data.pSource = this;
            if (!Flag(10)) {
                if (spActorCause) {
                    ActorHandle h = spActorCause->actor;
                    NiPointer<Actor> spactorOwner;
                    FUN_140023870(h, spactorOwner);
                    data.pOwner = spactorOwner.p;
                } else {
                    data.pOwner = static_cast<Actor *>(spshooter.p);
                }
            }
            pResult = FUN_140fab970(data);
            if (pResult) {
                TESObjectREFR *resolved = 0;
                FUN_14000ab60(hDesiredTarget, resolved);
                NiPointer<TESObjectREFR> sptarget(resolved);
                BGSTriggerMineExplosionEvent mineEvent(sptarget.p, this);
                FUN_1407ed840(&FUN_14038ad70(), DAT_14374ab10, &mineEvent);
                if (ImpactsA.size && vf198()) {
                    __declspec(align(16)) NiPoint3A n;
                    n.x = ImpactsA.data[0].normal.x;
                    n.y = ImpactsA.data[0].normal.y;
                    n.z = ImpactsA.data[0].normal.z;
                    pResult->hitNormal = n;
                }
                if (WeaponSource.pObject)
                    FUN_1402f7c20(&pResult->weaponSource, WeaponSource);
            }
            if (Flag(15)) {
                if (DAT_1458e2a30->mode == 1)
                    vf208();
                FUN_140fcb600(this);
            }
            if (pExplosion->unk120 > 0.0f && Flag(10)) {
                TESObjectREFR *resolved = 0;
                ObjectHandle desired = hDesiredTarget;
                FUN_14000ac90(desired, resolved);
                NiPointer<TESObjectREFR> sptriggeringActor(resolved);
                if (sptriggeringActor.p) {
                    Actor *victim = AsActor(sptriggeringActor.p);
                    if (victim) {
                        Actor *killer = AsActor(spshooter.p);
                        if (killer) {
                            InventoryKillEvent ev;
                            ev.victim = victim;
                            ev.killer = killer;
                            ev.source = this;
                            FUN_140fde0d0(FUN_140fd98f0(), ev);
                            FUN_140d78330(victim, killer, 0.0f, true, false);
                            AIProcess *proc = killer->pCurrentProcess;
                            FUN_140e37ec0(proc, killer, victim->data.Location, FUN_1402edb00(pExplosion), victim);
                        }
                    }
                }
            } else if (vf210()) {
                TESObjectREFR *resolved = 0;
                ObjectHandle desired = hDesiredTarget;
                FUN_14000ac90(desired, resolved);
                NiPointer<TESObjectREFR> spcollidee(resolved);
                if (spcollidee.p) {
                    Actor *collidee = AsActor(spcollidee.p);
                    if (collidee) {
                        AIProcess *proc = collidee->pCurrentProcess;
                        if (proc)
                            FUN_140e37ec0(proc, collidee, this->data.Location, FUN_1402edb00(pExplosion), this);
                    }
                }
            }
        }
    }
    return pResult;
}
}   // namespace f4m_140fd64d0
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("VF1")
