// Functions of game/interface/menus/LockpickingMenu in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSTArray.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <float.h>
#include "TESForm.h"
#include "BSFixedString.h"
#include "NiTransform.h"
#include <math.h>
#include "Setting.h"
#include "shared/BSAudio.h"
#include "shared/BSAudioManager.h"
#include "shared/BSISoundOutputModel.h"
#include "shared/IMenu.h"
#include "shared/BSGFxShaderFXTarget.h"
#include "shared/BSISoundDescriptor.h"
#include "BSSoundHandle.h"
#include "MemoryManager.h"
#include "shared/BSInputEventUser.h"
#include "BSTSingletonImplicit.h"
#include "TESObjectREFR.h"
#include "shared/TESObjectWEAP.h"
#include "types/HUDModeType.h"
#include "types/NiControllerManager.h"
#include "types/NiControllerSequence.h"
#include "types/NiCamera.h"
#include "types/NiRTTI.h"
#include "types/INSTANCE_FILTER.h"
#include "NiPoint3.h"
#include "enums/HUDColorTypes.h"
#include "enums/Interface3D.h"
#include "enums/Rumble.h"
#include "enums/UI_DEPTH_PRIORITY.h"
#include "enums/UI_MESSAGE_TYPE.h"

// @f4 0x14129c0b0  game/interface/menus/LockpickingMenu.cpp:170
namespace ns_LockpickingMenu_ctor {
class BGSReverbParameters;
class BGSSoundDescriptorForm;
class BSScaleformManager;

class GameMenuBase;
class IMenu;
class UIMessageQueue;
extern void AppResourceCaching_Pause();
extern bool BSScaleformManager_LoadMovie(BSScaleformManager *self, class IMenu &arMenu,
                          void *aspMovie, char const *apMenuName,
                          char const *apMenuObjPath, int aeScaleMode,
                          float afBackgroundAlpha);
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void *MemoryManager_Allocate(MemoryManager *self, unsigned __int64 aSize,
                           unsigned int auiAlignment, bool abAlignmentRequired);
extern void BSGFxObject_make_unique_ptr_BSGFxShaderFXTarget_Scaleform_GFx_Value(void *arPointer, void *arParam1);
extern void BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(BSGFxShaderFXTarget *self, int aeColorType,
                          float aBrightness);
extern void GameMenuBase_SetUpButtonBar(GameMenuBase *self,
                          class BSGFxShaderFXTarget &arParentObject,
                          char const *apButtonBarPath, int aeColorType);
extern class HUDModeType const &HUDMode_QLockpickingMode();
extern void SendHUDMessage_PushHudMode(class HUDModeType const &arHUDMode);
extern bool Scaleform_GFx_Value_ObjectInterface_Invoke(void *self, void *pdata, void *presult,
                          char const *name, void *pargs, unsigned __int64 nargs,
                          bool isdobj);
extern unsigned int Rumble_AddContinuousRumble(int aeType, float afIntensity);
extern class BGSSoundDescriptorForm *BGSAudio_GetSoundDescriptor_char(char const *apFormName);
extern class BSAudio &BSAudioManager_QInstance();
extern bool BSAudioManager_GetSoundHandle(BSAudioManager *self, class BSSoundHandle &arHandle,
                          class BSISoundDescriptor const &arDescriptor,
                          float afDistance, unsigned int auiUsageFlags,
                          void *apData);
extern class BGSReverbParameters *BGSAudio_QUIOutputModel();
extern void BSSoundHandle_SetOutputModel(BSSoundHandle *self,
                          class BSISoundOutputModel const *apOutputModel);
extern void GameMenuBase_SetViewportRect(GameMenuBase *self, void *arViewportRect);
extern class BSFixedString const &InterfaceStrings_QVignetteMenu();
extern void UIMessageQueue_AddMessage(UIMessageQueue *self,
                          class BSFixedString const &arMenu, int aeType);
extern void VatsEffectControl_Disable(bool abClearTargets);
extern void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void *self, void *val, void *pobj);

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
      Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, object);
      pObjectInterface = 0;
    }
    Type = 5;
    number = v;
  }
  bool IsManagedValue() const { return (Type & 0x40) != 0; }
  ~Value() {
    if (IsManagedValue()) {
      Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, object);
      pObjectInterface = 0;
    }
    Type = 0;
  }
  bool Invoke(const char *name, const Value *args = 0, size_t n = 0) {
    return Scaleform_GFx_Value_ObjectInterface_Invoke(pObjectInterface, object, 0, name,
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
extern NiMatrix3 NiMatrix3_IDENTITY;
extern NiPoint3 NiPoint3_ZERO;
extern float fLockMaxAngle_uValue_str, fPickMaxAngle_uValue_str;
extern BSSoundHandle BSSoundHandle_NullHandle;
extern BSScaleformManager *BSTSingletonSDMBase_pinstanceS_BSScaleformManager;
extern UIMessageQueue *BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern unsigned MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned LockpickingMenu_uiRotateLockRumbleID_S, LockpickingMenu_uiPickDamageRumbleID_S;
struct ImageSpaceManager {
  char effects[0x1b0];
  unsigned disableCount;
};
extern ImageSpaceManager *ImageSpaceManager_pInstance;
extern bool VatsEffectControl_bEffectEnabled, VatsEffectControl_bDepthTestMask;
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
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(reinterpret_cast<char *>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, n, 16, true);
  }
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
    : OrigPickRotate(NiMatrix3_IDENTITY), OrigPickTranslate(NiPoint3_ZERO),
      pLockAnimManager(0), pLockIntroAnim(0), pLockRotateAnim(0),
      pPickAnimManager(0), pPickIntroAnim(0), pPickBendAnim(0),
      pPickBreakAnim(0), pCurrPickAnim(0), pCurrLockAnim(0), hLockModel(0),
      hPickModel(0), fCurrPickAnimElapsedSecs(FLT_MAX),
      fCurrLockAnimElapsedSecs(FLT_MAX), fPickAngle(0), fLockAngle(0),
      fLockDamagePickAngle(fLockMaxAngle_uValue_str), fPickBreakSecs(0),
      hPickTensionSound(BSSoundHandle_NullHandle), fSweetSpotCenter(0),
      fSweetSpotLength(0), fPartialPickLength(0), uiPicksBroken(0),
      bModelsInit(false), bAnimating(false), bTurningLock(false),
      bMenuCleanedUp(false), bTutorialMenuOpening(false), bCrimeDetected(false),
      VATSWasEnabled(false), VATSDepthTestMask(false) {
  menuFlags |= 0x408021;
  AppResourceCaching_Pause();
  if (BSScaleformManager_LoadMovie(BSTSingletonSDMBase_pinstanceS_BSScaleformManager, *this, &uiMovie, "LockpickingMenu",
                    "root1.LockpickingMenu_mc", 3, 0.0f)) {
    spLockRoot = new NiNode(0);
    BSGFxObject_make_unique_ptr_BSGFxShaderFXTarget_Scaleform_GFx_Value(&shaderTarget, &menuObj);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(shaderTarget, GAMEPLAY_HUD_COLOR, 1.0f);
    shaderTargets.Add(shaderTarget);
    GameMenuBase_SetUpButtonBar(this, *shaderTarget, "ButtonHintBar_mc", GAMEPLAY_HUD_COLOR);
    inputContext = 12;
    SendHUDMessage_PushHudMode(HUDMode_QLockpickingMode());
    Value params[2];
    params[0].SetNumber(-fPickMaxAngle_uValue_str);
    params[1].SetNumber(fPickMaxAngle_uValue_str);
    menuObj.Invoke("SetPickMinMax", params, 2);
    if (LockpickingMenu_uiRotateLockRumbleID_S == ~0u)
      LockpickingMenu_uiRotateLockRumbleID_S = Rumble_AddContinuousRumble(Rumble::SMALL_MOTOR, 0);
    if (LockpickingMenu_uiPickDamageRumbleID_S == ~0u)
      LockpickingMenu_uiPickDamageRumbleID_S = Rumble_AddContinuousRumble(Rumble::BIG_MOTOR, 0);
    BGSSoundDescriptorForm *desc = BGSAudio_GetSoundDescriptor_char("UILockpickingPickTensionLPM");
    if (desc) {
      const BSISoundDescriptor &sound = desc->sound;
      BSAudioManager_GetSoundHandle(&BSAudioManager_QInstance(), hPickTensionSound, sound, 0, 0, 0);
      BSSoundHandle_SetOutputModel(&hPickTensionSound, BGSAudio_QUIOutputModel());
    }
    menuObj.Invoke("InitLockpickingMenu");
    struct Rect {
      float left, right, top, bottom;
    } renderArea = {0.05f, 0.95f, 0.05f, 0.95f};
    GameMenuBase_SetViewportRect(this, &renderArea);
    UIMessageQueue *queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    UIMessageQueue_AddMessage(queue, InterfaceStrings_QVignetteMenu(), UIMT_SHOW);
    ++ImageSpaceManager_pInstance->disableCount;
    if (VatsEffectControl_bEffectEnabled) {
      VatsEffectControl_Disable(false);
      VATSWasEnabled = true;
      VATSDepthTestMask = VatsEffectControl_bDepthTestMask;
    }
  }
}
}   // namespace ns_LockpickingMenu_ctor

