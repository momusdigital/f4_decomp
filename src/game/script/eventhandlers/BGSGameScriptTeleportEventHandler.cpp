// Functions of game/script/eventhandlers/BGSGameScriptTeleportEventHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <atomic>
#include <stdint.h>
#include <functional>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "hkPlanarPrelude.h"
#include "shared/Member18_Object.h"
#include "shared/RefCountedObject.h"

// @f4 0x14146c010  game/script/eventhandlers/BGSGameScriptTeleportEventHandler.cpp:33
namespace ns_GameScript_TeleportEventHandler_ctor {

// Smart pointer that adds a reference to the new object before releasing the old one.
template <class T>
class RefPointer {
public:
    T* object;

    RefPointer() : object(0) {}
    RefPointer& operator=(const RefPointer& other) {
        T* old = object;
        T* incoming = other.object;
        if (incoming != old) {
            if (incoming)
                _InterlockedIncrement(&incoming->refCount);
            object = incoming;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                delete old;
        }
        return *this;
    }
};

// Global script owner; only its shared object pointer at +0xb0 is read here.
struct ScriptOwner;
extern ScriptOwner* BSTSingletonSDMBase_pinstanceS_GameVM;

// Lock plus handler array, built by its own out-of-line constructor.
struct LockedHandlerArray {
    LockedHandlerArray() { GameScript_Internal_BroadcastEventManager_ctor(); }
    LockedHandlerArray* GameScript_Internal_BroadcastEventManager_ctor();
};

namespace GameScript {
class TeleportEventHandler;
}
extern GameScript::TeleportEventHandler* BSTSingletonSDMBase_pinstanceS_TeleportEventHandler;

// Static singleton base: registers the derived object as the instance.
template <class T>
struct TeleportSingleton {
    uint8_t unk08;
    TeleportSingleton() { BSTSingletonSDMBase_pinstanceS_TeleportEventHandler = static_cast<T*>(this); }
};

namespace GameScript {
class TeleportEventHandler : public TeleportSingleton<TeleportEventHandler> {
public:
    TeleportEventHandler();
    virtual ~TeleportEventHandler();
    virtual int ProcessEvent(const void* event, void* source);

    RefPointer<RefCountedObject> unk10;
    LockedHandlerArray unk18;
};

// src: RTTI (stores the vtable of GameScript::TeleportEventHandler)
TeleportEventHandler::TeleportEventHandler() {
    const uint8_t* owner = reinterpret_cast<const uint8_t*>(BSTSingletonSDMBase_pinstanceS_GameVM);
    unk10 = *reinterpret_cast<const RefPointer<RefCountedObject>*>(owner + 0xb0);
}
}
}   // namespace ns_GameScript_TeleportEventHandler_ctor

// @f4 0x14146c0a0  game/script/eventhandlers/BGSGameScriptTeleportEventHandler.cpp:39
namespace ns_GameScript_TeleportEventHandler_dtor {
uint64_t BSTArray_Clear_BSScript_Object(uint64_t, uint8_t);
uint64_t BSTArrayBase_dtor(uint64_t);
uint64_t BSTArrayHeapAllocator_dtor(uint64_t);
class IVirtualMachine {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char GameScript_TeleportEventHandler_vftable[];
extern uint64_t BSTSingletonSDMBase_pinstanceS_TeleportEventHandler;

uint64_t GameScript_TeleportEventHandler_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(GameScript_TeleportEventHandler_vftable);
    BSTArray_Clear_BSScript_Object((self + 0x20), 1);
    BSTArrayBase_dtor(self + 0x30);
    const uint64_t callResult3 = BSTArrayHeapAllocator_dtor(self + 0x20);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    if (value5 == 0) {
        BSTSingletonSDMBase_pinstanceS_TeleportEventHandler = 0;
        return callResult3;
    }
    const uint32_t atomicValue6 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value5 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue6 != 0) {
        BSTSingletonSDMBase_pinstanceS_TeleportEventHandler = 0;
        return callResult3;
    }
    const uint64_t callResult4 = reinterpret_cast<IVirtualMachine*>(value5)->Invoke(1);
    BSTSingletonSDMBase_pinstanceS_TeleportEventHandler = 0;
    return callResult4;
}
}   // namespace ns_GameScript_TeleportEventHandler_dtor

// @f4 0x14146c110  game/script/eventhandlers/BGSGameScriptTeleportEventHandler.cpp:45
namespace ns_GameScript_TeleportEventHandler_DropAllRunningData {
struct TeleportEventHandler;

struct TeleportEventHandler
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
    void DropAllRunningData();
};

