// src/f4staging/f4blk_141c90000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include <type_traits>

// @f4 0x141c97190
namespace f4m_141c97190 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

template <class T> struct BSTAtomicValue {
  T value;
  unsigned compareExchange(T expected, T desired) throw() {
    return _InterlockedCompareExchange((long *)&value, desired, expected);
  }
  void decrement() throw() { _InterlockedDecrement((long *)&value); }
};
struct BSSafeSleep {
  unsigned attempts;
  BSSafeSleep() throw() : attempts(0) {}
  void wait() throw() {
    if (attempts < 10000) {
      ++attempts;
      Sleep(0);
    } else
      Sleep(1);
  }
};

namespace BSResource {
const char *PrepareName(char *apBuffer, unsigned int auiBufferSize, const char *apName, const char *apPrefix) throw();
struct FileID {
  unsigned uiFile, uiExt;
  unsigned __int64 Key() const throw() { return ((unsigned __int64)uiExt << 32) | uiFile; }
  bool operator==(const FileID &r) const throw() { return Key() == r.Key(); }
  FileID &operator=(const FileID &r) throw() {
    unsigned __int64 key = r.Key();
    uiFile = (unsigned)key;
    uiExt = (unsigned)(key >> 32);
    return *this;
  }
};
struct ID : FileID {
  unsigned uiDir;
  ID(const char *apName) throw();
  ID &operator=(const ID &r) throw() {
    uiDir = r.uiDir;
    FileID::operator=(r);
    return *this;
  }
  bool operator==(const ID &r) const throw() { return FileID::operator==(r) & (uiDir == r.uiDir); }
};
struct EntryBase {
  ID NameID;
  BSTAtomicValue<volatile unsigned> Ctrl;
};
template <class Storage, class Args> struct Entry : EntryBase {};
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
  void AcquireReadCtrl(BSSafeSleep &arSleeper) throw() {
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
};
namespace SDirectory2 {
class Cursor;
struct ReaderHandlePolicy;
bool Exists(Cursor &arCursor, const ID &arID) throw();
struct HandlePolicy {
  static void ReleaseReader(Cursor *apPtr) throw();
};
} // namespace SDirectory2
} // namespace BSResource

template <class T, class Policy> class BSTSmartPointer {
public:
  T *pPtr;
  ~BSTSmartPointer() throw() { BSResource::SDirectory2::HandlePolicy::ReleaseReader(pPtr); }
  T &operator*() const throw() { return *pPtr; }
};

namespace BSResource {
namespace SDirectory2 {
BSTSmartPointer<Cursor, ReaderHandlePolicy> GetReader() throw();
}
} // namespace BSResource

class NiTexture;
template <class T> class NiPointer {
public:
  T *ptr;
};
namespace BSTextureDB {
struct DBTraits;
}
namespace BSTextureStreamer {
bool ExistsIn(const BSResource::ID &arID) throw();
}
namespace BSResource {
typedef EntryCacheTraits<
    NiPointer<NiTexture>,
    EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> >::CArgs,
    DAP, 64>
    Traits;
typedef Traits::ResourceEntry ResourceEntry;
typedef REntryCache<Traits> Cache;
} // namespace BSResource

extern BSResource::ResourceEntry DAT_1436f10c8;
BSResource::ResourceEntry **FUN_140cbad60(BSResource::Cache *, const BSResource::ID &, BSResource::ResourceEntry *) throw();

struct TextureDBStandIn {
  char pad[0x180];
  BSResource::Cache kCache;
};
extern TextureDBStandIn *DAT_1458d0800;

namespace BSTextureDB {
__forceinline bool ExistsInDB(const BSResource::ID &id) throw() {
  BSResource::Cache *pCache = &DAT_1458d0800->kCache;
  BSSafeSleep spins;
  pCache->AcquireReadCtrl(spins);
  unsigned state = 0x60000000;
  BSResource::ResourceEntry **slot = FUN_140cbad60(pCache, id, &DAT_1436f10c8);
  if (slot) {
    BSResource::ResourceEntry *pEntry = *slot;
    if (pEntry && pEntry != &DAT_1436f10c8 && pEntry->NameID == id)
      state = pEntry->Ctrl.value & 0x70000000;
  }
  pCache->Ctrl.decrement();
  if (state == 0x60000000)
    return BSResource::SDirectory2::Exists(*BSResource::SDirectory2::GetReader(), id);
  return true;
}
// src: PC_PDB_2019 0x141c97190
bool ExistsIn(const char *apNameText) {
  struct {
    char acBuffer[260];
    const char *pName;
  } ctx;
  ctx.pName = BSResource::PrepareName(ctx.acBuffer, 260, apNameText, "textures\\");
  BSResource::ID id(ctx.pName);
  return BSTextureStreamer::ExistsIn(id) || ExistsInDB(id);
}
} // namespace BSTextureDB
}   // namespace f4m_141c97190

