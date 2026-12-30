// Functions of shared/tesforms/character/BGSScene in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <float.h>
#include <intrin.h>
#include <math.h>
#include "shared/HandleManager.h"
#include "BSPointerHandle.h"
#include "shared/BGSSceneAction.h"
#include "types/TESConditionItem.h"
#include "types/MenuTopicManager.h"
#include "types/TESObjectCELL.h"

// @f4 0x14058d1b0  shared/tesforms/character/BGSScene.cpp:1313
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_BGSScene_RunScene {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  template <class H> explicit NiPointer(const H &handle) throw();

  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void reset() throw() {
    if (ptr) {
      NiPointer previous;
      previous.ptr = ptr;
      ptr = 0;
    }
  }
  void Set(T *const &value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};


struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class BGSScene;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  virtual void unresolved_vfunc_74();
  virtual void unresolved_vfunc_75();
  virtual void unresolved_vfunc_76();
  virtual void unresolved_vfunc_77();
  virtual void unresolved_vfunc_78();
  virtual void unresolved_vfunc_79();
  virtual void unresolved_vfunc_80();
  virtual void unresolved_vfunc_81();
  virtual void unresolved_vfunc_82();
  virtual void unresolved_vfunc_83();
  virtual void unresolved_vfunc_84();
  virtual void unresolved_vfunc_85();
  virtual void unresolved_vfunc_86();
  virtual void unresolved_vfunc_87();
  virtual void unresolved_vfunc_88();
  virtual void unresolved_vfunc_89();
  virtual void unresolved_vfunc_90();
  virtual void unresolved_vfunc_91();
  virtual BGSScene *GetCurrentScene() const throw();
  virtual void SetCurrentScene(BGSScene *scene) throw();
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.reset();
    return out.ptr != 0;
  }
};
template <class T>
template <class H>
NiPointer<T>::NiPointer(const H &handle) throw() : ptr(0) {
  BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle,
                                                                     *this);
}
template <class T, class Alloc = BSTArrayHeapAllocator>
class BSTArray : public Alloc, public BSTArrayBase {
public:
  const T &operator[](unsigned int i) const {
    return static_cast<const T *>(this->QBuffer())[i];
  }
};

