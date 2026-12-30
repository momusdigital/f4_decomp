// Functions of game/interface/menus/FaderMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <cmath>
#include <memory>
#include <new>
#include "Setting.h"
#include "shared/IMenu.h"
#include "shared/NiColorA.h"
#include "shared/SWFToCodeFunctionHandler.h"
#include "shared/BSInputEventUser.h"
#include "shared/BSGFxShaderFXTarget.h"
#include "shared/BSTValueRequestEvent.h"
#include "BSTEventSink.h"
#include "shared/BSTValueEvent.h"
#include "BSTEventSource.h"
#include "types/UIMessage.h"
#include "types/FaderMenuDisplayState.h"

// @f4 0x14126d330  game/interface/menus/FaderMenu.cpp:66
namespace ns_FaderMenu_ctor {

inline float NiAbs(float fValue)
{
    return fValue < 0.0f ? -fValue : fValue;
}

namespace Scaleform
{
    template <class T>
    class Ptr
    {
    public:
        T* pObject;
    };

    namespace GFx
    {
        class Value
        {
        public:
            void* pObjectInterface;
            unsigned int Type;
            void* mValue;
            void* DataAux;
        };

        class Movie
        {
        public:
            enum ScaleModeType
            {
                SM_NoScale,
                SM_ShowAll,
                SM_ExactFit,
                SM_NoBorder
            };
        };
    }
}

enum HUDColorTypes
{
    HUDCT_NONE,
    HUDCT_1,
    HUDCT_2,
    HUDCT_3
};

class BSGFxShaderFXTarget
{
public:
    void CreateAndSetFiltersToHUD(HUDColorTypes aeColor, float afStrength);
};

class BSGFxObject
{
public:
    template <class T, class V>
    static void make_unique_ptr(std::unique_ptr<T>& arObject, V& arParent);
    template <class T, class V, class P>
    static void make_unique_ptr(std::unique_ptr<T>& arObject, V& arParent, P& arPath);
};



class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    virtual ~IMenu();

    Scaleform::GFx::Value uiMovieClip;          // 20
    Scaleform::Ptr<Scaleform::GFx::Movie> uiMovie;  // 40
    BSFixedString CustomRendererName;          // 48
    BSFixedString MenuName;                    // 50
    unsigned int uiMenuFlags;                  // 58
    char pad5c[0x14];
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void push_back(const T& arValue)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kFunctor(this);
        unsigned int uiIndex = AddUninitialized(kFunctor, capacity, sizeof(T));
        T* pSlot = (T*)data + uiIndex;
        if (pSlot)
        {
            *pSlot = arValue;
        }
    }
};

class GameMenuBase : public IMenu
{
public:
    virtual ~GameMenuBase();

protected:
    GameMenuBase();

public:
    BSTArray<BSGFxShaderFXTarget*> ShaderFXObjects;  // 70
    std::unique_ptr<BSGFxShaderFXTarget> filterHolder;  // 88
    char pad90[0x50];
};

class BSScaleformManager
{
public:
    bool LoadMovie(IMenu& arMenu, Scaleform::Ptr<Scaleform::GFx::Movie>& arMovie, const char* apFileName, const char* apMenuPath, Scaleform::GFx::Movie::ScaleModeType aeScaleMode, float afBackgroundAlpha);
};

class EventSource
{
public:
    EventSource();
    char pad00[0x28];
};

extern BSScaleformManager* BSTSingletonSDMBase_pinstanceS_BSScaleformManager;
extern unsigned int BSGraphics_gState_uiBackBufferWidth;
extern unsigned int BSGraphics_gState_uiBackBufferHeight;

class FaderMenu : public GameMenuBase
{
public:
    FaderMenu(const UIMessage&);
    virtual ~FaderMenu();

    class FadeCallbackAccessor
    {
    public:
        FadeCallbackAccessor() : pCallback(0) {}
        void* pCallback;
    };

