// Functions of game/interface/menus/LooksMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Actor.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <memory>
#include <new>
#include <string.h>
#include <intrin.h>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "NiPoint3.h"
#include "NiPoint2.h"
#include "Setting.h"
#include "shared/BSGFxShaderFXTarget.h"
#include "shared/InputEvent.h"
#include "shared/SWFToCodeFunctionHandler.h"
#include "shared/BSInputEventUser.h"
#include "TESObjectREFR.h"
#include "NiPointer.h"
#include "SEX.h"
#include "BSTEventSource.h"
#include "types/BSInputDeviceManager.h"
#include "types/BSInputEnableManager.h"
#include "types/ControlMap.h"
#include "types/HUDModeType.h"
#include "types/BSInputEnableLayer.h"
#include "types/BSIdleInputWatcher.h"
#include "types/IUIMessageData.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BGSColorForm.h"
#include "types/BGSMessage.h"
#include "types/UIMessage.h"
#include "enums/HUDColorTypes.h"
#include "enums/UserEvents.h"
#include "types/BGSChargenUtils.h"

// @f4 0x140b3c330  game/interface/menus/LooksMenu.cpp:328
#pragma push_macro("NEW_APPEARANCE_EDITOR")
namespace ns_LooksMenu_ctor {
class BGSChargenUtils;
class BSKeyboardDevice;
class BSScaleformManager;
class TESNPC;
enum HUDColorTypes { HUDColorTypes_0 = 0 };
struct ChargenCharacterUpdateEvent;

namespace Scaleform {
namespace GFx {
class Value {
public:
    class ObjectInterface {
    public:
        bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
        bool GetMember(void* pdata, const char* name, Value* pval, bool isdobj) const;
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, unsigned __int64 nargs, bool isdobj);
        void ObjectRelease(Value* val, void* pobj);
    };
    union ValueUnion {
        double NValue;
        unsigned int UIValue;
        bool BValue;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(0) {}
    Value(bool v) : pObjectInterface(0), Type(2) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(4) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(5) { mValue.NValue = v; }
    ~Value()
    {
        if (IsManaged()) {
            pObjectInterface->ObjectRelease(this, mValue.pData);
            pObjectInterface = 0;
        }
        Type = 0;
    }
    bool IsManaged() const { return (Type >> 6) & 1; }
    bool IsDisplayObject() const { return (Type & 0x8f) == 10; }
    void SetNumber(double v)
    {
        if (IsManaged()) {
            pObjectInterface->ObjectRelease(this, mValue.pData);
            pObjectInterface = 0;
        }
        Type = 5;
        mValue.NValue = v;
    }
    double GetNumber() const { return mValue.NValue; }
    bool SetMember(const char* name, const Value& val) { return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject()); }
    bool GetMember(const char* name, Value* pval) const { return pObjectInterface->GetMember(mValue.pData, name, pval, IsDisplayObject()); }
    bool Invoke(const char* name, Value* presult, const Value* pargs, unsigned __int64 nargs)
    {
        return pObjectInterface->Invoke(mValue.pData, presult, name, pargs, nargs, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;   // 0x0
    unsigned int Type;                   // 0x8
    ValueUnion mValue;                   // 0x10
    unsigned __int64 DataAux;            // 0x18
};
}
}

// GameMenuBase's BSTArray<BSGFxShaderFXTarget*>: the kit header holds the array's base types only, so the Add the game
// inlines is written here over them (the kit forward-declares BSTArray with two parameters, hence the other name).
template <class T> class MenuArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(const T& arItem)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        const uint32_t uiIndex = AddUninitialized(functor, capacity, sizeof(T));
        new (static_cast<T*>(data) + uiIndex) T(arItem);
    }
};

class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    Scaleform::GFx::Value menuObj;   // 0x20
    void* uiMovie;                   // 0x40
    char menuState[0x10];
    unsigned int menuFlags;          // 0x58
    char inputState[0x14];
};
class GameMenuBase : public IMenu {
public:
    MenuArray<BSGFxShaderFXTarget*> shaderFXObjects;       // 0x70
    std::unique_ptr<BSGFxShaderFXTarget> filterHolder;    // 0x88
    char menuData[0x50];

protected:
    GameMenuBase();
    void SetUpButtonBar(BSGFxShaderFXTarget& arParentObject, const char* apButtonBarPath, HUDColorTypes aeColorType);
    virtual ~GameMenuBase();
};
class LooksInputRepeatHandler : public BSInputEventUser {
public:
    LooksInputRepeatHandler();
    virtual bool ShouldHandleEvent(const InputEvent*);
    char repeatData[0x38];
};
// BSTSmartPointer and NiPointer in the PDB; the kit forward-declares both with its own parameter lists, so the two
// members this constructor touches are modelled under other names (same layout: one pointer).
template <class T> class BSTSmartPointerView {
public:
    BSTSmartPointerView() : pObject(0) {}
    T* operator->() const { return pObject; }
    T* pObject;
};
template <class T> class NiPointerView {
public:
    NiPointerView() : pObject(0) {}
    NiPointerView& operator=(T* apObject)
    {
        if (pObject != apObject) {
            T* pOld = pObject;
            if (apObject)
                apObject->IncRefCount();
            pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
    T* pObject;
};
// BSResource::RHandleType<...> in the PDB (one entry pointer)
struct TextureHandle {
    TextureHandle() : pEntry(0) {}
    void* pEntry;
};
extern const unsigned int BSTScatterTableKernel_deadbeef_BGSHeadPart;   // the scatter table's end-of-list sentinel
// BSTHashMap<BGSHeadPart::HeadPartType, unsigned int> in the PDB (0x30 bytes): only the fields its inlined constructor
// stores are named; the table is a sub-object with its own constructor because the listing stores the entries pointer
// before the sentinel in the first map.
struct HeadPartTable {
    HeadPartTable() : uiSize(0), uiFree(0), uiGood(0), pEOL(&BSTScatterTableKernel_deadbeef_BGSHeadPart), pEntries(0) {}
    unsigned int pad08;
    unsigned int uiSize;       // 0x0c
    unsigned int uiFree;       // 0x10
    unsigned int uiGood;       // 0x14
    const void* pEOL;          // 0x18
    unsigned __int64 pad20;
    void* pEntries;            // 0x28
};
struct HeadPartChangeMap {
    unsigned __int64 pad00;
    HeadPartTable table;
};

// The kit's TESObjectREFR and Actor carry no virtual list: the slots called here, as views of the vtables.
struct RefrVirtuals {
    void* slots000[0x74];
    void (*Slot74)(Actor*, int, bool);                 // +0x3a0
    void* slots3a8[0x35];
    void (*SlotAA)(TESObjectREFR*, void*);             // +0x550
};
// GetGraphVariableImpl(const BSFixedString&, float&) is private in the kit class: called through a view of its slot.
struct AnimGraphVirtuals {
    void* slots00[0x13];
    bool (*GetGraphVariableImplFloat)(const IAnimationGraphManagerHolder*, const BSFixedString&, float&);   // +0x98
};
struct KeyboardVirtuals {
    void* slots00[7];
    void (*Slot07)(BSKeyboardDevice*, float, float, bool);   // +0x38
};
class BSKeyboardDevice {
public:
    KeyboardVirtuals* pVirtuals;
};
class MotionBlurEffect;
struct MotionBlurVirtuals {
    void* slots00[8];
    bool (*IsActive)(MotionBlurEffect*);               // +0x40
};
class MotionBlurEffect {
public:
    MotionBlurVirtuals* pVirtuals;
    bool bEnabled;   // 0x8
};
struct ImageSpaceEffects {
    char pad[0x50];
    MotionBlurEffect* pMotionBlur;
};
struct ImageSpaceManagerData {
    char pad[0x18];
    ImageSpaceEffects* pEffects;
};
struct HeadPartIDs {
    char pad[0x1b0];
    unsigned int uiSecond;   // 0x1b0
    unsigned int uiFirst;    // 0x1b4
};
struct TESNPCView {
    char pad[0x1b8];
    HeadPartIDs* pIDs;   // 0x1b8
};
struct MenuCursorView {
    char pad[0x4c];
    float fValue;   // 0x4c
};
struct CameraNodeView {
    char pad[0xa0];
    NiPoint3 kWorldTranslate;   // 0xa0
};
struct CameraView {
    char pad[0x140];
    CameraNodeView* pNode;   // 0x140
};
// NiPoint2 in the PDB (two floats); the kit has no NiPoint2 header
struct Point2 {
    Point2(float afX, float afY) : x(afX), y(afY) {}
    float x, y;
};
class BGSChargenUtils {
public:
    Actor* GetActor() const { return pActor; }
    char eventSource[0x58];
    Actor* pActor;   // 0x58
};

extern void BSDFPrePassShader_InitChargenBoneTintTextures();
extern void CompanionListener_EndCompanionCommandState();
extern void ControlMap_PushInputContext(ControlMap* self, int aeNewActiveContext);
extern bool BSScaleformManager_LoadMovie(BSScaleformManager* self, IMenu& arMenu, void* aspMovie, const char* apMenuName, const char* apMenuObjPath, int aeScaleMode, float afBackgroundAlpha);
extern void BSGFxObject_make_unique_ptr_Value_46(void* arPointer, void* arParam1, const void* arParam2);
extern const HUDModeType& HUDMode_QLooksMenu();
extern void SendHUDMessage_PushHudMode(const HUDModeType& arHUDMode);
// constructors the kit classes do not declare, called on the allocated block
extern BGSChargenUtils* BGSChargenUtils_ctor(void* apMem, Actor* apActor, bool abValue);
extern TESObjectREFR* TESObjectREFR_ctor(void* apMem);
extern void BGSChargenUtils_Initialize(BGSChargenUtils* self, TESObjectREFR* apVendor, int aMode);
extern void BGSChargenUtils_PreLoadAllPresetTextures(BGSChargenUtils* self);
extern int Actor_GetSex(const Actor* self);
extern int BSTextureDB_Request_char(const char* apNameText, void* aResult, bool abAllowSearch, bool abIsCubeMap, unsigned int auiLoadLevel, unsigned int auiPriority, bool abReplicateCubeMap, bool abIsSRGB, bool aAllowDegrade);
extern void BSGFxObject_make_unique_ptr_BSGFxShaderFXTarget_Scaleform_GFx_Value(void* arPointer, void* arParam1);
extern void BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(BSGFxShaderFXTarget* self, int aeColorType, float aBrightness);
extern bool BSInputEnableManager_AllocateNewLayer(BSInputEnableManager* self, void* arpNewLayer, const char* asDebugName);
extern void BSInputEnableManager_EnableOtherEvent(BSInputEnableManager* self, unsigned int auiLayer, unsigned int auiOtherEventFlags, bool abEnable, int aeSenderID);
extern void BSInputEnableManager_EnableUserEvent(BSInputEnableManager* self, unsigned int auiLayer, unsigned int auiUserEventFlags, bool abEnable, int aeSenderID);
extern BSKeyboardDevice* BSInputDeviceManager_QGamepad(BSInputDeviceManager* self);
extern void BSTEventSource_ChargenCharacterUpdateEvent_RegisterSink(void* self, void* pSink);
extern void TESForm_SetTemporary(TESForm* self);
extern bool IAnimationGraphManagerHolder_SetGraphVariable_float(IAnimationGraphManagerHolder* self, const BSFixedString& arVariable, float afValue);
extern void AIProcess_SetProcedureHeadTrackTarget(AIProcess* self, Actor* apForActor, TESObjectREFR* apRef);
extern void TESObjectREFR_SetLocationOnReference(TESObjectREFR* self, const NiPoint3& arPoint);
// Actor::GetNPC and TESActorBase::GetSex: TESNPC is reached through a view of the one field read here
extern TESNPCView* Actor_GetNPC(const Actor* self);
extern int TESActorBase_GetSex(const TESNPCView* self);

extern unsigned int LooksMenuUtils_eType;
extern unsigned int LooksMenu_uiSelectedCharacter;
extern unsigned int LooksMenu_uiPickedRegionMask;
extern bool LooksMenuUtils_HairHighlit;
extern Point2 LooksMenu_CursorLocation;
extern float LooksMenuUtils_CursorRadius;
extern ControlMap* BSTSingletonSDMBase_pinstanceS_ControlMap;
extern BSScaleformManager* BSTSingletonSDMBase_pinstanceS_BSScaleformManager;
extern TESObjectREFR* LooksMenuUtils_pTarget1[2];
extern TESObjectREFR* LooksMenuUtils_pVendor;
extern BGSChargenUtils* LooksMenuUtils_pChargenUtils[2];
extern unsigned int LooksMenuUtils_EditMode;
extern unsigned int LooksMenuUtils_HeadTrackYaw;
extern unsigned int LooksMenuUtils_HeadTrackPitch;
extern const char* sFaceRegionMaskMale_uValue_str;
extern const char* sFaceRegionMaskFemale_uValue_str;
extern BSInputEnableManager* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern BSInputDeviceManager* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
extern float fLooksMenuDirectionRepeatRateShort_uValue_str;
extern float fLooksMenuDirectionRepeatRateLong_uValue_str;
extern unsigned int BSGraphics_gState_uiBackBufferWidth;
extern unsigned int BSGraphics_gState_uiBackBufferHeight;
extern void* pXMarker;
extern const BSFixedString strLookAtGainC;
extern float fLooksMenuLookAtHeadOnGain_uValue_str;
extern CameraView* Main_spWorldRoot;
extern MenuCursorView* BSTSingletonSDMBase_pinstanceS_MenuCursor;
extern float fGamepadCursorSpeedLooksMenu_G_uValue_str;
extern ImageSpaceManagerData* ImageSpaceManager_pInstance;
extern bool TextureManagerDoDetachedDegrades;

inline Actor* AsActorUnchecked(TESObjectREFR* apRef) { return apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : 0; }
// the constructor argument is read after the allocation in the listing, as a new-expression does
#define NEW_APPEARANCE_EDITOR(apMem, apRef) ((apMem = MemoryManager::Instance().Allocate(0x548, 0, false)) != 0 ? BGSChargenUtils_ctor(apMem, AsActorUnchecked(apRef), true) : 0)
inline TESObjectREFR* NewReference()
{
    void* pMem = MemoryManager::Instance().Allocate(0x110, 0x10, true);
    return pMem ? TESObjectREFR_ctor(pMem) : 0;
}
// The game calls IAnimationGraphManagerHolder::SetGraphVariable as a member on the actor (base adjustment, no null test in
// the listing); the kit class does not declare that member, so the base subobject at 0x48 is addressed directly.
inline IAnimationGraphManagerHolder* AnimGraphHolder(Actor* apActor)
{
    return reinterpret_cast<IAnimationGraphManagerHolder*>(reinterpret_cast<char*>(apActor) + 0x48);
}
inline const RefrVirtuals* Virtuals(const TESObjectREFR* apRef) { return *reinterpret_cast<const RefrVirtuals* const*>(apRef); }

class LooksMenu : public GameMenuBase, public BSTEventSink<ChargenCharacterUpdateEvent> {
public:
    // the PDB gives only the size (two of 8 bytes); the listing stores -1 and 0 as two 32-bit values in each
    struct QueuedPresetIntensityChangeData {
        QueuedPresetIntensityChangeData() : uiID(0xffffffff), uiValue(0) {}
        unsigned int uiID;
        unsigned int uiValue;
    };
    // the PDB gives only the size (8 bytes); the listing stores one 64-bit 8
    struct QueuedSaveData {
        QueuedSaveData() : uiState(8) {}
        unsigned __int64 uiState;
    };

    LooksMenu(const UIMessage&);
    virtual ~LooksMenu();

protected:
    void InitializeControls();
    void UpdateLookTarget();

public:

    BSTSmartPointerView<BSInputEnableLayer> spInputLayer;        // 0xe8
    LooksInputRepeatHandler InputRepeatHandler;                  // 0xf0
    std::unique_ptr<BSGFxShaderFXTarget> pBracketExtents;        // 0x138
    TextureHandle hFacePickMask[2];                              // 0x140
    unsigned int uiCurrentRegionID;                              // 0x150
    unsigned int uiLastRegionID;                                 // 0x154
    QueuedPresetIntensityChangeData QueuedPresetIntensityChange[2];   // 0x158
    HeadPartChangeMap QueuedHeadPartChange[2];
    unsigned int QueuedEyeColorChange[2];                        // 0x1c8
    unsigned int QueuedHairColorChange[2];                       // 0x1d0
    unsigned int QueuedSkinColorChange[2];                       // 0x1d8
    QueuedSaveData QueuedSave;                                   // 0x1e0
    NiPointerView<TESObjectREFR> spLookTarget;                   // 0x1e8
    NiPointerView<TESObjectREFR> spMirrorTarget;                 // 0x1f0
    unsigned __int64 LastFaceUpdateTime;                         // 0x1f8
    float fLookAtOnGain;                                         // 0x200
    bool DirtyA[2];                                              // 0x204
    bool ChangesCanceled;                                        // 0x206
    bool QueueHeadtracking;
    bool MotionBlurActive;                                       // 0x208
    bool LeftMouseDrag;
    bool RightMouseDrag;                                         // 0x20a
    float OldMousePosition[2];
};

// src: PC_PDB_2019 0x140b3c330
LooksMenu::LooksMenu(const UIMessage&)
    : uiCurrentRegionID(0xffffffff), uiLastRegionID(0xffffffff), LastFaceUpdateTime(0), fLookAtOnGain(0.0f), ChangesCanceled(false),
      QueueHeadtracking(false), MotionBlurActive(false), LeftMouseDrag(false), RightMouseDrag(false)
{
    BSDFPrePassShader_InitChargenBoneTintTextures();
    CompanionListener_EndCompanionCommandState();
    LooksMenuUtils_eType = 0;
    memset(QueuedEyeColorChange, 0xff, sizeof(QueuedEyeColorChange));
    memset(QueuedHairColorChange, 0xff, sizeof(QueuedHairColorChange));
    memset(QueuedSkinColorChange, 0xff, sizeof(QueuedSkinColorChange));
    LooksMenu_CursorLocation = Point2(550.0f, 360.0f);
    LooksMenu_uiSelectedCharacter = 0;
    LooksMenu_uiPickedRegionMask = 0xffffffff;
    LooksMenuUtils_HairHighlit = false;
    menuFlags |= 0x8018400;
    ControlMap_PushInputContext(BSTSingletonSDMBase_pinstanceS_ControlMap, UserEvents::ICI_BASIC_MENU_NAV);
    ControlMap_PushInputContext(BSTSingletonSDMBase_pinstanceS_ControlMap, UserEvents::ICI_THUMB_NAV);
    ControlMap_PushInputContext(BSTSingletonSDMBase_pinstanceS_ControlMap, UserEvents::ICI_VIRT_CONTROLLER);
    ControlMap_PushInputContext(BSTSingletonSDMBase_pinstanceS_ControlMap, UserEvents::ICI_LOOKSMENU);
    BSScaleformManager_LoadMovie(BSTSingletonSDMBase_pinstanceS_BSScaleformManager, *this, &uiMovie, "LooksMenu", "root1.LooksMenu_mc", 2, 0.0f);
    BSGFxObject_make_unique_ptr_Value_46(&pBracketExtents, &menuObj, "FeaturePanel_mc.Brackets_mc.BracketExtents_mc");
    shaderFXObjects.Add(pBracketExtents.get());
    SendHUDMessage_PushHudMode(HUDMode_QLooksMenu());

    if (!LooksMenuUtils_pChargenUtils[0]) {
        void* pMem;
        LooksMenuUtils_pChargenUtils[0] = NEW_APPEARANCE_EDITOR(pMem, LooksMenuUtils_pTarget1[0]);
        BGSChargenUtils_Initialize(LooksMenuUtils_pChargenUtils[0], LooksMenuUtils_pVendor, LooksMenuUtils_EditMode);
        if (LooksMenuUtils_EditMode <= 1)
            BGSChargenUtils_PreLoadAllPresetTextures(LooksMenuUtils_pChargenUtils[0]);
    }
    if (LooksMenuUtils_pTarget1[1] && !LooksMenuUtils_pChargenUtils[1]) {
        void* pMem;
        LooksMenuUtils_pChargenUtils[1] = NEW_APPEARANCE_EDITOR(pMem, LooksMenuUtils_pTarget1[1]);
        BGSChargenUtils_Initialize(LooksMenuUtils_pChargenUtils[1], LooksMenuUtils_pVendor, LooksMenuUtils_EditMode);
    } else {
        LooksMenuUtils_pChargenUtils[1] = 0;
    }

    menuObj.SetMember("visible", Scaleform::GFx::Value(false));
    const int eSex = Actor_GetSex(LooksMenuUtils_pChargenUtils[0]->GetActor());
    if (eSex == 0) {
        if (sFaceRegionMaskMale_uValue_str)
            BSTextureDB_Request_char(sFaceRegionMaskMale_uValue_str, &hFacePickMask[0], true, false, 0xff, 0, false, false, true);
    }
    if (eSex != 0 || LooksMenuUtils_pChargenUtils[1]) {
        if (sFaceRegionMaskFemale_uValue_str)
            BSTextureDB_Request_char(sFaceRegionMaskFemale_uValue_str, &hFacePickMask[1], true, false, 0xff, 0, false, false, true);
    }
    InitializeControls();
    BSGFxObject_make_unique_ptr_BSGFxShaderFXTarget_Scaleform_GFx_Value(&filterHolder, &menuObj);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(filterHolder.get(), GAMEPLAY_HUD_COLOR, 1.0f);
    shaderFXObjects.Add(filterHolder.get());
    SetUpButtonBar(*filterHolder, "ButtonHintBar_mc", HUDColorTypes_0);
    BSInputEnableManager_AllocateNewLayer(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, &spInputLayer, "Looks Menu Input Layer");
    BSInputEnableManager_EnableOtherEvent(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, spInputLayer->uiLayerID, 0x20, false, 2);
    BSInputEnableManager_EnableUserEvent(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, spInputLayer->uiLayerID, 0x20, false, 2);
    BSKeyboardDevice* pKeyboard = BSInputDeviceManager_QGamepad(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager);
    pKeyboard->pVirtuals->Slot07(pKeyboard, fLooksMenuDirectionRepeatRateShort_uValue_str, fLooksMenuDirectionRepeatRateLong_uValue_str, true);
    BSTEventSource_ChargenCharacterUpdateEvent_RegisterSink(LooksMenuUtils_pChargenUtils[0], static_cast<BSTEventSink<ChargenCharacterUpdateEvent>*>(this));
    if (LooksMenuUtils_pChargenUtils[1])
        BSTEventSource_ChargenCharacterUpdateEvent_RegisterSink(LooksMenuUtils_pChargenUtils[1], static_cast<BSTEventSink<ChargenCharacterUpdateEvent>*>(this));

    Scaleform::GFx::Value radius;
    menuObj.GetMember("cursorRadius", &radius);
    LooksMenuUtils_CursorRadius = static_cast<float>(radius.GetNumber());
    Scaleform::GFx::Value args[2];
    args[0].SetNumber(LooksMenu_CursorLocation.x / static_cast<float>(BSGraphics_gState_uiBackBufferWidth));
    args[1].SetNumber(LooksMenu_CursorLocation.y / static_cast<float>(BSGraphics_gState_uiBackBufferHeight));
    menuObj.Invoke("SetCursorPosition", 0, args, 2);

    spLookTarget = NewReference();
    TESForm_SetTemporary(spLookTarget);
    Virtuals(spLookTarget)->SlotAA(spLookTarget, pXMarker);
    spMirrorTarget = NewReference();
    TESForm_SetTemporary(spMirrorTarget);
    Virtuals(spMirrorTarget)->SlotAA(spMirrorTarget, pXMarker);

    if (LooksMenuUtils_pChargenUtils[0] && LooksMenuUtils_pChargenUtils[0]->GetActor()->pCurrentProcess) {
        IAnimationGraphManagerHolder* pHolder = AnimGraphHolder(LooksMenuUtils_pChargenUtils[0]->GetActor());
        (*reinterpret_cast<const AnimGraphVirtuals* const*>(pHolder))->GetGraphVariableImplFloat(pHolder, strLookAtGainC, fLookAtOnGain);
        IAnimationGraphManagerHolder_SetGraphVariable_float(AnimGraphHolder(LooksMenuUtils_pChargenUtils[0]->GetActor()), strLookAtGainC, fLooksMenuLookAtHeadOnGain_uValue_str);
        Actor* pActor = LooksMenuUtils_pChargenUtils[0]->GetActor();
        AIProcess_SetProcedureHeadTrackTarget(pActor->pCurrentProcess, pActor, spLookTarget);
        LooksMenuUtils_pChargenUtils[0]->GetActor()->bHeadTracking = true;
        LooksMenuUtils_HeadTrackYaw = 0;
        LooksMenuUtils_HeadTrackPitch = 0;
        UpdateLookTarget();
    }
    if (LooksMenuUtils_pChargenUtils[1]) {
        Actor* pActor = LooksMenuUtils_pChargenUtils[1]->GetActor();
        AIProcess* pProcess = pActor->pCurrentProcess;
        if (pProcess) {
            AIProcess_SetProcedureHeadTrackTarget(pProcess, pActor, spMirrorTarget);
            TESObjectREFR_SetLocationOnReference(spMirrorTarget, Main_spWorldRoot->pNode->kWorldTranslate);
        }
    }
    const HeadPartIDs* pIDs = Actor_GetNPC(LooksMenuUtils_pChargenUtils[0]->GetActor())->pIDs;
    const unsigned int uiFirst = pIDs->uiFirst;
    const unsigned int uiSecond = pIDs->uiSecond;
    Virtuals(LooksMenuUtils_pChargenUtils[0]->GetActor())->Slot74(LooksMenuUtils_pChargenUtils[0]->GetActor(), 0x10, true);
    Virtuals(LooksMenuUtils_pChargenUtils[0]->GetActor())->Slot74(LooksMenuUtils_pChargenUtils[0]->GetActor(), 0x11, true);
    Virtuals(LooksMenuUtils_pChargenUtils[0]->GetActor())->Slot74(LooksMenuUtils_pChargenUtils[0]->GetActor(), 0x12, true);
    Virtuals(LooksMenuUtils_pChargenUtils[0]->GetActor())->Slot74(LooksMenuUtils_pChargenUtils[0]->GetActor(), 0x13, true);
    Virtuals(LooksMenuUtils_pChargenUtils[0]->GetActor())->Slot74(LooksMenuUtils_pChargenUtils[0]->GetActor(), 0x14, true);
    Virtuals(LooksMenuUtils_pChargenUtils[0]->GetActor())->Slot74(LooksMenuUtils_pChargenUtils[0]->GetActor(), 0x16, true);
    Virtuals(LooksMenuUtils_pChargenUtils[0]->GetActor())->Slot74(LooksMenuUtils_pChargenUtils[0]->GetActor(), uiFirst, true);
    Virtuals(LooksMenuUtils_pChargenUtils[0]->GetActor())->Slot74(LooksMenuUtils_pChargenUtils[0]->GetActor(), uiSecond, true);
    BSTSingletonSDMBase_pinstanceS_MenuCursor->fValue = fGamepadCursorSpeedLooksMenu_G_uValue_str;
    DirtyA[0] = false;
    DirtyA[1] = false;
    menuObj.SetMember("isFemale", Scaleform::GFx::Value(static_cast<unsigned int>(TESActorBase_GetSex(Actor_GetNPC(LooksMenuUtils_pChargenUtils[0]->GetActor())) == 1)));
    menuObj.SetMember("editMode", Scaleform::GFx::Value(LooksMenuUtils_EditMode));

    MotionBlurEffect* pMotionBlur = ImageSpaceManager_pInstance->pEffects->pMotionBlur;
    MotionBlurActive = pMotionBlur && pMotionBlur->pVirtuals->IsActive(pMotionBlur);
    if (MotionBlurActive)
        pMotionBlur->bEnabled = false;
    TextureManagerDoDetachedDegrades = false;
}
}   // namespace ns_LooksMenu_ctor
#pragma pop_macro("NEW_APPEARANCE_EDITOR")

// @f4 0x140b3ced0  game/interface/menus/LooksMenu.cpp:496
namespace ns_LooksMenu_dtor {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *, int *);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);
static inline void MemoryFree(void *apMem) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apMem, false);
}

