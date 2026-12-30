// Functions of bshavok/bhkNPCollisionObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include <string.h>
#include <atomic>
#include <xmmintrin.h>
#include "shared/BSTScatterTableHeapAllocator.h"
#include "NiAVObject.h"
#include "shared/NiTFlags.h"
#include "NiPointer.h"
#include "NiExtraData.h"
#include "types/NiCollisionObject.h"
#include "types/bhkNPCollisionObjectBase.h"
#include "types/hknpPhysicsSystemData.h"
#include "types/hknpPhysicsSystem.h"
#include "types/bhkPhysicsSystem.h"
#include "enums/BSContainer.h"

// @f4 0x141d810a0  bshavok/bhkNPCollisionObject.cpp:1173
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalQwordAt20Offset18(const uint64_t* const* fields) {
    const uint64_t* values = fields[4];
    if (values && values[3]) {
        return true;
    }
    return false;
}

// @f4 0x141d810c0  bshavok/bhkNPCollisionObject.cpp:620
namespace ns_bhkNPCollisionObject_GetAabb {
extern "C" void* bhkPhysicsSystem_getWorld(void* object);
extern "C" int32_t* bhkPhysicsSystem_GetBodyId(void* object, int32_t* value, uint32_t index);
extern "C" void hknpWorld_getBodyAabb(void* object, int32_t value, void* argument);

// The object holding the lookup table.  src: reasoned name
class bhkPhysicsSystem;
struct bhkNPCollisionObject
{
    uint8_t m_auGap00[0x20];
    bhkPhysicsSystem* spSystem;    // 0x20
    uint32_t uiSystemBodyIdx; // 0x28
    bool GetAabb(void* argument);
};

// src: reasoned name — looks the value up and applies it.
bool bhkNPCollisionObject::GetAabb(void* arAabbOut)
{
    if (bhkPhysicsSystem_getWorld(spSystem))
    {
        int32_t value;
        int32_t* result;
        if (spSystem)
        {
            result = bhkPhysicsSystem_GetBodyId(spSystem, &value, uiSystemBodyIdx);
        }
        else
        {
            value = 0x7fffffff;
            result = &value;
        }

        int32_t applied = *result;
        hknpWorld_getBodyAabb(bhkPhysicsSystem_getWorld(spSystem), applied, arAabbOut);
        return true;
    }

    return false;
}
}   // namespace ns_bhkNPCollisionObject_GetAabb

// @f4 0x141d81150  bshavok/bhkNPCollisionObject.cpp:56
namespace ns_bhkNPCollisionObject_ResetSim {
struct Empty
{
};

struct NiAVObject
{
    void bhkNPCollisionObject_ResetSim(void* unused);
    void BSVisit_TraverseScenegraphNPCollision_lambda_b43810d0(const Empty& val);
};

void NiAVObject::bhkNPCollisionObject_ResetSim(void* unused)
{
    BSVisit_TraverseScenegraphNPCollision_lambda_b43810d0(Empty());
}
}   // namespace ns_bhkNPCollisionObject_ResetSim

// @f4 0x141d817b0  bshavok/bhkNPCollisionObject.cpp:991
struct Owner {
    uint8_t pad[1];
};

struct bhkNPCollisionObject {
    void* unused0;
    void* unused1;
    NiAVObject* m_pkSceneObject;
    void* unused3;
    bhkPhysicsSystem* spSystem;
    uint32_t uiSystemBodyIdx;
    bool RemoveProperty(uint16_t flags);
};

uint32_t* bhkPhysicsSystem_GetBodyId(void* table, uint32_t* out, uint32_t key);
void* bhkPhysicsSystem_accessWorld(void* table);
void hknpBSWorld_clearBodyProperty(void* target, uint32_t value, uint32_t flags);

bool bhkNPCollisionObject::RemoveProperty(uint16_t flags)
{
    uint32_t tmp;
    uint32_t* result;
    if (spSystem) {
        result = bhkPhysicsSystem_GetBodyId(spSystem, &tmp, uiSystemBodyIdx);
    } else {
        tmp = 0x7fffffff;
        result = &tmp;
    }
    uint32_t value = *result;
    if (value != 0x7fffffff) {
        void* target = bhkPhysicsSystem_accessWorld(spSystem);
        hknpBSWorld_clearBodyProperty(target, value, flags);
        return true;
    }
    return false;
}

