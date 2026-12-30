// Functions of game/interface/menus/LevelUpMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <memory>
#include <new>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include <string.h>
#include "Setting.h"
#include "shared/BSInputEventUser.h"
#include "shared/IMenu.h"
#include "shared/NiRect.h"
#include "shared/SWFToCodeFunctionHandler.h"
#include "shared/NiColor.h"
#include "BSTEventSink.h"
#include "BSScaleformExternalTexture.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "types/UIMessage.h"
#include "types/HUDModeType.h"
#include "Actor.h"
#include "types/MenuCursor.h"

// @f4 0x140b38060  game/interface/menus/LevelUpMenu.cpp:155
namespace ns_LevelUpMenu_ctor {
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
    Value() : pObjectInterface(0), Type(0) {}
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
    kHUDColor3 = 3,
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
        new (&static_cast<T*>(data)[index]) T(item);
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

// A menu.  src: PC_PDB_2019 (class name, bases and field names)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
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


// A handle to a playing sound.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
struct BSSoundHandle {
    BSSoundHandle() : soundID(0xffffffff), assumeSuccess(false), state(0) {}
    uint32_t soundID;
    bool assumeSuccess;
    int8_t state;
};


// The event of a perk being added.  src: PC_PDB_2019 (namespace name)
namespace PerkAdded {
    struct Event;
}
// PerkAdded::RegisterSink  // src: modding community (Buffout 4 PDB) 0x14056f2d0
void PerkAdded_RegisterSink(BSTEventSink<PerkAdded::Event>* sink);

// The menu that picks a perk at a new level.  src: PC_PDB_2019 (class name, bases and field names)
class LevelUpMenu : public GameMenuBase, public BSTEventSink<PerkAdded::Event> {
public:
    // src: PC_PDB_2019 (bound name)
    LevelUpMenu(const UIMessage& arMessage);
    virtual ~LevelUpMenu();

    Scaleform::GFx::Value GridObj;                               // +E8
    std::unique_ptr<BSGFxShaderFXTarget> pInfoCard_mc;           // +108
    std::unique_ptr<BSGFxShaderFXTarget> pSelectionRect_mc;      // +110
    std::unique_ptr<BSGFxShaderFXTarget> pXPMeter_mc;            // +118
    BSScaleformExternalTexture GridTopTexture;                   // +120
    BSScaleformExternalTexture GridBottomTexture;                // +138
    BSScaleformExternalTexture OverlayTopTexture;                // +150
    BSScaleformExternalTexture OverlayBottomTexture;             // +168
    BSSoundHandle hPerkSound;                                    // +180
    bool bTexturesRegistered;                                    // +188
    bool bFromPipboy;                                            // +189
    bool bPerkAdded;                                             // +18A
    float fMousePrevX;                                           // +18C
    float fMousePrevY;                                           // +190
};

// Builds the level-up menu: its movie, the filter holder, the button bar, the perk card, the selection rectangle and
// the XP meter, shaded for the HUD; then listens for perks being added.
// src: PC_PDB_2019 0x140b38060
LevelUpMenu::LevelUpMenu(const UIMessage&)
    : bTexturesRegistered(false), bFromPipboy(false), bPerkAdded(false), fMousePrevX(0.0f), fMousePrevY(0.0f)
{
    uiMenuFlags |= 0x4010481;
    ucDepthPriority = 9;
    BSTSingletonSDMBase_pinstanceS_BSScaleformManager->LoadMovie(*this, pUIMovie, "LevelUpMenu", "root1.Menu_mc", Scaleform::GFx::Movie::kShowAll, 0.0f);
    BSGFxObject::make_unique_ptr(filterHolder, *pUIMovie.pObject, "root1.Menu_mc");
    BSGFxShaderFXTarget& menu = *filterHolder;
    shaderFXObjects.push_back(filterHolder.get());
    SetUpButtonBar(menu, "ButtonHintBar_mc", kGameplayHUDColor);
    BSGFxObject::make_unique_ptr(pInfoCard_mc, *pUIMovie.pObject, "root1.Menu_mc.PerkInfo_mc");
    float alpha = real_3f800000;
    pInfoCard_mc->CreateAndSetFiltersToHUD(kGameplayHUDColor, alpha);
    shaderFXObjects.push_back(pInfoCard_mc.get());
    BSGFxObject::make_unique_ptr(pSelectionRect_mc, *pUIMovie.pObject, "root1.Menu_mc.GridView_mc.SelectionRect_mc");
    pSelectionRect_mc->CreateAndSetFiltersToHUD(kGameplayHUDColor, alpha);
    shaderFXObjects.push_back(pSelectionRect_mc.get());
    BSGFxObject::make_unique_ptr(pXPMeter_mc, *pUIMovie.pObject, "root1.Menu_mc.XPMeterHolder_mc");
    pXPMeter_mc->CreateAndSetFiltersToHUD(kGameplayHUDColor, alpha);
    shaderFXObjects.push_back(pXPMeter_mc.get());
    PerkAdded_RegisterSink(this);
}
}   // namespace ns_LevelUpMenu_ctor

