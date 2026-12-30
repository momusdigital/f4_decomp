// Functions of bspathfinding/MovementMessageNewPath in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include <atomic>
#include <locale>
#include "shared/Factory.h"
#include "shared/MovementMessage.h"
#include "MemoryManager.h"
#include "shared/BSPathingSolution.h"
#include "shared/BSTDerivedCreator.h"
#include "shared/BSPathingRequest.h"
#include "shared/IBSTCreator.h"
#include "enums/BSCRC32.h"

// @f4 0x1425540c0  bspathfinding/MovementMessageNewPath.cpp:35
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char MovementMessage_vftable[];
}

void MovementMessage_dtor(void* self)
{
    *(void**)self = MovementMessage_vftable;
}

// @f4 0x1425540e0  bspathfinding/MovementMessageNewPath.cpp:41
namespace ns_MovementMessage_FixupNumericID {
class MovementMessage;

// src: RTTI (slot 5 of MovementMessage's vtable, shared with 6 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void MovementMessage_FixupNumericID(MovementMessage* object)
{
}
}   // namespace ns_MovementMessage_FixupNumericID

// @f4 0x1425540f0  bspathfinding/MovementMessageNewPath.cpp:46
namespace ns_MovementMessage_GetPathFollowerActionInterface {
class MovementMessage;

int MovementMessage_GetPathFollowerActionInterface(const MovementMessage*)
{
    return 0;
}
}   // namespace ns_MovementMessage_GetPathFollowerActionInterface

// @f4 0x142554100  bspathfinding/MovementMessageNewPath.cpp:69
extern char MovementMessage_vftable[];
extern char MovementMessagePathEvent_vftable[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void MovementMessagePathEvent_dtor(char* self)
{
    *reinterpret_cast<char**>(self) = MovementMessagePathEvent_vftable;
    char* value1 = *reinterpret_cast<char**>((self + 0x10));
    if (value1 != 0) {
        long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>((value1 + 0x8)));
        if (interlockedDecrement == 0) {
            char* value3 = *reinterpret_cast<char**>(value1);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[0](value1, 1);
        }
    }
    *reinterpret_cast<char**>(self) = MovementMessage_vftable;
}

// @f4 0x142554150  bspathfinding/MovementMessageNewPath.cpp:76
namespace ns_MovementMessagePathEvent_Write {
class MovementMessagePathEvent;

struct BSPathingStreamWrite {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Receive(void* event);
};

// src: RTTI (slot 3 of MovementMessagePathEvent's vtable, shared by its path-complete, failed and cleared messages); the
// function's name is not known. Hands the message's data (at +0x10) to the receiver's thirteenth virtual function.
void MovementMessagePathEvent_Write(MovementMessagePathEvent* object, BSPathingStreamWrite* arStream)
{
    arStream->Receive(reinterpret_cast<char*>(object) + 0x10);
}
}   // namespace ns_MovementMessagePathEvent_Write

// @f4 0x142554170  bspathfinding/MovementMessageNewPath.cpp:84
namespace ns_MovementMessagePathEvent_Read {
class MovementMessagePathEvent;

struct BSPathingStreamRead {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Receive(void* event);
};

// src: RTTI (slot 4 of MovementMessagePathEvent's vtable, shared by its path-complete, failed and cleared messages); the
// function's name is not known. Hands the message's data (at +0x10) to the receiver's fourteenth virtual function.
void MovementMessagePathEvent_Read(MovementMessagePathEvent* object, BSPathingStreamRead& arStream)
{
    arStream.Receive(reinterpret_cast<char*>(object) + 0x10);
}
}   // namespace ns_MovementMessagePathEvent_Read

// @f4 0x142554190  bspathfinding/MovementMessageNewPath.cpp:92
namespace ns_MovementMessagePathEvent_FixupNumericID {
class MovementMessageNewPath;

// src: RTTI (slot 5 of MovementMessageNewPath's vtable, shared with 5 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void MovementMessagePathEvent_FixupNumericID(MovementMessageNewPath* object)
{
}
}   // namespace ns_MovementMessagePathEvent_FixupNumericID

// @f4 0x1425541a0  bspathfinding/MovementMessageNewPath.cpp:54
namespace ns_MovementMessagePathEvent_ctor_MovementMessageNewPath {
struct RC { unsigned int rc; RC() : rc(0) {} };
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
// src: RTTI
struct MovementMessagePathEvent : RC { virtual ~MovementMessagePathEvent(); W<void*> m10; MovementMessagePathEvent(); };
// src: RTTI
MovementMessagePathEvent::MovementMessagePathEvent() : m10(0) {}
}   // namespace ns_MovementMessagePathEvent_ctor_MovementMessageNewPath

// @f4 0x1425541c0  bspathfinding/MovementMessageNewPath.cpp:63
namespace ns_MovementMessagePathEvent_ctor_BSTSmartPointer {
struct RefObj8 { void* vt; volatile long refCount; };
struct PathEventPtr { RefObj8* p; PathEventPtr(const PathEventPtr& o) : p(o.p) { if (o.p) _InterlockedIncrement(&o.p->refCount); } };
class MovementMessage { public: MovementMessage() : refCount(0) {} virtual ~MovementMessage(); uint32_t refCount; };
class MovementMessagePathEvent : public MovementMessage { public: MovementMessagePathEvent(const PathEventPtr& d); virtual ~MovementMessagePathEvent(); PathEventPtr door; };
MovementMessagePathEvent::MovementMessagePathEvent(const PathEventPtr& aspRequest) : door(aspRequest) {}
}   // namespace ns_MovementMessagePathEvent_ctor_BSTSmartPointer

