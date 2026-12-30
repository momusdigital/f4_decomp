// src/f4staging/f4blk_140fc0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140fcdaa0
namespace f4m_140fcdaa0 {
class BGSLoadFormBuffer;
class NiAVObject;

class TESForm {
public:
  virtual ~TESForm();
  virtual void Reserved1();
  virtual void Reserved2();
  virtual void Reserved3();
  virtual void Reserved4();
  virtual void Reserved5();
  virtual void Reserved6();
  virtual void Reserved7();
  virtual void Reserved8();
  virtual void Reserved9();
  virtual void Reserved10();
  virtual void Reserved11();
  virtual void Reserved12();
  virtual void Reserved13();
  virtual void Reserved14();
  virtual void Reserved15();
  virtual void Reserved16();
  virtual void Reserved17();
  virtual void LoadGame(BGSLoadFormBuffer *);
  char formData[24];
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
};
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
struct Event;
}
template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink();
};
class IAnimationGraphManagerHolder {
public:
  virtual ~IAnimationGraphManagerHolder();
};
class IKeywordFormBase {
public:
  virtual ~IKeywordFormBase();
};
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
};
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner {
public:
  virtual void Reserved19();
  virtual void Reserved20();
  virtual void Reserved21();
  virtual void Reserved22();
  virtual void Reserved23();
  virtual void Reserved24();
  virtual void Reserved25();
  virtual void Reserved26();
  virtual void Reserved27();
  virtual void Reserved28();
  virtual void Reserved29();
  virtual void Reserved30();
  virtual void Reserved31();
  virtual void Reserved32();
  virtual void Reserved33();
  virtual void Reserved34();
  virtual void Reserved35();
  virtual void Reserved36();
  virtual void Reserved37();
  virtual void Reserved38();
  virtual void Reserved39();
  virtual void Reserved40();
  virtual void Reserved41();
  virtual void Reserved42();
  virtual void Reserved43();
  virtual void Reserved44();
  virtual void Reserved45();
  virtual void Reserved46();
  virtual void Reserved47();
  virtual void Reserved48();
  virtual void Reserved49();
  virtual void Reserved50();
  virtual void Reserved51();
  virtual void Reserved52();
  virtual void Reserved53();
  virtual void Reserved54();
  virtual void Reserved55();
  virtual void Reserved56();
  virtual void Reserved57();
  virtual void Reserved58();
  virtual void Reserved59();
  virtual void Reserved60();
  virtual void Reserved61();
  virtual void Reserved62();
  virtual void Reserved63();
  virtual void Reserved64();
  virtual void Reserved65();
  virtual void Reserved66();
  virtual void Reserved67();
  virtual void Reserved68();
  virtual void Reserved69();
  virtual void Reserved70();
  virtual void Reserved71();
  virtual void Reserved72();
  virtual void Reserved73();
  virtual void Reserved74();
  virtual void Reserved75();
  virtual void Reserved76();
  virtual void Reserved77();
  virtual void Reserved78();
  virtual void Reserved79();
  virtual void Reserved80();
  virtual void Reserved81();
  virtual void Reserved82();
  virtual void Reserved83();
  virtual void Reserved84();
  virtual void Reserved85();
  virtual void Reserved86();
  virtual void Reserved87();
  virtual void Reserved88();
  virtual void Reserved89();
  virtual void Reserved90();
  virtual void Reserved91();
  virtual void Reserved92();
  virtual void Reserved93();
  virtual void Reserved94();
  virtual void Reserved95();
  virtual void Reserved96();
  virtual void Reserved97();
  virtual void Reserved98();
  virtual void Reserved99();
  virtual void Reserved100();
  virtual void Reserved101();
  virtual void Reserved102();
  virtual void Reserved103();
  virtual void Reserved104();
  virtual void Reserved105();
  virtual void Reserved106();
  virtual void Reserved107();
  virtual void Reserved108();
  virtual void Reserved109();
  virtual void Reserved110();
  virtual void Reserved111();
  virtual void Reserved112();
  virtual void Reserved113();
  virtual void Reserved114();
  virtual void Reserved115();
  virtual void Reserved116();
  virtual void Reserved117();
  virtual void Reserved118();
  virtual void Reserved119();
  virtual void Reserved120();
  virtual void Reserved121();
  virtual void Reserved122();
  virtual void Reserved123();
  virtual void Reserved124();
  virtual void Reserved125();
  virtual void Reserved126();
  virtual void Reserved127();
  virtual void Reserved128();
  virtual void Reserved129();
  virtual void Reserved130();
  virtual void Reserved131();
  virtual void Reserved132();
  virtual void Reserved133();
  virtual void Reserved134();
  virtual void Reserved135();
  virtual void Reserved136();
  virtual void Reserved137();
  virtual void Reserved138();
  virtual void Reserved139();
  virtual NiAVObject *Get3D() const;
  char referenceData[0xb0];
};
template <class T> struct BSTArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;
};
class NiMatrix3 { float row[3][4]; };
class __declspec(align(16)) NiTransform {
public:
  NiMatrix3 rotation;
  NiPoint3 translation;
  float scale;
};
template <class T> struct NiPointer {
  T *ptr;
};
class BGSObjectInstance {
  void *object, *instanceData;
};
class TESObjectWEAP;
template <class T> struct BGSObjectInstanceT : BGSObjectInstance {
};
class bhkNPCollisionObject;
class NiLight;
class ActorCause { public: char causeData[20]; long refCount; };
class BGSExplosion : public TESForm {};
class MagicItem : public TESForm {};
class EffectSetting;
class QueuedFile;
class NiNode;
class BSMagicShaderParticles;
class NiAVObject;
class TESAmmo : public TESForm {};
struct BGSEquipIndex {
  unsigned index;
};
class Projectile : public TESObjectREFR {
  class ImpactData {
  public:
    NiPoint3 location, normal;
    void *impactDecalQuery;
    unsigned collidee;
    void *colObj, *materialType;
    int damageLimb, collisionLayer;
    void *closestBone;
    int resultOverride;
    float decalSize;
    unsigned collisionShapeKey;
    short targetWorldObjectCount, targetWorldObjectIndex;
    bool processed, spellCast, effectSpawned, backface;
  };
  BSTArray<ImpactData> ImpactsA;
  NiTransform kFollowOffset;
  NiPointer<bhkNPCollisionObject> spCollisionObject;
  NiPointer<TESObjectREFR> spDroppedRefr;
  NiPoint3 MovementDirection, Velocity;
  NiPointer<NiLight> spLight;
  NiPointer<ActorCause> spActorCause;
  unsigned hShooter, hDesiredTarget;
  BSSoundHandle hSndHandle, hSndCountdown;
  BGSExplosion *pExplosion;
  MagicItem *pSpell;
  int eCastingSource;
  EffectSetting *pAVEffect;
  NiPointer<QueuedFile> spProjectileDBFiles;
  void *hMuzzleFlashDBHandle;
  NiPointer<NiNode> spMuzzleFlashArt;
  BSMagicShaderParticles *pParticles;
  int eTargetLimb;
  NiPointer<NiAVObject> spTargetLimbObj;
  NiAVObject *pClonePoolKey;
  float fPower, fSpeedMult, fRange, fAge, fDamage, fAlpha, fExplosionTimer,
      fBlinkTimer;
  BGSObjectInstanceT<TESObjectWEAP> WeaponSource;
  TESAmmo *pAmmoSource;
  BGSEquipIndex EquipIndex;
  float fDistanceMoved, fMovementDelta, fScale;
  unsigned __int64 uiFlags;
  bool bArtRequested, bAnimationsLoaded;

public:
  virtual void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
  virtual ~Projectile();
};
class BGSLoadGameBuffer {};
class BGSLoadFormBuffer : public BGSLoadGameBuffer {};
extern void FUN_1403ef5b0(TESObjectREFR *self, class BGSLoadFormBuffer * apLoadGameBuffer);
extern void FUN_140d06e20(BGSLoadGameBuffer *self, void * apData, unsigned int auiSize, unsigned int auiElementSize);
extern void FUN_1402f8100(BGSObjectInstance *self, class BGSLoadFormBuffer * apLoadGameBuffer);
extern bool FUN_140d06bc0(BGSLoadGameBuffer *self, unsigned int & aiFormID);
extern class TESForm * FUN_140152c90(unsigned int aiSearchID);
extern void FUN_1402abb70(BGSEquipIndex *self, class BGSLoadGameBuffer * apLoadGameBuffer);
extern bool FUN_140009f10(BGSLoadGameBuffer *self, void * arhHandle);
extern void FUN_140d06e60(BGSLoadGameBuffer *self, class NiMatrix3 * apData, unsigned int auiSize);
extern class ActorCause * FUN_140699d50(int aiActorCauseID);
extern void FUN_140699cc0(ActorCause *self);
extern unsigned int FUN_140d06dc0(BGSLoadGameBuffer *self);
extern bool FUN_140fdf0f0(void *self, unsigned int aiNewSize);
extern void FUN_140fc8680(void *self, class BGSLoadFormBuffer * apLoadGameBuffer);

extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
template<class T> inline void ReadScalar(BGSLoadGameBuffer *buffer, T &value) {
    FUN_140d06e20(buffer, &value, sizeof(value), sizeof(value));
}
template<class T> inline T *ReadForm(BGSLoadGameBuffer *buffer) {
    unsigned id = 0;
    FUN_140d06bc0(buffer, id);
    return dynamic_cast<T *>(FUN_140152c90(id));
}

// src: PC_PDB_2019 0x140fcdaa0
void Projectile::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    MemoryContext context(0x6a);
    FUN_1403ef5b0(this, apLoadGameBuffer);
    ReadScalar(apLoadGameBuffer, uiFlags);
    ReadScalar(apLoadGameBuffer, fPower);
    ReadScalar(apLoadGameBuffer, fRange);
    ReadScalar(apLoadGameBuffer, fSpeedMult);
    ReadScalar(apLoadGameBuffer, fAge);
    ReadScalar(apLoadGameBuffer, fDamage);
    ReadScalar(apLoadGameBuffer, fAlpha);
    ReadScalar(apLoadGameBuffer, fExplosionTimer);
    ReadScalar(apLoadGameBuffer, fBlinkTimer);

    FUN_1402f8100(&WeaponSource, apLoadGameBuffer);
    pAmmoSource = ReadForm<TESAmmo>(apLoadGameBuffer);
    FUN_1402abb70(&EquipIndex, apLoadGameBuffer);
    FUN_140009f10(apLoadGameBuffer, &hShooter);
    FUN_140009f10(apLoadGameBuffer, &hDesiredTarget);
    FUN_140d06e20(apLoadGameBuffer, &MovementDirection, sizeof(MovementDirection), sizeof(float));
    ReadScalar(apLoadGameBuffer, fDistanceMoved);
    FUN_140d06e60(apLoadGameBuffer, &kFollowOffset.rotation, sizeof(NiMatrix3));
    FUN_140d06e20(apLoadGameBuffer, &kFollowOffset.translation, sizeof(NiPoint3), sizeof(float));
    ReadScalar(apLoadGameBuffer, kFollowOffset.scale);
    int iactorCauseID = -1;
    ReadScalar(apLoadGameBuffer, iactorCauseID);
    ActorCause *cause = FUN_140699d50(iactorCauseID);
    ActorCause *previous = spActorCause.ptr;
    if (previous != cause) {
        if (cause) _InterlockedIncrement(&cause->refCount);
        spActorCause.ptr = cause;
        if (previous) FUN_140699cc0(previous);
    }
    bool resetProcessed = !Get3D();
    unsigned count = FUN_140d06dc0(apLoadGameBuffer);
    FUN_140fdf0f0(&ImpactsA, count);
    for (unsigned i = 0; i < count; ++i) {
        ImpactData &impact = static_cast<ImpactData *>(ImpactsA.allocator.data)[i];
        FUN_140fc8680(&impact, apLoadGameBuffer);
        if (resetProcessed) impact.processed = false;
    }
    FUN_140d06e20(apLoadGameBuffer, &Velocity, sizeof(Velocity), sizeof(float));
    pExplosion = ReadForm<BGSExplosion>(apLoadGameBuffer);
    ReadScalar(apLoadGameBuffer, fScale);
    pSpell = ReadForm<MagicItem>(apLoadGameBuffer);
    ReadScalar(apLoadGameBuffer, eCastingSource);
    ReadScalar(apLoadGameBuffer, eTargetLimb);
    TESObjectREFR *dropped = ReadForm<TESObjectREFR>(apLoadGameBuffer);
    TESObjectREFR *old = spDroppedRefr.ptr;
    if (old != dropped) {
        if (dropped) _InterlockedIncrement(&dropped->refCount);
        spDroppedRefr.ptr = dropped;
        if (old) {
            BSHandleRefObject *ref = old;
            unsigned remaining = _InterlockedExchangeAdd(&ref->refCount, -1) - 1;
            if (!(remaining & 0x3ff)) ref->DeleteThis();
        }
    }
}
}   // namespace f4m_140fcdaa0