// @f4 0x141c97350
namespace f4m_141c97350 {
struct Type_1458d0800;
struct Local10;
struct Result2;

struct Member180_Type_1458d0800
{
	char data[0x8];
};

struct Type_1458d0800
{
	char pad00[0x180];
	Member180_Type_1458d0800 k180;
};

struct Local10
{
	unsigned __int64 u0;
};

struct Result2
{
	unsigned __int64 u0;
};

extern Type_1458d0800* DAT_1458d0800;
unsigned char FUN_141caee90();
unsigned int FUN_141c9b3c0(void*, unsigned __int64);
Result2* FUN_141b71700(void*);
unsigned char FUN_141b72000(unsigned __int64, unsigned __int64);
void FUN_141b715e0(unsigned __int64);

unsigned char FUN_141c97350(unsigned __int64 auiArg0)
{
	Local10 kLocal10;
	unsigned char r0 = FUN_141caee90();
	if (!(unsigned char)r0)
	{
	unsigned int r1 = FUN_141c9b3c0(&DAT_1458d0800->k180, auiArg0);
	if ((unsigned int)r1 == 0x60000000)
	{
	Result2* r2 = FUN_141b71700(&kLocal10);
	unsigned char r3 = FUN_141b72000(r2->u0, auiArg0);
	unsigned int v0 = (unsigned char)r3;
	FUN_141b715e0(kLocal10.u0);
	if (!(unsigned char)v0)
	{
	return 0;
	}
	}
	}
	return 1;
}
}   // namespace f4m_141c97350

// @f4 0x141c973c0
namespace f4m_141c973c0 {
namespace BSResource {
    struct ID {
        unsigned file;
        unsigned extension;
        unsigned directory;
        unsigned entry;
        ID(const char*);
    };
}

struct _141c9a440_Lock {
    void* FUN_141c9a440(const BSResource::ID& id);
};

struct TextureCache_141c973c0 {
    char reserved[0x180];
    _141c9a440_Lock lock;
};

struct Resource_141c973c0;

extern TextureCache_141c973c0* DAT_1458d0800;
extern char* FUN_141b7cd40(char*, unsigned, const char*, const char*);
extern void FUN_140125320(Resource_141c973c0** target, Resource_141c973c0* value);

bool FUN_141c973c0(const char* name, Resource_141c973c0** result)
{
    struct { char buf[260]; char* path; } local;
    local.path = FUN_141b7cd40(local.buf, sizeof(local.buf), name, "textures\\");
    TextureCache_141c973c0* cache = DAT_1458d0800;
    Resource_141c973c0* found = (Resource_141c973c0*)cache->lock.FUN_141c9a440(BSResource::ID(local.path));
    bool ok = found != 0;
    if (*result == found)
        FUN_140125320(result, 0);
    FUN_140125320(result, found);
    return ok;
}
}   // namespace f4m_141c973c0

// @f4 0x141c97460
namespace f4m_141c97460 {
extern "C" bool FUN_141c95c70(void* self, int a);
extern "C" bool FUN_141b6e600(void* self, uint8_t a, int b, void* c);
extern "C" void FUN_141c9b130(void* a, void* b, void* c);
extern "C" void* DAT_1458d0800;

struct Cls_141c97460 {
    void* unk00;
};

extern "C" int FUN_141c97460(Cls_141c97460* self, uint8_t flag)
{
    void* rbx = self->unk00;
    void* rsi = DAT_1458d0800;
    uint8_t bpl = flag;
    int edi = 1;
    if (rbx != nullptr) {
        if (!FUN_141c95c70(rbx, 7)) {
            if (!FUN_141b6e600(rbx, bpl, 7, rsi)) {
                FUN_141c9b130(static_cast<uint8_t*>(rsi) + 0x100, rbx, rsi);
            }
        }
        uint32_t val = *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(rbx) + 0xc) & 0x70000000U;
        if (val == 0x30000000U || val == 0x40000000U) {
            edi = 0;
        }
    }
    return edi;
}
}   // namespace f4m_141c97460

