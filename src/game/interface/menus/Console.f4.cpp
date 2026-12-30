// Functions of game/interface/menus/Console in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include <memory>
#include <new>
#include "Setting.h"
#include <string.h>
#include "NiPoint3.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "shared/BSInputEventUser.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "shared/IMenu.h"
#include "shared/NiRect.h"
#include "shared/SWFToCodeFunctionHandler.h"
#include "shared/NiColor.h"
#include "shared/BSGFxShaderFXTarget.h"
#include "BSTEventSink.h"
#include "TESObjectREFR.h"
#include "AIProcess.h"
#include "shared/NiColorA.h"
#include "BSExtraData.h"
#include "NiPointer.h"
#include "NiAVObject.h"
#include "shared/HandleManager.h"
#include "types/UIMessage.h"
#include "types/HUDModeType.h"
#include "types/Script.h"
#include "types/UI.h"
#include "types/TESObjectCELL.h"
#include "types/BaseExtraList.h"
#include "types/ExtraDataList.h"
#include "types/ExtraTimeLeft.h"
#include "types/LOADED_REF_DATA.h"
#include "types/TESFullName.h"

// @f4 0x14125a720  game/interface/menus/Console.cpp:729
#pragma push_macro("SF_INLINE")
namespace ns_Console_ctor {
// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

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
    SF_INLINE void SetString(const char* v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_String;
        mValue.pString = v;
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


// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;
// Sets the thread's memory context for its lifetime.  src: reasoned
class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// The controller rumble.  src: PC_PDB_2019 (namespace name)
namespace Rumble {
    // Pauses the rumble while it lives.  src: PC_PDB_2019 (class name)
    class AutoRumblePause;
}

// The console menu.  src: PC_PDB_2019 (class name, base and field names)
class Console : public GameMenuBase {
public:
    // src: PC_PDB_2019 (bound name)
    Console(const UIMessage& arMessage);
    virtual ~Console();

    // Whether the console was opened.  src: reasoned
    static bool Console_bCreated;

    Rumble::AutoRumblePause* pRumbleLock;   // +E0
    bool bMinimized;                        // +E8
};

// Builds the console: loads its movie, sets its depth and input context, and records that it was opened.
// src: PC_PDB_2019 0x14125a720
Console::Console(const UIMessage&) : pRumbleLock(0), bMinimized(false)
{
    {
        MemoryContextScope context(66);
        uiMenuFlags |= 0x887;
        BSTSingletonSDMBase_pinstanceS_BSScaleformManager->LoadMovie(*this, pUIMovie, "Console", "root1.AnimHolder_mc.Menu_mc", Scaleform::GFx::Movie::kNoScale, 0.0f);
        ucDepthPriority = 19;
        eInputContext = 6;
    }
    Console_bCreated = true;
}
}   // namespace ns_Console_ctor
#pragma pop_macro("SF_INLINE")

// @f4 0x14125b230  game/interface/menus/Console.cpp:1198
namespace ns_Console_OnButtonEventRelease {
namespace BSStringPool
{
    class Entry;
}

// Interned string handle; its constructor is the game's.
class BSFixedString
{
public:
    BSFixedString(const char* a_cstr);

    bool operator==(const BSFixedString& a_other) const
    {
        return pData == a_other.pData;
    }

    BSStringPool::Entry* pData;     // 0x00
};

// The thread's memory context.
extern __declspec(thread) unsigned int etMemContextS;

// Sets the thread's memory context for a scope and restores the old one at the end of it.
class ScopedMemoryContext
{
public:
    ScopedMemoryContext(unsigned int a_context)
        : m_oldContext(etMemContextS)
    {
        etMemContextS = a_context;
    }

    ~ScopedMemoryContext()
    {
        etMemContextS = m_oldContext;
    }

private:
    unsigned int m_oldContext;
};


// An untyped reference handle: an index and an age packed into 32 bits.
template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int handle;            // 0x00
};

// A typed reference handle. It is passed and returned through memory, so it has a copy constructor.
template <class T, class HandleType>
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& a_other)
        : handle(a_other.handle)
    {
    }

    HandleType handle;              // 0x00
};

// The engine's dynamic array, on the shared base types.
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int a_index)
    {
        return static_cast<T*>(this->data)[a_index];
    }
};

// The user events of the game, as interned strings.
namespace UserEvents
{
    const BSFixedString& QPickPrevious();
}

// The developer console.
class BSGFxShaderFXTarget;
class ButtonHintBar;
class Console
{
public:
    virtual bool OnButtonEventRelease(const BSFixedString& arEventName);

    void SetCurrentPickREFR(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> a_pick);

    void* unk008;                   // 0x008
    void* unk010;                   // 0x010
    void* unk018;                   // 0x018
    void* MenuObj_pObjectInterface;                   // 0x020
    void* unk028;                   // 0x028
    void* MenuObj_mValue;                   // 0x030
    void* MenuObj_DataAux;                   // 0x038
    void* pUIMovie_pObject;                   // 0x040
    void* CustomRendererName_pData;                   // 0x048
    void* MenuName_pData;                   // 0x050
    void* unk058;                   // 0x058
    void* unk060;                   // 0x060
    void* unk068;                   // 0x068
    void* ShaderFXObjectsA_pBuffer;                   // 0x070
    void* unk078;                   // 0x078
    void* unk080;                   // 0x080
    BSGFxShaderFXTarget* pFilterHolder__Myptr;                   // 0x088
    ButtonHintBar* pButtonHintBar_mc__Myptr;                   // 0x090
    void* CachedColorFXInfosA_pBuffer;                   // 0x098
    void* unk0A0;                   // 0x0A0
    void* unk0A8;                   // 0x0A8
    void* CachedBackgroundFXInfosA_pBuffer;                   // 0x0B0
    void* unk0B8;                   // 0x0B8
    void* unk0C0;                   // 0x0C0
    void* unk0C8;                   // 0x0C8
    void* MenuHUDMode_AlignedBuffer;                   // 0x0D0
    void* unk0D8;                   // 0x0D8
    void* pRumbleLock;              // 0x0E0  Rumble::AutoRumblePause*
    bool bMinimized;                // 0x0E8
};

extern unsigned int UserEvents_QPickNext_local_static_guard;      // guard of PickNextStr
extern BSFixedString UserEvents_QPickNext_PickNextStr;     // PickNextStr
extern void atexit_UserEvents_QPickNext_PickNextStr();            // destructor of PickNextStr

// The references the console steps through with PickNext and PickPrevious, the one picked now, and the player's
// handle, which stands in when none is.
extern BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>> Console_ConsolePickRefs;
extern int Console_iCurrentPickIndex;               // -1 when none is picked
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> BSUntypedPointerHandle_21_5_hNull;

// src: PC_PDB_2019 0x14125b230
bool Console::OnButtonEventRelease(const BSFixedString& arEventName)
{
    ScopedMemoryContext memoryContext(0x42);

    if (bMinimized)
    {
        return false;
    }

    // Q14: initialisation of the local static PickNextStr, written out.
    unsigned int flags = UserEvents_QPickNext_local_static_guard;
    if ((flags & 1) == 0)
    {
        flags |= 1;
        UserEvents_QPickNext_local_static_guard = flags;
        new (&UserEvents_QPickNext_PickNextStr) BSFixedString("PickNext");
        atexit(atexit_UserEvents_QPickNext_PickNextStr);
    }

    if (arEventName == UserEvents_QPickNext_PickNextStr)
    {
        // Q14: the size is unsigned; the cast keeps the comparison unsigned.
        if (static_cast<unsigned int>(Console_iCurrentPickIndex + 1) < Console_ConsolePickRefs.size)
        {
            ++Console_iCurrentPickIndex;
        }
        else
        {
            Console_iCurrentPickIndex = -1;
        }
    }
    else if (arEventName == UserEvents::QPickPrevious())
    {
        // Q14: compared with -1 itself, as the game does, not as a sign test.
        if (Console_iCurrentPickIndex <= -1)
        {
            Console_iCurrentPickIndex = Console_ConsolePickRefs.size - 1;
        }
        else
        {
            --Console_iCurrentPickIndex;
        }
    }
    else
    {
        return false;
    }

    // Q14: the size is unsigned; the cast keeps the comparison unsigned.
    if (Console_iCurrentPickIndex >= 0 && static_cast<unsigned int>(Console_iCurrentPickIndex) < Console_ConsolePickRefs.size)
    {
        SetCurrentPickREFR(Console_ConsolePickRefs[Console_iCurrentPickIndex]);
    }
    else
    {
        SetCurrentPickREFR(BSUntypedPointerHandle_21_5_hNull);
    }
    return true;
}
}   // namespace ns_Console_OnButtonEventRelease

// @f4 0x14125b3b0  game/interface/menus/Console.cpp:752
namespace ns_Console_Call {
// Files the thread's allocations under a memory context for its scope.
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPreviousContext(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPreviousContext; }

    uint32_t uiPreviousContext;
};

class BSFixedString;

namespace Scaleform
{
    namespace GFx
    {
        class Movie;

        // src: Scaleform GFx 4 SDK (GFx::Value, 0x18 bytes)
        class Value
        {
        public:
            enum ValueType
            {
                VT_String = 6,
                VTC_ManagedBit = 0x40,
                VTC_ConvertBit = 0x80,
                VTC_TypeMask = VTC_ConvertBit | 0x0f
            };

            ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
            bool IsString() const { return GetType() == VT_String; }
            bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
            const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

            void* pObjectInterface;   // 0x00
            ValueType Type;           // 0x08
            union ValueUnion
            {
                const char* pString;
                const char** pStringManaged;
                void* pData;
            } mValue;                 // 0x10
        };

        // src: Scaleform GFx 4 SDK (GFx::FunctionHandler)
        class FunctionHandler
        {
        public:
            struct Params
            {
                Value* pRetVal;          // 0x00
                Movie* pMovie;           // 0x08
                Value* pThis;            // 0x10
                Value* pArgsWithThis;    // 0x18
                Value* pArgs;            // 0x20
                unsigned int ArgCount;   // 0x28
                void* pUserData;         // 0x30
            };

            virtual ~FunctionHandler();
            virtual void Call(const Params& params) = 0;
        };
    }
}

enum UI_MESSAGE_TYPE
{
    UI_MESSAGE_HIDE = 3
};

// src: PC_PDB_2019 (UIMessageQueue)
class UIMessageQueue
{
public:
    void AddMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType);
};

namespace InterfaceStrings
{
    const BSFixedString& QConsole();
}

extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;   // the UI message queue singleton