// @f4 0x140b388e0  game/interface/menus/LevelUpMenu.cpp:227
#pragma push_macro("SF_INLINE")
namespace ns_LevelUpMenu_Call {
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


// What a UI message asks of a menu.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Hide = 3,
};

// The queue of messages to menus.  src: PC_PDB_2019 (class name)
class UIMessageQueue {
public:
    // src: PC_PDB_2019 (bound name)
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type);
};
// The message queue singleton.  src: reasoned
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

namespace InterfaceStrings {
    // src: PC_PDB_2019 (bound name)
    const BSFixedString& QLevelUpMenu();
}

// The game's helpers for menus.  src: PC_PDB_2019 (namespace name)
namespace UIUtils {
    // src: PC_PDB_2019 (bound name)
    void PlayMenuSound(const char* sound);
}

namespace BSISoundDescriptor {
    // Extra data for a sound's resolution.  src: PC_PDB_2019 (struct name)
    struct ExtraResolutionData;
}

// A handle on a playing sound.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BSSoundHandle {
public:
    BSSoundHandle() : soundID((uint32_t)-1), assumeSuccess(false), state(0) {}
    // src: PC_PDB_2019 (bound names)
    bool Play();
    // BSSoundHandle::Stop  // src: PC_PDB_2019 0x141ac8110
    bool BSSoundHandle_Stop();
    bool Stop() { return BSSoundHandle_Stop(); }

    uint32_t soundID;
    bool assumeSuccess;
    uint8_t state;
};

// The audio system.  src: PC_PDB_2019 (class name)
class BSAudioManager {
public:
    // src: PC_PDB_2019 (bound name)
    void GetSoundHandleByName(BSSoundHandle& handle, const char* name, float volume, unsigned int flags,
        BSISoundDescriptor::ExtraResolutionData* extraData);
};
// BSAudioManager::QPlatformInstance  // src: PC_PDB_2019 0x141ac9a70
BSAudioManager* BSAudioManager_QInstance();


// The player.  src: PC_PDB_2019 (class name)
class PlayerCharacter : public Actor {
public:
    // src: PC_PDB_2019 (bound names)
    float GetLevelProgress() const;
    float GetLevelThreshold() const;
};
// The player singleton.  src: reasoned
extern PlayerCharacter* pPlayer_2;

// The menu cursor singleton.  src: reasoned
extern MenuCursor* BSTSingletonSDMBase_pinstanceS_MenuCursor;

// The level-up menu.  src: PC_PDB_2019 (class name); layout src: reasoned (the uses below)
class LevelUpMenu {
public:
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params& params);
protected:
    // src: PC_PDB_2019 (bound names)
    void PopulateGrid();
    void PlayPerkSound(unsigned int perkIndex);
    void GetPerkDescByRank(unsigned int perkIndex, unsigned int rank, Scaleform::GFx::Value* result);
    void SelectPerk(unsigned int perkIndex, unsigned int rank);

    uint8_t pad08[0xe0];
    Scaleform::GFx::Value GridObj;        // +E8
    uint8_t pad108[0x78];
    BSSoundHandle hPerkSound;              // +180
};

