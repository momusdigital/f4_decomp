// Functions of game/interface/hud/HUDRolloverModel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <intrin.h>
#include <atomic>
#include <utility>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Actor.h"
#include <emmintrin.h>
#include "shared/BSTArrayIterator.h"
#include "shared/BSTValueEvent.h"
#include "shared/BSTValueEventSourceSingleton.h"
#include "shared/BSTValueRequestEvent.h"
#include "shared/HUDRolloverIsCrime.h"
#include "shared/HeldLazyCache.h"
#include "shared/OptionalEventValue.h"
#include "shared/OptionalSourceValue.h"
#include "shared/RolloverSuppressedEvent.h"
#include "BSTEventSource.h"
#include "BSTEventSink.h"
#include "types/CompanionMenuEnabled.h"
#include "enums/BSEventNotifyControl.h"
#include "enums/GetEventReceivedAction.h"

// @f4 0x140ac7a10  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_8d2ff190_operator_call {
// src: reasoned name. A bool computed on first use from the object of the inner cache held at +8.
struct LazyObjectTest {
    bool value;              // 00
    bool present;            // 01
    char unk02[6];           // 02
    HeldLazyCache* inner;    // 08
};

CachedObject** BSTCachedCalculation_lambda_074410dc_operator_call(CacheSource* source);  // finds the slot for the source
CachedObject* GetAsActor_TESForm(CachedObject* object);  // resolves what the slot holds

struct TESNPC {
    char unk[0x70];
    uint32_t actorData_iActorBaseFlags;  // 70
};

TESNPC* Actor_GetNPC(CachedObject* object);  // the record for the object

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyObjectTest* cache, bool value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, GetAsActor_TESForm(*BSTCachedCalculation_lambda_074410dc_operator_call(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a lazy cache template). Tests the inner cache's object the first time and
// returns the cache.
LazyObjectTest* BSTCachedCalculation_lambda_8d2ff190_operator_call(LazyObjectTest* test)
{
    if (!test->present) {
        HeldLazyCache* cache = test->inner;
        AssignCached(test, ((Actor_GetNPC(GetCached(cache))->actorData_iActorBaseFlags >> 23) & 1) != 0);
    }
    return test;
}
}   // namespace ns_BSTCachedCalculation_lambda_8d2ff190_operator_call

// @f4 0x140ac7a80  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_8d899252_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_8d899252_operator_call();
};