class SWFToCodeFunctionHandler {
    unsigned refs;

public:
    virtual ~SWFToCodeFunctionHandler();
};
class InputEvent;
class BSInputEventUser {
    bool enabled;

public:
    virtual bool ShouldHandleEvent(const InputEvent *);
    virtual ~BSInputEventUser() {}
};
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    char state[0x20];
    void *uiMovie;
    char menuState[0x10];
    unsigned menuFlags;
    char inputState[8];
    unsigned char depthPriority;
    unsigned menuContext;
};
class GameMenuBase : public IMenu {
public:
    char shaderFXObjects[0x18];
    BSGFxShaderFXTarget *menuObj;
    char menuData[0x50];

protected:
    GameMenuBase();
    virtual ~GameMenuBase();
};
template <class Event> class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual unsigned ProcessEvent(const Event &, void *) = 0;
};
struct ChargenCharacterUpdateEvent;

template <int N, int M> class BSUntypedPointerHandle {};
template <class T, class H> class BSPointerHandle {
public:
    unsigned uiHandle;
    BSPointerHandle() : uiHandle(0) {}
    BSPointerHandle(const BSPointerHandle &arOther) : uiHandle(arOther.uiHandle) {}
};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long uiRefCount;
    void DecRefCount() {
        if (((_InterlockedExchangeAdd(&uiRefCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};
template <class T> class NiPointer {
public:
    T *pObject;
    NiPointer() : pObject(0) {}
    explicit NiPointer(T *apRetained) : pObject(apRetained) {}
    ~NiPointer() {
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer &operator=(T *apObject) {
        if (pObject != apObject) {
            T *pold = pObject;
            pObject = apObject;
            if (pObject)
                pObject->IncRefCount();
            if (pold)
                pold->DecRefCount();
        }
        return *this;
    }
    operator T *() const { return pObject; }
    T *operator->() const { return pObject; }
};

class TESBoundObject;
class TESObjectREFR {
public:
    char formData[0x1a];
    unsigned char cFormType;
    BSHandleRefObject handleRef;
    void IncRefCount() { _InterlockedIncrement(&handleRef.uiRefCount); }
    void DecRefCount() { handleRef.DecRefCount(); }
    ObjectRefHandle GetHandle();
};
extern void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_Destroy_TESDataHandler(const ObjectRefHandle &aHandle);
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle &aHandle, TESObjectREFR *&spSmartPointerOut);
inline NiPointer<TESObjectREFR> GetSmartPointer(const ObjectRefHandle &aHandle) {
    TESObjectREFR *presult = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(aHandle, presult);
    return NiPointer<TESObjectREFR>(presult);
}

class IAnimationGraphManagerHolder;
extern bool IAnimationGraphManagerHolder_SetGraphVariable_float(IAnimationGraphManagerHolder *self, const BSFixedString &arVariable, float afValue);
class AIProcess {
public:
    ObjectRefHandle GetOccupiedFurniture() const;
};
class Actor;
extern void AIProcess_ClearProcedureHeadTrackTarget(AIProcess *self, Actor *apForActor, bool abHoldDefault);
class bhkWorld;
class TESObjectCELL;
extern bhkWorld *TESObjectCELL_GetbhkWorld(const TESObjectCELL *self);
class NiAVObject;
struct ActorVirtuals {
    void *slots0[140];
    NiAVObject *(*Get3D)(const Actor *);
    void *slots1[108];
    void (*Unk249)(Actor *);
};
class Actor {
public:
    ActorVirtuals *pVirtuals;
    char formData[0x12];
    unsigned char cFormType;
    char refData0[0x2d];
    char animGraphHolder[0x70];
    TESObjectCELL *pParentCell;
    char refData1[0x74];
    unsigned uiPlayerFlags;
    char refData2[0x1c8];
    AIProcess *pCurrentProcess;
    AIProcess *GetCurrentProcess() const { return pCurrentProcess; }
    IAnimationGraphManagerHolder *QAnimGraphHolder() {
        return reinterpret_cast<IAnimationGraphManagerHolder *>(animGraphHolder);
    }
    NiAVObject *Get3D() const { return pVirtuals->Get3D(this); }
    void Unk249() { pVirtuals->Unk249(this); }
};
class PlayerCharacter : public Actor {
public:
    char playerData[0xafa];
    unsigned char cPlayerFlags;
};
class TESNPC;
struct TESNPCVirtuals {
    void *slots0[13];
    void (*AddChange)(TESNPC *, unsigned);
};
class TESNPC {
public:
    TESNPCVirtuals *pVirtuals;
    void AddChange(unsigned auiFlags) { pVirtuals->AddChange(this, auiFlags); }
};
extern void Actor_ReEquipAll(Actor *self);
extern TESNPC *Actor_GetNPC(const Actor *self);
extern void TESNPC_ApplyChangesToTemplatedNPCs(const TESNPC *self);
extern int Actor_GetSex(const Actor *self);
extern bool PlayerCharacter_ActivatePickRef(PlayerCharacter *self);
extern bool TESObjectREFR_ActivateRef(Actor *self, TESObjectREFR *apActionRef, TESBoundObject *apObjecttoGet, int aiCount,
                          bool abDefaultProcessingOnly, bool abFromScript, bool abLooping);

class CFilter {
public:
    unsigned uiFilter;
    CFilter() {}
};
class bhkCharacterController;
struct bhkCharacterControllerVirtuals {
    void *slots0[48];
    void (*SetCollisionFilterInfo)(bhkCharacterController *, CFilter);
};
class bhkNPCollisionObject {
public:
    CFilter GetCollisionFilterInfo() const;
};
class bhkCharacterController : public bhkNPCollisionObject {
public:
    bhkCharacterControllerVirtuals *pVirtuals;
    void SetCollisionFilterInfo(CFilter aFilter) { pVirtuals->SetCollisionFilterInfo(this, aFilter); }
};
extern bhkCharacterController *Actor_GetCharController(const Actor *self);
struct CollisionFilterState {
    bool bDone;
};
extern unsigned BSVisit_TraverseScenegraphNPCollision_lambda_f0b5b0e1(NiAVObject *apObject, const CollisionFilterState &arState);

class hknpBSWorld;
extern void hknpBSWorld_markForWrite(const hknpBSWorld *self);
extern void hknpBSWorld_unmarkForRead(const hknpBSWorld *self);
extern void hknpBSWorld_unmarkForWrite(const hknpBSWorld *self);
class bhkWorld {
public:
    char worldData[0x60];
    hknpBSWorld *pWorld;
};
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
struct bhkWorldLock {
    enum Mode { Read, Write, None };
    hknpBSWorld *pWorld;
    Mode eMode;
    bhkWorldLock(bhkWorld *apWorld) : eMode(Write) {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            pWorld = apWorld ? apWorld->pWorld : 0;
            if (pWorld)
                hknpBSWorld_markForWrite(pWorld);
        } else {
            eMode = None;
            pWorld = 0;
        }
    }
    ~bhkWorldLock() {
        if (pWorld) {
            if (eMode == Read)
                hknpBSWorld_unmarkForRead(pWorld);
            else
                hknpBSWorld_unmarkForWrite(pWorld);
        }
    }
};

class BGSChargenUtils;
extern void BGSChargenUtils_dtor(BGSChargenUtils *self);
extern void BSTEventSource_ChargenCharacterUpdateEvent_UnregisterSink(BGSChargenUtils *self, BSTEventSink<ChargenCharacterUpdateEvent> *pSink);
extern void BGSChargenUtils_CopyToActor(BGSChargenUtils *self, Actor &arCopyTo);
extern void BGSChargenUtils_ChangeSex(BGSChargenUtils *self, int aeSex);
extern void BGSChargenUtils_RevertCharacter(BGSChargenUtils *self);
extern void BGSChargenUtils_DoUpdate(BGSChargenUtils *self);
extern void BGSChargenUtils_CopyToNPC(BGSChargenUtils *self, TESNPC &arCopyTo);
extern void BGSChargenUtils_UnloadAllPresetTextures(BGSChargenUtils *self);
class BGSChargenUtils {
public:
    char eventSource[0x58];
    Actor *pActor;
    Actor *GetActor() const { return pActor; }
    ~BGSChargenUtils() { BGSChargenUtils_dtor(this); }
    void operator delete(void *apMem) { MemoryFree(apMem); }
};

class BSInputEnableLayer {
public:
    unsigned DecRef();
    void operator delete(void *apMem) { MemoryFree(apMem); }
};
template <class T> class BSTSmartPointer {
public:
    T *pObject;
    ~BSTSmartPointer() {
        T *pold = pObject;
        if (pold && pold->DecRef() == 0)
            delete pold;
    }
    void Reset() {
        T *pold = pObject;
        if (pold) {
            pObject = 0;
            if (pold->DecRef() == 0)
                delete pold;
        }
    }
};

struct BSSafeSleep {
    unsigned uiCount;
    BSSafeSleep() : uiCount(0) {}
    void Wait() {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else
            Sleep(1);
    }
};
struct BSSimpleSpinLock {
    volatile long iLock;
    void Lock() {
        BSSafeSleep sleeper;
        while (_InterlockedCompareExchange(&iLock, 1, 0))
            sleeper.Wait();
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&iLock, 0);
    }
};
struct BSSimpleAutoLock {
    BSSimpleSpinLock *pLock;
    BSSimpleAutoLock(BSSimpleSpinLock &arLock) : pLock(&arLock) { pLock->Lock(); }
    ~BSSimpleAutoLock() {
        if (pLock)
            pLock->Unlock();
    }
};
namespace BSResource {
struct EntryBase {
    char entryData[0x18];
    EntryBase *pNext;
};
struct EntryBucketQueue {
    BSSimpleSpinLock Lock;
    EntryBase *pHead;
    EntryBase **ppTail;
    void Push(EntryBase *apEntry) {
        BSSimpleAutoLock lock(Lock);
        *ppTail = apEntry;
        ppTail = &apEntry->pNext;
    }
};
struct TextureEntryDB;
struct ReleaseFunctor {
    TextureEntryDB *pDB;
};
struct EntryQueue {
    EntryBucketQueue Buckets[64];
    volatile unsigned uiStep;
    void Push(EntryBase *apEntry, unsigned auiStep) { Buckets[auiStep % 64].Push(apEntry); }
    void Release(EntryBase *apEntry) { Push(apEntry, uiStep + 63); }
};
extern void BSResource_EntryBucketQueue_Process_lambda_f0b46634(EntryQueue *self, ReleaseFunctor *apFunctor);
struct TextureEntryDB {
    char dbData[0x22600];
    EntryQueue ReleaseQueue;
    void FlushReleaseQueue() {
        ReleaseFunctor functor;
        functor.pDB = this;
        for (unsigned i = 0; i < 64; ++i)
            BSResource_EntryBucketQueue_Process_lambda_f0b46634(&ReleaseQueue, &functor);
    }
};
struct TextureDBSingleton {
    char singletonData[0x100];
    TextureEntryDB DB;
};
} // namespace BSResource
extern BSResource::TextureDBSingleton *BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(BSResource::EntryBase *apEntry);
struct TextureHandle {
    BSResource::EntryBase *pEntry;
    __forceinline ~TextureHandle() {
        if (pEntry) {
            BSResource::EntryBase *preleased = pEntry;
            BSResource::TextureDBSingleton *pdb = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(preleased))
                pdb->DB.ReleaseQueue.Release(preleased);
        }
    }
};

extern void BSTScatterTableBase_dtor_HeadPartType(void *self);
struct HeadPartChangeMap {
    unsigned __int64 pad;
    char table[0x28];
    __forceinline ~HeadPartChangeMap() { BSTScatterTableBase_dtor_HeadPartType(table); }
};

class LooksInputRepeatHandler : public BSInputEventUser {
public:
    virtual bool ShouldHandleEvent(const InputEvent *);
    char repeatData[0x38];
};

class MenuCursor;
extern void MenuCursor_RestoreDefaultGamepadCursorSpeed(MenuCursor *self);
class HUDModeType;
extern const HUDModeType &HUDMode_QLooksMenu();
extern void SendHUDMessage_PopHudMode(const HUDModeType &arHUDMode);
class BSKeyboardDevice;
struct BSKeyboardDeviceVirtuals {
    void *slots0[8];
    void (*Unk08)(BSKeyboardDevice *, bool);
};
class BSKeyboardDevice {
public:
    BSKeyboardDeviceVirtuals *pVirtuals;
    void Unk08(bool abValue) { pVirtuals->Unk08(this, abValue); }
};
extern BSKeyboardDevice *BSInputDeviceManager_QGamepad(BSInputDeviceManager *self);
extern void BSIdleInputWatcher_ResetInputTime(BSIdleInputWatcher *self);
class ControlMap;
extern bool ControlMap_PopInputContext(ControlMap *self, int aeContext);
extern void BSDFPrePassShader_FreeChargenBoneTintTextures();
struct MotionBlurState {
    char pad[8];
    bool bDisabled;
};
struct ImageSpaceEffects {
    char pad[0x50];
    MotionBlurState *pMotionBlur;
};
struct ImageSpaceManagerData {
    char pad[0x18];
    ImageSpaceEffects *pEffects;
};
struct ChargenArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

extern MenuCursor *BSTSingletonSDMBase_pinstanceS_MenuCursor;
extern void *BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern PlayerCharacter *pPlayer_2;
extern TESNPC *PlayerSpouseMale_pForm;
extern TESNPC *PlayerSpouseFemale_pForm;
extern Actor *TESObjectREFR_pPlayerRefr;
extern BSInputDeviceManager *BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
extern BSIdleInputWatcher *BSTSingletonSDMBase_pinstanceS_BSIdleInputWatcher;
extern ControlMap *BSTSingletonSDMBase_pinstanceS_ControlMap;
extern ImageSpaceManagerData *ImageSpaceManager_pInstance;
extern bool TextureManagerDoDetachedDegrades;
extern TESObjectREFR *LooksMenuUtils_pTarget1;
extern void *LooksMenuUtils_pTarget2;
extern Actor *LooksMenuUtils_pSwapTarget;
extern BGSChargenUtils *LooksMenuUtils_pChargenUtils[2];
extern unsigned LooksMenuUtils_EditMode;
extern unsigned LooksMenu_uiSelectedCharacter;
extern unsigned LooksMenuUtils_eType;
extern unsigned LooksMenuUtils_eLastType;
extern ChargenArray LooksMenuUtils_FaceRegionPickMask[2];
extern BSFixedString strLookAtGainC;

class LooksMenu : public GameMenuBase, public BSTEventSink<ChargenCharacterUpdateEvent> {
public:
    BSTSmartPointer<BSInputEnableLayer> spInputLayer;
    LooksInputRepeatHandler InputRepeatHandler;
    std::unique_ptr<BSGFxShaderFXTarget> pBracketExtents;
    TextureHandle hFacePickMask[2];
    unsigned uiCurrentRegionID;
    unsigned uiLastRegionID;
    char QueuedPresetIntensityChange[16];
    HeadPartChangeMap QueuedHeadPartChange[2];
    unsigned QueuedEyeColorChange[2];
    unsigned QueuedHairColorChange[2];
    unsigned QueuedSkinColorChange[2];
    void *QueuedSave;
    NiPointer<TESObjectREFR> spLookTarget;
    NiPointer<TESObjectREFR> spMirrorTarget;
    unsigned __int64 LastFaceUpdateTime;
    float fLookAtOnGain;
    bool DirtyA[2];
    bool ChangesCanceled;
    bool QueueHeadtracking;
    bool MotionBlurActive;
    bool LeftMouseDrag;
    bool RightMouseDrag;
    float OldMousePosition[2];

    virtual ~LooksMenu();
    virtual unsigned ProcessEvent(const ChargenCharacterUpdateEvent &, void *);
};

// src: PC_PDB_2019 0x140b3ced0
LooksMenu::~LooksMenu() {
    if (BSTSingletonSDMBase_pinstanceS_MenuCursor)
        MenuCursor_RestoreDefaultGamepadCursorSpeed(BSTSingletonSDMBase_pinstanceS_MenuCursor);
    if (LooksMenuUtils_pChargenUtils[0])
        Actor_ReEquipAll(LooksMenuUtils_pChargenUtils[0]->pActor);
    if (BSTSingletonSDMBase_pinstanceS_MenuTopicManager) {
        if (LooksMenuUtils_pChargenUtils[0]) {
            Actor *pactor = LooksMenuUtils_pChargenUtils[0]->pActor;
            if (pactor->pCurrentProcess)
                AIProcess_ClearProcedureHeadTrackTarget(pactor->pCurrentProcess, pactor, false);
        }
        if (LooksMenuUtils_pChargenUtils[1]) {
            Actor *pactor = LooksMenuUtils_pChargenUtils[1]->pActor;
            if (pactor->pCurrentProcess)
                AIProcess_ClearProcedureHeadTrackTarget(pactor->pCurrentProcess, pactor, false);
        }
    }
    if (LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter])
        IAnimationGraphManagerHolder_SetGraphVariable_float(LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->pActor->QAnimGraphHolder(), strLookAtGainC, fLookAtOnGain);
    if (spLookTarget) {
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_Destroy_TESDataHandler(spLookTarget->GetHandle());
        spLookTarget = 0;
    }
    if (spMirrorTarget) {
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_Destroy_TESDataHandler(spMirrorTarget->GetHandle());
        spMirrorTarget = 0;
    }
    SendHUDMessage_PopHudMode(HUDMode_QLooksMenu());
    if (LooksMenuUtils_EditMode == 0) {
        TESNPC *pnpc = Actor_GetNPC(pPlayer_2);
        if (pnpc)
            TESNPC_ApplyChangesToTemplatedNPCs(pnpc);
        if (PlayerSpouseMale_pForm)
            TESNPC_ApplyChangesToTemplatedNPCs(PlayerSpouseMale_pForm);
        if (PlayerSpouseFemale_pForm)
            TESNPC_ApplyChangesToTemplatedNPCs(PlayerSpouseFemale_pForm);
    }
    if (LooksMenu_uiSelectedCharacter == 1 && LooksMenuUtils_pSwapTarget) {
        Actor *pactor = LooksMenuUtils_pSwapTarget->cFormType == 0x41 ? LooksMenuUtils_pSwapTarget : 0;
        if (pactor && LooksMenuUtils_pChargenUtils[0] && LooksMenuUtils_pChargenUtils[1]) {
            BGSChargenUtils_CopyToActor(LooksMenuUtils_pChargenUtils[0], *pactor);
            BGSChargenUtils_ChangeSex(LooksMenuUtils_pChargenUtils[0], SEX_FEMALE);
            BGSChargenUtils_CopyToActor(LooksMenuUtils_pChargenUtils[1], *LooksMenuUtils_pChargenUtils[0]->pActor);
        }
    }
    if (LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]) {
        TESObjectCELL *pcell = LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->pActor->pParentCell;
        bhkWorldLock lock(pcell ? TESObjectCELL_GetbhkWorld(pcell) : 0);
        bhkCharacterController *pcontroller = Actor_GetCharController(LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetActor());
        if (pcontroller) {
            CFilter filter = pcontroller->GetCollisionFilterInfo();
            filter.uiFilter = (filter.uiFilter & 0xffff) | 0x80000;
            pcontroller->SetCollisionFilterInfo(filter);
        }
        BSVisit_TraverseScenegraphNPCollision_lambda_f0b5b0e1(LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->pActor->Get3D(), CollisionFilterState());
    }
    if (ChangesCanceled && LooksMenuUtils_pChargenUtils[0]) {
        BGSChargenUtils_RevertCharacter(LooksMenuUtils_pChargenUtils[0]);
        BGSChargenUtils_DoUpdate(LooksMenuUtils_pChargenUtils[0]);
    }
    if (LooksMenuUtils_EditMode <= 1 && LooksMenuUtils_pChargenUtils[0] && LooksMenuUtils_pChargenUtils[0]->pActor == TESObjectREFR_pPlayerRefr) {
        TESNPC *pnpc = Actor_GetSex(pPlayer_2) == 0 ? PlayerSpouseMale_pForm : PlayerSpouseFemale_pForm;
        if (pnpc) {
            BGSChargenUtils_CopyToNPC(LooksMenuUtils_pChargenUtils[0], *pnpc);
            pnpc->AddChange(0x800);
            pnpc->AddChange(0x4000);
        }
    }
    if (LooksMenuUtils_pTarget1 == reinterpret_cast<TESObjectREFR *>(pPlayer_2) &&
        (pPlayer_2->uiPlayerFlags & 0xc0000) == 0x80000)
        PlayerCharacter_ActivatePickRef(pPlayer_2);
    if (LooksMenuUtils_pChargenUtils[1])
        LooksMenuUtils_pChargenUtils[1]->pActor->Unk249();
    if (LooksMenuUtils_pChargenUtils[0]) {
        if (LooksMenuUtils_EditMode == 2 || LooksMenuUtils_EditMode == 3) {
            NiPointer<TESObjectREFR> spfurniture =
                GetSmartPointer(LooksMenuUtils_pChargenUtils[0]->GetActor()->GetCurrentProcess()->GetOccupiedFurniture());
            TESObjectREFR_ActivateRef(LooksMenuUtils_pChargenUtils[0]->pActor, spfurniture, 0, 1, false, false, false);
        }
    }
    if (LooksMenuUtils_pChargenUtils[0])
        BSTEventSource_ChargenCharacterUpdateEvent_UnregisterSink(LooksMenuUtils_pChargenUtils[0], this);
    if (LooksMenuUtils_pChargenUtils[1])
        BSTEventSource_ChargenCharacterUpdateEvent_UnregisterSink(LooksMenuUtils_pChargenUtils[1], this);
    if (LooksMenuUtils_pChargenUtils[0])
        BGSChargenUtils_UnloadAllPresetTextures(LooksMenuUtils_pChargenUtils[0]);
    if (LooksMenuUtils_pChargenUtils[1])
        BGSChargenUtils_UnloadAllPresetTextures(LooksMenuUtils_pChargenUtils[1]);
    delete LooksMenuUtils_pChargenUtils[0];
    LooksMenuUtils_pChargenUtils[0] = 0;
    if (LooksMenuUtils_pTarget2)
        delete LooksMenuUtils_pChargenUtils[1];
    LooksMenuUtils_pChargenUtils[1] = 0;
    LooksMenuUtils_pTarget1 = 0;
    LooksMenuUtils_pTarget2 = 0;
    LooksMenuUtils_pSwapTarget = 0;
    for (unsigned i = 0; i < 2; ++i)
        LooksMenuUtils_FaceRegionPickMask[i].Clear();
    spInputLayer.Reset();
    if (BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager)
        BSInputDeviceManager_QGamepad(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager)->Unk08(true);
    if (BSTSingletonSDMBase_pinstanceS_BSIdleInputWatcher)
        BSIdleInputWatcher_ResetInputTime(BSTSingletonSDMBase_pinstanceS_BSIdleInputWatcher);
    if (BSTSingletonSDMBase_pinstanceS_ControlMap) {
        ControlMap_PopInputContext(BSTSingletonSDMBase_pinstanceS_ControlMap, UserEvents::ICI_LOOKSMENU);
        ControlMap_PopInputContext(BSTSingletonSDMBase_pinstanceS_ControlMap, UserEvents::ICI_VIRT_CONTROLLER);
        ControlMap_PopInputContext(BSTSingletonSDMBase_pinstanceS_ControlMap, UserEvents::ICI_THUMB_NAV);
        ControlMap_PopInputContext(BSTSingletonSDMBase_pinstanceS_ControlMap, UserEvents::ICI_BASIC_MENU_NAV);
    }
    if (MotionBlurActive)
        ImageSpaceManager_pInstance->pEffects->pMotionBlur->bDisabled = true;
    TextureManagerDoDetachedDegrades = true;
    LooksMenuUtils_EditMode = 0;
    pPlayer_2->cPlayerFlags &= 0xef;
    LooksMenuUtils_eLastType = 0;
    LooksMenuUtils_eType = 0;
    BSDFPrePassShader_FreeChargenBoneTintTextures();
    BSTSingletonSDMBase_pinstanceS_BSTextureDB->DB.FlushReleaseQueue();
}
}   // namespace ns_LooksMenu_dtor

// @f4 0x140b3d7a0  game/interface/menus/LooksMenu.cpp:712
namespace ns_LooksMenu_ProcessMessage {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8f,
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        void ObjectRelease(Value* value, void* data);
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
    };

    Value(bool value) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = value; }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    union ValueUnion {
        bool BValue;
        void* pData;
    } mValue;
    unsigned __int64 DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// What a UI message asks of a menu.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Reshow = 2,
    kMessage_Hide = 3,
};

// What a menu did with a message.  src: PC_PDB_2019 (enum name)
enum UI_MESSAGE_RESULTS {
};


// A message to a menu.  src: PC_PDB_2019 (class name and layout)
class UIMessage {
public:
    virtual ~UIMessage();
    virtual void Unknown08();
    // The message's data, if any.  src: PC_PDB_2019 (bound name)
    virtual IUIMessageData* QData();

    BSFixedString Menu;           // +08
    UI_MESSAGE_TYPE eType;        // +10
};


// The face generation helpers.  src: PC_PDB_2019 (namespace name)
namespace BSFaceGenUtils {
    // src: PC_PDB_2019 (bound name)
    void AddBoneTint(TESObjectREFR* ref, int tint);
}

// Builds and caches the game's faces.  src: PC_PDB_2019 (class name)
class BSFaceGenManager {
public:
    // src: PC_PDB_2019 (bound name)
    void ClearModelCache();
};
// The face generation manager.  src: PC_PDB_2019 (BSFaceGenManager* pinstanceS)
extern BSFaceGenManager* BSTSingletonSDMBase_pinstanceS_BSFaceGenManager;

// The character being edited, which of two it is, and whether the face changed.  src: reasoned
extern TESObjectREFR* LooksMenuUtils_pTarget1;
extern TESObjectREFR* LooksMenuUtils_pTarget2;
extern int LooksMenu_uiSelectedCharacter;
extern bool EyeTrackingService_bLookAtCamera;

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(void* params);
    virtual void MapCodeObjectFunctions();
};

// A menu.  src: PC_PDB_2019 (class name and virtual order); layout src: modding community (CommonLibF4 IMenu)
class IMenu : public SWFToCodeFunctionHandler {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;    // +20
};

// The base of the game's menus.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
};

// The character look editor.  src: PC_PDB_2019 (class name)
class LooksMenu : public GameMenuBase {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
};

// Handles a message to the look editor: reopening it clears the movie's close confirmation; closing it resets the
// edited character's bone tint and the face model cache. The base menu then handles every message.
// src: PC_PDB_2019 0x140b3d7a0
UI_MESSAGE_RESULTS LooksMenu::ProcessMessage(UIMessage& arMessage)
{
    switch (arMessage.eType) {
    case kMessage_Reshow: {
        Scaleform::GFx::Value confirmClose(false);
        menuObj.SetMember("confirmClose", confirmClose);
        break;
    }
    case kMessage_Hide:
        BSFaceGenUtils::AddBoneTint(LooksMenu_uiSelectedCharacter == 0 ? LooksMenuUtils_pTarget1 : LooksMenuUtils_pTarget2, 0x7fffffff);
        BSTSingletonSDMBase_pinstanceS_BSFaceGenManager->ClearModelCache();
        EyeTrackingService_bLookAtCamera = false;
        break;
    }
    return IMenu::ProcessMessage(arMessage);
}
}   // namespace ns_LooksMenu_ProcessMessage

// @f4 0x140b3d880  game/interface/menus/LooksMenu.cpp:749
namespace ns_LooksMenu_AdvanceMovie {
namespace BSStringPool {
class Entry;
}
class BSFixedString {
public:
    BSFixedString(const char *apString);
    ~BSFixedString();
    BSStringPool::Entry *pData;
};


namespace BSGraphics {
class Texture;
enum Usage { kUsage_Staging = 3 };
enum Format { kFormat_R8 = 0x3d };
enum Map { kMap_Read = 1 };
class TextureAccess {
public:
    void *pData;
    unsigned __int64 layout[2];
};
class Renderer {
public:
    void GetTextureDimensions(Texture *apTexture, unsigned &arWidth, unsigned &arHeight);
    Texture *CreateTextureFromBuffer(unsigned auiWidth, unsigned auiHeight, char *apData, bool abSRGB,
                                     bool abSupportUnorderedAccess, Usage aeUsage, Format aeFormat, bool abMipMaps);
    void CopyTexture(Texture *apSourceTexture, Texture *apDestTexture, unsigned auiX, unsigned auiY, unsigned auiWidth,
                     unsigned auiHeight);
    bool MapTexture(Texture *apTexture, Map aeMap, TextureAccess &arTextureAccess);
    void UnmapTexture(Texture *apTexture);
};
} // namespace BSGraphics
extern void BSGraphics_Renderer_Lock(BSGraphics::Renderer *self); // takes the renderer lock (the PDB folds its name with Unlock)
extern void BSGraphics_Renderer_Unlock(BSGraphics::Renderer *self); // BSGraphics::Renderer::Unlock
extern BSGraphics::Renderer BSGraphics_gRenderer;

class NiTexture : public NiRefObject {
public:
    static NiTexture *CreateEmpty(const BSFixedString &kFileName, bool abIsSRGB, bool);
    char textureData[0x28];
    BSGraphics::Texture *pRendererTexture;
};

namespace BSResource {
struct TextureEntry {
    char entryKey[0xc];
    volatile unsigned uiCtrl;
    char entryData[0x10];
    NiTexture *pTexture;
    bool IsLoaded() const {
        unsigned stage = uiCtrl & 0x70000000;
        return stage == 0x30000000 || stage == 0x40000000;
    }
};
} // namespace BSResource
struct TextureHandle {
    BSResource::TextureEntry *pEntry;
    operator bool() const { return pEntry != 0; }
    unsigned QCtrl() const { return pEntry ? pEntry->uiCtrl : 0; }
    bool IsLoaded() const { return pEntry && pEntry->IsLoaded(); }
    NiTexture *QTexture() const { return pEntry->pTexture; }
};
extern int BSTextureDB_WaitFor(const TextureHandle &arHandle, bool abFlush);                       // BSTextureDB::WaitFor
extern TextureHandle &BSResource_RHandleType_operator_assign_TESDataHandler(TextureHandle *self, BSResource::TextureEntry *apRhs); // RHandleType::operator=

namespace Scaleform {
namespace GFx {
class Value {
public:
    class ObjectInterface {
    public:
        void ObjectRelease(Value *val, void *pobj);
        bool SetMember(void *pdata, const char *name, const Value &value, bool isdobj);
    };
    enum ValueType { VT_Undefined = 0, VT_Boolean = 2, VT_UInt = 4, VT_DisplayObject = 10, VT_TypeMask = 0x8f };
    ObjectInterface *pObjectInterface;
    unsigned Type;
    union ValueUnion {
        unsigned UValue;
        bool BValue;
        void *pData;
    } mValue;
    size_t DataAux;
    Value(unsigned v) : pObjectInterface(0), Type(VT_UInt) { mValue.UValue = v; }
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    bool IsManagedValue() const { return ((Type >> 6) & 1) != 0; }
    ~Value() {
        if (IsManagedValue()) {
            pObjectInterface->ObjectRelease(this, mValue.pData);
            pObjectInterface = 0;
        }
        Type = VT_Undefined;
    }
    unsigned GetType() const { return Type & VT_TypeMask; }
    bool SetMember(const char *name, const Value &value) {
        return pObjectInterface->SetMember(mValue.pData, name, value, GetType() == VT_DisplayObject);
    }
};
} // namespace GFx
} // namespace Scaleform

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual void GetAnimationGraphManagerImpl();
    virtual void SetAnimationGraphManagerImpl();
    virtual void PopulateGraphNodesToTarget();
    virtual void ConstructAnimationGraph();
    virtual void InitializeAnimationGraphVariables();
    virtual void SetupAnimEventSinks();
    virtual void DoFailedToLoadGraph();
    virtual void CreateAnimationChannels();
    virtual void PostCreateAnimationGraphManager();
    virtual void PostChangeAnimationManager();
    virtual void ShouldUpdateAnimation();
    virtual void GetGraphVariableCacheSize();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual bool GetGraphVariableImpl(const BSFixedString &arVariable, bool &arbOut) const;
    bool GetGraphVariableBool(const BSFixedString &arVariable, bool &arbOut) const {
        return GetGraphVariableImpl(arVariable, arbOut);
    }
};
class TESForm {
public:
    virtual ~TESForm();
    char formData[0x40];
};
class TESObjectREFR : public TESForm, public IAnimationGraphManagerHolder {
public:
    char referenceData[0xc0];
};
class Actor;
class AIProcess {
public:
    bool QFaceGenLoadPending() const;
    void SetProcedureHeadTrackTarget(Actor *apForActor, TESObjectREFR *apRef);
};
class Actor : public TESObjectREFR {
public:
    char actorData[0x1f0];
    AIProcess *pCurrentProcess;
    AIProcess *GetCurrentProcess() const { return pCurrentProcess; }
    SEX GetSex() const;
};
class PlayerCharacter : public Actor {};

class BGSHeadPart {
public:
    enum HeadPartType { kHeadPartType_Eyes = 2 };
};
class BGSChargenUtils {
public:
    enum UndoType { kUndoType_None = 8 };
    char eventSource[0x58];
    Actor *pActor;
    Actor *GetActor() const { return pActor; }
    unsigned GetFacialRegionFromTextureValue(unsigned auiTextureVal) const;
    unsigned GetFacialRegionFromHeadPartType(BGSHeadPart::HeadPartType aeType) const;
    void SetHairColor(unsigned auiIndex);
    void SetSkinToneColorIndex(unsigned auiIndex);
    void CreateSavePoint(UndoType aeType, unsigned auiTargetRegion);
    void DoUpdate();
};
namespace BSFaceGenUtils {
void AddBoneTint(TESObjectREFR *apRefObject, int aiRegion);
void RemoveHairHighlight(TESObjectREFR *apRefObject);
void HighlightHair(TESObjectREFR *apRefObject);
} // namespace BSFaceGenUtils

struct HeadPartChangeEntry {
    BGSHeadPart::HeadPartType Key;
    unsigned Value;
    HeadPartChangeEntry *pNext;
};
extern void BSTScatterTableKernel_NoOpFunctor_HeadPartType(const BGSHeadPart::HeadPartType &, const unsigned &); // BSTScatterTableKernel::NoOpFunctor
class HeadPartChangeMap {
public:
    struct iterator {
        HeadPartChangeEntry *pEntry;
        HeadPartChangeEntry *pEnd;
        explicit iterator(HeadPartChangeEntry *apEnd) : pEntry(apEnd), pEnd(apEnd) {}
        iterator(HeadPartChangeEntry *apEntries, unsigned auiCapacity) : pEntry(0), pEnd(0) {
            if (apEntries) {
                pEntry = apEntries;
                pEnd = apEntries + auiCapacity;
                while (AtEmpty())
                    ++pEntry;
            }
        }
        bool AtEmpty() const { return pEntry < pEnd && !pEntry->pNext; }
        iterator &operator++() {
            do
                ++pEntry;
            while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const iterator &arRhs) const { return pEntry != arRhs.pEntry; }
        HeadPartChangeEntry *operator->() const { return pEntry; }
    };
    unsigned __int64 pad00;
    unsigned pad08;
    unsigned uiCapacity;
    unsigned uiFree;
    unsigned uiGood;
    const HeadPartChangeEntry *pSentinel;
    unsigned __int64 allocPad;
    HeadPartChangeEntry *pEntries;
    void clear() {
        if (pEntries) {
            HeadPartChangeEntry *pentry = pEntries;
            unsigned uicount = uiCapacity;
            while (uicount) {
                --uicount;
                if (pentry->pNext) {
                    BSTScatterTableKernel_NoOpFunctor_HeadPartType(pentry->Key, pentry->Value);
                    pentry->pNext = 0;
                }
                ++pentry;
            }
        } else
            uiCapacity = 0;
        uiFree = uiCapacity;
        uiGood = uiCapacity;
    }
};
extern void BSTHashMapBase_CopyTo_BGSHeadPart(const HeadPartChangeMap *self, HeadPartChangeMap &arRhs); // BSTHashMapBase::CopyTo

class LooksMenuEvent {
public:
    int eType;
    LooksMenuEvent(int aeType) : eType(aeType) {}
};
extern void BSTEventSource_LooksMenuEvent_Notify(BSTEventSource<LooksMenuEvent> *self, const LooksMenuEvent &arEvent); // BSTEventSource::Notify
struct LooksMenuEventSource {
    void *pSingletonData;
    char eventSource[0x58];
    void Notify(const LooksMenuEvent &arEvent) {
        BSTEventSource_LooksMenuEvent_Notify(reinterpret_cast<BSTEventSource<LooksMenuEvent> *>(eventSource), arEvent);
    }
};

class UcharArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool SetSize(unsigned aiNewSize);
};

class IMenu {
public:
    virtual ~IMenu();
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    char handlerData[0x18];
    Scaleform::GFx::Value MenuObj;
    char menuData[0x30];
};
extern void IMenu_AdvanceMovie(IMenu *self, float afTimeDelta, unsigned __int64 auiTime); // IMenu::AdvanceMovie
class GameMenuBase : public IMenu {
public:
    char gameMenuData[0x70];
    void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime) { IMenu_AdvanceMovie(this, afTimeDelta, auiTime); }
};
struct ChargenCharacterUpdateEvent;
class LooksInputRepeatHandler {
public:
    virtual ~LooksInputRepeatHandler();
    char repeatData[0x3b];
    bool bRepeating; // our name: the PDB facts carry no layout for this class
    char repeatPad[4];
};

extern Actor *LooksMenuUtils_pTarget1;
extern Actor *LooksMenuUtils_pTarget2;
extern BGSChargenUtils *LooksMenuUtils_pChargenUtils[2];
extern unsigned LooksMenuUtils_EditMode;
extern bool LooksMenuUtils_HairHighlit;
extern unsigned LooksMenu_uiSelectedCharacter;
extern unsigned LooksMenuUtils_eType;
extern unsigned LooksMenuUtils_uiMaskWidth[2];
extern unsigned LooksMenuUtils_uiMaskHeight[2];
extern unsigned LooksMenuUtils_eLastType;
extern UcharArray LooksMenuUtils_FaceRegionPickMask[2];
extern BSFixedString DoNotInterruptSC;
extern LooksMenuEventSource *BSTSingletonSDMBase_pinstanceS_LooksMenuEventHelper;
extern PlayerCharacter *pPlayer_2;
extern bool EyeTrackingService_bLookAtCamera;
extern unsigned LooksMenu_uiPickedRegionMask;
extern unsigned uMaxLooksMenuFaceUpdateRate_uValue_str;
extern float BSShaderManager_St_fBoneTintingTiming;

class BSGFxShaderFXTarget;
class LooksMenu : public GameMenuBase, public BSTEventSink<ChargenCharacterUpdateEvent> {
public:
    struct QueuedPresetIntensityChangeData {
        unsigned uiRegionID;
        float fIntensity;
    };
    struct QueuedSaveData {
        BGSChargenUtils::UndoType eType;
        unsigned uiTargetRegion;
    };
    BSInputEnableLayer* spInputLayer;
    LooksInputRepeatHandler InputRepeatHandler;
    BSGFxShaderFXTarget* pBracketExtents;
    TextureHandle hFacePickMask[2];
    unsigned uiCurrentRegionID;
    unsigned uiLastRegionID;
    QueuedPresetIntensityChangeData QueuedPresetIntensityChange[2];
    HeadPartChangeMap QueuedHeadPartChange[2];
    unsigned QueuedEyeColorChange[2];
    unsigned QueuedHairColorChange[2];
    unsigned QueuedSkinColorChange[2];
    QueuedSaveData QueuedSave;
    TESObjectREFR *spLookTarget;
    TESObjectREFR *spMirrorTarget;
    unsigned __int64 LastFaceUpdateTime;
    float fLookAtOnGain;
    bool DirtyA[2];
    bool ChangesCanceled;
    bool QueueHeadtracking;
    bool MotionBlurActive;
    bool LeftMouseDrag;
    bool RightMouseDrag;
    float OldMousePosition[2];

    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);

protected:
    void ChangePresetIntensity(unsigned auiRegionID, float afNewIntensity);
    bool ChangeHeadPart(BGSHeadPart::HeadPartType aeType, unsigned aNewIndex);
};

static inline NiTexture *Retain(NiTexture *apTexture) {
    if (apTexture)
        apTexture->IncRefCount();
    return apTexture;
}
static inline bool IsCharGenMode() {
    switch (LooksMenuUtils_EditMode) {
    case 0:
    case 1:
    case 2:
        return true;
    }
    return false;
}

// src: PC_PDB_2019 0x140b3d880
void LooksMenu::AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime) {
    Actor *ptarget = 0;
    if (LooksMenu_uiSelectedCharacter != 0)
        ptarget = LooksMenuUtils_pTarget2;
    if (!ptarget)
        ptarget = LooksMenuUtils_pTarget1;

    bool bfacePickReady = true;
    for (unsigned i = 0; i < 2; ++i) {
        if (hFacePickMask[i] && LooksMenuUtils_FaceRegionPickMask[i].size == 0) {
            bfacePickReady = false;
            if (LooksMenuUtils_eType == 2) {
                BSTextureDB_WaitFor(hFacePickMask[i], false);
                hFacePickMask[i].QCtrl();
            }
            if (hFacePickMask[i].IsLoaded()) {
                NiTexture *spfacePickMask = hFacePickMask[i].QTexture();
                if (spfacePickMask)
                    spfacePickMask->IncRefCount();
                BSGraphics_Renderer_Lock(&BSGraphics_gRenderer);
                BSGraphics_gRenderer.GetTextureDimensions(spfacePickMask->pRendererTexture, LooksMenuUtils_uiMaskWidth[i],
                                                   LooksMenuUtils_uiMaskHeight[i]);
                NiTexture *spbuffer = Retain(NiTexture::CreateEmpty(BSFixedString("BufferedScreenshot"), false, false));
                BSGraphics::Texture *ptexture = BSGraphics_gRenderer.CreateTextureFromBuffer(
                    LooksMenuUtils_uiMaskWidth[i], LooksMenuUtils_uiMaskHeight[i], 0, false, false, BSGraphics::kUsage_Staging,
                    BSGraphics::kFormat_R8, false);
                BSGraphics_gRenderer.CopyTexture(spfacePickMask->pRendererTexture, ptexture, 0, 0, LooksMenuUtils_uiMaskWidth[i],
                                          LooksMenuUtils_uiMaskHeight[i]);
                spbuffer->pRendererTexture = ptexture;
                BSGraphics::TextureAccess textureAccess;
                BSGraphics_gRenderer.MapTexture(ptexture, BSGraphics::kMap_Read, textureAccess);
                void *pdata = textureAccess.pData;
                if (pdata) {
                    LooksMenuUtils_FaceRegionPickMask[i].SetSize(LooksMenuUtils_uiMaskWidth[i] * LooksMenuUtils_uiMaskHeight[i]);
                    memcpy_s(LooksMenuUtils_FaceRegionPickMask[i].data, LooksMenuUtils_uiMaskWidth[i] * LooksMenuUtils_uiMaskHeight[i], pdata,
                             LooksMenuUtils_uiMaskWidth[i] * LooksMenuUtils_uiMaskHeight[i]);
                }
                BSGraphics_gRenderer.UnmapTexture(spbuffer->pRendererTexture);
                BSGraphics_Renderer_Unlock(&BSGraphics_gRenderer);
                BSResource_RHandleType_operator_assign_TESDataHandler(&hFacePickMask[i], 0);
                bfacePickReady = true;
                spbuffer->DecRefCount();
                spfacePickMask->DecRefCount();
            }
        }
    }
    if (bfacePickReady)
        MenuObj.SetMember("visible", true);

    if (LooksMenu_uiPickedRegionMask != 0xffffffff) {
        unsigned uisex = ptarget->GetSex();
        if (LooksMenuUtils_FaceRegionPickMask[uisex].size > 0)
            uiCurrentRegionID = LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetFacialRegionFromTextureValue(LooksMenu_uiPickedRegionMask);
        else
            uiCurrentRegionID = LooksMenu_uiPickedRegionMask;
        LooksMenu_uiPickedRegionMask = 0xffffffff;
    }
    if (LooksMenuUtils_eType == 0)
        uiCurrentRegionID = 0xffffffff;
    else if (LooksMenuUtils_eType == 3) {
        LooksMenuUtils_eType = 2;
        uiCurrentRegionID =
            LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetFacialRegionFromHeadPartType(BGSHeadPart::kHeadPartType_Eyes);
    }
    if (uiCurrentRegionID != uiLastRegionID) {
        uiLastRegionID = uiCurrentRegionID;
        MenuObj.SetMember("currentBoneRegionID", uiCurrentRegionID);
        BSFaceGenUtils::AddBoneTint(ptarget, uiCurrentRegionID);
        BSShaderManager_St_fBoneTintingTiming = 0.0f;
        if (LooksMenuUtils_eType != 1) {
            BSFaceGenUtils::RemoveHairHighlight(ptarget);
            LooksMenuUtils_HairHighlit = false;
        }
    }
    if (LooksMenuUtils_eLastType != LooksMenuUtils_eType) {
        switch (static_cast<int>(LooksMenuUtils_eType)) {
        case 1:
            BSFaceGenUtils::AddBoneTint(ptarget, -1);
            MenuObj.SetMember("menuMode", IsCharGenMode() ? 4u : 1u);
            break;
        default:
            BSFaceGenUtils::AddBoneTint(ptarget, uiCurrentRegionID);
            MenuObj.SetMember("menuMode", LooksMenuUtils_EditMode == 2 ? 4u : 1u);
            break;
        }
        LooksMenuUtils_eLastType = LooksMenuUtils_eType;
    }

    const bool bloading = LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->pActor->pCurrentProcess->QFaceGenLoadPending();
    if (!bloading) {
        bool bchanged = false;
        if (QueuedPresetIntensityChange[0].uiRegionID != 0xffffffff &&
            !LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetActor()->GetCurrentProcess()->QFaceGenLoadPending()) {
            ChangePresetIntensity(QueuedPresetIntensityChange[0].uiRegionID, QueuedPresetIntensityChange[0].fIntensity);
            QueuedPresetIntensityChange[0].uiRegionID = 0xffffffff;
            QueuedPresetIntensityChange[0].fIntensity = 0.0f;
            bchanged = true;
        }
        if (QueuedHeadPartChange[0].uiCapacity != QueuedHeadPartChange[0].uiFree) {
            // the listing walks to the first used entry twice and drops the first result
            HeadPartChangeMap::iterator(QueuedHeadPartChange[0].pEntries, QueuedHeadPartChange[0].uiCapacity);
            for (HeadPartChangeMap::iterator it(QueuedHeadPartChange[0].pEntries, QueuedHeadPartChange[0].uiCapacity),
                 itend(QueuedHeadPartChange[0].pEntries
                           ? QueuedHeadPartChange[0].pEntries + QueuedHeadPartChange[0].uiCapacity
                           : 0);
                 it != itend; ++it)
                ChangeHeadPart(it->Key, it->Value);
            QueuedHeadPartChange[0].clear();
            bchanged = true;
        }
        if (QueuedHairColorChange[0] < 0xffffffff) {
            LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->SetHairColor(QueuedHairColorChange[0]);
            QueuedHairColorChange[0] = 0xffffffff;
            bchanged = true;
        }
        if (QueuedEyeColorChange[0] < 0xffffffff) {
            ChangeHeadPart(BGSHeadPart::kHeadPartType_Eyes, QueuedEyeColorChange[0]);
            QueuedEyeColorChange[0] = 0xffffffff;
            bchanged = true;
        }
        if (QueuedSkinColorChange[0] < 0xffffffff) {
            LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->SetSkinToneColorIndex(QueuedSkinColorChange[0]);
            QueuedSkinColorChange[0] = 0xffffffff;
            bchanged = true;
        }
        if (QueueHeadtracking) {
            BSTSingletonSDMBase_pinstanceS_LooksMenuEventHelper->Notify(LooksMenuEvent(0xc));
            if (spLookTarget && LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]) {
                bool dontInterrupt = false;
                pPlayer_2->GetGraphVariableBool(DoNotInterruptSC, dontInterrupt);
                if (!dontInterrupt) {
                    Actor *pactor = LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->pActor;
                    if (pactor->pCurrentProcess)
                        pactor->pCurrentProcess->SetProcedureHeadTrackTarget(pactor, spLookTarget);
                    QueueHeadtracking = false;
                    EyeTrackingService_bLookAtCamera = true;
                }
            }
        }
        if (QueuedSave.eType != BGSChargenUtils::kUndoType_None && !bchanged) {
            if (LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter])
                LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->CreateSavePoint(QueuedSave.eType, QueuedSave.uiTargetRegion);
            QueuedSave.eType = BGSChargenUtils::kUndoType_None;
            QueuedSave.uiTargetRegion = 0;
            QueuedPresetIntensityChange[0] = QueuedPresetIntensityChange[1];
            BSTHashMapBase_CopyTo_BGSHeadPart(&QueuedHeadPartChange[1], QueuedHeadPartChange[0]);
            QueuedEyeColorChange[0] = QueuedEyeColorChange[1];
            QueuedHairColorChange[0] = QueuedHairColorChange[1];
            QueuedSkinColorChange[0] = QueuedSkinColorChange[1];
        }
    }
    MenuObj.SetMember("loading", bloading);

    GameMenuBase::AdvanceMovie(afTimeDelta, auiTime);

    bool bdontInterrupt = false;
    pPlayer_2->GetGraphVariableBool(DoNotInterruptSC, bdontInterrupt);
    MenuObj.SetMember("enableControls", !bdontInterrupt);

    if (LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]) {
        if (InputRepeatHandler.bRepeating || auiTime - LastFaceUpdateTime > uMaxLooksMenuFaceUpdateRate_uValue_str) {
            LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->DoUpdate();
            LastFaceUpdateTime = auiTime;
        }
        if (LooksMenuUtils_HairHighlit)
            BSFaceGenUtils::HighlightHair(LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->pActor);
    }
}
}   // namespace ns_LooksMenu_AdvanceMovie

// @f4 0x140b3eb60  game/interface/menus/LooksMenu.cpp:1052
namespace ns_LooksMenu_HandleEvent_ThumbstickEvent {
namespace Scaleform
{
namespace GFx
{
class Value
{
public:
    class ObjectInterface
    {
    public:
        bool GetMember(void* apData, const char* apName, Value* apValue, bool abIsDisplayObject) const;
        void ObjectRelease(Value* apValue, void* apData);
        bool Invoke(void* apData, Value* apResult, const char* apName, const Value* apArgs, unsigned __int64 auiNumArgs,
                    bool abIsDisplayObject);
    };

    enum ValueType
    {
        VT_Undefined = 0,
        VT_Number = 5,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8F
    };

    union ValueUnion
    {
        double NValue;
        unsigned long UIValue;
        bool BValue;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    ~Value()
    {
        const bool bManaged = (Type & VTC_ManagedBit) != 0;
        if (bManaged)
            ReleaseManagedValue();
        Type = VT_Undefined;
    }

protected:
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

public:
    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;
};
}
}

class UI
{
public:
    bool GetMenuOpen(const BSFixedString& arMenuName);
};

namespace InterfaceStrings
{
    const BSFixedString& QMessageBoxMenu();
}

enum INPUT_DEVICE : int;
enum INPUT_EVENT_TYPE : int;

class InputEvent
{
public:
    enum HANDLED_RESULT : int;

    virtual ~InputEvent();

    INPUT_DEVICE eDevice;
    int _DeviceID;
    INPUT_EVENT_TYPE eEventType;
    InputEvent* pNext;
    unsigned int uiTimeCode;
    mutable HANDLED_RESULT eHandled;
};

class IDEvent : public InputEvent
{
public:
    BSFixedString kUnknown28;  // meaning unknown
    unsigned int uiUnknown30;  // meaning unknown
};

class ThumbstickEvent : public IDEvent
{
public:
    float fXValue;
    float fYValue;
};

class DeviceConnectEvent;
class KinectEvent;

class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();
    virtual bool ShouldHandleEvent(const InputEvent* apEvent);
    virtual void OnKinectEvent(const KinectEvent* apEvent);
    virtual void OnDeviceConnectEvent(const DeviceConnectEvent* apEvent);
    virtual void HandleEvent(const ThumbstickEvent* apEvent);

    bool bUnknown08;  // meaning unknown
};

namespace Scaleform
{
class RefCountVImpl
{
public:
    virtual ~RefCountVImpl();

    unsigned long uiUnknown08;  // meaning unknown
};
}


class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
protected:
    Scaleform::GFx::Value MenuObj;
};

class GameMenuBase : public IMenu
{
};

class LooksMenu : public GameMenuBase
{
public:
    virtual void HandleEvent(const ThumbstickEvent* apEvent);

protected:
    void ComputeWeightPoint(const NiPoint2& arLoc);
    void MoveAroundBody(float afAmount);
    void MoveHead(float afX, float afY);
    void MoveSculptCursor(float afX, float afY);
};

class BGSChargenUtils
{
public:
    const NiPoint3& GetWeight() const;
    static bool ConvertWeightToTriangleCoord(NiPoint2& arCoord, const NiPoint3& arWeight);
    static float GetBodyMorphOffsetFromTriangleCoord(NiPoint2& arCoord);
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();

    bool SetGraphVariable(const BSFixedString& arName, float afValue);
};

struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent
{
    struct Event;
}

class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder
{
};

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;  // pinstanceS
extern SettingT<INISettingCollection> fLooksMenuHeadTrackPitchScale;
extern SettingT<INISettingCollection> fLooksMenuHeadTrackYawScale;
extern float appTimer_fDelta;
extern const float DEG_60_LooksMenu;   // DEG_60
extern unsigned int LooksMenu_uiSelectedCharacter;
extern BGSChargenUtils* LooksMenuUtils_pChargenUtils[];
extern TESObjectREFR* LooksMenuUtils_pTarget1;
extern TESObjectREFR* LooksMenuUtils_pTarget2;
extern BSFixedString FixedStrings_strBodyMorphOffset;
extern const float movementScale;  // movementScale
extern float LooksMenu_CursorLocation_y;
extern float LooksMenu_CursorLocation;
extern SettingT<INISettingCollection> fGamepadCursorSpeedLooksMenu_G;

// src: PC_PDB_2019 0x140b3eb60
void LooksMenu::HandleEvent(const ThumbstickEvent* apEvent)
{
    using Scaleform::GFx::Value;

    UI* pUI = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    if (pUI->GetMenuOpen(InterfaceStrings::QMessageBoxMenu()))
        return;

    Value shouldMoveCursor;
    MenuObj.pObjectInterface->Invoke(MenuObj.mValue.pData, &shouldMoveCursor, "ShouldMoveCursor", 0, 0,
                                    (MenuObj.Type & Value::VTC_TypeMask) == Value::VT_DisplayObject);
    Value mode;
    MenuObj.pObjectInterface->GetMember(MenuObj.mValue.pData, "menuMode", &mode,
                                       (MenuObj.Type & Value::VTC_TypeMask) == Value::VT_DisplayObject);

    // The right stick turns the head or body.
    if (apEvent->uiUnknown30 == 12 && mode.mValue.UIValue != 2)
    {
        apEvent->eHandled = static_cast<InputEvent::HANDLED_RESULT>(2);
        MoveHead(apEvent->fXValue * apEvent->fXValue * apEvent->fXValue
                     * fLooksMenuHeadTrackYawScale.uValue.f * appTimer_fDelta,
                 apEvent->fYValue * apEvent->fYValue * apEvent->fYValue
                     * fLooksMenuHeadTrackPitchScale.uValue.f * appTimer_fDelta);
    }
    else if (apEvent->uiUnknown30 == 12 && mode.mValue.UIValue == 2)
    {
        const float fAngle = DEG_60_LooksMenu;
        apEvent->eHandled = static_cast<InputEvent::HANDLED_RESULT>(2);
        MoveAroundBody(fAngle * apEvent->fXValue * appTimer_fDelta);
    }
    else if (apEvent->uiUnknown30 == 11 && mode.mValue.UIValue == 2)
    {
        apEvent->eHandled = static_cast<InputEvent::HANDLED_RESULT>(2);
        NiPoint2 currLoc;
        BGSChargenUtils::ConvertWeightToTriangleCoord(currLoc, LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetWeight());
        currLoc.x += appTimer_fDelta * apEvent->fXValue * movementScale;
        currLoc.y -= appTimer_fDelta * apEvent->fYValue * movementScale;
        float fOffset = BGSChargenUtils::GetBodyMorphOffsetFromTriangleCoord(currLoc);
        // Form type 0x41 is an actor reference.
        // Q14: the actor test written in each branch (an actor cast per chargen target); selecting the target first
        // and testing once gives a cmov where the game branches.
        TESObjectREFR* pActor;
        if (LooksMenu_uiSelectedCharacter == 0)
            pActor = LooksMenuUtils_pTarget1->cFormType == 0x41 ? LooksMenuUtils_pTarget1 : 0;
        else
            pActor = LooksMenuUtils_pTarget2->cFormType == 0x41 ? LooksMenuUtils_pTarget2 : 0;
        pActor->SetGraphVariable(FixedStrings_strBodyMorphOffset, fOffset);
        ComputeWeightPoint(currLoc);
    }
    else if (shouldMoveCursor.mValue.BValue)
    {
        MoveSculptCursor(appTimer_fDelta * apEvent->fXValue * fGamepadCursorSpeedLooksMenu_G.uValue.f + LooksMenu_CursorLocation,
                         LooksMenu_CursorLocation_y - appTimer_fDelta * apEvent->fYValue * fGamepadCursorSpeedLooksMenu_G.uValue.f);
    }
    else
    {
        Value sculpting;
        MenuObj.pObjectInterface->GetMember(MenuObj.mValue.pData, "sculpting", &sculpting,
                                       (MenuObj.Type & Value::VTC_TypeMask) == Value::VT_DisplayObject);
        if (sculpting.mValue.BValue)
        {
            float fX = apEvent->fXValue;
            float fY = apEvent->fYValue;
            Value args[2];
            args[0].mValue.NValue = fX >= 0.0f ? fX * fX : -(fX * fX);
            args[0].Type = Value::VT_Number;
            args[1].mValue.NValue = fY >= 0.0f ? -(fY * fY) : fY * fY;
            args[1].Type = Value::VT_Number;
            MenuObj.pObjectInterface->Invoke(MenuObj.mValue.pData, 0, "SculptModeLStickMouse", args, 2,
                                         (MenuObj.Type & Value::VTC_TypeMask) == Value::VT_DisplayObject);
        }
    }
}
}   // namespace ns_LooksMenu_HandleEvent_ThumbstickEvent

// @f4 0x140b3f2c0  game/interface/menus/LooksMenu.cpp:1417
namespace ns_LooksMenu_Call {
class Actor;
class AIProcess;
class BGSTextureSet;
class BSInputEnableLayer;
class ButtonHintBar;
class TESForm;
class TESIdleForm;
class TESNPC;
class TESObjectREFR;

enum DEFAULT_OBJECT : int;
enum SEX : int;
enum WARNING_TYPES : int;

namespace BGSCharacterMorph {
enum Axis : int;
struct Group;
}

class BSFixedString {
public:
    explicit BSFixedString(const char* apStr);
    BSFixedString(const BSFixedString& arRhs);
    ~BSFixedString();

    void* pData;
};

void* AllocateDefaultAlignedBytes(size_t aSize);

namespace Scaleform {
namespace GFx {

class Movie;

class Value {
public:
    enum ValueType : uint32_t {
        VT_Undefined = 0x00,
        VT_Null = 0x01,
        VT_Boolean = 0x02,
        VT_Int = 0x03,
        VT_UInt = 0x04,
        VT_Number = 0x05,
        VT_String = 0x06,
        VT_StringW = 0x07,
        VT_Object = 0x08,
        VT_Array = 0x09,
        VT_DisplayObject = 0x0A,
        VT_Closure = 0x0B,
        VT_TypeMask = 0x8F,
        VT_ManagedBit = 0x40
    };

    union ValueUnion {
        long IValue;
        unsigned long UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        const wchar_t* pStringW;
        void* pData;
    };

    class ObjectInterface {
    public:
        void ObjectRelease(Value* val, void* pobj);
        bool GetMember(void* pdata, const char* name, Value* pval, bool isdobj) const;
        bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, size_t nargs, bool isdobj);
        bool RemoveElements(void* pdata, uint32_t idx, int count);
    };

    __forceinline Value() : pObjectInterface(nullptr), Type(VT_Undefined) {}
    __forceinline Value(uint32_t v) : pObjectInterface(nullptr), Type(VT_UInt) { mValue.UIValue = v; }
    __forceinline Value(bool v) : pObjectInterface(nullptr), Type(VT_Boolean) { mValue.BValue = v; }
    __forceinline Value(double v) : pObjectInterface(nullptr), Type(VT_Number) { mValue.NValue = v; }

    __forceinline ~Value() {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    __forceinline bool IsManagedValue() const {
        return (Type & VT_ManagedBit) != 0;
    }

    __forceinline bool IsDisplayObject() const {
        return (Type & VT_TypeMask) == VT_DisplayObject;
    }

    __forceinline void ReleaseManagedValue() {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = nullptr;
    }

    __forceinline void SetBoolean(bool v) {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }

    __forceinline void SetUInt(uint32_t v) {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_UInt;
        mValue.UIValue = v;
    }

    __forceinline void SetNumber(double v) {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Number;
        mValue.NValue = v;
    }

    __forceinline void SetString(const char* p) {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_String;
        mValue.pString = p;
    }

    __forceinline bool GetBool() const { return mValue.BValue; }
    __forceinline int32_t GetInt() const { return mValue.IValue; }
    __forceinline uint32_t GetUInt() const { return mValue.UIValue; }
    __forceinline double GetNumber() const { return mValue.NValue; }

    __forceinline bool GetMember(const char* name, Value* pval) const {
        return pObjectInterface->GetMember(mValue.pData, name, pval, IsDisplayObject());
    }

    __forceinline bool SetMember(const char* name, const Value& val) {
        return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject());
    }

    __forceinline bool Invoke(const char* name, Value* presult, const Value* pargs, size_t nargs) {
        return pObjectInterface->Invoke(mValue.pData, presult, name, pargs, nargs, IsDisplayObject());
    }

    __forceinline bool ClearElements() {
        return pObjectInterface->RemoveElements(mValue.pData, 0, -1);
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

class FunctionHandler {
public:
    struct Params {
        Value* pRetVal;
        Movie* pMovie;
        Value* pThis;
        Value* pArgsWithThisRef;
        Value* pArgs;
        uint32_t ArgCount;
        void* pUserData;
    };

    virtual ~FunctionHandler();
    virtual void Call(const Params& aParams) = 0;

    uint32_t RefCount;
};

}
}

class SWFToCodeFunctionHandler : public Scaleform::GFx::FunctionHandler {
public:
    virtual void MapCodeObjectFunctions();
};


class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    Scaleform::GFx::Value MenuObj;
    Scaleform::GFx::Movie* pUIMoviePlaceholder;
    uint8_t unk48[0x28];
};

class GameMenuBase : public IMenu {
public:
    uint8_t unk70[0x70];
};


template <class EventT>
class BSTEventSource {
public:
    void Notify(const EventT& arEvent);
    void* unk00[0x0B];
};

class ChargenCharacterUpdateEvent;

class LooksMenuEvent {
public:
    enum EventType : int {
        kStartBodyEdit = 10,
        kEndBodyEdit = 11
    };

    LooksMenuEvent(EventType aeType) : eType(aeType) {}

    EventType eType;
};

struct BSTSingletonSDMBase {
    uint8_t unk00;
};

class LooksMenuEventHelper : public BSTSingletonSDMBase, public BSTEventSource<LooksMenuEvent> {
public:
    __forceinline void SendEvent(LooksMenuEvent::EventType aeType) {
        LooksMenuEvent event(aeType);
        Notify(event);
    }
};

class TutorialEvent {
public:
    TutorialEvent(const BSFixedString& arName, const BGSMessage* apMsg) : EventName(arName), pAssocMsg(apMsg) {}

    BSFixedString EventName;
    const BGSMessage* pAssocMsg;
};

class UI {
public:
    uint8_t unk00[0x120];
    BSTEventSource<TutorialEvent> TutorialSource;
};

class NiPoint2 {
public:
    NiPoint2() {}
    NiPoint2(float afX, float afY) : x(afX), y(afY) {}

    float x;
    float y;
};

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void CopyComponent(BaseFormComponent* apCopy);
    virtual void CopyComponent(BaseFormComponent* apCopy, TESForm* apOwner);
    virtual bool IsEmpty();
    virtual float GetWeight();
};

class TESFullName : public BaseFormComponent {
public:
    virtual const char* GetFullName() const;
    void* strFullName;
};

class TESFileArray;
class TESForm : public BaseFormComponent {
public:
    Actor* AsActor() {
        return cFormType == 0x41 ? reinterpret_cast<Actor*>(this) : nullptr;
    }

    TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    uint8_t unk1B[5];
};

class BGSHeadPart : public TESForm, public TESFullName {
public:
    enum HeadPartType : int {
        kMisc = 0,
        kFace = 1,
        kEyes = 2,
        kHair = 3,
        kFacialHair = 4
    };
};


class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual void GetAnimationGraphManagerImpl();
    virtual void SetAnimationGraphManagerImpl();
    virtual void PopulateGraphNodesToTarget();
    virtual void ConstructAnimationGraph();
    virtual void InitializeAnimationGraphVariables();
    virtual void SetupAnimEventSinks();
    virtual void DoFailedToLoadGraph();
    virtual void CreateAnimationChannels();
    virtual void PostCreateAnimationGraphManager();
    virtual void PostChangeAnimationManager();
    virtual void ShouldUpdateAnimation();
    virtual void GetGraphVariableCacheSize();
    virtual void vfunc16();
    virtual void vfunc17();
    virtual void vfunc18();
    virtual bool GetAnimationVariableFloat(const BSFixedString& arVariable, float& arOut) const;
    virtual bool GetAnimationVariableInt(const BSFixedString& arVariable, int32_t& arOut) const;
    virtual bool GetAnimationVariableBool(const BSFixedString& arVariable, bool& arOut) const;

    bool SetGraphVariable(const BSFixedString& arVariable, float afValue);
};

class TESObjectREFR : public TESForm {
public:
    uint8_t unk20[0x28];
    IAnimationGraphManagerHolder AnimGraphHolder;
    uint8_t unk50[0xC0];
};

class AIProcess {
public:
    bool SetupSpecialIdle(Actor& arActor, DEFAULT_OBJECT aeDefaultAction, TESIdleForm* apIdle, bool abTestConditions, TESObjectREFR* apTargetOverride);
    void SetProcedureHeadTrackTarget(Actor* apForActor, TESObjectREFR* apRef);
    void ClearProcedureHeadTrackTarget(Actor* apForActor, bool abHoldDefault);
    bool QFaceGenLoadPending() const;
};

class Actor : public TESObjectREFR {
public:
    uint8_t unk110[0x1F0];
    AIProcess* pCurrentProcess;

    SEX GetSex() const;
    void Reset3D(bool abReloadAll, uint32_t auiAdditionalFlags, bool abQueueReset, uint32_t auiExcludeFlags);
    void TurnOffHeadtracking();
};

namespace BSFaceGenUtils {
void AddBoneTint(TESObjectREFR* apRefObject, int aiRegion);
void HighlightHair(TESObjectREFR* apRefObject);
void RemoveHairHighlight(TESObjectREFR* apRefObject);
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

template <class Key, class Value>
struct BSTDefaultScatterTable;

template <class Key, class Value, class Table>
struct BSTHashMapTraits {
};

template <class Traits>
class BSTHashMapBase {
public:
    template <class OtherTraits>
    void CopyTo(BSTHashMapBase<OtherTraits>& arRhs) const;
    uint8_t unk00[0x30];
};

class BGSChargenUtils {
public:
    enum UndoType : int {
        kNone = 8
    };

    void PreLoadAllPresetTextures();
    void UnloadAllPresetTextures();
    void CopyToActor(Actor& arCopyTo);
    const NiPoint3& GetWeight() const;
    static bool ConvertWeightToTriangleCoord(NiPoint2& arkOutCoords, const NiPoint3& arkInWeight);
    static float GetBodyMorphOffsetFromTriangleCoord(NiPoint2& aTriCoord);
    uint32_t GetHairColorIndex() const;
    void SetHairColor(uint32_t auiIndex);
    uint32_t GetHeadPartIndex(BGSHeadPart::HeadPartType aeType) const;
    BGSHeadPart::HeadPartType GetHeadPartTypeFromFacialRegion(uint32_t auiRegionID) const;
    void SetFacialBoneRegionValue(uint32_t auiID, BGSCharacterMorph::Axis aeAxis, float afValue);
    void SetFacialBoneRegionSliderValue(uint32_t auiRegionID, BGSCharacterMorph::Axis aeAxis, float afValue);
    uint32_t GetFacialMorphPresetCount(uint32_t auiRegionID) const;
    const char* GetFacialMorphPresetName(uint32_t auiRegionID, uint32_t auiPresetIndex) const;
    float GetFacialMorphPresetValue(uint32_t auiRegionID, uint32_t& aruiActivePresetIndex) const;
    void SetFacialMorphPresetValue(uint32_t auiRegionID, uint32_t auiPresetIndex, float afValue);
    uint32_t GetSkinToneColorCount() const;
    BGSColorForm* GetSkinToneColor(uint32_t auiIndex) const;
    uint32_t GetSkinToneColorIndex() const;
    void SetSkinToneColorIndex(uint32_t auiIndex);
    uint32_t GetFacePartCustomizationEntryCount(uint32_t auiGroupIndex) const;
    const char* GetFacePartCustomizationEntryName(uint32_t auiGroupIndex, uint32_t auiEntryIndex) const;
    uint32_t GetFacePartCustomizationGroupIndexFromBoneRegion(uint32_t aRegionID) const;
    float GetFacePartCustomizationEntryValue(uint32_t auiGroupIndex, uint32_t auiEntryIndex) const;
    void SetFacePartCustomizationEntryValue(uint32_t auiGroupIndex, uint32_t auiEntryIndex, float afValue);
    uint32_t GetActiveFacePartCustomizationEntry(uint32_t aGroupIndex);
    uint32_t GetFaceExtraGroupCount() const;
    const char* GetFaceExtraGroupName(uint32_t aGroupIndex) const;
    uint32_t GetFaceExtraCount(uint32_t aGroupIndex) const;
    float GetFaceExtraIntensity(uint32_t aGroupIndex, uint32_t aEntryIndex, bool abIncludeTempDetail) const;
    void SetFaceExtraIntensity(uint32_t aGroupIndex, uint32_t aEntryIndex, float afIntensity, bool abTemporary);
    uint32_t GetFaceExtraColorCount(uint32_t aGroupIndex, uint32_t aEntryIndex) const;
    const char* GetFaceExtraName(uint32_t aGroupIndex, uint32_t aEntryIndex) const;
    uint32_t GetFaceExtraColorIndex(uint32_t aGroupIndex, uint32_t aEntryIndex) const;
    void SetFaceExtraColorIndex(uint32_t aGroupIndex, uint32_t aEntryIndex, uint32_t aColorIndex);
    void ClearFaceExtras();
    void RemoveTemporaryFaceExtra(uint32_t aCurrentGroupIndex);
    bool GetHasFaceExtrasApplied() const;
    void CreateUndoPoint(UndoType aeType, uint32_t auiTargetRegion);
    void Undo();
    void CreateSavePoint(UndoType aeType, uint32_t auiTargetRegion);
    void Load();
    const BGSCharacterMorph::Group* GetMorphGroupFromBoneRegion(uint32_t auiRegionID) const;

    BGSColorForm* GetHairColor(uint32_t auiIndex) const {
        return auiIndex < HairColorsA.size ? static_cast<BGSColorForm**>(HairColorsA.data)[auiIndex] : nullptr;
    }

    BGSHeadPart* GetHeadPart(BGSHeadPart::HeadPartType aeType, uint32_t auiIndex) const {
        return auiIndex < HeadPartsA[aeType].size ? static_cast<BGSHeadPart**>(HeadPartsA[aeType].data)[auiIndex] : nullptr;
    }

    __forceinline Actor& GetTargetActor() const { return rTargetActor; }

    uint8_t unk00[0x58];
    Actor& rTargetActor;
    TESNPC* pTargetNPC;
    TESNPC* pCacheNPC;
    const BSTArray<TESNPC*>* pCharacterPresetsA;
    BSTArray<BGSColorForm*> HairColorsA;
    const BSTArray<BGSTextureSet*>* pComplexionsA;
    BSTArray<BGSHeadPart*> HeadPartsA[10];
    uint8_t unk188[0x388];
    uint32_t uiLastCharacterPreset;
};

struct LooksInputRepeatHandler : public BSInputEventUser {
    void SetSculptMode(bool abVal);
    void SetFeatureMode(bool abVal);
    void SetBumpersRepeat(bool abVal);
    uint8_t unk10[0x38];
};

struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    uint32_t uiRefCount;
};

class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback() {}
    virtual void operator()(uint8_t aButtonIndex) = 0;
};

class LooksMenu;

namespace LooksMenuUtils {

class ExitConfirmCallback : public IMessageBoxCallback {
public:
    ExitConfirmCallback() : pChangesCanceled(nullptr) {}
    virtual ~ExitConfirmCallback();
    virtual void operator()(uint8_t aButtonIndex);

    bool* pChangesCanceled;
};

class ChangePresetConfirmCallback : public IMessageBoxCallback {
public:
    ChangePresetConfirmCallback(LooksMenu& arMenu, uint32_t aNewIndex) : rThisMenu(arMenu), NewPresetIndex(aNewIndex) {}
    virtual ~ChangePresetConfirmCallback();
    virtual void operator()(uint8_t aButtonIndex);

    LooksMenu& rThisMenu;
    uint32_t NewPresetIndex;
};

}

class MessageMenuManager {
public:
    void Create(
        const char* apHeaderText,
        const char* apBodyText,
        IMessageBoxCallback* apCallback,
        WARNING_TYPES aWarningContext,
        const char* apBtn1,
        const char* apBtn2,
        const char* apBtn3,
        const char* apBtn4,
        bool aEnsureUnique);
};

class TaskQueueInterface {
public:
    void QueueLooksMenuPick();
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

class BSGFxShaderFXTarget;
class LooksMenu : public GameMenuBase, public BSTEventSink<ChargenCharacterUpdateEvent> {
public:
    struct QueuedPresetIntensityChangeData {
        uint32_t uiRegion;
        float fIntensity;
    };

    struct QueuedSaveData {
        BGSChargenUtils::UndoType Type;
        uint32_t Region;
    };

    virtual void Call(const Scaleform::GFx::FunctionHandler::Params& aParams);

    void CommitCharacterPresetChange(uint32_t aNewPreset);

protected:
    bool ChangeHeadPart(BGSHeadPart::HeadPartType aeType, uint32_t aNewIndex);
    void ChangePresetIntensity(uint32_t auiRegionID, float afNewIntensity);
    void UpdateLookTarget();
    void ComputeWeightPoint(const NiPoint2& arCurrLoc);

public:
    BSInputEnableLayer* spInputLayer;
    LooksInputRepeatHandler InputRepeatHandler;
    BSGFxShaderFXTarget* pBracketExtents;
    uint8_t hFacePickMask[0x10];
    uint32_t uiCurrentRegionID;
    uint32_t uiLastRegionID;
    QueuedPresetIntensityChangeData QueuedPresetIntensityChange[2];
    BSTHashMapBase<BSTHashMapTraits<BGSHeadPart::HeadPartType, uint32_t, BSTDefaultScatterTable<BGSHeadPart::HeadPartType, uint32_t> > > QueuedHeadPartChange[2];
    uint32_t QueuedEyeColorChange[2];
    uint32_t QueuedHairColorChange[2];
    uint32_t QueuedSkinColorChange[2];
    QueuedSaveData QueuedSave;
    NiPointer<TESObjectREFR> spLookTarget;
    NiPointer<TESObjectREFR> spMirrorTarget;
    uint64_t LastFaceUpdateTime;
    float fLookAtOnGain;
    bool DirtyA[2];
    bool ChangesCanceled;
    bool QueueHeadtracking;
    bool MotionBlurActive;
    bool LeftMouseDrag;
    bool RightMouseDrag;
    NiPoint2 OldMousePosition;
};

extern SettingT<INISettingCollection> fLooksMenuLookAtHeadOnGain;

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern MessageMenuManager* BSTSingletonSDMBase_pinstanceS_MessageMenuManager;
extern BSFixedString FixedStrings_strBodyMorphOffset;
extern bool EyeTrackingService_bLookAtCamera;
extern TESObjectREFR* LooksMenuUtils_pTarget1;
extern TESObjectREFR* LooksMenuUtils_pTarget2;
extern TESObjectREFR* LooksMenuUtils_pSwapTarget;
extern BGSChargenUtils* LooksMenuUtils_pChargenUtils[2];
extern int32_t LooksMenuUtils_EditMode;
extern float LooksMenuUtils_HeadTrackYaw;
extern float LooksMenuUtils_HeadTrackPitch;
extern bool LooksMenuUtils_HairHighlit;
extern uint32_t LooksMenu_uiSelectedCharacter;
extern uint32_t LooksMenuUtils_eType;
extern uint32_t LooksMenuUtils_eLastType;
extern BSFixedString DoNotInterruptSC;
extern BSFixedString BodyCameraRotationSC;
extern BSFixedString strLookAtGainC;
extern LooksMenuEventHelper* BSTSingletonSDMBase_pinstanceS_LooksMenuEventHelper;
extern Actor* pPlayer_2;
extern TaskQueueInterface* TaskQueueInterface_pInstance;

TESIdleForm* AnimationSystemUtils_GetFemaleToMirrorFrontIdle();
TESIdleForm* AnimationSystemUtils_GetMaleToMirrorFrontIdle();
TESIdleForm* AnimationSystemUtils_GetFemaleFrontBodyMenuIdle();
TESIdleForm* AnimationSystemUtils_GetMaleFrontBodyMenuIdle();
TESIdleForm* AnimationSystemUtils_GetSurgeryMenuBodyCamStartIdle();
TESIdleForm* AnimationSystemUtils_GetSurgeryMenuBodyCamEndIdle();

class AddListEntryFunctor {
public:
    __forceinline AddListEntryFunctor(LooksMenu* apMenu, Scaleform::GFx::Value& arNewItemObj, Scaleform::GFx::Value& arTempVal, Scaleform::GFx::Value& arList)
        : pMenu(apMenu), rNewItemObj(arNewItemObj), rTempVal(arTempVal), rList(arList) {}

