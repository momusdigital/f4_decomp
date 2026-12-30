// Functions of Umbra/Query in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>
#include <float.h>
#include <new>
#include <stdint.h>
#include <emmintrin.h>
#include <cstdint>
#include <math.h>
#include <cmath>
#include "NiPoint3.h"

// @f4 0x1428a8120
namespace ns_Umbra_Query_ctor {
namespace Umbra
{
class QueryState
{
 private:
    __m128 m_data[0xe];
};

class Query
{
 public:
    Query(const Query& other);

 private:
    unsigned char m_mem[0x19000];
};

// src: PDB 1.10.155 0x1428a8120 (Umbra::Query::Query(const Query&))
Query::Query(const Query& other)
{
    const QueryState* source = !&other ? 0 : (const QueryState*)(((uintptr_t)&other + 7) & ~(uintptr_t)7);
    QueryState* state = this ? (QueryState*)(((uintptr_t)this + 7) & ~(uintptr_t)7) : 0;
    memcpy(state, source, sizeof(QueryState));
}
}
}   // namespace ns_Umbra_Query_ctor

// @f4 0x1428a8200
namespace ns_Umbra_Query_ctor_Tome {
namespace Umbra_QueryState_ctor
{
struct Arena
{
    Arena(uintptr_t payloadStart, size_t payloadSize);
    static void* operator new(size_t, void* storage) { return storage; }
    // Placement construction does not own the caller's storage.
    static void operator delete(void*, void*) {}
};
}

void Umbra_QueryState_setQueryData(Umbra_QueryState_ctor::Arena* arena, void* context, uint64_t options);

void* Umbra_Query_ctor_Tome(void* buffer, void* context)
{
    const uintptr_t start = reinterpret_cast<uintptr_t>(buffer);
    const uintptr_t aligned = !start ? 0 : ((start + 7) & ~7ull);
    const uintptr_t payloadStart = (aligned + 0xef) & ~0xfull;
    const size_t payloadSize = start - payloadStart + 0x19000;
    Umbra_QueryState_ctor::Arena* arena =
        new (reinterpret_cast<void*>(aligned)) Umbra_QueryState_ctor::Arena(payloadStart, payloadSize);
    Umbra_QueryState_setQueryData(arena, context, 0);
    return buffer;
}
}   // namespace ns_Umbra_Query_ctor_Tome

// @f4 0x1428a8280
void Umbra_Query_init_TomeCollection(void* apThis);

void* Umbra_Query_ctor_TomeCollection(void* apThis)
{
	Umbra_Query_init_TomeCollection(apThis);
	return apThis;
}

// @f4 0x1428a82a0
namespace ns_Umbra_Query_ctor_2 {
namespace Umbra
{
class ImpTome;
struct ImpTomeCollection;

class QueryState
{
public:
    void setTome(const ImpTome* tome, const ImpTomeCollection* collection);
};
}

namespace Umbra_QueryState_ctor
{
// the query state placed at the start of the caller's buffer, with the work area after it
struct Arena : public Umbra::QueryState
{
    Arena(uintptr_t payloadStart, size_t payloadSize);
    static void* operator new(size_t, void* storage) { return storage; }
    static void operator delete(void*, void*) {}
};
}

// src: PC_PDB_2019 0x1428a82a0
void* Umbra_Query_ctor(void* buffer)
{
    const uintptr_t start = reinterpret_cast<uintptr_t>(buffer);
    const uintptr_t aligned = !start ? 0 : ((start + 7) & ~7ull);
    const uintptr_t payloadStart = (aligned + 0xef) & ~0xfull;
    const size_t payloadSize = start - payloadStart + 0x19000;
    Umbra_QueryState_ctor::Arena* arena =
        new (reinterpret_cast<void*>(aligned)) Umbra_QueryState_ctor::Arena(payloadStart, payloadSize);
    arena->setTome(0, 0);
    return buffer;
}
}   // namespace ns_Umbra_Query_ctor_2