void GameScript_Internal_BroadcastEventManager_DropAllRunningData(void*);

void TeleportEventHandler::DropAllRunningData()
{
    GameScript_Internal_BroadcastEventManager_DropAllRunningData(&m18);
}
}   // namespace ns_GameScript_TeleportEventHandler_DropAllRunningData

// @f4 0x14146c120  game/script/eventhandlers/BGSGameScriptTeleportEventHandler.cpp:54
namespace ns_GameScript_TeleportEventHandler_SaveGame {
struct TeleportEventHandler;

struct TeleportEventHandler
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
    void SaveGame();
};

void GameScript_Internal_BroadcastEventManager_SaveGame(void*);

void TeleportEventHandler::SaveGame()
{
    GameScript_Internal_BroadcastEventManager_SaveGame(&m18);
}
}   // namespace ns_GameScript_TeleportEventHandler_SaveGame

// @f4 0x14146c130  game/script/eventhandlers/BGSGameScriptTeleportEventHandler.cpp:64
namespace ns_GameScript_TeleportEventHandler_LoadGame {
struct TeleportEventHandler;

struct TeleportEventHandler
{
	char pad00[0x10];
	unsigned __int64 u10;
	Member18_Object k18;
    void LoadGame(unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3);
};

extern char str_wait[];
void GameScript_Internal_BroadcastEventManager_LoadGame(void*, unsigned __int64, unsigned __int64, unsigned __int64, void*, unsigned __int64);

void TeleportEventHandler::LoadGame(unsigned __int64 aSaveLoadInterface, unsigned __int64 aStorage, unsigned __int64 arDataValid)
{
	GameScript_Internal_BroadcastEventManager_LoadGame(&k18, aSaveLoadInterface, aStorage, arDataValid, str_wait, u10);
}
}   // namespace ns_GameScript_TeleportEventHandler_LoadGame

// @f4 0x14146c160  game/script/eventhandlers/BGSGameScriptTeleportEventHandler.cpp:71
namespace ns_GameScript_TeleportEventHandler_RegisterObjForEvents {
struct TeleportEventHandler;

struct TeleportEventHandler
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
    void RegisterObjForEvents();
};

void GameScript_Internal_BroadcastEventManager_Register(void*);

void TeleportEventHandler::RegisterObjForEvents()
{
    GameScript_Internal_BroadcastEventManager_Register(&m18);
}
}   // namespace ns_GameScript_TeleportEventHandler_RegisterObjForEvents

// @f4 0x14146c170  game/script/eventhandlers/BGSGameScriptTeleportEventHandler.cpp:78
namespace ns_GameScript_TeleportEventHandler_UnregisterObjForEvents {
struct TeleportEventHandler;

struct TeleportEventHandler
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
    void UnregisterObjForEvents();
};

void GameScript_Internal_BroadcastEventManager_Unregister(void*);

void TeleportEventHandler::UnregisterObjForEvents()
{
    GameScript_Internal_BroadcastEventManager_Unregister(&m18);
}
}   // namespace ns_GameScript_TeleportEventHandler_UnregisterObjForEvents

// @f4 0x14146c180  game/script/eventhandlers/BGSGameScriptTeleportEventHandler.cpp:84
namespace ns_GameScript_TeleportEventHandler_PlayerTeleported {
class BSFixedString;

template <class T>
class BSTThreadScrapSTLAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template <class U> struct rebind { typedef BSTThreadScrapSTLAllocator<U> other; };

    BSTThreadScrapSTLAllocator() {}
    template <class U> BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) {}
    ~BSTThreadScrapSTLAllocator() {}

    pointer allocate(size_type n);
    void deallocate(pointer p, size_type n);
    template <class U> void destroy(U* p) { p->~U(); }
    size_type max_size() const { return (size_t)-1 / sizeof(T); }
};

template <>
class BSTThreadScrapSTLAllocator<void>
{
public:
    typedef void value_type;
    typedef void* pointer;
    typedef const void* const_pointer;
    template <class U> struct rebind { typedef BSTThreadScrapSTLAllocator<U> other; };

    BSTThreadScrapSTLAllocator() {}
    template <class U> BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) {}
};

template <class F>
class BSTThreadScrapFunction : public std::function<F>
{
public:
    template <class Fx>
    BSTThreadScrapFunction(Fx f) : std::function<F>(f, BSTThreadScrapSTLAllocator<void>()) {}
};