class TESQuest {
public:
  ObjectHandle GetAliasedRef(unsigned int aiAliasID) const;
};
class Actor : public TESObjectREFR {
public:
  virtual void unresolved_vfunc_94();
  virtual void unresolved_vfunc_95();
  virtual void unresolved_vfunc_96();
  virtual void unresolved_vfunc_97();
  virtual void unresolved_vfunc_98();
  virtual void unresolved_vfunc_99();
  virtual void unresolved_vfunc_100();
  virtual void unresolved_vfunc_101();
  virtual void unresolved_vfunc_102();
  virtual void unresolved_vfunc_103();
  virtual void unresolved_vfunc_104();
  virtual void unresolved_vfunc_105();
  virtual void unresolved_vfunc_106();
  virtual void unresolved_vfunc_107();
  virtual void unresolved_vfunc_108();
  virtual void unresolved_vfunc_109();
  virtual void unresolved_vfunc_110();
  virtual void unresolved_vfunc_111();
  virtual void unresolved_vfunc_112();
  virtual void unresolved_vfunc_113();
  virtual void unresolved_vfunc_114();
  virtual void unresolved_vfunc_115();
  virtual void unresolved_vfunc_116();
  virtual void unresolved_vfunc_117();
  virtual void unresolved_vfunc_118();
  virtual void unresolved_vfunc_119();
  virtual void unresolved_vfunc_120();
  virtual void unresolved_vfunc_121();
  virtual void unresolved_vfunc_122();
  virtual void unresolved_vfunc_123();
  virtual void unresolved_vfunc_124();
  virtual void unresolved_vfunc_125();
  virtual void unresolved_vfunc_126();
  virtual void unresolved_vfunc_127();
  virtual void unresolved_vfunc_128();
  virtual void unresolved_vfunc_129();
  virtual void unresolved_vfunc_130();
  virtual void unresolved_vfunc_131();
  virtual void unresolved_vfunc_132();
  virtual void unresolved_vfunc_133();
  virtual void unresolved_vfunc_134();
  virtual void unresolved_vfunc_135();
  virtual void unresolved_vfunc_136();
  virtual void unresolved_vfunc_137();
  virtual void unresolved_vfunc_138();
  virtual void unresolved_vfunc_139();
  virtual void unresolved_vfunc_140();
  virtual void unresolved_vfunc_141();
  virtual void unresolved_vfunc_142();
  virtual void unresolved_vfunc_143();
  virtual void unresolved_vfunc_144();
  virtual void unresolved_vfunc_145();
  virtual void unresolved_vfunc_146();
  virtual void unresolved_vfunc_147();
  virtual void unresolved_vfunc_148();
  virtual void unresolved_vfunc_149();
  virtual void unresolved_vfunc_150();
  virtual void unresolved_vfunc_151();
  virtual void unresolved_vfunc_152();
  virtual void unresolved_vfunc_153();
  virtual void unresolved_vfunc_154();
  virtual void unresolved_vfunc_155();
  virtual void unresolved_vfunc_156();
  virtual void unresolved_vfunc_157();
  virtual void unresolved_vfunc_158();
  virtual void unresolved_vfunc_159();
  virtual void unresolved_vfunc_160();
  virtual void unresolved_vfunc_161();
  virtual void unresolved_vfunc_162();
  virtual void unresolved_vfunc_163();
  virtual void unresolved_vfunc_164();
  virtual void unresolved_vfunc_165();
  virtual void unresolved_vfunc_166();
  virtual void unresolved_vfunc_167();
  virtual void unresolved_vfunc_168();
  virtual void unresolved_vfunc_169();
  virtual void unresolved_vfunc_170();
  virtual void unresolved_vfunc_171();
  virtual void unresolved_vfunc_172();
  virtual void unresolved_vfunc_173();
  virtual void unresolved_vfunc_174();
  virtual void unresolved_vfunc_175();
  virtual void unresolved_vfunc_176();
  virtual void unresolved_vfunc_177();
  virtual void unresolved_vfunc_178();
  virtual void unresolved_vfunc_179();
  virtual void unresolved_vfunc_180();
  virtual void unresolved_vfunc_181();
  virtual void unresolved_vfunc_182();
  virtual void unresolved_vfunc_183();
  virtual void unresolved_vfunc_184();
  virtual void unresolved_vfunc_185();
  virtual void unresolved_vfunc_186();
  virtual void unresolved_vfunc_187();
  virtual void unresolved_vfunc_188();
  virtual void unresolved_vfunc_189();
  virtual void unresolved_vfunc_190();
  virtual void unresolved_vfunc_191();
  virtual void unresolved_vfunc_192();
  virtual void unresolved_vfunc_193();
  virtual void unresolved_vfunc_194();
  virtual void unresolved_vfunc_195();
  virtual void unresolved_vfunc_196();
  virtual void unresolved_vfunc_197();
  virtual void unresolved_vfunc_198();
  virtual void unresolved_vfunc_199();
  virtual void unresolved_vfunc_200();
  virtual void unresolved_vfunc_201();
  virtual void unresolved_vfunc_202();
  virtual void unresolved_vfunc_203();
  virtual void unresolved_vfunc_204();
  virtual void unresolved_vfunc_205();
  virtual void unresolved_vfunc_206();
  virtual void unresolved_vfunc_207();
  virtual void unresolved_vfunc_208();
  virtual void unresolved_vfunc_209();
  virtual void unresolved_vfunc_210();
  virtual void unresolved_vfunc_211();
  virtual void unresolved_vfunc_212();
  virtual void unresolved_vfunc_213();
  virtual void unresolved_vfunc_214();
  virtual void unresolved_vfunc_215();
  virtual void unresolved_vfunc_216();
  virtual void unresolved_vfunc_217();
  virtual void unresolved_vfunc_218();
  virtual void unresolved_vfunc_219();
  virtual void unresolved_vfunc_220();
  virtual void unresolved_vfunc_221();
  virtual void SetInDialoguewithPlayer(bool);
};
class PlayerCharacter : public Actor {
public:
  char playerState[0xd70 - sizeof(Actor)];
  BGSScene *pAllowDialogueCameraScene;
};
extern PlayerCharacter *pPlayer_2;
struct ConditionCheckParams {
  void *conditions[0x68 / 8];
  ConditionCheckParams(TESObjectREFR *, TESObjectREFR *, const TESForm *);
};
struct TESCondition {
  TESConditionItem* pHead;
  bool IsTrue(ConditionCheckParams &) const;
};
class BGSScenePhase {
public:
  TESCondition StartConditions, CompletionConditions;
  unsigned short iPhaseFlags;
  bool bActive, bScriptEndRun, bRunEnd;
  bool IsOptional() const { return (iPhaseFlags & 1) != 0; }
  bool StartPhase(BGSScene *, unsigned);
  bool EndPhase(BGSScene *, unsigned, bool);
};
extern MenuTopicManager *BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern void MenuTopicManager_ComputeCenterPoint(MenuTopicManager *);
extern BGSScene *PlayerCharacter_QSceneAllowsDialogueCamera(PlayerCharacter *);
extern float TESObjectREFR_GetDistanceFromPoint(const TESObjectREFR *, const NiPoint3 &);
extern bool BGSScene_QPlayerDialogueScene(const BGSScene *);
extern const float real_7f7fffff;
extern float appTimer_fDelta;
extern const BSTArray<unsigned> &BGSScene_GetActors(const BGSScene *);
class BGSScene : public TESForm {
  void *keywordInterface;
  struct SceneFlags {
    unsigned bits;
    bool Test(unsigned n) const { return (bits >> n) & 1; }
    void Clear(unsigned n) { bits &= ~(1u << n); }
  };
  SceneFlags m_uFlags;
  BSTArray<BGSScenePhase *> PhasesA;
  BSTArray<unsigned> ActorsA, ActorFlagsA, ActorProgressionFlagsA;
  BSTArray<class BGSSceneAction *> ActionsA;
  TESQuest *pParentQuest;
  BGSScene *pTemplateScene;
  unsigned uiFlags;
  TESCondition RepeatConditions;
  unsigned iSpeakerID, iCurrentActivePhase, iStartPhase;
  float fRandomSceneTimer;
  bool flag(unsigned bit) const { return m_uFlags.Test(bit); }
  bool dataFlag(unsigned bit) const { return ((uiFlags >> bit) & 1) != 0; }
  __forceinline bool IsPlayerDialogue() const {
    if (pTemplateScene)
      return BGSScene_QPlayerDialogueScene(pTemplateScene);
    return dataFlag(5);
  }

protected:
  void StopAllActions();

public:
  void SetSceneActive(bool);
  bool QAllowDialogueCamera() const;
  NiPoint3 FindSceneCenterPoint(bool);

protected:
  void UpdateCurrentPhaseActions();

public:
  const BSTArray<unsigned> &GetActors() const;

public:
  void RunScene() throw();
};
// src: PC_PDB_2019 0x14058d1b0
void BGSScene::RunScene() throw() {
  if (iCurrentActivePhase == ~0u || !flag(0) || flag(2))
    return;
  if (iStartPhase != ~0u) {
    iCurrentActivePhase = iStartPhase;
    iStartPhase = ~0u;
  }
  if (iCurrentActivePhase >= PhasesA.size) {
    if (fRandomSceneTimer > 0 && fRandomSceneTimer != real_7f7fffff) {
      fRandomSceneTimer -= appTimer_fDelta;
    } else {
      fRandomSceneTimer = FLT_MAX;
      if (dataFlag(3)) {
        ConditionCheckParams paramdata(0, 0, this);
        if (RepeatConditions.IsTrue(paramdata)) {
          iCurrentActivePhase = 0;
          m_uFlags.Clear(1);
          StopAllActions();
        } else
          SetSceneActive(false);
      } else
        SetSceneActive(false);
    }
  } else {
    if (!pPlayer_2->GetCurrentScene() && QAllowDialogueCamera()) {
      BGSScene *other = PlayerCharacter_QSceneAllowsDialogueCamera(pPlayer_2);
      if (!other)
        pPlayer_2->pAllowDialogueCameraScene = this;
      else if (other != this) {
        PlayerCharacter *player = pPlayer_2;
        float previous =
            TESObjectREFR_GetDistanceFromPoint(player, other->FindSceneCenterPoint(false));
        float current = TESObjectREFR_GetDistanceFromPoint(player, FindSceneCenterPoint(false));
        if (previous > current)
          pPlayer_2->pAllowDialogueCameraScene = this;
      }
    }
    BGSScenePhase *phase = PhasesA[iCurrentActivePhase];
    if (phase) {
      if (!phase->bActive) {
        if ((!phase->IsOptional() && flag(9)) ||
            (phase->IsOptional() && !flag(9)) ||
            (!phase->StartPhase(this, iCurrentActivePhase) &&
             !phase->bScriptEndRun))
          ++iCurrentActivePhase;
      } else {
        UpdateCurrentPhaseActions();
        if (phase->EndPhase(this, iCurrentActivePhase, flag(1))) {
          if (IsPlayerDialogue())
            MenuTopicManager_ComputeCenterPoint(BSTSingletonSDMBase_pinstanceS_MenuTopicManager);
          ++iCurrentActivePhase;
          m_uFlags.Clear(1);
        }
      }
    }
  }
  BGSScene *parent = pTemplateScene;
  bool dialogue;
  if (parent)
    dialogue = BGSScene_QPlayerDialogueScene(parent);
  else
    dialogue = dataFlag(5);
  if (dialogue && flag(0)) {
    const BSTArray<unsigned> &actors = parent ? BGSScene_GetActors(parent) : ActorsA;
    for (unsigned i = 0; i < actors.size; ++i) {
      NiPointer<TESObjectREFR> spref(pParentQuest->GetAliasedRef(actors[i]));
      if (spref.ptr) {
        Actor *actor =
            spref.ptr->cFormType == 65 ? static_cast<Actor *>(spref.ptr) : 0;
        if (actor)
          actor->SetInDialoguewithPlayer(!flag(2));
      }
    }
  }
}
}   // namespace ns_BGSScene_RunScene
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x14058e050  shared/tesforms/character/BGSScene.cpp:2170
namespace ns_BGSScene_SetSceneRandomDialoguePack {
class Actor;
class TESObjectREFR;
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() {
    unsigned count = _InterlockedDecrement(&refCount);
    if (!(count & 0x3ff))
      DeleteThis();
  }
};
template <unsigned Bits, unsigned Age> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Base> class BSPointerHandle : public Base {
public:
  BSPointerHandle() { value = 0; }
  BSPointerHandle(const BSPointerHandle &other) { value = other.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
class TESForm {
public:
  virtual ~TESForm() throw();
  char formData[8];
  unsigned formFlags, formID;
  char formState[2];
  unsigned char formType;
  char formEnd[5];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  struct Methods {
    void *formMethods[192];
    bool (*IsDead)(TESObjectREFR *, bool);
  };
  bool IsDead(bool notInProcess) {
    return (*reinterpret_cast<Methods **>(this))->IsDead(this, notInProcess);
  }
  char referenceState[0x88];
  TESObjectCELL *pParentCell;
  char rotation[16];
  NiPoint3 location;
  char referenceTail[0x110 - 0xdc];
  bool HasFormFlag(unsigned bit) const { return ((formFlags >> bit) & 1) != 0; }
};
class AIProcess {
public:
  void SetQueuedDialogueTarget(ActorHandle) throw();
};
class Actor : public TESObjectREFR {
public:
  char magicTarget[0x18];
  void *movement;
  char processState[0x300 - 0x130];
  AIProcess *pCurrentProcess;
  char runtime[0x43c - 0x308];
  unsigned dialogueFlags;
  ActorHandle GetActorHandle() throw();
};

class TESQuest {
public:
  ObjectHandle GetAliasedRef(unsigned) const throw();
};
class BGSScene;
struct ActorMethods {
  void *beforeScene[0x2e0 / 8];
  BGSScene *(*GetScene)(Actor *);
  void *before3D[(0x460 - 0x2e8) / 8];
  void *(*Get3D)(Actor *);
};
template <class T> struct SceneArray : BSTArrayHeapAllocator, BSTArrayBase {
  bool empty() const { return size == 0; }
  T *begin() const { return empty() ? 0 : static_cast<T *>(data); }
  T *end() const { return empty() ? 0 : static_cast<T *>(data) + size; }
};
class BGSScene {
public:
  char formAndKeywords[0x28];
  unsigned m_uFlags;
  SceneArray<void *> PhasesA;
  SceneArray<unsigned> ActorsA, ActorFlagsA, ActorProgressionFlagsA;
  SceneArray<void *> ActionsA;
  TESQuest *pParentQuest;
  BGSScene *pTemplateScene;
  unsigned uiFlags;
  TESConditionItem* RepeatConditions;
  unsigned iSpeakerID, iCurrentActivePhase, iStartPhase;
  float fRandomSceneTimer;
  void SetSceneRandomDialoguePack();
};
extern SceneArray<unsigned> const &BGSScene_GetActors(BGSScene const *) throw();
struct RefPtr {
  TESObjectREFR *ptr;
  RefPtr(ObjectHandle const &h);
  ~RefPtr() {
    if (ptr)
      ptr->Release();
  }
};
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(ObjectHandle const &, RefPtr &) throw();
inline RefPtr::RefPtr(const ObjectHandle &handle) : ptr(0) {
  BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, *this);
}
extern bool Actor_IsinDialogue(Actor *) throw();
extern bool AIProcess_ComputeCanInitiateDialogueWithNPC(const AIProcess *, Actor *, Actor *, bool) throw();
extern bool AIProcess_GetStartedConversation(const AIProcess *) throw();
extern bool bRandomscenerunning;
extern float fAnotherRandomSceneTimer, appTimer_fDelta, fAIWalkAwayTimerForConversation_uValue_str;

// src: PC_PDB_2019 0x14058e050
void BGSScene::SetSceneRandomDialoguePack() {
  if (!(static_cast<unsigned char>(m_uFlags >> 5) & 1))
    return;
  Actor *speaker = 0, *target = 0;
  bool valid = true;
  const SceneArray<unsigned> &actors =
      pTemplateScene ? BGSScene_GetActors(pTemplateScene) : ActorsA;
  for (auto it = actors.begin(), end = actors.end(); it != end; ++it) {
    if (*it != ~0u) {
      RefPtr ref(pParentQuest->GetAliasedRef(*it));
      if (ref.ptr) {
        Actor *actor =
            ref.ptr->formType == 0x41 ? static_cast<Actor *>(ref.ptr) : 0;
        if (actor) {
          if (!speaker)
            speaker = actor;
          else if (!target)
            target = actor;
        } else
          valid = false;
      }
    }
    if (!valid)
      break;
  }
  if (!bRandomscenerunning)
    fAnotherRandomSceneTimer -= appTimer_fDelta;
  if (!speaker || !target) {
    m_uFlags |= 1u << 20;
    return;
  }
  AIProcess *speakerProcess = speaker->pCurrentProcess;
  if (!speakerProcess || !target->pCurrentProcess || Actor_IsinDialogue(speaker) ||
      !speaker->pCurrentProcess ||
      !(*reinterpret_cast<ActorMethods **>(speaker))->Get3D(speaker)) {
    m_uFlags |= 1u << 20;
    return;
  }
  if (fAnotherRandomSceneTimer > 0.0f)
    return;
  if ((*reinterpret_cast<ActorMethods **>(speaker))->GetScene(speaker) ||
      (*reinterpret_cast<ActorMethods **>(target))->GetScene(target)) {
    if (fAnotherRandomSceneTimer <= 0.0f)
      fAnotherRandomSceneTimer = 1.0f;
    return;
  }
  if (!AIProcess_ComputeCanInitiateDialogueWithNPC(speaker->pCurrentProcess, target, speaker, false)) {
    m_uFlags |= 1u << 20;
    return;
  }
  if (speaker->pCurrentProcess && AIProcess_GetStartedConversation(speaker->pCurrentProcess)) {
    AIProcess *process = speaker->pCurrentProcess;
    process->SetQueuedDialogueTarget(target->GetActorHandle());
  } else if (AIProcess *process = target->pCurrentProcess)
    process->SetQueuedDialogueTarget(speaker->GetActorHandle());
  else
    m_uFlags |= 1u << 20;
  fRandomSceneTimer = fAIWalkAwayTimerForConversation_uValue_str;
  speaker->dialogueFlags |= 1;
  target->dialogueFlags |= 1;
}
}   // namespace ns_BGSScene_SetSceneRandomDialoguePack