// Handles a call from the level-up menu's movie: fills the perk grid, plays and stops sounds, gives perk text and
// the player's level and experience, picks a perk, centres the cursor and closes the menu.
// src: PC_PDB_2019 0x140b388e0
void LevelUpMenu::Call(const Scaleform::GFx::FunctionHandler::Params& params)
{
    switch (static_cast<int>(reinterpret_cast<intptr_t>(params.pUserData))) {
    case 0:
        GridObj = params.pArgs[0];
        PopulateGrid();
        break;
    case 1:
        if (params.ArgCount == 1 && params.pArgs[0].IsString()) {
            UIUtils::PlayMenuSound(params.pArgs[0].GetString());
        }
        break;
    case 2: {
        BSSoundHandle hZoomSound;
        BSAudioManager_QInstance()->GetSoundHandleByName(hZoomSound, "UIPipBoyMapZoom", 0.0f, 0x10, 0);
        hZoomSound.Play();
        break;
    }
    case 3:
        if (params.ArgCount == 1 && params.pArgs[0].IsUInt()) {
            PlayPerkSound(params.pArgs[0].GetUInt());
        }
        break;
    case 4:
        hPerkSound.Stop();
        break;
    case 5:
        if (params.ArgCount == 2 && params.pArgs[0].IsUInt() && params.pArgs[1].IsNumber()) {
            GetPerkDescByRank(params.pArgs[0].GetUInt(), static_cast<unsigned int>(params.pArgs[1].GetNumber()), params.pRetVal);
        }
        break;
    case 6:
        if (params.ArgCount == 1) {
            params.pArgs[0].SetMember("level", Scaleform::GFx::Value(static_cast<unsigned int>(pPlayer_2->GetLevel())));
            params.pArgs[0].SetMember("currXP", Scaleform::GFx::Value(static_cast<double>(pPlayer_2->GetLevelProgress())));
            params.pArgs[0].SetMember("maxXP", Scaleform::GFx::Value(static_cast<double>(pPlayer_2->GetLevelThreshold())));
        }
        break;
    case 7:
        if (params.ArgCount == 2 && params.pArgs[0].IsUInt() && params.pArgs[1].IsInt()) {
            SelectPerk(params.pArgs[0].GetUInt(), params.pArgs[1].GetInt());
        }
        break;
    case 8:
        BSTSingletonSDMBase_pinstanceS_MenuCursor->CenterCursor();
        break;
    case 9: {
        UIMessageQueue* queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
        queue->AddMessage(InterfaceStrings::QLevelUpMenu(), kMessage_Hide);
        UIUtils::PlayMenuSound("UIMenuCancel");
        break;
    }
    }
}
}   // namespace ns_LevelUpMenu_Call
#pragma pop_macro("SF_INLINE")

