// Functions of bsanimation/BSAnimationGraphManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <emmintrin.h>
#include <atomic>
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include <new>
#include "NiObject.h"
#include <stdint.h>
#include <stdlib.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "shared/BSTArrayIterator.h"
#include "shared/Container.h"
#include "shared/Cursor.h"
#include "shared/EntryManager.h"
#include "shared/FactoryMapEntry.h"
#include "shared/HandleOwner.h"
#include "shared/IBSTCreator.h"
#include "shared/ManagedObject.h"
#include "shared/TableEntry.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "BSTArray_inst.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTEventSink.h"
#include "shared/RefObj.h"
#include "shared/SmartPtr.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/BSAnimationGraphChannel.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/ScrapHeap.h"
#include "types/BSAnimationGraphLoadScrapper.h"
#include "BSTSingletonImplicit.h"
#include "shared/RefObject.h"
#include "enums/BSContainer.h"

// @f4 0x141607a50  bsanimation/BSAnimationGraphManager.cpp:60
namespace ns_BSAnimationGraphManager_ctor {
struct BSSpinLock
{
    union
    {
        struct
        {
            volatile uint32_t a;
            volatile uint32_t b;
        };
        volatile uint64_t both;
    };
};

struct BSAnimationGraphManager
{
    void* m0;
    volatile int m8;
    uint8_t padc[0x4];
    unsigned char m10;
    uint8_t pad11[0xf];
    unsigned char m20;
    uint8_t pad21[0x7];
    unsigned char m28;
    uint8_t pad29[0xf];
    unsigned char m38;
    uint8_t pad39[0x7];
    unsigned int m40;
    uint8_t pad44[0xc];
    unsigned char m50;
    uint8_t pad51[0x7];
    unsigned char m58;
    uint8_t pad59[0xf];
    unsigned char m68;
    uint8_t pad69[0x7];
    unsigned char m70;
    uint8_t pad71[0xf];
    unsigned char m80;
    uint8_t pad81[0x7];
    unsigned char m88;
    uint8_t pad89[0x3f];
    BSSpinLock slUpdateLock;
    BSSpinLock slDependentManagerLock;
    void* md8;
};

extern unsigned char BSAnimationGraphManager_vftable[];
void BSAnimationGraphVariableCache_ctor(void*, void*, int);
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void* BSAnimationGraphManager_ctor(BSAnimationGraphManager* apArg1)
{
    int zero = 0;
    apArg1->m8 = zero;
    apArg1->m0 = BSAnimationGraphManager_vftable;
    BSTArrayHeapAllocator_ctor((uint8_t*)apArg1 + 0x10);
    BSTArrayBase_ctor((uint8_t*)apArg1 + 0x20);
    BSTArrayHeapAllocator_ctor((uint8_t*)apArg1 + 0x28);
    BSTArrayBase_ctor((uint8_t*)apArg1 + 0x38);
    apArg1->m40 = 0x80000000;
    BSTArrayBase_ctor((uint8_t*)apArg1 + 0x50);
    BSTArrayHeapAllocator_ctor((uint8_t*)apArg1 + 0x58);
    BSTArrayBase_ctor((uint8_t*)apArg1 + 0x68);
    BSTArrayHeapAllocator_ctor((uint8_t*)apArg1 + 0x70);
    BSTArrayBase_ctor((uint8_t*)apArg1 + 0x80);
    BSAnimationGraphVariableCache_ctor((uint8_t*)apArg1 + 0x88, (uint8_t*)apArg1 + 0xc8, zero);
    apArg1->slUpdateLock.a = zero;
    apArg1->slUpdateLock.b = zero;
    (void)apArg1->slUpdateLock.both;
    apArg1->slDependentManagerLock.a = zero;
    apArg1->slDependentManagerLock.b = zero;
    (void)apArg1->slDependentManagerLock.both;
    apArg1->md8 = 0;
    return apArg1;
}
}   // namespace ns_BSAnimationGraphManager_ctor

// @f4 0x141607b30  bsanimation/BSAnimationGraphManager.cpp:67
namespace ns_BSAnimationGraphManager_ctor_BSTObjectArena {
extern unsigned char BSAnimationGraphManager_vftable[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void BSTEventSource_BSAnimationGraphEvent_RegisterSink(void*, void*);
void BSAnimationGraphVariableCache_ctor(void*, void*, int);
void BSAnimationGraphVariableCache_SetAnimationGraph(void*, void*);
void BSTObjectArena_CopyTo_BSTSmartPointer(void*, void*);

struct BSAnimationGraphManager {
    void* vtbl;
    uint32_t refCount;
    uint32_t pad0c;
    uint8_t spBoundChannelA[0x18];
    uint8_t spBumpedChannelA[0x18];
    uint32_t spGraphAFlag;
    void* spGraphAData;
    uint32_t spGraphASize;
    uint32_t pad54;
    uint8_t spSubManagersA[0x18];
    uint8_t EventQueueA[0x18];
    uint8_t VariableCache[0x40];
    union {
        BSSpinLock slUpdateLock;
        volatile uint64_t slUpdateLockBits;
    };
    union {
        BSSpinLock slDependentManagerLock;
        volatile uint64_t slDependentManagerLockBits;
    };
    uint32_t uiActiveGraph;
    uint32_t uiGenerateDepth;
};

BSAnimationGraphManager* BSAnimationGraphManager_ctor_BSTObjectArena(BSAnimationGraphManager* p, void* aspAnimGraphA, int aiVariableCacheSize)
{
    p->refCount = 0;
    (&p->vtbl)[0] = BSAnimationGraphManager_vftable;
    BSTArrayHeapAllocator_ctor((uint8_t*)p + 0x10);
    BSTArrayBase_ctor((uint8_t*)p + 0x20);
    BSTArrayHeapAllocator_ctor((uint8_t*)p + 0x28);
    BSTArrayBase_ctor((uint8_t*)p + 0x38);
    p->spGraphAFlag = 0x80000000;
    BSTArrayBase_ctor((uint8_t*)p + 0x50);
    BSTArrayHeapAllocator_ctor((uint8_t*)p + 0x58);
    BSTArrayBase_ctor((uint8_t*)p + 0x68);
    BSTArrayHeapAllocator_ctor((uint8_t*)p + 0x70);
    BSTArrayBase_ctor((uint8_t*)p + 0x80);
    BSAnimationGraphVariableCache_ctor((uint8_t*)p + 0x88, &p->slUpdateLock, aiVariableCacheSize);
    p->slUpdateLock.owningThread = 0;
    p->slUpdateLock.lockCount = 0;
    p->slUpdateLockBits;
    p->slDependentManagerLock.owningThread = 0;
    p->slDependentManagerLock.lockCount = 0;
    p->slDependentManagerLockBits;
    *(uint64_t*)((uint8_t*)p + 0xd8) = 0;
    BSTObjectArena_CopyTo_BSTSmartPointer(aspAnimGraphA, (uint8_t*)p + 0x40);
    void** slot = (void**)((uint8_t*)p + 0x48);
    void* arr = slot;
    if ((p->spGraphAFlag & 0x80000000) == 0)
        arr = *slot;
    uint32_t idx = p->uiActiveGraph;
    void* graph = *(void**)((uint8_t*)arr + (uint64_t)idx * 8);
    BSTEventSource_BSAnimationGraphEvent_RegisterSink((uint8_t*)graph + 0x68, p);
    void* elem = slot;
    if ((p->spGraphAFlag & 0x80000000) == 0)
        elem = *slot;
    BSAnimationGraphVariableCache_SetAnimationGraph((uint8_t*)p + 0x88, (uint8_t*)elem + (uint64_t)p->uiActiveGraph * 8);
    return p;
}
}   // namespace ns_BSAnimationGraphManager_ctor_BSTObjectArena

// @f4 0x141607e40  bsanimation/BSAnimationGraphManager.cpp:94
namespace ns_BSAnimationGraphManager_Activate {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Obj_1607e40 {
    uint8_t unk00[0x40];
    uint32_t capacity;
    uint32_t unk44;
    void* items[1];
    uint32_t size;
    uint8_t unk54[0xc8 - 0x54];
    BSSpinLock lock;
    uint8_t unkD0[8];
    uint32_t idx;

    void* at(uint32_t i) {
        void** buf = (capacity >> 31) ? items : static_cast<void**>(items[0]);
        return buf[i];
    }
};

extern "C" uint8_t __fastcall BShkbAnimationGraph_ActivateImpl(void* item);

uint8_t __fastcall LocalTarget(Obj_1607e40* self) {
    LockGuard guard(&self->lock);
    uint8_t ok = 1;
    if (self->size != 0) {
        if (self->at(self->idx) && BShkbAnimationGraph_ActivateImpl(self->at(self->idx))) {
            ok = 1;
        } else {
            ok = 0;
        }
    }
    return ok;
}
}   // namespace ns_BSAnimationGraphManager_Activate

// @f4 0x141607ee0  bsanimation/BSAnimationGraphManager.cpp:107
namespace ns_BSAnimationGraphManager_Deactivate {
// src: PC_PDB_2019 0x141607ee0 BSAnimationGraphManager::Deactivate (layout from disasm)
struct BShkbAnimationGraph;
bool BShkbAnimationGraph_DeactivateImpl(BShkbAnimationGraph* g, void* arg);
struct BSAnimationGraphManager {
  char pad0[0x40]; uint32_t smallCap; char pad1[4]; BShkbAnimationGraph** heapData; // 0x40 cap/flags, 0x48 data ptr (inline when flag set)
  uint32_t graphCount; char pad2[0xc8 - 0x54]; BSSpinLock lock; char pad4[0x8]; uint32_t activeIdx;
  bool Deactivate();
};
static inline BShkbAnimationGraph** SmallData(uint32_t cap, BShkbAnimationGraph** const* p) {
  if ((cap >> 31) != 0) return (BShkbAnimationGraph**)p;
  return *p;
}
bool BSAnimationGraphManager::Deactivate()
{
  BSSpinLock* l = &lock;
  l->Lock(0);
  bool result = true;
  if (graphCount != 0) {
    if (SmallData(smallCap, &heapData)[activeIdx] != 0) result = BShkbAnimationGraph_DeactivateImpl(SmallData(smallCap, &heapData)[activeIdx], 0);
  }
  if (l) l->Unlock();
  return result;
}
}   // namespace ns_BSAnimationGraphManager_Deactivate

// @f4 0x1416080d0  bsanimation/BSAnimationGraphManager.cpp:658
namespace ns_BSAnimationGraphManager_Update {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct IPostAnimationChannelUpdateFunctor {
    virtual void v0();
    virtual void v8();
};

struct BSAnimationUpdateData {
    uint8_t unk00[0x10];
    IPostAnimationChannelUpdateFunctor* pUpdateFunctor;
};

struct BSAnimationGraphManager {
    uint8_t unk00[0x10];
    uint8_t pUpdateFunctor[0x30];
    uint32_t capacity;
    uint32_t unk44;
    void* items[1];
    uint32_t spGraphA_iSize;
    uint8_t unk54[0xc8 - 0x54];
    BSSpinLock lock;
    uint8_t unkD0[8];
    uint32_t idx;

    void* at(uint32_t i) {
        void** buf = (capacity >> 31) ? items : static_cast<void**>(items[0]);
        return buf[i];
    }
};

extern "C" void __fastcall BSAnimationGraphManager_UpdateChannels(BSAnimationGraphManager* self);
extern "C" void __fastcall BShkbAnimationGraph_ReceiveChannelsImpl(void* item, void* pUpdateFunctor);
extern "C" void __fastcall BShkbAnimationGraph_UpdateImpl(void* item, BSAnimationUpdateData* arg);
extern "C" void __fastcall BSAnimationGraphManager_Generate(BSAnimationGraphManager* self);

void __fastcall LocalTarget(BSAnimationGraphManager* self, BSAnimationUpdateData* arUpdateData) {
    {
        LockGuard guard(&self->lock);
        BSAnimationGraphManager_UpdateChannels(self);
        BShkbAnimationGraph_ReceiveChannelsImpl(self->at(self->idx), self->pUpdateFunctor);
    }
    if (arUpdateData->pUpdateFunctor) {
        arUpdateData->pUpdateFunctor->v8();
    }
    {
        LockGuard guard(&self->lock);
        if (self->idx < self->spGraphA_iSize && self->at(self->idx)) {
            BShkbAnimationGraph_UpdateImpl(self->at(self->idx), arUpdateData);
        }
    }
    BSAnimationGraphManager_Generate(self);
}
}   // namespace ns_BSAnimationGraphManager_Update

// @f4 0x141608550  bsanimation/BSAnimationGraphManager.cpp:257
namespace ns_BSAnimationGraphManager_RegisterChannels {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

struct SpinLockScope
{
    BSSpinLock* lock;

    void Unlock()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
};

struct BSAnimationGraphChannel
{
    virtual ~BSAnimationGraphChannel();
    virtual void PollChannelUpdateImpl();
    virtual void ResetImpl();
};

struct ListenerArray : BSTArrayHeapAllocator, BSTArrayBase
{
    BSAnimationGraphChannel** begin() { return size == 0 ? 0 : static_cast<BSAnimationGraphChannel**>(data); }
    BSAnimationGraphChannel** end() { return size == 0 ? 0 : static_cast<BSAnimationGraphChannel**>(data) + size; }
};

struct BSAnimationGraphManager
{
    uint8_t unk00[0x10];
    ListenerArray spBoundChannelA;
    uint8_t unk28[0xa0];
    BSSpinLock lock;

