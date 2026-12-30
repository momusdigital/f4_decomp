// src/f4staging/f4blk_140400000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x140400050
namespace f4m_140400050 {
uint64_t FUN_1403ffea0(uint64_t, uint64_t, uint32_t, uint8_t, uint64_t);

bool FUN_140400050(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = FUN_1403ffea0(arg1, arg2, 0, 1, static_cast<uint64_t>(0));
    return static_cast<uint32_t>(callResult1) != 0;
}
}   // namespace f4m_140400050

// @f4 0x1404002c0
namespace f4m_1404002c0 {
// BSReadWriteLock (write side used here).
struct BSReadWriteLock_1404002c0
{
    void FUN_141b10930() throw();     // LockForWrite
    void FUN_141b10bf0() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

// Holds the write lock for its scope.
struct BSAutoWriteLock_1404002c0
{
    explicit BSAutoWriteLock_1404002c0(BSReadWriteLock_1404002c0* lock) throw() : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoWriteLock_1404002c0() throw()
    {
        if (lock)
            lock->FUN_141b10bf0();
    }

    BSReadWriteLock_1404002c0* lock;
};

struct Closure_1404002c0
{
    void** first;
    void* second;
};

struct ItemList_1404002c0
{
    void FUN_14041bc10(Closure_1404002c0* item) throw();
};

struct RuntimeData_1404002c0
{
    char pad00[0x58];
    ItemList_1404002c0 items;           // 0x58
    char pad59[0x78 - 0x59];
    BSReadWriteLock_1404002c0 lock;     // 0x78
};

struct PendingItem_1404002c0
{
    void* owner;
    Closure_1404002c0* item;
};

struct Component_1404002c0
{
    void FUN_14041e7e0(PendingItem_1404002c0* pending);
};

Component_1404002c0* FUN_140154b60(void* form, uint32_t type);    // finds a component by type
void* FUN_1401a5f80();

class Reference_1404002c0
{
public:
    void FUN_1404002c0(void* first, void* second);

    char pad00[0xE0];
    void* baseForm;                     // 0xE0
    char padE8[0xF8 - 0xE8];
    RuntimeData_1404002c0* runtime;     // 0xF8
};

// Adds the item to the runtime list under its lock; without runtime data, queues it on the base form's 'CCNT' component.
void Reference_1404002c0::FUN_1404002c0(void* first, void* second)
{
    Closure_1404002c0 closure = { &first, second };
    RuntimeData_1404002c0* data = runtime;
    if (data)
    {
        BSAutoWriteLock_1404002c0 guard(&data->lock);
        data->items.FUN_14041bc10(&closure);
    }
    else if (baseForm)
    {
        Component_1404002c0* component = FUN_140154b60(baseForm, 'TNCC');
        if (component)
        {
            PendingItem_1404002c0 pending = { FUN_1401a5f80(), &closure };
            component->FUN_14041e7e0(&pending);
        }
    }
}
}   // namespace f4m_1404002c0

// @f4 0x140400450
namespace f4m_140400450 {
// Does nothing (an empty override or callback).
void FUN_140400450()
{
}
}   // namespace f4m_140400450

// @f4 0x140400460
namespace f4m_140400460 {
// Does nothing (an empty override or callback).
void FUN_140400460()
{
}
}   // namespace f4m_140400460

// @f4 0x140400590
namespace f4m_140400590 {
// Returns the fourth float argument unchanged.
float FUN_140400590(float, float, float, float value) { return value; }
}   // namespace f4m_140400590

// @f4 0x1404005a0
namespace f4m_1404005a0 {
// addr: 0x1404005a0
// src: FUN

struct ExtraData_1404005a0
{
    uint8_t unk00[0x18];
    uint8_t storage[0x08];
};

struct ExtraDataList_1404005a0
{
    uint8_t unk00[0x08];
    uint8_t baseExtraList[0x18];
    uint8_t readWriteLock[0x08];
};

struct Owner_1404005a0
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual float getBase(const void* avInfo) const = 0;
    uint8_t unk08_pad[0xa0];
    ExtraDataList_1404005a0* extraList;
};

void FUN_141b10930(void* lock);
ExtraData_1404005a0* FUN_140080680(const void* baseExtraList, uint8_t type);
void FUN_141b10bf0(void* lock);
const float* FUN_140e25ec0(const void* storage, const void* avInfo);
float FUN_140e25880(const float* modifiers);

struct BSAutoReadLock_1404005a0
{
    void* lock;
};

float FUN_1404005a0(const Owner_1404005a0* owner, const void* avInfo)
{
    float value = owner->getBase(avInfo);
    ExtraDataList_1404005a0* extraList = owner->extraList;
    ExtraData_1404005a0* extra;
    {
        BSAutoReadLock_1404005a0 guard = { &extraList->readWriteLock };
        FUN_141b10930(guard.lock);
        extra = FUN_140080680(&extraList->baseExtraList, 0xc2);
        if (guard.lock)
            FUN_141b10bf0(guard.lock);
    }
    if (extra)
    {
        void* storage = &extra->storage;
        if (storage)
        {
            const float* modifiers = FUN_140e25ec0(storage, avInfo);
            value += modifiers ? FUN_140e25880(modifiers) : 0.0f;
        }
    }
    return value;
}
}   // namespace f4m_1404005a0

// @f4 0x1404007a0
namespace f4m_1404007a0 {
uint64_t FUN_140418140(uint64_t);
uint64_t FUN_140e25c40(uint64_t, uint64_t, float);
uint64_t FUN_140412400(uint64_t, uint64_t);
class DispatchInterface1404007a0_4d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t FUN_14042bfc0(uint64_t, uint64_t);

uint64_t FUN_1404007a0(uint64_t arg1, uint64_t arg2, float arg3)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint64_t callResult1 = FUN_140418140(arg1 - 0x58);
    FUN_140e25c40(callResult1, arg2, arg3);
    FUN_140412400(arg1 - 0x58, arg2);
    reinterpret_cast<DispatchInterface1404007a0_4d*>(arg1 - 0x58)->Invoke(0x80000000u);
    localState1.value1 = arg2;
    localState1.value2 = arg1 - 0x58;
    const uint64_t callResult5 = FUN_14042bfc0(arg1 + 0x8, reinterpret_cast<uintptr_t>(&localState1));
    return callResult5;
}
}   // namespace f4m_1404007a0

// @f4 0x1404009d0
namespace f4m_1404009d0 {
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
};

class BaseExtraList
{
public:
    BSExtraData* GetExtraData(uint8_t aeType) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

class ExtraDataList
{
public:
    uint64_t unk00;
    BaseExtraList baseExtraList;
    BSReadWriteLock lock;
};

struct LockHolder
{
    BSReadWriteLock* pLock;
};

class ActorValueInfo
{
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint32_t unk168;
    uint32_t uFlags;
};

struct Modifiers
{
    uint32_t unk00;
    uint32_t unk04;
    float unk08;
};

class ActorValueStorage
{
public:
    const Modifiers* GetModifiers(const ActorValueInfo& arInfo) const;
};

class ExtraActorValueStorage : public BSExtraData
{
public:
    ActorValueStorage storage;
};

class TESObjectREFR
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void ModifyActorValue(unsigned int aeType, const ActorValueInfo& arInfo, float afAmount);
    virtual void unk38();
    virtual void RestoreActorValue(const ActorValueInfo& arInfo, float afAmount);

    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    ExtraDataList* unkA8;
};

// src: PC_PDB_2019 0x1404009d0
void TESObjectREFR::RestoreActorValue(const ActorValueInfo& arInfo, float afAmount)
{
    ExtraDataList* pExtraList = unkA8;
    LockHolder holder;
    holder.pLock = &pExtraList->lock;
    holder.pLock->LockForRead();
    BSExtraData* pExtra = pExtraList->baseExtraList.GetExtraData(0xC2);
    if (holder.pLock)
        holder.pLock->UnlockRead();
    if (!pExtra)
        return;
    ActorValueStorage* pStorage = &static_cast<ExtraActorValueStorage*>(pExtra)->storage;
    if (!pStorage)
        return;
    const Modifiers* pMods = pStorage->GetModifiers(arInfo);
    if (!pMods)
        return;
    if (afAmount > 0.0f && pMods->unk08 < 0.0f)
    {
    }
    else
    {
        uint8_t uBits = (uint8_t)(arInfo.uFlags >> 26);
        if ((uBits & 1) != 0 && afAmount > 0.0f)
            afAmount = -afAmount;
        else
            return;
    }
    ModifyActorValue(2, arInfo, afAmount);
}
}   // namespace f4m_1404009d0

// @f4 0x140400b30
namespace f4m_140400b30 {
namespace BSContainer
{
enum ForEachResult
{
    kContinue = 0,
    kAbort = 1
};
}

struct TESObjectREFR;
struct ExtraDataList;

struct RefHolder
{
    uint8_t pad[0x28];
    unsigned refCount;
};

struct UIntHandle
{
    unsigned bits;
};

extern unsigned DAT_1438cce04;
void FUN_14000a8a0(uint32_t* handle, RefHolder* ref);
UIntHandle* FUN_14008b620(const ExtraDataList* extra, uint32_t* out);

struct TESObjectREFR
{
    struct FindRefFunctor
    {
        RefHolder* ref;    // src: PDB 1.10.155
        uint8_t found;     // src: PDB 1.10.155
        uint32_t stackId;  // src: PDB 1.10.155

        BSContainer::ForEachResult operator()(const ExtraDataList& arExtra);  // src: PC_PDB_2019 0x140400b30
    };
};

BSContainer::ForEachResult TESObjectREFR::FindRefFunctor::operator()(const ExtraDataList& arExtra)
{
    UIntHandle h;
    RefHolder* ref = this->ref;
    if (ref != nullptr && (ref->refCount & 0x3ff) == 0)
        h.bits = DAT_1438cce04;
    else
    {
        uint32_t resolved;
        FUN_14000a8a0(&resolved, ref);
        h.bits = resolved;
    }
    unsigned bits = h.bits;

    uint32_t out;
    UIntHandle* handle = FUN_14008b620(&arExtra, &out);
    if (handle->bits == bits)
    {
        this->found = 1;
        return BSContainer::kContinue;
    }
    ++this->stackId;
    return BSContainer::kAbort;
}
}   // namespace f4m_140400b30

// @f4 0x140400bc0
namespace f4m_140400bc0 {
struct CallbackTableOwner {
  const void *const *vtable;
};
extern void FUN_14041fc80(void *expected, CallbackTableOwner *owner);
// src: reasoned dispatch when the expected callback matches virtual slot 28.
uint32_t VisitMatchingCallback(CallbackTableOwner *owner, const void **expected) {
  if (*expected == owner->vtable[28]) {
    FUN_14041fc80(expected, owner);
    return 0;
  }
  return 1;
}
}   // namespace f4m_140400bc0

// @f4 0x140400fb0
namespace f4m_140400fb0 {
struct Entry_140400fb0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t count;
    uint32_t unk24;
    void* data;
};

void FUN_14041fdc0(Entry_140400fb0* source, Entry_140400fb0* entry);

int FUN_140400fb0(Entry_140400fb0* entry, Entry_140400fb0* source)
{
    void* data = *reinterpret_cast<void**>(&source->unk00);

    entry->count = 0;
    entry->data = data;

    FUN_14041fdc0(source, entry);

    return 1;
}
}   // namespace f4m_140400fb0

// @f4 0x140400fe0
namespace f4m_140400fe0 {
// src: PC_PDB_2019 0x140400fe0

class BSExtraData140400fe0 {
public:
    void* vtable;
    BSExtraData140400fe0* next;
    uint8_t unk10[8];
};

class ExtraOutfitItem : public BSExtraData140400fe0 {
public:
    uint32_t unk18;
};

class ExtraDataList {
public:
    ExtraOutfitItem* GetOutfitItem() const;
};

class TESBoundObject;
class BGSInventoryItem;

namespace BSContainer {
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct OutfitArray140400fe0 : BSTArrayHeapAllocator, BSTArrayBase {
};

union SecondData140400fe0 {
    uint64_t value;
    void* ptr;
};

uint32_t FUN_14041a110(OutfitArray140400fe0* array, TESBoundObject* object, SecondData140400fe0 data);

// src: PC_PDB_2019 0x140400fe0
class TESObjectREFR {
public:
    class HandleOutfitItemsFunctor {
    public:
        virtual BSContainer::ForEachResult operator()(const BGSInventoryItem& item);
        BSContainer::ForEachResult operator()(const ExtraDataList& list);

        OutfitArray140400fe0 items;
        uint32_t index;
        uint32_t outfitID;
        TESBoundObject* object;
        TESObjectREFR* ref;
        void (*setSecondData)(ExtraDataList& list, uint32_t index, SecondData140400fe0& data);
    };
};

// src: PC_PDB_2019 0x140400fe0
BSContainer::ForEachResult TESObjectREFR::HandleOutfitItemsFunctor::operator()(const ExtraDataList& list)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    ExtraOutfitItem* extra = list.GetOutfitItem();
    if (extra && extra->unk18 == outfitID) {
        SecondData140400fe0 data;
        setSecondData(const_cast<ExtraDataList&>(list), index, data);
        FUN_14041a110(&items, object, data);
        result = BSContainer::kStop;
    } else {
        ++index;
    }
    return result;
}
}   // namespace f4m_140400fe0