    LooksMenu* pMenu;
    Scaleform::GFx::Value& rNewItemObj;
    Scaleform::GFx::Value& rTempVal;
    Scaleform::GFx::Value& rList;
};

__declspec(noalias) void LooksMenu_lambda_67582782_operator_call(const AddListEntryFunctor* apSelf, const char* apText, bool aApplied);

// src: PC_PDB_2019 0x140b3f2c0
void LooksMenu::Call(const Scaleform::GFx::FunctionHandler::Params& aParams) {
    const int32_t funcID = static_cast<int32_t>(reinterpret_cast<intptr_t>(aParams.pUserData));
    AIProcess* pProcess = LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetTargetActor().pCurrentProcess;
    const bool faceGenLoadPending = pProcess->QFaceGenLoadPending();

    switch (funcID) {
    case 0: {
        bool bdoNotInterrupt = false;
        pPlayer_2->AnimGraphHolder.GetAnimationVariableBool(DoNotInterruptSC, bdoNotInterrupt);
        if (!faceGenLoadPending && !bdoNotInterrupt) {
            void* pMem = AllocateDefaultAlignedBytes(sizeof(LooksMenuUtils::ExitConfirmCallback));
            LooksMenuUtils::ExitConfirmCallback* pCallback = pMem ? new (pMem) LooksMenuUtils::ExitConfirmCallback() : nullptr;
            BSTSingletonSDMBase_pinstanceS_MessageMenuManager->Create("", "$Confirm character", pCallback, static_cast<WARNING_TYPES>(0x1A), "$OK", "$CANCEL", nullptr, nullptr, false);
            aParams.pRetVal->SetBoolean(true);
        } else {
            aParams.pRetVal->SetBoolean(false);
        }
        break;
    }
    case 1: {
        if (LooksMenuUtils_pChargenUtils[0] != nullptr && LooksMenuUtils_pChargenUtils[1] != nullptr) {
            bool bdoNotInterrupt = false;
            pPlayer_2->AnimGraphHolder.GetAnimationVariableBool(DoNotInterruptSC, bdoNotInterrupt);
            LooksMenuUtils_HeadTrackYaw = 0.0f;
            LooksMenuUtils_HeadTrackPitch = 0.0f;
            UpdateLookTarget();
            if (!faceGenLoadPending && !bdoNotInterrupt) {
                uint32_t prevChar = LooksMenu_uiSelectedCharacter;
                if (LooksMenuUtils_pChargenUtils[prevChar] != nullptr && LooksMenuUtils_pChargenUtils[prevChar]->GetTargetActor().pCurrentProcess != nullptr) {
                    LooksMenuUtils_pChargenUtils[prevChar]->GetTargetActor().pCurrentProcess->ClearProcedureHeadTrackTarget(&LooksMenuUtils_pChargenUtils[prevChar]->GetTargetActor(), false);
                    LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetTargetActor().AnimGraphHolder.SetGraphVariable(strLookAtGainC, fLookAtOnGain);
                    prevChar = LooksMenu_uiSelectedCharacter;
                }
                LooksMenu_uiSelectedCharacter = (prevChar == 0) ? 1u : 0u;
                if (LooksMenuUtils_pChargenUtils[0] != nullptr && LooksMenuUtils_pChargenUtils[0]->GetTargetActor().pCurrentProcess != nullptr) {
                    TESIdleForm* pIdle = (LooksMenu_uiSelectedCharacter == 0) ? AnimationSystemUtils_GetMaleToMirrorFrontIdle() : AnimationSystemUtils_GetFemaleToMirrorFrontIdle();
                    LooksMenuUtils_pChargenUtils[0]->GetTargetActor().pCurrentProcess->SetupSpecialIdle(*pPlayer_2, static_cast<DEFAULT_OBJECT>(0x35), pIdle, false, nullptr);
                    LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetTargetActor().AnimGraphHolder.GetAnimationVariableFloat(strLookAtGainC, fLookAtOnGain);
                    LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetTargetActor().AnimGraphHolder.SetGraphVariable(strLookAtGainC, fLooksMenuLookAtHeadOnGain.uValue.f);
                }
                MenuObj.SetMember("currentActor", Scaleform::GFx::Value(LooksMenu_uiSelectedCharacter));
                MenuObj.SetMember("isFemale", Scaleform::GFx::Value(LooksMenu_uiSelectedCharacter == 1));
                uint32_t presetCount = LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->pCharacterPresetsA ? LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->pCharacterPresetsA->size : 0;
                MenuObj.SetMember("characterPresetCount", Scaleform::GFx::Value(presetCount));
                if (spLookTarget.m_pObject != nullptr && LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter] != nullptr && LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetTargetActor().pCurrentProcess != nullptr) {
                    LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetTargetActor().pCurrentProcess->SetProcedureHeadTrackTarget(&LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetTargetActor(), spLookTarget.m_pObject);
                }
                if (LooksMenuUtils_pChargenUtils[prevChar]->GetTargetActor().pCurrentProcess != nullptr) {
                    LooksMenuUtils_pChargenUtils[prevChar]->GetTargetActor().pCurrentProcess->SetProcedureHeadTrackTarget(&LooksMenuUtils_pChargenUtils[prevChar]->GetTargetActor(), spMirrorTarget.m_pObject);
                }
                Scaleform::GFx::Value dirty;
                MenuObj.GetMember("dirty", &dirty);
                DirtyA[prevChar] = dirty.GetBool();
                MenuObj.SetMember("dirty", Scaleform::GFx::Value(DirtyA[LooksMenu_uiSelectedCharacter]));
                LooksMenuUtils_pChargenUtils[prevChar]->UnloadAllPresetTextures();
                LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->PreLoadAllPresetTextures();
                if (LooksMenu_uiSelectedCharacter == 1 && LooksMenuUtils_pSwapTarget != nullptr) {
                    Actor* pSpouse = LooksMenuUtils_pSwapTarget->AsActor();
                    if (pSpouse != nullptr && LooksMenuUtils_pChargenUtils[0] != nullptr && LooksMenuUtils_pChargenUtils[1] != nullptr) {
                        LooksMenuUtils_pChargenUtils[0]->CopyToActor(*pSpouse);
                        NiPoint2 weight2;
                        BGSChargenUtils::ConvertWeightToTriangleCoord(weight2, LooksMenuUtils_pChargenUtils[0]->GetWeight());
                        float morphOffset = BGSChargenUtils::GetBodyMorphOffsetFromTriangleCoord(weight2);
                        pSpouse->AnimGraphHolder.SetGraphVariable(FixedStrings_strBodyMorphOffset, morphOffset);
                        pSpouse->Reset3D(true, 0, true, 0);
                    }
                }
            }
        }
        break;
    }
    case 2: {
        if (!faceGenLoadPending) {
            BGSChargenUtils* pChargen = LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter];
            uint32_t presetCount = pChargen->pCharacterPresetsA ? pChargen->pCharacterPresetsA->size : 0;
            uint32_t newPreset = pChargen->uiLastCharacterPreset;
            uint32_t oldPreset = newPreset;
            if (aParams.pArgs[0].GetBool()) {
                if (newPreset != 0) {
                    --newPreset;
                } else {
                    newPreset = presetCount - 1;
                }
            } else {
                if (newPreset < presetCount - 1) {
                    ++newPreset;
                } else {
                    newPreset = 0;
                }
            }
            if (oldPreset != newPreset) {
                Scaleform::GFx::Value dirty;
                MenuObj.GetMember("dirty", &dirty);
                if (dirty.GetBool()) {
                    void* pMem = AllocateDefaultAlignedBytes(sizeof(LooksMenuUtils::ChangePresetConfirmCallback));
                    LooksMenuUtils::ChangePresetConfirmCallback* pCallback = pMem ? new (pMem) LooksMenuUtils::ChangePresetConfirmCallback(*this, newPreset) : nullptr;
                    BSTSingletonSDMBase_pinstanceS_MessageMenuManager->Create("", "$Confirm change preset", pCallback, static_cast<WARNING_TYPES>(0x1A), "$OK", "$CANCEL", nullptr, nullptr, false);
                } else {
                    CommitCharacterPresetChange(newPreset);
                }
            }
        }
        break;
    }
    case 9: {
        aParams.pRetVal->SetUInt(LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->uiLastCharacterPreset);
        break;
    }
    case 3: {
        TESObjectREFR* pRef = (LooksMenu_uiSelectedCharacter == 0) ? LooksMenuUtils_pTarget1 : LooksMenuUtils_pTarget2;
        BSFaceGenUtils::AddBoneTint(pRef, aParams.pArgs[0].GetInt());
        break;
    }
    case 4: {
        TESObjectREFR* pRef = (LooksMenu_uiSelectedCharacter == 0) ? LooksMenuUtils_pTarget1 : LooksMenuUtils_pTarget2;
        BSFaceGenUtils::AddBoneTint(pRef, 0x7FFFFFFF);
        break;
    }
    case 5: {
        LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->SetFacialBoneRegionValue(
            aParams.pArgs[0].GetUInt(),
            static_cast<BGSCharacterMorph::Axis>(aParams.pArgs[1].GetInt()),
            static_cast<float>(aParams.pArgs[2].GetNumber()));
        break;
    }
    case 6: {
        LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->SetFacialBoneRegionSliderValue(
            aParams.pArgs[0].GetUInt(),
            static_cast<BGSCharacterMorph::Axis>(aParams.pArgs[1].GetInt()),
            static_cast<float>(aParams.pArgs[2].GetNumber()));
        break;
    }
    case 7: {
        uint32_t groupIndex = LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetFacePartCustomizationGroupIndexFromBoneRegion(uiCurrentRegionID);
        if (groupIndex != 0xFFFFFFFFu) {
            for (uint32_t i = 0; i < LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetFacePartCustomizationEntryCount(groupIndex); ++i) {
                float val = (i == aParams.pArgs[1].GetUInt()) ? 1.0f : 0.0f;
                LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->SetFacePartCustomizationEntryValue(groupIndex, i, val);
            }
        }
        LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->SetFacialMorphPresetValue(aParams.pArgs[0].GetUInt(), aParams.pArgs[1].GetUInt(), 1.0f);
        break;
    }
    case 8: {
        ChangePresetIntensity(uiCurrentRegionID, static_cast<float>(aParams.pArgs[0].GetNumber()));
        break;
    }
    case 15:
    case 16: {
        BGSHeadPart::HeadPartType partType = (funcID == 16) ? BGSHeadPart::kHair : BGSHeadPart::kFacialHair;
        aParams.pRetVal->SetBoolean(ChangeHeadPart(partType, aParams.pArgs[0].GetUInt()));
        break;
    }
    case 17: {
        uint32_t curIdx = LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetHairColorIndex();
        uint32_t newIdx = aParams.pArgs[0].GetUInt();
        if (curIdx != 0xFFFFFFFFu) {
            if (newIdx != curIdx) {
                uint32_t slot = (QueuedSave.Type != BGSChargenUtils::kNone) ? 1u : 0u;
                if (!faceGenLoadPending && slot == 0) {
                    LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->SetHairColor(newIdx);
                } else {
                    QueuedHairColorChange[slot] = newIdx;
                }
            }
            aParams.pRetVal->SetBoolean(newIdx != curIdx);
        }
        break;
    }
    case 18: {
        bool isEyes = (LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetHeadPartTypeFromFacialRegion(uiCurrentRegionID) == BGSHeadPart::kEyes);
        if (LooksMenuUtils_eType != 3 && !isEyes) {
            uint32_t curIdx = LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetSkinToneColorIndex();
            uint32_t newIdx = aParams.pArgs[0].GetUInt();
            if (newIdx != curIdx) {
                uint32_t slot = (QueuedSave.Type != BGSChargenUtils::kNone) ? 1u : 0u;
                if (!faceGenLoadPending && slot == 0) {
                    LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->SetSkinToneColorIndex(newIdx);
                } else {
                    QueuedSkinColorChange[slot] = newIdx;
                }
            }
            aParams.pRetVal->SetBoolean(newIdx != curIdx);
        } else {
            uint32_t newIdx = aParams.pArgs[0].GetUInt();
            uint32_t slot = (QueuedSave.Type != BGSChargenUtils::kNone) ? 1u : 0u;
            if (!faceGenLoadPending && slot == 0) {
                aParams.pRetVal->SetBoolean(ChangeHeadPart(BGSHeadPart::kEyes, newIdx));
            } else {
                QueuedEyeColorChange[slot] = newIdx;
            }
        }
        break;
    }
    case 10: {
        BSTSingletonSDMBase_pinstanceS_LooksMenuEventHelper->SendEvent(LooksMenuEvent::kStartBodyEdit);
        if (LooksMenuUtils_EditMode == 0) {
            if (LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter] != nullptr && LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetTargetActor().pCurrentProcess != nullptr) {
                LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetTargetActor().pCurrentProcess->ClearProcedureHeadTrackTarget(&LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetTargetActor(), true);
                LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetTargetActor().TurnOffHeadtracking();
            }
        }
        EyeTrackingService_bLookAtCamera = false;
        LooksMenuUtils_HeadTrackYaw = 0.0f;
        LooksMenuUtils_HeadTrackPitch = 0.0f;
        UpdateLookTarget();
        LooksMenuUtils_pTarget1->AsActor()->AnimGraphHolder.SetGraphVariable(BodyCameraRotationSC, 0.5f);
        bool bdontInterrupt = false;
        pPlayer_2->AnimGraphHolder.GetAnimationVariableBool(DoNotInterruptSC, bdontInterrupt);
        TESIdleForm* pIdle = nullptr;
        if (!bdontInterrupt && pPlayer_2->pCurrentProcess != nullptr) {
            switch (LooksMenuUtils_EditMode) {
            case 0:
            case 1:
                pIdle = (LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetTargetActor().GetSex() == SEX_MALE) ? AnimationSystemUtils_GetMaleFrontBodyMenuIdle() : AnimationSystemUtils_GetFemaleFrontBodyMenuIdle();
                break;
            case 3:
                pIdle = AnimationSystemUtils_GetSurgeryMenuBodyCamStartIdle();
                break;
            }
            if (pIdle != nullptr) {
                pPlayer_2->pCurrentProcess->SetupSpecialIdle(*pPlayer_2, static_cast<DEFAULT_OBJECT>(0x35), pIdle, true, nullptr);
                NiPoint2 currLoc;
                BGSChargenUtils::ConvertWeightToTriangleCoord(currLoc, LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetWeight());
                Scaleform::GFx::Value args[2] = {
                    Scaleform::GFx::Value(static_cast<double>(currLoc.x)),
                    Scaleform::GFx::Value(static_cast<double>(currLoc.y))
                };
                MenuObj.Invoke("SetWeightPoint", nullptr, args, 2);
            }
        }
        aParams.pRetVal->SetBoolean(pIdle != nullptr);
        break;
    }
    case 11: {
        BSTSingletonSDMBase_pinstanceS_LooksMenuEventHelper->SendEvent(LooksMenuEvent::kEndBodyEdit);
        if (LooksMenuUtils_EditMode == 0) {
            QueueHeadtracking = true;
        }
        bool bdontInterrupt = false;
        pPlayer_2->AnimGraphHolder.GetAnimationVariableBool(DoNotInterruptSC, bdontInterrupt);
        TESIdleForm* pIdle = nullptr;
        if (!bdontInterrupt && pPlayer_2->pCurrentProcess != nullptr) {
            switch (LooksMenuUtils_EditMode) {
            case 0:
            case 1:
                pIdle = (LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetTargetActor().GetSex() == SEX_MALE) ? AnimationSystemUtils_GetMaleToMirrorFrontIdle() : AnimationSystemUtils_GetFemaleToMirrorFrontIdle();
                break;
            case 3:
                pIdle = AnimationSystemUtils_GetSurgeryMenuBodyCamEndIdle();
                break;
            }
            if (pIdle != nullptr) {
                pPlayer_2->pCurrentProcess->SetupSpecialIdle(*pPlayer_2, static_cast<DEFAULT_OBJECT>(0x35), pIdle, true, nullptr);
            }
            aParams.pRetVal->SetBoolean(true);
        } else {
            aParams.pRetVal->SetBoolean(false);
        }
        aParams.pRetVal->SetBoolean(pIdle != nullptr);
        break;
    }
    case 12: {
        InputRepeatHandler.SetSculptMode(aParams.pArgs[0].GetBool());
        break;
    }
    case 13: {
        InputRepeatHandler.SetFeatureMode(aParams.pArgs[0].GetBool());
        break;
    }
    case 14: {
        InputRepeatHandler.SetBumpersRepeat(aParams.pArgs[0].GetBool());
        break;
    }
    case 19: {
        switch (aParams.pArgs[0].GetInt()) {
        case 0:
            aParams.pRetVal->SetUInt(LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->HeadPartsA[BGSHeadPart::kHair].size);
            break;
        case 2:
            aParams.pRetVal->SetUInt(LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->HeadPartsA[BGSHeadPart::kFacialHair].size);
            break;
        case 1:
            aParams.pRetVal->SetUInt(LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->HairColorsA.size);
            break;
        case 5: {
            bool isEyes = (LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetHeadPartTypeFromFacialRegion(uiCurrentRegionID) == BGSHeadPart::kEyes);
            if (LooksMenuUtils_eType != 3 && !isEyes) {
                aParams.pRetVal->SetUInt(LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetSkinToneColorCount());
            } else {
                aParams.pRetVal->SetUInt(LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->HeadPartsA[BGSHeadPart::kEyes].size);
            }
            break;
        }
        case 3:
            aParams.pRetVal->SetUInt(LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->HeadPartsA[BGSHeadPart::kEyes].size);
            break;
        case 4: {
            uint32_t groupIdx = aParams.pArgs[1].GetUInt();
            aParams.pRetVal->SetUInt(
                (groupIdx == 0xFFFFFFFFu)
                    ? LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetFaceExtraGroupCount()
                    : LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetFaceExtraCount(groupIdx));
            break;
        }
        }
        break;
    }
    case 20: {
        switch (aParams.pArgs[0].GetUInt()) {
        case 0:
            aParams.pRetVal->SetUInt(LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetHeadPartIndex(BGSHeadPart::kHair));
            break;
        case 1: {
            uint32_t idx = LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetHairColorIndex();
            uint32_t maxIdx = LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->HairColorsA.size - 1;
            if (idx > maxIdx) {
                idx = maxIdx;
            }
            aParams.pRetVal->SetUInt(idx);
            break;
        }
        case 2:
            aParams.pRetVal->SetUInt(LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetHeadPartIndex(BGSHeadPart::kFacialHair));
            break;
        case 3:
            aParams.pRetVal->SetUInt(LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetHeadPartIndex(BGSHeadPart::kEyes));
            break;
        case 5: {
            bool isEyes = (LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetHeadPartTypeFromFacialRegion(uiCurrentRegionID) == BGSHeadPart::kEyes);
            if (LooksMenuUtils_eType != 3 && !isEyes) {
                aParams.pRetVal->SetUInt(LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetSkinToneColorIndex());
            } else {
                aParams.pRetVal->SetUInt(LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetHeadPartIndex(BGSHeadPart::kEyes));
            }
            break;
        }
        }
        break;
    }
    case 21: {
        if (BSTSingletonSDMBase_pinstanceS_LooksMenuEventHelper != nullptr) {
            BSTSingletonSDMBase_pinstanceS_LooksMenuEventHelper->SendEvent(static_cast<LooksMenuEvent::EventType>(aParams.pArgs[0].GetInt()));
        }
        break;
    }
    case 22: {
        if (static_cast<uint32_t>(LooksMenuUtils_EditMode) <= 2) {
            if (aParams.pArgs[0].GetBool()) {
                TESObjectREFR* pRef = (LooksMenu_uiSelectedCharacter == 0) ? LooksMenuUtils_pTarget1 : LooksMenuUtils_pTarget2;
                BSFaceGenUtils::AddBoneTint(pRef, 0x7FFFFFFF);
                BSFaceGenUtils::HighlightHair(&LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetTargetActor());
                LooksMenuUtils_HairHighlit = true;
            } else {
                BSFaceGenUtils::RemoveHairHighlight(&LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetTargetActor());
                LooksMenuUtils_HairHighlit = false;
            }
        }
        break;
    }
    case 23: {
        BGSChargenUtils::UndoType undoType = static_cast<BGSChargenUtils::UndoType>(aParams.pArgs[0].GetInt());
        uint32_t targetRegion = 0xFFFFFFFFu;
        if (aParams.ArgCount > 1) {
            targetRegion = aParams.pArgs[1].GetUInt();
        }
        if (undoType == ::BGSChargenUtils::UNDO_MORPHS) {
            if (LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetFacePartCustomizationGroupIndexFromBoneRegion(uiCurrentRegionID) != 0xFFFFFFFFu) {
                undoType = static_cast<BGSChargenUtils::UndoType>(5);
            }
        }
        LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->CreateUndoPoint(undoType, targetRegion);
        LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->CreateSavePoint(undoType, targetRegion);
        break;
    }
    case 24: {
        LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->Undo();
        break;
    }
    case 25: {
        BGSChargenUtils::UndoType undoType = static_cast<BGSChargenUtils::UndoType>(aParams.pArgs[0].GetInt());
        uint32_t targetRegion = 0xFFFFFFFFu;
        if (aParams.ArgCount > 1) {
            targetRegion = aParams.pArgs[1].GetUInt();
        }
        if (LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetTargetActor().pCurrentProcess->QFaceGenLoadPending()) {
            if (QueuedSave.Type != BGSChargenUtils::kNone) {
                QueuedPresetIntensityChange[0] = QueuedPresetIntensityChange[1];
                QueuedHeadPartChange[1].CopyTo(QueuedHeadPartChange[0]);
                QueuedEyeColorChange[0] = QueuedEyeColorChange[1];
                QueuedHairColorChange[0] = QueuedHairColorChange[1];
                QueuedSkinColorChange[0] = QueuedSkinColorChange[1];
            } else {
                QueuedSave.Type = undoType;
                QueuedSave.Region = targetRegion;
                QueuedPresetIntensityChange[1] = QueuedPresetIntensityChange[0];
                QueuedHeadPartChange[0].CopyTo(QueuedHeadPartChange[1]);
                QueuedEyeColorChange[1] = QueuedEyeColorChange[0];
                QueuedHairColorChange[1] = QueuedHairColorChange[0];
                QueuedSkinColorChange[1] = QueuedSkinColorChange[0];
            }
        } else {
            LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->CreateSavePoint(undoType, targetRegion);
        }
        break;
    }
    case 26: {
        if (QueuedSave.Type == BGSChargenUtils::kNone) {
            LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->Load();
        }
        QueuedSave.Type = BGSChargenUtils::kNone;
        break;
    }
    case 27: {
        uint32_t groupIdx = aParams.pArgs[0].GetUInt();
        uint32_t entryIdx = aParams.pArgs[1].GetUInt();
        bool includeTemp = false;
        if (aParams.ArgCount == 3) {
            includeTemp = aParams.pArgs[2].GetBool();
        }
        aParams.pRetVal->SetNumber(LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetFaceExtraIntensity(
            groupIdx,
            entryIdx,
            includeTemp));
        break;
    }
    case 28: {
        float intensity = static_cast<float>(aParams.pArgs[2].GetNumber());
        bool temporary = (aParams.ArgCount == 4) ? aParams.pArgs[3].GetBool() : false;
        LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->SetFaceExtraIntensity(
            aParams.pArgs[0].GetUInt(),
            aParams.pArgs[1].GetUInt(),
            intensity,
            temporary);
        break;
    }
    case 29: {
        aParams.pRetVal->SetNumber(LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetFaceExtraColorCount(
            aParams.pArgs[0].GetUInt(),
            aParams.pArgs[1].GetUInt()));
        break;
    }
    case 30: {
        aParams.pRetVal->SetUInt(LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetFaceExtraColorIndex(
            aParams.pArgs[0].GetUInt(),
            aParams.pArgs[1].GetUInt()));
        break;
    }
    case 31: {
        LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->SetFaceExtraColorIndex(
            aParams.pArgs[0].GetUInt(),
            aParams.pArgs[1].GetUInt(),
            aParams.pArgs[2].GetUInt());
        break;
    }
    case 32: {
        LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->ClearFaceExtras();
        break;
    }
    case 33: {
        LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->RemoveTemporaryFaceExtra(aParams.pArgs[0].GetUInt());
        break;
    }
    case 34: {
        aParams.pRetVal->SetBoolean(LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetHasFaceExtrasApplied());
        break;
    }
    case 35: {
        uint32_t selectedIndex = 0xFFFFFFFFu;
        int32_t featureType = aParams.pArgs[1].GetInt();
        Scaleform::GFx::Value newItemObj;
        Scaleform::GFx::Value tempVal;
        AddListEntryFunctor addListEntry(this, newItemObj, tempVal, aParams.pArgs[0]);
        aParams.pArgs[0].ClearElements();
        switch (featureType) {
        case 0: {
            uint32_t count = LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->HeadPartsA[BGSHeadPart::kHair].size;
            selectedIndex = LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetHeadPartIndex(BGSHeadPart::kHair);
            for (uint32_t i = 0; i < count; ++i) {
                BGSHeadPart* pPart = LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetHeadPart(BGSHeadPart::kHair, i);
                LooksMenu_lambda_67582782_operator_call(&addListEntry, pPart->GetFullName(), i == selectedIndex);
            }
            break;
        }
        case 1: {
            uint32_t count = LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->HairColorsA.size;
            selectedIndex = LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetHairColorIndex();
            for (uint32_t i = 0; i < count; ++i) {
                BGSColorForm* pColor = LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetHairColor(i);
                LooksMenu_lambda_67582782_operator_call(&addListEntry, pColor->GetFullName(), i == selectedIndex);
            }
            break;
        }
        case 2: {
            uint32_t count = LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->HeadPartsA[BGSHeadPart::kFacialHair].size;
            selectedIndex = LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetHeadPartIndex(BGSHeadPart::kFacialHair);
            for (uint32_t i = 0; i < count; ++i) {
                BGSHeadPart* pPart = LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetHeadPart(BGSHeadPart::kFacialHair, i);
                const char* pName = pPart ? pPart->GetFullName() : "$None";
                LooksMenu_lambda_67582782_operator_call(&addListEntry, pName, i == selectedIndex);
            }
            break;
        }
        case 3: {
            uint32_t count = LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->HeadPartsA[BGSHeadPart::kEyes].size;
            selectedIndex = LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetHeadPartIndex(BGSHeadPart::kEyes);
            for (uint32_t i = 0; i < count; ++i) {
                BGSHeadPart* pPart = LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetHeadPart(BGSHeadPart::kEyes, i);
                LooksMenu_lambda_67582782_operator_call(&addListEntry, pPart->GetFullName(), i == selectedIndex);
            }
            break;
        }
        case 4: {
            uint32_t groupIdx = aParams.pArgs[2].GetUInt();
            if (groupIdx == 0xFFFFFFFFu) {
                uint32_t count = LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetFaceExtraGroupCount();
                for (uint32_t i = 0; i < count; ++i) {
                    LooksMenu_lambda_67582782_operator_call(&addListEntry, LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetFaceExtraGroupName(i), false);
                }
            } else {
                uint32_t count = LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetFaceExtraCount(groupIdx);
                for (uint32_t i = 0; i < count; ++i) {
                    bool applied = LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetFaceExtraIntensity(groupIdx, i, false) > 0.0f;
                    LooksMenu_lambda_67582782_operator_call(&addListEntry, LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetFaceExtraName(groupIdx, i), applied);
                }
            }
            break;
        }
        case 5: {
            uint32_t count = LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetSkinToneColorCount();
            selectedIndex = LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetSkinToneColorIndex();
            for (uint32_t i = 0; i < count; ++i) {
                BGSColorForm* pColor = LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetSkinToneColor(i);
                bool applied = (i == selectedIndex);
                LooksMenu_lambda_67582782_operator_call(&addListEntry, pColor->GetFullName(), applied);
            }
            break;
        }
        case 6: {
            uint32_t regionID = (aParams.ArgCount == 3) ? aParams.pArgs[2].GetUInt() : 0xFFFFFFFFu;
            if (regionID < 0xFFFFFFFFu) {
                if (LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetMorphGroupFromBoneRegion(regionID) != nullptr) {
                    uint32_t count = LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetFacialMorphPresetCount(regionID);
                    LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetFacialMorphPresetValue(regionID, selectedIndex);
                    for (uint32_t i = 0; i < count; ++i) {
                        const char* pName = LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetFacialMorphPresetName(regionID, i);
                        LooksMenu_lambda_67582782_operator_call(&addListEntry, pName ? pName : "$Default", i == selectedIndex);
                    }
                } else {
                    uint32_t groupIdx = LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetFacePartCustomizationGroupIndexFromBoneRegion(regionID);
                    if (groupIdx < 0xFFFFFFFFu) {
                        uint32_t count = LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetFacePartCustomizationEntryCount(groupIdx);
                        selectedIndex = LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetActiveFacePartCustomizationEntry(groupIdx);
                        for (uint32_t i = 0; i < count; ++i) {
                            if (selectedIndex == 0xFFFFFFFFu) {
                                if (LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetFacePartCustomizationEntryValue(groupIdx, i) > 0.0f) {
                                    selectedIndex = i;
                                }
                            }
                            bool applied = (i == selectedIndex);
                            LooksMenu_lambda_67582782_operator_call(&addListEntry, LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetFacePartCustomizationEntryName(groupIdx, i), applied);
                        }
                    }
                }
            }
            break;
        }
        }
        aParams.pRetVal->SetUInt(selectedIndex);
        break;
    }
    case 36: {
        aParams.pRetVal->SetString(LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetFaceExtraGroupName(aParams.pArgs[0].GetUInt()));
        break;
    }
    case 37: {
        TESObjectREFR* pRef = (LooksMenu_uiSelectedCharacter == 0) ? LooksMenuUtils_pTarget1 : LooksMenuUtils_pTarget2;
        BSFaceGenUtils::AddBoneTint(pRef, 0x7FFFFFFF);
        LooksMenuUtils_eLastType = 0;
        uiLastRegionID = 0xFFFFFFFFu;
        TaskQueueInterface_pInstance->QueueLooksMenuPick();
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->TutorialSource.Notify(TutorialEvent(BSFixedString("LooksMenuFaceModeEntered"), nullptr));
        break;
    }
    case 38: {
        NiPoint2 curLoc(
            static_cast<float>(aParams.pArgs[0].GetNumber()),
            static_cast<float>(aParams.pArgs[1].GetNumber()));
        ComputeWeightPoint(curLoc);
        break;
    }
    }
}
}   // namespace ns_LooksMenu_Call

// @f4 0x140b41440  game/interface/menus/LooksMenu.cpp:2205
namespace ns_LooksMenu_AddControl {
namespace Scaleform {
namespace GFx {
class Movie;

class Value {
public:
    Value() : objectInterface(0), type(Undefined) {}
    Value(const char* str) : objectInterface(0), type(String) { data.string = str; }
    Value(unsigned int number) : objectInterface(0), type(UInt) { data.number = number; }
    ~Value() {
        if (IsManaged()) {
            objectInterface->ObjectRelease(this, data.object);
            objectInterface = 0;
        }
        type = Undefined;
    }

    bool SetMember(const char* name, const Value& value) {
        return objectInterface->SetMember(data.object, name, value, (type & TypeMask) == DisplayObject);
    }
    bool PushBack(const Value& value) { return objectInterface->PushBack(data.object, value); }

private:
    bool IsManaged() const { return (type & Managed) != 0; }
    enum { Undefined = 0, UInt = 4, String = 6, DisplayObject = 10, Managed = 0x40, TypeMask = 0x8F };
    class ObjectInterface {
    public:
        bool SetMember(void*, const char*, const Value&, bool);
        bool PushBack(void*, const Value&);
        void ObjectRelease(Value*, void*);
    };
    ObjectInterface* objectInterface;
    unsigned int type;
    union {
        unsigned int number;
        const char* string;
        void* object;
    } data;
    void* auxiliaryData;
};
static_assert(sizeof(Value) == 0x20, "GFx value layout");

void Scaleform_GFx_Movie_CreateObject(Movie* movie, Value* result, const char* className = 0, const Value* args = 0,
                   unsigned int argCount = 0);
}
}

class IMenu {
protected:
    unsigned char menuState[0x40];
    Scaleform::GFx::Movie* movie;
};

class LooksMenu : public IMenu {
protected:
    void AddControl(Scaleform::GFx::Value& controls, const char* text, unsigned int changeType);
};

// src: PC_PDB_2019 0x140b41440
void LooksMenu::AddControl(Scaleform::GFx::Value& entryList, const char* pLabel, unsigned int uiChangeType) {
    Scaleform::GFx::Value obj;
    Scaleform::GFx::Scaleform_GFx_Movie_CreateObject(movie, &obj);
    obj.SetMember("text", Scaleform::GFx::Value(pLabel));
    obj.SetMember("changeType", Scaleform::GFx::Value(uiChangeType));
    entryList.PushBack(obj);
}
}   // namespace ns_LooksMenu_AddControl

// @f4 0x140b41580  game/interface/menus/LooksMenu.cpp:2226
namespace ns_LooksMenu_InitializeBoneRegions {
namespace Scaleform {
namespace GFx {
class Movie;

class Value {
public:
    Value() : pObjectInterface(nullptr), Type(VT_Undefined) {}
    Value(bool value) : pObjectInterface(nullptr), Type(VT_Boolean) { mValue.boolean = value; }
    Value(unsigned value) : pObjectInterface(nullptr), Type(VT_UInt) { mValue.uint = value; }
    Value(double value) : pObjectInterface(nullptr), Type(VT_Number) { mValue.number = value; }
    Value(const char* value) : pObjectInterface(nullptr), Type(VT_String) { mValue.string = value; }
    ~Value()
    {
        if (IsManagedValue()) {
            pObjectInterface->ObjectRelease(this, mValue.object);
            pObjectInterface = nullptr;
        }
        Type = VT_Undefined;
    }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.object, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.object, name, value, IsDisplayObject());
    }
    bool RemoveElements(unsigned index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.object, index, count);
    }
    bool PushBack(const Value& value) { return pObjectInterface->PushBack(mValue.object, value); }

private:
    enum ValueType : unsigned {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTF_Managed = 0x40,
        VTF_TypeMask = 0x8f
    };
    class ObjectInterface {
    public:
        bool GetMember(void* object, const char* name, Value* value, bool displayObject) const;
        bool SetMember(void* object, const char* name, const Value& value, bool displayObject);
        bool RemoveElements(void* object, unsigned index, int count);
        bool PushBack(void* object, const Value& value);
        void ObjectRelease(Value* value, void* object);
    };

    bool IsManagedValue() const { return (Type & VTF_Managed) != 0; }
    bool IsDisplayObject() const { return (Type & VTF_TypeMask) == VT_DisplayObject; }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    union ValueUnion {
        bool boolean;
        unsigned uint;
        double number;
        const char* string;
        void* object;
    } mValue;
    uint64_t DataAux;
};

class Movie {
public:
    void CreateObject(Value* value, const char* className = nullptr, const Value* args = nullptr, unsigned count = 0);
    void CreateArray(Value* value);
};
}
}

extern "C" void Scaleform_GFx_Movie_CreateObject(Scaleform::GFx::Movie* movie, Scaleform::GFx::Value* value, const char* className,
                             const Scaleform::GFx::Value* args, unsigned count);

inline void Scaleform::GFx::Movie::CreateObject(Value* value, const char* className, const Value* args, unsigned count)
{
    Scaleform_GFx_Movie_CreateObject(this, value, className, args, count);
}

namespace BGSCharacterMorph {
enum Axis {
    kTranslateX,
    kTranslateY,
    kTranslateZ,
    kRotateX,
    kRotateY,
    kRotateZ,
    kScaleX,
    kScaleY,
    kScaleZ
};

struct Group {
    BSFixedString name;
};
}

struct LooksMenuEvent {
    enum EventType : int;
};

class BGSHeadPart {
public:
    enum HeadPartType { kTotal = 10 };
};

class BGSChargenUtils {
public:
    unsigned GetFacialBoneRegionCount() const;
    unsigned GetFacialBoneRegionID(unsigned index) const;
    const char* GetFacialBoneRegionName(unsigned regionID) const;
    LooksMenuEvent::EventType GetBanterEventFromFacialRegion(unsigned regionID) const;
    const BGSCharacterMorph::Group* GetMorphGroupFromBoneRegion(unsigned regionID) const;
    bool GetValidBoneRegionScalingAxis(unsigned regionID, BGSCharacterMorph::Axis axis);
    bool GetValidBoneRegionSliderAxis(unsigned regionID, BGSCharacterMorph::Axis axis);
    float GetFacialBoneRegionSliderValue(unsigned regionID, BGSCharacterMorph::Axis axis);
    float GetFacialBoneRegionValue(unsigned regionID, BGSCharacterMorph::Axis axis) const;
    unsigned GetFacialMorphPresetCount(unsigned regionID) const;
    float GetFacialMorphPresetValue(unsigned regionID, unsigned& presetIndex) const;
    bool GetFacialRegionSupportsIntensity(unsigned regionID) const;
    unsigned GetFacePartCustomizationGroupIndexFromBoneRegion(unsigned regionID) const;
    unsigned GetFacePartCustomizationEntryCount(unsigned groupIndex) const;
    unsigned GetActiveFacePartCustomizationEntry(unsigned groupIndex);
    const char* GetFacePartCustomizationGroupName(unsigned groupIndex) const;
    BGSHeadPart::HeadPartType GetHeadPartTypeFromFacialRegion(unsigned regionID) const;
};

extern "C" BGSChargenUtils* LooksMenuUtils_pChargenUtils[2];
extern "C" unsigned LooksMenu_uiSelectedCharacter;
extern "C" const unsigned LooksMenuUtils_uiASButtonMappingA[9];

class IMenu {
protected:
    unsigned char inputHandlerState[0x20];
    Scaleform::GFx::Value menuObj;
    Scaleform::GFx::Movie* movie;
};

class LooksMenu : public IMenu {
protected:
    void InitializeBoneRegions();
};

// src: PC_PDB_2019 0x140b41580
void LooksMenu::InitializeBoneRegions()
{
    using Scaleform::GFx::Value;
    using namespace BGSCharacterMorph;

    Value boneRegionsA;
    if (menuObj.GetMember("FacialBoneRegions", &boneRegionsA)) {
        boneRegionsA.RemoveElements(0);
        for (size_t characterIndex = 0; characterIndex < sizeof(LooksMenuUtils_pChargenUtils) / sizeof(LooksMenuUtils_pChargenUtils[0]); ++characterIndex) {
            BGSChargenUtils* const& chargen = LooksMenuUtils_pChargenUtils[characterIndex];
            if (!chargen)
                continue;

            Value tmpArray;
            movie->CreateArray(&tmpArray);
            for (unsigned regionIndex = 0; regionIndex < chargen->GetFacialBoneRegionCount(); ++regionIndex) {
                Value newObj;
                Value axisArray;
                movie->CreateObject(&newObj);
                movie->CreateArray(&axisArray);
                const unsigned regionID = chargen->GetFacialBoneRegionID(regionIndex);
                newObj.SetMember("name", Value(chargen->GetFacialBoneRegionName(regionID)));
                newObj.SetMember("banterFlavor", Value(static_cast<unsigned>(chargen->GetBanterEventFromFacialRegion(regionID))));
                const Group* morphGroup = chargen->GetMorphGroupFromBoneRegion(regionID);
                for (unsigned axisIndex = kTranslateX; axisIndex <= kScaleX; ++axisIndex) {
                    if (axisIndex == kRotateY || axisIndex == kRotateZ)
                        continue;

                    const Axis axis = static_cast<Axis>(axisIndex);
                    Axis scalingAxis = axis;
                    bool isScalingAxis = chargen->GetValidBoneRegionScalingAxis(regionID, scalingAxis);
                    if (axis == kRotateX) {
                        if (!isScalingAxis) {
                            scalingAxis = kRotateY;
                            isScalingAxis = chargen->GetValidBoneRegionScalingAxis(regionID, scalingAxis);
                            if (!isScalingAxis) {
                                scalingAxis = kRotateZ;
                                goto checkFinalScalingAxis;
                            }
                        }
                    } else if (axis == kScaleX) {
                        scalingAxis = axis;
                        if (!isScalingAxis) {
                            scalingAxis = kScaleY;
                            isScalingAxis = chargen->GetValidBoneRegionScalingAxis(regionID, scalingAxis);
                            if (!isScalingAxis) {
                                scalingAxis = kScaleZ;
                            checkFinalScalingAxis:
                                isScalingAxis = chargen->GetValidBoneRegionScalingAxis(regionID, scalingAxis);
                            }
                        }
                    }

                    const bool isSlider = chargen->GetValidBoneRegionSliderAxis(regionID, axis);
                    Value axisObj;
                    movie->CreateObject(&axisObj);
                    if (isScalingAxis || isSlider) {
                        axisObj.SetMember("buttonMapping", Value(LooksMenuUtils_uiASButtonMappingA[axisIndex]));
                        axisObj.SetMember("axisIndex", Value(static_cast<unsigned>(scalingAxis)));
                        if (isSlider) {
                            axisObj.SetMember("isSlider", Value(true));
                            axisObj.SetMember("axisSliderValue", Value(chargen->GetFacialBoneRegionSliderValue(regionID, scalingAxis)));
                        }
                        if (isScalingAxis) {
                            axisObj.SetMember("isScalingAxis", Value(true));
                            axisObj.SetMember("axisScalingValue", Value(chargen->GetFacialBoneRegionValue(regionID, scalingAxis)));
                        }
                    }
                    axisArray.PushBack(axisObj);
                }

                newObj.SetMember("axisArray", axisArray);
                newObj.SetMember("regionID", Value(regionID));
                if (morphGroup) {
                    newObj.SetMember("presetCount", Value(chargen->GetFacialMorphPresetCount(regionID)));
                    unsigned uiactivePreset = 0;
                    float intensity = chargen->GetFacialMorphPresetValue(regionID, uiactivePreset);
                    newObj.SetMember("presetIndex", Value(uiactivePreset));
                    if (uiactivePreset == 0)
                        intensity = -1.0f;
                    newObj.SetMember("presetIntensity", Value(intensity));
                    newObj.SetMember("presetsSupportIntensity", Value(chargen->GetFacialRegionSupportsIntensity(regionID)));
                    newObj.SetMember("associatedPresetGroup", Value(morphGroup->name.QString()));
                } else {
                    const unsigned groupIndex = chargen->GetFacePartCustomizationGroupIndexFromBoneRegion(regionID);
                    if (groupIndex != static_cast<unsigned>(-1)) {
                        newObj.SetMember("presetCount", Value(chargen->GetFacePartCustomizationEntryCount(groupIndex)));
                        LooksMenuUtils_pChargenUtils[LooksMenu_uiSelectedCharacter]->GetActiveFacePartCustomizationEntry(groupIndex);
                        newObj.SetMember("presetIntensity", Value(-1.0));
                        newObj.SetMember("associatedPresetGroup", Value(chargen->GetFacePartCustomizationGroupName(groupIndex)));
                    }
                }

                const BGSHeadPart::HeadPartType headPart = chargen->GetHeadPartTypeFromFacialRegion(regionID);
                if (headPart != BGSHeadPart::kTotal)
                    newObj.SetMember("headPart", Value(static_cast<unsigned>(headPart)));
                tmpArray.PushBack(newObj);
            }
            boneRegionsA.PushBack(tmpArray);
        }
    }
}
}   // namespace ns_LooksMenu_InitializeBoneRegions