    bool BSAnimationGraphManager_RegisterChannelsHelper_BSScrapArrayAllocator(void* item, bool force);
    bool BSAnimationGraphManager_RegisterChannels(void* item);
};

bool BSAnimationGraphManager::BSAnimationGraphManager_RegisterChannels(void* aspGraphChanA)
{
    BSSpinLock* spinLock = &lock;
    SpinLockScope scope = { spinLock };
    BSSpinLock_Lock(spinLock, 0);
    bool result = BSAnimationGraphManager_RegisterChannelsHelper_BSScrapArrayAllocator(aspGraphChanA, false);
    for (BSAnimationGraphChannel* listener : spBoundChannelA)
        listener->ResetImpl();
    scope.Unlock();
    return result;
}
}   // namespace ns_BSAnimationGraphManager_RegisterChannels

// @f4 0x141608610  bsanimation/BSAnimationGraphManager.cpp:275
namespace ns_BSAnimationGraphManager_IsChannelRegistered {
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

struct Map
{
    int Find_BSAnimationGraphChannel(void* key, uint32_t a, void (*fn)()) throw();
};

void ChannelFindFunctor() throw();

struct BSAnimationGraphManager
{
    bool BSAnimationGraphManager_IsChannelRegistered(void* key);

    char pad00[0x10];
    Map map;          // 0x10
    char pad11[0xc8 - 0x11];
    BSSpinLock lock;            // 0xc8
};

bool BSAnimationGraphManager::BSAnimationGraphManager_IsChannelRegistered(void* arChannelName)
{
    BSAutoLock guard(&lock);
    return map.Find_BSAnimationGraphChannel(arChannelName, 0, ChannelFindFunctor) != -1;
}
}   // namespace ns_BSAnimationGraphManager_IsChannelRegistered

// @f4 0x141608a80  bsanimation/BSAnimationGraphManager.cpp:347
namespace ns_BSAnimationGraphManager_AddDependentManager_bool {
struct BSAnimationGraphManager
{
    unsigned __int64 field00, field08;
    unsigned __int64 spBoundChannelA_pBuffer;
    bool AddDependentManager(void* const* object, bool enabled);
};
extern bool BSAnimationGraphManager_AddDependentManagerHelper_BSTArrayHeapAllocator(BSAnimationGraphManager* context, void* const* object, bool enabled, void* member);

bool BSAnimationGraphManager::AddDependentManager(void* const* aspGraphManager, bool abLinkChannelsC)
{
    return BSAnimationGraphManager_AddDependentManagerHelper_BSTArrayHeapAllocator(this, aspGraphManager, abLinkChannelsC, &spBoundChannelA_pBuffer);
}
}   // namespace ns_BSAnimationGraphManager_AddDependentManager_bool

// @f4 0x141608c80  bsanimation/BSAnimationGraphManager.cpp:516
// src: REASONED searches for the key after clearing the tag bit on each stored value.
bool ContainsUntaggedKeyAt58(const uintptr_t* fields, const uintptr_t* key) {
    uint32_t result = UINT32_MAX;
    for (uint32_t i = 0; i < static_cast<uint32_t>(fields[13]) && result == UINT32_MAX; ++i) {
        const uintptr_t* data = reinterpret_cast<const uintptr_t*>(fields[11]);
        if (*key == (data[static_cast<size_t>(i)] & ~uintptr_t(1))) {
            result = i;
        }
    }
    return result != UINT32_MAX;
}

// @f4 0x141608ce0  bsanimation/BSAnimationGraphManager.cpp:366
namespace ns_BSAnimationGraphManager_RemoveDependentManager {
struct BSAnimationGraphManager
{
    unsigned __int64 field00, field08;
    unsigned __int64 spBoundChannelA_pBuffer;
    bool RemoveDependentManager(void* const* object);
};
extern bool BSAnimationGraphManager_RemoveDependentManagerHelper(BSAnimationGraphManager* context, void* const* object, void* member);

bool BSAnimationGraphManager::RemoveDependentManager(void* const* aspGraphManager)
{
    return BSAnimationGraphManager_RemoveDependentManagerHelper(this, aspGraphManager, &spBoundChannelA_pBuffer);
}
}   // namespace ns_BSAnimationGraphManager_RemoveDependentManager

// @f4 0x141609270  bsanimation/BSAnimationGraphManager.cpp:469
struct BSAnimationGraphManager;

void BSAnimationGraphManager_SendEventToSubManagers(BSAnimationGraphManager* self, void* data);

int BSAnimationGraphManager_ProcessEvent(BSAnimationGraphManager* self, char* data)
{
    BSAnimationGraphManager_SendEventToSubManagers(self, data + 8);
    return false;
}

// @f4 0x141609290  bsanimation/BSAnimationGraphManager.cpp:477
namespace ns_BSAnimationGraphManager_SendEventToSubManagers {
struct BSAnimationGraphManager {
    virtual ~BSAnimationGraphManager() throw();
};

void BSSpinLock_Lock(__int64, int) throw();
unsigned int BSAnimationGraphManager_ProcessGraphEvent(__int64, __int64) throw();
void BSTEventSource_BSActiveGraphIfInactiveEvent_Notify(__int64, __int64) throw();

extern __declspec(thread) int etMemContextS; struct Smc_etMemContextS { int saved; Smc_etMemContextS(int c) throw() : saved(etMemContextS) { etMemContextS = c; } ~Smc_etMemContextS() throw() { etMemContextS = saved; } }; inline void* operator new(unsigned __int64, void* p) throw() { return p; } struct Rf104Sp { void* p; Rf104Sp(void* q) throw() : p(q) { if (q) _InterlockedIncrement((long*)((char*)q + 8)); } ~Rf104Sp() throw() { void* q = p; if (q) { if (_InterlockedDecrement((long*)((char*)q + 8)) == 0) delete (BSAnimationGraphManager*)(q); } } }; struct Rf104El { unsigned __int64 s; Rf104El(const Rf104El& r) throw() { new (&s) Rf104Sp((void*)(r.s & ~(unsigned __int64)1)); s = r.s; } ~Rf104El() throw() { s &= ~(unsigned __int64)1; reinterpret_cast<Rf104Sp*>(&s)->~Rf104Sp(); } }; struct Rf104It { Rf104El* p; Rf104It(Rf104El* q) throw() : p(q) {} Rf104El& operator*() const throw() { return *p; } Rf104It& operator++() throw() { Rf104El** pp = &p; ++*pp; return *this; } bool operator!=(const Rf104It& o) const throw() { return p != o.p; } }; struct Rf104Arr { Rf104El* data; unsigned cap; unsigned pad; unsigned size; Rf104It begin() throw() { Rf104El* p = 0; if (size) p = data; return Rf104It(p); } Rf104It end() throw() { return Rf104It(size == 0 ? 0 : data + size); } }; struct U_v1061 { __int64 v; U_v1061() {} }; bool BSAnimationGraphManager_SendEventToSubManagers(__int64 self, __int64 arEventC)
{ bool r_ret1;
    struct { __int64 rz_v; } v1009;

    __int64 v1011;
    __int64 rz_v2;
    unsigned __int64 v1013;
    __int64 v_l72;
    ;
    __int64 v1028;
    bool v1029;

    unsigned int v1034;
    unsigned int v1035;

    __int64 v1037;

    __int64 v1040;
    __int64 v1041;
    __int64 v1042;
    __int64 v1043;
    __int64 v1044;
    unsigned int processGraphEvent;
    __int64 v1060;
    __int64 v1062;
    __int64 v1063;

    U_v1061 v1061;
    struct { __int64 rz_v; } v1065;
    unsigned int v1066;
    ;
    __int64 rz_v3;
    __int64 v1082;
    __int64 v1083;
    __int64 v1084;
    __int64 v1085;
    __int64 v1086;
    unsigned int v1100;
    unsigned int v1101;

    unsigned int v1126;
    unsigned int v1127;
    unsigned int v1128;
    unsigned int v1131;

    int t18;
    __int64 t24;
    int v_w_rax;
    __int64 t28;
    int t30;


    __int64 t41;
    __int64 t45;
    int t47;
    v1009.rz_v = (__int64)((__int64)(self) + (__int64)208);

    v1013 = (unsigned int)((unsigned int)0);
    v1011 = (__int64)((__int64)(self));
    rz_v2 = (__int64)(v1009.rz_v);
    v_l72 = (__int64)(v1009.rz_v);
    BSSpinLock_Lock((__int64)(rz_v2), (int)((int)(v1013)));

    v1028 = (unsigned int)((unsigned int)0);

        v1034 = (unsigned int)((int)2496);
        v1035 = (unsigned int)((unsigned int)0);
        v1029 = false; for (Rf104El curr : *(Rf104Arr*)((char*)(v1011) + 88)) {

            v1037 = (__int64)(curr.s);

            v1040 = (__int64)(curr.s);
            v1041 = (__int64)(v1040);

            v1042 = (__int64)(v1041 & (__int64)(-2));
            if (v1042 != (__int64)0) {
                v1043 = (__int64)(((__int64)((__int64)(arEventC))));
                v1044 = (__int64)(v1042);
                processGraphEvent = (int)BSAnimationGraphManager_ProcessGraphEvent((__int64)(v1044), (__int64)(v1043));
                if (processGraphEvent != (unsigned int)0) {
                    v1060 = (__int64)(curr.s);
                    v1062 = (unsigned int)(v1034);
                    v1063 = (__int64)(v1060 & (__int64)(-2));
                    Smc_etMemContextS smc_v1064(115);
                    v1065.rz_v = (__int64)(v1063 + (__int64)200);
                    v1066 = (unsigned int)((unsigned int)0);

                    rz_v3 = (__int64)(v1065.rz_v);

                    v1029 = true;
                    BSSpinLock_Lock((__int64)(rz_v3), (int)((int)(v1066)));
                    v1082 = (unsigned int)(*(int*)((char*)(v1063) + 216));
                    if ((unsigned int)(v1082) < (unsigned int)*(int*)((char*)(v1063) + 80)) {
                        t18 = (int)((int)*(int*)((char*)(v1063) + 64) & (int)((-2147483647 - 1)));
                        v1083 = (t18 != (int)0) ? (__int64)(v1063 + (__int64)72) : (__int64)(*(__int64*)((char*)(v1063) + 72));

                        v1084 = (__int64)(*(__int64*)((char*)(v1083) + (v1082)*8));
                        struct { } v_lh0; v1085 = (__int64)((__int64)&v_lh0);
                        v1086 = (__int64)(v1084 + (__int64)16);
                        BSTEventSource_BSActiveGraphIfInactiveEvent_Notify((__int64)(v1086), (__int64)(v1085));
                    }
                    if (v1065.rz_v != (__int64)0) {
                        v1100 = (unsigned int)(*(int*)((char*)(v1065.rz_v) + 4));
                        v1101 = (unsigned int)(v1100 + (unsigned int)(-1));
                        if (v1101 == (unsigned int)0) {
                            *(int*)((char*)(v1065.rz_v)) = (int)(v1035);
                            _mm_mfence();
                            t24 = (__int64)((__int64)&*(int*)((char*)(v1065.rz_v) + 4));
                            v_w_rax = (int)_InterlockedCompareExchange((long*)(t24), (long)((int)(v1035)), (long)((int)(v1100)));
                            goto LocalL;
                        }
                        t28 = (__int64)((__int64)&*(int*)((char*)(v1065.rz_v) + 4));
                        t30 = (int)_InterlockedDecrement((long*)(t28));
                    }
                    LocalL:;

                    std::atomic_signal_fence(std::memory_order_seq_cst); v1034 = (unsigned int)((int)2496);
                }
                v1040 = (__int64)(curr.s);
            }

        }
        v1009.rz_v = (__int64)(v_l72);
        v1028 = (unsigned int)((unsigned int)0);

    if (v1009.rz_v != (__int64)0) {
        v1126 = (unsigned int)(*(int*)((char*)(v1009.rz_v) + 4));
        v1127 = (unsigned int)(v1126 + (unsigned int)(-1));
        if (v1127 == (unsigned int)0) {
            *(int*)((char*)(v1009.rz_v)) = (int)((unsigned int)(v1028));
            _mm_mfence();
            t41 = (__int64)((__int64)&*(int*)((char*)(v1009.rz_v) + 4));
            v_w_rax = (int)_InterlockedCompareExchange((long*)(t41), (long)((int)(v1028)), (long)((int)(v1126)));
            v1128 = (unsigned int)(v1029);
            { r_ret1 = v1029; goto L_ret1; }
        }
        t45 = (__int64)((__int64)&*(int*)((char*)(v1009.rz_v) + 4));
        t47 = (int)_InterlockedDecrement((long*)(t45));
    }
    v1131 = (unsigned int)(v1029);
    r_ret1 = v1029; L_ret1:; return r_ret1;
}
}   // namespace ns_BSAnimationGraphManager_SendEventToSubManagers

// @f4 0x1416094a0  bsanimation/BSAnimationGraphManager.cpp:503
namespace ns_BSAnimationGraphManager_QueryAnimations {
namespace AnimationGraphData {
struct WeightedClipData;
}
template <class T, class Alloc, int N>
class BSTObjectArena : public Alloc {
public:
    void* pHead;
    void* ppTail;
    void* pCurr;
    void* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;
};

class BSAnimationGraphManager;
class BShkbAnimationGraph {
    friend class BSAnimationGraphManager;
    bool QueryAnimationsImpl(float afDeltaTime, BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32>& arAnimationsA) const;
};

struct BSGraphSmallArray {
    uint32_t capacity;
    uint32_t pad;
    union {
        BShkbAnimationGraph* local[1];
        BShkbAnimationGraph** heap;
    } data;
    uint32_t size;

};

class BSAnimationGraphManager {
public:
    bool QueryAnimations(float afDeltaTime, BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32>& arAnimationsA, int aiGraphIndexToCheck) const;

