// src/f4staging/f4blk_140e60000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>
#include "Actor.h"
#include "BSFixedString.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSScrapArray.h"

// @f4 0x140e63150
namespace f4m_140e63150 {
// The flagged object.  src: reasoned name
struct Obj
{
    char pad000[0x0c];
    unsigned int m_u0c;  // 0x0c
    char pad010[0x10];
    void* m_p20;         // 0x20
};

// The owner.  src: reasoned name
struct Self
{
    char pad000[0x4a0];
    volatile Obj* m_p4a0;  // 0x4a0
};

// Returns the object's payload when its state is valid.
// src: reasoned name
void* FUN_140e63150(Self* self)
{
    if (self->m_p4a0 != NULL)
    {
        unsigned int masked = self->m_p4a0->m_u0c & 0x70000000;
        if ((masked + 0xD0000000u) & 0xEFFFFFFFu)
            return NULL;
        if (self->m_p4a0 != NULL)
            return self->m_p4a0->m_p20;
    }
    return NULL;
}
}   // namespace f4m_140e63150

// @f4 0x140e63190
namespace f4m_140e63190 {
bool FUN_140e63190(int64_t argument1)
{
  bool result = false;

  if (*(int64_t *)(argument1 + 0x4a0) != 0) {
    uint32_t flags = *(uint32_t *)(*(int64_t *)(argument1 + 0x4a0) + 0xc) & 0x70000000;
    result = flags == 0x10000000 || flags == 0x20000000;
  }
  return result;
}
}   // namespace f4m_140e63190

// @f4 0x140e631c0
namespace f4m_140e631c0 {
void FUN_1409c44d0(__int64, int, __int64, __int64);

void FUN_140e631c0(__int64 a0, __int64 a1)
{
    ;
    __int64 v1002;
    unsigned int v1003;
    unsigned int v1004;
    unsigned int v1005;
    __int64 v1006;
    __int64 v1007;
    unsigned char t3;
    ;
    if ((__int64)*(__int64*)((char*)((__int64)(a0))) == (__int64)0) {
        v1002 = (__int64)(*(__int64*)((char*)((__int64)(a1)) + 1048));
        v1003 = (unsigned int)(*(int*)((char*)(((__int64)(*(__int64*)((char*)((__int64)(a1)) + 1048)))) + 1600));
        if (v1003 == (unsigned int)0) {
            v1004 = (unsigned int)(*(int*)((char*)(v1002) + 416));
            v1005 = (unsigned int)(v1004 >> (int)1);
            t3 = (unsigned char)((unsigned char)(v1005) & (unsigned char)1);
            if (t3 != (unsigned char)0) {
                std::atomic_signal_fence(std::memory_order_seq_cst); v1003 = (unsigned int)((int)43);
            }
            std::atomic_signal_fence(std::memory_order_seq_cst); if (v1003 == (unsigned int)0) goto L140e6320b;
        }
        if ((int)*(int*)((char*)(v1002) + 1600) != (int)0) {
            v1006 = (__int64)(*(__int64*)((char*)(v1002) + 1584));
            v1007 = (__int64)((__int64)72 + (a1));
            FUN_1409c44d0((__int64)(a0), (int)((int)(v1003)), (__int64)(v1006), (__int64)(v1007));
            return;
        }
    }
    L140e6320b:;
    return;
}
}   // namespace f4m_140e631c0

