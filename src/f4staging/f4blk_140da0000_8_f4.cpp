// src/f4staging/f4blk_140da0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSoundHandle.h"
#include <intrin.h>
#include <float.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x140da8870
namespace f4m_140da8870 {
class AIProcess;
class Actor;
class BGSKeyword;
class TESActorBaseData;
class TESObjectREFR;
class TESTopicInfo;
extern bool FUN_140023740(void *aHandle, void *spSmartPointerOut);
extern void FUN_140d84330(Actor *self, class TESObjectREFR *apRef);
extern void FUN_14014a0d0(TESActorBaseData *self, int aeflag);
extern bool FUN_14000ac90(void *aHandle, void *spSmartPointerOut);

extern class BGSKeyword const *FUN_14019bf60();
extern void FUN_140e749c0(AIProcess *self, class Actor *apActor, int aeState);
extern void FUN_140d892e0(Actor *self, bool bNotRunOnceDialogue);
extern void FUN_140e72c50(AIProcess *self, class Actor &arActor);
extern void FUN_140e2a670(AIProcess *self, class Actor &arActor);
extern void FUN_140e3aaf0(AIProcess *self);

extern void FUN_140e3ce90(AIProcess *, float);
extern void FUN_140da7170(Actor *, bool, bool, bool);
extern bool DAT_143795bb8;
extern unsigned DAT_145aa4390;
struct RefObject {
  virtual ~RefObject();
  virtual void DeleteThis();
  long refs;
  void Release() {
    unsigned n = _InterlockedDecrement(&refs);
    if (!(n & 0x3ff))
      DeleteThis();
  }
};
struct Handle {
  unsigned value;
  ~Handle() {}
};
struct KeywordInterface {
  virtual ~KeywordInterface();
  virtual bool HasKeyword(BGSKeyword const *, void *);
};
class TESObjectREFR {
public:
  virtual void VSlot0();
  virtual void VSlot1();
  virtual void VSlot2();
  virtual void VSlot3();
  virtual void VSlot4();
  virtual void VSlot5();
  virtual void VSlot6();
  virtual void VSlot7();
  virtual void VSlot8();
  virtual void VSlot9();
  virtual void VSlot10();
  virtual void VSlot11();
  virtual void VSlot12();
  virtual void VSlot13();
  virtual void VSlot14();
  virtual void VSlot15();
  virtual void VSlot16();
  virtual void VSlot17();
  virtual void VSlot18();
  virtual void VSlot19();
  virtual void VSlot20();
  virtual void VSlot21();
  virtual void VSlot22();
  virtual void VSlot23();
  virtual void VSlot24();
  virtual void VSlot25();
  virtual void VSlot26();
  virtual void VSlot27();
  virtual void VSlot28();
  virtual void VSlot29();
  virtual void VSlot30();
  virtual void VSlot31();
  virtual void VSlot32();
  virtual void VSlot33();
  virtual void VSlot34();
  virtual void VSlot35();
  virtual void VSlot36();
  virtual void VSlot37();
  virtual void VSlot38();
  virtual void VSlot39();
  virtual void VSlot40();
  virtual void VSlot41();
  virtual void VSlot42();
  virtual void VSlot43();
  virtual void VSlot44();
  virtual void VSlot45();
  virtual void VSlot46();
  virtual void VSlot47();
  virtual void VSlot48();
  virtual void VSlot49();
  virtual void VSlot50();
  virtual void VSlot51();
  virtual void VSlot52();
  virtual void VSlot53();
  virtual void VSlot54();
  virtual void VSlot55();
  virtual void VSlot56();
  virtual void VSlot57();
  virtual void VSlot58();
  virtual void VSlot59();
  virtual void VSlot60();
  virtual void VSlot61();
  virtual void VSlot62();
  virtual void VSlot63();
  virtual void VSlot64();
  virtual void VSlot65();
  virtual void VSlot66();
  virtual void VSlot67();
  virtual void VSlot68();
  virtual void VSlot69();
  virtual void VSlot70();
  virtual void VSlot71();
  virtual void VSlot72();
  virtual void VSlot73();
  virtual void VSlot74();
  virtual void VSlot75();
  virtual void VSlot76();
  virtual void VSlot77();
  virtual void VSlot78();
  virtual void VSlot79();
  virtual void VSlot80();
  virtual void VSlot81();
  virtual void VSlot82();
  virtual void VSlot83();
  virtual void VSlot84();
  virtual void VSlot85();
  virtual void VSlot86();
  virtual void VSlot87();
  virtual void VSlot88();
  virtual void VSlot89();
  virtual void VSlot90();
  virtual void VSlot91();
  virtual void VSlot92();
  virtual void VSlot93();
  virtual void VSlot94();
  virtual void VSlot95();
  virtual void VSlot96();
  virtual void VSlot97();
  virtual void VSlot98();
  virtual void VSlot99();
  virtual void VSlot100();
  virtual void VSlot101();
  virtual void VSlot102();
  virtual void VSlot103();
  virtual void VSlot104();
  virtual void VSlot105();
  virtual void VSlot106();
  virtual void VSlot107();
  virtual void VSlot108();
  virtual void VSlot109();
  virtual void VSlot110();
  virtual void VSlot111();
  virtual void VSlot112();
  virtual void VSlot113();
  virtual void VSlot114();
  virtual void VSlot115();
  virtual void VSlot116();
  virtual void VSlot117();
  virtual void VSlot118();
  virtual void VSlot119();
  virtual void VSlot120();
  virtual void VSlot121();
  virtual void VSlot122();
  virtual void VSlot123();
  virtual void VSlot124();
  virtual void VSlot125();
  virtual void VSlot126();
  virtual void VSlot127();
  virtual void VSlot128();
  virtual void VSlot129();
  virtual void VSlot130();
  virtual void VSlot131();
  virtual void VSlot132();
  virtual void VSlot133();
  virtual void VSlot134();
  virtual void VSlot135();
  virtual void VSlot136();
  virtual void VSlot137();
  virtual void VSlot138();
  virtual void VSlot139();
  virtual void VSlot140();
  virtual void VSlot141();
  virtual void VSlot142();
  virtual void VSlot143();
  virtual void VSlot144();
  virtual void VSlot145();
  virtual void VSlot146();
  virtual void VSlot147();
  virtual void VSlot148();
  virtual void VSlot149();
  virtual void VSlot150();
  virtual void VSlot151();
  virtual void VSlot152();
  virtual void VSlot153();
  virtual void VSlot154();
  virtual void VSlot155();
  virtual void VSlot156();
  virtual void VSlot157();
  virtual void VSlot158();
  virtual void VSlot159();
  virtual void VSlot160();
  virtual void VSlot161();
  virtual void VSlot162();
  virtual void VSlot163();
  virtual void VSlot164();
  virtual void VSlot165();
  virtual void VSlot166();
  virtual void VSlot167();
  virtual void VSlot168();
  virtual void VSlot169();
  virtual void VSlot170();
  virtual void VSlot171();
  virtual void VSlot172();
  virtual void VSlot173();
  virtual void VSlot174();
  virtual void VSlot175();
  virtual void VSlot176();
  virtual void VSlot177();
  virtual void VSlot178();
  virtual void VSlot179();
  virtual void VSlot180();
  virtual void VSlot181();
  virtual void VSlot182();
  virtual void VSlot183();
  virtual void VSlot184();
  virtual void VSlot185();
  virtual void VSlot186();
  virtual void VSlot187();
  virtual void VSlot188();
  virtual void VSlot189();
  virtual void VSlot190();
  virtual void VSlot191();
  virtual void VSlot192();
  virtual void VSlot193();
  virtual void VSlot194();
  virtual void VSlot195();
  virtual void VSlot196();
  virtual void VSlot197();
  virtual void VSlot198();
  virtual void VSlot199();
  virtual void VSlot200();
  virtual void VSlot201();
  virtual void VSlot202();
  virtual void KillDying();
  virtual void VSlot204();
  virtual void VSlot205();
  virtual void VSlot206();
  virtual void VSlot207();
  virtual void VSlot208();
  virtual void VSlot209();
  virtual void VSlot210();
  virtual void VSlot211();
  virtual void VSlot212();
  virtual void VSlot213();
  virtual void VSlot214();
  virtual void VSlot215();
  virtual void VSlot216();
  virtual void VSlot217();
  virtual void VSlot218();
  virtual void VSlot219();
  virtual void VSlot220();
  virtual void VSlot221();
  virtual void VSlot222();
  virtual void VSlot223();
  virtual void VSlot224();
  virtual void VSlot225();
  virtual void VSlot226();
  virtual void VSlot227();
  virtual void VSlot228();
  virtual void VSlot229();
  virtual void VSlot230();
  virtual void VSlot231();
  virtual void VSlot232();
  virtual void VSlot233();
  virtual void VSlot234();
  virtual void VSlot235();
  virtual void VSlot236();
  virtual void VSlot237();
  virtual void VSlot238();
  virtual void VSlot239();
  virtual void VSlot240();
  virtual void VSlot241();
  virtual void VSlot242();
  virtual void VSlot243();
  virtual void VSlot244();
  virtual void VSlot245();
  virtual void VSlot246();
  virtual void VSlot247();
  virtual void VSlot248();
  virtual void VSlot249();
  virtual void VSlot250();
  virtual void VSlot251();
  virtual void VSlot252();
  virtual void VSlot253();
  virtual void VSlot254();
  virtual void VSlot255();
  virtual void StopCombat();
  virtual void VSlot257();
  virtual void VSlot258();
  virtual void VSlot259();
  virtual void VSlot260();
  virtual void SetLifeState(int);
  char form[0x18];
  RefObject handleRef;
  char referenceState[0x50 - 0x30];
  KeywordInterface keywords;
  Handle FUN_140411410();
};
struct ActorBase {
  char form[0x68];
  char actorData;
};
class Actor : public TESObjectREFR {
  char referenceData[0xe0 - sizeof(TESObjectREFR)];
  ActorBase *actorBase;
  char actorState[0x2d0 - 0xe8];
  struct ActorFlags {
    unsigned bits;
    void Set(unsigned mask, bool on) {
      if (on)
        bits |= mask;
      else
        bits &= ~mask;
    }
    bool Test(unsigned mask) const { return (bits & mask) != 0; }
  } m_uFlags;
  char position[0x300 - 0x2d4];
  AIProcess *pCurrentProcess;
  char processState[0x328 - 0x308];
  void *pCombatController;
  char combatState[0x384 - 0x330];
  unsigned hMyKiller;
  char killerState[0x43c - 0x388];
  unsigned uiFlags;
  bool Flag2(unsigned bit) const { return (uiFlags & (1u << bit)) != 0; }
  bool GetFlag(unsigned bit) const { return m_uFlags.Test(1u << bit); }

public:
  void DoDeathStuff();
};
template <class T> struct NiPointer {
  T *ptr;
  NiPointer() : ptr(0) {}
  explicit NiPointer(Handle const &handle) : ptr(0) {
    FUN_14000ac90((void *)&handle, this);
  }
  ~NiPointer() {
    if (ptr)
      ptr->handleRef.Release();
  }
};
extern void FUN_140435740(NiPointer<TESObjectREFR> const &,
                          NiPointer<TESObjectREFR> const &);
// src: PC_PDB_2019 0x140da8870
void Actor::DoDeathStuff() {
  bool essential = DAT_143795bb8 ? Flag2(18) : false;
  if (essential)
    return;
  if (GetFlag(23)) {
    SetLifeState(2);
    return;
  }
  m_uFlags.Set(1u << 23, true);
  KillDying();
  if (GetFlag(2)) {
    Actor *resolved = 0;
    FUN_140023740(&hMyKiller, &resolved);
    NiPointer<Actor> spkiller;
    spkiller.ptr = resolved;
    if (spkiller.ptr)
      FUN_140d84330(this, spkiller.ptr);
  }
  if (hMyKiller == DAT_145aa4390 && GetFlag(2) && actorBase)
    FUN_14014a0d0(reinterpret_cast<TESActorBaseData *>(&actorBase->actorData),
                  0);
  {
    Handle killer = {hMyKiller};
    FUN_140435740(NiPointer<TESObjectREFR>(FUN_140411410()),
                  NiPointer<TESObjectREFR>(killer));
  }
  SetLifeState(2);
  if (pCombatController)
    StopCombat();
  if (pCurrentProcess) {
    FUN_140e3ce90(pCurrentProcess, FLT_MAX);
    BGSKeyword const *keyword = FUN_14019bf60();
    if (!keywords.HasKeyword(keyword, 0))
      FUN_140e749c0(pCurrentProcess, this, 0);
    FUN_140d892e0(this, false);
    FUN_140e72c50(pCurrentProcess, *this);
    FUN_140e2a670(pCurrentProcess, *this);
    FUN_140e3aaf0(pCurrentProcess);
  }
  FUN_140da7170(this, false, true, false);
}
}   // namespace f4m_140da8870

