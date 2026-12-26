// src/f4staging/f4blk_141290000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <float.h>
#include "TESForm.h"
#include "BSFixedString.h"

// @f4 0x14129c0b0
namespace f4m_14129c0b0 {
class BGSReverbParameters;
class BGSSoundDescriptorForm;
class BSAudio;
class BSAudioManager;
class BSGFxShaderFXTarget;
class BSISoundDescriptor;
class BSISoundOutputModel;
class BSScaleformManager;
class BSSoundHandle;

class GameMenuBase;
class HUDModeType;
class IMenu;
class MemoryManager;
class UIMessageQueue;
extern void FUN_140d0cdc0();
extern bool FUN_142110ad0(BSScaleformManager *self, class IMenu &arMenu,
                          void *aspMovie, char const *apMenuName,
                          char const *apMenuObjPath, int aeScaleMode,
                          float afBackgroundAlpha);
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void *FUN_141b0efd0(MemoryManager *self, unsigned __int64 aSize,
                           unsigned int auiAlignment, bool abAlignmentRequired);
extern void FUN_140b06da0(void *arPointer, void *arParam1);
extern void FUN_1420f1d90(BSGFxShaderFXTarget *self, int aeColorType,
                          float aBrightness);
extern void FUN_140b326d0(GameMenuBase *self,
                          class BSGFxShaderFXTarget &arParentObject,
                          char const *apButtonBarPath, int aeColorType);
extern class HUDModeType const &FUN_140a50260();
extern void FUN_140ae1ff0(class HUDModeType const &arHUDMode);
extern bool FUN_1420b1d20(void *self, void *pdata, void *presult,
                          char const *name, void *pargs, unsigned __int64 nargs,
                          bool isdobj);
extern unsigned int FUN_141b25f50(int aeType, float afIntensity);
extern class BGSSoundDescriptorForm *FUN_14082f700(char const *apFormName);
extern class BSAudio &FUN_141ac9a70();
extern bool FUN_141aca5d0(BSAudioManager *self, class BSSoundHandle &arHandle,
                          class BSISoundDescriptor const &arDescriptor,
                          float afDistance, unsigned int auiUsageFlags,
                          void *apData);
extern class BGSReverbParameters *FUN_14082ff20();
extern void FUN_141ac8360(BSSoundHandle *self,
                          class BSISoundOutputModel const *apOutputModel);
extern void FUN_140b32970(GameMenuBase *self, void *arViewportRect);
extern class BSFixedString const &FUN_14204c930();
extern void FUN_14204cb90(UIMessageQueue *self,
                          class BSFixedString const &arMenu, int aeType);
extern void FUN_1401e82a0(bool abClearTargets);
extern void FUN_1420b9c80(void *self, void *val, void *pobj);

class Value {
public:
  void *pObjectInterface;
  unsigned Type;
  union {
    void *object;
    double number;
  };
  unsigned __int64 dataAux;
  Value() : pObjectInterface(0), Type(0) {}
  void SetNumber(double v) {
    if (IsManagedValue()) {
      FUN_1420b9c80(pObjectInterface, this, object);
      pObjectInterface = 0;
    }
    Type = 5;
    number = v;
  }
  bool IsManagedValue() const { return (Type & 0x40) != 0; }
  ~Value() {
    if (IsManagedValue()) {
      FUN_1420b9c80(pObjectInterface, this, object);
      pObjectInterface = 0;
    }
    Type = 0;
  }
  bool Invoke(const char *name, const Value *args = 0, size_t n = 0) {
    return FUN_1420b1d20(pObjectInterface, object, 0, name,
                         const_cast<Value *>(args), n, (Type & 0x8f) == 10);
  }
};
class ShaderTargets : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  void Add(BSGFxShaderFXTarget *target) {
    unsigned uiCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    unsigned i = AddUninitialized(functor, uiCapacity, sizeof(target));
    BSGFxShaderFXTarget **slot = static_cast<BSGFxShaderFXTarget **>(data) + i;
    if (slot)
      *slot = target;
  }
};
class SWFToCodeFunctionHandler {
  unsigned refCount;

public:
  virtual ~SWFToCodeFunctionHandler();
};
class BSInputEventUser {
  bool enabled;

public:
  virtual ~BSInputEventUser();
};
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
protected:
  Value menuObj;
  void *uiMovie;
  BSFixedString menuName;
  BSFixedString menuPath;
  unsigned menuFlags;
  unsigned inputState, platform;
  unsigned char depthPriority;
  int inputContext;
};
class GameMenuBase : public IMenu {
protected:
  GameMenuBase();
  ShaderTargets shaderTargets;
  BSGFxShaderFXTarget *shaderTarget;
  char effects[80];
};