// @f4 0x140b38fb0  game/interface/menus/LevelUpMenu.cpp:365
namespace ns_LevelUpMenu_InitTextures {
struct NiTexture : NiRefObject {
    BSFixedString m_kName;
};
template<class T> struct NiPointer {
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    void Acquire(T* object) { if (object) object->IncRefCount(); }
    void Release(T* object) { if (object) object->DecRefCount(); }
    NiPointer(const NiPointer& rhs) : m_pObject(rhs.m_pObject) { Acquire(m_pObject); }
    ~NiPointer() { Release(m_pObject); }
};
struct BSScaleformExternalTexture {
    NiPointer<NiTexture> spGamebryoTexture;
    unsigned int uiRenderTarget;
    BSFixedString TexturePath;
    NiTexture* BSScaleformExternalTexture_QGamebryoTexture() const;
    bool BSScaleformExternalTexture_SetTexture(NiTexture*);
};
struct GridValue {
    void* objectInterface; // +0x0
    unsigned int Type; // +0x8
    uint64_t value; // +0x10
    uint64_t dataAux; // +0x18
};
struct MenuContents {
    GridValue GridObj; // +0x0
    void* pInfoCard_mc; // +0x20
    void* pSelectionRect_mc; // +0x28
    void* pXPMeter_mc; // +0x30
    BSScaleformExternalTexture GridTopTexture; // +0x38
    BSScaleformExternalTexture GridBottomTexture; // +0x50
    BSScaleformExternalTexture OverlayTopTexture; // +0x68
    BSScaleformExternalTexture OverlayBottomTexture; // +0x80
};
struct LevelUpMenu {
    void LevelUpMenu_InitTextures() const;
};
extern __declspec(thread) int etMemContextS;
struct ScopedMemoryContext {
    int saved;
    explicit ScopedMemoryContext(int context) : saved(etMemContextS) {
        etMemContextS = context;
    }
    ~ScopedMemoryContext() { etMemContextS = saved; }
};
extern unsigned int S3_LevelUpMenu;
void BSFixedString_ctor_char(void*, const char*);
void BSFixedString_operator_assign(void*, void*);
void BSShaderManager_GetTexture(const char*, bool, NiPointer<NiTexture>&, bool, bool, bool);
extern "C" int atexit(void (*)());
extern BSFixedString topTextureID;
void atexit_LevelUpMenu_InitTextures_topTextureID();
extern BSFixedString bottomTextureID;
void atexit_LevelUpMenu_InitTextures_bottomTextureID();
extern BSFixedString overlayTopTextureID;
void atexit_LevelUpMenu_InitTextures_overlayTopTextureID();
extern BSFixedString overlayBottomTextureID;
void atexit_LevelUpMenu_InitTextures_overlayBottomTextureID();
template<unsigned int Mask>
static inline void loadTexture(BSScaleformExternalTexture& target, NiPointer<NiTexture>& output, BSFixedString& name, const char* label, const char* path, void (*cleanup)()) {
    if (!target.BSScaleformExternalTexture_QGamebryoTexture()) {
        if (!(S3_LevelUpMenu & Mask)) {
            S3_LevelUpMenu |= Mask;
            BSFixedString_ctor_char(&name, label);
            atexit(cleanup);
        }
        BSShaderManager_GetTexture(path, true, output, false, false, false);
        BSFixedString_operator_assign(&output.m_pObject->m_kName, &name);
        NiPointer<NiTexture> texture(output);
        target.BSScaleformExternalTexture_SetTexture(texture.m_pObject);
    }
}
void LevelUpMenu::LevelUpMenu_InitTextures() const {
    MenuContents& menu = *(MenuContents*)(this + 0xe8);
    if ((menu.GridObj.Type & 0x8f) == 10 && !menu.GridTopTexture.BSScaleformExternalTexture_QGamebryoTexture() && !menu.GridBottomTexture.BSScaleformExternalTexture_QGamebryoTexture()) {
        ScopedMemoryContext memoryContext(0x43);
        {
            NiPointer<NiTexture> sptempTexPtr;
            loadTexture<1>(menu.GridTopTexture, sptempTexPtr, topTextureID, "GridTop", "Textures\\Interface\\PerkGrid\\PerkGrid_Top_d.dds", atexit_LevelUpMenu_InitTextures_topTextureID);
            loadTexture<2>(menu.GridBottomTexture, sptempTexPtr, bottomTextureID, "GridBottom", "Textures\\Interface\\PerkGrid\\PerkGrid_Bottom_d.dds", atexit_LevelUpMenu_InitTextures_bottomTextureID);
            loadTexture<4>(menu.OverlayTopTexture, sptempTexPtr, overlayTopTextureID, "OverlayTop", "Textures\\Interface\\PerkGrid\\PerkGridOverlay_Top_d.dds", atexit_LevelUpMenu_InitTextures_overlayTopTextureID);
            loadTexture<8>(menu.OverlayBottomTexture, sptempTexPtr, overlayBottomTextureID, "OverlayBottom", "Textures\\Interface\\PerkGrid\\PerkGridOverlay_Bottom_d.dds", atexit_LevelUpMenu_InitTextures_overlayBottomTextureID);
        }
    }
}
}   // namespace ns_LevelUpMenu_InitTextures

// @f4 0x140b39660  game/interface/menus/LevelUpMenu.cpp:460
namespace ns_LevelUpMenu_OnLeftStickInput {
namespace Scaleform {
namespace GFx {
class Value {
public:
    Value(double number) : objectInterface(nullptr), type(VT_Number) { data.number = number; }

    ~Value() {
        if (IsManagedValue()) {
            objectInterface->ObjectRelease(this, data.object);
            objectInterface = nullptr;
        }
        type = VT_Undefined;
    }

    bool IsDisplayObject() const { return (type & VTF_TypeMask) == VT_DisplayObject; }

    bool Invoke(const char* method, Value* result, const Value* args, uint64_t count) const {
        return objectInterface->Invoke(data.object, result, method, args, count, IsDisplayObject());
    }

private:
    bool IsManagedValue() const { return (static_cast<unsigned char>(type >> 6) & 1) != 0; }

    class ObjectInterface {
    public:
        bool Invoke(void* object, Value* result, const char* method, const Value* args, uint64_t count, bool displayObject);
        void ObjectRelease(Value* value, void* object);
    };

    enum ValueType : unsigned { VT_Undefined = 0, VT_Number = 5, VT_DisplayObject = 10, VTF_TypeMask = 0x8f };
    ObjectInterface* objectInterface;
    ValueType type;
    union {
        double number;
        void* object;
    } data;
    uint64_t auxiliary;
};
}
}

enum MEM_CONTEXT { kMenuMemoryContext = 0x44 };
extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

private:
    MEM_CONTEXT previous;
};

class LevelUpMenu {
protected:
    void OnLeftStickInput(float x, float y);

private:
    unsigned char menuState[0xe8];
    Scaleform::GFx::Value perkGrid;
};

// src: PC_PDB_2019 0x140b39660
void LevelUpMenu::OnLeftStickInput(float afXVal, float afYVal) {
    AutoMemContext context(kMenuMemoryContext);
    if (perkGrid.IsDisplayObject()) {
        Scaleform::GFx::Value params[2] = {afXVal, afYVal};
        perkGrid.Invoke("onLeftStickInput", nullptr, params, 2);
    }
}
}   // namespace ns_LevelUpMenu_OnLeftStickInput

// @f4 0x140b397a0  game/interface/menus/LevelUpMenu.cpp:473
namespace ns_LevelUpMenu_ZoomGrid {
namespace Scaleform {
namespace GFx {
class Value {
public:
    Value(double number) : objectInterface(nullptr), type(VT_Number) { data.number = number; }

    ~Value() {
        if ((static_cast<unsigned char>(type >> kManagedFlagBit) & 1) != 0) {
            objectInterface->ObjectRelease(this, data.object);
            objectInterface = nullptr;
        }
        type = VT_Undefined;
    }

    bool Invoke(const char* method, Value* result, const Value* args, uint64_t count) const {
        return objectInterface->Invoke(data.object, result, method, args, count,
                                       (type & VTF_TypeMask) == VT_DisplayObject);
    }

private:
    class ObjectInterface {
    public:
        bool Invoke(void* object, Value* result, const char* method, const Value* args, uint64_t count,
                    bool displayObject);
        void ObjectRelease(Value* value, void* object);
    };

    enum ValueType : unsigned int { VT_Undefined = 0, VT_Number = 5, VT_DisplayObject = 10, VTF_TypeMask = 0x8f };
    enum { kManagedFlagBit = 6 };
    ObjectInterface* objectInterface;
    ValueType type;
    union {
        double number;
        void* object;
    } data;
    uint64_t auxiliary;
};
}
}

enum MEM_CONTEXT { kMenuMemoryContext = 0x44 };
extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

private:
    MEM_CONTEXT previous;
};

class BSInputDeviceManager;
extern BSInputDeviceManager* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
extern "C" bool BSInputDeviceManager_QUsingGamepad(const BSInputDeviceManager* manager); // IsGamepadEnabled
extern const float fPipboyGridZoomSpeed_uValue_str; // Grid zoom speed.
extern const float fPipboyGridZoomWheelSpeed_uValue_str; // Non-gamepad zoom multiplier.
extern float appTimer_fDelta; // Frame delta time.

class LevelUpMenu {
protected:
    void ZoomGrid(float amount);

private:
    unsigned char menuState[0xe8];
    Scaleform::GFx::Value perkGrid;
};

// src: PC_PDB_2019 0x140b397a0
void LevelUpMenu::ZoomGrid(float afZoomVal) {
    AutoMemContext context(kMenuMemoryContext);
    float inputScale = 1.0f;
    if (!BSInputDeviceManager_QUsingGamepad(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager))
        inputScale = fPipboyGridZoomWheelSpeed_uValue_str;
    Scaleform::GFx::Value zoomVal[1] = {inputScale * afZoomVal * fPipboyGridZoomSpeed_uValue_str * appTimer_fDelta};
    perkGrid.Invoke("ZoomGrid", nullptr, zoomVal, 1);
}
}   // namespace ns_LevelUpMenu_ZoomGrid

// @f4 0x140b39970  game/interface/menus/LevelUpMenu.cpp:590
#pragma push_macro("SF_INLINE")
namespace ns_LevelUpMenu_GetPerkDescByRank {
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
    // src: PC_PDB_2019 (bound name)
    void Deallocate(void* block, bool aligned);

    // A block of scratch memory that lives as long as the object.  src: PC_PDB_2019 (class name); layout src:
    // reasoned (one pointer)
    class AutoScrapBuffer {
    public:
        // src: PC_PDB_2019 (bound names)
        AutoScrapBuffer(size_t size, size_t alignment);
        ~AutoScrapBuffer();
        void* GetPtr() const { return pData; }

        void* pData;
    };

protected:
    // src: PC_PDB_2019 (bound name)
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: PC_PDB_2019 (cbuffer, uiinitFence)
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// The empty string.  src: reasoned
extern const char str_empty[];

// The heap policy of BSStringT.  src: PC_PDB_2019 (class name)

// The engine's string.  src: PC_PDB_2019 (class name and layout); member functions src: reasoned (the inlined code)
template <class C, int N, class Policy>
class BSStringT {
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    ~BSStringT()
    {
        C* string = pString;
        if (string) {
            MemoryManager::GetSingleton().Deallocate(string, false);
        }
    }
    // src: PC_PDB_2019 (bound name)
    bool Set(const C* string, uint64_t maxLength);
    const C* c_str() const { return pString ? pString : str_empty; }
    __forceinline unsigned int GetLength() const { return sLen == 0xffff ? static_cast<unsigned int>(strlen(pString)) : sLen; }

    C* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

namespace Scaleform {
// Scaleform's counted pointer.  src: modding community (Scaleform SDK)
template <class C>
class Ptr {
public:
    C& operator*() const { return *pObject; }
    C* pObject;
};
}

// The game's helpers for menus.  src: PC_PDB_2019 (namespace name)
namespace UIUtils {
    // src: PC_PDB_2019 (bound name)
    void CreateManagedString(Scaleform::GFx::Movie& movie, Scaleform::GFx::Value* result, const char* string);
}

// A record of the game's data.  src: PC_PDB_2019 (class name)
class TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    static TESForm* GetFormByNumericID(unsigned int formID);
};

// A perk.  src: PC_PDB_2019 (class name); layout src: reasoned (the next rank at +80)
class BGSPerk : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    void BuildDescriptionString(BSString& description) const;

    uint8_t pad000[0x80];
    BGSPerk* nextPerk;   // +80
};

// The Pip-Boy's perk data.  src: PC_PDB_2019 (class name)
class PipboyPerksData {
public:
    // src: PC_PDB_2019 (bound name)
    static void GetPerkRankInfo(const BGSPerk* perk, const BGSPerk*& firstRank, unsigned int& rank,
        unsigned int& rankCount);
};

// A menu.  src: PC_PDB_2019 (class name and layout)
class IMenu {
public:
    virtual ~IMenu();
    uint8_t pad08[0x38];
    Scaleform::Ptr<Scaleform::GFx::Movie> uiMovie;   // +40
};

// The level-up menu.  src: PC_PDB_2019 (class name)
class LevelUpMenu : public IMenu {
protected:
    // src: PC_PDB_2019 (bound name)
    void GetPerkDescByRank(unsigned int aPerkID, unsigned int aRankToShow, Scaleform::GFx::Value* apReturnObj);
};

// Gives the description of one rank of a perk, as a string of the menu's movie.
// src: PC_PDB_2019 0x140b39970
void LevelUpMenu::GetPerkDescByRank(unsigned int aPerkID, unsigned int aRankToShow, Scaleform::GFx::Value* apReturnObj)
{
    BGSPerk* perk = static_cast<BGSPerk*>(TESForm::GetFormByNumericID(aPerkID));
    unsigned int uihighestPlayerPerkRank = 0;
    unsigned int uimaxPerkRank = 0;
    const BGSPerk* plowestPerkInChain = 0;
    PipboyPerksData::GetPerkRankInfo(perk, plowestPerkInChain, uihighestPlayerPerkRank, uimaxPerkRank);
    for (unsigned int i = 0; perk && i < aRankToShow && i < uimaxPerkRank - 1; ++i) {
        perk = perk->nextPerk;
    }
    if (perk) {
        BSString tmp;
        perk->BuildDescriptionString(tmp);
        if (tmp.GetLength()) {
            Scaleform::GFx::Value tempVal;
            UIUtils::CreateManagedString(*uiMovie, apReturnObj, tmp.c_str());
        }
    }
}
}   // namespace ns_LevelUpMenu_GetPerkDescByRank
#pragma pop_macro("SF_INLINE")