template <class T>
class BSScrapArray;

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p)
        {
            if (_InterlockedDecrement(&p->iRefCount) == 0)
                delete p;
        }
    }
    T* pObject;
};

namespace BSScript
{
    class Variable;
    class IVirtualMachine;
    class IStackCallbackFunctor
    {
    public:
        virtual ~IStackCallbackFunctor();
        void DecRef()
        {
            if (_InterlockedDecrement(&iRefCount) == 0)
                delete this;
        }
        volatile long iRefCount;
    };
    bool ZeroFunctionArguments(BSScrapArray<Variable>& arArgs);
}

extern const BSFixedString sOnPlayerTeleportEventC;

namespace GameScript
{
    namespace Internal
    {
        class BroadcastEventManager
        {
        public:
            void Broadcast(BSScript::IVirtualMachine& arVM, const BSFixedString& arEventName,
                           const BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)>& arArgs,
                           const BSTSmartPointer<BSScript::IStackCallbackFunctor>& arCallback) const;
        };
    }

    class TeleportEventHandler
    {
    public:
        void PlayerTeleported() const throw();

        void* unk00[2];
        BSScript::IVirtualMachine* pVM;
        Internal::BroadcastEventManager kBroadcaster;
    };

    // src: PC_PDB_2019 0x14146c180
    void TeleportEventHandler::PlayerTeleported() const throw()
    {
        kBroadcaster.Broadcast(*pVM, sOnPlayerTeleportEventC, &BSScript::ZeroFunctionArguments, BSTSmartPointer<BSScript::IStackCallbackFunctor>());
    }
}
}   // namespace ns_GameScript_TeleportEventHandler_PlayerTeleported

// @f4 0x14146c220  game/script/eventhandlers/BGSGameScriptTeleportEventHandler.cpp:94
namespace ns_GameScript_TeleportEventHandler_DumpEventInformationToLog {
// src: PC_PDB_2019 0x14146c220 (declaration types; members are read and written at byte offsets)

extern uint8_t str_empty[];
extern uint8_t str_s_7[];
extern uint8_t str_teleport[];
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_lambda_4a19ab8e_vftable[];
void BSStringT_char_64_FixedLengthMemoryManagementPol_SPrintF(uint8_t*, uint8_t*, uint8_t*);
void GameScript_Internal_BroadcastEventManager_DumpEventInformationToLog(uint8_t*, uint8_t*, uint8_t*, uint64_t, uint8_t*, uint8_t*);
void BSFixedString_ctor(uint8_t*);
void BSFixedString_dtor(uint8_t*);
void BSScript_ICachedErrorMessage_ctor(uint8_t*);
void BSScript_ICachedErrorMessage_dtor(uint8_t*);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(uint8_t*, uint8_t*, int32_t);

void GameScript_TeleportEventHandler_DumpEventInformationToLog(uint8_t* self, uint8_t* apLinePrefix, uint64_t aObject, uint8_t* aScriptName, uint8_t* arLogger)
{
    uint64_t l78[2];
    uint64_t l68[2];
    uint64_t indentedPrefix[10];
    uint64_t h8;
    *(uint64_t*)((uint8_t*)indentedPrefix + 0x40) = (uint64_t)0;
    *(uint32_t*)((uint8_t*)indentedPrefix + 0x48) = 0;
    BSStringT_char_64_FixedLengthMemoryManagementPol_SPrintF(((uint8_t*)indentedPrefix), str_s_7, apLinePrefix);
    h8 = (uint64_t)apLinePrefix;
    BSScript_ICachedErrorMessage_ctor(((uint8_t*)l78));
    *(uint64_t*)(l78) = (uint64_t)BSScript_Internal_CachedErrorMessageImpl_lambda_4a19ab8e_vftable;
    *(uint64_t*)((uint8_t*)l78 + 0x8) = (uint64_t)(uint8_t*)&h8;
    BSFixedString_ctor(((uint8_t*)l68));
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(arLogger, ((uint8_t*)l78), 0);
    BSFixedString_dtor(((uint8_t*)l68));
    BSScript_ICachedErrorMessage_dtor(((uint8_t*)l78));
    GameScript_Internal_BroadcastEventManager_DumpEventInformationToLog((self + 0x18), (uint8_t*)((*(uint64_t*)((uint8_t*)indentedPrefix + 0x40) != (uint64_t)0) ? *(uint64_t*)((uint8_t*)indentedPrefix + 0x40) : (uint64_t)str_empty), str_teleport, aObject, aScriptName, arLogger);
}
}   // namespace ns_GameScript_TeleportEventHandler_DumpEventInformationToLog