// src: PC_PDB_2019 (Console: the console menu, its ActionScript callbacks)
class Console : public Scaleform::GFx::FunctionHandler
{
public:
    enum CallbackType
    {
        CALLBACK_EXECUTE_COMMAND = 0,
        CALLBACK_HIDE = 1
    };

    virtual void Call(const Params& params);

    static void ExecuteCommand(const char* apCommand);
};

// The console menu's ActionScript callbacks: runs an entered command, or closes the menu.
// src: PC_PDB_2019 0x14125b3b0
void Console::Call(const Params& params)
{
    switch (static_cast<CallbackType>(reinterpret_cast<uint64_t>(params.pUserData)))
    {
    case CALLBACK_EXECUTE_COMMAND:
        if (params.ArgCount == 1 && params.pArgs[0].IsString() && strlen(params.pArgs[0].GetString()) > 0)
            ExecuteCommand(params.pArgs[0].GetString());
        break;
    case CALLBACK_HIDE:
    {
        ScopedMemoryContext kContext(0x42);
        UIMessageQueue* pQueue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
        pQueue->AddMessage(InterfaceStrings::QConsole(), UI_MESSAGE_HIDE);
        break;
    }
    }
}
}   // namespace ns_Console_Call

// @f4 0x14125b4a0  game/interface/menus/Console.cpp:774
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_Console_ExecuteCommand {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class DynamicMemoryManagementPol {
public:
    ~DynamicMemoryManagementPol() {
        char* p = this->pData;
        if (p) {
            MemoryManager::Instance().Deallocate(p, false);
            this->pData = 0;
        }
    }

    char* pData;
    uint16_t usSize;
    uint16_t usMaxSize;
};

template <class CharT, int N, class Policy>
class BSStringT : public Policy {
public:
    const CharT* Get() const {
        return this->pData ? this->pData : "";
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    struct Iterator {
        T* pCur;
        Iterator(T* apCur) : pCur(apCur) {}
        bool operator!=(const Iterator& aOther) const { return pCur != aOther.pCur; }
        Iterator& operator++() { ++pCur; return *this; }
        T* operator->() const { return pCur; }
        T& operator*() const { return *pCur; }
    };

    ~BSTArray() {
        Clear();
    }

    void Clear() {
        T* pItems = static_cast<T*>(this->QBuffer());
        if (pItems) {
            if (this->size) {
                size_t count = this->size;
                do {
                    pItems->~T();
                    ++pItems;
                } while (--count);
            }
            this->Deallocate();
            this->size = 0;
        }
    }

    uint32_t Add();

    T& operator[](uint32_t index) {
        return static_cast<T*>(this->QBuffer())[index];
    }

    Iterator begin() {
        return Iterator((this->size == 0) ? 0 : static_cast<T*>(this->QBuffer()));
    }

    Iterator end() {
        return Iterator((this->size == 0) ? 0 : static_cast<T*>(this->QBuffer()) + this->size);
    }
};

namespace BSStringUtilities {
    template <class StringT, class Allocator>
    void SplitString(const char* apInput, const char* apDelimiter, BSTArray<StringT, Allocator>& aOut, bool abKeepEmpty);
}


struct ConsoleCommand {
    Script kCommandScript;
    Script kConditionScript;
};

class ConsoleLog {
public:
    uint8_t pad00[0x18];
    bool bField18;
    void PrintLine(const char* apFormat, ...);
};


namespace InterfaceStrings {
    const BSFixedString& QConsole();
}

class Main {
public:
    static void DoBeforeNewOrLoad();
};

namespace {
    bool ProcessCommand(const char* apCommand, char* apBuffer, uint32_t aBufferSize);
}

class Console {
public:
    static void ExecuteCommand(const char* apCommand);
};

extern __declspec(thread) uint32_t etMemContextS;
extern bool Main_bGameDataLoaded;
extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern BSTArray<ConsoleCommand, BSTArrayHeapAllocator> Console_QueuedCommandArray;

struct AutoThreadState {
    uint32_t uiSavedState;
    AutoThreadState(uint32_t aNewState) : uiSavedState(etMemContextS) {
        etMemContextS = aNewState;
    }
    ~AutoThreadState() {
        etMemContextS = uiSavedState;
    }
};

// src: PC_PDB_2019 0x14125b4a0
void Console::ExecuteCommand(const char* apCommand) {
    AutoThreadState kThreadState(0x42);

    if (!Main_bGameDataLoaded) {
        Main::DoBeforeNewOrLoad();
    }

    UI* pUI = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    ConsoleLog* pLog = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
    pLog->bField18 = !pUI->GetMenuOpen(InterfaceStrings::QConsole());
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(apCommand);

    char processedCommand[1024];
    if (ProcessCommand(apCommand, processedCommand, sizeof(processedCommand))) {
        BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSScrapArrayAllocator> commandArray;
        BSStringUtilities::SplitString(processedCommand, "ForEachRef[", commandArray, false);

        BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSScrapArrayAllocator>::Iterator pforEachCommand = commandArray.begin();
        BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSScrapArrayAllocator>::Iterator pEnd = commandArray.end();
        while (pforEachCommand != pEnd) {
            uint32_t uiCmdIndex = Console_QueuedCommandArray.Add();
            const char* pCommandText = pforEachCommand->Get();

            if (pCommandText != commandArray[0].Get() || _strnicmp(processedCommand, "ForEachRef[", 11) == 0) {
                const char* pEndBracket = strchr(pCommandText, ']');
                if (pEndBracket) {
                    char conditionText[1024];
                    memset(conditionText, 0, sizeof(conditionText));
                    strcpy_s(conditionText, sizeof(conditionText),
                             (pCommandText != pEndBracket)
                                 ? "float fresult\nref refr\nset refr to GetSelectedRef\nset fresult to "
                                 : "");
                    strncat_s(conditionText, sizeof(conditionText), pCommandText,
                              static_cast<uint32_t>(pEndBracket - pCommandText));
                    ConsoleCommand* pconsoleCommand = &Console_QueuedCommandArray[uiCmdIndex];
                    pconsoleCommand->kConditionScript.SetText(conditionText);
                    pCommandText = pEndBracket + 1;
                }
            }

            ConsoleCommand* pconsoleCommand = &Console_QueuedCommandArray[uiCmdIndex];
            pconsoleCommand->kCommandScript.SetText(pCommandText);
            ++pforEachCommand;
        }
    }

    BSTSingletonSDMBase_pinstanceS_ConsoleLog->bField18 = false;
}
}   // namespace ns_Console_ExecuteCommand
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14125bd40  game/interface/menus/Console.cpp:1740
namespace ns_Console_ToggleOpenConsole {

enum UI_MESSAGE_TYPE {
    UI_MESSAGE_SHOW = 1,
    UI_MESSAGE_HIDE = 3,
};


class UIMessageQueue {
public:
    void AddMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType);
};

namespace InterfaceStrings {
const BSFixedString& QConsole();
}

// The UI and UIMessageQueue singleton instances.
extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

// Sets the thread's memory context for the lifetime of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

private:
    uint32_t uiPrevious;
};

class Console {
public:
    static void ToggleOpenConsole();
};

// src: PC_PDB_2019 0x14125bd40
void Console::ToggleOpenConsole() {
    ScopedMemoryContext context(0x42);
    UI* pUI = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    bool bOpen = pUI->GetMenuOpen(InterfaceStrings::QConsole());
    UI_MESSAGE_TYPE eType = bOpen ? UI_MESSAGE_HIDE : UI_MESSAGE_SHOW;
    UIMessageQueue* pQueue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    pQueue->AddMessage(InterfaceStrings::QConsole(), eType);
}
}   // namespace ns_Console_ToggleOpenConsole

// @f4 0x14125c670  game/interface/menus/Console.cpp:1410
namespace ns_Console_DisplayRef {
class PlayerCharacter;
class TESKey;
struct DoorTeleportData;
struct REFR_LOCK;

extern const char str_NONE[];
extern const char str_Locked[];
extern const char str_current_Furniture_s_08x[];
extern const char str_Owner_name_s_08x[];
extern const char str_Player_is_friend_of_owner_faction_s_08x[];
extern const char str_Count_d[];
extern const char str_Time_Left_0_2f[];
extern const char str_Furniture_UNKNOWN_UNKNOWN_index_u[];
extern const char str_Furniture_s_08x_index_u[];
extern const char str_Orentation_d_deg[];
extern const char str_Unlocked[];
extern const char str_Lock_s_s[];
extern const char str_Key_s[];
extern const char str_Persistent[];
extern const char str_Teleport_Cell_s_Door_s[];
extern const char str_Action_Flags[];
extern const char str_USE_DEFAULT[];
extern const char str_ACTIVATE[];
extern const char str_OPEN[];
extern const char str_OPEN_BY_DEFAULT[];
extern const char str_Promoted_By[];
extern const float RAD_TO_DEG_Console;
extern SettingT<INISettingCollection> iDebugTextTopBottomOffset;
extern BSSpinLock ExtraPromotedRef_Lock;
extern PlayerCharacter* pPlayer_2;
extern int ilastLoc;
extern unsigned int BSGraphics_gState_uiBackBufferWidth;
extern bool DebugText_bFullHelp;

extern SettingT<GameSettingCollection>* pLockLevelNames[];

class DebugText {
public:
    static DebugText* Instance(bool create);
    static float GetDebugTextFontHeight();
    void DeleteAllDebugText();
    int Print(const char* text, float x, float y, int alignment, int id,
              float duration, int flags, const NiColorA* color);
};


struct ReadExtraDataLock {
    BSReadWriteLock* lock;
    explicit ReadExtraDataLock(BSReadWriteLock& target) : lock(&target)
    {
        lock->LockForRead();
    }
    ~ReadExtraDataLock()
    {
        if (lock)
            lock->UnlockRead();
    }
};

template<class T> struct BSTSmartPointer {
    T* pPtr;
    T* get() const { return pPtr; }
    T* operator->() const { return pPtr; }
};
struct PromotedRefOwners : BSTArrayHeapAllocator, BSTArrayBase {};
struct ExtraPromotedRef : BSExtraData {
    PromotedRefOwners owners;
};

class BGSInventoryList;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    const BSTSmartPointer<ExtraDataList>& GetExtraList() const { return spExtraList; }

    unsigned char referenceInterfaces[0x88];
    TESObjectCELL* pParentCell;
    NiPoint3 angles;
    float anglePadding;
    NiPoint3 location;
    float locationPadding;
    TESForm* baseObject;
    unsigned char referenceDataPadding[8];
    LOADED_REF_DATA* loadedData;
    BGSInventoryList* inventoryList;
    BSTSmartPointer<ExtraDataList> spExtraList;
    unsigned short refScale;
    unsigned char modelState;
    bool predestroyed;
};

