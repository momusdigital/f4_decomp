// src/f4staging/f4blk_140fa0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <cstdint>
#include "NiPoint3.h"
#include <BSTArray.h>
#include <stdint.h>

// @f4 0x140fa7170
namespace f4m_140fa7170 {
extern "C" void FUN_1400244d0(BSSpinLock* lock, const char* name);

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = (tailCount < removeCount) ? tailCount : removeCount;
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::RegisterSink instantiation; exact owner unverified
    void FUN_140fa7170(BSTEventSink* sink);
};

void BSTEventSource::FUN_140fa7170(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingRegisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingRegisters.Push(sink);
        }
    } else {
        if (sinks.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            sinks.Push(sink);
        }
    }

    uint32_t unregIdx = pendingUnregisters.Find(sink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingUnregisters.RemoveFast(unregIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140fa7170

// @f4 0x140fa7320
namespace f4m_140fa7320 {
void FUN_140fa7320(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140fa7320

// @f4 0x140fa73e0
namespace f4m_140fa73e0 {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140fa7320(ListedObjectArray* array, uint32_t index, uint32_t count);

void FUN_140fa73e0(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    FUN_1400244d0(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            FUN_140fa7320(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace f4m_140fa73e0

// @f4 0x140fa7660
namespace f4m_140fa7660 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140fa7660(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fa7660

// @f4 0x140fa76b0
namespace f4m_140fa76b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140fa76b0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140fa76b0

// @f4 0x140fa7700
namespace f4m_140fa7700 {
extern "C" void FUN_141b10fd0(void*);
extern "C" void FUN_141b10d00(void*);

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
    struct Event;
}

template <class T>
class BSTEventSink {
public:
    virtual void DummySink();
};

class TESForm {
public:
    virtual void DummyForm();
    uint8_t pad08[0x12];
    uint8_t formType;
    uint8_t pad1B[5];
};

class BSHandleRefObject {
public:
    virtual void DummyHandleRef();
    uint64_t pad08;
};

class IAnimationGraphManagerHolder {
public:
    virtual void DummyAnimGraph();
};

class IKeywordFormBase {
public:
    virtual void DummyKeyword();
};

class ActorValueOwner {
public:
    virtual void DummyAVO();
};

class Projectile
    : public TESForm
    , public BSHandleRefObject
    , public BSTEventSink<BSActiveGraphIfInactiveEvent>
    , public BSTEventSink<BSAnimationGraphEvent>
    , public BSTEventSink<BGSInventoryListEvent::Event>
    , public IAnimationGraphManagerHolder
    , public IKeywordFormBase
    , public ActorValueOwner
{
public:
    Projectile();
    uint8_t pad60[0x270 - 0x60];
};

struct ArrWrap {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    ArrWrap() {
        FUN_141b10fd0(&alloc);
        FUN_141b10d00(&base);
    }
};

class ConeProjectile : public Projectile {
public:
    ConeProjectile();
    uint64_t unk270;
    uint64_t unk278;
    uint8_t pad280[0x10];
    uint64_t unk290;
    ArrWrap arr298;
};

ConeProjectile::ConeProjectile()
    : Projectile()
    , unk270(0)
    , unk278(0)
    , unk290(0)
    , arr298()
{
    formType = 0x47;
}
}   // namespace f4m_140fa7700

// @f4 0x140fa77b0
namespace f4m_140fa77b0 {
// src: PC_PDB_2019 0x140fa77b0

struct BSActiveGraphIfInactiveEvent {};
struct BSAnimationGraphEvent {};
namespace BGSInventoryListEvent { struct Event {}; }

class ProjectileLaunchData
{
public:
    NiPoint3 Origin;            // +0x00
    char     m_pad0[160 - 12];
};

class TESForm
{
public:
    virtual ~TESForm();

private:
    char          m_pad0[0x12];

public:
    unsigned char m_formType;   // +0x1a

private:
    char          m_pad1[5];
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();

private:
    char m_pad0[8];
};

template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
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

class Projectile : public TESForm,
                   public BSHandleRefObject,
                   public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                   public BSTEventSink<BSAnimationGraphEvent>,
                   public BSTEventSink<BGSInventoryListEvent::Event>,
                   public IAnimationGraphManagerHolder,
                   public IKeywordFormBase,
                   public ActorValueOwner
{
public:
    Projectile(const ProjectileLaunchData& arLaunchData);

private:
    char m_pad0[624 - 0x60];
};

// The shared header does not declare these two constructors yet; call them by placeholder.
extern "C" void FUN_141b10fd0(void* pAllocator);   // BSTArrayHeapAllocator::BSTArrayHeapAllocator
extern "C" void FUN_141b10d00(void* pBase);        // BSTArrayBase::BSTArrayBase

struct BSTArrayOfBodyId
{
    BSTArrayOfBodyId()
    {
        FUN_141b10fd0(&m_allocator);
        FUN_141b10d00(&m_base);
    }

    BSTArrayHeapAllocator m_allocator;   // +0x00
    BSTArrayBase          m_base;        // +0x10
    char                  m_pad0[4];
};

class ConeProjectile : public Projectile
{
public:
    ConeProjectile(const ProjectileLaunchData& arLaunchData);

private:
    int       eImpactResult;                  // +624
    float     fEnvironmentTimer;              // +628
    float     fConeAngleTangent;              // +632
    float     fInitialCollisionSphereRadius;  // +636
    NiPoint3  Origin;                         // +640
    void*     spCollisionShape;               // +656
    BSTArrayOfBodyId Collisions;              // +664
};

ConeProjectile::ConeProjectile(const ProjectileLaunchData& arLaunchData)
    : Projectile(arLaunchData)
    , eImpactResult(0)
    , fEnvironmentTimer(0.0f)
    , fConeAngleTangent(0.0f)
    , fInitialCollisionSphereRadius(0.0f)
    , spCollisionShape(0)
{
    m_formType = 0x47;

    Origin = arLaunchData.Origin;
}
}   // namespace f4m_140fa77b0

// @f4 0x140fa7890
namespace f4m_140fa7890 {
struct Object;
struct Object2;

struct Object
{
    void* m0;
    uint8_t pad8[0x18];
    void* m20;
    uint8_t pad28[0x8];
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    void* m50;
    void* m58;
    uint8_t pad60[0x230];
    void* m290;
    unsigned char m298;
};

struct Object2
{
    void* m0;
    uint8_t pad8[0x8];
    int m10;
};

extern unsigned char DAT_142d53ee8[];
extern unsigned char DAT_142d54640[];
extern unsigned char DAT_142d54658[];
extern unsigned char DAT_142d54670[];
extern unsigned char DAT_142d54688[];
extern unsigned char DAT_142d546a8[];
extern unsigned char DAT_142d54780[];
extern unsigned char DAT_142d547a8[];
extern "C" void FUN_1403eb950(Object*);
extern "C" void FUN_140fc9df0(void*);
extern "C" void FUN_141b10fc0(void*);
extern "C" void FUN_141b111f0(Object2*);
extern "C" void FUN_141b11250(Object2*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8;
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void FUN_140fa7890(Object* apArg1)
{
    (&apArg1->m0)[0] = DAT_142d53ee8;
    (&apArg1->m20)[0] = DAT_142d54640;
    (&apArg1->m30)[0] = DAT_142d54658;
    (&apArg1->m38)[0] = DAT_142d54670;
    (&apArg1->m40)[0] = DAT_142d54688;
    (&apArg1->m48)[0] = DAT_142d546a8;
    (&apArg1->m50)[0] = DAT_142d54780;
    (&apArg1->m58)[0] = DAT_142d547a8;
    FUN_1403eb950(apArg1);
    Object2* sub = (Object2*)&apArg1->m298;
    if (sub->m0 != 0)
    {
        FUN_141b111f0(sub);
        (&sub->m10)[0] = 0;
        if (sub->m0 != 0)
        {
            FUN_141b111f0(sub);
            (&sub->m10)[0] = 0;
        }
    }
    FUN_141b10fc0(&sub->m10);
    FUN_141b11250(sub);
    if (apArg1->m290 != 0)
    {
        HkRemoveReference(apArg1->m290);
    }
    (&apArg1->m290)[0] = 0;
    FUN_140fc9df0(apArg1);
}
}   // namespace f4m_140fa7890

// @f4 0x140fa79b0
namespace f4m_140fa79b0 {
typedef uint64_t (*StoredCallback1)();
typedef uint64_t (*StoredCallback2)(uint64_t);
typedef void (*StoredCallback3)(uint64_t, uint64_t);
extern uint8_t DAT_145c08ec0[];

void FUN_140fa79b0(int64_t *argument1)



{

  int64_t *value1;

  int64_t value2;

  

  value1 = (int64_t *)(*reinterpret_cast<const StoredCallback1*>((*argument1 + 0x460)))();

  if ((value1 != (int64_t *)0x0) && (value2 = (*reinterpret_cast<const StoredCallback2*>((*value1 + 0x10)))((uint64_t)(value1)), value2 != 0)) {

    do {

      if (value2 == reinterpret_cast<uintptr_t>(DAT_145c08ec0)) {

                    

                    

        (*reinterpret_cast<const StoredCallback3*>((*value1 + 0x168)))((uint64_t)(value1), (uint64_t)(0));

        return;

      }

      value2 = *(int64_t *)(value2 + 8);

    } while (value2 != 0);

    return;

  }

  return;

}
}   // namespace f4m_140fa79b0

// @f4 0x140fa7cd0
namespace f4m_140fa7cd0 {
class BGSSaveFormBuffer;
class TESForm;

struct NiPoint3
{
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) { x = other.x; y = other.y; z = other.z; return *this; }

    float x, y, z;
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};


// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t Header[0x10];   // 18
    void* pForm;            // 28
};

// src: RTTI (Projectile)
class Projectile
{
public:
    virtual ~Projectile();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);    // slot 17

    uint8_t pad08[0x270 - 0x08];
};

// src: PC_PDB_2019 (ConeProjectile)
class ConeProjectile : public Projectile
{
public:
    // src: PC_PDB_2019 (ConeProjectile::ImpactResult)
    enum ImpactResult
    {
    };

    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    ImpactResult eImpactResult;             // 270
    float fEnvironmentTimer;                // 274
    float fConeAngleTangent;                // 278
    float fInitialCollisionSphereRadius;    // 27c
    NiPoint3 Origin;                        // 280
    uint8_t pad28c[0x2b0 - 0x28c];
};

// src: PC_PDB_2019 0x140fa7cd0
void ConeProjectile::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    Projectile::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveDataEndian(&eImpactResult, 4, 4, 0);
    apSaveGameBuffer->Write(fConeAngleTangent);
    apSaveGameBuffer->Write(fInitialCollisionSphereRadius);
    apSaveGameBuffer->Write(fEnvironmentTimer);
    apSaveGameBuffer->Write(Origin);
}
}   // namespace f4m_140fa7cd0

// @f4 0x140fa7e10
namespace f4m_140fa7e10 {
class ConeProjectileLoadBuffer;
void FUN_140d06e20(ConeProjectileLoadBuffer* buffer, void* data, uint32_t size, uint32_t elementSize);  // reads raw bytes

// src: RTTI (.?AVConeProjectile@@, a Projectile); fields from this function
struct ConeProjectileLoadView {
    uint8_t unk000[0x270];
    uint32_t unk270;      // 270
    uint32_t unk274;      // 274
    uint32_t unk278;      // 278
    uint32_t unk27C;      // 27C
    float unk280[3];      // 280 (three floats read as one 12-byte block of 4-byte elements)
};

void FUN_140fcdaa0(ConeProjectileLoadView* projectile, ConeProjectileLoadBuffer* buffer);  // the base projectile's load

// src: RTTI (slot 18 of ConeProjectile's vtable); the function's name is not known. Loads the base projectile, then
// four 4-byte fields (+0x270, +0x278, +0x27C, +0x274) and the 12-byte block at +0x280.
void FUN_140fa7e10(ConeProjectileLoadView* projectile, ConeProjectileLoadBuffer* buffer)
{
    FUN_140fcdaa0(projectile, buffer);
    FUN_140d06e20(buffer, &projectile->unk270, 4, 4);
    FUN_140d06e20(buffer, &projectile->unk278, 4, 4);
    FUN_140d06e20(buffer, &projectile->unk27C, 4, 4);
    FUN_140d06e20(buffer, &projectile->unk274, 4, 4);
    FUN_140d06e20(buffer, projectile->unk280, sizeof(projectile->unk280), 4);
}
}   // namespace f4m_140fa7e10

// @f4 0x140fa7eb0
namespace f4m_140fa7eb0 {
void FUN_140fcdf10();

void FUN_140fa7eb0(void)
{
    FUN_140fcdf10();
    return;
}
}   // namespace f4m_140fa7eb0

// @f4 0x140fa7ec0
namespace f4m_140fa7ec0 {
void FUN_140fcdf70();

void FUN_140fa7ec0(void)
{
    FUN_140fcdf70();
    return;
}
}   // namespace f4m_140fa7ec0

// @f4 0x140fa7ed0
namespace f4m_140fa7ed0 {
struct BGSLoadFormBuffer;

// Persisted projectile state that a load game restores.  src: PDB 1.10.155
struct Projectile {
    unsigned char m_base[0x270];
};

// The projectile-form data a cone projectile re-reads on revert.  src: PDB 1.10.155
struct BGSProjectileData {
    uint32_t iFlags;                // 0x00
    float fGravity;                 // 0x04
    float fSpeed;                   // 0x08
    float fRange;                   // 0x0C
    void* pLight;                   // 0x10
    void* pMuzzleFlashLight;        // 0x18
    float fExplosionProximity;      // 0x20
    float fExplosionTimer;          // 0x24
    void* pExplosionType;           // 0x28
    void* pActiveSoundLoop;         // 0x30
    float fMuzzleFlashDuration;     // 0x38
    float fFadeOutTime;             // 0x3C
    float fForce;                   // 0x40
    void* pCountdownSound;          // 0x48
    void* pDeactivateSound;         // 0x50
    void* pDefaultWeaponSource;     // 0x58
    float fConeSpread;              // 0x60
    float fCollisionRadius;         // 0x64
};

struct BGSProjectile {
    unsigned char m_base[0xC0];
    BGSProjectileData Data;         // 0xC0
};

// hknpBodyId list of the bodies the cone already touched.
struct CollisionArray : BSTArrayHeapAllocator, BSTArrayBase {
    // Frees the heap block and drops the element count.
    void Release()
    {
        if (data != nullptr) {
            Deallocate();
            size = 0;
        }
    }
};

// A live cone projectile.  src: PDB 1.10.155
struct ConeProjectile : Projectile {
    int32_t eImpactResult;                  // 0x270
    float fEnvironmentTimer;                // 0x274
    float fConeAngleTangent;                // 0x278
    float fInitialCollisionSphereRadius;    // 0x27C
    NiPoint3 Origin;                        // 0x280
    void* spCollisionShape;                 // 0x290
    CollisionArray Collisions;              // 0x298
};

extern float DAT_1437b2ad8;

void FUN_140fce030(Projectile* projectile, BGSLoadFormBuffer* apLoadGameBuffer);
BGSProjectile* FUN_140fce280(Projectile* projectile);
float FUN_142936e34(float angleInDegrees);

// ConeProjectile::Revert  // src: PDB 1.10.155
void FUN_140fa7ed0(ConeProjectile* this_, BGSLoadFormBuffer* apLoadGameBuffer)
{
    FUN_140fce030(this_, apLoadGameBuffer);

    this_->eImpactResult = 0;
    this_->fEnvironmentTimer = 0.0f;
    this_->fConeAngleTangent = 0.0f;
    this_->fInitialCollisionSphereRadius = 0.0f;

    this_->Collisions.Release();

    BGSProjectile* projectileBase = FUN_140fce280(this_);
    float coneAngleTangent = 0.0f;

    if (projectileBase->Data.fConeSpread > 0.0f)
        coneAngleTangent = FUN_142936e34(projectileBase->Data.fConeSpread * DAT_1437b2ad8);

    this_->fConeAngleTangent = coneAngleTangent;
    this_->fInitialCollisionSphereRadius = projectileBase->Data.fCollisionRadius;
}
}   // namespace f4m_140fa7ed0

// @f4 0x140fa7f70
namespace f4m_140fa7f70 {
class ConeProjectile;

bool FUN_140fa7f70(const ConeProjectile*)
{
    return false;
}
}   // namespace f4m_140fa7f70

// @f4 0x140fa7f80
namespace f4m_140fa7f80 {
// src: PC_PDB_2019 0x140fa7f80 (Game/AI/Combat/ConeProjectile.cpp)

// The thread's current memory context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

extern const float DAT_145ad6c58;   // fBS2HkScale

// src: Havok (hkVector4f)
class hkVector4f
{
public:
    float m_quad[4];
};

extern const hkVector4f DAT_143828470;   // the zero vector (sphere centre)

// src: Havok (hkReferencedObject: 16-bit reference count in the low half of the word at +8, memory size
// and flags in the high half; a size of 0 marks an object that is never freed)
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void deleteThisReferencedObject() const throw();   // slot 3

    __forceinline void removeReference() const
    {
        if (m_memSizeAndFlags != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_countAndSize;
                newValue = ((oldValue - 1) ^ oldValue) & 0xffff ^ oldValue;
            } while (_InterlockedCompareExchange(&m_countAndSize, newValue, oldValue) != oldValue);
            if ((short)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        mutable volatile long m_countAndSize;   // 08
        struct
        {
            short m_referenceCount;             // 08
            unsigned short m_memSizeAndFlags;   // 0a
        };
    };
};

// src: Havok (hknpShape / hknpSphereShape)
class hknpShape : public hkReferencedObject
{
};

class hknpSphereShape : public hknpShape
{
public:
    static hknpSphereShape* createSphereShape(const hkVector4f& center, float radius) throw();
};

// src: Havok (hkRefPtr<T>)
template <class T>
class hkRefPtr
{
public:
    __forceinline void setAndDontIncrementRefCount(T* e)
    {
        if (m_pntr && m_pntr != e)
            m_pntr->removeReference();
        m_pntr = e;
    }

    T* val() const { return m_pntr; }

    T* m_pntr;
};

// src: PC_PDB_2019 (ConeProjectile, reduced to the fields used here)
class ConeProjectile
{
public:
    virtual hknpShape* GetCollisionShape() throw();

    float GetInitialCollisionSphereRadius() const
    {
        return *reinterpret_cast<const float*>(reinterpret_cast<const char*>(this) + 0x27c);
    }

    hkRefPtr<hknpSphereShape>& CollisionShape()
    {
        return *reinterpret_cast<hkRefPtr<hknpSphereShape>*>(reinterpret_cast<char*>(this) + 0x290);
    }
};

hknpShape* ConeProjectile::GetCollisionShape() throw()
{
    MemoryContextScope memoryContext(0x37);
    if (!CollisionShape().val())
    {
        CollisionShape().setAndDontIncrementRefCount(
            hknpSphereShape::createSphereShape(DAT_143828470, DAT_145ad6c58 * GetInitialCollisionSphereRadius()));
    }
    return CollisionShape().val();
}
}   // namespace f4m_140fa7f80
