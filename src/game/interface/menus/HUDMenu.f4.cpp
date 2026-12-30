// Functions of game/interface/menus/HUDMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include "BSTArray.h"
#include <memory>
#include <new>
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "MemoryManager.h"
#include <stdlib.h>
#include "NiObject.h"
#include "NiPoint3.h"
#include "Setting.h"
#include <math.h>
#include "BSSpinLock.h"
#include <type_traits>
#include <utility>
#include "shared/BSInputEventUser.h"
#include "shared/BSTValueEventSink.h"
#include "shared/IMenu.h"
#include "shared/NiRect.h"
#include "shared/SWFToCodeFunctionHandler.h"
#include "shared/BSTValueRequestEvent.h"
#include "shared/BSTOptional.h"
#include "shared/BSGFxShaderFXTarget.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "TESObjectREFR.h"
#include "NiObjectNET.h"
#include "NiPointer.h"
#include "NiAVObject.h"
#include "shared/BSGFxDisplayObject.h"
#include "fields/HUDLocationText.h"
#include "types/HUDDirectionalHitIndicatorDataArray.h"
#include "types/HUDData.h"
#include "types/BSInputEnableManager.h"
#include "types/NiCamera.h"
#include "types/BSAnimationGraphChannel.h"
#include "types/BSAnimationGraphManager.h"
#include "types/BShkbAnimationGraph.h"
#include "types/HUDModeInitParams.h"
#include "types/HUDDirectionalHitIndicatorData.h"
#include "shared/UsesBSGFXFunctionHandler.h"
#include "types/UserEventEnabledEvent.h"
#include "types/HUDDataBase.h"
#include "types/BSFixedStringCS.h"
#include "types/UI.h"
#include "types/PlayerAmmoCounts.h"
#include "types/ApplyColorUpdateEvent.h"
#include "types/DirectionalHitIndicatorResultEvent.h"

// @f4 0x141278970  game/interface/menus/HUDMenu.cpp:361
namespace ns_HUDMenu_ctor {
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

// The engine's shared string.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound names)
    const char* QString() const;
    BSFixedString& operator=(const BSFixedString& other);
    const char* data;
};

// The colours of the HUD.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum HUDColorTypes {
    kNoColorMultiplier = 0,
    kMenuNoColorBackground = 1,
    kGameplayHUDColor = 2,
    kHUDColor3 = 3,
};
// The colours of a shaded background.  src: PC_PDB_2019 (enum name); values src: reasoned
enum BackgroundColorTypes {
    kBackgroundColor_Normal = 0,
    kBackgroundColor_HUD = 1,
};
// A colour.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class NiColor {
public:
    NiColor(float r, float g, float b) : r(r), g(g), b(b) {}
    float r;
    float g;
    float b;
};


// A movie object the game holds.  src: PC_PDB_2019 (class name)
class BSGFxObject {
public:
    // Makes a T from the arguments and gives it to the pointer.  src: PC_PDB_2019 (bound names)
    template <class T, class A>
    static void make_unique_ptr(std::unique_ptr<T>& pointer, A& argument);
    template <class T, class A, class B>
    static void make_unique_ptr(std::unique_ptr<T>& pointer, A& argument1, B& argument2);
    // Makes a T, held through its base.  src: PC_PDB_2019 (bound name)
    template <class T, class Base, class A>
    static void make_unique_ptr(std::unique_ptr<Base>& pointer, A& argument);
};

// A BSTArray of pointers.  src: PC_PDB_2019 (class name BSTArray)
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void push_back(T item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        new (&data[index]) T(item);
    }
    // Adds an item when there is room.  src: reasoned
    uint32_t Add(T item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        if (index != uint32_t(-1)) {
            new (&data[index]) T(item);
        }
        return index;
    }
};

class UIMessage;
class IMenu;
class HUDModeType;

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

// A menu.  src: PC_PDB_2019 (class name, bases and field names)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    // src: PC_PDB_2019 (bound name)
    void SetMenuCanBeVisible(bool canBeVisible);

    Scaleform::GFx::Value MenuObj;                         // +20
    Scaleform::Ptr<Scaleform::GFx::Movie> pUIMovie;        // +40
    BSFixedString CustomRendererName;                      // +48
    BSFixedString MenuName;                                // +50
    unsigned int uiMenuFlags;                              // +58
    uint8_t pad5C[8];
    unsigned char ucDepthPriority;                         // +64
    uint8_t pad65[3];
    unsigned int eInputContext;                            // +68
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
    // src: PC_PDB_2019 (bound name)
    void SetViewportRect(const NiRect<float>& rect);

    PointerArray<BSGFxShaderFXTarget*> shaderFXObjects;    // +70
    std::unique_ptr<BSGFxShaderFXTarget> filterHolder;     // +88  src: modding community (CommonLibF4)
    uint8_t pad90[0x50];
};


// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;
// Sets the thread's memory context for its lifetime.  src: reasoned
class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);
// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray {
public:
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    Allocator allocator;
    BSTArrayBase base;
};
// A dynamic array that keeps its first items inside itself.  src: PC_PDB_2019 (class name BSTSmallArray); layout
// src: modding community (CommonLibF4: capacity, the local flag in bit 31, then the storage)
template <class T, unsigned int LocalCount>
class BSTSmallArray {
public:
    BSTSmallArray() : capacityAndLocal(0x80000000) { BSTArrayBase_ctor(&base); }
    unsigned int capacityAndLocal;
    union {
        void* heap;
        char local[LocalCount * sizeof(T)];
    } storage;
    BSTArrayBase base;
};

// A source of one event.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSource {
public:
    // src: PC_PDB_2019 (bound name)
    void RegisterSink(BSTEventSink<Event>* sink);
};
// The game's global event sources.  src: PC_PDB_2019 (class name); layout src: reasoned (the list of sources at +10)
class BSTGlobalEvent {
public:
    // One global event source.  src: PC_PDB_2019 (class name); layout src: reasoned (the source at +10)
    template <class Event>
    class EventSource {
    public:
        // src: PC_PDB_2019 (bound name)
        EventSource(void* sourceList);
        uint8_t pad00[0x10];
        BSTEventSource<Event> source;   // +10
    };

    uint8_t pad00[0x10];
    uint8_t eventSources[8];   // +10
};
// The global event singleton.  src: PC_PDB_2019 (BSTGlobalEvent* pinstanceS)
extern BSTGlobalEvent* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

struct RequestHUDModesEvent;
class UserEventEnabledEvent;
// The HUD mode request event's source, made on first use, and its storage.  src: PC_PDB_2019 (pinstanceS, cBuffer)
extern BSTGlobalEvent::EventSource<RequestHUDModesEvent>* BSTSingletonSDMBase_pinstanceS_RequestHUDModesEvent;
extern uint64_t BSTSingletonSDMOpStaticBuffer_cBuffer_RequestHUDModesEvent[];
// The HUD mode request event's source.  src: reasoned (made in place on first use)
__forceinline BSTGlobalEvent::EventSource<RequestHUDModesEvent>* GetRequestHUDModesEventSource()
{
    if (!BSTSingletonSDMBase_pinstanceS_RequestHUDModesEvent) {
        BSTSingletonSDMBase_pinstanceS_RequestHUDModesEvent = new (BSTSingletonSDMOpStaticBuffer_cBuffer_RequestHUDModesEvent) BSTGlobalEvent::EventSource<RequestHUDModesEvent>(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->eventSources);
    }
    return BSTSingletonSDMBase_pinstanceS_RequestHUDModesEvent;
}

// The layers of switched-off input.  src: PC_PDB_2019 (class name)
class BSInputEnableManager {
public:
    // src: PC_PDB_2019 (bound name)
    void RegisterForUserEventEnabled(BSTEventSink<UserEventEnabledEvent>* sink);
};
// The input layer manager singleton.  src: PC_PDB_2019 (BSInputEnableManager* pinstanceS)
extern BSInputEnableManager* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;

// The loader of files in the background.  src: PC_PDB_2019 (class name)
class IOManager {
public:
    // src: PC_PDB_2019 (bound names)
    void Pause();
    void Resume();
};
// The IO manager singleton.  src: reasoned
extern IOManager* pIOManager_2;

// The HUD's helpers.  src: PC_PDB_2019 (namespace name)
namespace HUDMenuUtils {
    // src: PC_PDB_2019 (bound name)
    void InitializeMarkerDistances();
}

// The power armor's 3D parts on the HUD.  src: PC_PDB_2019 (class name)
class PowerArmorGeometry {
public:
    // src: PC_PDB_2019 (bound name)
    PowerArmorGeometry();
};
// The power armor geometry, made on first use, and its storage.  src: PC_PDB_2019 (pinstanceS, cBuffer)
extern PowerArmorGeometry* BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry;
extern uint64_t BSTSingletonSDMOpStaticBuffer_PowerArmorGeometry_QBuffer_cBuffer[];

// The HUD's 3D screen model.  src: PC_PDB_2019 (class name); layout src: reasoned (its renderer name at +10)
class HUDScreenModel {
public:
    uint8_t pad00[0x10];
    BSFixedString name;   // +10
};
// The HUD screen model singleton.  src: PC_PDB_2019 (HUDScreenModel* pinstanceS)
extern HUDScreenModel* BSTSingletonSDMBase_pinstanceS_HUDScreenModel;

class HUDComponentBase;
class HUDQuestVaultBoy;
class HUDObjectiveUpdates;
class HUDQuestUpdates;
class HUDTutorialText;
class HUDExperienceMeter;
class HUDMessages;
class HUDEnemyHealthMeter;
class HUDStealthMeter;
class FlashVaultBoyCondition;
class ExplosiveIndicators;
class DirectionalHitIndicators;
class HUDCrosshair;
class HUDRollover;
class FlashHitIndicator;
class HUDQuickContainer;
class HUDRadiationMeter;
class HUDLocationText;
class HUDPlayerHealthMeter;
class HUDCompass;
class HUDSubtitleText;
class HUDPerkVaultBoy;
class HUDCriticalMeter;
class HUDFlashLightWidget;
class HUDActionPointMeter;
class HUDActiveEffectsDisplay;
class HUDAmmoCounter;
class HUDExplosiveAmmoCounter;
class HUDPowerArmorLowBatterWarningText;
class HUDFatigueWarning;
class HUDFloatingQuestMarkers;

// The HUD.  src: PC_PDB_2019 (class name, bases and field names)
class HUDMenu : public GameMenuBase, public BSTEventSink<UserEventEnabledEvent>, public BSTEventSink<RequestHUDModesEvent> {
public:
    // src: PC_PDB_2019 (bound name)
    HUDMenu(const UIMessage& arMessage);
    virtual ~HUDMenu();

    // Whether the HUD shows the menus.  src: PC_PDB_2019 (enum name); value src: reasoned
    enum ShowMenuState {
        kShowMenu_None = 0,
    };

private:
    // src: PC_PDB_2019 (bound names)
    template <class T>
    void AddHUDObject(const char* path);
    void InitializeHUD();

public:
    BSTSmallArray<std::unique_ptr<HUDComponentBase>, 32> HUDObjectsA;   // +F0
    BSTArray<HUDModeType, BSTArrayHeapAllocator> HUDModesA;            // +200
    ShowMenuState eHUDShowMenuState;                                    // +218
};

// Builds the HUD: listens for HUD mode requests, loads its movie with the file loader paused, adds every part of
// the HUD, listens for input being switched on or off, makes the power armor parts on first use, and sets it up.
// src: PC_PDB_2019 0x141278970
HUDMenu::HUDMenu(const UIMessage&)
    : eHUDShowMenuState(kShowMenu_None)
{
    MemoryContextScope context(66);
    GetRequestHUDModesEventSource()->source.RegisterSink(this);
    uiMenuFlags |= 0x80c800;
    ucDepthPriority = 5;
    CustomRendererName = BSTSingletonSDMBase_pinstanceS_HUDScreenModel->name;
    pIOManager_2->Pause();
    HUDMenuUtils::InitializeMarkerDistances();
    if (BSTSingletonSDMBase_pinstanceS_BSScaleformManager->LoadMovie(*this, pUIMovie, "HUDMenu", "root1", Scaleform::GFx::Movie::kExactFit, 0.0f)) {
        BSGFxObject::make_unique_ptr(filterHolder, MenuObj);
        AddHUDObject<HUDQuestVaultBoy>("HUDNotificationsGroup_mc.QuestVaultBoy_mc");
        AddHUDObject<HUDObjectiveUpdates>("HUDNotificationsGroup_mc.ObjectiveUpdates_mc");
        AddHUDObject<HUDQuestUpdates>("HUDNotificationsGroup_mc.QuestUpdates_mc");
        AddHUDObject<HUDTutorialText>("HUDNotificationsGroup_mc.TutorialText_mc");
        AddHUDObject<HUDExperienceMeter>("HUDNotificationsGroup_mc.XPMeter_mc");
        AddHUDObject<HUDMessages>("HUDNotificationsGroup_mc.Messages_mc");
        AddHUDObject<HUDEnemyHealthMeter>("TopCenterGroup_mc.EnemyHealthMeter_mc");
        AddHUDObject<HUDStealthMeter>("TopCenterGroup_mc.StealthMeter_mc");
        AddHUDObject<FlashVaultBoyCondition>("TopRightGroup_mc.VaultBoyCondition_mc");
        AddHUDObject<ExplosiveIndicators>("CenterGroup_mc.ExplosiveIndicatorBase_mc");
        AddHUDObject<DirectionalHitIndicators>("CenterGroup_mc.DirectionalHitIndicatorBase_mc");
        AddHUDObject<HUDCrosshair>("CenterGroup_mc.HUDCrosshair_mc");
        AddHUDObject<HUDRollover>("CenterGroup_mc.RolloverWidget_mc");
        AddHUDObject<FlashHitIndicator>("CenterGroup_mc.HitIndicator_mc");
        AddHUDObject<HUDQuickContainer>("CenterGroup_mc.QuickContainerWidget_mc");
        AddHUDObject<HUDRadiationMeter>("LeftMeters_mc.RadsMeter_mc");
        AddHUDObject<HUDLocationText>("LeftMeters_mc.LocationText_mc.RegionText");
        AddHUDObject<HUDPlayerHealthMeter>("LeftMeters_mc.HPMeter_mc");
        AddHUDObject<HUDCompass>("BottomCenterGroup_mc.CompassWidget_mc");
        AddHUDObject<HUDSubtitleText>("BottomCenterGroup_mc.SubtitleText_mc");
        AddHUDObject<HUDPerkVaultBoy>("BottomCenterGroup_mc.PerkVaultBoy_mc");
        AddHUDObject<HUDCriticalMeter>("BottomCenterGroup_mc.CritMeter_mc");
        AddHUDObject<HUDFlashLightWidget>("RightMeters_mc.FlashLightWidget_mc");
        AddHUDObject<HUDActionPointMeter>("RightMeters_mc.ActionPointMeter_mc");
        AddHUDObject<HUDActiveEffectsDisplay>("RightMeters_mc.HUDActiveEffectsWidget_mc");
        AddHUDObject<HUDAmmoCounter>("RightMeters_mc.AmmoCount_mc");
        AddHUDObject<HUDExplosiveAmmoCounter>("RightMeters_mc.ExplosiveAmmoCount_mc");
        AddHUDObject<HUDPowerArmorLowBatterWarningText>("RightMeters_mc.PowerArmorLowBatteryWarning_mc");
        AddHUDObject<HUDFatigueWarning>("RightMeters_mc.FatigueWarning_mc");
        AddHUDObject<HUDFloatingQuestMarkers>("FloatingQuestMarkerBase");
    }
    BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->RegisterForUserEventEnabled(this);
    pIOManager_2->Resume();
    if (!BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry) {
        BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry = new (BSTSingletonSDMOpStaticBuffer_PowerArmorGeometry_QBuffer_cBuffer) PowerArmorGeometry();
    }
    InitializeHUD();
}
}   // namespace ns_HUDMenu_ctor

// @f4 0x141279160  game/interface/menus/HUDMenu.cpp:846
namespace ns_HUDMenu_OnHUDMessage_SetMode {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// An interned string.  src: f4decomp_symbols.json (BSFixedString constructors, destructor, QString)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* QString() const;

    const char* data;
};

// The name of a HUD mode.  src: PC_PDB_2019 HUDMenu (HUDModesA element type)
class HUDModeType : public BSFixedString {
public:
    explicit HUDModeType(const char* name) : BSFixedString(name) {}
};

// ArrayEqualFunctor<HUDModeType, HUDModeType>: compares with ==.
struct Unknown_EqualFunctor {
};

// A BSTArray<HUDModeType, BSTArrayHeapAllocator>.  src: PC_PDB_2019 HUDMenu (layout)
class Unknown_ModeArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(const HUDModeType& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(HUDModeType));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<HUDModeType*>(data) + index) HUDModeType(item);
        }
    }
};

// RemoveAllEqual<HUDModeType, ArrayEqualFunctor<HUDModeType, HUDModeType>, BSTArrayHeapAllocator, HUDModeType>:
// removes every item equal to the value and returns how many went.  src: f4decomp_symbols.json
uint32_t RemoveAllEqual_HUDModeType(Unknown_ModeArray& array, const HUDModeType& value, const Unknown_EqualFunctor& equal);

// The base of the HUD messages: a reference-counted UI message.  src: PC_PDB_2019 HUDData (bases)
class Unknown_DataBase {
public:
    virtual ~Unknown_DataBase();