// @f4 0x140da8ba0
namespace f4m_140da8ba0 {
class AIProcess;
class hknpBSWorld;
class bhkNPCollisionObject {};
class bhkCharacterController : public bhkNPCollisionObject {};
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
};
class TESRace {
public:
  char raceData[0x1a0];
  unsigned flags;
  bool HasFlag(unsigned bit) const { return (flags >> bit) & 1; }
};
class TESObjectREFR {};
class Actor : public TESObjectREFR {
public:
  struct Dispatch {
    void *preceding[90];
    bool (*allowsPitch)(Actor *);
  } *vtable;
  char referenceState[0x2f8];
  AIProcess *pCurrentProcess;
  char actorState[0x110];
  TESRace *pRace;
  void SetRotation(const NiPoint3 &);
};
extern Actor *DAT_1459d6fd0;
extern __declspec(thread) bool DAT_146a8d539;
extern const hkVector4f DAT_142c66a90, DAT_142c68f30, DAT_142c4c7e0,
    DAT_143828470;
extern class bhkCharacterController *FUN_140e72d50(AIProcess *self);
extern class hknpBSWorld *FUN_141d7f860(bhkNPCollisionObject const *self);
extern void FUN_141d6d890(hknpBSWorld const *self);
extern void FUN_14169a0a0(hkQuaternionf *self, class hkVector4f const &axis,
                          float angle);