// @f4 0x14129cb70  game/interface/menus/LockpickingMenu.cpp:1067
namespace ns_LockpickingMenu_OpenLockpickingMenu {
// src: PC_PDB_2019 0x14129cb70

enum MEM_CONTEXT
{
    MEM_CONTEXT_LOCKPICKING = 0x42
};

// Thread-local active memory allocation context (.tls + 0x9c0).
extern __declspec(thread) MEM_CONTEXT etMemContextS;

struct AutoMemContext
{
    AutoMemContext(MEM_CONTEXT aeContext)
    {
        m_eOldContext = etMemContextS;
        etMemContextS = aeContext;
    }

    ~AutoMemContext()
    {
        etMemContextS = m_eOldContext;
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


class ExtraLock : public BSExtraData
{
public:
    REFR_LOCK* pLock;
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

extern const char* sImpossibleLock_uValue_str;
extern const char* sOutOfLockpicks_uValue_str;
extern TESBoundObject* pLockpick;
extern TESObjectREFR* pPlayer_2;
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern TESObjectREFR* LockpickingMenu_pLockTarget_S;
extern LOCK_LEVEL LockpickingMenu_eLockLevel_S;
extern uint64_t uiUnlockDoorDelayTimer;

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
            SendHUDMessage::ShowHUDMessage(sImpossibleLock_uValue_str, "DRSLocked", true, true);
        }
        else
        {
            if (pPlayer_2->GetInventoryObjectCount(pLockpick) != 0 ||
                (pKey && pPlayer_2->GetInventoryObjectCount(pKey) != 0))
            {
                LockpickingMenu_pLockTarget_S = apLockedRef;
                UIMessageQueue* pQueue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
                LockpickingMenu_eLockLevel_S = eLevel;
                uiUnlockDoorDelayTimer = 0;
                pQueue->AddMessage(InterfaceStrings::QLockpickingMenu(), UI_MESSAGE_SHOW);
            }
            else
            {
                SendHUDMessage::ShowHUDMessage(sOutOfLockpicks_uValue_str, "DRSLocked", true, true);
            }
        }
    }
}
}   // namespace ns_LockpickingMenu_OpenLockpickingMenu