    std::unique_ptr<BSGFxShaderFXTarget> FadeRect_mc;
    std::unique_ptr<BSGFxShaderFXTarget> LoadingIcon;
    FadeCallbackAccessor m_FadeCallback;
    EventSource FaderDisplayState;
    bool bFadeIsVisible;
    bool bFadeIsBlack;
    bool bFadeIsActive;
    bool bRemainVisible;
    bool bBlockPlayerInput;
};

// src: PC_PDB_2019 0x14126d330
FaderMenu::FaderMenu(const UIMessage&)
{
    uiMenuFlags |= 0x802;
    bFadeIsVisible = false;
    bFadeIsBlack = true;
    bFadeIsActive = false;
    bRemainVisible = false;
    bBlockPlayerInput = true;

    if (!(NiAbs(1.6f - (float)BSGraphics_gState_uiBackBufferWidth / (float)BSGraphics_gState_uiBackBufferHeight) > 0.0001f))
    {
        BSTSingletonSDMBase_pinstanceS_BSScaleformManager->LoadMovie(*this, uiMovie, "FaderMenu16x10", "root1.Menu_mc", Scaleform::GFx::Movie::SM_ExactFit, 0.0f);
    }
    else
    {
        BSTSingletonSDMBase_pinstanceS_BSScaleformManager->LoadMovie(*this, uiMovie, "FaderMenu", "root1.Menu_mc", Scaleform::GFx::Movie::SM_ExactFit, 0.0f);
    }

    BSGFxObject::make_unique_ptr(filterHolder, uiMovieClip);
    BSGFxObject::make_unique_ptr(FadeRect_mc, uiMovieClip, "FadeRect_mc");
    BSGFxObject::make_unique_ptr(LoadingIcon, uiMovieClip, "SpinnerIcon_mc");
    LoadingIcon->CreateAndSetFiltersToHUD(HUDCT_3, 1.0f);

    BSGFxShaderFXTarget* pLoadingIcon = LoadingIcon.get();
    ShaderFXObjects.push_back(pLoadingIcon);
}
}   // namespace ns_FaderMenu_ctor

// @f4 0x14126d9d0  game/interface/menus/FaderMenu.cpp:96
namespace ns_FaderMenu_Call {
namespace Scaleform {
namespace GFx {
class Movie;
class Value;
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

// What a UI message asks of a menu.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Hide = 3,
};

// The names of the game's menus.  src: PC_PDB_2019 (namespace name)
namespace InterfaceStrings {
    // src: PC_PDB_2019 (bound name)
    const BSFixedString& QFaderMenu();
}

// The queue of messages to menus.  src: PC_PDB_2019 (class name)
class UIMessageQueue {
public:
    // src: PC_PDB_2019 (bound name)
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type);
};
// The UI message queue.  src: PC_PDB_2019 (UIMessageQueue* pinstanceS)
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};


// The callback a fade runs when it ends.  src: reasoned (the virtual destructor, the call, the count at +8)
class IFadeDoneCallback {
public:
    virtual ~IFadeDoneCallback();
    virtual void Run();
    volatile long refCount;           // +08
};

// A pointer that keeps its object alive with the object's own count.  src: PC_PDB_2019 (class name)
template <class T>
class BSTSmartPointer {
public:
    void reset()
    {
        T* object = pointer;
        if (object) {
            pointer = 0;
            if (_InterlockedDecrement(&object->refCount) == 0) {
                delete object;
            }
        }
    }
    T* operator->() const { return pointer; }
    operator bool() const { return pointer != 0; }
    T* pointer;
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
    uint8_t pad08[0xd8];
};

// The base of the game's menus.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
};

// The screen fade.  src: PC_PDB_2019 (class name and layout)
class FaderMenu : public GameMenuBase {
public:
    // Holds the fade's callback.  src: PC_PDB_2019 (class name)
    class FadeCallbackAccessor : public BSTSmartPointer<IFadeDoneCallback> {
    public:
        // Runs the callback, if any.  src: reasoned
        void Run()
        {
            if (pointer) {
                pointer->Run();
            }
        }
    };

