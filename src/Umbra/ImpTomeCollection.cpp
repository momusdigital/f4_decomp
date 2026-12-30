// Functions of Umbra/ImpTomeCollection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <new>
#include "NiExtraData.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <stdlib.h>
#include <stddef.h>
#include <intrin.h>

// @f4 0x1428a2ee0
namespace ns_Umbra_ImpTomeCollection_ctor_Allocator {
// The Umbra runtime tome generator's result object; the shared headers do not carry it yet.
namespace Umbra
{
class RuntimeTomeGenerator
{
public:
    class Result
    {
    public:
        Result();
    };
};
}

// A base whose leading member is its table pointer.

// The global tables the two parts of the object point at.
extern "C" char Umbra_UserCallbackAllocator_vftable;
extern "C" char Umbra_SingleBlockAllocator_vftable;

// Forwards to the allocator it was given.
class ForwardingAllocator
{
public:
    ForwardingAllocator(void* parent) : m_table(&Umbra_UserCallbackAllocator_vftable), m_parent(parent) {}
    ~ForwardingAllocator();

    void* m_table;    // +0x00
    void* m_parent;   // +0x08
};

// Hands out memory from one buffer.
class FixedBufferAllocator
{
public:
    FixedBufferAllocator() : m_table(&Umbra_SingleBlockAllocator_vftable), m_buffer(0), m_size(0), m_used(0) {}
    ~FixedBufferAllocator();

    void* m_table;    // +0x00
    void* m_buffer;   // +0x08
    void* m_size;     // +0x10
    uint8_t m_used;   // +0x18
};

class UmbraObject
{
public:
    UmbraObject(void* arg);

    ForwardingAllocator m_first;     // +0x00
    FixedBufferAllocator m_second;   // +0x10
    uint8_t m_30;         // 0x30
    uint8_t m_unused31[7];
    Umbra::RuntimeTomeGenerator::Result m_result;   // 0x38
};

// src: PC_PDB_2019 0x1428a2ee0
UmbraObject::UmbraObject(void* arg)
    : m_first(arg),
      m_second(),
      m_30(0),
      m_result()
{
}
}   // namespace ns_Umbra_ImpTomeCollection_ctor_Allocator

// @f4 0x1428a2f40
namespace ns_Umbra_ImpTomeCollection_ctor_uint64 {
extern const void* const Umbra_Allocator_vftable[];
extern const void* const Umbra_UserCallbackAllocator_vftable[];
extern const void* const Umbra_SingleBlockAllocator_vftable[];

namespace Umbra
{
class Allocator;

class AllocatorBase
{
public:
    AllocatorBase(const void* const* vtable) : m_vtable(vtable)
    {
    }

    ~AllocatorBase()
    {
        m_vtable = Umbra_Allocator_vftable;
    }

    const void* const* m_vtable;
};

class ForwardingAllocator : public AllocatorBase
{
public:
    ForwardingAllocator(Allocator* parent) : AllocatorBase(Umbra_UserCallbackAllocator_vftable), m_parent(parent)
    {
    }

    Allocator* m_parent;
};

class FixedBufferAllocator : public AllocatorBase
{
public:
    FixedBufferAllocator(void* buffer, size_t size) : AllocatorBase(Umbra_SingleBlockAllocator_vftable), m_buffer(buffer), m_size(size), m_initialized(false)
    {
    }

    void* m_buffer;
    size_t m_size;
    bool m_initialized;
};

class RuntimeTomeGenerator
{
public:
    class Result
    {
    public:
        Result();
        ~Result()
        {
            clear(this, false);
        }

        static void clear(Result* result, bool keepTome);

        void* m_data[4];
    };
};

class ImpTomeCollection
{
public:
    ImpTomeCollection(void* buffer, size_t size);

private:
    ForwardingAllocator m_allocator;
    FixedBufferAllocator m_bufferAllocator;
    bool m_ownsResult;
    RuntimeTomeGenerator::Result m_result;
};

// src: PDB 1.10.155 0x1428a2f40 (Umbra::ImpTomeCollection::ImpTomeCollection(void*, size_t))
ImpTomeCollection::ImpTomeCollection(void* buffer, size_t size)
    : m_allocator(0), m_bufferAllocator(buffer, size), m_ownsResult(false)
{
}
}
}   // namespace ns_Umbra_ImpTomeCollection_ctor_uint64

// @f4 0x1428a3120
namespace ns_Umbra_ImpTomeCollection_dtor {
extern const void* const Umbra_Allocator_vftable[];

namespace Umbra
{

class AllocatorBase
{
public:
    ~AllocatorBase()
    {
        m_vtable = Umbra_Allocator_vftable;
    }

    const void* const* m_vtable;
};

class ForwardingAllocator : public AllocatorBase
{
public:
    void* m_parent;
};

class FixedBufferAllocator : public AllocatorBase
{
public:
    void* m_buffer;
    size_t m_size;
};

class RuntimeTomeGenerator
{
public:
    class Result
    {
    public:
        ~Result()
        {
            Umbra_RuntimeTomeGenerator_Result_clear(this, false);
        }

        static void Umbra_RuntimeTomeGenerator_Result_clear(Result* result, bool keepTome);

        void* m_data[4];
    };
};

class ImpTomeCollection
{
public:
    ~ImpTomeCollection();

private:
    ForwardingAllocator m_allocator;
    FixedBufferAllocator m_bufferAllocator;
    bool m_initialized;
    unsigned char m_pad29[7];
    bool m_ownsResult;
    RuntimeTomeGenerator::Result m_result;
};

// src: PDB 1.10.155 0x1428a3120 (Umbra::ImpTomeCollection::~ImpTomeCollection)
ImpTomeCollection::~ImpTomeCollection()
{
    RuntimeTomeGenerator::Result::Umbra_RuntimeTomeGenerator_Result_clear(&m_result, m_ownsResult);
    m_ownsResult = false;
}
}
}   // namespace ns_Umbra_ImpTomeCollection_dtor

// @f4 0x1428a3780
namespace ns_Umbra_ImpTomeCollection_clear {
struct Umbra_ImpTomeCollection_clear_List
{
    uint8_t data[8];
};

void Umbra_RuntimeTomeGenerator_Result_clear(Umbra_ImpTomeCollection_clear_List* list, uint8_t value);

// Reasoned: flushes the pending value (0x30) into the list (0x38) and clears it.
struct Umbra_ImpTomeCollection_clear_Object
{
    void Umbra_ImpTomeCollection_clear();

    uint8_t            unk00[0x30];
    uint8_t            pending; // 0x30
    uint8_t            unk31[7];
    Umbra_ImpTomeCollection_clear_List list;    // 0x38
};

void Umbra_ImpTomeCollection_clear_Object::Umbra_ImpTomeCollection_clear()
{
    Umbra_RuntimeTomeGenerator_Result_clear(&list, pending);
    pending = 0;
}
}   // namespace ns_Umbra_ImpTomeCollection_clear

// @f4 0x1428a4d80
struct Object {
    char pad00[0x40];
    char* base;       // 40
    char pad48[4];
    uint32_t offset;  // 4C
};

// Address of 32-byte row index past the object's offset.
char* Umbra_ImpTomeCollection_getTomeContext(Object* object, uint32_t index)
{
    return object->base + (object->offset + (index << 5));
}

// @f4 0x1428f6200
namespace ns_Umbra_ImpTomeCollection_build {
namespace Umbra {

class Allocator {
  public:
    virtual ~Allocator() {}
    virtual void *allocate(size_t size, const char *info) = 0;
    virtual void deallocate(void *ptr) = 0;
};

class OutOfMemoryException {};

struct Vector3 {
    float x, y, z;
    Vector3() {}
    Vector3(const Vector3 &v) : x(v.x), y(v.y), z(v.z) {}
};

struct AABB {
    Vector3 mn;
    Vector3 mx;
    __forceinline bool isOK() const { return mn.x <= mx.x && mn.y <= mx.y && mn.z <= mx.z; }
    __forceinline bool contains(const AABB &o) const {
        return o.mn.x >= mn.x && mx.x >= o.mx.x && o.mn.y >= mn.y && mx.y >= o.mx.y && o.mn.z >= mn.z &&
               mx.z >= o.mx.z;
    }
};

class TomeCollection {
  public:
    enum ErrorCode { Success = 0, OutOfMemory = 1, InvalidParam = 2, CorruptTome = 4 };
};

struct ImpTome {
    unsigned char pad_00[0x14];
    AABB aabb; // 0x14
};

struct CollectionData {
    Allocator *allocator; // 0x38 in the collection
    const void *data;     // 0x40
    unsigned indexOffset, objectOffset;
    int tomeCount;
};

struct TomeCollectionContext {
    void *owner;    // 0x10
    void *id;       // 0x18
    void *buffer;   // 0x20
    void *reserved; // 0x28
};

// The adapter forwards allocation requests to the caller.
extern const void *const Umbra_UserCallbackAllocator_vftable[];
class __declspec(novtable) UserAllocator : public Allocator {
  public:
    Allocator *m_user;
    UserAllocator(Allocator *user) {
        *reinterpret_cast<const void *const **>(this) = Umbra_UserCallbackAllocator_vftable;
        m_user = user;
    }
    void *allocate(size_t size, const char *info);
    void deallocate(void *ptr);
};

// Only the constructor has this address. The other methods have separate bindings.
class CollectionBuilder_Umbra_RuntimeTomeGenerator_ctor {
  public:
    CollectionBuilder_Umbra_RuntimeTomeGenerator_ctor(Allocator *allocator, void *context, void *scratch, const ImpTome **tomes,
                                    int numTomes, const AABB &bounds);
};
typedef CollectionBuilder_Umbra_RuntimeTomeGenerator_ctor CollectionBuilder;
extern TomeCollection::ErrorCode Umbra_RuntimeTomeGenerator_buildTome(CollectionBuilder *self, CollectionData *out,
                                               const CollectionData *prev,
                                               void *buffer); // CollectionBuilder::build
extern void Umbra_RuntimeTomeGenerator_dtor(CollectionBuilder *self);           // CollectionBuilder::~CollectionBuilder
extern void Umbra_RuntimeTomeGenerator_Result_clear(CollectionData *data, bool owns);
extern int Umbra_Tome_getStatus(const ImpTome *tome);

class ImpTomeCollection : public Allocator {
  public:
    Allocator *m_allocator;          // 0x08
    TomeCollectionContext m_context; // 0x10
    bool m_ownsData;                 // 0x30
    CollectionData m_collection;     // 0x38

    void clear() {
        Umbra_RuntimeTomeGenerator_Result_clear(&m_collection, m_ownsData);
        m_ownsData = false;
    }
    TomeCollection::ErrorCode build(const ImpTome **tomes, int numTomes, const AABB &aabb,
                                    Allocator *allocator, const ImpTomeCollection *previous);
};

// src: Inferred from the collection data and the deserialization routine.
TomeCollection::ErrorCode ImpTomeCollection::build(const ImpTome **tomes, int numTomes, const AABB &aabb,
                                                   Allocator *allocator, const ImpTomeCollection *previous) {
    CollectionBuilder *builder = NULL;
    UserAllocator userAllocator(allocator);
    if (!allocator) {
        if (!m_allocator)
            return TomeCollection::InvalidParam;
        allocator = this;
    } else {
        allocator = &userAllocator;
    }
    try {
        clear();
        if (numTomes <= 0)
            return TomeCollection::Success;
        if (numTomes == 1) {
            if (!tomes[0])
                return TomeCollection::InvalidParam;
            int status = Umbra_Tome_getStatus(tomes[0]);
            if (status == 2)
                return TomeCollection::CorruptTome;
            if (status != 0)
                return TomeCollection::InvalidParam;
            AABB tomeBounds = tomes[0]->aabb;
            if (!aabb.isOK() || tomeBounds.contains(aabb)) {
                m_collection.data = tomes[0];
                return TomeCollection::Success;
            }
        }
        const CollectionData *prevCollection = NULL;
        if (previous && previous->m_collection.data && previous->m_ownsData)
            prevCollection = &previous->m_collection;
        m_ownsData = true;
        void *ctx = this;
        if (m_context.buffer) {
            ctx = &m_context;
            if (previous) {
                void *priorID = previous->m_context.id;
                if (priorID == m_context.id)
                    return TomeCollection::InvalidParam;
            }
        }
        void *mem = allocator->allocate(0x270, NULL);
        builder = mem ? new (mem) CollectionBuilder(allocator, ctx, NULL, tomes, numTomes, aabb) : NULL;
        if (!builder)
            return TomeCollection::OutOfMemory;
        TomeCollection::ErrorCode err =
            Umbra_RuntimeTomeGenerator_buildTome(builder, &m_collection, prevCollection, m_context.buffer);
        Umbra_RuntimeTomeGenerator_dtor(builder);
        allocator->deallocate(builder);
        return err;
    } catch (const OutOfMemoryException &) {
        if (builder) {
            Umbra_RuntimeTomeGenerator_dtor(builder);
            allocator->deallocate(builder);
        }
        return TomeCollection::OutOfMemory;
    }
}

} // namespace Umbra
}   // namespace ns_Umbra_ImpTomeCollection_build