// @f4 0x141c97510
namespace f4m_141c97510 {
// src: PC_PDB_2019
// src: PC_PDB_2019
class NiTexture : public NiObject
{
public:
    BSFixedString m_kName;
};

// src: PC_PDB_2019
template <class T>
class NiPointer
{
public:
    void Assign(T* object)
    {
        T* oldObject = object_;
        if (oldObject != object)
        {
            if (object)
                object->IncRefCount();
            object_ = object;
            if (oldObject)
                oldObject->DecRefCount();
        }
    }

private:
    T* object_;
};

namespace BSTextureDB
{
    // src: PC_PDB_2019
    struct DBTraits;
    void SetTexture(NiTexture* apTexture);
}

namespace BSResource
{
    // src: PC_PDB_2019
    struct ID
    {
        explicit ID(const char* path);

        uint32_t file;
        uint32_t ext;
        uint32_t dir;
    };

    // src: PC_PDB_2019
    struct EntryBase
    {
        std::aligned_storage<32, 8>::type entryState;
    };

    // src: PC_PDB_2019
    struct EntryDBBaseUtil
    {
        static void PostDemandEntryAction(EntryBase* entry);
        static bool ReleaseEntryAction(EntryBase* entry);
    };

    // src: PC_PDB_2019
    template <class Resource, class Args>
    class Entry : public EntryBase
    {
    public:
        Resource resource;
    };

    // src: PC_PDB_2019
    template <class Traits, class DB>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    // src: PC_PDB_2019
    struct DAP;

    // src: PC_PDB_2019
    template <class Resource, class Args, class Policy, unsigned int QueueCount>
    struct EntryCacheTraits
    {
        typedef Entry<Resource, Args> EntryType;
    };

    // src: PC_PDB_2019
    template <class Traits>
    class REntryCache
    {
    public:
        typename Traits::EntryType* AcquireFresh(const ID& id);

    private:
        std::aligned_storage<0x22580, 8>::type cacheState;
    };

    // src: PC_PDB_2019
    template <class EntryType>
    class EntryQueue
    {
    public:
        void Push(EntryType* entry);

    private:
        std::aligned_storage<24, 8>::type queueState;
    };

    // src: PC_PDB_2019
    template <class Traits>
    class EntryDB
    {
    public:
        typedef NiPointer<NiTexture> Resource;
        typedef typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs Args;
        typedef Entry<Resource, Args> EntryType;

        void ReleaseEntry(EntryType* entry, unsigned int releaseDelay)
        {
            if (EntryDBBaseUtil::ReleaseEntryAction(entry))
            {
                const size_t queueCount = sizeof(releaseQueues) / sizeof(releaseQueues[0]);
                // Q14: Clear the bits that count complete turns of the ring.
                const unsigned int position = releaseQueueIndex + releaseDelay;
                const unsigned int slotMask = static_cast<unsigned int>(queueCount - 1);
                const unsigned int completeTurns = position & ~slotMask;
                releaseQueues[position ^ completeTurns].Push(entry);
            }
        }

        std::aligned_storage<0x180, 8>::type databaseState;
        REntryCache<EntryCacheTraits<Resource, Args, DAP, 64> > cache;
        EntryQueue<EntryType> releaseQueues[64];
        // src: reasoned name for the current position in the release queue ring.
        uint32_t releaseQueueIndex;
    };
}

// src: PC_PDB_2019
typedef BSResource::EntryDB<BSTextureDB::DBTraits> TextureEntryDB;
extern TextureEntryDB* DAT_1458d0800;

namespace BSResource
{
    // src: PC_PDB_2019
    template <class EntryType, class DB>
    class RHandleType
    {
    public:
        RHandleType() : entry_(nullptr) {}

        void Attach(EntryType* entry)
        {
            if (entry_ != entry)
            {
                Release();
                entry_ = entry;
            }
        }

        void Release()
        {
            if (entry_)
                GetDB()->ReleaseEntry(entry_, 63);
        }

    private:
        static DB* GetDB() { return DAT_1458d0800; }

        EntryType* entry_;
    };
}

// src: PC_PDB_2019 0x141c97510
void BSTextureDB::SetTexture(NiTexture* apTexture)
{
    // Q14: End the texture reference before releasing the entry handle.
    BSResource::RHandleType<TextureEntryDB::EntryType, TextureEntryDB> handle;
    NiTexture* texture = apTexture;
    if (texture)
        texture->IncRefCount();

    const char* name = apTexture->m_kName.QString();
    TextureEntryDB* db = DAT_1458d0800;
    TextureEntryDB::EntryType* entry = db->cache.AcquireFresh(BSResource::ID(name));
    handle.Attach(entry);

    entry->resource.Assign(texture);
    BSResource::EntryDBBaseUtil::PostDemandEntryAction(entry);

    if (texture)
        texture->DecRefCount();

    handle.Release();
}
}   // namespace f4m_141c97510

// @f4 0x141c97800
namespace f4m_141c97800 {
class Counted_141c97800 {
public:
    virtual void Slot00();
    virtual void DeleteThis();
    volatile long refCount;  // 08
};

// src: reasoned; releases the held reference (a smart-pointer reset) and returns false. Name unknown.
bool FUN_141c97800(void* unused, Counted_141c97800** pointer)
{
    Counted_141c97800* object = *pointer;
    if (object) {
        *pointer = 0;
        if (_InterlockedDecrement(&object->refCount) == 0) {
            object->DeleteThis();
        }
    }
    return false;
}
}   // namespace f4m_141c97800

// @f4 0x141c97840
namespace f4m_141c97840 {
extern void* DAT_1458d0800;

void FUN_14054edb0(void*, uint32_t);

void FUN_141c97840(uint8_t value)
{
    FUN_14054edb0(DAT_1458d0800, value);
}
}   // namespace f4m_141c97840

// @f4 0x141c97860
namespace f4m_141c97860 {
extern __declspec(thread) uint8_t DAT_146a8cb11;
extern char* DAT_1458d0800;

void FUN_141c98d80(void* target, char** source);

void FUN_141c97860(uint8_t flag)
{
    uint8_t saved = DAT_146a8cb11;
    DAT_146a8cb11 = flag;
    char* arg = DAT_1458d0800 + 0x100;
    void* target = arg + 0x22600;
    for (int i = 0; i < 0x40; ++i)
        FUN_141c98d80(target, &arg);
    DAT_146a8cb11 = saved;
}
}   // namespace f4m_141c97860

// @f4 0x141c97910
namespace f4m_141c97910 {
extern "C" __declspec(dllimport) const char* __cdecl strstr(const char* text, const char* pattern);

// src: a string in the executable ("_e.dd"); true when the name contains it. Name unknown.
bool FUN_141c97910(const char* name)
{
    return strstr(name, "_e.dd") != 0;
}
}   // namespace f4m_141c97910

// @f4 0x141c97940
namespace f4m_141c97940 {
struct Object_141c97940;
struct Object2_141c97940;
struct Object3_141c97940;

struct Object_141c97940
{
    Object3_141c97940* m0; 
};

struct Object2_141c97940
{
    uint8_t pad0[0x8];
    int m8; 
};

struct Object3_141c97940
{
    virtual void unk0();
    virtual void* unk8();
    int m8; 
};


void* FUN_141b41d40(void*, void*);
void* FUN_141b41e60(void*);
Object2_141c97940* FUN_141ba4b90(void*, int, unsigned char);
void* FUN_141c97510(void*);

int FUN_141c97940(void* apArg1, Object_141c97940* apArg2)
{
    __int64 tmp;
    void* result = FUN_141b41d40(&tmp + 1, apArg1);
    Object2_141c97940* result2 = (Object2_141c97940*)(FUN_141ba4b90(result, 0, 1));
    if ((void*)apArg2->m0 != (void*)result2)
    {
        Object3_141c97940* value4 = apArg2->m0;
        if (result2 != 0)
        {
            void* value3 = apArg2->m0;
            _InterlockedIncrement((long*)&result2->m8);
            value4 = (Object3_141c97940*)value3;
        }
        apArg2->m0 = (Object3_141c97940*)result2;
        if (value4 != 0)
        {
            if (_InterlockedDecrement((long*)&value4->m8) == 0)
            {
                value4->unk8();
            }
        }
    }
    FUN_141b41e60(&tmp + 1);
    if (apArg2->m0 != 0)
    {
        FUN_141c97510(apArg2->m0);
        return 0;
    }
    return 1;
}
}   // namespace f4m_141c97940

// @f4 0x141c979c0
namespace f4m_141c979c0 {
// src: PC_PDB_2019 0x141c979c0 (declaration types; members are read and written at byte offsets)

struct Vol141c979c0_c_uint32_t
{
    uint8_t pad0[0xc];
    uint32_t volatile f;
};

void FUN_141c979c0(uint8_t* a0, uint8_t* a1)
{
    uint64_t v0;
    uint64_t t0;
    int32_t r1;
    uint64_t t2;
    uint64_t t3;
    uint64_t t4;
    int32_t r5;
    t0 = *(uint64_t*)(a0);
    if ((t0 != (uint64_t)0)) {
        *(uint64_t*)(a0) = (uint64_t)0;
        r1 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t0 + 0x8));
        if ((r1 == 0)) {
            ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t0) + 0x8))(t0);
        }
    }
    if ((*(uint64_t*)(a1) != (uint64_t)0)) {
        uint32_t tt = ((Vol141c979c0_c_uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a1)))->f & 0x70000000;
        if (((tt - 0x30000000) & 0xefffffff) == 0) {
            t2 = *(uint64_t*)(a1);
            t3 = *(uint64_t*)(a0);
            t4 = *(uint64_t*)((uint8_t*)(uint8_t*)t2 + 0x20);
            if ((t3 != t4)) {
                if ((t4 != (uint64_t)0)) {
                    _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t4 + 0x8));
                    v0 = t4;
                } else {
                    v0 = (uint64_t)0;
                }
                *(uint64_t*)(a0) = v0;
                if ((t3 != (uint64_t)0)) {
                    r5 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t3 + 0x8));
                    if ((r5 == 0)) {
                        ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t3) + 0x8))(t3);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_141c979c0