    virtual void Call(const Scaleform::GFx::FunctionHandler::Params& params);

    std::unique_ptr<BSGFxShaderFXTarget> FadeRect_mc;               // +E0
    std::unique_ptr<BSGFxShaderFXTarget> LoadingIcon;               // +E8
    FadeCallbackAccessor m_FadeCallback;                            // +F0
    uint8_t padF8[0x28];                                            // +F8: FaderDisplayState
    bool bFadeIsVisible;                                            // +120
    bool bFadeIsBlack;                                              // +121
    bool bFadeIsActive;                                             // +122
    bool bRemainVisible;                                            // +123
    bool bBlockPlayerInput;                                         // +124
};

// Answers the fader's movie: its first callback (the fade has ended) closes the fader unless it stays visible, and
// runs and drops the fade's callback.
// src: PC_PDB_2019 0x14126d9d0
void FaderMenu::Call(const Scaleform::GFx::FunctionHandler::Params& params)
{
    if (static_cast<int>(reinterpret_cast<intptr_t>(params.pUserData)) == 0) {
        MemoryContextScope context(0x42);
        if (!bRemainVisible) {
            UIMessageQueue* queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
            queue->AddMessage(InterfaceStrings::QFaderMenu(), kMessage_Hide);
        }
        bFadeIsActive = false;
        m_FadeCallback.Run();
        m_FadeCallback.reset();
    }
}
}   // namespace ns_FaderMenu_Call

// @f4 0x14126dbb0  game/interface/menus/FaderMenu.cpp:216
namespace ns_FaderMenu_InitFade {
namespace Scaleform {
namespace GFx {

// A value exchanged with the Flash movie.
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_Number = 5,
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
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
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
    void SetBoolean(bool v)
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Boolean;
        mValue.BValue = v;
    }
    void SetNumber(double v)
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Number;
        mValue.NValue = v;
    }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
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
        double NValue;
        bool BValue;
        unsigned int UInt;
        const char* pString;
        void* pData;
    } mValue;
    size_t DataAux;
};

} // namespace GFx
} // namespace Scaleform


