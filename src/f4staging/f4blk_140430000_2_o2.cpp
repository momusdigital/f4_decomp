// src/f4staging/f4blk_140430000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <intrin.h>

// @f4 0x140432170
namespace f4m_140432170 {
extern "C" void* DAT_142c89938;
extern "C" void FUN_14161bee0(void* self, void* visitor);
extern "C" void FUN_1416a5670(void* self);

struct Visitor_140432170 {
    void* vtable;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint8_t unk18;
};

extern "C" uint32_t FUN_140432170(void** self, void* arg)
{
    Visitor_140432170 visitor;
    visitor.vtable = &DAT_142c89938;
    visitor.unk08 = nullptr;
    visitor.unk10 = 1;
    visitor.unk18 = 1;
    FUN_14161bee0(arg, &visitor);
    uint8_t* p = static_cast<uint8_t*>(*self);
    *p = *p & visitor.unk18;
    uint32_t result = *static_cast<uint8_t*>(*self) != 0 ? 1U : 0U;
    FUN_1416a5670(&visitor);
    return result;
}
}   // namespace f4m_140432170

// @f4 0x1404321f0
namespace f4m_1404321f0 {
extern "C" void FUN_140433b90(void* self, void* a);
extern "C" void FUN_140433d30(void* self, void* a);

struct Cls_1404321f0 {
    uint8_t unk00[0x30];
    uint8_t unk30[8];
    uint8_t unk38[0x30];
};

extern "C" int FUN_1404321f0(Cls_1404321f0* self, void** other)
{
    void* rcx = *other;
    if (rcx != nullptr) {
        Cls_1404321f0* rax = *reinterpret_cast<Cls_1404321f0**>(self);
        void* rdx;
        if (rax != nullptr) {
            rdx = rax->unk30;
        } else {
            rdx = nullptr;
        }
        FUN_140433b90(reinterpret_cast<uint8_t*>(rcx) + 0x10, rdx);
        Cls_1404321f0* rax2 = *reinterpret_cast<Cls_1404321f0**>(self);
        void* rbx;
        if (rax2 != nullptr) {
            rbx = rax2->unk38;
        } else {
            rbx = nullptr;
        }
        void* rcx2 = *other;
        FUN_140433d30(reinterpret_cast<uint8_t*>(rcx2) + 0x68, rbx);
        void* rcx3 = *other;
        void** vtbl = *reinterpret_cast<void***>(rcx3);
        reinterpret_cast<void(*)(void*)>(vtbl[0x14])(rcx3);
    }
    return 1;
}
}   // namespace f4m_1404321f0

// @f4 0x140432270
namespace f4m_140432270 {
class TESObjectREFR;
class TESObjectCELL;
class TESBoundObject;
class TESFile;
class BGSInventoryList;
struct LOADED_REF_DATA;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent
{
struct Event;
}
namespace ActorValueEvents
{
struct ActorValueChangedEvent;
}

class ExtraDataList
{
public:
    const char* GetLastFinishedSequence() const;  // src: PC_PDB_2019 0x14008b890
};

class DoorTeleportData
{
public:
    TESObjectREFR* linkedDoor;  // src: reasoned name, destination reference
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    bool HasAnimationGraphManager() const;  // src: PC_PDB_2019 0x14081cdb0
};

// src: PC_PDB_2019, reference base classes
class BSHandleRefObject : public NiRefObject
{
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class Event>
class BSTEventSource
{
    BSTArray<BSTEventSink<Event>*> sinks;
    BSTArray<BSTEventSink<Event>*> pendingRegisters;
    BSTArray<BSTEventSink<Event>*> pendingUnregisters;
    BSSpinLock lock;
    bool notifying;
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

// src: PC_PDB_2019, reference placement and base object
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

struct OBJ_REFR
{
    NiPoint3A angle;
    NiPoint3A location;
    TESBoundObject* objectReference;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* object;
};

class NiObjectNET : public NiObject
{
};

class NiAVObject : public NiObjectNET
{
};

// src: reasoned name, form layout and virtual dispatch for the reference's 3D root
class TESForm
{
public:
    typedef NiAVObject* (*Get3DEntry)(const TESObjectREFR*);

    Get3DEntry const* vtable;
    TESFile** sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// src: PC_PDB_2019, reference base offsets and member layout
class TESObjectREFR
{
public:
    bool IsFurniture() const;  // src: PC_PDB_2019 0x14047c9a0
    bool HasUsedMarker() const;  // src: PC_PDB_2019 0x14047bbd0
    DoorTeleportData* GetTeleport() const;  // src: PC_PDB_2019 0x14047fc20

    NiAVObject* Get3D() const
    {
        // The form's primary virtual table supplies the reference's 3D root.
        enum { Get3DSlot = 140 };
        return form.vtable[Get3DSlot](this);
    }

    TESForm form;
    BSHandleRefObject handleRefObject;
    BSTEventSink<BSActiveGraphIfInactiveEvent> activeGraphSink;
    BSTEventSink<BSAnimationGraphEvent> animationGraphSink;
    BSTEventSink<BGSInventoryListEvent::Event> inventoryListSink;
    IAnimationGraphManagerHolder animationGraphHolder;
    IKeywordFormBase keywordForm;
    ActorValueOwner actorValueOwner;
    BSTEventSource<ActorValueEvents::ActorValueChangedEvent> actorValueEvents;
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    uint16_t usRefScale;
    uint8_t eModelState;
    bool bPredestroyed;
};

class NiTextKeyExtraData;
class NiControllerManager;

// src: modding community, Gamebryo controller sequence layout
class NiControllerSequence : public NiRefObject
{
public:
    struct ControlledBlock;
    struct IDTag;

    enum CycleType : uint32_t { Loop, Reverse, Clamp };
    enum State : uint32_t { Inactive };

    BSFixedString name;
    unsigned int arraySize;
    unsigned int arrayGrowBy;
    ControlledBlock* controlledBlocks;
    IDTag* idTags;
    float weight;
    NiTextKeyExtraData* textKeys;
    CycleType cycleType;
    float frequency;
    float beginKeyTime;
    float endKeyTime;
    float lastTime;
    float weightedLastTime;
    float lastScaledTime;
    NiControllerManager* owner;
    State state;
};

// src: modding community, Gamebryo time controller layout
class NiTimeController : public NiObject
{
public:
    enum { ActiveBit = 3 };
    unsigned short flags;
    float frequency;
    float phase;
    float lowKeyTime;
    float highKeyTime;
    float startTime;
    float lastTime;
    float weightedLastTime;
    float scaledTime;
    float lastScaledTime;
    NiObjectNET* target;
    NiTimeController* next;
};

// src: modding community, Gamebryo object array layout
template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    T* entries;
    unsigned short capacity;
    unsigned short size;
    unsigned short count;
    unsigned short growBy;
};

class NiControllerManager : public NiTimeController
{
public:
    static NiControllerManager* GetNiControllerManager(const NiObjectNET* object);  // src: PC_PDB_2019 0x141c0f840

    NiTObjectArray<NiControllerSequence*> sequences;  // src: reasoned name, controller sequences indexed for saving
};

// src: reasoned name, excluded sequence names referenced by the comparisons
extern "C" const char* DAT_1436e04c0;
extern "C" const char* DAT_1436e04d0;

static_assert(sizeof(TESObjectREFR) == 0x110, "Reference layout");
static_assert(sizeof(TESForm) == 0x20, "Form layout");
static_assert(sizeof(BSTEventSource<ActorValueEvents::ActorValueChangedEvent>) == 0x58, "Event source layout");
static_assert(sizeof(OBJ_REFR) == 0x30, "Reference placement layout");
static_assert(offsetof(TESObjectREFR, animationGraphHolder) == 0x48, "Animation graph holder offset");
static_assert(offsetof(TESObjectREFR, spExtraList) == 0x100, "Extra list offset");
static_assert(offsetof(NiControllerSequence, state) == 0x68, "Controller sequence state offset");
static_assert(offsetof(NiControllerManager, sequences) == 0x48, "Controller sequence array offset");

namespace
{

// src: PC_PDB_2019 0x140432270
void GetAnimationSaveDetails(const TESObjectREFR& arRefr, bool& arbHasGraph, bool& arbIsUsedFurniture,
    bool& arbShouldSaveControllers)
{
    arbHasGraph = arRefr.animationGraphHolder.HasAnimationGraphManager();
    arbIsUsedFurniture = arRefr.IsFurniture() && arRefr.HasUsedMarker();
    arbShouldSaveControllers = false;

    if (!arbHasGraph && (!arRefr.GetTeleport() || arRefr.GetTeleport()->linkedDoor))
    {
        if (!arRefr.spExtraList.object->GetLastFinishedSequence())
        {
            // Q14: Keep the count branches and extract the active flag before testing it.
            unsigned int count;
            const NiControllerManager* manager = NiControllerManager::GetNiControllerManager(arRefr.Get3D());
            if (manager)
            {
                const unsigned char shiftedFlags = static_cast<unsigned char>(manager->flags >> NiTimeController::ActiveBit);
                count = (shiftedFlags & 1) != 0 ? manager->sequences.size : 0;
            }
            else
            {
                count = 0;
            }
            for (unsigned int index = 0; index < count && !arbShouldSaveControllers; ++index)
            {
                const NiControllerSequence* sequence = manager->sequences.entries[index];
                if (sequence && sequence->state != NiControllerSequence::Inactive)
                {
                    const BSFixedString& name = sequence->name;
                    const char* sequenceName = name.QString();
                    if (_stricmp(sequenceName, DAT_1436e04c0) != 0)
                    {
                        sequenceName = name.QString();
                        if (_stricmp(sequenceName, DAT_1436e04d0) != 0)
                            arbShouldSaveControllers = true;
                    }
                }
            }
        }
        else
        {
            arbShouldSaveControllers = true;
        }
    }
}

}
}   // namespace f4m_140432270

// @f4 0x1404323d0
namespace f4m_1404323d0 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1404323d0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404323d0

// @f4 0x140432450
namespace f4m_140432450 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140432450(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140432450

// @f4 0x1404324d0
namespace f4m_1404324d0 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1404324d0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404324d0

// @f4 0x140432560
namespace f4m_140432560 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_140432560(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140432560

// @f4 0x1404325b0
namespace f4m_1404325b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1404325b0(ManagedObject* const& object)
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
}   // namespace f4m_1404325b0

// @f4 0x140432630
namespace f4m_140432630 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140432630(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140432630

// @f4 0x140432650
namespace f4m_140432650 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140432650(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140432650

// @f4 0x1404326a0
namespace f4m_1404326a0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_1404326a0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1404326a0

// @f4 0x1404326f0
namespace f4m_1404326f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1404326f0(ManagedObject* const& object)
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
}   // namespace f4m_1404326f0

// @f4 0x140432860
namespace f4m_140432860 {
struct BSTEventSinkBSActiveGraphIfInactiveEvent;  // BSTEventSink<BSActiveGraphIfInactiveEvent>

// BSTArray<BSTEventSink<BSActiveGraphIfInactiveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSActiveGraphIfInactiveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSActiveGraphIfInactiveEvent>*, BSTEventSink<BSActiveGraphIfInactiveEvent>*>: tells whether two items are the same.
struct BSTEventSinkBSActiveGraphIfInactiveEventEqualFunctor {
    bool operator()(const BSTEventSinkBSActiveGraphIfInactiveEvent* a, const BSTEventSinkBSActiveGraphIfInactiveEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_140432860(BSTEventSinkBSActiveGraphIfInactiveEventPtrArray& array, BSTEventSinkBSActiveGraphIfInactiveEvent*& key, uint32_t start, BSTEventSinkBSActiveGraphIfInactiveEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSActiveGraphIfInactiveEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140432860

// @f4 0x1404328b0
namespace f4m_1404328b0 {
struct BSTEventSinkBSActiveGraphIfInactiveEvent;  // BSTEventSink<BSActiveGraphIfInactiveEvent>

// BSTArray<BSTEventSink<BSActiveGraphIfInactiveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSActiveGraphIfInactiveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_1404328b0(BSTEventSinkBSActiveGraphIfInactiveEventPtrArray& array, BSTEventSinkBSActiveGraphIfInactiveEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSActiveGraphIfInactiveEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1404328b0

// @f4 0x140432900
namespace f4m_140432900 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
    int FUN_140432900(Object3* apArg2);
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    Object4* m0; // +0x0
    Object5* m8; // +0x8
    Object6* m10; // +0x10
    Object7* m18; // +0x18
};

struct Object4
{
    void* m0; // +0x0
};

struct Object5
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
    virtual void vf58(void*, int);
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63(int);
};

struct Object6
{
    int m0; // +0x0
};

struct Object7
{
    unsigned char m0; // +0x0
};


int Object::FUN_140432900(Object3* apArg2)
{
    int ret_p2;
    int value3;
    Object2* cur;
    void* value5;
    void* value;
    if (this->m10 == 0)
    {
        value = 0;
    }
    else
    {
        value = this->m0;
    }
    void* value2;
    if (this->m10 == 0)
    {
        value2 = 0;
    }
    else
    {
        value2 = (uint8_t*)this->m0 + ((unsigned __int64)(unsigned int)this->m10) * 8;
    }
    if ((void*)value != (void*)value2)
    {
        value3 = this->m10;
        cur = (Object2*)value;
        do
        {
            if (!(cur->m0 == 0 || (void*)cur->m0 == (void*)apArg2->m0->m0))
            {
                goto L_54;
            }
            cur = (Object2*)((uint8_t*)cur + 0x8);
        } while (((void*)(cur)) != (void*)value2);
    }
    { ret_p2 = 1; goto exit_p2; }
    L_54: ;
    apArg2->m8->vf63(apArg2->m10->m0);
    apArg2->m8->vf58(apArg2->m0->m0, 0);
    value5 = apArg2->m18;
    (&apArg2->m18->m0)[0] = 1;
    ret_p2 = 0;
    exit_p2:
    return ret_p2;
}
}   // namespace f4m_140432900

// @f4 0x140432990
namespace f4m_140432990 {
// Under memory context 0x73 and the owner's lock: walks the owner's small
// array and hands each element whose object has the wanted exact type to the
// visitor, stopping once the visitor asks to stop.

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern void* DAT_145b02e50;

void FUN_1400244d0(BSSpinLock* lock, const char* name);
void** FUN_1416269a0(void* element);
int FUN_140432170(void* visitor, void* element);

struct ContextSave_FUN_140432990
{
    explicit ContextSave_FUN_140432990(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = old; }
    uint32_t old;
};

struct LockGuard_FUN_140432990
{
    explicit LockGuard_FUN_140432990(BSSpinLock* l) : lock(l) { FUN_1400244d0(lock, 0); }
    void Release()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct Owner_FUN_140432990
{
    char pad00[0x40];
    uint32_t arrayFlags;   // 40: high bit set = elements stored inline
    void* arrayData;       // 48: inline storage or heap pointer
    uint32_t arraySize;    // 50
    char pad54[0xc8 - 0x54];
    BSSpinLock lock;       // c8
};

void FUN_140432990(Owner_FUN_140432990* owner, void** visitor)
{
    ContextSave_FUN_140432990 save(0x73);
    LockGuard_FUN_140432990 guard(&owner->lock);
    int result = 1;
    for (uint32_t i = 0; i < owner->arraySize; ++i)
    {
        if (result != 1)
            break;
        void** data = (owner->arrayFlags & 0x80000000) ? (void**)&owner->arrayData : (void**)owner->arrayData;
        void** slot = &data[i];
        result = 1;
        if (*slot && *FUN_1416269a0(*slot) == DAT_145b02e50)
            result = FUN_140432170(*visitor, *slot);
    }
    guard.Release();
    save.Restore();
}
}   // namespace f4m_140432990

// @f4 0x140432d00
namespace f4m_140432d00 {
// FUN_140432d00
struct Item_140432d00 {
    char data[0x58];
};

struct Container_140432d00 {
    char pad[0x10];
    Item_140432d00 items[0x2c];
};

bool FUN_1401bda30(void* dest, uint32_t* index, Item_140432d00* item);

bool FUN_140432d00(Container_140432d00* self, void* dest)
{
    bool ok = true;
    uint32_t i = 0;
    do {
        if (!ok)
            break;
        uint32_t index = i;
        ok = FUN_1401bda30(dest, &index, &self->items[i]);
        ++i;
    } while (i < 0x2c);
    return ok;
}
}   // namespace f4m_140432d00

// @f4 0x140432d70
namespace f4m_140432d70 {
struct BSTEventSinkBSActiveGraphIfInactiveEvent;  // BSTEventSink<BSActiveGraphIfInactiveEvent>

// BSTArray<BSTEventSink<BSActiveGraphIfInactiveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSActiveGraphIfInactiveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSActiveGraphIfInactiveEvent>*, BSTEventSink<BSActiveGraphIfInactiveEvent>*>: tells whether two items are the same.
struct BSTEventSinkBSActiveGraphIfInactiveEventEqualFunctor {
    bool operator()(const BSTEventSinkBSActiveGraphIfInactiveEvent* a, const BSTEventSinkBSActiveGraphIfInactiveEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_140432d70(BSTEventSinkBSActiveGraphIfInactiveEventPtrArray& array, BSTEventSinkBSActiveGraphIfInactiveEvent*& key, BSTEventSinkBSActiveGraphIfInactiveEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSActiveGraphIfInactiveEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140432d70

// @f4 0x140432dd0
namespace f4m_140432dd0 {
struct BSTEventSinkBSActiveGraphIfInactiveEvent;  // BSTEventSink<BSActiveGraphIfInactiveEvent>

// BSTArray<BSTEventSink<BSActiveGraphIfInactiveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSActiveGraphIfInactiveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_140432dd0(BSTEventSinkBSActiveGraphIfInactiveEventPtrArray& array, BSTEventSinkBSActiveGraphIfInactiveEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSActiveGraphIfInactiveEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140432dd0

// @f4 0x140432e50
namespace f4m_140432e50 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140432e50 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140432e50* FUN_140432e50();
};

extern void FUN_141b10d00(void*);

Cls140432e50* Cls140432e50::FUN_140432e50()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_140432e50

// @f4 0x140432e80
namespace f4m_140432e80 {
extern "C" void FUN_14003b0a0(void* self, const char* name, uint32_t flags);
extern "C" const char DAT_142c4bb83;

extern "C" void* FUN_140432e80(void* self, void* other)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<uint64_t*>(p + 0x108) = 0;
    *reinterpret_cast<uint32_t*>(p + 0x110) = 0;
    const char* name = *reinterpret_cast<const char**>(reinterpret_cast<uint8_t*>(other) + 0x108);
    if (name == nullptr) {
        name = &DAT_142c4bb83;
    }
    FUN_14003b0a0(self, name, 0);
    return self;
}
}   // namespace f4m_140432e80

// @f4 0x140432ec0
namespace f4m_140432ec0 {
extern "C" void FUN_14003b0a0(void* self, const char* name, uint32_t flags);
extern "C" const char DAT_142c4bb83;

extern "C" void* FUN_140432ec0(void* self, void* other)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<uint64_t*>(p + 0x108) = 0;
    *reinterpret_cast<uint32_t*>(p + 0x110) = 0;
    const char* name = *reinterpret_cast<const char**>(reinterpret_cast<uint8_t*>(other) + 0x108);
    if (name == nullptr) {
        name = &DAT_142c4bb83;
    }
    FUN_14003b0a0(self, name, 0);
    return self;
}
}   // namespace f4m_140432ec0

// @f4 0x140432f00
namespace f4m_140432f00 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140432f00 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140432f00* FUN_140432f00();
};

extern void FUN_141b10d00(void*);

Cls140432f00* Cls140432f00::FUN_140432f00()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_140432f00

// @f4 0x140432fa0
namespace f4m_140432fa0 {
struct FixedString
{
    const char* text;
};

struct NamedEntry
{
    uint64_t key;
    FixedString name;
    FixedString description;
    FixedString label;
    uint32_t id;
};

FixedString* FUN_141b41d70(FixedString* destination, const FixedString& source);
FixedString* FUN_141b41ca0(FixedString* destination);

NamedEntry* FUN_140432fa0(NamedEntry* entry, const FixedString& name, const FixedString& label,
                          const uint32_t& id)
{
    entry->key = id;
    FUN_141b41d70(&entry->name, name);
    FUN_141b41ca0(&entry->description);
    FUN_141b41d70(&entry->label, label);
    entry->id = id;
    return entry;
}
}   // namespace f4m_140432fa0