struct ActorState {
    struct Vtable {
        void (*movementStateMethods[36])();
        int (*DoGetSitSleepState)(const ActorState*);
    };
    const Vtable* vtable;
    unsigned int movementFlags;
    unsigned int actionFlags;
    int GetSitSleepState() const { return vtable->DoGetSitSleepState(this); }
};
class Actor : public TESObjectREFR {
public:
    static const Actor* FromReference(const TESObjectREFR* ref)
    {
        enum { ActorForm = 0x41 };
        // Q14: Select the form address before converting it to the actor type.
        const void* actor = ref->cFormType == ActorForm ? ref : 0;
        return static_cast<const Actor*>(actor);
    }

    unsigned char magicTarget[0x18];
    ActorState movementState;
    unsigned char eventInterfaces[0x1c8];
    AIProcess* pCurrentProcess;
};

class TESKey : public TESForm {
public:
    unsigned char boundObjectData[0x48];
    TESFullName name;
};

struct REFR_LOCK {
    unsigned char cBaseLevel;
    TESKey* pKey;
    unsigned char cFlags;
    unsigned int uiNumTries;
};
struct RefHandle {
    unsigned int value;
};
struct DoorTeleportData {
    TESObjectCELL* pTransitionCell;
    RefHandle hLinkedDoor;
};
template<class T> class NiPointer {
public:
    T* m_pObject;
};
extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const RefHandle*, NiPointer<TESObjectREFR>&);

struct ResolvedReference {
    TESObjectREFR* object;
    ResolvedReference(const RefHandle* handle, NiPointer<TESObjectREFR>& resolved)
    {
        resolved.m_pObject = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, resolved);
        object = resolved.m_pObject;
    }
    ~ResolvedReference()
    {
        if (object)
            object->BSHandleRefObject::DecRefCount();
    }
};

class BSString {
public:
    BSString() : pString(0), sLen(0), sMaxLen(0) {}
    ~BSString()
    {
        char* buffer = pString;
        if (buffer)
            MemoryManager::Instance().Deallocate(buffer, false);
    }
    const char* c_str() const { return pString ? pString : ""; }
    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};
struct PromotionDisplay {
    bool& first;
    BSString& text;
};

extern "C" {
    bool BSStringT_char_1_DynamicMemoryManagementPol_Set(BSString*, const char*, unsigned int);
    BSExtraData* TESObjectREFR_GetExtraData(TESObjectREFR*, unsigned char);
    BSString& BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(BSString*, const char*);
    int BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(BSString*, const char*, ...);
    BSExtraData* BaseExtraList_GetExtraData(const BaseExtraList*, unsigned char);
    BSExtraData* ExtraDataList_GetPersistentCell(const ExtraDataList*);
    int REFR_LOCK_GetLockLevel(const REFR_LOCK*, const TESObjectREFR*);
    TESObjectCELL* DoorTeleportData_GetTeleportCell(const DoorTeleportData*);
    bool TESObjectREFR_GetRefPersists(const TESObjectREFR*);
    bool TESObjectREFR_GetPermanentlyPersistent(const TESObjectREFR*);
    int TESObjectREFR_GetActionFlag(const TESObjectREFR*);
    const char* TESObjectREFR_GetBaseFullName(const TESObjectREFR*);
    bool TESObjectREFR_IsFurniture(const TESObjectREFR*);
    TESForm* TESObjectREFR_GetOwner(const TESObjectREFR*);
    int TESObjectREFR_GetValue(const TESObjectREFR*);
    DoorTeleportData* TESObjectREFR_GetTeleport(const TESObjectREFR*);
    REFR_LOCK* TESObjectREFR_GetLock(const TESObjectREFR*);
    const RefHandle* AIProcess_GetCurrentFurniture(const AIProcess*, RefHandle*);
    unsigned int AIProcess_GetFurnitureIndex(const AIProcess*);
    bool PlayerCharacter_IsFriendAnOwner(const PlayerCharacter*, const TESForm*, int);
    bool BSTArray_TESForm_BSTArrayHeapAllocator_ForEach_lambda_02321fea(const PromotedRefOwners*, const PromotionDisplay&);
}

class Console {
public:
    void DisplayRef(NiPointer<TESObjectREFR>& aspREFR);
};

// src: PC_PDB_2019 0x14125c670
void Console::DisplayRef(NiPointer<TESObjectREFR>& aspREFR)
{
    enum { FactionForm = 0x0e, TimeLeft = 0x27, PromotedRef = 0x8c };
    enum { UseDefault = 1, Activate = 2, Open = 4, OpenByDefault = 8 };

    const int lineHeight = static_cast<int>(DebugText::GetDebugTextFontHeight());
    const int top = iDebugTextTopBottomOffset.uValue.i;
    int y = top + 30;
    const float x = static_cast<float>(static_cast<int64_t>(BSGraphics_gState_uiBackBufferWidth)) * 0.5f;
    DebugText::Instance(true)->DeleteAllDebugText();

    if (aspREFR.m_pObject) {
        BSString xMessage;
        DebugText::Instance(true)->Print("", x, static_cast<float>(top), 2, -1, -1.0f, 0, 0);

        if (DebugText_bFullHelp) {
            NiPointer<TESObjectREFR> spfurn;
            NiPointer<TESObjectREFR> spfur;
            NiPointer<TESObjectREFR> splinkedDoor;
            const Actor* actor = Actor::FromReference(aspREFR.m_pObject);
            if (actor && actor->pCurrentProcess) {
                RefHandle handle;
                ResolvedReference furniture(AIProcess_GetCurrentFurniture(actor->pCurrentProcess, &handle), spfurn);
                if (furniture.object) {
                    const unsigned int formID = furniture.object->iFormID;
                    BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(&xMessage, str_current_Furniture_s_08x, furniture.object->GetFormEditorID(), formID);
                }
                DebugText::Instance(true)->Print(xMessage.c_str(), x, static_cast<float>(y), 2, -1, -1.0f, 0, 0);
                y += lineHeight;
            }

            if (TESObjectREFR_GetOwner(aspREFR.m_pObject)) {
                TESForm* owner = TESObjectREFR_GetOwner(aspREFR.m_pObject);
                const unsigned int formID = owner->iFormID;
                BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(&xMessage, str_Owner_name_s_08x, owner->GetFormEditorID(), formID);
                DebugText::Instance(true)->Print(xMessage.c_str(), x, static_cast<float>(y), 2, -1, -1.0f, 0, 0);
                y += lineHeight;
                if (owner->cFormType == FactionForm) {
                    PlayerCharacter* player = pPlayer_2;
                    const int value = TESObjectREFR_GetValue(aspREFR.m_pObject);
                    if (PlayerCharacter_IsFriendAnOwner(player, owner, value)) {
                        const unsigned int factionID = owner->iFormID;
                        BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(&xMessage, str_Player_is_friend_of_owner_faction_s_08x, owner->GetFormEditorID(), factionID);
                        DebugText::Instance(true)->Print(xMessage.c_str(), x, static_cast<float>(y), 2, -1, -1.0f, 0, 0);
                        y += lineHeight;
                    }
                }
            }

            if (aspREFR.m_pObject->GetExtraList()->GetCount() != 1) {
                BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(&xMessage, str_Count_d, aspREFR.m_pObject->GetExtraList()->GetCount());
                DebugText::Instance(true)->Print(xMessage.c_str(), x, static_cast<float>(y), 2, -1, -1.0f, 0, 0);
                y += lineHeight;
            }

            const ExtraTimeLeft* timer;
            {
                ExtraDataList* extras = aspREFR.m_pObject->spExtraList.get();
                ReadExtraDataLock readLock(extras->ExtraRWLock);
                timer = static_cast<const ExtraTimeLeft*>(BaseExtraList_GetExtraData(&extras->ExtraData, TimeLeft));
            }
            if (timer) {
                BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(&xMessage, str_Time_Left_0_2f, timer->fTime);
                DebugText::Instance(true)->Print(xMessage.c_str(), x, static_cast<float>(y), 2, -1, -1.0f, 0, 0);
                y += lineHeight;
            }

            const Actor* seated = static_cast<const Actor*>(aspREFR.m_pObject);
            if (Actor::FromReference(aspREFR.m_pObject) && seated->movementState.GetSitSleepState()) {
                RefHandle current;
                if (AIProcess_GetCurrentFurniture(seated->pCurrentProcess, &current)->value == 0) {
                    BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(&xMessage, str_Furniture_UNKNOWN_UNKNOWN_index_u, AIProcess_GetFurnitureIndex(seated->pCurrentProcess));
                } else {
                    RefHandle handle;
                    ResolvedReference furniture(AIProcess_GetCurrentFurniture(seated->pCurrentProcess, &handle), spfur);
                    if (furniture.object) {
                        const unsigned int formID = furniture.object->iFormID;
                        const unsigned int index = AIProcess_GetFurnitureIndex(seated->pCurrentProcess);
                        BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(&xMessage, str_Furniture_s_08x_index_u, furniture.object->GetFormEditorID(), formID, index);
                        DebugText::Instance(true)->Print(xMessage.c_str(), x, static_cast<float>(y), 2, -1, -1.0f, 0, 0);
                        y += lineHeight;
                    }
                }
            }

            if (TESObjectREFR_IsFurniture(aspREFR.m_pObject)) {
                BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(&xMessage, str_Orentation_d_deg, static_cast<int>(RAD_TO_DEG_Console * aspREFR.m_pObject->angles.z));
                DebugText::Instance(true)->Print(xMessage.c_str(), x, static_cast<float>(y), 2, -1, -1.0f, 0, 0);
                y += lineHeight;
            }

            if (TESObjectREFR_GetLock(aspREFR.m_pObject)) {
                REFR_LOCK* lock = TESObjectREFR_GetLock(aspREFR.m_pObject);
                const bool locked = (lock->cFlags & 1) != 0;
                const Setting& level = *pLockLevelNames[REFR_LOCK_GetLockLevel(lock, aspREFR.m_pObject)];
                const char* status = locked ? str_Locked : str_Unlocked;
                BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(&xMessage, str_Lock_s_s, level.uValue.str, status);
                DebugText::Instance(true)->Print(xMessage.c_str(), x, static_cast<float>(y), 2, -1, -1.0f, 0, 0);
                y += lineHeight;
                if (lock->pKey) {
                    BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(&xMessage, str_Key_s, lock->pKey->name.GetFullName());
                    DebugText::Instance(true)->Print(xMessage.c_str(), x, static_cast<float>(y), 2, -1, -1.0f, 0, 0);
                    y += lineHeight;
                }
            }

            if (TESObjectREFR_GetTeleport(aspREFR.m_pObject)) {
                DoorTeleportData* teleport = TESObjectREFR_GetTeleport(aspREFR.m_pObject);
                TESObjectCELL* cell = DoorTeleportData_GetTeleportCell(teleport);
                RefHandle handle = teleport->hLinkedDoor;
                ResolvedReference door(&handle, splinkedDoor);
                const char* cellName = "Unknown";
                const char* doorName = cellName;
                if (cell && cell->GetFullName())
                    cellName = cell->GetFullName();
                else if (door.object && ExtraDataList_GetPersistentCell(door.object->spExtraList.get()))
                    cellName = str_Persistent;
                if (door.object && TESObjectREFR_GetBaseFullName(door.object))
                    doorName = TESObjectREFR_GetBaseFullName(door.object);
                BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(&xMessage, str_Teleport_Cell_s_Door_s, cellName, doorName);
                DebugText::Instance(true)->Print(xMessage.c_str(), x, static_cast<float>(y), 2, -1, -1.0f, 0, 0);
                y += lineHeight;
            }

            const int action = TESObjectREFR_GetActionFlag(aspREFR.m_pObject);
            if (action) {
                char message[256];
                strcpy_s(message, sizeof(message), str_Action_Flags);
                if (action & UseDefault)
                    strcat_s(message, sizeof(message), str_USE_DEFAULT);
                if (action & Activate)
                    strcat_s(message, sizeof(message), str_ACTIVATE);
                if (action & Open)
                    strcat_s(message, sizeof(message), str_OPEN);
                if (action & OpenByDefault)
                    strcat_s(message, sizeof(message), str_OPEN_BY_DEFAULT);
                BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(&xMessage, message);
                DebugText::Instance(true)->Print(xMessage.c_str(), x, static_cast<float>(y), 2, -1, -1.0f, 0, 0);
                y += lineHeight;
            }

            if (TESObjectREFR_GetRefPersists(aspREFR.m_pObject) && !TESObjectREFR_GetPermanentlyPersistent(aspREFR.m_pObject)) {
                BSStringT_char_1_DynamicMemoryManagementPol_Set(&xMessage, str_Promoted_By, 0);
                ExtraPromotedRef* promoted = static_cast<ExtraPromotedRef*>(TESObjectREFR_GetExtraData(aspREFR.m_pObject, PromotedRef));
                if (promoted && promoted->owners.size > 0) {
                    bool bfirst = true;
                    PromotionDisplay display = {bfirst, xMessage};
                    ExtraPromotedRef_Lock.Lock();
                    BSTArray_TESForm_BSTArrayHeapAllocator_ForEach_lambda_02321fea(&promoted->owners, display);
                    ExtraPromotedRef_Lock.Unlock();
                } else {
                    BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(&xMessage, str_NONE);
                }
                DebugText::Instance(true)->Print(xMessage.c_str(), x, static_cast<float>(y), 2, -1, -1.0f, 0, 0);
                y += lineHeight;
            }
        }
    } else {
        DebugText::Instance(true)->Print("", x, static_cast<float>(iDebugTextTopBottomOffset.uValue.i), 2, -1, -1.0f, 0, 0);
    }

    const int lastY = y;
    for (; y < ilastLoc; y += lineHeight)
        DebugText::Instance(true)->Print("", x, static_cast<float>(y), 2, -1, -1.0f, 0, 0);
    ilastLoc = lastY;
}
}   // namespace ns_Console_DisplayRef

