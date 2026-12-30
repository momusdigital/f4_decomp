// Functions of Havok/behavior/script/hkbScriptInternal in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <smmintrin.h>
#include <emmintrin.h>
#include <math.h>
#include <cmath>
#include <stdlib.h>
#include <ctype.h>
#include <pshpack1.h>
#include <poppack.h>

// @f4 0x141a0b080  Havok/script/vm/virtualmachine/HksObject.cpp:91
namespace ns_hkbInternal_hks_obj_lessthan {
namespace hkbInternal {

struct lua_State;

namespace hks {
struct cclosure;
struct HksClosure;
struct UserData;
struct HashTable;
struct StructInst;
struct InternString;
}  // namespace hks

union HksValue {
	float number;
	hks::cclosure* cClosure;
	hks::HksClosure* closure;
	hks::UserData* userData;
	hks::HashTable* table;
	hks::StructInst* tstruct;
	hks::InternString* str;
	lua_State* thread;
	void* ptr;
	unsigned int native;
	int boolean;
};

struct HksObject {
	unsigned int t;
	HksValue v;
};

// Relational operators the script runtime resolves through metamethods.
enum HksRelOp {
	M_LT = 0xE  // src: reasoned, "<"
};

HksObject* hkbInternal_hks_getrelhandler(HksObject* result, lua_State* s, const HksObject* a, const HksObject* b, int op,
						 const char* name);
HksObject hkbInternal_hks_call_meta_two(lua_State* s, const HksObject* func, const HksObject* a, const HksObject* b);
int hkbInternal_hks_compareString(const char* a, const char* b);
int hks_obj_lessthan(lua_State* s, const HksObject* a, const HksObject* b);

}  // namespace hkbInternal

extern const unsigned char str_empty_9[];

// src: PC_PDB_2019 0x141a0b080
// Orders two script values: numbers and strings directly, everything else
// through the relational handler the value's metatable supplies.
int hkbInternal::hks_obj_lessthan(hkbInternal::lua_State* s, const hkbInternal::HksObject* a,
								  const hkbInternal::HksObject* b)
{
	using namespace hkbInternal;

	unsigned int type = a->t & 0xF;
	if (type != (b->t & 0xF) || type == 0)
		return 0;

	switch (type) {
	case 3:
		return a->v.number < b->v.number;
	case 4:
		return hkbInternal_hks_compareString((const char*)a->v.str, (const char*)b->v.str) < 0;
	}

	HksObject relHandler;
	__declspec(align(16)) HksObject func;
	memcpy(&func, hkbInternal_hks_getrelhandler(&relHandler, s, a, b, M_LT, (const char*)str_empty_9), sizeof(func));
	HksObject value = hkbInternal_hks_call_meta_two(s, &func, a, b);
	return (value.t & 0xF) != 0 && ((value.t & 0xF) != 1 || value.v.native != 0);
}
}   // namespace ns_hkbInternal_hks_obj_lessthan

// @f4 0x141a0b1b0  Havok/script/vm/virtualmachine/HksObject.cpp:122
namespace ns_hkbInternal_hks_obj_equal {
namespace hkbInternal
{
struct lua_State;

union HksValue
{
    void* ptr;
    int b;
    float n;
};

struct HksObject
{
    unsigned int t;
    HksValue v;
};

enum
{
    TNIL = 0,
    TBOOLEAN = 1,
    TNUMBER = 3,
    TYPE_MASK = 15
};

namespace hks
{
enum Metamethod { MM_EQ = 13 };
HksObject getcomphandler(lua_State* s, const HksObject* a, const HksObject* b, Metamethod method);
HksObject call_meta_two(lua_State* s, HksObject handler, const HksObject* a, const HksObject* b);
}

// Inferred name for the by-value nil test.
static inline bool isNil(HksObject obj)
{
    return (obj.t & TYPE_MASK) == TNIL;
}

// src: PC_PDB_2019 0x141a0b1b0
int hks_obj_equal(lua_State* s, const HksObject* a, const HksObject* b)
{
    int equal = 0;
    unsigned int type = a->t & TYPE_MASK;
    if (type == (b->t & TYPE_MASK))
    {
        switch (type)
        {
        case TNIL:
            equal = 1;
            break;
        case TBOOLEAN:
            equal = a->v.b == b->v.b;
            break;
        case TNUMBER:
            equal = a->v.n == b->v.n;
            break;
        default:
            equal = a->v.ptr == b->v.ptr;
        }
    }
    if (equal)
        return 1;

    const HksObject handler = hks::getcomphandler(s, a, b, hks::MM_EQ);
    if (isNil(handler))
        return 0;

    HksObject result = hks::call_meta_two(s, handler, a, b);
    unsigned int resultType = result.t & TYPE_MASK;
    return resultType != TNIL && (resultType != TBOOLEAN || result.v.b);
}
}
}   // namespace ns_hkbInternal_hks_obj_equal

// @f4 0x141a0b2a0  Havok/script/vm/virtualmachine/HksObject.cpp:144
namespace ns_hkbInternal_hks_obj_rawequal {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?hks_obj_rawequal@hkbInternal@@YAHPEAUlua_State@1@PEBUHksObject@1@1@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -Gd -TP
// source: Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
namespace hkbInternal {
	struct HksCompilerSettings;
}
namespace hkbInternal {
	struct HksObject;
}
namespace hkbInternal {
	union HksValue;
}
namespace hkbInternal { namespace LuaPlus {
	class LuaObject;
}}
namespace hkbInternal { namespace hks {
	struct ApiStack;
}}
namespace hkbInternal { namespace hks {
	struct CallSite;
}}
namespace hkbInternal { namespace hks {
	class CallStack;
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader;
}}
namespace hkbInternal { namespace hks {
	class ChunkList;
}}
namespace hkbInternal { namespace hks {
	struct DebugHook;
}}
namespace hkbInternal { namespace hks {
	class DebugInstance;
}}
namespace hkbInternal { namespace hks {
	class GarbageCollector;
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader;
}}
namespace hkbInternal { namespace hks {
	struct HashTable;
}}
namespace hkbInternal { namespace hks {
	struct HksClosure;
}}
namespace hkbInternal { namespace hks {
	struct HksGcWeights;
}}
namespace hkbInternal { namespace hks {
	struct HksGlobal;
}}
namespace hkbInternal { namespace hks {
	class InternString;
}}
namespace hkbInternal { namespace hks {
	class MemoryManager;
}}
namespace hkbInternal { namespace hks {
	struct Metatable;
}}
namespace hkbInternal { namespace hks {
	struct Method;
}}
namespace hkbInternal { namespace hks {
	struct ProtoList;
}}
namespace hkbInternal { namespace hks {
	union ResumeData_Entry;
}}
namespace hkbInternal { namespace hks {
	struct RuntimeProfileData;
}}
namespace hkbInternal { namespace hks {
	class StaticStringCache;
}}
namespace hkbInternal { namespace hks {
	class StringPinner;
}}
namespace hkbInternal { namespace hks {
	class StringTable;
}}
namespace hkbInternal { namespace hks {
	class StructInst;
}}
namespace hkbInternal { namespace hks {
	class StructProto;
}}
namespace hkbInternal { namespace hks {
	class UpValue;
}}
namespace hkbInternal { namespace hks {
	struct UserData;
}}
namespace hkbInternal { namespace hks {
	struct WeakStack_Entry;
}}
namespace hkbInternal { namespace hks {
	struct cclosure;
}}
namespace hkbInternal {
	struct hksInstruction;
}
namespace hkbInternal {
	struct lua_State;
}
namespace hkbInternal {
	enum HksBytecodeEndianness {};
}
namespace hkbInternal {
	enum HksBytecodeSharingMode {};
}
namespace hkbInternal {
	enum HksError {};
}
namespace hkbInternal {
	union HksValue
	{
		union
		{
			hkbInternal::hks::cclosure* cClosure;
			hkbInternal::hks::HksClosure* closure;
			hkbInternal::hks::UserData* userData;
			hkbInternal::hks::HashTable* table;
			hkbInternal::hks::StructInst* tstruct;
			hkbInternal::hks::InternString* str;
			hkbInternal::lua_State* thread;
			void* ptr;
			float number;
			unsigned int native;
			int boolean;
		};
	};
}
namespace hkbInternal {
	struct HksObject
	{
		unsigned int t;
		hkbInternal::HksValue v;
	};
}
namespace hkbInternal { namespace hks {
	struct ApiStack
	{
		hkbInternal::HksObject* top;
		hkbInternal::HksObject* base;
		hkbInternal::HksObject* alloc_top;
		hkbInternal::HksObject* bottom;
	};
}}
namespace hkbInternal { namespace hks {
	class CallStack
	{
	public:
		struct ActivationRecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_records;
		hkbInternal::hks::CallStack::ActivationRecord* m_lastrecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_current;
		const hkbInternal::hksInstruction* m_current_lua_pc;
		const hkbInternal::hksInstruction* m_hook_return_addr;
		int m_hook_level;
	};
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader
	{
	public:
		unsigned __int64 m_flags;
	};
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader : public hkbInternal::hks::GenericChunkHeader
	{
	public:
		hkbInternal::hks::ChunkHeader* m_next;
	};
}}
namespace hkbInternal { namespace hks {
	struct DebugHook
	{
		void* m_callback;
		int m_mask;
		int m_count;
		int m_counter;
		bool m_inuse;
		const hkbInternal::hksInstruction* m_prevPC;
	};
}}
namespace hkbInternal {
	struct lua_State : public hkbInternal::hks::ChunkHeader
	{
		enum Status {};
		hkbInternal::hks::HksGlobal* m_global;
		hkbInternal::hks::CallStack m_callStack;
		hkbInternal::hks::ApiStack m_apistack;
		hkbInternal::hks::UpValue* pending;
		hkbInternal::HksObject globals;
		hkbInternal::HksObject m_cEnv;
		hkbInternal::hks::CallSite* m_callsites;
		int m_numberOfCCalls;
		void* m_context;
		hkbInternal::hks::InternString* m_name;
		hkbInternal::lua_State* m_next;
		hkbInternal::lua_State* m_nextStateStack;
		hkbInternal::lua_State::Status m_status;
		hkbInternal::HksError m_error;
		hkbInternal::hks::DebugHook m_debugHook;
	};
}
namespace hkbInternal {
	int hks_obj_rawequal(hkbInternal::lua_State * s, hkbInternal::HksObject const * a, hkbInternal::HksObject const * b);
}
// ref: Lua 5.1.5 lapi.c lua_rawequal / luaO_rawequalObj (MIT), the base of Havok Script
namespace hkbInternal {
int hks_obj_rawequal(lua_State* s, const HksObject* a, const HksObject* b)
{
    int result;
    unsigned int ta = a->t & 0xf;
    if (ta != (b->t & 0xf))
        result = 0;
    else
    {
        switch (ta)
        {
        case 0:
            result = 1;
            break;
        case 1:
            result = a->v.boolean == b->v.boolean;
            break;
        case 3:
            if (a->v.number == b->v.number)
                result = 1;
            else
                result = 0;
            break;
        default:
            result = a->v.ptr == b->v.ptr;
            break;
        }
    }
    return result;
}
}
}   // namespace ns_hkbInternal_hks_obj_rawequal