// @f4 0x14129ccc0  game/interface/menus/LockpickingMenu.cpp:303
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_LockpickingMenu_Init3DElements {
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class NiColor {
  public:
    float r, g, b;
    NiColor(float red, float green, float blue) : r(red), g(green), b(blue) {}
    NiColor(const NiColor &c) : r(c.r), g(c.g), b(c.b) {}
};

struct NiUpdateData {
    float fTime;
    NiCamera* pCamera;
    unsigned uiFlags, uiRenderObjects, uiFadeNodeDepth;
    NiUpdateData() : fTime(0), pCamera(0), uiFlags(0), uiRenderObjects(0), uiFadeNodeDepth(0) {}
};

struct NiNode {
    struct Dispatch {
        void *inherited[58];
        void (*AttachChild)(NiNode *, NiNode *, bool);
    } *methods;
    char objectState[0x28];
    NiTransform local;
    void SetTranslate(const NiPoint3 &p) {
        local.m_Translate.x = p.x;
        local.m_Translate.y = p.y;
        local.m_Translate.z = p.z;
    }
};

struct ModelEntry {
    char entryState[0x20];
    NiNode *pRoot;
};

struct NiControllerSequence {
    struct Dispatch {
        void *inherited[40];
        void (*Deactivate)(NiControllerSequence *, float, bool);
    } *methods;
    char sequenceState[0x38];
    unsigned m_eCycleType;
};

class NiControllerManager {
  public:
    char controllerState[0x60];
    struct ActiveSequences {
        NiControllerSequence **array;
        unsigned capacity, size;
    } m_kActiveSequences;
    void DeactivateAll(float easeOutTime) {
        for (unsigned i = 0; i < m_kActiveSequences.size; ++i) {
            NiControllerSequence *seq = m_kActiveSequences.array[i];
            seq->methods->Deactivate(seq, easeOutTime, false);
        }
    }
};

// Both load settings are cleared together before the six option bits are set.
struct ModelArgs {
    int iLODFadeMult;
    struct LoadLevel {
        unsigned value;
    } loadLevel;
    unsigned char prepareAfterLoad : 1, faceGenModel : 1, useErrorMarker : 1, performProcess : 1,
        createFadeNode : 1, loadTextures : 1;
    ModelArgs()
        : iLODFadeMult(0), loadLevel(), prepareAfterLoad(1), faceGenModel(0), useErrorMarker(1),
          performProcess(1), createFadeNode(1), loadTextures(1) {}
};

struct ModelHandle {
    ModelEntry *pEntry;
    NiNode *Get() const { return pEntry->pRoot; }
};

class TESBoundObject;
struct BGSDefaultObjectManager {
    char precedingObjects[0x48];
    TESBoundObject *skeletonKey;
};

class GameMenuBase {
  public:
    virtual ~GameMenuBase();

  private:
    char menuState[0xe0 - 8];
};

extern float fLockPositionYWide_uValue_str, fLockPositionY_uValue_str, fLockMaxAngle_uValue_str, fLockPositionX_uValue_str, fLockPositionZ_uValue_str, DEG_TO_RAD_LockpickingMenu,
    fLockCenterOffset_uValue_str;

class LockpickingMenu : public GameMenuBase {
    NiMatrix3 OrigPickRotate;
    NiPoint3 OrigPickTranslate;
    NiControllerManager *pLockAnimManager;
    NiControllerSequence *pLockIntroAnim;
    NiControllerSequence *pLockRotateAnim;
    NiControllerManager *pPickAnimManager;
    NiControllerSequence *pPickIntroAnim;
    NiControllerSequence *pPickBendAnim;
    NiControllerSequence *pPickBreakAnim;
    NiControllerSequence *pCurrPickAnim;
    NiControllerSequence *pCurrLockAnim;
    // Each resource handle supplies an entry pointer. The root follows its entry header.
    ModelHandle hLockModel;
    ModelHandle hPickModel;
    // Both attachments borrow the root without changing its reference count.
    NiNode *spLockRoot;
    float fCurrPickAnimElapsedSecs, fCurrLockAnimElapsedSecs, fPickAngle, fLockAngle;
    char lockAndPickState[0x20];
    bool bModelsInit;

  protected:
    NiPoint3 GetLockCenterOffset() {
        float radians = (fLockMaxAngle_uValue_str - fLockAngle) * DEG_TO_RAD_LockpickingMenu;
        NiPoint3 direction(cosf(radians), 0.0f, sinf(radians));
        return direction * fLockCenterOffset_uValue_str;
    }

    void Init3DElements();
};
extern BGSDefaultObjectManager &BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
extern TESObjectREFR *pPlayer_2;
extern unsigned TESObjectREFR_GetInventoryObjectCount(const TESObjectREFR *, const TESBoundObject *);
// Demand takes the handle and the options by address. Its error code is unused.
extern int BSModelDB_Demand_BSResource(const char *, ModelHandle &, const ModelArgs &);
extern void AppResourceCaching_Pause();
extern unsigned BSGraphics_gState_uiBackBufferWidth, BSGraphics_gState_uiBackBufferHeight;
extern float fLockpickMenuLightPosX_uValue_str, fLockpickMenuLightPosY_uValue_str, fLockpickMenuLightPosZ_uValue_str, fLockpickMenuLightDiffuseX_uValue_str, fLockpickMenuLightDiffuseY_uValue_str, fLockpickMenuLightDiffuseZ_uValue_str,
    fLockpickMenuLightRadius_uValue_str, fLockpickingBrightness_uValue_str;
// Update receives the model root directly as its scene object.
extern void NiAVObject_Update(NiNode *, NiUpdateData &);
extern NiRTTI NiControllerManager_ms_RTTI;
// The root supplies the object base and the type filter selects a controller manager.
extern NiControllerManager *NiObjectNET_GetController(const NiNode *, const NiRTTI *);
extern NiControllerSequence *NiControllerManager_GetSequenceByName(NiControllerManager *, const BSFixedString &);
// StartAnimations receives the same root without a base adjustment.
extern void NiTimeController_StartAnimations(NiNode *);
extern const BSFixedString &InterfaceStrings_QLockpickingMenu3D();
// Create returns the same renderer pointer passed to all four methods.
namespace Interface3D {
class Renderer;
}
extern Interface3D::Renderer *Interface3D_Renderer_Create(const BSFixedString &, int, float, bool);
extern void Interface3D_Renderer_Enable(Interface3D::Renderer *, bool);
extern void Interface3D_Renderer_MainScreen_SetBackgroundMode(Interface3D::Renderer *, int);
// The attached scene object is the root used for both child calls.
extern void Interface3D_Renderer_MainScreen_SetScreenAttached3D(Interface3D::Renderer *, NiNode *);
extern void Interface3D_Renderer_MainScreen_AddPointLight(Interface3D::Renderer *, NiPoint3, NiColor, float, float);

// src: PC_PDB_2019 0x14129ccc0
void LockpickingMenu::Init3DElements() {
    if (bModelsInit)
        return;
    TESBoundObject *key = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance().skeletonKey;
    ModelArgs dbArgs;
    const char *path = key && TESObjectREFR_GetInventoryObjectCount(pPlayer_2, key)
                           ? "Interface/Lockpicking/LockPickSkeletonKey01.nif"
                           : "Interface/Lockpicking/LockPick01.nif";
    BSModelDB_Demand_BSResource(path, hPickModel, dbArgs);
    BSModelDB_Demand_BSResource("Interface/Lockpicking/LockPickLock01.nif", hLockModel, dbArgs);
    AppResourceCaching_Pause();

    const float screenY =
        float(BSGraphics_gState_uiBackBufferWidth) / float(BSGraphics_gState_uiBackBufferHeight) > 4.0f / 3.0f ? fLockPositionYWide_uValue_str : fLockPositionY_uValue_str;
    const NiPoint3 origin(fLockPositionX_uValue_str, screenY, fLockPositionZ_uValue_str);
    NiUpdateData UpdateData1;
    const NiPoint3 &center = GetLockCenterOffset();
    const NiPoint3 &xAdjusted = NiPoint3(origin.x - center.x, origin.y, origin.z);
    const float depth = xAdjusted.y - center.y;
    const NiPoint3 &pivot = NiPoint3(xAdjusted.x, depth, xAdjusted.z - center.z);
    OrigPickTranslate.x = pivot.x;
    OrigPickTranslate.y = pivot.y;
    OrigPickTranslate.z = pivot.z;

    const NiPoint3 delta = GetLockCenterOffset();
    NiPoint3 position;
    position.x = pivot.x + delta.x;
    position.z = pivot.z + delta.z;
    position.y = depth + delta.y;

    hPickModel.Get()->SetTranslate(position);
    NiAVObject_Update(hPickModel.Get(), UpdateData1);
    hLockModel.Get()->SetTranslate(origin);
    NiUpdateData UpdateData2;
    NiAVObject_Update(hLockModel.Get(), UpdateData2);

    NiControllerManager *manager = NiObjectNET_GetController(hLockModel.Get(), &NiControllerManager_ms_RTTI);
    if (manager) {
        pLockAnimManager = manager;
        pLockIntroAnim = NiControllerManager_GetSequenceByName(pLockAnimManager, BSFixedString("Intro"));
        pLockRotateAnim = NiControllerManager_GetSequenceByName(pLockAnimManager, BSFixedString("Rotate"));
        if (pLockRotateAnim)
            pLockRotateAnim->m_eCycleType = NiTimeController::CLAMP;
        pLockAnimManager->DeactivateAll(0.0f);
        NiTimeController_StartAnimations(hLockModel.Get());
    }

    manager = NiObjectNET_GetController(hPickModel.Get(), &NiControllerManager_ms_RTTI);
    if (manager) {
        pPickAnimManager = manager;
        pPickIntroAnim = NiControllerManager_GetSequenceByName(pPickAnimManager, BSFixedString("Intro"));
        pPickBendAnim = NiControllerManager_GetSequenceByName(pPickAnimManager, BSFixedString("PickDamage"));
        pPickBreakAnim = NiControllerManager_GetSequenceByName(pPickAnimManager, BSFixedString("PickBreak"));
        if (pPickBreakAnim)
            pPickBreakAnim->m_eCycleType = NiTimeController::CLAMP;
        pPickAnimManager->DeactivateAll(0.0f);
        NiTimeController_StartAnimations(hPickModel.Get());
    }

    Interface3D::Renderer *renderer = Interface3D_Renderer_Create(InterfaceStrings_QLockpickingMenu3D(), UIDP_STANDARD, 0.0f, false);
    if (renderer) {
        Interface3D_Renderer_Enable(renderer, false);
        Interface3D_Renderer_MainScreen_SetBackgroundMode(renderer, ::Interface3D::BG_STATIC);
        spLockRoot->methods->AttachChild(spLockRoot, hPickModel.Get(), true);
        spLockRoot->methods->AttachChild(spLockRoot, hLockModel.Get(), true);
        Interface3D_Renderer_MainScreen_SetScreenAttached3D(renderer, spLockRoot);
        const NiPoint3 translation(fLockpickMenuLightPosX_uValue_str, fLockpickMenuLightPosY_uValue_str, fLockpickMenuLightPosZ_uValue_str);
        const NiColor diffuse(fLockpickMenuLightDiffuseX_uValue_str, fLockpickMenuLightDiffuseY_uValue_str, fLockpickMenuLightDiffuseZ_uValue_str);
        Interface3D_Renderer_MainScreen_AddPointLight(renderer, translation, diffuse, fLockpickMenuLightRadius_uValue_str, fLockpickingBrightness_uValue_str);
    }
    bModelsInit = true;
}
}   // namespace ns_LockpickingMenu_Init3DElements
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14129d3f0  game/interface/menus/LockpickingMenu.cpp:915
namespace ns_LockpickingMenu_SendLockInfoToMenu {
namespace Scaleform {
namespace GFx {

// A value exchanged with the Flash movie.
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 0x0a,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8f
    };