// @f4 0x14125d2b0  game/interface/menus/Console.cpp:1651
namespace ns_Console_SetCurrentPickREFR {
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& aRhs)
    {
        iBits = aRhs.iBits;
        return *this;
    }
    bool operator==(const BSUntypedPointerHandle& aRhs) const { return iBits == aRhs.iBits; }

    unsigned int iBits;   // 0x0
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
};



class NiColorA
{
public:
    NiColorA() {}
    NiColorA(float fR, float fG, float fB, float fA) : r(fR), g(fG), b(fB), a(fA) {}

    float r;   // 0x0
    float g;   // 0x4
    float b;   // 0x8
    float a;   // 0xc
};

// TESObjectREFR with the vtable slots this function calls (the shared header does not model them).
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void UnknownVirtual74();
    virtual void UnknownVirtual75();
    virtual void UnknownVirtual76();
    virtual void UnknownVirtual77();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual79();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual81();
    virtual void UnknownVirtual82();
    virtual void UnknownVirtual83();
    virtual void UnknownVirtual84();
    virtual void UnknownVirtual85();
    virtual void UnknownVirtual86();
    virtual void UnknownVirtual87();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual89();
    virtual void UnknownVirtual90();
    virtual void UnknownVirtual91();
    virtual void UnknownVirtual92();
    virtual void UnknownVirtual93();
    virtual void UnknownVirtual94();
    virtual void UnknownVirtual95();
    virtual void UnknownVirtual96();
    virtual void UnknownVirtual97();
    virtual void UnknownVirtual98();
    virtual void UnknownVirtual99();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual101();
    virtual void UnknownVirtual102();
    virtual void UnknownVirtual103();
    virtual void UnknownVirtual104();
    virtual void UnknownVirtual105();
    virtual void UnknownVirtual106();
    virtual void UnknownVirtual107();
    virtual void UnknownVirtual108();
    virtual void UnknownVirtual109();
    virtual void UnknownVirtual110();
    virtual void UnknownVirtual111();
    virtual void UnknownVirtual112();
    virtual void UnknownVirtual113();
    virtual void UnknownVirtual114();
    virtual void UnknownVirtual115();
    virtual void UnknownVirtual116();
    virtual void UnknownVirtual117();
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual119();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual121();
    virtual void UnknownVirtual122();
    virtual void UnknownVirtual123();
    virtual void UnknownVirtual124();
    virtual void UnknownVirtual125();
    virtual void UnknownVirtual126();
    virtual void UnknownVirtual127();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual129();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual131();
    virtual void UnknownVirtual132();
    virtual void UnknownVirtual133();
    virtual void UnknownVirtual134();
    virtual void UnknownVirtual135();
    virtual void Set3D(NiAVObject* apNew3D, bool abQueue3DTasks);   // slot 136 (+0x440)
    virtual void UnknownVirtual137();
    virtual void UnknownVirtual138();
    virtual NiAVObject* Get3D() const;                            // slot 140 (+0x460)
    virtual NiAVObject* Get3D(bool abFirstPerson) const;          // slot 139 (+0x458)

    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }
    bool HasGameFlag() const { return sInGameFormFlags & 1; }
    bool GetPermanentlyPersistent() const;
};

bool TESObjectREFR_GetRefPersists(const TESObjectREFR* apRef);   // TESObjectREFR::GetPersistFlagValue

struct HandleEntry
{
    unsigned int uiBits;          // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;   // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];   // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        unsigned int uiHandle = ahHandle.iBits;
        if (uiHandle)
        {
            unsigned int uiIndex = uiHandle & 0x1fffff;
            unsigned int uiAge = uiHandle & 0x3e00000;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3e00000) != uiAge
                || (aspObject->m_uiRefCount >> 11) != uiIndex)
            {
                ahHandle.iBits = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

class TaskQueueInterface
{
public:
    void QueueTintScenegraph(NiAVObject* apObject, const NiColorA& aColor);
};

int FormatTextBuffer(char* apBuffer, size_t aBufferSize, const char* apFormat, ...);

namespace Scaleform {
class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

private:
    int RefCount;
};

namespace GFx {
class FunctionHandler : public RefCountImplCore {};

class Value
{
public:
    enum ValueType {
        TypeUndefined = 0, TypeString = 6, TypeDisplayObject = 10, ManagedFlag = 0x40, TypeMask = 0x8f
    };
    class ObjectInterface
    {
    public:
        bool SetMember(void*, const char*, const Value&, bool);
        void ObjectRelease(Value*, void*);
    };

    Value(const char* apString) : pObjectInterface(0), Type(TypeString) { mValue.pString = apString; }
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

protected:
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

private:
    bool IsManagedValue() const { return (Type & ManagedFlag) != 0; }
    bool IsDisplayObject() const { return (Type & TypeMask) == TypeDisplayObject; }
    union ValueUnion { const char* pString; void* pData; };
    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;
};
}
}

class BSGFxFunctionHandler : public Scaleform::GFx::FunctionHandler {};


class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    Scaleform::GFx::Value MenuObj;   // 0x20
};

class GameMenuBase : public IMenu {};

class Console : public GameMenuBase
{
public:
    void SetCurrentPickREFR(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahREFR);
    void DisplayRef(NiPointer<TESObjectREFR>& asprefr);
};

extern BSPointerHandle<TESObjectREFR> Console_hPickRef;   // the current pick handle
extern TaskQueueInterface* TaskQueueInterface_pInstance;              // the task queue
extern unsigned int iConsoleSelectedRefColor_uValue_str;
extern unsigned char iConsoleSelectedRefColor_at_9;
extern unsigned short iConsoleSelectedRefColor_at_a;
extern unsigned char iConsoleSelectedRefColor_at_b;                     // the pick tint color, 0xAABBGGRR
extern float real_3b808081;                            // 1/255
extern const char str_empty[];                     // ""
extern const char str_T_2[];
extern const char str_D[];

void ConsolePrint(const char* apFormat, ...);

// Q14: DisplayRef (3 KB in the game) is defined ahead of SetCurrentPickREFR in Console.cpp. The compiler uses what it
// learned from that body: DisplayRef only reads asprefr, so sprefr is not reloaded after the call. This stand-in keeps
// those two facts (same unit, too large to inline, reads asprefr only); it is not the game's body.
void Console::DisplayRef(NiPointer<TESObjectREFR>& asprefr)
{
    TESObjectREFR* pRef = asprefr;
    if (!pRef)
        return;
    ConsolePrint("EditorID: %s", pRef->GetFormEditorID());
    ConsolePrint("FormID: %08x", pRef->GetFormID());
    ConsolePrint("Flags: %08x", pRef->iFormFlags);
    ConsolePrint("Deleted: %d", pRef->IsDeleted());
    ConsolePrint("Persistent: %d", TESObjectREFR_GetRefPersists(pRef));
    ConsolePrint("Permanently persistent: %d", pRef->GetPermanentlyPersistent());
    ConsolePrint("3D: %p", pRef->Get3D());
    ConsolePrint("First person 3D: %p", pRef->Get3D(true));
}