// @f4 0x141d81840  bshavok/bhkNPCollisionObject.cpp:1178
namespace ns_bhkNPCollisionObject_ReleaseSystemInstance {


class bhkPhysicsSystem : public NiObject {
public:
    bool HasInstance() const { return instance != 0; }
    bool ReleaseInstance();

private:
    hknpPhysicsSystemData* systemData;
    hknpPhysicsSystem* instance;
};

struct ClearBodyCollisionObject {};
extern "C" void bhkPhysicsSystem_ForEachBody_lambda_d0384080(bhkPhysicsSystem& system, const ClearBodyCollisionObject& clear);

class bhkNPCollisionObject : public bhkNPCollisionObjectBase {
public:
    void ReleaseSystemInstance();

private:
    NiPointer<bhkPhysicsSystem> system;
};

// src: local symbol registry
void bhkNPCollisionObject::ReleaseSystemInstance()
{
    if (system && system->HasInstance()) {
        {
            const ClearBodyCollisionObject clear;
            bhkPhysicsSystem_ForEachBody_lambda_d0384080(*system, clear);
        }
        system->ReleaseInstance();
    }
}
}   // namespace ns_bhkNPCollisionObject_ReleaseSystemInstance

// @f4 0x141d81880  bshavok/bhkNPCollisionObject.cpp:1193
namespace ns_bhkNPCollisionObject_LockMotionImpl {
// src: RTTI - bhkNPCollisionObject vtable slot 44 (LockMotionImpl)
// Tail-call the base implementation with motion type 2.
struct bhkNPCollisionObject {
    void bhkNPCollisionObject_SetMotionType(int motionType);
};

void bhkNPCollisionObject_LockMotionImpl(bhkNPCollisionObject* self)
{
    self->bhkNPCollisionObject_SetMotionType(2);
}
}   // namespace ns_bhkNPCollisionObject_LockMotionImpl

