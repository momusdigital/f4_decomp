// Functions of game/interface/menus/ScopeMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <math.h>
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "TESForm.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "shared/BSGFxShaderFXTarget.h"
#include "shared/SWFToCodeFunctionHandler.h"
#include "shared/BSInputEventUser.h"
#include "types/ImageSpaceModifierInstance.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/NiRTTI.h"
#include "types/ButtonEvent.h"
#include "NiPointer.h"
#include "enums/HUDColorTypes.h"
#include "enums/UI_DEPTH_PRIORITY.h"

// @f4 0x140bb6df0  game/interface/menus/ScopeMenu.cpp:202
namespace ns_ScopeMenu_ctor {
class UIMessage;
namespace ScopeMenuUtil {
class FadeCallback;
}
namespace Scaleform {
namespace GFx {
class Value {
  char valueState[32];
};
} // namespace GFx
} // namespace Scaleform
using Scaleform::GFx::Value;
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
protected:
  Value menuObj;

public:
  void SetMenuCanBeVisible(bool);

protected:
  void *uiMovie;
  BSFixedString CustomRendererName;
  BSFixedString MenuName;
  unsigned uiMenuFlags;
  unsigned inputState, platform;
  unsigned char ucDepthPriority;
  int eInputContext;
};
struct ShaderTargets : public BSTArrayHeapAllocator, public BSTArrayBase {
  void Append(BSGFxShaderFXTarget *target) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    unsigned index = AddUninitialized(allocator, capacity, sizeof(target));
    BSGFxShaderFXTarget **slot =
        static_cast<BSGFxShaderFXTarget **>(data) + index;
    if (slot)
      *slot = target;
  }
};
class GameMenuBase : public IMenu {
protected:
  GameMenuBase();
  ShaderTargets ShaderFXObjectsA;
  BSGFxShaderFXTarget *pFilterHolder;
  char effects[80];
};

class BSInputEnableLayer {
public:
  unsigned layerID;
};
template <class T> struct MenuPointer {
  T *ptr;
  MenuPointer() : ptr(0) {}
  T *operator->() const { return ptr; }
};
class ScopeMenu : public GameMenuBase {
public:
  ScopeMenu(const UIMessage &) throw();
  virtual ~ScopeMenu();
  MenuPointer<ScopeMenuUtil::FadeCallback> spFadeCallback;
  MenuPointer<BSInputEnableLayer> spInputLayer;
  MenuPointer<ImageSpaceModifierInstance> spImageSpaceMod;
  bool bWasIn3rdPerson;
};
class NiUpdateData {
public:
  float time;
  void *camera, *updateObjects;
  unsigned flags;
  NiUpdateData() : time(0), camera(0), updateObjects(0), flags(0) {}
};
class NiNode;
class NiAVObject : public NiRefObject {
public:
  virtual const NiRTTI *GetRTTI() const;
  virtual NiNode *IsNode();
  virtual const NiNode *IsNode() const;
  void Update(NiUpdateData &);
  char netAndTransform[0x50];
  NiPoint3 translation;
};
class NiNode : public NiAVObject {};
class BSScaleformManager;
class BSInputEnableManager {
public:
  bool AllocateNewLayer(BSInputEnableLayer *&, const char *);
  void EnableUserEvent(unsigned, unsigned, bool, int);
  void EnableOtherEvent(unsigned, unsigned, bool, int);
};
namespace Interface3D {
enum BackgroundMode { kDefaultBackground };
enum ScreenMode { kScopeScreen = 2 };
class Renderer {
public:
  char renderState[0x53];
  bool bEnabledOnMainScreen;
  void MainScreen_SetScreenAttached3D(NiAVObject *);
  void MainScreen_SetBackgroundMode(BackgroundMode);
  void Offscreen_SetDisplayMode(ScreenMode, const char *, const char *);
  void Enable(bool);
};
} // namespace Interface3D
struct ModelEntry {
  char resourceState[32];
  NiAVObject *object;
};
struct ModelQueue {
  unsigned lock;
  ModelEntry *head, **tail;
};
extern void BSResource_EntryQueue_Push_NiNode(void *, void *);
struct ReleaseQueue {
  ModelQueue buckets[512];
  volatile unsigned step;
  void PushAbsolute(ModelEntry *entry, unsigned n) {
    BSResource_EntryQueue_Push_NiNode(&buckets[n % 512], entry);
  }
  void Push(ModelEntry *entry, unsigned delay) {
    PushAbsolute(entry, step + delay);
  }
};
struct ModelDatabase {
  char cacheAndStreamer[0x88700];
  ReleaseQueue queue;
};
extern ModelDatabase *BSTSingletonSDMBase_pinstanceS_BSModelDB;
struct ModelArgs {
  int lod;
  unsigned loadLevel;
  unsigned char prepareAfterLoad : 1, faceGenModel : 1, useErrorMarker : 1,
      performProcess : 1, createFadeNode : 1, loadTextures : 1;
  ModelArgs()
      : lod(0), loadLevel(0), prepareAfterLoad(1), faceGenModel(0),
        useErrorMarker(1), performProcess(1), createFadeNode(1),
        loadTextures(1) {}
};
extern BSScaleformManager *BSTSingletonSDMBase_pinstanceS_BSScaleformManager;
extern BSInputEnableManager *BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern unsigned BSGraphics_gState_uiBackBufferHeight, BSGraphics_gState_uiBackBufferWidth;
extern SettingT<INISettingCollection> sFlatModelNif16x10, sFlatModelNif,
    sFlatModelMaterial, fUIFlatModel_TranslateX, fUIFlatModel_TranslateY,
    fUIFlatModel_TranslateZ;
