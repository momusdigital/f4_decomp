// Functions of game/interface/menus/TerminalMenu in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSIntrusiveRefCounted.h"
#include "BSReadWriteLock.h"
#include <string.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "Setting.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSFixedString.h"
#include "shared/BSIntToType.h"
#include "shared/SWFToCodeFunctionHandler.h"
#include "shared/BSInputEventUser.h"
#include "BSScaleformExternalTexture.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "shared/HandleManager.h"
#include "types/HUDModeType.h"
#include "types/ControlMap.h"
#include "types/UIMessage.h"
#include "types/BSAnimationGraphEvent.h"
#include "shared/BGSLocalizedString.h"
#include "BSSoundHandle.h"

// @f4 0x140bc6dd0  game/interface/menus/TerminalMenu.cpp:1326
namespace ns_TerminalMenu_ctor {
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(uint64_t size, uint32_t alignment, bool aligned);

protected:
    static void UpdateInitState(char* buffer, uint32_t* fence);
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(void* base);

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&static_cast<BSTArrayHeapAllocator&>(*this));
        BSTArrayBase_ctor(&size);
    }
};

class BSFixedString
{
public:
    BSFixedString(const char* string);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& rhs);

    const char* data;
};

namespace InterfaceStrings
{
const BSFixedString& QTerminalMenu();
}


namespace HUDMode
{
const HUDModeType& QTerminalMode();
}

void SendHUDMessage_PushHudMode(const HUDModeType& mode);

namespace UIUtils
{
void KillScreenEffects();
}

namespace UserEvents
{
enum INPUT_CONTEXT_ID
{
    ICID_TERMINAL = 3,
};
}


extern ControlMap* BSTSingletonSDMBase_pinstanceS_ControlMap;

enum UI_MESSAGE_TYPE
{
    UI_MESSAGE_SHOW = 1,
    UI_MESSAGE_HIDE = 3,
};

class UIMessageQueue
{
public:
    static UIMessageQueue* GetSingleton() { return BSTSingletonSDMBase_pinstanceS_UIMessageQueue; }

    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type);

    static UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
};


namespace Scaleform
{
template <class C>
class Ptr
{
public:
    Ptr& operator=(C* p)
    {
        if (p) {
            p->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = p;
        return *this;
    }

    C* pObject;
};

namespace GFx
{
class Movie
{
public:
    enum ScaleModeType
    {
        SM_NoScale,
        SM_ShowAll,
        SM_ExactFit,
        SM_NoBorder,
    };

    void AddRef();
    void Release();
};

class Value
{
public:
    Value() : pObjectInterface(nullptr), Type(0) {}

    void* pObjectInterface;  // 00
    uint32_t Type;           // 08
    void* mValue;            // 10
    uint64_t DataAux;        // 18
};
}  // namespace GFx
}  // namespace Scaleform

extern Scaleform::Ptr<Scaleform::GFx::Movie> TerminalMenuUtils_pHolotapeMovie;
extern __declspec(thread) uint32_t etMemContextS;
extern const char BSTScatterTableKernel_deadbeef_4[];



class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    char pad20[0x40 - 0x20];
    Scaleform::Ptr<Scaleform::GFx::Movie> uiMovie;  // 40
    BSFixedString customRendererName;               // 48
    BSFixedString menuName;                         // 50
    uint32_t menuFlags;                             // 58
    char pad5C[0x64 - 0x5C];
    uint8_t depthPriority;  // 64
    char pad65[0x70 - 0x65];
};

class GameMenuBase : public IMenu
{
protected:
    GameMenuBase();

    char pad70[0xE0 - 0x70];
};

class BSScaleformManager
{
public:
    static BSScaleformManager* GetSingleton() { return BSTSingletonSDMBase_pinstanceS_BSScaleformManager; }

    bool LoadMovie(IMenu& menu, Scaleform::Ptr<Scaleform::GFx::Movie>& movie, const char* fileName, const char* menuObjectPath,
                   Scaleform::GFx::Movie::ScaleModeType scaleMode, float backgroundAlpha);

    static BSScaleformManager* BSTSingletonSDMBase_pinstanceS_BSScaleformManager;
};


class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : refCount(0) {}

    long refCount;  // 08
};

class IStackCallbackFunctor : public BSIntrusiveRefCounted
{
public:
    virtual ~IStackCallbackFunctor();
};

class TerminalRunResultsCallback : public IStackCallbackFunctor
{
public:
    TerminalRunResultsCallback() : terminalHandle(0xFFFFFFFF), menu(nullptr) {}
    virtual ~TerminalRunResultsCallback();

    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }

    uint32_t terminalHandle;  // 10
    void* menu;               // 18
};

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : ptr(nullptr) {}

    BSTSmartPointer& operator=(T* rhs)
    {
        T* oldPtr = ptr;
        if (rhs != oldPtr) {
            if (rhs) {
                _InterlockedIncrement(&rhs->refCount);
            }
            ptr = rhs;
            if (oldPtr && _InterlockedDecrement(&oldPtr->refCount) == 0) {
                delete oldPtr;
            }
        }
        return *this;
    }

    T* ptr;
};

class TLSValueScope
{
public:
    TLSValueScope(uint32_t value) : oldValue(etMemContextS) { etMemContextS = value; }
    ~TLSValueScope() { etMemContextS = oldValue; }

    uint32_t oldValue;
};

class TerminalMenu : public GameMenuBase
{
public:
    TerminalMenu(const UIMessage& message);

    Scaleform::GFx::Value terminalBase;      // E0
    Scaleform::GFx::Value headerText;        // 100
    Scaleform::GFx::Value bodyText;          // 120
    Scaleform::GFx::Value menuList;          // 140
    Scaleform::GFx::Value imageHolder;       // 160
    Scaleform::GFx::Value buttonHintBar;     // 180
    BSTArray<void*> menuItems;               // 1A0
    BSTArray<void*> bodyItems;               // 1B8
    BSTArray<void*> holotapes;               // 1D0
    char pad1E8[0x1F4 - 0x1E8];
    uint32_t value1F4;                       // 1F4
    uint32_t value1F8;                       // 1F8
    uint32_t value1FC;                       // 1FC
    const char* pageText;                    // 200
    char pad208[0x210 - 0x208];
    void* value210;                          // 210
    BSTSmartPointer<TerminalRunResultsCallback> spRunResultsCallback;  // 218
    BSScaleformExternalTexture imageTexture;  // 220
    uint32_t value238;                       // 238
    uint16_t value23C;                       // 23C
    uint32_t value240;                       // 240
    void* value248;                          // 248
    void* value250;                          // 250
    void* value258;                          // 258
    uint16_t value260;                       // 260
    uint8_t value262;                        // 262
};

// src: PC_PDB_2019 0x140bc6dd0
TerminalMenu::TerminalMenu(const UIMessage&)
    : value1F4(0), value1F8(0), value1FC(0), pageText(BSTScatterTableKernel_deadbeef_4), value210(nullptr), value238(0xFFFFFFFF), value23C(0), value240(0), value248(nullptr),
      value250(nullptr), value258(nullptr), value260(0), value262(0)
{
    customRendererName = InterfaceStrings::QTerminalMenu();
    spRunResultsCallback = new TerminalRunResultsCallback();
    TerminalMenuUtils_pHolotapeMovie = nullptr;
    menuFlags |= 0x8008409;
    BSTSingletonSDMBase_pinstanceS_ControlMap->PushInputContext(UserEvents::ICID_TERMINAL);
    if (BSScaleformManager::GetSingleton()->LoadMovie(*this, uiMovie, "TerminalMenu", "root1.TerminalBase_mc", Scaleform::GFx::Movie::SM_ExactFit, 0.0f)) {
        depthPriority = 9;
        SendHUDMessage_PushHudMode(HUDMode::QTerminalMode());
    } else {
        TLSValueScope scope(0x42);
        UIMessageQueue::GetSingleton()->AddMessage(InterfaceStrings::QTerminalMenu(), UI_MESSAGE_HIDE);
    }
    UIUtils::KillScreenEffects();
    UIMessageQueue::GetSingleton()->AddMessage(BSFixedString("TerminalMenuButtons"), UI_MESSAGE_SHOW);
}
}   // namespace ns_TerminalMenu_ctor

// @f4 0x140bc7460  game/interface/menus/TerminalMenu.cpp:1404
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_TerminalMenu_Call {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140bc7460 (function name, parameter and locals)
// src: PDB 1.10.155 (class, struct, member, enumerator and layout of the stand-in types; untouched ranges are gaps named by their offset)

namespace Scaleform
{
    struct AllocInfo;
    class SysAllocPaged;

    // src: PDB 1.10.155 (struct, the intrusive list node base of the heap; its two link unions are one gap)
    template <class TOwner>
    struct ListNode
    {
        unsigned char unknown000[0x10];
    };

    // src: PDB 1.10.155 (class MemoryHeap: base, its slots up to Free)
    class MemoryHeap : public ListNode<MemoryHeap>
    {
    public:
        struct HeapDesc;
        struct LimitHandler;

    protected:
        virtual ~MemoryHeap();

    public:
        virtual void CreateArena(unsigned __int64, SysAllocPaged*) = 0;
        virtual void DestroyArena(unsigned __int64) = 0;
        virtual bool ArenaIsEmpty(unsigned __int64) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&) = 0;
        virtual void SetLimitHandler(LimitHandler*) = 0;
        virtual void SetLimit(unsigned __int64) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(unsigned __int64, const AllocInfo* = 0) = 0;
        virtual void* Alloc(unsigned __int64, unsigned __int64, const AllocInfo* = 0) = 0;
        virtual void* Realloc(void*, unsigned __int64) = 0;
        virtual void Free(void*) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155; no map name)

    // src: PDB 1.10.155 (Free in the global heap)
    class Memory
    {
    public:
        static void Free(void* apBlock) { Scaleform_Memory_pGlobalHeap->Free(apBlock); }
    };

    // src: PDB 1.10.155 (the library's atomic layers: AtomicOps over its union of the value and the raw word, then the raw 4-byte
    // operations over their empty base; the pointer parameters are volatile where the PDB prototypes declare them). Written after
    // the Scaleform GFx 4.3 source, in our own words.
    struct AtomicOpsRawBase
    {
    };
    struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
    {
        typedef volatile long* InterlockTPtr;

        static long ExchangeAdd_NoSync(InterlockTPtr apTarget, long aiAddend) { return _InterlockedExchangeAdd(apTarget, aiAddend); }
    };
    template <class Impl>
    struct AtomicOpsRaw_DefImpl : public Impl
    {
    };
    template <int Bytes>
    struct AtomicOpsRaw;
    template <>
    struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
    {
    };
    // src: PDB 1.10.155 (class template, the exchange-add through the union of the value and the raw word)
    template <class T>
    class AtomicOps
    {
        typedef AtomicOpsRaw<sizeof(T)> Ops;
        union C2T_union
        {
            T c;
            long t;
        };

    public:
        static T ExchangeAdd_NoSync(volatile T* dest, T delta)
        {
            C2T_union valueBits;
            valueBits.c = delta;
            valueBits.t = Ops::ExchangeAdd_NoSync(reinterpret_cast<typename Ops::InterlockTPtr>(dest), valueBits.t);
            return valueBits.c;
        }
    };

    // src: PDB 1.10.155 (class String: the shared data block with its release, the member union, GetData, ToCStr and the
    // destructor). Written after the Scaleform GFx 4.3 source, in our own words.
    class String
    {
    protected:
        struct DataDesc
        {
            unsigned __int64 Size;
            volatile long RefCount;
            char Data[1];

            void Release()
            {
                if ((AtomicOps<long>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                    Memory::Free(this);
            }
        };

        union
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
        };
        typedef union
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
        } DataDescUnion;

        DataDesc* GetData() const
        {
            DataDescUnion dataBits;
            dataBits.pData = pData;
            dataBits.HeapTypeBits = (dataBits.HeapTypeBits & ~(unsigned __int64)3);
            return dataBits.pData;
        }

    public:
        ~String() { GetData()->Release(); }

        const char* ToCStr() const { return GetData()->Data; }
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (class Value: the script value, its layout and the members the code uses)
        class Value
        {
        protected:
            enum ValueTypeControl
            {
                VTC_ManagedBit = 0x40,
                VTC_TypeMask = 0x8f
            };

            // src: PDB 1.10.155 (the two calls the assignment makes; its allocation base is left out)
            class ObjectInterface
            {
            public:
                void ObjectAddRef(Value* apValue, void* apData);
                void ObjectRelease(Value* apValue, void* apData);
            };

        public:
            enum ValueType
            {
                VT_Undefined = 0x00,
                VT_UInt = 0x04,
                VT_String = 0x06
            };

            const Value& operator=(const Value& arSource)
            {
                if (this != &arSource)
                {
                    if (IsManagedValue()) ReleaseManagedValue();
                    Type = arSource.Type;
                    mValue = arSource.mValue;
                    DataAux = arSource.DataAux;
                    if (arSource.IsManagedValue()) AcquireManagedValue(arSource);
                }
                return *this;
            }

            String ToString() const;

            __forceinline bool GetBool() const { return mValue.BValue; }
            __forceinline unsigned long GetUInt() const { return mValue.UIValue; }

            __forceinline void SetUInt(unsigned long auiValue)
            {
                ChangeType(VT_UInt);
                mValue.UIValue = auiValue;
            }

            __forceinline void SetString(const char* apText)
            {
                ChangeType(VT_String);
                mValue.pString = apText;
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

            __forceinline bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

            __forceinline void ChangeType(ValueType aeType)
            {
                if (IsManagedValue()) ReleaseManagedValue();
                Type = aeType;
            }

            void AcquireManagedValue(const Value& arSource)
            {
                pObjectInterface = arSource.pObjectInterface;
                pObjectInterface->ObjectAddRef(this, mValue.pData);
            }

            void ReleaseManagedValue()
            {
                pObjectInterface->ObjectRelease(this, mValue.pData);
                pObjectInterface = 0;
            }
        };

        class Movie;

        // src: PDB 1.10.155 (class FunctionHandler and its Params: the arguments of a call from the script; its reference-count
        // base and virtual functions are left out)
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

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (class NiPointer: the member, the conversion and operator->)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

protected:
    T* m_pObject;
};



// src: PDB 1.10.155 (class template BSTSmartPointer: the member, operator-> and operator!=)
template <class T, template <class> class TRefCountPolicy>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    bool operator!=(const T* apOther) const { return pPtr != apOther; }

private:
    T* pPtr;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// src: PDB 1.10.155 (class TESObject: base; the size, 0x20)
class TESObject : public TESForm
{
};

// src: PDB 1.10.155 (class TESBoundObject: base; the size, 0x68)
class TESBoundObject : public TESObject
{
public:
    unsigned char unknown020[0x48];
};

// src: PDB 1.10.155 (class TESObjectMISC: the primary base; the size, 0x168; the other bases and the members are one gap)
class TESObjectMISC : public TESBoundObject
{
public:
    unsigned char unknown068[0x100];
};

// src: PDB 1.10.155 (class TESKey: base; the size, 0x168)
class TESKey : public TESObjectMISC
{
};

class ContainerItemExtra;
class ExtraDataList;
class BGSTerminal;
class NiTexture;

// src: PDB 1.10.155 (struct REFR_LOCK: the members and IsLocked)
struct REFR_LOCK
{
    bool IsLocked() const { return (cFlags & 1) != 0; }

    unsigned char cBaseLevel;
    TESKey* pKey;
    char cFlags;
    unsigned int uiNumTries;
};


// src: PC_PDB_2019 0x1401a5f80 (GetScratchItem); src: PDB 1.10.155 (members and QObject; Stack: base, members and the
// virtual destructor)
class BGSInventoryItem
{
public:
    class Stack : public BSIntrusiveRefCounted
    {
    public:
        virtual ~Stack();

    private:
        BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spNextStack;
        BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtra;
        unsigned int uiCount;
        unsigned short usFlags;
    };

    static BGSInventoryItem& GetScratchItem();

    TESBoundObject* QObject() const { return pObject; }

private:
    TESBoundObject* pObject;
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spStackData;
};

// src: PDB 1.10.155 (class ContainerObject: the members)
class ContainerObject
{
public:
    int i_count;
    TESBoundObject* pObj;
    ContainerItemExtra* pItemExtra;
};

template <class TFunctor>
struct ContainerItemVisit;
struct HasKeyVisit;

// src: PDB 1.10.155 (class TESContainer: base, members; ForEachContainerObject, a member template, under the placeholder of the
// instance this unit calls: the shared map's name for 0x140bcfe60 is a placeholder kind)
class TESContainer : public BaseFormComponent
{
public:
    // The member template, declared only (no instance of it is used here).
    template <class TFunc>
    BSContainer::ForEachResult ForEachContainerObject(const TFunc& arFunc);

    // src: PDB 1.10.155 TESContainer::ForEachContainerObject (the one instance this unit calls, over the closure of
    // ForEachInventoryItem's lambda)
    BSContainer::ForEachResult ForEachContainerObject(const ContainerItemVisit<HasKeyVisit>& arFunc);

protected:
    ContainerObject** pContainerObjectsA;
    unsigned int uiNumContainerObjects;
};

// src: PDB 1.10.155 (class BSTArrayConstIterator: the member, the constructor, the destructor, operator!=, operator* and
// operator++)
template <class T>
class BSTArrayConstIterator
{
    // BSTArray's begin and end build the iterators: the PDB's protected constructor implies this friend.
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: the const begin, end and ForEach)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(QBuffer())); }
    BSTArrayConstIterator<T> end() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(QBuffer()) + size); }

    template <class TFunctor>
    BSContainer::ForEachResult ForEach(const TFunctor& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (BSTArrayConstIterator<T> iter = begin(), iterEnd = end(); iter != iterEnd; ++iter)
        {
            eResult = functor(*iter);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

// src: PDB 1.10.155 (class template BSTEventSource: the members; a private stand-in: the shared header's BSTArray has no
// members yet)
template <class TEvent>
class BSTEventSource
{
private:
    BSSpinLock mLock;  // 00
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pSinksA;  // 08
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pPendingRegistersA;  // 20
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pPendingUnregistersA;  // 38
    unsigned char cNotifying;  // 50
};

namespace BGSInventoryListEvent
{
    struct Event;
}
namespace ActorValueEvents
{
    struct ActorValueChangedEvent;
}
struct BSActiveGraphIfInactiveEvent;

// src: PDB 1.10.155 (class BGSInventoryList: base, members, ForEach)
class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event>
{
public:
    template <class TFunctor>
    void ForEach(const TFunctor& arFunctor) const
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> readLock(RWLock);
        DataA.ForEach(arFunctor);
    }

private:
    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> DataA;  // 58
    float fCachedWeight;  // 70
    unsigned char unknown074[0x4];
    mutable BSReadWriteLock RWLock;  // 78
};

// The closure of TESObjectREFR::ForEachInventoryItem's lambda (its captures in the compiler's order and kind, and its call
// operator). It sits at namespace scope: the compiler emits the members of a class declared inside a function as separate
// functions, as it does a lambda's, and the checker takes only the target's; here they stay inline.
template <class TFunctor>
struct ContainerItemVisit
{
    BGSInventoryItem& ritem;
    const TFunctor& arFunctor;

    // Declared only: it runs only inside the declared-only ForEachContainerObject instance, so it is not part of this function's bytes.
    BSContainer::ForEachResult operator()(ContainerObject* apContObj) const;
};

// src: PC_PDB_2019 0x14047fee0 (GetLock); src: PDB 1.10.155 (bases, members, ForEachInventoryItem; HasContainer under its
// placeholder: the shared map has no name for it). A private stand-in: the shared TESObjectREFR header declares none of these
// members yet.
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    REFR_LOCK* GetLock() const;

    // src: PDB 1.10.155 TESObjectREFR::HasContainer
    TESContainer* HasContainer() const;

    template <class TFunctor>
    void ForEachInventoryItem(const TFunctor& arFunctor, bool abSkipIfOriginalContainer) const
    {
        if (pInventoryList)
        {
            pInventoryList->ForEach(arFunctor);
        }
        else if (!abSkipIfOriginalContainer)
        {
            TESContainer* pContainer = HasContainer();
            if (pContainer)
            {
                BGSInventoryItem& ritem = BGSInventoryItem::GetScratchItem();

                // The lambda of this function, written out as the closure the compiler generates (its captures and its call
                // operator), because the checker binds only placeholders.
                const ContainerItemVisit<TFunctor> itemVisit = { ritem, arFunctor };
                pContainer->ForEachContainerObject(itemVisit);
            }
        }
    }

    unsigned char unknown0B8[0x40];

protected:
    BGSInventoryList* pInventoryList;  // F8
    unsigned char unknown100[0x10];
};

// src: PDB 1.10.155 (class Actor: the primary base; the size, 0x490; the other bases and the members are one gap)
class Actor : public TESObjectREFR
{
public:
    unsigned char unknown110[0x380];
};

// src: PDB 1.10.155 (class PlayerCharacter: the primary base; the size, 0xE10; the other bases and the members are one gap)
class PlayerCharacter : public Actor
{
public:
    unsigned char unknown490[0x980];
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: the members, QKey and QValue)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the protected key-value storage base, pNext, QKey and QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

namespace BSCRC32
{
    // src: PDB 1.10.155 (function templates CRC: the eight-byte form and the one that picks it by size)
    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<8>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&aData), aInitialValue);
        return uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue)
    {
        return CRC(aData, aInitialValue, BSIntToType<sizeof(T)>());
    }
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const { return BSCRC32::CRC(aKey, 0); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members and the two GetAt)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::EntryType EntryType;

    const EntryType* GetAt(const EntryType* apTable, unsigned int aHashValue, const KeyType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = &apTable[aHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->QKey() == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    template <class TResult>
    bool GetAt(const EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, TResult& aValue) const
    {
        const EntryType* pEntry = GetAt(apTable, auiHashValue, aKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->QValue();
        return bFound;
    }

protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the table and GetAtImpl)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;

protected:
    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const { return this->GetAt(pTable, this->Hash(aKey), aKey, aValue); }

private:
    typename TTraits::EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable: base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable: base)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; the typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases and GetAt)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    bool GetAt(const typename TTraits::KeyType& aKey, typename TTraits::ValueType& aValue) const { return this->GetAtImpl(aKey, aValue); }
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};



// src: PDB 1.10.155 (the virtual destructor; the size, 0x10; its Scaleform FunctionHandler base is left out)
class SWFToCodeFunctionHandler
{
public:
    virtual ~SWFToCodeFunctionHandler();

    unsigned char unknown008[0x8];
};


// src: PDB 1.10.155 (bases; the size, 0x70)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    unsigned char unknown020[0x50];
};

// src: PDB 1.10.155 (base; the size, 0xE0)
class GameMenuBase : public IMenu
{
public:
    unsigned char unknown070[0x70];
};

// src: PC_PDB_2019 0x140bc7460, 0x140bc87c0, 0x140bc94d0, 0x140bca4c0, 0x140bcac60 (Call, SetMode, SetHeaderText, OnMenuItemPress,
// OnHolotapeActivate); src: PDB 1.10.155 (base, the mode enumeration up to the last mode the code sets, CurrentModeIs,
// HackingIsActive, members; the size, 0x268)
class TerminalMenu : public GameMenuBase
{
public:
    enum Mode
    {
        TMM_INIT = 0,
        TMM_HACK = 1,
        TMM_LOGIN = 2,
        TMM_LIST = 3
    };

    virtual void Call(const Scaleform::GFx::FunctionHandler::Params& params);

    void SetMode(Mode aeNewMode);
    bool CurrentModeIs(Mode aeMode) const { return eMode == aeMode; }
    void SetHeaderText();
    bool HackingIsActive() const;
    void OnMenuItemPress();
    bool OnHolotapeActivate();

private:
    Scaleform::GFx::Value gfxMenuElements[6];  // E0
    unsigned char unknown1A0[0x48];
    BSTHashMap<void*, unsigned int, BSTDefaultScatterTable> LastSelectionMap;  // 1E8
    unsigned char unknown218[0x8];
    BSScaleformExternalTexture DisplayImage;  // 220
    BSSoundHandle hCharScrollLoop;  // 238
    Mode eMode;  // 240
    unsigned char unknown244[0x1C];
    bool bAutoEjectHolotapeOnExit;  // 260
    bool CancelPressRegistered;  // 261
    bool AutoLoadHolotape;  // 262
};

namespace TerminalMenuUtils
{
    extern NiPointer<TESObjectREFR> TerminalMenuUtils_spTerminalRef;   // TerminalMenuUtils::spTerminalRef (src: PDB 1.10.155; no map name)
    extern BGSTerminal* TerminalMenuUtils_pTerminalObj;   // TerminalMenuUtils::pTerminalObj (src: PDB 1.10.155; no map name)
}

extern NiPointer<PlayerCharacter> pPlayer_2;   // pPlayer (src: PDB 1.10.155; no map name)

namespace HackingGame
{
    extern unsigned char HackingGame_ucFlags;   // HackingGame::ucFlags (src: PDB 1.10.155; no map name)
    extern unsigned int HackingGame_uiNumGuesses;   // HackingGame::uiNumGuesses (src: PDB 1.10.155; no map name)

    // src: PC_PDB_2019 0x140bcdd40, 0x140bcd500
    void SetSelection(unsigned int, unsigned int);
    void MakeSelection();
}

namespace UIUtils
{
    // src: PC_PDB_2019 0x1412be320
    void PlayMenuSound(const char* apSoundName);
}

// src: PC_PDB_2019 0x143731bf8
extern SettingT<GameSettingCollection> iTerminalDisplayRate;

// The closure of TerminalMenu::Call's lambda (its captures in the compiler's order and kind, and its call operator), at
// namespace scope for the reason given at ForEachInventoryItem's closure.
struct HasKeyVisit
{
    bool& bhasKey;
    REFR_LOCK*& plock;

    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        bhasKey = arItem.QObject() == plock->pKey;
        return bhasKey ? BSContainer::Stop : BSContainer::Continue;
    }
};

void TerminalMenu::Call(const Scaleform::GFx::FunctionHandler::Params& params)
{
    const int iCallID = static_cast<int>(reinterpret_cast<__int64>(params.pUserData));

    switch (iCallID)
    {
    case 0:
        if (params.ArgCount == 6)
        {
            for (unsigned int uiElement = 0; uiElement < params.ArgCount; ++uiElement)
                gfxMenuElements[uiElement] = params.pArgs[uiElement];

            SetHeaderText();

            Mode eNewMode = TMM_LIST;
            if (TerminalMenuUtils::TerminalMenuUtils_spTerminalRef)
            {
                REFR_LOCK* plock = TerminalMenuUtils::TerminalMenuUtils_spTerminalRef->GetLock();
                if (plock)
                {
                    if (plock->IsLocked())
                    {
                        eNewMode = TMM_HACK;
                    }
                    else if (plock->pKey)
                    {
                        bool bhasKey = false;

                        // The lambda of this function, written out as the closure the compiler generates (its captures and its
                        // call operator), because the checker binds only placeholders.
                        const HasKeyVisit hasKeyVisit = { bhasKey, plock };
                        pPlayer_2->ForEachInventoryItem(hasKeyVisit, false);

                        if (bhasKey)
                            eNewMode = TMM_LOGIN;
                    }
                }
            }

            SetMode(eNewMode);
        }
        break;

    case 1:
        UIUtils::PlayMenuSound(params.pArgs[0].ToString().ToCStr());
        break;

    case 2:
        if (!AutoLoadHolotape)
        {
            if (params.pArgs[0].GetBool())
                hCharScrollLoop.Play();
            else
                hCharScrollLoop.Stop();
        }
        break;

    case 3:
        OnMenuItemPress();
        break;

    case 4:
        params.pRetVal->SetUInt(39);
        break;

    case 5:
        params.pRetVal->SetUInt(16);
        break;

    case 6:
        params.pRetVal->SetString(DisplayImage.GetTextureName());
        break;

    case 7:
        HackingGame::SetSelection(params.pArgs[0].GetUInt(), params.pArgs[1].GetUInt());
        break;

    case 8:
        if (HackingIsActive())
        {
            HackingGame::MakeSelection();
            UIUtils::PlayMenuSound("UITerminalCharEnter");
        }
        break;

    case 9:
    {
        unsigned int uiLastIndex = 0xFFFFFFFF;
        params.pRetVal->SetUInt(LastSelectionMap.GetAt(TerminalMenuUtils::TerminalMenuUtils_pTerminalObj, uiLastIndex) ? uiLastIndex : 0);
        break;
    }

    case 11:
        params.pRetVal->SetUInt(HackingGame::HackingGame_uiNumGuesses);
        break;

    case 12:
        params.pRetVal->SetUInt(iTerminalDisplayRate.uValue.u);
        break;

    case 13:
        OnHolotapeActivate();
        break;
    }
}

// @f4-second-body 0x140bca410
bool TerminalMenu::HackingIsActive() const
{
    return CurrentModeIs(TMM_HACK) && (HackingGame::HackingGame_ucFlags & 1) && !(HackingGame::HackingGame_ucFlags & 4);
}
}   // namespace ns_TerminalMenu_Call
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x140bc87c0  game/interface/menus/TerminalMenu.cpp:1825
namespace ns_TerminalMenu_SetMode {
class ExtraDataList;
class TerminalMenu;

namespace detail {
template <class Char, bool CaseSensitive> class BSFixedString;
}

const char* GetTextAfterLocalizationId(const detail::BSFixedString<char, true>& text);

class MemoryManager {
public:
    class AutoScrapBuffer {
    public:
        AutoScrapBuffer(size_t size, size_t alignment);
        ~AutoScrapBuffer();

        void* buffer;
    };

    static MemoryManager& Instance();
    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

class DynamicMemoryManagementPol {
public:
    static void Free(void* memory)
    {
        if (memory)
            MemoryManager::Instance().Deallocate(memory, false);
    }
};

extern const char str_empty[];

template <class Char, int StaticSize, class Policy> class BSStringT {
public:
    explicit BSStringT(const Char* text) : data(0), length(0), capacity(0) { Set(text); }
    ~BSStringT() { Policy::Free(data); }

    bool Set(const Char* text, size_t length = 0);
    size_t QLength() const { return length == 0xffff ? static_cast<unsigned int>(strlen(data)) : length; }
    const Char* c_str() const { return data ? data : str_empty; }

private:
    Char* data;
    uint16_t length;
    uint16_t capacity;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;


class ExtraTextDisplayData : public BSExtraData {
public:
    void ReplaceTagsInString(BSString& text) const;
};

BSExtraData* GetTextDisplayDataExtraData(const ExtraDataList* list);

class ExtraDataList {
public:
    template <class T> T* GetByType() const;
};

template <> inline ExtraTextDisplayData* ExtraDataList::GetByType<ExtraTextDisplayData>() const
{
    return static_cast<ExtraTextDisplayData*>(GetTextDisplayDataExtraData(this));
}


class TESObjectREFR {
public:
    void DecRefCount() { handleRef.DecRefCount(); }
    const ExtraDataList* GetExtraList() const { return extraData; }

    char formComponents[0x20];
    BSHandleRefObject handleRef;
    char referenceComponents[0xd0];
    ExtraDataList* extraData;
};

// Pointer layout used by the handle manager. Callers release acquired references.
template <class T> class NiPointer {
public:
    NiPointer() : pointer(0) {}

    T* get() const { return pointer; }
    operator T*() const { return pointer; }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

template <unsigned int IndexBits, unsigned int AgeBits> class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : bits(0) {}

private:
    unsigned int bits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle {
public:
    T* Acquire();
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

template <class T, class Handle> inline T* BSPointerHandle<T, Handle>::Acquire()
{
    NiPointer<T> reference;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(*this, reference);
    return reference.get();
}

namespace Scaleform {
namespace GFx {
class Value {
public:
    class ObjectInterface {
    public:
        bool Invoke(void* object, Value* result, const char* method, const Value* args, uint64_t count, bool displayObject);
        bool SetMember(void* object, const char* name, const Value& value, bool displayObject);
        void ObjectRelease(Value* value, void* object);
    };

    Value(bool value) : objectInterface(0), type(kBoolean) { data.boolean = value; }
    Value(const char* value) : objectInterface(0), type(kString) { data.string = value; }
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        type = kUndefined;
    }

    const Value& operator=(const Value& rhs);
    bool Invoke(const char* method, Value* result, const Value* args, uint64_t count) const
    {
        return objectInterface->Invoke(data.object, result, method, args, count, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value) const
    {
        return objectInterface->SetMember(data.object, name, value, IsDisplayObject());
    }

protected:
    bool IsDisplayObject() const { return (type & kTypeMask) == kDisplayObject; }
    bool IsManagedValue() const { return ((type >> 6) & 1) != 0; }
    void ReleaseManagedValue()
    {
        objectInterface->ObjectRelease(this, data.object);
        objectInterface = 0;
    }

private:
    enum Type : unsigned int { kUndefined = 0, kBoolean = 2, kString = 6, kDisplayObject = 10, kTypeMask = 0x8f };
    ObjectInterface* objectInterface;
    Type type;
    union {
        void* object;
        bool boolean;
        const char* string;
    } data;
    uint64_t auxiliary;
};
}
}


class BGSNote {
public:
    enum Type { kAudio = 1, kProgram = 3 };
    char formComponents[0x100];
    uint8_t type;
};

class PlayerCharacter {
public:
    bool IsHolotapePlaying(BGSNote* tape) const;
    bool PauseHolotape(BGSNote* tape);
};


class TerminalImage {
public:
    virtual ~TerminalImage();

    const BSFixedString& QTexturePath() const { return path; }

private:
    BSFixedString path;
};

class BGSTerminal {
public:
    struct MenuItem {
        enum Flag { kReturnToTop = 1, kRefreshList = 2, kSubmenu = 4, kDisplayText = 8, kDisplayImage = 16 };
        const void* conditions;
        const void* responseText;
        union {
            BGSTerminal* submenu;
            const detail::BSFixedString<char, true>* text;
            const TerminalImage* image;
        };
        const void* entryText;
        uint16_t id;
        uint8_t flags;
    };
};


template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int Add(const T& value);
    unsigned int QSize() const { return size; }
    const T& operator[](unsigned int index) const { return static_cast<const T*>(this->data)[index]; }
    void Clear()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }
};

enum UI_MESSAGE_TYPE { kHide = 3 };
class UIMessageQueue {
public:
    void AddMessage(const BSFixedString& menuName, UI_MESSAGE_TYPE type);
};

namespace InterfaceStrings {
const BSFixedString& QTerminalMenu();
}

namespace UIUtils {
void PlayMenuSound(const char* eventName);
}

namespace TerminalMenuUtils {
BGSTerminal* GetTopLevel();
const char* GetLoginScreenText();
BGSNote* GetCurrentHolotape(ObjectRefHandle& tapeHandle, unsigned int& ownerID, unsigned short& uniqueID);
}

namespace HackingGame {
void GenerateGameBoard();
}

namespace TESObjectREFR_Events {
void SendHolotapePlay(TESObjectREFR* tape, TESObjectREFR* terminal, unsigned int ownerID, unsigned short uniqueID);
}

extern TerminalMenu* HackingGame_pmenu;
extern BGSTerminal* TerminalMenuUtils_pTerminalObj;
extern BGSTerminal* TerminalMenuUtils_pDefaultTerminalObj;
extern NiPointer<TESObjectREFR> TerminalMenuUtils_spTerminalRef;
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern const char* sTerminalPasswordRequired_uValue_str;
extern Scaleform::GFx::Value HackingGame_TerminalMenuObj;
extern BSString HackingGame_strGameBoard;
extern PlayerCharacter* pPlayer_2;
extern const char* sPlayTape_uValue_str;
extern const char* sStopTape_uValue_str;
extern BGSLocalizedString TerminalMenuUtils_holotapeMenuItemHandler;
extern const char* sPleaseWaitHolotape_uValue_str;

namespace TerminalMenuUtils {
inline void CopyWithoutCarriageReturns(char* destination, const char* source)
{
    if (source) {
        do {
            const char character = *source;
            if (!character)
                break;
            if (character != '\r')
                *destination++ = character;
        } while (++source);
    }
    *destination = '\0';
}

inline void StripCarriageReturns(BSString& text)
{
    MemoryManager::AutoScrapBuffer scratch(text.QLength() + 1, 8);
    CopyWithoutCarriageReturns(static_cast<char*>(scratch.buffer), text.c_str());
    text.Set(static_cast<const char*>(scratch.buffer));
}

inline void PrepareTextForDisplay(BSString& text)
{
    StripCarriageReturns(text);
    if (!TerminalMenuUtils_spTerminalRef)
        return;

    const ExtraDataList* extraData = TerminalMenuUtils_spTerminalRef->GetExtraList();
    if (ExtraTextDisplayData* displayData = extraData->GetByType<ExtraTextDisplayData>())
        displayData->ReplaceTagsInString(text);
}
}

class TerminalMenu {
public:
    enum Mode {
        kDefault = 0,
        kHacking = 1,
        kLogin = 2,
        kMenu = 3,
        kText = 4,
        kImage = 5,
        kHolotape = 6,
        kWaitingForResponse = 7,
        kModeCount = 8
    };

    enum Element { kHeader = 0, kWelcome = 1, kBody = 2 };

    void SetMode(Mode nextMode);
    unsigned int GetSelectedIndex() const;
    void PopulateList();
    void SetHeaderText();
    void SetResponseText(const char* response, unsigned int duration);
    void SetWelcomeText();
    void SetDisplayText(const char* text);
    void SetDisplayImage(const BSFixedString& path);
    void ActivateList(bool active);
    void SetElementVisibility(Element element, bool visible);
    void UpdateBackButtonText();

private:
    struct ListItem {
        const BGSTerminal::MenuItem* item;
        const BGSTerminal* owner;
    };

    char menuInterfaces[0x20];
    Scaleform::GFx::Value root;
    char menuMovieState[0x160];
    BSTArray<ListItem> menuItems;
    char responseHistory[0x18];
    BSTArray<BGSTerminal*> terminalHistory;
    char actionState[0x58];
    Mode mode;
    char timers[0x1e];
    bool skipProgramLoadDelay;
};

// src: terminal menu symbol, corroborated by the mode transitions
void TerminalMenu::SetMode(Mode nextMode)
{
    switch (nextMode) {
    case kMenu:
        switch (mode) {
        case kMenu:
        case kWaitingForResponse: {
            const unsigned int itemCount = menuItems.QSize();
            if (GetSelectedIndex() < itemCount) {
                const BGSTerminal::MenuItem* item = menuItems[GetSelectedIndex()].item;
                if ((item->flags & BGSTerminal::MenuItem::kSubmenu) && item->submenu) {
                    BGSTerminal* submenu = item->submenu;
                    terminalHistory.Add(TerminalMenuUtils_pTerminalObj);
                    TerminalMenuUtils_pTerminalObj = submenu;
                    PopulateList();
                } else if (item->flags & BGSTerminal::MenuItem::kReturnToTop) {
                    if (TerminalMenuUtils_pDefaultTerminalObj) {
                        UIMessageQueue* queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
                        queue->AddMessage(InterfaceStrings::QTerminalMenu(), kHide);
                    } else {
                        TerminalMenuUtils_pTerminalObj = TerminalMenuUtils::GetTopLevel();
                        terminalHistory.Clear();
                        PopulateList();
                    }
                } else if (item->flags & BGSTerminal::MenuItem::kRefreshList) {
                    PopulateList();
                }
            }
            break;
        }
        case kDefault:
        case kHacking:
        case kLogin:
        case kHolotape:
            switch (mode) {
            case kHacking: {
                Scaleform::GFx::Value displayMode(false);
                root.Invoke("SetDisplayMode", 0, &displayMode, 1);
                break;
            }
            case kLogin:
                SetResponseText(0, 5000);
                break;
            case kHolotape:
                SetHeaderText();
                break;
            }
            SetWelcomeText();
            PopulateList();
            break;
        default:
            UIUtils::PlayMenuSound("UITerminalCharEnter");
            SetResponseText(0, 5000);
            PopulateList();
            break;
        }
        break;
    case kText: {
        const unsigned int itemCount = menuItems.QSize();
        if (GetSelectedIndex() < itemCount) {
            const BGSTerminal::MenuItem* item = menuItems[GetSelectedIndex()].item;
            if ((item->flags & BGSTerminal::MenuItem::kDisplayText) && item->text) {
                const char* localizedText = GetTextAfterLocalizationId(*item->text);
                if (localizedText) {
                    BSString strdisplayText(localizedText);
                    TerminalMenuUtils::PrepareTextForDisplay(strdisplayText);
                    SetDisplayText(strdisplayText.c_str());
                    ActivateList(false);
                }
            }
        }
        break;
    }
    case kImage: {
        const unsigned int itemCount = menuItems.QSize();
        if (GetSelectedIndex() < itemCount) {
            const BGSTerminal::MenuItem* item = menuItems[GetSelectedIndex()].item;
            if ((item->flags & BGSTerminal::MenuItem::kDisplayImage) && item->image) {
                SetDisplayImage(item->image->QTexturePath());
                ActivateList(false);
            }
        }
        break;
    }
    case kWaitingForResponse:
        ActivateList(false);
        break;
    case kHacking:
        root.SetMember("welcomeText", sTerminalPasswordRequired_uValue_str);
        ActivateList(false);
        HackingGame_pmenu = this;
        HackingGame_TerminalMenuObj = root;
        HackingGame::GenerateGameBoard();
        {
            Scaleform::GFx::Value displayMode(true);
            root.Invoke("SetDisplayMode", 0, &displayMode, 1);
        }
        SetDisplayText(HackingGame_strGameBoard.c_str());
        break;
    case kHolotape: {
        ObjectRefHandle hcurrentHolotapeOriginalRef;
        unsigned int uicurrentHolotapeBaseID = 0;
        unsigned short uniqueID = 0;
        BGSNote* tape = TerminalMenuUtils::GetCurrentHolotape(hcurrentHolotapeOriginalRef, uicurrentHolotapeBaseID, uniqueID);
        if (tape) {
            if (tape->type == BGSNote::kAudio && pPlayer_2->IsHolotapePlaying(tape)) {
                TerminalMenuUtils_holotapeMenuItemHandler.SetString(pPlayer_2->PauseHolotape(tape) ? sStopTape_uValue_str : sPlayTape_uValue_str);
                nextMode = kMenu;
            } else {
                if (tape->type == BGSNote::kProgram && TerminalMenuUtils_pTerminalObj)
                    terminalHistory.Add(TerminalMenuUtils_pTerminalObj);
                UIUtils::PlayMenuSound("UITerminalHolotapeProgramLoad");
                SetElementVisibility(kHeader, false);
                SetElementVisibility(kWelcome, false);
                SetElementVisibility(kBody, false);
                ActivateList(false);
                SetResponseText(sPleaseWaitHolotape_uValue_str, skipProgramLoadDelay ? 0 : 2000);
                TESObjectREFR* tapeRef = hcurrentHolotapeOriginalRef.Acquire();
                TESObjectREFR_Events::SendHolotapePlay(tapeRef, TerminalMenuUtils_spTerminalRef.get(), uicurrentHolotapeBaseID, uniqueID);
                if (tapeRef)
                    tapeRef->DecRefCount();
            }
        }
        if (nextMode == kMenu)
            PopulateList();
        break;
    }
    case kLogin:
        SetElementVisibility(kWelcome, false);
        ActivateList(false);
        SetDisplayText(TerminalMenuUtils::GetLoginScreenText());
        break;
    }

    if (nextMode < kModeCount) {
        mode = nextMode;
        UpdateBackButtonText();
    }
}
}   // namespace ns_TerminalMenu_SetMode