    class ObjectInterface {
    public:
        void ObjectRelease(Value* val, void* pobj);
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, size_t nargs, bool isdobj);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }
    void SetString(const char* pstring)
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_String;
        mValue.pString = pstring;
    }
    void SetUInt(unsigned int v)
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_UInt;
        mValue.UInt = v;
    }
    bool Invoke(const char* pmethodName, Value* presult, const Value* pargs, size_t nargs)
    {
        return pObjectInterface->Invoke(mValue.pData, presult, pmethodName, pargs, nargs, (Type & VTC_TypeMask) == VT_DisplayObject);
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    union {
        unsigned int UInt;
        const char* pString;
        void* pData;
    } mValue;
    size_t DataAux;
};

} // namespace GFx
} // namespace Scaleform

class TESBoundObject;

class TESObjectREFR {
public:
    unsigned int GetInventoryObjectCount(const TESBoundObject* apObject) const;
};

class IMenu {
public:
    virtual ~IMenu();

    uint8_t menuData[0x18];
    Scaleform::GFx::Value menuObj;
};

class LockpickingMenu : public IMenu {
protected:
    void SendLockInfoToMenu();
};

// The lock level names, indexed by the current lock's level.
extern Setting* pLockLevelNames[];
extern int LockpickingMenu_eLockLevel_S;
// The player, and the bobby pin.
extern TESObjectREFR* pPlayer_2;
extern TESBoundObject* pLockpick;