// @f4 0x14058f2f0  shared/tesforms/character/BGSScene.cpp:2893
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BGSScene_FindSceneCenterPoint {
#define NIPOINT3_SPECIAL_MEMBERS

namespace BSContainer
{
    enum ForEachResult
    {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T* begin() const
    {
        if (!size) return 0;
        return static_cast<const T*>(Allocator::data);
    }
    const T* end() const
    {
        if (!size) return 0;
        const T* d = static_cast<const T*>(Allocator::data);
        return d + size;
    }

    template <class F>
    void ForEach(F& func) const
    {
        for (const T* entry = begin(), *last = end(); entry != last; ++entry)
            if (func(*entry) != BSContainer::FER_CONTINUE)
                break;
    }
};

class TESQuest;
class BGSScenePhase;

class BGSScene
{
public:
    NiPoint3 FindSceneCenterPoint(bool abIgnoreParentScene);

    const BSTArray<unsigned>& GetActors() const
    {
        return pTemplateScene ? pTemplateScene->GetActors() : ActorsA;
    }

private:
    class FindCenterPointFunctor
    {
    public:
        FindCenterPointFunctor(BGSScene* scene, bool ignoreParentScene);
        BSContainer::ForEachResult operator()(unsigned actorID);

        BGSScene* pScene;
        NiPoint3 minimum;
        NiPoint3 maximum;
        unsigned short actorCount;
        bool bIgnoreParentScene;
    };

    char formData[0x30];
    BSTArray<BGSScenePhase*> PhasesA;
    BSTArray<unsigned> ActorsA;
    BSTArray<unsigned> ActorFlagsA;
    BSTArray<unsigned> ActorProgressionFlagsA;
    BSTArray<BGSSceneAction*> ActionsA;
    TESQuest* pParentQuest;
    BGSScene* pTemplateScene;
    char sceneState[0x20];
    float fMaxREFDistanceCenter;
};

class PlayerCharacter
{
public:
    char referenceData[0xd0];
    NiPoint3 Position;
};

extern "C" PlayerCharacter* pPlayer_2;
extern "C" const NiPoint3 NiPoint3_ZERO;
extern "C" const float real_00800000;

inline BGSScene::FindCenterPointFunctor::FindCenterPointFunctor(BGSScene* scene, bool ignoreParentScene)
    : pScene(scene),
      minimum(FLT_MAX, FLT_MAX, FLT_MAX),
      maximum(real_00800000, real_00800000, real_00800000),
      actorCount(0),
      bIgnoreParentScene(ignoreParentScene)
{
}

static inline NiPoint3 operator+(const NiPoint3& lhs, const NiPoint3& rhs)
{
    return NiPoint3(lhs.x + rhs.x, lhs.y + rhs.y, lhs.z + rhs.z);
}

static inline NiPoint3 operator-(const NiPoint3& lhs, const NiPoint3& rhs)
{
    return NiPoint3(lhs.x - rhs.x, lhs.y - rhs.y, lhs.z - rhs.z);
}

static inline NiPoint3 operator*(const NiPoint3& point, float scale)
{
    return NiPoint3(point.x * scale, point.y * scale, point.z * scale);
}

static inline float Length(const NiPoint3& point)
{
    return sqrtf(point.x * point.x + point.y * point.y + point.z * point.z);
}

static inline void Assign(NiPoint3& d, const NiPoint3& s)
{
    d.x = s.x;
    d.y = s.y;
    d.z = s.z;
}

// src: PC_PDB_2019 0x14058f2f0
NiPoint3 BGSScene::FindSceneCenterPoint(bool abIgnoreParentScene)
{
    FindCenterPointFunctor func(this, abIgnoreParentScene);
    GetActors().ForEach(func);

    NiPoint3 minimum(func.minimum.x, func.minimum.y, func.minimum.z);
    NiPoint3 center(NiPoint3_ZERO.x, NiPoint3_ZERO.y, NiPoint3_ZERO.z);
    if (minimum.x == FLT_MAX)
        Assign(minimum, pPlayer_2->Position);

    if (func.actorCount <= 1)
        Assign(center, minimum);
    else
        Assign(center, (func.maximum + minimum) * 0.5f);

    fMaxREFDistanceCenter = Length(func.maximum - center);
    return center;
}
}   // namespace ns_BGSScene_FindSceneCenterPoint
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