// @f4 0x1425541f0  bspathfinding/MovementMessageNewPath.cpp:101
namespace ns_MovementMessageNewPath_Write {
class MovementMessageNewPath;

struct BSPathingStreamWrite {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void ReceivePath(void* path);
    virtual void ReceiveData(void* data);
};

// src: RTTI (slot 3 of the vtables of MovementMessageNewPath and MovementMessageUpdateRequestImmediate); the
// function's name is not known. Hands the message's path (+0x10) and data (+0x18) to the receiver.
void MovementMessageNewPath_Write(MovementMessageNewPath* object, BSPathingStreamWrite* arStream)
{
    char* bytes = reinterpret_cast<char*>(object);
    arStream->ReceivePath(bytes + 0x10);
    arStream->ReceiveData(bytes + 0x18);
}
}   // namespace ns_MovementMessageNewPath_Write

// @f4 0x142554230  bspathfinding/MovementMessageNewPath.cpp:111
namespace ns_MovementMessageNewPath_Read {
struct BSPathingStreamRead
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12();
    virtual void Serialize1(void* field);    // slot 13 (0x68)
    virtual void Serialize2(void* field);    // slot 14 (0x70)
};

class MovementMessageNewPath
{
public:
    void Read(BSPathingStreamRead& stream);

    char pad[0x10];
    uint64_t first;     // 0x10
    uint64_t second;    // 0x18
};

void MovementMessageNewPath::Read(BSPathingStreamRead& arStream)
{
    arStream.Serialize1(&first);
    arStream.Serialize2(&second);
}
}   // namespace ns_MovementMessageNewPath_Read

// @f4 0x1425542a0  bspathfinding/MovementMessageNewPath.cpp:131
namespace ns_MovementMessagePathComplete_ctor {
// src: Bethesda's BSTSmartPointer (intrusive count at the given offset)
struct MovementPathRef
{
    uint64_t      unk00;
    volatile long refCount; // 0x08
};

struct MovementOwnerRef
{
    volatile long refCount; // 0x00
};

template <class T>
struct SmartPtr
{
    SmartPtr(const SmartPtr& rhs) : ptr(rhs.ptr)
    {
        if (rhs.ptr)
            _InterlockedIncrement(&rhs.ptr->refCount);
    }
    T* ptr;
};

// src: Bethesda's intrusive reference count base
struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

// src: RTTI
class MovementMessagePathEvent : public BSIntrusiveRefCounted
{
public:
    MovementMessagePathEvent(const SmartPtr<MovementPathRef>& path) : path(path) {}
    virtual ~MovementMessagePathEvent();

    SmartPtr<MovementPathRef> path; // 0x10
};

// src: RTTI
class MovementMessagePathComplete : public MovementMessagePathEvent
{
public:
    MovementMessagePathComplete(const SmartPtr<MovementPathRef>& path,
                                const SmartPtr<MovementOwnerRef>& owner)
        : MovementMessagePathEvent(path), owner(owner)
    {
    }
    virtual ~MovementMessagePathComplete();

    MovementMessagePathComplete* MovementMessagePathComplete_ctor(const SmartPtr<MovementPathRef>& path,
                                               const SmartPtr<MovementOwnerRef>& owner);

    SmartPtr<MovementOwnerRef> owner; // 0x18
};

// Constructor.
MovementMessagePathComplete* MovementMessagePathComplete::MovementMessagePathComplete_ctor(
    const SmartPtr<MovementPathRef>& aspRequest, const SmartPtr<MovementOwnerRef>& aspPath)
{
    this->MovementMessagePathComplete::MovementMessagePathComplete(aspRequest, aspPath);
    return this;
}
}   // namespace ns_MovementMessagePathComplete_ctor

// @f4 0x1425542f0  bspathfinding/MovementMessageNewPath.cpp:136
namespace ns_MovementMessagePathComplete_dtor {
struct MessageOperations;

struct BSPathingSolution
{
    long uiRefCount;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const MessageOperations MovementMessagePathComplete_vftable;
extern const MessageOperations MovementMessagePathEvent_vftable;
extern const MessageOperations MovementMessage_vftable;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSPathingSolution_dtor(BSPathingSolution* bounds);

inline void FreeMessageData(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

inline void ReleaseBounds(BSPathingSolution* bounds)
{
    if (bounds && _InterlockedDecrement(&bounds->uiRefCount) == 0)
    {
        BSPathingSolution_dtor(bounds);
        FreeMessageData(bounds);
    }
}

class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    long uiRefCount;
};

struct MovementMessage
{
    const MessageOperations* operations;
    uint32_t messageType;
    uint32_t senderId;
};

struct MovementMessagePathEvent : MovementMessage
{
    BSPathingRequest* pathRequest;

    void Destroy()
    {
        BSPathingRequest* request = pathRequest;
        operations = &MovementMessagePathEvent_vftable;
        if (request && _InterlockedDecrement(&request->uiRefCount) == 0)
            delete request;
        operations = &MovementMessage_vftable;
    }
};

struct MovementMessagePathComplete : MovementMessagePathEvent
{
    BSPathingSolution* bounds;

    void MovementMessagePathComplete_dtor();
};

void MovementMessagePathComplete::MovementMessagePathComplete_dtor()
{
    BSPathingSolution* previousBounds = bounds;
    operations = &MovementMessagePathComplete_vftable;
    ReleaseBounds(previousBounds);
    Destroy();
}
}   // namespace ns_MovementMessagePathComplete_dtor

// @f4 0x1425543d0  bspathfinding/MovementMessageNewPath.cpp:154
namespace ns_MovementMessagePathFailed_ctor {
extern uint8_t MovementMessagePathEvent_vftable[];
extern uint8_t MovementMessagePathFailed_vftable[];

uint64_t * MovementMessagePathFailed_ctor(uint64_t *self,int64_t *aspRequest,uint64_t *aspPath)

{
  int *value1;

  *(uint32_t *)(self + 1) = 0;
  *self = (uint64_t)MovementMessagePathEvent_vftable;
  self[2] = *aspRequest;
  if (*aspRequest != 0) {
    value1 = (int *)(*aspRequest + 8);
    _InterlockedIncrement((long *)(value1));
  }
  *self = (uint64_t)MovementMessagePathFailed_vftable;
  self[3] = *aspPath;
  value1 = (int *)*aspPath;
  if (value1 != (int *)0x0) {
        _InterlockedIncrement((long *)(value1));
  }
  return self;
}
}   // namespace ns_MovementMessagePathFailed_ctor

// @f4 0x142554420  bspathfinding/MovementMessageNewPath.cpp:159
namespace ns_MovementMessagePathFailed_dtor {

extern unsigned int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BSPathingSolution_dtor(BSPathingSolution* solution) throw();
void MemoryManager_UpdateInitState(void* pool, unsigned int* initFlag) throw();
void MemoryManager_Deallocate(void* pool, void* block, unsigned int flags) throw();


class BSPathingRequest
{
public:
    virtual void DeleteThis(unsigned int flags) throw() = 0;

    volatile long refCount;  // 08
};

// Intrusive pointer to the pathing solution; the last release destroys it and frees it to the pool.
class PathingSolutionPtr
{
public:
    ~PathingSolutionPtr() throw()
    {
        BSPathingSolution* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            BSPathingSolution_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
        }
    }

    BSPathingSolution* ptr;
};

class PathEventPayloadPtr
{
public:
    ~PathEventPayloadPtr() throw()
    {
        BSPathingRequest* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis(1);
    }

    BSPathingRequest* ptr;
};

class MovementMessage
{
public:
    virtual ~MovementMessage() throw() {}

    unsigned long long unk08;  // 08
};

class MovementMessagePathEvent : public MovementMessage
{
public:
    virtual ~MovementMessagePathEvent() throw() {}

    PathEventPayloadPtr payload;  // 10
};

class MovementMessagePathFailed : public MovementMessagePathEvent
{
public:
    virtual ~MovementMessagePathFailed() throw();

    PathingSolutionPtr solution;  // 18
};

// src: RTTI MovementMessagePathFailed (destructor)
MovementMessagePathFailed::~MovementMessagePathFailed() throw()
{
}
}   // namespace ns_MovementMessagePathFailed_dtor

// @f4 0x142554500  bspathfinding/MovementMessageNewPath.cpp:177
namespace ns_MovementMessagePathCleared_ctor {
extern uint8_t MovementMessagePathEvent_vftable[];
extern uint8_t MovementMessagePathCleared_vftable[];

uint64_t * MovementMessagePathCleared_ctor(uint64_t *self,int64_t *aspRequest,uint64_t *aspPath)

{
  int *value1;

  *(uint32_t *)(self + 1) = 0;
  *self = (uint64_t)MovementMessagePathEvent_vftable;
  self[2] = *aspRequest;
  if (*aspRequest != 0) {
    value1 = (int *)(*aspRequest + 8);
    _InterlockedIncrement((long *)(value1));
  }
  *self = (uint64_t)MovementMessagePathCleared_vftable;
  self[3] = *aspPath;
  value1 = (int *)*aspPath;
  if (value1 != (int *)0x0) {
        _InterlockedIncrement((long *)(value1));
  }
  return self;
}
}   // namespace ns_MovementMessagePathCleared_ctor

// @f4 0x142554550  bspathfinding/MovementMessageNewPath.cpp:182
namespace ns_MovementMessagePathCleared_dtor {

extern unsigned int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BSPathingSolution_dtor(BSPathingSolution* solution) throw();
void MemoryManager_UpdateInitState(void* pool, unsigned int* initFlag) throw();
void MemoryManager_Deallocate(void* pool, void* block, unsigned int flags) throw();


class BSPathingRequest
{
public: // members
    virtual void DeleteThis(unsigned int flags) throw() = 0;

    volatile long refCount;  // 08
};

// Intrusive pointer to the pathing solution; the last release destroys it and frees it to the pool.
class PathingSolutionPtr
{
public: // members
    ~PathingSolutionPtr() throw()
    {
        BSPathingSolution* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            BSPathingSolution_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
        }
    }

    BSPathingSolution* ptr;
};

class PathEventPayloadPtr
{
public: // members
    ~PathEventPayloadPtr() throw()
    {
        BSPathingRequest* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis(1);
    }

    BSPathingRequest* ptr;
};

class MovementMessage
{
public: // members
    virtual ~MovementMessage() throw() {}

    unsigned long long unk08;  // 08
};

class MovementMessagePathEvent : public MovementMessage
{
public: // members
    virtual ~MovementMessagePathEvent() throw() {}

    PathEventPayloadPtr payload;  // 10
};

class MovementMessagePathCleared : public MovementMessagePathEvent
{
public: // members
    virtual ~MovementMessagePathCleared() throw();

    PathingSolutionPtr solution;  // 18
};

// src: RTTI MovementMessagePathCleared (destructor)
MovementMessagePathCleared::~MovementMessagePathCleared() throw()
{
}
}   // namespace ns_MovementMessagePathCleared_dtor

// @f4 0x1425545f0  bssystem/bstcreatefactory.h:124
// src: RTTI — the two vtables in this unit identify AutoRegisterFactory and
// AutoRegisterCreator instantiated for MovementMessageNewPath.
extern "C" {
extern char AutoRegisterFactory_vftable_MovementMessageNewPath[];
extern char AutoRegisterCreator_vftable_MovementMessageNewPath[];
void* BSTSingletonImplicit_QInstance_MovementMessage();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_MovementMessageActorCollision_2(void* manager, void* key, void** result);
}

// AutoRegisterCreator<MovementMessageNewPath, ...> constructor: register the
// movement-message creator with the pathing factory manager.
void* AutoRegisterCreator_MovementMessageNewPath_ctor(void* self, void* key)
{
    *(void**)self = AutoRegisterFactory_vftable_MovementMessageNewPath;
    void* registered = self;
    void* manager = BSTSingletonImplicit_QInstance_MovementMessage();
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_MovementMessageActorCollision_2((char*)manager + 8, key, &registered);
    *(void**)self = AutoRegisterCreator_vftable_MovementMessageNewPath;
    return self;
}

// @f4 0x142554640  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_MovementMessagePathComplete {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class MovementMessage;
class MovementMessagePathComplete;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_MovementMessageActorCollision_2(uint32_t& key, IBSTCreator<MovementMessage>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_MovementMessage();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementMessagePathComplete, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > > : public BSTDerivedCreator<MovementMessagePathComplete, MovementMessage > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<MovementMessage>* creator = this;
        BSTSingletonImplicit_QInstance_MovementMessage()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_MovementMessageActorCollision_2(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementMessagePathComplete, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementMessagePathComplete, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementMessagePathComplete, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementMessagePathComplete, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementMessagePathComplete

// @f4 0x142554690  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_MovementMessagePathFailed {

class MovementMessagePathFailed
{
};


template <class T, int Size>
class BSTSmartPointerPathingFactoryManager
{
public:
    void* unknown00;
    char factories[0x8];   // 0x08
};

typedef BSTSmartPointerPathingFactoryManager<MovementMessage, 64> MovementMessageFactories;

MovementMessageFactories* BSTSingletonImplicit_QInstance_MovementMessage();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_MovementMessageActorCollision_2(void* factories, const uint32_t& key, void* const& factory);

template <class Creator, class Manager>
class AutoRegisterFactory
{
public:
    AutoRegisterFactory(const uint32_t& key)
    {
        BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_MovementMessageActorCollision_2(BSTSingletonImplicit_QInstance_MovementMessage()->factories, key, this);
    }
    virtual ~AutoRegisterFactory();
};

template <class T, class Manager>
class AutoRegisterCreator : public AutoRegisterFactory<BSTDerivedCreator<T, MovementMessage>, Manager>
{
public:
    AutoRegisterCreator(const uint32_t& key);
    virtual ~AutoRegisterCreator();
};

// Registers the MovementMessagePathFailed creator under the key.
template <>
AutoRegisterCreator<MovementMessagePathFailed, MovementMessageFactories>::AutoRegisterCreator(const uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementMessagePathFailed, MovementMessage>, MovementMessageFactories>(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementMessagePathFailed

// @f4 0x1425546e0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_MovementMessageNewPath {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class MovementMessage;
class MovementMessageNewPath;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_MovementMessageActorCollision_2(uint32_t& key, IBSTCreator<MovementMessage>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_MovementMessage();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementMessageNewPath, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<MovementMessage>* creator = this;
    BSTSingletonImplicit_QInstance_MovementMessage()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_MovementMessageActorCollision_2(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementMessageNewPath

// @f4 0x142554730  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_MovementMessagePathComplete {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class MovementMessage;
class MovementMessagePathComplete;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_MovementMessageActorCollision_2(uint32_t& key, IBSTCreator<MovementMessage>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_MovementMessage();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementMessagePathComplete, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<MovementMessage>* creator = this;
    BSTSingletonImplicit_QInstance_MovementMessage()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_MovementMessageActorCollision_2(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementMessagePathComplete

// @f4 0x142554780  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_MovementMessagePathFailed {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class MovementMessage;
class MovementMessagePathFailed;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_MovementMessageActorCollision_2(uint32_t& key, IBSTCreator<MovementMessage>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_MovementMessage();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementMessagePathFailed, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<MovementMessage>* creator = this;
    BSTSingletonImplicit_QInstance_MovementMessage()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_MovementMessageActorCollision_2(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementMessagePathFailed

// @f4 0x1425547d0  bspathfinding/bstpathingfactory.h:116
namespace ns_AutoRegisterPathing_ctor_MovementMessageNewPath {
extern const uint8_t AutoRegisterFactory_vftable_MovementMessageNewPath;
extern const uint8_t AutoRegisterPathing_vftable_MovementMessageNewPath;

struct FactoryManager {
    uint8_t field_0[0x618];
    void* registry;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* BSTSingletonImplicit_QInstance_MovementMessage();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_MovementMessage_MovementMessageActorCollision(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void BSTScatterTableBase_Rehash_MovementMessage(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* AutoRegisterPathing_ctor_MovementMessageNewPath(Factory* factory, uint32_t aiIdentifier)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = aiIdentifier;
    factory->vtable = &AutoRegisterFactory_vftable_MovementMessageNewPath;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_MovementMessage()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_MovementMessage_MovementMessageActorCollision(manager, manager->registry, bucket, &aiIdentifier, &owner, &inserted)) {
        BSTScatterTableBase_Rehash_MovementMessage(manager);
    }
    factory->vtable = &AutoRegisterPathing_vftable_MovementMessageNewPath;
    return factory;
}
}   // namespace ns_AutoRegisterPathing_ctor_MovementMessageNewPath

// @f4 0x142554890  bspathfinding/bstpathingfactory.h:116
namespace ns_AutoRegisterPathing_ctor_MovementMessagePathComplete {
extern const uint8_t AutoRegisterFactory_vftable_MovementMessagePathComplete;
extern const uint8_t AutoRegisterPathing_vftable_MovementMessagePathComplete;

struct FactoryManager {
    uint8_t field_0[0x618];
    void* registry;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* BSTSingletonImplicit_QInstance_MovementMessage();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_MovementMessage_MovementMessageActorCollision(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void BSTScatterTableBase_Rehash_MovementMessage(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* AutoRegisterPathing_ctor_MovementMessagePathComplete(Factory* factory, uint32_t aiIdentifier)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = aiIdentifier;
    factory->vtable = &AutoRegisterFactory_vftable_MovementMessagePathComplete;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_MovementMessage()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_MovementMessage_MovementMessageActorCollision(manager, manager->registry, bucket, &aiIdentifier, &owner, &inserted)) {
        BSTScatterTableBase_Rehash_MovementMessage(manager);
    }
    factory->vtable = &AutoRegisterPathing_vftable_MovementMessagePathComplete;
    return factory;
}
}   // namespace ns_AutoRegisterPathing_ctor_MovementMessagePathComplete

// @f4 0x142554950  bspathfinding/bstpathingfactory.h:116
namespace ns_AutoRegisterPathing_ctor_MovementMessagePathFailed {
extern const uint8_t AutoRegisterFactory_vftable_MovementMessagePathFailed;
extern const uint8_t AutoRegisterPathing_vftable_MovementMessagePathFailed;

struct FactoryManager {
    uint8_t field_0[0x618];
    void* registry;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* BSTSingletonImplicit_QInstance_MovementMessage();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_MovementMessage_MovementMessageActorCollision(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void BSTScatterTableBase_Rehash_MovementMessage(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* AutoRegisterPathing_ctor_MovementMessagePathFailed(Factory* factory, uint32_t aiIdentifier)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = aiIdentifier;
    factory->vtable = &AutoRegisterFactory_vftable_MovementMessagePathFailed;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_MovementMessage()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_MovementMessage_MovementMessageActorCollision(manager, manager->registry, bucket, &aiIdentifier, &owner, &inserted)) {
        BSTScatterTableBase_Rehash_MovementMessage(manager);
    }
    factory->vtable = &AutoRegisterPathing_vftable_MovementMessagePathFailed;
    return factory;
}
}   // namespace ns_AutoRegisterPathing_ctor_MovementMessagePathFailed

// @f4 0x142554b20
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementMessageNewPath {

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<MovementMessageNewPath, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementMessage>* AutoRegisterCreator_MovementMessageNewPath_ScalarDeletingDestructor(IBSTCreator<MovementMessage>* object, uint32_t flags)
{
    object->IBSTCreator<MovementMessage>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementMessageNewPath

// @f4 0x142554b70
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementMessagePathComplete {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<MovementMessagePathComplete, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementMessage>* AutoRegisterCreator_MovementMessagePathComplete_ScalarDeletingDestructor(IBSTCreator<MovementMessage>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementMessage>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementMessagePathComplete

// @f4 0x142554bc0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementMessagePathFailed {

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<MovementMessagePathFailed, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementMessage>* AutoRegisterCreator_MovementMessagePathFailed_ScalarDeletingDestructor(IBSTCreator<MovementMessage>* object, uint32_t flags)
{
    object->IBSTCreator<MovementMessage>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementMessagePathFailed

// @f4 0x142554c10
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementMessageNewPath {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<MovementMessage>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_MovementMessageNewPath(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::AutoRegisterFactory_scalar_deleting_dtor_MovementMessageNewPath(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementMessageNewPath

// @f4 0x142554c60
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementMessagePathComplete {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<MovementMessage>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_MovementMessagePathComplete(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::AutoRegisterFactory_scalar_deleting_dtor_MovementMessagePathComplete(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementMessagePathComplete

// @f4 0x142554cb0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementMessagePathFailed {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t options);

inline void ReleaseMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Creator base for movement message factories: the virtual destructor releases the object when the delete flag is set.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}

    IBSTCreator* AutoRegisterFactory_scalar_deleting_dtor_MovementMessagePathFailed(uint8_t deleteFlags)
    {
        this->IBSTCreator::~IBSTCreator();
        if (deleteFlags & 1)
        {
            ReleaseMemory(this);
        }
        return this;
    }
};

template class IBSTCreator<MovementMessage>;
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementMessagePathFailed

// @f4 0x142554d00
namespace ns_AutoRegisterPathing_scalar_deleting_dtor_MovementMessageNewPath {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<MovementMessage>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterPathing_scalar_deleting_dtor_MovementMessageNewPath(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::AutoRegisterPathing_scalar_deleting_dtor_MovementMessageNewPath(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterPathing_scalar_deleting_dtor_MovementMessageNewPath

// @f4 0x142554d50
namespace ns_AutoRegisterPathing_scalar_deleting_dtor_MovementMessagePathComplete {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<MovementMessage>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterPathing_scalar_deleting_dtor_MovementMessagePathComplete(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::AutoRegisterPathing_scalar_deleting_dtor_MovementMessagePathComplete(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterPathing_scalar_deleting_dtor_MovementMessagePathComplete

// @f4 0x142554da0
namespace ns_AutoRegisterPathing_scalar_deleting_dtor_MovementMessagePathFailed {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<MovementMessage>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterPathing_scalar_deleting_dtor_MovementMessagePathFailed(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::AutoRegisterPathing_scalar_deleting_dtor_MovementMessagePathFailed(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterPathing_scalar_deleting_dtor_MovementMessagePathFailed

// @f4 0x142554df0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementMessageNewPath {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<MovementMessage>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* BSTDerivedCreator_scalar_deleting_dtor_MovementMessageNewPath(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::BSTDerivedCreator_scalar_deleting_dtor_MovementMessageNewPath(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementMessageNewPath

// @f4 0x142554e40
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementMessagePathComplete {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<MovementMessagePathComplete, MovementMessage>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementMessage>* BSTDerivedCreator_MovementMessagePathComplete_ScalarDeletingDestructor(IBSTCreator<MovementMessage>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementMessage>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementMessagePathComplete

// @f4 0x142554e90
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementMessagePathFailed {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<MovementMessagePathFailed, MovementMessage>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementMessage>* BSTDerivedCreator_MovementMessagePathFailed_ScalarDeletingDestructor(IBSTCreator<MovementMessage>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementMessage>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementMessagePathFailed

// @f4 0x142554ee0
namespace ns_MovementMessagePathCleared_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MovementMessagePathCleared_dtor(void*, int);

void* MovementMessagePathCleared_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    MovementMessagePathCleared_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_MovementMessagePathCleared_scalar_deleting_dtor

// @f4 0x142554f40
namespace ns_MovementMessagePathComplete_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MovementMessagePathComplete_dtor(void*, int);

void* MovementMessagePathComplete_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    MovementMessagePathComplete_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_MovementMessagePathComplete_scalar_deleting_dtor

// @f4 0x142554fa0
namespace ns_MovementMessagePathEvent_scalar_deleting_dtor {
struct MovementMessagePathEvent;
struct BSPathingRequest;

struct MovementMessagePathEvent
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    BSPathingRequest* spRequest; // +0x10
};

struct BSPathingRequest
{
    virtual void* vf0(int);
    int uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MovementMessage_vftable[];
extern unsigned char MovementMessagePathEvent_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* MovementMessagePathEvent_scalar_deleting_dtor(MovementMessagePathEvent* apArg1, int apArg2)
{
    apArg1->m0 = MovementMessagePathEvent_vftable;
    if (apArg1->spRequest != 0)
    {
        BSPathingRequest* value = apArg1->spRequest;
        if (_InterlockedDecrement((long*)&apArg1->spRequest->uiRefCount) == 0)
        {
            value->vf0(1);
        }
    }
    apArg1->m0 = MovementMessage_vftable;
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_MovementMessagePathEvent_scalar_deleting_dtor

// @f4 0x142555020
namespace ns_MovementMessagePathFailed_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MovementMessagePathFailed_dtor(void*, int);

void* MovementMessagePathFailed_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    MovementMessagePathFailed_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_MovementMessagePathFailed_scalar_deleting_dtor

// @f4 0x142555080  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_MovementMessageNewPath_MovementMessage_Create {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);

struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    unsigned refCount;
};

class MovementMessage : public BSIntrusiveRefCounted {
public:
    virtual ~MovementMessage();
};


template<class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer() throw();
private:
    T* ptr;
};

class MovementMessagePathEvent : public MovementMessage {
public:
    virtual ~MovementMessagePathEvent();
    BSTSmartPointer<BSPathingRequest> request;
};

class MovementMessageNewPath : public MovementMessagePathEvent {
public:
    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    virtual ~MovementMessageNewPath();
    BSTSmartPointer<BSPathingSolution> path;
};


template <class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template <>
// src: PC_PDB_2019 0x142555080
MovementMessage* BSTDerivedCreator<MovementMessageNewPath, MovementMessage>::Create() const
{
    return new MovementMessageNewPath;
}
}   // namespace ns_BSTDerivedCreator_MovementMessageNewPath_MovementMessage_Create

// @f4 0x1425550f0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_MovementMessagePathComplete_MovementMessage_Create {
void* MemoryManager_Allocate(void* pool, size_t size, size_t alignment, int flags);
void MemoryManager_UpdateInitState(void* pool, void* flag);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

struct MovementPathHandle {
    MovementPathHandle()
    {
        value = 0;
    }

    void* value;
};

class MovementMessage {
public:
    MovementMessage()
    {
        type = 0;
        agent = 0;
    }

    virtual void Slot0();

    uint32_t type;
    void* agent;
};

class MovementMessagePathComplete : public MovementMessage {
public:
    MovementMessagePathComplete()
    {
    }

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, 0);
    }

    virtual void GetMessageType();

    MovementPathHandle path;
};

// Creates a path-complete movement message from the pool, or returns null when the allocation fails.
MovementMessagePathComplete* BSTDerivedCreator_MovementMessagePathComplete_MovementMessage_Create()
{
    return new MovementMessagePathComplete;
}
}   // namespace ns_BSTDerivedCreator_MovementMessagePathComplete_MovementMessage_Create

// @f4 0x142555160  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_MovementMessagePathFailed_MovementMessage_Create {
// Creates a MovementMessagePathFailed message on the game heap.  src: RTTI (vtable name)

struct MemoryManager
{
	void MemoryManager_UpdateInitState(int32_t* a_state);
	void* MemoryManager_Allocate(uint64_t a_size, uint32_t a_alignment, bool a_aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

class MovementMessage
{
public:
	MovementMessage() : uiRefCount(0), unk10(0) {}

	virtual void Unk00() = 0;

	static void* operator new(size_t a_size)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
		return MemoryManager_Instance_cbuffer.MemoryManager_Allocate(a_size, 0, false);
	}

	uint32_t uiRefCount;  // 08
	uint64_t unk10;  // 10
};

struct PathPointer
{
	PathPointer() : ptr(0) {}

	void* ptr;  // 00
};

class MovementMessagePathFailed : public MovementMessage  // src: RTTI
{
public:
	MovementMessagePathFailed() {}

	virtual void Unk00();

	PathPointer unk18;  // 18
};

MovementMessagePathFailed* BSTDerivedCreator_MovementMessagePathFailed_MovementMessage_Create()
{
	return new MovementMessagePathFailed();
}
}   // namespace ns_BSTDerivedCreator_MovementMessagePathFailed_MovementMessage_Create

// @f4 0x1425551d0  bssystem/bstcreatefactory.h:111
#pragma push_macro("MovementMessage_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementMessage_DESTRUCTOR_DECLARED
#define MovementMessage_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_MovementMessageNewPath_MovementMessage_Destroy(void*, MovementMessage* product)
{
    delete product;
}
#pragma pop_macro("MovementMessage_DESTRUCTOR_DECLARED")

// @f4 0x1425551f0  bssystem/bstcreatefactory.h:111
#pragma push_macro("MovementMessage_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementMessage_DESTRUCTOR_DECLARED
#define MovementMessage_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_MovementMessagePathComplete_MovementMessage_Destroy(void*, MovementMessage* product)
{
    delete product;
}
#pragma pop_macro("MovementMessage_DESTRUCTOR_DECLARED")

// @f4 0x142555210  bssystem/bstcreatefactory.h:111
#pragma push_macro("MovementMessage_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementMessage_DESTRUCTOR_DECLARED
#define MovementMessage_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_MovementMessagePathFailed_MovementMessage_Destroy(void*, MovementMessage* product)
{
    delete product;
}
#pragma pop_macro("MovementMessage_DESTRUCTOR_DECLARED")

// @f4 0x142555230  bspathfinding/MovementMessageNewPath.h:177
namespace ns_MovementMessagePathCleared_GetType {
extern int MovementMessagePathFailed_GetClassType_icrc;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int MovementMessagePathCleared_GetType()
{
    if (MovementMessagePathFailed_GetClassType_icrc == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&MovementMessagePathFailed_GetClassType_icrc, "MovementMessagePathFailed", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return MovementMessagePathFailed_GetClassType_icrc;
}
}   // namespace ns_MovementMessagePathCleared_GetType

// @f4 0x142555270  bspathfinding/MovementMessageNewPath.h:125
extern int MovementMessagePathComplete_GetClassType_icrc;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int MovementMessagePathComplete_GetType()
{
    if (MovementMessagePathComplete_GetClassType_icrc == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&MovementMessagePathComplete_GetClassType_icrc, "MovementMessagePathComplete", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return MovementMessagePathComplete_GetClassType_icrc;
}

// @f4 0x1425552b0  bspathfinding/MovementMessageNewPath.h:151
namespace ns_MovementMessagePathFailed_GetType {
extern int MovementMessagePathFailed_GetClassType_icrc;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int MovementMessagePathFailed_GetType()
{
    if (MovementMessagePathFailed_GetClassType_icrc == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&MovementMessagePathFailed_GetClassType_icrc, "MovementMessagePathFailed", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return MovementMessagePathFailed_GetClassType_icrc;
}
}   // namespace ns_MovementMessagePathFailed_GetType

// @f4 0x142b3fab0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_MovementMessageNewPath {
extern float DEG_1_MovementMessageNewPath;
extern float real_41700000;
extern float DEG_15_MovementMessageNewPath;

void init_DEG_15_MovementMessageNewPath()
{
	DEG_15_MovementMessageNewPath = real_41700000 * DEG_1_MovementMessageNewPath;
}
}   // namespace ns_init_DEG_15_MovementMessageNewPath

// @f4 0x142b3fad0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_MovementMessageNewPath {
extern float DEG_TO_RAD_MovementMessageNewPath;
extern float DEG_1_MovementMessageNewPath;

void init_DEG_1_MovementMessageNewPath()
{
    DEG_1_MovementMessageNewPath = DEG_TO_RAD_MovementMessageNewPath;
}
}   // namespace ns_init_DEG_1_MovementMessageNewPath

// @f4 0x142b3faf0  bspathfinding/MovementMessageNewPath.cpp:25
extern int MovementMessageNewPath_GetClassType_icrc;
extern unsigned char autoRegisterMovementMessageNewPath[];
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);
void AutoRegisterPathing_ctor_MovementMessageNewPath(void*, int);
void atexit_atonexit(void (*)());
void atexit_autoRegisterMovementMessageNewPath();

void init_autoRegisterMovementMessageNewPath()
{
    if (MovementMessageNewPath_GetClassType_icrc == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&MovementMessageNewPath_GetClassType_icrc, "MovementMessageNewPath", BSCRC32::FORCE_CASE_NONE, 0);
    }
    AutoRegisterPathing_ctor_MovementMessageNewPath(autoRegisterMovementMessageNewPath, MovementMessageNewPath_GetClassType_icrc);
    atexit_atonexit(atexit_autoRegisterMovementMessageNewPath);
}

// @f4 0x142b3fb40  bspathfinding/MovementMessageNewPath.cpp:26
namespace ns_init_autoRegisterMovementMessagePathComplete {
extern int MovementMessagePathComplete_GetClassType_icrc;
extern unsigned char autoRegisterMovementMessagePathComplete[];
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);
void AutoRegisterPathing_ctor_MovementMessagePathComplete(void*, int);
void atexit_atonexit(void (*)());
void atexit_autoRegisterMovementMessagePathComplete();

void init_autoRegisterMovementMessagePathComplete()
{
    if (MovementMessagePathComplete_GetClassType_icrc == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&MovementMessagePathComplete_GetClassType_icrc, "MovementMessagePathComplete", BSCRC32::FORCE_CASE_NONE, 0);
    }
    AutoRegisterPathing_ctor_MovementMessagePathComplete(autoRegisterMovementMessagePathComplete, MovementMessagePathComplete_GetClassType_icrc);
    atexit_atonexit(atexit_autoRegisterMovementMessagePathComplete);
}
}   // namespace ns_init_autoRegisterMovementMessagePathComplete

// @f4 0x142b3fb90  bspathfinding/MovementMessageNewPath.cpp:27
namespace ns_init_autoRegisterMovementMessagePathFailed {
extern int MovementMessagePathFailed_GetClassType_icrc;
extern unsigned char autoRegisterMovementMessagePathFailed[];
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);
void AutoRegisterPathing_ctor_MovementMessagePathFailed(void*, int);
void atexit_atonexit(void (*)());
void atexit_autoRegisterMovementMessagePathFailed();

void init_autoRegisterMovementMessagePathFailed()
{
    if (MovementMessagePathFailed_GetClassType_icrc == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&MovementMessagePathFailed_GetClassType_icrc, "MovementMessagePathFailed", BSCRC32::FORCE_CASE_NONE, 0);
    }
    AutoRegisterPathing_ctor_MovementMessagePathFailed(autoRegisterMovementMessagePathFailed, MovementMessagePathFailed_GetClassType_icrc);
    atexit_atonexit(atexit_autoRegisterMovementMessagePathFailed);
}
}   // namespace ns_init_autoRegisterMovementMessagePathFailed

// @f4 0x142b3fbe0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementMessageNewPath {
extern float DEG_15_MovementMessageNewPath;
extern float fMaxAngleToConsiderForwardC_MovementMessageNewPath;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementMessageNewPath()
{
    fMaxAngleToConsiderForwardC_MovementMessageNewPath = DEG_15_MovementMessageNewPath;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementMessageNewPath

// @f4 0x142b3fc00  bspathfinding/MovementDefines.h:205
extern float DEG_1_MovementMessageNewPath;
extern float fSmallAngleS_MovementMessageNewPath;

void init_Movement_Constants_fSmallAngleS_MovementMessageNewPath()
{
    fSmallAngleS_MovementMessageNewPath = DEG_1_MovementMessageNewPath;
}

// @f4 0x142b3fc20  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementMessageNewPath {
extern float DEG_1_MovementMessageNewPath;
extern float fSmallAngleSpeedS_MovementMessageNewPath;

void init_Movement_Constants_fSmallAngleSpeedS_MovementMessageNewPath()
{
    fSmallAngleSpeedS_MovementMessageNewPath = DEG_1_MovementMessageNewPath;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementMessageNewPath

// @f4 0x142c03e80
namespace ns_atexit_autoRegisterMovementMessageNewPath {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementMessage_vftable;
extern void* autoRegisterMovementMessageNewPath;

void atexit_autoRegisterMovementMessageNewPath()
{
    autoRegisterMovementMessageNewPath = &IBSTCreator_MovementMessage_vftable;
}
}   // namespace ns_atexit_autoRegisterMovementMessageNewPath

// @f4 0x142c03e90
namespace ns_atexit_autoRegisterMovementMessagePathComplete {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementMessage_vftable;
extern void* autoRegisterMovementMessagePathComplete;

void atexit_autoRegisterMovementMessagePathComplete()
{
    autoRegisterMovementMessagePathComplete = &IBSTCreator_MovementMessage_vftable;
}
}   // namespace ns_atexit_autoRegisterMovementMessagePathComplete

// @f4 0x142c03ea0
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementMessage_vftable;
extern void* autoRegisterMovementMessagePathFailed;

void atexit_autoRegisterMovementMessagePathFailed()
{
    autoRegisterMovementMessagePathFailed = &IBSTCreator_MovementMessage_vftable;
}
