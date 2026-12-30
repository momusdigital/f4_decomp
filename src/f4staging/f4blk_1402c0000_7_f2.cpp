// src/f4staging/f4blk_1402c0000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSoundHandle.h"
#include <intrin.h>

// @f4 0x1402c77e0
namespace f4m_1402c77e0 {
class Actor;
class BGSKeyword;
class BGSScene;
class BGSSoundOutput;
class ExtraDataList;
class MenuTopicManager;
class TESObjectREFR;
class TESQuest;
class TESTopic;

extern unsigned DAT_1438cce04;
template <unsigned Bits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Base> class BSPointerHandle : public Base {
public:
  BSPointerHandle() { this->value = DAT_1438cce04; }
  BSPointerHandle(const BSPointerHandle &other) { this->value = other.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

class TESQuest {
public:
  ObjectHandle GetAliasedRef(unsigned) const throw();
};
class TESForm {
public:
  bool TestFormFlag(unsigned bit) const { return (formFlags >> bit) & 1; }
  virtual ~TESForm();
  char formData[8];
  unsigned formFlags, formID;
  unsigned short inGameFlags;
  unsigned char formType;
  char tail[5];
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  long refCount;
  void release() throw() {
    unsigned count = _InterlockedDecrement(&refCount);
    if (!(count & 1023))
      DeleteThis();
  }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char refData[0x100 - 0x30];
  ExtraDataList *spExtraList;
};
class BGSScene : public TESForm {
public:
  char sceneData[0xa8 - 0x20];
  TESQuest *pParentQuest;
  BGSScene *pTemplateScene;
  unsigned uiFlags;
  bool flag(unsigned bit) const { return (uiFlags >> bit) & 1; }
};
class TESTopic {
public:
  char topic[0x60];
  unsigned uiNumTopicInfos;
};
class BGSSoundDescriptorForm;
class ExtraSayToTopicInfo;
class MenuTopicManager {
public:
  char dialogueState[0xa48];
  BSSoundHandle dialogueSound;
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  explicit NiPointer(ObjectHandle &h) throw();
  void Set(T *value) throw() {
    T *old = ptr;
    if (value != old) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->release();
    }
  }
  ~NiPointer() throw() {
    if (ptr)
      ptr->release();
  }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> H;
  static bool GetSmartPointer(H &h, NiPointer<T> &out) throw() {
    if (h.value) {
      unsigned index = h.value & 0x1fffff;
      unsigned age = h.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index)
        out.Set(0);
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};

template <class T> NiPointer<T>::NiPointer(ObjectHandle &h) throw() : ptr(0) {
  BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(h, *this);
}
extern unsigned DAT_145aa4390;
extern TESObjectREFR *DAT_1459d6fd0;
extern MenuTopicManager *DAT_145aa4388;
extern float DAT_145b5b6d0;
extern bool FUN_140cc28b0(class TESObjectREFR &arTransmitterRef) throw();
extern bool FUN_140cc2900(unsigned int auiSceneID,
                          class TESObjectREFR &arTransmitterRef) throw();
extern unsigned int
FUN_140cc2ce0(unsigned int auiSceneID,
              class TESObjectREFR &arTransmitterRef) throw();
extern unsigned int FUN_140cc1e00(unsigned int auiSceneID,
                                  class TESObjectREFR &arTransmitterRef,
                                  class BGSSoundDescriptorForm &arSound,
                                  float afDurationRemaining) throw();
extern void FUN_140cc2b30(unsigned int auiSceneID,
                          class TESObjectREFR &arTransmitterRef,
                          bool &arbHasSoundToPlay, bool &arbPaused) throw();
extern unsigned __int64
FUN_140cc2f00(unsigned int auiSceneID,
              class TESObjectREFR &arTransmitterRef) throw();
extern unsigned int FUN_141ac81f0(BSSoundHandle const *self) throw();
extern class ExtraSayToTopicInfo *
FUN_14008f5c0(ExtraDataList const *self) throw();
extern void FUN_1403eebb0(TESObjectREFR *self, bool abEndSceneAction) throw();
class BGSSceneAction {
public:
  bool FlagClear(unsigned bit) const { return ((~(iFlags >> bit)) & 1) != 0; }
  bool TestFlag(unsigned bit) const { return ((iFlags >> bit) & 1) != 0; }
  virtual ~BGSSceneAction();
  virtual bool Load(class TESFile *);
  virtual void InitItem(BGSScene *);
  virtual void OnDelete();
  virtual void ClearData();
  virtual void Copy(BGSSceneAction *);
  virtual bool QIsLooping() const;
  virtual bool QFaceHeadTrackTarget(const BGSScene *) const;
  virtual int GetActionType() const;
  virtual bool QActionCanEnd() const;
  virtual bool IsPackageActive(BGSScene *, class TESPackage *, Actor *) const;
  virtual void LoadGame(BGSScene *, class BGSLoadFormBuffer *);
  virtual void SaveGame(class BGSSaveFormBuffer *);
  virtual void Revert(class BGSLoadFormBuffer *);
  virtual void InitLoadGame(BGSScene *, class BGSLoadFormBuffer *);
  virtual void ResetActionData(BGSScene *);
  virtual void SetInput();
  virtual float GetActionPercentDone(const BGSScene *);
  virtual void StartAction(BGSScene *);
  virtual void EndAction(BGSScene *) throw();
  unsigned iActorID;
  unsigned short iStartPhase, iEndPhase;
  unsigned iFlags;
  unsigned char bActive : 1;
  unsigned char bActionComplete : 1;
  unsigned iUniqueID;
};

class BGSSceneActionRadio : public BGSSceneAction {
public:
  TESTopic *pTopic;
  BGSSoundDescriptorForm *pSound;
  BGSSoundOutput *pOutputModel;
  BGSKeyword *pSubtypeKeyword;
  BGSSoundDescriptorForm *pTopicSound;
  float fSoundDuration;
  unsigned uiSoundID;
  bool bSoundDone;
  TESTopic *pCurrentTopic;
  float fFailTimer;
  virtual void UpdateAction(BGSScene *) throw();
};
// src: PC_PDB_2019 0x1402c77e0
void BGSSceneActionRadio::UpdateAction(BGSScene *apParentScene) throw() {
  ObjectHandle hquestRef = apParentScene->pParentQuest->GetAliasedRef(iActorID);
  NiPointer<TESObjectREFR> spref(hquestRef);
  TESObjectREFR *ref = spref.ptr;
  if (hquestRef.value == DAT_145aa4390 || (ref && FUN_140cc28b0(*ref))) {
    if (!apParentScene->flag(7)) {
      BGSSoundDescriptorForm *sound = pSound ? pSound : pTopicSound;
      if (ref && sound && !bSoundDone &&
          (!FUN_140cc2900(apParentScene->formID, *ref) ||
           FUN_140cc2ce0(apParentScene->formID, *ref) != uiSoundID))
        FUN_140cc1e00(apParentScene->formID, *ref, *sound, fSoundDuration);
      else {
        bSoundDone = true;
        EndAction(apParentScene);
        return;
      }
    }
    apParentScene->uiFlags |= 128;
  } else
    apParentScene->uiFlags &= ~128u;
  if ((ref && ref == DAT_1459d6fd0) ||
      (!bSoundDone && (pSound || pTopicSound))) {
    if (fSoundDuration > 0.0f) {
      bool bplaying = false, bpaused = false;
      FUN_140cc2b30(apParentScene->formID, *ref, bplaying, bpaused);
      if (!bpaused)
        fSoundDuration -= DAT_145b5b6d0;
      if (apParentScene->flag(7) && !bplaying)
        fSoundDuration = 0.0f;
    } else if (fSoundDuration == -1.0f) {
      if (FUN_140cc2900(apParentScene->formID, *ref))
        fSoundDuration =
            float(FUN_140cc2f00(apParentScene->formID, *ref)) * 0.001f;
      else if (fFailTimer > 1.0f && !static_cast<unsigned char>(FUN_141ac81f0(
                                        &DAT_145aa4388->dialogueSound)))
        fSoundDuration = 0.0f;
      else
        fFailTimer += DAT_145b5b6d0;
    } else {
      bSoundDone = true;
      if (!TestFlag(14) || !pTopic)
        EndAction(apParentScene);
    }
  } else if (!TestFlag(10) && (!pTopic || pTopic->uiNumTopicInfos < 1)) {
    bSoundDone = true;
    EndAction(apParentScene);
  }
  if (ref &&
      !static_cast<unsigned char>(
          FUN_141ac81f0(&DAT_145aa4388->dialogueSound)) &&
      (uiSoundID == ~0u || bSoundDone)) {
    if (FUN_14008f5c0(ref->spExtraList))
      FUN_1403eebb0(ref, true);
    else
      EndAction(apParentScene);
  }
}
}   // namespace f4m_1402c77e0
