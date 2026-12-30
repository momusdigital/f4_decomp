#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT2_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "NiMatrix3.h"
#include "NiPoint2.h"
#include "Scaleform_GFx_Value.h"
#include <math.h>
#include <xmmintrin.h>
#include <new>
#include <stdlib.h>
#include "shared/BSGFxShaderFXTarget.h"
#include "NiAVObject.h"
#include "shared/SWFToCodeFunctionHandler.h"
#include "shared/BSInputEventUser.h"
#include "NiPointer.h"
#include "types/BackgroundScreenModel.h"
#include "types/ControlMap.h"
#include "types/HUDModeType.h"
#include "types/BGSLocation.h"
#include "types/BGSModelMaterialSwap.h"
#include "types/BSFixedStringCS.h"
#include "enums/HUDColorTypes.h"
#include "enums/INPUT_DEVICE.h"

using Scaleform::GFx::Value;
using Scaleform::GFx::Movie;
class BSScaleformManager;
class ImageSpaceManager;
class UIMessage;
class TESLoadScreen;

namespace Scaleform {
    template<class T> class Ptr {
    public:
        T* pObject;
        T& operator*() const { return *pObject; }
    };
    namespace GFx { class Movie { public: enum ScaleModeType : int; }; }
}
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    Value menuObj;
    Scaleform::Ptr<Movie> uiMovie;
    char menuNames[0x10];
    unsigned menuFlags;
    unsigned menuState[2];
    unsigned char depthPriority;
    unsigned inputContext;
};
class GameMenuBase : public IMenu {
protected:
    GameMenuBase();
public:
    virtual ~GameMenuBase();
    BSTArray<BSGFxShaderFXTarget*, BSTArrayHeapAllocator> shaderFXObjects;
    BSGFxShaderFXTarget* filterHolder;
    char displayState[0x50];
};
class ProcessObjectsCheck {
public:
    ProcessObjectsCheck();
    void* state[2];
};
struct ImageSpaceLUTData {
    ImageSpaceLUTData();
    BSFixedString name;
    char lutSettings[0x18];
    float weight;
    char colorSettings[0x4c];
};
class BSSoundHandle {
public:
    unsigned iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;
    void Reset() { iSoundID = ~0u; bAssumeSuccess = false; eState = 0; }
};
class NiNode;
namespace BSModelDB { struct DBTraits; }
namespace BSResource {
    template<class Traits> class EntryDB;
    template<class Traits, class DB> struct EntryDBTraits { struct CArgs; };
    template<class Resource, class Args> class Entry;
    template<class EntryType, class DB> class RHandleType {
    public:
        RHandleType() : entry(0) {}
        EntryType* entry;
    };
}
typedef BSResource::EntryDB<BSModelDB::DBTraits> ModelEntryDB;
typedef BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, ModelEntryDB>::CArgs> ModelEntry;
typedef BSResource::RHandleType<ModelEntry, ModelEntryDB> ModelHandle;
class LoadingMenu : public GameMenuBase {
public:
    LoadingMenu(const UIMessage&);
    virtual ~LoadingMenu();
    BGSLocation* pLoadLocation;
    TESLoadScreen* pArtScreen;
    ProcessObjectsCheck Upgrader;
    BSTArray<TESLoadScreen*, BSTArrayHeapAllocator> ValidScreensA;
    ModelHandle hForegroundModel;
    NiAVObject* pZoomTarget;
    ImageSpaceLUTData LUT;
    unsigned uiNumNonDefaultScreens;
    float fModelAggregateRotation, fModelMinAggregateRotation, fModelMaxAggregateRotation, fFrameTimeDelta;
    float CurrentZoom, MinZoom, MaxZoom, HorizontalBound, VerticalBound, VerticalBoundOffset;
    NiMatrix3 InitialRotation;
    NiPoint2 CalcedPanMaxima, CalcedPanMinima;
    unsigned __int64 LastAdvanceMovieTime, LastUserInteractTime, LastPanTime, LastRotationTime, LastZoomTime;
    BSSoundHandle hRotationSoundLoop, hZoomSoundLoop;
    const BGSModelMaterialSwap* pModelMaterialSwap;
    NiPoint3 ModelInitialRotation, ModelTranslationOffset;
    float ModelScale;
    unsigned NumFrames;
    bool bLoadingIntoInterior, bMenuAdded, LeftButtonDown, RightButtonDown, AllowRotation;
    bool AutoRotate, AutoRotateInvert, HoloMode, bLoadScreenShown, LeftStickReady, RightStickReady;
    bool LeftStickWasPreviouslyActive, RightStickWasPreviouslyActive, ModelRequested, PCKeysDebounced;
};

