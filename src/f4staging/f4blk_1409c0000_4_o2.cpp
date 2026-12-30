// src/f4staging/f4blk_1409c0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <string.h>
#include <new>
#include "MemoryManager.h"

// @f4 0x1409c4070
namespace f4m_1409c4070 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void FUN_140006840(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1409c4070(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409c4070

// @f4 0x1409c40f0
namespace f4m_1409c40f0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void FUN_140006a20(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1409c40f0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409c40f0

// @f4 0x1409c4180
namespace f4m_1409c4180 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1409c4180(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1409c4180

// @f4 0x1409c41a0
namespace f4m_1409c41a0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_1409c41a0(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_1409c41a0

// @f4 0x1409c41f0
namespace f4m_1409c41f0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1409c41f0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1409c41f0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1409c41f0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry1409c41f0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1409c41f0(void* context, Entry1409c41f0** item)
{
    EntryManager1409c41f0* manager = DAT_1438ccfd0;
    Entry1409c41f0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1409c41f0

// @f4 0x1409c4240
namespace f4m_1409c4240 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409c4240(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1409c4240

// @f4 0x1409c42a0
namespace f4m_1409c42a0 {
class IMovementParameters {
public:
    virtual ~IMovementParameters() {}
    IMovementParameters* FUN_1409c42a0(uint32_t deleteFlags);
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

IMovementParameters* IMovementParameters::FUN_1409c42a0(uint32_t deleteFlags)
{
    IMovementParameters::~IMovementParameters();
    if (deleteFlags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1409c42a0

// @f4 0x1409c42f0
namespace f4m_1409c42f0 {
extern int DAT_145a5e400;
void FUN_141b10470(void*, const char*, int, int);

int FUN_1409c42f0()
{
    if (DAT_145a5e400 == 0)
    {
        FUN_141b10470(&DAT_145a5e400, "MovementParametersFixed", 0, 0);
    }
    return DAT_145a5e400;
}
}   // namespace f4m_1409c42f0

// @f4 0x1409c4330
namespace f4m_1409c4330 {
extern bool DAT_145a5e420;  // whether the call is enabled

void FUN_1409c4a10(void* object);  // the call

// src: reasoned name. Calls 0x1409c4a10 on the held object while DAT_145a5e420 is set.
void FUN_1409c4330(void* const* holder)
{
    if (DAT_145a5e420) {
        FUN_1409c4a10(*holder);
    }
}
}   // namespace f4m_1409c4330

// @f4 0x1409c4350
namespace f4m_1409c4350 {
void* FUN_1409c4350(void* rcx, void* rdx)
{
    void* temp = *static_cast<void**>(rdx);
    *static_cast<void**>(rcx) = temp;
    *static_cast<void**>(rdx) = nullptr;
    return rcx;
}
}   // namespace f4m_1409c4350

// @f4 0x1409c4370
namespace f4m_1409c4370 {
extern "C" void FUN_1409c4a10(void* self);
extern "C" uint8_t DAT_145a5e420;

struct Cls_1409c4370 {
    void* ptr;
};

extern "C" Cls_1409c4370* FUN_1409c4370(Cls_1409c4370* self, Cls_1409c4370* other)
{
    if (DAT_145a5e420 != 0) {
        FUN_1409c4a10(self->ptr);
        self->ptr = other->ptr;
        other->ptr = nullptr;
    } else {
        other->ptr = nullptr;
    }
    return self;
}
}   // namespace f4m_1409c4370

// @f4 0x1409c43d0
namespace f4m_1409c43d0 {
extern BSSpinLock DAT_145a5f438; // guards the one-time setup
extern bool       DAT_145a5e420; // set once the setup ran

void FUN_1400244d0(BSSpinLock* lock, const char* name); // lock
void FUN_1409c4b90();                                   // the setup

// Runs the setup once, under its lock.
void FUN_1409c43d0()
{
    FUN_1400244d0(&DAT_145a5f438, NULL);
    if (!DAT_145a5e420)
    {
        FUN_1409c4b90();
        DAT_145a5e420 = true;
    }
    uint32_t count = DAT_145a5f438.lockCount;
    uint32_t remaining = count - 1;
    if (remaining == 0)
    {
        DAT_145a5f438.owningThread = remaining;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&DAT_145a5f438.lockCount, remaining, count);
    }
    else
    {
        _InterlockedDecrement((long*)&DAT_145a5f438.lockCount);
    }
}
}   // namespace f4m_1409c43d0

// @f4 0x1409c4430
namespace f4m_1409c4430 {
extern BSSpinLock DAT_145a5f438;
extern unsigned char DAT_145a5e420;
extern unsigned char DAT_145a5e430;
extern unsigned long long DAT_145a5e410;
extern unsigned long long DAT_145a5e418;

extern void FUN_1409c4ca0();
extern void FUN_1409c5210(void*);

void FUN_1409c4430()
{
    DAT_145a5f438.Lock(0);
    if (DAT_145a5e420)
    {
        FUN_1409c4ca0();
        unsigned char* p = &DAT_145a5e430;
        for (int i = 0; i < 32; ++i)
        {
            FUN_1409c5210(p);
            p += 0x80;
        }
        DAT_145a5e410 = 0;
        DAT_145a5e418 = 0;
        DAT_145a5e420 = 0;
    }
    DAT_145a5f438.Unlock();
}
}   // namespace f4m_1409c4430

// @f4 0x1409c44d0
namespace f4m_1409c44d0 {
// src: PDB 1.10.155
extern bool DAT_145a5e420;   // `anonymous namespace'::bInitialized

void FUN_1409c4a10(void* apInstanceData);   // `anonymous namespace'::ReleaseInternalHandle  // src: PDB 1.10.155
void FUN_141b41ed0(BSFixedString* apDest, const BSFixedString* apSource);   // BSFixedString::operator=  // src: PDB 1.10.155

// src: PDB 1.10.155
class BSAnimationGraphManager
{
public:
    virtual ~BSAnimationGraphManager();

    volatile long uiRefCount;   // 0x08
};

// src: PDB 1.10.155
template <class T>
class BSTSmartPointerIntrusiveRefCount
{
public:
    static void AddRef(T* apPtr)
    {
        _InterlockedIncrement(&apPtr->uiRefCount);
    }

    static void Release(T* apPtr)
    {
        if (_InterlockedDecrement(&apPtr->uiRefCount) == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155
template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}

    BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)
    {
        T* pNew = arRHS.pPtr;
        T* pOld = pPtr;
        if (pNew != pOld)
        {
            if (pNew)
                RefCountPolicy<T>::AddRef(pNew);
            pPtr = pNew;
            if (pOld)
                RefCountPolicy<T>::Release(pOld);
        }
        return *this;
    }

    void Release()
    {
        T* pGraph = pPtr;
        if (pGraph)
            RefCountPolicy<T>::Release(pGraph);
    }

    T* pPtr;   // 0x00
};

// src: PDB 1.10.155
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& arEventName);   // 0x08
    virtual void EventSuccessfullyProcessed();                                // 0x10
    virtual void ModifyInitialAnimationStateImpl(bool abFirstPerson);         // 0x18
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& arManager) const;   // 0x20
};

// src: PDB 1.10.155
struct NMFM_InternalInstanceData
{
    NMFM_InternalInstanceData* pNext;                                        // 0x00
    BSTSmartPointer<BSAnimationGraphManager> spGraphManager;                 // 0x08
    float* pChannelData;                                                     // 0x10
    BSFixedString* pChannelNames;                                            // 0x18
};

NMFM_InternalInstanceData* FUN_1409c4890(unsigned int auiNumChannels);   // `anonymous namespace'::RetrieveInternalHandle  // src: PDB 1.10.155

// src: PDB 1.10.155
class NonMorphFaceManagement
{
public:
    struct InstanceData
    {
        void* pInstanceData;   // 0x00
    };

    static void RequestInstanceHandle(InstanceData& arResult, unsigned int auiNumChannels, const BSFixedString* apChannelNames, IAnimationGraphManagerHolder& arGraphHolder);
};

// src: PC_PDB_2019 0x1409c44d0
void NonMorphFaceManagement::RequestInstanceHandle(InstanceData& arResult, unsigned int auiNumChannels, const BSFixedString* apChannelNames, IAnimationGraphManagerHolder& arGraphHolder)
{
    if (!DAT_145a5e420)
        return;

    FUN_1409c4a10(arResult.pInstanceData);

    BSTSmartPointer<BSAnimationGraphManager> spanimGraph;
    if (arGraphHolder.GetAnimationGraphManagerImpl(spanimGraph) && spanimGraph.pPtr)
    {
        NMFM_InternalInstanceData* pHandle = FUN_1409c4890(auiNumChannels);
        pHandle->spGraphManager = spanimGraph;
        for (unsigned int i = 0; i < auiNumChannels; i++)
            FUN_141b41ed0(&pHandle->pChannelNames[i], &apChannelNames[i]);
        arResult.pInstanceData = pHandle;
    }
    spanimGraph.Release();
}
}   // namespace f4m_1409c44d0

// @f4 0x1409c45e0
namespace f4m_1409c45e0 {
namespace BSResource
{
    template <class Traits> class EntryDB;
    template <class Traits, class DB> struct EntryDBTraits { struct CArgs; };
    template <class T, class Args> class Entry;
    template <class EntryType, class DB> class RHandleType
    {
    public:
        RHandleType& operator=(const RHandleType& other);

    private:
        EntryType* entry;
    };
}

namespace LipSynchAnimDB { struct DBTraits; }
class LipSynchAnim;
typedef BSResource::EntryDB<LipSynchAnimDB::DBTraits> LipDB;
typedef BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, LipDB>::CArgs LipArgs;
typedef BSResource::RHandleType<BSResource::Entry<LipSynchAnim*, LipArgs>, LipDB> LipHandle;

class BSAnimationGraphManager;
class BSFixedString;

extern "C" bool DAT_145a5e420;

namespace NonMorphFaceManagement
{
    struct FaceInstance
    {
        FaceInstance* next;
        BSAnimationGraphManager* graphManager;
        float* channelValues;
        BSFixedString* channelNames;
        LipHandle animation;
        BSSoundHandle sound;
        uint32_t channelCount;
        float elapsedTime;
    };

    struct InstanceData
    {
        FaceInstance* instance;
    };

    // src: PC_PDB_2019 0x1409c45e0
    void SpeakSound(InstanceData& data, const LipHandle& animation, BSSoundHandle sound)
    {
        if (DAT_145a5e420) {
            FaceInstance* instance = data.instance;
            if (instance) {
                instance->animation = animation;
                instance->sound = sound;
                instance->elapsedTime = 0.0f;
            }
        }
    }
}
}   // namespace f4m_1409c45e0

// @f4 0x1409c4810
namespace f4m_1409c4810 {
// Stand-in for BSFixedString; its default constructor is FUN_141b41ca0.
class BSFixedString_FUN_141b41ca0
{
public:
    BSFixedString_FUN_141b41ca0() throw();

    const char* data;
};

// A header followed in the same block by count indices and count names.
class NameTable_FUN_1409c4810
{
public:
    explicit NameTable_FUN_1409c4810(uint32_t count);

    void* first;                                // 0x00
    void* second;                               // 0x08
    uint32_t* indices;                          // 0x10
    BSFixedString_FUN_141b41ca0* names;         // 0x18
    void* unknown20;                            // 0x20
    struct Selection
    {
        Selection() : index(0xFFFFFFFF), flags(0) {}

        uint32_t index;
        uint16_t flags;
    } selection;                                // 0x28
    uint32_t count;                             // 0x30
    // 0x38: indices[count], then names[count]
};

NameTable_FUN_1409c4810::NameTable_FUN_1409c4810(uint32_t count)
    : first(0), second(0), unknown20(0), count(count)
{
    indices = (uint32_t*)((char*)this + 0x38);
    memset(indices, 0, count * sizeof(uint32_t));
    names = (BSFixedString_FUN_141b41ca0*)(indices + this->count);
    for (uint32_t i = 0; i < this->count; ++i)
        new (&names[i]) BSFixedString_FUN_141b41ca0;
}
}   // namespace f4m_1409c4810

// @f4 0x1409c4a10
namespace f4m_1409c4a10 {
class LipSynchAnim;
namespace LipSynchAnimDB { struct DBTraits; }

namespace BSResource
{
    struct EntryBase {};

    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template<class Traits> class EntryDB;
    template<class Traits, class DB> struct EntryDBTraits { struct CArgs; };

    template<class Resource, class Args> class Entry : public EntryBase
    {
    };

    template<class T> class EntryQueue
    {
    public:
        void Push(T* apEntry);

        T* pHead;
        T* pTail;
        uint64_t uiCount;
    };

    template<class T, unsigned int N> class EntryBucketQueue
    {
    public:
        void Push(T* apEntry) { const unsigned int uiNext = uiStep + 1; Buckets[uiNext % N].Push(apEntry); }

        EntryQueue<T> Buckets[N];
        volatile unsigned int uiStep;
    };

    typedef EntryDB<LipSynchAnimDB::DBTraits> LipDB;
    typedef Entry<LipSynchAnim*, EntryDBTraits<LipSynchAnimDB::DBTraits, LipDB>::CArgs> LipEntry;

    template<> class EntryDB<LipSynchAnimDB::DBTraits>
    {
    public:
        char pad0000[0x2700];
        EntryBucketQueue<LipEntry, 2> ReleaseQueue;
    };

    template<class T, class DB> class RHandleType
    {
    public:
        __forceinline void Release()
        {
            T* entry = pEntry;
            if (entry)
            {
                pEntry = 0;
                DB* db = DAT_1458d0790;
                if (EntryDBBaseUtil::ReleaseEntryAction(entry))
                    db->ReleaseQueue.Push(entry);
            }
        }

        T* pEntry;
        static DB* DAT_1458d0790;
    };
}

class BSAnimationGraphManager
{
public:
    virtual ~BSAnimationGraphManager();

    volatile long uiRefCount;
};

template<class T> class BSTSmartPointer
{
public:
    void Reset()
    {
        T* object = pPtr;
        if (object)
        {
            pPtr = 0;
            if (_InterlockedDecrement(&object->uiRefCount) == 0)
                delete object;
        }
    }

    operator T*() const { return pPtr; }

    T* pPtr;
};

namespace
{
    struct NMFM_InternalInstanceData
    {
        ~NMFM_InternalInstanceData();

        static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

        NMFM_InternalInstanceData* pNext;
        BSTSmartPointer<BSAnimationGraphManager> spGraphManager;
        uint32_t* pChannelValues;
        void* pChannelNames;
        BSResource::RHandleType<BSResource::LipEntry, BSResource::LipDB> hAnim;
    };
}

extern BSSpinLock DAT_145a5f438;
extern NMFM_InternalInstanceData* DAT_145a5e410;
extern NMFM_InternalInstanceData* DAT_145a5e418;
extern char DAT_145a5e430[0x1000];

namespace
{
    // src: PC_PDB_2019 0x1409c4a10
    void ReleaseInternalHandle(NMFM_InternalInstanceData* apData)
    {
        DAT_145a5f438.Lock();

        NMFM_InternalInstanceData* current = DAT_145a5e410;
        NMFM_InternalInstanceData* previous = 0;
        while (current)
        {
            if (current == apData)
            {
                if (current == DAT_145a5e410)
                    DAT_145a5e410 = DAT_145a5e410->pNext;
                else
                    previous->pNext = current->pNext;
                break;
            }
            previous = current;
            current = current->pNext;
        }

        char* address = reinterpret_cast<char*>(apData);
        if (address >= DAT_145a5e430 && address < DAT_145a5e430 + sizeof(DAT_145a5e430))
        {
            apData->hAnim.Release();
            apData->pNext = DAT_145a5e418;
            apData->spGraphManager.Reset();
            DAT_145a5e418 = apData;
        }
        else
        {
            delete apData;
        }

        DAT_145a5f438.Unlock();
    }
}
}   // namespace f4m_1409c4a10

// @f4 0x1409c4eb0
namespace f4m_1409c4eb0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void FUN_140006a20(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1409c4eb0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409c4eb0

// @f4 0x1409c4f60
namespace f4m_1409c4f60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409c4f60(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1409c4f60

// @f4 0x1409c4fb0
namespace f4m_1409c4fb0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409c4fb0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1409c4fb0