    char sinkBase[16];
    char arrays0[48];
    BSGraphSmallArray spGraphA;
    char rest[112];
    BSSpinLock slUpdateLock;
    BSSpinLock slDependentManagerLock;
    uint32_t uiActiveGraph;
    uint32_t uiGenerateDepth;
};

// src: PC_PDB_2019 0x1416094a0
bool BSAnimationGraphManager::QueryAnimations(float afDeltaTime, BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32>& arAnimationsA, int aiGraphIndexToCheck) const
{
    BSSpinLock* lock = const_cast<BSSpinLock*>(&slUpdateLock);
    lock->Lock();
    uint32_t index = aiGraphIndexToCheck;
    if (aiGraphIndexToCheck < 0)
        index = uiActiveGraph;
    bool result = false;
    if (index < spGraphA.size) {
        BShkbAnimationGraph* const* graphs;
        if (spGraphA.capacity & 0x80000000)
            graphs = spGraphA.data.local;
        else
            graphs = spGraphA.data.heap;
        BShkbAnimationGraph* graph = graphs[index];
        result = graph->QueryAnimationsImpl(afDeltaTime, arAnimationsA);
    }
    if (lock)
        lock->Unlock();
    return result;
}
}   // namespace ns_BSAnimationGraphManager_QueryAnimations

// @f4 0x141609550  bsanimation/BSAnimationGraphManager.cpp:316
namespace ns_BSAnimationGraphManager_UpdateChannels {
 // src: PDB 1.10.155


struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Acquire(T* ptr)
    {
        if (ptr)
            _InterlockedIncrement(&ptr->uiRefCount);
    }
    template <class T> static void Release(T* ptr)
    {
        if (ptr && !_InterlockedDecrement(&ptr->uiRefCount))
            delete ptr;
    }
};

template <class T, class Policy>
struct BSTSmartPointer {
    T* pPtr;
    BSTSmartPointer(const BSTSmartPointer& rhs) : pPtr(rhs.pPtr)
    {
        Policy::Acquire(rhs.pPtr);
    }
    ~BSTSmartPointer()
    {
        Policy::Release(pPtr);
    }
}; // src: PDB 1.10.155


typedef BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount> AnimationChannelPointer;

// src: PC_PDB_2019 0x141609690, ChannelFindFunctor
extern "C" bool ChannelFindFunctor(AnimationChannelPointer channel, const BSFixedString& name);

template <class T>
struct BSTArrayConstIterator {
    const T* pCurrent;
    BSTArrayConstIterator(const T* ptr) : pCurrent(ptr) {}
}; // src: PDB 1.10.155

template <class T>
struct BSTArrayIterator : BSTArrayConstIterator<T> {
    BSTArrayIterator(T* ptr) : BSTArrayConstIterator<T>(ptr) {}
    BSTArrayIterator& operator++() { ++pCurrent; return *this; }
    const T& operator*() const { return *pCurrent; }
    bool operator!=(const BSTArrayIterator& rhs) const { return pCurrent != rhs.pCurrent; }
}; // src: PDB 1.10.155

template <class T, class Allocator>
struct BSTArray : Allocator, BSTArrayBase {
    BSTArrayIterator<T> begin() { return size == 0 ? nullptr : static_cast<T*>(data); }
    BSTArrayIterator<T> end() { return size == 0 ? nullptr : static_cast<T*>(data) + size; }

    template <class Key, class Predicate>
    int Find(const Key& key, Predicate predicate) const
    {
        int found = -1;
        for (unsigned int i = 0, n = size; i < n && found == -1; ++i) {
            if (predicate(static_cast<const T*>(data)[i], key))
                found = i;
        }
        return found;
    }
}; // src: PDB 1.10.155


class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted {
    BSTArray<AnimationChannelPointer, BSTArrayHeapAllocator> spBoundChannelA;
    BSTArray<AnimationChannelPointer, BSTArrayHeapAllocator> spBumpedChannelA;

    void UpdateChannels();
}; // src: PDB 1.10.155

// src: PC_PDB_2019 0x141609550
void BSAnimationGraphManager::UpdateChannels()
{
    auto it = spBoundChannelA.begin();
    const auto end = spBoundChannelA.end();
    // Q14: Capture the iterator by reference so the update uses its current entry.
    for (; it != end; ++it) {
        [&]() {
            const BSAnimationGraphChannel* channel = (*it).pPtr;
            int found = spBumpedChannelA.Find(channel->ChannelName, ChannelFindFunctor);
            (*it).pPtr->PollChannelUpdateImpl(found == -1);
        }();
    }
}
}   // namespace ns_BSAnimationGraphManager_UpdateChannels

// @f4 0x141609670  bsanimation/BSAnimationGraphManager.cpp:687
// src: RTTI
class IPostAnimationChannelUpdateFunctor
{
public:
    IPostAnimationChannelUpdateFunctor() {}
    virtual ~IPostAnimationChannelUpdateFunctor();

    void IPostAnimationChannelUpdateFunctor_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void IPostAnimationChannelUpdateFunctor::IPostAnimationChannelUpdateFunctor_dtor()
{
    this->IPostAnimationChannelUpdateFunctor::IPostAnimationChannelUpdateFunctor();
}

// @f4 0x141609690  bsanimation/BSAnimationGraphManager.cpp:249
namespace ns_ChannelFindFunctor {
// A reference-counted object whose first eight bytes after the count are an
// identity value.  src: reasoned name
struct BSAnimationGraphChannel
{
    virtual void DeleteThis(uint32_t uiFlags);  // slot 0
    volatile long m_iRefCount;                  // +0x08
    uint32_t m_uiPad0c;
    uint64_t ChannelName;                      // +0x10
};

// Compares the held object's identity with the given value and drops the
// temporary reference.  src: reasoned name
bool ChannelFindFunctor(BSAnimationGraphChannel** aspAnimGraphChannel, const uint64_t* arChannelName)
{
    BSAnimationGraphChannel* pObject = *aspAnimGraphChannel;
    bool bMatch = pObject != 0 && pObject->ChannelName == *arChannelName;

    if (pObject != 0)
    {
        if (_InterlockedDecrement(&pObject->m_iRefCount) == 0)
            pObject->DeleteThis(1);
    }

    return bMatch;
}
}   // namespace ns_ChannelFindFunctor

// @f4 0x1416096e0  bsanimation/BSAnimationGraphManager.cpp:402
extern "C" void* BSTSingletonImplicit_QInstance_BSAnimationGraphLoadScrapper();
extern "C" void* BSTFactoryManager_GetFactory_BSAnimationGraphLoadScrapper(void* self, void* key);

extern "C" void ScrapLoadDataForType(void* self, void* arg)
{
    void* obj = BSTSingletonImplicit_QInstance_BSAnimationGraphLoadScrapper();
    void* found = BSTFactoryManager_GetFactory_BSAnimationGraphLoadScrapper(obj, self);
    if (found != nullptr) {
        void** vtable = *reinterpret_cast<void***>(found);
        typedef void (*Fn)(void*, void*);
        Fn fn = reinterpret_cast<Fn>(vtable[1]);
        fn(found, arg);
    }
}

// @f4 0x141609730  bsanimation/BSAnimationGraphManager.cpp:485
namespace ns_BSAnimationGraphManager_lambda_ef7c0a6e_operator_call {
// src: reasoned layout: the visited object keeps the target list at +0x10
struct Holder {
    void* unk00;   // 00
    void* unk08;   // 08
    char list[8];  // 10
};

void BSTEventSource_BSActiveGraphIfInactiveEvent_Notify(void* list, void** result);

// src: reasoned; runs BSTEventSource_BSActiveGraphIfInactiveEvent_Notify on the list of the object the second argument points to; always returns 1. Name unknown.
int BSAnimationGraphManager_lambda_ef7c0a6e_operator_call(void* unused, Holder** item)
{
    void* result;
    BSTEventSource_BSActiveGraphIfInactiveEvent_Notify((*item)->list, &result);
    return BSContainer::Continue;
}
}   // namespace ns_BSAnimationGraphManager_lambda_ef7c0a6e_operator_call

// @f4 0x141609760  bsanimation/BSAnimationGraphManager.cpp:485
namespace ns_BSAnimationGraphManager_lambda_ef7c0a6e_helper_func_cdecl {
// src: reasoned layout: the visited object keeps the target list at +0x10
struct Holder {
    void* unk00;   // 00
    void* unk08;   // 08
    char list[8];  // 10
};

void BSTEventSource_BSActiveGraphIfInactiveEvent_Notify(void* list, void** result);

// src: reasoned; runs BSTEventSource_BSActiveGraphIfInactiveEvent_Notify on the list of the object the first argument points to; always returns 1. Name unknown.
int BSAnimationGraphManager_lambda_ef7c0a6e_helper_func_cdecl(Holder** item)
{
    void* result;
    BSTEventSource_BSActiveGraphIfInactiveEvent_Notify((*item)->list, &result);
    return BSContainer::Continue;
}
}   // namespace ns_BSAnimationGraphManager_lambda_ef7c0a6e_helper_func_cdecl

// @f4 0x1416097b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSAnimationGraphManager_lambda_16009b74_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool BSAnimationGraphManager_lambda_16009b74_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData((char*)BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_BSAnimationGraphManager_lambda_16009b74_operator_call

// @f4 0x141609840  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSAnimationGraphManager_lambda_ed61ce55_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BSAnimationGraphManager_lambda_ed61ce55_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_BSAnimationGraphManager_lambda_ed61ce55_operator_call

// @f4 0x141609890  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSAnimationGraphManager_lambda_ed61ce55_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x141609c50  bscore/bstarrayalg.h:162
namespace ns_AllocateSufficient_BSTTuple_BSFixedString_BSScrapArrayAllocator {
struct BSTTupleBSFixedStringBSFixedString;  // BSTTuple<BSFixedString,BSFixedString>
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSTTuple<BSFixedString,BSFixedString>, BSScrapArrayAllocator>
struct BSTTupleBSFixedStringBSFixedStringArrayScrap : BSScrapArrayAllocator, BSTArrayBase {

};

// Grows the block so that count more items fit.  src: modding community (Buffout 4 PDB)
void AllocateSufficient(BSTTupleBSFixedStringBSFixedStringArrayScrap& arArray, uint32_t auiNumToAdd)
{
    uint32_t needed = arArray.size + auiNumToAdd;
    if (needed > arArray.capacity) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&arArray);
        BSTArrayBase_SetAllocSize(arArray, allocator, arArray.capacity, needed, 16  /* sizeof(BSTTuple<BSFixedString,BSFixedString>) */);
    }
}
}   // namespace ns_AllocateSufficient_BSTTuple_BSFixedString_BSScrapArrayAllocator

// @f4 0x141609c90  bscore/bstarrayalg.h:162
namespace ns_AllocateSufficient_BSTTuple {
// The same machine code as AllocateSufficient<BSTTuple<bhkCollisionQueryResultHandle,float>,BSTArrayHeapAllocator>(BSTArray<BSTTuple<bhkCollisionQueryResultHandle,float>,BSTArrayHeapAllocator>&,uint) (0x1410146f0); the declarations below are named after that copy's types.

struct BSTTupleBhkCollisionQueryResultHandleFloat;  // BSTTuple<bhkCollisionQueryResultHandle,float>
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSTTuple<bhkCollisionQueryResultHandle,float>, BSTArrayHeapAllocator>
struct BSTTupleBhkCollisionQueryResultHandleFloatArray : BSTArrayHeapAllocator, BSTArrayBase {

};

// Grows the block so that count more items fit.  src: modding community (Buffout 4 PDB)
void AllocateSufficient_BSTTuple(BSTTupleBhkCollisionQueryResultHandleFloatArray& arArray, uint32_t auiNumToAdd)
{
    uint32_t needed = arArray.size + auiNumToAdd;
    if (needed > arArray.capacity) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&arArray);
        BSTArrayBase_SetAllocSize(arArray, allocator, arArray.capacity, needed, 16  /* sizeof(BSTTuple<bhkCollisionQueryResultHandle,float>) */);
    }
}
}   // namespace ns_AllocateSufficient_BSTTuple

// @f4 0x141609de0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_BSTTuple_BSFixedString_BSScrapArrayAllocator {
class BSFixedString;
extern void BSFixedString_ctor_2(BSFixedString* destination, const BSFixedString& source) throw();

class BSFixedString {
public:
    BSFixedString(const BSFixedString& other) { BSFixedString_ctor_2(this, other); }
private:
    const char* data;
};

template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

class ScrapHeap;
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<class T, class Allocator>
template<class P>
// src: PC_PDB_2019 0x141609de0
void BSTArray<T, Allocator>::ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0) {
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) T(aP0);
}

template void BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSScrapArrayAllocator>::ConstructItems<const BSTTuple<BSFixedString, BSFixedString>&>(
    unsigned, unsigned, const BSTTuple<BSFixedString, BSFixedString>&);
}   // namespace ns_BSTArray_ConstructItems_BSTTuple_BSFixedString_BSScrapArrayAllocator

// @f4 0x141609e40  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_BSTTuple_BSAnimationGraphManager {
struct BSFixedString;

void BSFixedString_ctor_2(BSFixedString* string, const BSFixedString* other) throw();

// Interned engine string.
struct BSFixedString
{
    const char* data;

    BSFixedString(const BSFixedString& other) { BSFixedString_ctor_2(this, &other); }
};

// Two interned strings.
struct NamePair
{
    BSFixedString first;   // 0x00
    BSFixedString second;  // 0x08
};

// Storage of a name-pair array.
struct NamePairArray
{
    NamePair* data;

    void BSTArray_ConstructItems_BSTTuple_BSAnimationGraphManager(uint32_t index, uint32_t count, const NamePair& value);
};

// Copy-constructs count elements from value, starting at index.
void NamePairArray::BSTArray_ConstructItems_BSTTuple_BSAnimationGraphManager(uint32_t aiStartIndex, uint32_t aiCount, const NamePair& aP0)
{
    NamePair* item = data + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        new (item) NamePair(aP0);
        ++item;
    }
}
}   // namespace ns_BSTArray_ConstructItems_BSTTuple_BSAnimationGraphManager

// @f4 0x141609fd0  bscore/BSTObjectArena.h:259
namespace ns_BSTObjectArena_CopyTo_BSTSmartPointer {
// src: PDB 1.10.155 (class, IncRef and DecRef, uiRefCount at +0)
struct BSIntrusiveRefCounted
{
    uint32_t IncRef() { return _InterlockedIncrement(&uiRefCount); }
    uint32_t DecRef() { return _InterlockedDecrement(&uiRefCount); }

    uint32_t uiRefCount;
};

// src: PDB 1.10.155 (class, the virtual destructor slot; the reference count sits at +8, behind the vptr)
class BShkbAnimationGraph : public BSIntrusiveRefCounted
{
public:
    virtual ~BShkbAnimationGraph();
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// src: PDB 1.10.155 (class template: the constructors, the destructor, the assignment, the
// dereference, GetPtr and pPtr)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        if (pPtr)
            pPtr->IncRef();
    }
    ~BSTSmartPointer()
    {
        if (pPtr && pPtr->DecRef() == 0)
            delete pPtr;
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)
    {
        T* pNew = arRHS.pPtr;
        T* pOld = pPtr;
        if (pNew != pOld)
        {
            if (pNew)
                pNew->IncRef();
            pPtr = pNew;
            if (pOld && pOld->DecRef() == 0)
                delete pOld;
        }
        return *this;
    }

    T* operator->() const { return pPtr; }
    const T& operator*() const { return *pPtr; }
    T* GetPtr() const { return pPtr; }

    T* pPtr;
};


// src: PDB 1.10.155 (members, Initialize, QAllocSize, QBuffer and Deallocate)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Initialize()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }

    unsigned int QAllocSize() const { return uiAllocSize; }

    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }

    void Deallocate();

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (the buffer union over the core, the constructor, QAllocSize, QBuffer and Deallocate)
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() { ExtendedBuffer.Core.Initialize(); }

    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    void Deallocate() { ExtendedBuffer.Core.Deallocate(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (class template: QSize, operator[], Add, SetSize, InitialReserve and QAllocSize
// over the shared array base; Add and SetSize are the game's out-of-line copies)
template <class T, class TArrayAlloc>
class BSTArray : protected TArrayAlloc, public BSTArrayBase
{
public:
    unsigned int QSize() const { return size; }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    unsigned int Add(const T& arItem);
    bool SetSize(unsigned int auiSize);

    bool InitialReserve(unsigned int auiCount)
    {
        const unsigned int uiCapacity = this->QAllocSize();
        return uiCapacity >= auiCount || BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<TArrayAlloc>(this), uiCapacity, auiCount, sizeof(T));
    }
};

// The page-list storage and iteration of an object arena: pages of N items chained at
// pNext. Written as a base subobject (the allocator base sits at +0 of the arena, these
// fields at +8); the recorded arena layout has the same fields at the same offsets.
template <class T, unsigned int PageItemCount>
class BSTObjectArenaBase
{
public:
    struct Page
    {
        T aItems[PageItemCount];
        Page* pNext;
    };

    class Iterator
    {
    public:
        Iterator(const T* apCurrPos, const Page* apCurrPage) : pCurrPos(apCurrPos), pCurrPage(apCurrPage) {}
        Iterator& operator++()
        {
            ++pCurrPos;
            if (pCurrPos >= pCurrPage->aItems + PageItemCount)
            {
                pCurrPage = pCurrPage->pNext;
                if (pCurrPage)
                    pCurrPos = pCurrPage->aItems;
            }
            return *this;
        }
        const T& operator*() const { return *pCurrPos; }
        bool operator!=(const Iterator& arOther) const { return pCurrPos != arOther.pCurrPos; }

        const T* pCurrPos;
        const Page* pCurrPage;
    };

    Iterator end() const
    {
        const T* pCurrPos = pCurrAddPos;
        if (pCurr && pCurrPos >= pCurr->aItems + PageItemCount && pCurr->pNext)
            pCurrPos = pCurr->pNext->aItems;
        return Iterator(pCurrPos, 0);
    }
    Iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end() : Iterator(pHead ? pCurrHeadPos : 0, pHead);
    }

    Page* pHead;        // +08
    Page** ppTail;      // +10
    Page* pCurr;        // +18
    Page* pAvail;       // +20
    T* pCurrAddPos;     // +28
    T* pCurrHeadPos;    // +30
    unsigned int Size;  // +38
};

template <class T, class TArenaAlloc, unsigned int PageItemCount>
class BSTObjectArena : protected TArenaAlloc, public BSTObjectArenaBase<T, PageItemCount>
{
public:
    template <class TDestAlloc>
    bool CopyTo(BSTArray<T, TDestAlloc>& arDestArray) const;
};

// src: PDB 1.10.155 0x141609fd0 (function and parameter names). Written as the explicit
// specialization; the primary member template above stays declared only.
template <>
template <>
bool BSTObjectArena<BSTSmartPointer<BShkbAnimationGraph>, BSTObjectArenaScrapAlloc, 32>::CopyTo<BSTSmallArrayHeapAllocator<8> >(BSTArray<BSTSmartPointer<BShkbAnimationGraph>, BSTSmallArrayHeapAllocator<8> >& arDestArray) const
{
    bool bResult = false; // Q14: holds the result across both paths, kept for the bytes (665 B with it, 665 B without it using early returns, but then the allocator-functor construction at the grow call differs; the PDB lists no such local)
    if (arDestArray.QSize() >= Size)
    {
        unsigned int uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(Size);
        bResult = true;
    }
    else if (arDestArray.InitialReserve(Size))
    {
        unsigned int uiIndex = 0;
        const unsigned int uiDestSize = arDestArray.QSize();
        for (auto& rItem : *this)
        {
            if (uiIndex < uiDestSize)
                arDestArray[uiIndex++] = rItem;
            else
                arDestArray.Add(rItem);
        }
        bResult = true;
    }
    return bResult;
}
}   // namespace ns_BSTObjectArena_CopyTo_BSTSmartPointer

// @f4 0x14160a270  bscore/bstarrayalg.h:197
namespace ns_Find_BSAnimationGraphChannel {
struct ReferencedEntry {
    void* dispatch;
    long referenceCount;
};

struct EntryReference {
    ReferencedEntry* entry;

    EntryReference(const EntryReference& source) : entry(source.entry)
    {
        if (source.entry)
            _InterlockedIncrement(&source.entry->referenceCount);
    }
};

struct SearchContext;
typedef bool (*EntryPredicate)(EntryReference entry, SearchContext* context);

struct EntryArray {
    EntryReference* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    uint32_t Find_BSAnimationGraphChannel(SearchContext* context, uint32_t first, EntryPredicate predicate);
};

uint32_t EntryArray::Find_BSAnimationGraphChannel(SearchContext* arValue, uint32_t aiStartIndex, EntryPredicate arFunctor)
{
    const uint32_t end = count;
    const uint32_t missing = uint32_t(-1);
    uint32_t found = missing;
    for (uint32_t index = aiStartIndex; index < end && found == missing; ++index)
    {
        if (arFunctor(entries[index], arValue))
            found = index;
    }
    return found;
}
}   // namespace ns_Find_BSAnimationGraphChannel

// @f4 0x14160a300  bscore/bstarrayalg.h:197
// src: REASONED searches for the key after clearing the tag bit on each stored value.
uint32_t FindUntaggedKeyAt0(const BSTArrayHeapAllocator* entries, const uintptr_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uintptr_t* data = static_cast<const uintptr_t*>(entries->data);
        if (*key == (data[static_cast<size_t>(i)] & ~uintptr_t(1))) {
            result = i;
        }
    }
    return result;
}

// @f4 0x14160a350  bscore/bstarrayalg.h:220
// An element of the dependent-manager array is an intrusive smart pointer;
// its low bit is a tag that must be cleared before comparing.
struct AnimationGraphManagerSmartPtr {
    uintptr_t pPtr;
};

// The array of dependent managers.  // src: PDB 1.10.155
struct DependentManagerArray {
    const uintptr_t* pBuffer; // 0x00
    uint64_t allocatorData;   // 0x08
    uint32_t size;            // 0x10
};

// Finds a dependent manager in the array, returning -1 when it is absent.
// Real name: BSTArray<BSAnimationGraphManager::DependentManagerSmartPtr,
// BSTArrayHeapAllocator>::Find  // src: PDB 1.10.155
int Find_DependentManagerSmartPtr(const DependentManagerArray* arArray,
                  const AnimationGraphManagerSmartPtr* arValue)
{
    uint32_t iSize = arArray->size;
    int result = -1;
    uint32_t index = 0;

    if (iSize != 0) {
        uintptr_t byteOffset = 0;
        do {
            if (result != -1)
                break;
            uintptr_t raw = *(const uintptr_t*)((const char*)arArray->pBuffer + byteOffset);
            if (arValue->pPtr == (raw & ~(uintptr_t)1))
                result = (int)index;
            ++index;
            byteOffset += sizeof(uintptr_t);
        } while (index < iSize);
    }
    return result;
}

// @f4 0x14160a3a0  bscore/BSTScatterTable.h:342
struct PointerEntry
{
    const void* key;
    void* value;
    PointerEntry* next;
};

struct PointerTable
{
    uint32_t freeCount;
    uint32_t capacity;
    uint32_t freeHint;
    PointerEntry* chainEnd;

    PointerEntry* Find(PointerEntry* entries, uint32_t hash, const void* const& key) const
    {
        PointerEntry* found = 0;
        PointerEntry* entry = entries ? entries + (static_cast<size_t>(hash) & (capacity - 1)) : 0;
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
            } while (entry && entry != chainEnd);
        }
        return found;
    }

    bool BSTScatterTableKernel_GetAt_BSAnimationGraphManager(PointerEntry* entries, uint32_t hash, const void* const& key, void*& value) const;
};

bool PointerTable::BSTScatterTableKernel_GetAt_BSAnimationGraphManager(PointerEntry* entries, uint32_t hash, const void* const& key,
                                void*& value) const
{
    PointerEntry* entry = Find(entries, hash, key);
    const bool found = entry ? true : false;
    if (found)
    {
        value = entry->value;
    }
    return found;
}

// @f4 0x14160a410  bscore/bstarrayalg.h:305
int Find_BSAnimationGraphChannel(void* a, void* b, void* c, void* d);

// src: reasoned; true when Find_BSAnimationGraphChannel (with a null third argument) finds an index (not -1). Name unknown.
bool IsInArray_BSAnimationGraphChannel(void* a, void* b, void* d)
{
    return Find_BSAnimationGraphChannel(a, b, 0, d) != -1;
}

// @f4 0x14160a430  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSAnimationGraphLoadScrapper {
struct SlotEntry {
    void* field_0;
    char field_8[8];
    void* payload;
};

struct SlotTable {
    char field_0[4];
    uint32_t count;
    uint32_t field_8;
    uint32_t field_c;
    char field_10[200];
    SlotEntry* entries;
};

typedef void (*SlotCallback)(SlotEntry* entry, void* data);

extern void BSFixedString_dtor(SlotEntry* entry);

void BSTScatterTableBase_KillTable_BSAnimationGraphLoadScrapper(SlotTable* table, SlotCallback aFunctor, bool abFreeMemory)
{
    SlotEntry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                remaining--;
                if (entry->payload != 0) {
                    aFunctor(entry, entry->field_8);
                    entry->payload = 0;
                    BSFixedString_dtor(entry);
                }
                entry++;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_8 = table->count;
    table->field_c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSAnimationGraphLoadScrapper

// @f4 0x14160b4e0  bsanimation/BSAnimationGraphManager.cpp:334
namespace ns_BSAnimationGraphManager_ResetChannelArray_BSScrapArrayAllocator {
// A BSTArray block taken from a scrap heap.  src: modding community (Buffout 4 PDB)

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }
};

// A pointer that holds a reference to its object.  src: modding community (Buffout 4 PDB)
template <class T>
class BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return ptr; }

    T* ptr;
};


// Runs the animation graphs of an object.  src: RTTI
class BSAnimationGraphManager {
public:
    // BSAnimationGraphManager::ResetChannelArray  // src: modding community (Buffout 4 PDB)
    template <class Allocator>
    void ResetChannelArray(BSTArray<BSTSmartPointer<BSAnimationGraphChannel>, Allocator>& channels);
};

// Resets every channel of the array.
template <>
void BSAnimationGraphManager::ResetChannelArray<BSScrapArrayAllocator>(BSTArray<BSTSmartPointer<BSAnimationGraphChannel>, BSScrapArrayAllocator>& channels)
{
    for (BSTSmartPointer<BSAnimationGraphChannel>& channel : channels) {
        channel->ResetImpl();
    }
}
}   // namespace ns_BSAnimationGraphManager_ResetChannelArray_BSScrapArrayAllocator

// @f4 0x14160b580  bscore/bstarrayalg.h:278
namespace ns_ReverseFind {
// src: PC_PDB_2019 0x14160b580

class BSAnimationGraphChannel
{
public:
    void* unk00;             // 0x00
    volatile long refCount;  // 0x08
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& rhs) : pObject(rhs.pObject)
    {
        if (rhs.pObject)
            _InterlockedIncrement(&rhs.pObject->refCount);
    }

    T* pObject;  // 0x00
};

namespace BSStringPool
{
    struct Entry;
}


template <class T, class P, class Allocator, class Key>
unsigned int ReverseFind(const BSTArray<T, Allocator>& arArray, const Key& arValue, P& arFunctor)
{
    unsigned int i = arArray.size - 1;
    unsigned int found = (unsigned int)-1;
    if (i != found)
    {
        do
        {
            if (found != (unsigned int)-1)
                break;
            if (arFunctor(((T*)arArray.data)[i], arValue))
                found = i;
            --i;
        } while (i != (unsigned int)-1);
    }
    return found;
}

typedef BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount> ChannelPtr;
typedef BSTArray<ChannelPtr, BSTArrayHeapAllocator> ChannelArray;
typedef bool ChannelPredicate(ChannelPtr, const BSFixedString&);

template unsigned int ReverseFind<ChannelPtr, ChannelPredicate, BSTArrayHeapAllocator, BSFixedString>(
    const ChannelArray& arArray, const BSFixedString& arValue, ChannelPredicate& arFunctor);
}   // namespace ns_ReverseFind

// @f4 0x14160bbc0  bsanimation/bsanimationstream.h:69
// A script variable: the runtime value handle.  BSFixedString_QString returns the
// payload pointer for one.  src: reasoned name (BSScript variable layout)
struct BSScriptVariable {
    void* data;  // 0x00
};

// The first virtual function table slots of the reporting target.  The slot
// used here is at +0x70.  src: reasoned name (call site)
struct BSScriptReporterVtbl {
    uint8_t pad00[0x70];                                          // 0x00
    void (__fastcall* reportValue)(void* self, void** value);      // 0x70
};

// The object that receives the reported value; only its vtable pointer is used.
// src: reasoned name (call site)
struct BSScriptReporter {
    BSScriptReporterVtbl* vtbl;  // 0x00
};

extern "C" void* BSFixedString_QString(BSScriptVariable* variable);

// Resolves a script variable and reports the resulting value through the
// receiver's virtual at vtable+0x70.  src: reasoned name (call site)
void BSScript_ReportVariableValue(BSScriptReporter* self, BSScriptVariable* variable)
{
    void* value = BSFixedString_QString(variable);
    self->vtbl->reportValue(self, &value);
}

// @f4 0x14160bbf0  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_BSTTuple_BSFixedString_BSFixedString_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSTTuple<BSFixedString,BSFixedString>>: a BSTArray<BSTTuple<BSFixedString,BSFixedString>, BSScrapArrayAllocator>.
class BSTTupleBSFixedStringBSFixedStringScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleBSFixedStringBSFixedStringScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleBSFixedStringBSFixedStringScrapArray* BSTTupleBSFixedStringBSFixedStringScrapArray::BSScrapArray(uint32_t auiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, auiReserveSize, 16  /* sizeof(BSTTuple<BSFixedString,BSFixedString>) */);
    return this;
}
}   // namespace ns_BSScrapArray_BSTTuple_BSFixedString_BSFixedString_ctor

// @f4 0x14160bc60  bscore/BSScrapArray.inl:48
namespace ns_BSScrapArray_ctor_BSTObjectArena {
struct Sub { uint64_t unk; };
extern "C" void BSTArrayBase_ctor(Sub* s);
extern "C" void BSTArray_InitialSetup_BSTObjectArena(void* self, uint32_t a, uint32_t b);
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    Sub sub18;
    Obj(uint32_t a, uint32_t b) : unk00(0), unk08(0), unk10(0) {
        BSTArrayBase_ctor(&sub18);
        BSTArray_InitialSetup_BSTObjectArena(this, a, b);
    }
};
Obj* BSScrapArray_ctor_BSTObjectArena(Obj* self, uint32_t auiReserveSize, uint32_t auiInitialSize) {
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    BSTArrayBase_ctor(&self->sub18);
    BSTArray_InitialSetup_BSTObjectArena(self, auiReserveSize, auiInitialSize);
    return self;
}
}   // namespace ns_BSScrapArray_ctor_BSTObjectArena

// @f4 0x14160bcb0  bscore/BSTArray.inl:56
namespace ns_BSTArray_BSTTuple_BSFixedString_BSFixedString_BSScrapArrayAllocator_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSTTuple<BSFixedString,BSFixedString>, BSScrapArrayAllocator>
class BSTTupleBSFixedStringBSFixedStringScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleBSFixedStringBSFixedStringScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleBSFixedStringBSFixedStringScrapBSTArray* BSTTupleBSFixedStringBSFixedStringScrapBSTArray::BSTArray(uint32_t aiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, aiReserveSize, 16  /* sizeof(BSTTuple<BSFixedString,BSFixedString>) */);
    return this;
}
}   // namespace ns_BSTArray_BSTTuple_BSFixedString_BSFixedString_BSScrapArrayAllocator_ctor

// @f4 0x14160bd20  bscore/BSTArray.inl:72
namespace ns_BSTArray_ctor_BSTObjectArena {
struct Sub { uint64_t unk; };
extern "C" void BSTArrayBase_ctor(Sub* s);
extern "C" void BSTArray_InitialSetup_BSTObjectArena(void* self, uint32_t a, uint32_t b);
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    Sub sub18;
    Obj(uint32_t a, uint32_t b) : unk00(0), unk08(0), unk10(0) {
        BSTArrayBase_ctor(&sub18);
        BSTArray_InitialSetup_BSTObjectArena(this, a, b);
    }
};
Obj* BSTArray_ctor_BSTObjectArena(Obj* self, uint32_t aiReserveSize, uint32_t aiInitialSize) {
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    BSTArrayBase_ctor(&self->sub18);
    BSTArray_InitialSetup_BSTObjectArena(self, aiReserveSize, aiInitialSize);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTObjectArena

// @f4 0x14160bd70  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTSmartPointer_BSAnimationGraphManager {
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
RecordArray* BSTArray_ctor_BSTSmartPointer_BSAnimationGraphManager(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTSmartPointer_BSAnimationGraphManager

// @f4 0x14160bd90  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BShkbAnimationGraph_8 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor_BShkbAnimationGraph_8(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    BSTArrayBase_ctor((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace ns_BSTArray_ctor_BShkbAnimationGraph_8

// @f4 0x14160bdc0  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_BSAnimationGraphManager: construct the array allocator and base, then return it.
void* BSTArray_ctor_BSAnimationGraphManager(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x14160bf10  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_ctor_BShkbAnimationGraph {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_ctor_BShkbAnimationGraph(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    BSTArrayBase_ctor((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace ns_BSTSmallArray_ctor_BShkbAnimationGraph

// @f4 0x14160bf80  bscore/bsttuple.h:31
void BSFixedString_ctor_2(NiObject* object1, NiObject* object2);

NiObject* BSTTuple_BSFixedString_BSFixedString_ctor_BSAnimationGraphManager(NiObject* object1, NiObject* object2)
{
    BSFixedString_ctor_2(object1, object2);
    BSFixedString_ctor_2(reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object1) + 8),
                   reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object2) + 8));
    return object1;
}

// @f4 0x14160c050
namespace ns_BSScrapArray_dtor_BSTObjectArena {
extern void BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_dtor(void* elem);
extern void BSScrapArrayAllocator_Deallocate(void* self);
extern void BSTArrayBase_dtor(void* base);

void BSScrapArray_dtor_BSTObjectArena(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* data = *reinterpret_cast<uint8_t**>(base + 0x8);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(base + 0x18);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_dtor(data);
                data += 0x40;
                --n;
            } while (n != 0);
        }
        BSScrapArrayAllocator_Deallocate(self);
        *reinterpret_cast<uint32_t*>(base + 0x18) = 0;
    }
    BSTArrayBase_dtor(base + 0x18);
}
}   // namespace ns_BSScrapArray_dtor_BSTObjectArena

// @f4 0x14160c0b0  bscore/BSTArray.inl:155
extern void BSTArrayBase_dtor(uint64_t);
extern void BSScrapArrayAllocator_Deallocate(uint64_t);
extern void BSFixedString_dtor(uint64_t);

void BSTArray_BSTTuple_BSFixedString_BSFixedString_BSScrapArrayAllocator_dtor(int64_t self)
{
  int64_t value1;
  uint64_t value2;

  value1 = *(int64_t *)(self + 8);
  if (value1 != 0) {
    if (*(uint32_t *)(self + 0x18) != 0) {
      value2 = (uint64_t)*(uint32_t *)(self + 0x18);
      do {
        BSFixedString_dtor((uint64_t)(value1 + 8));
        BSFixedString_dtor((uint64_t)(value1));
        value1 = value1 + 0x10;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSScrapArrayAllocator_Deallocate((uint64_t)(self));
    *(uint32_t *)(self + 0x18) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(self + 0x18));
  return;
}

// @f4 0x14160c120  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTObjectArena {
extern void BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_dtor(void* elem);
extern void BSScrapArrayAllocator_Deallocate(void* self);
extern void BSTArrayBase_dtor(void* base);

void BSTArray_dtor_BSTObjectArena(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* data = *reinterpret_cast<uint8_t**>(base + 0x8);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(base + 0x18);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_dtor(data);
                data += 0x40;
                --n;
            } while (n != 0);
        }
        BSScrapArrayAllocator_Deallocate(self);
        *reinterpret_cast<uint32_t*>(base + 0x18) = 0;
    }
    BSTArrayBase_dtor(base + 0x18);
}
}   // namespace ns_BSTArray_dtor_BSTObjectArena

// @f4 0x14160c180  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BShkbAnimationGraph_8 {
class BShkbAnimationGraph {
public:
    virtual void DeleteThis(int32_t flags);  // vtable slot 0

    long uiRefCount;  // +0x08
};
struct SmallArray {
    uint32_t m_flags;   // +0x00
    uint32_t m_pad04;
    union {
        void* m_pData;     // +0x08 (heap block when not inline)
        void* m_inline[1]; // +0x08 (inline element)
    };
    uint32_t m_size;    // +0x10

    // Returns the element block, inline or heap.  src: reasoned name
    inline void** GetData()
    {
        return (m_flags >> 31) != 0 ? (void**)&m_pData : (void**)m_pData;
    }
};
// Releases the array's backing storage.  src: reasoned name
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void* array);
// The shared array base teardown.  src: reasoned name
extern "C" void BSTArrayBase_dtor(void* base);

// Drops the elements' references and tears down the array.  src: reasoned name
void DestroySmallArray(SmallArray* self)
{
    void** data = self->GetData();
    if (data != NULL) {
        uint32_t count = self->m_size;
        void** element = self->GetData();
        if (count != 0) {
            size_t remaining = count;
            do {
                BShkbAnimationGraph* ref = (BShkbAnimationGraph*)*element;
                if (ref != NULL && _InterlockedDecrement(&ref->uiRefCount) == 0)
                    ref->DeleteThis(1);
                ++element;
            } while (--remaining);
        }
        BSTSmallArrayHeapAllocatorCore_Deallocate(self);
        self->m_size = 0;
    }
    BSTArrayBase_dtor(&self->m_size);
}
}   // namespace ns_BSTArray_dtor_BShkbAnimationGraph_8

// @f4 0x14160c210  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSAnimationGraphManager {
typedef uint64_t code_t(...);


void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t) throw();
void BSTArrayHeapAllocator_dtor(uint64_t);

void BSTArray_dtor_BSAnimationGraphManager(uint64_t *self)
{
  int * __restrict pi1;
  uint64_t *pu3;
  uint64_t *pu2;
  uint64_t u4;

  pu3 = (uint64_t *)*self;
  if (pu3 != (uint64_t *)0x0) {
    if (*(uint32_t *)(0x2 + self) != 0) {
      u4 = (uint64_t)*(uint32_t *)(self + 2);
      do {
        *pu3 = *pu3 & 0xfffffffffffffffe;
        pu2 = (uint64_t *)*pu3;
        if (*pu3 != 0) {
          pi1 = (int *)(pu2 + 1); if (_InterlockedDecrement((long *)pi1) == 0) {
            (**(code_t **)*pu2)(pu2,1);
          }
        }
        u4 = u4 - 1;
        pu3 = pu3 + 1;
      } while (u4);
    }
    BSTArrayHeapAllocator_Deallocate((uint64_t)(self));
    *(uint32_t *)(self + 2) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(self + 2));
  BSTArrayHeapAllocator_dtor((uint64_t)(self));
  return;
}
}   // namespace ns_BSTArray_dtor_BSAnimationGraphManager

// @f4 0x14160c310  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSAnimationGraphLoadScrapper {
class BSFixedString {
public:
    ~BSFixedString();
    const char* data;
};

struct Entry {
    BSFixedString key;
    uint64_t unk08;
    void* ptr10;
};

extern "C" void BSTScatterTableKernel_NoOpFunctor_BSAnimationGraphLoadScrapper(Entry* entry, uint64_t* out);

struct Map {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10[25];
    Entry* items;

    void BSTScatterTableBase_dtor_BSAnimationGraphLoadScrapper();
};

void Map::BSTScatterTableBase_dtor_BSAnimationGraphLoadScrapper() {
    Entry* cur = items;
    if (cur != nullptr) {
        uint32_t n = count;
        if (n != 0) {
            do {
                --n;
                if (cur->ptr10 != nullptr) {
                    BSTScatterTableKernel_NoOpFunctor_BSAnimationGraphLoadScrapper(cur, &cur->unk08);
                    cur->ptr10 = nullptr;
                    cur->key.~BSFixedString();
                }
                ++cur;
            } while (n != 0);
        }
        count = 0;
        unk08 = 0;
        items = nullptr;
        unk0c = 0;
    } else {
        count = 0;
        unk08 = 0;
        unk0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BSAnimationGraphLoadScrapper

// @f4 0x14160c420  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_BSAnimationGraphManager {
// A reference-counted object; slot 0 is its deleting destructor.
struct BShkbAnimationGraph {
    virtual void DeleteThis(uint32_t flags);
    long uiRefCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer {
    BShkbAnimationGraph* object;

    SmartPointer* BSTSmartPointer_operator_assign_BSAnimationGraphManager(const SmartPointer& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer* SmartPointer::BSTSmartPointer_operator_assign_BSAnimationGraphManager(const SmartPointer& aRhs)
{
    BShkbAnimationGraph* newObject = aRhs.object;
    BShkbAnimationGraph* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->uiRefCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->uiRefCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSAnimationGraphManager

// @f4 0x14160c610
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTObjectArena_scalar_deleting_dtor_BSFixedString(void* apArg1, int apArg2)
{
    BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_dtor(apArg1, apArg2);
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

// @f4 0x14160c670
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSAnimationGraphLoadScrapper {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSAnimationGraphLoadScrapper(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSAnimationGraphLoadScrapper

// @f4 0x14160c6d0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSAnimationGraphManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSAnimationGraphManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSAnimationGraphManager_dtor(apArg1, apArg2);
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

// @f4 0x14160c730
namespace ns_BSAnimationGraphManager_DependentManagerSmartPtr_scalar_deleting_dtor {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

typedef void (*FUN_VTABLE_DTOR)(void*, int);

struct RefCounted {
    void** vtable;
    volatile long refCount;
};

extern "C" void* BSAnimationGraphManager_DependentManagerSmartPtr_scalar_deleting_dtor(uint64_t* self, int flags)
{
    *self &= 0xFFFFFFFFFFFFFFFEULL;
    RefCounted* obj = reinterpret_cast<RefCounted*>(*self);
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            FUN_VTABLE_DTOR dtor =
                reinterpret_cast<FUN_VTABLE_DTOR>(obj->vtable[0]);
            dtor(obj, 1);
        }
    }
    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSAnimationGraphManager_DependentManagerSmartPtr_scalar_deleting_dtor

// @f4 0x14160c7c0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTTuple_BSFixedString_BSFixedString_BSScrapArrayAllocator_Add {
// The engine's fixed string; only its copy constructor is needed here.
// src: modding community (BSFixedString)
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& rhs) throw();

    void* m_pData;  // 0x00
};

// The element stored in the array.  src: reasoned name
struct NamePair
{
    BSFixedString m_kFirst;   // 0x00
    BSFixedString m_kSecond;  // 0x08
};

// The scrap-backed allocator embedded in the array.  src: reasoned name
struct ScrapAllocator
{
    void* m_pHeap;        // 0x00
    void* m_pData;        // 0x08
    uint32_t m_uCapacity; // 0x10
};

// The array itself: allocator followed by the element count.  src: reasoned name
struct NamePairArray
{
    ScrapAllocator m_kAllocator;  // 0x00
    BSTArrayBase m_kBase;         // 0x18
};

// The stack functor used for one insertion.  src: reasoned name
struct ScrapFunctor
{
    void* m_pVtable;      // 0x00
    ScrapAllocator* m_pAllocator;  // 0x08
};

extern "C" char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];  // BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vtable
extern "C" char BSTArrayBase_IAllocatorFunctor_vftable[];  // BSTArrayBase::IAllocatorFunctor vtable

// src: reasoned name — appends a copy of the pair to the array.
uint32_t BSTArray_BSTTuple_BSFixedString_BSFixedString_BSScrapArrayAllocator_Add(NamePairArray* self, const NamePair* aValue)
{
    uint32_t capacity = self->m_kAllocator.m_uCapacity;

    ScrapFunctor functor;
    functor.m_pAllocator = &self->m_kAllocator;
    functor.m_pVtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;

    uint32_t index = self->m_kBase.AddUninitialized(
        *(BSTArrayBase::IAllocatorFunctor*)&functor, capacity, sizeof(NamePair));

    functor.m_pVtable = BSTArrayBase_IAllocatorFunctor_vftable;

    if (index != 0xffffffffu)
    {
        NamePair* element = (NamePair*)((char*)self->m_kAllocator.m_pData + index * sizeof(NamePair));
        if (element)
            new (element) NamePair(*aValue);
    }

    return index;
}
}   // namespace ns_BSTArray_BSTTuple_BSFixedString_BSFixedString_BSScrapArrayAllocator_Add

// @f4 0x14160c870  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTTuple_BSFixedString_BSFixedString_BSTArrayHeapAllocator_Add {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other) throw();

    const char* data;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A pair of strings.
struct Unknown_Item {
    BSFixedString unk00;
    BSFixedString unk08;
};

static const uint32_t kUnknown_ItemSize = 16;

// A BSTArray of string pairs on the heap allocator.
class Unknown_Array {
public:
    Unknown_Item* Data() const { return static_cast<Unknown_Item*>(allocator.data); }

    uint32_t Push(const Unknown_Item& item);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a copy of the item and returns its index, or -1 when the array could not grow.
uint32_t Unknown_Array::Push(const Unknown_Item& aValue)
{
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, kUnknown_ItemSize);
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xffffffff) {
        new (&Data()[index]) Unknown_Item(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTTuple_BSFixedString_BSFixedString_BSTArrayHeapAllocator_Add

// @f4 0x14160c920  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSTSmartPointer_BSAnimationGraphChannel_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator {
// The heap block of a scrap array (memory from the thread's scrap heap).  src: RTTI (class key from
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator {
public:
    ScrapHeap* allocator;
    void* data;
    uint32_t capacity;

    uint32_t GetCapacity() const { return capacity; }
};

// An object with an intrusive reference count at +8.
struct BSAnimationGraphChannel {
    void* m_unk00;
    volatile long m_refCount;
};

// A smart pointer to such an object: copying it takes a reference.
struct EntryPointer8 {
    BSAnimationGraphChannel* m_object;

    EntryPointer8(const EntryPointer8& a_rhs) :
        m_object(a_rhs.m_object)
    {
        if (a_rhs.m_object)
            _InterlockedIncrement(&a_rhs.m_object->m_refCount);
    }
};

// A scrap array of smart pointers.
struct EntryPointerScrapArray : BSScrapArrayAllocator {
    BSTArrayBase base;

    uint32_t BSTArray_Add_BSTSmartPointer_BSAnimationGraphChannel_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator(const EntryPointer8& a_item);
};

// Appends a copy of a_item; returns its index, or 0xFFFFFFFF when the array could not grow.
uint32_t EntryPointerScrapArray::BSTArray_Add_BSTSmartPointer_BSAnimationGraphChannel_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator(const EntryPointer8& aValue)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(EntryPointer8));
    if (index != 0xFFFFFFFF)
        new (&static_cast<EntryPointer8*>(data)[index]) EntryPointer8(aValue);
    return index;
}
}   // namespace ns_BSTArray_Add_BSTSmartPointer_BSAnimationGraphChannel_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator

// @f4 0x14160c990  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSAnimationGraphManager {
struct Counted {
    uint64_t field_00;
    uint32_t refCount;
};

struct CountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_Add_BSAnimationGraphManager(CountedArray* array, Counted** aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        Counted** slot = &static_cast<Counted**>(array->allocator.data)[index];
        if (slot) {
            *slot = *aValue;
            if (*aValue) {
                _InterlockedIncrement((&(*aValue)->refCount));
            }
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSAnimationGraphManager

// @f4 0x14160ca00  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BShkbAnimationGraph_8 {
// The heap block of a small array: up to N bytes are kept inside the object (the top bit of the capacity word says so),
// more go to the heap.  src: RTTI (class key and size from BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8>>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        void* heap;
        char inlineData[N];
    } data;
};

// An object with an intrusive reference count at +8.
struct BShkbAnimationGraph {
    void* m_unk00;
    volatile long m_refCount;
};

// A smart pointer to such an object: copying it takes a reference.
struct EntryPointer8 {
    BShkbAnimationGraph* m_object;

    EntryPointer8(const EntryPointer8& a_rhs) :
        m_object(a_rhs.m_object)
    {
        if (a_rhs.m_object)
            _InterlockedIncrement(&a_rhs.m_object->m_refCount);
    }
};

// A small array of smart pointers (8 bytes inside the object).
struct EntryPointerSmallArray : BSTSmallArrayHeapAllocator<8> {
    BSTArrayBase base;

    uint32_t BSTArray_Add_BShkbAnimationGraph_8(const EntryPointer8& a_item);
};

// Appends a copy of a_item; returns its index, or -1 when the array could not grow.
uint32_t EntryPointerSmallArray::BSTArray_Add_BShkbAnimationGraph_8(const EntryPointer8& aValue)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > functor(this);
    uint32_t index = base.AddUninitialized(functor, capacity, sizeof(EntryPointer8));
    if (index != 0xFFFFFFFF) {
        EntryPointer8* items = local ? reinterpret_cast<EntryPointer8*>(data.inlineData) : static_cast<EntryPointer8*>(data.heap);
        new (&items[index]) EntryPointer8(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BShkbAnimationGraph_8

// @f4 0x14160ca80  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTTuple_BSFixedString_BSScrapArrayAllocator {
class BGSKeyword;
class ScrapHeap;

// BSTTuple<BGSKeyword*, uint>
struct BSTTupleBGSKeywordUint {
    BGSKeyword* first;   // 0x00
    uint32_t second;     // 0x08
};

// BSTArray<BSTTuple<BGSKeyword*,uint>, BSScrapArrayAllocator>
struct BSTTupleBGSKeywordUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
};

// Makes room for one more item at the end, growing the block when needed;
// returns its index, or -1.
uint32_t BSTArray_AddUninitialized_BSFixedString_BSScrapArrayAllocator(BSTTupleBGSKeywordUintArrayScrap* array)
{
    uint32_t currentCapacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    return array->AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleBGSKeywordUint));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTTuple_BSFixedString_BSScrapArrayAllocator

// @f4 0x14160cac0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BShkbAnimationGraph_8 {
// Small inline storage for seven pointers followed by the growable array.  // src: RTTI
template <int N>
class BSTSmallArrayHeapAllocator {
public:
    void* data[N - 1];
    uint32_t capacity;
};

struct SmallPtrArray {
    uint32_t count;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    BSTArrayBase items;
};

// Appends one uninitialized slot to the small array.  // src: RTTI
uint32_t BSTArray_AddUninitialized_BShkbAnimationGraph_8(SmallPtrArray* self)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > alloc(
        reinterpret_cast<BSTSmallArrayHeapAllocator<8>*>(self));
    return self->items.AddUninitialized(alloc, self->count & ~(1u << 31), 8);
}
}   // namespace ns_BSTArray_AddUninitialized_BShkbAnimationGraph_8

// @f4 0x14160cb00  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSAnimationGraphManager {
struct BSAnimationGraphManager_DependentManagerSmartPtr;  // BSAnimationGraphManager::DependentManagerSmartPtr

// BSTArray<BSAnimationGraphManager::DependentManagerSmartPtr, BSTArrayHeapAllocator>
struct BSAnimationGraphManager_DependentManagerSmartPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSAnimationGraphManager_DependentManagerSmartPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSAnimationGraphManager::DependentManagerSmartPtr) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSAnimationGraphManager

// @f4 0x14160cb40  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_Begin_BShkbAnimationGraph {
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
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
Cursor* BSTObjectArena_Begin_BShkbAnimationGraph(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_Begin_BShkbAnimationGraph

// @f4 0x14160cbc0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSActiveGraphIfInactiveEvent {
struct BSTEventSinkBSActiveGraphIfInactiveEvent;  // BSTEventSink<BSActiveGraphIfInactiveEvent>

// BSTArray<BSTEventSink<BSActiveGraphIfInactiveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSActiveGraphIfInactiveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSActiveGraphIfInactiveEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSActiveGraphIfInactiveEvent

// @f4 0x14160cbf0  bscore/BSTArray.inl:1188
void BSFixedString_dtor(uint64_t);
void BSScrapArrayAllocator_Deallocate(uint64_t);

void BSTArray_Clear_BSTTuple_BSFixedString(int64_t self,char abFreeMemory)

{
  int64_t value1;
  uint64_t value2;

  value1 = *(int64_t *)(self + 8);
  if (value1 != 0) {
    if (*(uint32_t *)(self + 0x18) != 0) {
      value2 = (uint64_t)*(uint32_t *)(self + 0x18);
      do {
        BSFixedString_dtor((uint64_t)(value1 + 8));
        BSFixedString_dtor((uint64_t)(value1));
        value1 = value1 + 0x10;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (abFreeMemory != '\0') {
      BSScrapArrayAllocator_Deallocate((uint64_t)(self));
    }
    *(uint32_t *)(self + 0x18) = 0;
  }
  return;
}

// @f4 0x14160cc70  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTObjectArena {
extern "C" void BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_dtor(void*);
extern "C" void BSScrapArrayAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t v6;
    uint64_t v7;
};
struct Arr {
    uint64_t u0;
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_Clear_BSTObjectArena(Arr* arr, bool abFreeMemory) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTObjectArena

// @f4 0x14160cce0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BShkbAnimationGraph_8 {
// A reference-counted object.  src: modding community (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;
};

// A counted pointer whose release deletes the object.
struct RefPtr {
    ~RefPtr() {
        NiRefObject* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            delete held;
        }
    }

    NiRefObject* object;
};

struct RefPtrArray;
void BSTSmallArrayHeapAllocatorCore_Deallocate(RefPtrArray* array);

// A BSTSmallArray<RefPtr, 1>.  src: modding community (BSTSmallArray)
struct RefPtrArray {
    RefPtr* GetData() { return (capacity >> 31) ? reinterpret_cast<RefPtr*>(&local) : static_cast<RefPtr*>(heap); }

    void BSTArray_Clear_BShkbAnimationGraph_8(bool freeMemory);

    uint32_t capacity;
    uint32_t unk04;
    union {
        void* heap;
        NiRefObject* local;
    };
    uint32_t size;
};

// Releases every pointer, optionally frees the block, and empties the array.
void RefPtrArray::BSTArray_Clear_BShkbAnimationGraph_8(bool abFreeMemory) {
    if (GetData()) {
        uint32_t count = size;
        RefPtr* entry = GetData();
        if (count) {
            size_t remaining = count;
            do {
                entry->~RefPtr();
                ++entry;
            } while (--remaining);
        }
        if (abFreeMemory) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BShkbAnimationGraph_8

// @f4 0x14160cd70  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSAnimationGraphManager {
// src: reasoned name (BSTArray<T>::Clear(bool freeMemory) shape): releases every tagged smart pointer in the array
// (low bit = tag, cleared first), optionally frees the block, and empties it.

class BSAnimationGraphManager
{
public:
    virtual ~BSAnimationGraphManager();

    volatile long refCount;   // 08
};

// A smart pointer whose low bit carries a flag.
struct TaggedPtr
{
    ~TaggedPtr()
    {
        bits &= ~(uintptr_t)1;
        BSAnimationGraphManager* object = (BSAnimationGraphManager*)bits;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }

    uintptr_t bits;
};

class TaggedPtrArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void Clear(bool freeMemory);
};

void TaggedPtrArray::Clear(bool abFreeMemory)
{
    TaggedPtr* items = (TaggedPtr*)data;
    if (items) {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i) {
            items->~TaggedPtr();
            ++items;
        }
        if (abFreeMemory)
            Deallocate();
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSAnimationGraphManager

// @f4 0x14160cdf0  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_BSTObjectArena {

struct BSTObjectArenaScrapAllocBase;
extern void BSTObjectArenaScrapAllocBase_ctor(BSTObjectArenaScrapAllocBase*) throw();

struct BSTObjectArenaScrapAllocBase {
    ScrapHeap* scrapHeap;
    BSTObjectArenaScrapAllocBase() { BSTObjectArenaScrapAllocBase_ctor(this); }
};
struct BSTObjectArenaScrapAlloc : private BSTObjectArenaScrapAllocBase {};

template<class T, class Allocator, unsigned N>
class BSTObjectArena : private Allocator {
    struct Page;
    Page* head;
    Page** next;
    Page* tail;
    Page* free;
    T* end;
    T* begin;
    unsigned size;
public:
    BSTObjectArena() : head(0), next(&head), tail(0), free(0), end(0), begin(0), size(0) {}
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

typedef BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> StringArena;

template<>
// src: PC_PDB_2019 0x14160cdf0
void BSTArray<StringArena, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount)
{
    StringArena* next = static_cast<StringArena*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) StringArena;
}
}   // namespace ns_BSTArray_ConstructDefaultItems_BSTObjectArena

// @f4 0x14160ce60  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_BShkbAnimationGraph {
extern "C" void BSTArray_ConstructDefaultItems_BShkbAnimationGraph(void* self, uint32_t aiStartIndex, uint32_t aiCount)
{
    uint8_t* base;
    if ((*reinterpret_cast<uint32_t*>(self) & 0x80000000U) != 0) {
        base = reinterpret_cast<uint8_t*>(self) + 8;
    } else {
        base = *reinterpret_cast<uint8_t**>(reinterpret_cast<uint8_t*>(self) + 8);
    }
    uint64_t* elem = reinterpret_cast<uint64_t*>(base + static_cast<uint64_t>(aiStartIndex) * 8);
    if (aiCount != 0) {
        uint64_t n = aiCount;
        do {
            if (elem != nullptr) {
                *elem = 0;
            }
            ++elem;
        } while (--n);
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_BShkbAnimationGraph

// @f4 0x14160cea0  bsanimation/bsanimationgraphpublicfunctions.inl:71
void BShkbAnimationGraph_DeactivateImpl();

void BShkbAnimationGraph_Deactivate(void)
{
    BShkbAnimationGraph_DeactivateImpl();
    return;
}

// @f4 0x14160ceb0  bscore/bststatichashmap.h:59
// Does nothing (an empty override or callback).
void StaticAllocator_Deallocate_BSAnimationGraphLoadScrapper()
{
}

// @f4 0x14160cec0  bscore/BSTScatterTable.h:211
namespace ns_BSTScatterTableKernel_DestructEntry_BSAnimationGraphLoadScrapper {
void BSFixedString_dtor(void*);

class TESObjectREFR {
public:
    void BSTScatterTableKernel_DestructEntry_BSAnimationGraphLoadScrapper();
};

void TESObjectREFR::BSTScatterTableKernel_DestructEntry_BSAnimationGraphLoadScrapper()
{
    *reinterpret_cast<void**>(reinterpret_cast<char*>(this) + 0x10) = nullptr;
    BSFixedString_dtor(this);
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_BSAnimationGraphLoadScrapper

// @f4 0x14160ced0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BSTTuple_BSFixedString_BSScrapArrayAllocator {
void BSFixedString_dtor(void* member);

struct Entry
{
    void* unk00;
    void* unk08;
};

struct Owner
{
    void* unk00;
    Entry* entries;
};

void BSTArray_DestructItems_BSTTuple_BSFixedString(Owner* owner, uint32_t aiStartIndex, uint32_t aiCount)
{
    Entry* entry = &owner->entries[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        BSFixedString_dtor(&entry->unk08);
        BSFixedString_dtor(&entry->unk00);
        ++entry;
    }
}
}   // namespace ns_BSTArray_DestructItems_BSTTuple_BSFixedString_BSScrapArrayAllocator

// @f4 0x14160cf20  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BSTObjectArena {
// The same machine code as BSTArray<OptWarpToMessage,BSScrapArrayAllocator>::DestructItems(uint,uint) (0x140f2ee50); the declarations below are named after that copy's types.

// OptWarpToMessage (64 bytes)
struct OptWarpToMessage {
    // OptWarpToMessage::~OptWarpToMessage  // src: modding community (Buffout 4 PDB)
    void BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_dtor();

    uint8_t bytes[64];
};
class ScrapHeap;

// BSTArray<OptWarpToMessage, BSScrapArrayAllocator>
struct OptWarpToMessageArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSTArray_DestructItems_BSTObjectArena(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void OptWarpToMessageArrayScrap::BSTArray_DestructItems_BSTObjectArena(uint32_t aiStartIndex, uint32_t aiCount)
{
    OptWarpToMessage* item = &static_cast<OptWarpToMessage*>(data)[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; i++) {
        item->BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_dtor();
        ++item;
    }
}
}   // namespace ns_BSTArray_DestructItems_BSTObjectArena

// @f4 0x14160cf60  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BShkbAnimationGraph_8 {


struct InlineArr {
    uint32_t flags;
    uint32_t unk04;
    union {
        SmartPtr* ptr;
        uint8_t inlineBuf[8];
    };
};

void target(InlineArr* self, uint32_t aiStartIndex, uint32_t aiCount) {
    SmartPtr* base = (self->flags & 0x80000000u) ? (SmartPtr*)self->inlineBuf : self->ptr;
    SmartPtr* it = base + aiStartIndex;
    if (aiCount) {
        uint64_t n = aiCount;
        do {
            it->~SmartPtr();
            ++it;
        } while (--n);
    }
}
}   // namespace ns_BSTArray_DestructItems_BShkbAnimationGraph_8

// @f4 0x14160cfc0  bscore/BSTArray.inl:1452
struct RefCountedObject
{
    virtual void unk00(int flags) = 0;

    long refCount;
};

struct TaggedPointerArray
{
    uint64_t* items;
};

void BSTArray_DestructItems_BSAnimationGraphManager(TaggedPointerArray* array, uint32_t startIndex, uint32_t count)
{
    uint64_t* slot = &array->items[startIndex];
    for (uint32_t i = 0; i < count; ++i)
    {
        *slot &= 0xfffffffffffffffeULL;
        RefCountedObject* object = (RefCountedObject*)*slot;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            object->unk00(1);
        ++slot;
    }
}

// @f4 0x14160d070  bscore/BSTScatterTable.h:301
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSAnimationGraphManager_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSAnimationGraphManager_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}

// @f4 0x14160d0d0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSAnimationGraphLoadScrapper {
// BSTScatterTableBase_GetAtImpl_BSAnimationGraphLoadScrapper: looks a 64-bit key up in a scatter table that keeps its entries in a fixed block inside the table;
// when it is there, copies its value out. Returns whether it was found.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    return hash;
}

// A BSTScatterTable with a fixed in-place allocator of 8 entries (field names after CommonLibF4); a private stand-in
// until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    bool BSTScatterTableBase_GetAtImpl_BSAnimationGraphLoadScrapper(const uint64_t& key, uint64_t& value) const;

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
    unsigned char unknown018[0xc0];
    Entry* entries;
};

bool ScatterTable::BSTScatterTableBase_GetAtImpl_BSAnimationGraphLoadScrapper(const uint64_t& aKey, uint64_t& aValue) const
{
    uint32_t hash = HashKey(aKey);
    Entry* result = 0;
    if (entries)
    {
        Entry* entry = &entries[hash & (capacity - 1)];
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
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSAnimationGraphLoadScrapper

// @f4 0x14160d170  bssystem/bstfactory.h:124
namespace ns_BSTFactoryManager_GetFactory_BSAnimationGraphLoadScrapper {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry { uint64_t key; void* value; Entry* next; };

struct Table {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry* sentinel;
    uint8_t pad18[0xc0];
    Entry* entries;

    __forceinline Entry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x8];
    Table table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* table, const uint64_t& arName)
{
    void* value = 0;
    Entry* e = table->table.find(arName);
    if (e)
        value = e->value;
    return value;
}
}   // namespace ns_BSTFactoryManager_GetFactory_BSAnimationGraphLoadScrapper

// @f4 0x14160d230  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_BSTTuple_BSFixedString {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_BSTTuple_BSFixedString(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_BSTTuple_BSFixedString(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 16);
}
}   // namespace ns_BSTArray_InitialReserve_BSTTuple_BSFixedString

// @f4 0x14160d270  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_BSTObjectArena {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_BSTObjectArena(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_BSTObjectArena(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 64);
}
}   // namespace ns_BSTArray_InitialReserve_BSTObjectArena

// @f4 0x14160d2b0  bscore/BSTArray.inl:1495
namespace ns_BSTArray_InitialSetup_BSTObjectArena {
// The scrap allocator at the head of the owning container.  src: RTTI (vtable of
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>).
class BSScrapArrayAllocator {
public:
    ScrapHeap* data;
    uint32_t capacity;
};

// A scrap-backed array: allocator, lock, then the array's element count at +0x18.
// src: reasoned name.
class ScrapArrayContainer {
public:
    BSScrapArrayAllocator allocator;
    BSSpinLock lock;
    BSTArrayBase array;

    bool BSTArray_InitialSetup_BSTObjectArena(uint32_t minCapacity, uint32_t count);
};

extern "C" bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t itemSize);
extern "C" void BSTArray_ConstructDefaultItems_BSTObjectArena(ScrapArrayContainer* owner, uint32_t start, uint32_t count);

// Reserves at least the larger of the two sizes and constructs `count` elements.
bool ScrapArrayContainer::BSTArray_InitialSetup_BSTObjectArena(uint32_t aiReserveSize, uint32_t aiInitialSize)
{
    uint32_t capacity = aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize;
    array.size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    bool ok = BSTArrayBase_InitialReserve(&array, functor, capacity, 0x40);
    if (ok && aiInitialSize != 0) {
        BSTArray_ConstructDefaultItems_BSTObjectArena(this, 0, aiInitialSize);
        array.size = aiInitialSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_InitialSetup_BSTObjectArena

// @f4 0x14160d350  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSAnimationGraphChannel {
struct BSTSmartPointerBSAnimationGraphChannelBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<BSAnimationGraphChannel,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<BSAnimationGraphChannel,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerBSAnimationGraphChannelBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTSmartPointerBSAnimationGraphChannelBSTSmartPointerIntrusiveRefCountArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 8  /* sizeof(BSTSmartPointer<BSAnimationGraphChannel,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace ns_BSTArray_MoveItems_BSAnimationGraphChannel

// @f4 0x14160d380  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSAnimationGraphManager {
struct BSAnimationGraphManager_DependentManagerSmartPtr;  // BSAnimationGraphManager::DependentManagerSmartPtr

// BSTArray<BSAnimationGraphManager::DependentManagerSmartPtr, BSTArrayHeapAllocator>
struct BSAnimationGraphManager_DependentManagerSmartPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSAnimationGraphManager_DependentManagerSmartPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 8  /* sizeof(BSAnimationGraphManager::DependentManagerSmartPtr) */);
}
}   // namespace ns_BSTArray_MoveItems_BSAnimationGraphManager

// @f4 0x14160d3b0  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSAnimationGraphLoadScrapper()
{
}

// @f4 0x14160d3c0  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSActiveGraphIfInactiveEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_BSActiveGraphIfInactiveEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSActiveGraphIfInactiveEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSActiveGraphIfInactiveEvent_Notify

// @f4 0x14160d760  bscore/bstsingleton.h:412
// src: PC_PDB_2019 0x14160d760
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,BSAnimationGraphLoadScrapper,64,BSTSingletonImplicit> >::QInstance

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);


// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char BSTScatterTableKernel_deadbeef_BSAnimationGraphLoadScrapper;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&BSTScatterTableKernel_deadbeef_BSAnimationGraphLoadScrapper), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[(N<=8?8:N<=16?16:N<=32?32:N<=64?64:N<=128?128:N<=256?256:N<=512?512:1024)];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};


typedef BSTFactoryManager<BSFixedString, BSAnimationGraphLoadScrapper, 2, BSTSingletonImplicit> FactoryInstance;

extern unsigned int BSTSingletonImplicit_initBarrier_BSAnimationGraphLoadScrapper;
extern uint32_t BSTSingletonImplicit_local_static_guard_BSAnimationGraphLoadScrapper;
extern FactoryInstance BSTSingletonImplicit_instance_BSAnimationGraphLoadScrapper;
void atexit_BSTSingletonImplicit_instance_BSAnimationGraphLoadScrapper();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = BSTSingletonImplicit_initBarrier_BSAnimationGraphLoadScrapper;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&BSTSingletonImplicit_initBarrier_BSAnimationGraphLoadScrapper, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = BSTSingletonImplicit_initBarrier_BSAnimationGraphLoadScrapper;
            } while (uiBarrier == 1);
        }
    }

    if (!(BSTSingletonImplicit_local_static_guard_BSAnimationGraphLoadScrapper & 1))
    {
        BSTSingletonImplicit_local_static_guard_BSAnimationGraphLoadScrapper |= 1;
        new (&BSTSingletonImplicit_instance_BSAnimationGraphLoadScrapper) FactoryInstance;
        atexit(atexit_BSTSingletonImplicit_instance_BSAnimationGraphLoadScrapper);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_BSAnimationGraphLoadScrapper = 2;
    }
    return BSTSingletonImplicit_instance_BSAnimationGraphLoadScrapper;
}

// @f4 0x14160d8c0  bscore/BSTArray.inl:1040
namespace ns_BSTArray_Remove_BSAnimationGraphChannel {
struct BSAnimationGraphChannel {
    virtual void* Destroy(uint32_t flags) = 0;
    uint32_t uiRefCount;
};

struct RefArray {
    BSAnimationGraphChannel** data;
    uint32_t capacity;
    uint32_t pad_0c;
    BSTArrayBase base;
};

static inline void Release(BSAnimationGraphChannel* object)
{
    if (object && _InterlockedDecrement(&object->uiRefCount) == 0)
        object->Destroy(1);
}

// Removes a run of reference-counted elements from an array, releasing them.
void BSTArray_Remove_BSAnimationGraphChannel(RefArray* array, uint32_t aiIndex, uint32_t aiHowMany)
{
    if (aiHowMany == array->base.size) {
        BSAnimationGraphChannel** item = array->data;
        if (item) {
            if (array->base.size != 0) {
                for (uint64_t remaining = array->base.size; remaining != 0; ++item, --remaining)
                    Release(*item);
            }
            array->base.size = 0;
        }
    } else {
        BSAnimationGraphChannel** item = array->data + aiIndex;
        if (aiHowMany != 0) {
            for (uint64_t remaining = aiHowMany; remaining != 0; ++item, --remaining)
                Release(*item);
        }
        array->base.MoveItems(array->data, aiIndex, aiIndex + aiHowMany, array->base.size - aiIndex - aiHowMany, 8);
        array->base.size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_Remove_BSAnimationGraphChannel

// @f4 0x14160d9b0  bscore/BSTArray.inl:1040
namespace ns_BSTArray_Remove_BSAnimationGraphManager {
struct BSAnimationGraphManager
{
    virtual void* Delete(uint32_t flags);
    volatile long refCount;         // 0x08
};

struct Slot
{
    uint64_t bits;

    ~Slot() throw()
    {
        bits &= 0xfffffffffffffffeull;
        BSAnimationGraphManager* object = (BSAnimationGraphManager*)bits;
        if (object)
        {
            if (_InterlockedDecrement(&object->refCount) == 0)
                object->Delete(1);
        }
    }
};

class SlotArray
{
public:
    Slot* data;           // 0x00
    uint32_t capacity;              // 0x08
    uint32_t pad0c;
    BSTArrayBase base;              // 0x10

    void BSTArray_Remove_BSAnimationGraphManager(uint32_t index, uint32_t count);
};

void SlotArray::BSTArray_Remove_BSAnimationGraphManager(uint32_t aiIndex, uint32_t aiHowMany)
{
    if (aiHowMany == base.size)
    {
        if (data)
        {
            Slot* it = data;
            if (base.size)
            {
                uint64_t i = base.size;
                do
                {
                    it->~Slot();
                    ++it;
                    --i;
                } while (i != 0);
            }
            base.size = 0;
        }
        return;
    }
    Slot* it = data + aiIndex;
    if (aiHowMany)
    {
        uint64_t i = aiHowMany;
        do
        {
            it->~Slot();
            ++it;
            --i;
        } while (i != 0);
    }
    base.MoveItems(data, aiIndex, aiIndex + aiHowMany, base.size - aiIndex - aiHowMany, 8);
    base.size -= aiHowMany;
}
}   // namespace ns_BSTArray_Remove_BSAnimationGraphManager

// @f4 0x14160daa0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSAnimationGraphChannel {
struct Ref {
    void* vtbl;
    volatile long refCount;
    void Delete(int d) {
        typedef void (__fastcall *Fn)(void*, int);
        (*(Fn**)this)[0](this, d);
    }
};

struct Ptr {
    Ref* p;
    ~Ptr() {
        Ref* r = p;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            r->Delete(1);
        }
    }
};

struct Arr {
    Ptr* data;
    uint32_t pad08;
    uint32_t cap;
    uint32_t size;

    // src: reasoned name
    void __fastcall RemoveRange(uint32_t idx, uint32_t count);
};

void __fastcall Arr::RemoveRange(uint32_t aiIndex, uint32_t aiHowMany) {
    uint32_t tail = size - aiIndex - aiHowMany;
    uint32_t moveCnt = aiHowMany;
    if (tail < aiHowMany) {
        moveCnt = tail;
    }
    Ptr* p = &data[aiIndex];
    if (aiHowMany) {
        uint64_t i = aiHowMany;
        do {
            p->~Ptr();
            ++p;
            --i;
        } while (i);
    }
    ((BSTArrayBase*)&size)->MoveItems(data, aiIndex, size - moveCnt, moveCnt, 8);
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BSAnimationGraphChannel

// @f4 0x14160db90  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_BSTTuple_BSFixedString_BSScrapArrayAllocator {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_BSFixedString(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_BSFixedString(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 16);
}
}   // namespace ns_BSTArray_SetAllocSize_BSTTuple_BSFixedString_BSScrapArrayAllocator

// @f4 0x14160dbd0  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_BSTTuple_BSFixedString {
struct ArrayReserveStorage : BSTArrayHeapAllocator, BSTArrayBase {
    bool ReserveItems16(uint32_t minimumCount);
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* elements, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t minimumCount, uint32_t itemSize);

// src: REASONED reserves capacity for an array with 16-byte elements.
bool ArrayReserveStorage::ReserveItems16(uint32_t aiAllocSize) {
    const uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase_SetAllocSize(this, allocator, currentCapacity, aiAllocSize, 16);
}
}   // namespace ns_BSTArray_SetAllocSize_BSTTuple_BSFixedString

// @f4 0x14160dc10  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_BShkbAnimationGraph_8 {
struct BSTSmartPointerBShkbAnimationGraphBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<8>>
struct BSTSmartPointerBShkbAnimationGraphBSTSmartPointerIntrusiveRefCountArraySmall8 : BSTSmallArrayHeapAllocator<8>, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSTSmartPointerBShkbAnimationGraphBSTSmartPointerIntrusiveRefCountArraySmall8::SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8>> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, aiAllocSize, 8  /* sizeof(BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace ns_BSTArray_SetAllocSize_BShkbAnimationGraph_8

// @f4 0x14160dc80  bscore/BSTArray.inl:380
namespace ns_BSTArray_SetSize_BShkbAnimationGraph {

// An array of reference-counted pointers whose storage is either inline or on the heap.
struct RefObjectArray {
    uint32_t capacity;
    union {
        RefObject** heapItems;
        RefObject* inlineItems[1];
    };
    uint32_t size;

    bool IsInline() const { return (capacity >> 31) != 0; }
    RefObject** GetItems() { return IsInline() ? inlineItems : heapItems; }
};

bool BSTSmallArrayHeapAllocatorCore_Allocate(RefObjectArray* array, uint32_t count, uint32_t itemSize, uint32_t alignment);
bool BSTSmallArrayHeapAllocatorCore_Reallocate(RefObjectArray* array, uint32_t count, uint32_t oldSize, uint32_t shift, uint32_t back, uint32_t itemSize, uint32_t alignment);
void BSTArray_ConstructDefaultItems_BShkbAnimationGraph(RefObjectArray* array, uint32_t first, uint32_t count);
void BSTArray_DestructItems_BShkbAnimationGraph_8(RefObjectArray* array, uint32_t first, uint32_t count);

bool BSTArray_SetSize_BShkbAnimationGraph(RefObjectArray* array, uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        RefObject** items = array->GetItems();
        if (items) {
            uint32_t count = array->size;
            items = array->GetItems();
            if (count != 0) {
                for (uint64_t i = count; i != 0; --i) {
                    RefObject* object = *items;
                    if (object && _InterlockedDecrement(&object->refCount) == 0) {
                        delete object;
                    }
                    ++items;
                }
            }
            array->size = 0;
        }
    } else if (aiNewSize == array->size) {
        result = true;
    } else {
        uint32_t capacity = array->capacity & 0x7FFFFFFF;
        if (aiNewSize > capacity) {
            if (capacity == 0) {
                result = BSTSmallArrayHeapAllocatorCore_Allocate(array, aiNewSize, 8, 8);
            } else {
                result = BSTSmallArrayHeapAllocatorCore_Reallocate(array, aiNewSize, array->size, 0, 0, 8, 8);
            }
            if (result) {
                BSTArray_ConstructDefaultItems_BShkbAnimationGraph(array, array->size, aiNewSize - array->size);
            }
        } else if (aiNewSize < array->size) {
            BSTArray_DestructItems_BShkbAnimationGraph_8(array, aiNewSize, array->size - aiNewSize);
        } else {
            BSTArray_ConstructDefaultItems_BShkbAnimationGraph(array, array->size, aiNewSize - array->size);
        }
    }
    if (result) {
        array->size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_SetSize_BShkbAnimationGraph

// @f4 0x14160de70  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_begin_BShkbAnimationGraph {
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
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
Cursor* BSTObjectArena_begin_BShkbAnimationGraph(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_begin_BShkbAnimationGraph

// @f4 0x142adfef0  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationGraphManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationGraphManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationGraphManager);
}

// @f4 0x142adff00  bsanimation/BSSubGraphDataTypes.h:71
extern char EmptyIdentifierSC_BSAnimationGraphManager;
void SubgraphIdentifier_ctor_uint64(void *object, int value);

void init_SubgraphDataUtils_EmptyIdentifierSC_BSAnimationGraphManager() { SubgraphIdentifier_ctor_uint64(&EmptyIdentifierSC_BSAnimationGraphManager, 0); }

// @f4 0x142bfc090
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationGraphManager()
{
}

// @f4 0x142bfc0a0
namespace ns_atexit_BSTSingletonImplicit_instance_BSAnimationGraphLoadScrapper {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char instance_at_8_BSAnimationGraphManager;
void BSTScatterTableBase_dtor_BSAnimationGraphLoadScrapper(void *object);

void atexit_BSTSingletonImplicit_instance_BSAnimationGraphLoadScrapper() { BSTScatterTableBase_dtor_BSAnimationGraphLoadScrapper(&instance_at_8_BSAnimationGraphManager); }
}   // namespace ns_atexit_BSTSingletonImplicit_instance_BSAnimationGraphLoadScrapper
