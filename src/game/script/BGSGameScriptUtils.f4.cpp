// Functions of game/script/BGSGameScriptUtils in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "NiPoint3.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include "hkPlanarPrelude.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include "BSHandleRefObject.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <string.h>
#include "BSScrapArray.h"
#include <stdlib.h>
#include "Setting.h"
#include <utility>
#include "shared/FixedLengthMemoryManagementPol.h"
#include "shared/VarType.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "NiAVObject.h"
#include "MemoryManager.h"
#include "types/BGSLocation.h"
#include "types/BGSStoryEvent.h"
#include "types/ScrapHeap.h"
#include "types/BGSStoryEventManager.h"
#include "types/BGSKeyword.h"

// @f4 0x141358f50  game/script/BGSGameScriptUtils.cpp:402
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_GameScript_LoadSuspendedScriptArray {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSStorageDefs
{
// src: PC_PDB_2019 (BSStorageDefs::ErrorCode; 0 is success)
enum ErrorCode
{
    kSuccess = 0
};
}

// src: PC_PDB_2019 (BSStorage, 32 bytes: vftable, BSIntrusiveRefCounted at +8, upStreamBuffer at +0x10,
// UseStreamBuffer at +0x18; the virtual order follows the engine's storage interface)
class BSStorage
{
public:
    virtual ~BSStorage();
    virtual unsigned __int64 GetSize() const;
    virtual unsigned __int64 GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(unsigned __int64 auiOffset, int aeSeekMode) const;
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiNumBytes, unsigned char* apBytes) const;

    // Reads one value; the target is written only on success.  src: reasoned name
    template <class T>
    BSStorageDefs::ErrorCode Read(T& arValue) const
    {
        T value;
        BSStorageDefs::ErrorCode eResult = Read(sizeof(T), reinterpret_cast<unsigned char*>(&value));
        if (eResult == BSStorageDefs::kSuccess)
            arValue = value;
        return eResult;
    }

    unsigned int uiRefCount;    // 0x08 (BSIntrusiveRefCounted)
    void* upStreamBuffer;       // 0x10 (std::unique_ptr<BSStorageDefs::StreamBuffer>)
    bool UseStreamBuffer;       // 0x18
};

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer over an intrusive count at +8)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pPtr(aRhs.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&pPtr->uiRefCount));
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(reinterpret_cast<long*>(&pObject->uiRefCount)) == 0)
            delete pObject;
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& aRhs)
    {
        if (pPtr != aRhs.pPtr)
        {
            T* pOld = pPtr;
            T* pNew = aRhs.pPtr;
            if (pNew)
                _InterlockedIncrement(reinterpret_cast<long*>(&pNew->uiRefCount));
            pPtr = pNew;
            if (pOld && _InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount)) == 0)
                delete pOld;
        }
        return *this;
    }

    T* pPtr;
};

namespace BSScript
{
// src: PC_PDB_2019 (BSScript::IVirtualMachine: BSIntrusiveRefCounted at +8)
class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();

    unsigned int uiRefCount;    // 0x08 (BSIntrusiveRefCounted)
};
}

// src: reasoned layout (GameVM, a BSTSingletonSDM: the virtual machine smart pointer at +0xb0)
class GameVM
{
public:
    static GameVM* GetSingleton();
    const BSTSmartPointer<BSScript::IVirtualMachine>& GetVM() const { return spVM; }

    char unk000[0xb0];
    BSTSmartPointer<BSScript::IVirtualMachine> spVM;    // 0xb0
};

extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;   // GameVM::pinstanceS (BSTSingletonSDM<GameVM>)

inline GameVM* GameVM::GetSingleton() { return BSTSingletonSDMBase_pinstanceS_GameVM; }

// src: PC_PDB_2019 (bscore/bstarray.h; Clear(bool) and the private DestructItems(unsigned int, unsigned int) are the
// map's BSTArray members, e.g. 0x1413517b0 and 0x140241c30, whose kept copies have this body)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory = true)   // src: reasoned parameter name
    {
        if (data)
        {
            DestructItems(0, size);
            if (abFreeMemory)
                Allocator::Deallocate();
            size = 0;
        }
    }

private:
    void DestructItems(unsigned int auiStart, unsigned int auiCount)
    {
        T* pItems = static_cast<T*>(data) + auiStart;
        for (unsigned int i = 0; i < auiCount; ++i)
            pItems[i].~T();
    }

public:
    unsigned int Add(const T& aItem)
    {
        unsigned int uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            new (&static_cast<T*>(data)[uiIndex]) T(aItem);
        return uiIndex;
    }
};

namespace GameScript
{
// src: reasoned layout (GameScript::SuspendedScript, 16 bytes: the stack id and the virtual machine that owns it;
// the map's SuspendedScript::Save 0x141358d40 is its counterpart)
struct SuspendedScript
{
    SuspendedScript() : uiStackID(0) { spVM = GameVM::GetSingleton()->GetVM(); }

    unsigned int uiStackID;                             // 0x00
    BSTSmartPointer<BSScript::IVirtualMachine> spVM;    // 0x08
};

bool LoadSuspendedScriptArray(const BSStorage& akStorage, BSTArray<SuspendedScript, BSTArrayHeapAllocator>& arkSuspendedScripts);
}

// src: PC_PDB_2019 0x141358f50
bool GameScript::LoadSuspendedScriptArray(const BSStorage& akStorage, BSTArray<SuspendedScript, BSTArrayHeapAllocator>& arkSuspendedScripts)
{
    arkSuspendedScripts.Clear();
    unsigned int uiCount = 0;
    bool bSuccess = akStorage.Read(uiCount) == BSStorageDefs::kSuccess;
    for (unsigned int i = 0; i < uiCount && bSuccess; ++i)
    {
        SuspendedScript kscript;
        bSuccess = akStorage.Read(kscript.uiStackID) == BSStorageDefs::kSuccess;
        if (bSuccess)
            arkSuspendedScripts.Add(kscript);
    }
    return bSuccess;
}
}   // namespace ns_GameScript_LoadSuspendedScriptArray
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141359590  game/script/BGSGameScriptUtils.cpp:632
namespace ns_GameScript_TranslateAndDispatchStoryEvent {
// An intrusive reference to a counted object.
template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer()
    {
        T* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }

    T* ptr;
};

template <class T>
class BSScrapArray;

void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, size_t alignment);

class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* buffer, uint32_t* initFence);
ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer;
    }
    ScrapHeap* GetThreadScrapHeap() { return MemoryManager_GetThreadScrapHeap(this); }
};

// The standard-library allocator over the calling thread's scrap heap.
template <class T>
class BSTThreadScrapSTLAllocator
{
public:
    BSTThreadScrapSTLAllocator() {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    template <class Other>
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<Other>&) {}
    ~BSTThreadScrapSTLAllocator() {}

    T* allocate(size_t count)
    {
        return static_cast<T*>(ScrapHeap_Allocate(MemoryManager::Instance().GetThreadScrapHeap(), count * sizeof(T), 8));
    }
};

typedef BSTThreadScrapSTLAllocator<void> ScrapAllocator;

// A story event as the story manager hands it out.
class BGSStoryEvent
{
public:
    uint32_t id;
    uint32_t index;
};

BGSStoryEventManager& BSTSingletonImplicit_BGSStoryEventManager_QInstance();

// The story event type indices, in the order the dispatcher tests them.
extern uint32_t BGSKillActorEvent_uiIndex;
extern uint32_t BGSAssualtActorEvent_uiIndex;
extern uint32_t BGSChangeLocationEvent_uiIndex;
extern uint32_t BGSClearLocationEvent_uiIndex;
extern uint32_t BGSScriptEvent_uiIndex;
extern uint32_t BGSDialogueEvent_uiIndex;
extern uint32_t BGSHelloEvent_uiIndex;
extern uint32_t BGSFavorEvent_uiIndex;
extern uint32_t BGSAddToPlayerInventoryEvent_uiIndex;
extern uint32_t BGSRemoveFromPlayerEvent_uiIndex;
extern uint32_t BGSCraftItemEvent_uiIndex;
extern uint32_t BGSPickLockEvent_uiIndex;
extern uint32_t BGSInfectionEvent_uiIndex;
extern uint32_t BGSCureEvent_uiIndex;
extern uint32_t BGSNewVoicePowerEvent_uiIndex;
extern uint32_t BGSDiscoverDeadBodyEvent_uiIndex;
extern uint32_t BGSIncreaseLevelEvent_uiIndex;
extern uint32_t BGSRelationshipChangeRankEvent_uiIndex;
extern uint32_t BGSIntimidateNPCEvent_uiIndex;
extern uint32_t BGSBribeNPCEvent_uiIndex;
extern uint32_t BGSFlatterNPCEvent_uiIndex;
extern uint32_t BGSPlayerGetsFavorEvent_uiIndex;
extern uint32_t BGSPayFine_uiIndex;
extern uint32_t BGSJailEvent_uiIndex;
extern uint32_t BGSServedTime_uiIndex;
extern uint32_t BGSEscapeJailEvent_uiIndex;
extern uint32_t BGSTrespassEvent_uiIndex;
extern uint32_t BGSCrimeGoldEvent_uiIndex;
extern uint32_t BGSArrestEvent_uiIndex;
extern uint32_t BGSCastMagicEvent_uiIndex;
extern uint32_t BGSOnActorAttachEvent_uiIndex;
extern uint32_t BGSLocationLoadedStoryEvent_uiIndex;
extern uint32_t BGSAttractionObject_uiIndex;
extern uint32_t BGSIronSights_uiIndex;
extern uint32_t BGSHackTerminal_uiIndex;
extern uint32_t BGSTriggerMineExplosionEvent_uiIndex;

// The script event names, one per story event type.
extern BSFixedString sOnStoryKillActorEventNameC;
extern BSFixedString sOnStoryAssaultActorEventNameC;
extern BSFixedString sOnStoryChangeLocationEventNameC;
extern BSFixedString sOnStoryClearLocationEventNameC;
extern BSFixedString sOnStoryScriptEventNameC;
extern BSFixedString sOnStoryDialogueEventNameC;
extern BSFixedString sOnStoryHelloEventNameC;
extern BSFixedString sOnStoryActivateActorEventNameC;
extern BSFixedString sOnStoryAddToPlayerEventNameC;
extern BSFixedString sOnStoryRemoveFromPlayerEventNameC;
extern BSFixedString sOnStoryCraftItemEventNameC;
extern BSFixedString sOnStoryPickLockEventNameC;
extern BSFixedString sStoryInfectionEventNameC;
extern BSFixedString sOnStoryCureEventNameC;
extern BSFixedString sOnStoryNewVoicePowerEventNameC;
extern BSFixedString sOnStoryDiscoverDeadBodyEventNameC;
extern BSFixedString sOnStoryIncreaseLevelEventNameC;
extern BSFixedString sOnStoryRelationshipChangeEventNameC;
extern BSFixedString sOnStoryIntimidateNPCEventNameC;
extern BSFixedString sOnStoryBribeNPCEventNameC;
extern BSFixedString sOnStoryFlatterNPCEventNameC;
extern BSFixedString sOnStoryPlayerGetsFavorEventNameC;
extern BSFixedString sOnStoryPayFineEventNameC;
extern BSFixedString sOnStoryJailEventNameC;
extern BSFixedString sOnStoryServedTimeEventNameC;
extern BSFixedString sOnStoryEscapeJailEventNameC;
extern BSFixedString sOnStoryTrespassEventNameC;
extern BSFixedString sOnStoryCrimeGoldEventNameC;
extern BSFixedString sOnStoryArrestEventNameC;
extern BSFixedString sOnStoryCastMagicEventNameC;
extern BSFixedString sOnStoryActorAttachEventNameC;
extern BSFixedString sOnStoryLocationLoadedEventNameC;
extern BSFixedString sOnStoryAttractionObjectEventNameC;
extern BSFixedString sOnStoryIronSightsEventNameC;
extern BSFixedString sOnStoryHackTerminalEventNameC;
extern BSFixedString sOnStoryMineExplosionEventNameC;

// The member ids of a story event's data, as two-character codes.
const uint32_t kF1 = 0x3146;
const uint32_t kK1 = 0x314b;
const uint32_t kL1 = 0x314c;
const uint32_t kL2 = 0x324c;
const uint32_t kR1 = 0x3152;
const uint32_t kR2 = 0x3252;
const uint32_t kV1 = 0x3156;
const uint32_t kV2 = 0x3256;

// The same ids as the objects the out-of-line constructors read them from.
extern const uint32_t str_R1;   // R1
extern const uint32_t str_R2;   // R2
extern const uint32_t str_L1;   // L1
extern const uint32_t str_V1;   // V1
extern const uint32_t str_V2;   // V2
extern const uint32_t str_F1;   // F1

// The stored callable of a function object.
template <class Result, class Argument>
class __declspec(novtable) FunctionImplBase
{
public:
    virtual FunctionImplBase* Copy(void* where) = 0;
    virtual FunctionImplBase* Move(void* where) = 0;
    virtual Result Call(Argument argument) = 0;
    virtual const void* TargetType() const = 0;
    virtual void DeleteThis(bool deallocate) = 0;
};

// A polymorphic function object: three pointers of local storage, then the callable.
template <class Result, class Argument>
class FunctionClass
{
public:
    typedef FunctionImplBase<Result, Argument> Impl;

    bool Local() const { return static_cast<const void*>(impl) == static_cast<const void*>(&space); }
    void Set(Impl* callable) { impl = callable; }
    void Tidy()
    {
        if (impl != 0)
        {
            impl->DeleteThis(!Local());
            impl = 0;
        }
    }

    union
    {
        void* pointers[3];
        char alias[3 * sizeof(void*)];
    } space;
    Impl* impl;
};

namespace BSScript
{
class Variable;
class Object;
class IVirtualMachine;

class IStackCallbackFunctor
{
public:
    virtual ~IStackCallbackFunctor();

    volatile long refCount;
};
}

typedef FunctionClass<bool, BSScrapArray<BSScript::Variable>&> ArgumentFunction;
typedef FunctionClass<bool, const BSTSmartPointer<BSScript::Object>&> FilterFunction;

void BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_dtor(ArgumentFunction* function);
void BSTThreadScrapFunction_dtor_bool_BSScript(FilterFunction* function);

namespace BSScript
{
class IVirtualMachine
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual void Unknown26();
    virtual void Unknown27();
    virtual void Unknown28();
    virtual void Unknown29();
    virtual void Unknown30();
    virtual void Unknown31();
    virtual void Unknown32();
    virtual void Unknown33();
    virtual void Unknown34();
    virtual void Unknown35();
    virtual void Unknown36();
    virtual void Unknown37();
    virtual void Unknown38();
    virtual void Unknown39();
    virtual void Unknown40();
    virtual void Unknown41();
    virtual void Unknown42();
    virtual void SendEvent(uint64_t handle, const BSFixedString& eventName, const ArgumentFunction& arguments, const FilterFunction& filter,
        const BSTSmartPointer<IStackCallbackFunctor>& callback);
};
}

namespace GameScript
{
namespace
{
// Looks up and keeps the index of one member of the event's data.
class StoryEventMemberIndex
{
public:
    StoryEventMemberIndex() {}
    StoryEventMemberIndex(const BGSStoryEvent& akEvent, const uint32_t* memberID)
    {
        const uint32_t eventIndex = akEvent.index;
        memberIndex = BSTSingletonImplicit_BGSStoryEventManager_QInstance().GetEventMemberIndex(eventIndex, *memberID);
    }
    StoryEventMemberIndex(const StoryEventMemberIndex& rhs) : memberIndex(rhs.memberIndex) {}

    uint32_t memberIndex;
};

class RefStoryEventArgConverter : public StoryEventMemberIndex
{
public:
    RefStoryEventArgConverter() {}
    RefStoryEventArgConverter(const BGSStoryEvent& akEvent, const uint32_t* memberID) : StoryEventMemberIndex(akEvent, memberID) {}
};

class LocationStoryEventArgConverter : public StoryEventMemberIndex
{
public:
    LocationStoryEventArgConverter() {}
    LocationStoryEventArgConverter(const BGSStoryEvent& akEvent, const uint32_t* memberID) : StoryEventMemberIndex(akEvent, memberID) {}
};

class FormStoryEventArgConverter : public StoryEventMemberIndex
{
public:
    FormStoryEventArgConverter() {}
    FormStoryEventArgConverter(const BGSStoryEvent& akEvent, const uint32_t* memberID) : StoryEventMemberIndex(akEvent, memberID) {}
};

class KeywordStoryEventArgConverter : public StoryEventMemberIndex
{
public:
    KeywordStoryEventArgConverter() {}
    KeywordStoryEventArgConverter(const BGSStoryEvent& akEvent, const uint32_t* memberID) : StoryEventMemberIndex(akEvent, memberID) {}
};

class UIntStoryEventArgConverter : public StoryEventMemberIndex
{
public:
    UIntStoryEventArgConverter() {}
    UIntStoryEventArgConverter(const BGSStoryEvent& akEvent, const uint32_t* memberID) : StoryEventMemberIndex(akEvent, memberID) {}
};

class BoolStoryEventArgConverter : public StoryEventMemberIndex
{
public:
    BoolStoryEventArgConverter() {}
    BoolStoryEventArgConverter(const BGSStoryEvent& akEvent, const uint32_t* memberID) : StoryEventMemberIndex(akEvent, memberID) {}
};

// Stands in for an argument the event does not have.
class EmptyStoryEventArgConverter
{
public:
    EmptyStoryEventArgConverter() {}
    EmptyStoryEventArgConverter(const BGSStoryEvent&, const uint32_t*) {}
};

template <class Converter>
struct ArgCount
{
    enum { kValue = 1 };
};
template <>
struct ArgCount<EmptyStoryEventArgConverter>
{
    enum { kValue = 0 };
};

// The script arguments of one story event: up to six converters, the event, the machine and the argument count.
template <class A, class B, class C, class D, class E, class F>
class StoryEventArguments
{
public:
    StoryEventArguments() {}
    StoryEventArguments(const BGSStoryEvent& akEvent, BSScript::IVirtualMachine& arVM, const uint32_t* member1, const uint32_t* member2, const uint32_t* member3,
        const uint32_t* member4, const uint32_t* member5, const uint32_t* member6) :
        argument1(akEvent, member1),
        argument2(akEvent, member2),
        argument3(akEvent, member3),
        argument4(akEvent, member4),
        argument5(akEvent, member5),
        argument6(akEvent, member6),
        event(&akEvent),
        vm(&arVM),
        argumentCount(ArgCount<A>::kValue + ArgCount<B>::kValue + ArgCount<C>::kValue + ArgCount<D>::kValue + ArgCount<E>::kValue + ArgCount<F>::kValue)
    {
    }

    A argument1;
    B argument2;
    C argument3;
    D argument4;
    E argument5;
    F argument6;
    const BGSStoryEvent* event;
    BSScript::IVirtualMachine* vm;
    uint32_t argumentCount;
};

typedef StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, LocationStoryEventArgConverter, UIntStoryEventArgConverter, UIntStoryEventArgConverter, EmptyStoryEventArgConverter> RefRefLocationUIntUIntArguments;
typedef StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, LocationStoryEventArgConverter, UIntStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter> RefRefLocationUIntArguments;
typedef StoryEventArguments<RefStoryEventArgConverter, LocationStoryEventArgConverter, LocationStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter> RefLocationLocationArguments;
typedef StoryEventArguments<LocationStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter> LocationArguments;
typedef StoryEventArguments<KeywordStoryEventArgConverter, LocationStoryEventArgConverter, RefStoryEventArgConverter, RefStoryEventArgConverter, UIntStoryEventArgConverter, UIntStoryEventArgConverter> KeywordLocationRefRefUIntUIntArguments;
typedef StoryEventArguments<LocationStoryEventArgConverter, RefStoryEventArgConverter, RefStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter> LocationRefRefArguments;
typedef StoryEventArguments<LocationStoryEventArgConverter, RefStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter> LocationRefArguments;
typedef StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, LocationStoryEventArgConverter, FormStoryEventArgConverter, UIntStoryEventArgConverter, EmptyStoryEventArgConverter> RefRefLocationFormUIntArguments;
typedef StoryEventArguments<RefStoryEventArgConverter, LocationStoryEventArgConverter, FormStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter> RefLocationFormArguments;
typedef StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter> RefRefArguments;
typedef StoryEventArguments<RefStoryEventArgConverter, FormStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter> RefFormArguments;
typedef StoryEventArguments<FormStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter> FormArguments;
typedef StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, LocationStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter> RefRefLocationArguments;
typedef StoryEventArguments<UIntStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter> UIntArguments;
typedef StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, UIntStoryEventArgConverter, UIntStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter> RefRefUIntUIntArguments;
typedef StoryEventArguments<RefStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter> RefArguments;
typedef StoryEventArguments<RefStoryEventArgConverter, UIntStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter> RefUIntArguments;
typedef StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, FormStoryEventArgConverter, UIntStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter> RefRefFormUIntArguments;
typedef StoryEventArguments<RefStoryEventArgConverter, FormStoryEventArgConverter, LocationStoryEventArgConverter, UIntStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter> RefFormLocationUIntArguments;
typedef StoryEventArguments<LocationStoryEventArgConverter, FormStoryEventArgConverter, UIntStoryEventArgConverter, UIntStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter> LocationFormUIntUIntArguments;
typedef StoryEventArguments<LocationStoryEventArgConverter, FormStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter> LocationFormArguments;
typedef StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, FormStoryEventArgConverter, UIntStoryEventArgConverter, UIntStoryEventArgConverter, EmptyStoryEventArgConverter> RefRefFormUIntUIntArguments;
typedef StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, LocationStoryEventArgConverter, FormStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter> RefRefLocationFormArguments;
typedef StoryEventArguments<RefStoryEventArgConverter, LocationStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter> RefLocationArguments;
typedef StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, LocationStoryEventArgConverter, BoolStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter> RefRefLocationBoolArguments;
typedef StoryEventArguments<RefStoryEventArgConverter, BoolStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter> RefBoolArguments;

// The heap-stored callable around one argument pack.
template <class Arguments>
struct ArgumentFunctionImpl
{
    typedef BSTThreadScrapSTLAllocator<ArgumentFunctionImpl> Allocator;

    ArgumentFunctionImpl(const void* table, Arguments& arguments, const Allocator& allocator) : vtable(table), callee(arguments), allocator(allocator) {}

    const void* vtable;
    Arguments callee;
    Allocator allocator;
};

extern const void* const std_Func_impl_vftable_LocationStoryEventArgConverter_EmptyStoryEventArgConverter;

// The out-of-line storage builders, one per argument pack.
void std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_11(ArgumentFunction* function, RefRefLocationUIntUIntArguments& arguments, ScrapAllocator allocator);
void std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_12(ArgumentFunction* function, RefRefLocationUIntArguments& arguments, ScrapAllocator allocator);
void std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_16(ArgumentFunction* function, RefLocationLocationArguments& arguments, ScrapAllocator allocator);
void std_Func_class_Do_alloc_KeywordStoryEventArgConverter(ArgumentFunction* function, KeywordLocationRefRefUIntUIntArguments& arguments, ScrapAllocator allocator);
void std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_3(ArgumentFunction* function, LocationRefRefArguments& arguments, ScrapAllocator allocator);

inline void DoAlloc(ArgumentFunction* function, RefRefLocationUIntUIntArguments& arguments, ScrapAllocator allocator) { std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_11(function, arguments, allocator); }
inline void DoAlloc(ArgumentFunction* function, RefRefLocationUIntArguments& arguments, ScrapAllocator allocator) { std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_12(function, arguments, allocator); }
inline void DoAlloc(ArgumentFunction* function, RefLocationLocationArguments& arguments, ScrapAllocator allocator) { std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_16(function, arguments, allocator); }
inline void DoAlloc(ArgumentFunction* function, KeywordLocationRefRefUIntUIntArguments& arguments, ScrapAllocator allocator) { std_Func_class_Do_alloc_KeywordStoryEventArgConverter(function, arguments, allocator); }
inline void DoAlloc(ArgumentFunction* function, LocationRefRefArguments& arguments, ScrapAllocator allocator) { std_Func_class_Do_alloc_bool_BSScrapArray_BSScript_BGSGameScriptUtils_3(function, arguments, allocator); }
inline void DoAlloc(ArgumentFunction* function, LocationArguments& arguments, ScrapAllocator allocator)
{
    typedef ArgumentFunctionImpl<LocationArguments> Impl;
    Impl::Allocator implAllocator = allocator;
    void* storage = implAllocator.allocate(1);
    function->Set(reinterpret_cast<ArgumentFunction::Impl*>(::new (storage) Impl(&std_Func_impl_vftable_LocationStoryEventArgConverter_EmptyStoryEventArgConverter, arguments, allocator)));
}

// The out-of-line constructors.
ArgumentFunction* BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_4(ArgumentFunction* function, const LocationRefArguments& arguments);
RefRefLocationFormUIntArguments* GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_5(RefRefLocationFormUIntArguments* arguments, const BGSStoryEvent& akEvent, BSScript::IVirtualMachine& arVM, const uint32_t* member1,
    const uint32_t* member2, const uint32_t* member3, const uint32_t* member4, const uint32_t* member5, const uint32_t* member6);
ArgumentFunction* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_13(ArgumentFunction* function, const RefRefLocationFormUIntArguments& arguments);
RefLocationFormArguments* GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_11(RefLocationFormArguments* arguments, const BGSStoryEvent& akEvent, BSScript::IVirtualMachine& arVM, const uint32_t* member1,
    const uint32_t* member2, const uint32_t* member3, const uint32_t* member4, const uint32_t* member5, const uint32_t* member6);
ArgumentFunction* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_23(ArgumentFunction* function, const RefLocationFormArguments& arguments);
RefRefArguments* GameScript_StoryEventArguments_ctor_RefStoryEventArgConverter_BGSGameScriptUtils(RefRefArguments* arguments, const BGSStoryEvent& akEvent, BSScript::IVirtualMachine& arVM, const uint32_t* member1,
    const uint32_t* member2, const uint32_t* member3, const uint32_t* member4, const uint32_t* member5, const uint32_t* member6);
ArgumentFunction* BSCore_CreateThreadScrapFunction_RefStoryEventArgConverter_EmptyStoryEventArgConverter(ArgumentFunction* function, const RefRefArguments& arguments);
RefFormArguments* GameScript_StoryEventArguments_ctor_RefStoryEventArgConverter_FormStoryEventArgConverter(RefFormArguments* arguments, const BGSStoryEvent& akEvent, BSScript::IVirtualMachine& arVM, const uint32_t* member1,
    const uint32_t* member2, const uint32_t* member3, const uint32_t* member4, const uint32_t* member5, const uint32_t* member6);
ArgumentFunction* BSCore_CreateThreadScrapFunction_RefStoryEventArgConverter_FormStoryEventArgConverter(ArgumentFunction* function, const RefFormArguments& arguments);
ArgumentFunction* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils(ArgumentFunction* function, const FormArguments& arguments);
RefRefLocationArguments* GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_3(RefRefLocationArguments* arguments, const BGSStoryEvent& akEvent, BSScript::IVirtualMachine& arVM, const uint32_t* member1,
    const uint32_t* member2, const uint32_t* member3, const uint32_t* member4, const uint32_t* member5, const uint32_t* member6);
ArgumentFunction* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_11(ArgumentFunction* function, const RefRefLocationArguments& arguments);
ArgumentFunction* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_25(ArgumentFunction* function, const UIntArguments& arguments);
RefRefUIntUIntArguments* GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_8(RefRefUIntUIntArguments* arguments, const BGSStoryEvent& akEvent, BSScript::IVirtualMachine& arVM, const uint32_t* member1,
    const uint32_t* member2, const uint32_t* member3, const uint32_t* member4, const uint32_t* member5, const uint32_t* member6);
ArgumentFunction* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_16(ArgumentFunction* function, const RefRefUIntUIntArguments& arguments);
ArgumentFunction* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_18(ArgumentFunction* function, const RefArguments& arguments);
RefUIntArguments* GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_12(RefUIntArguments* arguments, const BGSStoryEvent& akEvent, BSScript::IVirtualMachine& arVM, const uint32_t* member1,
    const uint32_t* member2, const uint32_t* member3, const uint32_t* member4, const uint32_t* member5, const uint32_t* member6);
ArgumentFunction* BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_17(ArgumentFunction* function, const RefUIntArguments& arguments);
RefRefFormUIntArguments* GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_2(RefRefFormUIntArguments* arguments, const BGSStoryEvent& akEvent, BSScript::IVirtualMachine& arVM, const uint32_t* member1,
    const uint32_t* member2, const uint32_t* member3, const uint32_t* member4, const uint32_t* member5, const uint32_t* member6);
ArgumentFunction* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_9(ArgumentFunction* function, const RefRefFormUIntArguments& arguments);
RefFormLocationUIntArguments* GameScript_StoryEventArguments_ctor_RefStoryEventArgConverter_FormStoryEventArgConverter_LocationStoryEventArgConverter(RefFormLocationUIntArguments* arguments, const BGSStoryEvent& akEvent, BSScript::IVirtualMachine& arVM, const uint32_t* member1,
    const uint32_t* member2, const uint32_t* member3, const uint32_t* member4, const uint32_t* member5, const uint32_t* member6);
ArgumentFunction* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_20(ArgumentFunction* function, const RefFormLocationUIntArguments& arguments);
LocationFormUIntUIntArguments* GameScript_StoryEventArguments_ctor_LocationStoryEventArgConverter_FormStoryEventArgConverter_UIntStoryEventArgConverter(LocationFormUIntUIntArguments* arguments, const BGSStoryEvent& akEvent, BSScript::IVirtualMachine& arVM, const uint32_t* member1,
    const uint32_t* member2, const uint32_t* member3, const uint32_t* member4, const uint32_t* member5, const uint32_t* member6);
ArgumentFunction* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_4(ArgumentFunction* function, const LocationFormUIntUIntArguments& arguments);
LocationFormArguments* GameScript_StoryEventArguments_ctor_LocationStoryEventArgConverter_FormStoryEventArgConverter_BGSGameScriptUtils(LocationFormArguments* arguments, const BGSStoryEvent& akEvent, BSScript::IVirtualMachine& arVM, const uint32_t* member1,
    const uint32_t* member2, const uint32_t* member3, const uint32_t* member4, const uint32_t* member5, const uint32_t* member6);
ArgumentFunction* BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils(ArgumentFunction* function, const LocationFormArguments& arguments);
RefRefLocationUIntArguments* GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_7(RefRefLocationUIntArguments* arguments, const BGSStoryEvent& akEvent, BSScript::IVirtualMachine& arVM, const uint32_t* member1,
    const uint32_t* member2, const uint32_t* member3, const uint32_t* member4, const uint32_t* member5, const uint32_t* member6);
ArgumentFunction* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_15(ArgumentFunction* function, const RefRefLocationUIntArguments& arguments);
RefRefFormUIntUIntArguments* GameScript_StoryEventArguments_ctor_BGSGameScriptUtils(RefRefFormUIntUIntArguments* arguments, const BGSStoryEvent& akEvent, BSScript::IVirtualMachine& arVM, const uint32_t* member1,
    const uint32_t* member2, const uint32_t* member3, const uint32_t* member4, const uint32_t* member5, const uint32_t* member6);
ArgumentFunction* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_8(ArgumentFunction* function, const RefRefFormUIntUIntArguments& arguments);
RefRefLocationFormArguments* GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_4(RefRefLocationFormArguments* arguments, const BGSStoryEvent& akEvent, BSScript::IVirtualMachine& arVM, const uint32_t* member1,
    const uint32_t* member2, const uint32_t* member3, const uint32_t* member4, const uint32_t* member5, const uint32_t* member6);
ArgumentFunction* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_12(ArgumentFunction* function, const RefRefLocationFormArguments& arguments);
RefLocationArguments* GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_10(RefLocationArguments* arguments, const BGSStoryEvent& akEvent, BSScript::IVirtualMachine& arVM, const uint32_t* member1,
    const uint32_t* member2, const uint32_t* member3, const uint32_t* member4, const uint32_t* member5, const uint32_t* member6);
ArgumentFunction* BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_15(ArgumentFunction* function, const RefLocationArguments& arguments);
ArgumentFunction* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_2(ArgumentFunction* function, const LocationArguments& arguments);
RefRefLocationBoolArguments* GameScript_StoryEventArguments_ctor_LocationStoryEventArgConverter_BoolStoryEventArgConverter(RefRefLocationBoolArguments* arguments, const BGSStoryEvent& akEvent, BSScript::IVirtualMachine& arVM, const uint32_t* member1,
    const uint32_t* member2, const uint32_t* member3, const uint32_t* member4, const uint32_t* member5, const uint32_t* member6);
ArgumentFunction* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_10(ArgumentFunction* function, const RefRefLocationBoolArguments& arguments);
RefBoolArguments* GameScript_StoryEventArguments_ctor_RefStoryEventArgConverter_BoolStoryEventArgConverter(RefBoolArguments* arguments, const BGSStoryEvent& akEvent, BSScript::IVirtualMachine& arVM, const uint32_t* member1,
    const uint32_t* member2, const uint32_t* member3, const uint32_t* member4, const uint32_t* member5, const uint32_t* member6);
ArgumentFunction* BSCore_CreateThreadScrapFunction_RefStoryEventArgConverter_BoolStoryEventArgConverter(ArgumentFunction* function, const RefBoolArguments& arguments);

// A function object built in place from an argument pack.
class InlineArgumentFunction : public ArgumentFunction
{
public:
    template <class Arguments>
    InlineArgumentFunction(const Arguments& arguments)
    {
        Construct(arguments, ScrapAllocator());
    }
    template <class Arguments>
    void Construct(Arguments arguments, const ScrapAllocator& allocator)
    {
        ResetAlloc(arguments, allocator);
    }
    ~InlineArgumentFunction() { Tidy(); }

