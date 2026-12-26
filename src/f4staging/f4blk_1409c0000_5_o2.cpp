// src/f4staging/f4blk_1409c0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x1409c5210
namespace f4m_1409c5210 {
extern "C" void FUN_141b41e60(void* str);

struct LipSynchAnimEntryBase
{
    char pad[0x10];
};

struct EntryQueue
{
    void* pHead;
    void* pTail;
    uint64_t uiLock;
};

// A double-buffered entry queue: index selects the queue currently being drained, so pushes go to the other one.
struct QueuePair
{
    EntryQueue& GetNext() { uint32_t i = index + 1; return aQueues[i % 2]; }
    EntryQueue aQueues[2];
    volatile uint32_t index;
};
struct LipSynchAnimEntryQueue
{
    char pad[0x2700];
    QueuePair kQueues;
};

extern "C" LipSynchAnimEntryQueue* DAT_1458d0790;

extern "C" bool FUN_141b6e100(LipSynchAnimEntryBase* entry);
extern "C" void FUN_140011ed0(EntryQueue* queue, LipSynchAnimEntryBase* entry);

struct RefCountedOwner
{
    virtual void Destroy(unsigned int arg) = 0;
    long refCount;
};

namespace {

struct NMFM_InternalInstanceData
{
    char pad00[8];
    RefCountedOwner* owner;
    char pad10[8];
    BSFixedString* names;
    LipSynchAnimEntryBase* target;
    char pad28[8];
    uint32_t count;

    ~NMFM_InternalInstanceData();
};

// src: PC_PDB_2019 0x1409c5210
NMFM_InternalInstanceData::~NMFM_InternalInstanceData()
{
    uint32_t i = 0;
    if (count > 0) {
        do {
            BSFixedString* name = names + i;
            FUN_141b41e60(name);
            ++i;
        } while (i < count);
    }

    LipSynchAnimEntryBase* entry = target;
    if (entry) {
        LipSynchAnimEntryQueue* queue = DAT_1458d0790;
        if (FUN_141b6e100(entry)) {
            FUN_140011ed0(&queue->kQueues.GetNext(), entry);
        }
    }

    RefCountedOwner* ownerRef = owner;
    if (ownerRef && _InterlockedDecrement(&ownerRef->refCount) == 0)
        ownerRef->Destroy(1);
}

}
}   // namespace f4m_1409c5210

// @f4 0x1409c5310
namespace f4m_1409c5310 {
class VisitedItem;
class VisitContext;

void FUN_14081edf0(VisitedItem* item, VisitContext* context);  // handles one item in the context

// src: reasoned name (one instance of a visitor functor template). Hands the item and its context to the handler
// and asks for the next item.
struct ContextVisitor {
    uint32_t FUN_1409c5310(VisitedItem* item);

    VisitContext* context;  // 00
};

uint32_t ContextVisitor::FUN_1409c5310(VisitedItem* item)
{
    FUN_14081edf0(item, context);
    return 1;
}
}   // namespace f4m_1409c5310

// @f4 0x1409c5330
namespace f4m_1409c5330 {
// src: modding community (BSIntrusiveRefCounted: a reference count at +8 of an object deleted through its virtual
// destructor when the count reaches zero)
class IntrusiveCountedObject {
public:
    virtual ~IntrusiveCountedObject();

    long refCount;  // 08
};

// src: modding community (BSTSmartPointer with the intrusive reference count: one counted reference)
struct IntrusiveCountedPointer {
    IntrusiveCountedObject* object;
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one intrusively counted
// reference, written out). Drops the reference, deleting the object when it was the last, and returns the holder's
// memory to the engine heap when bit 0 of flags is set.
IntrusiveCountedPointer* FUN_1409c5330(IntrusiveCountedPointer* holder, uint32_t flags)
{
    IntrusiveCountedObject* object = holder->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace f4m_1409c5330

// @f4 0x1409c53a0
namespace f4m_1409c53a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1409c5210(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1409c53a0(void* apArg1, int apArg2)
{
    FUN_1409c5210(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1409c53a0

// @f4 0x1409c54e0
namespace f4m_1409c54e0 {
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

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void FUN_14000eea0(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1409c54e0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409c54e0

// @f4 0x1409c5530
namespace f4m_1409c5530 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409c5530(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1409c5530

// @f4 0x1409c5580
namespace f4m_1409c5580 {
extern const void* const DAT_142d10c88[];
extern uint8_t* FUN_140f1c610(uint8_t*);

// src: REASONED invokes the base constructor, installs the class dispatch identified by RTTI, and clears the state.
uint8_t* InitializePassengerInteraction(uint8_t* fields) {
    FUN_140f1c610(fields);
    *reinterpret_cast<const void* const**>(fields) = DAT_142d10c88;
    *reinterpret_cast<uint64_t*>(fields + 0x20) = 0;
    return fields;
}
}   // namespace f4m_1409c5580

// @f4 0x1409c55b0
namespace f4m_1409c55b0 {
extern const void* const DAT_142d10c88[];
extern uint8_t* FUN_140f1c650(uint8_t*, void* input, void* context);

// src: REASONED invokes the base constructor, installs the class dispatch identified by RTTI, and clears the state.
uint8_t* InitializePassengerInteraction_1409c55b0(uint8_t* fields, void* input, void* context) {
    FUN_140f1c650(fields, input, context);
    *reinterpret_cast<const void* const**>(fields) = DAT_142d10c88;
    *reinterpret_cast<uint64_t*>(fields + 0x20) = 0;
    return fields;
}
}   // namespace f4m_1409c55b0

// @f4 0x1409c55e0
namespace f4m_1409c55e0 {
class PassengerInteraction;

unsigned int FUN_1409c55e0(const PassengerInteraction*)
{
    return 0x1u;
}
}   // namespace f4m_1409c55e0

// @f4 0x1409c55f0
namespace f4m_1409c55f0 {
class PassengerInteraction;

bool FUN_1409c55f0(const PassengerInteraction*)
{
    return false;
}
}   // namespace f4m_1409c55f0

// @f4 0x1409c56f0
namespace f4m_1409c56f0 {
void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock_1409c56f0
{
    explicit BSAutoLock_1409c56f0(BSSpinLock* lock) throw() : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock_1409c56f0() throw()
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

struct BSReadWriteLock_1409c56f0
{
    void FUN_141b10930() throw();     // LockForWrite
    void FUN_141b10bf0() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_1409c56f0
{
    explicit BSAutoWriteLock_1409c56f0(BSReadWriteLock_1409c56f0* lock) throw() : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoWriteLock_1409c56f0() throw()
    {
        if (lock)
            lock->FUN_141b10bf0();
    }

    BSReadWriteLock_1409c56f0* lock;
};

extern BSSpinLock DAT_1458d0658;

struct Table_1409c56f0
{
    char pad00[8];
    char entries[0x18];                 // 0x08
    BSReadWriteLock_1409c56f0 lock;     // 0x20
};

struct Found_1409c56f0
{
    char pad00[0x18];
    char data[1];                       // 0x18
};

struct Visitor_1409c56f0
{
    bool* result;
};

Found_1409c56f0* FUN_140080680(void* entries, uint8_t kind) throw();
void FUN_1409c72a0(void* data, Visitor_1409c56f0* visitor) throw();

struct Owner_1409c56f0
{
    char pad00[0x100];
    Table_1409c56f0* table;             // 0x100

    bool FUN_1409c56f0();
};

bool Owner_1409c56f0::FUN_1409c56f0()
{
    Table_1409c56f0* t = table;
    Found_1409c56f0* found;
    {
        BSAutoWriteLock_1409c56f0 guard(&t->lock);
        found = FUN_140080680(t->entries, 0xa9);
    }
    bool result = false;
    if (found)
    {
        Visitor_1409c56f0 visitor;
        visitor.result = &result;
        BSAutoLock_1409c56f0 guard(&DAT_1458d0658);
        FUN_1409c72a0(found->data, &visitor);
    }
    return result;
}
}   // namespace f4m_1409c56f0

// @f4 0x1409c57b0
namespace f4m_1409c57b0 {
struct NiNode;
struct BGSKeyword;

// Scene-graph object with the vtable slot used to test for a node. // src: PDB 1.10.155
struct NiAVObject // src: PDB 1.10.155
{
    virtual void unk0() = 0;
    virtual void unk1() = 0;
    virtual void unk2() = 0;
    virtual void unk3() = 0;
    virtual NiNode* IsNode_2() = 0;
};

extern "C" void FUN_1409c7ab0(NiAVObject* apModel, void* apVisitor);

// PassengerInteraction::GetAttachNode // src: PDB 1.10.155
NiNode* FUN_1409c57b0(NiAVObject* apModel, const BGSKeyword* apSeatKeyword)
{
    NiNode* pattachNode = nullptr;
    if (apModel != nullptr)
    {
        if (apSeatKeyword != nullptr)
        {
            auto visitor = [&pattachNode, &apSeatKeyword, &apModel](NiAVObject* apNode) {
                (void)apNode;
                (void)apModel;
                (void)apSeatKeyword;
                (void)pattachNode;
            };
            FUN_1409c7ab0(apModel, &visitor);
            if (pattachNode != nullptr)
                return pattachNode;
        }
        return apModel->IsNode_2();
    }
    return nullptr;
}
}   // namespace f4m_1409c57b0

// @f4 0x1409c5820
namespace f4m_1409c5820 {
struct ExtraData;
struct Lock
{
    uint32_t ownerThread;
    uint32_t depth;
};
struct ExtraDataList
{
    ExtraData* head;
    uint8_t* presence;
    uint64_t state;
    Lock lock;
};
struct ObjectData
{
    void* owner;
    ExtraDataList extras;
};
struct Reference
{
    uint8_t referenceState[0x100];
    ObjectData* data;
};
void FUN_141b10930(Lock* lock);
void FUN_141b10bf0(Lock* lock);
ExtraData* FUN_140080680(ExtraDataList* list, uint8_t type);

struct ReadScope
{
    Lock* lock;
    void Enter(Lock* target)
    {
        lock = target;
        FUN_141b10930(lock);
    }
    void Leave()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }
};

ExtraData* FUN_1409c5820(Reference* reference)
{
    ObjectData* data = reference->data;
    ReadScope scope;
    scope.Enter(&data->extras.lock);
    ExtraData* record = FUN_140080680(&data->extras, 0xa9);
    scope.Leave();
    return record;
}
}   // namespace f4m_1409c5820

// @f4 0x1409c5870
namespace f4m_1409c5870 {
// Forward declarations for types used
struct BGSKeyword;
struct TESObjectREFR;
struct NiObjectNET;

// Functor for BSTArray::ForEach
struct GetFirstUnoccupiedSeatFunctor {
    BGSKeyword** preturnKeyword;
    const TESObjectREFR* arMount;
};

extern "C" void __fastcall FUN_1409c7540(void* elements, GetFirstUnoccupiedSeatFunctor* functor);
extern "C" void* __fastcall FUN_141b97a10(NiObjectNET* self, const void* tag);
extern "C" unsigned char DAT_146542bc0[];

struct TESObjectREFR {
    virtual void pad_0() {}   virtual void pad_1() {}   virtual void pad_2() {}   virtual void pad_3() {}
    virtual void pad_4() {}   virtual void pad_5() {}   virtual void pad_6() {}   virtual void pad_7() {}
    virtual void pad_8() {}   virtual void pad_9() {}   virtual void pad_10() {}  virtual void pad_11() {}
    virtual void pad_12() {}  virtual void pad_13() {}  virtual void pad_14() {}  virtual void pad_15() {}
    virtual void pad_16() {}  virtual void pad_17() {}  virtual void pad_18() {}  virtual void pad_19() {}
    virtual void pad_20() {}  virtual void pad_21() {}  virtual void pad_22() {}  virtual void pad_23() {}
    virtual void pad_24() {}  virtual void pad_25() {}  virtual void pad_26() {}  virtual void pad_27() {}
    virtual void pad_28() {}  virtual void pad_29() {}  virtual void pad_30() {}  virtual void pad_31() {}
    virtual void pad_32() {}  virtual void pad_33() {}  virtual void pad_34() {}  virtual void pad_35() {}
    virtual void pad_36() {}  virtual void pad_37() {}  virtual void pad_38() {}  virtual void pad_39() {}
    virtual void pad_40() {}  virtual void pad_41() {}  virtual void pad_42() {}  virtual void pad_43() {}
    virtual void pad_44() {}  virtual void pad_45() {}  virtual void pad_46() {}  virtual void pad_47() {}
    virtual void pad_48() {}  virtual void pad_49() {}  virtual void pad_50() {}  virtual void pad_51() {}
    virtual void pad_52() {}  virtual void pad_53() {}  virtual void pad_54() {}  virtual void pad_55() {}
    virtual void pad_56() {}  virtual void pad_57() {}  virtual void pad_58() {}  virtual void pad_59() {}
    virtual void pad_60() {}  virtual void pad_61() {}  virtual void pad_62() {}  virtual void pad_63() {}
    virtual void pad_64() {}  virtual void pad_65() {}  virtual void pad_66() {}  virtual void pad_67() {}
    virtual void pad_68() {}  virtual void pad_69() {}  virtual void pad_70() {}  virtual void pad_71() {}
    virtual void pad_72() {}  virtual void pad_73() {}  virtual void pad_74() {}  virtual void pad_75() {}
    virtual void pad_76() {}  virtual void pad_77() {}  virtual void pad_78() {}  virtual void pad_79() {}
    virtual void pad_80() {}  virtual void pad_81() {}  virtual void pad_82() {}  virtual void pad_83() {}
    virtual void pad_84() {}  virtual void pad_85() {}  virtual void pad_86() {}  virtual void pad_87() {}
    virtual void pad_88() {}  virtual void pad_89() {}  virtual void pad_90() {}  virtual void pad_91() {}
    virtual void pad_92() {}  virtual void pad_93() {}  virtual void pad_94() {}  virtual void pad_95() {}
    virtual void pad_96() {}  virtual void pad_97() {}  virtual void pad_98() {}  virtual void pad_99() {}
    virtual void pad_100() {} virtual void pad_101() {} virtual void pad_102() {} virtual void pad_103() {}
    virtual void pad_104() {} virtual void pad_105() {} virtual void pad_106() {} virtual void pad_107() {}
    virtual void pad_108() {} virtual void pad_109() {} virtual void pad_110() {} virtual void pad_111() {}
    virtual void pad_112() {} virtual void pad_113() {} virtual void pad_114() {} virtual void pad_115() {}
    virtual void pad_116() {} virtual void pad_117() {} virtual void pad_118() {} virtual void pad_119() {}
    virtual void pad_120() {} virtual void pad_121() {} virtual void pad_122() {} virtual void pad_123() {}
    virtual void pad_124() {} virtual void pad_125() {} virtual void pad_126() {} virtual void pad_127() {}
    virtual void pad_128() {} virtual void pad_129() {} virtual void pad_130() {} virtual void pad_131() {}
    virtual void pad_132() {} virtual void pad_133() {} virtual void pad_134() {} virtual void pad_135() {}
    virtual void pad_136() {} virtual void pad_137() {} virtual void pad_138() {} virtual void pad_139() {}
    virtual NiObjectNET* Get3D() { return nullptr; }
};

__int64 __fastcall FUN_1409c5870(TESObjectREFR* arMount) {
    BGSKeyword* preturnKeyword = nullptr;

    NiObjectNET* v3 = arMount->Get3D();

    if (v3 != nullptr) {
        void* extraData = FUN_141b97a10(v3, reinterpret_cast<const void*>(&DAT_146542bc0));

        if (extraData != nullptr) {
            GetFirstUnoccupiedSeatFunctor functor;
            functor.preturnKeyword = &preturnKeyword;
            functor.arMount = arMount;

            FUN_1409c7540(reinterpret_cast<char*>(extraData) + 0x18, &functor);
        }
    }

    return reinterpret_cast<__int64>(preturnKeyword);
}
}   // namespace f4m_1409c5870

// @f4 0x1409c58e0
namespace f4m_1409c58e0 {
typedef uint64_t (*MemberCallback1409c58e0_18)(uint64_t);
uint64_t FUN_141b97a10(uint64_t, uint64_t);
uint64_t FUN_1409c71c0(uint64_t, uint64_t);

extern unsigned char DAT_146542bc0[];

uint64_t FUN_1409c58e0(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    uint64_t localState2;
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg2);
    localState2 = 0;
    const uint64_t callResult241 = (*reinterpret_cast<const MemberCallback1409c58e0_18*>(value61 + 0x460))(arg2);
    if (!(callResult241 == 0)) {
        const uint64_t callResult451 = FUN_141b97a10(callResult241, reinterpret_cast<uintptr_t>(DAT_146542bc0));
        if (!(callResult451 == 0)) {
            localState1.value1 = arg1;
            localState1.value2 = reinterpret_cast<uintptr_t>(&localState2);
            FUN_1409c71c0(callResult451 + 0x18, reinterpret_cast<uintptr_t>(&localState1));
        }
    }
    const uint64_t value841 = localState2;
    return value841;
}
}   // namespace f4m_1409c58e0

// @f4 0x1409c5950
namespace f4m_1409c5950 {
extern char DAT_146542bc0;

class Provider_1409c5950 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual void unk2b8();
    virtual void unk2c0();
    virtual void unk2c8();
    virtual void unk2d0();
    virtual void unk2d8();
    virtual void unk2e0();
    virtual void unk2e8();
    virtual void unk2f0();
    virtual void unk2f8();
    virtual void unk300();
    virtual void unk308();
    virtual void unk310();
    virtual void unk318();
    virtual void unk320();
    virtual void unk328();
    virtual void unk330();
    virtual void unk338();
    virtual void unk340();
    virtual void unk348();
    virtual void unk350();
    virtual void unk358();
    virtual void unk360();
    virtual void unk368();
    virtual void unk370();
    virtual void unk378();
    virtual void unk380();
    virtual void unk388();
    virtual void unk390();
    virtual void unk398();
    virtual void unk3a0();
    virtual void unk3a8();
    virtual void unk3b0();
    virtual void unk3b8();
    virtual void unk3c0();
    virtual void unk3c8();
    virtual void unk3d0();
    virtual void unk3d8();
    virtual void unk3e0();
    virtual void unk3e8();
    virtual void unk3f0();
    virtual void unk3f8();
    virtual void unk400();
    virtual void unk408();
    virtual void unk410();
    virtual void unk418();
    virtual void unk420();
    virtual void unk428();
    virtual void unk430();
    virtual void unk438();
    virtual void unk440();
    virtual void unk448();
    virtual void unk450();
    virtual void unk458();
    virtual void* unk460();
};

struct SubObject_1409c5950 {
    uint64_t unk00;      
    uint64_t unk08;      
    uint64_t unk10;      
    uint8_t unk18;       
};

struct LookupArgs_1409c5950 {
    void* owner;         
    void** result;       
};

struct UseArgs_1409c5950 {
    void** value;        
    bool* success;       
};

void* FUN_141b97a10(void* object, const char* name);
void FUN_1409c71c0(void* self, LookupArgs_1409c5950* args);
void* FUN_1409c5870(Provider_1409c5950* provider);
void FUN_1409c76b0(Provider_1409c5950* provider, UseArgs_1409c5950* args);

bool FUN_1409c5950(void* owner, Provider_1409c5950* provider, void* value)
{
    bool succeeded = false;
    if (!value) {
        void* resolved = value;
        void* found = provider->unk460();
        if (found) {
            void* sub = FUN_141b97a10(found, &DAT_146542bc0);
            if (sub) {
                LookupArgs_1409c5950 args;
                args.owner = owner;
                args.result = &resolved;
                FUN_1409c71c0(&((SubObject_1409c5950*)sub)->unk18, &args);
            }
        }
        value = resolved;
        if (!value)
            value = FUN_1409c5870(provider);
    }
    if (value) {
        UseArgs_1409c5950 args;
        args.value = &value;
        succeeded = true;
        args.success = &succeeded;
        FUN_1409c76b0(provider, &args);
    }
    return succeeded;
}
}   // namespace f4m_1409c5950

// @f4 0x1409c5a20
namespace f4m_1409c5a20 {
class PassengerInteraction;

unsigned int FUN_1409c5a20(const PassengerInteraction*)
{
    return 0x2u;
}
}   // namespace f4m_1409c5a20

// @f4 0x1409c5a30
namespace f4m_1409c5a30 {
extern unsigned int DAT_1438cce04;

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    uint32_t bits;
};

class Actor;

template <class T, class U>
class BSPointerHandle
{
public:
    uint32_t bits;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    volatile long refCount;     // 0x08

    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&refCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

class Actor
{
public:
    ActorHandle GetActorHandle() throw();

    char pad00[0x20];
    BSHandleRefObject handleRef;    // 0x20
};

template <class T>
class NiPointer
{
public:
    NiPointer() throw() : m_pObject(0) {}
    ~NiPointer() throw() { if (m_pObject) m_pObject->handleRef.DecRefCount(); }
    T* m_pObject;
};

class RefrInteraction
{
public:
    virtual void v0();
    virtual void v1();
    virtual ActorHandle GetTargetActorHandle() const;
    bool GetTargetAsActor(NiPointer<Actor>& aspActor) const throw();
};

class PassengerInteraction : public RefrInteraction
{
public:
    virtual ActorHandle GetTargetActorHandle() const;
};

// src: PC_PDB_2019 0x1409c5a30
ActorHandle PassengerInteraction::GetTargetActorHandle() const
{
    ActorHandle result;
    result.bits = DAT_1438cce04;
    NiPointer<Actor> spmount;
    GetTargetAsActor(spmount);
    if (spmount.m_pObject)
        result = spmount.m_pObject->GetActorHandle();
    return result;
}
}   // namespace f4m_1409c5a30

// @f4 0x1409c5aa0
namespace f4m_1409c5aa0 {
// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class MountHandleRefObject {
public:
    virtual ~MountHandleRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (Actor, a TESObjectREFR: its BSHandleRefObject base at +0x20, flags at +0x43C; slot 192 used here)
class MountActor {
public:
    virtual void Slot000();
    virtual void Slot001();
    virtual void Slot002();
    virtual void Slot003();
    virtual void Slot004();
    virtual void Slot005();
    virtual void Slot006();
    virtual void Slot007();
    virtual void Slot008();
    virtual void Slot009();
    virtual void Slot010();
    virtual void Slot011();
    virtual void Slot012();
    virtual void Slot013();
    virtual void Slot014();
    virtual void Slot015();
    virtual void Slot016();
    virtual void Slot017();
    virtual void Slot018();
    virtual void Slot019();
    virtual void Slot020();
    virtual void Slot021();
    virtual void Slot022();
    virtual void Slot023();
    virtual void Slot024();
    virtual void Slot025();
    virtual void Slot026();
    virtual void Slot027();
    virtual void Slot028();
    virtual void Slot029();
    virtual void Slot030();
    virtual void Slot031();
    virtual void Slot032();
    virtual void Slot033();
    virtual void Slot034();
    virtual void Slot035();
    virtual void Slot036();
    virtual void Slot037();
    virtual void Slot038();
    virtual void Slot039();
    virtual void Slot040();
    virtual void Slot041();
    virtual void Slot042();
    virtual void Slot043();
    virtual void Slot044();
    virtual void Slot045();
    virtual void Slot046();
    virtual void Slot047();
    virtual void Slot048();
    virtual void Slot049();
    virtual void Slot050();
    virtual void Slot051();
    virtual void Slot052();
    virtual void Slot053();
    virtual void Slot054();
    virtual void Slot055();
    virtual void Slot056();
    virtual void Slot057();
    virtual void Slot058();
    virtual void Slot059();
    virtual void Slot060();
    virtual void Slot061();
    virtual void Slot062();
    virtual void Slot063();
    virtual void Slot064();
    virtual void Slot065();
    virtual void Slot066();
    virtual void Slot067();
    virtual void Slot068();
    virtual void Slot069();
    virtual void Slot070();
    virtual void Slot071();
    virtual void Slot072();
    virtual void Slot073();
    virtual void Slot074();
    virtual void Slot075();
    virtual void Slot076();
    virtual void Slot077();
    virtual void Slot078();
    virtual void Slot079();
    virtual void Slot080();
    virtual void Slot081();
    virtual void Slot082();
    virtual void Slot083();
    virtual void Slot084();
    virtual void Slot085();
    virtual void Slot086();
    virtual void Slot087();
    virtual void Slot088();
    virtual void Slot089();
    virtual void Slot090();
    virtual void Slot091();
    virtual void Slot092();
    virtual void Slot093();
    virtual void Slot094();
    virtual void Slot095();
    virtual void Slot096();
    virtual void Slot097();
    virtual void Slot098();
    virtual void Slot099();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual void Slot132();
    virtual void Slot133();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Slot136();
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual void Slot140();
    virtual void Slot141();
    virtual void Slot142();
    virtual void Slot143();
    virtual void Slot144();
    virtual void Slot145();
    virtual void Slot146();
    virtual void Slot147();
    virtual void Slot148();
    virtual void Slot149();
    virtual void Slot150();
    virtual void Slot151();
    virtual void Slot152();
    virtual void Slot153();
    virtual void Slot154();
    virtual void Slot155();
    virtual void Slot156();
    virtual void Slot157();
    virtual void Slot158();
    virtual void Slot159();
    virtual void Slot160();
    virtual void Slot161();
    virtual void Slot162();
    virtual void Slot163();
    virtual void Slot164();
    virtual void Slot165();
    virtual void Slot166();
    virtual void Slot167();
    virtual void Slot168();
    virtual void Slot169();
    virtual void Slot170();
    virtual void Slot171();
    virtual void Slot172();
    virtual void Slot173();
    virtual void Slot174();
    virtual void Slot175();
    virtual void Slot176();
    virtual void Slot177();
    virtual void Slot178();
    virtual void Slot179();
    virtual void Slot180();
    virtual void Slot181();
    virtual void Slot182();
    virtual void Slot183();
    virtual void Slot184();
    virtual void Slot185();
    virtual void Slot186();
    virtual void Slot187();
    virtual void Slot188();
    virtual void Slot189();
    virtual void Slot190();
    virtual void Slot191();
    virtual bool Slot192(int unk);  // slot 192

    uint8_t unk008[0x18];
    MountHandleRefObject handleRef;  // 20
    uint8_t unk030[0x43c - 0x30];
    uint32_t flags43C;               // 43C

    bool IsFlag2() const
    {
        return ((flags43C >> 1) & 1) != 0;
    }
};

// src: modding community (an NiPointer to the actor: releasing it drops the handle reference count)
struct MountActorPointer {
    MountActor* object;

    void Release()
    {
        if (object) {
            MountHandleRefObject* ref = &object->handleRef;
            if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

class MountInteraction;
bool FUN_140f1c960(MountInteraction* interaction, MountActorPointer& actor) throw();  // the interaction's actor

// src: RTTI (slot 8 of MountInteraction's vtable); the function's name is not known. True when the interaction has an
// actor whose flag bit 1 (+0x43C) is set and whose slot 192 (with 0) answers false.
bool FUN_1409c5aa0(MountInteraction* interaction, void* unused)
{
    MountActorPointer actor;
    actor.object = 0;
    bool result = FUN_140f1c960(interaction, actor) && actor.object->IsFlag2() && !actor.object->Slot192(0);
    actor.Release();
    return result;
}
}   // namespace f4m_1409c5aa0

// @f4 0x1409c5e50
namespace f4m_1409c5e50 {
extern "C" void FUN_1409c65f0(void* self);

struct Cls_1409c5e50 {
    void** vtbl;
};

extern "C" void FUN_1409c5e50(Cls_1409c5e50* self)
{
    FUN_1409c65f0(self);
    void** vtbl = self->vtbl;
    reinterpret_cast<void(*)(void*, uint8_t, uint8_t)>(vtbl[0x0a])(self, 1, 1);
}
}   // namespace f4m_1409c5e50

// @f4 0x1409c5e80
namespace f4m_1409c5e80 {
struct PackedReference
{
    virtual void Destroy(unsigned flags);
    virtual void DeleteThis();
    long references;

    void Release()
    {
        if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct SceneObject
{
    void* vtable;
    void* owner;
    void* baseObject;
    void* state;
    PackedReference reference;
};

struct ScenePointer
{
    SceneObject* object;

    ScenePointer() : object(0) {}
    bool IsPresent() const { return object ? true : false; }

    void Release()
    {
        if (object)
            object->reference.Release();
    }
};

struct Request;
struct RequestPointer
{
    Request* request;
    explicit RequestPointer(Request* value);
    void Release(unsigned flags);
};

struct Request
{
    virtual void Destroy(unsigned flags);
    long references;
    uint32_t state;
    void* subject;

    unsigned FUN_1409c5e80();
};

RequestPointer::RequestPointer(Request* value) : request(value)
{
    if (request)
        _InterlockedIncrement(&request->references);
}

void RequestPointer::Release(unsigned flags)
{
    Request* value = request;
    if (value && _InterlockedDecrement(&value->references) == 0)
        value->Destroy(flags);
}

struct RequestQueue;
extern RequestQueue* DAT_1458cee98;

void FUN_140023740(void** subject, ScenePointer* output);
bool FUN_140f1c960(Request* request, ScenePointer* output);
bool FUN_140f1d730(Request* request);
void FUN_140f11100(RequestQueue* queue, RequestPointer* request);
unsigned FUN_1409c63e0(Request* request, const ScenePointer* subject, const ScenePointer* target);

unsigned Request::FUN_1409c5e80()
{
    unsigned result = 2;
    ScenePointer subjectReference;
    FUN_140023740(&subject, &subjectReference);
    ScenePointer targetReference;
    if (subjectReference.IsPresent())
    {
        if (FUN_140f1c960(this, &targetReference))
        {
            if (!FUN_140f1d730(this))
            {
                RequestPointer queued(this);
                FUN_140f11100(DAT_1458cee98, &queued);
                result = 1;
                queued.Release(result);
            }
            else
            {
                result = FUN_1409c63e0(this, &subjectReference, &targetReference);
            }
        }
        targetReference.Release();
        subjectReference.object->reference.Release();
    }
    return result;
}
}   // namespace f4m_1409c5e80

// @f4 0x1409c5f80
namespace f4m_1409c5f80 {
extern "C" void FUN_140023740(void* self, void** out);
extern "C" void FUN_140487570(void* self);

struct Cls_1409c5f80 {
    uint8_t unk00[0x10];
    uint8_t unk10[8];
    uint8_t unk18;
};

struct RefCounted_1409c5f80 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" bool FUN_1409c5f80(Cls_1409c5f80* self, void** arg, uint8_t flag)
{
    void* result = nullptr;
    FUN_140023740(self->unk10, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        FUN_140487570(ptr);
        if (flag != 0) {
            self->unk18 = 0;
        }
        RefCounted_1409c5f80* rc = reinterpret_cast<RefCounted_1409c5f80*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
        return true;
    }
    return false;
}
}   // namespace f4m_1409c5f80
