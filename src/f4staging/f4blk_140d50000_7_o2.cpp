// src/f4staging/f4blk_140d50000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSoundHandle.h"
#include <stdint.h>
#include <string.h>
#include <intrin.h>
#include <atomic>
#include <stddef.h>
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "NiPoint3.h"

// @f4 0x140d570c0
namespace f4m_140d570c0 {
// Appends a fixed block of values to the destination array.
void FUN_140d09eb0(void* array, const void* src, uint32_t byteCount, uint32_t itemSize, uint32_t arg5);

// src: reasoned name (virtual function slot 1)
struct SeenData {
    void* owner;        // +0x00
    uint32_t values[8]; // +0x08
};

void FUN_140d570c0(SeenData* self, void* dest)
{
    FUN_140d09eb0(dest, self->values, 0x20, 4, 0);
}
}   // namespace f4m_140d570c0

// @f4 0x140d570f0
namespace f4m_140d570f0 {
// src: RTTI owner SeenData (virtual function slot 2). The vtable slot carries no
// method name, and the body only forwards to one helper, so no member name is
// asserted here and the address placeholder is kept.

struct SeenData
{
    unsigned char reserved[8];
    unsigned char data[0x20];
};

extern void* FUN_140d06e20(void* source, void* dest, unsigned int size, unsigned int count);

void* FUN_140d570f0(SeenData* self, void* source)
{
    return FUN_140d06e20(source, self->data, 32, 4);
}
}   // namespace f4m_140d570f0

// @f4 0x140d57110
namespace f4m_140d57110 {
// src: PC_PDB_2019 0x140d57110 (class layout from the same build)
class SeenData
{
public:
    SeenData() { memset(unk08, 0, sizeof(unk08)); }
    virtual ~SeenData();

    uint8_t unk08[32];   // 08
};

class IntSeenData : public SeenData
{
public:
    IntSeenData(char acSectionX, char acSectionY);

    char cSectionX;              // 28
    char cSectionY;              // 29
    IntSeenData* pNextSection;   // 30
};

IntSeenData::IntSeenData(char acSectionX, char acSectionY)
    : cSectionX(acSectionX), cSectionY(acSectionY), pNextSection(0)
{
}
}   // namespace f4m_140d57110

// @f4 0x140d57150
namespace f4m_140d57150 {
class SeenValue
{
public:
    virtual ~SeenValue() throw();
};

class SeenData
{
public:
    virtual ~SeenData() throw() {}

    char pad08[0x28];
};

class IntSeenData : public SeenData
{
public:
    virtual ~IntSeenData() throw()
    {
        delete value;
    }

    void FUN_140d57150();

    SeenValue* value;           // 0x30
};

void IntSeenData::FUN_140d57150()
{
    this->IntSeenData::~IntSeenData();
}
}   // namespace f4m_140d57150

// @f4 0x140d57190
namespace f4m_140d57190 {
struct ByteWriter_140d57190
{
    char pad00[8];
    uint8_t* data;              // 0x08
    uint32_t capacity;          // 0x10
    uint32_t size;              // 0x14
};

int FUN_140d09c10(ByteWriter_140d57190* writer);
void FUN_140d09d80(ByteWriter_140d57190* writer, uint32_t count, int marker);
void FUN_140d09eb0(ByteWriter_140d57190* writer, const void* src, uint32_t elemSize, uint32_t count, int flags);
void FUN_140d0a110(ByteWriter_140d57190* writer, uint32_t newCapacity);

// src: RTTI (class name; virtual slot 1)
class IntSeenData
{
public:
    virtual ~IntSeenData();
    virtual void FUN_140d57190(ByteWriter_140d57190* writer);