extern void FUN_141d9a9d0(bhkCharacterController *self,
                          class hkQuaternionf const &arRotZ, bool abForceWarp);
extern bool FUN_141d7fa50(bhkNPCollisionObject *self,
                          class hkVector4f const &arAngVel);
extern void FUN_141d6d8f0(hknpBSWorld const *self);
extern void FUN_141d6d8b0(hknpBSWorld const *self);
extern void FUN_14040bd70(TESObjectREFR *self, class NiPoint3 const &arPoint);
class WorldLock {
  hknpBSWorld *world;
  enum Mode { Read, Write, None } mode;

public:
  explicit WorldLock(hknpBSWorld *w) : world(w), mode(Write) {
    if (!DAT_146a8d539) {
      if (world)
        FUN_141d6d890(world);
    } else {
      world = 0;
      mode = None;
    }
  }
  ~WorldLock() {
    if (world) {
      if (mode == Read)
        FUN_141d6d8f0(world);
      else
        FUN_141d6d8b0(world);
    }
  }
};
// src: PC_PDB_2019 0x140da8ba0
void Actor::SetRotation(const NiPoint3 &arRot) {
  if (pCurrentProcess) {
    bhkCharacterController *controller = FUN_140e72d50(pCurrentProcess);
    if (controller) {
      WorldLock lock(FUN_141d7f860(controller));
      hkQuaternionf yawRot, pitchRot, rollRot, rotation;
      FUN_14169a0a0(&yawRot, hkVector4f(DAT_142c66a90), arRot.z);
      FUN_14169a0a0(&pitchRot, hkVector4f(DAT_142c68f30), arRot.x);
      FUN_14169a0a0(&rollRot, hkVector4f(DAT_142c4c7e0), arRot.y);
      rotation.setMul(yawRot, pitchRot);
      rotation.mul(rollRot);
      FUN_141d9a9d0(controller, rotation, true);
      FUN_141d7fa50(controller, DAT_143828470);
    }
  }
  NiPoint3 rot(arRot);
  if (pRace) {
    if (this != DAT_1459d6fd0 && !vtable->allowsPitch(this))
      rot.x = 0;
    if (pRace->HasFlag(4))
      rot.y = 0;
  }
  FUN_14040bd70(this, rot);
}
}   // namespace f4m_140da8ba0

