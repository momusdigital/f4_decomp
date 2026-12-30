// Functions of game/script/eventhandlers/BGSGameScriptBroadcastEventMgr in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <new>
#include "BSIntrusiveRefCounted.h"
#include <atomic>
#include <stdint.h>
#include "shared/MessageObject.h"
#include "shared/StringHandle.h"
#include "BSFixedString.h"
#include "enums/BSContainer.h"

// @f4 0x1412e8940  game/script/eventhandlers/BGSGameScriptBroadcastEventMgr.cpp:30
namespace ns_GameScript_Internal_BroadcastEventManager_ctor {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSReadWriteLock {
    BSReadWriteLock() : writerThread(0), lockCount(0) {}

    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

namespace GameScript {
namespace Internal {
// Keeps the scripts registered for broadcast events.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BroadcastEventManager {
public:
    BroadcastEventManager();

    BSReadWriteLock lock;
    BSTArray events;
};

// src: modding community (Buffout 4 PDB)
BroadcastEventManager::BroadcastEventManager()
{
}
}
}
}   // namespace ns_GameScript_Internal_BroadcastEventManager_ctor

// @f4 0x1412e8a20  game/script/eventhandlers/BGSGameScriptBroadcastEventMgr.cpp:45
namespace ns_GameScript_Internal_BroadcastEventManager_SaveGame {
// Acquires a thread-affine reference to the object.  src: reasoned name
extern "C" void BSSpinLock_Lock(void* object, uint32_t flags);

// Ensures the stream buffer has room for the requested write.  src: reasoned name
extern "C" int BSStorage_PrepareStreamBuffer(void* stream, uint32_t size);

// Notifies the stream listeners after a successful write.  src: reasoned name
extern "C" void BSTArray_ForEach_lambda_54439b4d(void* target, void* params);

// The stream's write pointer.  src: reasoned name
struct StreamBuffer {
    char pad00[0x10];
    uint8_t* writePtr;  // 0x10
};

// The stream: vtable, buffer at 0x10 and the memory-buffer flag at 0x18.  src: reasoned name
struct Stream {
    void** vtable;        // 0x00
    char pad08[8];
    StreamBuffer* buffer; // 0x10
    uint8_t flag18;       // 0x18
};

// The stream's write method at slot 5.  src: reasoned name
struct StreamVtable {
    void (*unknown00[5])();
    int (*Write)(Stream* self, uint32_t size, void* data);  // 0x28
};

// The listener notification parameters.  src: reasoned name
struct NotifyParams {
    bool* flag;    // 0x00
    void* stream;  // 0x08
    void* arg;     // 0x10
};

// A thread-affine reference-counted object with the value at 0x18.  src: reasoned name
struct ThreadRefObject {
    uint32_t threadId;         // 0x00
    volatile long refCount;    // 0x04
    char target;               // 0x08
    char pad09[0x0f];
    uint32_t value;            // 0x18
};

// Writes the object's value to the stream, notifies the listeners and releases the reference.  src: reasoned name
bool WriteAndRelease(ThreadRefObject* self, void* aSaveLoadInterface, Stream* stream)
{
    BSSpinLock_Lock(self, 0);

    uint32_t value = self->value;
    bool ok;

    int result;
    if (stream->flag18 != 0 && stream->buffer != NULL)
    {
        result = BSStorage_PrepareStreamBuffer(stream, 4);
        if (result == 0)
        {
            StreamBuffer* buffer = stream->buffer;
            *(uint32_t*)buffer->writePtr = value;
            buffer->writePtr += 4;
        }
    }
    else
    {
        result = ((StreamVtable*)*(void***)stream)->Write(stream, 4, &value);
    }
    ok = (result == 0);

    if (ok)
    {
        NotifyParams params = { &ok, stream, aSaveLoadInterface };
        BSTArray_ForEach_lambda_54439b4d(&self->target, &params);
    }

    bool success = ok;

    long old = self->refCount;
    long next = old - 1;
    if (next == 0)
    {
        self->threadId = next;
        _mm_mfence();
        _InterlockedCompareExchange(&self->refCount, next, old);
    }
    else
    {
        _InterlockedDecrement(&self->refCount);
    }

    return success;
}
}   // namespace ns_GameScript_Internal_BroadcastEventManager_SaveGame

// @f4 0x1412e9030  game/script/eventhandlers/BGSGameScriptBroadcastEventMgr.cpp:155
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_GameScript_Internal_BroadcastEventManager_DumpEventInformationToLog {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    uint32_t QLength() const;

    void* pData;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T* begin() const { const T* p = 0; if (size) p = (const T*)QBuffer(); return p; }
    const T* end() const { if (!size) return 0; return (const T*)QBuffer() + size; }
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }
    T& operator*() const { return *pObject; }

    T* pObject;
};

namespace BSScript
{
    class Object
    {
    public:
        uint64_t GetHandle() const;
    };

    bool IsTypeOrParentType(const BSFixedString& arTypeName, const Object& arObject);

    // an error message built only when it is shown
    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
        virtual void GetErrorMsg(BSFixedString& arMessage) const = 0;
    };

    class ErrorLogger
    {
    public:
        enum Severity
        {
            kInfo = 0,
            kWarning = 1,
            kError = 2,
            kFatal = 3
        };

        void PostError(const ICachedErrorMessage& arMessage, Severity aeSeverity) { PostCachedError(arMessage, aeSeverity); }

    private:
        void PostCachedError(const ICachedErrorMessage& arMessage, Severity aeSeverity);
    };
}

// vftable of the CachedErrorMessageImpl holding the dump lambda
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_c45d90f3_vftable[];

// the dump lambda: captures the registered object and the line's texts
struct DumpEventLambda
{
    DumpEventLambda(const BSTSmartPointer<BSScript::Object>& arspObject, const char* apLinePrefix, const char* apEventName) : rspObject(arspObject), pLinePrefix(apLinePrefix), pEventName(apEventName) {}

    const BSTSmartPointer<BSScript::Object>& rspObject;
    const char* pLinePrefix;
    const char* pEventName;
};

namespace BSScript
{
    namespace Internal
    {
        // the ICachedErrorMessage whose vftable is set by hand
        class __declspec(novtable) CachedErrorMessageBase : public ICachedErrorMessage
        {
        protected:
            explicit CachedErrorMessageBase(const void* const* apVftable) { *(const void* const**)this = apVftable; }
        };

        // CachedErrorMessageImpl<lambda>: builds the message with the lambda
        class __declspec(novtable) DumpEventMessage : public CachedErrorMessageBase
        {
        public:
            explicit DumpEventMessage(const DumpEventLambda& arFunctor) : CachedErrorMessageBase(BSScript_Internal_CachedErrorMessageImpl_lambda_c45d90f3_vftable), rFunctor(arFunctor) {}

            virtual void GetErrorMsg(BSFixedString& arMessage) const;

            const DumpEventLambda& rFunctor;    // +0x08
            BSFixedString sMessage;             // +0x10
        };
    }
}

namespace GameScript
{
    namespace Internal
    {
        class BroadcastEventManager
        {
        public:
            void DumpEventInformationToLog(const char* apLinePrefix, const char* apEventName, uint64_t aObject, const BSFixedString& aScriptName, BSScript::ErrorLogger& arLogger) const throw();

            mutable BSSpinLock EventLock;                                                                    // +0x00
            BSTArray<BSTSmartPointer<BSScript::Object>, BSTArrayHeapAllocator> WantsEvents;                  // +0x08
        };
    }
}

// src: PC_PDB_2019 0x1412e9030
void GameScript::Internal::BroadcastEventManager::DumpEventInformationToLog(const char* apLinePrefix, const char* apEventName, uint64_t aObject, const BSFixedString& aScriptName, BSScript::ErrorLogger& arLogger) const throw()
{
    BSAutoLock<BSSpinLock> kLock(EventLock);
    for (const BSTSmartPointer<BSScript::Object>& spObject : WantsEvents)
    {
        if (spObject.pObject && spObject->GetHandle() == aObject && (aScriptName.QLength() == 0 || BSScript::IsTypeOrParentType(aScriptName, *spObject)))
            arLogger.PostError(BSScript::Internal::DumpEventMessage(DumpEventLambda(spObject, apLinePrefix, apEventName)), BSScript::ErrorLogger::kInfo);
    }
}
}   // namespace ns_GameScript_Internal_BroadcastEventManager_DumpEventInformationToLog
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1412e91b0  game/script/eventhandlers/BGSGameScriptBroadcastEventMgr.cpp:182
namespace ns_GameScript_Internal_BroadcastEventManager_RegisterImpl {
// The engine's dynamic array (only what this unit uses).
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& aItem);

    // Returns the index of the first element equal to the item, or -1.
    uint32_t GetItemIndex(const T& aItem) const {
        uint32_t uiIndex = (uint32_t)-1;
        for (uint32_t i = 0; i < size && uiIndex == (uint32_t)-1; ++i) {
            if (static_cast<T*>(this->data)[i] == aItem) {
                uiIndex = i;
            }
        }
        return uiIndex;
    }
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    bool operator==(const BSTSmartPointer& aRhs) const { return pObject == aRhs.pObject; }

    T* pObject;
};

namespace BSScript {
class Object;
}

namespace GameScript {
namespace Internal {

class BroadcastEventManager {
private:
    void RegisterImpl(const BSTSmartPointer<BSScript::Object>& aspObject);

    uint64_t uiLock;
    BSTArray<BSTSmartPointer<BSScript::Object> > RegisteredObjects;
};

// Adds the object to the registered list unless it is already there.
// src: PC_PDB_2019 0x1412e91b0
void BroadcastEventManager::RegisterImpl(const BSTSmartPointer<BSScript::Object>& apObject) {
    if (RegisteredObjects.GetItemIndex(apObject) == (uint32_t)-1) {
        RegisteredObjects.Add(apObject);
    }
}

}  // namespace Internal
}  // namespace GameScript
}   // namespace ns_GameScript_Internal_BroadcastEventManager_RegisterImpl

// @f4 0x1412e9210  game/script/eventhandlers/BGSGameScriptBroadcastEventMgr.cpp:193
namespace ns_GameScript_Internal_BroadcastEventManager_UnregisterImpl {
namespace BSScript { class Object; }

struct ObjectSmartPtr
{
    BSScript::Object* pObject;
};

struct ObjectArray
{
    ObjectSmartPtr* pData;
    uint32_t uiCapacity;
    uint32_t pad0c;
    uint32_t uiSize;