// @f4 0x14146c330  game/script/eventhandlers/BGSGameScriptTeleportEventHandler.cpp:100
namespace ns_BGSGameScriptTeleportEventHandler_lambda_4a19ab8e_operator_call {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* a_string);
};

// Fixed 1 KB text buffer filled by a printf-style formatter.
struct FormatBuffer
{
    char        text[0x400];
    const char* result;
    int         length;

    FormatBuffer() : result(0), length(0) {}
};

void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(FormatBuffer* a_buffer, const char* a_format, ...);

// Builds the "Animation Events:" header line, prefixed by the owner's indent string.
void BGSGameScriptTeleportEventHandler_lambda_4a19ab8e_operator_call(const char** a_prefix, BSFixedString* arMessage)
{
    FormatBuffer buffer;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buffer, "%sTeleport Events:", *a_prefix);
    *arMessage = buffer.result ? buffer.result : "";
}
}   // namespace ns_BGSGameScriptTeleportEventHandler_lambda_4a19ab8e_operator_call

// @f4 0x14146c390  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_4a19ab8e {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_4a19ab8e_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_4a19ab8e(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_4a19ab8e_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_4a19ab8e

// @f4 0x14146c480  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4a19ab8e_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_4a19ab8e_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_4a19ab8e_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_4a19ab8e_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4a19ab8e_ctor