// src: PC_PDB_2019 0x14125d2b0
void Console::SetCurrentPickREFR(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahREFR)
{
    if (ahREFR == Console_hPickRef)
        return;

    NiPointer<TESObjectREFR> sppreviousRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Console_hPickRef, sppreviousRef);
    if (sppreviousRef && sppreviousRef->Get3D())
    {
        TaskQueueInterface* queue = TaskQueueInterface_pInstance;
        queue->QueueTintScenegraph(sppreviousRef->Get3D(), NiColorA(0.0f, 0.0f, 0.0f, 0.0f));
    }

    Console_hPickRef = ahREFR;
    NiPointer<TESObjectREFR> sprefr;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahREFR, sprefr);

    char crefName[260];
    TESObjectREFR* pSelected = sprefr;
    if (pSelected)
    {
        if (pSelected->Get3D() && iConsoleSelectedRefColor_uValue_str)
        {
            TaskQueueInterface* queue = TaskQueueInterface_pInstance;
            NiColorA color((iConsoleSelectedRefColor_uValue_str & 0xff) * real_3b808081, iConsoleSelectedRefColor_at_9 * real_3b808081,
                (iConsoleSelectedRefColor_at_a & 0xff) * real_3b808081, iConsoleSelectedRefColor_at_b * real_3b808081);
            queue->QueueTintScenegraph(sprefr->Get3D(), color);
        }

        char pepic[8];
        memset(pepic, 0, sizeof(pepic));
        FormatTextBuffer(crefName, sizeof(crefName), "'%s' (%08x)%s%s%s%s", pSelected->GetFormEditorID(), pSelected->GetFormID(),
            pepic, pSelected->IsDeleted() ? str_D : str_empty,
            TESObjectREFR_GetRefPersists(pSelected) ? (pSelected->GetPermanentlyPersistent() ? "[EP]" : "[PP]") : str_empty,
            pSelected->HasGameFlag() ? str_T_2 : str_empty);
    }
    else
    {
        crefName[0] = '\0';
    }

    MenuObj.SetMember("currentSelection", Scaleform::GFx::Value(crefName));
    DisplayRef(sprefr);
}

}   // namespace ns_Console_SetCurrentPickREFR

// @f4 0x14125dba0  game/interface/menus/Console.cpp:306
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_ReadConsoleFile {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual operator bool() const;

    uint64_t uiUnknown08;   // meaning unknown
};

class NiFile : public NiBinaryStream
{
public:
    enum OpenMode
    {
        READ_ONLY = 0
    };

    uint8_t pUnknown10[0x40];   // meaning unknown
};

class BSFile : public NiFile
{
public:
    BSFile(const char* apName, NiFile::OpenMode aeMode, uint64_t auiBufferSize, bool abArg);
    virtual ~BSFile();
    virtual bool Open(bool abArg1, bool abArg2);   // parameter meaning unknown
    virtual uint64_t GetLine(char* apBuffer, uint64_t auiMaxBytes, wchar_t acMark);

    uint8_t pUnknown50[0x160];   // meaning unknown
};

template <class T, int N, class Policy>
class BSStringT : public Policy
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}

    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

namespace ConsoleFile
{
    template <class T, class Allocator>
    class BSTArray : public Allocator, public BSTArrayBase
    {
    public:
        uint32_t Add()
        {
            uint32_t uiIndex = Grow();
            if (uiIndex != 0xFFFFFFFF)
                new (static_cast<T*>(this->Allocator::data) + uiIndex) T;
            return uiIndex;
        }

        T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

    private:
        uint32_t Grow()
        {
            BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
            return BSTArrayBase::AddUninitialized(kFunctor, this->capacity, sizeof(T));
        }
    };

}

using namespace ConsoleFile;

namespace
{
    // src: PDB 1.10.155
    class ConsoleMacro
    {
    public:
        ConsoleMacro() : iArgumentCount(0), iLineCount(0) {}
        ConsoleMacro(const char* apName, const char* apCommand, bool abDefault);
        ~ConsoleMacro();
        ConsoleMacro& operator=(const ConsoleMacro& arRHS);

        BSStringT<char, -1, DynamicMemoryManagementPol> Macro;
        BSStringT<char, -1, DynamicMemoryManagementPol> Text;
        int iArgumentCount;
        int iLineCount;
        bool bCommand;
        bool bDefault;
    };

    // src: PDB 1.10.155
    class ConsoleHotkey
    {
    public:
        ConsoleHotkey(const char* apKey, const char* apCommand, bool abDefault);
        ~ConsoleHotkey();
        ConsoleHotkey& operator=(const ConsoleHotkey& arRHS);

        BSStringT<char, -1, DynamicMemoryManagementPol> Hotkey;
        BSStringT<char, -1, DynamicMemoryManagementPol> Command;
        int eDevice;
        unsigned int uiKey;
        unsigned int uiFlags;
        bool bDefault;
    };

    struct lambda_d8c8190514f3781772220c634c45fc2f
    {
    };

    struct lambda_18d7ce68704a0c0c67912ab68e3b5c97
    {
    };

    uint32_t FindMacro(const char* apName);
    uint32_t FindHotkey(const char* apKey);
}

extern bool bUseConsoleHotkeys_uValue_str;
extern BSTArray<ConsoleMacro, BSTArrayHeapAllocator> ConsoleMacroArray;    // ConsoleMacroArray
extern BSTArray<ConsoleHotkey, BSTArrayHeapAllocator> ConsoleHotkeyArray_2;   // ConsoleHotkeyArray

namespace BSStringUtilities
{
    char* Rstrip(char* apString);
}

uint32_t BSTArray_ConsoleHotkey_BSTArrayHeapAllocator_Add(BSTArray<ConsoleHotkey, BSTArrayHeapAllocator>* apArray);   // BSTArray<ConsoleHotkey>::Add
uint32_t ArrayPartitionRecursive_lambda_6eb8d344(BSTArray<ConsoleMacro, BSTArrayHeapAllocator>& arArray, const lambda_d8c8190514f3781772220c634c45fc2f& arFunctor, uint32_t auiLow, uint32_t auiHigh);
void ArrayQuickSortRecursive_lambda_6eb8d344(BSTArray<ConsoleMacro, BSTArrayHeapAllocator>& arArray, const lambda_d8c8190514f3781772220c634c45fc2f& arFunctor, uint32_t auiLow, uint32_t auiHigh);
uint32_t ArrayPartitionRecursive_lambda_18d7ce68(BSTArray<ConsoleHotkey, BSTArrayHeapAllocator>& arArray, const lambda_18d7ce68704a0c0c67912ab68e3b5c97& arFunctor, uint32_t auiLow, uint32_t auiHigh);
void ArrayQuickSortRecursive_lambda_18d7ce68(BSTArray<ConsoleHotkey, BSTArrayHeapAllocator>& arArray, const lambda_18d7ce68704a0c0c67912ab68e3b5c97& arFunctor, uint32_t auiLow, uint32_t auiHigh);

namespace
{
// src: PC_PDB_2019 0x14125dba0
uint32_t ReadConsoleFile(const char* apFileName, bool abDefault)
{
    uint32_t uiCount = 0;
    BSFile consoleFile(apFileName, NiFile::READ_ONLY, 0x2800, false);
    if (bUseConsoleHotkeys_uValue_str && consoleFile && consoleFile.Open(false, false))
    {
        bool bMacros = true;
        char pline[0x400];
        while (consoleFile.GetLine(pline, 0x400, '\n'))
        {
            char* pEquals = strchr(pline, '=');
            if (pEquals)
            {
                char* pName = BSStringUtilities::Rstrip(pline);
                char* pCommand = BSStringUtilities::Rstrip(pEquals + 1);
                *pEquals = '\0';
                if (bMacros)
                {
                    uint32_t uiIndex = FindMacro(pName);
                    if (uiIndex == 0xFFFFFFFF)
                        uiIndex = ConsoleMacroArray.Add();
                    ConsoleMacroArray[uiIndex] = ConsoleMacro(pName, pCommand, abDefault);
                }
                else
                {
                    uint32_t uiIndex = FindHotkey(pName);
                    if (uiIndex == 0xFFFFFFFF)
                        uiIndex = BSTArray_ConsoleHotkey_BSTArrayHeapAllocator_Add(&ConsoleHotkeyArray_2);
                    ConsoleHotkeyArray_2[uiIndex] = ConsoleHotkey(pName, pCommand, abDefault);
                }
                ++uiCount;
            }
            else if (!_strnicmp(pline, "[Hotkeys]", 9))
            {
                bMacros = false;
            }
        }

        // ConsoleMacroArray.Sort: the partition and the first recursion level are inlined
        {
            lambda_d8c8190514f3781772220c634c45fc2f macroSort = {};
            if (ConsoleMacroArray.size > 1)
            {
                uint32_t uiHigh = ConsoleMacroArray.size - 1;
                if (0 < uiHigh)
                {
                    uint32_t uiPivot = ArrayPartitionRecursive_lambda_6eb8d344(ConsoleMacroArray, macroSort, 0, uiHigh);
                    if (uiPivot > 0)
                        ArrayQuickSortRecursive_lambda_6eb8d344(ConsoleMacroArray, macroSort, 0, uiPivot - 1);
                    if (uiPivot < ConsoleMacroArray.size - 1)
                        ArrayQuickSortRecursive_lambda_6eb8d344(ConsoleMacroArray, macroSort, uiPivot + 1, uiHigh);
                }
            }
        }

        // ConsoleHotkeyArray.Sort: the partition and the first recursion level are inlined
        {
            lambda_18d7ce68704a0c0c67912ab68e3b5c97 hotkeySort = {};
            if (ConsoleHotkeyArray_2.size > 1)
            {
                uint32_t uiHigh = ConsoleHotkeyArray_2.size - 1;
                if (0 < uiHigh)
                {
                    uint32_t uiPivot = ArrayPartitionRecursive_lambda_18d7ce68(ConsoleHotkeyArray_2, hotkeySort, 0, uiHigh);
                    if (uiPivot > 0)
                        ArrayQuickSortRecursive_lambda_18d7ce68(ConsoleHotkeyArray_2, hotkeySort, 0, uiPivot - 1);
                    if (uiPivot < ConsoleHotkeyArray_2.size - 1)
                        ArrayQuickSortRecursive_lambda_18d7ce68(ConsoleHotkeyArray_2, hotkeySort, uiPivot + 1, uiHigh);
                }
            }
        }
    }
    return uiCount;
}
}
}   // namespace ns_ReadConsoleFile
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14125eb80  game/interface/menus/Console.cpp:526
namespace ns_ProcessCommand {
namespace BSStringUtilities
{
    bool IsWhitespace(char acChar);
}

class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...);
};

class UI
{
public:
    static UI* GetSingleton();
    bool GetMenuOpen(const BSFixedString& arMenu);
};

namespace InterfaceStrings
{
    const BSFixedString& QConsole();
}

class VMBridge
{
public:
    virtual ~VMBridge();
    virtual void SetPrompt();
    virtual bool GetOn();
    virtual void Kill();
    virtual bool ProcessCommand(const char* apCommand);
};

