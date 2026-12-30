// Functions of game/interface/menus/SitWaitMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <memory>
#include <new>
#include "TESForm.h"
#include <intrin.h>
#include "shared/BSInputEventUser.h"
#include "shared/SWFToCodeFunctionHandler.h"
#include "BSFixedString.h"
#include "shared/NiColor.h"
#include "BSTEventSink.h"
#include "BSHandleRefObject.h"
#include "types/UIMessage.h"
#include "types/HUDModeType.h"
#include "types/BGSKeyword.h"
#include "types/UIMessageQueue.h"
#include "enums/UI_MESSAGE_TYPE.h"

// @f4 0x1412afd00  game/interface/menus/SitWaitMenu.cpp:44
namespace ns_SitWaitMenu_ctor {
namespace Scaleform {
// A counted pointer of Scaleform objects.  src: PC_PDB_2019 (class name)
template <class T>
class Ptr {
public:
    T* pObject;
};
namespace GFx {
// A Scaleform movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // How a movie fills its view.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
    enum ScaleModeType {
        kNoScale = 0,
        kShowAll = 1,
        kExactFit = 2,
        kNoBorder = 3,
    };
};
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    void* pObjectInterface;
    uint32_t Type;
    void* pData;
    uint64_t DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// The colours of the HUD.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum HUDColorTypes {
    kNoColorMultiplier = 0,
    kMenuNoColorBackground = 1,
    kGameplayHUDColor = 2,
};
// The colours of a shaded background.  src: PC_PDB_2019 (enum name); values src: reasoned
enum BackgroundColorTypes {
    kBackgroundColor_Normal = 0,
    kBackgroundColor_HUD = 1,
};

// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name)
class BSGFxShaderFXTarget {
public:
    // src: PC_PDB_2019 (bound names)
    void CreateAndSetFiltersToHUD(HUDColorTypes type, float alpha);
    void EnableShadedBackground(BackgroundColorTypes type, float alpha);
    void EnableShadedBackground(const NiColor& color, float alpha);
};

// A movie object the game holds.  src: PC_PDB_2019 (class name)
class BSGFxObject {
public:
    // Makes a T from the arguments and gives it to the pointer.  src: PC_PDB_2019 (bound names)
    template <class T, class A>
    static void make_unique_ptr(std::unique_ptr<T>& pointer, A& argument);
    template <class T, class A, class B>
    static void make_unique_ptr(std::unique_ptr<T>& pointer, A& argument1, B& argument2);
};

// A BSTArray of pointers.  src: PC_PDB_2019 (class name BSTArray)
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void push_back(T item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        new (&static_cast<T*>(data)[index]) T(item);
    }
};

class IMenu;

// Loads the menus' movies.  src: PC_PDB_2019 (class name)
class BSScaleformManager {
public:
    // src: PC_PDB_2019 (bound name)
    bool LoadMovie(IMenu& menu, Scaleform::Ptr<Scaleform::GFx::Movie>& movie, const char* name, const char* rootPath,
        Scaleform::GFx::Movie::ScaleModeType scaleMode, float backgroundAlpha);
};
// The Scaleform manager singleton.  src: PC_PDB_2019 (BSScaleformManager* pinstanceS)
extern BSScaleformManager* BSTSingletonSDMBase_pinstanceS_BSScaleformManager;

// What a message to a menu asks.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Update = 0,
    kMessage_Show = 1,
    kMessage_Reshow = 2,
    kMessage_Hide = 3,
};
// The queue of messages to the menus.  src: PC_PDB_2019 (class name)
class UIMessageQueue {
public:
    // src: PC_PDB_2019 (bound name)
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type);
};
// The UI message queue.  src: PC_PDB_2019 (UIMessageQueue* pinstanceS)
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

// The alpha of the shaded objects.  src: reasoned
extern float real_3f800000;

// A menu.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    Scaleform::GFx::Value menuObj;                         // +20
    Scaleform::Ptr<Scaleform::GFx::Movie> uiMovie;         // +40
    BSFixedString menuName;                                // +48
    BSFixedString customRendererName;                      // +50
    unsigned int menuFlags;                                // +58
    uint8_t pad5C[8];
    uint8_t depthPriority;                                 // +64
    uint8_t pad65[3];
    unsigned int inputContext;                             // +68
    uint8_t pad6C[4];
};
// A menu with shader-effect objects and a button bar.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
protected:
    // src: PC_PDB_2019 (bound names)
    GameMenuBase();
    void SetUpButtonBar(BSGFxShaderFXTarget& buttonBar, const char* name, HUDColorTypes colorType);
    void SetMenuHUDMode(const HUDModeType& mode);

public:
    PointerArray<BSGFxShaderFXTarget*> shaderFXObjects;    // +70
    std::unique_ptr<BSGFxShaderFXTarget> filterHolder;     // +88  src: modding community (CommonLibF4)
    uint8_t pad90[0x50];
};


// The names of the game's menus.  src: PC_PDB_2019 (namespace name)
namespace InterfaceStrings {
    // src: PC_PDB_2019 (bound names)
    const BSFixedString& QSitWaitMenu();
    const BSFixedString& QWorkshopMenu();
    const BSFixedString& QBarterMenu();
    const BSFixedString& QPipboyMenu();
    const BSFixedString& QPipboyHolotapeMenu();
    const BSFixedString& QDialogueMenu();
    const BSFixedString& QMultiActivateMenu();
    const BSFixedString& QFavoritesMenu();
    const BSFixedString& QContainerMenu();
}

// A mode of the HUD.  src: PC_PDB_2019 (class name)
namespace HUDMode {
    // src: PC_PDB_2019 (bound name)
    const HUDModeType& QSitWaitMode();
}

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray {
public:
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    // src: PC_PDB_2019 (bound name)
    uint32_t Add(const T& item);

    Allocator allocator;
    BSTArrayBase base;
};

// The menu shown while the player sits or waits.  src: PC_PDB_2019 (class name and field name)
class SitWaitMenu : public GameMenuBase {
public:
    // src: PC_PDB_2019 (bound name)
    SitWaitMenu(const UIMessage& arMessage);
    virtual ~SitWaitMenu();

    BSTArray<BSFixedString, BSTArrayHeapAllocator> OverridingMenusA;   // +E0
};

// Builds the sit-and-wait menu: its movie, the HUD mode, the shaded filter holder, the button bar, and the menus
// that override it.
// src: PC_PDB_2019 0x1412afd00
SitWaitMenu::SitWaitMenu(const UIMessage&)
{
    menuFlags |= 0x84c800;
    inputContext = 18;
    const char* name = InterfaceStrings::QSitWaitMenu().QString();
    BSTSingletonSDMBase_pinstanceS_BSScaleformManager->LoadMovie(*this, uiMovie, name, "root1", Scaleform::GFx::Movie::kExactFit, 0.0f);
    SetMenuHUDMode(HUDMode::QSitWaitMode());
    BSGFxObject::make_unique_ptr(filterHolder, menuObj);
    BSGFxShaderFXTarget& menu = *filterHolder;
    menu.CreateAndSetFiltersToHUD(kGameplayHUDColor, real_3f800000);
    shaderFXObjects.push_back(filterHolder.get());
    SetUpButtonBar(menu, "ButtonHintBar_mc", kGameplayHUDColor);
    OverridingMenusA.Add(InterfaceStrings::QWorkshopMenu());
    OverridingMenusA.Add(InterfaceStrings::QBarterMenu());
    OverridingMenusA.Add(InterfaceStrings::QPipboyMenu());
    OverridingMenusA.Add(InterfaceStrings::QPipboyHolotapeMenu());
    OverridingMenusA.Add(InterfaceStrings::QDialogueMenu());
    OverridingMenusA.Add(InterfaceStrings::QMultiActivateMenu());
    OverridingMenusA.Add(InterfaceStrings::QFavoritesMenu());
    OverridingMenusA.Add(InterfaceStrings::QContainerMenu());
}
}   // namespace ns_SitWaitMenu_ctor