// @f4 0x140e63220
namespace f4m_140e63220 {
class LipSynchAnim;
class TESTopic;
class TESIdleForm;
class BGSSoundDescriptorForm;
struct BSSoundHandle {
  unsigned iSoundID;
  bool bAssumeSuccess;
  unsigned char eState;
};
class DialogueItem {
public:
  char responseState[32];
  TESTopic *pTopic;
};
class DialogueResponse {
public:
  char emotionData[24];
  BSFixedString strVoice;
  TESIdleForm *pSpeakerIdle, *pListenIdle;
  BGSSoundDescriptorForm *pVoiceSound;
  bool bUseEmotion, bSoundLip, bEndonSceneEnd;
};
struct LipEntry {
  unsigned NameID[3];
  volatile unsigned Ctrl;
  void *pStream;
  LipEntry *pNext;
  LipSynchAnim *Data;
};
struct LipQueue {
  LipEntry *queueEntries[3];
};
extern void FUN_140011ed0(LipQueue *, LipEntry *);
struct ReleaseQueue {
  LipQueue Buckets[2];
  volatile unsigned uiStep;
  void Push(LipEntry *p, unsigned delay) {
    delay += uiStep;
    delay &= 1;
    FUN_140011ed0(&Buckets[delay], p);
  }
};
struct LipDatabase {
  char cache[0x2700];
  ReleaseQueue releaseQueue;
};
extern LipDatabase *DAT_1458d0790;
extern bool FUN_141b6e100(LipEntry *);

extern void FUN_140ddd590(LipEntry **, LipEntry *const *);
struct LipHandle {
  LipEntry *entry;
  LipHandle() : entry(0) {}
  bool operator!=(const LipHandle &other) const { return entry != other.entry; }
  LipHandle(const LipHandle &rhs) : entry(0) {
    FUN_140ddd590(&entry, &rhs.entry);
  }
  static void Release(LipEntry *p) {
    if (p) {
      LipDatabase *db = DAT_1458d0790;
      if (FUN_141b6e100(p))
        db->releaseQueue.Push(p, 1);
    }
  }
  ~LipHandle() { Release(entry); }
  bool Pending() const {
    if (!entry)
      return false;
    unsigned state = entry->Ctrl & 0x70000000;
    return state == 0x10000000 || state == 0x20000000;
  }
  bool Loaded() const {
    if (!entry)
      return false;
    unsigned state = entry->Ctrl & 0x70000000;
    return state == 0x30000000 || state == 0x40000000;
  }
};
struct HighProcessData {
  void *NonMorphChannelsInstance;
  char trackingState[0x26c - 8];
  unsigned uiEyeTrackHandle;
  char soundState[0x3cc - 0x270];
  BSSoundHandle SoundHandle[2];
  char dialogueState[0x438 - 0x3dc];
  DialogueItem *pGreetTopic;
  char resources[0x4a0 - 0x440];
  LipHandle hLipSynchAnim;
  char lipState[0x56c - 0x4a8];
  bool bProcessGreetSayTo;
  char greetState[3];
  bool bGreetingFlag;
};
class BSFaceGenAnimationData {
public:
  char animationState[0x2c8];
  BSSoundHandle hCurrentSound;
};
extern LipSynchAnim const *FUN_140e63150(HighProcessData &);
extern bool DAT_1437926e8;
extern const char *FUN_141b41fe0(const BSFixedString *);
extern void FUN_140d93b00(Actor *, const char *, bool);
extern void FUN_1409c0360(unsigned, float);
extern bool FUN_140e358c0(AIProcess *, Actor &, bool, bool);
class SpeakingActor : public Actor {
public:
  BSSoundHandle FUN_140da9650(const BGSSoundDescriptorForm &, bool);
};
extern bool FUN_140d93cd0(Actor *, TESIdleForm *, const char *);
extern void FUN_140668e70(BSFaceGenAnimationData *, LipHandle &);
extern void FUN_140e631c0(HighProcessData &, Actor &);
extern void FUN_1409c45e0(void **, const LipHandle &, BSSoundHandle);
extern void FUN_14047f6e0(TESObjectREFR *, TESTopic *);
extern void FUN_14047f6b0(TESObjectREFR *, DialogueItem *,
                          const class BGSSoundOutput *,
                          const class BGSSoundCategory *);
// src: PC_PDB_2019 0x140e63220
void PlaySoundFile(HighProcessData &arData, DialogueResponse *apResponse,
                   Actor *apActor, BSFaceGenAnimationData *apFaceAnimData) throw() {
  if (!apResponse || !apActor)
    return;
  if (apResponse->bSoundLip && !arData.hLipSynchAnim.Pending() &&
      !FUN_140e63150(arData)) {
    bool queue = DAT_1437926e8;
    FUN_140d93b00(apActor, FUN_141b41fe0(&apResponse->strVoice), queue);
    arData.bGreetingFlag = true;
  }
  if (apResponse->bSoundLip &&
      !(arData.hLipSynchAnim.Loaded() && arData.hLipSynchAnim.entry &&
        arData.hLipSynchAnim.entry->Data) &&
      arData.hLipSynchAnim.Pending())
    return;
  *reinterpret_cast<unsigned *>(apActor->m_uFlags) &= ~128u;
  FUN_1409c0360(arData.uiEyeTrackHandle, 3.5f);
  FUN_140e358c0(apActor->pCurrentProcess, *apActor, false, true);
  BSSoundHandle hhandle = static_cast<SpeakingActor *>(apActor)->FUN_140da9650(
      *apResponse->pVoiceSound, true);
  arData.SoundHandle[0] = hhandle;
  FUN_140d93cd0(apActor, apResponse->pSpeakerIdle,
                FUN_141b41fe0(&apResponse->strVoice));
  if (arData.hLipSynchAnim != LipHandle()) {
    if (apFaceAnimData) {
      LipHandle hanim(arData.hLipSynchAnim);
      FUN_140668e70(apFaceAnimData, hanim);
      apFaceAnimData->hCurrentSound = hhandle;
    } else {
      FUN_140e631c0(arData, *apActor);
      if (arData.NonMorphChannelsInstance) {
        LipHandle hanim(arData.hLipSynchAnim);
        FUN_1409c45e0(&arData.NonMorphChannelsInstance, hanim, hhandle);
      }
    }
  }
  arData.bGreetingFlag = true;
  apActor->cSoundCallBackSet = 3;
  if (arData.bProcessGreetSayTo) {
    FUN_14047f6e0(apActor, arData.pGreetTopic->pTopic);
    FUN_14047f6b0(apActor, arData.pGreetTopic, 0, 0);
    arData.bProcessGreetSayTo = false;
  }
}
}   // namespace f4m_140e63220

// @f4 0x140e634a0
namespace f4m_140e634a0 {
extern long DAT_145ac7510;
extern unsigned char DAT_145ac7449;
extern unsigned char DAT_143794c98;

struct HighProcessData
{
    unsigned char pad00[0x598];
    unsigned char bCanDoGreetingIdleChatter;
};

class AIProcessUtils
{
public:
    static bool UpdateCanDoGreetingIdleChatter(HighProcessData* apHigh);
};

// src: PC_PDB_2019 0x140e634a0
bool AIProcessUtils::UpdateCanDoGreetingIdleChatter(HighProcessData* apHigh)
{
    bool result;

    result = false;
    if (apHigh)
    {
        if (apHigh->bCanDoGreetingIdleChatter)
        {
            if (_InterlockedExchangeAdd(&DAT_145ac7510, 1) + 1 == 1)
            {
                apHigh->bCanDoGreetingIdleChatter = 0;
                result = true;
            }
            else
            {
                DAT_145ac7449 = 1;
                _InterlockedDecrement(&DAT_145ac7510);
            }
        }
        else if (DAT_143794c98)
        {
            if (_InterlockedExchangeAdd(&DAT_145ac7510, 1) + 1 == 1)
            {
                apHigh->bCanDoGreetingIdleChatter = 0;
                result = true;
            }
            else
            {
                apHigh->bCanDoGreetingIdleChatter = 1;
                DAT_145ac7449 = 1;
                _InterlockedDecrement(&DAT_145ac7510);
            }
        }
    }
    return result;
}
}   // namespace f4m_140e634a0

// @f4 0x140e63520
namespace f4m_140e63520 {
class BSScrapArrayAllocator {
public:
    void Deallocate() throw();
    void* heap;
    void** data;
    uint32_t capacity;
};

struct ScrapPtrArray_140e63520 : BSScrapArrayAllocator {
    BSTArrayBase entries;
};

struct Owner_140e63520;

void FUN_141b10d00(BSTArrayBase*) throw();
void FUN_141b10d50(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor&, uint32_t, uint32_t) throw();
void FUN_141b10fc0(BSTArrayBase*) throw();
void FUN_140e85020(Owner_140e63520* self, ScrapPtrArray_140e63520* found) throw();
bool FUN_140f91b80(Owner_140e63520* self, void* a, const uint32_t* mode, ScrapPtrArray_140e63520* found, void* b, void* c, void* d) throw();

bool FUN_140e63520(Owner_140e63520* self, void* a, void* b, void* c, void* d)
{
    ScrapPtrArray_140e63520 found;
    found.heap = 0;
    found.data = 0;
    found.capacity = 0;
    FUN_141b10d00(&found.entries);
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&found);
        FUN_141b10d50(&found.entries, allocate, 2, 8);
    }
    FUN_140e85020(self, &found);
    uint32_t mode = 1;
    bool result = FUN_140f91b80(self, a, &mode, &found, b, c, d);
    if (found.data)
    {
        found.Deallocate();
        found.entries.size = 0;
    }
    FUN_141b10fc0(&found.entries);
    return result;
}
}   // namespace f4m_140e63520

// @f4 0x140e63620
namespace f4m_140e63620 {
struct IO_TASK_PRIORITY;
struct SubGraphHandleArray;
struct SubgraphIdArray;

// src: PDB 1.10.155
struct BSAnimationGraphManager
{
    void* _vftable;          // +0
    volatile long refCount;  // +8
};

// src: PDB 1.10.155
struct AnimGraphManagerPtr
{
    BSAnimationGraphManager* pPtr;  // +0
};

// IAnimationGraphManagerHolder interface subobject.  src: PDB 1.10.155
struct IAnimationGraphManagerHolder
{
    void* _vftable;  // +0
};

// The holder interface subobject sits at offset 0x48.  src: PDB 1.10.155
struct Actor
{
    char pad[0x48];
    IAnimationGraphManagerHolder holder;  // +0x48
};

bool FUN_140e63520(const Actor* arActorC, const BSAnimationGraphManager* arManagerC,
                   const IO_TASK_PRIORITY* arePriorityC,
                   SubGraphHandleArray* arSubGraphHandle, SubgraphIdArray* arSubGraphID);

// RequestWeaponSubGraph  src: PDB 1.10.155
bool FUN_140e63620(const Actor* arActorC, const IO_TASK_PRIORITY* arePriorityC,
                   SubGraphHandleArray* arSubGraphHandle, SubgraphIdArray* arSubGraphID)
{
    AnimGraphManagerPtr spmanager;
    spmanager.pPtr = nullptr;

    void** table = (void**)arActorC->holder._vftable;
    bool succeeded = ((bool (*)(const IAnimationGraphManagerHolder*, AnimGraphManagerPtr*))table[4])(
                         &arActorC->holder, &spmanager)
                  && FUN_140e63520(arActorC, spmanager.pPtr, arePriorityC, arSubGraphHandle, arSubGraphID);

    BSAnimationGraphManager* pPtr = spmanager.pPtr;
    if (pPtr != nullptr && _InterlockedDecrement(&pPtr->refCount) == 0)
    {
        void** releaseTable = (void**)pPtr->_vftable;
        ((void (*)(BSAnimationGraphManager*, int))releaseTable[0])(pPtr, 1);
    }
    return succeeded;
}
}   // namespace f4m_140e63620