namespace
{
    class ConsoleMacro
    {
    public:
        ConsoleMacro(const char* apName, const char* apReplacement, bool bDefault);
        ~ConsoleMacro();
        ConsoleMacro& operator=(const ConsoleMacro& arOther);

        // Q14: explicit default-init local preserves the pre-coalescing copy lifetime in the search and print loops
        const char* QName() const { const char* pRet = ""; if (name) pRet = name; return pRet; }
        const char* QReplacement() const { const char* pRet = ""; if (replacement) pRet = replacement; return pRet; }
        bool QDefault() const { return bDefault; }

        const char* name;
        uint64_t unk08;
        const char* replacement;
        uint64_t unk18;
        uint64_t unk20;
        bool unk28;
        bool bDefault;
    };

    class ConsoleHotkey
    {
    public:
        ConsoleHotkey(const char* apName, const char* apCommand, bool bDefault);
        ~ConsoleHotkey();
        ConsoleHotkey& operator=(const ConsoleHotkey& arOther);

        const char* QName() const { const char* pRet = ""; if (name) pRet = name; return pRet; }
        const char* QCommand() const { const char* pRet = ""; if (command) pRet = command; return pRet; }
        bool QDefault() const { return bDefault; }

        const char* name;
        uint64_t unk08;
        const char* command;
        uint64_t unk18;
        int32_t unk20;
        int32_t buttonID;
        int32_t unk28;
        bool bDefault;
    };

    void ReadConsoleFiles(const char* apFileName);
    void WriteConsoleFile(const char* apFileName);
    unsigned int ProcessMacros(const char* apInput, char* apOutput, unsigned int auiOutputSize);
}

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int Add();
    void Remove(unsigned int auiIndex, unsigned int auiCount);
    T& operator[](unsigned int auiIndex) { return reinterpret_cast<T*>(this->data)[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return reinterpret_cast<const T*>(this->data)[auiIndex]; }
};

// Q14: generic linear search over BSTArray matching the unit's kept Find instances
template<class T, class Functor, class Allocator, class Value>
unsigned int Find(const BSTArray<T, Allocator>& arArray, const Value& aValue, unsigned int auiStart, const Functor& arFunctor)
{
    unsigned int uiSize = arArray.size;
    unsigned int uiIndex = 0xFFFFFFFF;
    for (unsigned int i = auiStart; i < uiSize && uiIndex == 0xFFFFFFFF; ++i)
    {
        if (arFunctor(arArray[i], aValue))
            uiIndex = i;
    }
    return uiIndex;
}

// Q14: stand-in functors for the unit's out-of-line sort lambdas
class lambda_6eb8d34415857f5079bd5827ee92403f
{
public:
    int operator()(const ConsoleMacro& arLeft, const ConsoleMacro& arRight) const;
};

class lambda_56de112c0f2b8899963f6631f29c7f23
{
public:
    int operator()(const ConsoleHotkey& arLeft, const ConsoleHotkey& arRight) const;
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
// Q14: inline singleton accessor matching BSTSingletonSDM<UI>
inline UI* UI::GetSingleton() { return BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer; }
extern VMBridge* Console_pVMBridge;
extern const char* sConsoleINIFile_uValue_str;
extern const char* pIgnoreCommandArray[3];
extern BSTArray<ConsoleMacro, BSTArrayHeapAllocator> ConsoleMacroArray;
extern BSTArray<ConsoleHotkey, BSTArrayHeapAllocator> ConsoleHotkeyArray_2;

extern unsigned int ArrayPartitionRecursive_lambda_d8c81905(BSTArray<ConsoleMacro, BSTArrayHeapAllocator>&, const void*, unsigned int, unsigned int);
extern void ArrayQuickSortRecursive_lambda_d8c81905(BSTArray<ConsoleMacro, BSTArrayHeapAllocator>&, const void*, unsigned int, unsigned int);
extern unsigned int ArrayPartitionRecursive_lambda_56de112c(BSTArray<ConsoleHotkey, BSTArrayHeapAllocator>&, const void*, unsigned int, unsigned int);
extern void ArrayQuickSortRecursive_lambda_56de112c(BSTArray<ConsoleHotkey, BSTArrayHeapAllocator>&, const void*, unsigned int, unsigned int);

// Q14: forwarders binding the out-of-line sort template instances to their addresses
inline unsigned int ArrayPartitionRecursive(BSTArray<ConsoleMacro, BSTArrayHeapAllocator>& arArray, const lambda_6eb8d34415857f5079bd5827ee92403f& arFunctor, unsigned int auiStart, unsigned int auiEnd)
{
    return ArrayPartitionRecursive_lambda_d8c81905(arArray, &arFunctor, auiStart, auiEnd);
}

inline void ArrayQuickSortRecursive(BSTArray<ConsoleMacro, BSTArrayHeapAllocator>& arArray, const lambda_6eb8d34415857f5079bd5827ee92403f& arFunctor, unsigned int auiStart, unsigned int auiEnd)
{
    ArrayQuickSortRecursive_lambda_d8c81905(arArray, &arFunctor, auiStart, auiEnd);
}

inline unsigned int ArrayPartitionRecursive(BSTArray<ConsoleHotkey, BSTArrayHeapAllocator>& arArray, const lambda_56de112c0f2b8899963f6631f29c7f23& arFunctor, unsigned int auiStart, unsigned int auiEnd)
{
    return ArrayPartitionRecursive_lambda_56de112c(arArray, &arFunctor, auiStart, auiEnd);
}

inline void ArrayQuickSortRecursive(BSTArray<ConsoleHotkey, BSTArrayHeapAllocator>& arArray, const lambda_56de112c0f2b8899963f6631f29c7f23& arFunctor, unsigned int auiStart, unsigned int auiEnd)
{
    ArrayQuickSortRecursive_lambda_56de112c(arArray, &arFunctor, auiStart, auiEnd);
}

// @f4-second-body 0x141260b10
template<class T, class Functor>
void QuickSort(BSTArray<T, BSTArrayHeapAllocator>& arArray, const Functor& arFunctor)
{
    if (arArray.size > 1)
    {
        uint32_t uiLast = arArray.size - 1;
        if (uiLast != 0)
        {
            uint32_t uiPivot = ArrayPartitionRecursive(arArray, arFunctor, 0, uiLast);
            if (uiPivot != 0)
                ArrayQuickSortRecursive(arArray, arFunctor, 0, uiPivot - 1);
            if (uiPivot < arArray.size - 1)
                ArrayQuickSortRecursive(arArray, arFunctor, uiPivot + 1, uiLast);
        }
    }
}

namespace
{
    // Q14: stand-in functors for the unit's name-comparison lambdas
    struct MacroNameMatches
    {
        bool operator()(const ConsoleMacro& arMacro, const char* const& apMacroName) const
        {
            return _stricmp(arMacro.QName(), apMacroName) == 0;
        }
    };

    struct HotkeyNameMatches
    {
        bool operator()(const ConsoleHotkey& arHotkey, const char* const& apHotkeyName) const
        {
            return _stricmp(arHotkey.QName(), apHotkeyName) == 0;
        }
    };

    // Q14: FindMacro and FindHotkey inline wrappers matching the unit's kept copies
    inline unsigned int FindMacro(const char* apName)
    {
        return Find(ConsoleMacroArray, apName, 0, MacroNameMatches());
    }

    inline unsigned int FindHotkey(const char* apName)
    {
        return Find(ConsoleHotkeyArray_2, apName, 0, HotkeyNameMatches());
    }

    // @f4-second-body 0x14125d710
    inline bool GetNextWord(const char*& apInput, char* apBuffer, const char* apDelimiters, const char* apEnd, bool bSkipWhitespace)
    {
        while (bSkipWhitespace && BSStringUtilities::IsWhitespace(*apInput))
            ++apInput;

        const char* pEnd = strpbrk(apInput, apDelimiters);
        if (apEnd && (apEnd < pEnd || !pEnd))
            pEnd = apEnd;

        int iLength = pEnd ? static_cast<int>(pEnd - apInput) : static_cast<int>(strlen(apInput));
        if (iLength > 0x3ff)
            iLength = 0x3ff;
        else if (iLength < 0)
            iLength = 0;

        strncpy_s(apBuffer, static_cast<size_t>(iLength) + 1, apInput, iLength);
        apBuffer[iLength] = '\0';

        apInput = pEnd ? pEnd + 1 : apInput + iLength;

        // Q14: conditional form keeps the game's register assignment in ProcessCommand
        return pEnd != 0 ? true : iLength > 0;
    }