// @f4 0x141d81890  bshavok/bhkNPCollisionObject.cpp:1081
namespace ns_bhkNPCollisionObjectUnlinked_LinkExtraData_dtor {


class NiCollisionObject : public NiObject
{
public:
    void SetSceneObject(NiAVObject* object) { m_pkSceneObject = object; }

private:
    NiAVObject* m_pkSceneObject;
};


struct BSTSetKeyValuePolicy
{
    template <class Key, class Value>
    struct Storage
    {
        Key key;
    };
};

template <class Key, class Value, class KeyValuePolicy>
struct BSTScatterTableEntry : KeyValuePolicy::template Storage<Key, Value>
{
    BSTScatterTableEntry* next;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, class KeyValuePolicy, class HashPolicy, class Allocator, unsigned Alignment>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef BSTScatterTableEntry<Key, Value, KeyValuePolicy> EntryType;
    typedef HashPolicy HashPolicyType;
    typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableKernel : private Traits, private Traits::HashPolicyType
{
protected:
    unsigned capacity;
    unsigned freeCount;
    unsigned lastFree;
    typename Traits::EntryType* chainEnd;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, private Traits::AllocatorType
{
    typedef typename Traits::EntryType Entry;
    Entry* entries;

public:
    class iterator
    {
        Entry* current;
        Entry* limit;

        friend class BSTScatterTableBase<Traits>;

        explicit iterator(Entry* end) : current(end), limit(end) {}

    public:
        iterator() : current(0), limit(0) {}

        iterator& operator++()
        {
            do
            {
                ++current;
            } while (current < limit && !current->next);
            return *this;
        }

        bool operator!=(const iterator& other) const { return current != other.current; }
        const typename Traits::KeyType& operator*() const { return current->key; }
    };

private:
    static bool IsEmptySlot(const Entry* entry, const Entry* limit)
    {
        return entry < limit ? entry->next == 0 : false;
    }

    static Entry* FindOccupied(Entry* entry, const Entry* limit)
    {
        while (IsEmptySlot(entry, limit))
            ++entry;
        return entry;
    }

public:
    iterator begin() const
    {
        iterator first;
        if (entries)
        {
            first.limit = entries + this->capacity;
            first.current = FindOccupied(entries, first.limit);
        }
        return first;
    }

    iterator end() const
    {
        Entry* last = entries ? entries + this->capacity : 0;
        return iterator(last);
    }

protected:
    ~BSTScatterTableBase() throw(); // Q14: This cleanup does not propagate exceptions.
};

template <class Key, template <class> class HashPolicy>
struct BSTSetTraits
{
    typedef BSTScatterTableEntry<Key, Key, BSTSetKeyValuePolicy> Entry;
    typedef BSTScatterTableTraits<Key, Key, BSTSetKeyValuePolicy, HashPolicy<Key>,
                                  BSTScatterTableHeapAllocator<Entry>, 8> TableTraits;
};

template <class Traits>
class BSTSetBase : private Traits, public BSTScatterTableBase<typename Traits::TableTraits>
{
};

template <class Key, template <class> class HashPolicy>
class BSTSet : public BSTSetBase<BSTSetTraits<Key, HashPolicy> >
{
};

// src: PC_PDB_2019 0x141d81890
class bhkNPCollisionObjectUnlinked : public NiCollisionObject
{
public:
    class LinkExtraData : public NiExtraData
    {
        BSTSet<NiPointer<bhkNPCollisionObjectUnlinked>, BSTScatterTableDefaultHashPolicy> LinkedCollisionObjSet;

    public:
        virtual ~LinkExtraData();
    };
};

static_assert(sizeof(bhkNPCollisionObjectUnlinked::LinkExtraData) == 72, "LinkExtraData layout");

// src: PC_PDB_2019 0x141d81890
bhkNPCollisionObjectUnlinked::LinkExtraData::~LinkExtraData()
{
    auto linkedObject = LinkedCollisionObjSet.begin();
    const auto end = LinkedCollisionObjSet.end();
    for (; linkedObject != end; ++linkedObject)
        (*linkedObject)->SetSceneObject(0);
}
}   // namespace ns_bhkNPCollisionObjectUnlinked_LinkExtraData_dtor

// @f4 0x141d81930  bshavok/bhkNPCollisionObject.cpp:1094
namespace ns_bhkNPCollisionObjectUnlinked_ctor_uint {



// src: PC_PDB_2019 (NiCollisionObject::NiCollisionObject is protected)
class NiCollisionObject : public NiObject
{
protected:
    NiCollisionObject();

public:
    virtual ~NiCollisionObject();

    NiAVObject* m_pkSceneObject;  // 10
};

// src: PC_PDB_2019 (bhkPhysicsSystem layout)

// A 16-bit flag set.
struct Flags16
{
    Flags16() : value(0) {}

    void Set(uint16_t flag) { value |= flag; }
    void Clear(uint16_t flag) { value &= ~flag; }

    uint16_t value;
};

// src: RTTI (bhkNPCollisionObjectBase)
class bhkNPCollisionObjectBase : public NiCollisionObject
{
public:
    enum
    {
        kFlag_Linked = 0x40,
        kFlag_Unlinked = 0x80
    };

    bhkNPCollisionObjectBase() {}
    virtual ~bhkNPCollisionObjectBase();

    Flags16 usFlags;  // 18
};

// src: RTTI (bhkNPCollisionObject vtable)
class bhkNPCollisionObject : public bhkNPCollisionObjectBase
{
public:
    bhkNPCollisionObject(bhkPhysicsSystem* apSystem, uint32_t auiSystemBodyIdx, bool abLinked) :
        spSystem(apSystem),
        uiSystemBodyIdx(auiSystemBodyIdx)
    {
        if (abLinked)
        {
            usFlags.Set(kFlag_Linked);
            usFlags.Clear(kFlag_Unlinked);
        }
        else
        {
            usFlags.Clear(kFlag_Linked);
            usFlags.Set(kFlag_Unlinked);
        }
    }
    virtual ~bhkNPCollisionObject();