// Tells the menu the lock's level name and how many bobby pins the player has.  src: PC_PDB_2019 0x14129d3f0
void LockpickingMenu::SendLockInfoToMenu()
{
    Scaleform::GFx::Value params[2];
    params[0].SetString(pLockLevelNames[LockpickingMenu_eLockLevel_S]->uValue.str);
    params[1].SetUInt(pPlayer_2->GetInventoryObjectCount(pLockpick));
    menuObj.Invoke("SetLockInfo", 0, params, 2);
}
}   // namespace ns_LockpickingMenu_SendLockInfoToMenu

// @f4 0x14129d910  game/interface/menus/LockpickingMenu.cpp:709
namespace ns_LockpickingMenu_OnLockOpen {
class TESForm
{
public:
    char pad00[0x1A];
    uint8_t formType;  // 1A
};

class TESBoundObject : public TESForm
{
};


struct REFR_LOCK
{
    char pad00[0x8];
    TESBoundObject* key;  // 08
};

class BSIntrusiveRefCounted
{
public:
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->uiRefCount) == 0) {
            delete apObject;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& arPointer);
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld) {
            RefManager<T>::Release(pOld);
        }
    }

    T* pObject;
};

class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    ~ExtraDataList();
};

class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

class TESObjectREFR : public TESForm
{
public:
    void AddLockChange();
    bool IsCrimeToActivate();
    REFR_LOCK* GetLock() const;
    void AddInventoryItem(TESBoundObject* apObject, BSTSmartPointer<ExtraDataList> apExtra, uint32_t auiCount, TESObjectREFR* apOldContainer,
                          const INSTANCE_FILTER* apFilter, const TESObjectREFR* apNewOwner);
    bool ActivateRef(TESObjectREFR* apActivator, TESBoundObject* apObject, int aiCount, bool abDefaultProcessingOnly, bool abFromScript,
                     bool abLooping);
};

class Actor : public TESObjectREFR
{
public:
    void RewardExperience(float afExperience, bool abDirect, TESObjectREFR* apSource, TESObjectWEAP* apWeapon);
};

class PlayerCharacter : public Actor
{
public:
    static PlayerCharacter* GetSingleton();

    char pad1B[0xDFC - 0x1B];
    uint8_t ucPlayerFlags;  // DFC
};

enum LOCK_LEVEL
{
    LOCK_LEVEL_VERY_EASY = 0
};

namespace GamePlayFormulas
{
float GetLockXPReward(LOCK_LEVEL aeLevel);
}

namespace LocksPicked
{
struct Event
{
};
}

template <class Event>
class BSTEventSource
{
public:
    void Notify(const Event& arEvent);
};

class BGSPickLockEvent
{
public:
    BGSPickLockEvent(TESObjectREFR* apActor, TESObjectREFR* apTarget, bool abCrime);

    uint32_t uiActorHandle;
    uint32_t uiTargetHandle;
    bool bCrime;
};


class BGSStoryEventManager : public BSTSingletonImplicit<BGSStoryEventManager>
{
public:
    template <class T>
    uint32_t AddEvent(const T& arEvent);

protected:
    uint32_t AddEvent(uint32_t auiEventIndex, const void* apEvent);
};

extern uint32_t BGSPickLockEvent_uiIndex;

template <class T>
uint32_t BGSStoryEventManager::AddEvent(const T& arEvent)
{
    return AddEvent(BGSPickLockEvent_uiIndex, &arEvent);
}

class BGSEntryPoint
{
public:
    enum ENTRY_POINT
    {
        ENTRY_POINT_CHANCE_FOR_LOCKPICK_KEY = 0x5A
    };

    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apPerkOwner, ...);
};

namespace BSRandom
{
uint32_t UnsignedInt(uint32_t auiMax);
}

enum UI_MESSAGE_TYPE
{
    UI_MESSAGE_HIDE = 3
};

class UIMessageQueue
{
public:
    static UIMessageQueue* GetSingleton();

    void AddMessage(const BSFixedString& arMenu, UI_MESSAGE_TYPE aeType);
};

namespace InterfaceStrings
{
const BSFixedString& QLockpickingMenu();
}

BSTEventSource<LocksPicked::Event>* LocksPicked_QEventSource();
void TESObjectREFR_UnLock(TESObjectREFR* apRef);

extern TESObjectREFR* LockpickingMenu_pLockTarget_S;
extern PlayerCharacter* pPlayer_2;
extern LOCK_LEVEL LockpickingMenu_eLockLevel_S;
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

inline PlayerCharacter* PlayerCharacter::GetSingleton()
{
    return pPlayer_2;
}

inline UIMessageQueue* UIMessageQueue::GetSingleton()
{
    return BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
}

class LockpickingMenu
{
protected:
    bool CheckForLockpickingCrime();
    void CleanupMenu();
    void OnLockOpen();

    char pad00[0x1B5];
    bool bCrimeChecked;  // 1B5
};

// src: PC_PDB_2019 0x14129d910
void LockpickingMenu::OnLockOpen()
{
    if (!LockpickingMenu_pLockTarget_S) {
        return;
    }
    PlayerCharacter::GetSingleton()->RewardExperience(GamePlayFormulas::GetLockXPReward(LockpickingMenu_eLockLevel_S), false, 0, 0);
    LockpickingMenu_pLockTarget_S->AddLockChange();
    LocksPicked_QEventSource()->Notify(LocksPicked::Event());
    if (!bCrimeChecked) {
        CheckForLockpickingCrime();
    }
    BGSPickLockEvent pickLockEvent(PlayerCharacter::GetSingleton(), LockpickingMenu_pLockTarget_S, LockpickingMenu_pLockTarget_S->IsCrimeToActivate());
    BGSStoryEventManager::QInstance().AddEvent(pickLockEvent);
    TESObjectREFR_UnLock(LockpickingMenu_pLockTarget_S);
    TESBoundObject* pKey = LockpickingMenu_pLockTarget_S->GetLock()->key;
    if (pKey) {
        float fkeyChance = 0.0f;
        BGSObjectInstance lockInstance(LockpickingMenu_pLockTarget_S, 0);
        BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::ENTRY_POINT_CHANCE_FOR_LOCKPICK_KEY, PlayerCharacter::GetSingleton(), &lockInstance, &fkeyChance);
        if (BSRandom::UnsignedInt(0xFFFFFFFF) % 100 < (uint32_t)fkeyChance) {
            PlayerCharacter::GetSingleton()->AddInventoryItem(pKey, BSTSmartPointer<ExtraDataList>(), 1, 0, 0, 0);
        }
    }
    CleanupMenu();
    if (LockpickingMenu_pLockTarget_S->formType == 0x20) {
        PlayerCharacter::GetSingleton()->ucPlayerFlags |= 8;
    }
    LockpickingMenu_pLockTarget_S->ActivateRef(PlayerCharacter::GetSingleton(), 0, 1, false, false, false);
    if (LockpickingMenu_pLockTarget_S->formType == 0x20) {
        PlayerCharacter::GetSingleton()->ucPlayerFlags &= ~8;
    }
    UIMessageQueue::GetSingleton()->AddMessage(InterfaceStrings::QLockpickingMenu(), UI_MESSAGE_HIDE);
}
}   // namespace ns_LockpickingMenu_OnLockOpen

// @f4 0x14129f5f0  bsmenu/tmenufactory.h:49
namespace ns_TMenuFactory_LockpickingMenu_g_pLockpickingMenuNameA_CreateMenu {
namespace Scaleform {

class SysAllocPaged;
class AllocInfo;

// A Scaleform memory heap.  src: modding community (CommonLibF4)
class MemoryHeap {
public:
    struct HeapDesc;
    class LimitHandler;

    virtual ~MemoryHeap();
    virtual void CreateArena(uint64_t arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(uint64_t arena) = 0;
    virtual bool ArenaIsEmpty(uint64_t arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(uint64_t newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(uint64_t size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(uint64_t size, uint64_t align, const AllocInfo* info = 0) = 0;
};

}

// Scaleform::Memory::pGlobalHeap, the heap Scaleform objects are allocated from (set by
// Scaleform::MemoryHeap::CreateRootHeapMH).  src: modding community (Buffout 4 PDB)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI (class key)
class UIMessage;

// src: RTTI (class key)
class LockpickingMenu : public IMenu {
public:
    // LockpickingMenu::LockpickingMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    LockpickingMenu* LockpickingMenu_ctor(UIMessage& message);
};

// src: modding community (Buffout 4 PDB)
extern char* g_pLockpickingMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a LockpickingMenu.  src: modding community (Buffout 4 PDB)
template <>
IMenu* TMenuFactory<LockpickingMenu, &g_pLockpickingMenuName>::CreateMenu(UIMessage& arMessage)
{
    MemoryContextScope context(66);
    void* memory = Scaleform_Memory_pGlobalHeap->Alloc(0x1C0);  // sizeof(LockpickingMenu)
    if (memory) {
        return static_cast<LockpickingMenu*>(memory)->LockpickingMenu_ctor(arMessage);
    }
    return 0;
}
}   // namespace ns_TMenuFactory_LockpickingMenu_g_pLockpickingMenuNameA_CreateMenu

// @f4 0x142acd060  game/interface/menus/LockpickingMenu.cpp:66
namespace ns_init_fLockMaxAngle {
// src: PC_PDB_2019 0x142acd060: fLockMaxAngle. One definition, two functions: its dynamic initializer 0x142acd060 and its atexit
// destructor 0x142bf4280.
SettingT<INISettingCollection> fLockMaxAngle("fLockMaxAngle:Interface", 90.0f);
}   // namespace ns_init_fLockMaxAngle

// @f4 0x142acd7f0  game/interface/menus/LockpickingMenu.cpp:60
namespace ns_init_fPickMouseRotationSpeed {
// src: PC_PDB_2019 0x142acd7f0: fPickMouseRotationSpeed. One definition, two functions: its dynamic initializer 0x142acd7f0 and its atexit
// destructor 0x142bf46c0.
SettingT<INISettingCollection> fPickMouseRotationSpeed("fPickMouseRotationSpeed:Interface", 15.0f);
}   // namespace ns_init_fPickMouseRotationSpeed

// @f4 0x142bf4240
// src: PC_PDB_2019 0x142accff0: fLockCenterOffset. One definition, two functions: its dynamic initializer 0x142accff0 and its atexit
// destructor 0x142bf4240.
SettingT<INISettingCollection> fLockCenterOffset("fLockCenterOffset:Interface", 1.3f);

// @f4 0x142bf4280
// src: PC_PDB_2019 0x142acd060: fLockMaxAngle. One definition, two functions: its dynamic initializer 0x142acd060 and its atexit
// destructor 0x142bf4280.
SettingT<INISettingCollection> fLockMaxAngle("fLockMaxAngle:Interface", 90.0f);

// @f4 0x142bf42c0
// src: PC_PDB_2019 0x142acd0d0: fLockPositionX. One definition, two functions: its dynamic initializer 0x142acd0d0 and its atexit
// destructor 0x142bf42c0.
SettingT<INISettingCollection> fLockPositionX("fLockPositionX:Interface", 0.0f);

// @f4 0x142bf4300
// src: PC_PDB_2019 0x142acd140: fLockPositionY. One definition, two functions: its dynamic initializer 0x142acd140 and its atexit
// destructor 0x142bf4300.
SettingT<INISettingCollection> fLockPositionY("fLockPositionY:Interface", -10.0f);

// @f4 0x142bf4340
// src: PC_PDB_2019 0x142acd1b0: fLockPositionYWide. One definition, two functions: its dynamic initializer 0x142acd1b0 and its atexit
// destructor 0x142bf4340.
SettingT<INISettingCollection> fLockPositionYWide("fLockPositionYWide:Interface", 70.0f);

// @f4 0x142bf4380
// src: PC_PDB_2019 0x142acd220: fLockPositionZ. One definition, two functions: its dynamic initializer 0x142acd220 and its atexit
// destructor 0x142bf4380.
SettingT<INISettingCollection> fLockPositionZ("fLockPositionZ:Interface", 1.0f);

// @f4 0x142bf43c0
// src: PC_PDB_2019 0x142acd290: fLockRotCenterOffsetX. One definition, two functions: its dynamic initializer 0x142acd290 and its atexit
// destructor 0x142bf43c0.
SettingT<INISettingCollection> fLockRotCenterOffsetX("fLockRotCenterOffsetX:Interface", -0.2f);

// @f4 0x142bf4400
// src: PC_PDB_2019 0x142acd300: fLockRotCenterOffsetZ. One definition, two functions: its dynamic initializer 0x142acd300 and its atexit
// destructor 0x142bf4400.
SettingT<INISettingCollection> fLockRotCenterOffsetZ("fLockRotCenterOffsetZ:Interface", 1.4f);

// @f4 0x142bf4440
// src: PC_PDB_2019 0x142acd370: fLockRotationSpeed. One definition, two functions: its dynamic initializer 0x142acd370 and its atexit
// destructor 0x142bf4440.
SettingT<INISettingCollection> fLockRotationSpeed("fLockRotationSpeed:Interface", 80.0f);

// @f4 0x142bf4480
// src: PC_PDB_2019 0x142acd3e0: fLockpickMenuLightDiffuseX. One definition, two functions: its dynamic initializer 0x142acd3e0 and its atexit
// destructor 0x142bf4480.
SettingT<INISettingCollection> fLockpickMenuLightDiffuseX("fLockpickMenuLightDiffuseX:Interface", 0.95f);

// @f4 0x142bf44c0
// src: PC_PDB_2019 0x142acd450: fLockpickMenuLightDiffuseY. One definition, two functions: its dynamic initializer 0x142acd450 and its atexit
// destructor 0x142bf44c0.
SettingT<INISettingCollection> fLockpickMenuLightDiffuseY("fLockpickMenuLightDiffuseY:Interface", 0.984f);

// @f4 0x142bf4500
// src: PC_PDB_2019 0x142acd4c0: fLockpickMenuLightDiffuseZ. One definition, two functions: its dynamic initializer 0x142acd4c0 and its atexit
// destructor 0x142bf4500.
SettingT<INISettingCollection> fLockpickMenuLightDiffuseZ("fLockpickMenuLightDiffuseZ:Interface", 0.9f);

// @f4 0x142bf4540
// src: PC_PDB_2019 0x142acd530: fLockpickMenuLightPosX. One definition, two functions: its dynamic initializer 0x142acd530 and its atexit
// destructor 0x142bf4540.
SettingT<INISettingCollection> fLockpickMenuLightPosX("fLockpickMenuLightPosX:Interface", 30.0f);

// @f4 0x142bf4580
// src: PC_PDB_2019 0x142acd5a0: fLockpickMenuLightPosY. One definition, two functions: its dynamic initializer 0x142acd5a0 and its atexit
// destructor 0x142bf4580.
SettingT<INISettingCollection> fLockpickMenuLightPosY("fLockpickMenuLightPosY:Interface", -25.0f);

// @f4 0x142bf45c0
// src: PC_PDB_2019 0x142acd610: fLockpickMenuLightPosZ. One definition, two functions: its dynamic initializer 0x142acd610 and its atexit
// destructor 0x142bf45c0.
SettingT<INISettingCollection> fLockpickMenuLightPosZ("fLockpickMenuLightPosZ:Interface", 100.0f);

// @f4 0x142bf4600
// src: PC_PDB_2019 0x142acd680: fLockpickMenuLightRadius. One definition, two functions: its dynamic initializer 0x142acd680 and its atexit
// destructor 0x142bf4600.
SettingT<INISettingCollection> fLockpickMenuLightRadius("fLockpickMenuLightRadius:Interface", 480.0f);

// @f4 0x142bf4680
// src: PC_PDB_2019 0x142acd780: fPickMaxAngle. One definition, two functions: its dynamic initializer 0x142acd780 and its atexit
// destructor 0x142bf4680.
SettingT<GameSettingCollection> fPickMaxAngle("fPickMaxAngle", 90.0f);

// @f4 0x142bf46c0
// src: PC_PDB_2019 0x142acd7f0: fPickMouseRotationSpeed. One definition, two functions: its dynamic initializer 0x142acd7f0 and its atexit
// destructor 0x142bf46c0.
SettingT<INISettingCollection> fPickMouseRotationSpeed("fPickMouseRotationSpeed:Interface", 15.0f);

// @f4 0x142bf4700
// src: PC_PDB_2019 0x142acd860: fPickRotationSpeed. One definition, two functions: its dynamic initializer 0x142acd860 and its atexit
// destructor 0x142bf4700.
SettingT<INISettingCollection> fPickRotationSpeed("fPickRotationSpeed:Interface", 400.0f);

// @f4 0x142bf4740
// src: PC_PDB_2019 0x142acd910: fUnlockDoorDelay. One definition, two functions: its dynamic initializer 0x142acd910 and its atexit
// destructor 0x142bf4740.
SettingT<INISettingCollection> fUnlockDoorDelay("fUnlockDoorDelay:Interface", 1.5f);