// @f4 0x140da8ed0
#pragma push_macro("RESERVED_VIRTUALS_4")
#pragma push_macro("RESERVED_VIRTUALS_8")
namespace f4m_140da8ed0 {
class Actor;
class AIProcess;
class BGSScene;
class DialogueItem;
class DialogueResponse;
class ExtraDataList;
class HandleManager;
class NiAVObject;
class TESObjectREFR;
class TESTopic;

extern uint32_t DAT_1438cce04;

struct SmartPtr_14000ac90
{
    TESObjectREFR* pointer;
};

// Owns the single reference acquired by the handle resolver.
class ResolvedReference
{
public:
    explicit ResolvedReference(TESObjectREFR* reference) : pointer(reference) {}
    ResolvedReference(ResolvedReference&& other) : pointer(other.pointer) { other.pointer = nullptr; }
    ~ResolvedReference();

    TESObjectREFR* pointer;

private:
    ResolvedReference(const ResolvedReference&);
    ResolvedReference& operator=(const ResolvedReference&);
};

bool ResolveHandle_14000ac90(const unsigned int* handle, SmartPtr_14000ac90& result);

// The handle manager supplies the invalid value and owns the packed handle format.
template <unsigned int IndexBits = 21, unsigned int AgeBits = 5>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : value(DAT_1438cce04) {}
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}

    ResolvedReference get() const
    {
        SmartPtr_14000ac90 result = {nullptr};
        ResolveHandle_14000ac90(&handle.value, result);
        return ResolvedReference(result.pointer);
    }

    uint32_t Value() const { return handle.value; }

    bool operator==(const BSPointerHandle& other) const { return handle.value == other.handle.value; }

private:
    Handle handle;
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
typedef BSPointerHandle<Actor> ActorHandle;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* object);
};

enum ACTOR_SOUND_HANDLE
{
    kDialogueSound = 0
};

enum TOPIC_INFO_RESULT_SCRIPT
{
    kEndResult = 1
};

extern "C" bool FUN_141ac81f0(const BSSoundHandle* sound); // Sound handle validity.

class AIProcess
{
public:
    const BSSoundHandle& GetSoundHandle(ACTOR_SOUND_HANDLE slot) const;
    void StopSoundHandle(ACTOR_SOUND_HANDLE slot);
    void SetDoingSayTo(bool doingSayTo);
    void SetGreetingFlag(bool greeting);
    void ClearLipAnim(Actor* actor);
    DialogueItem* GetGreetingInfo();
    void ClearGreetingInfoData();
    void SetLastGreeted(ObjectRefHandle target);
    void ClearActionHeadTrackTarget(Actor* actor, bool clear);
    void CleanUpGreetingInfo();
    void ResetFaceData(Actor& actor, float transition);
};

extern "C" void FUN_140e39150(AIProcess* process, bool enabled);

class ExtraDataList
{
public:
    DialogueItem* GetExtraSayToTopicDialogueItem();
};

bool RemoveSayToTopicInfoExtraData(ExtraDataList* extra);

class TESTopicInfo
{
public:
    BGSScene* RunResult(TOPIC_INFO_RESULT_SCRIPT type, ObjectRefHandle speaker, bool immediate);

    unsigned char unmodeledTopicInfo[0x44];
    uint16_t endFlags;

    bool EndsScene() const { return ((endFlags >> 6) & 1) != 0; }
};

class DialogueItem
{
public:
    bool HasNextResponse() const;
    DialogueResponse* GetCurrentResponse() const;
    bool NextResponse();
    void RunResult(TOPIC_INFO_RESULT_SCRIPT type, bool immediate);
    void RunStartSceneOnEndResult();

    unsigned char unmodeledResponses[0x18];
    TESTopicInfo* info;
    TESTopic* topic;
};

extern "C" BGSScene* FUN_14042b5a0(TESTopic* topic); // Scene associated with the dialogue topic.

class BGSScene
{
public:
    enum { kDialogueFinished = 0x100000 };
    unsigned char unmodeledSceneData[0x28];
    uint32_t flags;
};

struct DialogueRuntimeState
{
    unsigned char unmodeledRuntimeData[0x360];
    uint32_t flags;

    bool SuppressesDialogueResults() const { return ((flags >> 1) & 1) != 0; }
};

extern DialogueRuntimeState* DAT_145a73360;

class SubtitleManager
{
public:
    void HideSubtitle(TESObjectREFR* reference);
    void KillSubtitles();
};

class MenuTopicManager
{
public:
    void SetLastSpeaker(Actor* speaker);

    unsigned char unmodeledMenuData[0x18];
    ActorHandle lastSpeaker;
};

extern SubtitleManager* DAT_1458d0ae0;
extern MenuTopicManager* DAT_1458ceb30;

// These declarations preserve the primary vtable slots of the recovered methods.
#define RESERVED_VIRTUALS_4(group) virtual void Reserved##group##A(); virtual void Reserved##group##B(); virtual void Reserved##group##C(); virtual void Reserved##group##D()
#define RESERVED_VIRTUALS_8(group) RESERVED_VIRTUALS_4(group##First); RESERVED_VIRTUALS_4(group##Second)

class TESForm
{
public:
    virtual ~TESForm();
    RESERVED_VIRTUALS_8(Form01);
    RESERVED_VIRTUALS_8(Form09);
    RESERVED_VIRTUALS_8(Form17);
    RESERVED_VIRTUALS_8(Form25);
    RESERVED_VIRTUALS_8(Form33);
    RESERVED_VIRTUALS_8(Form41);
    RESERVED_VIRTUALS_8(Form49);
    RESERVED_VIRTUALS_8(Form57);
    RESERVED_VIRTUALS_8(Form65);
    virtual void ReservedForm73();

    enum FormType : uint8_t { kActorForm = 0x41 };
    unsigned char unmodeledFormData[0x12];
    FormType formType;
    unsigned char unmodeledFormTail[5];
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    bool HasReferences() const { return (refCount & 0x3ff) != 0; }

    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&refCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }

private:
    long refCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    RESERVED_VIRTUALS_8(Reference74);
    RESERVED_VIRTUALS_8(Reference82);
    virtual void ReservedReference90();
    virtual void ReservedReference91();
    virtual BGSScene* GetScene();
    virtual void ReservedReference93();
    virtual void ReservedReference94();
    virtual void ReservedReference95();
    virtual void ReservedReference96();
    virtual void StopCurrentDialogue(bool killSubtitles);
    RESERVED_VIRTUALS_8(Reference98);
    RESERVED_VIRTUALS_8(Reference106);
    RESERVED_VIRTUALS_8(Reference114);
    RESERVED_VIRTUALS_8(Reference122);
    RESERVED_VIRTUALS_8(Reference130);
    virtual void ReservedReference138();
    virtual void ReservedReference139();
    virtual NiAVObject* Get3D() const;
    RESERVED_VIRTUALS_8(Reference141);
    RESERVED_VIRTUALS_8(Reference149);
    RESERVED_VIRTUALS_8(Reference157);
    RESERVED_VIRTUALS_8(Reference165);
    RESERVED_VIRTUALS_8(Reference173);
    RESERVED_VIRTUALS_8(Reference181);
    RESERVED_VIRTUALS_8(Reference189);
    virtual void ReservedReference197();

    Actor* AsActor();
    ObjectRefHandle GetHandle();
    void SetSceneDialogueActionsComplete();

    unsigned char unmodeledReferenceData[0xd0];
    ExtraDataList* extraList;
    unsigned char unmodeledReferenceTail[0x148];
};

extern "C" void FUN_14047f6e0(TESObjectREFR* reference, TESTopic* topic); // Set the Say To topic.

class Actor : public TESObjectREFR
{
public:
    void StopCurrentDialogue(bool killSubtitles) override;
    RESERVED_VIRTUALS_8(Actor198);
    RESERVED_VIRTUALS_8(Actor206);
    RESERVED_VIRTUALS_8(Actor214);
    RESERVED_VIRTUALS_8(Actor222);
    RESERVED_VIRTUALS_8(Actor230);
    RESERVED_VIRTUALS_8(Actor238);
    RESERVED_VIRTUALS_8(Actor246);
    RESERVED_VIRTUALS_8(Actor254);
    RESERVED_VIRTUALS_8(Actor262);
    virtual void ReservedActor270();
    virtual void ReservedActor271();
    virtual void ReservedActor272();
    virtual void ReservedActor273();
    virtual void SetDialogueReady(bool ready);

    ActorHandle GetActorHandle()
    {
        if (!HasReferences())
            return ActorHandle();
        return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(this);
    }

    ObjectRefHandle GetHeadingTarget();

    enum ActorFlags
    {
        kDialogueEnded = 0x180,
        kSayToEnded = 0x400
    };

    struct ActorFlagSet
    {
        uint32_t value;

        void Set(ActorFlags flag) { value |= flag; }
    };

    AIProcess* GetCurrentProcess() const { return currentProcess; }

    enum DialogueFlags
    {
        kActiveDialogue = 0x1,
        kPendingDialogue = 0x40
    };

    unsigned char unmodeledActorData[0x80];
    ActorFlagSet actorFlags;
    unsigned char unmodeledActorProcessData[0x2c];
    AIProcess* currentProcess;
    unsigned char unmodeledActorDialogueData[0x74];
    ObjectRefHandle dialogueTarget;
    unsigned char unmodeledActorDialogueTimers[0xc];
    float dialogueTime;
    float dialogueDelay;
    unsigned char unmodeledActorDialogueState[0xac];
    uint32_t dialogueFlags;

    bool IsMenuDialogue() const { return ((dialogueFlags >> 3) & 1) != 0; }
    bool SkipsEndResult() const { return ((dialogueFlags >> 1) & 1) != 0; }
};

#undef RESERVED_VIRTUALS_8
#undef RESERVED_VIRTUALS_4

class PlayerCharacter : public Actor
{
public:
    void ResetPlayerGreetFlag();
};

extern PlayerCharacter* DAT_145aa4388;
extern const float DAT_142c67568; // Face-morph reset transition.

inline Actor* TESObjectREFR::AsActor()
{
    return formType == kActorForm ? static_cast<Actor*>(this) : nullptr;
}

inline ResolvedReference::~ResolvedReference()
{
    if (pointer)
        pointer->DecRefCount();
}

