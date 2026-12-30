// Functions of game/interface/menus/StreamingInstallMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <memory>
#include <new>
#include <string.h>
#include "MemoryManager.h"
#include <intrin.h>
#include "Setting.h"
#include "shared/BSInputEventUser.h"
#include "shared/IMenu.h"
#include "shared/NiRect.h"
#include "shared/SWFToCodeFunctionHandler.h"
#include "BSFixedString.h"
#include "BSTEventSink.h"
#include "shared/BSStringT.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "shared/NiColor.h"
#include "types/UIMessage.h"
#include "types/HUDModeType.h"

// @f4 0x140bc5530  game/interface/menus/StreamingInstallMenu.cpp:75
namespace ns_StreamingInstallMenu_ctor {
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
// The engine's string.  src: PC_PDB_2019 (class name)

// The seconds before the install menu plays its next movie.  src: reasoned
extern unsigned int uPlayVideoDelay_uValue_str;
// A flag the install menu clears when it opens.  src: reasoned
extern bool StreamingInstallMenu_MovieIsPreLoading;

// The menu shown while the game installs from a stream.  src: PC_PDB_2019 (class name and field names)
class StreamingInstallMenu : public GameMenuBase {
public:
    // src: PC_PDB_2019 (bound name)
    StreamingInstallMenu(const UIMessage& arMessage);
    virtual ~StreamingInstallMenu();

    bool isLoopingBinkShown;                                           // +E0
    std::unique_ptr<BSGFxShaderFXTarget> pProgressTextTextbox;         // +E8
    std::unique_ptr<BSGFxShaderFXTarget> pProgressNumberTextbox;       // +F0
    std::unique_ptr<BSGFxShaderFXTarget> pProgressPercentCharTextbox;  // +F8
    std::unique_ptr<BSGFxShaderFXTarget> pFilterHolder;                // +100
    std::unique_ptr<BSGFxShaderFXTarget> pLoadingIcon;                 // +108
    std::unique_ptr<BSGFxShaderFXTarget> pBackgroundScreen;            // +110
    unsigned short MoviePlayIndex;                                     // +118
    float MovieDelayTimer;                                             // +11C
    bool PostIntallationInitialized;                                   // +120
    bool ReadyToStartGame;                                             // +121
    float MovieDelayTimerConfig;                                       // +124
    BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> RandomMoviePlaylistA;  // +128
};

// Builds the install menu: its timers and movie, then the progress text fields, the loading icon and the background,
// shaded for the HUD.
// src: PC_PDB_2019 0x140bc5530
StreamingInstallMenu::StreamingInstallMenu(const UIMessage&)
    : isLoopingBinkShown(false), MoviePlayIndex(0)
{
    uiMenuFlags |= 0x8281;
    StreamingInstallMenu_MovieIsPreLoading = false;
    eInputContext = 24;
    MovieDelayTimerConfig = static_cast<float>(uPlayVideoDelay_uValue_str);
    MovieDelayTimer = MovieDelayTimerConfig;
    PostIntallationInitialized = false;
    ReadyToStartGame = false;
    if (BSTSingletonSDMBase_pinstanceS_BSScaleformManager->LoadMovie(*this, pUIMovie, "StreamingInstallMenu", "root1.FilterHolder_mc.Menu_mc",
            Scaleform::GFx::Movie::kNoBorder, 0.0f)) {
        BSGFxObject::make_unique_ptr(pFilterHolder, *pUIMovie.pObject, "root1.FilterHolder_mc.Menu_mc");
        BSGFxObject::make_unique_ptr(pProgressTextTextbox, MenuObj, "ProgressText_tf");
        shaderFXObjects.push_back(pProgressTextTextbox.get());
        BSGFxObject::make_unique_ptr(pProgressNumberTextbox, MenuObj, "ProgressNumber_tf");
        shaderFXObjects.push_back(pProgressNumberTextbox.get());
        BSGFxObject::make_unique_ptr(pProgressPercentCharTextbox, MenuObj, "ProgressPercentChar_tf");
        shaderFXObjects.push_back(pProgressPercentCharTextbox.get());
        BSGFxObject::make_unique_ptr(pLoadingIcon, MenuObj, "VaultTecLoading_mc");
        shaderFXObjects.push_back(pLoadingIcon.get());
        BSGFxObject::make_unique_ptr(pBackgroundScreen, MenuObj, "Background_mc");
        shaderFXObjects.push_back(pBackgroundScreen.get());
        float alpha = real_3f800000;
        pProgressTextTextbox->CreateAndSetFiltersToHUD(kGameplayHUDColor, alpha);
        pProgressNumberTextbox->CreateAndSetFiltersToHUD(kGameplayHUDColor, alpha);
        pProgressPercentCharTextbox->CreateAndSetFiltersToHUD(kGameplayHUDColor, alpha);
        pLoadingIcon->CreateAndSetFiltersToHUD(kGameplayHUDColor, alpha);
        pBackgroundScreen->CreateAndSetFiltersToHUD(kMenuNoColorBackground, alpha);
    }
}
}   // namespace ns_StreamingInstallMenu_ctor

// @f4 0x140bc5eb0  game/interface/menus/StreamingInstallMenu.cpp:330
namespace ns_StreamingInstallMenu_Call {
namespace Scaleform {
namespace GFx {
class Movie;

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Number = 5,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8f,
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        void ObjectRelease(Value* value, void* data);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, unsigned __int64 argCount,
            bool isDisplayObject);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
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
    void SetNumber(double value)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Number;
        mValue.NValue = value;
    }
    bool Invoke(const char* name, Value* result, const Value* args, unsigned __int64 argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    union ValueUnion {
        double NValue;
        void* pData;
    } mValue;
    unsigned __int64 DataAux;
};

// A Scaleform callback.  src: PC_PDB_2019 (class name)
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

// The platform's game streaming (install while playing).  src: PC_PDB_2019 (class name)
class BSGameStreamUtility {
public:
    // src: PC_PDB_2019 (bound name)
    static BSGameStreamUtility& QInstance();
    virtual ~BSGameStreamUtility();
    // Slots 1 to 3, which this function does not use.  src: reasoned (placeholders)
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    // How much of the game is installed, from 0 to 1.  src: reasoned (slot 4)
    virtual float VirtualSlot04();
};

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params& params);
    virtual void MapCodeObjectFunctions();
};

// A menu.  src: PC_PDB_2019 (class name and virtual order); layout src: modding community (CommonLibF4 IMenu)
class IMenu : public SWFToCodeFunctionHandler {
public:
    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;    // +20
    uint8_t pad40[0xa0];
};

// The base of the game's menus.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
};

// The menu shown while the game installs.  src: PC_PDB_2019 (class name and layout)
class StreamingInstallMenu : public GameMenuBase {
public:
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params& params);

    uint8_t padE0[0x40];
    bool PostIntallationInitialized;  // +120
    bool ReadyToStartGame;            // +121
};

// Answers the install menu's movie: until the game is ready to start, its first callback asks for the install
// progress, sent back (at most 1) to SetInstallProgress.
// src: PC_PDB_2019 0x140bc5eb0
void StreamingInstallMenu::Call(const Scaleform::GFx::FunctionHandler::Params& params)
{
    if (static_cast<int>(reinterpret_cast<intptr_t>(params.pUserData)) == 0 && !ReadyToStartGame) {
        Scaleform::GFx::Value Progress;
        float progress = BSGameStreamUtility::QInstance().VirtualSlot04();
        if (progress >= 1.0f) {
            progress = 1.0f;
        }
        Progress.SetNumber(progress);
        menuObj.Invoke("SetInstallProgress", 0, &Progress, 1);
    }
}
}   // namespace ns_StreamingInstallMenu_Call

// @f4 0x140bc66d0  bscore/BSStringUtilities.h:77
namespace ns_BSStringUtilities_SplitString_StreamingInstallMenu {
extern "C" __declspec(dllimport) int __cdecl strcpy_s(char*, size_t, const char*);

extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern uint8_t BSTArrayBase_IAllocatorFunctor_vftable;

class SplitArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

struct BSString
{
    char* pData;        // +0x0
    uint16_t length;    // +0x8
    uint16_t capacity;  // +0xa
};

struct AllocatorFunctor
{
    void* vtable;                    // +0x0
    BSTArrayHeapAllocator* allocator; // +0x8
};

char* BSstristr_TESDataHandler(char* apString, const char* apSubString);
void BSStringT_char_1_DynamicMemoryManagementPol_Set(BSString* apString, const char* apText, uint64_t aLength);

static inline void FreeStringMemory(void* memory)
{
    MemoryManager::Instance().Deallocate(memory, false);
}

void BSStringUtilities_SplitString_StreamingInstallMenu(const char* apString, const char* apSubString, SplitArray& arSplitStrings, bool abAllowEmptyFields)
{
    uint32_t stringSize = (uint32_t)strlen(apString) + 1;
    MemoryManager::AutoScrapBuffer buff(stringSize, 8);
    char* buffer = (char*)buff.pPtr;
    strcpy_s(buffer, stringSize, apString);

    if (arSplitStrings.data != 0)
    {
        if (arSplitStrings.size != 0)
        {
            uint64_t count = arSplitStrings.size;
            BSString* item = (BSString*)arSplitStrings.data;
            do
            {
                if (item->pData != 0)
                {
                    FreeStringMemory(item->pData);
                    item->pData = 0;
                }
                ++item;
                --count;
            } while (count != 0);
        }
        arSplitStrings.Deallocate();
        arSplitStrings.size = 0;
    }

    uint32_t subStringLength = (uint32_t)strlen(apSubString);
    char* segment = buffer;
    char* match = BSstristr_TESDataHandler(segment, apSubString);

    while (match != 0)
    {
        *match = 0;
        if (abAllowEmptyFields || *segment != 0)
        {
            BSString temp;
            temp.pData = 0;
            temp.length = 0;
            temp.capacity = 0;
            BSStringT_char_1_DynamicMemoryManagementPol_Set(&temp, segment, 0);

            {
                AllocatorFunctor functor;
                functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
                functor.allocator = &arSplitStrings;
                uint32_t index = arSplitStrings.AddUninitialized(
                    *(BSTArrayBase::IAllocatorFunctor*)&functor, arSplitStrings.capacity, 0x10);
                functor.vtable = &BSTArrayBase_IAllocatorFunctor_vftable;

                BSString* dest = (BSString*)((uint8_t*)arSplitStrings.data + (uint64_t)index * 0x10);
                if (dest != 0)
                {
                    dest->length = temp.length;
                    uint16_t capacity = temp.capacity;
                    temp.length = 0;
                    temp.capacity = 0;
                    dest->capacity = capacity;
                    char* data = temp.pData;
                    temp.pData = 0;
                    dest->pData = data;
                }
                else if (temp.pData != 0)
                {
                    FreeStringMemory(temp.pData);
                    temp.pData = 0;
                }
            }
        }
        segment = match + subStringLength;
        match = BSstristr_TESDataHandler(segment, apSubString);
    }

    if (abAllowEmptyFields || *segment != 0)
    {
        BSString temp;
        temp.pData = 0;
        temp.length = 0;
        temp.capacity = 0;
        BSStringT_char_1_DynamicMemoryManagementPol_Set(&temp, segment, 0);

        AllocatorFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &arSplitStrings;
        uint32_t index = arSplitStrings.AddUninitialized(
            *(BSTArrayBase::IAllocatorFunctor*)&functor, arSplitStrings.capacity, 0x10);

        BSString* dest = (BSString*)((uint8_t*)arSplitStrings.data + (uint64_t)index * 0x10);
        if (dest != 0)
        {
            dest->length = temp.length;
            dest->capacity = temp.capacity;
            dest->pData = temp.pData;
        }
        else if (temp.pData != 0)
        {
            FreeStringMemory(temp.pData);
        }
    }
}
}   // namespace ns_BSStringUtilities_SplitString_StreamingInstallMenu

// @f4 0x140bc6b80  bsmenu/tmenufactory.h:49
namespace ns_TMenuFactory_CreateMenu_StreamingInstallMenu {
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
class StreamingInstallMenu : public IMenu {
public:
    // StreamingInstallMenu::StreamingInstallMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    StreamingInstallMenu* StreamingInstallMenu_ctor(UIMessage& message);
};

// src: modding community (Buffout 4 PDB)
extern char* g_pStreamingInstallMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a StreamingInstallMenu.  src: modding community (Buffout 4 PDB)
template <>
IMenu* TMenuFactory<StreamingInstallMenu, &g_pStreamingInstallMenuName>::CreateMenu(UIMessage& arMessage)
{
    MemoryContextScope context(66);
    void* memory = Scaleform_Memory_pGlobalHeap->Alloc(0x140);  // sizeof(StreamingInstallMenu)
    if (memory) {
        return static_cast<StreamingInstallMenu*>(memory)->StreamingInstallMenu_ctor(arMessage);
    }
    return 0;
}
}   // namespace ns_TMenuFactory_CreateMenu_StreamingInstallMenu

// @f4 0x142a8bf50  game/interface/menus/StreamingInstallMenu.cpp:49
namespace ns_init_bLoadVideoAsync {
// src: PC_PDB_2019 0x142a8bf50: bLoadVideoAsync. One definition, two functions: its dynamic initializer 0x142a8bf50 and its atexit
// destructor 0x142bd0ca0.
SettingT<INISettingCollection> bLoadVideoAsync("bInstallMenuLoadVideoAsync:General", false);
}   // namespace ns_init_bLoadVideoAsync

// @f4 0x142a8bff0  game/interface/menus/StreamingInstallMenu.cpp:45
// src: PC_PDB_2019 0x142a8bff0: sStreamInstallVideoPlayList. One definition, two functions: its dynamic initializer 0x142a8bff0 and its atexit
// destructor 0x142bd0ce0.
SettingT<INISettingCollection> sStreamInstallVideoPlayList("sStreamInstallVideoPlayList:General", "STRENGTH.bk2;PERCEPTION.bk2;ENDURANCE.bk2;CHARISMA.bk2;INTELLIGENCE.bk2;AGILITY.bk2;LUCK.bk2");

// @f4 0x142a8c050  game/interface/menus/StreamingInstallMenu.cpp:46
namespace ns_init_uPlayVideoDelay {
// src: PC_PDB_2019 0x142a8c050: uPlayVideoDelay. One definition, two functions: its dynamic initializer 0x142a8c050 and its atexit
// destructor 0x142bd0d20.
SettingT<INISettingCollection> uPlayVideoDelay("uInstallMenuPlayVideoDelay:General", 30u);
}   // namespace ns_init_uPlayVideoDelay

// @f4 0x142bd0ca0
// src: PC_PDB_2019 0x142a8bf50: bLoadVideoAsync. One definition, two functions: its dynamic initializer 0x142a8bf50 and its atexit
// destructor 0x142bd0ca0.
SettingT<INISettingCollection> bLoadVideoAsync("bInstallMenuLoadVideoAsync:General", false);

// @f4 0x142bd0ce0
namespace ns_atexit_sStreamInstallVideoPlayList {
// src: PC_PDB_2019 0x142a8bff0: sStreamInstallVideoPlayList. One definition, two functions: its dynamic initializer 0x142a8bff0 and its atexit
// destructor 0x142bd0ce0.
SettingT<INISettingCollection> sStreamInstallVideoPlayList("sStreamInstallVideoPlayList:General", "STRENGTH.bk2;PERCEPTION.bk2;ENDURANCE.bk2;CHARISMA.bk2;INTELLIGENCE.bk2;AGILITY.bk2;LUCK.bk2");
}   // namespace ns_atexit_sStreamInstallVideoPlayList

// @f4 0x142bd0d20
// src: PC_PDB_2019 0x142a8c050: uPlayVideoDelay. One definition, two functions: its dynamic initializer 0x142a8c050 and its atexit
// destructor 0x142bd0d20.
SettingT<INISettingCollection> uPlayVideoDelay("uInstallMenuPlayVideoDelay:General", 30u);