    NiPointer<bhkPhysicsSystem> spSystem;  // 20
    uint32_t uiSystemBodyIdx;             // 28
};

// src: PC_PDB_2019 0x141d81930
class bhkNPCollisionObjectUnlinked : public bhkNPCollisionObject
{
public:
    bhkNPCollisionObjectUnlinked(unsigned int auiSystemBodyIdx, bhkPhysicsSystem& arSystem);
    virtual ~bhkNPCollisionObjectUnlinked();
};

bhkNPCollisionObjectUnlinked::bhkNPCollisionObjectUnlinked(unsigned int auiSystemBodyIdx, bhkPhysicsSystem& arSystem) :
    bhkNPCollisionObject(&arSystem, auiSystemBodyIdx, false)
{
}
}   // namespace ns_bhkNPCollisionObjectUnlinked_ctor_uint

// @f4 0x141d819b0  bshavok/bhkNPCollisionObject.cpp:1101
namespace ns_bhkNPCollisionObjectUnlinked_SetSceneGraphObject {
extern void BSFixedString_ctor_char(BSFixedString*, const char*);
extern void BSFixedString_dtor(BSFixedString*);
extern const char str_ColObjLink[];
class NiExtraData : public NiRefObject {
public:
    BSFixedString name;
    unsigned char extraState[8];
};
class NiObjectNET {
public:
    NiExtraData* GetExtraData(const BSFixedString& key) const;
    bool AddExtraData(const BSFixedString& key, NiExtraData* extra);
    bool RemoveExtraData(const BSFixedString& key);
};
class NiAVObject : public NiObjectNET {};
class bhkNPCollisionObject : public NiRefObject {
protected:
    NiAVObject* m_pkSceneObject;
};
class bhkNPCollisionObjectUnlinked;
struct Entry {
    bhkNPCollisionObjectUnlinked* object;
    Entry* next;
    Entry(bhkNPCollisionObjectUnlinked* value, Entry* successor);
};
struct CollisionSet {
    unsigned flags, capacity, freeCount, freeOffset;
    Entry* sentinel;
    unsigned long long allocatorState;
    Entry* entries;
    Entry* GetNewEntry(Entry* table, unsigned mask) {
        unsigned count = freeCount;
        if (!count) return 0;
        Entry* entry = 0;
        do {
            freeOffset = (freeOffset - 1) & mask;
            Entry* probe = &table[freeOffset];
            if (!probe->next) entry = probe;
        } while (!entry);
        freeCount = count - 1;
        return entry;
    }
};
class bhkNPCollisionObjectUnlinked : public bhkNPCollisionObject {
public:
    class LinkExtraData : public NiExtraData {
    public:
        LinkExtraData() throw(); // Q14: construction has no exception cleanup here.
        CollisionSet links;
    };
    virtual void SetSceneGraphObject(NiAVObject* pkSceneObject);
};
inline Entry::Entry(bhkNPCollisionObjectUnlinked* value, Entry* successor) : object(value) {
    if (object)
        object->IncRefCount();
    object = value;
    next = successor;
}
extern bool BSTScatterTableKernel_ConditionalRemoveAt_bhkNPCollisionObjectUnlinked(CollisionSet*, Entry*, unsigned, bhkNPCollisionObjectUnlinked* const&, void*);
extern void BSTScatterTableBase_Rehash_bhkNPCollisionObjectUnlinked(CollisionSet*);
namespace BSCRC32 { void GenerateCRC(unsigned&, unsigned __int64, unsigned); }

// src: PC_PDB_2019 0x141d819b0
void bhkNPCollisionObjectUnlinked::SetSceneGraphObject(NiAVObject* pkSceneObject) {
    if (m_pkSceneObject == pkSceneObject)
        return;
    BSFixedString key;
    BSFixedString_ctor_char(&key, str_ColObjLink);
    if (m_pkSceneObject) {
        LinkExtraData* old = static_cast<LinkExtraData*>(m_pkSceneObject->GetExtraData(key));
        if (old) {
            bhkNPCollisionObjectUnlinked* object = this;
            IncRefCount();
            CollisionSet& previous = old->links;
            unsigned hash;
            BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(this), 0);
            struct AlwaysMatchFunctor {} match;
            BSTScatterTableKernel_ConditionalRemoveAt_bhkNPCollisionObjectUnlinked(&previous, previous.entries, hash, object, &match);
            DecRefCount();
            if (previous.capacity - previous.freeCount == 0)
                m_pkSceneObject->RemoveExtraData(key);
        }
    }
    m_pkSceneObject = pkSceneObject;
    if (pkSceneObject) {
        LinkExtraData* extra = static_cast<LinkExtraData*>(pkSceneObject->GetExtraData(key));
        if (!extra) {
            extra = new (MemoryManager::Instance().Allocate(sizeof(LinkExtraData), 0, false)) LinkExtraData;
            m_pkSceneObject->AddExtraData(key, extra);
        }
        IncRefCount();
        unsigned crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<unsigned __int64>(this), 0);
        const unsigned hash = crc;
        CollisionSet& set = extra->links;
        for (;;) {
            Entry* table = set.entries;
            if (table) {
                const unsigned mask = set.capacity - 1;
                Entry* slot = table + (hash & mask);
                if (!slot->next) {
                    Entry* next = set.sentinel;
                    new (slot) Entry(this, next);
                    --set.freeCount;
                    break;
                }
                Entry* current = slot;
                do {
                    if (current->object == this)
                        goto inserted;
                    current = current->next;
                } while (current != set.sentinel);
                Entry* freeEntry = set.GetNewEntry(table, set.capacity - 1);
                if (freeEntry) {
                    unsigned occupiedHash;
                    BSCRC32::GenerateCRC(occupiedHash, reinterpret_cast<unsigned __int64>(slot->object), 0);
                    Entry* parent = table + (occupiedHash & (set.capacity - 1));
                    if (slot == parent) {
                        Entry* next = slot->next;
                        new (freeEntry) Entry(this, next);
                        slot->next = freeEntry;
                    } else {
                        while (parent->next != slot)
                            parent = parent->next;
                        memcpy_s(freeEntry, sizeof(Entry), slot, sizeof(Entry));
                        parent->next = freeEntry;
                        Entry* next = set.sentinel;
                        new (slot) Entry(this, next);
                    }
                    break;
                }
            }
            BSTScatterTableBase_Rehash_bhkNPCollisionObjectUnlinked(&set);
        }
inserted:
        DecRefCount();
    }
    BSFixedString_dtor(&key);
}
}   // namespace ns_bhkNPCollisionObjectUnlinked_SetSceneGraphObject

// @f4 0x141d81c90  bshavok/bhkNPCollisionObject.cpp:1274
namespace ns_bhkNPCollisionProxyObject_ctor {
extern "C" void NiCollisionObject_ctor(void* object);  // NiCollisionObject::NiCollisionObject
extern "C" {
extern const unsigned char bhkNPCollisionProxyObject_vftable[];   // bhkNPCollisionProxyObject vftable
}

struct hkVector4 {
    __m128 quad;
};

struct NiTransform {
    hkVector4 rotate[3];
    hkVector4 translate;
};

struct bhkNPCollisionObject {
    const void* vftable;
    volatile long refCount;
};

struct bhkNPCollisionProxyObject {
    const void* vftable;
    char pad08[0x10];
    unsigned short m_uFlags;
    char pad1A[6];
    bhkNPCollisionObject* spCollisionObject;
    NiTransform OffsetTransf;
};

// bhkNPCollisionProxyObject::bhkNPCollisionProxyObject  // src: PC_PDB_2019 0x141d81c90
bhkNPCollisionProxyObject* bhkNPCollisionProxyObject_ctor(bhkNPCollisionProxyObject* self, bhkNPCollisionObject* arColObject, const NiTransform& arOffset)
{
    NiCollisionObject_ctor(self);
    self->m_uFlags = 0;
    self->vftable = bhkNPCollisionProxyObject_vftable;
    // Keep the reference assignment after the vftable store.
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->spCollisionObject = arColObject;
    if (arColObject != nullptr)
        _InterlockedIncrement(&arColObject->refCount);

    // Three rotation rows, the unit scale, then the translation (including its
    // trailing scale word, which the source copies from the offset transform).
    const float* src = (const float*)&arOffset;
    float* dst = (float*)&self->OffsetTransf;
    _mm_store_ps(dst + 0, _mm_load_ps(src + 0));
    _mm_store_ps(dst + 4, _mm_load_ps(src + 4));
    _mm_store_ps(dst + 8, _mm_load_ps(src + 8));
    ((float*)&self->OffsetTransf.translate)[3] = 1.0f;
    _mm_store_ps(dst + 12, _mm_load_ps(src + 12));
    return self;
}
}   // namespace ns_bhkNPCollisionProxyObject_ctor

// @f4 0x141d81eb0  bshavok/bhkNPCollisionObject.cpp:1306
namespace ns_bhkNPCollisionProxyObject_LockMotionImpl {
class hknpBSWorld;
struct PhysicsEntity;
struct CollisionFilter;

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks; // set while this thread may skip world locking

void hknpBSWorld_markForWrite(const hknpBSWorld* world);
void hknpBSWorld_unmarkForWrite(const hknpBSWorld* world);
void hknpBSWorld_unmarkForRead(const hknpBSWorld* world);

// Holds the entity's world locked for writing while it is in use.
struct WorldLock
{
    const hknpBSWorld* world;
    int32_t mode;

    void Enter(const hknpBSWorld* entityWorld)
    {
        world = entityWorld;
        mode = 1;
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            if (world) hknpBSWorld_markForWrite(world);
        } else { world = 0; mode = 2; }
    }

    void Leave()
    {
        if (world)
        {
            if (mode == 0)
            {
                hknpBSWorld_unmarkForRead(world);
            }
            else
            {
                hknpBSWorld_unmarkForWrite(world);
            }
        }
    }
};

class bhkPhysicsSystem { public: const hknpBSWorld* getWorld() const; };
class bhkNPCollisionObject {
public:
    struct Methods { void* baseMethods[44]; void (*lockMotion)(bhkNPCollisionObject*); };
    Methods* methods;
    char objectState[0x18];
    bhkPhysicsSystem* system;
    const hknpBSWorld* world() const { return system ? system->getWorld() : 0; }
};
class bhkNPCollisionProxyObject {
    char proxyState[0x20-sizeof(void*)];
    bhkNPCollisionObject* spCollisionObject;
public:
    virtual void LockMotionImpl();
};
// src: PC_PDB_2019 0x141d81eb0
void bhkNPCollisionProxyObject::LockMotionImpl() {
    WorldLock lock;
    lock.Enter(spCollisionObject->world());
    spCollisionObject->methods->lockMotion(spCollisionObject);
    lock.Leave();
}
}   // namespace ns_bhkNPCollisionProxyObject_LockMotionImpl

// @f4 0x141d81f90  bshavok/bhkNPCollisionObject.cpp:141
// Same code as 0x14019c020 (matched). Original name unknown.
void bhkNPCollisionObject_CreateObject();

void CreateNS_bhkNPCollisionObject_Create(void)
{
    bhkNPCollisionObject_CreateObject();
    return;
}

// @f4 0x141d81ff0  bshavok/bhkNPCollisionObject.cpp:1181
namespace ns_bhkNPCollisionObject_lambda_d0384080_operator_call {
struct PhysicsWorld;
struct bhkPhysicsSystem
{
    uint8_t referenceState[0x18];
    PhysicsWorld* spSystemInstance;
};

struct bhkNPCollisionObject
{
    uint8_t handleState[0x20];
    bhkPhysicsSystem* spSystem;
    uint32_t uiSystemBodyIdx;
};

struct hknpBody
{
    uint8_t simulationState[0x88];
    uint64_t m_userData;
};

struct BodyVisitor;
const hknpBody* bhkNPCollisionObject_GetBody(const bhkNPCollisionObject* handle);
hknpBody* bhkNPCollisionObject_AccessBody(bhkNPCollisionObject* handle);

uint32_t bhkNPCollisionObject_lambda_d0384080_operator_call(BodyVisitor* visitor, bhkNPCollisionObject* arColObj)
{
    if (arColObj->spSystem && arColObj->spSystem->spSystemInstance && bhkNPCollisionObject_GetBody(arColObj))
        bhkNPCollisionObject_AccessBody(arColObj)->m_userData = 0;
    return BSContainer::Continue;
}
}   // namespace ns_bhkNPCollisionObject_lambda_d0384080_operator_call