    // src: PC_PDB_2019 0x14125eb80
    bool ProcessCommand(const char* apInput, char* apOutput, unsigned int auiOutputSize)
    {
        *apOutput = '\0';

        bool bNotPrefix = true;
        for (unsigned int uiPrefix = 0; uiPrefix < 3 && bNotPrefix; ++uiPrefix)
            bNotPrefix = _strnicmp(apInput, pIgnoreCommandArray[uiPrefix], strlen(pIgnoreCommandArray[uiPrefix])) != 0;

        if (bNotPrefix)
        {
            if (_strnicmp(apInput, "reload console", 14) == 0)
            {
                ReadConsoleFiles(apInput + 14);
            }
            else if (_strnicmp(apInput, "macro", 5) == 0)
            {
                char pmacro[1024];

                apInput += 5;
                while (BSStringUtilities::IsWhitespace(*apInput))
                    ++apInput;

                if (GetNextWord(apInput, pmacro, " ", 0, true))
                {
                    unsigned int iIndex = FindMacro(pmacro);

                    if (apInput && *apInput != '\0')
                    {
                        const char* apOld = "";
                        if (iIndex != -1 && ConsoleMacroArray[iIndex].replacement)
                            apOld = ConsoleMacroArray[iIndex].replacement;

                        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(iIndex == -1 ? "Macro '%s' for '%s' added" : "Macro '%s' for '%s' added to replace '%s'", pmacro, apInput, apOld);

                        if (iIndex == -1)
                            iIndex = ConsoleMacroArray.Add();

                        ConsoleMacro* pMacro = reinterpret_cast<ConsoleMacro*>(ConsoleMacroArray.data);
                        pMacro[iIndex] = ConsoleMacro(pmacro, apInput, false);
                    }
                    else if (iIndex != -1)
                    {
                        ConsoleMacroArray.Remove(iIndex, 1);
                        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Macro '%s' removed", pmacro);
                    }

                    QuickSort(ConsoleMacroArray, lambda_6eb8d34415857f5079bd5827ee92403f());
                    WriteConsoleFile(sConsoleINIFile_uValue_str);
                }
                else
                {
                    for (unsigned int i = 0; i < ConsoleMacroArray.size; ++i)
                    {
                        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("%s%s = %s%s",
                            ConsoleMacroArray[i].QDefault() ? "* " : "",
                            ConsoleMacroArray[i].QName(),
                            ConsoleMacroArray[i].QReplacement(),
                            ConsoleMacroArray[i].QDefault() ? " *" : "");
                    }
                }
            }
            else if (_strnicmp(apInput, "hotkey", 6) == 0)
            {
                char photkey[1024];

                apInput += 6;
                while (BSStringUtilities::IsWhitespace(*apInput))
                    ++apInput;

                if (GetNextWord(apInput, photkey, " ", 0, true))
                {
                    unsigned int iIndex = FindHotkey(photkey);

                    if (apInput && *apInput != '\0')
                    {
                        ConsoleHotkey hotKey(photkey, apInput, false);
                        if (hotKey.buttonID != -1)
                        {
                            const char* apOld = "";
                            if (iIndex != -1 && ConsoleHotkeyArray_2[iIndex].command)
                                apOld = ConsoleHotkeyArray_2[iIndex].command;

                            BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(iIndex == -1 ? "Hotkey '%s' for '%s' added" : "Hotkey '%s' for '%s' added to replace '%s'", photkey, apInput, apOld);

                            if (iIndex == -1)
                                iIndex = ConsoleHotkeyArray_2.Add();

                            ConsoleHotkeyArray_2[iIndex] = hotKey;
                        }
                        else
                        {
                            BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("'%s' is not a valid hotkey", photkey);
                        }
                    }
                    else if (iIndex != -1)
                    {
                        ConsoleHotkeyArray_2.Remove(iIndex, 1);
                        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Hotkey '%s' removed", photkey);
                    }

                    QuickSort(ConsoleHotkeyArray_2, lambda_56de112c0f2b8899963f6631f29c7f23());
                    WriteConsoleFile(sConsoleINIFile_uValue_str);
                }
                else
                {
                    for (unsigned int i = 0; i < ConsoleHotkeyArray_2.size; ++i)
                    {
                        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("%s%s = %s%s",
                            ConsoleHotkeyArray_2[i].QDefault() ? "* " : "",
                            ConsoleHotkeyArray_2[i].QName(),
                            ConsoleHotkeyArray_2[i].QCommand(),
                            ConsoleHotkeyArray_2[i].QDefault() ? " *" : "");
                    }
                }
            }
            else if (Console_pVMBridge == 0 || !Console_pVMBridge->GetOn())
            {
                char input[1024];
                memset(input, 0, sizeof(input));

                unsigned int uiCount = 0;
                bool bContinue = true;
                while (bContinue)
                {
                    if (ProcessMacros(input[0] ? input : apInput, apOutput, auiOutputSize) != 0 && uiCount++ < 10)
                    {
                        strcpy_s(input, apOutput);
                        *apOutput = '\0';
                    }
                    else
                    {
                        bContinue = false;
                    }
                }

                if (strcmp("sof", apOutput) != 0 && strcmp("tgp", apOutput) != 0)
                {
                    if (input[0] != '\0' || !UI::GetSingleton()->GetMenuOpen(InterfaceStrings::QConsole()))
                        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Command: %s", apOutput);
                }
            }
        }
        else
        {
            strcpy_s(apOutput, auiOutputSize, apInput);
        }

        VMBridge* pExec = Console_pVMBridge;
        if (pExec && pExec->GetOn())
        {
            strcpy_s(apOutput, auiOutputSize, apInput);
            return pExec->ProcessCommand(apOutput);
        }

        char* pFound = strpbrk(apOutput, ";#");
        while (pFound)
        {
            *pFound = (*pFound == ';') ? '\n' : ' ';
            pFound = strpbrk(pFound + 1, ";#");
        }

        return apOutput[0] != '\0';
    }
}
}   // namespace ns_ProcessCommand

// @f4 0x141260c10  bscore/bstarrayalg.h:428
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace ns_RemoveAllEqual_TESObjectREFR {
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PDB 1.10.155 0x141260c10 (the instantiation, its parameters and the local)
// src: PDB 1.10.155 (class, struct, member, method, parameter and layout of the stand-in types; untouched ranges are gaps named by their offset)



// src: PDB 1.10.155 (member, the constructors, the destructor, the conversion and the dereference)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (class template, GetSmartPointer with its parameters)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// src: PDB 1.10.155 (class template BSPointerHandleSmartPointer: base, the constructor from a handle)
template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& aHandle)
    {
        Interface::GetSmartPointer(aHandle, *this);
    }
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The closure type is named as the shared map names the game's lambda type for this instance, so the call binds by its map name (the PDB's lambda is local to Console::PickNextRef).
class lambda_8a87c8c06f9df626e98bd32010bc40cb
{
public:
    bool operator()(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahRef, unsigned int) const
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(ahRef);
        TESObjectREFR* pRefr = 0; // Q14: the referenced object when it is an actor reference, kept for the bytes (the PDB lists no such local); without pRefr and bRemove, returning the direct logical test, 313 B against 323 B
        if (spref)
            pRefr = spref->cFormType == 0x41 ? spref.m_pObject : 0;
        bool bRemove; // Q14: whether this element is removed, kept for the bytes (the PDB lists no such local); without it, returning the pointer test directly, 317 B against 323 B
        if (pRefr)
            bRemove = false;
        else
            bRemove = true;
        return bRemove;
    }
};

// src: PDB 1.10.155 (class template BSTArrayConstIterator: the constructors, the destructor, the comparison, the dereference and the increment)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& aIt) : pCurrent(aIt.pCurrent) {}
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& aCIt) const { return pCurrent != aCIt.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    const T* pCurrent;
};

// src: PDB 1.10.155 (class template BSTArrayIterator: base, the constructors, the destructor, the assignments, the dereference and the increment and decrement)
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
    BSTArrayIterator(const BSTArrayConstIterator<T>& aIt) : BSTArrayConstIterator<T>(aIt) {}
    BSTArrayIterator(const BSTArrayIterator& aIt) : BSTArrayConstIterator<T>(aIt) {}
    ~BSTArrayIterator() {}

    BSTArrayIterator& operator=(const BSTArrayIterator& aIt)
    {
        this->pCurrent = aIt.pCurrent;
        return *this;
    }

    T& operator*() const { return const_cast<T&>(*this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }
    BSTArrayIterator& operator--()
    {
        --this->pCurrent;
        return *this;
    }
};

// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base: QEmpty, begin, end, GetIndex and RemoveAt with their parameters)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer())); }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size);
    }

    unsigned int GetIndex(BSTArrayIterator<T> aIt) { return static_cast<unsigned int>(&*aIt - static_cast<T*>(this->QBuffer())); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> aIt)
    {
        unsigned int uiIndex = GetIndex(aIt);
        if (size == 1)
        {
            if (this->QBuffer()) size = 0;
        }
        else
        {
            BSTArrayBase::MoveItems(this->QBuffer(), uiIndex, uiIndex + 1, size - uiIndex - 1, sizeof(T));
            --size;
        }
        if (size == 0) return begin();
        return BSTArrayIterator<T>(static_cast<T*>(this->QBuffer()) + uiIndex);
    }
};

// src: PDB 1.10.155 0x141260c10 (RemoveAllEqual over BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, the lambda above, BSTArrayHeapAllocator and int)
unsigned int RemoveAllEqual_TESObjectREFR(BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator>& arArray,
                           const int& arValue, const lambda_8a87c8c06f9df626e98bd32010bc40cb& arFunctor)
{
    unsigned int uiSize = arArray.size; // the element count before the removals: the result is this minus what remains
    BSTArrayIterator<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > it = arArray.begin();
    while (it != arArray.end())
    {
        if (arFunctor(*it, arValue))
            it = arArray.RemoveAt(it);
        else
            ++it;
    }
    return uiSize - arArray.size;
}
}   // namespace ns_RemoveAllEqual_TESObjectREFR
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")

// @f4 0x141260f60  bscore/BSStringUtilities.h:77
namespace ns_BSStringUtilities_SplitString_BSScrapArrayAllocator {
class NiAVObject;

struct SplitString
{
    char* data;
    uint16_t first;
    uint16_t second;
};

struct StringArray : BSScrapArrayAllocator, BSTArrayBase
{
};

struct ArrayFunctor
{
    void* vtable;
    void* allocator;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern unsigned char BSTArrayBase_IAllocatorFunctor_vftable;

void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void BSScrapArrayAllocator_Deallocate(NiAVObject*);
char* BSstristr_TESDataHandler(char*, const char*);
void BSStringT_char_1_DynamicMemoryManagementPol_Set(void*, void*, int);
int BSTArrayBase_AddUninitialized(void*, void*, int, int);

extern "C" __declspec(dllimport) int __cdecl strcpy_s(char*, size_t, const char*);

void BSStringUtilities_SplitString_BSScrapArrayAllocator(char* apString, const char* apSubString, StringArray& arSplitStrings, bool abAllowEmptyFields)
{
    uint32_t size = static_cast<uint32_t>(strlen(apString)) + 1;
    MemoryManager::AutoScrapBuffer buff(size, 8);
    char* buffer = static_cast<char*>(buff.pPtr);
    strcpy_s(buffer, size, apString);

    SplitString* elem = static_cast<SplitString*>(arSplitStrings.data);
    if (elem != 0)
    {
        uint32_t count = arSplitStrings.size;
        if (count != 0)
        {
            uint64_t remaining = count;
            char* zero = 0;
            do
            {
                char* p = elem->data;
                if (p != 0)
                {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, p, 0);
                    elem->data = zero;
                }
                ++elem;
                --remaining;
            } while (remaining != 0);
        }
        BSScrapArrayAllocator_Deallocate(reinterpret_cast<NiAVObject*>(&arSplitStrings));
        arSplitStrings.size = 0;
    }

    uint64_t subLen = strlen(apSubString);

