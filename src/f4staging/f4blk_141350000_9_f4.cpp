// src/f4staging/f4blk_141350000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <new>

// @f4 0x141359590
namespace f4m_141359590 {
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

class ScrapHeap;
void* FUN_141b13f70(ScrapHeap* heap, size_t size, size_t alignment);

class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* buffer, uint32_t* initFence);
ScrapHeap* FUN_141b0e470(MemoryManager* manager);

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980;
    }
    ScrapHeap* GetThreadScrapHeap() { return FUN_141b0e470(this); }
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
        return static_cast<T*>(FUN_141b13f70(MemoryManager::Instance().GetThreadScrapHeap(), count * sizeof(T), 8));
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

class BGSStoryEventManager
{
public:
    uint32_t FUN_1407ed300(uint32_t eventIndex, uint32_t memberID) const;
};
BGSStoryEventManager& FUN_14038ad70();

// The story event type indices, in the order the dispatcher tests them.
extern uint32_t DAT_14374ab08;
extern uint32_t DAT_14374ab0c;
extern uint32_t DAT_14374ab4c;
extern uint32_t DAT_14374ab6c;
extern uint32_t DAT_14374ab70;
extern uint32_t DAT_14374ab74;
extern uint32_t DAT_14374ab78;
extern uint32_t DAT_14374ab7c;
extern uint32_t DAT_14374ab80;
extern uint32_t DAT_14374ab84;
extern uint32_t DAT_14374ab88;
extern uint32_t DAT_14374ab8c;
extern uint32_t DAT_14374ab90;
extern uint32_t DAT_14374ab94;
extern uint32_t DAT_14374ab98;
extern uint32_t DAT_14374ab9c;
extern uint32_t DAT_14374ab14;
extern uint32_t DAT_14374ab18;
extern uint32_t DAT_14374ab1c;
extern uint32_t DAT_14374ab20;
extern uint32_t DAT_14374ab24;
extern uint32_t DAT_14374ab28;
extern uint32_t DAT_14374ab2c;
extern uint32_t DAT_14374ab30;
extern uint32_t DAT_14374ab34;
extern uint32_t DAT_14374ab38;
extern uint32_t DAT_14374ab3c;
extern uint32_t DAT_14374ab40;
extern uint32_t DAT_14374ab44;
extern uint32_t DAT_14374ab48;
extern uint32_t DAT_14374ab58;
extern uint32_t DAT_14374ab54;
extern uint32_t DAT_14374ab5c;
extern uint32_t DAT_14374ab60;
extern uint32_t DAT_14374ab64;
extern uint32_t DAT_14374ab10;

// The script event names, one per story event type.
extern BSFixedString DAT_145add168;
extern BSFixedString DAT_145add170;
extern BSFixedString DAT_145add178;
extern BSFixedString DAT_145add180;
extern BSFixedString DAT_145add188;
extern BSFixedString DAT_145add190;
extern BSFixedString DAT_145add198;
extern BSFixedString DAT_145add1a0;
extern BSFixedString DAT_145add1a8;
extern BSFixedString DAT_145add1b0;
extern BSFixedString DAT_145add1b8;
extern BSFixedString DAT_145add1c0;
extern BSFixedString DAT_145add1c8;
extern BSFixedString DAT_145add1d0;
extern BSFixedString DAT_145add1d8;
extern BSFixedString DAT_145add1e0;
extern BSFixedString DAT_145add1e8;
extern BSFixedString DAT_145add1f0;
extern BSFixedString DAT_145add1f8;
extern BSFixedString DAT_145add200;
extern BSFixedString DAT_145add208;
extern BSFixedString DAT_145add210;
extern BSFixedString DAT_145add218;
extern BSFixedString DAT_145add220;
extern BSFixedString DAT_145add228;
extern BSFixedString DAT_145add230;
extern BSFixedString DAT_145add238;
extern BSFixedString DAT_145add240;
extern BSFixedString DAT_145add248;
extern BSFixedString DAT_145add250;
extern BSFixedString DAT_145add258;
extern BSFixedString DAT_145add260;
extern BSFixedString DAT_145add268;
extern BSFixedString DAT_145add270;
extern BSFixedString DAT_145add278;
extern BSFixedString DAT_145add280;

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
extern const uint32_t DAT_142d02fdc;   // R1
extern const uint32_t DAT_142d02fe0;   // R2
extern const uint32_t DAT_142d02fec;   // L1
extern const uint32_t DAT_142d02ff0;   // V1
extern const uint32_t DAT_142d03008;   // V2
extern const uint32_t DAT_142d03114;   // F1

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

void FUN_14054a560(ArgumentFunction* function);
void FUN_14130f200(FilterFunction* function);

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
        memberIndex = FUN_14038ad70().FUN_1407ed300(eventIndex, *memberID);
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

extern const void* const DAT_142d91b28;

// The out-of-line storage builders, one per argument pack.
void FUN_141362f30(ArgumentFunction* function, RefRefLocationUIntUIntArguments& arguments, ScrapAllocator allocator);
void FUN_141362ff0(ArgumentFunction* function, RefRefLocationUIntArguments& arguments, ScrapAllocator allocator);
void FUN_141363430(ArgumentFunction* function, RefLocationLocationArguments& arguments, ScrapAllocator allocator);
void FUN_1413625e0(ArgumentFunction* function, KeywordLocationRefRefUIntUIntArguments& arguments, ScrapAllocator allocator);
void FUN_1413628b0(ArgumentFunction* function, LocationRefRefArguments& arguments, ScrapAllocator allocator);

inline void DoAlloc(ArgumentFunction* function, RefRefLocationUIntUIntArguments& arguments, ScrapAllocator allocator) { FUN_141362f30(function, arguments, allocator); }
inline void DoAlloc(ArgumentFunction* function, RefRefLocationUIntArguments& arguments, ScrapAllocator allocator) { FUN_141362ff0(function, arguments, allocator); }
inline void DoAlloc(ArgumentFunction* function, RefLocationLocationArguments& arguments, ScrapAllocator allocator) { FUN_141363430(function, arguments, allocator); }
inline void DoAlloc(ArgumentFunction* function, KeywordLocationRefRefUIntUIntArguments& arguments, ScrapAllocator allocator) { FUN_1413625e0(function, arguments, allocator); }
inline void DoAlloc(ArgumentFunction* function, LocationRefRefArguments& arguments, ScrapAllocator allocator) { FUN_1413628b0(function, arguments, allocator); }
inline void DoAlloc(ArgumentFunction* function, LocationArguments& arguments, ScrapAllocator allocator)
{
    typedef ArgumentFunctionImpl<LocationArguments> Impl;
    Impl::Allocator implAllocator = allocator;
    void* storage = implAllocator.allocate(1);
    function->Set(reinterpret_cast<ArgumentFunction::Impl*>(::new (storage) Impl(&DAT_142d91b28, arguments, allocator)));
}

// The out-of-line constructors.
ArgumentFunction* FUN_141361160(ArgumentFunction* function, const LocationRefArguments& arguments);
RefRefLocationFormUIntArguments* FUN_141365e40(RefRefLocationFormUIntArguments* arguments, const BGSStoryEvent& akEvent, BSScript::IVirtualMachine& arVM, const uint32_t* member1,
    const uint32_t* member2, const uint32_t* member3, const uint32_t* member4, const uint32_t* member5, const uint32_t* member6);
ArgumentFunction* FUN_141360070(ArgumentFunction* function, const RefRefLocationFormUIntArguments& arguments);
RefLocationFormArguments* FUN_141366aa0(RefLocationFormArguments* arguments, const BGSStoryEvent& akEvent, BSScript::IVirtualMachine& arVM, const uint32_t* member1,
    const uint32_t* member2, const uint32_t* member3, const uint32_t* member4, const uint32_t* member5, const uint32_t* member6);
ArgumentFunction* FUN_141360920(ArgumentFunction* function, const RefLocationFormArguments& arguments);
RefRefArguments* FUN_141365620(RefRefArguments* arguments, const BGSStoryEvent& akEvent, BSScript::IVirtualMachine& arVM, const uint32_t* member1,
    const uint32_t* member2, const uint32_t* member3, const uint32_t* member4, const uint32_t* member5, const uint32_t* member6);
ArgumentFunction* FUN_141361220(ArgumentFunction* function, const RefRefArguments& arguments);
RefFormArguments* FUN_1413665f0(RefFormArguments* arguments, const BGSStoryEvent& akEvent, BSScript::IVirtualMachine& arVM, const uint32_t* member1,
    const uint32_t* member2, const uint32_t* member3, const uint32_t* member4, const uint32_t* member5, const uint32_t* member6);