struct NiPoint4 {
  __declspec(align(16)) float q[4];
  NiPoint4() {}
  NiPoint4 &operator=(const NiPoint4 &p) {
    _mm_store_ps(q, _mm_load_ps(p.q));
    return *this;
  }
};
struct NiMatrix3 {
  NiPoint4 row[3];
  NiMatrix3(const NiMatrix3 &p) {
    row[0] = p.row[0];
    row[1] = p.row[1];
    row[2] = p.row[2];
  }
};
struct NiPoint3 {
  float x, y, z;
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
};
extern NiMatrix3 DAT_143848810;
extern NiPoint3 DAT_145c08da0;
extern float DAT_1438087d8, DAT_1438087a8;
class BSSoundHandle {
public:
  unsigned id, state;
};
extern BSSoundHandle DAT_143841aa8;
extern BSScaleformManager *DAT_1458de410;
extern UIMessageQueue *DAT_1458d0ac8;
extern unsigned DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_143808728, DAT_14380872c;
struct ImageSpaceManager {
  char effects[0x1b0];
  unsigned disableCount;
};
extern ImageSpaceManager *DAT_1467220e8;
extern bool DAT_1458df4c0, DAT_1458df4c3;
class NiNode {
public:
  virtual ~NiNode();
  virtual void DeleteThis();
  long refCount;
  void DecRefCount() {
    unsigned newRefCount = _InterlockedDecrement(&refCount);
    if (newRefCount == 0)
      DeleteThis();
  }
  void IncRefCount() { _InterlockedIncrement(&refCount); }
  char state[0x140 - 12];
  NiNode(unsigned children);
  static void *operator new(size_t n) {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(reinterpret_cast<char *>(&DAT_1438cc980), &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, n, 16, true);
  }
};
class BSISoundDescriptor {};
class BSISoundOutputModel {
public:
  virtual ~BSISoundOutputModel();
};
struct SoundForm {
  virtual ~SoundForm();
  char data[24];
};
class BGSSoundDescriptorForm {
public:
  char form[32];
  BSISoundDescriptor sound;
};
class BGSReverbParameters : public SoundForm, public BSISoundOutputModel {};
class BSAudioManager {};
class BSAudio : public BSAudioManager {};
struct NiNodePtr {
  NiNode *ptr;
  NiNodePtr() : ptr(0) {}
  void operator=(NiNode *p) {
    NiNode *old = ptr;
    if (old != p) {
      if (p)
        p->IncRefCount();
      ptr = p;
      if (old)
        old->DecRefCount();
    }
  }
};
class UIMessage;
class NiControllerManager;
class NiControllerSequence;
class LockpickingMenu : public GameMenuBase {
public:
  NiMatrix3 OrigPickRotate;
  NiPoint3 OrigPickTranslate;
  NiControllerManager *pLockAnimManager;
  NiControllerSequence *pLockIntroAnim, *pLockRotateAnim;
  NiControllerManager *pPickAnimManager;
  NiControllerSequence *pPickIntroAnim, *pPickBendAnim, *pPickBreakAnim,
      *pCurrPickAnim, *pCurrLockAnim;
  void *hLockModel, *hPickModel;
  NiNodePtr spLockRoot;
  float fCurrPickAnimElapsedSecs, fCurrLockAnimElapsedSecs, fPickAngle,
      fLockAngle, fLockDamagePickAngle, fPickBreakSecs;
  BSSoundHandle hPickTensionSound;
  float fSweetSpotCenter, fSweetSpotLength, fPartialPickLength;
  unsigned uiPicksBroken;
  bool bModelsInit, bAnimating, bTurningLock, bMenuCleanedUp,
      bTutorialMenuOpening, bCrimeDetected, VATSWasEnabled, VATSDepthTestMask;
  LockpickingMenu(const UIMessage &);
  virtual ~LockpickingMenu();
};
// src: PC_PDB_2019 0x14129c0b0
LockpickingMenu::LockpickingMenu(const UIMessage &)
    : OrigPickRotate(DAT_143848810), OrigPickTranslate(DAT_145c08da0),
      pLockAnimManager(0), pLockIntroAnim(0), pLockRotateAnim(0),
      pPickAnimManager(0), pPickIntroAnim(0), pPickBendAnim(0),
      pPickBreakAnim(0), pCurrPickAnim(0), pCurrLockAnim(0), hLockModel(0),
      hPickModel(0), fCurrPickAnimElapsedSecs(FLT_MAX),
      fCurrLockAnimElapsedSecs(FLT_MAX), fPickAngle(0), fLockAngle(0),
      fLockDamagePickAngle(DAT_1438087d8), fPickBreakSecs(0),
      hPickTensionSound(DAT_143841aa8), fSweetSpotCenter(0),
      fSweetSpotLength(0), fPartialPickLength(0), uiPicksBroken(0),
      bModelsInit(false), bAnimating(false), bTurningLock(false),
      bMenuCleanedUp(false), bTutorialMenuOpening(false), bCrimeDetected(false),
      VATSWasEnabled(false), VATSDepthTestMask(false) {
  menuFlags |= 0x408021;
  FUN_140d0cdc0();
  if (FUN_142110ad0(DAT_1458de410, *this, &uiMovie, "LockpickingMenu",
                    "root1.LockpickingMenu_mc", 3, 0.0f)) {
    spLockRoot = new NiNode(0);
    FUN_140b06da0(&shaderTarget, &menuObj);
    FUN_1420f1d90(shaderTarget, 2, 1.0f);
    shaderTargets.Add(shaderTarget);
    FUN_140b326d0(this, *shaderTarget, "ButtonHintBar_mc", 2);
    inputContext = 12;
    FUN_140ae1ff0(FUN_140a50260());
    Value params[2];
    params[0].SetNumber(-DAT_1438087a8);
    params[1].SetNumber(DAT_1438087a8);
    menuObj.Invoke("SetPickMinMax", params, 2);
    if (DAT_143808728 == ~0u)
      DAT_143808728 = FUN_141b25f50(1, 0);
    if (DAT_14380872c == ~0u)
      DAT_14380872c = FUN_141b25f50(0, 0);
    BGSSoundDescriptorForm *desc = FUN_14082f700("UILockpickingPickTensionLPM");
    if (desc) {
      const BSISoundDescriptor &sound = desc->sound;
      FUN_141aca5d0(&FUN_141ac9a70(), hPickTensionSound, sound, 0, 0, 0);
      FUN_141ac8360(&hPickTensionSound, FUN_14082ff20());
    }
    menuObj.Invoke("InitLockpickingMenu");
    struct Rect {
      float left, right, top, bottom;
    } renderArea = {0.05f, 0.95f, 0.05f, 0.95f};
    FUN_140b32970(this, &renderArea);
    UIMessageQueue *queue = DAT_1458d0ac8;
    FUN_14204cb90(queue, FUN_14204c930(), 1);
    ++DAT_1467220e8->disableCount;
    if (DAT_1458df4c0) {
      FUN_1401e82a0(false);
      VATSWasEnabled = true;
      VATSDepthTestMask = DAT_1458df4c3;
    }
  }
}
}   // namespace f4m_14129c0b0

