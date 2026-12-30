// Functions of game/script/eventhandlers/BGSGameScriptAnimCallbackMgr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "Setting.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "BSTEventSink.h"
#include <new>
#include "BSTEventSource.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/ScrapHeap.h"

// @f4 0x1412c9fa0  game/script/eventhandlers/BGSGameScriptAnimCallbackMgr.cpp:496
namespace ns_GameScript_Internal_AnimationCallbacks_dtor {
class TESForm;
class BSAnimationGraphManager;

namespace GameScript { namespace Internal { class CallbackList; } }

enum BSEventNotifyControl { BSEventNotifyControl_Continue, BSEventNotifyControl_Stop };

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};


// Reference-counted object whose deleting destructor is the first virtual.
class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager();
    volatile long uiRefCount;
};

template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }
    operator T*() const { return pObject; }

    T* pObject;
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& eventName);
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl(bool flag);
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& manager) const;
};

class TESForm {
public:
    virtual void Unk00(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent();
    virtual void InitComponent(); virtual void Unk05(); virtual void Unk06(); virtual void InitializeData();
    virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit();
    virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast();
    virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown();
    virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker();
    virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject();
    virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound();
    virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject();
    virtual void IsMagicItem(); virtual void IsWater(); virtual void Unk32();
    virtual void* Unk33() const;

    uint8_t pad08[0x40];
};

class TESObjectREFR : public TESForm {
public:
    IAnimationGraphManagerHolder kAnimGraphHolder;
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);
void BSAnimationGraphManager_ForEachAnimationGraph_BSAnimationGraphEvent(BSAnimationGraphManager* manager, void* functor);
void BSTEventSource_BSAnimationGraphEvent_UnregisterSink(BSTEventSource<BSAnimationGraphEvent>* source, BSTEventSink<BSAnimationGraphEvent>* sink);
void BSTScatterTableKernel_NoOpFunctor_CallbackList(const BSFixedString& key, const BSTSmartPointer<GameScript::Internal::CallbackList>& value);
void BSTScatterTableBase_KillTable_CallbackList(void* table, void (&func)(const BSFixedString&, const BSTSmartPointer<GameScript::Internal::CallbackList>&), bool freeMemory);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSScrapArrayAllocator_Deallocate(void* allocator);


class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pAllocator(0), data(0), capacity(0) {}

    ScrapHeap* pAllocator;
    void* data;
    uint32_t capacity;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray() { BSTArrayBase_ctor(this); }
    ~BSScrapArray() { Free(); BSTArrayBase_dtor(this); }
    void Free()
    {
        if (data) {
            BSScrapArrayAllocator_Deallocate(this);
            size = 0;
        }
    }
    T* begin() { return size == 0 ? 0 : (T*)data; }
    T* end() { T* e = 0; if (size) e = (T*)data + size; return e; }
};

namespace AnimationSystemUtils {
    template <class Event>
    struct GetEventSourcePointersFunctor {
        GetEventSourcePointersFunctor(BSScrapArray<BSTEventSource<Event>*>& sources, bool flag) : rSources(sources), bFlag(flag) {}
        BSScrapArray<BSTEventSource<Event>*>& rSources;
        bool bFlag;
    };
}

class CallbackTable {
public:
    ~CallbackTable() { BSTScatterTableBase_KillTable_CallbackList(&uiPad08, BSTScatterTableKernel_NoOpFunctor_CallbackList, true); }

    uint64_t uiPad00;
    uint64_t uiPad08;
    uint8_t pad10[0x20];
};

namespace GameScript { namespace Internal {

class AnimationCallbacks : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted {
public:
    virtual ~AnimationCallbacks();
    virtual BSEventNotifyControl ProcessEvent(const BSAnimationGraphEvent& event, BSTEventSource<BSAnimationGraphEvent>* source);

    unsigned int uiFormID;
    CallbackTable kCallbackList;
};

// src: PC_PDB_2019 0x1412c9fa0
AnimationCallbacks::~AnimationCallbacks()
{
    BSScrapArray<BSTEventSource<BSAnimationGraphEvent>*> sourcesA;
    const unsigned int formID = uiFormID;
    sourcesA.Free();
    TESForm* form = TESForm_GetFormByNumericID(formID);
    if (form && form->Unk33()) {
        BSTSmartPointer<BSAnimationGraphManager> manager;
        static_cast<TESObjectREFR*>(form)->kAnimGraphHolder.GetAnimationGraphManagerImpl(manager);
        if (manager) {
            AnimationSystemUtils::GetEventSourcePointersFunctor<BSAnimationGraphEvent> functor(sourcesA, false);
            BSAnimationGraphManager_ForEachAnimationGraph_BSAnimationGraphEvent(manager, &functor);
        }
    }
    for (BSTEventSource<BSAnimationGraphEvent>* source : sourcesA) {
        if (source)
            BSTEventSource_BSAnimationGraphEvent_UnregisterSink(source, this);
    }
}

} }
}   // namespace ns_GameScript_Internal_AnimationCallbacks_dtor

// @f4 0x1412caf30  game/script/eventhandlers/BGSGameScriptAnimCallbackMgr.cpp:700
namespace ns_GameScript_AnimCallbackMgr_AddLatent_BGSGameScriptAnimCallbackMgr {
// The allocation context of this thread.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's allocation context for its scope.
struct Unknown_ContextScope {
    explicit Unknown_ContextScope(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~Unknown_ContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase, BSTArrayBase::~BSTArrayBase and
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator.  src: f4decomp_symbols.json
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// A BSTArray.  src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(this);
    }
    ~BSTArray()
    {
        if (this->data) {
            T* item = static_cast<T*>(this->data);
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~T();
                ++item;
            }
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), this->capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<T*>(this->data) + index) T(item);
        }
    }
};

namespace BSStringPool {
struct Entry;
}

// A pooled string.  src: PC_PDB_2019 (layout), f4decomp_symbols.json
class BSFixedString {
public:
    BSFixedString(const BSFixedString& arString);
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

namespace BSScript {
class IVirtualMachine;
}

namespace GameScript {

// Waits for animation events on behalf of scripts (fields not used here).  src: PC_PDB_2019
class AnimCallbackMgr {
public:
    // An animation event of a form.  src: PC_PDB_2019 (layout)
    struct AnimEvent {
        uint32_t uiFormID;
        BSFixedString sEventName;
    };

    bool AddLatent(const AnimEvent& akEvent, BSScript::IVirtualMachine* apVM, uint32_t auiStackID);
    bool AddLatent(const BSTArray<AnimEvent, BSTArrayHeapAllocator>& akEvents, BSScript::IVirtualMachine* apVM, uint32_t auiStackID);
};

// Waits for the one event.
// src: PC_PDB_2019 0x1412caf30
bool AnimCallbackMgr::AddLatent(const AnimEvent& akEvent, BSScript::IVirtualMachine* apVM, uint32_t auiStackID)
{
    Unknown_ContextScope scope(0x12);
    BSTArray<AnimEvent, BSTArrayHeapAllocator> kevents;
    kevents.Add(akEvent);
    return AddLatent(kevents, apVM, auiStackID);
}

}
}   // namespace ns_GameScript_AnimCallbackMgr_AddLatent_BGSGameScriptAnimCallbackMgr