    template <class Arguments>
    void ResetAlloc(Arguments& arguments, ScrapAllocator allocator)
    {
        DoAlloc(this, arguments, allocator);
    }
};

// A function object whose constructor and destructor are the game's out-of-line ones.
class CalledArgumentFunction : public ArgumentFunction
{
public:
    template <class Arguments>
    CalledArgumentFunction(ArgumentFunction* (*construct)(ArgumentFunction*, const Arguments&), const Arguments& arguments)
    {
        construct(this, arguments);
    }
    ~CalledArgumentFunction() { BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_dtor(this); }
};

// An empty filter: every object receives the event.
class InlineFilterFunction : public FilterFunction
{
public:
    InlineFilterFunction() { Set(0); }
    ~InlineFilterFunction() { Tidy(); }
};

class CalledFilterFunction : public FilterFunction
{
public:
    CalledFilterFunction() { Set(0); }
    ~CalledFilterFunction() { BSTThreadScrapFunction_dtor_bool_BSScript(this); }
};

// Sends one event with no completion callback.
inline void SendStoryEvent(BSScript::IVirtualMachine& arVM, uint64_t ahTargetObj, const BSFixedString& eventName, const ArgumentFunction& arguments,
    const FilterFunction& filter)
{
    BSTSmartPointer<BSScript::IStackCallbackFunctor> callback;
    arVM.SendEvent(ahTargetObj, eventName, arguments, filter, callback);
}
}

// src: PC_PDB_2019 0x141359590
void TranslateAndDispatchStoryEvent(uint64_t ahTargetObj, const BGSStoryEvent& akEvent, BSScript::IVirtualMachine& arVM)
{
    if (akEvent.index == BGSKillActorEvent_uiIndex)
    {
        // kill actor
        SendStoryEvent(arVM, ahTargetObj, sOnStoryKillActorEventNameC, InlineArgumentFunction(RefRefLocationUIntUIntArguments(akEvent, arVM, &kR1, &kR2, &kL1, &kV1, &kV2, 0)), InlineFilterFunction());
    }
    else if (akEvent.index == BGSAssualtActorEvent_uiIndex)
    {
        // assault actor
        SendStoryEvent(arVM, ahTargetObj, sOnStoryAssaultActorEventNameC, InlineArgumentFunction(RefRefLocationUIntArguments(akEvent, arVM, &kR1, &kR2, &kL1, &kV1, 0, 0)), InlineFilterFunction());
    }
    else if (akEvent.index == BGSChangeLocationEvent_uiIndex)
    {
        // change location
        SendStoryEvent(arVM, ahTargetObj, sOnStoryChangeLocationEventNameC, InlineArgumentFunction(RefLocationLocationArguments(akEvent, arVM, &kR1, &kL1, &kL2, 0, 0, 0)), InlineFilterFunction());
    }
    else if (akEvent.index == BGSClearLocationEvent_uiIndex)
    {
        // clear location
        SendStoryEvent(arVM, ahTargetObj, sOnStoryClearLocationEventNameC, InlineArgumentFunction(LocationArguments(akEvent, arVM, &kL1, 0, 0, 0, 0, 0)), InlineFilterFunction());
    }
    else if (akEvent.index == BGSScriptEvent_uiIndex)
    {
        // script
        SendStoryEvent(arVM, ahTargetObj, sOnStoryScriptEventNameC, InlineArgumentFunction(KeywordLocationRefRefUIntUIntArguments(akEvent, arVM, &kK1, &kL1, &kR1, &kR2, &kV1, &kV2)), InlineFilterFunction());
    }
    else if (akEvent.index == BGSDialogueEvent_uiIndex)
    {
        // dialogue
        SendStoryEvent(arVM, ahTargetObj, sOnStoryDialogueEventNameC, InlineArgumentFunction(LocationRefRefArguments(akEvent, arVM, &kL1, &kR1, &kR2, 0, 0, 0)), InlineFilterFunction());
    }
    else if (akEvent.index == BGSHelloEvent_uiIndex)
    {
        // hello
        SendStoryEvent(arVM, ahTargetObj, sOnStoryHelloEventNameC, InlineArgumentFunction(LocationRefRefArguments(akEvent, arVM, &kL1, &kR1, &kR2, 0, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == BGSFavorEvent_uiIndex)
    {
        // activate actor
        SendStoryEvent(arVM, ahTargetObj, sOnStoryActivateActorEventNameC, CalledArgumentFunction(BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_4, LocationRefArguments(akEvent, arVM, &kL1, &kR1, 0, 0, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == BGSAddToPlayerInventoryEvent_uiIndex)
    {
        // add to player
        RefRefLocationFormUIntArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, sOnStoryAddToPlayerEventNameC,
            CalledArgumentFunction(BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_13, *GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_5(&arguments, akEvent, arVM, &str_R1, &str_R2, &str_L1, &str_F1, &str_V1, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == BGSRemoveFromPlayerEvent_uiIndex)
    {
        // remove from player
        RefRefLocationFormUIntArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, sOnStoryRemoveFromPlayerEventNameC,
            CalledArgumentFunction(BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_13, *GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_5(&arguments, akEvent, arVM, &str_R1, &str_R2, &str_L1, &str_F1, &str_V1, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == BGSCraftItemEvent_uiIndex)
    {
        // craft item
        RefLocationFormArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, sOnStoryCraftItemEventNameC,
            CalledArgumentFunction(BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_23, *GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_11(&arguments, akEvent, arVM, &str_R1, &str_L1, &str_F1, 0, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == BGSPickLockEvent_uiIndex)
    {
        // pick lock
        RefRefArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, sOnStoryPickLockEventNameC,
            CalledArgumentFunction(BSCore_CreateThreadScrapFunction_RefStoryEventArgConverter_EmptyStoryEventArgConverter, *GameScript_StoryEventArguments_ctor_RefStoryEventArgConverter_BGSGameScriptUtils(&arguments, akEvent, arVM, &str_R1, &str_R2, 0, 0, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == BGSInfectionEvent_uiIndex)
    {
        // infection
        RefFormArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, sStoryInfectionEventNameC,
            CalledArgumentFunction(BSCore_CreateThreadScrapFunction_RefStoryEventArgConverter_FormStoryEventArgConverter, *GameScript_StoryEventArguments_ctor_RefStoryEventArgConverter_FormStoryEventArgConverter(&arguments, akEvent, arVM, &str_R1, &str_F1, 0, 0, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == BGSCureEvent_uiIndex)
    {
        // cure
        SendStoryEvent(arVM, ahTargetObj, sOnStoryCureEventNameC, CalledArgumentFunction(BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils, FormArguments(akEvent, arVM, &kF1, 0, 0, 0, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == BGSNewVoicePowerEvent_uiIndex)
    {
        // new voice power
        RefFormArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, sOnStoryNewVoicePowerEventNameC,
            CalledArgumentFunction(BSCore_CreateThreadScrapFunction_RefStoryEventArgConverter_FormStoryEventArgConverter, *GameScript_StoryEventArguments_ctor_RefStoryEventArgConverter_FormStoryEventArgConverter(&arguments, akEvent, arVM, &str_R1, &str_F1, 0, 0, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == BGSDiscoverDeadBodyEvent_uiIndex)
    {
        // discover dead body
        RefRefLocationArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, sOnStoryDiscoverDeadBodyEventNameC,
            CalledArgumentFunction(BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_11, *GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_3(&arguments, akEvent, arVM, &str_R1, &str_R2, &str_L1, 0, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == BGSIncreaseLevelEvent_uiIndex)
    {
        // increase level
        SendStoryEvent(arVM, ahTargetObj, sOnStoryIncreaseLevelEventNameC, CalledArgumentFunction(BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_25, UIntArguments(akEvent, arVM, &kV1, 0, 0, 0, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == BGSRelationshipChangeRankEvent_uiIndex)
    {
        // relationship change
        RefRefUIntUIntArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, sOnStoryRelationshipChangeEventNameC,
            CalledArgumentFunction(BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_16, *GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_8(&arguments, akEvent, arVM, &str_R1, &str_R2, &str_V1, &str_V2, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == BGSIntimidateNPCEvent_uiIndex)
    {
        // intimidate
        SendStoryEvent(arVM, ahTargetObj, sOnStoryIntimidateNPCEventNameC, CalledArgumentFunction(BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_18, RefArguments(akEvent, arVM, &kR1, 0, 0, 0, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == BGSBribeNPCEvent_uiIndex)
    {
        // bribe
        RefUIntArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, sOnStoryBribeNPCEventNameC,
            CalledArgumentFunction(BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_17, *GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_12(&arguments, akEvent, arVM, &str_R1, &str_V1, 0, 0, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == BGSFlatterNPCEvent_uiIndex)
    {
        // flatter
        SendStoryEvent(arVM, ahTargetObj, sOnStoryFlatterNPCEventNameC, CalledArgumentFunction(BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_18, RefArguments(akEvent, arVM, &kR1, 0, 0, 0, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == BGSPlayerGetsFavorEvent_uiIndex)
    {
        // player gets favor
        SendStoryEvent(arVM, ahTargetObj, sOnStoryPlayerGetsFavorEventNameC, CalledArgumentFunction(BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_18, RefArguments(akEvent, arVM, &kR1, 0, 0, 0, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == BGSPayFine_uiIndex)
    {
        // pay fine
        RefRefFormUIntArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, sOnStoryPayFineEventNameC,
            CalledArgumentFunction(BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_9, *GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_2(&arguments, akEvent, arVM, &str_R1, &str_R2, &str_F1, &str_V1, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == BGSJailEvent_uiIndex)
    {
        // jail
        RefFormLocationUIntArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, sOnStoryJailEventNameC,
            CalledArgumentFunction(BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_20, *GameScript_StoryEventArguments_ctor_RefStoryEventArgConverter_FormStoryEventArgConverter_LocationStoryEventArgConverter(&arguments, akEvent, arVM, &str_R1, &str_F1, &str_L1, &str_V1, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == BGSServedTime_uiIndex)
    {
        // served time
        LocationFormUIntUIntArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, sOnStoryServedTimeEventNameC,
            CalledArgumentFunction(BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_4, *GameScript_StoryEventArguments_ctor_LocationStoryEventArgConverter_FormStoryEventArgConverter_UIntStoryEventArgConverter(&arguments, akEvent, arVM, &str_L1, &str_F1, &str_V1, &str_V2, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == BGSEscapeJailEvent_uiIndex)
    {
        // escape jail
        LocationFormArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, sOnStoryEscapeJailEventNameC,
            CalledArgumentFunction(BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils, *GameScript_StoryEventArguments_ctor_LocationStoryEventArgConverter_FormStoryEventArgConverter_BGSGameScriptUtils(&arguments, akEvent, arVM, &str_L1, &str_F1, 0, 0, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == BGSTrespassEvent_uiIndex)
    {
        // trespass
        RefRefLocationUIntArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, sOnStoryTrespassEventNameC,
            CalledArgumentFunction(BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_15, *GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_7(&arguments, akEvent, arVM, &str_R1, &str_R2, &str_L1, &str_V1, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == BGSCrimeGoldEvent_uiIndex)
    {
        // crime gold
        RefRefFormUIntUIntArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, sOnStoryCrimeGoldEventNameC,
            CalledArgumentFunction(BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_8, *GameScript_StoryEventArguments_ctor_BGSGameScriptUtils(&arguments, akEvent, arVM, &str_R1, &str_R2, &str_F1, &str_V1, &str_V2, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == BGSArrestEvent_uiIndex)
    {
        // arrest
        RefRefLocationUIntArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, sOnStoryArrestEventNameC,
            CalledArgumentFunction(BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_15, *GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_7(&arguments, akEvent, arVM, &str_R1, &str_R2, &str_L1, &str_V1, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == BGSCastMagicEvent_uiIndex)
    {
        // cast magic
        RefRefLocationFormArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, sOnStoryCastMagicEventNameC,
            CalledArgumentFunction(BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_12, *GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_4(&arguments, akEvent, arVM, &str_R1, &str_R2, &str_L1, &str_F1, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == BGSOnActorAttachEvent_uiIndex)
    {
        // actor attach
        RefLocationArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, sOnStoryActorAttachEventNameC,
            CalledArgumentFunction(BSCore_CreateThreadScrapFunction_bool_BSScrapArray_BSScript_BGSGameScriptUtils_15, *GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_10(&arguments, akEvent, arVM, &str_R1, &str_L1, 0, 0, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == BGSLocationLoadedStoryEvent_uiIndex)
    {
        // location loaded
        SendStoryEvent(arVM, ahTargetObj, sOnStoryLocationLoadedEventNameC, CalledArgumentFunction(BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_2, LocationArguments(akEvent, arVM, &kL1, 0, 0, 0, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == BGSAttractionObject_uiIndex)
    {
        // attraction object
        RefRefLocationBoolArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, sOnStoryAttractionObjectEventNameC,
            CalledArgumentFunction(BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_10, *GameScript_StoryEventArguments_ctor_LocationStoryEventArgConverter_BoolStoryEventArgConverter(&arguments, akEvent, arVM, &str_R1, &str_R2, &str_L1, &str_V1, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == BGSIronSights_uiIndex)
    {
        // iron sights
        RefFormArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, sOnStoryIronSightsEventNameC,
            CalledArgumentFunction(BSCore_CreateThreadScrapFunction_RefStoryEventArgConverter_FormStoryEventArgConverter, *GameScript_StoryEventArguments_ctor_RefStoryEventArgConverter_FormStoryEventArgConverter(&arguments, akEvent, arVM, &str_R1, &str_F1, 0, 0, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == BGSHackTerminal_uiIndex)
    {
        // hack terminal
        RefBoolArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, sOnStoryHackTerminalEventNameC,
            CalledArgumentFunction(BSCore_CreateThreadScrapFunction_RefStoryEventArgConverter_BoolStoryEventArgConverter, *GameScript_StoryEventArguments_ctor_RefStoryEventArgConverter_BoolStoryEventArgConverter(&arguments, akEvent, arVM, &str_R1, &str_V1, 0, 0, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == BGSTriggerMineExplosionEvent_uiIndex)
    {
        // mine explosion
        RefRefArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, sOnStoryMineExplosionEventNameC,
            CalledArgumentFunction(BSCore_CreateThreadScrapFunction_RefStoryEventArgConverter_EmptyStoryEventArgConverter, *GameScript_StoryEventArguments_ctor_RefStoryEventArgConverter_BGSGameScriptUtils(&arguments, akEvent, arVM, &str_R1, &str_R2, 0, 0, 0, 0)), CalledFilterFunction());
    }
}
}
}   // namespace ns_GameScript_TranslateAndDispatchStoryEvent

// @f4 0x14135b6d0  game/script/BGSGameScriptUtils.cpp:880
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_GameScript_DirectLOSToTarget {
#define NIPOINT3_SPECIAL_MEMBERS   // the engine's NiPoint3 has constructors: GetPositionWithNode builds its result in place


// The collision filter word; its low seven bits are the collision layer, the high 16 the system group.  src: PC_PDB_2019 (CFilter)
class CFilter
{
public:
    CFilter() : uiFilter(0) {}
    unsigned int GetSystemGroup() const { return uiFilter >> 16; }   // src: reasoned name

    unsigned int uiFilter;
};

class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* GetbhkNPCollisionObject(NiAVObject* apObject);   // src: PC_PDB_2019 0x141d7f370
    CFilter GetCollisionFilterInfo() const;                                       // src: PC_PDB_2019 0x141d80640
};

namespace bhkUtilFunctions
{
    bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject* apObject);         // src: PC_PDB_2019 0x141d8ce70
}

// src: reasoned layout (0xe0 bytes on the stack; the destructor 0x1400203f0 releases only the reference at +0xc0)
class bhkPickData
{
public:
    bhkPickData(CFilter aFilter, const NiPoint3& arStart, const NiPoint3& arEnd);   // src: PC_PDB_2019 0x140105f20

    unsigned char pad_0000[0xc0];
    hkRefPtr<hkReferencedObject> spResult;   // 0xc0
    unsigned char pad_00c8[0x18];
};

class TES
{
public:
    NiAVObject* Pick(bhkPickData& arPickData);   // src: PC_PDB_2019 0x1400fbe70
};

extern TES* tes_2;   // the TES singleton

// src: PC_PDB_2019 (TESObjectREFR; only the slot this function calls is named, the others keep their index)
class TESObjectREFR : public TESForm
{
public:
    virtual void UnresolvedSlot74();
    virtual void UnresolvedSlot75();
    virtual void UnresolvedSlot76();
    virtual void UnresolvedSlot77();
    virtual void UnresolvedSlot78();
    virtual void UnresolvedSlot79();
    virtual void UnresolvedSlot80();
    virtual void UnresolvedSlot81();
    virtual void UnresolvedSlot82();
    virtual void UnresolvedSlot83();
    virtual void UnresolvedSlot84();
    virtual void UnresolvedSlot85();
    virtual void UnresolvedSlot86();
    virtual void UnresolvedSlot87();
    virtual void UnresolvedSlot88();
    virtual void UnresolvedSlot89();
    virtual void UnresolvedSlot90();
    virtual void UnresolvedSlot91();
    virtual void UnresolvedSlot92();
    virtual void UnresolvedSlot93();
    virtual void UnresolvedSlot94();
    virtual void UnresolvedSlot95();
    virtual void UnresolvedSlot96();
    virtual void UnresolvedSlot97();
    virtual void UnresolvedSlot98();
    virtual void UnresolvedSlot99();
    virtual void UnresolvedSlot100();
    virtual void UnresolvedSlot101();
    virtual void UnresolvedSlot102();
    virtual void UnresolvedSlot103();
    virtual void UnresolvedSlot104();
    virtual void UnresolvedSlot105();
    virtual void UnresolvedSlot106();
    virtual void UnresolvedSlot107();
    virtual void UnresolvedSlot108();
    virtual void UnresolvedSlot109();
    virtual void UnresolvedSlot110();
    virtual void UnresolvedSlot111();
    virtual void UnresolvedSlot112();
    virtual void UnresolvedSlot113();
    virtual void UnresolvedSlot114();
    virtual void UnresolvedSlot115();
    virtual void UnresolvedSlot116();
    virtual void UnresolvedSlot117();
    virtual void UnresolvedSlot118();
    virtual void UnresolvedSlot119();
    virtual void UnresolvedSlot120();
    virtual void UnresolvedSlot121();
    virtual void UnresolvedSlot122();
    virtual void UnresolvedSlot123();
    virtual void UnresolvedSlot124();
    virtual void UnresolvedSlot125();
    virtual void UnresolvedSlot126();
    virtual void UnresolvedSlot127();
    virtual void UnresolvedSlot128();
    virtual void UnresolvedSlot129();
    virtual void UnresolvedSlot130();
    virtual void UnresolvedSlot131();
    virtual void UnresolvedSlot132();
    virtual void UnresolvedSlot133();
    virtual void UnresolvedSlot134();
    virtual void UnresolvedSlot135();
    virtual void UnresolvedSlot136();
    virtual void UnresolvedSlot137();
    virtual void UnresolvedSlot138();
    virtual void UnresolvedSlot139();
    virtual NiAVObject* Get3D() const;   // slot 140 (+0x460)

    static TESObjectREFR* FindReferenceFor3D(NiAVObject* apObject);   // src: PC_PDB_2019 0x140408580
};

namespace GameScript
{
    namespace
    {
        NiPoint3 GetPositionWithNode(const TESObjectREFR& arRefr, const BSFixedString& asNode);   // src: PC_PDB_2019 0x14135c030
    }

    bool DirectLOSToTarget(const TESObjectREFR* apViewerRefr, const BSFixedString& asViewerNode, TESObjectREFR* apTargetRefr,
                           const BSFixedString& asTargetNode, bool& arbPickPerformed);
}

// src: PC_PDB_2019 0x14135b6d0
bool GameScript::DirectLOSToTarget(const TESObjectREFR* apViewerRefr, const BSFixedString& asViewerNode, TESObjectREFR* apTargetRefr,
                                   const BSFixedString& asTargetNode, bool& arbPickPerformed)
{
    arbPickPerformed = false;
    bool bResult = false;   // Q14: declared after the out flag is cleared (declared first, its zero register is stored there)
    if (apViewerRefr && apTargetRefr)
    {
        NiPoint3 startPosition = GetPositionWithNode(*apViewerRefr, asViewerNode);
        NiPoint3 targetPosition = GetPositionWithNode(*apTargetRefr, asTargetNode);
        arbPickPerformed = true;

        bhkNPCollisionObject* pViewerCollision = bhkUtilFunctions::FindFirstCollisionObject(apViewerRefr->Get3D());
        // Q14: the filter is declared after the collision lookup (declared before it, its zero lives across the call in a
        // saved register instead of the game's edx)
        CFilter kViewerFilter;
        if (pViewerCollision)
            kViewerFilter = pViewerCollision->GetCollisionFilterInfo();
        CFilter kPickFilter;
        kPickFilter.uiFilter = (kViewerFilter.GetSystemGroup() << 16) | 0x29;   // the viewer's system group, layer 41 (line of sight)

        __declspec(align(16)) bhkPickData pickData(kPickFilter, startPosition, targetPosition);
        NiAVObject* pHit = tes_2->Pick(pickData);
        TESObjectREFR* pHitRefr = TESObjectREFR::FindReferenceFor3D(pHit);
        if (pHitRefr == apTargetRefr)
        {
            bResult = true;
        }
        else if (!pHitRefr && pHit)
        {
            bhkNPCollisionObject* pHitCollision = bhkNPCollisionObject::GetbhkNPCollisionObject(pHit);
            if (pHitCollision)
            {
                const CFilter fltr = pHitCollision->GetCollisionFilterInfo();   // Q14: a named copy (read through the returned
                                                                                      // pointer, only the high word is loaded)
                const unsigned int uiGroup = fltr.GetSystemGroup();
                bResult = uiGroup != 1 && uiGroup != 7;
            }
        }
    }
    return bResult;
}
}   // namespace ns_GameScript_DirectLOSToTarget
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14135b850  game/script/BGSGameScriptUtils.cpp:936
namespace ns_GameScript_CheckDetectionLOSValid {
class BSFixedString
{
public:
    BSFixedString();    // src: PC_PDB_2019 0x141b41ca0
    ~BSFixedString();   // src: PC_PDB_2019 0x141b41e60

    const char* data;
};

class PlayerCharacter : public Actor
{
};

// The player.
extern PlayerCharacter* TESObjectREFR_pPlayerRefr;

namespace BSScript
{
    class ErrorLogger
    {
    public:
        enum Severity
        {
            kInfo,
            kWarning,
            kError,
            kFatal
        };
    };

    // src: RTTI
    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();            // src: PC_PDB_2019 0x14270a120
        virtual ~ICachedErrorMessage();   // src: PC_PDB_2019 0x14270a140
        virtual void GetErrorMsg(BSFixedString& a_message) const = 0;   // src: reasoned name
    };

    namespace Internal
    {
        // src: RTTI
        template <class T>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            explicit CachedErrorMessageImpl(T a_source) : source(a_source) {}

            virtual void GetErrorMsg(BSFixedString& a_message) const;

            T source;
            BSFixedString cachedMessage;
        };
    }

    class IVirtualMachine
    {
    public:
        // src: PC_PDB_2019 0x141361ec0 / 0x141361f50
        template <class T>
        void PostErrorToLogger(T& a_message, uint32_t a_stackID, ErrorLogger::Severity a_severity) const;

        virtual void Unk00() = 0;
        virtual void Unk01() = 0;
        virtual void Unk02() = 0;
        virtual void Unk03() = 0;
        virtual void Unk04() = 0;
        virtual void Unk05() = 0;
        virtual void Unk06() = 0;
        virtual void Unk07() = 0;
        virtual void Unk08() = 0;
        virtual void Unk09() = 0;
        virtual void Unk0A() = 0;
        virtual void Unk0B() = 0;
        virtual void Unk0C() = 0;
        virtual void Unk0D() = 0;
        virtual void Unk0E() = 0;
        virtual void Unk0F() = 0;
        virtual void Unk10() = 0;
        virtual void Unk11() = 0;
        virtual void Unk12() = 0;
        virtual void Unk13() = 0;
        virtual void Unk14() = 0;
        virtual void Unk15() = 0;
        virtual void Unk16() = 0;
        virtual void Unk17() = 0;
        virtual void Unk18() = 0;
        virtual void Unk19() = 0;
        virtual void Unk1A() = 0;
        virtual void Unk1B() = 0;
        virtual void Unk1C() = 0;
        virtual void Unk1D() = 0;
        virtual void Unk1E() = 0;
        virtual void Unk1F() = 0;
        virtual void Unk20() = 0;
        virtual void Unk21() = 0;
        virtual void Unk22() = 0;
        virtual void Unk23() = 0;
        virtual void Unk24() = 0;
        virtual void Unk25() = 0;
        virtual void Unk26() = 0;
        virtual void Unk27() = 0;
        virtual void Unk28() = 0;
        virtual void Unk29() = 0;
        virtual void Unk2A() = 0;
        virtual void Unk2B() = 0;
        virtual void Unk2C() = 0;
        virtual void Unk2D() = 0;
        virtual void Unk2E() = 0;
        virtual void Unk2F() = 0;
        virtual void Unk30() = 0;
        virtual void Unk31() = 0;
        virtual void Unk32() = 0;
        virtual void Unk33() = 0;
        virtual void Unk34() = 0;
        virtual void Unk35() = 0;
        virtual void Unk36() = 0;
        virtual void Unk37() = 0;
        virtual void Unk38() = 0;
        virtual void Unk39() = 0;
        virtual void Unk3A() = 0;

        virtual void PostCachedErrorToLogger(const ICachedErrorMessage& a_message, uint32_t a_stackID, ErrorLogger::Severity a_severity) const = 0;
        virtual void PostCachedErrorToLogger(const ICachedErrorMessage& a_message, ErrorLogger::Severity a_severity) const = 0;
    };
}

namespace GameScript
{
    bool CheckDetectionLOSValid(Actor* a_actor, TESObjectREFR* a_target, BSScript::IVirtualMachine* a_vm, uint32_t a_stackID);
}

// src: PC_PDB_2019 0x14135b850
bool GameScript::CheckDetectionLOSValid(Actor* apViewer, TESObjectREFR* apTarget, BSScript::IVirtualMachine* apVM, uint32_t auiStackID)
{
    if (apViewer) {
        if (apTarget) {
            Actor* targetActor = apTarget->cFormType == 0x41 ? static_cast<Actor*>(apTarget) : 0;
            bool targetIsActor = targetActor != 0;
            if (!targetIsActor) {
                if (apViewer != TESObjectREFR_pPlayerRefr) {
                    apVM->PostErrorToLogger("Non-player actors cannot request detection-based LOS to a non-actor", auiStackID, BSScript::ErrorLogger::kError);
                } else {
                    return true;
                }
            }
            return targetIsActor;
        }
        apVM->PostErrorToLogger("Cannot check for detection LOS with a None target", auiStackID, BSScript::ErrorLogger::kError);
        return false;
    }
    apVM->PostCachedErrorToLogger(BSScript::Internal::CachedErrorMessageImpl<const char*>("Cannot check for detection LOS from a None actor"), auiStackID, BSScript::ErrorLogger::kError);
    return false;
}
}   // namespace ns_GameScript_CheckDetectionLOSValid

// @f4 0x14135b960  game/script/BGSGameScriptUtils.cpp:967
namespace ns_GameScript_SaveObjectReferenceHandle {
// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};


// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x140023870 (Actor), 0x14000ac90 (TESObjectREFR)
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object; a stale handle is cleared.
// src: PC_PDB_2019 0x14000ab60 (TESObjectREFR)
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = rEntry.spPointer.m_pObject;
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


namespace BSStorageDefs {
// src: PC_PDB_2019 BSStorageDefs::ErrorCode
enum ErrorCode {
    kSuccess = 0
};
}

// A stream of bytes.  src: PC_PDB_2019 BSStorage
class BSStorage {
public:
    virtual ~BSStorage();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual BSStorageDefs::ErrorCode Read(uint64_t auiNumBytes, void* apBuffer) const;
    virtual BSStorageDefs::ErrorCode Write(uint64_t auiNumBytes, const void* apBuffer);
};

// A form ID packed into three bytes.  src: PC_PDB_2019 BGSNumericIDIndex
class BGSNumericIDIndex {
public:
    BGSNumericIDIndex() : cData1(0), cData2(0), cData3(0) {}

    void SetNumericID(unsigned int auiID);

    unsigned char cData1;
    unsigned char cData2;
    unsigned char cData3;
};

namespace GameScript {
bool WriteFormIDToSave(BSStorage& arkStorage, unsigned int auiFormID);
bool SaveObjectReferenceHandle(BSStorage& arkStorage, const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahObj);
}

// Writes a form ID as its three-byte index.  src: PC_PDB_2019 0x141359470
inline bool GameScript::WriteFormIDToSave(BSStorage& arkStorage, unsigned int auiFormID)
{
    BGSNumericIDIndex formIDIndex;
    formIDIndex.SetNumericID(auiFormID);
    return arkStorage.Write(3, &formIDIndex) == BSStorageDefs::kSuccess;
}

// Writes the form ID of the handle's reference, or 0 when it has none.
// src: PC_PDB_2019 0x14135b960
bool GameScript::SaveObjectReferenceHandle(BSStorage& arkStorage, const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahObj)
{
    NiPointer<TESObjectREFR> pobjToMove;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahObj, pobjToMove);
    return WriteFormIDToSave(arkStorage, pobjToMove ? pobjToMove->iFormID : 0);
}
}   // namespace ns_GameScript_SaveObjectReferenceHandle

// @f4 0x14135baf0  game/script/BGSGameScriptUtils.cpp:1012
namespace ns_GameScript_CreateVarFromValue_uint64 {
struct BSTSmartPointerIntrusiveRefCount;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned int *) throw();
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool) throw();

extern const char *BSFixedString_QString(const BSFixedString *) throw();

namespace BSScript {
class Object {
public:
    unsigned DecRef() throw();
    ~Object() throw();
    static void operator delete(void *memory) throw() {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), memory, false);
    }
};
}


template <class T, class Policy> class BSTSmartPointer {
public:
    T *ptr;
    BSTSmartPointer() throw() : ptr(0) {}
    T *operator->() const throw() { return ptr; }
    ~BSTSmartPointer() throw() {
        T *current = ptr;
        if (current && !current->DecRef()) delete current;
    }
};

namespace BSScript {
struct ObjectTypeInfo {
    virtual ~ObjectTypeInfo();
    long refCount;
    BSFixedString name;
};

struct TypeInfo {
    unsigned __int64 type;
};

struct Variable {
    TypeInfo varType;
    unsigned __int64 value;
};

class IObjectHandlePolicy {
public:
    virtual ~IObjectHandlePolicy() throw();
    virtual bool HandleIsLoaded(unsigned id, unsigned __int64 handle) throw();
    virtual void pad2() throw();
    virtual void pad3() throw();
    virtual void pad4() throw();
    virtual void pad5() throw();
    virtual unsigned __int64 GetInvalidHandle() throw();
};

class ObjectBindPolicy;

class IVirtualMachine {
public:
    virtual ~IVirtualMachine() throw();
    virtual void pad1() throw();
    virtual void pad2() throw();
    virtual void pad3() throw();
    virtual void pad4() throw();
    virtual void pad5() throw();
    virtual void pad6() throw();
    virtual void pad7() throw();
    virtual void pad8() throw();
    virtual void pad9() throw();
    virtual void pad10() throw();
    virtual void pad11() throw();
    virtual bool GetTypeForName(const BSFixedString &, unsigned *) throw();
    virtual void pad13() throw();
    virtual void pad14() throw();
    virtual void pad15() throw();
    virtual void pad16() throw();
    virtual void pad17() throw();
    virtual void pad18() throw();
    virtual void pad19() throw();
    virtual void pad20() throw();
    virtual void pad21() throw();
    virtual void pad22() throw();
    virtual bool CreateObject(const BSFixedString &, BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> &) throw();
    virtual void pad24() throw();
    virtual void pad25() throw();
    virtual void pad26() throw();
    virtual void pad27() throw();
    virtual void pad28() throw();
    virtual void pad29() throw();
    virtual void pad30() throw();
    virtual bool GetObjectForHandle(unsigned __int64, const char *, bool, BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> *, bool) throw();
    virtual void pad32() throw();
    virtual void pad33() throw();
    virtual void pad34() throw();
    virtual void pad35() throw();
    virtual void pad36() throw();
    virtual void pad37() throw();
    virtual void pad38() throw();
    virtual void pad39() throw();
    virtual void pad40() throw();
    virtual void pad41() throw();
    virtual void pad42() throw();
    virtual void pad43() throw();
    virtual void pad44() throw();
    virtual void pad45() throw();
    virtual void pad46() throw();
    virtual void pad47() throw();
    virtual void pad48() throw();
    virtual void pad49() throw();
    virtual void pad50() throw();
    virtual IObjectHandlePolicy *GetHandlePolicy() throw();
    virtual void pad52() throw();
    virtual ObjectBindPolicy *GetObjectBindPolicy() throw();
};
}

extern const char *BSFixedString_QString(const BSFixedString *) throw();
extern BSScript::TypeInfo *BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(BSScript::TypeInfo *, const BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> &, bool) throw();
extern void BSScript_Variable_Cleanup(BSScript::Variable *) throw();
extern void BSScript_Variable_FromObject_BSScriptVariable(BSScript::Variable *, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &) throw();
extern void BSScript_ObjectBindPolicy_BindObject(BSScript::ObjectBindPolicy *, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, unsigned __int64) throw();

namespace GameScript {
// src: PC_PDB_2019 0x14135baf0
bool CreateVarFromValue(unsigned __int64 ahObjToConvert,
                        const BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> &apTargetType,
                        BSScript::IVirtualMachine &arVM, BSScript::Variable &arVarOut)
{
    unsigned uinativeTypeID = 0;
    bool bNative = arVM.GetTypeForName(apTargetType->name, &uinativeTypeID);
    BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> pnewObj;
    bool bResult;
    BSScript::IObjectHandlePolicy &rkPolicy = *arVM.GetHandlePolicy();
    if (ahObjToConvert == rkPolicy.GetInvalidHandle()) {
        bResult = true;
    } else {
        const char *name = BSFixedString_QString(&apTargetType->name);
        if (arVM.GetObjectForHandle(ahObjToConvert, name, !bNative, &pnewObj, false) && pnewObj.ptr) {
            bResult = true;
        } else {
            bResult = false;
            if (bNative) {
                if (arVM.GetHandlePolicy()->HandleIsLoaded(uinativeTypeID, ahObjToConvert)
                    && arVM.CreateObject(apTargetType->name, pnewObj) && pnewObj.ptr) {
                    bResult = true;
                    BSScript_ObjectBindPolicy_BindObject(arVM.GetObjectBindPolicy(), pnewObj, ahObjToConvert);
                }
            }
        }
    }
    if (bResult) {
        BSScript::TypeInfo kInfo;
        BSScript::TypeInfo newType = *BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&kInfo, apTargetType, false);
        BSScript::Variable kOld;
        kOld.varType = arVarOut.varType;
        arVarOut.varType = newType;
        kOld.value = arVarOut.value;
        arVarOut.value = 0;
        BSScript_Variable_Cleanup(&kOld);
        BSScript_Variable_FromObject_BSScriptVariable(&arVarOut, pnewObj);
    }
    return bResult;
}
}
}   // namespace ns_GameScript_CreateVarFromValue_uint64

// @f4 0x14135bd00  game/script/BGSGameScriptUtils.cpp:1088
namespace ns_GameScript_GetQuestFormIDToTrack {

struct Str135bd00 {
    void* p;
    Str135bd00() : p(0) {}
    void Init(const void* src);
};

extern void BSScript_ICachedErrorMessage_ctor(void* p);
extern void BSScript_ICachedErrorMessage_dtor(void* p);
extern void BSFixedString_ctor(void* s);
extern void BSFixedString_dtor(void* s);

struct MsgBase {
    void* vftable;
    void* ptr;
    MsgBase(void* vt, void* p) : vftable(vt), ptr(p) {}
};

struct IVirtualMachine {
    // 0x1e8 / 8 = 61
    virtual void v0(); virtual void SetLoader(); virtual void SetLinkedCallback(); virtual void Update(); virtual void UpdateTasklets();
    virtual void SetOverstressed(); virtual void IsCompletelyFrozen(); virtual void RegisterObjectType(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void GetTypeIDForScriptObject(); virtual void GetScriptObjectsWithATypeID(); virtual void GetParentNativeType();
    virtual void TypeIsValid(); virtual void ReloadType(); virtual void TasksToJobs(); virtual void CalculateFullReloadList(); virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad(); virtual void GetChildStructTypes(); virtual void v22(); virtual void v23(); virtual void CreateStruct();
    virtual void v25(); virtual void v26(); virtual void BindNativeMethod(); virtual void v28(); virtual void v29();
    virtual void ForEachBoundObject(); virtual void v31(); virtual void MoveBoundObjects(); virtual void ResetAllBoundObjects(); virtual void CastObject();
    virtual void SetPropertyValue(); virtual void GetPropertyValue(); virtual void v37(); virtual void v38(); virtual void HandleImplementsEvent();
    virtual void AddEventRelay(); virtual void RemoveEventRelay(); virtual void RemoveAllEventRelays(); virtual void SendEvent(); virtual void DispatchStaticCall();
    virtual void v45(); virtual void v46(); virtual void DispatchUnboundMethodCall(); virtual void IsWaitingOnLatent(); virtual void ReturnFromLatent();
    virtual void GetErrorLogger(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60();
    virtual void vfn1e8(void* msg, uint32_t level);
};

extern BSSpinLock GameScript_ConverterLock;
extern uint8_t converted;
extern uint32_t questFormIDToTrack;
extern char* sVMTraceStatusOfQuest_uValue_str;
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_3f05b228_vftable;
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_336031de_vftable;
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_b3124df4_vftable;

extern TESForm* TESForm_GetFormByString(const char* name, uint8_t type);

struct Msg1 {
    void* vt;
    void* ptr;
    uint8_t unk10[8];
    Msg1() {
        BSScript_ICachedErrorMessage_ctor(this);
    }
    void Init(void* v, void* p) {
        vt = v;
        ptr = p;
        BSFixedString_ctor(unk10);
    }
    ~Msg1() {
        BSFixedString_dtor(unk10);
        BSScript_ICachedErrorMessage_dtor(this);
    }
};

// src: PC_PDB_2019 0x14135bd00
uint32_t LocalFn(IVirtualMachine* aVM) {
    GameScript_ConverterLock.Lock();
    if (!converted) {
        const char* name = sVMTraceStatusOfQuest_uValue_str;
        converted = 1;
        if (name && *name) {
            TESForm* n = TESForm_GetFormByString(name, 0x2c);
            if (n) {
                if (n->cFormType == 0x50) {
                    questFormIDToTrack = n->iFormID;
                    TESForm* s = n;
                    Msg1 m;
                    m.Init(&BSScript_Internal_CachedErrorMessageImpl_lambda_3f05b228_vftable, &s);
                    aVM->vfn1e8(&m, 0);
                } else {
                    TESForm* s = n;
                    Msg1 m;
                    m.Init(&BSScript_Internal_CachedErrorMessageImpl_lambda_336031de_vftable, &s);
                    aVM->vfn1e8(&m, 2);
                }
            } else {
                const char* s = name;
                Msg1 m;
                m.Init(&BSScript_Internal_CachedErrorMessageImpl_lambda_b3124df4_vftable, &s);
                aVM->vfn1e8(&m, 2);
            }
        }
    }
    uint32_t res = questFormIDToTrack;
    GameScript_ConverterLock.Unlock();
    return res;
}
}   // namespace ns_GameScript_GetQuestFormIDToTrack

// @f4 0x14135c100  game/script/BGSGameScriptUtils.cpp:426
namespace ns_BGSGameScriptUtils_lambda_a1c4875e_operator_call {
// The thread's memory context (declared the same way in Setting.h): allocations are filed under its current value.
extern __declspec(thread) uint32_t etMemContextS;

// The memory contexts allocations are filed under. Only the one this function uses is listed; its enumerator name
// is reasoned.
enum MEM_CONTEXT
{
    MEM_CONTEXT_SCRIPT_UTILS = 0x12
};

// Files the allocations of its scope under a memory context and restores the previous one at scope exit.
// src: shared symbol map ??0AutoMemContext@@QEAA@W4MEM_CONTEXT@@_NPEBDH@Z (the constructor, which the game inlines
// here). Its last three parameters leave no code in this build, so their defaults are reasoned.
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aeContext, bool = false, const char* = 0, int = 0) : uiPreviousContext(etMemContextS)
    {
        etMemContextS = aeContext;
    }
    ~AutoMemContext() { etMemContextS = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

// The engine's interned string handle (BSFixedString.h does not declare its members yet).
class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& arOther);

    void* pData;
};

// sNoneObjNameC (src: PC_PDB_2019): the name a script gives an object that is not there.
extern BSFixedString sNoneObjNameC;

namespace BSScript
{
// How the script VM turns game objects into handles and back. Only the two slots used here are named, after the
// overrides in the shared symbol map:
//   ?GetHandleForObject@HandlePolicy@GameScript@@UEBA_KIPEBX@Z
//   ?ConvertHandleToString@HandlePolicy@GameScript@@UEBAX_KAEAVBSFixedString@@@Z
struct IObjectHandlePolicy
{
    virtual ~IObjectHandlePolicy();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual unsigned __int64 GetHandleForObject(unsigned int auiType, const void* apObject) const;   // 0x38
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void ConvertHandleToString(unsigned __int64 aHandle, BSFixedString& arString) const;   // 0x78
};

// The script VM; only the slot used here is named (by use: it returns the policy the two calls above go to).
class IVirtualMachine
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual void Slot170();
    virtual void Slot178();
    virtual void Slot180();
    virtual void Slot188();
    virtual void Slot190();
    virtual const IObjectHandlePolicy& GetObjectHandlePolicy() const;   // 0x198
};
}

// The captures of the callback that names a form for a script message: the form and the VM.
struct FormObjectNameCallback
{
    void operator()(BSFixedString& arName) const;

    const TESForm* pForm;                   // 0x0
    const BSScript::IVirtualMachine* pVM;   // 0x8
};

// A lambda's operator() in the game (BGSGameScriptUtils.cpp); the closure's name and its two captures are reasoned.
// Gives the handle string of the captured form, or the "none" name when there is no form.
// src: PC_PDB_2019 0x14135c100
void FormObjectNameCallback::operator()(BSFixedString& arName) const
{
    AutoMemContext memContext(MEM_CONTEXT_SCRIPT_UTILS);
    const BSScript::IObjectHandlePolicy& rPolicy = pVM->GetObjectHandlePolicy();
    if (pForm)
    {
        const unsigned __int64 uiHandle = rPolicy.GetHandleForObject(pForm->cFormType, pForm);
        rPolicy.ConvertHandleToString(uiHandle, arName);
    }
    else
    {
        arName = sNoneObjNameC;
    }
}
}   // namespace ns_BGSGameScriptUtils_lambda_a1c4875e_operator_call

// @f4 0x14135c250  game/script/BGSGameScriptUtils.cpp:509
namespace ns_BGSGameScriptUtils_lambda_c64b4243_operator_call {
// The thread's current memory context (the TLS slot AutoMemContext switches).
extern __declspec(thread) int etMemContextS;

// Memory contexts; only the one this lambda switches to is known here.
enum MEM_CONTEXT
{
    LocalMC = 0x12
};

// Switches the thread's memory context for the lifetime of the object.  src: PC_PDB_2019 (constructor 0x1400078e0)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aeContext, bool abPush, const char* apFile, int aiLine)
    {
        eOldContext = static_cast<MEM_CONTEXT>(etMemContextS);
        etMemContextS = aeContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};

// src: PC_PDB_2019 (class BSFixedString, 8 bytes)
class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& arRHS);  // 0x141b41ed0

    void* pData;
};

// sNoneObjNameC (pack data_names)
extern const BSFixedString sNoneObjNameC;

namespace BSScript
{
    class ILoader;
    class ITypeLinkedCallback;
    class ObjectTypeInfo;
    class StructTypeInfo;
    class Object;
    class Struct;
    class Array;
    class TypeInfo;
    class IFunction;
    class Variable;
    class BoundScript;
    class IStackCallbackFunctor;
    class ErrorLogger;

    // Slot order from the modding community's published layout of the 1.10.163 interface; the names
    // GetHandleForObject and ConvertHandleToString and their signatures are confirmed by
    // GameScript::HandlePolicy's overrides (PC_PDB_2019 0x1412e2370, 0x1412e31e0).
    class IObjectHandlePolicy
    {
    public:
        virtual ~IObjectHandlePolicy();
        virtual bool HandleIsType(unsigned int auiTypeID, unsigned __int64 aHandle) const = 0;
        virtual bool GetHandleType(unsigned __int64 aHandle, unsigned int& auiTypeID) const = 0;
        virtual bool IsHandleLoaded(unsigned __int64 aHandle) const = 0;
        virtual bool IsHandleObjectAvailable(unsigned __int64 aHandle) const = 0;
        virtual bool ShouldAttemptToCleanHandle(unsigned __int64 aHandle) const = 0;
        virtual unsigned __int64 EmptyHandle() const = 0;
        virtual unsigned __int64 GetHandleForObject(unsigned int auiTypeID, const void* apObject) const = 0;  // +0x38
        virtual bool HasParent(unsigned __int64 aChildHandle) const = 0;
        virtual unsigned __int64 GetParentHandle(unsigned __int64 aChildHandle) const = 0;
        virtual unsigned __int64 GetHandleScriptsMovedFrom(unsigned __int64 aNewHandle) const = 0;
        virtual unsigned __int64 GetSaveRemappedHandle(unsigned __int64 aSaveHandle) const = 0;
        virtual void* GetObjectForHandle(unsigned int auiTypeID, unsigned __int64 aHandle) const = 0;
        virtual void PersistHandle(unsigned __int64 aHandle) = 0;
        virtual void ReleaseHandle(unsigned __int64 aHandle) = 0;
        virtual void ConvertHandleToString(unsigned __int64 aHandle, BSFixedString& arString) const = 0;  // +0x78
    };

    // Slot order from the modding community's published layout of the 1.10.163 interface. Smart-pointer
    // and functor parameters are written as plain pointers; only the slot positions matter here.
    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();                                                                       // 00
        virtual void SetLoader(ILoader* apLoader) = 0;                                                    // 01
        virtual void SetLinkedCallback(ITypeLinkedCallback* apCallback) = 0;                              // 02
        virtual void Update(float afBudget) = 0;                                                          // 03
        virtual void UpdateTasklets(float afBudget) = 0;                                                  // 04
        virtual void SetOverstressed(bool abOverstressed) = 0;                                            // 05
        virtual bool IsCompletelyFrozen() const = 0;                                                      // 06
        virtual bool RegisterObjectType(unsigned int auiTypeID, const char* apName) = 0;                  // 07
        virtual bool GetScriptObjectType(unsigned int auiTypeID, ObjectTypeInfo*& arpType) = 0;           // 08-09
        virtual bool GetScriptObjectType(const BSFixedString& arName, ObjectTypeInfo*& arpType) = 0;
        virtual bool GetScriptObjectTypeNoLoad(unsigned int auiTypeID, ObjectTypeInfo*& arpType) const = 0;  // 0A-0B
        virtual bool GetScriptObjectTypeNoLoad(const BSFixedString& arName, ObjectTypeInfo*& arpType) const = 0;
        virtual bool GetTypeIDForScriptObject(const BSFixedString& arName, unsigned int& auiTypeID) const = 0;  // 0C
        virtual void GetScriptObjectsWithATypeID(void* apNameList) const = 0;                            // 0D
        virtual bool GetParentNativeType(const BSFixedString& arChild, ObjectTypeInfo*& arpParent) = 0;    // 0E
        virtual bool TypeIsValid(const BSFixedString& arName) = 0;                                        // 0F
        virtual bool ReloadType(const char* apName) = 0;                                                  // 10
        virtual void TasksToJobs(void* apJobList) = 0;                                                    // 11
        virtual void CalculateFullReloadList(const void* apTypes, void* apList) const = 0;               // 12
        virtual bool GetScriptStructType(const BSFixedString& arName, StructTypeInfo*& arpType) = 0;      // 13
        virtual bool GetScriptStructTypeNoLoad(const BSFixedString& arName, StructTypeInfo*& arpType) const = 0;  // 14
        virtual bool GetChildStructTypes(const BSFixedString& arParent, void* apTypes) const = 0;         // 15
        virtual bool CreateObject(const BSFixedString& arName, Object*& arpObject) = 0;                   // 16-17
        virtual bool CreateObject(const BSFixedString& arName, const void* apProperties, Object*& arpObject) = 0;
        virtual bool CreateStruct(const BSFixedString& arName, Struct*& arpStruct) = 0;                   // 18
        virtual bool CreateArray(unsigned int aeElementType, const BSFixedString& arElementTypeName, unsigned int auiCount, Array*& arpArray) = 0;  // 19-1A
        virtual bool CreateArray(const TypeInfo& arType, unsigned int auiCount, Array*& arpArray) = 0;
        virtual bool BindNativeMethod(IFunction* apFunction) = 0;                                         // 1B
        virtual void SetCallableFromTasklets(const char* apObject, const char* apFunction, bool abCallable) = 0;  // 1C-1D
        virtual void SetCallableFromTasklets(const char* apObject, const char* apState, const char* apFunction, bool abCallable) = 0;
        virtual void ForEachBoundObject(unsigned __int64 aHandle, const void* apFunctor) = 0;             // 1E
        virtual bool FindBoundObject(unsigned __int64 aHandle, const char* apTypeName, bool abAllowConst, Object*& arpObject, bool abExactMatch) const = 0;  // 1F
        virtual void MoveBoundObjects(unsigned __int64 aSourceHandle, unsigned __int64 aDestHandle) = 0;  // 20
        virtual void ResetAllBoundObjects(unsigned __int64 aHandle) = 0;                                  // 21
        virtual bool CastObject(Object* const& arpSource, ObjectTypeInfo* const& arpTargetType, Object*& arpCast) = 0;  // 22
        virtual bool SetPropertyValue(Object* const& arpSelf, const char* apProperty, const Variable& arValue, IStackCallbackFunctor* const& arpCallback) = 0;  // 23
        virtual bool GetPropertyValue(Object* const& arpSelf, const char* apProperty, IStackCallbackFunctor* const& arpCallback) = 0;  // 24
        virtual bool GetVariableValue(Object* const& arpObject, unsigned int auiIndex, Variable& arValue) const = 0;  // 25-26
        virtual bool GetVariableValue(unsigned __int64 aHandle, const BSFixedString& arScript, unsigned int auiIndex, Variable& arValue) const = 0;
        virtual bool HandleImplementsEvent(unsigned __int64 aHandle, const BSFixedString& arEvent) const = 0;  // 27
        virtual bool AddEventRelay(unsigned __int64 aSourceHandle, const BSFixedString& arEvent, Object* const& arpDest) = 0;  // 28
        virtual void RemoveEventRelay(unsigned __int64 aSourceHandle, const BSFixedString& arEvent, Object* const& arpDest) = 0;  // 29
        virtual void RemoveAllEventRelays(Object* const& arpDest) = 0;                                    // 2A
        virtual void SendEvent(unsigned __int64 aHandle, const BSFixedString& arEvent, const void* apArgs, const void* apFilter, IStackCallbackFunctor* const& arpCallback) = 0;  // 2B
        virtual bool DispatchStaticCall(const BSFixedString& arObject, const BSFixedString& arFunction, const void* apArgs, IStackCallbackFunctor* const& arpCallback) = 0;  // 2C
        virtual bool DispatchMethodCall(unsigned __int64 aHandle, const BSFixedString& arObject, const BSFixedString& arFunction, const void* apArgs, IStackCallbackFunctor* const& arpCallback) = 0;  // 2D-2E
        virtual bool DispatchMethodCall(Object* const& arpSelf, const BSFixedString& arFunction, const void* apArgs, IStackCallbackFunctor* const& arpCallback) = 0;
        virtual bool DispatchUnboundMethodCall(unsigned __int64 aHandle, BoundScript* const& arpScript, const BSFixedString& arFunction, const void* apArgs, IStackCallbackFunctor* const& arpCallback) = 0;  // 2F
        virtual bool IsWaitingOnLatent(unsigned int auiStackID) const = 0;                                // 30
        virtual void ReturnFromLatent(unsigned int auiStackID, const Variable& arValue) = 0;             // 31
        virtual ErrorLogger& GetErrorLogger() const = 0;                                                  // 32
        virtual IObjectHandlePolicy& GetObjectHandlePolicy() = 0;                                         // 33 (+0x198)
    };
}

// The lambda's closure: the object it names (+0) and the script virtual machine (+8).
struct NameClosure
{
    const void* pObject;
    BSScript::IVirtualMachine* pVM;
};

// <lambda_c64b4243e6ee272369864dd28396c1d2>::operator()(BSFixedString& arName), written as a free
// function over its closure (a lambda's call operator cannot be defined out of line).
// src: PC_PDB_2019 0x14135c250
void BGSGameScriptUtils_lambda_c64b4243_operator_call(const NameClosure* apClosure, BSFixedString& arName)
{
    AutoMemContext kMemContext(LocalMC, true, 0, 0);
    BSScript::IObjectHandlePolicy& rPolicy = apClosure->pVM->GetObjectHandlePolicy();
    if (apClosure->pObject)
    {
        unsigned __int64 uiHandle = rPolicy.GetHandleForObject(0xA0, apClosure->pObject);
        rPolicy.ConvertHandleToString(uiHandle, arName);
    }
    else
    {
        arName = sNoneObjNameC;
    }
}
}   // namespace ns_BGSGameScriptUtils_lambda_c64b4243_operator_call

// @f4 0x14135c860  bsscript/bsscripttypetraitsobject.inl:44
namespace ns_BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptUtils {
struct ObjectTypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long uiRefCount;
};

struct TypePtr {
    ObjectTypeInfo* ptr;
    TypePtr() : ptr(0) {}
    ~TypePtr() {
        ObjectTypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct Variable {
    VarType type;
    uint64_t value;
};

struct IObjectHandlePolicy {
    virtual void v0(); virtual void HandleIsType(); virtual void GetHandleType(); virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable(); virtual void ShouldAttemptToCleanHandle(); virtual void EmptyHandle();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct IVirtualMachine {
    virtual void v0(); virtual void SetLoader(); virtual void SetLinkedCallback(); virtual void Update();
    virtual void UpdateTasklets(); virtual void SetOverstressed(); virtual void IsCompletelyFrozen(); virtual void RegisterObjectType();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, ObjectTypeInfo** out);
    virtual void v10(); virtual void v11(); virtual void GetTypeIDForScriptObject(); virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType(); virtual void TypeIsValid(); virtual void ReloadType(); virtual void TasksToJobs();
    virtual void CalculateFullReloadList(); virtual void GetScriptStructType(); virtual void GetScriptStructTypeNoLoad(); virtual void GetChildStructTypes();
    virtual void v22();
    virtual bool CreateObject(void* namePtr, void** outObj);
    virtual void CreateStruct(); virtual void v25(); virtual void v26(); virtual void BindNativeMethod();
    virtual void v28(); virtual void v29(); virtual void ForEachBoundObject();
    virtual bool FindBoundObject(void* handle, const char* name, uint32_t a, void** outObj, bool b);
    virtual void MoveBoundObjects(); virtual void ResetAllBoundObjects(); virtual void CastObject(); virtual void SetPropertyValue();
    virtual void GetPropertyValue(); virtual void v37(); virtual void v38(); virtual void HandleImplementsEvent();
    virtual void AddEventRelay(); virtual void RemoveEventRelay(); virtual void RemoveAllEventRelays(); virtual void SendEvent();
    virtual void DispatchStaticCall(); virtual void v45(); virtual void v46(); virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent(); virtual void ReturnFromLatent(); virtual void GetErrorLogger();
    virtual IObjectHandlePolicy* GetPolicy();
};

extern "C" {
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
VarType* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(VarType* out, TypePtr* ptr, bool arr);
uint8_t* BSScript_TypeInfo_GetObjectTypeInfo(VarType* vt);
const char* BSFixedString_QString(void* p);
void BSScript_Internal_BindCObject_TESForm_BGSGameScriptUtils(void** objPtr, void* obj, IObjectHandlePolicy* pol, IVirtualMachine* vm);
VarType* BSScript_TypeInfo_ctor_ObjectTypeInfo(VarType* out, uint8_t* info, bool arr);
void BSScript_Variable_Cleanup(Variable* v);
void BSScript_Variable_FromObject_BSScriptVariable(Variable* dst, void** objPtr);
int BSScript_Object_DecRef(void* p);
void BSScript_Object_dtor(void* p);
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct ObjPtr {
    void* ptr;
    ObjPtr() : ptr(0) {}
    ~ObjPtr() {
        void* p = ptr;
        if (p && BSScript_Object_DecRef(p) == 0) {
            BSScript_Object_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

static inline void InitType(VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar(Variable* v, const VarType& t) {
    Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    BSScript_Variable_Cleanup(&old);
}

// Binds a script object of VM type 0x0 and stores it in the output variable.
// src: reasoned name
Variable* BindScriptObject(Variable* out, void* obj, IVirtualMachine* arVM) {
    InitType(&out->type);
    out->value = 0;
    if (obj) {
        VarType vt;
        {
            TypePtr tp;
            VarType tmp;
            VarType def;
            VarType* p;
            if (arVM->ResolveType(0x0, &tp.ptr)) {
                p = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = BSScript_TypeInfo_GetObjectTypeInfo(&vt);
        ObjPtr objPtr;
        void* handle = arVM->GetPolicy()->GetHandle(0x0, obj);
        const char* clsName = BSFixedString_QString(info + 0x10);
        if (!arVM->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (arVM->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                BSScript_Internal_BindCObject_TESForm_BGSGameScriptUtils(&objPtr.ptr, obj, arVM->GetPolicy(), arVM);
            }
        }
        if (objPtr.ptr) {
            VarType tmp2;
            ResetVar(out, *BSScript_TypeInfo_ctor_ObjectTypeInfo(&tmp2, info, false));
            BSScript_Variable_FromObject_BSScriptVariable(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace ns_BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptUtils

// @f4 0x14135ccc0  bsscript/bsscripttypetraitsobject.inl:44
namespace ns_BSScript_Internal_CreateVarFromValue_BGSKeyword_BGSGameScriptUtils {
struct ObjectTypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long uiRefCount;
};

struct TypePtr {
    ObjectTypeInfo* ptr;
    TypePtr() : ptr(0) {}
    ~TypePtr() {
        ObjectTypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct Variable {
    VarType type;
    uint64_t value;
};

struct IObjectHandlePolicy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct IVirtualMachine {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, ObjectTypeInfo** out);
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22();
    virtual bool CreateObject(void* namePtr, void** outObj);
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30();
    virtual bool FindBoundObject(void* handle, const char* name, uint32_t a, void** outObj, bool b);
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50();
    virtual IObjectHandlePolicy* GetPolicy();
};

extern "C" {
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
VarType* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(VarType* out, TypePtr* ptr, bool arr);
uint8_t* BSScript_TypeInfo_GetObjectTypeInfo(VarType* vt);
const char* BSFixedString_QString(void* p);
void BSScript_Internal_BindCObject_BGSKeyword_BGSGameScriptUtils(void** objPtr, void* obj, IObjectHandlePolicy* pol, IVirtualMachine* vm);
VarType* BSScript_TypeInfo_ctor_ObjectTypeInfo(VarType* out, uint8_t* info, bool arr);
void BSScript_Variable_Cleanup(Variable* v);
void BSScript_Variable_FromObject_BSScriptVariable(Variable* dst, void** objPtr);
int BSScript_Object_DecRef(void* p);
void BSScript_Object_dtor(void* p);
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct ObjPtr {
    void* ptr;
    ObjPtr() : ptr(0) {}
    ~ObjPtr() {
        void* p = ptr;
        if (p && BSScript_Object_DecRef(p) == 0) {
            BSScript_Object_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

static inline void InitType(VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar(Variable* v, const VarType& t) {
    Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    BSScript_Variable_Cleanup(&old);
}

// Binds a script object of VM type 0x4 and stores it in the output variable.
// src: reasoned name
Variable* BindScriptObject(Variable* out, void* obj, IVirtualMachine* arVM) {
    InitType(&out->type);
    out->value = 0;
    if (obj) {
        VarType vt;
        {
            TypePtr tp;
            VarType tmp;
            VarType def;
            VarType* p;
            if (arVM->ResolveType(0x4, &tp.ptr)) {
                p = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = BSScript_TypeInfo_GetObjectTypeInfo(&vt);
        ObjPtr objPtr;
        void* handle = arVM->GetPolicy()->GetHandle(0x4, obj);
        const char* clsName = BSFixedString_QString(info + 0x10);
        if (!arVM->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (arVM->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                BSScript_Internal_BindCObject_BGSKeyword_BGSGameScriptUtils(&objPtr.ptr, obj, arVM->GetPolicy(), arVM);
            }
        }
        if (objPtr.ptr) {
            VarType tmp2;
            ResetVar(out, *BSScript_TypeInfo_ctor_ObjectTypeInfo(&tmp2, info, false));
            BSScript_Variable_FromObject_BSScriptVariable(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace ns_BSScript_Internal_CreateVarFromValue_BGSKeyword_BGSGameScriptUtils

// @f4 0x14135d050  game/script/BGSGameScriptUtils.cpp:324
namespace ns_BGSGameScriptUtils_lambda_4ae70dc3_operator_call {
namespace BSStringPool { class Entry; }

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& other);
    BSFixedString& operator=(const char* text);
    const char* QString() const;

private:
    BSStringPool::Entry* pData;
};

template <class T, unsigned int N, class Policy>
class BSStringT
{
public:
    int SPrintF(const char* format, ...);

    T storage[N];
    const T* data;
    uint16_t length;
    uint16_t capacity;
};

namespace BSScript
{
struct IObjectHandlePolicy
{
    virtual ~IObjectHandlePolicy();
    virtual bool HandleIsType(unsigned int type, uint64_t handle) const;
    virtual bool GetHandleType(uint64_t handle, unsigned int& type) const;
    virtual bool IsHandleLoaded(uint64_t handle) const;
    virtual bool IsHandleObjectAvailable(uint64_t handle) const;
    virtual void Unk28();
    virtual uint64_t EmptyHandle() const;
    virtual uint64_t GetHandleForObject(unsigned int type, const void* object) const;
    virtual bool HasParent(uint64_t handle) const;
    virtual uint64_t GetParentHandle(uint64_t handle) const;
    virtual uint64_t GetSaveRemappedHandle(uint64_t handle) const;
    virtual void Unk58();
    virtual void* GetObjectForHandle(unsigned int type, uint64_t handle) const;
    virtual void PersistHandle(uint64_t handle);
    virtual void ReleaseHandle(uint64_t handle);
    virtual void ConvertHandleToString(uint64_t handle, BSFixedString& text) const;
};

class IVirtualMachine
{
public:
    virtual void unk000() = 0;
    virtual void unk008() = 0;
    virtual void unk010() = 0;
    virtual void unk018() = 0;
    virtual void unk020() = 0;
    virtual void unk028() = 0;
    virtual void unk030() = 0;
    virtual void unk038() = 0;
    virtual void unk040() = 0;
    virtual void unk048() = 0;
    virtual void unk050() = 0;
    virtual void unk058() = 0;
    virtual void unk060() = 0;
    virtual void unk068() = 0;
    virtual void unk070() = 0;
    virtual void unk078() = 0;
    virtual void unk080() = 0;
    virtual void unk088() = 0;
    virtual void unk090() = 0;
    virtual void unk098() = 0;
    virtual void unk0a0() = 0;
    virtual void unk0a8() = 0;
    virtual void unk0b0() = 0;
    virtual void unk0b8() = 0;
    virtual void unk0c0() = 0;
    virtual void unk0c8() = 0;
    virtual void unk0d0() = 0;
    virtual void unk0d8() = 0;
    virtual void unk0e0() = 0;
    virtual void unk0e8() = 0;
    virtual void unk0f0() = 0;
    virtual void unk0f8() = 0;
    virtual void unk100() = 0;
    virtual void unk108() = 0;
    virtual void unk110() = 0;
    virtual void unk118() = 0;
    virtual void unk120() = 0;
    virtual void unk128() = 0;
    virtual void unk130() = 0;
    virtual void unk138() = 0;
    virtual void unk140() = 0;
    virtual void unk148() = 0;
    virtual void unk150() = 0;
    virtual void unk158() = 0;
    virtual void unk160() = 0;
    virtual void unk168() = 0;
    virtual void unk170() = 0;
    virtual void unk178() = 0;
    virtual void unk180() = 0;
    virtual void unk188() = 0;
    virtual void unk190() = 0;
    virtual const IObjectHandlePolicy* GetObjectHandlePolicy() = 0;
};
}

struct ScriptMessageContext
{
    TESForm* object;
    BSScript::IVirtualMachine* vm;
};

struct lambda_6a687ddff64d23766f697065ce3dd808
{
    const ScriptMessageContext* context;
    const char* message;
    void operator()(BSFixedString& arMessage) const;
};

extern "C" __declspec(thread) unsigned int etMemContextS;

class MemoryContextScope
{
public:
    explicit MemoryContextScope(unsigned int context)
        : previous(etMemContextS)
    {
        etMemContextS = context;
    }

    ~MemoryContextScope() { etMemContextS = previous; }

private:
    unsigned int previous;
};

extern const BSFixedString sNoneObjNameC;
extern const char str_empty[];
extern const char str_s_s_12[];

// src: PC_PDB_2019 0x14135d050
void lambda_6a687ddff64d23766f697065ce3dd808::operator()(BSFixedString& arMessage) const
{
    BSFixedString objectName;
    const ScriptMessageContext* script = context;
    {
        MemoryContextScope scope(0x12);
        const BSScript::IObjectHandlePolicy* policy = script->vm->GetObjectHandlePolicy();
        const TESForm* object = script->object;

        if (object)
        {
            const uint64_t handle = policy->GetHandleForObject(object->cFormType, object);
            policy->ConvertHandleToString(handle, objectName);
        }
        else
        {
            objectName = sNoneObjNameC;
        }
    }

    char messageBuffer[260];
    strncpy_s(messageBuffer, sizeof(messageBuffer), message, sizeof(messageBuffer) - 1);
    messageBuffer[sizeof(messageBuffer) - 1] = '\0';

    BSStringT<char, 520, FixedLengthMemoryManagementPol> errorBuffer;
    errorBuffer.data = 0;
    errorBuffer.length = 0;
    errorBuffer.capacity = 0;
    errorBuffer.SPrintF(str_s_s_12, objectName.QString(), messageBuffer);
    arMessage = errorBuffer.data ? errorBuffer.data : str_empty;
    errorBuffer.data = 0;
}
}   // namespace ns_BGSGameScriptUtils_lambda_4ae70dc3_operator_call

// @f4 0x14135d310  game/script/BGSGameScriptUtils.cpp:324
namespace ns_BGSGameScriptUtils_lambda_d889a3e5_operator_call {
// src: PC_PDB_2019 0x14135d310

class BSFixedString {
public:
    const char* m_data;

    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& rhs);
    BSFixedString& operator=(const char* rhs);
    const char* QString() const;
};


template <typename CharT, uint32_t Size, typename MemPol>
class BSStringT {
public:
    CharT m_buffer[Size];
    CharT* m_data;
    uint16_t m_size;
    uint16_t m_capacity;

    BSStringT() : m_data(nullptr), m_size(0), m_capacity(0) {}
    ~BSStringT() { m_data = nullptr; }

    int SPrintF(const char* fmt, ...);

    const char* Get() const {
        return m_data ? m_data : "";
    }
};

struct IObjectHandlePolicy {
    virtual ~IObjectHandlePolicy();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void vfn06();
    virtual uint64_t GetHandleForObject(uint32_t typeID, const void* obj);
    virtual void vfn08();
    virtual void vfn09();
    virtual void vfn0a();
    virtual void vfn0b();
    virtual void vfn0c();
    virtual void vfn0d();
    virtual void vfn0e();
    virtual void ConvertHandleToString(uint64_t handle, BSFixedString& out);
};

struct IVirtualMachine {
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void vfn06();
    virtual void vfn07();
    virtual void vfn08();
    virtual void vfn09();
    virtual void vfn0a();
    virtual void vfn0b();
    virtual void vfn0c();
    virtual void vfn0d();
    virtual void vfn0e();
    virtual void vfn0f();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual void vfn16();
    virtual void vfn17();
    virtual void vfn18();
    virtual void vfn19();
    virtual void vfn1a();
    virtual void vfn1b();
    virtual void vfn1c();
    virtual void vfn1d();
    virtual void vfn1e();
    virtual void vfn1f();
    virtual void vfn20();
    virtual void vfn21();
    virtual void vfn22();
    virtual void vfn23();
    virtual void vfn24();
    virtual void vfn25();
    virtual void vfn26();
    virtual void vfn27();
    virtual void vfn28();
    virtual void vfn29();
    virtual void vfn2a();
    virtual void vfn2b();
    virtual void vfn2c();
    virtual void vfn2d();
    virtual void vfn2e();
    virtual void vfn2f();
    virtual void vfn30();
    virtual void vfn31();
    virtual void vfn32();
    virtual IObjectHandlePolicy* GetHandlePolicy();
};

struct ScriptObjectContext {
    void* obj;
    IVirtualMachine* vm;
};

struct FormatScriptMessageLambda {
    ScriptObjectContext* context;
    const char* message;
};

extern BSFixedString sNoneObjNameC;
extern __declspec(thread) int32_t etMemContextS;

struct ScopedAllocContext {
    int32_t previous;

    explicit ScopedAllocContext(int32_t next) {
        previous = etMemContextS;
        etMemContextS = next;
    }

    ~ScopedAllocContext() {
        etMemContextS = previous;
    }
};

void BGSGameScriptUtils_lambda_d889a3e5_operator_call(FormatScriptMessageLambda* self, BSFixedString& arMessage) {
    BSFixedString objectName;
    {
        ScriptObjectContext* ctx = self->context;
        ScopedAllocContext allocScope(18);
        IObjectHandlePolicy* policy = ctx->vm->GetHandlePolicy();
        if (ctx->obj) {
            uint64_t handle = policy->GetHandleForObject(160, ctx->obj);
            policy->ConvertHandleToString(handle, objectName);
        } else {
            objectName = sNoneObjNameC;
        }
    }

    char errorBuffer[260];
    strncpy_s(errorBuffer, sizeof(errorBuffer), self->message, 259);
    errorBuffer[259] = '\0';

    BSStringT<char, 520, FixedLengthMemoryManagementPol> messageBuffer;
    messageBuffer.SPrintF("%s: %s.", objectName.QString(), errorBuffer);
    arMessage = messageBuffer.Get();
}
}   // namespace ns_BGSGameScriptUtils_lambda_d889a3e5_operator_call

// @f4 0x141361e30  bsscript/BSScriptIVirtualMachine.h:548
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_49_uint {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Slot16();
    virtual void Slot17();
    virtual void CreateStruct();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void BindNativeMethod();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Slot25();
    virtual void Slot26();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void GetSavePatcherInterface();
    virtual void RegisterForLogEvent();
    virtual void UnregisterForLogEvent();
    virtual void RegisterForStatsEvent();
    virtual void UnregisterForStatsEvent();
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
public:
    void PostErrorToLogger(const char* text, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void IVirtualMachine::PostErrorToLogger(const char* aFunctorOrString, uint32_t aStackID, uint32_t aSeverity)
{
    ErrorMessage message(aFunctorOrString);
    Report(&message, aStackID, aSeverity);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_49_uint

// @f4 0x141361ec0  bsscript/BSScriptIVirtualMachine.h:548
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_50_uint {

class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Slot16();
    virtual void Slot17();
    virtual void CreateStruct();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void BindNativeMethod();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Slot25();
    virtual void Slot26();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void GetSavePatcherInterface();
    virtual void RegisterForLogEvent();
    virtual void UnregisterForLogEvent();
    virtual void RegisterForStatsEvent();
    virtual void UnregisterForStatsEvent();
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
public:
    void PostErrorToLogger(const char* text, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void IVirtualMachine::PostErrorToLogger(const char* aFunctorOrString, uint32_t aStackID, uint32_t aSeverity)
{
    ErrorMessage message(aFunctorOrString);
    Report(&message, aStackID, aSeverity);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_50_uint

// @f4 0x141361f50  bsscript/BSScriptIVirtualMachine.h:548
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_68 {

class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Slot16();
    virtual void Slot17();
    virtual void CreateStruct();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void BindNativeMethod();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Slot25();
    virtual void Slot26();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void GetSavePatcherInterface();
    virtual void RegisterForLogEvent();
    virtual void UnregisterForLogEvent();
    virtual void RegisterForStatsEvent();
    virtual void UnregisterForStatsEvent();
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
public:
    void PostErrorToLogger(const char* text, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void IVirtualMachine::PostErrorToLogger(const char* aFunctorOrString, uint32_t aStackID, uint32_t aSeverity)
{
    ErrorMessage message(aFunctorOrString);
    Report(&message, aStackID, aSeverity);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_68

// @f4 0x1413620e0  bsscript/BSScriptIVirtualMachine.h:548
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_4ae70dc3 {

class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_4ae70dc3_vftable;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_4ae70dc3_vftable;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Slot16();
    virtual void Slot17();
    virtual void CreateStruct();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void BindNativeMethod();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Slot25();
    virtual void Slot26();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void GetSavePatcherInterface();
    virtual void RegisterForLogEvent();
    virtual void UnregisterForLogEvent();
    virtual void RegisterForStatsEvent();
    virtual void UnregisterForStatsEvent();
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
public:
    void PostErrorToLogger(const char* text, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void IVirtualMachine::PostErrorToLogger(const char* aFunctorOrString, uint32_t aStackID, uint32_t aSeverity)
{
    ErrorMessage message(aFunctorOrString);
    Report(&message, aStackID, aSeverity);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_4ae70dc3

// @f4 0x141362170  bsscript/BSScriptIVirtualMachine.h:548
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_7294799d {

class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_7294799d_vftable;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_7294799d_vftable;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Slot16();
    virtual void Slot17();
    virtual void CreateStruct();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void BindNativeMethod();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Slot25();
    virtual void Slot26();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void GetSavePatcherInterface();
    virtual void RegisterForLogEvent();
    virtual void UnregisterForLogEvent();
    virtual void RegisterForStatsEvent();
    virtual void UnregisterForStatsEvent();
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
public:
    void PostErrorToLogger(const char* text, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void IVirtualMachine::PostErrorToLogger(const char* aFunctorOrString, uint32_t aStackID, uint32_t aSeverity)
{
    ErrorMessage message(aFunctorOrString);
    Report(&message, aStackID, aSeverity);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_7294799d

// @f4 0x141362310  bsscript/BSScriptIVirtualMachine.h:548
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_d889a3e5 {

class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_d889a3e5_vftable;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_d889a3e5_vftable;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Slot16();
    virtual void Slot17();
    virtual void CreateStruct();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void BindNativeMethod();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Slot25();
    virtual void Slot26();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void GetSavePatcherInterface();
    virtual void RegisterForLogEvent();
    virtual void UnregisterForLogEvent();
    virtual void RegisterForStatsEvent();
    virtual void UnregisterForStatsEvent();
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
public:
    void PostErrorToLogger(const char* text, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void IVirtualMachine::PostErrorToLogger(const char* aFunctorOrString, uint32_t aStackID, uint32_t aSeverity)
{
    ErrorMessage message(aFunctorOrString);
    Report(&message, aStackID, aSeverity);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_d889a3e5

// @f4 0x141367e90  game/script/BGSGameScriptUtils.cpp:282
namespace ns_GameScript_StoryEventArguments_operator_call_FormStoryEventArgConverter_EmptyStoryEventArgConverter {
extern __declspec(thread) int etMemContextS;   // current memory context

// stand-in for the scoped memory-context switch (as verified 0x14066dc80)
struct AutoMemContext
{
    AutoMemContext(int aiContext) : iOld(etMemContextS) { etMemContextS = aiContext; }
    ~AutoMemContext() { etMemContextS = iOld; }
    int iOld;
};

namespace BSScript
{
    class IVirtualMachine;

    class TypeInfo
    {
    public:
        TypeInfo() : uiData(0) { eType = 0; }

        union
        {
            unsigned int eType;
            unsigned __int64 uiData;
        };
    };

    class Variable
    {
    public:
        Variable() { kValue.p = 0; }
        ~Variable() { Cleanup(); }

        Variable& operator=(const Variable& arOther)
        {
            Assign(arOther);
            return *this;
        }
        Variable& operator=(Variable&& arOther)
        {
            TypeInfo kTmpType = arOther.kType;
            arOther.kType = kType;
            kType = kTmpType;
            void* pTmp = arOther.kValue.p;
            arOther.kValue.p = kValue.p;
            kValue.p = pTmp;
            return *this;
        }

    private:
        void Cleanup();
        void Assign(const Variable& arOther);

        TypeInfo kType;   // 00
        union
        {
            int i;
            unsigned int u;
            float f;
            bool b;
            void* p;
        } kValue;         // 08
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int auiSize);
    // the data pointer goes through a local first: this decides that the game sets up the element address (rcx)
    // before the noneVar address (rdx) at the inlined Assign calls
    T& operator[](unsigned int auiIndex)
    {
        T* pData = static_cast<T*>(this->data);
        return pData[auiIndex];
    }
};


class BGSStoryEvent
{
public:
    BGSKeyword* QKeyword(unsigned int auiIndex) const;
};

// BSScript::Internal::CreateVarFromValue<TESForm>
BSScript::Variable BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptUtils(TESForm* apValue, BSScript::IVirtualMachine& arVM);

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (BSScript_Variable_QNoneValue_noneVar), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();

namespace GameScript
{
    namespace
    {
        class FormStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent& arEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar) const
            {
                BSScript::Variable kVar = BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptUtils(arEvent.QKeyword(uiIndex), arVM);
                arVar = static_cast<BSScript::Variable&&>(kVar);
            }

            unsigned int uiIndex;   // 00
        };

        class EmptyStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent&, BSScript::IVirtualMachine&, BSScript::Variable& arVar) const
            {
                if (!(BSScript_Variable_QNoneValue_local_static_guard & 1))
                {
                    BSScript_Variable_QNoneValue_local_static_guard |= 1;
                    ::new (&BSScript_Variable_QNoneValue_noneVar) BSScript::Variable;
                    atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
                }
                arVar = BSScript_Variable_QNoneValue_noneVar;
            }
        };

        // StoryEventArguments<Form, Empty, Empty, Empty, Empty, Empty>
        class LocalStoryEventArguments
        {
        public:
            bool GameScript_StoryEventArguments_operator_call_FormStoryEventArgConverter_EmptyStoryEventArgConverter(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const;

            FormStoryEventArgConverter kArg1;       // 00
            EmptyStoryEventArgConverter kArg2;      // 04
            EmptyStoryEventArgConverter kArg3;      // 05
            EmptyStoryEventArgConverter kArg4;      // 06
            EmptyStoryEventArgConverter kArg5;      // 07
            EmptyStoryEventArgConverter kArg6;      // 08
            const BGSStoryEvent& rEvent;            // 10
            BSScript::IVirtualMachine& rVM;         // 18
            unsigned int uiNumArgs;                 // 20
        };

        // src: PC_PDB_2019 0x141367e90 (StoryEventArguments<...>::operator())
        bool LocalStoryEventArguments::GameScript_StoryEventArguments_operator_call_FormStoryEventArgConverter_EmptyStoryEventArgConverter(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const
        {
            AutoMemContext kContext(0x12);
            arArgs.SetSize(uiNumArgs);
            kArg1.ConvertVariable(rEvent, rVM, arArgs[0]);
            if (uiNumArgs > 1)
                kArg2.ConvertVariable(rEvent, rVM, arArgs[1]);
            if (uiNumArgs > 2)
                kArg3.ConvertVariable(rEvent, rVM, arArgs[2]);
            if (uiNumArgs > 3)
                kArg4.ConvertVariable(rEvent, rVM, arArgs[3]);
            if (uiNumArgs > 4)
                kArg5.ConvertVariable(rEvent, rVM, arArgs[4]);
            if (uiNumArgs > 5)
                kArg6.ConvertVariable(rEvent, rVM, arArgs[5]);
            return true;
        }
    }
}
}   // namespace ns_GameScript_StoryEventArguments_operator_call_FormStoryEventArgConverter_EmptyStoryEventArgConverter

// @f4 0x1413680e0  game/script/BGSGameScriptUtils.cpp:282
namespace ns_GameScript_StoryEventArguments_operator_call_KeywordStoryEventArgConverter {
extern __declspec(thread) int etMemContextS;   // current memory context

// stand-in for the scoped memory-context switch (as verified 0x14066dc80)
struct AutoMemContext
{
    AutoMemContext(int aiContext) : iOld(etMemContextS) { etMemContextS = aiContext; }
    ~AutoMemContext() { etMemContextS = iOld; }
    int iOld;
};

namespace BSScript
{
    class IVirtualMachine;

    class TypeInfo
    {
    public:
        TypeInfo() : uiData(0) { eType = 0; }

        union
        {
            unsigned int eType;
            unsigned __int64 uiData;
        };
    };

    class Variable
    {
    public:
        Variable() { kValue.p = 0; }
        ~Variable() { Cleanup(); }

        Variable& operator=(const Variable& arOther)
        {
            Assign(arOther);
            return *this;
        }
        Variable& operator=(Variable&& arOther)
        {
            TypeInfo kTmpType = arOther.kType;
            arOther.kType = kType;
            kType = kTmpType;
            void* pTmp = arOther.kValue.p;
            arOther.kValue.p = kValue.p;
            kValue.p = pTmp;
            return *this;
        }

    private:
        void Cleanup();
        void Assign(const Variable& arOther);

        TypeInfo kType;   // 00
        union
        {
            int i;
            unsigned int u;
            float f;
            bool b;
            void* p;
        } kValue;         // 08
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int auiSize);
    // the data pointer goes through a local first: this decides that the game sets up the element address (rcx)
    // before the noneVar address (rdx) at the three inlined Assign calls
    T& operator[](unsigned int auiIndex)
    {
        T* pData = static_cast<T*>(this->data);
        return pData[auiIndex];
    }
};

class BGSLocation : public TESForm
{
};

// BSScript::Internal::CreateVarFromValue<BGSLocation>
BSScript::Variable BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(BGSLocation* apValue, BSScript::IVirtualMachine& arVM);

class BGSKeyword : public TESForm
{
};

// BSScript::Internal::CreateVarFromValue<BGSKeyword>
BSScript::Variable BSScript_Internal_CreateVarFromValue_BGSKeyword(BGSKeyword* apValue, BSScript::IVirtualMachine& arVM);

class BGSStoryEvent
{
public:
    TESForm* QForm(unsigned int auiIndex) const;
    BGSKeyword* QKeyword(unsigned int auiIndex) const;   // unnamed keyword query (8 bytes; no name in the shared symbol map)
};

namespace GameScript
{
    namespace
    {
        class LocationStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent& arEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar) const
            {
                BSScript::Variable kVar = BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(static_cast<BGSLocation*>(arEvent.QForm(uiIndex)), arVM);
                arVar = static_cast<BSScript::Variable&&>(kVar);
            }

            unsigned int uiIndex;   // 00
        };

        class KeywordStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent& arEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar) const
            {
                BSScript::Variable kVar = BSScript_Internal_CreateVarFromValue_BGSKeyword(arEvent.QKeyword(uiIndex), arVM);
                arVar = static_cast<BSScript::Variable&&>(kVar);
            }

            unsigned int uiIndex;   // 00
        };

        class RefStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent& arEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar) const;

            unsigned int uiIndex;   // 00
        };

        class UIntStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent& arEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar) const;

            unsigned int uiIndex;   // 00
        };

        // StoryEventArguments<Keyword, Location, Ref, Ref, UInt, UInt>
        class LocalStoryEventArguments
        {
        public:
            bool GameScript_StoryEventArguments_operator_call_KeywordStoryEventArgConverter(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const;

            KeywordStoryEventArgConverter kArg1;   // 00
            LocationStoryEventArgConverter kArg2;   // 04
            RefStoryEventArgConverter kArg3;   // 08
            RefStoryEventArgConverter kArg4;   // 0C
            UIntStoryEventArgConverter kArg5;   // 10
            UIntStoryEventArgConverter kArg6;   // 14
            const BGSStoryEvent& rEvent;   // 18
            BSScript::IVirtualMachine& rVM;   // 20
            unsigned int uiNumArgs;   // 28
        };

        // src: PC_PDB_2019 0x1413680e0 (StoryEventArguments<...>::operator())
        bool LocalStoryEventArguments::GameScript_StoryEventArguments_operator_call_KeywordStoryEventArgConverter(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const
        {
            AutoMemContext kContext(0x12);
            arArgs.SetSize(uiNumArgs);
            kArg1.ConvertVariable(rEvent, rVM, arArgs[0]);
            if (uiNumArgs > 1)
                kArg2.ConvertVariable(rEvent, rVM, arArgs[1]);
            if (uiNumArgs > 2)
                kArg3.ConvertVariable(rEvent, rVM, arArgs[2]);
            if (uiNumArgs > 3)
                kArg4.ConvertVariable(rEvent, rVM, arArgs[3]);
            if (uiNumArgs > 4)
                kArg5.ConvertVariable(rEvent, rVM, arArgs[4]);
            if (uiNumArgs > 5)
                kArg6.ConvertVariable(rEvent, rVM, arArgs[5]);
            return true;
        }
    }
}
}   // namespace ns_GameScript_StoryEventArguments_operator_call_KeywordStoryEventArgConverter

// @f4 0x141368280  game/script/BGSGameScriptUtils.cpp:282
namespace ns_GameScript_StoryEventArguments_operator_call_LocationStoryEventArgConverter_EmptyStoryEventArgConverter {
extern __declspec(thread) int etMemContextS;   // current memory context

// stand-in for the scoped memory-context switch (as verified 0x14066dc80)
struct AutoMemContext
{
    AutoMemContext(int aiContext) : iOld(etMemContextS) { etMemContextS = aiContext; }
    ~AutoMemContext() { etMemContextS = iOld; }
    int iOld;
};

namespace BSScript
{
    class IVirtualMachine;

    class TypeInfo
    {
    public:
        TypeInfo() : uiData(0) { eType = 0; }

        union
        {
            unsigned int eType;
            unsigned __int64 uiData;
        };
    };

    class Variable
    {
    public:
        Variable() { kValue.p = 0; }
        ~Variable() { Cleanup(); }

        Variable& operator=(const Variable& arOther)
        {
            Assign(arOther);
            return *this;
        }
        Variable& operator=(Variable&& arOther)
        {
            TypeInfo kTmpType = arOther.kType;
            arOther.kType = kType;
            kType = kTmpType;
            void* pTmp = arOther.kValue.p;
            arOther.kValue.p = kValue.p;
            kValue.p = pTmp;
            return *this;
        }

    private:
        void Cleanup();
        void Assign(const Variable& arOther);

        TypeInfo kType;   // 00
        union
        {
            int i;
            unsigned int u;
            float f;
            bool b;
            void* p;
        } kValue;         // 08
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int auiSize);
    // the data pointer goes through a local first: this decides that the game sets up the element address (rcx)
    // before the noneVar address (rdx) at the inlined Assign calls
    T& operator[](unsigned int auiIndex)
    {
        T* pData = static_cast<T*>(this->data);
        return pData[auiIndex];
    }
};



// BSScript::Internal::CreateVarFromValue<BGSLocation>
BSScript::Variable BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(BGSLocation* apValue, BSScript::IVirtualMachine& arVM);

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (BSScript_Variable_QNoneValue_noneVar), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();

namespace GameScript
{
    namespace
    {
        class LocationStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent& arEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar) const
            {
                BSScript::Variable kVar = BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(static_cast<BGSLocation*>(arEvent.QForm(uiIndex)), arVM);
                arVar = static_cast<BSScript::Variable&&>(kVar);
            }

            unsigned int uiIndex;   // 00
        };

        class EmptyStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent&, BSScript::IVirtualMachine&, BSScript::Variable& arVar) const
            {
                if (!(BSScript_Variable_QNoneValue_local_static_guard & 1))
                {
                    BSScript_Variable_QNoneValue_local_static_guard |= 1;
                    ::new (&BSScript_Variable_QNoneValue_noneVar) BSScript::Variable;
                    atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
                }
                arVar = BSScript_Variable_QNoneValue_noneVar;
            }
        };

        // StoryEventArguments<Location, Empty, Empty, Empty, Empty, Empty>
        class LocalStoryEventArguments
        {
        public:
            bool GameScript_StoryEventArguments_operator_call_LocationStoryEventArgConverter_EmptyStoryEventArgConverter(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const;

            LocationStoryEventArgConverter kArg1;   // 00
            EmptyStoryEventArgConverter kArg2;      // 04
            EmptyStoryEventArgConverter kArg3;      // 05
            EmptyStoryEventArgConverter kArg4;      // 06
            EmptyStoryEventArgConverter kArg5;      // 07
            EmptyStoryEventArgConverter kArg6;      // 08
            const BGSStoryEvent& rEvent;            // 10
            BSScript::IVirtualMachine& rVM;         // 18
            unsigned int uiNumArgs;                 // 20
        };

        // src: PC_PDB_2019 0x141368280 (StoryEventArguments<...>::operator())
        bool LocalStoryEventArguments::GameScript_StoryEventArguments_operator_call_LocationStoryEventArgConverter_EmptyStoryEventArgConverter(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const
        {
            AutoMemContext kContext(0x12);
            arArgs.SetSize(uiNumArgs);
            kArg1.ConvertVariable(rEvent, rVM, arArgs[0]);
            if (uiNumArgs > 1)
                kArg2.ConvertVariable(rEvent, rVM, arArgs[1]);
            if (uiNumArgs > 2)
                kArg3.ConvertVariable(rEvent, rVM, arArgs[2]);
            if (uiNumArgs > 3)
                kArg4.ConvertVariable(rEvent, rVM, arArgs[3]);
            if (uiNumArgs > 4)
                kArg5.ConvertVariable(rEvent, rVM, arArgs[4]);
            if (uiNumArgs > 5)
                kArg6.ConvertVariable(rEvent, rVM, arArgs[5]);
            return true;
        }
    }
}
}   // namespace ns_GameScript_StoryEventArguments_operator_call_LocationStoryEventArgConverter_EmptyStoryEventArgConverter

// @f4 0x1413684d0  game/script/BGSGameScriptUtils.cpp:282
namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils {
extern __declspec(thread) int etMemContextS;   // current memory context

// stand-in for the scoped memory-context switch (as verified 0x14066dc80)
struct AutoMemContext
{
    AutoMemContext(int aiContext) : iOld(etMemContextS) { etMemContextS = aiContext; }
    ~AutoMemContext() { etMemContextS = iOld; }
    int iOld;
};

namespace BSScript
{
    class IVirtualMachine;

    class TypeInfo
    {
    public:
        TypeInfo() : uiData(0) { eType = 0; }

        union
        {
            unsigned int eType;
            unsigned __int64 uiData;
        };
    };

    class Variable
    {
    public:
        Variable() { kValue.p = 0; }
        ~Variable() { Cleanup(); }

        Variable& operator=(const Variable& arOther)
        {
            Assign(arOther);
            return *this;
        }
        Variable& operator=(Variable&& arOther)
        {
            TypeInfo kTmpType = arOther.kType;
            arOther.kType = kType;
            kType = kTmpType;
            void* pTmp = arOther.kValue.p;
            arOther.kValue.p = kValue.p;
            kValue.p = pTmp;
            return *this;
        }

    private:
        void Cleanup();
        void Assign(const Variable& arOther);

        TypeInfo kType;   // 00
        union
        {
            int i;
            unsigned int u;
            float f;
            bool b;
            void* p;
        } kValue;         // 08
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int auiSize);
    // the data pointer goes through a local first: this decides that the game sets up the element address (rcx)
    // before the noneVar address (rdx) at the three inlined Assign calls
    T& operator[](unsigned int auiIndex)
    {
        T* pData = static_cast<T*>(this->data);
        return pData[auiIndex];
    }
};

class BGSLocation : public TESForm
{
};

// BSScript::Internal::CreateVarFromValue<BGSLocation>
BSScript::Variable BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(BGSLocation* apValue, BSScript::IVirtualMachine& arVM);

class BGSKeyword : public TESForm
{
};

// BSScript::Internal::CreateVarFromValue<TESForm>
BSScript::Variable BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptUtils(TESForm* apValue, BSScript::IVirtualMachine& arVM);

class BGSStoryEvent
{
public:
    TESForm* QForm(unsigned int auiIndex) const;
    BGSKeyword* QKeyword(unsigned int auiIndex) const;
};

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (BSScript_Variable_QNoneValue_noneVar), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();

namespace GameScript
{
    namespace
    {
        class LocationStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent& arEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar) const
            {
                BSScript::Variable kVar = BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(static_cast<BGSLocation*>(arEvent.QForm(uiIndex)), arVM);
                arVar = static_cast<BSScript::Variable&&>(kVar);
            }

            unsigned int uiIndex;   // 00
        };

        class FormStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent& arEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar) const
            {
                BSScript::Variable kVar = BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptUtils(arEvent.QKeyword(uiIndex), arVM);
                arVar = static_cast<BSScript::Variable&&>(kVar);
            }

            unsigned int uiIndex;   // 00
        };

        class EmptyStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent&, BSScript::IVirtualMachine&, BSScript::Variable& arVar) const
            {
                if (!(BSScript_Variable_QNoneValue_local_static_guard & 1))
                {
                    BSScript_Variable_QNoneValue_local_static_guard |= 1;
                    ::new (&BSScript_Variable_QNoneValue_noneVar) BSScript::Variable;
                    atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
                }
                arVar = BSScript_Variable_QNoneValue_noneVar;
            }
        };

        // StoryEventArguments<Location, Form, Empty, Empty, Empty, Empty>
        class LocalStoryEventArguments
        {
        public:
            bool GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const;

            LocationStoryEventArgConverter kArg1;   // 00
            FormStoryEventArgConverter kArg2;   // 04
            EmptyStoryEventArgConverter kArg3;   // 08
            EmptyStoryEventArgConverter kArg4;   // 09
            EmptyStoryEventArgConverter kArg5;   // 0A
            EmptyStoryEventArgConverter kArg6;   // 0B
            const BGSStoryEvent& rEvent;   // 10
            BSScript::IVirtualMachine& rVM;   // 18
            unsigned int uiNumArgs;   // 20
        };

        // src: PC_PDB_2019 0x1413684d0 (StoryEventArguments<...>::operator())
        bool LocalStoryEventArguments::GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const
        {
            AutoMemContext kContext(0x12);
            arArgs.SetSize(uiNumArgs);
            kArg1.ConvertVariable(rEvent, rVM, arArgs[0]);
            if (uiNumArgs > 1)
                kArg2.ConvertVariable(rEvent, rVM, arArgs[1]);
            if (uiNumArgs > 2)
                kArg3.ConvertVariable(rEvent, rVM, arArgs[2]);
            if (uiNumArgs > 3)
                kArg4.ConvertVariable(rEvent, rVM, arArgs[3]);
            if (uiNumArgs > 4)
                kArg5.ConvertVariable(rEvent, rVM, arArgs[4]);
            if (uiNumArgs > 5)
                kArg6.ConvertVariable(rEvent, rVM, arArgs[5]);
            return true;
        }
    }
}
}   // namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils

// @f4 0x141368730  game/script/BGSGameScriptUtils.cpp:282
namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_2 {
extern __declspec(thread) int etMemContextS;   // current memory context

// stand-in for the scoped memory-context switch (as verified 0x14066dc80)
struct AutoMemContext
{
    AutoMemContext(int aiContext) : iOld(etMemContextS) { etMemContextS = aiContext; }
    ~AutoMemContext() { etMemContextS = iOld; }
    int iOld;
};

namespace BSScript
{
    class IVirtualMachine;

    class TypeInfo
    {
    public:
        TypeInfo() : uiData(0) { eType = 0; }

        union
        {
            unsigned int eType;
            unsigned __int64 uiData;
        };
    };

    class Variable
    {
    public:
        Variable() { kValue.p = 0; }
        ~Variable() { Cleanup(); }

        Variable& operator=(const Variable& arOther)
        {
            Assign(arOther);
            return *this;
        }
        Variable& operator=(Variable&& arOther)
        {
            TypeInfo kTmpType = arOther.kType;
            arOther.kType = kType;
            kType = kTmpType;
            void* pTmp = arOther.kValue.p;
            arOther.kValue.p = kValue.p;
            kValue.p = pTmp;
            return *this;
        }

    private:
        void Cleanup();
        void Assign(const Variable& arOther);

        TypeInfo kType;   // 00
        union
        {
            int i;
            unsigned int u;
            float f;
            bool b;
            void* p;
        } kValue;         // 08
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int auiSize);
    // the data pointer goes through a local first: this decides that the game sets up the element address (rcx)
    // before the noneVar address (rdx) at the three inlined Assign calls
    T& operator[](unsigned int auiIndex)
    {
        T* pData = static_cast<T*>(this->data);
        return pData[auiIndex];
    }
};

class BGSLocation : public TESForm
{
};

// BSScript::Internal::CreateVarFromValue<BGSLocation>
BSScript::Variable BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(BGSLocation* apValue, BSScript::IVirtualMachine& arVM);

class BGSKeyword : public TESForm
{
};

// BSScript::Internal::CreateVarFromValue<TESForm>
BSScript::Variable BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptUtils(TESForm* apValue, BSScript::IVirtualMachine& arVM);

class BGSStoryEvent
{
public:
    TESForm* QForm(unsigned int auiIndex) const;
    BGSKeyword* QKeyword(unsigned int auiIndex) const;
};

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (BSScript_Variable_QNoneValue_noneVar), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();

namespace GameScript
{
    namespace
    {
        class LocationStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent& arEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar) const
            {
                BSScript::Variable kVar = BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(static_cast<BGSLocation*>(arEvent.QForm(uiIndex)), arVM);
                arVar = static_cast<BSScript::Variable&&>(kVar);
            }

            unsigned int uiIndex;   // 00
        };

        class FormStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent& arEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar) const
            {
                BSScript::Variable kVar = BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptUtils(arEvent.QKeyword(uiIndex), arVM);
                arVar = static_cast<BSScript::Variable&&>(kVar);
            }

            unsigned int uiIndex;   // 00
        };

        class UIntStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent& arEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar) const;

            unsigned int uiIndex;   // 00
        };

        class EmptyStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent&, BSScript::IVirtualMachine&, BSScript::Variable& arVar) const
            {
                if (!(BSScript_Variable_QNoneValue_local_static_guard & 1))
                {
                    BSScript_Variable_QNoneValue_local_static_guard |= 1;
                    ::new (&BSScript_Variable_QNoneValue_noneVar) BSScript::Variable;
                    atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
                }
                arVar = BSScript_Variable_QNoneValue_noneVar;
            }
        };

        // StoryEventArguments<Location, Form, UInt, UInt, Empty, Empty>
        class LocalStoryEventArguments
        {
        public:
            bool GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_2(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const;

            LocationStoryEventArgConverter kArg1;   // 00
            FormStoryEventArgConverter kArg2;   // 04
            UIntStoryEventArgConverter kArg3;   // 08
            UIntStoryEventArgConverter kArg4;   // 0C
            EmptyStoryEventArgConverter kArg5;   // 10
            EmptyStoryEventArgConverter kArg6;   // 11
            const BGSStoryEvent& rEvent;   // 18
            BSScript::IVirtualMachine& rVM;   // 20
            unsigned int uiNumArgs;   // 28
        };

        // src: PC_PDB_2019 0x141368730 (StoryEventArguments<...>::operator())
        bool LocalStoryEventArguments::GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_2(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const
        {
            AutoMemContext kContext(0x12);
            arArgs.SetSize(uiNumArgs);
            kArg1.ConvertVariable(rEvent, rVM, arArgs[0]);
            if (uiNumArgs > 1)
                kArg2.ConvertVariable(rEvent, rVM, arArgs[1]);
            if (uiNumArgs > 2)
                kArg3.ConvertVariable(rEvent, rVM, arArgs[2]);
            if (uiNumArgs > 3)
                kArg4.ConvertVariable(rEvent, rVM, arArgs[3]);
            if (uiNumArgs > 4)
                kArg5.ConvertVariable(rEvent, rVM, arArgs[4]);
            if (uiNumArgs > 5)
                kArg6.ConvertVariable(rEvent, rVM, arArgs[5]);
            return true;
        }
    }
}
}   // namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_2

// @f4 0x141368930  game/script/BGSGameScriptUtils.cpp:282
namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_3 {
extern __declspec(thread) int etMemContextS;   // current memory context

// stand-in for the scoped memory-context switch (as verified 0x14066dc80)
struct AutoMemContext
{
    AutoMemContext(int aiContext) : iOld(etMemContextS) { etMemContextS = aiContext; }
    ~AutoMemContext() { etMemContextS = iOld; }
    int iOld;
};

namespace BSScript
{
    class IVirtualMachine;

    class TypeInfo
    {
    public:
        TypeInfo() : uiData(0) { eType = 0; }

        union
        {
            unsigned int eType;
            unsigned __int64 uiData;
        };
    };

    class Variable
    {
    public:
        Variable() { kValue.p = 0; }
        ~Variable() { Cleanup(); }

        Variable& operator=(const Variable& arOther)
        {
            Assign(arOther);
            return *this;
        }
        Variable& operator=(Variable&& arOther)
        {
            TypeInfo kTmpType = arOther.kType;
            arOther.kType = kType;
            kType = kTmpType;
            void* pTmp = arOther.kValue.p;
            arOther.kValue.p = kValue.p;
            kValue.p = pTmp;
            return *this;
        }

    private:
        void Cleanup();
        void Assign(const Variable& arOther);

        TypeInfo kType;   // 00
        union
        {
            int i;
            unsigned int u;
            float f;
            bool b;
            void* p;
        } kValue;         // 08
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int auiSize);
    // the data pointer goes through a local first: this decides that the game sets up the element address (rcx)
    // before the noneVar address (rdx) at the three inlined Assign calls
    T& operator[](unsigned int auiIndex)
    {
        T* pData = static_cast<T*>(this->data);
        return pData[auiIndex];
    }
};


// BSScript::Internal::CreateVarFromValue<BGSLocation>
BSScript::Variable BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(BGSLocation* apValue, BSScript::IVirtualMachine& arVM);


// Stand-ins for the function-local `static BSScript::Variable noneVar;` (BSScript_Variable_QNoneValue_noneVar), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();

namespace GameScript
{
    namespace
    {
        class LocationStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent& arEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar) const
            {
                BSScript::Variable kVar = BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(static_cast<BGSLocation*>(arEvent.QForm(uiIndex)), arVM);
                arVar = static_cast<BSScript::Variable&&>(kVar);
            }

            unsigned int uiIndex;   // 00
        };

        class RefStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent& arEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar) const;

            unsigned int uiIndex;   // 00
        };

        class EmptyStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent&, BSScript::IVirtualMachine&, BSScript::Variable& arVar) const
            {
                if (!(BSScript_Variable_QNoneValue_local_static_guard & 1))
                {
                    BSScript_Variable_QNoneValue_local_static_guard |= 1;
                    ::new (&BSScript_Variable_QNoneValue_noneVar) BSScript::Variable;
                    atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
                }
                arVar = BSScript_Variable_QNoneValue_noneVar;
            }
        };

        // StoryEventArguments<Location, Ref, Ref, Empty, Empty, Empty>
        class LocalStoryEventArguments
        {
        public:
            bool GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_3(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const;

            LocationStoryEventArgConverter kArg1;   // 00
            RefStoryEventArgConverter kArg2;   // 04
            RefStoryEventArgConverter kArg3;   // 08
            EmptyStoryEventArgConverter kArg4;   // 0C
            EmptyStoryEventArgConverter kArg5;   // 0D
            EmptyStoryEventArgConverter kArg6;   // 0E
            const BGSStoryEvent& rEvent;   // 10
            BSScript::IVirtualMachine& rVM;   // 18
            unsigned int uiNumArgs;   // 20
        };

        // src: PC_PDB_2019 0x141368930 (StoryEventArguments<...>::operator())
        bool LocalStoryEventArguments::GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_3(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const
        {
            AutoMemContext kContext(0x12);
            arArgs.SetSize(uiNumArgs);
            kArg1.ConvertVariable(rEvent, rVM, arArgs[0]);
            if (uiNumArgs > 1)
                kArg2.ConvertVariable(rEvent, rVM, arArgs[1]);
            if (uiNumArgs > 2)
                kArg3.ConvertVariable(rEvent, rVM, arArgs[2]);
            if (uiNumArgs > 3)
                kArg4.ConvertVariable(rEvent, rVM, arArgs[3]);
            if (uiNumArgs > 4)
                kArg5.ConvertVariable(rEvent, rVM, arArgs[4]);
            if (uiNumArgs > 5)
                kArg6.ConvertVariable(rEvent, rVM, arArgs[5]);
            return true;
        }
    }
}
}   // namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_3

// @f4 0x141368b20  game/script/BGSGameScriptUtils.cpp:282
namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_4 {
extern __declspec(thread) int etMemContextS;   // current memory context

// stand-in for the scoped memory-context switch (as verified 0x14066dc80)
struct AutoMemContext
{
    AutoMemContext(int aiContext) : iOld(etMemContextS) { etMemContextS = aiContext; }
    ~AutoMemContext() { etMemContextS = iOld; }
    int iOld;
};

namespace BSScript
{
    class IVirtualMachine;

    class TypeInfo
    {
    public:
        TypeInfo() : uiData(0) { eType = 0; }

        union
        {
            unsigned int eType;
            unsigned __int64 uiData;
        };
    };

    class Variable
    {
    public:
        Variable() { kValue.p = 0; }
        ~Variable() { Cleanup(); }

        Variable& operator=(const Variable& arOther)
        {
            Assign(arOther);
            return *this;
        }
        Variable& operator=(Variable&& arOther)
        {
            TypeInfo kTmpType = arOther.kType;
            arOther.kType = kType;
            kType = kTmpType;
            void* pTmp = arOther.kValue.p;
            arOther.kValue.p = kValue.p;
            kValue.p = pTmp;
            return *this;
        }

    private:
        void Cleanup();
        void Assign(const Variable& arOther);

        TypeInfo kType;   // 00
        union
        {
            int i;
            unsigned int u;
            float f;
            bool b;
            void* p;
        } kValue;         // 08
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int auiSize);
    // the data pointer goes through a local first: this decides that the game sets up the element address (rcx)
    // before the noneVar address (rdx) at the three inlined Assign calls
    T& operator[](unsigned int auiIndex)
    {
        T* pData = static_cast<T*>(this->data);
        return pData[auiIndex];
    }
};


// BSScript::Internal::CreateVarFromValue<BGSLocation>
BSScript::Variable BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(BGSLocation* apValue, BSScript::IVirtualMachine& arVM);


// Stand-ins for the function-local `static BSScript::Variable noneVar;` (BSScript_Variable_QNoneValue_noneVar), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();

namespace GameScript
{
    namespace
    {
        class LocationStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent& arEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar) const
            {
                BSScript::Variable kVar = BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(static_cast<BGSLocation*>(arEvent.QForm(uiIndex)), arVM);
                arVar = static_cast<BSScript::Variable&&>(kVar);
            }

            unsigned int uiIndex;   // 00
        };

        class RefStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent& arEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar) const;

            unsigned int uiIndex;   // 00
        };

        class EmptyStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent&, BSScript::IVirtualMachine&, BSScript::Variable& arVar) const
            {
                if (!(BSScript_Variable_QNoneValue_local_static_guard & 1))
                {
                    BSScript_Variable_QNoneValue_local_static_guard |= 1;
                    ::new (&BSScript_Variable_QNoneValue_noneVar) BSScript::Variable;
                    atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
                }
                arVar = BSScript_Variable_QNoneValue_noneVar;
            }
        };

        // StoryEventArguments<Location, Ref, Empty, Empty, Empty, Empty>
        class LocalStoryEventArguments
        {
        public:
            bool GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_4(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const;

            LocationStoryEventArgConverter kArg1;   // 00
            RefStoryEventArgConverter kArg2;   // 04
            EmptyStoryEventArgConverter kArg3;   // 08
            EmptyStoryEventArgConverter kArg4;   // 09
            EmptyStoryEventArgConverter kArg5;   // 0A
            EmptyStoryEventArgConverter kArg6;   // 0B
            const BGSStoryEvent& rEvent;   // 10
            BSScript::IVirtualMachine& rVM;   // 18
            unsigned int uiNumArgs;   // 20
        };

        // src: PC_PDB_2019 0x141368b20 (StoryEventArguments<...>::operator())
        bool LocalStoryEventArguments::GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_4(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const
        {
            AutoMemContext kContext(0x12);
            arArgs.SetSize(uiNumArgs);
            kArg1.ConvertVariable(rEvent, rVM, arArgs[0]);
            if (uiNumArgs > 1)
                kArg2.ConvertVariable(rEvent, rVM, arArgs[1]);
            if (uiNumArgs > 2)
                kArg3.ConvertVariable(rEvent, rVM, arArgs[2]);
            if (uiNumArgs > 3)
                kArg4.ConvertVariable(rEvent, rVM, arArgs[3]);
            if (uiNumArgs > 4)
                kArg5.ConvertVariable(rEvent, rVM, arArgs[4]);
            if (uiNumArgs > 5)
                kArg6.ConvertVariable(rEvent, rVM, arArgs[5]);
            return true;
        }
    }
}
}   // namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_4

// @f4 0x141369430  game/script/BGSGameScriptUtils.cpp:282
namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_9 {
extern __declspec(thread) int etMemContextS;   // current memory context

// stand-in for the scoped memory-context switch (as verified 0x14066dc80)
struct AutoMemContext
{
    AutoMemContext(int aiContext) : iOld(etMemContextS) { etMemContextS = aiContext; }
    ~AutoMemContext() { etMemContextS = iOld; }
    int iOld;
};

namespace BSScript
{
    class IVirtualMachine;

    class TypeInfo
    {
    public:
        TypeInfo() : uiData(0) { eType = 0; }

        union
        {
            unsigned int eType;
            unsigned __int64 uiData;
        };
    };

    class Variable
    {
    public:
        Variable() { kValue.p = 0; }
        ~Variable() { Cleanup(); }

        Variable& operator=(const Variable& arOther)
        {
            Assign(arOther);
            return *this;
        }
        Variable& operator=(Variable&& arOther)
        {
            TypeInfo kTmpType = arOther.kType;
            arOther.kType = kType;
            kType = kTmpType;
            void* pTmp = arOther.kValue.p;
            arOther.kValue.p = kValue.p;
            kValue.p = pTmp;
            return *this;
        }

    private:
        void Cleanup();
        void Assign(const Variable& arOther);

        TypeInfo kType;   // 00
        union
        {
            int i;
            unsigned int u;
            float f;
            bool b;
            void* p;
        } kValue;         // 08
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int auiSize);
    // the data pointer goes through a local first: this decides that the game sets up the element address (rcx)
    // before the noneVar address (rdx) at the three inlined Assign calls
    T& operator[](unsigned int auiIndex)
    {
        T* pData = static_cast<T*>(this->data);
        return pData[auiIndex];
    }
};



// BSScript::Internal::CreateVarFromValue<BGSLocation>
BSScript::Variable BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(BGSLocation* apValue, BSScript::IVirtualMachine& arVM);

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (BSScript_Variable_QNoneValue_noneVar), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();

namespace GameScript
{
    namespace
    {
        class RefStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent& arEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar) const;

            unsigned int uiIndex;   // 00
        };

        class LocationStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent& arEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar) const
            {
                BSScript::Variable kVar = BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(static_cast<BGSLocation*>(arEvent.QForm(uiIndex)), arVM);
                arVar = static_cast<BSScript::Variable&&>(kVar);
            }

            unsigned int uiIndex;   // 00
        };

        class EmptyStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent&, BSScript::IVirtualMachine&, BSScript::Variable& arVar) const
            {
                if (!(BSScript_Variable_QNoneValue_local_static_guard & 1))
                {
                    BSScript_Variable_QNoneValue_local_static_guard |= 1;
                    ::new (&BSScript_Variable_QNoneValue_noneVar) BSScript::Variable;
                    atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
                }
                arVar = BSScript_Variable_QNoneValue_noneVar;
            }
        };

        // StoryEventArguments<Ref, Ref, Location, Empty, Empty, Empty>
        class LocalStoryEventArguments
        {
        public:
            bool GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_9(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const;

            RefStoryEventArgConverter kArg1;        // 00
            RefStoryEventArgConverter kArg2;        // 04
            LocationStoryEventArgConverter kArg3;   // 08
            EmptyStoryEventArgConverter kArg4;      // 0C
            EmptyStoryEventArgConverter kArg5;      // 0D
            EmptyStoryEventArgConverter kArg6;      // 0E
            const BGSStoryEvent& rEvent;            // 10
            BSScript::IVirtualMachine& rVM;         // 18
            unsigned int uiNumArgs;                 // 20
        };

        // src: PC_PDB_2019 0x141369430 (StoryEventArguments<...>::operator())
        bool LocalStoryEventArguments::GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_9(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const
        {
            AutoMemContext kContext(0x12);
            arArgs.SetSize(uiNumArgs);
            kArg1.ConvertVariable(rEvent, rVM, arArgs[0]);
            if (uiNumArgs > 1)
                kArg2.ConvertVariable(rEvent, rVM, arArgs[1]);
            if (uiNumArgs > 2)
                kArg3.ConvertVariable(rEvent, rVM, arArgs[2]);
            if (uiNumArgs > 3)
                kArg4.ConvertVariable(rEvent, rVM, arArgs[3]);
            if (uiNumArgs > 4)
                kArg5.ConvertVariable(rEvent, rVM, arArgs[4]);
            if (uiNumArgs > 5)
                kArg6.ConvertVariable(rEvent, rVM, arArgs[5]);
            return true;
        }
    }
}
}   // namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_9

// @f4 0x141369d20  game/script/BGSGameScriptUtils.cpp:282
namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_14 {
// Sets the thread's memory context for its scope and restores the previous one (name is a guess).
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

class BGSStoryEvent;

namespace BSScript
{
    class IVirtualMachine;

    // The type of a script value; the low word holds the raw type for the simple types.
    class TypeInfo
    {
    public:
        enum RawType
        {
            kNone,
            kObject,
            kString,
            kInt,
            kFloat,
            kBool
        };

        TypeInfo(RawType eType) : uiRawType(0) { *&uiRawType = eType; }

        uint64_t uiRawType;
    };

    // A script value.
    class Variable
    {
    public:
        Variable() : kType(TypeInfo::kNone) { kValue.i = 0; }
        ~Variable() { Cleanup(); }

        Variable& operator=(const Variable& arRhs)
        {
            Assign(arRhs);
            return *this;
        }

        TypeInfo kType;
        union
        {
            int64_t i;
            bool b;
        } kValue;

    private:
        void Assign(const Variable& arRhs);
        void Cleanup();
    };
}


// The engine's array template, cut down to what this function uses.
template <class T, class Allocator>
class BSTArray
{
public:
    bool SetSize(uint32_t auiSize);

    T& operator[](uint32_t auiIndex) { return pData[auiIndex]; }

    uint64_t uiUnknown00;   // meaning unknown (allocator)
    T* pData;
    uint32_t uiCapacity;
    uint32_t uiSize;
    uint64_t uiUnknown18;   // meaning unknown
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

extern "C" uint64_t BSScript_Variable_QNoneValue_noneVar;
extern "C" uint64_t noneVar_uiValue;
extern "C" uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern "C" uint8_t atexit_BSScript_Variable_QNoneValue_noneVar;
void atexit_atonexit(void* arg);
void BSScript_Variable_Assign(BSScript::Variable* target, const BSScript::Variable* source);

// The engine keeps a shared None value and registers its cleanup once, on first use.
static inline void EnsureNoneVariable()
{
    uint32_t flags = BSScript_Variable_QNoneValue_local_static_guard;
    if (!(flags & 1))
    {
        BSScript_Variable_QNoneValue_noneVar = 0;
        *reinterpret_cast<uint32_t*>(&BSScript_Variable_QNoneValue_noneVar) = 0;
        noneVar_uiValue = 0;
        flags |= 1;
        BSScript_Variable_QNoneValue_local_static_guard = flags;
        atexit_atonexit(&atexit_BSScript_Variable_QNoneValue_noneVar);
    }
}

namespace GameScript
{
    namespace
    {
        // Each converter fills one script argument from the story event; uiIndex selects the event's value.
        struct RefStoryEventArgConverter
        {
            uint32_t uiIndex;
        };

        struct UIntStoryEventArgConverter
        {
            uint32_t uiIndex;
        };

        // Fills its argument with the None value.
        struct EmptyStoryEventArgConverter
        {
            void ConvertVariable(const BGSStoryEvent&, BSScript::IVirtualMachine&, BSScript::Variable& arVar) const
            {
                EnsureNoneVariable();
                BSScript_Variable_Assign(&arVar, reinterpret_cast<const BSScript::Variable*>(&BSScript_Variable_QNoneValue_noneVar));
            }
        };

        template <class A0, class A1, class A2, class A3, class A4, class A5>
        class StoryEventArguments
        {
        public:
            bool operator()(BSScrapArray<BSScript::Variable>& arArgs) const;

            A0 kArg0;
            A1 kArg1;
            A2 kArg2;
            A3 kArg3;
            A4 kArg4;
            A5 kArg5;
            const BGSStoryEvent* pEvent;
            BSScript::IVirtualMachine* pVM;   // the type is a guess: the converters make virtual calls on it
            uint32_t uiArgCount;
        };
    }
}

// The converters' out-of-line bodies (not bound in the symbol map).
void GameScript_RefStoryEventArgConverter_ConvertVariable(const GameScript::RefStoryEventArgConverter* apConverter, const BGSStoryEvent& arEvent,
                   BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar);
void GameScript_UIntStoryEventArgConverter_ConvertVariable(const GameScript::UIntStoryEventArgConverter* apConverter, const BGSStoryEvent& arEvent,
                   BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar);

namespace GameScript
{
    namespace
    {
        // src: PC_PDB_2019 0x141369d20
        template <>
        bool StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, UIntStoryEventArgConverter,
                                 UIntStoryEventArgConverter, EmptyStoryEventArgConverter,
                                 EmptyStoryEventArgConverter>::operator()(BSScrapArray<BSScript::Variable>& arArgs) const
        {
            MemoryContextScope kContext(0x12);

            arArgs.SetSize(uiArgCount);
            GameScript_RefStoryEventArgConverter_ConvertVariable(&kArg0, *pEvent, *pVM, arArgs[0]);
            if (uiArgCount > 1)
                GameScript_RefStoryEventArgConverter_ConvertVariable(&kArg1, *pEvent, *pVM, arArgs[1]);
            if (uiArgCount > 2)
                GameScript_UIntStoryEventArgConverter_ConvertVariable(&kArg2, *pEvent, *pVM, arArgs[2]);
            if (uiArgCount > 3)
                GameScript_UIntStoryEventArgConverter_ConvertVariable(&kArg3, *pEvent, *pVM, arArgs[3]);
            if (uiArgCount > 4)
            {
                BSScript::Variable* vars = arArgs.pData;
                EnsureNoneVariable();
                BSScript_Variable_Assign(&vars[4], reinterpret_cast<const BSScript::Variable*>(&BSScript_Variable_QNoneValue_noneVar));
            }
            if (uiArgCount > 5)
            {
                BSScript::Variable* vars = arArgs.pData;
                EnsureNoneVariable();
                BSScript_Variable_Assign(&vars[5], reinterpret_cast<const BSScript::Variable*>(&BSScript_Variable_QNoneValue_noneVar));
            }
            return true;
        }
    }
}
}   // namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_14

// @f4 0x14136a290  game/script/BGSGameScriptUtils.cpp:282
namespace ns_GameScript_StoryEventArguments_operator_call_RefStoryEventArgConverter_FormStoryEventArgConverter {
// src: PC_PDB_2019 0x14136a290
// GameScript::StoryEventArguments<Ref,Form,Empty,Empty,Empty,Empty>::operator()(BSScrapArray<BSScript::Variable>&) const
extern __declspec(thread) int32_t etMemContextS; // src: reasoned (TLS memory context)

struct BGSKeyword;
struct BGSStoryEvent;
BGSKeyword* BGSStoryEvent_QForm(const BGSStoryEvent* self, uint32_t idx); // BGSStoryEvent::QKeyword

namespace BSScript {
class Variable {
private:
  void Assign(const Variable& other);
public:
  void operator=(const Variable& other) { Assign(other); }
private:
  void Cleanup();
public:
  ~Variable() { Cleanup(); }
  struct TypeInfo { union { uint64_t bits; uint32_t rawType; }; } varType;
  uint64_t value;
};
}
using BSScript::Variable;

Variable BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptUtils(BGSKeyword* form, void* vm);       // CreateVarFromValue<TESForm>

struct ScrapStorage { // BSScrapArray<BSScript::Variable>
  void* heap;
  Variable* data;
  uint32_t capacity;
};
struct VarArray : ScrapStorage, BSTArrayBase {};
bool BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(VarArray* self, uint32_t n); // BSTArray::SetSize

struct StoryEventArgs { // src: reasoned
  uint32_t referenceIndex;
  uint32_t keywordIndex;
  uint8_t emptyConverters[4];
  BGSStoryEvent* event;
  void* vm;
  uint32_t argCount;
};
void GameScript_RefStoryEventArgConverter_ConvertVariable(const StoryEventArgs* self, BGSStoryEvent* event, void* vm, Variable* out); // RefStoryEventArgConverter::ConvertVariable

extern Variable BSScript_Variable_QNoneValue_noneVar; // noneVar
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard; // src: reasoned (noneVar init guard)
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar(); // src: reasoned (noneVar atexit dtor)
extern "C" int __cdecl atexit(void (__cdecl*)(void));

template<unsigned Index>
static inline void EmptyConvert(Variable* data)
{
  uint32_t guard = BSScript_Variable_QNoneValue_local_static_guard;
  if (!(guard & 1)) {
    BSScript_Variable_QNoneValue_noneVar.varType.bits = 0;
    BSScript_Variable_QNoneValue_noneVar.varType.rawType = 0;
    BSScript_Variable_QNoneValue_noneVar.value = 0;
    BSScript_Variable_QNoneValue_local_static_guard = guard | 1;
    atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
  }
  data[Index] = BSScript_Variable_QNoneValue_noneVar;
}

struct ContextScope {
  int32_t previous;
  explicit ContextScope(int32_t next) : previous(etMemContextS) { etMemContextS = next; }
  ~ContextScope() { etMemContextS = previous; }
};
bool GameScript_StoryEventArguments_operator_call_RefStoryEventArgConverter_FormStoryEventArgConverter(const StoryEventArgs* self, VarArray* arArgs)
{
  ContextScope scope(0x12);
  BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(arArgs, self->argCount);
  GameScript_RefStoryEventArgConverter_ConvertVariable(self, self->event, self->vm, arArgs->data);
  if (self->argCount > 1) {
    Variable* dst = arArgs->data;
    void* vm = self->vm;
    Variable tmp = BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptUtils(BGSStoryEvent_QForm(self->event, self->keywordIndex), vm);
    Variable::TypeInfo newType = tmp.varType;
    tmp.varType = dst[1].varType;
    uint64_t newValue = tmp.value;
    dst[1].varType = newType;
    uint64_t oldValue = dst[1].value;
    dst[1].value = newValue;
    tmp.value = oldValue;
  }
  if (self->argCount > 2) EmptyConvert<2>(arArgs->data);
  if (self->argCount > 3) EmptyConvert<3>(arArgs->data);
  if (self->argCount > 4) EmptyConvert<4>(arArgs->data);
  if (self->argCount > 5) EmptyConvert<5>(arArgs->data);
  return true;
}
}   // namespace ns_GameScript_StoryEventArguments_operator_call_RefStoryEventArgConverter_FormStoryEventArgConverter

// @f4 0x14136a690  game/script/BGSGameScriptUtils.cpp:282
namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_17 {
extern __declspec(thread) int etMemContextS;   // current memory context

// stand-in for the scoped memory-context switch (as verified 0x14066dc80)
struct AutoMemContext
{
    AutoMemContext(int aiContext) : iOld(etMemContextS) { etMemContextS = aiContext; }
    ~AutoMemContext() { etMemContextS = iOld; }
    int iOld;
};

namespace BSScript
{
    class IVirtualMachine;

    class TypeInfo
    {
    public:
        TypeInfo() : uiData(0) { eType = 0; }

        union
        {
            unsigned int eType;
            unsigned __int64 uiData;
        };
    };

    class Variable
    {
    public:
        Variable() { kValue.p = 0; }
        ~Variable() { Cleanup(); }

        Variable& operator=(const Variable& arOther)
        {
            Assign(arOther);
            return *this;
        }
        Variable& operator=(Variable&& arOther)
        {
            TypeInfo kTmpType = arOther.kType;
            arOther.kType = kType;
            kType = kTmpType;
            void* pTmp = arOther.kValue.p;
            arOther.kValue.p = kValue.p;
            kValue.p = pTmp;
            return *this;
        }

    private:
        void Cleanup();
        void Assign(const Variable& arOther);

        TypeInfo kType;   // 00
        union
        {
            int i;
            unsigned int u;
            float f;
            bool b;
            void* p;
        } kValue;         // 08
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int auiSize);
    // the data pointer goes through a local first: this decides that the game sets up the element address (rcx)
    // before the noneVar address (rdx) at the three inlined Assign calls
    T& operator[](unsigned int auiIndex)
    {
        T* pData = static_cast<T*>(this->data);
        return pData[auiIndex];
    }
};


// BSScript::Internal::CreateVarFromValue<BGSLocation>
BSScript::Variable BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(BGSLocation* apValue, BSScript::IVirtualMachine& arVM);


// Stand-ins for the function-local `static BSScript::Variable noneVar;` (BSScript_Variable_QNoneValue_noneVar), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();

namespace GameScript
{
    namespace
    {
        class RefStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent& arEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar) const;

            unsigned int uiIndex;   // 00
        };

        class LocationStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent& arEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar) const
            {
                BSScript::Variable kVar = BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(static_cast<BGSLocation*>(arEvent.QForm(uiIndex)), arVM);
                arVar = static_cast<BSScript::Variable&&>(kVar);
            }

            unsigned int uiIndex;   // 00
        };

        class EmptyStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent&, BSScript::IVirtualMachine&, BSScript::Variable& arVar) const
            {
                if (!(BSScript_Variable_QNoneValue_local_static_guard & 1))
                {
                    BSScript_Variable_QNoneValue_local_static_guard |= 1;
                    ::new (&BSScript_Variable_QNoneValue_noneVar) BSScript::Variable;
                    atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
                }
                arVar = BSScript_Variable_QNoneValue_noneVar;
            }
        };

        // StoryEventArguments<Ref, Location, Location, Empty, Empty, Empty>
        class LocalStoryEventArguments
        {
        public:
            bool GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_17(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const;

            RefStoryEventArgConverter kArg1;   // 00
            LocationStoryEventArgConverter kArg2;   // 04
            LocationStoryEventArgConverter kArg3;   // 08
            EmptyStoryEventArgConverter kArg4;   // 0C
            EmptyStoryEventArgConverter kArg5;   // 0D
            EmptyStoryEventArgConverter kArg6;   // 0E
            const BGSStoryEvent& rEvent;   // 10
            BSScript::IVirtualMachine& rVM;   // 18
            unsigned int uiNumArgs;   // 20
        };

        // src: PC_PDB_2019 0x14136a690 (StoryEventArguments<...>::operator())
        bool LocalStoryEventArguments::GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_17(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const
        {
            AutoMemContext kContext(0x12);
            arArgs.SetSize(uiNumArgs);
            kArg1.ConvertVariable(rEvent, rVM, arArgs[0]);
            if (uiNumArgs > 1)
                kArg2.ConvertVariable(rEvent, rVM, arArgs[1]);
            if (uiNumArgs > 2)
                kArg3.ConvertVariable(rEvent, rVM, arArgs[2]);
            if (uiNumArgs > 3)
                kArg4.ConvertVariable(rEvent, rVM, arArgs[3]);
            if (uiNumArgs > 4)
                kArg5.ConvertVariable(rEvent, rVM, arArgs[4]);
            if (uiNumArgs > 5)
                kArg6.ConvertVariable(rEvent, rVM, arArgs[5]);
            return true;
        }
    }
}
}   // namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_17

// @f4 0x14136a8b0  game/script/BGSGameScriptUtils.cpp:282
namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_18 {
// src: PC_PDB_2019 0x14136a290
// GameScript::StoryEventArguments<Ref,Form,Empty,Empty,Empty,Empty>::operator()(BSScrapArray<BSScript::Variable>&) const
extern __declspec(thread) int32_t etMemContextS; // src: reasoned (TLS memory context)

struct BGSKeyword;
struct BGSStoryEvent;
BGSKeyword* BGSStoryEvent_QLocation(const BGSStoryEvent* self, uint32_t idx); // BGSStoryEvent::QKeyword

namespace BSScript {
class Variable {
private:
  void Assign(const Variable& other);
public:
  void operator=(const Variable& other) { Assign(other); }
private:
  void Cleanup();
public:
  ~Variable() { Cleanup(); }
  struct TypeInfo { union { uint64_t bits; uint32_t rawType; }; } varType;
  uint64_t value;
};
}
using BSScript::Variable;

Variable BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(BGSKeyword* form, void* vm);       // CreateVarFromValue<TESForm>

struct ScrapStorage { // BSScrapArray<BSScript::Variable>
  void* heap;
  Variable* data;
  uint32_t capacity;
};
struct VarArray : ScrapStorage, BSTArrayBase {};
bool BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(VarArray* self, uint32_t n); // BSTArray::SetSize

struct StoryEventArgs { // src: reasoned
  uint32_t referenceIndex;
  uint32_t keywordIndex;
  uint8_t emptyConverters[4];
  BGSStoryEvent* event;
  void* vm;
  uint32_t argCount;
};
void GameScript_RefStoryEventArgConverter_ConvertVariable(const StoryEventArgs* self, BGSStoryEvent* event, void* vm, Variable* out); // RefStoryEventArgConverter::ConvertVariable

extern Variable BSScript_Variable_QNoneValue_noneVar; // noneVar
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard; // src: reasoned (noneVar init guard)
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar(); // src: reasoned (noneVar atexit dtor)
extern "C" int __cdecl atexit(void (__cdecl*)(void));

template<unsigned Index>
static inline void EmptyConvert(Variable* data)
{
  uint32_t guard = BSScript_Variable_QNoneValue_local_static_guard;
  if (!(guard & 1)) {
    BSScript_Variable_QNoneValue_noneVar.varType.bits = 0;
    BSScript_Variable_QNoneValue_noneVar.varType.rawType = 0;
    BSScript_Variable_QNoneValue_noneVar.value = 0;
    BSScript_Variable_QNoneValue_local_static_guard = guard | 1;
    atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
  }
  data[Index] = BSScript_Variable_QNoneValue_noneVar;
}

struct ContextScope {
  int32_t previous;
  explicit ContextScope(int32_t next) : previous(etMemContextS) { etMemContextS = next; }
  ~ContextScope() { etMemContextS = previous; }
};
bool GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_18(const StoryEventArgs* self, VarArray* arArgs)
{
  ContextScope scope(0x12);
  BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(arArgs, self->argCount);
  GameScript_RefStoryEventArgConverter_ConvertVariable(self, self->event, self->vm, arArgs->data);
  if (self->argCount > 1) {
    Variable* dst = arArgs->data;
    void* vm = self->vm;
    Variable tmp = BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(BGSStoryEvent_QLocation(self->event, self->keywordIndex), vm);
    Variable::TypeInfo newType = tmp.varType;
    tmp.varType = dst[1].varType;
    uint64_t newValue = tmp.value;
    dst[1].varType = newType;
    uint64_t oldValue = dst[1].value;
    dst[1].value = newValue;
    tmp.value = oldValue;
  }
  if (self->argCount > 2) EmptyConvert<2>(arArgs->data);
  if (self->argCount > 3) EmptyConvert<3>(arArgs->data);
  if (self->argCount > 4) EmptyConvert<4>(arArgs->data);
  if (self->argCount > 5) EmptyConvert<5>(arArgs->data);
  return true;
}
}   // namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_18

// @f4 0x14136aac0  game/script/BGSGameScriptUtils.cpp:282
namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_19 {
extern __declspec(thread) int etMemContextS;   // current memory context

// stand-in for the scoped memory-context switch (as verified 0x14066dc80)
struct AutoMemContext
{
    AutoMemContext(int aiContext) : iOld(etMemContextS) { etMemContextS = aiContext; }
    ~AutoMemContext() { etMemContextS = iOld; }
    int iOld;
};

namespace BSScript
{
    class IVirtualMachine;

    class TypeInfo
    {
    public:
        TypeInfo() : uiData(0) { eType = 0; }

        union
        {
            unsigned int eType;
            unsigned __int64 uiData;
        };
    };

    class Variable
    {
    public:
        Variable() { kValue.p = 0; }
        ~Variable() { Cleanup(); }

        Variable& operator=(const Variable& arOther)
        {
            Assign(arOther);
            return *this;
        }
        Variable& operator=(Variable&& arOther)
        {
            TypeInfo kTmpType = arOther.kType;
            arOther.kType = kType;
            kType = kTmpType;
            void* pTmp = arOther.kValue.p;
            arOther.kValue.p = kValue.p;
            kValue.p = pTmp;
            return *this;
        }

    private:
        void Cleanup();
        void Assign(const Variable& arOther);

        TypeInfo kType;   // 00
        union
        {
            int i;
            unsigned int u;
            float f;
            bool b;
            void* p;
        } kValue;         // 08
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int auiSize);
    // the data pointer goes through a local first: this decides that the game sets up the element address (rcx)
    // before the noneVar address (rdx) at the three inlined Assign calls
    T& operator[](unsigned int auiIndex)
    {
        T* pData = static_cast<T*>(this->data);
        return pData[auiIndex];
    }
};

class BGSLocation : public TESForm
{
};

// BSScript::Internal::CreateVarFromValue<BGSLocation>
BSScript::Variable BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(BGSLocation* apValue, BSScript::IVirtualMachine& arVM);

class BGSKeyword : public TESForm
{
};

// BSScript::Internal::CreateVarFromValue<TESForm>
BSScript::Variable BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptUtils(TESForm* apValue, BSScript::IVirtualMachine& arVM);

class BGSStoryEvent
{
public:
    TESForm* QForm(unsigned int auiIndex) const;
    BGSKeyword* QKeyword(unsigned int auiIndex) const;
};

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (BSScript_Variable_QNoneValue_noneVar), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();

namespace GameScript
{
    namespace
    {
        class RefStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent& arEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar) const;

            unsigned int uiIndex;   // 00
        };

        class LocationStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent& arEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar) const
            {
                BSScript::Variable kVar = BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(static_cast<BGSLocation*>(arEvent.QForm(uiIndex)), arVM);
                arVar = static_cast<BSScript::Variable&&>(kVar);
            }

            unsigned int uiIndex;   // 00
        };

        class FormStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent& arEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar) const
            {
                BSScript::Variable kVar = BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptUtils(arEvent.QKeyword(uiIndex), arVM);
                arVar = static_cast<BSScript::Variable&&>(kVar);
            }

            unsigned int uiIndex;   // 00
        };

        class EmptyStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent&, BSScript::IVirtualMachine&, BSScript::Variable& arVar) const
            {
                if (!(BSScript_Variable_QNoneValue_local_static_guard & 1))
                {
                    BSScript_Variable_QNoneValue_local_static_guard |= 1;
                    ::new (&BSScript_Variable_QNoneValue_noneVar) BSScript::Variable;
                    atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
                }
                arVar = BSScript_Variable_QNoneValue_noneVar;
            }
        };

        // StoryEventArguments<Ref, Location, Form, Empty, Empty, Empty>
        class LocalStoryEventArguments
        {
        public:
            bool GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_19(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const;

            RefStoryEventArgConverter kArg1;   // 00
            LocationStoryEventArgConverter kArg2;   // 04
            FormStoryEventArgConverter kArg3;   // 08
            EmptyStoryEventArgConverter kArg4;   // 0C
            EmptyStoryEventArgConverter kArg5;   // 0D
            EmptyStoryEventArgConverter kArg6;   // 0E
            const BGSStoryEvent& rEvent;   // 10
            BSScript::IVirtualMachine& rVM;   // 18
            unsigned int uiNumArgs;   // 20
        };

        // src: PC_PDB_2019 0x14136aac0 (StoryEventArguments<...>::operator())
        bool LocalStoryEventArguments::GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_19(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const
        {
            AutoMemContext kContext(0x12);
            arArgs.SetSize(uiNumArgs);
            kArg1.ConvertVariable(rEvent, rVM, arArgs[0]);
            if (uiNumArgs > 1)
                kArg2.ConvertVariable(rEvent, rVM, arArgs[1]);
            if (uiNumArgs > 2)
                kArg3.ConvertVariable(rEvent, rVM, arArgs[2]);
            if (uiNumArgs > 3)
                kArg4.ConvertVariable(rEvent, rVM, arArgs[3]);
            if (uiNumArgs > 4)
                kArg5.ConvertVariable(rEvent, rVM, arArgs[4]);
            if (uiNumArgs > 5)
                kArg6.ConvertVariable(rEvent, rVM, arArgs[5]);
            return true;
        }
    }
}
}   // namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_19

// @f4 0x14136bcc0  game/script/BGSGameScriptUtils.cpp:200
namespace ns_GameScript_BoolStoryEventArgConverter_ConvertVariable {
namespace BSScript {
class IVirtualMachine;
class TypeInfo {
public:
 enum RawType { None=0,Object=1,String=2,Int=3,Bool=5 };
 union Data {unsigned __int64 uiRawData;RawType eRawType;Data():uiRawData(0){}}uData;
 TypeInfo(RawType raw){uData.eRawType=raw;}
 RawType GetRawType()const;
};
class Variable {
public:
 TypeInfo VarType;unsigned __int64 uiValue;
 explicit Variable(const TypeInfo& type):VarType(type),uiValue(0){}
 void SetBool(bool value){if(VarType.GetRawType()==TypeInfo::Bool)uiValue=value;}
 ~Variable(){Cleanup();}
 Variable& operator=(Variable&& other){std::swap(VarType.uData.uiRawData,other.VarType.uData.uiRawData);std::swap(uiValue,other.uiValue);return *this;}
private:void Cleanup();
};
}
namespace GameScript {namespace {
class StoryEventArgConverterBase {public:unsigned int uiIndex;};
class BoolStoryEventArgConverter:public StoryEventArgConverterBase {
public:void ConvertVariable(const BGSStoryEvent& aEvent,BSScript::IVirtualMachine& arVM,BSScript::Variable& arVariable)const;
};
// src: PC_PDB_2019 0x14136bcc0
void BoolStoryEventArgConverter::ConvertVariable(const BGSStoryEvent& aEvent,BSScript::IVirtualMachine&,BSScript::Variable& arVariable)const {
 unsigned int value=aEvent.QValue(uiIndex);
 BSScript::TypeInfo type(BSScript::TypeInfo::Bool);
 BSScript::Variable converted(type);
 converted.SetBool(value!=0);
 arVariable=std::move(converted);
}
}}
}   // namespace ns_GameScript_BoolStoryEventArgConverter_ConvertVariable

// @f4 0x14136be30  game/script/BGSGameScriptUtils.cpp:168
namespace ns_GameScript_KeywordStoryEventArgConverter_ConvertVariable {
class BGSStoryEvent;
class TESForm;

namespace BSScript {

class IVirtualMachine;

// A value held by a script.  src: PC_PDB_2019
class Variable {
public:
    ~Variable() { Cleanup(); }

private:
    void Cleanup();

public:
    uint64_t varType;
    uint64_t value;
};

}

// The names below are the ones the binary's symbol map gives these calls.
struct LocalVariable;
struct LocalVM;
LocalVariable* BindScriptObject(LocalVariable* apVariable, void* apObject, LocalVM* apVM);

TESForm* BGSStoryEvent_QKeyword(const BGSStoryEvent& aEvent, uint32_t auiIndex);

// Converts one story event argument (a keyword) into a script variable.
// src: PC_PDB_2019 0x14136be30
namespace GameScript {
namespace {

struct KeywordStoryEventArgConverter {
    uint32_t uiIndex;

    void ConvertVariable(const BGSStoryEvent& aEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVariable) const;
};

void KeywordStoryEventArgConverter::ConvertVariable(const BGSStoryEvent& aEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVariable) const
{
    BSScript::Variable var;
    BindScriptObject((LocalVariable*)&var, BGSStoryEvent_QKeyword(aEvent, uiIndex), (LocalVM*)&arVM);
    uint64_t t = arVariable.varType; arVariable.varType = var.varType; var.varType = t;
    uint64_t v = var.value; var.value = arVariable.value; arVariable.value = v;
}

}
}
}   // namespace ns_GameScript_KeywordStoryEventArgConverter_ConvertVariable

// @f4 0x14136bf10  game/script/BGSGameScriptUtils.cpp:120
namespace ns_GameScript_RefStoryEventArgConverter_ConvertVariable {
// Variable payload move follows submitted UInt sibling sub_a1123b9062524d55831c,
// sol-1/clm_ff41e4c5692943f7b06c/candidate.cpp; adapted reference semantics below.
// Reconstructed using Library L0582 (measured, proposed), probe 0x140c7dc40.
// Current target 0x14136bf10 has its own packet and ownership semantics.

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};


// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    typedef T Object;
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = rEntry.spPointer.m_pObject;
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


template<class Interface> class BSPointerHandleSmartPointer : public NiPointer<typename Interface::Object> {
public:
    typedef typename Interface::Object Object;
    explicit BSPointerHandleSmartPointer(const BSPointerHandle<Object, BSUntypedPointerHandle<21,5> >& handle) {
        Interface::GetSmartPointer(handle, *this);
    }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > ObjectRefHandle;
class BGSStoryEvent {
public:
    unsigned int uiID,uiIndex;
    unsigned __int64 MemberArray[6];
    ObjectRefHandle QRef(unsigned int) const;
};
namespace BSScript {
class IVirtualMachine;
class TypeInfo { public: union Data { unsigned __int64 uiRawData; } uData; };
class Variable {
public:
    TypeInfo VarType;
    unsigned __int64 uiValue;
    ~Variable() { Cleanup(); }
    Variable& operator=(Variable&& other) {
        std::swap(VarType.uData.uiRawData, other.VarType.uData.uiRawData);
        std::swap(other.uiValue, uiValue);
        return *this;
    }
private: void Cleanup();
};
}
// PDB identity: BSScript::Internal::CreateVarFromValue<TESObjectREFR>.
// This specialization's linkage name is not bound in the current shared map.
BSScript::Variable BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptUtils(TESObjectREFR*, BSScript::IVirtualMachine&);
namespace GameScript { namespace {
class StoryEventArgConverterBase { public: unsigned int uiIndex; };
class RefStoryEventArgConverter : public StoryEventArgConverterBase {
public: void ConvertVariable(const BGSStoryEvent&, BSScript::IVirtualMachine&, BSScript::Variable&) const;
};
// src: PC_PDB_2019 0x14136bf10
void RefStoryEventArgConverter::ConvertVariable(const BGSStoryEvent& aEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVariable) const {
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > pobj(aEvent.QRef(uiIndex));
    BSScript::Variable converted = BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptUtils(pobj.m_pObject, arVM);
    arVariable = std::move(converted);
}
} }
}   // namespace ns_GameScript_RefStoryEventArgConverter_ConvertVariable

// @f4 0x14136bfc0  game/script/BGSGameScriptUtils.cpp:184
namespace ns_GameScript_UIntStoryEventArgConverter_ConvertVariable {
namespace BSScript {
class IVirtualMachine;
class TypeInfo {
public:
 enum RawType { None=0,Object=1,String=2,Int=3 };
 union Data {unsigned __int64 uiRawData;RawType eRawType;Data():uiRawData(0){}}uData;
 TypeInfo(RawType raw){uData.eRawType=raw;}
 RawType GetRawType()const;
};
class Variable {
public:
 TypeInfo VarType;unsigned __int64 uiValue;
 explicit Variable(const TypeInfo& type):VarType(type),uiValue(0){}
 void SetUInt(unsigned int value){if(VarType.GetRawType()==TypeInfo::Int)uiValue=value;}
 ~Variable(){Cleanup();}
 Variable& operator=(Variable&& other){std::swap(VarType.uData.uiRawData,other.VarType.uData.uiRawData);std::swap(uiValue,other.uiValue);return *this;}
private:void Cleanup();
};
}
namespace GameScript {namespace {
class StoryEventArgConverterBase {public:unsigned int uiIndex;};
class UIntStoryEventArgConverter:public StoryEventArgConverterBase {
public:void ConvertVariable(const BGSStoryEvent& aEvent,BSScript::IVirtualMachine& arVM,BSScript::Variable& arVariable)const;
};
// src: PC_PDB_2019 0x14136bfc0
void UIntStoryEventArgConverter::ConvertVariable(const BGSStoryEvent& aEvent,BSScript::IVirtualMachine&,BSScript::Variable& arVariable)const {
 unsigned int value=aEvent.QValue(uiIndex);
 BSScript::TypeInfo type(BSScript::TypeInfo::Int);
 BSScript::Variable converted(type);
 converted.SetUInt(value);
 arVariable=std::move(converted);
}
}}
}   // namespace ns_GameScript_UIntStoryEventArgConverter_ConvertVariable

// @f4 0x142ad5280  game/script/BGSGameScriptUtils.cpp:34
namespace ns_init_sVMTraceStatusOfQuest {
// src: PC_PDB_2019 0x142ad5280: sVMTraceStatusOfQuest. One definition, two functions: its dynamic initializer 0x142ad5280 and its atexit
// destructor 0x142bf7e80.
SettingT<INISettingCollection> sVMTraceStatusOfQuest("sTraceStatusOfQuest:Papyrus", "");
}   // namespace ns_init_sVMTraceStatusOfQuest

// @f4 0x142bf7e80
// src: PC_PDB_2019 0x142ad5280: sVMTraceStatusOfQuest. One definition, two functions: its dynamic initializer 0x142ad5280 and its atexit
// destructor 0x142bf7e80.
SettingT<INISettingCollection> sVMTraceStatusOfQuest("sTraceStatusOfQuest:Papyrus", "");