    uint32_t Find(const ObjectSmartPtr& arItem) const
    {
        uint32_t uiIndex = 0xFFFFFFFF;
        for (uint32_t i = 0; i < uiSize && uiIndex == 0xFFFFFFFF; ++i)
        {
            if (pData[i].pObject == arItem.pObject)
                uiIndex = i;
        }
        return uiIndex;
    }
};

void BSTArray_RemoveFast_BSScript_Object(ObjectArray* apArray, uint32_t auiIndex, uint32_t auiCount);

namespace GameScript { namespace Internal {
class BroadcastEventManager
{
public:
    void UnregisterImpl(const ObjectSmartPtr& apObject);

    char pad0[8];
    ObjectArray kObjects;
};

// src: PC_PDB_2019 0x1412e9210
void BroadcastEventManager::UnregisterImpl(const ObjectSmartPtr& apObject)
{
    uint32_t uiIndex = kObjects.Find(apObject);
    if (uiIndex != 0xFFFFFFFF)
        BSTArray_RemoveFast_BSScript_Object(&kObjects, uiIndex, 1);
}
}}
}   // namespace ns_GameScript_Internal_BroadcastEventManager_UnregisterImpl

// @f4 0x1412e9290  game/script/eventhandlers/BGSGameScriptBroadcastEventMgr.cpp:55
namespace ns_BGSGameScriptBroadcastEventMgr_lambda_54439b4d_operator_call {
extern "C" int BSStorage_PrepareStreamBuffer(void* self, int a);

struct Cls {
    uint8_t* unk00;
    uint8_t* unk08;
    uint8_t* unk10;
};

struct Sub {
    uint8_t unk00[0x10];
    uint8_t* unk10;
    uint8_t unk18;
};

extern "C" bool BGSGameScriptBroadcastEventMgr_lambda_54439b4d_operator_call(Cls* self, void** apObj)
{
    void* rdx = *apObj;
    void** vtbl = *reinterpret_cast<void***>(self->unk10);
    void* rax = reinterpret_cast<void*(*)(void*, void*)>(vtbl[8])(self->unk10, rdx);
    Sub* rbx = reinterpret_cast<Sub*>(self->unk08);
    void* local = rax;
    int eax;
    if (rbx->unk18 != 0 && rbx->unk10 != nullptr) {
        eax = BSStorage_PrepareStreamBuffer(rbx, 8);
        if (eax == 0) {
            uint8_t* r8 = rbx->unk10;
            void* rcx = local;
            void** rdx2 = *reinterpret_cast<void***>(r8 + 0x10);
            *rdx2 = rcx;
            *reinterpret_cast<uint8_t**>(r8 + 0x10) += 8;
        }
    } else {
        void** vtbl2 = *reinterpret_cast<void***>(rbx);
        eax = reinterpret_cast<int(*)(void*, int, void**)>(vtbl2[5])(rbx, 8, &local);
    }
    uint8_t* rax2 = self->unk00;
    uint8_t cl = (eax == 0) ? 1 : 0;
    *rax2 = cl;
    uint8_t* rcx2 = self->unk00;
    return *rcx2 != 0;
}
}   // namespace ns_BGSGameScriptBroadcastEventMgr_lambda_54439b4d_operator_call

// @f4 0x1412e9340  game/script/eventhandlers/BGSGameScriptBroadcastEventMgr.cpp:97
namespace ns_BGSGameScriptBroadcastEventMgr_lambda_b9860220_operator_call {
int BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(uint8_t *, char *, uint64_t, uint64_t, ...);
uint8_t * BSFixedString_operator_shl(uint8_t *, char *);

void BGSGameScriptBroadcastEventMgr_lambda_b9860220_operator_call(uint64_t *self,uint8_t *arsError)
{
    char *v1;
    struct { uint8_t f0[1024]; char *f1; uint32_t f2; } serrorBuffer;

    serrorBuffer.f1 = (char *)0x0;
    serrorBuffer.f2 = 0;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(serrorBuffer.f0,"Object with save ID 0x%016I64X is missing, discarding %s event registration", *(uint64_t *)*self,*(uint64_t *)self[1]);
    v1 = "";
    if (serrorBuffer.f1 != (char *)0x0) {
        v1 = serrorBuffer.f1;
    }
    BSFixedString_operator_shl(arsError,v1);
    return;
}
}   // namespace ns_BGSGameScriptBroadcastEventMgr_lambda_b9860220_operator_call

// @f4 0x1412e93d0  game/script/eventhandlers/BGSGameScriptBroadcastEventMgr.cpp:139
extern __declspec(thread) uint32_t etMemContextS;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BGSGameScriptBroadcastEventMgr_lambda_0f4e478a_operator_call(char* self, char* apObject)
{
    uint32_t value1 = etMemContextS;
    etMemContextS = 0x12;
    char* value2 = *reinterpret_cast<char**>(self);
    char* value3 = *reinterpret_cast<char**>((self + 0x18));
    char* value4 = *reinterpret_cast<char**>(value2);
    char* value5 = *reinterpret_cast<char**>((self + 0x10));
    char* value6 = *reinterpret_cast<char**>((self + 0x8));
    (*reinterpret_cast<void (***)(char*, char*, char*, char*, char*)>(value2))[45](value2, apObject, value6, value5, value3);
    etMemContextS = value1;
    return 1;
}

// @f4 0x1412e9470  game/script/eventhandlers/BGSGameScriptBroadcastEventMgr.cpp:158
namespace ns_BGSGameScriptBroadcastEventMgr_lambda_e39e3f7f_operator_call {
extern "C" void* BSScript_Object_GetHandle(void* object);
extern "C" int32_t BSFixedString_QLength(void* object);
extern "C" bool BSScript_IsTypeOrParentType(void* object, void* value);
extern "C" void BSScript_ICachedErrorMessage_ctor(void* builder);
extern "C" void BSFixedString_ctor(void* message);
extern "C" void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* target, void* builder, bool flag);
extern "C" void BSFixedString_dtor(void* message);
extern "C" void BSScript_ICachedErrorMessage_dtor(void* builder);