// @f4 0x14129cb70
namespace f4m_14129cb70 {
// src: PC_PDB_2019 0x14129cb70

enum MEM_CONTEXT
{
    MEM_CONTEXT_LOCKPICKING = 0x42
};

// Thread-local active memory allocation context (.tls + 0x9c0).
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

struct AutoMemContext
{
    AutoMemContext(MEM_CONTEXT aeContext)
    {
        m_eOldContext = DAT_146a8c9c0;
        DAT_146a8c9c0 = aeContext;
    }

    ~AutoMemContext()
    {
        DAT_146a8c9c0 = m_eOldContext;
    }

    MEM_CONTEXT m_eOldContext;
};

enum LOCK_LEVEL
{
    LOCK_LEVEL_INACCESSIBLE = 4
};

enum UI_MESSAGE_TYPE
{
    UI_MESSAGE_SHOW = 1
};

class TESObjectREFR;
class TESBoundObject;

struct REFR_LOCK
{
    LOCK_LEVEL GetLockLevel(TESObjectREFR* apRef) const;
    bool IsBroken() const;
};

class BSExtraData
{
public:
    virtual ~BSExtraData();
    BSExtraData* pNext;
    uint16_t flags;
    uint8_t type;
};

class ExtraLock : public BSExtraData
{
public:
    REFR_LOCK* pLock;
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class BGSDefaultObjectManager : public BSTSingletonImplicit<BGSDefaultObjectManager>
{
public:
    virtual ~BGSDefaultObjectManager();
    TESForm* pDefaultObjects[8];
    TESBoundObject* pMasterKey;                              // +0x48
};

class TESObjectREFR : public TESForm
{
public:
    REFR_LOCK* GetLock() const;
    ExtraLock* GetExtraLock();
    unsigned int GetInventoryObjectCount(const TESBoundObject* apObject) const;
};

namespace SendHUDMessage
{
    void ShowHUDMessage(const char* apMessage, const char* apSound, bool abImmediate, bool abForce);
}

namespace InterfaceStrings
{
    const BSFixedString& QLockpickingMenu();
}

class UIMessageQueue
{
public:
    void AddMessage(const BSFixedString& arMenu, UI_MESSAGE_TYPE aeType);
};

class LockpickingMenu
{
public:
    static void OpenLockpickingMenu(TESObjectREFR* apLockedRef);
};

extern const char* DAT_14372e7c8;
extern const char* DAT_14372e7f8;
extern TESBoundObject* DAT_1459d6f60;
extern TESObjectREFR* DAT_145aa4388;
extern UIMessageQueue* DAT_1458d0ac8;
extern TESObjectREFR* DAT_145adbeb8;
extern LOCK_LEVEL DAT_143808720;
extern uint64_t DAT_145adbeb0;

void LockpickingMenu::OpenLockpickingMenu(TESObjectREFR* apLockedRef)
{
    AutoMemContext kMemContext(MEM_CONTEXT_LOCKPICKING);

    if (apLockedRef)
    {
        ExtraLock* pExtraLock = apLockedRef->GetExtraLock();
        LOCK_LEVEL eLevel;
        if (pExtraLock)
        {
            eLevel = pExtraLock->pLock->GetLockLevel(apLockedRef);
        }
        else
        {
            eLevel = apLockedRef->GetLock()->GetLockLevel(apLockedRef);
        }
        TESBoundObject* pKey = BGSDefaultObjectManager::QInstance().pMasterKey;

        if (pExtraLock && (eLevel == LOCK_LEVEL_INACCESSIBLE || pExtraLock->pLock->IsBroken()))
        {
            SendHUDMessage::ShowHUDMessage(DAT_14372e7c8, "DRSLocked", true, true);
        }
        else
        {
            if (DAT_145aa4388->GetInventoryObjectCount(DAT_1459d6f60) != 0 ||
                (pKey && DAT_145aa4388->GetInventoryObjectCount(pKey) != 0))
            {
                DAT_145adbeb8 = apLockedRef;
                UIMessageQueue* pQueue = DAT_1458d0ac8;
                DAT_143808720 = eLevel;
                DAT_145adbeb0 = 0;
                pQueue->AddMessage(InterfaceStrings::QLockpickingMenu(), UI_MESSAGE_SHOW);
            }
            else
            {
                SendHUDMessage::ShowHUDMessage(DAT_14372e7f8, "DRSLocked", true, true);
            }
        }
    }
}
}   // namespace f4m_14129cb70
