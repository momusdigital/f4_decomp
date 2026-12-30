// Functions of bsscript/BSScriptInternalVirtualMachine in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSIntrusiveRefCounted.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <cstdint>
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "Setting.h"
#include <stdint.h>
#include "BSTArray.h"
#include <type_traits>
#include <stdlib.h>
#include <emmintrin.h>
#include <memory>
#include <functional>
#include <new>
#include "MemoryManager.h"
#include <string.h>
#include <stddef.h>
#include "shared/AlwaysMatch.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BlockTree.h"
#include "shared/ChainNode.h"
#include "shared/ChainTable.h"
#include "shared/FixedString.h"
#include "shared/PointerEntry.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/RefObj.h"
#include "shared/SavedContext.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableEntry.h"
#include "shared/SearchValue.h"
#include "shared/TreeBlock.h"
#include "shared/StringHandle.h"
#include "shared/BSTArrayIterator.h"
#include "shared/FixedLengthMemoryManagementPol.h"
#include "shared/Interface.h"
#include "shared/StreamBuffer.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "BSTEventSource.h"
#include "shared/RefCountedObject.h"
#include "shared/LookupKey.h"
#include "shared/PointerList.h"
#include "shared/BSStorage.h"
#include "BSTArray_inst.h"
#include "shared/ManagedObject.h"
#include "shared/FixedStr.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/ScrapHeap.h"
#include "enums/BSContainer.h"

// @f4 0x142730650  bsscript/BSScriptInternalVirtualMachine.cpp:1416
namespace ns_BSScript_Internal_FunctionMessage_PreSave {
void BSScript_Internal_IFuncCallQuery_PreSave(void* apObject);

void BSScript_Internal_FunctionMessage_PreSave(char* apThis)
{
	void* pObject = *reinterpret_cast<void**>(apThis + 0x10);
	if (pObject)
		BSScript_Internal_IFuncCallQuery_PreSave(pObject);
}
}   // namespace ns_BSScript_Internal_FunctionMessage_PreSave

// @f4 0x142730670  bsscript/BSScriptInternalVirtualMachine.cpp:1426
namespace ns_BSScript_Internal_FunctionMessage_WriteMessage {

struct StreamBuffer
{
    uint8_t unk00[0x10];
    uint8_t* current;
};

struct BSStorage
{
    virtual void unk00();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual void Read();
    virtual uint32_t Write(size_t size, const void* data);

    uint64_t field08;
    StreamBuffer* upStreamBuffer;
    uint8_t UseStreamBuffer;
};

uint32_t BSStorage_PrepareStreamBuffer(BSStorage* storage, size_t size);

template <typename T>
static inline bool writeValue(BSStorage* storage, T value)
{
    if (storage->UseStreamBuffer != 0 && storage->upStreamBuffer != 0)
    {
        if (BSStorage_PrepareStreamBuffer(storage, sizeof(T)) != 0)
            return false;
        StreamBuffer* buf = storage->upStreamBuffer;
        *reinterpret_cast<T*>(buf->current) = value;
        buf->current += sizeof(T);
        return true;
    }
    if (storage->Write(sizeof(T), &value) != 0)
        return false;
    return true;
}

static inline bool writeValue(BSStorage* storage, bool value)
{
    uint8_t local = value != 0;
    if (storage->UseStreamBuffer != 0 && storage->upStreamBuffer != 0)
    {
        if (BSStorage_PrepareStreamBuffer(storage, 1) == 0)
        {
            StreamBuffer* buf = storage->upStreamBuffer;
            *buf->current = local;
            ++buf->current;
            return true;
        }
    }
    else
    {
        if (storage->Write(1, &local) == 0)
            return true;
    }
    return false;
}

struct QueryObject;

bool BSScript_Internal_IFuncCallQuery_WriteQuery(QueryObject* query, BSStorage& storage, const Interface& interface);

struct MemberObject
{
    uint8_t unk00[0x80];
    uint32_t value;
};

struct FunctionMessage
{
    uint8_t firstByte;
    uint8_t unk01[7];
    MemberObject* member;
    QueryObject* query;
    bool WriteMessage(BSStorage& storage, const Interface& interface) const;
};

bool FunctionMessage::WriteMessage(BSStorage& arkStorage, const Interface& interface) const
{
    bool ok = writeValue(&arkStorage, firstByte)
           && writeValue(&arkStorage, member->value);

    bool hasQuery = query != 0;
    bool result;
    if (ok)
        result = writeValue(&arkStorage, hasQuery);
    else
        result = false;
    if (hasQuery && result)
        result = BSScript_Internal_IFuncCallQuery_WriteQuery(query, arkStorage, interface);
    return result;
}
}   // namespace ns_BSScript_Internal_FunctionMessage_WriteMessage

// @f4 0x1427307e0  bsscript/BSScriptInternalVirtualMachine.cpp:1444
namespace ns_BSScript_Internal_FunctionMessage_ReadMessage {
// The save storage: slot 4 reads size bytes, returning 0 on success.
class BSStorage
{
public:
    virtual void Unk00(); virtual void GetSize(); virtual void GetPosition(); virtual void Seek();
    virtual int Read(uint32_t size, void* buffer);                     // 0x20
};

// Resolves saved ids (slot 18).
class IVMSaveLoadInterface
{
public:
    virtual void Unk00(); virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04();
    virtual void Unk05(); virtual void Unk06(); virtual void Unk07(); virtual void Unk08(); virtual void Unk09();
    virtual void Unk10(); virtual void Unk11(); virtual void Unk12(); virtual void Unk13(); virtual void Unk14();
    virtual void Unk15(); virtual void Unk16(); virtual void Unk17();
    virtual bool Resolve(uint32_t id, void* out);                     // 0x90
};

class IFuncCallQuery
{
public:
    virtual ~IFuncCallQuery();
    volatile long refCount;                                            // 0x08
};

struct Context;

bool BSScript_Internal_IFuncCallQuery_ReadQuery(BSStorage* storage, IVMSaveLoadInterface* resolver, Context* context, bool* ok, IFuncCallQuery** value);

struct FunctionMessage
{
    uint32_t kind;                     // 0x00
    char pad04[4];
    char target[8];                    // 0x08
    IFuncCallQuery* value;            // 0x10

    bool BSScript_Internal_FunctionMessage_ReadMessage(BSStorage* storage, IVMSaveLoadInterface* resolver, Context* context, bool* ok);
};

// Loads the entry: a kind byte (0-2), the target id, and an optional value.
bool FunctionMessage::BSScript_Internal_FunctionMessage_ReadMessage(BSStorage* storage, IVMSaveLoadInterface* akSaveLoadInterface, Context* arkVM, bool* ok)
{
    uint8_t kind = 0;
    bool valid;
    uint8_t rawKind;
    if (storage->Read(1, &rawKind) == 0 && (kind = rawKind) < 3)
        valid = true;
    else
        valid = false;
    this->kind = kind;

    uint32_t id = 0;
    bool success;
    if (valid)
    {
        uint32_t rawID;
        if (storage->Read(4, &rawID) == 0)
        {
            id = rawID;
            success = true;
        }
        else
            success = false;
    }
    else
        success = false;
    *ok = akSaveLoadInterface->Resolve(id, target) && *ok;

    if (success)
    {
        bool hasValue;
        if (storage->Read(1, &hasValue) == 0)
        {
            success = true;
            if (hasValue)
            {
                if (BSScript_Internal_IFuncCallQuery_ReadQuery(storage, akSaveLoadInterface, arkVM, ok, &value) && value)
                    return success;
                return false;
            }
        }
        else
            success = false;
    }
    else
        success = false;
    IFuncCallQuery* old = value;
    if (old)
    {
        value = 0;
        if (_InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return success;
}
}   // namespace ns_BSScript_Internal_FunctionMessage_ReadMessage

// @f4 0x142730940  bsscript/BSScriptInternalVirtualMachine.cpp:1476
namespace ns_BSScript_Internal_SuspendedStack_WriteStack {

// An output stream: writes go straight into its buffer when it has one, else through the stream's own routine.
// Results are error codes, 0 for success.
class BSStorage {
public:
    virtual void Unknown0();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual void Read();
    virtual int32_t WriteBytes(uint32_t size, const void* bytes);

    int32_t BSStorage_PrepareStreamBuffer(uint32_t size);

    // Writes one value.
    template <class Type>
    int32_t Write(Type value)
    {
        int32_t error;
        if (UseStreamBuffer && buffer) {
            error = BSStorage_PrepareStreamBuffer(sizeof(Type));
            if (error == 0) {
                StreamBuffer* target = buffer;
                *reinterpret_cast<Type*>(target->cursor) = value;
                target->cursor += sizeof(Type);
            }
        } else {
            error = WriteBytes(sizeof(Type), &value);
        }
        return error;
    }

    void* unk08;
    StreamBuffer* buffer;
    bool UseStreamBuffer;
};

struct Header {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint32_t id;
};

struct Child {
    bool BSScript_Internal_IFuncCallQuery_WriteQuery(BSStorage* stream, void* context);
};

struct Node {
    bool BSScript_Internal_SuspendedStack_WriteStack(BSStorage& stream, void* context);

    Header* header;
    Child* child;
};

// Saves the node: its header's id, a byte saying whether it has a child, and then the child itself. Returns false
// as soon as a write fails.
bool Node::BSScript_Internal_SuspendedStack_WriteStack(BSStorage& arkStorage, void* akSaveLoadInterface)
{
    int32_t error = arkStorage.Write<uint32_t>(header->id);
    uint8_t hasChild = child != 0;
    if (error == 0) {
        error = arkStorage.Write<bool>(hasChild != 0);
        if (error == 0) {
            if (hasChild) {
                return child->BSScript_Internal_IFuncCallQuery_WriteQuery(&arkStorage, akSaveLoadInterface);
            }
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_Internal_SuspendedStack_WriteStack

// @f4 0x142730a50  bsscript/BSScriptInternalVirtualMachine.cpp:1492
namespace ns_BSScript_Internal_SuspendedStack_ReadStack {
struct BSTSmartPointerIntrusiveRefCount;

// An intrusive smart pointer: the pointee keeps its count at +0x08 and deletes itself at zero.
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    void Reset()
    {
        T* pOld = pPtr;
        if (pOld)
        {
            pPtr = 0;
            if (!_InterlockedDecrement(&pOld->iRefCount))
                delete pOld;
        }
    }

    T* pPtr;
};

// A save-game stream.
class BSStorage
{
public:
    enum ErrorCode
    {
        kSuccess = 0
    };

    virtual ~BSStorage();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual ErrorCode Read(unsigned __int64 auiSize, void* apBuffer) const;  // slot 4
};

namespace BSScript
{
class Stack
{
public:
    virtual ~Stack();

    long iRefCount;  // 0x08
};

class IVirtualMachine;

// Resolves saved ids back to live objects while a save loads.
class IVMSaveLoadInterface
{
public:
    virtual ~IVMSaveLoadInterface();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void unk0B();
    virtual void unk0C();
    virtual void unk0D();
    virtual void unk0E();
    virtual void unk0F();
    virtual void unk10();
    virtual void unk11();
    virtual bool GetStackByID(unsigned int auiStackID, BSTSmartPointer<Stack>& arspStack) const;  // slot 18
};

namespace Internal
{
class IFuncCallQuery
{
public:
    virtual ~IFuncCallQuery();

    static bool ReadQuery(const BSStorage& akStorage, const IVMSaveLoadInterface& akSaveLoadInterface, IVirtualMachine& arkVM,
                          bool& arbDataValid, BSTSmartPointer<IFuncCallQuery>& arspQuery);

    long iRefCount;  // 0x08
};

// A stack waiting on a function call, with the query that will resume it.
class SuspendedStack
{
public:
    bool ReadStack(const BSStorage& akStorage, const IVMSaveLoadInterface& akSaveLoadInterface, IVirtualMachine& arkVM, bool& arbDataValid);

    BSTSmartPointer<Stack> pStack;                    // 0x00
    BSTSmartPointer<IFuncCallQuery> pFuncCallQuery;   // 0x08
};

// src: PC_PDB_2019 0x142730a50
bool SuspendedStack::ReadStack(const BSStorage& akStorage, const IVMSaveLoadInterface& akSaveLoadInterface, IVirtualMachine& arkVM, bool& arbDataValid)
{
    unsigned int uiStackID;
    const BSStorage::ErrorCode eError = akStorage.Read(sizeof(uiStackID), &uiStackID);
    const unsigned int uiID = eError == BSStorage::kSuccess ? uiStackID : 0;
    bool bResult = eError == BSStorage::kSuccess;
    arbDataValid = akSaveLoadInterface.GetStackByID(uiID, pStack) && pStack.pPtr && arbDataValid;
    if (bResult)
    {
        bool bHasQuery;
        if (akStorage.Read(sizeof(bHasQuery), &bHasQuery) == BSStorage::kSuccess)
        {
            bResult = true;
            if (bHasQuery)
                return IFuncCallQuery::ReadQuery(akStorage, akSaveLoadInterface, arkVM, arbDataValid, pFuncCallQuery);
        }
        else
        {
            bResult = false;
        }
    }
    else
    {
        bResult = false;
    }
    pFuncCallQuery.Reset();
    return bResult;
}
}
}
}   // namespace ns_BSScript_Internal_SuspendedStack_ReadStack

// @f4 0x142731670  bsscript/BSScriptInternalVirtualMachine.cpp:1573
namespace ns_BSScript_Internal_VirtualMachine_Initialize {
struct VirtualMachine {
    char pad00[0x82bd];
    bool dirty;  // 82BD
    bool Initialize();
};

// Sets the flag at +0x82bd and answers true.
bool VirtualMachine::Initialize()
{
    dirty = true;
    return true;
}
}   // namespace ns_BSScript_Internal_VirtualMachine_Initialize

// @f4 0x142731680  bsscript/BSScriptInternalVirtualMachine.cpp:1583
namespace ns_BSScript_Internal_VirtualMachine_Release {
extern "C" void BSScript_Internal_VirtualMachine_Release(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    if (p[0x82BD] != 0) {
        void** vtbl = *reinterpret_cast<void***>(p + 0x18);
        typedef void (*Fn)(void*);
        Fn fn = reinterpret_cast<Fn>(vtbl[7]);
        fn(p + 0x18);
        uint8_t* a = *reinterpret_cast<uint8_t**>(p + 0x98);
        *reinterpret_cast<uint64_t*>(a + 8) = 0;
        uint8_t* b = *reinterpret_cast<uint8_t**>(p + 0x98);
        *reinterpret_cast<uint64_t*>(b + 0x10) = 0;
        *reinterpret_cast<uint64_t*>(p + 0xD0) = 0;
        p[0x82BD] = 0;
    }
}
}   // namespace ns_BSScript_Internal_VirtualMachine_Release

// @f4 0x142731750  bsscript/BSScriptInternalVirtualMachine.cpp:1607
namespace ns_BSScript_Internal_VirtualMachine_SetLinkedCallback {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct VirtualMachine {
    uint8_t unk00[0xc0];
    BSSpinLock lock;
    uint8_t unkc8[0x20];
    void* ptr_e8;
};

void BSScript_Internal_VirtualMachine_SetLinkedCallback(VirtualMachine* self, void* apTypeLinkedCallback) {
    LockGuard guard(&self->lock);
    self->ptr_e8 = apTypeLinkedCallback;
}
}   // namespace ns_BSScript_Internal_VirtualMachine_SetLinkedCallback

// @f4 0x142732080  bsscript/BSScriptInternalVirtualMachine.cpp:1810
namespace ns_BSScript_Internal_VirtualMachine_SetOverstressed {
struct VirtualMachine {
    char m_pad_0x0[0x82bc];
    unsigned char m_value;
};

void BSScript_Internal_VirtualMachine_SetOverstressed(VirtualMachine* self, bool abOverstressed) { self->m_value = abOverstressed; }
}   // namespace ns_BSScript_Internal_VirtualMachine_SetOverstressed

// @f4 0x142732090  bsscript/BSScriptInternalVirtualMachine.cpp:1817
namespace ns_BSScript_Internal_VirtualMachine_IsCompletelyFrozen {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct VirtualMachine {
    uint8_t unk00[0xbdc4];
    BSSpinLock lock;
    uint8_t unk_bdcc[0x28];
    int32_t state;
};

bool BSScript_Internal_VirtualMachine_IsCompletelyFrozen(VirtualMachine* self) {
    LockGuard guard(&self->lock);
    return self->state == 2;
}
}   // namespace ns_BSScript_Internal_VirtualMachine_IsCompletelyFrozen

// @f4 0x1427323a0  bsscript/BSScriptInternalVirtualMachine.cpp:1855
namespace ns_BSScript_Internal_VirtualMachine_GetScriptObjectType_uint {
// src: PC_PDB_2019 0x1427323a0

struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct ObjectTypeInfo {
    virtual ~ObjectTypeInfo();
    uint32_t refCount;
};

struct ObjectTypePtr {
    ObjectTypeInfo* ptr;
    void Reset() {
        if (ptr) {
            ObjectTypeInfo* old = ptr;
            ptr = nullptr;
            if (_InterlockedExchangeAdd(reinterpret_cast<long*>(&old->refCount), -1) - 1 == 0) {
                typedef void (*DtorFn)(ObjectTypeInfo*, int);
                void** vtbl = *reinterpret_cast<void***>(old);
                reinterpret_cast<DtorFn>(vtbl[0])(old, 1);
            }
        }
    }
};

struct BSFixedString;

extern "C" {
    void BSFixedString_ctor(BSFixedString* a_str);
    void BSFixedString_operator_assign(BSFixedString* a_dst, const BSFixedString* a_src);
    void BSFixedString_dtor(BSFixedString* a_str);
    void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
    void BSScript_Internal_VirtualMachine_GetObjectTypeImpl(void* a_vm, BSFixedString* a_name, ObjectTypePtr* a_out);
}

struct BSFixedString {
    const char* data;
    BSFixedString() { BSFixedString_ctor(this); }
    ~BSFixedString() { BSFixedString_dtor(this); }
    BSFixedString& operator=(const BSFixedString& a_rhs) {
        BSFixedString_operator_assign(this, &a_rhs);
        return *this;
    }
};

struct TypeMapEntry {
    uint32_t key;
    uint32_t unk04;
    BSFixedString val;
    TypeMapEntry* next;
};

struct TypeMap {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TypeMapEntry* sentinel;
    uint64_t unk18;
    TypeMapEntry* entries;

    bool Find(uint32_t a_key, BSFixedString& a_out) const {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, a_key, 0);
        TypeMapEntry* entries = this->entries;
        TypeMapEntry* found = nullptr;
        if (entries) {
            TypeMapEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == a_key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool ok = (found != nullptr);
        if (ok) {
            a_out = found->val;
        }
        return ok;
    }
};

struct VirtualMachine {
    uint64_t unk00[0xC0 / 8];
    BSSpinLock m_lock;
    uint64_t unkC8[(0x1D0 - 0xC8) / 8];
    TypeMap typeMap;

    bool GetScriptObjectType(uint32_t a_id, ObjectTypePtr& a_out);
};

bool VirtualMachine::GetScriptObjectType(uint32_t auiTypeID, ObjectTypePtr& a_out) {
    a_out.Reset();
    LockGuard guard(&m_lock);
    BSFixedString name;
    if (typeMap.Find(auiTypeID, name)) {
        BSScript_Internal_VirtualMachine_GetObjectTypeImpl(this, &name, &a_out);
    }
    return a_out.ptr != nullptr;
}
}   // namespace ns_BSScript_Internal_VirtualMachine_GetScriptObjectType_uint

// @f4 0x1427328b0  bsscript/BSScriptInternalVirtualMachine.cpp:1909
namespace ns_BSScript_Internal_VirtualMachine_GetTypeIDForScriptObject {
extern "C" unsigned tls_index;                // _tls_index  // src: PDB 1.10.155
extern __declspec(thread) int etMemContextS;  // thread-local marker at .tls + 0x9c0

// BSSpinLock::Lock  // src: PDB 1.10.155
extern void BSSpinLock_Lock(BSSpinLock* apLock, const char* apId);

// BSTScatterTableBase::GetAtImpl  // src: reasoned
extern bool BSTScatterTableBase_GetAtImpl_BSFixedString_uint(void* apTable, void* apKey, unsigned int* outValue);

// src: PDB 1.10.155
struct VirtualMachine
{
    char pad0[0xc0];
    BSSpinLock kTypeInfoLock;         // 0xc0
    char padC8[0x138];
    void* kObjectTypeToTypeID;        // 0x200 (BSTDefaultScatterTable<BSFixedString,unsigned int>)
};

// Saves the thread-local marker on entry; the caller restores it when done.
struct GuardHolder
{
    int saved;
    GuardHolder() : saved(etMemContextS) { etMemContextS = 18; }
};

// Holds the type info spin lock.
struct LockHolder
{
    BSSpinLock* lock;
    LockHolder(VirtualMachine* apVM) : lock(&apVM->kTypeInfoLock) {}
};

// BSScript::Internal::VirtualMachine::GetTypeIDForScriptObject  // src: PDB 1.10.155
bool BSScript_Internal_VirtualMachine_GetTypeIDForScriptObject(
    VirtualMachine* apVM,
    void* asObjectTypeName,
    unsigned int& auiTypeID)
{
    GuardHolder guard;
    LockHolder holder(apVM);

    BSSpinLock_Lock(holder.lock, nullptr);

    bool result = BSTScatterTableBase_GetAtImpl_BSFixedString_uint(&apVM->kObjectTypeToTypeID, asObjectTypeName, &auiTypeID);

    if (holder.lock != nullptr)
    {
        holder.lock->Unlock();
    }

    etMemContextS = guard.saved;
    return result;
}
}   // namespace ns_BSScript_Internal_VirtualMachine_GetTypeIDForScriptObject

// @f4 0x142732970  bsscript/BSScriptInternalVirtualMachine.cpp:1918
namespace ns_BSScript_Internal_VirtualMachine_GetScriptObjectsWithATypeID {
// BSSpinLock::Lock  // src: PDB 1.10.155
extern void BSSpinLock_Lock(BSSpinLock* apLock, const char* apId);

// One slot of the type map: the object type's name, its id, and the chain pointer (null when the slot is empty).
struct TypeMapEntry
{
    BSFixedString key;        // 0x00
    uint32_t uiTypeID;        // 0x08
    uint32_t uiUnused;        // 0x0c
    TypeMapEntry* pNext;      // 0x10
};

// The id-to-name scatter table of the virtual machine.  src: PDB 1.10.155 (uiSize, uiFree, pTable)
struct TypeMap
{
    char pad00[0x0c];
    uint32_t uiSize;          // 0x0c
    uint32_t uiFree;          // 0x10
    char pad14[0x14];
    TypeMapEntry* pTable;     // 0x28
};

// The engine's scrap-heap array of interned strings.  src: PC_PDB_2019 (layout: the allocator, then the element count)
template <class T>
class BSScrapArray
{
public:
    BSScrapArrayAllocator kAllocator;   // 0x00 (heap, data, capacity)
    uint32_t uiSize;                    // 0x18
};

// BSTArray<BSFixedString,BSScrapArrayAllocator>::SetSize  // src: PDB 1.10.155
extern bool BSTArray_BSFixedString_BSScrapArrayAllocator_SetSize(BSScrapArray<BSFixedString>* apArray, uint32_t auiSize);

// BSFixedString::operator=  // src: PDB 1.10.155
extern void BSFixedString_operator_assign(BSFixedString* apDest, const BSFixedString* apSource);

// Holds the type-info lock across the enumeration.
struct TypeInfoAccess
{
    BSSpinLock* lock;

    void Enter(BSSpinLock& target)
    {
        lock = &target;
        BSSpinLock_Lock(lock, nullptr);
    }

    void Leave()
    {
        if (lock != nullptr)
            lock->Unlock();
    }
};

// A slot is empty while its chain pointer is null.
static inline bool IsEmpty(const TypeMapEntry* cur, const TypeMapEntry* end)
{
    return cur < end && cur->pNext == 0;
}

namespace BSScript
{
namespace Internal
{
class VirtualMachine
{
public:
    // src: PC_PDB_2019 0x142732970
    virtual void GetScriptObjectsWithATypeID(BSScrapArray<BSFixedString>& arkObjectTypeList) const;

private:
    char pad00[0xb8];
    mutable BSSpinLock kTypeInfoLock;   // 0x0c0
    char padC8[0x130];
    TypeMap kObjectTypeToTypeID;        // 0x1f8
};
}
}

void BSScript::Internal::VirtualMachine::GetScriptObjectsWithATypeID(BSScrapArray<BSFixedString>& arkObjectTypeList) const
{
    TypeInfoAccess access;
    access.Enter(kTypeInfoLock);

    const TypeMap& rkMap = kObjectTypeToTypeID;
    BSTArray_BSFixedString_BSScrapArrayAllocator_SetSize(&arkObjectTypeList, rkMap.uiSize - rkMap.uiFree);

    uint32_t uiIndex = 0;
    const TypeMapEntry* pEntry = 0;
    const TypeMapEntry* pEnd = 0;
    const TypeMapEntry* pStop;
    if (rkMap.pTable != 0)
    {
        pEntry = rkMap.pTable;
        pEnd = rkMap.pTable + rkMap.uiSize;
        while (IsEmpty(pEntry, pEnd))
            ++pEntry;
    }
    if (rkMap.pTable != 0)
        pStop = rkMap.pTable + rkMap.uiSize;
    else
        pStop = 0;

    while (pEntry != pStop)
    {
        BSFixedString_operator_assign(static_cast<BSFixedString*>(arkObjectTypeList.kAllocator.data) + uiIndex, &pEntry->key);
        ++uiIndex;
        do
        {
            ++pEntry;
        } while (pEntry < pEnd && !pEntry->pNext);
    }

    access.Leave();
}
}   // namespace ns_BSScript_Internal_VirtualMachine_GetScriptObjectsWithATypeID

// @f4 0x142732a90  bsscript/BSScriptInternalVirtualMachine.cpp:1932
namespace ns_BSScript_Internal_VirtualMachine_GetParentNativeType {
struct AllocationContextScope {
    int32_t previous;

    void Enter(int32_t value) {
        previous = etMemContextS;
        etMemContextS = value;
    }
    ~AllocationContextScope() { etMemContextS = previous; }
};

struct ObjectTypeInfo {
    virtual void Dispose(uint32_t flags) = 0;

    void AddRef() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    void ReleaseRef() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&refCount)) == 0)
            Dispose(1);
    }
    uint32_t DecRefValue() { return _InterlockedDecrement(reinterpret_cast<long*>(&refCount)); }

    uint32_t refCount;
};

struct TypeInfo : ObjectTypeInfo {
    uint64_t name;
    TypeInfo* parent;
};

template <class T>
struct SmartPtr {
    T* ptr;

    SmartPtr() : ptr(0) {}
    SmartPtr(T* value) : ptr(value) { if (ptr) ptr->AddRef(); }
    ~SmartPtr() {
        if (ptr && ptr->DecRefValue() == 0)
            ptr->Dispose(1);
    }
    void Reset() {
        T* old = ptr;
        if (old) {
            ptr = 0;
            old->ReleaseRef();
        }
    }
    const SmartPtr& operator=(T* apRhs) {
        if (apRhs != ptr) {
            T* pOldPtr = ptr;
            if (apRhs)
                apRhs->AddRef();
            ptr = apRhs;
            if (pOldPtr)
                pOldPtr->ReleaseRef();
        }
        return *this;
    }
};

struct HashNode {
    uint64_t key;
    uint64_t unk08;
    HashNode* next;
};

struct VirtualMachine {
    uint8_t unk00[0xc0];
    BSSpinLock lock;
    uint8_t unkc8[0x13c];
    uint32_t bucketCount;
    uint8_t unk208[8];
    HashNode* sentinel;
    uint8_t unk218[8];
    HashNode* table;
};

bool BSScript_Internal_VirtualMachine_GetObjectTypeImpl(VirtualMachine* machine, const BSFixedString& name,
                   SmartPtr<TypeInfo>& result);
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t& crc, uint64_t value, uint32_t initial);

bool BSScript_Internal_VirtualMachine_GetParentNativeType(VirtualMachine* machine, const BSFixedString& asChildTypeName,
                   SmartPtr<TypeInfo>& out)
{
    AllocationContextScope scope;
    scope.Enter(0x12);
    out = 0;

    SmartPtr<TypeInfo> foundType;
    bool found = false;
    BSAutoLock<BSSpinLock> guard(machine->lock);

    if (BSScript_Internal_VirtualMachine_GetObjectTypeImpl(machine, asChildTypeName, foundType))
    {
        SmartPtr<TypeInfo> parent(foundType.ptr->parent);
        if (parent.ptr)
        {
            while (parent.ptr)
            {
                if (found)
                    break;

                uint32_t crc;
                BSCRC32_GenerateCRC_uint64(crc, parent.ptr->name, 0);

                HashNode* node = 0;
                HashNode* table = machine->table;
                if (table)
                {
                    uint64_t index = (uint64_t)(machine->bucketCount - 1) & (uint64_t)crc;
                    HashNode* bucket = &table[index];
                    if (bucket && bucket->next)
                    {
                        uint64_t wanted = parent.ptr->name;
                        while (true)
                        {
                            if (bucket->key == wanted)
                            {
                                node = bucket;
                                break;
                            }
                            bucket = bucket->next;
                            if (!bucket)
                                break;
                            if (bucket != machine->sentinel)
                                continue;
                            break;
                        }
                    }
                }
                found = (node != 0);

                if (found)
                {
                    TypeInfo* oldResult = out.ptr;
                    if (parent.ptr != oldResult)
                    {
                        parent.ptr->AddRef();
                        out.ptr = parent.ptr;
                        if (oldResult)
                            oldResult->ReleaseRef();
                    }
                }
                else
                {
                    TypeInfo* next = parent.ptr->parent;
                    if (next != parent.ptr)
                    {
                        TypeInfo* old = parent.ptr;
                        parent.ptr = next;
                        if (next)
                            next->AddRef();
                        if (old)
                            old->ReleaseRef();
                    }
                }
            }
        }
    }
    return found;
}

}
}   // namespace ns_BSScript_Internal_VirtualMachine_GetParentNativeType

// @f4 0x142732c90  bsscript/BSScriptInternalVirtualMachine.cpp:1961
namespace ns_BSScript_Internal_VirtualMachine_TypeIsValid {
struct BSFixedString;

struct BSScriptObjectTypeInfo
{
    virtual ~BSScriptObjectTypeInfo();
    volatile long refCount;
    uint8_t pad0C[0x40 - 0x0C];
    uint32_t flags;
};

namespace BSScript
{
namespace Internal
{
class VirtualMachine
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual bool FindObjectType(BSFixedString const& name, BSScriptObjectTypeInfo** out);
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual bool TypeIsValid(BSFixedString const& asObjectTypeName);
};
}
}

// src: PC_PDB_2019 0x142732c90
bool BSScript::Internal::VirtualMachine::TypeIsValid(BSFixedString const& asObjectTypeName)
{
    BSScriptObjectTypeInfo* pobjType = nullptr;
    bool result;
    if (FindObjectType(asObjectTypeName, &pobjType) && pobjType != nullptr &&
        (pobjType->flags & 3u) == 3u) {
        result = true;
    } else {
        result = false;
    }
    BSScriptObjectTypeInfo* released = pobjType;
    if (released != nullptr && _InterlockedDecrement(&released->refCount) == 0) {
        void** vtable = *(void***)released;
        void (*destroy)(BSScriptObjectTypeInfo*, int) = (void (*)(BSScriptObjectTypeInfo*, int))vtable[0];
        destroy(released, 1);
    }
    return result;
}
}   // namespace ns_BSScript_Internal_VirtualMachine_TypeIsValid

// @f4 0x142733050  bsscript/BSScriptInternalVirtualMachine.cpp:2009
namespace ns_BSScript_Internal_VirtualMachine_GetScriptStructType {
extern __declspec(thread) uint32_t etMemContextS; // the calling thread's current memory context

// Switches the thread's memory context for the scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }

    uint32_t previous;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw(); // lock

// Holds a spin lock until the scope ends.
struct Locker
{
    Locker(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, NULL); }
    ~Locker()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

namespace BSScript
{
namespace Internal
{
// src: RTTI
class VirtualMachine
{
public:
    bool GetScriptStructType(void* a, void* b);
    bool GetStructTypeImpl(void* a, void* b) throw();

    uint8_t    unk00[0xC0];
    BSSpinLock lock; // 0xC0
};
}
}

// Virtual slot 19: runs the request in memory context 0x12 under the machine's lock.
bool BSScript::Internal::VirtualMachine::GetScriptStructType(void* asStructTypeName, void* arStructType)
{
    MemoryContextScope context(0x12);
    Locker locker(&lock);
    return GetStructTypeImpl(asStructTypeName, arStructType);
}
}   // namespace ns_BSScript_Internal_VirtualMachine_GetScriptStructType

// @f4 0x1427333b0  bsscript/BSScriptInternalVirtualMachine.cpp:2057
namespace ns_BSScript_Internal_VirtualMachine_CreateObject_BSScriptInternalVirtualMachine {
class Handler {
public:
    virtual void Unk00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Unk08();
    virtual bool Accept(void* item, void* reserved, void* value);  // slot 9
};
struct VirtualMachine {
    char pad00[0x10];
    Handler handler;  // 10
};
void BSScript_Internal_VirtualMachine_CallOnInit(VirtualMachine* object, void* value);

// Offers the item to the handler at +0x10 (slot 9); when accepted, records the value (BSScript_Internal_VirtualMachine_CallOnInit).
bool BSScript_Internal_VirtualMachine_CreateObject_BSScriptInternalVirtualMachine(VirtualMachine* object, void* asObjectTypeName, void* arNewObj)
{
    bool accepted = object->handler.Accept(asObjectTypeName, 0, arNewObj);
    if (accepted) {
        BSScript_Internal_VirtualMachine_CallOnInit(object, arNewObj);
    }
    return accepted;
}
}   // namespace ns_BSScript_Internal_VirtualMachine_CreateObject_BSScriptInternalVirtualMachine

// @f4 0x142733410  bsscript/BSScriptInternalVirtualMachine.cpp:2071
namespace ns_BSScript_Internal_VirtualMachine_CreateObject_BSTScrapHashMap {
struct Inner {
    virtual void v00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void v08();
    virtual bool Check(void* ctx, uint32_t n);
    virtual bool Run(void* a, void* b, int c, bool d);
};

struct Info {
    uint8_t pad0[0xc];
    uint32_t hi;
    uint32_t lo;
};

struct VirtualMachine {
    virtual void Destroy(int flag);
    uint32_t refCount;
    uint32_t padding;
    Inner inner;
};

bool BSScript_Internal_VirtualMachine_CreateObject_BSTScrapHashMap(VirtualMachine* obj, void* asObjectTypeName, Info* akProperties, void* arNewObj)
{
    if (obj) {
        _InterlockedIncrement((long*)&obj->refCount);
    }
    bool result;
    Inner* in = &obj->inner;
    if (in->Check(asObjectTypeName, akProperties->hi - akProperties->lo) && in->Run(arNewObj, akProperties, 0, true)) {
        result = true;
    } else {
        result = false;
    }
    if (_InterlockedDecrement((long*)&obj->refCount) == 0) {
        obj->Destroy(1);
    }
    return result;
}
}   // namespace ns_BSScript_Internal_VirtualMachine_CreateObject_BSTScrapHashMap

// @f4 0x1427337e0  bsscript/BSScriptInternalVirtualMachine.cpp:2184
namespace ns_BSScript_Internal_VirtualMachine_CreateArray_BSScriptInternalVirtualMachine {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

// Holds the spin lock for its scope.
struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct TypeInfo
{
    union
    {
        uint64_t uData;
        uint32_t type;
    };
};

namespace BSScript
{
namespace Internal
{

// src: RTTI (class name)
class VirtualMachine
{
public:
    bool CreateArrayImpl(TypeInfo* value, uint32_t arg, void* extra) throw();
    bool CreateArray(TypeInfo* value, uint32_t arg, void* extra);

    char pad00[0xbe80];
    BSSpinLock lock;            // 0xbe80
};

// Virtual slot 25: normalizes the variant's type tag under the lock, then forwards it.
bool VirtualMachine::CreateArray(TypeInfo* akType, uint32_t auiElementCount, void* arNewArray)
{
    BSAutoLock guard(&lock);
    TypeInfo local;
    local.uData = akType->uData;
    uint32_t type = local.type;
    if (type - 0xb <= 6 || (type >= 0x12 && (type & 1)))
    {
        if (type >= 0x12)
            local.uData &= ~1ULL;
        else
        {
            if (type - 0xb <= 6)
                type -= 10;
            local.type = type;
        }
    }
    return CreateArrayImpl(&local, auiElementCount, arNewArray);
}

}
}
}   // namespace ns_BSScript_Internal_VirtualMachine_CreateArray_BSScriptInternalVirtualMachine

// @f4 0x142733b00  bsscript/BSScriptInternalVirtualMachine.cpp:3249
namespace ns_BSScript_Internal_VirtualMachine_SetCallableFromTasklets_BSScriptInternalVirtualMachine {
class VirtualMachine {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void* Call(void* a, void* none, void* b, bool flag);  // slot 28
};

// Forwards to slot 28 with a null second argument.
void* BSScript_Internal_VirtualMachine_SetCallableFromTasklets(VirtualMachine* object, void* asObjectName, void* asFunctionName, bool abTaskletCallable)
{
    return object->Call(asObjectName, 0, asFunctionName, abTaskletCallable);
}
}   // namespace ns_BSScript_Internal_VirtualMachine_SetCallableFromTasklets_BSScriptInternalVirtualMachine

// @f4 0x142734060  bsscript/BSScriptInternalVirtualMachine.cpp:3335
namespace ns_BSScript_Internal_VirtualMachine_FindBoundObject {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct VirtualMachine {
    uint8_t unk00[0xbdf8];
    BSSpinLock lock;
};

extern "C" bool BSScript_Internal_VirtualMachine_FindBoundObjectImpl(VirtualMachine* self, void* a, void* b, uint8_t c, uint8_t e, void* d);

bool BSScript_Internal_VirtualMachine_FindBoundObject(VirtualMachine* self, void* auiCObjHandle, void* asObjectTypeName, bool abAllowConst, void* arAttachedObj, bool abExactMatch) {
    LockGuard guard(&self->lock);
    return BSScript_Internal_VirtualMachine_FindBoundObjectImpl(self, auiCObjHandle, asObjectTypeName, abAllowConst, abExactMatch, arAttachedObj);
}
}   // namespace ns_BSScript_Internal_VirtualMachine_FindBoundObject

// @f4 0x142734530  bsscript/BSScriptInternalVirtualMachine.cpp:3397
namespace ns_BSScript_Internal_VirtualMachine_ResetAllBoundObjects {
typedef unsigned __int64 u64;

extern void BSCRC32_GenerateCRC_uint64(unsigned &, u64, unsigned) throw();
namespace BSScript {
namespace Internal {
class VirtualMachine;
}
class ObjectTypeInfo {
public:
  virtual ~ObjectTypeInfo() throw();
  volatile long refCount;
  char typeData[0x34];
  unsigned eLinkedValid : 2;
  unsigned bConst : 1;
  void Release() throw() {
    if (!_InterlockedDecrement(&refCount))
      delete this;
  }
  bool IsConst() const { return bConst != 0; }
};
class Object {
public:
  void IncRef() throw();

private:
  unsigned header;
  ObjectTypeInfo *pType;
  void *sCurrentState;
  u64 pLockStructure;
  void LockForReset() throw();
  friend class Internal::VirtualMachine;
};
namespace Internal {
struct AttachedScript {
  u64 bits;
};
extern void *BSTSmartPointer_operator_assign_BGSGameScriptLOSEventHandler(void *, Object *) throw();
extern void *BSScript_Internal_AttachedScript_scalar_deleting_dtor(void *, unsigned) throw();
struct Scripts {
  unsigned count;
  u64 slot;
  AttachedScript *single() { return reinterpret_cast<AttachedScript *>(&slot); }
  AttachedScript *multiple() const {
    return reinterpret_cast<AttachedScript *>(slot);
  }
  Scripts() : count(0) {}
  ~Scripts() throw() {
    if (count == 1)
      BSScript_Internal_AttachedScript_scalar_deleting_dtor(&slot, 0);
  }
  AttachedScript &operator[](unsigned i) {
    return (count > 1 ? multiple() : single())[i];
  }
  __forceinline void AssignOut(const Scripts &o) throw() {
    if (o.count == 1) {
      if (count == 1) {
        u64 raw = o.slot;
        slot &= ~1ull;
        BSTSmartPointer_operator_assign_BGSGameScriptLOSEventHandler(&slot, reinterpret_cast<Object *>(raw & ~1ull));
        slot = raw;
        count = o.count;
        return;
      }
      Object *p = reinterpret_cast<Object *>(o.slot & ~1ull);
      slot = reinterpret_cast<u64>(p);
      if (p)
        p->IncRef();
    } else if (count == 1) {
      BSScript_Internal_AttachedScript_scalar_deleting_dtor(&slot, 0);
    }
    slot = o.slot;
    count = o.count;
  }
};
struct Entry {
  u64 key;
  Scripts value;
  Entry *next;
};
struct ScriptMap {

  unsigned tableFlags, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;

  __forceinline Entry *Find(u64 key) {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(hash, key, 0);
    Entry *match = 0;
    if (entries) {
      Entry *e = &entries[hash & (capacity - 1)];
      if (e && e->next) {
        do {
          if (e->key == key) {
            match = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return match;
  }
  __forceinline bool Get(u64 key, Scripts &out) throw() {
    Entry *e = Find(key);
    bool hit = e != 0;
    if (hit)
      out.AssignOut(e->value);
    return hit;
  }
};
extern void BSSpinLock_Lock(BSSpinLock *, const char *) throw();
template <class T> struct ScriptLockPolicy {
  static __forceinline void Lock(T &lock) throw() { BSSpinLock_Lock(&lock, 0); }
  static void Unlock(T &lock) throw() { lock.Unlock(); }
};
struct HandlePolicy {
  struct Methods {
    void *preceding[6];
    u64 (*EmptyHandle)(HandlePolicy *);
  } *methods;
};
struct ResetQueue {
  unsigned BSTArray_Add_BSScriptInternalVirtualMachine(Object *) throw();
};
class VirtualMachine {
public:
  char runtime[0x90 - sizeof(void *)];
  HandlePolicy &rkHandlePolicy;
  char stacks[0xbdf8 - 0x98];
  BSSpinLock kAttachedScriptsLock;
  void *mapPolicy;
  ScriptMap kAttachedScripts;
  char otherCollections[0xbea8 - 0xbe30];
  BSSpinLock kObjectResetLock;
  ResetQueue kObjectsAwaitingReset;
  virtual void ResetAllBoundObjects(u64 auiCObjHandle);
};
// src: PC_PDB_2019 0x142734530
void VirtualMachine::ResetAllBoundObjects(u64 auiCObjHandle) {
  if (auiCObjHandle == rkHandlePolicy.methods->EmptyHandle(&rkHandlePolicy))
    return;
  BSAutoLock<BSSpinLock, ScriptLockPolicy> resetLock(kObjectResetLock);
  BSAutoLock<BSSpinLock, ScriptLockPolicy> scriptsLock(kAttachedScriptsLock);
  Scripts kattached;
  if (kAttachedScripts.Get(auiCObjHandle, kattached)) {
    for (unsigned i = 0; i < kattached.count; ++i) {
      Object *object = reinterpret_cast<Object *>(kattached[i].bits & ~1ull);
      if (object && !(object->pLockStructure & 1)) {
        ObjectTypeInfo *type = object->pType;
        if (type) {
          _InterlockedIncrement(&type->refCount);
          if (!type->IsConst()) {
            object->LockForReset();
            kObjectsAwaitingReset.BSTArray_Add_BSScriptInternalVirtualMachine(object);
          }
          type->Release();
        }
      }
    }
  }
}
} // namespace Internal
} // namespace BSScript
}   // namespace ns_BSScript_Internal_VirtualMachine_ResetAllBoundObjects

// @f4 0x142735430  bsscript/BSScriptInternalVirtualMachine.cpp:3624
namespace ns_BSScript_Internal_VirtualMachine_GetVariableValue_uint64 {
extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t noneVar_uiValue;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern uint8_t atexit_BSScript_Variable_QNoneValue_noneVar;

union ZeroView {
    uint64_t all;
    uint32_t low;
};
extern ZeroView BSScript_Variable_QNoneValue_noneVar;

void atexit_atonexit(void*);
void BSScript_Variable_Assign(void*, void*);
void* BSFixedString_QString(void*);
int BSScript_Object_DecRef(void*);
void BSScript_Object_dtor(void*);
void MemoryManager_UpdateInitState(void*, int*);
void MemoryManager_Deallocate(uint64_t*, void*, int);

struct VirtualMachine {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unkA0() = 0;
    virtual void unkA8() = 0;
    virtual void unkB0() = 0;
    virtual void unkB8() = 0;
    virtual void unkC0() = 0;
    virtual void unkC8() = 0;
    virtual void unkD0() = 0;
    virtual void unkD8() = 0;
    virtual void unkE0() = 0;
    virtual void unkE8() = 0;
    virtual void unkF0() = 0;
    virtual bool findOrCreate(void*, void*, bool, void**, bool) = 0;
    virtual void unk100() = 0;
    virtual void unk108() = 0;
    virtual void unk110() = 0;
    virtual void unk118() = 0;
    virtual void unk120() = 0;
    virtual bool LocalRegister(void**, uint32_t, void*) = 0;
};

bool BSScript_Internal_VirtualMachine_GetVariableValue_uint64(VirtualMachine* self, void* ahCObjHandle, void* asScriptName, uint32_t auiVarIndex, void* arkVar)
{
    uint32_t flags = BSScript_Variable_QNoneValue_local_static_guard;
    if ((flags & 1) == 0) {
        flags |= 1;
        BSScript_Variable_QNoneValue_noneVar.all = 0;
        BSScript_Variable_QNoneValue_noneVar.low = 0;
        noneVar_uiValue = 0;
        BSScript_Variable_QNoneValue_local_static_guard = flags;
        atexit_atonexit(&atexit_BSScript_Variable_QNoneValue_noneVar);
    }

    BSScript_Variable_Assign(arkVar, &BSScript_Variable_QNoneValue_noneVar);

    void* slotRaw = 0;
    void* intermediate = BSFixedString_QString(asScriptName);

    bool found = self->findOrCreate(ahCObjHandle, intermediate, true, &slotRaw, false);
    void* slot = slotRaw;
    bool result = (found && slot != 0) ? self->LocalRegister(&slotRaw, auiVarIndex, arkVar) : false;
    slot = slotRaw;

    if (slot != 0 && BSScript_Object_DecRef(slot) == 0) {
        BSScript_Object_dtor(slot);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, slot, 0);
    }

    return result;
}
}   // namespace ns_BSScript_Internal_VirtualMachine_GetVariableValue_uint64

// @f4 0x142735570  bsscript/BSScriptInternalVirtualMachine.cpp:3640
namespace ns_BSScript_Internal_VirtualMachine_GetVariableValue_BSTSmartPointer {
// Interlocked reference counting, as used by the VM's objects.
extern "C" long _InterlockedIncrement(long volatile* value);
extern "C" long _InterlockedDecrement(long volatile* value);

// The C runtime's atexit; a one-time default value registers its destructor with it.
extern "C" int atexit_atonexit(void (__cdecl* function)(void));

// Data and the exit callback that belong to that shared default value.
extern "C" char atexit_BSScript_Variable_QNoneValue_noneVar;
extern "C" uint32_t BSScript_Variable_QNoneValue_local_static_guard;

// Number of value slots the object's script type declares.
extern "C" uint32_t BSScript_ObjectTypeInfo_GetVariableCount(void* object);

// A 16-byte script value: an 8-byte type tag and an 8-byte payload holding an
// object, an array, a number or a string.  src: reasoned name (BSScript value)
struct Variable {
    union {
        uint64_t typeAndFlags;   // +0x00  the whole tag, padding included
        struct {
            uint32_t type;   // +0x00  value type plus flag bits
            uint32_t pad;    // +0x04
        };
    };
    void* value;   // +0x08  the payload

    // An unset value.
    Variable() : typeAndFlags(0), value(0) { type = 0; }
};

// The process-wide empty value the VM hands out when a lookup fails.
extern "C" Variable BSScript_Variable_QNoneValue_noneVar;

// Copies one script value, with the reference counting its type needs.
extern "C" void BSScript_Variable_Assign(Variable* target, const Variable* source);

// Header of a reference-counted VM object.  src: reasoned name (BSScript object)
struct BSScriptObject {
    void (__cdecl** vtable)(BSScriptObject*, int);   // +0x00  first slot deletes the object
    long refCount;                                   // +0x08
};

namespace BSScript {
namespace Internal {

// The script VM.  src: RTTI (BSScript::Internal::VirtualMachine)
class VirtualMachine {
public:
    bool GetVariableValue(Variable** frame, uint32_t index, Variable* result);
};

// Virtual function slot 37.  Copies the frame slot at `index` into `result`,
// or leaves `result` holding the shared empty value when the frame has no such
// slot.  The first frame slot holds the object the function runs on.  src: RTTI
bool VirtualMachine::GetVariableValue(Variable** apObj, uint32_t auiVarIndex, Variable* arkVar)
{
    // The shared empty value has a destructor, so it is built and registered
    // with the exit handler the first time any frame lookup needs it.
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.typeAndFlags = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(reinterpret_cast<void (__cdecl*)(void)>(&atexit_BSScript_Variable_QNoneValue_noneVar));
    }

    BSScript_Variable_Assign(arkVar, &BSScript_Variable_QNoneValue_noneVar);

    bool found = false;
    Variable* self = *apObj;
    if (self != 0) {
        bool isObject = ((self->type >> 2) & 1) != 0;
        if (isObject) {
            BSScriptObject* object = static_cast<BSScriptObject*>(self->value);
            if (object != 0) {
                _InterlockedIncrement(&object->refCount);
                if (auiVarIndex < BSScript_ObjectTypeInfo_GetVariableCount(object)) {
                    // The first three frame slots are the frame's own bookkeeping.
                    uint64_t slot = static_cast<uint64_t>(auiVarIndex) + 3;
                    BSScript_Variable_Assign(arkVar, &(*apObj)[slot]);
                    found = true;
                }
                if (_InterlockedDecrement(&object->refCount) == 0)
                    object->vtable[0](object, 1);
            }
        }
    }
    return found;
}

}  // namespace Internal
}  // namespace BSScript
}   // namespace ns_BSScript_Internal_VirtualMachine_GetVariableValue_BSTSmartPointer

// @f4 0x1427369a0  bsscript/BSScriptInternalVirtualMachine.cpp:3891
namespace ns_BSScript_Internal_VirtualMachine_DispatchMethodCall_Object {
void* BSScript_Internal_VirtualMachine_DispatchMethodCallImpl(void* a, void* b, void* c, void* d, void* e, bool flag);

// Calls BSScript_Internal_VirtualMachine_DispatchMethodCallImpl with the flag clear.
void* BSScript_Internal_VirtualMachine_DispatchMethodCall(void* a, void* aspSelf, void* aFuncName, void* aArguments, void* aspCallback)
{
    return BSScript_Internal_VirtualMachine_DispatchMethodCallImpl(a, aspSelf, aFuncName, aArguments, aspCallback, false);
}
}   // namespace ns_BSScript_Internal_VirtualMachine_DispatchMethodCall_Object

// @f4 0x142736de0  bsscript/BSScriptInternalVirtualMachine.cpp:3962
namespace ns_BSScript_Internal_VirtualMachine_IsWaitingOnLatent {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct RefObj_2736de0 {
    uint32_t refCount;
};

struct HashEntry_2736de0 {
    uint32_t key;
    uint32_t unk04;
    RefObj_2736de0* val;
    HashEntry_2736de0* next;
};

struct Obj_2736de0 {
    uint8_t unk00[0xbd58];
    BSSpinLock lock;
    uint8_t unkBD60[0xbd9c - 0xbd60];
    uint32_t cap;
    uint8_t unkBDA0[0xbda8 - 0xbda0];
    HashEntry_2736de0* sentinel;
    uint8_t unkBDB0[0xbdb8 - 0xbdb0];
    HashEntry_2736de0* entries;
};

extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern "C" void __fastcall BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
extern "C" void __fastcall BSScript_Stack_dtor(RefObj_2736de0* ref);
extern "C" void __fastcall MemoryManager_UpdateInitState(void* mgr, uint32_t* pState);
extern "C" void __fastcall MemoryManager_Deallocate(void* mgr, RefObj_2736de0* ref, uint32_t a3);

uint8_t __fastcall LocalTarget(Obj_2736de0* self, uint32_t auiStackID) {
    LockGuard guard(&self->lock);
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, auiStackID, 0);
    HashEntry_2736de0* entries = self->entries;
    HashEntry_2736de0* match = 0;
    if (entries) {
        HashEntry_2736de0* e = &entries[hash & (self->cap - 1)];
        if (e && e->next) {
            do {
                if (e->key == auiStackID) {
                    match = e;
                    break;
                }
                e = e->next;
            } while (e && e != self->sentinel);
        }
    }
    bool found = (match != 0);
    if (found) {
        RefObj_2736de0* ref = match->val;
        if (ref) {
            _InterlockedIncrement(reinterpret_cast<long*>(&ref->refCount));
            if ((_InterlockedExchangeAdd(reinterpret_cast<long*>(&ref->refCount), -1) - 1) == 0) {
                BSScript_Stack_dtor(ref);
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ref, 0);
            }
        }
    }
    return found;
}
}   // namespace ns_BSScript_Internal_VirtualMachine_IsWaitingOnLatent

// @f4 0x142737530  bsscript/BSScriptInternalVirtualMachine.cpp:4044
namespace ns_BSScript_Internal_VirtualMachine_GetErrorLogger {
struct VirtualMachine {
    uint8_t pad0[0x80];
    void* field;
};

void* BSScript_Internal_VirtualMachine_GetErrorLogger(VirtualMachine* obj)
{
    return obj->field;
}
}   // namespace ns_BSScript_Internal_VirtualMachine_GetErrorLogger

// @f4 0x142737540  bsscript/BSScriptInternalVirtualMachine.cpp:4051
namespace ns_BSScript_Internal_VirtualMachine_GetObjectHandlePolicy_BSScriptInternalVirtualMachine {
struct VirtualMachine {
    char m_pad_0x0[0x90];
    void* m_value;
};

void* BSScript_Internal_VirtualMachine_GetObjectHandlePolicy_BSScriptInternalVirtualMachine(VirtualMachine* self) { return self->m_value; }
}   // namespace ns_BSScript_Internal_VirtualMachine_GetObjectHandlePolicy_BSScriptInternalVirtualMachine

// @f4 0x142737550  bsscript/BSScriptInternalVirtualMachine.cpp:4055
namespace ns_BSScript_Internal_VirtualMachine_GetObjectHandlePolicy_BSScriptInternalVirtualMachine_2 {
struct VirtualMachine {
    char m_pad_0x0[0x90];
    void* m_value;
};

void* BSScript_Internal_VirtualMachine_GetObjectHandlePolicy_BSScriptInternalVirtualMachine_2(VirtualMachine* self) { return self->m_value; }
}   // namespace ns_BSScript_Internal_VirtualMachine_GetObjectHandlePolicy_BSScriptInternalVirtualMachine_2

// @f4 0x142737560  bsscript/BSScriptInternalVirtualMachine.cpp:4062
namespace ns_BSScript_Internal_VirtualMachine_GetObjectBindPolicy_BSScriptInternalVirtualMachine {
struct VirtualMachine {
    uint8_t pad0[0x98];
    void* field;
};

void* BSScript_Internal_VirtualMachine_GetObjectBindPolicy_BSScriptInternalVirtualMachine(VirtualMachine* obj)
{
    return obj->field;
}
}   // namespace ns_BSScript_Internal_VirtualMachine_GetObjectBindPolicy_BSScriptInternalVirtualMachine

// @f4 0x142737570  bsscript/BSScriptInternalVirtualMachine.cpp:4066
namespace ns_BSScript_Internal_VirtualMachine_GetObjectBindPolicy_BSScriptInternalVirtualMachine_2 {
struct VirtualMachine {
    uint8_t pad0[0x98];
    void* field;
};

void* BSScript_Internal_VirtualMachine_GetObjectBindPolicy_BSScriptInternalVirtualMachine_2(VirtualMachine* obj)
{
    return obj->field;
}
}   // namespace ns_BSScript_Internal_VirtualMachine_GetObjectBindPolicy_BSScriptInternalVirtualMachine_2

// @f4 0x142737580  bsscript/BSScriptInternalVirtualMachine.cpp:4073
namespace ns_BSScript_Internal_VirtualMachine_GetSavePatcherInterface {
struct VirtualMachine {
    uint8_t pad0[0xb8];
    void* field;
};

void* BSScript_Internal_VirtualMachine_GetSavePatcherInterface(VirtualMachine* obj)
{
    return obj->field;
}
}   // namespace ns_BSScript_Internal_VirtualMachine_GetSavePatcherInterface

// @f4 0x142737590  bsscript/BSScriptInternalVirtualMachine.cpp:4080
namespace ns_BSScript_Internal_VirtualMachine_RegisterForLogEvent {
extern __declspec(thread) uint32_t etMemContextS;
struct Inner {
    char pad00[8];
    char member[8];  // 08
};
struct VirtualMachine {
    char pad00[0x80];
    Inner* inner;  // 80
};
void BSTEventSource_BSScript_LogEvent_RegisterSink(void* member, void* argument);

// Runs BSTEventSource_BSScript_LogEvent_RegisterSink on the inner object's member at +8 in allocation context 0x12.
void BSScript_Internal_VirtualMachine_RegisterForLogEvent(VirtualMachine* object, void* apSink)
{
    const uint32_t savedContext = etMemContextS;
    etMemContextS = 0x12;
    BSTEventSource_BSScript_LogEvent_RegisterSink(object->inner->member, apSink);
    etMemContextS = savedContext;
}
}   // namespace ns_BSScript_Internal_VirtualMachine_RegisterForLogEvent

// @f4 0x1427375f0  bsscript/BSScriptInternalVirtualMachine.cpp:4088
namespace ns_BSScript_Internal_VirtualMachine_UnregisterForLogEvent {
extern __declspec(thread) uint32_t etMemContextS;
struct Inner {
    char pad00[8];
    char member[8];  // 08
};
struct VirtualMachine {
    char pad00[0x80];
    Inner* inner;  // 80
};
void BSTEventSource_BSScript_LogEvent_UnregisterSink(void* member, void* argument);

// Runs BSTEventSource_BSScript_LogEvent_UnregisterSink on the inner object's member at +8 in allocation context 0x12.
void BSScript_Internal_VirtualMachine_UnregisterForLogEvent(VirtualMachine* object, void* apSink)
{
    const uint32_t savedContext = etMemContextS;
    etMemContextS = 0x12;
    BSTEventSource_BSScript_LogEvent_UnregisterSink(object->inner->member, apSink);
    etMemContextS = savedContext;
}
}   // namespace ns_BSScript_Internal_VirtualMachine_UnregisterForLogEvent

// @f4 0x142737650  bsscript/BSScriptInternalVirtualMachine.cpp:4096
namespace ns_BSScript_Internal_VirtualMachine_RegisterForStatsEvent {
extern __declspec(thread) uint32_t etMemContextS;
struct VirtualMachine {
    char pad00[0x28];
    char member[8];  // 28
};
void BSTEventSource_BSScript_StatsEvent_RegisterSink(void* member, void* argument);

// Runs BSTEventSource_BSScript_StatsEvent_RegisterSink on the member at +0x28 in allocation context 0x12.
void BSScript_Internal_VirtualMachine_RegisterForStatsEvent(VirtualMachine* object, void* apSink)
{
    const uint32_t savedContext = etMemContextS;
    etMemContextS = 0x12;
    BSTEventSource_BSScript_StatsEvent_RegisterSink(object->member, apSink);
    etMemContextS = savedContext;
}
}   // namespace ns_BSScript_Internal_VirtualMachine_RegisterForStatsEvent

// @f4 0x1427376a0  bsscript/BSScriptInternalVirtualMachine.cpp:4104
namespace ns_BSScript_Internal_VirtualMachine_UnregisterForStatsEvent {
struct ScriptTaskQueue;
struct ScriptTask;

extern __declspec(thread) int32_t etMemContextS;
void BSTEventSource_BSScript_StatsEvent_UnregisterSink(ScriptTaskQueue* queue, ScriptTask* task);

struct VirtualMachine
{
    ScriptTaskQueue* GetTaskQueue()
    {
        return reinterpret_cast<ScriptTaskQueue*>(reinterpret_cast<uint8_t*>(this) + 0x28);
    }
};

void BSScript_Internal_VirtualMachine_UnregisterForStatsEvent(VirtualMachine* machine, ScriptTask* apSink)
{
    const int32_t previousContext = etMemContextS;
    etMemContextS = 0x12;
    BSTEventSource_BSScript_StatsEvent_UnregisterSink(machine->GetTaskQueue(), apSink);
    etMemContextS = previousContext;
}
}   // namespace ns_BSScript_Internal_VirtualMachine_UnregisterForStatsEvent

// @f4 0x1427376f0  bsscript/BSScriptInternalVirtualMachine.cpp:4113
namespace ns_BSScript_Internal_VirtualMachine_GetBoundHandle {
// Object::GetHandle returns the bound handle for a script object. // src: PDB 1.10.155
extern "C" unsigned __int64 BSScript_Object_GetHandle(void* apObject);

// Smart pointer to a script object; pPtr is the owned object. // src: PDB 1.10.155
struct ObjectSmartPointer {
    void* pPtr;
};

// Error logger. The handle-lookup failure is the virtual at vtable slot 6.
struct IObjectHandlePolicy {
    virtual unsigned __int64 unused0() { return 0; }
    virtual unsigned __int64 unused1() { return 0; }
    virtual unsigned __int64 unused2() { return 0; }
    virtual unsigned __int64 unused3() { return 0; }
    virtual unsigned __int64 unused4() { return 0; }
    virtual unsigned __int64 unused5() { return 0; }
    virtual unsigned __int64 getErrorHandle() { return 0; }
};

// Virtual machine. rkErrorLogger is the error handler at offset 0x80. // src: PDB 1.10.155
struct VirtualMachine {
    char pad[0x80];
    IObjectHandlePolicy* rkErrorLogger;
};

unsigned __int64 BSScript_Internal_VirtualMachine_GetBoundHandle(VirtualMachine* self, const ObjectSmartPointer* apObj)
{
    void* object = apObj->pPtr;
    if (object != nullptr)
        return BSScript_Object_GetHandle(object);
    return self->rkErrorLogger->getErrorHandle();
}
}   // namespace ns_BSScript_Internal_VirtualMachine_GetBoundHandle

// @f4 0x142739d70  bsscript/BSScriptInternalVirtualMachine.cpp:2333
namespace ns_BSScript_Internal_VirtualMachine_SaveGame {
// Papyrus virtual machine save: writes the save version, refreshes the object
// tables when needed, then saves each part of the machine state under its own
// spin lock. Returns false as soon as one part fails.

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

extern "C" const char str_Failed_to_write_string_table_for_interna[];
extern "C" const char str_Failed_to_write_type_table_for_internal[];

class BSFixedString {
public:
    ~BSFixedString() throw();
    void* data;
};

struct CachedString_BSFixedString_ctor {
    CachedString_BSFixedString_ctor() throw();
    BSFixedString str;
};

class ErrorMessageCore_BSScript_ICachedErrorMessage_ctor {
public:
    ErrorMessageCore_BSScript_ICachedErrorMessage_ctor() throw();
    virtual void Unk00();
};

class ErrorMessage_BSScript_ICachedErrorMessage_dtor : public ErrorMessageCore_BSScript_ICachedErrorMessage_ctor {
public:
    ~ErrorMessage_BSScript_ICachedErrorMessage_dtor() throw();
};

namespace BSScript {
namespace Internal {
template <class T>
class CachedErrorMessageImpl : public ErrorMessage_BSScript_ICachedErrorMessage_dtor {
public:
    CachedErrorMessageImpl(T m) : message(m) {}
    virtual void Unk00();
    T message;                              // +0x08
    CachedString_BSFixedString_ctor cached;      // +0x10
};
}
}

struct StreamBuffer {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* pHead;                           // +0x10
};

class BSStorage;
int BSStorage_PrepareStreamBuffer(BSStorage* stream, uint32_t size) throw();
int BSStorage_Write_unsigned_int(BSStorage* stream, uint32_t value) throw();

class BSStorage {
public:
    virtual void V00();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual void Read();
    virtual int WriteBytes(uint32_t size, const void* data) throw();

    template <class T>
    int Write(const T* value)
    {
        int result;
        if (UseStreamBuffer && buffer) {
            result = BSStorage_PrepareStreamBuffer(this, sizeof(T));
            if (result == 0) {
                StreamBuffer* out = buffer;
                *(T*)out->pHead = *value;
                out->pHead += sizeof(T);
            }
        } else {
            result = WriteBytes(sizeof(T), value);
        }
        return result;
    }

    uint64_t unk08;
    StreamBuffer* buffer;                     // +0x10
    bool UseStreamBuffer;                          // +0x18
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();

static inline void UnlockSpin(BSSpinLock& lock)
{
    lock.Unlock();
}

static inline void LockSpin(BSSpinLock& lock)
{
    uint32_t thread = GetCurrentThreadId();
    if (lock.owningThread == thread) {
        _InterlockedIncrement((long*)&lock.lockCount);
    } else {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange((long*)&lock.lockCount, 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        lock.owningThread = thread;
        _mm_mfence();
    }
}

struct SpinLockGuard {
    SpinLockGuard(BSSpinLock* a_lock) : lock(a_lock) { BSSpinLock_Lock(lock, 0); }
    ~SpinLockGuard()
    {
        if (lock)
            UnlockSpin(*lock);
    }
    BSSpinLock* lock;
};

struct SpinLockHolder {
    SpinLockHolder(BSSpinLock* a_lock) : lock(a_lock) { BSSpinLock_Lock(lock, 0); }
    void Release()
    {
        if (lock)
            UnlockSpin(*lock);
    }
    BSSpinLock* lock;
};

class ErrorLogger {
public:
    void PostCachedError(const ErrorMessage_BSScript_ICachedErrorMessage_dtor& error, int severity) throw();
    void PostError(const char* error, int severity) throw();
};

struct ObjectTableData {
    uint64_t unk00[7];
    uint32_t count;                         // +0x38
};

class IVMSaveLoadInterface;

struct ObjectTable {
    bool BSScript_Internal_WritableStringTable_Write(BSStorage* stream) throw();
    ObjectTableData* data;
};

struct TypeReloader {
    bool BSScript_Internal_WritableTypeTable_QEmpty() throw();
    bool BSScript_Internal_WritableTypeTable_Write(BSStorage* stream, IVMSaveLoadInterface* saver) throw();
    uint64_t unk00;
};

struct SavedFrame {
    uint64_t unk00[16];
    uint32_t id;                            // +0x80
};

class VMBase {
public:
    virtual void V00();
    uint64_t unk08;
    uint64_t unk10;
};

class IVMSaveLoadInterface {
public:
    virtual void V00();
    virtual bool SaveGame(BSStorage& stream, void* context, bool force);
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual uint64_t GetHandle(void* object) throw();
};

class VirtualMachine : public VMBase, public IVMSaveLoadInterface {
public:
    bool SaveGame(BSStorage& stream, void* context, bool force);

    void PreSave() throw();
    bool SaveObjectTable(BSStorage* stream, void* context) throw();
    bool SaveStructTable(BSStorage* stream) throw();
    bool SaveArrayTable(BSStorage* stream) throw();
    bool SaveStackTable(BSStorage* stream) throw();
    bool SaveObjects(BSStorage* stream) throw();
    bool SaveStructs(BSStorage* stream) throw();
    bool SaveArrays(BSStorage* stream) throw();
    bool SaveStacks(BSStorage* stream) throw();
    bool SaveFuncMsgQueue(BSStorage* stream) throw();
    bool SaveSuspendQueues(BSStorage* stream) throw();
    bool SavePendingLatentReturns(BSStorage* stream) throw();
    bool SaveQueuedUnbindArray(BSStorage* stream) throw();
    bool SaveEventRelays(BSStorage* stream, void* context) throw();

    uint64_t unk020[12];
    ErrorLogger* logger;                    // +0x80
    uint64_t unk088[55];
    BSSpinLock lock240;                     // +0x240
    uint64_t unk248[5981];
    BSSpinLock lockBD30;                    // +0xbd30
    uint64_t unkBD38[4];
    BSSpinLock lockBD58;                    // +0xbd58
    uint32_t unkBD60[25];
    BSSpinLock lockBDC4;                    // +0xbdc4
    uint32_t unkBDCC[7];
    SavedFrame* frame;                      // +0xbde8
    uint32_t frameCount;                    // +0xbdf0
    uint32_t unkBDF4;
    BSSpinLock lockBDF8;                    // +0xbdf8
    uint64_t unkBE00[11];
    BSSpinLock lockBE58;                    // +0xbe58
    uint64_t unkBE60[4];
    BSSpinLock lockBE80;                    // +0xbe80
    uint64_t unkBE88[4];
    BSSpinLock lockBEA8;                    // +0xbea8
    void** handles;                         // +0xbeb0
    uint64_t handleCapacity;                // +0xbeb8
    uint32_t handleCount;                   // +0xbec0
    uint32_t unkBEC4;
    uint64_t unkBEC8[25];
    BSSpinLock lockBF90;                    // +0xbf90
    uint64_t unkBF98[3];
    BSSpinLock lockBFB0;                    // +0xbfb0
    uint32_t unkBFB8[13];
    uint32_t unkBFEC;                       // +0xbfec
    uint32_t unkBFF0;                       // +0xbff0
    uint32_t unkBFF4;                       // +0xbff4
    ObjectTable objects;                    // +0xbff8
    uint64_t unkC000[5];
    TypeReloader reloader;                  // +0xc028
};

bool VirtualMachine::SaveGame(BSStorage& stream, void* akHandleReaderWriter, bool abCalculatingSize)
{
    uint16_t version = 3;
    bool ok = stream.Write(&version) == 0;
    if (ok) {
    if (abCalculatingSize || !unkBFEC || !unkBFF0 || !unkBFF4 || !objects.data || !objects.data->count || reloader.BSScript_Internal_WritableTypeTable_QEmpty())
        PreSave();

    ok = objects.BSScript_Internal_WritableStringTable_Write(&stream);
    if (!ok) {
        ErrorLogger* log = logger;
        log->PostCachedError(BSScript::Internal::CachedErrorMessageImpl<const char*>(str_Failed_to_write_string_table_for_interna), 2);
    } else if (!reloader.BSScript_Internal_WritableTypeTable_Write(&stream, this)) {
        ok = false;
        logger->PostError(str_Failed_to_write_type_table_for_internal, 2);
    }

    {
        SpinLockGuard a(&lockBDF8);
        SpinLockGuard b(&lockBD58);
        SpinLockGuard c(&lockBE80);
        SpinLockGuard d(&lockBE58);
        ok = ok && SaveObjectTable(&stream, akHandleReaderWriter) && SaveStructTable(&stream) && SaveArrayTable(&stream)
            && SaveStackTable(&stream) && SaveObjects(&stream) && SaveStructs(&stream)
            && SaveArrays(&stream) && SaveStacks(&stream);
    }
    {
        SpinLockGuard a(&lock240);
        ok = ok && SaveFuncMsgQueue(&stream);
    }
    {
        SpinLockGuard a(&lockBD30);
        ok = ok && SaveSuspendQueues(&stream);
    }
    {
        SpinLockGuard a(&lockBDC4);
        ok = ok && BSStorage_Write_unsigned_int(&stream, frameCount) == 0
            && (frameCount <= 0 || BSStorage_Write_unsigned_int(&stream, frame->id) == 0)
            && SavePendingLatentReturns(&stream);
    }
    {
        uint32_t i;
        SpinLockHolder a(&lockBEA8);
        ok = ok && BSStorage_Write_unsigned_int(&stream, handleCount) == 0;
        for (i = 0; i < handleCount && ok; ++i) {
            void* object = handles[i];
            uint64_t handle = GetHandle(object);
            ok = ok && stream.Write(&handle) == 0;
        }
        a.Release();
    }

    LockSpin(lockBF90);
    ok = ok && SaveQueuedUnbindArray(&stream);
    UnlockSpin(lockBF90);

    LockSpin(lockBFB0);
    ok = ok && SaveEventRelays(&stream, akHandleReaderWriter);
    UnlockSpin(lockBFB0);
    }
    return ok;
}
}   // namespace ns_BSScript_Internal_VirtualMachine_SaveGame

// @f4 0x14273b1d0  bsscript/BSScriptInternalVirtualMachine.cpp:2625
namespace ns_BSScript_Internal_VirtualMachine_MarkSaveInvalid {
class BSStorage {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Write(uint32_t, uint64_t) = 0;
};
uint64_t BSStorage_PrepareStreamBuffer(uint64_t, uint32_t);

void BSScript_Internal_VirtualMachine_MarkSaveInvalid(uint64_t self, uint64_t arBuffer)
{
    uint16_t outputValue1;
    const uint8_t value61 = *reinterpret_cast<const uint8_t*>(arBuffer + 0x18);
    outputValue1 = static_cast<uint16_t>(0xffff);
    if ((value61 == 0) || ((*reinterpret_cast<const uint64_t*>(arBuffer + 0x10)) == 0)) {
        const uint64_t value761 = *reinterpret_cast<const uint64_t*>(arBuffer);
        reinterpret_cast<BSStorage*>(arBuffer)->Write(2, reinterpret_cast<uintptr_t>(&outputValue1));
    } else {
        const uint64_t callResult401 = BSStorage_PrepareStreamBuffer(arBuffer, 2);
        if (!(static_cast<uint32_t>(callResult401) != 0)) {
            const uint64_t value491 = *reinterpret_cast<const uint64_t*>(arBuffer + 0x10);
            const uint16_t value531 = outputValue1;
            const uint64_t value581 = *reinterpret_cast<const uint64_t*>(value491 + 0x10);
            *reinterpret_cast<uint16_t*>(value581) = static_cast<uint16_t>(static_cast<uint32_t>(value531));
            *reinterpret_cast<uint64_t*>(value491 + 0x10) = (*reinterpret_cast<const uint64_t*>(value491 + 0x10) + 2);
        }
    }
}
}   // namespace ns_BSScript_Internal_VirtualMachine_MarkSaveInvalid

// @f4 0x14273b240  bsscript/BSScriptInternalVirtualMachine.cpp:2632
namespace ns_BSScript_Internal_VirtualMachine_GetSaveGameVersion {
uint32_t BSScript_Internal_VirtualMachine_GetSaveGameVersion(const void* self)
{
    return *reinterpret_cast<const uint16_t*>(static_cast<const unsigned char*>(self) + 0xbfd0);
}
}   // namespace ns_BSScript_Internal_VirtualMachine_GetSaveGameVersion

// @f4 0x14273b250  bsscript/BSScriptInternalVirtualMachine.cpp:2638
namespace ns_BSScript_Internal_VirtualMachine_CleanupSave {
// src: PC_PDB_2019 0x14273b250 BSScript::Internal::VirtualMachine::CleanupSave

// The allocation context of the current thread.  src: reasoned
extern __declspec(thread) int32_t etMemContextS;
struct MemoryContextScope {  // src: reasoned
    MemoryContextScope(int32_t context) : saved(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = saved; }
    int32_t saved;
};

namespace BSScript {
namespace Internal {
class WritableStringTable { public: void Clear(); char pad[0x30]; };
class WritableTypeTable { public: void Clear(); };
class VirtualMachine {
public:
    virtual void CleanupSave();
    char pad[0xbfd4 - 8];
    unsigned int uiSaveObjectCount;   // 0xbfd4
    unsigned int uiSaveStructCount;   // 0xbfd8
    unsigned int uiSaveArrayCount;    // 0xbfdc
    WritableStringTable kWritableStringTable;  // 0xbfe0
    WritableTypeTable kWritableTypeTable;      // 0xc010
};

void VirtualMachine::CleanupSave()
{
    MemoryContextScope scope(0x12);
    uiSaveStructCount = 0;
    uiSaveArrayCount = 0;
    uiSaveObjectCount = 0;
    kWritableStringTable.Clear();
    kWritableTypeTable.Clear();
    scope.Restore();
}
}
}
}   // namespace ns_BSScript_Internal_VirtualMachine_CleanupSave

// @f4 0x14273c390  bsscript/BSScriptInternalVirtualMachine.cpp:2818
namespace ns_BSScript_Internal_VirtualMachine_GetSaveHandleForObject {
void* BSScript_Internal_VirtualMachine_GetSaveHandleForObject(void* object, void* apObj)
{
    return apObj;
}
}   // namespace ns_BSScript_Internal_VirtualMachine_GetSaveHandleForObject

// @f4 0x14273c3a0  bsscript/BSScriptInternalVirtualMachine.cpp:2835
namespace ns_BSScript_Internal_VirtualMachine_SetSaveHandleForObject {
// Does nothing (an empty override or callback).
void BSScript_Internal_VirtualMachine_SetSaveHandleForObject()
{
}
}   // namespace ns_BSScript_Internal_VirtualMachine_SetSaveHandleForObject

// @f4 0x14273c720  bsscript/BSScriptInternalVirtualMachine.cpp:2912
namespace ns_BSScript_Internal_VirtualMachine_GetSaveHandleForStruct {
struct Item;

Item* BSScript_Internal_VirtualMachine_GetSaveHandleForStruct(const void* owner, Item* apStruct)
{
    return apStruct;
}
}   // namespace ns_BSScript_Internal_VirtualMachine_GetSaveHandleForStruct

// @f4 0x14273c730  bsscript/BSScriptInternalVirtualMachine.cpp:2929
namespace ns_BSScript_Internal_VirtualMachine_SetSaveHandleForStruct {
// Does nothing (an empty override or callback).
void BSScript_Internal_VirtualMachine_SetSaveHandleForStruct()
{
}
}   // namespace ns_BSScript_Internal_VirtualMachine_SetSaveHandleForStruct

// @f4 0x14273c810  bsscript/BSScriptInternalVirtualMachine.cpp:2954
namespace ns_BSScript_Internal_VirtualMachine_GetSaveHandleForArray {
struct Item;

Item* BSScript_Internal_VirtualMachine_GetSaveHandleForArray(const void* owner, Item* apArray)
{
    return apArray;
}
}   // namespace ns_BSScript_Internal_VirtualMachine_GetSaveHandleForArray

// @f4 0x14273c820  bsscript/BSScriptInternalVirtualMachine.cpp:2971
namespace ns_BSScript_Internal_VirtualMachine_SetSaveHandleForArray {
// Does nothing (an empty override or callback).
void BSScript_Internal_VirtualMachine_SetSaveHandleForArray()
{
}
}   // namespace ns_BSScript_Internal_VirtualMachine_SetSaveHandleForArray

// @f4 0x14273cab0  bsscript/BSScriptInternalVirtualMachine.cpp:3008
namespace ns_BSScript_Internal_VirtualMachine_GetWritableStringTable_BSScriptInternalVirtualMachine {
struct VirtualMachine { char m_pad[1]; };
VirtualMachine* BSScript_Internal_VirtualMachine_GetWritableStringTable_BSScriptInternalVirtualMachine(VirtualMachine* self) { return (VirtualMachine*)(self + 0xbfe0); }
}   // namespace ns_BSScript_Internal_VirtualMachine_GetWritableStringTable_BSScriptInternalVirtualMachine

// @f4 0x14273cac0  bsscript/BSScriptInternalVirtualMachine.cpp:3015
// src: reasoned â€” getter returning the address of the sub-object at offset 0xbfe0
// (the script virtual machine's writable string table; see resolved/0x1425d8d40.cpp
// for the lambda that populates it from BSPlatform).
// shortcut: the owner's layout is not in include/, so the member is reached by byte
// offset; replace with a named field when the class lands.
void* BSScript_Internal_VirtualMachine_GetWritableStringTable_BSScriptInternalVirtualMachine_2(void* self)
{
    return (char*)self + 0xbfe0;
}

// @f4 0x14273cad0  bsscript/BSScriptInternalVirtualMachine.cpp:3022
namespace ns_BSScript_Internal_VirtualMachine_GetReadableStringTable {
struct VirtualMachine { char m_pad[1]; };
VirtualMachine* BSScript_Internal_VirtualMachine_GetReadableStringTable(VirtualMachine* self) { return (VirtualMachine*)(self + 0xbff8); }
}   // namespace ns_BSScript_Internal_VirtualMachine_GetReadableStringTable

// @f4 0x14273cae0  bsscript/BSScriptInternalVirtualMachine.cpp:3029
namespace ns_BSScript_Internal_VirtualMachine_GetWritableTypeTable_BSScriptInternalVirtualMachine {
struct VirtualMachine { char m_pad[1]; };
VirtualMachine* BSScript_Internal_VirtualMachine_GetWritableTypeTable_BSScriptInternalVirtualMachine(VirtualMachine* self) { return (VirtualMachine*)(self + 0xc010); }
}   // namespace ns_BSScript_Internal_VirtualMachine_GetWritableTypeTable_BSScriptInternalVirtualMachine

// @f4 0x14273caf0  bsscript/BSScriptInternalVirtualMachine.cpp:3036
namespace ns_BSScript_Internal_VirtualMachine_GetWritableTypeTable_BSScriptInternalVirtualMachine_2 {
struct VirtualMachine { char m_pad[1]; };
VirtualMachine* BSScript_Internal_VirtualMachine_GetWritableTypeTable_BSScriptInternalVirtualMachine_2(VirtualMachine* self) { return (VirtualMachine*)(self + 0xc010); }
}   // namespace ns_BSScript_Internal_VirtualMachine_GetWritableTypeTable_BSScriptInternalVirtualMachine_2

// @f4 0x14273cb00  bsscript/BSScriptInternalVirtualMachine.cpp:3043
namespace ns_BSScript_Internal_VirtualMachine_GetReadableTypeTable {
struct VirtualMachine { char m_pad[1]; };
VirtualMachine* BSScript_Internal_VirtualMachine_GetReadableTypeTable(VirtualMachine* self) { return (VirtualMachine*)(self + 0xc020); }
}   // namespace ns_BSScript_Internal_VirtualMachine_GetReadableTypeTable

// @f4 0x14273cc00  bsscript/BSScriptInternalVirtualMachine.cpp:3061
namespace ns_BSScript_Internal_VirtualMachine_DumpRunningStacksToLog {
// src: reasoned from the lock's scoped lifetime
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { lock->Lock(); }

    bool Unlock() {
        if (!lock)
            return false;
        lock->Unlock();
        return true;
    }

private:
    BSSpinLock* lock;
};


// src: PC_PDB_2019 0x14024c670
template <class Key, class Value, class Entry, class Allocator, unsigned int NodeSize, unsigned int Options>
class BSTBTreePolicy : private Allocator {
    struct Node {
        Entry entries[8];
        Node* children[9];
        unsigned int count;
    };

public:
    BSTBTreePolicy() : size(0), nodeCapacity(8), root(0), spare(0) {
        Node* node = static_cast<Node*>(this->Allocate(NodeSize));
        node->count = 0;
        node->children[0] = 0;
        root = node;
    }

    bool SetAtImpl(const Key& key, const Value& value);

private:
    unsigned int size;
    unsigned int nodeCapacity;
    Node* root;
    Node* spare;
};

extern void BSTBTreePolicy_dtor_uint_BSTScrapSet(void* tree);

// src: PC_PDB_2019 0x14024c670
template <class Key>
class BSTScrapSet {
public:
    struct Entry {
        Key key;
    };

    void Destroy() { BSTBTreePolicy_dtor_uint_BSTScrapSet(&tree); }
    void Insert(const Key& key) { tree.SetAtImpl(key, key); }

private:
    BSTBTreePolicy<Key, Key, Entry, BSTObjectArenaScrapAlloc, 128, 0> tree;
};

// src: PC_PDB_2019 0x1427053e0
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

// src: PC_PDB_2019 0x14274a990
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : private Allocator, private BSTArrayBase {
public:
    class Iterator {
    public:
        explicit Iterator(T* item) : item(item) {}
        Iterator& operator++() {
            ++item;
            return *this;
        }
        T* Get() const { return item; }
        T& operator*() const { return *item; }
        bool operator!=(const Iterator& other) const { return item != other.item; }

    private:
        T* item;
    };


    T* Begin() const {
        T* data = 0;
        if (this->size)
            data = static_cast<T*>(this->data);
        return data;
    }
    T* End() const {
        if (!this->size)
            return 0;
        return static_cast<T*>(this->data) + this->size;
    }
    Iterator begin() const {
        T* first = 0;
        if (this->size)
            first = static_cast<T*>(this->data);
        return Iterator(first);
    }
    Iterator end() const {
        if (this->size == 0)
            return Iterator(0);
        return Iterator(this->data + this->size);
    }
};


// src: PC_PDB_2019 0x14273cc00
template <class Key, class Value>
class BSTHashMap {
public:
    struct ScatterTable {
        unsigned int capacity;
        unsigned int freeEntries;
        unsigned int lastFreeEntry;
        const void* sentinel;
        void* entries;
        void* allocatorState;
    };

    const void* allocator;
    ScatterTable table;
};

// src: PC_PDB_2019 0x14273cc00
template <class T, unsigned int Capacity>
class BSTStaticFreeList {
    struct Node {
        T item;
        Node* next;
    };

public:
    virtual ~BSTStaticFreeList();

private:

    Node* freeHead;
    unsigned __int64 freeCount;
    Node nodes[Capacity];
};

// src: reasoned from the queue traversal and lock
template <class T>
class BSTCommonLLMessageQueue {
public:
    struct Node : T {
        Node* next;
    };

    virtual ~BSTCommonLLMessageQueue();

    void Lock() {
        bool locked;
        do {
            locked = _InterlockedCompareExchange(&queueLock, 1, 0) == 0;
        } while (!locked);
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedCompareExchange(&queueLock, 0, 1);
    }

    volatile long queueLock;
    unsigned int size;
    void* allocator;
    Node* head;
    Node* tail;
};

// src: PC_PDB_2019 0x14273cc00
template <class T, unsigned int Capacity>
class BSTCommonStaticMessageQueue;

// src: PC_PDB_2019 0x14273cc00
namespace BSScript {
class ErrorLogger;
class IMemoryPagePolicy;
class IObjectHandlePolicy;
class ObjectBindPolicy;
class IClientVM;
class IStackCallbackSaveInterface;
class IProfilePolicy;
class ISavePatcherInterface;
class ObjectTypeInfo;
class StructTypeInfo;
class StackFrame;
class StatsEvent;

// src: PC_PDB_2019 0x14273cc00
class IVirtualMachine {
public:
    virtual ~IVirtualMachine();

    unsigned int refCount;
};

// src: PC_PDB_2019 0x14273cc00
class IVMObjectBindInterface {
public:
    virtual ~IVMObjectBindInterface();
};

// src: PC_PDB_2019 0x14273cc00
class IVMSaveLoadInterface {
public:
    virtual ~IVMSaveLoadInterface();
};

// src: PC_PDB_2019 0x14273cc00
class IVMDebugInterface {
public:
    virtual ~IVMDebugInterface();
    virtual void DumpRunningStacksToLog() = 0;
};

namespace Internal {
class IFuncCallQuery;
class CodeTasklet;
}

// src: PC_PDB_2019 0x1427053e0; field names reasoned from their use
class Stack {
public:
    void DumpDebugInfo(const BSTSmartPointer<Internal::IFuncCallQuery>& call, ErrorLogger& logger) const;

    unsigned int refCount;
    IMemoryPagePolicy* memoryPagePolicy;
    IProfilePolicy* profilePolicy;
    std::aligned_storage<64, 8>::type pages;
    unsigned int frames;
    StackFrame* top;
    unsigned int state;
    unsigned int freezeState;
    std::aligned_storage<16, 8>::type returnValue;
    unsigned int stackID;
};

namespace Internal {
// src: PC_PDB_2019 0x14273cc00; field names reasoned from their use
struct SuspendedStack {
    BSTSmartPointer<Stack> stack;
    BSTSmartPointer<IFuncCallQuery> call;
};

struct FunctionMessage {
    enum Type { kCall = 1 };

    Type type;
    SuspendedStack waitingCall;
};

// src: PC_PDB_2019 0x14273cc00
class VirtualMachine : public IVirtualMachine,
                       public IVMObjectBindInterface,
                       public IVMSaveLoadInterface,
                       public IVMDebugInterface,
                       public BSTEventSource<StatsEvent> {
public:
    virtual void DumpRunningStacksToLog();

private:
    typedef BSTCommonStaticMessageQueue<SuspendedStack, 128> SuspendQueue;
    typedef BSTHashMap<unsigned int, BSTSmartPointer<Stack> > RunningStackMap;

    ErrorLogger& rkErrorLogger;
    IMemoryPagePolicy& rkMemoryPagePolicy;
    IObjectHandlePolicy& rkHandlePolicy;
    ObjectBindPolicy& rkObjectBindPolicy;
    IClientVM& rkClientVM;
    IStackCallbackSaveInterface& rkStackCallbackSaveInterface;
    IProfilePolicy* pProfilePolicy;
    ISavePatcherInterface& rkSavePatcherInterface;
    BSSpinLock kTypeInfoLock;
    // The linker is opaque here. Its extent is given by the surrounding members.
    std::aligned_storage<160, 8>::type kLinker;
    BSTHashMap<BSFixedString, BSTSmartPointer<ObjectTypeInfo> > kObjectTypeMap;
    BSTHashMap<BSFixedString, BSTSmartPointer<StructTypeInfo> > kStructTypeMap;
    BSTHashMap<unsigned int, BSFixedString> kTypeIDToObjectType;
    BSTHashMap<BSFixedString, unsigned int> kObjectTypeToTypeID;
    BSTArray<BSTSmartPointer<ObjectTypeInfo> > kTypesToUnload;
    BSSpinLock kFuncQueueLock;
    BSTStaticFreeList<FunctionMessage, 1024> kFuncMsgPool;
    BSTCommonLLMessageQueue<FunctionMessage> kFuncMsgQueue;
    BSTArray<FunctionMessage> kOverflowFuncMsgArray;
    BSTArray<CodeTasklet*> VMTaskA;
    unsigned int uiWaitingFunctionMessages;
    bool bOverstressed;
    bool bInitialized;
    // The two queue instances are opaque. This method traverses them through the active queue pointers.
    __declspec(align(128)) std::aligned_storage<7424, 8>::type kSuspendQueue1;
    __declspec(align(128)) std::aligned_storage<7424, 8>::type kSuspendQueue2;
    BSTArray<SuspendedStack> kOverflowSuspendArray1;
    BSTArray<SuspendedStack> kOverflowSuspendArray2;
    BSSpinLock kSuspendQueueLock;
    SuspendQueue* pStacksToResume;
    BSTArray<SuspendedStack>* pStacksToResumeOverflow;
    SuspendQueue* pStacksToSuspend;
    BSTArray<SuspendedStack>* pStacksToSuspendOverflow;
    BSSpinLock kRunningStacksLock;
    RunningStackMap kAllRunningStacks;
};

namespace {
// src: PC_PDB_2019 0x14273cc00
struct DumpEmptyWaitingCallsFunctor {
    BSTScrapSet<unsigned int>& stacksAlreadyDumped;
    ErrorLogger& logger;

    void operator()(const SuspendedStack& waitingCall) const {
        if (waitingCall.stack->frames == 0) {
            unsigned int stackID = waitingCall.stack->stackID;
            stacksAlreadyDumped.Insert(stackID);
            waitingCall.stack->DumpDebugInfo(waitingCall.call, logger);
        }
    }

    void DumpOverflow(const BSTArray<SuspendedStack>* overflow) const {
        BSTArray<SuspendedStack>::Iterator begin = overflow->begin();
        BSTArray<SuspendedStack>::Iterator& entry = begin;
        const SuspendedStack* const last = overflow->End();
        while (entry.Get() != last) {
            (*this)(*entry);
            ++entry;
        }
    }
};

// src: PC_PDB_2019 0x14273cc00
struct DumpRunningStacksFunctor {
    BSTScrapSet<unsigned int>& stacksAlreadyDumped;
    ErrorLogger& logger;
};
}

extern void BSTCommonStaticMessageQueue_ForEach_DumpEmptyWaitingCallsFunctor(BSTCommonStaticMessageQueue<SuspendedStack, 128>* queue,
                          const DumpEmptyWaitingCallsFunctor& functor);
extern void BSTScatterTableBase_ForEachImpl_DumpRunningStacksFunctor(void* table, const DumpRunningStacksFunctor& functor);

// src: PC_PDB_2019 0x14273cc00
void VirtualMachine::DumpRunningStacksToLog() {
    BSTScrapSet<unsigned int> kstacksAlreadyDumped;
    DumpEmptyWaitingCallsFunctor kcallDumpFunctor = {kstacksAlreadyDumped, rkErrorLogger};

    BSAutoSpinLock functionQueueLock(&kFuncQueueLock);
    kFuncMsgQueue.Lock();
    auto* head = kFuncMsgQueue.head;
    if (head) {
        DumpEmptyWaitingCallsFunctor pendingCalls = {kstacksAlreadyDumped, kcallDumpFunctor.logger};
        for (auto* message = head; message; message = message->next) {
            if (message->type == FunctionMessage::kCall)
                pendingCalls(message->waitingCall);
        }
    }
    kFuncMsgQueue.Unlock();

    auto message = kOverflowFuncMsgArray.Begin();
    auto end = kOverflowFuncMsgArray.End();
    DumpEmptyWaitingCallsFunctor overflowCalls = {kstacksAlreadyDumped, kcallDumpFunctor.logger};
    for (; message != end; ++message) {
        if (message->type == FunctionMessage::kCall)
            overflowCalls(message->waitingCall);
    }
    ErrorLogger* suspendLogger = &overflowCalls.logger;
    if (functionQueueLock.Unlock())
        suspendLogger = &kcallDumpFunctor.logger;
    BSAutoSpinLock suspendQueueLock(&kSuspendQueueLock);
    BSTCommonStaticMessageQueue_ForEach_DumpEmptyWaitingCallsFunctor(pStacksToResume, kcallDumpFunctor);
    DumpEmptyWaitingCallsFunctor resumeOverflow = {kstacksAlreadyDumped, *suspendLogger};
    resumeOverflow.DumpOverflow(pStacksToResumeOverflow);
    BSTCommonStaticMessageQueue_ForEach_DumpEmptyWaitingCallsFunctor(pStacksToSuspend, kcallDumpFunctor);
    DumpEmptyWaitingCallsFunctor suspendOverflow = {kstacksAlreadyDumped, *suspendLogger};
    suspendOverflow.DumpOverflow(pStacksToSuspendOverflow);
    suspendQueueLock.Unlock();

    BSAutoSpinLock runningStacksLock(&kRunningStacksLock);
    DumpRunningStacksFunctor kfunctor = {kstacksAlreadyDumped, rkErrorLogger};
    BSTScatterTableBase_ForEachImpl_DumpRunningStacksFunctor(&kAllRunningStacks.table, kfunctor);
    runningStacksLock.Unlock();
    kstacksAlreadyDumped.Destroy();
}
}
}
}   // namespace ns_BSScript_Internal_VirtualMachine_DumpRunningStacksToLog

// @f4 0x14273d1e0  bsscript/BSScriptInternalVirtualMachine.cpp:3114
namespace ns_BSScript_Internal_VirtualMachine_DumpPersistenceInformationToLog {
extern void BSFixedString_ctor(BSFixedString *) throw();
extern void BSFixedString_dtor(BSFixedString *) throw();
extern void BSFixedString_ctor_char(BSFixedString *, const char *) throw();
extern unsigned BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern void atexit_BSFixedString_QEmptyString_empty();
extern const char str_s_7[], str_empty[];
extern const char BSScript_Internal_CachedErrorMessageImpl_lambda_199e09d3_vftable[], BSScript_Internal_CachedErrorMessageImpl_lambda_60beb8b8_vftable[];
struct LinePrefix {
  char buffer[64];
  char *pString;
  unsigned short sLen, sMaxLen;
  LinePrefix() : pString(0), sLen(0), sMaxLen(0) {}
  int BSStringT_char_64_FixedLengthMemoryManagementPol_SPrintF(const char *, ...);
  const char *c_str() const { return pString ? pString : str_empty; }
};
namespace BSScript {
class ICachedErrorMessage;
class ErrorLogger;
extern void BSScript_ICachedErrorMessage_ctor(ICachedErrorMessage *) throw();
extern void BSScript_ICachedErrorMessage_dtor(ICachedErrorMessage *) throw();
extern void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(ErrorLogger *, const ICachedErrorMessage &,
                          int) throw();
class ICachedErrorMessage {
public:
  const void *methods;
  explicit ICachedErrorMessage(const void *table) {
    BSScript_ICachedErrorMessage_ctor(this);
    methods = table;
  }
  ~ICachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }
};
struct LogMessage : ICachedErrorMessage {
  const char *const &prefix;
  BSFixedString cache;
  LogMessage(const void *table, const char *const &caption)
      : ICachedErrorMessage(table), prefix(caption) {
    BSFixedString_ctor(&cache);
  }
  ~LogMessage() { BSFixedString_dtor(&cache); }
};
namespace Internal { struct ObjectVisitor; }
class Object {
  friend struct Internal::ObjectVisitor;
  void DumpVarsPointingAtObjToLog(const char *, unsigned __int64,
                                  ErrorLogger &) const throw();
};
class IVirtualMachine {
public:
  virtual ~IVirtualMachine();
  unsigned vmRefCount;
};
class IVMObjectBindInterface {
public:
  virtual ~IVMObjectBindInterface();
};
class IVMSaveLoadInterface {
public:
  virtual ~IVMSaveLoadInterface();
};
class IVMDebugInterface {
public:
  virtual ~IVMDebugInterface();
  virtual void DumpRunningStacksToLog();
  virtual void DumpStackFrameToLog(unsigned, unsigned, bool);
  virtual void GetStackFrame(unsigned, unsigned, bool, BSFixedString &);
  virtual void DumpPersistenceInformationToLog(const char *,
                                               unsigned __int64) const;
  virtual void DumpEventRelayInformationToLog(const char *, unsigned __int64,
                                              const BSFixedString &) const;
};
namespace Internal {
class VirtualMachine;
struct ObjectVisitor {
  unsigned __int64 object;
  const VirtualMachine *vm;
  LinePrefix &prefix;
  void operator()(Object *) const;
};
struct ScriptTable {
  void *allocator;
  char kernel[40];
};
extern void BSTScatterTableBase_ForEachImpl_lambda_53908e77(const void *, const ObjectVisitor &) throw();
extern void BSTScatterTableBase_ForEachImpl_lambda_2fa2c789(const void *, const ObjectVisitor &) throw();
struct DetachedArray : BSTArrayHeapAllocator, BSTArrayBase {
  struct Iterator {
    Object *const *cursor;
    Iterator(Object *const *p) : cursor(p) {}
    Object *operator*() const { return *cursor; }
    void operator++() { ++cursor; }
    bool operator!=(const Iterator &that) const {
      return cursor != that.cursor;
    }
  };
  Iterator begin() const {
    return Iterator(!size ? 0 : static_cast<Object *const *>(data));
  }
  Iterator end() const {
    return Iterator(!size ? 0 : static_cast<Object *const *>(data) + size);
  }
};
class VirtualMachine : public IVirtualMachine,
                       public IVMObjectBindInterface,
                       public IVMSaveLoadInterface,
                       public IVMDebugInterface {
  friend struct ObjectVisitor;
  char vmInterfaces[0x80 - 0x28];
  ErrorLogger &rkErrorLogger;
  char executionState[0xbd58 - 0x88];
  mutable BSSpinLock kRunningStacksLock;
  ScriptTable kAllRunningStacks;
  char suspendedState[0xbdf8 - 0xbd90];
  mutable BSSpinLock kAttachedScriptsLock;
  ScriptTable kAttachedScripts;
  unsigned uiNextObjectToClean;
  unsigned __int64 NextAttachedObjToClean;
  DetachedArray kDetachedScripts;

public:
  virtual void DumpPersistenceInformationToLog(const char *,
                                               unsigned __int64) const throw();
};
inline void ObjectVisitor::operator()(Object *obj) const {
  if (obj)
    obj->DumpVarsPointingAtObjToLog(prefix.c_str(), object, vm->rkErrorLogger);
}
// src: SYMBOL
// BSScript::Internal::VirtualMachine::DumpPersistenceInformationToLog
void VirtualMachine::DumpPersistenceInformationToLog(
    const char *apLinePrefix, unsigned __int64 aObject) const throw() {
  LinePrefix indentedPrefix;
  indentedPrefix.BSStringT_char_64_FixedLengthMemoryManagementPol_SPrintF(str_s_7, apLinePrefix);
  {
    const char *caption = apLinePrefix;
    ErrorLogger &logger = rkErrorLogger;
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(&logger, LogMessage(BSScript_Internal_CachedErrorMessageImpl_lambda_199e09d3_vftable, caption), 0);
  }
  {
    BSAutoLock<BSSpinLock> lock(kAttachedScriptsLock);
    ObjectVisitor visitor = {aObject, this, indentedPrefix};
    BSTScatterTableBase_ForEachImpl_lambda_53908e77(kAttachedScripts.kernel, visitor);
    for (Object *object : kDetachedScripts) {
      ObjectVisitor direct = {aObject, this, indentedPrefix};
      direct(object);
    }
  }
  {
    const char *caption = apLinePrefix;
    ErrorLogger &logger = rkErrorLogger;
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(&logger, LogMessage(BSScript_Internal_CachedErrorMessageImpl_lambda_60beb8b8_vftable, caption), 0);
  }
  {
    BSAutoLock<BSSpinLock> lock(kRunningStacksLock);
    ObjectVisitor visitor = {aObject, this, indentedPrefix};
    BSTScatterTableBase_ForEachImpl_lambda_2fa2c789(kAllRunningStacks.kernel, visitor);
  }
  if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
    BSFixedString_QEmptyString_local_static_guard |= 1;
    BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, str_empty);
    atexit(atexit_BSFixedString_QEmptyString_empty);
  }
  DumpEventRelayInformationToLog(apLinePrefix, aObject, BSFixedString_QEmptyString_empty);
}
} // namespace Internal
} // namespace BSScript
}   // namespace ns_BSScript_Internal_VirtualMachine_DumpPersistenceInformationToLog

// @f4 0x14273d430  bsscript/BSScriptInternalVirtualMachine.cpp:3188
namespace ns_BSScript_Internal_VirtualMachine_DumpEventRelayInformationToLog {
struct Target {
    uint8_t unk00;
};

struct Handler;

struct String {
    void* ptr;
};

struct ErrorMessage {
    void* vtbl;
    void* captured;
    String text;
};

struct ErrorData {
    uint8_t unk00[0x40];
    uint64_t unk40;
    uint32_t unk48;
};

struct VirtualMachine {
    uint8_t unk00[0x60];
    Handler* handler;
    uint8_t unk68[0xbf28];
    BSSpinLock lock;
    uint64_t unk98;
    Target target;
};

struct Prefix {
    uint8_t unk00[0x20];
};

struct Outer : Prefix, VirtualMachine {
};

struct CallArgs {
    void* arg3;
    void* arg4;
    Outer* outer;
    ErrorData* data;
};

extern uint8_t str_s_7[];
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_lambda_727d175a_vftable[];

void BSStringT_char_64_FixedLengthMemoryManagementPol_SPrintF(ErrorData* data, void* source, void* arg);
struct Object;
struct Message;
extern "C" void BSScript_ICachedErrorMessage_ctor(void* destination, void* text, uint32_t code);
extern "C" void BSFixedString_ctor(Object* result);
extern "C" void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* handler, Message* message, uint32_t code);
extern "C" void BSFixedString_dtor(Object* str);
extern "C" void BSScript_ICachedErrorMessage_dtor(Message* message);
void BSTScatterTableBase_ForEachImpl_lambda_ec1c822c(Target* target, CallArgs* args);

void BSScript_Internal_VirtualMachine_DumpEventRelayInformationToLog(VirtualMachine* self, void* apLinePrefix, void* aObject, void* aScriptName)
{
    ErrorData indentedPrefix;
    indentedPrefix.unk40 = 0;
    indentedPrefix.unk48 = 0;
    BSStringT_char_64_FixedLengthMemoryManagementPol_SPrintF(&indentedPrefix, str_s_7, apLinePrefix);

    void* captured = apLinePrefix;
    Handler* handler = self->handler;

    ErrorMessage msg;
    reinterpret_cast<void (*)(ErrorMessage*)>(&BSScript_ICachedErrorMessage_ctor)(&msg);
    msg.vtbl = BSScript_Internal_CachedErrorMessageImpl_lambda_727d175a_vftable;
    String* text = &msg.text;
    msg.captured = &captured;
    BSFixedString_ctor(reinterpret_cast<Object*>(text));
    reinterpret_cast<void (*)(Handler*, ErrorMessage*, bool)>(&BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger)(handler, &msg, false);
    BSFixedString_dtor(reinterpret_cast<Object*>(&msg.text));
    BSScript_ICachedErrorMessage_dtor(reinterpret_cast<Message*>(&msg));

    BSSpinLock* lock = &self->lock;
    lock->Lock();

    CallArgs args;
    args.outer = static_cast<Outer*>(self);
    args.arg3 = aObject;
    args.arg4 = aScriptName;
    args.data = &indentedPrefix;
    BSTScatterTableBase_ForEachImpl_lambda_ec1c822c(&self->target, &args);

    if (lock)
        lock->Unlock();
}
}   // namespace ns_BSScript_Internal_VirtualMachine_DumpEventRelayInformationToLog

// @f4 0x14273d550  bsscript/BSScriptInternalVirtualMachine.cpp:4389
namespace ns_BSScript_Internal_VirtualMachine_GetProperty {
// src: PC_PDB_2019 constructor and destructor symbols
class BSFixedString
{
public:
    BSFixedString(const char* text) throw();  // Q14: Reflects the absence of exception cleanup.
    ~BSFixedString() throw();  // Q14: Reflects the absence of exception cleanup.

private:
    const char* data;
};

// src: PC_PDB_2019 type name and intrusive reference operations
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* ptr)
    {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
    }

    template <class T>
    static void Release(T* ptr)
    {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0)
            delete ptr;
    }
};

// src: PC_PDB_2019 layout
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}

    BSTSmartPointer(const BSTSmartPointer& rhs) : pPtr(0)
    {
        T* ptr = rhs.pPtr;
        if (ptr) {
            RefCount::Acquire(ptr);
            pPtr = ptr;
        }
    }

    ~BSTSmartPointer()
    {
        RefCount::Release(pPtr);
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& rhs)
    {
        T* ptr = rhs.pPtr;
        T* oldPtr = pPtr;
        if (ptr != oldPtr) {
            RefCount::Acquire(ptr);
            pPtr = ptr;
            RefCount::Release(oldPtr);
        }
        return *this;
    }

    T* get() const { return pPtr; }
    T* operator->() const { return pPtr; }

private:
    T* pPtr;
};

namespace BSScript
{
// src: RTTI and the virtual raw type query
class IComplexType;

// src: PC_PDB_2019 type name and raw type query
class TypeInfo
{
public:
    enum RawType : unsigned int
    {
        kNone = 0,
        kArrayStart = 10,
        kObjectArray = 11,
        kStructArray = 17,
        kArrayEnd = 18,
    };

    RawType GetRawType() const;

private:
    bool IsArray() const
    {
        const unsigned int arrayIndex = words.rawType - kObjectArray;
        return arrayIndex <= kStructArray - kObjectArray || (type & 1) != 0;
    }

    IComplexType* QComplexTypePtr() const
    {
        if (IsArray())
            return reinterpret_cast<IComplexType*>(type & ~uintptr_t(1));
        return reinterpret_cast<IComplexType*>(type);
    }

public:
    // Q14: The two-word view preserves the value copy before decoding.
    struct TypeWords
    {
        RawType rawType;
        unsigned int highBits;
    };

    union
    {
        uintptr_t type;
        TypeWords words;
    };
};

class IComplexType
{
public:
    virtual ~IComplexType() throw();  // Q14: Reflects the absence of exception cleanup.
    virtual TypeInfo::RawType GetRawType() const throw();  // Q14: Reflects the absence of exception cleanup.

    long refCount;  // src: intrusive reference operations
};

inline TypeInfo::RawType TypeInfo::GetRawType() const
{
    if (words.rawType < kArrayEnd)
        return words.rawType;

    IComplexType* complexType = QComplexTypePtr();
    const uint8_t offset = IsArray() ? kArrayStart : kNone;
    return static_cast<RawType>(offset + complexType->GetRawType());
}

// src: RTTI and intrusive reference operations
class IFunction
{
public:
    virtual ~IFunction() throw();  // Q14: Reflects the absence of exception cleanup.
    long refCount;
};

// src: PC_PDB_2019 layout and assignment operator
class PropertyTypeInfo
{
public:
    PropertyTypeInfo& operator=(const PropertyTypeInfo& rhs) throw();  // Q14: Reflects the absence of exception cleanup.

    TypeInfo GetType() const { return kType; }

private:
    enum Permissions { kNoPermissions = 0 };

    BSFixedString sParentObjName;
    BSFixedString sPropertyName;
    TypeInfo kType;
    Permissions ePermissions;
    BSTSmartPointer<IFunction> kGetFunction;
    BSTSmartPointer<IFunction> kSetFunction;
    unsigned int uiAutoVarIndex;
    unsigned int uiUserFlags;
    BSFixedString sDocString;
};

// src: RTTI and PC_PDB_2019 property query symbol
class ObjectTypeInfo : public IComplexType
{
public:
    virtual ~ObjectTypeInfo() throw();
    virtual TypeInfo::RawType GetRawType() const throw();

    PropertyTypeInfo GetProperty(const BSFixedString& name, bool) const throw();  // Q14: Reflects the absence of exception cleanup.
    void GetParent(BSTSmartPointer<ObjectTypeInfo>& outParent) const { outParent = parent; }

private:
    BSFixedString name;
    BSTSmartPointer<ObjectTypeInfo> parent;
};

namespace Internal
{
class VirtualMachine
{
public:
    bool GetProperty(const BSTSmartPointer<ObjectTypeInfo>& apObjType, const char* asPropName,
        BSTSmartPointer<ObjectTypeInfo>& apFoundObjType, PropertyTypeInfo& akProperty) const throw();  // Q14: Reflects the absence of exception cleanup.
};

// src: PC_PDB_2019 0x14273d550
bool VirtualMachine::GetProperty(const BSTSmartPointer<ObjectTypeInfo>& apObjType, const char* asPropName,
    BSTSmartPointer<ObjectTypeInfo>& apFoundObjType, PropertyTypeInfo& akProperty) const throw()
{
    bool found = false;
    ObjectTypeInfo* objType = apObjType.get();
    if (objType) {
        akProperty = objType->GetProperty(BSFixedString(asPropName), true);
        if (akProperty.GetType().GetRawType() == TypeInfo::kNone) {
            BSTSmartPointer<ObjectTypeInfo> pparent;
            apObjType->GetParent(pparent);
            found = GetProperty(pparent, asPropName, apFoundObjType, akProperty);
        } else {
            apFoundObjType = apObjType;
            found = true;
        }
    }
    return found;
}
}
}
}   // namespace ns_BSScript_Internal_VirtualMachine_GetProperty

// @f4 0x14273d860  bsscript/BSScriptInternalVirtualMachine.cpp:4450
namespace ns_BSScript_Internal_VirtualMachine_GetMethod {
struct ObjectTypeInfo
{
    virtual void unk00(int flags) = 0;
    long uiRefCount;
    uint64_t unk10;
    ObjectTypeInfo* unk18;
};

static inline void AddRef(ObjectTypeInfo* node)
{
    if (node)
        _InterlockedIncrement(&node->uiRefCount);
}

static inline void ReleaseRef(ObjectTypeInfo* node)
{
    if (node && _InterlockedDecrement(&node->uiRefCount) == 0)
        node->unk00(1);
}

extern ObjectTypeInfo* sEmptyStateNameC_BSScriptInternalVirtualMachine;

void BSScript_ObjectTypeInfo_GetStateFunction(ObjectTypeInfo* node, ObjectTypeInfo** context,
                   void* userData, void** result, bool flag);

bool BSScript_Internal_VirtualMachine_GetMethod(void* owner, ObjectTypeInfo** apObjType, void* asMethodName,
                   ObjectTypeInfo** asState, ObjectTypeInfo** apFoundObjType, void** apMethod)
{
    ObjectTypeInfo* node = *apObjType;
    AddRef(node);

    bool found = false;
    while (node != 0 && !found)
    {
        BSScript_ObjectTypeInfo_GetStateFunction(node, asState, asMethodName, apMethod, true);
        if (*apMethod != 0)
        {
            ObjectTypeInfo* previous = *apFoundObjType;
            if (node != previous)
            {
                AddRef(node);
                *apFoundObjType = node;
                ReleaseRef(previous);
            }
            found = true;
        }
        else
        {
            ObjectTypeInfo* next = node->unk18;
            if (next != node)
            {
                ObjectTypeInfo* previous = node;
                node = next;
                AddRef(next);
                ReleaseRef(previous);
            }
        }
    }

    if (!found && sEmptyStateNameC_BSScriptInternalVirtualMachine != *asState)
        found = BSScript_Internal_VirtualMachine_GetMethod(owner, apObjType, asMethodName, &sEmptyStateNameC_BSScriptInternalVirtualMachine, apFoundObjType, apMethod);

    ReleaseRef(node);
    return found;
}
}   // namespace ns_BSScript_Internal_VirtualMachine_GetMethod

// @f4 0x14273d9b0  bsscript/BSScriptInternalVirtualMachine.cpp:4478
namespace ns_BSScript_Internal_VirtualMachine_CanCastObject {
// src: PC_PDB_2019 0x14273d9b0

class BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(nullptr) {}

    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* next = other.pPtr;
        T* old = pPtr;
        if (next != old)
        {
            pPtr = next;
            if (next != nullptr)
                _InterlockedIncrement(&next->refCount);
            if (old != nullptr && _InterlockedDecrement(&old->refCount) == 0)
                delete old;
        }
        return *this;
    }

    T* pPtr;
};


namespace BSScript {

class Object;
class ObjectTypeInfo;
class ErrorLogger;
class IMemoryPagePolicy;
class IObjectHandlePolicy;

class IObjectHandlePolicy
{
public:
    virtual ~IObjectHandlePolicy() throw();
    virtual bool HandleIsType(unsigned int a_type, unsigned __int64 a_handle) const throw();
    virtual bool GetHandleType(unsigned __int64 a_handle, unsigned int& a_type) const throw();
    virtual bool IsHandleLoaded(unsigned __int64 a_handle) const throw();
    virtual bool IsHandleObjectAvailable(unsigned __int64 a_handle) const throw();
    virtual bool ShouldAttemptToCleanHandle(unsigned __int64 a_handle) const throw();
    virtual unsigned __int64 EmptyHandle() const throw();
};

class ObjectTypeInfo
{
public:
    virtual ~ObjectTypeInfo() throw();

    long refCount;
    BSFixedString sName;
    BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pParentTypeInfo;
};

class Object
{
public:
    unsigned int bConstructed : 1;
    unsigned int bInitialized : 1;
    unsigned int bValid : 1;
    unsigned int uiRemainingPropsToInit : 29;
    BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pType;
    BSFixedString sCurrentState;
    void* pLockStructure;
    unsigned __int64 hHandle;
    unsigned int uiRefCountAndHandleLock;
};

} // namespace BSScript

extern "C" {
    unsigned __int64 BSScript_Object_GetHandle(BSScript::Object* object) throw();              // BSScript::Object::GetHandle
    unsigned int BSScript_Object_DecRef(BSScript::Object* object) throw();                  // BSScript::Object::DecRef
    void BSScript_Object_dtor(BSScript::Object* object) throw();                          // BSScript::Object::~Object
    const char* BSFixedString_QString(BSFixedString* string) throw();                      // BSFixedString::QString
    void MemoryManager_UpdateInitState(void* cbuffer, unsigned* uiinitFence) throw();              // MemoryManager::UpdateInitState
    void MemoryManager_Deallocate(void* cbuffer, void* block, bool aligned) throw();          // MemoryManager::Deallocate
}

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

template <>
class BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>
{
public:
    BSTSmartPointer() : pPtr(nullptr) {}

    BSScript::Object* pPtr;
};

namespace BSScript {
namespace Internal {

class VirtualMachine
{
public:
    virtual ~VirtualMachine() throw();
    virtual void V01() throw();
    virtual void V02() throw();
    virtual void V03() throw();
    virtual void V04() throw();
    virtual void V05() throw();
    virtual void V06() throw();
    virtual void V07() throw();
    virtual void V08() throw();
    virtual void V09() throw();
    virtual void V10() throw();
    virtual void V11() throw();
    virtual bool GetTypeIDForScriptObject(const BSFixedString& objectTypeName, unsigned int& typeID) const throw();
    virtual void V12() throw();
    virtual void V13() throw();
    virtual void V14() throw();
    virtual void V15() throw();
    virtual void V16() throw();
    virtual void V17() throw();
    virtual void V18() throw();
    virtual void V19() throw();
    virtual void V20() throw();
    virtual void V21() throw();
    virtual void V22() throw();
    virtual void V23() throw();
    virtual void V24() throw();
    virtual void V25() throw();
    virtual void V26() throw();
    virtual void V27() throw();
    virtual void V28() throw();
    virtual void V29() throw();
    virtual bool FindBoundObject(unsigned __int64 objectHandle, const char* objectTypeName,
        bool allowConst, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& attachedObj,
        bool exactMatch) const throw();

    bool CanCastObject(const BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& akObjType,
        const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& akSourceObj) const;

private:
    char pad00[0x78];
    BSScript::ErrorLogger& rkErrorLogger;
    BSScript::IMemoryPagePolicy& rkMemoryPagePolicy;
    BSScript::IObjectHandlePolicy& rkHandlePolicy;
};

} // namespace Internal
} // namespace BSScript

bool BSScript::Internal::VirtualMachine::CanCastObject(
    const BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& akObjType,
    const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& akSourceObj) const
{
    bool bCanCast = false;
    BSScript::ObjectTypeInfo* v6 = nullptr;

    if (akSourceObj.pPtr->pType.pPtr != nullptr)
    {
        v6 = akSourceObj.pPtr->pType.pPtr;
        _InterlockedIncrement(&v6->refCount);
        do
        {
            if (bCanCast)
                break;

            BSScript::ObjectTypeInfo* pPtr2 = v6->pParentTypeInfo.pPtr;
            bCanCast = v6 == akObjType.pPtr;
            if (pPtr2 != v6)
            {
                BSScript::ObjectTypeInfo* v10 = v6;
                v6 = v6->pParentTypeInfo.pPtr;
                if (pPtr2 != nullptr)
                    _InterlockedIncrement(&pPtr2->refCount);
                if (v10 != nullptr && _InterlockedDecrement(&v10->refCount) == 0)
                    delete v10;
            }
        } while (v6 != nullptr);
    }

    unsigned __int64 handle = BSScript_Object_GetHandle(akSourceObj.pPtr);
    if (!bCanCast && handle != this->rkHandlePolicy.EmptyHandle())
    {
        BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> kalreadyCreatedObj;
        const char* objectTypeName = BSFixedString_QString(&akObjType.pPtr->sName);

        if (this->FindBoundObject(handle, objectTypeName, true, kalreadyCreatedObj, false)
            && kalreadyCreatedObj.pPtr != nullptr)
        {
            bCanCast = true;
        }
        else
        {
            bCanCast = false;
            unsigned int uitypeID = 0;
            if (this->GetTypeIDForScriptObject(akObjType.pPtr->sName, uitypeID))
                bCanCast = this->rkHandlePolicy.HandleIsType(uitypeID, handle);
        }

        BSScript::Object* alreadyCreated = kalreadyCreatedObj.pPtr;
        if (alreadyCreated != nullptr && BSScript_Object_DecRef(alreadyCreated) == 0)
        {
            BSScript_Object_dtor(alreadyCreated);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, alreadyCreated, false);
        }
    }

    if (v6 != nullptr && _InterlockedDecrement(&v6->refCount) == 0)
        delete v6;

    return bCanCast;
}
}   // namespace ns_BSScript_Internal_VirtualMachine_CanCastObject

// @f4 0x14273e0a0  bsscript/BSScriptInternalVirtualMachine.cpp:4576
namespace ns_BSScript_Internal_VirtualMachine_StackIsFrozen {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Stack {
    uint8_t unk00[0x6c];
    uint32_t state6c;
    uint8_t unk70[0x30];
    uint8_t sub_a0[8];
};

struct VirtualMachine {
    uint8_t unk00[0xbdc4];
    BSSpinLock lock;
    uint8_t unkbdcc[0x1c];
    uint8_t sub_bde8[8];
    uint32_t count_bdf0;
    void StackIsFrozen(Stack* p);
};

extern "C" {
void BSTSmartPointer_operator_assign_BSScript_Stack_BSTSmartPointerIntrusiveRefCount_BSScriptInternalVirtualMachine(void* a, void* b);
void BSTSmartPointer_operator_assign_BSScript_Stack_BSTSmartPointerIntrusiveRefCount_BSScriptInternalVirtualMachine_2(void* b, Stack* p);
}

void VirtualMachine::StackIsFrozen(Stack* apStack) {
    apStack->state6c = 2;
    LockGuard guard(&lock);
    BSTSmartPointer_operator_assign_BSScript_Stack_BSTSmartPointerIntrusiveRefCount_BSScriptInternalVirtualMachine(apStack->sub_a0, sub_bde8);
    BSTSmartPointer_operator_assign_BSScript_Stack_BSTSmartPointerIntrusiveRefCount_BSScriptInternalVirtualMachine_2(sub_bde8, apStack);
    ++count_bdf0;
}
}   // namespace ns_BSScript_Internal_VirtualMachine_StackIsFrozen

// @f4 0x14273e700  bsscript/BSScriptInternalVirtualMachine.cpp:4643
namespace ns_BSScript_Internal_VirtualMachine_StartScriptExecution {
// src: PC_PDB_2019 0x14273e700

extern "C" {
    extern __declspec(thread) unsigned etMemContextS;
    extern unsigned char MemoryManager_Instance_cbuffer[];
    extern unsigned MemoryManager_Instance_uiinitFence;
}

namespace BSScript {
    class IVirtualMachine {};
    class ErrorLogger {};
    class Stack;

    namespace Internal {
        class VirtualMachine;
        class CodeTasklet {
        public:
            virtual ~CodeTasklet() throw();
            volatile long uiRefCount;
            unsigned char pad0C[0x1C];
            unsigned eResumeReason;
            unsigned char pad2C[0x24];
        };
    }

    class Stack {
    public:
        unsigned char pad00[0x88];
        Internal::CodeTasklet* pOwningTasklet;
    };
}

extern "C" BSScript::Internal::CodeTasklet* BSScript_Internal_CodeTasklet_ctor(
    void* apMem, BSScript::Stack* apStack, BSScript::IVirtualMachine* apVM, BSScript::ErrorLogger* apLogger) throw();

class MemoryManager {
    friend class BSScript::Internal::VirtualMachine;
protected:
    static void UpdateInitState(char* apBuffer, unsigned* apuiInitFence) throw();
public:
    void* Allocate(size_t auiSize, unsigned auiAlignment, bool abAlignmentRequired) throw();
};

namespace BSScript {
    namespace Internal {
        class VirtualMachine : public IVirtualMachine {
        public:
            unsigned char pad00[0x80];
            ErrorLogger* pErrorLogger;

            void PushTask(CodeTasklet* apTasklet) throw();
            bool StartScriptExecution(Stack* apStack);
        };
    }
}

struct TaskRef { BSScript::Internal::CodeTasklet* ptr; };

bool BSScript::Internal::VirtualMachine::StartScriptExecution(BSScript::Stack* apStack) {
    SavedContext saved;
    saved.value = etMemContextS;
    etMemContextS = 0x13;

    TaskRef task;
    task.ptr = apStack->pOwningTasklet;
    if (task.ptr) {
        _InterlockedIncrement(&task.ptr->uiRefCount);
        task.ptr->eResumeReason = 5;
    } else {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager::UpdateInitState(reinterpret_cast<char*>(MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        void* pMem = reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Allocate(sizeof(CodeTasklet), 0, false);
        if (pMem) {
            CodeTasklet* pNew = BSScript_Internal_CodeTasklet_ctor(pMem, apStack, this, pErrorLogger);
            if (pNew) {
                _InterlockedIncrement(&pNew->uiRefCount);
                task.ptr = pNew;
            }
        }
        task.ptr->eResumeReason = 2;
    }

    PushTask(task.ptr);
    if (_InterlockedExchangeAdd(&task.ptr->uiRefCount, -1) - 1 == 0) {
        delete task.ptr;
    }

    etMemContextS = saved.value;
    return true;
}
}   // namespace ns_BSScript_Internal_VirtualMachine_StartScriptExecution

// @f4 0x14273fbe0  bsscript/BSScriptInternalVirtualMachine.cpp:4667
namespace ns_BSScript_Internal_VirtualMachine_PostCachedErrorToLogger_BSScriptInternalVirtualMachine {
struct VirtualMachine
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    void* handler;
};

struct Capture
{
    void* text;
    uint32_t* code;
};

struct Message
{
    void* vtable;
    Capture* capture;
};

struct Object
{
    void* data;
};

struct Locals
{
    Capture capture;
    Message message;
    Object str;
};

extern uint8_t BSScript_Internal_CachedErrorMessageImpl_lambda_09405778_vftable;

extern "C" void BSScript_ICachedErrorMessage_ctor(void* destination, void* text, uint32_t code);
extern "C" void BSFixedString_ctor(Object* result);
extern "C" void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* handler, Message* message, uint32_t code);
extern "C" void BSFixedString_dtor(Object* str);
extern "C" void BSScript_ICachedErrorMessage_dtor(Message* message);

void BSScript_Internal_VirtualMachine_PostCachedErrorToLogger_BSScriptInternalVirtualMachine(VirtualMachine* context, void* aErrorFunctor, uint32_t aSeverity)
{
    void* handler = context->handler;
    Locals locals;

    locals.capture.code = &aSeverity;
    uint32_t savedCode = aSeverity;
    locals.capture.text = aErrorFunctor;

    BSScript_ICachedErrorMessage_ctor(&locals.message, aErrorFunctor, aSeverity);
    locals.message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_09405778_vftable;
    locals.message.capture = &locals.capture;

    BSFixedString_ctor(&locals.str);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(handler, &locals.message, savedCode);
    BSFixedString_dtor(&locals.str);
    BSScript_ICachedErrorMessage_dtor(&locals.message);
}
}   // namespace ns_BSScript_Internal_VirtualMachine_PostCachedErrorToLogger_BSScriptInternalVirtualMachine

// @f4 0x14273fc70  bsscript/BSScriptInternalVirtualMachine.cpp:4685
namespace ns_BSScript_Internal_VirtualMachine_PostCachedErrorToLogger_uint {
extern unsigned char BSScript_Internal_CachedErrorMessageImpl_lambda_82258dc9_vftable[];
void BSFixedString_ctor(__int64);
void BSFixedString_dtor(__int64);
void BSScript_ICachedErrorMessage_ctor(__int64);
void BSScript_ICachedErrorMessage_dtor(__int64);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(__int64, __int64, int);

void BSScript_Internal_VirtualMachine_PostCachedErrorToLogger_uint(__int64 self, __int64 aErrorFunctor, unsigned int aStackID, unsigned int aSeverity)
{
    struct { __int64 q[7]; } lframe;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    unsigned int v1008;
    __int64 v1022;
    __int64 v1023;
    __int64 v1024;
    __int64 v1038;
    unsigned int v1039;
    __int64 v1040;
    __int64 v1054;
    __int64 v1068;
    v1004 = (__int64)(*(__int64*)((char*)((__int64)(self)) + 128));
    v1005 = (__int64)((__int64)&aStackID);
    *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)((__int64)(self));
    *(__int64*)((char*)((__int64)&lframe) + 32) = (__int64)((__int64)(v1005));
    v1006 = (__int64)((__int64)&aSeverity);
    v1007 = (__int64)((__int64)&lframe);
    v1008 = (unsigned int)((unsigned int)(aSeverity));
    *(__int64*)((char*)((__int64)&lframe) + 40) = (__int64)((__int64)(aErrorFunctor));
    *(__int64*)((char*)((__int64)&lframe) + 48) = (__int64)((__int64)(v1006));
    BSScript_ICachedErrorMessage_ctor((__int64)(v1007));
    v1022 = (__int64)((__int64)BSScript_Internal_CachedErrorMessageImpl_lambda_82258dc9_vftable);
    v1023 = (__int64)((__int64)&lframe + (__int64)16);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1022);
    v1024 = (__int64)((__int64)&lframe + (__int64)24);
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1024);
    BSFixedString_ctor((__int64)(v1023));
    v1038 = (__int64)((__int64)&lframe);
    v1039 = (unsigned int)(v1008);
    v1040 = (__int64)(v1004);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger((__int64)(v1040), (__int64)(v1038), (int)((int)(v1039)));
    v1054 = (__int64)((__int64)&lframe + (__int64)16);
    BSFixedString_dtor((__int64)(v1054));
    v1068 = (__int64)((__int64)&lframe);
    BSScript_ICachedErrorMessage_dtor((__int64)(v1068));
    return;
}
}   // namespace ns_BSScript_Internal_VirtualMachine_PostCachedErrorToLogger_uint

// @f4 0x1427425b0  bsscript/BSScriptInternalVirtualMachine.cpp:6024
namespace ns_BSScript_Internal_VirtualMachine_EmptyStack {
struct Node {
    char pad00[8];
    Node* next;  // 08
    char pad10[0x18];
    char key[8];           // 28
};
struct Stack {
    char pad00[0x60];
    Node* nodes;  // 60
};
void** BSScript_Variable_AsObjectReference(void* key);
void BSScript_Object_UnlockForRunning(void* handle, Stack* object);
void BSScript_Stack_PopFrame(Stack* object);

// For each node: releases the handle its key resolves to (BSScript_Object_UnlockForRunning), then runs BSScript_Stack_PopFrame.
void BSScript_Internal_VirtualMachine_EmptyStack(void* self, Stack* apStack)
{
    Node* node = apStack->nodes;
    while (node) {
        void** handle = BSScript_Variable_AsObjectReference(node->key);
        if (*handle) {
            BSScript_Object_UnlockForRunning(*handle, apStack);
        }
        node = node->next;
        BSScript_Stack_PopFrame(apStack);
    }
}
}   // namespace ns_BSScript_Internal_VirtualMachine_EmptyStack

// @f4 0x142742610  bsscript/BSScriptInternalVirtualMachine.cpp:6043
namespace ns_BSScript_Internal_VirtualMachine_CleanUpStack {
class HeapManager;
extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void MemoryManager_Deallocate(HeapManager* heap, void* memory, bool alignedBlock);

extern __declspec(thread) uint32_t etMemContextS;
extern const void* BSScript_Internal_CachedErrorMessageImpl_char_vftable_2[];

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

void BSCRC32_GenerateCRC_2(uint32_t& crc, uint32_t value, uint32_t seed);

struct Stack
{
    long refCount;
    uint8_t unk04[0x7c];
    uint32_t stackID;
};

void BSScript_Stack_dtor(Stack* stack);

// Counted pointer to a stack, released by hand.
struct StackPointer
{
    Stack* object;

    void Release()
    {
        Stack* current = object;
        if (current && _InterlockedDecrement(&current->refCount) == 0)
        {
            BSScript_Stack_dtor(current);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, current, false);
        }
    }
};

// Receives the value of a removed table entry.
struct StackPointerOut
{
    StackPointer* target;
};

struct StackTableEntry;

struct StackTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t unk0c;
    StackTableEntry* sentinel;
    uint64_t unk18;
    StackTableEntry* entries;

    bool BSTScatterTableKernel_ConditionalRemoveAt_BSTSmartPointer_BSScript_Stack_BSScriptInternalVirtualMachine(StackTableEntry* table, uint32_t hash, const uint32_t& key, StackPointerOut& out);

    bool Remove(const uint32_t& key, StackPointer& value)
    {
        uint32_t crc;
        BSCRC32_GenerateCRC_2(crc, key, 0);
        StackPointerOut out = { &value };
        return BSTScatterTableKernel_ConditionalRemoveAt_BSTSmartPointer_BSScript_Stack_BSScriptInternalVirtualMachine(entries, crc, key, out);
    }
};

struct CachedString
{
    const char* data;
};

void BSFixedString_ctor(CachedString* text);
void BSFixedString_dtor(CachedString* text);

// Error message whose text is a captured buffer.
struct ErrorMessage
{
    const void* const* vtable;
    const char* text;
    CachedString message;
};

void BSScript_ICachedErrorMessage_ctor(ErrorMessage* message);
void BSScript_ICachedErrorMessage_dtor(ErrorMessage* message);

struct ErrorLogger
{
    void PostCachedError(ErrorMessage* message, uint32_t severity);
};

struct SpinLockScope
{
    BSSpinLock* lock;

    void Unlock()
    {
        lock->Unlock();
    }
};

struct VirtualMachine
{
    uint8_t unk00[0x80];
    ErrorLogger* errorLogger;
    uint8_t unk88[0xbd58 - 0x88];
    BSSpinLock stackLock;
    uint8_t unkbd60[8];
    StackTable stacks;

    void CleanUpStack(Stack* stack);
};

// Drops a finished stack from the table of live stacks, warning when it is not there.
void VirtualMachine::CleanUpStack(Stack* stack)
{
    if (stack)
    {
        SpinLockScope scope = { &stackLock };
        BSSpinLock_Lock(scope.lock, 0);
        uint32_t stackID = stack->stackID;
        uint32_t key = stackID;
        StackPointer ktemp = { 0 };
        if (!stacks.Remove(key, ktemp) || !ktemp.object)
        {
            SavedContext saved = { etMemContextS };
            etMemContextS = 0x12;
            char swarningString[1024];
            FormatTextBuffer(swarningString, sizeof(swarningString), "warning: stack id %u has already been cleaned up - ignoring cleanup request", stackID);
            ErrorLogger* logger = errorLogger;
            ErrorMessage message;
            BSScript_ICachedErrorMessage_ctor(&message);
            message.vtable = BSScript_Internal_CachedErrorMessageImpl_char_vftable_2;
            message.text = swarningString;
            BSFixedString_ctor(&message.message);
            logger->PostCachedError(&message, 1);
            BSFixedString_dtor(&message.message);
            BSScript_ICachedErrorMessage_dtor(&message);
            etMemContextS = saved.value;
        }
        ktemp.Release();
        if (scope.lock)
            scope.Unlock();
    }
}
}   // namespace ns_BSScript_Internal_VirtualMachine_CleanUpStack

// @f4 0x142742800  bsscript/BSScriptInternalVirtualMachine.cpp:6066
namespace ns_BSScript_Internal_VirtualMachine_CleanUpScriptList {
// A small array that keeps its single element in the data field until it grows.
struct TaggedArray
{
    unsigned int m_size;      // 0x00
    unsigned int m_capacity;  // 0x04
    union
    {
        void* m_data;         // 0x08, heap block while m_size > 1
        void* m_inline;       // 0x08, the one inline element otherwise
    };

    void* At(unsigned int index)
    {
        void** items = m_size > 1 ? (void**)m_data : &m_inline;
        return items[index];
    }
};

extern "C" void BSScript_Object_ClearRefVariables(void* item);
extern "C" void BSTSmallSharedArray_BSScript_Internal_AttachedScript_Clear(TaggedArray* items);

// Releases every tagged object the array holds, then frees the array itself.
void BSScript_Internal_VirtualMachine_CleanUpScriptList(void* unused, TaggedArray* akList)
{
    for (unsigned int i = 0; i < akList->m_size; ++i)
    {
        unsigned long long item = (unsigned long long)akList->At(i) & ~1ULL;
        if (item)
            BSScript_Object_ClearRefVariables((void*)item);
    }
    BSTSmallSharedArray_BSScript_Internal_AttachedScript_Clear(akList);
}
}   // namespace ns_BSScript_Internal_VirtualMachine_CleanUpScriptList

// @f4 0x142746380  bsscript/BSScriptInternalVirtualMachine.cpp:6936
namespace ns_BSScript_Internal_VirtualMachine_SaveStructTable {
void BSFixedString_ctor(FixedString* self) throw();
void BSFixedString_dtor(FixedString* self) throw();
void BSScript_ICachedErrorMessage_dtor(void* self) throw();

namespace BSScript {

class __declspec(novtable) ErrorMessageBase_BSScript_ICachedErrorMessage_ctor
{
public:
    ErrorMessageBase_BSScript_ICachedErrorMessage_ctor() throw();
    virtual void Dummy0() = 0;
    virtual void Dummy1() = 0;
};

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ErrorMessageBase_BSScript_ICachedErrorMessage_ctor
{
public:
    CachedErrorMessageImpl(T v) throw() : value(v) { BSFixedString_ctor(&text); }
    virtual void Dummy0() {}
    virtual void Dummy1() {}
    T value;
    FixedString text;
};

template class CachedErrorMessageImpl<const char*>;

}

// Save-game buffer written through a cursor.
struct SaveBuffer
{
    char pad00[0x10];
    char* cursor;               // 0x10
};

class SaveStorage
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual int Write(uint32_t size, const void* data);

    char pad08[8];
    SaveBuffer* buffer;   // 0x10
    bool buffered;                  // 0x18
};

int BSStorage_PrepareStreamBuffer(SaveStorage* storage, uint32_t size);   // reserve buffer space

inline int WriteValue(SaveStorage* storage, const uint32_t& value)
{
    int result;
    if (storage->buffered && storage->buffer) {
        result = BSStorage_PrepareStreamBuffer(storage, sizeof(value));
        if (result == 0) {
            SaveBuffer* buffer = storage->buffer;
            *reinterpret_cast<uint32_t*>(buffer->cursor) = value;
            buffer->cursor += sizeof(value);
        }
    } else {
        result = storage->Write(sizeof(value), &value);
    }
    return result;
}

class VirtualMachine;
struct StructType;

struct StructSaver
{
    int BSScriptInternalVirtualMachine_lambda_7f79f4e6_operator_call(StructType* const* type);

    VirtualMachine* vm;
    bool* success;
    SaveStorage* storage;
};

class VirtualMachine
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk60();
    virtual void LogError(const void* message, int severity);

    bool BSScript_Internal_VirtualMachine_SaveStructTable(SaveStorage* storage);

    StructType* const* beginTypes() const { return typeCount == 0 ? 0 : types; }
    StructType* const* endTypes() const { return typeCount == 0 ? 0 : types + typeCount; }

    char pad0008[0xbe68 - 0x08];
    StructType** types;       // 0xbe68
    uint32_t typeCapacity;              // 0xbe70
    uint32_t pad0be74;
    uint32_t typeCount;                 // 0xbe78
    char pad0be7c[0xbff0 - 0xbe7c];
    uint32_t structCount;               // 0xbff0
};

bool VirtualMachine::BSScript_Internal_VirtualMachine_SaveStructTable(SaveStorage* storage)
{
    uint32_t count = structCount;
    bool bsaveSucceeded = WriteValue(storage, count) == 0;
    if (bsaveSucceeded) {
        StructSaver saver = { this, &bsaveSucceeded, storage };
        StructType* const* it = beginTypes();
        StructType* const* last = endTypes();
        for (; it != last; ++it) {
            if (saver.BSScriptInternalVirtualMachine_lambda_7f79f4e6_operator_call(it) != 1)
                break;
        }
    }
    if (!bsaveSucceeded) {
        Internal::CachedErrorMessageImpl<const char*> msg("Unable to write struct table to save game");
        LogError(&msg, 2);
        BSFixedString_dtor(&msg.text);
        BSScript_ICachedErrorMessage_dtor(&msg);
    }
    return bsaveSucceeded;
}

}
}   // namespace ns_BSScript_Internal_VirtualMachine_SaveStructTable

// @f4 0x142748860  bsscript/BSScriptInternalVirtualMachine.cpp:7481
namespace ns_BSScript_Internal_VirtualMachine_SaveArrays {
extern "C" {
extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;
}

struct BSFixedString {
    void* data;
    ~BSFixedString();
};

extern "C" BSFixedString* BSFixedString_ctor(BSFixedString* str);
extern "C" void BSScript_ICachedErrorMessage_ctor(void* message);
extern "C" void BSScript_ICachedErrorMessage_dtor(void* message);
extern "C" int BSScript_Internal_WriteArraysFunctor_operator_call(void* context, void* element);

struct IVirtualMachine {
    virtual void slot00() = 0;
    virtual void slot01() = 0;
    virtual void slot02() = 0;
    virtual void slot03() = 0;
    virtual void slot04() = 0;
    virtual void slot05() = 0;
    virtual void slot06() = 0;
    virtual void slot07() = 0;
    virtual void slot08() = 0;
    virtual void slot09() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void slot12() = 0;
    virtual void slot13() = 0;
    virtual void slot14() = 0;
    virtual void slot15() = 0;
    virtual void slot16() = 0;
    virtual void slot17() = 0;
    virtual void slot18() = 0;
    virtual void slot19() = 0;
    virtual void slot20() = 0;
    virtual void slot21() = 0;
    virtual void slot22() = 0;
    virtual void slot23() = 0;
    virtual void slot24() = 0;
    virtual void slot25() = 0;
    virtual void slot26() = 0;
    virtual void slot27() = 0;
    virtual void slot28() = 0;
    virtual void slot29() = 0;
    virtual void slot30() = 0;
    virtual void slot31() = 0;
    virtual void slot32() = 0;
    virtual void slot33() = 0;
    virtual void slot34() = 0;
    virtual void slot35() = 0;
    virtual void slot36() = 0;
    virtual void slot37() = 0;
    virtual void slot38() = 0;
    virtual void slot39() = 0;
    virtual void slot40() = 0;
    virtual void slot41() = 0;
    virtual void slot42() = 0;
    virtual void slot43() = 0;
    virtual void slot44() = 0;
    virtual void slot45() = 0;
    virtual void slot46() = 0;
    virtual void slot47() = 0;
    virtual void slot48() = 0;
    virtual void slot49() = 0;
    virtual void slot50() = 0;
    virtual void slot51() = 0;
    virtual void slot52() = 0;
    virtual void slot53() = 0;
    virtual void slot54() = 0;
    virtual void slot55() = 0;
    virtual void slot56() = 0;
    virtual void slot57() = 0;
    virtual void slot58() = 0;
    virtual void slot59() = 0;
    virtual void slot60() = 0;
    virtual void postError(void* message, int severity) = 0;
};

struct PendingArrays {
    void** data;
    char pad[0xbea0 - 0xbe98];
    uint32_t count;

    void** begin() const { void** p = nullptr; if (count) p = data; return p; }
    void** end() const { void** p = nullptr; if (count) p = data + count; return p; }
};

struct VirtualMachine {
    char pad0[0x18];
    void* context;
    char pad1[0xbe90 - 0x20];
    PendingArrays pending;
    bool SaveArrays(void* akStorage);
};

struct WriteContext {
    void* first;
    void* second;
    void* vm;
    bool success;
};

bool VirtualMachine::SaveArrays(void* akStorage) {
    WriteContext kwriteFunctor;
    uintptr_t p = this ? reinterpret_cast<uintptr_t>(&context) : 0;
    kwriteFunctor.second = reinterpret_cast<void*>(p);
    uint32_t count = pending.count;
    kwriteFunctor.first = akStorage;
    kwriteFunctor.vm = this;
    kwriteFunctor.success = true;

    void** it = pending.begin();
    void** end = pending.end();
    if (it != end) {
        do {
            if (BSScript_Internal_WriteArraysFunctor_operator_call(&kwriteFunctor, it) != 1)
                break;
            ++it;
        } while (it != end);

        bool result = kwriteFunctor.success;
        if (!result) {
            BSScript_ICachedErrorMessage_ctor(&kwriteFunctor);
            kwriteFunctor.first = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
            BSFixedString* text = reinterpret_cast<BSFixedString*>(&kwriteFunctor.vm);
            kwriteFunctor.second = const_cast<char*>("Unable to write arrays to save game");
            BSFixedString_ctor(text);
            reinterpret_cast<IVirtualMachine*>(this)->postError(&kwriteFunctor, 2);
            text->~BSFixedString();
            BSScript_ICachedErrorMessage_dtor(&kwriteFunctor);
        }
        return result;
    }
    return true;
}
}   // namespace ns_BSScript_Internal_VirtualMachine_SaveArrays

// @f4 0x142749700  bsscript/BSScriptInternalVirtualMachine.cpp:7645
namespace ns_BSScript_Internal_VirtualMachine_SaveFuncMsgQueue {
struct BSStorage
{
    virtual void vf0();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual void Read();
    virtual int Write(int, void*);
};

struct StreamBuffer
{
    uint8_t pad0[0x10];
    uint32_t* pWrite;
};

struct StorageFields
{
    uint8_t pad0[0x10];
    StreamBuffer* pStreamBuffer;
    uint8_t bUseStreamBuffer;
};

struct VirtualMachineFields
{
    uint8_t pad0[0x18];
    uint8_t saveLoadInterface;
    uint8_t pad19[0x8247];
    uint8_t kFuncMsgQueue;
    uint8_t pad8261[0x27];
    uint8_t kOverflowFuncMsgArray;
    uint8_t pad8289[0x2f];
    uint32_t uiWaitingFunctionMessages;
};

struct VirtualMachine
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
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61(void*, int);

    bool SaveFuncMsgQueue(BSStorage& akStorage);
};

struct WriteFunctor
{
    void* pStorage;
    void* pInterface;
    union
    {
        bool bSuccess;
        BSFixedString kText;
    };
};

extern unsigned char BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
extern unsigned char str_Failed_to_write_function_call_return_mes[];

int BSStorage_PrepareStreamBuffer(BSStorage*, uint64_t) throw();
void* BSFixedString_ctor(void*);
void BSFixedString_dtor(void*) throw();
void BSScript_ICachedErrorMessage_ctor(void*) throw();
void BSScript_ICachedErrorMessage_dtor(void*) throw();
void BSTArray_ForEach_WriteFunctionMsgFunctor(void*, void*) throw();
void BSTCommonLLMessageQueue_ForEach_WriteFunctionMsgFunctor(void*, void*) throw();

bool VirtualMachine::SaveFuncMsgQueue(BSStorage& akStorage)
{
    VirtualMachineFields* fields = reinterpret_cast<VirtualMachineFields*>(this);
    StorageFields* storage = reinterpret_cast<StorageFields*>(&akStorage);
    uint32_t count = fields->uiWaitingFunctionMessages;
    WriteFunctor kwriteFunctor;
    int result;

    if (storage->bUseStreamBuffer != 0 && storage->pStreamBuffer != 0)
    {
        result = BSStorage_PrepareStreamBuffer(&akStorage, 4);
        if (result == 0)
        {
            StreamBuffer* buffer = (&storage->pStreamBuffer)[0];
            *buffer->pWrite = count;
            ++buffer->pWrite;
        }
    }
    else
    {
        result = akStorage.Write(4, &count);
    }

    bool bSuccess = result == 0;
    if (bSuccess)
    {
        kwriteFunctor.pStorage = &akStorage;
        kwriteFunctor.bSuccess = true;
        kwriteFunctor.pInterface = &fields->saveLoadInterface;
        BSTCommonLLMessageQueue_ForEach_WriteFunctionMsgFunctor(&fields->kFuncMsgQueue, &kwriteFunctor);
        BSTArray_ForEach_WriteFunctionMsgFunctor(&fields->kOverflowFuncMsgArray, &kwriteFunctor);
        bSuccess = kwriteFunctor.bSuccess;
        if (!bSuccess)
        {
            BSScript_ICachedErrorMessage_ctor(&kwriteFunctor);
            kwriteFunctor.pStorage = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
            kwriteFunctor.pInterface = str_Failed_to_write_function_call_return_mes;
            BSFixedString_ctor(&kwriteFunctor.kText);
            vf61(&kwriteFunctor, 2);
            BSFixedString_dtor(&kwriteFunctor.kText);
            BSScript_ICachedErrorMessage_dtor(&kwriteFunctor);
        }
    }
    return bSuccess;
}
}   // namespace ns_BSScript_Internal_VirtualMachine_SaveFuncMsgQueue

// @f4 0x142749ac0  bsscript/BSScriptInternalVirtualMachine.cpp:7698
namespace ns_BSScript_Internal_VirtualMachine_SaveQueuedUnbindArray {
struct StreamBuffer
{
    uint8_t pad0[0x10];
    int* cur; // +0x10
};

struct Entry
{
    void* obj; // +0x0
    uint32_t value; // +0x8
};

struct BSStorage
{
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual int s5(int size, void* dst);
    uint8_t pad8[0x8];
    StreamBuffer* upStreamBuffer; // +0x10
    unsigned char UseStreamBuffer; // +0x18
};

struct SaveLoad
{
    virtual void l0();
    virtual void l1();
    virtual void l2();
    virtual void l3();
    virtual void l4();
    virtual void l5();
    virtual void l6();
    virtual void l7();
    virtual void* l8(void* entry);
};

struct IVirtualMachine
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v45();
    virtual void v44();

    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61(void* message, int severity);
    uint8_t pad18[0x10];
};

struct VirtualMachine : IVirtualMachine, SaveLoad
{
    uint8_t pad20[0xbf78];
    Entry* entries; // +0xbf98
    uint8_t padbfa0[0x8];
    uint32_t count; // +0xbfa8
    bool SaveQueuedUnbindArray(BSStorage& storage);
};

struct StackObj20
{
    void* vptr; // +0x0
    const char* text; // +0x8
};

struct StackObj30
{
    void* data[2];
};

extern unsigned char BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
extern "C" int BSStorage_PrepareStreamBuffer(void*, unsigned __int64);
void BSScript_ICachedErrorMessage_ctor(void*) throw();
void BSFixedString_ctor(void*);
void BSFixedString_dtor(void*);
void BSScript_ICachedErrorMessage_dtor(void*);

static inline bool WriteInt(BSStorage* storage, int& value)
{
    int err;
    if (storage->UseStreamBuffer == 0 || storage->upStreamBuffer == 0)
    {
        err = storage->s5(4, &value);
    }
    else
    {
        err = BSStorage_PrepareStreamBuffer(storage, 4);
        if (err == 0)
        {
            StreamBuffer* buf = storage->upStreamBuffer;
            buf->cur[0] = value;
            (&buf->cur)[0] = (int*)((uint8_t*)buf->cur + 4);
        }
    }
    return err == 0;
}

static inline bool WritePtr(BSStorage* storage, void*& p)
{
    int err;
    if (storage->UseStreamBuffer == 0 || storage->upStreamBuffer == 0)
    {
        err = storage->s5(8, &p);
    }
    else
    {
        err = BSStorage_PrepareStreamBuffer(storage, 8);
        if (err == 0)
        {
            StreamBuffer* buf = storage->upStreamBuffer;
            *(void**)buf->cur = p;
            buf->cur = (int*)((uint8_t*)buf->cur + 8);
        }
    }
    return err == 0;
}

static inline bool WriteField(VirtualMachine* vm, BSStorage* storage, unsigned int i, int& value)
{
    value = *(int*)((uint8_t*)vm->entries + (((unsigned __int64)i) << 4) + 8);
    return WriteInt(storage, value);
}

static __forceinline bool DoSave(VirtualMachine* vm, BSStorage* storage)
{
    int value = (int)vm->count;
    bool ok = WriteInt(storage, value);
    for (unsigned int i = 0; i < vm->count; i++)
    {
        if (!ok)
            break;
        void* entryObj = *(void**)((uint8_t*)vm->entries + (((unsigned __int64)i) << 4));
        void* p = vm->l8(entryObj);
        ok = WritePtr(storage, p) && WriteField(vm, storage, i, value);
    }
    if (!ok)
    {
        StackObj20 message;
        StackObj30 fixedString;
        BSScript_ICachedErrorMessage_ctor(&message);
        message.vptr = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        message.text = "Failed to write queued unbind array to save game";
        BSFixedString_ctor(&fixedString);
        vm->v61(&message, 2);
        BSFixedString_dtor(&fixedString);
        BSScript_ICachedErrorMessage_dtor(&message);
    }
    return ok;
}

bool VirtualMachine::SaveQueuedUnbindArray(BSStorage& akStorage)
{
    return DoSave(this, &akStorage);
}
}   // namespace ns_BSScript_Internal_VirtualMachine_SaveQueuedUnbindArray

// @f4 0x142749f90  bsscript/BSScriptInternalVirtualMachine.cpp:7739
namespace ns_BSScript_Internal_VirtualMachine_SavePendingLatentReturns {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

namespace BSStorageDefs
{
// src: PC_PDB_2019 (BSStorageDefs::ErrorCode; 0 is success)
enum ErrorCode
{
    kSuccess = 0
};

// src: reasoned layout (the stream buffer's write position at +0x10)
struct StreamBuffer
{
    void* pBuffer;              // 0x00
    unsigned __int64 uiSize;    // 0x08
    unsigned char* pCurrent;    // 0x10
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
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiNumBytes, const unsigned char* apBytes);

    // Writes one value, straight into the stream buffer when there is one (by value: the map names Write<unsigned int>(unsigned int) 0x1404447e0).
    template <class T>
    BSStorageDefs::ErrorCode Write(T aValue)
    {
        BSStorageDefs::ErrorCode eResult;
        if (UseStreamBuffer && upStreamBuffer) {
            eResult = PrepareStreamBuffer(sizeof(T));
            if (eResult == BSStorageDefs::kSuccess) {
                BSStorageDefs::StreamBuffer* pStream = upStreamBuffer;
                *reinterpret_cast<T*>(pStream->pCurrent) = aValue;
                pStream->pCurrent += sizeof(T);
            }
        } else {
            eResult = Write(sizeof(T), reinterpret_cast<const unsigned char*>(&aValue));
        }
        return eResult;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiNumBytes);   // 0x140466520

public:
    unsigned int uiRefCount;                        // 0x08 (BSIntrusiveRefCounted)
    BSStorageDefs::StreamBuffer* upStreamBuffer;    // 0x10 (std::unique_ptr<BSStorageDefs::StreamBuffer>)
    bool UseStreamBuffer;                           // 0x18
};


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<const T> const_iterator;
    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Calls the functor on every element until it says stop.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = arFunctor(*it);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }
};

namespace BSScript
{
namespace Internal
{
// src: PC_PDB_2019 (BSScript::Internal::VirtualMachine; only the pending latent returns are used here)
class VirtualMachine
{
public:
    struct PendingLatentReturn;

    bool SavePendingLatentReturns(BSStorage& arStorage) const;

    unsigned char unk0000[0xbdd0];   // 0x0000-0xbdcf, not used here
    BSTArray<std::unique_ptr<PendingLatentReturn> > PendingLatentReturns;   // 0xbdd0
};
}
}

// src: PC_PDB_2019 (<lambda_7749ac3992c77a9bda53d67a638dc77c>, BSScriptInternalVirtualMachine.cpp: saves one pending latent
// return; its operator() is 0x14274e100)
struct lambda_7749ac3992c77a9bda53d67a638dc77c
{
    bool& bSuccess;                                       // 0x00
    BSStorage& arStorage;                                 // 0x08
    const BSScript::Internal::VirtualMachine* pThis;      // 0x10

    BSContainer::ForEachResult operator()(const std::unique_ptr<BSScript::Internal::VirtualMachine::PendingLatentReturn>& arpReturn) const;
};

// src: PC_PDB_2019 0x142749f90
bool BSScript::Internal::VirtualMachine::SavePendingLatentReturns(BSStorage& arStorage) const
{
    unsigned int retVal = 0;
    for (BSTArray<std::unique_ptr<PendingLatentReturn> >::const_iterator it = PendingLatentReturns.begin(), itEnd = PendingLatentReturns.end(); it != itEnd; ++it)
    {
        if (*it)
            ++retVal;
    }

    bool bSuccess = arStorage.Write(retVal) == BSStorageDefs::kSuccess;
    if (bSuccess && retVal)
    {
        const lambda_7749ac3992c77a9bda53d67a638dc77c kSave = { bSuccess, arStorage, this };
        PendingLatentReturns.ForEach(kSave);
    }
    return bSuccess;
}
}   // namespace ns_BSScript_Internal_VirtualMachine_SavePendingLatentReturns

// @f4 0x14274b420  bsscript/BSScriptInternalVirtualMachine.cpp:660
namespace ns_BSScriptInternalVirtualMachine_lambda_94a0b9b0_operator_call {
extern char str_Failed_to_write_array_table_entry_for_ar[];
int __stdcall FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
void BSFixedString_operator_shl(void*, const char*);

void BSScriptInternalVirtualMachine_lambda_94a0b9b0_operator_call(void* apArg1, void* arsError)
{
    void* v1 = *(void**)apArg1;
    void* v2 = *(void**)v1;
    char serrorText[1024];
    FormatTextBuffer(serrorText, sizeof(serrorText), str_Failed_to_write_array_table_entry_for_ar, v2);
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptInternalVirtualMachine_lambda_94a0b9b0_operator_call

// @f4 0x14274bcc0  bsscript/BSScriptInternalVirtualMachine.cpp:1509
namespace ns_BSScript_Internal_VMProcess {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSScript_Internal_CodeTasklet_Process();

void BSScript_Internal_VMProcess(void)
{
    BSScript_Internal_CodeTasklet_Process();
    return;
}
}   // namespace ns_BSScript_Internal_VMProcess

// @f4 0x14274bd30  bsscript/BSScriptInternalVirtualMachine.cpp:2038
namespace ns_BSScriptInternalVirtualMachine_lambda_c6b68e8a_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct ObjectTypeInfo;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x18];
    Object3* m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object4
{
    Object5* m0; // +0x0
    void* m8; // +0x8
};

struct Object5
{
    void* m0; // +0x0
};

struct ObjectTypeInfo
{
    virtual void* vf0(int);
    int uiRefCount; // +0x8
    uint8_t padc[0x4];
    void* sName; // +0x10
};


void* BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_Reserve(void*, void*, Object*);
void* BSFixedString_ctor_2(void*, void*);

int BSScriptInternalVirtualMachine_lambda_c6b68e8a_operator_call(Object4* apArg1, void* asName, Object* apType)
{
    if (apType->m0 != 0)
    {
        ObjectTypeInfo* value2 = 0;
        if (apType->m0->m18 != 0)
        {
            void* value = apType->m0->m18;
            _InterlockedIncrement((long*)&apType->m0->m18->m8);
            value2 = (ObjectTypeInfo*)value;
        }
        if (value2->sName == apArg1->m0->m0)
        {
            void* result = BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_Reserve(apArg1->m8, asName, apType);
            if (result != 0)
            {
                BSFixedString_ctor_2(result, asName);
            }
        }
        if (_InterlockedDecrement((long*)&value2->uiRefCount) == 0)
        {
            value2->vf0(1);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSScriptInternalVirtualMachine_lambda_c6b68e8a_operator_call

// @f4 0x14274bdd0  bsscript/BSScriptInternalVirtualMachine.cpp:2499
namespace ns_BSScriptInternalVirtualMachine_lambda_51394d9e_operator_call {
class ObjectBindPolicy {
public:
    virtual void Unk00();
    virtual void Run();  // slot 1
};
struct Owner {
    char pad00[0x98];
    ObjectBindPolicy* target;  // 98
};

// Calls slot 1 of the owner's target (+0x98) and answers 1.
uint32_t BSScriptInternalVirtualMachine_lambda_51394d9e_operator_call(Owner** holder)
{
    (*holder)->target->Run();
    return BSContainer::Continue;
}
}   // namespace ns_BSScriptInternalVirtualMachine_lambda_51394d9e_operator_call

// @f4 0x14274be20  bsscript/BSScriptInternalVirtualMachine.cpp:2891
namespace ns_BSScriptInternalVirtualMachine_lambda_9605dbb6_operator_call {

struct HandlePolicy;
struct HandlePolicyOperations
{
    std::aligned_storage<0x78, 8>::type baseOperations;
    void (*describeHandle)(HandlePolicy* policy, uint64_t handle, FixedString* description);
};

struct HandlePolicy
{
    const HandlePolicyOperations* operations;
};

struct ScriptRuntime
{
    std::aligned_storage<0x90, 8>::type runtimeState;
    HandlePolicy* handlePolicy;
};

struct Substitution
{
    ScriptRuntime* runtime;
    const uint64_t* replacementHandle;
    const uint64_t* originalHandle;
    const FixedString* scriptName;
};

struct FormatBuffer
{
    char inlineText[1024];
    char* text;
    uint16_t size;
    uint16_t flags;

    FormatBuffer() : text(0), size(0), flags(0) {}
    void Unlink() { text = 0; }
};

extern const char str_Object_0x_016I64X_missing_from_save_game[];
extern const char str_empty[];

void BSFixedString_ctor(FixedString* string);
void BSFixedString_dtor(FixedString* string);
void BSFixedString_operator_shl(FixedString* string, const char* text);
const char* BSFixedString_QString(const FixedString* string);
void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(FormatBuffer* output, const char* format, ...);

void BSScriptInternalVirtualMachine_lambda_9605dbb6_operator_call(const Substitution* substitution, FixedString* arsError)
{
    FixedString replacementDescription;
    BSFixedString_ctor(&replacementDescription);

    HandlePolicy* policy = substitution->runtime->handlePolicy;
    policy->operations->describeHandle(policy, *substitution->replacementHandle, &replacementDescription);

    FormatBuffer sbuffer;
    const char* description = BSFixedString_QString(&replacementDescription);
    const char* scriptName = BSFixedString_QString(substitution->scriptName);
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&sbuffer, str_Object_0x_016I64X_missing_from_save_game,
                  *substitution->originalHandle, scriptName, description);

    const char* text = sbuffer.text;
    BSFixedString_operator_shl(arsError, text ? text : str_empty);
    sbuffer.Unlink();
    BSFixedString_dtor(&replacementDescription);
}
}   // namespace ns_BSScriptInternalVirtualMachine_lambda_9605dbb6_operator_call

// @f4 0x14274bf20  bsscript/BSScriptInternalVirtualMachine.cpp:3124
namespace ns_BSScriptInternalVirtualMachine_lambda_199e09d3_operator_call {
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
void BSScriptInternalVirtualMachine_lambda_199e09d3_operator_call(const char** a_prefix, BSFixedString* arMessage)
{
    FormatBuffer buffer;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buffer, "%sObject Variables:", *a_prefix);
    *arMessage = buffer.result ? buffer.result : "";
}
}   // namespace ns_BSScriptInternalVirtualMachine_lambda_199e09d3_operator_call

// @f4 0x14274bfa0  bsscript/BSScriptInternalVirtualMachine.cpp:3132
namespace ns_BSScriptInternalVirtualMachine_lambda_53908e77_operator_call {
// src: PC_PDB_2019 0x14274bfa0
// Body of the attached-script visitor lambda: logs every script variable that points at the object.

class ErrorLogger;

class Object
{
public:
    void DumpVarsPointingAtObjToLog(const char* apObjectName, uint64_t aHandle, ErrorLogger& arLog) const;
};

// Holds either one inline entry or a pointer to the entries; the low bit of an entry is a flag.
struct AttachedScriptList
{
    uint32_t uiSize;
    union
    {
        uintptr_t* pEntries;
        uintptr_t inlineEntry;
    };

    const uintptr_t* GetEntries() const { return uiSize > 1 ? pEntries : &inlineEntry; }
};

struct VirtualMachine
{
    char pad00[0x80];
    ErrorLogger* pErrorLogger;
};

struct ObjectName
{
    char pad00[0x40];
    const char* pName;

    const char* CStr() const { return pName ? pName : ""; }
};

struct DumpVarsVisitor
{
    uint64_t handle;
    VirtualMachine* pVM;
    ObjectName* pObjectName;

    uint32_t BSScriptInternalVirtualMachine_lambda_53908e77_operator_call(uint64_t, AttachedScriptList& aScriptList) const;
};

uint32_t DumpVarsVisitor::BSScriptInternalVirtualMachine_lambda_53908e77_operator_call(uint64_t, AttachedScriptList& aScriptList) const
{
    uint64_t objectHandle = handle;
    VirtualMachine* vm = pVM;
    ObjectName* objectName = pObjectName;
    const uintptr_t* entries = aScriptList.GetEntries();
    for (uint32_t i = 0; i < aScriptList.uiSize; ++i)
    {
        Object* script = (Object*)(entries[i] & ~(uintptr_t)1);
        if (script)
        {
            script->DumpVarsPointingAtObjToLog(objectName->CStr(), objectHandle, *vm->pErrorLogger);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSScriptInternalVirtualMachine_lambda_53908e77_operator_call

// @f4 0x14274c060  bsscript/BSScriptInternalVirtualMachine.cpp:3147
namespace ns_BSScriptInternalVirtualMachine_lambda_a26ac5fa_operator_call {
extern const char str_empty[];

struct Info {
	char pad[0x40];
	const char* name;
};

struct Owner {
	char pad[0x80];
	void* value;
};

struct Visitor {
	void* first;
	Owner* owner;
	Info* info;
};

void BSScript_Object_DumpVarsPointingAtObjToLog(void* obj, const char* name, void* a, void* b);

struct Target {
	int BSScriptInternalVirtualMachine_lambda_a26ac5fa_operator_call(void** obj);
};

int Target::BSScriptInternalVirtualMachine_lambda_a26ac5fa_operator_call(void** aspScript)
{
	Visitor* self = (Visitor*)this;
	void* p = *aspScript;
	if (p) {
		const char* name = self->info->name;
		if (!name)
			name = str_empty;
		BSScript_Object_DumpVarsPointingAtObjToLog(p, name, self->first, self->owner->value);
	}
	return BSContainer::Continue;
}
}   // namespace ns_BSScriptInternalVirtualMachine_lambda_a26ac5fa_operator_call

// @f4 0x14274c0c0  bsscript/BSScriptInternalVirtualMachine.cpp:3158
namespace ns_BSScriptInternalVirtualMachine_lambda_60beb8b8_operator_call {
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
void BSScriptInternalVirtualMachine_lambda_60beb8b8_operator_call(const char** a_prefix, BSFixedString* arMessage)
{
    FormatBuffer buffer;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buffer, "%sStack Variables:", *a_prefix);
    *arMessage = buffer.result ? buffer.result : "";
}
}   // namespace ns_BSScriptInternalVirtualMachine_lambda_60beb8b8_operator_call

// @f4 0x14274c140  bsscript/BSScriptInternalVirtualMachine.cpp:3166
namespace ns_BSScriptInternalVirtualMachine_lambda_2fa2c789_operator_call {
namespace BSScript
{
    class Object;
}

struct ScriptOwner
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    const char* name;
};

struct ScriptContext
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    void* handler;
};

void BSScript_Stack_DumpVarsPointingAtObjToLog(BSScript::Object* object, const char* name, void* source, void* handler);

// Visits one bound script object and hands it to the script-side callback.
struct ScriptObjectVisitor
{
    void* source;
    ScriptContext* context;
    ScriptOwner* owner;

    uint32_t BSScriptInternalVirtualMachine_lambda_2fa2c789_operator_call(const void* key, BSScript::Object* const& object);
};

uint32_t ScriptObjectVisitor::BSScriptInternalVirtualMachine_lambda_2fa2c789_operator_call(const void* key, BSScript::Object* const& aspStack)
{
    if (aspStack)
        BSScript_Stack_DumpVarsPointingAtObjToLog(aspStack, owner->name ? owner->name : "", source, context->handler);
    return BSContainer::Continue;
}
}   // namespace ns_BSScriptInternalVirtualMachine_lambda_2fa2c789_operator_call

// @f4 0x14274c1b0  bsscript/BSScriptInternalVirtualMachine.cpp:3134
namespace ns_BSScriptInternalVirtualMachine_lambda_b22c91e9_operator_call {
struct Inner { char pad[0x80]; void* v80; };
struct Mid { char pad[0x40]; const char* name; };
extern const char str_empty[];
void BSScript_Object_DumpVarsPointingAtObjToLog(void* a, const char* name, void* b, void* c);

struct Ctx {
    void* first;
    Inner* inner;
    Mid* mid;
};

int BSScriptInternalVirtualMachine_lambda_b22c91e9_operator_call(Ctx* self, uint64_t* aspScript)
{
    void* obj = (void*)(*aspScript & ~1ULL);
    if (obj) {
        const char* name = self->mid->name;
        BSScript_Object_DumpVarsPointingAtObjToLog(obj, name ? name : str_empty, self->first, self->inner->v80);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSScriptInternalVirtualMachine_lambda_b22c91e9_operator_call

// @f4 0x14274c210  bsscript/BSScriptInternalVirtualMachine.cpp:3194
namespace ns_BSScriptInternalVirtualMachine_lambda_727d175a_operator_call {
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
void BSScriptInternalVirtualMachine_lambda_727d175a_operator_call(const char** a_prefix, BSFixedString* arMessage)
{
    FormatBuffer buffer;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buffer, "%sRemote Events:", *a_prefix);
    *arMessage = buffer.result ? buffer.result : "";
}
}   // namespace ns_BSScriptInternalVirtualMachine_lambda_727d175a_operator_call

// @f4 0x14274c2a0  bsscript/BSScriptInternalVirtualMachine.cpp:3202
namespace ns_BSScriptInternalVirtualMachine_lambda_ec1c822c_operator_call {
extern char str_empty[];
struct Info {
    char pad00[0x40];
    const char* name;  // 40
};
struct Context {
    void* a;                // 00
    void* b;                // 08
    void* c;                // 10
    Info* info;   // 18
};
void BSScript_Internal_EventRelay_DumpEventsSentToObj(void* target, const char* name, void* value, void* a, void* b, void* c);

// Passes the context's parts to BSScript_Internal_EventRelay_DumpEventsSentToObj for the target (when there is one); always continues (1).
uint32_t BSScriptInternalVirtualMachine_lambda_ec1c822c_operator_call(Context* context, void* aSource, void** aspRelay)
{
    if (*aspRelay) {
        const char* name = context->info->name;
        BSScript_Internal_EventRelay_DumpEventsSentToObj(*aspRelay, name ? name : str_empty, aSource, context->a, context->b, context->c);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSScriptInternalVirtualMachine_lambda_ec1c822c_operator_call

// @f4 0x14274c310  bsscript/BSScriptInternalVirtualMachine.cpp:3321
namespace ns_BSScriptInternalVirtualMachine_lambda_2f92f184_operator_call {
struct Target;

// A handle whose low bit is a tag.
struct TaggedHandle
{
    uintptr_t raw;
};

struct Visitor
{
    void BSScriptInternalVirtualMachine_lambda_2f92f184_operator_call(const TaggedHandle& handle);

    std::function<void(Target*)>* callback; // 0x00
};

// Calls the callback with the handle's pointer, tag bit cleared.
void Visitor::BSScriptInternalVirtualMachine_lambda_2f92f184_operator_call(const TaggedHandle& aAttachedScript)
{
    (*callback)(reinterpret_cast<Target*>(aAttachedScript.raw & ~static_cast<uintptr_t>(1)));
}
}   // namespace ns_BSScriptInternalVirtualMachine_lambda_2f92f184_operator_call

// @f4 0x14274c370  bsscript/BSScriptInternalVirtualMachine.cpp:3511
namespace ns_BSScriptInternalVirtualMachine_lambda_5b5da570_operator_call {
// BSScriptInternalVirtualMachine_lambda_5b5da570_operator_call: formats a name from two parts into a 1 KB stack string and
// assigns the result (or an empty string) to a BSFixedString.

class BSFixedString
{
public:
	BSFixedString& operator=(const char* a_string);

	void* data;
};

struct FormatBuffer
{
	FormatBuffer() : text(0), length(0) {}

	char buffer[0x400];
	char* text;
	uint32_t length;
};

extern "C" const char str_Property_s_on_object_s_is_an_auto_proper[];
extern "C" const char str_empty[];

const char* BSFixedString_QString(void* name);
void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(FormatBuffer* out, const char* format, ...);

struct NameOwner
{
	uint8_t pad00[0x10];
	uint8_t name[8];
};

struct NamePair
{
	const char* prefix;
	NameOwner** owner;
};

void BSScriptInternalVirtualMachine_lambda_5b5da570_operator_call(NamePair* pair, BSFixedString* arError)
{
	FormatBuffer buffer;
	BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buffer, str_Property_s_on_object_s_is_an_auto_proper, pair->prefix, BSFixedString_QString((*pair->owner)->name));
	*arError = buffer.text ? buffer.text : str_empty;
}
}   // namespace ns_BSScriptInternalVirtualMachine_lambda_5b5da570_operator_call

// @f4 0x14274c400  bsscript/BSScriptInternalVirtualMachine.cpp:3539
namespace ns_BSScriptInternalVirtualMachine_lambda_b16391e4_operator_call {
extern __declspec(thread) int32_t etMemContextS;

struct AllocationContextScope
{
    int32_t* current;
    int32_t previous;

    void Enter(int32_t context)
    {
        current = &etMemContextS;
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { *current = previous; }
};

struct ScriptValue;

struct ValueArray
{
    const void* allocator;
    ScriptValue* values;
};

struct ValueVisitor
{
    const ScriptValue* value;

    bool BSScriptInternalVirtualMachine_lambda_b16391e4_operator_call(ValueArray& output);
};

bool BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(ValueArray* array, uint32_t count);
void BSScript_Variable_Assign(ScriptValue* destination, const ScriptValue* source);

bool ValueVisitor::BSScriptInternalVirtualMachine_lambda_b16391e4_operator_call(ValueArray& arArgs)
{
    AllocationContextScope allocation;
    allocation.Enter(0x12);
    BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(&arArgs, 1);
    BSScript_Variable_Assign(arArgs.values, value);
    allocation.Leave();
    return true;
}
}   // namespace ns_BSScriptInternalVirtualMachine_lambda_b16391e4_operator_call

// @f4 0x14274c4a0  bsscript/BSScriptInternalVirtualMachine.cpp:3839
namespace ns_BSScriptInternalVirtualMachine_lambda_3a565003_operator_call {

// Stand-in for the owner: two object pointers, each resolved through the same lookup.
struct Owner
{
    void* first;
    void* second;
};

// Text buffer the formatting helper writes into; its result pointer follows the text.
struct FormatBuffer
{
    char text[0x400];
    const char* result;
    uint32_t length;
    FormatBuffer() : result(0), length(0) {}
};

extern char str_error_Unable_to_call_static_function_s_o;
extern char str_empty;

void* BSFixedString_QString(void* object);

void BSFixedString_operator_shl(BSFixedString* target, const char* text);
void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(FormatBuffer* buffer, const char* format, void* second, void* first);

// Generic: format a name from two looked-up objects, falling back to a fixed text when the result is empty.
void BSScriptInternalVirtualMachine_lambda_3a565003_operator_call(Owner* owner, BSFixedString* arError, void* unusedContext)
{
    FormatBuffer errorText;
    void* first = BSFixedString_QString(owner->second);
    void* second = BSFixedString_QString(owner->first);
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&errorText, &str_error_Unable_to_call_static_function_s_o, second, first);
    const char* text = errorText.result ? errorText.result : &str_empty;
    BSFixedString_operator_shl(arError, text);
}
}   // namespace ns_BSScriptInternalVirtualMachine_lambda_3a565003_operator_call

// @f4 0x14274c840  bsscript/BSScriptInternalVirtualMachine.cpp:5004
namespace ns_BSScriptInternalVirtualMachine_lambda_5e7f647e_operator_call {
struct Object {
    char pad00[0x18];
    uint64_t state;  // 18
};
void BSScript_Object_ClearCircularRefsToSelf(Object* handle);
bool BSScript_Object_GetInUse(Object* handle, uint32_t flags);

// True when there is no handle, or when BSScript_Object_GetInUse fails for it (after BSScript_Object_ClearCircularRefsToSelf when its state is clear).
bool BSScriptInternalVirtualMachine_lambda_5e7f647e_operator_call(void* self, Object** apObj)
{
    Object* object = *apObj;
    bool empty = object == 0;
    if (!empty) {
        if (!(object->state & ~static_cast<uint64_t>(1))) {
            BSScript_Object_ClearCircularRefsToSelf(object);
        }
        empty = !BSScript_Object_GetInUse(*apObj, 0);
    }
    return empty;
}
}   // namespace ns_BSScriptInternalVirtualMachine_lambda_5e7f647e_operator_call

// @f4 0x14274c880  bsscript/BSScriptInternalVirtualMachine.cpp:5015
namespace ns_BSScriptInternalVirtualMachine_lambda_5e7f647e_helper_func_cdecl {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct Handle;

bool BSScriptInternalVirtualMachine_lambda_5e7f647e_helper_func_cdecl(Handle* handle);

namespace BSScript
{
    class Object
    {
        uint8_t unknown000[0x18];
    public:
        uint64_t unknown018;
        bool GetInUse(unsigned int index) const;
        friend bool ns_BSScriptInternalVirtualMachine_lambda_5e7f647e_helper_func_cdecl::BSScriptInternalVirtualMachine_lambda_5e7f647e_helper_func_cdecl(Handle* handle);
    private:
        void ClearCircularRefsToSelf();
    };
}

struct Handle
{
    BSScript::Object* object;
};

bool BSScriptInternalVirtualMachine_lambda_5e7f647e_helper_func_cdecl(Handle* apObj)
{
    bool result = (apObj->object == nullptr);
    if (!result)
    {
        if ((apObj->object->unknown018 & -2) == 0)
            apObj->object->ClearCircularRefsToSelf();
        result = !apObj->object->GetInUse(0);
    }
    return result;
}
}   // namespace ns_BSScriptInternalVirtualMachine_lambda_5e7f647e_helper_func_cdecl

// @f4 0x14274c8e0  bsscript/BSScriptInternalVirtualMachine.cpp:5292
namespace ns_BSScriptInternalVirtualMachine_lambda_0333d019_operator_call {
extern "C" void BSScript_FormatError_Stack(void* self, const char* fmt, int arg, void* out, uint32_t size);
extern "C" void* BSFixedString_operator_shl(void* self, const char* str);
extern "C" char str_Stack_too_deep_infinite_recursion_likely;

extern "C" void* BSScriptInternalVirtualMachine_lambda_0333d019_operator_call(void** self, void* arsErrorMsgOut)
{
    char serrorString[0x400];
    void* inner = *self;
    void* obj = *reinterpret_cast<void**>(inner);
    BSScript_FormatError_Stack(obj, &str_Stack_too_deep_infinite_recursion_likely, 2, serrorString, 0x400);
    return BSFixedString_operator_shl(arsErrorMsgOut, serrorString);
}
}   // namespace ns_BSScriptInternalVirtualMachine_lambda_0333d019_operator_call

// @f4 0x14274c950  bsscript/BSScriptInternalVirtualMachine.cpp:5312
namespace ns_BSScriptInternalVirtualMachine_lambda_1bea699f_operator_call {
extern "C" void* BSFixedString_QString(void* self);
extern "C" int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);
extern "C" void BSScript_FormatError_Stack(void* self, char* src, int mode, void* out, int size);
extern "C" void BSFixedString_operator_shl(void* self, void* src);
extern "C" char str_s_s_being_called_on_an_invalid_object_ab;

struct Cls {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" void BSScriptInternalVirtualMachine_lambda_1bea699f_operator_call(Cls* self, void* arsErrorMsgOut)
{
    void* a = BSFixedString_QString(self->unk08);
    void* b = BSFixedString_QString(static_cast<uint8_t*>(*static_cast<void**>(self->unk00)) + 0x10);
    char serror[0x400];
    BSsprintf_char_uint64(serror, 0x400, &str_s_s_being_called_on_an_invalid_object_ab, b, a);
    char serrorString[0x400];
    BSScript_FormatError_Stack(*static_cast<void**>(self->unk10), serror, 2, serrorString, 0x400);
    BSFixedString_operator_shl(arsErrorMsgOut, serrorString);
}
}   // namespace ns_BSScriptInternalVirtualMachine_lambda_1bea699f_operator_call

// @f4 0x14274ca20  bsscript/BSScriptInternalVirtualMachine.cpp:5356
namespace ns_BSScriptInternalVirtualMachine_lambda_8e322d14_operator_call {
extern "C" void* BSFixedString_QString(void* self);
extern "C" int BSsprintf_char_uint64(char* buffer, uint64_t size, const char* format, ...);
extern "C" void BSScript_FormatError_Stack(void* self, const char* text, int a, char* out, int size);
extern "C" void* BSFixedString_operator_shl(void* self, const char* text);
extern "C" const char str_Cannot_call_s_on_a_None_object_aborting[];

struct Cls {
    void* unk00;
    void* unk08;
};

extern "C" void BSScriptInternalVirtualMachine_lambda_8e322d14_operator_call(Cls* self, void* arsErrorMsgOut)
{
    void* name = BSFixedString_QString(self->unk00);
    char serror[0x400];
    BSsprintf_char_uint64(serror, 0x400, str_Cannot_call_s_on_a_None_object_aborting, name);
    char serrorString[0x400];
    BSScript_FormatError_Stack(*static_cast<void**>(self->unk08), serror, 2, serrorString, 0x400);
    BSFixedString_operator_shl(arsErrorMsgOut, serrorString);
}
}   // namespace ns_BSScriptInternalVirtualMachine_lambda_8e322d14_operator_call

// @f4 0x14274cad0  bsscript/BSScriptInternalVirtualMachine.cpp:5414
namespace ns_BSScriptInternalVirtualMachine_lambda_42ad8da0_operator_call {
extern "C" void* BSFixedString_QString(void* self);
extern "C" int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);
extern "C" void BSScript_FormatError_Stack(void* self, void* a, int b, void* c, int d);
extern "C" void BSFixedString_operator_shl(void* self, void* a);
extern "C" char str_Method_s_not_found_on_s_Aborting_call_an;

struct Cls {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" void BSScriptInternalVirtualMachine_lambda_42ad8da0_operator_call(Cls* self, void* arsErrorMsgOut)
{
    void* rax = self->unk08;
    void* rbx = BSFixedString_QString(static_cast<uint8_t*>(*static_cast<void**>(rax)) + 0x10);
    void* rax2 = BSFixedString_QString(self->unk00);
    char serror[0x400];
    BSsprintf_char_uint64(serror, 0x400, &str_Method_s_not_found_on_s_Aborting_call_an, rax2, rbx);
    void* rcx = self->unk10;
    char serrorText[0x400];
    BSScript_FormatError_Stack(*static_cast<void**>(rcx), serror, 2, serrorText, 0x400);
    BSFixedString_operator_shl(arsErrorMsgOut, serrorText);
}
}   // namespace ns_BSScriptInternalVirtualMachine_lambda_42ad8da0_operator_call

// @f4 0x14274cba0  bsscript/BSScriptInternalVirtualMachine.cpp:5434
namespace ns_BSScriptInternalVirtualMachine_lambda_be3baeb0_operator_call {
extern "C" void* BSFixedString_QString(void* self);
extern "C" int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);
extern "C" void BSScript_FormatError_Stack(void* self, void* a, int b, void* c, int d);
extern "C" void BSFixedString_operator_shl(void* self, void* a);
extern "C" char str_Static_function_s_not_found_on_object_s;

struct Cls {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" void BSScriptInternalVirtualMachine_lambda_be3baeb0_operator_call(Cls* self, void* arsErrorMsgOut)
{
    void* rax = self->unk08;
    void* rbx = BSFixedString_QString(static_cast<uint8_t*>(*static_cast<void**>(rax)) + 0x10);
    void* rax2 = BSFixedString_QString(self->unk00);
    char serror[0x400];
    BSsprintf_char_uint64(serror, 0x400, &str_Static_function_s_not_found_on_object_s, rax2, rbx);
    void* rcx = self->unk10;
    char serrorText[0x400];
    BSScript_FormatError_Stack(*static_cast<void**>(rcx), serror, 2, serrorText, 0x400);
    BSFixedString_operator_shl(arsErrorMsgOut, serrorText);
}
}   // namespace ns_BSScriptInternalVirtualMachine_lambda_be3baeb0_operator_call

// @f4 0x14274cc70  bsscript/BSScriptInternalVirtualMachine.cpp:5463
namespace ns_BSScriptInternalVirtualMachine_lambda_3176f3e9_operator_call {
int BSsprintf(char *, unsigned __int64, char const *, ...);
void BSScriptInternalVirtualMachine_lambda_3176f3e9_operator_call(uint64_t *a1,uint8_t *a2);

uint8_t * BSFixedString_operator_shl(uint8_t *, char *);

void BSScript_FormatError_Stack(uint8_t *, char *, uint32_t, char *, uint32_t);

void BSScriptInternalVirtualMachine_lambda_3176f3e9_operator_call(uint64_t *self,uint8_t *arsErrorMsgOut)
{
    char *v1;
    char *v2;
    char *v3;
    char serror [1024];
    char serrorText [1024];

    v1 = ((char *)(((BSFixedString *)((uint8_t *)(*(int64_t *)self[2] + 0x10)))->QString()));
    v2 = ((char *)(((BSFixedString *)(self[1]))->QString()));
    v3 = "setter";
    BSsprintf(serror, 0x400, (char const *)("Property %s for property %s not found on %s. Aborting call and returning None"), (*(int *)*self == 2 ? "getter" : v3), v2, v1);
    BSScript_FormatError_Stack(*(uint8_t **)self[3],serror,2,serrorText,0x400);
    BSFixedString_operator_shl(arsErrorMsgOut,serrorText);
    return;
}
}   // namespace ns_BSScriptInternalVirtualMachine_lambda_3176f3e9_operator_call

// @f4 0x14274cd50  bsscript/BSScriptInternalVirtualMachine.cpp:5480
namespace ns_BSScriptInternalVirtualMachine_lambda_37f8c676_operator_call {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

extern const char str_Property_s_not_found_on_s_Aborting_call[]; // the "%s %s"-style format

const char* BSFixedString_QString(const void* str);                 // the text of a fixed string
void        BSFixedString_operator_shl(void* str, const char* text);     // sets a fixed string
void        BSScript_FormatError_Stack(void* log, const char* text, uint32_t severity, char* out, uint32_t outSize);

// src: reasoned
struct Owner
{
    uint8_t unk00[0x10];
    uint8_t name[8]; // 0x10
};

// src: reasoned
struct Message
{
    void BSScriptInternalVirtualMachine_lambda_37f8c676_operator_call(void* out);

    uint8_t*          name;  // 0x00, a fixed string
    Owner** owner; // 0x08
    void**            log;   // 0x10
};

// Formats the owner's and the message's names, runs the text through the log and stores the result.
void Message::BSScriptInternalVirtualMachine_lambda_37f8c676_operator_call(void* arsErrorMsgOut)
{
    const char* ownerName = BSFixedString_QString((*owner)->name);
    const char* text = BSFixedString_QString(name);
    char serror[0x400];
    FormatTextBuffer(serror, sizeof(serror), str_Property_s_not_found_on_s_Aborting_call, text, ownerName);
    char serrorText[0x400];
    BSScript_FormatError_Stack(*log, serror, 2, serrorText, sizeof(serrorText));
    BSFixedString_operator_shl(arsErrorMsgOut, serrorText);
}
}   // namespace ns_BSScriptInternalVirtualMachine_lambda_37f8c676_operator_call

// @f4 0x14274ce20  bsscript/BSScriptInternalVirtualMachine.cpp:5518
namespace ns_BSScriptInternalVirtualMachine_lambda_616ebea3_operator_call {
struct Value;
struct FormatContext;
struct String;

struct FormatSource
{
    FormatContext* context;
};

struct FormatRequest
{
    FormatSource* source;
    const Value* value;
};

void BSScript_FormatError_Stack(FormatContext* context, const Value* value, uint32_t format, char* text, uint32_t capacity);
String* BSFixedString_operator_shl(String* output, const char* text);

void BSScriptInternalVirtualMachine_lambda_616ebea3_operator_call(const FormatRequest* request, String* arsErrorMsgOut)
{
    char serrorText[1024];
    BSScript_FormatError_Stack(request->source->context, request->value, 1, serrorText, sizeof(serrorText));
    BSFixedString_operator_shl(arsErrorMsgOut, serrorText);
}
}   // namespace ns_BSScriptInternalVirtualMachine_lambda_616ebea3_operator_call

// @f4 0x14274ce90  bsscript/BSScriptInternalVirtualMachine.cpp:5557
namespace ns_BSScriptInternalVirtualMachine_lambda_f8b52b4d_operator_call {
extern "C" void* BSFixedString_QString(void* self);
extern "C" int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);
extern "C" void BSScript_FormatError_Stack(void* self, const char* format, int a, char* out, int size);
extern "C" void* BSFixedString_operator_shl(void* self, const char* str);
extern "C" const char str_Unable_to_push_new_stack_frame_to_call_s[];

struct Cls {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" void* BSScriptInternalVirtualMachine_lambda_f8b52b4d_operator_call(Cls* self, void* arsErrorMsgOut)
{
    void* rbx = BSFixedString_QString(self->unk08);
    void* r8 = self->unk00;
    void* rcx = *reinterpret_cast<void**>(r8);
    void* rax = BSFixedString_QString(reinterpret_cast<uint8_t*>(rcx) + 0x10);
    char stext[0x400];
    BSsprintf_char_uint64(stext, 0x400, str_Unable_to_push_new_stack_frame_to_call_s, rax, rbx);
    void* rcx2 = self->unk10;
    void* rcx3 = *reinterpret_cast<void**>(rcx2);
    char serrorText[0x400];
    BSScript_FormatError_Stack(rcx3, stext, 2, serrorText, 0x400);
    return BSFixedString_operator_shl(arsErrorMsgOut, serrorText);
}
}   // namespace ns_BSScriptInternalVirtualMachine_lambda_f8b52b4d_operator_call

// @f4 0x14274cf60  bsscript/BSScriptInternalVirtualMachine.cpp:5574
namespace ns_BSScriptInternalVirtualMachine_lambda_c87d990e_operator_call {
extern "C" void BSScript_FormatError_Stack(void* self, void* a2, uint32_t a3, void* a4, uint32_t a5);
extern "C" void* BSFixedString_operator_shl(void* self, const char* str);

struct BSScriptInternalVirtualMachine_lambda_c87d990e_operator_call_Inner {
    void* unk00;
};

struct BSScriptInternalVirtualMachine_lambda_c87d990e_operator_call_Outer {
    BSScriptInternalVirtualMachine_lambda_c87d990e_operator_call_Inner* unk00;
    void* unk08;
};

extern "C" void* BSScriptInternalVirtualMachine_lambda_c87d990e_operator_call(BSScriptInternalVirtualMachine_lambda_c87d990e_operator_call_Outer* self, void* arsErrorMsgOut)
{
    char serrorText[0x400];
    BSScript_FormatError_Stack(self->unk00->unk00, self->unk08, 2, serrorText, 0x400);
    return BSFixedString_operator_shl(arsErrorMsgOut, serrorText);
}
}   // namespace ns_BSScriptInternalVirtualMachine_lambda_c87d990e_operator_call

// @f4 0x14274cfd0  bsscript/BSScriptInternalVirtualMachine.cpp:5613
namespace ns_BSScriptInternalVirtualMachine_lambda_48fecc7c_operator_call {
extern "C" void* BSFixedString_QString(void* self);
extern "C" int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);
extern "C" void BSScript_FormatError_Stack(void* self, char* src, int mode, void* out, int size);
extern "C" void BSFixedString_operator_shl(void* self, void* src);
extern "C" char str_Unable_to_call_s_s_and_suspend_failed_re;

struct Cls {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" void BSScriptInternalVirtualMachine_lambda_48fecc7c_operator_call(Cls* self, void* arsErrorMsgOut)
{
    void* a = BSFixedString_QString(self->unk08);
    void* b = BSFixedString_QString(static_cast<uint8_t*>(*static_cast<void**>(self->unk00)) + 0x10);
    char stext[0x400];
    BSsprintf_char_uint64(stext, 0x400, &str_Unable_to_call_s_s_and_suspend_failed_re, b, a);
    char serrorString[0x400];
    BSScript_FormatError_Stack(*static_cast<void**>(self->unk10), stext, 2, serrorString, 0x400);
    BSFixedString_operator_shl(arsErrorMsgOut, serrorString);
}
}   // namespace ns_BSScriptInternalVirtualMachine_lambda_48fecc7c_operator_call

// @f4 0x14274d090  bsscript/BSScriptInternalVirtualMachine.cpp:5659
namespace ns_BSScriptInternalVirtualMachine_lambda_6c614d21_operator_call {
// BSFixedString assignment from a C string.
void BSFixedString_operator_shl(FixedString* string, const char* text);
// Format a script message into `buffer`.
void BSScript_FormatError_Stack(void* script, const char* message, uint32_t severity, char* buffer, uint32_t bufferSize);

struct ScriptHolder {
    void** script;

    void BSScriptInternalVirtualMachine_lambda_6c614d21_operator_call(FixedString* result);
};

// src: string "Unable to obtain function call information - returning None".
void ScriptHolder::BSScriptInternalVirtualMachine_lambda_6c614d21_operator_call(FixedString* arsErrorMsgOut)
{
    char serrorString[0x400];
    BSScript_FormatError_Stack(*script, "Unable to obtain function call information - returning None", 2, serrorString, sizeof(serrorString));
    BSFixedString_operator_shl(arsErrorMsgOut, serrorString);
}
}   // namespace ns_BSScriptInternalVirtualMachine_lambda_6c614d21_operator_call

// @f4 0x14274d370  bsscript/BSScriptInternalVirtualMachine.cpp:6349
namespace ns_BSScriptInternalVirtualMachine_lambda_19622272_operator_call {
// The engine's fixed string.  src: PC_PDB_2019
class BSFixedString
{
public:
    const char* QString() const;                     // 0x141b41fe0
    BSFixedString& operator=(const char* pcString);  // 0x141b41e70
    void* m_pData;
};


// A sized string.  src: reasoned
template <class T, int N, class MP>
class BSStringT
{
public:
    BSStringT() : m_pData(NULL), m_uiLength(0) {}
    int SPrintF(const char* pcFormat, ...);   // 0x140550b00

    char m_acBuffer[N];   // 0x000
    char* m_pData;        // 0x400
    uint32_t m_uiLength;  // 0x408
};

extern "C" char str_error_Unable_to_call_member_function_s_o[];   // the format string
extern "C" char str_empty[];   // the empty string

struct Model
{
    char m_pad000[0x10];
    BSFixedString m_kName;   // 0x10
};

struct Inner
{
    Model* m_pModel;   // 0x00
};

// The lambda's captures.  src: reasoned
struct Capture
{
    BSFixedString* m_pName;   // 0x00
    Inner* m_pInner;          // 0x08
};

// src: reasoned 0x14274d370
extern "C" void BSScriptInternalVirtualMachine_lambda_19622272_operator_call(Capture const* self, BSFixedString& arError)
{
    BSStringT<char, 1024, FixedLengthMemoryManagementPol> errorText;
    errorText.SPrintF(str_error_Unable_to_call_member_function_s_o, self->m_pName->QString(),
                      self->m_pInner->m_pModel->m_kName.QString());

    const char* pcText = errorText.m_pData;
    arError = pcText ? pcText : str_empty;
}
}   // namespace ns_BSScriptInternalVirtualMachine_lambda_19622272_operator_call

// @f4 0x14274d420  bsscript/BSScriptInternalVirtualMachine.cpp:6412
namespace ns_BSScriptInternalVirtualMachine_lambda_7aa398cd_operator_call {
struct Inner {
    uint8_t* data;
};

struct Source {
    uint8_t* flag;
    void* field08;
    Inner* field10;
};

struct BuildBuffer {
    uint8_t data[0x400];
    const char* result;
    uint32_t unk404;
};

class BSFixedString {
public:
    const char* data;
    BSFixedString& operator=(const char* text);
};

extern char str_getter[];
extern char str_setter[];
extern char str_error_Unable_to_call_s_on_property_s_on[];
extern char str_empty[];

extern const char* BSFixedString_QString(void* obj);
extern void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(BuildBuffer* buffer, const char* format,
                          const char* accessor, const char* name2, const char* name1);

void BSScriptInternalVirtualMachine_lambda_7aa398cd_operator_call(Source* source, BSFixedString* arError)
{
    BuildBuffer errorText;
    errorText.result = 0;
    errorText.unk404 = 0;

    const char* first = BSFixedString_QString(source->field10->data + 0x10);
    const char* second = BSFixedString_QString(source->field08);
    const char* accessor = *source->flag ? str_getter : str_setter;

    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&errorText, str_error_Unable_to_call_s_on_property_s_on, accessor, second, first);

    const char* chosen = errorText.result;
    *arError = chosen ? chosen : str_empty;
}
}   // namespace ns_BSScriptInternalVirtualMachine_lambda_7aa398cd_operator_call

// @f4 0x14274d4e0  bsscript/BSScriptInternalVirtualMachine.cpp:6554
namespace ns_BSScriptInternalVirtualMachine_lambda_bc0ddda2_operator_call {
struct Target
{
    uint8_t pad[0x18];
    uint8_t part[1];    // 0x18
};

struct Source
{
    uint8_t pad[8];
    uint8_t slot[1];    // 0x8
};

struct Holder
{
    Target* target;
};

void BSScript_Variable_PreSave(void* a, void* b);

int BSScriptInternalVirtualMachine_lambda_bc0ddda2_operator_call(Holder* self, Source** aspCurReturn)
{
    Source* s = *aspCurReturn;
    if (s)
    {
        Target* t = self->target;
        BSScript_Variable_PreSave(s->slot, t ? t->part : 0);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSScriptInternalVirtualMachine_lambda_bc0ddda2_operator_call

// @f4 0x14274d540  bsscript/BSScriptInternalVirtualMachine.cpp:6717
namespace ns_BSScriptInternalVirtualMachine_lambda_7d3df9f8_operator_call {
extern char str_empty[];
extern char str_Duplicate_object_handle_0x_016I64X_loade[];
struct Buffer {
    char data[0x400];
    char* text;       // 400
    uint32_t length;  // 408
};
void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(Buffer* buffer, const char* format, ...);
void BSFixedString_operator_shl(void* message, const char* text);

// Formats the heading (format at 0x14307ee30) for the value into a buffer and copies its text (empty when none) into the message.
void BSScriptInternalVirtualMachine_lambda_7d3df9f8_operator_call(void*** value, void* arsError)
{
    Buffer sbuffer;
    sbuffer.text = 0;
    sbuffer.length = 0;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&sbuffer, str_Duplicate_object_handle_0x_016I64X_loade, **value);
    BSFixedString_operator_shl(arsError, sbuffer.text ? sbuffer.text : str_empty);
}
}   // namespace ns_BSScriptInternalVirtualMachine_lambda_7d3df9f8_operator_call

// @f4 0x14274d5b0  bsscript/BSScriptInternalVirtualMachine.cpp:6759
namespace ns_BSScriptInternalVirtualMachine_lambda_897dc3f8_operator_call {
// src: Bethesda's BSFixedString, assigned from a C string (the import's mangled name).
class BSFixedString
{
public:
    BSFixedString& operator=(const char* text);
    void* data;
};

// A stack string with a 1 KB buffer: the text pointer and length start empty and are set by the formatter.
struct BSScriptInternalVirtualMachine_lambda_897dc3f8_operator_call_Buffer
{
    char        buffer[0x400];
    const char* text;   // 0x400
    uint32_t    length; // 0x408
    BSScriptInternalVirtualMachine_lambda_897dc3f8_operator_call_Buffer() : text(0), length(0) {}
};

void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(BSScriptInternalVirtualMachine_lambda_897dc3f8_operator_call_Buffer* out, const char* format, ...); // printf into the buffer

extern const char str_Duplicate_object_handle_0x_016I64X_loade[]; // "Duplicate object handle 0x%016I64X loaded from object handle"
extern const char str_empty[]; // ""

// Reasoned: writes the duplicate-handle message for the handle this points at into a BSFixedString.
struct BSScriptInternalVirtualMachine_lambda_897dc3f8_operator_call_Handle
{
    uint64_t* handle;
    void BSScriptInternalVirtualMachine_lambda_897dc3f8_operator_call(BSFixedString& message) const;
};

void BSScriptInternalVirtualMachine_lambda_897dc3f8_operator_call_Handle::BSScriptInternalVirtualMachine_lambda_897dc3f8_operator_call(BSFixedString& arsError) const
{
    BSScriptInternalVirtualMachine_lambda_897dc3f8_operator_call_Buffer sbuffer;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&sbuffer, str_Duplicate_object_handle_0x_016I64X_loade, *handle);
    arsError = sbuffer.text ? sbuffer.text : str_empty;
}
}   // namespace ns_BSScriptInternalVirtualMachine_lambda_897dc3f8_operator_call

// @f4 0x14274d640  bsscript/BSScriptInternalVirtualMachine.cpp:6769
namespace ns_BSScriptInternalVirtualMachine_lambda_523ce1a6_operator_call {
// Layouts and names follow the build's type information for BSScriptInternalVirtualMachine.obj
// (src: PDB 1.10.155).

template <unsigned int N>
struct FixedLengthMemoryManagementPol
{
    char pMemberString[N];  // 000
};

template <unsigned int N>
struct __declspec(align(8)) BSStringT : FixedLengthMemoryManagementPol<N>
{
    char* pString;           // after the member buffer
    unsigned short sLen;     // +8
    unsigned short sMaxLen;  // +10

    BSStringT() : pString(nullptr), sLen(0), sMaxLen(0) {}
};

template <unsigned int N>
struct BSStaticStringT : BSStringT<N>
{
};

// BSScript::IObjectHandlePolicy (src: PDB 1.10.155): the handle policy converts an object handle
// into the fixed string that names the object, the slot the re-create error message calls.
struct IObjectHandlePolicy
{
    virtual void dtr_IObjectHandlePolicy();
    virtual bool HandleIsType(unsigned int auiType, unsigned __int64 h);
    virtual bool GetHandleType(unsigned __int64 h, unsigned int* puiType);
    virtual bool IsHandleLoaded(unsigned __int64 h);
    virtual bool IsHandleObjectAvailable(unsigned __int64 h);
    virtual bool ShouldAttemptToCleanHandle(unsigned __int64 h);
    virtual unsigned __int64 EmptyHandle();
    virtual unsigned __int64 GetHandleForObject(unsigned int auiType, const void* apObject);
    virtual bool HasParent(unsigned __int64 h);
    virtual unsigned __int64 GetParentHandle(unsigned __int64 h);
    virtual unsigned __int64 GetHandleScriptsMovedFrom(unsigned __int64 h);
    virtual unsigned __int64 GetSaveRemappedHandle(unsigned __int64 h);
    virtual void* GetObjectForHandle(unsigned int auiType, unsigned __int64 h);
    virtual void PersistHandle(unsigned __int64 h);
    virtual void ReleaseHandle(unsigned __int64 h);
    virtual void ConvertHandleToString(unsigned __int64 h, BSFixedString* arName);
};

struct VirtualMachine
{
    char pad00[0x90];
    IObjectHandlePolicy* pHandlePolicy;  // 90
};

// Captures of the object-table load functor (src: PDB 1.10.155).
struct LoadObjectTableFunctor
{
    VirtualMachine* pVM;                 // 00
    bool* pbHandleRemapped;              // 08
    unsigned __int64* pNewObjHandle;     // 10
    unsigned __int64* pCobjHandle;       // 18
    unsigned __int64* pScriptHandle;     // 20
    BSFixedString* pObjTypeName;         // 28
};

extern "C" void BSFixedString_ctor(BSFixedString* a_string);                 // BSFixedString::BSFixedString
extern "C" const char* BSFixedString_QString(BSFixedString* a_string);          // BSFixedString::QString
extern "C" void BSFixedString_operator_shl(BSFixedString* a_string, const char* a_source);  // BSFixedString::operator<<
extern "C" void BSFixedString_dtor(BSFixedString* a_string);                 // BSFixedString::~BSFixedString
// BSStringT<char,1024,FixedLengthMemoryManagementPol>::SPrintF
extern "C" void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(BSStaticStringT<1024>* a_string, const char* a_format,
                              unsigned __int64 uiArg1, const char* pArg2, const char* pArg3);

extern "C" const char str_empty[];   // ""
extern "C" const char str_Unable_to_re_create_object_0x_016I64X_a[];   // "Unable to re-create object 0x%016I64X - a %s object attached to %s"

// Builds the message for an object that could not be re-created while loading the object table.
// <lambda_523ce1a6935cc369bb2a3e6e41db82ae>::operator()  (src: PDB 1.10.155)
void BSScriptInternalVirtualMachine_lambda_523ce1a6_operator_call(LoadObjectTableFunctor* a_functor, BSFixedString* arsError)
{
    BSFixedString sobjAttachedTo;
    BSFixedString_ctor(&sobjAttachedTo);

    unsigned __int64 huiHandle;
    if (*a_functor->pbHandleRemapped)
        huiHandle = *a_functor->pNewObjHandle;
    else
        huiHandle = *a_functor->pCobjHandle;
    a_functor->pVM->pHandlePolicy->ConvertHandleToString(huiHandle, &sobjAttachedTo);

    BSStaticStringT<1024> sbuffer;
    const char* pAttachedToName = BSFixedString_QString(&sobjAttachedTo);
    const char* pTypeName = BSFixedString_QString(a_functor->pObjTypeName);
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&sbuffer, str_Unable_to_re_create_object_0x_016I64X_a, *a_functor->pScriptHandle, pTypeName, pAttachedToName);

    const char* pMessage = sbuffer.pString != nullptr ? sbuffer.pString : str_empty;
    BSFixedString_operator_shl(arsError, pMessage);
    sbuffer.pString = nullptr;
    BSFixedString_dtor(&sobjAttachedTo);
}
}   // namespace ns_BSScriptInternalVirtualMachine_lambda_523ce1a6_operator_call

// @f4 0x14274d7a0  bsscript/BSScriptInternalVirtualMachine.cpp:6853
namespace ns_BSScriptInternalVirtualMachine_lambda_d3213256_operator_call {
extern char str_empty[];
extern char str_Object_handle_0x_016I64X_is_in_the_detac[];
struct Buffer {
    char data[0x400];
    char* text;       // 400
    uint32_t length;  // 408
};
void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(Buffer* buffer, const char* format, ...);
void BSFixedString_operator_shl(void* message, const char* text);

// Formats the heading (format at 0x14307eee0) for the value into a buffer and copies its text (empty when none) into the message.
void BSScriptInternalVirtualMachine_lambda_d3213256_operator_call(void*** value, void* arsError)
{
    Buffer sbuffer;
    sbuffer.text = 0;
    sbuffer.length = 0;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&sbuffer, str_Object_handle_0x_016I64X_is_in_the_detac, **value);
    BSFixedString_operator_shl(arsError, sbuffer.text ? sbuffer.text : str_empty);
}
}   // namespace ns_BSScriptInternalVirtualMachine_lambda_d3213256_operator_call

// @f4 0x14274d810  bsscript/BSScriptInternalVirtualMachine.cpp:6862
namespace ns_BSScriptInternalVirtualMachine_lambda_7ae6587c_operator_call {
extern char str_empty[];
extern char str_Duplicate_object_handle_0x_016I64X_loade_2[];
struct Buffer {
    char data[0x400];
    char* text;       // 400
    uint32_t length;  // 408
};
void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(Buffer* buffer, const char* format, ...);
void BSFixedString_operator_shl(void* message, const char* text);

// Formats the heading (format at 0x14307ef60) for the value into a buffer and copies its text (empty when none) into the message.
void BSScriptInternalVirtualMachine_lambda_7ae6587c_operator_call(void*** value, void* arsError)
{
    Buffer sbuffer;
    sbuffer.text = 0;
    sbuffer.length = 0;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&sbuffer, str_Duplicate_object_handle_0x_016I64X_loade_2, **value);
    BSFixedString_operator_shl(arsError, sbuffer.text ? sbuffer.text : str_empty);
}
}   // namespace ns_BSScriptInternalVirtualMachine_lambda_7ae6587c_operator_call

// @f4 0x14274d880  bsscript/BSScriptInternalVirtualMachine.cpp:6874
namespace ns_BSScriptInternalVirtualMachine_lambda_65ce5eb2_operator_call {
extern char str_empty[];
extern char str_Unable_to_re_create_a_s_object_which_is[];
struct Buffer {
    char data[0x400];
    char* text;       // 400
    uint32_t length;  // 408
};
const char* BSFixedString_QString(void* name);
void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(Buffer* buffer, const char* format, ...);
void BSFixedString_operator_shl(void* message, const char* text);

// Formats the heading (format at 0x14307efd0) for the name into a buffer and copies its text (empty when none) into the message.
void BSScriptInternalVirtualMachine_lambda_65ce5eb2_operator_call(void** name, void* arsError)
{
    Buffer sbuffer;
    sbuffer.text = 0;
    sbuffer.length = 0;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&sbuffer, str_Unable_to_re_create_a_s_object_which_is, BSFixedString_QString(*name));
    BSFixedString_operator_shl(arsError, sbuffer.text ? sbuffer.text : str_empty);
}
}   // namespace ns_BSScriptInternalVirtualMachine_lambda_65ce5eb2_operator_call

// @f4 0x14274db10  bsscript/BSScriptInternalVirtualMachine.cpp:6968
namespace ns_BSScriptInternalVirtualMachine_lambda_d269bb3c_operator_call {
struct StructTableEntry
{
    uint64_t identifier;
};

struct FixedString;

int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);
FixedString* BSFixedString_operator_shl(FixedString* destination, const char* text);

void BSScriptInternalVirtualMachine_lambda_d269bb3c_operator_call(const StructTableEntry* const& entry, FixedString& arsError)
{
    char serrorText[1024];
    BSsprintf_char_uint64(serrorText, sizeof(serrorText),
        "Failed to write struct table entry for struct 0x%016I64X to save game", entry->identifier);
    BSFixedString_operator_shl(&arsError, serrorText);
}
}   // namespace ns_BSScriptInternalVirtualMachine_lambda_d269bb3c_operator_call

// @f4 0x14274db70  bsscript/BSScriptInternalVirtualMachine.cpp:7019
namespace ns_BSScriptInternalVirtualMachine_lambda_313bb608_operator_call {
extern char str_Duplicate_struct_handle_0x_016I64X_loade[];
int __stdcall FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
void BSFixedString_operator_shl(void*, const char*);

void BSScriptInternalVirtualMachine_lambda_313bb608_operator_call(void* apArg1, void* arsError)
{
    void* v1 = *(void**)apArg1;
    void* v2 = *(void**)v1;
    char serrorString[1024];
    FormatTextBuffer(serrorString, sizeof(serrorString), str_Duplicate_struct_handle_0x_016I64X_loade, v2);
    BSFixedString_operator_shl(arsError, serrorString);
}
}   // namespace ns_BSScriptInternalVirtualMachine_lambda_313bb608_operator_call

// @f4 0x14274dbd0  bsscript/BSScriptInternalVirtualMachine.cpp:7031
namespace ns_BSScriptInternalVirtualMachine_lambda_305d2cc5_operator_call {
extern char str_Unable_to_re_create_struct_0x_016I64X[];
int __stdcall FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
void BSFixedString_operator_shl(void*, const char*);

void BSScriptInternalVirtualMachine_lambda_305d2cc5_operator_call(void* apArg1, void* arsError)
{
    void* v1 = *(void**)apArg1;
    void* v2 = *(void**)v1;
    char serrorString[1024];
    FormatTextBuffer(serrorString, sizeof(serrorString), str_Unable_to_re_create_struct_0x_016I64X, v2);
    BSFixedString_operator_shl(arsError, serrorString);
}
}   // namespace ns_BSScriptInternalVirtualMachine_lambda_305d2cc5_operator_call

// @f4 0x14274dc30  bsscript/BSScriptInternalVirtualMachine.cpp:7142
namespace ns_BSScriptInternalVirtualMachine_lambda_03937cd3_operator_call {
extern char str_Duplicate_array_handle_0x_016I64X_loaded[];
int __stdcall FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
void BSFixedString_operator_shl(void*, const char*);

void BSScriptInternalVirtualMachine_lambda_03937cd3_operator_call(void* apArg1, void* arsError)
{
    void* v1 = *(void**)apArg1;
    void* v2 = *(void**)v1;
    char serrorString[1024];
    FormatTextBuffer(serrorString, sizeof(serrorString), str_Duplicate_array_handle_0x_016I64X_loaded, v2);
    BSFixedString_operator_shl(arsError, serrorString);
}
}   // namespace ns_BSScriptInternalVirtualMachine_lambda_03937cd3_operator_call

// @f4 0x14274dc90  bsscript/BSScriptInternalVirtualMachine.cpp:7157
namespace ns_BSScriptInternalVirtualMachine_lambda_9c72b51f_operator_call {
extern char str_Unable_to_re_create_array_0x_016I64X[];
int __stdcall FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
void BSFixedString_operator_shl(void*, const char*);

void BSScriptInternalVirtualMachine_lambda_9c72b51f_operator_call(void* apArg1, void* arsError)
{
    void* v1 = *(void**)apArg1;
    void* v2 = *(void**)v1;
    char serrorString[1024];
    FormatTextBuffer(serrorString, sizeof(serrorString), str_Unable_to_re_create_array_0x_016I64X, v2);
    BSFixedString_operator_shl(arsError, serrorString);
}
}   // namespace ns_BSScriptInternalVirtualMachine_lambda_9c72b51f_operator_call

// @f4 0x14274dfa0  bsscript/BSScriptInternalVirtualMachine.cpp:7396
namespace ns_BSScriptInternalVirtualMachine_lambda_ece9c0d9_operator_call {
extern char str_Failed_to_write_array_0x_016I64X_to_save[];
int __stdcall FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
void BSFixedString_operator_shl(void*, const char*);

void BSScriptInternalVirtualMachine_lambda_ece9c0d9_operator_call(void* apArg1, void* arsError)
{
    void* v1 = *(void**)apArg1;
    void* v2 = *(void**)v1;
    char serrorText[1024];
    FormatTextBuffer(serrorText, sizeof(serrorText), str_Failed_to_write_array_0x_016I64X_to_save, v2);
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptInternalVirtualMachine_lambda_ece9c0d9_operator_call

// @f4 0x14274e000  bsscript/BSScriptInternalVirtualMachine.cpp:7450
namespace ns_BSScriptInternalVirtualMachine_lambda_9455d53f_operator_call {
extern char str_Unable_to_load_struct_0x_016I64X_from_sa[];
int __stdcall FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
void BSFixedString_operator_shl(void*, const char*);

void BSScriptInternalVirtualMachine_lambda_9455d53f_operator_call(void* apArg1, void* arsError)
{
    void* v1 = *(void**)apArg1;
    void* v2 = *(void**)v1;
    char serrorText[1024];
    FormatTextBuffer(serrorText, sizeof(serrorText), str_Unable_to_load_struct_0x_016I64X_from_sa, v2);
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptInternalVirtualMachine_lambda_9455d53f_operator_call

// @f4 0x14274e060  bsscript/BSScriptInternalVirtualMachine.cpp:7462
namespace ns_BSScriptInternalVirtualMachine_lambda_fb99de77_operator_call {
extern char str_Struct_0x_016I64X_not_found_on_load[];
int __stdcall FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
void BSFixedString_operator_shl(void*, const char*);

void BSScriptInternalVirtualMachine_lambda_fb99de77_operator_call(void* apArg1, void* arsError)
{
    void* v1 = *(void**)apArg1;
    void* v2 = *(void**)v1;
    char serrorText[1024];
    FormatTextBuffer(serrorText, sizeof(serrorText), str_Struct_0x_016I64X_not_found_on_load, v2);
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptInternalVirtualMachine_lambda_fb99de77_operator_call

// @f4 0x14274e100  bsscript/BSScriptInternalVirtualMachine.cpp:7756
namespace ns_BSScriptInternalVirtualMachine_lambda_7749ac39_operator_call {
namespace BSContainer {
    enum ForEachResult { Stop, Continue };
}


namespace BSStorageDefs {
    enum ErrorCode { kSuccess };
    enum SeekMode : int;
    class StreamBuffer {
    public:
        // Names inferred from stream preparation and writes.
        uint64_t uiCapacity;
        uint8_t* pBegin;
        uint8_t* pCurrent;
    };
}

class BSStorage : public BSIntrusiveRefCounted {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(int64_t, BSStorageDefs::SeekMode) const;
    virtual BSStorageDefs::ErrorCode Read(uint64_t, uint8_t*) const;
    virtual BSStorageDefs::ErrorCode Write(uint64_t, const uint8_t*);

    template<class T> BSStorageDefs::ErrorCode Write(T value)
    {
        BSStorageDefs::ErrorCode result = BSStorageDefs::kSuccess;
        if (UseStreamBuffer && upStreamBuffer) {
            result = PrepareStreamBuffer(sizeof(T));
            if (result == BSStorageDefs::kSuccess) {
                BSStorageDefs::StreamBuffer* buffer = upStreamBuffer.get();
                *reinterpret_cast<T*>(buffer->pCurrent) = value;
                buffer->pCurrent += sizeof(T);
            }
        } else {
            result = Write(sizeof(T), reinterpret_cast<const uint8_t*>(&value));
        }
        return result;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(uint64_t);
    std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;
    bool UseStreamBuffer;
};

namespace BSScript {
    class IVirtualMachine : public BSIntrusiveRefCounted {
    public:
        virtual ~IVirtualMachine();
    };
    class IVMObjectBindInterface {
    public:
        virtual ~IVMObjectBindInterface();
    };
    class IVMSaveLoadInterface {
    public:
        virtual ~IVMSaveLoadInterface();
    };
    class Variable {
        uint64_t typeInfo; // TypeInfo read by WriteVariable.
    public:
        bool WriteVariable(BSStorage&, const IVMSaveLoadInterface&) const;
    };
    namespace Internal {
        class VirtualMachine : public IVirtualMachine, public IVMObjectBindInterface, public IVMSaveLoadInterface {
        public:
            struct PendingLatentReturn {
                // Names inferred from SavePendingLatentReturns.
                uint32_t uiStackID;
                Variable returnValue;
            };
        };
    }
}

struct lambda_7749ac3992c77a9bda53d67a638dc77c {
    bool& success;
    BSStorage& storage;
    const BSScript::Internal::VirtualMachine* vm;
    BSContainer::ForEachResult operator()(const std::unique_ptr<BSScript::Internal::VirtualMachine::PendingLatentReturn>& aspCurReturn) const;
};

// src: PC_PDB_2019 0x14274e100
BSContainer::ForEachResult lambda_7749ac3992c77a9bda53d67a638dc77c::operator()(
    const std::unique_ptr<BSScript::Internal::VirtualMachine::PendingLatentReturn>& aspCurReturn) const
{
    if (aspCurReturn) {
        success = storage.Write(aspCurReturn->uiStackID) == BSStorageDefs::kSuccess;
        success = success && aspCurReturn->returnValue.WriteVariable(storage, *vm);
    }
    return success ? BSContainer::Continue : BSContainer::Stop;
}
}   // namespace ns_BSScriptInternalVirtualMachine_lambda_7749ac39_operator_call

// @f4 0x14274e200  bsscript/BSScriptInternalVirtualMachine.cpp:7792
namespace ns_BSScriptInternalVirtualMachine_lambda_86ddea8a_operator_call {
extern char str_empty[];
extern char str_Failed_to_load_return_value_for_pending[];
struct Buffer {
    char data[0x400];
    char* text;       // 400
    uint32_t length;  // 408
};
void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(Buffer* buffer, const char* format, ...);
void BSFixedString_operator_shl(void* message, const char* text);

// Formats the heading for the value into a buffer and copies its text (empty when none) into the message.
void BSScriptInternalVirtualMachine_lambda_86ddea8a_operator_call(int32_t* value, void* arError)
{
    Buffer errorBuffer;
    errorBuffer.text = 0;
    errorBuffer.length = 0;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&errorBuffer, str_Failed_to_load_return_value_for_pending, *value);
    BSFixedString_operator_shl(arError, errorBuffer.text ? errorBuffer.text : str_empty);
}
}   // namespace ns_BSScriptInternalVirtualMachine_lambda_86ddea8a_operator_call

// @f4 0x14274e530  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_PendingLatentReturn {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_PendingLatentReturn(PointerArray* array, void* aP0)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(aP0);
    return index;
}
}   // namespace ns_BSTArray_Add_PendingLatentReturn

// @f4 0x14274e590  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_BSScriptInternalVirtualMachine {
struct Object;
struct Elem1_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Elem1_0
{
	unsigned __int64 u0;
};

void BSScript_Object_IncRef(unsigned __int64);

unsigned int BSTArray_Add_BSScriptInternalVirtualMachine(Object* apThis, unsigned __int64 aP0)
{
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, capacity2, 8);
	unsigned int v1 = (unsigned int)r0;
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_0* v2 = (Elem1_0*)&((Elem1_0*)apThis->k0.data)[(unsigned __int64)v1];
	if (v2)
	{
	v2->u0 = aP0;
	if (aP0)
	{
	BSScript_Object_IncRef(aP0);
	}
	}
	}
	return v1;
}
}   // namespace ns_BSTArray_Add_BSScriptInternalVirtualMachine

// @f4 0x14274e610  bscore/BSTObjectArena.h:195
namespace ns_BSTObjectArena_Add_AttachedScript {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

struct Object {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t count;
};

struct Holder {
    uint64_t value;
};

uint64_t* BSTObjectArena_Reserve_Object(Object* object);
void BSScript_Object_IncRef(uint64_t address);
int BSScript_Object_DecRef(uint64_t address);
void BSScript_Object_dtor(uint64_t address);

uint32_t BSTObjectArena_Add_Object(Object* object, Holder* aP0)
{
    uint64_t* slot = BSTObjectArena_Reserve_Object(object);
    if (slot != 0) {
        uint64_t address = aP0->value & ~(uint64_t)1;
        *slot = address;
        if (address != 0)
            BSScript_Object_IncRef(address);
    }

    uint32_t remaining = object->count - 1;
    aP0->value &= ~(uint64_t)1;
    uint64_t block = aP0->value;
    if (block != 0 && BSScript_Object_DecRef(block) == 0) {
        BSScript_Object_dtor(block);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate((void*)block, false);
    }
    return remaining;
}
}   // namespace ns_BSTObjectArena_Add_AttachedScript

// @f4 0x14274e6a0  bscore/bstsmallsharedarray.h:352
namespace ns_BSTSmallSharedArray_Add_Internal {
struct Array {
    uint32_t count;
    union {
        uint64_t inlineValue;
        uint64_t* items;
    };
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSScript_Object_IncRef(uint64_t value);
void MemoryManager_UpdateInitState(MemoryManager* allocator, int* state);

void BSTSmallSharedArray_Add_Internal(Array* array, uint64_t* arItemInitializer)
{
    uint32_t count = array->count;
    uint64_t* source = arItemInitializer;
    Array* self = array;

    if (count == 0)
    {
        uint64_t* slot = &array->inlineValue;
        if (slot != 0)
        {
            uint64_t masked = *arItemInitializer & ~1ULL;
            *slot = masked;
            if (masked != 0)
                BSScript_Object_IncRef(masked);
            *slot = *source;
        }
        array->count = 1;
        return;
    }

    uint32_t newCount = count + 1;
    array->count = newCount;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    uint64_t* newItems = (uint64_t*)MemoryManager_Instance_cbuffer.Allocate((uint64_t)newCount * 8, 0, false);
    uint64_t** slot = &self->items;

    if (count == 1)
    {
        memcpy_s(newItems, (uint64_t)newCount * 8, &self->inlineValue, count + 7);
    }
    else
    {
        memcpy_s(newItems, (uint64_t)newCount * 8, *slot, (uint64_t)count * 8);
        uint64_t* oldItems = *slot;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(oldItems, false);
    }

    uint64_t* append = newItems + count;
    if (append != 0)
    {
        uint64_t masked = *source & ~1ULL;
        *append = masked;
        if (masked != 0)
            BSScript_Object_IncRef(masked);
        *append = *source;
    }
    *slot = newItems;
}
}   // namespace ns_BSTSmallSharedArray_Add_Internal

// @f4 0x14274e7d0  bscore/bstarrayalg.h:351
namespace ns_AddUnique_BSScript {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

class Element;

// A BSTArray of NiPointer<Element>: data, capacity, then the array base holding the size.
class PointerArray
{
public:
	struct Allocator
	{
		NiPointer<Element>* m_data;    // 00
		unsigned int m_capacity;    // 08
	};

	Allocator m_allocator;          // 00 (the heap allocator: data and capacity, padded to 16 bytes)
	unsigned int m_size;        // 10

	unsigned int Find(const NiPointer<Element>& a_object) const
	{
		unsigned int result = 0xFFFFFFFF;
		for (unsigned int i = 0; i < m_size && result == 0xFFFFFFFF; ++i) {
			if (m_allocator.m_data[i].m_object == a_object.m_object) {
				result = i;
			}
		}
		return result;
	}

	unsigned int BSTArray_Add_ObjectTypeInfo(const NiPointer<Element>& a_object);
	unsigned int AddUnique_BSScript(const NiPointer<Element>& a_object);
};

// Adds the pointer unless the array already holds it; returns its index either way.
unsigned int PointerArray::AddUnique_BSScript(const NiPointer<Element>& arValue)
{
	unsigned int index = Find(arValue);
	if (index == 0xFFFFFFFF) {
		index = BSTArray_Add_ObjectTypeInfo(arValue);
	}
	return index;
}
}   // namespace ns_AddUnique_BSScript

// @f4 0x14274e940  bscore/bstbtree.h:359
namespace ns_BSTBTreePolicy_ClearEachImpl_BSScript {
extern void BSTBTreePolicy_ClearNode_BSScript(void* self, void* a2, void* arg, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearEachImpl_BSScript(void* self, void* arFunctor, bool abFreeMemory)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    BSTBTreePolicy_ClearNode_BSScript(self, base + 0x10, arFunctor, abFreeMemory);
    if (abFreeMemory) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearEachImpl_BSScript

// @f4 0x14274e9a0  bscore/bstbtree.h:1145
namespace ns_BSTBTreePolicy_ClearNode_BSScript {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTObjectArenaScrapAlloc_Deallocate(void*, void*);
void BSScript_Object_dtor(void*);
int BSScript_Object_DecRef(void*);

void BSTBTreePolicy_ClearNode_BSScript(__int64 obj, __int64 appNode, __int64 arFunctor, bool abFreeMemory)
{
    unsigned int value2;
    __int64 index;
    __int64 ptr4;
    unsigned int count;
    __int64 ptr5;
    __int64 value3;
    __int64 ptr = *(__int64*)appNode;
    __int64 ptr2 = appNode;
    __int64 ptr3 = ptr;
    if (ptr != 0) {
        value2 = *(int*)(ptr + 0x68);
        if (value2 != 0) {
            index = ptr + 48;
            ptr4 = ptr - index;
            count = value2;
            ptr5 = ptr4;
            do {
                BSTBTreePolicy_ClearNode_BSScript(obj, index, arFunctor, abFreeMemory);
                value3 = *(__int64*)(ptr4 + index);
                if (value3 != 0) {
                    if ((unsigned int)BSScript_Object_DecRef((void*)value3) == 0) {
                        BSScript_Object_dtor((void*)value3);
                        if (MemoryManager_Instance_uiinitFence != 2) {
                            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        }
                        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, (void*)value3, 0);
                    }
                }
                index += 8;
                --count;
            } while (count != 0);
            BSTBTreePolicy_ClearNode_BSScript(obj, index, arFunctor, abFreeMemory);
            ptr = ptr3;
            ptr2 = appNode;
        }
        if (abFreeMemory) {
            BSTObjectArenaScrapAlloc_Deallocate((void*)obj, (void*)ptr);
            *(int*)(obj + 0xc) += -6;
            *(__int64*)ptr2 = 0;
            return;
        }
        *(__int64*)(ptr + 0x30) = *(__int64*)(obj + 0x18);
        *(int*)(ptr + 0x68) = 0;
        *(__int64*)(obj + 0x18) = ptr;
        *(__int64*)ptr2 = 0;
        return;
    }
    *(__int64*)appNode = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearNode_BSScript

// @f4 0x14274ed90  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSTSmartPointer_BSScript_Stack_BSScriptInternalVirtualMachine {
extern void BSScript_Stack_dtor(void* stack);
extern void MemoryManager_UpdateInitState(void* mgr, uint32_t* initState);
extern void MemoryManager_Deallocate(void* mgr, void* ptr, bool aligned);
extern void BSTScatterTableEntry_scalar_deleting_dtor_BSScript_Stack(void* entry, unsigned int flags);

extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

struct Stack {
    volatile long refCount;
};

struct SmartPtr {
    Stack* ptr;

    __forceinline SmartPtr& operator=(const SmartPtr& o) {
        Stack* np = o.ptr;
        Stack* old = ptr;
        if (np != old) {
            if (np) {
                _InterlockedIncrement(&np->refCount);
            }
            ptr = np;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                BSScript_Stack_dtor(old);
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, old, false);
            }
        }
        return *this;
    }
};

struct ScatterEntry {
    uint32_t key;
    SmartPtr value;
    ScatterEntry* next;

    __forceinline ~ScatterEntry() {
        BSTScatterTableEntry_scalar_deleting_dtor_BSScript_Stack(this, 0);
    }
};

struct ExtractFunctor {
    SmartPtr* outValue;
};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool ConditionalRemoveAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, ExtractFunctor* pred);
};

// src: PC_PDB_2019 0x14274ed90
bool ScatterTable::ConditionalRemoveAt(ScatterEntry* apTable, uint32_t auiHashValue, const uint32_t* arKey, ExtractFunctor* arFunctor) {
    bool removed = false;
    if (apTable) {
        ScatterEntry* cur = &apTable[auiHashValue & (capacity - 1)];
        if (cur->next) {
            ScatterEntry* prev = 0;
            do {
                if (cur->key == *arKey) {
                    *arFunctor->outValue = cur->value;
                    ScatterEntry* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry();
                    } else {
                        cur->~ScatterEntry();
                        memcpy_s(cur, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSTSmartPointer_BSScript_Stack_BSScriptInternalVirtualMachine

// @f4 0x14274eef0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSTSmallSharedArray_BSScript_BSScriptInternalVirtualMachine {
extern void* BSTSmallSharedArray_BSScript_Internal_AttachedScript_operator_assign(void* dst, const void* src);
extern void BSScript_Internal_AttachedScript_scalar_deleting_dtor(void* elem, unsigned int flags);

struct SmallSharedArray {
    uint32_t size;
    uint32_t unk04;
    uint64_t data;

    __forceinline SmallSharedArray& operator=(const SmallSharedArray& o) {
        BSTSmallSharedArray_BSScript_Internal_AttachedScript_operator_assign(this, &o);
        return *this;
    }
    __forceinline ~SmallSharedArray() {
        if (size == 1) {
            BSScript_Internal_AttachedScript_scalar_deleting_dtor(&data, 0);
        }
    }
};

struct ScatterEntry {
    uint64_t key;
    SmallSharedArray value;
    ScatterEntry* next;

    __forceinline ~ScatterEntry() {
        next = 0;
    }
};

struct ExtractFunctor {
    SmallSharedArray* outValue;
};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool ConditionalRemoveAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, ExtractFunctor* pred);
};

// src: PC_PDB_2019 0x14274eef0
bool ScatterTable::ConditionalRemoveAt(ScatterEntry* apTable, uint32_t auiHashValue, const uint64_t* arKey, ExtractFunctor* arFunctor) {
    bool removed = false;
    if (apTable) {
        ScatterEntry* cur = &apTable[auiHashValue & (capacity - 1)];
        if (cur->next) {
            ScatterEntry* prev = 0;
            do {
                if (cur->key == *arKey) {
                    *arFunctor->outValue = cur->value;
                    ScatterEntry* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry();
                    } else {
                        cur->~ScatterEntry();
                        memcpy_s(cur, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSTSmallSharedArray_BSScript_BSScriptInternalVirtualMachine

// @f4 0x14274f010  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine {
extern void* BSTSmartPointer_operator_assign_BSScript_EventRelay(void* dst, const void* src);
extern void BSTScatterTableEntry_dtor_EventRelay(void* entry);

struct SmartPtr {
    void* ptr;
    __forceinline SmartPtr& operator=(const SmartPtr& o) {
        BSTSmartPointer_operator_assign_BSScript_EventRelay(this, &o);
        return *this;
    }
};

struct ScatterEntry {
    uint64_t key;
    SmartPtr value;
    ScatterEntry* next;

    __forceinline ~ScatterEntry() {
        BSTScatterTableEntry_dtor_EventRelay(this);
    }
};

struct ExtractFunctor {
    SmartPtr* outValue;
};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool ConditionalRemoveAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, ExtractFunctor* pred);
};

// src: PC_PDB_2019 0x14274f010
bool ScatterTable::ConditionalRemoveAt(ScatterEntry* apTable, uint32_t auiHashValue, const uint64_t* arKey, ExtractFunctor* arFunctor) {
    bool removed = false;
    if (apTable) {
        ScatterEntry* cur = &apTable[auiHashValue & (capacity - 1)];
        if (cur->next) {
            ScatterEntry* prev = 0;
            do {
                if (cur->key == *arKey) {
                    *arFunctor->outValue = cur->value;
                    ScatterEntry* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry();
                    } else {
                        cur->~ScatterEntry();
                        memcpy_s(cur, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine

// @f4 0x14274f120  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSTSmartPointer_BSScript_Stack_BSScriptInternalVirtualMachine_2 {
struct HandleMapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HandleMapEntry* next;
};

struct HandleMap
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    HandleMapEntry* sentinel;
};

void BSTScatterTableEntry_scalar_deleting_dtor_BSScript_Stack(HandleMapEntry* entry, int flags);

// src: reasoned name (removes the entry with the given key from a chained hash map)
bool RemoveHandleMapEntryByKey(HandleMap* map, HandleMapEntry* apTable, uint32_t auiHashValue, const uint32_t* arKey)
{
    bool removed = false;
    if (apTable) {
        HandleMapEntry* entry = &apTable[auiHashValue & (map->capacity - 1)];
        if (entry->next) {
            HandleMapEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    HandleMapEntry* next = entry->next;
                    if (next == map->sentinel) {
                        if (previous)
                            previous->next = map->sentinel;
                        BSTScatterTableEntry_scalar_deleting_dtor_BSScript_Stack(entry, 0);
                    } else {
                        BSTScatterTableEntry_scalar_deleting_dtor_BSScript_Stack(entry, 0);
                        memcpy_s(entry, sizeof(HandleMapEntry), next, sizeof(HandleMapEntry));
                        next->next = 0;
                    }
                    ++map->freeCount;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != map->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSTSmartPointer_BSScript_Stack_BSScriptInternalVirtualMachine_2

// @f4 0x14274f210  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSTSmallSharedArray_BSScript_BSScriptInternalVirtualMachine_2 {
extern void BSScript_Internal_AttachedScript_scalar_deleting_dtor(void* elem, unsigned int flags);

struct SmallSharedArray {
    uint32_t size;
    uint32_t unk04;
    uint64_t data;

    __forceinline ~SmallSharedArray() {
        if (size == 1) {
            BSScript_Internal_AttachedScript_scalar_deleting_dtor(&data, 0);
        }
    }
};

struct ScatterEntry {
    uint64_t key;
    SmallSharedArray value;
    ScatterEntry* next;

    __forceinline ~ScatterEntry() {
        next = 0;
    }
};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool ConditionalRemoveAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, AlwaysMatch* pred);
};

// src: PC_PDB_2019 0x14274f210
bool ScatterTable::ConditionalRemoveAt(ScatterEntry* apTable, uint32_t auiHashValue, const uint64_t* arKey, AlwaysMatch* arFunctor) {
    bool removed = false;
    if (apTable) {
        ScatterEntry* cur = &apTable[auiHashValue & (capacity - 1)];
        if (cur->next) {
            ScatterEntry* prev = 0;
            do {
                if (cur->key == *arKey) {
                    ScatterEntry* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry();
                    } else {
                        cur->~ScatterEntry();
                        memcpy_s(cur, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSTSmallSharedArray_BSScript_BSScriptInternalVirtualMachine_2

// @f4 0x14274f310  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine_2 {

extern void BSTScatterTableEntry_dtor_EventRelay(ScatterTableEntry* entry);   // entry destructor

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* apTable, uint32_t auiHashValue, const uint64_t* arKey)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        BSTScatterTableEntry_dtor_EventRelay(entry);
                    } else {
                        BSTScatterTableEntry_dtor_EventRelay(entry);
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine_2

// @f4 0x14274f400  bscore/bsthashmap.h:244
namespace ns_BSTHashMapBase_ConditionalRemoveAt_BSFixedString {
struct HashTable;

void BSCRC32_GenerateCRC_uint64(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_ConditionalRemoveAt_ObjectTypeInfo(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(hash, key, 0);
        return BSTScatterTableKernel_ConditionalRemoveAt_ObjectTypeInfo(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_ConditionalRemoveAt_BSFixedString(TableOwner* owner, void* const& arKey, void*& arFunctor)
{
    return owner->table.Lookup(arKey, arFunctor);
}
}   // namespace ns_BSTHashMapBase_ConditionalRemoveAt_BSFixedString

// @f4 0x14274f460  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_ObjectTypeInfo {
extern "C" {
    void __fastcall BSFixedString_dtor(void* str);
}

struct ObjectTypeInfo {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct VirtualMachine {
    uint8_t pad00[0x228];
    ObjectTypeInfo** arr;
};

struct MatchFn {
    VirtualMachine* owner;
    uint32_t idx;
};

struct Entry {
    uint64_t key;
    ObjectTypeInfo* val;
    Entry* next;

    __forceinline void DestroyEntry() {
        ObjectTypeInfo* v = val;
        next = 0;
        if (v) {
            if (_InterlockedExchangeAdd(&v->refCount, -1) - 1 == 0) {
                v->Destroy(1);
            }
        }
        BSFixedString_dtor(&key);
    }
};

struct Table {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    Entry* sentinel;

    // Removes a scatter-table entry whose value matches the functor target and releases its references.
    // src: PC_PDB_2019 0x14274f460
    bool ConditionalRemoveAt(Entry* entries, uint32_t hash, const uint64_t& key, MatchFn& matchFn);
};

bool Table::ConditionalRemoveAt(Entry* apTable, uint32_t auiHashValue, const uint64_t& arKey, MatchFn& arFunctor) {
    bool removed = false;
    if (apTable) {
        Entry* cur = &apTable[auiHashValue & (capacity - 1)];
        if (cur->next) {
            uint64_t k = arKey;
            Entry* prev = 0;
            do {
                if (cur->key == k) {
                    removed = (cur->val == arFunctor.owner->arr[arFunctor.idx]);
                    if (removed) {
                        Entry* sent = sentinel;
                        Entry* next = cur->next;
                        if (next == sent) {
                            if (prev) {
                                prev->next = sent;
                            }
                            cur->DestroyEntry();
                        } else {
                            cur->DestroyEntry();
                            memcpy_s(cur, sizeof(Entry), next, sizeof(Entry));
                            next->next = 0;
                        }
                        ++freeCount;
                    } else {
                        cur = sentinel;
                    }
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_ObjectTypeInfo

// @f4 0x14274f5c0  bscore/BSTScatterTable.h:1167
namespace ns_BSTScatterTableBase_ConditionalRemoveAtImpl_BSFixedString {
struct Entry;
struct LookupOwner;


struct PointerTable
{
    uint32_t growthPolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;

    bool BSTScatterTableKernel_ConditionalRemoveAt_ObjectTypeInfo(Entry* storage, uint32_t hash, const void* const& key,
                       const LookupKey& lookup);
    bool BSTScatterTableBase_ConditionalRemoveAtImpl_BSFixedString(const void* const& key, const LookupKey& lookup);
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const void* key, uint32_t seed);

bool PointerTable::BSTScatterTableBase_ConditionalRemoveAtImpl_BSFixedString(const void* const& aKey, const LookupKey& arFunctor)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_ObjectTypeInfo(entries, hash, aKey, arFunctor);
}
}   // namespace ns_BSTScatterTableBase_ConditionalRemoveAtImpl_BSFixedString

// @f4 0x14274f620  bscore/BSTScatterTable.h:1200
namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_RemoveAllEventRelaysFunctor {
struct Entry {
  unsigned __int64 key;
  struct EventRelay *value;
  Entry *next;
};
extern void BSCRC32_GenerateCRC_uint64(unsigned &, unsigned __int64, unsigned);
extern void *BSTSmartPointer_operator_assign_BSScript_EventRelay(void *, void *);
extern void BSTScatterTableBase_KillTable_TargetList(void *, void (*)(void *, void *), bool);
extern void BSTScatterTableKernel_NoOpFunctor_TargetList(void *, void *);
extern void BSScript_Internal_EventRelay_RemoveAllRelays(void *, const void *);

struct InnerTable {
  unsigned policy, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *pTable;
  unsigned size() const { return capacity - freeCount; }
  bool empty() const { return size() == 0; }
};
struct EventRelay {
  long references;
  long pad[3];
  InnerTable table;
};
struct BSTSmartPointerObject;
struct RemoveAllEventRelaysFunctor {
  const BSTSmartPointerObject &kDestObj;
  bool operator()(const unsigned __int64 &, EventRelay *const &value) {
    if (value)
      BSScript_Internal_EventRelay_RemoveAllRelays(value, &kDestObj);
    return !value || value->table.empty();
  }
};
static inline bool IsEmpty(Entry *p, Entry *end) { return p < end && !p->next; }
static inline Entry *Seek(Entry *p, Entry *end) {
  while (IsEmpty(p, end))
    ++p;
  return p;
}
struct Cursor {
  Entry *p, *limit;
  Cursor() : p(0), limit(0) {}
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer;
template <class K> struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class Storage, class Hash, class Alloc,
          unsigned Alignment>
struct BSTScatterTableTraits;
typedef BSTSmartPointer<EventRelay, BSTSmartPointerIntrusiveRefCount> EntryPtr;
typedef BSTScatterTableEntry<unsigned __int64, EntryPtr,
                             BSTScatterTableDefaultKVStorage>
    TableEntry;
typedef BSTScatterTableTraits<unsigned __int64, EntryPtr,
                              BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<unsigned __int64>,
                              BSTScatterTableHeapAllocator<TableEntry>, 8>
    TableTraits;
template <class Traits> class BSTScatterTableBase {
public:
  unsigned policy, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *pTable;
  template <class Predicate> void ConditionalRemoveImpl(Predicate &aFunctor);
};
template <>
template <>
// src: PC_PDB_2019 0x14274f620
void BSTScatterTableBase<TableTraits>::ConditionalRemoveImpl(
    RemoveAllEventRelaysFunctor &aFunctor) {
  Entry *first = 0, *bound = 0;
  if (pTable) {
    bound = pTable + capacity;
    first = Seek(pTable, bound);
  }
  Cursor iter;
  iter.p = first;
  iter.limit = bound;
  Entry *&curr = iter.p;
  Entry *limit = iter.limit;
  Entry *end = pTable ? pTable + capacity : 0;
  while (curr != end) {
    if (aFunctor(curr->key, curr->value)) {
      Entry *following = curr;
      if (curr) {
        Entry *next = curr->next;
        if (next) {
          Entry *removed;
          if (next == sentinel) {
            unsigned hash;
            BSCRC32_GenerateCRC_uint64(hash, curr->key, 0);
            Entry *chain = pTable + (hash & (capacity - 1));
            if (chain != curr) {
              while (chain->next != curr)
                chain = chain->next;
              chain->next = sentinel;
            }
            removed = curr;
          } else {
            curr->key = next->key;
            BSTSmartPointer_operator_assign_BSScript_EventRelay(&curr->value, &next->value);
            curr->next = next->next;
            removed = next;
            if (next >= curr)
              goto clearEntry;
          }
          ++following;
        clearEntry:
          removed->next = 0;
          EventRelay *entry = removed->value;
          if (entry) {
            if (!_InterlockedDecrement(&entry->references)) {
              BSTScatterTableBase_KillTable_TargetList(&entry->table, BSTScatterTableKernel_NoOpFunctor_TargetList, true);
              MemoryManager::Instance().Deallocate(entry, false);
            }
          }
          ++freeCount;
        }
        following = Seek(following, limit);
      }
      curr = following;
    } else {
      do {
        ++curr;
      } while (IsEmpty(curr, limit));
    }
  }
}
}   // namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_RemoveAllEventRelaysFunctor

// @f4 0x14274fad0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_BSScript {
namespace BSScript {
class Variable;
}
extern void BSScript_Variable_Assign(BSScript::Variable*, const BSScript::Variable&);

namespace BSScript {
class Variable {
    union TypeInfo {
        unsigned __int64 raw;
        unsigned kind;
        TypeInfo() : raw(0) { kind = 0; }
    } type;
    unsigned __int64 value;

public:
    Variable() : value(0) {}
};
}

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class Arg> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, Arg aP0);
};

template<> template<>
// src: PC_PDB_2019 0x14274fad0
void BSTArray<BSScript::Variable, BSTArrayHeapAllocator>::ConstructItems<const BSScript::Variable&>(
    unsigned aiStartIndex, unsigned aiCount, const BSScript::Variable& aP0)
{
    BSScript::Variable* next = static_cast<BSScript::Variable*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next) {
        if (next) {
            new (next) BSScript::Variable;
            BSScript_Variable_Assign(next, aP0);
        }
    }
}
}   // namespace ns_BSTArray_ConstructItems_BSScript

// @f4 0x14274fb70  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_BSScriptInternalVirtualMachine {
namespace BSScript { class Object; }
extern void BSScript_Object_IncRef(BSScript::Object* object) throw();
struct BSTSmartPointerIntrusiveRefCount;

template<class T, class Policy>
class BSTSmartPointer {
public:
    explicit BSTSmartPointer(T* object) : ptr(object) {
        if (ptr)
            BSScript_Object_IncRef(ptr);
    }
private:
    T* ptr;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<class T, class Allocator>
template<class P>
// src: PC_PDB_2019 0x14274fb70
void BSTArray<T, Allocator>::ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0) {
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) T(aP0);
}

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;
template void BSTArray<ObjectPtr, BSTArrayHeapAllocator>::ConstructItems(unsigned, unsigned, BSScript::Object*);
}   // namespace ns_BSTArray_ConstructItems_BSScriptInternalVirtualMachine

// @f4 0x14274fbd0  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_Internal {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown_Allocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_Allocator* allocator;
};

class Unknown_ScrapArray;

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);
void BSTArray_BSScript_Internal_CodeTasklet_BSScrapArrayAllocator_SetSize(Unknown_ScrapArray* array, uint32_t count);

// A position in an array.
template <class T>
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSScrapArray of pointers.
class Unknown_ScrapArray {
public:
    void** Data() const { return static_cast<void**>(allocator.data); }

    void Push(void* const& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 8);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (&Data()[index]) void*(item);
        }
    }

    Unknown_Allocator allocator;
    BSTArrayBase base;
};

// A BSTArray of pointers on the heap allocator.
class Unknown_Array {
public:
    void** Data() const { return static_cast<void**>(allocator.data); }

    Unknown_Iterator<void*> begin() const
    {
        void** first = nullptr;
        if (base.size) {
            first = Data();
        }
        return Unknown_Iterator<void*>(first);
    }
    Unknown_Iterator<void*> end() const
    {
        void** last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown_Iterator<void*>(last);
    }

    bool CopyTo(Unknown_ScrapArray& other) const;

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Copies this array into the other one, growing the other one when it is shorter.
bool Unknown_Array::CopyTo(Unknown_ScrapArray& arDestArray) const
{
    if (arDestArray.base.size >= base.size) {
        uint32_t i = 0;
        for (auto& item : *this) {
            arDestArray.Data()[i++] = item;
        }
        BSTArray_BSScript_Internal_CodeTasklet_BSScrapArrayAllocator_SetSize(&arDestArray, base.size);
        return true;
    }
    if (arDestArray.allocator.capacity < base.size) {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &arDestArray.allocator;
        if (!BSTArrayBase_SetAllocSize(&arDestArray.base, functor, arDestArray.allocator.capacity, base.size, 8)) {
            return false;
        }
    }
    uint32_t i = 0;
    uint32_t count = arDestArray.base.size;
    for (auto& item : *this) {
        if (i < count) {
            arDestArray.Data()[i++] = item;
        } else {
            arDestArray.Push(item);
        }
    }
    return true;
}
}   // namespace ns_BSTArray_CopyTo_Internal

// @f4 0x14274fd60  bscore/bsthashmap.inl:35
namespace ns_BSTHashMapBase_CopyTo_BSScript {
struct Node
{
    uint64_t pad;
    uint64_t member;
};

void BSTScatterTableKernel_NoOpFunctor_BSScript_Stack_BSTScatterTableScrapAllocator(void* member);
void BSTScatterTableBase_KillTable_BSScript_Stack_BSTScatterTableScrapAllocator(void* member, void (*callback)(void*), bool flag);
void BSTScatterTableBase_ForEachImpl_Stack_BSTDefaultScrapScatterTable(void* member, Node** other);

void BSTHashMapBase_CopyTo_BSScript(Node* dest, Node* arRhs)
{
    if (dest != arRhs)
    {
        BSTScatterTableBase_KillTable_BSScript_Stack_BSTScatterTableScrapAllocator(&arRhs->member, BSTScatterTableKernel_NoOpFunctor_BSScript_Stack_BSTScatterTableScrapAllocator, true);
        Node* source = arRhs;
        BSTScatterTableBase_ForEachImpl_Stack_BSTDefaultScrapScatterTable(&dest->member, &source);
    }
}
}   // namespace ns_BSTHashMapBase_CopyTo_BSScript

// @f4 0x14274fdb0  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_BSScriptInternalVirtualMachine {
namespace BSScript {
    // A script value: its type and its data.
    class Variable {
    public:
        Variable& operator=(const Variable& arRHS)
        {
            Assign(arRHS);
            return *this;
        }

    private:
        void Assign(const Variable& arRHS);

        uint64_t uiType;
        uint64_t uiValue;
    };
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x14274fdb0
template <>
template <>
bool BSTArray<BSScript::Variable, BSTArrayHeapAllocator>::CopyTo<BSScript::Variable, BSScrapArrayAllocator>(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size) {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    } else {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size ||
            arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&arDestArray), uiCapacity, size, sizeof(BSScript::Variable))) {
            const uint32_t uiDestSize = arDestArray.size;
            uint32_t uiIndex = 0;
            for (auto& rItem : *this) {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_BSTArray_CopyTo_BSScriptInternalVirtualMachine

// @f4 0x14274ff00  bscore/bstarrayalg.h:226
namespace ns_Find_ArrayEqualFunctor_BSTObjectArenaScrapAlloc_32_BSTObjectArena {
// Segmented dword array: blocks of 32 dwords, the next block's address stored right after the last slot.
// src: reasoned layout (block walk at +0x100, cursors at +0x28/+0x30)
struct DwordBlock {
    uint32_t items[32];
    DwordBlock* next;
};

struct SegmentIterator {
    uint32_t* current;
    DwordBlock* block;

    SegmentIterator(uint32_t* position, DwordBlock* owner) : current(position), block(owner) {}
    SegmentIterator(const SegmentIterator& other) : current(other.current), block(other.block) {}
};

struct SegmentedDwordArray {
    void* unk00;
    DwordBlock* readBlock;
    void* unk10;
    DwordBlock* lastBlock;
    void* unk20;
    uint32_t* writeCursor;
    uint32_t* readCursor;

    inline uint32_t* Normalize(uint32_t* position) const
    {
        DwordBlock* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (uint32_t*)block->next;
        }
        return position;
    }

    inline SegmentIterator Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator(Normalize(writeCursor), 0)
                                         : SegmentIterator(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element equal to *value in read order, -1 when absent)
int SegmentedDwordArray_IndexOf(SegmentedDwordArray* arObjectArena, const uint32_t* arValue)
{
    int index = 0;
    SegmentIterator it = arObjectArena->Begin();
    uint32_t* end = arObjectArena->Normalize(arObjectArena->writeCursor);
    uint32_t* current = it.current;
    DwordBlock* block = it.block;
    while (current != end) {
        if (*current == *arValue)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (uint32_t*)block;
        }
    }
    return -1;
}
}   // namespace ns_Find_ArrayEqualFunctor_BSTObjectArenaScrapAlloc_32_BSTObjectArena

// @f4 0x14274ffe0  bscore/bstarrayalg.h:197
namespace ns_Find_BSScript_StatsEvent_ArrayEqualFunctor {
struct SearchArray
{
    void** entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

int Find_BSScript_StatsEvent(SearchArray* arArray, SearchValue* arValue, uint32_t aiStartIndex)
{
    uint32_t count = arArray->count;
    int result = -1;
    for (; aiStartIndex < count; ++aiStartIndex)
    {
        if (result != -1)
            break;
        if (arArray->entries[aiStartIndex] == arValue->value)
            result = (int)aiStartIndex;
    }
    return result;
}
}   // namespace ns_Find_BSScript_StatsEvent_ArrayEqualFunctor

// @f4 0x142750030  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSScript_StatsEvent {
struct BSTEventSinkBSScript_StatsEvent;  // BSTEventSink<BSScript::StatsEvent>

// BSTArray<BSTEventSink<BSScript::StatsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSScript_StatsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find(BSTEventSinkBSScript_StatsEventPtrArray& arArray, BSTEventSinkBSScript_StatsEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSScript_StatsEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSScript_StatsEvent

// @f4 0x142750080  bscore/bstarrayalg.h:197
namespace ns_Find_BSTSmartPointer_BSScript_ObjectTypeInfo_BSTSmartPointerIntrusiveRefCount_ArrayEqualFunctor {
struct Resource;
struct ResourceArray
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase length;

    int32_t Find_BSTSmartPointer_BSScript_ObjectTypeInfo_BSTSmartPointerIntrusiveRefCount_ArrayEqualFunctor(Resource* const& resource, uint32_t start) const;
};

int32_t ResourceArray::Find_BSTSmartPointer_BSScript_ObjectTypeInfo_BSTSmartPointerIntrusiveRefCount_ArrayEqualFunctor(Resource* const& arValue, uint32_t aiStartIndex) const
{
    int32_t found = -1;
    for (uint32_t index = aiStartIndex; index < length.size && found == -1; ++index)
    {
        if (static_cast<Resource* const*>(storage.data)[index] == arValue)
            found = index;
    }
    return found;
}
}   // namespace ns_Find_BSTSmartPointer_BSScript_ObjectTypeInfo_BSTSmartPointerIntrusiveRefCount_ArrayEqualFunctor

// @f4 0x1427500d0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTSmartPointer_BSScript_ObjectTypeInfo_BSTSmartPointerIntrusiveRefCount_BSTArray {
// Find<BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator,BSTSmartPointer<BSScript::ObjectTypeInfo,BSTSmartPointerIntrusiveRefCount> >  // src: PDB 1.10.155

struct BSScriptObjectTypeInfo;

struct ScriptTypeInfoPointer {
    BSScriptObjectTypeInfo* pPtr;  // src: PDB 1.10.155
};

struct ScriptTypeInfoArray {
    ScriptTypeInfoPointer* pBuffer;  // src: PDB 1.10.155
    uint64_t allocatorData;
    uint32_t iSize;  // src: PDB 1.10.155
};

unsigned int Find_BSTSmartPointer_BSScript_ObjectTypeInfo_BSTSmartPointerIntrusiveRefCount_BSTArray(const ScriptTypeInfoArray* arArray, const ScriptTypeInfoPointer* arValue)
{
    uint32_t iSize = arArray->iSize;
    uint32_t result = 0xFFFFFFFFu;
    uint32_t index = 0;
    if (iSize != 0)
    {
        uint64_t byteOffset = 0;
        do
        {
            if (result != 0xFFFFFFFFu)
                break;
            if (*(BSScriptObjectTypeInfo**)((const char*)arArray->pBuffer + byteOffset) == arValue->pPtr)
                result = index;
            ++index;
            byteOffset += sizeof(BSScriptObjectTypeInfo*);
        } while (index < iSize);
    }
    return result;
}
}   // namespace ns_Find_BSTSmartPointer_BSScript_ObjectTypeInfo_BSTSmartPointerIntrusiveRefCount_BSTArray

// @f4 0x142750130  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_2b59ae28 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int BSScriptInternalVirtualMachine_lambda_2b59ae28_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_lambda_2b59ae28(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = BSScriptInternalVirtualMachine_lambda_2b59ae28_operator_call(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_2b59ae28

// @f4 0x1427501a0  bscore/bstsmallsharedarray.h:201
namespace ns_BSTSmallSharedArray_ForEach_lambda_2f92f184 {
namespace std {
    __declspec(dllimport, noreturn) void _Xbad_function_call();
}

struct Callable {
    virtual void _Copy();
    virtual void _Move();
    virtual uint32_t _Do_call(uint64_t* value);
};

struct FunctionState {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Callable* target;
};

struct FunctionWrapper {
    FunctionState* state;
};

union ValueData {
    uint64_t value;
    uint64_t* values;
};

struct ValueList {
    uint32_t count;
    ValueData data;
};

void BSTSmallSharedArray_ForEach_lambda_2f92f184(ValueList* list, FunctionWrapper* arFunctor)
{
    uint32_t count = list->count;
    uint64_t* values = count > 1 ? list->data.values : &list->data.value;

    uint32_t result = 1;
    for (uint32_t i = 0; i < list->count; ++i)
    {
        if (result != 1)
            break;

        uint64_t masked = values[i];
        FunctionState* state = arFunctor->state;
        uint64_t arg = masked & ~1ULL;
        Callable* target = state->target;
        if (target == 0)
            std::_Xbad_function_call();

        result = target->_Do_call(&arg);
    }
}
}   // namespace ns_BSTSmallSharedArray_ForEach_lambda_2f92f184

// @f4 0x142750250  bscore/bstscrapset.h:82
namespace ns_BSTScrapSet_unsigned_int64_ForEach_lambda_51394d9e {
// src: reasoned name unknown; kept as the placeholder.
// In-order walk of a B-tree node: each child subtree (BSTBTreePolicy_IterateNode_lambda_51394d9e, which returns 1 to go on), then each item,
// which is handed to the visitor's second virtual function.

class ObjectBindPolicy
{
public:
    virtual void v00();
    virtual void Visit(void* item);
};

struct VirtualMachine
{
    uint8_t unk00[0x98];
    ObjectBindPolicy* visitor;
};

struct Holder
{
    VirtualMachine* target;
};

// The walk's functor, passed by value.
struct Walker
{
    Holder* holder;
};

struct Node
{
    void* items[6];
    Node* children[7];
    uint32_t count;
};

int BSTBTreePolicy_IterateNode_lambda_51394d9e(Node* node, Walker* walker);

struct Tree
{
    void* unk00;
    void* unk08;
    Node* root;

    void BSTScrapSet_unsigned_int64_ForEach_lambda_51394d9e(Holder* holder);
};

void Tree::BSTScrapSet_unsigned_int64_ForEach_lambda_51394d9e(Holder* arFunctor)
{
    Walker walker = { arFunctor };
    Node* node = root;
    if (!node)
        return;
    uint32_t count = node->count;
    if (!count)
        return;
    Node** child = node->children;
    void** item = node->items;
    do
    {
        if (*child && BSTBTreePolicy_IterateNode_lambda_51394d9e(*child, &walker) != 1)
            return;
        walker.holder->target->visitor->Visit(*item);
        ++child;
        ++item;
    } while (--count);
    if (*child)
        BSTBTreePolicy_IterateNode_lambda_51394d9e(*child, &walker);
}
}   // namespace ns_BSTScrapSet_unsigned_int64_ForEach_lambda_51394d9e

// @f4 0x1427503b0  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_7749ac39 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int BSScriptInternalVirtualMachine_lambda_7749ac39_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_lambda_7749ac39(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = BSScriptInternalVirtualMachine_lambda_7749ac39_operator_call(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_7749ac39

// @f4 0x142750420  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_7f79f4e6 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int BSScriptInternalVirtualMachine_lambda_7f79f4e6_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_lambda_7f79f4e6(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = BSScriptInternalVirtualMachine_lambda_7f79f4e6_operator_call(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_7f79f4e6

// @f4 0x142750490  bscore/bstsmallsharedarray.h:201
namespace ns_BSTSmallSharedArray_ForEach_BSScript_Internal_AttachedScript_BSScriptInternalVirtualMachine {
// BSTSmallSharedArray_ForEach_BSScript_Internal_AttachedScript_BSScriptInternalVirtualMachine: hands each element of a small array to BSScriptInternalVirtualMachine_lambda_930cba5d_operator_call with the visitor, in order, while it answers 1
// (go on); returns the last answer (1 for an empty array). The array keeps a single element in place and more on the
// heap. The array, its elements and the visitor are private stand-ins in own words.

struct AttachedScript
{
    uint8_t unknown000[0x8];
};

class ElementVisitor;

uint32_t BSScriptInternalVirtualMachine_lambda_930cba5d_operator_call(ElementVisitor& visitor, AttachedScript* element);

struct SmallArray
{
    uint32_t BSTSmallSharedArray_ForEach_BSScript_Internal_AttachedScript_BSScriptInternalVirtualMachine(ElementVisitor& visitor);

    AttachedScript* data() { return count > 1 ? heapElements : &localElement; }

    uint32_t count;
    union
    {
        AttachedScript* heapElements;
        AttachedScript localElement;
    };
};

uint32_t SmallArray::BSTSmallSharedArray_ForEach_BSScript_Internal_AttachedScript_BSScriptInternalVirtualMachine(ElementVisitor& arFunctor)
{
    AttachedScript* elements = data();
    uint32_t result = 1;
    for (uint32_t i = 0; i < count && result == 1; ++i)
        result = BSScriptInternalVirtualMachine_lambda_930cba5d_operator_call(arFunctor, &elements[i]);
    return result;
}
}   // namespace ns_BSTSmallSharedArray_ForEach_BSScript_Internal_AttachedScript_BSScriptInternalVirtualMachine

// @f4 0x142750500  bscore/bstsmallsharedarray.h:212
namespace ns_BSTSmallSharedArray_ForEach_BSScript_Internal_AttachedScript_BSScriptInternalVirtualMachine_2 {
// BSTSmallSharedArray_ForEach_BSScript_Internal_AttachedScript_BSScriptInternalVirtualMachine_2: hands each element of a small array to BSScriptInternalVirtualMachine_lambda_930cba5d_operator_call with the visitor, in order, while it answers 1
// (go on); returns the last answer (1 for an empty array). The array keeps a single element in place and more on the
// heap. The array, its elements and the visitor are private stand-ins in own words.

struct AttachedScript
{
    uint8_t unknown000[0x8];
};

class ElementVisitor;

uint32_t BSScriptInternalVirtualMachine_lambda_930cba5d_operator_call(ElementVisitor& visitor, AttachedScript* element);

struct SmallArray
{
    uint32_t BSTSmallSharedArray_ForEach_BSScript_Internal_AttachedScript_BSScriptInternalVirtualMachine_2(ElementVisitor& visitor);

    AttachedScript* data() { return count > 1 ? heapElements : &localElement; }

    uint32_t count;
    union
    {
        AttachedScript* heapElements;
        AttachedScript localElement;
    };
};

uint32_t SmallArray::BSTSmallSharedArray_ForEach_BSScript_Internal_AttachedScript_BSScriptInternalVirtualMachine_2(ElementVisitor& arFunctor)
{
    AttachedScript* elements = data();
    uint32_t result = 1;
    for (uint32_t i = 0; i < count && result == 1; ++i)
        result = BSScriptInternalVirtualMachine_lambda_930cba5d_operator_call(arFunctor, &elements[i]);
    return result;
}
}   // namespace ns_BSTSmallSharedArray_ForEach_BSScript_Internal_AttachedScript_BSScriptInternalVirtualMachine_2

// @f4 0x1427505f0  bscore/bstsmallsharedarray.h:201
namespace ns_BSTSmallSharedArray_ForEach_lambda_b22c91e9 {
extern "C" void BSScript_Object_DumpVarsPointingAtObjToLog(void* aObject, const char* apLinePrefix, void* aFunctor, void* arLogger);
extern "C" const char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s[];

struct AttachedScriptArray {
    uint32_t uiSize;
    union { void* pExternalStorage; unsigned char InternalStorage[8]; };
};
struct BSStaticStringT64 { char Buffer[64]; char* pString; };
struct VirtualMachine { char pad[0x80]; void* rkErrorLogger; };
struct DumpVarsFunctor { void* aObject; VirtualMachine* thisPtr; BSStaticStringT64* indentedPrefix; };

// src: PC_PDB_2019 0x1427505f0
__int64 BSTSmallSharedArray_ForEach_lambda_b22c91e9(const AttachedScriptArray* thisPtr, const DumpVarsFunctor& arFunctor)
{
    unsigned __int64* items = (thisPtr->uiSize > 1)
        ? (unsigned __int64*)thisPtr->pExternalStorage
        : (unsigned __int64*)thisPtr->InternalStorage;

    for (uint32_t i = 0; i < thisPtr->uiSize; ++i) {
        unsigned __int64 obj = items[i] & 0xFFFFFFFFFFFFFFFEULL;
        if (obj) {
            const char* text = "";
            if (arFunctor.indentedPrefix->pString)
                text = arFunctor.indentedPrefix->pString;
            BSScript_Object_DumpVarsPointingAtObjToLog((void*)obj, str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s ? text : text, arFunctor.aObject, arFunctor.thisPtr->rkErrorLogger);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTSmallSharedArray_ForEach_lambda_b22c91e9

// @f4 0x142750690  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_bc0ddda2 {
extern "C" void BSScript_Variable_PreSave(void* self, void* arg);

struct Cls {
    void** data;
    uint64_t unk08;
    uint32_t size;
    uint32_t unk14;
};

extern "C" uint32_t BSTArray_ForEach_lambda_bc0ddda2(Cls* self, void** functor)
{
    void** begin;
    if (self->size == 0) {
        begin = nullptr;
    } else {
        begin = self->data;
    }
    void** end;
    if (self->size == 0) {
        end = nullptr;
    } else {
        end = self->data + self->size;
    }
    while (begin != end) {
        void* item = *begin;
        if (item != nullptr) {
            void* arg = *functor;
            void* rdx;
            if (arg != nullptr) {
                rdx = static_cast<uint8_t*>(arg) + 0x18;
            } else {
                rdx = nullptr;
            }
            BSScript_Variable_PreSave(static_cast<uint8_t*>(item) + 8, rdx);
        }
        ++begin;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_lambda_bc0ddda2

// @f4 0x142750790  bscore/bstset.h:95
namespace ns_BSTSetBase_ForEach_BSFixedString {
extern "C" void BSScript_Internal_BuildReloadListFunctor_ProcessType(void* ctx, const uint64_t* key);
struct Entry {
    uint64_t key;
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;

    Iter(Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table {
    uint8_t pad0[0xC];
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry* entries;

    Iter Begin() const {
        return Iter(entries, cap);
    }

    Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry callback.
// src: PC_PDB_2019 0x142750790
void TraverseEntries(Table* table, void* arFunctor) {
    Iter it = table->Begin();
    Entry* end = table->End();
    while (it.cur != end) {
        BSScript_Internal_BuildReloadListFunctor_ProcessType(arFunctor, &it.cur->key);
        it.Advance();
    }
}
}   // namespace ns_BSTSetBase_ForEach_BSFixedString

// @f4 0x142750840  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_FunctionMessage_DumpEmptyWaitingCallsFunctor {

template <class T>
struct BSTScrapSet {
    struct Entry {};
};

template <class Key, class Value, class Entry, class Alloc, uint32_t Size, bool Flag>
struct BSTBTreePolicy {
    bool SetAtImpl(const Key& key, const Value& value);

    bool SetAt(Key key) {
        return SetAtImpl(key, key);
    }
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* ptr;
};

namespace BSScript {
    class ErrorLogger {};

    class Stack;

    namespace Internal {
        class IFuncCallQuery {};

        struct FunctionMessage {
            uint32_t type;
            uint32_t pad04;
            BSTSmartPointer<Stack> stack;
            BSTSmartPointer<IFuncCallQuery> funcQuery;
        };
    }

    class Stack {
    public:
        void DumpDebugInfo(
            const BSTSmartPointer<Internal::IFuncCallQuery>& funcQuery,
            ErrorLogger& logger) const;

        uint8_t pad00[0x58];
        uint32_t frames;
        uint8_t pad5C[0x24];
        uint32_t stackID;
    };
}

template <class T>
struct MessageArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    T* begin() const { return base.size == 0 ? 0 : static_cast<T*>(allocator.data); }
    T* end() const { return base.size == 0 ? 0 : static_cast<T*>(allocator.data) + base.size; }
};

struct DumpEmptyWaitingCallsFunctor {
    typedef BSTBTreePolicy<uint32_t, uint32_t, BSTScrapSet<uint32_t>::Entry, BSTObjectArenaScrapAlloc, 128, false> StackSet;

    StackSet& dumpedStacks;
    BSScript::ErrorLogger& logger;

    int operator()(const BSScript::Internal::FunctionMessage& msg) const {
        if (msg.type == 1 && msg.stack.ptr->frames == 0) {
            dumpedStacks.SetAt(msg.stack.ptr->stackID);
            msg.stack.ptr->DumpDebugInfo(msg.funcQuery, logger);
        }
        return 1;
    }
};

int BSTArray_ForEach_FunctionMessage_DumpEmptyWaitingCallsFunctor(const MessageArray<BSScript::Internal::FunctionMessage>* messages,
                  DumpEmptyWaitingCallsFunctor& functor)
{
    for (const BSScript::Internal::FunctionMessage* it = messages->begin(), *last = messages->end(); it != last; ++it) {
        if (functor(*it) == 0) {
            return BSContainer::Stop;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_FunctionMessage_DumpEmptyWaitingCallsFunctor

// @f4 0x1427508e0  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_SuspendedStack_DumpEmptyWaitingCallsFunctor {
struct Entry
{
    uint64_t key;
    uint64_t value;
};

struct EntryArray
{
    Entry* data;
    uint8_t unk08[8];
    uint32_t count;
};

struct Target
{
    uint8_t unk00[0x58];
    int32_t unk58;
    uint8_t unk5c[0x24];
    int32_t unk80;
};

struct DumpEmptyWaitingCallsFunctor
{
    void* unk00;
    void* unk08;
};

void BSTBTreePolicy_SetAtImpl_uint_BSTScrapSet(void* a, int* value, int* out);
void BSScript_Stack_DumpDebugInfo_BSTSmartPointer(Target* target, uint64_t* value, void* arg);

int BSTArray_ForEach_SuspendedStack_DumpEmptyWaitingCallsFunctor(EntryArray* array, DumpEmptyWaitingCallsFunctor* functor)
{
    Entry* end = 0;
    Entry* begin = 0;
    if (array->count != 0)
    {
        begin = array->data;
        end = begin + array->count;
    }
    for (Entry* entry = begin; entry != end; ++entry)
    {
        Target* target = (Target*)entry->key;
        if (target->unk58 == 0)
        {
            int value = target->unk80;
            BSTBTreePolicy_SetAtImpl_uint_BSTScrapSet(functor->unk00, &value, &value);
            BSScript_Stack_DumpDebugInfo_BSTSmartPointer((Target*)entry->key, &entry->value, functor->unk08);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_SuspendedStack_DumpEmptyWaitingCallsFunctor

// @f4 0x142750a20  bssystem/BSTMessageQueue.h:311
namespace ns_BSTCommonStaticMessageQueue_ForEach_DumpEmptyWaitingCallsFunctor {
// A script stack that is waiting while the virtual machine runs another one.
// src: PDB 1.10.155
struct BSScriptStack
{
    unsigned char pad0[0x58];
    unsigned int uiFrames;   // 0x58
    unsigned char pad1[0x24];
    unsigned int uiStackID;  // 0x80
};

namespace BSScript
{
namespace Internal
{
// One entry of the lock-free queue: the suspended stack and the function call
// query it was suspended on. // src: PDB 1.10.155
struct SuspendedStack
{
    BSScriptStack* pStack;                 // 0x00
    unsigned char FuncCallQuery[8];        // 0x08
};

namespace
{
// src: PC_PDB_2019 0x142750a20
struct DumpEmptyWaitingCallsFunctor
{
    void* rkStacksAlreadyDumped;   // 0x00
    void* rkErrorLogger;           // 0x08
};
}   // namespace
}   // namespace Internal
}   // namespace BSScript

using BSScript::Internal::SuspendedStack;
using BSScript::Internal::DumpEmptyWaitingCallsFunctor;

// BSTLocklessQueue::PtrMultiProdCons<BSScript::Internal::SuspendedStack,256,0>:
// the 256 slots followed by the cursors, each cursor on its own 128-byte line so
// the producers and the consumer do not share it. // src: PDB 1.10.155
struct SuspendedStackQueue
{
    SuspendedStack* slots[256];            // 0x000
    volatile unsigned int uiQueueStart;    // 0x800
    unsigned int padStart[31];
    volatile unsigned int uiQueueFetched;  // 0x880
    unsigned int padFetched[31];
    volatile unsigned int uiQueueEnd;      // 0x900
    unsigned int padEnd[31];
    volatile unsigned int uiQueueAlloced;  // 0x980
};

// BSTLocklessQueue::ObjMultiProdCons<BSScript::Internal::SuspendedStack,128,0>
// src: PDB 1.10.155
struct SuspendedStackPool
{
    SuspendedStack entries[128];   // 0x000
    SuspendedStackQueue Queued;    // 0x800
};

// BSTCommonStaticMessageQueue<BSScript::Internal::SuspendedStack,128>
// src: PDB 1.10.155
struct BSTCommonStaticMessageQueue
{
    unsigned char pad0[0x80];
    unsigned char QueueBuffer[0x1c00];   // 0x080
    SuspendedStackPool* pLLQueue;        // 0x1c80

    void ForEach(DumpEmptyWaitingCallsFunctor& akFunctor) const;
};

SuspendedStack* BSTLocklessQueue_PtrMultiProdCons_Next_BSScript(SuspendedStackQueue* queue);
void BSTLocklessQueue_PtrMultiProdCons_Add_BSScript(SuspendedStackQueue* queue, SuspendedStack* item);
void BSTBTreePolicy_SetAtImpl_uint_BSTScrapSet(void* map, const unsigned int* key, const unsigned int* value);
void BSScript_Stack_DumpDebugInfo_BSTSmartPointer(BSScriptStack* stack, void* funcCallQuery, void* logger);

// Takes every entry that is queued right now out of the queue and puts it back,
// so the queue comes out in the same order it went in, and reports the stacks
// that have no frames left: those are the calls that are still waiting.
// src: PC_PDB_2019 0x142750a20
void BSTCommonStaticMessageQueue::ForEach(DumpEmptyWaitingCallsFunctor& akFunctor) const
{
    SuspendedStackPool* pLLQueue = this->pLLQueue;
    unsigned int uiQueueEndRaw = pLLQueue->Queued.uiQueueEnd;
    unsigned int uiQueueStartRaw = pLLQueue->Queued.uiQueueStart;
    int uiQueueStart = (unsigned char)uiQueueStartRaw;
    int uiQueueEnd = (unsigned char)uiQueueEndRaw;
    unsigned int uiRemaining;

    if (uiQueueEnd >= uiQueueStart)
        uiRemaining = uiQueueEnd - uiQueueStart;
    else
        uiRemaining = uiQueueEnd - uiQueueStart + 0x100;

    if (uiRemaining == 0)
        return;

    bool bHaveEntry;
    do
    {
        SuspendedStack* pSuspended = BSTLocklessQueue_PtrMultiProdCons_Next_BSScript(&this->pLLQueue->Queued);
        if (pSuspended)
        {
            if (pSuspended->pStack->uiFrames == 0)
            {
                unsigned int uiStackID = pSuspended->pStack->uiStackID;
                BSTBTreePolicy_SetAtImpl_uint_BSTScrapSet(akFunctor.rkStacksAlreadyDumped, &uiStackID, &uiStackID);
                BSScript_Stack_DumpDebugInfo_BSTSmartPointer(pSuspended->pStack, pSuspended->FuncCallQuery, akFunctor.rkErrorLogger);
            }
            bHaveEntry = true;
            BSTLocklessQueue_PtrMultiProdCons_Add_BSScript(&this->pLLQueue->Queued, pSuspended);
        }
        else
        {
            bHaveEntry = false;
        }
        --uiRemaining;
    } while (uiRemaining != 0 && bHaveEntry);

    bool bKeepRotating = true;
    while (uiRemaining != 0)
    {
        --uiRemaining;
        if (!bKeepRotating)
            break;

        SuspendedStack* pSuspended = BSTLocklessQueue_PtrMultiProdCons_Next_BSScript(&this->pLLQueue->Queued);
        if (pSuspended)
            BSTLocklessQueue_PtrMultiProdCons_Add_BSScript(&this->pLLQueue->Queued, pSuspended);
        else
            bKeepRotating = false;
    }
}
}   // namespace ns_BSTCommonStaticMessageQueue_ForEach_DumpEmptyWaitingCallsFunctor

// @f4 0x142750b60  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_FunctionMessage_PreSaveFunctor {
namespace BSContainer
{
enum ForEachResult { kContinue = 1, kStop = 0 };
}

namespace BSScript {
class IVMSaveLoadInterface;
namespace Internal {

class IFuncCallQuery
{
public:
    void PreSave(IVMSaveLoadInterface& arSaveLoadInterface) const;
};

struct FunctionMessage
{
    char pad00[0x10];
    IFuncCallQuery* spFuncCallQuery;    // 0x10
};

namespace {
struct PreSaveFunctor
{
    BSContainer::ForEachResult operator()(FunctionMessage& arMsg)
    {
        if (arMsg.spFuncCallQuery)
            arMsg.spFuncCallQuery->PreSave(*pSaveLoadInterface);
        return BSContainer::kContinue;
    }
    IVMSaveLoadInterface* pSaveLoadInterface;
};
}

struct MessageArray
{
    FunctionMessage* data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    FunctionMessage* begin() { return size == 0 ? 0 : data; }
    FunctionMessage* end() { return size == 0 ? 0 : data + size; }
};

// src: PC_PDB_2019 0x142750b60
BSContainer::ForEachResult ForEach(MessageArray* self, PreSaveFunctor& functor)
{
    FunctionMessage* it = self->begin();
    FunctionMessage* last = self->end();
    for (; it != last; ++it)
        functor(*it);
    return BSContainer::kContinue;
}

}
}
}   // namespace ns_BSTArray_ForEach_FunctionMessage_PreSaveFunctor

// @f4 0x142750bd0  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_SuspendedStack_PreSaveFunctor {
struct ScriptObject
{
	void BSScript_Internal_IFuncCallQuery_PreSave(void* a_arg);
};

struct ObjectEntry
{
	uint64_t      key;     // 00
	ScriptObject* object;  // 08
};

// Array of entries: data, capacity, size.
struct ObjectEntryArray
{
	ObjectEntry* begin() const
	{
		ObjectEntry* result = 0;
		if (size)
			result = data;
		return result;
	}
	ObjectEntry* end() const
	{
		ObjectEntry* result = 0;
		if (size)
			result = data + size;
		return result;
	}

	ObjectEntry* data;      // 00
	uint32_t     capacity;  // 08
	uint32_t     unk0C;     // 0C
	uint32_t     size;      // 10

	uint32_t BSTArray_ForEach_SuspendedStack_PreSaveFunctor(void** a_arg);
};

// src: reasoned - forwards the argument to every object in the array; always continues.
uint32_t ObjectEntryArray::BSTArray_ForEach_SuspendedStack_PreSaveFunctor(void** functor)
{
	ObjectEntry* it = begin();
	ObjectEntry* last = end();
	for (; it != last; ++it) {
		if (it->object)
			it->object->BSScript_Internal_IFuncCallQuery_PreSave(*functor);
	}
	return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_SuspendedStack_PreSaveFunctor

// @f4 0x142750c40  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_Array_PreSaveFunctor {
class Element;

extern "C" void BSScript_Array_PreSave(Element* element, void* visitor);

class PreSaveFunctor
{
public:
    void* visitorData;
    uint8_t unknown008[0x10];
    uint32_t count;
};

class ElementArray
{
public:
    Element** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t BSTArray_ForEach_Array_PreSaveFunctor(ElementArray* array, PreSaveFunctor* functor)
{
    Element** begin = array->count == 0 ? 0 : array->items;
    Element** end = array->count == 0 ? 0 : array->items + array->count;
    for (Element** element = begin; element != end; ++element)
    {
        ++functor->count;
        if (*element)
            BSScript_Array_PreSave(*element, functor->visitorData);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_Array_PreSaveFunctor

// @f4 0x142750cb0  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_Object_PreSaveFunctor {

void BSScript_Object_PreSave(void* element, void* value);

// Passes the value to every non-null element of the list.
int BSTArray_ForEach_Object_PreSaveFunctor(PointerList* list, void** functor)
{
    for (void* element : *list) {
        if (element != 0) {
            BSScript_Object_PreSave(element, *functor);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_Object_PreSaveFunctor

// @f4 0x142750d10  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_Struct_PreSaveFunctor {
class Node;
class PreSaveFunctor;

extern "C" void BSScript_Struct_PreSave(Node* node, void* context);

class PreSaveFunctor
{
public:
    void* unknown000;
    uint8_t unknown008[0xC];
    uint32_t count;
};

class NodeArray
{
public:
    uint32_t BSTArray_ForEach_Struct_PreSaveFunctor(PreSaveFunctor* processor);

    Node** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t NodeArray::BSTArray_ForEach_Struct_PreSaveFunctor(PreSaveFunctor* functor)
{
    Node** current = count == 0 ? 0 : items;
    Node** end = count == 0 ? 0 : items + count;
    for (; current != end; ++current)
    {
        ++functor->count;
        if (*current)
            BSScript_Struct_PreSave(*current, functor->unknown000);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_Struct_PreSaveFunctor

// @f4 0x142750d80  bssystem/BSTMessageQueue.h:467
namespace ns_BSTCommonLLMessageQueue_ForEach_PreSaveFunctor {
extern "C" void BSScript_Internal_IFuncCallQuery_PreSave(void* a, void* b);

struct Cls {
    uint8_t unk00[8];
    volatile long lock;
    uint8_t unk0c[4];
    uint8_t unk10[8];
    void* head;
};

struct Node {
    uint8_t unk00[0x10];
    void* unk10;
    Node* next;
};

extern "C" void BSTCommonLLMessageQueue_ForEach_PreSaveFunctor(Cls* self, void** akFunctor)
{
    long one = 1;
    bool done;
    do {
        done = _InterlockedCompareExchange(&self->lock, one, 0) == 0;
    } while (!done);
    _mm_mfence();
    Node* node = static_cast<Node*>(self->head);
    if (node != nullptr) {
        do {
            void* p = node->unk10;
            if (p != nullptr) {
                BSScript_Internal_IFuncCallQuery_PreSave(p, *akFunctor);
            }
            node = node->next;
        } while (node != nullptr);
    }
    _mm_mfence();
    _InterlockedCompareExchange(&self->lock, 0, one);
}
}   // namespace ns_BSTCommonLLMessageQueue_ForEach_PreSaveFunctor

// @f4 0x142750e00  bssystem/BSTMessageQueue.h:311
namespace ns_BSTCommonStaticMessageQueue_ForEach_PreSaveFunctor {
struct LockFreePointerRing;
namespace BSScript {
class IVMSaveLoadInterface;
namespace Internal {
class IFuncCallQuery;
}
}
void * PopPointer(LockFreePointerRing *);
void BSTCommonStaticMessageQueue_ForEach_PreSaveFunctor(int64_t a1,uint64_t *a2);
namespace BSScript {
namespace Internal {
class IFuncCallQuery {
public:
    void PreSave(BSScript::IVMSaveLoadInterface &) const;
};
}
}

void BSTLocklessQueue_PtrMultiProdCons_Add_BSScript(uint8_t *, uint8_t *);

struct Ring_BSTCommonStaticMessageQueue_ForEach_PreSaveFunctor {
    uint8_t pad0000[0x1000];
    volatile uint32_t read;
    uint8_t pad1004[0xfc];
    volatile uint32_t write;
};

void BSTCommonStaticMessageQueue_ForEach_PreSaveFunctor(int64_t self,uint64_t *akFunctor)
{
    bool v1;
    uint8_t *v2;
    Ring_BSTCommonStaticMessageQueue_ForEach_PreSaveFunctor *ring;
    uint32_t w;
    uint32_t r;
    int v3;
    int v4;
    int v5;

    ring = *(Ring_BSTCommonStaticMessageQueue_ForEach_PreSaveFunctor **)(self + 0x1c80);
    w = ring->write;
    r = ring->read;
    v3 = (uint8_t)r;
    v4 = (uint8_t)w;
    if (v4 >= v3) {
        v5 = v4 - v3;
    }
    else {
        v5 = v4 - v3 + 0x100;
    }
    if (v5 != 0) {
        do {
            v2 = ((uint8_t *)(PopPointer((LockFreePointerRing *)((uint8_t *)(*(int64_t *)(self + 0x1c80) + 0x800))))) ;
            if (v2 != (uint8_t *)0x0) {
                if (*(uint8_t **)(v2 + 8) != (uint8_t *)0x0) {
                    ((BSScript::Internal::IFuncCallQuery *)(*(uint8_t **)(v2 + 8)))->PreSave(*(BSScript::IVMSaveLoadInterface *)((uint8_t *)*akFunctor));
                }
                v1 = true;
                BSTLocklessQueue_PtrMultiProdCons_Add_BSScript((uint8_t *)(*(int64_t *)(self + 0x1c80) + 0x800),v2);
            }
            else {
                v1 = false;
            }
            v5 = v5 + -1;
        } while ((v5 != 0) && (v1));
        v1 = true;
        while ((v5 != 0 && (v5 = v5 + -1, v1))) {
            v2 = ((uint8_t *)(PopPointer((LockFreePointerRing *)((uint8_t *)(*(int64_t *)(self + 0x1c80) + 0x800))))) ;
            if (v2 != (uint8_t *)0x0) {
                BSTLocklessQueue_PtrMultiProdCons_Add_BSScript((uint8_t *)(*(int64_t *)(self + 0x1c80) + 0x800),v2);
            }
            else {
                v1 = false;
            }
        }
    }
    return;
}
}   // namespace ns_BSTCommonStaticMessageQueue_ForEach_PreSaveFunctor

// @f4 0x142750f50  bscore/bstsmallsharedarray.h:201
namespace ns_BSTSmallSharedArray_ForEach_PreSaveFunctor {
class BSContainer
{
public:
    enum ForEachResult
    {
        ForEachStop = 0,
        ForEachContinue = 1
    };
};

namespace BSScript
{
    class IVMSaveLoadInterface;

    class Object
    {
    public:
        void PreSave(IVMSaveLoadInterface& arSaveLoad) const;
    };

    namespace Internal
    {
        struct AttachedScript
        {
            unsigned __int64 uiPtrAndFlagsStorage;

            const Object* get() const
            {
                return (const Object*)(uiPtrAndFlagsStorage & ~1ULL);
            }

            operator bool() const
            {
                return get() != 0;
            }

            const Object* operator->() const
            {
                return get();
            }
        };

        struct PreSaveFunctor
        {
            IVMSaveLoadInterface& rSaveLoadInterface;
            unsigned char pad8[8];
            unsigned int uiCount;

            BSContainer::ForEachResult operator()(const AttachedScript& arScript)
            {
                ++uiCount;
                if (arScript)
                    arScript->PreSave(rSaveLoadInterface);
                return BSContainer::ForEachContinue;
            }
        };
    }
}

template<class T>
class BSTSmallSharedArray;

template<>
class BSTSmallSharedArray<BSScript::Internal::AttachedScript>
{
public:
    unsigned int uiSize;
    union
    {
        BSScript::Internal::AttachedScript* pExternalStorage;
        unsigned char InternalStorage[8];
    };
};

// src: PC_PDB_2019 0x142750f50
BSContainer::ForEachResult BSTSmallSharedArray_ForEach_PreSaveFunctor(
    const BSTSmallSharedArray<BSScript::Internal::AttachedScript>* a_this,
    BSScript::Internal::PreSaveFunctor& arFunctor)
{
    unsigned int uiSize = a_this->uiSize;
    const BSScript::Internal::AttachedScript* pData;

    if (uiSize > 1)
        pData = a_this->pExternalStorage;
    else
        pData = (const BSScript::Internal::AttachedScript*)a_this->InternalStorage;

    unsigned int uiIndex = 0;
    if (uiSize != 0)
    {
        do
        {
            if (arFunctor(pData[uiIndex]) == BSContainer::ForEachStop)
                return BSContainer::ForEachStop;
            ++uiIndex;
        } while (uiIndex < a_this->uiSize);
    }

    return BSContainer::ForEachContinue;
}
}   // namespace ns_BSTSmallSharedArray_ForEach_PreSaveFunctor

// @f4 0x142750fd0  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_WriteArrayTableFunctor {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int BSScript_Internal_WriteArrayTableFunctor_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_WriteArrayTableFunctor(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = BSScript_Internal_WriteArrayTableFunctor_operator_call(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_WriteArrayTableFunctor

// @f4 0x142751040  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_WriteArraysFunctor {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int BSScript_Internal_WriteArraysFunctor_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_WriteArraysFunctor(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = BSScript_Internal_WriteArraysFunctor_operator_call(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_WriteArraysFunctor

// @f4 0x1427510b0  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_WriteDetachedObjectTableFunctor {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int BSScript_Internal_WriteDetachedObjectTableFunctor_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_WriteDetachedObjectTableFunctor(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = BSScript_Internal_WriteDetachedObjectTableFunctor_operator_call(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_WriteDetachedObjectTableFunctor

// @f4 0x142751130  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_WriteFunctionMsgFunctor {
struct DataRecord;
struct SaveStream;
struct SaveContext;

bool BSScript_Internal_FunctionMessage_WriteMessage(const DataRecord* record, SaveStream* stream, SaveContext* context);

struct DataRecord
{
    uint8_t type;
    void* key;
    void* value;
};

enum VisitResult
{
    kStop,
    kContinue
};

struct WriteFunctionMsgFunctor
{
    SaveStream* stream;
    SaveContext* context;
    bool success;

    VisitResult Visit(const DataRecord* record)
    {
        success = success && BSScript_Internal_FunctionMessage_WriteMessage(record, stream, context);
        return success ? kContinue : kStop;
    }
};

struct RecordArray
{
    DataRecord* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    DataRecord* Begin() const { return count == 0 ? 0 : entries; }
    DataRecord* End() const { return count == 0 ? 0 : entries + count; }

    VisitResult BSTArray_ForEach_WriteFunctionMsgFunctor(WriteFunctionMsgFunctor& writer) const;
};

VisitResult RecordArray::BSTArray_ForEach_WriteFunctionMsgFunctor(WriteFunctionMsgFunctor& functor) const
{
    const DataRecord* current = Begin();
    const DataRecord* end = End();
    VisitResult result = kContinue;
    while (current != end)
    {
        const VisitResult step = functor.Visit(current);
        result = step;
        if (step != kContinue)
            break;
        ++current;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_WriteFunctionMsgFunctor

// @f4 0x1427511e0  bssystem/BSTMessageQueue.h:467
namespace ns_BSTCommonLLMessageQueue_ForEach_WriteFunctionMsgFunctor {
struct WriteFunctionMsgFunctor {
    void* rkStorage;
    void* kSaveLoadInterface;
    bool bSuccess;
};

struct ListNode {
    bool BSScript_Internal_FunctionMessage_WriteMessage(void* first, void* second);
    uint8_t unk00[0x18];
    ListNode* next;
};

struct NodeList {
    void BSTCommonLLMessageQueue_ForEach_WriteFunctionMsgFunctor(WriteFunctionMsgFunctor& context);

    uint64_t unk00;
    volatile long lock;
    uint32_t pad0c;
    uint64_t unk10;
    ListNode* head;
};

// Visits the nodes under the spin lock while the context keeps going.
void NodeList::BSTCommonLLMessageQueue_ForEach_WriteFunctionMsgFunctor(WriteFunctionMsgFunctor& akFunctor) {
    bool acquired;
    do {
        acquired = _InterlockedCompareExchange(&lock, 1, 0) == 0;
    } while (!acquired);
    _mm_mfence();
    for (ListNode* node = head; node; node = node->next) {
        akFunctor.bSuccess = akFunctor.bSuccess && node->BSScript_Internal_FunctionMessage_WriteMessage(akFunctor.rkStorage, akFunctor.kSaveLoadInterface);
        if (!akFunctor.bSuccess) {
            break;
        }
    }
    _mm_mfence();
    _InterlockedCompareExchange(&lock, 0, 1);
}
}   // namespace ns_BSTCommonLLMessageQueue_ForEach_WriteFunctionMsgFunctor

// @f4 0x142751290  bscore/bstsmallsharedarray.h:201
namespace ns_BSTSmallSharedArray_ForEach_WriteObjectTableEntryFunctor {
// BSTSmallSharedArray_ForEach_WriteObjectTableEntryFunctor: hands each element of a small array to BSScript_Internal_WriteObjectTableEntryFunctor_operator_call with the visitor, in order, while it answers 1
// (go on); returns the last answer (1 for an empty array). The array keeps a single element in place and more on the
// heap. The array, its elements and the visitor are private stand-ins in own words.

struct AttachedScript
{
    uint8_t unknown000[0x8];
};

class ElementVisitor;

uint32_t BSScript_Internal_WriteObjectTableEntryFunctor_operator_call(ElementVisitor& visitor, AttachedScript* element);

struct SmallArray
{
    uint32_t BSTSmallSharedArray_ForEach_WriteObjectTableEntryFunctor(ElementVisitor& visitor);

    AttachedScript* data() { return count > 1 ? heapElements : &localElement; }

    uint32_t count;
    union
    {
        AttachedScript* heapElements;
        AttachedScript localElement;
    };
};

uint32_t SmallArray::BSTSmallSharedArray_ForEach_WriteObjectTableEntryFunctor(ElementVisitor& arFunctor)
{
    AttachedScript* elements = data();
    uint32_t result = 1;
    for (uint32_t i = 0; i < count && result == 1; ++i)
        result = BSScript_Internal_WriteObjectTableEntryFunctor_operator_call(arFunctor, &elements[i]);
    return result;
}
}   // namespace ns_BSTSmallSharedArray_ForEach_WriteObjectTableEntryFunctor

// @f4 0x142751320  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_WriteSingleObjectFunctor {
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

namespace BSScript {
class Object;
namespace Internal {
namespace {

class WriteSingleObjectFunctor
{
public:
    BSContainer::ForEachResult operator()(Object* apObject)
    {
        BSScript_Internal_WriteSingleObjectFunctor_WriteObjectToDisk(apObject);
        return bOK ? BSContainer::kContinue : BSContainer::kStop;
    }

    void BSScript_Internal_WriteSingleObjectFunctor_WriteObjectToDisk(Object* apObject);

    char pad00[0x28];
    bool bOK;               // 0x28
};

}
}
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin() const { return size == 0 ? 0 : (T*)data; }
    T* end() const { return size == 0 ? 0 : (T*)data + size; }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor) const;
};

template <class T>
class BSTSmartPointer
{
public:
    T* ptr;
};

// src: PC_PDB_2019 0x142751320
template <>
template <>
BSContainer::ForEachResult BSTArray<BSTSmartPointer<BSScript::Object>, BSTArrayHeapAllocator>::ForEach<BSScript::Internal::WriteSingleObjectFunctor>(BSScript::Internal::WriteSingleObjectFunctor& functor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    BSTSmartPointer<BSScript::Object>* it = begin();
    BSTSmartPointer<BSScript::Object>* last = end();
    for (; it != last; ++it)
    {
        result = functor(it->ptr);
        if (result != BSContainer::kContinue)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_WriteSingleObjectFunctor

// @f4 0x1427513b0  bscore/bstsmallsharedarray.h:201
namespace ns_BSTSmallSharedArray_ForEach_WriteSingleObjectFunctor {
extern "C" void BSScript_Internal_WriteSingleObjectFunctor_WriteObjectToDisk(void* self, void* item);

struct Cls {
    uint32_t count;
    uint32_t pad04;
    void* data;
};

extern "C" void BSTSmallSharedArray_ForEach_WriteSingleObjectFunctor(Cls* self, void* arFunctor)
{
    void** data2;
    uint32_t ecx = self->count;
    if (ecx > 1) {
        data2 = static_cast<void**>(self->data);
    } else {
        data2 = &self->data;
    }
    uint32_t eax = 1;
    uint32_t ebx = 0;
    if (ecx != 0) {
        do {
            if (eax != 1) {
                break;
            }
            void* rdx = data2[ebx];
            rdx = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(rdx) & 0xFFFFFFFFFFFFFFFEULL);
            BSScript_Internal_WriteSingleObjectFunctor_WriteObjectToDisk(arFunctor, rdx);
            eax = (static_cast<uint8_t*>(arFunctor)[0x28] != 0) ? 1U : 0U;
            ++ebx;
        } while (ebx < self->count);
    }
}
}   // namespace ns_BSTSmallSharedArray_ForEach_WriteSingleObjectFunctor

// @f4 0x142751440  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_WriteSuspendedStackFunctor {
// src: PC_PDB_2019 BSContainer
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: RTTI

namespace BSScript
{
    // src: RTTI
    class IVMSaveLoadInterface;

    namespace Internal
    {
        // src: PC_PDB_2019 0x142730940
        class SuspendedStack
        {
        public:
            bool WriteStack(BSStorage& arStorage, const IVMSaveLoadInterface& arInterface) const;
            uint64_t unk00;
            uint64_t unk08;
        };

        namespace
        {
            // src: PC_PDB_2019 0x142751440
            class WriteSuspendedStackFunctor
            {
            public:
                BSContainer::ForEachResult operator()(const SuspendedStack& arStack)
                {
                    bSuccess = bSuccess && arStack.WriteStack(*pStorage, *pInterface);
                    return bSuccess ? BSContainer::kContinue : BSContainer::kStop;
                }

                BSStorage* pStorage;
                const IVMSaveLoadInterface* pInterface;
                bool bSuccess;
            };
        }
    }
}

// src: PC_PDB_2019 BSTArray
template <class T, class TAllocator = BSTArrayHeapAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apPtr) : pPtr(apPtr) {}
        T& operator*() const { return *pPtr; }
        iterator& operator++() { ++pPtr; return *this; }
        bool operator!=(const iterator& arOther) const { return pPtr != arOther.pPtr; }
    private:
        T* pPtr;
    };

    iterator begin()
    {
        return iterator(size == 0 ? 0 : static_cast<T*>(data));
    }

    iterator end()
    {
        return iterator(size == 0 ? 0 : static_cast<T*>(data) + size);
    }

    template <class TFunctor>
    BSContainer::ForEachResult ForEach(TFunctor& functor);
};

// src: PC_PDB_2019 0x142751440
template <>
template <>
BSContainer::ForEachResult
BSTArray<BSScript::Internal::SuspendedStack, BSTArrayHeapAllocator>::ForEach<BSScript::Internal::WriteSuspendedStackFunctor>(
    BSScript::Internal::WriteSuspendedStackFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (iterator it = begin(), last = end(); it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_WriteSuspendedStackFunctor

// @f4 0x142751610  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_Stack_BSTDefaultScrapScatterTable {
struct MappingValue;

struct MappingEntry
{
    uint32_t key;
    MappingValue* value;
    MappingEntry* chain;
};

struct MappingTable
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeSlots;
    uint32_t freeSearchStart;
    MappingEntry* endOfChain;
    void* allocator;
    MappingEntry* entries;
};

struct MappingCollection
{
    void* dispatch;
    MappingTable table;
};

struct CopyDestination
{
    MappingCollection* collection;
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine_2(MappingTable* table, MappingEntry* buckets, uint32_t hash,
                   const uint32_t* key, MappingValue* const* value, bool* inserted);
void BSTScatterTableBase_Rehash_BSScript_Stack_BSTScatterTableScrapAllocator(MappingTable* table);

struct MappingIterator
{
    MappingEntry* entry;
    MappingEntry* bound;

    explicit MappingIterator(const MappingTable& table) : entry(0), bound(0)
    {
        if (table.entries)
        {
            entry = table.entries;
            bound = entry + table.capacity;
            SkipEmpty();
        }
    }

    void SkipEmpty()
    {
        bool occupied = false;
        while (!occupied && entry < bound)
        {
            if (entry->chain)
                occupied = true;
            else
                ++entry;
        }
    }

    void Advance()
    {
        do
        {
            ++entry;
        } while (entry < bound && !entry->chain);
    }
};

inline void CopyMapping(const CopyDestination& destination, const MappingEntry& entry)
{
    MappingTable& table = destination.collection->table;
    MappingValue* const& value = entry.value;
    uint32_t computedHash;
    BSCRC32_GenerateCRC_2(&computedHash, entry.key, 0);
    const uint32_t hash = computedHash;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine_2(&table, table.entries, hash, &entry.key, &value, &inserted))
    {
        BSTScatterTableBase_Rehash_BSScript_Stack_BSTScatterTableScrapAllocator(&table);
    }
}

void BSTScatterTableBase_ForEachImpl_Stack_BSTDefaultScrapScatterTable(const MappingTable* source, const CopyDestination* aFunctor)
{
    MappingIterator first(*source);
    const MappingEntry* last = source->entries ? source->entries + source->capacity : 0;
    for (; first.entry != last; first.Advance())
    {
        CopyMapping(*aFunctor, *first.entry);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_Stack_BSTDefaultScrapScatterTable

// @f4 0x142751730  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_2fa2c789 {
namespace BSScript
{
    class ErrorLogger;

    // src: PC_PDB_2019 0x142705860
    class Stack
    {
    public:
        void DumpVarsPointingAtObjToLog(const char* typeName, unsigned __int64 handle, ErrorLogger& log) const;
    };
}


struct BSFixedString
{
    const char* data;

    const char* c_str() const { return data ? data : ""; }
};

struct ObjectTypeInfo
{
    uint8_t unk00[0x40];
    BSFixedString name;     // 40
};

struct VirtualMachine
{
    uint8_t unk00[0x80];
    BSScript::ErrorLogger* errorLogger;    // 80
};

struct StackEntry
{
    uint32_t key;               // 00
    BSScript::Stack* value;     // 08
    StackEntry* next;           // 10
};

// The lambda: logs every stack that refers to the object.
struct DumpStacksFunctor
{
    unsigned __int64 handle;
    VirtualMachine* vm;
    ObjectTypeInfo& type;

    void operator()(const StackEntry& entry) const
    {
        if (entry.value)
            entry.value->DumpVarsPointingAtObjToLog(type.name.c_str(), handle, *vm->errorLogger);
    }
};

struct StackTable
{
    uint32_t unk00;             // 00
    uint32_t uiSize;            // 04
    uint32_t uiFree;            // 08
    uint32_t uiLastFree;        // 0C
    StackEntry* pSentinel;      // 10
    uint64_t unk18;             // 18
    StackEntry* pTable;         // 20

    struct const_iterator
    {
        const_iterator(StackEntry* entry, StackEntry* last) : current(entry), end(last) {}

        const StackEntry& operator*() const { return *current; }

        const_iterator& operator++()
        {
            do
            {
                ++current;
            } while (current < end && !current->next);
            return *this;
        }

        bool operator!=(const const_iterator& other) const { return current != other.current; }

        StackEntry* current;
        StackEntry* end;
    };

    const_iterator begin() const
    {
        StackEntry* first = 0;
        StackEntry* last = 0;
        if (pTable)
        {
            first = pTable;
            last = pTable + uiSize;
            bool found = false;
            while (!found && first < last)
            {
                if (first->next)
                    found = true;
                else
                    ++first;
            }
        }
        return const_iterator(first, last);
    }

    const_iterator end() const
    {
        StackEntry* last = 0;
        if (pTable)
            last = pTable + uiSize;
        return const_iterator(last, last);
    }

    void BSTScatterTableBase_ForEachImpl_lambda_2fa2c789(const DumpStacksFunctor& aFunctor) const;
};

void StackTable::BSTScatterTableBase_ForEachImpl_lambda_2fa2c789(const DumpStacksFunctor& aFunctor) const
{
    for (const StackEntry& entry : *this)
        aFunctor(entry);
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_2fa2c789

// @f4 0x1427519f0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_ec1c822c {
// src: PC_PDB_2019 0x1427519f0

struct Entry {
    uint64_t key;
    void* val;
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;

    Iter(Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry* entries;

    Iter Begin() const {
        return Iter(entries, cap);
    }

    Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

struct Holder {
    uint8_t pad00[0x40];
    const char* name;
};

struct Visitor {
    uint64_t f00;
    void* visited;
    void* m_state;
    Holder* f18;
};

extern "C" void __fastcall BSScript_Internal_EventRelay_DumpEventsSentToObj(void* obj, const char* name, uint64_t key, uint64_t f00, void* visited, void* m_state);

void BSTScatterTableBase_ForEachImpl_lambda_ec1c822c(Table* table, Visitor* aFunctor) {
    Iter it = table->Begin();
    Entry* end = table->End();
    while (it.cur != end) {
        void* v = it.cur->val;
        if (v) {
            uint64_t k = it.cur->key;
            const char* name = aFunctor->f18->name ? aFunctor->f18->name : "";
            BSScript_Internal_EventRelay_DumpEventsSentToObj(v, name, k, aFunctor->f00, aFunctor->visited, aFunctor->m_state);
        }
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_ec1c822c

// @f4 0x142751ad0  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_BuildReloadListFunctor {
extern "C" void BSScript_Internal_BuildReloadListFunctor_ProcessType(void* ctx, const uint64_t* key);
struct Entry {
    uint64_t key;
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;

    Iter(Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry* entries;

    Iter Begin() const {
        return Iter(entries, cap);
    }

    Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry callback.
// src: PC_PDB_2019 0x142751ad0
void TraverseEntries(Table* table, void** aFunctor) {
    Iter it = table->Begin();
    Entry* end = table->End();
    while (it.cur != end) {
        BSScript_Internal_BuildReloadListFunctor_ProcessType(*aFunctor, &it.cur->key);
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BuildReloadListFunctor

// @f4 0x142751b70  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_BuildChildReferenceFunctor {
int BSScript_Internal_BuildChildReferenceFunctor_operator_call(void* context, void* key, void* value);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && current->field_10 == 0; }

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    uint64_t field_18;
    Entry* entries;

    Entry* end() const
    {
        return entries ? entries + count : 0;
    }
};

// Calls a function on each occupied entry until it returns something other than one.
void BSTScatterTableBase_ForEachImpl_BuildChildReferenceFunctor(Table* table, void* aFunctor)
{
    Entry* current = 0;
    Entry* limit = 0;
    if (table->entries) {
        current = table->entries;
        limit = table->entries + table->count;
        while (IsEmpty(current, limit))
            ++current;
    }
    Entry* end = table->end();
    int result = 1;
    while (current != end && result == 1) {
        result = BSScript_Internal_BuildChildReferenceFunctor_operator_call(aFunctor, current, &current->field_08);
        do {
            ++current;
        } while (current < limit && current->field_10 == 0);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BuildChildReferenceFunctor

// @f4 0x142751c10  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_CollectObjectTypesFunctor {
// src: PC_PDB_2019 0x142751c10
// BSTScatterTableBase<...>::ForEachImpl<BSScript::Internal::CollectObjectTypesFunctor>

class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString&);

    const char* data;
};

struct BSFixedStringArray
{
    uint32_t size;          // 0x00
    uint32_t capacity;      // 0x04
    BSFixedString* data;    // 0x08
};

struct CollectObjectTypesFunctor
{
    BSFixedStringArray* array;  // 0x00
    uint32_t count;             // 0x08

    void operator()(const BSFixedString& key)
    {
        array->data[count] = key;
        ++count;
    }
};

class BSTScatterTableBase
{
public:
    struct Entry
    {
        BSFixedString key;  // 0x00
        uint32_t value;     // 0x08
        Entry* next;        // 0x10
    };

    static bool IsEmpty(const Entry* cur, const Entry* end)
    {
        return cur < end && cur->next == 0;
    }

    uint32_t pad00;       // 0x00
    uint32_t size;        // 0x04
    uint8_t pad08[0x18];  // 0x08
    Entry* entries;       // 0x20
};

void BSTScatterTableBase_ForEachImpl_CollectObjectTypesFunctor(const BSTScatterTableBase& table, CollectObjectTypesFunctor& aFunctor)
{
    BSTScatterTableBase::Entry* it = 0;
    BSTScatterTableBase::Entry* skipEnd = 0;
    if (table.entries)
    {
        it = table.entries;
        skipEnd = it + table.size;
        while (BSTScatterTableBase::IsEmpty(it, skipEnd))
            ++it;
    }

    BSTScatterTableBase::Entry* end = table.entries ? table.entries + table.size : 0;
    while (it != end)
    {
        aFunctor(it->key);
        do
        {
            ++it;
        } while (BSTScatterTableBase::IsEmpty(it, skipEnd));
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_CollectObjectTypesFunctor

// @f4 0x142751cc0  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_DumpRunningStacksFunctor {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

namespace BSScript
{
    class ErrorLogger;

    class Stack
    {
    public:
        void DumpDebugInfo(ErrorLogger& arLogger) const;
    };

    namespace Internal
    {
        struct StackIDSetNode
        {
            unsigned int Entries[8];        // +0x00
            StackIDSetNode* pNodes[9];      // +0x20
            unsigned int uiUsedEntries;     // +0x68
        };

        // BSTScrapSet<unsigned int>
        struct StackIDSet
        {
            // src: PC_PDB_2019 (BSTBTreePolicy::NoOpFunctor)
            struct NoOpFunctor
            {
                void operator()(const unsigned int&) const {}
            };

            // Walks down from apNode: a binary search for the first entry that is not below arKey, then either a
            // hit (the functor gets the stored entry) or the child at that position.
            // src: PC_PDB_2019 (BSTBTreePolicy::Search<NoOpFunctor>; its kept copy for unsigned int keys is 0x14022a780)
            template <class Functor>
            static bool Search(const StackIDSetNode* apNode, const unsigned int& arKey, Functor& arFunctor)
            {
                do
                {
                    const unsigned int uiCount = apNode->uiUsedEntries;
                    unsigned int uiLow = 0;
                    unsigned int uiHigh = uiCount;
                    while (uiLow < uiHigh)
                    {
                        const unsigned int uiMid = (uiLow + uiHigh) >> 1;
                        if (arKey <= apNode->Entries[uiMid])
                            uiHigh = uiMid;
                        else
                            uiLow = uiMid + 1;
                    }
                    if (uiHigh < uiCount && apNode->Entries[uiHigh] == arKey)
                    {
                        arFunctor(apNode->Entries[uiHigh]);
                        return true;
                    }
                    apNode = apNode->pNodes[uiHigh];
                } while (apNode);
                return false;
            }

            // src: reasoned
            bool Find(const unsigned int& arKey) const
            {
                NoOpFunctor kFunctor;
                if (!pRoot)
                    return false;
                return Search(pRoot, arKey, kFunctor);
            }

            void* pScrapHeap;               // +0x00
            unsigned int uiActiveEntry;     // +0x08
            unsigned int uiAllocatedSize;   // +0x0C
            StackIDSetNode* pRoot;          // +0x10
            StackIDSetNode* pAvailNodes;    // +0x18
        };
    }
}

// BSTScatterTableEntry<unsigned int,BSTSmartPointer<BSScript::Stack,BSTSmartPointerIntrusiveRefCount>,...>
struct StackTableEntry
{
    unsigned int uiStackID;         // +0x00
    BSScript::Stack* spStack;       // +0x08
    StackTableEntry* pNext;         // +0x10
};

struct StackTableIterator
{
    StackTableIterator(StackTableEntry* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
    {
        if (apData)
        {
            pEntry = apData;
            pEnd = apData + auiCapacity;
            while (!Done())
                ++pEntry;
        }
    }
    StackTableIterator(StackTableEntry* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
    bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
    StackTableIterator& operator++()
    {
        do
        {
            ++pEntry;
        } while (pEntry < pEnd && !pEntry->pNext);
        return *this;
    }
    bool operator!=(const StackTableIterator& aRhs) const { return pEntry != aRhs.pEntry; }

    StackTableEntry* pEntry;
    StackTableEntry* pEnd;
};

// BSScript::Internal::`anonymous namespace'::DumpRunningStacksFunctor
struct DumpRunningStacksFunctor
{
    // src: PC_PDB_2019 (its kept copy is 0x14275e390)
    BSContainer::ForEachResult operator()(unsigned int auiStackID, BSScript::Stack* const& akStack)
    {
        if (!kSuspendedStacks.Find(auiStackID))
            akStack->DumpDebugInfo(kLogger);
        return BSContainer::kContinue;
    }
    const BSScript::Internal::StackIDSet& kSuspendedStacks;
    BSScript::ErrorLogger& kLogger;
};

// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSTSmartPointer<BSScript::Stack,...>,...,8> >
class StackTable
{
public:
    void BSTScatterTableBase_ForEachImpl_DumpRunningStacksFunctor(DumpRunningStacksFunctor& aFunctor) const;

    unsigned int uiUnknown00;       // meaning unknown
    unsigned int uiCapacity;        // +0x04
    unsigned int uiFree;            // +0x08
    unsigned int uiLastFree;        // +0x0C
    StackTableEntry* pSentinel;     // +0x10
    char cAllocator;                // +0x18
    StackTableEntry* pTable;        // +0x20
};

// BSTScatterTableBase<...>::ForEachImpl<BSScript::Internal::`anonymous namespace'::DumpRunningStacksFunctor>
void StackTable::BSTScatterTableBase_ForEachImpl_DumpRunningStacksFunctor(DumpRunningStacksFunctor& aFunctor) const
{
    StackTableIterator it(pTable, uiCapacity);
    StackTableIterator itEnd(pTable ? pTable + uiCapacity : 0);
    for (; it != itEnd; ++it)
        aFunctor(it.pEntry->uiStackID, it.pEntry->spStack);
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_DumpRunningStacksFunctor

// @f4 0x142751db0  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_FreezeStacksFunctor {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

public:
    // Visit every value until the functor stops.
    template <class F>
    __forceinline void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

struct BSTSmartPointerIntrusiveRefCount
{
};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }
    T* pObject;
};

namespace BSScript
{
    class Stack
    {
    public:
        // src: reasoned names (the run state and the freeze state)
        enum State
        {
            kRunning = 0
        };
        enum FreezeState
        {
            kUnfrozen = 0,
            kFreezing = 1
        };
        char cStackData[0x68];
        State eState;
        FreezeState eFreezeState;
    };

    namespace Internal
    {
        namespace
        {
            class FreezeStacksFunctor
            {
            public:
                BSContainer::ForEachResult operator()(const unsigned int&, const BSTSmartPointer<Stack>& arspStack)
                {
                    arspStack->eFreezeState = Stack::kFreezing;
                    return BSContainer::kContinue;
                }
            };
        }
    }
}

typedef BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSmartPointer<BSScript::Stack>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<BSScript::Stack>, BSTScatterTableDefaultKVStorage> >, 8> > TargetTable;

// BSTScatterTableBase<...>::ForEachImpl<BSScript::Internal::FreezeStacksFunctor>; the functor type cannot be named in a matching symbol
// (lambda or anonymous namespace), so the instantiation is written out here.
// src: PC_PDB_2019 0x142751db0
void BSTScatterTableBase_ForEachImpl_FreezeStacksFunctor(const TargetTable* apTable, BSScript::Internal::FreezeStacksFunctor& aFunctor)
{
    apTable->ForEachImpl(aFunctor);
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_FreezeStacksFunctor

// @f4 0x142751e30  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_Stack_PreSaveFunctor {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}


// The reference count policy of a smart pointer.  src: modding community (Buffout 4 PDB, name)
template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// A counted reference.  src: modding community (Buffout 4 PDB, name)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return object; }
    operator T*() const { return object; }

    T* object;
};

namespace BSScript {
// The save and load interface of the script machine.  src: RTTI
class IVMSaveLoadInterface;
// The script machine.  src: RTTI
class IVirtualMachine;

// A script call stack.  src: modding community (Buffout 4 PDB, name)
class Stack {
public:
    // BSScript::Stack::PreSave  // src: modding community (Buffout 4 PDB)
    void PreSave(IVMSaveLoadInterface& saveLoad, IVirtualMachine& vm);
};
}

// A hash table: stack ids to stacks.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class StackTable {
public:
    struct Entry {
        uint32_t key;
        BSTSmartPointer<BSScript::Stack> value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSScript::Internal::`anonymous_namespace'::PreSaveFunctor>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_Stack_PreSaveFunctor(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace BSScript {
namespace Internal {
namespace {
// Gets each stack ready to be saved.  src: modding community (Buffout 4 PDB, name)
struct PreSaveFunctor {
    BSContainer::ForEachResult operator()(uint32_t& id, BSTSmartPointer<Stack>& stack)
    {
        if (stack) {
            stack->PreSave(saveLoad, vm);
        }
        return BSContainer::kContinue;
    }

    IVMSaveLoadInterface& saveLoad;
    IVirtualMachine& vm;
};
}
}
}

// Calls the functor on each used entry until it says to stop.
template <>
void StackTable::BSTScatterTableBase_ForEachImpl_Stack_PreSaveFunctor<BSScript::Internal::PreSaveFunctor>(BSScript::Internal::PreSaveFunctor& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_Stack_PreSaveFunctor

// @f4 0x142751ed0  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_AttachedScript_PreSaveFunctor {
// src: reasoned - visits every tagged entry of a bucket table.

struct Bucket
{
    char m_pad0[8];
    unsigned int m_count;
    unsigned int m_capacity;
    union
    {
        void** m_pItems;
        unsigned long long m_inline;
    };
    void* m_pOccupied;
};

struct Container
{
    unsigned int m_unknown0;
    unsigned int m_count;
    char m_pad[0x20 - 8];
    Bucket* m_pData;
};

struct PreSaveFunctor
{
    void* m_p0;
    char m_pad[8];
    unsigned int m_counter;
};

void BSScript_Object_PreSave(void* item, void* ctx);

void BSTScatterTableBase_ForEachImpl_AttachedScript_PreSaveFunctor(Container* self, PreSaveFunctor* aFunctor)
{
    Bucket* data = self->m_pData;
    Bucket* p = 0;
    Bucket* end = 0;

    if (data)
    {
        p = data;
        end = p + self->m_count;

        for (;;)
        {
            bool stop = p >= end || p->m_pOccupied != 0;
            if (stop)
                break;
            ++p;
        }
    }

    Bucket* limit = self->m_pData ? self->m_pData + self->m_count : 0;

    while (p != limit)
    {
        unsigned int count = p->m_count;
        void** items = count > 1 ? p->m_pItems : (void**)&p->m_pItems;
        unsigned int i = 0;

        if (count != 0)
        {
            do
            {
                ++aFunctor->m_counter;
                void* value = items[i];
                value = (void*)((unsigned long long)value & ~1ULL);
                if (value)
                    BSScript_Object_PreSave(value, aFunctor->m_p0);
                ++i;
            } while (i < p->m_count);
        }

        do
        {
            ++p;
        } while (p < end && p->m_pOccupied == 0);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_AttachedScript_PreSaveFunctor

// @f4 0x142751fa0  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_EventRelay_PreSaveFunctor {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}


// The reference count policy of a smart pointer.  src: modding community (Buffout 4 PDB, name)
struct BSTSmartPointerIntrusiveRefCount;

// A pointer that holds a reference on its object.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return ptr; }
    T* operator->() const { return ptr; }

    T* ptr;
};

namespace BSScript {
// The save and load interface of the script machine.  src: RTTI
class IVMSaveLoadInterface;

namespace Internal {
// The relay of a script event.  src: RTTI
class EventRelay {
public:
    // BSScript::Internal::EventRelay::PreSave  // src: modding community (Buffout 4 PDB)
    void PreSave(IVMSaveLoadInterface& saveLoad);
};
}
}

// A hash table: event ids to event relays.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class EventRelayTable {
public:
    struct Entry {
        uint64_t key;
        BSTSmartPointer<BSScript::Internal::EventRelay> value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSScript::Internal::`anonymous_namespace'::PreSaveFunctor>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_EventRelay_PreSaveFunctor(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace BSScript {
namespace Internal {
namespace {
// Gets each event relay ready to save.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct PreSaveFunctor {
    BSContainer::ForEachResult operator()(uint64_t& id, BSTSmartPointer<EventRelay>& relay)
    {
        if (relay.get()) {
            relay->PreSave(saveLoad);
        }
        return BSContainer::kContinue;
    }

    IVMSaveLoadInterface& saveLoad;
};
}
}
}

// Calls the functor on each used entry until it says to stop.
template <>
void EventRelayTable::BSTScatterTableBase_ForEachImpl_EventRelay_PreSaveFunctor<BSScript::Internal::PreSaveFunctor>(BSScript::Internal::PreSaveFunctor& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_EventRelay_PreSaveFunctor

// @f4 0x142752040  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_ThawStacksFunctor {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

public:
    // Visit every value until the functor stops.
    template <class F>
    __forceinline void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

struct BSTSmartPointerIntrusiveRefCount
{
};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }
    T* pObject;
};

namespace BSScript
{
    class Stack
    {
    public:
        // src: reasoned names (the run state and the freeze state, both 0 when running/thawed)
        enum State
        {
            kRunning = 0
        };
        enum FreezeState
        {
            kUnfrozen = 0
        };
        char cStackData[0x68];
        State eState;
        FreezeState eFreezeState;
    };

    namespace Internal
    {
        namespace
        {
            class ThawStacksFunctor
            {
            public:
                BSContainer::ForEachResult operator()(const unsigned int&, const BSTSmartPointer<Stack>& arspStack)
                {
                    if (arspStack->eState != Stack::kRunning)
                        arspStack->eFreezeState = Stack::kUnfrozen;
                    return BSContainer::kContinue;
                }
            };
        }
    }
}

typedef BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSTSmartPointer<BSScript::Stack>, BSTScatterTableDefaultKVStorage,
                                                  BSTScatterTableDefaultHashPolicy<unsigned int>,
                                                  BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSTSmartPointer<BSScript::Stack>, BSTScatterTableDefaultKVStorage> >,
                                                  8> >
    StackTable;

// BSTScatterTableBase<...>::ForEachImpl<BSScript::Internal::`anonymous namespace'::ThawStacksFunctor>; the
// anonymous-namespace functor cannot be named in a matching symbol, so the instantiation is written out here.
// src: PC_PDB_2019 0x142752040
void BSTScatterTableBase_ForEachImpl_ThawStacksFunctor(const StackTable* apTable, BSScript::Internal::ThawStacksFunctor& aFunctor)
{
    apTable->ForEachImpl(aFunctor);
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_ThawStacksFunctor

// @f4 0x1427520c0  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_WriteEventRelayFunctor {
extern "C" {
    bool __fastcall BSScript_Internal_EventRelay_Save(uint64_t val, void* stream, void* ctx);
}

struct IHandleReaderWriter {
    virtual void pad0();
    virtual void pad1();
    virtual bool WriteKey(void* stream, uint64_t key);
};

struct Visitor {
    void* f00;
    IHandleReaderWriter* visited;
    void* m_state;
    bool ok;
};

struct IterEntry {
    uint64_t key;
    uint64_t val;
    IterEntry* next;
};

struct Iter {
    IterEntry* cur;
    IterEntry* end;

    __forceinline Iter(IterEntry* e, uint32_t cap) : cur(0), end(0) {
        if (e) {
            cur = e;
            end = e + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    __forceinline void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct IterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    IterEntry* entries;

    // Iterates all occupied scatter table entries and serializes each key-value pair through the visitor.
    // src: PC_PDB_2019 0x1427520c0
    void ForEach(Visitor* vis);
};

void IterTable::ForEach(Visitor* aFunctor) {
    Iter it(entries, capacity);
    IterEntry* endPtr = entries ? entries + capacity : 0;
    int32_t cont = 1;
    while (it.cur != endPtr && cont == 1) {
        aFunctor->ok = aFunctor->ok && aFunctor->visited->WriteKey(aFunctor->f00, it.cur->key);
        aFunctor->ok = aFunctor->ok && BSScript_Internal_EventRelay_Save(it.cur->val, aFunctor->f00, aFunctor->m_state);
        cont = aFunctor->ok ? 1 : 0;
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_WriteEventRelayFunctor

// @f4 0x1427521b0  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_WriteObjectTableFunctor {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}


namespace BSScript {
namespace Internal {
// A script attached to an object.  src: modding community (Buffout 4 PDB, name)
struct AttachedScript;
}
}

// A small array that can share its storage.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16
// bytes)
template <class T>
struct BSTSmallSharedArray {
    uint64_t data[2];
};

// A hash table: object handles to attached scripts.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class ObjectTable {
public:
    struct Entry {
        uint64_t key;
        BSTSmallSharedArray<BSScript::Internal::AttachedScript> value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSScript::Internal::`anonymous_namespace'::WriteObjectTableFunctor>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_WriteObjectTableFunctor(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace BSScript {
namespace Internal {
namespace {
// Writes each object to the save.  src: modding community (Buffout 4 PDB, name)
struct WriteObjectTableFunctor {
    // WriteObjectTableFunctor::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult BSScript_Internal_WriteObjectTableFunctor_operator_call(uint64_t key, BSTSmallSharedArray<AttachedScript>& value);

    BSContainer::ForEachResult operator()(uint64_t& key, BSTSmallSharedArray<AttachedScript>& value) { return BSScript_Internal_WriteObjectTableFunctor_operator_call(key, value); }
};
}
}
}

// Calls the functor on each used entry until it says to stop.
template <>
void ObjectTable::BSTScatterTableBase_ForEachImpl_WriteObjectTableFunctor<BSScript::Internal::WriteObjectTableFunctor>(BSScript::Internal::WriteObjectTableFunctor& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_WriteObjectTableFunctor

// @f4 0x142752250  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_WriteObjectsFunctor {
extern "C" uint32_t BSScript_Internal_WriteObjectsFunctor_operator_call(void* visitor, uint64_t key, void* val);
struct Entry {
    uint64_t key;
    uint64_t val[2];
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;

    Iter(Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry* entries;

    Iter Begin() const {
        return Iter(entries, cap);
    }

    Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry callback.
// src: PC_PDB_2019 0x142752250
void TraverseEntries(Table* table, void* aFunctor) {
    Iter it = table->Begin();
    Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = BSScript_Internal_WriteObjectsFunctor_operator_call(aFunctor, it.cur->key, &it.cur->val);
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_WriteObjectsFunctor

// @f4 0x1427522f0  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_WriteStackTableFunctor {
int BSScript_Internal_WriteStackTableFunctor_operator_call(void* context, uint32_t id, void* value);
struct ListEntry { uint32_t id; uint32_t hint; void* value; void* owner; };
class EntryTable { public:
    uint32_t flag; uint32_t count; uint64_t reserved08; uint64_t reserved10; uint64_t reserved18; ListEntry* entries; };
struct Iter { ListEntry* cur; ListEntry* end;
  bool atEmpty() const { return cur < end && cur->owner == 0; } };
int BSTScatterTableBase_ForEachImpl_WriteStackTableFunctor(EntryTable* table, void* aFunctor)
{
    ListEntry* it = 0; ListEntry* end = 0;
    if (table->entries) {
        Iter i; i.cur = table->entries; i.end = i.cur + table->count;
        while (i.atEmpty()) ++i.cur;
        it = i.cur; end = i.end;
    }

    ListEntry* stop = 0;
    if (table->entries)
        stop = table->entries + table->count;
    int result = 1;
    while (it != stop) {
        if (result != 1)
            break;
        result = BSScript_Internal_WriteStackTableFunctor_operator_call(aFunctor, it->id, &it->value);
        do {
            ++it;
        } while (it < end && it->owner == 0);
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_WriteStackTableFunctor

// @f4 0x142752390  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_WriteStacksFunctor {
int BSScript_Internal_WriteStacksFunctor_operator_call(void* context, uint32_t id, void* value);
struct ListEntry { uint32_t id; uint32_t hint; void* value; void* owner; };
class EntryTable { public:
    uint32_t flag; uint32_t count; uint64_t reserved08; uint64_t reserved10; uint64_t reserved18; ListEntry* entries; };
struct Iter { ListEntry* cur; ListEntry* end;
  bool atEmpty() const { return cur < end && cur->owner == 0; } };
int BSTScatterTableBase_ForEachImpl_WriteStacksFunctor(EntryTable* table, void* aFunctor)
{
    ListEntry* it = 0; ListEntry* end = 0;
    if (table->entries) {
        Iter i; i.cur = table->entries; i.end = i.cur + table->count;
        while (i.atEmpty()) ++i.cur;
        it = i.cur; end = i.end;
    }

    ListEntry* stop = 0;
    if (table->entries)
        stop = table->entries + table->count;
    int result = 1;
    while (it != stop) {
        if (result != 1)
            break;
        result = BSScript_Internal_WriteStacksFunctor_operator_call(aFunctor, it->id, &it->value);
        do {
            ++it;
        } while (it < end && it->owner == 0);
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_WriteStacksFunctor

// @f4 0x142752430  bsscript/BSScriptInternalVirtualMachine.h:586
namespace ns_BSScript_Internal_VirtualMachine_ForEachLoadedType {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t arg);
void BSTScatterTableBase_ForEachImpl_BuildChildReferenceFunctor(void* sub, void* arg);
}

struct AutoLock {
    BSSpinLock* lock;
    AutoLock(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(l, 0); }
    ~AutoLock() {
        if (lock) {
            uint32_t old = lock->lockCount;
            uint32_t next = old - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, old);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

struct LockedUpdater {
    uint8_t pad00[0xc0];
    BSSpinLock lock;
    uint8_t pad_mid[0xa8];
    uint8_t sub[8];

    void UpdateMember(void* arg);
};

// Acquires member spin-lock and updates subobject via BSTScatterTableBase_ForEachImpl_BuildChildReferenceFunctor.
// src: reasoned name
void LockedUpdater::UpdateMember(void* arkFunctor) {
    AutoLock guard(&lock);
    BSTScatterTableBase_ForEachImpl_BuildChildReferenceFunctor(sub, arkFunctor);
}
}   // namespace ns_BSScript_Internal_VirtualMachine_ForEachLoadedType

// @f4 0x1427524b0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_VirtualMachine {
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefPolicy>
class BSTSmartPointer
{
public:
    const BSTSmartPointer& operator=(const BSTSmartPointer&);

private:
    T* ptr;
};

namespace BSScript
{
    class Array;

    namespace Internal
    {
        class VirtualMachine
        {
        public:
            struct LoadedArrayEntry
            {
                BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount> array;
                unsigned int elementCount;
            };
        };
    }
}

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* next;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};

template <class K, class V, template <class, class> class Storage,
          class HashPolicy, class Allocator, unsigned int InitialSize>
struct BSTScatterTableTraits
{
    typedef K Key;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
    typedef HashPolicy Hash;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::Hash
{
    typedef typename Traits::Key Key;
    typedef typename Traits::Entry Entry;

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;

    const Entry* FindEntry(const Entry* table, unsigned int hashValue, const Key& key) const
    {
        const Entry* found = 0;
        if (table) {
            const Entry* entry = table + (size_t(hashValue) & (uiSize - 1));
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != pTerminator);
            }
        }
        return found;
    }

public:
    template <class Out>
    bool GetAt(const Entry* apTable, unsigned int auiHashValue, const Key& aKey, Out& aValue) const
    {
        const Entry* entry = FindEntry(apTable, auiHashValue, aKey);
        const bool found = entry != 0;
        if (found)
            aValue = entry->value;
        return found;
    }
};

typedef BSScript::Internal::VirtualMachine::LoadedArrayEntry LoadedArrayEntry;
typedef BSTScatterTableEntry<uint64_t, LoadedArrayEntry, BSTScatterTableDefaultKVStorage> ArrayEntry;
typedef BSTScatterTableTraits<uint64_t, LoadedArrayEntry, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<uint64_t>,
                              BSTScatterTableHeapAllocator<ArrayEntry>, 8> ArrayTraits;

// src: PC_PDB_2019 0x1427524b0
template bool BSTScatterTableKernel<ArrayTraits>::GetAt<LoadedArrayEntry>(
    const ArrayEntry*, unsigned int, const uint64_t&, LoadedArrayEntry&) const;
}   // namespace ns_BSTScatterTableKernel_GetAt_VirtualMachine

// @f4 0x142752540  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_AttachedScript {
struct ScatterValue {
    void* first;
    void* second;
};

void BSTSmallSharedArray_BSScript_Internal_AttachedScript_operator_assign(ScatterValue& out, const ScatterValue* value);

struct ScatterEntry {
    uint64_t key;
    ScatterValue value;
    ScatterEntry* next;
};

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    ScatterEntry* sentinel;

    bool GetImpl(ScatterEntry* entries, uint32_t hash, const uint64_t& key, ScatterValue& out);
};

// src: reasoned name (scatter-table lookup that copies the value out when the key is found)
bool ScatterTable::GetImpl(ScatterEntry* apTable, uint32_t auiHashValue, const uint64_t& aKey,
                                    ScatterValue& aValue)
{
    ScatterEntry* result = 0;
    if (apTable) {
        ScatterEntry* e = &apTable[auiHashValue & (capacity - 1)];
        if (e && e->next) {
            do {
                if (e->key == aKey) {
                    result = e;
                    break;
                }
                e = e->next;
            } while (e && e != sentinel);
        }
    }
    bool found = result != 0;
    if (found)
        BSTSmallSharedArray_BSScript_Internal_AttachedScript_operator_assign(aValue, &result->value);
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_AttachedScript

// @f4 0x1427525b0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine {
void BSTSmartPointer_operator_assign_BSScript_EventRelay(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine(ChainTable* table, ChainNode* apTable, uint32_t auiHashValue, const uint64_t* aKey, void* aValue) {
    ChainNode* found = 0;
    if (apTable != 0) {
        ChainNode* node = &apTable[(table->bucket_count - 1) & auiHashValue];
        if (node != 0 && node->next != 0) {
            do {
                if (node->key == *aKey) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != 0 && node != table->end_marker);
        }
    }
    bool ok = found != 0;
    if (ok) {
        BSTSmartPointer_operator_assign_BSScript_EventRelay(aValue, &found->value);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine

// @f4 0x142752620  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine_2 {
void BSTSmartPointer_operator_assign_BSScript_BGSGameScriptAnimCallbackMgr(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine_2(ChainTable* table, ChainNode* apTable, uint32_t auiHashValue, const uint64_t* aKey, void* aValue) {
    ChainNode* found = 0;
    if (apTable != 0) {
        ChainNode* node = &apTable[(table->bucket_count - 1) & auiHashValue];
        if (node != 0 && node->next != 0) {
            do {
                if (node->key == *aKey) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != 0 && node != table->end_marker);
        }
    }
    bool ok = found != 0;
    if (ok) {
        BSTSmartPointer_operator_assign_BSScript_BGSGameScriptAnimCallbackMgr(aValue, &found->value);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine_2

// @f4 0x142752690  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSScriptInternalVirtualMachine {
// BSTScatterTableKernel_GetAt_BSScriptInternalVirtualMachine: looks a 64-bit key up in the chain of the bucket of the given hash in a scatter table; when it is
// there, assigns its value (a reference-counted pointer) to the caller's. Returns whether it was found.
// The table is a private stand-in of BSTScatterTable (field names after CommonLibF4 BSTHashMap.h); the counted object
// and its pointer are private stand-ins (BSTSmartPointer-style: the last release deletes the object).

class ObjectTypeInfo
{
public:
    virtual ~ObjectTypeInfo();

    long uiRefCount;
};

template <class T>
class CountedPointer
{
public:
    CountedPointer& operator=(T* ptr)
    {
        T* old = _ptr;
        if (ptr != old)
        {
            if (ptr)
                _InterlockedIncrement(&ptr->uiRefCount);
            _ptr = ptr;
            if (old && _InterlockedDecrement(&old->uiRefCount) == 0)
                delete old;
        }
        return *this;
    }

    CountedPointer& operator=(const CountedPointer& other) { return *this = other._ptr; }

    T* _ptr;
};

class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        CountedPointer<ObjectTypeInfo> value;
        Entry* next;
    };

    bool BSTScatterTableKernel_GetAt_BSScriptInternalVirtualMachine(Entry* table, uint32_t hash, const uint64_t& key, CountedPointer<ObjectTypeInfo>& value) const;

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
};

bool ScatterTable::BSTScatterTableKernel_GetAt_BSScriptInternalVirtualMachine(Entry* apTable, uint32_t auiHashValue, const uint64_t& aKey,
                                 CountedPointer<ObjectTypeInfo>& aValue) const
{
    Entry* result = 0;
    if (apTable)
    {
        Entry* entry = &apTable[auiHashValue & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == aKey)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }

    bool found = result != 0;
    if (found)
        aValue = result->value;
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSScriptInternalVirtualMachine

// @f4 0x142752730  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSScriptInternalVirtualMachine_2 {
void BSTSmartPointer_operator_assign_ScriptNode(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool BSTScatterTableKernel_GetAt_BSScriptInternalVirtualMachine_2(ChainTable* table, ChainNode* apTable, uint32_t auiHashValue, const uint64_t* aKey, void* aValue) {
    ChainNode* found = 0;
    if (apTable != 0) {
        ChainNode* node = &apTable[(table->bucket_count - 1) & auiHashValue];
        if (node != 0 && node->next != 0) {
            do {
                if (node->key == *aKey) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != 0 && node != table->end_marker);
        }
    }
    bool ok = found != 0;
    if (ok) {
        BSTSmartPointer_operator_assign_ScriptNode(aValue, &found->value);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSScriptInternalVirtualMachine_2

// @f4 0x1427527a0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine {
struct Entry {
    int key;
    int pad_a;
    uint64_t value;
    Entry* next;
};

struct Table {
    uint32_t field_00;
    uint32_t size;
    uint64_t field_08;
    Entry* end;
};

extern void BSTSmartPointer_operator_assign_BSScript_Stack_BSTSmartPointerIntrusiveRefCount_BSScriptInternalVirtualMachine(void* destination, uint64_t* source);

// Looks up a key in a chained hash table and copies the value out when found.
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine(Table* table, Entry* apTable, unsigned int auiHashValue, const int* aKey, void* aValue)
{
    Entry* found = 0;
    if (apTable) {
        Entry* entry = &apTable[(table->size - 1) & auiHashValue];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->end);
        }
    }

    bool result = found != 0;
    if (result) {
        BSTSmartPointer_operator_assign_BSScript_Stack_BSTSmartPointerIntrusiveRefCount_BSScriptInternalVirtualMachine(aValue, &found->value);
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine

// @f4 0x142752810  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine_3 {

struct ManagedPointer
{
    ManagedObject* object;
};

ManagedPointer* BSTSmartPointer_operator_assign_BSScript_Struct_BSTSmartPointerIntrusiveRefCount_BSScriptInternalVirtualMachin(ManagedPointer* destination, const ManagedPointer& source);
struct HashEntry
{
    uint64_t key;
    ManagedPointer value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t count;
    uint32_t capacity;
    HashEntry* entries;
    HashEntry* end;

    void Find(HashEntry*& found, HashEntry* buckets, uint32_t hash, const uint64_t& key) const
    {
        found = 0;
        if (buckets)
        {
            HashEntry* entry = buckets + (size_t(capacity - 1) & size_t(hash));
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != end);
            }
        }
    }

    bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine_3(HashEntry* buckets, uint32_t hash, const uint64_t& key, ManagedPointer& value) const;
};

bool HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine_3(HashEntry* apTable, uint32_t auiHashValue, const uint64_t& aKey, ManagedPointer& aValue) const
{
    HashEntry* entry;
    Find(entry, apTable, auiHashValue, aKey);
    bool found = entry != 0;
    if (found)
        BSTSmartPointer_operator_assign_BSScript_Struct_BSTSmartPointerIntrusiveRefCount_BSScriptInternalVirtualMachin(&aValue, entry->value);
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine_3

// @f4 0x142752880  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSScriptInternalVirtualMachine_3 {
// BSTScatterTableKernel_GetAt_BSScriptInternalVirtualMachine_3: looks a 64-bit key up in the chain of the bucket of the given hash in a scatter table; when it is
// there, assigns its value (a reference-counted pointer) to the caller's. Returns whether it was found.
// The table is a private stand-in of BSTScatterTable (field names after CommonLibF4 BSTHashMap.h); the counted object
// and its pointer are private stand-ins (BSTSmartPointer-style: the last release deletes the object).

class StructTypeInfo
{
public:
    virtual ~StructTypeInfo();

    long uiRefCount;
};

template <class T>
class CountedPointer
{
public:
    CountedPointer& operator=(T* ptr)
    {
        T* old = _ptr;
        if (ptr != old)
        {
            if (ptr)
                _InterlockedIncrement(&ptr->uiRefCount);
            _ptr = ptr;
            if (old && _InterlockedDecrement(&old->uiRefCount) == 0)
                delete old;
        }
        return *this;
    }

    CountedPointer& operator=(const CountedPointer& other) { return *this = other._ptr; }

    T* _ptr;
};

class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        CountedPointer<StructTypeInfo> value;
        Entry* next;
    };

    bool BSTScatterTableKernel_GetAt_BSScriptInternalVirtualMachine_3(Entry* table, uint32_t hash, const uint64_t& key, CountedPointer<StructTypeInfo>& value) const;

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
};

bool ScatterTable::BSTScatterTableKernel_GetAt_BSScriptInternalVirtualMachine_3(Entry* apTable, uint32_t auiHashValue, const uint64_t& aKey,
                                 CountedPointer<StructTypeInfo>& aValue) const
{
    Entry* result = 0;
    if (apTable)
    {
        Entry* entry = &apTable[auiHashValue & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == aKey)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }

    bool found = result != 0;
    if (found)
        aValue = result->value;
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSScriptInternalVirtualMachine_3

// @f4 0x142752920  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSScriptInternalVirtualMachine_4 {
// Hash lookup: walks one bucket chain of 24-byte entries and hands back the
// value of the entry whose key matches.
// src: reasoned name (hash bucket lookup)

struct HashEntry {
    void* key;        // 0x00
    void* value;      // 0x08
    HashEntry* next;  // 0x10
};

struct HashTable {
    uint32_t unk00;       // 0x00
    uint32_t bucketCount; // 0x04
    uint32_t unk08;       // 0x08
    uint32_t unk0c;       // 0x0c
    HashEntry* end;       // 0x10
};

bool BSTScatterTableKernel_GetAt_BSScriptInternalVirtualMachine_4(HashTable* table, HashEntry* apTable, uint32_t auiHashValue, void** aKey, void** aValue)
{
    HashEntry* found = 0;
    if (apTable != 0) {
        HashEntry* entry = &apTable[(table->bucketCount - 1) & auiHashValue];
        if (entry != 0 && entry->next != 0) {
            void* wanted = *aKey;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    bool ok = found != 0;
    if (ok)
        *aValue = found->value;
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSScriptInternalVirtualMachine_4

// @f4 0x142752e50  bscore/bstbtree.h:507
namespace ns_BSTBTreePolicy_InsertEntryAtRoot_BSScript {
struct Node {
    char field_00[0x30];
    Node* next;
    char field_38[0x30];
    uint32_t field_68;
};

struct Pool {
    char field_00[0xc];
    uint32_t count;
    Node* root;
    Node* freeList;
};

Node* BSTObjectArenaScrapAlloc_Allocate(Pool* pool, uint32_t size);
bool BSTBTreePolicy_InsertEntry_BSTSmartPointer_BSScript_Object_BSScriptInternalVirtualMachine_2(Pool* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool BSTBTreePolicy_InsertEntryAtRoot_BSScript(Pool* pool, void* arKey, void* arValue, void* arPreviousValue, bool abRequireUnique)
{
    if (!pool->root) {
        Node* node = pool->freeList;
        if (node) {
            pool->freeList = node->next;
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
            pool->count += 6;
        }
        node->field_68 = 0;
        pool->root = node;
        node->next = 0;
    }
    return BSTBTreePolicy_InsertEntry_BSTSmartPointer_BSScript_Object_BSScriptInternalVirtualMachine_2(pool, &pool->root, arKey, arValue, arPreviousValue, abRequireUnique);
}
}   // namespace ns_BSTBTreePolicy_InsertEntryAtRoot_BSScript

// @f4 0x142752ef0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSScript_StatsEvent_ArrayEqualFunctor {
struct BSTEventSinkBSScript_StatsEvent;  // BSTEventSink<BSScript::StatsEvent>

// BSTArray<BSTEventSink<BSScript::StatsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSScript_StatsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSScript::StatsEvent>*, BSTEventSink<BSScript::StatsEvent>*>: tells whether two items are the same.
struct BSTEventSinkBSScript_StatsEventEqualFunctor {
    bool operator()(const BSTEventSinkBSScript_StatsEvent* a, const BSTEventSinkBSScript_StatsEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSScript_StatsEventPtrArray& arArray, BSTEventSinkBSScript_StatsEvent*& arValue, BSTEventSinkBSScript_StatsEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBSScript_StatsEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSScript_StatsEvent_ArrayEqualFunctor

// @f4 0x142752f50  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSScript_StatsEvent {
struct BSTEventSinkBSScript_StatsEvent;  // BSTEventSink<BSScript::StatsEvent>

// BSTArray<BSTEventSink<BSScript::StatsEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSScript_StatsEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSScript_StatsEventPtrArray& arArray, BSTEventSinkBSScript_StatsEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSScript_StatsEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSScript_StatsEvent

// @f4 0x142752fb0  bscore/bstbtree.h:1018
namespace ns_BSTBTreePolicy_IterateNode_lambda_51394d9e {
struct Node;
struct ObjectBindPolicy
{
    virtual void Reset();
    virtual void Visit(Node* node);
};

struct VisitBindings
{
    ObjectBindPolicy* callbacks[20];
};

struct VisitContext
{
    VisitBindings** bindings;
};

struct Node
{
    Node* values[6];
    Node* children[7];
    uint32_t count;

    int BSTBTreePolicy_IterateNode_lambda_51394d9e(VisitContext* context);
};

int Node::BSTBTreePolicy_IterateNode_lambda_51394d9e(VisitContext* arFunctor)
{
    uint32_t remaining = count;
    if (remaining)
    {
        Node** child = children;
        Node** value = values;
        do
        {
            if (*child)
            {
                int result = (*child)->BSTBTreePolicy_IterateNode_lambda_51394d9e(arFunctor);
                if (result != 1)
                    return result;
            }
            (*arFunctor->bindings)->callbacks[19]->Visit(*value);
            ++child;
            ++value;
        } while (--remaining);
        int result = *child ? (*child)->BSTBTreePolicy_IterateNode_lambda_51394d9e(arFunctor) : 1;
        return result;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTBTreePolicy_IterateNode_lambda_51394d9e

// @f4 0x142753050  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSScript_Stack_BSTSmartPointerIntrusiveRefCount {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct SharedHolder
{
    long refCount;
};

void BSScript_Stack_dtor(SharedHolder* holder);

struct Entry
{
    uint64_t field_00;
    SharedHolder* holder;
    void* payload;
};

typedef void (*EntryCallback)(Entry* entry, SharedHolder** holderSlot);

struct EntryList
{
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

// Runs a callback over each live entry, drops its shared reference, and optionally frees the storage.
void BSTScatterTableBase_KillTable_BSTSmartPointer_BSScript_Stack(EntryList* list, EntryCallback aFunctor, bool abFreeMemory)
{
    Entry* entry = list->entries;
    if (entry != 0)
    {
        uint32_t remaining = list->count;
        if (remaining != 0)
        {
            do
            {
                --remaining;
                if (entry->payload != 0)
                {
                    aFunctor(entry, &entry->holder);
                    SharedHolder* holder = entry->holder;
                    entry->payload = 0;
                    if (holder != 0 && _InterlockedDecrement(&holder->refCount) == 0)
                    {
                        BSScript_Stack_dtor(holder);
                        if (MemoryManager_Instance_uiinitFence != 2)
                        {
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        }
                        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, holder, 0);
                    }
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory)
        {
            Entry* storage = list->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, 0);
            list->count = 0;
            list->entries = 0;
        }
    }
    else
    {
        list->count = 0;
    }
    list->field_08 = list->count;
    list->field_0c = list->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSScript_Stack_BSTSmartPointerIntrusiveRefCount

// @f4 0x142753160  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSScript_Stack_BSTScatterTableScrapAllocator {
extern "C" void BSScript_Stack_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void ScrapHeap_Deallocate(void* a, void* b);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" int MemoryManager_Instance_cbuffer;

struct RefCounted {
    volatile long refCount;
};

struct Cls {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[8];
    void* unk18;
    void* unk20;
};

struct Entry {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

extern "C" void BSTScatterTableBase_KillTable_BSScript_Stack_BSTScatterTableScrapAllocator(Cls* self, void (*aFunctor)(void*, void**), uint8_t abFreeMemory)
{
    Entry* entry = static_cast<Entry*>(self->unk20);
    if (entry != nullptr) {
        uint32_t count = self->unk04;
        if (count != 0) {
            do {
                --count;
                if (entry->unk10 != nullptr) {
                    aFunctor(entry, &entry->unk08);
                    void* ptr = entry->unk08;
                    entry->unk10 = nullptr;
                    if (ptr != nullptr) {
                        if (_InterlockedDecrement(&static_cast<RefCounted*>(ptr)->refCount) == 0) {
                            BSScript_Stack_dtor(ptr);
                            if (MemoryManager_Instance_uiinitFence != 2) {
                                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                            }
                            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, false);
                        }
                    }
                }
                entry = reinterpret_cast<Entry*>(reinterpret_cast<uint8_t*>(entry) + 0x18);
            } while (count != 0);
        }
        if (abFreeMemory != 0) {
            ScrapHeap_Deallocate(self->unk18, self->unk20);
            self->unk04 = 0;
            self->unk20 = nullptr;
        }
    } else {
        self->unk04 = 0;
    }
    uint32_t n = self->unk04;
    self->unk08 = n;
    self->unk0c = n;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSScript_Stack_BSTScatterTableScrapAllocator

// @f4 0x142753250  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSScript_ObjectTypeInfo_BSTSmartPointerIntrusiveRefCount {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, uint32_t options);

inline void ReleaseMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}


void BSFixedString_dtor(BSFixedString* name);

struct ObjectTypeInfo;
struct SharedValueDispatch
{
    void (*Destroy)(ObjectTypeInfo* value, uint32_t flags);
};
struct ObjectTypeInfo
{
    const SharedValueDispatch* dispatch;
    volatile long referenceCount;
};

typedef void (*EntryCallback)(const BSFixedString& name, ObjectTypeInfo*& value);

struct TableEntry
{
    BSFixedString name;
    ObjectTypeInfo* value;
    TableEntry* next;

    void Clear(EntryCallback callback)
    {
        callback(name, value);
        ObjectTypeInfo* previous = value;
        next = 0;
        if (previous && !_InterlockedDecrement(&previous->referenceCount))
            previous->dispatch->Destroy(previous, 1);
        BSFixedString_dtor(&name);
    }
};

struct NameTable
{
    uint32_t sizePolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSearchIndex;
    TableEntry* chainEnd;
    void* allocationPolicy;
    TableEntry* entries;

    void BSTScatterTableBase_KillTable_BSTSmartPointer_BSScript_ObjectTypeInfo(EntryCallback callback, bool releaseStorage);
};

void NameTable::BSTScatterTableBase_KillTable_BSTSmartPointer_BSScript_ObjectTypeInfo(EntryCallback aFunctor, bool abFreeMemory)
{
    TableEntry* entry = entries;
    if (entry)
    {
        uint32_t remaining = capacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
                entry->Clear(aFunctor);
            ++entry;
        }

        if (abFreeMemory)
        {
            ReleaseMemory(entries);
            capacity = 0;
            entries = 0;
        }
    }
    else
    {
        capacity = 0;
    }

    freeCount = capacity;
    freeSearchIndex = capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSScript_ObjectTypeInfo_BSTSmartPointerIntrusiveRefCount

// @f4 0x142753340  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_ScriptNode {
extern "C" void BSScript_Internal_ScriptNode_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void BSFixedString_dtor(void* self);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct Cls {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x10];
    void* data;
};

struct Entry {
    volatile long refCount;
    uint32_t unk04;
    void* ptr;
    void* unk10;
};

extern "C" void BSTScatterTableBase_KillTable_ScriptNode(Cls* self, void (*aFunctor)(void*, void*), uint8_t abFreeMemory)
{
    Entry* entry = static_cast<Entry*>(self->data);
    if (entry != nullptr) {
        uint32_t count = self->count;
        if (count != 0) {
            do {
                --count;
                if (entry->unk10 != nullptr) {
                    aFunctor(entry, &entry->ptr);
                    Entry* p = static_cast<Entry*>(entry->ptr);
                    entry->unk10 = nullptr;
                    if (p != nullptr) {
                        if (_InterlockedDecrement(&p->refCount) == 0) {
                            BSScript_Internal_ScriptNode_dtor(p);
                            if (MemoryManager_Instance_uiinitFence != 2) {
                                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                            }
                            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
                        }
                    }
                    BSFixedString_dtor(entry);
                }
                entry = reinterpret_cast<Entry*>(reinterpret_cast<uint8_t*>(entry) + 0x18);
            } while (count != 0);
        }
        if (abFreeMemory != 0) {
            void* block = self->data;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
            self->count = 0;
            self->data = nullptr;
        }
    } else {
        self->count = 0;
    }
    uint32_t c = self->count;
    self->unk08 = c;
    self->unk0c = c;
}
}   // namespace ns_BSTScatterTableBase_KillTable_ScriptNode

// @f4 0x142753460  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSScript_StructTypeInfo_BSTSmartPointerIntrusiveRefCount {
class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;  // 00
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* singleton, int* state);

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}


// Smart pointer that releases its object when the last reference goes away.
struct RefCountedPtr
{
    RefCountedObject* object;

    ~RefCountedPtr()
    {
        RefCountedObject* current = object;
        if (current && _InterlockedDecrement(&current->refCount) == 0) {
            delete current;
        }
    }
};

// One slot of a hash table keyed by string.
struct HashEntry
{
    BSFixedString key;    // 00
    RefCountedPtr value;  // 08
    HashEntry* next;      // 10
};

typedef void (*HashEntryVisitor)(HashEntry* entry, RefCountedPtr* value);

// String-keyed hash table of reference-counted objects.
struct HashTable
{
    uint32_t pad00;       // 00
    uint32_t capacity;    // 04
    uint32_t free;        // 08
    uint32_t good;        // 0C
    HashEntry* sentinel;  // 10
    uint64_t pad18;       // 18
    HashEntry* entries;   // 20
};

// Destroys every used slot (after handing it to the visitor) and optionally releases the slot storage.
void BSTScatterTableBase_KillTable_BSTSmartPointer_BSScript_StructTypeInfo(HashTable* table, HashEntryVisitor aFunctor, bool abFreeMemory)
{
    HashEntry* entry = table->entries;
    if (entry) {
        uint32_t count = table->capacity;
        while (count) {
            --count;
            if (entry->next) {
                aFunctor(entry, &entry->value);
                RefCountedObject* object = entry->value.object;
                entry->next = 0;
                if (object && _InterlockedDecrement(&object->refCount) == 0) {
                    delete object;
                }
                entry->key.~BSFixedString();
            }
            ++entry;
        }
        if (abFreeMemory) {
            HashEntry* storage = table->entries;
            GetMemoryManager().Deallocate(storage, false);
            table->capacity = 0;
            table->entries = 0;
        }
    } else {
        table->capacity = 0;
    }
    table->free = table->capacity;
    table->good = table->capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSScript_StructTypeInfo_BSTSmartPointerIntrusiveRefCount

// @f4 0x142753550  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_TargetList {
// Generic shapes for a table of named, reference-counted entries.
struct BSFixedString {
    uint64_t handle;
    ~BSFixedString();
};

struct TargetList {
    uint32_t uiRefCount;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
};

struct TableEntry {
    BSFixedString name;
    TargetList* value;
    uint64_t flag;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t EntryPages_Root_pVoidPrev;
    uint64_t EntryPages_Root_pVoidNext;
    TableEntry* entries;
};

typedef void (*EntryCallback)(TableEntry* entry, TargetList** value);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* guard);
extern void BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(void* object, void (*handler)(), bool flag);
extern void BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy();

inline void ReleaseStorage(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(memory, false);
}

void BSTScatterTableBase_KillTable_TargetList(EntryTable* table, EntryCallback aFunctor, bool abFreeMemory)
{
    TableEntry* entries = table->entries;
    if (entries) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entries->flag != 0) {
                    aFunctor(entries, &entries->value);
                    TargetList* value = entries->value;
                    entries->flag = 0;
                    if (value) {
                        if (_InterlockedDecrement(reinterpret_cast<long*>(&value->uiRefCount)) == 0) {
                            BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(&value->field_10, BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy, true);
                            ReleaseStorage(value);
                        }
                    }
                    entries->name.~BSFixedString();
                }
                ++entries;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            ReleaseStorage(table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_TargetList

// @f4 0x142753680  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSScriptInternalVirtualMachine {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_BSScriptInternalVirtualMachine(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                aFunctor(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSScriptInternalVirtualMachine

// @f4 0x142753740  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_VirtualMachine {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

inline void HeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(memory, false);
}

struct Array {
    long uiRefCount;
};

// Destroys the object's members (the reference count has reached zero).
void BSScript_Array_dtor(Array* object);

struct ObjectEntry {
    void* key;
    Array* value;
    void* unk10;
    ObjectEntry* next;
};

typedef void (*EntryVisitor)(ObjectEntry* entry, Array** value);

struct ObjectTable {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    void* sentinel;
    void* unk18;
    ObjectEntry* entries;

    void BSTScatterTableBase_KillTable_VirtualMachine(EntryVisitor visitor, bool freeMemory);
};

// Passes every used entry to the visitor, releases its object and empties the table, optionally freeing the storage.
void ObjectTable::BSTScatterTableBase_KillTable_VirtualMachine(EntryVisitor aFunctor, bool abFreeMemory)
{
    ObjectEntry* entry = entries;
    if (entry) {
        uint32_t remaining = capacity;
        while (remaining) {
            --remaining;
            if (entry->next) {
                aFunctor(entry, &entry->value);
                Array* object = entry->value;
                entry->next = 0;
                if (object && _InterlockedDecrement(&object->uiRefCount) == 0) {
                    BSScript_Array_dtor(object);
                    HeapFree(object);
                }
            }
            ++entry;
        }
        if (abFreeMemory) {
            HeapFree(entries);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    free = capacity;
    good = capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_VirtualMachine

// @f4 0x142753850  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_AttachedScript {
extern uint32_t BSScript_Object_DecRef(void* p);
extern void BSScript_Object_dtor(void* p);
extern void MemoryManager_UpdateInitState(void* mgr, uint32_t* initState);
extern void MemoryManager_Deallocate(void* mgr, void* ptr, bool aligned);

extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

__forceinline void BSFree(void* p) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, p, false);
}

struct SmallSharedArr {
    uint32_t size;
    uint32_t unk04;
    uint64_t data;

    __forceinline ~SmallSharedArr() {
        if (size == 1) {
            data &= ~1ULL;
            void* p = (void*)data;
            if (p && BSScript_Object_DecRef(p) == 0) {
                BSScript_Object_dtor(p);
                BSFree(p);
            }
        }
    }
};

struct ScatterEntry {
    uint64_t key;
    SmallSharedArr value;
    ScatterEntry* next;

    __forceinline ~ScatterEntry() {
        next = 0;
    }
};

typedef void (*Callback)(const uint64_t&, const SmallSharedArr&);

struct ScatterTableBase {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    uint64_t unk18;
    ScatterEntry* entries;

    void KillTable(Callback fn, bool freeMem);
};

// src: PC_PDB_2019 0x142753850
void ScatterTableBase::KillTable(Callback aFunctor, bool abFreeMemory) {
    ScatterEntry* cur = entries;
    if (cur) {
        uint32_t rem = capacity;
        while (rem) {
            --rem;
            if (cur->next) {
                aFunctor(cur->key, cur->value);
                cur->~ScatterEntry();
            }
            ++cur;
        }
        if (abFreeMemory) {
            BSFree(entries);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    freeCount = capacity;
    lastFreeIndex = capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_AttachedScript

// @f4 0x142753970  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_Internal_EventRelay {
extern char BSTScatterTableKernel_NoOpFunctor_TargetList;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void BSTScatterTableBase_KillTable_TargetList(void* object, void* table, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

struct SharedBlock {
    long refCount;
    long field_04;
    void* field_08;
    char payload;
};

struct Entry {
    void* field_00;
    SharedBlock* shared;
    void* active;
};

typedef void (*EntryCallback)(Entry* entry, SharedBlock** shared);

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* EntryPages_Root_pVoidPrev;
    void* EntryPages_Root_pVoidNext;
    Entry* entries;
};

static inline void HeapFree(void* memory) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// Runs a callback over every live entry, releases its shared block, and optionally frees the storage.
void BSTScatterTableBase_KillTable_Internal_EventRelay(EntryTable* table, EntryCallback aFunctor, bool abFreeMemory) {
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->active) {
                    aFunctor(entry, &entry->shared);
                    SharedBlock* shared = entry->shared;
                    entry->active = 0;
                    if (shared) {
                        if (_InterlockedDecrement(&shared->refCount) == 0) {
                            BSTScatterTableBase_KillTable_TargetList(&shared->payload, &BSTScatterTableKernel_NoOpFunctor_TargetList, true);
                            HeapFree(shared);
                        }
                    }
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            HeapFree(table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_Internal_EventRelay

// @f4 0x142753a90  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_uint64_Object {
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,
//     BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, ...>, 8>::KillTable
// src: PDB 1.10.155

// BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> // src: PDB 1.10.155
struct ScriptObjectPtr
{
    void *pPtr; // +0
};

// BSTScatterTableEntry<unsigned __int64, BSTSmartPointer<BSScript::Object>, ...> // src: PDB 1.10.155
struct ScriptObjectEntry
{
    unsigned __int64 Key;     // +0
    ScriptObjectPtr Value;    // +8
    ScriptObjectEntry *pNext; // +0x10
};

// BSTScatterTableBase for this instantiation // src: PDB 1.10.155
struct ScriptObjectTable
{
    char pad_0;
    unsigned int uiSize;        // +4
    unsigned int uiFree;        // +8
    unsigned int uiLastFree;    // +0xC
    char pad_10[0x10];
    ScriptObjectEntry *pTable;  // +0x20
};

typedef void (__fastcall *ScriptObjectFunctor)(const unsigned __int64 *key, const ScriptObjectPtr *value);

unsigned int __fastcall BSScript_Object_DecRef(void *pObject);                // BSScript::Object::DecRef // src: PDB 1.10.155
void __fastcall BSScript_Object_dtor(void *pObject);                        // BSScript::Object::~Object // src: PDB 1.10.155
void __fastcall MemoryManager_UpdateInitState(unsigned char *buffer, unsigned int *fence); // MemoryManager::UpdateInitState // src: PDB 1.10.155
void __fastcall MemoryManager_Deallocate(unsigned char *buffer, void *pObject, bool release); // MemoryManager::Deallocate // src: PDB 1.10.155

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

void __fastcall BSTScatterTableBase_KillTable_uint64_Object(ScriptObjectTable *table, ScriptObjectFunctor aFunctor, bool abFreeMemory)
{
    ScriptObjectEntry *pTable = table->pTable;
    if (pTable != nullptr)
    {
        unsigned int i = table->uiSize;
        for (; i != 0; ++pTable)
        {
            --i;
            if (pTable->pNext != nullptr)
            {
                aFunctor(&pTable->Key, &pTable->Value);
                void *pPtr = pTable->Value.pPtr;
                pTable->pNext = nullptr;
                if (pPtr != nullptr && BSScript_Object_DecRef(pPtr) == 0)
                {
                    BSScript_Object_dtor(pPtr);
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pPtr, false);
                }
            }
        }
        if (abFreeMemory)
        {
            ScriptObjectEntry *pTable2 = table->pTable;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pTable2, false);
            table->uiSize = 0;
            table->pTable = nullptr;
        }
    }
    else
    {
        table->uiSize = 0;
    }
    unsigned int uiSize = table->uiSize;
    table->uiFree = uiSize;
    table->uiLastFree = uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_uint64_Object

// @f4 0x142753bb0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_Struct {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct SharedHolder
{
    long refCount;
};

void BSScript_Struct_dtor(SharedHolder* holder);

struct Entry
{
    uint64_t field_00;
    SharedHolder* holder;
    void* payload;
};

typedef void (*EntryCallback)(Entry* entry, SharedHolder** holderSlot);

struct EntryList
{
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

// Runs a callback over each live entry, drops its shared reference, and optionally frees the storage.
void BSTScatterTableBase_KillTable_Struct(EntryList* list, EntryCallback aFunctor, bool abFreeMemory)
{
    Entry* entry = list->entries;
    if (entry != 0)
    {
        uint32_t remaining = list->count;
        if (remaining != 0)
        {
            do
            {
                --remaining;
                if (entry->payload != 0)
                {
                    aFunctor(entry, &entry->holder);
                    SharedHolder* holder = entry->holder;
                    entry->payload = 0;
                    if (holder != 0 && _InterlockedDecrement(&holder->refCount) == 0)
                    {
                        BSScript_Struct_dtor(holder);
                        if (MemoryManager_Instance_uiinitFence != 2)
                        {
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        }
                        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, holder, 0);
                    }
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory)
        {
            Entry* storage = list->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, 0);
            list->count = 0;
            list->entries = 0;
        }
    }
    else
    {
        list->count = 0;
    }
    list->field_08 = list->count;
    list->field_0c = list->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_Struct

// @f4 0x142753cc0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_char_17 {
extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;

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

void BSScript_ErrorLogger_PostError_char_17(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_17

// @f4 0x142753d40  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_char_41_BSScriptInternalVirtualMachine {
extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;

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

void BSScript_ErrorLogger_PostError_char_41_BSScriptInternalVirtualMachine(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_41_BSScriptInternalVirtualMachine

// @f4 0x142753dc0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_char_52_BSScriptInternalVirtualMachine {
extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;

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

void BSScript_ErrorLogger_PostError_char_52_BSScriptInternalVirtualMachine(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_52_BSScriptInternalVirtualMachine

// @f4 0x142753e40  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_char_53_BSScriptInternalVirtualMachine {
extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;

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

void BSScript_ErrorLogger_PostError_char_53_BSScriptInternalVirtualMachine(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_53_BSScriptInternalVirtualMachine

// @f4 0x142753ec0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_char_55_BSScriptInternalVirtualMachine {
extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;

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

void BSScript_ErrorLogger_PostError_char_55_BSScriptInternalVirtualMachine(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_55_BSScriptInternalVirtualMachine

// @f4 0x142753f40  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_char_65 {
extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;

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

void BSScript_ErrorLogger_PostError_char_65(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_65

// @f4 0x142753fc0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_char_77 {
extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;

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

void BSScript_ErrorLogger_PostError_char_77(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_77

// @f4 0x142754040  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_char_13 {
extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;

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

void BSScript_ErrorLogger_PostError_char_13(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_13

// @f4 0x1427540c0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_0333d019 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_0333d019_vftable;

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

void BSScript_ErrorLogger_PostError_lambda_0333d019(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_0333d019_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_0333d019

// @f4 0x142754140  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_09405778 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_09405778_vftable;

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

void BSScript_ErrorLogger_PostError_lambda_09405778(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_09405778_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_09405778

// @f4 0x1427541c0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_19622272 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_19622272_vftable;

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

void BSScript_ErrorLogger_PostError_lambda_19622272(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_19622272_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_19622272

// @f4 0x142754240  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_199e09d3 {
// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessage {
    const void* const* vtable;
    void* capture;
    void* message;
};

extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_199e09d3_vftable[];
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* error);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* error);
void BSFixedString_ctor(void** str);
void BSFixedString_dtor(void** str);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* owner, CachedErrorMessage* error, uint32_t severity);

// Builds a cached error message around the captured object and reports it.
void BSScript_ErrorLogger_PostError_lambda_199e09d3(void* owner, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessage error;
    BSScript_ICachedErrorMessage_ctor(&error);
    error.vtable = BSScript_Internal_CachedErrorMessageImpl_lambda_199e09d3_vftable;
    error.capture = aFunctorOrString;
    BSFixedString_ctor(&error.message);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(owner, &error, aSeverity);
    BSFixedString_dtor(&error.message);
    BSScript_ICachedErrorMessage_dtor(&error);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_199e09d3

// @f4 0x1427542c0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_1bea699f {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_1bea699f_vftable;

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

void BSScript_ErrorLogger_PostError_lambda_1bea699f(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_1bea699f_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_1bea699f

// @f4 0x142754340  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_3176f3e9 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_3176f3e9_vftable;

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

void BSScript_ErrorLogger_PostError_lambda_3176f3e9(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_3176f3e9_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_3176f3e9

// @f4 0x1427543c0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_37f8c676 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_37f8c676_vftable;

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

void BSScript_ErrorLogger_PostError_lambda_37f8c676(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_37f8c676_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_37f8c676

// @f4 0x142754440  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_3a565003 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_3a565003_vftable;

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

void BSScript_ErrorLogger_PostError_lambda_3a565003(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_3a565003_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_3a565003

// @f4 0x1427544c0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_42ad8da0 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_42ad8da0_vftable;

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

void BSScript_ErrorLogger_PostError_lambda_42ad8da0(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_42ad8da0_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_42ad8da0

// @f4 0x142754540  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_48fecc7c {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_48fecc7c_vftable;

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

void BSScript_ErrorLogger_PostError_lambda_48fecc7c(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_48fecc7c_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_48fecc7c

// @f4 0x1427545c0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_5b5da570 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_5b5da570_vftable;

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

void BSScript_ErrorLogger_PostError_lambda_5b5da570(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_5b5da570_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_5b5da570

// @f4 0x142754640  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_60beb8b8 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_60beb8b8_vftable;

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

void BSScript_ErrorLogger_PostError_lambda_60beb8b8(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_60beb8b8_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_60beb8b8

// @f4 0x1427546c0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_616ebea3 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_616ebea3_vftable;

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

void BSScript_ErrorLogger_PostError_lambda_616ebea3(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_616ebea3_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_616ebea3

// @f4 0x142754740  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_6c614d21 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_6c614d21_vftable;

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

void BSScript_ErrorLogger_PostError_lambda_6c614d21(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_6c614d21_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_6c614d21

// @f4 0x1427547c0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_727d175a {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_727d175a_vftable;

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

void BSScript_ErrorLogger_PostError_lambda_727d175a(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_727d175a_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_727d175a

// @f4 0x142754840  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_7aa398cd {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_7aa398cd_vftable;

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

void BSScript_ErrorLogger_PostError_lambda_7aa398cd(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_7aa398cd_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_7aa398cd

// @f4 0x1427548c0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_82258dc9 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_82258dc9_vftable;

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

void BSScript_ErrorLogger_PostError_lambda_82258dc9(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_82258dc9_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_82258dc9

// @f4 0x142754940  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_8e322d14 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_8e322d14_vftable;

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

void BSScript_ErrorLogger_PostError_lambda_8e322d14(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_8e322d14_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_8e322d14

// @f4 0x1427549c0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_be3baeb0 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_be3baeb0_vftable;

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

void BSScript_ErrorLogger_PostError_lambda_be3baeb0(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_be3baeb0_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_be3baeb0

// @f4 0x142754a40  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_c87d990e {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_c87d990e_vftable;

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

void BSScript_ErrorLogger_PostError_lambda_c87d990e(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_c87d990e_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_c87d990e

// @f4 0x142754ac0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_lambda_f8b52b4d {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_f8b52b4d_vftable;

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

void BSScript_ErrorLogger_PostError_lambda_f8b52b4d(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_f8b52b4d_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_f8b52b4d

// @f4 0x142754b40  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_32_BSScriptInternalVirtualMachine {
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

extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_32_BSScriptInternalVirtualMachine

// @f4 0x142754bc0  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_33_BSScriptInternalVirtualMachine {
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

extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_33_BSScriptInternalVirtualMachine

// @f4 0x142754c40  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_36_BSScriptInternalVirtualMachine {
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

extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_36_BSScriptInternalVirtualMachine

// @f4 0x142754cc0  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_37_BSScriptInternalVirtualMachine {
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

extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_37_BSScriptInternalVirtualMachine

// @f4 0x142754d40  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_39_BSScriptInternalVirtualMachine {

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

extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_39_BSScriptInternalVirtualMachine

// @f4 0x142754dc0  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_40_BSScriptInternalVirtualMachine {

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

extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_40_BSScriptInternalVirtualMachine

// @f4 0x142754e40  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_41_BSScriptInternalVirtualMachine {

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

extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_41_BSScriptInternalVirtualMachine

// @f4 0x142754ec0  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_42_BSScriptInternalVirtualMachine {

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

extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_42_BSScriptInternalVirtualMachine

// @f4 0x142754f40  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_43_BSScriptInternalVirtualMachine {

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

extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_43_BSScriptInternalVirtualMachine

// @f4 0x142754fc0  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_44_BSScriptInternalVirtualMachine {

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

extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_44_BSScriptInternalVirtualMachine

// @f4 0x142755040  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_45_BSScriptInternalVirtualMachine {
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

extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_45_BSScriptInternalVirtualMachine

// @f4 0x1427550c0  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_46_BSScriptInternalVirtualMachine {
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

extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_46_BSScriptInternalVirtualMachine

// @f4 0x142755140  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_48_BSScriptInternalVirtualMachine {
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

extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_48_BSScriptInternalVirtualMachine

// @f4 0x1427551c0  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_50_BSScriptInternalVirtualMachine {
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

extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_50_BSScriptInternalVirtualMachine

// @f4 0x142755240  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_54_BSScriptInternalVirtualMachine {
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

extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_54_BSScriptInternalVirtualMachine

// @f4 0x1427552c0  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_55_BSScriptInternalVirtualMachine {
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

extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_55_BSScriptInternalVirtualMachine

// @f4 0x142755340  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_58_BSScriptInternalVirtualMachine {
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

extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_58_BSScriptInternalVirtualMachine

// @f4 0x1427553c0  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_59_BSScriptInternalVirtualMachine {

struct CachedErrorMessage {
    const void* const* dispatch;
    const char* text;
    FixedString cachedText;
};

struct IVirtualMachine {
    const void* const* dispatch;

    void ReportError(const CachedErrorMessage& message, uint32_t context)
    {
        enum { ReportErrorSlot = 61 };
        typedef void (*ReportFunction)(IVirtualMachine*, const CachedErrorMessage&, uint32_t);
        reinterpret_cast<ReportFunction>(dispatch[ReportErrorSlot])(this, message, context);
    }

    void BSScript_IVirtualMachine_PostErrorToLogger_char_59_BSScriptInternalVirtualMachine(const char* text, uint32_t context);
};

extern const void* const BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* message);
void BSFixedString_ctor(FixedString* text);
void BSFixedString_dtor(FixedString* text);

void IVirtualMachine::BSScript_IVirtualMachine_PostErrorToLogger_char_59_BSScriptInternalVirtualMachine(const char* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessage message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.text = aFunctorOrString;
    message.dispatch = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    BSFixedString_ctor(&message.cachedText);
    ReportError(message, aSeverity);
    BSFixedString_dtor(&message.cachedText);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_59_BSScriptInternalVirtualMachine

// @f4 0x142755440  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_81 {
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

extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_81

// @f4 0x1427554c0  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_03937cd3 {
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

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_03937cd3_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_03937cd3_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_03937cd3

// @f4 0x142755540  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_305d2cc5 {
// src: PDB 1.10.155
extern const void *BSScript_Internal_CachedErrorMessageImpl_lambda_305d2cc5_vftable[]; // CachedErrorMessageImpl<lambda>::`vftable'

// src: PDB 1.10.155
struct ICachedErrorMessage {
    const void *__vftable;
};

// src: PDB 1.10.155: the cached error handed to the logger adds the captured lambda to the base
struct CachedErrorMessage : ICachedErrorMessage {
    const void *message;
};

void BSScript_ICachedErrorMessage_ctor(void *self);        // ICachedErrorMessage::ICachedErrorMessage
void BSScript_ICachedErrorMessage_dtor(void *self);        // ICachedErrorMessage::~ICachedErrorMessage
void BSFixedString_ctor(BSFixedString *self); // BSFixedString::BSFixedString
void BSFixedString_dtor(BSFixedString *self); // BSFixedString::~BSFixedString

// BSScript::IVirtualMachine::PostErrorToLogger<lambda_305d2cc5>  // src: PDB 1.10.155
// Builds a cached error that carries the lambda and reports it to the logger at the given severity.
void BSScript_IVirtualMachine_PostErrorToLogger_lambda_305d2cc5(void *this_, const void *aFunctorOrString, int aSeverity)
{
    CachedErrorMessage error;
    BSFixedString text[2]; // the formatted text keeps a stack slot of its own

    BSScript_ICachedErrorMessage_ctor(&error);
    error.message = aFunctorOrString;
    error.__vftable = BSScript_Internal_CachedErrorMessageImpl_lambda_305d2cc5_vftable;
    BSFixedString_ctor(&text[0]);

    // src: PDB 1.10.155: vtable slot 0x1e8 is PostCachedErrorToLogger
    typedef void(__fastcall * PostCachedErrorToLoggerFn)(void *, ICachedErrorMessage *, int);
    PostCachedErrorToLoggerFn *methods = *(PostCachedErrorToLoggerFn **)this_;
    methods[0x1e8 / sizeof(void *)](this_, &error, aSeverity);

    BSFixedString_dtor(&text[0]);
    BSScript_ICachedErrorMessage_dtor(&error);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_305d2cc5

// @f4 0x1427555c0  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_313bb608 {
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

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_313bb608_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_313bb608_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_313bb608

// @f4 0x142755640  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_523ce1a6 {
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

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_523ce1a6_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_523ce1a6_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_523ce1a6

// @f4 0x1427556c0  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_65ce5eb2 {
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

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_65ce5eb2_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_65ce5eb2_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_65ce5eb2

// @f4 0x142755740  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_7ae6587c {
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

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_7ae6587c_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_7ae6587c_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_7ae6587c

// @f4 0x1427557c0  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_7d3df9f8 {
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

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_7d3df9f8_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_7d3df9f8_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_7d3df9f8

// @f4 0x142755840  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_86ddea8a {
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

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_86ddea8a_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_86ddea8a_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_86ddea8a

// @f4 0x1427558c0  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_897dc3f8 {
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

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_897dc3f8_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_897dc3f8_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_897dc3f8

// @f4 0x142755940  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_9455d53f {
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

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_9455d53f_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_9455d53f_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_9455d53f

// @f4 0x1427559c0  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_94a0b9b0 {
// A stack-built cached error message entry: the interface base subobject is constructed
// first, then the entry's dispatch table and payload are set, and it is handed to the
// reporting virtual of the sink object.
struct LocalMsg {
    void* vfptr;      // +0x00
    void* field08;    // +0x08
};

// A handle over the reporting context, constructed before the call and released after it.
struct SmartHandle {
    void* field00;    // +0x00
    void* field08;    // +0x08
};

extern "C" char BSScript_Internal_CachedErrorMessageImpl_lambda_94a0b9b0_vftable;                 // the CachedErrorMessageImpl dispatch table
extern "C" void BSScript_ICachedErrorMessage_ctor(void* msg);      // the ICachedErrorMessage base constructor
extern "C" void BSScript_ICachedErrorMessage_dtor(void* msg);      // the ICachedErrorMessage base destructor
extern "C" void BSFixedString_ctor(void* handle);   // the handle constructor
extern "C" void BSFixedString_dtor(void* handle);   // the handle release

// The sink interface stand-in: the report virtual sits at dispatch-table slot 61.
struct IVirtualMachine {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19(); virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23(); virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27(); virtual void s28(); virtual void s29(); virtual void s30(); virtual void s31(); virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35(); virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39(); virtual void s40(); virtual void s41(); virtual void s42(); virtual void s43(); virtual void s44(); virtual void s45(); virtual void s46(); virtual void s47(); virtual void s48(); virtual void s49(); virtual void s50(); virtual void s51(); virtual void s52(); virtual void s53(); virtual void s54(); virtual void s55(); virtual void s56(); virtual void s57(); virtual void s58(); virtual void s59(); virtual void s60();
    virtual void Report(LocalMsg* msg, int a3);
    void PostErrorToLogger(void* aFunctorOrString, int aSeverity);
};

void IVirtualMachine::PostErrorToLogger(void* aFunctorOrString, int aSeverity) {
    LocalMsg msg;
    BSScript_ICachedErrorMessage_ctor(&msg);
    msg.field08 = aFunctorOrString;
    msg.vfptr = &BSScript_Internal_CachedErrorMessageImpl_lambda_94a0b9b0_vftable;
    SmartHandle handle;
    BSFixedString_ctor(&handle);
    Report(&msg, aSeverity);
    BSFixedString_dtor(&handle);
    BSScript_ICachedErrorMessage_dtor(&msg);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_94a0b9b0

// @f4 0x142755a40  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_9605dbb6 {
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

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_9605dbb6_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_9605dbb6_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_9605dbb6

// @f4 0x142755ac0  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_9c72b51f {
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

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_9c72b51f_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_9c72b51f_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_9c72b51f

// @f4 0x142755b40  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_d269bb3c {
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

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_d269bb3c_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_d269bb3c_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_d269bb3c

// @f4 0x142755bc0  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_d3213256 {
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

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_d3213256_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_d3213256_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_d3213256

// @f4 0x142755c40  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_ece9c0d9 {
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

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_ece9c0d9_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_ece9c0d9_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_ece9c0d9

// @f4 0x142755cc0  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_fb99de77 {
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

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_fb99de77_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_fb99de77_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_fb99de77

// @f4 0x142755d40  bsscript/BSScriptInternalVirtualMachine.cpp:1146
namespace ns_BSScript_Internal_ProcessCleanup_Array {
struct TimedEntry {
    long refCount;
};

struct TimedEntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern float BSPrecisionTimer_fFrequencyMS;
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

int64_t BSPrecisionTimer_GetTimer();
void BSScript_Array_dtor(TimedEntry* entry);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);
void RemoveEntry(TimedEntryArray* entries, uint32_t index)
{
    uint32_t count = 1;
    uint32_t tail = entries->base.size - index - 1;
    TimedEntry* entry = static_cast<TimedEntry**>(entries->allocator.data)[index];
    if (tail < count) {
        count = tail;
    }
    if (entry && _InterlockedDecrement(&entry->refCount) == 0) {
        BSScript_Array_dtor(entry);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, entry, 0);
    }
    entries->base.MoveItems(entries->allocator.data, index, entries->base.size - count, count, sizeof(TimedEntry*));
    --entries->base.size;
}

bool BSScript_Internal_ProcessCleanup_Array(float afTimeBudget, TimedEntryArray* arElementsA, uint32_t* aruiNextToClean)
{
    int64_t start = BSPrecisionTimer_GetTimer();
    bool empty = arElementsA->base.size == 0;
    bool removed = false;
    int64_t budget = static_cast<int64_t>(BSPrecisionTimer_fFrequencyMS * afTimeBudget);
    if (*aruiNextToClean >= arElementsA->base.size) {
        *aruiNextToClean = arElementsA->base.size - 1;
    }
    uint32_t index = *aruiNextToClean;
    if (!empty) {
        do {
            size_t slot = index;
            void** items = static_cast<void**>(arElementsA->allocator.data);
            if (!items[slot] || static_cast<TimedEntry*>(items[slot])->refCount == 1) {
                removed = true;
                RemoveEntry(arElementsA, index);
                empty = arElementsA->base.size == 0;
                if (!empty && *aruiNextToClean >= arElementsA->base.size) {
                    *aruiNextToClean = arElementsA->base.size - 1;
                }
            } else {
                ++index;
            }
            if (index >= arElementsA->base.size) {
                index = 0;
            }
            if (index == *aruiNextToClean) {
                break;
            }
            if (afTimeBudget > 0.0f && BSPrecisionTimer_GetTimer() - start > budget) {
                break;
            }
        } while (!empty);
    }
    *aruiNextToClean = index;
    return removed;
}
}   // namespace ns_BSScript_Internal_ProcessCleanup_Array

// @f4 0x142755ee0  bsscript/BSScriptInternalVirtualMachine.cpp:1146
namespace ns_BSScript_Internal_ProcessCleanup_Object {
// src: PC_PDB_2019 0x142755ee0

extern "C" float BSPrecisionTimer_fFrequencyMS;

class BSPrecisionTimer {
public:
    explicit BSPrecisionTimer(float afTargetMS)
        : iStartTime(GetTimer())
        , iTargetTime(static_cast<__int64>(BSPrecisionTimer_fFrequencyMS * afTargetMS))
    {
    }

    bool HasExpired() const
    {
        return (GetTimer() - iStartTime) > iTargetTime;
    }

    static __int64 GetTimer();

    __int64 iStartTime;
    __int64 iTargetTime;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* apObject)
    {
        if (apObject->DecRef() == 0) {
            apObject->~T();
            MemoryManager::Instance().Deallocate(apObject, false);
        }
    }
};

template <class T, template <class> class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer()
    {
        if (pPtr) {
            RefCount<T>::Release(pPtr);
        }
    }

    T* operator->() const
    {
        return pPtr;
    }

    bool operator!() const
    {
        return pPtr == 0;
    }

    T* pPtr;
};

namespace BSScript {
class IVirtualMachine;
struct ObjectCleanupFunctor;

class Object {
private:
    void ClearCircularRefsToSelf();

public:
    bool GetInUse(unsigned int aExtraRefs) const;
    unsigned int DecRef();
    ~Object();

    uint8_t pad_00[0x18];
    uintptr_t pLockStructure;
    uint64_t hHandle;
    uint32_t uiRefCountAndHandleLock;
    uint8_t pad_2c[0x4];

    friend struct ObjectCleanupFunctor;
};

struct ObjectCleanupFunctor {
    bool operator()(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& apObject) const
    {
        bool bClean = !apObject;
        if (!bClean) {
            if ((apObject->pLockStructure & ~static_cast<uintptr_t>(1)) == 0) {
                apObject->ClearCircularRefsToSelf();
            }
            bClean = !apObject->GetInUse(0);
        }
        return bClean;
    }
};
}

struct ObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool BSScript_Internal_ProcessCleanup_Object(
    float afTimeBudget,
    ObjectArray& arElementsA,
    unsigned int& aruiNextToClean,
    const BSScript::ObjectCleanupFunctor& aCleanupFunctor,
    const char*,
    const BSScript::IVirtualMachine&)
{
    typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;

    BSPrecisionTimer kTimer(afTimeBudget);
    bool bEmpty = (arElementsA.base.size == 0);
    bool bCleaned = false;

    if (aruiNextToClean >= arElementsA.base.size) {
        aruiNextToClean = arElementsA.base.size - 1;
    }

    unsigned int uiCurrent = aruiNextToClean;
    while (!bEmpty) {
        ObjectPtr* pData = static_cast<ObjectPtr*>(arElementsA.allocator.data);
        if (aCleanupFunctor(pData[uiCurrent])) {
            bCleaned = true;

            uint32_t uiMoveCount = 1;
            uint32_t uiTail = arElementsA.base.size - uiCurrent - 1;
            if (uiTail < uiMoveCount) {
                uiMoveCount = uiTail;
            }

            static_cast<ObjectPtr*>(arElementsA.allocator.data)[uiCurrent].~ObjectPtr();
            arElementsA.base.MoveItems(
                arElementsA.allocator.data,
                uiCurrent,
                arElementsA.base.size - uiMoveCount,
                uiMoveCount,
                sizeof(ObjectPtr));
            --arElementsA.base.size;

            bEmpty = (arElementsA.base.size == 0);
            if (!bEmpty) {
                if (aruiNextToClean >= arElementsA.base.size) {
                    aruiNextToClean = arElementsA.base.size - 1;
                }
            }
        } else {
            ++uiCurrent;
        }

        if (uiCurrent >= arElementsA.base.size) {
            uiCurrent = 0;
        }

        if (uiCurrent == aruiNextToClean) {
            break;
        }

        if (afTimeBudget > 0.0f && kTimer.HasExpired()) {
            break;
        }
    }

    aruiNextToClean = uiCurrent;
    return bCleaned;
}
}   // namespace ns_BSScript_Internal_ProcessCleanup_Object

// @f4 0x1427560b0  bsscript/BSScriptInternalVirtualMachine.cpp:1146
namespace ns_BSScript_Internal_ProcessCleanup_Struct {
struct TimedEntry {
    long refCount;
};

struct TimedEntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern float BSPrecisionTimer_fFrequencyMS;
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

int64_t BSPrecisionTimer_GetTimer();
void BSScript_Struct_dtor(TimedEntry* entry);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);
void RemoveEntry(TimedEntryArray* entries, uint32_t index)
{
    uint32_t count = 1;
    uint32_t tail = entries->base.size - index - 1;
    TimedEntry* entry = static_cast<TimedEntry**>(entries->allocator.data)[index];
    if (tail < count) {
        count = tail;
    }
    if (entry && _InterlockedDecrement(&entry->refCount) == 0) {
        BSScript_Struct_dtor(entry);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, entry, 0);
    }
    entries->base.MoveItems(entries->allocator.data, index, entries->base.size - count, count, sizeof(TimedEntry*));
    --entries->base.size;
}

bool BSScript_Internal_ProcessCleanup_Struct(float afTimeBudget, TimedEntryArray* arElementsA, uint32_t* aruiNextToClean)
{
    int64_t start = BSPrecisionTimer_GetTimer();
    bool empty = arElementsA->base.size == 0;
    bool removed = false;
    int64_t budget = static_cast<int64_t>(BSPrecisionTimer_fFrequencyMS * afTimeBudget);
    if (*aruiNextToClean >= arElementsA->base.size) {
        *aruiNextToClean = arElementsA->base.size - 1;
    }
    uint32_t index = *aruiNextToClean;
    if (!empty) {
        do {
            size_t slot = index;
            void** items = static_cast<void**>(arElementsA->allocator.data);
            if (!items[slot] || static_cast<TimedEntry*>(items[slot])->refCount == 1) {
                removed = true;
                RemoveEntry(arElementsA, index);
                empty = arElementsA->base.size == 0;
                if (!empty && *aruiNextToClean >= arElementsA->base.size) {
                    *aruiNextToClean = arElementsA->base.size - 1;
                }
            } else {
                ++index;
            }
            if (index >= arElementsA->base.size) {
                index = 0;
            }
            if (index == *aruiNextToClean) {
                break;
            }
            if (afTimeBudget > 0.0f && BSPrecisionTimer_GetTimer() - start > budget) {
                break;
            }
        } while (!empty);
    }
    *aruiNextToClean = index;
    return removed;
}
}   // namespace ns_BSScript_Internal_ProcessCleanup_Struct

// @f4 0x142756250  bscore/bstbtree.h:966
namespace ns_BSTBTreePolicy_Search_BSScript {
// addr: 0x140063c60
// src: reasoned from disassembly
class TESObjectREFR;

struct NoOpSearchFunctor
{
};

// Node of the b-tree: up to 6 keys and 7 child pointers, the key count at the end.
struct BTreeSearchNode
{
    TESObjectREFR * m_keys[6];
    BTreeSearchNode * m_children[7];
    unsigned int m_uiCount;
};

// Descends the tree from apNode following the key arKey refers to, binary
// searching each level; true if a key compares equal, false at a null child.
bool BSTBTreePolicy_Search_BSTSmartPointer(BTreeSearchNode const * apNode, TESObjectREFR * const & arKey, NoOpSearchFunctor & arFunctor)
{
    BTreeSearchNode const * pNode = apNode;
    bool bResult = false;
    for (;;)
    {
        unsigned int uiCount = pNode->m_uiCount;
        unsigned int uiLow = 0;
        unsigned int uiHigh = uiCount;
        if (uiCount)
        {
            TESObjectREFR * pKey = arKey;
            while (uiLow < uiHigh)
            {
                unsigned int uiMid = (uiLow + uiHigh) >> 1;
                if (pKey <= pNode->m_keys[uiMid])
                    uiHigh = uiMid;
                else
                    uiLow = uiMid + 1;
            }
            if (uiHigh < uiCount && pNode->m_keys[uiHigh] == pKey)
            {
                bResult = true;
                break;
            }
        }
        pNode = pNode->m_children[uiHigh];
        if (!pNode)
            break;
    }
    return bResult;
}
}   // namespace ns_BSTBTreePolicy_Search_BSScript

// @f4 0x1427562d0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine {
struct RefCounted {
    volatile long refCount;
};

extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);
void BSScript_Stack_dtor(RefCounted* obj);
}

struct SmartPtr {
    RefCounted* ptr;

    __forceinline SmartPtr& operator=(const SmartPtr& other) {
        RefCounted* old = ptr;
        RefCounted* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                BSScript_Stack_dtor(old);
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Instance_cbuffer.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr(const SmartPtr& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    SmartPtr value;
    UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry* next;

    UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry(const uint32_t& newKey, const SmartPtr& newValue, UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntryKernel;
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry* sentinel;

    UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry* entries);

    // src: reasoned name (insert key / smart-pointer entry into scatter table without growing)
    bool InsertEntry(UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr* value);
};

bool UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntryKernel::InsertEntry(UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const SmartPtr* aValue) {
    bool result = false;
    if (entries) {
        UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry* freeEntry = GetNewEntry(entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry), entry, sizeof(UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry));
                        home->next = freeEntry;
                        new (entry) UintBSTSmartPointerBSScript_StackBSTSmartPointerIntrusiveRefCountEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine

// @f4 0x1427564b0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine_2 {
struct Stack {
    volatile long refCount;
};

extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);
void BSScript_Stack_dtor(Stack* obj);
}

struct SmartPtr {
    Stack* ptr;

    __forceinline SmartPtr& operator=(const SmartPtr& other) {
        Stack* old = ptr;
        Stack* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                BSScript_Stack_dtor(old);
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Instance_cbuffer.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr(const SmartPtr& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry {
    uint32_t key;
    SmartPtr value;
    ScatterEntry* next;

    ScatterEntry(const uint32_t& newKey, const SmartPtr& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSScript_Stack_BSTScatterTableScrapAllocator(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    // src: reasoned name (insert key / smart-pointer entry into scatter table without growing)
    bool InsertEntry(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr* value);
};

bool ScatterTable::InsertEntry(ScatterEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const SmartPtr* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSScript_Stack_BSTScatterTableScrapAllocator(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine_2

// @f4 0x142756690  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSScriptInternalVirtualMachine {

extern "C" void BSFixedString_ctor_2(FixedStr* dst, const FixedStr* src);

struct ObjectTypeInfo {
    virtual ~ObjectTypeInfo();
    volatile long refCount;
};

struct SmartPtr {
    ObjectTypeInfo* ptr;

    __forceinline void InitFrom(const SmartPtr& o) {
        ptr = o.ptr;
        if (o.ptr) {
            _InterlockedIncrement(&o.ptr->refCount);
        }
    }

    __forceinline void Assign(const SmartPtr& o) {
        ObjectTypeInfo* old = ptr;
        ObjectTypeInfo* np = o.ptr;
        if (np != old) {
            if (np) {
                _InterlockedIncrement(&np->refCount);
            }
            ptr = np;
            if (old && (_InterlockedExchangeAdd(&old->refCount, -1) - 1) == 0) {
                delete old;
            }
        }
    }
};

struct ScatterEntry;
struct ScatterTable;

extern "C" void BSTScatterTableKernel_ConstructEntry_BSScriptInternalVirtualMachine(ScatterEntry* dst, ScatterEntry* next, const FixedStr* key, const SmartPtr* value);
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSScript_ObjectTypeInfo_BSTSmartPointerIntrusiveRefCount(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, const void* key, uint32_t seed);

struct ScatterEntry {
    FixedStr key;
    SmartPtr value;
    ScatterEntry* next;

    __forceinline ScatterEntry(ScatterEntry* nextEntry, const FixedStr& newKey, const SmartPtr& newValue) {
        BSFixedString_ctor_2(&key, &newKey);
        value.InitFrom(newValue);
        next = nextEntry;
    }
};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const FixedStr* key, const SmartPtr* value);
};

// src: PC_PDB_2019 0x142756690
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const FixedStr* aKey, const SmartPtr* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *aKey, *aValue);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.pData == aKey->pData) {
                    cur->value.Assign(*aValue);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSScript_ObjectTypeInfo_BSTSmartPointerIntrusiveRefCount(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key.pData, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_BSScriptInternalVirtualMachine(freeEntry, entry->next, aKey, aValue);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_BSScriptInternalVirtualMachine(entry, sentinel, aKey, aValue);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSScriptInternalVirtualMachine

// @f4 0x142756840  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSScriptInternalVirtualMachine_2 {
struct BSFixedString;
extern "C" void BSFixedString_ctor_2(BSFixedString* dst, const BSFixedString* src);

struct BSFixedString {
    void* pData;
    __forceinline BSFixedString(const BSFixedString& o) { BSFixedString_ctor_2(this, &o); }
};

extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);
void BSScript_Internal_ScriptNode_dtor(RefObj* obj);
}

struct SmartPtr {
    RefObj* ptr;

    __forceinline SmartPtr& operator=(const SmartPtr& other) {
        RefObj* old = ptr;
        RefObj* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                BSScript_Internal_ScriptNode_dtor(old);
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Instance_cbuffer.Deallocate(old, false);
            }
        }
        return *this;
    }

    __forceinline SmartPtr(const SmartPtr& other) : ptr(other.ptr) {
        if (other.ptr) { _InterlockedIncrement(&other.ptr->refCount); }
    }
};

struct ScatterEntry;
extern "C" void BSTScatterTableKernel_ConstructEntry_ScriptNode(ScatterEntry* dst, ScatterEntry* next, const BSFixedString* key, const SmartPtr* value);

struct ScatterEntry {
    BSFixedString key;
    SmartPtr value;
    ScatterEntry* next;

    __forceinline ScatterEntry(ScatterEntry* nextEntry, const BSFixedString& newKey, const SmartPtr& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_ScriptNode(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const BSFixedString* key, const SmartPtr* value);
};

// src: PC_PDB_2019 0x142756840
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const BSFixedString* aKey, const SmartPtr* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *aKey, *aValue);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.pData == aKey->pData) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_ScriptNode(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key.pData, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_ScriptNode(freeEntry, entry->next, aKey, aValue);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_ScriptNode(entry, sentinel, aKey, aValue);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSScriptInternalVirtualMachine_2

// @f4 0x142756a10  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSScript_BSScriptInternalVirtualMachine {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);
void BSScript_Array_dtor(RefObj* obj);
}

struct SmartPtr {
    RefObj* ptr;

    __forceinline SmartPtr& operator=(const SmartPtr& other) {
        RefObj* old = ptr;
        RefObj* p = other.ptr;
        if (p != old) {
            if (p) { _InterlockedIncrement(&p->refCount); }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                BSScript_Array_dtor(old);
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Instance_cbuffer.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr(const SmartPtr& other) : ptr(other.ptr) {
        if (other.ptr) { _InterlockedIncrement(&other.ptr->refCount); }
    }
};

struct LoadedArrayEntry {
    SmartPtr arr;
    uint32_t flag;
    LoadedArrayEntry(const LoadedArrayEntry& o) : arr(o.arr), flag(o.flag) {}
    __forceinline LoadedArrayEntry& operator=(const LoadedArrayEntry& o) {
        arr = o.arr;
        flag = o.flag;
        return *this;
    }
};

struct ScatterEntry {
    uint64_t key;
    LoadedArrayEntry value;
    ScatterEntry* next;
    ScatterEntry(const uint64_t& newKey, const LoadedArrayEntry& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_VirtualMachine(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const LoadedArrayEntry* value);
};

// src: PC_PDB_2019 0x142756a10
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const uint64_t* aKey, const LoadedArrayEntry* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_VirtualMachine(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSScript_BSScriptInternalVirtualMachine

// @f4 0x142756c00  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BSScriptInternalVirtualMachine {
struct SharedArr { uint64_t unk00[2]; };
extern "C" void BSTSmallSharedArray_BSScript_Internal_AttachedScript_operator_assign(SharedArr* dst, const SharedArr* src);
struct ScatterEntry;
struct ScatterTable;

extern "C" {
void BSTScatterTableDefaultKVStorage_ctor_AttachedScript(ScatterEntry* dst, const uint64_t* key, const SharedArr* value);
}
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_AttachedScript(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterEntry {
    uint64_t key;
    SharedArr value;
    ScatterEntry* next;

    __forceinline ScatterEntry(ScatterEntry* nextEntry, const uint64_t& newKey, const SharedArr& newValue) {
        BSTScatterTableDefaultKVStorage_ctor_AttachedScript(this, &newKey, &newValue); next = nextEntry;
    }
};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const SharedArr* value);
};

// src: PC_PDB_2019 0x142756c00
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const uint64_t* aKey, const SharedArr* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *aKey, *aValue);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    BSTSmallSharedArray_BSScript_Internal_AttachedScript_operator_assign(&cur->value, aValue);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_AttachedScript(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(entry->next, *aKey, *aValue);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(sentinel, *aKey, *aValue);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BSScriptInternalVirtualMachine

// @f4 0x142756d60  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine {
struct SmartPtr {
    RefObj* ptr;
    SmartPtr(const SmartPtr& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry {
    uint64_t key;
    SmartPtr value;
    ScatterEntry* next;
    ScatterEntry(const uint64_t& newKey, const SmartPtr& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_Internal_EventRelay(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
extern void BSTSmartPointer_operator_assign_BSScript_EventRelay(SmartPtr* dst, const SmartPtr* src);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const SmartPtr* value);
};

// src: PC_PDB_2019 0x142756d60
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const uint64_t* aKey, const SmartPtr* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    BSTSmartPointer_operator_assign_BSScript_EventRelay(&cur->value, aValue);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_Internal_EventRelay(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine

// @f4 0x142756f00  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine_2 {
struct Object { uint64_t unk00; };
extern "C" void BSScript_Object_IncRef(Object* obj);

struct SmartPtr {
    Object* ptr;
    __forceinline SmartPtr(const SmartPtr& other) : ptr(other.ptr) {
        if (other.ptr) {
            BSScript_Object_IncRef(other.ptr);
        }
    }
};

extern "C" void BSTSmartPointer_operator_assign_BSScript_BGSGameScriptAnimCallbackMgr(SmartPtr* dst, const SmartPtr* src);

struct ScatterEntry;
extern "C" void BSTScatterTableKernel_ConstructEntry_uint64_Object(ScatterEntry* dst, ScatterEntry* next, const uint64_t* key, const SmartPtr* value);

struct ScatterEntry {
    uint64_t key;
    SmartPtr value;
    ScatterEntry* next;

    __forceinline ScatterEntry(ScatterEntry* nextEntry, const uint64_t& newKey, const SmartPtr& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_uint64_Object(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const SmartPtr* value);
};

// src: PC_PDB_2019 0x142756f00
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const uint64_t* aKey, const SmartPtr* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *aKey, *aValue);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    BSTSmartPointer_operator_assign_BSScript_BGSGameScriptAnimCallbackMgr(&cur->value, aValue);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_uint64_Object(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_uint64_Object(freeEntry, entry->next, aKey, aValue);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_uint64_Object(entry, sentinel, aKey, aValue);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine_2

// @f4 0x142757080  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine_3 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);
void BSScript_Struct_dtor(RefObj* obj);
}

struct SmartPtr {
    RefObj* ptr;

    __forceinline SmartPtr& operator=(const SmartPtr& other) {
        RefObj* old = ptr;
        RefObj* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                BSScript_Struct_dtor(old);
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Instance_cbuffer.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr(const SmartPtr& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry {
    uint64_t key;
    SmartPtr value;
    ScatterEntry* next;

    ScatterEntry(const uint64_t& newKey, const SmartPtr& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_Struct(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const SmartPtr* value);
};

// src: PC_PDB_2019 0x142757080
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const uint64_t* aKey, const SmartPtr* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_Struct(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine_3

// @f4 0x142757270  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSScriptInternalVirtualMachine_3 {
struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_uint64_BSTScatterTableHeapAllocator(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_BSScriptInternalVirtualMachine_3(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BSScriptInternalVirtualMachine_3(
    ScatterTableEntry* entries,
    uint32_t           auiHashValue,
    const uint64_t*    aKey,
    const uint64_t*    aValue) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_uint64_BSTScatterTableHeapAllocator(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSScriptInternalVirtualMachine_3

// @f4 0x1427573e0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BSScriptInternalVirtualMachine_2 {
struct SharedArr { uint64_t unk00[2]; };
extern "C" void BSTSmallSharedArray_BSScript_Internal_AttachedScript_operator_assign(SharedArr* dst, const SharedArr* src);
struct ScatterEntry;
struct ScatterTable;

extern "C" {
void BSTScatterTableDefaultKVStorage_ctor_AttachedScript(ScatterEntry* dst, const uint64_t* key, const SharedArr* value);
}
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_AttachedScript(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterEntry {
    uint64_t key;
    SharedArr value;
    ScatterEntry* next;

    __forceinline ScatterEntry(ScatterEntry* nextEntry, const uint64_t& newKey, const SharedArr& newValue) {
        BSTScatterTableDefaultKVStorage_ctor_AttachedScript(this, &newKey, &newValue); next = nextEntry;
    }
};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const SharedArr* value, SharedArr& prevOut);
};

// src: PC_PDB_2019 0x1427573e0
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const uint64_t* aKey, const SharedArr* aValue, SharedArr& arPreviousValueHandler) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *aKey, *aValue);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    BSTSmallSharedArray_BSScript_Internal_AttachedScript_operator_assign(&arPreviousValueHandler, &cur->value);
                    BSTSmallSharedArray_BSScript_Internal_AttachedScript_operator_assign(&cur->value, aValue);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_AttachedScript(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(entry->next, *aKey, *aValue);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(sentinel, *aKey, *aValue);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BSScriptInternalVirtualMachine_2

// @f4 0x142757550  bscore/bstbtree.h:251
namespace ns_BSTBTreePolicy_SetAtImpl_BSTSmartPointer_BSScript_Object_BSScriptInternalVirtualMachine {
void* BSTBTreePolicy_InsertEntryAtRoot_BSScript(void* a, void* b, void* c, void* d, bool flag);

// Calls BSTBTreePolicy_InsertEntryAtRoot_BSScript with the flag clear.
void* BSTBTreePolicy_SetAtImpl_BSTSmartPointer_BSScript_Object_BSScriptInternalVirtualMachine(void* a, void* arKey, void* arValue, void* arPreviousValue)
{
    return BSTBTreePolicy_InsertEntryAtRoot_BSScript(a, arKey, arValue, arPreviousValue, false);
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_BSTSmartPointer_BSScript_Object_BSScriptInternalVirtualMachine

// @f4 0x142757570  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BSScriptInternalVirtualMachine {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_BSScript_Stack_BSTSmartPointerIntrusiveRefCount(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BSScriptInternalVirtualMachine(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_BSScript_Stack_BSTSmartPointerIntrusiveRefCount(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BSScriptInternalVirtualMachine

// @f4 0x142757600  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BSScriptInternalVirtualMachine_2 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine_2(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_BSScript_Stack_BSTScatterTableScrapAllocator(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BSScriptInternalVirtualMachine_2(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BSScriptInternalVirtualMachine_2(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_BSScript_Stack_BSTScatterTableScrapAllocator(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BSScriptInternalVirtualMachine_2

// @f4 0x142757690  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSScriptInternalVirtualMachine {
void BSTScatterTableBase_Rehash_BSScript_ObjectTypeInfo_BSTSmartPointerIntrusiveRefCount(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSScriptInternalVirtualMachine(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSScriptInternalVirtualMachine(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSScriptInternalVirtualMachine(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BSScript_ObjectTypeInfo_BSTSmartPointerIntrusiveRefCount(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSScriptInternalVirtualMachine

// @f4 0x142757720  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSScriptInternalVirtualMachine_2 {
void BSTScatterTableBase_Rehash_ScriptNode(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSScriptInternalVirtualMachine_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSScriptInternalVirtualMachine_2(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSScriptInternalVirtualMachine_2(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_ScriptNode(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSScriptInternalVirtualMachine_2

// @f4 0x1427577b0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSScript_BSScriptInternalVirtualMachine {
void BSTScatterTableBase_Rehash_VirtualMachine(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSScript_BSScriptInternalVirtualMachine(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSScript_BSScriptInternalVirtualMachine(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSScript_BSScriptInternalVirtualMachine(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_VirtualMachine(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSScript_BSScriptInternalVirtualMachine

// @f4 0x142757840  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BSScriptInternalVirtualMachine {
void BSTScatterTableBase_Rehash_AttachedScript(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BSScriptInternalVirtualMachine(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BSScriptInternalVirtualMachine(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BSScriptInternalVirtualMachine(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_AttachedScript(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BSScriptInternalVirtualMachine

// @f4 0x1427578d0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine {
void BSTScatterTableBase_Rehash_Internal_EventRelay(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_Internal_EventRelay(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine

// @f4 0x142757960  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine_2 {
void BSTScatterTableBase_Rehash_uint64_Object(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine_2(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine_2(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_uint64_Object(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine_2

// @f4 0x1427579f0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine_3 {
struct CacheEntry;
struct CacheValue;

struct CacheKey
{
    uint64_t value;
};

struct CacheTable
{
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    CacheEntry* chainEnd;
    void* allocator;
    CacheEntry* entries;

    void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine_3(const CacheKey& key, const CacheValue& value, bool& inserted);
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t value, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine_3(CacheTable* table, CacheEntry* entries, uint32_t hash,
                   const CacheKey& key, const CacheValue& value, bool& inserted);
void BSTScatterTableBase_Rehash_Struct(CacheTable* table);

inline uint32_t HashKey(const CacheKey& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key.value, 0);
    return hash;
}

void CacheTable::BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine_3(const CacheKey& aKey, const CacheValue& aValue, bool& arPreviousValue)
{
    uint32_t hash = HashKey(aKey);
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine_3(this, entries, hash, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_Struct(this);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmartPointer_BSScriptInternalVirtualMachine_3

// @f4 0x142757a80  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_uint64_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_uint64_BSTScatterTableHeapAllocator(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSScriptInternalVirtualMachine_3(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_uint64_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSScriptInternalVirtualMachine_3(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_uint64_BSTScatterTableHeapAllocator(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint64_BSTScatterTableKernel

// @f4 0x142757b10  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BSScriptInternalVirtualMachine_2 {
void BSTScatterTableBase_Rehash_AttachedScript(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BSScriptInternalVirtualMachine_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BSScriptInternalVirtualMachine_2(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BSScriptInternalVirtualMachine_2(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_AttachedScript(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BSScriptInternalVirtualMachine_2

// @f4 0x142757cc0  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_BSScript_Internal_CodeTasklet_ctor {
void BSTArrayBase_ctor(void* apThis);

void** BSScrapArray_BSScript_Internal_CodeTasklet_ctor(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	BSTArrayBase_ctor(apThis + 3);
	return apThis;
}
}   // namespace ns_BSScrapArray_BSScript_Internal_CodeTasklet_ctor

// @f4 0x142757d20  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_BSScript_StatsEvent_BSTArrayHeapAllocator_ctor {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_BSTEventSink_BSScript_StatsEvent_BSTArrayHeapAllocator_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_BSScript_StatsEvent_BSTArrayHeapAllocator_ctor

// @f4 0x142757d40  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSScript_Internal_CodeTasklet_BSScrapArrayAllocator_ctor {
void BSTArrayBase_ctor(void* apThis);

void** BSTArray_BSScript_Internal_CodeTasklet_BSScrapArrayAllocator_ctor(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	BSTArrayBase_ctor(apThis + 3);
	return apThis;
}
}   // namespace ns_BSTArray_BSScript_Internal_CodeTasklet_BSScrapArrayAllocator_ctor

// @f4 0x142757d70  bscore/BSTArray.inl:56
namespace ns_BSTArray_BSScript_Internal_CodeTasklet_BSTArrayHeapAllocator_ctor {
// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTArray_BSScript_Internal_CodeTasklet_BSTArrayHeapAllocator_ctor(PointerEntryArray* array, uint32_t aiReserveSize)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, aiReserveSize, sizeof(PointerEntry));
    return array;
}
}   // namespace ns_BSTArray_BSScript_Internal_CodeTasklet_BSTArrayHeapAllocator_ctor

// @f4 0x142757dd0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSScript_Internal_FunctionMessage_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSScript_Internal_FunctionMessage_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BSScript_Internal_FunctionMessage_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_BSScript_Internal_FunctionMessage_BSTArrayHeapAllocator_ctor

// @f4 0x142757df0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_QueuedUnbindRefs {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_QueuedUnbindRefs: construct the array allocator and base, then return it.
void* BSTArray_ctor_QueuedUnbindRefs(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_QueuedUnbindRefs

// @f4 0x142757e10  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSScript_Internal_SuspendedStack_BSScrapArrayAllocator_ctor {
// Constructs an object holding a BSTArrayBase subobject: clears the leading
// scalar fields, then runs the array's constructor and returns this.
void BSTArrayBase_ctor(void* array);

struct Holder {
    void* field00;
    void* field08;
    uint32_t field10;
    uint32_t pad14;
    BSTArrayBase array18;
};

Holder* BSTArray_BSScript_Internal_SuspendedStack_BSScrapArrayAllocator_ctor(Holder* self)
{
    self->field00 = nullptr;
    self->field08 = nullptr;
    self->field10 = 0;
    BSTArrayBase_ctor(&self->array18);
    return self;
}
}   // namespace ns_BSTArray_BSScript_Internal_SuspendedStack_BSScrapArrayAllocator_ctor

// @f4 0x142757e40  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSScript_Internal_SuspendedStack_BSTArrayHeapAllocator_ctor {
struct ArrayStorage {
    void* data;
    uint32_t capacity;
};
struct ArraySize {
    uint32_t count;
};
struct Array {
    ArrayStorage storage;
    ArraySize size;
    Array* BSTArray_BSScript_Internal_SuspendedStack_BSTArrayHeapAllocator_ctor();
};

ArrayStorage* BSTArrayHeapAllocator_ctor(ArrayStorage*);
ArraySize* BSTArrayBase_ctor(ArraySize*);

Array* Array::BSTArray_BSScript_Internal_SuspendedStack_BSTArrayHeapAllocator_ctor()
{
    BSTArrayHeapAllocator_ctor(&storage);
    BSTArrayBase_ctor(&size);
    return this;
}
}   // namespace ns_BSTArray_BSScript_Internal_SuspendedStack_BSTArrayHeapAllocator_ctor

// @f4 0x142757e60  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_Array {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_Array: construct the array allocator and base, then return it.
void* BSTArray_ctor_Array(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_Array

// @f4 0x142757e80  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_ObjectTypeInfo {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_ObjectTypeInfo: construct the array allocator and base, then return it.
void* BSTArray_ctor_ObjectTypeInfo(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_ObjectTypeInfo

// @f4 0x142757ea0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_ScriptNode {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_ScriptNode: construct the array allocator and base, then return it.
void* BSTArray_ctor_ScriptNode(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_ScriptNode

// @f4 0x142757ec0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_Struct {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_Struct: construct the array allocator and base, then return it.
void* BSTArray_ctor_Struct(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_Struct

// @f4 0x142757ee0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_PendingLatentReturn {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_PendingLatentReturn: construct the array allocator and base, then return it.
void* BSTArray_ctor_PendingLatentReturn(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_PendingLatentReturn

// @f4 0x142758020  bscore/bstbtree.h:1212
namespace ns_BSTBTree_ctor_BSScript {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTree_ctor_BSScript(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTBTree_ctor_BSScript

// @f4 0x142758070  bscore/bstbtree.h:212
namespace ns_BSTBTreePolicy_ctor_BSScript {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTreePolicy_ctor_BSScript(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTBTreePolicy_ctor_BSScript

// @f4 0x142758110  bssystem/BSTMessageQueue.h:237
namespace ns_BSTCommonStaticMessageQueue_BSScript_Internal_SuspendedStack_128_ctor {
// vftable for this message queue // src: PDB 1.10.155
extern const unsigned char BSTCommonStaticMessageQueue_BSScript_Internal_SuspendedStack_128_vftable[];

// ObjQueueBase constructor for the embedded lock-free queue // src: PDB 1.10.155
extern "C" void BSTLocklessQueue_ObjQueueBase_ctor_BSScript(void* queueBuffer);

// src: PDB 1.10.155
struct BSTCommonStaticMessageQueue
{
    const unsigned char* vftable;            // 0x00
    unsigned char pad0[0x80 - 0x08];         // 0x08
    unsigned char QueueBuffer[0x1c00];       // 0x80
    void* pLLQueue;                          // 0x1c80
};

// BSTCommonStaticMessageQueue<BSScript::Internal::SuspendedStack,128> constructor // src: PDB 1.10.155
BSTCommonStaticMessageQueue* BSTCommonStaticMessageQueue_BSScript_Internal_SuspendedStack_128_ctor(BSTCommonStaticMessageQueue* self)
{
    unsigned char* queueBuffer = self->QueueBuffer;
    self->vftable = BSTCommonStaticMessageQueue_BSScript_Internal_SuspendedStack_128_vftable;
    if (queueBuffer)
    {
        BSTLocklessQueue_ObjQueueBase_ctor_BSScript(queueBuffer);
        self->pLLQueue = queueBuffer;
    }
    else
    {
        self->pLLQueue = nullptr;
    }
    return self;
}
}   // namespace ns_BSTCommonStaticMessageQueue_BSScript_Internal_SuspendedStack_128_ctor

// @f4 0x1427582d0  bscore/bstscraphashmap.h:63
namespace ns_BSTDefaultScrapScatterTable_ctor_Stack {
void BSTScatterTableBase_ctor_Stack(void* apThis);

void* BSTDefaultScrapScatterTable_ctor_Stack(void* apThis)
{
	BSTScatterTableBase_ctor_Stack(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScrapScatterTable_ctor_Stack

// @f4 0x1427582f0  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSScript_StatsEvent_ctor {
// BSTEventSource_BSScript_StatsEvent_ctor: a constructor: a free spin lock, three empty arrays and a cleared flag; returns the object.
// src: reasoned (name unknown; BSTArray and BSSpinLock from the shared headers)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

// One BSTArray: its heap block, then its count.
struct Array {
    Array()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~Array();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The engine's spin lock as this code sees it: both fields are written one at a time.
struct BSSpinLock {
    union {
        struct {
            volatile uint32_t owningThread;  // 00
            volatile uint32_t lockCount;     // 04
        };
        volatile uint64_t state;  // 00, both fields at once
    };
};

struct Object {
    Object* BSTEventSource_BSScript_StatsEvent_ctor();

    BSSpinLock  lock;    // 00
    Array first;   // 08
    Array second;  // 20
    Array third;   // 38
    bool            flag;    // 50
};

Object* Object::BSTEventSource_BSScript_StatsEvent_ctor()
{
    lock.owningThread = 0;
    lock.lockCount = 0;
    lock.state;  // read back once
    first.Array::Array();
    second.Array::Array();
    third.Array::Array();
    flag = false;
    return this;
}
}   // namespace ns_BSTEventSource_BSScript_StatsEvent_ctor

// @f4 0x142758510  bscore/bsthashmap.h:153
namespace ns_BSTHashMapBase_ctor_Stack {
void BSTScatterTableBase_ctor_Stack(void*);

void* BSTHashMapBase_ctor_Stack(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_Stack(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_Stack

// @f4 0x142758530  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_Object {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTHashMapBase_ctor_Object(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTHashMapBase_ctor_Object

// @f4 0x1427586e0  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_FunctionMessage {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_FunctionMessage(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_FunctionMessage

// @f4 0x142758720  bssystem/bstpointerandflags.h:154
namespace ns_BSTPointerAndFlags_ctor_BSScriptInternalVirtualMachine {
struct Handle {
    uintptr_t bits;
};
void BSScript_Object_IncRef(void* object);

// Copy-constructs the tagged handle (when there is storage), adding a reference to the object.
Handle* BSTPointerAndFlags_ctor_BSScriptInternalVirtualMachine(Handle* handle, const Handle* arOther)
{
    if (handle) {
        handle->bits = arOther->bits & ~static_cast<uintptr_t>(1);
        if (handle->bits) {
            BSScript_Object_IncRef(reinterpret_cast<void*>(handle->bits));
        }
    }
    handle->bits = arOther->bits;
    return handle;
}
}   // namespace ns_BSTPointerAndFlags_ctor_BSScriptInternalVirtualMachine

// @f4 0x142758760  bssystem/bstpointerandflags.h:147
namespace ns_BSTPointerAndFlags_ctor_BSScriptInternalVirtualMachine_2 {
struct Holder {
    void* object;
};
void BSScript_Object_IncRef(void* object);

// Copy-constructs the holder in place (when there is room) and adds a reference to its object.
Holder* BSTPointerAndFlags_ctor_BSScriptInternalVirtualMachine_2(Holder* holder, const Holder* arspInitial)
{
    if (holder) {
        holder->object = arspInitial->object;
        if (arspInitial->object) {
            BSScript_Object_IncRef(arspInitial->object);
        }
    }
    return holder;
}
}   // namespace ns_BSTPointerAndFlags_ctor_BSScriptInternalVirtualMachine_2

// @f4 0x142758910  bscore/BSTScatterTable.h:1012
namespace ns_BSTScatterTableBase_ctor_Stack {
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern uint32_t BSTScatterTableKernel_deadbeef_BSScript_Stack_BSTScatterTableScrapAllocator;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry {
    uint64_t payload[2];
    ScrapEntry* next;
};

struct ScrapStorage {
    ScrapHeap* heap;
    ScrapEntry* entries;

    ScrapStorage() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        heap = MemoryManager_Instance_cbuffer.GetThreadScrapHeap();
    }
};

struct ScrapTable {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage storage;

    void ClearEntries() {
        ScrapEntry* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x18)
    ScrapTable(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable::ScrapTable(uint32_t auiSize)
    : capacity(CalcPow2Cap(auiSize)),
      freeCount(capacity),
      sentinel(&BSTScatterTableKernel_deadbeef_BSScript_Stack_BSTScatterTableScrapAllocator),
      lastFreeIndex(capacity)
{
    storage.entries = auiSize != 0
        ? static_cast<ScrapEntry*>(ScrapHeap_Allocate(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry), 0x10))
        : 0;
    if (auiSize != 0) {
        ClearEntries();
    }
}
}   // namespace ns_BSTScatterTableBase_ctor_Stack

// @f4 0x142758b60  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_ctor_ScriptNode {
struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
};

void BSFixedString_ctor_2(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

TargetObject* BSTScatterTableDefaultKVStorage_ctor_ScriptNode(TargetObject* object, void* aKey, void** aValue)
{
    BSFixedString_ctor_2(object, aKey);
    object->unknown008 = *aValue;
    if (*aValue != NULL)
        _InterlockedIncrement((long*)*aValue);
    return object;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_ScriptNode

// @f4 0x142758bd0  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_ctor_AttachedScript {
struct Resource;
void BSScript_Object_IncRef(Resource* resource);

struct ResourceHandle
{
    uintptr_t taggedPointer;

    void CopyFrom(const ResourceHandle& source)
    {
        taggedPointer = source.taggedPointer & ~uintptr_t(1);
        if (taggedPointer)
            BSScript_Object_IncRef(reinterpret_cast<Resource*>(taggedPointer));
        taggedPointer = source.taggedPointer;
    }
};

struct ResourceValue
{
    uint32_t kind;
    ResourceHandle handle;
};

struct ResourceEntry
{
    const void* key;
    ResourceValue value;
};

ResourceEntry* BSTScatterTableDefaultKVStorage_ctor_AttachedScript(ResourceEntry* destination, const void* const& aKey,
                              const ResourceValue& aValue)
{
    destination->key = aKey;
    destination->value.kind = aValue.kind;
    if (destination->value.kind == 1)
    {
        ResourceHandle* handle = &destination->value.handle;
        if (handle)
            handle->CopyFrom(aValue.handle);
    }
    else
        destination->value.handle.taggedPointer = aValue.handle.taggedPointer;
    return destination;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_AttachedScript

// @f4 0x142758c70  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_ctor_uint64_Object {
struct Object {
    void* first;   // 00
    void* second;  // 08
};
void BSScript_Object_IncRef(void* second);

// Stores both pointers, adding a reference to the second through BSScript_Object_IncRef.
Object* BSTScatterTableDefaultKVStorage_ctor_uint64_Object(Object* object, void** aKey, void** aValue)
{
    object->first = *aKey;
    object->second = *aValue;
    if (*aValue) {
        BSScript_Object_IncRef(*aValue);
    }
    return object;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_uint64_Object

// @f4 0x142758d00  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_ScriptNode {
void BSFixedString_ctor_2(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTScatterTableEntry_ctor_ScriptNode(char* self, char* apNext, char* aKey, char* aValue)
{
    BSFixedString_ctor_2(self, aKey);
    char* value2 = *reinterpret_cast<char**>(aValue);
    *reinterpret_cast<char**>((self + 0x8)) = value2;
    char* value3 = *reinterpret_cast<char**>(aValue);
    if (value3 != 0) {
        long interlockedIncrement = _InterlockedIncrement(reinterpret_cast<long*>(value3));
    }
    *reinterpret_cast<char**>((self + 0x10)) = apNext;
    return self;
}
}   // namespace ns_BSTScatterTableEntry_ctor_ScriptNode

// @f4 0x142758d80  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_AttachedScript {
struct Object;

struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
};

void BSTScatterTableDefaultKVStorage_ctor_AttachedScript(Object*, unsigned __int64, unsigned __int64);

Object* BSTScatterTableEntry_ctor_AttachedScript(Object* apThis, unsigned __int64 apNext, unsigned __int64 aKey, unsigned __int64 aValue)
{
	BSTScatterTableDefaultKVStorage_ctor_AttachedScript(apThis, aKey, aValue);
	apThis->u18 = apNext;
	return apThis;
}
}   // namespace ns_BSTScatterTableEntry_ctor_AttachedScript

// @f4 0x142758dd0  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_uint64_Object {
void BSScript_Object_IncRef(void* object); // adds a reference

// src: reasoned
struct Binding
{
    Binding(void* data, void* const* a, void* const* b);

    void* a;    // 0x00
    void* b;    // 0x08
    void* data; // 0x10
};

// Constructor (b is counted).
Binding::Binding(void* apNext, void* const* aKey, void* const* aValue)
{
    a = *aKey;
    b = *aValue;
    if (*aValue)
        BSScript_Object_IncRef(*aValue);
    data = apNext;
}
}   // namespace ns_BSTScatterTableEntry_ctor_uint64_Object

// @f4 0x1427590c0  bscore/bstscraphashmap.h:32
namespace ns_BSTScatterTableScrapAllocator_ctor_Stack {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_Stack(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_Stack

// @f4 0x142759100  bscore/bstscraphashmap.h:83
namespace ns_BSTScrapHashMap_ctor_Stack {
void BSTScatterTableBase_ctor_Stack(void*);

void* BSTScrapHashMap_ctor_Stack(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_Stack(ptr);
    return apArg1;
}
}   // namespace ns_BSTScrapHashMap_ctor_Stack

// @f4 0x142759120  bscore/bstscrapset.h:48
namespace ns_BSTScrapSet_ctor_BSTSmartPointer {
struct PoolNode {
    char pad[0x30];
    void* next;
    char pad38[0x30];
    uint32_t count;
};

struct NodePool {
    char pad[8];
    uint32_t used;
    uint32_t kind;
    PoolNode* head;
    void* tail;
};

void BSTObjectArenaScrapAllocBase_ctor(NodePool* pool);
PoolNode* BSTObjectArenaScrapAlloc_Allocate(NodePool* pool, uint32_t size);

// src: reasoned name (initializes the pool and allocates its first node)
NodePool* InitNodePool(NodePool* pool)
{
    BSTObjectArenaScrapAllocBase_ctor(pool);
    pool->kind = 6;
    pool->used = 0;
    pool->head = 0;
    pool->tail = 0;
    PoolNode* node = BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
    node->count = 0;
    node->next = 0;
    pool->head = node;
    return pool;
}
}   // namespace ns_BSTScrapSet_ctor_BSTSmartPointer

// @f4 0x142759170  bscore/bstsmallsharedarray.h:111
namespace ns_BSTSmallSharedArray_BSScript_Internal_AttachedScript_ctor {
uint64_t BSScript_Object_IncRef(uint64_t);

uint64_t BSTSmallSharedArray_BSScript_Internal_AttachedScript_ctor(uint64_t self, uint64_t arOther)
{
    uint64_t result;
    const uint32_t value101 = *reinterpret_cast<const uint32_t*>(arOther);
    *reinterpret_cast<uint32_t*>(self) = value101;
    if (!(value101 != 1)) {
        if (!(self + 0x8 == 0)) {
            const uint64_t value391 = *reinterpret_cast<const uint64_t*>(arOther + 0x8);
            *reinterpret_cast<uint64_t*>(self + 0x8) = (value391 & 0xfffffffffffffffeULL);
            if (!((value391 & 0xfffffffffffffffeULL) == 0)) {
                BSScript_Object_IncRef((value391 & 0xfffffffffffffffeULL));
            }
            const uint64_t value571 = *reinterpret_cast<const uint64_t*>(arOther + 0x8);
            *reinterpret_cast<uint64_t*>(self + 0x8) = value571;
        }
    } else {
        const uint64_t value831 = *reinterpret_cast<const uint64_t*>(arOther + 0x8);
        *reinterpret_cast<uint64_t*>(self + 0x8) = value831;
    }
    result = self;
    return result;
}
}   // namespace ns_BSTSmallSharedArray_BSScript_Internal_AttachedScript_ctor

// @f4 0x1427592c0  bscore/bstfreelist.h:350
namespace ns_BSTStaticFreeList_BSScript_Internal_FunctionMessage_1024_ctor {
extern void* BSTStaticFreeList_BSScript_Internal_FunctionMessage_1024_vftable;

struct Node
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Node* next;
};

struct Pool
{
    void* vtable;
    long lock;
    Node* head;
    Node nodes[1024];
};

Pool* BSTStaticFreeList_BSScript_Internal_FunctionMessage_1024_ctor(Pool* pool)
{
    pool->vtable = &BSTStaticFreeList_BSScript_Internal_FunctionMessage_1024_vftable;
    Node* first = &pool->nodes[0];
    pool->lock = 0;
    pool->head = 0;

    Node* node = first;
    for (int i = 1023; i >= 0; --i)
    {
        node->next = 0;
        ++node;
    }

    pool->head = first;

    while (_InterlockedCompareExchange((long*)&pool->lock, 1, 0) != 0)
    {
    }
    _mm_mfence();

    Node* current = first;
    for (uint64_t i = 0; i < 1023; ++i)
    {
        current->next = current + 1;
        ++current;
    }
    current->next = 0;

    _mm_mfence();
    _InterlockedCompareExchange((long*)&pool->lock, 0, 1);

    return pool;
}
}   // namespace ns_BSTStaticFreeList_BSScript_Internal_FunctionMessage_1024_ctor

// @f4 0x142759350  bscore/bstscrapstlallocator.h:48
namespace ns_BSTThreadScrapSTLAllocator_ctor_bool_BSScrapArray_Variable_BSScriptInternalVirtualMachine {
struct Obj;

Obj* BSTThreadScrapSTLAllocator_ctor_bool_BSScrapArray_Variable_BSScriptInternalVirtualMachine(Obj* self)
{
    return self;
}
}   // namespace ns_BSTThreadScrapSTLAllocator_ctor_bool_BSScrapArray_Variable_BSScriptInternalVirtualMachine

// @f4 0x142759360  bscore/bstscrapstlallocator.h:41
namespace ns_BSTThreadScrapSTLAllocator_ctor_bool_BSScrapArray_Variable_BSScriptInternalVirtualMachine_2 {
struct Holder;

Holder* BSTThreadScrapSTLAllocator_ctor_bool_BSScrapArray_Variable_BSScriptInternalVirtualMachine_2(Holder* self)
{
    return self;
}
}   // namespace ns_BSTThreadScrapSTLAllocator_ctor_bool_BSScrapArray_Variable_BSScriptInternalVirtualMachine_2

// @f4 0x142759370  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_0333d019_ctor {
// src: RTTI (vtable of BSScript::Internal::CachedErrorMessageImpl<lambda_0333d019...>);
// the two helpers are the base constructor and the smart-pointer member constructor.
extern "C" void BSScript_ICachedErrorMessage_ctor(void* self);
extern "C" void* BSFixedString_ctor(void* self);
extern "C" char BSScript_Internal_CachedErrorMessageImpl_lambda_0333d019_vftable[];

void* BSScript_Internal_CachedErrorMessageImpl_lambda_0333d019_ctor(void* self, uint64_t aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(self);
    *(uint64_t*)((char*)self + 8) = aFunctor;
    *(uint64_t*)self = (uint64_t)&BSScript_Internal_CachedErrorMessageImpl_lambda_0333d019_vftable;
    BSFixedString_ctor((char*)self + 0x10);
    return self;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_0333d019_ctor

// @f4 0x1427593b0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_03937cd3_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_03937cd3_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_03937cd3_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_03937cd3_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_03937cd3_ctor

// @f4 0x1427593f0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_09405778_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_09405778_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_09405778_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_09405778_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_09405778_ctor

// @f4 0x142759430  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_19622272_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_19622272_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_19622272_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_19622272_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_19622272_ctor

// @f4 0x142759470  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_199e09d3_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_199e09d3_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_199e09d3_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_199e09d3_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_199e09d3_ctor

// @f4 0x1427594b0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_1bea699f_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_1bea699f_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_1bea699f_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_1bea699f_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_1bea699f_ctor

// @f4 0x1427594f0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_305d2cc5_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_305d2cc5_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_305d2cc5_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_305d2cc5_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_305d2cc5_ctor

// @f4 0x142759530  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_313bb608_ctor {
struct CachedErrorMessageStorage {
    const void* const* vtable;
    const void* messageContext;
    unsigned char messageData;
};

extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_313bb608_vftable[];
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageStorage* message);
void BSFixedString_ctor(void* messageData);

// src: RTTI CachedErrorMessageImpl; REASONED initializes the cached message and its context.
CachedErrorMessageStorage* InitializeCachedErrorMessage(CachedErrorMessageStorage* message,
                                                       const void* aFunctor) {
    BSScript_ICachedErrorMessage_ctor(message);
    message->messageContext = aFunctor;
    message->vtable = BSScript_Internal_CachedErrorMessageImpl_lambda_313bb608_vftable;
    BSFixedString_ctor(&message->messageData);
    return message;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_313bb608_ctor

// @f4 0x142759570  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3176f3e9_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_3176f3e9_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_3176f3e9_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_3176f3e9_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3176f3e9_ctor

// @f4 0x1427595b0  bsscript/BSScriptErrorLogger.h:159
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_37f8c676_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_37f8c676_ctor(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_37f8c676_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}

// @f4 0x1427595f0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3a565003_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_3a565003_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_3a565003_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_3a565003_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3a565003_ctor

// @f4 0x142759630  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_42ad8da0_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_42ad8da0_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_42ad8da0_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_42ad8da0_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_42ad8da0_ctor

// @f4 0x142759670  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_48fecc7c_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_48fecc7c_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_48fecc7c_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_48fecc7c_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_48fecc7c_ctor

// @f4 0x1427596b0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_523ce1a6_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_523ce1a6_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_523ce1a6_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_523ce1a6_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_523ce1a6_ctor

// @f4 0x1427596f0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5b5da570_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_5b5da570_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_5b5da570_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_5b5da570_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5b5da570_ctor

// @f4 0x142759730  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_60beb8b8_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_60beb8b8_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_60beb8b8_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_60beb8b8_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_60beb8b8_ctor

// @f4 0x142759770  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_616ebea3_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_616ebea3_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_616ebea3_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_616ebea3_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_616ebea3_ctor

// @f4 0x1427597b0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_65ce5eb2_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_65ce5eb2_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_65ce5eb2_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_65ce5eb2_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_65ce5eb2_ctor

// @f4 0x1427597f0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_6c614d21_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_6c614d21_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_6c614d21_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_6c614d21_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_6c614d21_ctor

// @f4 0x142759830  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_727d175a_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_727d175a_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_727d175a_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_727d175a_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_727d175a_ctor

// @f4 0x142759870  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7aa398cd_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_7aa398cd_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_7aa398cd_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_7aa398cd_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7aa398cd_ctor

// @f4 0x1427598b0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7ae6587c_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_7ae6587c_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_7ae6587c_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_7ae6587c_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7ae6587c_ctor

// @f4 0x1427598f0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7d3df9f8_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_7d3df9f8_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_7d3df9f8_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_7d3df9f8_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7d3df9f8_ctor

// @f4 0x142759930  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_82258dc9_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_82258dc9_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_82258dc9_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_82258dc9_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_82258dc9_ctor

// @f4 0x142759970  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_86ddea8a_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_86ddea8a_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_86ddea8a_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_86ddea8a_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_86ddea8a_ctor

// @f4 0x1427599b0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_897dc3f8_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_897dc3f8_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_897dc3f8_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_897dc3f8_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_897dc3f8_ctor

// @f4 0x1427599f0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_8e322d14_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_8e322d14_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_8e322d14_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_8e322d14_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_8e322d14_ctor

// @f4 0x142759a30  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9455d53f_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_9455d53f_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_9455d53f_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_9455d53f_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9455d53f_ctor

// @f4 0x142759a70  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_94a0b9b0_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_94a0b9b0_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_94a0b9b0_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_94a0b9b0_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_94a0b9b0_ctor

// @f4 0x142759ab0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9605dbb6_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_9605dbb6_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_9605dbb6_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_9605dbb6_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9605dbb6_ctor

// @f4 0x142759af0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9c72b51f_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_9c72b51f_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_9c72b51f_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_9c72b51f_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9c72b51f_ctor

// @f4 0x142759b30  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_be3baeb0_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_be3baeb0_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_be3baeb0_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_be3baeb0_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_be3baeb0_ctor

// @f4 0x142759b70  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c87d990e_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_c87d990e_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_c87d990e_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_c87d990e_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c87d990e_ctor

// @f4 0x142759bb0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d269bb3c_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_d269bb3c_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_d269bb3c_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_d269bb3c_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d269bb3c_ctor

// @f4 0x142759bf0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d3213256_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_d3213256_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_d3213256_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_d3213256_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d3213256_ctor

// @f4 0x142759c30  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ece9c0d9_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_ece9c0d9_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_ece9c0d9_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_ece9c0d9_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ece9c0d9_ctor

// @f4 0x142759c70  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f8b52b4d_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_f8b52b4d_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_f8b52b4d_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_f8b52b4d_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f8b52b4d_ctor

// @f4 0x142759cb0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_fb99de77_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_fb99de77_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_fb99de77_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_fb99de77_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_fb99de77_ctor

// @f4 0x142759d00
namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_BSScript {
void BSTLocklessQueue_ObjQueueBase_ctor_BSScript(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_BSScript(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_BSScript(apThis);
	return apThis;
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_BSScript

// @f4 0x142759d20  bscore/bstlocklessqueue.h:386
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BSScript {
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : _p(0) {}
    T* _p;
};
namespace BSScript {
class Stack;
namespace Internal {
class IFuncCallQuery;
struct SuspendedStack {
    BSTSmartPointer<Stack> pStack;
    BSTSmartPointer<IFuncCallQuery> pFuncCallQuery;
};
}  // namespace Internal
}  // namespace BSScript
namespace BSTLocklessQueue {

template <class T, uint32_t CAPACITY, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueFetched;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
    __declspec(align(128)) volatile uint32_t uiQueueAlloced;
};

template <class T, uint32_t CAPACITY>
class PtrSingleProdCons {
public:
    PtrSingleProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
};

template <class QueueContainer, class T, uint32_t COUNT, uint32_t UNKNOWN>
class ObjQueueBase {
private:
    ObjQueueBase();

public:
    T ObjectA[COUNT];
    QueueContainer Queued;
    QueueContainer Free;
};

// src: PC_PDB_2019 0x142759d20
template <>
ObjQueueBase<
    PtrMultiProdCons<BSScript::Internal::SuspendedStack, 256, 0>,
    BSScript::Internal::SuspendedStack,
    128,
    0>::ObjQueueBase() {
    for (uint32_t i = 0; i < 128; ++i) {
        Free.Add(&ObjectA[i]);
    }
}

}  // namespace BSTLocklessQueue
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BSScript

// @f4 0x142759f20  bscore/bstlocklessqueue.h:193
namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_BSScript {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void* BSTLocklessQueue_PtrMultiProdCons_ctor_BSScript(void* apArg1)
{
    memset(apArg1, 0, 0x800);
    *(int*)((uint8_t*)apArg1 + 0x800) = 0;
    *(int*)((uint8_t*)apArg1 + 0x900) = 0;
    *(int*)((uint8_t*)apArg1 + 0x880) = 0;
    *(int*)((uint8_t*)apArg1 + 0x980) = 0;
    return apArg1;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_BSScript

// @f4 0x14275a000  bsscript/BSScriptInternalVirtualMachine.h:131
namespace ns_BSScript_Internal_AttachedScript_ctor_BSScriptInternalVirtualMachine {
struct AttachedScript {
    uintptr_t bits;
};
void BSScript_Object_IncRef(void* object);

// Copy-constructs the tagged handle (when there is storage), adding a reference to the object.
AttachedScript* BSScript_Internal_AttachedScript_ctor_BSScriptInternalVirtualMachine(AttachedScript* handle, const AttachedScript* arOther)
{
    if (handle) {
        handle->bits = arOther->bits & ~static_cast<uintptr_t>(1);
        if (handle->bits) {
            BSScript_Object_IncRef(reinterpret_cast<void*>(handle->bits));
        }
    }
    handle->bits = arOther->bits;
    return handle;
}
}   // namespace ns_BSScript_Internal_AttachedScript_ctor_BSScriptInternalVirtualMachine