namespace InterfaceStrings {
const BSFixedString &QScopeMenu();
}
extern class BSFixedString &BSFixedString_operator_assign(BSFixedString *self,
                                          class BSFixedString const &aRhs);
extern char const *BSFixedString_QString(BSFixedString const *self);
extern bool BSScaleformManager_LoadMovie(BSScaleformManager *self, class IMenu &arMenu,
                          void *aspMovie, char const *apMenuName,
                          char const *apMenuObjPath, int aeScaleMode,
                          float afBackgroundAlpha);

extern void BSGFxObject_make_unique_ptr_BSGFxShaderFXTarget_Scaleform_GFx_Value(void *arPointer, void *arParam1);
extern void GameMenuBase_SetUpButtonBar(GameMenuBase *self,
                          class BSGFxShaderFXTarget &arParentObject,
                          char const *apButtonBarPath, int aeColorType);
extern void *Interface3D_Renderer_Create(class BSFixedString const &astrName, int aeDepth,
                           float aFOV, bool aAlwaysRenderWhenEnabled);
class NiTexture {
public:
  static void SetAllowDegrade(bool);
};
extern int BSModelDB_Demand_BSResource(char const *apNameText, void *arResult, void *arArgs);

extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void *apEntry);

// src: PC_PDB_2019 0x140bb6df0
ScopeMenu::ScopeMenu(const UIMessage &) throw() : bWasIn3rdPerson(false) {
  BSFixedString_operator_assign(&CustomRendererName, InterfaceStrings::QScopeMenu());
  uiMenuFlags |= 0x208000;
  ucDepthPriority = 3;
  eInputContext = 17;
  const char *name = BSFixedString_QString(&InterfaceStrings::QScopeMenu());
  BSScaleformManager_LoadMovie(BSTSingletonSDMBase_pinstanceS_BSScaleformManager, *this, &uiMovie, name, "_root.ScopeMenuInstance",
                3, 0.0f);
  SetMenuCanBeVisible(false);
  BSGFxObject_make_unique_ptr_BSGFxShaderFXTarget_Scaleform_GFx_Value(&pFilterHolder, &menuObj);
  ShaderFXObjectsA.Append(pFilterHolder);
  GameMenuBase_SetUpButtonBar(this, *pFilterHolder, "ButtonHintInstance", GAMEPLAY_HUD_COLOR);
  BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->AllocateNewLayer(spInputLayer.ptr, "Scope Menu Input Layer");
  BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->EnableUserEvent(spInputLayer->layerID, 0x120, false, 2);
  BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->EnableOtherEvent(spInputLayer->layerID, 0x20, false, 2);
  Interface3D::Renderer *renderer = static_cast<Interface3D::Renderer *>(
      Interface3D_Renderer_Create(CustomRendererName, UIDP_SCOPE, 0.0f, false));
  if (renderer) {
    NiTexture::SetAllowDegrade(false);
    ModelEntry *hModel = 0;
    ModelArgs argstype;
    float aspect = float(BSGraphics_gState_uiBackBufferWidth) / float(BSGraphics_gState_uiBackBufferHeight);
    if (fabsf(1.6f - aspect) <= 0.0001f)
      BSModelDB_Demand_BSResource(sFlatModelNif16x10.uValue.str, &hModel, &argstype);
    else
      BSModelDB_Demand_BSResource(sFlatModelNif.uValue.str, &hModel, &argstype);
    NiAVObject *model = hModel->object->IsNode();
    if (model)
      model->IncRefCount();
    float x = fUIFlatModel_TranslateX.uValue.f;
    float y = fUIFlatModel_TranslateY.uValue.f;
    float z = fUIFlatModel_TranslateZ.uValue.f;
    model->translation.x = x;
    model->translation.y = y;
    model->translation.z = z;
    NiUpdateData data;
    model->Update(data);
    renderer->MainScreen_SetScreenAttached3D(model);
    renderer->bEnabledOnMainScreen = true;
    renderer->MainScreen_SetBackgroundMode(Interface3D::kDefaultBackground);
    renderer->Offscreen_SetDisplayMode(Interface3D::kScopeScreen, 0,
                                       sFlatModelMaterial.uValue.str);
    renderer->Enable(false);
    NiTexture::SetAllowDegrade(true);
    model->DecRefCount();
    ModelEntry *entry = hModel;
    if (entry) {
      ModelDatabase *db = BSTSingletonSDMBase_pinstanceS_BSModelDB;
      if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry))
        db->queue.Push(entry, 511);
    }
  }
}
}   // namespace ns_ScopeMenu_ctor

// @f4 0x140bb76f0  game/interface/menus/ScopeMenu.cpp:395
namespace ns_ScopeMenu_AdvanceMovie {
// src: PC_PDB_2019 0x140bb76f0 (function name, parameters and the locals)
// src: PDB 1.10.155 (namespace, class, struct, enumeration, member, method, virtual function and template argument names, the
// layouts of the stand-in types; untouched ranges are gaps named by their offset)

class UIMessage;
struct BSActiveGraphIfInactiveEvent;
enum MENU_RENDER_CONTEXT
{
};
enum UI_MESSAGE_RESULTS
{
};
template <class T> class NiRect;

namespace BGSInventoryListEvent
{
    struct Event;
}

// src: PDB 1.10.155 (enumeration, the enumerator the code passes)
enum DIALOGUE_SUBTYPE
{
    DST_MISC_BREATH_EXIT_BOW_ZOOM_SOUND = 0x6b
};

// src: PDB 1.10.155 (enumeration, the enumerator the code passes)
enum ACTOR_VALUE_MODIFIER
{
    AVM_DAMAGE = 2
};

namespace Scaleform
{
    namespace GFx
    {
        // src: PDB 1.10.155 (class Value: the script value, its layout and the members the code uses)
        class Value
        {
        protected:
            enum ValueTypeControl
            {
                VTC_TypeMask = 0x8f
            };

            class ObjectInterface
            {
            public:
                bool Invoke(void* apData, Value* apResult, const char* apName, const Value* apArgs, unsigned __int64 auiArgCount,
                            bool abDisplayObject);
            };

        public:
            enum ValueType
            {
                VT_DisplayObject = 0x0a
            };

            __forceinline ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
            __forceinline bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }

            __forceinline bool Invoke(const char* apName, Value* apResult, const Value* apArgs, unsigned __int64 auiArgCount)
            {
                return pObjectInterface->Invoke(mValue.pData, apResult, apName, apArgs, auiArgCount, IsDisplayObject());
            }

            __forceinline bool Invoke(const char* apName, Value* apResult = 0)
            {
                return Invoke(apName, apResult, 0, 0);
            }

        protected:
            ObjectInterface* pObjectInterface;

            union ValueUnion
            {
                long IValue;
                unsigned long UIValue;
                double NValue;
                bool BValue;
                const char* pString;
                const char** pStringManaged;
                const wchar_t* pStringW;
                void* pData;
            };

            ValueType Type;
            ValueUnion mValue;
            unsigned __int64 DataAux;
        };

        class Movie;

        // src: PDB 1.10.155 (class FunctionHandler and its Params: the arguments of a call from the script)
        class FunctionHandler
        {
        public:
            struct Params
            {
                Value* pRetVal;
                Movie* pMovie;
                Value* pThis;
                Value* pArgsWithThisRef;
                Value* pArgs;
                unsigned int ArgCount;
                void* pUserData;
            };
        };
    }
}


// src: PDB 1.10.155 (virtual slots 0 to 2; the size, 0x10)
class SWFToCodeFunctionHandler
{
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params&);
    virtual void MapCodeObjectFunctions();

    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (bases, member, virtual slots 3 to 18, members and QPriority; the size, 0x70)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage&);
    virtual void AdvanceMovie(float, unsigned __int64);
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual bool PassesRenderConditionText(MENU_RENDER_CONTEXT, const BSFixedString&) const;
    virtual void SetIsTopButtonBar(bool);
    virtual void OnMenuStackChanged(const BSFixedString&, bool);
    virtual void OnMenuDisplayStateChanged();
    virtual void OnAddedToMenuStack();
    virtual void OnRemovedFromMenuStack();
    virtual bool CanAdvanceMovie(bool) const;
    virtual bool CanHandleWhenDisabled(const ButtonEvent*);
    virtual bool OnButtonEventRelease(const BSFixedString&);
    virtual bool CacheShaderFXQuadsForRenderer_Impl();
    virtual void TransferCachedShaderFXQuadsForRenderer(const BSFixedString&);
    virtual void SetViewportRect(const NiRect<float>&);

    unsigned char QPriority() const { return ucDepthPriority; }

    Scaleform::GFx::Value MenuObj;  // 20
    uint8_t unknown040[0x20];       // 40
    bool bPassesTopMenuTest;        // 60
    bool bMenuCanBeVisible;         // 61
    bool bHasQuadsForCumstomRenderer;  // 62
    bool bHasDoneFirstAdvanceMovie;    // 63
    unsigned char ucDepthPriority;     // 64
    uint8_t unknown065[0xb];           // 65
};

// src: PDB 1.10.155 (base, virtual slot 19; the size, 0xE0)
class GameMenuBase : public IMenu
{
private:
    virtual void unknown098();

public:
    uint8_t unknown070[0x70];
};

// src: PDB 1.10.155 (base; the size, 0x100)
class ScopeMenu : public GameMenuBase
{
public:
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);

    uint8_t unknown0e0[0x20];
};


class ActorValueInfo;

// src: PDB 1.10.155 (class, virtual slots 0 to 10; the size, 0x8)
class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo&) const;
    virtual float GetPermanentActorValue(const ActorValueInfo&) const;
    virtual float GetBaseActorValue(const ActorValueInfo&) const;
    virtual void SetBaseActorValue(const ActorValueInfo&, float);
    virtual void ModBaseActorValue(const ActorValueInfo&, float);
    virtual void ModActorValue(ACTOR_VALUE_MODIFIER, const ActorValueInfo&, float);
    virtual float GetModifier(ACTOR_VALUE_MODIFIER, const ActorValueInfo&) const;
    virtual void RestoreActorValue(const ActorValueInfo&, float);
    virtual void SetActorValue(const ActorValueInfo&, float);
    virtual bool GetIsPlayerOwner() const;
};

// src: PDB 1.10.155 (the first eight bases; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner
{
public:
    uint8_t unknown060[0xb0];
};

// src: PDB 1.10.155 (base, the two members the code calls; the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    void HeavyBreath(DIALOGUE_SUBTYPE, bool);
    const ActorValueInfo& GetActionCostActorValue() const;

    uint8_t unknown110[0x380];
};

// src: PDB 1.10.155 (base, the bit fields at the end and the two accessors the code uses; the size, 0xE10)
class PlayerCharacter : public Actor
{
public:
    bool QSteadyingWeapon() const { return bSteadyingWeapon; }
    void SetSteadyingWeapon(bool abSteadyingWeapon) { bSteadyingWeapon = abSteadyingWeapon; }

    uint8_t unknown490[0x970];
    uint8_t unknown0e00[0x1];
    bool bUpdateAutoAimActor : 1;
    bool bAutoReload : 1;
    bool bUsingScopeWithOverlay : 1;
    bool bSteadyingWeapon : 1;
    bool bSpeechChallengeReward : 1;
    bool bBlendOutFirstPersonOffset : 1;
    bool bDialogueCameraConsiderResume : 1;
    bool bShouldFollowerSupressIdleChatter : 1;
    uint8_t unknown0e02[0xe];
};

// a .data global with no name in the shared map: the player (pPlayer, src: PDB 1.10.155)
extern NiPointer<PlayerCharacter> pPlayer_2;

// a .data float with no name in the shared map, read as the second argument of the scope drain calculation
extern float appTimer_fDelta;

// src: PC_PDB_2019 0x140661be0
class CombatFormulas
{
public:
    static float CalcScopeSteadyActionPointDrain(Actor& arActor, float afValue);
};

void ScopeMenu::AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime)
{
    GameMenuBase::AdvanceMovie(afTimeDelta, auiTime);
    if (pPlayer_2->QSteadyingWeapon())
    {
        pPlayer_2->ModActorValue(AVM_DAMAGE, pPlayer_2->GetActionCostActorValue(),
            CombatFormulas::CalcScopeSteadyActionPointDrain(*pPlayer_2, appTimer_fDelta));
        if (pPlayer_2->GetActorValue(pPlayer_2->GetActionCostActorValue()) <= 0.0f)
        {
            pPlayer_2->HeavyBreath(DST_MISC_BREATH_EXIT_BOW_ZOOM_SOUND, false);
            pPlayer_2->SetSteadyingWeapon(false);
        }
    }
}
}   // namespace ns_ScopeMenu_AdvanceMovie