uint8_t HUDRolloverModel_lambda_8d899252_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_8d899252_operator_call()
{
    if (!ready) {
        value = HUDRolloverModel_lambda_8d899252_operator_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_8d899252_operator_call

// @f4 0x140ac7ac0  bscore/bstcachedcalculation.h:54
extern "C" void* BSTSingletonSDMBase_pinstanceS_PipboyManager;
extern "C" bool PipboyManager_QPipboyActive(void* self);

struct BSTCachedCalculation_lambda_93f6bb60_operator_call_Struct {
    uint8_t unk00;
    uint8_t unk01;
};

extern "C" BSTCachedCalculation_lambda_93f6bb60_operator_call_Struct* BSTCachedCalculation_lambda_93f6bb60_operator_call(BSTCachedCalculation_lambda_93f6bb60_operator_call_Struct* self)
{
    if (self->unk01 == 0) {
        uint8_t result;
        void* obj = BSTSingletonSDMBase_pinstanceS_PipboyManager;
        if (obj != nullptr && PipboyManager_QPipboyActive(obj)) {
            result = 1;
        } else {
            result = 0;
        }
        self->unk00 = result;
        if (self->unk01 == 0) {
            self->unk01 = 1;
        }
    }
    return self;
}

// @f4 0x140ac7cc0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_983ee647_operator_call {
struct Object;
struct Type1_10;
struct Result0;
struct Type3_0;
struct Type4_0;

struct Object
{
	unsigned __int64 u0;
	unsigned char u8;
	char pad09[0x7];
	Type1_10* p10;
};

struct Type1_10
{
	Type4_0* p0;
	unsigned char u8;
	char pad09[0x7];
	unsigned __int64 u10;
};

struct Result0
{
	Type3_0* p0;
};

struct Type3_0
{
	char pad00[0xe0];
	unsigned __int64 ue0;
};

struct Type4_0
{
	char pad00[0x1a];
	unsigned char u1a;
};

Result0* BSTCachedCalculation_lambda_074410dc_operator_call(unsigned __int64);

Object* BSTCachedCalculation_lambda_983ee647_operator_call(Object* apThis)
{
	if (!apThis->u8)
	{
	Type1_10* p102 = apThis->p10;
	if (!p102->u8)
	{
	Result0* u102 = BSTCachedCalculation_lambda_074410dc_operator_call(p102->u10);
	p102->p0 = (Type4_0*)u102->p0->ue0;
	if (!p102->u8)
	{
	p102->u8 = 1;
	}
	}
	Type4_0* v1 = p102->p0;
	Type4_0* v2;
	v2 = v1;
	if (!v1 || v1->u1a != 0x29)
	{
	v2 = 0;
	}
	apThis->u0 = (unsigned __int64)v2;
	if (apThis->u8)
	{
	return apThis;
	}
	apThis->u8 = 1;
	return apThis;
	}
	return apThis;
}
}   // namespace ns_BSTCachedCalculation_lambda_983ee647_operator_call

// @f4 0x140ac7d40  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_98a736ae_operator_call {
struct Object
{
    void* m0;
    unsigned short m8;
    unsigned short ma;
    uint8_t padc[0x4];
    unsigned char m10;
    uint8_t pad11[0x7];
    void* m18;
};

struct Object2
{
    void* m0;
};

struct StackObj20
{
    void* m0;
    unsigned short m8;
    unsigned short ma;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char str_empty[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern "C" void BSStringT_char_1_DynamicMemoryManagementPol_Set(void*, void*, int);
extern "C" Object2* BSTCachedCalculation_lambda_2b8d0fee_operator_call(void*);
extern "C" void MemoryManager_Deallocate(void*, void*, int);
extern "C" void MemoryManager_UpdateInitState(void*, void*);

Object* BSTCachedCalculation_lambda_98a736ae_operator_call(Object* apArg1)
{
    if (apArg1->m10 == 0)
    {
        Object2* __restrict result = BSTCachedCalculation_lambda_2b8d0fee_operator_call(apArg1->m18);
        StackObj20 tmp;
        (&tmp.m0)[0] = 0;
        tmp.m8 = 0;
        tmp.ma = 0;
        void* value = result->m0;
        void* name = str_empty;
        if (value != 0)
        {
            name = value;
        }
        BSStringT_char_1_DynamicMemoryManagementPol_Set(&tmp, name, 0);
        if (apArg1->m10 != 0)
        {
            void* old = apArg1->m0;
            (&apArg1->m0)[0] = tmp.m0;
            unsigned short a = tmp.m8;
            unsigned short b = tmp.ma;
            (&apArg1->m8)[0] = a;
            (&apArg1->ma)[0] = b;
            if (old != 0)
            {
                if (MemoryManager_Instance_uiinitFence != 2)
                {
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, old, 0);
            }
        }
        else
        {
            unsigned short a = tmp.m8;
            unsigned short b = tmp.ma;
            (&apArg1->m8)[0] = a;
            (&apArg1->ma)[0] = b;
            (&apArg1->m0)[0] = tmp.m0;
            apArg1->m10 = 1;
        }
    }
    return apArg1;
}
}   // namespace ns_BSTCachedCalculation_lambda_98a736ae_operator_call

// @f4 0x140ac7e20  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_9bcf67cd_operator_call {
class LazySource;

// src: reasoned name. The object found through the slot: its flags word at +0x10.
struct SlotFlags {
    char unk00[0x10];
    uint32_t flags;  // 10
};

SlotFlags** BSTCachedCalculation_lambda_074410dc_operator_call(LazySource* source);  // the slot for the source

// src: reasoned name. A bool computed on first use from the source held at +8.
struct LazySlotBit {
    bool value;           // 00
    bool present;         // 01
    char unk02[6];
    LazySource* source;   // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazySlotBit* cache, bool value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Reads bit 23 of the found object's flags the first
// time and returns the cache.
LazySlotBit* BSTCachedCalculation_lambda_9bcf67cd_operator_call(LazySlotBit* cache)
{
    if (!cache->present) {
        AssignCached(cache, ((*BSTCachedCalculation_lambda_074410dc_operator_call(cache->source))->flags >> 23) & 1);
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_9bcf67cd_operator_call

// @f4 0x140ac7e70  bscore/bstcachedcalculation.h:54
#pragma push_macro("LocalBSStringT")
#pragma push_macro("LocalMemoryManager")
#pragma push_macro("LocalTESObjectREFR")
namespace ns_BSTCachedCalculation_lambda_9c0f91c2_operator_call {
// addr: 0x140ac7e70
// src: public symbol PC_PDB_2019 0x140ac7e70, cached activate text calculation

class DynamicMemoryManagementPol;

#define LocalBSStringT BSStringT
template <class CharT, int MaxSize, class Alloc>
class LocalBSStringT {
public:
    CharT* data;
    unsigned short len;
    unsigned short cap;
};

typedef LocalBSStringT<char, -1, DynamicMemoryManagementPol> Str;

struct Calc;

#define LocalMemoryManager MemoryManager
class LocalMemoryManager {
    friend struct Calc;
protected:
    static void UpdateInitState(char* a, unsigned int* b);
public:
    void Deallocate(void* a_mem, bool a_aligned);
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern LocalMemoryManager MemoryManager_Instance_cbuffer;

template <class T>
inline void Swap(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

struct Ref {
    char pad[8];
};
Ref** BSTCachedCalculation_lambda_074410dc_operator_call(void* a_source);

#define LocalTESObjectREFR TESObjectREFR
class LocalTESObjectREFR {
public:
    bool GetActivateText(Str& a_out);
};

struct Calc {
    Str value;
    bool cached;
    void* source;

    Str& BSTCachedCalculation_lambda_9c0f91c2_operator_call();
};

Str& Calc::BSTCachedCalculation_lambda_9c0f91c2_operator_call()
{
    if (!cached) {
        LocalTESObjectREFR* ref = (LocalTESObjectREFR*)*BSTCachedCalculation_lambda_074410dc_operator_call(source);
        Str tmp;
        tmp.data = 0;
        tmp.len = 0;
        tmp.cap = 0;
        ref->GetActivateText(tmp);
        if (cached) {
            Swap(tmp.data, value.data);
            Swap(tmp.len, value.len);
            Swap(tmp.cap, value.cap);
            char* old = tmp.data;
            if (old) {
                if (MemoryManager_Instance_uiinitFence != 2) {
                    LocalMemoryManager::UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Instance_cbuffer.Deallocate(old, false);
            }
        } else {
            value.len = tmp.len;
            value.cap = tmp.cap;
            Str* p = &value;
            p->data = tmp.data;
            cached = true;
        }
    }
    return value;
}
}   // namespace ns_BSTCachedCalculation_lambda_9c0f91c2_operator_call
#pragma pop_macro("LocalBSStringT")
#pragma pop_macro("LocalMemoryManager")
#pragma pop_macro("LocalTESObjectREFR")

// @f4 0x140ac7f60  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_9e6a14c7_operator_call {
struct TextSource;
struct TextPredicate
{
    TextSource* source;
};

struct OptionalBool
{
    bool value;
    bool initialized;

    void Assign(bool result)
    {
        if (initialized)
            value = result;
        else
        {
            value = result;
            initialized = true;
        }
    }
};

struct CachedTextCheck
{
    OptionalBool cached;
    TextPredicate predicate;

    const OptionalBool& BSTCachedCalculation_lambda_9e6a14c7_operator_call();
};

bool HUDRolloverModel_lambda_9e6a14c7_operator_call(TextPredicate* predicate);

const OptionalBool& CachedTextCheck::BSTCachedCalculation_lambda_9e6a14c7_operator_call()
{
    OptionalBool& result = cached;
    if (!result.initialized)
        result.Assign(HUDRolloverModel_lambda_9e6a14c7_operator_call(&predicate));
    return result;
}
}   // namespace ns_BSTCachedCalculation_lambda_9e6a14c7_operator_call

// @f4 0x140ac7fa0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_9ea4cd3c_operator_call {
extern "C" void* BSTCachedCalculation_lambda_074410dc_operator_call(void* self);

struct Cls {
    uint8_t flag0;
    uint8_t flag1;
    uint8_t unk02[6];
    void* ptr08;
};

extern "C" Cls* BSTCachedCalculation_lambda_9ea4cd3c_operator_call(Cls* self)
{
    if (self->flag1 == 0) {
        void* p = BSTCachedCalculation_lambda_074410dc_operator_call(self->ptr08);
        void* obj = *static_cast<void**>(p);
        void** vtbl = *static_cast<void***>(obj);
        typedef uint8_t (*Fn)(void*);
        uint8_t result = reinterpret_cast<Fn>(vtbl[0x188 / 8])(obj);
        self->flag0 = result;
        if (self->flag1 == 0) {
            self->flag1 = 1;
        }
    }
    return self;
}
}   // namespace ns_BSTCachedCalculation_lambda_9ea4cd3c_operator_call

// @f4 0x140ac7ff0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_a39b6857_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_a39b6857_operator_call();
};

uint8_t HUDRolloverModel_lambda_a39b6857_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_a39b6857_operator_call()
{
    if (!ready) {
        value = HUDRolloverModel_lambda_a39b6857_operator_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_a39b6857_operator_call

// @f4 0x140ac8030  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_a41a3c1f_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_a41a3c1f_operator_call();
};

uint8_t HUDRolloverModel_lambda_a41a3c1f_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_a41a3c1f_operator_call()
{
    if (!ready) {
        value = HUDRolloverModel_lambda_a41a3c1f_operator_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_a41a3c1f_operator_call

// @f4 0x140ac8070  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_a7aca241_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_a7aca241_operator_call();
};

uint8_t HUDRolloverModel_lambda_a7aca241_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_a7aca241_operator_call()
{
    if (!ready) {
        value = HUDRolloverModel_lambda_a7aca241_operator_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_a7aca241_operator_call

// @f4 0x140ac80b0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_b156a8d1_operator_call {
extern "C" void* BSTCachedCalculation_lambda_074410dc_operator_call(void* self);
extern "C" bool PlayerCharacter_CanActivateAtADistance(void* self, void* key);
extern "C" void* pPlayer_2;

struct BSTCachedCalculation_lambda_5b6056a2_operator_call_Struct {
    uint8_t unk00;
    uint8_t unk01;
    uint32_t unk_field_1;
    void* unk08;
};

extern "C" BSTCachedCalculation_lambda_5b6056a2_operator_call_Struct* BSTCachedCalculation_lambda_b156a8d1_operator_call(BSTCachedCalculation_lambda_5b6056a2_operator_call_Struct* self)
{
    if (self->unk01 == 0) {
        void* obj = BSTCachedCalculation_lambda_074410dc_operator_call(self->unk08);
        bool result = PlayerCharacter_CanActivateAtADistance(pPlayer_2, *reinterpret_cast<void**>(obj));
        self->unk00 = static_cast<uint8_t>(result);
        if (self->unk01 == 0) {
            self->unk01 = 1;
        }
    }
    return self;
}
}   // namespace ns_BSTCachedCalculation_lambda_b156a8d1_operator_call

// @f4 0x140ac8130  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_b33565bc_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_b33565bc_operator_call();
};

uint8_t HUDRolloverModel_lambda_b33565bc_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_b33565bc_operator_call()
{
    if (!ready) {
        value = HUDRolloverModel_lambda_b33565bc_operator_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_b33565bc_operator_call

// @f4 0x140ac8170  bscore/bstcachedcalculation.h:54
// _lambda_b74c8fcc508ca4ea192195472335efb7_: computes the value (its type has no name in C++).
struct Calculationb74c8fcc508ca4ea192195472335efb7 {
    void* owner;  // the captured object

    // _lambda_b74c8fcc508ca4ea192195472335efb7_::operator()  // src: modding community (Buffout 4 PDB)
    bool HUDRolloverModel_lambda_b74c8fcc_operator_call();
};

// BSTCachedCalculation<_lambda_b74c8fcc508ca4ea192195472335efb7_>: a value computed on first use.
struct CachedCalculationb74c8fcc508ca4ea192195472335efb7 {
    bool value;
    bool cached;
    Calculationb74c8fcc508ca4ea192195472335efb7 calculation;

    // BSTCachedCalculation::operator()  // src: modding community (Buffout 4 PDB)
    bool& BSTCachedCalculation_lambda_b74c8fcc_operator_call();
};

// Computes the value the first time and returns it.
bool& CachedCalculationb74c8fcc508ca4ea192195472335efb7::BSTCachedCalculation_lambda_b74c8fcc_operator_call()
{
    if (!cached) {
        value = calculation.HUDRolloverModel_lambda_b74c8fcc_operator_call();
        if (!cached) {
            cached = true;
        }
    }
    return value;
}

// @f4 0x140ac81b0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_b9f595b1_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_b9f595b1_operator_call();
};

uint8_t HUDRolloverModel_lambda_b9f595b1_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_b9f595b1_operator_call()
{
    if (!ready) {
        value = HUDRolloverModel_lambda_b9f595b1_operator_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_b9f595b1_operator_call

// @f4 0x140ac81f0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_bb72c6e1_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_bb72c6e1_operator_call();
};

uint8_t HUDRolloverModel_lambda_bb72c6e1_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_bb72c6e1_operator_call()
{
    if (!ready) {
        value = HUDRolloverModel_lambda_bb72c6e1_operator_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_bb72c6e1_operator_call

// @f4 0x140ac8230  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_bca777f3_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_bca777f3_operator_call();
};

uint8_t HUDRolloverModel_lambda_bca777f3_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_bca777f3_operator_call()
{
    if (!ready) {
        value = HUDRolloverModel_lambda_bca777f3_operator_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_bca777f3_operator_call

// @f4 0x140ac8270  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_bcb0777f_operator_call {
struct Object;
struct Local8;

struct Object
{
	float f0;
	unsigned char u4;
	char pad05[0x3];
	unsigned __int64 u8;
};

struct Local8
{
	float f0;
	char pad04[0x4];
};

extern unsigned __int64 pPlayer_2;
unsigned __int64 BSTCachedCalculation_lambda_d824e8ea_operator_call(unsigned __int64);
void BGSEntryPoint_HandleEntryPoint(unsigned int, unsigned __int64, unsigned __int64, void*);

Object* BSTCachedCalculation_lambda_bcb0777f_operator_call(Object* apThis)
{
	Local8 kLocal8;
	if (!apThis->u4)
	{
	unsigned __int64 r0 = BSTCachedCalculation_lambda_d824e8ea_operator_call(apThis->u8);
	unsigned __int64 v0 = pPlayer_2;
	kLocal8.f0 = 0.0f;
	BGSEntryPoint_HandleEntryPoint(0x4a, v0, r0, &kLocal8);
	float v1 = kLocal8.f0;
	apThis->f0 = v1;
	if (apThis->u4)
	{
	return apThis;
	}
	apThis->u4 = 1;
	return apThis;
	}
	return apThis;
}
}   // namespace ns_BSTCachedCalculation_lambda_bcb0777f_operator_call

// @f4 0x140ac82d0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_bcc29f0d_operator_call {
class CacheSource;

// src: reasoned name. What the lookup returns; the cached value is its field at +0xc.
struct CacheRecord_c {
    char unk00[0xc];
    uint32_t field;  // c
};

CacheRecord_c* BSTCachedCalculation_lambda_e27444fe_operator_call(CacheSource* source);  // finds the record for the source

// src: reasoned name. A value cached from the record of the source held at +8.
struct CachedFieldU32_c {
    uint32_t value;  // 00
    bool present;    // 04
    char unk05[3];
    CacheSource* source;  // 08

    // Stores the value, constructing it when the cache was empty (an optional-style assignment).
    void Assign(const uint32_t& value)
    {
        if (present) {
            this->value = value;
        } else {
            this->value = value;
            present = true;
        }
    }
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedFieldU32_c* cache, const uint32_t& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Reads the record's field the first time and returns
// the cache.
CachedFieldU32_c* BSTCachedCalculation_lambda_bcc29f0d_operator_call(CachedFieldU32_c* cache)
{
    if (!cache->present) {
        AssignCached(cache, BSTCachedCalculation_lambda_e27444fe_operator_call(cache->source)->field);
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_bcc29f0d_operator_call

// @f4 0x140ac8310  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_bda0d8e5_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_bda0d8e5_operator_call();
};

uint8_t HUDRolloverModel_lambda_bda0d8e5_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_bda0d8e5_operator_call()
{
    if (!ready) {
        value = HUDRolloverModel_lambda_bda0d8e5_operator_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_bda0d8e5_operator_call

// @f4 0x140ac8350  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_c1fd63a3_operator_call {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TextValue {
    char* text;          // 00
    uint16_t length;     // 08
    uint16_t capacity;   // 0a

    TextValue() {}
    TextValue(const TextValue& other)
    {
        length = other.length;
        capacity = other.capacity;
        text = other.text;
    }
};

struct TextSource;

struct CachedText {
    TextValue value;      // 00
    uint8_t hasValue;               // 10
    uint8_t unk11[7];
    TextSource* source;   // 18
};

void HUDRolloverModel_lambda_0dc22272_operator_call(TextSource* source, TextValue* out);

CachedText* BSTCachedCalculation_lambda_c1fd63a3_operator_call(CachedText* cache)
{
    if (!cache->hasValue) {
        TextValue fresh;
        HUDRolloverModel_lambda_0dc22272_operator_call(cache->source, &fresh);
        if (cache->hasValue) {
            char* old = cache->value.text;
            cache->value.text = fresh.text;
            cache->value.length = fresh.length;
            cache->value.capacity = fresh.capacity;
            if (old) {
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, old, false);
            }
        } else {
            new (&cache->value) TextValue(fresh);
            cache->hasValue = 1;
        }
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_c1fd63a3_operator_call

// @f4 0x140ac8410  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_c92af657_operator_call {
class LazySource;
class LazyGlobalOwner;
extern LazyGlobalOwner* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;  // the object asked

bool BSInputEnableManager_UserEventEnabled(LazyGlobalOwner* owner, uint32_t which);  // the test

// src: reasoned name. A value computed on first use, and whether it has been.
struct LazyFlag_1_b {
    bool value;  // 00
    bool present;  // 1
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyFlag_1_b* cache, bool value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
LazyFlag_1_b* BSTCachedCalculation_lambda_c92af657_operator_call(LazyFlag_1_b* cache)
{
    if (!cache->present) {
        AssignCached(cache, BSInputEnableManager_UserEventEnabled(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, 12));
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_c92af657_operator_call

// @f4 0x140ac8470  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_cb0ee611_operator_call {
class LazySource;
// src: reasoned name. What the lookup returns; its 16-bit count at +8 is tested.
struct LazyCounted {
    char unk00[8];
    uint16_t count;  // 08
};

LazyCounted* BSTCachedCalculation_lambda_9c0f91c2_operator_call(LazySource* source);  // the record for the source

// src: reasoned name. A value computed on first use, and whether it has been.
struct LazyFlag_1_b_src {
    bool value;  // 00
    bool present;  // 1
    char unk2[0x6];
    LazySource* source;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyFlag_1_b_src* cache, bool value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
LazyFlag_1_b_src* BSTCachedCalculation_lambda_cb0ee611_operator_call(LazyFlag_1_b_src* cache)
{
    if (!cache->present) {
        AssignCached(cache, BSTCachedCalculation_lambda_9c0f91c2_operator_call(cache->source)->count != 0);
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_cb0ee611_operator_call

// @f4 0x140ac84b0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_cbd5779d_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_cbd5779d_operator_call();
};

uint8_t HUDRolloverModel_lambda_cbd5779d_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_cbd5779d_operator_call()
{
    if (!ready) {
        value = HUDRolloverModel_lambda_cbd5779d_operator_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_cbd5779d_operator_call

// @f4 0x140ac84f0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_ccbb3670_operator_call {
class LazyGlobalSource;
extern LazyGlobalSource* pPlayer_2;  // the object the value comes from

void* PlayerCharacter_GetActorDoingPlayerCommand(LazyGlobalSource* owner);  // computes the value

// src: reasoned name. A pointer computed on first use from the global owner.
struct GlobalLazyCache {
    void* value;          // 00
    bool present;         // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(GlobalLazyCache* cache, void* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the global-sourced cache on first use and returns its value.
inline void* GetCached(GlobalLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, PlayerCharacter_GetActorDoingPlayerCommand(pPlayer_2));
    }
    return cache->value;
}

// src: reasoned name. The flags word the test reads.
struct FlagsView_43c {
    char unk[0x43c];
    uint32_t flags;  // 43c
};

// src: reasoned name. A bool computed on first use from the inner cache held at +8.
struct LazyTestOver_G {
    bool value;              // 00
    bool present;            // 01
    char unk02[6];           // 02
    GlobalLazyCache* inner;        // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyTestOver_G* cache, bool value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Tests flag bit 9 of the global-sourced object the
// first time and returns the cache.
LazyTestOver_G* BSTCachedCalculation_lambda_ccbb3670_operator_call(LazyTestOver_G* test)
{
    if (!test->present) {
        GlobalLazyCache* cache = test->inner;
        AssignCached(test, ((reinterpret_cast<FlagsView_43c*>(GetCached(cache))->flags >> 9) & 1) != 0);
    }
    return test;
}
}   // namespace ns_BSTCachedCalculation_lambda_ccbb3670_operator_call

// @f4 0x140ac8560  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_cd9435bf_operator_call {
class CacheSource;

// src: reasoned name. What the lookup returns; the cached value is its field at +0x0.
struct CacheRecord_0 {
    uint32_t field;  // 0
};

CacheRecord_0* BSTCachedCalculation_lambda_e27444fe_operator_call(CacheSource* source);  // finds the record for the source

// src: reasoned name. A value cached from the record of the source held at +8.
struct CachedFieldU32_0 {
    uint32_t value;  // 00
    bool present;    // 04
    char unk05[3];
    CacheSource* source;  // 08

    // Stores the value, constructing it when the cache was empty (an optional-style assignment).
    void Assign(const uint32_t& value)
    {
        if (present) {
            this->value = value;
        } else {
            this->value = value;
            present = true;
        }
    }
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedFieldU32_0* cache, const uint32_t& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Reads the record's field the first time and returns
// the cache.
CachedFieldU32_0* BSTCachedCalculation_lambda_cd9435bf_operator_call(CachedFieldU32_0* cache)
{
    if (!cache->present) {
        AssignCached(cache, BSTCachedCalculation_lambda_e27444fe_operator_call(cache->source)->field);
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_cd9435bf_operator_call

// @f4 0x140ac85a0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_cdaa485b_operator_call {
// src: reasoned name. A bool computed on first use from the object of the inner cache held at +8.
struct LazyObjectTest {
    bool value;              // 00
    bool present;            // 01
    char unk02[6];           // 02
    HeldLazyCache* inner;    // 08
};

CachedObject** BSTCachedCalculation_lambda_074410dc_operator_call(CacheSource* source);  // finds the slot for the source
CachedObject* GetAsActor_TESForm(CachedObject* object);  // resolves what the slot holds

struct FlagsView_130 {
    char unk[0x130];
    uint32_t flags;  // 130
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyObjectTest* cache, bool value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, GetAsActor_TESForm(*BSTCachedCalculation_lambda_074410dc_operator_call(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a lazy cache template). Tests the inner cache's object the first time and
// returns the cache.
LazyObjectTest* BSTCachedCalculation_lambda_cdaa485b_operator_call(LazyObjectTest* test)
{
    if (!test->present) {
        HeldLazyCache* cache = test->inner;
        AssignCached(test, (reinterpret_cast<FlagsView_130*>(GetCached(cache))->flags & 0x1e0000) == 0);
    }
    return test;
}
}   // namespace ns_BSTCachedCalculation_lambda_cdaa485b_operator_call

// @f4 0x140ac8610  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_cde4dfa0_operator_call {
uint64_t BSInputEnableManager_UserEventEnabled(uint64_t, uint32_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;

uint64_t BSTCachedCalculation_lambda_cde4dfa0_operator_call(uint64_t self)
{
    const uint8_t value61 = *reinterpret_cast<const uint8_t*>(self + 0x1);
    if (!(value61 != 0)) {
        const uint64_t value201 = *reinterpret_cast<const uint64_t*>(self + 0x8);
        const uint8_t value241 = *reinterpret_cast<const uint8_t*>(value201 + 0x1);
        if (!(value241 != 0)) {
            const uint64_t value301 = BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
            const uint64_t callResult421 = BSInputEnableManager_UserEventEnabled(value301, 12);
            const uint8_t value471 = *reinterpret_cast<const uint8_t*>(value201 + 0x1);
            *reinterpret_cast<uint8_t*>(value201) = static_cast<uint8_t>(callResult421);
            if (!(value471 != 0)) {
                *reinterpret_cast<uint8_t*>(value201 + 0x1) = 1;
            }
        }
        const uint8_t value591 = *reinterpret_cast<const uint8_t*>(self + 0x1);
        const uint8_t value631 = *reinterpret_cast<const uint8_t*>(value201);
        *reinterpret_cast<uint8_t*>(self) = static_cast<uint8_t>(static_cast<uint32_t>(value631));
        if (!(value591 != 0)) {
            *reinterpret_cast<uint8_t*>(self + 0x1) = 1;
        }
    }
    return self;
}
}   // namespace ns_BSTCachedCalculation_lambda_cde4dfa0_operator_call

// @f4 0x140ac8680  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_ce70b206_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct NiRefObject;
struct Object7;

struct Object
{
    Object5* m0;
    unsigned char m8;
    uint8_t pad9[0x7];
    Object2* m10;
};

struct Object2
{
    int m0;
    unsigned char m4;
    uint8_t pad5[0x3];
    void* m8;
};

struct Object3
{
    uint8_t pad0[0xc];
    int mc;
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20;
    uint8_t pad21[0x7];
    int m28;
};

struct Object5
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

struct Object7
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void*, void*);
Object3* BSTCachedCalculation_lambda_e27444fe_operator_call(void*);

Object* BSTCachedCalculation_lambda_ce70b206_operator_call(Object* apArg1)
{
    Object4* tmp;
    void* value4;
    Object2* value;
    Object3* result;
    void* result2;
    Object5* value7;
    void* value6;
    NiRefObject* sub;
    long result3;
    void* result4;
    int value14;
    Object7* sub2;
    long result5;
    void* result6;
    if (apArg1->m8 == 0)
    {
        value4 = apArg1->m10;
        if (apArg1->m10->m4 == 0)
        {
            value = apArg1->m10;
            result = BSTCachedCalculation_lambda_e27444fe_operator_call(apArg1->m10->m8);
            if (value->m4 != 0)
            {
                value->m0 = result->mc;
            }
            else
            {
                value->m0 = result->mc;
                value->m4 = 1;
            }
            value4 = value;
        }
        tmp = 0;
        result2 = BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(value4, &tmp);
        if (apArg1->m8 != 0)
        {
            if (apArg1->m0 == (void*)tmp)
            {
                goto L_b5;
            }
            value7 = apArg1->m0;
            if (tmp != 0)
            {
                value6 = apArg1->m0;
                _InterlockedIncrement((long*)&tmp->m28);
                value7 = (Object5*)value6;
            }
            apArg1->m0 = (Object5*)tmp;
            if (value7 == 0)
            {
                goto L_b5;
            }
            sub = (NiRefObject*)&value7->m20;
            result3 = _InterlockedDecrement((long*)&sub->m_uiRefCount);
            if (((result3) & 0x3ff) == 0)
            {
                result4 = sub->DeleteThis();
            }
        }
        else
        {
            apArg1->m0 = (Object5*)tmp;
            if (tmp != 0)
            {
                _InterlockedIncrement((long*)&tmp->m28);
            }
            apArg1->m0 = (Object5*)tmp;
            apArg1->m8 = 1;
        }
        L_b5: ;
        value14 = -1;
        if (tmp != 0)
        {
            sub2 = (Object7*)&tmp->m20;
            result5 = _InterlockedDecrement((long*)&sub2->m_uiRefCount);
            if (((result5) & 0x3ff) == 0)
            {
                result6 = sub2->DeleteThis();
            }
            value14 = result5;
        }
    }
    return apArg1;
}
}   // namespace ns_BSTCachedCalculation_lambda_ce70b206_operator_call

// @f4 0x140ac8780  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_d0d58322_operator_call {
extern "C" uint32_t HUDRolloverModel_lambda_f68d4242_operator_call(void* self, uint32_t* out);

struct Cls {
    uint32_t unk00;
    uint8_t unk04;
    uint8_t unk05;
    uint16_t unk06;
    void* unk08;
};

extern "C" Cls* BSTCachedCalculation_lambda_d0d58322_operator_call(Cls* self)
{
    if (self->unk04 == 0) {
        uint32_t val;
        HUDRolloverModel_lambda_f68d4242_operator_call(self->unk08, &val);
        uint32_t v = val;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        bool flag = (self->unk04 == 0);
        self->unk00 = v;
        if (flag) {
            self->unk04 = 1;
        }
    }
    return self;
}
}   // namespace ns_BSTCachedCalculation_lambda_d0d58322_operator_call

// @f4 0x140ac87c0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_d183f9fc_operator_call {
// src: reasoned name. The key a cached value is computed from (held in place at +8 of the cache).
struct CacheKey {
    void* data;
};

uint32_t HUDRolloverModel_lambda_d183f9fc_operator_call(CacheKey* key);  // computes the value for the key

// src: reasoned name. A cached value computed on first use from the key at +8.
struct CachedWord {
    uint32_t value;  // 00
    bool present;    // 04
    char unk05[3];
    CacheKey key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedWord* cache, uint32_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
CachedWord* BSTCachedCalculation_lambda_d183f9fc_operator_call(CachedWord* cache)
{
    if (!cache->present) {
        AssignCached(cache, HUDRolloverModel_lambda_d183f9fc_operator_call(&cache->key));
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_d183f9fc_operator_call

// @f4 0x140ac8800  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_d446bb1e_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_d446bb1e_operator_call();
};

uint8_t HUDRolloverModel_lambda_d446bb1e_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_d446bb1e_operator_call()
{
    if (!ready) {
        value = HUDRolloverModel_lambda_d446bb1e_operator_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_d446bb1e_operator_call

// @f4 0x140ac8840  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_d824e8ea_operator_call {
uint64_t BSTCachedCalculation_lambda_074410dc_operator_call(uint64_t);
uint64_t BGSObjectInstance_ctor_TESForm(uint64_t, uint64_t, uint32_t);
uint64_t BGSObjectInstance_ctor(uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class TBO_InstanceData {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t BGSObjectInstance_operator_assign(uint64_t, uint64_t);

uint64_t BSTCachedCalculation_lambda_d824e8ea_operator_call(uint64_t self)
{
    struct LocalRecord1 {
        uint8_t unusedData0[8];
        uint64_t value8;
    };
    LocalRecord1 localRecord1;
    const uint8_t value61 = *reinterpret_cast<const uint8_t*>(self + 0x10);
    if (!(value61 != 0)) {
        const uint64_t value151 = *reinterpret_cast<const uint64_t*>(self + 0x18);
        const uint64_t callResult191 = BSTCachedCalculation_lambda_074410dc_operator_call(value151);
        const uint64_t value321 = *reinterpret_cast<const uint64_t*>(callResult191);
        BGSObjectInstance_ctor_TESForm(reinterpret_cast<uintptr_t>(&localRecord1), value321, 0);
        const uint8_t value401 = *reinterpret_cast<const uint8_t*>(self + 0x10);
        if (!(value401 == 0)) {
            BGSObjectInstance_operator_assign(self, reinterpret_cast<uintptr_t>(&localRecord1));
        } else {
            BGSObjectInstance_ctor(self, reinterpret_cast<uintptr_t>(&localRecord1));
            *reinterpret_cast<uint8_t*>(self + 0x10) = 1;
        }
        const uint64_t value82 = localRecord1.value8;
        if (!(value82 == 0)) {
            const uint32_t atomicValue801 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value82)->value));
            if (!(atomicValue801 != 0)) {
                const uint64_t value861 = *reinterpret_cast<const uint64_t*>(value82);
                reinterpret_cast<TBO_InstanceData*>(value82)->Invoke(1);
            }
        }
    }
    return self;
}
}   // namespace ns_BSTCachedCalculation_lambda_d824e8ea_operator_call

// @f4 0x140ac88b0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_db75e3a2_operator_call {
class LazyGlobalSource;

extern LazyGlobalSource* pPlayer_2;  // the object the value comes from

uint8_t PowerArmor_QActorInPowerArmor(LazyGlobalSource* source);  // computes the value

// src: reasoned name. A value computed once from the global source, and whether it has been.
struct LazyGlobalValue_u8_1 {
    uint8_t value;  // 00
    bool present;  // 1
};

// Stores the value, constructing it when the cache was empty (an optional-style assignment).
inline void AssignCached(LazyGlobalValue_u8_1* cache, uint8_t const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
LazyGlobalValue_u8_1* BSTCachedCalculation_lambda_db75e3a2_operator_call(LazyGlobalValue_u8_1* cache)
{
    if (!cache->present) {
        AssignCached(cache, PowerArmor_QActorInPowerArmor(pPlayer_2));
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_db75e3a2_operator_call

// @f4 0x140ac88f0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_de2e7829_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    unsigned char m0;
    unsigned char m1;
    uint8_t pad2[0x6];
    void* m8;
    Object3* m10;
};

struct Object2
{
    unsigned char m0;
};

struct Object3
{
    void* m0;
    unsigned char m8;
    uint8_t pad9[0x7];
    void* m10;
};

struct Object4
{
    void* m0;
};

void* GetAsActor_TESForm(void*);
Object4* BSTCachedCalculation_lambda_074410dc_operator_call(void*);
Object2* BSTCachedCalculation_lambda_f1836b7b_operator_call(void*);
unsigned char ActorUtils_PlayerCanCommandHealTarget(void*);

Object* BSTCachedCalculation_lambda_de2e7829_operator_call(Object* apArg1)
{
    Object2* result;
    Object3* value5;
    Object3* value2;
    Object4* result2;
    void* result3;
    unsigned char result4;
    if (apArg1->m1 == 0)
    {
        result = BSTCachedCalculation_lambda_f1836b7b_operator_call(apArg1->m8);
        unsigned char value7;
        if (result->m0 != 0)
        {
            value5 = apArg1->m10;
            if (apArg1->m10->m8 == 0)
            {
                value2 = apArg1->m10;
                result2 = BSTCachedCalculation_lambda_074410dc_operator_call(apArg1->m10->m10);
                result3 = GetAsActor_TESForm(result2->m0);
                value2->m0 = result3;
                if (value2->m8 == 0)
                {
                    value2->m8 = 1;
                }
                value5 = value2;
            }
            result4 = ActorUtils_PlayerCanCommandHealTarget(value5->m0);
            if (result4 == 0)
            {
                goto L_5f;
            }
            value7 = 1;
        }
        else
        {
            L_5f: ;
            value7 = 0;
        }
        apArg1->m0 = value7;
        if (apArg1->m1 == 0)
        {
            apArg1->m1 = 1;
        }
    }
    return apArg1;
}
}   // namespace ns_BSTCachedCalculation_lambda_de2e7829_operator_call

// @f4 0x140ac8970  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_de86d76b_operator_call {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TextValue {
    char* text;          // 00
    uint16_t length;     // 08
    uint16_t capacity;   // 0a

    TextValue() {}
    TextValue(const TextValue& other)
    {
        length = other.length;
        capacity = other.capacity;
        text = other.text;
    }
};

struct TextSource;

struct CachedText {
    TextValue value;      // 00
    uint8_t hasValue;               // 10
    uint8_t unk11[7];
    TextSource* source;   // 18
};

void HUDRolloverModel_lambda_0e508ef3_operator_call(TextSource* source, TextValue* out);

CachedText* BSTCachedCalculation_lambda_de86d76b_operator_call(CachedText* cache)
{
    if (!cache->hasValue) {
        TextValue fresh;
        HUDRolloverModel_lambda_0e508ef3_operator_call(cache->source, &fresh);
        if (cache->hasValue) {
            char* old = cache->value.text;
            cache->value.text = fresh.text;
            cache->value.length = fresh.length;
            cache->value.capacity = fresh.capacity;
            if (old) {
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, old, false);
            }
        } else {
            new (&cache->value) TextValue(fresh);
            cache->hasValue = 1;
        }
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_de86d76b_operator_call

// @f4 0x140ac8a30  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_e27444fe_operator_call {
// A handle to a reference.
class ObjectRefHandle {
public:
    ObjectRefHandle() : m_uiHandle(0) {}
    ObjectRefHandle(const ObjectRefHandle& aOther) : m_uiHandle(aOther.m_uiHandle) {}
    ObjectRefHandle& operator=(const ObjectRefHandle& aOther)
    {
        m_uiHandle = aOther.m_uiHandle;
        return *this;
    }

    uint32_t m_uiHandle;
};

// What the view caster currently points at.
class NiAVObject;
struct ViewCasterData {
    ObjectRefHandle unk00;
    ObjectRefHandle unk04;
    ObjectRefHandle unk08;
    ObjectRefHandle unk0C;
    NiAVObject* pAVObject;
    NiAVObject* pShapeCastAVObject;
    uint32_t uiCollisionGroup;
};

class ViewCasterUpdateEvent;

// A value that may be absent.
template <class T>
class BSTOptional {
public:
    bool HasValue() const { return m_bHasValue; }
    T& GetValue() { return m_Value; }

    void SetValue(T&& aValue)
    {
        if (m_bHasValue) {
            m_Value = aValue;
        } else {
            new (&m_Value) T(aValue);
            m_bHasValue = true;
        }
    }

    T m_Value;
    bool m_bHasValue;
};

// Receives an event and keeps the last value it carried.
template <class Event>
class BSTValueEventSink {
public:
    class BSTEventValueData {
    public:
        ViewCasterData m_Data;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
    };

    BSTEventValueData CopyEventData() const;
};

typedef BSTValueEventSink<ViewCasterUpdateEvent>::BSTEventValueData ViewCasterEventValue;

template <>
void BSTOptional<ViewCasterEventValue>::SetValue(ViewCasterEventValue&& aValue);

// The object that owns the view caster's event sink.
struct ViewCasterSinkOwner {
    char unk000[0x3B0];
    BSTValueEventSink<ViewCasterUpdateEvent> m_ViewCasterSink;
};

// The last view caster event value, copied from the sink the first time it is asked for.
struct ViewCasterEventReader {
    const ViewCasterEventValue& GetValue()
    {
        if (!m_Value.HasValue()) {
            ViewCasterEventValue kValue = m_pOwner->m_ViewCasterSink.CopyEventData();
            m_Value.SetValue(static_cast<ViewCasterEventValue&&>(kValue));
        }
        return m_Value.GetValue();
    }

    BSTOptional<ViewCasterEventValue> m_Value;
    ViewCasterSinkOwner* m_pOwner;
};

// Stands for the unnamed function object of the game: gives the view caster data of the reader it was made with.
struct ViewCasterDataGetter {
    ViewCasterData operator()() const { return m_pReader->GetValue().m_Data; }

    ViewCasterEventReader* m_pReader;
};

// A value worked out by a function the first time it is asked for, then kept.
template <class Function>
class BSTCachedCalculation {
public:
    // src: PC_PDB_2019 0x140ac8a30
    ViewCasterData& operator()()
    {
        if (!m_Cache.HasValue()) {
            m_Cache.SetValue(m_Function());
        }
        return m_Cache.GetValue();
    }

    BSTOptional<ViewCasterData> m_Cache;
    Function m_Function;
};

template class BSTCachedCalculation<ViewCasterDataGetter>;
}   // namespace ns_BSTCachedCalculation_lambda_e27444fe_operator_call

// @f4 0x140ac8ad0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_e3d1ba53_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_e3d1ba53_operator_call();
};

uint8_t HUDRolloverModel_lambda_e3d1ba53_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_e3d1ba53_operator_call()
{
    if (!ready) {
        value = HUDRolloverModel_lambda_e3d1ba53_operator_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_e3d1ba53_operator_call

// @f4 0x140ac8b10  bscore/bstcachedcalculation.h:54
// src: reasoned
struct Cached {
    bool value;
    bool computed;
    uint8_t pad[6];
    void* pCapture;
};
struct Flags { bool a; bool b; };
Flags* BSTCachedCalculation_lambda_6888dd3e_operator_call(void* p);
bool& BSTCachedCalculation_lambda_e9b5912b_operator_call(Cached* self)
{
    if (!self->computed) {
        bool result;
        if (BSTCachedCalculation_lambda_6888dd3e_operator_call(self->pCapture)->b && BSTCachedCalculation_lambda_6888dd3e_operator_call(self->pCapture)->a)
            result = true;
        else
            result = false;
        self->value = result;
        if (!self->computed)
            self->computed = true;
    }
    return self->value;
}

// @f4 0x140ac8b60  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_ea3ec669_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_ea3ec669_operator_call();
};

uint8_t HUDRolloverModel_lambda_ea3ec669_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_ea3ec669_operator_call()
{
    if (!ready) {
        value = HUDRolloverModel_lambda_ea3ec669_operator_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_ea3ec669_operator_call

// @f4 0x140ac8ba0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_ea7887a4_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_ea7887a4_operator_call();
};

uint8_t HUDRolloverModel_lambda_ea7887a4_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_ea7887a4_operator_call()
{
    if (!ready) {
        value = HUDRolloverModel_lambda_ea7887a4_operator_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_ea7887a4_operator_call

// @f4 0x140ac8be0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_eb2c4bf4_operator_call {
extern void* pPlayer_2;
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void* BSTCachedCalculation_lambda_d824e8ea_operator_call(void* source);
extern bool BGSEntryPoint_HandleEntryPoint(uint32_t entryPoint, void* actor, ...);
extern void MemoryManager_UpdateInitState(char* buffer, uint32_t* initFence);
extern void MemoryManager_Deallocate(char* buffer, void* ptr, bool aligned);

inline void FreeStringBuffer(void* ptr) {
    if (ptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, false);
    }
}

struct BSStringT {
    char* data;
    uint16_t length;
    uint16_t capacity;

    BSStringT() : data(0), length(0), capacity(0) {}
    BSStringT(BSStringT&& other)
        : length(other.length), capacity(other.capacity) {
        data = other.data;
    }
};

struct CachedCalculation {
    BSStringT value;
    bool hasValue;
    void* source;

    BSStringT& operator()();
};

// src: PC_PDB_2019 0x140ac8be0
BSStringT& CachedCalculation::operator()() {
    if (!hasValue) {
        void* resolved = BSTCachedCalculation_lambda_d824e8ea_operator_call(source);

        BSStringT temp;
        temp.data = 0;
        temp.length = 0;
        temp.capacity = 0;

        BGSEntryPoint_HandleEntryPoint(0x51, pPlayer_2, resolved, &temp);

        if (hasValue) {
            std::swap(temp.data, value.data);
            std::swap(temp.length, value.length);
            std::swap(temp.capacity, value.capacity);
            FreeStringBuffer(temp.data);
        } else {
            new (&value) BSStringT(std::move(temp));
            hasValue = true;
        }
    }
    return value;
}
}   // namespace ns_BSTCachedCalculation_lambda_eb2c4bf4_operator_call

// @f4 0x140ac8dc0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_ec15795b_operator_call {
struct Provider1Arg {
    uint64_t unk00;
};

struct Provider1 {
    uint8_t value;
    uint8_t computed;
    Provider1Arg arg;
};

struct EventData {
    uint32_t unk00;
};

struct Provider2 {
    uint32_t value;
    uint8_t computed;
    void* arg;
};

struct Provider3Result {
    const char* text;
};

struct BSString {
    char* data;
    uint16_t length;
    uint16_t capacity;
};

struct Args {
    Provider1* first;
    Provider2* second;
    void* third;
};

struct CachedCalculation {
    BSString value;
    uint8_t initialized;
    Args* args;
};

extern "C" {
extern char str_OnDeleteExtra[0x10];
extern char MemoryManager_Instance_minus_10[0x10];
extern char cbuffer_1136[0x10];
char HUDRolloverModel_lambda_34357358_operator_call(Provider1Arg* arg);
const EventData& BSTCachedCalculation_lambda_17c8e172_operator_call(void* arg);
Provider3Result* BSTCachedCalculation_lambda_9752f469_operator_call(void* provider);
BSString& BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(BSString* str, const char* suffix);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* block, int freeAll);
}

const BSString& BSTCachedCalculation_lambda_ec15795b_operator_call(CachedCalculation* self)
{
    if (!self->initialized) {
        BSString result;
        char* newData = 0;
        Args* args = self->args;
        (&result.data)[0] = 0;
        uint16_t newLength = 0;
        Provider1* __restrict first = args->first;
        ((uint32_t*)&result.length)[0] = 0;
        uint16_t newCapacity = 0;

        if (!first->computed) {
            first->value = HUDRolloverModel_lambda_34357358_operator_call(&first->arg);
            if (!first->computed)
                first->computed = 1;
        }

        if (first->value) {
            Provider2* second = args->second;
            if (!second->computed) {
                second->value = BSTCachedCalculation_lambda_17c8e172_operator_call(second->arg).unk00;
                if (!second->computed)
                    second->computed = 1;
            }
            if (second->value == 1) {
                auto thirdArg = args->third;
                Provider3Result* third = BSTCachedCalculation_lambda_9752f469_operator_call(thirdArg);
                auto text = third->text;
                const char* suffix = third->text != 0 ? text : (char*)(str_OnDeleteExtra + 0x10);
                BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(&result, suffix);
                newCapacity = result.capacity;
                newLength = result.length;
                newData = result.data;
            }
        }

        if (self->initialized) {
            char* old = self->value.data;
            self->value.data = newData;
            (&self->value.length)[0] = newLength;
            (&self->value.capacity)[0] = newCapacity;
            if (old != 0) {
                if (*(int32_t*)(cbuffer_1136 + 0x10) != 2)
                    MemoryManager_UpdateInitState((void*)(MemoryManager_Instance_minus_10 + 0x10), (int*)(cbuffer_1136 + 0x10));
                MemoryManager_Deallocate((void*)(MemoryManager_Instance_minus_10 + 0x10), old, 0);
            }
        } else {
            (&self->value.length)[0] = newLength;
            (&self->value.capacity)[0] = newCapacity;
            self->value.data = newData;
            self->initialized = 1;
        }
    }

    return self->value;
}
}   // namespace ns_BSTCachedCalculation_lambda_ec15795b_operator_call

// @f4 0x140ac8f00  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_f1836b7b_operator_call {
// src: reasoned name. A bool computed on first use from the object of the inner cache held at +8.
struct LazyObjectTest {
    bool value;              // 00
    bool present;            // 01
    char unk02[6];           // 02
    HeldLazyCache* inner;    // 08
};

CachedObject** BSTCachedCalculation_lambda_074410dc_operator_call(CacheSource* source);  // finds the slot for the source
CachedObject* GetAsActor_TESForm(CachedObject* object);  // resolves what the slot holds

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyObjectTest* cache, bool value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, GetAsActor_TESForm(*BSTCachedCalculation_lambda_074410dc_operator_call(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a lazy cache template). Tests the inner cache's object the first time and
// returns the cache.
LazyObjectTest* BSTCachedCalculation_lambda_f1836b7b_operator_call(LazyObjectTest* test)
{
    if (!test->present) {
        HeldLazyCache* cache = test->inner;
        AssignCached(test, GetCached(cache) != 0);
    }
    return test;
}
}   // namespace ns_BSTCachedCalculation_lambda_f1836b7b_operator_call

// @f4 0x140ac8f70  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_f2190dfd_operator_call {
class Actor {
public:
    virtual void v00();
    virtual float GetValue(void* key);
};

struct PlayerData {
    uint8_t unk00[0x58];
    Actor source;
};

extern PlayerData* pPlayer_2;

struct GlobalKeys {
    uint8_t unk00[0x258];
    void* key;
};

GlobalKeys* BSTSingletonImplicit_ActorValue_QInstance();

struct CachedFlag {
    CachedFlag* BSTCachedCalculation_lambda_f2190dfd_operator_call();

    bool value;
    bool initialized;
};

// Lazily computes whether the player's value is positive.
CachedFlag* CachedFlag::BSTCachedCalculation_lambda_f2190dfd_operator_call() {
    if (!initialized) {
        PlayerData* player = pPlayer_2;
        void* key = BSTSingletonImplicit_ActorValue_QInstance()->key;
        value = player->source.GetValue(key) > 0.0f;
        if (!initialized) {
            initialized = true;
        }
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_f2190dfd_operator_call

// @f4 0x140ac8fd0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_f242fd34_operator_call {
class CacheSource;

// src: reasoned name. What the lookup returns; the cached value is its field at +0x8.
struct CacheRecord_8 {
    char unk00[0x8];
    uint32_t field;  // 8
};

CacheRecord_8* BSTCachedCalculation_lambda_e27444fe_operator_call(CacheSource* source);  // finds the record for the source

// src: reasoned name. A value cached from the record of the source held at +8.
struct CachedFieldU32_8 {
    uint32_t value;  // 00
    bool present;    // 04
    char unk05[3];
    CacheSource* source;  // 08

    // Stores the value, constructing it when the cache was empty (an optional-style assignment).
    void Assign(const uint32_t& value)
    {
        if (present) {
            this->value = value;
        } else {
            this->value = value;
            present = true;
        }
    }
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedFieldU32_8* cache, const uint32_t& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Reads the record's field the first time and returns
// the cache.
CachedFieldU32_8* BSTCachedCalculation_lambda_f242fd34_operator_call(CachedFieldU32_8* cache)
{
    if (!cache->present) {
        AssignCached(cache, BSTCachedCalculation_lambda_e27444fe_operator_call(cache->source)->field);
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_f242fd34_operator_call

// @f4 0x140ac9010  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_f36bc0b5_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_f36bc0b5_operator_call();
};

uint8_t HUDRolloverModel_lambda_f36bc0b5_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_f36bc0b5_operator_call()
{
    if (!ready) {
        value = HUDRolloverModel_lambda_f36bc0b5_operator_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_f36bc0b5_operator_call

// @f4 0x140ac9050  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_f4087031_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_f4087031_operator_call();
};

uint8_t HUDRolloverModel_lambda_f4087031_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_f4087031_operator_call()
{
    if (!ready) {
        value = HUDRolloverModel_lambda_f4087031_operator_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_f4087031_operator_call

// @f4 0x140ac9090  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_f869deba_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_f869deba_operator_call();
};

uint8_t HUDRolloverModel_lambda_f869deba_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_f869deba_operator_call()
{
    if (!ready) {
        value = HUDRolloverModel_lambda_f869deba_operator_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_f869deba_operator_call

// @f4 0x140ac90d0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_f9cf8c49_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_f9cf8c49_operator_call();
};

uint8_t HUDRolloverModel_lambda_f9cf8c49_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_f9cf8c49_operator_call()
{
    if (!ready) {
        value = HUDRolloverModel_lambda_f9cf8c49_operator_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_f9cf8c49_operator_call

// @f4 0x140ac9140  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_fb0c2852_operator_call {
class LazyGlobalSource;

extern LazyGlobalSource* pPlayer_2;  // the object the value comes from

uint8_t Actor_IsOnMount(LazyGlobalSource* source);  // computes the value

// src: reasoned name. A value computed once from the global source, and whether it has been.
struct LazyGlobalValue_u8_1 {
    uint8_t value;  // 00
    bool present;  // 1
};

// Stores the value, constructing it when the cache was empty (an optional-style assignment).
inline void AssignCached(LazyGlobalValue_u8_1* cache, uint8_t const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
LazyGlobalValue_u8_1* BSTCachedCalculation_lambda_fb0c2852_operator_call(LazyGlobalValue_u8_1* cache)
{
    if (!cache->present) {
        AssignCached(cache, Actor_IsOnMount(pPlayer_2));
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_fb0c2852_operator_call

// @f4 0x140ac9180  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_fc351500_operator_call {
class LazySource;
class LazyGlobalOwner;
extern LazyGlobalOwner* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;  // the object asked

bool BSInputEnableManager_OtherEventEnabled(LazyGlobalOwner* owner, uint32_t which);  // the test

// src: reasoned name. A value computed on first use, and whether it has been.
struct LazyFlag_1_b {
    bool value;  // 00
    bool present;  // 1
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyFlag_1_b* cache, bool value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
LazyFlag_1_b* BSTCachedCalculation_lambda_fc351500_operator_call(LazyFlag_1_b* cache)
{
    if (!cache->present) {
        AssignCached(cache, BSInputEnableManager_OtherEventEnabled(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, 2));
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_fc351500_operator_call

// @f4 0x140ac91c0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_ffd5fc98_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_ffd5fc98_operator_call();
};

uint8_t HUDRolloverModel_lambda_ffd5fc98_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_ffd5fc98_operator_call()
{
    if (!ready) {
        value = HUDRolloverModel_lambda_ffd5fc98_operator_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_ffd5fc98_operator_call

// @f4 0x140ac9210
namespace ns_BSStringT_char_1_DynamicMemoryManagementPol_scalar_deleting_dtor {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    void* head;
};

extern "C" Cls* BSStringT_char_1_DynamicMemoryManagementPol_scalar_deleting_dtor(Cls* self, uint32_t flags)
{
    void* node = self->head;
    if (node != nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
        self->head = nullptr;
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSStringT_char_1_DynamicMemoryManagementPol_scalar_deleting_dtor

// @f4 0x140ac92b0
namespace ns_BSTEventSink_AutoLoadDoorRolloverEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct AutoLoadDoorRolloverEvent;

// src: RTTI (BSTEventSink<AutoLoadDoorRolloverEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_AutoLoadDoorRolloverEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<AutoLoadDoorRolloverEvent>::BSTEventSink_AutoLoadDoorRolloverEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_AutoLoadDoorRolloverEvent_scalar_deleting_dtor

// @f4 0x140ac9300
namespace ns_BSTEventSink_HUDReinitializedEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct HUDReinitializedEvent;

// src: RTTI (BSTEventSink<HUDReinitializedEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_HUDReinitializedEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<HUDReinitializedEvent>::BSTEventSink_HUDReinitializedEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_HUDReinitializedEvent_scalar_deleting_dtor

// @f4 0x140ac9350
namespace ns_BSTEventSink_PickRefStateChangedEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct PickRefStateChangedEvent;

// src: RTTI (BSTEventSink<PickRefStateChangedEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_PickRefStateChangedEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<PickRefStateChangedEvent>::BSTEventSink_PickRefStateChangedEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_PickRefStateChangedEvent_scalar_deleting_dtor

// @f4 0x140ac93a0
namespace ns_BSTEventSink_TESCommandModeEnterEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESCommandModeEnterEvent;

// src: RTTI (BSTEventSink<TESCommandModeEnterEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_TESCommandModeEnterEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TESCommandModeEnterEvent>::BSTEventSink_TESCommandModeEnterEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_TESCommandModeEnterEvent_scalar_deleting_dtor

// @f4 0x140ac93f0
namespace ns_BSTEventSink_TESCommandModeExitEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESCommandModeExitEvent;

// src: RTTI (BSTEventSink<TESCommandModeExitEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_TESCommandModeExitEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TESCommandModeExitEvent>::BSTEventSink_TESCommandModeExitEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_TESCommandModeExitEvent_scalar_deleting_dtor

// @f4 0x140ac9440
namespace ns_BSTEventSink_scalar_deleting_dtor_HUDCommmandModeEvent {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTEventSink_BSTValueRequestEvent_HUDCommmandModeEvent_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTEventSink_scalar_deleting_dtor_HUDCommmandModeEvent(void** self, uint32_t flags) {
    *self = BSTEventSink_BSTValueRequestEvent_HUDCommmandModeEvent_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTEventSink_scalar_deleting_dtor_HUDCommmandModeEvent

// @f4 0x140ac9490
namespace ns_BSTEventSink_scalar_deleting_dtor_HUDRolloverIsCrime {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTEventSink_BSTValueRequestEvent_HUDRolloverIsCrime_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTEventSink_scalar_deleting_dtor_HUDRolloverIsCrime(void** self, uint32_t flags) {
    *self = BSTEventSink_BSTValueRequestEvent_HUDRolloverIsCrime_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTEventSink_scalar_deleting_dtor_HUDRolloverIsCrime

// @f4 0x140ac94e0
namespace ns_BSTEventSink_scalar_deleting_dtor_HUDRolloverStateEvent {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const BSTEventSink_BSTValueRequestEvent_HUDRolloverStateEvent_vftable[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink {
    const void* const* vftable;

    EventSink* BSTEventSink_scalar_deleting_dtor_HUDRolloverStateEvent(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink* EventSink::BSTEventSink_scalar_deleting_dtor_HUDRolloverStateEvent(uint32_t flags)
{
    vftable = BSTEventSink_BSTValueRequestEvent_HUDRolloverStateEvent_vftable;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTEventSink_scalar_deleting_dtor_HUDRolloverStateEvent

// @f4 0x140ac9530
namespace ns_BSTEventSink_scalar_deleting_dtor_PlayerActivatePickRefEvent {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTEventSink_BSTValueRequestEvent_PlayerActivatePickRefEvent_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTEventSink_scalar_deleting_dtor_PlayerActivatePickRefEvent(void** self, uint32_t flags) {
    *self = BSTEventSink_BSTValueRequestEvent_PlayerActivatePickRefEvent_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTEventSink_scalar_deleting_dtor_PlayerActivatePickRefEvent

// @f4 0x140ac9580
namespace ns_BSTEventSink_scalar_deleting_dtor_PlayerCrosshairModeEvent {
extern const unsigned char BSTEventSink_BSTValueRequestEvent_PlayerCrosshairModeEvent_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

void MemoryManager_Deallocate(unsigned char* cbuffer, void* block, bool aligned);  // MemoryManager::Deallocate  // src: PDB 1.10.155
void MemoryManager_UpdateInitState(unsigned char* cbuffer, unsigned* fence);            // MemoryManager::UpdateInitState  // src: PDB 1.10.155

// BSTEventSink<BSTValueRequestEvent<PlayerCrosshairModeEvent>>  // src: PDB 1.10.155
struct BSTEventSinkPlayerCrosshairMode
{
    const unsigned char* vftable;  // +0x00
};

// `scalar deleting destructor'  // src: PDB 1.10.155
BSTEventSinkPlayerCrosshairMode* BSTEventSink_scalar_deleting_dtor_PlayerCrosshairModeEvent(BSTEventSinkPlayerCrosshairMode* self, int flags)
{
    self->vftable = BSTEventSink_BSTValueRequestEvent_PlayerCrosshairModeEvent_vftable;
    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSTEventSink_scalar_deleting_dtor_PlayerCrosshairModeEvent

// @f4 0x140ac95d0
namespace ns_BSTEventSink_CompanionMenuEnabled_scalar_deleting_dtor {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}


// Receiver of events of one type.
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

// Sink for companion-menu-enabled events, seen through its deleting destructor.
class CompanionMenuEnabledSink : public BSTEventSink<CompanionMenuEnabled>
{
public:
    CompanionMenuEnabledSink* BSTEventSink_CompanionMenuEnabled_scalar_deleting_dtor(uint32_t flags);
};

// Deleting destructor: runs the sink destructor and frees the object when asked to.
CompanionMenuEnabledSink* CompanionMenuEnabledSink::BSTEventSink_CompanionMenuEnabled_scalar_deleting_dtor(uint32_t flags)
{
    this->BSTEventSink<CompanionMenuEnabled>::~BSTEventSink();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_BSTEventSink_CompanionMenuEnabled_scalar_deleting_dtor

// @f4 0x140ac9620
namespace ns_BSTEventSink_InventoryUpdateEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class InventoryUpdateEvent;

// src: RTTI (BSTEventSink<InventoryUpdateEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_InventoryUpdateEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<InventoryUpdateEvent>::BSTEventSink_InventoryUpdateEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_InventoryUpdateEvent_scalar_deleting_dtor

// @f4 0x140ac9670
namespace ns_BSTEventSink_PlayerCommandTypeEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class PlayerCommandTypeEvent;

// src: RTTI (BSTEventSink<PlayerCommandTypeEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_PlayerCommandTypeEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<PlayerCommandTypeEvent>::BSTEventSink_PlayerCommandTypeEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_PlayerCommandTypeEvent_scalar_deleting_dtor

// @f4 0x140ac96c0
namespace ns_BSTEventSink_QuickContainerStateRequiresUpdate_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class QuickContainerStateRequiresUpdate;

// src: RTTI (BSTEventSink<QuickContainerStateRequiresUpdate>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_QuickContainerStateRequiresUpdate_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<QuickContainerStateRequiresUpdate>::BSTEventSink_QuickContainerStateRequiresUpdate_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_QuickContainerStateRequiresUpdate_scalar_deleting_dtor

// @f4 0x140ac9710
namespace ns_BSTEventSink_RolloverSuppressedEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (BSTEventSink<RolloverSuppressedEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_RolloverSuppressedEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<RolloverSuppressedEvent>::BSTEventSink_RolloverSuppressedEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_RolloverSuppressedEvent_scalar_deleting_dtor

// @f4 0x140ac9760
namespace ns_BSTOptional_BGSLocalizedString_scalar_deleting_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, Object*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedStringCS_dtor(Object*, int);

Object* BSTOptional_BGSLocalizedString_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->m8 != 0)
    {
        BSFixedStringCS_dtor(apArg1, apArg2);
        apArg1->m8 = 0;
    }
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
}   // namespace ns_BSTOptional_BGSLocalizedString_scalar_deleting_dtor

// @f4 0x140ac97c0
namespace ns_BSTValueEventSink_AutoLoadDoorRolloverEvent_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned char m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

extern Object2* BSTSingletonSDMBase_pinstanceS_EventSource_AutoLoadDoorRolloverEvent;
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSTEventSink_AutoLoadDoorRolloverEvent_vftable[];
extern unsigned char BSTValueEventSink_AutoLoadDoorRolloverEvent_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BSTEventSource_AutoLoadDoorRolloverEvent_UnregisterSink(void*, void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedStringCS_dtor(void*);

void* BSTValueEventSink_AutoLoadDoorRolloverEvent_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = BSTValueEventSink_AutoLoadDoorRolloverEvent_vftable;
    if (BSTSingletonSDMBase_pinstanceS_EventSource_AutoLoadDoorRolloverEvent != 0)
    {
        BSTEventSource_AutoLoadDoorRolloverEvent_UnregisterSink(&BSTSingletonSDMBase_pinstanceS_EventSource_AutoLoadDoorRolloverEvent->m10, apArg1);
    }
    if (apArg1->m18 != 0)
    {
        BSFixedStringCS_dtor(&apArg1->m10);
        apArg1->m18 = 0;
    }
    apArg1->m0 = BSTEventSink_AutoLoadDoorRolloverEvent_vftable;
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
}   // namespace ns_BSTValueEventSink_AutoLoadDoorRolloverEvent_scalar_deleting_dtor

// @f4 0x140ac9850
namespace ns_BSTValueEventSink_HUDReinitializedEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: RTTI (BSTValueEventSink<Event>, a BSTEventSink<Event>): a sink that keeps the latest value it was sent and
// takes itself off the value source when destroyed (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    ~BSTValueEventSink();
    uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source);

    Event value;    // 08
    bool hasValue;  // 09
};

// src: RTTI (HUDReinitializedEvent): the event; its value is one byte.
struct HUDReinitializedEvent {
    uint8_t value;
};

extern BSTValueEventSourceSingleton<HUDReinitializedEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_HUDReinitializedEvent;  // the event's value source

void BSTEventSource_HUDReinitializedEvent_UnregisterSink(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<HUDReinitializedEvent>::~BSTValueEventSink()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDReinitializedEvent) {
        BSTEventSource_HUDReinitializedEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_HUDReinitializedEvent->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<HUDReinitializedEvent>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<HUDReinitializedEvent>* BSTValueEventSink_HUDReinitializedEvent_scalar_deleting_dtor(BSTValueEventSink<HUDReinitializedEvent>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<HUDReinitializedEvent>::~BSTValueEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace ns_BSTValueEventSink_HUDReinitializedEvent_scalar_deleting_dtor

// @f4 0x140ac98e0
namespace ns_BSTValueEventSink_PickRefStateChangedEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: RTTI (BSTValueEventSink<Event>, a BSTEventSink<Event>): a sink that keeps the latest value it was sent and
// takes itself off the value source when destroyed (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    ~BSTValueEventSink();
    uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source);

    Event value;    // 08
    bool hasValue;  // 09
};

// src: RTTI (PickRefStateChangedEvent): the event; its value is one byte.
struct PickRefStateChangedEvent {
    uint8_t value;
};

extern BSTValueEventSourceSingleton<PickRefStateChangedEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent;  // the event's value source

void BSTEventSource_PickRefStateChangedEvent_UnregisterSink(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<PickRefStateChangedEvent>::~BSTValueEventSink()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent) {
        BSTEventSource_PickRefStateChangedEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<PickRefStateChangedEvent>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<PickRefStateChangedEvent>* BSTValueEventSink_PickRefStateChangedEvent_scalar_deleting_dtor(BSTValueEventSink<PickRefStateChangedEvent>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<PickRefStateChangedEvent>::~BSTValueEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace ns_BSTValueEventSink_PickRefStateChangedEvent_scalar_deleting_dtor

// @f4 0x140ac9970
namespace ns_BSTValueEventSink_CompanionMenuEnabled_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: RTTI (BSTValueEventSink<Event>, a BSTEventSink<Event>): a sink that keeps the latest value it was sent and
// takes itself off the value source when destroyed (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    ~BSTValueEventSink();
    uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source);

    Event value;    // 08
    bool hasValue;  // 09
};

// src: RTTI (CompanionMenuEnabled): the event; its value is one byte.
class CompanionMenuEnabled {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<CompanionMenuEnabled>* BSTSingletonSDMBase_pinstanceS_EventSource_CompanionMenuEnabled;  // the event's value source

void BSTEventSource_CompanionMenuEnabled_UnregisterSink(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<CompanionMenuEnabled>::~BSTValueEventSink()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_CompanionMenuEnabled) {
        BSTEventSource_CompanionMenuEnabled_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_CompanionMenuEnabled->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<CompanionMenuEnabled>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<CompanionMenuEnabled>* BSTValueEventSink_CompanionMenuEnabled_scalar_deleting_dtor(BSTValueEventSink<CompanionMenuEnabled>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<CompanionMenuEnabled>::~BSTValueEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace ns_BSTValueEventSink_CompanionMenuEnabled_scalar_deleting_dtor

// @f4 0x140ac9a00
namespace ns_BSTValueEventSink_InventoryUpdateEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: RTTI (BSTValueEventSink<Event>, a BSTEventSink<Event>): a sink that keeps the latest value it was sent and
// takes itself off the value source when destroyed (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    ~BSTValueEventSink();
    uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source);

    Event value;    // 08
    bool hasValue;  // 09
};

// src: RTTI (InventoryUpdateEvent): the event; its value is four bytes.
class InventoryUpdateEvent {
public:
    uint32_t value;
};

extern BSTValueEventSourceSingleton<InventoryUpdateEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_InventoryUpdateEvent;  // the event's value source

void BSTEventSource_InventoryUpdateEvent_UnregisterSink(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<InventoryUpdateEvent>::~BSTValueEventSink()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_InventoryUpdateEvent) {
        BSTEventSource_InventoryUpdateEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_InventoryUpdateEvent->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<InventoryUpdateEvent>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<InventoryUpdateEvent>* BSTValueEventSink_InventoryUpdateEvent_scalar_deleting_dtor(BSTValueEventSink<InventoryUpdateEvent>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<InventoryUpdateEvent>::~BSTValueEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace ns_BSTValueEventSink_InventoryUpdateEvent_scalar_deleting_dtor

// @f4 0x140ac9a90
namespace ns_BSTValueEventSink_PlayerCommandTypeEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: RTTI (BSTValueEventSink<Event>, a BSTEventSink<Event>): a sink that keeps the latest value it was sent and
// takes itself off the value source when destroyed (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    ~BSTValueEventSink();
    uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source);

    Event value;    // 08
    bool hasValue;  // 09
};

// src: RTTI (PlayerCommandTypeEvent): the event; its value is four bytes.
class PlayerCommandTypeEvent {
public:
    uint32_t value;
};

extern BSTValueEventSourceSingleton<PlayerCommandTypeEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCommandTypeEvent;  // the event's value source

void BSTEventSource_PlayerCommandTypeEvent_UnregisterSink(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<PlayerCommandTypeEvent>::~BSTValueEventSink()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCommandTypeEvent) {
        BSTEventSource_PlayerCommandTypeEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCommandTypeEvent->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<PlayerCommandTypeEvent>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<PlayerCommandTypeEvent>* BSTValueEventSink_PlayerCommandTypeEvent_scalar_deleting_dtor(BSTValueEventSink<PlayerCommandTypeEvent>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<PlayerCommandTypeEvent>::~BSTValueEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace ns_BSTValueEventSink_PlayerCommandTypeEvent_scalar_deleting_dtor

// @f4 0x140ac9b20
namespace ns_BSTValueEventSink_QuickContainerStateRequiresUpdate_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: RTTI (BSTValueEventSink<Event>, a BSTEventSink<Event>): a sink that keeps the latest value it was sent and
// takes itself off the value source when destroyed (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    ~BSTValueEventSink();
    uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source);

    Event value;    // 08
    bool hasValue;  // 09
};

// src: RTTI (QuickContainerStateRequiresUpdate): the event; its value is one byte.
class QuickContainerStateRequiresUpdate {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<QuickContainerStateRequiresUpdate>* BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateRequiresUpdate;  // the event's value source

void BSTEventSource_QuickContainerStateRequiresUpdate_UnregisterSink(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<QuickContainerStateRequiresUpdate>::~BSTValueEventSink()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateRequiresUpdate) {
        BSTEventSource_QuickContainerStateRequiresUpdate_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateRequiresUpdate->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<QuickContainerStateRequiresUpdate>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<QuickContainerStateRequiresUpdate>* BSTValueEventSink_QuickContainerStateRequiresUpdate_scalar_deleting_dtor(BSTValueEventSink<QuickContainerStateRequiresUpdate>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<QuickContainerStateRequiresUpdate>::~BSTValueEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace ns_BSTValueEventSink_QuickContainerStateRequiresUpdate_scalar_deleting_dtor

// @f4 0x140ac9bb0
namespace ns_BSTValueEventSink_RolloverSuppressedEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: RTTI (BSTValueEventSink<Event>, a BSTEventSink<Event>): a sink that keeps the latest value it was sent and
// takes itself off the value source when destroyed (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    ~BSTValueEventSink();
    uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source);

    Event value;    // 08
    bool hasValue;  // 09
};

extern BSTValueEventSourceSingleton<RolloverSuppressedEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_RolloverSuppressedEvent;  // the event's value source

void BSTEventSource_RolloverSuppressedEvent_UnregisterSink(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<RolloverSuppressedEvent>::~BSTValueEventSink()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_RolloverSuppressedEvent) {
        BSTEventSource_RolloverSuppressedEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_RolloverSuppressedEvent->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<RolloverSuppressedEvent>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<RolloverSuppressedEvent>* BSTValueEventSink_RolloverSuppressedEvent_scalar_deleting_dtor(BSTValueEventSink<RolloverSuppressedEvent>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<RolloverSuppressedEvent>::~BSTValueEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace ns_BSTValueEventSink_RolloverSuppressedEvent_scalar_deleting_dtor

// @f4 0x140ac9c40
namespace ns_BSTValueEventSource_HUDCommmandModeEvent_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTValueEventSource_HUDCommmandModeEvent_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSource_HUDCommmandModeEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTValueEventSource_HUDCommmandModeEvent_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTValueEventSource_HUDCommmandModeEvent_scalar_deleting_dtor

// @f4 0x140ac9ca0
namespace ns_BSTValueEventSource_HUDRolloverIsCrime_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTValueEventSource_HUDRolloverIsCrime_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSource_HUDRolloverIsCrime_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTValueEventSource_HUDRolloverIsCrime_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTValueEventSource_HUDRolloverIsCrime_scalar_deleting_dtor

// @f4 0x140ac9d00
namespace ns_BSTValueEventSource_HUDRolloverStateEvent_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTValueEventSource_HUDRolloverStateEvent_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSource_HUDRolloverStateEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTValueEventSource_HUDRolloverStateEvent_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTValueEventSource_HUDRolloverStateEvent_scalar_deleting_dtor

// @f4 0x140ac9d60
namespace ns_BSTValueEventSource_PlayerActivatePickRefEvent_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTValueEventSource_PlayerActivatePickRefEvent_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSource_PlayerActivatePickRefEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTValueEventSource_PlayerActivatePickRefEvent_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTValueEventSource_PlayerActivatePickRefEvent_scalar_deleting_dtor

// @f4 0x140ac9dc0
namespace ns_BSTValueEventSource_PlayerCrosshairModeEvent_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTValueEventSource_PlayerCrosshairModeEvent_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSource_PlayerCrosshairModeEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTValueEventSource_PlayerCrosshairModeEvent_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTValueEventSource_PlayerCrosshairModeEvent_scalar_deleting_dtor

// @f4 0x140ac9e20
namespace ns_BSTGlobalEvent_EventSource_HUDCommmandModeEvent_scalar_deleting_dtor {
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_HUDCommmandModeEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_HUDCommmandModeEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfHUDCommmandModeEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfHUDCommmandModeEvent(void* object, uint32_t flags) {
    BSTEventSource_HUDCommmandModeEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_HUDCommmandModeEvent = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_HUDCommmandModeEvent_scalar_deleting_dtor

// @f4 0x140ac9e90
namespace ns_BSTGlobalEvent_EventSource_HUDReinitializedEvent_scalar_deleting_dtor {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_HUDReinitializedEvent;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    LocalEventSource* BSTGlobalEvent_EventSource_HUDReinitializedEvent_scalar_deleting_dtor(uint32_t flags);
};
// BSTEventSource destructor.
void BSTEventSource_HUDReinitializedEvent_dtor(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
LocalEventSource* LocalEventSource::BSTGlobalEvent_EventSource_HUDReinitializedEvent_scalar_deleting_dtor(uint32_t flags)
{
    BSTEventSource_HUDReinitializedEvent_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_HUDReinitializedEvent = NULL;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTGlobalEvent_EventSource_HUDReinitializedEvent_scalar_deleting_dtor

// @f4 0x140ac9f00
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_BSTValueRequestEvent_AutoLoadDoorRolloverEvent {
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_AutoLoadDoorRolloverEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_BSTValueRequestEvent_AutoLoadDoorRolloverEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventAutoLoadDoorRolloverEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventAutoLoadDoorRolloverEvent(void* object, uint32_t flags) {
    BSTEventSource_BSTValueRequestEvent_AutoLoadDoorRolloverEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_AutoLoadDoorRolloverEvent = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_BSTValueRequestEvent_AutoLoadDoorRolloverEvent

// @f4 0x140ac9f70
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_HUDCommmandModeEvent {
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDCommmandModeEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_BSTValueRequestEvent_HUDCommmandModeEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventHUDCommmandModeEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventHUDCommmandModeEvent(void* object, uint32_t flags) {
    BSTEventSource_BSTValueRequestEvent_HUDCommmandModeEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDCommmandModeEvent = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_HUDCommmandModeEvent

// @f4 0x140ac9fe0
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_HUDReinitializedEvent {
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDReinitializedEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_BSTValueRequestEvent_HUDReinitializedEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventHUDReinitializedEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventHUDReinitializedEvent(void* object, uint32_t flags) {
    BSTEventSource_BSTValueRequestEvent_HUDReinitializedEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDReinitializedEvent = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_HUDReinitializedEvent

// @f4 0x140aca050
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_PickRefStateChangedEvent {
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PickRefStateChangedEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_BSTValueRequestEvent_PickRefStateChangedEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventPickRefStateChangedEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventPickRefStateChangedEvent(void* object, uint32_t flags) {
    BSTEventSource_BSTValueRequestEvent_PickRefStateChangedEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PickRefStateChangedEvent = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_PickRefStateChangedEvent

// @f4 0x140aca0c0
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_CompanionMenuEnabled {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CompanionMenuEnabled;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    LocalEventSource* BSTGlobalEvent_EventSource_scalar_deleting_dtor_CompanionMenuEnabled(uint32_t flags);
};
// BSTEventSource destructor.
void BSTEventSource_BSTValueRequestEvent_CompanionMenuEnabled_dtor(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
LocalEventSource* LocalEventSource::BSTGlobalEvent_EventSource_scalar_deleting_dtor_CompanionMenuEnabled(uint32_t flags)
{
    BSTEventSource_BSTValueRequestEvent_CompanionMenuEnabled_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CompanionMenuEnabled = NULL;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_CompanionMenuEnabled

// @f4 0x140aca130
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_InventoryUpdateEvent {
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_InventoryUpdateEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_BSTValueRequestEvent_InventoryUpdateEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventInventoryUpdateEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventInventoryUpdateEvent(void* object, uint32_t flags) {
    BSTEventSource_BSTValueRequestEvent_InventoryUpdateEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_InventoryUpdateEvent = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_InventoryUpdateEvent

// @f4 0x140aca1a0
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_PlayerCommandTypeEvent {
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCommandTypeEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_BSTValueRequestEvent_PlayerCommandTypeEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventPlayerCommandTypeEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventPlayerCommandTypeEvent(void* object, uint32_t flags) {
    BSTEventSource_BSTValueRequestEvent_PlayerCommandTypeEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCommandTypeEvent = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_PlayerCommandTypeEvent

// @f4 0x140aca210
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_BSTValueRequestEvent_QuickContainerStateRequiresUpdate {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateRequiresUpdate> >::`scalar deleting destructor'  // src: PDB 1.10.155

extern const void* BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];        // vftable restored on this source
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateRequiresUpdate;                // singleton instance pointer
extern unsigned char MemoryManager_Instance_cbuffer[];      // MemoryManager allocation buffer
extern unsigned MemoryManager_Instance_uiinitFence;             // MemoryManager init fence

void __fastcall BSTEventSource_dtor_QuickContainerStateRequiresUpdate(void* base);                            // BSTEventSource<...>::~BSTEventSource  // src: PDB 1.10.155
void __fastcall MemoryManager_UpdateInitState(void* buffer, void* fence);             // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void __fastcall MemoryManager_Deallocate(void* buffer, void* ptr, bool zero);    // MemoryManager::Deallocate  // src: PDB 1.10.155

// vftable at offset 0, base subobject at offset 0x10  // src: PDB 1.10.155
struct EventSource_QuickContainerStateRequiresUpdate {
    void* __vftable;
    char pad_0x8[0x8];
};

void* __fastcall BSTGlobalEvent_EventSource_scalar_deleting_dtor_QuickContainerStateRequiresUpdate(EventSource_QuickContainerStateRequiresUpdate* thisPtr, int flags)
{
    BSTEventSource_dtor_QuickContainerStateRequiresUpdate((void*)((uintptr_t)thisPtr + 0x10));
    thisPtr->__vftable = (void*)&BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateRequiresUpdate = nullptr;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, thisPtr, false);
    }
    return thisPtr;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_BSTValueRequestEvent_QuickContainerStateRequiresUpdate

// @f4 0x140aca280
namespace ns_BSTGlobalEvent_EventSource_InventoryUpdateEvent_scalar_deleting_dtor {
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_InventoryUpdateEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_InventoryUpdateEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfInventoryUpdateEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfInventoryUpdateEvent(void* object, uint32_t flags) {
    BSTEventSource_InventoryUpdateEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_InventoryUpdateEvent = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_InventoryUpdateEvent_scalar_deleting_dtor

// @f4 0x140aca2f0
namespace ns_BSTGlobalEvent_EventSource_PipboyLightEvent_scalar_deleting_dtor {
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_PipboyLightEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_PipboyLightEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfPipboyLightEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfPipboyLightEvent(void* object, uint32_t flags) {
    BSTEventSource_PipboyLightEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_PipboyLightEvent = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_PipboyLightEvent_scalar_deleting_dtor

// @f4 0x140aca360
namespace ns_BSTGlobalEvent_EventSource_PlayerCommandTypeEvent_scalar_deleting_dtor {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCommandTypeEvent;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    LocalEventSource* BSTGlobalEvent_EventSource_PlayerCommandTypeEvent_scalar_deleting_dtor(uint32_t flags);
};
// BSTEventSource destructor.
void BSTEventSource_PlayerCommandTypeEvent_dtor(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
LocalEventSource* LocalEventSource::BSTGlobalEvent_EventSource_PlayerCommandTypeEvent_scalar_deleting_dtor(uint32_t flags)
{
    BSTEventSource_PlayerCommandTypeEvent_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCommandTypeEvent = NULL;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTGlobalEvent_EventSource_PlayerCommandTypeEvent_scalar_deleting_dtor

// @f4 0x140aca3d0
namespace ns_BSTValueEventSink_BSTEventValueData_scalar_deleting_dtor_CompanionMenuEnabled {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct SmallState
{
    uint8_t value;
    bool engaged;

    SmallState* BSTValueEventSink_BSTEventValueData_scalar_deleting_dtor_CompanionMenuEnabled(unsigned int destructionFlags);
};

SmallState* SmallState::BSTValueEventSink_BSTEventValueData_scalar_deleting_dtor_CompanionMenuEnabled(unsigned int destructionFlags)
{
    if (engaged)
        engaged = false;

    if (destructionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTValueEventSink_BSTEventValueData_scalar_deleting_dtor_CompanionMenuEnabled

// @f4 0x140aca420
extern "C" {
void MemoryManager_UpdateInitState(void* a, uint32_t* b);
void MemoryManager_Deallocate(void* a, void* sink, uint32_t c);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

struct Sink {
    uint32_t pad;
    uint8_t initialized;
};

// BSTValueEventSink_BSTEventValueData_scalar_deleting_dtor_MultiActivateUseRolloverEvent: clear the init flag and optionally register the sink.
void* BSTValueEventSink_BSTEventValueData_scalar_deleting_dtor_MultiActivateUseRolloverEvent(Sink* self, uint8_t flags)
{
    if (self->initialized) self->initialized = 0;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}

// @f4 0x140aca470
namespace ns_BSTValueEventSink_BSTEventValueData_scalar_deleting_dtor_RolloverSuppressedEvent {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: reasoned name. A heap object whose only non-trivial member is an optional value with its flag at +0x1.
struct OptionalHolderF1 {
    char unk00[0x1];
    bool present;  // 1
};

// src: reasoned name (the scalar deleting destructor of such an object, written out). Clears the optional's flag
// and returns the memory to the engine heap when bit 0 of flags is set.
OptionalHolderF1* BSTValueEventSink_BSTEventValueData_scalar_deleting_dtor_RolloverSuppressedEvent(OptionalHolderF1* holder, uint32_t flags)
{
    if (holder->present) {
        holder->present = false;
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace ns_BSTValueEventSink_BSTEventValueData_scalar_deleting_dtor_RolloverSuppressedEvent

// @f4 0x140aca4c0
namespace ns_BSTValueEventSink_BSTEventValueData_scalar_deleting_dtor_ViewCasterUpdateEvent {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct Cls {
    uint8_t unk00[0x30];
    uint8_t b30;
    uint8_t unk31[0x7];
    uint8_t b38;
};

extern "C" Cls* BSTValueEventSink_BSTEventValueData_scalar_deleting_dtor_ViewCasterUpdateEvent(Cls* self, uint32_t flags)
{
    if (self->b38 != 0) {
        if (self->b30 != 0) {
            self->b30 = 0;
        }
        self->b38 = 0;
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSTValueEventSink_BSTEventValueData_scalar_deleting_dtor_ViewCasterUpdateEvent

// @f4 0x140aca520
namespace ns_HUDRolloverModel_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void HUDRolloverModel_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDRolloverModel_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    HUDRolloverModel_dtor(apArg1, apArg2);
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
}   // namespace ns_HUDRolloverModel_scalar_deleting_dtor

// @f4 0x140aca580  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_HUDCommmandModeEvent_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_HUDCommmandModeEvent_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_HUDCommmandModeEvent_BSTArrayHeapAllocator_Add

// @f4 0x140aca5e0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_HUDReinitializedEvent_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_HUDReinitializedEvent_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_HUDReinitializedEvent_BSTArrayHeapAllocator_Add

// @f4 0x140aca640  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSTValueRequestEvent_AutoLoadDoorRolloverEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_BSTValueRequestEvent_AutoLoadDoorRolloverEvent(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTValueRequestEvent_AutoLoadDoorRolloverEvent

// @f4 0x140aca6a0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_HUDCommmandModeEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_HUDCommmandModeEvent(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_HUDCommmandModeEvent

// @f4 0x140aca700  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_HUDReinitializedEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_HUDReinitializedEvent(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_HUDReinitializedEvent

// @f4 0x140aca760  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_PickRefStateChangedEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_PickRefStateChangedEvent(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_PickRefStateChangedEvent

// @f4 0x140aca7c0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_CompanionMenuEnabled {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_CompanionMenuEnabled(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_CompanionMenuEnabled

// @f4 0x140aca820  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_InventoryUpdateEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_InventoryUpdateEvent(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_InventoryUpdateEvent

// @f4 0x140aca880  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_PlayerCommandTypeEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_PlayerCommandTypeEvent(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_PlayerCommandTypeEvent

// @f4 0x140aca8e0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSTValueRequestEvent_QuickContainerStateRequiresUpdate {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_BSTValueRequestEvent_QuickContainerStateRequiresUpdate(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTValueRequestEvent_QuickContainerStateRequiresUpdate

// @f4 0x140aca940  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_InventoryUpdateEvent_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_InventoryUpdateEvent_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_InventoryUpdateEvent_BSTArrayHeapAllocator_Add

// @f4 0x140aca9a0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_PipboyLightEvent_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_PipboyLightEvent_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_PipboyLightEvent_BSTArrayHeapAllocator_Add

// @f4 0x140acaa00  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_PlayerCommandTypeEvent_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_PlayerCommandTypeEvent_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_PlayerCommandTypeEvent_BSTArrayHeapAllocator_Add

// @f4 0x140acaa60  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTEventSink_HUDCommmandModeEvent {
struct BSTEventSinkHUDCommmandModeEvent;  // BSTEventSink<HUDCommmandModeEvent>

// BSTArray<BSTEventSink<HUDCommmandModeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDCommmandModeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkHUDCommmandModeEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkHUDCommmandModeEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTEventSink_HUDCommmandModeEvent

// @f4 0x140acaaa0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTEventSink_HUDReinitializedEvent {
struct BSTEventSinkHUDReinitializedEvent;  // BSTEventSink<HUDReinitializedEvent>

// BSTArray<BSTEventSink<HUDReinitializedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDReinitializedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkHUDReinitializedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkHUDReinitializedEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTEventSink_HUDReinitializedEvent

// @f4 0x140acaae0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_AutoLoadDoorRolloverEvent {
struct BSTEventSinkBSTValueRequestEventAutoLoadDoorRolloverEvent;  // BSTEventSink<BSTValueRequestEvent<AutoLoadDoorRolloverEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<AutoLoadDoorRolloverEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventAutoLoadDoorRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventAutoLoadDoorRolloverEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventAutoLoadDoorRolloverEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_AutoLoadDoorRolloverEvent

// @f4 0x140acab20  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_HUDCommmandModeEvent {
struct BSTEventSinkBSTValueRequestEventHUDCommmandModeEvent;  // BSTEventSink<BSTValueRequestEvent<HUDCommmandModeEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDCommmandModeEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDCommmandModeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventHUDCommmandModeEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventHUDCommmandModeEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_HUDCommmandModeEvent

// @f4 0x140acab60  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_HUDReinitializedEvent {
struct BSTEventSinkBSTValueRequestEventHUDReinitializedEvent;  // BSTEventSink<BSTValueRequestEvent<HUDReinitializedEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDReinitializedEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDReinitializedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventHUDReinitializedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventHUDReinitializedEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_HUDReinitializedEvent

// @f4 0x140acaba0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_PickRefStateChangedEvent {
struct BSTEventSinkBSTValueRequestEventPickRefStateChangedEvent;  // BSTEventSink<BSTValueRequestEvent<PickRefStateChangedEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<PickRefStateChangedEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPickRefStateChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventPickRefStateChangedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventPickRefStateChangedEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_PickRefStateChangedEvent

// @f4 0x140acabe0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_CompanionMenuEnabled {
struct BSTEventSinkBSTValueRequestEventCompanionMenuEnabled;  // BSTEventSink<BSTValueRequestEvent<CompanionMenuEnabled>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CompanionMenuEnabled>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCompanionMenuEnabledPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventCompanionMenuEnabledPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventCompanionMenuEnabled*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_CompanionMenuEnabled

// @f4 0x140acac20  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_InventoryUpdateEvent {
struct BSTEventSinkBSTValueRequestEventInventoryUpdateEvent;  // BSTEventSink<BSTValueRequestEvent<InventoryUpdateEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<InventoryUpdateEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventInventoryUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventInventoryUpdateEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventInventoryUpdateEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_InventoryUpdateEvent

// @f4 0x140acac60  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_PlayerCommandTypeEvent {
struct BSTEventSinkBSTValueRequestEventPlayerCommandTypeEvent;  // BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPlayerCommandTypeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventPlayerCommandTypeEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventPlayerCommandTypeEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_PlayerCommandTypeEvent

// @f4 0x140acaca0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_QuickContainerStateRequiresUpdate {
struct BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdate;  // BSTEventSink<BSTValueRequestEvent<QuickContainerStateRequiresUpdate>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<QuickContainerStateRequiresUpdate>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdatePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdate*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_QuickContainerStateRequiresUpdate

// @f4 0x140acace0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTEventSink_InventoryUpdateEvent {
struct BSTEventSinkInventoryUpdateEvent;  // BSTEventSink<InventoryUpdateEvent>

// BSTArray<BSTEventSink<InventoryUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkInventoryUpdateEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkInventoryUpdateEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTEventSink_InventoryUpdateEvent

// @f4 0x140acad20  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTEventSink_PipboyLightEvent {
struct BSTEventSinkPipboyLightEvent;  // BSTEventSink<PipboyLightEvent>

// BSTArray<BSTEventSink<PipboyLightEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPipboyLightEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkPipboyLightEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkPipboyLightEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTEventSink_PipboyLightEvent

// @f4 0x140acad60  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTEventSink_PlayerCommandTypeEvent {
struct BSTEventSinkPlayerCommandTypeEvent;  // BSTEventSink<PlayerCommandTypeEvent>

// BSTArray<BSTEventSink<PlayerCommandTypeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerCommandTypeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkPlayerCommandTypeEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkPlayerCommandTypeEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTEventSink_PlayerCommandTypeEvent

// @f4 0x140acada0  bscore/BSTValueEvent.h:412
namespace ns_BSTValueEventSource_HUDCommmandModeEvent_BroadcastEvent {
struct HUDCommmandModeEvent {
    uint8_t OptionalValue_AlignedBuffer;
    uint8_t OptionalValue_hasValue;
};

struct Registry {
    char field_00[8];
};

struct Manager {
    char field_00[0x10];
    Registry registry;
};

struct LockedObject {
    char field_00[8];
    uint8_t value;
    uint8_t hasValue;
    char field_0a[2];
    BSSpinLock lock;
};

extern Manager* BSTSingletonSDMBase_pinstanceS_EventSource_HUDCommmandModeEvent;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDCommmandModeEvent;
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins);
Manager* BSTGlobalEvent_EventSource_HUDCommmandModeEvent_ctor(void* table, char* name);
void BSTEventSource_HUDCommmandModeEvent_Notify(Registry* registry, HUDCommmandModeEvent* request);

inline void Release(BSSpinLock* lock)
{
    if (lock) {
        lock->Unlock();
    }
}

// Sends a request carrying the object's value, if it has one, to the shared manager while holding the lock.
void BSTValueEventSource_HUDCommmandModeEvent_BroadcastEvent(LockedObject* object)
{
    BSSpinLock* lock = &object->lock;
    BSSpinLock_Lock(lock, 0);
    if (object->hasValue) {
        HUDCommmandModeEvent request;
        request.OptionalValue_AlignedBuffer = object->value;
        request.OptionalValue_hasValue = 1;
        if (!BSTSingletonSDMBase_pinstanceS_EventSource_HUDCommmandModeEvent)
            BSTSingletonSDMBase_pinstanceS_EventSource_HUDCommmandModeEvent = BSTGlobalEvent_EventSource_HUDCommmandModeEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDCommmandModeEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTEventSource_HUDCommmandModeEvent_Notify(&BSTSingletonSDMBase_pinstanceS_EventSource_HUDCommmandModeEvent->registry, &request);
    } else {
        HUDCommmandModeEvent request;
        request.OptionalValue_hasValue = 0;
        if (!BSTSingletonSDMBase_pinstanceS_EventSource_HUDCommmandModeEvent)
            BSTSingletonSDMBase_pinstanceS_EventSource_HUDCommmandModeEvent = BSTGlobalEvent_EventSource_HUDCommmandModeEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDCommmandModeEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTEventSource_HUDCommmandModeEvent_Notify(&BSTSingletonSDMBase_pinstanceS_EventSource_HUDCommmandModeEvent->registry, &request);
    }
    Release(lock);
}
}   // namespace ns_BSTValueEventSource_HUDCommmandModeEvent_BroadcastEvent

// @f4 0x140acae70  bscore/BSTValueEvent.h:412
namespace ns_BSTValueEventSource_HUDRolloverIsCrime_BroadcastEvent {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t unused);
extern "C" void* BSTGlobalEvent_EventSource_HUDRolloverIsCrime_ctor(void* storage, void* arg);
extern "C" void BSTEventSource_HUDRolloverIsCrime_Notify(void* source, const void* event);
extern "C" void* BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverIsCrime;
extern "C" uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDRolloverIsCrime[];
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

// The rollover event sent to the HUD.  src: RTTI (class key
// ??_7?$BSTEventSink@UHUDRolloverIsCrime@@@@6B@)
struct HUDRolloverIsCrime
{
    uint8_t m_ucField00;   // 0x00
    bool m_bField01;       // 0x01
};

// The global event source, created once and cached.  src: reasoned name
static __forceinline void* GetCrimeSource()
{
    void* source = BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverIsCrime;
    if (!source)
    {
        source = BSTGlobalEvent_EventSource_HUDRolloverIsCrime_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDRolloverIsCrime, (uint8_t*)BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverIsCrime = source;
    }
    return source;
}

// Releases the lock, taking the owning-thread field with the last count.
// src: reasoned name (the layout matches BSSpinLock.h)
static __forceinline void Unlock(BSSpinLock* lock)
{
    uint32_t oldCount = lock->lockCount;
    uint32_t newCount = oldCount - 1;
    if (newCount == 0)
    {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, oldCount);
    }
    else
    {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Holds the spin lock for the duration of a call.  src: reasoned name
struct ScopedLock
{
    explicit ScopedLock(BSSpinLock* lock)
        : m_pLock(lock)
    {
        BSSpinLock_Lock(lock, 0);
    }

    ~ScopedLock()
    {
        if (m_pLock)
            Unlock(m_pLock);
    }

    BSSpinLock* m_pLock;
};

// A notifier that forwards its rollover state to the HUD event source.
// src: reasoned name
struct CrimeNotifier
{
    void SendEvent();

    uint8_t m_auGap00[8];     // 0x0000
    uint8_t m_ucValue;        // 0x0008
    bool m_bSendCrime;        // 0x0009
    uint8_t m_auGap0A[2];     // 0x000a
    BSSpinLock m_kLock;       // 0x000c
};

void CrimeNotifier::SendEvent()
{
    ScopedLock guard(&m_kLock);

    if (m_bSendCrime)
    {
        HUDRolloverIsCrime event;
        event.m_ucField00 = m_ucValue;
        event.m_bField01 = true;
        BSTEventSource_HUDRolloverIsCrime_Notify((uint8_t*)GetCrimeSource() + 0x10, &event);
    }
    else
    {
        HUDRolloverIsCrime event;
        event.m_bField01 = false;
        BSTEventSource_HUDRolloverIsCrime_Notify((uint8_t*)GetCrimeSource() + 0x10, &event);
    }
}
}   // namespace ns_BSTValueEventSource_HUDRolloverIsCrime_BroadcastEvent

// @f4 0x140acb150  bscore/BSTValueEvent.h:412
namespace ns_BSTValueEventSource_PlayerCrosshairModeEvent_BroadcastEvent {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

struct EventSource {
    void* unk00;
    void* unk08;
    char unk10;
};

struct PlayerCrosshairModeEvent {
    uint32_t OptionalValue_AlignedBuffer;
    bool OptionalValue_hasValue;
};

EventSource* BSTGlobalEvent_EventSource_PlayerCrosshairModeEvent_ctor(void* slot, char* name);
void BSTEventSource_PlayerCrosshairModeEvent_Notify(char* dispatcher, PlayerCrosshairModeEvent* evt);

extern void* BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerCrosshairModeEvent;
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern EventSource* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCrosshairModeEvent;

static EventSource* GetEventSource()
{
    EventSource* source = BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCrosshairModeEvent;
    if (!source) {
        source = BSTGlobalEvent_EventSource_PlayerCrosshairModeEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerCrosshairModeEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCrosshairModeEvent = source;
    }
    return source;
}

struct StateHolder {
    void* unk00;
    uint32_t value;
    bool active;
    BSSpinLock lock;

    void BSTValueEventSource_PlayerCrosshairModeEvent_BroadcastEvent();
};

void StateHolder::BSTValueEventSource_PlayerCrosshairModeEvent_BroadcastEvent()
{
    BSSpinLock* guard = &lock;
    BSSpinLock_Lock(guard, 0);
    if (active) {
        PlayerCrosshairModeEvent evt;
        evt.OptionalValue_hasValue = true;
        evt.OptionalValue_AlignedBuffer = value;
        BSTEventSource_PlayerCrosshairModeEvent_Notify(&GetEventSource()->unk10, &evt);
    } else {
        PlayerCrosshairModeEvent evt;
        evt.OptionalValue_hasValue = false;
        BSTEventSource_PlayerCrosshairModeEvent_Notify(&GetEventSource()->unk10, &evt);
    }
    if (guard) {
        uint32_t count = guard->lockCount;
        if (count - 1 == 0) {
            guard->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&guard->lockCount, 0, count);
        } else {
            _InterlockedDecrement((long*)&guard->lockCount);
        }
    }
}
}   // namespace ns_BSTValueEventSource_PlayerCrosshairModeEvent_BroadcastEvent

// @f4 0x140acb220  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_HUDCommmandModeEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkHUDCommmandModeEvent;  // BSTEventSink<HUDCommmandModeEvent>

// BSTArray<BSTEventSink<HUDCommmandModeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDCommmandModeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkHUDCommmandModeEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_HUDCommmandModeEvent_BSTArrayHeapAllocator_Clear

// @f4 0x140acb250  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_HUDReinitializedEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkHUDReinitializedEvent;  // BSTEventSink<HUDReinitializedEvent>

// BSTArray<BSTEventSink<HUDReinitializedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDReinitializedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkHUDReinitializedEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_HUDReinitializedEvent_BSTArrayHeapAllocator_Clear

// @f4 0x140acb280  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTValueRequestEvent_AutoLoadDoorRolloverEvent {
struct BSTEventSinkBSTValueRequestEventAutoLoadDoorRolloverEvent;  // BSTEventSink<BSTValueRequestEvent<AutoLoadDoorRolloverEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<AutoLoadDoorRolloverEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventAutoLoadDoorRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventAutoLoadDoorRolloverEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTValueRequestEvent_AutoLoadDoorRolloverEvent

// @f4 0x140acb2b0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_HUDCommmandModeEvent {
struct BSTEventSinkBSTValueRequestEventHUDCommmandModeEvent;  // BSTEventSink<BSTValueRequestEvent<HUDCommmandModeEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDCommmandModeEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDCommmandModeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventHUDCommmandModeEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_HUDCommmandModeEvent

// @f4 0x140acb2e0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_HUDReinitializedEvent {
struct BSTEventSinkBSTValueRequestEventHUDReinitializedEvent;  // BSTEventSink<BSTValueRequestEvent<HUDReinitializedEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDReinitializedEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDReinitializedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventHUDReinitializedEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_HUDReinitializedEvent

// @f4 0x140acb310  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTValueRequestEvent_PickRefStateChangedEvent {
struct BSTEventSinkBSTValueRequestEventPickRefStateChangedEvent;  // BSTEventSink<BSTValueRequestEvent<PickRefStateChangedEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<PickRefStateChangedEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPickRefStateChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventPickRefStateChangedEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTValueRequestEvent_PickRefStateChangedEvent

// @f4 0x140acb340  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_CompanionMenuEnabled {
struct BSTEventSinkBSTValueRequestEventCompanionMenuEnabled;  // BSTEventSink<BSTValueRequestEvent<CompanionMenuEnabled>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CompanionMenuEnabled>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCompanionMenuEnabledPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventCompanionMenuEnabledPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_CompanionMenuEnabled

// @f4 0x140acb370  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_InventoryUpdateEvent {
struct BSTEventSinkBSTValueRequestEventInventoryUpdateEvent;  // BSTEventSink<BSTValueRequestEvent<InventoryUpdateEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<InventoryUpdateEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventInventoryUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventInventoryUpdateEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_InventoryUpdateEvent

// @f4 0x140acb3a0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_PlayerCommandTypeEvent {
struct BSTEventSinkBSTValueRequestEventPlayerCommandTypeEvent;  // BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPlayerCommandTypeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventPlayerCommandTypeEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_PlayerCommandTypeEvent

// @f4 0x140acb3d0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTValueRequestEvent_QuickContainerStateRequiresUpdate {
struct BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdate;  // BSTEventSink<BSTValueRequestEvent<QuickContainerStateRequiresUpdate>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<QuickContainerStateRequiresUpdate>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdatePtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTValueRequestEvent_QuickContainerStateRequiresUpdate

// @f4 0x140acb400  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_InventoryUpdateEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkInventoryUpdateEvent;  // BSTEventSink<InventoryUpdateEvent>

// BSTArray<BSTEventSink<InventoryUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkInventoryUpdateEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_InventoryUpdateEvent_BSTArrayHeapAllocator_Clear

// @f4 0x140acb430  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_PipboyLightEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkPipboyLightEvent;  // BSTEventSink<PipboyLightEvent>

// BSTArray<BSTEventSink<PipboyLightEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPipboyLightEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkPipboyLightEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_PipboyLightEvent_BSTArrayHeapAllocator_Clear

// @f4 0x140acb460  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_PlayerCommandTypeEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkPlayerCommandTypeEvent;  // BSTEventSink<PlayerCommandTypeEvent>

// BSTArray<BSTEventSink<PlayerCommandTypeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerCommandTypeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkPlayerCommandTypeEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_PlayerCommandTypeEvent_BSTArrayHeapAllocator_Clear

// @f4 0x140acb490  bscore/BSTValueEvent.h:276
namespace ns_BSTValueEventSink_AutoLoadDoorRolloverEvent_ClearEventData {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. A value-event sink holding an optional BSFixedString value, seen as its fields.
struct StringValueSinkFields28 {
    void* vtable;      // 00
    char unk08[8];     // 08
    void* string;      // 10 (a BSFixedString)
    bool present;      // 18
    char pad19[7];     // 19
    bool changed;      // 20
    char pad21[7];     // 21
    BSSpinLock lock;   // 28
};

void BSFixedStringCS_dtor(void* string) throw();  // BSFixedString's destructor

// src: reasoned name (one instance of the BSTValueEventSink<Event> template; which event is not recorded where it
// can be read). Under the lock, releases the held string value and clears both the value and the changed flag.
void BSTValueEventSink_AutoLoadDoorRolloverEvent_ClearEventData(StringValueSinkFields28* sink)
{
    BSAutoSpinLock locker(&sink->lock);
    if (sink->present) {
        BSFixedStringCS_dtor(&sink->string);
        sink->present = false;
    }
    sink->changed = false;
}
}   // namespace ns_BSTValueEventSink_AutoLoadDoorRolloverEvent_ClearEventData

// @f4 0x140acb560  bscore/BSTOptional.h:187
extern "C" {
    void BSFixedStringCS_dtor(void* param);
}

struct TargetObject {
    uint8_t field_00[8];
    uint8_t flag_08;
    uint8_t field_09[7];
    uint8_t flag_10;
};

void BSTOptional_BSTOptional_BGSLocalizedString_ClearValue(TargetObject* self) {
    if (self->flag_10 != 0) {
        if (self->flag_08 != 0) {
            BSFixedStringCS_dtor(self);
            self->flag_08 = 0;
        }
        self->flag_10 = 0;
    }
}

// @f4 0x140acb590  bscore/BSTOptional.h:187
namespace ns_BSTOptional_BGSLocalizedString_ClearValue {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    uint8_t unk08;
};

void BSFixedStringCS_dtor(NiAVObject* object);

void BSTOptional_BGSLocalizedString_ClearValue(NiAVObject* apArg1)
{
    if (apArg1->unk08 != 0) {
        BSFixedStringCS_dtor(apArg1);
        apArg1->unk08 = 0;
    }
}
}   // namespace ns_BSTOptional_BGSLocalizedString_ClearValue

// @f4 0x140acb5b0  bscore/BSTOptional.h:187
// src: modding community (BSIntrusiveRefCounted: a reference count at +8 of an object deleted through its virtual
// destructor when the count reaches zero)
class IntrusiveCountedObject {
public:
    virtual ~IntrusiveCountedObject();

    long refCount;  // 08
};

// src: reasoned name. An optional intrusively counted pointer at +8 with its flag at +0x10.
struct OptionalIntrusivePtrF10 {
    char unk00[8];
    IntrusiveCountedObject* object;  // 08
    bool present;                    // 10
};

// src: reasoned name (one instance of an optional reset template). Drops the counted reference when one is held
// (deleting the object at zero) and clears the flag.
void BSTOptional_BGSObjectInstance_ClearValue(OptionalIntrusivePtrF10* optional)
{
    if (optional->present) {
        IntrusiveCountedObject* object = optional->object;
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            delete object;
        }
        optional->present = false;
    }
}

// @f4 0x140acb6a0  bscore/BSTValueEvent.h:392
namespace ns_BSTValueEventSource_HUDCommmandModeEvent_ClearValue {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. A BSTValueEventSource<Event> seen as its fields: a 0x1-byte held value, its flag at
// +0x9 and the lock at +0xc.
struct ValueSourceFieldsF9LC {
    void* vtable;            // 00
    char value[0x1];        // 08
    bool present;            // 9
    char pada[0x2];     // a
    BSSpinLock lock;         // c
};

void BSTValueEventSource_HUDCommmandModeEvent_BroadcastEvent(ValueSourceFieldsF9LC* source) throw();  // sends the (now empty) value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, forgets the held value and tells the sinks.
void BSTValueEventSource_HUDCommmandModeEvent_ClearValue(ValueSourceFieldsF9LC* source)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->present = false;
    }
    BSTValueEventSource_HUDCommmandModeEvent_BroadcastEvent(source);
}
}   // namespace ns_BSTValueEventSource_HUDCommmandModeEvent_ClearValue

// @f4 0x140acb700  bscore/BSTValueEvent.h:392
namespace ns_BSTValueEventSource_HUDRolloverIsCrime_ClearValue {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. A BSTValueEventSource<Event> seen as its fields: a 0x1-byte held value, its flag at
// +0x9 and the lock at +0xc.
struct ValueSourceFieldsF9LC {
    void* vtable;            // 00
    char value[0x1];        // 08
    bool present;            // 9
    char pada[0x2];     // a
    BSSpinLock lock;         // c
};

void BSTValueEventSource_HUDRolloverIsCrime_BroadcastEvent(ValueSourceFieldsF9LC* source) throw();  // sends the (now empty) value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, forgets the held value and tells the sinks.
void BSTValueEventSource_HUDRolloverIsCrime_ClearValue(ValueSourceFieldsF9LC* source)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->present = false;
    }
    BSTValueEventSource_HUDRolloverIsCrime_BroadcastEvent(source);
}
}   // namespace ns_BSTValueEventSource_HUDRolloverIsCrime_ClearValue

// @f4 0x140acb7f0  bscore/BSTValueEvent.h:392
namespace ns_BSTValueEventSource_PlayerActivatePickRefEvent_ClearValue {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. A BSTValueEventSource<Event> seen as its fields: a 0x4-byte held value, its flag at
// +0xc and the lock at +0x10.
struct ValueSourceFieldsFCL10 {
    void* vtable;            // 00
    char value[0x4];        // 08
    bool present;            // c
    char padd[0x3];     // d
    BSSpinLock lock;         // 10
};

void BSTValueEventSource_PlayerActivatePickRefEvent_BroadcastEvent(ValueSourceFieldsFCL10* source) throw();  // sends the (now empty) value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, forgets the held value and tells the sinks.
void BSTValueEventSource_PlayerActivatePickRefEvent_ClearValue(ValueSourceFieldsFCL10* source)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->present = false;
    }
    BSTValueEventSource_PlayerActivatePickRefEvent_BroadcastEvent(source);
}
}   // namespace ns_BSTValueEventSource_PlayerActivatePickRefEvent_ClearValue

// @f4 0x140acb850  bscore/BSTValueEvent.h:392
namespace ns_BSTValueEventSource_PlayerCrosshairModeEvent_ClearValue {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. A BSTValueEventSource<Event> seen as its fields: a 0x4-byte held value, its flag at
// +0xc and the lock at +0x10.
struct ValueSourceFieldsFCL10 {
    void* vtable;            // 00
    char value[0x4];        // 08
    bool present;            // c
    char padd[0x3];     // d
    BSSpinLock lock;         // 10
};

void BSTValueEventSource_PlayerCrosshairModeEvent_BroadcastEvent(ValueSourceFieldsFCL10* source) throw();  // sends the (now empty) value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, forgets the held value and tells the sinks.
void BSTValueEventSource_PlayerCrosshairModeEvent_ClearValue(ValueSourceFieldsFCL10* source)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->present = false;
    }
    BSTValueEventSource_PlayerCrosshairModeEvent_BroadcastEvent(source);
}
}   // namespace ns_BSTValueEventSource_PlayerCrosshairModeEvent_ClearValue

// @f4 0x140acb8b0  bscore/BSTValueEvent.h:400
namespace ns_BSTValueEventSource_HUDRolloverIsCrime_ClearValueIfHasValue {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object with a pending flag at +0x9 kept under its spin lock at +0xc.
struct LockedPendingOwner_c_9 {
    char unk000[0x9];
    bool pending;  // 9
    char unk00A[0x2];
    BSSpinLock lock;  // C
};

void BSTValueEventSource_HUDRolloverIsCrime_BroadcastEvent(LockedPendingOwner_c_9* owner) throw();  // handles the pending work

// src: reasoned name (one instance of a template). Under the object's lock, clears the pending flag and handles the
// work when it was set.
void BSTValueEventSource_HUDRolloverIsCrime_ClearValueIfHasValue(LockedPendingOwner_c_9* owner)
{
    BSAutoSpinLock locker(&owner->lock);
    if (owner->pending) {
        owner->pending = false;
        BSTValueEventSource_HUDRolloverIsCrime_BroadcastEvent(owner);
    }
}
}   // namespace ns_BSTValueEventSource_HUDRolloverIsCrime_ClearValueIfHasValue

// @f4 0x140acb9a0  bscore/BSTValueEvent.h:400
namespace ns_BSTValueEventSource_PlayerActivatePickRefEvent_ClearValueIfHasValue {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object with a pending flag at +0xc kept under its spin lock at +0x10.
struct LockedPendingOwner_10_c {
    char unk000[0xc];
    bool pending;  // C
    char unk00D[0x3];
    BSSpinLock lock;  // 10
};

void BSTValueEventSource_PlayerActivatePickRefEvent_BroadcastEvent(LockedPendingOwner_10_c* owner) throw();  // handles the pending work

// src: reasoned name (one instance of a template). Under the object's lock, clears the pending flag and handles the
// work when it was set.
void BSTValueEventSource_PlayerActivatePickRefEvent_ClearValueIfHasValue(LockedPendingOwner_10_c* owner)
{
    BSAutoSpinLock locker(&owner->lock);
    if (owner->pending) {
        owner->pending = false;
        BSTValueEventSource_PlayerActivatePickRefEvent_BroadcastEvent(owner);
    }
}
}   // namespace ns_BSTValueEventSource_PlayerActivatePickRefEvent_ClearValueIfHasValue

// @f4 0x140acba90  bscore/BSTValueEvent.h:218
namespace ns_BSTValueEventSink_CompanionMenuEnabled_CopyEventData {
extern __declspec(thread) uint32_t etMemContextS;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins);

struct AutoLock {
    BSSpinLock* lock;

    AutoLock(BSSpinLock* target) : lock(target) { BSSpinLock_Lock(lock, 0); }
    ~AutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

struct Holder {
    uint64_t field_00;
    uint8_t first;
    uint8_t flag;
    uint8_t third;
    uint8_t field_0b;
    BSSpinLock lock;
};

struct Pair3 {
    uint8_t first;
    uint8_t second;
    uint8_t third;
};

// Copies the holder's fields into the result under the holder's lock.
Pair3* BSTValueEventSink_CompanionMenuEnabled_CopyEventData(Holder* holder, Pair3* result)
{
    AutoLock guard(&holder->lock);
    result->second = 0;
    if (holder->flag != 0) {
        uint8_t* p = &result->first;
        *p = holder->first;
        p[1] = 1;
    }
    result->third = holder->third;
    return result;
}
}   // namespace ns_BSTValueEventSink_CompanionMenuEnabled_CopyEventData

// @f4 0x140acbb20  bscore/BSTValueEvent.h:218
namespace ns_BSTValueEventSink_MultiActivateUseRolloverEvent_CopyEventData {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// A value that may be absent.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTOptional {
    BSTOptional(const BSTOptional& other) : hasValue(false)
    {
        if (other.hasValue) {
            new (&value) T(other.value);
            hasValue = true;
        }
    }

    T value;
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class MultiActivateUseRolloverEvent;

// The value type an event carries.  src: reasoned (4 bytes, from the copy)
template <class Event>
struct BSTValueEventValue;
template <>
struct BSTValueEventValue<MultiActivateUseRolloverEvent> {
    typedef uint32_t Type;
};

// Receives a value event and keeps the latest value.  src: RTTI
template <class Event>
class BSTValueEventSink {
public:
    // The latest value and whether an event came in since it was last read.  src: modding community (Buffout 4 PDB)
    struct BSTEventValueData {
        BSTOptional<typename BSTValueEventValue<Event>::Type> optionalValue;
        bool eventReceived;
    };

    virtual ~BSTValueEventSink();

    BSTEventValueData CopyEventData();

    BSTEventValueData eventData;
    BSSpinLock dataLock;
};

// A copy of the event data, taken under the lock.  src: modding community (Buffout 4 PDB)
template <>
BSTValueEventSink<MultiActivateUseRolloverEvent>::BSTEventValueData BSTValueEventSink<MultiActivateUseRolloverEvent>::CopyEventData()
{
    BSAutoLock locker(dataLock);
    return eventData;
}
}   // namespace ns_BSTValueEventSink_MultiActivateUseRolloverEvent_CopyEventData

// @f4 0x140acbba0  bscore/BSTValueEvent.h:218
namespace ns_BSTValueEventSink_PlayerCommandTypeEvent_CopyEventData {
enum COMMAND_TYPE {};

template <class T>
class BSTOptional
{
public:
    BSTOptional() throw() : bHasValue(false) {}
    BSTOptional(const BSTOptional& aRhs) throw() : bHasValue(false)
    {
        if (aRhs.bHasValue)
        {
            new (&Value) T(aRhs.Value);
            bHasValue = true;
        }
    }

    T Value;
    bool bHasValue;
};

struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* apLock) throw() : pLock(apLock) { pLock->Lock(); }
    ~BSAutoLock() throw()
    {
        if (pLock)
            pLock->Unlock();
    }

    BSSpinLock* pLock;
};

class PlayerCommandTypeEvent;


template <class Event>
class BSTValueEventSink : public BSTEventSink<Event>
{
public:
    class BSTEventValueData
    {
    public:
        BSTOptional<COMMAND_TYPE> OptionalValue;  // 0x00
        bool EventReceived;                         // 0x08
    };

    BSTEventValueData CopyEventData() const;

    BSTEventValueData EventDataStruct;  // 0x08
    mutable BSSpinLock DataLock;        // 0x14
};

// src: PC_PDB_2019 0x140acbba0
template <>
BSTValueEventSink<PlayerCommandTypeEvent>::BSTEventValueData BSTValueEventSink<PlayerCommandTypeEvent>::CopyEventData() const
{
    BSAutoLock lock(&DataLock);
    return EventDataStruct;
}
}   // namespace ns_BSTValueEventSink_PlayerCommandTypeEvent_CopyEventData

// @f4 0x140acbc20  bscore/BSTValueEvent.h:218
namespace ns_BSTValueEventSink_RolloverSuppressedEvent_CopyEventData {
extern __declspec(thread) uint32_t etMemContextS;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins);

struct AutoLock {
    BSSpinLock* lock;

    AutoLock(BSSpinLock* target) : lock(target) { BSSpinLock_Lock(lock, 0); }
    ~AutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

struct Holder {
    uint64_t field_00;
    uint8_t first;
    uint8_t flag;
    uint8_t third;
    uint8_t field_0b;
    BSSpinLock lock;
};

struct Pair3 {
    uint8_t first;
    uint8_t second;
    uint8_t third;
};

// Copies the holder's fields into the result under the holder's lock.
Pair3* BSTValueEventSink_RolloverSuppressedEvent_CopyEventData(Holder* holder, Pair3* result)
{
    AutoLock guard(&holder->lock);
    result->second = 0;
    if (holder->flag != 0) {
        uint8_t* p = &result->first;
        *p = holder->first;
        p[1] = 1;
    }
    result->third = holder->third;
    return result;
}
}   // namespace ns_BSTValueEventSink_RolloverSuppressedEvent_CopyEventData

// @f4 0x140acbcb0  bscore/BSTValueEvent.h:218
struct SpinLockGuard {
    explicit SpinLockGuard(BSSpinLock* spinLock) : target(spinLock) { target->Lock(); }
    ~SpinLockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct EventOut {
    uint32_t a, b, c, d;
    uint64_t e, f;
    uint32_t g;
    uint32_t pad0;
    uint8_t h;
    uint32_t i;
    uint8_t j;
    uint8_t pad1[7];
    uint8_t l;
    uint8_t pad2[7];
    uint8_t m;
};


uint32_t * BSTValueEventSink_ViewCasterUpdateEvent_CopyEventData(int64_t argument1,uint32_t *argument2)
{
  uint32_t *value1;
  EventOut *out = (EventOut *)argument2;
  uint8_t *flagOut = &out->j;

  value1 = (uint32_t *)(argument1 + 0x50);
  SpinLockGuard guard((BSSpinLock *)(value1));
  out->l = 0;
  if (*(char *)(argument1 + 0x40) != '\0') {
    out->a = *(uint32_t *)(argument1 + 8);
    out->b = *(uint32_t *)(argument1 + 0xc);
    out->c = *(uint32_t *)(argument1 + 0x10);
    out->d = *(uint32_t *)(argument1 + 0x14);
    out->e = *(uint64_t *)(argument1 + 0x18);
    out->f = *(uint64_t *)(argument1 + 0x20);
    out->g = *(uint32_t *)(argument1 + 0x28);
    out->h = *(uint8_t *)(argument1 + 0x30);
    *flagOut = 0;
    if (*(char *)(argument1 + 0x38) != '\0') {
      out->i = *(uint32_t *)(argument1 + 0x34);
      *flagOut = 1;
    }
    out->l = 1;
  }
  out->m = *(uint8_t *)(argument1 + 0x48);

  return argument2;
}

// @f4 0x140acbe30  bscore/BSTOptional.h:358
namespace ns_BSTOptional_BSTOptional_BGSLocalizedString_Create {
extern "C" void BSFixedStringCS_ctor_2(void* self);

struct BSTOptional_BSTOptional_BGSLocalizedString_Create_Struct {
    uint64_t unk00;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
    uint8_t unk0c;
    uint8_t unk0d;
    uint8_t unk0e;
    uint8_t unk0f;
    uint8_t unk10;
};

extern "C" void BSTOptional_BSTOptional_BGSLocalizedString_Create(BSTOptional_BSTOptional_BGSLocalizedString_Create_Struct* self, BSTOptional_BSTOptional_BGSLocalizedString_Create_Struct* arValue)
{
    if (self != nullptr) {
        self->unk08 = 0;
        if (arValue->unk08 != 0) {
            BSFixedStringCS_ctor_2(self);
            self->unk08 = 1;
            self->unk10 = 1;
            return;
        }
    }
    self->unk10 = 1;
}
}   // namespace ns_BSTOptional_BSTOptional_BGSLocalizedString_Create

// @f4 0x140acbe70  bscore/BSTOptional.h:348
namespace ns_BSTOptional_BGSLocalizedString_Create {
// src: reasoned name. An optional value constructed in place, with its flag at +0x8.
struct OptionalPlacedF8 {
    char value[0x8];  // 00
    bool present;       // 8
};

void BSFixedStringCS_ctor_2(OptionalPlacedF8* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional emplace template, written out). Constructs the value in place
// (the placement new skips a null target) and marks it held.
void BSTOptional_BGSLocalizedString_Create(OptionalPlacedF8* optional)
{
    if (optional) {
        BSFixedStringCS_ctor_2(optional);
    }
    optional->present = true;
}
}   // namespace ns_BSTOptional_BGSLocalizedString_Create

// @f4 0x140acbea0  bscore/BSTOptional.h:358
namespace ns_BSTOptional_BGSObjectInstance_Create {
// src: reasoned name. An optional value constructed in place, with its flag at +0x10.
struct OptionalPlacedF10 {
    char value[0x10];  // 00
    bool present;       // 10
};

void BGSObjectInstance_ctor(OptionalPlacedF10* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional emplace template, written out). Constructs the value in place
// (the placement new skips a null target) and marks it held.
void BSTOptional_BGSObjectInstance_Create(OptionalPlacedF10* optional)
{
    if (optional) {
        BGSObjectInstance_ctor(optional);
    }
    optional->present = true;
}
}   // namespace ns_BSTOptional_BGSObjectInstance_Create

// @f4 0x140acc200  bscore/BSTOptional.h:368
namespace ns_BSTOptional_BSStringT_char_1_DynamicMemoryManagementPol_DestructValue {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: reasoned name. A heap block owned by the object, with a flag at +0x10 cleared on release.
struct OwnedHeapBlock {
    void* block;     // 00
    char unk08[8];   // 08
    bool inUse;      // 10
};

// src: reasoned name (one instance of a release template). Returns the owned block to the engine heap, forgets it
// and clears the in-use flag.
void BSTOptional_BSStringT_char_1_DynamicMemoryManagementPol_DestructValue(OwnedHeapBlock* owner)
{
    void* block = owner->block;
    if (block) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(block, false);
        owner->block = 0;
    }
    owner->inUse = false;
}
}   // namespace ns_BSTOptional_BSStringT_char_1_DynamicMemoryManagementPol_DestructValue

// @f4 0x140acc270  bscore/BSTOptional.h:368
namespace ns_BSTOptional_BSTOptional_BGSLocalizedString_DestructValue {
// src: reasoned name. An optional holding an optional BSFixedString (inner flag +8, outer flag +0x10).
struct NestedOptionalString {
    void* string;  // 00
    bool inner;    // 08
    char unk09[7]; // 09
    bool outer;    // 10
};

void BSFixedStringCS_dtor(void* string);  // BSFixedString's destructor

// src: reasoned name (one instance of an optional's destructor, written out as a free function). Empties the
// inner optional, releasing the string, then marks the outer one empty.
void BSTOptional_BSTOptional_BGSLocalizedString_DestructValue(NestedOptionalString* optional)
{
    if (optional->inner) {
        BSFixedStringCS_dtor(&optional->string);
        optional->inner = false;
    }
    optional->outer = false;
}
}   // namespace ns_BSTOptional_BSTOptional_BGSLocalizedString_DestructValue

// @f4 0x140acc2a0  bscore/BSTOptional.h:368
extern "C" {
    void BSFixedStringCS_dtor(void* param);
}

void BSTOptional_BGSLocalizedString_DestructValue(void* param) {
    BSFixedStringCS_dtor(param);
    ((uint8_t*)param)[8] = 0;
}

// @f4 0x140acc2c0  bscore/BSTOptional.h:368
// src: reasoned name. A counted object (count at +8, deleted through its virtual destructor at zero).
class OptionalCountedObject {
public:
    virtual ~OptionalCountedObject();

    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }

    long refCount;  // 08
};

// src: reasoned name. An optional counted reference: the reference at +0x8 and the present flag at +0x10.
struct OptionalCountedRef_8_10 {
    char unk00[0x8];
    OptionalCountedObject* object;  // 8
    bool present;                   // 10
};

// src: reasoned name (one instance of an optional's destructor, written out as a free function). Releases the
// reference and marks the optional empty.
void BSTOptional_BGSObjectInstance_DestructValue(OptionalCountedRef_8_10* optional)
{
    OptionalCountedObject* held = optional->object;
    if (held) {
        held->DecRef();
    }
    optional->present = false;
}

// @f4 0x140acc370  bscore/BSTValueEvent.h:256
namespace ns_BSTValueEventSink_AutoLoadDoorRolloverEvent_GetEventReceived {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object with a latch byte at +0x20 under its spin lock at +0x28.
struct LockedLatch_28_20 {
    char unk000[0x20];
    bool latch;  // 20
    char unk021[0x7];
    BSSpinLock lock;  // 28
};

// src: reasoned name (one instance of a template). Under the lock, reads the latch and clears it when the mode is 1;
// returns what it was.
bool BSTValueEventSink_AutoLoadDoorRolloverEvent_GetEventReceived(LockedLatch_28_20* owner, int32_t eActionFlag)
{
    BSAutoSpinLock locker(&owner->lock);
    bool latched = owner->latch;
    if (eActionFlag == CLEAR_EVENT_RECEIVED_FLAG) {
        owner->latch = false;
    }
    return latched;
}
}   // namespace ns_BSTValueEventSink_AutoLoadDoorRolloverEvent_GetEventReceived

// @f4 0x140acc3f0  bscore/BSTValueEvent.h:256
namespace ns_BSTValueEventSink_HUDReinitializedEvent_GetEventReceived {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: reasoned name (one instance of the BSTValueEventSink<Event> template for a one-byte event; which event this
// copy belongs to is not recorded anywhere it can be read from). Under the sink's lock, returns whether the value
// changed since it was last taken; mode 1 also clears the changed flag.
bool BSTValueEventSink_HUDReinitializedEvent_GetEventReceived(ValueEventSinkFields<uint8_t>* sink, uint32_t eActionFlag)
{
    BSAutoSpinLock locker(&sink->lock);
    bool changed = sink->changed;
    if (eActionFlag == CLEAR_EVENT_RECEIVED_FLAG) {
        sink->changed = false;
    }
    return changed;
}
}   // namespace ns_BSTValueEventSink_HUDReinitializedEvent_GetEventReceived

// @f4 0x140acc470  bscore/BSTValueEvent.h:256
namespace ns_BSTValueEventSink_PickRefStateChangedEvent_GetEventReceived {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: reasoned name (one instance of the BSTValueEventSink<Event> template for a one-byte event; which event this
// copy belongs to is not recorded anywhere it can be read from). Under the sink's lock, returns whether the value
// changed since it was last taken; mode 1 also clears the changed flag.
bool BSTValueEventSink_PickRefStateChangedEvent_GetEventReceived(ValueEventSinkFields<uint8_t>* sink, uint32_t eActionFlag)
{
    BSAutoSpinLock locker(&sink->lock);
    bool changed = sink->changed;
    if (eActionFlag == CLEAR_EVENT_RECEIVED_FLAG) {
        sink->changed = false;
    }
    return changed;
}
}   // namespace ns_BSTValueEventSink_PickRefStateChangedEvent_GetEventReceived

// @f4 0x140acc4f0  bscore/BSTValueEvent.h:256
namespace ns_BSTValueEventSink_CompanionMenuEnabled_GetEventReceived {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: reasoned name (one instance of the BSTValueEventSink<Event> template for a one-byte event; which event this
// copy belongs to is not recorded anywhere it can be read from). Under the sink's lock, returns whether the value
// changed since it was last taken; mode 1 also clears the changed flag.
bool BSTValueEventSink_CompanionMenuEnabled_GetEventReceived(ValueEventSinkFields<uint8_t>* sink, uint32_t eActionFlag)
{
    BSAutoSpinLock locker(&sink->lock);
    bool changed = sink->changed;
    if (eActionFlag == CLEAR_EVENT_RECEIVED_FLAG) {
        sink->changed = false;
    }
    return changed;
}
}   // namespace ns_BSTValueEventSink_CompanionMenuEnabled_GetEventReceived

// @f4 0x140acc570  bscore/BSTValueEvent.h:256
namespace ns_BSTValueEventSink_InventoryUpdateEvent_GetEventReceived {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: reasoned name (one instance of the BSTValueEventSink<Event> template for a four-byte event; which event this
// copy belongs to is not recorded anywhere it can be read from). Under the sink's lock, returns whether the value
// changed since it was last taken; mode 1 also clears the changed flag.
bool BSTValueEventSink_InventoryUpdateEvent_GetEventReceived(ValueEventSinkFields<uint32_t>* sink, uint32_t eActionFlag)
{
    BSAutoSpinLock locker(&sink->lock);
    bool changed = sink->changed;
    if (eActionFlag == CLEAR_EVENT_RECEIVED_FLAG) {
        sink->changed = false;
    }
    return changed;
}
}   // namespace ns_BSTValueEventSink_InventoryUpdateEvent_GetEventReceived

// @f4 0x140acc5f0  bscore/BSTValueEvent.h:256
namespace ns_BSTValueEventSink_IsPipboyActiveEvent_GetEventReceived {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: reasoned name (one instance of the BSTValueEventSink<Event> template for a one-byte event; which event this
// copy belongs to is not recorded anywhere it can be read from). Under the sink's lock, returns whether the value
// changed since it was last taken; mode 1 also clears the changed flag.
bool BSTValueEventSink_IsPipboyActiveEvent_GetEventReceived(ValueEventSinkFields<uint8_t>* sink, uint32_t eActionFlag)
{
    BSAutoSpinLock locker(&sink->lock);
    bool changed = sink->changed;
    if (eActionFlag == CLEAR_EVENT_RECEIVED_FLAG) {
        sink->changed = false;
    }
    return changed;
}
}   // namespace ns_BSTValueEventSink_IsPipboyActiveEvent_GetEventReceived

// @f4 0x140acc670  bscore/BSTValueEvent.h:256
namespace ns_BSTValueEventSink_MultiActivateUseRolloverEvent_GetEventReceived {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: reasoned name (one instance of the BSTValueEventSink<Event> template for a four-byte event; which event this
// copy belongs to is not recorded anywhere it can be read from). Under the sink's lock, returns whether the value
// changed since it was last taken; mode 1 also clears the changed flag.
bool BSTValueEventSink_MultiActivateUseRolloverEvent_GetEventReceived(ValueEventSinkFields<uint32_t>* sink, uint32_t eActionFlag)
{
    BSAutoSpinLock locker(&sink->lock);
    bool changed = sink->changed;
    if (eActionFlag == CLEAR_EVENT_RECEIVED_FLAG) {
        sink->changed = false;
    }
    return changed;
}
}   // namespace ns_BSTValueEventSink_MultiActivateUseRolloverEvent_GetEventReceived

// @f4 0x140acc6f0  bscore/BSTValueEvent.h:256
namespace ns_BSTValueEventSink_PlayerCommandTypeEvent_GetEventReceived {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: reasoned name (one instance of the BSTValueEventSink<Event> template for a four-byte event; which event this
// copy belongs to is not recorded anywhere it can be read from). Under the sink's lock, returns whether the value
// changed since it was last taken; mode 1 also clears the changed flag.
bool BSTValueEventSink_PlayerCommandTypeEvent_GetEventReceived(ValueEventSinkFields<uint32_t>* sink, uint32_t eActionFlag)
{
    BSAutoSpinLock locker(&sink->lock);
    bool changed = sink->changed;
    if (eActionFlag == CLEAR_EVENT_RECEIVED_FLAG) {
        sink->changed = false;
    }
    return changed;
}
}   // namespace ns_BSTValueEventSink_PlayerCommandTypeEvent_GetEventReceived

// @f4 0x140acc770  bscore/BSTValueEvent.h:256
namespace ns_BSTValueEventSink_QuickContainerStateEvent_GetEventReceived {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object with a latch byte at +0xc8 under its spin lock at +0xd0.
struct LockedLatch_d0_c8 {
    char unk000[0xc8];
    bool latch;  // C8
    char unk0C9[0x7];
    BSSpinLock lock;  // D0
};

// src: reasoned name (one instance of a template). Under the lock, reads the latch and clears it when the mode is 1;
// returns what it was.
bool BSTValueEventSink_QuickContainerStateEvent_GetEventReceived(LockedLatch_d0_c8* owner, int32_t eActionFlag)
{
    BSAutoSpinLock locker(&owner->lock);
    bool latched = owner->latch;
    if (eActionFlag == CLEAR_EVENT_RECEIVED_FLAG) {
        owner->latch = false;
    }
    return latched;
}
}   // namespace ns_BSTValueEventSink_QuickContainerStateEvent_GetEventReceived

// @f4 0x140acc7f0  bscore/BSTValueEvent.h:256
namespace ns_BSTValueEventSink_QuickContainerStateRequiresUpdate_GetEventReceived {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: reasoned name (one instance of the BSTValueEventSink<Event> template for a one-byte event; which event this
// copy belongs to is not recorded anywhere it can be read from). Under the sink's lock, returns whether the value
// changed since it was last taken; mode 1 also clears the changed flag.
bool BSTValueEventSink_QuickContainerStateRequiresUpdate_GetEventReceived(ValueEventSinkFields<uint8_t>* sink, uint32_t eActionFlag)
{
    BSAutoSpinLock locker(&sink->lock);
    bool changed = sink->changed;
    if (eActionFlag == CLEAR_EVENT_RECEIVED_FLAG) {
        sink->changed = false;
    }
    return changed;
}
}   // namespace ns_BSTValueEventSink_QuickContainerStateRequiresUpdate_GetEventReceived

// @f4 0x140acc870  bscore/BSTValueEvent.h:256
namespace ns_BSTValueEventSink_RolloverSuppressedEvent_GetEventReceived {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: reasoned name (one instance of the BSTValueEventSink<Event> template for a one-byte event; which event this
// copy belongs to is not recorded anywhere it can be read from). Under the sink's lock, returns whether the value
// changed since it was last taken; mode 1 also clears the changed flag.
bool BSTValueEventSink_RolloverSuppressedEvent_GetEventReceived(ValueEventSinkFields<uint8_t>* sink, uint32_t eActionFlag)
{
    BSAutoSpinLock locker(&sink->lock);
    bool changed = sink->changed;
    if (eActionFlag == CLEAR_EVENT_RECEIVED_FLAG) {
        sink->changed = false;
    }
    return changed;
}
}   // namespace ns_BSTValueEventSink_RolloverSuppressedEvent_GetEventReceived

// @f4 0x140acc8f0  bscore/BSTValueEvent.h:256
namespace ns_BSTValueEventSink_ViewCasterUpdateEvent_GetEventReceived {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object with a latch byte at +0x48 under its spin lock at +0x50.
struct LockedLatch_50_48 {
    char unk000[0x48];
    bool latch;  // 48
    char unk049[0x7];
    BSSpinLock lock;  // 50
};

// src: reasoned name (one instance of a template). Under the lock, reads the latch and clears it when the mode is 1;
// returns what it was.
bool BSTValueEventSink_ViewCasterUpdateEvent_GetEventReceived(LockedLatch_50_48* owner, int32_t eActionFlag)
{
    BSAutoSpinLock locker(&owner->lock);
    bool latched = owner->latch;
    if (eActionFlag == CLEAR_EVENT_RECEIVED_FLAG) {
        owner->latch = false;
    }
    return latched;
}
}   // namespace ns_BSTValueEventSink_ViewCasterUpdateEvent_GetEventReceived

// @f4 0x140acca00  game/ai/Actor.h:1283
// True while the life state of the actor is 8 (used by the combat behavior trees).
bool Actor_IsInBleedout(const Actor* actor)
{
    return actor->nLifeState == 8;
}

// @f4 0x140acca20  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_HUDCommmandModeEvent {
// BSTGlobalEvent::EventSource<HUDCommmandModeEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDCommmandModeEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDCommmandModeEvent();
};

extern BSTGlobalEvent_EventSourceHUDCommmandModeEvent* BSTSingletonSDMBase_pinstanceS_EventSource_HUDCommmandModeEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDCommmandModeEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceHUDCommmandModeEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDCommmandModeEventSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDCommmandModeEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDCommmandModeEvent->~BSTGlobalEvent_EventSourceHUDCommmandModeEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDCommmandModeEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_HUDCommmandModeEvent

// @f4 0x140acca50  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_HUDReinitializedEvent {
// BSTGlobalEvent::EventSource<HUDReinitializedEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDReinitializedEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDReinitializedEvent();
};

extern BSTGlobalEvent_EventSourceHUDReinitializedEvent* BSTSingletonSDMBase_pinstanceS_EventSource_HUDReinitializedEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDReinitializedEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceHUDReinitializedEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDReinitializedEventSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDReinitializedEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDReinitializedEvent->~BSTGlobalEvent_EventSourceHUDReinitializedEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDReinitializedEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_HUDReinitializedEvent

// @f4 0x140acca80  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_AutoLoadDoorRolloverEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<AutoLoadDoorRolloverEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventAutoLoadDoorRolloverEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventAutoLoadDoorRolloverEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventAutoLoadDoorRolloverEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_AutoLoadDoorRolloverEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<AutoLoadDoorRolloverEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventAutoLoadDoorRolloverEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventAutoLoadDoorRolloverEventSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_AutoLoadDoorRolloverEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_AutoLoadDoorRolloverEvent->~BSTGlobalEvent_EventSourceBSTValueRequestEventAutoLoadDoorRolloverEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_AutoLoadDoorRolloverEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_AutoLoadDoorRolloverEvent

// @f4 0x140accab0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_HUDCommmandModeEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDCommmandModeEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDCommmandModeEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDCommmandModeEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDCommmandModeEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDCommmandModeEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDCommmandModeEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDCommmandModeEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDCommmandModeEventSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDCommmandModeEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDCommmandModeEvent->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDCommmandModeEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDCommmandModeEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_HUDCommmandModeEvent

// @f4 0x140accae0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_HUDReinitializedEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDReinitializedEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDReinitializedEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDReinitializedEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDReinitializedEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDReinitializedEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDReinitializedEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDReinitializedEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDReinitializedEventSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDReinitializedEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDReinitializedEvent->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDReinitializedEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDReinitializedEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_HUDReinitializedEvent

// @f4 0x140accb10  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_PickRefStateChangedEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PickRefStateChangedEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventPickRefStateChangedEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventPickRefStateChangedEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventPickRefStateChangedEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PickRefStateChangedEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PickRefStateChangedEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventPickRefStateChangedEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventPickRefStateChangedEventSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PickRefStateChangedEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PickRefStateChangedEvent->~BSTGlobalEvent_EventSourceBSTValueRequestEventPickRefStateChangedEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PickRefStateChangedEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_PickRefStateChangedEvent

// @f4 0x140accb40  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_CompanionMenuEnabled {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<CompanionMenuEnabled>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventCompanionMenuEnabled {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventCompanionMenuEnabled();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventCompanionMenuEnabled* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CompanionMenuEnabled;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CompanionMenuEnabled>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventCompanionMenuEnabledSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventCompanionMenuEnabledSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CompanionMenuEnabled) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CompanionMenuEnabled->~BSTGlobalEvent_EventSourceBSTValueRequestEventCompanionMenuEnabled();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CompanionMenuEnabled = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_CompanionMenuEnabled

// @f4 0x140accb70  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_InventoryUpdateEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<InventoryUpdateEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventInventoryUpdateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventInventoryUpdateEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventInventoryUpdateEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_InventoryUpdateEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<InventoryUpdateEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventInventoryUpdateEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventInventoryUpdateEventSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_InventoryUpdateEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_InventoryUpdateEvent->~BSTGlobalEvent_EventSourceBSTValueRequestEventInventoryUpdateEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_InventoryUpdateEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_InventoryUpdateEvent

// @f4 0x140accba0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_PlayerCommandTypeEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCommandTypeEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCommandTypeEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCommandTypeEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCommandTypeEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCommandTypeEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCommandTypeEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCommandTypeEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCommandTypeEventSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCommandTypeEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCommandTypeEvent->~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCommandTypeEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCommandTypeEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_PlayerCommandTypeEvent

// @f4 0x140accbd0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_QuickContainerStateRequiresUpdate {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateRequiresUpdate>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventQuickContainerStateRequiresUpdate {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventQuickContainerStateRequiresUpdate();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventQuickContainerStateRequiresUpdate* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateRequiresUpdate;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateRequiresUpdate>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventQuickContainerStateRequiresUpdateSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventQuickContainerStateRequiresUpdateSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateRequiresUpdate) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateRequiresUpdate->~BSTGlobalEvent_EventSourceBSTValueRequestEventQuickContainerStateRequiresUpdate();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateRequiresUpdate = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_QuickContainerStateRequiresUpdate

// @f4 0x140accc00  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_InventoryUpdateEvent {
// BSTGlobalEvent::EventSource<InventoryUpdateEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceInventoryUpdateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceInventoryUpdateEvent();
};

extern BSTGlobalEvent_EventSourceInventoryUpdateEvent* BSTSingletonSDMBase_pinstanceS_EventSource_InventoryUpdateEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<InventoryUpdateEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceInventoryUpdateEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceInventoryUpdateEventSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_InventoryUpdateEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_InventoryUpdateEvent->~BSTGlobalEvent_EventSourceInventoryUpdateEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_InventoryUpdateEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_InventoryUpdateEvent

// @f4 0x140accc30  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_PipboyLightEvent {
// BSTGlobalEvent::EventSource<PipboyLightEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePipboyLightEvent {
public:
    virtual ~BSTGlobalEvent_EventSourcePipboyLightEvent();
};

extern BSTGlobalEvent_EventSourcePipboyLightEvent* BSTSingletonSDMBase_pinstanceS_EventSource_PipboyLightEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<PipboyLightEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourcePipboyLightEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePipboyLightEventSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_PipboyLightEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_PipboyLightEvent->~BSTGlobalEvent_EventSourcePipboyLightEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_PipboyLightEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_PipboyLightEvent

// @f4 0x140accc60  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_PlayerCommandTypeEvent {
// BSTGlobalEvent::EventSource<PlayerCommandTypeEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePlayerCommandTypeEvent {
public:
    virtual ~BSTGlobalEvent_EventSourcePlayerCommandTypeEvent();
};

extern BSTGlobalEvent_EventSourcePlayerCommandTypeEvent* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCommandTypeEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerCommandTypeEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourcePlayerCommandTypeEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePlayerCommandTypeEventSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCommandTypeEvent_global) {
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCommandTypeEvent_global->~BSTGlobalEvent_EventSourcePlayerCommandTypeEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCommandTypeEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_PlayerCommandTypeEvent

// @f4 0x140accc90  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_HUDCommmandModeEvent {
// BSTGlobalEvent::EventSource<HUDCommmandModeEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDCommmandModeEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDCommmandModeEvent();
};

extern BSTGlobalEvent_EventSourceHUDCommmandModeEvent* BSTSingletonSDMBase_pinstanceS_EventSource_HUDCommmandModeEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDCommmandModeEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDCommmandModeEvent>>>>
struct BSTGlobalEvent_EventSourceHUDCommmandModeEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDCommmandModeEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDCommmandModeEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDCommmandModeEvent->~BSTGlobalEvent_EventSourceHUDCommmandModeEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDCommmandModeEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_HUDCommmandModeEvent

// @f4 0x140acccc0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_HUDReinitializedEvent {
// BSTGlobalEvent::EventSource<HUDReinitializedEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDReinitializedEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDReinitializedEvent();
};

extern BSTGlobalEvent_EventSourceHUDReinitializedEvent* BSTSingletonSDMBase_pinstanceS_EventSource_HUDReinitializedEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDReinitializedEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDReinitializedEvent>>>>
struct BSTGlobalEvent_EventSourceHUDReinitializedEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDReinitializedEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDReinitializedEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDReinitializedEvent->~BSTGlobalEvent_EventSourceHUDReinitializedEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDReinitializedEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_HUDReinitializedEvent

// @f4 0x140acccf0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_AutoLoadDoorRolloverEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<AutoLoadDoorRolloverEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventAutoLoadDoorRolloverEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventAutoLoadDoorRolloverEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventAutoLoadDoorRolloverEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_AutoLoadDoorRolloverEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<AutoLoadDoorRolloverEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<AutoLoadDoorRolloverEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventAutoLoadDoorRolloverEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventAutoLoadDoorRolloverEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_AutoLoadDoorRolloverEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_AutoLoadDoorRolloverEvent->~BSTGlobalEvent_EventSourceBSTValueRequestEventAutoLoadDoorRolloverEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_AutoLoadDoorRolloverEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_AutoLoadDoorRolloverEvent

// @f4 0x140accd20  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_HUDCommmandModeEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDCommmandModeEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDCommmandModeEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDCommmandModeEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDCommmandModeEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDCommmandModeEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDCommmandModeEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDCommmandModeEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDCommmandModeEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDCommmandModeEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDCommmandModeEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDCommmandModeEvent->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDCommmandModeEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDCommmandModeEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_HUDCommmandModeEvent

// @f4 0x140accd50  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_HUDReinitializedEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDReinitializedEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDReinitializedEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDReinitializedEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDReinitializedEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDReinitializedEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDReinitializedEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDReinitializedEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDReinitializedEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDReinitializedEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDReinitializedEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDReinitializedEvent->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDReinitializedEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDReinitializedEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_HUDReinitializedEvent

// @f4 0x140accd80  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_PickRefStateChangedEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PickRefStateChangedEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventPickRefStateChangedEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventPickRefStateChangedEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventPickRefStateChangedEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PickRefStateChangedEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PickRefStateChangedEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PickRefStateChangedEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventPickRefStateChangedEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventPickRefStateChangedEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PickRefStateChangedEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PickRefStateChangedEvent->~BSTGlobalEvent_EventSourceBSTValueRequestEventPickRefStateChangedEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PickRefStateChangedEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_PickRefStateChangedEvent

// @f4 0x140accdb0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_CompanionMenuEnabled {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<CompanionMenuEnabled>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventCompanionMenuEnabled {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventCompanionMenuEnabled();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventCompanionMenuEnabled* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CompanionMenuEnabled;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CompanionMenuEnabled>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CompanionMenuEnabled>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventCompanionMenuEnabledSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventCompanionMenuEnabledSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CompanionMenuEnabled) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CompanionMenuEnabled->~BSTGlobalEvent_EventSourceBSTValueRequestEventCompanionMenuEnabled();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CompanionMenuEnabled = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_CompanionMenuEnabled

// @f4 0x140accde0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_InventoryUpdateEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<InventoryUpdateEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventInventoryUpdateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventInventoryUpdateEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventInventoryUpdateEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_InventoryUpdateEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<InventoryUpdateEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<InventoryUpdateEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventInventoryUpdateEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventInventoryUpdateEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_InventoryUpdateEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_InventoryUpdateEvent->~BSTGlobalEvent_EventSourceBSTValueRequestEventInventoryUpdateEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_InventoryUpdateEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_InventoryUpdateEvent

// @f4 0x140acce10  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_PlayerCommandTypeEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCommandTypeEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCommandTypeEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCommandTypeEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCommandTypeEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCommandTypeEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCommandTypeEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCommandTypeEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCommandTypeEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCommandTypeEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCommandTypeEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCommandTypeEvent->~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerCommandTypeEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCommandTypeEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_PlayerCommandTypeEvent

// @f4 0x140acce40  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_QuickContainerStateRequiresUpdate {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateRequiresUpdate>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventQuickContainerStateRequiresUpdate {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventQuickContainerStateRequiresUpdate();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventQuickContainerStateRequiresUpdate* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateRequiresUpdate;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateRequiresUpdate>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateRequiresUpdate>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventQuickContainerStateRequiresUpdateSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventQuickContainerStateRequiresUpdateSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateRequiresUpdate) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateRequiresUpdate->~BSTGlobalEvent_EventSourceBSTValueRequestEventQuickContainerStateRequiresUpdate();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateRequiresUpdate = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_QuickContainerStateRequiresUpdate

// @f4 0x140acce70  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_InventoryUpdateEvent {
// BSTGlobalEvent::EventSource<InventoryUpdateEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceInventoryUpdateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceInventoryUpdateEvent();
};

extern BSTGlobalEvent_EventSourceInventoryUpdateEvent* BSTSingletonSDMBase_pinstanceS_EventSource_InventoryUpdateEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<InventoryUpdateEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<InventoryUpdateEvent>>>>
struct BSTGlobalEvent_EventSourceInventoryUpdateEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceInventoryUpdateEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_InventoryUpdateEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_InventoryUpdateEvent->~BSTGlobalEvent_EventSourceInventoryUpdateEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_InventoryUpdateEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_InventoryUpdateEvent

// @f4 0x140accea0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_PipboyLightEvent {
// BSTGlobalEvent::EventSource<PipboyLightEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePipboyLightEvent {
public:
    virtual ~BSTGlobalEvent_EventSourcePipboyLightEvent();
};

extern BSTGlobalEvent_EventSourcePipboyLightEvent* BSTSingletonSDMBase_pinstanceS_EventSource_PipboyLightEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PipboyLightEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PipboyLightEvent>>>>
struct BSTGlobalEvent_EventSourcePipboyLightEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePipboyLightEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_PipboyLightEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_PipboyLightEvent->~BSTGlobalEvent_EventSourcePipboyLightEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_PipboyLightEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_PipboyLightEvent

// @f4 0x140acced0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_PlayerCommandTypeEvent {
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCommandTypeEvent;

// The shared instance of the event source singleton; slot 0 of its vtable is the
// destructor, which takes the delete flag as its second argument.  // src: PDB 1.10.155
struct SDMInstance
{
    virtual void Destroy(int deleteFlag);
};

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerCommandTypeEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerCommandTypeEvent> > > >::KillSDM  // src: PDB 1.10.155
void BSTSingletonSDMBase_KillSDM_PlayerCommandTypeEvent()
{
    SDMInstance* instance = (SDMInstance*)BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCommandTypeEvent;
    if (instance)
    {
        instance->Destroy(0);
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCommandTypeEvent = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_PlayerCommandTypeEvent

// @f4 0x140accf00  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTEventSink_HUDCommmandModeEvent {
struct BSTEventSinkHUDCommmandModeEvent;  // BSTEventSink<HUDCommmandModeEvent>

// BSTArray<BSTEventSink<HUDCommmandModeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDCommmandModeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkHUDCommmandModeEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkHUDCommmandModeEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSTEventSink_HUDCommmandModeEvent

// @f4 0x140accf30  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTEventSink_HUDReinitializedEvent {
struct BSTEventSinkHUDReinitializedEvent;  // BSTEventSink<HUDReinitializedEvent>

// BSTArray<BSTEventSink<HUDReinitializedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDReinitializedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkHUDReinitializedEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkHUDReinitializedEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSTEventSink_HUDReinitializedEvent

// @f4 0x140accf60  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_AutoLoadDoorRolloverEvent {
struct BSTEventSinkBSTValueRequestEventAutoLoadDoorRolloverEvent;  // BSTEventSink<BSTValueRequestEvent<AutoLoadDoorRolloverEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<AutoLoadDoorRolloverEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventAutoLoadDoorRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventAutoLoadDoorRolloverEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBSTValueRequestEventAutoLoadDoorRolloverEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_AutoLoadDoorRolloverEvent

// @f4 0x140accf90  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_HUDCommmandModeEvent {
struct BSTEventSinkBSTValueRequestEventHUDCommmandModeEvent;  // BSTEventSink<BSTValueRequestEvent<HUDCommmandModeEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDCommmandModeEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDCommmandModeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventHUDCommmandModeEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBSTValueRequestEventHUDCommmandModeEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_HUDCommmandModeEvent

// @f4 0x140accfc0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_HUDReinitializedEvent {
struct BSTEventSinkBSTValueRequestEventHUDReinitializedEvent;  // BSTEventSink<BSTValueRequestEvent<HUDReinitializedEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDReinitializedEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDReinitializedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventHUDReinitializedEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBSTValueRequestEventHUDReinitializedEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_HUDReinitializedEvent

// @f4 0x140accff0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_PickRefStateChangedEvent {
struct BSTEventSinkBSTValueRequestEventPickRefStateChangedEvent;  // BSTEventSink<BSTValueRequestEvent<PickRefStateChangedEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<PickRefStateChangedEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPickRefStateChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventPickRefStateChangedEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBSTValueRequestEventPickRefStateChangedEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_PickRefStateChangedEvent

// @f4 0x140acd020  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_CompanionMenuEnabled {
struct BSTEventSinkBSTValueRequestEventCompanionMenuEnabled;  // BSTEventSink<BSTValueRequestEvent<CompanionMenuEnabled>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CompanionMenuEnabled>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCompanionMenuEnabledPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventCompanionMenuEnabledPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBSTValueRequestEventCompanionMenuEnabled*));
}
}   // namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_CompanionMenuEnabled

// @f4 0x140acd050  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_InventoryUpdateEvent {
struct BSTEventSinkBSTValueRequestEventInventoryUpdateEvent;  // BSTEventSink<BSTValueRequestEvent<InventoryUpdateEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<InventoryUpdateEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventInventoryUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventInventoryUpdateEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBSTValueRequestEventInventoryUpdateEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_InventoryUpdateEvent

// @f4 0x140acd080  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_PlayerCommandTypeEvent {
struct BSTEventSinkBSTValueRequestEventPlayerCommandTypeEvent;  // BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPlayerCommandTypeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventPlayerCommandTypeEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBSTValueRequestEventPlayerCommandTypeEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_PlayerCommandTypeEvent

// @f4 0x140acd0b0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_QuickContainerStateRequiresUpdate {
struct BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdate;  // BSTEventSink<BSTValueRequestEvent<QuickContainerStateRequiresUpdate>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<QuickContainerStateRequiresUpdate>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdatePtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBSTValueRequestEventQuickContainerStateRequiresUpdate*));
}
}   // namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_QuickContainerStateRequiresUpdate

// @f4 0x140acd0e0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTEventSink_InventoryUpdateEvent {
struct BSTEventSinkInventoryUpdateEvent;  // BSTEventSink<InventoryUpdateEvent>

// BSTArray<BSTEventSink<InventoryUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkInventoryUpdateEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkInventoryUpdateEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSTEventSink_InventoryUpdateEvent

// @f4 0x140acd110  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSTEventSink_PipboyLightEvent_BSTArrayHeapAllocator_MoveItems {
struct BSTEventSinkPipboyLightEvent;  // BSTEventSink<PipboyLightEvent>

// BSTArray<BSTEventSink<PipboyLightEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPipboyLightEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkPipboyLightEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkPipboyLightEvent*));
}
}   // namespace ns_BSTArray_BSTEventSink_PipboyLightEvent_BSTArrayHeapAllocator_MoveItems

// @f4 0x140acd140  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTEventSink_PlayerCommandTypeEvent {
struct BSTEventSinkPlayerCommandTypeEvent;  // BSTEventSink<PlayerCommandTypeEvent>

// BSTArray<BSTEventSink<PlayerCommandTypeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerCommandTypeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkPlayerCommandTypeEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkPlayerCommandTypeEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSTEventSink_PlayerCommandTypeEvent

// @f4 0x140acd170  bscore/bstevent.h:207
namespace ns_BSTEventSource_HUDCommmandModeEvent_Notify {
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

    void BSTEventSource_HUDCommmandModeEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_HUDCommmandModeEvent_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_HUDCommmandModeEvent_Notify

// @f4 0x140acd470  bscore/bstevent.h:207
namespace ns_BSTEventSource_HUDRolloverIsCrime_Notify {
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

    void BSTEventSource_HUDRolloverIsCrime_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_HUDRolloverIsCrime_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_HUDRolloverIsCrime_Notify

// @f4 0x140acd770  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSTValueRequestEvent_AutoLoadDoorRolloverEvent_Notify {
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

    void BSTEventSource_BSTValueRequestEvent_AutoLoadDoorRolloverEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSTValueRequestEvent_AutoLoadDoorRolloverEvent_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_AutoLoadDoorRolloverEvent_Notify

// @f4 0x140acda70  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSTValueRequestEvent_HUDReinitializedEvent_Notify {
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

    void BSTEventSource_BSTValueRequestEvent_HUDReinitializedEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSTValueRequestEvent_HUDReinitializedEvent_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_HUDReinitializedEvent_Notify

// @f4 0x140acdd70  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSTValueRequestEvent_PickRefStateChangedEvent_Notify {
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

    void BSTEventSource_BSTValueRequestEvent_PickRefStateChangedEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSTValueRequestEvent_PickRefStateChangedEvent_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_PickRefStateChangedEvent_Notify

// @f4 0x140ace070  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSTValueRequestEvent_CompanionMenuEnabled_Notify {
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

    void BSTEventSource_BSTValueRequestEvent_CompanionMenuEnabled_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSTValueRequestEvent_CompanionMenuEnabled_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_CompanionMenuEnabled_Notify

// @f4 0x140ace370  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSTValueRequestEvent_InventoryUpdateEvent_Notify {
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

    void BSTEventSource_BSTValueRequestEvent_InventoryUpdateEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSTValueRequestEvent_InventoryUpdateEvent_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_InventoryUpdateEvent_Notify

// @f4 0x140ace670  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSTValueRequestEvent_PlayerCommandTypeEvent_Notify {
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

    void BSTEventSource_BSTValueRequestEvent_PlayerCommandTypeEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSTValueRequestEvent_PlayerCommandTypeEvent_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_PlayerCommandTypeEvent_Notify

// @f4 0x140ace970  bscore/bstevent.h:207
namespace ns_BSTEventSource_Notify_QuickContainerStateRequiresUpdate {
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

    void BSTEventSource_Notify_QuickContainerStateRequiresUpdate(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_Notify_QuickContainerStateRequiresUpdate(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_Notify_QuickContainerStateRequiresUpdate

// @f4 0x140acec70  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSTValueRequestEvent_RolloverSuppressedEvent_Notify {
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

    void BSTEventSource_BSTValueRequestEvent_RolloverSuppressedEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSTValueRequestEvent_RolloverSuppressedEvent_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_RolloverSuppressedEvent_Notify

// @f4 0x140acef70  bscore/bstevent.h:207
namespace ns_BSTEventSource_HUDRolloverStateEvent_Notify {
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

    void BSTEventSource_HUDRolloverStateEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_HUDRolloverStateEvent_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_HUDRolloverStateEvent_Notify

// @f4 0x140acf270  bscore/bstevent.h:207
namespace ns_BSTEventSource_PipboyLightEvent_Notify {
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

    void BSTEventSource_PipboyLightEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_PipboyLightEvent_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_PipboyLightEvent_Notify

// @f4 0x140acf570  bscore/bstevent.h:207
namespace ns_BSTEventSource_PlayerActivatePickRefEvent_Notify {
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

    void BSTEventSource_PlayerActivatePickRefEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_PlayerActivatePickRefEvent_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_PlayerActivatePickRefEvent_Notify

// @f4 0x140acf870  bscore/bstevent.h:207
namespace ns_BSTEventSource_PlayerCrosshairModeEvent_Notify {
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

    void BSTEventSource_PlayerCrosshairModeEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_PlayerCrosshairModeEvent_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_PlayerCrosshairModeEvent_Notify

// @f4 0x140acfe20  bscore/BSTValueEvent.h:294
namespace ns_BSTValueEventSink_HUDReinitializedEvent_OnEventReceived {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: RTTI (HUDReinitializedEvent): the event; its value is one byte.
struct HUDReinitializedEvent {
    uint8_t value;
};

// src: reasoned name (BSTValueEventSink<HUDReinitializedEvent>, called from its ProcessEvent at 0x140ad0290). Stores the value
// sent and marks it changed, under the sink's lock.
void BSTValueEventSink_HUDReinitializedEvent_OnEventReceived(ValueEventSinkFields<HUDReinitializedEvent>* sink, const OptionalEventValue<HUDReinitializedEvent>* arRHS)
{
    BSAutoSpinLock locker(&sink->lock);
    sink->value = *arRHS;
    sink->changed = true;
}
}   // namespace ns_BSTValueEventSink_HUDReinitializedEvent_OnEventReceived

// @f4 0x140acfec0  bscore/BSTValueEvent.h:294
namespace ns_BSTValueEventSink_PickRefStateChangedEvent_OnEventReceived {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: RTTI (PickRefStateChangedEvent): the event; its value is one byte.
struct PickRefStateChangedEvent {
    uint8_t value;
};

// src: reasoned name (BSTValueEventSink<PickRefStateChangedEvent>, called from its ProcessEvent at 0x140ad02a0). Stores the value
// sent and marks it changed, under the sink's lock.
void BSTValueEventSink_PickRefStateChangedEvent_OnEventReceived(ValueEventSinkFields<PickRefStateChangedEvent>* sink, const OptionalEventValue<PickRefStateChangedEvent>* arRHS)
{
    BSAutoSpinLock locker(&sink->lock);
    sink->value = *arRHS;
    sink->changed = true;
}
}   // namespace ns_BSTValueEventSink_PickRefStateChangedEvent_OnEventReceived

// @f4 0x140acff60  bscore/BSTValueEvent.h:294
namespace ns_BSTValueEventSink_CompanionMenuEnabled_OnEventReceived {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: RTTI (CompanionMenuEnabled): the event; its value is one byte.
class CompanionMenuEnabled {
public:
    uint8_t value;
};

// src: reasoned name (BSTValueEventSink<CompanionMenuEnabled>, called from its ProcessEvent at 0x140ad02b0). Stores the value
// sent and marks it changed, under the sink's lock.
void BSTValueEventSink_CompanionMenuEnabled_OnEventReceived(ValueEventSinkFields<CompanionMenuEnabled>* sink, const OptionalEventValue<CompanionMenuEnabled>* arRHS)
{
    BSAutoSpinLock locker(&sink->lock);
    sink->value = *arRHS;
    sink->changed = true;
}
}   // namespace ns_BSTValueEventSink_CompanionMenuEnabled_OnEventReceived

// @f4 0x140ad0000  bscore/BSTValueEvent.h:294
namespace ns_BSTValueEventSink_InventoryUpdateEvent_OnEventReceived {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: reasoned name. A four-byte event value with its own assignment (an object handle, copied through its
// assignment operator).
class HandleEventValue {
public:
    HandleEventValue& operator=(const HandleEventValue& other)
    {
        handle = other.handle;
        return *this;
    }

    uint32_t handle;
};

// src: reasoned name (BSTValueEventSink<InventoryUpdateEvent>, called from its ProcessEvent at 0x140ad02c0). Stores the value
// sent and marks it changed, under the sink's lock.
void BSTValueEventSink_InventoryUpdateEvent_OnEventReceived(ValueEventSinkFields<HandleEventValue>* sink, const OptionalEventValue<HandleEventValue>* arRHS)
{
    BSAutoSpinLock locker(&sink->lock);
    sink->value = *arRHS;
    sink->changed = true;
}
}   // namespace ns_BSTValueEventSink_InventoryUpdateEvent_OnEventReceived

// @f4 0x140ad00a0  bscore/BSTValueEvent.h:294
namespace ns_BSTValueEventSink_PlayerCommandTypeEvent_OnEventReceived {
struct BSSpinLock
{
    long OwningThread;
    volatile long count;
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinLimit);

struct ScopedLock
{
    BSSpinLock* lock;

    void Enter(BSSpinLock* source)
    {
        lock = source;
        BSSpinLock_Lock(lock, 0);
    }

    void Leave()
    {
        if (lock)
        {
            const long previous = lock->count;
            const long remaining = previous - 1;
            if (!remaining)
            {
                lock->OwningThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange(&lock->count, remaining, previous);
            }
            else
            {
                _InterlockedDecrement(&lock->count);
            }
        }
    }
};

struct OptionalSelection
{
    uint32_t selectionId;
    bool engaged;

    void Assign(const OptionalSelection& source)
    {
        if (&source == this)
            return;
        if (source.engaged)
        {
            if (engaged)
                selectionId = source.selectionId;
            else
            {
                selectionId = source.selectionId;
                engaged = true;
            }
        }
        else if (engaged)
        {
            engaged = false;
        }
    }
};

struct SelectionState
{
    const void* dispatch;
    OptionalSelection selection;
    bool updated;
    BSSpinLock lock;

    void BSTValueEventSink_PlayerCommandTypeEvent_OnEventReceived(const OptionalSelection& source);
};

void SelectionState::BSTValueEventSink_PlayerCommandTypeEvent_OnEventReceived(const OptionalSelection& arRHS)
{
    ScopedLock guard;
    guard.Enter(&lock);
    selection.Assign(arRHS);
    updated = true;
    guard.Leave();
}
}   // namespace ns_BSTValueEventSink_PlayerCommandTypeEvent_OnEventReceived

// @f4 0x140ad0140  bscore/BSTValueEvent.h:294
namespace ns_BSTValueEventSink_QuickContainerStateRequiresUpdate_OnEventReceived {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: RTTI (QuickContainerStateRequiresUpdate): the event; its value is one byte.
class QuickContainerStateRequiresUpdate {
public:
    uint8_t value;
};

// src: reasoned name (BSTValueEventSink<QuickContainerStateRequiresUpdate>, called from its ProcessEvent at 0x140ad02e0). Stores the value
// sent and marks it changed, under the sink's lock.
void BSTValueEventSink_QuickContainerStateRequiresUpdate_OnEventReceived(ValueEventSinkFields<QuickContainerStateRequiresUpdate>* sink, const OptionalEventValue<QuickContainerStateRequiresUpdate>* arRHS)
{
    BSAutoSpinLock locker(&sink->lock);
    sink->value = *arRHS;
    sink->changed = true;
}
}   // namespace ns_BSTValueEventSink_QuickContainerStateRequiresUpdate_OnEventReceived

// @f4 0x140ad01e0  bscore/BSTValueEvent.h:294
namespace ns_BSTValueEventSink_RolloverSuppressedEvent_OnEventReceived {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: reasoned name (BSTValueEventSink<RolloverSuppressedEvent>, called from its ProcessEvent at 0x140ad02f0). Stores the value
// sent and marks it changed, under the sink's lock.
void BSTValueEventSink_RolloverSuppressedEvent_OnEventReceived(ValueEventSinkFields<RolloverSuppressedEvent>* sink, const OptionalEventValue<RolloverSuppressedEvent>* arRHS)
{
    BSAutoSpinLock locker(&sink->lock);
    sink->value = *arRHS;
    sink->changed = true;
}
}   // namespace ns_BSTValueEventSink_RolloverSuppressedEvent_OnEventReceived

// @f4 0x140ad0280  bscore/BSTValueEvent.h:210
void BSTValueEventSink_AutoLoadDoorRolloverEvent_OnEventReceived();

int BSTValueEventSink_AutoLoadDoorRolloverEvent_ProcessEvent()
{
    BSTValueEventSink_AutoLoadDoorRolloverEvent_OnEventReceived();
    return 0;
}

// @f4 0x140ad0290  bscore/BSTValueEvent.h:210
namespace ns_BSTValueEventSink_HUDReinitializedEvent_ProcessEvent {
void BSTValueEventSink_HUDReinitializedEvent_OnEventReceived();

int BSTValueEventSink_HUDReinitializedEvent_ProcessEvent()
{
    BSTValueEventSink_HUDReinitializedEvent_OnEventReceived();
    return Continue;
}
}   // namespace ns_BSTValueEventSink_HUDReinitializedEvent_ProcessEvent

// @f4 0x140ad02a0  bscore/BSTValueEvent.h:210
namespace ns_BSTValueEventSink_PickRefStateChangedEvent_ProcessEvent {
void BSTValueEventSink_PickRefStateChangedEvent_OnEventReceived();

int BSTValueEventSink_PickRefStateChangedEvent_ProcessEvent()
{
    BSTValueEventSink_PickRefStateChangedEvent_OnEventReceived();
    return Continue;
}
}   // namespace ns_BSTValueEventSink_PickRefStateChangedEvent_ProcessEvent

// @f4 0x140ad02b0  bscore/BSTValueEvent.h:210
namespace ns_BSTValueEventSink_CompanionMenuEnabled_ProcessEvent {
void BSTValueEventSink_CompanionMenuEnabled_OnEventReceived();

int BSTValueEventSink_CompanionMenuEnabled_ProcessEvent()
{
    BSTValueEventSink_CompanionMenuEnabled_OnEventReceived();
    return Continue;
}
}   // namespace ns_BSTValueEventSink_CompanionMenuEnabled_ProcessEvent

// @f4 0x140ad02c0  bscore/BSTValueEvent.h:210
namespace ns_BSTValueEventSink_InventoryUpdateEvent_ProcessEvent {
void BSTValueEventSink_InventoryUpdateEvent_OnEventReceived();

int BSTValueEventSink_InventoryUpdateEvent_ProcessEvent()
{
    BSTValueEventSink_InventoryUpdateEvent_OnEventReceived();
    return Continue;
}
}   // namespace ns_BSTValueEventSink_InventoryUpdateEvent_ProcessEvent

// @f4 0x140ad02d0  bscore/BSTValueEvent.h:210
namespace ns_BSTValueEventSink_PlayerCommandTypeEvent_ProcessEvent {
void BSTValueEventSink_PlayerCommandTypeEvent_OnEventReceived();

int BSTValueEventSink_PlayerCommandTypeEvent_ProcessEvent()
{
    BSTValueEventSink_PlayerCommandTypeEvent_OnEventReceived();
    return Continue;
}
}   // namespace ns_BSTValueEventSink_PlayerCommandTypeEvent_ProcessEvent

// @f4 0x140ad02e0  bscore/BSTValueEvent.h:210
namespace ns_BSTValueEventSink_QuickContainerStateRequiresUpdate_ProcessEvent {
void BSTValueEventSink_QuickContainerStateRequiresUpdate_OnEventReceived();

int BSTValueEventSink_QuickContainerStateRequiresUpdate_ProcessEvent()
{
    BSTValueEventSink_QuickContainerStateRequiresUpdate_OnEventReceived();
    return Continue;
}
}   // namespace ns_BSTValueEventSink_QuickContainerStateRequiresUpdate_ProcessEvent

// @f4 0x140ad02f0  bscore/BSTValueEvent.h:210
namespace ns_BSTValueEventSink_RolloverSuppressedEvent_ProcessEvent {
void BSTValueEventSink_RolloverSuppressedEvent_OnEventReceived();

int BSTValueEventSink_RolloverSuppressedEvent_ProcessEvent()
{
    BSTValueEventSink_RolloverSuppressedEvent_OnEventReceived();
    return Continue;
}
}   // namespace ns_BSTValueEventSink_RolloverSuppressedEvent_ProcessEvent

// @f4 0x140ad0300  bscore/BSTValueEvent.h:437
namespace ns_BSTValueEventSource_HUDCommmandModeEvent_ProcessEvent {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};



// src: RTTI (BSTValueEventSource<Event>, a BSTEventSink<BSTValueRequestEvent<Event>>): holds the current value of
// an event under a lock and answers requests for it (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event>> {
public:
    ~BSTValueEventSource();
    uint32_t ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event>>* source);

    OptionalSourceValue<Event> value;  // 08
    char pad0A[2];                     // 0A
    BSSpinLock lock;                   // 0C
};

// src: RTTI (HUDCommmandModeEvent): the event; its value is one byte.
struct HUDCommmandModeEvent {
    uint8_t value;
};

// src: reasoned name. The sink that asked for the value, seen through its first two virtual slots (it is a
// BSTEventSink<BSTValueEvent<Event>>); the game keeps no unwind state across the call.
template <class Event>
class ValueEventReceiver {
public:
    virtual ~ValueEventReceiver();
    virtual uint32_t ProcessEvent(const BSTValueEvent<Event>& event, void* source) throw();

    // Hands the value to the sink that asked (no unwind state is kept across the call).
    static uint32_t Send(ValueEventReceiver* requester, const BSTValueEvent<Event>& event, void* source) throw()
    {
        return requester->ProcessEvent(event, source);
    }
};

// src: RTTI (slot 1 of BSTValueEventSource<HUDCommmandModeEvent>'s vtable, its ProcessEvent for value requests, written out as a
// free function). Under the lock, sends the current value (or "none") straight to the sink that asked; returns
// 0 (continue).
uint32_t BSTValueEventSource_HUDCommmandModeEvent_ProcessEvent(BSTValueEventSource<HUDCommmandModeEvent>* source, const BSTValueRequestEvent<HUDCommmandModeEvent>* arEvent)
{
    BSAutoSpinLock locker(&source->lock);
    ValueEventReceiver<HUDCommmandModeEvent>* requester = static_cast<ValueEventReceiver<HUDCommmandModeEvent>*>(arEvent->requester);
    if (source->value.present) {
        ValueEventReceiver<HUDCommmandModeEvent>::Send(requester, BSTValueEvent<HUDCommmandModeEvent>(source->value.value), 0);
    } else {
        ValueEventReceiver<HUDCommmandModeEvent>::Send(requester, BSTValueEvent<HUDCommmandModeEvent>(), 0);
    }
    return Continue;
}
}   // namespace ns_BSTValueEventSource_HUDCommmandModeEvent_ProcessEvent

// @f4 0x140ad03a0  bscore/BSTValueEvent.h:437
namespace ns_BSTValueEventSource_HUDRolloverIsCrime_ProcessEvent {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};



// src: RTTI (BSTValueEventSource<Event>, a BSTEventSink<BSTValueRequestEvent<Event>>): holds the current value of
// an event under a lock and answers requests for it (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event>> {
public:
    ~BSTValueEventSource();
    uint32_t ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event>>* source);

    OptionalSourceValue<Event> value;  // 08
    char pad0A[2];                     // 0A
    BSSpinLock lock;                   // 0C
};

// src: reasoned name. The sink that asked for the value, seen through its first two virtual slots (it is a
// BSTEventSink<BSTValueEvent<Event>>); the game keeps no unwind state across the call.
template <class Event>
class ValueEventReceiver {
public:
    virtual ~ValueEventReceiver();
    virtual uint32_t ProcessEvent(const BSTValueEvent<Event>& event, void* source) throw();

    // Hands the value to the sink that asked (no unwind state is kept across the call).
    static uint32_t Send(ValueEventReceiver* requester, const BSTValueEvent<Event>& event, void* source) throw()
    {
        return requester->ProcessEvent(event, source);
    }
};

// src: RTTI (slot 1 of BSTValueEventSource<HUDRolloverIsCrime>'s vtable, its ProcessEvent for value requests, written out as a
// free function). Under the lock, sends the current value (or "none") straight to the sink that asked; returns
// 0 (continue).
uint32_t BSTValueEventSource_HUDRolloverIsCrime_ProcessEvent(BSTValueEventSource<HUDRolloverIsCrime>* source, const BSTValueRequestEvent<HUDRolloverIsCrime>* arEvent)
{
    BSAutoSpinLock locker(&source->lock);
    ValueEventReceiver<HUDRolloverIsCrime>* requester = static_cast<ValueEventReceiver<HUDRolloverIsCrime>*>(arEvent->requester);
    if (source->value.present) {
        ValueEventReceiver<HUDRolloverIsCrime>::Send(requester, BSTValueEvent<HUDRolloverIsCrime>(source->value.value), 0);
    } else {
        ValueEventReceiver<HUDRolloverIsCrime>::Send(requester, BSTValueEvent<HUDRolloverIsCrime>(), 0);
    }
    return Continue;
}
}   // namespace ns_BSTValueEventSource_HUDRolloverIsCrime_ProcessEvent

// @f4 0x140ad0670  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_HUDCommmandModeEvent_ProcessEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

struct HUDCommmandModeEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<HUDCommmandModeEvent >* BSTSingletonSDMBase_pinstanceS_EventSource_HUDCommmandModeEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<HUDCommmandModeEvent >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDCommmandModeEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDCommmandModeEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDCommmandModeEvent = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_HUDCommmandModeEvent_ProcessEvent

// @f4 0x140ad06b0  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_HUDReinitializedEvent_ProcessEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

struct HUDReinitializedEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<HUDReinitializedEvent >* BSTSingletonSDMBase_pinstanceS_EventSource_HUDReinitializedEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<HUDReinitializedEvent >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDReinitializedEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDReinitializedEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDReinitializedEvent = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_HUDReinitializedEvent_ProcessEvent

// @f4 0x140ad06f0  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_AutoLoadDoorRolloverEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

struct AutoLoadDoorRolloverEvent;
template <class T0>
class BSTValueRequestEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<AutoLoadDoorRolloverEvent > >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_AutoLoadDoorRolloverEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<AutoLoadDoorRolloverEvent > >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_AutoLoadDoorRolloverEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_AutoLoadDoorRolloverEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_AutoLoadDoorRolloverEvent = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_AutoLoadDoorRolloverEvent

// @f4 0x140ad0730  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_HUDCommmandModeEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

template <class T0>
class BSTValueRequestEvent;
struct HUDCommmandModeEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDCommmandModeEvent > >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDCommmandModeEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDCommmandModeEvent > >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDCommmandModeEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDCommmandModeEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDCommmandModeEvent = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_HUDCommmandModeEvent

// @f4 0x140ad0770  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_HUDReinitializedEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

template <class T0>
class BSTValueRequestEvent;
struct HUDReinitializedEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDReinitializedEvent > >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDReinitializedEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDReinitializedEvent > >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDReinitializedEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDReinitializedEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDReinitializedEvent = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_HUDReinitializedEvent

// @f4 0x140ad07b0  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_PickRefStateChangedEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

template <class T0>
class BSTValueRequestEvent;
struct PickRefStateChangedEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<PickRefStateChangedEvent > >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PickRefStateChangedEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<PickRefStateChangedEvent > >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PickRefStateChangedEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PickRefStateChangedEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PickRefStateChangedEvent = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_PickRefStateChangedEvent

// @f4 0x140ad07f0  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_CompanionMenuEnabled {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

template <class T0>
class BSTValueRequestEvent;
class CompanionMenuEnabled;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<CompanionMenuEnabled > >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CompanionMenuEnabled;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<CompanionMenuEnabled > >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CompanionMenuEnabled) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CompanionMenuEnabled->~EventSource();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CompanionMenuEnabled = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_CompanionMenuEnabled

// @f4 0x140ad0830  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_InventoryUpdateEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

template <class T0>
class BSTValueRequestEvent;
class InventoryUpdateEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<InventoryUpdateEvent > >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_InventoryUpdateEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<InventoryUpdateEvent > >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_InventoryUpdateEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_InventoryUpdateEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_InventoryUpdateEvent = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_InventoryUpdateEvent

// @f4 0x140ad0870  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_PlayerCommandTypeEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

template <class T0>
class BSTValueRequestEvent;
class PlayerCommandTypeEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCommandTypeEvent > >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCommandTypeEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCommandTypeEvent > >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCommandTypeEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCommandTypeEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCommandTypeEvent = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_PlayerCommandTypeEvent

// @f4 0x140ad08b0  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_BSTValueRequestEvent_QuickContainerStateRequiresUpdate {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

template <class T0>
class BSTValueRequestEvent;
class QuickContainerStateRequiresUpdate;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateRequiresUpdate > >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateRequiresUpdate;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateRequiresUpdate > >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateRequiresUpdate) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateRequiresUpdate->~EventSource();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateRequiresUpdate = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_BSTValueRequestEvent_QuickContainerStateRequiresUpdate

// @f4 0x140ad08f0  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_InventoryUpdateEvent_ProcessEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

class InventoryUpdateEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<InventoryUpdateEvent >* BSTSingletonSDMBase_pinstanceS_EventSource_InventoryUpdateEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<InventoryUpdateEvent >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_EventSource_InventoryUpdateEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_InventoryUpdateEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_EventSource_InventoryUpdateEvent = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_InventoryUpdateEvent_ProcessEvent

// @f4 0x140ad0930  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_PipboyLightEvent_ProcessEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

class PipboyLightEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<PipboyLightEvent >* BSTSingletonSDMBase_pinstanceS_EventSource_PipboyLightEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<PipboyLightEvent >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_EventSource_PipboyLightEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_PipboyLightEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_EventSource_PipboyLightEvent = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_PipboyLightEvent_ProcessEvent

// @f4 0x140ad0970  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_PlayerCommandTypeEvent_ProcessEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

class PlayerCommandTypeEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<PlayerCommandTypeEvent >* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCommandTypeEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<PlayerCommandTypeEvent >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCommandTypeEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCommandTypeEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCommandTypeEvent = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_PlayerCommandTypeEvent_ProcessEvent

// @f4 0x140ad0d80  bscore/BSTValueEvent.h:385
namespace ns_BSTValueEventSource_HUDRolloverStateEvent_QHasValue {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object with a flag at +0x30 guarded by the lock at +0x38.
struct LockedFlagF30L38 {
    char unk00[0x30];
    bool flag;            // 30
    char pad[0x7];
    BSSpinLock lock;      // 38
};

// src: reasoned name (one instance of a template). Reads the flag under the lock.
bool BSTValueEventSource_HUDRolloverStateEvent_QHasValue(LockedFlagF30L38* object)
{
    BSAutoSpinLock locker(&object->lock);
    return object->flag;
}
}   // namespace ns_BSTValueEventSource_HUDRolloverStateEvent_QHasValue

// @f4 0x140ad1180  bsdevices/UserEventDefines.h:199
namespace ns_UserEvents_QSecondaryActivate {
extern int UserEvents_QSecondaryActivate_local_static_guard;
extern unsigned char UserEvents_QSecondaryActivate_SecondaryActivateStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QSecondaryActivate_SecondaryActivateStr();

void* UserEvents_QSecondaryActivate()
{
    if ((UserEvents_QSecondaryActivate_local_static_guard & 1) == 0)
    {
        UserEvents_QSecondaryActivate_local_static_guard = UserEvents_QSecondaryActivate_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QSecondaryActivate_SecondaryActivateStr, "SecondaryActivate");
        atexit_atonexit(atexit_UserEvents_QSecondaryActivate_SecondaryActivateStr);
    }
    return UserEvents_QSecondaryActivate_SecondaryActivateStr;
}
}   // namespace ns_UserEvents_QSecondaryActivate

// @f4 0x140ad11e0  bsdevices/UserEventDefines.h:203
namespace ns_UserEvents_QSpecialActivate {
extern int UserEvents_QSpecialActivate_local_static_guard;
extern unsigned char UserEvents_QSpecialActivate_SpecialActivateStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QSpecialActivate_SpecialActivateStr();

void* UserEvents_QSpecialActivate()
{
    if ((UserEvents_QSpecialActivate_local_static_guard & 1) == 0)
    {
        UserEvents_QSpecialActivate_local_static_guard = UserEvents_QSpecialActivate_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QSpecialActivate_SpecialActivateStr, "SpecialActivate");
        atexit_atonexit(atexit_UserEvents_QSpecialActivate_SpecialActivateStr);
    }
    return UserEvents_QSpecialActivate_SpecialActivateStr;
}
}   // namespace ns_UserEvents_QSpecialActivate

// @f4 0x140ad1240  shared/ai/ActorValue.h:267
namespace ns_ActorValue_QTELEKINESIS {
// src: reasoned name. What the getter returns: a record whose word at +0x258 is wanted.
struct GotRecord258 {
    char unk00[0x258];
    void* field;  // 258
};

GotRecord258* BSTSingletonImplicit_ActorValue_QInstance(void* source);  // the record for the source

// src: reasoned name (one instance of a getter template). Returns the word at +0x258 of the source's record.
void* ActorValue_QTELEKINESIS(void* source)
{
    return BSTSingletonImplicit_ActorValue_QInstance(source)->field;
}
}   // namespace ns_ActorValue_QTELEKINESIS

// @f4 0x140ad13e0  bscore/bstevent.h:131
namespace ns_BSTEventSource_AutoLoadDoorRolloverEvent_RegisterSink {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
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
    void RegisterSink(BSTEventSink* sink);
};

void BSTEventSource::RegisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingRegisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingRegisters.Push(pSink);
        }
    } else {
        if (sinks.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            sinks.Push(pSink);
        }
    }

    uint32_t unregIdx = pendingUnregisters.Find(pSink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingUnregisters.RemoveFast(unregIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_AutoLoadDoorRolloverEvent_RegisterSink

// @f4 0x140ad1590  bscore/bstevent.h:131
namespace ns_BSTEventSource_HUDReinitializedEvent_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_HUDReinitializedEvent_RegisterSink(RegistrationLists* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(pSink);
	else
		lists->inactive.AddUnique(pSink);
	uint32_t index = lists->pending.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace ns_BSTEventSource_HUDReinitializedEvent_RegisterSink

// @f4 0x140ad1740  bscore/bstevent.h:131
namespace ns_BSTEventSource_PickRefStateChangedEvent_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_PickRefStateChangedEvent_RegisterSink(RegistrationLists* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(pSink);
	else
		lists->inactive.AddUnique(pSink);
	uint32_t index = lists->pending.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace ns_BSTEventSource_PickRefStateChangedEvent_RegisterSink

// @f4 0x140ad18f0  bscore/bstevent.h:131
namespace ns_BSTEventSource_BSTValueRequestEvent_HUDCommmandModeEvent_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_BSTValueRequestEvent_HUDCommmandModeEvent_RegisterSink(RegistrationLists* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(pSink);
	else
		lists->inactive.AddUnique(pSink);
	uint32_t index = lists->pending.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_HUDCommmandModeEvent_RegisterSink

// @f4 0x140ad1aa0  bscore/bstevent.h:131
namespace ns_BSTEventSource_BSTValueRequestEvent_HUDRolloverIsCrime_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_BSTValueRequestEvent_HUDRolloverIsCrime_RegisterSink(RegistrationLists* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(pSink);
	else
		lists->inactive.AddUnique(pSink);
	uint32_t index = lists->pending.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_HUDRolloverIsCrime_RegisterSink

// @f4 0x140ad1c50  bscore/bstevent.h:131
namespace ns_BSTEventSource_BSTValueRequestEvent_HUDRolloverStateEvent_RegisterSink {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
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
    void RegisterSink(BSTEventSink* sink);
};

void BSTEventSource::RegisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingRegisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingRegisters.Push(pSink);
        }
    } else {
        if (sinks.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            sinks.Push(pSink);
        }
    }

    uint32_t unregIdx = pendingUnregisters.Find(pSink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingUnregisters.RemoveFast(unregIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_HUDRolloverStateEvent_RegisterSink

// @f4 0x140ad1e00  bscore/bstevent.h:131
namespace ns_BSTEventSource_RegisterSink_PlayerActivatePickRefEvent {
// A list of pointers held in the engine's growable array.
struct EntryList
{
    BSTArrayHeapAllocator storage;   // 00
    BSTArrayBase base;               // 10
};

// Keeps pointers in three lists behind a spin lock: the active list, the
// alternate list used while the flag is set, and the list of pending entries.
struct EntryQueue
{
    BSSpinLock lock;         // 00
    EntryList current;       // 08
    EntryList alternate;     // 20
    EntryList pending;       // 38
    uint8_t useAlternate;    // 50
};

// Waits for the lock and takes it.
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount);

void BSTEventSource_RegisterSink_PlayerActivatePickRefEvent(EntryQueue* queue, void* pSink)
{
    if (!pSink)
        return;

    BSSpinLock_Lock(&queue->lock, 0);
    if (queue->useAlternate > 0)
    {
        EntryList* list = &queue->alternate;
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < list->base.size && index == (uint32_t)-1; ++i)
        {
            if (static_cast<void* const*>(list->storage.data)[i] == pSink)
                index = i;
        }
        if (index == (uint32_t)-1)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&list->storage);
            index = list->base.AddUninitialized(allocator, list->storage.capacity, sizeof(void*));
            if (index != (uint32_t)-1)
            {
                void** slot = static_cast<void**>(list->storage.data) + index;
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        EntryList* list = &queue->current;
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < list->base.size && index == (uint32_t)-1; ++i)
        {
            if (static_cast<void* const*>(list->storage.data)[i] == pSink)
                index = i;
        }
        if (index == (uint32_t)-1)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&list->storage);
            index = list->base.AddUninitialized(allocator, list->storage.capacity, sizeof(void*));
            if (index != (uint32_t)-1)
            {
                void** slot = static_cast<void**>(list->storage.data) + index;
                if (slot)
                    *slot = pSink;
            }
        }
    }

    EntryList& pending = queue->pending;
    uint32_t pendingCount = pending.base.size;
    uint32_t pendingIndex = (uint32_t)-1;
    for (uint32_t i = 0; i < pendingCount && pendingIndex == (uint32_t)-1; ++i)
    {
        if (static_cast<void* const*>(pending.storage.data)[i] == pSink)
            pendingIndex = i;
    }
    if (pendingIndex != (uint32_t)-1)
    {
        uint32_t tail = pending.base.size - pendingIndex - 1;
        uint32_t count = tail < 1 ? tail : 1;
        pending.base.MoveItems(pending.storage.data, pendingIndex,
            pending.base.size - count, count, sizeof(void*));
        --pending.base.size;
    }

    uint32_t lockCount = queue->lock.lockCount;
    if (lockCount - 1 == 0)
    {
        queue->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&queue->lock.lockCount, 0, lockCount);
    }
    else
    {
        _InterlockedDecrement((long*)&queue->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_RegisterSink_PlayerActivatePickRefEvent

// @f4 0x140ad1fb0  bscore/bstevent.h:131
namespace ns_BSTEventSource_RegisterSink_PlayerCrosshairModeEvent {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_RegisterSink_PlayerCrosshairModeEvent(RegistrationLists* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(pSink);
	else
		lists->inactive.AddUnique(pSink);
	uint32_t index = lists->pending.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace ns_BSTEventSource_RegisterSink_PlayerCrosshairModeEvent

// @f4 0x140ad2160  bscore/bstevent.h:131
namespace ns_BSTEventSource_CompanionMenuEnabled_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_CompanionMenuEnabled_RegisterSink(RegistrationLists* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(pSink);
	else
		lists->inactive.AddUnique(pSink);
	uint32_t index = lists->pending.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace ns_BSTEventSource_CompanionMenuEnabled_RegisterSink

// @f4 0x140ad2310  bscore/bstevent.h:131
namespace ns_BSTEventSource_InventoryUpdateEvent_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_InventoryUpdateEvent_RegisterSink(RegistrationLists* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(pSink);
	else
		lists->inactive.AddUnique(pSink);
	uint32_t index = lists->pending.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace ns_BSTEventSource_InventoryUpdateEvent_RegisterSink

// @f4 0x140ad24c0  bscore/bstevent.h:131
namespace ns_BSTEventSource_PlayerCommandTypeEvent_RegisterSink {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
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
    void RegisterSink(BSTEventSink* sink);
};

void BSTEventSource::RegisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingRegisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingRegisters.Push(pSink);
        }
    } else {
        if (sinks.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            sinks.Push(pSink);
        }
    }

    uint32_t unregIdx = pendingUnregisters.Find(pSink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingUnregisters.RemoveFast(unregIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_PlayerCommandTypeEvent_RegisterSink

// @f4 0x140ad2670  bscore/bstevent.h:131
namespace ns_BSTEventSource_QuickContainerStateRequiresUpdate_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_QuickContainerStateRequiresUpdate_RegisterSink(RegistrationLists* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(pSink);
	else
		lists->inactive.AddUnique(pSink);
	uint32_t index = lists->pending.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace ns_BSTEventSource_QuickContainerStateRequiresUpdate_RegisterSink

// @f4 0x140ad2820  bscore/bstevent.h:131
namespace ns_BSTEventSource_RolloverSuppressedEvent_RegisterSink {
extern const unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

void BSSpinLock_Lock(BSSpinLock* lock, const char* id);  // BSSpinLock::Lock  // src: PDB 1.10.155

struct BSTEventSink  // src: PDB 1.10.155
{
    virtual ~BSTEventSink() throw();
    virtual uint32_t ProcessEvent(const void* arEvent, void* arSource);
};

template <class T>
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase  // src: PDB 1.10.155
{
    uint32_t Find(const T& item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < this->size && index == 0xFFFFFFFF; ++i) {
            if (((const T*)this->data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void QRemove(uint32_t index)
    {
        uint32_t count = 1;
        uint32_t tail = this->size - index - 1;
        if (tail < count) {
            count = tail;
        }
        this->MoveItems(this->data, index, this->size - count, count, sizeof(T));
        --this->size;
    }
};

struct BSTEventSource  // src: PDB 1.10.155
{
    BSSpinLock mLock;
    BSTArray<BSTEventSink*> pSinksA;
    BSTArray<BSTEventSink*> pPendingRegistersA;
    BSTArray<BSTEventSink*> pPendingUnregistersA;
    uint8_t cNotifying;
};

struct AllocatorFunctorStorage
{
    const void* vftable;
    void* allocator;
};

// BSTEventSource<RolloverSuppressedEvent>::RegisterSink  // src: PDB 1.10.155
void BSTEventSource_RolloverSuppressedEvent_RegisterSink(BSTEventSource* this_, BSTEventSink* pSink)
{
    if (pSink == nullptr)
        return;

    BSSpinLock_Lock(&this_->mLock, nullptr);

    BSTArray<BSTEventSink*>* target;
    if (this_->cNotifying > 0) {
        target = &this_->pPendingRegistersA;
        if (target->Find(pSink) == 0xFFFFFFFF) {
            AllocatorFunctorStorage functor;
            functor.vftable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            functor.allocator = target;
            uint32_t index = target->AddUninitialized(
                reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor),
                target->capacity, 8);
            if (index != 0xFFFFFFFF) {
                BSTEventSink** dest = (BSTEventSink**)target->data + index;
                if (dest)
                    *dest = pSink;
            }
        }
    } else {
        target = &this_->pSinksA;
        if (target->Find(pSink) == 0xFFFFFFFF) {
            AllocatorFunctorStorage functor;
            functor.vftable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            functor.allocator = target;
            uint32_t index = target->AddUninitialized(
                reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor),
                target->capacity, 8);
            if (index != 0xFFFFFFFF) {
                BSTEventSink** dest = (BSTEventSink**)target->data + index;
                if (dest)
                    *dest = pSink;
            }
        }
    }

    uint32_t unregIndex = this_->pPendingUnregistersA.Find(pSink);
    if (unregIndex != 0xFFFFFFFF) {
        this_->pPendingUnregistersA.QRemove(unregIndex);
    }

    long lockCount = this_->mLock.lockCount;
    if (lockCount - 1 == 0) {
        this_->mLock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&this_->mLock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&this_->mLock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_RolloverSuppressedEvent_RegisterSink

// @f4 0x140ad29d0  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_BSTEventSink_HUDCommmandModeEvent(void* storage, uint32_t first, uint32_t count)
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

// @f4 0x140ad2a30  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSTEventSink_HUDReinitializedEvent {
void BSTArray_RemoveFast_BSTEventSink_HUDReinitializedEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BSTEventSink_HUDReinitializedEvent

// @f4 0x140ad2a90  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_BSTValueRequestEvent_AutoLoadDoorRolloverEvent(void* storage, uint32_t first, uint32_t count)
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

// @f4 0x140ad2af0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSTValueRequestEvent_HUDCommmandModeEvent {
void BSTArray_RemoveFast_BSTValueRequestEvent_HUDCommmandModeEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BSTValueRequestEvent_HUDCommmandModeEvent

// @f4 0x140ad2b50  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_BSTValueRequestEvent_HUDReinitializedEvent(void* storage, uint32_t first, uint32_t count)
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

// @f4 0x140ad2bb0  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_BSTValueRequestEvent_PickRefStateChangedEvent(void* storage, uint32_t first, uint32_t count)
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

// @f4 0x140ad2c10  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_BSTValueRequestEvent_CompanionMenuEnabled(void* storage, uint32_t first, uint32_t count)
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

// @f4 0x140ad2c70  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_BSTValueRequestEvent_InventoryUpdateEvent(void* storage, uint32_t first, uint32_t count)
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

// @f4 0x140ad2cd0  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_BSTValueRequestEvent_PlayerCommandTypeEvent(void* storage, uint32_t first, uint32_t count)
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

// @f4 0x140ad2d30  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_BSTValueRequestEvent_QuickContainerStateRequiresUpdate(void* storage, uint32_t first, uint32_t count)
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

// @f4 0x140ad2d90  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSTEventSink_InventoryUpdateEvent {
void BSTArray_RemoveFast_BSTEventSink_InventoryUpdateEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BSTEventSink_InventoryUpdateEvent

// @f4 0x140ad2df0  bscore/BSTArray.inl:1146
void BSTArray_BSTEventSink_PipboyLightEvent_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t first, uint32_t count)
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

// @f4 0x140ad2e50  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSTEventSink_PlayerCommandTypeEvent {
void BSTArray_RemoveFast_BSTEventSink_PlayerCommandTypeEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BSTEventSink_PlayerCommandTypeEvent

// @f4 0x140ad2f30  bscore/BSTOptional.h:242
namespace ns_BSTOptional_AutoLoadDoorRolloverData_SetValue {
extern "C" void BSFixedStringCS_operator_assign(void* self, void* src);
extern "C" void BSFixedStringCS_ctor_2(void* self, void* src);

struct BSTOptional_AutoLoadDoorRolloverData_SetValue_Struct {
    uint32_t unk00;
    uint32_t unk04;
    uint64_t unk08;
    uint8_t unk10;
};

extern "C" void BSTOptional_AutoLoadDoorRolloverData_SetValue(BSTOptional_AutoLoadDoorRolloverData_SetValue_Struct* self, uint32_t* arValue)
{
    uint32_t value = *arValue;
    uint8_t* p = reinterpret_cast<uint8_t*>(arValue) + 8;
    self->unk00 = value;
    if (self->unk10 != 0) {
        BSFixedStringCS_operator_assign(reinterpret_cast<uint8_t*>(self) + 8, p);
    } else {
        BSFixedStringCS_ctor_2(reinterpret_cast<uint8_t*>(self) + 8, p);
        self->unk10 = 1;
    }
}
}   // namespace ns_BSTOptional_AutoLoadDoorRolloverData_SetValue

// @f4 0x140ad3020  bscore/BSTOptional.h:258
namespace ns_BSTOptional_BSTOptional_BGSLocalizedString_SetValue {
uint64_t BSFixedStringCS_ctor_2();
uint64_t BSFixedStringCS_dtor();
uint64_t BSFixedStringCS_operator_assign();

struct ObservedLayout1 {
    uint8_t unknown0[8];
    uint8_t field8;
    uint8_t unknown9[7];
    uint8_t field10;
};

void BSTOptional_BSTOptional_BGSLocalizedString_SetValue(ObservedLayout1* typed1, uint64_t arValue)
{
    const uint8_t value61 = typed1->field10;
    if (!(value61 == 0)) {
        if (!(arValue == reinterpret_cast<uintptr_t>(typed1))) {
            const uint8_t value201 = *reinterpret_cast<const uint8_t*>(arValue + 0x8);
            if (!(value201 == 0)) {
                const uint8_t value261 = typed1->field8;
                if (!(value261 == 0)) {
                    BSFixedStringCS_operator_assign();
                } else {
                    BSFixedStringCS_ctor_2();
                    typed1->field8 = 1;
                }
            } else {
                const uint8_t value571 = typed1->field8;
                if (!(value571 == 0)) {
                    BSFixedStringCS_dtor();
                    typed1->field8 = 0;
                }
            }
        }
    } else {
        typed1->field8 = 0;
        const uint8_t value821 = *reinterpret_cast<const uint8_t*>(arValue + 0x8);
        if (!(value821 == 0)) {
            BSFixedStringCS_ctor_2();
            typed1->field8 = 1;
        }
        typed1->field10 = 1;
    }
}
}   // namespace ns_BSTOptional_BSTOptional_BGSLocalizedString_SetValue

// @f4 0x140ad3090  bscore/BSTOptional.h:242
namespace ns_BSTOptional_BGSLocalizedString_SetValue {
// src: reasoned name. An optional value with its flag at +0x8.
struct OptionalAssignedF8 {
    char value[0x8];  // 00
    bool present;       // 8
};

void BSFixedStringCS_operator_assign(OptionalAssignedF8* optional, const void* value);  // assigns over the held value
void BSFixedStringCS_ctor_2(OptionalAssignedF8* optional, const void* value);  // constructs the value in place

// src: reasoned name (one instance of an optional assignment template). Assigns over the held value, or
// constructs it and marks it held when the optional is empty.
void BSTOptional_BGSLocalizedString_SetValue(OptionalAssignedF8* optional, const void* arValue)
{
    if (optional->present) {
        BSFixedStringCS_operator_assign(optional, arValue);
    } else {
        BSFixedStringCS_ctor_2(optional, arValue);
        optional->present = true;
    }
}
}   // namespace ns_BSTOptional_BGSLocalizedString_SetValue

// @f4 0x140ad30c0  bscore/BSTOptional.h:258
namespace ns_BSTOptional_BGSObjectInstance_SetValue {
// src: reasoned name. An optional value with its flag at +0x10.
struct OptionalAssignedF10 {
    char value[0x10];  // 00
    bool present;       // 10
};

void BGSObjectInstance_operator_assign(OptionalAssignedF10* optional, const void* value);  // assigns over the held value
void BGSObjectInstance_ctor(OptionalAssignedF10* optional, const void* value);  // constructs the value in place

// src: reasoned name (one instance of an optional assignment template). Assigns over the held value, or
// constructs it and marks it held when the optional is empty.
void BSTOptional_BGSObjectInstance_SetValue(OptionalAssignedF10* optional, const void* arValue)
{
    if (optional->present) {
        BGSObjectInstance_operator_assign(optional, arValue);
    } else {
        BGSObjectInstance_ctor(optional, arValue);
        optional->present = true;
    }
}
}   // namespace ns_BSTOptional_BGSObjectInstance_SetValue

// @f4 0x140ad3210  bscore/BSTOptional.h:258
namespace ns_BSTOptional_SetValue {
struct BSTEventValueData
{
    int m0;
    int m4;
    int m8;
    int mc;
    void* m10;
    void* m18;
    int m20;
    uint8_t pad24[0x4];
    unsigned char m28;
    uint8_t pad29[0x3];
    int m2c;
    bool m30;
    uint8_t pad31[0x7];
    bool m38;
    uint8_t pad39[0x7];
    unsigned char m40;
};

struct BSTOptional
{
    int m0;
    int m4;
    int m8;
    int mc;
    void* m10;
    void* m18;
    int m20;
    uint8_t pad24[0x4];
    unsigned char m28;
    uint8_t pad29[0x3];
    int m2c;
    bool m30;
    uint8_t pad31[0x7];
    bool m38;
    uint8_t pad39[0x7];
    unsigned char m40;
    uint8_t pad41[0x7];
    bool hasValue;

    void SetValue(BSTEventValueData& arValue);
};

void BSTOptional_ViewCasterUpdateData_SetValue(void*, void*);

void BSTOptional::SetValue(BSTEventValueData& arValue)
{
    if (hasValue)
    {
        if (&arValue != (void*)this)
        {
            if (arValue.m38)
            {
                BSTOptional_ViewCasterUpdateData_SetValue(this, &arValue);
            }
            else if (m38)
            {
                if (m30)
                {
                    m30 = 0;
                }
                m38 = 0;
            }
        }
        m40 = arValue.m40;
        return;
    }
    m38 = 0;
    if (arValue.m38)
    {
        m0 = arValue.m0;
        m4 = arValue.m4;
        m8 = arValue.m8;
        mc = arValue.mc;
        m10 = arValue.m10;
        m18 = arValue.m18;
        m20 = arValue.m20;
        m28 = arValue.m28;
        (&m30)[0] = 0;
        if (arValue.m30)
        {
            m2c = arValue.m2c;
            (&m30)[0] = 1;
        }
        m38 = 1;
    }
    m40 = arValue.m40;
    (&hasValue)[0] = 1;
}
}   // namespace ns_BSTOptional_SetValue

// @f4 0x140ad3320  bscore/BSTValueEvent.h:367
namespace ns_BSTValueEventSource_HUDCommmandModeEvent_SetValue {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. BSTValueEventSource<Event> for a one-byte event, seen as its fields: the held value, its
// flag and the lock guarding them.
struct ValueSourceFields1 {
    void* vtable;      // 00
    uint8_t value;     // 08
    bool present;      // 09
    char pad0A[2];     // 0A
    BSSpinLock lock;   // 0C
};

void BSTValueEventSource_HUDCommmandModeEvent_BroadcastEvent(ValueSourceFields1* source) throw();  // sends the new value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, stores the value (marking it held) and sends it to the sinks.
void BSTValueEventSource_HUDCommmandModeEvent_SetValue(ValueSourceFields1* source, const uint8_t* arValue)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->value = *arValue;
    } else {
        source->value = *arValue;
        source->present = true;
    }
    BSTValueEventSource_HUDCommmandModeEvent_BroadcastEvent(source);
}
}   // namespace ns_BSTValueEventSource_HUDCommmandModeEvent_SetValue

// @f4 0x140ad33f0  bscore/BSTOptional.h:275
namespace ns_BSTOptional_ShowRolloverParameters_SetValueIfDifferent {
// BSTOptional_ShowRolloverParameters_SetValueIfDifferent: 173 bytes.
// Real name (PC_PDB_2019): BSTOptional<ShowRolloverParameters>::SetValueIfDifferent
// Declaration: bool BSTOptional<ShowRolloverParameters>::SetValueIfDifferent(ShowRolloverParameters const& arValue)
// Decorated: ?SetValueIfDifferent@?$BSTOptional@VShowRolloverParameters@@@@QEAA_NAEBVShowRolloverParameters@@@Z
// Original source file: Game/Interface/HUD/HUDRolloverModel.cpp
// Tag it: // src: PC_PDB_2019 0x140ad33f0   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x140ad33f0` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`


// src: PC_PDB_2019 (BSFixedString: a pooled string, equal when the pool entries are the same)
class BSFixedString
{
public:
    bool operator==(const BSFixedString& arRHS) const { return pData == arRHS.pData; }

    const char* pData;
};

namespace UserEvents {
// src: PC_PDB_2019 (UserEvents::INPUT_CONTEXT_ID)
enum INPUT_CONTEXT_ID
{
};
}

// src: PC_PDB_2019 (ShowRolloverParameters)
class ShowRolloverParameters
{
public:
    ShowRolloverParameters(const ShowRolloverParameters& arOther) throw();
    ShowRolloverParameters& operator=(const ShowRolloverParameters& arOther) throw();

    bool operator==(const ShowRolloverParameters& arOther) const
    {
        return ActivateButtonEnabled == arOther.ActivateButtonEnabled
            && SecondaryButtonEnabled == arOther.SecondaryButtonEnabled
            && Holotape == arOther.Holotape
            && Legendary == arOther.Legendary
            && TaggedForSearch == arOther.TaggedForSearch
            && RolloverNoun == arOther.RolloverNoun
            && ActivateButtonText == arOther.ActivateButtonText
            && ActivateButtonTextSecondary == arOther.ActivateButtonTextSecondary
            && InputContextOverride == arOther.InputContextOverride;
    }

    BSFixedString RolloverNoun;                         // 00
    BSFixedString ActivateButtonText;                   // 08
    BSFixedString ActivateButtonTextSecondary;          // 10
    bool ActivateButtonEnabled;                         // 18
    bool SecondaryButtonEnabled;                        // 19
    bool Holotape;                                      // 1a
    bool Legendary;                                     // 1b
    bool TaggedForSearch;                               // 1c
    UserEvents::INPUT_CONTEXT_ID InputContextOverride;  // 20
};

// src: PC_PDB_2019 0x140ad33f0
template <class T>
class BSTOptional
{
public:
    T& Value() { return *reinterpret_cast<T*>(&AlignedBuffer); }
    const T& Value() const { return *reinterpret_cast<const T*>(&AlignedBuffer); }

    bool SetValueIfDifferent(const T& arValue);
    bool operator==(const T& arValue) const { return hasValue && Value() == arValue; }


    union
    {
        double dAlign;
        char Buffer[sizeof(T)];
    } AlignedBuffer;        // 00
    bool hasValue;          // 28
};

template <class T>
bool BSTOptional<T>::SetValueIfDifferent(const T& arValue)
{
    const bool bDifferent = !(*this == arValue);
    if (bDifferent) {
        if (hasValue) {
            Value() = arValue;
        } else {
            new (&AlignedBuffer) T(arValue);
            hasValue = true;
        }
    }
    return bDifferent;
}

template bool BSTOptional<ShowRolloverParameters>::SetValueIfDifferent(const ShowRolloverParameters&);
}   // namespace ns_BSTOptional_ShowRolloverParameters_SetValueIfDifferent

// @f4 0x140ad3550  bscore/BSTValueEvent.h:353
namespace ns_BSTValueEventSource_HUDRolloverStateEvent_SetValueIfDifferent {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object whose value at +8 is guarded by the lock at +0x38.
struct LockedValueOwner38 {
    void* vtable;          // 00
    char value[0x30];      // 08
    BSSpinLock lock;       // 38
};

bool BSTOptional_ShowRolloverParameters_SetValueIfDifferent(void* value, const void* newValue) throw();  // stores the value; whether it changed
void BSTValueEventSource_HUDRolloverStateEvent_BroadcastEvent(LockedValueOwner38* owner) throw();          // tells the owner's listeners

// src: reasoned name (one instance of a template). Under the lock, stores the value and, when it changed, tells
// the listeners; returns whether it changed.
bool BSTValueEventSource_HUDRolloverStateEvent_SetValueIfDifferent(LockedValueOwner38* owner, const void* arValue)
{
    BSAutoSpinLock locker(&owner->lock);
    bool changed = BSTOptional_ShowRolloverParameters_SetValueIfDifferent(owner->value, arValue);
    if (changed) {
        BSTValueEventSource_HUDRolloverStateEvent_BroadcastEvent(owner);
    }
    return changed;
}
}   // namespace ns_BSTValueEventSource_HUDRolloverStateEvent_SetValueIfDifferent

// @f4 0x140ad3790  bscore/bstevent.h:166
namespace ns_BSTEventSource_AutoLoadDoorRolloverEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTEventSink_AutoLoadDoorRolloverEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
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
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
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

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_BSTEventSink_AutoLoadDoorRolloverEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_AutoLoadDoorRolloverEvent_UnregisterSink

// @f4 0x140ad3930  bscore/bstevent.h:166
namespace ns_BSTEventSource_HUDReinitializedEvent_UnregisterSink {
struct EventSink;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount);

// An array of sink pointers.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_BSTEventSink_HUDReinitializedEvent(uint32_t index, uint32_t count);

    EventSink** GetData() const { return static_cast<EventSink**>(data); }

    uint32_t Find(EventSink* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i) {
            if (GetData()[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void PushBack(EventSink* item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, currentCapacity, sizeof(EventSink*));
        if (index != 0xFFFFFFFF) {
            new (GetData() + index) EventSink*(item);
        }
    }

    void RemoveFast(uint32_t index, uint32_t count)
    {
        uint32_t remaining = size - index - count;
        uint32_t moved = remaining < count ? remaining : count;
        MoveItems(data, index, size - moved, moved, sizeof(EventSink*));
        size -= count;
    }
};

// An event source: the sinks, the sinks waiting to be added and removed, and a flag set while it notifies.
struct EventSource {
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;

    void BSTEventSource_HUDReinitializedEvent_UnregisterSink(EventSink* sink);
};

void EventSource::BSTEventSource_HUDReinitializedEvent_UnregisterSink(EventSink* pSink)
{
    if (pSink) {
        BSSpinLock_Lock(&lock, 0);
        if (notifying > 0) {
            if (pendingUnregisters.Find(pSink) == 0xFFFFFFFF) {
                pendingUnregisters.PushBack(pSink);
            }
        } else {
            uint32_t index = sinks.Find(pSink);
            if (index != 0xFFFFFFFF) {
                sinks.BSTArray_RemoveFast_BSTEventSink_HUDReinitializedEvent(index, 1);
            }
        }
        uint32_t index = pendingRegisters.Find(pSink);
        if (index != 0xFFFFFFFF) {
            pendingRegisters.RemoveFast(index, 1);
        }
        uint32_t count = lock.lockCount;
        if (count - 1 == 0) {
            lock.owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
        } else {
            _InterlockedDecrement((long*)&lock.lockCount);
        }
    }
}
}   // namespace ns_BSTEventSource_HUDReinitializedEvent_UnregisterSink

// @f4 0x140ad3ad0  bscore/bstevent.h:166
namespace ns_BSTEventSource_PickRefStateChangedEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTEventSink_PickRefStateChangedEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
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
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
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

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_BSTEventSink_PickRefStateChangedEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_PickRefStateChangedEvent_UnregisterSink

// @f4 0x140ad3c70  bscore/bstevent.h:166
namespace ns_BSTEventSource_BSTValueRequestEvent_HUDCommmandModeEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTValueRequestEvent_HUDCommmandModeEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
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
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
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

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_BSTValueRequestEvent_HUDCommmandModeEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_HUDCommmandModeEvent_UnregisterSink

// @f4 0x140ad3e10  bscore/bstevent.h:166
namespace ns_BSTEventSource_BSTValueRequestEvent_HUDRolloverIsCrime_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTValueRequestEvent_HUDRolloverIsCrime(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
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
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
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

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_BSTValueRequestEvent_HUDRolloverIsCrime(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_HUDRolloverIsCrime_UnregisterSink

// @f4 0x140ad3fb0  bscore/bstevent.h:166
namespace ns_BSTEventSource_BSTValueRequestEvent_HUDRolloverStateEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTValueRequestEvent_HUDRolloverStateEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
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
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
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

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_BSTValueRequestEvent_HUDRolloverStateEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_HUDRolloverStateEvent_UnregisterSink

// @f4 0x140ad4150  bscore/bstevent.h:166
namespace ns_BSTEventSource_UnregisterSink_PlayerActivatePickRefEvent {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTValueRequestEvent_PlayerActivatePickRefEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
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
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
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

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_BSTValueRequestEvent_PlayerActivatePickRefEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_UnregisterSink_PlayerActivatePickRefEvent

// @f4 0x140ad42f0  bscore/bstevent.h:166
namespace ns_BSTEventSource_UnregisterSink_PlayerCrosshairModeEvent {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTValueRequestEvent_PlayerCrosshairModeEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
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
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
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

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_BSTValueRequestEvent_PlayerCrosshairModeEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_UnregisterSink_PlayerCrosshairModeEvent

// @f4 0x140ad4490  bscore/bstevent.h:166
namespace ns_BSTEventSource_CompanionMenuEnabled_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTEventSink_CompanionMenuEnabled(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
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
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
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

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_BSTEventSink_CompanionMenuEnabled(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_CompanionMenuEnabled_UnregisterSink

// @f4 0x140ad4630  bscore/bstevent.h:166
namespace ns_BSTEventSource_InventoryUpdateEvent_UnregisterSink {
class BSTEventSink;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase {
    BSTEventSink** GetData() const { return static_cast<BSTEventSink**>(data); }

    uint32_t GetItemIndex(BSTEventSink* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i) {
            if (GetData()[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void PushBack(BSTEventSink* item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, currentCapacity, sizeof(BSTEventSink*));
        if (index != 0xFFFFFFFF) {
            new (GetData() + index) BSTEventSink*(item);
        }
    }

    void RemoveFast(uint32_t index, uint32_t count)
    {
        uint32_t remaining = size - index - count;
        uint32_t moved = remaining < count ? remaining : count;
        MoveItems(data, index, size - moved, moved, sizeof(BSTEventSink*));
        size -= count;
    }

    void BSTArray_RemoveFast_BSTEventSink_InventoryUpdateEvent(uint32_t index, uint32_t count);
};

struct EventSource {
    BSSpinLock lock;                // 00
    SinkArray sinks;                // 08
    SinkArray pendingRegisters;     // 20
    SinkArray pendingUnregisters;   // 38
    uint8_t notifying;              // 50

    void Unlock()
    {
        lock.Unlock();
    }

    void BSTEventSource_InventoryUpdateEvent_UnregisterSink(BSTEventSink* sink);
};

// Removes a sink: deferred while events are being sent, at once otherwise; a pending registration is dropped.
void EventSource::BSTEventSource_InventoryUpdateEvent_UnregisterSink(BSTEventSink* pSink)
{
    if (!pSink) {
        return;
    }
    BSSpinLock_Lock(&lock, 0);
    if (notifying > 0) {
        if (pendingUnregisters.GetItemIndex(pSink) == 0xFFFFFFFF) {
            pendingUnregisters.PushBack(pSink);
        }
    } else {
        uint32_t index = sinks.GetItemIndex(pSink);
        if (index != 0xFFFFFFFF) {
            sinks.BSTArray_RemoveFast_BSTEventSink_InventoryUpdateEvent(index, 1);
        }
    }
    uint32_t pending = pendingRegisters.GetItemIndex(pSink);
    if (pending != 0xFFFFFFFF) {
        pendingRegisters.RemoveFast(pending, 1);
    }
    Unlock();
}
}   // namespace ns_BSTEventSource_InventoryUpdateEvent_UnregisterSink

// @f4 0x140ad47d0  bscore/bstevent.h:166
namespace ns_BSTEventSource_PlayerCommandTypeEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTEventSink_PlayerCommandTypeEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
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
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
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

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_BSTEventSink_PlayerCommandTypeEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_PlayerCommandTypeEvent_UnregisterSink

// @f4 0x140ad4970  bscore/bstevent.h:166
namespace ns_BSTEventSource_QuickContainerStateRequiresUpdate_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTEventSink_QuickContainerStateRequiresUpdate(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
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
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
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

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_BSTEventSink_QuickContainerStateRequiresUpdate(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_QuickContainerStateRequiresUpdate_UnregisterSink

// @f4 0x140ad4b10  bscore/bstevent.h:166
namespace ns_BSTEventSource_RolloverSuppressedEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTEventSink_RolloverSuppressedEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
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
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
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

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_BSTEventSink_RolloverSuppressedEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_RolloverSuppressedEvent_UnregisterSink

// @f4 0x142a814d0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDRolloverModel {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDRolloverModel();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDRolloverModel() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDRolloverModel);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDRolloverModel

// @f4 0x142a81500  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_HUDRolloverModel()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a81510  bscore/bstsingleton.h:138
// A 3x4 orientation transform stored as three rows of four floats.
struct Transform {
    float r0c0, r0c1, r0c2, r0c3;
    float r1c0, r1c1, r1c2, r1c3;
    float r2c0, r2c1, r2c2, r2c3;
};

extern "C" {
extern Transform Scaleform_Render_Matrix3x4_float_Identity;
}

// Reset the transform to the identity orientation.  // src: RTTI of the global transform object
void init_Scaleform_Render_Matrix3x4_float_Identity_HUDRolloverModel()
{
    uint64_t z = 0;
    *(uint64_t*)&Scaleform_Render_Matrix3x4_float_Identity.r0c0 = z;
    *(uint64_t*)&Scaleform_Render_Matrix3x4_float_Identity.r1c0 = z;
    *(uint64_t*)&Scaleform_Render_Matrix3x4_float_Identity.r2c2 = z;
    Scaleform_Render_Matrix3x4_float_Identity.r0c0 = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.r1c1 = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.r2c2 = 1.0f;
    *(uint64_t*)&Scaleform_Render_Matrix3x4_float_Identity.r0c2 = z;
    *(uint64_t*)&Scaleform_Render_Matrix3x4_float_Identity.r1c2 = z;
    *(uint64_t*)&Scaleform_Render_Matrix3x4_float_Identity.r2c0 = z;
}

// @f4 0x142a81560  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDRolloverModel {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDRolloverModel;

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDRolloverModel()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDRolloverModel);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDRolloverModel

// @f4 0x142a81570  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDRolloverModel {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDRolloverModel;

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDRolloverModel()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDRolloverModel);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDRolloverModel

// @f4 0x142a81580  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_HUDRolloverModel {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_HUDRolloverModel;

void init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_HUDRolloverModel()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_HUDRolloverModel);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_HUDRolloverModel

// @f4 0x142a81590  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_HUDRolloverModel {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_HUDRolloverModel;

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_HUDRolloverModel()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_HUDRolloverModel);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_HUDRolloverModel

// @f4 0x142a815a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_HUDRolloverModel {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_HUDRolloverModel;

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_HUDRolloverModel()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_HUDRolloverModel);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_HUDRolloverModel

// @f4 0x142a815b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_HUDRolloverModel {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_HUDRolloverModel;

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_HUDRolloverModel()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_HUDRolloverModel);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_HUDRolloverModel

// @f4 0x142a815c0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_HUDRolloverModel {
extern float DEG_1_HUDRolloverModel;
extern float DEG_15_HUDRolloverModel;

// Derives one global setting from another at startup.
void init_DEG_15_HUDRolloverModel()
{
    DEG_15_HUDRolloverModel = DEG_1_HUDRolloverModel * 15.0f;
}
}   // namespace ns_init_DEG_15_HUDRolloverModel

// @f4 0x142a815e0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_HUDRolloverModel {
extern float DEG_TO_RAD_HUDRolloverModel;
extern float DEG_1_HUDRolloverModel;

void init_DEG_1_HUDRolloverModel()
{
    DEG_1_HUDRolloverModel = DEG_TO_RAD_HUDRolloverModel;
}
}   // namespace ns_init_DEG_1_HUDRolloverModel

// @f4 0x142a81600  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_HUDRolloverModel[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_HUDRolloverModel()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_HUDRolloverModel, 0);
}

// @f4 0x142a81610  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_HUDRolloverModel {
extern float fHk2BSScaleSC_HUDRolloverModel;
extern float fBS2HkScaleSC_HUDRolloverModel;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_HUDRolloverModel()
{
    fBS2HkScaleSC_HUDRolloverModel = 1.0f / fHk2BSScaleSC_HUDRolloverModel;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_HUDRolloverModel

// @f4 0x142a81630  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDRolloverModel {
extern float DEG_15_HUDRolloverModel;
extern float fMaxAngleToConsiderForwardC_HUDRolloverModel;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDRolloverModel()
{
    fMaxAngleToConsiderForwardC_HUDRolloverModel = DEG_15_HUDRolloverModel;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDRolloverModel

// @f4 0x142a81650  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_HUDRolloverModel {
extern float DEG_15_HUDRolloverModel;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_HUDRolloverModel;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_HUDRolloverModel()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_HUDRolloverModel = DEG_15_HUDRolloverModel;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_HUDRolloverModel

// @f4 0x142a81670  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_HUDRolloverModel {
extern float DEG_1_HUDRolloverModel;
extern float fSmallAngleS_HUDRolloverModel;

void init_Movement_Constants_fSmallAngleS_HUDRolloverModel()
{
    fSmallAngleS_HUDRolloverModel = DEG_1_HUDRolloverModel;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_HUDRolloverModel

// @f4 0x142a81690  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_HUDRolloverModel {
extern float DEG_1_HUDRolloverModel;
extern float fSmallAngleSpeedS_HUDRolloverModel;

void init_Movement_Constants_fSmallAngleSpeedS_HUDRolloverModel()
{
    fSmallAngleSpeedS_HUDRolloverModel = DEG_1_HUDRolloverModel;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_HUDRolloverModel

// @f4 0x142a816b0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_HUDRolloverModel {
extern float fBS2HkScaleSC_HUDRolloverModel;
extern float vBS2HkScaleSC_HUDRolloverModel;
extern float vBS2HkScaleSC_m128_f32_1_HUDRolloverModel;
extern float vBS2HkScaleSC_m128_f32_2_HUDRolloverModel;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_HUDRolloverModel()
{
    vBS2HkScaleSC_HUDRolloverModel = fBS2HkScaleSC_HUDRolloverModel;
    vBS2HkScaleSC_m128_f32_1_HUDRolloverModel = fBS2HkScaleSC_HUDRolloverModel;
    vBS2HkScaleSC_m128_f32_2_HUDRolloverModel = fBS2HkScaleSC_HUDRolloverModel;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_HUDRolloverModel

// @f4 0x142a816e0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_HUDRolloverModel {
extern float fHk2BSScaleSC_HUDRolloverModel;
extern float vHk2BSScaleSC_HUDRolloverModel;
extern float vHk2BSScaleSC_m128_f32_1_HUDRolloverModel;
extern float vHk2BSScaleSC_m128_f32_2_HUDRolloverModel;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_HUDRolloverModel()
{
    vHk2BSScaleSC_HUDRolloverModel = fHk2BSScaleSC_HUDRolloverModel;
    vHk2BSScaleSC_m128_f32_1_HUDRolloverModel = fHk2BSScaleSC_HUDRolloverModel;
    vHk2BSScaleSC_m128_f32_2_HUDRolloverModel = fHk2BSScaleSC_HUDRolloverModel;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_HUDRolloverModel

// @f4 0x142bcb000
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDRolloverModel {
class BSHandleRefObject
{
public:
    virtual void Unknown00();
    virtual void DeleteThis();

    volatile long refCount;
};

struct HandleTableEntry
{
    BSHandleRefObject* object;
    uint64_t handleData;
};

extern HandleTableEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// src: reasoned name (exit-time destructor: releases every object reference in the handle table, back to front)
void ReleaseHandleTableReferences()
{
    int i = 0x1fffff;
    HandleTableEntry* entry = &BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];
    for (; i >= 0; --i) {
        --entry;
        BSHandleRefObject* object = entry->object;
        if (object) {
            if ((_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
                object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDRolloverModel

// @f4 0x142bcb060
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDRolloverModel {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDRolloverModel()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDRolloverModel

// @f4 0x142bcb070
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDRolloverModel()
{
}

// @f4 0x142bcb080
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_HUDRolloverModel {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_HUDRolloverModel()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_HUDRolloverModel

// @f4 0x142bcb090
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_HUDRolloverModel {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_HUDRolloverModel()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_HUDRolloverModel

// @f4 0x142bcb0a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_HUDRolloverModel {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_HUDRolloverModel()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_HUDRolloverModel

// @f4 0x142bcb0b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_HUDRolloverModel {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_HUDRolloverModel()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_HUDRolloverModel

// @f4 0x142bcb0c0
namespace ns_atexit_UserEvents_QSecondaryActivate_SecondaryActivateStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QSecondaryActivate_SecondaryActivateStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QSecondaryActivate_SecondaryActivateStr() { BSFixedString_dtor(&UserEvents_QSecondaryActivate_SecondaryActivateStr); }
}   // namespace ns_atexit_UserEvents_QSecondaryActivate_SecondaryActivateStr

// @f4 0x142bcb0d0
namespace ns_atexit_UserEvents_QSpecialActivate_SpecialActivateStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QSpecialActivate_SpecialActivateStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QSpecialActivate_SpecialActivateStr() { BSFixedString_dtor(&UserEvents_QSpecialActivate_SpecialActivateStr); }
}   // namespace ns_atexit_UserEvents_QSpecialActivate_SpecialActivateStr
