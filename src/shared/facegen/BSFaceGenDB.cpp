// Functions of shared/facegen/BSFaceGenDB in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include <vector>
#include <string.h>
#include <string>
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BaseFormComponent.h"
#include <new>
#include "BSIntrusiveRefCounted.h"
#include <type_traits>
#include "BSSpinLock.h"
#include "shared/BSFixedString_dtor_.h"
#include "shared/BSTAtomicValue.h"
#include "shared/Bucket.h"
#include "shared/Container.h"
#include "shared/Ctrl.h"
#include "shared/Cursor.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/EntryNode.h"
#include "shared/Extra.h"
#include "shared/ManagedObject.h"
#include "shared/OwnerStandIn.h"
#include "shared/PointerBlockPool.h"
#include "shared/RbNode.h"
#include "shared/RbTree.h"
#include "shared/Ring.h"
#include "shared/SlotBlock.h"
#include "shared/Token.h"
#include "shared/TreeNode.h"
#include "shared/VolInt.h"
#include "shared/FixedString.h"
#include "shared/RefPtr.h"
#include "shared/RefObj.h"
#include "types/TESModel.h"
#include "types/TESModelTri.h"
#include "types/FanFgFileDataS.h"
#include "types/FanFgResidualS.h"
#include "enums/BSContainer.h"
#include "enums/BSResource.h"

// @f4 0x14066b440  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BSFaceGenDB_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x14066b450  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSFaceGenDB_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BSFaceGenDB_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BSFaceGenDB_lambda_3917b636_operator_call

// @f4 0x14066b4a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSFaceGenDB_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool BSFaceGenDB_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BSFaceGenDB_lambda_4b841932_operator_call

// @f4 0x14066b500  shared/facegen/BSFaceGenDB.cpp:28
namespace ns_BSFaceGenDB_BaseData_ctor {
class BSFixedString {
public:
  BSFixedString(const char *text);
  const char *data;
};
struct TextSource {
  uint64_t context;
  std::string text;
};
struct KeyedFixedString {
  KeyedFixedString(const TextSource &source);
  uint32_t identifier;
  BSFixedString text;
};
// src: reasoned conversion from a standard string into a keyed fixed string.
KeyedFixedString::KeyedFixedString(const TextSource &arFile)
    : identifier(0), text(arFile.text.c_str()) {}
}   // namespace ns_BSFaceGenDB_BaseData_ctor

// @f4 0x14066b650  shared/facegen/BSFaceGenDB.cpp:110
namespace ns_BSFaceGenDB_TRI_DBTraits_Destroy {
extern "C" void BSFaceGenDB_TRI_TriData_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct RefCounted {
    volatile long refCount;
};

extern "C" void BSFaceGenDB_TRI_DBTraits_Destroy(RefCounted** arspTriData)
{
    RefCounted* obj = *arspTriData;
    if (obj == nullptr) {
        return;
    }
    *arspTriData = nullptr;
    if (_InterlockedDecrement(&obj->refCount) != 0) {
        return;
    }
    BSFaceGenDB_TRI_TriData_dtor(obj);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, obj, false);
}
}   // namespace ns_BSFaceGenDB_TRI_DBTraits_Destroy

// @f4 0x14066b6c0  shared/facegen/BSFaceGenDB.cpp:115
bool BSFaceGenDB_TRI_DBTraits_IsReleasable(uint64_t arg1, uint64_t arspTriData)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arspTriData);
    if (!(value1 == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x58);
        if (!(value2 == 0)) {
            const uint32_t value3 = *reinterpret_cast<const uint32_t*>(value2 + 0x8);
            return value3 == 1;
        }
        return static_cast<bool>(1);
    }
    return static_cast<bool>(1);
}

// @f4 0x14066b6f0  shared/facegen/BSFaceGenDB.cpp:122
namespace ns_BSFaceGenDB_TRI_ExistsIn {
struct ModelCache;
extern ModelCache* BSTSingletonSDMBase_pinstanceS_TRI;

struct ModelPathKey
{
    uint64_t directory;
    uint64_t name;
};

struct RelativeModelPath
{
    char buffer[260];
    const char* relativePath;
};

const char* BSResource_PrepareName(char* buffer, size_t capacity, const char* path, const char* prefix);
ModelPathKey* BSResource_ID_ctor_char_BSResourceID(ModelPathKey* key, const char* relativePath);
bool BSResource_IEntryDB_ExistsIn(ModelCache* cache, const ModelPathKey* key);

bool BSFaceGenDB_TRI_ExistsIn(const char* apNameText)
{
    RelativeModelPath ctx;
    ctx.relativePath = BSResource_PrepareName(ctx.buffer, sizeof(ctx.buffer), apNameText, "meshes\\");
    ModelCache* cache = BSTSingletonSDMBase_pinstanceS_TRI;
    ModelPathKey key;
    return BSResource_IEntryDB_ExistsIn(cache, BSResource_ID_ctor_char_BSResourceID(&key, ctx.relativePath));
}
}   // namespace ns_BSFaceGenDB_TRI_ExistsIn

// @f4 0x14066b750  shared/facegen/BSFaceGenDB.cpp:137
namespace ns_BSFaceGenDB_TRI_Request {
struct Entry;
struct RHandle { Entry* pEntry; };

struct ArgsType;
struct EntryDB;

const char* BSResource_PrepareName(char* buffer, unsigned int size, const char* name, const char* prefix);
int BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits_Request(EntryDB* db, const char* name, RHandle& result, bool a, unsigned int priority, const ArgsType& args);
RHandle& BSResource_RHandleType_operator_assign_BSFaceGenDB(RHandle& handle, Entry* entry);

extern EntryDB* BSTSingletonSDMBase_pinstanceS_TRI;

// src: PC_PDB_2019 0x14066b750
int BSFaceGenDB_TRI_Request(const char* apNameText, RHandle& arResult, const ArgsType& arArgs, unsigned int auiPriority)
{
    if (!apNameText || !*apNameText)
        return BSResource::EC_NOT_EXIST;
    struct { char buffer[0x104]; const char* name; } ctx;
    ctx.name = BSResource_PrepareName(ctx.buffer, 0x104, apNameText, "meshes\\");
    int result = BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits_Request(BSTSingletonSDMBase_pinstanceS_TRI, ctx.name, arResult, true, auiPriority, arArgs);
    if (result != 0 && result != 6)
    {
        BSResource_RHandleType_operator_assign_BSFaceGenDB(arResult, 0);
        return result;
    }
    return result;
}
}   // namespace ns_BSFaceGenDB_TRI_Request

// @f4 0x14066b7f0  shared/facegen/BSFaceGenDB.cpp:165
namespace ns_BSFaceGenDB_TRI_Demand_BSResource {
struct Handle { void* unk00; };

struct IdLocal { unsigned char data[0x10]; };
struct ResultVal { unsigned int value; };
struct PtrPair { void* first; void* second; };

struct CallLocals
{
    char buffer[0x104];
    uint32_t unk104;
    char const* prepared;
};

struct EntryDBGlobal
{
    char pad000[0x100];
    uint64_t unk100[0x10];
    uint64_t unk180[0x20];
};

extern "C" unsigned char BSTSingletonSDMBase_pinstanceS_BSTreeManager[0x40];
extern "C" unsigned char BSResource_REntryCache_NoOpFunctor_CoordData[0x40];

void BSResource_RHandleType_operator_assign_BSFaceGenDB(void* handle, uint32_t flag);
char const* BSResource_PrepareName(char* buffer, uint32_t size, char const* name, char const* suffix);
bool BSResource_IEntryDB_QCanRequestWait();
uint32_t BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits_Request(EntryDBGlobal* db, char const* name, void* handle, uint8_t flag, uint32_t count, void* context);
uint32_t BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits_WaitFor(EntryDBGlobal* db, void* handle, uint32_t arg2, uint32_t arg3);
void* BSResource_ID_ctor_char_BSResourceID(void* id, char const* name);
void* BSResource_REntryCache_Acquire_TRI_TriData(void* cache, void* id, void* callback);
uint32_t BSResource_EntryDBBase_DemandEntry_TRI(void* base, char const* name, void* entry, void* handle, void* context, uint8_t flag);

int BSFaceGenDB_TRI_Demand(char const* apNameText, Handle* arResult, void* arArgs)
{
    ResultVal result = { 1 };
    BSResource_RHandleType_operator_assign_BSFaceGenDB(arResult, 0);

    if (apNameText == 0 || *apNameText == 0)
        return (int)result.value;

    IdLocal idStorage;
    CallLocals ctx;
    ctx.prepared = BSResource_PrepareName(ctx.buffer, 0x104, apNameText, "meshes\\");

    PtrPair scratch = { 0, 0 };

    if (BSResource_IEntryDB_QCanRequestWait())
    {
        uint32_t status = BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits_Request((*(EntryDBGlobal**)(BSTSingletonSDMBase_pinstanceS_BSTreeManager + 0x10)), ctx.prepared, arResult, (uint8_t)result.value, result.value, arArgs);
        if (status != 6)
            return (int)status;
        return (int)BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits_WaitFor((*(EntryDBGlobal**)(BSTSingletonSDMBase_pinstanceS_BSTreeManager + 0x10)), arResult, 0, result.value + 6);
    }

    char const* idName = ctx.prepared;
    scratch.first = (*(void**)(BSTSingletonSDMBase_pinstanceS_BSTreeManager + 0x10));
    void* id = BSResource_ID_ctor_char_BSResourceID(&idStorage, idName);
    EntryDBGlobal* db = (*(EntryDBGlobal**)(BSTSingletonSDMBase_pinstanceS_BSTreeManager + 0x10));
    void* entry = BSResource_REntryCache_Acquire_TRI_TriData(&((EntryDBGlobal*)scratch.first)->unk180, id, (void*)(BSResource_REntryCache_NoOpFunctor_CoordData + 0x10));
    scratch.second = (void*)idName;
    if (entry != 0)
    {
        if (arResult->unk00 == entry)
            BSResource_RHandleType_operator_assign_BSFaceGenDB(arResult, 0);
        result.value = BSResource_EntryDBBase_DemandEntry_TRI(&((EntryDBGlobal*)scratch.first)->unk100, (char const*)scratch.second, entry, arResult, arArgs, (uint8_t)result.value);
    }
    return (int)result.value;
}
}   // namespace ns_BSFaceGenDB_TRI_Demand_BSResource

// @f4 0x14066b940  shared/facegen/BSFaceGenDB.cpp:201
namespace ns_BSFaceGenDB_TRI_Demand {
struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    const BSTSmartPointer& operator=(const BSTSmartPointer& arRhs);

    void Reset()
    {
        T* pOld = pPtr;
        if (pOld)
        {
            pPtr = 0;
            if (_InterlockedDecrement(&pOld->uiRefCount) == 0)
            {
                pOld->~T();
                MemoryManager::Instance().Deallocate(pOld, false);
            }
        }
    }

    T* pPtr;
};

namespace BSFaceGenDB
{
    namespace TRI
    {
        class TriData
        {
        public:
            ~TriData();

            volatile long uiRefCount;
        };

        struct DBTraits
        {
            struct ArgsType
            {
                BSFixedString WrinkleMapPath;
                unsigned int uiBaseVertexCount;
                bool bHair;
                bool bOverrideBaseVertexCount;
                bool bHasWrinkleData;
            };
        };
    }
}

namespace BSResource
{
    enum ErrorCode
    {
        EC_NONE = 0
    };

    struct EntryBase
    {
        unsigned long long unk00;
        unsigned long long unk08;
        unsigned long long unk10;
        unsigned long long unk18;
    };

    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class D>
    class EntryDB;

    template <class D, class DB>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    template <class T, class A>
    class Entry : public EntryBase
    {
    public:
        T Result;
    };

    template <class T, class DB>
    class RHandleType
    {
    public:
        T* pEntry;
    };

    template <class T>
    class EntryQueue
    {
    public:
        void* pHead;
        void* pTail;
        unsigned int uiCount;
        unsigned int uiPad;

        void Push(T* apEntry);
    };
}

typedef BSTSmartPointer<BSFaceGenDB::TRI::TriData, BSTSmartPointerIntrusiveRefCount> TriDataPtr;
typedef BSResource::Entry<
    TriDataPtr,
    BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits, BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits> >::CArgs
> TriEntry;
typedef BSResource::RHandleType<TriEntry, BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits> > TriHandle;

namespace BSResource
{
    template <>
    class EntryDB<BSFaceGenDB::TRI::DBTraits>
    {
    public:
        struct Pad64 { unsigned long long q0, q1, q2, q3, q4, q5, q6, q7; };
        struct Pad512 { Pad64 b0, b1, b2, b3, b4, b5, b6, b7; };
        struct Pad4K { Pad512 b0, b1, b2, b3, b4, b5, b6, b7; };
        struct Pad32K { Pad4K b0, b1, b2, b3, b4, b5, b6, b7; };

        Pad32K p00000;
        Pad32K p08000;
        Pad4K p10000;
        Pad512 p11000;
        Pad512 p11200;
        Pad512 p11400;
        Pad64 p11600;
        Pad64 p11640;
        Pad64 p11680;
        Pad64 p116c0;
        struct QueueRing
        {
            EntryQueue<TriEntry> aQueues[32];
            unsigned int uiQueueIndex;
            void PushPrev(TriEntry* apEntry)
            {
                const unsigned long long& uiPrev = uiQueueIndex + 31;  // Q14: preserves add ecx, 0x1f instead of dec eax
                aQueues[uiPrev & 31].Push(apEntry);
            }
        } ring;

        void QueueRelease(TriEntry* apEntry)
        {
            ring.PushPrev(apEntry);
        }
    };
}

extern BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>* BSTSingletonSDMBase_pinstanceS_TRI;

namespace BSFaceGenDB
{
    namespace TRI
    {
        BSResource::ErrorCode Demand(const char* apNameText, TriHandle& arHandle, const DBTraits::ArgsType& arArgs);

        // src: PC_PDB_2019 0x14066b940
        BSResource::ErrorCode Demand(const char* apNameText, TriDataPtr& arResult, const DBTraits::ArgsType& arArgs)
        {
            TriHandle handle;
            handle.pEntry = 0;
            BSResource::ErrorCode eResult = Demand(apNameText, handle, arArgs);
            TriEntry* pEntry;
            if (eResult == BSResource::EC_NONE)
            {
                pEntry = handle.pEntry;
                arResult = pEntry->Result;
            }
            else
            {
                arResult.Reset();
                pEntry = handle.pEntry;
            }
            if (pEntry)
            {
                BSResource::EntryDB<DBTraits>* pDB = BSTSingletonSDMBase_pinstanceS_TRI;
                if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(pEntry))
                {
                    pDB->QueueRelease(handle.pEntry);
                }
            }
            return eResult;
        }
    }
}
}   // namespace ns_BSFaceGenDB_TRI_Demand

// @f4 0x14066ba30  shared/facegen/BSFaceGenDB.cpp:220
namespace ns_BSFaceGenDB_TRI_TriData_ctor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence) throw();

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*) throw();
extern void BSTArrayBase_ctor(BSTArrayBase*) throw();

class BSFixedString {
public:
    BSFixedString(const char* apString) throw();
    const char* QString() const throw();
    void* pData;
};

struct BSTArrayAllocation : BSTArrayHeapAllocator {
    BSTArrayAllocation() throw() { BSTArrayHeapAllocator_ctor(this); }
};
struct BSTArrayCount : BSTArrayBase {
    BSTArrayCount() throw() { BSTArrayBase_ctor(this); }
};
template<class T> class BSTArray : public BSTArrayAllocation, public BSTArrayCount {
};

struct FffTriFileDataS {
    BSTArray<NiPoint3> Verts;
    BSTArray<unsigned int> Tris;
    BSTArray<NiPoint3> Morphs;
};


template<class T> class NiPointer {
public:
    T* m_pObject;
    NiPointer() throw() : m_pObject(0) {}
    NiPointer& operator=(T* pObject) throw() {
        T* pOld = m_pObject;
        if (pOld != pObject) {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const throw() { return m_pObject; }
};

class BSFaceGenMorphData : public NiRefObject {
public:
    static void* operator new(size_t aSize) throw() {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(aSize, 0, false);
    }
    static void operator delete(void*) throw();
};
class BSFaceGenMorphDataHead : public BSFaceGenMorphData {
public:
    BSFaceGenMorphDataHead(const FffTriFileDataS& arData) throw();
    void LoadMorphWrinkleData(const char* apPath, const char* apWrinkleMapPath) throw();
    char headData[0x98];
};
class BSFaceGenMorphDataHair : public BSFaceGenMorphData {
public:
    BSFaceGenMorphDataHair(const FffTriFileDataS& arData) throw();
    char hairData[0x10];
};

class FutBinaryFileC {
public:
    virtual ~FutBinaryFileC();
    std::string m_name;
};
bool fffReadTriFile(FutBinaryFileC& file, FffTriFileDataS& triData, unsigned int auiBaseVerts) throw();

class BSResourceFaceGenBinaryFile : public FutBinaryFileC {};

namespace BSFaceGenDB {
    struct BaseData {
        unsigned int uiRefCount;
        BSFixedString Name;
        BaseData(const std::string& arName) throw() : uiRefCount(0), Name(arName.c_str()) {}
    };
    namespace TRI {
        struct DBTraits {
            struct ArgsType {
                BSFixedString WrinkleMapPath;
                unsigned int uiBaseVerts;
                bool bHair;
                bool bNoBaseVerts;
                bool bLoadWrinkleData;
            };
        };
        class TriData : public BaseData {
        public:
            TriData(BSResourceFaceGenBinaryFile& arFile, const char* apNameText, const DBTraits::ArgsType& arArgs);
            FffTriFileDataS Data;
            NiPointer<BSFaceGenMorphData> spMorphData;
        };
    }
}

// src: PC_PDB_2019 0x14066ba30
BSFaceGenDB::TRI::TriData::TriData(BSResourceFaceGenBinaryFile& arFile, const char* apNameText, const DBTraits::ArgsType& arArgs)
    : BaseData(arFile.m_name)
{
    fffReadTriFile(arFile, Data, arArgs.bNoBaseVerts ? 0 : arArgs.uiBaseVerts);
    if (arArgs.bHair) {
        spMorphData = new BSFaceGenMorphDataHair(Data);
    } else {
        spMorphData = new BSFaceGenMorphDataHead(Data);
        if (arArgs.bLoadWrinkleData)
            static_cast<BSFaceGenMorphDataHead*>(static_cast<BSFaceGenMorphData*>(spMorphData))->LoadMorphWrinkleData(apNameText, arArgs.WrinkleMapPath.QString());
    }
}
}   // namespace ns_BSFaceGenDB_TRI_TriData_ctor

// @f4 0x14066bc00  shared/facegen/BSFaceGenDB.cpp:280
namespace ns_BSFaceGenDB_TRI_TriData_dtor {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}

// Stand-ins for destructors that have no shared declaration yet.
class BSTArrayHeapAllocator_dtor_ : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_dtor_() throw();
};

struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};

template <class T>
class LocalBSTArray : public BSTArrayHeapAllocator_dtor_, public BSTArrayBase_dtor_
{
public:
    ~LocalBSTArray() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class Table_BSTArray_FffTriDiffMorphS_BSTArrayHeapAllocator_dtor
{
public:
    ~Table_BSTArray_FffTriDiffMorphS_BSTArrayHeapAllocator_dtor() throw();

    void* storage[3];
};

class Table_BSTArray_FffTriStatMorphS_BSTArrayHeapAllocator_dtor
{
public:
    ~Table_BSTArray_FffTriStatMorphS_BSTArrayHeapAllocator_dtor() throw();

    void* storage[3];
};

// Intrusively reference-counted object (count at +8, DeleteThis in slot 1).
class NiRefObject
{
public:
    virtual void Unk00();
    virtual void DeleteThis();          // 0x08

    void DecRef()
    {
        if (AtomicDecrement((long*)&m_uiRefCount) == 0)
            DeleteThis();
    }

    uint32_t m_uiRefCount;                  // 0x08
};

template <class T>
class SmartPointer
{
public:
    ~SmartPointer() throw()
    {
        if (pointer)
            pointer->DecRef();
    }

    void reset()
    {
        T* old = pointer;
        if (old)
        {
            pointer = 0;
            old->DecRef();
        }
    }

    T* pointer;
};

// The tables and item array; clearing it on destruction is FffTriFileDataS_clearAll.
class Contents
{
public:
    ~Contents() throw() { FffTriFileDataS_clearAll(); }
    void FffTriFileDataS_clearAll() throw();       // clear

    Table_BSTArray_FffTriDiffMorphS_BSTArrayHeapAllocator_dtor first;                          // 0x00
    Table_BSTArray_FffTriStatMorphS_BSTArrayHeapAllocator_dtor second;                         // 0x18
    LocalBSTArray<void*> items;                    // 0x30
};

class Owner_BSFaceGenDB_TRI_TriData_dtor
{
public:
    ~Owner_BSFaceGenDB_TRI_TriData_dtor() throw();

    void* unknown00;                                    // 0x00
    BSFixedString_dtor_ name;                   // 0x08
    Contents contents;                        // 0x10
    SmartPointer<NiRefObject> object;    // 0x58
};

Owner_BSFaceGenDB_TRI_TriData_dtor::~Owner_BSFaceGenDB_TRI_TriData_dtor() throw()
{
    object.reset();
}
}   // namespace ns_BSFaceGenDB_TRI_TriData_dtor

// @f4 0x14066bcb0  shared/facegen/BSFaceGenDB.cpp:287
namespace ns_BSFaceGenDB_TRI_QueuedHandles_AddRequest {
namespace BSResource {
enum ErrorCode { Success, NotFound, Busy = 6 };
struct ID {
  unsigned file, extension, directory;
  ID(const char *name) throw();
};
struct EntryBase;
} // namespace BSResource
using namespace BSResource;
extern BSFixedString *BSFixedString_ctor_char(BSFixedString *, const char *) throw();
extern BSFixedString *BSFixedString_ctor_3(BSFixedString *, BSFixedString &&) throw();
extern void BSFixedString_dtor(BSFixedString *) throw();
class InternedName : public BSFixedString {
public:
  InternedName(BSFixedString &&rhs) throw() {
    BSFixedString_ctor_3(this, static_cast<BSFixedString &&>(rhs));
  }
  ~InternedName() throw() { BSFixedString_dtor(this); }
};
struct EntryQueue {
  unsigned long long lock;
  EntryBase *head;
  EntryBase **tail;
};
extern void BSResource_EntryQueue_Push_TRI(EntryQueue *, EntryBase *) throw();

struct Cache {
  char table[24];
};
struct EntryDBBase {
  char entryDB[0x80];
  Cache cache;
};
struct EntryDB {
  char database[0x100];
  EntryDBBase base;
  char cacheStorage[0x11700 - 0x180 - sizeof(Cache)];
  struct {
    EntryQueue queues[32];
    volatile unsigned step;
    void Push(EntryBase *e, unsigned delay) {
      delay += step;
      delay &= 31;
      BSResource_EntryQueue_Push_TRI(&queues[delay], e);
    }
  } releaseQueue;
};
extern EntryDB *BSTSingletonSDMBase_pinstanceS_TRI;
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryBase *) throw();
struct Handle {
  EntryBase *entry;
  Handle() : entry(0) {}
  Handle(Handle &&other) throw() : entry(other.entry) { other.entry = 0; }
  static void Release(EntryBase *entry) {
    if (entry) {
      EntryDB *db = BSTSingletonSDMBase_pinstanceS_TRI;
      if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry))
        db->releaseQueue.Push(entry, 31);
    }
  }
  ~Handle() throw() { Release(entry); }
  void reset(EntryBase *value) {
    if (value != entry) {
      EntryBase *old = entry;
      entry = value;
      Release(old);
    }
  }
};
struct HandleEntry {
  Handle handle;
  InternedName name;
  unsigned nextBusy;
  HandleEntry(Handle &&h, BSFixedString &&n) throw()
      : handle(static_cast<Handle &&>(h)),
        name(static_cast<BSFixedString &&>(n)), nextBusy(~0u) {}
};

struct HandleArray {
  unsigned capacity;
  union {
    char local[48];
    HandleEntry *heap;
  } storage;
  BSTArrayBase count;
  HandleEntry *data() {
    return capacity & 0x80000000
               ? reinterpret_cast<HandleEntry *>(storage.local)
               : storage.heap;
  }
};

namespace BSFaceGenDB {
namespace TRI {
struct DBTraits {
  struct ArgsType;
};
extern EntryBase *BSResource_REntryCache_Acquire_TRI_TriData(Cache *, const ID &,
                                void (*)(const EntryBase &)) throw();
extern void BSResource_REntryCache_NoOpFunctor_TRI(const EntryBase &);
extern ErrorCode BSResource_EntryDBBaseUtil_RequestEntryAction(EntryDBBase *, EntryBase *, int &,
                               unsigned) throw();
extern ErrorCode BSResource_EntryDBBase_QueueToStreamer_TRI(EntryDBBase *, const char *, EntryBase *,
                               unsigned, const DBTraits::ArgsType &) throw();
extern unsigned BSTArray_Add_BSFaceGenDB(HandleArray *, HandleEntry &&) throw();
extern void (*BSResource_IEntryDB_QRequestQueuedCB_instance)();
extern const char *BSResource_PrepareName(char *, unsigned, const char *,
                                 const char *) throw();
extern const char str_meshes[]; // Mesh resource path prefix.
struct NameContext {
  char cBuff[260];
  const char *pName;
  explicit NameContext(const char *model)
      : pName(BSResource_PrepareName(cBuff, sizeof(cBuff), model, str_meshes)) {}
};
class QueuedHandles {
  char taskHeader[15];
  unsigned char priority;
  char collection[0x78 - 16];
  unsigned uiBusyCount;
  int ePreviousPriority;
  bool bWarnOnError;
  HandleArray HandlesA;
  unsigned BusyList;
  static __forceinline ErrorCode Request(const ID &id, const char *requestName,
                                         EntryDB *db, Handle &h,
                                         unsigned requestPriority,
                                         const DBTraits::ArgsType &arArgs) {
    EntryBase *entry = BSResource_REntryCache_Acquire_TRI_TriData(&db->base.cache, id, BSResource_REntryCache_NoOpFunctor_TRI);
    if (!entry)
      return NotFound;
    h.reset(entry);
    int action = 0;
    ErrorCode result = BSResource_EntryDBBaseUtil_RequestEntryAction(&db->base, entry, action, requestPriority);
    if (action == 1)
      result =
          BSResource_EntryDBBase_QueueToStreamer_TRI(&db->base, requestName, entry, requestPriority, arArgs);
    if (result == Busy)
      BSResource_IEntryDB_QRequestQueuedCB_instance();
    return result;
  }
  __forceinline unsigned AddHandle(Handle &&h, BSFixedString &&name) {
    return BSTArray_Add_BSFaceGenDB(&HandlesA,
                         HandleEntry(static_cast<Handle &&>(h),
                                     static_cast<BSFixedString &&>(name)));
  }

public:
  void AddRequest(TESModelTri *apTESModelTri,
                  const DBTraits::ArgsType &arArgs) throw();
};
// src: PC_PDB_2019 0x14066bcb0
void QueuedHandles::AddRequest(TESModelTri *apTESModelTri,
                               const DBTraits::ArgsType &arArgs) throw() {
  const char *model = apTESModelTri->GetModel();
  if (!model || !*model)
    return;
  NameContext ctx(model);
  Handle h;
  ErrorCode result =
      Request(ID(ctx.pName), ctx.pName, BSTSingletonSDMBase_pinstanceS_TRI, h, priority, arArgs);
  if (result == Success || result == Busy) {
    if (result == Success) {
      BSFixedString storage;
      BSFixedString &name = *BSFixedString_ctor_char(&storage, ctx.pName);
      AddHandle(static_cast<Handle &&>(h), static_cast<BSFixedString &&>(name));
      BSFixedString_dtor(&storage);
    } else {
      BSFixedString storage;
      BSFixedString &name = *BSFixedString_ctor_char(&storage, ctx.pName);
      unsigned index = AddHandle(static_cast<Handle &&>(h),
                                 static_cast<BSFixedString &&>(name));
      ++uiBusyCount;
      HandlesA.data()[index].nextBusy = BusyList;
      BusyList = index;
      BSFixedString_dtor(&storage);
    }
  }
}
} // namespace TRI
} // namespace BSFaceGenDB
}   // namespace ns_BSFaceGenDB_TRI_QueuedHandles_AddRequest

// @f4 0x14066bf90  shared/facegen/BSFaceGenDB.cpp:316
// Does nothing (an empty override or callback).
void BSFaceGenDB_TRI_QueuedHandles_OnErrorImpl()
{
}

// @f4 0x14066c090  shared/facegen/BSFaceGenDB.cpp:336
namespace ns_BSFaceGenDB_FG_DBTraits_Destroy {
extern "C" void FanFgFileDataS_dtor(void* self);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    void* ptr;
};


extern "C" void BSFaceGenDB_FG_DBTraits_Destroy(Cls* arspCoordData)
{
    RefObj* obj = static_cast<RefObj*>(arspCoordData->ptr);
    if (obj != nullptr) {
        arspCoordData->ptr = nullptr;
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            FanFgFileDataS_dtor(reinterpret_cast<uint8_t*>(obj) + 0x10);
            BSFixedString_dtor(reinterpret_cast<uint8_t*>(obj) + 8);
            if (MemoryManager_Instance_uiinitFence != 2U) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, obj, false);
        }
    }
}
}   // namespace ns_BSFaceGenDB_FG_DBTraits_Destroy

// @f4 0x14066c100  shared/facegen/BSFaceGenDB.cpp:341
// Always true (a trivial override).
bool BSFaceGenDB_FG_DBTraits_IsReleasable()
{
    return true;
}

// @f4 0x14066c110  shared/facegen/BSFaceGenDB.cpp:381
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
namespace ns_BSFaceGenDB_FG_Demand {
// src: PC_PDB_2019 0x14066c110
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS

namespace BSFaceGenDB
{
namespace FG
{
struct DBTraits;
class CoordData;
}
}

template <class T0, template <class> class T1> class BSTSmartPointer;
template <class T0> struct BSTSmartPointerIntrusiveRefCount;

template <> class BSTSmartPointer<BSFaceGenDB::FG::CoordData, BSTSmartPointerIntrusiveRefCount>
{
public:
    BSFaceGenDB::FG::CoordData* pPtr;
};

namespace BSResource
{
enum ErrorCode
{
    EC_NONE = 0,
    EC_NOT_FOUND = 1,
    EC_BUSY = 6
};

struct ID
{
    unsigned int uiFile;
    unsigned int uiExt;
    unsigned int uiDir;
};

template <class T_DBTraits>
class EntryDB;

template <class T_DBTraits, class T_DB>
struct EntryDBTraits
{
    struct CArgs {};
};

template <class T_Data, class T_CArgs>
class Entry
{
public:
    ID NameID;
    volatile unsigned int uiCtrl;   // Q14: volatile, the control word is changed with interlocked operations on other threads; the wait path reloads the handle after reading it
    void* pStream;
    Entry* pNext;
    T_Data Data;
};

template <class T_Entry, class T_DB>
class RHandleType
{
public:
    RHandleType& operator=(T_Entry* apEntry);
    T_Entry* pEntry;
};

typedef EntryDB<BSFaceGenDB::FG::DBTraits> FGEntryDB;
typedef EntryDBTraits<BSFaceGenDB::FG::DBTraits, FGEntryDB> FGEntryDBTraits;
typedef Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData, BSTSmartPointerIntrusiveRefCount>, FGEntryDBTraits::CArgs> FGEntry;
typedef RHandleType<FGEntry, FGEntryDB> FGHandle;
}

extern "C" const char str_meshes[];
extern "C" unsigned __int64 BSTSingletonSDMBase_pinstanceS_BSFaceGenDB_FG;
extern "C" void (*BSResource_IEntryDB_QRequestQueuedCB_instance)();

extern "C" const char* BSResource_PrepareName(char* apBuffer, int aBufferSize, const char* apName, const char* apPrefix);
extern "C" BSResource::ID* BSResource_ID_ctor_char_BSResourceID(BSResource::ID* apID, const char* apName);
extern "C" bool BSResource_IEntryDB_QCanRequestWait();
extern "C" void BSResource_REntryCache_NoOpFunctor_CoordData(void* apEntry);
extern "C" void* BSResource_REntryCache_Acquire_FG_CoordData(void* apCache, BSResource::ID* apID, void (*apFunctor)(void*));
extern "C" int BSResource_EntryDBBaseUtil_RequestEntryAction(void* apBase, void* apEntry, int* apAction, int aFlag);
extern "C" int BSResource_EntryDBBase_QueueToStreamer_CoordData(void* apBase, const char* apName, void* apEntry, int aFlag, bool* apUserArgs);
extern "C" bool BSResource_EntryDBBaseUtil_WaitForEntry(void* apEntry, bool aWait, unsigned int aMode, void* apIEntryDB);
extern "C" void BSResource_EntryDBBase_ForceLoadEntry_CoordData(void* apBase, void* apEntry, void* apIEntryDB);
extern "C" void* BSTSmartPointer_operator_assign_BSFaceGenDB_FG_CoordData_BSFaceGenDB(void* apResult, void* apRhs);
extern "C" void FanFgFileDataS_dtor(void* apData);
extern "C" void BSFixedString_dtor(void* apString);
extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void* apEntry);

struct FaceGenReleaseBucket
{
    void* slots[3];
};

extern "C" void BSResource_EntryQueue_Push_CoordData(FaceGenReleaseBucket* apBucket, void* apEntry);

class FaceGenStream;

namespace BSResource
{
struct EntryBase;
class Stream;

class EntryDBBaseUtil
{
public:
    enum RequestAction
    {
        RA_NONE = 0,
        RA_LOAD = 1
    };
    ErrorCode DemandEntryAction(const char* apName, EntryBase* apEntry,
        BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>& arStream, RequestAction& arAction, bool abWait) const;
    static void PostDemandEntryAction(EntryBase* apEntry);
};

template <class T_Traits>
class EntryDBBase : public EntryDBBaseUtil
{
public:
    char basePad[0x80];
    char Cache[0x10580];

    ErrorCode AcquireNow(const char* pName, ID& id, FGHandle& handle)
    {
        bool bUserArgs = false;
        ID* pID = BSResource_ID_ctor_char_BSResourceID(&id, pName);
        ErrorCode err = EC_NOT_FOUND;
        FGEntry* pAcquired = reinterpret_cast<FGEntry*>(BSResource_REntryCache_Acquire_FG_CoordData(&Cache, pID, BSResource_REntryCache_NoOpFunctor_CoordData));
        if (pAcquired != NULL)
            err = DemandEntry(pName, pAcquired, handle, bUserArgs, true);
        return err;
    }

protected:
    ErrorCode DemandEntry(const char* apName, FGEntry* apEntry, FGHandle& arHandle, const bool& arUserArgs, bool abWait);
};
}

namespace BSFaceGenDB
{
namespace TRI
{
class TriData
{
public:
    ~TriData();
};
}
}

class FaceGenStream
{
public:
    virtual void Destroy(bool abFree);
    virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4(); virtual void V5(); virtual void V6();
    virtual void V7(); virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11(); virtual void V12();
    virtual void V13(); virtual void V14();
    virtual bool GetName(void* apName);
    char pad8[4];
    volatile long iRefCount;
};

template <> class BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>
{
public:
    FaceGenStream* pPtr;
};

namespace BSFaceGenDB
{
namespace FG
{
struct DBTraits
{
    static void Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arStream, const char* apName,
        bool abUserArgs, BSTSmartPointer<CoordData, BSTSmartPointerIntrusiveRefCount>& arData);
};
}
}

extern "C" void BSFixedString_ctor(BSFixedString* apString);

// @f4-second-body 0x140670d90
template <class T_Entry, class T_DB>
BSResource::RHandleType<T_Entry, T_DB>& BSResource::RHandleType<T_Entry, T_DB>::operator=(T_Entry* apEntry)
{
    // Same code as the intrusive smart pointer assignment: the count sits at offset 0 of the object.
    T_Entry* pOld = pEntry;
    if (apEntry != pOld)
    {
        if (apEntry != NULL)
            _InterlockedIncrement(reinterpret_cast<long*>(&reinterpret_cast<BSIntrusiveRefCounted*>(apEntry)->uiRefCount));
        pEntry = apEntry;
        if (pOld != NULL && reinterpret_cast<BSIntrusiveRefCounted*>(pOld)->DecRef() == 0)
        {
            reinterpret_cast<BSFaceGenDB::TRI::TriData*>(pOld)->~TriData();
            MemoryManager::Instance().Deallocate(pOld, false);
        }
    }
    return *this;
}

// @f4-second-body 0x140673460
template <class T_Traits>
BSResource::ErrorCode BSResource::EntryDBBase<T_Traits>::DemandEntry(const char* apName, FGEntry* apEntry,
    FGHandle& arHandle, const bool& arUserArgs, bool abWait)
{
    BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> spStream;
    spStream.pPtr = NULL;
    RequestAction eAction = RA_NONE;
    ErrorCode err = DemandEntryAction(apName, reinterpret_cast<EntryBase*>(apEntry), spStream, eAction, abWait);
    FaceGenStream*& pStream = spStream.pPtr;
    arHandle = apEntry;
    if (eAction == RA_LOAD)
    {
        BSFixedString pNameString;
        BSFixedString_ctor(&pNameString);
        if ((apName == NULL || *apName == 0) && pStream->GetName(&pNameString))
            apName = pNameString.QString();
        BSFaceGenDB::FG::DBTraits::Create(spStream, apName, arUserArgs, apEntry->Data);
        PostDemandEntryAction(reinterpret_cast<EntryBase*>(apEntry));
        BSFixedString_dtor(&pNameString);
    }
    if (pStream != NULL)
    {
        long iOld;
        long iNew;
        do
        {
            iOld = pStream->iRefCount;
            iNew = iOld - 0x1000;
        } while (_InterlockedCompareExchange(&pStream->iRefCount, iNew, iOld) != iOld);
        if ((iNew & 0xfffff000) == 0)
            pStream->Destroy(true);
    }
    return err;
}

namespace BSFaceGenDB
{
namespace FG
{

struct FanFgFileDataS
{
    char cData[0x30];
};

class CoordData : public BSIntrusiveRefCounted
{
public:
    ~CoordData();
    static void operator delete(void* ptr)
    {
        MemoryManager::Instance().Deallocate(ptr, false);
    }
    BSFixedString Name;
    FanFgFileDataS Data;
};

BSResource::ErrorCode Demand(const char* apNameText,
                             BSTSmartPointer<CoordData, BSTSmartPointerIntrusiveRefCount>& arResult);
}
}

struct FaceGenReleaseQueue
{
    FaceGenReleaseBucket Buckets[32];
    volatile unsigned int uiStep;
};

struct FaceGenEntryDB
{
    char pad0[0x100];
    BSResource::EntryDBBase<BSResource::FGEntryDBTraits> EntryDBBase;
    FaceGenReleaseQueue ReleaseQueue;
};

struct BSResourceNameContext
{
    char cBuff[0x104];
    const char* pName;
};

inline BSFaceGenDB::FG::CoordData::~CoordData()
{
    FanFgFileDataS_dtor(&Data);
    BSFixedString_dtor(&Name);
}

inline FaceGenEntryDB* QInstance()
{
    return reinterpret_cast<FaceGenEntryDB*>(BSTSingletonSDMBase_pinstanceS_BSFaceGenDB_FG);
}

static inline void ReleaseData(BSFaceGenDB::FG::CoordData* data)
{
    data->~CoordData();
    MemoryManager::Instance().Deallocate(data, false);
}

static inline BSResource::ErrorCode WaitLocal(BSResource::FGHandle& handle)
{
    FaceGenEntryDB* pDB = QInstance();
    BSResource::ErrorCode err = BSResource::EC_NOT_FOUND;
    if (handle.pEntry == NULL)
        return BSResource::EC_NOT_FOUND;
    if (!BSResource_EntryDBBaseUtil_WaitForEntry(handle.pEntry, false, 7, pDB))
        BSResource_EntryDBBase_ForceLoadEntry_CoordData(&pDB->EntryDBBase, handle.pEntry, pDB);
    unsigned int state = handle.pEntry->uiCtrl & 0x70000000;
    if (state == 0x30000000 || state == 0x40000000)
        err = BSResource::EC_NONE;
    return err;
}

static inline BSResource::ErrorCode RequestLocal(FaceGenEntryDB* pDB, const char* pName, BSResource::ID& id,
    BSResource::FGHandle& handle)
{
    bool bUserArgs = false;
    BSResource::ID* pID = BSResource_ID_ctor_char_BSResourceID(&id, pName);
    BSResource::ErrorCode err = BSResource::EC_NOT_FOUND;
    BSResource::FGEntry* pAcquired = reinterpret_cast<BSResource::FGEntry*>(BSResource_REntryCache_Acquire_FG_CoordData(&pDB->EntryDBBase.Cache, pID, BSResource_REntryCache_NoOpFunctor_CoordData));
    if (pAcquired != NULL)
    {
        int iAction = 0;
        err = static_cast<BSResource::ErrorCode>(BSResource_EntryDBBaseUtil_RequestEntryAction(&pDB->EntryDBBase, pAcquired, &iAction, 1));
        handle.pEntry = pAcquired;
        if (iAction == 1)
            err = static_cast<BSResource::ErrorCode>(BSResource_EntryDBBase_QueueToStreamer_CoordData(&pDB->EntryDBBase, pName, pAcquired, 1, &bUserArgs));
        if (err != BSResource::EC_BUSY)
            return err;
        BSResource_IEntryDB_QRequestQueuedCB_instance();
    }
    return err;
}

BSResource::ErrorCode BSFaceGenDB::FG::Demand(const char* apNameText,
                                             BSTSmartPointer<BSFaceGenDB::FG::CoordData, BSTSmartPointerIntrusiveRefCount>& arResult)
{
    if (apNameText == NULL || *apNameText == 0)
        return BSResource::EC_NOT_FOUND;

    BSResourceNameContext ctx;
    ctx.pName = BSResource_PrepareName(ctx.cBuff, 260, apNameText, str_meshes);

    BSResource::FGHandle handle;
    handle.pEntry = NULL;
    BSResource::ID ids[2];

    bool bCanWait = BSResource_IEntryDB_QCanRequestWait();
    FaceGenEntryDB* pDB = QInstance();
    unsigned int err;

    if (bCanWait)
    {
        err = RequestLocal(pDB, ctx.pName, ids[0], handle);
        if (err != BSResource::EC_BUSY)
            goto applyResult;

        err = WaitLocal(handle);
    }
    else
    {
        err = pDB->EntryDBBase.AcquireNow(ctx.pName, ids[1], handle);
    }

applyResult:
    if (!err)
    {
        BSTSmartPointer_operator_assign_BSFaceGenDB_FG_CoordData_BSFaceGenDB(&arResult, &handle.pEntry->Data);
        goto release;
    }
    if (arResult.pPtr != NULL)
    {
        BSFaceGenDB::FG::CoordData* pPtr = arResult.pPtr;
        arResult.pPtr = NULL;
        if (pPtr->DecRef() == 0)
            ReleaseData(pPtr);
    }

release:
    if (handle.pEntry != NULL)
    {
        FaceGenEntryDB* pDB2 = QInstance();
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(handle.pEntry))
        {
            unsigned int uiBucket = pDB2->ReleaseQueue.uiStep + 31;
            uiBucket &= 31;
            BSResource_EntryQueue_Push_CoordData(&pDB2->ReleaseQueue.Buckets[uiBucket], handle.pEntry);
        }
    }
    return static_cast<BSResource::ErrorCode>(err);
}
}   // namespace ns_BSFaceGenDB_FG_Demand
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")

// @f4 0x14066c400  shared/facegen/BSFaceGenDB.cpp:419
namespace ns_BSFaceGenDB_FG_ExistsIn {
// BSResource::PrepareName: joins the prefix and the name into the buffer. // src: PDB 1.10.155
extern "C" const char* BSResource_PrepareName(char* apBuffer, int aBufferSize, const char* apName, const char* apPrefix);

// BSResource::ID: file, extension and directory hashes of a path. // src: PDB 1.10.155
struct BSResourceID
{
    unsigned int uiFile;
    unsigned int uiExt;
    unsigned int uiDir;
};

// BSResource::ID::ID(ID* apID, const char* apName): fills the ID, returns `apID`. // src: PDB 1.10.155
extern "C" BSResourceID* BSResource_ID_ctor_char_BSResourceID(BSResourceID* apID, const char* apName);

// BSResource::IEntryDB::ExistsIn // src: PDB 1.10.155
extern "C" bool BSResource_IEntryDB_ExistsIn(unsigned __int64 aEntryDB, const BSResourceID* apID);

extern "C" const char str_meshes[];      // "meshes\\"
extern "C" unsigned __int64 BSTSingletonSDMBase_pinstanceS_BSFaceGenDB_FG;  // the face gen entry database instance

// BSResource::NameContext: a path buffer and the resolved name inside it. // src: PDB 1.10.155
struct BSResourceNameContext
{
    char cBuff[260];
    const char* pName;
};

// BSFaceGenDB::FG::ExistsIn // src: PDB 1.10.155
bool BSFaceGenDB_FG_ExistsIn(const char* apNameText)
{
    BSResourceID id;
    BSResourceNameContext ctx;
    const char* pName = BSResource_PrepareName(ctx.cBuff, 260, apNameText, str_meshes);
    unsigned __int64 database = BSTSingletonSDMBase_pinstanceS_BSFaceGenDB_FG;
    ctx.pName = pName;
    return BSResource_IEntryDB_ExistsIn(database, BSResource_ID_ctor_char_BSResourceID(&id, pName));
}
}   // namespace ns_BSFaceGenDB_FG_ExistsIn

// @f4 0x14066c460  shared/facegen/BSFaceGenDB.cpp:428
namespace ns_BSFaceGenDB_FG_GetCached {
struct Str { const char* p; void* q; };
struct Cache { char pad[0x180]; char sub[1]; };
struct Globals { char pad[0x180]; char sub[8]; };

extern Globals* BSTSingletonSDMBase_pinstanceS_BSFaceGenDB_FG;

const char* BSResource_PrepareName(char* buf, uint64_t size, const char* src, const char* prefix);
Str* BSResource_ID_ctor_char_BSResourceID(Str* out, const char* s);
void* BSResource_REntryCache_AcquireIfAvail_BSTSmartPointer(void* table, Str* key);
void BSResource_RHandleType_operator_assign_CoordData(void** slot, void* value);

bool BSFaceGenDB_FG_GetCached(const char* apNameText, void** arResult)
{
    if (apNameText && *apNameText) {
        struct PB { char buf[0x104]; const char* path; } ctx;
        ctx.path = BSResource_PrepareName(ctx.buf, 0x104, apNameText, "meshes\\");
        Globals* g = BSTSingletonSDMBase_pinstanceS_BSFaceGenDB_FG;
        Str tmp;
        void* found = BSResource_REntryCache_AcquireIfAvail_BSTSmartPointer(&g->sub, BSResource_ID_ctor_char_BSResourceID(&tmp, ctx.path));
        bool ok = found != 0;
        if (*arResult == found)
            BSResource_RHandleType_operator_assign_CoordData(arResult, 0);
        BSResource_RHandleType_operator_assign_CoordData(arResult, found);
        return ok;
    }
    return false;
}
}   // namespace ns_BSFaceGenDB_FG_GetCached

// @f4 0x14066c520  shared/facegen/BSFaceGenDB.cpp:442
namespace ns_BSFaceGenDB_FG_CoordData_ctor {
extern "C" void BSFixedString_ctor_char(void* self, const char* str);
extern "C" void FanFgFileDataS_ctor(void* self);
extern "C" void fanReadFgFile(void* self, void* out);

struct CoordData {
    uint32_t unk00;
    uint32_t unk04;
    uint8_t unk08[8];
    uint8_t unk10[0x10];
};

extern "C" CoordData* BSFaceGenDB_FG_CoordData_ctor(CoordData* self, void* arFile)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(arFile);
    uint8_t* q = p + 8;
    self->unk00 = 0;
    if (*reinterpret_cast<uint64_t*>(q + 0x18) >= 0x10) {
        q = *reinterpret_cast<uint8_t**>(q);
    }
    BSFixedString_ctor_char(reinterpret_cast<uint8_t*>(self) + 8, reinterpret_cast<const char*>(q));
    FanFgFileDataS_ctor(reinterpret_cast<uint8_t*>(self) + 0x10);
    fanReadFgFile(arFile, reinterpret_cast<uint8_t*>(self) + 0x10);
    return self;
}
}   // namespace ns_BSFaceGenDB_FG_CoordData_ctor

// @f4 0x14066c580  shared/facegen/BSFaceGenDB.cpp:447
namespace ns_BSFaceGenDB_FG_CoordData_dtor {
// src: reasoned name
struct First {
    char unknown000[1];
};

struct Second {
    char unknown000[1];
};

// An object with members at +0x8 and +0x10.  src: reasoned name
struct CoordData {
    char unknown000[0x8];
    First first;
    char unknown009[0x7];
    Second second;

    void BSFaceGenDB_FG_CoordData_dtor();
};

void FanFgFileDataS_dtor(Second* second);
void BSFixedString_dtor(First* first);

// Tears the members down, last first.
void CoordData::BSFaceGenDB_FG_CoordData_dtor()
{
    FanFgFileDataS_dtor(&second);
    BSFixedString_dtor(&first);
}
}   // namespace ns_BSFaceGenDB_FG_CoordData_dtor

// @f4 0x14066c5b0  shared/facegen/BSFaceGenDB.cpp:452
namespace ns_BSFaceGenDB_InitSDM {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

namespace BSResource
{
    class Location;
    class IEntryDB
    {
    public:
        virtual void v0();
    };

    void GetLocationRoot(Location*& arpRoot, bool abCreate) throw();
    void RegisterDBForExtension(unsigned int auiExt, IEntryDB* apDB) throw();

    template <class Traits>
    class EntryDB : public IEntryDB
    {
    public:
        EntryDB() throw();
        char pad[0xf8];
        Location* pRoot;            // 0x100
    };
}

namespace BSFaceGenDB
{
    namespace FG  { struct DBTraits; }
    namespace TRI { struct DBTraits; }

    void InitSDM();
}

extern BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>* BSTSingletonSDMBase_pinstanceS_TRI;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_TRI[0x108];
extern unsigned int BSFaceGenDB_TriID_at_4;
extern BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSFaceGenDB_FG;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSFaceGenDB_FG[0x108];
extern unsigned int BSFaceGenDB_FgID_at_4;

// src: PC_PDB_2019 0x14066c5b0
void BSFaceGenDB::InitSDM()
{
    ScopedMemoryContext memoryContext(0x4d);
    BSResource::Location* proot;
    BSResource::GetLocationRoot(proot, false);
    if (!BSTSingletonSDMBase_pinstanceS_TRI)
        BSTSingletonSDMBase_pinstanceS_TRI = new (BSTSingletonSDMOpStaticBuffer_cBuffer_TRI) BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>();
    BSTSingletonSDMBase_pinstanceS_TRI->pRoot = proot;
    BSResource::RegisterDBForExtension(BSFaceGenDB_TriID_at_4, BSTSingletonSDMBase_pinstanceS_TRI);
    if (!BSTSingletonSDMBase_pinstanceS_BSFaceGenDB_FG)
        BSTSingletonSDMBase_pinstanceS_BSFaceGenDB_FG = new (BSTSingletonSDMOpStaticBuffer_cBuffer_BSFaceGenDB_FG) BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>();
    BSTSingletonSDMBase_pinstanceS_BSFaceGenDB_FG->pRoot = proot;
    BSResource::RegisterDBForExtension(BSFaceGenDB_FgID_at_4, BSTSingletonSDMBase_pinstanceS_BSFaceGenDB_FG);
}
}   // namespace ns_BSFaceGenDB_InitSDM

// @f4 0x14066c680  shared/facegen/BSFaceGenDB.cpp:468
namespace ns_BSFaceGenDB_KillSDM {
class Pool {
public:
    virtual void unk00(int mode) = 0;
};

extern "C" uint32_t BSFaceGenDB_TriID_at_4;
extern "C" uint32_t BSFaceGenDB_FgID_at_4;
extern "C" uintptr_t BSTSingletonSDMBase_pinstanceS_TRI;
extern "C" uintptr_t BSTSingletonSDMBase_pinstanceS_BSFaceGenDB_FG;

void BSResource_UnregisterDBExtension(uint32_t id, uint64_t* out);
void BSResource_EntryBucketQueue_Process_lambda_f09b7d07(uint8_t* items, uint8_t** cursor);
void BSResource_EntryBucketQueue_Process_CoordData(uint8_t* items, uint8_t** cursor);

void BSFaceGenDB_KillSDM()
{
    uint64_t pDB;
    BSResource_UnregisterDBExtension(BSFaceGenDB_TriID_at_4, &pDB);

    uint8_t* temp = (uint8_t*)(BSTSingletonSDMBase_pinstanceS_TRI + 0x100);
    uint8_t* items = temp + 0x11600;
    uint8_t* cursor = temp;
    for (uint64_t i = 0x20; i != 0; --i)
        BSResource_EntryBucketQueue_Process_lambda_f09b7d07(items, &cursor);

    Pool* pool = (Pool*)BSTSingletonSDMBase_pinstanceS_TRI;
    if (pool != 0) {
        pool->unk00(0);
        BSTSingletonSDMBase_pinstanceS_TRI = 0;
    }

    BSResource_UnregisterDBExtension(BSFaceGenDB_FgID_at_4, &pDB);

    cursor = (uint8_t*)(BSTSingletonSDMBase_pinstanceS_BSFaceGenDB_FG + 0x100);
    uint8_t* items2 = cursor + 0x10600;
    for (uint64_t i = 0x20; i != 0; --i)
        BSResource_EntryBucketQueue_Process_CoordData(items2, &cursor);

    Pool* pool2 = (Pool*)BSTSingletonSDMBase_pinstanceS_BSFaceGenDB_FG;
    if (pool2 != 0) {
        pool2->unk00(0);
        BSTSingletonSDMBase_pinstanceS_BSFaceGenDB_FG = 0;
    }
}
}   // namespace ns_BSFaceGenDB_KillSDM

// @f4 0x14066c770  shared/facegen/BSFaceGenDB.cpp:481
namespace ns_BSFaceGenDB_FlushReleases {
// The first global sink.  src: reasoned name
extern "C" void* BSTSingletonSDMBase_pinstanceS_TRI;

// The second global sink.  src: reasoned name
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSFaceGenDB_FG;

// Applies the first update.  src: reasoned name
extern "C" void BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits_FlushReleases_bool(void* aSink, unsigned char aFlag);

// Applies the second update.  src: reasoned name
extern "C" void BSResource_EntryDB_BSFaceGenDB_FG_DBTraits_FlushReleases_bool(void* aSink, unsigned char aFlag);

// Applies both updates.
// src: reasoned name
void BSFaceGenDB_FlushReleases(bool abAllBuckets)
{
    BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits_FlushReleases_bool(BSTSingletonSDMBase_pinstanceS_TRI, abAllBuckets);
    BSResource_EntryDB_BSFaceGenDB_FG_DBTraits_FlushReleases_bool(BSTSingletonSDMBase_pinstanceS_BSFaceGenDB_FG, abAllBuckets);
}
}   // namespace ns_BSFaceGenDB_FlushReleases

// @f4 0x14066c7b0  shared/facegen/BSFaceGenDB.cpp:529
namespace ns_BSFaceGenDB_OutputCaches {
class NiBinaryStream;

namespace BSFaceGenDB {
struct ReleaseQueue;
struct TriDatabase;
struct CoordDatabase;
}

extern "C" {
void BSResource_REntryCache_ForEach_TRI(void* aLock, void* aFunctor);
void BSResource_REntryCache_ForEach_CoordData(void* aLock, void* aFunctor);
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void* apEntry);
void BSResource_EntryQueue_Push_TRI(void* apBucket, void* apEntry);
void BSResource_EntryQueue_Push_CoordData(void* apBucket, void* apEntry);
extern BSFaceGenDB::TriDatabase* BSTSingletonSDMBase_pinstanceS_TRI;
extern BSFaceGenDB::CoordDatabase* BSTSingletonSDMBase_pinstanceS_BSFaceGenDB_FG;
}

namespace BSFaceGenDB {

// Output buffer and destination stream used while enumerating cached entries.
struct OutputDataInfoFunctor {
  char cOutputBuffer[520];
  NiBinaryStream* pStream;
};

struct CoordHandle {
  void* pEntry;
};
struct TriHandle {
  void* pEntry;
};

struct CoordFunctor {
  OutputDataInfoFunctor* aFunctor;
  CoordHandle* h;
};
struct TriFunctor {
  OutputDataInfoFunctor* aFunctor;
  TriHandle* h;
};

struct EntryBucket {
  void* pSlots[3];
};

struct ReleaseQueue {
  EntryBucket Buckets[32];
  volatile unsigned int uiStep;
};

// Layout of the two entry databases: the cache and the release queue.
struct TriDatabase {
  char pad0[0x180];
  char ECache[0x11580];
  ReleaseQueue ReleaseQueue;
};
struct CoordDatabase {
  char pad0[0x180];
  char ECache[0x10580];
  ReleaseQueue ReleaseQueue;
};

using ns_BSFaceGenDB_OutputCaches::BSTSingletonSDMBase_pinstanceS_TRI;
using ns_BSFaceGenDB_OutputCaches::BSTSingletonSDMBase_pinstanceS_BSFaceGenDB_FG;

// src: PC_PDB_2019 0x14066c7b0
void OutputCaches(NiBinaryStream* apStream)
{
  CoordFunctor coordFunctor;
  TriFunctor triFunctor;
  OutputDataInfoFunctor functor;
  TriHandle triEntry;
  CoordHandle coordEntry;

  functor.pStream = apStream;
  triFunctor.aFunctor = &functor;
  triEntry.pEntry = nullptr;
  triFunctor.h = &triEntry;
  BSResource_REntryCache_ForEach_TRI(&BSTSingletonSDMBase_pinstanceS_TRI->ECache, &triFunctor);

  void* pTriEntry = triEntry.pEntry;
  if (pTriEntry != nullptr)
  {
    TriDatabase* triDb = BSTSingletonSDMBase_pinstanceS_TRI;
    if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pTriEntry))
    {
      unsigned int bucketIndex = triDb->ReleaseQueue.uiStep + 31;
      bucketIndex &= 0x1F;
      unsigned __int64 n = (unsigned __int64)bucketIndex * 3;
      unsigned __int64* pq = &n;
      BSResource_EntryQueue_Push_TRI(&((void**)triDb)[*pq + 0x22e0], pTriEntry);
    }
  }

  coordFunctor.aFunctor = &functor;
  coordFunctor.h = &coordEntry;
  coordEntry.pEntry = nullptr;
  BSResource_REntryCache_ForEach_CoordData(&BSTSingletonSDMBase_pinstanceS_BSFaceGenDB_FG->ECache, &coordFunctor);

  void* pCoordEntry = coordEntry.pEntry;
  if (pCoordEntry != nullptr)
  {
    CoordDatabase* coordDb = BSTSingletonSDMBase_pinstanceS_BSFaceGenDB_FG;
    if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pCoordEntry))
    {
      unsigned int bucketIndex = coordDb->ReleaseQueue.uiStep + 31;
      bucketIndex &= 0x1F;
      BSResource_EntryQueue_Push_CoordData(&coordDb->ReleaseQueue.Buckets[bucketIndex], pCoordEntry);
    }
  }
}

}  // namespace BSFaceGenDB
}   // namespace ns_BSFaceGenDB_OutputCaches

// @f4 0x14066c8d0  shared/facegen/BSFaceGenDB.cpp:354
namespace ns_BSFaceGenDB_FG_Request {
namespace BSResource {
enum ErrorCode {};
struct FileID {
  unsigned uiFile, uiExt;
};
struct ID : FileID {
  unsigned uiDir;
  ID(const char *apName);
};
struct EntryBase {
  ID NameID;
};
template <class Storage, class Args> class Entry : public EntryBase {};
template <class T> class EntryDB;
template <class D, class T> struct EntryDBTraits {
  struct CArgs;
};
class EntryDBBaseUtil {
public:
  enum RequestAction {};
  ErrorCode RequestEntryAction(EntryBase *apEntry, RequestAction &arResult, unsigned int aPriority) const;
};
template <class Entry, class DB> class RHandleType {
public:
  Entry *pEntry;
  RHandleType &operator=(Entry *apRhs);
};
const char *PrepareName(char *apBuffer, unsigned int auiBufferSize, const char *apName, const char *apPrefix);
} // namespace BSResource

template <class T, class Policy> class BSTSmartPointer;
struct BSTSmartPointerIntrusiveRefCount;

namespace BSFaceGenDB {
namespace FG {
class CoordData;
struct DBTraits {};
} // namespace FG
} // namespace BSFaceGenDB

namespace BSResource {
typedef EntryDB<BSFaceGenDB::FG::DBTraits> FGDB;
typedef EntryDBTraits<BSFaceGenDB::FG::DBTraits, FGDB> FGDBTraits;
typedef Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData, BSTSmartPointerIntrusiveRefCount>, FGDBTraits::CArgs>
    FGEntry;
template <class T> class EntryDBBase : public EntryDBBaseUtil {
public:
  ErrorCode QueueToStreamer(const char *apNameText, FGEntry *apEntry, unsigned int aPriority,
                            const bool &arUserArgs);
};
} // namespace BSResource

struct FGCache {
  char cacheData[0x20];
};
template <> class BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> {
public:
  char databaseState[0x100];
  BSResource::EntryDBBase<BSResource::FGDBTraits> kBase;
  char entryState[0x7f];
  FGCache kCache;
};
extern BSResource::FGDB *BSTSingletonSDMBase_pinstanceS_BSFaceGenDB_FG;
extern void (*BSResource_IEntryDB_QRequestQueuedCB_instance)();
// The cache passes this folded no-op callback an FG entry.
extern void BSResource_REntryCache_NoOpFunctor_CoordData(const BSResource::FGEntry &arEntry);
extern BSResource::FGEntry *BSResource_REntryCache_Acquire_FG_CoordData(FGCache *self, const BSResource::ID &arID,
                                          void (&arFunctor)(const BSResource::FGEntry &));

namespace BSFaceGenDB {
namespace FG {
// src: PC_PDB_2019 0x14066c8d0
BSResource::ErrorCode Request(const char *apNameText,
                              BSResource::RHandleType<BSResource::FGEntry, BSResource::FGDB> &arResult,
                              bool abStreamable, unsigned int auiPriority) {
  BSResource::ErrorCode result = static_cast<BSResource::ErrorCode>(1);
  if (apNameText && *apNameText) {
    struct NameContext {
      char name[260];
      const char *preparedName;
    } ctx;
    const char *pName = ctx.preparedName =
        BSResource::PrepareName(ctx.name, sizeof(ctx.name), apNameText, "meshes\\");
    BSResource::FGDB *pdb = BSTSingletonSDMBase_pinstanceS_BSFaceGenDB_FG;
    BSResource::ErrorCode requestResult = static_cast<BSResource::ErrorCode>(1);
    BSResource::FGEntry *pentry = BSResource_REntryCache_Acquire_FG_CoordData(&pdb->kCache, BSResource::ID(pName), BSResource_REntryCache_NoOpFunctor_CoordData);
    if (pentry) {
      if (arResult.pEntry == pentry)
        arResult = 0;
      BSResource::EntryDBBaseUtil::RequestAction action =
          static_cast<BSResource::EntryDBBaseUtil::RequestAction>(0);
      requestResult = pdb->kBase.RequestEntryAction(pentry, action, auiPriority);
      arResult = pentry;
      if (action == 1)
        requestResult = pdb->kBase.QueueToStreamer(pName, pentry, auiPriority, abStreamable);
    }
    if (requestResult == 6)
      BSResource_IEntryDB_QRequestQueuedCB_instance();

    result = requestResult;
    if (result != 0 && result != 6)
      arResult = 0;
  }
  return result;
}
} // namespace FG
} // namespace BSFaceGenDB
}   // namespace ns_BSFaceGenDB_FG_Request

// @f4 0x14066ca30  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSFaceGenDB_lambda_d885973e_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_TRI;
void BSResource_Streamer_RescheduleEntry_BSTSmartPointer(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BSFaceGenDB_lambda_d885973e_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSTSmartPointer(&BSTSingletonSDMBase_pinstanceS_TRI->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BSFaceGenDB_lambda_d885973e_operator_call

// @f4 0x14066cac0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSFaceGenDB_lambda_587e5655_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_TRI;

void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(DispatchSink* sink, Record* record);

bool BSFaceGenDB_lambda_587e5655_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_TRI;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BSFaceGenDB_lambda_587e5655_operator_call

// @f4 0x14066cb10  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_TRI;

void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSFaceGenDB_lambda_587e5655_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_TRI);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x14066cc10  bsresource/BSResourceEntryDB.h:1160
namespace ns_BSFaceGenDB_lambda_15d0be18_operator_call {
struct Object
{
    void* unknown000;
    void* unknown008;
};

void BSResource_RHandleType_operator_assign_BSFaceGenDB(void* object, void* value);
void BSFaceGenDB_OutputDataInfoFunctor_operator_call_TRI(void* object, void* source, void* target);

void BSFaceGenDB_lambda_15d0be18_operator_call(Object* object, void* aKey, void* apEntry)
{
    BSResource_RHandleType_operator_assign_BSFaceGenDB(object->unknown008, apEntry);
    BSFaceGenDB_OutputDataInfoFunctor_operator_call_TRI(object->unknown000, aKey, object->unknown008);
}
}   // namespace ns_BSFaceGenDB_lambda_15d0be18_operator_call

// @f4 0x14066cc70  bsresource/BSResourceEntryDB.h:1160
namespace ns_BSFaceGenDB_lambda_ce704fb6_operator_call {
void BSResource_RHandleType_operator_assign_CoordData(void* apA, void* apB);
void BSFaceGenDB_OutputDataInfoFunctor_operator_call_CoordData(void* apA, void* apB, void* apC);

void BSFaceGenDB_lambda_ce704fb6_operator_call(void** apThis, void* aKey, void* apEntry)
{
	BSResource_RHandleType_operator_assign_CoordData(apThis[1], apEntry);
	BSFaceGenDB_OutputDataInfoFunctor_operator_call_CoordData(apThis[0], aKey, apThis[1]);
}
}   // namespace ns_BSFaceGenDB_lambda_ce704fb6_operator_call

// @f4 0x14066ccf0  bsresource/bsresourceentrycache.h:415
namespace ns_BSResource_REntryCache_Acquire_FG_CoordData {
namespace BSResource {

struct FileID {
    uint32_t uiFile;
    uint32_t uiExt;
};

struct LocalID : public FileID {
    uint32_t uiDir;
};

struct Entry {
    LocalID id;
    volatile long refCount;
    uint64_t pad10;
    void* pData18;
    void* pData20;
    uint32_t uiFlags28;
    uint32_t pad2c;
};

struct VolInt {
    volatile long v;
    explicit VolInt(long x) : v(x) {}
};

} // namespace BSResource

extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

extern uint32_t BSResource_REntryCache_deadbeef_CoordData;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

extern BSResource::Entry* BSResource_REntryCache_Create_CoordData(void* self, const BSResource::LocalID& arID);
extern void BSResource_REntryCache_RemoveTombstones_CoordData(void* self);
extern BSResource::Entry** BSResource_REntryCache_Search_CoordData(void* self, const BSResource::LocalID& arID, void* sentinel);
extern void* MemoryManager_Allocate(void* memMgr, uint64_t size, uint32_t align, bool aligned);
extern void MemoryManager_UpdateInitState(void* memMgr, uint32_t* fence);
extern void BSResource_EntryBase_ctor_BSResourceEntryDB(void* entry, const BSResource::LocalID& arID);
extern void* BSResource_DAP_Allocate(uint32_t size);
extern void BSResource_DAP_Deallocate(void* ptr);

namespace BSResource {

struct REntryCache {
    volatile long lock;
    uint32_t pad04;
    Entry** pTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint32_t uiGrowThreshold;
    uint32_t uiTotalAllocated;

    void LockRead(uint32_t& spins) {
        int32_t cur = lock & 0x7FFFFFFF;
        VolInt expected(cur);
        VolInt desired(cur + 1);
        long prev = _InterlockedCompareExchange(&lock, desired.v, expected.v);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            VolInt exp2(cur);
            VolInt des2(cur + 1);
            prev = _InterlockedCompareExchange(&lock, des2.v, exp2.v);
        }
    }

    bool UpgradeToWrite(uint32_t& spins) {
        VolInt desired((long)0x80000000);
        VolInt expected(1);
        bool ok = (_InterlockedCompareExchange(&lock, desired.v, expected.v) == 1);
        if (!ok) {
            _InterlockedDecrement(&lock);
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        } else {
            _mm_mfence();
        }
        return ok;
    }

    void UnlockWrite() {
        VolInt zero(0);
        _mm_mfence();
        _InterlockedExchange(&lock, zero.v);
    }

    static void InsertIntoTable(Entry** table, uint32_t cap, Entry* entry) {
        uint32_t mask = cap - 1;
        uint32_t idx = entry->id.uiFile & mask;
        uint32_t probes = mask;
        do {
            if (!table[idx]) {
                table[idx] = entry;
                probes = 1;
            } else {
                idx = (idx * 5 + 1) & mask;
            }
        } while (--probes != 0);
    }

    Entry* Acquire(const LocalID& arID, void (&arFunctor)(const Entry&));
};

// Acquires or creates a cached resource entry by ID, growing or purging tombstones as needed.
// src: PC_PDB_2019 0x14066ccf0
Entry* REntryCache::Acquire(const LocalID& arID, void (&arFunctor)(const Entry&)) {
    Entry* pEntry = 0;
    struct { uint32_t n; } uiSpins = { 0 };

    do {
        LockRead(uiSpins.n);
        Entry** ppSlot = BSResource_REntryCache_Search_CoordData(this, arID, &BSResource_REntryCache_deadbeef_CoordData);
        if (ppSlot) {
            Entry* pFound = *ppSlot;
            uint32_t bTombstone = (pFound == (Entry*)&BSResource_REntryCache_deadbeef_CoordData);
            if (!bTombstone && pFound) {
                _InterlockedIncrement(&pFound->refCount);
                pEntry = pFound;
                _mm_mfence();
                _InterlockedDecrement(&lock);
                continue;
            }
            if (uiCount + 1 < uiGrowThreshold) {
                if (UpgradeToWrite(uiSpins.n)) {
                    pEntry = BSResource_REntryCache_Create_CoordData(this, arID);
                    arFunctor(*pEntry);
                    if (uiCapacity > 0x20 && uiTombstones > (uiCapacity >> 1)) {
                        BSResource_REntryCache_RemoveTombstones_CoordData(this);
                        InsertIntoTable(pTable, uiCapacity, pEntry);
                        ++uiCount;
                        ++uiTotalAllocated;
                    } else {
                        *ppSlot = pEntry;
                        uiTombstones -= bTombstone;
                        ++uiCount;
                        ++uiTotalAllocated;
                    }
                    UnlockWrite();
                }
                continue;
            }
        }

        if (UpgradeToWrite(uiSpins.n)) {
            uint32_t oldCap = uiCapacity;
            uint32_t newCap = oldCap + oldCap;
            Entry** newTable = (Entry**)BSResource_DAP_Allocate(newCap * 8);
            memset(newTable, 0, (size_t)newCap * 8);
            for (uint32_t i = 0; i < uiCapacity; ++i) {
                Entry* e = pTable[i];
                if (e && e != (Entry*)&BSResource_REntryCache_deadbeef_CoordData) {
                    InsertIntoTable(newTable, newCap, e);
                }
            }
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            Entry* e = (Entry*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Entry), 0, false);
            if (e) {
                BSResource_EntryBase_ctor_BSResourceEntryDB(e, arID);
                e->pData18 = 0;
                e->pData20 = 0;
                e->uiFlags28 = 0;
                pEntry = e;
            } else {
                pEntry = 0;
            }
            arFunctor(*pEntry);
            InsertIntoTable(newTable, newCap, pEntry);
            BSResource_DAP_Deallocate(pTable);
            uiCapacity = newCap;
            pTable = newTable;
            uiTombstones = 0;
            uint32_t newThresh = (newCap * 2) / 3;
            if (newThresh < 16) {
                newThresh = 16;
            }
            ++uiCount;
            ++uiTotalAllocated;
            uiGrowThreshold = newThresh;
            UnlockWrite();
        }
    } while (!pEntry);

    return pEntry;
}

} // namespace BSResource
}   // namespace ns_BSResource_REntryCache_Acquire_FG_CoordData

// @f4 0x14066d080  bsresource/bsresourceentrycache.h:415
namespace ns_BSResource_REntryCache_Acquire_TRI_TriData {
namespace BSResource {

struct FileID {
    uint32_t uiFile;
    uint32_t uiExt;
};

struct LocalID : public FileID {
    uint32_t uiDir;
};

struct Entry {
    LocalID id;
    volatile long refCount;
    uint64_t pad10;
    void* pData18;
    void* pData20;
    uint32_t uiFlags28;
    uint32_t pad2c;
};

struct VolInt {
    volatile long v;
    explicit VolInt(long x) : v(x) {}
};

} // namespace BSResource

extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

extern uint32_t BSResource_REntryCache_deadbeef_TRI;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

extern BSResource::Entry* BSResource_REntryCache_Create_TRI(void* self, const BSResource::LocalID& arID);
extern void BSResource_REntryCache_RemoveTombstones_TRI(void* self);
extern BSResource::Entry** BSResource_REntryCache_Search_TRI(void* self, const BSResource::LocalID& arID, void* sentinel);
extern void* MemoryManager_Allocate(void* memMgr, uint64_t size, uint32_t align, bool aligned);
extern void MemoryManager_UpdateInitState(void* memMgr, uint32_t* fence);
extern void BSResource_EntryBase_ctor_BSResourceEntryDB(void* entry, const BSResource::LocalID& arID);
extern void* BSResource_DAP_Allocate(uint32_t size);
extern void BSResource_DAP_Deallocate(void* ptr);

namespace BSResource {

struct REntryCache {
    volatile long lock;
    uint32_t pad04;
    Entry** pTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint32_t uiGrowThreshold;
    uint32_t uiTotalAllocated;

    void LockRead(uint32_t& spins) {
        int32_t cur = lock & 0x7FFFFFFF;
        VolInt expected(cur);
        VolInt desired(cur + 1);
        long prev = _InterlockedCompareExchange(&lock, desired.v, expected.v);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            VolInt exp2(cur);
            VolInt des2(cur + 1);
            prev = _InterlockedCompareExchange(&lock, des2.v, exp2.v);
        }
    }

    bool UpgradeToWrite(uint32_t& spins) {
        VolInt desired((long)0x80000000);
        VolInt expected(1);
        bool ok = (_InterlockedCompareExchange(&lock, desired.v, expected.v) == 1);
        if (!ok) {
            _InterlockedDecrement(&lock);
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        } else {
            _mm_mfence();
        }
        return ok;
    }

    void UnlockWrite() {
        VolInt zero(0);
        _mm_mfence();
        _InterlockedExchange(&lock, zero.v);
    }

    static void InsertIntoTable(Entry** table, uint32_t cap, Entry* entry) {
        uint32_t mask = cap - 1;
        uint32_t idx = entry->id.uiFile & mask;
        uint32_t probes = mask;
        do {
            if (!table[idx]) {
                table[idx] = entry;
                probes = 1;
            } else {
                idx = (idx * 5 + 1) & mask;
            }
        } while (--probes != 0);
    }

    Entry* Acquire(const LocalID& arID, void (&arFunctor)(const Entry&));
};

// Acquires or creates a cached resource entry by ID, growing or purging tombstones as needed.
// src: PC_PDB_2019 0x14066d080
Entry* REntryCache::Acquire(const LocalID& arID, void (&arFunctor)(const Entry&)) {
    Entry* pEntry = 0;
    struct { uint32_t n; } uiSpins = { 0 };

    do {
        LockRead(uiSpins.n);
        Entry** ppSlot = BSResource_REntryCache_Search_TRI(this, arID, &BSResource_REntryCache_deadbeef_TRI);
        if (ppSlot) {
            Entry* pFound = *ppSlot;
            uint32_t bTombstone = (pFound == (Entry*)&BSResource_REntryCache_deadbeef_TRI);
            if (!bTombstone && pFound) {
                _InterlockedIncrement(&pFound->refCount);
                pEntry = pFound;
                _mm_mfence();
                _InterlockedDecrement(&lock);
                continue;
            }
            if (uiCount + 1 < uiGrowThreshold) {
                if (UpgradeToWrite(uiSpins.n)) {
                    pEntry = BSResource_REntryCache_Create_TRI(this, arID);
                    arFunctor(*pEntry);
                    if (uiCapacity > 0x20 && uiTombstones > (uiCapacity >> 1)) {
                        BSResource_REntryCache_RemoveTombstones_TRI(this);
                        InsertIntoTable(pTable, uiCapacity, pEntry);
                        ++uiCount;
                        ++uiTotalAllocated;
                    } else {
                        *ppSlot = pEntry;
                        uiTombstones -= bTombstone;
                        ++uiCount;
                        ++uiTotalAllocated;
                    }
                    UnlockWrite();
                }
                continue;
            }
        }

        if (UpgradeToWrite(uiSpins.n)) {
            uint32_t oldCap = uiCapacity;
            uint32_t newCap = oldCap + oldCap;
            Entry** newTable = (Entry**)BSResource_DAP_Allocate(newCap * 8);
            memset(newTable, 0, (size_t)newCap * 8);
            for (uint32_t i = 0; i < uiCapacity; ++i) {
                Entry* e = pTable[i];
                if (e && e != (Entry*)&BSResource_REntryCache_deadbeef_TRI) {
                    InsertIntoTable(newTable, newCap, e);
                }
            }
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            Entry* e = (Entry*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Entry), 0, false);
            if (e) {
                BSResource_EntryBase_ctor_BSResourceEntryDB(e, arID);
                e->pData18 = 0;
                e->pData20 = 0;
                e->uiFlags28 = 0;
                pEntry = e;
            } else {
                pEntry = 0;
            }
            arFunctor(*pEntry);
            InsertIntoTable(newTable, newCap, pEntry);
            BSResource_DAP_Deallocate(pTable);
            uiCapacity = newCap;
            pTable = newTable;
            uiTombstones = 0;
            uint32_t newThresh = (newCap * 2) / 3;
            if (newThresh < 16) {
                newThresh = 16;
            }
            ++uiCount;
            ++uiTotalAllocated;
            uiGrowThreshold = newThresh;
            UnlockWrite();
        }
    } while (!pEntry);

    return pEntry;
}

} // namespace BSResource
}   // namespace ns_BSResource_REntryCache_Acquire_TRI_TriData

// @f4 0x14066d410  bsresource/bsresourceentrycache.h:415
namespace ns_BSResource_REntryCache_Acquire_lambda_08270107 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager *, int *);
void *BSResource_DAP_Allocate(unsigned);
void BSResource_DAP_Deallocate(void *);

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> struct BSTSmartPointer {
  T *pPtr;
  BSTSmartPointer() : pPtr(0) {}
};
struct BSSafeSleep {
  unsigned attempts;
  BSSafeSleep() : attempts(0) {}
  void wait() {
    if (attempts < 10000) {
      ++attempts;
      Sleep(0);
    } else
      Sleep(1);
  }
};

namespace BSResource {
struct FileID {
  unsigned uiFile, uiExt;
};
struct ID : FileID {
  unsigned uiDir;
};
class Stream;
struct StreamPtr {
  Stream *pPtr;
};
namespace SDirectory2 {
class Cursor;
bool Retrieve(Cursor &, StreamPtr &);
} // namespace SDirectory2
struct EntryBase;
void BSResource_EntryBase_ctor_BSResourceEntryDB(EntryBase *, const ID &);
struct EntryBase {
  explicit EntryBase(const ID &arID) throw() { BSResource_EntryBase_ctor_BSResourceEntryDB(this, arID); }

  ID NameID;
  BSTAtomicValue<volatile unsigned> Ctrl;
  StreamPtr pStream;
};

template <class Storage, class Args> struct Entry : EntryBase {
  Entry *pNext;
  Storage Data;
  unsigned UserFlags;
  Entry(const ID &arID) throw()
      : EntryBase(arID), pNext(0), Data(), UserFlags(0) {}
  static void *operator new(size_t size) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
  }
};
struct DAP {};
template <class S, class A, class Policy, unsigned Count>
struct EntryCacheTraits {
  typedef Entry<S, A> ResourceEntry;
};
template <class T> struct EntryDB;
template <class D, class T> struct EntryDBTraits {
  struct CArgs;
};
template <class Traits> struct REntryCache {
  typedef typename Traits::ResourceEntry ResourceEntry;
  BSTAtomicValue<volatile unsigned> Ctrl;
  ResourceEntry **ppTable;
  unsigned TableSize, TombstoneCount, Active, MaxActive, Misses;
  void AcquireReadCtrl(BSSafeSleep &arSleeper) {
    unsigned prior = Ctrl.value;
    for (;;) {
      prior &= 0x7fffffffu;
      const unsigned expected = prior;
      const unsigned desired = prior + 1;
      const unsigned observed = Ctrl.compareExchange(expected, desired);
      if (observed == expected)
        break;
      if (observed & 0x80000000u) {
        arSleeper.wait();
        prior = Ctrl.value;
        continue;
      }
      prior = observed;
    }
  }
  bool TryAcquireWriteOrResetCtrl(BSSafeSleep &arSleeper) {
    bool acquired = Ctrl.compareExchange(1, 0x80000000u) == 1;
    if (!acquired) {
      Ctrl.decrement();
      arSleeper.wait();
    } else
      _mm_mfence();
    return acquired;
  }
  static void insert(ResourceEntry **slots, unsigned count,
                     ResourceEntry *entry) {
    unsigned mask = count - 1;
    unsigned index = mask & entry->NameID.uiFile;
    unsigned left = mask;
    do {
      if (!slots[index]) {
        slots[index] = entry;
        left = 1;
      } else
        index = (index * 5 + 1) & mask;
    } while (--left);
  }
  template <class F> ResourceEntry *Acquire(const ID &, const F &);
};
} // namespace BSResource
namespace BSFaceGenDB {
namespace TRI {
struct DBTraits;
class TriData;
} // namespace TRI
} // namespace BSFaceGenDB
namespace BSResource {
typedef EntryCacheTraits<
    BSTSmartPointer<BSFaceGenDB::TRI::TriData,
                    BSTSmartPointerIntrusiveRefCount>,
    EntryDBTraits<BSFaceGenDB::TRI::DBTraits,
                  EntryDB<BSFaceGenDB::TRI::DBTraits>>::CArgs,
    DAP, 64>
    Traits;
typedef Traits::ResourceEntry ResourceEntry;
typedef REntryCache<Traits> Cache;
template <class E> struct CursorInitializer {
  SDirectory2::Cursor *&cursor;
  void operator()(E &entry) const {
    SDirectory2::Retrieve(*cursor, entry.pStream);
  }
};
extern ResourceEntry BSResource_REntryCache_deadbeef_TRI;
ResourceEntry **BSResource_REntryCache_Search_TRI(Cache *, const ID &, ResourceEntry *);
ResourceEntry *BSResource_REntryCache_Create_TRI(Cache *, const ID &);
void BSResource_REntryCache_RemoveTombstones_TRI(Cache *);

// src: PC_PDB_2019 0x14066d410
template <>
template <>
ResourceEntry *Cache::Acquire<CursorInitializer<ResourceEntry>>(
    const ID &arID, const CursorInitializer<ResourceEntry> &arFunctor) {
  ResourceEntry *result = 0;
  BSSafeSleep spins;
  do {
    AcquireReadCtrl(spins);
    ResourceEntry **slot = BSResource_REntryCache_Search_TRI(this, arID, &BSResource_REntryCache_deadbeef_TRI);
    ResourceEntry *old = 0;
    unsigned reused = 0;
    if (slot) {
      old = *slot;
      reused = old == &BSResource_REntryCache_deadbeef_TRI;
    }
    if (!reused && old) {
      old->Ctrl.increment();
      result = old;
      _mm_mfence();
      Ctrl.decrement();
    } else if (slot && Active + 1 < MaxActive) {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      result = BSResource_REntryCache_Create_TRI(this, arID);
      arFunctor(*result);
      if (TableSize > 32 && TombstoneCount > TableSize / 2) {
        BSResource_REntryCache_RemoveTombstones_TRI(this);
        insert(ppTable, TableSize, result);
      } else {
        *slot = result;
        TombstoneCount -= reused;
      }
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    } else {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      const unsigned oldSize = TableSize;
      const unsigned count = oldSize << 1;
      ResourceEntry **slots = static_cast<ResourceEntry **>(
          BSResource_DAP_Allocate(count * unsigned(sizeof(ResourceEntry *))));
      memset(slots, 0, size_t(count) * sizeof(*slots));
      for (unsigned i = 0; i < TableSize; ++i) {
        ResourceEntry *const &old = ppTable[i];
        if (old && old != &BSResource_REntryCache_deadbeef_TRI)
          insert(slots, count, old);
      }
      result = new ResourceEntry(arID);
      arFunctor(*result);
      insert(slots, count, result);
      BSResource_DAP_Deallocate(ppTable);
      TableSize = count;
      ppTable = slots;
      TombstoneCount = 0;
      unsigned limit = count * 2 / 3;
      MaxActive = limit < 16 ? 16 : limit;
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    }
  } while (!result);
  return result;
}
} // namespace BSResource
}   // namespace ns_BSResource_REntryCache_Acquire_lambda_08270107

// @f4 0x14066d7c0  bsresource/bsresourceentrycache.h:415
namespace ns_BSResource_REntryCache_Acquire_lambda_e1fd40ef {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager *, int *);
void *BSResource_DAP_Allocate(unsigned);
void BSResource_DAP_Deallocate(void *);

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> struct BSTSmartPointer {
  T *pPtr;
  BSTSmartPointer() : pPtr(0) {}
};
struct BSSafeSleep {
  unsigned attempts;
  BSSafeSleep() : attempts(0) {}
  void wait() {
    if (attempts < 10000) {
      ++attempts;
      Sleep(0);
    } else
      Sleep(1);
  }
};

namespace BSResource {
struct FileID {
  unsigned uiFile, uiExt;
};
struct ID : FileID {
  unsigned uiDir;
};
class Stream;
struct StreamPtr {
  Stream *pPtr;
};
namespace SDirectory2 {
class Cursor;
bool Retrieve(Cursor &, StreamPtr &);
} // namespace SDirectory2
struct EntryBase;
void BSResource_EntryBase_ctor_BSResourceEntryDB(EntryBase *, const ID &);
struct EntryBase {
  explicit EntryBase(const ID &arID) throw() { BSResource_EntryBase_ctor_BSResourceEntryDB(this, arID); }

  ID NameID;
  BSTAtomicValue<volatile unsigned> Ctrl;
  StreamPtr pStream;
};

template <class Storage, class Args> struct Entry : EntryBase {
  Entry *pNext;
  Storage Data;
  unsigned UserFlags;
  Entry(const ID &arID) throw()
      : EntryBase(arID), pNext(0), Data(), UserFlags(0) {}
  static void *operator new(size_t size) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
  }
};
struct DAP {};
template <class S, class A, class Policy, unsigned Count>
struct EntryCacheTraits {
  typedef Entry<S, A> ResourceEntry;
};
template <class T> struct EntryDB;
template <class D, class T> struct EntryDBTraits {
  struct CArgs;
};
template <class Traits> struct REntryCache {
  typedef typename Traits::ResourceEntry ResourceEntry;
  BSTAtomicValue<volatile unsigned> Ctrl;
  ResourceEntry **ppTable;
  unsigned TableSize, TombstoneCount, Active, MaxActive, Misses;
  void AcquireReadCtrl(BSSafeSleep &arSleeper) {
    unsigned prior = Ctrl.value;
    for (;;) {
      prior &= 0x7fffffffu;
      const unsigned expected = prior;
      const unsigned desired = prior + 1;
      const unsigned observed = Ctrl.compareExchange(expected, desired);
      if (observed == expected)
        break;
      if (observed & 0x80000000u) {
        arSleeper.wait();
        prior = Ctrl.value;
        continue;
      }
      prior = observed;
    }
  }
  bool TryAcquireWriteOrResetCtrl(BSSafeSleep &arSleeper) {
    bool acquired = Ctrl.compareExchange(1, 0x80000000u) == 1;
    if (!acquired) {
      Ctrl.decrement();
      arSleeper.wait();
    } else
      _mm_mfence();
    return acquired;
  }
  static void insert(ResourceEntry **slots, unsigned count,
                     ResourceEntry *entry) {
    unsigned mask = count - 1;
    unsigned index = mask & entry->NameID.uiFile;
    unsigned left = mask;
    do {
      if (!slots[index]) {
        slots[index] = entry;
        left = 1;
      } else
        index = (index * 5 + 1) & mask;
    } while (--left);
  }
  template <class F> ResourceEntry *Acquire(const ID &, const F &);
};
} // namespace BSResource
namespace BSFaceGenDB {
namespace FG {
struct DBTraits;
class CoordData;
} // namespace FG
} // namespace BSFaceGenDB
namespace BSResource {
typedef EntryCacheTraits<
    BSTSmartPointer<BSFaceGenDB::FG::CoordData,
                    BSTSmartPointerIntrusiveRefCount>,
    EntryDBTraits<BSFaceGenDB::FG::DBTraits,
                  EntryDB<BSFaceGenDB::FG::DBTraits>>::CArgs,
    DAP, 64>
    Traits;
typedef Traits::ResourceEntry ResourceEntry;
typedef REntryCache<Traits> Cache;
template <class E> struct CursorInitializer {
  SDirectory2::Cursor *&cursor;
  void operator()(E &entry) const {
    SDirectory2::Retrieve(*cursor, entry.pStream);
  }
};
extern ResourceEntry BSResource_REntryCache_deadbeef_CoordData;
ResourceEntry **BSResource_REntryCache_Search_CoordData(Cache *, const ID &, ResourceEntry *);
ResourceEntry *BSResource_REntryCache_Create_CoordData(Cache *, const ID &);
void BSResource_REntryCache_RemoveTombstones_CoordData(Cache *);

// src: PC_PDB_2019 0x14066d7c0
template <>
template <>
ResourceEntry *Cache::Acquire<CursorInitializer<ResourceEntry>>(
    const ID &arID, const CursorInitializer<ResourceEntry> &arFunctor) {
  ResourceEntry *result = 0;
  BSSafeSleep spins;
  do {
    AcquireReadCtrl(spins);
    ResourceEntry **slot = BSResource_REntryCache_Search_CoordData(this, arID, &BSResource_REntryCache_deadbeef_CoordData);
    ResourceEntry *old = 0;
    unsigned reused = 0;
    if (slot) {
      old = *slot;
      reused = old == &BSResource_REntryCache_deadbeef_CoordData;
    }
    if (!reused && old) {
      old->Ctrl.increment();
      result = old;
      _mm_mfence();
      Ctrl.decrement();
    } else if (slot && Active + 1 < MaxActive) {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      result = BSResource_REntryCache_Create_CoordData(this, arID);
      arFunctor(*result);
      if (TableSize > 32 && TombstoneCount > TableSize / 2) {
        BSResource_REntryCache_RemoveTombstones_CoordData(this);
        insert(ppTable, TableSize, result);
      } else {
        *slot = result;
        TombstoneCount -= reused;
      }
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    } else {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      const unsigned oldSize = TableSize;
      const unsigned count = oldSize << 1;
      ResourceEntry **slots = static_cast<ResourceEntry **>(
          BSResource_DAP_Allocate(count * unsigned(sizeof(ResourceEntry *))));
      memset(slots, 0, size_t(count) * sizeof(*slots));
      for (unsigned i = 0; i < TableSize; ++i) {
        ResourceEntry *const &old = ppTable[i];
        if (old && old != &BSResource_REntryCache_deadbeef_CoordData)
          insert(slots, count, old);
      }
      result = new ResourceEntry(arID);
      arFunctor(*result);
      insert(slots, count, result);
      BSResource_DAP_Deallocate(ppTable);
      TableSize = count;
      ppTable = slots;
      TombstoneCount = 0;
      unsigned limit = count * 2 / 3;
      MaxActive = limit < 16 ? 16 : limit;
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    }
  } while (!result);
  return result;
}
} // namespace BSResource
}   // namespace ns_BSResource_REntryCache_Acquire_lambda_e1fd40ef

// @f4 0x14066db80  bsresource/BSResourceEntryDB.h:1156
namespace ns_BSResource_EntryDBBase_CachedForEach_BSFaceGenDB_FG {
extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode* apEntry);
extern "C" void BSResource_EntryQueue_Push_CoordData(void* apQueue, EntryNode* apEntry);

struct QueueSlot {
    EntryNode* pHead;
    EntryNode** ppTail;
    uint64_t uiLock;

    void Push(EntryNode* apEntry) {
        BSResource_EntryQueue_Push_CoordData(this, apEntry);
    }
};

struct BucketQueue {
    QueueSlot Buckets[32];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode* apEntry) {
        uint32_t s = uiStep + (32U - 1U);
        Buckets[s & (32U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr {
    uint64_t aHeader[8416];
    BucketQueue ReleaseQueue;

    void Release(EntryNode* apEntry) {
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry)) {
            ReleaseQueue.Push(apEntry);
        }
    }
};

extern "C" EntryDBMgr* BSTSingletonSDMBase_pinstanceS_BSFaceGenDB_FG;

struct LockCtx {
    void* pArg;
    EntryNode** ppOutEntry;
};

extern "C" void BSResource_REntryCache_ForEach_CoordData(void* apLock, LockCtx* apCtx);

struct CacheOwner {
    uint64_t aState[16];
    uint64_t uiLock;

    void CachedForEach(void* apArg);
};

// src: PC_PDB_2019 0x14066db80
void CacheOwner::CachedForEach(void* aFunctor) {
    EntryNode* h = 0;
    LockCtx ctx;
    ctx.pArg = aFunctor;
    ctx.ppOutEntry = &h;
    BSResource_REntryCache_ForEach_CoordData(&uiLock, &ctx);
    if (h) {
        BSTSingletonSDMBase_pinstanceS_BSFaceGenDB_FG->Release(h);
    }
}
}   // namespace ns_BSResource_EntryDBBase_CachedForEach_BSFaceGenDB_FG

// @f4 0x14066dc00  bsresource/BSResourceEntryDB.h:1156
namespace ns_BSResource_EntryDBBase_CachedForEach_TRI {
extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode* apEntry);
extern "C" void BSResource_EntryQueue_Push_TRI(void* apQueue, EntryNode* apEntry);

struct QueueSlot {
    EntryNode* pHead;
    EntryNode** ppTail;
    uint64_t uiLock;

    void Push(EntryNode* apEntry) {
        BSResource_EntryQueue_Push_TRI(this, apEntry);
    }
};

struct BucketQueue {
    QueueSlot Buckets[32];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode* apEntry) {
        uint32_t s = uiStep + (32U - 1U);
        Buckets[s & (32U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr {
    uint64_t aHeader[8928];
    BucketQueue ReleaseQueue;

    void Release(EntryNode* apEntry) {
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry)) {
            ReleaseQueue.Push(apEntry);
        }
    }
};

extern "C" EntryDBMgr* BSTSingletonSDMBase_pinstanceS_TRI;

struct LockCtx {
    void* pArg;
    EntryNode** ppOutEntry;
};

extern "C" void BSResource_REntryCache_ForEach_TRI(void* apLock, LockCtx* apCtx);

struct CacheOwner {
    uint64_t aState[16];
    uint64_t uiLock;

    void CachedForEach(void* apArg);
};

// src: PC_PDB_2019 0x14066dc00
void CacheOwner::CachedForEach(void* aFunctor) {
    EntryNode* h = 0;
    LockCtx ctx;
    ctx.pArg = aFunctor;
    ctx.ppOutEntry = &h;
    BSResource_REntryCache_ForEach_TRI(&uiLock, &ctx);
    if (h) {
        BSTSingletonSDMBase_pinstanceS_TRI->Release(h);
    }
}
}   // namespace ns_BSResource_EntryDBBase_CachedForEach_TRI

// @f4 0x14066de20  bsresource/bsresourceentrycache.h:388
namespace ns_BSResource_REntryCache_ForEach_CoordData {
static __forceinline long Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}

struct Lock;

extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_ForEachImpl_CoordData(Lock* self, void* arg);
}

struct Lock {
    VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock(void* arg);
};

void Lock::WithReadLock(void* arFunctor) {
    LockRead();
    BSResource_REntryCache_ForEachImpl_CoordData(this, arFunctor);
    _InterlockedDecrement(&lock.v);
}
}   // namespace ns_BSResource_REntryCache_ForEach_CoordData

// @f4 0x14066ded0  bsresource/bsresourceentrycache.h:388
namespace ns_BSResource_REntryCache_ForEach_TRI {
static __forceinline long Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}

struct Lock;

extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_ForEachImpl_TRI(Lock* self, void* arg);
}

struct Lock {
    VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock(void* arg);
};

void Lock::WithReadLock(void* arFunctor) {
    LockRead();
    BSResource_REntryCache_ForEachImpl_TRI(this, arFunctor);
    _InterlockedDecrement(&lock.v);
}
}   // namespace ns_BSResource_REntryCache_ForEach_TRI

// @f4 0x14066df80  bsresource/bsresourceentrycache.h:218
namespace ns_BSResource_REntryCache_ForEachImpl_CoordData {
// An object whose flags word holds a reference count in the low bits and a state in bits 28-30.
struct StatefulObject {
    uint8_t unknown00[0xc];
    volatile long flags;
};

struct StatefulObjectArray {
    uint64_t unknown00;
    StatefulObject** data;
    uint32_t size;
};

struct VisitContext {
    void* target;
    void* extra;
};

inline long AtomicCompareExchange(volatile long* dest, volatile long exchange, volatile long comparand)
{
    return _InterlockedCompareExchange(dest, exchange, comparand);
}

inline StatefulObject* TryAcquire(StatefulObject* object)
{
    uint32_t flags = object->flags;
    StatefulObject* acquired = nullptr;
    uint32_t state = flags & 0x70000000;
    while (state == 0x30000000 || state == 0x40000000) {
        uint32_t previous = (uint32_t)AtomicCompareExchange(&object->flags, flags + 1, flags);
        if (previous == flags)
            acquired = object;
        flags = previous;
        state = previous & 0x70000000;
        if (acquired)
            break;
    }
    return acquired;
}

void BSResource_RHandleType_operator_assign_CoordData(void* extra, StatefulObject* object);
uint32_t BSFaceGenDB_OutputDataInfoFunctor_operator_call_CoordData(void* target, StatefulObject* object, void* extra);
extern StatefulObject BSResource_REntryCache_deadbeef_CoordData;

// src: reasoned name (acquires a reference on each loaded element via its state/refcount word, then hands it to the visitor pair until one returns non-1)
void VisitAcquiredStatefulObjects(StatefulObjectArray* objects, VisitContext* arFunctor)
{
    uint32_t result = 1;
    for (uint32_t i = 0; i < objects->size; ++i) {
        if (result != 1)
            break;
        StatefulObject* object = objects->data[i];
        if (object && object != &BSResource_REntryCache_deadbeef_CoordData && TryAcquire(object)) {
            StatefulObject* current = objects->data[i];
            BSResource_RHandleType_operator_assign_CoordData(arFunctor->extra, current);
            result = BSFaceGenDB_OutputDataInfoFunctor_operator_call_CoordData(arFunctor->target, current, arFunctor->extra);
        }
    }
}
}   // namespace ns_BSResource_REntryCache_ForEachImpl_CoordData

// @f4 0x14066e070  bsresource/bsresourceentrycache.h:218
namespace ns_BSResource_REntryCache_ForEachImpl_TRI {
// An object whose flags word holds a reference count in the low bits and a state in bits 28-30.
struct StatefulObject {
    uint8_t unknown00[0xc];
    volatile long flags;
};

struct StatefulObjectArray {
    uint64_t unknown00;
    StatefulObject** data;
    uint32_t size;
};

struct VisitContext {
    void* target;
    void* extra;
};

inline long AtomicCompareExchange(volatile long* dest, volatile long exchange, volatile long comparand)
{
    return _InterlockedCompareExchange(dest, exchange, comparand);
}

inline StatefulObject* TryAcquire(StatefulObject* object)
{
    uint32_t flags = object->flags;
    StatefulObject* acquired = nullptr;
    uint32_t state = flags & 0x70000000;
    while (state == 0x30000000 || state == 0x40000000) {
        uint32_t previous = (uint32_t)AtomicCompareExchange(&object->flags, flags + 1, flags);
        if (previous == flags)
            acquired = object;
        flags = previous;
        state = previous & 0x70000000;
        if (acquired)
            break;
    }
    return acquired;
}

void BSResource_RHandleType_operator_assign_BSFaceGenDB(void* extra, StatefulObject* object);
uint32_t BSFaceGenDB_OutputDataInfoFunctor_operator_call_TRI(void* target, StatefulObject* object, void* extra);
extern StatefulObject BSResource_REntryCache_deadbeef_TRI;

// src: reasoned name (acquires a reference on each loaded element via its state/refcount word, then hands it to the visitor pair until one returns non-1)
void VisitAcquiredStatefulObjects(StatefulObjectArray* objects, VisitContext* arFunctor)
{
    uint32_t result = 1;
    for (uint32_t i = 0; i < objects->size; ++i) {
        if (result != 1)
            break;
        StatefulObject* object = objects->data[i];
        if (object && object != &BSResource_REntryCache_deadbeef_TRI && TryAcquire(object)) {
            StatefulObject* current = objects->data[i];
            BSResource_RHandleType_operator_assign_BSFaceGenDB(arFunctor->extra, current);
            result = BSFaceGenDB_OutputDataInfoFunctor_operator_call_TRI(arFunctor->target, current, arFunctor->extra);
        }
    }
}
}   // namespace ns_BSResource_REntryCache_ForEachImpl_TRI

// @f4 0x14066e160  bscore/bstintrusiverbtree.h:45
// src: REASONED finds the neighboring node in tree order, ignoring the tagged parent color.
const uintptr_t* FindNextTreeNodeWithParentTagAt28(const uintptr_t* node) {
    const uintptr_t* result = nullptr;
    if (node) {
        const uintptr_t* branch = reinterpret_cast<const uintptr_t*>(node[3]);
        if (branch) {
            const uintptr_t* child = reinterpret_cast<const uintptr_t*>(branch[2]);
            if (child) {
                do {
                    node = child;
                    child = reinterpret_cast<const uintptr_t*>(child[2]);
                } while (child);
                return node;
            }
            return branch;
        }
        const uintptr_t* parent = reinterpret_cast<const uintptr_t*>(node[5] & ~uintptr_t(1));
        while (parent && !result) {
            if (parent[2] == reinterpret_cast<uintptr_t>(node)) {
                result = parent;
            } else {
                node = parent;
                parent = reinterpret_cast<const uintptr_t*>(parent[5] & ~uintptr_t(1));
            }
        }
    }
    return result;
}

// @f4 0x14066e1d0  bsresource/bsresourceentryqueue.h:275
namespace ns_BSResource_EntryBucketQueue_Process_CoordData {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t field_00[0x18];
    QueueNode* next;
};

struct QueueSlot {
    long lock;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[32];
    long cursor;
};

struct NodeSink {
    void* target;
};

void BSResource_EntryDBBase_ReleaseEntry_CoordData(void* target, QueueNode* node, uint32_t index);

// Takes the next slot of a ring, pops one node under that slot's lock and hands it on; repeats while nodes remain.
void BSResource_EntryBucketQueue_Process_CoordData(SlotRing* ring, NodeSink* aFunctor)
{
    long oldValue;
    do {
        oldValue = ring->cursor;
    } while (_InterlockedCompareExchange(&ring->cursor, (oldValue + 1) & 0x1f, oldValue) != oldValue);

    uint32_t index = oldValue;
    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        unsigned int spins = 0;
        while (_InterlockedCompareExchange(&slot->lock, 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        QueueNode* first = slot->head;
        bool found;
        if (first) {
            node = first;
            slot->head = first->next;
            first->next = 0;
            found = true;
            if (!slot->head)
                slot->tail = &slot->head;
        } else {
            found = false;
        }
        _mm_mfence();
        _InterlockedExchange(&slot->lock, 0);
        if (!found)
            break;
        BSResource_EntryDBBase_ReleaseEntry_CoordData(aFunctor->target, node, index);
    }
}
}   // namespace ns_BSResource_EntryBucketQueue_Process_CoordData

// @f4 0x14066e2c0  bsresource/bsresourceentryqueue.h:275
namespace ns_BSResource_EntryBucketQueue_Process_lambda_f09b7d07 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t field_00[0x18];
    QueueNode* next;
};

struct QueueSlot {
    long lock;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[32];
    long cursor;
};

struct NodeSink {
    void* target;
};

void BSResource_EntryDBBase_ReleaseEntry_TRI(void* target, QueueNode* node, uint32_t index);

// Takes the next slot of a ring, pops one node under that slot's lock and hands it on; repeats while nodes remain.
void BSResource_EntryBucketQueue_Process_lambda_f09b7d07(SlotRing* ring, NodeSink* aFunctor)
{
    long oldValue;
    do {
        oldValue = ring->cursor;
    } while (_InterlockedCompareExchange(&ring->cursor, (oldValue + 1) & 0x1f, oldValue) != oldValue);

    uint32_t index = oldValue;
    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        unsigned int spins = 0;
        while (_InterlockedCompareExchange(&slot->lock, 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        QueueNode* first = slot->head;
        bool found;
        if (first) {
            node = first;
            slot->head = first->next;
            first->next = 0;
            found = true;
            if (!slot->head)
                slot->tail = &slot->head;
        } else {
            found = false;
        }
        _mm_mfence();
        _InterlockedExchange(&slot->lock, 0);
        if (!found)
            break;
        BSResource_EntryDBBase_ReleaseEntry_TRI(aFunctor->target, node, index);
    }
}
}   // namespace ns_BSResource_EntryBucketQueue_Process_lambda_f09b7d07

// @f4 0x14066e3b0  bscore/bstintrusiverbtree.h:547
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_BSFaceGenDB {

struct RBTree {
    TreeNode* root;

    void RotateLeft(TreeNode* node)
    {
        TreeNode* pivot = node->right;
        TreeNode* parent = node->GetParent();
        TreeNode* inner = pivot->left;
        pivot->left = node;
        node->SetParent(pivot);
        node->right = inner;
        if (inner)
            inner->SetParent(node);
        if (!parent)
            root = pivot;
        else if (parent->left == node)
            parent->left = pivot;
        else
            parent->right = pivot;
        pivot->SetParent(parent);
    }

    void BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_BSFaceGenDB(TreeNode* node);  // rotate left
    void BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_BSFaceGenDB_2(TreeNode* node);  // rotate right
    bool BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_BSFaceGenDB(TreeNode** node, TreeNode** parent);
};

// One step of the delete fixup when the node is its parent's left child; returns true once balanced.
bool RBTree::BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_BSFaceGenDB(TreeNode** arpChild, TreeNode** arpParent)
{
    TreeNode* sibling = (*arpParent)->right;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*arpParent)->SetRed();
        RotateLeft(*arpParent);
        sibling = (*arpParent)->right;
    }
    TreeNode* nearChild = sibling->left;
    TreeNode* farChild = sibling->right;
    bool done = false;
    if ((!nearChild || nearChild->IsBlack()) && (!farChild || farChild->IsBlack())) {
        sibling->SetRed();
        *arpChild = *arpParent;
        *arpParent = (*arpParent)->GetParent();
    } else {
        if (!farChild || farChild->IsBlack()) {
            nearChild->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_BSFaceGenDB_2(sibling);
            sibling = (*arpParent)->right;
        }
        sibling->SetColor((*arpParent)->IsBlack());
        (*arpParent)->SetBlack();
        if (sibling->right)
            sibling->right->SetBlack();
        BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_BSFaceGenDB(*arpParent);
        done = true;
    }
    return done;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_BSFaceGenDB

// @f4 0x14066e4f0  bscore/bstintrusiverbtree.h:547
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_BSFaceGenDB_2 {
extern void BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_BSFaceGenDB(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_BSFaceGenDB_2(TreeNode** root, TreeNode* node);

inline void RotateRight(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->left;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->right;
    pivot->right = node;
    node->SetParent(pivot);
    node->left = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->right == node)
        above->right = pivot;
    else
        above->left = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a right child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_BSFaceGenDB_2(TreeNode** arpTreeRoot, TreeNode** arpChild, TreeNode** arpParent)
{
    bool done = false;
    TreeNode* sibling = (*arpParent)->left;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*arpParent)->SetRed();
        RotateRight(arpTreeRoot, *arpParent);
        sibling = (*arpParent)->left;
    }
    TreeNode* outer = sibling->left;
    TreeNode* inner = sibling->right;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *arpChild = *arpParent;
        *arpParent = (*arpParent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_BSFaceGenDB(arpTreeRoot, sibling);
            sibling = (*arpParent)->left;
        }
        sibling->SetColor((*arpParent)->IsBlack());
        (*arpParent)->SetBlack();
        if (sibling->left)
            sibling->left->SetBlack();
        BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_BSFaceGenDB_2(arpTreeRoot, *arpParent);
        done = true;
    }
    return done;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_BSFaceGenDB_2

// @f4 0x14066e630  bscore/bstintrusiverbtree.h:491
bool BSTIntrusiveRBTree_ResolveInsertUpwards_BSResource_StreamerTraits_RHandleType_BSFaceGenDB(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_right;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_right) {
        RbNode* y = n->m_right;
        RbNode* middle = y->m_left;
        unsigned __int64 parent = n->m_parentColor;
        y->m_left = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_right = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_left == n)
            ((RbNode*)parent)->m_left = y;
        else
            ((RbNode*)parent)->m_right = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_left;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_right;
    l->m_right = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_left = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_right == node)
        ((RbNode*)parent2)->m_right = l;
    else
        ((RbNode*)parent2)->m_left = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}

// @f4 0x14066e780  bscore/bstintrusiverbtree.h:491
bool BSTIntrusiveRBTree_ResolveInsertUpwards_BSResource_StreamerTraits_RHandleType_BSFaceGenDB_2(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_left;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_left) {
        RbNode* y = n->m_left;
        RbNode* middle = y->m_right;
        unsigned __int64 parent = n->m_parentColor;
        y->m_right = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_left = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_right == n)
            ((RbNode*)parent)->m_right = y;
        else
            ((RbNode*)parent)->m_left = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_right;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_left;
    l->m_left = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_right = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_left == node)
        ((RbNode*)parent2)->m_left = l;
    else
        ((RbNode*)parent2)->m_right = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}

// @f4 0x14066e8d0  bscore/bstintrusiverbtree.h:436
struct TaggedTreeNode {
    uintptr_t unknown00;
    uintptr_t unknown08;
    TaggedTreeNode* left;
    TaggedTreeNode* right;
    uintptr_t unknown20;
    uintptr_t parentAndColor;
};

// src: reasoned name from rotating the right child up while preserving the parent color bit.
void RotateTaggedTreeLeft(TaggedTreeNode*& root, TaggedTreeNode* node)
{
    const uintptr_t colorMask = 1;
    TaggedTreeNode* pivot = node->right;
    TaggedTreeNode* parent = reinterpret_cast<TaggedTreeNode*>(node->parentAndColor & ~colorMask);
    TaggedTreeNode* middle = pivot->left;

    pivot->left = node;
    node->parentAndColor &= colorMask;
    node->parentAndColor |= reinterpret_cast<uintptr_t>(pivot);
    node->right = middle;
    if (middle) {
        middle->parentAndColor &= colorMask;
        middle->parentAndColor |= reinterpret_cast<uintptr_t>(node);
    }

    if (!parent) {
        root = pivot;
    } else if (parent->left == node) {
        parent->left = pivot;
    } else {
        parent->right = pivot;
    }

    pivot->parentAndColor &= colorMask;
    pivot->parentAndColor |= reinterpret_cast<uintptr_t>(parent);
}

// @f4 0x14066e940  bscore/bstintrusiverbtree.h:436
// src: REASONED rotates the selected node and preserves the color bit in every parent link.
void RotateTreeRightWithParentTagAt28(uintptr_t* root, uintptr_t* node) {
    uintptr_t* pivot = reinterpret_cast<uintptr_t*>(node[2]);
    const uintptr_t oldParentAndColor = node[5];
    const uintptr_t moved = pivot[3];
    pivot[3] = reinterpret_cast<uintptr_t>(node);
    node[5] = (node[5] & 1) | reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t oldParent = oldParentAndColor & ~uintptr_t(1);
    node[2] = moved;
    if (moved) {
        uintptr_t* child = reinterpret_cast<uintptr_t*>(moved);
        child[5] = (child[5] & 1) | reinterpret_cast<uintptr_t>(node);
    }
    uintptr_t* parent = reinterpret_cast<uintptr_t*>(oldParent);
    const uintptr_t replacement = reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t original = reinterpret_cast<uintptr_t>(node);
    if (!parent) {
        *root = replacement;
    } else if (parent[3] == original) {
        parent[3] = replacement;
    } else {
        parent[2] = replacement;
    }
    pivot[5] = (pivot[5] & 1) | oldParent;
}

// @f4 0x14066e9b0  bsresource/bsresourcestreamer.h:24
namespace ns_BSResource_StreamRequestGetStreamKey_CoordData {
struct Stream;
struct ResourceData;

struct ResourceDispatch
{
    std::aligned_storage<0x18, 8>::type resourceMethods;
    ResourceData* (*getData)(Stream* resource);
};

struct Stream
{
    const ResourceDispatch* dispatch;
};

struct ResourceView
{
    const void* dispatch;
    void* context;
    Stream* resource;
};

ResourceData* BSResource_StreamRequestGetStreamKey_CoordData(const ResourceView* aEntry)
{
    Stream* resource = aEntry->resource;
    if (resource)
        return resource->dispatch->getData(resource);
    return 0;
}
}   // namespace ns_BSResource_StreamRequestGetStreamKey_CoordData

// @f4 0x14066e9d0  bsresource/bsresourcestreamer.h:24
namespace ns_BSResource_StreamRequestGetStreamKey_TRI {
// Hands out a value.  src: reasoned name
struct StreamBase {
    virtual void Unknown00();
    virtual void DoOpen();
    virtual void DoClose();
    virtual void* Get() = 0;  // vtable +0x18
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    StreamBase* part;

    void* BSResource_StreamRequestGetStreamKey_TRI();
};

// The part's value, or null when there is no part.
void* Owner::BSResource_StreamRequestGetStreamKey_TRI()
{
    return part ? part->Get() : 0;
}
}   // namespace ns_BSResource_StreamRequestGetStreamKey_TRI

// @f4 0x14066e9f0  VC/xmemory0:79
// Does nothing (an empty override or callback).
void std_Destroy_range_std_Wrap_alloc_std_allocator_unsigned_char_BSFaceGenDB()
{
}

// @f4 0x14066ea00  VC/xmemory0:96
// Does nothing (an empty override or callback).
void std_Destroy_range_std_Wrap_alloc_std_allocator_unsigned_char_Scalar_ptr_iterator_tag()
{
}

// @f4 0x14066ea10  VC/xmemory0:79
// Does nothing (an empty override or callback).
void std_Destroy_range_std_Wrap_alloc_std_allocator_float_BSFaceGenDB()
{
}

// @f4 0x14066ea20  VC/xmemory0:96
// Does nothing (an empty override or callback).
void std_Destroy_range_std_Wrap_alloc_std_allocator_float_Scalar_ptr_iterator_tag()
{
}

// @f4 0x14066ea30  VC/xmemory0:79
namespace ns_std_Destroy_range_std_Wrap_alloc_std_allocator_FanFgResidualS_BSFaceGenDB {
extern "C" void FanFgResidualS_dtor(void* element);

// src: reasoned name — destroys the elements of a [begin, end) range of 0x88-byte objects.
void std_Destroy_range_std_Wrap_alloc_std_allocator_FanFgResidualS_BSFaceGenDB(void* _First, void* _Last)
{
    if (_First == _Last)
        return;

    do
    {
        FanFgResidualS_dtor(_First);
        _First = (uint8_t*)_First + 0x88;
    } while (_First != _Last);
}
}   // namespace ns_std_Destroy_range_std_Wrap_alloc_std_allocator_FanFgResidualS_BSFaceGenDB

// @f4 0x14066ea70  VC/xmemory0:87
namespace ns_std_Destroy_range_std_Wrap_alloc_std_allocator_FanFgResidualS_Nonscalar_ptr_iterator_tag {
extern "C" void FanFgResidualS_dtor(void* self);

extern "C" void std_Destroy_range_std_Wrap_alloc_std_allocator_FanFgResidualS_Nonscalar_ptr_iterator_tag(void* _First, void* _Last)
{
    if (_First == _Last) {
        return;
    }
    uint8_t* p = reinterpret_cast<uint8_t*>(_First);
    do {
        FanFgResidualS_dtor(p);
        p += 0x88;
    } while (p != _Last);
}
}   // namespace ns_std_Destroy_range_std_Wrap_alloc_std_allocator_FanFgResidualS_Nonscalar_ptr_iterator_tag

// @f4 0x14066eb40  bscore/BSTArray.inl:43
namespace ns_BSTArray_FffTriDiffMorphS_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_FffTriDiffMorphS_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_FffTriDiffMorphS_BSTArrayHeapAllocator_ctor

// @f4 0x14066eb60  bscore/BSTArray.inl:43
namespace ns_BSTArray_FffTriStatMorphS_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_FffTriStatMorphS_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_FffTriStatMorphS_BSTArrayHeapAllocator_ctor

// @f4 0x14066eb80  bscore/BSTArray.inl:43
namespace ns_BSTArray_FR2Vect3TC_float_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_FR2Vect3TC_float_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_FR2Vect3TC_float_BSTArrayHeapAllocator_ctor

// @f4 0x14066eba0  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_CoordData {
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

void* BSTObjectArena_ctor_CoordData(void* apArg1)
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
}   // namespace ns_BSTObjectArena_ctor_CoordData

// @f4 0x14066ebe0  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_TRI {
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

void* BSTObjectArena_ctor_TRI(void* apArg1)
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
}   // namespace ns_BSTObjectArena_ctor_TRI

// @f4 0x14066ed20
namespace ns_CSArray_FffTriDiffMorphS_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* CSArray_FffTriDiffMorphS_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_CSArray_FffTriDiffMorphS_ctor

// @f4 0x14066ed40
namespace ns_CSArray_FffTriStatMorphS_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* CSArray_FffTriStatMorphS_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_CSArray_FffTriStatMorphS_ctor

// @f4 0x14066ed60
namespace ns_CSArray_FR2Vect3TC_float_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* CSArray_FR2Vect3TC_float_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_CSArray_FR2Vect3TC_float_ctor

// @f4 0x14066ed80  bsresource/bsresourceentry.h:140
namespace ns_BSResource_Entry_ctor_CoordData {
void BSResource_EntryBase_ctor_BSResourceEntryDB(void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field1;
    void* field2;
    int32_t field3;
};

void* BSResource_Entry_ctor_CoordData(void* apArg1)
{
    BSResource_EntryBase_ctor_BSResourceEntryDB(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field1 = nullptr;
    obj->field2 = nullptr;
    obj->field3 = 0;
    return apArg1;
}
}   // namespace ns_BSResource_Entry_ctor_CoordData

// @f4 0x14066edb0  bsresource/bsresourceentry.h:140
namespace ns_BSResource_Entry_ctor_TRI {
void BSResource_EntryBase_ctor_BSResourceEntryDB(void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field1;
    void* field2;
    int32_t field3;
};

void* BSResource_Entry_ctor_TRI(void* apArg1)
{
    BSResource_EntryBase_ctor_BSResourceEntryDB(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field1 = nullptr;
    obj->field2 = nullptr;
    obj->field3 = 0;
    return apArg1;
}
}   // namespace ns_BSResource_Entry_ctor_TRI

// @f4 0x14066ee40  bsresource/BSResourceEntryDB.h:1385
namespace ns_BSResource_EntryDB_BSFaceGenDB_FG_DBTraits_ctor {
extern "C" void __fastcall BSResource_IEntryDB_ctor(void* p);
extern "C" void __fastcall BSResource_EntryDBBase_ctor_BSFaceGenDB_FG(void* p);
extern "C" uint8_t BSResource_EntryDB_BSFaceGenDB_FG_DBTraits_vftable[];

struct Derived;
extern "C" Derived* BSTSingletonSDMBase_pinstanceS_BSFaceGenDB_FG;

struct Base0 {
    void* vtbl;
    uint8_t pad[0xf8];
    Base0() { BSResource_IEntryDB_ctor(this); }
};

struct Base1 {
    uint8_t pad[0x10980];
    Base1() { BSResource_EntryDBBase_ctor_BSFaceGenDB_FG(this); }
};

struct Base2 {
    uint64_t val;
};

struct Derived : public Base0, public Base1, public Base2 {
    // src: reasoned name
    Derived();
};

Derived::Derived() {
    Base2* b = (Base2*)((char*)this + 0x10a80);
    BSTSingletonSDMBase_pinstanceS_BSFaceGenDB_FG = b ? (Derived*)((char*)b - 0x10a80) : 0;
    vtbl = BSResource_EntryDB_BSFaceGenDB_FG_DBTraits_vftable;
}
}   // namespace ns_BSResource_EntryDB_BSFaceGenDB_FG_DBTraits_ctor

// @f4 0x14066eeb0  bsresource/BSResourceEntryDB.h:1385
namespace ns_BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits_ctor {
extern "C" void __fastcall BSResource_IEntryDB_ctor(void* p);
extern "C" void __fastcall BSResource_EntryDBBase_ctor_TRI(void* p);
extern "C" uint8_t BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits_vftable[];

struct Derived;
extern "C" Derived* BSTSingletonSDMBase_pinstanceS_TRI;

struct Base0 {
    void* vtbl;
    uint8_t pad[0xf8];
    Base0() { BSResource_IEntryDB_ctor(this); }
};

struct Base1 {
    uint8_t pad[0x11980];
    Base1() { BSResource_EntryDBBase_ctor_TRI(this); }
};

struct Base2 {
    uint64_t val;
};

struct Derived : public Base0, public Base1, public Base2 {
    // src: reasoned name
    Derived();
};

Derived::Derived() {
    Base2* b = (Base2*)((char*)this + 0x11a80);
    BSTSingletonSDMBase_pinstanceS_TRI = b ? (Derived*)((char*)b - 0x11a80) : 0;
    vtbl = BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits_vftable;
}
}   // namespace ns_BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits_ctor

// @f4 0x14066ef20  bsresource/BSResourceEntryDB.h:486
namespace ns_BSResource_EntryDBBase_ctor_BSFaceGenDB_FG {
// addr: 0x14066ef20
// src: PC_PDB_2019 0x14066ef20
// src: public symbol name, PC_PDB_2019 0x14066ef20

void* BSResource_DAP_Allocate(uint32_t size);

// BSTAtomicValue
struct AtomicValue
{
    AtomicValue(uint32_t v) : value(v) {}
    uint32_t operator=(const AtomicValue& rhs) { value = rhs.value; return value; }

    volatile uint32_t value;
};

// BSResource::REntryCache
struct EntryCache
{
    void Init()
    {
        lock = AtomicValue(0);
        void* mem = BSResource_DAP_Allocate(0x200);
        capacity = 0x40;
        tombstones = 0;
        count = 0;
        buckets = mem;
        growAt = 0x10;
        reserved = 0;
        memset(mem, 0, 0x200);
    }

    AtomicValue lock;     // 0x00
    void* buckets;                  // 0x08
    uint32_t capacity;              // 0x10
    uint32_t tombstones;            // 0x14
    uint32_t count;                 // 0x18
    uint32_t growAt;                // 0x1c
    uint32_t reserved;              // 0x20
};

// BSResource::Streamer
struct LocalStreamer
{
    LocalStreamer* BSResource_Streamer_ctor_CoordData();
    uint8_t pad[0x10500];
};

// BSResource::EntryQueue
struct LocalEntryQueue
{
    void Init() { uiLock = 0; pHead = 0; ppTail = &pHead; }

    uint32_t uiLock;
    void* pHead;
    void** ppTail;
};

// BSResource::EntryDBBase
struct LocalEntryDBBase
{
    LocalEntryDBBase* BSResource_EntryDBBase_ctor_BSFaceGenDB_FG();

    void* pHead;                    // 0x00
    uint32_t uiSize;                // 0x08
    bool bFlag;                     // 0x0c
    uint8_t pad0d[0x80 - 0x0d];
    EntryCache cache;     // 0x80
    uint8_t pada8[0x100 - 0xa8];
    LocalStreamer streamer;    // 0x100
    LocalEntryQueue queues[32]; // 0x10600
    uint32_t uiQueueIndex;          // 0x10900
};

LocalEntryDBBase* LocalEntryDBBase::BSResource_EntryDBBase_ctor_BSFaceGenDB_FG()
{
    uiSize = 8;
    pHead = 0;
    bFlag = false;
    cache.Init();
    streamer.BSResource_Streamer_ctor_CoordData();
    for (int i = 31, j = 0; i >= 0; --i, ++j)
        queues[j].Init();
    uiQueueIndex = 0;
    return this;
}
}   // namespace ns_BSResource_EntryDBBase_ctor_BSFaceGenDB_FG

// @f4 0x14066efe0  bsresource/BSResourceEntryDB.h:486
namespace ns_BSResource_EntryDBBase_ctor_TRI {
struct AtomicValue
{
    volatile uint32_t value;

    AtomicValue(uint32_t v) : value(v) {}
    uint32_t operator=(const AtomicValue& other)
    {
        value = other.value;
        return value;
    }
};

struct QueueNode;

struct NodeList
{
    uint32_t count;
    uint32_t unk04;
    QueueNode* head;
    QueueNode** tail;

    void Init()
    {
        count = 0;
        head = 0;
        tail = &head;
    }
};

void* BSResource_DAP_Allocate(uint32_t size);
void BSResource_Streamer_ctor_TRI(void* tables);

struct TaskQueue
{
    void* unk00;
    uint32_t unk08;
    bool unk0C;
    uint8_t unk0D;
    uint16_t unk0E;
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
    AtomicValue lock;
    uint32_t unk84;
    void** slots;
    uint32_t capacity;
    uint32_t unk94;
    uint32_t used;
    uint32_t growBy;
    uint32_t unkA0;

    TaskQueue* BSResource_EntryDBBase_ctor_TRI();
};

TaskQueue* TaskQueue::BSResource_EntryDBBase_ctor_TRI()
{
    unk00 = 0;
    unk08 = 8;
    unk0C = false;
    lock = AtomicValue(0);
    void** memory = static_cast<void**>(BSResource_DAP_Allocate(0x200));
    capacity = 0x40;
    unk94 = 0;
    used = 0;
    slots = memory;
    growBy = 0x10;
    unkA0 = 0;
    memset(memory, 0, 0x200);
    BSResource_Streamer_ctor_TRI(reinterpret_cast<uint8_t*>(this) + 0x100);
    NodeList* lists = reinterpret_cast<NodeList*>(reinterpret_cast<uint8_t*>(this) + 0x11600);
    int remaining = 31;
    int i = 0;
    do
    {
        lists[i].Init();
        ++i;
    } while (--remaining >= 0);
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(this) + 0x11900) = 0;
    return this;
}
}   // namespace ns_BSResource_EntryDBBase_ctor_TRI

// @f4 0x14066f120
void BSTLocklessQueue_ObjQueueBase_ctor_CoordData(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_CoordData(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_CoordData(apThis);
	return apThis;
}

// @f4 0x14066f140
namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_TRI {
void BSTLocklessQueue_ObjQueueBase_ctor_TRI(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_TRI(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_TRI(apThis);
	return apThis;
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_TRI

// @f4 0x14066f160  bscore/bstlocklessqueue.h:386
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_CoordData {
struct Entry {
    int64_t f00;
    int64_t f08;
    uint64_t f10[6];
    Entry() : f00(-1), f08(-1) {
        f10[0] = 0;
        f10[1] = 0;
        f10[2] = 0;
        f10[3] = 0;
        f10[4] = 0;
        f10[5] = 0;
    }
};

extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_CoordData(Ring* r, Entry* e);

struct LockFreeEntryMap {
    Entry entries[512];
    Ring ring1;
    Ring ring2;

    LockFreeEntryMap();
};

// Initializes the lock-free entry map and enqueues all 512 free entries.
// src: reasoned name
LockFreeEntryMap::LockFreeEntryMap() {
    for (int i = 0; i < 512; ++i) {
        BSTLocklessQueue_PtrMultiProdCons_Add_CoordData(&ring2, &entries[i]);
    }
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_CoordData

// @f4 0x14066f340  bscore/bstlocklessqueue.h:386
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_TRI {
struct Entry {
    int64_t f00;
    int64_t f08;
    uint64_t f10[6];
    Entry() : f00(-1), f08(-1) {
        f10[0] = 0;
        f10[1] = 0;
        f10[2] = 0;
        f10[3] = 0;
        f10[4] = 0;
        f10[5] = 0;
    }
};

extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_TRI(Ring* r, Entry* e);

struct LockFreeEntryMap {
    Entry entries[512];
    Ring ring1;
    Ring ring2;

    LockFreeEntryMap();
};

// Initializes the lock-free entry map and enqueues all 512 free entries.
// src: reasoned name
LockFreeEntryMap::LockFreeEntryMap() {
    for (int i = 0; i < 512; ++i) {
        BSTLocklessQueue_PtrMultiProdCons_Add_TRI(&ring2, &entries[i]);
    }
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_TRI

// @f4 0x14066f520  bscore/bstlocklessqueue.h:193
namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_CoordData {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x2000];
    uint32_t count2000;
    char unknown2004[0x7c];
    uint32_t count2080;
    char unknown2084[0x7c];
    uint32_t count2100;
    char unknown2104[0x7c];
    uint32_t count2180;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_ctor_CoordData();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_ctor_CoordData()
{
    memset(data, 0, sizeof(data));
    count2000 = 0;
    count2100 = 0;
    count2080 = 0;
    count2180 = 0;
    return this;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_CoordData

// @f4 0x14066f560  bscore/bstlocklessqueue.h:193
namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_TRI {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x2000];
    uint32_t count2000;
    char unknown2004[0x7c];
    uint32_t count2080;
    char unknown2084[0x7c];
    uint32_t count2100;
    char unknown2104[0x7c];
    uint32_t count2180;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_ctor_TRI();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_ctor_TRI()
{
    memset(data, 0, sizeof(data));
    count2000 = 0;
    count2100 = 0;
    count2080 = 0;
    count2180 = 0;
    return this;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_TRI

// @f4 0x14066f5a0  bsresource/bsresourceentrycache.h:341
namespace ns_BSResource_REntryCache_ctor_CoordData {
// addr: 0x14066f5a0
// src: public symbol (BSResource::REntryCache constructor, DAP allocator, 64 buckets)

void* BSResource_DAP_Allocate(uint32_t size);

// src: reasoned name
struct AtomicValue
{
    AtomicValue(uint32_t v) : value(v) {}
    uint32_t operator=(const AtomicValue& rhs) { value = rhs.value; return value; }

    volatile uint32_t value;
};

// src: reasoned name
struct EntryCache
{
    EntryCache* BSResource_REntryCache_ctor_BSTSmartPointer();

    AtomicValue lock;     // 0x00
    void* buckets;                  // 0x08
    uint32_t capacity;              // 0x10
    uint32_t tombstones;            // 0x14
    uint32_t count;                 // 0x18
    uint32_t growAt;                // 0x1c
    uint32_t reserved;              // 0x20
};

EntryCache* EntryCache::BSResource_REntryCache_ctor_BSTSmartPointer()
{
    lock = AtomicValue(0);
    void* mem = BSResource_DAP_Allocate(0x200);
    capacity = 0x40;
    tombstones = 0;
    count = 0;
    buckets = mem;
    growAt = 0x10;
    reserved = 0;
    memset(mem, 0, 0x200);
    return this;
}
}   // namespace ns_BSResource_REntryCache_ctor_CoordData

// @f4 0x14066f600  bsresource/bsresourceentrycache.h:341
namespace ns_BSResource_REntryCache_ctor_TRI {
void* BSResource_DAP_Allocate(uint64_t size);

// src: reasoned name
struct CounterInit {
    volatile uint32_t value;
    CounterInit(uint32_t v) : value(v) {}
};
// A counter shared between threads.  src: reasoned name
struct Counter {
    volatile uint32_t value;
    Counter(const CounterInit& init) : value(init.value) {}
};
// A table of 0x40 eight-byte slots.  src: reasoned name
struct SlotTable {
    Counter counter;
    void** slots;
    uint32_t capacity;
    uint32_t unknown014;
    uint32_t count;
    uint32_t growBy;
    uint32_t unknown020;

    SlotTable();
};

SlotTable::SlotTable()
    : counter(CounterInit(0))
{
    slots = (void**)BSResource_DAP_Allocate(0x200);
    capacity = 0x40;
    unknown014 = 0;
    count = 0;
    growBy = 0x10;
    unknown020 = 0;
    memset(slots, 0, 0x200);
}
}   // namespace ns_BSResource_REntryCache_ctor_TRI

// @f4 0x14066f6b0  bsresource/bsresourcestreamer.h:441
namespace ns_BSResource_Streamer_ctor_CoordData {
class BSFixedString {
public:
    const char* data;
    BSFixedString();
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class R> class BSTSmartPointer { public: T* pObj; };
namespace BSFaceGenDB { namespace FG { class CoordData; struct DBTraits { struct ArgsType { uint8_t unk00; __forceinline ArgsType() : unk00(0) {} }; }; } }
class LockFreeEntryMap { public: uint8_t unk00[0xc400]; LockFreeEntryMap(); };

extern "C" uint8_t BSResource_Streamer_deadbeef_CoordData[];

struct BSNonReentrantSpinLock {
    uint32_t uiLock;
    __forceinline BSNonReentrantSpinLock() : uiLock(0) {}
};

namespace BSResource {
template <class T, class ArgsT> class Entry {};
template <class TraitsT> class EntryDB {};
template <class TraitsT, class DBT>
struct EntryDBTraits {
    struct CArgs {
        typename TraitsT::ArgsType UserArgs;
        BSFixedString NameText;
    };
};
template <class EntryT, class DBT> class RHandleType {};
typedef Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData, BSTSmartPointerIntrusiveRefCount>, EntryDBTraits<BSFaceGenDB::FG::DBTraits, EntryDB<BSFaceGenDB::FG::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BSFaceGenDB::FG::DBTraits> > TargetHandle;
typedef EntryDBTraits<BSFaceGenDB::FG::DBTraits, EntryDB<BSFaceGenDB::FG::DBTraits> >::CArgs TargetArgs;

template <class HandleT, uint32_t N>
struct StreamerTraits {
    struct StreamRequest {
        uint64_t KeyHigh;
        uint64_t KeyLow;
        StreamRequest* pLeft;
        StreamRequest* pRight;
        StreamRequest** ppRoot;
        uint64_t ParentAndBlack;
        StreamRequest** ppTableSlot;
        void* pEntry;
        __forceinline StreamRequest()
            : pLeft(0), pRight(0), ppRoot(0), ParentAndBlack(0), ppTableSlot(0), pEntry(0)
        {
            KeyHigh = 0xffffffffffffffffULL;
            KeyLow = 0xffffffffffffffffULL;
        }
    };
};

template <class HandleT, uint32_t N>
class Streamer {
public:
    typedef typename StreamerTraits<HandleT, N>::StreamRequest ReqT;
    ReqT* pTableA[N * 2];

    LockFreeEntryMap Queue;
    TargetArgs CArgsA[N];

    BSNonReentrantSpinLock SchedProtect;
    uint8_t unkLockPad[0x3c];
    ReqT RescheduleSearchRequest;
    volatile uint32_t IDGen;
    uint32_t unkIDPad;
    ReqT* pRoot;
    ReqT* pLowest;
    ReqT* pTombstone;
    uint32_t TableActive;

    Streamer();
};
}

// src: PC_PDB_2019 0x14066f6b0
template <>
BSResource::Streamer<BSResource::TargetHandle, 512>::Streamer()
    : IDGen(0)
    , pRoot(0)
    , pLowest(0)
    , pTombstone(reinterpret_cast<ReqT*>(BSResource_Streamer_deadbeef_CoordData))
    , TableActive(0)
{
    RescheduleSearchRequest.KeyHigh = 0;
    RescheduleSearchRequest.KeyLow = 0;
    memset(pTableA, 0, sizeof(pTableA));
}
}   // namespace ns_BSResource_Streamer_ctor_CoordData

// @f4 0x14066f7a0  bsresource/bsresourcestreamer.h:441
namespace ns_BSResource_Streamer_ctor_TRI {
// addr: 0x14066f7a0
// src: PC_PDB_2019 0x14066f7a0
// src: public symbol name, PC_PDB_2019 0x14066f7a0

extern "C" void BSFixedString_ctor(void* p);
extern "C" void BSTLocklessQueue_ObjQueueBase_ctor_TRI(void* p);

// BSFixedString
struct FixedString
{
    FixedString() { BSFixedString_ctor(this); }

    void* data;
};

// BSTLocklessQueue::ObjMultiProdCons
struct RequestQueue
{
    RequestQueue() { BSTLocklessQueue_ObjQueueBase_ctor_TRI(this); }

    uint8_t storage[0xc400];
};

extern uint32_t BSResource_Streamer_deadbeef_TRI;

// BSResource::ID plus location
struct StreamerEntry
{
    StreamerEntry() : uiFile(0), usExt(0), ucFlags(0) {}

    FixedString strDir;    // 0x00
    uint32_t uiFile;         // 0x08
    uint16_t usExt;          // 0x0c
    uint8_t ucFlags;         // 0x0e
    FixedString strName;   // 0x10
};

struct SpinLock
{
    SpinLock() : uiLock(0) {}

    uint32_t uiLock;
    uint8_t pad[0x3c];
};

struct StreamerNode
{
    StreamerNode() : p00(0), p08(0), p10(0), p18(0), p20(0), p28(0), ui30(0) {}

    void* p00;
    void* p08;
    void* p10;
    void* p18;
    void* p20;
    void* p28;
    uint32_t ui30;
};

// BSResource::Streamer
struct LocalStreamer
{
    LocalStreamer();

    uint8_t aBuffer[0x2000];                 // 0x00000
    RequestQueue queue;            // 0x02000
    StreamerEntry aEntries[512];   // 0x0e400
    SpinLock schedLock;            // 0x11400
    int64_t iHead;                           // 0x11440
    int64_t iTail;                           // 0x11448
    StreamerNode node;             // 0x11450
    void* volatile pFirst;                   // 0x11488
    void* pLast;                             // 0x11490
    uint32_t* pName;                         // 0x11498
    uint32_t uiCount;                        // 0x114a0
};

LocalStreamer::LocalStreamer() : iHead(-1), iTail(-1), pFirst(0), pLast(0), pName(&BSResource_Streamer_deadbeef_TRI), uiCount(0)
{
    iHead = 0;
    iTail = 0;
    memset(aBuffer, 0, sizeof(aBuffer));
}
}   // namespace ns_BSResource_Streamer_ctor_TRI

// @f4 0x14066fa20  shared/facegen/BSFaceGenDB.h:63
namespace ns_BSFaceGenDB_TRI_DBTraits_ArgsType_ctor {
extern "C" void BSFixedString_ctor_2(void* self, void* other);

struct Cls {
    uint64_t unk00;
    uint32_t unk08;
    uint8_t unk0c;
    uint8_t unk0d;
    uint8_t unk0e;
};

extern "C" Cls* BSFaceGenDB_TRI_DBTraits_ArgsType_ctor(Cls* self, Cls* aRhs)
{
    BSFixedString_ctor_2(self, aRhs);
    self->unk08 = aRhs->unk08;
    self->unk0c = aRhs->unk0c;
    self->unk0d = aRhs->unk0d;
    self->unk0e = aRhs->unk0e;
    return self;
}
}   // namespace ns_BSFaceGenDB_TRI_DBTraits_ArgsType_ctor

// @f4 0x14066fa60  bsresource/BSResourceEntryDB.h:436
namespace ns_BSResource_EntryDBTraits_CArgs_ctor_bool {
uint64_t BSFixedString_ctor_2(uint64_t);

uint64_t BSResource_EntryDBTraits_CArgs_ctor_bool(uint64_t self, uint64_t aNameText, uint64_t arUserArgs)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arUserArgs);
    *reinterpret_cast<uint8_t*>((self + 8) - 0x8) = static_cast<uint8_t>(static_cast<uint32_t>(value1));
    BSFixedString_ctor_2((self + 8));
    return self;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_ctor_bool

// @f4 0x14066fa90  bsresource/BSResourceEntryDB.h:440
namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BSFaceGenDB_FG_BSFaceGenDB {

void BSFixedString_ctor_2(RefPtr* self, const RefPtr* rhs);

struct FlaggedHolder {
    uint8_t flag;
    RefPtr ref;
};

FlaggedHolder* BSResource_EntryDBTraits_CArgs_ctor_BSFaceGenDB_FG_BSFaceGenDB(FlaggedHolder* self, const FlaggedHolder* arRhs)
{
    self->flag = arRhs->flag;
    BSFixedString_ctor_2(&self->ref, &arRhs->ref);
    return self;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BSFaceGenDB_FG_BSFaceGenDB

// @f4 0x14066fac0  bsresource/BSResourceEntryDB.h:432
extern "C" {
    void BSFixedString_ctor(void* param);
}

void* BSResource_EntryDBTraits_CArgs_ctor_BSFaceGenDB_FG_BSFaceGenDB_2(void* self) {
    ((uint8_t*)self)[0] = 0;
    BSFixedString_ctor((uint8_t*)self + 8);
    return self;
}

// @f4 0x14066fae0  bsresource/BSResourceEntryDB.h:436
namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BSFaceGenDB_TRI_ArgsType {
extern "C" void BSFixedString_ctor_2(void* dst, void* src);

struct Cls {
    uint8_t unk00[8];
    uint32_t f08;
    uint8_t f0c;
    uint8_t f0d;
    uint8_t f0e;
    uint8_t unk0f;
    uint8_t unk10[8];
};

extern "C" Cls* BSResource_EntryDBTraits_CArgs_ctor_BSFaceGenDB_TRI_ArgsType(Cls* self, void* aNameText, Cls* arUserArgs)
{
    BSFixedString_ctor_2(self, arUserArgs);
    self->f08 = arUserArgs->f08;
    self->f0c = arUserArgs->f0c;
    self->f0d = arUserArgs->f0d;
    self->f0e = arUserArgs->f0e;
    BSFixedString_ctor_2(&self->unk10, aNameText);
    return self;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BSFaceGenDB_TRI_ArgsType

// @f4 0x14066fb40  bsresource/BSResourceEntryDB.h:440
namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BSFaceGenDB_TRI_BSFaceGenDB {
extern "C" void BSFixedString_ctor_2(void* self, void* other);

struct Cls {
    uint64_t unk00;
    uint32_t unk08;
    uint8_t unk0c;
    uint8_t unk0d;
    uint8_t unk0e;
    uint8_t unk0f;
    uint64_t unk10;
};

extern "C" Cls* BSResource_EntryDBTraits_CArgs_ctor_BSFaceGenDB_TRI_BSFaceGenDB(Cls* self, Cls* arRhs)
{
    BSFixedString_ctor_2(self, arRhs);
    self->unk08 = arRhs->unk08;
    self->unk0c = arRhs->unk0c;
    self->unk0d = arRhs->unk0d;
    self->unk0e = arRhs->unk0e;
    BSFixedString_ctor_2(&self->unk10, &arRhs->unk10);
    return self;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BSFaceGenDB_TRI_BSFaceGenDB

// @f4 0x14066fb90
namespace ns_FanFgFileDataS_ctor {
// addr: 0x14066fb90
// src: public symbols, FanFgFileDataS::FanFgFileDataS

namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};
}

struct FanFgVecF : public std::_Container_base0 {
    float* _Myfirst;
    float* _Mylast;
    float* _Myend;
    FanFgVecF() : _Myfirst(0), _Mylast(0), _Myend(0) {}
    void clear()
    {
        _Orphan_all();
        _Mylast = _Myfirst;
    }
};

struct FR2MatrixVTCFloat {
    FanFgVecF data;
    unsigned int rows;
    unsigned int cols;
    FR2MatrixVTCFloat() : rows(0), cols(0) { data.clear(); }
};

struct FanFgVecR : public std::_Container_base0 {
    void* _Myfirst;
    void* _Mylast;
    void* _Myend;
    FanFgVecR() : _Myfirst(0), _Mylast(0), _Myend(0) {}
};

struct FanFgVecB : public std::_Container_base0 {
    unsigned char* _Myfirst;
    unsigned char* _Mylast;
    unsigned char* _Myend;
    FanFgVecB() : _Myfirst(0), _Mylast(0), _Myend(0) {}
};

struct LocalFanFgFileDataS {
    unsigned int egmKey;
    unsigned int egtKey;
    FR2MatrixVTCFloat coord[4];
    FanFgVecR residualCtrls;
    FanFgVecB detailTexJpeg;

    LocalFanFgFileDataS();
};

LocalFanFgFileDataS::LocalFanFgFileDataS()
{
}
}   // namespace ns_FanFgFileDataS_ctor

// @f4 0x14066fc40  facegen/TriFileIO.hpp:314
namespace ns_FffTriFileDataS_ctor {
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

// The data of a face TRI file.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class FffTriFileDataS {
public:
    FffTriFileDataS();

    BSTArray vertices;
    BSTArray triangles;
    BSTArray morphs;
};

// src: modding community (Buffout 4 PDB)
FffTriFileDataS::FffTriFileDataS()
{
}
}   // namespace ns_FffTriFileDataS_ctor

// @f4 0x14066fc90  bsmain/BSQueuedResourceCollection.h:109
namespace ns_BSQueuedResourceCollection_HandleEntry_ctor_BSFaceGenDB_TRI {
struct Object
{
    uint64_t unknown000;
    uint8_t unknown008[0x8];
    uint32_t unknown010;
};

void BSFixedString_ctor_3(uint8_t* destination, uint8_t* source);

Object* BSQueuedResourceCollection_HandleEntry_ctor_BSFaceGenDB_TRI(Object* destination, Object* aRhs)
{
    destination->unknown000 = aRhs->unknown000;
    aRhs->unknown000 = 0;
    BSFixedString_ctor_3(destination->unknown008, aRhs->unknown008);
    destination->unknown010 = aRhs->unknown010;
    aRhs->unknown010 = 0xffffffff;
    return destination;
}
}   // namespace ns_BSQueuedResourceCollection_HandleEntry_ctor_BSFaceGenDB_TRI

// @f4 0x14066fce0  bsmain/BSQueuedResourceCollection.h:104
namespace ns_BSQueuedResourceCollection_HandleEntry_ctor_BSTSmartPointer {
void* BSFixedString_ctor_3(void** dst, void** src);

struct Holder {
    void*  p0;
    void*  p1;
    int    f10;
};

Holder* BSQueuedResourceCollection_HandleEntry_ctor_BSTSmartPointer(Holder* self, void** amHandle, void** amName) {
    self->p0 = *amHandle;
    *amHandle = 0;
    BSFixedString_ctor_3(&self->p1, amName);
    self->f10 = -1;
    return self;
}
}   // namespace ns_BSQueuedResourceCollection_HandleEntry_ctor_BSTSmartPointer

// @f4 0x14066fd80  shared/facegen/BSFaceGenDB.cpp:53
namespace ns_BSFaceGenDB_NameContext_ctor {
struct NameContext
{
    char buffer[260];
    const char* pName;
};

const char* BSResource_PrepareName(char* destination, uint32_t capacity, const char* path, const char* prefix);

NameContext* BSFaceGenDB_NameContext_ctor(NameContext* mesh, const char* apNameText)
{
    mesh->pName = BSResource_PrepareName(mesh->buffer, sizeof(mesh->buffer), apNameText, "meshes\\");
    return mesh;
}
}   // namespace ns_BSFaceGenDB_NameContext_ctor

// @f4 0x14066fe20  bscore/BSTArray.inl:155
namespace ns_BSTArray_short_BSTArrayHeapAllocator_dtor {
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<short, BSTArrayHeapAllocator>
struct ShortArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_short_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void ShortArray::BSTArray_short_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_short_BSTArrayHeapAllocator_dtor

// @f4 0x14066fe60  bscore/BSTArray.inl:155
namespace ns_BSTArray_FffTriDiffMorphS_BSTArrayHeapAllocator_dtor {
extern void BSTArrayBase_dtor(uint64_t);
extern void BSTArrayHeapAllocator_Deallocate(uint64_t);
extern void BSTArrayHeapAllocator_dtor(uint64_t);
extern void BSFixedString_dtor(uint64_t);

void BSTArray_FffTriDiffMorphS_BSTArrayHeapAllocator_dtor(int64_t *self)
{
  int64_t *value1;
  uint64_t value2;
  int64_t value3;

  value3 = *self;
  if (value3 != 0) {
    if (*(uint32_t *)(self + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(self + 2);
      value1 = (int64_t *)(value3 + 0x10);
      do {
        if (*value1 != 0) {
          BSTArrayHeapAllocator_Deallocate((uint64_t)(value1));
          *(uint32_t *)(value1 + 2) = 0;
        }
        BSTArrayBase_dtor((uint64_t)(value1 + 2));
        BSTArrayHeapAllocator_dtor((uint64_t)(value1));
        BSFixedString_dtor((uint64_t)(value3));
        value3 = value3 + 0x38;
        value1 = value1 + 7;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSTArrayHeapAllocator_Deallocate((uint64_t)(self));
    *(uint32_t *)(self + 2) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(self + 2));
  BSTArrayHeapAllocator_dtor((uint64_t)(self));
  return;
}
}   // namespace ns_BSTArray_FffTriDiffMorphS_BSTArrayHeapAllocator_dtor

// @f4 0x14066ff10  bscore/BSTArray.inl:155
namespace ns_BSTArray_FffTriStatMorphS_BSTArrayHeapAllocator_dtor {
class BSFixedString {
public:
    ~BSFixedString();
    void* data;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct Entry_BSTArray_FffTriStatMorphS_BSTArrayHeapAllocator_dtor {
    BSFixedString name;
    uint8_t unk08[0x10];
    BSTArrayHeapAllocator allocator;    // +0x18
    BSTArrayBase count;                 // +0x28
    uint8_t unk2C[4];
};

struct EntryArray_BSTArray_FffTriStatMorphS_BSTArrayHeapAllocator_dtor {
    BSTArrayHeapAllocator allocator;    // +0x00
    BSTArrayBase count;                 // +0x10
};

void BSTArray_FffTriStatMorphS_BSTArrayHeapAllocator_dtor(EntryArray_BSTArray_FffTriStatMorphS_BSTArrayHeapAllocator_dtor* array)
{
    Entry_BSTArray_FffTriStatMorphS_BSTArrayHeapAllocator_dtor* e = static_cast<Entry_BSTArray_FffTriStatMorphS_BSTArrayHeapAllocator_dtor*>(array->allocator.data);
    if (e) {
        uint32_t size = array->count.size;
        if (size) {
            size_t n = size;
            do {
                if (e->allocator.data) {
                    e->allocator.Deallocate();
                    e->count.size = 0;
                }
                BSTArrayBase_dtor(&e->count);
                BSTArrayHeapAllocator_dtor(&e->allocator);
                e->name.~BSFixedString();
                ++e;
                --n;
            } while (n);
        }
        array->allocator.Deallocate();
        array->count.size = 0;
    }
    BSTArrayBase_dtor(&array->count);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}
}   // namespace ns_BSTArray_FffTriStatMorphS_BSTArrayHeapAllocator_dtor

// @f4 0x14066ffc0  bscore/BSTArray.inl:155
namespace ns_BSTArray_FR2Vect3TC_float_BSTArrayHeapAllocator_dtor {
struct FR2Vect3TCFloat;  // FR2Vect3TC<float>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<FR2Vect3TC<float>, BSTArrayHeapAllocator>
struct FR2Vect3TCFloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_FR2Vect3TC_float_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void FR2Vect3TCFloatArray::BSTArray_FR2Vect3TC_float_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_FR2Vect3TC_float_BSTArrayHeapAllocator_dtor

// @f4 0x140670000  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_CoordData {
struct QueueBlock {
    void* items[128];
    QueueBlock* next; // +0x400
};

struct BlockQueue;
void BSTObjectArenaScrapAlloc_Deallocate(BlockQueue* queue, QueueBlock* block);
void BSTObjectArenaScrapAllocBase_dtor(BlockQueue* queue);

struct BlockQueue {
    void ReleaseBlock(QueueBlock* block)
    {
        QueueBlock* next = block->next;
        if (block == tail) {
            readBlock = 0;
            cursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            cursor = (char*)next;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, block);
        head = next;
    }

    void ReleaseHead()
    {
        QueueBlock* next = head->next;
        if (head == tail) {
            readBlock = 0;
            cursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            cursor = (char*)next;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, head);
        head = next;
    }

    void* allocator;        // +0x00
    QueueBlock* head;       // +0x08
    QueueBlock** tailLink;  // +0x10
    QueueBlock* tail;       // +0x18
    QueueBlock* freeBlocks; // +0x20
    void* readBlock;        // +0x28
    char* cursor;           // +0x30
    uint32_t count;         // +0x38
};

void BSTObjectArena_dtor_CoordData(BlockQueue* queue)
{
    while (queue->count) {
        QueueBlock* block = queue->head;
        queue->cursor += 8;
        if (queue->cursor >= (char*)&block->next)
            queue->ReleaseBlock(block);
        --queue->count;
    }
    while (queue->head)
        queue->ReleaseHead();
    queue->tail = 0;
    queue->readBlock = 0;
    queue->cursor = 0;
    queue->tailLink = &queue->head;
    while (queue->freeBlocks) {
        QueueBlock* next = queue->freeBlocks->next;
        BSTObjectArenaScrapAlloc_Deallocate(queue, queue->freeBlocks);
        queue->freeBlocks = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(queue);
}
}   // namespace ns_BSTObjectArena_dtor_CoordData

// @f4 0x140670120  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_TRI {
struct QueueBlock {
    void* items[128];
    QueueBlock* next; // +0x400
};

struct BlockQueue;
void BSTObjectArenaScrapAlloc_Deallocate(BlockQueue* queue, QueueBlock* block);
void BSTObjectArenaScrapAllocBase_dtor(BlockQueue* queue);

struct BlockQueue {
    void ReleaseBlock(QueueBlock* block)
    {
        QueueBlock* next = block->next;
        if (block == tail) {
            readBlock = 0;
            cursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            cursor = (char*)next;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, block);
        head = next;
    }

    void ReleaseHead()
    {
        QueueBlock* next = head->next;
        if (head == tail) {
            readBlock = 0;
            cursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            cursor = (char*)next;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, head);
        head = next;
    }

    void* allocator;        // +0x00
    QueueBlock* head;       // +0x08
    QueueBlock** tailLink;  // +0x10
    QueueBlock* tail;       // +0x18
    QueueBlock* freeBlocks; // +0x20
    void* readBlock;        // +0x28
    char* cursor;           // +0x30
    uint32_t count;         // +0x38
};

void BSTObjectArena_dtor_TRI(BlockQueue* queue)
{
    while (queue->count) {
        QueueBlock* block = queue->head;
        queue->cursor += 8;
        if (queue->cursor >= (char*)&block->next)
            queue->ReleaseBlock(block);
        --queue->count;
    }
    while (queue->head)
        queue->ReleaseHead();
    queue->tail = 0;
    queue->readBlock = 0;
    queue->cursor = 0;
    queue->tailLink = &queue->head;
    while (queue->freeBlocks) {
        QueueBlock* next = queue->freeBlocks->next;
        BSTObjectArenaScrapAlloc_Deallocate(queue, queue->freeBlocks);
        queue->freeBlocks = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(queue);
}
}   // namespace ns_BSTObjectArena_dtor_TRI

// @f4 0x1406702a0
namespace ns_CSArray_short_dtor {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void CSArray_short_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_CSArray_short_dtor

// @f4 0x1406702e0
namespace ns_CSArray_unsigned_int_dtor {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void CSArray_unsigned_int_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_CSArray_unsigned_int_dtor

// @f4 0x140670340
namespace ns_CSArray_FR2Vect3TC_float_dtor {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void CSArray_FR2Vect3TC_float_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_CSArray_FR2Vect3TC_float_dtor

// @f4 0x1406703a0  bsresource/BSResourceEntryDB.h:1388
namespace ns_BSResource_EntryDB_BSFaceGenDB_FG_DBTraits_dtor {
// Family reference: matched local task-0993; this target has 32 drains, 512 strings, stride 16 and distinct FaceGen bindings.
// src: RTTI identifies BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>; BSFixedString destructor is in official symbols.
// Reference: FNV hkfreelistallocator.cpp reverse destruction. This is a sparse ABI view; large tail offsets are measured from the target, not filler arrays.
class BSFixedString {void* value;public:~BSFixedString();};
struct StringEntry {BSFixedString name;unsigned __int64 field8;};
struct Pool;
struct Drain {void BSResource_EntryBucketQueue_Process_CoordData(Pool**);};
struct Embedded {void* field0;void BSResource_REntryCache_Clear_CoordData();};
struct Pool {
unsigned __int64 field0;
unsigned __int64 field8;
unsigned __int64 field10;
unsigned __int64 field18;
unsigned __int64 field20;
unsigned __int64 field28;
unsigned __int64 field30;
unsigned __int64 field38;
unsigned __int64 field40;
unsigned __int64 field48;
unsigned __int64 field50;
unsigned __int64 field58;
unsigned __int64 field60;
unsigned __int64 field68;
unsigned __int64 field70;
unsigned __int64 field78;
Embedded field80;void* allocation;
void BSResource_EntryDBBase_EmptyLoadQueue_BSFaceGenDB_FG();
Drain& Drains(){return *reinterpret_cast<Drain*>(reinterpret_cast<char*>(this)+0x10600);}
StringEntry* StringEnd(){return reinterpret_cast<StringEntry*>(reinterpret_cast<char*>(this)+0x10508);}
};
void BSResource_DAP_Deallocate(void*);void BSResource_IEntryDB_dtor(void*);
extern void* BSTSingletonSDMBase_pinstanceS_BSFaceGenDB_FG;
extern const unsigned char BSResource_EntryDB_BSFaceGenDB_FG_DBTraits_vftable[];
namespace BSFaceGenDB {namespace FG {struct DBTraits;}}
namespace BSResource {template<class Traits>struct EntryDB {const void* vtable;
unsigned __int64 field8;
unsigned __int64 field10;
unsigned __int64 field18;
unsigned __int64 field20;
unsigned __int64 field28;
unsigned __int64 field30;
unsigned __int64 field38;
unsigned __int64 field40;
unsigned __int64 field48;
unsigned __int64 field50;
unsigned __int64 field58;
unsigned __int64 field60;
unsigned __int64 field68;
unsigned __int64 field70;
unsigned __int64 field78;
unsigned __int64 field80;
unsigned __int64 field88;
unsigned __int64 field90;
unsigned __int64 field98;
unsigned __int64 fielda0;
unsigned __int64 fielda8;
unsigned __int64 fieldb0;
unsigned __int64 fieldb8;
unsigned __int64 fieldc0;
unsigned __int64 fieldc8;
unsigned __int64 fieldd0;
unsigned __int64 fieldd8;
unsigned __int64 fielde0;
unsigned __int64 fielde8;
unsigned __int64 fieldf0;
unsigned __int64 fieldf8;
Pool pool;~EntryDB();};}
template<>BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>::~EntryDB(){vtable=BSResource_EntryDB_BSFaceGenDB_FG_DBTraits_vftable;{Pool* current=&pool;current->BSResource_EntryDBBase_EmptyLoadQueue_BSFaceGenDB_FG();Pool* context=current;for(unsigned __int64 i=32;i;--i)current->Drains().BSResource_EntryBucketQueue_Process_CoordData(&context);BSTSingletonSDMBase_pinstanceS_BSFaceGenDB_FG=0;StringEntry* end=current->StringEnd();for(int i=511;i>=0;--i)(--end)->name.~BSFixedString();current->field80.BSResource_REntryCache_Clear_CoordData();BSResource_DAP_Deallocate(current->allocation);}BSResource_IEntryDB_dtor(this);}
}   // namespace ns_BSResource_EntryDB_BSFaceGenDB_FG_DBTraits_dtor

// @f4 0x140670460  bsresource/BSResourceEntryDB.h:1388
namespace ns_BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits_dtor {
struct Object;
struct Object2;
struct Object4;

struct Object
{
    void* m0;
    uint8_t pad8[0xf8];
    unsigned char m100;
};

struct Object2
{
    uint8_t pad0[0x80];
    unsigned char m80;
    uint8_t pad81[0x7];
    void* m88;
    uint8_t pad90[0x11470];
    unsigned char m11500;
    uint8_t pad11501[0xff];
    unsigned char m11600;
};

struct Object4
{
    uint8_t pad0[0x10];
    unsigned char m10;
};

extern void* BSTSingletonSDMBase_pinstanceS_TRI;
extern uint8_t BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits_vftable[];
void BSResource_EntryBucketQueue_Process_lambda_f09b7d07(void*, void*);
void BSResource_REntryCache_Clear_TRI(void*);
void BSResource_EntryDBBase_EmptyLoadQueue_TRI(void*);
void BSFixedString_dtor(void*);
void BSResource_IEntryDB_dtor(Object*);
void BSResource_DAP_Deallocate(void*);

void BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits_dtor(Object* apArg1)
{
    apArg1->m0 = BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits_vftable;
    Object2* sub2 = (Object2*)&apArg1->m100;
    BSResource_EntryDBBase_EmptyLoadQueue_TRI(sub2);
    __int64 cur;
    {
        void* tmp;
        tmp = sub2;
        cur = 0x20;
        do
        {
            BSResource_EntryBucketQueue_Process_lambda_f09b7d07(&sub2->m11600, &tmp);
            cur = cur - 1;
        } while ((cur) != 0);
    }
    BSTSingletonSDMBase_pinstanceS_TRI = (void*)cur;
    uintptr_t cur2 = (uintptr_t)&sub2->m11500;
    int cur3 = 0x1ff;
    do
    {
        cur2 -= 0x18;
        Object4* sub3 = (Object4*)cur2;
        BSFixedString_dtor(&sub3->m10);
        BSFixedString_dtor(sub3);
        cur3 = cur3 - 1;
    } while ((cur3) >= 0);
    BSResource_REntryCache_Clear_TRI(&sub2->m80);
    BSResource_DAP_Deallocate(sub2->m88);
    BSResource_IEntryDB_dtor(apArg1);
}
}   // namespace ns_BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits_dtor

// @f4 0x140670520  bsresource/BSResourceEntryDB.h:488
namespace ns_BSResource_EntryDBBase_dtor_BSFaceGenDB_FG {
struct ResourcePool;

struct StringRecord
{
    FixedString name;
    uintptr_t recordState;
};

struct PoolLock
{
    uint32_t state;
    uint32_t waiters;
};

struct StringCache
{
    uint8_t cacheHeader[0x80];
    PoolLock lock;
    ResourcePool* pool;
    uint8_t cacheStorage[0xe478];
    StringRecord records[512];
};

void BSFixedString_dtor(FixedString* name);
void BSResource_REntryCache_Clear_CoordData(PoolLock* lock);
void BSResource_DAP_Deallocate(ResourcePool* pool);

void BSResource_EntryDBBase_dtor_BSFaceGenDB_FG(StringCache* cache)
{
    int remaining = (sizeof(cache->records) / sizeof(cache->records[0])) - 1;
    StringRecord* end = cache->records + (sizeof(cache->records) / sizeof(cache->records[0]));
    do
    {
        --end;
        BSFixedString_dtor(&end->name);
    } while (--remaining >= 0);

    BSResource_REntryCache_Clear_CoordData(&cache->lock);
    BSResource_DAP_Deallocate(cache->pool);
}
}   // namespace ns_BSResource_EntryDBBase_dtor_BSFaceGenDB_FG

// @f4 0x140670580  bsresource/BSResourceEntryDB.h:488
namespace ns_BSResource_EntryDBBase_dtor_TRI {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSResource_REntryCache_Clear_TRI(void* self);
extern "C" void BSResource_DAP_Deallocate(void* self);

struct Cls {
    uint8_t unk00[0x80];
    uint8_t unk80[0x8];
    void* ptr88;
};

extern "C" void BSResource_EntryDBBase_dtor_TRI(Cls* self)
{
    uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 0x11500;
    int edi = 0x1FF;
    do {
        rbx -= 0x18;
        BSFixedString_dtor(rbx + 0x10);
        BSFixedString_dtor(rbx);
        --edi;
    } while (edi >= 0);
    BSResource_REntryCache_Clear_TRI(reinterpret_cast<uint8_t*>(self) + 0x80);
    void* p = self->ptr88;
    BSResource_DAP_Deallocate(p);
}
}   // namespace ns_BSResource_EntryDBBase_dtor_TRI

// @f4 0x140670600  facegen/matrixvt.hpp:91
namespace ns_FR2MatrixVTC_float_dtor {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

extern "C" void* imp_Orphan_all_Container_base0_std_QEAAXXZ;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Container {
    void* data;
    void* unk08;
    void* unk10;
};

extern "C" void FR2MatrixVTC_float_dtor(Container* self)
{
    if (self->data == nullptr) {
        return;
    }
    ((void(*)(void*))imp_Orphan_all_Container_base0_std_QEAAXXZ)(self);
    void* ptr = self->data;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, false);
    self->data = nullptr;
    self->unk08 = nullptr;
    self->unk10 = nullptr;
}
}   // namespace ns_FR2MatrixVTC_float_dtor

// @f4 0x1406706d0  bsresource/bsresourceentrycache.h:346
namespace ns_BSResource_REntryCache_dtor_CoordData {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk8;
};

void BSResource_REntryCache_Clear_CoordData(NiAVObject* object);
void BSResource_DAP_Deallocate(void* unk8);

void BSResource_REntryCache_dtor_CoordData(NiAVObject* object)
{
    BSResource_REntryCache_Clear_CoordData(object);
    BSResource_DAP_Deallocate(object->unk8);
}
}   // namespace ns_BSResource_REntryCache_dtor_CoordData

// @f4 0x1406706f0  bsresource/bsresourceentrycache.h:346
namespace ns_BSResource_REntryCache_dtor_TRI {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk8;
};

void BSResource_REntryCache_Clear_TRI(NiAVObject* object);
void BSResource_DAP_Deallocate(void* unk8);

void BSResource_REntryCache_dtor_TRI(NiAVObject* object)
{
    BSResource_REntryCache_Clear_TRI(object);
    BSResource_DAP_Deallocate(object->unk8);
}
}   // namespace ns_BSResource_REntryCache_dtor_TRI

// @f4 0x140670710  bsresource/BSResourceEntryDB.h:351
namespace ns_BSResource_RHandleType_dtor_CoordData {
extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode* apEntry);
extern "C" void BSResource_EntryQueue_Push_CoordData(void* apQueue, EntryNode* apEntry);

struct QueueSlot {
    EntryNode* pHead;
    EntryNode** ppTail;
    uint64_t uiLock;

    void Push(EntryNode* apEntry) {
        BSResource_EntryQueue_Push_CoordData(this, apEntry);
    }
};

struct BucketQueue {
    QueueSlot Buckets[32];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode* apEntry) {
        uint32_t s = uiStep + (32U - 1U);
        Buckets[s & (32U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr {
    uint64_t aHeader[8416];
    BucketQueue ReleaseQueue;
};

extern "C" EntryDBMgr* BSTSingletonSDMBase_pinstanceS_BSFaceGenDB_FG;

struct RHandle {
    EntryNode* pEntry;
    ~RHandle();
};

// src: PC_PDB_2019 0x140670710
RHandle::~RHandle() {
    EntryNode* entry = pEntry;
    if (entry) {
        EntryDBMgr* db = BSTSingletonSDMBase_pinstanceS_BSFaceGenDB_FG;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry)) {
            db->ReleaseQueue.Push(entry);
        }
    }
}
}   // namespace ns_BSResource_RHandleType_dtor_CoordData

// @f4 0x140670770  bsresource/bsresourcestreamer.h:449
namespace ns_BSResource_Streamer_dtor_CoordData {
extern "C" void BSFixedString_dtor(void* self);

extern "C" void BSResource_Streamer_dtor_CoordData(void* self)
{
    int count = 0x1FF;
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x10408;
    do {
        p -= 0x10;
        BSFixedString_dtor(p);
        --count;
    } while (count >= 0);
}
}   // namespace ns_BSResource_Streamer_dtor_CoordData

// @f4 0x1406707b0  bsresource/bsresourcestreamer.h:449
namespace ns_BSResource_Streamer_dtor_TRI {
extern "C" void BSFixedString_dtor(void* self);

struct Element {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void BSResource_Streamer_dtor_TRI(uint8_t* self)
{
    uint8_t* p = self + 0x11400;
    int32_t count = 0x1ff;
    do {
        p -= 0x18;
        BSFixedString_dtor(p + 0x10);
        BSFixedString_dtor(p);
        --count;
    } while (count >= 0);
}
}   // namespace ns_BSResource_Streamer_dtor_TRI

// @f4 0x140670800  VC/vector:899
namespace ns_std_vector_unsigned_char_std_allocator_unsigned_char_dtor {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

extern "C" void* imp_Orphan_all_Container_base0_std_QEAAXXZ;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Container {
    void* data;
    void* unk08;
    void* unk10;
};

extern "C" void std_vector_unsigned_char_std_allocator_unsigned_char_dtor(Container* self)
{
    if (self->data == nullptr) {
        return;
    }
    ((void(*)(void*))imp_Orphan_all_Container_base0_std_QEAAXXZ)(self);
    void* ptr = self->data;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, false);
    self->data = nullptr;
    self->unk08 = nullptr;
    self->unk10 = nullptr;
}
}   // namespace ns_std_vector_unsigned_char_std_allocator_unsigned_char_dtor

// @f4 0x140670870  VC/vector:899
namespace ns_std_vector_float_std_allocator_float_dtor {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

extern "C" void* imp_Orphan_all_Container_base0_std_QEAAXXZ;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Container {
    void* data;
    void* unk08;
    void* unk10;
};

extern "C" void std_vector_float_std_allocator_float_dtor(Container* self)
{
    if (self->data == nullptr) {
        return;
    }
    ((void(*)(void*))imp_Orphan_all_Container_base0_std_QEAAXXZ)(self);
    void* ptr = self->data;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, false);
    self->data = nullptr;
    self->unk08 = nullptr;
    self->unk10 = nullptr;
}
}   // namespace ns_std_vector_float_std_allocator_float_dtor

// @f4 0x1406709f0
namespace ns_FanFgResidualS_dtor {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool a);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;
extern "C" void (*imp_Orphan_all_Container_base0_std_QEAAXXZ)(void* self);


extern "C" void FanFgResidualS_dtor(FanFgResidualS* self)
{
    uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 0x88;
    int edi = 3;
    do {
        rbx -= 0x20;
        if (*reinterpret_cast<void**>(rbx) != nullptr) {
            (imp_Orphan_all_Container_base0_std_QEAAXXZ)(rbx);
            void* rsi = *reinterpret_cast<void**>(rbx);
            if (MemoryManager_Instance_uiinitFence != 2U) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rsi, false);
            *reinterpret_cast<void**>(rbx) = nullptr;
            *reinterpret_cast<void**>(rbx + 8) = nullptr;
            *reinterpret_cast<void**>(rbx + 0x10) = nullptr;
        }
        --edi;
    } while (edi >= 0);
}
}   // namespace ns_FanFgResidualS_dtor

// @f4 0x140670a80
namespace ns_FffTriDiffMorphS_dtor {
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// A BSTArray: the heap block, then the count.  src: modding community (BSTArray layout)
struct HeapArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    // Frees the block and tears both halves down.
    void Destroy()
    {
        if (heap.data) {
            heap.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&heap);
    }
};

// An object whose array sits at +0x10.  src: reasoned name
struct FffTriDiffMorphS {
    char unknown000[0x10];
    HeapArray array;

    void FffTriDiffMorphS_dtor();
};

void BSFixedString_dtor(FffTriDiffMorphS* owner);

// Tears the array down, then runs the base teardown.
void FffTriDiffMorphS::FffTriDiffMorphS_dtor()
{
    array.Destroy();
    BSFixedString_dtor(this);
}
}   // namespace ns_FffTriDiffMorphS_dtor

// @f4 0x140670b30
namespace ns_FffTriMorphS_dtor {
void BSFixedString_dtor();

void FffTriMorphS_dtor(void)
{
    BSFixedString_dtor();
    return;
}
}   // namespace ns_FffTriMorphS_dtor

// @f4 0x140670b40
namespace ns_FffTriStatMorphS_dtor {
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// A BSTArray: the heap block, then the count.  src: modding community (BSTArray layout)
struct HeapArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    // Frees the block and tears both halves down.
    void Destroy()
    {
        if (heap.data) {
            heap.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&heap);
    }
};

// An object whose array sits at +0x18.  src: reasoned name
struct FffTriStatMorphS {
    char unknown000[0x18];
    HeapArray array;

    void FffTriStatMorphS_dtor();
};

void BSFixedString_dtor(FffTriStatMorphS* owner);

// Tears the array down, then runs the base teardown.
void FffTriStatMorphS::FffTriStatMorphS_dtor()
{
    array.Destroy();
    BSFixedString_dtor(this);
}
}   // namespace ns_FffTriStatMorphS_dtor

// @f4 0x140670c10  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_BSFaceGenDB_FG_CoordData_BSFaceGenDB {
// BSStringPool::Entry: a string pool node; only its address is used here. // src: PDB 1.10.155
namespace BSStringPool {
    struct Entry;
}



namespace BSFaceGenDB {
    // Common header of the facegen database entries. // src: PDB 1.10.155
    struct BaseData : BSIntrusiveRefCounted {
        BSFixedString Name;
    };

    namespace FG {
        // Coordinate-morph entry of the facegen database. // src: PDB 1.10.155
        struct CoordData : BaseData {
            FanFgFileDataS Data;
        };
    }
}

// BSTSmartPointer<BSFaceGenDB::FG::CoordData, BSTSmartPointerIntrusiveRefCount>. // src: PDB 1.10.155
struct BSTSmartPointer {
    BSFaceGenDB::FG::CoordData* pPtr;
    BSTSmartPointer& operator=(const BSTSmartPointer& aRhs);
};

// ~FanFgFileDataS. // src: PDB 1.10.155
void FanFgFileDataS_dtor(FanFgFileDataS* aThis);

// ~BSFixedString. // src: PDB 1.10.155
void BSFixedString_dtor(BSFixedString* aThis);

// MemoryManager::UpdateInitState. // src: PDB 1.10.155
void MemoryManager_UpdateInitState(unsigned char* aCbuffer, unsigned int* aFence);

// MemoryManager::Deallocate. // src: PDB 1.10.155
void MemoryManager_Deallocate(unsigned char* aCbuffer, void* aMemory, bool aFree);

// MemoryManager::Instance's static buffer (cbuffer) and init fence (uiinitFence). // src: PDB 1.10.155
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

BSTSmartPointer& BSTSmartPointer::operator=(const BSTSmartPointer& aRhs)
{
    BSFaceGenDB::FG::CoordData* pPtr = aRhs.pPtr;
    BSFaceGenDB::FG::CoordData* pOld = this->pPtr;

    if (pPtr != pOld) {
        if (pPtr != nullptr)
            _InterlockedIncrement(reinterpret_cast<long*>(&pPtr->uiRefCount));
        this->pPtr = pPtr;
        if (pOld != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount)) == 0) {
            // Last reference released: destroy the payload, the name, then free the object.
            FanFgFileDataS_dtor(&pOld->Data);
            BSFixedString_dtor(&pOld->Name);
            if (MemoryManager_Instance_uiinitFence != 2u)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pOld, false);
        }
    }
    return *this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSFaceGenDB_FG_CoordData_BSFaceGenDB

// @f4 0x140670c90  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_BSFaceGenDB_FG_CoordData_BSFaceGenDB_2 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void FanFgFileDataS_dtor(void* ptr);
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void** BSTSmartPointer_operator_assign_BSFaceGenDB_FG_CoordData_BSFaceGenDB_2(void** self, long* apRhs) {
    long* old = static_cast<long*>(*self);
    if (apRhs != old) {
        if (apRhs != nullptr) {
            _InterlockedIncrement(apRhs);
        }
        *self = apRhs;
        if (old != nullptr && _InterlockedDecrement(old) == 0) {
            uint8_t* p = reinterpret_cast<uint8_t*>(old);
            FanFgFileDataS_dtor(p + 16);
            BSFixedString_dtor(p + 8);
            HeapFree(old);
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSFaceGenDB_FG_CoordData_BSFaceGenDB_2

// @f4 0x140670d10  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_BSFaceGenDB_TRI_TriData_BSFaceGenDB {
struct Counted {
    uint32_t refCount;
};

struct Handle {
    Counted* pointer;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void BSFaceGenDB_TRI_TriData_dtor(Counted* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Reference-counted handle assignment: shares the other handle's object and releases the old one.
Handle* BSTSmartPointer_operator_assign_BSFaceGenDB_TRI_TriData_BSFaceGenDB(Handle* handle, Handle* aRhs)
{
    Counted* incoming = aRhs->pointer;
    Counted* previous = handle->pointer;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(reinterpret_cast<long*>(&incoming->refCount));
        handle->pointer = incoming;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            BSFaceGenDB_TRI_TriData_dtor(previous);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(previous, false);
        }
    }
    return handle;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSFaceGenDB_TRI_TriData_BSFaceGenDB

// @f4 0x140670d90  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_BSFaceGenDB_TRI_TriData_BSFaceGenDB_2 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BSFaceGenDB_TRI_TriData_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void** BSTSmartPointer_operator_assign_BSFaceGenDB_TRI_TriData_BSFaceGenDB_2(void** self, long* apRhs) {
    long* old = static_cast<long*>(*self);
    if (apRhs != old) {
        if (apRhs != nullptr) {
            _InterlockedIncrement(apRhs);
        }
        *self = apRhs;
        if (old != nullptr && _InterlockedDecrement(old) == 0) {
            BSFaceGenDB_TRI_TriData_dtor(old);
            HeapFree(old);
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSFaceGenDB_TRI_TriData_BSFaceGenDB_2

// @f4 0x140670e00  gamebryo/corelibs/nimain/nismartpointer.h:155
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_BSFaceGenMorphData_operator_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}

// @f4 0x140670e40  bsresource/BSResourceEntryDB.h:353
namespace ns_BSResource_RHandleType_operator_assign_CoordData {
// src: PC_PDB_2019 0x140670e40

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer { public: T* p; };
namespace BSFaceGenDB { namespace FG { class CoordData; struct DBTraits {}; } }

namespace BSResource {

struct EntryBase {
    uint32_t uiNameFile;
    uint32_t uiNameExt;
    uint32_t uiNameDir;
    uint32_t uiCtrl;
    void* pStream;
};

struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* apEntry);
};

template <class T, class CArgs>
class Entry : public EntryBase {
public:
    Entry* pNext;
    T Data;
    uint32_t UserFlags;
};

template <class EntryT>
class EntryQueue {
public:
    void Push(EntryT* apEntry);
    EntryT* pHead;
    EntryT** ppTail;
    uint64_t uiLock;
};

template <class EntryT, uint32_t N>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[N];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (N - 1U);
        Buckets[s & (N - 1U)].Push(apEntry);
    }
};

template <class Traits, class DB>
struct EntryDBTraits {
    struct CArgs {};
};

struct StreamerSlot16 {
    uint64_t aWords[2];
};

class IEntryDB {
public:
    virtual ~IEntryDB();
    StreamerSlot16 aNotifyState[15];
    uint64_t uiNotifyTail;
};

template <class Traits>
class EntryDB : public IEntryDB {
public:
    typedef Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData, BSTSmartPointerIntrusiveRefCount>, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs> EntryType;
    StreamerSlot16 aStreamerState[4192];
    EntryBucketQueue<EntryType, 32> ReleaseQueue;
};

template <class EntryT, class DB>
class RHandleType {
public:
    mutable EntryT* pEntry;
    RHandleType& operator=(EntryT* apRhs);
    RHandleType& operator=(const RHandleType& arRhs);
};

} // namespace BSResource

extern "C" BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSFaceGenDB_FG;

namespace BSResource {

template <>
RHandleType<
    Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData, BSTSmartPointerIntrusiveRefCount>, EntryDBTraits<BSFaceGenDB::FG::DBTraits, EntryDB<BSFaceGenDB::FG::DBTraits> >::CArgs>,
    EntryDB<BSFaceGenDB::FG::DBTraits>
>& RHandleType<
    Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData, BSTSmartPointerIntrusiveRefCount>, EntryDBTraits<BSFaceGenDB::FG::DBTraits, EntryDB<BSFaceGenDB::FG::DBTraits> >::CArgs>,
    EntryDB<BSFaceGenDB::FG::DBTraits>
>::operator=(Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData, BSTSmartPointerIntrusiveRefCount>, EntryDBTraits<BSFaceGenDB::FG::DBTraits, EntryDB<BSFaceGenDB::FG::DBTraits> >::CArgs>* apRhs) {
    typedef Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData, BSTSmartPointerIntrusiveRefCount>, EntryDBTraits<BSFaceGenDB::FG::DBTraits, EntryDB<BSFaceGenDB::FG::DBTraits> >::CArgs> EntryT;
    EntryT* old = pEntry;
    if (apRhs != old) {
        pEntry = apRhs;
        if (old) {
            EntryDB<BSFaceGenDB::FG::DBTraits>* db = BSTSingletonSDMBase_pinstanceS_BSFaceGenDB_FG;
            if (EntryDBBaseUtil::ReleaseEntryAction(old)) {
                db->ReleaseQueue.Push(old);
            }
        }
    }
    return *this;
}

} // namespace BSResource
}   // namespace ns_BSResource_RHandleType_operator_assign_CoordData

// @f4 0x140670ec0  bsresource/BSResourceEntryDB.h:353
namespace ns_BSResource_RHandleType_operator_assign_BSFaceGenDB {
// src: PC_PDB_2019 0x140670ec0

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer { public: T* p; };
namespace BSFaceGenDB { namespace TRI { class TriData; struct DBTraits {}; } }

namespace BSResource {

struct EntryBase {
    uint32_t uiNameFile;
    uint32_t uiNameExt;
    uint32_t uiNameDir;
    uint32_t uiCtrl;
    void* pStream;
};

struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* apEntry);
};

template <class T, class CArgs>
class Entry : public EntryBase {
public:
    Entry* pNext;
    T Data;
    uint32_t UserFlags;
};

template <class EntryT>
class EntryQueue {
public:
    void Push(EntryT* apEntry);
    EntryT* pHead;
    EntryT** ppTail;
    uint64_t uiLock;
};

template <class EntryT, uint32_t N>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[N];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (N - 1U);
        Buckets[s & (N - 1U)].Push(apEntry);
    }
};

template <class Traits, class DB>
struct EntryDBTraits {
    struct CArgs {};
};

struct StreamerSlot16 {
    uint64_t aWords[2];
};

class IEntryDB {
public:
    virtual ~IEntryDB();
    StreamerSlot16 aNotifyState[15];
    uint64_t uiNotifyTail;
};

template <class Traits>
class EntryDB : public IEntryDB {
public:
    typedef Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData, BSTSmartPointerIntrusiveRefCount>, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs> EntryType;
    StreamerSlot16 aStreamerState[4448];
    EntryBucketQueue<EntryType, 32> ReleaseQueue;
};

template <class EntryT, class DB>
class RHandleType {
public:
    mutable EntryT* pEntry;
    RHandleType& operator=(EntryT* apRhs);
    RHandleType& operator=(const RHandleType& arRhs);
};

} // namespace BSResource

extern "C" BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>* BSTSingletonSDMBase_pinstanceS_TRI;

namespace BSResource {

template <>
RHandleType<
    Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData, BSTSmartPointerIntrusiveRefCount>, EntryDBTraits<BSFaceGenDB::TRI::DBTraits, EntryDB<BSFaceGenDB::TRI::DBTraits> >::CArgs>,
    EntryDB<BSFaceGenDB::TRI::DBTraits>
>& RHandleType<
    Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData, BSTSmartPointerIntrusiveRefCount>, EntryDBTraits<BSFaceGenDB::TRI::DBTraits, EntryDB<BSFaceGenDB::TRI::DBTraits> >::CArgs>,
    EntryDB<BSFaceGenDB::TRI::DBTraits>
>::operator=(Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData, BSTSmartPointerIntrusiveRefCount>, EntryDBTraits<BSFaceGenDB::TRI::DBTraits, EntryDB<BSFaceGenDB::TRI::DBTraits> >::CArgs>* apRhs) {
    typedef Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData, BSTSmartPointerIntrusiveRefCount>, EntryDBTraits<BSFaceGenDB::TRI::DBTraits, EntryDB<BSFaceGenDB::TRI::DBTraits> >::CArgs> EntryT;
    EntryT* old = pEntry;
    if (apRhs != old) {
        pEntry = apRhs;
        if (old) {
            EntryDB<BSFaceGenDB::TRI::DBTraits>* db = BSTSingletonSDMBase_pinstanceS_TRI;
            if (EntryDBBaseUtil::ReleaseEntryAction(old)) {
                db->ReleaseQueue.Push(old);
            }
        }
    }
    return *this;
}

} // namespace BSResource
}   // namespace ns_BSResource_RHandleType_operator_assign_BSFaceGenDB

// @f4 0x140670f40  bsresource/BSResourceEntryDB.h:444
namespace ns_BSResource_EntryDBTraits_CArgs_operator_assign_BSFaceGenDB_FG {

void BSFixedString_operator_assign(RefPtr* self, const RefPtr* rhs);

struct FlaggedHolder {
    uint8_t flag;
    RefPtr ref;
};

FlaggedHolder* BSResource_EntryDBTraits_CArgs_operator_assign_BSFaceGenDB(FlaggedHolder* self, const FlaggedHolder* arRhs)
{
    self->flag = arRhs->flag;
    BSFixedString_operator_assign(&self->ref, &arRhs->ref);
    return self;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_operator_assign_BSFaceGenDB_FG

// @f4 0x1406712b0  shared/facegen/BSFaceGenDB.cpp:510
namespace ns_BSFaceGenDB_OutputDataInfoFunctor_operator_call_CoordData {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    Object3* m20; // +0x20
};

struct Object3
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    unsigned char m10; // +0x10
};

struct Object4
{
    uint8_t pad0[0x208];
    void* m208; // +0x208
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BSsprintf_char_uint64(void*, int, const char*, int, void*);
void* FanFgFileDataS_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* NiBinaryStream_PutS(void*, void*);
void* BSFixedString_dtor(void*);
void* BSFixedString_QString(void*, void*, Object*);

int BSFaceGenDB_OutputDataInfoFunctor_operator_call_CoordData(Object4* apArg1, void* apArg2, Object* arHandle)
{
    Object3* value3 = arHandle->m0->m20;
    if (arHandle->m0->m20 != 0)
    {
        void* value2 = arHandle->m0->m20;
        _InterlockedIncrement((long*)&arHandle->m0->m20->m0);
        value3 = (Object3*)value2;
    }
    void* result = BSFixedString_QString(&value3->m8, apArg2, arHandle);
    BSsprintf_char_uint64(apArg1, 0x208, "\011%3u\011%s\015\012", value3->m0 - 1, result);
    NiBinaryStream_PutS(apArg1->m208, apArg1);
    if (_InterlockedDecrement((long*)&value3->m0) == 0)
    {
        FanFgFileDataS_dtor(&value3->m10);
        BSFixedString_dtor(&value3->m8);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value3, 0);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSFaceGenDB_OutputDataInfoFunctor_operator_call_CoordData

// @f4 0x140671370  shared/facegen/BSFaceGenDB.cpp:503
namespace ns_BSFaceGenDB_OutputDataInfoFunctor_operator_call_TRI {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    Object3* m20; // +0x20
};

struct Object3
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};

struct Object4
{
    uint8_t pad0[0x208];
    void* m208; // +0x208
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BSsprintf_char_uint64(void*, int, const char*, int, void*);
void* BSFaceGenDB_TRI_TriData_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* NiBinaryStream_PutS(void*, void*);
void* BSFixedString_QString(void*, void*, Object*);

int BSFaceGenDB_OutputDataInfoFunctor_operator_call_TRI(Object4* apArg1, void* apArg2, Object* arHandle)
{
    Object3* value3 = arHandle->m0->m20;
    if (arHandle->m0->m20 != 0)
    {
        void* value2 = arHandle->m0->m20;
        _InterlockedIncrement((long*)&arHandle->m0->m20->m0);
        value3 = (Object3*)value2;
    }
    void* result = BSFixedString_QString(&value3->m8, apArg2, arHandle);
    BSsprintf_char_uint64(apArg1, 0x208, "\011%3u\011%s\015\012", value3->m0 - 1, result);
    NiBinaryStream_PutS(apArg1->m208, apArg1);
    if (_InterlockedDecrement((long*)&value3->m0) == 0)
    {
        BSFaceGenDB_TRI_TriData_dtor(value3);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value3, 0);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSFaceGenDB_OutputDataInfoFunctor_operator_call_TRI

// @f4 0x140671410
namespace ns_BSResource_EntryDB_BSFaceGenDB_FG_DBTraits_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSResource_EntryDB_BSFaceGenDB_FG_DBTraits_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSResource_EntryDB_BSFaceGenDB_FG_DBTraits_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BSResource_EntryDB_BSFaceGenDB_FG_DBTraits_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSResource_EntryDB_BSFaceGenDB_FG_DBTraits_scalar_deleting_dtor

// @f4 0x140671470
namespace ns_BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits_scalar_deleting_dtor

// @f4 0x1406714d0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_BSFaceGenDB_FG(void* apArg1, int apArg2)
{
    BSFixedString_dtor((char*)apArg1 + 8, apArg2);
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

// @f4 0x140671530
namespace ns_FanFgResidualS_scalar_deleting_dtor {
struct MemoryManager;
struct FanFgResidualS;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);
void FanFgResidualS_dtor(FanFgResidualS* resource);

struct FanFgResidualS
{
    FanFgResidualS* FanFgResidualS_scalar_deleting_dtor(uint32_t deletionFlags);
};

FanFgResidualS* FanFgResidualS::FanFgResidualS_scalar_deleting_dtor(uint32_t deletionFlags)
{
    FanFgResidualS_dtor(this);
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_FanFgResidualS_scalar_deleting_dtor

// @f4 0x140671590
namespace ns_FffTriDiffMorphS_scalar_deleting_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    uint8_t pad18[0x8];
    int m20; // +0x20
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, Object*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*, int);
void* BSTArrayHeapAllocator_dtor(void*);
void* BSFixedString_dtor(Object*);

Object* FffTriDiffMorphS_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->m10 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->m10, apArg2);
        apArg1->m20 = 0;
    }
    BSTArrayBase_dtor(&apArg1->m20);
    BSTArrayHeapAllocator_dtor(&apArg1->m10);
    BSFixedString_dtor(apArg1);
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
}   // namespace ns_FffTriDiffMorphS_scalar_deleting_dtor

// @f4 0x140671620
namespace ns_FffTriStatMorphS_scalar_deleting_dtor {
struct FffTriStatMorphS_scalar_deleting_dtor_Array {
    void* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
};

struct FffTriStatMorphS {
    void* label;
    uint8_t base[0x10];
    FffTriStatMorphS_scalar_deleting_dtor_Array array;
};

void BSTArrayHeapAllocator_Deallocate(FffTriStatMorphS_scalar_deleting_dtor_Array* array);
void BSTArrayBase_dtor(uint32_t* size);
void BSTArrayHeapAllocator_dtor(FffTriStatMorphS_scalar_deleting_dtor_Array* array);
void BSFixedString_dtor(void* name);
void MemoryManager_UpdateInitState(void* pool, void* flag);
void MemoryManager_Deallocate(void* pool, void* block, int alignment);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

// Scalar deleting destructor: frees the array storage, tears down its members and the name, and releases the object on request.
FffTriStatMorphS* FffTriStatMorphS_scalar_deleting_dtor(FffTriStatMorphS* object, uint32_t flags)
{
    if (object->array.data) {
        BSTArrayHeapAllocator_Deallocate(&object->array);
        object->array.size = 0;
    }
    BSTArrayBase_dtor(&object->array.size);
    BSTArrayHeapAllocator_dtor(&object->array);
    BSFixedString_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_FffTriStatMorphS_scalar_deleting_dtor

// @f4 0x140671710  bsresource/bsresourcestreamer.h:365
namespace ns_BSResource_Streamer_AcquireEntry_CoordData {
void BSFixedString_operator_assign(uint64_t, uint64_t);

uint64_t BSResource_Streamer_AcquireEntry_CoordData(int64_t self,int64_t apReq,uint8_t *arArgs)

{
  uint64_t value1;
  int64_t value2;

  value1 = *(uint64_t *)(apReq + 0x38);
  value2 = (((((apReq - self) + -0x2000) >> 6) & 0xffffffffU) + 0xe40) * 0x10;
  *arArgs = *(uint8_t *)(value2 + self);
  BSFixedString_operator_assign((uint64_t)(arArgs + 8),(uint64_t)(value2 + self + 8));
  *(uint64_t *)(apReq + 0x38) = 0;
  return value1;
}
}   // namespace ns_BSResource_Streamer_AcquireEntry_CoordData

// @f4 0x140671770  bsresource/bsresourceentrycache.h:534
namespace ns_BSResource_REntryCache_AcquireIfAvail_BSTSmartPointer {
static __forceinline long Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}

struct Lock;

extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void* __fastcall BSResource_REntryCache_AcquireIfAvailImpl_BSTSmartPointer(Lock* self, void* arg);
}

struct Lock {
    VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
#ifdef __clang__
    void* WithReadLock(void*) __asm__("?WithReadLock@Lock@ns_BSResource_REntryCache_AcquireIfAvail_BSTSmartPointer@@QEAAXPEAX@Z");
#else
    void WithReadLock(void* arg);
#endif
};

#ifdef __clang__
void* Lock::WithReadLock(void* arg) {
    LockRead();
    void* entry = BSResource_REntryCache_AcquireIfAvailImpl_BSTSmartPointer(this, arg);
    _InterlockedDecrement(&lock.v);
    return entry;
}
#else
void Lock::WithReadLock(void* arg) {
    LockRead();
    BSResource_REntryCache_AcquireIfAvailImpl_BSTSmartPointer(this, arg);
    _InterlockedDecrement(&lock.v);
}
#endif
}   // namespace ns_BSResource_REntryCache_AcquireIfAvail_BSTSmartPointer

// @f4 0x140671820  bsresource/bsresourceentrycache.h:254
namespace ns_BSResource_REntryCache_AcquireIfAvailImpl_BSTSmartPointer {
struct Key {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    bool operator==(const Key& o) const {
        uint64_t x = ((uint64_t)b << 32) | a;
        uint64_t y = ((uint64_t)o.b << 32) | o.a;
        return (y == x) & (o.c == c);
    }
};

extern "C" {
extern uint8_t BSResource_REntryCache_deadbeef_CoordData[];
Key** BSResource_REntryCache_Search_CoordData(void* self, const Key* key, void* sentinel);
#ifdef __clang__
void* BSResource_Entry_ReplicateIfAvailable_CoordData(void* node);
#else
uint32_t BSResource_Entry_ReplicateIfAvailable_CoordData(void* node);
#endif
}

// Looks up a 12-byte key in a tree against a sentinel and dispatches an action on exact match.
// src: reasoned name
#ifdef __clang__
void* LookupAndApply(void*, const Key*)
    __asm__("?LookupAndApply@ns_BSResource_REntryCache_AcquireIfAvailImpl_BSTSmartPointer@@YAIPEAXPEBUKey@1@@Z");
void* LookupAndApply(void* self, const Key* key) {
#else
uint32_t LookupAndApply(void* self, const Key* key) {
#endif
    Key** p = BSResource_REntryCache_Search_CoordData(self, key, BSResource_REntryCache_deadbeef_CoordData);
    if (p && *p && *p != (Key*)BSResource_REntryCache_deadbeef_CoordData) {
        if (*key == **p) {
            return BSResource_Entry_ReplicateIfAvailable_CoordData(*p);
        }
    }
    return 0;
}
}   // namespace ns_BSResource_REntryCache_AcquireIfAvailImpl_BSTSmartPointer

// @f4 0x1406718a0  bsresource/bsresourceentrycache.h:548
namespace ns_BSResource_REntryCache_AcquireIfAvailOrBusy_BSTSmartPointer {
static __forceinline long Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}

struct Lock;

extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
#ifdef __clang__
    void* __fastcall BSResource_REntryCache_AcquireIfAvailOrBusyImpl_BSTSmartPointer(Lock* self, void* arg);
#else
    void __fastcall BSResource_REntryCache_AcquireIfAvailOrBusyImpl_BSTSmartPointer(Lock* self, void* arg);
#endif
}

struct Lock {
    VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
#ifdef __clang__
    void* WithReadLock(void*) __asm__("?WithReadLock@Lock@ns_BSResource_REntryCache_AcquireIfAvailOrBusy_BSTSmartPointer@@QEAAXPEAX@Z");
#else
    void WithReadLock(void* arg);
#endif
};

#ifdef __clang__
void* Lock::WithReadLock(void* arg) {
    LockRead();
    void* entry = BSResource_REntryCache_AcquireIfAvailOrBusyImpl_BSTSmartPointer(this, arg);
    _InterlockedDecrement(&lock.v);
    return entry;
}
#else
void Lock::WithReadLock(void* arg) {
    LockRead();
    BSResource_REntryCache_AcquireIfAvailOrBusyImpl_BSTSmartPointer(this, arg);
    _InterlockedDecrement(&lock.v);
}
#endif
}   // namespace ns_BSResource_REntryCache_AcquireIfAvailOrBusy_BSTSmartPointer

// @f4 0x140671950  bsresource/bsresourceentrycache.h:275
namespace ns_BSResource_REntryCache_AcquireIfAvailOrBusyImpl_BSTSmartPointer {
struct Key {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    bool operator==(const Key& o) const {
        uint64_t x = ((uint64_t)b << 32) | a;
        uint64_t y = ((uint64_t)o.b << 32) | o.a;
        return (y == x) & (o.c == c);
    }
};

extern "C" {
extern uint8_t BSResource_REntryCache_deadbeef_CoordData[];
Key** BSResource_REntryCache_Search_CoordData(void* self, const Key* key, void* sentinel);
#ifdef __clang__
void* BSResource_Entry_ReplicateIfAvailableOrBusy_BSTSmartPointer(void* node);
#else
uint32_t BSResource_Entry_ReplicateIfAvailableOrBusy_BSTSmartPointer(void* node);
#endif
}

// Looks up a 12-byte key in a tree against a sentinel and dispatches an action on exact match.
// src: reasoned name
#ifdef __clang__
void* LookupAndApply(void*, const Key*)
    __asm__("?LookupAndApply@ns_BSResource_REntryCache_AcquireIfAvailOrBusyImpl_BSTSmartPointer@@YAIPEAXPEBUKey@1@@Z");
void* LookupAndApply(void* self, const Key* key) {
#else
uint32_t LookupAndApply(void* self, const Key* key) {
#endif
    Key** p = BSResource_REntryCache_Search_CoordData(self, key, BSResource_REntryCache_deadbeef_CoordData);
    if (p && *p && *p != (Key*)BSResource_REntryCache_deadbeef_CoordData) {
        if (*key == **p) {
            return BSResource_Entry_ReplicateIfAvailableOrBusy_BSTSmartPointer(*p);
        }
    }
    return 0;
}
}   // namespace ns_BSResource_REntryCache_AcquireIfAvailOrBusyImpl_BSTSmartPointer

// @f4 0x1406719d0  bsresource/bsresourceentrycache.h:562
namespace ns_BSResource_REntryCache_AcquireIfExist_CoordData {
static __forceinline long Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}

struct Lock;

extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_AcquireIfExistImpl_CoordData(Lock* self, void* arg);
}

struct Lock {
    VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock(void* arg);
};

void Lock::WithReadLock(void* arg) {
    LockRead();
    BSResource_REntryCache_AcquireIfExistImpl_CoordData(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace ns_BSResource_REntryCache_AcquireIfExist_CoordData

// @f4 0x140671a80  bsresource/bsresourceentrycache.h:562
namespace ns_BSResource_REntryCache_AcquireIfExist_TRI {
static __forceinline long Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}

struct Lock;

extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_AcquireIfExistImpl_TRI(Lock* self, void* arg);
}

struct Lock {
    VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock(void* arg);
};

void Lock::WithReadLock(void* arg) {
    LockRead();
    BSResource_REntryCache_AcquireIfExistImpl_TRI(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace ns_BSResource_REntryCache_AcquireIfExist_TRI

// @f4 0x140671b30  bsresource/bsresourceentrycache.h:296
namespace ns_BSResource_REntryCache_AcquireIfExistImpl_CoordData {
struct Key
{
    uint32_t lo;    // 00
    uint32_t hi;    // 04
    uint32_t extra; // 08

    uint64_t Wide() const { return ((uint64_t)hi << 32) | lo; }
    bool operator==(const Key& a_rhs) const { return (Wide() == a_rhs.Wide()) & (extra == a_rhs.extra); }
};

struct Entry
{
    Key key;                // 00
    volatile long refCount; // 0C
};

extern Entry BSResource_REntryCache_deadbeef_CoordData;

Entry** BSResource_REntryCache_Search_CoordData(void* a_map, const Key* a_key, Entry* a_sentinel);

Entry* BSResource_REntryCache_AcquireIfExistImpl_CoordData(void* a_map, const Key* arID)
{
    Entry* result = 0;
    Entry** slot = BSResource_REntryCache_Search_CoordData(a_map, arID, &BSResource_REntryCache_deadbeef_CoordData);
    if (slot) {
        Entry* entry = *slot;
        if (entry && entry != &BSResource_REntryCache_deadbeef_CoordData && entry->key == *arID) {
            _InterlockedIncrement(&entry->refCount);
            _mm_mfence();
            result = entry;
        }
    }
    return result;
}
}   // namespace ns_BSResource_REntryCache_AcquireIfExistImpl_CoordData

// @f4 0x140671bb0  bsresource/bsresourceentrycache.h:296
namespace ns_BSResource_REntryCache_AcquireIfExistImpl_TRI {
struct Key
{
    uint32_t lo;    // 00
    uint32_t hi;    // 04
    uint32_t extra; // 08

    uint64_t Wide() const { return ((uint64_t)hi << 32) | lo; }
    bool operator==(const Key& a_rhs) const { return (Wide() == a_rhs.Wide()) & (extra == a_rhs.extra); }
};

struct Entry
{
    Key key;                // 00
    volatile long refCount; // 0C
};

extern Entry BSResource_REntryCache_deadbeef_TRI;

Entry** BSResource_REntryCache_Search_TRI(void* a_map, const Key* a_key, Entry* a_sentinel);

Entry* BSResource_REntryCache_AcquireIfExistImpl_TRI(void* a_map, const Key* arID)
{
    Entry* result = 0;
    Entry** slot = BSResource_REntryCache_Search_TRI(a_map, arID, &BSResource_REntryCache_deadbeef_TRI);
    if (slot) {
        Entry* entry = *slot;
        if (entry && entry != &BSResource_REntryCache_deadbeef_TRI && entry->key == *arID) {
            _InterlockedIncrement(&entry->refCount);
            _mm_mfence();
            result = entry;
        }
    }
    return result;
}
}   // namespace ns_BSResource_REntryCache_AcquireIfExistImpl_TRI

// @f4 0x140671c30  bsresource/bsresourceentrycache.h:92
namespace ns_BSResource_REntryCache_AcquireReadCtrl_CoordData {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

void BSResource_REntryCache_AcquireReadCtrl_CoordData(Ctrl* apCtrl, BSSafeSleep& arSleeper)
{
	long iExpected = apCtrl->iValue & 0x7fffffff;
	long iOld;
	while ((iOld = apCtrl->CompareExchange(iExpected, iExpected + 1)) != iExpected)
	{
		if (iOld < 0)
		{
			arSleeper.Wait();
			iExpected = apCtrl->iValue;
		}
		else
			iExpected = iOld;
		iExpected &= 0x7fffffff;
	}
}
}   // namespace ns_BSResource_REntryCache_AcquireReadCtrl_CoordData

// @f4 0x140671cc0  bsresource/bsresourceentrycache.h:92
namespace ns_BSResource_REntryCache_AcquireReadCtrl_TRI {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

void BSResource_REntryCache_AcquireReadCtrl_TRI(Ctrl* apCtrl, BSSafeSleep& arSleeper)
{
	long iExpected = apCtrl->iValue & 0x7fffffff;
	long iOld;
	while ((iOld = apCtrl->CompareExchange(iExpected, iExpected + 1)) != iExpected)
	{
		if (iOld < 0)
		{
			arSleeper.Wait();
			iExpected = apCtrl->iValue;
		}
		else
			iExpected = iOld;
		iExpected &= 0x7fffffff;
	}
}
}   // namespace ns_BSResource_REntryCache_AcquireReadCtrl_TRI

// @f4 0x140671d50  bsresource/bsresourceentrycache.h:167
namespace ns_BSResource_REntryCache_AcquireWriteCtrl_CoordData {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

void BSResource_REntryCache_AcquireWriteCtrl_CoordData(Ctrl* apCtrl, BSSafeSleep& arSleeper)
{
	while (apCtrl->CompareExchange(0, 0x80000000) != 0)
		arSleeper.Wait();
	_mm_mfence();
}
}   // namespace ns_BSResource_REntryCache_AcquireWriteCtrl_CoordData

// @f4 0x140671dd0  bsresource/bsresourceentrycache.h:167
namespace ns_BSResource_REntryCache_AcquireWriteCtrl_TRI {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

void BSResource_REntryCache_AcquireWriteCtrl_TRI(Ctrl* apCtrl, BSSafeSleep& arSleeper)
{
	while (apCtrl->CompareExchange(0, 0x80000000) != 0)
		arSleeper.Wait();
	_mm_mfence();
}
}   // namespace ns_BSResource_REntryCache_AcquireWriteCtrl_TRI

// @f4 0x140671f50  bscore/BSTArray.inl:602
namespace ns_BSTArray_Add_BSFaceGenDB {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<48>> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// The allocator of a BSTSmallArray with room for 48 bytes in place: the top bit of the capacity word says the items
// are in the local buffer.  src: RTTI (BSTSmallArrayHeapAllocator)
struct Unknown_Allocator {
    uint32_t capacity;
    union {
        void* heapData;
        uint64_t localData[6];
    };
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<48>>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_Allocator* allocator;
};

struct Unknown_Field {
    void* unk00;
};

void BSFixedString_ctor_3(Unknown_Field* field, Unknown_Field* other) throw();

// An item of the array; moving it leaves the source empty.
struct Unknown_Item {
    Unknown_Item(Unknown_Item&& other)
    {
        unk00 = other.unk00;
        other.unk00 = nullptr;
        BSFixedString_ctor_3(&unk08, &other.unk08);
        unk10 = other.unk10;
        other.unk10 = 0xffffffff;
    }

    void* unk00;
    Unknown_Field unk08;
    uint32_t unk10;
};

// A BSTSmallArray of 24-byte items.
class Unknown {
public:
    Unknown_Item* Data()
    {
        void* items;
        if (allocator.capacity & 0x80000000) {
            items = &allocator.heapData;
        } else {
            items = allocator.heapData;
        }
        return static_cast<Unknown_Item*>(items);
    }

    uint32_t BSTArray_Add_BSFaceGenDB(Unknown_Item& item);

    Unknown_Allocator allocator;
    BSTArrayBase base;
};

// Adds an item at the end, moving it in; returns its index.
uint32_t Unknown::BSTArray_Add_BSFaceGenDB(Unknown_Item& amValue)
{
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity & 0x7fffffff, 24);
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (Data() + index) Unknown_Item(static_cast<Unknown_Item&&>(amValue));
    return index;
}
}   // namespace ns_BSTArray_Add_BSFaceGenDB

// @f4 0x140672000  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_Add_CoordData {
void** BSTObjectArena_Reserve_CoordData(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_Add_CoordData(PointerBlockPool* pool, void* const* arElem)
{
    void** slot = BSTObjectArena_Reserve_CoordData(pool);
    if (slot)
        *slot = *arElem;
    return pool->count - 1;
}
}   // namespace ns_BSTObjectArena_Add_CoordData

// @f4 0x140672030  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_Add_TRI {
void** BSTObjectArena_Reserve_TRI(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_Add_TRI(PointerBlockPool* pool, void* const* arElem)
{
    void** slot = BSTObjectArena_Reserve_TRI(pool);
    if (slot)
        *slot = *arElem;
    return pool->count - 1;
}
}   // namespace ns_BSTObjectArena_Add_TRI

// @f4 0x140672060  bscore/bstlocklessqueue.h:218
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_CoordData {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueItem;

// Lock-free ring of 1024 item pointers: writers reserve a slot, fill it, then advance the commit index
// over every filled slot.
struct ItemRing
{
    QueueItem* slots[0x400];
    uint8_t pad2000[0x80];
    volatile long readIndex;     // 0x2080
    uint8_t pad2084[0x7c];
    volatile long commitIndex;   // 0x2100
    uint8_t pad2104[0x7c];
    volatile long reserveIndex;  // 0x2180
};

// Adds an item, waiting while the ring is full.
void BSTLocklessQueue_PtrMultiProdCons_Add_CoordData(ItemRing* ring, QueueItem* apElement)
{
    long reserved = ring->reserveIndex;
    for (;;)
    {
        long next = reserved + 1;
        if (((ring->readIndex ^ next) & 0x3ff) == 0)
        {
            Sleep(0);
            reserved = ring->reserveIndex;
        }
        else if (_InterlockedCompareExchange(&ring->reserveIndex, next, reserved) == reserved)
        {
            break;
        }
        else
        {
            reserved = ring->reserveIndex;
        }
    }
    ring->slots[reserved & 0x3ff] = apElement;

    long committed = ring->commitIndex;
    while (ring->slots[committed & 0x3ff] && ring->commitIndex != ring->reserveIndex &&
           _InterlockedCompareExchange(&ring->commitIndex, committed + 1, committed) == committed)
        committed = ring->commitIndex;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_CoordData

// @f4 0x1406721b0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSFaceGenDB {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x30>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized_BSFaceGenDB();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized_BSFaceGenDB()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x30> > functor(this);
    return AddUninitialized(functor, oldCapacity, 24);
}
}   // namespace ns_BSTArray_AddUninitialized_BSFaceGenDB

// @f4 0x140672210  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_Begin_CoordData {
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x400;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_Begin_BSFaceGenDB(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_Begin_CoordData

// @f4 0x140672280  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_Begin_TRI {
// A pair of pointers handed back by the query.  src: reasoned name
struct PointerPair
{
    void* m_pFirst;   // +0x00
    void* m_pSecond;  // +0x08

    PointerPair() {}
    PointerPair(const PointerPair& aOther)
        : m_pFirst(aOther.m_pFirst), m_pSecond(aOther.m_pSecond) {}
};

// The structure the query walks: a payload pointer, a block, a limit and an
// end pointer.  src: reasoned name
struct PointerStore
{
    void* m_unknown00;  // +0x00
    void* m_pValue;     // +0x08
    void* m_unknown10;  // +0x10
    void* m_pBlock;     // +0x18
    void* m_unknown20;  // +0x20
    void* m_pLimit;     // +0x28
    void* m_pEnd;       // +0x30

    PointerPair GetPair() const;
};

// Builds the pair for the exhausted end of the block chain.  src: reasoned name
inline PointerPair MakeEmptyPair(void* apLimit, void* apBlock)
{
    PointerPair result;
    if (apBlock)
    {
        void* pNext = (char*)apBlock + 0x400;
        if (apLimit >= pNext)
        {
            void* pValue = *(void**)pNext;
            if (pValue)
                apLimit = pValue;
        }
    }
    result.m_pFirst = apLimit;
    result.m_pSecond = 0;
    return result;
}

// Builds the pair for a populated store.  src: reasoned name
inline PointerPair MakeEntryPair(void* apValue, void* apEnd)
{
    PointerPair result;
    result.m_pSecond = apValue;
    result.m_pFirst = apValue ? apEnd : 0;
    return result;
}

// Picks the pair that describes the store's current position.  src: reasoned name
PointerPair PointerStore::GetPair() const
{
    return m_pEnd == m_pLimit
               ? MakeEmptyPair(m_pLimit, m_pBlock)
               : MakeEntryPair(m_pValue, m_pEnd);
}
}   // namespace ns_BSTObjectArena_Begin_TRI

// @f4 0x1406722f0  bsresource/BSResourceEntryDB.h:1664
namespace ns_BSResource_EntryDB_BSFaceGenDB_FG_DBTraits_CachedGetAt {
// BSResource_EntryDB_BSFaceGenDB_FG_DBTraits_CachedGetAt: finds the object for a key in the owner's table (BSResource_REntryCache_AcquireIfAvailOrBusy_BSTSmartPointer or, when the flag is clear,
// BSResource_REntryCache_AcquireIfAvail_BSTSmartPointer) and hands it to the given holder (BSResource_RHandleType_operator_assign_CoordData); when the holder already holds that object it is
// cleared first. Returns whether an object was found. The owner, its table, the holder and the object are private
// stand-ins in own words.

struct FoundObject;

struct ObjectTable
{
    FoundObject* BSResource_REntryCache_AcquireIfAvailOrBusy_BSTSmartPointer(void* key);
    FoundObject* BSResource_REntryCache_AcquireIfAvail_BSTSmartPointer(void* key);

    uint8_t unknown000[0x8];
};

struct ObjectHolder
{
    void BSResource_RHandleType_operator_assign_CoordData(FoundObject* object);   // holds the object

    FoundObject* object;
};

struct TableOwner
{
    bool BSResource_EntryDB_BSFaceGenDB_FG_DBTraits_CachedGetAt(void* key, ObjectHolder& holder, bool second);

    uint8_t unknown000[0x180];
    ObjectTable table;
};

bool TableOwner::BSResource_EntryDB_BSFaceGenDB_FG_DBTraits_CachedGetAt(void* arNameID, ObjectHolder& arResult, bool abAllowFoundIfBusy)
{
    FoundObject* found = abAllowFoundIfBusy ? table.BSResource_REntryCache_AcquireIfAvailOrBusy_BSTSmartPointer(arNameID) : table.BSResource_REntryCache_AcquireIfAvail_BSTSmartPointer(arNameID);
    bool result = found != 0;
    if (arResult.object == found)
        arResult.BSResource_RHandleType_operator_assign_CoordData(0);
    arResult.BSResource_RHandleType_operator_assign_CoordData(found);
    return result;
}
}   // namespace ns_BSResource_EntryDB_BSFaceGenDB_FG_DBTraits_CachedGetAt

// @f4 0x140672360  bsresource/BSResourceEntryDB.h:830
namespace ns_BSResource_EntryDBBase_CachedGetAt_BSFaceGenDB {
struct LookupEntry;

// Owner of the lookup table, which sits at 0x80.
struct LookupOwner
{
    uint8_t headerData[0x80];
    uint8_t table[0x10];  // 0x80
};

LookupEntry* BSResource_REntryCache_AcquireIfAvailOrBusy_BSTSmartPointer(void* table, uint32_t key);
LookupEntry* BSResource_REntryCache_AcquireIfAvail_BSTSmartPointer(void* table, uint32_t key);

// Looks key up in one of the two tables and reports whether an entry was found.
bool BSResource_EntryDBBase_CachedGetAt_BSFaceGenDB(LookupOwner* owner, uint32_t arNameID, LookupEntry** arpEntry, bool abAllowFoundIfBusy)
{
    LookupEntry* found = abAllowFoundIfBusy ? BSResource_REntryCache_AcquireIfAvailOrBusy_BSTSmartPointer(owner->table, arNameID) : BSResource_REntryCache_AcquireIfAvail_BSTSmartPointer(owner->table, arNameID);
    *arpEntry = found;
    return found != 0;
}
}   // namespace ns_BSResource_EntryDBBase_CachedGetAt_BSFaceGenDB

// @f4 0x1406723a0  bsresource/BSResourceEntryDB.h:615
namespace ns_BSResource_EntryDBBase_CallFactoryCreate_bool {
struct Tag {};

void BSFaceGenDB_FG_DBTraits_Create(void*, void*, uint8_t, void*);

void BSResource_EntryDBBase_CallFactoryCreate_bool(void* owner, void* arspCurr, void* apNameText, uint8_t* arUserArgs, void* apEntry, Tag)
{
    BSFaceGenDB_FG_DBTraits_Create(arspCurr, apNameText, *arUserArgs, (uint8_t*)apEntry + 0x20);
}
}   // namespace ns_BSResource_EntryDBBase_CallFactoryCreate_bool

// @f4 0x1406723f0  bsresource/BSResourceEntryDB.h:635
namespace ns_BSResource_EntryDBBase_CallWaitForEntry_CoordData {
void BSResource_EntryDBBaseUtil_WaitForEntry(void* a_target, bool a_flag, unsigned int a_value, Extra a_extra);

// A handler that forwards to BSResource_EntryDBBaseUtil_WaitForEntry; it keeps no state used here.
struct Handler
{
	void BSResource_EntryDBBase_CallWaitForEntry_CoordData(void* a_target, bool a_flag, unsigned int a_value, Extra a_extra);
};

// Forwards the target, flag, value and the by-value record to BSResource_EntryDBBaseUtil_WaitForEntry.
void Handler::BSResource_EntryDBBase_CallWaitForEntry_CoordData(void* apEntry, bool abFlush, unsigned int auiMaxPriority, Extra arEntryDB)
{
	BSResource_EntryDBBaseUtil_WaitForEntry(apEntry, abFlush, auiMaxPriority, arEntryDB);
}
}   // namespace ns_BSResource_EntryDBBase_CallWaitForEntry_CoordData

// @f4 0x140672420  bsresource/BSResourceEntryDB.h:635
namespace ns_BSResource_EntryDBBase_CallWaitForEntry_TRI {
void BSResource_EntryDBBaseUtil_WaitForEntry(void* a_target, bool a_flag, unsigned int a_value, Extra a_extra);

// A handler that forwards to BSResource_EntryDBBaseUtil_WaitForEntry; it keeps no state used here.
struct Handler
{
	void BSResource_EntryDBBase_CallWaitForEntry_TRI(void* a_target, bool a_flag, unsigned int a_value, Extra a_extra);
};

// Forwards the target, flag, value and the by-value record to BSResource_EntryDBBaseUtil_WaitForEntry.
void Handler::BSResource_EntryDBBase_CallWaitForEntry_TRI(void* apEntry, bool abFlush, unsigned int auiMaxPriority, Extra arEntryDB)
{
	BSResource_EntryDBBaseUtil_WaitForEntry(apEntry, abFlush, auiMaxPriority, arEntryDB);
}
}   // namespace ns_BSResource_EntryDBBase_CallWaitForEntry_TRI

// @f4 0x140672450  bsresource/BSResourceEntryDB.h:1227
namespace ns_BSResource_EntryDBBase_CancelEntry_CoordData {
extern "C" int32_t BSResource_EntryDBBaseUtil_TryFailEntryAction(EntryNode* apEntry);
extern "C" void BSResource_EntryQueue_Push_CoordData(void* apQueue, EntryNode* apEntry);

struct QueueSlot {
    EntryNode* pHead;
    EntryNode** ppTail;
    uint64_t uiLock;

    void Push(EntryNode* apEntry) {
        BSResource_EntryQueue_Push_CoordData(this, apEntry);
    }
};

struct BucketQueue {
    QueueSlot Buckets[32];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode* apEntry) {
        uint32_t s = uiStep + (32U - 1U);
        Buckets[s & (32U - 1U)].Push(apEntry);
    }
};

struct EntryDBBase {
    uint64_t aHeader[8384];
    BucketQueue CancelQueue;

    void CancelEntry(EntryNode* apEntry);
};

// src: PC_PDB_2019 0x140672450
void EntryDBBase::CancelEntry(EntryNode* apEntry) {
    if (BSResource_EntryDBBaseUtil_TryFailEntryAction(apEntry) == 1) {
        CancelQueue.Push(apEntry);
    }
}
}   // namespace ns_BSResource_EntryDBBase_CancelEntry_CoordData

// @f4 0x1406724a0  bsresource/BSResourceEntryDB.h:1227
namespace ns_BSResource_EntryDBBase_CancelEntry_TRI {
extern "C" int32_t BSResource_EntryDBBaseUtil_TryFailEntryAction(EntryNode* apEntry);
extern "C" void BSResource_EntryQueue_Push_TRI(void* apQueue, EntryNode* apEntry);

struct QueueSlot {
    EntryNode* pHead;
    EntryNode** ppTail;
    uint64_t uiLock;

    void Push(EntryNode* apEntry) {
        BSResource_EntryQueue_Push_TRI(this, apEntry);
    }
};

struct BucketQueue {
    QueueSlot Buckets[32];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode* apEntry) {
        uint32_t s = uiStep + (32U - 1U);
        Buckets[s & (32U - 1U)].Push(apEntry);
    }
};

struct EntryDBBase {
    uint64_t aHeader[8896];
    BucketQueue CancelQueue;

    void CancelEntry(EntryNode* apEntry);
};

// src: PC_PDB_2019 0x1406724a0
void EntryDBBase::CancelEntry(EntryNode* apEntry) {
    if (BSResource_EntryDBBaseUtil_TryFailEntryAction(apEntry) == 1) {
        CancelQueue.Push(apEntry);
    }
}
}   // namespace ns_BSResource_EntryDBBase_CancelEntry_TRI

// @f4 0x1406724f0  bsresource/BSResourceEntryDB.h:1688
namespace ns_BSResource_EntryDB_BSFaceGenDB_FG_DBTraits_CancelLoads {
struct Object;

struct Object
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

void BSResource_EntryDBBase_EmptyLoadQueue_BSFaceGenDB_FG(void*);

void BSResource_EntryDB_BSFaceGenDB_FG_DBTraits_CancelLoads(Object* apArg1)
{
    BSResource_EntryDBBase_EmptyLoadQueue_BSFaceGenDB_FG(&apArg1->m100);
}
}   // namespace ns_BSResource_EntryDB_BSFaceGenDB_FG_DBTraits_CancelLoads

// @f4 0x140672500  bsresource/BSResourceEntryDB.h:1688
namespace ns_BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits_CancelLoads {
struct Object;

struct Object
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

void BSResource_EntryDBBase_EmptyLoadQueue_TRI(void*);

void BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits_CancelLoads(Object* apArg1)
{
    BSResource_EntryDBBase_EmptyLoadQueue_TRI(&apArg1->m100);
}
}   // namespace ns_BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits_CancelLoads

// @f4 0x140672510  bscore/BSTArray.inl:1188
namespace ns_BSTArray_short_BSTArrayHeapAllocator_Clear {
// BSTArray<short, BSTArrayHeapAllocator>
struct ShortArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void ShortArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_short_BSTArrayHeapAllocator_Clear

// @f4 0x140672540  bscore/BSTArray.inl:1188
namespace ns_BSTArray_FffTriDiffMorphS_BSTArrayHeapAllocator_Clear {
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);
void BSFixedString_dtor(uint64_t);

void BSTArray_FffTriDiffMorphS_BSTArrayHeapAllocator_Clear(int64_t *argument1,char abFreeMemory)

{
  int64_t *value1;
  uint64_t value2;
  int64_t value3;

  value3 = *argument1;
  if (value3 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      value1 = (int64_t *)(value3 + 0x10);
      do {
        if (*value1 != 0) {
          BSTArrayHeapAllocator_Deallocate((uint64_t)(value1));
          *(uint32_t *)(value1 + 2) = 0;
        }
        BSTArrayBase_dtor((uint64_t)(value1 + 2));
        BSTArrayHeapAllocator_dtor((uint64_t)(value1));
        BSFixedString_dtor((uint64_t)(value3));
        value3 = value3 + 0x38;
        value1 = value1 + 7;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (abFreeMemory != '\0') {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 2) = 0;
  }
  return;
}
}   // namespace ns_BSTArray_FffTriDiffMorphS_BSTArrayHeapAllocator_Clear

// @f4 0x140672680  bscore/BSTArray.inl:1188
namespace ns_BSTArray_FR2Vect3TC_float_BSTArrayHeapAllocator_Clear {
struct FR2Vect3TCFloat;  // FR2Vect3TC<float>

// BSTArray<FR2Vect3TC<float>, BSTArrayHeapAllocator>
struct FR2Vect3TCFloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void FR2Vect3TCFloatArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_FR2Vect3TC_float_BSTArrayHeapAllocator_Clear

// @f4 0x1406726b0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_CoordData {
struct ChunkSlot {
    ChunkSlot* link;
};

struct ChunkQueue {
    uint64_t field_00;
    ChunkSlot* head;
    ChunkSlot** headLink;
    ChunkSlot* current;
    ChunkSlot* freeList;
    uint64_t field_28;
    ChunkSlot* cursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(ChunkQueue* queue, ChunkSlot* block);

void BSTObjectArena_Clear_CoordData(ChunkQueue* queue, bool abFreeMemory)
{
    if (queue->count != 0) {
        do {
            ChunkSlot* block = queue->head;
            queue->cursor += 1;
            ChunkSlot* end = block + 128;
            if (queue->cursor >= end) {
                ChunkSlot* next = end->link;
                if (block == queue->current) {
                    queue->field_28 = 0;
                    queue->cursor = 0;
                    queue->headLink = &queue->head;
                    queue->current = 0;
                } else {
                    queue->cursor = next;
                }
                if (abFreeMemory) {
                    BSTObjectArenaScrapAlloc_Deallocate(queue, block);
                } else {
                    end->link = queue->freeList;
                    queue->freeList = queue->head;
                }
                queue->head = next;
            }
            --queue->count;
        } while (queue->count != 0);
    }
    if (queue->head) {
        do {
            ChunkSlot* next = queue->head[128].link;
            if (queue->head == queue->current) {
                queue->field_28 = 0;
                queue->cursor = 0;
                queue->headLink = &queue->head;
                queue->current = 0;
            } else {
                queue->cursor = next;
            }
            if (abFreeMemory) {
                BSTObjectArenaScrapAlloc_Deallocate(queue, queue->head);
            } else {
                queue->head[128].link = queue->freeList;
                queue->freeList = queue->head;
            }
            queue->head = next;
        } while (queue->head);
    }
    queue->current = 0;
    queue->field_28 = 0;
    queue->cursor = 0;
    queue->headLink = &queue->head;
    if (abFreeMemory && queue->freeList) {
        do {
            ChunkSlot* next = queue->freeList[128].link;
            BSTObjectArenaScrapAlloc_Deallocate(queue, queue->freeList);
            queue->freeList = next;
        } while (queue->freeList);
    }
}
}   // namespace ns_BSTObjectArena_Clear_CoordData

// @f4 0x140672800  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_TRI {
// One block of the arena: 128 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[128];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void BSTObjectArena_Clear_TRI(ObjectArena* arena, bool abFreeMemory)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 128) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, abFreeMemory);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, abFreeMemory);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (abFreeMemory) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace ns_BSTObjectArena_Clear_TRI

// @f4 0x140672950  bscore/bstlocklessqueue.h:202
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_CoordData {
// BSTLocklessQueue_PtrMultiProdCons_Clear_CoordData: clears the object's 0x2000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Object {
    void BSTLocklessQueue_PtrMultiProdCons_Clear_CoordData();

    uint64_t       table[0x400];  // 0
    Bucket buckets[4];    // 2000
};

void Object::BSTLocklessQueue_PtrMultiProdCons_Clear_CoordData()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_CoordData

// @f4 0x140672990  bscore/bstlocklessqueue.h:202
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_TRI {
// BSTLocklessQueue_PtrMultiProdCons_Clear_TRI: clears the object's 0x2000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Object {
    void BSTLocklessQueue_PtrMultiProdCons_Clear_TRI();

    uint64_t       table[0x400];  // 0
    Bucket buckets[4];    // 2000
};

void Object::BSTLocklessQueue_PtrMultiProdCons_Clear_TRI()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_TRI

// @f4 0x1406729d0  bsresource/bsresourceentrycache.h:756
namespace ns_BSResource_REntryCache_Clear_CoordData {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}

	long Exchange(volatile long aiValue)
	{
		return _InterlockedExchange(&iValue, aiValue);
	}
};

struct Cache
{
	Ctrl kCtrl;
	void** ppEntries;
	unsigned int uiCount;
	unsigned int uiA;
	unsigned int uiB;

	void AcquireWriteCtrl(BSSafeSleep& arSleep)
	{
		while (kCtrl.CompareExchange(0, 0x80000000) != 0)
			arSleep.Wait();
		_mm_mfence();
	}

	void ReleaseWriteCtrl()
	{
		_mm_mfence();
		kCtrl.Exchange(0);
	}
};

void BSResource_REntryCache_Clear_CoordData(Cache* apThis)
{
	BSSafeSleep kSleep;
	kSleep.uiCount = 0;
	apThis->AcquireWriteCtrl(kSleep);
	for (unsigned int i = 0; i < apThis->uiCount; ++i)
		apThis->ppEntries[i] = 0;
	apThis->uiA = 0;
	apThis->uiB = 0;
	apThis->ReleaseWriteCtrl();
}
}   // namespace ns_BSResource_REntryCache_Clear_CoordData

// @f4 0x140672a90  bsresource/bsresourceentrycache.h:756
namespace ns_BSResource_REntryCache_Clear_TRI {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}

	long Exchange(volatile long aiValue)
	{
		return _InterlockedExchange(&iValue, aiValue);
	}
};

struct Cache
{
	Ctrl kCtrl;
	void** ppEntries;
	unsigned int uiCount;
	unsigned int uiA;
	unsigned int uiB;

	void AcquireWriteCtrl(BSSafeSleep& arSleep)
	{
		while (kCtrl.CompareExchange(0, 0x80000000) != 0)
			arSleep.Wait();
		_mm_mfence();
	}

	void ReleaseWriteCtrl()
	{
		_mm_mfence();
		kCtrl.Exchange(0);
	}
};

void BSResource_REntryCache_Clear_TRI(Cache* apThis)
{
	BSSafeSleep kSleep;
	kSleep.uiCount = 0;
	apThis->AcquireWriteCtrl(kSleep);
	for (unsigned int i = 0; i < apThis->uiCount; ++i)
		apThis->ppEntries[i] = 0;
	apThis->uiA = 0;
	apThis->uiB = 0;
	apThis->ReleaseWriteCtrl();
}
}   // namespace ns_BSResource_REntryCache_Clear_TRI

// @f4 0x140672b50  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_CoordData {
struct QueueBlock
{
    void* items[128];
    QueueBlock* next;
};

struct QueueAllocator
{
    uint64_t unk00;

    void BSTObjectArenaScrapAlloc_Deallocate(QueueBlock* block);
};

// Block-linked queue of pointers: items are read from the head block and
// written to the tail block; emptied blocks are freed or kept for reuse.
struct BlockPointerQueue
{
    QueueAllocator allocator;
    QueueBlock* head;
    QueueBlock** tailLink;
    QueueBlock* tail;
    QueueBlock* freeBlocks;
    void** writePos;
    void** readPos;
    int32_t count;

    void BSTObjectArena_ClearFront_CoordData(bool release);
};

// Drops the front item, retiring the head block once it has been read out.
void BlockPointerQueue::BSTObjectArena_ClearFront_CoordData(bool abFreeMemory)
{
    ++readPos;
    if (readPos >= head->items + 128)
    {
        QueueBlock* next = head->next;
        if (head == tail)
        {
            tailLink = &head;
            writePos = 0;
            readPos = 0;
            tail = 0;
        }
        else
            readPos = next->items;
        if (abFreeMemory)
            allocator.BSTObjectArenaScrapAlloc_Deallocate(head);
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace ns_BSTObjectArena_ClearFront_CoordData

// @f4 0x140672be0  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_TRI {
// BSTObjectArena_ClearFront_TRI: drops the oldest slot of a pool that keeps its slots in linked blocks of 128. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotPool
{
    void BSTObjectArena_ClearFront_TRI(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_ClearFront_TRI(bool abFreeMemory)
{
    ++readCursor;
    if (readCursor >= head->slots + 128)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (abFreeMemory)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace ns_BSTObjectArena_ClearFront_TRI

// @f4 0x140672e10  bsresource/bsresourceentrycache.h:770
namespace ns_BSResource_REntryCache_Create_CoordData {
struct HeapObject {
    uint8_t field_00[0x18];
    void* field_18;
    void* field_20;
    uint32_t field_28;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(char* heap, int* state);
void* MemoryManager_Allocate(char* heap, size_t size, uint32_t alignment, bool flag);
void BSResource_EntryBase_ctor_BSResourceEntryDB(HeapObject* object, void* argument);

// Allocates a heap object, initialises its base and clears its trailing fields.
HeapObject* BSResource_REntryCache_Create_CoordData(void* owner, void* arID)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    HeapObject* object = static_cast<HeapObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(HeapObject), 0, false));
    if (object) {
        BSResource_EntryBase_ctor_BSResourceEntryDB(object, arID);
        object->field_18 = 0;
        object->field_20 = 0;
        object->field_28 = 0;
        return object;
    }
    return 0;
}
}   // namespace ns_BSResource_REntryCache_Create_CoordData

// @f4 0x140672e90  bsresource/bsresourceentrycache.h:770
namespace ns_BSResource_REntryCache_Create_TRI {
struct HeapObject {
    uint8_t field_00[0x18];
    void* field_18;
    void* field_20;
    uint32_t field_28;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(char* heap, int* state);
void* MemoryManager_Allocate(char* heap, size_t size, uint32_t alignment, bool flag);
void BSResource_EntryBase_ctor_BSResourceEntryDB(HeapObject* object, void* argument);

// Allocates a heap object, initialises its base and clears its trailing fields.
HeapObject* BSResource_REntryCache_Create_TRI(void* owner, void* arID)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    HeapObject* object = static_cast<HeapObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(HeapObject), 0, false));
    if (object) {
        BSResource_EntryBase_ctor_BSResourceEntryDB(object, arID);
        object->field_18 = 0;
        object->field_20 = 0;
        object->field_28 = 0;
        return object;
    }
    return 0;
}
}   // namespace ns_BSResource_REntryCache_Create_TRI

// @f4 0x1406730a0  bsresource/BSResourceEntryDB.h:1624
namespace ns_BSResource_EntryDB_BSFaceGenDB_FG_DBTraits_Demand {
struct Local {
    uint8_t unknown000[0x10];
};

struct Object {
    uint8_t unknown000[0x100];
    uint8_t unknown100;
};

Local* BSResource_ID_ctor_char_BSResourceID(Local* local);

void BSResource_EntryDBBase_Demand_BSFaceGenDB_FG_char_ID(void* field, void* source, Local* local, void* context, bool flag, uint64_t extra);

void BSResource_EntryDB_BSFaceGenDB_FG_DBTraits_Demand(Object* object, void* apNameText, void* arResult, bool abCreateIfNotExist, uint64_t aArgs)
{
    Local local;
    BSResource_EntryDBBase_Demand_BSFaceGenDB_FG_char_ID(&object->unknown100, apNameText, BSResource_ID_ctor_char_BSResourceID(&local), arResult, abCreateIfNotExist, aArgs);
}
}   // namespace ns_BSResource_EntryDB_BSFaceGenDB_FG_DBTraits_Demand

// @f4 0x140673110  bsresource/BSResourceEntryDB.h:1624
namespace ns_BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits_Demand {
extern "C" void* BSResource_ID_ctor_char_BSResourceID(void* p0);
extern "C" void* BSResource_EntryDBBase_Demand_BSFaceGenDB_TRI_char_ID(void* a0, void* a1, void* a2, void* a3, unsigned char a4, void* a5);

// src: reasoned name
// Forwards to BSResource_EntryDBBase_Demand_BSFaceGenDB_TRI_char_ID on the sub-object at offset 0x100, after a
// helper call resolves an extra operand; byte and stack arguments pass through.
void* forward_to_member(void* a0, void* apNameText, void* arResult, unsigned char abCreateIfNotExist, void* aArgs)
{
    void* resolved[2];
    return BSResource_EntryDBBase_Demand_BSFaceGenDB_TRI_char_ID(static_cast<char*>(a0) + 0x100, apNameText,
                         BSResource_ID_ctor_char_BSResourceID(&resolved[0]), arResult, abCreateIfNotExist, aArgs);
}
}   // namespace ns_BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits_Demand

// @f4 0x140673180  bsresource/BSResourceEntryDB.h:914
namespace ns_BSResource_EntryDBBase_Demand_BSFaceGenDB_FG_char_ID {
// Looks up (or creates) an entry for a key in the owner's map at +0x80, then hands it on.

struct Entry;

void BSResource_REntryCache_NoOpFunctor_CoordData();
Entry* BSResource_REntryCache_Acquire_FG_CoordData(void* map, void* key, void (*create)());
Entry* BSResource_REntryCache_AcquireIfExist_CoordData(void* map, void* key);
Entry* BSResource_REntryCache_Acquire_lambda_e1fd40ef(void* map, void* key, void** handle);
void BSResource_SDirectory2_GetReader(void** handle);
bool BSResource_SDirectory2_Exists(void* handle, void* key);
void BSResource_SDirectory2_HandlePolicy_ReleaseReader(void* handle);
void BSResource_RHandleType_operator_assign_CoordData(Entry** slot, int flags);

class Owner
{
public:
    int BSResource_EntryDBBase_Demand_BSFaceGenDB_FG_char_ID(void* arg, void* key, Entry** slot, bool create, void* extra);
    int BSResource_EntryDBBase_DemandEntry_CoordData(void* arg, Entry* entry, Entry** slot, void* extra, bool create);

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* map;
};

int Owner::BSResource_EntryDBBase_Demand_BSFaceGenDB_FG_char_ID(void* apNameText, void* arNameID, Entry** arResult, bool abCreateIfNotExist, void* arUserArgs)
{
    Entry* entry;
    if (abCreateIfNotExist) {
        entry = BSResource_REntryCache_Acquire_FG_CoordData(&map, arNameID, BSResource_REntryCache_NoOpFunctor_CoordData);
    } else {
        entry = BSResource_REntryCache_AcquireIfExist_CoordData(&map, arNameID);
        if (!entry) {
            void* handle;
            BSResource_SDirectory2_GetReader(&handle);
            if (BSResource_SDirectory2_Exists(handle, arNameID)) {
                void* ref = &handle;
                entry = BSResource_REntryCache_Acquire_lambda_e1fd40ef(&map, arNameID, &ref);
            }
            BSResource_SDirectory2_HandlePolicy_ReleaseReader(handle);
        }
    }
    if (!entry)
        return ::BSResource::EC_NOT_EXIST;
    if (*arResult == entry)
        BSResource_RHandleType_operator_assign_CoordData(arResult, 0);
    return BSResource_EntryDBBase_DemandEntry_CoordData(apNameText, entry, arResult, arUserArgs, abCreateIfNotExist);
}
}   // namespace ns_BSResource_EntryDBBase_Demand_BSFaceGenDB_FG_char_ID

// @f4 0x140673290  bsresource/BSResourceEntryDB.h:1099
namespace ns_BSResource_EntryDBBase_Demand_BSFaceGenDB_FG_char_BSTSmartPointer {
// Forwards to BSResource_EntryDBBase_Demand_BSFaceGenDB_FG_char_ID with a 16-byte temporary, set up by BSResource_ID_ctor_char_BSResourceID, inserted as the third argument.
struct Setup
{
	void* unk00;
	void* unk08;
};

Setup* BSResource_ID_ctor_char_BSResourceID(Setup* a_setup);
void BSResource_EntryDBBase_Demand_BSFaceGenDB_FG_char_ID(void* a_first, void* a_second, Setup* a_setup, void* a_third, bool a_flag, void* a_fourth);

void BSResource_EntryDBBase_Demand_BSFaceGenDB_FG_char_BSTSmartPointer(void* a_first, void* apNameNext, void* arResult, bool abCreateIfNotExist, void* arUserArgs)
{
	Setup setup;
	BSResource_EntryDBBase_Demand_BSFaceGenDB_FG_char_ID(a_first, apNameNext, BSResource_ID_ctor_char_BSResourceID(&setup), arResult, abCreateIfNotExist, arUserArgs);
}
}   // namespace ns_BSResource_EntryDBBase_Demand_BSFaceGenDB_FG_char_BSTSmartPointer

// @f4 0x1406732f0  bsresource/BSResourceEntryDB.h:914
namespace ns_BSResource_EntryDBBase_Demand_BSFaceGenDB_TRI_char_ID {
// Looks up (or creates) an entry for a key in the owner's map at +0x80, then hands it on.

struct Entry;

void BSResource_REntryCache_NoOpFunctor_TRI();
Entry* BSResource_REntryCache_Acquire_TRI_TriData(void* map, void* key, void (*create)());
Entry* BSResource_REntryCache_AcquireIfExist_TRI(void* map, void* key);
Entry* BSResource_REntryCache_Acquire_lambda_08270107(void* map, void* key, void** handle);
void BSResource_SDirectory2_GetReader(void** handle);
bool BSResource_SDirectory2_Exists(void* handle, void* key);
void BSResource_SDirectory2_HandlePolicy_ReleaseReader(void* handle);
void BSResource_RHandleType_operator_assign_BSFaceGenDB(Entry** slot, int flags);

class Owner
{
public:
    int BSResource_EntryDBBase_Demand_BSFaceGenDB_TRI_char_ID(void* arg, void* key, Entry** slot, bool create, void* extra);
    int BSResource_EntryDBBase_DemandEntry_TRI(void* arg, Entry* entry, Entry** slot, void* extra, bool create);

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* map;
};

int Owner::BSResource_EntryDBBase_Demand_BSFaceGenDB_TRI_char_ID(void* apNameText, void* arNameID, Entry** arResult, bool abCreateIfNotExist, void* arUserArgs)
{
    Entry* entry;
    if (abCreateIfNotExist) {
        entry = BSResource_REntryCache_Acquire_TRI_TriData(&map, arNameID, BSResource_REntryCache_NoOpFunctor_TRI);
    } else {
        entry = BSResource_REntryCache_AcquireIfExist_TRI(&map, arNameID);
        if (!entry) {
            void* handle;
            BSResource_SDirectory2_GetReader(&handle);
            if (BSResource_SDirectory2_Exists(handle, arNameID)) {
                void* ref = &handle;
                entry = BSResource_REntryCache_Acquire_lambda_08270107(&map, arNameID, &ref);
            }
            BSResource_SDirectory2_HandlePolicy_ReleaseReader(handle);
        }
    }
    if (!entry)
        return ::BSResource::EC_NOT_EXIST;
    if (*arResult == entry)
        BSResource_RHandleType_operator_assign_BSFaceGenDB(arResult, 0);
    return BSResource_EntryDBBase_DemandEntry_TRI(apNameText, entry, arResult, arUserArgs, abCreateIfNotExist);
}
}   // namespace ns_BSResource_EntryDBBase_Demand_BSFaceGenDB_TRI_char_ID

// @f4 0x140673400  bsresource/BSResourceEntryDB.h:1099
namespace ns_BSResource_EntryDBBase_Demand_BSFaceGenDB_TRI_char_BSTSmartPointer {
extern "C" unsigned int* BSResource_ID_ctor_char_BSResourceID(unsigned int* apID, const char* apName);
extern "C" int BSResource_EntryDBBase_Demand_BSFaceGenDB_TRI_char_ID(void* apThis, const char* apNameNext, unsigned int* apID, void* arResult, bool abCreateIfNotExist, const void* arUserArgs);

int BSResource_EntryDBBase_Demand_BSFaceGenDB_TRI_char_BSTSmartPointer(void* apThis, const char* apNameNext, void* arResult, bool abCreateIfNotExist, const void* arUserArgs)
{
    unsigned int id[3];  // file, extension and directory hashes of the requested resource
    return BSResource_EntryDBBase_Demand_BSFaceGenDB_TRI_char_ID(apThis, apNameNext, BSResource_ID_ctor_char_BSResourceID(id, apNameNext), arResult, abCreateIfNotExist, arUserArgs);
}
}   // namespace ns_BSResource_EntryDBBase_Demand_BSFaceGenDB_TRI_char_BSTSmartPointer

// @f4 0x140673460  bsresource/BSResourceEntryDB.h:723
namespace ns_BSResource_EntryDBBase_DemandEntry_CoordData {
struct LocalString
{
    const char* text;
};

struct SmartPtr
{
    void* p;
};

struct QueryContext
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    SmartPtr data;
    unsigned int userFlags;
};

struct EntryObject
{
    virtual void unk00(int flags) = 0;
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
    virtual bool unk78(const LocalString* str) = 0;

    uint32_t unk08Data;
    long refCountAndFlags;

    void DecRef()
    {
        long current = refCountAndFlags;
        long expected;
        long released;
        do {
            expected = current;
            released = expected - 0x1000;
            current = _InterlockedCompareExchange(&refCountAndFlags, released, expected);
        } while (current != expected);
        if ((released & 0xFFFFF000) == 0) {
            unk00(1);
        }
    }
};

uint32_t BSResource_EntryDBBaseUtil_DemandEntryAction(void* context, const char* name, QueryContext* query,
                       EntryObject** entry, int* state, bool flag);
void BSResource_RHandleType_operator_assign_CoordData(void* arg4, QueryContext* query);
void BSFixedString_ctor(LocalString* str);
const char* BSFixedString_QString(LocalString* str);
void BSFaceGenDB_FG_DBTraits_Create(EntryObject** entry, const char* name, bool arg5,
                   SmartPtr& first);
void BSResource_EntryDBBaseUtil_PostDemandEntryAction(QueryContext* query);
void BSFixedString_dtor(LocalString* str);

uint32_t BSResource_EntryDBBase_DemandEntry_CoordData(void* context, const char* apNameText, QueryContext* apEntry,
                       void* arResult, const bool* arUserArgs, bool abSearchIfNoStream)
{
    EntryObject* pcurr = 0;
    int eaction = 0;

    uint32_t result = BSResource_EntryDBBaseUtil_DemandEntryAction(context, apNameText, apEntry, &pcurr, &eaction, abSearchIfNoStream);
    BSResource_RHandleType_operator_assign_CoordData(arResult, apEntry);

    if (eaction == 1)
    {
        const char* pName = apNameText;
        LocalString streamName;
        BSFixedString_ctor(&streamName);

        if (apNameText == 0 || *apNameText == 0)
        {
            if (pcurr->unk78(&streamName))
                pName = BSFixedString_QString(&streamName);
        }

        BSFaceGenDB_FG_DBTraits_Create(&pcurr, pName, *arUserArgs, apEntry->data);
        BSResource_EntryDBBaseUtil_PostDemandEntryAction(apEntry);
        BSFixedString_dtor(&streamName);
    }

    if (pcurr != 0)
        pcurr->DecRef();

    return result;
}
}   // namespace ns_BSResource_EntryDBBase_DemandEntry_CoordData

// @f4 0x140673570  bsresource/BSResourceEntryDB.h:723
namespace ns_BSResource_EntryDBBase_DemandEntry_TRI {
// Handle string used as a local; its constructor and destructor are engine functions.
struct BSFixedString {
    uint64_t handle;
};

// Reference-counted object (count word at +0xc, release through slot 0).
struct RefCountedObject {
    virtual ~RefCountedObject();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual bool Matches(BSFixedString* name);

    uint32_t field_08;
    uint32_t refCount;
};

struct Context {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
};

int BSResource_EntryDBBaseUtil_DemandEntryAction(void* first, const char* name, Context* second, RefCountedObject** found, int* state, uint8_t flag);
int BSResource_RHandleType_operator_assign_BSFaceGenDB(void* owner, Context* second);
void BSFixedString_ctor(BSFixedString* text);
void BSFixedString_dtor(BSFixedString* text);
const char* BSFixedString_QString(BSFixedString* text);
void BSFaceGenDB_TRI_DBTraits_Create(RefCountedObject** slot, const char* name, void* extra, void* target);
void BSResource_EntryDBBaseUtil_PostDemandEntryAction(Context* object);

int BSResource_EntryDBBase_DemandEntry_TRI(void* first, const char* apNameText, Context* apEntry, void* arResult, void* arUserArgs, uint8_t abSearchIfNoStream)
{
    RefCountedObject* pcurr = nullptr;
    int eaction = 0;
    int result = BSResource_EntryDBBaseUtil_DemandEntryAction(first, apNameText, apEntry, &pcurr, &eaction, abSearchIfNoStream);
    BSResource_RHandleType_operator_assign_BSFaceGenDB(arResult, apEntry);
    if (eaction == 1) {
        BSFixedString streamName;
        BSFixedString_ctor(&streamName);
        if (apNameText == nullptr || *apNameText == 0) {
            if (pcurr->Matches(&streamName)) {
                apNameText = BSFixedString_QString(&streamName);
            }
        }
        BSFaceGenDB_TRI_DBTraits_Create(&pcurr, apNameText, arUserArgs, &apEntry->field_20);
        BSResource_EntryDBBaseUtil_PostDemandEntryAction(apEntry);
        BSFixedString_dtor(&streamName);
    }
    RefCountedObject* owned = pcurr;
    if (owned) {
        uint32_t current = owned->refCount;
        uint32_t seen;
        uint32_t desired;
        do {
            seen = current;
            desired = seen - 0x1000;
            current = static_cast<uint32_t>(_InterlockedCompareExchange(reinterpret_cast<long*>(&owned->refCount), desired, seen));
        } while (current != seen);
        if ((desired & 0xfffff000) == 0) {
            delete owned;
        }
    }
    return result;
}
}   // namespace ns_BSResource_EntryDBBase_DemandEntry_TRI

// @f4 0x1406736b0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_FffTriDiffMorphS_BSTArrayHeapAllocator_DestructItems {
extern void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator*) throw();

extern void BSTArrayBase_dtor(BSTArrayBase*) throw();
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*) throw();

class BSFixedString {
    const char* text;
    void BSFixedString_dtor() throw();
public:
    ~BSFixedString() { BSFixedString_dtor(); }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
public:
    ~BSTArray() {
        T* entries = static_cast<T*>(this->data);
        if (entries) {
            for (unsigned i = 0; i < size; ++i)
                entries[i].~T();
            BSTArrayHeapAllocator_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct FffTriDiffMorphS {
    BSFixedString name;
    unsigned char morphParameters[8];
    BSTArray<short, BSTArrayHeapAllocator> deltas;
    float scale;
    unsigned vertexCount;
    unsigned runOffset, runCount;
};

template <>
// src: PC_PDB_2019 0x1406736b0
void BSTArray<FffTriDiffMorphS, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount) {
    FffTriDiffMorphS* next = static_cast<FffTriDiffMorphS*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~FffTriDiffMorphS();
}
}   // namespace ns_BSTArray_FffTriDiffMorphS_BSTArrayHeapAllocator_DestructItems

// @f4 0x140673730  bscore/BSTArray.inl:1452
namespace ns_BSTArray_FffTriStatMorphS_BSTArrayHeapAllocator_DestructItems {
extern void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator*) throw();

extern void BSTArrayBase_dtor(BSTArrayBase*) throw();
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*) throw();

class BSFixedString {
    const char* text;
    void BSFixedString_dtor() throw();
public:
    ~BSFixedString() { BSFixedString_dtor(); }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
public:
    ~BSTArray() {
        T* entries = static_cast<T*>(this->data);
        if (entries) {
            for (unsigned i = 0; i < size; ++i)
                entries[i].~T();
            BSTArrayHeapAllocator_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct FffTriStatMorphS {
    BSFixedString name;
    unsigned char morphParameters[16];
    BSTArray<short, BSTArrayHeapAllocator> deltas;
};

template <>
// src: PC_PDB_2019 0x140673730
void BSTArray<FffTriStatMorphS, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount) {
    FffTriStatMorphS* next = static_cast<FffTriStatMorphS*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~FffTriStatMorphS();
}
}   // namespace ns_BSTArray_FffTriStatMorphS_BSTArrayHeapAllocator_DestructItems

// @f4 0x1406737c0  bsresource/BSResourceEntryDB.h:1371
namespace ns_BSResource_EntryDB_BSFaceGenDB_FG_DBTraits_DoLoadIfSameOrBetter {
extern "C" void BSResource_EntryDBBase_PopIfSameOrBetter_BSFaceGenDB_FG(char*, int, unsigned char);
void BSResource_EntryDB_BSFaceGenDB_FG_DBTraits_DoLoadIfSameOrBetter(char* self, int aPriority) { BSResource_EntryDBBase_PopIfSameOrBetter_BSFaceGenDB_FG(self + 0x100, aPriority, 1); }
}   // namespace ns_BSResource_EntryDB_BSFaceGenDB_FG_DBTraits_DoLoadIfSameOrBetter

// @f4 0x1406737d0  bsresource/BSResourceEntryDB.h:1371
namespace ns_BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits_DoLoadIfSameOrBetter {
extern "C" void BSResource_EntryDBBase_PopIfSameOrBetter_TRI(char*, int, unsigned char);
void BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits_DoLoadIfSameOrBetter(char* self, int aPriority) { BSResource_EntryDBBase_PopIfSameOrBetter_TRI(self + 0x100, aPriority, 1); }
}   // namespace ns_BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits_DoLoadIfSameOrBetter

// @f4 0x1406737e0  bsresource/BSResourceEntryDB.h:1369
namespace ns_BSResource_EntryDB_BSFaceGenDB_FG_DBTraits_DoMergeLoadsFromTo {
struct Object;

struct Object
{
    uint8_t pad0[0x200];
    unsigned char m200; // +0x200
};

void BSResource_Streamer_Reschedule_CoordData(void*);

void BSResource_EntryDB_BSFaceGenDB_FG_DBTraits_DoMergeLoadsFromTo(Object* apArg1)
{
    BSResource_Streamer_Reschedule_CoordData(&apArg1->m200);
}
}   // namespace ns_BSResource_EntryDB_BSFaceGenDB_FG_DBTraits_DoMergeLoadsFromTo

// @f4 0x1406737f0  bsresource/BSResourceEntryDB.h:1369
namespace ns_BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits_DoMergeLoadsFromTo {
struct Object;

struct Object
{
    uint8_t pad0[0x200];
    unsigned char m200; // +0x200
};

void BSResource_Streamer_Reschedule_TRI(void*);

void BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits_DoMergeLoadsFromTo(Object* apArg1)
{
    BSResource_Streamer_Reschedule_TRI(&apArg1->m200);
}
}   // namespace ns_BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits_DoMergeLoadsFromTo

// @f4 0x140673a00  bsresource/BSResourceEntryDB.h:966
namespace ns_BSResource_EntryDBBase_FlushReleaseQueue_BSFaceGenDB_FG {
extern "C" void BSResource_EntryBucketQueue_Process_CoordData(void* arg1, void* arg2);

extern "C" void BSResource_EntryDBBase_FlushReleaseQueue_BSFaceGenDB_FG(void* self)
{
    void* ptr = self;
    BSResource_EntryBucketQueue_Process_CoordData((uint8_t*)self + 0x10600, &ptr);
}
}   // namespace ns_BSResource_EntryDBBase_FlushReleaseQueue_BSFaceGenDB_FG

// @f4 0x140673a20  bsresource/BSResourceEntryDB.h:966
namespace ns_BSResource_EntryDBBase_FlushReleaseQueue_TRI {
extern "C" void BSResource_EntryBucketQueue_Process_lambda_f09b7d07(void* arg1, void* arg2);

extern "C" void BSResource_EntryDBBase_FlushReleaseQueue_TRI(void* self)
{
    void* ptr = self;
    BSResource_EntryBucketQueue_Process_lambda_f09b7d07((uint8_t*)self + 0x11600, &ptr);
}
}   // namespace ns_BSResource_EntryDBBase_FlushReleaseQueue_TRI

// @f4 0x140673a40  bsresource/BSResourceEntryDB.h:1700
namespace ns_BSResource_EntryDB_BSFaceGenDB_FG_DBTraits_FlushReleases_bool {
extern "C" void BSResource_EntryBucketQueue_Process_CoordData(void* target, void** pptr);

struct Inner {
    uint8_t arr[0x10600];
    uint64_t target;
};

struct Obj {
    uint8_t pad00[0x100];
    Inner inner;
};

// Flushes either all staged chunks or a single chunk from the inner buffer to the target sink.
// src: reasoned name
void FlushRange(Obj* self, bool all) {
    if (all) {
        Inner* p = &self->inner;
        void* ptr = p->arr;
        for (int i = 0; i < 0x20; ++i) {
            BSResource_EntryBucketQueue_Process_CoordData(&p->target, &ptr);
        }
    } else {
        Inner* p = &self->inner;
        void* ptr = p->arr;
        BSResource_EntryBucketQueue_Process_CoordData(&p->target, &ptr);
    }
}
}   // namespace ns_BSResource_EntryDB_BSFaceGenDB_FG_DBTraits_FlushReleases_bool

// @f4 0x140673ac0  bsresource/BSResourceEntryDB.h:1691
namespace ns_BSResource_EntryDB_BSFaceGenDB_FG_DBTraits_FlushReleases {
// A visitor that carries one pointer.
struct Visitor {
    char* target;
};

void BSResource_EntryBucketQueue_Process_CoordData(char* container, Visitor* visitor);

// BSResource_EntryDB_BSFaceGenDB_FG_DBTraits_FlushReleases: visits the container at offset 0x10700 with a visitor pointing at offset 0x100.  src: reasoned name (placeholder kept)
void BSResource_EntryDB_BSFaceGenDB_FG_DBTraits_FlushReleases(char* self)
{
    Visitor visitor;
    visitor.target = self + 0x100;
    BSResource_EntryBucketQueue_Process_CoordData(visitor.target + 0x10600, &visitor);
}
}   // namespace ns_BSResource_EntryDB_BSFaceGenDB_FG_DBTraits_FlushReleases

// @f4 0x140673af0  bsresource/BSResourceEntryDB.h:1700
namespace ns_BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits_FlushReleases_bool {
extern "C" void BSResource_EntryBucketQueue_Process_lambda_f09b7d07(void* target, void** pptr);

struct Inner {
    uint8_t arr[0x11600];
    uint64_t target;
};

struct Obj {
    uint8_t pad00[0x100];
    Inner inner;
};

// Flushes either all staged chunks or a single chunk from the inner buffer to the target sink.
// src: reasoned name
void FlushRange(Obj* self, bool all) {
    if (all) {
        Inner* p = &self->inner;
        void* ptr = p->arr;
        for (int i = 0; i < 0x20; ++i) {
            BSResource_EntryBucketQueue_Process_lambda_f09b7d07(&p->target, &ptr);
        }
    } else {
        Inner* p = &self->inner;
        void* ptr = p->arr;
        BSResource_EntryBucketQueue_Process_lambda_f09b7d07(&p->target, &ptr);
    }
}
}   // namespace ns_BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits_FlushReleases_bool

// @f4 0x140673b70  bsresource/BSResourceEntryDB.h:1691
namespace ns_BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits_FlushReleases {
// A visitor that carries one pointer.
struct Visitor {
    char* target;
};

void BSResource_EntryBucketQueue_Process_lambda_f09b7d07(char* container, Visitor* visitor);

// BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits_FlushReleases: visits the container at offset 0x11700 with a visitor pointing at offset 0x100.  src: reasoned name (placeholder kept)
void BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits_FlushReleases(char* self)
{
    Visitor visitor;
    visitor.target = self + 0x100;
    BSResource_EntryBucketQueue_Process_lambda_f09b7d07(visitor.target + 0x11600, &visitor);
}
}   // namespace ns_BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits_FlushReleases

// @f4 0x140673c50  bsresource/BSResourceEntryDB.h:768
namespace ns_BSResource_EntryDBBase_ForceLoadEntry_BSFaceGenDB_TRI_BSTSmartPointer_TriData_BSTSmartPointerIntrusiveRefCount_IEntryDB {
// BSResource::EntryDBBase<BSFaceGenDB::TRI traits>::ForceLoadEntry  // src: PDB 1.10.155

struct FixedString
{
    void* data;
};

struct FaceGenTriUserArgs
{
    FixedString WrinkleMapPath;
    unsigned int uiBaseVertexCount;
    bool bHair;
    bool bOverrideBaseVertexCount;
    bool bHasWrinkleData;
};

struct FaceGenTriCArgs
{
    FaceGenTriUserArgs UserArgs;
    FixedString NameText;
};

struct FaceGenTriBucket
{
    void* slots[3];
};

struct FaceGenReleaseQueue
{
    FaceGenTriBucket Buckets[32];
    volatile unsigned int uiStep;
};

struct FaceGenStreamer
{
    char unused;
};

struct FaceGenTriEntryDB
{
    char pad0[0x100];
    FaceGenStreamer EStreamer;
    char pad1[0x114ff];
    FaceGenReleaseQueue ReleaseQueue;
};

extern "C" void BSFixedString_ctor(FixedString* pString);
extern "C" void BSFixedString_dtor(FixedString* pString);
extern "C" void* BSResource_Streamer_PopMatchingEntry_BSTSmartPointer(FaceGenStreamer* pStreamer, void* apEntry, FaceGenTriCArgs* pArgs);
extern "C" void BSResource_EntryDBBase_LoadEntryFromQueue_BSFaceGenDB(FaceGenTriEntryDB* pDB, void* apEntry, FaceGenTriCArgs* pArgs, bool bImmediate);
extern "C" int BSResource_EntryDBBaseUtil_ForceWaitAction(void* apEntry, void* pIEntryDB);
extern "C" void BSResource_EntryQueue_Push_TRI(FaceGenTriBucket* pBucket, void* apEntry);

void BSResource_EntryDBBase_ForceLoadEntry_BSFaceGenDB_TRI_BSTSmartPointer_TriData_BSTSmartPointerIntrusiveRefCount_IEntryDB(FaceGenTriEntryDB* pDB, void* apEntry, void* arIEntryDB)
{
    FaceGenTriCArgs cargs;
    BSFixedString_ctor(&cargs.UserArgs.WrinkleMapPath);
    cargs.UserArgs.uiBaseVertexCount = 0;
    cargs.UserArgs.bHair = false;
    cargs.UserArgs.bOverrideBaseVertexCount = false;
    cargs.UserArgs.bHasWrinkleData = false;
    BSFixedString_ctor(&cargs.NameText);

    if (BSResource_Streamer_PopMatchingEntry_BSTSmartPointer(&pDB->EStreamer, apEntry, &cargs) != nullptr)
    {
        BSResource_EntryDBBase_LoadEntryFromQueue_BSFaceGenDB(pDB, apEntry, &cargs, false);
    }
    else if (BSResource_EntryDBBaseUtil_ForceWaitAction(apEntry, arIEntryDB) == 1)
    {
        unsigned int bucketIndex = pDB->ReleaseQueue.uiStep + 31;
        bucketIndex &= 0x1F;
        BSResource_EntryQueue_Push_TRI(&pDB->ReleaseQueue.Buckets[bucketIndex], apEntry);
    }

    BSFixedString_dtor(&cargs.NameText);
    BSFixedString_dtor(&cargs.UserArgs.WrinkleMapPath);
}
}   // namespace ns_BSResource_EntryDBBase_ForceLoadEntry_BSFaceGenDB_TRI_BSTSmartPointer_TriData_BSTSmartPointerIntrusiveRefCount_IEntryDB

// @f4 0x140673d30  bsresource/BSResourceEntryDB.h:795
namespace ns_BSResource_EntryDBBase_GetEntry_CoordData {
struct Handle {
    void* value;
};

struct Owner {
    char pad_a[0x80];
    char table;
};

extern void* BSResource_REntryCache_Acquire_FG_CoordData(char* table, void* key, void (*callback)());
extern void BSResource_REntryCache_NoOpFunctor_CoordData();
extern void* BSResource_REntryCache_AcquireIfExist_CoordData(char* table, void* key);
extern void BSResource_SDirectory2_GetReader(Handle* handle);
extern bool BSResource_SDirectory2_Exists(void* value, void* key);
extern void* BSResource_REntryCache_Acquire_lambda_e1fd40ef(char* table, void* key, Handle** handle);
extern void BSResource_SDirectory2_HandlePolicy_ReleaseReader(void* value);

// Finds or creates an entry and stores it through the output pointer.
bool BSResource_EntryDBBase_GetEntry_CoordData(Owner* owner, void* arNameID, void** output, bool abCreateIfNotExist)
{
    void* entry;
    if (abCreateIfNotExist) {
        entry = BSResource_REntryCache_Acquire_FG_CoordData(&owner->table, arNameID, BSResource_REntryCache_NoOpFunctor_CoordData);
    } else {
        entry = BSResource_REntryCache_AcquireIfExist_CoordData(&owner->table, arNameID);
        if (!entry) {
            Handle handle;
            BSResource_SDirectory2_GetReader(&handle);
            if (BSResource_SDirectory2_Exists(handle.value, arNameID)) {
                Handle* createStream = &handle;
                entry = BSResource_REntryCache_Acquire_lambda_e1fd40ef(&owner->table, arNameID, &createStream);
            }
            BSResource_SDirectory2_HandlePolicy_ReleaseReader(handle.value);
        }
    }
    *output = entry;
    return entry != 0;
}
}   // namespace ns_BSResource_EntryDBBase_GetEntry_CoordData

// @f4 0x140673de0  bsresource/BSResourceEntryDB.h:795
namespace ns_BSResource_EntryDBBase_GetEntry_TRI {
struct Resource;
struct ResourceId;
struct ResourceCache;
struct ResourceRegistry;

struct RegistryReadLock
{
    ResourceRegistry* registry;
};

struct CacheReadContext
{
    RegistryReadLock* lock;
};

typedef void (*LoadCallback)();

Resource* BSResource_REntryCache_Acquire_TRI_TriData(ResourceCache* cache, const ResourceId& id, LoadCallback callback);
Resource* BSResource_REntryCache_AcquireIfExist_TRI(ResourceCache* cache, const ResourceId& id);
Resource* BSResource_REntryCache_Acquire_lambda_08270107(ResourceCache* cache, const ResourceId& id, CacheReadContext* context);
void BSResource_REntryCache_NoOpFunctor_TRI();
void BSResource_SDirectory2_GetReader(RegistryReadLock* lock);
bool BSResource_SDirectory2_Exists(ResourceRegistry* registry, const ResourceId& id);
void BSResource_SDirectory2_HandlePolicy_ReleaseReader(ResourceRegistry* registry);

struct ResourceLoader
{
    ResourceCache* Cache()
    {
        return reinterpret_cast<ResourceCache*>(reinterpret_cast<uint8_t*>(this) + 0x80);
    }

    bool BSResource_EntryDBBase_GetEntry_TRI(const ResourceId& id, Resource*& result, bool queueLoad);
};

bool ResourceLoader::BSResource_EntryDBBase_GetEntry_TRI(const ResourceId& arNameID, Resource*& result, bool abCreateIfNotExist)
{
    Resource* resource;
    if (abCreateIfNotExist)
    {
        resource = BSResource_REntryCache_Acquire_TRI_TriData(Cache(), arNameID, BSResource_REntryCache_NoOpFunctor_TRI);
    }
    else
    {
        ResourceCache* cache = Cache();
        resource = BSResource_REntryCache_AcquireIfExist_TRI(cache, arNameID);
        if (!resource)
        {
            RegistryReadLock lock;
            BSResource_SDirectory2_GetReader(&lock);
            if (BSResource_SDirectory2_Exists(lock.registry, arNameID))
            {
                CacheReadContext createStream = { &lock };
                resource = BSResource_REntryCache_Acquire_lambda_08270107(cache, arNameID, &createStream);
            }
            BSResource_SDirectory2_HandlePolicy_ReleaseReader(lock.registry);
        }
    }
    result = resource;
    return resource != 0;
}
}   // namespace ns_BSResource_EntryDBBase_GetEntry_TRI

// @f4 0x140673eb0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_BSFaceGenDB_FG {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BSFaceGenDB_FG;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_BSFaceGenDB_FG;
Singleton* BSResource_EntryDB_BSFaceGenDB_FG_DBTraits_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_BSFaceGenDB_FG()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSFaceGenDB_FG)
        BSTSingletonSDMBase_pinstanceS_BSFaceGenDB_FG = BSResource_EntryDB_BSFaceGenDB_FG_DBTraits_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSFaceGenDB_FG);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSFaceGenDB_FG

// @f4 0x140673ee0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_TRI {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_TRI;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_TRI;
Singleton* BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_TRI()
{
    if (!BSTSingletonSDMBase_pinstanceS_TRI)
        BSTSingletonSDMBase_pinstanceS_TRI = BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_TRI);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_TRI

// @f4 0x140673f10  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_BSFaceGenDB_FG {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BSFaceGenDB_FG;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_BSFaceGenDB_FG;
Singleton* BSResource_EntryDB_BSFaceGenDB_FG_DBTraits_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_BSFaceGenDB_FG()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSFaceGenDB_FG)
        BSTSingletonSDMBase_pinstanceS_BSFaceGenDB_FG = BSResource_EntryDB_BSFaceGenDB_FG_DBTraits_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSFaceGenDB_FG);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSFaceGenDB_FG

// @f4 0x140673f40  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_TRI {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_TRI;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_TRI;
Singleton* BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_TRI()
{
    if (!BSTSingletonSDMBase_pinstanceS_TRI)
        BSTSingletonSDMBase_pinstanceS_TRI = BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_TRI);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_TRI

// @f4 0x140673f70  bscore/bstintrusiverbtree.h:94
namespace ns_BSTIntrusiveRBTree_Insert_CoordData {
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class M> class BSTSmartPointer {};
namespace BSFaceGenDB { namespace FG { class CoordData; struct DBTraits {}; } }

namespace BSResource {
template <class T, class U> class Entry {};
template <class T> class EntryDB {};
template <class T, class U> struct EntryDBTraits { struct CArgs {}; };
template <class T, class U> class RHandleType {};

template <class HandleT, uint32_t N>
struct StreamerTraits {
    struct StreamRequest {
        uint64_t KeyHigh;
        uint64_t KeyLow;
        StreamRequest* pLeft;
        StreamRequest* pRight;
        StreamRequest** ppRoot;
        uint64_t ParentAndBlack;
        StreamRequest** ppTableSlot;
        void* pEntry;
    };

    struct StreamRequestKey {
        const StreamRequest* pReq;

        explicit StreamRequestKey(const StreamRequest* req) : pReq(req) {}

        bool operator<(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow < o.pReq->KeyLow)) | (pReq->KeyHigh < o.pReq->KeyHigh);
        }

        bool operator>(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow > o.pReq->KeyLow)) | (pReq->KeyHigh > o.pReq->KeyHigh);
        }
    };

    struct RBTNodeAccess {
        static StreamRequest* GetLeftChild(const StreamRequest* n) { return n->pLeft; }
        static StreamRequest* GetRightChild(const StreamRequest* n) { return n->pRight; }
        static void SetLeftChild(StreamRequest* n, StreamRequest* c) { n->pLeft = c; }
        static void SetRightChild(StreamRequest* n, StreamRequest* c) { n->pRight = c; }
        static StreamRequest* GetParent(const StreamRequest* n) {
            return reinterpret_cast<StreamRequest*>(n->ParentAndBlack & ~static_cast<uintptr_t>(1));
        }
        static bool IsRed(const StreamRequest* n) {
            return (~n->ParentAndBlack & 1) != 0;
        }
        static StreamRequestKey GetKey(const StreamRequest* n);
    };
};

}  // namespace BSResource

typedef BSResource::StreamerTraits<
    BSResource::RHandleType<
        BSResource::Entry<
            BSTSmartPointer<BSFaceGenDB::FG::CoordData, BSTSmartPointerIntrusiveRefCount>,
            BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits, BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> >::CArgs>,
        BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> >,
    512> Traits;

extern "C" const Traits::StreamRequest BSResource_StreamerTraits_MaxKeyValue_CoordData;

template <>
inline Traits::StreamRequestKey Traits::RBTNodeAccess::GetKey(const Traits::StreamRequest* n) {
    return n ? StreamRequestKey(n) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue_CoordData);
}

template <class Node, class Key, class Access>
class BSTIntrusiveRBTree {
    struct LeftRight {};
    struct RightLeft {};

    template <class Dir>
    static bool ResolveInsertUpwards(Node*& arpTreeRoot, Node*& apCurrent, Node*& apParent, Node* apGrandParent);

public:
    static void Insert(Node*& arpTreeRoot, Node* apInsertNode, Node*& arpCurrent);
};

// src: PC_PDB_2019 0x140673f70
template <>
void BSTIntrusiveRBTree<
    Traits::StreamRequest,
    Traits::StreamRequestKey,
    Traits::RBTNodeAccess>::Insert(
    Traits::StreamRequest*& arpTreeRoot,
    Traits::StreamRequest* apInsertNode,
    Traits::StreamRequest*& arpCurrent) {
    if (!arpTreeRoot) {
        apInsertNode->ParentAndBlack = 1;
        apInsertNode->ppRoot = &arpTreeRoot;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    Traits::StreamRequest* pparent;
    Traits::StreamRequest* pcurrent = arpTreeRoot;
    const Traits::StreamRequestKey& insertKey = Traits::RBTNodeAccess::GetKey(apInsertNode);
    bool found = false;
    do {
        pparent = pcurrent;
        const Traits::StreamRequestKey& curKey = Traits::RBTNodeAccess::GetKey(pcurrent);
        if (insertKey < curKey) {
            pcurrent = pcurrent->pLeft;
        } else if (insertKey > curKey) {
            pcurrent = pcurrent->pRight;
        } else {
            arpCurrent = pcurrent;
            found = true;
        }
    } while (pcurrent && !found);

    if (!found) {
        Traits::StreamRequest* cur = apInsertNode;
        Traits::StreamRequest* par = pparent;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->ParentAndBlack = reinterpret_cast<uintptr_t>(par) & ~static_cast<uintptr_t>(1);
        cur->ppRoot = &arpTreeRoot;
        if (insertKey < Traits::RBTNodeAccess::GetKey(par)) {
            par->pLeft = apInsertNode;
        } else {
            par->pRight = apInsertNode;
        }
        if (Traits::RBTNodeAccess::IsRed(par)) {
            for (;;) {
                Traits::StreamRequest* grandParent = Traits::RBTNodeAccess::GetParent(par);
                bool done = (par == grandParent->pLeft)
                    ? ResolveInsertUpwards<LeftRight>(arpTreeRoot, cur, pparent, grandParent)
                    : ResolveInsertUpwards<RightLeft>(arpTreeRoot, cur, pparent, grandParent);
                if (done) {
                    break;
                }
                par = pparent;
            }
        }
        arpCurrent = apInsertNode;
    }
}
}   // namespace ns_BSTIntrusiveRBTree_Insert_CoordData

// @f4 0x140674180  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSFaceGenDB_FG {
// BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBSFaceGenDB_FG_DBTraits {
public:
    virtual ~BSResource_EntryDBBSFaceGenDB_FG_DBTraits();
};

extern BSResource_EntryDBBSFaceGenDB_FG_DBTraits* BSTSingletonSDMBase_pinstanceS_BSFaceGenDB_FG;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>,BSTSingletonSDMOpStaticBuffer>
struct BSResource_EntryDBBSFaceGenDB_FG_DBTraitsSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBSFaceGenDB_FG_DBTraitsSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSFaceGenDB_FG) {
        BSTSingletonSDMBase_pinstanceS_BSFaceGenDB_FG->~BSResource_EntryDBBSFaceGenDB_FG_DBTraits();
        BSTSingletonSDMBase_pinstanceS_BSFaceGenDB_FG = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSFaceGenDB_FG

// @f4 0x1406741b0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_TRI {
// BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBSFaceGenDB_TRI_DBTraits {
public:
    virtual ~BSResource_EntryDBBSFaceGenDB_TRI_DBTraits();
};

extern BSResource_EntryDBBSFaceGenDB_TRI_DBTraits* BSTSingletonSDMBase_pinstanceS_TRI;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>,BSTSingletonSDMOpStaticBuffer>
struct BSResource_EntryDBBSFaceGenDB_TRI_DBTraitsSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBSFaceGenDB_TRI_DBTraitsSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_TRI) {
        BSTSingletonSDMBase_pinstanceS_TRI->~BSResource_EntryDBBSFaceGenDB_TRI_DBTraits();
        BSTSingletonSDMBase_pinstanceS_TRI = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_TRI

// @f4 0x1406741e0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSFaceGenDB_FG {
// BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBSFaceGenDB_FG_DBTraits {
public:
    virtual ~BSResource_EntryDBBSFaceGenDB_FG_DBTraits();
};

extern BSResource_EntryDBBSFaceGenDB_FG_DBTraits* BSTSingletonSDMBase_pinstanceS_BSFaceGenDB_FG;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>>>>
struct BSResource_EntryDBBSFaceGenDB_FG_DBTraitsSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBSFaceGenDB_FG_DBTraitsSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSFaceGenDB_FG) {
        BSTSingletonSDMBase_pinstanceS_BSFaceGenDB_FG->~BSResource_EntryDBBSFaceGenDB_FG_DBTraits();
        BSTSingletonSDMBase_pinstanceS_BSFaceGenDB_FG = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSFaceGenDB_FG

// @f4 0x140674210  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_TRI {
// BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBSFaceGenDB_TRI_DBTraits {
public:
    virtual ~BSResource_EntryDBBSFaceGenDB_TRI_DBTraits();
};

extern BSResource_EntryDBBSFaceGenDB_TRI_DBTraits* BSTSingletonSDMBase_pinstanceS_TRI;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>>>>
struct BSResource_EntryDBBSFaceGenDB_TRI_DBTraitsSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBSFaceGenDB_TRI_DBTraitsSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_TRI) {
        BSTSingletonSDMBase_pinstanceS_TRI->~BSResource_EntryDBBSFaceGenDB_TRI_DBTraits();
        BSTSingletonSDMBase_pinstanceS_TRI = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_TRI

// @f4 0x1406743f0  bscore/bstlocklessqueue.h:289
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_CoordData {
// Fixed-size lock-free ring of 1024 pointer slots with read, write and reclaim cursors.
struct Ring
{
    void* slots[0x400];
    volatile long readIndex;      // 2000
    uint8_t pad2004[0x2080 - 0x2004];
    volatile long reclaimIndex;   // 2080
    uint8_t pad2084[0x2100 - 0x2084];
    volatile long writeIndex;     // 2100

    void* BSTLocklessQueue_PtrMultiProdCons_Next_CoordData();
};

// src: reasoned name unknown; kept as the placeholder.
// Takes the next item out of the ring, then advances the reclaim cursor over emptied slots.
void* Ring::BSTLocklessQueue_PtrMultiProdCons_Next_CoordData()
{
    long idx;
    for (;;)
    {
        idx = readIndex;
        if (idx == writeIndex)
            return 0;
        if (_InterlockedCompareExchange(&readIndex, idx + 1, idx) == idx)
            break;
    }
    void* item = slots[(uint32_t)idx & 0x3ff];
    slots[(uint32_t)idx & 0x3ff] = 0;

    long cur = reclaimIndex;
    while (slots[(uint32_t)reclaimIndex & 0x3ff] == 0 && reclaimIndex != readIndex)
    {
        if (_InterlockedCompareExchange(&reclaimIndex, cur + 1, cur) != cur)
            break;
        cur = reclaimIndex;
    }
    return item;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_CoordData

// @f4 0x1406744b0  bsresource/bsresourceentrycache.h:69
namespace ns_BSResource_REntryCache_NoOpFunctor_CoordData {
// Does nothing (an empty override or callback).
void BSResource_REntryCache_NoOpFunctor_CoordData()
{
}
}   // namespace ns_BSResource_REntryCache_NoOpFunctor_CoordData

// @f4 0x1406744c0  bsresource/bsresourceentrycache.h:69
namespace ns_BSResource_REntryCache_NoOpFunctor_TRI {
// Does nothing (an empty override or callback).
void BSResource_REntryCache_NoOpFunctor_TRI()
{
}
}   // namespace ns_BSResource_REntryCache_NoOpFunctor_TRI

// @f4 0x1406744d0  bsresource/BSResourceEntryDB.h:845
namespace ns_BSResource_EntryDBBase_OnWaitForEntry_CoordData {
extern "C" bool BSResource_EntryDBBaseUtil_WaitForEntry(void* self, uint8_t arg2, uint32_t arg3, void* arg4);
extern "C" void BSResource_EntryDBBase_ForceLoadEntry_CoordData(void* self, void* arg2, void* arg3);

extern "C" void BSResource_EntryDBBase_OnWaitForEntry_CoordData(void* self, void* apEntry, uint8_t abFlush, uint32_t auiMaxPriority, void* arEntryDB)
{
    if (!BSResource_EntryDBBaseUtil_WaitForEntry(apEntry, abFlush, auiMaxPriority, arEntryDB)) {
        BSResource_EntryDBBase_ForceLoadEntry_CoordData(self, apEntry, arEntryDB);
    }
}
}   // namespace ns_BSResource_EntryDBBase_OnWaitForEntry_CoordData

// @f4 0x140674520  bsresource/BSResourceEntryDB.h:845
namespace ns_BSResource_EntryDBBase_OnWaitForEntry_TRI {
extern "C" bool BSResource_EntryDBBaseUtil_WaitForEntry(void* self, uint8_t arg2, uint32_t arg3, void* arg4);
extern "C" void BSResource_EntryDBBase_ForceLoadEntry_BSFaceGenDB_TRI_BSTSmartPointer_TriData_BSTSmartPointerIntrusiveRefCount_IEntryDB(void* self, void* arg2, void* arg3);

extern "C" void BSResource_EntryDBBase_OnWaitForEntry_TRI(void* self, void* apEntry, uint8_t abFlush, uint32_t auiMaxPriority, void* arEntryDB)
{
    if (!BSResource_EntryDBBaseUtil_WaitForEntry(apEntry, abFlush, auiMaxPriority, arEntryDB)) {
        BSResource_EntryDBBase_ForceLoadEntry_BSFaceGenDB_TRI_BSTSmartPointer_TriData_BSTSmartPointerIntrusiveRefCount_IEntryDB(self, apEntry, arEntryDB);
    }
}
}   // namespace ns_BSResource_EntryDBBase_OnWaitForEntry_TRI

// @f4 0x140674570  shared/facegen/BSFaceGenDB.cpp:495
namespace ns_BSFaceGenDB_OutputDataInfoFunctor_OutputName {
extern "C" void* BSFixedString_QString(void* self);
extern "C" int BSsprintf_char_uint64(char* buffer, uint64_t size, const char* format, ...);
extern "C" void NiBinaryStream_PutS(void* self, void* a);
extern "C" char str_3u_s[];

struct Cls {
    uint8_t unk00[0x208];
    void* ptr208;
};

extern "C" void BSFaceGenDB_OutputDataInfoFunctor_OutputName(Cls* self, void* arData)
{
    void* r = BSFixedString_QString(reinterpret_cast<uint8_t*>(arData) + 8);
    uint32_t n = *reinterpret_cast<uint32_t*>(arData);
    BSsprintf_char_uint64(reinterpret_cast<char*>(self), 0x208, str_3u_s, n - 1, r);
    void* p = self->ptr208;
    NiBinaryStream_PutS(p, self);
}
}   // namespace ns_BSFaceGenDB_OutputDataInfoFunctor_OutputName

// @f4 0x140674610  bsresource/bsresourceentryqueue.h:71
namespace ns_BSResource_EntryQueue_Pop_CoordData {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t pad[0x18];
    QueueNode* next;
};

struct LockedQueue {
    long lock;
    uint32_t pad_04;
    QueueNode* head;
    QueueNode** tail;
};

// Pops the head of a lock-protected queue into *out; returns whether one was taken.
bool BSResource_EntryQueue_Pop_CoordData(LockedQueue* queue, QueueNode** arpEntry)
{
    unsigned int spins = 0;
    while (_InterlockedCompareExchange(&queue->lock, 1, 0) != 0) {
        if (spins < 10000) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();
    bool popped;
    QueueNode* node = queue->head;
    if (node) {
        *arpEntry = node;
        queue->head = node->next;
        node->next = 0;
        popped = true;
        if (queue->head == 0)
            queue->tail = &queue->head;
    } else {
        popped = false;
    }
    _mm_mfence();
    _InterlockedExchange(&queue->lock, 0);
    return popped;
}
}   // namespace ns_BSResource_EntryQueue_Pop_CoordData

// @f4 0x1406746b0  bsresource/bsresourceentryqueue.h:71
namespace ns_BSResource_EntryQueue_Pop_TRI {
extern "C" __declspec(dllimport) void Sleep(unsigned long dwMilliseconds);

struct WaitNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    WaitNode* next;
};

struct SpinQueue {
    volatile long lock;
    uint32_t unk04;
    WaitNode* head;
    WaitNode** tail;
};

// Pop the first queued node while holding the queue's spin lock.
bool BSResource_EntryQueue_Pop_TRI(SpinQueue* q, WaitNode** arpEntry) {
    unsigned int spins = 0;
    while (_InterlockedCompareExchange(&q->lock, 1, 0) != 0) {
        if (spins < 10000u) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();
    WaitNode* node = q->head;
    bool got;
    if (node != nullptr) {
        *arpEntry = node;
        q->head = node->next;
        node->next = nullptr;
        got = true;
        if (q->head == nullptr)
            q->tail = &q->head;
    } else {
        got = false;
    }
    _mm_mfence();
    _InterlockedExchange(&q->lock, 0);
    return got;
}
}   // namespace ns_BSResource_EntryQueue_Pop_TRI

// @f4 0x140674c80  bsresource/bsresourcestreamer.h:653
namespace ns_BSResource_Streamer_PopMatchingEntry_CoordData {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest {
    uint64_t uiKey;
    uint8_t pad08[0x10];
    StreamRequest* pNextDead;
    uint8_t pad20[0x10];
    StreamRequest** ppSlot;
    Entry* pEntry;
};

struct LightLock {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock {
    LightLock* pLock;
    explicit AutoLightLock(LightLock& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct BSFixedString {
    const char* pData;
    BSFixedString& operator=(const BSFixedString& rhs);
};

struct CArgs {
    uint8_t bFlag;
    BSFixedString str;
};

} // namespace BSResource

extern "C" {
void __fastcall BSResource_Streamer_ConsumeToSchedule_CoordData(void* streamer, BSResource::StreamRequest** appDeadHead);
BSResource::StreamRequest* __fastcall BSResource_Streamer_TableFind_CoordData(void* streamer, const BSResource::Entry* entry);
void* __fastcall BSFixedString_operator_assign(void* dst, const void* src);
BSResource::StreamRequest* __fastcall BSTIntrusiveRBTree_Iterate_CoordData(BSResource::StreamRequest* node);
void __fastcall BSTIntrusiveRBTree_Remove_CoordData(BSResource::StreamRequest* node);
void __fastcall BSResource_Streamer_ReleaseRequestList_CoordData(void* streamer, BSResource::StreamRequest*& arpDeadHead);
}

inline BSResource::BSFixedString& BSResource::BSFixedString::operator=(const BSResource::BSFixedString& rhs) {
    BSFixedString_operator_assign(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer {
    uint8_t pad00[0x2000];
    StreamRequest aRequests[1];
    uint8_t padMid[0xc3c0];
    CArgs aArgs[512];
    LightLock kLock;
    uint8_t padLock[0x8c];
    StreamRequest* pBestNode;
    StreamRequest* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry* PopMatchingEntry(const Entry* apEntry, CArgs& arArgs);
};

// Pops a matching stream request for the given entry from the streamer queue.
// src: PC_PDB_2019 0x140674c80
Entry* Streamer::PopMatchingEntry(const Entry* apEntry, CArgs& arArgsResult) {
    Entry* pResult = 0;
    StreamRequest* pdead = 0;
    BSResource_Streamer_ConsumeToSchedule_CoordData(this, &pdead);
    {
        AutoLightLock guard(kLock);
        StreamRequest* pReq = BSResource_Streamer_TableFind_CoordData(this, apEntry);
        if (pReq) {
            pResult = pReq->pEntry;
            arArgsResult = aArgs[static_cast<uint32_t>(pReq - aRequests)];
            pReq->pEntry = 0;
            if (pReq == pBestNode) {
                pBestNode = BSTIntrusiveRBTree_Iterate_CoordData(pReq);
            }
            BSTIntrusiveRBTree_Remove_CoordData(pReq);
            StreamRequest** ppSlot = pReq->ppSlot;
            *ppSlot = pSentinel;
            StreamRequest* pOld = pdead;
            pReq->ppSlot = 0;
            --uiActiveCount;
            pdead = pReq;
            pReq->pNextDead = pOld;
        }
    }
    BSResource_Streamer_ReleaseRequestList_CoordData(this, pdead);
    return pResult;
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_PopMatchingEntry_CoordData

// @f4 0x140675180  bsresource/bsresourcestreamer.h:273
namespace ns_BSResource_Streamer_PruneHeadProcessed_CoordData {
struct TrackedTreeObj {
    uint32_t fields0[3];
    uint32_t flags;
};

struct TaggedRBNode {
    uint64_t fields0[2];
    TaggedRBNode* left;
    TaggedRBNode* right;
    uint64_t keyValue;
    uintptr_t parentAndColor;
    void** backPtr;
    TrackedTreeObj* obj;

    TaggedRBNode* GetParent() const {
        return reinterpret_cast<TaggedRBNode*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
};

struct RBTreeOwner {
    uint8_t headerData[0x10490];
    TaggedRBNode* minNode;
    void* sentinel;
    uint32_t count;
};

extern void BSTIntrusiveRBTree_Remove_CoordData(TaggedRBNode* node);

// src: reasoned name (prune expired RB-tree front entries onto free list)
TaggedRBNode* PruneExpiredTreeNodes(RBTreeOwner* owner, TaggedRBNode** freeList) {
    TaggedRBNode* cur = owner->minNode;
    while (cur != 0) {
        TrackedTreeObj* obj = cur->obj;
        if (obj != 0) {
            uint32_t st = obj->flags & 0x70000000u;
            if (st != 0x30000000u && st != 0x40000000u && st != 0x50000000u) {
                break;
            }
        }
        TaggedRBNode* child = cur;
        TaggedRBNode* next = 0;
        if (cur->right != 0) {
            next = cur->right;
            while (next->left != 0) {
                next = next->left;
            }
        } else {
            TaggedRBNode* parent = cur->GetParent();
            while (parent != 0 && next == 0) {
                if (parent->left == child) {
                    next = parent;
                } else {
                    child = parent;
                    parent = parent->GetParent();
                }
            }
        }
        if (cur == owner->minNode) {
            owner->minNode = next;
        }
        BSTIntrusiveRBTree_Remove_CoordData(cur);
        *cur->backPtr = owner->sentinel;
        cur->backPtr = 0;
        --owner->count;
        cur->right = *freeList;
        *freeList = cur;
        cur = next;
    }
    return cur;
}
}   // namespace ns_BSResource_Streamer_PruneHeadProcessed_CoordData

// @f4 0x1406752b0  bsresource/bsresourcestreamer.h:273
namespace ns_BSResource_Streamer_PruneHeadProcessed_TRI {
struct TrackedTreeObj {
    uint32_t fields0[3];
    uint32_t flags;
};

struct TaggedRBNode {
    uint64_t fields0[2];
    TaggedRBNode* left;
    TaggedRBNode* right;
    uint64_t keyValue;
    uintptr_t parentAndColor;
    void** backPtr;
    TrackedTreeObj* obj;

    TaggedRBNode* GetParent() const {
        return reinterpret_cast<TaggedRBNode*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
};

struct RBTreeOwner {
    uint8_t headerData[0x11490];
    TaggedRBNode* minNode;
    void* sentinel;
    uint32_t count;
};

extern void BSTIntrusiveRBTree_Remove_TRI(TaggedRBNode* node);

// src: reasoned name (prune expired RB-tree front entries onto free list)
TaggedRBNode* PruneExpiredTreeNodes(RBTreeOwner* owner, TaggedRBNode** freeList) {
    TaggedRBNode* cur = owner->minNode;
    while (cur != 0) {
        TrackedTreeObj* obj = cur->obj;
        if (obj != 0) {
            uint32_t st = obj->flags & 0x70000000u;
            if (st != 0x30000000u && st != 0x40000000u && st != 0x50000000u) {
                break;
            }
        }
        TaggedRBNode* child = cur;
        TaggedRBNode* next = 0;
        if (cur->right != 0) {
            next = cur->right;
            while (next->left != 0) {
                next = next->left;
            }
        } else {
            TaggedRBNode* parent = cur->GetParent();
            while (parent != 0 && next == 0) {
                if (parent->left == child) {
                    next = parent;
                } else {
                    child = parent;
                    parent = parent->GetParent();
                }
            }
        }
        if (cur == owner->minNode) {
            owner->minNode = next;
        }
        BSTIntrusiveRBTree_Remove_TRI(cur);
        *cur->backPtr = owner->sentinel;
        cur->backPtr = 0;
        --owner->count;
        cur->right = *freeList;
        *freeList = cur;
        cur = next;
    }
    return cur;
}
}   // namespace ns_BSResource_Streamer_PruneHeadProcessed_TRI

// @f4 0x140675660  bsresource/BSResourceEntryDB.h:549
namespace ns_BSResource_EntryDBBase_QueueToStreamer_CoordData {
// src: PC_PDB_2019 (BSFixedString, reduced)
class BSFixedString
{
public:
    BSFixedString(const char* apString) throw();
    BSFixedString(const BSFixedString& arString) throw();
    ~BSFixedString() throw();

    const char* pData;   // 00
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefCountPolicy>, only named here)
struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pObject;
};

namespace BSFaceGenDB {
namespace FG {
class CoordData;
}
}

namespace BSResource {

// src: PC_PDB_2019 (BSResource::ErrorCode)
enum ErrorCode
{
    RC_OK = 0,
    RC_FAILED = 1,
    RC_QUEUED = 6
};

template <class Traits>
class EntryDB;

// src: PC_PDB_2019 (BSResource::Entry<T, CArgs>, reduced to the state flags)
template <class T, class CArgsT>
class Entry
{
public:
    typedef CArgsT CArgs;

    enum
    {
        STATE_MASK = 0x70000000,
        STATE_LOADED = 0x30000000
    };

    bool IsLoaded() const { return (uiFlags & STATE_MASK) == STATE_LOADED; }

    void* pUnk00;            // 00
    unsigned int uiUnk08;    // 08
    unsigned int uiFlags;    // 0c
};

// src: PC_PDB_2019 (BSResource::EntryDBTraits<Traits, DB>)
template <class Traits, class DB>
struct EntryDBTraits
{
    // src: PC_PDB_2019 (CArgs: the user arguments and the entry name)
    struct CArgs
    {
        CArgs(const BSFixedString& arName, const typename Traits::ArgsType& arUserArgs) :
            UserArgs(arUserArgs),
            Name(arName)
        {
        }

        typename Traits::ArgsType UserArgs;   // 00
        BSFixedString Name;                   // 08
    };

    typedef Entry<typename Traits::T, CArgs> EntryType;
    typedef DB DBType;
    typedef typename Traits::ArgsType UserArgsType;
};

// src: PC_PDB_2019 (BSResource::RHandleType<Entry, DB>)
template <class E, class DB>
class RHandleType
{
public:
    typedef E EntryType;
};

// src: PC_PDB_2019 (BSResource::Streamer<Handle, N>, reduced to Request)
template <class Handle, int N>
class Streamer
{
public:
    typedef typename Handle::EntryType EntryType;

    bool Request(EntryType* apEntry, unsigned int aPriority, const typename EntryType::CArgs& arArgs) throw();
};

// src: PC_PDB_2019 (BSResource::EntryDBBaseUtil)
class EntryDBBaseUtil
{
public:
    void* pUnk00;   // 00
    void* pUnk08;   // 08
};

// src: PC_PDB_2019 (BSResource::EntryDBBase<Traits>, reduced)
template <class DBTraitsT>
struct EntryDBBase : public EntryDBBaseUtil
{
public:
    typedef typename DBTraitsT::EntryType EntryType;
    typedef typename DBTraitsT::CArgs CArgs;

    ErrorCode QueueToStreamer(const char* apNameText, EntryType* apEntry, unsigned int aPriority,
                              const typename DBTraitsT::UserArgsType& arUserArgs);

protected:
    bool PopIfSameOrBetter(unsigned int aPriority, bool abForce) throw();

private:
    bool LoadEntryFromQueue(EntryType* apEntry, const CArgs& arArgs, bool abBlocking) throw();

public:
    void* ECacheData[30];   // 10 (DBTraits base and entry cache, not used here)
    Streamer<RHandleType<EntryType, typename DBTraitsT::DBType>, 512> EStreamer;   // 100
};

}   // namespace BSResource

// src: PC_PDB_2019 (BSFaceGenDB::FG::DBTraits)
namespace BSFaceGenDB {
namespace FG {

struct DBTraits
{
    typedef BSTSmartPointer<CoordData, BSTSmartPointerIntrusiveRefCount> T;
    typedef bool ArgsType;
};

}   // namespace FG
}   // namespace BSFaceGenDB

namespace BSResource {

template <class Traits>
class EntryDB
{
};

}   // namespace BSResource

typedef BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,
                                  BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> > FaceGenEntryDBTraits;

// src: PC_PDB_2019 0x140675660
// Hands an entry to the streamer; when the streamer is full, drops queued requests of the same or lower priority
// and, if none can be dropped, loads the entry right away.
template <>
BSResource::ErrorCode BSResource::EntryDBBase<FaceGenEntryDBTraits>::QueueToStreamer(
    const char* apNameText, EntryType* apEntry, unsigned int aPriority,
    const bool& arUserArgs)
{
    CArgs cargs(BSFixedString(apNameText), arUserArgs);
    unsigned int popPriority = aPriority ? aPriority - 1 : 0;
    ErrorCode result = RC_QUEUED;
    while (!EStreamer.Request(apEntry, aPriority, cargs)) {
        if (!PopIfSameOrBetter(popPriority, true)) {
            LoadEntryFromQueue(apEntry, cargs, false);
            result = apEntry->IsLoaded() ? RC_OK : RC_FAILED;
            break;
        }
    }
    return result;
}
}   // namespace ns_BSResource_EntryDBBase_QueueToStreamer_CoordData

// @f4 0x140675760  bsresource/BSResourceEntryDB.h:549
namespace ns_BSResource_EntryDBBase_QueueToStreamer_TRI {
namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct BSFixedString {
    const char* pData;
};

struct CArgs {
    BSFixedString str0;
    uint32_t f8;
    uint8_t bC;
    uint8_t bD;
    uint8_t bE;
    uint8_t padF;
    BSFixedString str;
};

} // namespace BSResource

extern "C" {
BSResource::BSFixedString* BSFixedString_ctor_char(BSResource::BSFixedString* dst, const char* src);
BSResource::BSFixedString* BSFixedString_ctor_2(BSResource::BSFixedString* dst, const BSResource::BSFixedString* src);
void BSFixedString_dtor(BSResource::BSFixedString* str);
bool BSResource_Streamer_Request_TRI(void* streamer, BSResource::Entry* entry, uint32_t prio, const BSResource::CArgs* args);
bool BSResource_EntryDBBase_PopIfSameOrBetter_TRI(void* db, uint32_t prio, bool flag);
void BSResource_EntryDBBase_LoadEntryFromQueue_BSFaceGenDB(void* db, BSResource::Entry* entry, const BSResource::CArgs* args, uint32_t flag);
}

namespace BSResource {

struct EntryDBBase {
    uint8_t pad0[0x100];
    uint8_t kStreamer[8];

    uint32_t QueueToStreamer(const char* apPath, Entry* apEntry, uint32_t auiPriority, const CArgs& arArgs);
};

// Queues a resource entry to the streamer or loads it synchronously if the streamer queue is full.
// src: PC_PDB_2019 0x140675760
uint32_t EntryDBBase::QueueToStreamer(const char* apPath, Entry* apEntry, uint32_t auiPriority, const CArgs& arArgs) {
    BSFixedString tmp;
    BSFixedString* pTmp = BSFixedString_ctor_char(&tmp, apPath);

    CArgs local;
    BSFixedString_ctor_2(&local.str0, &arArgs.str0);
    local.f8 = arArgs.f8;
    local.bC = arArgs.bC;
    local.bD = arArgs.bD;
    local.bE = arArgs.bE;
    BSFixedString_ctor_2(&local.str, pTmp);
    BSFixedString_dtor(&tmp);

    uint32_t minPrio = auiPriority ? (auiPriority - 1) : 0;
    uint32_t res = 6;
    while (!BSResource_Streamer_Request_TRI(kStreamer, apEntry, auiPriority, &local)) {
        if (!BSResource_EntryDBBase_PopIfSameOrBetter_TRI(this, minPrio, true)) {
            BSResource_EntryDBBase_LoadEntryFromQueue_BSFaceGenDB(this, apEntry, &local, 0);
            res = ((apEntry->uiState & 0x70000000u) != 0x30000000u) ? 1u : 0u;
            break;
        }
    }

    BSFixedString_dtor(&local.str);
    BSFixedString_dtor(&local.str0);
    return res;
}

} // namespace BSResource
}   // namespace ns_BSResource_EntryDBBase_QueueToStreamer_TRI

// @f4 0x1406758a0  bsresource/BSResourceEntryDB.h:534
namespace ns_BSResource_EntryDBBase_Release_CoordData {
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits, ...> >::Release
// src: PC_PDB_2019
//
// Pushes an entry onto the release queue: the bucket is chosen from the current queue
// count, so the queue fills as a ring. Buckets are 24 bytes and the live count follows
// the array.

struct Entry;

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Entry *apEntry);
extern "C" void BSResource_EntryQueue_Push_CoordData(void *apBucket, Entry *apEntry);

struct Bucket
{
    char m_pad[0x18];
};

struct EntryBucketQueue
{
    Bucket       m_Buckets[32];         // +0x0000
    unsigned int m_uiCount;             // +0x0300
};

struct EntryDBBase
{
    char             m_pad00[0x10600];
    EntryBucketQueue ReleaseQueue;      // +0x10600

    void Release(Entry *apEntry);
};

void EntryDBBase::Release(Entry *apEntry)
{
    if (!BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry))
        return;

    EntryBucketQueue &queue = ReleaseQueue;

    unsigned int a[1];
    a[0] = queue.m_uiCount + 31;

    Bucket *bucket = &queue.m_Buckets[a[0] & 31];
    BSResource_EntryQueue_Push_CoordData(bucket, apEntry);
}
}   // namespace ns_BSResource_EntryDBBase_Release_CoordData

// @f4 0x140675910  bsresource/BSResourceEntryDB.h:315
namespace ns_BSResource_RHandleType_Release_CoordData {
extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode* apEntry);
extern "C" void BSResource_EntryQueue_Push_CoordData(void* apQueue, EntryNode* apEntry);

struct QueueSlot {
    EntryNode* pHead;
    EntryNode** ppTail;
    uint64_t uiLock;

    void Push(EntryNode* apEntry) {
        BSResource_EntryQueue_Push_CoordData(this, apEntry);
    }
};

struct BucketQueue {
    QueueSlot Buckets[32];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode* apEntry) {
        uint32_t s = uiStep + (32U - 1U);
        Buckets[s & (32U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr {
    uint64_t aHeader[8416];
    BucketQueue ReleaseQueue;
};

extern "C" EntryDBMgr* BSTSingletonSDMBase_pinstanceS_BSFaceGenDB_FG;

// src: PC_PDB_2019 0x140675910
void ReleaseHandle(EntryNode* apEntry) {
    if (apEntry) {
        EntryDBMgr* db = BSTSingletonSDMBase_pinstanceS_BSFaceGenDB_FG;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry)) {
            db->ReleaseQueue.Push(apEntry);
        }
    }
}
}   // namespace ns_BSResource_RHandleType_Release_CoordData

// @f4 0x140675b30  bscore/bstintrusiverbtree.h:204
namespace ns_BSTIntrusiveRBTree_Remove_CoordData {
struct TaggedRBNode {
    uint64_t entryField0;
    uint64_t entryField1;
    TaggedRBNode* left;
    TaggedRBNode* right;
    TaggedRBNode** rootPtr;
    uintptr_t parentAndColor;

    TaggedRBNode* GetParent() const {
        return reinterpret_cast<TaggedRBNode*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            parentAndColor |= 1;
        } else {
            parentAndColor &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_BSFaceGenDB(TaggedRBNode** rootPtr, TaggedRBNode*& x, TaggedRBNode*& xParent);
extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_BSFaceGenDB_2(TaggedRBNode** rootPtr, TaggedRBNode*& x, TaggedRBNode*& xParent);

// src: reasoned name (intrusive red-black tree node unlink with bit-0 color tag)
void UnlinkTaggedRBNode(TaggedRBNode* node) {
    bool isBlack = node->IsBlack();
    TaggedRBNode** rootPtr = node->rootPtr;
    TaggedRBNode* x;
    TaggedRBNode* pparent;
    TaggedRBNode* y = node;
    TaggedRBNode* cx;
    TaggedRBNode* cp;

    TaggedRBNode* left = node->left;
    TaggedRBNode* right = 0;
    if (left == 0) {
        cx = node->right;
        x = cx;
    } else {
        right = node->right;
        if (right == 0) {
            cx = left;
            x = cx;
        } else {
            y = right;
            while (y->left != 0) {
                y = y->left;
            }
            cx = y->right;
            x = cx;
        }
    }

    if (y == node) {
        cp = node->GetParent();
        pparent = cp;
        if (cx != 0) {
            cx->SetParent(cp);
        }
        if (cp != 0) {
            if (node == cp->left) {
                cp->left = cx;
            } else {
                cp->right = cx;
            }
        } else {
            *rootPtr = cx;
        }
    } else {
        left->SetParent(y);
        y->left = left;
        if (right == y) {
            cp = y;
            pparent = cp;
        } else {
            cp = y->GetParent();
            pparent = cp;
            if (cx != 0) {
                cx->SetParent(cp);
            }
            cp->left = cx;
            y->right = right;
            right->SetParent(y);
        }
        TaggedRBNode* nodeParent = node->GetParent();
        if (nodeParent != 0) {
            if (node == nodeParent->left) {
                nodeParent->left = y;
            } else {
                nodeParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->SetParent(nodeParent);
        bool yBlack = y->IsBlack();
        y->SetBlack(isBlack);
        isBlack = yBlack;
    }

    if (isBlack) {
        bool done = false;
        while (!done && cx != *rootPtr && (cx == 0 || cx->IsBlack())) {
            if (cx == cp->left) {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_BSFaceGenDB(rootPtr, x, pparent);
            } else {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_BSFaceGenDB_2(rootPtr, x, pparent);
            }
            if (!done) {
                cx = x;
                cp = pparent;
            } else {
                cx = x;
            }
        }
        if (cx != 0) {
            cx->SetBlack(true);
        }
    }
}
}   // namespace ns_BSTIntrusiveRBTree_Remove_CoordData

// @f4 0x140675cd0  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_CoordData {
struct Entry
{
    uint8_t unknown000[0x400];
    Entry* parent;
};

struct List
{
    uint8_t unknown000[0x8];
    Entry* head;
    Entry** headLink;
    Entry* tail;
    Entry* unknown020;
    Entry* unknown028;
    Entry* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(List* list, Entry* entry);

void BSTObjectArena_RemoveHeadPage_CoordData(List* list, bool abFreeMemory)
{
    Entry** headLink = &list->head;
    Entry* head = *headLink;
    Entry* parent = head->parent;
    if (head == list->tail)
    {
        list->headLink = headLink;
        list->unknown028 = NULL;
        list->unknown030 = NULL;
        list->tail = NULL;
    }
    else
    {
        list->unknown030 = parent;
    }
    if (abFreeMemory)
    {
        BSTObjectArenaScrapAlloc_Deallocate(list, head);
        *headLink = parent;
    }
    else
    {
        Entry* stored = list->unknown020;
        head->parent = stored;
        Entry* previousHead = *headLink;
        *headLink = parent;
        list->unknown020 = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_CoordData

// @f4 0x140675d50  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_TRI {
struct Entry
{
    uint8_t unknown000[0x400];
    Entry* parent;
};

struct List
{
    uint8_t unknown000[0x8];
    Entry* head;
    Entry** headLink;
    Entry* tail;
    Entry* unknown020;
    Entry* unknown028;
    Entry* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(List* list, Entry* entry);

void BSTObjectArena_RemoveHeadPage_TRI(List* list, bool abFreeMemory)
{
    Entry** headLink = &list->head;
    Entry* head = *headLink;
    Entry* parent = head->parent;
    if (head == list->tail)
    {
        list->headLink = headLink;
        list->unknown028 = NULL;
        list->unknown030 = NULL;
        list->tail = NULL;
    }
    else
    {
        list->unknown030 = parent;
    }
    if (abFreeMemory)
    {
        BSTObjectArenaScrapAlloc_Deallocate(list, head);
        *headLink = parent;
    }
    else
    {
        Entry* stored = list->unknown020;
        head->parent = stored;
        Entry* previousHead = *headLink;
        *headLink = parent;
        list->unknown020 = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_TRI

// @f4 0x140675dd0  bsresource/bsresourceentrycache.h:881
namespace ns_BSResource_REntryCache_RemoveTombstones_CoordData {
extern "C" void BSTObjectArenaScrapAllocBase_ctor(void* q);
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void* q, size_t size);
extern "C" void BSTObjectArena_dtor_CoordData(void* q);
extern "C" uint8_t BSResource_REntryCache_deadbeef_CoordData;

struct Entry {
    uint32_t hash;
};

struct BSTScatterTable {
    uint64_t f00;
    Entry** buckets;
    uint32_t bucketCount;
    uint32_t freeSlots;
    uint32_t count;

    void RehashClearTombstones();
};

struct Page {
    Entry* items[128];
    Page* next;
};

struct Iter {
    Entry** cur;
    Page* page;

    Iter(Entry** c, Page* p) : cur(c), page(p) {}
    bool operator!=(const Iter& o) const { return cur != o.cur; }
    void operator++() {
        ++cur;
        if (cur >= page->items + 128) {
            page = page->next;
            if (page) {
                cur = page->items;
            }
        }
    }
};

struct Alloc {
    uint64_t unk00;
    Alloc() { BSTObjectArenaScrapAllocBase_ctor(this); }
};

struct ChunkQueue {
    Alloc alloc;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Entry** tailEnd;
    Entry** headPtr;
    uint32_t count;

    ChunkQueue()
        : alloc()
        , head(NULL)
        , tailNext(&head)
        , tail(NULL)
        , freeList(NULL)
        , tailEnd(NULL)
        , headPtr(NULL)
        , count(0) {
    }

    ~ChunkQueue() {
        BSTObjectArena_dtor_CoordData(this);
    }

    Entry** AllocSlot() {
        if (!tail || tailEnd == tail->items + 128) {
            Page* page = freeList;
            if (page) {
                freeList = page->next;
            } else {
                page = (Page*)BSTObjectArenaScrapAlloc_Allocate(this, sizeof(Page));
            }
            if (page) {
                page->next = NULL;
                *tailNext = page;
                tailNext = &page->next;
                tail = page;
            } else {
                tail = NULL;
            }
            if (!headPtr) {
                headPtr = (Entry**)tail;
            }
            tailEnd = tail->items;
        }
        ++count;
        return tailEnd++;
    }

    Entry** EndPtr() const {
        Entry** e = tailEnd;
        if (tail && e >= tail->items + 128 && tail->next) {
            e = tail->next->items;
        }
        return e;
    }

    Iter Begin() const {
        return (headPtr == tailEnd)
            ? Iter(EndPtr(), NULL)
            : Iter(head ? headPtr : NULL, head);
    }

    Iter End() const {
        return Iter(EndPtr(), NULL);
    }
};

// Rehashes table buckets to purge tombstone sentinels using a temporary chunk queue.
// src: reasoned name
void BSTScatterTable::RehashClearTombstones() {
    if (count != 0) {
        ChunkQueue queue;
        for (uint32_t i = 0; i < bucketCount; ++i) {
            Entry* const* slot = &buckets[i];
            Entry* e = *slot;
            if (e && e != (Entry*)&BSResource_REntryCache_deadbeef_CoordData) {
                Entry** dst = queue.AllocSlot();
                if (dst) {
                    *dst = *slot;
                }
            }
        }

        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;

        Iter it = queue.Begin();
        Iter end = queue.End();
        while (it != end) {
            Entry* e = *it.cur;
            uint32_t mask = bucketCount - 1;
            Entry** b = buckets;
            uint32_t idx = e->hash & mask;
            uint32_t probes = mask;
            do {
                if (!b[idx]) {
                    b[idx] = e;
                    probes = 1;
                } else {
                    idx = (idx * 5 + 1) & mask;
                }
            } while (--probes != 0);
            ++it;
        }
    } else {
        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;
    }
}
}   // namespace ns_BSResource_REntryCache_RemoveTombstones_CoordData

// @f4 0x140676040  bsresource/bsresourceentrycache.h:881
namespace ns_BSResource_REntryCache_RemoveTombstones_TRI {
extern "C" void BSTObjectArenaScrapAllocBase_ctor(void* q);
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void* q, size_t size);
extern "C" void BSTObjectArena_dtor_TRI(void* q);
extern "C" uint8_t BSResource_REntryCache_deadbeef_TRI;

struct Entry {
    uint32_t hash;
};

struct BSTScatterTable {
    uint64_t f00;
    Entry** buckets;
    uint32_t bucketCount;
    uint32_t freeSlots;
    uint32_t count;

    void RehashClearTombstones();
};

struct Page {
    Entry* items[128];
    Page* next;
};

struct Iter {
    Entry** cur;
    Page* page;

    Iter(Entry** c, Page* p) : cur(c), page(p) {}
    bool operator!=(const Iter& o) const { return cur != o.cur; }
    void operator++() {
        ++cur;
        if (cur >= page->items + 128) {
            page = page->next;
            if (page) {
                cur = page->items;
            }
        }
    }
};

struct Alloc {
    uint64_t unk00;
    Alloc() { BSTObjectArenaScrapAllocBase_ctor(this); }
};

struct ChunkQueue {
    Alloc alloc;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Entry** tailEnd;
    Entry** headPtr;
    uint32_t count;

    ChunkQueue()
        : alloc()
        , head(NULL)
        , tailNext(&head)
        , tail(NULL)
        , freeList(NULL)
        , tailEnd(NULL)
        , headPtr(NULL)
        , count(0) {
    }

    ~ChunkQueue() {
        BSTObjectArena_dtor_TRI(this);
    }

    Entry** AllocSlot() {
        if (!tail || tailEnd == tail->items + 128) {
            Page* page = freeList;
            if (page) {
                freeList = page->next;
            } else {
                page = (Page*)BSTObjectArenaScrapAlloc_Allocate(this, sizeof(Page));
            }
            if (page) {
                page->next = NULL;
                *tailNext = page;
                tailNext = &page->next;
                tail = page;
            } else {
                tail = NULL;
            }
            if (!headPtr) {
                headPtr = (Entry**)tail;
            }
            tailEnd = tail->items;
        }
        ++count;
        return tailEnd++;
    }

    Entry** EndPtr() const {
        Entry** e = tailEnd;
        if (tail && e >= tail->items + 128 && tail->next) {
            e = tail->next->items;
        }
        return e;
    }

    Iter Begin() const {
        return (headPtr == tailEnd)
            ? Iter(EndPtr(), NULL)
            : Iter(head ? headPtr : NULL, head);
    }

    Iter End() const {
        return Iter(EndPtr(), NULL);
    }
};

// Rehashes table buckets to purge tombstone sentinels using a temporary chunk queue.
// src: reasoned name
void BSTScatterTable::RehashClearTombstones() {
    if (count != 0) {
        ChunkQueue queue;
        for (uint32_t i = 0; i < bucketCount; ++i) {
            Entry* const* slot = &buckets[i];
            Entry* e = *slot;
            if (e && e != (Entry*)&BSResource_REntryCache_deadbeef_TRI) {
                Entry** dst = queue.AllocSlot();
                if (dst) {
                    *dst = *slot;
                }
            }
        }

        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;

        Iter it = queue.Begin();
        Iter end = queue.End();
        while (it != end) {
            Entry* e = *it.cur;
            uint32_t mask = bucketCount - 1;
            Entry** b = buckets;
            uint32_t idx = e->hash & mask;
            uint32_t probes = mask;
            do {
                if (!b[idx]) {
                    b[idx] = e;
                    probes = 1;
                } else {
                    idx = (idx * 5 + 1) & mask;
                }
            } while (--probes != 0);
            ++it;
        }
    } else {
        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;
    }
}
}   // namespace ns_BSResource_REntryCache_RemoveTombstones_TRI

// @f4 0x1406762d0  bsresource/bsresourceentry.h:207
namespace ns_BSResource_Entry_ReplicateIfAvailable_CoordData {
class NiTexture;

template <class T>
struct BSTAtomicValue
{
    T CompareExchange(T aOld, T aNew)
    {
        return _InterlockedCompareExchange(&value, static_cast<long>(aNew), static_cast<long>(aOld));
    }

    T value;
};

struct EntryTexture
{
    enum
    {
        STATE_MASK = 0x70000000
    };

    EntryTexture* BSResource_Entry_ReplicateIfAvailable_CoordData();

    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    BSTAtomicValue<volatile long> uiCtrl;
};

// src: PC_PDB_2019 0x1406762d0
EntryTexture* EntryTexture::BSResource_Entry_ReplicateIfAvailable_CoordData()
{
    EntryTexture* pResult = 0;
    unsigned int uiOld = uiCtrl.value;
    unsigned int uiState = uiOld & STATE_MASK;
    while (!pResult && !((uiState + 0xD0000000u) & 0xEFFFFFFFu))
    {
        unsigned int uiPrev = uiCtrl.CompareExchange(uiOld, uiOld + 1);
        if (uiPrev == uiOld)
            pResult = this;
        uiOld = uiPrev;
        uiState = uiOld & STATE_MASK;
    }
    return pResult;
}
}   // namespace ns_BSResource_Entry_ReplicateIfAvailable_CoordData

// @f4 0x140676320  bsresource/bsresourceentry.h:207
namespace ns_BSResource_Entry_ReplicateIfAvailable_TRI {
class NiTexture;

template <class T>
struct BSTAtomicValue
{
    T CompareExchange(T aOld, T aNew)
    {
        return _InterlockedCompareExchange(&value, static_cast<long>(aNew), static_cast<long>(aOld));
    }

    T value;
};

struct EntryTexture
{
    enum
    {
        STATE_MASK = 0x70000000
    };

    EntryTexture* BSResource_Entry_ReplicateIfAvailable_TRI();

    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    BSTAtomicValue<volatile long> uiCtrl;
};

// src: PC_PDB_2019 0x140676320
EntryTexture* EntryTexture::BSResource_Entry_ReplicateIfAvailable_TRI()
{
    EntryTexture* pResult = 0;
    unsigned int uiOld = uiCtrl.value;
    unsigned int uiState = uiOld & STATE_MASK;
    while (!pResult && !((uiState + 0xD0000000u) & 0xEFFFFFFFu))
    {
        unsigned int uiPrev = uiCtrl.CompareExchange(uiOld, uiOld + 1);
        if (uiPrev == uiOld)
            pResult = this;
        uiOld = uiPrev;
        uiState = uiOld & STATE_MASK;
    }
    return pResult;
}
}   // namespace ns_BSResource_Entry_ReplicateIfAvailable_TRI

// @f4 0x140676370  bsresource/bsresourceentry.h:223
namespace ns_BSResource_Entry_ReplicateIfAvailableOrBusy_BSTSmartPointer {
namespace BSFaceGenDB { namespace FG { class CoordData; struct DBTraits; } }
struct BSTSmartPointerIntrusiveRefCount;
template<class T,class Policy> class BSTSmartPointer;

namespace BSResource {

    inline unsigned int CompareExchange(volatile long& arDest, volatile unsigned int auiNew, volatile unsigned int auiOld)
    {
        return _InterlockedCompareExchange(&arDest, auiNew, auiOld);
    }

    template <class T_DBTraits>
    class EntryDB;

    template <class T_DBTraits, class T_EntryDB>
    struct EntryDBTraits {
        struct CArgs;
    };

    template <class T, class T_CArgs>
    class Entry {
     public:
        enum {
            STATE_MASK = 0x70000000
        };

        Entry* ReplicateIfAvailableOrBusy();

        uint32_t unk00;
        uint32_t unk04;
        uint32_t unk08;
        volatile long uiCtrl;
    };

}  // namespace BSResource

// src: PC_PDB_2019 0x140676370
template <>
BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,
                  BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,
                                            BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> >::CArgs>*
BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,
                  BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,
                                            BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> >::CArgs>::
    ReplicateIfAvailableOrBusy()
{
    Entry* pResult = 0;
    unsigned int uiCtrl = this->uiCtrl;
    unsigned int uiState = uiCtrl & STATE_MASK;
    while (uiState == 0x10000000 || uiState == 0x20000000 || uiState == 0x30000000 || uiState == 0x40000000) {
        unsigned int uiPrev = CompareExchange(this->uiCtrl, uiCtrl + 1, uiCtrl);
        if (uiPrev == uiCtrl)
            pResult = this;
        uiCtrl = uiPrev;
        uiState = uiCtrl & STATE_MASK;
        if (pResult)
            break;
    }
    return pResult;
}
}   // namespace ns_BSResource_Entry_ReplicateIfAvailableOrBusy_BSTSmartPointer

// @f4 0x1406763c0  bsresource/BSResourceEntryDB.h:1457
namespace ns_BSResource_EntryDB_BSFaceGenDB_FG_DBTraits_Request {
struct Owner {
    uint8_t unk00[0x100];
    uint8_t inner[8];
};

extern void (*BSResource_IEntryDB_QRequestQueuedCB_instance)();

Token* BSResource_ID_ctor_char_BSResourceID(Token* output);
int BSResource_EntryDBBase_Request_BSFaceGenDB_FG_char_ID(void* inner, void* first, Token* token, void* second, uint8_t flag, uint32_t count, uint64_t value);

int BSResource_EntryDB_BSFaceGenDB_FG_DBTraits_Request(Owner* owner, void* apNameText, void* arResult, uint8_t abCreateIfNotExist, uint32_t aPriority, uint64_t aArgs)
{
    Token token;
    int result = BSResource_EntryDBBase_Request_BSFaceGenDB_FG_char_ID(owner->inner, apNameText, BSResource_ID_ctor_char_BSResourceID(&token), arResult, abCreateIfNotExist, aPriority, aArgs);
    if (result == 6)
        BSResource_IEntryDB_QRequestQueuedCB_instance();
    return result;
}
}   // namespace ns_BSResource_EntryDB_BSFaceGenDB_FG_DBTraits_Request

// @f4 0x140676450  bsresource/BSResourceEntryDB.h:1457
namespace ns_BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits_Request {
// BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits_Request: forwards a request to BSResource_EntryDBBase_Request_BSFaceGenDB_TRI_char_ID on the owner's member, adding a value that BSResource_ID_ctor_char_BSResourceID builds in
// a local buffer; when the answer is 6, also calls the function the global BSResource_IEntryDB_QRequestQueuedCB_instance points to. Returns the answer.
// The owner, its member and the buffer are private stand-ins in own words.

struct Buffer
{
    uint8_t unknown000[0x10];
};

class Value;

struct Member
{
    uint8_t unknown000[0x8];
};

struct Owner
{
    uint8_t unknown000[0x100];
    Member member;
};

Value* BSResource_ID_ctor_char_BSResourceID(Buffer* buffer);
uint32_t BSResource_EntryDBBase_Request_BSFaceGenDB_TRI_char_ID(Member* member, void* first, Value* value, void* second, bool flag, uint32_t number, void* third);
extern void (*BSResource_IEntryDB_QRequestQueuedCB_instance)();

uint32_t BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits_Request(Owner* owner, void* apNameText, void* arResult, bool abCreateIfNotExist, uint32_t aPriority, void* aArgs)
{
    Buffer buffer;
    uint32_t result = BSResource_EntryDBBase_Request_BSFaceGenDB_TRI_char_ID(&owner->member, apNameText, BSResource_ID_ctor_char_BSResourceID(&buffer), arResult, abCreateIfNotExist, aPriority, aArgs);
    if (result == 6)
        BSResource_IEntryDB_QRequestQueuedCB_instance();
    return result;
}
}   // namespace ns_BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits_Request

// @f4 0x1406764e0  bsresource/BSResourceEntryDB.h:877
namespace ns_BSResource_EntryDBBase_Request_BSFaceGenDB_FG_char_ID {
struct Container {
    char field_00[0x80];
    char sub_80[1];
};

void* BSResource_REntryCache_Acquire_FG_CoordData(void* table, void* key, void* callback);
void* BSResource_REntryCache_Acquire_lambda_e1fd40ef(void* table, void* key, void*** ref);
void BSResource_RHandleType_operator_assign_CoordData(void* slot, int value);
void* BSResource_REntryCache_AcquireIfExist_CoordData(void* table, void* key);
int BSResource_EntryDBBase_RequestEntry_CoordData(Container* container, void* arg, void* item, void** slot, int number, void* extra);
void BSResource_SDirectory2_GetReader(void** handle);
void BSResource_SDirectory2_HandlePolicy_ReleaseReader(void* handle);
bool BSResource_SDirectory2_Exists(void* handle, void* key);
void BSResource_REntryCache_NoOpFunctor_CoordData();

// Finds or creates an entry for a key, then hands it on.
int BSResource_EntryDBBase_Request_BSFaceGenDB_FG_char_ID(Container* container, void* apNameText, void* arNameID, void** arResult, bool abCreateIfNotExist, int aPriority, void* arUserArgs)
{
    void* item;
    if (abCreateIfNotExist) {
        item = BSResource_REntryCache_Acquire_FG_CoordData(container->sub_80, arNameID, &BSResource_REntryCache_NoOpFunctor_CoordData);
    } else {
        item = BSResource_REntryCache_AcquireIfExist_CoordData(container->sub_80, arNameID);
        if (!item) {
            void* handle;
            BSResource_SDirectory2_GetReader(&handle);
            if (BSResource_SDirectory2_Exists(handle, arNameID)) {
                void** handleRef = &handle;
                item = BSResource_REntryCache_Acquire_lambda_e1fd40ef(container->sub_80, arNameID, &handleRef);
            }
            BSResource_SDirectory2_HandlePolicy_ReleaseReader(handle);
        }
    }
    if (!item)
        return ::BSResource::EC_NOT_EXIST;
    if (*arResult == item)
        BSResource_RHandleType_operator_assign_CoordData(arResult, 0);
    return BSResource_EntryDBBase_RequestEntry_CoordData(container, apNameText, item, arResult, aPriority, arUserArgs);
}
}   // namespace ns_BSResource_EntryDBBase_Request_BSFaceGenDB_FG_char_ID

// @f4 0x1406765e0  bsresource/BSResourceEntryDB.h:1020
namespace ns_BSResource_EntryDBBase_Request_BSFaceGenDB_FG_char_BSTSmartPointer {
struct Object;

struct Local
{
    uint8_t unknown000[0x10];
};

Local* BSResource_ID_ctor_char_BSResourceID(Local* local);

void BSResource_EntryDBBase_Request_BSFaceGenDB_FG_char_ID(Object* object, void* source, Local* local, void* context, bool flag, uint32_t value, uint64_t extra);

void BSResource_EntryDBBase_Request_BSFaceGenDB_FG_char_BSTSmartPointer(Object* object, void* apNameText, void* arResult, bool abCreateIfNotExist, uint32_t aPriority, uint64_t arUserArgs)
{
    Local local;
    BSResource_EntryDBBase_Request_BSFaceGenDB_FG_char_ID(object, apNameText, BSResource_ID_ctor_char_BSResourceID(&local), arResult, abCreateIfNotExist, aPriority, arUserArgs);
}
}   // namespace ns_BSResource_EntryDBBase_Request_BSFaceGenDB_FG_char_BSTSmartPointer

// @f4 0x140676650  bsresource/BSResourceEntryDB.h:877
namespace ns_BSResource_EntryDBBase_Request_BSFaceGenDB_TRI_char_ID {
struct Container {
    char field_00[0x80];
    char sub_80[1];
};

void* BSResource_REntryCache_Acquire_TRI_TriData(void* table, void* key, void* callback);
void* BSResource_REntryCache_Acquire_lambda_08270107(void* table, void* key, void*** ref);
void BSResource_RHandleType_operator_assign_BSFaceGenDB(void* slot, int value);
void* BSResource_REntryCache_AcquireIfExist_TRI(void* table, void* key);
int BSResource_EntryDBBase_RequestEntry_TRI(Container* container, void* arg, void* item, void** slot, int number, void* extra);
void BSResource_SDirectory2_GetReader(void** handle);
void BSResource_SDirectory2_HandlePolicy_ReleaseReader(void* handle);
bool BSResource_SDirectory2_Exists(void* handle, void* key);
void BSResource_REntryCache_NoOpFunctor_TRI();

// Finds or creates an entry for a key, then hands it on.
int BSResource_EntryDBBase_Request_BSFaceGenDB_TRI_char_ID(Container* container, void* apNameText, void* arNameID, void** arResult, bool abCreateIfNotExist, int aPriority, void* arUserArgs)
{
    void* item;
    if (abCreateIfNotExist) {
        item = BSResource_REntryCache_Acquire_TRI_TriData(container->sub_80, arNameID, &BSResource_REntryCache_NoOpFunctor_TRI);
    } else {
        item = BSResource_REntryCache_AcquireIfExist_TRI(container->sub_80, arNameID);
        if (!item) {
            void* handle;
            BSResource_SDirectory2_GetReader(&handle);
            if (BSResource_SDirectory2_Exists(handle, arNameID)) {
                void** handleRef = &handle;
                item = BSResource_REntryCache_Acquire_lambda_08270107(container->sub_80, arNameID, &handleRef);
            }
            BSResource_SDirectory2_HandlePolicy_ReleaseReader(handle);
        }
    }
    if (!item)
        return ::BSResource::EC_NOT_EXIST;
    if (*arResult == item)
        BSResource_RHandleType_operator_assign_BSFaceGenDB(arResult, 0);
    return BSResource_EntryDBBase_RequestEntry_TRI(container, apNameText, item, arResult, aPriority, arUserArgs);
}
}   // namespace ns_BSResource_EntryDBBase_Request_BSFaceGenDB_TRI_char_ID

// @f4 0x140676750  bsresource/BSResourceEntryDB.h:1020
namespace ns_BSResource_EntryDBBase_Request_BSFaceGenDB_TRI_char_BSTSmartPointer {
struct ResourceManager;
struct ResourceHandle;
struct LoadContext;

struct ResourceId
{
    uint32_t file;
    uint32_t extension;
    uint32_t directory;
};

ResourceId* BSResource_ID_ctor_char_BSResourceID(ResourceId* id, const char* path);
uint32_t BSResource_EntryDBBase_Request_BSFaceGenDB_TRI_char_ID(ResourceManager* manager, const char* path, const ResourceId* id,
                       ResourceHandle* result, bool loadIfMissing, uint32_t flags, LoadContext* context);

uint32_t BSResource_EntryDBBase_Request_BSFaceGenDB_TRI_char_BSTSmartPointer(ResourceManager* manager, const char* apNameText, ResourceHandle* arResult,
                       bool abCreateIfNotExist, uint32_t aPriority, LoadContext* arUserArgs)
{
    ResourceId id;
    return BSResource_EntryDBBase_Request_BSFaceGenDB_TRI_char_ID(manager, apNameText, BSResource_ID_ctor_char_BSResourceID(&id, apNameText), arResult,
                         abCreateIfNotExist, aPriority, arUserArgs);
}
}   // namespace ns_BSResource_EntryDBBase_Request_BSFaceGenDB_TRI_char_BSTSmartPointer

// @f4 0x1406767c0  bsresource/bsresourcestreamer.h:460
namespace ns_BSResource_Streamer_Request_CoordData {
extern "C" void BSFixedString_ctor_2(void* dst, const void* src);

namespace LocalSr {

struct StreamVtbl {
    uint64_t f00[3];
    uint64_t (*GetHash)(void* self);
};
struct Stream {
    StreamVtbl* vtbl;
};
struct Entry {
    uint64_t f00[2];
    Stream* f10;
};
struct Req {
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint64_t f30;
    Entry* f38;
};
struct NameArg { uint8_t f00; uint64_t f08; };
struct Slot {
    uint8_t f00;
    uint64_t f08;
    Slot(const NameArg& n) : f00(n.f00) { BSFixedString_ctor_2(&f08, &n.f08); }
};

} // namespace LocalSr

extern "C" LocalSr::Req* BSTLocklessQueue_PtrMultiProdCons_Next_CoordData(void* pool);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_CoordData(void* q, LocalSr::Req* req);

namespace LocalSr {

struct Streamer {
    uint64_t fHead[1024];
    Req reqs[512];
    uint64_t fSched[1088];
    uint64_t fAlloc[1088];
    Slot slots[512];
    uint64_t fSeqGap[16];
    volatile long seqCounter;

    Req* AllocReq() { return BSTLocklessQueue_PtrMultiProdCons_Next_CoordData(fAlloc); }
    void Schedule(Req* r) { BSTLocklessQueue_PtrMultiProdCons_Add_CoordData(fSched, r); }
};

} // namespace LocalSr

extern "C" bool BSResource_Streamer_Request_CoordData(LocalSr::Streamer* self, LocalSr::Entry* apEntry, uint32_t aPriority, const LocalSr::NameArg* arArgs) {
    using namespace LocalSr;
    Req* req = self->AllocReq();
    if (!req) {
        return false;
    }
    uint32_t idx = static_cast<uint32_t>(req - self->reqs);
    Slot* slot = &self->slots[idx];
    if (slot) {
        ::new (slot) Slot(*arArgs);
    }
    uint32_t seq = static_cast<uint32_t>(_InterlockedIncrement(&self->seqCounter));
    uint64_t hash = apEntry->f10 ? apEntry->f10->vtbl->GetHash(apEntry->f10) : 0;
    req->f38 = apEntry;
    req->f30 = 0;
    req->f00 = (static_cast<uint64_t>(aPriority) << 32) | (hash >> 32);
    req->f08 = (hash << 32) | seq;
    self->Schedule(req);
    return true;
}
}   // namespace ns_BSResource_Streamer_Request_CoordData

// @f4 0x1406769e0  bsresource/BSResourceEntryDB.h:696
namespace ns_BSResource_EntryDBBase_RequestEntry_CoordData {
int BSResource_EntryDBBaseUtil_RequestEntryAction(void* object, uint64_t key, int* status, int value);
void BSResource_RHandleType_operator_assign_CoordData(void* other, uint64_t key);
int BSResource_EntryDBBase_QueueToStreamer_CoordData(void* object, void* first, uint64_t key, int value, void* extra);

// Generic: forwards to a helper, then takes the second helper's result when the status is 1.
int BSResource_EntryDBBase_RequestEntry_CoordData(void* object, void* apNameText, uint64_t apEntry, void* arResult, int aPriority, void* arUserArgs) {
    int eaction = 0;
    int result = BSResource_EntryDBBaseUtil_RequestEntryAction(object, apEntry, &eaction, aPriority);
    BSResource_RHandleType_operator_assign_CoordData(arResult, apEntry);
    if (eaction == 1) {
        return BSResource_EntryDBBase_QueueToStreamer_CoordData(object, apNameText, apEntry, aPriority, arUserArgs);
    }
    return result;
}
}   // namespace ns_BSResource_EntryDBBase_RequestEntry_CoordData

// @f4 0x140676a70  bsresource/BSResourceEntryDB.h:696
namespace ns_BSResource_EntryDBBase_RequestEntry_TRI {
int BSResource_EntryDBBaseUtil_RequestEntryAction(void* object, uint64_t key, int* status, int value);
void BSResource_RHandleType_operator_assign_BSFaceGenDB(void* other, uint64_t key);
int BSResource_EntryDBBase_QueueToStreamer_TRI(void* object, void* first, uint64_t key, int value, void* extra);

// Generic: forwards to a helper, then takes the second helper's result when the status is 1.
int BSResource_EntryDBBase_RequestEntry_TRI(void* object, void* apNameText, uint64_t apEntry, void* arResult, int aPriority, void* arUserArgs) {
    int eaction = 0;
    int result = BSResource_EntryDBBaseUtil_RequestEntryAction(object, apEntry, &eaction, aPriority);
    BSResource_RHandleType_operator_assign_BSFaceGenDB(arResult, apEntry);
    if (eaction == 1) {
        return BSResource_EntryDBBase_QueueToStreamer_TRI(object, apNameText, apEntry, aPriority, arUserArgs);
    }
    return result;
}
}   // namespace ns_BSResource_EntryDBBase_RequestEntry_TRI

// @f4 0x140676b00  bsresource/bsresourcestreamer.h:478
namespace ns_BSResource_Streamer_Reschedule_CoordData {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

namespace FaceGenGeometryStreaming {

enum { RequestCapacity = 512, TableCapacity = 2 * RequestCapacity };

struct ResourceEntry {
    unsigned file, extension, directory;
    volatile unsigned control;
    bool queued() const {
        unsigned state = control & 0x70000000;
        return state != 0x30000000 && state != 0x40000000 && state != 0x50000000;
    }
};

struct StreamRequest {
    uint64_t keyHigh, keyLow;
    unsigned priority() const { return unsigned(keyHigh >> 32); }
    void setPriority(unsigned value) {
        keyHigh = (keyHigh & 0xffffffffULL) | (uint64_t(value) << 32);
    }

    StreamRequest *left, *right, **root;
    uintptr_t parentAndBlack;
    StreamRequest** slot;
    ResourceEntry* entry;

    StreamRequest* parent() const {
        return reinterpret_cast<StreamRequest*>(parentAndBlack & ~uintptr_t(1));
    }
    StreamRequest* successor() {
        StreamRequest* child = this;
        StreamRequest* result = 0;
        if (right) {
            result = right;
            while (result->left) {
                result = result->left;
            }
        } else {
            for (StreamRequest* up = parent(); up && !result;) {
                if (up->left == child) {
                    result = up;
                } else {
                    child = up;
                    up = up->parent();
                }
            }
        }
        return result;
    }
    bool active() const { return entry && entry->queued(); }
};

struct RequestList {
    StreamRequest* head;
    RequestList() : head(0) {}
    void push(StreamRequest* r) {
        StreamRequest* previous = head;
        head = r;
        r->right = previous;
    }
};

struct SpinWait {
    unsigned count;
    SpinWait() : count(0) {}
    void wait() {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

struct BSNonReentrantSpinLock {
    long value;
    void acquire() {
        SpinWait spin;
        while (_InterlockedCompareExchange(&value, 1, 0) != 0) {
            spin.wait();
        }
        _mm_mfence();
    }
    void release() {
        _mm_mfence();
        _InterlockedExchange(&value, 0);
    }
};

struct QueueGuard {
    BSNonReentrantSpinLock* lock;
    QueueGuard(BSNonReentrantSpinLock& mutex) : lock(&mutex) { lock->acquire(); }
    void release() {
        if (lock) {
            lock->release();
        }
    }
};

struct IncomingQueue {
    StreamRequest* entries[TableCapacity];
    __declspec(align(128)) volatile unsigned start;
    __declspec(align(128)) volatile unsigned fetched;
    __declspec(align(128)) volatile unsigned end;
    __declspec(align(128)) volatile unsigned allocated;
};

struct StreamRequestKey {
    const StreamRequest* req;
    StreamRequestKey(const StreamRequest* p) : req(p) {}
    bool operator<(const StreamRequestKey& other) const {
        return (req->keyHigh < other.req->keyHigh) |
               ((req->keyHigh == other.req->keyHigh) & (req->keyLow < other.req->keyLow));
    }
};
struct Streamer;
extern StreamRequest BSResource_StreamerTraits_MaxKeyValue_CoordData;
extern StreamRequest* BSTIntrusiveRBTree_Search_CoordData(StreamRequest*, const StreamRequestKey&);
extern void BSTIntrusiveRBTree_Remove_CoordData(StreamRequest*);
extern void BSTIntrusiveRBTree_Insert_CoordData(StreamRequest**, StreamRequest*, StreamRequest**);
extern StreamRequest* BSTLocklessQueue_PtrMultiProdCons_Next_CoordData(IncomingQueue*);
extern void BSResource_Streamer_ReleaseRequestList_CoordData(Streamer*, StreamRequest**);

struct Streamer {
    StreamRequest* slots[TableCapacity];
    StreamRequest requestPool[RequestCapacity];
    IncomingQueue incoming, freeRequests;
    unsigned char arguments[RequestCapacity][16];
    BSNonReentrantSpinLock lock;
    __declspec(align(64)) StreamRequest searchRequest;
    unsigned idGen;
    StreamRequest *root, *first, *removed;
    unsigned count;

    static StreamRequestKey keyFor(const StreamRequest* node) {
        return node ? StreamRequestKey(node) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue_CoordData);
    }
    void insert(StreamRequest* item) {
        if (keyFor(item) < keyFor(first)) {
            first = item;
        }
        StreamRequest* result;
        BSTIntrusiveRBTree_Insert_CoordData(&root, item, &result);
    }
    void retire(StreamRequest* item, RequestList& discard) {
        StreamRequest* const& tombstone = removed;
        StreamRequest** slot = item->slot;
        *slot = tombstone;
        StreamRequest* previous = discard.head;
        item->slot = 0;
        --count;
        discard.head = item;
        item->right = previous;
    }
    unsigned findFreeSlot(unsigned probe) const {
        unsigned slot = TableCapacity;
        unsigned remaining = TableCapacity;
        while (slot == TableCapacity) {
            if (!remaining) {
                break;
            }
            if (!slots[probe] || slots[probe] == removed) {
                slot = probe;
            }
            --remaining;
            probe = (5 * probe + 1) & (TableCapacity - 1);
        }
        return slot;
    }
    void indexRequest(StreamRequest* item) {
        unsigned slot =
            findFreeSlot((reinterpret_cast<uintptr_t>(item->entry) >> 4) & (TableCapacity - 1));
        item->slot = &slots[slot];
        *item->slot = item;
        ++count;
    }
};

// src: RTTI and modding community. The BSFaceGenDB::FG entry database forwards its load-priority
// merge to this streamer.
void BSResource_Streamer_Reschedule_CoordData(Streamer* queue, unsigned aOld, unsigned aNew) {
    RequestList discard;
    {
        QueueGuard guard(queue->lock);
        queue->searchRequest.setPriority(aNew + 1);
        StreamRequest* pending = 0;
        StreamRequest* item = BSTIntrusiveRBTree_Search_CoordData(queue->root, &queue->searchRequest);
        while (item && item->priority() <= aOld) {
            StreamRequest* next = item->successor();
            if (item == queue->first) {
                queue->first = next;
            }
            BSTIntrusiveRBTree_Remove_CoordData(item);
            if (item->active()) {
                item->setPriority(aNew);
                item->right = pending;
                pending = item;
            } else {
                queue->retire(item, discard);
            }
            item = next;
        }
        StreamRequest* node = pending;
        while (node) {
            StreamRequest* next = node->right;
            queue->insert(node);
            node = next;
        }
        while (StreamRequest* entry = BSTLocklessQueue_PtrMultiProdCons_Next_CoordData(&queue->incoming)) {
            _mm_mfence();
            if (entry->active()) {
                unsigned priority = entry->priority();
                if (priority > aNew && priority <= aOld) {
                    entry->setPriority(aNew);
                }
                queue->insert(entry);
                queue->indexRequest(entry);
            } else {
                discard.push(entry);
            }
        }
        guard.release();
    }
    BSResource_Streamer_ReleaseRequestList_CoordData(queue, &discard.head);
}

} // namespace FaceGenGeometryStreaming
}   // namespace ns_BSResource_Streamer_Reschedule_CoordData

// @f4 0x140676ef0  bsresource/bsresourcestreamer.h:478
namespace ns_BSResource_Streamer_Reschedule_TRI {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

namespace FaceGenTriStreaming {

enum { RequestCapacity = 512, TableCapacity = 2 * RequestCapacity };

struct ResourceEntry {
    unsigned file, extension, directory;
    volatile unsigned control;
    bool queued() const {
        unsigned state = control & 0x70000000;
        return state != 0x30000000 && state != 0x40000000 && state != 0x50000000;
    }
};

struct StreamRequest {
    uint64_t keyHigh, keyLow;
    unsigned priority() const { return unsigned(keyHigh >> 32); }
    void setPriority(unsigned value) {
        keyHigh = (keyHigh & 0xffffffffULL) | (uint64_t(value) << 32);
    }

    StreamRequest *left, *right, **root;
    uintptr_t parentAndBlack;
    StreamRequest** slot;
    ResourceEntry* entry;

    StreamRequest* parent() const {
        return reinterpret_cast<StreamRequest*>(parentAndBlack & ~uintptr_t(1));
    }
    StreamRequest* successor() {
        StreamRequest* child = this;
        StreamRequest* result = 0;
        if (right) {
            result = right;
            while (result->left) {
                result = result->left;
            }
        } else {
            for (StreamRequest* up = parent(); up && !result;) {
                if (up->left == child) {
                    result = up;
                } else {
                    child = up;
                    up = up->parent();
                }
            }
        }
        return result;
    }
    bool active() const { return entry && entry->queued(); }
};

struct RequestList {
    StreamRequest* head;
    RequestList() : head(0) {}
    void push(StreamRequest* r) {
        StreamRequest* previous = head;
        head = r;
        r->right = previous;
    }
};

struct SpinWait {
    unsigned count;
    SpinWait() : count(0) {}
    void wait() {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

struct BSNonReentrantSpinLock {
    long value;
    void acquire() {
        SpinWait spin;
        while (_InterlockedCompareExchange(&value, 1, 0) != 0) {
            spin.wait();
        }
        _mm_mfence();
    }
    void release() {
        _mm_mfence();
        _InterlockedExchange(&value, 0);
    }
};

struct QueueGuard {
    BSNonReentrantSpinLock* lock;
    QueueGuard(BSNonReentrantSpinLock& mutex) : lock(&mutex) { lock->acquire(); }
    void release() {
        if (lock) {
            lock->release();
        }
    }
};

struct IncomingQueue {
    StreamRequest* entries[TableCapacity];
    __declspec(align(128)) volatile unsigned start;
    __declspec(align(128)) volatile unsigned fetched;
    __declspec(align(128)) volatile unsigned end;
    __declspec(align(128)) volatile unsigned allocated;
};

struct StreamRequestKey {
    const StreamRequest* req;
    StreamRequestKey(const StreamRequest* p) : req(p) {}
    bool operator<(const StreamRequestKey& other) const {
        return (req->keyHigh < other.req->keyHigh) |
               ((req->keyHigh == other.req->keyHigh) & (req->keyLow < other.req->keyLow));
    }
};
struct Streamer;
extern StreamRequest BSResource_StreamerTraits_MaxKeyValue_TRI;
extern StreamRequest* BSTIntrusiveRBTree_Search_TRI(StreamRequest*, const StreamRequestKey&);
extern void BSTIntrusiveRBTree_Remove_TRI(StreamRequest*);
extern void BSTIntrusiveRBTree_Insert_TRI(StreamRequest**, StreamRequest*, StreamRequest**);
extern StreamRequest* BSTLocklessQueue_PtrMultiProdCons_Next_TRI(IncomingQueue*);
extern void BSResource_Streamer_ReleaseRequestList_TRI(Streamer*, StreamRequest**);

struct Streamer {
    StreamRequest* slots[TableCapacity];
    StreamRequest requestPool[RequestCapacity];
    IncomingQueue incoming, freeRequests;
    unsigned char arguments[RequestCapacity][24];
    BSNonReentrantSpinLock lock;
    __declspec(align(64)) StreamRequest searchRequest;
    unsigned idGen;
    StreamRequest *root, *first, *removed;
    unsigned count;

    static StreamRequestKey keyFor(const StreamRequest* node) {
        return node ? StreamRequestKey(node) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue_TRI);
    }
    void insert(StreamRequest* item) {
        if (keyFor(item) < keyFor(first)) {
            first = item;
        }
        StreamRequest* result;
        BSTIntrusiveRBTree_Insert_TRI(&root, item, &result);
    }
    void retire(StreamRequest* item, RequestList& discard) {
        StreamRequest* const& tombstone = removed;
        StreamRequest** slot = item->slot;
        *slot = tombstone;
        StreamRequest* previous = discard.head;
        item->slot = 0;
        --count;
        discard.head = item;
        item->right = previous;
    }
    unsigned findFreeSlot(unsigned probe) const {
        unsigned slot = TableCapacity;
        unsigned remaining = TableCapacity;
        while (slot == TableCapacity) {
            if (!remaining) {
                break;
            }
            if (!slots[probe] || slots[probe] == removed) {
                slot = probe;
            }
            --remaining;
            probe = (5 * probe + 1) & (TableCapacity - 1);
        }
        return slot;
    }
    void indexRequest(StreamRequest* item) {
        unsigned slot =
            findFreeSlot((reinterpret_cast<uintptr_t>(item->entry) >> 4) & (TableCapacity - 1));
        item->slot = &slots[slot];
        *item->slot = item;
        ++count;
    }
};

// src: RTTI and modding community. The BSFaceGenDB::TRI entry database forwards its load-priority
// merge to this streamer.
void BSResource_Streamer_Reschedule_TRI(Streamer* queue, unsigned aOld, unsigned aNew) {
    RequestList discard;
    {
        QueueGuard guard(queue->lock);
        queue->searchRequest.setPriority(aNew + 1);
        StreamRequest* pending = 0;
        StreamRequest* item = BSTIntrusiveRBTree_Search_TRI(queue->root, &queue->searchRequest);
        while (item && item->priority() <= aOld) {
            StreamRequest* next = item->successor();
            if (item == queue->first) {
                queue->first = next;
            }
            BSTIntrusiveRBTree_Remove_TRI(item);
            if (item->active()) {
                item->setPriority(aNew);
                item->right = pending;
                pending = item;
            } else {
                queue->retire(item, discard);
            }
            item = next;
        }
        StreamRequest* node = pending;
        while (node) {
            StreamRequest* next = node->right;
            queue->insert(node);
            node = next;
        }
        while (StreamRequest* entry = BSTLocklessQueue_PtrMultiProdCons_Next_TRI(&queue->incoming)) {
            _mm_mfence();
            if (entry->active()) {
                unsigned priority = entry->priority();
                if (priority > aNew && priority <= aOld) {
                    entry->setPriority(aNew);
                }
                queue->insert(entry);
                queue->indexRequest(entry);
            } else {
                discard.push(entry);
            }
        }
        guard.release();
    }
    BSResource_Streamer_ReleaseRequestList_TRI(queue, &discard.head);
}

} // namespace FaceGenTriStreaming
}   // namespace ns_BSResource_Streamer_Reschedule_TRI

// @f4 0x1406772e0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_CoordData {
struct SlotQueue {
    char pad[0x10];
    SlotBlock** linkTail;
    SlotBlock* current;
    SlotBlock* spare;
    void** cursor;
    SlotBlock* first;
    unsigned int count;
};

void* BSTObjectArenaScrapAlloc_Allocate(SlotQueue* queue, unsigned long long size);

void** BSTObjectArena_Reserve_CoordData(SlotQueue* queue)
{
    if (queue->current == 0 || queue->cursor == queue->current->slots + 128) {
        SlotBlock* block = queue->spare;
        if (block != 0) {
            queue->spare = block->next;
        } else {
            block = static_cast<SlotBlock*>(BSTObjectArenaScrapAlloc_Allocate(queue, sizeof(SlotBlock)));
        }
        if (block != 0) {
            block->next = 0;
            *queue->linkTail = block;
            queue->linkTail = &block->next;
        }
        queue->current = block;
        queue->cursor = block->slots;
        if (queue->first == 0) {
            queue->first = block;
        }
    }
    void** slot = queue->cursor;
    ++queue->count;
    queue->cursor = slot + 1;
    return slot;
}
}   // namespace ns_BSTObjectArena_Reserve_CoordData

// @f4 0x140677370  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_TRI {
struct SlotQueue {
    char pad[0x10];
    SlotBlock** linkTail;
    SlotBlock* current;
    SlotBlock* spare;
    void** cursor;
    SlotBlock* first;
    unsigned int count;
};

void* BSTObjectArenaScrapAlloc_Allocate(SlotQueue* queue, unsigned long long size);

void** BSTObjectArena_Reserve_TRI(SlotQueue* queue)
{
    if (queue->current == 0 || queue->cursor == queue->current->slots + 128) {
        SlotBlock* block = queue->spare;
        if (block != 0) {
            queue->spare = block->next;
        } else {
            block = static_cast<SlotBlock*>(BSTObjectArenaScrapAlloc_Allocate(queue, sizeof(SlotBlock)));
        }
        if (block != 0) {
            block->next = 0;
            *queue->linkTail = block;
            queue->linkTail = &block->next;
        }
        queue->current = block;
        queue->cursor = block->slots;
        if (queue->first == 0) {
            queue->first = block;
        }
    }
    void** slot = queue->cursor;
    ++queue->count;
    queue->cursor = slot + 1;
    return slot;
}
}   // namespace ns_BSTObjectArena_Reserve_TRI

// @f4 0x140677400  bsresource/bsresourcestreamer.h:325
namespace ns_BSResource_Streamer_ScheduleRequest_CoordData {
// addr: 0x140677400
// src: public symbol name, PC_PDB_2019 0x140677400
// BSResource::Streamer<FaceGen coord data handle, 512>::ScheduleRequest(apReq)

struct StreamRequest
{
    unsigned __int64 KeyHigh;
    unsigned __int64 KeyLow;
    StreamRequest* pLeft;
    StreamRequest* pRight;
    StreamRequest** ppRoot;
    unsigned __int64 ParentAndBlack;
};

extern StreamRequest BSResource_StreamerTraits_MaxKeyValue_CoordData;

// Tree insert; the third argument receives the node the walk ended on.
void BSTIntrusiveRBTree_Insert_CoordData(StreamRequest*& arRoot, StreamRequest* apNode, StreamRequest*& arCurr);

// Key view of a request; a null request reads as the shared empty request.
struct StreamRequestKey
{
    const StreamRequest* pReq;

    StreamRequestKey() : pReq(&BSResource_StreamerTraits_MaxKeyValue_CoordData) {}
    StreamRequestKey(const StreamRequest* apReq) : pReq(apReq) {}

    static const StreamRequest* Get(const StreamRequest* apReq)
    {
        StreamRequestKey key = apReq ? StreamRequestKey(apReq) : StreamRequestKey();
        return key.pReq;
    }

    static bool KeyLess(const StreamRequest* apLhs, const StreamRequest* apRhs);
};

inline bool StreamRequestKey::KeyLess(const StreamRequest* apLhs, const StreamRequest* apRhs)
{
    return ((apLhs->KeyLow < apRhs->KeyLow) & (apLhs->KeyHigh == apRhs->KeyHigh)) | (apLhs->KeyHigh < apRhs->KeyHigh);
}

struct LocalStreamer
{
    char pad0[0x10488];
    StreamRequest* pRoot;     // 0x10488
    StreamRequest* pLowest;   // 0x10490
};

void BSResource_Streamer_ScheduleRequest_CoordData(LocalStreamer* apThis, StreamRequest* apReq)
{
    StreamRequest* pcurr;
    if (StreamRequestKey::KeyLess(StreamRequestKey::Get(apReq), StreamRequestKey::Get(apThis->pLowest)))
        apThis->pLowest = apReq;
    BSTIntrusiveRBTree_Insert_CoordData(apThis->pRoot, apReq, pcurr);
}
}   // namespace ns_BSResource_Streamer_ScheduleRequest_CoordData

// @f4 0x140677490  bsresource/bsresourcestreamer.h:311
namespace ns_BSResource_Streamer_ScheduleRequestList_CoordData {
struct TreeNode {
    uint64_t keyHi;
    uint64_t keyLo;
    void* parent;
    TreeNode* next;
};

struct NodePtr {
    TreeNode* p;
    NodePtr(TreeNode* x) : p(x) {}
    NodePtr(const NodePtr& o) : p(o.p) {}
};

extern TreeNode BSResource_StreamerTraits_MaxKeyValue_CoordData;
extern "C" void BSTIntrusiveRBTree_Insert_CoordData(void* tree, TreeNode* node, TreeNode** outInserted);

struct Owner {
    uint8_t headerBlock[0x10488];
    void* treeRoot;
    TreeNode* minNode;
};

static inline bool KeyLess(const TreeNode* a, const TreeNode* b) {
    return static_cast<bool>((a->keyHi < b->keyHi) | ((a->keyHi == b->keyHi) & (a->keyLo < b->keyLo)));
}

// src: reasoned name (splice singly-linked node list into intrusive 128-bit key-ordered tree at offset 0x10488)
void SpliceListToTree(Owner* owner, TreeNode** listHead) {
    TreeNode* node = *listHead;
    while (node != 0) {
        TreeNode* next = node->next;
        NodePtr curMin = owner->minNode ? NodePtr(owner->minNode) : NodePtr(&BSResource_StreamerTraits_MaxKeyValue_CoordData);
        if (KeyLess(node, curMin.p)) {
            owner->minNode = node;
        }
        TreeNode* inserted;
        BSTIntrusiveRBTree_Insert_CoordData(&owner->treeRoot, node, &inserted);
        node = next;
    }
    *listHead = 0;
}
}   // namespace ns_BSResource_Streamer_ScheduleRequestList_CoordData

// @f4 0x140677550  bsresource/bsresourcestreamer.h:311
namespace ns_BSResource_Streamer_ScheduleRequestList_TRI {
struct TreeNode {
    uint64_t keyHi;
    uint64_t keyLo;
    void* parent;
    TreeNode* next;
};

struct NodePtr {
    TreeNode* p;
    NodePtr(TreeNode* x) : p(x) {}
    NodePtr(const NodePtr& o) : p(o.p) {}
};

extern TreeNode BSResource_StreamerTraits_MaxKeyValue_TRI;
extern "C" void BSTIntrusiveRBTree_Insert_TRI(void* tree, TreeNode* node, TreeNode** outInserted);

struct Owner {
    uint8_t headerBlock[0x11488];
    void* treeRoot;
    TreeNode* minNode;
};

static inline bool KeyLess(const TreeNode* a, const TreeNode* b) {
    return static_cast<bool>((a->keyHi < b->keyHi) | ((a->keyHi == b->keyHi) & (a->keyLo < b->keyLo)));
}

// src: reasoned name (splice singly-linked node list into intrusive 128-bit key-ordered tree at offset 0x11488)
void SpliceListToTree(Owner* owner, TreeNode** listHead) {
    TreeNode* node = *listHead;
    while (node != 0) {
        TreeNode* next = node->next;
        NodePtr curMin = owner->minNode ? NodePtr(owner->minNode) : NodePtr(&BSResource_StreamerTraits_MaxKeyValue_TRI);
        if (KeyLess(node, curMin.p)) {
            owner->minNode = node;
        }
        TreeNode* inserted;
        BSTIntrusiveRBTree_Insert_TRI(&owner->treeRoot, node, &inserted);
        node = next;
    }
    *listHead = 0;
}
}   // namespace ns_BSResource_Streamer_ScheduleRequestList_TRI

// @f4 0x140677610  bscore/bstintrusiverbtree.h:349
namespace ns_BSTIntrusiveRBTree_Search_CoordData {
struct TreeKey {
    uint64_t high;
    uint64_t low;
};

inline bool operator<(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowLess = x.low < y.low;
    bool highLess = x.high < y.high;
    return sameHigh & lowLess | highLess;
}

inline bool operator>(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowMore = x.low > y.low;
    bool highMore = x.high > y.high;
    return sameHigh & lowMore | highMore;
}

struct TreeNode {
    TreeKey key;      // +0x00
    TreeNode* left;   // +0x10
    TreeNode* right;  // +0x18
};

extern TreeKey BSResource_StreamerTraits_MaxKeyValue_CoordData;

struct KeyRef {
    KeyRef(const TreeKey* key) : key(key) {}
    const TreeKey* key;
};

TreeNode* BSTIntrusiveRBTree_Search_CoordData(TreeNode* apTreeRoot, const TreeKey* const& arKey)
{
    TreeNode* result = 0;
    KeyRef best(&BSResource_StreamerTraits_MaxKeyValue_CoordData);
    while (apTreeRoot) {
        const TreeKey& key = *arKey;
        bool sameHigh = best.key->high == key.high;
        bool sameLow = best.key->low == key.low;
        if (sameHigh & sameLow)
            break;
        const KeyRef& ref = apTreeRoot ? KeyRef(&apTreeRoot->key) : KeyRef(&BSResource_StreamerTraits_MaxKeyValue_CoordData);
        if (!(*ref.key < key) && *ref.key < *best.key) {
            result = apTreeRoot;
            best = ref;
        }
        if (key < *ref.key)
            apTreeRoot = apTreeRoot->left;
        else if (key > *ref.key)
            apTreeRoot = apTreeRoot->right;
    }
    return result;
}
}   // namespace ns_BSTIntrusiveRBTree_Search_CoordData

// @f4 0x140677740  bscore/bstintrusiverbtree.h:349
namespace ns_BSTIntrusiveRBTree_Search_TRI {
struct TreeKey {
    uint64_t high;
    uint64_t low;
};

inline bool operator<(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowLess = x.low < y.low;
    bool highLess = x.high < y.high;
    return sameHigh & lowLess | highLess;
}

inline bool operator>(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowMore = x.low > y.low;
    bool highMore = x.high > y.high;
    return sameHigh & lowMore | highMore;
}

struct TreeNode {
    TreeKey key;      // +0x00
    TreeNode* left;   // +0x10
    TreeNode* right;  // +0x18
};

extern TreeKey BSResource_StreamerTraits_MaxKeyValue_TRI;

struct KeyRef {
    KeyRef(const TreeKey* key) : key(key) {}
    const TreeKey* key;
};

TreeNode* BSTIntrusiveRBTree_Search_TRI(TreeNode* apTreeRoot, const TreeKey* const& arKey)
{
    TreeNode* result = 0;
    KeyRef best(&BSResource_StreamerTraits_MaxKeyValue_TRI);
    while (apTreeRoot) {
        const TreeKey& key = *arKey;
        bool sameHigh = best.key->high == key.high;
        bool sameLow = best.key->low == key.low;
        if (sameHigh & sameLow)
            break;
        const KeyRef& ref = apTreeRoot ? KeyRef(&apTreeRoot->key) : KeyRef(&BSResource_StreamerTraits_MaxKeyValue_TRI);
        if (!(*ref.key < key) && *ref.key < *best.key) {
            result = apTreeRoot;
            best = ref;
        }
        if (key < *ref.key)
            apTreeRoot = apTreeRoot->left;
        else if (key > *ref.key)
            apTreeRoot = apTreeRoot->right;
    }
    return result;
}
}   // namespace ns_BSTIntrusiveRBTree_Search_TRI

// @f4 0x140677870  bsresource/bsresourceentrycache.h:814
namespace ns_BSResource_REntryCache_Search_CoordData {
struct HashKey
{
    unsigned int low;    // 00
    unsigned int high;   // 04
    unsigned int extra;  // 08
};

struct HashTable
{
    void* unk00;            // 00
    HashKey** entries;      // 08
    unsigned int capacity;  // 10
};

static unsigned long long CombineKey(const HashKey* key)
{
    return ((unsigned long long)key->high << 32) | key->low;
}

HashKey** BSResource_REntryCache_Search_CoordData(HashTable* table, const HashKey* arID, HashKey* apTombstone)
{
    unsigned int probes = table->capacity;
    unsigned int mask = probes - 1;
    HashKey** result = 0;
    unsigned int index = arID->low & mask;
    do {
        HashKey** slot = &table->entries[index];
        HashKey* entry = *slot;
        if (entry == 0) {
            if (result == 0) {
                result = slot;
            }
            probes = 1;
        } else if (entry == apTombstone) {
            if (result == 0) {
                result = slot;
            }
            index = (index * 5 + 1) & mask;
        } else {
            bool sameId = CombineKey(entry) == CombineKey(arID);
            bool sameExtra = entry->extra == arID->extra;
            if (sameId & sameExtra) {
                result = slot;
                probes = 1;
            } else {
                index = (index * 5 + 1) & mask;
            }
        }
    } while (--probes != 0);
    return result;
}
}   // namespace ns_BSResource_REntryCache_Search_CoordData

// @f4 0x140677930  bsresource/bsresourceentrycache.h:814
namespace ns_BSResource_REntryCache_Search_TRI {
struct HashKey
{
    unsigned int low;    // 00
    unsigned int high;   // 04
    unsigned int extra;  // 08
};

struct HashTable
{
    void* unk00;            // 00
    HashKey** entries;      // 08
    unsigned int capacity;  // 10
};

static unsigned long long CombineKey(const HashKey* key)
{
    return ((unsigned long long)key->high << 32) | key->low;
}

HashKey** BSResource_REntryCache_Search_TRI(HashTable* table, const HashKey* arID, HashKey* apTombstone)
{
    unsigned int probes = table->capacity;
    unsigned int mask = probes - 1;
    HashKey** result = 0;
    unsigned int index = arID->low & mask;
    do {
        HashKey** slot = &table->entries[index];
        HashKey* entry = *slot;
        if (entry == 0) {
            if (result == 0) {
                result = slot;
            }
            probes = 1;
        } else if (entry == apTombstone) {
            if (result == 0) {
                result = slot;
            }
            index = (index * 5 + 1) & mask;
        } else {
            bool sameId = CombineKey(entry) == CombineKey(arID);
            bool sameExtra = entry->extra == arID->extra;
            if (sameId & sameExtra) {
                result = slot;
                probes = 1;
            } else {
                index = (index * 5 + 1) & mask;
            }
        }
    } while (--probes != 0);
    return result;
}
}   // namespace ns_BSResource_REntryCache_Search_TRI

// @f4 0x140677b40  bsresource/bsresourcestreamer.h:222
namespace ns_BSResource_Streamer_TableFind_CoordData {
struct HashEntry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t key;
};

struct HashTable2048 {
    HashEntry* buckets[0x400];

    HashEntry* BSResource_Streamer_TableFind_CoordData(uint64_t key);
};

HashEntry* HashTable2048::BSResource_Streamer_TableFind_CoordData(uint64_t apEntry) {
    const uint8_t* raw = reinterpret_cast<const uint8_t*>(this);
    uint32_t remaining = *reinterpret_cast<const uint32_t*>(raw + 0x104a0);
    uint32_t idx = static_cast<uint32_t>((apEntry >> 4) & 0x3ff);
    HashEntry* result = 0;
    for (uint32_t probes = 0x400; remaining != 0 && probes != 0; --probes) {
        HashEntry* entry = buckets[idx];
        if (!entry) {
            remaining = 0;
        } else if (entry != *reinterpret_cast<HashEntry* const*>(raw + 0x10498)) {
            if (entry->key == apEntry) {
                result = entry;
                remaining = 0;
            } else {
                --remaining;
            }
        }
        idx = (idx * 5 + 1) & 0x3ff;
    }
    return result;
}
}   // namespace ns_BSResource_Streamer_TableFind_CoordData

// @f4 0x140677c50  bsresource/bsresourceentrycache.h:156
namespace ns_BSResource_REntryCache_TryAcquireWriteOrResetCtrl_CoordData {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

union LockVal {
    volatile long raw;
};

bool BSResource_REntryCache_TryAcquireWriteOrResetCtrl_CoordData(LockVal* lockVal, uint32_t* arSleeper) {
    LockVal desired;
    desired.raw = static_cast<long>(0x80000000u);
    LockVal expected;
    expected.raw = 1;
    bool ok = (_InterlockedCompareExchange(&lockVal->raw, desired.raw, expected.raw) == 1);
    if (!ok) {
        _InterlockedDecrement(&lockVal->raw);
        if (*arSleeper < 10000) {
            ++(*arSleeper);
            Sleep(0);
        } else {
            Sleep(1);
        }
    } else {
        _mm_mfence();
    }
    return ok;
}
}   // namespace ns_BSResource_REntryCache_TryAcquireWriteOrResetCtrl_CoordData

// @f4 0x140677cf0  bsresource/bsresourceentrycache.h:156
namespace ns_BSResource_REntryCache_TryAcquireWriteOrResetCtrl_TRI {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

union LockVal {
    volatile long raw;
};

bool BSResource_REntryCache_TryAcquireWriteOrResetCtrl_TRI(LockVal* lockVal, uint32_t* arSleeper) {
    LockVal desired;
    desired.raw = static_cast<long>(0x80000000u);
    LockVal expected;
    expected.raw = 1;
    bool ok = (_InterlockedCompareExchange(&lockVal->raw, desired.raw, expected.raw) == 1);
    if (!ok) {
        _InterlockedDecrement(&lockVal->raw);
        if (*arSleeper < 10000) {
            ++(*arSleeper);
            Sleep(0);
        } else {
            Sleep(1);
        }
    } else {
        _mm_mfence();
    }
    return ok;
}
}   // namespace ns_BSResource_REntryCache_TryAcquireWriteOrResetCtrl_TRI

// @f4 0x140677db0  bsresource/bsresourcestreamer.h:352
namespace ns_BSResource_Streamer_UnscheduleRequest_CoordData {
// A large manager with a cached object pointer.  src: reasoned name
struct Manager {
    uint8_t m_pad00[0x10490];
    void* m_cached;  // +0x10490
};

// Resolves the replacement object for the cached slot.  src: traced callee
extern "C" void* BSTIntrusiveRBTree_Iterate_CoordData(void* object);
// Forwards the object to the manager's worker.  src: traced callee
extern "C" void BSTIntrusiveRBTree_Remove_CoordData(void* object);

// Refreshes the cached object when it matches, then processes the object.
// src: reasoned name
void SetCurrent(Manager* self, void* apReq)
{
    if (apReq == self->m_cached)
        self->m_cached = BSTIntrusiveRBTree_Iterate_CoordData(apReq);

    BSTIntrusiveRBTree_Remove_CoordData(apReq);
}
}   // namespace ns_BSResource_Streamer_UnscheduleRequest_CoordData

// @f4 0x140677e70  bsresource/BSResourceEntryDB.h:1377
namespace ns_BSResource_EntryDB_BSFaceGenDB_FG_DBTraits_UserFlush {
int BSResource_EntryDB_BSFaceGenDB_FG_DBTraits_UserFlush(void* self)
{
    return 0;
}
}   // namespace ns_BSResource_EntryDB_BSFaceGenDB_FG_DBTraits_UserFlush

// @f4 0x140677e80  bsresource/BSResourceEntryDB.h:1377
namespace ns_BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits_UserFlush {
// Returns zero.
int BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits_UserFlush() { return 0; }
}   // namespace ns_BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits_UserFlush

// @f4 0x140677e90  bsresource/BSResourceEntryDB.h:1551
namespace ns_BSResource_EntryDB_BSFaceGenDB_FG_DBTraits_WaitFor {
// A record whose dword at +0x0C carries a 3-bit state tag in bits 28-30.
struct Rec {
    int unk00;
    int unk04;
    int unk08;
    unsigned int state0c;
};

// The owning object; its database sub-object starts at +0x100.
struct Owner {
    int unk00;
};

bool BSResource_EntryDBBaseUtil_WaitForEntry(Rec* rec, bool flag, int arg4, Owner* self);
void BSResource_EntryDBBase_ForceLoadEntry_CoordData(void* database, Rec* rec, Owner* self);

// Settles the record behind the pointer, lets the database take it over when
// the settling call did not, and returns 0 when the record is left in one of
// the two transient states; a null record returns 1.
int BSResource_EntryDB_BSFaceGenDB_FG_DBTraits_WaitFor(Owner* self, Rec** arHandle, bool abFlush, int auiMaxPriority)
{
    Rec* rec = *arHandle;
    int ok = 1;
    if (rec != 0) {
        if (!BSResource_EntryDBBaseUtil_WaitForEntry(rec, abFlush, auiMaxPriority, self))
            BSResource_EntryDBBase_ForceLoadEntry_CoordData((char*)self + 0x100, rec, self);
        unsigned int state = rec->state0c & 0x70000000u;
        if (state == 0x30000000u || state == 0x40000000u)
            ok = 0;
    }
    return ok;
}
}   // namespace ns_BSResource_EntryDB_BSFaceGenDB_FG_DBTraits_WaitFor

// @f4 0x140677f10  bsresource/BSResourceEntryDB.h:1551
namespace ns_BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits_WaitFor {
struct RefOwner;

bool BSResource_EntryDBBaseUtil_WaitForEntry(void* ref, bool flag, uint32_t type, void* owner);
void BSResource_EntryDBBase_ForceLoadEntry_BSFaceGenDB_TRI_BSTSmartPointer_TriData_BSTSmartPointerIntrusiveRefCount_IEntryDB(void* list, void* ref, void* owner);

struct RefHolder
{
    void* ref;
};

struct Owner
{
    char pad[0x100];
    void* list;
};

int BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits_WaitFor(Owner* owner, RefHolder* arHandle, bool abFlush, uint32_t auiMaxPriority)
{
    int result = 1;
    void* ref = arHandle->ref;
    if (ref)
    {
        if (!BSResource_EntryDBBaseUtil_WaitForEntry(ref, abFlush, auiMaxPriority, owner))
        {
            BSResource_EntryDBBase_ForceLoadEntry_BSFaceGenDB_TRI_BSTSmartPointer_TriData_BSTSmartPointerIntrusiveRefCount_IEntryDB(&owner->list, ref, owner);
        }
        uint32_t v = *(uint32_t*)((uint8_t*)ref + 0xc) & 0x70000000;
        if (v == 0x30000000 || v == 0x40000000)
            result = 0;
    }
    return result;
}
}   // namespace ns_BSResource_EntryDB_BSFaceGenDB_TRI_DBTraits_WaitFor

// @f4 0x140677fb0  VC/vector:1478
namespace ns_std_vector_FanFgResidualS_std_allocator_FanFgResidualS_Destroy {
extern "C" void FanFgResidualS_dtor(void* self);

extern "C" void std_vector_FanFgResidualS_std_allocator_FanFgResidualS_Destroy(void* self, uint8_t* _First, uint8_t* _Last)
{
    if (_First == _Last) {
        return;
    }
    do {
        FanFgResidualS_dtor(_First);
        _First += 0x88;
    } while (_First != _Last);
}
}   // namespace ns_std_vector_FanFgResidualS_std_allocator_FanFgResidualS_Destroy

// @f4 0x140678020  VC/vector:1535
namespace ns_std_vector_unsigned_char_std_allocator_unsigned_char_Tidy {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

extern "C" void* imp_Orphan_all_Container_base0_std_QEAAXXZ;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Container {
    void* data;
    void* unk08;
    void* unk10;
};

extern "C" void std_vector_unsigned_char_std_allocator_unsigned_char_Tidy(Container* self)
{
    if (self->data == nullptr) {
        return;
    }
    ((void(*)(void*))imp_Orphan_all_Container_base0_std_QEAAXXZ)(self);
    void* ptr = self->data;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, false);
    self->data = nullptr;
    self->unk08 = nullptr;
    self->unk10 = nullptr;
}
}   // namespace ns_std_vector_unsigned_char_std_allocator_unsigned_char_Tidy

// @f4 0x140678090  VC/vector:1535
namespace ns_std_vector_float_std_allocator_float_Tidy {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

extern "C" void* imp_Orphan_all_Container_base0_std_QEAAXXZ;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Container {
    void* data;
    void* unk08;
    void* unk10;
};

extern "C" void std_vector_float_std_allocator_float_Tidy(Container* self)
{
    if (self->data == nullptr) {
        return;
    }
    ((void(*)(void*))imp_Orphan_all_Container_base0_std_QEAAXXZ)(self);
    void* ptr = self->data;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, false);
    self->data = nullptr;
    self->unk08 = nullptr;
    self->unk10 = nullptr;
}
}   // namespace ns_std_vector_float_std_allocator_float_Tidy

// @f4 0x140678100  VC/vector:1535
namespace ns_std_vector_FanFgResidualS_std_allocator_FanFgResidualS_Tidy {
extern "C" void FanFgResidualS_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool a);
extern "C" void* imp_Orphan_all_Container_base0_std_QEAAXXZ;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer[];

struct Cls {
    void* begin;
    void* end;
    void* cap;
};

extern "C" void std_vector_FanFgResidualS_std_allocator_FanFgResidualS_Tidy(Cls* self)
{
    if (self->begin == nullptr) {
        return;
    }
    reinterpret_cast<void(*)(void*)>(imp_Orphan_all_Container_base0_std_QEAAXXZ)(self);
    void* rsi = self->end;
    void* rbx = self->begin;
    while (rbx != rsi) {
        FanFgResidualS_dtor(rbx);
        rbx = reinterpret_cast<uint8_t*>(rbx) + 0x88;
    }
    rbx = self->begin;
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, rbx, false);
    self->begin = nullptr;
    self->end = nullptr;
    self->cap = nullptr;
}
}   // namespace ns_std_vector_FanFgResidualS_std_allocator_FanFgResidualS_Tidy

// @f4 0x1406781a0  VC/vector:1413
namespace ns_std_vector_float_std_allocator_float_clear {
// std_vector_float_std_allocator_float_clear
//
// Empties a range of elements.  Everything the range has handed out is cut loose
// from it first, so no iterator is left pointing into storage that is about to be
// reused; then the end of the range is moved back onto its start, which is all it
// takes to make the range hold nothing.  No element is destroyed and no storage is
// released here, so what the elements are does not show in this: the two ends are
// addresses, and only their addresses matter.

namespace std
{

// The runtime's iterator bookkeeping for a container built without iterator
// debugging.  It carries no data of its own; the work of detaching the iterators
// lives in the runtime rather than in each container that uses it.
struct __declspec(dllimport) _Container_base0
{
    void _Orphan_all();
};

}

// A range of elements, given by its first element and by one past its last.
struct ElementRange : std::_Container_base0
{
    uintptr_t first;
    uintptr_t last;
};

void std_vector_float_std_allocator_float_clear(ElementRange* range)
{
    range->_Orphan_all();
    range->last = range->first;
}
}   // namespace ns_std_vector_float_std_allocator_float_clear

// @f4 0x1406781c0  facegen/TriFileIO.hpp:318
namespace ns_FffTriFileDataS_clearAll {
void BSTArrayHeapAllocator_Deallocate(void* allocator) throw();   // frees an array's heap buffer
void BSTArrayBase_dtor(uint32_t* size) throw();    // the array base's destructor
void BSTArrayHeapAllocator_dtor(void* allocator) throw();   // the heap allocator's destructor
void BSFixedString_dtor(void* string) throw();      // destroys a string

// A heap array as the three cleared lists hold it: data, capacity and size.
struct ClearedListArray {
    void* data;           // 00
    uint32_t capacity;    // 08
    char unk0C[0x04];     // 0C
    uint32_t size;        // 10
    char unk14[0x04];     // 14

    ~ClearedListArray()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(&size);
        BSTArrayHeapAllocator_dtor(this);
    }
};

// A string as the entries hold it.
struct ClearedListString {
    void* data;   // 00

    ~ClearedListString()
    {
        BSFixedString_dtor(this);
    }
};

// An entry of the first list (0x38 bytes): its name and an array.
struct ClearedListEntry38 {
    ClearedListString name;    // 00
    char unk08[0x08];          // 08
    ClearedListArray items;    // 10
    char unk28[0x10];          // 28
};

// An entry of the second list (0x30 bytes): its name and an array.
struct ClearedListEntry30 {
    ClearedListString name;    // 00
    char unk08[0x10];          // 08
    ClearedListArray items;    // 18
};

// A list header: data, capacity and size.
template <class T>
struct ClearedListOf {
    T* data;              // 00
    uint32_t capacity;    // 08
    char unk0C[0x04];     // 0C
    uint32_t size;        // 10
    char unk14[0x04];     // 14

    // Destroys every element, frees the buffer and resets the size.
    __forceinline void Clear()
    {
        T* element = data;
        if (element) {
            const uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                element->~T();
                ++element;
            }
            BSTArrayHeapAllocator_Deallocate(this);
            size = 0;
        }
    }
};

// The owner of the three lists.
struct ClearedListsOwner {
    ClearedListOf<ClearedListEntry38> first;    // 00
    ClearedListOf<ClearedListEntry30> second;   // 18
    ClearedListOf<uint32_t> third;              // 30
};

// src: reasoned name (clears three lists; the real name is not known yet).
// Clears the owner's three lists: the entries of the first two are destroyed (name and array), then every list's
// buffer is freed and its size reset.
void FffTriFileDataS_clearAll(ClearedListsOwner* owner)
{
    owner->first.Clear();
    owner->second.Clear();
    owner->third.Clear();
}
}   // namespace ns_FffTriFileDataS_clearAll

// @f4 0x1406782d0  VC/xmemory0:886
namespace ns_std_Wrap_alloc_std_allocator_unsigned_char_deallocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Wrap_alloc_std_allocator_unsigned_char_deallocate(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_Wrap_alloc_std_allocator_unsigned_char_deallocate

// @f4 0x140678310  VC/xmemory0:886
namespace ns_std_Wrap_alloc_std_allocator_float_deallocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Wrap_alloc_std_allocator_float_deallocate(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_Wrap_alloc_std_allocator_float_deallocate

// @f4 0x140678350  VC/xmemory0:886
namespace ns_std_Wrap_alloc_std_allocator_FanFgResidualS_deallocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Wrap_alloc_std_allocator_FanFgResidualS_deallocate(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_Wrap_alloc_std_allocator_FanFgResidualS_deallocate

// @f4 0x140678390  VC/xmemory0:585
namespace ns_std_allocator_unsigned_char_deallocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_unsigned_char_deallocate(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_unsigned_char_deallocate

// @f4 0x1406783d0  VC/xmemory0:585
namespace ns_std_allocator_float_deallocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_float_deallocate(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_float_deallocate

// @f4 0x140678410  VC/xmemory0:585
namespace ns_std_allocator_FanFgResidualS_deallocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_FanFgResidualS_deallocate(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_FanFgResidualS_deallocate

// @f4 0x142a53250  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_BSFaceGenDB {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_BSFaceGenDB;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_BSFaceGenDB(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_BSFaceGenDB);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_BSFaceGenDB

// @f4 0x142a53260  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_BSFaceGenDB {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_BSFaceGenDB;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_BSFaceGenDB(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_BSFaceGenDB);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_BSFaceGenDB

// @f4 0x142a53270  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSFaceGenDB {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSFaceGenDB;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSFaceGenDB(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSFaceGenDB);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSFaceGenDB

// @f4 0x142a53280  shared/facegen/BSFaceGenDB.cpp:42
namespace ns_init_BSFaceGenDB_FgID {
// src: reasoned name

extern unsigned char BSFaceGenDB_FgID[];
void* BSResource_ID_ctor_char_BSResourceID(void*, void*);

void* init_BSFaceGenDB_FgID()
{
    return BSResource_ID_ctor_char_BSResourceID(BSFaceGenDB_FgID, ".fg");
}
}   // namespace ns_init_BSFaceGenDB_FgID

// @f4 0x142a532a0  shared/facegen/BSFaceGenDB.cpp:41
namespace ns_init_BSFaceGenDB_TriID {
extern unsigned char BSFaceGenDB_TriID[];
void BSResource_ID_ctor_char_BSResourceID(void*, const char*);

void init_BSFaceGenDB_TriID()
{
    BSResource_ID_ctor_char_BSResourceID(BSFaceGenDB_TriID, ".tri");
}
}   // namespace ns_init_BSFaceGenDB_TriID

// @f4 0x142bb6f40
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_BSFaceGenDB {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_BSFaceGenDB()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_BSFaceGenDB

// @f4 0x142bb6f50
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_BSFaceGenDB {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_BSFaceGenDB()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_BSFaceGenDB

// @f4 0x142bb6f60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSFaceGenDB {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSFaceGenDB()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSFaceGenDB
