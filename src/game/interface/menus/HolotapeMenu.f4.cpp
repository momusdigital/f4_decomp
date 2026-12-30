// Functions of game/interface/menus/HolotapeMenu in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include <new>
#include <memory>
#include "MemoryManager.h"
#include "BSHandleRefObject.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include <stdint.h>
#include <intrin.h>
#include "shared/BSISoundOutputModel.h"
#include "BSTSingletonSDM.h"
#include "NiPointer.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "shared/BSPointerHandleManagerInterface.h"
#include "shared/HandleManager.h"
#include "shared/ContainerObject.h"
#include "shared/BSInputEventUser.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "shared/BSGFxShaderFXTarget.h"
#include "shared/SWFToCodeFunctionHandler.h"
#include "types/BGSSoundOutput.h"
#include "enums/TESAudio.h"

// @f4 0x140b81e90  game/interface/menus/HolotapeMenu.cpp:75
namespace ns_HolotapeDataManager_SetHolotapeData {
// The engine's pooled string handle.  src: f4decomp_symbols.json
class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& other);

    bool operator==(const BSFixedString& other) const { return data == other.data; }

    const char* data;
};

// One saved holotape value.
struct HolotapeSaveData {
    BSFixedString key;
    BSFixedString value;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<HolotapeSaveData> on the heap allocator.
struct Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    HolotapeSaveData* Data() const { return static_cast<HolotapeSaveData*>(data); }

    void Add(const HolotapeSaveData& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(HolotapeSaveData));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (Data() + index) HolotapeSaveData(item);
        }
    }
};



template <class Traits>
struct BSTSingletonSDMBase {
};


// Keeps the values the holotape programs saved.  src: PC_PDB_2019 0x140b81e90 (class layout)
class HolotapeDataManager : public BSTSingletonSDM<HolotapeDataManager, BSTSingletonSDMOpStaticBuffer> {
public:
    virtual ~HolotapeDataManager();

    void SetHolotapeData(const BSFixedString& astrKey, BSFixedString& val);

    Unknown_Array HolotapesDataA;
};

// Sets the value saved under astrKey, adding it when the key is new.  src: PC_PDB_2019 0x140b81e90
void HolotapeDataManager::SetHolotapeData(const BSFixedString& astrKey, BSFixedString& val)
{
    bool found = false;
    for (uint32_t index = 0; index < HolotapesDataA.size; ++index) {
        if (HolotapesDataA.Data()[index].key == astrKey) {
            HolotapesDataA.Data()[index].value = val;
            found = true;
            break;
        }
    }
    if (!found) {
        HolotapeSaveData tobeAdded;
        tobeAdded.key = astrKey;
        tobeAdded.value = val;
        HolotapesDataA.Add(tobeAdded);
    }
}
}   // namespace ns_HolotapeDataManager_SetHolotapeData

// @f4 0x140b82070  game/interface/menus/HolotapeMenu.cpp:95
namespace ns_HolotapeDataManager_LoadGame {
// The engine's pooled string handle.  src: f4decomp_symbols.json
class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& other);

    bool operator==(const BSFixedString& other) const { return data == other.data; }

    const char* data;
};

// The buffer a saved game is read from.  src: f4decomp_symbols.json (BGSLoadGameBuffer::LoadDataEndian)
class BGSLoadGameBuffer {
public:
    virtual void Unk00();
    // The version of the saved game.
    virtual uint8_t GetVersion();

    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiEndianSize);
    // Reads a string.  src: PC_PDB_2019 0x140d06d40 (BGSLoadGameBuffer::LoadString)
    void LoadStringA(BSFixedString& arFixedString);
};

// One saved holotape value.
struct HolotapeSaveData {
    BSFixedString key;
    BSFixedString value;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<HolotapeSaveData> on the heap allocator.
struct Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    HolotapeSaveData* Data() const { return static_cast<HolotapeSaveData*>(data); }

    void Add(const HolotapeSaveData& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(HolotapeSaveData));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (Data() + index) HolotapeSaveData(item);
        }
    }
};



template <class Traits>
struct BSTSingletonSDMBase {
};


// Keeps the values the holotape programs saved.  src: PC_PDB_2019 0x140b82070 (class layout)
class HolotapeDataManager : public BSTSingletonSDM<HolotapeDataManager, BSTSingletonSDMOpStaticBuffer> {
public:
    virtual ~HolotapeDataManager();

    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    Unknown_Array HolotapesDataA;
};

// Reads the saved holotape values (saves of version 0x35 and later): each value replaces the one with the same key
// or is added.  src: PC_PDB_2019 0x140b82070
void HolotapeDataManager::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    if (apLoadGameBuffer->GetVersion() >= 0x35) {
        uint32_t numSaveData = 0;
        apLoadGameBuffer->LoadDataEndian(&numSaveData, 4, 4);
        BSFixedString arSaveDataKey;
        BSFixedString arSaveDataValue;
        for (uint32_t i = 0; i < numSaveData; ++i) {
            apLoadGameBuffer->LoadStringA(arSaveDataKey);
            apLoadGameBuffer->LoadStringA(arSaveDataValue);
            bool found = false;
            for (uint32_t index = 0; index < HolotapesDataA.size; ++index) {
                if (HolotapesDataA.Data()[index].key == arSaveDataKey) {
                    HolotapesDataA.Data()[index].value = arSaveDataValue;
                    found = true;
                    break;
                }
            }
            if (!found) {
                HolotapeSaveData saveData;
                saveData.key = arSaveDataKey;
                saveData.value = arSaveDataValue;
                HolotapesDataA.Add(saveData);
            }
        }
    }
}
}   // namespace ns_HolotapeDataManager_LoadGame