    char pad08[0x28 - 0x8];
    uint8_t flag28;             // 0x28
    uint8_t flag29;             // 0x29
    char pad2A[0x30 - 0x2A];
    IntSeenData* next;          // 0x30
};

void IntSeenData::FUN_140d57190(ByteWriter_140d57190* writer)
{
    uint32_t count = 0;
    int marker = FUN_140d09c10(writer);
    for (IntSeenData* node = this; node; node = node->next)
    {
        uint8_t value = node->flag28;
        uint32_t newSize = writer->size + 1;
        if (newSize > writer->capacity)
            FUN_140d0a110(writer, newSize);
        writer->data[writer->size] = value;
        writer->size = newSize;
        value = node->flag29;
        newSize = writer->size + 1;
        if (newSize > writer->capacity)
            FUN_140d0a110(writer, newSize);
        writer->data[writer->size] = value;
        writer->size = newSize;
        FUN_140d09eb0(writer, &node->pad08, 0x20, 4, 0);
        ++count;
    }
    FUN_140d09d80(writer, count, marker);
}
}   // namespace f4m_140d57190

// @f4 0x140d573f0
namespace f4m_140d573f0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void* vf0(int);
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d3dea0[];
extern unsigned char DAT_142d3dec0[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_140d573f0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d3dec0;
    if (apArg1->m30 != 0)
    {
        apArg1->m30->vf0(1);
    }
    apArg1->m0 = DAT_142d3dea0;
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
}   // namespace f4m_140d573f0

// @f4 0x140d57470
namespace f4m_140d57470 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (SeenData, vtable slot 0 is its scalar deleting destructor)
class SeenData
{
public:
	virtual ~SeenData() {}

	void* FUN_140d57470(unsigned int flags);
};

