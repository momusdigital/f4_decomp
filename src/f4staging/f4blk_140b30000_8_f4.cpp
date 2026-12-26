// src/f4staging/f4blk_140b30000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <memory>
#include <new>
#include "BSFixedString.h"
#include "NiRefObject.h"

// @f4 0x140b38060
namespace f4m_140b38060 {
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
// A colour.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class NiColor {
public:
    NiColor(float r, float g, float b) : r(r), g(g), b(b) {}
    float r;
    float g;
    float b;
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
            new (&static_cast<T*>(data)[index]) T(item);
        }
        return index;
    }
};

// A rectangle.  src: PC_PDB_2019 (struct name); layout src: modding community (CommonLibF4)
template <class T>
struct NiRect {
    T left;
    T right;
    T top;
    T bottom;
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
extern BSScaleformManager* DAT_1458de410;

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
extern UIMessageQueue* DAT_1458d0ac8;

// The alpha of the shaded objects.  src: reasoned
extern float DAT_142c48d60;

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    uint8_t pad08[8];
};
// An object that takes input events.  src: PC_PDB_2019 (class name)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
    bool inputEventHandlingEnabled;
};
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

// A receiver of one kind of event.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

// A handle to a playing sound.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
struct BSSoundHandle {
    BSSoundHandle() : soundID(0xffffffff), assumeSuccess(false), state(0) {}
    uint32_t soundID;
    bool assumeSuccess;
    int8_t state;
};

// A texture a Scaleform movie shows.  src: PC_PDB_2019 (class name)
class BSScaleformExternalTexture {
public:
    // src: PC_PDB_2019 (bound names)
    BSScaleformExternalTexture();
    ~BSScaleformExternalTexture();
    uint8_t pad00[0x18];
};

// The event of a perk being added.  src: PC_PDB_2019 (namespace name)
namespace PerkAdded {
    struct Event;
}
// PerkAdded::RegisterSink  // src: modding community (Buffout 4 PDB) 0x14056f2d0
void FUN_14056f2d0(BSTEventSink<PerkAdded::Event>* sink);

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
    DAT_1458de410->LoadMovie(*this, pUIMovie, "LevelUpMenu", "root1.Menu_mc", Scaleform::GFx::Movie::kShowAll, 0.0f);
    BSGFxObject::make_unique_ptr(filterHolder, *pUIMovie.pObject, "root1.Menu_mc");
    BSGFxShaderFXTarget& menu = *filterHolder;
    shaderFXObjects.push_back(filterHolder.get());
    SetUpButtonBar(menu, "ButtonHintBar_mc", kGameplayHUDColor);
    BSGFxObject::make_unique_ptr(pInfoCard_mc, *pUIMovie.pObject, "root1.Menu_mc.PerkInfo_mc");
    float alpha = DAT_142c48d60;
    pInfoCard_mc->CreateAndSetFiltersToHUD(kGameplayHUDColor, alpha);
    shaderFXObjects.push_back(pInfoCard_mc.get());
    BSGFxObject::make_unique_ptr(pSelectionRect_mc, *pUIMovie.pObject, "root1.Menu_mc.GridView_mc.SelectionRect_mc");
    pSelectionRect_mc->CreateAndSetFiltersToHUD(kGameplayHUDColor, alpha);
    shaderFXObjects.push_back(pSelectionRect_mc.get());
    BSGFxObject::make_unique_ptr(pXPMeter_mc, *pUIMovie.pObject, "root1.Menu_mc.XPMeterHolder_mc");
    pXPMeter_mc->CreateAndSetFiltersToHUD(kGameplayHUDColor, alpha);
    shaderFXObjects.push_back(pXPMeter_mc.get());
    FUN_14056f2d0(this);
}
}   // namespace f4m_140b38060

// @f4 0x140b388e0
#pragma push_macro("SF_INLINE")
namespace f4m_140b388e0 {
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

class BSFixedString;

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
extern UIMessageQueue* DAT_1458d0ac8;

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
    bool FUN_141ac8110();
    bool Stop() { return FUN_141ac8110(); }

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
BSAudioManager* FUN_141ac9a70();

// An actor.  src: PC_PDB_2019 (class name)
class Actor {
public:
    // src: PC_PDB_2019 (bound name)
    unsigned short GetLevel() const;
};

// The player.  src: PC_PDB_2019 (class name)
class PlayerCharacter : public Actor {
public:
    // src: PC_PDB_2019 (bound names)
    float GetLevelProgress() const;
    float GetLevelThreshold() const;
};
// The player singleton.  src: reasoned
extern PlayerCharacter* DAT_145aa4388;

// The mouse cursor of the menus.  src: PC_PDB_2019 (class name)
class MenuCursor {
public:
    // src: PC_PDB_2019 (bound name)
    void CenterCursor();
};
// The menu cursor singleton.  src: reasoned
extern MenuCursor* DAT_145a67210;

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
        BSSoundHandle handle;
        FUN_141ac9a70()->GetSoundHandleByName(handle, "UIPipBoyMapZoom", 0.0f, 0x10, 0);
        handle.Play();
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
            params.pArgs[0].SetMember("level", Scaleform::GFx::Value(static_cast<unsigned int>(DAT_145aa4388->GetLevel())));
            params.pArgs[0].SetMember("currXP", Scaleform::GFx::Value(static_cast<double>(DAT_145aa4388->GetLevelProgress())));
            params.pArgs[0].SetMember("maxXP", Scaleform::GFx::Value(static_cast<double>(DAT_145aa4388->GetLevelThreshold())));
        }
        break;
    case 7:
        if (params.ArgCount == 2 && params.pArgs[0].IsUInt() && params.pArgs[1].IsInt()) {
            SelectPerk(params.pArgs[0].GetUInt(), params.pArgs[1].GetInt());
        }
        break;
    case 8:
        DAT_145a67210->CenterCursor();
        break;
    case 9: {
        UIMessageQueue* queue = DAT_1458d0ac8;
        queue->AddMessage(InterfaceStrings::QLevelUpMenu(), kMessage_Hide);
        UIUtils::PlayMenuSound("UIMenuCancel");
        break;
    }
    }
}
}   // namespace f4m_140b388e0
#pragma pop_macro("SF_INLINE")

// @f4 0x140b38fb0
namespace f4m_140b38fb0 {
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
    NiTexture* FUN_142114570() const;
    bool FUN_142114450(NiTexture*);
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
    void FUN_140b38fb0() const;
};
extern __declspec(thread) int DAT_146a8c9c0;
struct ScopedMemoryContext {
    int saved;
    explicit ScopedMemoryContext(int context) : saved(DAT_146a8c9c0) {
        DAT_146a8c9c0 = context;
    }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = saved; }
};
extern unsigned int DAT_145a673c8;
void FUN_141b41d40(void*, const char*);
void FUN_141b41ed0(void*, void*);
void FUN_1427d61f0(const char*, bool, NiPointer<NiTexture>&, bool, bool, bool);
extern "C" int atexit(void (*)());
extern BSFixedString DAT_145a673c0;
void DAT_142bcc950();
extern BSFixedString DAT_145a673d0;
void DAT_142bcc850();
extern BSFixedString DAT_145a673d8;
void DAT_142bcc930();
extern BSFixedString DAT_145a673e0;
void DAT_142bcc920();
template<unsigned int Mask>
static inline void loadTexture(BSScaleformExternalTexture& target, NiPointer<NiTexture>& output, BSFixedString& name, const char* label, const char* path, void (*cleanup)()) {
    if (!target.FUN_142114570()) {
        if (!(DAT_145a673c8 & Mask)) {
            DAT_145a673c8 |= Mask;
            FUN_141b41d40(&name, label);
            atexit(cleanup);
        }
        FUN_1427d61f0(path, true, output, false, false, false);
        FUN_141b41ed0(&output.m_pObject->m_kName, &name);
        NiPointer<NiTexture> texture(output);
        target.FUN_142114450(texture.m_pObject);
    }
}
void LevelUpMenu::FUN_140b38fb0() const {
    MenuContents& menu = *(MenuContents*)((uint8_t*)this + 0xe8);
    if ((menu.GridObj.Type & 0x8f) == 10 && !menu.GridTopTexture.FUN_142114570() && !menu.GridBottomTexture.FUN_142114570()) {
        ScopedMemoryContext memoryContext(0x43);
        {
            NiPointer<NiTexture> sptempTexPtr;
            loadTexture<1>(menu.GridTopTexture, sptempTexPtr, DAT_145a673c0, "GridTop", "Textures\\Interface\\PerkGrid\\PerkGrid_Top_d.dds", DAT_142bcc950);
            loadTexture<2>(menu.GridBottomTexture, sptempTexPtr, DAT_145a673d0, "GridBottom", "Textures\\Interface\\PerkGrid\\PerkGrid_Bottom_d.dds", DAT_142bcc850);
            loadTexture<4>(menu.OverlayTopTexture, sptempTexPtr, DAT_145a673d8, "OverlayTop", "Textures\\Interface\\PerkGrid\\PerkGridOverlay_Top_d.dds", DAT_142bcc930);
            loadTexture<8>(menu.OverlayBottomTexture, sptempTexPtr, DAT_145a673e0, "OverlayBottom", "Textures\\Interface\\PerkGrid\\PerkGridOverlay_Bottom_d.dds", DAT_142bcc920);
        }
    }
}
}   // namespace f4m_140b38fb0