// @f4 0x140b828a0  game/interface/menus/HolotapeMenu.cpp:243
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_HolotapeMenu_Call {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x140b828a0 (function name, parameter and the locals)
// src: PDB 1.10.155 (class, struct, member, enumerator and layout of the stand-in types; untouched ranges are gaps named by their offset)

namespace Scaleform
{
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

            class ObjectInterface
            {
            public:
                void ObjectRelease(Value* apValue, void* apData);
                bool Invoke(void* apData, Value* apResult, const char* apName, const Value* apArgs, unsigned __int64 auiArgCount,
                            bool abDisplayObject);
            };

        public:
            enum ValueType
            {
                VT_Undefined = 0x00,
                VT_Int = 0x03,
                VT_UInt = 0x04,
                VT_Number = 0x05,
                VT_String = 0x06,
                VT_DisplayObject = 0x0a
            };

            Value(unsigned long auiValue) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = auiValue; }
            Value(const char* apString) : pObjectInterface(0), Type(VT_String) { mValue.pString = apString; }

            ~Value()
            {
                if (IsManagedValue()) ReleaseManagedValue();
                Type = VT_Undefined;
            }

            __forceinline ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
            __forceinline bool IsInt() const { return GetType() == VT_Int; }
            __forceinline bool IsUInt() const { return GetType() == VT_UInt; }
            __forceinline bool IsNumber() const { return GetType() == VT_Number; }
            __forceinline bool IsString() const { return GetType() == VT_String; }
            __forceinline bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }

            __forceinline long GetInt() const { return mValue.IValue; }
            __forceinline unsigned long GetUInt() const { return mValue.UIValue; }
            __forceinline double GetNumber() const { return mValue.NValue; }
            __forceinline const char* GetString() const
            {
                return IsManagedValue() ? *mValue.pStringManaged : mValue.pString;
            }

            __forceinline bool Invoke(const char* apName, Value* apResult, const Value* apArgs, unsigned __int64 auiArgCount)
            {
                return pObjectInterface->Invoke(mValue.pData, apResult, apName, apArgs, auiArgCount, IsDisplayObject());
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

            void ReleaseManagedValue()
            {
                pObjectInterface->ObjectRelease(this, mValue.pData);
                pObjectInterface = 0;
            }
        };

        class Movie;

        // src: PDB 1.10.155 (class FunctionHandler and its Params: the arguments of a call from the script)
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

namespace BSStringPool
{
    class Entry;
}

// src: PC_PDB_2019 0x141b41ca0, 0x141b41d40, 0x141b41e60, 0x141b41ed0, 0x141b41fe0; src: PDB 1.10.155 (its member)
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString();

    BSFixedString& operator=(const BSFixedString& arString);

    const char* QString() const;

    BSStringPool::Entry* pData;
};




struct HolotapeCallVisit;

// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: QSize, operator[], AddUninitialized, Add and the
// member template ForEach)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    // BSTArrayBase's QSize in the PDB, which the shared header does not declare
    unsigned int QSize() const { return size; }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), sizeof(T));
    }

    unsigned int Add(const T& arItem)
    {
        const unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff) new (&(*this)[uiIndex]) T(arItem);
        return uiIndex;
    }

    template <class TFunctor>
    BSContainer::ForEachResult ForEach(const TFunctor& arFunctor) const;

    // BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach over the closure of HolotapeMenu::Call's lambda (src: PDB 1.10.155): the
    // one instance this unit calls; the shared map has no name for it.
    BSContainer::ForEachResult ForEach(const HolotapeCallVisit& arFunctor) const;
};

// src: PDB 1.10.155 (members, the constructor); Play, Pause and Stop

class BSSoundHandle
{
public:
    BSSoundHandle() : iSoundID(0xffffffff), bAssumeSuccess(false), eState(0) {}

    // src: PC_PDB_2019 0x141ac8040
    bool Play();
    // BSSoundHandle::Pause (src: PDB 1.10.155): the shared map has no name at this address.
    bool Pause();
    // BSSoundHandle::Stop (src: PDB 1.10.155): the shared map has no name at this address.
    bool Stop();
    // src: PC_PDB_2019 0x141ac8360
    void SetOutputModel(const BSISoundOutputModel* apOutputModel);

    unsigned int iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;
};

// src: PDB 1.10.155 (the sound descriptor interface, its nested resolution data)
class BSISoundDescriptor
{
public:
    struct ExtraResolutionData;

    virtual ~BSISoundDescriptor();
};

// src: PDB 1.10.155 (bases)
class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor
{
};


// src: PC_PDB_2019 0x141aca5d0 (GetSoundHandle)
class BSAudioManager
{
public:
    // BSAudioManager::QInstance (src: PDB 1.10.155): the shared map has no name at this address.
    static BSAudioManager& QInstance();

    bool GetSoundHandle(BSSoundHandle& arHandle, const BSISoundDescriptor& arDescriptor, float afVolume, unsigned int auiFlags,
                        BSISoundDescriptor::ExtraResolutionData* apExtraData);
};

namespace BGSAudio
{
    // src: PC_PDB_2019 0x14082f700
    BGSSoundDescriptorForm* GetSoundDescriptor(const char* apName);
    // BGSAudio::QUIOutputModel (src: PDB 1.10.155): the shared map has no name at this address.
    const BGSSoundOutput* QUIOutputModel();
}

// src: PDB 1.10.155 (base, size)
class TESBoundObject : public TESForm
{
public:
    uint8_t unknown020[0x48];
};

// src: PDB 1.10.155 (base)
class BGSNote : public TESBoundObject
{
};

// src: PDB 1.10.155 (members, the copy constructor)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    unsigned int iBits;
};

// src: PDB 1.10.155 (base)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class TESObjectREFR;



// src: PDB 1.10.155 (class, referenced only by the stack data)
class ExtraDataList
{
};

// src: PDB 1.10.155 (member, the dereference)
template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 0x1401a5f80 (GetScratchItem); src: PDB 1.10.155 (members, the nested stack data class with its members)
class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        virtual ~Stack();

        unsigned int uiRefCount;
        uint8_t unknown00C[4];
        BSTSmartPointer<Stack> spNextStack;
        BSTSmartPointer<ExtraDataList> spExtra;
        unsigned int uiCount;
        unsigned short usFlags;
    };

    static BGSInventoryItem& GetScratchItem();

    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;
};

class ContainerItemExtra;


// The closure of TESObjectREFR::ForEachInventoryItem's lambda, named as the shared map names the game's lambda type for the
// ForEachContainerObject instance below (the PDB's lambda is local to ForEachInventoryItem); its call operator is declared only.
struct lambda_34c92a667274eb1602739241884cb969
{
    BGSInventoryItem& rScratchItem;
    const HolotapeCallVisit& arFunctor;

    BSContainer::ForEachResult operator()(ContainerObject* apContObj) const;
};

// src: PDB 1.10.155 (the member template ForEachContainerObject)
class TESContainer
{
public:
    template <class TFunctor>
    BSContainer::ForEachResult ForEachContainerObject(const TFunctor& arFunc);
};

// src: PDB 1.10.155 (members, the member template ForEach)
class BGSInventoryList
{
public:
    template <class TFunctor>
    void ForEach(const TFunctor& arFunctor) const
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> readLock(RWLock);
        DataA.ForEach(arFunctor);
    }

    uint8_t unknown000[0x58];
    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> DataA;  // 58
    float fCachedWeight;  // 70
    BSPointerHandle<TESObjectREFR> hOwner;  // 74
    mutable BSReadWriteLock RWLock;  // 78
};

// src: PDB 1.10.155 (bases, the member, HasContainer and the member template ForEachInventoryItem)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // TESObjectREFR::HasContainer (src: PDB 1.10.155): the shared map has no name at this address.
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
                BGSInventoryItem& rScratchItem = BGSInventoryItem::GetScratchItem();
                const lambda_34c92a667274eb1602739241884cb969 itemVisit = { rScratchItem, arFunctor };
                pContainer->ForEachContainerObject(itemVisit);
            }
        }
    }

    uint8_t unknown030[0xc8];
    BGSInventoryList* pInventoryList;  // f8
    uint8_t unknown100[0x10];
};

// src: PDB 1.10.155 (base, member)
class PlayerCharacter : public TESObjectREFR
{
public:
    uint8_t unknown110[0x930];
    BGSNote* pCurrHolotape;  // a40
};

namespace TESObjectREFR_Events
{
    // src: PC_PDB_2019 0x1404362d0
    void SendHolotapeChatter(const NiPointer<TESObjectREFR>& arspSpeaker, const NiPointer<TESObjectREFR>& arspTape,
                             unsigned int auiBaseID, unsigned short ausUniqueID, const char* apTopic, float afDelay);
}

// src: PC_PDB_2019 0x14125b4a0
class Console
{
public:
    static void ExecuteCommand(const char* apCommand);
};

namespace UIUtils
{
    // src: PC_PDB_2019 0x1412be320
    void PlayMenuSound(const char* apSoundName);
}

namespace MiscStatManager
{
    // src: PDB 1.10.155 (enumeration, the enumerator the code passes)
    enum MISC_STAT_TYPE
    {
        MST_MINIGAME = 7
    };

    // src: PC_PDB_2019 0x1401e1440
    bool QueryStat(const BSFixedString& arStatName, int& ariValue);
    // MiscStatManager::SetStat (src: PDB 1.10.155): the shared map has no name at this address.
    void SetStat(MISC_STAT_TYPE aeType, const BSFixedString& arStatName, const char* apDisplayName, int aiValue,
                       bool abSendEvent);
    // src: PC_PDB_2019 0x1401e13e0
    void SendStatUpdateEvent(const BSFixedString& arStatName);
}

// src: PDB 1.10.155 (members)
struct HolotapeSaveData
{
    BSFixedString strKey;
    BSFixedString strValue;
};

// src: PC_PDB_2019 0x140b81e30, 0x140b81e90; src: PDB 1.10.155 (the virtual destructor, member)
class HolotapeDataManager
{
public:
    virtual ~HolotapeDataManager();

    bool QueryHolotapeData(const BSFixedString& astrKey, BSFixedString& val);
    void SetHolotapeData(const BSFixedString& astrKey, BSFixedString& astrValue);

    uint8_t unknown008[0x8];
    BSTArray<HolotapeSaveData, BSTArrayHeapAllocator> HolotapesDataA;  // 10
};

// src: PDB 1.10.155 (enumeration DEFAULT_OBJECT: the enumerators the code passes)
enum DEFAULT_OBJECT
{
    DO_ACTION_PIPBOY_TAB = 0x82,
    DO_ACTION_PIPBOY_TAB_PREVIOUS = 0x83,
    DO_ACTION_PIPBOY_SELECT = 0x84
};

namespace ActionInput
{
    // src: PDB 1.10.155 (enumeration)
    enum ACTIONPRIORITY
    {
        AP_IMPERATIVE = 0,
        AP_QUEUE = 1,
        AP_TRY = 2
    };
}

// src: PC_PDB_2019 0x140f42fe0
class PlayerControls
{
public:
    bool DoAction(DEFAULT_OBJECT aeAction, ActionInput::ACTIONPRIORITY aePriority);
};

class ButtonEvent;
class UIMessage;
template <class T> class NiRect;
enum MENU_RENDER_CONTEXT
{
};
enum UI_MESSAGE_RESULTS
{
};


// src: PDB 1.10.155 (virtual slots 0 to 2; the size, 0x10)
class SWFToCodeFunctionHandler
{
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params& aParams);
    virtual void MapCodeObjectFunctions();

    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (bases, member, virtual slots 3 to 18)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual bool PassesRenderConditionText(MENU_RENDER_CONTEXT eContext, const BSFixedString& aText) const;
    virtual void SetIsTopButtonBar(bool abIsTop);
    virtual void OnMenuStackChanged(const BSFixedString& aTopMenuName, bool abPassesTopMenuTest);
    virtual void OnMenuDisplayStateChanged();
    virtual void OnAddedToMenuStack();
    virtual void OnRemovedFromMenuStack();
    virtual bool CanAdvanceMovie(bool abPauseMenuShowing) const;
    virtual bool CanHandleWhenDisabled(const ButtonEvent* apEvent);
    virtual bool OnButtonEventRelease(const BSFixedString& aEventName);
    virtual bool CacheShaderFXQuadsForRenderer_Impl();
    virtual void TransferCachedShaderFXQuadsForRenderer(const BSFixedString& aRendererName);
    virtual void SetViewportRect(const NiRect<float>& aViewportRect);

    Scaleform::GFx::Value MenuObj;  // 20
    uint8_t unknown040[0x30];
};

// src: PDB 1.10.155 (base, virtual slot 19; the size, 0xE0)
class GameMenuBase : public IMenu
{
private:
    virtual void unknown098();

public:
    uint8_t unknown070[0x70];
};

struct MenuOpenCloseEvent;


// src: PC_PDB_2019 0x140b828a0, 0x140b835d0, 0x140b83650; src: PDB 1.10.155 (bases, members, virtual slots 20 and 21)
class HolotapeMenu : public GameMenuBase, public BSTEventSink<MenuOpenCloseEvent>
{
public:
    virtual void ProcessCancel() = 0;
    virtual void ProcessChatterImpl(const Scaleform::GFx::FunctionHandler::Params& aParams) const;

    virtual void Call(const Scaleform::GFx::FunctionHandler::Params& params);

protected:
    void GetTextReplaceFormID(const char* apText, Scaleform::GFx::Value* apResult);
    void GetTextReplaceValue(const char* apText, Scaleform::GFx::Value* apResult);

public:
    BSTArray<BSSoundHandle, BSTArrayHeapAllocator> RegisteredSoundsA;  // e8
    bool bUseOwnCursor;
    bool bIsMinigame;
};

// a .data global with no name in the shared map: the player (pPlayer, src: PDB 1.10.155)
extern NiPointer<PlayerCharacter> pPlayer_2;

// The two singletons' instance pointers, each read at its use through its placeholder because the checker binds only
// placeholders: the zero-initialised function-local static pinstanceS of the singleton base's QInstancePtr, one per
// instance (src: PDB 1.10.155), which the game reads where the code calls QInstance().
extern HolotapeDataManager* BSTSingletonSDMBase_pinstanceS_HolotapeDataManager;  // HolotapeDataManager's pinstanceS (src: PDB 1.10.155)
extern PlayerControls* BSTSingletonSDMBase_pinstanceS_PlayerControls;       // PlayerControls's pinstanceS (src: PDB 1.10.155)

// src: PC_PDB_2019 0x140b81e30
// @f4-second-body 0x140b81e30
bool HolotapeDataManager::QueryHolotapeData(const BSFixedString& astrKey, BSFixedString& val)
{
    for (unsigned int uiIndex = 0; uiIndex < HolotapesDataA.QSize(); ++uiIndex)
    {
        if (HolotapesDataA[uiIndex].strKey.pData == astrKey.pData)
        {
            val = HolotapesDataA[uiIndex].strValue;
            return true;
        }
    }
    return false;
}

// src: PC_PDB_2019 0x140b828a0
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the
// checker binds only placeholders. The closure of HolotapeMenu::Call's lambda (its captures in the compiler's order and kind), at namespace scope. Its call operator is
// declared only: it runs only inside the declared-only ForEach instance (it reads the held tape's extra data and looks up
// the original reference's smart pointer), so it is not part of this function's bytes.
struct HolotapeCallVisit
{
    unsigned short& ustapeuniqueID;
    unsigned int& uitapebaseID;
    NiPointer<TESObjectREFR>& sptaperef;

    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const;
};

void HolotapeMenu::Call(const Scaleform::GFx::FunctionHandler::Params& params)
{
    switch ((int)params.pUserData)
    {
    case 0:  // run a console command
        if (params.ArgCount == 1 && params.pArgs[0].IsString())
            Console::ExecuteCommand(params.pArgs[0].GetString());
        break;

    case 1:  // the holotape's chatter
        if (params.ArgCount >= 1 && params.pArgs[0].IsString())
        {
            NiPointer<TESObjectREFR> sptaperef;
            unsigned int uitapebaseID = 0;
            unsigned short ustapeuniqueID = 0;
            if (pPlayer_2->pCurrHolotape)
            {
                const HolotapeCallVisit itemVisit = { ustapeuniqueID, uitapebaseID, sptaperef };
                pPlayer_2->ForEachInventoryItem(itemVisit, false);
            }

            if (params.ArgCount == 1)
            {
                TESObjectREFR_Events::SendHolotapeChatter(static_cast<TESObjectREFR*>(pPlayer_2), sptaperef, uitapebaseID,
                                                          ustapeuniqueID, params.pArgs[0].GetString(), 0.0f);
            }
            else if (params.ArgCount == 2 && params.pArgs[1].IsNumber())
            {
                TESObjectREFR_Events::SendHolotapeChatter(static_cast<TESObjectREFR*>(pPlayer_2), sptaperef, uitapebaseID,
                                                          ustapeuniqueID, params.pArgs[0].GetString(),
                                                          (float)params.pArgs[1].GetNumber());
            }
        }
        ProcessChatterImpl(params);
        break;

    case 2:  // cancel
        ProcessCancel();
        break;

    case 3:  // play a menu sound
        if (params.ArgCount == 1 && params.pArgs[0].IsString())
            UIUtils::PlayMenuSound(params.pArgs[0].GetString());
        break;

    case 4:  // register a sound
        if (params.ArgCount == 1 && params.pArgs[0].IsString())
        {
            BGSSoundDescriptorForm* pDescriptor = BGSAudio::GetSoundDescriptor(params.pArgs[0].GetString());
            if (pDescriptor)
            {
                BSSoundHandle sndHandle;
                BSAudioManager::QInstance().GetSoundHandle(sndHandle, *pDescriptor, 0.0f, 0, 0);
                sndHandle.SetOutputModel(BGSAudio::QUIOutputModel());
                RegisteredSoundsA.Add(sndHandle);
            }
        }
        break;

    case 5:  // play a registered sound
        if (params.ArgCount == 1 && params.pArgs[0].IsUInt() && params.pArgs[0].GetUInt() < RegisteredSoundsA.QSize())
            RegisteredSoundsA[params.pArgs[0].GetUInt()].Play();
        break;

    case 6:  // pause a registered sound
        if (params.ArgCount == 1 && params.pArgs[0].IsUInt() && params.pArgs[0].GetUInt() < RegisteredSoundsA.QSize())
            RegisteredSoundsA[params.pArgs[0].GetUInt()].Pause();
        break;

    case 7:  // stop a registered sound
        if (params.ArgCount == 1 && params.pArgs[0].IsUInt() && params.pArgs[0].GetUInt() < RegisteredSoundsA.QSize())
            RegisteredSoundsA[params.pArgs[0].GetUInt()].Stop();
        break;

    case 8:  // a text replacement's form ID
        if (params.ArgCount == 1 && params.pArgs[0].IsString())
            GetTextReplaceFormID(params.pArgs[0].GetString(), params.pRetVal);
        break;

    case 9:  // a text replacement's value
        if (params.ArgCount == 1 && params.pArgs[0].IsString())
            GetTextReplaceValue(params.pArgs[0].GetString(), params.pRetVal);
        break;

    case 10:  // send the stored high score to the movie
        if (params.ArgCount == 1 && params.pArgs[0].IsString())
        {
            int highscoreValue = 0;
            MiscStatManager::QueryStat(BSFixedString(params.pArgs[0].GetString()), highscoreValue);
            Scaleform::GFx::Value highscoreScaleformValue((unsigned long)highscoreValue);
            MenuObj.Invoke("SetHighscore", 0, &highscoreScaleformValue, 1);
        }
        break;

    case 11:  // store a new high score
        if (params.ArgCount == 2 && params.pArgs[0].IsString() && params.pArgs[1].IsInt())
        {
            const int iNewScore = params.pArgs[1].GetInt();
            int oldScore = 0;
            MiscStatManager::QueryStat(BSFixedString(params.pArgs[0].GetString()), oldScore);
            if (iNewScore > oldScore)
            {
                BSFixedString statID(params.pArgs[0].GetString());
                MiscStatManager::SetStat(MiscStatManager::MST_MINIGAME, statID, statID.QString(), iNewScore, true);
                MiscStatManager::SendStatUpdateEvent(statID);
            }
        }
        break;

    case 12:  // send the saved data to the movie
        if (params.ArgCount == 1 && params.pArgs[0].IsString())
        {
            BSFixedString saveDataValue;
            BSFixedString saveDataKey(params.pArgs[0].GetString());
            Scaleform::GFx::Value saveDataScaleformValue(
                BSTSingletonSDMBase_pinstanceS_HolotapeDataManager->QueryHolotapeData(saveDataKey, saveDataValue) ? saveDataValue.QString() : "");
            MenuObj.Invoke("SetSaveData", 0, &saveDataScaleformValue, 1);
        }
        break;

    case 13:  // save data
        if (params.ArgCount == 2 && params.pArgs[0].IsString() && params.pArgs[1].IsString())
        {
            BSFixedString saveDataKey(params.pArgs[0].GetString());
            BSFixedString saveDataValue(params.pArgs[1].GetString());
            BSTSingletonSDMBase_pinstanceS_HolotapeDataManager->SetHolotapeData(saveDataKey, saveDataValue);
        }
        break;

    case 14:
        BSTSingletonSDMBase_pinstanceS_PlayerControls->DoAction(DO_ACTION_PIPBOY_SELECT, ActionInput::AP_TRY);
        break;

    case 15:
        BSTSingletonSDMBase_pinstanceS_PlayerControls->DoAction(DO_ACTION_PIPBOY_TAB_PREVIOUS, ActionInput::AP_TRY);
        break;

    case 16:
        BSTSingletonSDMBase_pinstanceS_PlayerControls->DoAction(DO_ACTION_PIPBOY_TAB, ActionInput::AP_TRY);
        break;
    }
}
}   // namespace ns_HolotapeMenu_Call
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140b832b0  game/interface/menus/HolotapeMenu.cpp:507
namespace ns_HolotapeMenu_HandleEvent {
namespace Scaleform {
namespace GFx {
class Value {
public:
    Value(double number) : pObjectInterface(nullptr), Type(VT_Number) { mValue.number = number; }
    ~Value() {
        if (IsManagedValue()) {
            pObjectInterface->ObjectRelease(this, mValue.object);
            pObjectInterface = nullptr;
        }
        Type = VT_Undefined;
    }

    bool Invoke(const char* name, Value* result, const Value* args, uint64_t count) {
        return pObjectInterface->Invoke(mValue.object, result, name, args, count, IsDisplayObject());
    }

private:
    enum ValueType {
        VT_Undefined = 0,
        VT_Number = 5,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 1 << 6,
        VTC_TypeMask = 0x8f,
    };
    class ObjectInterface {
    public:
        void ObjectRelease(Value* value, void* object);
        bool Invoke(void* object, Value* result, const char* name, const Value* args, uint64_t count, bool displayObject);
    };

    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    union ValueUnion {
        void* object;
        double number;
    } mValue;
    uint64_t DataAux;
};

class FunctionHandler {
public:
    virtual ~FunctionHandler();

private:
    unsigned int refCount;
};
}
}

class InputEvent {
public:
    virtual ~InputEvent();
    void SetHandled() const { handled = kHandled; }

private:
    enum HandleState { kUnhandled, kContinueProcessing, kHandled };
    unsigned int eventType;
    unsigned int device;
    InputEvent* next;
    unsigned char dispatchData[12];
    mutable HandleState handled;
};

class ThumbstickEvent : public InputEvent {
public:
    enum THUMBSTICK_ID { kLeft = 0xb, kRight = 0xc };

private:
    const char* userEvent;

public:
    THUMBSTICK_ID thumbstick;
    bool directionAvailable;
    float x;
    float y;
};

class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
    virtual void HandleEvent(const ThumbstickEvent* event);

private:
    bool inputEventHandlingEnabled;
};

class IMenu : public Scaleform::GFx::FunctionHandler, public BSInputEventUser {
protected:
    Scaleform::GFx::Value menuObj;
};

class HolotapeMenu : public IMenu {
public:
    void HandleEvent(const ThumbstickEvent* event) override;
};

extern float appTimer_fRealTimeDelta;

// src: PC_PDB_2019 0x140b832b0
void HolotapeMenu::HandleEvent(const ThumbstickEvent* apEvent) {
    Scaleform::GFx::Value params[] = {apEvent->x, -apEvent->y, appTimer_fRealTimeDelta};
    menuObj.Invoke(apEvent->thumbstick == ThumbstickEvent::kLeft ? "OnLeftStickInput" : "OnRightStickInput", nullptr,
                   params, 3);
    apEvent->SetHandled();
}
}   // namespace ns_HolotapeMenu_HandleEvent

// @f4 0x140b83410  game/interface/menus/HolotapeMenu.cpp:520
namespace ns_HolotapeMenu_ProcessEvent {
// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};


// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* source) = 0;
};

// A pooled string: equal strings share one entry.  src: PC_PDB_2019 (BSFixedString)
class BSFixedString {
public:
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    const char* pData;
};

// Sent when a menu opens or closes.  src: PC_PDB_2019 (MenuOpenCloseEvent)
class MenuOpenCloseEvent {
public:
    BSFixedString MenuName;
    bool bOpening;
};

namespace InterfaceStrings {
const BSFixedString& QPauseMenu();
}

namespace Scaleform {
namespace GFx {
class Movie;

// The base of the Flash callback handlers.  src: PC_PDB_2019 Scaleform::GFx::FunctionHandler
class FunctionHandler {
public:
    virtual ~FunctionHandler();

    void* pRefCountImpl;
};

// A user-interface value.  src: PC_PDB_2019 Scaleform::GFx::Value; f4decomp_symbols.json (ObjectInterface members)
class Value {
public:
    class ObjectInterface {
    public:
        void ObjectRelease(Value* val, void* pobj);
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, size_t nargs, bool isdobj);
    };

    enum ValueType {
        VT_Boolean = 2,
        VT_DisplayObject = 10,
        VTC_TypeMask = 0x8f
    };

    Value(bool v) : pObjectInterface(nullptr), Type(VT_Boolean) { BValue = v; }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = 0;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return ((Type >> 6) & 1) != 0; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, pData);
        pObjectInterface = nullptr;
    }

    bool Invoke(const char* name, Value* presult, const Value* pargs, size_t nargs)
    {
        return pObjectInterface->Invoke(pData, presult, name, pargs, nargs, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    union {
        void* pData;
        bool BValue;
    };
    uint64_t DataAux;
};
}
}

class ButtonHintBar;
struct UIShaderFXInfo;

// A BSTArray of pointers on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
class Unknown_PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};



// The base of every menu.  src: PC_PDB_2019 IMenu (layout)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    Scaleform::GFx::Value MenuObj;
    Scaleform::GFx::Movie* pUIMovie;
    BSFixedString CustomRendererName;
    BSFixedString MenuName;
    uint32_t uiMenuFlags;
    uint32_t AdvanceWithoutRenderCount;
    bool bPassesTopMenuTest;
    bool bMenuCanBeVisible;
    bool bHasQuadsForCumstomRenderer;
    bool bHasDoneFirstAdvanceMovie;
    uint8_t ucDepthPriority;
    uint32_t eInputContext;
};


// An optional HUD mode.  src: PC_PDB_2019 BSTOptional<HUDModeType> (layout)
struct Unknown_HUDMode {
    double AlignedBuffer;
    bool hasValue;
};

// The base of the game's own menus.  src: PC_PDB_2019 GameMenuBase (layout)
class GameMenuBase : public IMenu {
public:
    Unknown_PointerArray ShaderFXObjectsA;
    std::unique_ptr<BSGFxShaderFXTarget> pFilterHolder;
    std::unique_ptr<ButtonHintBar> pButtonHintBar_mc;
    Unknown_PointerArray CachedColorFXInfosA;
    Unknown_PointerArray CachedBackgroundFXInfosA;
    BSReadWriteLock CachedQuadsLock;
    Unknown_HUDMode MenuHUDMode;
};

// The holotape menu.  src: PC_PDB_2019 HolotapeMenu (layout)
class HolotapeMenu : public GameMenuBase, public BSTEventSink<MenuOpenCloseEvent> {
public:
    virtual BSEventNotifyControl ProcessEvent(const MenuOpenCloseEvent& arEvent, BSTEventSource<MenuOpenCloseEvent>*);

    Unknown_PointerArray RegisteredSoundsA;
    bool bUseOwnCursor;
    bool bIsMinigame;
};

static_assert(sizeof(IMenu) == 112, "IMenu");
static_assert(sizeof(GameMenuBase) == 224, "GameMenuBase");
static_assert(sizeof(HolotapeMenu) == 264, "HolotapeMenu");

// Pauses or resumes a holotape minigame while the pause menu opens or closes.
// src: PC_PDB_2019 0x140b83410
BSEventNotifyControl HolotapeMenu::ProcessEvent(const MenuOpenCloseEvent& arEvent, BSTEventSource<MenuOpenCloseEvent>*)
{
    if (bIsMinigame && arEvent.MenuName == InterfaceStrings::QPauseMenu()) {
        Scaleform::GFx::Value bPauseVal(arEvent.bOpening);
        MenuObj.Invoke("Pause", nullptr, &bPauseVal, 1);
    }
    return BSEventNotify_Continue;
}
}   // namespace ns_HolotapeMenu_ProcessEvent

// @f4 0x140b83550  game/interface/menus/HolotapeMenu.cpp:413
namespace ns_HolotapeMenu_GetTextReplaceForm {

class BSFixedString
{
public:
    explicit BSFixedString(const char* text);
    ~BSFixedString();

    void* pData;
};

class ExtraTextDisplayData
{
public:
    const TESForm* GetTextPairValue(const BSFixedString& key) const;
};

class ExtraDataList
{
public:
    ExtraTextDisplayData* GetTextData() const;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy>
class BSTSmartPointer
{
public:
    T* operator->() const { return ptr; }
    T* ptr;
};

class TESObjectREFR
{
public:
    char pad00[0x100];
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
};


// Active terminal reference, retained until the terminal menu closes.
extern NiPointer<TESObjectREFR> TerminalMenuUtils_spTerminalRef;

class HolotapeMenu
{
protected:
    const TESForm* GetTextReplaceForm(const char* apStringKey);
};

// src: PC_PDB_2019 0x140b83550
const TESForm* HolotapeMenu::GetTextReplaceForm(const char* apStringKey)
{
    ExtraTextDisplayData* textData = TerminalMenuUtils_spTerminalRef ? TerminalMenuUtils_spTerminalRef->spExtraList->GetTextData() : nullptr;
    // Q14: Keep the result across the destruction of strKey.
    const TESForm* form = nullptr;
    if (textData) {
        BSFixedString strKey(apStringKey);
        form = textData->GetTextPairValue(strKey);
    }
    return form;
}
}   // namespace ns_HolotapeMenu_GetTextReplaceForm

// @f4 0x140b83650  game/interface/menus/HolotapeMenu.cpp:429
namespace ns_HolotapeMenu_GetTextReplaceValue {
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    const char* pData;
};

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
        void ObjectRelease(Value* pval, void* pdata);
    };

    enum ValueType : uint32_t
    {
        VT_Number = 5,
        VT_String = 6
    };

    union ValueUnion
    {
        double NValue;
        const char* pString;
        void* pData;
    };

    void SetNumber(float val)
    {
        if ((static_cast<uint8_t>(Type >> 6) & 1) != 0)
        {
            pObjectInterface->ObjectRelease(this, mValue.pData);
            pObjectInterface = nullptr;
        }
        Type = VT_Number;
        mValue.NValue = val;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};
}
}

class TESForm
{
public:
    virtual void VFunc00() const;
    virtual void GetFormComponentType() const;
    virtual void InitializeDataComponent() const;
    virtual void ClearDataComponent() const;
    virtual void InitComponent() const;
    virtual void VFunc05() const;
    virtual void VFunc06() const;
    virtual void InitializeData() const;
    virtual void ClearData() const;
    virtual void Load() const;
    virtual void LoadPartial() const;
    virtual void LoadEdit() const;
    virtual void CreateDuplicateForm() const;
    virtual void AddChange() const;
    virtual void RemoveChange() const;
    virtual void FindInFileFast() const;
    virtual void CheckSaveGame() const;
    virtual void SaveGame() const;
    virtual void LoadGame() const;
    virtual void InitLoadGame() const;
    virtual void FinishLoadGame() const;
    virtual void Revert() const;
    virtual void InitItemImpl() const;
    virtual void GetRevertFile() const;
    virtual void GetDescriptionOwnerFile() const;
    virtual void GetSavedFormType() const;
    virtual void GetFormDetailedString() const;
    virtual void GetKnown() const;
    virtual void GetRandomAnim() const;
    virtual void GetPlayable() const;
    virtual void IsHeadingMarker() const;
    virtual void IsHeadtrackMarker() const;
    virtual void GetDangerous() const;
    virtual void QHasCurrents() const;
    virtual void GetObstacle() const;
    virtual void QIsLODLandObject() const;
    virtual void GetOnLocalMap() const;
    virtual void GetMustUpdate() const;
    virtual void SetOnLocalMap() const;
    virtual void GetIgnoredBySandbox() const;
    virtual void SetDelete() const;
    virtual void SetAltered() const;
    virtual void SaveObjectBound() const;
    virtual void LoadObjectBound() const;
    virtual void SavePreviewTransform() const;
    virtual void LoadPreviewTransform() const;
    virtual void IsBoundObject() const;
    virtual void IsObject() const;
    virtual void IsMagicItem() const;
    virtual void IsWater() const;
    virtual void VFunc50() const;
    virtual void VFunc51() const;
    virtual void GetRefCount() const;
    virtual const char* GetTextReplaceString(const BSFixedString& arKey) const;

    uint8_t aPad08[0x12];
    uint8_t cFormType;
    uint8_t aPad1B[0x15];
};

class TESGlobal : public TESForm
{
public:
    float fValue;
};

class HolotapeMenu
{
protected:
    const TESForm* GetTextReplaceForm(const char* apStringKey);
    void GetTextReplaceValue(const char* apStringKey, Scaleform::GFx::Value* apReturnVal);
};

static inline void AssignValueString(Scaleform::GFx::Value* apVal, const char* apText)
{
    if ((static_cast<uint8_t>(apVal->Type >> 6) & 1) != 0)
    {
        apVal->pObjectInterface->ObjectRelease(apVal, apVal->mValue.pData);
        apVal->pObjectInterface = nullptr;
    }
    apVal->Type = Scaleform::GFx::Value::VT_String;
    apVal->mValue.pString = apText;
}

// src: PC_PDB_2019 0x140b83650
void HolotapeMenu::GetTextReplaceValue(const char* apStringKey, Scaleform::GFx::Value* apReturnVal)
{
    const TESForm* pForm = GetTextReplaceForm(apStringKey);
    if (pForm)
    {
        if (pForm->cFormType == 0x0B)
        {
            apReturnVal->SetNumber(static_cast<const TESGlobal*>(pForm)->fValue);
        }
        else
        {
            AssignValueString(apReturnVal, pForm->GetTextReplaceString(BSFixedString(apStringKey)));
        }
    }
}
}   // namespace ns_HolotapeMenu_GetTextReplaceValue

// @f4 0x140b83dd0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_HolotapeSaveData {
// BSTArray_ConstructItems_HolotapeSaveData: fills a run of slots of an array of string pairs with copies of one pair, building each copy in
// place. BSFixedString's copy constructor is bound by name; the pair and the array are private stand-ins in own
// words.

class BSFixedString  // src: symbol map
{
public:
    BSFixedString(const BSFixedString& other);

    const char* data;
};

struct HolotapeSaveData
{
    BSFixedString strKey;
    BSFixedString strValue;
};

struct StringPairArray
{
    void BSTArray_ConstructItems_HolotapeSaveData(uint32_t start, uint32_t count, const HolotapeSaveData& value);

    HolotapeSaveData* entries;
};

void StringPairArray::BSTArray_ConstructItems_HolotapeSaveData(uint32_t aiStartIndex, uint32_t aiCount, const HolotapeSaveData& aP0)
{
    HolotapeSaveData* slot = entries + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i)
        new (&slot[i]) HolotapeSaveData(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_HolotapeSaveData

// @f4 0x140b84050  shared/tesforms/world/TESObjectREFR.h:1031
struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void BSReadWriteLock_LockForRead(Lock* lock);
void BSReadWriteLock_UnlockRead(Lock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_ea6bc415(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_34c92a66(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR_ForEachInventoryItem_lambda_ea6bc415(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_ea6bc415(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = value;
            TESContainer_ForEachContainerObject_lambda_34c92a66(manager, &pair);
        }
    }
}

// @f4 0x140b84960  bsmenu/tmenufactory.h:49
extern __declspec(thread) uint32_t etMemContextS;

struct Allocator
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void* Allocate(int size, int align) throw();
};

extern Allocator* Scaleform_Memory_pGlobalHeap;
extern uint8_t TerminalHolotapeMenu_vftable_SWFToCodeFunctionHandler[];
extern uint8_t TerminalHolotapeMenu_vftable_BSInputEventUser[];
extern uint8_t TerminalHolotapeMenu_vftable[];

struct Object2
{
    void* m0;
    uint8_t pad8[0x8];
    void* m10;
    uint8_t pad18[0x28];
    void* m40;
    unsigned char m48;
    uint8_t pad49[0x97];
    void* me0;
};

extern "C" void HolotapeMenu_ctor(Object2*, void*) throw();
extern "C" void* InterfaceStrings_QTerminalMenu() throw();
extern "C" void BSFixedString_operator_assign(void*, void*) throw();
extern "C" void TESAudio_ActivateCategoryDucking(int) throw();
extern "C" void TerminalMenuUtils_PlayHolotapeMovie(void*) throw();

struct TLSGuard
{
    uint32_t old;
    TLSGuard(uint32_t v) throw() { old = etMemContextS; etMemContextS = v; }
    ~TLSGuard() throw() { etMemContextS = old; }
};

Object2* TMenuFactory_CreateMenu_TerminalHolotapeMenu(void* apArg1)
{
    TLSGuard guard(0x42);
    Object2* result = (Object2*)Scaleform_Memory_pGlobalHeap->Allocate(0x108, 0);
    if (result != 0)
    {
        HolotapeMenu_ctor(result, apArg1);
        result->m0 = TerminalHolotapeMenu_vftable_SWFToCodeFunctionHandler;
        result->m10 = TerminalHolotapeMenu_vftable_BSInputEventUser;
        result->me0 = TerminalHolotapeMenu_vftable;
        void* result3 = InterfaceStrings_QTerminalMenu();
        BSFixedString_operator_assign(&result->m48, result3);
        TESAudio_ActivateCategoryDucking(TESAudio::HOLOTAPE_PROGRAM);
        TerminalMenuUtils_PlayHolotapeMovie(result->m40);
    }
    return result;
}

// @f4 0x140b84a20  bscore/BSTArray.inl:1452
namespace ns_BSTArray_HolotapeSaveData_BSTArrayHeapAllocator_DestructItems {
struct BSFixedString { ~BSFixedString(); void* data; };
struct StringPair { BSFixedString key; BSFixedString value; };
struct StringPairArray { StringPair* data; void DestroyRange(uint32_t index, uint32_t count); };
void StringPairArray::DestroyRange(uint32_t aiStartIndex, uint32_t aiCount) { StringPair* p = data + aiStartIndex; for (uint32_t i = 0; i < aiCount; i++) p[i].~StringPair(); }
}   // namespace ns_BSTArray_HolotapeSaveData_BSTArrayHeapAllocator_DestructItems

// @f4 0x140b84b20  game/interface/menus/HolotapeMenu.cpp:595
namespace ns_TerminalHolotapeMenu_ProcessChatterImpl {
namespace Scaleform {
namespace GFx {

class ObjectInterface;

class Value
{
public:
    enum { VT_Number = 5 };

    bool IsNumber() const { return (type & 0x8f) == VT_Number; }
    bool IsManaged() const { return (type >> 6) & 1; }
    const char* GetString() const
    {
        return IsManaged() ? *(const char**)data.object : (const char*)data.object;
    }
    double GetNumber() const { return data.number; }

    ObjectInterface* pObjectInterface;
    unsigned int type;
    union
    {
        void* object;
        double number;
    } data;
    void* pad18;
};

class Movie;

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

enum UI_MESSAGE_TYPE { UI_MESSAGE_TYPE_TERMINAL = 12 };

class BSFixedString
{
public:
    BSFixedString(const char* str);
    ~BSFixedString();
    const char* data;
};

namespace InterfaceStrings
{
const BSFixedString& QTerminalMenu();
}

class BSUIMessageData
{
public:
    static void SendUIStringMessage(const BSFixedString& menuName, UI_MESSAGE_TYPE type, const BSFixedString& str);
    static void SendUIStringFloatMessage(const BSFixedString& menuName, UI_MESSAGE_TYPE type, const BSFixedString& str, float value);
};

class HolotapeMenu
{
public:
    virtual void v0();
    virtual void Call();
    virtual void MapCodeObjectFunctions();
    virtual void ProcessMessage();
    virtual void AdvanceMovie();
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual void PassesRenderConditionText();
    virtual void SetIsTopButtonBar();
    virtual void OnMenuStackChanged();
    virtual void OnMenuDisplayStateChanged();
    virtual void OnAddedToMenuStack();
    virtual void OnRemovedFromMenuStack();
    virtual void CanAdvanceMovie();
    virtual void CanHandleWhenDisabled();
    virtual void OnButtonEventRelease();
    virtual void CacheShaderFXQuadsForRenderer_Impl();
    virtual void TransferCachedShaderFXQuadsForRenderer();
    virtual void SetViewportRect();
    virtual void AppendShaderFXInfos();
    virtual void ProcessCancel();
    virtual void ProcessChatterImpl(const Scaleform::GFx::FunctionHandler::Params& arParams) const;
};

class TerminalHolotapeMenu : public HolotapeMenu
{
public:
    virtual void ProcessChatterImpl(const Scaleform::GFx::FunctionHandler::Params& arParams) const;
    char pad[0x108 - 8];
};

// src: PC_PDB_2019 0x140b84b20
void TerminalHolotapeMenu::ProcessChatterImpl(const Scaleform::GFx::FunctionHandler::Params& arParams) const
{
    if (arParams.ArgCount == 1)
    {
        BSUIMessageData::SendUIStringMessage(InterfaceStrings::QTerminalMenu(), UI_MESSAGE_TYPE_TERMINAL, BSFixedString(arParams.pArgs[0].GetString()));
    }
    else if (arParams.ArgCount == 2 && arParams.pArgs[1].IsNumber())
    {
        const char* name = arParams.pArgs[0].GetString();
        float value = (float)arParams.pArgs[1].GetNumber();
        BSUIMessageData::SendUIStringFloatMessage(InterfaceStrings::QTerminalMenu(), UI_MESSAGE_TYPE_TERMINAL, BSFixedString(name), value);
    }
}
}   // namespace ns_TerminalHolotapeMenu_ProcessChatterImpl