class IFadeDoneCallback;

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 (BSTSmartPointer<IFadeDoneCallback,BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    void reset()
    {
        T* pOld = pObject;
        if (pOld)
        {
            pObject = 0;
            if (_InterlockedDecrement((long*)&pOld->uiRefCount) == 0)
                delete pOld;
        }
    }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

// src: PC_PDB_2019 (IFadeDoneCallback)
class IFadeDoneCallback
{
public:
    virtual ~IFadeDoneCallback();
    virtual void Run();

    unsigned int uiRefCount;
};

// src: PC_PDB_2019 (FaderData)
struct FaderData
{
    char pad000[0x18];
    BSTSmartPointer<IFadeDoneCallback> spCallback;
    unsigned int DataFlags;
    float fMinSeconds;
    float fFadeDurationSecs;
    unsigned char ucFaderDepth;
    bool bFadeOut;
    bool bBlackFade;
    bool bRemainVisible;
    bool bFreezeFrame;
    bool bBlockPlayerInput;
};


// src: PC_PDB_2019 (BSTValueEventSource<FaderMenuDisplayState>)
template <class T> class BSTValueEventSource
{
public:
    void ClearValueIfHasValue();

    char pad000[0x28];
};

// src: PC_PDB_2019 (UI)
class UI
{
public:
    static UI* GetSingleton();
    void UpdateMenuMode(const BSFixedString& arMenuName, bool abOpening);
};

namespace InterfaceStrings
{
const BSFixedString& QFaderMenu();
}

// src: PC_PDB_2019 (IMenu)
class IMenu
{
public:
    virtual ~IMenu();

    uint8_t menuData[0x18];
    Scaleform::GFx::Value MenuObj;
    char pad040[0x18];
    unsigned int uiMenuFlags;
    char pad05c[0x8];
    unsigned char ucDepthPriority;
};

// src: PC_PDB_2019 (FaderMenu)
class FaderMenu : public IMenu
{
public:
    // src: PC_PDB_2019 (FaderMenu::FadeCallbackAccessor)
    class FadeCallbackAccessor
    {
    public:
        void Set(const BSTSmartPointer<IFadeDoneCallback>& arspCallback);

        BSTSmartPointer<IFadeDoneCallback> spFadeDoneCallback;
    };

    void InitFade(const FaderData& arFaderData, bool abOnCreate);

    char pad068[0x88];
    FadeCallbackAccessor m_FadeCallback;
    BSTValueEventSource<FaderMenuDisplayState> FaderDisplayState;
    bool bFadeIsVisible;
    bool bFadeIsBlack;
    bool bFadeIsActive;
    bool bRemainVisible;
};

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;

inline UI* UI::GetSingleton() { return BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer; }

// src: PC_PDB_2019 0x14126dbb0
void FaderMenu::InitFade(const FaderData& arFaderData, bool abOnCreate)
{
    if (static_cast<bool>((arFaderData.DataFlags >> 1) & 1))
    {
        MenuObj.Invoke("SetImmediateWhiteFullFade", 0, 0, 0);
        bRemainVisible = true;
        bFadeIsVisible = true;
        bFadeIsBlack = false;
        ucDepthPriority = arFaderData.ucFaderDepth;
        UI::GetSingleton()->UpdateMenuMode(InterfaceStrings::QFaderMenu(), false);
        bFadeIsActive = false;
        m_FadeCallback.spFadeDoneCallback.reset();
    }
    else if (MenuObj.IsDisplayObject() && (!bFadeIsVisible || arFaderData.bFadeOut))
    {
        Scaleform::GFx::Value fadeArgsA[6] = {arFaderData.bFadeOut, arFaderData.bBlackFade, arFaderData.fFadeDurationSecs, arFaderData.fMinSeconds,
                                              !arFaderData.bBlackFade, static_cast<bool>(arFaderData.DataFlags & 1)};
        MenuObj.Invoke("initFade", 0, fadeArgsA, 6);
        bRemainVisible = !arFaderData.bFadeOut && arFaderData.bRemainVisible;
        bFadeIsBlack = arFaderData.bBlackFade;
        bFadeIsVisible = true;
        ucDepthPriority = arFaderData.ucFaderDepth;
        if (abOnCreate)
        {
            if (arFaderData.bFreezeFrame)
                uiMenuFlags |= 1;
            else
                uiMenuFlags &= ~1;
        }
        else
        {
            if (arFaderData.bFreezeFrame)
                UI::GetSingleton()->UpdateMenuMode(InterfaceStrings::QFaderMenu(), true);
            else
                UI::GetSingleton()->UpdateMenuMode(InterfaceStrings::QFaderMenu(), false);
        }
        bFadeIsActive = !(arFaderData.fFadeDurationSecs <= 0.0f);
        m_FadeCallback.Set(arFaderData.spCallback);
    }
    else
    {
        FaderDisplayState.ClearValueIfHasValue();
        if (arFaderData.spCallback)
            arFaderData.spCallback->Run();
    }
}
}   // namespace ns_FaderMenu_InitFade

// @f4 0x14126e680  bscore/BSTValueEvent.h:412
namespace ns_BSTValueEventSource_FaderMenuDisplayState_BroadcastEvent {
template <class T> class BSTOptional {
public:
    bool HasValue() const { return hasValue; }
    const T& GetValue() const { return value; }

    T value;       // +0x00
    bool hasValue; // +0x10
};

class FaderMenuDisplayState {
public:
    FaderMenuDisplayState() : hasColor(false) {}
    explicit FaderMenuDisplayState(const NiColorA& fadeColor) : color(fadeColor), hasColor(true) {}

    NiColorA color; // +0x00
    bool hasColor;  // +0x10
};

template <class T> class BSTEventSource {
public:
    void Notify(const T& event);
};



class BSTGlobalEvent {
public:
    template <class T> class EventSource {
    public:
        explicit EventSource(void* sourceList);

        const void* const* vtable; // +0x00
        void* unk08;               // +0x08
        BSTEventSource<T> source;  // +0x10
    };

    const void* const* vtable; // +0x00
    void* unk08;               // +0x08
    void* eventSources;        // +0x10
};

extern BSTGlobalEvent* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern BSTGlobalEvent::EventSource<FaderMenuDisplayState>* BSTSingletonSDMBase_pinstanceS_EventSource_FaderMenuDisplayState;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_FaderMenuDisplayState[];

inline BSTGlobalEvent::EventSource<FaderMenuDisplayState>* GetFaderMenuDisplayStateSource()
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_FaderMenuDisplayState) {
        BSTSingletonSDMBase_pinstanceS_EventSource_FaderMenuDisplayState = new (BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_FaderMenuDisplayState) BSTGlobalEvent::EventSource<FaderMenuDisplayState>(&BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->eventSources);
    }
    return BSTSingletonSDMBase_pinstanceS_EventSource_FaderMenuDisplayState;
}

template <class T> class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<T> > {
public:
    void BroadcastEvent();

    BSTOptional<NiColorA> OptionalValue; // +0x08
    BSSpinLock DataLock;                 // +0x1C
};

// Sends the current fade state (or an empty one) to everyone listening for it.
template <> void BSTValueEventSource<FaderMenuDisplayState>::BroadcastEvent() // src: PC_PDB_2019 0x14126e680
{
    BSAutoLock<BSSpinLock> locker(DataLock);
    if (OptionalValue.HasValue()) {
        GetFaderMenuDisplayStateSource()->source.Notify(FaderMenuDisplayState(OptionalValue.GetValue()));
    } else {
        GetFaderMenuDisplayStateSource()->source.Notify(FaderMenuDisplayState());
    }
}
}   // namespace ns_BSTValueEventSource_FaderMenuDisplayState_BroadcastEvent

// @f4 0x14126e7e0  bscore/BSTValueEvent.h:400
namespace ns_BSTValueEventSource_FaderMenuDisplayState_ClearValueIfHasValue {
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
    bool operator==(const T& other) const { return HasValue() && value == other; }
    bool HasValue() const { return hasValue; }

    BSTOptional& operator=(const T& other)
    {
        if (HasValue()) {
            value = other;
        } else {
            new (&value) T(other);
            hasValue = true;
        }
        return *this;
    }

    T value;
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class FaderMenuDisplayState;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
// The fader menu's display state: four 32-bit values.  src: reasoned (16 bytes, copied as four dwords)
struct FaderMenuDisplayStateData {
    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
    uint32_t value3;
};
template <>
struct BSTValueEventValue<FaderMenuDisplayState> {
    typedef FaderMenuDisplayStateData Type;
};


// What a sink tells the source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};




// Keeps the latest value of an event and sends it to whoever asks.  src: RTTI
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSEventNotifyControl ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event> >* source);
    void ClearValueIfHasValue();
    // BSTValueEventSource<FaderMenuDisplayState>::BroadcastEvent  // src: modding community (Buffout 4 PDB)
    void BroadcastEvent();

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Drops the held value and announces it, when there is one.  src: modding community (Buffout 4 PDB)
template <>
void BSTValueEventSource<FaderMenuDisplayState>::ClearValueIfHasValue()
{
    BSAutoLock locker(dataLock);
    if (optionalValue.HasValue()) {
        optionalValue.hasValue = false;
        BroadcastEvent();
    }
}
}   // namespace ns_BSTValueEventSource_FaderMenuDisplayState_ClearValueIfHasValue

// @f4 0x14126e840  bsmenu/tmenufactory.h:49
namespace ns_TMenuFactory_FaderMenu_g_pFaderMenuNameA_CreateMenu {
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
class FaderMenu : public IMenu {
public:
    // FaderMenu::FaderMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    FaderMenu* FaderMenu_ctor(UIMessage& message);
};

// src: reasoned (the other menus' factories use g_p<Menu>Name)
extern char* g_pFaderMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a FaderMenu.  src: reasoned (the TMenuFactory shape; it constructs a FaderMenu)
template <>
IMenu* TMenuFactory<FaderMenu, &g_pFaderMenuName>::CreateMenu(UIMessage& arMessage)
{
    MemoryContextScope context(66);
    void* memory = Scaleform_Memory_pGlobalHeap->Alloc(0x128);  // sizeof(FaderMenu)
    if (memory) {
        return static_cast<FaderMenu*>(memory)->FaderMenu_ctor(arMessage);
    }
    return 0;
}
}   // namespace ns_TMenuFactory_FaderMenu_g_pFaderMenuNameA_CreateMenu

// @f4 0x14126ec00  bscore/BSTValueEvent.h:437
namespace ns_BSTValueEventSource_FaderMenuDisplayState_ProcessEvent {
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
    bool operator==(const T& other) const { return HasValue() && value == other; }
    bool HasValue() const { return hasValue; }

    BSTOptional& operator=(const T& other)
    {
        if (HasValue()) {
            value = other;
        } else {
            new (&value) T(other);
            hasValue = true;
        }
        return *this;
    }

    T value;
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class FaderMenuDisplayState;
template <class Event>
struct BSTValueRequestEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
// The fader menu's display state: four 32-bit values.  src: reasoned (16 bytes, copied as four dwords)
struct FaderMenuDisplayStateData {
    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
    uint32_t value3;
};
template <>
struct BSTValueEventValue<FaderMenuDisplayState> {
    typedef FaderMenuDisplayStateData Type;
};

// The event a value source sends: the value, or none.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEvent {
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSTValueEvent() { optionalValue.hasValue = false; }
    explicit BSTValueEvent(const ValueType& value)
    {
        optionalValue.value = value;
        optionalValue.hasValue = true;
    }

    BSTOptional<ValueType> optionalValue;
};

// What a sink tells the source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};


// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// Asks a value source for its value: the sink to send it to.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueRequestEvent {
    BSTEventSink<BSTValueEvent<Event> >* requester;
};

// Keeps the latest value of an event and sends it to whoever asks.  src: RTTI
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSEventNotifyControl ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event> >* source);

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Sends the held value (or none) to the sink that asked.  src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTValueEventSource<FaderMenuDisplayState>::ProcessEvent(const BSTValueRequestEvent<FaderMenuDisplayState>& arEvent, BSTEventSource<BSTValueRequestEvent<FaderMenuDisplayState> >* source)
{
    BSAutoLock locker(dataLock);
    BSTEventSink<BSTValueEvent<FaderMenuDisplayState> >* requester = arEvent.requester;
    if (optionalValue.HasValue()) {
        requester->ProcessEvent(BSTValueEvent<FaderMenuDisplayState>(optionalValue.value), 0);
    } else {
        requester->ProcessEvent(BSTValueEvent<FaderMenuDisplayState>(), 0);
    }
    return kContinue;
}
}   // namespace ns_BSTValueEventSource_FaderMenuDisplayState_ProcessEvent

// @f4 0x142ac8920  game/interface/menus/FaderMenu.cpp:124
namespace ns_init_bCloseMenu {
// src: PC_PDB_2019 0x142ac8920: bCloseMenu. One definition, two functions: its dynamic initializer 0x142ac8920 and its atexit
// destructor 0x142bf1810.
SettingT<INISettingCollection> bCloseMenu("bCloseMenu:Interface", true);
}   // namespace ns_init_bCloseMenu

// @f4 0x142bf1810
// src: PC_PDB_2019 0x142ac8920: bCloseMenu. One definition, two functions: its dynamic initializer 0x142ac8920 and its atexit
// destructor 0x142bf1810.
SettingT<INISettingCollection> bCloseMenu("bCloseMenu:Interface", true);