// @f4 0x14146c4f0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4a19ab8e_dtor {
// An object with a member at +0x10.  src: reasoned name
struct BSFixedString {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_4a19ab8e_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_4a19ab8e_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4a19ab8e_dtor

// @f4 0x14146c510
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_4a19ab8e {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_4a19ab8e {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_4a19ab8e* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_4a19ab8e* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_4a19ab8e* CachedErrorMessageImpl_4a19ab8e::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_4a19ab8e

// @f4 0x14146c580
namespace ns_GameScript_TeleportEventHandler_scalar_deleting_dtor {
struct TeleportEventHandler;
struct IVirtualMachine;

struct TeleportEventHandler
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    IVirtualMachine* spVM; // +0x10
    uint8_t pad18[0x8];
    unsigned char m20; // +0x20
    uint8_t pad21[0xf];
    unsigned char m30; // +0x30
};

struct IVirtualMachine
{
    virtual void* vf0(int);
    int uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char GameScript_TeleportEventHandler_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_TeleportEventHandler;
void* BSTArray_Clear_BSScript_Object(void*, unsigned char);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_dtor(void*);

void* GameScript_TeleportEventHandler_scalar_deleting_dtor(TeleportEventHandler* apArg1, int apArg2)
{
    apArg1->m0 = GameScript_TeleportEventHandler_vftable;
    BSTArray_Clear_BSScript_Object(&apArg1->m20, 1);
    BSTArrayBase_dtor(&apArg1->m30);
    BSTArrayHeapAllocator_dtor(&apArg1->m20);
    if (apArg1->spVM != 0)
    {
        IVirtualMachine* value4 = apArg1->spVM;
        if (_InterlockedDecrement((long*)&apArg1->spVM->uiRefCount) == 0)
        {
            value4->vf0(1);
        }
    }
    BSTSingletonSDMBase_pinstanceS_TeleportEventHandler = 0;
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
}   // namespace ns_GameScript_TeleportEventHandler_scalar_deleting_dtor

// @f4 0x14146c630  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4a19ab8e_GetErrorMsg {
struct BSFixedString {
    const char* data;
    bool operator==(const BSFixedString& rhs) const { return data == rhs.data; }
};

extern "C" {
    extern uint32_t BSFixedString_QEmptyString_local_static_guard;
    extern BSFixedString BSFixedString_QEmptyString_empty;
    extern const char str_empty[];
    extern const char str_sTeleport_Events[];
    void atexit_BSFixedString_QEmptyString_empty();
    int atexit(void (*fn)());
    BSFixedString* BSFixedString_ctor_char(BSFixedString* self, const char* s);
    void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(void* buf, const char* fmt, const char* arg);
    BSFixedString* BSFixedString_operator_shl(BSFixedString* self, const char* s);
    BSFixedString* BSFixedString_operator_assign(BSFixedString* self, const BSFixedString& rhs);
}

struct BSStringT {
    char buf[0x400];
    const char* pData;
    uint32_t size;
    BSStringT() : pData(0), size(0) {}
    const char* CStr() const { return pData ? pData : str_empty; }
};

struct CachedErrorMessageImpl {
    void* vtbl;
    const char** pStr;
    BSFixedString cachedMsg;

    // Formats and caches the error message string on first query.
    // src: PC_PDB_2019 0x14146c630
    void GetErrorMsg(BSFixedString* arMessage) const;
};

void CachedErrorMessageImpl::GetErrorMsg(BSFixedString* arMessage) const {
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, str_empty);
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (cachedMsg == BSFixedString_QEmptyString_empty) {
        const char* s = *pStr;
        {
            BSStringT b;
            BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&b, str_sTeleport_Events, s);
            const char* c = b.CStr();
            BSFixedString_operator_shl(const_cast<BSFixedString*>(&cachedMsg), c);
        }
    }
    BSFixedString_operator_assign(arMessage, cachedMsg);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4a19ab8e_GetErrorMsg

// @f4 0x142ade960  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptTeleportEventHandler {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BGSGameScriptTeleportEventHandler;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptTeleportEventHandler();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptTeleportEventHandler()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSGameScriptTeleportEventHandler, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptTeleportEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptTeleportEventHandler

// @f4 0x142ade990  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptTeleportEventHandler {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSGameScriptTeleportEventHandler[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptTeleportEventHandler();

void init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptTeleportEventHandler()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSGameScriptTeleportEventHandler, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptTeleportEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptTeleportEventHandler

// @f4 0x142ade9c0  game/script/eventhandlers/BGSGameScriptTeleportEventHandler.cpp:26
class BSFixedString;
extern BSFixedString sOnPlayerTeleportEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnPlayerTeleportEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnPlayerTeleport" event literal.
void InitializeOnPlayerTeleportFixedString()
{
    BSFixedString_ctor_char(&sOnPlayerTeleportEventC, "OnPlayerTeleport");
    atexit_atonexit(atexit_sOnPlayerTeleportEventC);
}

// @f4 0x142ade9f0  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptTeleportEventHandler {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BGSGameScriptTeleportEventHandler;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptTeleportEventHandler();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSGameScriptTeleportEventHandler()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSGameScriptTeleportEventHandler, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptTeleportEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptTeleportEventHandler

// @f4 0x142adea20  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptTeleportEventHandler {
class BSFixedString;

extern BSFixedString sStateVarNameC_BGSGameScriptTeleportEventHandler;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptTeleportEventHandler();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSGameScriptTeleportEventHandler()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSGameScriptTeleportEventHandler, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptTeleportEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptTeleportEventHandler

// @f4 0x142adea50  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptTeleportEventHandler {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSGameScriptTeleportEventHandler[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptTeleportEventHandler();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptTeleportEventHandler()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSGameScriptTeleportEventHandler, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptTeleportEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptTeleportEventHandler

// @f4 0x142bfba00
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSGameScriptTeleportEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptTeleportEventHandler() { BSFixedString_dtor(&sBaseObjectNameC_BGSGameScriptTeleportEventHandler); }

// @f4 0x142bfba10
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptTeleportEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSGameScriptTeleportEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptTeleportEventHandler() { BSFixedString_dtor(&sEmptyStateNameC_BGSGameScriptTeleportEventHandler); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptTeleportEventHandler

// @f4 0x142bfba20
namespace ns_atexit_sOnPlayerTeleportEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnPlayerTeleportEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnPlayerTeleportEventC() { BSFixedString_dtor(&sOnPlayerTeleportEventC); }
}   // namespace ns_atexit_sOnPlayerTeleportEventC

// @f4 0x142bfba30
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptTeleportEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSGameScriptTeleportEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptTeleportEventHandler() { BSFixedString_dtor(&sSelfVarNameC_BGSGameScriptTeleportEventHandler); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptTeleportEventHandler

// @f4 0x142bfba40
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSGameScriptTeleportEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptTeleportEventHandler() { BSFixedString_dtor(&sStateVarNameC_BGSGameScriptTeleportEventHandler); }

// @f4 0x142bfba50
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptTeleportEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSGameScriptTeleportEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptTeleportEventHandler() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSGameScriptTeleportEventHandler); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptTeleportEventHandler
