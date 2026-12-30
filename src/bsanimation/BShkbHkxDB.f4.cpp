// Functions of bsanimation/BShkbHkxDB in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "havok_base.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSTSmallArrayHeapAllocator_48.h"
#include "BSNonReentrantSpinLock.h"
#include "MemoryManager.h"
#include "NiPointer.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include <new>
#include "Setting.h"
#include "shared/BSAnimationDBData.h"
#include "BSTSingletonImplicit.h"
#include "shared/QueuedFile.h"
#include "shared/BSTAtomicValue.h"
#include "types/hkBool.h"
#include "types/hkRootLevelContainer.h"
#include "types/hkLoader.h"
#include "types/QueuedChildren.h"
#include "types/hkSeekableStreamReader.h"

// @f4 0x1414a5e80  bsanimation/BShkbHkxDB.cpp:221
namespace ns_BShkbHkxDB_hkxDBData_LoadImpl {
namespace BSResource
{
class Stream
{
public:
    virtual ~Stream();
    virtual unsigned int DoOpen() throw();
    virtual void DoClose() throw();

    void IncRef()
    {
        long count = flags;
        long previous;
        do {
            previous = count;
            count = _InterlockedCompareExchange(&flags, previous + 0x1000, previous);
        } while (count != previous);
    }

    void DecRef()
    {
        long count = flags;
        long previous;
        long next;
        do {
            previous = count;
            next = previous - 0x1000;
            count = _InterlockedCompareExchange(&flags, next, previous);
        } while (count != previous);

        if ((next & 0xfffff000) == 0) {
            delete this;
        }
    }

    void Open()
    {
        long previous;
        do {
            previous = flags;
        } while (_InterlockedCompareExchange(&flags, previous | 0xe, previous) != previous);
        DoOpen();
    }

    void Close()
    {
        long previous;
        do {
            previous = flags;
        } while (_InterlockedCompareExchange(&flags, previous & ~0xe, previous) != previous);
        DoClose();
    }

private:
    unsigned int totalSize;
    long flags;
};
}

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* object) { object->IncRef(); }

    template <class T>
    static void Release(T* object) { object->DecRef(); }
};

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        if (pPtr) {
            RefManager::Acquire(pPtr);
        }
    }

    ~BSTSmartPointer()
    {
        if (pPtr) {
            RefManager::Release(pPtr);
        }
    }

    T* operator->() const { return pPtr; }

private:
    T* pPtr;
};

typedef BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> StreamPtr;


class hkStreamReader : public hkReferencedObject
{
public:
    virtual ~hkStreamReader() {}
    virtual hkBool isOk() const;
    virtual int read(void* buffer, int bytes);
};

class hkBufferedStreamReader : public hkStreamReader
{
public:
    hkBufferedStreamReader(hkStreamReader* stream, int bufferSize) throw(); // Q14: the constructor has no exception cleanup here.
    virtual ~hkBufferedStreamReader();

private:
    unsigned char bufferState[48];
};

class hkTypeInfoRegistry;

class hkLoader : public hkReferencedObject
{
public:
    virtual hkRootLevelContainer* load(hkStreamReader*) throw(); // Q14: loading does not require an exception cleanup here.
    virtual void* load(const char*, const hkClass&);
    virtual void* load(hkStreamReader*, const hkClass&);
    virtual void* load(const char*, const hkClass&, hkTypeInfoRegistry*);
    virtual void* load(hkStreamReader*, const hkClass&, hkTypeInfoRegistry*);
    virtual hkRootLevelContainer* load(const char*);
    virtual hkRootLevelContainer* load(const void*, int);

private:
    void* resources;
    int numResources;
    int resourceCapacity;
};


class BSAnimationDBData
{
public:
    virtual ~BSAnimationDBData();

protected:
    virtual const BSFixedString& GetDBDataTypeImpl() const = 0;
    virtual bool LoadImpl(const char*, StreamPtr&) = 0;
};

class BShkbHkxDB
{
    class StreamAdaptor : public hkStreamReader
    {
    public:
        explicit StreamAdaptor(const StreamPtr& stream) : stream(stream), position(0)
        {
            this->stream->Open();
        }

        virtual ~StreamAdaptor() { stream->Close(); }

        virtual hkBool isOk() const;
        virtual int read(void* buffer, int bytes);

    private:
        StreamPtr stream;
        uint64_t position;
    };

    class hkxDBData : public hkLoader, public BSAnimationDBData
    {
    protected:
        virtual bool LoadImpl(const char*, StreamPtr& arpStream);

        void Load(hkStreamReader& reader) { pContainer = load(&reader); }

    private:
        hkRootLevelContainer* pContainer;
    };
};

// src: PC_PDB_2019 0x1414a5e80
bool BShkbHkxDB::hkxDBData::LoadImpl(const char*, StreamPtr& arpStream)
{
    StreamAdaptor adaptor(arpStream);
    hkBufferedStreamReader reader(&adaptor, 0x400);
    Load(reader);
    return pContainer != 0;
}
}   // namespace ns_BShkbHkxDB_hkxDBData_LoadImpl

// @f4 0x1414a5fd0  bsanimation/BShkbHkxDB.cpp:431
namespace ns_BShkbHkxDB_DBTraits_Create {
// src: PC_PDB_2019 0x1414a5fd0
// BShkbHkxDB::DBTraits::Create — create a Havok animation database from a stream.

namespace BSResource {
class Stream {
public:
    virtual ~Stream() {}
};
}

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class Policy>
class BSTSmartPointer {
public:
    T* pPtr;
};

struct BSFixedString {
    const char* pStr;
};

class BSAnimationDBData {
public:
    virtual void reserved0() = 0;
    virtual void GetDBDataTypeImpl() = 0;
    virtual bool Load(char const* apAssetName,
                      BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arpStream) = 0;
};

class IBSTCreator {
public:
    virtual void reserved0() = 0;
    virtual BSAnimationDBData* Create() = 0;
    virtual void Destroy(BSAnimationDBData* apData) = 0;
};

extern const char* hkxDBDataName;   // BSFixedString hkxDBDataName
extern const char* ProjecthkxDBDataName;   // BSFixedString ProjecthkxDBDataName
extern __declspec(thread) uint32_t etMemContextS;
extern "C" void* BSTFactoryManager_GetFactory_BSAnimationDBData(void* apManager, const BSFixedString& arKey);
extern "C" void* BSTSingletonImplicit_QInstance_BSAnimationDBData();

struct BShkbHkxDB {
    struct DBTraits {
        class ArgsType {
        public:
            bool* pLoadedToken;
            BSFixedString DBDataType;
        };

        static void Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arpStream,
                           char const* apAssetName, ArgsType const& arArgs,
                           BSAnimationDBData*& arpResult, unsigned int& aruiFlags);
    };
};

void BShkbHkxDB::DBTraits::Create(
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arpStream,
    char const* apAssetName, ArgsType const& arArgs,
    BSAnimationDBData*& arpResult, unsigned int& aruiFlags)
{
    const uint32_t isHkx = (arArgs.DBDataType.pStr == hkxDBDataName ||
                            arArgs.DBDataType.pStr == ProjecthkxDBDataName);

    // Scoped thread context: only the low byte of the selector is significant.
    struct ContextGuard {
        uint32_t old;
        ContextGuard(uint32_t v) : old(etMemContextS) { etMemContextS = v; }
        ~ContextGuard() { etMemContextS = old; }
    } guard((isHkx & 0xffu) ? 0x73 : 0x79);

    arpResult = NULL;

    IBSTCreator* pCreator = (IBSTCreator*)BSTFactoryManager_GetFactory_BSAnimationDBData(BSTSingletonImplicit_QInstance_BSAnimationDBData(), arArgs.DBDataType);
    if (pCreator) {
        BSAnimationDBData* pData = pCreator->Create();
        if (pData) {
            if (pData->Load(apAssetName, arpStream)) {
                arpResult = pData;
                aruiFlags = 0;
            } else {
                IBSTCreator* pCreator2 = (IBSTCreator*)BSTFactoryManager_GetFactory_BSAnimationDBData(BSTSingletonImplicit_QInstance_BSAnimationDBData(), arArgs.DBDataType);
                if (pCreator2) pCreator2->Destroy(pData);
            }
        }
    }

}
}   // namespace ns_BShkbHkxDB_DBTraits_Create

// @f4 0x1414a60f0  bsanimation/BShkbHkxDB.cpp:454
namespace ns_BShkbHkxDB_DBTraits_Destroy {
// src: PDB 1.10.155 (class BSFixedString operator==)
inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs) { return arLhs.pData == arRhs.pData; }

namespace BSResource
{
    class Stream;
}

// src: PDB 1.10.155 (class template BSTSmartPointer and its policy argument, as LoadImpl spells them)
template <class T, template <class> class TPolicy>
class BSTSmartPointer;

template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// src: PDB 1.10.155 (class BSAnimationDBData: the constructor, the destructor, GetDBDataType,
// GetDBDataTypeImpl and LoadImpl with its parameter)
class BSAnimationDBData
{
public:
    BSAnimationDBData();

    virtual ~BSAnimationDBData();
    virtual const BSFixedString& GetDBDataTypeImpl() const = 0;
    virtual bool LoadImpl(const char*, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>&) = 0;

    const BSFixedString& GetDBDataType() const { return GetDBDataTypeImpl(); }
};

// src: PDB 1.10.155 (struct template IBSTCreator: the destructor and virtual slots 1 to 2, Destroy's parameter)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
    virtual void Destroy(const T* apCreatedObject) const = 0;
};


// src: PDB 1.10.155 (class template BSTFactoryManager: the base, GetFactory and its parameter; the size, 0x328)
template <class TKey, class TCreator, int TCount, template <class> class TSingleton>
class BSTFactoryManager : public TSingleton<BSTFactoryManager<TKey, TCreator, TCount, TSingleton> >
{
public:
    const TCreator* GetFactory(const TKey& arName);

    unsigned char unknown000[0x328];
};

// src: PDB 1.10.155 (enumeration MEM_CONTEXT, the enumerators the code sets)
enum MEM_CONTEXT
{
    MC_HAVOK_BEHAVIOR = 0x73,
    MC_ANIMATION_TEXT_DYNAMIC = 0x79
};

// etMemContextS (src: PDB 1.10.155), the thread's present memory context; a thread-local the shared map does not name
extern __declspec(thread) MEM_CONTEXT etMemContextS;

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = etMemContextS;
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};

// hkxDBDataName and ProjecthkxDBDataName (src: PDB 1.10.155 for their names); the shared map does not name them
extern BSFixedString hkxDBDataName;
extern BSFixedString ProjecthkxDBDataName;

static inline bool IsHavokBehavior(const BSFixedString& arType)
{
    return arType == hkxDBDataName || arType == ProjecthkxDBDataName;
}

namespace BShkbHkxDB
{
    // src: PDB 1.10.155 (struct DBTraits and Destroy with its parameter arpData)
    struct DBTraits
    {
        static void Destroy(BSAnimationDBData*& arpData);
    };
}

// src: PC_PDB_2019 0x1414a60f0
void BShkbHkxDB::DBTraits::Destroy(BSAnimationDBData*& arpData)
{
    if (!arpData)
        return;

    const BSFixedString& arType = arpData->GetDBDataType();
    MEM_CONTEXT memContextValue = IsHavokBehavior(arType) ? MC_HAVOK_BEHAVIOR : MC_ANIMATION_TEXT_DYNAMIC;
    AutoMemContext memContext(memContextValue, true, __FILE__, __LINE__);

    BSAnimationDBData* pData = arpData;
    typedef BSTFactoryManager<BSFixedString, IBSTCreator<BSAnimationDBData>, 32, BSTSingletonImplicit> FactoryManager;
    const IBSTCreator<BSAnimationDBData>* pCreator =
        BSTSingletonImplicit<FactoryManager>::QInstance().GetFactory(arType);
    if (pCreator)
        pCreator->Destroy(pData);

    arpData = 0;
}
}   // namespace ns_BShkbHkxDB_DBTraits_Destroy

// @f4 0x1414a6340  bsanimation/BShkbHkxDB.cpp:285
namespace ns_BShkbHkxDB_ProjectDBData_dtor {
extern void BSTArrayBase_dtor(BSTArrayBase *),
    BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *);
extern void UniqueBehaviorServer_ReturnBehaviors(void *), BSTArray_LoadedBehavior_BSTSmallArrayHeapAllocator_8_Clear(void *, bool),
    BSTArray_Clear_BSAnimationDBData(void *, bool);
extern void BSTScatterTableBase_dtor_BSFixedString_BSTSetKeyValuePolicy(void *), BSTScatterTableBase_dtor_BSFixedString_int(void *), BSTScatterTableBase_dtor_hkbStateMachine(void *);
struct StringArray : BSTArrayHeapAllocator, BSTArrayBase {
  ~StringArray() {
    BSFixedString *p = static_cast<BSFixedString *>(data);
    if (p) {
      if (size) {
        size_t n = size;
        do {
          p->~BSFixedString();
          ++p;
        } while (--n);
      }
      Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
  }
};
struct HandleArray {
  BSTArrayHeapAllocator alloc;
  BSTArrayBase base;
  ~HandleArray() {
    BSTArray_Clear_BSAnimationDBData(this, true);
    BSTArrayBase_dtor(&base);
    BSTArrayHeapAllocator_dtor(&alloc);
  }
};
struct UniqueBehaviors {
  char allocator[16];
  BSTArrayBase base;
  ~UniqueBehaviors() {
    BSTArray_LoadedBehavior_BSTSmallArrayHeapAllocator_8_Clear(this, true);
    BSTArrayBase_dtor(&base);
  }
};
struct StateMap {
  char policy[8], table[40];
  ~StateMap() { BSTScatterTableBase_dtor_hkbStateMachine(table); }
};
struct NameMap {
  char policy[8], table[40];
  ~NameMap() { BSTScatterTableBase_dtor_BSFixedString_int(table); }
};
struct EventSet {
  char policy[8], table[40];
  ~EventSet() { BSTScatterTableBase_dtor_BSFixedString_BSTSetKeyValuePolicy(table); }
};
struct HkPtr {
  hkReferencedObject *ptr;
  ~HkPtr() {
    if (ptr)
      ptr->removeReference();
    ptr = 0;
  }
};
struct GlobalPtr {
  hkReferencedObject *ptr;
  ~GlobalPtr() {
    if (ptr)
      ptr->removeReference();
  }
};
class BSAnimationDBData {
public:
  virtual ~BSAnimationDBData() {}
  char state[8];
};
class BShkbHkxDB {
public:
  class hkxDBData : public hkLoader, public BSAnimationDBData {
  public:
    virtual ~hkxDBData() {}
  };
  class ProjectDBData : public hkxDBData {
  public:
    StateMap StateMachineTemplateMap;
    HandleArray HandleA;
    NameMap mNameToVariableID, mNameToEventID;
    StringArray EventNamesA, PossibleStatesA;
    EventSet SyncAnimEvents;
    unsigned __int64 Identifier;
    HkPtr spAnimationBindingSet, spCharacterPropertyIdMap;
    hkReferencedObject *phkbProjectData;
    volatile unsigned uiLoadedState;
    HkPtr spLockedSetup, spUnlockedSetup;
    GlobalPtr spGlobalTransitionData;
    UniqueBehaviors UniqueBehaviorA;
    bool bHasUserControlledClipGenerators;
    virtual ~ProjectDBData();
  };
};
// src: PC_PDB_2019 0x1414a6340
BShkbHkxDB::ProjectDBData::~ProjectDBData() {
  if (phkbProjectData)
    phkbProjectData->removeReference();
  UniqueBehaviorServer_ReturnBehaviors(&UniqueBehaviorA);
}
}   // namespace ns_BShkbHkxDB_ProjectDBData_dtor

// @f4 0x1414a6d10  bsanimation/BShkbHkxDB.cpp:615
namespace ns_BShkbHkxDB_Demand_char {
extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};

class BSAnimationDBData;

namespace BSResource {

enum ErrorCode {
    kSuccess = 0,
    kNotFound = 1
};

struct ID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
    ID(const char* apName);
};

const char* PrepareName(char* apBuffer, unsigned int auiSize, const char* apName, const char* apExtension);

template <class TRAITS, class DB>
struct EntryDBTraits {
    struct CArgs {};
};

template <class T, class ARGS>
class Entry;

template <class ENTRY, class DB>
class RHandleType {
public:
    RHandleType& operator=(ENTRY* apEntry);
    ENTRY* pEntry;
};

template <class DBTRAITS>
class EntryDB;

template <class TRAITS>
struct EntryDBBase {
};

}

namespace BShkbHkxDB {

struct DBTraits {
    class ArgsType {
    public:
        uint64_t uiData[2];
    };
};

typedef BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> > Traits;
typedef BSResource::Entry<BSAnimationDBData*, Traits::CArgs> EntryType;
typedef BSResource::EntryDB<DBTraits> DBType;
typedef BSResource::RHandleType<EntryType, DBType> HandleType;

}

namespace BSResource {

template <>
struct EntryDBBase<BShkbHkxDB::Traits> {
    friend class EntryDB<BShkbHkxDB::DBTraits>;
private:
    ErrorCode Demand(const char* apName, const ID& arID, BShkbHkxDB::HandleType& arResult, bool abAllowSearch, const BShkbHkxDB::DBTraits::ArgsType& arArgs);
    uint8_t pad[0x10];
};

template <>
class EntryDB<BShkbHkxDB::DBTraits> {
public:
    ErrorCode Demand(const char* apName, BShkbHkxDB::HandleType& arResult, bool abAllowSearch, const BShkbHkxDB::DBTraits::ArgsType& arArgs);
    ErrorCode DemandPrepared(const char* apName, const ID& arID, BShkbHkxDB::HandleType& arResult, bool abAllowSearch, const BShkbHkxDB::DBTraits::ArgsType& arArgs)
    {
        return Base.Demand(apName, arID, arResult, abAllowSearch, arArgs);
    }

    uint8_t pad[0x100];
    EntryDBBase<BShkbHkxDB::Traits> Base;   // 100
};

}

extern const char* sHkxDBNameContextPrefixS_uValue_str;
extern BShkbHkxDB::DBType* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

namespace BShkbHkxDB {

struct NameContext {
    char buffer[0x104];
    const char* pName;
};

// src: PC_PDB_2019 0x1414a6d10
BSResource::ErrorCode Demand(char const* apNameText, HandleType& arResult, bool abAllowSearch, DBTraits::ArgsType const& arArgs)
{
     MemoryContextScope scope(0x73);
    BSResource::ErrorCode result = BSResource::kNotFound;
    if (apNameText && *apNameText) {
        NameContext ctx;
        const char* pName = ctx.pName = BSResource::PrepareName(ctx.buffer, 0x104, apNameText, sHkxDBNameContextPrefixS_uValue_str);
        DBType* pDB = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
        result = pDB->DemandPrepared(pName, BSResource::ID(pName), arResult, abAllowSearch, arArgs);
        if (result == BSResource::kNotFound)
            result = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->Demand(apNameText, arResult, abAllowSearch, arArgs);
        if (result != BSResource::kSuccess)
            arResult = 0;
    }
    return result;

}

}
}   // namespace ns_BShkbHkxDB_Demand_char

// @f4 0x1414a6e40  bsanimation/BShkbHkxDB.cpp:647
namespace ns_BShkbHkxDB_Demand_ID {
class BSAnimationDBData;
namespace BShkbHkxDB
{
    struct DBTraits
    {
        // src: PC_PDB_2019 (BShkbHkxDB::DBTraits::ArgsType, 16 bytes)
        class ArgsType
        {
        public:
            bool* pLoadedToken;
            BSFixedString DBDataType;
        };
    };
}

namespace BSResource
{
    // Result of a resource request. // src: PC_PDB_2019 (enum name); the values are reasoned from the callers.
    enum ErrorCode
    {
        RC_OK = 0,
        RC_INVALID_ID = 1,
        RC_FAILED = 6
    };

    // A file name and extension, as two 32-bit keys. // src: PC_PDB_2019 (BSResource::FileID)
    struct FileID
    {
        unsigned int uiFile;
        unsigned int uiExt;
    };

    // A file and its directory. // src: PC_PDB_2019 (BSResource::ID, 12 bytes)
    struct ID : public FileID
    {
        unsigned int uiDir;
    };

    struct EntryBase
    {
    };

    template <class T_DBTraits, class T_EntryDB>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    template <class T, class T_CArgs>
    class Entry : public EntryBase
    {
    };

    template <class T_DBTraits>
    class EntryDB;

    typedef Entry<BSAnimationDBData*, EntryDBTraits<BShkbHkxDB::DBTraits, EntryDB<BShkbHkxDB::DBTraits> >::CArgs> HkxEntry;

    template <class T_Entry, class T_EntryDB>
    class RHandleType
    {
    public:
        RHandleType& operator=(T_Entry* apEntry);

        T_Entry* pEntry;
    };

    typedef RHandleType<HkxEntry, EntryDB<BShkbHkxDB::DBTraits> > HkxHandle;
}

namespace BShkbHkxDB
{
    BSResource::ErrorCode Demand(const BSResource::ID& arID, BSResource::HkxHandle& arResult, bool abAllowSearch,
        const DBTraits::ArgsType& arArgs);
}

namespace BSResource
{
    template <class T_Traits>
    struct EntryDBBase
    {
    private:
        friend ErrorCode BShkbHkxDB::Demand(const ID&, HkxHandle&, bool, const BShkbHkxDB::DBTraits::ArgsType&);
        ErrorCode Demand(const char* apName, const ID& arID, HkxHandle& arResult, bool abAllowSearch,
            const BShkbHkxDB::DBTraits::ArgsType& arArgs);
    };

    class IEntryDB
    {
    public:
        uint8_t pad0[0x100];
    };

    template <class T_DBTraits>
    class EntryDB : public IEntryDB, public EntryDBBase<EntryDBTraits<T_DBTraits, EntryDB<T_DBTraits> > >
    {
    public:
        static EntryDB* QInstance();
    };
}

// BSResource::EntryDB<BShkbHkxDB::DBTraits>::pinstanceS
extern BSResource::EntryDB<BShkbHkxDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

namespace BSResource
{
    template <class T_DBTraits>
    EntryDB<T_DBTraits>* EntryDB<T_DBTraits>::QInstance()
    {
        return BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    }
}

// The thread's current memory context (the TLS slot AutoMemContext switches).
extern __declspec(thread) int etMemContextS;

enum MEM_CONTEXT
{
    MC_ANIMATION_DB = 115   // value from the game's code; name reasoned
};

// Switches the thread's memory context for its lifetime. // src: PC_PDB_2019 (AutoMemContext)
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

// src: PC_PDB_2019 0x1414a6e40
BSResource::ErrorCode BShkbHkxDB::Demand(const BSResource::ID& arID, BSResource::HkxHandle& arResult, bool abAllowSearch,
    const DBTraits::ArgsType& arArgs)
{
    AutoMemContext kContext(MC_ANIMATION_DB, true, 0, 0);
    BSResource::ErrorCode eResult = BSResource::RC_INVALID_ID;
    if (!((((unsigned __int64)arID.uiExt << 32) | arID.uiFile) == 0 && arID.uiDir == 0))
    {
        eResult = BSResource::EntryDB<DBTraits>::QInstance()->Demand(0, arID, arResult, abAllowSearch, arArgs);
        if (eResult != BSResource::RC_OK)
            arResult = 0;
    }
    return eResult;
}
}   // namespace ns_BShkbHkxDB_Demand_ID

// @f4 0x1414a6fa0  bsanimation/BShkbHkxDB.cpp:676
namespace ns_BShkbHkxDB_QueuedHandles_dtor {

namespace BSResource
{
class IEntryDB
{
public:
    class PostFlushNotify
    {
    public:
        virtual ~PostFlushNotify();
    };
};
}

struct HandleArrayAllocator
{
    uint8_t pad00[0x38];
};

extern void BSTArrayBase_dtor(BSTArrayBase& arBase);

struct HandleArray
{
    uint8_t pad00[0x38];
    BSTArrayBase base;

    void BSTArray_Clear_BShkbHkxDB_48(bool abFree);

    ~HandleArray()
    {
        BSTArray_Clear_BShkbHkxDB_48(true);
        BSTArrayBase_dtor(base);
    }
};

namespace BShkbHkxDB
{

class QueuedHandles
    : public QueuedFile
    , public BSResource::IEntryDB::PostFlushNotify
{
public:
    uint8_t pad68[0x20];
    HandleArray Handles;

    virtual ~QueuedHandles();
};

// src: PC_PDB_2019 0x1414a6fa0
QueuedHandles::~QueuedHandles()
{
}

}
}   // namespace ns_BShkbHkxDB_QueuedHandles_dtor

// @f4 0x1414a73b0  bsanimation/BShkbHkxDB.cpp:731
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BShkbHkxDB_QueuedHandles_AddRequest_char {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
void *BSResource_DAP_Allocate(unsigned);
void BSResource_DAP_Deallocate(void *);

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
  ID() {}
  ID(const char *name);
};
class Stream;
struct StreamPtr {
  Stream *pPtr;
};
namespace SDirectory2 {
class Cursor;
bool BSResource_SDirectory2_Retrieve_Stream(Cursor &, StreamPtr &);
} // namespace SDirectory2
struct EntryBase;
void BSResource_EntryBase_ctor_BSResourceEntryDB(EntryBase *, const ID &);
struct EntryBase {
  explicit EntryBase(const ID &arID) { BSResource_EntryBase_ctor_BSResourceEntryDB(this, arID); }

  ID NameID;
  BSTAtomicValue<volatile unsigned> Ctrl;
  StreamPtr pStream;
};

template <class Storage, class Args> struct Entry : EntryBase {
  Entry *pNext;
  Storage Data;
  unsigned UserFlags;
  Entry(const ID &arID) : EntryBase(arID), pNext(0), Data(), UserFlags(0) {}
  static void *operator new(size_t size) {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
};
struct DAP {};
template <class S, class A, class Policy, unsigned Count> struct EntryCacheTraits {
  typedef Entry<S, A> ResourceEntry;
};
template <class T> struct EntryDB;
template <class D, class T> struct EntryDBTraits {
  struct CArgs {
    typename D::ArgsType UserArgs;
    BSFixedString NameText;
  };
};
template <class Traits> struct REntryCache {
  typedef typename Traits::ResourceEntry ResourceEntry;
  __declspec(align(128)) BSTAtomicValue<volatile unsigned> Ctrl;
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
  static void insert(ResourceEntry **slots, unsigned count, ResourceEntry *entry) {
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
};
} // namespace BSResource
namespace BShkbHkxDB {
struct DBTraits {
  struct ArgsType {
    bool *pLoadedToken;
    BSFixedString DBDataType;
    ArgsType(const BSFixedString &kind) : pLoadedToken(0), DBDataType(kind) {
      if (pLoadedToken)
        *pLoadedToken = false;
    }
  };
};
} // namespace BShkbHkxDB
namespace BSResource {
typedef EntryCacheTraits<BSAnimationDBData *,
                         EntryDBTraits<BShkbHkxDB::DBTraits, EntryDB<BShkbHkxDB::DBTraits>>::CArgs,
                         DAP, 64>
    Traits;
typedef Traits::ResourceEntry ResourceEntry;
typedef REntryCache<Traits> Cache;
// Our name for the callback that captures the reader by reference.
template <class E> struct CursorInitializer {
  SDirectory2::Cursor *&cursor;
  explicit CursorInitializer(SDirectory2::Cursor *&source) : cursor(source) {}
  void operator()(E &entry) const { SDirectory2::BSResource_SDirectory2_Retrieve_Stream(*cursor, entry.pStream); }
};
extern ResourceEntry BSResource_REntryCache_deadbeef_BSAnimationDBData;
ResourceEntry **BSResource_REntryCache_Search_BSAnimationDBData(Cache *, const ID &, ResourceEntry *);
ResourceEntry *BSResource_REntryCache_Create_BSAnimationDBData(Cache *, const ID &);
void BSResource_REntryCache_RemoveTombstones_BSAnimationDBData(Cache *);
enum ErrorCode { Success, NotFound, Busy = 6 };
using SDirectory2::Cursor;
} // namespace BSResource
using namespace BSResource;

// Q14: Keep Acquire visible so its reader capture can expire before the next request.
// @f4-second-body 0x1414a8100
ResourceEntry *BSResource_REntryCache_Acquire_lambda_4bc9d576(Cache *cache, const ID &arID,
                             const CursorInitializer<ResourceEntry> &arFunctor) {
  ResourceEntry *result = 0;
  BSSafeSleep spins;
  do {
    cache->AcquireReadCtrl(spins);
    ResourceEntry **slot = BSResource_REntryCache_Search_BSAnimationDBData(cache, arID, &BSResource_REntryCache_deadbeef_BSAnimationDBData);
    ResourceEntry *old = 0;
    unsigned reused = 0;
    if (slot) {
      old = *slot;
      reused = old == &BSResource_REntryCache_deadbeef_BSAnimationDBData;
    }
    if (!reused && old) {
      old->Ctrl.increment();
      result = old;
      _mm_mfence();
      cache->Ctrl.decrement();
    } else if (slot && cache->Active + 1 < cache->MaxActive) {
      if (!cache->TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      result = BSResource_REntryCache_Create_BSAnimationDBData(cache, arID);
      arFunctor(*result);
      if (cache->TableSize > 32 && cache->TombstoneCount > cache->TableSize / 2) {
        BSResource_REntryCache_RemoveTombstones_BSAnimationDBData(cache);
        cache->insert(cache->ppTable, cache->TableSize, result);
      } else {
        *slot = result;
        cache->TombstoneCount -= reused;
      }
      ++cache->Active;
      ++cache->Misses;
      cache->Ctrl.releaseWriter(0);
    } else {
      if (!cache->TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      const unsigned oldSize = cache->TableSize;
      const unsigned count = oldSize << 1;
      ResourceEntry **slots =
          static_cast<ResourceEntry **>(BSResource_DAP_Allocate(count * unsigned(sizeof(ResourceEntry *))));
      memset(slots, 0, size_t(count) * sizeof(*slots));
      for (unsigned i = 0; i < cache->TableSize; ++i) {
        ResourceEntry *const &old = cache->ppTable[i];
        if (old && old != &BSResource_REntryCache_deadbeef_BSAnimationDBData)
          cache->insert(slots, count, old);
      }
      result = new ResourceEntry(arID);
      arFunctor(*result);
      cache->insert(slots, count, result);
      BSResource_DAP_Deallocate(cache->ppTable);
      cache->TableSize = count;
      cache->ppTable = slots;
      cache->TombstoneCount = 0;
      unsigned limit = count * 2 / 3;
      cache->MaxActive = limit < 16 ? 16 : limit;
      ++cache->Active;
      ++cache->Misses;
      cache->Ctrl.releaseWriter(0);
    }
  } while (!result);
  return result;
}

namespace BSResource {
template <class T> struct EntryQueue {
  BSNonReentrantSpinLock Lock;
  T *pHead;
  T **ppTail;
};
} // namespace BSResource
// The queue index selects a 24-byte queue. Its payload is passed as an entry pointer.
extern void BSResource_EntryQueue_Push_BSAnimationDBData(EntryQueue<ResourceEntry> *, ResourceEntry *);
namespace BSResource {
template <class T, unsigned Count> struct EntryBucketQueue {
  EntryQueue<T> Buckets[Count];
  volatile unsigned uiStep;
  void Push(T *e, unsigned delay) {
    delay += uiStep;
    delay &= Count - 1;
    BSResource_EntryQueue_Push_BSAnimationDBData(&Buckets[delay], e);
  }
};
} // namespace BSResource

typedef BShkbHkxDB::DBTraits::ArgsType RequestArgs;
struct Handle;
namespace BSTLocklessQueue {
// PC_PDB_2019 puts each queue index on its own 128-byte line.
template <class T, unsigned Capacity, unsigned Mode> class PtrMultiProdCons {
  T *QueueA[Capacity];
  __declspec(align(128)) volatile unsigned uiQueueStart;
  __declspec(align(128)) volatile unsigned uiQueueFetched;
  __declspec(align(128)) volatile unsigned uiQueueEnd;
  __declspec(align(128)) volatile unsigned uiQueueAlloced;
};
template <class Queue, class T, unsigned Count, unsigned Mode> class ObjQueueBase {
  T ObjectA[Count];
  Queue Queued;
  Queue Free;
};
template <class T, unsigned Count, unsigned Mode>
class ObjMultiProdCons
    : public ObjQueueBase<PtrMultiProdCons<T, Count * 2, Mode>, T, Count, Mode> {};
} // namespace BSTLocklessQueue
namespace BSResource {
class Location;
class IEntryDB {
public:
  class PostFlushNotify {
  public:
    virtual ~PostFlushNotify();
    unsigned State;
    PostFlushNotify *pNext;
  };
  virtual ~IEntryDB();
  EntryBucketQueue<PostFlushNotify, 8> PostFlushNotifyQueue;
};
struct EntryDBBaseUtil {
  Location *pRootLocation;
  unsigned ResourcePriorityBase;
  bool bAllowDeadLoadSkipping;
};
// StreamerTraits<...,1024>::StreamRequest and Streamer<...,1024> for this database.
struct StreamRequest {
  __declspec(align(64)) unsigned __int64 KeyHigh;
  unsigned __int64 KeyLow;
  StreamRequest *pLeft, *pRight, **ppRoot;
  unsigned __int64 ParentAndBlack;
  StreamRequest **ppTableSlot;
  ResourceEntry *pEntry;
};
struct Streamer {
  StreamRequest *pTableA[2048];
  BSTLocklessQueue::ObjMultiProdCons<StreamRequest, 1024, 0> Queue;
  EntryDBTraits<BShkbHkxDB::DBTraits, EntryDB<BShkbHkxDB::DBTraits>>::CArgs CArgsA[1024];
  BSNonReentrantSpinLock SchedProtect;
  StreamRequest RescheduleSearchRequest;
  BSTAtomicValue<unsigned> IDGen;
  StreamRequest *pRoot, *pLowest, *pTombstone;
  unsigned TableActive;
};
} // namespace BSResource
// AnimationDB is our name for EntryDB<BShkbHkxDB::DBTraits>.
struct EntryDBBase : EntryDBBaseUtil, BShkbHkxDB::DBTraits {
  // Q14: Inline both request stages and forward the temporary ID by reference.
  template <bool initial>
  __forceinline ErrorCode request(const char *, const RequestArgs &, Handle &, unsigned, bool);
  template <bool initial>
  __forceinline ErrorCode requestID(const char *, const RequestArgs &, Handle &, unsigned, bool,
                                    const ID &);
  Cache ECache;
  Streamer EStreamer;
  EntryBucketQueue<ResourceEntry, 32> ReleaseQueue;
};
struct AnimationDB : IEntryDB, EntryDBBase {};
static_assert(sizeof(Cache) == 0x80, "REntryCache size");
static_assert(sizeof(StreamRequest) == 0x40, "StreamRequest size");
static_assert(offsetof(Streamer, Queue) == 0x4000, "Queue offset");
static_assert(offsetof(Streamer, CArgsA) == 0x1c400, "CArgsA offset");
static_assert(offsetof(Streamer, RescheduleSearchRequest) == 0x22440, "search request offset");
static_assert(offsetof(Streamer, TableActive) == 0x224a0, "TableActive offset");
static_assert(sizeof(Streamer) == 0x22500, "Streamer size");
static_assert(sizeof(IEntryDB) == 0xd0, "IEntryDB size");
static_assert(offsetof(EntryDBBase, ECache) == 0x80, "ECache offset");
static_assert(offsetof(EntryDBBase, EStreamer) == 0x100, "EStreamer offset");
static_assert(offsetof(EntryDBBase, ReleaseQueue) == 0x22600, "ReleaseQueue offset");
static_assert(sizeof(EntryDBBase) == 0x22980, "EntryDBBase size");
static_assert(offsetof(AnimationDB, ECache) == 0x180, "EntryDBBase follows IEntryDB at 0x100");
extern AnimationDB *BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryBase *);
struct Handle {
  ResourceEntry *entry;
  Handle() : entry(0) {}
  Handle(Handle &&other) : entry(other.entry) { other.entry = 0; }
  static void Release(ResourceEntry *entry) {
    if (entry) {
      AnimationDB *db = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
      if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry))
        db->ReleaseQueue.Push(entry, 31);
    }
  }
  ~Handle() { Release(entry); }
  void reset(ResourceEntry *value) {
    if (value != entry) {
      ResourceEntry *old = entry;
      entry = value;
      Release(old);
    }
  }
};
struct HandleEntry {
  Handle handle;
  BSFixedString Name;
  unsigned NextBusy;
  HandleEntry(Handle &&h, BSFixedString &&n)
      : handle(static_cast<Handle &&>(h)), Name(static_cast<BSFixedString &&>(n)), NextBusy(~0u) {}
};

struct HandleArray {
  // The allocator stores the local-buffer flag in the high bit of capacity.
  struct Storage {
    unsigned capacity;
    union {
      char local[48];
      HandleEntry *heap;
    } storage;
  };
  union {
    BSTSmallArrayHeapAllocator<48> allocator;
    Storage buffer;
  };
  BSTArrayBase count;
  HandleEntry *data() {
    return buffer.capacity & 0x80000000 ? reinterpret_cast<HandleEntry *>(buffer.storage.local)
                                        : buffer.storage.heap;
  }
};
// The reader owns one cursor pointer and releases it on both lookup exits.
extern void BSResource_SDirectory2_HandlePolicy_ReleaseReader(Cursor *);
struct Reader {
  Cursor *cursor;
  ~Reader() { BSResource_SDirectory2_HandlePolicy_ReleaseReader(cursor); }
};
extern Reader BSResource_SDirectory2_GetReader();
extern bool BSResource_SDirectory2_Exists(Cursor &, const ID &);
enum RequestAction { NoAction, Load };
// Both calls use the adjusted database base. The action is a four-byte output.
extern ErrorCode BSResource_EntryDBBaseUtil_RequestEntryAction(const EntryDBBase *, EntryBase *, RequestAction &, unsigned);
extern ErrorCode BSResource_EntryDBBase_QueueToStreamer_BShkbHkxDB(EntryDBBase *, const char *, ResourceEntry *, unsigned,
                               const RequestArgs &);
extern const char *sHkxDBNameContextPrefixS_uValue_str;
extern const char *BSResource_PrepareName(char *, unsigned, const char *, const char *);
// The array takes a moved handle and name, followed by a busy-list link.
extern unsigned BSTArray_Add_BShkbHkxDB_48(HandleArray *, HandleEntry &&);
extern void (*BSResource_IEntryDB_QRequestQueuedCB_instance)();

// Both cache paths return an entry. Only the search path passes the no-op callback.
extern ResourceEntry *BSResource_REntryCache_Acquire_BSAnimationDBData_BShkbHkxDB(Cache *, const ID &, void (&)(const ResourceEntry &));
extern ResourceEntry *BSResource_REntryCache_AcquireIfExist_BSAnimationDBData(Cache *, const ID &);
extern void BSResource_REntryCache_NoOpFunctor_BSAnimationDBData(const ResourceEntry &);
extern __declspec(thread) unsigned etMemContextS;
class MemoryContext {
  unsigned previous;

public:
  MemoryContext() : previous(etMemContextS) { etMemContextS = 0x73; }
  ~MemoryContext() { etMemContextS = previous; }
};
template <bool initial>
__forceinline ErrorCode EntryDBBase::request(const char *name, const RequestArgs &args, Handle &h,
                                             unsigned priority, bool search) {
  return requestID<initial>(name, args, h, priority, search, ID(name));
}
template <bool initial>
__forceinline ErrorCode EntryDBBase::requestID(const char *name, const RequestArgs &arArgs,
                                               Handle &h, unsigned requestPriority,
                                               bool allowSearch, const ID &aID) {
  ErrorCode result = NotFound;
  ResourceEntry *e;
  if (allowSearch)
    e = BSResource_REntryCache_Acquire_BSAnimationDBData_BShkbHkxDB(&ECache, aID, BSResource_REntryCache_NoOpFunctor_BSAnimationDBData);
  else if (!(e = BSResource_REntryCache_AcquireIfExist_BSAnimationDBData(&ECache, aID))) {
    Reader reader = BSResource_SDirectory2_GetReader();
    if (BSResource_SDirectory2_Exists(*reader.cursor, aID))
      e = BSResource_REntryCache_Acquire_lambda_4bc9d576(&ECache, aID, CursorInitializer<ResourceEntry>(reader.cursor));
  }
  if (e) {
    if (h.entry == e)
      h.reset(0);
    RequestAction action = NoAction;
    result = BSResource_EntryDBBaseUtil_RequestEntryAction(this, e, action, requestPriority);
    // Q14: Adopt directly into the empty handle. Only the retry may replace a live entry.
    if (initial)
      h.entry = e;
    else
      h.reset(e);
    if (action == Load)
      result = BSResource_EntryDBBase_QueueToStreamer_BShkbHkxDB(this, name, e, requestPriority, arArgs);
    if (result == Busy)
      BSResource_IEntryDB_QRequestQueuedCB_instance();
  }
  return result;
}
enum BS_TASK_STATE : int;
enum MEM_CONTEXT : int;
enum IO_TASK_PRIORITY : int;
class IOTask {
public:
  virtual ~IOTask();
  unsigned __int64 iKey; // The task priority is the top byte.
  IOTask *pLeft, *pRight, **ppRoot;
  unsigned __int64 uiParentAndBlack;
  volatile int iRefCount;
  BS_TASK_STATE eState;
  const bool bPausable;
};
class QueuedFile : public IOTask {
public:
  MEM_CONTEXT eContext;
  NiPointer<QueuedFile> spParent;
  QueuedChildren *pChildren;
  volatile unsigned uiState;
};
class BSQueuedResourceCollectionBase : public QueuedFile, public IEntryDB::PostFlushNotify {
public:
  unsigned uiBusyCount;
  IO_TASK_PRIORITY ePreviousPriority;
  bool bWarnOnError;
};
template <class DB, unsigned Count>
class BSQueuedResourceCollection : public BSQueuedResourceCollectionBase {
public:
  HandleArray HandlesA;
  unsigned BusyList;
};
typedef BSQueuedResourceCollection<EntryDB<BShkbHkxDB::DBTraits>, 2> HandleCollection;
static_assert(offsetof(IOTask, iKey) == 8, "iKey offset");
static_assert(sizeof(IOTask) == 0x40, "IOTask size");
static_assert(sizeof(QueuedFile) == 0x60, "QueuedFile size");
static_assert(offsetof(BSQueuedResourceCollectionBase, uiBusyCount) == 0x78, "uiBusyCount offset");
static_assert(offsetof(HandleCollection, HandlesA) == 0x88, "HandlesA offset");
static_assert(offsetof(HandleCollection, BusyList) == 0xc8, "BusyList offset");
namespace BShkbHkxDB {
class QueuedHandles : public HandleCollection {
  void *pArg;
  void (*pCallback)();
  // Q14: Inline both add paths with a separate moved entry and name for each.
  __forceinline unsigned addHandle(Handle &h, BSFixedString &&name) {
    return BSTArray_Add_BShkbHkxDB_48(
        &HandlesA, HandleEntry(static_cast<Handle &&>(h), static_cast<BSFixedString &&>(name)));
  }
  __forceinline void addReady(Handle &h, BSFixedString &&name) {
    if (h.entry)
      addHandle(h, static_cast<BSFixedString &&>(name));
  }
  __forceinline void addBusy(Handle &h, BSFixedString &&name) {
    if (h.entry) {
      unsigned index = addHandle(h, static_cast<BSFixedString &&>(name));
      ++uiBusyCount;
      HandlesA.data()[index].NextBusy = BusyList;
      BusyList = index;
    }
  }

  // Q14: One inline scope for both lookups keeps the first action live across the retry.
  __forceinline bool enqueue(const char *apNameText, bool abAllowSearch, const RequestArgs &args,
                             Handle &h) {
    // Q14: Share one return across the two successful cases and the failure path.
    bool accepted = true;
    unsigned requestPriority = unsigned(iKey >> 56);
    ErrorCode result = NotFound;
    if (apNameText && *apNameText) {
      // Our name for the prepared path and its backing buffer.
      struct NameContext {
        char buffer[260];
        const char *name;
      } ctx;
      ctx.name = BSResource_PrepareName(ctx.buffer, sizeof(ctx.buffer), apNameText, sHkxDBNameContextPrefixS_uValue_str);
      result = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->request<true>(ctx.name, args, h, requestPriority, abAllowSearch);
      if (result == NotFound)
        result = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->request<false>(apNameText, args, h, requestPriority, abAllowSearch);
    }
    if (result != Success && result != Busy)
      h.reset(0);
    // Q14: Dispatch success before busy and construct each name at the call site.
    switch (result) {
    case Success:
      addReady(h, BSFixedString(apNameText));
      break;
    case Busy:
      addBusy(h, BSFixedString(apNameText));
      break;
    default:
      accepted = false;
    }
    return accepted;
  }

public:
  bool AddRequest(const char *apNameText, bool abAllowSearch, const BSFixedString &arDBDataType);
};

static_assert(sizeof(QueuedHandles) == 0xe0, "QueuedHandles size");

// src: PC_PDB_2019 0x1414a73b0
bool QueuedHandles::AddRequest(const char *apNameText, bool abAllowSearch,
                               const BSFixedString &arDBDataType) {
  MemoryContext context;
  Handle h;
  RequestArgs args(arDBDataType);
  return enqueue(apNameText, abAllowSearch, args, h);
}
} // namespace BShkbHkxDB
}   // namespace ns_BShkbHkxDB_QueuedHandles_AddRequest_char
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x1414aa3b0  bsresource/BSResourceEntryDB.h:1388
namespace ns_BSResource_EntryDB_BShkbHkxDB_DBTraits_dtor {
// Vtable of the BShkbHkxDB entry database.  src: RTTI (class key)
extern "C" char BSResource_EntryDB_BShkbHkxDB_DBTraits_vftable[];

// Global database lock word.  src: reasoned name
extern "C" uint64_t BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

// Base constructor of the database body.  src: reasoned name
void BSResource_EntryDBBase_EmptyLoadQueue_BShkbHkxDB(void* body);

// Destroys one bucket of the fixed entry table.  src: reasoned name
void BSResource_EntryBucketQueue_Process_lambda_f56b1bd9(void* bucket, void** context);

// Destroys the resource collection at +0x80.  src: reasoned name
void BSResource_REntryCache_Clear_BSAnimationDBData(void* collection);

// Releases the handle stored at +0x88.  src: reasoned name
void BSResource_DAP_Deallocate(void* handle);

// Base class of the database; its destructor is the remaining teardown.  src: reasoned name
class _BSResource_IEntryDB_dtor {
public:
    ~_BSResource_IEntryDB_dtor() throw();
};


// One entry of the fixed chunk table: two fixed strings and a link.  src: reasoned name
struct ChunkEntry {
    BSFixedString name;     // +0
    BSFixedString path;     // +8
    void* link;             // +0x10
};

// Database object torn down here.  src: reasoned name
class HkxDatabase : public _BSResource_IEntryDB_dtor {
public:
    ~HkxDatabase();

    void** vtable;          // +0
    char pad008[0xf8];
    char body[1];           // +0x100
};

// Destroys the BShkbHkxDB entry database.  src: reasoned name
HkxDatabase::~HkxDatabase()
{
    char* data = (char*)this + 0x100;
    vtable = (void**)BSResource_EntryDB_BShkbHkxDB_DBTraits_vftable;
    BSResource_EntryDBBase_EmptyLoadQueue_BShkbHkxDB(data);

    void* context = data;
    uint64_t buckets = 0x20;
    do {
        BSResource_EntryBucketQueue_Process_lambda_f56b1bd9(data + 0x22600, &context);
    } while (--buckets);

    BSTSingletonSDMBase_pinstanceS_BShkbHkxDB = buckets;

    ChunkEntry* entry = (ChunkEntry*)(data + 0x22508);
    int32_t remaining = 0x3ff;
    do {
        --entry;
        entry->~ChunkEntry();
    } while (--remaining >= 0);

    BSResource_REntryCache_Clear_BSAnimationDBData(data + 0x80);
    BSResource_DAP_Deallocate(*(void**)(data + 0x88));
}
}   // namespace ns_BSResource_EntryDB_BShkbHkxDB_DBTraits_dtor

// @f4 0x1414ab500  bsmain/BSQueuedResourceCollection.h:150
namespace ns_BSQueuedResourceCollection_BSResource_EntryDB_BShkbHkxDB_DBTraits_2_Add {


namespace BShkbHkxDB
{
    struct DBTraits;
}

namespace BSResource
{
    // Common base of the entries a resource database hands out. // src: PC_PDB_2019
    struct EntryBase
    {
    };

    // Helpers shared by every resource database. // src: PC_PDB_2019
    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    // Per-database traits; CArgs carries the request arguments into the entry. // src: PC_PDB_2019
    template <class T_DBTraits, class T_EntryDB>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    // One loaded resource of type T. // src: PC_PDB_2019
    template <class T, class T_CArgs>
    class Entry : public EntryBase
    {
    };

    // A locked queue of entries. // src: PC_PDB_2019
    template <class T_Entry>
    class EntryQueue
    {
    public:
        void Push(T_Entry* apEntry);

        // Field names reasoned: a lock word, then the head and the tail link of the list.
        uint32_t uiLock;
        T_Entry* pHead;
        T_Entry** ppTail;
    };

    // N rotating queues; an entry pushed with offset k lands k buckets after the current one.
    // src: PC_PDB_2019 (EntryBucketQueue<T,N>::Push)
    template <class T_Entry, uint32_t N>
    class EntryBucketQueue
    {
    public:
        void Push(T_Entry* apEntry, uint32_t auiOffset)
        {
            uint32_t uiBucket = auiOffset;
            uiBucket += uiCurrentBucket;
            Buckets[uiBucket % N].Push(apEntry);
        }

        EntryQueue<T_Entry> Buckets[N];
        volatile uint32_t uiCurrentBucket;
    };

    template <class T_DBTraits>
    class EntryDB;

    template <class T_Entry, class T_EntryDB>
    class RHandleType;

    typedef Entry<BSAnimationDBData*, EntryDBTraits<BShkbHkxDB::DBTraits, EntryDB<BShkbHkxDB::DBTraits> >::CArgs> HkxEntry;

    // State shared by the databases of one entry type. // src: PC_PDB_2019
    template <class T_Traits>
    struct EntryDBBase : public EntryDBBaseUtil
    {
        // An entry whose last handle went away waits a full turn of the release queue.
        void Release(HkxEntry* apEntry)
        {
            if (ReleaseEntryAction(apEntry))
            {
                ReleaseQueue.Push(apEntry, 31);
            }
        }

        uint8_t pad0[0x22600];
        EntryBucketQueue<HkxEntry, 32> ReleaseQueue;
    };

    // src: RTTI (the first base of EntryDB)
    class IEntryDB
    {
    public:
        uint8_t pad0[0x100];
    };

    // A resource database. // src: PC_PDB_2019
    template <class T_DBTraits>
    class EntryDB : public IEntryDB, public EntryDBBase<EntryDBTraits<T_DBTraits, EntryDB<T_DBTraits> > >
    {
    public:
        typedef RHandleType<HkxEntry, EntryDB> HandleType;

        static EntryDB* QInstance();
    };
}

// BSResource::EntryDB<BShkbHkxDB::DBTraits>::pinstanceS
extern BSResource::EntryDB<BShkbHkxDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

namespace BSResource
{
    template <class T_DBTraits>
    EntryDB<T_DBTraits>* EntryDB<T_DBTraits>::QInstance()
    {
        return BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    }

    // Handle that keeps an entry of a resource database alive. // src: PC_PDB_2019
    template <class T_Entry, class T_EntryDB>
    class RHandleType
    {
    public:
        RHandleType(RHandleType&& amOther) : pEntry(amOther.pEntry) { amOther.pEntry = 0; }
        ~RHandleType()
        {
            Release(pEntry);
        }

        T_Entry* pEntry;

    private:
        static void Release(T_Entry* apEntry)
        {
            if (apEntry)
            {
                T_EntryDB::QInstance()->Release(apEntry);
            }
        }
    };
}

// The small-buffer allocator: a 31-bit capacity, a flag for the in-place buffer, then the buffer.  src: PC_PDB_2019 (names)
class BSTSmallArrayHeapAllocatorCore {
public:
    void* QBuffer() { if (uiUsingInternalBuffer) return &pBuffer; return pBuffer; }

    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    void* pBuffer;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }

    union {
        BSTSmallArrayHeapAllocatorCore Core;
        char cStorage[N + sizeof(uint64_t)];
    } ExtendedBuffer;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int Add(T&& amItem);
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::QBuffer())[auiIndex]; }
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// src: RTTI (QueuedFile, IEntryDB::PostFlushNotify bases)
class BSQueuedResourceCollectionBase
{
public:
    uint8_t pad0[0x78];
    uint32_t uiBusyCount;   // name reasoned
    uint8_t pad7C[0xC];
};

// src: PC_PDB_2019 (layout: HandlesA 0x88, BusyList 0xC8)
template <class T_EntryDB, unsigned int N>
class BSQueuedResourceCollection : public BSQueuedResourceCollectionBase
{
public:
    typedef typename T_EntryDB::HandleType HandleType;

    struct HandleEntry
    {
        HandleEntry(HandleType&& amHandle, BSFixedString&& amName)
            : Handle(static_cast<HandleType&&>(amHandle)), Name(static_cast<BSFixedString&&>(amName)), uiNextBusy((unsigned int)-1)
        {
        }

        HandleType Handle;
        BSFixedString Name;
        unsigned int uiNextBusy;
    };

    void Add(HandleType&& amHandle, bool abBusy, BSFixedString&& amName);

    BSTSmallArray<HandleEntry, N> HandlesA;
    unsigned int BusyList;
};

// src: PC_PDB_2019 0x1414ab500
template <class T_EntryDB, unsigned int N>
void BSQueuedResourceCollection<T_EntryDB, N>::Add(HandleType&& amHandle, bool abBusy, BSFixedString&& amName)
{
    if (amHandle.pEntry)
    {
        unsigned int uiIndex = HandlesA.Add(HandleEntry(static_cast<HandleType&&>(amHandle), static_cast<BSFixedString&&>(amName)));
        if (abBusy)
        {
            ++uiBusyCount;
            HandlesA[uiIndex].uiNextBusy = BusyList;
            BusyList = uiIndex;
        }
    }
}

typedef BSQueuedResourceCollection<BSResource::EntryDB<BShkbHkxDB::DBTraits>, 2> HkxCollection;
template void HkxCollection::Add(HkxCollection::HandleType&&, bool, BSFixedString&&);
}   // namespace ns_BSQueuedResourceCollection_BSResource_EntryDB_BShkbHkxDB_DBTraits_2_Add

// @f4 0x1414ac3b0  bsresource/BSResourceEntryDB.h:976
namespace ns_BSResource_EntryDBBase_EmptyLoadQueue_BShkbHkxDB {


namespace BShkbHkxDB {
  struct DBTraits {};
}

extern "C" BSFixedString hkxDBDataName;

namespace BSResource {
  struct EntryBase;

  template <class D> class EntryDB;

  template <class D, class DB> struct EntryDBTraits;

  template <class T, class A> class Entry {
  public:
    typedef A ArgsType;
  };

  class EntryDBBaseUtil {
  public:
    enum TryFailAction { TFA_NONE, TFA_REQUEUE };
    static TryFailAction TryFailEntryAction(EntryBase* apEntry);
  };

  template <class T> class EntryQueue {
  public:
    void* pHead;
    void* pTail;
    uint32_t uiCount;
    void Push(T* apEntry);
  };

  template <class T, uint32_t N> class EntryBucketQueue {
  public:
    EntryQueue<T> Buckets[N];
    uint32_t uiStep;

    // Puts the entry in the bucket before the current step.
    void Push(T* apEntry) {
      const uint32_t& ruiPrev = uiStep + (N - 1);
      Buckets[ruiPrev & (N - 1)].Push(apEntry);
    }
  };

  template <class T, class DB> class RHandleType {
  public:
    typedef T EntryType;
    T* pEntry;
  };

  template <class H, int N> class Streamer {
  public:
    uint8_t unk000[0x22500];
    typename H::EntryType* PopBestRequest(typename H::EntryType::ArgsType& arArgs);
  };