extern "C" uint8_t BSScript_Internal_CachedErrorMessageImpl_lambda_c45d90f3_vftable[];

// The argument passed to the check.  src: reasoned name
struct ErrorArgument
{
    void* m_pField00;  // 0x00
};

// The object performing the check.  src: reasoned name
struct ErrorObject
{
    void* m_pField00;  // 0x00
    void* m_pField08;  // 0x08
    void* m_pField10;  // 0x10
    void* m_pField18;  // 0x18
    void* m_pField20;  // 0x20
};

// The captured values.  src: reasoned name
struct ErrorCapture
{
    ErrorArgument* m_pArgument;  // 0x00
    void* m_pField08;            // 0x08
    void* m_pField10;            // 0x10
};

// The stack error-message builder.  src: reasoned name
struct ErrorBuilder
{
    void* m_pVtable;        // 0x00
    ErrorCapture* m_pCapture; // 0x08
    void* m_kMessage;       // 0x10
    ErrorCapture m_kCapture; // 0x18
};

// src: reasoned name — reports the error if the object check fails.
int32_t BGSGameScriptBroadcastEventMgr_lambda_e39e3f7f_operator_call(ErrorObject* self, ErrorArgument* aspEventTarget)
{
    if (!aspEventTarget->m_pField00)
        return BSContainer::Continue;

    if (BSScript_Object_GetHandle(aspEventTarget->m_pField00) != self->m_pField10)
        return BSContainer::Continue;

    if (BSFixedString_QLength(self->m_pField18))
    {
        if (!BSScript_IsTypeOrParentType(self->m_pField18, aspEventTarget->m_pField00))
            return BSContainer::Continue;
    }

    ErrorBuilder builder;
    builder.m_kCapture.m_pArgument = aspEventTarget;
    builder.m_kCapture.m_pField08 = self->m_pField00;
    builder.m_kCapture.m_pField10 = self->m_pField08;

    void* target = self->m_pField20;
    BSScript_ICachedErrorMessage_ctor(&builder);
    builder.m_pVtable = BSScript_Internal_CachedErrorMessageImpl_lambda_c45d90f3_vftable;
    builder.m_pCapture = &builder.m_kCapture;

    BSFixedString_ctor(&builder.m_kMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(target, &builder, false);

    BSFixedString_dtor(&builder.m_kMessage);
    BSScript_ICachedErrorMessage_dtor(&builder);
    return BSContainer::Continue;
}
}   // namespace ns_BGSGameScriptBroadcastEventMgr_lambda_e39e3f7f_operator_call

// @f4 0x1412e9560  game/script/eventhandlers/BGSGameScriptBroadcastEventMgr.cpp:164
namespace ns_BGSGameScriptBroadcastEventMgr_lambda_c45d90f3_operator_call {
// src: modding community (shared symbol map)
class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);

    const char* data;
};

struct Source
{
    void* inner;
};

struct Event
{
    Source* source;    // 0x00
    const char* name;            // 0x08
    const char* type;            // 0x10
};

struct Text
{
    char buffer[0x400];
    const char* result;
    int length;
};

extern const char str_empty[];

void BSScript_Object_CastToString(void* a, char* buf, uint32_t size, uint32_t flags);
void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(Text* out, const char* fmt, const char* a, const char* b, const char* c);

void BGSGameScriptBroadcastEventMgr_lambda_c45d90f3_operator_call(Event* ev, BSFixedString* arMessage)
{
    char pobjName[0x400];
    BSScript_Object_CastToString(*(void**)ev->source, pobjName, 0x400, 0);
    Text buffer;
    buffer.result = 0;
    buffer.length = 0;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buffer, "%s%s is registered for %s events", ev->name, pobjName, ev->type);
    *arMessage = buffer.result ? buffer.result : str_empty;
}
}   // namespace ns_BGSGameScriptBroadcastEventMgr_lambda_c45d90f3_operator_call

// @f4 0x1412e9610  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_BGSGameScriptBroadcastEventMgr {
namespace BSScript { class Object; }
extern void BSScript_Object_IncRef(BSScript::Object*) throw();

struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(BSScript::Object* object) { BSScript_Object_IncRef(object); }
};

template<class T, class Policy>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other) : ptr(other.ptr) {
        if (other.ptr)
            Policy::Acquire(other.ptr);
    }
private:
    T* ptr;
};
typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<class T, class Allocator>
template<class P>
// src: PC_PDB_2019 0x1412e9610
void BSTArray<T, Allocator>::ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0) {
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) T(aP0);
}

template void BSTArray<ObjectPtr, BSTArrayHeapAllocator>::ConstructItems<const ObjectPtr&>(
    unsigned, unsigned, const ObjectPtr&);
}   // namespace ns_BSTArray_ConstructItems_BGSGameScriptBroadcastEventMgr

// @f4 0x1412e9670  bscore/bstarrayalg.h:197
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSTSmartPointer_BSScript_Object_BSTSmartPointerIntrusiveRefCount_ArrayEqualFunctor(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}

// @f4 0x1412e96c0  bscore/bstarrayalg.h:220
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTSmartPointer_BSScript_Object_BSTSmartPointerIntrusiveRefCount_BSTArray(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}

// @f4 0x1412e97d0  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_54439b4d {
// src: PC_PDB_2019 0x1412e97d0
// BSTArray<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ForEach<lambda>
// (Game/Script/EventHandlers/BGSGameScriptBroadcastEventMgr.cpp): the walk of GameScript::Internal::BroadcastEventManager::SaveGame
// (0x1412e8a20) over the registered script objects. Its closure holds {bool* bSuccess, BSStorage* storage, const IVMSaveLoadInterface* vm}:
// every object's save id is written through the storage's stream buffer and the walk stops at the first failed write.

// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (BSStorageDefs::ErrorCode, BSStorageDefs::StreamBuffer; layout from the kept copies of
// BSStorage::FlushStreamBuffer (0x140455910) and BSStorage::PrepareStreamBuffer (0x140466520))
namespace BSStorageDefs
{
    enum ErrorCode
    {
        kSuccess = 0,
        kError = 1
    };

    class StreamBuffer
    {
    public:
        unsigned __int64 GetRemainingSize() const { return uiSize - (pCurrent - pBuffer); }
        unsigned __int64 GetUsedSize() const { return pCurrent - pBuffer; }

        unsigned __int64 uiSize;      // +0x00
        unsigned char* pBuffer;       // +0x08
        unsigned char* pCurrent;      // +0x10
    };
}

// src: PC_PDB_2019 (BSStorage; kept copies: Write<unsigned __int64> 0x1412cf070, FlushStreamBuffer 0x140455910,
// PrepareStreamBuffer 0x140466520)
class BSStorage : public BSIntrusiveRefCounted
{
public:
    virtual ~BSStorage();
    virtual unsigned __int64 GetSize() const = 0;
    virtual unsigned __int64 GetPosition() const = 0;
    virtual BSStorageDefs::ErrorCode Seek(unsigned __int64 auiOffset, int aeSeekMode) const = 0;
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiBytes, unsigned char* apBuffer) const = 0;
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiBytes, const unsigned char* apBuffer) = 0;

    // Writes a value through the stream buffer when it is active, falling back to the virtual Write.
    // Q14: forced inline, as are FlushStreamBuffer and PrepareStreamBuffer below: the build that made the executable
    // inlined the three (and the closure's call operator) into the walk, and cl will not inline PrepareStreamBuffer
    // into this walk on its own.
    template <class T>
    __forceinline BSStorageDefs::ErrorCode Write(T aValue)
    {
        BSStorageDefs::ErrorCode eResult;
        if (UseStreamBuffer && upStreamBuffer)
        {
            eResult = PrepareStreamBuffer(sizeof(T));
            if (eResult == BSStorageDefs::kSuccess)
            {
                BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer;
                *reinterpret_cast<T*>(pBuffer->pCurrent) = aValue;
                pBuffer->pCurrent += sizeof(T);
            }
        }
        else
        {
            eResult = Write(sizeof(T), reinterpret_cast<const unsigned char*>(&aValue));
        }
        return eResult;
    }

protected:
    // Hands the buffered bytes to the virtual Write and restarts the buffer.
    __forceinline BSStorageDefs::ErrorCode FlushStreamBuffer()
    {
        BSStorageDefs::ErrorCode eResult = BSStorageDefs::kSuccess;
        if (upStreamBuffer->GetUsedSize() != 0)
        {
            UseStreamBuffer = false;
            eResult = Write(upStreamBuffer->GetUsedSize(), upStreamBuffer->pBuffer);
            UseStreamBuffer = true;
            upStreamBuffer->pCurrent = upStreamBuffer->pBuffer;
        }
        return eResult;
    }

    // Makes room for a value of auiBytes in the stream buffer, flushing it first when it is short.
    __forceinline BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiBytes)
    {
        BSStorageDefs::ErrorCode eResult = BSStorageDefs::kSuccess;
        if (upStreamBuffer->GetRemainingSize() < auiBytes)
        {
            eResult = FlushStreamBuffer();
            if (eResult == BSStorageDefs::kSuccess && upStreamBuffer->GetRemainingSize() < auiBytes)
                eResult = BSStorageDefs::kError;
        }
        return eResult;
    }

    BSStorageDefs::StreamBuffer* upStreamBuffer;   // +0x10
    bool UseStreamBuffer;                          // +0x18
};

namespace BSScript
{
    class Object;

    // src: PC_PDB_2019 (BSScript::IVMSaveLoadInterface; only slot 8 is used here, it answers an object's save id)
    class IVMSaveLoadInterface
    {
    public:
        virtual ~IVMSaveLoadInterface();
        virtual void unresolved_vfunc_1();
        virtual void unresolved_vfunc_2();
        virtual void unresolved_vfunc_3();
        virtual void unresolved_vfunc_4();
        virtual void unresolved_vfunc_5();
        virtual void unresolved_vfunc_6();
        virtual void unresolved_vfunc_7();
        virtual unsigned __int64 GetObjectID(const Object* apObject) const;   // +0x40
    };
}

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount, BSTSmartPointer<T, RefCount>)
struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* pObject;
};

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ScriptObjectPointer;

// The closure of BroadcastEventManager::SaveGame, by reference: the success flag, the storage and the interface
// that ids the objects.
struct lambda_54439b4d1d3f6dc4c3608b3e9e7cfa5a
{
    bool* pbSuccess;
    BSStorage* pStorage;
    const BSScript::IVMSaveLoadInterface* pSaveLoad;

    __forceinline BSContainer::ForEachResult operator()(const ScriptObjectPointer& arObject) const
    {
        *pbSuccess = (pStorage->Write(pSaveLoad->GetObjectID(arObject.pObject)) == BSStorageDefs::kSuccess);
        return *pbSuccess ? BSContainer::kContinue : BSContainer::kStop;
    }
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class U>
    class Iterator
    {
    public:
        explicit Iterator(U* apItem) : pItem(apItem) {}
        bool operator!=(const Iterator& arRhs) const { return pItem != arRhs.pItem; }
        Iterator& operator++() {
            ++pItem;
            return *this;
        }
        U& operator*() const { return *pItem; }

        U* pItem;
    };

    typedef Iterator<T> iterator;
    typedef Iterator<const T> const_iterator;

    iterator begin() { return iterator(!size ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(!size ? 0 : static_cast<T*>(data) + size); }
    const_iterator begin() const { return const_iterator(!size ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(!size ? 0 : static_cast<const T*>(data) + size); }

    template <class Func>
    BSContainer::ForEachResult ForEach(const Func& functor) const;
};

typedef BSTArray<ScriptObjectPointer, BSTArrayHeapAllocator> ScriptObjectArray;

template <>
template <>
BSContainer::ForEachResult ScriptObjectArray::ForEach<lambda_54439b4d1d3f6dc4c3608b3e9e7cfa5a>(
    const lambda_54439b4d1d3f6dc4c3608b3e9e7cfa5a& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it) {
        eResult = functor(*it);
        if (eResult != BSContainer::kContinue) {
            break;
        }
    }
    return eResult;
}
}   // namespace ns_BSTArray_ForEach_lambda_54439b4d

// @f4 0x1412e9930  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_e39e3f7f {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int BGSGameScriptBroadcastEventMgr_lambda_e39e3f7f_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_lambda_e39e3f7f(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = BGSGameScriptBroadcastEventMgr_lambda_e39e3f7f_operator_call(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_e39e3f7f

// @f4 0x1412e99a0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_c45d90f3 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_c45d90f3_vftable;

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

void BSScript_ErrorLogger_PostError_lambda_c45d90f3(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_c45d90f3_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_c45d90f3

// @f4 0x1412e9a20  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_b9860220 {
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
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
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
public:
    void PostErrorToLogger(char* text, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_b9860220_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_b9860220_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_b9860220

// @f4 0x1412e9aa0  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_BSScript_Object: construct the array allocator and base, then return it.
void* BSTArray_ctor_BSScript_Object(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x1412e9af0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b9860220_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_b9860220_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_b9860220_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_b9860220_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b9860220_ctor

// @f4 0x1412e9b30  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c45d90f3_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_c45d90f3_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_c45d90f3_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_c45d90f3_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c45d90f3_ctor

// @f4 0x1412e9b70  bsscript/BSScriptStack.h:84
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSScript_AutoMultiDispatchCallback_ctor(char* self, char* aspCallback)
{
    char* value1 = *reinterpret_cast<char**>(aspCallback);
    *reinterpret_cast<char**>(self) = value1;
    char* value2 = *reinterpret_cast<char**>(aspCallback);
    if (value2 != 0) {
        long interlockedIncrement = _InterlockedIncrement(reinterpret_cast<long*>((value2 + 0x8)));
    }
    char* value4 = *reinterpret_cast<char**>(self);
    if (value4 != 0) {
        char* value5 = *reinterpret_cast<char**>(value4);
        (*reinterpret_cast<void (***)(char*)>(value4))[3](value4);
    }
    return self;
}

// @f4 0x1412e9bb0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSScript_Object {
void BSTArray_Clear_BSScript_Object(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_dtor_BSScript_Object(void* apArg1)
{
    BSTArray_Clear_BSScript_Object(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace ns_BSTArray_dtor_BSScript_Object

// @f4 0x1412e9bf0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b9860220_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_b9860220_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_b9860220_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b9860220_dtor

// @f4 0x1412e9c10
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c45d90f3_dtor {
extern "C" void BSFixedString_dtor(void* p);
extern "C" void BSScript_ICachedErrorMessage_dtor(void* p);

// BSScript::ICachedErrorMessage // src: PDB 1.10.155
struct CachedErrorMessageBase {
    void* vftable;
    __int64 refCount;
};

// BSScript::Internal::CachedErrorMessageImpl<lambda_c45d90f3f35e188aaed57e7a51a3a7da> // src: PDB 1.10.155
struct CachedErrorMessageImpl {
    CachedErrorMessageBase base;
    char sCachedValue[8];
};

// BSScript::Internal::CachedErrorMessageImpl<lambda_c45d90f3f35e188aaed57e7a51a3a7da>::~CachedErrorMessageImpl() // src: PDB 1.10.155
void BSScript_Internal_CachedErrorMessageImpl_lambda_c45d90f3_dtor(CachedErrorMessageImpl* self)
{
    BSFixedString_dtor(&self->sCachedValue);
    BSScript_ICachedErrorMessage_dtor(self);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c45d90f3_dtor

// @f4 0x1412e9c30  bsscript/BSScriptStack.h:93
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSScript_AutoMultiDispatchCallback_dtor(char* self)
{
    char* value1 = *reinterpret_cast<char**>(self);
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        (*reinterpret_cast<void (***)(char*)>(value1))[4](value1);
    }
    char* value4 = *reinterpret_cast<char**>(self);
    if (value4 != 0) {
        long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>((value4 + 0x8)));
        if (interlockedDecrement == 0) {
            char* value6 = *reinterpret_cast<char**>(value4);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(value4))[0](value4, 1);
        }
        return;
    }
}

// @f4 0x1412e9d00
namespace ns_BSTSmartPointer_scalar_deleting_dtor_Object {
extern "C" int BSScript_Object_DecRef(void* self);
extern "C" void BSScript_Object_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct Cls {
    void* ptr;
};

extern "C" Cls* BSTSmartPointer_scalar_deleting_dtor_Object(Cls* self, uint32_t flags)
{
    void* p = self->ptr;
    if (p != nullptr) {
        if (BSScript_Object_DecRef(p) == 0) {
            BSScript_Object_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2U) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_scalar_deleting_dtor_Object

// @f4 0x1412e9db0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_b9860220 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct LocalCachedErrorMessageImpl {
    const void* const* vtable;
    void* capture;
    void* message;

    LocalCachedErrorMessageImpl* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(LocalCachedErrorMessageImpl* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
LocalCachedErrorMessageImpl* LocalCachedErrorMessageImpl::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_b9860220

// @f4 0x1412e9e20
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_c45d90f3 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct LocalCachedErrorMessageImpl {
    const void* const* vtable;
    void* capture;
    void* message;

    LocalCachedErrorMessageImpl* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(LocalCachedErrorMessageImpl* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
LocalCachedErrorMessageImpl* LocalCachedErrorMessageImpl::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_c45d90f3

// @f4 0x1412e9e90  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BGSGameScriptBroadcastEventMgr {
extern "C" void BSScript_Object_IncRef(void* object);

// A refcounted pointer element.  src: reasoned name
struct RefPtr
{
    void* m_pObject;

    RefPtr& operator=(const RefPtr& rhs)
    {
        m_pObject = rhs.m_pObject;
        if (rhs.m_pObject)
            BSScript_Object_IncRef(rhs.m_pObject);
        return *this;
    }
};

// src: reasoned name — a growable array of refcounted pointers.
class PtrArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

// src: reasoned name — appends a pointer and returns its index, or -1.
uint32_t BSTArray_Add_BGSGameScriptBroadcastEventMgr(PtrArray* self, const RefPtr* aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(self);
    uint32_t index = self->AddUninitialized(functor, self->capacity, 8);
    if (index != (uint32_t)-1)
    {
        RefPtr* slot = (RefPtr*)((char*)self->data + (size_t)index * 8);
        if (slot)
            *slot = *aValue;
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BGSGameScriptBroadcastEventMgr

// @f4 0x1412e9f10  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSScript_Object {
struct BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSScript_Object

// @f4 0x1412e9f50  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSScript_Object {
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);
extern void MemoryManager_UpdateInitState(uint64_t, uint64_t);
extern void BSTArrayHeapAllocator_Deallocate(uint64_t);
extern void BSScript_Object_dtor(uint64_t);
extern uint64_t BSScript_Object_DecRef(uint64_t);

void BSTArray_Clear_BSScript_Object(int64_t *self,char abFreeMemory)
{
  int64_t value1;
  int value2;
  uint64_t value3;
  int64_t *value4;

  value4 = (int64_t *)*self;
  if (value4 != (int64_t *)0x0) {
    if (*(uint32_t *)(self + 2) != 0) {
      value3 = (uint64_t)*(uint32_t *)(self + 2);
      do {
        value1 = *value4;
        if ((value1 != 0) && (value2 = (int)BSScript_Object_DecRef((uint64_t)(value1)), value2 == 0)) {
          BSScript_Object_dtor((uint64_t)(value1));
          if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)(&MemoryManager_Instance_uiinitFence));
          }
          MemoryManager_Deallocate((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)(value1), (uint64_t)(0));
        }
        value4 = value4 + 1;
        value3 = value3 - 1;
      } while (value3 != 0);
    }
    if (abFreeMemory != '\0') {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(self));
    }
    *(uint32_t *)(self + 2) = 0;
  }
  return;
}
}   // namespace ns_BSTArray_Clear_BSScript_Object

// @f4 0x1412ea010  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BSScript_Object {
class MemoryManager {
public:
    void UpdateInitState(unsigned*);
    void Deallocate(void*, bool);
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;

namespace BSScript {
class Object {
public:
    unsigned DecRef();
    void BSScript_Object_dtor();

    ~Object() { BSScript_Object_dtor(); }
    static void operator delete(void* object)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_Instance_cbuffer.UpdateInitState(&MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
};
}

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class RefCountPolicy>
class BSTSmartPointer {
    T* ptr;
public:
    ~BSTSmartPointer()
    {
        T* object = ptr;
        if (object && object->DecRef() == 0)
            delete object;
    }
};

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x1412ea010
void BSTArray<ObjectPtr, BSTArrayHeapAllocator>::DestructItems(
    unsigned aiStartIndex, unsigned aiCount)
{
    ObjectPtr* next = static_cast<ObjectPtr*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~ObjectPtr();
}
}   // namespace ns_BSTArray_DestructItems_BSScript_Object

// @f4 0x1412ea0a0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b9860220_GetErrorMsg {
struct BSFixedString {
    const char* data;
    bool operator==(const BSFixedString& rhs) const { return data == rhs.data; }
};

extern "C" {
    extern uint32_t BSFixedString_QEmptyString_local_static_guard;
    extern BSFixedString BSFixedString_QEmptyString_empty;
    extern const char str_empty[];
    extern const char str_Object_with_save_ID_0x_016I64X_is_missin_2[];
    void atexit_BSFixedString_QEmptyString_empty();
    int atexit(void (*fn)());
    BSFixedString* BSFixedString_ctor_char(BSFixedString* self, const char* s);
    void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(void* buf, const char* fmt, const char* a, const char* b);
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

struct Pair {
    const char** a;
    const char** b;
};

struct CachedErrorMessageImpl {
    void* vtbl;
    Pair* pPair;
    BSFixedString cachedMsg;
    void GetErrorMsg(BSFixedString* arMessage) const;
};

// Formats and caches the two-part error message string on first query.
// src: PC_PDB_2019 0x1412ea0a0
void CachedErrorMessageImpl::GetErrorMsg(BSFixedString* arMessage) const {
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, str_empty);
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (cachedMsg == BSFixedString_QEmptyString_empty) {
        Pair* s = pPair;
        {
            BSStringT b;
            BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&b, str_Object_with_save_ID_0x_016I64X_is_missin_2, *s->a, *s->b);
            const char* c = b.CStr();
            BSFixedString_operator_shl(const_cast<BSFixedString*>(&cachedMsg), c);
        }
    }
    BSFixedString_operator_assign(arMessage, cachedMsg);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b9860220_GetErrorMsg

// @f4 0x1412ea180  bsscript/BSScriptErrorLogger.h:164
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BGSGameScriptBroadcastEventMgr_lambda_c45d90f3_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_c45d90f3_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BGSGameScriptBroadcastEventMgr_lambda_c45d90f3_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(destination, &object->name);
}

// @f4 0x1412ea200  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSScript_Object {
struct BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 8  /* sizeof(BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace ns_BSTArray_MoveItems_BSScript_Object

// @f4 0x1412ea230  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSScript_Object {
extern void BSTArray_DestructItems_BSScript_Object(void* self, uint32_t index, uint32_t count);

void BSTArray_RemoveFast_BSScript_Object(void* self, uint32_t aiIndex, uint32_t aiHowMany)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x10);
    uint32_t tail = base->size - aiIndex - aiHowMany;
    uint32_t moveCount = (tail < aiHowMany) ? tail : aiHowMany;
    BSTArray_DestructItems_BSScript_Object(self, aiIndex, aiHowMany);
    base->MoveItems(*reinterpret_cast<void**>(raw), aiIndex, base->size - moveCount, moveCount, 0x8);
    base->size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BSScript_Object

// @f4 0x142ad29b0  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptBroadcastEventMgr {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BGSGameScriptBroadcastEventMgr;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptBroadcastEventMgr();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptBroadcastEventMgr()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSGameScriptBroadcastEventMgr, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptBroadcastEventMgr);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptBroadcastEventMgr

// @f4 0x142ad29e0  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptBroadcastEventMgr {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSGameScriptBroadcastEventMgr[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptBroadcastEventMgr();

void init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptBroadcastEventMgr()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSGameScriptBroadcastEventMgr, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptBroadcastEventMgr);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptBroadcastEventMgr

// @f4 0x142ad2a10  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptBroadcastEventMgr {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BGSGameScriptBroadcastEventMgr;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptBroadcastEventMgr();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSGameScriptBroadcastEventMgr()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSGameScriptBroadcastEventMgr, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptBroadcastEventMgr);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptBroadcastEventMgr

// @f4 0x142ad2a40  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptBroadcastEventMgr {
class BSFixedString;

extern BSFixedString sStateVarNameC_BGSGameScriptBroadcastEventMgr;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptBroadcastEventMgr();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSGameScriptBroadcastEventMgr()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSGameScriptBroadcastEventMgr, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptBroadcastEventMgr);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptBroadcastEventMgr

// @f4 0x142ad2a70  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptBroadcastEventMgr {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSGameScriptBroadcastEventMgr[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptBroadcastEventMgr();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptBroadcastEventMgr()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSGameScriptBroadcastEventMgr, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptBroadcastEventMgr);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptBroadcastEventMgr

// @f4 0x142bf70e0
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptBroadcastEventMgr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSGameScriptBroadcastEventMgr;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptBroadcastEventMgr() { BSFixedString_dtor(&sBaseObjectNameC_BGSGameScriptBroadcastEventMgr); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptBroadcastEventMgr

// @f4 0x142bf70f0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSGameScriptBroadcastEventMgr;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptBroadcastEventMgr() { BSFixedString_dtor(&sEmptyStateNameC_BGSGameScriptBroadcastEventMgr); }

// @f4 0x142bf7100
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptBroadcastEventMgr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSGameScriptBroadcastEventMgr;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptBroadcastEventMgr() { BSFixedString_dtor(&sSelfVarNameC_BGSGameScriptBroadcastEventMgr); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptBroadcastEventMgr

// @f4 0x142bf7110
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptBroadcastEventMgr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSGameScriptBroadcastEventMgr;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptBroadcastEventMgr() { BSFixedString_dtor(&sStateVarNameC_BGSGameScriptBroadcastEventMgr); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptBroadcastEventMgr

// @f4 0x142bf7120
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptBroadcastEventMgr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSGameScriptBroadcastEventMgr;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptBroadcastEventMgr() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSGameScriptBroadcastEventMgr); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptBroadcastEventMgr
