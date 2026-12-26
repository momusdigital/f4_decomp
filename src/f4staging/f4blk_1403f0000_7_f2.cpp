// src/f4staging/f4blk_1403f0000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <float.h>
#include <xmmintrin.h>

// @f4 0x1403f7b20
namespace f4m_1403f7b20 {
class BGSScene;
class BGSSoundOutput;
class BSAudio;
class BSAudioManager;
class BSISoundDescriptor;
class BSSoundHandle;
class DialogueItem;
class DialogueResponse;
class ExtraDataList;
class ExtraSayToTopicInfo;
class MenuTopicManager;
class NiAVObject;
class NiPoint3;
class PlayerCamera;
class PlayerCharacter;
class TESObjectREFR;
class TESTopic;
class TESTopicInfo;
extern class ExtraSayToTopicInfo *
FUN_14008f5c0(ExtraDataList const *self) throw();
extern class DialogueItem *FUN_140094080(ExtraDataList *self) throw();
extern class BSAudio &FUN_141ac9a70() throw();
extern float FUN_141accf10(BSAudioManager const *self,
                           class NiPoint3 const &arEmitterPosition) throw();
extern bool FUN_141aca5d0(BSAudioManager *self, class BSSoundHandle &arHandle,
                          class BSISoundDescriptor const &arDescriptor,
                          float afDistance, unsigned int auiUsageFlags,
                          void *apData) throw();
extern void FUN_141ac8720(BSSoundHandle *self, class NiAVObject *apObj) throw();
extern bool FUN_141ac8680(BSSoundHandle *self,
                          class NiPoint3 const &arPos) throw();
extern bool FUN_141ac8040(BSSoundHandle *self) throw();
extern class BGSSoundOutput *FUN_140622bf0(TESTopicInfo const *self) throw();
extern char const *FUN_141b41fe0(BSFixedString const *self) throw();
extern void FUN_1404122e0(TESObjectREFR *self, char const *apSoundFile,
                          class BSSoundHandle &arSoundHand,
                          class BGSSoundOutput *apOutputType,
                          class TESTopic *apTopic) throw();
extern bool FUN_140ca0bd0(DialogueItem *self) throw();
extern class DialogueResponse *FUN_140ca0c20(DialogueItem const *self) throw();
extern bool FUN_140ca0e00(DialogueItem const *self) throw();
extern void FUN_140ca2d00(MenuTopicManager *self, bool abSkip) throw();
extern void FUN_140ea2360(PlayerCharacter *self, class TESObjectREFR *apRef,
                          bool abForce) throw();
extern void FUN_140ca30f0(MenuTopicManager *self) throw();
extern bool FUN_1403eb220(class TESObjectREFR const *apRef1,
                          class TESObjectREFR const *apRef2,
                          bool abSameIfSameLandData) throw();
extern bool FUN_14124e7f0(PlayerCamera const *self,
                          unsigned int auiState) throw();
extern void FUN_140ca30d0(MenuTopicManager *self) throw();
extern void FUN_14058ed90(BGSScene *self, bool abFlag) throw();
extern bool FUN_140ca29a0(MenuTopicManager *self,
                          class TESObjectREFR *apSpeaker, bool abForceGreet,
                          class TESTopicInfo *apGreetingInfo,
                          bool abSkipSpeakGreeting) throw();
extern void FUN_1412b9d30() throw();
extern void FUN_140ca30c0(MenuTopicManager *self, float afTime) throw();
extern void FUN_140ca3f50(MenuTopicManager *self, class TESObjectREFR *apRef,
                          class BGSScene *apCurrentScene,
                          bool abShutMenu) throw();

class NiPoint3 {
public:
  float x, y, z;
};
struct __declspec(align(16)) AlignedPoint : NiPoint3 {
  float w;
};
static inline float SquaredLength(__m128 point) {
  __m128 sq = _mm_mul_ps(point, point);
  __m128 yz = _mm_shuffle_ps(sq, sq, 0x99);
  sq = _mm_add_ss(sq, yz);
  yz = _mm_shuffle_ps(yz, yz, 0x55);
  sq = _mm_add_ss(sq, yz);
  return _mm_cvtss_f32(_mm_shuffle_ps(sq, sq, 0));
}
class BSAudioManager {
public:
  char controls[0x20c];
  unsigned uiStateFlags;
  bool TestFlag(unsigned b) const { return (uiStateFlags >> b) & 1; }
};
class BSAudio : public BSAudioManager {};
class BSISoundDescriptor {
public:
  void *methods;
};
struct SoundFormBase {
  char form[32];
};
struct SoundForm : SoundFormBase, BSISoundDescriptor {};
class BSSoundHandle {
public:
  unsigned iSoundID;
  bool bAssumeSuccess;
  unsigned char eState;
  BSSoundHandle() : iSoundID(-1), bAssumeSuccess(false), eState(0) {}
};
class DialogueResponse {
public:
  void *cText, *pAnimFaceArchType;
  unsigned short uiPercent;
  BSFixedString strVoice;
  void *pSpeakerIdle, *pListenIdle;
  SoundForm *pVoiceSound;
};
struct TOPIC_INFO_DATA {
  unsigned short otherFlags : 6, disallowSkip : 1, spare : 9;
};
class TESTopicInfo {
public:
  char form[0x44];
  TOPIC_INFO_DATA m_Data;
  bool DisallowsSkipping() const { return m_Data.disallowSkip; }
};
class DialogueItem {
public:
  char lResponses[24];
  TESTopicInfo *pInfo;
  TESTopic *pTopic;
  void *pQuest, *pSpeaker;
  unsigned CurrentResponse;
  bool bEndResponse, bCanSkip;
};
class ExtraSayToTopicInfo {
public:
  char header[24];
  TESTopic *pTopic;
  DialogueItem *pItem;
  void *pExclusiveBranch;
  BSSoundHandle SoundHandle;
  void *pSoundOutput, *pCategory;
  float fVoiceTimer, fVoiceLengthTotal;
  bool bVoicePaused, bVoiceDone;
};
class BGSScene {
public:
  char form[0x28];
  unsigned m_uFlags;
  char scene[0x84];
  BGSScene *pTemplateScene;
  unsigned uiFlags;
  bool OwnFlag(unsigned b) const { return (uiFlags >> b) & 1; }
  bool AllowWalkAway(unsigned b) const {
    return pTemplateScene ? pTemplateScene->OwnFlag(b) : OwnFlag(b);
  }
  bool TestFlag(unsigned b) const { return (m_uFlags >> b) & 1; }
};
class MenuTopicManager {
public:
  char state[0x2c];
  float fNotInMenuTimer;
  float timers[3];
  NiPoint3 CenterPoint;
  unsigned uiNumRefsInScene;
  bool bMenuOpen, bShutMenu, bCanSkip, bShuttingDown, bMenuSlow, bDoneFOV,
      bLeaveMenuOpen, bShowhelpbutton;
};
class TESObjectREFR;
struct LoadedData {
  void *root;
  NiAVObject *data3D;
};
class TESObjectREFR {
public:
  virtual void ReservedSlot00();
  virtual void ReservedSlot01();
  virtual void ReservedSlot02();
  virtual void ReservedSlot03();
  virtual void ReservedSlot04();
  virtual void ReservedSlot05();
  virtual void ReservedSlot06();
  virtual void ReservedSlot07();
  virtual void ReservedSlot08();
  virtual void ReservedSlot09();
  virtual void ReservedSlot0A();
  virtual void ReservedSlot0B();
  virtual void ReservedSlot0C();
  virtual void ReservedSlot0D();
  virtual void ReservedSlot0E();
  virtual void ReservedSlot0F();
  virtual void ReservedSlot10();
  virtual void ReservedSlot11();
  virtual void ReservedSlot12();
  virtual void ReservedSlot13();
  virtual void ReservedSlot14();
  virtual void ReservedSlot15();
  virtual void ReservedSlot16();
  virtual void ReservedSlot17();
  virtual void ReservedSlot18();
  virtual void ReservedSlot19();
  virtual void ReservedSlot1A();
  virtual void ReservedSlot1B();
  virtual void ReservedSlot1C();
  virtual void ReservedSlot1D();
  virtual void ReservedSlot1E();
  virtual void ReservedSlot1F();
  virtual void ReservedSlot20();
  virtual void ReservedSlot21();
  virtual void ReservedSlot22();
  virtual void ReservedSlot23();
  virtual void ReservedSlot24();
  virtual void ReservedSlot25();
  virtual void ReservedSlot26();
  virtual void ReservedSlot27();
  virtual void ReservedSlot28();
  virtual void ReservedSlot29();
  virtual void ReservedSlot2A();
  virtual void ReservedSlot2B();
  virtual void ReservedSlot2C();
  virtual void ReservedSlot2D();
  virtual void ReservedSlot2E();
  virtual void ReservedSlot2F();
  virtual void ReservedSlot30();
  virtual void ReservedSlot31();
  virtual void ReservedSlot32();
  virtual void ReservedSlot33();
  virtual void ReservedSlot34();
  virtual void ReservedSlot35();
  virtual void ReservedSlot36();
  virtual void ReservedSlot37();
  virtual void ReservedSlot38();
  virtual void ReservedSlot39();
  virtual void ReservedSlot3A();
  virtual void ReservedSlot3B();
  virtual void ReservedSlot3C();
  virtual void ReservedSlot3D();
  virtual void ReservedSlot3E();
  virtual void ReservedSlot3F();
  virtual void ReservedSlot40();
  virtual void ReservedSlot41();
  virtual void ReservedSlot42();
  virtual void ReservedSlot43();
  virtual void ReservedSlot44();
  virtual void ReservedSlot45();
  virtual void ReservedSlot46();
  virtual void ReservedSlot47();
  virtual void ReservedSlot48();
  virtual void ReservedSlot49();
  virtual void ReservedSlot4A();
  virtual void ReservedSlot4B();
  virtual void ReservedSlot4C();
  virtual void ReservedSlot4D();
  virtual bool IsTalking();
  virtual void ReservedSlot4F();
  virtual void ReservedSlot50();
  virtual void UpdateSoundCallBack(bool);
  virtual void ReservedSlot52();
  virtual void ReservedSlot53();
  virtual void ReservedSlot54();
  virtual void ReservedSlot55();
  virtual void ReservedSlot56();
  virtual void ReservedSlot57();
  virtual void ReservedSlot58();
  virtual void ReservedSlot59();
  virtual void ReservedSlot5A();
  virtual void ReservedSlot5B();
  virtual BGSScene *GetCurrentScene();
  virtual void ReservedSlot5D();
  virtual bool UpdateInDialogue(DialogueResponse *apResponse, bool) throw();
  virtual void ReservedSlot5F();
  virtual void ReservedSlot60();
  virtual void StopCurrentDialogue(bool);
  char form[8];
  unsigned flags;
  bool TestFlag(unsigned b) const { return (flags >> b) & 1; }
  char referenceState[0xbc];
  AlignedPoint location;
  char transform[16];
  LoadedData *pLoadedData;
  void *pInventoryList;
  ExtraDataList *spExtraList;
};
class PlayerCharacter : public TESObjectREFR {};
extern PlayerCharacter *DAT_145aa4388;
extern PlayerCamera *DAT_1458ceb28;
extern MenuTopicManager *DAT_1458ceb30;
extern float DAT_14371b5a0, DAT_14371b588, DAT_14371b558, DAT_14372c030,
    DAT_14372c018;
extern __declspec(thread) TESObjectREFR *DAT_146a8c720;
extern __declspec(thread) NiAVObject *DAT_146a8c718;
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned saved;
  MemoryContext(unsigned value) : saved(DAT_146a8c9c0) {
    DAT_146a8c9c0 = value;
  }
  ~MemoryContext() { DAT_146a8c9c0 = saved; }
};
struct __declspec(align(16)) PackedPoint {
  float x, y, z, w;
  PackedPoint() {}
  __m128 packed() const { return _mm_load_ps(&x); }
};

static __forceinline float SqrDistance(PackedPoint &d, NiPoint3 a,
                                       const AlignedPoint &b) {
  d.x = a.x - b.x;
  d.y = a.y - b.y;
  d.z = a.z - b.z;
  return SquaredLength(d.packed());
}

// src: PC_PDB_2019 0x1403f7b20
bool TESObjectREFR::UpdateInDialogue(DialogueResponse *apResponse,
                                     bool) throw() {
  MemoryContext context(114);
  ExtraSayToTopicInfo *extra = FUN_14008f5c0(spExtraList);
  bool played = false;
  DialogueItem *item = FUN_140094080(spExtraList);
  if (apResponse) {
    if (apResponse->pVoiceSound) {
      NiAVObject *object = 0;
      if (this == DAT_146a8c720)
        object = DAT_146a8c718;
      else if (pLoadedData)
        object = pLoadedData->data3D;
      float dist = FUN_141accf10(&FUN_141ac9a70(), location);
      BSSoundHandle phan;
      FUN_141aca5d0(&FUN_141ac9a70(), phan,
                    *static_cast<BSISoundDescriptor *>(apResponse->pVoiceSound),
                    dist, 16, 0);
      if (object)
        FUN_141ac8720(&phan, object);
      else
        FUN_141ac8680(&phan, location);
      FUN_141ac8040(&phan);
    }
    BSSoundHandle soundHand;
    StopCurrentDialogue(false);
    BGSSoundOutput *output = 0;
    TESTopic *topic;
    if (item) {
      if (item->pInfo)
        output = FUN_140622bf0(item->pInfo);
      topic = item->pTopic;
    } else
      topic = 0;
    FUN_1404122e0(this, FUN_141b41fe0(&apResponse->strVoice), soundHand, output,
                  topic);
    extra = FUN_14008f5c0(spExtraList);
    played = true;
    if (extra) {
      FUN_140ca0bd0(extra->pItem);
      extra->bVoiceDone = false;
      extra->fVoiceTimer = -1.0f;
      extra->SoundHandle = soundHand;
    }
  } else
    UpdateSoundCallBack(true);
  float fraction = 0.8f;
  bool defaultPercent = true;
  if (item && FUN_140ca0c20(item)) {
    unsigned short percent = FUN_140ca0c20(item)->uiPercent;
    if (percent) {
      fraction = percent * 0.01f;
      defaultPercent = false;
    }
  }
  if (DAT_1458ceb30->bMenuOpen && !DAT_1458ceb30->bCanSkip &&
      (FUN_141ac9a70().TestFlag(5) ||
       ((!item || !item->pInfo->DisallowsSkipping()) &&
        ((item && item->bCanSkip) || !extra ||
         (extra->fVoiceTimer <= 0.0f &&
          (!IsTalking() || (extra->fVoiceTimer > 0.0f &&
                            extra->fVoiceTimer <
                                extra->fVoiceLengthTotal -
                                    extra->fVoiceLengthTotal * fraction)))))) &&
      (!item || !defaultPercent || item->bCanSkip || FUN_140ca0e00(item))) {
    FUN_140ca2d00(DAT_1458ceb30, true);
    if (item)
      item->bCanSkip = true;
    FUN_140ea2360(DAT_145aa4388, 0, false);
    FUN_140ca30f0(DAT_1458ceb30);
  }
  PlayerCharacter *player = DAT_145aa4388;
  float square = FLT_MAX;
  if (player && !player->TestFlag(11) && !player->TestFlag(5) &&
      FUN_1403eb220(this, player, true))
    square = SquaredLength(
        _mm_sub_ps(_mm_load_ps(&player->location.x), _mm_load_ps(&location.x)));
  if (square < DAT_14371b5a0 * DAT_14371b5a0 &&
      !FUN_14124e7f0(DAT_1458ceb28, 12))
    DAT_1458ceb30->bMenuSlow = true;
  else
    DAT_1458ceb30->bMenuSlow = false;
  float limit =
      FUN_14124e7f0(DAT_1458ceb28, 12) ? DAT_14371b588 : DAT_14371b558;
  PackedPoint delta;
  if (DAT_1458ceb30->fNotInMenuTimer > 0.0f && GetCurrentScene()) {
    if (!GetCurrentScene()->AllowWalkAway(6))
      FUN_140ca30d0(DAT_1458ceb30);
    if (DAT_1458ceb30->fNotInMenuTimer <= 0.0f)
      FUN_14058ed90(GetCurrentScene(), true);
    else if (SqrDistance(delta, DAT_1458ceb30->CenterPoint,
                         DAT_145aa4388->location) <= limit * limit) {
      FUN_140ca29a0(DAT_1458ceb30, this, false, 0, false);
      DAT_1458ceb30->bShowhelpbutton = true;
    }
  }
  if (!DAT_1458ceb30->bShutMenu && GetCurrentScene()) {
    if (!GetCurrentScene()->TestFlag(9) &&
        SqrDistance(delta, DAT_1458ceb30->CenterPoint,
                    DAT_145aa4388->location) > limit * limit) {
      if (!GetCurrentScene()->AllowWalkAway(6))
        FUN_14058ed90(GetCurrentScene(), true);
      else if (DAT_1458ceb30->fNotInMenuTimer <= 0.0f) {
        FUN_1412b9d30();
        FUN_140ca30c0(DAT_1458ceb30, FUN_14124e7f0(DAT_1458ceb28, 12)
                                         ? DAT_14372c030
                                         : DAT_14372c018);
      }
    }
  } else {
    MenuTopicManager *manager = DAT_1458ceb30;
    FUN_140ca3f50(manager, this, DAT_145aa4388->GetCurrentScene(), true);
  }
  return played;
}
}   // namespace f4m_1403f7b20