// @f4 0x1428a8a70
// Does nothing (an empty override or callback).
void Umbra_Query_dtor()
{
}

// @f4 0x1428a92d0
extern "C" void Umbra_Query_init_TomeCollection(void* self, void* ptr);
extern "C" void Umbra_Query_init_Tome(void* self, void* ptr);

extern "C" void* Umbra_Query_operator_assign(void* self, void* param)
{
    void* p = param;
    if (p != nullptr) {
        p = reinterpret_cast<void*>((reinterpret_cast<uintptr_t>(p) + 7) & ~static_cast<uintptr_t>(7));
    }
    void* value = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 8);
    if (value != nullptr) {
        Umbra_Query_init_TomeCollection(self, value);
    } else {
        Umbra_Query_init_Tome(self, *reinterpret_cast<void**>(p));
    }
    return self;
}

// @f4 0x1428af3e0
namespace ns_Umbra_Query_init_Tome {
class _Umbra_QueryState_ctor {public:_Umbra_QueryState_ctor(void*,size_t);};
extern void* Umbra_QueryState_setQueryData(_Umbra_QueryState_ctor*,void*,unsigned);
// src: aligned arena construction and setup, 0x1428af3e0
void* Umbra_Query_init_Tome(void* memory,void* state){void* aligned=!memory?0:reinterpret_cast<void*>((reinterpret_cast<size_t>(memory)+7)&~size_t(7));void* data=reinterpret_cast<void*>((reinterpret_cast<size_t>(aligned)+0xef)&~size_t(15));size_t capacity=reinterpret_cast<size_t>(memory)-reinterpret_cast<size_t>(data)+0x19000;_Umbra_QueryState_ctor* arena=new(aligned) _Umbra_QueryState_ctor(data,capacity);return Umbra_QueryState_setQueryData(arena,state,0);}
}   // namespace ns_Umbra_Query_init_Tome

// @f4 0x1428af450
namespace ns_Umbra_Query_init_TomeCollection {
// src: reasoned name / Umbra 0x1428af450

struct _Umbra_QueryState_ctor {
    _Umbra_QueryState_ctor(void* mem, size_t memSize);
};

extern "C" void Umbra_QueryState_setQueryData(void* ctx, void* p1, void* p2);

void Umbra_Query_init_TomeCollection(void* buffer, void* collection)
{
    if (!collection)
        return;

    void* aligned;
    if (!buffer) {
        aligned = (void*)0;
    } else {
        aligned = (void*)(((uintptr_t)buffer + 7) & ~7);
    }

    void* mem = (void*)(((uintptr_t)aligned + 0xef) & ~0xf);
    size_t memSize = ((uintptr_t)buffer - (uintptr_t)mem) + 0x19000;

    _Umbra_QueryState_ctor* ctx = new (aligned) _Umbra_QueryState_ctor(mem, memSize);
    Umbra_QueryState_setQueryData(ctx, nullptr, collection);
}
}   // namespace ns_Umbra_Query_init_TomeCollection

// @f4 0x1428b85f0
struct Umbra_Query_setGateStates_Block
{
    uint8_t unk00[0x18];
    void*   value; // 0x18
};

// Reasoned: sets the value of the block kept in 8-byte aligned storage.
void Umbra_Query_setGateStates(void* storage, void* const* value)
{
    void* v = *value;
    Umbra_Query_setGateStates_Block* block = storage == NULL ? NULL : (Umbra_Query_setGateStates_Block*)(((uintptr_t)storage + 7) & ~(uintptr_t)7);
    block->value = v;
}

// @f4 0x1428b8990
// Writes value + 1 at +0xa8 of the pointer rounded up to 8 bytes.
void Umbra_Query_setThreadId(char* pointer, int32_t value)
{
    char* base = !pointer ? 0 : reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pointer) + 7) & ~static_cast<uintptr_t>(7));
    *reinterpret_cast<int32_t*>(base + 0xA8) = value + 1;
}