// @f4 0x141a0f6e0  Havok/script/vm/virtualmachine/vm-aux.cpp:342
float hkbInternal_hksi_lua_tonumber(void* self, int index);
int hkbInternal_hksi_lua_isnumber(void* self, int index);
void hkbInternal_luaL_typerror(void* self, int index, const char* name);

float hkbInternal_luaL_checknumber(void* self, int index)
{
    float value = hkbInternal_hksi_lua_tonumber(self, index);
    if (value == 0.0f)
    {
        if (hkbInternal_hksi_lua_isnumber(self, index) == 0)
            hkbInternal_luaL_typerror(self, index, "number");
    }
    return value;
}

// @f4 0x141a13580  Havok/script/vm/platform/timers/hkstimers.cpp:13
namespace ns_hkbInternal_hks_calculateFrequency {
union LARGE_INTEGER {
  __int64 QuadPart;
};
extern "C" __declspec(dllimport) int __stdcall
QueryPerformanceCounter(LARGE_INTEGER *);
extern "C" __declspec(dllimport) int __stdcall
QueryPerformanceFrequency(LARGE_INTEGER *);
extern double hks_perf_freq;
extern int isa_available;
static inline unsigned __int64 counterTicks() {
  LARGE_INTEGER stamp;
  QueryPerformanceCounter(&stamp);
  return stamp.QuadPart;
}
static inline __int64 counterFrequency() {
  LARGE_INTEGER rate;
  QueryPerformanceFrequency(&rate);
  return rate.QuadPart;
}
namespace hkbInternal {
// src: PC_PDB_2019 0x141a13580
double hks_calculateFrequency() {
  if (hks_perf_freq != 0)
    return hks_perf_freq;
  int tmp[255];
  unsigned sum = 0;
  int i = 0;
  if (isa_available >= 2) {
    __m128i ramp = _mm_set_epi32(3, 2, 1, 0);
    __m128i scale = _mm_set1_epi32(255);
    int *p = tmp;
    for (; i < 252; i += 4, p += 4) {
      __m128i v = _mm_set1_epi32(i);
      v = _mm_add_epi32(v, ramp);
      v = _mm_mullo_epi32(v, scale);
      _mm_storeu_si128(reinterpret_cast<__m128i *>(p), v);
    }
  }
  __int64 idx = i;
  if (i < 255) {
    int val = i * 255;
    do {
      tmp[idx] = val;
      val += 255;
      ++idx;
    } while (val < 255 * 255);
  }
  for (int j = 0; j < 255; ++j)
    sum += tmp[j];
  LARGE_INTEGER now;
  QueryPerformanceCounter(&now);
  unsigned __int64 startTicks = counterTicks();
  unsigned __int64 cycles = __rdtsc();
  QueryPerformanceCounter(&now);
  while (static_cast<unsigned __int64>(now.QuadPart - startTicks) < 10) {
    for (int j = 0; j < 1000000; ++j)
      sum += tmp[((j + 10) * sum) % 255];
    QueryPerformanceCounter(&now);
  }
  unsigned __int64 endCycles = __rdtsc();
  QueryPerformanceCounter(&now);
  tmp[sum % 255] = 0;
  __int64 rate = counterFrequency();
  unsigned __int64 ticks = now.QuadPart - startTicks;
  return hks_perf_freq = (endCycles - cycles) / (double(ticks) / rate) * 0.001;
}
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_calculateFrequency

// @f4 0x141a1b960  Havok/script/vm/virtualmachine/kstable/table.cpp:407
namespace ns_hkbInternal_hks_HashTable_insertNumber {

namespace hkbInternal {
union HksValue { float number; uint64_t bits; };
struct HksObject { unsigned int t; HksValue v; };
struct lua_State;
namespace hks {
class GenericChunkHeader { public: uint64_t m_flags; };
struct ChunkHeader : GenericChunkHeader { ChunkHeader* m_next; };
struct ChunkList { ChunkHeader m_head; };
struct MemoryManager {
    void* m_allocator;
    void* m_allocatorUd;
    int m_chunkColor;
    uint64_t m_used;
    uint64_t m_highwatermark;
    ChunkList m_allocationList;
    ChunkList m_sweepList;
    ChunkHeader* m_lastKeptChunk;
    lua_State* m_state;
};
struct HksGcWeights {
    int m_removeString, m_finalizeUserdataNoMM, m_finalizeUserdataGcMM;
    int m_cleanCoroutine, m_removeWeak, m_markObject, m_traverseString;
    int m_traverseUserdata, m_traverseCoroutine, m_traverseWeakTable;
    int m_freeChunk, m_sweepTraverse;
};
class GarbageCollector {
public:
    int m_target, m_stepsLeft, m_stepLimit;
    HksGcWeights m_costs;
    int m_unit;
    void* m_jumpPoint;
    lua_State* m_mainState;
    lua_State* m_finalizerState;
    MemoryManager* m_memory;
    int m_phase;
    void writeBarrier(const GenericChunkHeader* to, const HksObject* from);
};
struct HksGlobal { MemoryManager m_memory; GarbageCollector m_collector; };
class HashTable : public ChunkHeader {
    void insert(lua_State* s, const HksObject* key, const HksObject* value);
public:
    void* m_meta;
    unsigned int m_version, m_mask;
    void* m_hashPart;
    HksObject* m_arrayPart;
    unsigned int m_arraySize;
    void insertNumber(lua_State* s, float key, const HksObject* value);
};
}
struct lua_State : hks::ChunkHeader { hks::HksGlobal* m_global; };

// src: PC_PDB_2019 0x141a1b960
void hks::HashTable::insertNumber(lua_State* s, float key, const HksObject* value)
{
    int index = (int)key;
    if ((float)index == key && index > 0) {
        --index;
        if ((unsigned int)index < m_arraySize) {
            m_arrayPart[(unsigned int)index] = *value;
            hks::GarbageCollector& collector = s->m_global->m_collector;
            if (collector.m_phase == 1)
                collector.writeBarrier(this, value);
            return;
        }
    }
    HksObject keyObj;
    keyObj.t = 3;
    keyObj.v.number = key;
    insert(s, &keyObj, value);
    hks::GarbageCollector& collector = s->m_global->m_collector;
    if (collector.m_phase == 1)
        collector.writeBarrier(this, value);
}
}
}   // namespace ns_hkbInternal_hks_HashTable_insertNumber

// @f4 0x141a1c3f0  Havok/script/vm/virtualmachine/kstable/table.cpp:1237
namespace ns_hkbInternal_hks_HashTable_findKeyPosition {
namespace hkbInternal
{
namespace hks
{
    class InternString;
    struct Metatable;

    // src: Reasoned layout for the allocation header.
    class ChunkHeader
    {
        ChunkHeader* m_next;
        uintptr_t m_gcFlags;
    };
}

// src: Reasoned names for the value stored under each object tag.
enum HksObjectType
{
    HKS_TNIL = 0,
    HKS_TBOOLEAN = 1,
    HKS_TNUMBER = 3,
    HKS_TSTRING = 4,
    HKS_TYPE_MASK = 15
};

// src: PC_PDB_2019 0x141a1c3f0
union HksValue
{
    unsigned int boolean;
    float number;
    hks::InternString* string;
    uintptr_t bits;
};

// src: PC_PDB_2019 0x141a1c3f0
struct HksObject
{
    unsigned int t;
    HksValue v;
};

// src: Reasoned names for the tagged value accessors.
inline HksObjectType getType(HksObject object)
{
    return static_cast<HksObjectType>(object.t & HKS_TYPE_MASK);
}

inline HksObjectType getType(const HksObject* object)
{
    return static_cast<HksObjectType>(object->t & HKS_TYPE_MASK);
}

inline float getNumber(HksObject object) { return object.v.number; }
inline unsigned int getBoolean(HksObject object) { return object.v.boolean; }
inline uintptr_t getBits(HksObject object) { return object.v.bits; }

namespace hks
{
    // src: PC_PDB_2019 0x141a1c3f0
    struct HashTable : ChunkHeader
    {
        class Node
        {
        public:
            HksObject m_key;
            HksObject m_value;
        };

        Metatable* m_meta;
        unsigned int m_version;
        unsigned int m_mask;
        Node* m_hashPart;
        HksObject* m_arrayPart;
        unsigned int m_arraySize;
        Node* m_freeNode;
        Node* m_lastNode;

    protected:
        Node* findKeyPosition(const HksObject* key) const;
        Node* findKeyIntegerPosition(int key) const; // src: PC_PDB_2019 0x141a1c540
        Node* findKeyStringPosition(InternString* const key) const; // src: PC_PDB_2019 0x141a1c5c0
    };

    unsigned int HASH_HKS_OBJECT(unsigned int mask, const HksObject* key); // src: PC_PDB_2019 0x141a36ea0

    // src: Reasoned name for raw key equality.
    inline int equalKeyValues(const HksObject* left, const HksObject* right)
    {
        if (getType(*left) != getType(*right))
            return 0;

        switch (getType(*left))
        {
        case HKS_TNIL:
            return 1;
        case HKS_TBOOLEAN:
            return getBoolean(*left) == getBoolean(*right);
        case HKS_TNUMBER:
            return getNumber(*left) == getNumber(*right);
        default:
            return getBits(*left) == getBits(*right);
        }
    }
}
}

// src: PC_PDB_2019 0x141a1c3f0
hkbInternal::hks::HashTable::Node* hkbInternal::hks::HashTable::findKeyPosition(const HksObject* key) const
{
    const HashTable* table = this;
    unsigned int mask = table->m_mask;
    if (mask + 1 == 0)
        return nullptr;

    switch (getType(key))
    {
    case HKS_TNIL:
        return nullptr;
    case HKS_TNUMBER:
    {
        int integer = static_cast<int>(key->v.number);
        if (static_cast<float>(integer) == key->v.number)
            return table->findKeyIntegerPosition(integer);
        break;
    }
    case HKS_TSTRING:
        return table->findKeyStringPosition(key->v.string);
    }

    Node* nodes = table->m_hashPart;
    Node* node = nodes + HASH_HKS_OBJECT(mask, key);
    do
    {
        if (equalKeyValues(&node->m_key, key))
            return node;

        // Collision links are stored in reverse order before the nodes.
        ptrdiff_t index = node - nodes;
        node = reinterpret_cast<Node**>(nodes)[-1 - index];
    } while (node);
    return nullptr;
}
}   // namespace ns_hkbInternal_hks_HashTable_findKeyPosition

// @f4 0x141a1ccb0  Havok/script/vm/virtualmachine/kstable/table.cpp:1378
namespace ns_hkbInternal_hks_HashTable_resize {
// src: PC_PDB_2019 names and layouts for the table, state, and callees.
namespace hkbInternal
{
struct lua_State;

enum HksObjectType
{
    TANY = -2,
    TNONE = -1,
    TNIL = 0,
    TBOOLEAN = 1,
    TLIGHTUSERDATA = 2,
    TNUMBER = 3,
    TSTRING = 4,
    TTABLE = 5,
    TFUNCTION = 6,
    TUSERDATA = 7,
    TTHREAD = 8,
    TIFUNCTION = 9,
    TCFUNCTION = 10,
    TUI64 = 11,
    TSTRUCT = 12,
    NUM_TYPE_OBJECTS = 14
};

// src: Reasoned names for the tagged value and its numeric payload.
struct HksObject
{
    union
    {
        uint64_t m_tagBits;
        unsigned int m_typeAndFlags;
    };
    union
    {
        uint64_t m_bits;
        float m_number;
    };


};

// src: Reasoned name for decoding the tag in a VM register.
inline HksObjectType getRegisterType(const HksObject& object)
{
    const __m128 value = _mm_loadu_ps(reinterpret_cast<const float*>(&object));
    const int tag = _mm_cvtsi128_si32(_mm_castps_si128(value));
    return static_cast<HksObjectType>(tag & 0xf);
}

int hksi_luaL_error(lua_State* s, const char* format, ...);

namespace hks
{
struct Metatable;

// src: Reasoned names for the table storage allocation classes.
enum AllocTypes
{
    Alloc_Table_Hdr = 0,
    Alloc_Table_Hash = 1,
    Alloc_Table_Array = 2,
    Alloc_CClosure = 3,
    Alloc_Closure = 4,
    Alloc_IFunction_Hdr = 5,
    Alloc_IFunction_Constants = 6,
    Alloc_IFunction_Debug_LineInfo = 7,
    Alloc_IFunction_Debug_LocalInfo = 8,
    Alloc_IFunction_Debug_UpvalInfo = 9,
    Alloc_IFunction_Instructions = 10,
    Alloc_IFunction_Children = 11,
    Alloc_ByteCodeReader_Data = 12,
    Alloc_CharacterBuffer = 13,
    Alloc_State = 14,
    Alloc_State_APIStack = 15,
    Alloc_State_CallStack = 0x10,
    Alloc_State_Globals = 0x11,
    Alloc_Upvalue = 0x12,
    Alloc_Struct_Proto_List = 0x13,
    Alloc_Struct_Instance = 0x14,
    Alloc_Serialize_MemBuffer = 0x15,
    Alloc_Serialize_StringReader = 0x16,
    Alloc_GC_VisitStack = 0x17,
    Alloc_GC_WeakStack = 0x18,
    Alloc_GC_GreyStack = 0x19,
    Alloc_GC_GreyStack_RemarkStack = 0x1a,
    Alloc_UserData = 0x1b,
    Alloc_String = 0x1c,
    Alloc_String_Table = 0x1d,
    Alloc_String_Pinner = 0x1e,
    Alloc_Script_Profiler = 0x20,
    Alloc_Dynamic_Buffer = 0x21,
    Alloc_Bytecode_Optimizer = 0x22,
    Alloc_Compiler_Preprocessor = 0x23,
    Alloc_Compiler_Func_Object = 0x24,
    Alloc_IFunction_DebugInfo = 0x25
};

// src: PDB 1.10.155 (members at their offsets, the size, 0x8)
class GenericChunkHeader
{
    uint64_t m_flags;
};

// src: PDB 1.10.155 (base, members at their offsets, the size, 0x10)
class ChunkHeader : public GenericChunkHeader
{
    ChunkHeader* m_next;
};

// src: PDB 1.10.155 (methods release, parameter names, the size, 0x58, gaps named by their offset)
class MemoryManager
{
public:
    void release(void* unused, const unsigned __int64 size, AllocTypes AllocType);

    unsigned char unknown000[0x58];
};

// src: PDB 1.10.155 (the members used, at their offsets, the size, 0x5a8, gaps named by their offset)
struct HksGlobal
{
    MemoryManager m_memory;
    unsigned char unknown058[0x550];
};

void* getMemoryNoHeader(lua_State* s, unsigned __int64 size, AllocTypes type);

// src: PDB 1.10.155 (base, members and methods at their offsets, the size, 0x48)
struct HashTable : ChunkHeader
{
    class Node
    {
    public:
        HksObject m_key;
        HksObject m_value;
    };

    static unsigned __int64 getHashPartBytes(unsigned int count);
    static void* hashNodesToAllocation(Node* nodes, unsigned int count);

protected:
    void resize(lua_State* s, unsigned int arraySize, unsigned int hashPartElements);
    void growArray(lua_State* s, unsigned int arraySize);
    Node* hashPartAllocationToNodes(void* allocation) const;
    Node* insertNewKey(lua_State* s, const HksObject* key, const HksObject* value, int& inserted);

private:
    Metatable* m_meta;
    unsigned int m_version;
    unsigned int m_mask;
    Node* m_hashPart;
    HksObject* m_arrayPart;
    unsigned int m_arraySize;
    Node* m_freeNode;
    Node* m_lastNode;
};
}

// src: PDB 1.10.155 (base, the members used, at their offsets, the size, 0xe8, gaps named by their offset)
struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    unsigned char unknown018[0xd0];
};
}

// power-of-two sizing table bytes
extern const unsigned char s_log_2[256];

// src: Reasoned name for the base-two sizing lookup.
static inline unsigned int getHashPartLog2(unsigned int count)
{
    int shift = 0;
    while (count >= 256)
    {
        count >>= 8;
        shift += 8;
    }
    return s_log_2[count] + static_cast<unsigned int>(shift);
}

// src: PC_PDB_2019 0x141a1ccb0
void hkbInternal::hks::HashTable::resize(lua_State* s, unsigned int arraySize, unsigned int hashPartElements)
{
    HashTable* __restrict table = this; // Q14: restrict alias for the array stores, kept for the bytes. Without it the function grows from 765 to 769 bytes.
    const unsigned int oldHashSize = m_mask + 1;
    Node* oldHashPart = m_hashPart;
    const unsigned int oldArraySize = m_arraySize;

    if (arraySize > oldArraySize)
        growArray(s, arraySize);

    if (hashPartElements == 0)
    {
        m_hashPart = nullptr;
        m_mask = ~0u;
        {
            unsigned char* p = reinterpret_cast<unsigned char*>(&m_freeNode);
            *p++ = 0; *p++ = 0; *p++ = 0; *p++ = 0;
            *p++ = 0; *p++ = 0; *p++ = 0; *p++ = 0;
        }
    }
    else
    {
        const unsigned int hashBits = getHashPartLog2(hashPartElements - 1);
        const unsigned int hashSize = 1u << hashBits;
        const unsigned __int64 hashBytes = getHashPartBytes(hashSize);
        if (hashBits > 24)
            hksi_luaL_error(s, "Table overflow (hash part too big)");

        void* allocation = getMemoryNoHeader(s, hashBytes, Alloc_Table_Hash);
        memset(allocation, 0, hashBytes);
        const unsigned int mask = hashSize - 1;
        m_mask = mask;
        m_hashPart = hashPartAllocationToNodes(allocation);
        m_freeNode = m_hashPart + (mask + 1);
    }

    m_lastNode = nullptr;

    if (arraySize < oldArraySize)
    {
        HksObject* oldArrayPart = m_arrayPart;
        const size_t arrayBytes = arraySize * sizeof(HksObject);
        m_arrayPart = static_cast<HksObject*>(getMemoryNoHeader(s, arrayBytes, Alloc_Table_Array));
        m_arraySize = arraySize;
        memset(m_arrayPart, 0, arrayBytes);
        memcpy(m_arrayPart, oldArrayPart, arrayBytes);

        HksObject* element = oldArrayPart + arraySize;
        for (; arraySize < oldArraySize; ++arraySize, ++element)
        {
            if (getRegisterType(*element) != TNIL)
            {
                const uint64_t tag = element->m_tagBits;
                const uint64_t payload = element->m_bits;
                HksObject key;
                key.m_number = static_cast<float>(arraySize + 1);
                key.m_typeAndFlags = TNUMBER;
                int inserted;
                HksObject& value = insertNewKey(s, &key, nullptr, inserted)->m_value;
                value.m_tagBits = tag;
                value.m_bits = payload;
            }
        }
        s->m_global->m_memory.release(oldArrayPart, oldArraySize * sizeof(HksObject), Alloc_Table_Array);
    }

    const int lastHashIndex = static_cast<int>(oldHashSize - 1);
    ptrdiff_t hashIndex = lastHashIndex;
    if (hashIndex >= 0)
    {
        Node* entry = oldHashPart + hashIndex;
        for (; hashIndex >= 0; --entry, --hashIndex)
        {
            const Node& node = *entry;
            if (getRegisterType(node.m_value) == TNIL)
                continue;

            if (getRegisterType(node.m_key) == TNUMBER)
            {
                const float number = node.m_key.m_number;
                const int integerKey = static_cast<int>(number);
                if (static_cast<float>(integerKey) == number && integerKey > 0)
                {
                    const unsigned int newArrayIndex = static_cast<unsigned int>(integerKey - 1);
                    if (newArrayIndex < m_arraySize)
                    {
                        table->m_arrayPart[newArrayIndex].m_tagBits = node.m_value.m_tagBits;
                        table->m_arrayPart[newArrayIndex].m_bits = node.m_value.m_bits;
                        continue;
                    }
                }
            }

            HksObject kk;
            kk.m_tagBits = node.m_key.m_tagBits;
            kk.m_bits = node.m_key.m_bits;
            int inserted;
            HksObject& value = insertNewKey(s, &kk, nullptr, inserted)->m_value;
            value.m_tagBits = node.m_value.m_tagBits;
            value.m_bits = node.m_value.m_bits;
        }
    }

    if (oldHashSize != 0)
    {
        const unsigned __int64 oldHashBytes = getHashPartBytes(oldHashSize);
        void* oldAllocation = hashNodesToAllocation(oldHashPart, oldHashSize);
        s->m_global->m_memory.release(oldAllocation, oldHashBytes, Alloc_Table_Hash);
    }
}
}   // namespace ns_hkbInternal_hks_HashTable_resize

// @f4 0x141a1d310  Havok/script/vm/virtualmachine/kstable/table.cpp:1633
namespace ns_hkbInternal_hks_HashTable_tableInsert {
namespace hkbInternal {

struct HksValue
{
    union {
        float n;
        void* p;
    };
};

struct HksObject
{
    uint32_t t;
    HksValue v;
};

struct lua_State;

namespace hks {

class GenericChunkHeader { public: void* a; void* b; };
struct ChunkHeader : GenericChunkHeader {};

struct GarbageCollector
{
    void writeBarrier(const GenericChunkHeader* chunk, const HksObject* obj);
    bool isMarking() const { return m_state == 1; }
    char pad[0x60];
    unsigned int m_state;
};

struct HksGlobal
{
    char pad[0x58];
    GarbageCollector m_collector;
};

struct HashTable : ChunkHeader
{
    struct Node;
    void tableInsert(lua_State* s, const HksObject* key, const HksObject* value);
private:
    void insert(lua_State* s, const HksObject* key, const HksObject* value);
public:
    void* m_meta;
    unsigned int m_version;
    unsigned int m_mask;
    Node* m_hashPart;
    HksObject* m_arrayPart;
    unsigned int m_arraySize;
    Node* m_freeNode;
    Node* m_lastNode;
};

}

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
};

namespace hks {

// src: PC_PDB_2019 0x141a1d310
void HashTable::tableInsert(lua_State* s, const HksObject* key, const HksObject* value)
{
    if ((key->t & 0xf) == 3)
    {
        int index = (int)key->v.n;
        if ((float)index == key->v.n && index > 0 && (unsigned int)--index < m_arraySize)
        {
            m_arrayPart[(unsigned int)index] = *value;
            { GarbageCollector* gc = &s->m_global->m_collector; if (gc->isMarking()) gc->writeBarrier(this, value); }
            return;
        }
    }
    insert(s, key, value);
    { GarbageCollector* gc = &s->m_global->m_collector; if (gc->isMarking()) gc->writeBarrier(this, value); }
}

}
}
}   // namespace ns_hkbInternal_hks_HashTable_tableInsert

// @f4 0x141a2a1c0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:2306
namespace ns_hkbInternal_hks_CodeGenerator_constantFold {
namespace hkbInternal {
namespace hks {

// Opcode labels describe their observed arithmetic operations.
enum Opcode {
    Add = 0x28, Subtract = 0x2a, Multiply = 0x2c, Divide = 0x2e,
    Modulo = 0x30, Power = 0x32, Negate = 0x35, Unsupported37 = 0x37
};

class CodeGenerator {
protected:
    enum ExpressionKind : int;
    class ExpDescription {
    public:
        ExpressionKind m_kind;
        __declspec(align(8)) union {
            float number; // Numeric alternative, name inferred.
        } m_data;
    };
    int isNumeralExpression(const ExpDescription& expression) const;
    int constantFold(Opcode op, ExpDescription& e1, ExpDescription& e2);
};

// src: PC_PDB_2019 0x141a2a1c0
int CodeGenerator::constantFold(Opcode op, ExpDescription& e1, ExpDescription& e2)
{
    if (!isNumeralExpression(e1) || !isNumeralExpression(e2))
        return 0;

    float left = e1.m_data.number;
    float right = e2.m_data.number;
    float result = 0.0f;
    switch (op) {
    case Add:
        result = left + right;
        break;
    case Subtract:
        result = left - right;
        break;
    case Multiply:
        result = left * right;
        break;
    case Divide:
        if (right == 0.0f)
            return 0;
        result = left / right;
        break;
    case Modulo:
        if (right == 0.0f)
            return 0;
        result = left - floorf(left / right) * right;
        break;
    case Power:
        result = powf(left, right);
        break;
    case Negate:
        result = -left;
        break;
    case Unsupported37:
        return 0;
    }
    e1.m_data.number = result;
    return 1;
}

}
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_constantFold

// @f4 0x141a2b480  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:2229
namespace ns_hkbInternal_hks_CodeGenerator_setJumpTarget {
// src: PC_PDB_2019 0x141a2b480
extern const float real_477fff00;
extern const char str_Control_structure_contains_too_many_inst[];
namespace hkbInternal {
namespace hks {
class CodeGenerator {
public:
  void setJumpTarget(unsigned int pc, int destination);
protected:
  unsigned int& getTopFunInst(unsigned int pc) const;
  void signalError(const char* msg);
};
void CodeGenerator::setJumpTarget(unsigned int pc, int destination)
{
  unsigned int& inst = getTopFunInst(pc);
  int offset = destination - pc - 1;
  if (std::fabs((float)offset) > real_477fff00)
    signalError(str_Control_structure_contains_too_many_inst);
  inst = (inst & 0xfe0000ff) | ((unsigned int)(((unsigned long long)(unsigned int)(offset + 0xffff) << 8)) & 0x1ffff00);
}
}
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_setJumpTarget

// @f4 0x141a36760  Havok/script/vm/virtualmachine/visitors/MemoryAllocationsByType.cpp:23
namespace ns_hkbInternal_hks_MemoryAllocationsByType_print {
// Display names of the chunk allocation types, indexed like the counters below.
extern const char* ChunkAllocationNames[23];

namespace hkbInternal {
struct lua_State;
struct HksFile;
typedef void* (*lua_Alloc)(void* userData, void* block, size_t oldSize, size_t newSize);
lua_Alloc hksi_lua_getallocf(lua_State* L, void** userData);
HksFile* hksf_fopen(const char* name, const char* mode, lua_Alloc allocator, void* userData);
int hksf_fprintf(HksFile* file, const char* format, ...);
int hksf_fclose(HksFile* file, bool flush);

namespace hks {
struct Visitor {
    void* m_link;
    void* m_owner;
    void* m_extra;
};

class MemoryAllocationsByType : public Visitor {
public:
    unsigned __int64 m_bytes[23];
    unsigned __int64 m_count[23];

private:
    void print(lua_State* L, const char* filename);
};

// src: PC_PDB_2019 0x141a36760
// Writes the per-type allocation table and the total to a text file.
void MemoryAllocationsByType::print(lua_State* L, const char* filename)
{
    void* allocatorUD;
    lua_Alloc allocator = hksi_lua_getallocf(L, &allocatorUD);
    HksFile* file = hksf_fopen(filename, "w", allocator, allocatorUD);
    if (!file) {
        return;
    }
    unsigned __int64 total = 0;
    for (int i = 0; i < 23; ++i) {
        total += m_bytes[i];
    }
    hksf_fprintf(file, "[   count | total bytes | percent ]\n");
    for (int i = 0; i < 23; ++i) {
        unsigned int bytes = (unsigned int)m_bytes[i];
        hksf_fprintf(file, "[ %7lu | %11lu |   %5.2f ] %s\n", (unsigned int)m_count[i], bytes,
                     (double)bytes / (double)total * 100.0, ChunkAllocationNames[i]);
    }
    hksf_fprintf(file, "%5.2fkb live data in heap\n", (double)total / 1024.0);
    hksf_fclose(file, true);
}
}
}
}   // namespace ns_hkbInternal_hks_MemoryAllocationsByType_print

// @f4 0x141a36d30  Havok/script/vm/virtualmachine/kstable/table.cpp:190
struct Value
{
    uint32_t type;
    uint32_t unk04;
    float value;
};

int hkbInternal_hks_toIntIndex(const Value* v)
{
    if ((v->type & 0xf) != 3)
        return -1;

    int truncated = (int)v->value;
    float back = (float)truncated;
    if (back == v->value)
        return truncated;

    return -1;
}

// @f4 0x141a383e0  Havok/script/vm/virtualmachine/lib/lib-base.cpp:570
namespace ns_hkbInternal_hks_base_tonumber {
// src: PC_PDB_2019 0x141a383e0
// hkbInternal::hks::base_tonumber (lib-base.cpp), ref: Lua 5.1.5 lbaselib.c luaB_tonumber (MIT), the base of Havok Script
namespace hkbInternal {
    struct HksObject { unsigned int t; unsigned int pad; union { float number; void* ptr; } v; };
    struct ApiStack { HksObject* top; HksObject* base; HksObject* alloc_top; HksObject* bottom; };
    struct lua_State { char pad[0x48]; ApiStack m_apistack; };
    void luaL_checkany(hkbInternal::lua_State * s, int narg);
    int luaL_optinteger(hkbInternal::lua_State * s, int narg, int d);
    float hks_obj_tonumber(hkbInternal::lua_State * s, hkbInternal::HksObject const * obj);
    int hks_obj_isnumber(hkbInternal::lua_State * s, hkbInternal::HksObject const * x);
    char const * luaL_checklstring(hkbInternal::lua_State * s, int narg, unsigned __int64 * l);
    void luaL_argcheck(hkbInternal::lua_State * s, int cond, int narg, char const * extramsg);
}
namespace hkbInternal { namespace hks {
inline int hkl_type(lua_State* s)
{
    HksObject* o = s->m_apistack.base;
    if (o >= s->m_apistack.top)
        return -1;
    return o->t & 0xf;
}
inline float hkl_tonumber(lua_State* s)
{
    HksObject* o = s->m_apistack.base;
    if (o >= s->m_apistack.top)
        return 0.0f;
    return hks_obj_tonumber(s, o);
}
int base_tonumber(lua_State* s)
{
    luaL_checkany(s, 1);
    int base = luaL_optinteger(s, 2, 10);
    HksObject* newTop = s->m_apistack.base + 1;
    for (HksObject* t = s->m_apistack.top; t < newTop; ++t)
        t->t = 0;
    s->m_apistack.top = newTop;
    if (base == 10)
    {
        if (hkl_type(s) == 3)
            return 1;
        float n = hkl_tonumber(s);
        if (n == 0.0f)
        {
            if (!(s->m_apistack.base < s->m_apistack.top && hks_obj_isnumber(s, s->m_apistack.base)))
                goto pushnil;
        }
        {
            HksObject* top = s->m_apistack.top;
            top->v.number = n;
            top->t = 3;
            s->m_apistack.top = top + 1;
            return 1;
        }
    }
    else
    {
        const char* s1 = luaL_checklstring(s, 1, 0);
        luaL_argcheck(s, (unsigned)(base - 2) <= 34u, 2, "base out of range");
        char* endptr;
        unsigned long n = strtoul(s1, &endptr, base);
        if (s1 != endptr)
        {
            while (isspace(*endptr))
                endptr++;
            if (*endptr == 0)
            {
                HksObject* top = s->m_apistack.top;
                top->t = 3;
                top->v.number = (float)n;
                s->m_apistack.top = top + 1;
                return 1;
            }
        }
    }
pushnil:
    HksObject* nilTop = s->m_apistack.top;
    nilTop->t = 0;
    s->m_apistack.top = nilTop + 1;
    return 1;
}
}}
}   // namespace ns_hkbInternal_hks_base_tonumber

// @f4 0x141a3c680  Havok/script/vm/virtualmachine/lib/lib-math.cpp:223
namespace ns_hkbInternal_hks_math_random {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkbInternal::hks::math_random (0x141a3c680, 395 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?math_random@hks@hkbInternal@@YAHPEAUlua_State@2@@Z
// signature:  int __cdecl hkbInternal::hks::math_random(struct hkbInternal::lua_State *)
// params:     hkbInternal::lua_State * s
// locals:     (none)  (names only: the PDB facts carry no local types)
// inlined:    (none recorded)
// callee:     0x141a0f620 hkbInternal::luaL_checkinteger
// callee:     0x141a0f440 hkbInternal::luaL_argcheck
// lines:      22 statement groups from the dev PDB line table (1.10.155 rva 0x1a3c670, relocations only)
//   +0x00..+0x0d lib-math.cpp:223  4 ins  INLINED from lib-math.cpp
//   +0x0e..+0x13 lib-math.cpp:227  1 ins  calls qword ptr [rip -> __imp_rand]  INLINED from lib-math.cpp
//   +0x14..+0x17 lib-math.cpp:229  1 ins  INLINED from lib-math.cpp
//   +0x18..+0x25 lib-math.cpp:227  4 ins  INLINED from lib-math.cpp
//   +0x26..+0x2c lib-math.cpp:229  2 ins  INLINED from lib-math.cpp
//   +0x2d..+0x32 lib-math.cpp:227  2 ins  INLINED from lib-math.cpp
//   +0x33..+0x36 lib-math.cpp:229  1 ins  INLINED from lib-math.cpp
//   +0x37..+0x56 lib-math.cpp:227  7 ins  INLINED from lib-math.cpp
//   +0x57..+0x5a lib-math.cpp:231  2 ins  INLINED from lib-math.cpp
//   +0x5b..+0x6d lib-math.cpp:233  4 ins  INLINED from lib-math.cpp
//   +0x6e..+0x72 lib-math.cpp:250  1 ins  INLINED from lib-math.cpp
//   +0x73..+0x88 lib-math.cpp:251  5 ins  INLINED from lib-math.cpp
//   +0x89..+0x8d lib-math.cpp:235  2 ins  INLINED from lib-math.cpp
//   +0x8e..+0x97 lib-math.cpp:237  3 ins  calls ?luaL_checkinteger@hkbInternal@@YAHPEAUlua_State@1@H@Z  INLINED from lib-math.cpp
//   +0x98..+0xc5 lib-math.cpp:238  10 ins  calls ?luaL_argcheck@hkbInternal@@YAXPEAUlua_State@1@HHPEBD@Z  INLINED from lib-math.cpp
//   +0xc6..+0xc7 lib-math.cpp:239  1 ins  INLINED from lib-math.cpp
//   +0xc8..+0xd0 lib-math.cpp:241  2 ins  INLINED from lib-math.cpp
//   +0xd1..+0xdd lib-math.cpp:243  3 ins  calls ?luaL_checkinteger@hkbInternal@@YAHPEAUlua_State@1@H@Z  INLINED from lib-math.cpp
//   +0xde..+0xf3 lib-math.cpp:244  5 ins  calls ?luaL_checkinteger@hkbInternal@@YAHPEAUlua_State@1@H@Z  INLINED from lib-math.cpp
//   +0xf4..+0x118 lib-math.cpp:246  9 ins  calls ?luaL_argcheck@hkbInternal@@YAXPEAUlua_State@1@HHPEBD@Z  INLINED from lib-math.cpp
//   +0x119..+0x17a lib-math.cpp:247  24 ins  INLINED from lib-math.cpp
//   +0x17b..+0x18a lib-math.cpp:251  5 ins  INLINED from lib-math.cpp
// statement order: 223 227 229 227 229 227 229 227 231 233 250 251 235 237 238 239 241 243 244 246 247 251
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkbScriptInternal.obj  (module hkbScriptInternal.obj, compiler 17.0.60610.1, build_diff relocations only, tier high)
// source:     Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp
// flags:      -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH _UNICODE UNICODE
// types:      34 defined here, 9 forward-declared, 7 enums
// packed:     hkbInternal::hks::HksClosure::MethodCache (pshpack1.h, library L0769)
// enums:      hkbInternal::HksBytecodeEndianness, hkbInternal::HksBytecodeSharingMode, hkbInternal::HksCompilerSettings::BytecodeSharingFormat, hkbInternal::HksCompilerSettings::IntLiteralOptions, hkbInternal::HksError, hkbInternal::hks::MemoryManager::ChunkColor, hkbInternal::lua_State::Status (no class record: taken as enums, 4 bytes; enumerators not in the facts)
// Every field below is at its PDB offset; the checks at the end generate no code.


namespace hkbInternal {
    struct HksCompilerSettings;
}
namespace hkbInternal {
    struct HksObject;
}
namespace hkbInternal {
    union HksValue;
}
namespace hkbInternal { namespace LuaPlus {
    class LuaObject;
}}
namespace hkbInternal { namespace hks {
    struct ApiStack;
}}
namespace hkbInternal { namespace hks {
    struct CallSite;
}}
namespace hkbInternal { namespace hks {
    class CallStack;
}}
namespace hkbInternal { namespace hks {
    class ChunkHeader;
}}
namespace hkbInternal { namespace hks {
    class ChunkList;
}}
namespace hkbInternal { namespace hks {
    struct DebugHook;
}}
namespace hkbInternal { namespace hks {
    class DebugInstance;
}}
namespace hkbInternal { namespace hks {
    class GarbageCollector;
}}
namespace hkbInternal { namespace hks {
    class GenericChunkHeader;
}}
namespace hkbInternal { namespace hks {
    struct HashTable;
}}
namespace hkbInternal { namespace hks {
    struct HksClosure;
}}
namespace hkbInternal { namespace hks {
    struct HksGcWeights;
}}
namespace hkbInternal { namespace hks {
    struct HksGlobal;
}}
namespace hkbInternal { namespace hks {
    class InternString;
}}
namespace hkbInternal { namespace hks {
    class MemoryManager;
}}
namespace hkbInternal { namespace hks {
    struct Metatable;
}}
namespace hkbInternal { namespace hks {
    struct Method;
}}
namespace hkbInternal { namespace hks {
    struct ProtoList;
}}
namespace hkbInternal { namespace hks {
    union ResumeData_Entry;
}}
namespace hkbInternal { namespace hks {
    struct RuntimeProfileData;
}}
namespace hkbInternal { namespace hks {
    class StaticStringCache;
}}
namespace hkbInternal { namespace hks {
    class StringPinner;
}}
namespace hkbInternal { namespace hks {
    class StringTable;
}}
namespace hkbInternal { namespace hks {
    class StructInst;
}}
namespace hkbInternal { namespace hks {
    class StructProto;
}}
namespace hkbInternal { namespace hks {
    class UpValue;
}}
namespace hkbInternal { namespace hks {
    struct UserData;
}}
namespace hkbInternal { namespace hks {
    struct WeakStack_Entry;
}}
namespace hkbInternal { namespace hks {
    struct cclosure;
}}
namespace hkbInternal {
    struct hksInstruction;
}
namespace hkbInternal {
    struct lua_State;
}
namespace hkbInternal {
    enum HksBytecodeEndianness {};   // enumerators are not in the PDB facts
}
namespace hkbInternal {
    enum HksBytecodeSharingMode {};   // enumerators are not in the PDB facts
}
namespace hkbInternal {
    enum HksError {};   // enumerators are not in the PDB facts
}
namespace hkbInternal {
    // Havok/script/vm/virtualmachine/vm-types.h:241  (size 0x8)
    union HksValue
    {
        union   // fields that share offset 0x0 in the PDB
        {
            hkbInternal::hks::cclosure* cClosure;
            hkbInternal::hks::HksClosure* closure;
            hkbInternal::hks::UserData* userData;
            hkbInternal::hks::HashTable* table;
            hkbInternal::hks::StructInst* tstruct;
            hkbInternal::hks::InternString* str;
            hkbInternal::lua_State* thread;
            void* ptr;
            float number;
            unsigned int native;
            int boolean;
        };
    };
}
namespace hkbInternal {
    // Havok/script/vm/virtualmachine/vm-types.h:268  (size 0x10)
    struct HksObject
    {
        unsigned int t;   // 0x0
        hkbInternal::HksValue v;   // 0x8
    };
}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/state.h:64  (size 0x20)
    struct ApiStack
    {
        hkbInternal::HksObject* top;   // 0x0
        hkbInternal::HksObject* base;   // 0x8
        hkbInternal::HksObject* alloc_top;   // 0x10
        hkbInternal::HksObject* bottom;   // 0x18
    };
}}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/kernel/callstack.h:16  (size 0x30)
    class CallStack
    {
    public:
        struct ActivationRecord;
        // Havok/script/vm/virtualmachine/kernel/callstack.h:33  (size 0x18)
        struct ActivationRecord
        {
            hkbInternal::HksObject* m_base;   // 0x0
            const hkbInternal::hksInstruction* m_returnAddress;   // 0x8
            short m_tailCallDepth;   // 0x10
            short m_numVarargs;   // 0x12
            int m_numExpectedReturns;   // 0x14
        };
        hkbInternal::hks::CallStack::ActivationRecord* m_records;   // 0x0
        hkbInternal::hks::CallStack::ActivationRecord* m_lastrecord;   // 0x8
        hkbInternal::hks::CallStack::ActivationRecord* m_current;   // 0x10
        const hkbInternal::hksInstruction* m_current_lua_pc;   // 0x18
        const hkbInternal::hksInstruction* m_hook_return_addr;   // 0x20
        int m_hook_level;   // 0x28
    };
}}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/memory/memorychunk.h:23  (size 0x8)
    class GenericChunkHeader
    {
    public:
        unsigned __int64 m_flags;   // 0x0
    };
}}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/memory/memorychunk.h:93  (size 0x10)
    class ChunkHeader : public hkbInternal::hks::GenericChunkHeader
    {
    public:
        hkbInternal::hks::ChunkHeader* m_next;   // 0x8
    };
}}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/state.h:93  (size 0x20)
    struct DebugHook
    {
        void* m_callback;   // 0x0; function pointer of unrecorded signature
        int m_mask;   // 0x8
        int m_count;   // 0xc
        int m_counter;   // 0x10
        bool m_inuse;   // 0x14
        const hkbInternal::hksInstruction* m_prevPC;   // 0x18
    };
}}
namespace hkbInternal {
    // Havok/script/vm/virtualmachine/state.h:273  (size 0xe8)
    struct lua_State : public hkbInternal::hks::ChunkHeader
    {
        enum Status {};   // enumerators are not in the PDB facts
        hkbInternal::hks::HksGlobal* m_global;   // 0x10
        hkbInternal::hks::CallStack m_callStack;   // 0x18
        hkbInternal::hks::ApiStack m_apistack;   // 0x48
        hkbInternal::hks::UpValue* pending;   // 0x68
        hkbInternal::HksObject globals;   // 0x70
        hkbInternal::HksObject m_cEnv;   // 0x80
        hkbInternal::hks::CallSite* m_callsites;   // 0x90
        int m_numberOfCCalls;   // 0x98
        void* m_context;   // 0xa0
        hkbInternal::hks::InternString* m_name;   // 0xa8
        hkbInternal::lua_State* m_next;   // 0xb0
        hkbInternal::lua_State* m_nextStateStack;   // 0xb8
        hkbInternal::lua_State::Status m_status;   // 0xc0
        hkbInternal::HksError m_error;   // 0xc4
        hkbInternal::hks::DebugHook m_debugHook;   // 0xc8
    };
}
namespace hkbInternal {
    // Havok/script/vm/virtualmachine/hksextendedapi.h:123  (size 0x28)
    struct HksCompilerSettings
    {
        enum BytecodeSharingFormat {};   // enumerators are not in the PDB facts
        enum IntLiteralOptions {};   // enumerators are not in the PDB facts
        int m_emitStructCode;   // 0x0
        const char** m_stripNames;   // 0x8
        int m_emitGlobalMemoization;   // 0x10
        int _m_isHksGlobalMemoTestingMode;   // 0x14
        hkbInternal::HksCompilerSettings::BytecodeSharingFormat m_bytecodeSharingFormat;   // 0x18
        hkbInternal::HksCompilerSettings::IntLiteralOptions m_enableIntLiterals;   // 0x1c
        void* m_debugMap;   // 0x20; function pointer of unrecorded signature
    };
}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/memory/memorychunk.h:113  (size 0x10)
    class ChunkList
    {
    public:
        hkbInternal::hks::ChunkHeader m_head;   // 0x0
    };
}}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/memory/garbagecollectorweights.h:50  (size 0x30)
    struct HksGcWeights
    {
        int m_removeString;   // 0x0
        int m_finalizeUserdataNoMM;   // 0x4
        int m_finalizeUserdataGcMM;   // 0x8
        int m_cleanCoroutine;   // 0xc
        int m_removeWeak;   // 0x10
        int m_markObject;   // 0x14
        int m_traverseString;   // 0x18
        int m_traverseUserdata;   // 0x1c
        int m_traverseCoroutine;   // 0x20
        int m_traverseWeakTable;   // 0x24
        int m_freeChunk;   // 0x28
        int m_sweepTraverse;   // 0x2c
    };
}}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/memory/garbagecollector.h:209  (size 0x150)
    class GarbageCollector
    {
    public:
        struct GreyStack;
        struct RemarkStack;
        struct ResumeStack;
        struct WeakStack;
        // Havok/script/vm/virtualmachine/memory/garbagecollector.h:230  (size 0x10)
        struct ResumeStack
        {
            hkbInternal::hks::ResumeData_Entry* m_storage;   // 0x0
            int m_numEntries;   // 0x8
            unsigned int m_numAllocated;   // 0xc
        };
        // Havok/script/vm/virtualmachine/memory/garbagecollector.h:245  (size 0x18)
        struct GreyStack
        {
            hkbInternal::HksObject* m_storage;   // 0x0
            unsigned __int64 m_numEntries;   // 0x8
            unsigned __int64 m_numAllocated;   // 0x10
        };
        // Havok/script/vm/virtualmachine/memory/garbagecollector.h:258  (size 0x18)
        struct RemarkStack
        {
            hkbInternal::hks::HashTable** m_storage;   // 0x0
            unsigned __int64 m_numAllocated;   // 0x8
            unsigned __int64 m_numEntries;   // 0x10
        };
        // Havok/script/vm/virtualmachine/memory/garbagecollector.h:219  (size 0x10)
        struct WeakStack
        {
            hkbInternal::hks::WeakStack_Entry* m_storage;   // 0x0
            int m_numEntries;   // 0x8
            unsigned int m_numAllocated;   // 0xc
        };
        int m_target;   // 0x0
        int m_stepsLeft;   // 0x4
        int m_stepLimit;   // 0x8
        hkbInternal::hks::HksGcWeights m_costs;   // 0xc
        int m_unit;   // 0x3c
        _SETJMP_FLOAT128 (*m_jumpPoint)[16];   // 0x40
        hkbInternal::lua_State* m_mainState;   // 0x48
        hkbInternal::lua_State* m_finalizerState;   // 0x50
        hkbInternal::hks::MemoryManager* m_memory;   // 0x58
        int m_phase;   // 0x60
        hkbInternal::hks::GarbageCollector::ResumeStack m_resumeStack;   // 0x68
        hkbInternal::hks::GarbageCollector::GreyStack m_greyStack;   // 0x78
        hkbInternal::hks::GarbageCollector::RemarkStack m_remarkStack;   // 0x90
        hkbInternal::hks::GarbageCollector::WeakStack m_weakStack;   // 0xa8
        int m_finalizing;   // 0xb8
        hkbInternal::HksObject m_safeTableValue;   // 0xc0
        hkbInternal::lua_State* m_startOfStateStackList;   // 0xd0
        hkbInternal::lua_State* m_endOfStateStackList;   // 0xd8
        hkbInternal::lua_State* m_currentState;   // 0xe0
        hkbInternal::HksObject m_safeValue;   // 0xe8
        void* m_compiler;   // 0xf8
        void* m_bytecodeReader;   // 0x100
        void* m_bytecodeWriter;   // 0x108
        int m_pauseMultiplier;   // 0x110
        int m_stepMultiplier;   // 0x114
        bool m_stopped;   // 0x118
        void* m_gcPolicy;   // 0x120; function pointer of unrecorded signature
        unsigned __int64 m_pauseTriggerMemoryUsage;   // 0x128
        int m_stepTriggerCountdown;   // 0x130
        unsigned int m_stringTableIndex;   // 0x134
        unsigned int m_stringTableSize;   // 0x138
        hkbInternal::hks::UserData* m_lastBlackUD;   // 0x140
        hkbInternal::hks::UserData* m_activeUD;   // 0x148
    };
}}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/memory/memorymanager.h:24  (size 0x58)
    class MemoryManager
    {
    public:
        enum ChunkColor {};   // enumerators are not in the PDB facts
        void* m_allocator;   // 0x0; function pointer of unrecorded signature
        void* m_allocatorUd;   // 0x8
        hkbInternal::hks::MemoryManager::ChunkColor m_chunkColor;   // 0x10
        unsigned __int64 m_used;   // 0x18
        unsigned __int64 m_highwatermark;   // 0x20
        hkbInternal::hks::ChunkList m_allocationList;   // 0x28
        hkbInternal::hks::ChunkList m_sweepList;   // 0x38
        hkbInternal::hks::ChunkHeader* m_lastKeptChunk;   // 0x48
        hkbInternal::lua_State* m_state;   // 0x50
    };
}}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/state.h:168  (size 0x10)
    struct ProtoList
    {
        hkbInternal::hks::StructProto** m_protoList;   // 0x0
        unsigned short m_protoSize;   // 0x8
        unsigned short m_protoAllocSize;   // 0xa
    };
}}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/state.h:121  (size 0xb0)
    struct RuntimeProfileData
    {
        struct Stats;
        // Havok/script/vm/virtualmachine/state.h:123  (size 0x50)
        struct Stats
        {
            unsigned __int64 hksTime;   // 0x0
            unsigned __int64 callbackTime;   // 0x8
            unsigned __int64 gcTime;   // 0x10
            unsigned __int64 cFinalizerTime;   // 0x18
            unsigned __int64 compilerTime;   // 0x20
            unsigned int hkssTimeSamples;   // 0x28
            unsigned int callbackTimeSamples;   // 0x2c
            unsigned int gcTimeSamples;   // 0x30
            unsigned int compilerTimeSamples;   // 0x34
            unsigned int num_newuserdata;   // 0x38
            unsigned int num_tablerehash;   // 0x3c
            unsigned int num_pushstring;   // 0x40
            unsigned int num_pushcfunction;   // 0x44
            unsigned int num_newtables;   // 0x48
        };
        __int64 stackDepth;   // 0x0
        __int64 callbackDepth;   // 0x8
        unsigned __int64 lastTimer;   // 0x10
        hkbInternal::hks::RuntimeProfileData::Stats frameStats;   // 0x18
        unsigned __int64 gcStartTime;   // 0x68
        unsigned __int64 finalizerStartTime;   // 0x70
        unsigned __int64 compilerStartTime;   // 0x78
        unsigned __int64 compilerStartGCTime;   // 0x80
        unsigned __int64 compilerStartGCFinalizerTime;   // 0x88
        unsigned __int64 compilerCallbackStartTime;   // 0x90
        __int64 compilerDepth;   // 0x98
        void* outFile;   // 0xa0
        hkbInternal::lua_State* rootState;   // 0xa8
    };
}}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/string/staticstring.h:76  (size 0x290)
    class StaticStringCache
    {
    public:
        hkbInternal::HksObject m_objects[41];   // 0x0
    };
}}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/string/internstring.h:158  (size 0x18)
    class StringTable
    {
    public:
        hkbInternal::hks::InternString** m_data;   // 0x0
        unsigned int m_count;   // 0x8
        unsigned int m_mask;   // 0xc
        hkbInternal::hks::StringPinner* m_pinnedStrings;   // 0x10
    };
}}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/state.h:176  (size 0x5a8)
    struct HksGlobal
    {
        hkbInternal::hks::MemoryManager m_memory;   // 0x0
        hkbInternal::hks::GarbageCollector m_collector;   // 0x58
        hkbInternal::hks::StringTable m_stringTable;   // 0x1a8
        hkbInternal::HksBytecodeSharingMode m_bytecodeSharingMode;   // 0x1c0
        unsigned int m_tableVersionInitializer;   // 0x1c4
        hkbInternal::HksObject m_registry;   // 0x1c8
        hkbInternal::hks::ProtoList m_protoList;   // 0x1d8
        hkbInternal::hks::HashTable* m_structProtoByName;   // 0x1e8
        hkbInternal::hks::ChunkList m_userDataList;   // 0x1f0
        hkbInternal::lua_State* m_root;   // 0x200
        hkbInternal::hks::StaticStringCache m_staticStringCache;   // 0x208
        hkbInternal::hks::DebugInstance* m_debugger;   // 0x498
        void* m_profiler;   // 0x4a0
        hkbInternal::hks::RuntimeProfileData m_runProfilerData;   // 0x4a8
        hkbInternal::HksCompilerSettings m_compilerSettings;   // 0x558
        void* m_panicFunction;   // 0x580; function pointer of unrecorded signature
        hkbInternal::LuaPlus::LuaObject* m_luaplusObjectList;   // 0x588
        int m_heapAssertionFrequency;   // 0x590
        int m_heapAssertionCount;   // 0x594
        void* m_logFunction;   // 0x598; function pointer of unrecorded signature
        hkbInternal::HksBytecodeEndianness m_bytecodeDumpEndianness;   // 0x5a0
    };
}}
namespace hkbInternal {
    // Havok/script/vm/virtualmachine/vm-types.h:167  (size 0x4)
    struct hksInstruction
    {
        unsigned int code;   // 0x0
    };
}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/kernel/upvalue.h:13  (size 0x30)
    class UpValue : public hkbInternal::hks::ChunkHeader
    {
    public:
        hkbInternal::HksObject m_storage;   // 0x10
        hkbInternal::HksObject* loc;   // 0x20
        hkbInternal::hks::UpValue* m_next;   // 0x28
    };
}}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/kernel/closure.h:17  (size 0x40)
    struct cclosure : public hkbInternal::hks::ChunkHeader
    {
        void* m_function;   // 0x10; function pointer of unrecorded signature
        hkbInternal::hks::HashTable* m_env;   // 0x18
        short m_numUpvalues;   // 0x20
        short m_flags;   // 0x22
        hkbInternal::hks::InternString* m_name;   // 0x28
        hkbInternal::HksObject m_upvalues[1];   // 0x30
    };
}}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/kernel/closure.h:112  (size 0x40)
    struct HksClosure : public hkbInternal::hks::ChunkHeader
    {
        struct MethodCache;
        // Havok/script/vm/virtualmachine/kernel/closure.h:137  (size 0x14)
        struct MethodCache
        {
            const hkbInternal::HksObject* consts;   // 0x0
            const hkbInternal::hksInstruction* inst;   // 0x8
            unsigned short m_numRegisters;   // 0x10
            unsigned char m_flags;   // 0x12
            unsigned char num_params;   // 0x13
        };
        hkbInternal::hks::Method* m_method;   // 0x10
        hkbInternal::hks::HashTable* m_env;   // 0x18
        unsigned char m_mayHaveUpvalues;   // 0x20
        hkbInternal::hks::HksClosure::MethodCache m_cache;   // 0x21
        hkbInternal::hks::UpValue* m_upvalues[1];   // 0x38
    };
}}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/userdata.h:26  (size 0x28)
    struct UserData : public hkbInternal::hks::ChunkHeader
    {
        hkbInternal::hks::HashTable* m_env;   // 0x10
        hkbInternal::hks::Metatable* m_meta;   // 0x18
        char m_data[8];   // 0x20
    };
}}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/kstable/table.h:19  (size 0x48)
    struct HashTable : public hkbInternal::hks::ChunkHeader
    {
        class Node;
        hkbInternal::hks::Metatable* m_meta;   // 0x10
        unsigned int m_version;   // 0x18
        unsigned int m_mask;   // 0x1c
        hkbInternal::hks::HashTable::Node* m_hashPart;   // 0x20
        hkbInternal::HksObject* m_arrayPart;   // 0x28
        unsigned int m_arraySize;   // 0x30
        hkbInternal::hks::HashTable::Node* m_freeNode;   // 0x38
        hkbInternal::hks::HashTable::Node* m_lastNode;   // 0x40
    };
}}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/hksstruct.h:380  (size 0x20)
    class StructInst : public hkbInternal::hks::ChunkHeader
    {
    public:
        hkbInternal::HksValue m_slotStorage[2];   // 0x10
    };
}}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/string/internstring.h:39  (size 0x38)
    class InternString : public hkbInternal::hks::GenericChunkHeader
    {
    public:
        unsigned __int64 m_lengthbits;   // 0x8
        unsigned int m_hash;   // 0x10
        char m_data[30];   // 0x14
    };
}}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/state.h:33  (size 0x110)
    struct CallSite
    {
        _SETJMP_FLOAT128 m_jumpBuffer[16];   // 0x0
        hkbInternal::hks::CallSite* m_prev;   // 0x100
        unsigned char pad_0108[0x8];
    };
}}
namespace hkbInternal { namespace hks {
    int math_random(hkbInternal::lua_State * s);   // the target
}}
namespace hkbInternal {
    int luaL_checkinteger(hkbInternal::lua_State * s, int narg);   // callee 0x141a0f620
}
namespace hkbInternal {
    void luaL_argcheck(hkbInternal::lua_State * s, int cond, int narg, char const * extramsg);   // callee 0x141a0f440
}


namespace hkbInternal { namespace hks {
inline void hksPushNumber(hkbInternal::lua_State * s, float v)
{
    HksObject* t = s->m_apistack.top;
    t->v.number = v;
    t->t = 3;
    s->m_apistack.top = t + 1;
}
int math_random(hkbInternal::lua_State * s)
{
    float r = (float)(rand() % 32767) * (1.0f / 32767.0f);
    int n = (int)(s->m_apistack.top - s->m_apistack.base);
    if (n == 0)
    {
        hksPushNumber(s, r);
    }
    else if (n == 1)
    {
        float u = (float)luaL_checkinteger(s, 1);
        luaL_argcheck(s, 1.0f <= u, 1, "interval is empty");
        hksPushNumber(s, floorf(r * u) + 1.0f);
    }
    else if (n >= 2)
    {
        float l = (float)luaL_checkinteger(s, 1);
        float u = (float)luaL_checkinteger(s, 2);
        luaL_argcheck(s, l <= u, 2, "interval is empty");
        hksPushNumber(s, floorf(r * (u - l + 1.0f)) + l);
    }
    return 1;
}
}}
}   // namespace ns_hkbInternal_hks_math_random

// @f4 0x141a3c850  Havok/script/vm/virtualmachine/lib/lib-math.cpp:43
namespace ns_hkbInternal_hks_math_abs {
// src: PC_PDB_2019 0x141a3c850
struct TValue { int type; int pad; float n; int pad2; };
struct lua_State { char pad[0x48]; TValue* top; };
float hkbInternal_luaL_checknumber(lua_State* L, int idx);
int hkbInternal_hks_math_abs(lua_State* s) {
    float x = hkbInternal_luaL_checknumber(s, 1);
    TValue* t = s->top;
    t->type = 3;
    t->n = fabsf(x);
    s->top = t + 1;
    return 1;
}
}   // namespace ns_hkbInternal_hks_math_abs

// @f4 0x141a3c9c0  Havok/script/vm/virtualmachine/lib/lib-math.cpp:79
namespace ns_hkbInternal_hks_math_ceil {
namespace hkbInternal {

struct TValue
{
    int tt;                 // 0x00
    int pad04;
    float number;           // 0x08
    int pad0c;
};

struct lua_State
{
    char pad00[0x48];
    TValue* top;            // 0x48
};

float luaL_checknumber(lua_State* L, int narg);

// src: PC_PDB_2019 0x141a3c9c0
int math_ceil(lua_State* s)
{
    float value = ceilf(luaL_checknumber(s, 1));
    TValue* top = s->top;
    top->tt = 3;
    top->number = value;
    s->top = top + 1;
    return 1;
}

}
}   // namespace ns_hkbInternal_hks_math_ceil

// @f4 0x141a3caf0  Havok/script/vm/virtualmachine/lib/lib-math.cpp:114
namespace ns_hkbInternal_hks_math_floor {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal {

struct StackValue
{
    uint32_t type;
    uint8_t unknown004[4];
    float number;
    uint8_t unknown00c[4];
};

struct lua_State
{
    uint8_t unknown000[0x48];
    StackValue* stack;
};

float luaL_checknumber(lua_State* state, int index);

}

int hkbInternal_hks_math_floor(hkbInternal::lua_State* s)
{
    float value = hkbInternal::luaL_checknumber(s, 1);
    float pushed = floorf(value);
    hkbInternal::StackValue* stack = s->stack;
    stack->type = 3;
    stack->number = pushed;
    s->stack = stack + 1;
    return 1;
}
}   // namespace ns_hkbInternal_hks_math_floor

// @f4 0x141a3cd20  Havok/script/vm/virtualmachine/lib/lib-math.cpp:274
namespace ns_hkbInternal_hks_math_sqrt {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)


namespace hkbInternal
{
struct StackValue
{
    uint32_t type;
    uint8_t unknown004[4];
    float number;
    uint8_t unknown00c[4];
};

struct lua_State
{
    uint8_t unknown000[0x48];
    StackValue* stack;
};

float luaL_checknumber(lua_State* state, int index);
}

int hkbInternal_hks_math_sqrt(hkbInternal::lua_State* s)
{
    float number = sqrtf(hkbInternal::luaL_checknumber(s, 1));
    hkbInternal::StackValue* stack = s->stack;
    stack->type = 3;
    stack->number = number;
    s->stack = stack + 1;
    return 1;
}
}   // namespace ns_hkbInternal_hks_math_sqrt

// @f4 0x141a45e20  Havok/script/vm/virtualmachine/kernel/interpreter.cpp:246
namespace ns_hkbInternal_hks_operator_cast_outofline_hkbInternal_hks_OpcodeMod {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ??$operator_outofline@UOpcodeMod@hks@hkbInternal@@@hks@hkbInternal@@YA?AUHksObject@1@PEAUlua_State@1@U21@1PEBUhksInstruction@1@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -Gd -TP
// source: Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
namespace hkbInternal {
	struct HksCompilerSettings;
}
namespace hkbInternal {
	struct HksObject;
}
namespace hkbInternal {
	union HksValue;
}
namespace hkbInternal { namespace LuaPlus {
	class LuaObject;
}}
namespace hkbInternal { namespace hks {
	struct ApiStack;
}}
namespace hkbInternal { namespace hks {
	struct CallSite;
}}
namespace hkbInternal { namespace hks {
	class CallStack;
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader;
}}
namespace hkbInternal { namespace hks {
	class ChunkList;
}}
namespace hkbInternal { namespace hks {
	struct DebugHook;
}}
namespace hkbInternal { namespace hks {
	class DebugInstance;
}}
namespace hkbInternal { namespace hks {
	class GarbageCollector;
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader;
}}
namespace hkbInternal { namespace hks {
	struct HashTable;
}}
namespace hkbInternal { namespace hks {
	struct HksClosure;
}}
namespace hkbInternal { namespace hks {
	struct HksGcWeights;
}}
namespace hkbInternal { namespace hks {
	struct HksGlobal;
}}
namespace hkbInternal { namespace hks {
	class InternString;
}}
namespace hkbInternal { namespace hks {
	class MemoryManager;
}}
namespace hkbInternal { namespace hks {
	struct Metatable;
}}
namespace hkbInternal { namespace hks {
	struct Method;
}}
namespace hkbInternal { namespace hks {
	struct ProtoList;
}}
namespace hkbInternal { namespace hks {
	union ResumeData_Entry;
}}
namespace hkbInternal { namespace hks {
	struct RuntimeProfileData;
}}
namespace hkbInternal { namespace hks {
	class StaticStringCache;
}}
namespace hkbInternal { namespace hks {
	class StringPinner;
}}
namespace hkbInternal { namespace hks {
	class StringTable;
}}
namespace hkbInternal { namespace hks {
	class StructInst;
}}
namespace hkbInternal { namespace hks {
	class StructProto;
}}
namespace hkbInternal { namespace hks {
	class UpValue;
}}
namespace hkbInternal { namespace hks {
	struct UserData;
}}
namespace hkbInternal { namespace hks {
	struct WeakStack_Entry;
}}
namespace hkbInternal { namespace hks {
	struct cclosure;
}}
namespace hkbInternal {
	struct hksInstruction;
}
namespace hkbInternal {
	struct lua_State;
}
namespace hkbInternal {
	enum HksBytecodeEndianness {};
}
namespace hkbInternal {
	enum HksBytecodeSharingMode {};
}
namespace hkbInternal {
	enum HksError {};
}
namespace hkbInternal { namespace hks {
	enum Metamethod {};
}}
namespace hkbInternal {
	union HksValue
	{
		union
		{
			hkbInternal::hks::cclosure* cClosure;
			hkbInternal::hks::HksClosure* closure;
			hkbInternal::hks::UserData* userData;
			hkbInternal::hks::HashTable* table;
			hkbInternal::hks::StructInst* tstruct;
			hkbInternal::hks::InternString* str;
			hkbInternal::lua_State* thread;
			void* ptr;
			float number;
			unsigned int native;
			int boolean;
		};
	};
}
namespace hkbInternal {
	struct HksObject
	{
		unsigned int t;
		hkbInternal::HksValue v;
	};
}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader
	{
	public:
		unsigned __int64 m_flags;
	};
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader : public hkbInternal::hks::GenericChunkHeader
	{
	public:
		hkbInternal::hks::ChunkHeader* m_next;
	};
}}
namespace hkbInternal { namespace hks {
	class InternString : public hkbInternal::hks::GenericChunkHeader
	{
	public:
		unsigned __int64 m_lengthbits;
		unsigned int m_hash;
		char m_data[30];
	};
}}
namespace hkbInternal { namespace hks {
	struct ApiStack
	{
		hkbInternal::HksObject* top;
		hkbInternal::HksObject* base;
		hkbInternal::HksObject* alloc_top;
		hkbInternal::HksObject* bottom;
	};
}}
namespace hkbInternal { namespace hks {
	class CallStack
	{
	public:
		struct ActivationRecord;
		void growApiStack(hkbInternal::lua_State * s, int extra);
		hkbInternal::hks::CallStack::ActivationRecord* m_records;
		hkbInternal::hks::CallStack::ActivationRecord* m_lastrecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_current;
		const hkbInternal::hksInstruction* m_current_lua_pc;
		const hkbInternal::hksInstruction* m_hook_return_addr;
		int m_hook_level;
	};
}}
namespace hkbInternal { namespace hks {
	struct DebugHook
	{
		void* m_callback;
		int m_mask;
		int m_count;
		int m_counter;
		bool m_inuse;
		const hkbInternal::hksInstruction* m_prevPC;
	};
}}
namespace hkbInternal {
	struct lua_State : public hkbInternal::hks::ChunkHeader
	{
		enum Status {};
		hkbInternal::hks::HksGlobal* m_global;
		hkbInternal::hks::CallStack m_callStack;
		hkbInternal::hks::ApiStack m_apistack;
		hkbInternal::hks::UpValue* pending;
		hkbInternal::HksObject globals;
		hkbInternal::HksObject m_cEnv;
		hkbInternal::hks::CallSite* m_callsites;
		int m_numberOfCCalls;
		void* m_context;
		hkbInternal::hks::InternString* m_name;
		hkbInternal::lua_State* m_next;
		hkbInternal::lua_State* m_nextStateStack;
		hkbInternal::lua_State::Status m_status;
		hkbInternal::HksError m_error;
		hkbInternal::hks::DebugHook m_debugHook;
	};
}
namespace hkbInternal {
	struct hksInstruction
	{
		unsigned int code;
	};
}
namespace hkbInternal { namespace hks {
	int stringToNumber(char const * strptr, unsigned __int64 len, float & dd);
}}
namespace hkbInternal { namespace hks {
	void callBinaryHandler(hkbInternal::lua_State * s, hkbInternal::HksObject const * bv, hkbInternal::HksObject const * cv, hkbInternal::hks::Metamethod event, char const * op, hkbInternal::hksInstruction const * pc);
}}
namespace hkbInternal { namespace hks {
    inline HksObject hksx_number(float f)
    {
        HksObject r;
        r.v.number = f;
        r.t = 3;
        return r;
    }
    struct OpcodeMod {};
    extern const char* hkbInternal_hks_OpcodeMod_name;

    template<class Op>
    HksObject operator_outofline(lua_State* s, HksObject left, HksObject right, const hksInstruction* PC);

    template<class Op>
    HksObject operator_outofline(lua_State* s, HksObject left, HksObject right, const hksInstruction* PC)
    {
        float a;
        float b;
        float t1;
        if ((left.t & 0xf) == 3) {
            a = left.v.number;
        } else if ((left.t & 0xf) == 4 && stringToNumber(left.v.str->m_data, left.v.str->m_lengthbits & 0x3fffffffffffffffULL, t1)) {
            a = t1;
        } else {
            goto slow;
        }
        if ((right.t & 0xf) == 3) {
            b = right.v.number;
        } else if ((right.t & 0xf) == 4 && stringToNumber(right.v.str->m_data, right.v.str->m_lengthbits & 0x3fffffffffffffffULL, t1)) {
            b = t1;
        } else {
            goto slow;
        }
        {
            return hksx_number(a - floorf(a / b) * b);
        }
    slow:
        if (s->m_apistack.top + 3 > s->m_apistack.alloc_top)
            s->m_callStack.growApiStack(s, 3);
        callBinaryHandler(s, &left, &right, (Metamethod)7, hkbInternal_hks_OpcodeMod_name, PC);
        {
            HksObject r = s->m_apistack.top[-1];
            s->m_apistack.top = s->m_apistack.top - 1;
            return r;
        }
    }

    template HksObject operator_outofline<OpcodeMod>(lua_State* s, HksObject left, HksObject right, const hksInstruction* PC);
}}
}   // namespace ns_hkbInternal_hks_operator_cast_outofline_hkbInternal_hks_OpcodeMod