// @f4 0x141c97a50
namespace f4m_141c97a50 {
// BSTextureDB::QueuedHandles: a BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 2> (primary vtable at +0,
// BSResource::IEntryDB::PostFlushNotify vtable at +0x60).  src: RTTI
struct BSTextureDB_QueuedHandles {
    const void* const* vtable;
    uint8_t unk08[0x58];
    const void* const* postFlushNotifyVtable;
    uint8_t unk68[0x20];
    volatile uint32_t queueState;  // shared with the loader threads
    uint8_t unk8c[0x34];
    uint32_t queueSize;
    uint32_t unkc4;
    int32_t unkc8;
};

// vtables of the collection base and of BSTextureDB::QueuedHandles (primary, PostFlushNotify) (src: RTTI)
extern const void* const DAT_142e2ded8[];
extern const void* const DAT_142e2df90[];
extern const void* const DAT_142e2dfb8[];
extern const void* const DAT_142e2e070[];
// base-class constructor
void FUN_141ca8880(BSTextureDB_QueuedHandles* collection, void* arg1, void* arg2, bool arg3);
// BSTArrayBase constructor
void FUN_141b10d00(uint32_t* arrayBase);

// src: RTTI: constructor of BSTextureDB::QueuedHandles (BSQueuedResourceCollection constructor inlined)
BSTextureDB_QueuedHandles* ConstructBSTextureDB_QueuedHandles(BSTextureDB_QueuedHandles* handles, void* arg1, void* arg2)
{
    FUN_141ca8880(handles, arg1, arg2, false);
    handles->vtable = DAT_142e2ded8;
    handles->postFlushNotifyVtable = DAT_142e2df90;
    handles->queueState = 0x80000000;
    FUN_141b10d00(&handles->queueSize);
    handles->unkc8 = -1;
    handles->vtable = DAT_142e2dfb8;
    handles->postFlushNotifyVtable = DAT_142e2e070;
    return handles;
}
}   // namespace f4m_141c97a50

// @f4 0x141c97ac0
namespace f4m_141c97ac0 {
// The queue's vtables (primary, then the lock base's).  src: RTTI BSTextureDB::QueuedHandles
extern void* DAT_142e2dfb8[];
extern void* DAT_142e2e070[];

struct QueueBase;
struct LockBase;
struct HandleArray;
struct ArrayBase;
void FUN_141ca7c70(QueueBase* base) throw();
void FUN_141b6d090(LockBase* lock) throw();
void FUN_1400ed720(HandleArray* array, bool freeMemory) throw();
void FUN_141b10fc0(ArrayBase* base) throw();

// src: RTTI QueuedFile
struct QueueBase {
    ~QueueBase() { FUN_141ca7c70(this); }
    void** vtable;
    char unknown008[0x58];
};

// src: reasoned name
struct LockBase {
    ~LockBase() { FUN_141b6d090(this); }
    void** vtable;
    char unknown008[0x20];
};

// The count half of an array.  src: BSTArray.h note
struct ArrayBase {
    ~ArrayBase() { FUN_141b10fc0(this); }
    uint32_t size;
    char unknown004[4];
};

// The inline-storage half.  src: reasoned name
struct SmallAllocator {
    char unknown000[0x38];
};

// A small array of handles.  src: reasoned name
struct HandleArray {
    ~HandleArray() { FUN_1400ed720(this, true); }
    SmallAllocator allocator;
    ArrayBase base;
};

// src: RTTI BSTextureDB::QueuedHandles
struct QueuedHandles : QueueBase, LockBase {
    __forceinline ~QueuedHandles()
    {
        QueueBase::vtable = DAT_142e2dfb8;
        LockBase::vtable = DAT_142e2e070;
    }
    HandleArray handles;
};

void FUN_141c97ac0(QueuedHandles* self)
{
    self->~QueuedHandles();
}
}   // namespace f4m_141c97ac0