class BSScaleformManager {
public:
    bool LoadMovie(IMenu& arMenu, Scaleform::Ptr<Movie>& aspMovie, const char* apMenuName,
                  const char* apMenuObjPath, Movie::ScaleModeType aeScaleMode, float afBackgroundAlpha);
};
extern bool Scaleform_GFx_Value_ObjectInterface_GetMember(Value::ObjectInterface*, void*, const char*, Value*, bool);
extern bool Scaleform_GFx_Value_ObjectInterface_SetMember(Value::ObjectInterface*, void*, const char*, const Value&, bool);
extern void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(Value::ObjectInterface*, Value*, void*);
// The call takes the address of the owning pointer slot and fills it in place.
extern void BSGFxObject_make_unique_ptr_Movie_22(BSGFxShaderFXTarget*&, Movie&, const char (&)[22]);
// The filter takes its HUD color selector in a 32-bit argument.
extern void BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(BSGFxShaderFXTarget*, int, float);
extern const HUDModeType& HUDMode_QLoading();
extern void SendHUDMessage_PushHudMode(const HUDModeType&);
extern void BackgroundScreenModel_Show(BackgroundScreenModel*, bool, bool);
extern void LoadingMenu_InitializeSounds(LoadingMenu*);
extern void ImageSpaceManager_SetOverrideLUTData(ImageSpaceManager*, const ImageSpaceLUTData*);
extern void DrawWorld_SetDoTiledLighting(bool);
extern bool Scaleform_GFx_Value_ObjectInterface_Invoke(Value::ObjectInterface*, void*, Value*, const char*, const Value*, size_t, bool);
// Each button lookup passes the input device as a 32-bit value.
extern bool ControlMap_GetButtonNameFromUserEvent(ControlMap*, const BSFixedString&, int, unsigned, BSFixedStringCS&);
extern const char str_root1_FilterHolder_mc_Menu_mc[], str_LoadingMenu[];
extern BSScaleformManager* BSTSingletonSDMBase_pinstanceS_BSScaleformManager;
extern unsigned BSGraphics_gState_uiBackBufferWidth, BSGraphics_gState_uiBackBufferHeight;
extern const NiMatrix3 NiMatrix3_IDENTITY;
extern const float real_3f800000, real_3fcccccd;
extern bool LoadingMenu_bSetToSpinnerOnly_S, ImageSpaceEffectTemporalAA_HandleSceneChangeS, Main_bGameDataLoaded;
extern const char* sLoadScreenLUT_uValue_str;
extern BackgroundScreenModel* BSTSingletonSDMBase_pinstanceS_BackgroundScreenModel;
extern ImageSpaceManager* ImageSpaceManager_pInstance;
extern ControlMap* BSTSingletonSDMBase_pinstanceS_ControlMap;
extern BSFixedStringCS nsLoadingMenu_strForwardPCKey, nsLoadingMenu_strBackPCKey, nsLoadingMenu_strStrafeLeftPCKey, nsLoadingMenu_strStrafeRightPCKey, nsLoadingMenu_strVATSPCKey;

static inline bool displayObject(const Value& value) {
    return (value.Type & Value::VTC_TypeMask) == Value::VT_DisplayObject;
}
struct ScopedValue : Value {
    ScopedValue() { pObjectInterface = 0; Type = VT_Undefined; }
    ScopedValue(double number) { pObjectInterface = 0; Type = VT_Number; mValue.NValue = number; }
    inline bool isManaged() const { return (static_cast<unsigned>(Type) >> 6) & 1; }
    ~ScopedValue() {
        if (isManaged())
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue.pData);
    }
    void setNumber(const char* name, double number) {
        ScopedValue value(number);
        Scaleform_GFx_Value_ObjectInterface_SetMember(pObjectInterface, mValue.pData, name, value, displayObject(*this));
    }
};

static inline void addShaderTarget(BSTArray<BSGFxShaderFXTarget*, BSTArrayHeapAllocator>& targets,
                                  BSGFxShaderFXTarget* target) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&targets);
    unsigned index = targets.AddUninitialized(allocator, targets.capacity, sizeof(target));
    BSGFxShaderFXTarget** slot = static_cast<BSGFxShaderFXTarget**>(targets.data) + index;
    if (slot)
        *slot = target;
}

extern BSFixedString UserEvents_QForward_ForwardStr;
extern unsigned UserEvents_QForward_local_static_guard;
extern void atexit_UserEvents_QForward_ForwardStr();
extern BSFixedString UserEvents_QBack_BackStr;
extern unsigned UserEvents_QBack_local_static_guard;
extern void atexit_UserEvents_QBack_BackStr();
extern BSFixedString UserEvents_QStrafeLeft_StrafeLeftStr;
extern unsigned UserEvents_QStrafeLeft_local_static_guard;
extern void atexit_UserEvents_QStrafeLeft_StrafeLeftStr();
extern BSFixedString UserEvents_QStrafeRight_StrafeRightStr;
extern unsigned UserEvents_QStrafeRight_local_static_guard;
extern void atexit_UserEvents_QStrafeRight_StrafeRightStr();
extern BSFixedString UserEvents_QVATS_VATSStr;
extern unsigned UserEvents_QVATS_local_static_guard;
extern void atexit_UserEvents_QVATS_VATSStr();

namespace UserEvents {
inline const BSFixedString& QForward() {
    if (!(UserEvents_QForward_local_static_guard & 1)) {
        UserEvents_QForward_local_static_guard |= 1;
        new (&UserEvents_QForward_ForwardStr) BSFixedString("Forward");
        atexit(atexit_UserEvents_QForward_ForwardStr);
    }
    return UserEvents_QForward_ForwardStr;
}
inline const BSFixedString& QBack() {
    if (!(UserEvents_QBack_local_static_guard & 1)) {
        UserEvents_QBack_local_static_guard |= 1;
        new (&UserEvents_QBack_BackStr) BSFixedString("Back");
        atexit(atexit_UserEvents_QBack_BackStr);
    }
    return UserEvents_QBack_BackStr;
}
inline const BSFixedString& QStrafeLeft() {
    if (!(UserEvents_QStrafeLeft_local_static_guard & 1)) {
        UserEvents_QStrafeLeft_local_static_guard |= 1;
        new (&UserEvents_QStrafeLeft_StrafeLeftStr) BSFixedString("StrafeLeft");
        atexit(atexit_UserEvents_QStrafeLeft_StrafeLeftStr);
    }
    return UserEvents_QStrafeLeft_StrafeLeftStr;
}
inline const BSFixedString& QStrafeRight() {
    if (!(UserEvents_QStrafeRight_local_static_guard & 1)) {
        UserEvents_QStrafeRight_local_static_guard |= 1;
        new (&UserEvents_QStrafeRight_StrafeRightStr) BSFixedString("StrafeRight");
        atexit(atexit_UserEvents_QStrafeRight_StrafeRightStr);
    }
    return UserEvents_QStrafeRight_StrafeRightStr;
}
inline const BSFixedString& QVATS() {
    if (!(UserEvents_QVATS_local_static_guard & 1)) {
        UserEvents_QVATS_local_static_guard |= 1;
        new (&UserEvents_QVATS_VATSStr) BSFixedString("VATS");
        atexit(atexit_UserEvents_QVATS_VATSStr);
    }
    return UserEvents_QVATS_VATSStr;
}
}

static inline void copyRotation(NiMatrix3& dest, const NiMatrix3& identity) {
    _mm_store_ps(dest.m_pEntry[0].m_pt, _mm_load_ps(identity.m_pEntry[0].m_pt));
    _mm_store_ps(dest.m_pEntry[1].m_pt, _mm_load_ps(identity.m_pEntry[1].m_pt));
    _mm_store_ps(dest.m_pEntry[2].m_pt, _mm_load_ps(identity.m_pEntry[2].m_pt));
}

// src: PC_PDB_2019 0x1412966b0
LoadingMenu::LoadingMenu(const UIMessage&)
    : pLoadLocation(0), pArtScreen(0), pZoomTarget(0),
      uiNumNonDefaultScreens(0), fModelAggregateRotation(0), fModelMinAggregateRotation(-180),
      fModelMaxAggregateRotation(180), fFrameTimeDelta(0), CurrentZoom(0), MinZoom(-1), MaxZoom(1),
      HorizontalBound(0), VerticalBound(0), VerticalBoundOffset(0) {
    copyRotation(InitialRotation, NiMatrix3_IDENTITY);
    CalcedPanMaxima.x = 0.0f;
    CalcedPanMaxima.y = 0.0f;
    CalcedPanMinima.x = 0.0f;
    CalcedPanMinima.y = 0.0f;
    LastAdvanceMovieTime = 0;
    LastUserInteractTime = 0;
    LastPanTime = 0;
    LastRotationTime = 0;
    LastZoomTime = 0;
    hRotationSoundLoop.Reset();
    hZoomSoundLoop.Reset();
    pModelMaterialSwap = 0;
    ModelInitialRotation = NiPoint3::ZERO;
    ModelTranslationOffset = NiPoint3::ZERO;
    ModelScale = 0;
    NumFrames = 0;
    bLoadingIntoInterior = false;
    LeftButtonDown = false;
    RightButtonDown = false;
    AllowRotation = false;
    AutoRotate = false;
    AutoRotateInvert = false;
    HoloMode = false;
    bLoadScreenShown = false;
    LeftStickReady = false;
    RightStickReady = false;
    LeftStickWasPreviouslyActive = false;
    RightStickWasPreviouslyActive = false;
    ModelRequested = false;
    PCKeysDebounced = true;
    menuFlags |= 0x8a81;
    inputContext = 3;
    depthPriority = 14;
    if (BSTSingletonSDMBase_pinstanceS_BSScaleformManager->LoadMovie(*this, uiMovie, str_LoadingMenu, str_root1_FilterHolder_mc_Menu_mc, static_cast<Movie::ScaleModeType>(1), 0.0f)) {
        if (fabsf(real_3fcccccd - float(BSGraphics_gState_uiBackBufferWidth) / float(BSGraphics_gState_uiBackBufferHeight)) <= 0.0001f) {
            ScopedValue blackBackground;
            if (Scaleform_GFx_Value_ObjectInterface_GetMember(menuObj.pObjectInterface, menuObj.mValue.pData, "BlackRect_mc", &blackBackground, displayObject(menuObj))) {
                blackBackground.setNumber("height", 800.0);
                blackBackground.setNumber("y", -40.0);
            }
        }
        BSGFxObject_make_unique_ptr_Movie_22(filterHolder, *uiMovie, "root1.FilterHolder_mc");
        BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(filterHolder, PLAYER_SET_COLOR, real_3f800000);
        addShaderTarget(shaderFXObjects, filterHolder);
    }
    SendHUDMessage_PushHudMode(HUDMode_QLoading());
    ImageSpaceEffectTemporalAA_HandleSceneChangeS = true;
    if (!LoadingMenu_bSetToSpinnerOnly_S)
        BackgroundScreenModel_Show(BSTSingletonSDMBase_pinstanceS_BackgroundScreenModel, false, true);
    LoadingMenu_InitializeSounds(this);
    if (Main_bGameDataLoaded && !LoadingMenu_bSetToSpinnerOnly_S) {
        LUT.name = BSFixedString(sLoadScreenLUT_uValue_str);
        LUT.weight = 1.0f;
        ImageSpaceManager_SetOverrideLUTData(ImageSpaceManager_pInstance, &LUT);
    }
    DrawWorld_SetDoTiledLighting(false);
    if (LoadingMenu_bSetToSpinnerOnly_S)
        Scaleform_GFx_Value_ObjectInterface_Invoke(menuObj.pObjectInterface, menuObj.mValue.pData, 0, "SpinnerOnly", 0, 0, displayObject(menuObj));
    ControlMap_GetButtonNameFromUserEvent(BSTSingletonSDMBase_pinstanceS_ControlMap, UserEvents::QForward(), ID_KEYBOARD, 0, nsLoadingMenu_strForwardPCKey);
    ControlMap_GetButtonNameFromUserEvent(BSTSingletonSDMBase_pinstanceS_ControlMap, UserEvents::QBack(), ID_KEYBOARD, 0, nsLoadingMenu_strBackPCKey);
    ControlMap_GetButtonNameFromUserEvent(BSTSingletonSDMBase_pinstanceS_ControlMap, UserEvents::QStrafeLeft(), ID_KEYBOARD, 0, nsLoadingMenu_strStrafeLeftPCKey);
    ControlMap_GetButtonNameFromUserEvent(BSTSingletonSDMBase_pinstanceS_ControlMap, UserEvents::QStrafeRight(), ID_KEYBOARD, 0, nsLoadingMenu_strStrafeRightPCKey);
    ControlMap_GetButtonNameFromUserEvent(BSTSingletonSDMBase_pinstanceS_ControlMap, UserEvents::QVATS(), ID_KEYBOARD, 0, nsLoadingMenu_strVATSPCKey);
}