void* SeenData::FUN_140d57470(unsigned int flags)
{
	this->SeenData::~SeenData();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140d57470

// @f4 0x140d57540
namespace f4m_140d57540 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d57540(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d57540

// @f4 0x140d57590
namespace f4m_140d57590 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140d57590 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140d57590 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140d57590* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140d57590* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140d57590(void* context, Entry140d57590** item)
{
    EntryManager140d57590* manager = DAT_1458cd0a0;
    Entry140d57590* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140d57590

// @f4 0x140d575f0
namespace f4m_140d575f0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d575f0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d575f0

// @f4 0x140d57670
namespace f4m_140d57670 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d57670(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d57670

// @f4 0x140d576f0
namespace f4m_140d576f0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d576f0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d576f0

// @f4 0x140d57780
namespace f4m_140d57780 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140d57780(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140d57780

// @f4 0x140d577a0
namespace f4m_140d577a0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140d577a0(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140d577a0

// @f4 0x140d577f0
namespace f4m_140d577f0 {
struct ResourceCache {
    void* dispatch;
};

struct ResourceManager {
    uint8_t cacheHeader[0x100];
    ResourceCache cache;
};

struct ResourceEntry
{
    const void* dispatch;
    uint32_t resourceId;
    volatile long stateAndReferences;
};

struct ResourceHandle
{
    ResourceEntry* entry;
};

struct ResourceVisitor;
extern ResourceManager* DAT_1438ccfd0;

void FUN_1400041b0(ResourceCache* cache, ResourceEntry* entry);

bool FUN_140d577f0(ResourceVisitor* visitor, const ResourceHandle& resource)
{
    ResourceEntry* entry = resource.entry;
    ResourceManager* manager = DAT_1438ccfd0;
    const uint32_t state = entry->stateAndReferences & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(&manager->cache, entry);
        static_cast<void>(entry->stateAndReferences);
    }
    return true;
}
}   // namespace f4m_140d577f0

// @f4 0x140d57840
namespace f4m_140d57840 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140d57840(ManagedObject* const& object)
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
}   // namespace f4m_140d57840

// @f4 0x140d578a0
namespace f4m_140d578a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140d578a0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140d578a0

// @f4 0x140d578f0
namespace f4m_140d578f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140d578f0(ManagedObject* const& object)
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
}   // namespace f4m_140d578f0

// @f4 0x140d57950
namespace f4m_140d57950 {
class Actor;
class MagicItem;
class EffectItem;
struct ActorCause;

extern "C" {
extern const unsigned char DAT_142d3e028[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
}

void FUN_140c4e360(void* effect, Actor* caster, MagicItem* spell, EffectItem* item);
void FUN_141b0f450(unsigned char* state, unsigned* fence);
void* FUN_141b0efd0(unsigned char* pool, size_t size, unsigned alignment, bool aligned);
ActorCause* FUN_140699ae0(void* memory, Actor* actor);
void FUN_140699cc0(ActorCause* cause);

struct ActorCause {
    char pad[0x14];
    long iRefCount;
};

struct ActorVtable {
    char pad[0x328];
    void (*SetActorCause)(Actor*, ActorCause*);
    ActorCause* (*GetActorCause)(Actor*);
};

class SpawnHazardEffect {
public:
    SpawnHazardEffect(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect);

    const void* vftable;
    char base[0x90];
    ActorCause* spActorCause;
    unsigned int hHazard;
};

// src: PC_PDB_2019 0x140d57950
SpawnHazardEffect::SpawnHazardEffect(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect)
{
    FUN_140c4e360(this, apCaster, apSpell, apEffect);
    vftable = DAT_142d3e028;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    spActorCause = 0;
    hHazard = 0;

    if (!apCaster)
        return;

    ActorCause* cause = (*(ActorVtable**)apCaster)->GetActorCause(apCaster);
    if (!cause) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        void* memory = FUN_141b0efd0(DAT_1438cc980, 0x18, 0, false);
        cause = memory ? FUN_140699ae0(memory, apCaster) : 0;
        (*(ActorVtable**)apCaster)->SetActorCause(apCaster, cause);
    }

    ActorCause* oldCause = spActorCause;
    if (oldCause != cause) {
        if (cause)
            _InterlockedIncrement(&cause->iRefCount);
        spActorCause = cause;
        if (oldCause)
            FUN_140699cc0(oldCause);
    }
}
}   // namespace f4m_140d57950

// @f4 0x140d57a50
namespace f4m_140d57a50 {
void FUN_140699cc0(char*);
void FUN_140c4e550(char*);
extern char DAT_142d3e028[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140d57a50(char* arg0)
{
    *reinterpret_cast<char**>(arg0) = DAT_142d3e028;
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x98));
    if (value1 != 0) {
        *reinterpret_cast<char**>((arg0 + 0x98)) = 0;
        FUN_140699cc0(value1);
    }
    char* value4 = *reinterpret_cast<char**>((arg0 + 0x98));
    if (value4 != 0) {
        FUN_140699cc0(value4);
    }
    FUN_140c4e550(arg0);
}
}   // namespace f4m_140d57a50

// @f4 0x140d57aa0
namespace f4m_140d57aa0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x90];
    void* m98; // +0x98
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d3e028[];
extern unsigned char DAT_1438cc980[];
void* FUN_140699cc0(void*);
void* FUN_140c4e550(void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_140d57aa0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d3e028;
    if (apArg1->m98 != 0)
    {
        void* value = apArg1->m98;
        apArg1->m98 = 0;
        FUN_140699cc0(value);
    }
    if (apArg1->m98 != 0)
    {
        FUN_140699cc0(apArg1->m98);
    }
    FUN_140c4e550(apArg1);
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
}   // namespace f4m_140d57aa0

// @f4 0x140d57bb0
namespace f4m_140d57bb0 {
// Handles a queued start: spawns the hazard unless bit 18 of the effect's flags is set.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (ActiveEffect); the flags field is named in our own words, with a bit test of our own
class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    bool IsFlagSet(uint32_t bit) const { return ((flags >> bit) & 1) != 0; }

    unsigned char unknown008[0x7C];
    uint32_t flags;   // 084
};

// src: RTTI (SpawnHazardEffect)
class SpawnHazardEffect : public ActiveEffect
{
public:
    void FUN_140d57bb0();
    void FUN_140d57c80();   // spawns the hazard
};

void SpawnHazardEffect::FUN_140d57bb0()
{
    if (!IsFlagSet(18))
        FUN_140d57c80();
}
}   // namespace f4m_140d57bb0

// @f4 0x140d57bd0
namespace f4m_140d57bd0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_140d57bd0
{
    explicit ScopedMemoryContext_140d57bd0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_140d57bd0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_141b0f450(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

class Actor;
class MagicItem;
class EffectItem;

// src: RTTI.
class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    char pad08[0x98 - 8];
};

// src: RTTI.
class SpawnHazardEffect : public ActiveEffect
{
public:
    SpawnHazardEffect(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect) throw();
    static ActiveEffect* Instantiate(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect);
    char pad98[0xa8 - 0x98];
};

// src: PC_PDB_2019 0x140d57bd0
ActiveEffect* SpawnHazardEffect::Instantiate(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect)
{
    ScopedMemoryContext_140d57bd0 scope(0x5c);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0xa8, 0, false);
    return memory ? new (memory) SpawnHazardEffect(apCaster, apSpell, apEffect) : 0;
}
}   // namespace f4m_140d57bd0

// @f4 0x140d57c80
namespace f4m_140d57c80 {
class HandleManager;
class ActorCause;
class BGSHazard;
class TESObjectCELL;
class MagicItem;
class EffectSetting;
class NiNode;
class TESBoundObject;
struct AddTargetData;

extern const NiPoint3 DAT_145c08da0;

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
};

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

extern uint32_t DAT_1438cce04;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);

    static BSPointerHandle<T> GetHandle(T* apObject) {
        if (apObject && !(apObject->uiRefCount & 0x3ff)) {
            BSPointerHandle<T> hNone;
            hNone.uiHandle = DAT_1438cce04;
            return hNone;
        }
        return CreateHandle(apObject);
    }
};

template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class TESForm {
public:
    virtual ~TESForm();

    void* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class NiRefObject {
public:
    virtual ~NiRefObject();

    long uiRefCount;
};

class BSHandleRefObject : public NiRefObject {
};

struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource {
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    uint8_t cNotifying;
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
};

class Hazard : public TESObjectREFR {
public:
    static Hazard* Spawn(const struct SpawnData& arData);
};

class MagicTarget {
public:
    virtual ~MagicTarget();
    virtual bool AddTarget(AddTargetData& arData);
    virtual TESObjectREFR* GetTargetStatsObject();
};

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESFullName : public BaseFormComponent {
public:
    uint64_t uiUnknown08;
};

class BGSMenuDisplayObject : public BaseFormComponent {
public:
    uint64_t uiUnknown08;
};

class BGSKeywordForm : public BaseFormComponent {
public:
    uint64_t uiUnknown08;
    uint64_t uiUnknown10;
    uint64_t uiUnknown18;
};

class ActorValueInfo;

class EffectSetting : public TESForm, public TESFullName, public BGSMenuDisplayObject, public BGSKeywordForm {
public:
    struct EffectSettingData {
        uint32_t uiFlags;
        uint32_t uiUnknown04;
        BGSHazard* pHazard;
        uint64_t uiUnknown10;
        uint64_t uiUnknown18;
        uint64_t uiUnknown20;
        uint64_t uiUnknown28;
        uint64_t uiUnknown30;
        uint64_t uiUnknown38;
        uint64_t uiUnknown40;
        uint64_t uiUnknown48;
        uint64_t uiUnknown50;
        uint64_t uiUnknown58;
        int32_t eArchetype;
        uint32_t uiUnknown64;
        ActorValueInfo* pPrimaryActorValue;
        uint64_t uiUnknown70;
        uint64_t uiUnknown78;
        uint64_t uiUnknown80;
        ActorValueInfo* pSecondaryActorValue;
        uint64_t uiUnknown90;
        uint64_t uiUnknown98;
        uint64_t uiUnknownA0;
        uint64_t uiUnknownA8;
        uint64_t uiUnknownB0;
        float fHazardScale;
    };

    void* pFilterValidationFunction;
    void* pFilterValidationItem;
    EffectSettingData data;
};

struct SpawnData {
    SpawnData()
        : fDuration(0.0f)
        , fRadius(0.0f)
        , fMagnitude(0.0f)
        , bMustSpawn(true)
        , bPersistent(false)
    {
        ImpactNormal.x = DAT_145c08da0.x;
        ImpactNormal.y = DAT_145c08da0.y;
        ImpactNormal.z = DAT_145c08da0.z;
        ForwardVector.x = DAT_145c08da0.x;
        ForwardVector.y = DAT_145c08da0.y;
        ForwardVector.z = DAT_145c08da0.z;
    }

    void SetLocation(const NiPoint3& arLoc) {
        Location.x = arLoc.x;
        Location.y = arLoc.y;
        Location.z = arLoc.z;
    }

    void InheritAndScale(MagicItem* apSpell, EffectSetting* apEffectSetting, bool abFlag, float afScale);

    BGSHazard* pHazard;
    TESObjectCELL* pCell;
    NiPoint3 Location;
    NiPoint3 ImpactNormal;
    NiPoint3 ForwardVector;
    ActorCause* pActorCause;
    float fDuration;
    float fRadius;
    float fMagnitude;
    bool bMustSpawn;
    bool bPersistent;
    bool bIgnoreRadiusCheck;
};

class EffectItem {
public:
    uint64_t uiUnknown00;
    uint64_t uiUnknown08;
    EffectSetting* pEffectSetting;
};

class BSIntrusiveRefCounted {
public:
    uint32_t uiRefCount;
};

class ActiveEffectReferenceEffectController {
public:
    virtual ~ActiveEffectReferenceEffectController();

    uint64_t uiUnknown08;
    uint64_t uiUnknown10;
    uint64_t uiUnknown18;
};

class ActiveEffect : public BSIntrusiveRefCounted {
public:
    virtual ~ActiveEffect();

    EffectSetting* QEffectSetting() const;
    float GetMagnitude() const;

    ActiveEffectReferenceEffectController HitEffectController;
    BSSoundHandle PersistentSound;
    BSPointerHandle<class Actor> hCaster;
    NiPointer<NiNode> spSourceNode;
    MagicItem* pSpell;
    EffectItem* pEffect;
    MagicTarget* pTarget;
    TESBoundObject* pSource;
    void* pHitEffects;
    MagicItem* pDisplacementSpell;
    float fElapsedSeconds;
    float fDuration;
    float fMagnitude;
    uint32_t uiFlags;
    int32_t eConditionStatus;
    uint16_t usUniqueID;
    int32_t eCastingSource;
};

class SpawnHazardEffect : public ActiveEffect {
public:
    void SpawnHazard();

    NiPointer<ActorCause> spActorCause;
    BSPointerHandle<Hazard> hHazard;
};

// src: PC_PDB_2019 0x140d57c80
void SpawnHazardEffect::SpawnHazard() {
    TESObjectREFR* pTargetRef = pTarget->GetTargetStatsObject();
    BGSHazard* pHazard = QEffectSetting()->data.pHazard;
    if (pHazard && pTargetRef && pTargetRef->pParentCell) {
        SpawnData spawnData;
        spawnData.pHazard = pHazard;
        spawnData.pCell = pTargetRef->pParentCell;
        spawnData.SetLocation(pTargetRef->data.Location);
        spawnData.pActorCause = spActorCause;
        spawnData.bIgnoreRadiusCheck = true;
        spawnData.fMagnitude = GetMagnitude();
        float fScale = QEffectSetting()->data.fHazardScale;
        bool bDualCast = (uiFlags & 0x1000) != 0;
        MagicItem* pItem = pSpell;
        spawnData.InheritAndScale(pItem, QEffectSetting(), bDualCast, fScale);
        hHazard = BSPointerHandleManagerInterface<Hazard, HandleManager>::GetHandle(Hazard::Spawn(spawnData));
    }
}
}   // namespace f4m_140d57c80

// @f4 0x140d57e30
namespace f4m_140d57e30 {
struct Object;
class Type1_58;
struct Result1;

struct Object
{
	char pad00[0x58];
	Type1_58* p58;
};

class Type1_58
{

public:
	virtual void V0();
	virtual void V1();
	virtual unsigned __int64 V2();
};

struct Result1
{
	char pad00[0x78];
	unsigned __int64 u78;
};

extern unsigned __int64 DAT_145ac64f0;
Result1* FUN_140c4eb80(Object*);
void FUN_140d591d0(unsigned __int64, Object*);
void FUN_140c4ede0(Object*, unsigned char);

void FUN_140d57e30(Object* apThis)
{
	unsigned __int64 r0 = apThis->p58->V2();
	unsigned __int64 v0 = r0;
	Result1* r1 = FUN_140c4eb80(apThis);
	if (r1->u78)
	{
	if (v0)
	{
	FUN_140d591d0(DAT_145ac64f0, apThis);
	return;
	}
	}
	FUN_140c4ede0(apThis, 1);
}
}   // namespace f4m_140d57e30

// @f4 0x140d57f00
namespace f4m_140d57f00 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d57f00(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d57f00

// @f4 0x140d57f50
namespace f4m_140d57f50 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140d57f50 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140d57f50 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140d57f50* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140d57f50* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140d57f50(void* context, Entry140d57f50** item)
{
    EntryManager140d57f50* manager = DAT_1458cd0a0;
    Entry140d57f50* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140d57f50

// @f4 0x140d57fa0
namespace f4m_140d57fa0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

struct SafeSleep {
  unsigned spins;
  SafeSleep() : spins(0) {}
  void Wait() {
    if (spins < 10000) {
      ++spins;
      Sleep(0);
    } else {
      Sleep(1);
    }
  }
};

class BSPrecisionTimer {
public:
  static __int64 GetTimer();
};

struct BSPackedTask {
  unsigned __int64 data[16];
};

class BSPackedTaskQueue {
public:
  virtual ~BSPackedTaskQueue();
  virtual bool QueueTask(const BSPackedTask &arTask);
  virtual void Unused2();
  virtual void Unused3();
  virtual bool GetNextTask(BSPackedTask &arTask);
  char queueData[0x10];
  unsigned __int64 uiQueuedBytes;
  char queueData2[0x8];
  void (*pUnpackFunc)(const BSPackedTask &arTask);
};

extern float DAT_143845850;
extern unsigned int DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

class TaskQueueInterface {
public:
  BSPackedTaskQueue *pQueue;
  BSPackedTaskQueue *pSecondaryQueue;
  BSPackedTaskQueue *pActiveQueue;
  bool ProcessQueues(float afBudgetMS, unsigned int auiMaxIterations);
};

// src: PC_PDB_2019 0x140d57fa0
bool TaskQueueInterface::ProcessQueues(float afBudgetMS, unsigned int auiMaxIterations) {
  unsigned int uiEmptyQueues = 0;
  __int64 iStartTime = BSPrecisionTimer::GetTimer();
  unsigned int uiIterations = 0;
  __int64 iBudget = (__int64)(DAT_143845850 * afBudgetMS);
  do {
    unsigned thread = GetCurrentThreadId();
    long *count = reinterpret_cast<long *>(const_cast<uint32_t *>(&DAT_145ac6528.lockCount));
    if (DAT_145ac6528.owningThread == thread) {
      _InterlockedIncrement(count);
    } else {
      SafeSleep backoff;
      while (_InterlockedCompareExchange(count, 1, 0)) {
        backoff.Wait();
      }
      DAT_145ac6528.owningThread = thread;
      _mm_mfence();
    }
    DAT_145ac64e8 = GetCurrentThreadId();
    BSPackedTaskQueue *pqueue = pActiveQueue;
    pActiveQueue = pqueue == pQueue ? pSecondaryQueue : pQueue;
    DAT_145ac6528.Unlock();
    if (!pqueue->uiQueuedBytes) {
      ++uiEmptyQueues;
    } else {
      BSPackedTask task;
      memset(&task, 0, sizeof(task));
      bool bmore;
      do {
        bmore = pqueue->GetNextTask(task);
        if (bmore)
          pqueue->pUnpackFunc(task);
      } while (bmore);
      uiEmptyQueues = 1;
    }
  } while (uiEmptyQueues < 2 && ++uiIterations < auiMaxIterations &&
           BSPrecisionTimer::GetTimer() - iStartTime <= iBudget);
  DAT_145ac64e8 = 0;
  return uiEmptyQueues >= 2;
}
}   // namespace f4m_140d57fa0