  template <class Traits> class EntryDBBase;

  template <> struct EntryDBTraits<BShkbHkxDB::DBTraits, EntryDB<BShkbHkxDB::DBTraits> > {
    struct CArgs {
      CArgs() : pUnk00(0), strUnk08(hkxDBDataName), strUnk10() {}
      void* pUnk00;
      BSFixedString strUnk08;
      BSFixedString strUnk10;
    };
  };
}

typedef BSResource::EntryDB<BShkbHkxDB::DBTraits> ThisDB;
typedef BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, ThisDB> ThisTraits;
typedef BSResource::Entry<BSAnimationDBData*, ThisTraits::CArgs> ThisEntry;

namespace BSResource {
  template <> class EntryDBBase<ThisTraits> : public EntryDBBaseUtil, public BShkbHkxDB::DBTraits {
  public:
    uint8_t unk1;
    uint8_t unk2;
    uint8_t unk3;
    uint32_t unk4;
    uint64_t unk8;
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
    uint8_t ECache[0x80];
    Streamer<RHandleType<ThisEntry, ThisDB>, 1024> EStreamer;
    EntryBucketQueue<ThisEntry, 32> ReleaseQueue;

  protected:
    void EmptyLoadQueue();
  };
}

// src: PC_PDB_2019 0x1414ac3b0
void BSResource::EntryDBBase<ThisTraits>::EmptyLoadQueue() {
  ThisTraits::CArgs cargs;
  ThisEntry* pEntry;
  while ((pEntry = EStreamer.PopBestRequest(cargs)) != 0) {
    if (TryFailEntryAction((EntryBase*)pEntry) == TFA_REQUEUE)
      ReleaseQueue.Push(pEntry);
  }
}
}   // namespace ns_BSResource_EntryDBBase_EmptyLoadQueue_BShkbHkxDB

// @f4 0x1414ac9b0  bsresource/bsresourcestreamer.h:598
namespace ns_BSResource_Streamer_PopBestRequest_BSAnimationDBData {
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
    uint64_t pad08;
    StreamRequest* pLeft;
    StreamRequest* pRight;
    uint64_t pad20;
    uintptr_t uParent;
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
    uint64_t f0;
    BSFixedString str1;
    BSFixedString str2;
};

} // namespace BSResource

extern bool BSResource_Streamer_ConsumeToSchedule_BSAnimationDBData(void* streamer, BSResource::StreamRequest** appDeadHead);
extern BSResource::StreamRequest* BSResource_Streamer_PruneHeadProcessed_BSAnimationDBData(void* streamer, BSResource::StreamRequest** appDeadHead);
extern void* BSFixedString_operator_assign(void* dst, const void* src);
extern void BSTIntrusiveRBTree_Remove_BSAnimationDBData(BSResource::StreamRequest* pReq);
extern void BSResource_Streamer_ReleaseRequestList_BSAnimationDBData(void* streamer, BSResource::StreamRequest*& arpDeadHead);

inline BSResource::BSFixedString& BSResource::BSFixedString::operator=(const BSResource::BSFixedString& rhs) {
    BSFixedString_operator_assign(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer {
    uint8_t pad00[0x4000];
    StreamRequest aRequests[1];
    uint8_t padMid[0x183c0];
    CArgs aArgs[1024];
    LightLock kLock;
    uint8_t padLock[0x8c];
    StreamRequest* pBestNode;
    StreamRequest* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry* PopBestRequest(CArgs* apArgs);
};

// Pops the highest-priority stream request from the streamer queue.
// src: PC_PDB_2019 0x1414ac9b0
Entry* Streamer::PopBestRequest(CArgs* arArgsResult) {
    Entry* pResult = 0;
    StreamRequest* pdead = 0;

    BSResource_Streamer_ConsumeToSchedule_BSAnimationDBData(this, &pdead);
    do {
        {
            AutoLightLock guard(kLock);
            StreamRequest* pReq = BSResource_Streamer_PruneHeadProcessed_BSAnimationDBData(this, &pdead);
            if (pReq) {
                pResult = pReq->pEntry;
                *arArgsResult = aArgs[(uint32_t)(pReq - aRequests)];
                pReq->pEntry = 0;
                if (pReq == pBestNode) {
                    StreamRequest* right = pReq->pRight;
                    StreamRequest* cur = pReq;
                    StreamRequest* next = 0;
                    if (right) {
                        next = right;
                        while (next->pLeft) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest* parent = (StreamRequest*)(cur->uParent & ~uintptr_t(1));
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = (StreamRequest*)(parent->uParent & ~uintptr_t(1));
                            }
                        }
                    }
                    pBestNode = next;
                }
                BSTIntrusiveRBTree_Remove_BSAnimationDBData(pReq);
                StreamRequest** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest* oldHead = pdead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pdead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && BSResource_Streamer_ConsumeToSchedule_BSAnimationDBData(this, &pdead));

    BSResource_Streamer_ReleaseRequestList_BSAnimationDBData(this, pdead);
    return pResult;
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_PopBestRequest_BSAnimationDBData

// @f4 0x1414acb90  bsresource/BSResourceEntryDB.h:947
namespace ns_BSResource_EntryDBBase_PopIfSameOrBetter_BShkbHkxDB {

extern BSFixedString hkxDBDataName;

struct QueryCursor
{
    void* position;        // 00
    BSFixedString filter;  // 08
    BSFixedString name;    // 10

    QueryCursor() : position(0), filter(hkxDBDataName) {}
};

struct QueryEntry;

struct QueryTable
{
    QueryEntry* BSResource_Streamer_PopRequestIfSameOrBetter_BSAnimationDBData(uint32_t id, QueryCursor* cursor);
};

struct QueryOwner
{
    uint8_t unk000[0x100];
    QueryTable table;  // 100

    bool BSResource_EntryDBBase_LoadEntryFromQueue_BShkbHkxDB(QueryEntry* entry, QueryCursor* cursor, bool flag);
    bool BSResource_EntryDBBase_PopIfSameOrBetter_BShkbHkxDB(uint32_t id, bool flag);
};

bool QueryOwner::BSResource_EntryDBBase_PopIfSameOrBetter_BShkbHkxDB(uint32_t aPriority, bool abSkipIfBusy)
{
    QueryCursor cargs;
    QueryEntry* entry = table.BSResource_Streamer_PopRequestIfSameOrBetter_BSAnimationDBData(aPriority, &cargs);
    bool found = entry != 0;
    if (found && !BSResource_EntryDBBase_LoadEntryFromQueue_BShkbHkxDB(entry, &cargs, abSkipIfBusy)) {
        entry = table.BSResource_Streamer_PopRequestIfSameOrBetter_BSAnimationDBData(aPriority, &cargs);
        while (entry) {
            if (BSResource_EntryDBBase_LoadEntryFromQueue_BShkbHkxDB(entry, &cargs, abSkipIfBusy))
                break;
            entry = table.BSResource_Streamer_PopRequestIfSameOrBetter_BSAnimationDBData(aPriority, &cargs);
        }
    }
    return found;
}
}   // namespace ns_BSResource_EntryDBBase_PopIfSameOrBetter_BShkbHkxDB

// @f4 0x1414acca0  bsresource/bsresourcestreamer.h:626
namespace ns_BSResource_Streamer_PopRequestIfSameOrBetter_BSAnimationDBData {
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
    uint64_t pad08;
    StreamRequest* pLeft;
    StreamRequest* pRight;
    uint64_t pad20;
    uintptr_t uParent;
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
    uint64_t f0;
    BSFixedString str1;
    BSFixedString str2;
};

} // namespace BSResource

extern bool BSResource_Streamer_ConsumeToSchedule_BSAnimationDBData(void* streamer, BSResource::StreamRequest** appDeadHead);
extern BSResource::StreamRequest* BSResource_Streamer_PruneHeadProcessed_BSAnimationDBData(void* streamer, BSResource::StreamRequest** appDeadHead);
extern void* BSFixedString_operator_assign(void* dst, const void* src);
extern void BSTIntrusiveRBTree_Remove_BSAnimationDBData(BSResource::StreamRequest* pReq);
extern void BSResource_Streamer_ReleaseRequestList_BSAnimationDBData(void* streamer, BSResource::StreamRequest*& arpDeadHead);

inline BSResource::BSFixedString& BSResource::BSFixedString::operator=(const BSResource::BSFixedString& rhs) {
    BSFixedString_operator_assign(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer {
    uint8_t pad00[0x4000];
    StreamRequest aRequests[1];
    uint8_t padMid[0x183c0];
    CArgs aArgs[1024];
    LightLock kLock;
    uint8_t padLock[0x8c];
    StreamRequest* pBestNode;
    StreamRequest* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry* PopRequestIfSameOrBetter(uint32_t auiPriority, CArgs* apArgs);
};

// Pops the highest-priority stream request if its priority is at least as urgent as auiPriority.
// src: PC_PDB_2019 0x1414acca0
Entry* Streamer::PopRequestIfSameOrBetter(uint32_t aPriority, CArgs* arArgsResult) {
    Entry* pResult = 0;
    StreamRequest* pdead = 0;

    BSResource_Streamer_ConsumeToSchedule_BSAnimationDBData(this, &pdead);
    do {
        {
            AutoLightLock guard(kLock);
            StreamRequest* pReq = BSResource_Streamer_PruneHeadProcessed_BSAnimationDBData(this, &pdead);
            if (pReq && (uint32_t)(pReq->uiKey >> 32) <= aPriority) {
                pResult = pReq->pEntry;
                *arArgsResult = aArgs[(uint32_t)(pReq - aRequests)];
                pReq->pEntry = 0;
                if (pReq == pBestNode) {
                    StreamRequest* right = pReq->pRight;
                    StreamRequest* cur = pReq;
                    StreamRequest* next = 0;
                    if (right) {
                        next = right;
                        while (next->pLeft) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest* parent = (StreamRequest*)(cur->uParent & ~uintptr_t(1));
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = (StreamRequest*)(parent->uParent & ~uintptr_t(1));
                            }
                        }
                    }
                    pBestNode = next;
                }
                BSTIntrusiveRBTree_Remove_BSAnimationDBData(pReq);
                StreamRequest** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest* oldHead = pdead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pdead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && BSResource_Streamer_ConsumeToSchedule_BSAnimationDBData(this, &pdead));

    BSResource_Streamer_ReleaseRequestList_BSAnimationDBData(this, pdead);
    return pResult;
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_PopRequestIfSameOrBetter_BSAnimationDBData

// @f4 0x1414ad1e0  bsresource/BSResourceEntryDB.h:549
namespace ns_BSResource_EntryDBBase_QueueToStreamer_BShkbHkxDB {
// src: PC_PDB_2019 0x1414ad1e0


extern "C" bool BSResource_Streamer_Request_BSAnimationDBData(void* self, void* entry, unsigned int priority, void const* args);
extern "C" bool BSResource_EntryDBBase_PopIfSameOrBetter_BShkbHkxDB(void* self, unsigned int priority, bool exact);
extern "C" bool BSResource_EntryDBBase_LoadEntryFromQueue_BShkbHkxDB(void* self, void* entry, void* args, bool flag);

namespace BShkbHkxDB {

struct DBTraits {
    struct ArgsType {
        bool* pLoadedToken;
        BSFixedString DBDataType;
    };
};

} // namespace BShkbHkxDB

namespace BSResource {

enum ErrorCode : int {
    kNone = 0,
    kLoad = 1,
    kStreamed = 6,
};

struct Entry {
    unsigned char gap[0xc];
    unsigned int flags;
};

struct Streamer {};

struct CArgs {
    bool* pLoadedToken;
    BSFixedString DBDataType;
    BSFixedString Name;

    CArgs(BShkbHkxDB::DBTraits::ArgsType const& args, BSFixedString const& name)
        : pLoadedToken(args.pLoadedToken), DBDataType(args.DBDataType), Name(name) {}
};

struct EntryDBBase {
    unsigned char gap[0x100];
    Streamer EStreamer;

    ErrorCode QueueToStreamer(char const* apNameText, Entry* apEntry, unsigned int aPriority,
                              BShkbHkxDB::DBTraits::ArgsType const& arUserArgs);
};

ErrorCode EntryDBBase::QueueToStreamer(char const* apNameText, Entry* apEntry, unsigned int aPriority,
                                       BShkbHkxDB::DBTraits::ArgsType const& arUserArgs)
{
    Streamer& streamer = EStreamer;
    CArgs cargs(arUserArgs, BSFixedString(apNameText));
    const unsigned int lowerPriority = aPriority ? aPriority - 1 : 0;
    ErrorCode result = kStreamed;

    if (!BSResource_Streamer_Request_BSAnimationDBData(&streamer, apEntry, aPriority, &cargs)) {
        for (;;) {
            if (!BSResource_EntryDBBase_PopIfSameOrBetter_BShkbHkxDB(this, lowerPriority, true)) {
                BSResource_EntryDBBase_LoadEntryFromQueue_BShkbHkxDB(this, apEntry, &cargs, false);
                result = (apEntry->flags & 0x70000000) != 0x30000000 ? kLoad : kNone;
                break;
            }
            if (!BSResource_Streamer_Request_BSAnimationDBData(&streamer, apEntry, aPriority, &cargs))
                continue;
            break;
        }
    }
    return result;
}

} // namespace BSResource
}   // namespace ns_BSResource_EntryDBBase_QueueToStreamer_BShkbHkxDB

// @f4 0x1414ad9e0  bsresource/bsresourcestreamer.h:460
namespace ns_BSResource_Streamer_Request_BSAnimationDBData {
namespace BSStringPool { class Entry; }



namespace BShkbHkxDB {
    struct DBTraits {
        // src: PC_PDB_2019 (BShkbHkxDB::DBTraits::ArgsType, 16 bytes)
        class ArgsType {
        public:
            bool* pLoadedToken;
            BSFixedString DBDataType;
        };
    };
}

class StreamBase {
public:
    virtual void UnknownVirtual00();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual unsigned long long GetSize();     // guess
};

namespace BSResource {
    template<class Traits> class EntryDB;
    template<class Value, class Args> class Entry;

    template<class Traits, class DB> struct EntryDBTraits {
        struct CArgs {
            CArgs() {}
            CArgs(const CArgs& arOther) : Args(arOther.Args), Name(arOther.Name) {}

            typename Traits::ArgsType Args;
            BSFixedString Name;
        };
    };

    typedef EntryDBTraits<BShkbHkxDB::DBTraits, EntryDB<BShkbHkxDB::DBTraits> > HkxTraits;

    template<class Value>
    class Entry<Value, HkxTraits::CArgs> {
    public:
        Value pValue;                      // meaning unknown
        unsigned long long uiUnknown08;    // meaning unknown
        StreamBase* pStream;
    };

    template<class EntryType, class DB> class RHandleType {};
}

namespace BSResource {
    template<class Handle, unsigned int N> struct StreamerTraits {
        struct __declspec(align(64)) StreamRequest {
            long long iUnknown00;             // meaning unknown
            long long iUnknown08;             // meaning unknown
            unsigned long long uiUnknown10;   // meaning unknown
            unsigned long long uiUnknown18;   // meaning unknown
            unsigned long long uiUnknown20;   // meaning unknown
            unsigned long long uiUnknown28;   // meaning unknown
            unsigned long long uiUnknown30;   // meaning unknown
            void* pEntry;
        };
    };

    template<class Handle, unsigned int N> class Streamer;
}

namespace BSTLocklessQueue {
    template<class T, unsigned int N, unsigned int M> class PtrMultiProdCons {
    public:
        T* apTable[N];
        __declspec(align(128)) unsigned int uiUnknown0;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown1;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown2;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown3;   // meaning unknown

        T* Next();
        void Add(T* apItem);
    };

    template<class Ptr, class T, unsigned int N, unsigned int M> class ObjQueueBase {
    public:
        T aEntries[N];
        Ptr kFree;
        Ptr kUsed;
    };

    template<class T, unsigned int N, unsigned int M>
    class ObjMultiProdCons : public ObjQueueBase<PtrMultiProdCons<T, 2 * N, M>, T, N, M> {};
}

namespace BSResource {
    typedef RHandleType<Entry<BSAnimationDBData*, HkxTraits::CArgs>, EntryDB<BShkbHkxDB::DBTraits> > HkxHandle;

    template<>
    class __declspec(align(128)) Streamer<HkxHandle, 1024> {
    public:
        typedef StreamerTraits<HkxHandle, 1024>::StreamRequest StreamRequest;
        typedef HkxTraits::CArgs CArgs;

        bool Request(Entry<BSAnimationDBData*, CArgs>* apEntry, unsigned int aPriority, const CArgs& arArgs);

        StreamRequest* pTableA[2048];
        BSTLocklessQueue::ObjMultiProdCons<StreamRequest, 1024, 0> Queue;
        CArgs CArgsA[1024];
        unsigned int SchedProtect;
        StreamRequest RescheduleSearchRequest;
        long IDGen;
    };
}

// src: PC_PDB_2019 0x1414ad9e0
bool BSResource::Streamer<BSResource::HkxHandle, 1024>::Request(Entry<BSAnimationDBData*, CArgs>* apEntry, unsigned int aPriority, const CArgs& arArgs)
{
    StreamRequest* pRequest = Queue.kUsed.Next();
    bool bResult = false;
    if (pRequest) {
        new (&CArgsA[static_cast<unsigned int>(pRequest - Queue.aEntries)]) CArgs(arArgs);

        unsigned int uiID = _InterlockedIncrement(&IDGen);
        unsigned long long uiSize = apEntry->pStream ? apEntry->pStream->GetSize() : 0;

        pRequest->pEntry = apEntry;
        pRequest->uiUnknown30 = 0;
        pRequest->iUnknown00 = (static_cast<unsigned long long>(aPriority) << 32) | (uiSize >> 32);
        pRequest->iUnknown08 = (uiSize << 32) | uiID;
        Queue.kFree.Add(pRequest);
        bResult = true;
    }
    return bResult;
}
}   // namespace ns_BSResource_Streamer_Request_BSAnimationDBData

// @f4 0x142adfa90  bsanimation/BShkbHkxDB.cpp:37
namespace ns_init_sHkxDBNameContextPrefixS {
// src: PC_PDB_2019 0x142adfa90: sHkxDBNameContextPrefixS. One definition, two functions: its dynamic initializer 0x142adfa90 and its atexit
// destructor 0x142bfbf70.
SettingT<INISettingCollection> sHkxDBNameContextPrefixS("sHkxDBNameContextPrefix:Animation", "meshes\\");
}   // namespace ns_init_sHkxDBNameContextPrefixS

// @f4 0x142bfbf70
// src: PC_PDB_2019 0x142adfa90: sHkxDBNameContextPrefixS. One definition, two functions: its dynamic initializer 0x142adfa90 and its atexit
// destructor 0x142bfbf70.
SettingT<INISettingCollection> sHkxDBNameContextPrefixS("sHkxDBNameContextPrefix:Animation", "meshes\\");