    uint32_t refCount;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};


// GameMenuBase, the base of the game's menus (224 bytes).  src: PC_PDB_2019 GameMenuBase (size)
class Unknown_MenuBase {
public:
    virtual ~Unknown_MenuBase();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
};

class HUDComponentBase;

// A BSTSmallArray<std::unique_ptr<HUDComponentBase>, 32>.
struct Unknown_ComponentArray {
    uint32_t capacityAndFlag;
    union {
        HUDComponentBase** heap;
        HUDComponentBase* local[32];
    };
    BSTArrayBase base;
};

// The HUD.  src: PC_PDB_2019 HUDMenu (layout)
class HUDMenu : public Unknown_MenuBase {
private:
    void OnHUDModeChanged();
    void OnHUDMessage_SetMode(const HUDData& arHUDData);

    void* userEventEnabledSink;
    void* requestHUDModesSink;
    Unknown_ComponentArray HUDObjectsA;
    Unknown_ModeArray HUDModesA;
    uint32_t eHUDShowMenuState;
};

// Switches the HUD mode named by the message on (bFlag set) or off.
// src: PC_PDB_2019 0x141279160
void HUDMenu::OnHUDMessage_SetMode(const HUDData& arHUDData)
{
    HUDModeType newMode(arHUDData.FixedStringData.QString());
    Unknown_EqualFunctor equal;
    uint32_t removed = RemoveAllEqual_HUDModeType(HUDModesA, newMode, equal);
    if (arHUDData.bFlag) {
        HUDModesA.Add(newMode);
    }
    if (removed != 0 || arHUDData.bFlag) {
        OnHUDModeChanged();
    }
}
}   // namespace ns_HUDMenu_OnHUDMessage_SetMode

// @f4 0x141279260  game/interface/menus/HUDMenu.cpp:868
namespace ns_HUDMenu_AdvanceMovie {
// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};


// A menu.  src: PC_PDB_2019 (class name and virtual order)
class IMenu : public SWFToCodeFunctionHandler {
public:
    virtual void ProcessMessage(void* message);
    // src: PC_PDB_2019 (bound name)
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
};

// The base of the game's menus.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
};

// The HUD.  src: PC_PDB_2019 (class name)
class HUDMenu : public GameMenuBase {
public:
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);

private:
    // src: PC_PDB_2019 (bound name)
    void UpdateHUD();
};

// Advances the HUD: updates its parts, then its movie, with the HUD's memory context set.
// src: PC_PDB_2019 0x141279260
void HUDMenu::AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime)
{
    MemoryContextScope context(0x44);
    UpdateHUD();
    IMenu::AdvanceMovie(afTimeDelta, auiTime);
}
}   // namespace ns_HUDMenu_AdvanceMovie

// @f4 0x141279330  game/interface/menus/HUDMenu.cpp:466
#pragma push_macro("SF_INLINE")
namespace ns_HUDMenu_Call {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        int IValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        virtual ~ObjectInterface();
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool PushBack(void* data, const Value& value);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);

        // The movie the values belong to.  src: modding community (Scaleform SDK: pMovieRoot)
        class Movie* pMovieRoot;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    // src: PC_PDB_2019 (bound name; the game keeps it out of line)
    const Value& operator=(const Value& src);
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool IsString() const { return GetType() == VT_String; }
    bool IsUInt() const { return GetType() == VT_UInt; }
    bool IsInt() const { return GetType() == VT_Int; }
    bool IsNumber() const { return GetType() == VT_Number; }
    bool IsArray() const { return GetType() == VT_Array; }
    bool GetBool() const { return mValue.BValue; }
    int GetInt() const { return mValue.IValue; }
    unsigned int GetUInt() const { return mValue.UIValue; }
    double GetNumber() const { return mValue.NValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    SF_INLINE void SetNumber(double v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Number;
        mValue.NValue = v;
    }
    SF_INLINE void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }
    bool PushBack(const Value& value) { return pObjectInterface->PushBack(mValue.pData, value); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

class Movie;

// A call from a movie into game code.  src: PC_PDB_2019 (class name and layout)
class FunctionHandler {
public:
    struct Params {
        Value* pRetVal;
        Movie* pMovie;
        Value* pThis;
        Value* pArgsWithThisRef;
        Value* pArgs;
        unsigned int ArgCount;
        void* pUserData;
    };
};

}  // namespace GFx
}  // namespace Scaleform

// The engine's string.  src: PC_PDB_2019 (class name and layout)
template <class C, int N, class Policy>
class BSStringT {
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    ~BSStringT()
    {
        C* string = pString;
        if (string) {
            MemoryManager::GetSingleton().Deallocate(string, false);
            pString = 0;
        }
    }
    const C* c_str() const { return pString ? pString : ""; }
    C* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// The engine's shared string that keeps the case.  src: PC_PDB_2019 (class name)
class BSFixedStringCS {
public:
    // src: PC_PDB_2019 (bound names)
    BSFixedStringCS(const char* string);
    ~BSFixedStringCS();
    void* pData;
};

// The game's helpers for menus.  src: PC_PDB_2019 (namespace name)
namespace UIUtils {
    // src: PC_PDB_2019 (bound names)
    void PlayMenuSound(const char* sound);
    bool GetButtonHTMLFromUserEvent(const BSFixedStringCS& userEvent, BSString& html, unsigned int size);
    void CreateManagedString(Scaleform::GFx::Movie& movie, Scaleform::GFx::Value* value, const char* string);
}

// The heads-up display.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4: IMenu::uiMovie at
// +40)
class HUDMenu {
public:
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params& params);

    uint8_t pad08[0x38];
    Scaleform::GFx::Movie* uiMovie;   // +40
};

// Handles a call from the HUD's movie: the button text for a control, and menu sounds.
// src: PC_PDB_2019 0x141279330
void HUDMenu::Call(const Scaleform::GFx::FunctionHandler::Params& params)
{
    switch (static_cast<int>(reinterpret_cast<intptr_t>(params.pUserData))) {
    case 0:
        if (params.ArgCount == 1) {
            BSFixedStringCS arg1(params.pArgs[0].GetString());
            BSString arg2;
            UIUtils::GetButtonHTMLFromUserEvent(arg1, arg2, 14);
            UIUtils::CreateManagedString(*uiMovie, params.pRetVal, arg2.c_str());
        }
        break;
    case 1:
        if (params.ArgCount == 1 && params.pArgs[0].IsString()) {
            UIUtils::PlayMenuSound(params.pArgs[0].GetString());
        }
        break;
    }
}
}   // namespace ns_HUDMenu_Call
#pragma pop_macro("SF_INLINE")

// @f4 0x141279470  game/interface/menus/HUDMenu.cpp:944
namespace ns_HUDMenu_InitializeHUD {

struct PickRefStateChangedEvent
{
    bool a;
    bool b;
};

struct HUDReinitializedEvent
{
    bool a;
    bool b;
};

template <class T>
class BSTEventSource
{
public:
    uint8_t pad0[0x50];
    void Notify(const T& arEvent);
};

namespace BSTGlobalEvent
{
    template <class T>
    class EventSource
    {
    public:
        uint8_t pad0[0x10];
        BSTEventSource<T> source;
        EventSource(void* apArg);
    };
}

extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern "C" BSTGlobalEvent::EventSource<PickRefStateChangedEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent;
extern "C" uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PickRefStateChangedEvent[];
extern "C" BSTGlobalEvent::EventSource<HUDReinitializedEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_HUDReinitializedEvent;
extern "C" uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDReinitializedEvent[];

class HUDModeType
{
public:
    const char* name;
    bool operator!=(const HUDModeType& rhs) const { return name != rhs.name; }
};

namespace HUDMode
{
    const HUDModeType& QMovementDisabled();
    const HUDModeType& QPowerArmor();
    const HUDModeType& QLoading();
    const HUDModeType& QInsideMemory();
    const HUDModeType& QInvalid();
}

namespace nsHUDModes
{
    const HUDModeType& GetCharGenHUDMode(unsigned int auiVal);
}

namespace InterfaceStrings
{
    const BSFixedString& QLoadingMenu();
}

namespace Interface3D
{
    class Renderer
    {
    public:
        uint8_t pad0[0x48];
        float m_f48;
        static Renderer* GetByName(const BSFixedString& arName);
    };
}

extern "C" UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;

__forceinline UI* GetUI()
{
    return BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
}

extern "C" BSInputEnableManager* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;

class Actor;
template <class T> class NiPointer;

namespace PowerArmor
{
    bool QActorInPowerArmor(const Actor& arActor);
}

class VertibirdMenu
{
public:
    static void OnBeginFastTravel();
};

template <unsigned int A = 21, unsigned int B = 5>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& o) { this->m_handle = o.m_handle; }
    BSPointerHandle() {}
};

class SitWaitMenu
{
public:
    static void OnEnterFurniture(BSPointerHandle<TESObjectREFR> aHandle);
};

extern "C" const uint32_t BSUntypedPointerHandle_21_5_hNull;
extern "C" void* PassengerMountCanFastTravel_DO_pForm;
extern "C" float fHUDOpacity_uValue_str;

struct BSIntrusiveRefCountedBase
{
    virtual void v0();
    virtual void DeleteThis();
    volatile long m_refCount; // +0x08
    void DecRef()
    {
        if ((_InterlockedExchangeAdd(&m_refCount, -1) - 1 & 0x3ff) == 0)
            DeleteThis();
    }
};

struct KeywordHolder
{
    virtual void v0();
    virtual bool HasKeyword(void* apKeyword, uint32_t aUnk);
};

class AIProcess
{
public:
    BSPointerHandle<TESObjectREFR> GetOccupiedFurniture();
};

class Actor
{
public:
    uint8_t pad0[0x20];
    BSIntrusiveRefCountedBase m_ref; // +0x20
    uint8_t pad30[0x20];
    KeywordHolder m_keywords; // +0x50
    uint8_t pad58[0xd8];
    uint32_t m_flags130; // +0x130
    uint8_t pad134[0x1cc];
    AIProcess* m_process; // +0x300
    uint8_t pad308[0xaf0];
    uint32_t m_df8; // +0xdf8
    uint32_t m_dfc; // +0xdfc

    __forceinline AIProcess* GetProcess() const { return m_process; }
    bool GetMount(NiPointer<Actor>& arOut) const;
};

extern "C" Actor* pPlayer_2;

template <class T>
class NiPointer
{
public:
    T* m_pObject;
    NiPointer(T* apObj = 0) : m_pObject(apObj) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->m_ref.DecRef();
    }
    T* operator->() const { return m_pObject; }
    operator bool() const { return m_pObject != 0; }
};


template <class T, class Alloc = BSTArrayHeapAllocator>
class BSTArray
{
public:
    void* data;
    uint32_t cap;
    uint32_t pad;
    uint32_t size;
    uint32_t Add(const T& arVal);
};

class HUDMenu
{
public:
    uint8_t pad0[0x48];
    BSFixedString m_unk48; // +0x48
    uint8_t pad50[0x1b0];
    BSTArray<HUDModeType, BSTArrayHeapAllocator> HUDModesA; // +0x200

private:
    void SetHUDColor();
    void OnHUDModeChanged();
    // src: PC_PDB_2019 0x141279470
    void InitializeHUD();
};

__forceinline BSTGlobalEvent::EventSource<PickRefStateChangedEvent>* GetPickRefSource()
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent)
        BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent = new (BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PickRefStateChangedEvent) BSTGlobalEvent::EventSource<PickRefStateChangedEvent>(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
    return BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent;
}

__forceinline BSTGlobalEvent::EventSource<HUDReinitializedEvent>* GetHudReinitSource()
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_HUDReinitializedEvent)
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDReinitializedEvent = new (BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDReinitializedEvent) BSTGlobalEvent::EventSource<HUDReinitializedEvent>(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
    return BSTSingletonSDMBase_pinstanceS_EventSource_HUDReinitializedEvent;
}

// src: PC_PDB_2019 0x141279470
void HUDMenu::InitializeHUD()
{
    PickRefStateChangedEvent ev1 = { true, true };
    GetPickRefSource()->source.Notify(ev1);

    Interface3D::Renderer* pRenderer = Interface3D::Renderer::GetByName(m_unk48);
    if (pRenderer)
        pRenderer->m_f48 = fHUDOpacity_uValue_str;

    SetHUDColor();
    GetUI()->UpdateControllerType();

    if (!BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->UserEventEnabled(1))
        HUDModesA.Add(HUDMode::QMovementDisabled());
    if (PowerArmor::QActorInPowerArmor(*pPlayer_2))
        HUDModesA.Add(HUDMode::QPowerArmor());
    if (GetUI()->GetMenuOpen(InterfaceStrings::QLoadingMenu()))
        HUDModesA.Add(HUDMode::QLoading());
    if (pPlayer_2->m_dfc & 1)
        HUDModesA.Add(HUDMode::QInsideMemory());

    const HUDModeType& charGenMode = nsHUDModes::GetCharGenHUDMode(pPlayer_2->m_df8);
    if (charGenMode != HUDMode::QInvalid())
        HUDModesA.Add(charGenMode);

    OnHUDModeChanged();

    {
        NiPointer<Actor> spmount;
        if (pPlayer_2->GetMount(spmount))
        {
            uint32_t t = (spmount->m_flags130 >> 14) & 7;
            if (t != 0 && t != 5 && spmount->m_keywords.HasKeyword(PassengerMountCanFastTravel_DO_pForm, 0))
                VertibirdMenu::OnBeginFastTravel();
        }
    }

    if (pPlayer_2->GetProcess() && pPlayer_2->GetProcess()->GetOccupiedFurniture().m_handle != BSUntypedPointerHandle_21_5_hNull)
        SitWaitMenu::OnEnterFurniture(pPlayer_2->GetProcess()->GetOccupiedFurniture());

    HUDReinitializedEvent ev2 = { true, true };
    GetHudReinitSource()->source.Notify(ev2);
}
}   // namespace ns_HUDMenu_InitializeHUD

// @f4 0x1412799d0  game/interface/menus/HUDMenu.cpp:1131
namespace ns_PowerArmorHUDMenu_ctor {
extern __declspec(thread) int32_t etMemContextS;

struct AutoMemContext
{
    int32_t oldContext;
    AutoMemContext(int32_t ctx)
    {
        oldContext = etMemContextS;
        etMemContextS = ctx;
    }
    ~AutoMemContext()
    {
        etMemContextS = oldContext;
    }
};

struct HUDModeEvent {};
struct RequestHUDModesEvent
{
    void* menu;
    RequestHUDModesEvent(void* m) : menu(m) {}
};

namespace Scaleform
{
    namespace GFx
    {
        class Value
        {
        public:
            uint64_t unk00;
            uint64_t unk08;
        };

        class Movie
        {
        public:
            enum ScaleModeType
            {
                SM_NoScale = 2
            };
        };
    }

    template <class T>
    class Ptr
    {
    public:
        T* pObject;
    };
}

class UIMessage
{
public:
    virtual ~UIMessage();
    BSFixedString Menu;
    int32_t eType;
};



class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();
};

class BSGFxDisplayObject
{
public:
    virtual ~BSGFxDisplayObject();
    Scaleform::GFx::Value val;
};

class BSGFxShaderFXTarget : public BSGFxDisplayObject
{
public:
};

class BSGFxObject
{
public:
    template <class T, class U>
    static void make_unique_ptr(std::unique_ptr<T>& out, U& val);
};

class HUDComponentBase
{
public:
    virtual ~HUDComponentBase();
};

class PowerArmorHUDCompass : public HUDComponentBase
{
public:
    PowerArmorHUDCompass(const Scaleform::GFx::Value& val, const char* name);
    uint64_t pObjectInterface;
};

struct ComponentsArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
    uint32_t Add(HUDComponentBase* item)
    {
        uint32_t cap = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = AddUninitialized(functor, cap, 8);
        if (idx != 0xFFFFFFFF)
        {
            HUDComponentBase** slot = static_cast<HUDComponentBase**>(data) + idx;
            if (slot)
                *slot = item;
        }
        return idx;
    }
};

class GameMenuBase : public SWFToCodeFunctionHandler, public BSInputEventUser
{
protected:
    GameMenuBase();
public:
    virtual ~GameMenuBase();

    uint64_t unk18;
    Scaleform::GFx::Value gfxValue20;
    uint64_t MenuObj_mValue;
    uint64_t MenuObj_DataAux;
    Scaleform::Ptr<Scaleform::GFx::Movie> uiMovie;
    BSFixedString menuName;
    uint64_t MenuName_pData;
    uint32_t menuFlags;
    uint32_t AdvanceWithoutRenderCount_Value;
    uint32_t unk60;
    uint8_t depthPriority;
    uint64_t unk68;
    ComponentsArray components;
    std::unique_ptr<BSGFxShaderFXTarget> shaderTarget;
    uint64_t pButtonHintBar_mc__Myptr;
    uint64_t CachedColorFXInfosA_pBuffer;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t CachedBackgroundFXInfosA_pBuffer;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t MenuHUDMode_AlignedBuffer;
    uint64_t unkd8;
};

class BSScaleformManager
{
public:
    bool LoadMovie(IMenu& menu, Scaleform::Ptr<Scaleform::GFx::Movie>& movie, const char* name, const char* root, Scaleform::GFx::Movie::ScaleModeType scaleMode, float scale);
};

extern BSScaleformManager* BSTSingletonSDMBase_pinstanceS_BSScaleformManager;

namespace BSTGlobalEvent
{
    template <class T>
    class EventSource
    {
    public:
        EventSource(void* killSource);
        uint64_t unk00;
        uint64_t unk08;
        BSTEventSource<T> source;
    };
}

struct GlobalEventHub
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t killSource;
};

extern GlobalEventHub* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern BSTGlobalEvent::EventSource<HUDModeEvent>* BSTSingletonSDMBase_pinstanceS_HUDModeEvent;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_HUDModeEvent;
extern BSTGlobalEvent::EventSource<RequestHUDModesEvent>* BSTSingletonSDMBase_pinstanceS_RequestHUDModesEvent;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_RequestHUDModesEvent;

extern BSFixedString PowerArmorRendererStr;
extern int S47_HUDMenu;
extern void* atexit_anonymous_namespace_QPowerArmorRenderer_PowerArmorRendererStr;

void BSTEventSource_HUDModeEvent_RegisterSink(BSTEventSource<HUDModeEvent>* eventSource, BSTEventSink<HUDModeEvent>* sink);
void BSTEventSource_RequestHUDModesEvent_Notify(BSTEventSource<RequestHUDModesEvent>* eventSource, const RequestHUDModesEvent& ev);
void BSFixedString_ctor_char(BSFixedString* str, const char* text);
void atexit_atonexit(void* arg);
void BSFixedString_operator_assign(BSFixedString* dest, const BSFixedString* src);

class PowerArmorHUDMenu : public GameMenuBase, public BSTEventSink<HUDModeEvent>
{
public:
    PowerArmorHUDMenu(const UIMessage& __formal);
    std::unique_ptr<HUDComponentBase> spPowerArmorCompass;
};

// src: PC_PDB_2019 0x1412799d0
PowerArmorHUDMenu::PowerArmorHUDMenu(const UIMessage& __formal)
    : GameMenuBase()
    , spPowerArmorCompass()
{
    AutoMemContext memCtx(0x42);

    BSTGlobalEvent::EventSource<HUDModeEvent>* hudSource = BSTSingletonSDMBase_pinstanceS_HUDModeEvent;
    if (!hudSource)
    {
        hudSource = new (&BSTSingletonSDMOpStaticBuffer_cBuffer_HUDModeEvent) BSTGlobalEvent::EventSource<HUDModeEvent>(&BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->killSource);
        BSTSingletonSDMBase_pinstanceS_HUDModeEvent = hudSource;
    }
    BSTEventSource_HUDModeEvent_RegisterSink(&hudSource->source, this);

    int guard = S47_HUDMenu;
    menuFlags |= 0x80c800;
    if (!(guard & 1))
    {
        S47_HUDMenu = guard | 1;
        BSFixedString_ctor_char(&PowerArmorRendererStr, "PowerArmorRenderer");
        atexit_atonexit(&atexit_anonymous_namespace_QPowerArmorRenderer_PowerArmorRendererStr);
    }
    BSFixedString_operator_assign(&menuName, &PowerArmorRendererStr);
    depthPriority = 5;

    BSTSingletonSDMBase_pinstanceS_BSScaleformManager->LoadMovie(*reinterpret_cast<IMenu*>(this), uiMovie, "PowerArmorHUDMenu", "root1", Scaleform::GFx::Movie::SM_NoScale, 0.0f);
    BSGFxObject::make_unique_ptr(shaderTarget, gfxValue20);

    BSGFxShaderFXTarget* target = shaderTarget.get();
    const Scaleform::GFx::Value& val = target->val;
    void* mem = MemoryManager::Instance().Allocate(0x568, 0, false);
    PowerArmorHUDCompass* newCompass = 0;
    if (mem)
        newCompass = new (mem) PowerArmorHUDCompass(val, "CompassWidget_mc");
    spPowerArmorCompass = std::unique_ptr<HUDComponentBase>(newCompass);

    components.Add(spPowerArmorCompass.get());

    {
        RequestHUDModesEvent ev(this);
        BSTGlobalEvent::EventSource<RequestHUDModesEvent>* reqSource = BSTSingletonSDMBase_pinstanceS_RequestHUDModesEvent;
        if (!reqSource)
        {
            reqSource = new (&BSTSingletonSDMOpStaticBuffer_cBuffer_RequestHUDModesEvent) BSTGlobalEvent::EventSource<RequestHUDModesEvent>(&BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->killSource);
            BSTSingletonSDMBase_pinstanceS_RequestHUDModesEvent = reqSource;
        }
        BSTEventSource_RequestHUDModesEvent_Notify(&reqSource->source, ev);
    }
}
}   // namespace ns_PowerArmorHUDMenu_ctor

// @f4 0x14127ae00  game/interface/menus/HUDMenu.cpp:1493
namespace ns_PowerArmorGeometry_InitModels {
// src: PC_PDB_2019 0x14127ae00 (function name, local names)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, layouts; GetRenderer, QHUDRainRenderer)

// Private stand-ins until include/ has the types.

class BSStringPool
{
public:
    struct Entry;
};

// src: PDB 1.10.155 (member, the constructor, the destructor)
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

private:
    BSStringPool::Entry* pData;
};





// src: PDB 1.10.155 (members, the constructor and its parameters)
class NiUpdateData
{
public:
    NiUpdateData(float aTime = 0.0f, unsigned int aFlags = 0)
        : fTime(aTime), pCamera(0), Flags(aFlags), RenderObjects(0), FadeNodeDepth(0)
    {
    }

    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

// src: PDB 1.10.155 (member, Update, SetTranslate, SetScale and their parameters, GetObjectByName in slot 46); the
// other slots NiAVObject adds by their offset
class NiAVObject : public NiObjectNET
{
public:
    virtual void unknownVirtual140();
    virtual void unknownVirtual148();
    virtual void unknownVirtual150();
    virtual void unknownVirtual158();
    virtual void unknownVirtual160();
    virtual void unknownVirtual168();
    virtual NiAVObject* GetObjectByName(const BSFixedString& aName);
    virtual void unknownVirtual178();
    virtual void unknownVirtual180();
    virtual void unknownVirtual188();
    virtual void unknownVirtual190();
    virtual void unknownVirtual198();
    virtual void unknownVirtual1A0();
    virtual void unknownVirtual1A8();
    virtual void unknownVirtual1B0();
    virtual void unknownVirtual1B8();
    virtual void unknownVirtual1C0();
    virtual void unknownVirtual1C8();

    void Update(NiUpdateData& arData);

    void SetTranslate(float x, float y, float z)
    {
        m_kLocal.m_Translate.x = x;
        m_kLocal.m_Translate.y = y;
        m_kLocal.m_Translate.z = z;
    }

    // the scale is kept as its magnitude, as the game's own copy of SetScale shows
    void SetScale(float fScale) { m_kLocal.m_fScale = static_cast<float>(fabs(fScale)); }

    uint8_t unknown028[8];
    NiTransform m_kLocal;  // 30
};

// src: PDB 1.10.155 (DetachChild in slot 61); the other slots NiNode adds by their offset
class NiNode : public NiAVObject
{
public:
    virtual void unknownVirtual1D0();
    virtual void unknownVirtual1D8();
    virtual void unknownVirtual1E0();
    virtual void DetachChild(NiAVObject* apChild);
};


// src: PDB 1.10.155 (the array's layout: the allocator's block, then the element count; operator[])
template <class T, class Storage>
class BSTArray : protected Storage, public BSTArrayBase
{
public:
    T& operator[](unsigned int index) { return static_cast<T*>(this->data)[index]; }
};

// src: PDB 1.10.155 (member, Get)
template <class T>
class BSTAtomicValue
{
public:
    T Get() const { return Value; }

    T Value;
};

namespace BSResource
{
    // src: PDB 1.10.155 (enumerators)
    enum ResourceState
    {
        RS_NON_EXISTENT = 0,
        RS_SEARCHING = 0x10000000,
        RS_LOADING = 0x20000000,
        RS_AVAILABLE = 0x30000000,
        RS_RELEASING = 0x40000000,
        RS_FAILED = 0x50000000,
        RS_NOT_SEEN = 0x60000000,
        RS_DESTROYING = 0x70000000,
        RS_MASK = 0x70000000
    };

    // src: PDB 1.10.155 (enumerators)
    enum ErrorCode
    {
        EC_NONE = 0,
        EC_NOT_EXIST = 1,
        EC_INVALID_PATH = 2,
        EC_FILE_ERROR = 3,
        EC_INVALID_TYPE = 4,
        EC_MEMORY_ERROR = 5,
        EC_BUSY = 6,
        EC_INVALID_PARAM = 7,
        EC_UNSUPPORTED = 8
    };

    // src: PDB 1.10.155 (member, QCtrl)
    struct EntryBase
    {
        unsigned int QCtrl() const { return Ctrl.Get(); }

        uint8_t unknown000[0xC];
        BSTAtomicValue<volatile unsigned int> Ctrl;  // 0C
        uint8_t unknown010[8];
    };

    // src: PDB 1.10.155 (member, QData)
    template <class T, class Args>
    class Entry : public EntryBase
    {
    public:
        const T& QData() const { return Data; }

        uint8_t unknown018[8];
        T Data;  // 20
    };

    template <class Traits>
    class EntryDB;

    template <class Traits, class Database>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    // src: PDB 1.10.155 (member, operator!, operator->)
    template <class EntryType, class Database>
    class RHandleType
    {
    public:
        bool operator!() const { return pEntry == 0; }
        EntryType* operator->() const { return pEntry; }

        EntryType* pEntry;
    };

    // src: PDB 1.10.155 (function name and parameter): whether the handle's entry holds its data
    template <class EntryType, class Database>
    bool QAvailable(const RHandleType<EntryType, Database>& arHandle)
    {
        if (!arHandle)
            return false;
        const unsigned int uiState = arHandle->QCtrl() & RS_MASK;
        return uiState == RS_AVAILABLE || uiState == RS_RELEASING;
    }
}

// src: PDB 1.10.155 (enumerators)
enum ENUM_LOD_MULT
{
    LOD_MULT_NONE = 0
};

namespace BSModelDB
{
    // src: PDB 1.10.155 (members, the constructor)
    struct DBTraits
    {
        struct ArgsType
        {
            ArgsType()
                : eLODFadeMult(LOD_MULT_NONE), uiLoadLevel(0), bPrepareAfterLoad(true), bFaceGenModel(false),
                  bUseErrorMarker(true), bPerformProcess(true), bCreateFadeNode(false), bLoadTextures(true)
            {
            }

            ENUM_LOD_MULT eLODFadeMult;
            unsigned int uiLoadLevel;
            bool bPrepareAfterLoad : 1;
            bool bFaceGenModel : 1;
            bool bUseErrorMarker : 1;
            bool bPerformProcess : 1;
            bool bCreateFadeNode : 1;
            bool bLoadTextures : 1;
        };
    };

    BSResource::ErrorCode Demand(const char* apNameText, NiPointer<NiNode>& arResult, const DBTraits::ArgsType& arArgs);
}

class BSShaderUtil
{
public:
    static void SetTexturesCanDegrade(NiAVObject* apRoot, bool aCanDegrade);
};

// src: PDB 1.10.155 (enumerators)
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL = 0,
    IO_TASK_PRIORITY_VERY_HIGH = 1,
    IO_TASK_PRIORITY_HIGH = 2,
    IO_TASK_PRIORITY_MID = 3,
    IO_TASK_PRIORITY_LOW = 4,
    IO_TASK_PRIORITY_VERY_LOW = 5
};

// src: PDB 1.10.155 (enumerators)
enum UI_DEPTH_PRIORITY
{
    UIDP_UNDEFINED = 0,
    UIDP_3D_UNDER_HUD = 1,
    UIDP_BOOK = 2,
    UIDP_SCOPE = 3,
    UIDP_SWF_LOADER = 4,
    UIDP_HUD = 5,
    UIDP_STANDARD = 6
};

namespace Interface3D
{
    // src: PDB 1.10.155 (enumerators)
    enum BackgroundMode
    {
        BG_LIVE = 0,
        BG_STATIC = 1,
        BG_SOLID_COLOR = 2
    };

    enum OffscreenMenuSize
    {
        OM_PIPBOY = 0,
        OM_FULL_FRAME = 1,
        OM_FULL_FRAME_TEXT = 2
    };

    enum ScreenMode
    {
        SM_NONE = 0,
        SM_WORLD_ATTACHED = 1,
        SM_SCREEN_ATTACHED = 2
    };

    // src: PDB 1.10.155 (members, methods and their parameters)
    class Renderer
    {
    public:
        static Renderer* Create(const BSFixedString& astrName, UI_DEPTH_PRIORITY aeDepth, float aFOV,
                                bool aAlwaysRenderWhenEnabled);
        static Renderer* GetByName(const BSFixedString& astrName);

        void MainScreen_SetBackgroundMode(BackgroundMode aeMode);
        void MainScreen_SetScreenAttached3D(NiAVObject* apRoot3D);
        void MainScreen_SetPostAA(bool abVal) { bPostAA = abVal; }
        void MainScreen_SetOpacityAlpha(float aOpacityAlpha) { OpacityAlpha = aOpacityAlpha; }
        void MainScreen_SetClearDepthStencil(bool abClear) { bClearDepthStencilMainScreen = abClear; }
        void Offscreen_SetRenderTargetSize(OffscreenMenuSize aeSize);
        void Offscreen_SetDisplayMode(ScreenMode aeMode, const char* apScreenGeomName, const char* apScreenMaterialName);
        void Offscreen_SetClearRenderTarget(bool abClear) { bClearRenderTarget = abClear; }
        void Offscreen_SetClearDepthStencil(bool abClear) { bClearDepthStencilOffscreen = abClear; }

    private:
        uint8_t unknown000[0x48];
        float OpacityAlpha;                 // 48
        uint8_t unknown04C[4];
        bool bClearRenderTarget;            // 50
        bool bClearDepthStencilMainScreen;  // 51
        bool bClearDepthStencilOffscreen;   // 52
        bool bPostAA;                       // 53
    };
}

// src: PDB 1.10.155 (CreateBackgroundSimpleManager and its parameters)
class SimpleAnimationGraphManagerHolder
{
public:
    virtual ~SimpleAnimationGraphManagerHolder();

protected:
    bool CreateBackgroundSimpleManager(NiAVObject& ar3DForInfo, IO_TASK_PRIORITY aePriority);

    uint8_t unknown008[0x10];
};

// src: f4decomp symbol map (the two settings)
extern SettingT<INISettingCollection> sPowerArmorGeometryNif;
extern SettingT<INISettingCollection> sFlatModelMaterial;

// fHUDOpacity (src: PDB 1.10.155), read through its placeholder: the shared map does not name it
extern SettingT<INIPrefSettingCollection> fHUDOpacity;

// src: PC_PDB_2019 0x14127ae00 (class name); src: PDB 1.10.155 (members, methods)
class PowerArmorGeometry : public SimpleAnimationGraphManagerHolder
{
private:
    void InitModels();
    void InitializePAHUDGeom();
    Interface3D::Renderer* GetRenderer(const BSFixedString& astrName);

    uint8_t unknown018[0xD0];
    NiPointer<NiNode> spPADashDials;                                                // 0E8
    NiPointer<NiNode> spPipboyPAGlass;                                              // 0F0
    NiAVObject* pPADashLightSpot;                                                   // 0F8
    NiAVObject* pPADashLightScope;                                                  // 100
    NiAVObject* pPADashLightAux;                                                    // 108
    NiAVObject* pPADash;                                                            // 110
    NiAVObject* pPlane;                                                             // 118
    NiAVObject* pCompass;                                                           // 120
    BSTArray<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,
                                                       BSResource::EntryDBTraits<BSModelDB::DBTraits,
                                                                                 BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>,
                                     BSResource::EntryDB<BSModelDB::DBTraits> >,
             BSTArrayHeapAllocator> Queued3D;                                       // 128
    uint8_t unknown140[0x28];
    NiPointer<NiNode> spdbHUDRain;                                                  // 168
    uint8_t unknown170[5];
    bool bAmmoDirty;                                                                // 175
};

extern unsigned int S48_HUDMenu;    // QHUDRainRenderer's guard bit
extern BSFixedString HUDRainRendererStr;   // QHUDRainRenderer's HUDRainRendererStr (src: PDB 1.10.155)
void atexit_anonymous_namespace_QHUDRainRenderer_HUDRainRendererStr();                 // HUDRainRendererStr's destructor, run at exit

// src: PDB 1.10.155 (function name, the static's name; file-static in the original). The name of the HUD rain's
// renderer. The function-local static of QHUDRainRenderer, which the game inlines here, written out as the compiler
// generates it (guard bit, construction, registration), because the checker binds only placeholders.
static const BSFixedString& QHUDRainRenderer()
{
    if ((S48_HUDMenu & 1) == 0)
    {
        S48_HUDMenu |= 1;
        new (&HUDRainRendererStr) BSFixedString("HUDRainRenderer");
        atexit(atexit_anonymous_namespace_QHUDRainRenderer_HUDRainRendererStr);
    }
    return HUDRainRendererStr;
}

// src: PC_PDB_2019 0x14127bfe0 (function name, parameter name). The renderer of that name, created if there is none.
Interface3D::Renderer* PowerArmorGeometry::GetRenderer(const BSFixedString& astrName)
{
    Interface3D::Renderer* pRenderer = Interface3D::Renderer::GetByName(astrName);
    if (!pRenderer)
        pRenderer = Interface3D::Renderer::Create(astrName, UIDP_STANDARD, 0.0f, false);
    return pRenderer;
}

// Loads the power armor HUD's three models (the dashboard, the Pip-Boy's glass and the HUD rain), taking each from
// the queued loads when all three were queued and that one is available: finds the dashboard's parts and lights,
// places the glass, and puts the rain on its own screen-attached renderer.
void PowerArmorGeometry::InitModels()
{
    BSModelDB::DBTraits::ArgsType dbArgs;

    if (Queued3D.size == 3 && BSResource::QAvailable(Queued3D[0]))
        spPADashDials = Queued3D[0]->QData();
    else
        BSModelDB::Demand(sPowerArmorGeometryNif.uValue.str, spPADashDials, dbArgs);

    if (spPADashDials)
    {
        pPADash = spPADashDials->GetObjectByName(BSFixedString("PADash01:0"));
        pPlane = spPADashDials->GetObjectByName(BSFixedString("Plane001"));
        pCompass = spPADashDials->GetObjectByName(BSFixedString("Compass"));
        BSShaderUtil::SetTexturesCanDegrade(spPADashDials, false);
        pPADashLightSpot = spPADashDials->GetObjectByName(BSFixedString("DashLightSpot:0"));
        // the scope and aux lights take each other's node, as in the game
        pPADashLightScope = spPADashDials->GetObjectByName(BSFixedString("DashLightAux:0"));
        pPADashLightAux = spPADashDials->GetObjectByName(BSFixedString("DashLightScope:0"));
        CreateBackgroundSimpleManager(*spPADashDials, IO_TASK_PRIORITY_MID);
        InitializePAHUDGeom();
    }

    if (Queued3D.size == 3 && BSResource::QAvailable(Queued3D[1]))
    {
        spPipboyPAGlass = Queued3D[1]->QData();
    }
    else
    {
        dbArgs.bCreateFadeNode = true;
        BSModelDB::Demand("Interface/Objects/PADashPipboyScreen.nif", spPipboyPAGlass, dbArgs);
    }

    if (spPipboyPAGlass)
    {
        spPipboyPAGlass->SetTranslate(-0.5f, 325.0f, -37.0f);
        NiUpdateData updateData;
        spPipboyPAGlass->Update(updateData);
        BSShaderUtil::SetTexturesCanDegrade(spPipboyPAGlass, false);
    }

    if (Queued3D.size == 3 && BSResource::QAvailable(Queued3D[2]))
        spdbHUDRain = Queued3D[2]->QData();
    else
        BSModelDB::Demand("Effects/CameraAttachedFX/CameraAttach_WetArmorView.nif", spdbHUDRain, dbArgs);

    if (spdbHUDRain)
    {
        Interface3D::Renderer* pRenderer = GetRenderer(QHUDRainRenderer());
        pRenderer->MainScreen_SetScreenAttached3D(spdbHUDRain);
        spdbHUDRain->SetScale(0.57f);
        spdbHUDRain->SetTranslate(0.0f, 351.0f, 0.0f);
        NiUpdateData updateData2;
        spdbHUDRain->Update(updateData2);
        pRenderer->Offscreen_SetDisplayMode(Interface3D::SM_SCREEN_ATTACHED, 0, sFlatModelMaterial.uValue.str);
        pRenderer->Offscreen_SetClearRenderTarget(false);
        pRenderer->Offscreen_SetRenderTargetSize(Interface3D::OM_FULL_FRAME);
        pRenderer->MainScreen_SetPostAA(true);
        pRenderer->MainScreen_SetBackgroundMode(Interface3D::BG_LIVE);
        pRenderer->MainScreen_SetOpacityAlpha(fHUDOpacity.uValue.f);
        pRenderer->MainScreen_SetClearDepthStencil(false);
        pRenderer->Offscreen_SetClearDepthStencil(false);
        spPADashDials->DetachChild(spdbHUDRain);
    }

    if (spPADashDials)
    {
        NiUpdateData data;
        spPADashDials->Update(data);
    }

    bAmmoDirty = true;
}
}   // namespace ns_PowerArmorGeometry_InitModels

// @f4 0x14127bac0  game/interface/menus/HUDMenu.cpp:1358
namespace ns_PowerArmorGeometry_UpdateAmmoCount {
// src: PC_PDB_2019 0x14127bac0 (function name and the local ammoEvent)
// src: PDB 1.10.155 (class, struct, member, method and template argument names, the layouts of the stand-in types;
// untouched ranges are gaps named by their offset)

// The kit's BSFixedString.h declares no members yet (flag-only under Q5), so a private stand-in with the kit's layout
// carries the constructor this function calls.
namespace BSStringPool
{
    class Entry;
}

// src: PDB 1.10.155 (class BSFixedString, kit flag-only Q5)
class BSFixedString
{
public:
    BSFixedString(const char* apData);
    BSStringPool::Entry* pData;
};



// src: PDB 1.10.155 (class template BSTOptional: the aligned buffer, hasValue and the members used: the constructors,
// the destructor, operator=, ClearValue, QValue, QHasValue, Create, DestructValue, QBuffer, OnCreated and OnDestructed),
// with the bodies of the game's own copies of the PlayerAmmoCounts instance
template <class TOptVal>
class BSTOptional
{
public:
    BSTOptional() : hasValue(false) {}
    BSTOptional(const BSTOptional& arRHS) : hasValue(false)
    {
        if (arRHS.hasValue)
            Create(arRHS.QValue());
    }
    ~BSTOptional() { ClearValue(); }

    BSTOptional& operator=(const BSTOptional& arRHS)
    {
        if (&arRHS != this)
        {
            if (arRHS.hasValue)
            {
                if (hasValue)
                    QValue() = arRHS.QValue();
                else
                    Create(arRHS.QValue());
            }
            else
            {
                ClearValue();
            }
        }
        return *this;
    }

    void ClearValue()
    {
        if (hasValue)
            DestructValue();
    }
    TOptVal& QValue() { return *static_cast<TOptVal*>(QBuffer()); }
    const TOptVal& QValue() const { return *static_cast<const TOptVal*>(QBuffer()); }
    bool QHasValue() const { return hasValue; }

private:
    void Create(const TOptVal& arValue)
    {
        new (QBuffer()) TOptVal(arValue);
        OnCreated();
    }
    void DestructValue()
    {
        QValue().~TOptVal();
        OnDestructed();
    }
    const void* QBuffer() const { return &AlignedBuffer; }
    void* QBuffer() { return &AlignedBuffer; }
    void OnCreated() { hasValue = true; }
    void OnDestructed() { hasValue = false; }

    typename std::aligned_storage<sizeof(TOptVal), std::alignment_of<TOptVal>::value>::type AlignedBuffer;
    bool hasValue;
};

// src: PDB 1.10.155 (enumeration CopyEventDataAction and its operator&). A scoped enumeration: the PDB's
// GetEventReceivedAction, also at namespace scope, uses two of the same enumerator names, and the operator exists.
enum class CopyEventDataAction
{
    DO_NOT_CLEAR = 0,
    CLEAR_EVENT_RECEIVED_FLAG = 1,
    CLEAR_EVENT_VALUE = 2,
    CLEAR_FLAG_AND_VALUE = 3
};

// src: PDB 1.10.155 (the enumeration's operator&)
inline unsigned int operator&(CopyEventDataAction aLHS, CopyEventDataAction aRHS)
{
    return static_cast<unsigned int>(aLHS) & static_cast<unsigned int>(aRHS);
}

// src: PDB 1.10.155 (class template BSTValueEvent: the member; the typedef of its value type is ours)
template <class TEventVal>
class BSTValueEvent
{
public:
    typedef TEventVal ValueType;

private:
    BSTOptional<TEventVal> OptionalValue;
};

// src: PDB 1.10.155 (class PlayerAmmoCountEvent: its base)
class PlayerAmmoCountEvent : public BSTValueEvent<PlayerAmmoCounts>
{
};

// src: PDB 1.10.155 (class template BSTValueEventSink over the kit's BSTEventSink: its nested class BSTEventValueData,
// the members and CopyEventData)
template <class TSinkEvent>
class BSTValueEventSink : public BSTEventSink<TSinkEvent>
{
public:
    class BSTEventValueData
    {
        // The PDB's labels imply this friend: the members below are private, and the sink's CopyEventData writes them.
        friend class BSTValueEventSink;

    public:
        const typename TSinkEvent::ValueType& QValue() const { return OptionalValue.QValue(); }
        bool QHasValue() const { return OptionalValue.QHasValue(); }
        bool QEventReceived() const { return EventReceived; }

    private:
        BSTOptional<typename TSinkEvent::ValueType> OptionalValue;
        bool EventReceived;
    };

    BSTEventValueData CopyEventData(CopyEventDataAction eActionFlag)
    {
        BSAutoLock<BSSpinLock> lock(DataLock);
        BSTEventValueData data(EventDataStruct);
        if (0 != (eActionFlag & CopyEventDataAction::CLEAR_EVENT_RECEIVED_FLAG))
            EventDataStruct.EventReceived = false;
        if (0 != (eActionFlag & CopyEventDataAction::CLEAR_EVENT_VALUE))
            EventDataStruct.OptionalValue.ClearValue();
        return data;
    }

private:
    BSTEventValueData EventDataStruct;
    BSSpinLock DataLock;
};

template <class TArrElem> class BSScrapArray;
template <class TSmartVal, template <class> class TSmartRef> class BSTSmartPointer;
template <class TRefObj> struct BSTSmartPointerIntrusiveRefCount;

// The kit's IAnimationGraphManagerHolder.h is flag-only under Q5, lacks SetGraphVariable and places several virtual
// functions in the wrong slots, so this private stand-in has the PDB's virtual functions in their vtable order, with
// the PDB's access labels, and the member this function calls. The overloads of GetGraphVariableImpl are declared in
// reverse, the order in which the compiler gives them the PDB's slots 16 to 21.
// src: PC_PDB_2019 0x14081d410 (SetGraphVariable); src: PDB 1.10.155 (the virtual functions and labels)
class IAnimationGraphManagerHolder
{
public:
    bool SetGraphVariable(const BSFixedString& arVariable, float afValue);

protected:
    virtual ~IAnimationGraphManagerHolder();                                    // slot 0 (+0x00)
    virtual bool NotifyAnimationGraphImpl(const BSFixedString&);                // slot 1 (+0x08)
    virtual void EventSuccessfullyProcessed();                                  // slot 2 (+0x10)

private:
    virtual void ModifyInitialAnimationStateImpl(const bool);                   // slot 3 (+0x18)
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&) const = 0;  // slot 4 (+0x20)
    virtual bool SetAnimationGraphManagerImpl(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&) = 0;  // slot 5 (+0x28)
    virtual bool PopulateGraphNodesToTarget(BSScrapArray<NiAVObject*>&) const;  // slot 6 (+0x30)
    virtual bool ConstructAnimationGraph(BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>&) = 0;  // slot 7 (+0x38)
    virtual bool InitializeAnimationGraphVariables(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>&) const;  // slot 8 (+0x40)
    virtual bool SetupAnimEventSinks(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>&);  // slot 9 (+0x48)
    virtual void DoFailedToLoadGraph() const;                                   // slot 10 (+0x50)
    virtual bool CreateAnimationChannels(BSScrapArray<BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount> >&);  // slot 11 (+0x58)
    virtual void PostCreateAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);  // slot 12 (+0x60)
    virtual void PostChangeAnimationManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&, const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);  // slot 13 (+0x68)
    virtual bool ShouldUpdateAnimation() const;                                 // slot 14 (+0x70)
    virtual unsigned int GetGraphVariableCacheSize() const;                     // slot 15 (+0x78)
    virtual bool GetGraphVariableImpl(const BSFixedString&, bool&) const;      // slot 21 (+0xa8)
    virtual bool GetGraphVariableImpl(const BSFixedString&, int&) const;       // slot 20 (+0xa0)
    virtual bool GetGraphVariableImpl(const BSFixedString&, float&) const;     // slot 19 (+0x98)
    virtual bool GetGraphVariableImpl(unsigned int, int&) const;               // slot 18 (+0x90)
    virtual bool GetGraphVariableImpl(unsigned int, bool&) const;              // slot 17 (+0x88)
    virtual bool GetGraphVariableImpl(unsigned int, float&) const;             // slot 16 (+0x80)
    virtual void PreUpdateAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&) const;  // slot 22 (+0xb0)
    virtual void PostUpdateAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&) const;  // slot 23 (+0xb8)
    virtual void PreLoadAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);  // slot 24 (+0xc0)
    virtual void PostLoadAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);  // slot 25 (+0xc8)
};

// src: PDB 1.10.155 (class SimpleAnimationGraphManagerHolder: base and size 0x18)
class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder
{
private:
    uint8_t unknown008[0x10];
};

// src: PC_PDB_2019 (class PowerArmorGeometry; size 0x178)
class PowerArmorGeometry : public SimpleAnimationGraphManagerHolder
{
private:
    void UpdateAmmoCount();

    uint8_t unknown018[0x30];
    BSTValueEventSink<PlayerAmmoCountEvent> NextAmmoCount;  // 48
    uint8_t unknown068[0x10d];
    bool bAmmoDirty;                                        // 175
    uint8_t unknown176[0x2];
};

// PowerArmorGeometry's singleton instance pointer, read at its use through its placeholder because the checker binds
// only placeholders (src: PDB 1.10.155; no map name).
extern PowerArmorGeometry* BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry;

// The placeholders of the six counter-name helpers' function-local statics: each static BSFixedString, its guard word
// and the game's thunk that destroys it at exit (src: PDB 1.10.155; no map names).
extern BSFixedString fHUD_ClipCounterOnesStr;
extern uint32_t S29_HUDMenu;
void atexit_anonymous_namespace_QfHUD_ClipCounterOnes_fHUD_ClipCounterOnesStr();
extern BSFixedString fHUD_ClipCounterTensStr;
extern uint32_t S28_HUDMenu;
void atexit_anonymous_namespace_QfHUD_ClipCounterTens_fHUD_ClipCounterTensStr();
extern BSFixedString fHUD_ClipCounterHundsStr;
extern uint32_t S27_HUDMenu;
void atexit_anonymous_namespace_QfHUD_ClipCounterHunds_fHUD_ClipCounterHundsStr();
extern BSFixedString fHUD_AmmoCounterOnesStr;
extern uint32_t S32_HUDMenu;
void atexit_anonymous_namespace_QfHUD_AmmoCounterOnes_fHUD_AmmoCounterOnesStr();
extern BSFixedString fHUD_AmmoCounterTensStr;
extern uint32_t S31_HUDMenu;
void atexit_anonymous_namespace_QfHUD_AmmoCounterTens_fHUD_AmmoCounterTensStr();
extern BSFixedString fHUD_AmmoCounterHundsStr;
extern uint32_t S30_HUDMenu;
void atexit_anonymous_namespace_QfHUD_AmmoCounterHunds_fHUD_AmmoCounterHundsStr();

namespace
{
    // The function-local static of this function, written out as the compiler generates it (guard bit, construction,
    // registration), because the checker binds only placeholders.
    // src: PDB 1.10.155 (the helper and its function-local static BSFixedString fHUD_ClipCounterOnesStr)
    inline const BSFixedString& QfHUD_ClipCounterOnes()
    {
        if ((S29_HUDMenu & 1) == 0)
        {
            S29_HUDMenu |= 1;
            new (&fHUD_ClipCounterOnesStr) BSFixedString("fHUD_ClipCounterOnes");
            atexit(atexit_anonymous_namespace_QfHUD_ClipCounterOnes_fHUD_ClipCounterOnesStr);
        }
        return fHUD_ClipCounterOnesStr;
    }

    // The function-local static of this function, written out as the compiler generates it (guard bit, construction,
    // registration), because the checker binds only placeholders.
    // src: PDB 1.10.155 (the helper and its function-local static BSFixedString fHUD_ClipCounterTensStr)
    inline const BSFixedString& QfHUD_ClipCounterTens()
    {
        if ((S28_HUDMenu & 1) == 0)
        {
            S28_HUDMenu |= 1;
            new (&fHUD_ClipCounterTensStr) BSFixedString("fHUD_ClipCounterTens");
            atexit(atexit_anonymous_namespace_QfHUD_ClipCounterTens_fHUD_ClipCounterTensStr);
        }
        return fHUD_ClipCounterTensStr;
    }

    // The function-local static of this function, written out as the compiler generates it (guard bit, construction,
    // registration), because the checker binds only placeholders.
    // src: PDB 1.10.155 (the helper and its function-local static BSFixedString fHUD_ClipCounterHundsStr)
    inline const BSFixedString& QfHUD_ClipCounterHunds()
    {
        if ((S27_HUDMenu & 1) == 0)
        {
            S27_HUDMenu |= 1;
            new (&fHUD_ClipCounterHundsStr) BSFixedString("fHUD_ClipCounterHunds");
            atexit(atexit_anonymous_namespace_QfHUD_ClipCounterHunds_fHUD_ClipCounterHundsStr);
        }
        return fHUD_ClipCounterHundsStr;
    }

    // The function-local static of this function, written out as the compiler generates it (guard bit, construction,
    // registration), because the checker binds only placeholders.
    // src: PDB 1.10.155 (the helper and its function-local static BSFixedString fHUD_AmmoCounterOnesStr)
    inline const BSFixedString& QfHUD_AmmoCounterOnes()
    {
        if ((S32_HUDMenu & 1) == 0)
        {
            S32_HUDMenu |= 1;
            new (&fHUD_AmmoCounterOnesStr) BSFixedString("fHUD_AmmoCounterOnes");
            atexit(atexit_anonymous_namespace_QfHUD_AmmoCounterOnes_fHUD_AmmoCounterOnesStr);
        }
        return fHUD_AmmoCounterOnesStr;
    }

    // The function-local static of this function, written out as the compiler generates it (guard bit, construction,
    // registration), because the checker binds only placeholders.
    // src: PDB 1.10.155 (the helper and its function-local static BSFixedString fHUD_AmmoCounterTensStr)
    inline const BSFixedString& QfHUD_AmmoCounterTens()
    {
        if ((S31_HUDMenu & 1) == 0)
        {
            S31_HUDMenu |= 1;
            new (&fHUD_AmmoCounterTensStr) BSFixedString("fHUD_AmmoCounterTens");
            atexit(atexit_anonymous_namespace_QfHUD_AmmoCounterTens_fHUD_AmmoCounterTensStr);
        }
        return fHUD_AmmoCounterTensStr;
    }

    // The function-local static of this function, written out as the compiler generates it (guard bit, construction,
    // registration), because the checker binds only placeholders.
    // src: PDB 1.10.155 (the helper and its function-local static BSFixedString fHUD_AmmoCounterHundsStr)
    inline const BSFixedString& QfHUD_AmmoCounterHunds()
    {
        if ((S30_HUDMenu & 1) == 0)
        {
            S30_HUDMenu |= 1;
            new (&fHUD_AmmoCounterHundsStr) BSFixedString("fHUD_AmmoCounterHunds");
            atexit(atexit_anonymous_namespace_QfHUD_AmmoCounterHunds_fHUD_AmmoCounterHundsStr);
        }
        return fHUD_AmmoCounterHundsStr;
    }
}

void PowerArmorGeometry::UpdateAmmoCount()
{
    BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData ammoEvent = NextAmmoCount.CopyEventData(CopyEventDataAction::CLEAR_EVENT_RECEIVED_FLAG);

    if (ammoEvent.QEventReceived() || bAmmoDirty)
    {
        bAmmoDirty = false;

        if (ammoEvent.QHasValue())
        {
            unsigned int uiClip = (ammoEvent.QValue().ClipAmmo > 999)
                                      ? 999
                                      : ammoEvent.QValue().ClipAmmo;

            // Q14: scaled clip ones digit float, kept for the bytes (the PDB lists no such local)
            const float fClipOnes = static_cast<float>(uiClip % 10) * 0.1f;
            BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry->SetGraphVariable(QfHUD_ClipCounterOnes(), fClipOnes);
            uiClip = (uiClip / 10) * 10;

            // Q14: scaled clip tens digit float, kept for the bytes (the PDB lists no such local)
            const float fClipTens = static_cast<float>(uiClip % 100) * 0.01f;
            BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry->SetGraphVariable(QfHUD_ClipCounterTens(), fClipTens);
            uiClip = (uiClip / 100) * 100;

            // Q14: scaled clip hundreds digit float, kept for the bytes (the PDB lists no such local)
            const float fClipHunds = static_cast<float>(uiClip % 1000) * 0.001f;
            BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry->SetGraphVariable(QfHUD_ClipCounterHunds(), fClipHunds);

            unsigned int uiReserve = (ammoEvent.QValue().ReserveAmmo > 999)
                                         ? 999
                                         : ammoEvent.QValue().ReserveAmmo;

            // Q14: scaled reserve ammo ones digit float, kept for the bytes (the PDB lists no such local)
            const float fAmmoOnes = static_cast<float>(uiReserve % 10) * 0.1f;
            BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry->SetGraphVariable(QfHUD_AmmoCounterOnes(), fAmmoOnes);
            uiReserve = (uiReserve / 10) * 10;

            // Q14: scaled reserve ammo tens digit float, kept for the bytes (the PDB lists no such local)
            const float fAmmoTens = static_cast<float>(uiReserve % 100) * 0.01f;
            BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry->SetGraphVariable(QfHUD_AmmoCounterTens(), fAmmoTens);
            uiReserve = (uiReserve / 100) * 100;

            // Q14: scaled reserve ammo hundreds digit float, kept for the bytes (the PDB lists no such local)
            const float fAmmoHunds = static_cast<float>(uiReserve % 1000) * 0.001f;
            BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry->SetGraphVariable(QfHUD_AmmoCounterHunds(), fAmmoHunds);
        }
        else
        {
            BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry->SetGraphVariable(QfHUD_ClipCounterOnes(), 1.0f);
            BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry->SetGraphVariable(QfHUD_ClipCounterTens(), 1.0f);
            BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry->SetGraphVariable(QfHUD_ClipCounterHunds(), 1.0f);
            BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry->SetGraphVariable(QfHUD_AmmoCounterOnes(), 1.0f);
            BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry->SetGraphVariable(QfHUD_AmmoCounterTens(), 1.0f);
            BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry->SetGraphVariable(QfHUD_AmmoCounterHunds(), 1.0f);
        }
    }
}
}   // namespace ns_PowerArmorGeometry_UpdateAmmoCount

// @f4 0x14127c020  game/interface/menus/HUDMenu.cpp:1587
namespace ns_PowerArmorGeometry_RequestPowerArmorGeometry {
class NiNode;


namespace BSModelDB
{
    struct DBTraits
    {
        struct ArgsType
        {
            uint32_t uiLODFadeMult;
            uint32_t uiFade;
            uint8_t bBit0 : 1;
            uint8_t bBit1 : 1;
            uint8_t bBit2 : 1;
            uint8_t bBit3 : 1;
            uint8_t bBit4 : 1;
            uint8_t bBit5 : 1;
            uint8_t bBit67 : 2;

            ArgsType()
                : uiLODFadeMult(0)
                , uiFade(0)
                , bBit0(1)
                , bBit1(0)
                , bBit2(1)
                , bBit3(1)
                , bBit4(0)
                , bBit5(1)
            {}
        };
    };
}

namespace BSResource
{
    enum ErrorCode
    {
        ErrorCode_None = 0
    };

    struct EntryBase
    {
    };

    class EntryDBBaseUtil
    {
    public:
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class Traits, class DB>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    template <class T, class CArgs>
    class Entry : public EntryBase
    {
    };

    template <class EntryT>
    class EntryQueue
    {
    public:
        uint64_t data[3];
        void Push(EntryT* apEntry);
    };

    template <class Traits>
    class EntryDB
    {
    public:
        typedef Entry<NiPointer<NiNode>, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs> EntryT;
        uint8_t pad0[0x88700];
        EntryQueue<EntryT> queues[512];
        volatile uint32_t queueIdx;

        EntryQueue<EntryT>& GetQueue(uint32_t auiIndex)
        {
            return queues[auiIndex & 0x1ff];
        }

        void Release(EntryT* apEntry)
        {
            if (EntryDBBaseUtil::ReleaseEntryAction(apEntry))
                GetQueue(queueIdx + 0x1ff).Push(apEntry);
        }
    };
}

typedef BSResource::EntryDB<BSModelDB::DBTraits> ModelEntryDB;
extern "C" ModelEntryDB* BSTSingletonSDMBase_pinstanceS_BSModelDB;

namespace BSResource
{
    template <class EntryT, class DB>
    class RHandleType
    {
    public:
        EntryT* pEntry;

        RHandleType() : pEntry(0) {}
        RHandleType(RHandleType&& arOther) : pEntry(arOther.pEntry)
        {
            arOther.pEntry = 0;
        }
        ~RHandleType()
        {
            EntryT* p = pEntry;
            if (p)
                BSTSingletonSDMBase_pinstanceS_BSModelDB->Release(p);
        }
    };
}

typedef BSResource::RHandleType<ModelEntryDB::EntryT, ModelEntryDB> ModelHandle;

namespace BSModelDB
{
    BSResource::ErrorCode Request(const char* apPath, ModelHandle& arHandle, const DBTraits::ArgsType& arArgs, uint32_t auiFlags);
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void PushBack(T&& arVal)
    {
        uint32_t uiCap = capacity;
        uint32_t idx = AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), uiCap, sizeof(T));
        T* pSlot = static_cast<T*>(data) + idx;
        if (pSlot)
            new (pSlot) T(static_cast<T&&>(arVal));
    }
};

extern "C" const char* sPowerArmorGeometryNif_uValue_str;

class PowerArmorGeometry
{
public:
    uint8_t pad0[0x128];
    BSTArray<ModelHandle> Queued3D;
    uint8_t pad140[0x36];
    bool bInitialized;

private:
    // src: PC_PDB_2019 0x14127c020
    void RequestPowerArmorGeometry();
};

// src: PC_PDB_2019 0x14127c020
void PowerArmorGeometry::RequestPowerArmorGeometry()
{
    BSModelDB::DBTraits::ArgsType dbArgs;
    ModelHandle hPAHUDSource3D;
    ModelHandle hPAHUDRain3D;
    ModelHandle hPAHUDPipboyScreen3D;

    BSModelDB::Request(sPowerArmorGeometryNif_uValue_str, hPAHUDSource3D, dbArgs, 0);
    dbArgs.bBit4 = 1;
    BSModelDB::Request("Interface/Objects/PADashPipboyScreen.nif", hPAHUDPipboyScreen3D, dbArgs, 0);
    BSModelDB::Request("Effects/CameraAttachedFX/CameraAttach_WetArmorView.nif", hPAHUDRain3D, dbArgs, 0);

    Queued3D.PushBack(static_cast<ModelHandle&&>(hPAHUDSource3D));
    Queued3D.PushBack(static_cast<ModelHandle&&>(hPAHUDPipboyScreen3D));
    Queued3D.PushBack(static_cast<ModelHandle&&>(hPAHUDRain3D));
    bInitialized = true;
}
}   // namespace ns_PowerArmorGeometry_RequestPowerArmorGeometry

// @f4 0x14127c450  game/interface/menus/HUDMenu.cpp:1612
namespace ns_HUDPowerArmorLowBatterWarningText_ctor {
namespace Scaleform {
namespace GFx {

// A movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // Scaleform::GFx::Movie::CreateString  src: PC_PDB_2019 (bound name)
    void CreateString(class Value* value, const char* string);
};

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_Number = 5,
        VTC_ManagedBit = 0x40,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        const char* pString;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;

protected:
    // Leaves the value unset, for the game's GFxValue, whose constructor does not initialise it.  src: reasoned
    // (the game's code stores nothing before passing a new GFxValue to GetChildElement)
    struct NoInit {};
    Value(NoInit) {}
};

}  // namespace GFx
}  // namespace Scaleform

// The game's handle on a movie value.  src: PC_PDB_2019 (class name)
class GFxValue : public Scaleform::GFx::Value {
public:
    GFxValue() : Scaleform::GFx::Value(NoInit()) {}
};

// GetChildElement  // src: PC_PDB_2019 0x1420f0dc0
GFxValue* GetChildElement(GFxValue* parent, GFxValue& child, const char* name);

// A movie object the game holds (0x38 bytes: the value and its display data).  src: PC_PDB_2019 (class name);
// size src: reasoned (BSTSmallArrayHeapAllocator<0x118> holds five)
class BSGFxObject : public GFxValue {
public:
    // BSGFxObject::BSGFxObject  // src: PC_PDB_2019 (bound name)
    BSGFxObject(const Scaleform::GFx::Value& value);
    // BSGFxObject::GetMemberObjectByPath  // src: PC_PDB_2019 0x1420f0e00
    Scaleform::GFx::Value GetMemberObjectByPath(const char* path) const;
    // BSGFxObject::SetMemberBool  // src: PC_PDB_2019 0x1420f1130
    void SetMemberBool(const char* name, bool value);
    // BSGFxObject::GetMemberFloat  // src: PC_PDB_2019 0x1420f1020
    float GetMemberFloat(const char* name) const;
    // BSGFxObject::GetParentMovie  // src: PC_PDB_2019 (bound name)
    Scaleform::GFx::Movie& GetParentMovie();
    // BSGFxObject::Invoke  src: PC_PDB_2019 (bound name)
    bool Invoke(const char* name, Scaleform::GFx::Value* result, const Scaleform::GFx::Value* args, uint32_t argCount);

    uint8_t displayData[0x18];
};

// A display object of a movie.  src: PC_PDB_2019 (class name); layout src: reasoned (the vtable store at +0, the
// movie object at +8)
class BSGFxDisplayObject : public BSGFxObject {
public:
    // How a display object is created inside its parent.  src: PC_PDB_2019 (struct name); size src: reasoned
    struct DisplayObjectInit {
        uint8_t pad00[0x110];
    };

    // BSGFxDisplayObject::BSGFxDisplayObject  src: PC_PDB_2019 (bound name)
    BSGFxDisplayObject(const Scaleform::GFx::Value& value);
    virtual ~BSGFxDisplayObject();
    // BSGFxDisplayObject::SetText  src: PC_PDB_2019 (bound name)
    bool SetText(const char* text);
    uint8_t pad40[0x10];
};

template <class Event> class BSTEventSource;
enum BSEventNotifyControl {
    kContinue = 0,
};


// The HUD colours.  src: modding community (CommonLibF4)
enum HUDColorTypes {
    kNoColorMultiplier = 0,
    kMenuNoColorBackground = 1,
    kGameplayHUDColor = 2,
    kPlayerSetColor = 3,
    kPowerArmorColorOnly = 4,
    kWarningColor = 5,
    kAltWarningColor = 6,
    kCustomColor = 7,
};

enum BackgroundColorTypes {
    kBackgroundColorDefault = 0,
    kBackgroundColorStandard = 1,
};

// A BSTArray of pointers.  src: PC_PDB_2019 (class name BSTArray)
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    template <class U>
    uint32_t Add(const U& item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        if (index != (uint32_t)-1) {
            new (&data[index]) T(item);
        }
        return index;
    }
    uint32_t Add(T&& item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        new (&data[index]) T(static_cast<T&&>(item));
        return index;
    }
};

// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name); layout src: modding
// community (CommonLibF4: shaderFXObjects at +0x90)
class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    // BSGFxShaderFXTarget::BSGFxShaderFXTarget  // src: PC_PDB_2019 0x1420f1770
    BSGFxShaderFXTarget(const Scaleform::GFx::Value& value);
    // src: PC_PDB_2019 (bound name)
    BSGFxShaderFXTarget(BSGFxDisplayObject& parent, const BSGFxDisplayObject::DisplayObjectInit& init);
    virtual ~BSGFxShaderFXTarget();
    BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent& event, BSTEventSource<ApplyColorUpdateEvent>* source);

    // BSGFxShaderFXTarget::EnableShadedBackground  // src: PC_PDB_2019 0x1420f1c20
    void EnableShadedBackground(BackgroundColorTypes type, float alpha);
    // BSGFxShaderFXTarget::CreateAndSetFiltersToHUD  src: PC_PDB_2019 (bound name)
    void CreateAndSetFiltersToHUD(HUDColorTypes type, float alpha);

    uint8_t pad58[0x38];
    PointerArray<BSGFxShaderFXTarget*> shaderFXObjects;  // +90
    uint8_t padA8[0x8];
};

// The HUD modes a HUD part shows in.  src: PC_PDB_2019 (struct name)

// One part of the HUD.  src: PC_PDB_2019 (class name); size src: reasoned (the first member of each part at +0xF8)
class HUDComponentBase : public BSGFxShaderFXTarget {
public:
    // HUDComponentBase::HUDComponentBase  // src: PC_PDB_2019 0x140a22a70
    HUDComponentBase(const Scaleform::GFx::Value& value, const char* name, const HUDModeInitParams& params);

protected:
    // HUDComponentBase::SetDisplayWarningColor  src: PC_PDB_2019 (bound name)
    void SetDisplayWarningColor(bool warning);

public:

    uint8_t padB0[0x48];
};

// The HUD modes of each HUD part.  src: PC_PDB_2019 (namespace name)
namespace nsHUDModes {
    // src: PC_PDB_2019 (bound names)
    const HUDModeInitParams& QActionPointsMeterModesA();
}
// nsHUDModes::QExperienceMeterModesA  src: PC_PDB_2019 0x140a4f7e0
const HUDModeInitParams& nsHUDModes_QExperienceMeterModesA();
// nsHUDModes::QQuestUpdateModesA  src: PC_PDB_2019 0x140a4fa40
const HUDModeInitParams& nsHUDModes_QQuestUpdateModesA();

// nsHUDModes::QExplosiveAmmoTextModesA  src: PC_PDB_2019 0x140a4f860
const HUDModeInitParams& nsHUDModes_QExplosiveAmmoTextModesA();

// The power armor light's state.  src: PC_PDB_2019 (struct name)
struct PowerArmorLightData;

// The sinks of one event type.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSource {
public:
    // BSTEventSource::RegisterSink  src: PC_PDB_2019 (bound name)
    void RegisterSink(BSTEventSink<Event>* sink);
};