// @f4 0x1412b0130  game/interface/menus/SitWaitMenu.cpp:115
namespace ns_SitWaitMenu_OnEnterFurniture {
class BGSDefaultObjectManager;
class PlayerCharacter;
class TESFurniture;


class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char pad30[0xe0 - 0x30];
    TESForm *pBaseObject;
};

template <class T> struct NiPointer {
    T *p;
    NiPointer() : p(0) {}
    explicit NiPointer(T *o) : p(o) {}
    ~NiPointer() { if (p) p->DecRefCount(); }
};

template <class T, class H> class BSPointerHandle : public H {
public:
    BSPointerHandle(const BSPointerHandle &o) { this->value = o.value; }
};
template <unsigned A, unsigned B> struct BSUntypedPointerHandle {
    unsigned value;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle &aHandle, TESObjectREFR *&spSmartPointerOut);

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword *apKeyword, const void *apInstanceData);
};

class TESFurniture : public TESForm {
public:
    char padData[0xd8 - sizeof(TESForm)];
    IKeywordFormBase keywords;
    bool IsWorkbench(const TESObjectREFR *apRef) const;
    bool CanSitOn();
    bool CanSleepOn();
};

class BGSDefaultObjectManager {
public:
    char pad00[0x708];
    BGSKeyword *pFurnitureKeyword;
};
extern BGSDefaultObjectManager &BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();

class PlayerCharacter {
public:
    bool CanPassTime(TESObjectREFR *apBedRef, bool abShowFailureMessage, bool aAllowWaitWhileJumping);
};
extern const BSFixedString &InterfaceStrings_QSitWaitMenu();
extern void UIMessageQueue_AddMessage(UIMessageQueue *self, const BSFixedString &arMenu, int aeType);

extern unsigned BSUntypedPointerHandle_21_5_hNull;
extern unsigned SitWaitMenu_hFurnitureRef;
extern PlayerCharacter *pPlayer_2;
extern UIMessageQueue *BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern BGSKeyword *CantWaitKeyword_DO_pForm;

class SitWaitMenu {
public:
    static void OnEnterFurniture(ObjectRefHandle ahFurniture);
};

// src: PC_PDB_2019 0x1412b0130
void SitWaitMenu::OnEnterFurniture(ObjectRefHandle ahFurniture) {
    bool bShow = false;
    if (ahFurniture.value != BSUntypedPointerHandle_21_5_hNull && ahFurniture.value != SitWaitMenu_hFurnitureRef) {
        TESObjectREFR *pOut = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ahFurniture, pOut);
        NiPointer<TESObjectREFR> spFurnitureRef(pOut);
        {
            if (spFurnitureRef.p) {
                TESForm *pBase = spFurnitureRef.p->pBaseObject;
                if (pBase && pBase->cFormType == 0x2a) {
                    TESFurniture *pFurniture = static_cast<TESFurniture *>(pBase);
                    if (!pFurniture->IsWorkbench(0) && pFurniture->CanSitOn() && !pFurniture->CanSleepOn() && pPlayer_2->CanPassTime(spFurnitureRef.p, false, true)) {
                        BGSKeyword *pKeyword = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance().pFurnitureKeyword;
                        BGSKeyword *pOther = CantWaitKeyword_DO_pForm;
                        if (pFurniture->keywords.HasKeyword(pKeyword, 0) || pFurniture->keywords.HasKeyword(pOther, 0))
                            bShow = false;
                        else
                            bShow = true;
                    }
                }
            }
        }
    }
    if (bShow) {
        SitWaitMenu_hFurnitureRef = ahFurniture.value;
        UIMessageQueue *pQueue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
        UIMessageQueue_AddMessage(pQueue, InterfaceStrings_QSitWaitMenu(), UIMT_SHOW);
    } else if (SitWaitMenu_hFurnitureRef != BSUntypedPointerHandle_21_5_hNull) {
        UIMessageQueue *pQueue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
        UIMessageQueue_AddMessage(pQueue, InterfaceStrings_QSitWaitMenu(), UIMT_HIDE);
    }
}
}   // namespace ns_SitWaitMenu_OnEnterFurniture