// src: Actor primary vtable and shared symbol map
void Actor::StopCurrentDialogue(bool killSubtitles)
{
    if (currentProcess)
    {
        const BSSoundHandle sound = currentProcess->GetSoundHandle(kDialogueSound);
        if (FUN_141ac81f0(&sound) || !(dialogueTime <= 0.0f) || killSubtitles)
        {
            TESTopicInfo* sayToInfo = nullptr;
            DialogueItem* sayTo = extraList->GetExtraSayToTopicDialogueItem();
            if (sayTo)
                sayToInfo = sayTo->info;
            FUN_14047f6e0(this, nullptr);
            RemoveSayToTopicInfoExtraData(extraList);

            if (sayToInfo)
            {
                if (!DAT_145a73360->SuppressesDialogueResults())
                    sayToInfo->RunResult(kEndResult, GetHandle(), false);
                actorFlags.Set(kSayToEnded);
                GetCurrentProcess()->SetDoingSayTo(false);

                if (GetScene() && !sayTo->HasNextResponse() && sayTo->info->EndsScene())
                {
                    TESTopic* topic = sayTo->topic;
                    if (GetScene() == FUN_14042b5a0(topic))
                        GetScene()->flags |= BGSScene::kDialogueFinished;
                }
            }

            currentProcess->StopSoundHandle(kDialogueSound);
            currentProcess->SetGreetingFlag(false);
            currentProcess->ClearLipAnim(this);

            if (IsMenuDialogue())
            {
                DAT_1458d0ae0->HideSubtitle(this);
                DialogueItem* greeting = currentProcess->GetGreetingInfo();
                if (greeting && !DAT_145a73360->SuppressesDialogueResults())
                {
                    if (!SkipsEndResult())
                        greeting->RunResult(kEndResult, false);
                    greeting->RunStartSceneOnEndResult();

                    TESTopicInfo* greetingInfo = greeting->info;
                    if (GetScene() && greetingInfo && !greeting->HasNextResponse() && greeting->info->EndsScene())
                    {
                        TESTopic* topic = greeting->topic;
                        if (GetScene() == FUN_14042b5a0(topic))
                            GetScene()->flags |= BGSScene::kDialogueFinished;
                    }
                    greeting->NextResponse();
                    SetSceneDialogueActionsComplete();
                    currentProcess->ClearGreetingInfoData();
                }
                const uint32_t thisHandle = GetActorHandle().Value();
                if (DAT_1458ceb30->lastSpeaker.Value() == thisHandle)
                    DAT_1458ceb30->SetLastSpeaker(nullptr);
            }
            else
            {
                DialogueItem* greeting = currentProcess->GetGreetingInfo();
                if (greeting && !DAT_145a73360->SuppressesDialogueResults())
                {
                    if (!SkipsEndResult())
                        greeting->RunResult(kEndResult, false);
                    greeting->RunStartSceneOnEndResult();
                    greeting->NextResponse();
                }
                if (!greeting || !greeting->GetCurrentResponse())
                {
                    SetSceneDialogueActionsComplete();
                    const ResolvedReference& headingTarget = GetHeadingTarget().get();
                    if (TESObjectREFR* headingReference = headingTarget.pointer)
                    {
                        Actor* other = headingReference->AsActor();
                        if (other && other->currentProcess && other != DAT_145aa4388)
                        {
                            other->currentProcess->SetLastGreeted(ObjectRefHandle());
                            other->currentProcess->ClearActionHeadTrackTarget(other, true);
                        }
                    }
                    currentProcess->ClearActionHeadTrackTarget(this, true);

                    // Resolve from a copy of the actor's stored handle.
                    const ObjectRefHandle target = dialogueTarget;
                    const ResolvedReference& lastGreeted = target.get();
                    TESObjectREFR* lastGreetedReference = lastGreeted.pointer;
                    if (lastGreetedReference == DAT_145aa4388)
                        DAT_145aa4388->ResetPlayerGreetFlag();
                    currentProcess->CleanUpGreetingInfo();
                    if (DAT_1458ceb30->lastSpeaker == GetActorHandle())
                        DAT_1458ceb30->SetLastSpeaker(nullptr);
                }

                if (killSubtitles)
                    DAT_1458d0ae0->KillSubtitles();
                else
                    DAT_1458d0ae0->HideSubtitle(this);
            }

            if (Get3D())
                currentProcess->ResetFaceData(*this, DAT_142c67568);
        }
        currentProcess->ClearLipAnim(this);
        FUN_140e39150(currentProcess, false);
    }

    SetDialogueReady(true);
    actorFlags.Set(kDialogueEnded);
    dialogueFlags &= ~(kActiveDialogue | kPendingDialogue);
    dialogueTime = -1.0f;
    dialogueDelay = 0.0f;
}
}   // namespace f4m_140da8ed0
#pragma pop_macro("RESERVED_VIRTUALS_4")
#pragma pop_macro("RESERVED_VIRTUALS_8")