ArgumentFunction* FUN_1413617a0(ArgumentFunction* function, const RefFormArguments& arguments);
ArgumentFunction* FUN_14135f4e0(ArgumentFunction* function, const FormArguments& arguments);
RefRefLocationArguments* FUN_141365b90(RefRefLocationArguments* arguments, const BGSStoryEvent& akEvent, BSScript::IVirtualMachine& arVM, const uint32_t* member1,
    const uint32_t* member2, const uint32_t* member3, const uint32_t* member4, const uint32_t* member5, const uint32_t* member6);
ArgumentFunction* FUN_14135ff20(ArgumentFunction* function, const RefRefLocationArguments& arguments);
ArgumentFunction* FUN_141360ac0(ArgumentFunction* function, const UIntArguments& arguments);
RefRefUIntUIntArguments* FUN_1413662c0(RefRefUIntUIntArguments* arguments, const BGSStoryEvent& akEvent, BSScript::IVirtualMachine& arVM, const uint32_t* member1,
    const uint32_t* member2, const uint32_t* member3, const uint32_t* member4, const uint32_t* member5, const uint32_t* member6);
ArgumentFunction* FUN_1413602a0(ArgumentFunction* function, const RefRefUIntUIntArguments& arguments);
ArgumentFunction* FUN_141360450(ArgumentFunction* function, const RefArguments& arguments);
RefUIntArguments* FUN_141366bd0(RefUIntArguments* arguments, const BGSStoryEvent& akEvent, BSScript::IVirtualMachine& arVM, const uint32_t* member1,
    const uint32_t* member2, const uint32_t* member3, const uint32_t* member4, const uint32_t* member5, const uint32_t* member6);
ArgumentFunction* FUN_141361a20(ArgumentFunction* function, const RefUIntArguments& arguments);
RefRefFormUIntArguments* FUN_1413658d0(RefRefFormUIntArguments* arguments, const BGSStoryEvent& akEvent, BSScript::IVirtualMachine& arVM, const uint32_t* member1,
    const uint32_t* member2, const uint32_t* member3, const uint32_t* member4, const uint32_t* member5, const uint32_t* member6);
ArgumentFunction* FUN_14135fdc0(ArgumentFunction* function, const RefRefFormUIntArguments& arguments);
RefFormLocationUIntArguments* FUN_141366700(RefFormLocationUIntArguments* arguments, const BGSStoryEvent& akEvent, BSScript::IVirtualMachine& arVM, const uint32_t* member1,
    const uint32_t* member2, const uint32_t* member3, const uint32_t* member4, const uint32_t* member5, const uint32_t* member6);
ArgumentFunction* FUN_1413606d0(ArgumentFunction* function, const RefFormLocationUIntArguments& arguments);
LocationFormUIntUIntArguments* FUN_141365280(LocationFormUIntUIntArguments* arguments, const BGSStoryEvent& akEvent, BSScript::IVirtualMachine& arVM, const uint32_t* member1,
    const uint32_t* member2, const uint32_t* member3, const uint32_t* member4, const uint32_t* member5, const uint32_t* member6);
ArgumentFunction* FUN_14135f9b0(ArgumentFunction* function, const LocationFormUIntUIntArguments& arguments);
LocationFormArguments* FUN_141365170(LocationFormArguments* arguments, const BGSStoryEvent& akEvent, BSScript::IVirtualMachine& arVM, const uint32_t* member1,
    const uint32_t* member2, const uint32_t* member3, const uint32_t* member4, const uint32_t* member5, const uint32_t* member6);
ArgumentFunction* FUN_141360ff0(ArgumentFunction* function, const LocationFormArguments& arguments);
RefRefLocationUIntArguments* FUN_141366160(RefRefLocationUIntArguments* arguments, const BGSStoryEvent& akEvent, BSScript::IVirtualMachine& arVM, const uint32_t* member1,
    const uint32_t* member2, const uint32_t* member3, const uint32_t* member4, const uint32_t* member5, const uint32_t* member6);
ArgumentFunction* FUN_1413601f0(ArgumentFunction* function, const RefRefLocationUIntArguments& arguments);
RefRefFormUIntUIntArguments* FUN_141365750(RefRefFormUIntUIntArguments* arguments, const BGSStoryEvent& akEvent, BSScript::IVirtualMachine& arVM, const uint32_t* member1,
    const uint32_t* member2, const uint32_t* member3, const uint32_t* member4, const uint32_t* member5, const uint32_t* member6);
ArgumentFunction* FUN_14135fd00(ArgumentFunction* function, const RefRefFormUIntUIntArguments& arguments);
RefRefLocationFormArguments* FUN_141365cc0(RefRefLocationFormArguments* arguments, const BGSStoryEvent& akEvent, BSScript::IVirtualMachine& arVM, const uint32_t* member1,
    const uint32_t* member2, const uint32_t* member3, const uint32_t* member4, const uint32_t* member5, const uint32_t* member6);
ArgumentFunction* FUN_14135ffc0(ArgumentFunction* function, const RefRefLocationFormArguments& arguments);
RefLocationArguments* FUN_141366990(RefLocationArguments* arguments, const BGSStoryEvent& akEvent, BSScript::IVirtualMachine& arVM, const uint32_t* member1,
    const uint32_t* member2, const uint32_t* member3, const uint32_t* member4, const uint32_t* member5, const uint32_t* member6);
ArgumentFunction* FUN_141361910(ArgumentFunction* function, const RefLocationArguments& arguments);
ArgumentFunction* FUN_14135f730(ArgumentFunction* function, const LocationArguments& arguments);
RefRefLocationBoolArguments* FUN_141365a30(RefRefLocationBoolArguments* arguments, const BGSStoryEvent& akEvent, BSScript::IVirtualMachine& arVM, const uint32_t* member1,
    const uint32_t* member2, const uint32_t* member3, const uint32_t* member4, const uint32_t* member5, const uint32_t* member6);
ArgumentFunction* FUN_14135fe70(ArgumentFunction* function, const RefRefLocationBoolArguments& arguments);
RefBoolArguments* FUN_141366420(RefBoolArguments* arguments, const BGSStoryEvent& akEvent, BSScript::IVirtualMachine& arVM, const uint32_t* member1,
    const uint32_t* member2, const uint32_t* member3, const uint32_t* member4, const uint32_t* member5, const uint32_t* member6);
ArgumentFunction* FUN_141361630(ArgumentFunction* function, const RefBoolArguments& arguments);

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
    ~CalledArgumentFunction() { FUN_14054a560(this); }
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
    ~CalledFilterFunction() { FUN_14130f200(this); }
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
    if (akEvent.index == DAT_14374ab08)
    {
        // kill actor
        SendStoryEvent(arVM, ahTargetObj, DAT_145add168, InlineArgumentFunction(RefRefLocationUIntUIntArguments(akEvent, arVM, &kR1, &kR2, &kL1, &kV1, &kV2, 0)), InlineFilterFunction());
    }
    else if (akEvent.index == DAT_14374ab0c)
    {
        // assault actor
        SendStoryEvent(arVM, ahTargetObj, DAT_145add170, InlineArgumentFunction(RefRefLocationUIntArguments(akEvent, arVM, &kR1, &kR2, &kL1, &kV1, 0, 0)), InlineFilterFunction());
    }
    else if (akEvent.index == DAT_14374ab4c)
    {
        // change location
        SendStoryEvent(arVM, ahTargetObj, DAT_145add178, InlineArgumentFunction(RefLocationLocationArguments(akEvent, arVM, &kR1, &kL1, &kL2, 0, 0, 0)), InlineFilterFunction());
    }
    else if (akEvent.index == DAT_14374ab6c)
    {
        // clear location
        SendStoryEvent(arVM, ahTargetObj, DAT_145add180, InlineArgumentFunction(LocationArguments(akEvent, arVM, &kL1, 0, 0, 0, 0, 0)), InlineFilterFunction());
    }
    else if (akEvent.index == DAT_14374ab70)
    {
        // script
        SendStoryEvent(arVM, ahTargetObj, DAT_145add188, InlineArgumentFunction(KeywordLocationRefRefUIntUIntArguments(akEvent, arVM, &kK1, &kL1, &kR1, &kR2, &kV1, &kV2)), InlineFilterFunction());
    }
    else if (akEvent.index == DAT_14374ab74)
    {
        // dialogue
        SendStoryEvent(arVM, ahTargetObj, DAT_145add190, InlineArgumentFunction(LocationRefRefArguments(akEvent, arVM, &kL1, &kR1, &kR2, 0, 0, 0)), InlineFilterFunction());
    }
    else if (akEvent.index == DAT_14374ab78)
    {
        // hello
        SendStoryEvent(arVM, ahTargetObj, DAT_145add198, InlineArgumentFunction(LocationRefRefArguments(akEvent, arVM, &kL1, &kR1, &kR2, 0, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == DAT_14374ab7c)
    {
        // activate actor
        SendStoryEvent(arVM, ahTargetObj, DAT_145add1a0, CalledArgumentFunction(FUN_141361160, LocationRefArguments(akEvent, arVM, &kL1, &kR1, 0, 0, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == DAT_14374ab80)
    {
        // add to player
        RefRefLocationFormUIntArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, DAT_145add1a8,
            CalledArgumentFunction(FUN_141360070, *FUN_141365e40(&arguments, akEvent, arVM, &DAT_142d02fdc, &DAT_142d02fe0, &DAT_142d02fec, &DAT_142d03114, &DAT_142d02ff0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == DAT_14374ab84)
    {
        // remove from player
        RefRefLocationFormUIntArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, DAT_145add1b0,
            CalledArgumentFunction(FUN_141360070, *FUN_141365e40(&arguments, akEvent, arVM, &DAT_142d02fdc, &DAT_142d02fe0, &DAT_142d02fec, &DAT_142d03114, &DAT_142d02ff0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == DAT_14374ab88)
    {
        // craft item
        RefLocationFormArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, DAT_145add1b8,
            CalledArgumentFunction(FUN_141360920, *FUN_141366aa0(&arguments, akEvent, arVM, &DAT_142d02fdc, &DAT_142d02fec, &DAT_142d03114, 0, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == DAT_14374ab8c)
    {
        // pick lock
        RefRefArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, DAT_145add1c0,
            CalledArgumentFunction(FUN_141361220, *FUN_141365620(&arguments, akEvent, arVM, &DAT_142d02fdc, &DAT_142d02fe0, 0, 0, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == DAT_14374ab90)
    {
        // infection
        RefFormArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, DAT_145add1c8,
            CalledArgumentFunction(FUN_1413617a0, *FUN_1413665f0(&arguments, akEvent, arVM, &DAT_142d02fdc, &DAT_142d03114, 0, 0, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == DAT_14374ab94)
    {
        // cure
        SendStoryEvent(arVM, ahTargetObj, DAT_145add1d0, CalledArgumentFunction(FUN_14135f4e0, FormArguments(akEvent, arVM, &kF1, 0, 0, 0, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == DAT_14374ab98)
    {
        // new voice power
        RefFormArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, DAT_145add1d8,
            CalledArgumentFunction(FUN_1413617a0, *FUN_1413665f0(&arguments, akEvent, arVM, &DAT_142d02fdc, &DAT_142d03114, 0, 0, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == DAT_14374ab9c)
    {
        // discover dead body
        RefRefLocationArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, DAT_145add1e0,
            CalledArgumentFunction(FUN_14135ff20, *FUN_141365b90(&arguments, akEvent, arVM, &DAT_142d02fdc, &DAT_142d02fe0, &DAT_142d02fec, 0, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == DAT_14374ab14)
    {
        // increase level
        SendStoryEvent(arVM, ahTargetObj, DAT_145add1e8, CalledArgumentFunction(FUN_141360ac0, UIntArguments(akEvent, arVM, &kV1, 0, 0, 0, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == DAT_14374ab18)
    {
        // relationship change
        RefRefUIntUIntArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, DAT_145add1f0,
            CalledArgumentFunction(FUN_1413602a0, *FUN_1413662c0(&arguments, akEvent, arVM, &DAT_142d02fdc, &DAT_142d02fe0, &DAT_142d02ff0, &DAT_142d03008, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == DAT_14374ab1c)
    {
        // intimidate
        SendStoryEvent(arVM, ahTargetObj, DAT_145add1f8, CalledArgumentFunction(FUN_141360450, RefArguments(akEvent, arVM, &kR1, 0, 0, 0, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == DAT_14374ab20)
    {
        // bribe
        RefUIntArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, DAT_145add200,
            CalledArgumentFunction(FUN_141361a20, *FUN_141366bd0(&arguments, akEvent, arVM, &DAT_142d02fdc, &DAT_142d02ff0, 0, 0, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == DAT_14374ab24)
    {
        // flatter
        SendStoryEvent(arVM, ahTargetObj, DAT_145add208, CalledArgumentFunction(FUN_141360450, RefArguments(akEvent, arVM, &kR1, 0, 0, 0, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == DAT_14374ab28)
    {
        // player gets favor
        SendStoryEvent(arVM, ahTargetObj, DAT_145add210, CalledArgumentFunction(FUN_141360450, RefArguments(akEvent, arVM, &kR1, 0, 0, 0, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == DAT_14374ab2c)
    {
        // pay fine
        RefRefFormUIntArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, DAT_145add218,
            CalledArgumentFunction(FUN_14135fdc0, *FUN_1413658d0(&arguments, akEvent, arVM, &DAT_142d02fdc, &DAT_142d02fe0, &DAT_142d03114, &DAT_142d02ff0, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == DAT_14374ab30)
    {
        // jail
        RefFormLocationUIntArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, DAT_145add220,
            CalledArgumentFunction(FUN_1413606d0, *FUN_141366700(&arguments, akEvent, arVM, &DAT_142d02fdc, &DAT_142d03114, &DAT_142d02fec, &DAT_142d02ff0, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == DAT_14374ab34)
    {
        // served time
        LocationFormUIntUIntArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, DAT_145add228,
            CalledArgumentFunction(FUN_14135f9b0, *FUN_141365280(&arguments, akEvent, arVM, &DAT_142d02fec, &DAT_142d03114, &DAT_142d02ff0, &DAT_142d03008, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == DAT_14374ab38)
    {
        // escape jail
        LocationFormArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, DAT_145add230,
            CalledArgumentFunction(FUN_141360ff0, *FUN_141365170(&arguments, akEvent, arVM, &DAT_142d02fec, &DAT_142d03114, 0, 0, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == DAT_14374ab3c)
    {
        // trespass
        RefRefLocationUIntArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, DAT_145add238,
            CalledArgumentFunction(FUN_1413601f0, *FUN_141366160(&arguments, akEvent, arVM, &DAT_142d02fdc, &DAT_142d02fe0, &DAT_142d02fec, &DAT_142d02ff0, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == DAT_14374ab40)
    {
        // crime gold
        RefRefFormUIntUIntArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, DAT_145add240,
            CalledArgumentFunction(FUN_14135fd00, *FUN_141365750(&arguments, akEvent, arVM, &DAT_142d02fdc, &DAT_142d02fe0, &DAT_142d03114, &DAT_142d02ff0, &DAT_142d03008, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == DAT_14374ab44)
    {
        // arrest
        RefRefLocationUIntArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, DAT_145add248,
            CalledArgumentFunction(FUN_1413601f0, *FUN_141366160(&arguments, akEvent, arVM, &DAT_142d02fdc, &DAT_142d02fe0, &DAT_142d02fec, &DAT_142d02ff0, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == DAT_14374ab48)
    {
        // cast magic
        RefRefLocationFormArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, DAT_145add250,
            CalledArgumentFunction(FUN_14135ffc0, *FUN_141365cc0(&arguments, akEvent, arVM, &DAT_142d02fdc, &DAT_142d02fe0, &DAT_142d02fec, &DAT_142d03114, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == DAT_14374ab58)
    {
        // actor attach
        RefLocationArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, DAT_145add258,
            CalledArgumentFunction(FUN_141361910, *FUN_141366990(&arguments, akEvent, arVM, &DAT_142d02fdc, &DAT_142d02fec, 0, 0, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == DAT_14374ab54)
    {
        // location loaded
        SendStoryEvent(arVM, ahTargetObj, DAT_145add260, CalledArgumentFunction(FUN_14135f730, LocationArguments(akEvent, arVM, &kL1, 0, 0, 0, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == DAT_14374ab5c)
    {
        // attraction object
        RefRefLocationBoolArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, DAT_145add268,
            CalledArgumentFunction(FUN_14135fe70, *FUN_141365a30(&arguments, akEvent, arVM, &DAT_142d02fdc, &DAT_142d02fe0, &DAT_142d02fec, &DAT_142d02ff0, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == DAT_14374ab60)
    {
        // iron sights
        RefFormArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, DAT_145add270,
            CalledArgumentFunction(FUN_1413617a0, *FUN_1413665f0(&arguments, akEvent, arVM, &DAT_142d02fdc, &DAT_142d03114, 0, 0, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == DAT_14374ab64)
    {
        // hack terminal
        RefBoolArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, DAT_145add278,
            CalledArgumentFunction(FUN_141361630, *FUN_141366420(&arguments, akEvent, arVM, &DAT_142d02fdc, &DAT_142d02ff0, 0, 0, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == DAT_14374ab10)
    {
        // mine explosion
        RefRefArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, DAT_145add280,
            CalledArgumentFunction(FUN_141361220, *FUN_141365620(&arguments, akEvent, arVM, &DAT_142d02fdc, &DAT_142d02fe0, 0, 0, 0, 0)), CalledFilterFunction());
    }
}
}
}   // namespace f4m_141359590