// Global events: one source for each event type.  src: PC_PDB_2019 (class name); layout src: RTTI (the KillSDM
// source at +0x10)
class BSTGlobalEvent {
public:
    // The source of one event type, made the first time a sink registers.  src: PC_PDB_2019 (class name); layout
    // src: RTTI (the event source at +0x10)
    template <class Event>
    class EventSource {
    public:
        // src: PC_PDB_2019 (bound name)
        EventSource(void* killSDMSource);

        uint8_t pad00[0x10];
        BSTEventSource<Event> source;   // +10
    };

    // Adds a sink to the global source of its event type, making the source first if needed.  src: PC_PDB_2019
    // (class name, template)
    template <class Event>
    static void RegisterSink(BSTEventSink<Event>* sink);

    virtual ~BSTGlobalEvent();
    uint8_t pad08[0x8];
    uint8_t killSDMSource[0x58];   // +10
};

// The global event singleton.  src: reasoned
extern BSTGlobalEvent* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
// The source of PowerArmorLightData events, and the static buffer it is made in.  src: reasoned
extern BSTGlobalEvent::EventSource<PowerArmorLightData>* BSTSingletonSDMBase_pinstanceS_PowerArmorLightData;
extern uint64_t BSTSingletonSDMOpStaticBuffer_cBuffer_PowerArmorLightData[13];

template <>
inline void BSTGlobalEvent::RegisterSink<PowerArmorLightData>(BSTEventSink<PowerArmorLightData>* sink)
{
    if (!BSTSingletonSDMBase_pinstanceS_PowerArmorLightData) {
        BSTSingletonSDMBase_pinstanceS_PowerArmorLightData = new (BSTSingletonSDMOpStaticBuffer_cBuffer_PowerArmorLightData) EventSource<PowerArmorLightData>(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->killSDMSource);
    }
    BSTSingletonSDMBase_pinstanceS_PowerArmorLightData->source.RegisterSink(sink);
}

// The HUD's low battery warning text for power armor.  src: PC_PDB_2019 (class name, layout)
class HUDPowerArmorLowBatterWarningText : public HUDComponentBase, public BSTEventSink<PowerArmorLightData> {
public:
    HUDPowerArmorLowBatterWarningText(const Scaleform::GFx::Value& value, const char* name);
    BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent& event, BSTEventSource<ApplyColorUpdateEvent>* source);
    BSEventNotifyControl ProcessEvent(const PowerArmorLightData& event, BSTEventSource<PowerArmorLightData>* source);

    BSGFxDisplayObject WarningText_mc;   // +100
    bool bShown;                             // +150
};

// Builds the warning's text holder and registers it for the power armor light's state.  src: PC_PDB_2019 0x14127c450
HUDPowerArmorLowBatterWarningText::HUDPowerArmorLowBatterWarningText(const Scaleform::GFx::Value& arFlashObject, const char* apMemberName)
    : HUDComponentBase(arFlashObject, apMemberName, nsHUDModes_QExplosiveAmmoTextModesA()),
      WarningText_mc(*GetChildElement(this, GFxValue(), "WarningTextHolder_mc")),
      bShown(false)
{
    BSTGlobalEvent::RegisterSink<PowerArmorLightData>(this);
}
}   // namespace ns_HUDPowerArmorLowBatterWarningText_ctor

// @f4 0x14127c900  game/interface/menus/HUDMenu.cpp:1086
namespace ns_HUDLocationText_ProcessHUDMessage {
struct BSFixedString {
    void* data;
    BSFixedString(const char* text) throw();
    ~BSFixedString() throw();
};

struct NameEntry {
    void* name;
    uint64_t first;
    uint64_t second;
};

struct NameChunk {
    NameEntry entries[8];
    NameChunk* next;
};

struct NameSet {
    NameChunk* head;
    uint64_t field118;
    uint64_t field120;
    uint64_t field128;
    uint64_t field130;
    NameEntry* cursor;
    uint32_t count;
};

struct AddRecord {
    void* name;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
};

extern void* HUDCRC32_HDT_SHOW_LOCATION;
extern uint32_t uLocationTextThrottleTimeMS_uValue_str;

const char* BSFixedStringCS_QString(void* text);
BSFixedString* ThrottleMessageData_ctor_uint(AddRecord* out, BSFixedString* name, uint32_t flags);
void BSTObjectArena_ThrottleMessageData_BSTObjectArenaHeapAlloc_8_Add(NameSet* set, BSFixedString* name);
void FlashLocationText_ShowLocationText(void* self, const char* text);

bool HUDLocationText_ProcessHUDMessage(uint8_t* self, uint8_t* event)
{
    if (*(void**)(event + 0x18) == HUDCRC32_HDT_SHOW_LOCATION) {
        uint8_t* text = event + 0x28;
        BSFixedString name(BSFixedStringCS_QString(text));
        bool matched = *(void* *)&((fields::HUDLocationText *)self)->MostRecentLocationText_pData == name.data;
        if (!matched) {
            NameSet* set = (NameSet*)(self + 0x110);
            NameChunk* chunk = set->head;
            NameEntry* cur = set->cursor;
            NameEntry* end = chunk->entries + 8;
            uint32_t n = set->count;
            int notFound = 1;
            if (n) {
                do {
                    --n;
                    if (notFound != 1) {
                        break;
                    }
                    matched = cur->name == name.data;
                    notFound = matched ? 0 : 1;
                    ++cur;
                    if (cur >= end) {
                        chunk = chunk->next;
                        if (chunk) {
                            cur = chunk->entries;
                            end = chunk->entries + 8;
                        }
                    }
                } while (n);
            }
            if (!matched) {
                AddRecord added;
                BSFixedString* result = ThrottleMessageData_ctor_uint(&added, &name, uLocationTextThrottleTimeMS_uValue_str);
                BSTObjectArena_ThrottleMessageData_BSTObjectArenaHeapAlloc_8_Add(set, result);
                ((BSFixedString*)&added)->~BSFixedString();
                FlashLocationText_ShowLocationText(self, BSFixedStringCS_QString(text));
            }
        }
        return true;
    }
    return false;
}
}   // namespace ns_HUDLocationText_ProcessHUDMessage

// @f4 0x14127cc30  game/interface/menus/HUDMenu.cpp:1689
namespace ns_DirectionalHitIndicators_UpdateDisplayObject {
// The Scaleform object a HUD component draws itself through; its members are not used here.
class BSGFxShaderFXTarget {
public:
	virtual ~BSGFxShaderFXTarget();

private:
	uint8_t m_scaleformTarget[0xA8];
};

// The HUD's shared base for its components.  src: modding community (CommonLibF4)
class HUDComponentBase : public BSGFxShaderFXTarget {
public:
	virtual void UpdateDisplayObject();   // 0x140a22b10

	uint64_t FadeOutTimer_StartTime;       // 0xB0
	uint64_t FadeOutTimer_EndTime;       // 0xB8
	bool     FadeOutTimer_IsActive;       // 0xC0
	uint64_t unkC8[4];    // 0xC8  the component's HUD modes
	float    fFadePerSecond;       // 0xE8
	float    eFadeState;       // 0xEC
	bool     bFlashElementsRegistered;       // 0xF0
	bool     bWidgetDisplayEnabled;       // 0xF1
	bool     DisplayWarningColor;       // 0xF2
};

// The base classes' destructors, which the shared header does not declare yet.
void BSTArrayBase_dtor(BSTArrayBase* base);               // 0x141b10fc0
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator); // 0x141b11250

// The engine's dynamic array of T.  src: RTTI (class key)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	BSTArray() {}                      // 0x141b10fd0
	BSTArray(const BSTArray& other);   // 0x140a28840
};

// One directional hit indicator's data.

// The hit indicators the component currently holds.  src: PC_PDB_2019 (declaration of ProcessActiveDirectionalHits)
class HUDDirectionalHitIndicatorDataArray
	: public BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator> {};

// The HUD's directional hit indicators, before the results of a hit are known.
class FlashDirectionalHitIndicators : public HUDComponentBase {
protected:
	void ProcessActiveDirectionalHits(const HUDDirectionalHitIndicatorDataArray& hits);   // 0x140b35790

	HUDDirectionalHitIndicatorDataArray m_activeHits;   // 0xF8
};

// The directional hit indicators: the hit data, and the last hit result.  src: PC_PDB_2019
class DirectionalHitIndicators : public FlashDirectionalHitIndicators {
public:
	virtual void UpdateDisplayObject();   // 0x14127cc30

	uint8_t  unk110[0x8];                                 // 0x110  the last DirectionalHitIndicatorResultEvent
	HUDDirectionalHitIndicatorDataArray m_indicatorData;  // 0x118
	bool     m_bIndicatorsChanged;                        // 0x130
	uint32_t unk134;                                      // 0x134
	bool     m_bShowIndicators;                           // 0x138
	uint32_t unk13C;                                      // 0x13C
	BSSpinLock m_lock;                                    // 0x140
};

static_assert(sizeof(HUDComponentBase) == 0xF8, "HUDComponentBase layout");
static_assert(sizeof(FlashDirectionalHitIndicators) == 0x110, "FlashDirectionalHitIndicators layout");
static_assert(sizeof(DirectionalHitIndicators) == 0x148, "DirectionalHitIndicators layout");

void HUDComponentBase_EnableWidgetDisplay(HUDComponentBase* component);   // shows the component's widget
void HUDComponentBase_DisableWidgetDisplay(HUDComponentBase* component);   // hides the component's widget

// The hit data one update carries: the array itself, whether it was copied out at all, and the
// indicator flag the update consumed.
struct DirectionalHitUpdate {
	HUDDirectionalHitIndicatorDataArray data;   // 0x00
	bool bHaveData;                             // 0x18
	__declspec(align(8)) bool bShow;            // 0x20
};

// src: PC_PDB_2019 0x14127cc30
void DirectionalHitIndicators::UpdateDisplayObject()
{
	DirectionalHitUpdate currentData;

	{
		BSAutoLock<BSSpinLock> lock(m_lock);

		currentData.bHaveData = false;
		if (m_bIndicatorsChanged) {
			new (&currentData.data) HUDDirectionalHitIndicatorDataArray(m_indicatorData);
			currentData.bHaveData = true;
		}

		currentData.bShow = m_bShowIndicators;
		m_bShowIndicators = false;
	}

	if (currentData.bShow) {
		if (currentData.bHaveData) {
			HUDComponentBase_EnableWidgetDisplay(this);
			ProcessActiveDirectionalHits(currentData.data);
		} else {
			HUDComponentBase_DisableWidgetDisplay(this);
		}
	}

	HUDComponentBase::UpdateDisplayObject();

	if (currentData.bHaveData) {
		if (currentData.data.data) {
			currentData.data.Deallocate();
			currentData.data.size = 0;
		}
		BSTArrayBase_dtor(&currentData.data);
		BSTArrayHeapAllocator_dtor(&currentData.data);
	}
}
}   // namespace ns_DirectionalHitIndicators_UpdateDisplayObject

// @f4 0x14127e120  game/interface/menus/HUDMenu.h:116
namespace ns_HUDMenu_AddHUDObject_DirectionalHitIndicators {
class MemoryManager { protected: static void UpdateInitState(char*,unsigned*); public: static MemoryManager& Get(); void* Allocate(size_t,unsigned,bool); };
extern MemoryManager MemoryManager_Instance_cbuffer; extern unsigned MemoryManager_Instance_uiinitFence;
inline MemoryManager& MemoryManager::Get() { if(MemoryManager_Instance_uiinitFence != 2) UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer),&MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer; }
namespace Scaleform { namespace GFx { class Value {}; } }
class BSTValueEventSink_DirectionalHitIndicatorResultEvent { public: BSTValueEventSink_DirectionalHitIndicatorResultEvent(); char eventState[56]; };
class HUDComponentBase : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    static void* operator new(size_t n) throw() { return MemoryManager::Get().Allocate(n,0,false); }
    static void operator delete(void*);
    char componentState[184];
};
class FlashDirectionalHitIndicators : public HUDComponentBase { public: FlashDirectionalHitIndicators(const Scaleform::GFx::Value&,const char*); };
class DirectionalHitIndicators : public FlashDirectionalHitIndicators {
    BSTValueEventSink_DirectionalHitIndicatorResultEvent sink;
public: DirectionalHitIndicators(const Scaleform::GFx::Value& parent,const char* member):FlashDirectionalHitIndicators(parent,member) {} virtual ~DirectionalHitIndicators();
};
template<unsigned N> class BSTSmallArrayHeapAllocator { public:
    unsigned capacity; union { void* heap; void* local[N / sizeof(void*)]; } storage;
    void** data() {return capacity & 0x80000000u ? storage.local : static_cast<void**>(storage.heap);}
};
struct HUDDisplayRoot { void* movie; Scaleform::GFx::Value value; };
template<class Allocator> struct WidgetArray : Allocator, BSTArrayBase {
    unsigned append(unsigned capacity) { BSTArrayAllocatorFunctor<Allocator> functor(this); return AddUninitialized(functor,capacity,sizeof(void*)); }
    void* back() { return data()[size-1]; }
};
class HUDMenu {
    char menuState[112]; WidgetArray<BSTArrayHeapAllocator> components; HUDDisplayRoot* root;
    char hudState[96]; WidgetArray<BSTSmallArrayHeapAllocator<256> > objects;
    template<class T> void AddHUDObject(const char*);
};
// src: PC_PDB_2019 0x14127e120
template<> void HUDMenu::AddHUDObject<DirectionalHitIndicators>(const char* member) {
    const Scaleform::GFx::Value& parent = root->value;
    {
        std::unique_ptr<HUDComponentBase> widget(new DirectionalHitIndicators(parent,member));
        unsigned index = objects.append(objects.capacity & 0x7fffffffu);
        void** slot = objects.data() + index;
        if (slot) new(slot) std::unique_ptr<HUDComponentBase>(std::move(widget));
    }
    void* last = objects.back();
    unsigned index = components.append(components.capacity);
    if (index != ~0u) {
        void** slot = static_cast<void**>(components.data) + index;
        if (slot) *slot = last;
    }
}
}   // namespace ns_HUDMenu_AddHUDObject_DirectionalHitIndicators

// @f4 0x14127e2a0  game/interface/menus/HUDMenu.h:116
namespace ns_HUDMenu_AddHUDObject_ExplosiveIndicators {
class MemoryManager { protected: static void UpdateInitState(char*,unsigned*); public: static MemoryManager& Get(); void* Allocate(size_t,unsigned,bool); };
extern MemoryManager MemoryManager_Instance_cbuffer; extern unsigned MemoryManager_Instance_uiinitFence;
inline MemoryManager& MemoryManager::Get() { if(MemoryManager_Instance_uiinitFence != 2) UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer),&MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer; }
namespace Scaleform { namespace GFx { class Value {}; } }
class BSTValueEventSink_ExplosiveIndicatorResultEvent { public: BSTValueEventSink_ExplosiveIndicatorResultEvent(); char eventState[56]; };
class HUDComponentBase : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    static void* operator new(size_t n) throw() { return MemoryManager::Get().Allocate(n,0,false); }
    static void operator delete(void*);
    char componentState[184];
};
class FlashExplosiveIndicators : public HUDComponentBase { public: FlashExplosiveIndicators(const Scaleform::GFx::Value&,const char*); };
class ExplosiveIndicators : public FlashExplosiveIndicators {
    BSTValueEventSink_ExplosiveIndicatorResultEvent sink;
public: ExplosiveIndicators(const Scaleform::GFx::Value& parent,const char* member):FlashExplosiveIndicators(parent,member) {} virtual ~ExplosiveIndicators();
};
template<unsigned N> class BSTSmallArrayHeapAllocator { public:
    unsigned capacity; union { void* heap; void* local[N / sizeof(void*)]; } storage;
    void** data() {return capacity & 0x80000000u ? storage.local : static_cast<void**>(storage.heap);}
};
struct HUDDisplayRoot { void* movie; Scaleform::GFx::Value value; };
template<class Allocator> struct WidgetArray : Allocator, BSTArrayBase {
    unsigned append(unsigned capacity) { BSTArrayAllocatorFunctor<Allocator> functor(this); return AddUninitialized(functor,capacity,sizeof(void*)); }
    void* back() { return data()[size-1]; }
};
class HUDMenu {
    char menuState[112]; WidgetArray<BSTArrayHeapAllocator> components; HUDDisplayRoot* root;
    char hudState[96]; WidgetArray<BSTSmallArrayHeapAllocator<256> > objects;
    template<class T> void AddHUDObject(const char*);
};
// src: PC_PDB_2019 0x14127e2a0
template<> void HUDMenu::AddHUDObject<ExplosiveIndicators>(const char* member) {
    const Scaleform::GFx::Value& parent = root->value;
    {
        std::unique_ptr<HUDComponentBase> widget(new ExplosiveIndicators(parent,member));
        unsigned index = objects.append(objects.capacity & 0x7fffffffu);
        void** slot = objects.data() + index;
        if (slot) new(slot) std::unique_ptr<HUDComponentBase>(std::move(widget));
    }
    void* last = objects.back();
    unsigned index = components.append(components.capacity);
    if (index != ~0u) {
        void** slot = static_cast<void**>(components.data) + index;
        if (slot) *slot = last;
    }
}
}   // namespace ns_HUDMenu_AddHUDObject_ExplosiveIndicators