    char* match = BSstristr_TESDataHandler(buffer, apSubString);
    if (match != 0)
    {
        uint32_t offset = static_cast<uint32_t>(subLen);
        do
        {
            *match = 0;
            if (abAllowEmptyFields || *buffer != 0)
            {
                int zero = 0;
                SplitString value;
                value.data = reinterpret_cast<char*>(static_cast<intptr_t>(zero));
                value.first = static_cast<uint16_t>(zero);
                value.second = static_cast<uint16_t>(zero);
                BSStringT_char_1_DynamicMemoryManagementPol_Set(&value, buffer, 0);

                ArrayFunctor functor;
                functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
                functor.allocator = &arSplitStrings;
                uint32_t index = static_cast<uint32_t>(BSTArrayBase_AddUninitialized(&arSplitStrings.size, &functor,
                    static_cast<int>(arSplitStrings.capacity), zero + 0x10));
                functor.vtable = &BSTArrayBase_IAllocatorFunctor_vftable;

                SplitString* result = static_cast<SplitString*>(arSplitStrings.data) + index;
                if (result != 0)
                {
                    result->first = value.first;
                    uint16_t second = value.second;
                    value.first = 0;
                    value.second = 0;
                    result->second = second;
                    char* data = value.data;
                    value.data = 0;
                    result->data = data;
                }
                else
                {
                    char* data = value.data;
                    if (data != 0)
                    {
                        if (MemoryManager_Instance_uiinitFence != 2)
                            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, data, 0);
                        value.data = 0;
                    }
                }
            }

            buffer = match + offset;
            match = BSstristr_TESDataHandler(buffer, apSubString);
        } while (match != 0);
    }

    if (abAllowEmptyFields || *buffer != 0)
    {
        SplitString value;
        value.data = 0;
        value.first = 0;
        value.second = 0;
        BSStringT_char_1_DynamicMemoryManagementPol_Set(&value, buffer, 0);

        ArrayFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &arSplitStrings;
        uint32_t index = static_cast<uint32_t>(BSTArrayBase_AddUninitialized(&arSplitStrings.size, &functor,
            static_cast<int>(arSplitStrings.capacity), 0x10));

        SplitString* result = static_cast<SplitString*>(arSplitStrings.data) + index;
        if (result != 0)
        {
            result->first = value.first;
            uint16_t second = value.second;
            value.first = 0;
            value.second = 0;
            result->second = second;
            char* data = value.data;
            value.data = 0;
            result->data = data;
        }
        else
        {
            char* data = value.data;
            if (data != 0)
            {
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, data, 0);
                value.data = 0;
            }
        }
    }
}
}   // namespace ns_BSStringUtilities_SplitString_BSScrapArrayAllocator

// @f4 0x1412613d0  game/interface/menus/Console.cpp:177
namespace ns_ConsoleHotkey_ctor {
// src: PC_PDB_2019 (BSStringT<char, -1, DynamicMemoryManagementPol>: the string and its lengths)
template <class T, int N, class MemoryPolicy>
class BSStringT : public MemoryPolicy
{
public:
    BSStringT() : pString(0), sLength(0), sMaxLength(0) {}
    BSStringT(const T* apString) : pString(0), sLength(0), sMaxLength(0) { Set(apString, 0); }

    bool Set(const T* apString, unsigned __int64 auiLength);

    T* pString;            // 0x00
    uint16_t sLength;      // 0x08
    uint16_t sMaxLength;   // 0x0a
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// src: PC_PDB_2019 (BSFixedStringCS: the case-sensitive interned string)
class BSFixedStringCS
{
public:
    BSFixedStringCS(const char* apString);
    ~BSFixedStringCS();

    void* pData;
};

// src: PC_PDB_2019 (INPUT_DEVICE)
enum INPUT_DEVICE
{
    INPUT_DEVICE_KEYBOARD = 0,
    INPUT_DEVICE_MOUSE = 1,
    INPUT_DEVICE_GAMEPAD = 2
};

// src: PC_PDB_2019 (BSInputDeviceManager)
class BSInputDeviceManager
{
public:
    unsigned int GetButtonIDFromName(INPUT_DEVICE aeDevice, const BSFixedStringCS& arName) const;
};

extern BSInputDeviceManager* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;   // the input device manager
extern const char* pModifierNameArray[3];          // the modifier prefixes, one bit each

namespace
{
    // src: PC_PDB_2019 (ConsoleHotkey: a key with modifiers bound to a console command)
    class ConsoleHotkey
    {
    public:
        ConsoleHotkey(const char* apHotkey, const char* apCommand, bool abDefault);

        BSString strHotkey;              // 0x00
        BSString strCommand;          // 0x10
        int iDevice;                  // 0x20
        unsigned int uiButton;        // 0x24
        unsigned int uiModifiers;     // 0x28
        bool bDefault;                 // 0x2c
    };

    // Keeps the key text and the command, takes the modifier prefixes off the key and finds the button on the first
    // device that knows its name.
    // src: PC_PDB_2019 0x1412613d0
    ConsoleHotkey::ConsoleHotkey(const char* apHotkey, const char* apCommand, bool abDefault) :
        strHotkey(apHotkey),
        strCommand(apCommand)
    {
        bDefault = abDefault;
        uiButton = static_cast<unsigned int>(-1);
        uiModifiers = 0;
        for (unsigned int i = 0; i < 3; ++i)
        {
            if (_strnicmp(apHotkey, pModifierNameArray[i], strlen(pModifierNameArray[i])) == 0)
            {
                uiModifiers |= 1 << i;
                apHotkey += strlen(pModifierNameArray[i]);
            }
        }
        for (unsigned int i = 0; i < 3 && uiButton == static_cast<unsigned int>(-1); ++i)
        {
            const BSInputDeviceManager* pManager = BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
            uiButton = pManager->GetButtonIDFromName(static_cast<INPUT_DEVICE>(i), BSFixedStringCS(apHotkey));
            iDevice = uiButton != static_cast<unsigned int>(-1) ? static_cast<int>(i) : -1;
        }
    }
}
}   // namespace ns_ConsoleHotkey_ctor

// @f4 0x141261e70  bscore/BSTArray.inl:616
namespace ns_BSTArray_ConsoleCommand_BSTArrayHeapAllocator_Add {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class Unknown_Value;

// The value a new console script starts with.
extern Unknown_Value* Console_pScopeQuest;

// The base of every form.  src: PC_PDB_2019 TESForm
class TESFileArray;

// A compiled script.  src: PC_PDB_2019 Script
class SCRIPT_REFERENCED_OBJECT;
class ScriptVariable;
class Script : public TESForm {
public:
    Script();

    void* unk20;
    void* unk28;
    void* unk30;
    void* m_text;
    void* m_data;
    void* unk48;
    void* unk50;
    Unknown_Value* pParentQuest;
    SCRIPT_REFERENCED_OBJECT* listRefObjects_m_item;
    void* listRefObjects_m_pkNext;
    ScriptVariable* listVariables_m_item;
    void* listVariables_m_pkNext;
};

// A command typed into the console and the command run for each selected reference.  src: PC_PDB_2019 ConsoleCommand
class ConsoleCommand {
public:
    Script Command;
    Script ForEachCommand;
};

static_assert(sizeof(Script) == 128, "Script");
static_assert(sizeof(ConsoleCommand) == 256, "ConsoleCommand");

// A BSTArray<ConsoleCommand> on the heap allocator.  src: PC_PDB_2019 (BSTArray<ConsoleCommand,BSTArrayHeapAllocator>)
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Appends a new command and returns its index, or -1 when the array could not grow.
    // src: PC_PDB_2019 0x141261e70 (BSTArray<ConsoleCommand,BSTArrayHeapAllocator>::Add)
    uint32_t BSTArray_ConsoleCommand_BSTArrayHeapAllocator_Add();
};

uint32_t Unknown_Array::BSTArray_ConsoleCommand_BSTArrayHeapAllocator_Add()
{
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(ConsoleCommand));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xffffffff) {
        ConsoleCommand* pCommand = static_cast<ConsoleCommand*>(data) + index;
        if (pCommand) {
            new (pCommand) ConsoleCommand;
            pCommand->Command.SetTemporary();
            pCommand->ForEachCommand.SetTemporary();
            pCommand->Command.pParentQuest = Console_pScopeQuest;
            pCommand->ForEachCommand.pParentQuest = Console_pScopeQuest;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_ConsoleCommand_BSTArrayHeapAllocator_Add

// @f4 0x1412620c0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_ConsoleCommand_BSTArrayHeapAllocator_Clear {
struct Half_Script_dtor
{
    ~Half_Script_dtor();
    char data[0x80];
};

// An array element made of two halves, each with its own destructor.
struct Element
{
    Half_Script_dtor first;   // 0x00
    Half_Script_dtor second;  // 0x80
};

struct ElementArray : public BSTArrayHeapAllocator
{
    void BSTArray_ConsoleCommand_BSTArrayHeapAllocator_Clear(bool freeMemory);

    BSTArrayBase base;          // 0x10
};

// Destroys every element and empties the array, also freeing the block when freeMemory is set.
void ElementArray::BSTArray_ConsoleCommand_BSTArrayHeapAllocator_Clear(bool abFreeMemory)
{
    Element* items = (Element*)data;
    if (items)
    {
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count; ++i)
            items[i].~Element();
        if (abFreeMemory)
            Deallocate();
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_ConsoleCommand_BSTArrayHeapAllocator_Clear

// @f4 0x141262220  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConsoleCommand_BSTArrayHeapAllocator_ConstructDefaultItems {
class TESForm {
public:
    void SetTemporary();
};

class Script;
extern void Script_ctor(Script*);
class TESQuest;
extern TESQuest* Console_pScopeQuest;
class Script : public TESForm {
    unsigned char scriptState[0x58];
public:
    TESQuest* parentQuest;
    unsigned char runtimeState[0x20];
    Script() { Script_ctor(this); }
};

struct ConsoleCommand {
    Script command;
    Script result;
    ConsoleCommand() {
        command.SetTemporary();
        result.SetTemporary();
        command.parentQuest = Console_pScopeQuest;
        result.parentQuest = Console_pScopeQuest;
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x141262220
void BSTArray<ConsoleCommand, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount) {
    ConsoleCommand* next = static_cast<ConsoleCommand*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) ConsoleCommand;
}
}   // namespace ns_BSTArray_ConsoleCommand_BSTArrayHeapAllocator_ConstructDefaultItems

// @f4 0x141262380  bsmenu/tmenufactory.h:49
namespace ns_TMenuFactory_Console_g_pConsoleNameA_CreateMenu {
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
class Console : public IMenu {
public:
    // Console::Console(UIMessage&)  // src: modding community (Buffout 4 PDB)
    Console* Console_ctor(UIMessage& message);
};

// src: modding community (Buffout 4 PDB)
extern char* g_pConsoleName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a Console.  src: modding community (Buffout 4 PDB)
template <>
IMenu* TMenuFactory<Console, &g_pConsoleName>::CreateMenu(UIMessage& arMessage)
{
    MemoryContextScope context(66);
    void* memory = Scaleform_Memory_pGlobalHeap->Alloc(0xF0);  // sizeof(Console)
    if (memory) {
        return static_cast<Console*>(memory)->Console_ctor(arMessage);
    }
    return 0;
}
}   // namespace ns_TMenuFactory_Console_g_pConsoleNameA_CreateMenu