// @f4 0x140e636c0
namespace f4m_140e636c0 {
struct QueryContext;
struct QueryKey;
struct QueryFilter;
struct QueryVisitor;
struct QueryOptions;

struct ResultArray
{
    void* allocator;
    void* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    ResultArray();
    void Release();
};

void FUN_141b10d00(uint32_t* count);
void FUN_141b10fc0(uint32_t* count);
void FUN_141b114b0(ResultArray* results);
bool FUN_140f91b80(QueryContext* context, const QueryKey* key,
                   uint32_t* resultCount, ResultArray* results,
                   const QueryFilter* filter, QueryVisitor* visitor,
                   const QueryOptions* options);

inline ResultArray::ResultArray() : allocator(0), entries(0), capacity(0)
{
    FUN_141b10d00(&count);
}

inline void ResultArray::Release()
{
    if (entries)
    {
        FUN_141b114b0(this);
        count = 0;
    }
    FUN_141b10fc0(&count);
}

bool FUN_140e636c0(QueryContext* context, const QueryKey* key,
                   const QueryFilter* filter, QueryVisitor* visitor,
                   const QueryOptions* options)
{
    ResultArray results;
    uint32_t resultCount = 0;
    const bool found = FUN_140f91b80(context, key, &resultCount, &results,
                                     filter, visitor, options);
    results.Release();
    return found;
}
}   // namespace f4m_140e636c0

// @f4 0x140e63780
namespace f4m_140e63780 {
char FUN_140e636c0(int64_t, uint64_t *, uint64_t, uint64_t, uint64_t);

inline void decref_18(int * v1, uint64_t * home_8)
{
    if (_InterlockedDecrement((long *)&*v1) == 0) {
        (*(void (**)(uint64_t *, uint64_t))*home_8)(home_8,1);
    }
}

bool FUN_140e63780(int64_t a1,uint64_t a2,uint64_t a3,uint64_t a4)
{
    int *v1;
    char v2;
    bool v3;
    uint64_t *home_8;

    home_8 = (uint64_t *)0x0;
    v2 = (*(char (**)(int64_t, uint64_t * *))(*(int64_t *)(a1 + 0x48) + 0x20))(a1 + 0x48,&home_8);
    if (v2 != '\0') {
        v2 = FUN_140e636c0(a1,home_8,a2,a3,a4);
        if (v2 != '\0') {
            v3 = 1;
            goto LAB_140e637df;
        }
    }
    v3 = 0;
LAB_140e637df:
    if (home_8 != (uint64_t *)0x0) {
        v1 = (int *)(home_8 + 1);
        decref_18(v1, home_8);
    }
    return v3;
}
}   // namespace f4m_140e63780

// @f4 0x140e63990
namespace f4m_140e63990 {
struct FUN_140e63990_List {
    uint8_t base[0x18];
    uint32_t count;
};

struct FUN_140e63990_Owner {
    uint8_t base[0xb8];
    void* source;
};

uint32_t FUN_1400f8b00(void* manager, void* source, int flags);
bool FUN_140f91e50(FUN_140e63990_Owner* owner, FUN_140e63990_List* list, uint32_t* value);

extern void* DAT_145aa4288;

// Looks up a value for the owner's source and hands it, with the list, to the next stage; false when the list is empty.
bool FUN_140e63990(FUN_140e63990_Owner* owner, FUN_140e63990_List* list)
{
    uint32_t value = FUN_1400f8b00(DAT_145aa4288, owner->source, 0);
    if (list->count && FUN_140f91e50(owner, list, &value)) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e63990

// @f4 0x140e63ba0
namespace f4m_140e63ba0 {
extern "C" void FUN_140e679c0(void* self, void* out);
extern "C" void FUN_140e67880(void* self, void* out);

struct FUN_140e63ba0_Struct {
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" int FUN_140e63ba0(FUN_140e63ba0_Struct* self, FUN_140e63ba0_Struct* other)
{
    uint64_t value = self->unk00;
    void* p = reinterpret_cast<void*>(other->unk00);
    if (p != nullptr) {
        FUN_140e679c0(p, &value);
    }
    void* q = reinterpret_cast<void*>(other->unk08);
    if (q != nullptr) {
        FUN_140e67880(q, &value);
    }
    return 1;
}
}   // namespace f4m_140e63ba0

// @f4 0x140e63c00
namespace f4m_140e63c00 {
// src: PC_PDB_2019 0x140e63c00
// An animation-event sink: forward "*.something" events to the animation
// system's sinks when the actor's graph manager is available.

extern BSFixedString DAT_1458d5420;
extern BSFixedString DAT_1458d5428;

struct BSTSmartPointerIntrusiveRefCount {};

class BSAnimationGraphManager {
public:
    virtual void Release(int) = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual bool GetGraphManager(void*& out) = 0;
    long refCount;
};

template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
    T* ptr;
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer() {
        BSAnimationGraphManager* p = ptr;
        if (p && _InterlockedDecrement((long*)&p->refCount) == 0)
            p->Release(1);
    }
};

typedef BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> GraphManagerPtr;

struct GraphHolder {
    virtual void Reserved0() {}
    virtual void Reserved1() {}
    virtual void Reserved2() {}
    virtual void Reserved3() {}
    virtual bool GetGraphManager(GraphManagerPtr& out) { return false; }
};

class TESObjectREFR {
public:
    char reserved[0x48];
    GraphHolder holder;
};

namespace BGSAnimationSystemUtils {
    bool NotifySinksAnimEvent(const GraphManagerPtr& sp,
                              const char* a, const char* b,
                              const TESObjectREFR* refr);
}

struct FUN_140e63c00 {
    TESObjectREFR* refr;
    __declspec(nothrow) int operator()(const BSFixedString& arEventName, int formal) const;
};

__declspec(nothrow) int FUN_140e63c00::operator()(const BSFixedString& arEventName, int formal) const
{
    const char* dot = strchr(arEventName.QString(), '.');
    if (dot) {
    const char* prefix = DAT_1458d5420.QString();
    const char* name = arEventName.QString();
    if (!_strnicmp(name, prefix, DAT_1458d5420.QLength())) {
        GraphManagerPtr spgraphManager;
        if (refr->holder.GetGraphManager(spgraphManager)) {
            BGSAnimationSystemUtils::NotifySinksAnimEvent(spgraphManager,
                DAT_1458d5420.QString(), dot + 1, refr);
            BGSAnimationSystemUtils::NotifySinksAnimEvent(spgraphManager,
                DAT_1458d5428.QString(), dot + 1, refr);
        }
    }
    }
    return 1;
}
}   // namespace f4m_140e63c00

// @f4 0x140e63d10
namespace f4m_140e63d10 {
// Array stand-ins as in the submitted sibling 0x140e63e80 (IsWeaponAnimationChangeNecessary, same unit) and
// submitted/0x140f91980 (same BGSAnimationSystemUtils family).
class Actor;
class IKeywordFormBase;
struct SubgraphIdentifier {
  unsigned __int64 value;
  bool operator==(const SubgraphIdentifier &rhs) const { return value == rhs.value; }
};
namespace BGSAnimationSubGraphDataSingleton {
enum Role { kRole0, kRole1 };
}

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned capacity : 31;
  unsigned local : 1;
  union {
    void *heap;
    char buffer[16];
  };
};

extern void FUN_141b10d00(BSTArrayBase *self) throw();
extern void FUN_141b10fc0(BSTArrayBase *self) throw();
extern void FUN_141b11be0(BSTSmallArrayHeapAllocatorCore *self) throw();
extern void FUN_141b114b0(BSScrapArrayAllocator *self) throw();

template <class T> struct BSScrapArray {
  BSScrapArrayAllocator a;
  BSTArrayBase b;
  BSScrapArray() throw() {
    a.heap = 0;
    a.data = 0;
    a.capacity = 0;
    FUN_141b10d00(&b);
  }
  ~BSScrapArray() throw() {
    if (a.data) {
      FUN_141b114b0(&a);
      b.size = 0;
    }
    FUN_141b10fc0(&b);
  }
};

template <class T, unsigned N> struct BSTSmallArray {
  BSTSmallArrayHeapAllocatorCore a;
  BSTArrayBase b;
  BSTSmallArray() throw() {
    a.capacity = 0;
    a.local = 1;
    FUN_141b10d00(&b);
  }
  ~BSTSmallArray() throw() {
    if (a.local ? static_cast<void *>(a.buffer) : a.heap) {
      FUN_141b11be0(&a);
      b.size = 0;
    }
    FUN_141b10fc0(&b);
  }
  unsigned int size() const { return b.size; }
  T &operator[](unsigned int aiIndex) {
    return static_cast<T *>(a.local ? static_cast<void *>(a.buffer) : a.heap)[aiIndex];
  }
};

// The element access the listing calls out of line (folded with BSTArray<DEFAULT_OBJECT,
// BSTSmallArrayHeapAllocator<8> >::operator[]); body as proven EQUAL at its own address for submitted/0x140e63e80.
// The game keeps subGraphIDs' size, heap pointer and flags in registers across the calls, which needs its body.
// @f4-second-body 0x140e6aaf0
const SubgraphIdentifier &FUN_140e6aaf0(const BSTSmallArray<SubgraphIdentifier, 2> *self, unsigned int aiIndex) {
  return static_cast<const SubgraphIdentifier *>(
      self->a.local ? static_cast<const void *>(self->a.buffer) : self->a.heap)[aiIndex];
}

extern void FUN_140f91d20(const Actor &arActorC, const BGSAnimationSubGraphDataSingleton::Role &areRole,
                          const BSScrapArray<const IKeywordFormBase *> &arTargetA,
                          BSTSmallArray<SubgraphIdentifier, 2> &arSubGraphIDA) throw();

// src: PC_PDB_2019 `anonymous namespace'::IsDefaultAnimationChangeNecessary (AIProcess_High.cpp); named FUN_ because
// an anonymous-namespace definition nothing calls is not emitted
bool FUN_140e63d10(const Actor &arActor, const BSTSmallArray<SubgraphIdentifier, 2> &arCompareSubGraphID) {
  BSScrapArray<const IKeywordFormBase *> targetKeywordBaseA;
  BSTSmallArray<SubgraphIdentifier, 2> subGraphIDs;
  BGSAnimationSubGraphDataSingleton::Role role = BGSAnimationSubGraphDataSingleton::kRole0;
  FUN_140f91d20(arActor, role, targetKeywordBaseA, subGraphIDs);  // BGSAnimationSystemUtils::GatherAnimationSubGraph
  bool bsame = false;
  if (subGraphIDs.size() == arCompareSubGraphID.size()) {
    bsame = true;
    for (unsigned int i = 0; i < arCompareSubGraphID.size() && bsame; ++i) {
      bsame = false;
      for (unsigned int j = 0; j < subGraphIDs.size() && !bsame; ++j)
        bsame = FUN_140e6aaf0(&arCompareSubGraphID, i) == subGraphIDs[j];  // arCompareSubGraphID[i]
    }
  }
  return !bsame;
}
}   // namespace f4m_140e63d10

// @f4 0x140e63e80
namespace f4m_140e63e80 {
// Array stand-ins as in the verified sibling submitted/0x140f91980 (same BGSAnimationSystemUtils family).
class Actor;
class IKeywordFormBase;
struct SubgraphIdentifier {
  unsigned __int64 value;
  bool operator==(const SubgraphIdentifier &rhs) const { return value == rhs.value; }
};
namespace BGSAnimationSubGraphDataSingleton {
enum Role { kRole0, kRole1 };
}

extern const void *DAT_142c49db8[];  // BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vtable

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned capacity : 31;
  unsigned local : 1;
  union {
    void *heap;
    char buffer[16];
  };
};

struct ScrapFunctor {
  const void *const *vtable;
  void *allocator;
};

extern void FUN_141b10d00(BSTArrayBase *self) throw();
extern void FUN_141b10fc0(BSTArrayBase *self) throw();
extern bool FUN_141b10d50(BSTArrayBase *self, ScrapFunctor &arFunctor, unsigned int auiReserveSize,
                          unsigned int auiElemSize) throw();
extern void FUN_141b11be0(BSTSmallArrayHeapAllocatorCore *self) throw();
extern void FUN_141b114b0(BSScrapArrayAllocator *self) throw();

template <class T> struct BSScrapArray {
  BSScrapArrayAllocator a;
  BSTArrayBase b;
  BSScrapArray(unsigned int auiReserveSize) throw() {
    a.heap = 0;
    a.data = 0;
    a.capacity = 0;
    FUN_141b10d00(&b);
    ScrapFunctor f;
    f.vtable = DAT_142c49db8;
    f.allocator = &a;
    FUN_141b10d50(&b, f, auiReserveSize, sizeof(T));
  }
  ~BSScrapArray() throw() {
    if (a.data) {
      FUN_141b114b0(&a);
      b.size = 0;
    }
    FUN_141b10fc0(&b);
  }
};

template <class T, unsigned N> struct BSTSmallArray {
  BSTSmallArrayHeapAllocatorCore a;
  BSTArrayBase b;
  BSTSmallArray() throw() {
    a.capacity = 0;
    a.local = 1;
    FUN_141b10d00(&b);
  }
  ~BSTSmallArray() throw() {
    if (a.local ? static_cast<void *>(a.buffer) : a.heap) {
      FUN_141b11be0(&a);
      b.size = 0;
    }
    FUN_141b10fc0(&b);
  }
  unsigned int size() const { return b.size; }
  T &operator[](unsigned int aiIndex) {
    return static_cast<T *>(a.local ? static_cast<void *>(a.buffer) : a.heap)[aiIndex];
  }
};

// The element access the listing calls out of line (folded with BSTArray<DEFAULT_OBJECT,
// BSTSmallArrayHeapAllocator<8> >::operator[]). Its body is in this unit as in the game's: cl's summary of it (reads
// only) is what lets the game keep subGraphIDs' size, heap pointer and flags in registers across the calls and into
// the destructor; with only a declaration every iteration reloads them.
// @f4-second-body 0x140e6aaf0
const SubgraphIdentifier &FUN_140e6aaf0(const BSTSmallArray<SubgraphIdentifier, 2> *self, unsigned int aiIndex) {
  return static_cast<const SubgraphIdentifier *>(
      self->a.local ? static_cast<const void *>(self->a.buffer) : self->a.heap)[aiIndex];
}

extern void FUN_140e85020(const Actor &arActor, BSScrapArray<const IKeywordFormBase *> &arKeywordBaseA) throw();
extern void FUN_140f91d20(const Actor &arActorC, const BGSAnimationSubGraphDataSingleton::Role &areRole,
                          const BSScrapArray<const IKeywordFormBase *> &arTargetA,
                          BSTSmallArray<SubgraphIdentifier, 2> &arSubGraphIDA) throw();

// src: PC_PDB_2019 `anonymous namespace'::IsWeaponAnimationChangeNecessary (AIProcess_High.cpp); named FUN_ because
// an anonymous-namespace definition nothing calls is not emitted
bool FUN_140e63e80(const Actor &arActor, const BSTSmallArray<SubgraphIdentifier, 2> &arCompareSubGraphID) {
  BSScrapArray<const IKeywordFormBase *> targetKeywordBaseA(2);
  FUN_140e85020(arActor, targetKeywordBaseA);  // MiddleHighUtil::AddActorWeaponsToTargetKeywords
  BSTSmallArray<SubgraphIdentifier, 2> subGraphIDs;
  BGSAnimationSubGraphDataSingleton::Role role = BGSAnimationSubGraphDataSingleton::kRole1;
  FUN_140f91d20(arActor, role, targetKeywordBaseA, subGraphIDs);  // BGSAnimationSystemUtils::GatherAnimationSubGraph
  bool bsame = false;
  if (subGraphIDs.size() == arCompareSubGraphID.size()) {
    bsame = true;
    for (unsigned int i = 0; i < arCompareSubGraphID.size() && bsame; ++i) {
      bsame = false;
      for (unsigned int j = 0; j < subGraphIDs.size() && !bsame; ++j)
        bsame = FUN_140e6aaf0(&arCompareSubGraphID, i) == subGraphIDs[j];  // arCompareSubGraphID[i]
    }
  }
  return !bsame;
}
}   // namespace f4m_140e63e80