// @f4 0x140b3b7e0  bsmenu/tmenufactory.h:49
namespace ns_TMenuFactory_LevelUpMenu_g_pLevelUpMenuNameA_CreateMenu {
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
class LevelUpMenu : public IMenu {
public:
    // LevelUpMenu::LevelUpMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    LevelUpMenu* LevelUpMenu_ctor(UIMessage& message);
};

// src: modding community (Buffout 4 PDB)
extern char* g_pLevelUpMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a LevelUpMenu.  src: modding community (Buffout 4 PDB)
template <>
IMenu* TMenuFactory<LevelUpMenu, &g_pLevelUpMenuName>::CreateMenu(UIMessage& arMessage)
{
    MemoryContextScope context(66);
    void* memory = Scaleform_Memory_pGlobalHeap->Alloc(0x198);  // sizeof(LevelUpMenu)
    if (memory) {
        return static_cast<LevelUpMenu*>(memory)->LevelUpMenu_ctor(arMessage);
    }
    return 0;
}
}   // namespace ns_TMenuFactory_LevelUpMenu_g_pLevelUpMenuNameA_CreateMenu

// @f4 0x142a84880  game/interface/menus/LevelUpMenu.cpp:53
namespace ns_init_bTEMPGridRowsByLevel {
// src: PC_PDB_2019 0x142a84880: bTEMPGridRowsByLevel. One definition, two functions: its dynamic initializer 0x142a84880 and its atexit
// destructor 0x142bcc810.
SettingT<INISettingCollection> bTEMPGridRowsByLevel("bTEMPGridRowsByLevel:Pipboy", false);
}   // namespace ns_init_bTEMPGridRowsByLevel

// @f4 0x142a84990  game/interface/menus/LevelUpMenu.cpp:51
// src: PC_PDB_2019 0x142a84990: fPipboyGridZoomSpeed. One definition, two functions: its dynamic initializer 0x142a84990 and its atexit
// destructor 0x142bcc8a0.
SettingT<INISettingCollection> fPipboyGridZoomSpeed("fPipboyGridZoomSpeed:Pipboy", 2.0f);

// @f4 0x142bcc810
namespace ns_atexit_bTEMPGridRowsByLevel {
// src: PC_PDB_2019 0x142a84880: bTEMPGridRowsByLevel. One definition, two functions: its dynamic initializer 0x142a84880 and its atexit
// destructor 0x142bcc810.
SettingT<INISettingCollection> bTEMPGridRowsByLevel("bTEMPGridRowsByLevel:Pipboy", false);
}   // namespace ns_atexit_bTEMPGridRowsByLevel

// @f4 0x142bcc860
// src: PC_PDB_2019 0x142a84920: fPipboyGridMoveSpeed. One definition, two functions: its dynamic initializer 0x142a84920 and its atexit
// destructor 0x142bcc860.
SettingT<INISettingCollection> fPipboyGridMoveSpeed("fPipboyGridMoveSpeed:Pipboy", 600.0f);

// @f4 0x142bcc8a0
namespace ns_atexit_fPipboyGridZoomSpeed {
// src: PC_PDB_2019 0x142a84990: fPipboyGridZoomSpeed. One definition, two functions: its dynamic initializer 0x142a84990 and its atexit
// destructor 0x142bcc8a0.
SettingT<INISettingCollection> fPipboyGridZoomSpeed("fPipboyGridZoomSpeed:Pipboy", 2.0f);
}   // namespace ns_atexit_fPipboyGridZoomSpeed

// @f4 0x142bcc8e0
// src: PC_PDB_2019 0x142a84a00: fPipboyGridZoomWheelSpeed. One definition, two functions: its dynamic initializer 0x142a84a00 and its atexit
// destructor 0x142bcc8e0.
SettingT<INISettingCollection> fPipboyGridZoomWheelSpeed("fPipboyGridZoomWheelSpeed:Pipboy", 2.0f);