// @f4 0x14127f780  game/interface/menus/HUDMenu.h:116
namespace ns_HUDMenu_AddHUDObject_HUDLocationText {
class MemoryManager { protected: static void UpdateInitState(char*,unsigned*); public: static MemoryManager& Get(); void* Allocate(size_t,unsigned,bool); };
extern MemoryManager MemoryManager_Instance_cbuffer; extern unsigned MemoryManager_Instance_uiinitFence;
inline MemoryManager& MemoryManager::Get() { if(MemoryManager_Instance_uiinitFence != 2) UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer),&MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer; }
namespace Scaleform { namespace GFx { class Value {}; } }
struct LocationQueue { void* first; void** tail; void* entries[4]; unsigned count;
    LocationQueue(): first(0),tail(&first) { for(unsigned i=0;i<4;++i) entries[i]=0; count=0; }
};
class HUDComponentBase : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    static void* operator new(size_t n) throw() { return MemoryManager::Get().Allocate(n,0,false); }
    static void operator delete(void*);
    char componentState[184];
};
class FlashLocationText : public HUDComponentBase { public: FlashLocationText(const Scaleform::GFx::Value&,const char*); };
class HUDLocationText : public FlashLocationText {
    LocationQueue queue;
public: HUDLocationText(const Scaleform::GFx::Value& parent,const char* member):FlashLocationText(parent,member) {} virtual ~HUDLocationText();
};
template<unsigned N> class BSTSmallArrayHeapAllocator { public:
    unsigned capacity; union { void* heap; void* local[N / sizeof(void*)]; } storage;
    void** data() {return capacity & 0x80000000u ? storage.local : static_cast<void**>(storage.heap);}
};
struct HUDDisplayRoot { void* movie; Scaleform::GFx::Value value; };
template<class Allocator> struct WidgetArray : Allocator, BSTArrayBase {
    unsigned append(unsigned capacity) { BSTArrayAllocatorFunctor<Allocator> functor(this); return AddUninitialized(functor,capacity,sizeof(void*)); }
    void* back() { return data()[size-1]; }
};
class HUDMenu {
    char menuState[112]; WidgetArray<BSTArrayHeapAllocator> components; HUDDisplayRoot* root;
    char hudState[96]; WidgetArray<BSTSmallArrayHeapAllocator<256> > objects;
    template<class T> void AddHUDObject(const char*);
};
// src: PC_PDB_2019 0x14127f780
template<> void HUDMenu::AddHUDObject<HUDLocationText>(const char* member) {
    const Scaleform::GFx::Value& parent = root->value;
    {
        std::unique_ptr<HUDComponentBase> widget(new HUDLocationText(parent,member));
        unsigned index = objects.append(objects.capacity & 0x7fffffffu);
        void** slot = objects.data() + index;
        if (slot) new(slot) std::unique_ptr<HUDComponentBase>(std::move(widget));
    }
    void* last = objects.back();
    unsigned index = components.append(components.capacity);
    if (index != ~0u) {
        void** slot = static_cast<void**>(components.data) + index;
        if (slot) *slot = last;
    }
}
}   // namespace ns_HUDMenu_AddHUDObject_HUDLocationText

// @f4 0x1412806d0  game/interface/menus/HUDMenu.h:116
namespace ns_HUDMenu_AddHUDObject_HUDStealthMeter {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* memory, unsigned* state);
};

namespace Scaleform {
namespace GFx {
class Value {
    uintptr_t valueState[4];
};
}
}


class BSGFxObject : public Scaleform::GFx::Value, public UsesBSGFXFunctionHandler {};

class BSGFxDisplayObject {
public:
    virtual ~BSGFxDisplayObject();
    const Scaleform::GFx::Value& GetDisplayObject() const { return flashObject; }

private:
    BSGFxObject flashObject;
    unsigned char displayObjectState[0x10];
};

struct RequestHUDModesEvent;
enum BSEventNotifyControl { kContinue, kStop };


class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent&, BSTEventSource<ApplyColorUpdateEvent>*);

private:
    unsigned char shaderState[0x58];
};

class HUDComponentBase : public BSGFxShaderFXTarget {
public:
    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::GetSingleton().Deallocate(memory, false); }

protected:
    virtual bool ProcessHUDMessage(const HUDDataBase&);
    virtual void Update();
    virtual void UpdateDisplayObject();
    virtual void UpdateDisplayVisibility();
    virtual void UpdateDisplayColor();

private:
    unsigned char hudComponentState[0x48];
};

class FlashStealth : public HUDComponentBase {
public:
    FlashStealth(const Scaleform::GFx::Value& parent, const char* name);
    virtual ~FlashStealth();
};

class HUDStealthMeter : public FlashStealth {
public:
    HUDStealthMeter(const Scaleform::GFx::Value& parent, const char* name) : FlashStealth(parent, name), state(kHidden) {}
    virtual ~HUDStealthMeter();

private:
    virtual bool ProcessHUDMessage(const HUDDataBase&);
    enum State { kHidden = 0 };
    State state;
};

static_assert(sizeof(HUDStealthMeter) == 0x100, "stealth meter layout");

template <unsigned Bytes> class BSTSmallArrayHeapAllocator {
protected:
    void* GetData() { return usesLocalStorage ? local : heap; }
    uint32_t GetCapacity() const { return capacity; }

private:
    uint32_t capacity : 31;
    uint32_t usesLocalStorage : 1;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
};

template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    void PushBack(T&& value)
    {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        const uint32_t index = AddUninitialized(allocator, this->GetCapacity(), sizeof(T));
        new (static_cast<T*>(this->GetData()) + index) T(std::move(value));
    }

    T& Back() { return static_cast<T*>(this->GetData())[size - 1]; }
};

template <class T> class BSTArray<T, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void PushBack(const T& value)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t index = AddUninitialized(allocator, capacity, sizeof(T));
        if (index != UINT32_MAX)
            new (static_cast<T*>(data) + index) T(value);
    }
};



class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
    unsigned char beforeShaderTargets[0x50];

protected:
    BSTArray<BSGFxShaderFXTarget*> shaderFXTargets;
    BSGFxShaderFXTarget* filterHolder;

private:
    unsigned char menuState[0x20];
};

class GameMenuBase : public IMenu {
    unsigned char gameMenuState[0x30];
};

class HUDMenu : public GameMenuBase, public BSTEventSink<UserEventEnabledEvent>, public BSTEventSink<RequestHUDModesEvent> {
    template <class T> void AddHUDObject(const char* name);

    BSTArray<std::unique_ptr<HUDComponentBase>, BSTSmallArrayHeapAllocator<256> > hudObjects;
};

// src: PC_PDB_2019 0x1412806d0
template <> void HUDMenu::AddHUDObject<HUDStealthMeter>(const char* name)
{
    const Scaleform::GFx::Value& parent = filterHolder->GetDisplayObject();
    hudObjects.PushBack(std::unique_ptr<HUDComponentBase>(new HUDStealthMeter(parent, name)));
    shaderFXTargets.PushBack(hudObjects.Back().get());
}
}   // namespace ns_HUDMenu_AddHUDObject_HUDStealthMeter

// @f4 0x1412826c0  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_PowerArmorLightData_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct PowerArmorLightData;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<PowerArmorLightData>* BSTSingletonSDMBase_pinstanceS_PowerArmorLightData;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<PowerArmorLightData> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<PowerArmorLightData> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_PowerArmorLightData = static_cast<BSTGlobalEvent::EventSource<PowerArmorLightData>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<PowerArmorLightData>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_PowerArmorLightData_ctor

// @f4 0x141282770  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_RequestHUDModesEvent_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct RequestHUDModesEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<RequestHUDModesEvent>* BSTSingletonSDMBase_pinstanceS_RequestHUDModesEvent;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<RequestHUDModesEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<RequestHUDModesEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_RequestHUDModesEvent = static_cast<BSTGlobalEvent::EventSource<RequestHUDModesEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<RequestHUDModesEvent>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_RequestHUDModesEvent_ctor

// @f4 0x141282820  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_BSTValueRequestEvent_PipboyLightEvent_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class PipboyLightEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PipboyLightEvent;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<BSTValueRequestEvent<PipboyLightEvent> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<PipboyLightEvent> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PipboyLightEvent = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent> >::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_BSTValueRequestEvent_PipboyLightEvent_ctor

// @f4 0x1412833a0  bscore/BSTValueEvent.h:201
namespace ns_BSTValueEventSink_DirectionalHitIndicatorResultEvent_dtor {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);



// src: modding community (Buffout 4 PDB)
class DirectionalHitIndicatorResultEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// The indicators to show: an array of plain items.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned (a BSTArray whose items need no destructor)
struct HUDDirectionalHitIndicatorDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    ~HUDDirectionalHitIndicatorDataArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

template <>
struct BSTValueEventValue<DirectionalHitIndicatorResultEvent> {
    typedef HUDDirectionalHitIndicatorDataArray Type;
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// Sends events of one type to its sinks.  src: RTTI
template <class Event>
class BSTEventSource {
public:
    // BSTEventSource<DirectionalHitIndicatorResultEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<Event>* sink);
};

namespace BSTGlobalEvent {
// A global event source: an event source that goes away with the data model.  src: modding community (Buffout 4 PDB)
template <class Event>
class EventSource {
public:
    uint8_t pad00[0x10];
    BSTEventSource<Event> source;  // src: reasoned (+0x10)
};
}

// The global source of DirectionalHitIndicatorResultEvent, when it exists.  src: reasoned
extern BSTGlobalEvent::EventSource<DirectionalHitIndicatorResultEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_DirectionalHitIndicatorResultEvent;

// Receives a value event and keeps the latest value.  src: RTTI
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    // The latest value and whether an event came in since it was last read.  src: modding community (Buffout 4 PDB)
    struct BSTEventValueData {
        BSTOptional<typename BSTValueEventValue<Event>::Type> optionalValue;
        bool eventReceived;
    };

    ~BSTValueEventSink();

    BSTEventValueData eventData;
    BSSpinLock dataLock;
};

// Stops listening to the global source; the held value goes with the object.  src: modding community (Buffout 4 PDB)
template <>
BSTValueEventSink<DirectionalHitIndicatorResultEvent>::~BSTValueEventSink()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_DirectionalHitIndicatorResultEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_DirectionalHitIndicatorResultEvent->source.UnregisterSink(this);
    }
}
}   // namespace ns_BSTValueEventSink_DirectionalHitIndicatorResultEvent_dtor

// @f4 0x141283420  bscore/BSTValueEvent.h:201
namespace ns_BSTValueEventSink_ExplosiveIndicatorResultEvent_dtor {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);



// src: modding community (Buffout 4 PDB)
class ExplosiveIndicatorResultEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// The indicators to show: an array of plain items.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned (a BSTArray whose items need no destructor)
struct HUDExplosiveIndicatorDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    ~HUDExplosiveIndicatorDataArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

template <>
struct BSTValueEventValue<ExplosiveIndicatorResultEvent> {
    typedef HUDExplosiveIndicatorDataArray Type;
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// Sends events of one type to its sinks.  src: RTTI
template <class Event>
class BSTEventSource {
public:
    // BSTEventSource<ExplosiveIndicatorResultEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<Event>* sink);
};

namespace BSTGlobalEvent {
// A global event source: an event source that goes away with the data model.  src: modding community (Buffout 4 PDB)
template <class Event>
class EventSource {
public:
    uint8_t pad00[0x10];
    BSTEventSource<Event> source;  // src: reasoned (+0x10)
};
}

// The global source of ExplosiveIndicatorResultEvent, when it exists.  src: reasoned
extern BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_ExplosiveIndicatorResultEvent;

// Receives a value event and keeps the latest value.  src: RTTI
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    // The latest value and whether an event came in since it was last read.  src: modding community (Buffout 4 PDB)
    struct BSTEventValueData {
        BSTOptional<typename BSTValueEventValue<Event>::Type> optionalValue;
        bool eventReceived;
    };

    ~BSTValueEventSink();

    BSTEventValueData eventData;
    BSSpinLock dataLock;
};

// Stops listening to the global source; the held value goes with the object.  src: modding community (Buffout 4 PDB)
template <>
BSTValueEventSink<ExplosiveIndicatorResultEvent>::~BSTValueEventSink()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ExplosiveIndicatorResultEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_ExplosiveIndicatorResultEvent->source.UnregisterSink(this);
    }
}
}   // namespace ns_BSTValueEventSink_ExplosiveIndicatorResultEvent_dtor

// @f4 0x141284d50  bscore/BSTValueEvent.h:238
namespace ns_BSTValueEventSink_DirectionalHitIndicatorResultEvent_CopyEventData {
template <class T>
class BSTOptional {
public:
    BSTOptional() : bHasValue(false) {}
    BSTOptional(const BSTOptional& arOther) : bHasValue(false)
    {
        if (arOther.bHasValue) {
            new (acStorage) T(arOther.Get());
            bHasValue = true;
        }
    }
    ~BSTOptional() { Reset(); }

    const T& Get() const { return *reinterpret_cast<const T*>(acStorage); }
    T& Get() { return *reinterpret_cast<T*>(acStorage); }
    void Reset()
    {
        if (bHasValue) {
            Get().~T();
            bHasValue = false;
        }
    }

    typename std::aligned_storage<sizeof(T), std::alignment_of<T>::value>::type acStorage[1];
    bool bHasValue;
};

void BSTArrayBase_dtor(BSTArrayBase* apBase);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAllocator);

struct HUDDirectionalHitIndicatorData;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray(const BSTArray& arOther);
    ~BSTArray()
    {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

class DirectionalHitIndicatorResultEvent {
public:
    BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator> kData;
};

enum CopyEventDataAction {
    kCopyEventData_ClearChanged = 1,
    kCopyEventData_ClearEvent = 2
};


template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    class BSTEventValueData {
    public:
        BSTEventValueData(const BSTOptional<Event>& arEvent, bool abChanged) : optEvent(arEvent), bChanged(abChanged) {}

        BSTOptional<Event> optEvent;
        bool bChanged;
    };

    BSTEventValueData CopyEventData(CopyEventDataAction aeAction);

    BSTEventValueData kEventData;
    BSSpinLock kLock;
};

// src: shared symbols (mangled name)
template <>
BSTValueEventSink<DirectionalHitIndicatorResultEvent>::BSTEventValueData BSTValueEventSink<DirectionalHitIndicatorResultEvent>::CopyEventData(CopyEventDataAction eActionFlag)
{
    BSAutoLock<BSSpinLock> kAutoLock(kLock);
    BSTEventValueData kData(kEventData);
    if (0 != (eActionFlag & kCopyEventData_ClearChanged))
        kEventData.bChanged = false;
    if (0 != (eActionFlag & kCopyEventData_ClearEvent))
        kEventData.optEvent.Reset();
    return kData;
}
}   // namespace ns_BSTValueEventSink_DirectionalHitIndicatorResultEvent_CopyEventData

// @f4 0x141284e30  bscore/BSTValueEvent.h:238
namespace ns_BSTValueEventSink_ExplosiveIndicatorResultEvent_CopyEventData {
template <class T>
class BSTOptional {
public:
    BSTOptional() : bHasValue(false) {}
    BSTOptional(const BSTOptional& arOther) : bHasValue(false)
    {
        if (arOther.bHasValue) {
            new (acStorage) T(arOther.Get());
            bHasValue = true;
        }
    }
    ~BSTOptional() { Reset(); }

    const T& Get() const { return *reinterpret_cast<const T*>(acStorage); }
    T& Get() { return *reinterpret_cast<T*>(acStorage); }
    void Reset()
    {
        if (bHasValue) {
            Get().~T();
            bHasValue = false;
        }
    }

    typename std::aligned_storage<sizeof(T), std::alignment_of<T>::value>::type acStorage[1];
    bool bHasValue;
};

void BSTArrayBase_dtor(BSTArrayBase* apBase);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAllocator);

class Unknown : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown(const Unknown& arOther);
    ~Unknown()
    {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

class ExplosiveIndicatorResultEvent {
public:
    Unknown kData;
};

enum CopyEventDataAction {
    kCopyEventData_ClearChanged = 1,
    kCopyEventData_ClearEvent = 2
};


template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    class BSTEventValueData {
    public:
        BSTEventValueData(const BSTOptional<Event>& arEvent, bool abChanged) : optEvent(arEvent), bChanged(abChanged) {}

        BSTOptional<Event> optEvent;
        bool bChanged;
    };

    BSTEventValueData CopyEventData(CopyEventDataAction aeAction);

    BSTEventValueData kEventData;
    BSSpinLock kLock;
};

// src: shared symbols (mangled name)
template <>
BSTValueEventSink<ExplosiveIndicatorResultEvent>::BSTEventValueData BSTValueEventSink<ExplosiveIndicatorResultEvent>::CopyEventData(CopyEventDataAction eActionFlag)
{
    BSAutoLock<BSSpinLock> kAutoLock(kLock);
    BSTEventValueData kData(kEventData);
    if (0 != (eActionFlag & kCopyEventData_ClearChanged))
        kEventData.bChanged = false;
    if (0 != (eActionFlag & kCopyEventData_ClearEvent))
        kEventData.optEvent.Reset();
    return kData;
}
}   // namespace ns_BSTValueEventSink_ExplosiveIndicatorResultEvent_CopyEventData

// @f4 0x141284fc0  bsmenu/tmenufactory.h:49
namespace ns_TMenuFactory_HUDMenu_g_pHUDMenuNameA_CreateMenu {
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
class HUDMenu : public IMenu {
public:
    // HUDMenu::HUDMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    HUDMenu* HUDMenu_ctor(UIMessage& message);
};

// src: modding community (Buffout 4 PDB)
extern char* g_pHUDMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a HUDMenu.  src: modding community (Buffout 4 PDB)
template <>
IMenu* TMenuFactory<HUDMenu, &g_pHUDMenuName>::CreateMenu(UIMessage& arMessage)
{
    MemoryContextScope context(66);
    void* memory = Scaleform_Memory_pGlobalHeap->Alloc(0x220);  // sizeof(HUDMenu)
    if (memory) {
        return static_cast<HUDMenu*>(memory)->HUDMenu_ctor(arMessage);
    }
    return 0;
}
}   // namespace ns_TMenuFactory_HUDMenu_g_pHUDMenuNameA_CreateMenu

// @f4 0x141287400  bscore/BSTValueEvent.h:294
namespace ns_BSTValueEventSink_DirectionalHitIndicatorResultEvent_OnEventReceived {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// A value that may be absent.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTOptional {
    BSTOptional& operator=(BSTOptional& other) { return BSTOptional_HUDDirectionalHitIndicatorDataArray_operator_assign(other); }

    // BSTOptional<HUDDirectionalHitIndicatorDataArray>::operator=  // src: modding community (Buffout 4 PDB)
    BSTOptional& BSTOptional_HUDDirectionalHitIndicatorDataArray_operator_assign(BSTOptional& other);

    T value;
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)


// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
template <>
struct BSTValueEventValue<DirectionalHitIndicatorResultEvent> {
    typedef HUDDirectionalHitIndicatorDataArray Type;
};

// Receives a value event and keeps the latest value.  src: RTTI
template <class Event>
class BSTValueEventSink {
public:
    // The latest value and whether an event came in since it was last read.  src: modding community (Buffout 4 PDB)
    struct BSTEventValueData {
        BSTOptional<typename BSTValueEventValue<Event>::Type> optionalValue;
        bool eventReceived;
    };

    virtual ~BSTValueEventSink();

    void OnEventReceived(BSTOptional<typename BSTValueEventValue<Event>::Type>& value);

    BSTEventValueData eventData;
    BSSpinLock dataLock;
};

// Keeps the value that came with an event and notes that one came.  src: modding community (Buffout 4 PDB)
template <>
void BSTValueEventSink<DirectionalHitIndicatorResultEvent>::OnEventReceived(BSTOptional<HUDDirectionalHitIndicatorDataArray>& arRHS)
{
    BSAutoLock locker(dataLock);
    eventData.optionalValue = arRHS;
    eventData.eventReceived = true;
}
}   // namespace ns_BSTValueEventSink_DirectionalHitIndicatorResultEvent_OnEventReceived

// @f4 0x141287470  bscore/BSTValueEvent.h:294
namespace ns_BSTValueEventSink_ExplosiveIndicatorResultEvent_OnEventReceived {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

inline void UnlockSpinLock(BSSpinLock* lock) {
    uint32_t count = lock->lockCount;
    uint32_t newCount = count - 1;
    if (newCount == 0) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, count);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock() {
        if (lock) {
            UnlockSpinLock(lock);
        }
    }

    BSSpinLock* lock;
};

struct PendingSet;
void BSTOptional_HUDExplosiveIndicatorDataArray_operator_assign(PendingSet* set, void* item);

struct PendingQueue {
    void BSTValueEventSink_ExplosiveIndicatorResultEvent_OnEventReceived(void* item);

    uint64_t unk00;
    uint8_t pending[0x20];
    bool dirty;
    uint8_t unk29[7];
    BSSpinLock lock;
};

// Queues the item under the lock and marks the queue dirty.
void PendingQueue::BSTValueEventSink_ExplosiveIndicatorResultEvent_OnEventReceived(void* arRHS) {
    BSAutoLock guard(&lock);
    BSTOptional_HUDExplosiveIndicatorDataArray_operator_assign(reinterpret_cast<PendingSet*>(pending), arRHS);
    dirty = true;
}
}   // namespace ns_BSTValueEventSink_ExplosiveIndicatorResultEvent_OnEventReceived

// @f4 0x142ac8ee0  game/interface/menus/HUDMenu.cpp:85
namespace ns_init_bShowAAAAPattern {
// src: PC_PDB_2019 0x142ac8ee0: bShowAAAAPattern. One definition, two functions: its dynamic initializer 0x142ac8ee0 and its atexit
// destructor 0x142bf1bc0.
SettingT<INISettingCollection> bShowAAAAPattern("bShowAAAAPattern:Interface", false);
}   // namespace ns_init_bShowAAAAPattern

// @f4 0x142ac9280  game/interface/menus/HUDMenu.cpp:70
namespace ns_init_fUIPowerArmorGeometry_TranslateY {
// src: PC_PDB_2019 0x142ac9280: fUIPowerArmorGeometry_TranslateY. One definition, two functions: its dynamic initializer 0x142ac9280 and its atexit
// destructor 0x142bf2110.
SettingT<INISettingCollection> fUIPowerArmorGeometry_TranslateY("fUIPowerArmorGeometry_TranslateY:Interface", 350.0f);
}   // namespace ns_init_fUIPowerArmorGeometry_TranslateY

// @f4 0x142ac9450  game/interface/menus/HUDMenu.cpp:97
namespace ns_init_iFavoritesDisplayTime {
// src: PC_PDB_2019 0x142ac9450: iFavoritesDisplayTime. One definition, two functions: its dynamic initializer 0x142ac9450 and its atexit
// destructor 0x142bf21d0.
SettingT<GameSettingCollection> iFavoritesDisplayTime("iFavoritesDisplayTime:Interface", 3000);
}   // namespace ns_init_iFavoritesDisplayTime

// @f4 0x142ac94b0  game/interface/menus/HUDMenu.cpp:84
// src: PC_PDB_2019 0x142ac94b0: iHUDColorAltWarningB. One definition, two functions: its dynamic initializer 0x142ac94b0 and its atexit
// destructor 0x142bf2210.
SettingT<INISettingCollection> iHUDColorAltWarningB("iHUDColorAltWarningB:Interface", 0);

// @f4 0x142ac9510  game/interface/menus/HUDMenu.cpp:83
namespace ns_init_iHUDColorAltWarningG {
// src: PC_PDB_2019 0x142ac9510: iHUDColorAltWarningG. One definition, two functions: its dynamic initializer 0x142ac9510 and its atexit
// destructor 0x142bf2250.
SettingT<INISettingCollection> iHUDColorAltWarningG("iHUDColorAltWarningG:Interface", 242);
}   // namespace ns_init_iHUDColorAltWarningG

// @f4 0x142ac9720  game/interface/menus/HUDMenu.cpp:81
namespace ns_init_iHUDColorWarningB {
// src: PC_PDB_2019 0x142ac9720: iHUDColorWarningB. One definition, two functions: its dynamic initializer 0x142ac9720 and its atexit
// destructor 0x142bf2390.
SettingT<INISettingCollection> iHUDColorWarningB("iHUDColorWarningB:Interface", 55);
}   // namespace ns_init_iHUDColorWarningB

// @f4 0x142ac9780  game/interface/menus/HUDMenu.cpp:80
namespace ns_init_iHUDColorWarningG {
// src: PC_PDB_2019 0x142ac9780: iHUDColorWarningG. One definition, two functions: its dynamic initializer 0x142ac9780 and its atexit
// destructor 0x142bf23d0.
SettingT<INISettingCollection> iHUDColorWarningG("iHUDColorWarningG:Interface", 86);
}   // namespace ns_init_iHUDColorWarningG

// @f4 0x142ac9840  game/interface/menus/HUDMenu.cpp:99
// src: PC_PDB_2019 0x142ac9840: iHUDElementDisplayTime. One definition, two functions: its dynamic initializer 0x142ac9840 and its atexit
// destructor 0x142bf2450.
SettingT<GameSettingCollection> iHUDElementDisplayTime("iHUDElementDisplayTime", 5000);

// @f4 0x142ac9c80  game/interface/menus/HUDMenu.cpp:68
namespace ns_init_sPowerArmorGeometryNif {
// src: PC_PDB_2019 0x142ac9c80: sPowerArmorGeometryNif. One definition, two functions: its dynamic initializer 0x142ac9c80 and its atexit
// destructor 0x142bf24d0.
SettingT<INISettingCollection> sPowerArmorGeometryNif("sPowerArmorGeometryNif:Interface", "Interface/Objects/PADashDials01.nif");
}   // namespace ns_init_sPowerArmorGeometryNif

// @f4 0x142ac9ce0  game/interface/menus/HUDMenu.cpp:102
namespace ns_init_uLocationTextThrottleTimeMS {
// src: PC_PDB_2019 0x142ac9ce0: uLocationTextThrottleTimeMS. One definition, two functions: its dynamic initializer 0x142ac9ce0 and its atexit
// destructor 0x142bf2510.
SettingT<INISettingCollection> uLocationTextThrottleTimeMS("uLocationTextThrottleTimeMS:Interface", 30000u);
}   // namespace ns_init_uLocationTextThrottleTimeMS

// @f4 0x142ac9d40  game/interface/menus/HUDMenu.cpp:95
namespace ns_init_uPAEmergencyLIghtBlinkTimer {
// src: PC_PDB_2019 0x142ac9d40: uPAEmergencyLIghtBlinkTimer. One definition, two functions: its dynamic initializer 0x142ac9d40 and its atexit
// destructor 0x142bf2550.
SettingT<INISettingCollection> uPAEmergencyLIghtBlinkTimer("uPAEmergencyLIghtBlinkTimer", 1000u);
}   // namespace ns_init_uPAEmergencyLIghtBlinkTimer

// @f4 0x142bf1bc0
// src: PC_PDB_2019 0x142ac8ee0: bShowAAAAPattern. One definition, two functions: its dynamic initializer 0x142ac8ee0 and its atexit
// destructor 0x142bf1bc0.
SettingT<INISettingCollection> bShowAAAAPattern("bShowAAAAPattern:Interface", false);

// @f4 0x142bf1f90
// src: PC_PDB_2019 0x142ac8fa0: fPAEmergencyLightBlinkPercent. One definition, two functions: its dynamic initializer 0x142ac8fa0 and its atexit
// destructor 0x142bf1f90.
SettingT<INISettingCollection> fPAEmergencyLightBlinkPercent("fPAEmergencyLightBlinkPercent:Interface", 0.15f);

// @f4 0x142bf1fd0
// src: PC_PDB_2019 0x142ac9010: fPowerArmorCriticalDamagePercent. One definition, two functions: its dynamic initializer 0x142ac9010 and its atexit
// destructor 0x142bf1fd0.
SettingT<INISettingCollection> fPowerArmorCriticalDamagePercent("fPowerArmorCriticalDamagePercent:Interface", 25.0f);

// @f4 0x142bf2010
// src: PC_PDB_2019 0x142ac9080: fShadedBackgroundDimFactor. One definition, two functions: its dynamic initializer 0x142ac9080 and its atexit
// destructor 0x142bf2010.
SettingT<INISettingCollection> fShadedBackgroundDimFactor("fShadedBackgroundDimFactor:Interface", 4.5f);

// @f4 0x142bf2050
// src: PC_PDB_2019 0x142ac9130: fUIPowerArmorGeometry_TranslateX16x10. One definition, two functions: its dynamic initializer 0x142ac9130 and its atexit
// destructor 0x142bf2050.
SettingT<INISettingCollection> fUIPowerArmorGeometry_TranslateX16x10("fUIPowerArmorGeometry_TranslateX:Interface", 0.0f);

// @f4 0x142bf2090
// src: PC_PDB_2019 0x142ac91a0: fUIPowerArmorGeometry_TranslateX. One definition, two functions: its dynamic initializer 0x142ac91a0 and its atexit
// destructor 0x142bf2090.
SettingT<INISettingCollection> fUIPowerArmorGeometry_TranslateX("fUIPowerArmorGeometry_TranslateX:Interface", 0.0f);

// @f4 0x142bf20d0
// src: PC_PDB_2019 0x142ac9210: fUIPowerArmorGeometry_TranslateY16x10. One definition, two functions: its dynamic initializer 0x142ac9210 and its atexit
// destructor 0x142bf20d0.
SettingT<INISettingCollection> fUIPowerArmorGeometry_TranslateY16x10("fUIPowerArmorGeometry_TranslateY:Interface", 385.0f);

// @f4 0x142bf2110
namespace ns_atexit_fUIPowerArmorGeometry_TranslateY {
// src: PC_PDB_2019 0x142ac9280: fUIPowerArmorGeometry_TranslateY. One definition, two functions: its dynamic initializer 0x142ac9280 and its atexit
// destructor 0x142bf2110.
SettingT<INISettingCollection> fUIPowerArmorGeometry_TranslateY("fUIPowerArmorGeometry_TranslateY:Interface", 350.0f);
}   // namespace ns_atexit_fUIPowerArmorGeometry_TranslateY

// @f4 0x142bf2150
// src: PC_PDB_2019 0x142ac92f0: fUIPowerArmorGeometry_TranslateZ16x10. One definition, two functions: its dynamic initializer 0x142ac92f0 and its atexit
// destructor 0x142bf2150.
SettingT<INISettingCollection> fUIPowerArmorGeometry_TranslateZ16x10("fUIPowerArmorGeometry_TranslateZ:Interface", -6.5f);

// @f4 0x142bf21d0
namespace ns_atexit_iFavoritesDisplayTime {
// src: PC_PDB_2019 0x142ac9450: iFavoritesDisplayTime. One definition, two functions: its dynamic initializer 0x142ac9450 and its atexit
// destructor 0x142bf21d0.
SettingT<GameSettingCollection> iFavoritesDisplayTime("iFavoritesDisplayTime:Interface", 3000);
}   // namespace ns_atexit_iFavoritesDisplayTime

// @f4 0x142bf2210
namespace ns_atexit_iHUDColorAltWarningB {
// src: PC_PDB_2019 0x142ac94b0: iHUDColorAltWarningB. One definition, two functions: its dynamic initializer 0x142ac94b0 and its atexit
// destructor 0x142bf2210.
SettingT<INISettingCollection> iHUDColorAltWarningB("iHUDColorAltWarningB:Interface", 0);
}   // namespace ns_atexit_iHUDColorAltWarningB

// @f4 0x142bf2250
namespace ns_atexit_iHUDColorAltWarningG {
// src: PC_PDB_2019 0x142ac9510: iHUDColorAltWarningG. One definition, two functions: its dynamic initializer 0x142ac9510 and its atexit
// destructor 0x142bf2250.
SettingT<INISettingCollection> iHUDColorAltWarningG("iHUDColorAltWarningG:Interface", 242);
}   // namespace ns_atexit_iHUDColorAltWarningG

// @f4 0x142bf2390
// src: PC_PDB_2019 0x142ac9720: iHUDColorWarningB. One definition, two functions: its dynamic initializer 0x142ac9720 and its atexit
// destructor 0x142bf2390.
SettingT<INISettingCollection> iHUDColorWarningB("iHUDColorWarningB:Interface", 55);

// @f4 0x142bf23d0
namespace ns_atexit_iHUDColorWarningG {
// src: PC_PDB_2019 0x142ac9780: iHUDColorWarningG. One definition, two functions: its dynamic initializer 0x142ac9780 and its atexit
// destructor 0x142bf23d0.
SettingT<INISettingCollection> iHUDColorWarningG("iHUDColorWarningG:Interface", 86);
}   // namespace ns_atexit_iHUDColorWarningG

// @f4 0x142bf2450
namespace ns_atexit_iHUDElementDisplayTime {
// src: PC_PDB_2019 0x142ac9840: iHUDElementDisplayTime. One definition, two functions: its dynamic initializer 0x142ac9840 and its atexit
// destructor 0x142bf2450.
SettingT<GameSettingCollection> iHUDElementDisplayTime("iHUDElementDisplayTime", 5000);
}   // namespace ns_atexit_iHUDElementDisplayTime

// @f4 0x142bf24d0
namespace ns_atexit_sPowerArmorGeometryNif {
// src: PC_PDB_2019 0x142ac9c80: sPowerArmorGeometryNif. One definition, two functions: its dynamic initializer 0x142ac9c80 and its atexit
// destructor 0x142bf24d0.
SettingT<INISettingCollection> sPowerArmorGeometryNif("sPowerArmorGeometryNif:Interface", "Interface/Objects/PADashDials01.nif");
}   // namespace ns_atexit_sPowerArmorGeometryNif

// @f4 0x142bf2510
// src: PC_PDB_2019 0x142ac9ce0: uLocationTextThrottleTimeMS. One definition, two functions: its dynamic initializer 0x142ac9ce0 and its atexit
// destructor 0x142bf2510.
SettingT<INISettingCollection> uLocationTextThrottleTimeMS("uLocationTextThrottleTimeMS:Interface", 30000u);

// @f4 0x142bf2550
namespace ns_atexit_uPAEmergencyLIghtBlinkTimer {
// src: PC_PDB_2019 0x142ac9d40: uPAEmergencyLIghtBlinkTimer. One definition, two functions: its dynamic initializer 0x142ac9d40 and its atexit
// destructor 0x142bf2550.
SettingT<INISettingCollection> uPAEmergencyLIghtBlinkTimer("uPAEmergencyLIghtBlinkTimer", 1000u);
}   // namespace ns_atexit_uPAEmergencyLIghtBlinkTimer
