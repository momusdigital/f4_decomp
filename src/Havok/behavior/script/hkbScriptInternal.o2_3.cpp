// Functions of Havok/behavior/script/hkbScriptInternal in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <cstdint>
#include <emmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <new>
#include <stdlib.h>
#include <xmmintrin.h>

// @f4 0x141a4ed60  Havok/script/vm/virtualmachine/hksstruct.h:256
namespace ns_hkbInternal_hks_StructProto_findSlot_lua_State {
namespace hkbInternal {
struct lua_State;
namespace hks {
struct InternString { char unk00[0x38]; };
extern InternString hkbInternal_hks_StaticStringCache_s_strings[];
enum Metamethod { MM0 };
struct StructSlot
{
    InternString* m_name;
    unsigned short m_protoIndex;
    unsigned char m_type;
    int m_specialSlot;
    unsigned char m_slotIndex;
    unsigned char m_slotPosIndex;
};
struct StructProto
{
    unsigned long long m_slotsSize;
    int m_hasMeta;
    int m_hasBacking;
    int m_isForward;
    unsigned short m_protoIndex;
    InternString* m_name;
    StructSlot m_slots[1];
    const StructSlot* findSlot(lua_State* s, Metamethod m) const;
};
// src: PC_PDB_2019 0x141a4ed60
const StructSlot* StructProto::findSlot(lua_State* s, Metamethod m) const
{
    const InternString* name = &hkbInternal_hks_StaticStringCache_s_strings[m];
    for (unsigned long long i = 0; i < m_slotsSize; ++i)
    {
        if (m_slots[i].m_name == name)
            return &m_slots[i];
    }
    return 0;
}
}}
}   // namespace ns_hkbInternal_hks_StructProto_findSlot_lua_State

// @f4 0x141a4edb0  Havok/script/vm/virtualmachine/hksstruct.h:243
namespace ns_hkbInternal_hks_StructProto_findSlot_InternString {
uint64_t * hkbInternal_hks_StructProto_findSlot_InternString(uint64_t *self,uint64_t name)
{
  uint64_t index;
  uint64_t *value2;

  index = 0;
  if (*self != 0) {
    value2 = self + 4;
    do {
      if (*value2 == name) {
        return self + index * 3 + 4;
      }
      index = index + 1;
      value2 = value2 + 3;
    } while (index < *self);
  }
  return (uint64_t *)0x0;
}
}   // namespace ns_hkbInternal_hks_StructProto_findSlot_InternString

// @f4 0x141a4edf0  Havok/script/vm/virtualmachine/kernel/Method.h:118
namespace ns_hkbInternal_hks_Method_fixLineInfoPointer {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    uint8_t pad18[0x30];
    unsigned char m48; // +0x48
};


void* hkbInternal_hks_Method_fixLineInfoPointer(Object* d)
{
    d->m10 = &d->m48;
    return &d->m48;
}
}   // namespace ns_hkbInternal_hks_Method_fixLineInfoPointer

// @f4 0x141a4ee00  Havok/script/vm/virtualmachine/kernel/Method.h:125
namespace ns_hkbInternal_hks_Method_fixLocalInfoPointer {
struct DebugInfo
{
    uint8_t unknown000[8];
    uint32_t lineInfo_size;
    uint8_t unknown00c[0x34];
    uint64_t localInfo_data;
};

void hkbInternal_hks_Method_fixLocalInfoPointer(DebugInfo* d)
{
    uint64_t offset = d->lineInfo_size;
    offset += 0x12;
    d->localInfo_data = (uint64_t)d + offset * 4;
}
}   // namespace ns_hkbInternal_hks_Method_fixLocalInfoPointer

// @f4 0x141a4ee10  Havok/script/vm/virtualmachine/kernel/Method.h:133
void hkbInternal_hks_Method_fixUpvalInfoPointer(int64_t d)
{
  *(uint64_t *)(d + 0x20) =
       d + ((uint64_t)*(uint32_t *)(d + 8) + (uint64_t)*(uint32_t *)(d + 0x38) * 4 +
                 0x12) * 4;
  return;
}

// @f4 0x141a4ee30  Havok/script/vm/virtualmachine/memory/MemoryManager.h:99
namespace ns_hkbInternal_hks_MemoryManager_freeExternal {
struct MemoryManager
{
    void* unk00;
    void* unk08;
    void freeExternal(void* ptr, void* size);
};

void MemoryManager::freeExternal(void* ptr, void* size)
{
    void (*fn)(void*, void*, void*, int) = (void (*)(void*, void*, void*, int))unk00;
    fn(unk08, ptr, size, 0);
}
}   // namespace ns_hkbInternal_hks_MemoryManager_freeExternal

// @f4 0x141a4ee40  Havok/script/vm/virtualmachine/memoryutils.h:81
struct CallbackHolder
{
    void* unk00;
    void* unk08;
    void* unk10;
};

struct CallbackTarget
{
    void (*fn)(void* context, void* arg1, void* arg2, void* arg3);
    void* context;
};

void hkbInternal_hks_freeMemoryExternal(CallbackHolder* holder, void* ptr, void* size)
{
    CallbackTarget* target = (CallbackTarget*)holder->unk10;
    target->fn(target->context, ptr, size, 0);
}

// @f4 0x141a4ee50  Havok/script/vm/virtualmachine/memoryutils.h:63
namespace ns_hkbInternal_hks_freeMemoryNoHeader {
struct lua_State;

struct lua_State
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkbInternal_hks_MemoryManager_release(void*);

void hkbInternal_hks_freeMemoryNoHeader(lua_State* s)
{
    hkbInternal_hks_MemoryManager_release(s->m10);
}
}   // namespace ns_hkbInternal_hks_freeMemoryNoHeader

// @f4 0x141a4ee60  Havok/script/vm/virtualmachine/memoryutils.h:58
namespace ns_hkbInternal_hks_freeNoSweeper {
struct lua_State;

struct lua_State
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkbInternal_hks_MemoryManager_release(void*);

void hkbInternal_hks_freeNoSweeper(lua_State* s)
{
    hkbInternal_hks_MemoryManager_release(s->m10);
}
}   // namespace ns_hkbInternal_hks_freeNoSweeper

// @f4 0x141a4ee70  VC/math.h:523
namespace ns_frexp {
float frexp_float_int(float _X, int * _Y)
{
    double result = frexp((double)_X, _Y);
    return (float)result;
}
}   // namespace ns_frexp

// @f4 0x141a4ee90  Havok/script/vm/virtualmachine/kernel/CallStack.inl:205
namespace ns_hkbInternal_hks_CallStack_functionReturn_hkbScriptInternal {
// src: PC_PDB_2019 0x141a4ee90

namespace hkbInternal {

struct HksValue {
    uint64_t u;
};

struct HksObject {
    uint32_t t;
    HksValue v;
};

struct lua_State;

namespace hks {

struct ApiStack {
    HksObject* m_top;    // +0x00
    HksObject* m_base;   // +0x08
};

struct ActivationRecord {
    HksObject* m_result;  // +0x00
    int32_t    m_flags;   // +0x08
    int32_t    m_pad;     // +0x0c
    int16_t    m_type;    // +0x10
    int16_t    m_numArgs; // +0x12
    int32_t    m_numRet;  // +0x14
};                        // size 0x18

struct CallStack {
    void*             m_records;           // +0x00
    void*             m_lastrecord;        // +0x08
    ActivationRecord* m_current;           // +0x10
    const void*       m_current_lua_pc;    // +0x18
    const void*       m_hook_return_addr;  // +0x20
    int               m_hook_level;        // +0x28

    HksObject* functionReturn(lua_State* s, int numReturnValues,
                              HksObject* results, bool restoreTop);
};                                          // size 48

} // namespace hks

struct ChunkHeader {
    uint64_t m_tag;   // +0x00
    uint64_t m_size;  // +0x08
};

struct HksGlobal;

struct lua_State {
    ChunkHeader        m_header;     // +0x00
    HksGlobal*         m_global;     // +0x10
    hks::CallStack     m_callStack;  // +0x18 (48 bytes) -> +0x48
    hks::ApiStack      m_apistack;   // +0x48
};

} // namespace hkbInternal

hkbInternal::HksObject* hkbInternal::hks::CallStack::functionReturn(
        hkbInternal::lua_State* s, int numReturnValues,
        hkbInternal::HksObject* results, bool restoreTop) {

    hks::ActivationRecord* cur = this->m_current;

    uint32_t avail = (uint32_t)(s->m_apistack.m_top - results);
    uint32_t count = (uint32_t)numReturnValues;
    if (avail < count)
        count = avail;

    uint32_t numRet = (uint32_t)cur->m_numRet;
    uint32_t total = numRet;
    if (count < numRet)
        total = count;

    HksObject* dest = s->m_apistack.m_base - (cur->m_numArgs + 1);

    for (uint32_t i = 0; i < total; ++i)
        dest[i] = results[i];

    HksObject* resultPtr = cur->m_result;
    void* p = 0;
    if (restoreTop)
        p = *(void**)((char*)resultPtr - 8);

    HksObject* clearEnd;
    if ((int)numRet != -1) {
        if (restoreTop) {
            uint16_t off = *(uint16_t*)((char*)p + 0x31);
            clearEnd = resultPtr + ((long long)off + cur->m_numArgs);
        } else {
            clearEnd = dest + numRet;
        }
        HksObject* clearStart = dest + total;
        while (clearStart < clearEnd) {
            clearStart->t = 0;
            ++clearStart;
        }
    } else {
        clearEnd = dest + total;
    }

    s->m_apistack.m_top = clearEnd;
    s->m_apistack.m_base = resultPtr;
    this->m_current = cur - 1;

    return resultPtr;
}
}   // namespace ns_hkbInternal_hks_CallStack_functionReturn_hkbScriptInternal

// @f4 0x141a4efa0  Havok/script/vm/virtualmachine/kernel/CallStack.inl:267
namespace ns_hkbInternal_hks_CallStack_functionReturn_HksClosure {
// 0x141a4efa0

struct HksObject {
    uint64_t lo;
    uint64_t hi;
};

struct ActivationRecord {
    HksObject* m_base;
    void* m_returnAddress;
    uint16_t m_tailCallDepth;
    int16_t m_numVarargs;
    uint32_t m_numExpectedReturns;
};

struct CallStack {
    char pad00[0x10];
    ActivationRecord* ci;
};

struct lua_State {
    char pad00[0x48];
    HksObject* top;
    HksObject* base;
};

#pragma pack(push, 1)
struct HksClosure {
    char pad00[0x31];
    uint16_t maxStack;
};
#pragma pack(pop)

extern "C" HksObject* hkbInternal_hks_CallStack_functionReturn(CallStack* state, lua_State* s, int numReturnValues, HksObject* results, bool restoreTop, HksClosure** out_func, void** out_pc) {
    ActivationRecord* ci = state->ci;
    uint32_t nresults = ci->m_numExpectedReturns;
    uint32_t avail = static_cast<uint32_t>(s->top - results);
    uint32_t count = avail < numReturnValues ? avail : numReturnValues;
    uint32_t toCopy = count < nresults ? count : nresults;

    HksObject* dst = s->base - (ci->m_numVarargs + 1);
    for (uint32_t i = 0; i < toCopy; ++i) {
        dst[i] = results[i];
    }

    HksObject* oldBase = ci->m_base;
    HksClosure* cl = nullptr;
    if (restoreTop) {
        cl = *reinterpret_cast<HksClosure**>(reinterpret_cast<char*>(oldBase) - 8);
    }

    HksObject* newTop;
    if (nresults != 0xffffffffu) {
        if (restoreTop) {
            newTop = oldBase + (static_cast<uint64_t>(cl->maxStack) + static_cast<int64_t>(ci->m_numVarargs));
        } else {
            newTop = dst + nresults;
        }
        for (HksObject* p = dst + toCopy; p < newTop; ++p) {
            *reinterpret_cast<uint32_t*>(p) = 0;
        }
    } else {
        newTop = dst + toCopy;
    }

    *out_func = cl;
    *out_pc = ci->m_returnAddress;
    s->base = oldBase;
    s->top = newTop;
    state->ci = ci - 1;
    return oldBase;
}
}   // namespace ns_hkbInternal_hks_CallStack_functionReturn_HksClosure

// @f4 0x141a4f0e0  Havok/script/vm/virtualmachine/compiler/compilerinterface.cpp:192
namespace ns_hkbInternal_hks_CompilerFuncObject_getAcceptor {
namespace hkbInternal {
class HksCompilerSettings { public: size_t getStripSize() const; };
namespace hks {
class CompilerParseAcceptor { public: uint64_t a; };
struct CompilerFuncArg { HksCompilerSettings* m_settings; };
class CompilerFuncObject {
public:
    CompilerParseAcceptor* getAcceptor(CompilerFuncArg* p);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    CompilerParseAcceptor m_acceptor;          // e8
    CompilerParseAcceptor* GetStrippedAcceptor() { return reinterpret_cast<CompilerParseAcceptor*>(reinterpret_cast<char*>(this) + 0x9408); }   // stripped-bytecode acceptor at +0x9408 (intervening layout omitted)
};
}}

// src: PC_PDB_2019 0x141a4f0e0
hkbInternal::hks::CompilerParseAcceptor* hkbInternal::hks::CompilerFuncObject::getAcceptor(CompilerFuncArg* p) {
    return p->m_settings->getStripSize() ? GetStrippedAcceptor() : &m_acceptor;
}
}   // namespace ns_hkbInternal_hks_CompilerFuncObject_getAcceptor

// @f4 0x141a4f200  Havok/script/vm/virtualmachine/hksstruct.inl:130
namespace ns_hkbInternal_hks_StructInst_getArrayValue {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal
{
    struct HksObject
    {
        uint64_t value0;
        uint64_t value1;
    };

    namespace hks
    {
        struct HashTable
        {
            HksObject getArrayValue(int index) const;
        };

        struct StructInst
        {
            uint8_t unknown000[0x28];
            HashTable* hashtable;

            HksObject getArrayValue(int index) const;
        };
    }
}

extern hkbInternal::HksObject hkbInternal_hks_NilValue;

hkbInternal::HksObject hkbInternal::hks::StructInst::getArrayValue(int k) const
{
    HashTable* table = this->hashtable;
    if (table)
        return table->getArrayValue(k);
    return hkbInternal_hks_NilValue;
}
}   // namespace ns_hkbInternal_hks_StructInst_getArrayValue

// @f4 0x141a4f240  Havok/script/vm/virtualmachine/hksstruct.h:489
namespace ns_hkbInternal_hks_StructInst_getAsRegister {
namespace hkbInternal
{
    union HksValue
    {
        void* ptr;
        float number;
        int boolean;
    };

    // Value slot of the Havok Script VM: type tag (low 4 bits) + payload.
    struct HksObject
    {
        unsigned int t;
        HksValue v;
    };

    struct lua_State;

    namespace hks
    {
        class InternString;

        struct StructSlot
        {
            InternString* m_name;
            unsigned short m_protoIndex;
            unsigned char m_type;
            int m_specialSlot;
            unsigned char m_slotIndex;
            unsigned char m_slotPosIndex;
        };

        inline HksObject makeObject(unsigned int t, HksValue v)
        {
            HksObject o;
            o.t = t;
            o.v = v;
            return o;
        }

        class StructInst
        {
        public:
            HksObject getAsRegister(const StructSlot* slot) const;

            void* m_next;
            size_t m_flags;
            HksValue m_slotStorage[1];
        };

        // The slot's value as a register: its payload plus the type tag packed (one byte per slot) in the slot group's first word.
        // src: PC_PDB_2019 0x141a4f240
        HksObject StructInst::getAsRegister(const StructSlot* slot) const
        {
            const size_t pos = slot->m_slotPosIndex;
            return makeObject(reinterpret_cast<const unsigned char*>(&m_slotStorage[pos & ~size_t(7)])[pos & 7] & 0xf, m_slotStorage[pos]);
        }
    }
}
}   // namespace ns_hkbInternal_hks_StructInst_getAsRegister

// @f4 0x141a4f2b0  Havok/script/vm/virtualmachine/hksstruct.inl:143
namespace ns_hkbInternal_hks_StructInst_getByNumber {
namespace hkbInternal {

struct HksValue {
    uint64_t bits;
};

struct HksObject {
    unsigned int t;
    HksValue v;
};

namespace hks {

class HashTable {
public:
    HksObject getByNumber(float key) const;
};

class StructInst {
public:
    HksObject getByNumber(float key) const;
};

}  // namespace hks

}  // namespace hkbInternal

extern hkbInternal::HksObject hkbInternal_hks_NilValue;

// src: PC_PDB_2019 0x141a4f2b0
hkbInternal::HksObject hkbInternal::hks::StructInst::getByNumber(float key) const {
    HashTable* table = *reinterpret_cast<HashTable* const*>(reinterpret_cast<const char*>(this) + 0x28);
    if (table) {
        return table->getByNumber(key);
    }
    return hkbInternal_hks_NilValue;
}
}   // namespace ns_hkbInternal_hks_StructInst_getByNumber

// @f4 0x141a4f2f0  Havok/script/vm/virtualmachine/hksstruct.inl:70
namespace ns_hkbInternal_hks_StructInst_getByString {
namespace hkbInternal
{
namespace hks
{
class InternString;
class StructInst;
class HashTable;
}

union HksValue
{
    hks::HashTable* table;
    void* ptr;
    hks::InternString* str;
    hks::StructInst* tstruct;
    float number;
    int boolean;
};

struct HksObject
{
    unsigned int t;
    HksValue v;

    // Q14: returning through a helper local keeps the tag write/qword reload on the stack slot
    static HksObject make(unsigned int type, HksValue value)
    {
        HksObject obj;
        obj.t = type;
        obj.v = value;
        return obj;
    }
};

extern const HksObject hkbInternal_hks_NilValue;

namespace hks
{
struct ChunkHeader
{
    unsigned __int64 m_flags;
    ChunkHeader* m_next;
};

struct StructSlot
{
    InternString* m_name;
    unsigned short m_protoIndex;
    unsigned char m_type;
    unsigned char unk0B;
    unsigned int m_specialSlot;
    unsigned char m_slotIndex;
    unsigned char m_slotPosIndex;
    unsigned short unk12;
    unsigned int unk14;
};

struct StructProto
{
    unsigned __int64 m_slotsSize;
    int m_hasMeta;
    int m_hasBacking;
    int m_isForward;
    unsigned short m_protoIndex;
    unsigned short unk16;
    InternString* m_name;
    StructSlot m_slots[1];

    // Q14: taking HksObject by value produces the entry-block 16-byte SSE copy and stack reload
    const StructSlot* findSlot(HksObject key) const
    {
        for (unsigned __int64 i = 0; i < m_slotsSize; ++i)
        {
            if (m_slots[i].m_name == key.v.str)
                return &m_slots[i];
        }
        return 0;
    }
};

class HashTable
{
public:
    HksObject getByString(HksObject key) const;
};

class StructInst : public ChunkHeader
{
public:
    const StructProto* getProto() const
    {
        return static_cast<const StructProto*>(m_slotStorage[1].ptr);
    }

    HashTable* getBackTable() const
    {
        return m_slotStorage[3].table;
    }

    // Q14: 32-bit offset parameter widened in the block-mask expression matches the game's
    // register allocation (proto=r10, this=r11, key=rdi) and bit-mask addressing
    unsigned int getValueTypePosOffset(unsigned int offset) const
    {
        return reinterpret_cast<const unsigned char*>(&m_slotStorage[offset & ~7ull])[offset & 7] & 0xf;
    }

    HksObject getByString(HksObject key) const;

    HksValue m_slotStorage[2];
};

// src: PC_PDB_2019 0x141a4f2f0
HksObject StructInst::getByString(HksObject key) const
{
    const StructSlot* slot = getProto()->findSlot(key);
    if (slot)
    {
        // Q14: reading slot->m_slotPosIndex directly in both arguments preserves CSE and regalloc
        return HksObject::make(getValueTypePosOffset(slot->m_slotPosIndex), m_slotStorage[slot->m_slotPosIndex]);
    }
    if (getBackTable())
        return getBackTable()->getByString(key);
    return hkbInternal_hks_NilValue;
}
}
}
}   // namespace ns_hkbInternal_hks_StructInst_getByString

// @f4 0x141a4f3f0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.h:65
namespace ns_hkbInternal_hks_CodeGenerator_getCompiledFunction {
struct CodeGenerator;

struct CodeGenerator
{
    uint8_t pad0[0x7df0];
    void* m7df0; // +0x7df0
};


void* hkbInternal_hks_CodeGenerator_getCompiledFunction(CodeGenerator* apArg1)
{
    return apArg1->m7df0;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_getCompiledFunction

// @f4 0x141a4f400  Havok/script/vm/virtualmachine/hksinternal.h:23
namespace ns_hkbInternal_hks_getCompilerTypeName {
// src: PC_PDB_2019 0x141a4f400
//
// hks::getCompilerTypeName: the compiler keeps one name per type code in a table
// of pointers, so the name is the table entry for the code.

extern const char* const hkbInternal_hks_s_compilerTypeName_2[];

namespace hkbInternal
{
namespace hks
{
const char* getCompilerTypeName(int t);
}

const char* hks::getCompilerTypeName(int t)
{
	const char* const* pNames = hkbInternal_hks_s_compilerTypeName_2;
	return pNames[t];
}
}
}   // namespace ns_hkbInternal_hks_getCompilerTypeName

// @f4 0x141a4f410  Havok/script/vm/debugger/Breakpoint.h:197
namespace ns_hkbInternal_hks_Breakpoint_getCoroutine {
struct Breakpoint;

struct Breakpoint
{
    uint8_t pad0[0x410];
    void* m410; // +0x410
    void* getCoroutine();
};


void* Breakpoint::getCoroutine()
{
    return m410;
}
}   // namespace ns_hkbInternal_hks_Breakpoint_getCoroutine

// @f4 0x141a4f420  Havok/script/vm/virtualmachine/string/InternString.h:239
namespace ns_hkbInternal_hks_StringTable_getCount {
// src: PC_PDB_2019 0x141a4f420  unsigned int hkbInternal::hks::StringTable::getCount() const
struct StringTable
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int hkbInternal_hks_StringTable_getCount() const;
};

int StringTable::hkbInternal_hks_StringTable_getCount() const
{
    return size;
}
}   // namespace ns_hkbInternal_hks_StringTable_getCount

// @f4 0x141a4f430  Havok/script/vm/virtualmachine/kernel/CallStack.inl:220
namespace ns_hkbInternal_hks_CallStack_getCurrentFunction {
// src: REASONED 0x141a4f430
//
// No name for this address survived in the symbol data. It reads as the allocator-side helper
// that turns the element data pointer of the array at +0x50 of its argument back into the block
// header the memory manager keeps in front of that data.

// The block header the memory manager puts in front of an array's element data.
struct HksObject
{
    unsigned __int64 m_flags;      // 0x00
    unsigned __int64 m_size;       // 0x08
};

// The array whose element data the helper is given: the allocator state sits at +0x50 of it.
class lua_State
{
public:
    unsigned char m_state[0x50];   // the owner's state before the allocator
    void* m_pData;                 // 0x50
};

// The header of the block the array's element data was allocated in.
HksObject* hkbInternal_hks_CallStack_getCurrentFunction(const void* apUnused, const lua_State* s)
{
    return (HksObject*)((char*)s->m_pData - 0x10);
}
}   // namespace ns_hkbInternal_hks_CallStack_getCurrentFunction

// @f4 0x141a4f440  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:244
namespace ns_hkbInternal_hks_Preprocessor_PreprocessorStateProxy_getCurrentLine {
struct PreprocessorStateProxy;
struct Preprocessor;
struct Action;

struct PreprocessorStateProxy
{
    uint8_t pad0[0x20];
    Preprocessor* m_owner; // +0x20
};

struct Preprocessor
{
    uint8_t pad0[0x58];
    Action* m58; // +0x58
};

struct Action
{
    uint8_t pad0[0x4];
    int m4; // +0x4
};


int hkbInternal_hks_Preprocessor_PreprocessorStateProxy_getCurrentLine(PreprocessorStateProxy* apArg1)
{
    return apArg1->m_owner->m58->m4;
}
}   // namespace ns_hkbInternal_hks_Preprocessor_PreprocessorStateProxy_getCurrentLine

// @f4 0x141a4f450  Havok/script/vm/virtualmachine/kernel/CallStack.inl:231
// src: PC_PDB_2019 0x141a4f450
// The helper has no name in the development build's symbols; it returns the
// pointer stored just before the end of the array the caller holds.

struct ArrayEndHolder
{
    unsigned char m_state[0x50];    // 0x00
    void** m_end;                   // 0x50
};

extern "C" void* hkbInternal_hks_CallStack_getCurrentLuaFunction(void* owner, const ArrayEndHolder* holder)
{
    return holder->m_end[-1];
}

// @f4 0x141a4f460  Havok/script/vm/virtualmachine/kernel/CallStack.inl:242
namespace ns_hkbInternal_hks_CallStack_getCurrentNumVarArgs {
struct CallStack;
struct ActivationRecord;

struct CallStack
{
    uint8_t pad0[0x10];
    ActivationRecord* m10; // +0x10
    int getCurrentNumVarArgs();
};

struct ActivationRecord
{
    uint8_t pad0[0x12];
    short m_numVarargs; // +0x12
};


int CallStack::getCurrentNumVarArgs()
{
    return m10->m_numVarargs;
}
}   // namespace ns_hkbInternal_hks_CallStack_getCurrentNumVarArgs

// @f4 0x141a4f470  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:256
namespace ns_hkbInternal_hks_Preprocessor_PreprocessorStateProxy_getCurrentToken {
struct Preprocessor
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
};

struct PreprocessorStateProxy
{
    uint64_t unk00;
    uint64_t m_state;
    uint64_t m_lexer;
    uint64_t m_internedSourceName;
    Preprocessor* m_owner;
};

void* hkbInternal_hks_Preprocessor_PreprocessorStateProxy_getCurrentToken(PreprocessorStateProxy* self)
{
    return (uint8_t*)self->m_owner->unk58 + 0x10;
}
}   // namespace ns_hkbInternal_hks_Preprocessor_PreprocessorStateProxy_getCurrentToken

// @f4 0x141a4f480  Havok/script/vm/virtualmachine/compiler/CompilerStateInterface.h:66
namespace ns_hkbInternal_hks_SimpleCompilerState_getCurrentToken {
struct SimpleCompilerState;

struct SimpleCompilerState
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkbInternal_hks_CompilerLexer_getCurrentToken(void*);

void hkbInternal_hks_SimpleCompilerState_getCurrentToken(SimpleCompilerState* apArg1)
{
    hkbInternal_hks_CompilerLexer_getCurrentToken(apArg1->m10);
}
}   // namespace ns_hkbInternal_hks_SimpleCompilerState_getCurrentToken

// @f4 0x141a4f490  Havok/script/vm/virtualmachine/string/InternString.h:106
namespace ns_hkbInternal_hks_InternString_getData {
struct InternString {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int* getData();
};

int* InternString::getData() {
    return &unk14;
}
}   // namespace ns_hkbInternal_hks_InternString_getData

// @f4 0x141a4f4a0  Havok/script/vm/virtualmachine/UserData.h:39
namespace ns_hkbInternal_hks_UserData_getData {
// src: PC_PDB_2019 0x141a4f4a0
namespace hkbInternal {
namespace hks {
class UserData {
public:
    void * getData();
};
}
}

void * hkbInternal::hks::UserData::getData()
{
    return (const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x20);
}
}   // namespace ns_hkbInternal_hks_UserData_getData

// @f4 0x141a4f4b0  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:717
namespace ns_hkbInternal_hks_HksDynamicVector_getEndIterator_BlockState {
// hkbInternal::hks::HksDynamicVector<BlockState, 16, 2>::getEndIterator
// src: PC_PDB_2019 0x141a4f4b0

namespace hkbInternal {

struct lua_State;

namespace hks {

class CodeGenerator {
public:
    class BlockState {
    public:
        void* m_data[2];
    };
};

template <typename T, unsigned int CHUNK_SIZE, unsigned int NUM_SPARE>
class HksDynamicVector {
public:
    struct Chunk {
        T m_data[CHUNK_SIZE];
        T* m_begin;
        Chunk* m_next;
        Chunk* m_prev;
    };

    class iterator {
    public:
        iterator(HksDynamicVector* vector, Chunk* chunk, T* ptr, unsigned int index)
            : m_vector(vector), m_chunk(chunk), m_ptr(ptr), m_index(index)
        {
        }

        T* prev()
        {
            if (m_ptr == 0) {
                return m_ptr;
            }
            if (m_ptr == m_chunk->m_begin) {
                Chunk* prevChunk = m_chunk->m_prev;
                if (prevChunk) {
                    m_chunk = prevChunk;
                    m_ptr = prevChunk->m_begin + (CHUNK_SIZE - 1);
                } else {
                    m_chunk = 0;
                    m_ptr = 0;
                    return 0;
                }
            } else {
                --m_ptr;
            }
            --m_index;
            return m_ptr;
        }

        HksDynamicVector* m_vector;
        Chunk* m_chunk;
        T* m_ptr;
        unsigned int m_index;
    };

    iterator getEndIterator()
    {
        if (m_last) {
            iterator result(this, m_current, m_top, m_size);
            result.prev();
            return result;
        }
        return iterator(this, 0, 0, 0);
    }

    lua_State* m_L;
    Chunk m_inlineChunk;
    Chunk* m_first;
    Chunk* m_current;
    T* m_last;
    T* m_top;
    unsigned int m_size;
    unsigned int m_capacity;
};

typedef CodeGenerator::BlockState ElementType;
typedef HksDynamicVector<ElementType, 16, 2> VectorType;

template VectorType::iterator VectorType::getEndIterator();

}  // namespace hks
}  // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_HksDynamicVector_getEndIterator_BlockState

// @f4 0x141a4f550  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:717
namespace ns_hkbInternal_hks_HksDynamicVector_getEndIterator_ExpDescription {
// hkbInternal::hks::HksDynamicVector<ExpDescription, 4, 2>::getEndIterator
// src: PC_PDB_2019 0x141a4f550

namespace hkbInternal {

struct lua_State;

namespace hks {

class CodeGenerator {
public:
    class ExpDescription {
    public:
        void* m_data[14];
    };
};

template <typename T, unsigned int CHUNK_SIZE, unsigned int NUM_SPARE>
class HksDynamicVector {
public:
    struct Chunk {
        T m_data[CHUNK_SIZE];
        T* m_begin;
        Chunk* m_next;
        Chunk* m_prev;
    };

    class iterator {
    public:
        iterator(HksDynamicVector* vector, Chunk* chunk, T* ptr, unsigned int index)
            : m_vector(vector), m_chunk(chunk), m_ptr(ptr), m_index(index)
        {
        }

        T* prev()
        {
            if (m_ptr == 0) {
                return m_ptr;
            }
            if (m_ptr == m_chunk->m_begin) {
                Chunk* prevChunk = m_chunk->m_prev;
                if (prevChunk) {
                    m_chunk = prevChunk;
                    m_ptr = prevChunk->m_begin + (CHUNK_SIZE - 1);
                } else {
                    m_chunk = 0;
                    m_ptr = 0;
                    return 0;
                }
            } else {
                --m_ptr;
            }
            --m_index;
            return m_ptr;
        }

        HksDynamicVector* m_vector;
        Chunk* m_chunk;
        T* m_ptr;
        unsigned int m_index;
    };

    iterator getEndIterator()
    {
        if (m_last) {
            iterator result(this, m_current, m_top, m_size);
            result.prev();
            return result;
        }
        return iterator(this, 0, 0, 0);
    }

    lua_State* m_L;
    Chunk m_inlineChunk;
    Chunk* m_first;
    Chunk* m_current;
    T* m_last;
    T* m_top;
    unsigned int m_size;
    unsigned int m_capacity;
};

typedef CodeGenerator::ExpDescription ElementType;
typedef HksDynamicVector<ElementType, 4, 2> VectorType;

template VectorType::iterator VectorType::getEndIterator();

}  // namespace hks
}  // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_HksDynamicVector_getEndIterator_ExpDescription

// @f4 0x141a4f5f0  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:717
namespace ns_hkbInternal_hks_HksDynamicVector_getEndIterator_FunctionGenerationState_4 {
// hkbInternal::hks::HksDynamicVector<FunctionGenerationState, 4, 4>::getEndIterator
// src: PC_PDB_2019 0x141a4f5f0

namespace hkbInternal {

struct lua_State;

namespace hks {

class CodeGenerator {
public:
    class FunctionGenerationState {
    public:
        void* m_data[0x1e10 / 8];
    };
};

template <typename T, unsigned int CHUNK_SIZE, unsigned int NUM_SPARE>
class HksDynamicVector {
public:
    struct Chunk {
        T m_data[CHUNK_SIZE];
        T* m_begin;
        Chunk* m_next;
        Chunk* m_prev;
    };

    class iterator {
    public:
        iterator(HksDynamicVector* vector, Chunk* chunk, T* ptr, unsigned int index)
            : m_vector(vector), m_chunk(chunk), m_ptr(ptr), m_index(index)
        {
        }

        T* prev()
        {
            if (m_ptr == 0) {
                return m_ptr;
            }
            if (m_ptr == m_chunk->m_begin) {
                Chunk* prevChunk = m_chunk->m_prev;
                if (prevChunk) {
                    m_chunk = prevChunk;
                    m_ptr = prevChunk->m_begin + (CHUNK_SIZE - 1);
                } else {
                    m_chunk = 0;
                    m_ptr = 0;
                    return 0;
                }
            } else {
                --m_ptr;
            }
            --m_index;
            return m_ptr;
        }

        HksDynamicVector* m_vector;
        Chunk* m_chunk;
        T* m_ptr;
        unsigned int m_index;
    };

    iterator getEndIterator()
    {
        if (m_last) {
            iterator result(this, m_current, m_top, m_size);
            result.prev();
            return result;
        }
        return iterator(this, 0, 0, 0);
    }

    lua_State* m_L;
    Chunk m_inlineChunk;
    Chunk* m_first;
    Chunk* m_current;
    T* m_last;
    T* m_top;
    unsigned int m_size;
    unsigned int m_capacity;
};

typedef CodeGenerator::FunctionGenerationState ElementType;
typedef HksDynamicVector<ElementType, 4, 4> VectorType;

template VectorType::iterator VectorType::getEndIterator();

}  // namespace hks
}  // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_HksDynamicVector_getEndIterator_FunctionGenerationState_4

// @f4 0x141a4f690  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:717
namespace ns_hkbInternal_hks_HksDynamicVector_getEndIterator_TypeInfo {
// hkbInternal::hks::HksDynamicVector<TypeInfo, 4, 2>::getEndIterator
// src: PC_PDB_2019 0x141a4f690

namespace hkbInternal {

struct lua_State;

namespace hks {

class CodeGenerator {
public:
    class FunctionGenerationState {
    public:
        class TypeInfo {
        public:
            void* m_data[3];
        };
    };
};

template <typename T, unsigned int CHUNK_SIZE, unsigned int NUM_SPARE>
class HksDynamicVector {
public:
    struct Chunk {
        T m_data[CHUNK_SIZE];
        T* m_begin;
        Chunk* m_next;
        Chunk* m_prev;
    };

    class iterator {
    public:
        iterator(HksDynamicVector* vector, Chunk* chunk, T* ptr, unsigned int index)
            : m_vector(vector), m_chunk(chunk), m_ptr(ptr), m_index(index)
        {
        }

        T* prev()
        {
            if (m_ptr == 0) {
                return m_ptr;
            }
            if (m_ptr == m_chunk->m_begin) {
                Chunk* prevChunk = m_chunk->m_prev;
                if (prevChunk) {
                    m_chunk = prevChunk;
                    m_ptr = prevChunk->m_begin + (CHUNK_SIZE - 1);
                } else {
                    m_chunk = 0;
                    m_ptr = 0;
                    return 0;
                }
            } else {
                --m_ptr;
            }
            --m_index;
            return m_ptr;
        }

        HksDynamicVector* m_vector;
        Chunk* m_chunk;
        T* m_ptr;
        unsigned int m_index;
    };

    iterator getEndIterator()
    {
        if (m_last) {
            iterator result(this, m_current, m_top, m_size);
            result.prev();
            return result;
        }
        return iterator(this, 0, 0, 0);
    }

    lua_State* m_L;
    Chunk m_inlineChunk;
    Chunk* m_first;
    Chunk* m_current;
    T* m_last;
    T* m_top;
    unsigned int m_size;
    unsigned int m_capacity;
};

typedef CodeGenerator::FunctionGenerationState::TypeInfo ElementType;
typedef HksDynamicVector<ElementType, 4, 2> VectorType;

template VectorType::iterator VectorType::getEndIterator();

}  // namespace hks
}  // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_HksDynamicVector_getEndIterator_TypeInfo

// @f4 0x141a4f8a0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.h:896
extern uint64_t hkbInternal_hks_CodeGenerator_getTopFun(void);

int64_t hkbInternal_hks_CodeGenerator_getLHS(void)
{
  int64_t topFun;

  topFun = hkbInternal_hks_CodeGenerator_getTopFun();
  return topFun + 0x1138;
}

// @f4 0x141a4f8c0  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:249
namespace ns_hkbInternal_hks_Preprocessor_PreprocessorStateProxy_getLastLine {
struct PreprocessorStateProxy;
struct Preprocessor;
struct Action;

struct PreprocessorStateProxy
{
    uint8_t pad0[0x20];
    Preprocessor* m_owner; // +0x20
};

struct Preprocessor
{
    uint8_t pad0[0x58];
    Action* m58; // +0x58
};

struct Action
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


int hkbInternal_hks_Preprocessor_PreprocessorStateProxy_getLastLine(PreprocessorStateProxy* apArg1)
{
    return apArg1->m_owner->m58->m8;
}
}   // namespace ns_hkbInternal_hks_Preprocessor_PreprocessorStateProxy_getLastLine

// @f4 0x141a4f8d0  Havok/script/vm/virtualmachine/compiler/CompilerLexer.h:256
// src: PC_PDB_2019 0x141a4f8d0  unsigned int hkbInternal::hks::CompilerLexer::getLastLineNumber() const
struct hkbInternal_hks_CompilerLexer_getLastLineNumber
{
    uint8_t pad0[0x5c];   // 0x00
    int value;                // 0x5c
    int get() const;
};

int hkbInternal_hks_CompilerLexer_getLastLineNumber::get() const
{
    return value;
}

// @f4 0x141a4f8e0  Havok/script/vm/virtualmachine/compiler/BytecodeReader.h:165
namespace ns_hkbInternal_hks_LookaheadReader_getLastReadData {
// Stand-in for the object whose layout is not yet in the shared headers:
// the only known member is a pointer at offset 0x20.
class LookaheadReader
{
public:
    char unk00;
    char unk01;
    char unk02;
    char unk03;
    char unk04;
    char unk05;
    char unk06;
    char unk07;
    char unk08;
    char unk09;
    char unk0A;
    char unk0B;
    char unk0C;
    char unk0D;
    char unk0E;
    char unk0F;
    char unk10;
    char unk11;
    char unk12;
    char unk13;
    char unk14;
    char unk15;
    char unk16;
    char unk17;
    char unk18;
    char unk19;
    char unk1A;
    char unk1B;
    char unk1C;
    char unk1D;
    char unk1E;
    char unk1F;
    void * m_lastReadData;

    void * hkbInternal_hks_LookaheadReader_getLastReadData();
};

// hkbInternal_hks_LookaheadReader_getLastReadData: returns the pointer stored at offset 0x20 of the object.
void * LookaheadReader::hkbInternal_hks_LookaheadReader_getLastReadData()
{
    return this->m_lastReadData;
}
}   // namespace ns_hkbInternal_hks_LookaheadReader_getLastReadData

// @f4 0x141a4f8f0  Havok/script/vm/virtualmachine/compiler/BytecodeReader.h:170
// An object whose 8-byte field at offset 0x28 is read and returned.
struct Word28Holder
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
    uint64_t unk10; // 010
    uint64_t unk18; // 018
    uint64_t unk20; // 020
    uint64_t unk28; // 028
};

uint64_t hkbInternal_hks_LookaheadReader_getLastReadSize(Word28Holder* object)
{
    return object->unk28;
}

// @f4 0x141a4f900  Havok/script/vm/virtualmachine/string/InternString.h:58
namespace ns_hkbInternal_hks_InternString_getLength {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal {
namespace hks {

class InternString
{
public:
    uint64_t getLength() const;

    unsigned char unknown000[8];
    uint64_t value;
};

uint64_t InternString::getLength() const
{
    return value & 0x3fffffffffffffff;
}

}
}
}   // namespace ns_hkbInternal_hks_InternString_getLength

// @f4 0x141a4f920  Havok/script/vm/virtualmachine/kernel/CallStack.h:99
namespace ns_hkbInternal_hks_CallStack_getLevel {
int64_t hkbInternal_hks_CallStack_getLevel(int64_t *self)
{
  return (self[2] - *self) / 0x18;
}
}   // namespace ns_hkbInternal_hks_CallStack_getLevel

// @f4 0x141a4f950  Havok/script/vm/virtualmachine/compiler/CompilerStateInterface.h:71
namespace ns_hkbInternal_hks_SimpleCompilerState_getLexer {
namespace hkbInternal {

struct lua_State;

namespace hks {

class CompilerLexer;
class InternString;

// Interface base providing the vtable pointer at offset 0.
class CompilerStateInterface
{
public:
    virtual ~CompilerStateInterface();
};

class SimpleCompilerState : public CompilerStateInterface
{
public:
    virtual CompilerLexer* getLexer() const;

private:
    lua_State* m_state;              // +0x08
    CompilerLexer* m_lexer;          // +0x10
    InternString* m_internedSourceName;  // +0x18
};

// Returns the active lexer for this script compilation.
CompilerLexer* SimpleCompilerState::getLexer() const
{
    return m_lexer;
}

}  // namespace hks

}  // namespace hkbInternal

// src: PC_PDB_2019 0x141a4f950
}   // namespace ns_hkbInternal_hks_SimpleCompilerState_getLexer

// @f4 0x141a4f960  Havok/script/vm/debugger/Breakpoint.h:177
namespace ns_hkbInternal_hks_Breakpoint_getLineNumber {
namespace hkbInternal {
namespace hks {

struct lua_State;

class Breakpoint {
public:
    char m_file[512];                       // 0
    char m_expression[512];                 // 512
    Breakpoint* m_next;                     // 1024
    Breakpoint* m_nextInChain;              // 1032
    lua_State* m_coroutine;                 // 1040
    int m_targetHitCount;                   // 1048
    int m_hitCount;                         // 1052
    int m_line;                             // 1056
    int m_refCount;                         // 1060
    int m_bpState;                          // 1064
    int m_hitCountExpression;               // 1068
};

} // namespace hks
} // namespace hkbInternal

// src: PC_PDB_2019 0x141a4f960
int hkbInternal_hks_Breakpoint_getLineNumber(const hkbInternal::hks::Breakpoint* pThis)
{
    return pThis->m_line;
}
}   // namespace ns_hkbInternal_hks_Breakpoint_getLineNumber

// @f4 0x141a4f970  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.h:900
extern uint64_t hkbInternal_hks_CodeGenerator_getTopFun(void);

int64_t hkbInternal_hks_CodeGenerator_getLoopStack(void)
{
  int64_t topFun;

  topFun = hkbInternal_hks_CodeGenerator_getTopFun();
  return topFun + 0x1708;
}

// @f4 0x141a4fa40  Havok/script/vm/virtualmachine/compiler/BytecodeReader.cpp:801
namespace ns_hkbInternal_hks_getNextInstruction {
namespace hkbInternal {
struct lua_State;
struct hksInstruction { uint32_t code; };
void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);
namespace hks {
struct Method {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    unsigned m_numInstructions;    // 18
    hksInstruction* m_instructions;   // 20
};
hksInstruction* getNextInstruction(lua_State* s, const Method* method, hksInstruction* ip, int& status, size_t offset);
}}

using namespace hkbInternal;

// src: PC_PDB_2019 0x141a4fa40
hksInstruction* hks::getNextInstruction(lua_State* s, const Method* fun, hksInstruction* i, int& result, size_t count) {
    hksInstruction* next = i + count;
    if (next < fun->m_instructions + fun->m_numInstructions)
        return next;
    hksi_lua_pushlstring(s, "Malformed bytecode stream", 25);
    result = 0;
    return 0;
}
}   // namespace ns_hkbInternal_hks_getNextInstruction

// @f4 0x141a4fb90  Havok/script/vm/virtualmachine/hksstruct.h:484
namespace ns_hkbInternal_hks_StructInst_getPosOffset {
// addr: 0x141a4fb90

namespace hkbInternal
{
    typedef uint8_t hkUint8;

    union HksValue
    {
        void*  ptr;
        double number;
    };

    struct HksObject
    {
        unsigned int t;
        HksValue     v;
    };

    namespace hks
    {
        struct ChunkHeader
        {
            uint64_t m_next;
            uint64_t m_flags;
        };

        struct StructInst : public ChunkHeader
        {
            HksObject getPosOffset(unsigned int offset) const;

            HksValue m_slotStorage[1];
        };

        inline HksObject makeObject(unsigned int t, HksValue v)
        {
            HksObject o;
            o.t = t;
            o.v = v;
            return o;
        }

        // The slots are stored in groups of eight with the group's type bytes in its first slot.
        // src: reasoned from the slot layout (PC_PDB_2019 0x141a4fb90)
        HksObject StructInst::getPosOffset(unsigned int offset) const
        {
            return makeObject(reinterpret_cast<const hkUint8*>(&m_slotStorage[offset & ~size_t(7)])[offset & 7] & 0xF, m_slotStorage[offset]);
        }
    }
}
}   // namespace ns_hkbInternal_hks_StructInst_getPosOffset

// @f4 0x141a4fe50  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:229
namespace ns_hkbInternal_hks_Preprocessor_PreprocessorStateProxy_getSourceName {
void hkbInternal_hks_SimpleCompilerState_getSourceName();

void hkbInternal_hks_Preprocessor_PreprocessorStateProxy_getSourceName(void)
{
    hkbInternal_hks_SimpleCompilerState_getSourceName();
    return;
}
}   // namespace ns_hkbInternal_hks_Preprocessor_PreprocessorStateProxy_getSourceName

// @f4 0x141a4fe60  Havok/script/vm/debugger/Debugger.h:168
int64_t hkbInternal_hks_Debugger_getStackLevelLineNum(int64_t self,uint32_t level)
{
  level = level & 0x8000003f;
  if ((int)level < 0) {
    level = (level - 1 | 0xffffffc0) + 1;
  }
  return self + ((int64_t)(int)level + 8) * 4;
}

// @f4 0x141a4fe80  Havok/script/vm/virtualmachine/memory/memorychunk.h:122
namespace ns_hkbInternal_hks_ChunkList_getStart {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *hkbInternal_hks_ChunkList_getStart();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::hkbInternal_hks_ChunkList_getStart()
{
    return form;
}
}   // namespace ns_hkbInternal_hks_ChunkList_getStart

// @f4 0x141a4fe90  Havok/script/vm/virtualmachine/hksstruct.h:403
namespace ns_hkbInternal_hks_StructInst_getStart {
// src: PC_PDB_2019 0x141a4fe90
namespace hkbInternal {
namespace hks {
class StructInst {
private:
    unsigned char * getStart() const;
};
}
}

unsigned char * hkbInternal::hks::StructInst::getStart() const
{
    return reinterpret_cast<unsigned char *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x10);
}
}   // namespace ns_hkbInternal_hks_StructInst_getStart

// @f4 0x141a4fea0  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:733
namespace ns_hkbInternal_hks_HksDynamicVector_getStartIterator_Method_8 {
// addr: 0x141a4fea0
// src: hkbInternal_hks_HksDynamicVector_getStartIterator_Method_8 game code layout

struct Middle
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* leaf;
};

struct Source
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    Middle* middle;
    void* unk68;
    void* target;
};

struct Result
{
    Source* source;
    Middle* middle;
    void* leaf;
    uint32_t unk18;
};

Result* hkbInternal_hks_HksDynamicVector_getStartIterator_Method_8(Source* source, Result* result)
{
    if (source->target != 0)
    {
        result->source = source;
        Middle* middle = source->middle;
        result->middle = middle;
        result->leaf = middle->leaf;
        result->unk18 = 0;
        return result;
    }

    result->source = source;
    result->middle = 0;
    result->leaf = 0;
    result->unk18 = 0;
    return result;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_getStartIterator_Method_8

// @f4 0x141a4fee0  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:733
namespace ns_hkbInternal_hks_HksDynamicVector_getStartIterator_Action {
struct Node
{
    uint8_t unk00[0x600];
    Node* unk600;
    uint8_t unk608[0x18];
    Node* unk620;
    uint8_t unk628[8];
    void* unk630;
};

struct Result
{
    Node* unk00;
    Node* unk08;
    Node* unk10;
    uint32_t unk18;
};

Result* hkbInternal_hks_HksDynamicVector_getStartIterator_Action(Node* __restrict node, Result* result)
{
    result->unk00 = node;

    if (node->unk630 != 0)
    {
        Node* parent = node->unk620;
        result->unk08 = parent;
        result->unk10 = parent->unk600;
        result->unk18 = 0;
    }
    else
    {
        result->unk08 = 0;
        result->unk10 = 0;
        result->unk18 = 0;
    }

    return result;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_getStartIterator_Action

// @f4 0x141a4ff20  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:733
namespace ns_hkbInternal_hks_HksDynamicVector_getStartIterator_LocalInfo {
struct Inner
{
    uint8_t unk00[0x100];
    void* unk100;
};

struct Owner
{
    uint8_t unk00[0x120];
    Inner* unk120;
    uint8_t unk128[8];
    void* unk130;
};

struct Result
{
    Owner* owner;
    Inner* inner;
    void* unk10;
    uint32_t unk18;
};

Result* hkbInternal_hks_HksDynamicVector_getStartIterator_LocalInfo(Owner* owner, Result* result)
{
    if (owner->unk130 != 0)
    {
        result->owner = owner;
        Inner* inner = owner->unk120;
        result->inner = inner;
        result->unk10 = inner->unk100;
        result->unk18 = 0;
    }
    else
    {
        result->owner = owner;
        result->inner = 0;
        result->unk10 = 0;
        result->unk18 = 0;
    }

    return result;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_getStartIterator_LocalInfo

// @f4 0x141a4ff60  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:733
namespace ns_hkbInternal_hks_HksDynamicVector_getStartIterator_NamePart {
// addr: 0x141a4fea0
// src: hkbInternal_hks_HksDynamicVector_getStartIterator_NamePart game code layout

struct Middle
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* leaf;
};

struct Source
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    Middle* middle;
    void* unk68;
    void* target;
};

struct Result
{
    Source* source;
    Middle* middle;
    void* leaf;
    uint32_t unk18;
};

Result* hkbInternal_hks_HksDynamicVector_getStartIterator_NamePart(Source* source, Result* result)
{
    if (source->target != 0)
    {
        result->source = source;
        Middle* middle = source->middle;
        result->middle = middle;
        result->leaf = middle->leaf;
        result->unk18 = 0;
        return result;
    }

    result->source = source;
    result->middle = 0;
    result->leaf = 0;
    result->unk18 = 0;
    return result;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_getStartIterator_NamePart

// @f4 0x141a4ffa0  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:733
namespace ns_hkbInternal_hks_HksDynamicVector_getStartIterator_Statement {
struct Node
{
    uint8_t unk00[0x1960];
    Node* unk1960;
    uint8_t unk1968[0x18];
    Node* unk1980;
    uint8_t unk1988[8];
    void* unk1990;
};

struct Result
{
    Node* unk00;
    Node* unk08;
    Node* unk10;
    uint32_t unk18;
};

Result* hkbInternal_hks_HksDynamicVector_getStartIterator_Statement(Node* node, Result* __restrict result)
{
    result->unk00 = node;

    if (node->unk1990 != 0)
    {
        Node* parent = node->unk1980;
        result->unk08 = parent;
        result->unk10 = parent->unk1960;
        result->unk18 = 0;
    }
    else
    {
        result->unk08 = 0;
        result->unk10 = 0;
        result->unk18 = 0;
    }

    return result;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_getStartIterator_Statement

// @f4 0x141a4ffe0  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:733
namespace ns_hkbInternal_hks_HksDynamicVector_getStartIterator_BlockState {
struct Inner
{
    uint8_t unk00[0x100];
    void* unk100;
};

struct Owner
{
    uint8_t unk00[0x120];
    Inner* unk120;
    uint8_t unk128[8];
    void* unk130;
};

struct Result
{
    Owner* owner;
    Inner* inner;
    void* unk10;
    uint32_t unk18;
};

Result* hkbInternal_hks_HksDynamicVector_getStartIterator_BlockState(Owner* owner, Result* result)
{
    if (owner->unk130 != 0)
    {
        result->owner = owner;
        Inner* inner = owner->unk120;
        result->inner = inner;
        result->unk10 = inner->unk100;
        result->unk18 = 0;
    }
    else
    {
        result->owner = owner;
        result->inner = 0;
        result->unk10 = 0;
        result->unk18 = 0;
    }

    return result;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_getStartIterator_BlockState

// @f4 0x141a50020  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:733
namespace ns_hkbInternal_hks_HksDynamicVector_getStartIterator_ConstructorState {
struct Node
{
    uint8_t unk00[0x440];
    Node* unk440;
    uint8_t unk448[0x18];
    Node* unk460;
    uint8_t unk468[8];
    void* unk470;
};

struct Result
{
    Node* unk00;
    Node* unk08;
    Node* unk10;
    uint32_t unk18;
};

Result* hkbInternal_hks_HksDynamicVector_getStartIterator_ConstructorState(Node* __restrict node, Result* result)
{
    result->unk00 = node;
    if (node->unk470 != 0)
    {
        Node* parent = node->unk460;
        result->unk08 = parent;
        result->unk10 = parent->unk440;
        result->unk18 = 0;
    }
    else
    {
        result->unk08 = 0;
        result->unk10 = 0;
        result->unk18 = 0;
    }
    return result;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_getStartIterator_ConstructorState

// @f4 0x141a50060  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:733
namespace ns_hkbInternal_hks_HksDynamicVector_getStartIterator_ExpDescription_4 {
struct Node
{
    uint8_t unk00[0x1c0];
    void* unk1c0;
    uint8_t unk1c8[0x18];
    Node* unk1e0;
    uint8_t unk1e8[8];
    void* unk1f0;
};

struct Result
{
    Node* unk00;
    Node* unk08;
    void* unk10;
    uint32_t unk18;
};

Result* hkbInternal_hks_HksDynamicVector_getStartIterator_ExpDescription_4(Node* node, Result* result)
{
    if (node->unk1f0 != 0)
    {
        result->unk00 = node;
        Node* parent = node->unk1e0;
        result->unk08 = parent;
        result->unk10 = parent->unk1c0;
        result->unk18 = 0;
    }
    else
    {
        result->unk00 = node;
        result->unk08 = 0;
        result->unk10 = 0;
        result->unk18 = 0;
    }

    return result;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_getStartIterator_ExpDescription_4

// @f4 0x141a500a0  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:733
namespace ns_hkbInternal_hks_HksDynamicVector_getStartIterator_ExpDescription_8 {
struct Owner
{
    uint8_t unk00[0x380];
    void* unk380;
    uint8_t unk388[0x18];
    void* unk3a0;
    uint8_t unk3a8[8];
    void* unk3b0;
};

struct Result
{
    Owner* owner;
    void* unk08;
    void* unk10;
    uint32_t unk18;
};

Result* hkbInternal_hks_HksDynamicVector_getStartIterator_ExpDescription_8(Owner* owner, Result* result)
{
    if (owner->unk3b0 != 0)
    {
        result->owner = owner;
        void* a = owner->unk3a0;
        result->unk08 = a;
        result->unk10 = *(void**)((uint8_t*)a + 0x380);
        result->unk18 = 0;
    }
    else
    {
        result->owner = owner;
        result->unk08 = 0;
        result->unk10 = 0;
        result->unk18 = 0;
    }

    return result;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_getStartIterator_ExpDescription_8

// @f4 0x141a500e0  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:733
namespace ns_hkbInternal_hks_HksDynamicVector_getStartIterator_ExpListEntry {
struct Node
{
    uint8_t unk00[0x560];
    void* unk560;
    uint8_t unk568[0x18];
    Node* unk580;
    uint8_t unk588[8];
    void* unk590;
};

struct Result
{
    Node* unk00;
    Node* unk08;
    void* unk10;
    uint32_t unk18;
};

Result* hkbInternal_hks_HksDynamicVector_getStartIterator_ExpListEntry(Node* __restrict node, Result* result)
{
    result->unk00 = node;
    if (node->unk590 != 0)
    {
        Node* parent = node->unk580;
        result->unk08 = parent;
        result->unk10 = parent->unk560;
        result->unk18 = 0;
    }
    else
    {
        result->unk08 = 0;
        result->unk10 = 0;
        result->unk18 = 0;
    }
    return result;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_getStartIterator_ExpListEntry

// @f4 0x141a50120  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:733
namespace ns_hkbInternal_hks_HksDynamicVector_getStartIterator_FunctionGenerationState_4 {
struct Node
{
    uint8_t unk00[0x7840];
    Node* unk7840;
    uint8_t unk7848[0x18];
    Node* unk7860;
    uint8_t unk7868[8];
    Node* unk7870;
};

struct Object
{
    Node* unk00;
    Node* unk08;
    Node* unk10;
    uint32_t unk18;
};

Object* hkbInternal_hks_HksDynamicVector_getStartIterator_FunctionGenerationState_4(Node* __restrict node, Object* result)
{
    result->unk00 = node;
    if (node->unk7870 != 0)
    {
        Node* parent = node->unk7860;
        result->unk08 = parent;
        result->unk10 = parent->unk7840;
        result->unk18 = 0;
    }
    else
    {
        result->unk08 = 0;
        result->unk10 = 0;
        result->unk18 = 0;
    }
    return result;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_getStartIterator_FunctionGenerationState_4

// @f4 0x141a50160  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:733
namespace ns_hkbInternal_hks_HksDynamicVector_getStartIterator_LoopState {
struct Nested
{
    uint8_t unknown000[0x60];
    void* unknown060;
};

struct Source;

struct Result
{
    Source* source;
    Nested* unknown008;
    void* unknown010;
    uint32_t unknown018;
};

struct Source
{
    uint8_t unknown000[0x80];
    Nested* unknown080;
    uint8_t unknown088[8];
    void* unknown090;
    Result hkbInternal_hks_HksDynamicVector_getStartIterator_LoopState();
};

Result Source::hkbInternal_hks_HksDynamicVector_getStartIterator_LoopState()
{
    Result result;
    result.source = this;
    if (unknown090 != 0)
    {
        result.unknown008 = unknown080;
        result.unknown010 = result.unknown008->unknown060;
        result.unknown018 = 0;
    }
    else
    {
        result.unknown008 = 0;
        result.unknown010 = 0;
        result.unknown018 = 0;
    }
    return result;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_getStartIterator_LoopState

// @f4 0x141a501a0  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:733
namespace ns_hkbInternal_hks_HksDynamicVector_getStartIterator_FunctionGenerationState_TypeInfo {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class CodeGenerator
        {
        public:
            class FunctionGenerationState
            {
            public:
                class TypeInfo
                {
                public:
                    uint32_t unk00;
                    uint32_t unk04;
                };
            };
        };

        template <class T, int N, int G>
        class HksDynamicVector
        {
        public:
            class Node
            {
            public:
                uint8_t storage[0x60];
                T* m_data;
                Node* m_next;
                uint32_t m_count;
                uint32_t m_capacity;
            };

            class iterator
            {
            public:
                iterator(HksDynamicVector* container, Node* node, T* pos, uint32_t index)
                    : m_container(container), m_iterNode(node), m_iterPos(pos), m_index(index)
                {
                }

                HksDynamicVector* m_container;
                Node* m_iterNode;
                T* m_iterPos;
                uint32_t m_index;
            };

            iterator getStartIterator();

            lua_State* m_state;
            Node m_stackNode;
            Node* m_firstNode;
            Node* m_currentNode;
            T* m_bufferCurrentPlace;
            T* m_bufferNextPlace;
            uint32_t m_size;
            uint32_t m_storageSize;
        };

        // src: PC_PDB_2019 0x141a501a0
        template <>
        HksDynamicVector<CodeGenerator::FunctionGenerationState::TypeInfo, 4, 2>::iterator
        HksDynamicVector<CodeGenerator::FunctionGenerationState::TypeInfo, 4, 2>::getStartIterator()
        {
            if (m_bufferCurrentPlace != 0)
                return iterator(this, m_firstNode, m_firstNode->m_data, 0);
            return iterator(this, 0, 0, 0);
        }
    }
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_getStartIterator_FunctionGenerationState_TypeInfo

// @f4 0x141a501e0  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:733
namespace ns_hkbInternal_hks_HksDynamicVector_getStartIterator_TypeInfo_16 {
struct Owner
{
    uint8_t unk00[0x180];
    void* unk180;
    uint8_t unk188[0x18];
    void* unk1a0;
    uint8_t unk1a8[8];
    void* unk1b0;
};

struct Result
{
    Owner* owner;
    void* unk08;
    void* unk10;
    uint32_t unk18;
};

Result* hkbInternal_hks_HksDynamicVector_getStartIterator_TypeInfo(Owner* __restrict owner, Result* result)
{
    result->owner = owner;

    if (owner->unk1b0 != 0)
    {
        void* inner = owner->unk1a0;
        result->unk08 = inner;
        result->unk10 = *(void**)((uint8_t*)inner + 0x180);
        result->unk18 = 0;
    }
    else
    {
        result->unk08 = 0;
        result->unk10 = 0;
        result->unk18 = 0;
    }

    return result;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_getStartIterator_TypeInfo_16

// @f4 0x141a50220  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:733
namespace ns_hkbInternal_hks_HksDynamicVector_getStartIterator_UpvalueDescription {
struct Node
{
    uint8_t unk00[0x80];
    void* unk80;
};

struct Owner
{
    uint8_t unk00[0xa0];
    Node* unkA0;
    uint8_t unkA8[8];
    void* unkB0;
};

struct Result
{
    Owner* owner;
    Node* node;
    void* unk10;
    uint32_t unk18;
};

Result* hkbInternal_hks_HksDynamicVector_getStartIterator_UpvalueDescription(Owner* __restrict owner, Result* result)
{
    result->owner = owner;

    if (owner->unkB0 != 0)
    {
        Node* node = owner->unkA0;
        result->node = node;
        result->unk10 = node->unk80;
        result->unk18 = 0;
    }
    else
    {
        result->node = 0;
        result->unk10 = 0;
        result->unk18 = 0;
    }

    return result;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_getStartIterator_UpvalueDescription

// @f4 0x141a50260  Havok/script/vm/virtualmachine/memory/memorychunk.h:127
// src: PC_PDB_2019 0x141a50260  hkbInternal::hks::ChunkHeader* hkbInternal::hks::ChunkList::getStartPrev()
struct hkbInternal_hks_ChunkList_getStartPrev
{
    hkbInternal_hks_ChunkList_getStartPrev();
};

hkbInternal_hks_ChunkList_getStartPrev::hkbInternal_hks_ChunkList_getStartPrev()
{
}

// @f4 0x141a50270  Havok/script/vm/virtualmachine/compiler/CompilerLexer.h:144
namespace ns_hkbInternal_hks_CompilerToken_getStr {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *hkbInternal_hks_CompilerToken_getStr();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::hkbInternal_hks_CompilerToken_getStr()
{
    return form;
}
}   // namespace ns_hkbInternal_hks_CompilerToken_getStr

// @f4 0x141a50280  Havok/script/vm/virtualmachine/string/StaticString.h:82
uint64_t hkbInternal_hks_StaticStringCache_getStringObject(uint64_t base, int32_t index)
{
    return (uint64_t)(int64_t)index * 16 + base;
}

// @f4 0x141a50290  Havok/script/vm/virtualmachine/hksextendedapi.h:164
namespace ns_hkbInternal_HksCompilerSettings_getStrip {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *hkbInternal_HksCompilerSettings_getStrip();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::hkbInternal_HksCompilerSettings_getStrip()
{
    return form;
}
}   // namespace ns_hkbInternal_HksCompilerSettings_getStrip

// @f4 0x141a502a0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.h:526
namespace ns_hkbInternal_hks_CodeGenerator_ExpDescription_getStructIndex {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
    void* m20; // +0x20
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object2* hkbInternal_hks_CodeGenerator_ExpDescription_getStructIndex(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m18;
    apArg2->m8 = apArg1->m20;
    return apArg2;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_ExpDescription_getStructIndex

// @f4 0x141a502c0  Havok/script/vm/virtualmachine/Metatable.h:368
namespace ns_hkbInternal_hks_getTableWeakness {
namespace hkbInternal {

struct lua_State {
    uint8_t reserved[0x68];
};

struct HksObject {
    union {
        __m128 m_bits;
        struct {
            uint32_t m_type;
            uint32_t m_pad;
            uint64_t m_value;
        } m_fields;
    };
};

struct HksString {
    uint64_t reserved0;
    uint64_t m_size;
    uint32_t reserved16;
    char m_data[1];
};

namespace hks {

struct Metatable {};

enum Metamethod : int {
    METAMETHOD_MODE = 0
};

struct HashTable {
    uint8_t reserved[0x10];
    Metatable* m_meta;
};

HksObject HKS_METATABLE_GET(lua_State const*, Metatable*, Metamethod);

static inline uint32_t objectType(HksObject o) {
    return static_cast<uint32_t>(_mm_cvtsi128_si32(_mm_castps_si128(
        _mm_loadu_ps(reinterpret_cast<const float*>(&o.m_bits)))));
}

static inline uint64_t objectValue(HksObject o) {
    return o.m_fields.m_value;
}

static inline __m128i objectBits(const HksObject& o) {
    return _mm_castps_si128(_mm_loadu_ps(reinterpret_cast<const float*>(&o.m_bits)));
}

} // namespace hks
} // namespace hkbInternal

int hkbInternal_hks_getTableWeakness(hkbInternal::lua_State* s, hkbInternal::hks::HashTable const* table)
{
    int result = 0;
    hkbInternal::hks::Metatable* meta = table->m_meta;
    if (meta) {
        const hkbInternal::HksObject value =
            hkbInternal::hks::HKS_METATABLE_GET(s, meta, hkbInternal::hks::METAMETHOD_MODE);
        if ((hkbInternal::hks::objectType(value) & 0xf) == 4) {
            const __m128i valueWord = hkbInternal::hks::objectBits(value);
            const uint64_t bits = static_cast<uint64_t>(
                _mm_cvtsi128_si64(_mm_srli_si128(valueWord, 8)));
            const hkbInternal::HksString* str = reinterpret_cast<const hkbInternal::HksString*>(bits);
            const uint64_t length = str->m_size & 0x3fffffffffffffffULL;
            const char* p = str->m_data;
            if (length > 0) {
                uint64_t count = length;
                do {
                    const char c = *p;
                    if (c == 'k') result |= 2;
                    else if (c == 'v') result |= 1;
                    ++p;
                } while (--count != 0);
            }
        }
    }
    return result;
}
}   // namespace ns_hkbInternal_hks_getTableWeakness

// @f4 0x141a50470  Havok/script/vm/virtualmachine/hksstruct.inl:49
namespace ns_hkbInternal_hks_StructInst_getValue {
namespace hkbInternal {

union HksValue {
    void* ptr;
    unsigned __int64 ui64;
    unsigned char bytes[8];
};

struct HksObject {
    unsigned int t;
    HksValue v;
};

namespace hks {

class InternString;

struct ChunkHeader {
    char pad0[16];
};

class HashTable : public ChunkHeader {
public:
    HksObject getValue(const HksObject* key) const;
};

struct StructSlot {
    InternString* m_name;
    unsigned short m_protoIndex;
    unsigned char m_type;
    unsigned char pad0b[5];
    unsigned char m_slotIndex;
    unsigned char m_position;
    unsigned char pad12[6];
};

struct StructProto {
    unsigned __int64 m_numSlots;
    unsigned __int64 m_unknown08;
    unsigned int m_unknown10;
    unsigned short m_unknown14;
    InternString* m_name;
    StructSlot m_slots[1];

    const StructSlot* findSlot(InternString* name) const {
        for (unsigned __int64 i = 0; i < m_numSlots; ++i) {
            if (m_slots[i].m_name == name) {
                return &m_slots[i];
            }
        }
        return 0;
    }
};

class StructInst : public ChunkHeader {
public:
    HksValue m_slotStorage[2];

    const StructProto* getProto() const {
        return (const StructProto*)m_slotStorage[1].ptr;
    }

    const HashTable* getBacking() const {
        return (const HashTable*)m_slotStorage[3].ptr;
    }

    static HksObject makeObj(unsigned int t, HksValue v) {
        HksObject o;
        o.t = t;
        o.v = v;
        return o;
    }

    HksObject getPosOffset(unsigned char pos) const {
        return makeObj(m_slotStorage[(int)(pos & ~7)].bytes[pos & 7] & 0xf, m_slotStorage[pos]);
    }

    HksObject getAsRegister(const StructSlot* slot) const {
        return getPosOffset(slot->m_position);
    }

    HksObject getValue(const HksObject* key) const;
};

} // namespace hks
} // namespace hkbInternal

extern "C" hkbInternal::HksObject hkbInternal_hks_NilValue;

namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 0x141a50470
HksObject StructInst::getValue(const HksObject* key) const
{
    if ((key->t & 0xf) == 4) {
        const StructSlot* slot = getProto()->findSlot((InternString*)key->v.ptr);
        if (slot) {
            return getAsRegister(slot);
        }
    }
    const HashTable* backing = getBacking();
    if (backing) {
        return backing->getValue(key);
    }
    return hkbInternal_hks_NilValue;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_StructInst_getValue

// @f4 0x141a50710  Havok/script/vm/virtualmachine/Metatable.h:53
namespace ns_hkbInternal_hks_getmetatable {
namespace hkbInternal {

namespace hks {
struct Metatable;
struct HashTable;
struct UserData;
struct StructInstance;
struct HksGlobal;

struct ChunkHeader {
    void* m_next;
    unsigned __int64 m_flags;
};
}

union HksValue {
    hks::HashTable* table;
    hks::UserData* userData;
    hks::StructInstance* structInst;
    hks::Metatable* metatable;
    uintptr_t raw;
};

struct HksObject {
    unsigned int t;
    HksValue v;
};

struct lua_State : hks::ChunkHeader {
    hks::HksGlobal* m_global;
};

namespace hks {

struct Metatable {
};

struct HashTable {
    void* m_next;
    unsigned __int64 m_flags;
    Metatable* m_metatable;

    HksObject getByString(HksObject key) const;
};

struct UserData {
    void* m_next;
    unsigned __int64 m_flags;
    void* m_env;
    Metatable* m_metatable;
};

struct StructInstance {
    void* m_next;
    unsigned __int64 m_flags;
    void* m_env;
    void* m_prototype;
    Metatable* m_metatable;
};

struct StaticStringCache {
    HksObject m_objects[43];

    HksObject getTypeName(int type) const
    {
        return m_objects[static_cast<__int64>(type) + 27];
    }
};

struct HksMemoryManager {
    void* m_allocator;
    void* m_allocatorUserData;
    unsigned __int64 m_chunkHeaderSize;
    unsigned __int64 m_allocatedBytes;
    unsigned __int64 m_peakBytes;
    unsigned __int64 m_thresholdBytes;
    void* m_freeListHead;
    void* m_freeListTail;
    void* m_chunkListHead;
    void* m_chunkListTail;
    void* m_pageListHead;
    void* m_pageListTail;
    unsigned __int64 m_pageCount;
    unsigned __int64 m_chunkCount;
    unsigned __int64 m_heapLimit;
    unsigned __int64 m_gcStepMultiplier;
    void* m_allocCallback;
    void* m_freeCallback;
    void* m_errorCallback;
    void* m_panicCallback;
};

struct HksGarbageCollector {
    void* m_grayList;
    void* m_grayAgainList;
    void* m_weakList;
    void* m_allObjects;
    void* m_sweepPos;
    void* m_finalizerList;
    unsigned __int64 m_state;
    unsigned __int64 m_pause;
    unsigned __int64 m_stepSize;
    unsigned __int64 m_debt;
    unsigned __int64 m_estimate;
    unsigned __int64 m_totalBytes;
    unsigned __int64 m_markedBytes;
    unsigned __int64 m_threshold;
    void* m_gcCallback;
    void* m_gcUserData;
    void* m_ephemeronList;
    void* m_toBeClosedList;
    void* m_fixedObjects;
    void* m_oldObjects;
    void* m_survivalList;
    void* m_rootList;
    void* m_tempList;
    void* m_markStack;
};

struct HksStringTable {
    void* m_buckets;
    unsigned __int64 m_bucketCount;
    unsigned __int64 m_entryCount;
    unsigned __int64 m_mask;
    void* m_poolHead;
    void* m_poolTail;
    unsigned __int64 m_poolSize;
    unsigned __int64 m_seed;
    void* m_internHead;
    void* m_internTail;
    unsigned __int64 m_internCount;
    unsigned __int64 m_reserved0;
    void* m_pinnedStrings;
};

struct HksGlobal {
    HksMemoryManager m_memory;
    HksGarbageCollector m_gc;
    HksStringTable m_stringTable;
    void* m_rootState;
    HashTable* m_typeMetatables;
    HksObject m_registry;
    HksObject m_globals;
    HksObject m_defaultEnv;
    StaticStringCache m_staticStrings;
};

static inline int getType(HksObject obj)
{
    return static_cast<int>(obj.t & 0xF);
}

static inline HashTable* getTable(HksObject obj)
{
    return obj.v.table;
}

static inline UserData* getUserData(HksObject obj)
{
    return obj.v.userData;
}

static inline StructInstance* getStruct(HksObject obj)
{
    return obj.v.structInst;
}

// src: PC_PDB_2019 0x141a50710
Metatable* getmetatable(lua_State* s, HksObject const* object)
{
    int type = getType(*object);
    switch (type)
    {
    case 5:
        return getTable(*object)->m_metatable;
    case 7:
        return getUserData(*object)->m_metatable;
    case 12:
        return getStruct(*object)->m_metatable;
    default:
    {
        HksObject mt;
        mt = s->m_global->m_typeMetatables->getByString(
            s->m_global->m_staticStrings.getTypeName(type));
        int mtType = static_cast<int>(mt.t & 0xF);
        if (mtType == 0)
            return 0;
        if (mtType == 12)
            return reinterpret_cast<Metatable*>(mt.v.raw | 1);
        return mt.v.metatable;
    }
    }
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_getmetatable

// @f4 0x141a507d0  Havok/script/vm/virtualmachine/Metatable.h:30
namespace ns_hkbInternal_hks_getmetatable_register {
namespace hkbInternal {

namespace hks {
struct Metatable;
struct HashTable;
struct UserData;
struct StructInstance;
struct HksGlobal;

struct ChunkHeader {
    void* m_next;
    unsigned __int64 m_flags;
};
}

union HksValue {
    hks::HashTable* table;
    hks::UserData* userData;
    hks::StructInstance* structInst;
    hks::Metatable* metatable;
    uintptr_t raw;
};

struct HksObject {
    unsigned int t;
    HksValue v;
};

struct lua_State : hks::ChunkHeader {
    hks::HksGlobal* m_global;
};

namespace hks {

struct Metatable {
};

struct HashTable {
    void* m_next;
    unsigned __int64 m_flags;
    Metatable* m_metatable;

    HksObject getByString(HksObject key) const;
};

struct UserData {
    void* m_next;
    unsigned __int64 m_flags;
    void* m_env;
    Metatable* m_metatable;
};

struct StructInstance {
    void* m_next;
    unsigned __int64 m_flags;
    void* m_env;
    void* m_prototype;
    Metatable* m_metatable;
};

struct StaticStringCache {
    HksObject m_objects[43];

    HksObject getTypeName(int type) const
    {
        return m_objects[static_cast<__int64>(type) + 27];
    }
};

struct HksMemoryManager {
    void* m_allocator;
    void* m_allocatorUserData;
    unsigned __int64 m_chunkHeaderSize;
    unsigned __int64 m_allocatedBytes;
    unsigned __int64 m_peakBytes;
    unsigned __int64 m_thresholdBytes;
    void* m_freeListHead;
    void* m_freeListTail;
    void* m_chunkListHead;
    void* m_chunkListTail;
    void* m_pageListHead;
    void* m_pageListTail;
    unsigned __int64 m_pageCount;
    unsigned __int64 m_chunkCount;
    unsigned __int64 m_heapLimit;
    unsigned __int64 m_gcStepMultiplier;
    void* m_allocCallback;
    void* m_freeCallback;
    void* m_errorCallback;
    void* m_panicCallback;
};

struct HksGarbageCollector {
    void* m_grayList;
    void* m_grayAgainList;
    void* m_weakList;
    void* m_allObjects;
    void* m_sweepPos;
    void* m_finalizerList;
    unsigned __int64 m_state;
    unsigned __int64 m_pause;
    unsigned __int64 m_stepSize;
    unsigned __int64 m_debt;
    unsigned __int64 m_estimate;
    unsigned __int64 m_totalBytes;
    unsigned __int64 m_markedBytes;
    unsigned __int64 m_threshold;
    void* m_gcCallback;
    void* m_gcUserData;
    void* m_ephemeronList;
    void* m_toBeClosedList;
    void* m_fixedObjects;
    void* m_oldObjects;
    void* m_survivalList;
    void* m_rootList;
    void* m_tempList;
    void* m_markStack;
};

struct HksStringTable {
    void* m_buckets;
    unsigned __int64 m_bucketCount;
    unsigned __int64 m_entryCount;
    unsigned __int64 m_mask;
    void* m_poolHead;
    void* m_poolTail;
    unsigned __int64 m_poolSize;
    unsigned __int64 m_seed;
    void* m_internHead;
    void* m_internTail;
    unsigned __int64 m_internCount;
    unsigned __int64 m_reserved0;
    void* m_pinnedStrings;
};

struct HksGlobal {
    HksMemoryManager m_memory;
    HksGarbageCollector m_gc;
    HksStringTable m_stringTable;
    void* m_rootState;
    HashTable* m_typeMetatables;
    HksObject m_registry;
    HksObject m_globals;
    HksObject m_defaultEnv;
    StaticStringCache m_staticStrings;
};

static inline int getType(HksObject obj)
{
    return static_cast<int>(obj.t & 0xF);
}

static inline HashTable* getTable(HksObject obj)
{
    return obj.v.table;
}

static inline UserData* getUserData(HksObject obj)
{
    return obj.v.userData;
}

static inline StructInstance* getStruct(HksObject obj)
{
    return obj.v.structInst;
}

// src: PC_PDB_2019 0x141a507d0
Metatable* getmetatable_register(lua_State* s, HksObject object)
{
    int type = getType(object);
    switch (type)
    {
    case 5:
        return getTable(object)->m_metatable;
    case 7:
        return getUserData(object)->m_metatable;
    case 12:
        return getStruct(object)->m_metatable;
    default:
    {
        HksObject mt;
        mt = s->m_global->m_typeMetatables->getByString(
            s->m_global->m_staticStrings.getTypeName(type));
        int mtType = static_cast<int>(mt.t & 0xF);
        if (mtType == 0)
            return 0;
        if (mtType == 12)
            return reinterpret_cast<Metatable*>(mt.v.raw | 1);
        return mt.v.metatable;
    }
    }
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_getmetatable_register

// @f4 0x141a50890  Havok/script/vm/virtualmachine/Metatable.h:144
namespace ns_hkbInternal_hks_gettable_event {
namespace hkbInternal {

struct hksInstruction;
struct lua_State;

namespace hks {
struct HashTable;
struct StructInst;
struct UserData;
struct Metatable;
}

struct HksObject {
    uint32_t t;
    uint32_t unk04;
    union {
        hks::HashTable* table;
        hks::StructInst* structInst;
        hks::UserData* userData;
        hks::Metatable* metatable;
        uint64_t raw;
    } v;
};

namespace hks {

enum Metamethod {
    MM_INDEX = 1
};

struct HashTable {
    uint8_t unk00[0x10];
    Metatable* metatable;

    HksObject getValue(const HksObject* key) const;
    HksObject getByNumber(float key) const;
    HksObject getByString(HksObject key) const;
};

struct UserData {
    uint8_t unk00[0x18];
    Metatable* metatable;
};

struct StructInst {
    uint8_t unk00[0x20];
    Metatable* metatable;
    HashTable* extraTable;

    HksObject getValue(const HksObject* key) const;
    HksObject getByString(HksObject key) const;
};

HksObject HKS_METATABLE_GET(const lua_State* s, Metatable* mt, Metamethod mm);
HksObject gettable_event_outofline_table(lua_State* s, HksObject t, const HksObject* k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_outofline_struct(lua_State* s, HksObject t, const HksObject* k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_outofline_other(lua_State* s, HksObject t, const HksObject* k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_outofline_tail(lua_State* s, HksObject t, const HksObject* k, const hksInstruction* pc, const HksObject* mm, uint32_t meta);

HksObject gettable_event_number_outofline_table(lua_State* s, HksObject t, float k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_number_outofline_struct(lua_State* s, HksObject t, float k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_number_outofline_other(lua_State* s, HksObject t, float k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_number_outofline_tail(lua_State* s, HksObject t, float k, const hksInstruction* pc, const HksObject* mm, uint32_t meta);

HksObject gettable_event_string_outofline_table(lua_State* s, HksObject t, HksObject k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_string_outofline_struct(lua_State* s, HksObject t, HksObject k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_string_outofline_other(lua_State* s, HksObject t, HksObject k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_string_outofline_tail(lua_State* s, HksObject t, HksObject k, const hksInstruction* pc, const HksObject* mm, uint32_t meta);

}  // namespace hks

struct GlobalState {
    uint8_t unk00[0x1d0];
    hks::HashTable* typeMetatables;
    uint8_t unk1d8[0x1e0];
    HksObject typeNames[16];
};

struct lua_State {
    uint8_t unk00[0x10];
    GlobalState* global;
};

}  // namespace hkbInternal

static __forceinline uint32_t getType(hkbInternal::HksObject o) { return o.t & 0xfU; }
static __forceinline hkbInternal::hks::HashTable* asTable(hkbInternal::HksObject o) { return o.v.table; }
static __forceinline hkbInternal::hks::StructInst* asStruct(hkbInternal::HksObject o) { return o.v.structInst; }
static __forceinline hkbInternal::hks::UserData* asUserData(hkbInternal::HksObject o) { return o.v.userData; }

// src: PC_PDB_2019 0x141a50890
hkbInternal::HksObject gettable_event(
    hkbInternal::lua_State* s,
    hkbInternal::HksObject table,
    const hkbInternal::HksObject* key,
    const hkbInternal::hksInstruction* PC,
    uint32_t counter) {
    if (getType(table) == 5U) {
        {
            hkbInternal::HksObject v = asTable(table)->getValue(key);
            if ((v.t & 0xfU) != 0U) {
                return v;
            }
        }
        return hkbInternal::hks::gettable_event_outofline_table(s, table, key, PC, counter);
    }
    if (getType(table) == 12U) {
        {
            hkbInternal::HksObject v = asStruct(table)->getValue(key);
            if ((v.t & 0xfU) != 0U) {
                return v;
            }
        }
        return hkbInternal::hks::gettable_event_outofline_struct(s, table, key, PC, counter);
    }
    return hkbInternal::hks::gettable_event_outofline_other(s, table, key, PC, counter);
}
}   // namespace ns_hkbInternal_hks_gettable_event

// @f4 0x141a509d0  Havok/script/vm/virtualmachine/Metatable.h:229
namespace ns_hkbInternal_hks_gettable_event_number {
namespace hkbInternal {

struct hksInstruction;
struct lua_State;

namespace hks {
struct HashTable;
struct StructInst;
}

struct HksObject {
    uint32_t t;
    uint32_t unk04;
    union {
        hks::HashTable* table;
        hks::StructInst* structInst;
        uint64_t raw;
    } v;
};

}  // namespace hkbInternal

extern "C" extern hkbInternal::HksObject hkbInternal_hks_NilValue;

namespace hkbInternal {
namespace hks {

struct HashTable {
    HksObject getByNumber(float key) const;
};

struct StructInst {
    uint8_t unk00[0x28];
    HashTable* extraTable;

    __forceinline HksObject getByNumber(float key) const {
        if (extraTable) {
            return extraTable->getByNumber(key);
        }
        return hkbInternal_hks_NilValue;
    }
};

HksObject gettable_event_number_outofline_table(lua_State* s, HksObject t, float k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_number_outofline_struct(lua_State* s, HksObject t, float k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_number_outofline_other(lua_State* s, HksObject t, float k, const hksInstruction* pc, uint32_t meta);

}  // namespace hks
}  // namespace hkbInternal

static __forceinline uint32_t getType(hkbInternal::HksObject o) { return o.t & 0xfU; }
static __forceinline hkbInternal::hks::HashTable* asTable(hkbInternal::HksObject o) { return o.v.table; }
static __forceinline hkbInternal::hks::StructInst* asStruct(hkbInternal::HksObject o) { return o.v.structInst; }

// src: PC_PDB_2019 0x141a509d0
hkbInternal::HksObject gettable_event_number(
    hkbInternal::lua_State* s,
    hkbInternal::HksObject table,
    float key,
    const hkbInternal::hksInstruction* PC,
    uint32_t counter) {
    if (getType(table) == 5U) {
        {
            hkbInternal::HksObject v = asTable(table)->getByNumber(key);
            if ((v.t & 0xfU) != 0U) {
                return v;
            }
        }
        return hkbInternal::hks::gettable_event_number_outofline_table(s, table, key, PC, counter);
    }
    if (getType(table) == 12U) {
        {
            hkbInternal::HksObject v = asStruct(table)->getByNumber(key);
            if ((v.t & 0xfU) != 0U) {
                return v;
            }
        }
        return hkbInternal::hks::gettable_event_number_outofline_struct(s, table, key, PC, counter);
    }
    return hkbInternal::hks::gettable_event_number_outofline_other(s, table, key, PC, counter);
}
}   // namespace ns_hkbInternal_hks_gettable_event_number

// @f4 0x141a50b40  Havok/script/vm/virtualmachine/Metatable.h:186
namespace ns_hkbInternal_hks_gettable_event_string {
namespace hkbInternal {

struct hksInstruction;
struct lua_State;

namespace hks {
struct HashTable;
struct StructInst;
struct UserData;
struct Metatable;
}

struct HksObject {
    uint32_t t;
    uint32_t unk04;
    union {
        hks::HashTable* table;
        hks::StructInst* structInst;
        hks::UserData* userData;
        hks::Metatable* metatable;
        uint64_t raw;
    } v;
};

namespace hks {

enum Metamethod {
    MM_INDEX = 1
};

struct HashTable {
    uint8_t unk00[0x10];
    Metatable* metatable;

    HksObject getValue(const HksObject* key) const;
    HksObject getByNumber(float key) const;
    HksObject getByString(HksObject key) const;
};

struct UserData {
    uint8_t unk00[0x18];
    Metatable* metatable;
};

struct StructInst {
    uint8_t unk00[0x20];
    Metatable* metatable;
    HashTable* extraTable;

    HksObject getValue(const HksObject* key) const;
    HksObject getByString(HksObject key) const;
};

HksObject HKS_METATABLE_GET(const lua_State* s, Metatable* mt, Metamethod mm);
HksObject gettable_event_outofline_table(lua_State* s, HksObject t, const HksObject* k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_outofline_struct(lua_State* s, HksObject t, const HksObject* k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_outofline_other(lua_State* s, HksObject t, const HksObject* k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_outofline_tail(lua_State* s, HksObject t, const HksObject* k, const hksInstruction* pc, const HksObject* mm, uint32_t meta);

HksObject gettable_event_number_outofline_table(lua_State* s, HksObject t, float k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_number_outofline_struct(lua_State* s, HksObject t, float k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_number_outofline_other(lua_State* s, HksObject t, float k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_number_outofline_tail(lua_State* s, HksObject t, float k, const hksInstruction* pc, const HksObject* mm, uint32_t meta);

HksObject gettable_event_string_outofline_table(lua_State* s, HksObject t, HksObject k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_string_outofline_struct(lua_State* s, HksObject t, HksObject k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_string_outofline_other(lua_State* s, HksObject t, HksObject k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_string_outofline_tail(lua_State* s, HksObject t, HksObject k, const hksInstruction* pc, const HksObject* mm, uint32_t meta);

}  // namespace hks

struct GlobalState {
    uint8_t unk00[0x1d0];
    hks::HashTable* typeMetatables;
    uint8_t unk1d8[0x1e0];
    HksObject typeNames[16];
};

struct lua_State {
    uint8_t unk00[0x10];
    GlobalState* global;
};

}  // namespace hkbInternal

static __forceinline uint32_t getType(hkbInternal::HksObject o) { return o.t & 0xfU; }
static __forceinline hkbInternal::hks::HashTable* asTable(hkbInternal::HksObject o) { return o.v.table; }
static __forceinline hkbInternal::hks::StructInst* asStruct(hkbInternal::HksObject o) { return o.v.structInst; }
static __forceinline hkbInternal::hks::UserData* asUserData(hkbInternal::HksObject o) { return o.v.userData; }

// src: PC_PDB_2019 0x141a50b40
hkbInternal::HksObject gettable_event_string(
    hkbInternal::lua_State* s,
    hkbInternal::HksObject table,
    hkbInternal::HksObject key,
    const hkbInternal::hksInstruction* PC,
    uint32_t counter) {
    if (getType(table) == 5U) {
        {
            hkbInternal::HksObject v = asTable(table)->getByString(key);
            if ((v.t & 0xfU) != 0U) {
                return v;
            }
        }
        return hkbInternal::hks::gettable_event_string_outofline_table(s, table, key, PC, counter);
    }
    if (getType(table) == 12U) {
        {
            hkbInternal::HksObject v = asStruct(table)->getByString(key);
            if ((v.t & 0xfU) != 0U) {
                return v;
            }
        }
        return hkbInternal::hks::gettable_event_string_outofline_struct(s, table, key, PC, counter);
    }
    return hkbInternal::hks::gettable_event_string_outofline_other(s, table, key, PC, counter);
}
}   // namespace ns_hkbInternal_hks_gettable_event_string

// @f4 0x141a50d70  Havok/script/vm/debugger/Breakpoint.h:120
namespace ns_hkbInternal_hks_Breakpoint_hitCountMatch {
namespace hkbInternal { namespace hks {
class Breakpoint {
public:
    enum HitCondition { HIT_LESS = -1, HIT_EQUAL = 0, HIT_GREATER = 1, HIT_ALWAYS = 2 };
    int hitCountMatch();
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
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
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    int m_hitCountTarget;   // 418
    int m_hitCount;         // 41c
    uint64_t unk420;
    uint32_t unk428;
    int m_hitCondition;     // 42c
};
}}

// src: PC_PDB_2019 0x141a50d70
int hkbInternal::hks::Breakpoint::hitCountMatch() {
    switch (m_hitCondition) {
    case HIT_LESS:
        return m_hitCount < m_hitCountTarget;
    case HIT_EQUAL:
        return m_hitCount == m_hitCountTarget;
    case HIT_GREATER:
        return m_hitCount > m_hitCountTarget;
    case HIT_ALWAYS:
        return 1;
    }
    return 0;
}
}   // namespace ns_hkbInternal_hks_Breakpoint_hitCountMatch

// @f4 0x141a50dd0  Havok/script/vm/platform/memory/Memory.cpp:18
extern void (*imp_aligned_malloc)(void);

void hkbInternal_hksAlloc(void)
{
    imp_aligned_malloc();
    return;
}

// @f4 0x141a50de0  Havok/script/vm/platform/memory/Memory.cpp:23
namespace ns_hkbInternal_hksFree {
extern void (*imp_aligned_free)(void);

void hkbInternal_hksFree(void)
{
    imp_aligned_free();
    return;
}
}   // namespace ns_hkbInternal_hksFree

// @f4 0x141a50df0  Havok/script/vm/virtualmachine/lua_impl_struct.inl:390
void hkbInternal_hksi_hks_createstruct();

void hkbInternal_hks_createstruct(void)
{
    hkbInternal_hksi_hks_createstruct();
    return;
}

// @f4 0x141a50e00  Havok/script/vm/platform/timers/hkstimerswin.inl:31
namespace ns_hkbInternal_hks_getCycles {
uint64_t hkbInternal_hks_getCycles(void)
{
    return __rdtsc();
}
}   // namespace ns_hkbInternal_hks_getCycles

// @f4 0x141a50e10  Havok/script/vm/platform/timers/hkstimerswin.inl:44
void hkbInternal_hks_calculateFrequency();

void hkbInternal_hks_getFrequencyInKilohertz(void)
{
    hkbInternal_hks_calculateFrequency();
    return;
}

// @f4 0x141a50e20  Havok/script/vm/debugger/networkserialization.h:123
namespace ns_hkbInternal_hks_hks_htonll {
extern "C" {
typedef unsigned long (*HtonlFn)(unsigned long);
extern HtonlFn imp_htonl;
}

uint64_t hkbInternal_hks_hks_htonll(uint64_t value)
{
    uint64_t result;
    uint32_t low = (uint32_t)value;
    result = value;
    *(uint32_t*)&result = imp_htonl((uint32_t)(value >> 32));
    *(uint32_t*)((uint8_t*)&result + 4) = imp_htonl(low);
    return result;
}
}   // namespace ns_hkbInternal_hks_hks_htonll

// @f4 0x141a50e70  Havok/script/vm/debugger/networkserialization.h:138
extern "C" {
typedef unsigned long (*HtonlFn)(unsigned long);
extern HtonlFn imp_ntohl;
}

uint64_t hkbInternal_hks_hks_ntohll(uint64_t value)
{
    uint64_t result;
    uint32_t low = (uint32_t)value;
    result = value;
    *(uint32_t*)&result = imp_ntohl((uint32_t)(value >> 32));
    *(uint32_t*)((uint8_t*)&result + 4) = imp_ntohl(low);
    return result;
}

// @f4 0x141a50eb0  Havok/script/vm/virtualmachine/HksObject.inl:273
namespace ns_hkbInternal_hks_obj_getstack {
// src: PC_PDB_2019 0x141a50eb0

namespace hkbInternal {

struct HksObject {
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct CClosure {
    uint8_t pad00[0x18];
    void* m_env;
    uint8_t pad20[0x10];
    HksObject m_upvalues[1];
};

struct HksGlobal {
    uint8_t pad00[0x1c8];
    HksObject m_registry;
};

struct ApiStack {
    HksObject* top;
    HksObject* base;
    uint8_t pad10[0x10];
};

struct lua_State {
    uint8_t pad00[0x10];
    HksGlobal* m_global;
    uint8_t pad18[0x30];
    ApiStack m_apistack;
    void* pending;
    HksObject globals;
    HksObject m_cEnv;
};

void hks_obj_getstack(lua_State* s, int stackidx, HksObject* ret) {
    HksObject* o;
    if (stackidx > -10000) {
        if (stackidx > 0) {
            o = s->m_apistack.base + stackidx - 1;
            if (o >= s->m_apistack.top) {
                goto invalid;
            }
        } else if (stackidx < 0) {
            o = s->m_apistack.top + stackidx;
            if (o < s->m_apistack.base) {
                goto invalid;
            }
        } else {
        invalid:
            ret->t = 0;
            return;
        }
    } else if (stackidx == -10000) {
        o = &s->m_global->m_registry;
    } else if (stackidx == -10002) {
        o = &s->globals;
    } else if (stackidx == -10001) {
        CClosure* cl = reinterpret_cast<CClosure*>(s->m_apistack.base[-1].v);
        void* env = cl->m_env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        o = &s->m_cEnv;
    } else {
        CClosure* cl = reinterpret_cast<CClosure*>(s->m_apistack.base[-1].v);
        o = &cl->m_upvalues[-10003 - stackidx];
    }
    *ret = *o;
}

} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_obj_getstack

// @f4 0x141a50fa0  Havok/script/vm/virtualmachine/HksObject.inl:30
namespace ns_hkbInternal_hks_obj_isboolean {
struct HksObject
{
    uint8_t unknown000;
};

int hkbInternal_hks_obj_isboolean(HksObject* x)
{
    return (x->unknown000 & 0xf) == 1;
}
}   // namespace ns_hkbInternal_hks_obj_isboolean

// @f4 0x141a50fb0  Havok/script/vm/virtualmachine/HksObject.inl:51
namespace ns_hkbInternal_hks_obj_iscfunction {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace hkbInternal
{
    struct HksObject
    {
        uint8_t unknown000;
    };
}

int hkbInternal_hks_obj_iscfunction(const hkbInternal::HksObject* x)
{
    return (x->unknown000 & 0xf) == 0xa;
}
}   // namespace ns_hkbInternal_hks_obj_iscfunction

// @f4 0x141a50fc0  Havok/script/vm/virtualmachine/HksObject.inl:65
uint32_t hkbInternal_hks_obj_isfunction(const uint32_t* object)
{
    uint32_t value = *object & 0xf;
    return value - 9 <= 1;
}

// @f4 0x141a50fe0  Havok/script/vm/virtualmachine/HksObject.inl:58
namespace ns_hkbInternal_hks_obj_isifunction {
struct HksObject
{
    uint8_t unknown000;
};

int hkbInternal_hks_obj_isifunction(HksObject* x)
{
    return (x->unknown000 & 0xf) == 9;
}
}   // namespace ns_hkbInternal_hks_obj_isifunction

// @f4 0x141a50ff0  Havok/script/vm/virtualmachine/HksObject.inl:37
namespace ns_hkbInternal_hks_obj_isnil {
// src: PC_PDB_2019 0x141a50ff0

namespace hkbInternal
{
    // A Lua value: the type tag and the payload.
    struct HksObject
    {
        unsigned int t;
        uint8_t m_value[12];
    };

    // src: PC_PDB_2019 0x141a50ff0
    int hks_obj_isnil(HksObject const* x)
    {
        return (x->t & 0xf) == 0;
    }
}
}   // namespace ns_hkbInternal_hks_obj_isnil

// @f4 0x141a51000  Havok/script/vm/virtualmachine/HksObject.inl:72
int hkbInternal_hks_obj_isstring(const uint32_t* object)
{
    uint32_t value = *object & 0xf;
    return value - 3 <= 1;
}

// @f4 0x141a51020  Havok/script/vm/virtualmachine/HksObject.inl:91
namespace ns_hkbInternal_hks_obj_isstruct {
struct HksObject
{
    uint8_t unknown000;
};

int hkbInternal_hks_obj_isstruct(HksObject* x)
{
    return (x->unknown000 & 0xf) == 0xc;
}
}   // namespace ns_hkbInternal_hks_obj_isstruct

// @f4 0x141a51030  Havok/script/vm/virtualmachine/HksObject.inl:79
namespace ns_hkbInternal_hks_obj_istable {
struct HksObject;

struct HksObject
{
    int m0; // +0x0
};


int hkbInternal_hks_obj_istable(HksObject* x)
{
    if ((x->m0 & 0xf) != 5)
    {
        if ((x->m0 & 0xf) != 0xc)
        {
            return 0;
        }
    }
    return 1;
}
}   // namespace ns_hkbInternal_hks_obj_istable

// @f4 0x141a51050  Havok/script/vm/virtualmachine/HksObject.inl:99
namespace ns_hkbInternal_hks_obj_isthread {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace hkbInternal
{
    struct HksObject
    {
        uint8_t unknown000;
    };
}

int hkbInternal_hks_obj_isthread(const hkbInternal::HksObject* x)
{
    return (x->unknown000 & 0xf) == 8;
}
}   // namespace ns_hkbInternal_hks_obj_isthread

// @f4 0x141a51060  Havok/script/vm/virtualmachine/HksObject.inl:106
namespace ns_hkbInternal_hks_obj_isuserdata {
struct HksObject;

struct HksObject
{
    int m0; // +0x0
};


int hkbInternal_hks_obj_isuserdata(HksObject* x)
{
    if ((x->m0 & 0xf) != 7)
    {
        if ((x->m0 & 0xf) != 2)
        {
            return 0;
        }
    }
    return 1;
}
}   // namespace ns_hkbInternal_hks_obj_isuserdata

// @f4 0x141a51080  Havok/script/vm/virtualmachine/HksObject.inl:113
namespace ns_hkbInternal_hks_obj_newboolean {
struct HksObject;

struct HksObject
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    int m8; // +0x8
};


bool hkbInternal_hks_obj_newboolean(int b, HksObject* ret)
{
    ret->m0 = 1;
    ret->m8 = (b != 0);
    return (b != 0);
}
}   // namespace ns_hkbInternal_hks_obj_newboolean

// @f4 0x141a510a0  Havok/script/vm/virtualmachine/HksObject.inl:128
namespace ns_hkbInternal_hks_obj_newinteger {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal {

struct HksObject
{
    uint32_t unknown000;
    uint8_t unknown004[4];
    float value;
};

void hks_obj_newinteger(int number, HksObject* object);

}

void hkbInternal::hks_obj_newinteger(int n, HksObject* ret)
{
    ret->unknown000 = 3;
    ret->value = static_cast<float>(n);
}
}   // namespace ns_hkbInternal_hks_obj_newinteger

// @f4 0x141a510c0  Havok/script/vm/virtualmachine/HksObject.inl:133
namespace ns_hkbInternal_hks_obj_newlightuserdata {
struct HksObject;

struct HksObject
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};


void hkbInternal_hks_obj_newlightuserdata(void* p, HksObject* ret)
{
    ret->m8 = p;
    ret->m0 = 2;
}
}   // namespace ns_hkbInternal_hks_obj_newlightuserdata

// @f4 0x141a510d0  Havok/script/vm/virtualmachine/HksObject.inl:118
namespace ns_hkbInternal_hks_obj_newnil {
namespace hkbInternal {

// A script value: an 8-byte tagged slot in the object representation.
struct HksValue {
    void* m_data;
};

// A script object value: a type tag followed by its value.
struct HksObject {
    unsigned int t;
    HksValue v;
};

void hks_obj_newnil(HksObject* ret);

} // namespace hkbInternal

// src: PC_PDB_2019 0x141a510d0
// Initialize a script object to the nil value by clearing its type tag.
void hkbInternal::hks_obj_newnil(hkbInternal::HksObject* ret)
{
    ret->t = 0u;
}
}   // namespace ns_hkbInternal_hks_obj_newnil

// @f4 0x141a510e0  Havok/script/vm/virtualmachine/HksObject.inl:123
namespace ns_hkbInternal_hks_obj_newnumber {
namespace hkbInternal
{
// Tag of the value an object slot holds.
enum HksType
{
    HKS_OBJ_TYPE_NUMBER = 3
};

// The payload of one script value.
union HksValue
{
    void* p;
    double d;
    float n;
};

struct HksObject
{
    unsigned int t;   // 0x00
    HksValue v;       // 0x08
};

void hks_obj_newnumber(float n, HksObject* ret);
}

// src: PC_PDB_2019 0x141a510e0
void hkbInternal::hks_obj_newnumber(float n, hkbInternal::HksObject* ret)
{
    ret->v.n = n;
    ret->t = hkbInternal::HKS_OBJ_TYPE_NUMBER;
}
}   // namespace ns_hkbInternal_hks_obj_newnumber

// @f4 0x141a510f0  Havok/script/vm/virtualmachine/HksObject.inl:267
namespace ns_hkbInternal_hks_obj_pop {
// Havok Script interpreter types. The shared headers do not declare them.
// src: PC_PDB_2019 0x141a510f0

namespace hkbInternal
{
union HksValue
{
    void* m_pointer;
    double m_number;
    unsigned long long m_raw;
};

struct HksObject
{
    unsigned int t; // 0x00
    HksValue v;     // 0x08
};

namespace hks
{
struct ChunkHeader
{
    unsigned int m_type; // 0x00
    unsigned int m_flags; // 0x04
    void* m_chunk;       // 0x08
};

class HksGlobal;

struct CallStack
{
    char m_data[48]; // 0x00
};

struct ApiStack
{
    HksObject* m_top; // 0x00
};
}

struct lua_State
{
    hks::ChunkHeader m_header;   // 0x00
    hks::HksGlobal* m_global;    // 0x10
    hks::CallStack m_callStack;  // 0x18
    hks::ApiStack m_apistack;    // 0x48
};

void hks_obj_pop(lua_State* s, HksObject* ret)
{
    HksObject* top = s->m_apistack.m_top;
    HksObject value = top[-1];
    s->m_apistack.m_top = top - 1;
    *ret = value;
}
}
}   // namespace ns_hkbInternal_hks_obj_pop

// @f4 0x141a51110  Havok/script/vm/virtualmachine/HksObject.inl:259
namespace ns_hkbInternal_hks_obj_push {
struct lua_State;
struct HksObject;
struct Object3;

struct lua_State
{
    uint8_t pad0[0x48];
    Object3* m48; // +0x48
};

struct HksObject
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object3
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
};


void* hkbInternal_hks_obj_push(lua_State* s, HksObject* obj)
{
    Object3* value = s->m48;
    s->m48->m0 = obj->m0;
    value->m8 = obj->m8;
    s->m48 = (Object3*)&value->m10;
    return &value->m10;
}
}   // namespace ns_hkbInternal_hks_obj_push

// @f4 0x141a51130  Havok/script/vm/virtualmachine/HksObject.inl:138
namespace ns_hkbInternal_hks_obj_toboolean {
// addr: 0x141a51130
// src: reasoned from tagged layout

union HksValue {
    void* ptr;
    float number;
    unsigned int native;
    int boolean;
};

struct HksObject {
    unsigned int t;
    HksValue v;
};

int hkbInternal_hks_obj_toboolean(const HksObject* obj)
{
    unsigned int type = obj->t & 0xF;
    return type != 0 && (type != 1 || obj->v.native != 0);
}
}   // namespace ns_hkbInternal_hks_obj_toboolean

// @f4 0x141a51150  Havok/script/vm/virtualmachine/HksObject.inl:287
namespace ns_hkbInternal_hks_obj_tointeger {
// src: PC_PDB_2019 0x141a51150

namespace hkbInternal
{
struct lua_State;
struct HksObject;

float hks_obj_tonumber(lua_State* s, const HksObject* obj);

int hks_obj_tointeger(lua_State* s, const HksObject* obj)
{
    return (int)hks_obj_tonumber(s, obj);
}
}
}   // namespace ns_hkbInternal_hks_obj_tointeger

// @f4 0x141a51170  Havok/script/vm/virtualmachine/HksObject.inl:217
namespace ns_hkbInternal_hks_obj_topointer {
struct HksObject {
    uint32_t flags;
    uint32_t unk04;
    void* object;
};

void* hkbInternal_hks_obj_topointer(HksObject* obj)
{
    int kind = (int)(obj->flags & 0xF);
    switch (kind)
    {
    case 2:
    case 7:
        if (kind == 7)
            return (uint8_t*)obj->object + 0x20;
        if (kind != 2)
            break;
        return obj->object;
    case 5:
    case 8:
    case 9:
    case 10:
    case 12:
        return obj->object;
    default:
        break;
    }
    return 0;
}
}   // namespace ns_hkbInternal_hks_obj_topointer

// @f4 0x141a511e0  Havok/script/vm/virtualmachine/HksObject.inl:239
namespace ns_hkbInternal_hks_obj_tothread {
// Returns the pointer payload when the low four type bits of the header equal 8, else null. Name unknown.
struct HksObject
{
    unsigned int uiFlags;  // 00
    void* pPayload;        // 08
};

void* hkbInternal_hks_obj_tothread(const HksObject* obj)
{
    if ((obj->uiFlags & 0xF) == 8)
    {
        return obj->pPayload;
    }
    return nullptr;
}
}   // namespace ns_hkbInternal_hks_obj_tothread

// @f4 0x141a511f0  Havok/script/vm/virtualmachine/HksObject.inl:143
namespace ns_hkbInternal_hks_obj_touserdata {
// For type 7 returns the block inside the payload at offset 0x20, for type 2 the payload itself, else null. Name unknown.
struct cclosure
{
    char cHeader[0x20];  // 00
    char cData[1];       // 20
};

struct HksObject
{
    unsigned int uiFlags;              // 00
    cclosure* pPayload;   // 08
};

void* hkbInternal_hks_obj_touserdata(const HksObject* obj)
{
    unsigned int uiType = obj->uiFlags & 0xF;
    if (uiType == 7)
    {
        return obj->pPayload->cData;
    }
    if (uiType == 2)
    {
        return obj->pPayload;
    }
    return nullptr;
}
}   // namespace ns_hkbInternal_hks_obj_touserdata

// @f4 0x141a51210  Havok/script/vm/virtualmachine/HksObject.inl:22
// Returns the type held in the low four bits of the header, reporting types 9 and 10 as type 6. Name unknown.
struct hkbInternal_hks_obj_type_Value
{
    unsigned int uiFlags;  // 00
};

unsigned int hkbInternal_hks_obj_type(const hkbInternal_hks_obj_type_Value* apValue)
{
    unsigned int uiType = apValue->uiFlags & 0xF;
    if (uiType == 9 || uiType == 10)
    {
        return 6;
    }
    return uiType;
}

// @f4 0x141a51230  Havok/script/vm/virtualmachine/lua_impl.inl:314
namespace ns_hkbInternal_hksi_hks_isstruct {
namespace hkbInternal {

struct HksObject {
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct CClosure {
    uint8_t pad00[0x18];
    void* m_env;
    uint8_t pad20[0x10];
    HksObject m_upvalues[1];
};

struct HksGlobal {
    uint8_t pad00[0x1c8];
    HksObject m_registry;
};

struct ApiStack {
    HksObject* top;
    HksObject* base;
    uint8_t pad10[0x10];
};

struct lua_State {
    uint8_t pad00[0x10];
    HksGlobal* m_global;
    uint8_t pad18[0x30];
    ApiStack m_apistack;
    void* pending;
    HksObject globals;
    HksObject m_cEnv;
};

// Returns non-zero if the Lua stack value at index has the Havok struct type tag.
// src: PC_PDB_2019 0x141a51230
int hksi_hks_isstruct(lua_State* s, int index) {
    HksObject* o;
    if (index > -10000) {
        if (index > 0) {
            o = s->m_apistack.base + index - 1;
            if (o >= s->m_apistack.top) {
                goto invalid;
            }
        } else if (index < 0) {
            o = s->m_apistack.top + index;
            if (o < s->m_apistack.base) {
                goto invalid;
            }
        } else {
        invalid:
            return 0;
        }
    } else if (index == -10000) {
        o = &s->m_global->m_registry;
    } else if (index == -10002) {
        o = &s->globals;
    } else if (index == -10001) {
        CClosure* cl = reinterpret_cast<CClosure*>(s->m_apistack.base[-1].v);
        void* env = cl->m_env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        o = &s->m_cEnv;
    } else {
        CClosure* cl = reinterpret_cast<CClosure*>(s->m_apistack.base[-1].v);
        o = &cl->m_upvalues[-10003 - index];
    }
    return (static_cast<uint8_t>(o->t) & 0xF) == 12;
}

} // namespace hkbInternal
}   // namespace ns_hkbInternal_hksi_hks_isstruct

// @f4 0x141a51320  Havok/script/vm/virtualmachine/HksObject.inl:251
namespace ns_hkbInternal_hksi_hks_obj_push {
struct lua_State;
struct HksObject;
struct Object3;

struct lua_State
{
    uint8_t pad0[0x48];
    Object3* m48; // +0x48
};

struct HksObject
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object3
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
};


void* hkbInternal_hksi_hks_obj_push(lua_State* s, HksObject* obj)
{
    Object3* value = s->m48;
    s->m48->m0 = obj->m0;
    value->m8 = obj->m8;
    s->m48 = (Object3*)&value->m10;
    return &value->m10;
}
}   // namespace ns_hkbInternal_hksi_hks_obj_push

// @f4 0x141a51340  Havok/script/vm/virtualmachine/lua_impl.inl:1122
namespace ns_hkbInternal_hksi_lua_checkstack {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class CallStack
        {
        public:
            void growApiStack(lua_State* state, int count);
        };
    }

    struct StackValue
    {
        uint8_t data[16];
    };

    struct lua_State
    {
        uint8_t unknown000[0x18];
        hks::CallStack callStack;
        uint8_t unknown019[0x2F];
        StackValue* unknown048;
        uint8_t unknown050[8];
        StackValue* unknown058;
    };

    int hksi_lua_checkstack(lua_State* s, int extra)
    {
        if (extra > 0 && s->unknown048 + extra > s->unknown058)
            s->callStack.growApiStack(s, extra);
        return 1;
    }
}
}   // namespace ns_hkbInternal_hksi_lua_checkstack

// @f4 0x141a51380  Havok/script/vm/virtualmachine/lua_impl.inl:1021
namespace ns_hkbInternal_hksi_lua_equal {
namespace hkbInternal {

struct HksObject {
    uint32_t t;
    uint32_t unk04;
    uint64_t v;
};

struct HksClosure {
    uint8_t unk00[0x18];
    uint64_t env;
    uint8_t unk20[0x10];
    HksObject upvalues[1];
};

struct GlobalState {
    uint8_t unk00[0x1c8];
    HksObject registry;
};

struct lua_State {
    uint8_t unk00[0x10];
    GlobalState* global;
    uint8_t unk18[0x30];
    HksObject* top;
    HksObject* base;
    uint8_t unk58[0x18];
    HksObject globals;
    HksObject envCache;
};

int hks_obj_equal(lua_State* L, const HksObject* a, const HksObject* b);

}  // namespace hkbInternal

static __forceinline const hkbInternal::HksObject* index2adr(
    hkbInternal::lua_State* L, int idx, int& invalid) {
    if (idx > -10000) {
        if (idx > 0) {
            hkbInternal::HksObject* o = (L->base - 1) + idx;
            if (o < L->top) {
                invalid = 0;
                return o;
            }
            invalid = 1;
            return 0;
        }
        if (idx < 0) {
            hkbInternal::HksObject* o = L->top + idx;
            if (o >= L->base) {
                invalid = 0;
                return o;
            }
            invalid = 1;
            return 0;
        }
        invalid = 1;
        return 0;
    }
    invalid = 0;
    if (idx == -10000) {
        return &L->global->registry;
    }
    if (idx == -10002) {
        return &L->globals;
    }
    if (idx == -10001) {
        hkbInternal::HksClosure* cl = reinterpret_cast<hkbInternal::HksClosure*>(L->base[-1].v);
        uint64_t env = cl->env;
        L->envCache.t = 5;
        L->envCache.v = env;
        return &L->envCache;
    }
    int upIdx = -10003 - idx;
    hkbInternal::HksClosure* cl = reinterpret_cast<hkbInternal::HksClosure*>(L->base[-1].v);
    return &cl->upvalues[upIdx];
}

// src: PC_PDB_2019 0x141a51380
int hksi_lua_cmp(hkbInternal::lua_State* s, int index1, int index2) {
    int inv1;
    int inv2;
    const hkbInternal::HksObject* o1 = index2adr(s, index1, inv1);
    const hkbInternal::HksObject* o2 = index2adr(s, index2, inv2);
    if (inv1 || inv2) {
        return 0;
    }
    return hkbInternal::hks_obj_equal(s, o1, o2);
}
}   // namespace ns_hkbInternal_hksi_lua_equal

// @f4 0x141a51520  Havok/script/vm/virtualmachine/lua_impl.inl:1059
namespace ns_hkbInternal_hksi_lua_getfenv {
namespace hkbInternal {

struct HksObject
{
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct HksGlobal
{
    char pad[0x1c8];
    HksObject registry;     // 0x1c8
};

struct Closure
{
    char pad[0x18];
    void* env;              // 0x18
};

struct lua_State
{
    char header[0x10];
    HksGlobal* m_global;    // 0x10
    char callStack[0x48 - 0x18];
    HksObject* top;         // 0x48
    HksObject* base;        // 0x50
    char pad[0x70 - 0x58];
    HksObject globals;      // 0x70
    HksObject m_cEnv;       // 0x80
};

void hks_obj_getfenv(lua_State* s, const HksObject* obj, HksObject* result);

// src: PC_PDB_2019 0x141a51520
void hksi_lua_getfenv(lua_State* s, int index)
{
    HksObject* t;
    if (index > -10000)
    {
        if (index > 0)
        {
            t = s->base + index - 1;
            if (t >= s->top)
                goto pushNil;
        }
        else if (index >= 0)
            goto pushNil;
        else
        {
            t = s->top + index;
            if (t < s->base)
                goto pushNil;
        }
    }
    else if (index == -10000)
        t = &s->m_global->registry;
    else if (index == -10002)
        t = &s->globals;
    else if (index == -10001)
    {
        Closure* c = (Closure*)s->base[-1].v;
        void* env = c->env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        t = &s->m_cEnv;
    }
    else
    {
        int n = -10003 - index;
        t = (HksObject*)s->base[-1].v + n + 3;
    }
    {
        HksObject* top = s->top;
        hks_obj_getfenv(s, t, top);
        s->top = top + 1;
        return;
    }
pushNil:
    HksObject* old = s->top;
    HksObject* top = old + 1;
    old->t = 0;
    s->top = top;
}

}
}   // namespace ns_hkbInternal_hksi_lua_getfenv

// @f4 0x141a51610  Havok/script/vm/virtualmachine/lua_impl.inl:1103
namespace ns_hkbInternal_hksi_lua_getfield {
struct HksObject
{
    uint32_t type;
    uint32_t unk04;
    uint64_t data;
};

struct Owner
{
    uint8_t unk0000[0x18];
    uint64_t value18;
    uint8_t unk0020[0x10];
    HksObject values[1];
};

struct OwnerRef
{
    Owner* owner;
};

struct HksGlobal
{
    uint8_t unk0000[0x1c8];
    HksObject value1c8;
};

struct lua_State
{
    uint64_t unk00;
    uint64_t unk08;
    HksGlobal* unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    HksObject* cursor;
    HksObject* values;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    HksObject value70;
    HksObject value80;
};

static inline Owner* ownerOf(HksObject* values)
{
    return ((OwnerRef*)values - 1)->owner;
}

void hkbInternal_hksi_lua_pushlstring(lua_State* object, const char* text, size_t length);
HksObject* hkbInternal_hks_obj_getfield(HksObject* result, lua_State* object, HksObject first, HksObject second);

void hkbInternal_hksi_lua_getfield(lua_State* s, int index, const char* k)
{
    HksObject* source;

    if (index > -10000)
    {
        if (index > 0)
            source = &(s->values - 1)[index];
        else
            source = &s->cursor[index];
    }
    else if (index == -10000)
    {
        source = &s->unk10->value1c8;
    }
    else if (index == -10002)
    {
        source = &s->value70;
    }
    else if (index == -10001)
    {
        Owner* owner = ownerOf(s->values);
        s->value80.data = owner->value18;
        source = &s->value80;
        source->type = 5;
    }
    else
    {
        Owner* owner = ownerOf(s->values);
        source = &owner->values[-10003 - index];
    }

    HksObject value = *source;

    if (!k)
    {
        HksObject* slot = s->cursor;
        slot->type = 0;
        s->cursor = slot + 1;
    }
    else
    {
        hkbInternal_hksi_lua_pushlstring(s, k, strlen(k));
    }

    HksObject second = s->cursor[-1];
    HksObject first = value;
    HksObject result;
    HksObject* combined = hkbInternal_hks_obj_getfield(&result, s, first, second);
    HksObject combinedValue = *combined;
    HksObject* slot = s->cursor - 1;
    *slot = combinedValue;
    s->cursor = slot + 1;
}
}   // namespace ns_hkbInternal_hksi_lua_getfield

// @f4 0x141a51740  Havok/script/vm/virtualmachine/lua_impl.inl:1165
namespace ns_hkbInternal_hksi_lua_getglobal {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?hksi_lua_getglobal@hkbInternal@@YAXPEAUlua_State@1@PEBD@Z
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
	void hksi_lua_getglobal(hkbInternal::lua_State * s, char const * k);
}
namespace hkbInternal {
	void hksi_lua_pushlstring(hkbInternal::lua_State * s, char const * str, unsigned __int64 l);
}
namespace hkbInternal {
	hkbInternal::HksObject hks_obj_getfield(hkbInternal::lua_State * s, hkbInternal::HksObject table, hkbInternal::HksObject key);
}
// ref: Lua 5.1.5 lapi.c lua_getglobal (MIT), the base of Havok Script
namespace hkbInternal {
void hksi_lua_getglobal(lua_State* s, const char* k)
{
    HksObject g = s->globals;
    if (!k)
    {
        hks::ApiStack& a = s->m_apistack; HksObject* t = a.top; t[0].t = 0; a.top = t + 1;
    }
    else
    {
        hksi_lua_pushlstring(s, k, strlen(k));
    }
    hks::ApiStack& st = s->m_apistack;
    HksObject r = hks_obj_getfield(s, g, st.top[-1]);
    HksObject* top = st.top;
    top[-1] = r;
    st.top = top;
}
}
}   // namespace ns_hkbInternal_hksi_lua_getglobal

// @f4 0x141a517d0  Havok/script/vm/virtualmachine/lua_impl.inl:1191
namespace ns_hkbInternal_hksi_lua_getmetatable {
struct HksObject {
    uint64_t a;
    uint64_t b;
};

struct lua_State {
    uint8_t pad0[0x10];
    uint64_t reg;
    uint8_t pad18[0x30];
    HksObject* top;
    uint8_t* stack;
    uint8_t pad58[0x18];
    uint8_t base70;
};

int hkbInternal_hks_obj_getmetatable(lua_State* L, const HksObject* obj, HksObject* out);

int hkbInternal_hksi_lua_getmetatable(lua_State* s, int index)
{
    const HksObject* obj;
    if (index > (int)0xffffd8f0) {
        if (index > 0) {
            obj = (const HksObject*)(s->stack + ((int64_t)index << 4) - 0x10);
            if ((uint8_t*)obj >= (uint8_t*)s->top) {
                goto fail;
            }
            goto common;
        } else if (index < 0) {
            obj = (const HksObject*)((uint8_t*)s->top + ((int64_t)index << 4));
            if ((uint8_t*)obj >= s->stack) {
                goto common;
            }
            goto fail;
        } else {
            goto fail;
        }
    } else if (index == (int)0xffffd8f0) {
        obj = (const HksObject*)(*(uint8_t**)((uint8_t*)s + 0x10) + 0x1c8);
    } else if (index == (int)0xffffd8ee) {
        obj = (const HksObject*)&s->base70;
    } else if (index == (int)0xffffd8ef) {
        uint8_t* slot = s->stack;
        uint8_t* up = *(uint8_t**)(slot - 8);
        uint64_t value = *(uint64_t*)(up + 0x18);
        *(uint32_t*)((uint8_t*)s + 0x80) = 5;
        *(uint64_t*)((uint8_t*)s + 0x88) = value;
        obj = (const HksObject*)((uint8_t*)s + 0x80);
    } else {
        int64_t off = (int64_t)(int)((int)0xffffd8ed - index);
        uint8_t* slot = s->stack;
        obj = (const HksObject*)(*(uint8_t**)(slot - 8) + ((off + 3) << 4));
    }
common:
    HksObject* top = s->top;
    if (hkbInternal_hks_obj_getmetatable(s, obj, top)) {
        s->top = top + 1;
        return 1;
    }
    return 0;
fail:
    return 0;
}
}   // namespace ns_hkbInternal_hksi_lua_getmetatable

// @f4 0x141a518c0  Havok/script/vm/virtualmachine/lua_impl.inl:1238
namespace ns_hkbInternal_hksi_lua_gettable {
namespace hkbInternal
{
    struct HksObject
    {
        int32_t t;
        int32_t pad;
        void* v;
    };

    struct CClosure
    {
        int64_t unk00;
        int64_t unk08;
        int64_t unk10;
        void* m_env;
        int64_t unk20;
        int64_t unk28;
        HksObject m_upvalues[1];
    };

    namespace hks
    {
        struct HksGlobal
        {
            int64_t pad[57];
            HksObject m_registry;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
            HksObject* alloc_top;
            HksObject* bottom;
        };
    }

    struct lua_State
    {
        int64_t header00;
        int64_t header08;
        hks::HksGlobal* m_global;
        int64_t callStack[6];
        hks::ApiStack m_apistack;
        void* pending;
        HksObject globals;
        HksObject m_cEnv;
    };

    HksObject hks_obj_gettable(lua_State* s, HksObject table, const HksObject* key);

    // src: PC_PDB_2019 0x141a518c0
    void hksi_lua_gettable(lua_State* s, int index)
    {
        const HksObject* table;
        if (index > -10000)
        {
            if (index > 0)
            {
                table = (s->m_apistack.base - 1) + index;
            }
            else
            {
                table = s->m_apistack.top + index;
            }
        }
        else if (index == -10000)
        {
            table = &s->m_global->m_registry;
        }
        else if (index == -10002)
        {
            table = &s->globals;
        }
        else if (index == -10001)
        {
            CClosure* func = static_cast<CClosure*>(s->m_apistack.base[-1].v);
            void* env = func->m_env;
            s->m_cEnv.t = 5;
            s->m_cEnv.v = env;
            table = &s->m_cEnv;
        }
        else
        {
            CClosure* func = static_cast<CClosure*>(s->m_apistack.base[-1].v);
            table = &func->m_upvalues[-10003 - index];
        }

        HksObject result = hks_obj_gettable(s, *table, s->m_apistack.top - 1);
        s->m_apistack.top[-1] = result;
    }
}
}   // namespace ns_hkbInternal_hksi_lua_gettable

// @f4 0x141a519b0  Havok/script/vm/virtualmachine/lua_impl.inl:895
namespace ns_hkbInternal_hksi_lua_insert {
namespace hkbInternal {
namespace hks {
struct Table;

struct Closure {
    char header[0x18];
    Table* m_environment;
};
}

struct HksObject {
    enum Type {
        TTable = 5
    };

    Type t;
    union {
        hks::Closure* closure;
        hks::Table* table;
    } v;
};

namespace hks {
struct ApiStack {
    HksObject* top;
    HksObject* base;
    HksObject* allocBase;
    HksObject* allocEnd;
};
}

struct lua_State {
    char statePrefix[0x48];
    hks::ApiStack m_apistack;
    char stateObjectsPrefix[0x18];
    HksObject m_cEnv;
};

// src: PC_PDB_2019 0x141a519b0
void hksi_lua_insert(lua_State* s, int index)
{
    HksObject* top = s->m_apistack.top;
    int distance;
    if (index > 0)
        distance = static_cast<int>(top - s->m_apistack.base) - index + 1;
    else
        distance = -index;

    HksObject* source = top - 1;
    HksObject value = *source;
    HksObject* dest = source;
    ptrdiff_t count = distance;
    if (count > 1) {
        ptrdiff_t remaining = count - 1;
        do {
            HksObject* from = dest - 1;
            *dest = *from;
            dest = from;
            --remaining;
        } while (remaining != 0);
    }
    *(top - count) = value;
    s->m_apistack.top = top;
}
}
}   // namespace ns_hkbInternal_hksi_lua_insert

// @f4 0x141a51a30  Havok/script/vm/virtualmachine/lua_impl.inl:160
namespace ns_hkbInternal_hksi_lua_isboolean {
namespace hkbInternal {

struct HksObject {
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct CClosure {
    uint8_t pad00[0x18];
    void* m_env;
    uint8_t pad20[0x10];
    HksObject m_upvalues[1];
};

struct HksGlobal {
    uint8_t pad00[0x1c8];
    HksObject m_registry;
};

struct ApiStack {
    HksObject* top;
    HksObject* base;
    uint8_t pad10[0x10];
};

struct lua_State {
    uint8_t pad00[0x10];
    HksGlobal* m_global;
    uint8_t pad18[0x30];
    ApiStack m_apistack;
    void* pending;
    HksObject globals;
    HksObject m_cEnv;
};

// Returns non-zero if the Lua stack value at index has Havok Script type tag 1 (boolean).
// src: PC_PDB_2019 0x141a51a30
int hksi_lua_isboolean(lua_State* s, int index) {
    HksObject* o;
    if (index > -10000) {
        if (index > 0) {
            o = s->m_apistack.base + index - 1;
            if (o >= s->m_apistack.top) {
                goto invalid;
            }
        } else if (index < 0) {
            o = s->m_apistack.top + index;
            if (o < s->m_apistack.base) {
                goto invalid;
            }
        } else {
        invalid:
            return 0;
        }
    } else if (index == -10000) {
        o = &s->m_global->m_registry;
    } else if (index == -10002) {
        o = &s->globals;
    } else if (index == -10001) {
        CClosure* cl = reinterpret_cast<CClosure*>(s->m_apistack.base[-1].v);
        void* env = cl->m_env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        o = &s->m_cEnv;
    } else {
        CClosure* cl = reinterpret_cast<CClosure*>(s->m_apistack.base[-1].v);
        o = &cl->m_upvalues[-10003 - index];
    }
    return (static_cast<uint8_t>(o->t) & 0xF) == 1;
}

} // namespace hkbInternal
}   // namespace ns_hkbInternal_hksi_lua_isboolean

// @f4 0x141a51b20  Havok/script/vm/virtualmachine/lua_impl.inl:228
namespace ns_hkbInternal_hksi_lua_iscfunction {
namespace hkbInternal {

struct HksObject {
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct CClosure {
    uint8_t pad00[0x18];
    void* m_env;
    uint8_t pad20[0x10];
    HksObject m_upvalues[1];
};

struct HksGlobal {
    uint8_t pad00[0x1c8];
    HksObject m_registry;
};

struct ApiStack {
    HksObject* top;
    HksObject* base;
    uint8_t pad10[0x10];
};

struct lua_State {
    uint8_t pad00[0x10];
    HksGlobal* m_global;
    uint8_t pad18[0x30];
    ApiStack m_apistack;
    void* pending;
    HksObject globals;
    HksObject m_cEnv;
};

// Returns non-zero if the Lua stack value at index has Havok Script type tag 10.
// src: PC_PDB_2019 0x141a51b20
int hksi_lua_iscfunction(lua_State* s, int index) {
    HksObject* o;
    if (index > -10000) {
        if (index > 0) {
            o = s->m_apistack.base + index - 1;
            if (o >= s->m_apistack.top) {
                goto invalid;
            }
        } else if (index < 0) {
            o = s->m_apistack.top + index;
            if (o < s->m_apistack.base) {
                goto invalid;
            }
        } else {
        invalid:
            return 0;
        }
    } else if (index == -10000) {
        o = &s->m_global->m_registry;
    } else if (index == -10002) {
        o = &s->globals;
    } else if (index == -10001) {
        CClosure* cl = reinterpret_cast<CClosure*>(s->m_apistack.base[-1].v);
        void* env = cl->m_env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        o = &s->m_cEnv;
    } else {
        CClosure* cl = reinterpret_cast<CClosure*>(s->m_apistack.base[-1].v);
        o = &cl->m_upvalues[-10003 - index];
    }
    return (static_cast<uint8_t>(o->t) & 0xF) == 10;
}

} // namespace hkbInternal
}   // namespace ns_hkbInternal_hksi_lua_iscfunction

// @f4 0x141a51c10  Havok/script/vm/virtualmachine/lua_impl.inl:262
namespace ns_hkbInternal_hksi_lua_isfunction {
struct HksObject {
    uint32_t t;
    uint32_t pad4;
    uint64_t v;
};

struct lua_State {
    uint8_t pad0[0x10];
    uint8_t* reg;
    uint8_t pad18[0x30];
    HksObject* top;
    uint8_t* stack;
    uint8_t pad58[0x18];
    HksObject globals;
    HksObject env;
};

int hkbInternal_hksi_lua_isfunction(lua_State* s, int index)
{
    const HksObject* obj;
    if (index > (int)0xffffd8f0) {
        if (index > 0) {
            obj = (const HksObject*)(s->stack + ((int64_t)index << 4) - 0x10);
            if ((uint8_t*)obj >= (uint8_t*)s->top) {
                goto fail;
            }
        } else if (index < 0) {
            obj = (const HksObject*)((uint8_t*)s->top + ((int64_t)index << 4));
            if ((uint8_t*)obj < s->stack) {
                goto fail;
            }
        } else {
        fail:
            return 0;
        }
    } else if (index == (int)0xffffd8f0) {
        obj = (const HksObject*)(s->reg + 0x1c8);
    } else if (index == (int)0xffffd8ee) {
        obj = &s->globals;
    } else if (index == (int)0xffffd8ef) {
        uint8_t* slot = s->stack;
        uint8_t* up = *(uint8_t**)(slot - 8);
        uint64_t value = *(uint64_t*)(up + 0x18);
        s->env.t = 5;
        s->env.v = value;
        obj = &s->env;
    } else {
        int64_t off = (int64_t)(int)((int)0xffffd8ed - index);
        uint8_t* slot = s->stack;
        obj = (const HksObject*)(*(uint8_t**)(slot - 8) + ((off + 3) << 4));
    }
    uint32_t t = (obj->t & 0xf) - 9;
    return t <= 1;
}
}   // namespace ns_hkbInternal_hksi_lua_isfunction

// @f4 0x141a51d10  Havok/script/vm/virtualmachine/lua_impl.inl:245
namespace ns_hkbInternal_hksi_lua_isifunction {
namespace hkbInternal {

struct HksObject {
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct CClosure {
    uint8_t pad00[0x18];
    void* m_env;
    uint8_t pad20[0x10];
    HksObject m_upvalues[1];
};

struct HksGlobal {
    uint8_t pad00[0x1c8];
    HksObject m_registry;
};

struct ApiStack {
    HksObject* top;
    HksObject* base;
    uint8_t pad10[0x10];
};

struct lua_State {
    uint8_t pad00[0x10];
    HksGlobal* m_global;
    uint8_t pad18[0x30];
    ApiStack m_apistack;
    void* pending;
    HksObject globals;
    HksObject m_cEnv;
};

// Returns non-zero if the Lua stack value at index has Havok Script type tag 9.
// src: PC_PDB_2019 0x141a51d10
int hksi_lua_isifunction(lua_State* s, int index) {
    HksObject* o;
    if (index > -10000) {
        if (index > 0) {
            o = s->m_apistack.base + index - 1;
            if (o >= s->m_apistack.top) {
                goto invalid;
            }
        } else if (index < 0) {
            o = s->m_apistack.top + index;
            if (o < s->m_apistack.base) {
                goto invalid;
            }
        } else {
        invalid:
            return 0;
        }
    } else if (index == -10000) {
        o = &s->m_global->m_registry;
    } else if (index == -10002) {
        o = &s->globals;
    } else if (index == -10001) {
        CClosure* cl = reinterpret_cast<CClosure*>(s->m_apistack.base[-1].v);
        void* env = cl->m_env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        o = &s->m_cEnv;
    } else {
        CClosure* cl = reinterpret_cast<CClosure*>(s->m_apistack.base[-1].v);
        o = &cl->m_upvalues[-10003 - index];
    }
    return (static_cast<uint8_t>(o->t) & 0xF) == 9;
}

} // namespace hkbInternal
}   // namespace ns_hkbInternal_hksi_lua_isifunction

// @f4 0x141a51e00  Havok/script/vm/virtualmachine/lua_impl.inl:177
namespace ns_hkbInternal_hksi_lua_isnil {
// src: PC_PDB_2019 0x141a51e00

namespace hkbInternal {

struct HksObject {
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct CClosure {
    uint8_t pad00[0x18];
    void* m_env;
    uint8_t pad20[0x10];
    HksObject m_upvalues[1];
};

struct HksGlobal {
    uint8_t pad00[0x1c8];
    HksObject m_registry;
};

struct ApiStack {
    HksObject* top;
    HksObject* base;
    uint8_t pad10[0x10];
};

struct lua_State {
    uint8_t pad00[0x10];
    HksGlobal* m_global;
    uint8_t pad18[0x30];
    ApiStack m_apistack;
    void* pending;
    HksObject globals;
    HksObject m_cEnv;
};

int hksi_lua_isnil(lua_State* s, int index) {
    HksObject* o;
    if (index > -10000) {
        if (index > 0) {
            o = s->m_apistack.base + index - 1;
            if (o >= s->m_apistack.top) {
                goto invalid;
            }
        } else if (index < 0) {
            o = s->m_apistack.top + index;
            if (o < s->m_apistack.base) {
                goto invalid;
            }
        } else {
        invalid:
            return 0;
        }
    } else if (index == -10000) {
        o = &s->m_global->m_registry;
    } else if (index == -10002) {
        o = &s->globals;
    } else if (index == -10001) {
        CClosure* cl = reinterpret_cast<CClosure*>(s->m_apistack.base[-1].v);
        void* env = cl->m_env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        o = &s->m_cEnv;
    } else {
        CClosure* cl = reinterpret_cast<CClosure*>(s->m_apistack.base[-1].v);
        o = &cl->m_upvalues[-10003 - index];
    }
    return (o->t & 0xF) == 0;
}

} // namespace hkbInternal
}   // namespace ns_hkbInternal_hksi_lua_isnil

// @f4 0x141a51ee0  Havok/script/vm/virtualmachine/lua_impl.inl:366
namespace ns_hkbInternal_hksi_lua_isnone {
namespace hkbInternal {
namespace hks {
struct Table;

struct Closure {
    char header[0x18];
    Table* m_environment;
};
}

struct HksObject {
    enum Type {
        TTable = 5
    };

    Type t;
    union {
        hks::Closure* closure;
        hks::Table* table;
    } v;
};

namespace hks {
struct ApiStack {
    HksObject* top;
    HksObject* base;
    HksObject* allocBase;
    HksObject* allocEnd;
};
}

struct lua_State {
    char statePrefix[0x48];
    hks::ApiStack m_apistack;
    char stateObjectsPrefix[0x18];
    HksObject m_cEnv;
};

enum {
    RegistryIndex = -10000,
    EnvironmentIndex = -10001
};

// src: PC_PDB_2019 0x141a51ee0
int hksi_lua_isnone(lua_State* s, int index) {
    int none;
    if (index > RegistryIndex) {
        if (index > 0) {
            none = s->m_apistack.base - 1 + index >= s->m_apistack.top;
        } else if (index < 0) {
            none = s->m_apistack.top + index < s->m_apistack.base;
        } else {
            none = 1;
        }
    } else {
        none = 0;
        if (index == EnvironmentIndex) {
            hks::Table* environment = s->m_apistack.base[-1].v.closure->m_environment;
            s->m_cEnv.t = HksObject::TTable;
            s->m_cEnv.v.table = environment;
        }
    }
    return none;
}
}
}   // namespace ns_hkbInternal_hksi_lua_isnone

// @f4 0x141a51f60  Havok/script/vm/virtualmachine/lua_impl.inl:194
namespace ns_hkbInternal_hksi_lua_isnumber {
// src: PC_PDB_2019 0x141a51f60

namespace hkbInternal {

struct HksObject {
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct CClosure {
    uint8_t pad00[0x18];
    void* m_env;
    uint8_t pad20[0x10];
    HksObject m_upvalues[1];
};

struct HksGlobal {
    uint8_t pad00[0x1c8];
    HksObject m_registry;
};

struct ApiStack {
    HksObject* top;
    HksObject* base;
    uint8_t pad10[0x10];
};

struct lua_State {
    uint8_t pad00[0x10];
    HksGlobal* m_global;
    uint8_t pad18[0x30];
    ApiStack m_apistack;
    void* pending;
    HksObject globals;
    HksObject m_cEnv;
};

extern "C" int hkbInternal_hks_obj_isnumber(void* s, void* o);

int hksi_lua_isnumber(lua_State* s, int index) {
    HksObject* o;
    if (index > -10000) {
        if (index > 0) {
            o = s->m_apistack.base + index - 1;
            if (o >= s->m_apistack.top) {
                goto invalid;
            }
        } else if (index < 0) {
            o = s->m_apistack.top + index;
            if (o < s->m_apistack.base) {
                goto invalid;
            }
        } else {
        invalid:
            return 0;
        }
    } else if (index == -10000) {
        o = &s->m_global->m_registry;
    } else if (index == -10002) {
        o = &s->globals;
    } else if (index == -10001) {
        CClosure* cl = reinterpret_cast<CClosure*>(s->m_apistack.base[-1].v);
        void* env = cl->m_env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        o = &s->m_cEnv;
    } else {
        CClosure* cl = reinterpret_cast<CClosure*>(s->m_apistack.base[-1].v);
        o = &cl->m_upvalues[-10003 - index];
    }
    return hkbInternal_hks_obj_isnumber(s, o);
}

} // namespace hkbInternal
}   // namespace ns_hkbInternal_hksi_lua_isnumber

// @f4 0x141a52020  Havok/script/vm/virtualmachine/lua_impl.inl:279
namespace ns_hkbInternal_hksi_lua_isstring {
namespace hkbInternal
{

struct HksObject
{
    uint32_t t;
    uint32_t pad04;
    void* v;
};

struct CClosure
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* m_env;
    uint64_t unk20;
    uint64_t unk28;
    HksObject m_upvalues[1];
};

namespace hks
{

struct ChunkHeader
{
    uint64_t unk00;
    uint64_t unk08;
};

struct HksGlobal
{
    uint64_t unk00[57];
    HksObject m_registry;
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* alloc_top;
    HksObject* bottom;
};

} // namespace hks

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    uint64_t m_callStack[6];
    hks::ApiStack m_apistack;
    void* pending;
    HksObject globals;
    HksObject m_cEnv;
};

int hksi_lua_isstring(lua_State* s, int index);

} // namespace hkbInternal

// src: PC_PDB_2019 0x141a52020
int hkbInternal::hksi_lua_isstring(hkbInternal::lua_State* s, int index)
{
    const HksObject* obj;
    if (index > -10000)
    {
        if (index > 0)
        {
            HksObject* candidate = s->m_apistack.base + index - 1;
            if (candidate < s->m_apistack.top)
            {
                obj = candidate;
                goto check_type;
            }
        }
        else if (index < 0)
        {
            HksObject* candidate = s->m_apistack.top + index;
            if (candidate >= s->m_apistack.base)
            {
                obj = candidate;
                goto check_type;
            }
        }
        return 0;
    }
    else if (index == -10000)
    {
        obj = &s->m_global->m_registry;
    }
    else if (index == -10002)
    {
        obj = &s->globals;
    }
    else if (index == -10001)
    {
        CClosure* c = (CClosure*)s->m_apistack.base[-1].v;
        void* env = c->m_env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        obj = &s->m_cEnv;
    }
    else
    {
        CClosure* c = (CClosure*)s->m_apistack.base[-1].v;
        obj = &c->m_upvalues[-10003 - index];
    }

check_type:
    if (((obj->t & 0xF) - 3u) <= 1u)
        return 1;
    return 0;
}
}   // namespace ns_hkbInternal_hksi_lua_isstring

// @f4 0x141a52120  Havok/script/vm/virtualmachine/lua_impl.inl:296
namespace ns_hkbInternal_hksi_lua_istable {
// src: PC_PDB_2019 0x141a52120

namespace hkbInternal {

struct HksObject {
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct CClosure {
    uint8_t pad00[0x18];
    void* m_env;
    uint8_t pad20[0x10];
    HksObject m_upvalues[1];
};

struct HksGlobal {
    uint8_t pad00[0x1c8];
    HksObject m_registry;
};

struct ApiStack {
    HksObject* top;
    HksObject* base;
    uint8_t pad10[0x10];
};

struct lua_State {
    uint8_t pad00[0x10];
    HksGlobal* m_global;
    uint8_t pad18[0x30];
    ApiStack m_apistack;
    void* pending;
    HksObject globals;
    HksObject m_cEnv;
};

int hksi_lua_istable(lua_State* s, int index) {
    HksObject* o;
    if (index > -10000) {
        if (index > 0) {
            o = s->m_apistack.base + index - 1;
            if (o >= s->m_apistack.top) {
                goto invalid;
            }
        } else if (index < 0) {
            o = s->m_apistack.top + index;
            if (o < s->m_apistack.base) {
                goto invalid;
            }
        } else {
        invalid:
            return 0;
        }
    } else if (index == -10000) {
        o = &s->m_global->m_registry;
    } else if (index == -10002) {
        o = &s->globals;
    } else if (index == -10001) {
        CClosure* cl = reinterpret_cast<CClosure*>(s->m_apistack.base[-1].v);
        void* env = cl->m_env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        o = &s->m_cEnv;
    } else {
        CClosure* cl = reinterpret_cast<CClosure*>(s->m_apistack.base[-1].v);
        o = &cl->m_upvalues[-10003 - index];
    }
    int t = o->t & 0xF; return t == 5 || t == 0xC;
}

} // namespace hkbInternal
}   // namespace ns_hkbInternal_hksi_lua_istable

// @f4 0x141a521e0  Havok/script/vm/virtualmachine/lua_impl.inl:332
namespace ns_hkbInternal_hksi_lua_isthread {
namespace hkbInternal {

struct HksObject {
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct CClosure {
    uint8_t pad00[0x18];
    void* m_env;
    uint8_t pad20[0x10];
    HksObject m_upvalues[1];
};

struct HksGlobal {
    uint8_t pad00[0x1c8];
    HksObject m_registry;
};

struct ApiStack {
    HksObject* top;
    HksObject* base;
    uint8_t pad10[0x10];
};

struct lua_State {
    uint8_t pad00[0x10];
    HksGlobal* m_global;
    uint8_t pad18[0x30];
    ApiStack m_apistack;
    void* pending;
    HksObject globals;
    HksObject m_cEnv;
};

// Returns non-zero if the Lua stack value at index has Havok Script type tag 8.
// src: PC_PDB_2019 0x141a521e0
int hksi_lua_isthread(lua_State* s, int index) {
    HksObject* o;
    if (index > -10000) {
        if (index > 0) {
            o = s->m_apistack.base + index - 1;
            if (o >= s->m_apistack.top) {
                goto invalid;
            }
        } else if (index < 0) {
            o = s->m_apistack.top + index;
            if (o < s->m_apistack.base) {
                goto invalid;
            }
        } else {
        invalid:
            return 0;
        }
    } else if (index == -10000) {
        o = &s->m_global->m_registry;
    } else if (index == -10002) {
        o = &s->globals;
    } else if (index == -10001) {
        CClosure* cl = reinterpret_cast<CClosure*>(s->m_apistack.base[-1].v);
        void* env = cl->m_env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        o = &s->m_cEnv;
    } else {
        CClosure* cl = reinterpret_cast<CClosure*>(s->m_apistack.base[-1].v);
        o = &cl->m_upvalues[-10003 - index];
    }
    return (static_cast<uint8_t>(o->t) & 0xF) == 8;
}

} // namespace hkbInternal
}   // namespace ns_hkbInternal_hksi_lua_isthread

// @f4 0x141a522d0  Havok/script/vm/virtualmachine/lua_impl.inl:349
namespace ns_hkbInternal_hksi_lua_isuserdata {
struct HksObject {
    uint32_t t;
    uint32_t pad4;
    uint64_t v;
};

struct lua_State {
    uint8_t pad0[0x10];
    uint8_t* reg;
    uint8_t pad18[0x30];
    HksObject* top;
    uint8_t* stack;
    uint8_t pad58[0x18];
    HksObject globals;
    HksObject env;
};

int hkbInternal_hksi_lua_isuserdata(lua_State* s, int index)
{
    const HksObject* obj;
    if (index > (int)0xffffd8f0) {
        if (index > 0) {
            obj = (const HksObject*)(s->stack + ((int64_t)index << 4) - 0x10);
            if ((uint8_t*)obj >= (uint8_t*)s->top) {
                goto fail;
            }
        } else if (index < 0) {
            obj = (const HksObject*)((uint8_t*)s->top + ((int64_t)index << 4));
            if ((uint8_t*)obj < s->stack) {
                goto fail;
            }
        } else {
        fail:
            return 0;
        }
    } else if (index == (int)0xffffd8f0) {
        obj = (const HksObject*)(s->reg + 0x1c8);
    } else if (index == (int)0xffffd8ee) {
        obj = &s->globals;
    } else if (index == (int)0xffffd8ef) {
        uint8_t* slot = s->stack;
        uint8_t* up = *(uint8_t**)(slot - 8);
        uint64_t value = *(uint64_t*)(up + 0x18);
        s->env.t = 5;
        s->env.v = value;
        obj = &s->env;
    } else {
        int64_t off = (int64_t)(int)((int)0xffffd8ed - index);
        uint8_t* slot = s->stack;
        obj = (const HksObject*)(*(uint8_t**)(slot - 8) + ((off + 3) << 4));
    }
    uint32_t t = obj->t & 0xf;
    if (t == 7 || t == 2) {
        return 1;
    }
    return 0;
}
}   // namespace ns_hkbInternal_hksi_lua_isuserdata

// @f4 0x141a52390  Havok/script/vm/virtualmachine/lua_impl.inl:1002
namespace ns_hkbInternal_hksi_lua_lessthan {
namespace hkbInternal {

struct HksObject {
    uint32_t t;
    uint32_t unk04;
    uint64_t v;
};

struct HksClosure {
    uint8_t unk00[0x18];
    uint64_t env;
    uint8_t unk20[0x10];
    HksObject upvalues[1];
};

struct GlobalState {
    uint8_t unk00[0x1c8];
    HksObject registry;
};

struct lua_State {
    uint8_t unk00[0x10];
    GlobalState* global;
    uint8_t unk18[0x30];
    HksObject* top;
    HksObject* base;
    uint8_t unk58[0x18];
    HksObject globals;
    HksObject envCache;
};

int hks_obj_lessthan(lua_State* L, const HksObject* a, const HksObject* b);

}  // namespace hkbInternal

static __forceinline const hkbInternal::HksObject* index2adr(
    hkbInternal::lua_State* L, int idx, int& invalid) {
    if (idx > -10000) {
        if (idx > 0) {
            hkbInternal::HksObject* o = (L->base - 1) + idx;
            if (o < L->top) {
                invalid = 0;
                return o;
            }
            invalid = 1;
            return 0;
        }
        if (idx < 0) {
            hkbInternal::HksObject* o = L->top + idx;
            if (o >= L->base) {
                invalid = 0;
                return o;
            }
            invalid = 1;
            return 0;
        }
        invalid = 1;
        return 0;
    }
    invalid = 0;
    if (idx == -10000) {
        return &L->global->registry;
    }
    if (idx == -10002) {
        return &L->globals;
    }
    if (idx == -10001) {
        hkbInternal::HksClosure* cl = reinterpret_cast<hkbInternal::HksClosure*>(L->base[-1].v);
        uint64_t env = cl->env;
        L->envCache.t = 5;
        L->envCache.v = env;
        return &L->envCache;
    }
    int upIdx = -10003 - idx;
    hkbInternal::HksClosure* cl = reinterpret_cast<hkbInternal::HksClosure*>(L->base[-1].v);
    return &cl->upvalues[upIdx];
}

// src: PC_PDB_2019 0x141a52390
int hksi_lua_cmp(hkbInternal::lua_State* s, int ix1, int ix2) {
    int inv1;
    int inv2;
    const hkbInternal::HksObject* o1 = index2adr(s, ix1, inv1);
    const hkbInternal::HksObject* o2 = index2adr(s, ix2, inv2);
    if (inv1 || inv2) {
        return 0;
    }
    return hkbInternal::hks_obj_lessthan(s, o1, o2);
}
}   // namespace ns_hkbInternal_hksi_lua_lessthan

// @f4 0x141a52530  Havok/script/vm/virtualmachine/lua_impl.inl:1372
namespace ns_hkbInternal_hksi_lua_next {
// src: PC_PDB_2019 0x141a52530

namespace hkbInternal
{
    struct HksTable;
    struct HksClosure;
    struct HksGlobal;
    struct HksObject;

    enum HksObjectType
    {
        HKS_TNIL = 0,
        HKS_TBOOLEAN = 1,
        HKS_TLIGHTUSERDATA = 2,
        HKS_TNUMBER = 3,
        HKS_TSTRING = 4,
        HKS_TTABLE = 5,
        HKS_TFUNCTION = 6,
        HKS_TUSERDATA = 7,
        HKS_TTHREAD = 8,
        HKS_TPROTO = 9,
        HKS_TUPVAL = 10,
        HKS_TINTEGER = 11
    };

    enum
    {
        HKS_REGISTRYINDEX = -10000,
        HKS_ENVIRONINDEX = -10001,
        HKS_GLOBALSINDEX = -10002,
        HKS_UPVALUEINDEX = -10003
    };

    struct HksObject
    {
        HksObjectType type;
        unsigned int  flags;
        union
        {
            HksTable*   h_table;
            HksClosure* h_closure;
            void*       pointer;
        } value;
    };

    struct HksGlobal
    {
        unsigned char m_reserved_000[0x1C8];
        HksObject     registry;
    };

    struct HksClosure
    {
        unsigned char m_reserved_00[0x18];
        HksTable*     m_env;
        unsigned char m_reserved_20[0x10];
        HksObject     m_upvalues[1];
    };

    struct ApiStack
    {
        HksObject* top;
        HksObject* stack;
    };

    struct lua_State
    {
        unsigned char m_reserved_00[0x10];
        HksGlobal*    m_global;
        unsigned char m_reserved_18[0x30];
        ApiStack      m_apistack;
        unsigned char m_reserved_58[0x18];
        HksObject     globals;
        HksObject     m_cEnv;
    };

    void hks_obj_next(lua_State* s, const HksObject* table, HksObject* key, HksObject* value);

    int hksi_lua_next(lua_State* s, int index)
    {
        HksObject* obj;

        if (index > HKS_REGISTRYINDEX)
        {
            if (index > 0)
                obj = s->m_apistack.stack + index - 1;
            else
                obj = &s->m_apistack.top[index];
        }
        else if (index == HKS_REGISTRYINDEX)
        {
            obj = &s->m_global->registry;
        }
        else if (index == HKS_GLOBALSINDEX)
        {
            obj = &s->globals;
        }
        else if (index == HKS_ENVIRONINDEX)
        {
            HksTable* env = s->m_apistack.stack[-1].value.h_closure->m_env;
            s->m_cEnv.type = HKS_TTABLE;
            s->m_cEnv.value.h_table = env;
            obj = &s->m_cEnv;
        }
        else
        {
            int n = HKS_UPVALUEINDEX - index;
            HksClosure* closure = s->m_apistack.stack[-1].value.h_closure;
            obj = &closure->m_upvalues[n];
        }

        HksObject* top = s->m_apistack.top;
        hks_obj_next(s, obj, top - 1, top);
        s->m_apistack.top = top + 1;
        if ((top[-1].type & 0x0F) == 0)
        {
            s->m_apistack.top -= 2;
            return 0;
        }
        return 1;
    }
}
}   // namespace ns_hkbInternal_hksi_lua_next

// @f4 0x141a52620  Havok/script/vm/virtualmachine/lua_impl.inl:1397
namespace ns_hkbInternal_hksi_lua_objlen {
// src: PC_PDB_2019 0x141a52620

namespace hkbInternal {

struct HksObject {
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct CClosure {
    uint8_t pad00[0x18];
    void* m_env;
    uint8_t pad20[0x10];
    HksObject m_upvalues[1];
};

struct HksGlobal {
    uint8_t pad00[0x1c8];
    HksObject m_registry;
};

struct ApiStack {
    HksObject* top;
    HksObject* base;
    uint8_t pad10[0x10];
};

struct lua_State {
    uint8_t pad00[0x10];
    HksGlobal* m_global;
    uint8_t pad18[0x30];
    ApiStack m_apistack;
    void* pending;
    HksObject globals;
    HksObject m_cEnv;
};

extern "C" size_t hkbInternal_hks_obj_objlen(void* s, void* o);

size_t hksi_lua_objlen(lua_State* s, int index) {
    HksObject* o;
    if (index > -10000) {
        if (index > 0) {
            o = s->m_apistack.base + index - 1;
            if (o >= s->m_apistack.top) {
                goto invalid;
            }
        } else if (index < 0) {
            o = s->m_apistack.top + index;
            if (o < s->m_apistack.base) {
                goto invalid;
            }
        } else {
        invalid:
            return 0;
        }
    } else if (index == -10000) {
        o = &s->m_global->m_registry;
    } else if (index == -10002) {
        o = &s->globals;
    } else if (index == -10001) {
        CClosure* cl = reinterpret_cast<CClosure*>(s->m_apistack.base[-1].v);
        void* env = cl->m_env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        o = &s->m_cEnv;
    } else {
        CClosure* cl = reinterpret_cast<CClosure*>(s->m_apistack.base[-1].v);
        o = &cl->m_upvalues[-10003 - index];
    }
    return hkbInternal_hks_obj_objlen(s, o);
}

} // namespace hkbInternal
}   // namespace ns_hkbInternal_hksi_lua_objlen

// @f4 0x141a526e0  Havok/script/vm/virtualmachine/lua_impl.inl:821
namespace ns_hkbInternal_hksi_lua_pop {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal
{
    struct lua_State
    {
        uint8_t unknown000[0x48];
        int64_t unknown048;
    };
}

void hkbInternal_hksi_lua_pop(hkbInternal::lua_State* s, int n)
{
    s->unknown048 += (-(int64_t)n) * 16;
}
}   // namespace ns_hkbInternal_hksi_lua_pop

// @f4 0x141a526f0  Havok/script/vm/virtualmachine/lua_impl.inl:382
namespace ns_hkbInternal_hksi_lua_pushboolean {
struct lua_State;
struct Object2;

struct lua_State
{
    uint8_t pad0[0x48];
    Object2* m48; // +0x48
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};


void* hkbInternal_hksi_lua_pushboolean(lua_State* s, int b)
{
    Object2* value = s->m48;
    s->m48->m0 = 1;
    value->m8 = (b != 0);
    s->m48 = (Object2*)&value->m10;
    return &value->m10;
}
}   // namespace ns_hkbInternal_hksi_lua_pushboolean

// @f4 0x141a52710  Havok/script/vm/virtualmachine/lua_impl.inl:430
namespace ns_hkbInternal_hksi_lua_pushinteger {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace hkbInternal
{
    struct StackValue
    {
        uint32_t type;
        uint8_t unknown004[4];
        float value;
        uint8_t unknown00c[4];
    };

    struct lua_State
    {
        uint8_t unknown000[0x48];
        StackValue* stackTop;
    };
}

void hkbInternal_hksi_lua_pushinteger(hkbInternal::lua_State* s, int n)
{
    hkbInternal::StackValue* value = s->stackTop;
    value->type = 3;
    value->value = static_cast<float>(n);
    s->stackTop = value + 1;
}
}   // namespace ns_hkbInternal_hksi_lua_pushinteger

// @f4 0x141a52730  Havok/script/vm/virtualmachine/lua_impl.inl:446
namespace ns_hkbInternal_hksi_lua_pushlightuserdata {
void hkbInternal_hksi_lua_pushlightuserdata(int64_t s,uint64_t p)
{
  uint32_t *value1;

  value1 = *(uint32_t **)(s + 0x48);
  *(uint64_t *)(value1 + 2) = p;
  *value1 = 2;
  *(uint32_t **)(s + 0x48) = value1 + 4;
  return;
}
}   // namespace ns_hkbInternal_hksi_lua_pushlightuserdata

// @f4 0x141a52750  Havok/script/vm/virtualmachine/lua_impl.inl:478
namespace ns_hkbInternal_hksi_lua_pushlstring {
namespace hkbInternal {

struct HksObj {
    uint32_t t;
    void* v;
};

struct lua_State {
    uint8_t pad00[0x48];
    HksObj* top;
};

extern "C" {
HksObj __fastcall hkbInternal_hks_obj_newlstringhashed(lua_State* s, const char* str, size_t len, uint32_t hash);
}

static __forceinline uint32_t rot32(uint32_t x, uint32_t k) {
    return (x << k) | (x >> (32 - k));
}

static __forceinline uint32_t stringHash_inline(const char* str, size_t len) {
    uint32_t a, b, c;
    a = b = c = 0x6b6f7265u + static_cast<uint32_t>(len);
    size_t n = (len < 31) ? len : 31;

    if (n > 12) {
        a += reinterpret_cast<const uint32_t*>(str)[0];
        b += reinterpret_cast<const uint32_t*>(str)[1];
        c += reinterpret_cast<const uint32_t*>(str)[2];
        a -= c; a ^= rot32(c, 4);  c += b;
        b -= a; b ^= rot32(a, 6);  a += c;
        c -= b; c ^= rot32(b, 8);  b += a;
        a -= c; a ^= rot32(c, 16); c += b;
        b -= a; b ^= rot32(a, 19); a += c;
        c -= b; c ^= rot32(b, 4);  b += a;
        n -= 12;
        str += 12;
    }
    if (n > 12) {
        a += reinterpret_cast<const uint32_t*>(str)[0];
        b += reinterpret_cast<const uint32_t*>(str)[1];
        c += reinterpret_cast<const uint32_t*>(str)[2];
        a -= c; a ^= rot32(c, 4);  c += b;
        b -= a; b ^= rot32(a, 6);  a += c;
        c -= b; c ^= rot32(b, 8);  b += a;
        a -= c; a ^= rot32(c, 16); c += b;
        b -= a; b ^= rot32(a, 19); a += c;
        c -= b; c ^= rot32(b, 4);  b += a;
        n -= 12;
        str += 12;
    }

    const uint8_t* k8 = reinterpret_cast<const uint8_t*>(str);
    const uint32_t* k = reinterpret_cast<const uint32_t*>(str);
    switch (n) {
        case 12: c += k[2]; b += k[1]; a += k[0]; break;
        case 11: c += static_cast<uint32_t>(k8[10]) << 8;
        case 10: c += static_cast<uint32_t>(k8[9]) << 16;
        case 9:  c += static_cast<uint32_t>(k8[8]) << 24;
        case 8:  b += k[1]; a += k[0]; break;
        case 7:  b += static_cast<uint32_t>(k8[6]) << 8;
        case 6:  b += static_cast<uint32_t>(k8[5]) << 16;
        case 5:  b += static_cast<uint32_t>(k8[4]) << 24;
        case 4:  a += k[0]; break;
        case 3:  a += static_cast<uint32_t>(k8[2]) << 8;
        case 2:  a += static_cast<uint32_t>(k8[1]) << 16;
        case 1:  a += static_cast<uint32_t>(k8[0]) << 24; break;
        case 0:  return c;
    }

    c ^= b; c -= rot32(b, 14);
    a ^= c; a -= rot32(c, 11);
    b ^= a; b -= rot32(a, 25);
    c ^= b; c -= rot32(b, 16);
    a ^= c; a -= rot32(c, 4);
    b ^= a; b -= rot32(a, 14);
    c ^= b; c -= rot32(b, 24);
    return c;
}

// Hashes and interns a length-delimited string and pushes it onto the Lua stack.
// src: PC_PDB_2019 0x141a52750
void hksi_lua_pushlstring(lua_State* s, const char* str, size_t l) {
    HksObj obj = hkbInternal_hks_obj_newlstringhashed(s, str, l, stringHash_inline(str, l));
    HksObj* top = s->top;
    *top = obj;
    s->top = top + 1;
}

} // namespace hkbInternal
}   // namespace ns_hkbInternal_hksi_lua_pushlstring

// @f4 0x141a529d0  Havok/script/vm/virtualmachine/lua_impl.inl:462
namespace ns_hkbInternal_hksi_lua_pushlstring_forceinlined {
namespace hkbInternal {

struct HksObj {
    uint32_t t;
    void* v;
};

struct lua_State {
    uint8_t pad00[0x48];
    HksObj* top;
};

extern "C" {
HksObj __fastcall hkbInternal_hks_obj_newlstringhashed(lua_State* s, const char* str, size_t len, uint32_t hash);
}

static __forceinline uint32_t rot32(uint32_t x, uint32_t k) {
    return (x << k) | (x >> (32 - k));
}

static __forceinline uint32_t stringHash_inline(const char* str, size_t len) {
    uint32_t a, b, c;
    a = b = c = 0x6b6f7265u + static_cast<uint32_t>(len);
    size_t n = (len < 31) ? len : 31;

    if (n > 12) {
        a += reinterpret_cast<const uint32_t*>(str)[0];
        b += reinterpret_cast<const uint32_t*>(str)[1];
        c += reinterpret_cast<const uint32_t*>(str)[2];
        a -= c; a ^= rot32(c, 4);  c += b;
        b -= a; b ^= rot32(a, 6);  a += c;
        c -= b; c ^= rot32(b, 8);  b += a;
        a -= c; a ^= rot32(c, 16); c += b;
        b -= a; b ^= rot32(a, 19); a += c;
        c -= b; c ^= rot32(b, 4);  b += a;
        n -= 12;
        str += 12;
    }
    if (n > 12) {
        a += reinterpret_cast<const uint32_t*>(str)[0];
        b += reinterpret_cast<const uint32_t*>(str)[1];
        c += reinterpret_cast<const uint32_t*>(str)[2];
        a -= c; a ^= rot32(c, 4);  c += b;
        b -= a; b ^= rot32(a, 6);  a += c;
        c -= b; c ^= rot32(b, 8);  b += a;
        a -= c; a ^= rot32(c, 16); c += b;
        b -= a; b ^= rot32(a, 19); a += c;
        c -= b; c ^= rot32(b, 4);  b += a;
        n -= 12;
        str += 12;
    }

    const uint8_t* k8 = reinterpret_cast<const uint8_t*>(str);
    const uint32_t* k = reinterpret_cast<const uint32_t*>(str);
    switch (n) {
        case 12: c += k[2]; b += k[1]; a += k[0]; break;
        case 11: c += static_cast<uint32_t>(k8[10]) << 8;
        case 10: c += static_cast<uint32_t>(k8[9]) << 16;
        case 9:  c += static_cast<uint32_t>(k8[8]) << 24;
        case 8:  b += k[1]; a += k[0]; break;
        case 7:  b += static_cast<uint32_t>(k8[6]) << 8;
        case 6:  b += static_cast<uint32_t>(k8[5]) << 16;
        case 5:  b += static_cast<uint32_t>(k8[4]) << 24;
        case 4:  a += k[0]; break;
        case 3:  a += static_cast<uint32_t>(k8[2]) << 8;
        case 2:  a += static_cast<uint32_t>(k8[1]) << 16;
        case 1:  a += static_cast<uint32_t>(k8[0]) << 24; break;
        case 0:  return c;
    }

    c ^= b; c -= rot32(b, 14);
    a ^= c; a -= rot32(c, 11);
    b ^= a; b -= rot32(a, 25);
    c ^= b; c -= rot32(b, 16);
    a ^= c; a -= rot32(c, 4);
    b ^= a; b -= rot32(a, 14);
    c ^= b; c -= rot32(b, 24);
    return c;
}

// Hashes and interns a length-delimited string and pushes it onto the Lua stack.
// src: PC_PDB_2019 0x141a529d0
void lua_pushlstring_forceinlined(lua_State* s, const char* str, size_t l) {
    HksObj obj = hkbInternal_hks_obj_newlstringhashed(s, str, l, stringHash_inline(str, l));
    HksObj* top = s->top;
    *top = obj;
    s->top = top + 1;
}

} // namespace hkbInternal
}   // namespace ns_hkbInternal_hksi_lua_pushlstring_forceinlined

// @f4 0x141a52cf0  Havok/script/vm/virtualmachine/lua_impl.inl:836
namespace ns_hkbInternal_hksi_lua_pushvalue {
namespace hkbInternal {

struct HksObject {
    uint32_t t;
    uint32_t pad;
    union {
        void* ptr;
        uint64_t raw;
    } v;
};

struct CClosure {
    uint8_t pad0[0x18];
    void* m_env;
    uint8_t pad1[0x10];
    HksObject m_upvalues[1];
};

namespace hks {

struct HksGlobal {
    uint8_t pad0[0x1c8];
    HksObject m_registry;
};

struct ApiStack {
    HksObject* top;
    HksObject* base;
    HksObject* bottom;
    HksObject* end;
};

} // namespace hks

struct lua_State {
    uint8_t pad0[0x10];
    hks::HksGlobal* m_global;
    uint8_t pad1[0x30];
    hks::ApiStack m_apistack;
    uint8_t pad2[0x08];
    HksObject globals;
    HksObject m_cEnv;
};

// src: PC_PDB_2019 0x141a52cf0
void hksi_lua_pushvalue(lua_State* s, int index) {
    HksObject* obj;
    if (index > -10000) {
        if (index > 0) {
            obj = s->m_apistack.base + index - 1;
        } else {
            obj = s->m_apistack.top + index;
        }
    } else {
        if (index == -10000) {
            obj = &s->m_global->m_registry;
        } else if (index == -10002) {
            obj = &s->globals;
        } else if (index == -10001) {
            CClosure* cl = reinterpret_cast<CClosure*>(s->m_apistack.base[-1].v.ptr);
            void* env = cl->m_env;
            s->m_cEnv.t = 5;
            s->m_cEnv.v.ptr = env;
            obj = &s->m_cEnv;
        } else {
            CClosure* cl = reinterpret_cast<CClosure*>(s->m_apistack.base[-1].v.ptr);
            obj = &cl->m_upvalues[-10003 - index];
        }
    }

    HksObject* top = s->m_apistack.top;
    *top = *obj;
    s->m_apistack.top = top + 1;
}

} // namespace hkbInternal
}   // namespace ns_hkbInternal_hksi_lua_pushvalue

// @f4 0x141a52da0  Havok/script/vm/virtualmachine/lua_impl.inl:1040
namespace ns_hkbInternal_hksi_lua_rawequal {
namespace hkbInternal {

struct HksObject {
    uint32_t t;
    uint32_t unk04;
    uint64_t v;
};

struct HksClosure {
    uint8_t unk00[0x18];
    uint64_t env;
    uint8_t unk20[0x10];
    HksObject upvalues[1];
};

struct GlobalState {
    uint8_t unk00[0x1c8];
    HksObject registry;
};

struct lua_State {
    uint8_t unk00[0x10];
    GlobalState* global;
    uint8_t unk18[0x30];
    HksObject* top;
    HksObject* base;
    uint8_t unk58[0x18];
    HksObject globals;
    HksObject envCache;
};

int hks_obj_rawequal(lua_State* L, const HksObject* a, const HksObject* b);

}  // namespace hkbInternal

static __forceinline const hkbInternal::HksObject* index2adr(
    hkbInternal::lua_State* L, int idx, int& invalid) {
    if (idx > -10000) {
        if (idx > 0) {
            hkbInternal::HksObject* o = (L->base - 1) + idx;
            if (o < L->top) {
                invalid = 0;
                return o;
            }
            invalid = 1;
            return 0;
        }
        if (idx < 0) {
            hkbInternal::HksObject* o = L->top + idx;
            if (o >= L->base) {
                invalid = 0;
                return o;
            }
            invalid = 1;
            return 0;
        }
        invalid = 1;
        return 0;
    }
    invalid = 0;
    if (idx == -10000) {
        return &L->global->registry;
    }
    if (idx == -10002) {
        return &L->globals;
    }
    if (idx == -10001) {
        hkbInternal::HksClosure* cl = reinterpret_cast<hkbInternal::HksClosure*>(L->base[-1].v);
        uint64_t env = cl->env;
        L->envCache.t = 5;
        L->envCache.v = env;
        return &L->envCache;
    }
    int upIdx = -10003 - idx;
    hkbInternal::HksClosure* cl = reinterpret_cast<hkbInternal::HksClosure*>(L->base[-1].v);
    return &cl->upvalues[upIdx];
}

// src: PC_PDB_2019 0x141a52da0
int hksi_lua_cmp(hkbInternal::lua_State* s, int ix1, int ix2) {
    int inv1;
    int inv2;
    const hkbInternal::HksObject* o1 = index2adr(s, ix1, inv1);
    const hkbInternal::HksObject* o2 = index2adr(s, ix2, inv2);
    if (inv1 || inv2) {
        return 0;
    }
    return hkbInternal::hks_obj_rawequal(s, o1, o2);
}
}   // namespace ns_hkbInternal_hksi_lua_rawequal

// @f4 0x141a52f40  Havok/script/vm/virtualmachine/lua_impl.inl:1275
namespace ns_hkbInternal_hksi_lua_rawget {
struct HksObject
{
    uint32_t value;
    uint32_t type;
    uint64_t data;
};

struct lua_State
{
    uint8_t pad00[0x10];
    void* m_global;
    uint8_t pad18[0x30];
    HksObject* data48;
    HksObject* data50;
    uint8_t pad58[0x18];
    uint32_t special;
    uint8_t pad5c[4];
    uint64_t pad60;
    uint64_t pad68;
    uint64_t pad70;
    uint64_t pad78;
    uint64_t pad80;
    uint64_t pad88;
};

void hkbInternal_hks_obj_rawget(lua_State* s, const HksObject* entry, const HksObject* end, const HksObject* aEnd2);

// src: PC_PDB_2019 0x141a52f40
void hksi_lua_rawget(lua_State* s, int index)
{
    const HksObject* entry;

    if (index > -10000)
    {
        if (index > 0)
            entry = (const HksObject*)((uint8_t*)s->data50 + ((int64_t)index * 16 - 16));
        else
            entry = (const HksObject*)((uint8_t*)s->data48 + ((int64_t)index * 16));
    }
    else if (index == -10000)
        entry = (const HksObject*)((uint8_t*)s->m_global + 0x1c8);
    else if (index == -10002)
        entry = (const HksObject*)((uint8_t*)s + 0x70);
    else if (index == -10001)
    {
        HksObject* source = s->data50;
        void* prior = *(void**)((uint8_t*)source - 8);
        uint64_t value = *(uint64_t*)((uint8_t*)prior + 0x18);
        *(uint32_t*)((uint8_t*)s + 0x80) = 5;
        *(uint64_t*)((uint8_t*)s + 0x88) = value;
        entry = (const HksObject*)((uint8_t*)s + 0x80);
    }
    else
    {
        int adjusted = -10003 - index;
        int64_t offset = (int64_t)adjusted + 3;
        HksObject* base = s->data50;
        void* origin = *(void**)((uint8_t*)base - 8);
        entry = (const HksObject*)((uint8_t*)origin + (offset * 16));
    }

    const HksObject* end = s->data48 - 1;
    const HksObject* top = s->data48 - 1;
    hkbInternal_hks_obj_rawget(s, entry, end, top);
}
}   // namespace ns_hkbInternal_hksi_lua_rawget

// @f4 0x141a530b0  Havok/script/vm/virtualmachine/lua_impl.inl:1290
namespace ns_hkbInternal_hksi_lua_rawgeti {
// Stand-in types: only the members this function touches.
namespace hkbInternal
{
    struct HksObject
    {
        unsigned int t;
        union
        {
            void* ptr;
            struct HksTable* table;
        } v;
    };

    namespace hks
    {
        struct HksGlobal
        {
            char pad0[0x1c8];
            HksObject m_registry;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
        };

        struct cclosure
        {
            char pad0[0x18];
            HksTable* m_env;
            char pad20[0x10];
            HksObject m_upvalues[1];
        };
    }

    struct lua_State
    {
        char pad0[0x10];
        hks::HksGlobal* m_global;
        char pad18[0x30];
        hks::ApiStack m_apistack;
        char pad58[0x18];
        HksObject globals;
        HksObject m_cEnv;
    };

    void hks_obj_rawgeti(lua_State* s, const HksObject* t, int n, HksObject* result);

    // src: PC_PDB_2019 0x141a530b0
    // Pushes t[n] for the table at the given stack or pseudo index, without metamethods.
    void hksi_lua_rawgeti(lua_State* s, int index, int n)
    {
        const HksObject* t;
        if (index > -10000)
        {
            if (index > 0)
                t = s->m_apistack.base + index - 1;
            else
                t = s->m_apistack.top + index;
        }
        else if (index == -10000)
        {
            t = &s->m_global->m_registry;
        }
        else if (index == -10002)
        {
            t = &s->globals;
        }
        else if (index == -10001)
        {
            HksTable* pEnv = ((hks::cclosure*)s->m_apistack.base[-1].v.ptr)->m_env;
            s->m_cEnv.t = 5;
            s->m_cEnv.v.table = pEnv;
            t = &s->m_cEnv;
        }
        else
        {
            hks::cclosure* pFunc = (hks::cclosure*)s->m_apistack.base[-1].v.ptr;
            t = &pFunc->m_upvalues[-10003 - index];
        }
        HksObject* top = s->m_apistack.top;
        hks_obj_rawgeti(s, t, n, top);
        s->m_apistack.top = top + 1;
    }
}
}   // namespace ns_hkbInternal_hksi_lua_rawgeti

// @f4 0x141a53170  Havok/script/vm/virtualmachine/lua_impl.inl:1415
namespace ns_hkbInternal_hksi_lua_rawlength {
// src: PC_PDB_2019 0x141a53170

namespace hkbInternal {

struct HksObject {
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct CClosure {
    uint8_t pad00[0x18];
    void* m_env;
    uint8_t pad20[0x10];
    HksObject m_upvalues[1];
};

struct HksGlobal {
    uint8_t pad00[0x1c8];
    HksObject m_registry;
};

struct ApiStack {
    HksObject* top;
    HksObject* base;
    uint8_t pad10[0x10];
};

struct lua_State {
    uint8_t pad00[0x10];
    HksGlobal* m_global;
    uint8_t pad18[0x30];
    ApiStack m_apistack;
    void* pending;
    HksObject globals;
    HksObject m_cEnv;
};

extern "C" size_t hkbInternal_hks_obj_rawlength(void* s, void* o);

size_t hksi_lua_rawlength(lua_State* s, int index) {
    HksObject* o;
    if (index > -10000) {
        if (index > 0) {
            o = s->m_apistack.base + index - 1;
        } else {
            o = s->m_apistack.top + index;
        }
    } else if (index == -10000) {
        o = &s->m_global->m_registry;
    } else if (index == -10002) {
        o = &s->globals;
    } else if (index == -10001) {
        CClosure* cl = reinterpret_cast<CClosure*>(s->m_apistack.base[-1].v);
        void* env = cl->m_env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        o = &s->m_cEnv;
    } else {
        CClosure* cl = reinterpret_cast<CClosure*>(s->m_apistack.base[-1].v);
        o = &cl->m_upvalues[-10003 - index];
    }
    return hkbInternal_hks_obj_rawlength(s, o);
}

} // namespace hkbInternal
}   // namespace ns_hkbInternal_hksi_lua_rawlength

// @f4 0x141a53220  Havok/script/vm/virtualmachine/lua_impl.inl:1307
namespace ns_hkbInternal_hksi_lua_rawset {
namespace hkbInternal {

struct HksObject
{
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct HksGlobal
{
    char pad[0x1c8];
    HksObject registry;     // 0x1c8
};

struct Closure
{
    char pad[0x18];
    void* env;              // 0x18
};

struct lua_State
{
    char header[0x10];
    HksGlobal* m_global;    // 0x10
    char callStack[0x48 - 0x18];
    HksObject* top;         // 0x48
    HksObject* base;        // 0x50
    char pad[0x70 - 0x58];
    HksObject globals;      // 0x70
    HksObject m_cEnv;       // 0x80
};

void hks_obj_rawset(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

// src: PC_PDB_2019 0x141a53220
void hksi_lua_rawset(lua_State* s, int index)
{
    HksObject* t;
    if (index > -10000)
    {
        if (index > 0)
            t = s->base + index - 1;
        else
            t = s->top + index;
    }
    else if (index == -10000)
        t = &s->m_global->registry;
    else if (index == -10002)
        t = &s->globals;
    else if (index == -10001)
    {
        Closure* c = (Closure*)s->base[-1].v;
        void* env = c->env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        t = &s->m_cEnv;
    }
    else
        {
        int n = -10003 - index;
        t = (HksObject*)s->base[-1].v + n + 3;
    }
    hks_obj_rawset(s, t, s->top - 2, s->top - 1);
    s->top -= 2;
}

}
}   // namespace ns_hkbInternal_hksi_lua_rawset

// @f4 0x141a532d0  Havok/script/vm/virtualmachine/lua_impl.inl:1362
namespace ns_hkbInternal_hksi_lua_rawset_array {
namespace hkbInternal {

struct HksObject
{
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct HksGlobal
{
    char pad[0x1c8];
    HksObject registry;     // 0x1c8
};

struct Closure
{
    char pad[0x18];
    void* env;              // 0x18
};

struct lua_State
{
    char header[0x10];
    HksGlobal* m_global;    // 0x10
    char callStack[0x48 - 0x18];
    HksObject* top;         // 0x48
    HksObject* base;        // 0x50
    char pad[0x70 - 0x58];
    HksObject globals;      // 0x70
    HksObject m_cEnv;       // 0x80
};

void hks_obj_rawset_array(lua_State* s, const HksObject* table, int arrayIndex, const HksObject* value);

// src: PC_PDB_2019 0x141a532d0
void hksi_lua_rawset_array(lua_State* s, int index, int arrayIndex)
{
    HksObject* t;
    if (index > -10000)
    {
        if (index > 0)
            t = s->base + index - 1;
        else
            t = s->top + index;
    }
    else if (index == -10000)
        t = &s->m_global->registry;
    else if (index == -10002)
        t = &s->globals;
    else if (index == -10001)
    {
        Closure* c = (Closure*)s->base[-1].v;
        void* env = c->env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        t = &s->m_cEnv;
    }
    else
        {
        int n = -10003 - index;
        t = (HksObject*)s->base[-1].v + n + 3;
    }
    hks_obj_rawset_array(s, t, arrayIndex, s->top - 1);
    s->top -= 1;
}

}
}   // namespace ns_hkbInternal_hksi_lua_rawset_array

// @f4 0x141a53380  Havok/script/vm/virtualmachine/lua_impl.inl:1353
namespace ns_hkbInternal_hksi_lua_rawset_array_lud {
// src: PC_PDB_2019 (Havok Script internals). Stand-in types: only the members this function touches.
namespace hkbInternal
{
    struct HksObject
    {
        unsigned int t;
        union
        {
            void* ptr;
            struct HksTable* table;
        } v;
    };

    namespace hks
    {
        struct HksGlobal
        {
            char pad0[0x1c8];
            HksObject m_registry;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
        };

        struct cclosure
        {
            char pad0[0x18];
            HksTable* m_env;
            char pad20[0x10];
            HksObject m_upvalues[1];
        };
    }

    struct lua_State
    {
        char pad0[0x10];
        hks::HksGlobal* m_global;
        char pad18[0x30];
        hks::ApiStack m_apistack;
        char pad58[0x18];
        HksObject globals;
        HksObject m_cEnv;
    };

    void hks_obj_rawset_array(lua_State* s, const HksObject* t, int n, const HksObject* v);

    // src: PC_PDB_2019 (hkbInternal::hksi_lua_rawset_array_lud)
    // Stores a light userdata as t[n] in the array part of the table at the given stack or pseudo index, without
    // metamethods.
    void hksi_lua_rawset_array_lud(lua_State* s, int index, int arrayIndex, void* value)
    {
        const HksObject* t;
        if (index > -10000)
        {
            if (index > 0)
                t = s->m_apistack.base + index - 1;
            else
                t = s->m_apistack.top + index;
        }
        else if (index == -10000)
        {
            t = &s->m_global->m_registry;
        }
        else if (index == -10002)
        {
            t = &s->globals;
        }
        else if (index == -10001)
        {
            HksTable* pEnv = ((hks::cclosure*)s->m_apistack.base[-1].v.ptr)->m_env;
            s->m_cEnv.t = 5;
            s->m_cEnv.v.table = pEnv;
            t = &s->m_cEnv;
        }
        else
        {
            hks::cclosure* pFunc = (hks::cclosure*)s->m_apistack.base[-1].v.ptr;
            t = &pFunc->m_upvalues[-10003 - index];
        }
        HksObject valueObject;
        valueObject.t = 2;
        valueObject.v.ptr = value;
        hks_obj_rawset_array(s, t, arrayIndex, &valueObject);
    }
}
}   // namespace ns_hkbInternal_hksi_lua_rawset_array_lud

// @f4 0x141a53430  Havok/script/vm/virtualmachine/lua_impl.inl:1325
namespace ns_hkbInternal_hksi_lua_rawseti {
namespace hkbInternal {

struct HksObject
{
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct HksGlobal
{
    char pad[0x1c8];
    HksObject registry;     // 0x1c8
};

struct Closure
{
    char pad[0x18];
    void* env;              // 0x18
};

struct lua_State
{
    char header[0x10];
    HksGlobal* m_global;    // 0x10
    char callStack[0x48 - 0x18];
    HksObject* top;         // 0x48
    HksObject* base;        // 0x50
    char pad[0x70 - 0x58];
    HksObject globals;      // 0x70
    HksObject m_cEnv;       // 0x80
};

void hks_obj_rawseti(lua_State* s, const HksObject* table, int n, const HksObject* value);

// src: PC_PDB_2019 0x141a53430
void hksi_lua_rawseti(lua_State* s, int index, int n)
{
    HksObject* t;
    if (index > -10000)
    {
        if (index > 0)
            t = s->base + index - 1;
        else
            t = s->top + index;
    }
    else if (index == -10000)
        t = &s->m_global->registry;
    else if (index == -10002)
        t = &s->globals;
    else if (index == -10001)
    {
        Closure* c = (Closure*)s->base[-1].v;
        void* env = c->env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        t = &s->m_cEnv;
    }
    else
        {
        int n = -10003 - index;
        t = (HksObject*)s->base[-1].v + n + 3;
    }
    hks_obj_rawseti(s, t, n, s->top - 1);
    s->top -= 1;
}

}
}   // namespace ns_hkbInternal_hksi_lua_rawseti

// @f4 0x141a534e0  Havok/script/vm/virtualmachine/lua_impl.inl:854
namespace ns_hkbInternal_hksi_lua_remove {
namespace hkbInternal
{
struct hksInstruction;

union HksValue
{
    void* ptr;
};

struct HksObject
{
    unsigned t;
    HksValue v;
};

namespace hks
{
struct GenericChunkHeader
{
    uintptr_t flags;
};

struct ChunkHeader : GenericChunkHeader
{
    ChunkHeader* next;
};

struct HksGlobal;

class CallStack
{
public:
    struct ActivationRecord;
    ActivationRecord* m_records;
    ActivationRecord* m_lastrecord;
    ActivationRecord* m_current;
    const hksInstruction* m_current_lua_pc;
    const hksInstruction* m_hook_return_addr;
    int m_hook_level;
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
};
}

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

// Inferred helper name. A depth of one denotes the topmost value.
static inline int stackDepthAtIndex(lua_State* s, int index)
{
    if (index > 0)
        index = index - static_cast<int>(s->m_apistack.top - s->m_apistack.base) - 1;
    return -index;
}

// src: PC_PDB_2019 0x141a534e0
void hksi_lua_remove(lua_State* s, int index)
{
    HksObject* top = s->m_apistack.top;
    const int depth = stackDepthAtIndex(s, index);
    for (ptrdiff_t i = -depth; i < 0; ++i)
        top[i] = top[i + 1];
    s->m_apistack.top = top - 1;
}
}
}   // namespace ns_hkbInternal_hksi_lua_remove

// @f4 0x141a53550  Havok/script/vm/virtualmachine/lua_impl.inl:948
namespace ns_hkbInternal_hksi_lua_replace {
// src: PC_PDB_2019 0x141a53550

struct lua_State;
struct GCObject;
struct Table;

struct HksObject {
    int tt;
    int pad;
    union {
        GCObject* gc;
        void* p;
        double n;
        int b;
    } value;
};

struct CClosure {
    uint64_t unk00[3];
    Table* env;          // +0x18
    uint64_t unk20[2];
    HksObject upvalue[1];   // +0x30
};

struct CallInfo {
    uint64_t unk00[3];   // 24 bytes (0x18)
};

struct global_State {
    uint64_t unk00[57];
    HksObject l_registry;   // +0x1c8
    uint64_t unk1d8[5];
    Table* gt_unused;    // +0x200 (actually mainthread or something at +0x200)
};

struct lua_State {
    uint64_t unk00[2];
    global_State* l_G;   // +0x10
    CallInfo* base_ci;   // +0x18
    uint64_t unk20;
    CallInfo* ci;        // +0x28
    uint64_t unk30[3];
    HksObject* top;         // +0x48
    HksObject* base;        // +0x50
    uint64_t unk58[3];
    HksObject l_gt;         // +0x70
    HksObject env;          // +0x80
};

void hkbInternal_hksi_lua_pushlstring(lua_State* L, const char* msg, int len);
void hkbInternal_hksi_lua_error(lua_State* L);
void hkbInternal_hks_obj_gc_write_barrier(lua_State* L, void* p, HksObject* top);

void hkbInternal_hksi_lua_replace(lua_State* s, int index) {
    HksObject* o;
    if (index == -10001) {
        if ((int)(s->ci - s->base_ci) < 0) {
            hkbInternal_hksi_lua_pushlstring(s, "no calling environment", 0x16);
            hkbInternal_hksi_lua_error(s);
        }
        CClosure* func = reinterpret_cast<CClosure*>(s->base[-1].value.gc);
        Table* env = func->env;
        o = &s->env;
        o->tt = 5;
        s->env.value.gc = reinterpret_cast<GCObject*>(env);
    } else if (index > -10000) {
        if (index > 0) {
            o = s->base + index - 1;
        } else {
            o = s->top + index;
        }
    } else if (index == -10000) {
        o = &s->l_G->l_registry;
    } else if (index == -10002) {
        o = &s->l_gt;
    } else {
        CClosure* func = reinterpret_cast<CClosure*>(s->base[-1].value.gc);
        o = &func->upvalue[(-10002 - index) - 1];
    }

    HksObject* top = s->top - 1;
    *o = *top;
    if (index <= -10000) {
        if (index == -10000) {
            hkbInternal_hks_obj_gc_write_barrier(s, s->l_G->gt_unused, top);
        } else if (index == -10002) {
            hkbInternal_hks_obj_gc_write_barrier(s, s, top);
        } else if (index == -10001) {
            CClosure* func = reinterpret_cast<CClosure*>(s->base[-1].value.gc);
            func->env = reinterpret_cast<Table*>(top->value.gc);
            hkbInternal_hks_obj_gc_write_barrier(s, func, top);
        } else {
            hkbInternal_hks_obj_gc_write_barrier(s, s->base[-1].value.gc, top);
        }
    }
    s->top = top;
}
}   // namespace ns_hkbInternal_hksi_lua_replace

// @f4 0x141a536b0  Havok/script/vm/virtualmachine/lua_impl.inl:1084
namespace ns_hkbInternal_hksi_lua_setfenv {
namespace hkbInternal
{
struct lua_State;

namespace hks
{
struct cclosure;
struct HashTable;
class UpValue;
}

enum HksObjectType
{
    HKS_TTABLE = 5  // src: reasoned from the environment table tag
};

union HksValue
{
    hks::cclosure* cClosure;
    hks::HashTable* table;
};

struct HksObject
{
    HksObjectType type;
    HksValue value;
};

namespace hks
{
class ChunkHeader
{
    uint64_t m_unknown00;
    uint64_t m_unknown08;
};

struct cclosure : ChunkHeader
{
    int (*function)(lua_State*);
    HashTable* environment;
    const char* name;
    unsigned int upvalueCount;
    HksObject upvalues[1];
};

struct HksGlobal
{
    // src: registry position inferred from pseudo-index access
    uint64_t m_unknown000;
    uint64_t m_unknown008;
    uint64_t m_unknown010;
    uint64_t m_unknown018;
    uint64_t m_unknown020;
    uint64_t m_unknown028;
    uint64_t m_unknown030;
    uint64_t m_unknown038;
    uint64_t m_unknown040;
    uint64_t m_unknown048;
    uint64_t m_unknown050;
    uint64_t m_unknown058;
    uint64_t m_unknown060;
    uint64_t m_unknown068;
    uint64_t m_unknown070;
    uint64_t m_unknown078;
    uint64_t m_unknown080;
    uint64_t m_unknown088;
    uint64_t m_unknown090;
    uint64_t m_unknown098;
    uint64_t m_unknown0a0;
    uint64_t m_unknown0a8;
    uint64_t m_unknown0b0;
    uint64_t m_unknown0b8;
    uint64_t m_unknown0c0;
    uint64_t m_unknown0c8;
    uint64_t m_unknown0d0;
    uint64_t m_unknown0d8;
    uint64_t m_unknown0e0;
    uint64_t m_unknown0e8;
    uint64_t m_unknown0f0;
    uint64_t m_unknown0f8;
    uint64_t m_unknown100;
    uint64_t m_unknown108;
    uint64_t m_unknown110;
    uint64_t m_unknown118;
    uint64_t m_unknown120;
    uint64_t m_unknown128;
    uint64_t m_unknown130;
    uint64_t m_unknown138;
    uint64_t m_unknown140;
    uint64_t m_unknown148;
    uint64_t m_unknown150;
    uint64_t m_unknown158;
    uint64_t m_unknown160;
    uint64_t m_unknown168;
    uint64_t m_unknown170;
    uint64_t m_unknown178;
    uint64_t m_unknown180;
    uint64_t m_unknown188;
    uint64_t m_unknown190;
    uint64_t m_unknown198;
    uint64_t m_unknown1a0;
    uint64_t m_unknown1a8;
    uint64_t m_unknown1b0;
    uint64_t m_unknown1b8;
    uint64_t m_unknown1c0;
    HksObject registry;
};

class CallStack
{
    uint64_t m_unknown00;
    uint64_t m_unknown08;
    uint64_t m_unknown10;
    uint64_t m_unknown18;
    uint64_t m_unknown20;
    uint64_t m_unknown28;
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* limit;
    HksObject* stack;
};
}

struct lua_State : hks::ChunkHeader  // src: PC_PDB_2019 0x141a536b0
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
    hks::UpValue* pending;
    HksObject globals;
    HksObject m_cEnv;
};

enum LuaPseudoIndex
{
    LUA_REGISTRYINDEX = -10000,
    LUA_ENVIRONINDEX = -10001,
    LUA_GLOBALSINDEX = -10002,
    LUA_FIRSTUPVALUEINDEX = LUA_GLOBALSINDEX - 1
};

int hks_obj_setfenv(lua_State* s, const HksObject* object, const HksObject* environment);
int hksi_lua_setfenv(lua_State* s, int index);
}

// src: PC_PDB_2019 0x141a536b0
int hkbInternal::hksi_lua_setfenv(lua_State* s, int index)
{
    const HksObject* object;
    int result;
    if (index > LUA_REGISTRYINDEX) {
        if (index > 0) {
            object = s->m_apistack.base + (static_cast<ptrdiff_t>(index) - 1);
            if (object >= s->m_apistack.top)
                goto invalidIndex;
            goto setEnvironment;
        }
        if (index < 0) {
            object = s->m_apistack.top + index;
            if (object >= s->m_apistack.base)
                goto setEnvironment;
        }

    invalidIndex:
        result = 0;
        goto popEnvironment;
    }

    if (index == LUA_REGISTRYINDEX) {
        object = &s->m_global->registry;
    } else if (index == LUA_GLOBALSINDEX) {
        object = &s->globals;
    } else if (index == LUA_ENVIRONINDEX) {
        HksObject* base = s->m_apistack.base;
        hks::HashTable* table = base[-1].value.cClosure->environment;
        s->m_cEnv.type = HKS_TTABLE;
        s->m_cEnv.value.table = table;
        object = &s->m_cEnv;
    } else {
        int upvalue = LUA_FIRSTUPVALUEINDEX - index;
        object = &s->m_apistack.base[-1].value.cClosure->upvalues[upvalue];
    }

setEnvironment:
    result = hks_obj_setfenv(s, object, s->m_apistack.top - 1);
popEnvironment:
    --s->m_apistack.top;
    return result;
}
}   // namespace ns_hkbInternal_hksi_lua_setfenv

// @f4 0x141a53780  Havok/script/vm/virtualmachine/lua_impl.inl:1145
namespace ns_hkbInternal_hksi_lua_setfield {
// src: PC_PDB_2019 0x141a53780
namespace hkbInternal {

struct lua_State;

struct HksObject
{
    unsigned int t;
    unsigned int pad04;
    void* v;
};

namespace hks {
struct CallStack
{
    void growApiStack(lua_State* s, int size);
    char data[0x30];
};
}

struct lua_State
{
    char pad00[0x18];
    hks::CallStack m_callStack;    // +0x18
    HksObject* m_top;              // +0x48
    HksObject* m_base;             // +0x50
    HksObject* m_alloc_top;        // +0x58
};

void hksi_lua_pushlstring(lua_State* s, const char* str, size_t l);
void hksi_lua_settable(lua_State* s, int index);

enum { LUA_REGISTRYINDEX = -10000 };

void hksi_lua_setfield(lua_State* s, int index, const char* k)
{
    if (s->m_top + 2 > s->m_alloc_top)
        s->m_callStack.growApiStack(s, 2);
    if (k == 0)
    {
        HksObject* top = s->m_top;
        top->t = 0;
        s->m_top = top + 1;
    }
    else
        hksi_lua_pushlstring(s, k, strlen(k));
    HksObject* top = s->m_top;
    HksObject* p = top - 1;
    HksObject tmp = *p;
    *p = p[-1];
    p[-1] = tmp;
    s->m_top = top;
    hksi_lua_settable(s, index - (index > LUA_REGISTRYINDEX && index < 0));
}

}
}   // namespace ns_hkbInternal_hksi_lua_setfield

// @f4 0x141a53850  Havok/script/vm/virtualmachine/lua_impl.inl:1215
namespace ns_hkbInternal_hksi_lua_setmetatable {
struct lua_State
{
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint8_t* stackTop;
    uint8_t* stackEnd;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t item70;
    uint64_t item78;
    uint32_t type80;
    uint32_t unk84;
    uint64_t value88;
};

void hkbInternal_hks_obj_setmetatable(lua_State* frame, const void* source, void* destination);

int hkbInternal_hksi_lua_setmetatable(lua_State* s, int index)
{
    const uint8_t* item;

    if (index > -10000)
    {
        if (index > 0)
        {
            uint8_t* address = s->stackEnd + (int64_t)index * 16 - 16;
            if (address < s->stackTop)
                item = address;
            else
                return 1;
        }
        else if (index < 0)
        {
            uint8_t* address = s->stackTop + (int64_t)index * 16;
            if (address >= s->stackEnd)
                item = address;
            else
                return 1;
        }
        else
        {
            return 1;
        }
    }
    else if (index == -10000)
    {
        item = s->unk10 + 0x1c8;
    }
    else if (index == -10002)
    {
        item = (const uint8_t*)&s->item70;
    }
    else if (index == -10001)
    {
        uint8_t* end = s->stackEnd;
        uint64_t value = *(uint64_t*)((uint8_t*)(*(void**)(end - 8)) + 0x18);
        item = (const uint8_t*)&s->type80;
        s->type80 = 5;
        s->value88 = value;
    }
    else
    {
        int offset = -10003 - index;
        int64_t wideOffset = (int64_t)offset;
        uint8_t* end = s->stackEnd;
        item = *(uint8_t**)(end - 8) + (wideOffset + 3) * 16;
    }

    hkbInternal_hks_obj_setmetatable(s, item, s->stackTop - 16);
    s->stackTop += -16;
    return 1;
}
}   // namespace ns_hkbInternal_hksi_lua_setmetatable

// @f4 0x141a53930  Havok/script/vm/virtualmachine/lua_impl.inl:1257
namespace ns_hkbInternal_hksi_lua_settable {
namespace hkbInternal {

struct HksObject
{
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct HksGlobal
{
    char pad[0x1c8];
    HksObject registry;     // 0x1c8
};

struct Closure
{
    char pad[0x18];
    void* env;              // 0x18
};

struct lua_State
{
    char header[0x10];
    HksGlobal* m_global;    // 0x10
    char callStack[0x48 - 0x18];
    HksObject* top;         // 0x48
    HksObject* base;        // 0x50
    char pad[0x70 - 0x58];
    HksObject globals;      // 0x70
    HksObject m_cEnv;       // 0x80
};

void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

// src: PC_PDB_2019 0x141a53930
void hksi_lua_settable(lua_State* s, int index)
{
    HksObject* t;
    if (index > -10000)
    {
        if (index > 0)
            t = s->base + index - 1;
        else
            t = s->top + index;
    }
    else if (index == -10000)
        t = &s->m_global->registry;
    else if (index == -10002)
        t = &s->globals;
    else if (index == -10001)
    {
        Closure* c = (Closure*)s->base[-1].v;
        void* env = c->env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        t = &s->m_cEnv;
    }
    else
        {
        int n = -10003 - index;
        t = (HksObject*)s->base[-1].v + n + 3;
    }
    hks_obj_settable(s, t, s->top - 2, s->top - 1);
    s->top -= 2;
}

}
}   // namespace ns_hkbInternal_hksi_lua_settable

// @f4 0x141a539e0  Havok/script/vm/virtualmachine/lua_impl.inl:792
namespace ns_hkbInternal_hksi_lua_settop {
struct HksObject
{
    unsigned int type;     // 0x00: 0 is nil
    unsigned int unk04;
    uint64_t value;        // 0x08
};

namespace hkbInternal
{

struct lua_State
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40;
    HksObject* top;      // 0x48: first free slot of the stack
    HksObject* base;     // 0x50: first slot of the running function
};

// src: reasoned name (the same code as hkbInternal::lua_settop, named like its neighbours hksi_lua_settable and hksi_lua_setfield)
// Sets the top of the stack like lua_settop of Lua 5.1: new slots become nil, a negative index counts from the top.
void hksi_lua_settop(lua_State* s, int index)
{
    if (index >= 0)
    {
        HksObject* newTop = s->base + index;
        for (HksObject* slot = s->top; slot < newTop; ++slot)
            slot->type = 0;
        s->top = newTop;
    }
    else
        s->top += index + 1;
}

}
}   // namespace ns_hkbInternal_hksi_lua_settop

// @f4 0x141a53a50  Havok/script/vm/virtualmachine/lua_impl.inl:533
namespace ns_hkbInternal_hksi_lua_toboolean {
struct HksObject
{
    uint32_t flags;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
};

struct HksGlobal
{
    uint8_t unk00[0x1c8];
    HksObject entry;
};

struct Owner
{
    uint8_t unk00[0x18];
    uint64_t unk18;
};

struct Prefix
{
    HksObject* owner;
};

struct lua_State
{
    uint8_t unk00[0x10];
    HksGlobal* large;
    uint8_t unk18[0x30];
    HksObject* end;
    HksObject* firstEntry;
    uint8_t unk58[0x18];
    HksObject inlineEntry;
    uint32_t field80;
    uint32_t unk84;
    uint64_t field88;
};

static inline HksObject* getOwner(HksObject* firstEntry)
{
    return ((Prefix*)firstEntry)[-1].owner;
}

int hkbInternal_hksi_lua_toboolean(lua_State* s, int index)
{
    HksObject* entry;

    if (index > -10000)
    {
        if (index > 0)
        {
            entry = s->firstEntry - 1;
            entry += index;
            if (entry >= s->end)
                return false;
        }
        else if (index < 0)
        {
            entry = s->end + index;
            if (entry < s->firstEntry)
                return false;
        }
        else
        {
            return false;
        }
    }
    else
    {
        if (index == -10000)
        {
            entry = &s->large->entry;
        }
        else if (index == -10002)
        {
            entry = &s->inlineEntry;
        }
        else if (index == -10001)
        {
            uint64_t value = ((Owner*)getOwner(s->firstEntry))->unk18;
            entry = (HksObject*)&s->field80;
            entry->flags = 5;
            s->field88 = value;
        }
        else
        {
            int64_t slot = -10003 - index;
            entry = &getOwner(s->firstEntry)[slot + 3];
        }
    }

    uint32_t kind = entry->flags & 0xf;
    if (kind == 0)
        return false;
    if (kind == 1)
    {
        if (entry->unk08 == 0)
            return false;
    }
    return true;
}
}   // namespace ns_hkbInternal_hksi_lua_toboolean

// @f4 0x141a53b20  Havok/script/vm/virtualmachine/lua_impl.inl:567
namespace ns_hkbInternal_hksi_lua_tointeger {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?hksi_lua_tointeger@hkbInternal@@YAHPEAUlua_State@1@H@Z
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
	struct HksCompilerSettings
	{
		enum BytecodeSharingFormat {};
		enum IntLiteralOptions {};
		int m_emitStructCode;
		const char** m_stripNames;
		int m_emitGlobalMemoization;
		int _m_isHksGlobalMemoTestingMode;
		hkbInternal::HksCompilerSettings::BytecodeSharingFormat m_bytecodeSharingFormat;
		hkbInternal::HksCompilerSettings::IntLiteralOptions m_enableIntLiterals;
		void* m_debugMap;
	};
}
namespace hkbInternal { namespace hks {
	class ChunkList
	{
	public:
		hkbInternal::hks::ChunkHeader m_head;
	};
}}
namespace hkbInternal { namespace hks {
	struct HksGcWeights
	{
		int m_removeString;
		int m_finalizeUserdataNoMM;
		int m_finalizeUserdataGcMM;
		int m_cleanCoroutine;
		int m_removeWeak;
		int m_markObject;
		int m_traverseString;
		int m_traverseUserdata;
		int m_traverseCoroutine;
		int m_traverseWeakTable;
		int m_freeChunk;
		int m_sweepTraverse;
	};
}}
namespace hkbInternal { namespace hks {
	class GarbageCollector
	{
	public:
		struct GreyStack;
		struct RemarkStack;
		struct ResumeStack;
		struct WeakStack;
		struct ResumeStack
		{
			hkbInternal::hks::ResumeData_Entry* m_storage;
			int m_numEntries;
			unsigned int m_numAllocated;
		};
		struct GreyStack
		{
			hkbInternal::HksObject* m_storage;
			unsigned __int64 m_numEntries;
			unsigned __int64 m_numAllocated;
		};
		struct RemarkStack
		{
			hkbInternal::hks::HashTable** m_storage;
			unsigned __int64 m_numAllocated;
			unsigned __int64 m_numEntries;
		};
		struct WeakStack
		{
			hkbInternal::hks::WeakStack_Entry* m_storage;
			int m_numEntries;
			unsigned int m_numAllocated;
		};
		int m_target;
		int m_stepsLeft;
		int m_stepLimit;
		hkbInternal::hks::HksGcWeights m_costs;
		int m_unit;
		_SETJMP_FLOAT128 (*m_jumpPoint)[16];
		hkbInternal::lua_State* m_mainState;
		hkbInternal::lua_State* m_finalizerState;
		hkbInternal::hks::MemoryManager* m_memory;
		int m_phase;
		hkbInternal::hks::GarbageCollector::ResumeStack m_resumeStack;
		hkbInternal::hks::GarbageCollector::GreyStack m_greyStack;
		hkbInternal::hks::GarbageCollector::RemarkStack m_remarkStack;
		hkbInternal::hks::GarbageCollector::WeakStack m_weakStack;
		int m_finalizing;
		hkbInternal::HksObject m_safeTableValue;
		hkbInternal::lua_State* m_startOfStateStackList;
		hkbInternal::lua_State* m_endOfStateStackList;
		hkbInternal::lua_State* m_currentState;
		hkbInternal::HksObject m_safeValue;
		void* m_compiler;
		void* m_bytecodeReader;
		void* m_bytecodeWriter;
		int m_pauseMultiplier;
		int m_stepMultiplier;
		bool m_stopped;
		void* m_gcPolicy;
		unsigned __int64 m_pauseTriggerMemoryUsage;
		int m_stepTriggerCountdown;
		unsigned int m_stringTableIndex;
		unsigned int m_stringTableSize;
		hkbInternal::hks::UserData* m_lastBlackUD;
		hkbInternal::hks::UserData* m_activeUD;
	};
}}
namespace hkbInternal { namespace hks {
	class MemoryManager
	{
	public:
		enum ChunkColor {};
		void* m_allocator;
		void* m_allocatorUd;
		hkbInternal::hks::MemoryManager::ChunkColor m_chunkColor;
		unsigned __int64 m_used;
		unsigned __int64 m_highwatermark;
		hkbInternal::hks::ChunkList m_allocationList;
		hkbInternal::hks::ChunkHeader* m_lastKeptChunk;
		hkbInternal::hks::ChunkList m_sweepList;
		hkbInternal::lua_State* m_state;
	};
}}
namespace hkbInternal { namespace hks {
	struct ProtoList
	{
		hkbInternal::hks::StructProto** m_protoList;
		unsigned short m_protoSize;
		unsigned short m_protoAllocSize;
	};
}}
namespace hkbInternal { namespace hks {
	struct RuntimeProfileData
	{
		struct Stats;
		struct Stats
		{
			unsigned __int64 hksTime;
			unsigned __int64 callbackTime;
			unsigned __int64 gcTime;
			unsigned __int64 cFinalizerTime;
			unsigned __int64 compilerTime;
			unsigned int hkssTimeSamples;
			unsigned int callbackTimeSamples;
			unsigned int gcTimeSamples;
			unsigned int compilerTimeSamples;
			unsigned int num_newuserdata;
			unsigned int num_tablerehash;
			unsigned int num_pushstring;
			unsigned int num_pushcfunction;
			unsigned int num_newtables;
		};
		__int64 stackDepth;
		__int64 callbackDepth;
		unsigned __int64 lastTimer;
		hkbInternal::hks::RuntimeProfileData::Stats frameStats;
		unsigned __int64 gcStartTime;
		unsigned __int64 finalizerStartTime;
		unsigned __int64 compilerStartTime;
		unsigned __int64 compilerStartGCTime;
		unsigned __int64 compilerStartGCFinalizerTime;
		unsigned __int64 compilerCallbackStartTime;
		__int64 compilerDepth;
		void* outFile;
		hkbInternal::lua_State* rootState;
	};
}}
namespace hkbInternal { namespace hks {
	class StaticStringCache
	{
	public:
		hkbInternal::HksObject m_objects[41];
	};
}}
namespace hkbInternal { namespace hks {
	class StringTable
	{
	public:
		hkbInternal::hks::InternString** m_data;
		unsigned int m_count;
		unsigned int m_mask;
		hkbInternal::hks::StringPinner* m_pinnedStrings;
	};
}}
namespace hkbInternal { namespace hks {
	struct HksGlobal
	{
		hkbInternal::hks::MemoryManager m_memory;
		hkbInternal::hks::GarbageCollector m_collector;
		hkbInternal::hks::StringTable m_stringTable;
		hkbInternal::HksBytecodeSharingMode m_bytecodeSharingMode;
		unsigned int m_tableVersionInitializer;
		hkbInternal::HksObject m_registry;
		hkbInternal::hks::ProtoList m_protoList;
		hkbInternal::hks::HashTable* m_structProtoByName;
		hkbInternal::hks::ChunkList m_userDataList;
		hkbInternal::lua_State* m_root;
		hkbInternal::hks::StaticStringCache m_staticStringCache;
		hkbInternal::hks::DebugInstance* m_debugger;
		void* m_profiler;
		hkbInternal::hks::RuntimeProfileData m_runProfilerData;
		hkbInternal::HksCompilerSettings m_compilerSettings;
		void* m_panicFunction;
		hkbInternal::LuaPlus::LuaObject* m_luaplusObjectList;
		int m_heapAssertionFrequency;
		int m_heapAssertionCount;
		void* m_logFunction;
		hkbInternal::HksBytecodeEndianness m_bytecodeDumpEndianness;
	};
}}
namespace hkbInternal {
	int hksi_lua_tointeger(hkbInternal::lua_State * s, int index);
}
namespace hkbInternal {
	float hks_obj_tonumber(hkbInternal::lua_State * s, hkbInternal::HksObject const * obj);
}
// ref: Lua 5.1.5 lapi.c index2adr / lua_tointeger (MIT), the base of Havok Script
namespace hkbInternal {
int hksi_lua_tointeger(lua_State* s, int index)
{
    const HksObject* o;
    if (index > -10000)
    {
        if (0 < index)
        {
            const HksObject* p = s->m_apistack.base + ((__int64)index - 1);
            return p < s->m_apistack.top ? (int)hks_obj_tonumber(s, p) : 0;
        }
        else if (index < 0)
        {
            o = s->m_apistack.top + index;
            if (o < s->m_apistack.base)
                return 0;
        }
        else
        {
            return 0;
        }
    }
    else if (index == -10000)
    {
        o = (const HksObject*)((char*)s->m_global + 0x1c8);
    }
    else if (index == -10002)
    {
        o = &s->globals;
    }
    else if (index == -10001)
    {
        void* env = *(void**)((char*)s->m_apistack.base[-1].v.ptr + 0x18);
        s->m_cEnv.t = 5;
        s->m_cEnv.v.ptr = env;
        o = &s->m_cEnv;
    }
    else
    {
        int n = -10003 - index;
        o = (const HksObject*)s->m_apistack.base[-1].v.ptr + ((__int64)n + 3);
    }
    return (int)hks_obj_tonumber(s, o);
}
}
}   // namespace ns_hkbInternal_hksi_lua_tointeger

// @f4 0x141a53c20  Havok/script/vm/virtualmachine/lua_impl.inl:710
namespace ns_hkbInternal_hksi_lua_tolstring {
// src: PC_PDB_2019 0x141a53c20

namespace hkbInternal {

struct HksObject {
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct CClosure {
    uint8_t pad00[0x18];
    void* m_env;
    uint8_t pad20[0x10];
    HksObject m_upvalues[1];
};

struct HksGlobal {
    uint8_t pad00[0x1c8];
    HksObject m_registry;
};

struct ApiStack {
    HksObject* top;
    HksObject* base;
    uint8_t pad10[0x10];
};

struct lua_State {
    uint8_t pad00[0x10];
    HksGlobal* m_global;
    uint8_t pad18[0x30];
    ApiStack m_apistack;
    void* pending;
    HksObject globals;
    HksObject m_cEnv;
};

extern "C" const char* hkbInternal_hks_obj_tolstring(void* s, void* o, size_t* len);

const char* hksi_lua_tolstring(lua_State* s, int index, size_t* len) {
    HksObject* o;
    if (index > -10000) {
        if (index > 0) {
            o = s->m_apistack.base + index - 1;
            if (o >= s->m_apistack.top) {
                goto invalid;
            }
        } else if (index < 0) {
            o = s->m_apistack.top + index;
            if (o < s->m_apistack.base) {
                goto invalid;
            }
        } else {
        invalid:
            return nullptr;
        }
    } else if (index == -10000) {
        o = &s->m_global->m_registry;
    } else if (index == -10002) {
        o = &s->globals;
    } else if (index == -10001) {
        CClosure* cl = reinterpret_cast<CClosure*>(s->m_apistack.base[-1].v);
        void* env = cl->m_env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        o = &s->m_cEnv;
    } else {
        CClosure* cl = reinterpret_cast<CClosure*>(s->m_apistack.base[-1].v);
        o = &cl->m_upvalues[-10003 - index];
    }
    return hkbInternal_hks_obj_tolstring(s, o, len);
}

} // namespace hkbInternal
}   // namespace ns_hkbInternal_hksi_lua_tolstring

// @f4 0x141a53ce0  Havok/script/vm/virtualmachine/lua_impl.inl:550
namespace ns_hkbInternal_hksi_lua_tonumber {
// src: PC_PDB_2019 0x141a53ce0

namespace hkbInternal {

struct HksObject {
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct CClosure {
    uint8_t pad00[0x18];
    void* m_env;
    uint8_t pad20[0x10];
    HksObject m_upvalues[1];
};

struct HksGlobal {
    uint8_t pad00[0x1c8];
    HksObject m_registry;
};

struct ApiStack {
    HksObject* top;
    HksObject* base;
    uint8_t pad10[0x10];
};

struct lua_State {
    uint8_t pad00[0x10];
    HksGlobal* m_global;
    uint8_t pad18[0x30];
    ApiStack m_apistack;
    void* pending;
    HksObject globals;
    HksObject m_cEnv;
};

extern "C" float hkbInternal_hks_obj_tonumber(void* s, void* o);

float hksi_lua_tonumber(lua_State* s, int index) {
    HksObject* o;
    if (index > -10000) {
        if (index > 0) {
            o = s->m_apistack.base + index - 1;
            if (o >= s->m_apistack.top) {
                goto invalid;
            }
        } else if (index < 0) {
            o = s->m_apistack.top + index;
            if (o < s->m_apistack.base) {
                goto invalid;
            }
        } else {
        invalid:
            return 0.0f;
        }
    } else if (index == -10000) {
        o = &s->m_global->m_registry;
    } else if (index == -10002) {
        o = &s->globals;
    } else if (index == -10001) {
        CClosure* cl = reinterpret_cast<CClosure*>(s->m_apistack.base[-1].v);
        void* env = cl->m_env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        o = &s->m_cEnv;
    } else {
        CClosure* cl = reinterpret_cast<CClosure*>(s->m_apistack.base[-1].v);
        o = &cl->m_upvalues[-10003 - index];
    }
    return hkbInternal_hks_obj_tonumber(s, o);
}

} // namespace hkbInternal
}   // namespace ns_hkbInternal_hksi_lua_tonumber

// @f4 0x141a53da0  Havok/script/vm/virtualmachine/lua_impl.inl:744
namespace ns_hkbInternal_hksi_lua_topointer {
namespace hkbInternal {

struct HksObject {
    int type;
    void* value;
};

struct Closure {
    char header[0x18];
    HksObject* env;
    char header2[0x10];
    HksObject upvalues[1];
};

struct HksGlobal {
    char header[0x1c8];
    HksObject registry;
};

struct ApiStack {
    HksObject* m_top;
    HksObject* m_bottom;
};

struct lua_State {
    char header[0x10];
    HksGlobal* m_global;
    char callStack[0x30];
    ApiStack m_apistack;
    char pad[0x18];
    HksObject globals;
    HksObject m_cEnv;
};

}

const void* hkbInternal_hks_obj_topointer(hkbInternal::HksObject* obj);

namespace hkbInternal {

// src: PC_PDB_2019 0x141a53da0
const void* hksi_lua_topointer(lua_State* s, int index)
{
    HksObject* obj;
    if (index > -10000) {
        if (index > 0) {
            obj = s->m_apistack.m_bottom - 1 + index;
            return obj < s->m_apistack.m_top ? hkbInternal_hks_obj_topointer(obj) : 0;
        }
        if (index >= 0)
            return 0;
        obj = s->m_apistack.m_top + index;
        if (obj < s->m_apistack.m_bottom)
            return 0;
    } else if (index == -10000) {
        return hkbInternal_hks_obj_topointer(&s->m_global->registry);
    } else if (index == -10002) {
        return hkbInternal_hks_obj_topointer(&s->globals);
    } else if (index == -10001) {
        Closure* closure = (Closure*)s->m_apistack.m_bottom[-1].value;
        HksObject* env = closure->env;
        s->m_cEnv.type = 5;
        s->m_cEnv.value = env;
        return hkbInternal_hks_obj_topointer(&s->m_cEnv);
    } else {
        Closure* closure = (Closure*)s->m_apistack.m_bottom[-1].value;
        obj = &closure->upvalues[-10003 - index];
    }
    return hkbInternal_hks_obj_topointer(obj);
}

}
}   // namespace ns_hkbInternal_hksi_lua_topointer

// @f4 0x141a53e60  Havok/script/vm/virtualmachine/lua_impl.inl:727
namespace ns_hkbInternal_hksi_lua_tostring {
// src: PC_PDB_2019 0x141a53e60

namespace hkbInternal {

struct HksObject {
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct CClosure {
    uint8_t pad00[0x18];
    void* m_env;
    uint8_t pad20[0x10];
    HksObject m_upvalues[1];
};

struct HksGlobal {
    uint8_t pad00[0x1c8];
    HksObject m_registry;
};

struct ApiStack {
    HksObject* top;
    HksObject* base;
    uint8_t pad10[0x10];
};

struct lua_State {
    uint8_t pad00[0x10];
    HksGlobal* m_global;
    uint8_t pad18[0x30];
    ApiStack m_apistack;
    void* pending;
    HksObject globals;
    HksObject m_cEnv;
};

extern "C" const char* hkbInternal_hks_obj_tolstring(void* s, void* o, size_t* len);

const char* hksi_lua_tostring(lua_State* s, int index) {
    HksObject* o;
    if (index > -10000) {
        if (index > 0) {
            o = s->m_apistack.base + index - 1;
            if (o >= s->m_apistack.top) {
                goto invalid;
            }
        } else if (index < 0) {
            o = s->m_apistack.top + index;
            if (o < s->m_apistack.base) {
                goto invalid;
            }
        } else {
        invalid:
            return nullptr;
        }
    } else if (index == -10000) {
        o = &s->m_global->m_registry;
    } else if (index == -10002) {
        o = &s->globals;
    } else if (index == -10001) {
        CClosure* cl = reinterpret_cast<CClosure*>(s->m_apistack.base[-1].v);
        void* env = cl->m_env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        o = &s->m_cEnv;
    } else {
        CClosure* cl = reinterpret_cast<CClosure*>(s->m_apistack.base[-1].v);
        o = &cl->m_upvalues[-10003 - index];
    }
    return hkbInternal_hks_obj_tolstring(s, o, nullptr);
}

} // namespace hkbInternal
}   // namespace ns_hkbInternal_hksi_lua_tostring

// @f4 0x141a53f30  Havok/script/vm/virtualmachine/lua_impl.inl:761
namespace ns_hkbInternal_hksi_lua_tothread {
// src: PC_PDB_2019 0x141a53f30
namespace hkbInternal {

struct lua_State;

struct HksObject
{
    unsigned int t;
    unsigned int pad04;
    union
    {
        void* ptr;
        lua_State* thread;
    } v;
};

namespace hks {
struct HksGlobal
{
    char pad[0x1c8];
    HksObject m_registry;          // +0x1c8
};
struct HksClosure
{
    char pad[0x18];
    void* m_env;                   // +0x18
    char pad20[0x10];
    HksObject m_upvals[1];         // +0x30
};
}

struct lua_State
{
    char pad00[0x10];
    hks::HksGlobal* m_global;      // +0x10
    char pad18[0x30];
    HksObject* m_top;              // +0x48 (m_apistack.top)
    HksObject* m_base;             // +0x50 (m_apistack.base)
    char pad58[0x18];
    HksObject globals;             // +0x70
    HksObject m_cEnv;              // +0x80
};

enum { LUA_REGISTRYINDEX = -10000, LUA_ENVIRONINDEX = -10001, LUA_GLOBALSINDEX = -10002, TTABLE = 5, TTHREAD = 8 };

lua_State* hksi_lua_tothread(lua_State* s, int index)
{
    HksObject* o;
    if (index > LUA_REGISTRYINDEX)
    {
        if (index > 0)
        {
            o = s->m_base - 1 + index;
            if (o >= s->m_top)
                return 0;
        }
        else
        {
            if (index >= 0)
                return 0;
            o = s->m_top + index;
            if (o < s->m_base)
                return 0;
        }
    }
    else if (index == LUA_REGISTRYINDEX)
        o = &s->m_global->m_registry;
    else if (index == LUA_GLOBALSINDEX)
        o = &s->globals;
    else if (index == LUA_ENVIRONINDEX)
    {
        void* pEnv = ((hks::HksClosure*)(s->m_base - 1)->v.ptr)->m_env;
        o = &s->m_cEnv;
        o->t = TTABLE;
        s->m_cEnv.v.ptr = pEnv;
    }
    else
        o = &((hks::HksClosure*)(s->m_base - 1)->v.ptr)->m_upvals[LUA_GLOBALSINDEX - 1 - index];
    if ((o->t & 0xf) != TTHREAD)
        return 0;
    return o->v.thread;
}

}
}   // namespace ns_hkbInternal_hksi_lua_tothread

// @f4 0x141a53ff0  Havok/script/vm/virtualmachine/lua_impl.inl:584
namespace ns_hkbInternal_hksi_lua_touserdata {
// hkbInternal::hksi_lua_touserdata(lua_State*, int)
// src: PC_PDB_2019 0x141a53ff0 (Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp)
// Returns the block of a full userdata or the pointer of a light userdata at a stack or pseudo index, else 0.

namespace hkbInternal
{
    // src: Havok Script (object type tags, low 4 bits of HksObject::t)
    enum HksObjectType
    {
        TLIGHTUSERDATA = 2,
        TTABLE = 5,
        TUSERDATA = 7
    };

    // src: Havok Script (pseudo indices, as in Lua 5.1)
    enum
    {
        LUA_REGISTRYINDEX = -10000,
        LUA_ENVIRONINDEX = -10001,
        LUA_GLOBALSINDEX = -10002
    };

    struct HksObject
    {
        unsigned int t;
        void* v;
    };

namespace hks
{
    // src: Havok Script (ChunkHeader, the GC header every collectable starts with)
    struct ChunkHeader
    {
        void* m_next;              // 00
        unsigned int m_flags;      // 08
    };

    // src: Havok Script (UserData: header, then the user block at +0x20)
    struct UserData : ChunkHeader
    {
        void* m_env;               // 10
        size_t m_size;             // 18
        char m_data[8];            // 20
    };

    // src: Havok Script (cclosure, reduced)
    struct cclosure : ChunkHeader
    {
        void* m_function;          // 10
        void* m_env;               // 18
        void* m_name;              // 20
        int m_numUpvalues;         // 28
        HksObject m_upvalues[1];   // 30
    };

    // src: Havok Script (HksGlobal, reduced: the registry slot)
    struct HksGlobal
    {
        char m_memory[0x1c8];
        HksObject m_registry;      // 1c8
    };

    // src: Havok Script (CallStack)
    struct CallStack
    {
        void* m_records;           // 00
        void* m_lastrecord;        // 08
        void* m_current;           // 10
        void* m_current_lua_pc;    // 18
        void* m_hook_return_addr;  // 20
        int m_hook_level;          // 28
    };

    // src: Havok Script (ApiStack)
    struct ApiStack
    {
        HksObject* top;            // 00
        HksObject* base;           // 08
        HksObject* alloc_top;      // 10
        HksObject* bottom;         // 18
    };
}

    struct lua_State : hks::ChunkHeader
    {
        hks::HksGlobal* m_global;  // 10
        hks::CallStack m_callStack; // 18
        hks::ApiStack m_apistack;  // 48
        void* pending;             // 68
        HksObject globals;         // 70
        HksObject m_cEnv;          // 80
    };

    void* hksi_lua_touserdata(lua_State* s, int index)
    {
        const HksObject* o;
        if (index > LUA_REGISTRYINDEX)
        {
            if (index > 0)
            {
                o = s->m_apistack.base + index - 1;
                if (o >= s->m_apistack.top)
                    return 0;
            }
            else if (index < 0)
            {
                o = s->m_apistack.top + index;
                if (o < s->m_apistack.base)
                    return 0;
            }
            else
            {
                return 0;
            }
        }
        else if (index == LUA_REGISTRYINDEX)
        {
            o = &s->m_global->m_registry;
        }
        else if (index == LUA_GLOBALSINDEX)
        {
            o = &s->globals;
        }
        else if (index == LUA_ENVIRONINDEX)
        {
            void* pEnv = ((hks::cclosure*)s->m_apistack.base[-1].v)->m_env;
            s->m_cEnv.t = TTABLE;
            s->m_cEnv.v = pEnv;
            o = &s->m_cEnv;
        }
        else
        {
            hks::cclosure* pFunc = (hks::cclosure*)s->m_apistack.base[-1].v;
            o = &pFunc->m_upvalues[LUA_GLOBALSINDEX - 1 - index];
        }

        unsigned int type = o->t & 0xf;
        if (type == TUSERDATA)
            return ((hks::UserData*)o->v)->m_data;
        if (type == TLIGHTUSERDATA)
            return o->v;
        return 0;
    }
}
}   // namespace ns_hkbInternal_hksi_lua_touserdata

// @f4 0x141a540c0  Havok/script/vm/virtualmachine/lua_impl.inl:143
namespace ns_hkbInternal_hksi_lua_type {
namespace hkbInternal {
namespace hks {
typedef struct { int type; void* value; } HksObject;
typedef struct { HksObject* top; HksObject* base; } ApiStack;
typedef struct { char pad[0x1c8]; HksObject registry; } HksGlobal;
typedef struct { char pad[0x18]; void* m_func; } HksCallFrame;
}
typedef struct {
    char pad0[0x10]; hks::HksGlobal* m_global; char pad1[0x30];
    hks::ApiStack m_apistack; char pad2[0x18];
    hks::HksObject globals; hks::HksObject m_cEnv; char pad3[0x70];
} lua_State;
// src: PC_PDB_2019 0x141a540c0
int hksi_lua_type(lua_State* s, int index)
{
    hks::HksObject* o;
    if (index > -10000) {
        if (index > 0) {
            o = s->m_apistack.base - 1 + index;
            if (o >= s->m_apistack.top) { goto invalid; }
        } else {
            if (index >= 0) { goto invalid; }
            o = s->m_apistack.top + index;
            if (o < s->m_apistack.base) { goto invalid; }
        }
    } else if (index == -10000) {
        o = &s->m_global->registry;
    } else if (index == -10002) {
        o = &s->globals;
    } else if (index == -10001) {
        hks::HksObject* frame = *(hks::HksObject**)((char*)s->m_apistack.base - 8);
        void* env = ((hks::HksCallFrame*)frame)->m_func;
        o = &s->m_cEnv;
        o->type = 5;
        s->m_cEnv.value = env;
    } else {
        int n = -10003 - index;
        hks::HksObject* frame = *(hks::HksObject**)((char*)s->m_apistack.base - 8);
        o = frame + n + 3;
    }
    int t = o->type & 0xf;
    return ((unsigned)(t - 9) > 1) ? t : 6;
invalid:
    return -1;
}
}
}   // namespace ns_hkbInternal_hksi_lua_type

// @f4 0x141a54180  Havok/script/vm/virtualmachine/lua_impl.inl:1453
namespace ns_hkbInternal_hksi_lua_xmove {
struct lua_State
{
    uint8_t unk00[0x48];
    uint8_t* end;
};

void hkbInternal_hksi_lua_xmove(lua_State* from, lua_State* to, int count)
{
    if (from == to)
        return;

    uint8_t* destEnd = from->end;
    uint8_t* srcEnd = to->end;
    int64_t n = count;
    uint64_t bytes = (uint64_t)n << 4;

    uint8_t* source = destEnd - bytes;
    uint8_t* target = srcEnd;

    for (int64_t i = n; i != 0; --i)
    {
        *(uint64_t*)target = *(uint64_t*)source;
        *(uint64_t*)(target + 8) = *(uint64_t*)(source + 8);
        source += 0x10;
        target += 0x10;
    }

    to->end += bytes;
    from->end -= bytes;
}
}   // namespace ns_hkbInternal_hksi_lua_xmove

// @f4 0x141a541e0  Havok/script/vm/platform/string/hksstring.h:49
namespace ns_hkbInternal_hkss_memoryCopy {
// src: PC_PDB_2019 0x141a541e0
// hkbInternal::hkss_memoryCopy
// Copies numBytes from source to destination.

namespace hkbInternal
{

void hkss_memoryCopy(char* __restrict destination, char const* __restrict source, unsigned __int64 numBytes)
{
	memcpy(destination, source, numBytes);
}

}   // namespace hkbInternal
}   // namespace ns_hkbInternal_hkss_memoryCopy

// @f4 0x141a54200  Havok/script/vm/platform/string/hksstring.h:76
namespace ns_hkbInternal_hkss_objectCopy {
// src: PC_PDB_2019 0x141a54200
// hkbInternal::hkss_objectCopy (Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp): copies script objects.

namespace hkbInternal
{
    // src: PC_PDB_2019 (hkbInternal::HksValue)
    union HksValue
    {
        void* ptr;
        float number;
        int boolean;
    };

    // src: PC_PDB_2019 (hkbInternal::HksObject, 16 bytes)
    struct HksObject
    {
        unsigned int t;    // 00
        HksValue v;        // 08
    };

    void hkss_objectCopy(HksObject* __restrict destination, const HksObject* __restrict source, unsigned __int64 numObjects)
    {
        for (unsigned __int64 i = 0; i < numObjects; ++i)
            destination[i] = source[i];
    }
}
}   // namespace ns_hkbInternal_hkss_objectCopy

// @f4 0x141a54260  Havok/script/vm/virtualmachine/profile/InstructionProfiler.cpp:123
namespace ns_hkbInternal_hks_GettableProfiler_NodeB_inc {
namespace hkbInternal {

struct HksGlobal
{
    void* (*m_alloc)(void* ud, void* ptr, size_t osize, size_t nsize);     // 0x00
    void* m_ud;                                                           // 0x08
};

struct lua_State
{
    char header[0x10];
    HksGlobal* m_global;    // 0x10
};

namespace hks {

struct GettableProfiler
{
    struct NodeC
    {
        NodeC() throw() { for (int i = 0; i < 14; ++i) m_counts[i] = 0; }
        uint64_t m_counts[14];
    };

    struct NodeB
    {
        void inc(lua_State* s, unsigned int b, bool hasMt, unsigned int c);

        NodeC* m_children[14];
        uint64_t m_mtFreq[14];
    };
};

// src: PC_PDB_2019 0x141a54260
void GettableProfiler::NodeB::inc(lua_State* s, unsigned int b, bool hasMt, unsigned int c)
{
    if (!m_children[b])
    {
        NodeC* memory = (NodeC*)s->m_global->m_alloc(s->m_global->m_ud, 0, 0, sizeof(NodeC));
        NodeC* node = memory ? new (memory) NodeC() : 0;
        m_children[b] = node;
    }
    if (hasMt)
        ++m_mtFreq[b];
    ++m_children[b]->m_counts[c];
}

}
}
}   // namespace ns_hkbInternal_hks_GettableProfiler_NodeB_inc

// @f4 0x141a542f0  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:435
namespace ns_hkbInternal_hks_HksDynamicVector_unsigned_short_16_2_increment {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        enum AllocTypes
        {
            HKS_MEMTYPE_DYNAMICVECTOR = 0x21
        };

        void* getMemoryNoHeader(lua_State* s, size_t size, AllocTypes type);

        template<class T, int N, int P>
        class HksDynamicVector
        {
        public:
            struct Chunk
            {
                Chunk(Chunk* prev) : m_items(m_data), m_next(0), m_prev(prev)
                {
                    prev->m_next = this;
                }

                T      m_data[N];
                T*     m_items;
                Chunk* m_next;
                Chunk* m_prev;
            };

            // Appends one slot and returns it; a new chunk is allocated when the current one is full.
            // src: PC_PDB_2019 0x141a542f0
            T& increment()
            {
                T* result = m_free;
                m_last = result;
                m_free = result + 1;
                if (m_free >= m_current->m_items + N)
                {
                    if (m_current->m_next)
                    {
                        m_current = m_current->m_next;
                    }
                    else
                    {
                        void* mem = getMemoryNoHeader(m_state, sizeof(Chunk), HKS_MEMTYPE_DYNAMICVECTOR);
                        Chunk* chunk = mem ? new (mem) Chunk(m_current) : 0;
                        m_capacity += N;
                        m_current = chunk;
                    }
                    m_free = m_current->m_items;
                }
                ++m_count;
                return *result;
            }

            lua_State* m_state;
            Chunk      m_firstChunk;
            Chunk*     m_head;
            Chunk*     m_current;
            T*         m_last;
            T*         m_free;
            int        m_count;
            int        m_capacity;
        };

        template unsigned short& HksDynamicVector<unsigned short, 16, 2>::increment();
    }
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_unsigned_short_16_2_increment

// @f4 0x141a54390  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:435
namespace ns_hkbInternal_hks_HksDynamicVector_unsigned_int_256_2_increment {
namespace hkbInternal
{
    struct lua_State;


    namespace hks
    {
        enum AllocTypes
        {
            HKS_MEMTYPE_DYNAMICVECTOR = 0x21
        };

        void* getMemoryNoHeader(lua_State* s, size_t size, AllocTypes type);

        template<class T, int N, int P>
        class HksDynamicVector
        {
        public:
            struct Chunk
            {
                Chunk(Chunk* prev) : m_items(m_data), m_next(0), m_prev(prev)
                {
                    prev->m_next = this;
                }

                T      m_data[N];
                T*     m_items;
                Chunk* m_next;
                Chunk* m_prev;
            };

            // Appends one slot and returns it; a new chunk is allocated when the current one is full.
            // src: PC_PDB_2019 0x141a54390
            T& increment()
            {
                T* result = m_free;
                m_last = result;
                m_free = result + 1;
                if (m_free >= m_current->m_items + N)
                {
                    if (m_current->m_next)
                    {
                        m_current = m_current->m_next;
                    }
                    else
                    {
                        void* mem = getMemoryNoHeader(m_state, sizeof(Chunk), HKS_MEMTYPE_DYNAMICVECTOR);
                        Chunk* chunk = mem ? new (mem) Chunk(m_current) : 0;
                        m_capacity += N;
                        m_current = chunk;
                    }
                    m_free = m_current->m_items;
                }
                ++m_count;
                return *result;
            }

            lua_State* m_state;
            Chunk      m_firstChunk;
            Chunk*     m_head;
            Chunk*     m_current;
            T*         m_last;
            T*         m_free;
            int        m_count;
            int        m_capacity;
        };

        template unsigned int& HksDynamicVector<unsigned int, 256, 2>::increment();
    }
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_unsigned_int_256_2_increment

// @f4 0x141a54470  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:435
namespace ns_hkbInternal_hks_HksDynamicVector_hkbInternal_hks_Method_8_2_increment {
namespace hkbInternal
{
    struct lua_State;

    namespace hks { struct Method; }

    namespace hks
    {
        enum AllocTypes
        {
            HKS_MEMTYPE_DYNAMICVECTOR = 0x21
        };

        void* getMemoryNoHeader(lua_State* s, size_t size, AllocTypes type);

        template<class T, int N, int P>
        class HksDynamicVector
        {
        public:
            struct Chunk
            {
                Chunk(Chunk* prev) : m_items(m_data), m_next(0), m_prev(prev)
                {
                    prev->m_next = this;
                }

                T      m_data[N];
                T*     m_items;
                Chunk* m_next;
                Chunk* m_prev;
            };

            // Appends one slot and returns it; a new chunk is allocated when the current one is full.
            // src: PC_PDB_2019 0x141a54470
            T& increment()
            {
                T* result = m_free;
                m_last = result;
                m_free = result + 1;
                if (m_free >= m_current->m_items + N)
                {
                    if (m_current->m_next)
                    {
                        m_current = m_current->m_next;
                    }
                    else
                    {
                        void* mem = getMemoryNoHeader(m_state, sizeof(Chunk), HKS_MEMTYPE_DYNAMICVECTOR);
                        Chunk* chunk = mem ? new (mem) Chunk(m_current) : 0;
                        m_capacity += N;
                        m_current = chunk;
                    }
                    m_free = m_current->m_items;
                }
                ++m_count;
                return *result;
            }

            lua_State* m_state;
            Chunk      m_firstChunk;
            Chunk*     m_head;
            Chunk*     m_current;
            T*         m_last;
            T*         m_free;
            int        m_count;
            int        m_capacity;
        };

        template hks::Method*& HksDynamicVector<hks::Method*, 8, 2>::increment();
    }
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_hkbInternal_hks_Method_8_2_increment

// @f4 0x141a54510  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:435
namespace ns_hkbInternal_hks_HksDynamicVector_increment_Action {
namespace hkbInternal {
struct lua_State;
namespace hks {
enum AllocTypes {};
void* getMemoryNoHeader(lua_State* state, size_t size, AllocTypes type);
namespace Preprocessor {
struct Action { char data[48]; };
}
template <typename T, int N, int M>
class HksDynamicVector {
public:
    struct Node {
        char buffer[N * 48];
        T* begin;
        Node* next;
        Node* prev;
    };
    T& increment();
    lua_State* m_state;
    Node m_stackNode;
    Node* m_firstNode;
    Node* m_currentNode;
    T* m_bufferCurrentPlace;
    T* m_bufferNextPlace;
    unsigned int m_size;
    unsigned int m_storageSize;
};

// src: PC_PDB_2019 0x141a54510
template <typename T, int N, int M>
T& HksDynamicVector<T, N, M>::increment()
{
    T* current = m_bufferNextPlace;
    m_bufferCurrentPlace = current;
    m_bufferNextPlace = current + 1;
    Node* node = m_currentNode;
    if (m_bufferNextPlace >= (T*)((char*)node->begin + N * 48)) {
        if (node->next) {
            m_currentNode = node->next;
        } else {
            Node* fresh = (Node*)getMemoryNoHeader(m_state, sizeof(Node), (AllocTypes)33);
            Node* result;
            if (fresh) {
                Node* last = m_currentNode;
                fresh->begin = (T*)fresh;
                fresh->next = 0;
                fresh->prev = last;
                last->next = fresh;
                result = fresh;
            } else {
                result = 0;
            }
            m_storageSize += N;
            m_currentNode = result;
        }
        m_bufferNextPlace = m_currentNode->begin;
    }
    ++m_size;
    return *current;
}
template class HksDynamicVector<Preprocessor::Action, 32, 2>;
}
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_increment_Action

// @f4 0x141a545f0  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:435
namespace ns_hkbInternal_hks_HksDynamicVector_hkbInternal_HksObject_32_2_increment {
namespace hkbInternal
{
    struct lua_State;

    struct HksObject { uint64_t unk00; uint64_t unk08; };

    namespace hks
    {
        enum AllocTypes
        {
            HKS_MEMTYPE_DYNAMICVECTOR = 0x21
        };

        void* getMemoryNoHeader(lua_State* s, size_t size, AllocTypes type);

        template<class T, int N, int P>
        class HksDynamicVector
        {
        public:
            struct Chunk
            {
                Chunk(Chunk* prev) : m_items(m_data), m_next(0), m_prev(prev)
                {
                    prev->m_next = this;
                }

                T      m_data[N];
                T*     m_items;
                Chunk* m_next;
                Chunk* m_prev;
            };

            // Appends one slot and returns it; a new chunk is allocated when the current one is full.
            // src: PC_PDB_2019 0x141a545f0
            T& increment()
            {
                T* result = m_free;
                m_last = result;
                m_free = result + 1;
                if (m_free >= m_current->m_items + N)
                {
                    if (m_current->m_next)
                    {
                        m_current = m_current->m_next;
                    }
                    else
                    {
                        void* mem = getMemoryNoHeader(m_state, sizeof(Chunk), HKS_MEMTYPE_DYNAMICVECTOR);
                        Chunk* chunk = mem ? new (mem) Chunk(m_current) : 0;
                        m_capacity += N;
                        m_current = chunk;
                    }
                    m_free = m_current->m_items;
                }
                ++m_count;
                return *result;
            }

            lua_State* m_state;
            Chunk      m_firstChunk;
            Chunk*     m_head;
            Chunk*     m_current;
            T*         m_last;
            T*         m_free;
            int        m_count;
            int        m_capacity;
        };

        template HksObject& HksDynamicVector<HksObject, 32, 2>::increment();
    }
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_hkbInternal_HksObject_32_2_increment

// @f4 0x141a546d0  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:435
namespace ns_hkbInternal_hks_HksDynamicVector_increment_Method {
namespace hkbInternal
{
    struct lua_State;

    namespace hks { namespace Method { struct LocalInfo { uint64_t unk00; uint64_t unk08; }; } }

    namespace hks
    {
        enum AllocTypes
        {
            HKS_MEMTYPE_DYNAMICVECTOR = 0x21
        };

        void* getMemoryNoHeader(lua_State* s, size_t size, AllocTypes type);

        template<class T, int N, int P>
        class HksDynamicVector
        {
        public:
            struct Chunk
            {
                Chunk(Chunk* prev) : m_items(m_data), m_next(0), m_prev(prev)
                {
                    prev->m_next = this;
                }

                T      m_data[N];
                T*     m_items;
                Chunk* m_next;
                Chunk* m_prev;
            };

            // Appends one slot and returns it; a new chunk is allocated when the current one is full.
            // src: PC_PDB_2019 0x141a546d0
            T& increment()
            {
                T* result = m_free;
                m_last = result;
                m_free = result + 1;
                if (m_free >= m_current->m_items + N)
                {
                    if (m_current->m_next)
                    {
                        m_current = m_current->m_next;
                    }
                    else
                    {
                        void* mem = getMemoryNoHeader(m_state, sizeof(Chunk), HKS_MEMTYPE_DYNAMICVECTOR);
                        Chunk* chunk = mem ? new (mem) Chunk(m_current) : 0;
                        m_capacity += N;
                        m_current = chunk;
                    }
                    m_free = m_current->m_items;
                }
                ++m_count;
                return *result;
            }

            lua_State* m_state;
            Chunk      m_firstChunk;
            Chunk*     m_head;
            Chunk*     m_current;
            T*         m_last;
            T*         m_free;
            int        m_count;
            int        m_capacity;
        };

        template hks::Method::LocalInfo& HksDynamicVector<hks::Method::LocalInfo, 16, 2>::increment();
    }
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_increment_Method

// @f4 0x141a547b0  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:435
namespace ns_hkbInternal_hks_HksDynamicVector_increment_NamePart {
namespace hkbInternal
{
    struct lua_State;

    namespace hks { namespace CodeGenerator { struct NamePart { uint64_t unk00; uint64_t unk08; }; } }

    namespace hks
    {
        enum AllocTypes
        {
            HKS_MEMTYPE_DYNAMICVECTOR = 0x21
        };

        void* getMemoryNoHeader(lua_State* s, size_t size, AllocTypes type);

        template<class T, int N, int P>
        class HksDynamicVector
        {
        public:
            struct Chunk
            {
                Chunk(Chunk* prev) : m_items(m_data), m_next(0), m_prev(prev)
                {
                    prev->m_next = this;
                }

                T      m_data[N];
                T*     m_items;
                Chunk* m_next;
                Chunk* m_prev;
            };

            // Appends one slot and returns it; a new chunk is allocated when the current one is full.
            // src: PC_PDB_2019 0x141a547b0
            T& increment()
            {
                T* result = m_free;
                m_last = result;
                m_free = result + 1;
                if (m_free >= m_current->m_items + N)
                {
                    if (m_current->m_next)
                    {
                        m_current = m_current->m_next;
                    }
                    else
                    {
                        void* mem = getMemoryNoHeader(m_state, sizeof(Chunk), HKS_MEMTYPE_DYNAMICVECTOR);
                        Chunk* chunk = mem ? new (mem) Chunk(m_current) : 0;
                        m_capacity += N;
                        m_current = chunk;
                    }
                    m_free = m_current->m_items;
                }
                ++m_count;
                return *result;
            }

            lua_State* m_state;
            Chunk      m_firstChunk;
            Chunk*     m_head;
            Chunk*     m_current;
            T*         m_last;
            T*         m_free;
            int        m_count;
            int        m_capacity;
        };

        template hks::CodeGenerator::NamePart& HksDynamicVector<hks::CodeGenerator::NamePart, 4, 2>::increment();
    }
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_increment_NamePart

// @f4 0x141a54850  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:435
namespace ns_hkbInternal_hks_HksDynamicVector_increment_Statement {
namespace hkbInternal
{
    struct lua_State;

    namespace hks { namespace Preprocessor { struct Statement { uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98; uint64_t unkA0; uint64_t unkA8; uint64_t unkB0; uint64_t unkB8; uint64_t unkC0; uint64_t unkC8; uint64_t unkD0; uint64_t unkD8; uint64_t unkE0; uint64_t unkE8; uint64_t unkF0; uint64_t unkF8; uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118; uint64_t unk120; uint64_t unk128; uint64_t unk130; uint64_t unk138; uint64_t unk140; uint64_t unk148; uint64_t unk150; uint64_t unk158; uint64_t unk160; uint64_t unk168; uint64_t unk170; uint64_t unk178; uint64_t unk180; uint64_t unk188; uint64_t unk190; uint64_t unk198; uint64_t unk1A0; uint64_t unk1A8; uint64_t unk1B0; uint64_t unk1B8; uint64_t unk1C0; uint64_t unk1C8; uint64_t unk1D0; uint64_t unk1D8; uint64_t unk1E0; uint64_t unk1E8; uint64_t unk1F0; uint64_t unk1F8; uint64_t unk200; uint64_t unk208; uint64_t unk210; uint64_t unk218; uint64_t unk220; uint64_t unk228; uint64_t unk230; uint64_t unk238; uint64_t unk240; uint64_t unk248; uint64_t unk250; uint64_t unk258; uint64_t unk260; uint64_t unk268; uint64_t unk270; uint64_t unk278; uint64_t unk280; uint64_t unk288; uint64_t unk290; uint64_t unk298; uint64_t unk2A0; uint64_t unk2A8; uint64_t unk2B0; uint64_t unk2B8; uint64_t unk2C0; uint64_t unk2C8; uint64_t unk2D0; uint64_t unk2D8; uint64_t unk2E0; uint64_t unk2E8; uint64_t unk2F0; uint64_t unk2F8; uint64_t unk300; uint64_t unk308; uint64_t unk310; uint64_t unk318; uint64_t unk320; uint64_t unk328; uint64_t unk330; uint64_t unk338; uint64_t unk340; uint64_t unk348; uint64_t unk350; uint64_t unk358; uint64_t unk360; uint64_t unk368; uint64_t unk370; uint64_t unk378; uint64_t unk380; uint64_t unk388; uint64_t unk390; uint64_t unk398; uint64_t unk3A0; uint64_t unk3A8; uint64_t unk3B0; uint64_t unk3B8; uint64_t unk3C0; uint64_t unk3C8; uint64_t unk3D0; uint64_t unk3D8; uint64_t unk3E0; uint64_t unk3E8; uint64_t unk3F0; uint64_t unk3F8; uint64_t unk400; uint64_t unk408; uint64_t unk410; uint64_t unk418; uint64_t unk420; uint64_t unk428; uint64_t unk430; uint64_t unk438; uint64_t unk440; uint64_t unk448; uint64_t unk450; uint64_t unk458; uint64_t unk460; uint64_t unk468; uint64_t unk470; uint64_t unk478; uint64_t unk480; uint64_t unk488; uint64_t unk490; uint64_t unk498; uint64_t unk4A0; uint64_t unk4A8; uint64_t unk4B0; uint64_t unk4B8; uint64_t unk4C0; uint64_t unk4C8; uint64_t unk4D0; uint64_t unk4D8; uint64_t unk4E0; uint64_t unk4E8; uint64_t unk4F0; uint64_t unk4F8; uint64_t unk500; uint64_t unk508; uint64_t unk510; uint64_t unk518; uint64_t unk520; uint64_t unk528; uint64_t unk530; uint64_t unk538; uint64_t unk540; uint64_t unk548; uint64_t unk550; uint64_t unk558; uint64_t unk560; uint64_t unk568; uint64_t unk570; uint64_t unk578; uint64_t unk580; uint64_t unk588; uint64_t unk590; uint64_t unk598; uint64_t unk5A0; uint64_t unk5A8; uint64_t unk5B0; uint64_t unk5B8; uint64_t unk5C0; uint64_t unk5C8; uint64_t unk5D0; uint64_t unk5D8; uint64_t unk5E0; uint64_t unk5E8; uint64_t unk5F0; uint64_t unk5F8; uint64_t unk600; uint64_t unk608; uint64_t unk610; uint64_t unk618; uint64_t unk620; uint64_t unk628; uint64_t unk630; uint64_t unk638; uint64_t unk640; uint64_t unk648; uint64_t unk650; }; } }

    namespace hks
    {
        enum AllocTypes
        {
            HKS_MEMTYPE_DYNAMICVECTOR = 0x21
        };

        void* getMemoryNoHeader(lua_State* s, size_t size, AllocTypes type);

        template<class T, int N, int P>
        class HksDynamicVector
        {
        public:
            struct Chunk
            {
                Chunk(Chunk* prev) : m_items(m_data), m_next(0), m_prev(prev)
                {
                    prev->m_next = this;
                }

                T      m_data[N];
                T*     m_items;
                Chunk* m_next;
                Chunk* m_prev;
            };

            // Appends one slot and returns it; a new chunk is allocated when the current one is full.
            // src: PC_PDB_2019 0x141a54850
            T& increment()
            {
                T* result = m_free;
                m_last = result;
                m_free = result + 1;
                if (m_free >= m_current->m_items + N)
                {
                    if (m_current->m_next)
                    {
                        m_current = m_current->m_next;
                    }
                    else
                    {
                        void* mem = getMemoryNoHeader(m_state, sizeof(Chunk), HKS_MEMTYPE_DYNAMICVECTOR);
                        Chunk* chunk = mem ? new (mem) Chunk(m_current) : 0;
                        m_capacity += N;
                        m_current = chunk;
                    }
                    m_free = m_current->m_items;
                }
                ++m_count;
                return *result;
            }

            lua_State* m_state;
            Chunk      m_firstChunk;
            Chunk*     m_head;
            Chunk*     m_current;
            T*         m_last;
            T*         m_free;
            int        m_count;
            int        m_capacity;
        };

        template hks::Preprocessor::Statement& HksDynamicVector<hks::Preprocessor::Statement, 4, 1>::increment();
    }
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_increment_Statement

// @f4 0x141a54930  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:435
namespace ns_hkbInternal_hks_HksDynamicVector_increment_hksInstruction {
namespace hkbInternal
{
    struct lua_State;

    struct hksInstruction { uint32_t unk00; };

    namespace hks
    {
        enum AllocTypes
        {
            HKS_MEMTYPE_DYNAMICVECTOR = 0x21
        };

        void* getMemoryNoHeader(lua_State* s, size_t size, AllocTypes type);

        template<class T, int N, int P>
        class HksDynamicVector
        {
        public:
            struct Chunk
            {
                Chunk(Chunk* prev) : m_items(m_data), m_next(0), m_prev(prev)
                {
                    prev->m_next = this;
                }

                T      m_data[N];
                T*     m_items;
                Chunk* m_next;
                Chunk* m_prev;
            };

            // Appends one slot and returns it; a new chunk is allocated when the current one is full.
            // src: PC_PDB_2019 0x141a54930
            T& increment()
            {
                T* result = m_free;
                m_last = result;
                m_free = result + 1;
                if (m_free >= m_current->m_items + N)
                {
                    if (m_current->m_next)
                    {
                        m_current = m_current->m_next;
                    }
                    else
                    {
                        void* mem = getMemoryNoHeader(m_state, sizeof(Chunk), HKS_MEMTYPE_DYNAMICVECTOR);
                        Chunk* chunk = mem ? new (mem) Chunk(m_current) : 0;
                        m_capacity += N;
                        m_current = chunk;
                    }
                    m_free = m_current->m_items;
                }
                ++m_count;
                return *result;
            }

            lua_State* m_state;
            Chunk      m_firstChunk;
            Chunk*     m_head;
            Chunk*     m_current;
            T*         m_last;
            T*         m_free;
            int        m_count;
            int        m_capacity;
        };

        template hksInstruction& HksDynamicVector<hksInstruction, 256, 2>::increment();
    }
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_increment_hksInstruction

// @f4 0x141a54a10  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:435
namespace ns_hkbInternal_hks_HksDynamicVector_increment_BlockState {
namespace hkbInternal
{
    struct lua_State;

    namespace hks { namespace CodeGenerator { class BlockState { public: uint64_t unk00; uint64_t unk08; }; } }

    namespace hks
    {
        enum AllocTypes
        {
            HKS_MEMTYPE_DYNAMICVECTOR = 0x21
        };

        void* getMemoryNoHeader(lua_State* s, size_t size, AllocTypes type);

        template<class T, int N, int P>
        class HksDynamicVector
        {
        public:
            struct Chunk
            {
                Chunk(Chunk* prev) : m_items(m_data), m_next(0), m_prev(prev)
                {
                    prev->m_next = this;
                }

                T      m_data[N];
                T*     m_items;
                Chunk* m_next;
                Chunk* m_prev;
            };

            // Appends one slot and returns it; a new chunk is allocated when the current one is full.
            // src: PC_PDB_2019 0x141a54a10
            T& increment()
            {
                T* result = m_free;
                m_last = result;
                m_free = result + 1;
                if (m_free >= m_current->m_items + N)
                {
                    if (m_current->m_next)
                    {
                        m_current = m_current->m_next;
                    }
                    else
                    {
                        void* mem = getMemoryNoHeader(m_state, sizeof(Chunk), HKS_MEMTYPE_DYNAMICVECTOR);
                        Chunk* chunk = mem ? new (mem) Chunk(m_current) : 0;
                        m_capacity += N;
                        m_current = chunk;
                    }
                    m_free = m_current->m_items;
                }
                ++m_count;
                return *result;
            }

            lua_State* m_state;
            Chunk      m_firstChunk;
            Chunk*     m_head;
            Chunk*     m_current;
            T*         m_last;
            T*         m_free;
            int        m_count;
            int        m_capacity;
        };

        template hks::CodeGenerator::BlockState& HksDynamicVector<hks::CodeGenerator::BlockState, 16, 2>::increment();
    }
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_increment_BlockState

// @f4 0x141a54af0  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:435
namespace ns_hkbInternal_hks_HksDynamicVector_increment_ConstructorState {
namespace hkbInternal
{
    struct lua_State;

    namespace hks { namespace CodeGenerator { class ConstructorState { public: uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98; uint64_t unkA0; uint64_t unkA8; uint64_t unkB0; uint64_t unkB8; uint64_t unkC0; uint64_t unkC8; uint64_t unkD0; uint64_t unkD8; uint64_t unkE0; uint64_t unkE8; uint64_t unkF0; uint64_t unkF8; uint64_t unk100; uint64_t unk108; }; } }

    namespace hks
    {
        enum AllocTypes
        {
            HKS_MEMTYPE_DYNAMICVECTOR = 0x21
        };

        void* getMemoryNoHeader(lua_State* s, size_t size, AllocTypes type);

        template<class T, int N, int P>
        class HksDynamicVector
        {
        public:
            struct Chunk
            {
                Chunk(Chunk* prev) : m_items(m_data), m_next(0), m_prev(prev)
                {
                    prev->m_next = this;
                }

                T      m_data[N];
                T*     m_items;
                Chunk* m_next;
                Chunk* m_prev;
            };

            // Appends one slot and returns it; a new chunk is allocated when the current one is full.
            // src: PC_PDB_2019 0x141a54af0
            T& increment()
            {
                T* result = m_free;
                m_last = result;
                m_free = result + 1;
                if (m_free >= m_current->m_items + N)
                {
                    if (m_current->m_next)
                    {
                        m_current = m_current->m_next;
                    }
                    else
                    {
                        void* mem = getMemoryNoHeader(m_state, sizeof(Chunk), HKS_MEMTYPE_DYNAMICVECTOR);
                        Chunk* chunk = mem ? new (mem) Chunk(m_current) : 0;
                        m_capacity += N;
                        m_current = chunk;
                    }
                    m_free = m_current->m_items;
                }
                ++m_count;
                return *result;
            }

            lua_State* m_state;
            Chunk      m_firstChunk;
            Chunk*     m_head;
            Chunk*     m_current;
            T*         m_last;
            T*         m_free;
            int        m_count;
            int        m_capacity;
        };

        template hks::CodeGenerator::ConstructorState& HksDynamicVector<hks::CodeGenerator::ConstructorState, 4, 2>::increment();
    }
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_increment_ConstructorState

// @f4 0x141a54bd0  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:435
namespace ns_hkbInternal_hks_HksDynamicVector_increment_ExpDescription_4 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks { namespace CodeGenerator { class ExpDescription { public: uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; }; } }

    namespace hks
    {
        enum AllocTypes
        {
            HKS_MEMTYPE_DYNAMICVECTOR = 0x21
        };

        void* getMemoryNoHeader(lua_State* s, size_t size, AllocTypes type);

        template<class T, int N, int P>
        class HksDynamicVector
        {
        public:
            struct Chunk
            {
                Chunk(Chunk* prev) : m_items(m_data), m_next(0), m_prev(prev)
                {
                    prev->m_next = this;
                }

                T      m_data[N];
                T*     m_items;
                Chunk* m_next;
                Chunk* m_prev;
            };

            // Appends one slot and returns it; a new chunk is allocated when the current one is full.
            // src: PC_PDB_2019 0x141a54bd0
            T& increment()
            {
                T* result = m_free;
                m_last = result;
                m_free = result + 1;
                if (m_free >= m_current->m_items + N)
                {
                    if (m_current->m_next)
                    {
                        m_current = m_current->m_next;
                    }
                    else
                    {
                        void* mem = getMemoryNoHeader(m_state, sizeof(Chunk), HKS_MEMTYPE_DYNAMICVECTOR);
                        Chunk* chunk = mem ? new (mem) Chunk(m_current) : 0;
                        m_capacity += N;
                        m_current = chunk;
                    }
                    m_free = m_current->m_items;
                }
                ++m_count;
                return *result;
            }

            lua_State* m_state;
            Chunk      m_firstChunk;
            Chunk*     m_head;
            Chunk*     m_current;
            T*         m_last;
            T*         m_free;
            int        m_count;
            int        m_capacity;
        };

        template hks::CodeGenerator::ExpDescription& HksDynamicVector<hks::CodeGenerator::ExpDescription, 4, 2>::increment();
    }
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_increment_ExpDescription_4

// @f4 0x141a54cb0  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:435
namespace ns_hkbInternal_hks_HksDynamicVector_increment_ExpDescription_8 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks { namespace CodeGenerator { class ExpDescription { public: uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; }; } }

    namespace hks
    {
        enum AllocTypes
        {
            HKS_MEMTYPE_DYNAMICVECTOR = 0x21
        };

        void* getMemoryNoHeader(lua_State* s, size_t size, AllocTypes type);

        template<class T, int N, int P>
        class HksDynamicVector
        {
        public:
            struct Chunk
            {
                Chunk(Chunk* prev) : m_items(m_data), m_next(0), m_prev(prev)
                {
                    prev->m_next = this;
                }

                T      m_data[N];
                T*     m_items;
                Chunk* m_next;
                Chunk* m_prev;
            };

            // Appends one slot and returns it; a new chunk is allocated when the current one is full.
            // src: PC_PDB_2019 0x141a54cb0
            T& increment()
            {
                T* result = m_free;
                m_last = result;
                m_free = result + 1;
                if (m_free >= m_current->m_items + N)
                {
                    if (m_current->m_next)
                    {
                        m_current = m_current->m_next;
                    }
                    else
                    {
                        void* mem = getMemoryNoHeader(m_state, sizeof(Chunk), HKS_MEMTYPE_DYNAMICVECTOR);
                        Chunk* chunk = mem ? new (mem) Chunk(m_current) : 0;
                        m_capacity += N;
                        m_current = chunk;
                    }
                    m_free = m_current->m_items;
                }
                ++m_count;
                return *result;
            }

            lua_State* m_state;
            Chunk      m_firstChunk;
            Chunk*     m_head;
            Chunk*     m_current;
            T*         m_last;
            T*         m_free;
            int        m_count;
            int        m_capacity;
        };

        template hks::CodeGenerator::ExpDescription& HksDynamicVector<hks::CodeGenerator::ExpDescription, 8, 2>::increment();
    }
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_increment_ExpDescription_8

// @f4 0x141a54d90  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:435
namespace ns_hkbInternal_hks_HksDynamicVector_increment_ExpListEntry {
namespace hkbInternal {

struct lua_State;

namespace hks {

enum AllocTypes {
    ALLOC_TYPE_CODEGEN = 0x21
};

void* getMemoryNoHeader(hkbInternal::lua_State* state, size_t size, AllocTypes type);

class CodeGenerator {
public:
    class FunctionGenerationState {
    public:
        class ExpListEntry {
        public:
            char m_storage[344];
        };
    };
};

template <typename T, int N, int Growth>
class HksDynamicVector {
public:
    struct Node {
        T m_data[N];
        T* m_buffer;
        Node* m_next;
        Node* m_prev;

        explicit Node(Node* prev)
            : m_buffer(m_data), m_next(nullptr), m_prev(prev) {
            prev->m_next = this;
        }
    };

    hkbInternal::lua_State* m_state;
    Node m_stackNode;
    Node* m_firstNode;
    Node* m_currentNode;
    T* m_bufferCurrentPlace;
    T* m_bufferNextPlace;
    unsigned int m_size;
    unsigned int m_storageSize;

    T& increment();
};

// src: PC_PDB_2019 0x141a54d90
template <>
CodeGenerator::FunctionGenerationState::ExpListEntry&
HksDynamicVector<CodeGenerator::FunctionGenerationState::ExpListEntry, 4, 2>::increment() {
    CodeGenerator::FunctionGenerationState::ExpListEntry* ret = m_bufferNextPlace;
    m_bufferCurrentPlace = ret;
    m_bufferNextPlace = ret + 1;
    if (m_bufferNextPlace >= m_currentNode->m_buffer + 4) {
        if (m_currentNode->m_next != nullptr) {
            m_currentNode = m_currentNode->m_next;
        } else {
            void* mem = getMemoryNoHeader(m_state, sizeof(Node), ALLOC_TYPE_CODEGEN);
            Node* newNode = mem ? new (mem) Node(m_currentNode) : nullptr;
            m_storageSize += 4;
            m_currentNode = newNode;
        }
        m_bufferNextPlace = m_currentNode->m_buffer;
    }
    ++m_size;
    return *ret;
}

}  // namespace hks
}  // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_HksDynamicVector_increment_ExpListEntry

// @f4 0x141a54e70  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:435
namespace ns_hkbInternal_hks_HksDynamicVector_increment_FunctionGenerationState_4 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks { namespace CodeGenerator { class FunctionGenerationState { public: uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98; uint64_t unkA0; uint64_t unkA8; uint64_t unkB0; uint64_t unkB8; uint64_t unkC0; uint64_t unkC8; uint64_t unkD0; uint64_t unkD8; uint64_t unkE0; uint64_t unkE8; uint64_t unkF0; uint64_t unkF8; uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118; uint64_t unk120; uint64_t unk128; uint64_t unk130; uint64_t unk138; uint64_t unk140; uint64_t unk148; uint64_t unk150; uint64_t unk158; uint64_t unk160; uint64_t unk168; uint64_t unk170; uint64_t unk178; uint64_t unk180; uint64_t unk188; uint64_t unk190; uint64_t unk198; uint64_t unk1A0; uint64_t unk1A8; uint64_t unk1B0; uint64_t unk1B8; uint64_t unk1C0; uint64_t unk1C8; uint64_t unk1D0; uint64_t unk1D8; uint64_t unk1E0; uint64_t unk1E8; uint64_t unk1F0; uint64_t unk1F8; uint64_t unk200; uint64_t unk208; uint64_t unk210; uint64_t unk218; uint64_t unk220; uint64_t unk228; uint64_t unk230; uint64_t unk238; uint64_t unk240; uint64_t unk248; uint64_t unk250; uint64_t unk258; uint64_t unk260; uint64_t unk268; uint64_t unk270; uint64_t unk278; uint64_t unk280; uint64_t unk288; uint64_t unk290; uint64_t unk298; uint64_t unk2A0; uint64_t unk2A8; uint64_t unk2B0; uint64_t unk2B8; uint64_t unk2C0; uint64_t unk2C8; uint64_t unk2D0; uint64_t unk2D8; uint64_t unk2E0; uint64_t unk2E8; uint64_t unk2F0; uint64_t unk2F8; uint64_t unk300; uint64_t unk308; uint64_t unk310; uint64_t unk318; uint64_t unk320; uint64_t unk328; uint64_t unk330; uint64_t unk338; uint64_t unk340; uint64_t unk348; uint64_t unk350; uint64_t unk358; uint64_t unk360; uint64_t unk368; uint64_t unk370; uint64_t unk378; uint64_t unk380; uint64_t unk388; uint64_t unk390; uint64_t unk398; uint64_t unk3A0; uint64_t unk3A8; uint64_t unk3B0; uint64_t unk3B8; uint64_t unk3C0; uint64_t unk3C8; uint64_t unk3D0; uint64_t unk3D8; uint64_t unk3E0; uint64_t unk3E8; uint64_t unk3F0; uint64_t unk3F8; uint64_t unk400; uint64_t unk408; uint64_t unk410; uint64_t unk418; uint64_t unk420; uint64_t unk428; uint64_t unk430; uint64_t unk438; uint64_t unk440; uint64_t unk448; uint64_t unk450; uint64_t unk458; uint64_t unk460; uint64_t unk468; uint64_t unk470; uint64_t unk478; uint64_t unk480; uint64_t unk488; uint64_t unk490; uint64_t unk498; uint64_t unk4A0; uint64_t unk4A8; uint64_t unk4B0; uint64_t unk4B8; uint64_t unk4C0; uint64_t unk4C8; uint64_t unk4D0; uint64_t unk4D8; uint64_t unk4E0; uint64_t unk4E8; uint64_t unk4F0; uint64_t unk4F8; uint64_t unk500; uint64_t unk508; uint64_t unk510; uint64_t unk518; uint64_t unk520; uint64_t unk528; uint64_t unk530; uint64_t unk538; uint64_t unk540; uint64_t unk548; uint64_t unk550; uint64_t unk558; uint64_t unk560; uint64_t unk568; uint64_t unk570; uint64_t unk578; uint64_t unk580; uint64_t unk588; uint64_t unk590; uint64_t unk598; uint64_t unk5A0; uint64_t unk5A8; uint64_t unk5B0; uint64_t unk5B8; uint64_t unk5C0; uint64_t unk5C8; uint64_t unk5D0; uint64_t unk5D8; uint64_t unk5E0; uint64_t unk5E8; uint64_t unk5F0; uint64_t unk5F8; uint64_t unk600; uint64_t unk608; uint64_t unk610; uint64_t unk618; uint64_t unk620; uint64_t unk628; uint64_t unk630; uint64_t unk638; uint64_t unk640; uint64_t unk648; uint64_t unk650; uint64_t unk658; uint64_t unk660; uint64_t unk668; uint64_t unk670; uint64_t unk678; uint64_t unk680; uint64_t unk688; uint64_t unk690; uint64_t unk698; uint64_t unk6A0; uint64_t unk6A8; uint64_t unk6B0; uint64_t unk6B8; uint64_t unk6C0; uint64_t unk6C8; uint64_t unk6D0; uint64_t unk6D8; uint64_t unk6E0; uint64_t unk6E8; uint64_t unk6F0; uint64_t unk6F8; uint64_t unk700; uint64_t unk708; uint64_t unk710; uint64_t unk718; uint64_t unk720; uint64_t unk728; uint64_t unk730; uint64_t unk738; uint64_t unk740; uint64_t unk748; uint64_t unk750; uint64_t unk758; uint64_t unk760; uint64_t unk768; uint64_t unk770; uint64_t unk778; uint64_t unk780; uint64_t unk788; uint64_t unk790; uint64_t unk798; uint64_t unk7A0; uint64_t unk7A8; uint64_t unk7B0; uint64_t unk7B8; uint64_t unk7C0; uint64_t unk7C8; uint64_t unk7D0; uint64_t unk7D8; uint64_t unk7E0; uint64_t unk7E8; uint64_t unk7F0; uint64_t unk7F8; uint64_t unk800; uint64_t unk808; uint64_t unk810; uint64_t unk818; uint64_t unk820; uint64_t unk828; uint64_t unk830; uint64_t unk838; uint64_t unk840; uint64_t unk848; uint64_t unk850; uint64_t unk858; uint64_t unk860; uint64_t unk868; uint64_t unk870; uint64_t unk878; uint64_t unk880; uint64_t unk888; uint64_t unk890; uint64_t unk898; uint64_t unk8A0; uint64_t unk8A8; uint64_t unk8B0; uint64_t unk8B8; uint64_t unk8C0; uint64_t unk8C8; uint64_t unk8D0; uint64_t unk8D8; uint64_t unk8E0; uint64_t unk8E8; uint64_t unk8F0; uint64_t unk8F8; uint64_t unk900; uint64_t unk908; uint64_t unk910; uint64_t unk918; uint64_t unk920; uint64_t unk928; uint64_t unk930; uint64_t unk938; uint64_t unk940; uint64_t unk948; uint64_t unk950; uint64_t unk958; uint64_t unk960; uint64_t unk968; uint64_t unk970; uint64_t unk978; uint64_t unk980; uint64_t unk988; uint64_t unk990; uint64_t unk998; uint64_t unk9A0; uint64_t unk9A8; uint64_t unk9B0; uint64_t unk9B8; uint64_t unk9C0; uint64_t unk9C8; uint64_t unk9D0; uint64_t unk9D8; uint64_t unk9E0; uint64_t unk9E8; uint64_t unk9F0; uint64_t unk9F8; uint64_t unkA00; uint64_t unkA08; uint64_t unkA10; uint64_t unkA18; uint64_t unkA20; uint64_t unkA28; uint64_t unkA30; uint64_t unkA38; uint64_t unkA40; uint64_t unkA48; uint64_t unkA50; uint64_t unkA58; uint64_t unkA60; uint64_t unkA68; uint64_t unkA70; uint64_t unkA78; uint64_t unkA80; uint64_t unkA88; uint64_t unkA90; uint64_t unkA98; uint64_t unkAA0; uint64_t unkAA8; uint64_t unkAB0; uint64_t unkAB8; uint64_t unkAC0; uint64_t unkAC8; uint64_t unkAD0; uint64_t unkAD8; uint64_t unkAE0; uint64_t unkAE8; uint64_t unkAF0; uint64_t unkAF8; uint64_t unkB00; uint64_t unkB08; uint64_t unkB10; uint64_t unkB18; uint64_t unkB20; uint64_t unkB28; uint64_t unkB30; uint64_t unkB38; uint64_t unkB40; uint64_t unkB48; uint64_t unkB50; uint64_t unkB58; uint64_t unkB60; uint64_t unkB68; uint64_t unkB70; uint64_t unkB78; uint64_t unkB80; uint64_t unkB88; uint64_t unkB90; uint64_t unkB98; uint64_t unkBA0; uint64_t unkBA8; uint64_t unkBB0; uint64_t unkBB8; uint64_t unkBC0; uint64_t unkBC8; uint64_t unkBD0; uint64_t unkBD8; uint64_t unkBE0; uint64_t unkBE8; uint64_t unkBF0; uint64_t unkBF8; uint64_t unkC00; uint64_t unkC08; uint64_t unkC10; uint64_t unkC18; uint64_t unkC20; uint64_t unkC28; uint64_t unkC30; uint64_t unkC38; uint64_t unkC40; uint64_t unkC48; uint64_t unkC50; uint64_t unkC58; uint64_t unkC60; uint64_t unkC68; uint64_t unkC70; uint64_t unkC78; uint64_t unkC80; uint64_t unkC88; uint64_t unkC90; uint64_t unkC98; uint64_t unkCA0; uint64_t unkCA8; uint64_t unkCB0; uint64_t unkCB8; uint64_t unkCC0; uint64_t unkCC8; uint64_t unkCD0; uint64_t unkCD8; uint64_t unkCE0; uint64_t unkCE8; uint64_t unkCF0; uint64_t unkCF8; uint64_t unkD00; uint64_t unkD08; uint64_t unkD10; uint64_t unkD18; uint64_t unkD20; uint64_t unkD28; uint64_t unkD30; uint64_t unkD38; uint64_t unkD40; uint64_t unkD48; uint64_t unkD50; uint64_t unkD58; uint64_t unkD60; uint64_t unkD68; uint64_t unkD70; uint64_t unkD78; uint64_t unkD80; uint64_t unkD88; uint64_t unkD90; uint64_t unkD98; uint64_t unkDA0; uint64_t unkDA8; uint64_t unkDB0; uint64_t unkDB8; uint64_t unkDC0; uint64_t unkDC8; uint64_t unkDD0; uint64_t unkDD8; uint64_t unkDE0; uint64_t unkDE8; uint64_t unkDF0; uint64_t unkDF8; uint64_t unkE00; uint64_t unkE08; uint64_t unkE10; uint64_t unkE18; uint64_t unkE20; uint64_t unkE28; uint64_t unkE30; uint64_t unkE38; uint64_t unkE40; uint64_t unkE48; uint64_t unkE50; uint64_t unkE58; uint64_t unkE60; uint64_t unkE68; uint64_t unkE70; uint64_t unkE78; uint64_t unkE80; uint64_t unkE88; uint64_t unkE90; uint64_t unkE98; uint64_t unkEA0; uint64_t unkEA8; uint64_t unkEB0; uint64_t unkEB8; uint64_t unkEC0; uint64_t unkEC8; uint64_t unkED0; uint64_t unkED8; uint64_t unkEE0; uint64_t unkEE8; uint64_t unkEF0; uint64_t unkEF8; uint64_t unkF00; uint64_t unkF08; uint64_t unkF10; uint64_t unkF18; uint64_t unkF20; uint64_t unkF28; uint64_t unkF30; uint64_t unkF38; uint64_t unkF40; uint64_t unkF48; uint64_t unkF50; uint64_t unkF58; uint64_t unkF60; uint64_t unkF68; uint64_t unkF70; uint64_t unkF78; uint64_t unkF80; uint64_t unkF88; uint64_t unkF90; uint64_t unkF98; uint64_t unkFA0; uint64_t unkFA8; uint64_t unkFB0; uint64_t unkFB8; uint64_t unkFC0; uint64_t unkFC8; uint64_t unkFD0; uint64_t unkFD8; uint64_t unkFE0; uint64_t unkFE8; uint64_t unkFF0; uint64_t unkFF8; uint64_t unk1000; uint64_t unk1008; uint64_t unk1010; uint64_t unk1018; uint64_t unk1020; uint64_t unk1028; uint64_t unk1030; uint64_t unk1038; uint64_t unk1040; uint64_t unk1048; uint64_t unk1050; uint64_t unk1058; uint64_t unk1060; uint64_t unk1068; uint64_t unk1070; uint64_t unk1078; uint64_t unk1080; uint64_t unk1088; uint64_t unk1090; uint64_t unk1098; uint64_t unk10A0; uint64_t unk10A8; uint64_t unk10B0; uint64_t unk10B8; uint64_t unk10C0; uint64_t unk10C8; uint64_t unk10D0; uint64_t unk10D8; uint64_t unk10E0; uint64_t unk10E8; uint64_t unk10F0; uint64_t unk10F8; uint64_t unk1100; uint64_t unk1108; uint64_t unk1110; uint64_t unk1118; uint64_t unk1120; uint64_t unk1128; uint64_t unk1130; uint64_t unk1138; uint64_t unk1140; uint64_t unk1148; uint64_t unk1150; uint64_t unk1158; uint64_t unk1160; uint64_t unk1168; uint64_t unk1170; uint64_t unk1178; uint64_t unk1180; uint64_t unk1188; uint64_t unk1190; uint64_t unk1198; uint64_t unk11A0; uint64_t unk11A8; uint64_t unk11B0; uint64_t unk11B8; uint64_t unk11C0; uint64_t unk11C8; uint64_t unk11D0; uint64_t unk11D8; uint64_t unk11E0; uint64_t unk11E8; uint64_t unk11F0; uint64_t unk11F8; uint64_t unk1200; uint64_t unk1208; uint64_t unk1210; uint64_t unk1218; uint64_t unk1220; uint64_t unk1228; uint64_t unk1230; uint64_t unk1238; uint64_t unk1240; uint64_t unk1248; uint64_t unk1250; uint64_t unk1258; uint64_t unk1260; uint64_t unk1268; uint64_t unk1270; uint64_t unk1278; uint64_t unk1280; uint64_t unk1288; uint64_t unk1290; uint64_t unk1298; uint64_t unk12A0; uint64_t unk12A8; uint64_t unk12B0; uint64_t unk12B8; uint64_t unk12C0; uint64_t unk12C8; uint64_t unk12D0; uint64_t unk12D8; uint64_t unk12E0; uint64_t unk12E8; uint64_t unk12F0; uint64_t unk12F8; uint64_t unk1300; uint64_t unk1308; uint64_t unk1310; uint64_t unk1318; uint64_t unk1320; uint64_t unk1328; uint64_t unk1330; uint64_t unk1338; uint64_t unk1340; uint64_t unk1348; uint64_t unk1350; uint64_t unk1358; uint64_t unk1360; uint64_t unk1368; uint64_t unk1370; uint64_t unk1378; uint64_t unk1380; uint64_t unk1388; uint64_t unk1390; uint64_t unk1398; uint64_t unk13A0; uint64_t unk13A8; uint64_t unk13B0; uint64_t unk13B8; uint64_t unk13C0; uint64_t unk13C8; uint64_t unk13D0; uint64_t unk13D8; uint64_t unk13E0; uint64_t unk13E8; uint64_t unk13F0; uint64_t unk13F8; uint64_t unk1400; uint64_t unk1408; uint64_t unk1410; uint64_t unk1418; uint64_t unk1420; uint64_t unk1428; uint64_t unk1430; uint64_t unk1438; uint64_t unk1440; uint64_t unk1448; uint64_t unk1450; uint64_t unk1458; uint64_t unk1460; uint64_t unk1468; uint64_t unk1470; uint64_t unk1478; uint64_t unk1480; uint64_t unk1488; uint64_t unk1490; uint64_t unk1498; uint64_t unk14A0; uint64_t unk14A8; uint64_t unk14B0; uint64_t unk14B8; uint64_t unk14C0; uint64_t unk14C8; uint64_t unk14D0; uint64_t unk14D8; uint64_t unk14E0; uint64_t unk14E8; uint64_t unk14F0; uint64_t unk14F8; uint64_t unk1500; uint64_t unk1508; uint64_t unk1510; uint64_t unk1518; uint64_t unk1520; uint64_t unk1528; uint64_t unk1530; uint64_t unk1538; uint64_t unk1540; uint64_t unk1548; uint64_t unk1550; uint64_t unk1558; uint64_t unk1560; uint64_t unk1568; uint64_t unk1570; uint64_t unk1578; uint64_t unk1580; uint64_t unk1588; uint64_t unk1590; uint64_t unk1598; uint64_t unk15A0; uint64_t unk15A8; uint64_t unk15B0; uint64_t unk15B8; uint64_t unk15C0; uint64_t unk15C8; uint64_t unk15D0; uint64_t unk15D8; uint64_t unk15E0; uint64_t unk15E8; uint64_t unk15F0; uint64_t unk15F8; uint64_t unk1600; uint64_t unk1608; uint64_t unk1610; uint64_t unk1618; uint64_t unk1620; uint64_t unk1628; uint64_t unk1630; uint64_t unk1638; uint64_t unk1640; uint64_t unk1648; uint64_t unk1650; uint64_t unk1658; uint64_t unk1660; uint64_t unk1668; uint64_t unk1670; uint64_t unk1678; uint64_t unk1680; uint64_t unk1688; uint64_t unk1690; uint64_t unk1698; uint64_t unk16A0; uint64_t unk16A8; uint64_t unk16B0; uint64_t unk16B8; uint64_t unk16C0; uint64_t unk16C8; uint64_t unk16D0; uint64_t unk16D8; uint64_t unk16E0; uint64_t unk16E8; uint64_t unk16F0; uint64_t unk16F8; uint64_t unk1700; uint64_t unk1708; uint64_t unk1710; uint64_t unk1718; uint64_t unk1720; uint64_t unk1728; uint64_t unk1730; uint64_t unk1738; uint64_t unk1740; uint64_t unk1748; uint64_t unk1750; uint64_t unk1758; uint64_t unk1760; uint64_t unk1768; uint64_t unk1770; uint64_t unk1778; uint64_t unk1780; uint64_t unk1788; uint64_t unk1790; uint64_t unk1798; uint64_t unk17A0; uint64_t unk17A8; uint64_t unk17B0; uint64_t unk17B8; uint64_t unk17C0; uint64_t unk17C8; uint64_t unk17D0; uint64_t unk17D8; uint64_t unk17E0; uint64_t unk17E8; uint64_t unk17F0; uint64_t unk17F8; uint64_t unk1800; uint64_t unk1808; uint64_t unk1810; uint64_t unk1818; uint64_t unk1820; uint64_t unk1828; uint64_t unk1830; uint64_t unk1838; uint64_t unk1840; uint64_t unk1848; uint64_t unk1850; uint64_t unk1858; uint64_t unk1860; uint64_t unk1868; uint64_t unk1870; uint64_t unk1878; uint64_t unk1880; uint64_t unk1888; uint64_t unk1890; uint64_t unk1898; uint64_t unk18A0; uint64_t unk18A8; uint64_t unk18B0; uint64_t unk18B8; uint64_t unk18C0; uint64_t unk18C8; uint64_t unk18D0; uint64_t unk18D8; uint64_t unk18E0; uint64_t unk18E8; uint64_t unk18F0; uint64_t unk18F8; uint64_t unk1900; uint64_t unk1908; uint64_t unk1910; uint64_t unk1918; uint64_t unk1920; uint64_t unk1928; uint64_t unk1930; uint64_t unk1938; uint64_t unk1940; uint64_t unk1948; uint64_t unk1950; uint64_t unk1958; uint64_t unk1960; uint64_t unk1968; uint64_t unk1970; uint64_t unk1978; uint64_t unk1980; uint64_t unk1988; uint64_t unk1990; uint64_t unk1998; uint64_t unk19A0; uint64_t unk19A8; uint64_t unk19B0; uint64_t unk19B8; uint64_t unk19C0; uint64_t unk19C8; uint64_t unk19D0; uint64_t unk19D8; uint64_t unk19E0; uint64_t unk19E8; uint64_t unk19F0; uint64_t unk19F8; uint64_t unk1A00; uint64_t unk1A08; uint64_t unk1A10; uint64_t unk1A18; uint64_t unk1A20; uint64_t unk1A28; uint64_t unk1A30; uint64_t unk1A38; uint64_t unk1A40; uint64_t unk1A48; uint64_t unk1A50; uint64_t unk1A58; uint64_t unk1A60; uint64_t unk1A68; uint64_t unk1A70; uint64_t unk1A78; uint64_t unk1A80; uint64_t unk1A88; uint64_t unk1A90; uint64_t unk1A98; uint64_t unk1AA0; uint64_t unk1AA8; uint64_t unk1AB0; uint64_t unk1AB8; uint64_t unk1AC0; uint64_t unk1AC8; uint64_t unk1AD0; uint64_t unk1AD8; uint64_t unk1AE0; uint64_t unk1AE8; uint64_t unk1AF0; uint64_t unk1AF8; uint64_t unk1B00; uint64_t unk1B08; uint64_t unk1B10; uint64_t unk1B18; uint64_t unk1B20; uint64_t unk1B28; uint64_t unk1B30; uint64_t unk1B38; uint64_t unk1B40; uint64_t unk1B48; uint64_t unk1B50; uint64_t unk1B58; uint64_t unk1B60; uint64_t unk1B68; uint64_t unk1B70; uint64_t unk1B78; uint64_t unk1B80; uint64_t unk1B88; uint64_t unk1B90; uint64_t unk1B98; uint64_t unk1BA0; uint64_t unk1BA8; uint64_t unk1BB0; uint64_t unk1BB8; uint64_t unk1BC0; uint64_t unk1BC8; uint64_t unk1BD0; uint64_t unk1BD8; uint64_t unk1BE0; uint64_t unk1BE8; uint64_t unk1BF0; uint64_t unk1BF8; uint64_t unk1C00; uint64_t unk1C08; uint64_t unk1C10; uint64_t unk1C18; uint64_t unk1C20; uint64_t unk1C28; uint64_t unk1C30; uint64_t unk1C38; uint64_t unk1C40; uint64_t unk1C48; uint64_t unk1C50; uint64_t unk1C58; uint64_t unk1C60; uint64_t unk1C68; uint64_t unk1C70; uint64_t unk1C78; uint64_t unk1C80; uint64_t unk1C88; uint64_t unk1C90; uint64_t unk1C98; uint64_t unk1CA0; uint64_t unk1CA8; uint64_t unk1CB0; uint64_t unk1CB8; uint64_t unk1CC0; uint64_t unk1CC8; uint64_t unk1CD0; uint64_t unk1CD8; uint64_t unk1CE0; uint64_t unk1CE8; uint64_t unk1CF0; uint64_t unk1CF8; uint64_t unk1D00; uint64_t unk1D08; uint64_t unk1D10; uint64_t unk1D18; uint64_t unk1D20; uint64_t unk1D28; uint64_t unk1D30; uint64_t unk1D38; uint64_t unk1D40; uint64_t unk1D48; uint64_t unk1D50; uint64_t unk1D58; uint64_t unk1D60; uint64_t unk1D68; uint64_t unk1D70; uint64_t unk1D78; uint64_t unk1D80; uint64_t unk1D88; uint64_t unk1D90; uint64_t unk1D98; uint64_t unk1DA0; uint64_t unk1DA8; uint64_t unk1DB0; uint64_t unk1DB8; uint64_t unk1DC0; uint64_t unk1DC8; uint64_t unk1DD0; uint64_t unk1DD8; uint64_t unk1DE0; uint64_t unk1DE8; uint64_t unk1DF0; uint64_t unk1DF8; uint64_t unk1E00; uint64_t unk1E08; }; } }

    namespace hks
    {
        enum AllocTypes
        {
            HKS_MEMTYPE_DYNAMICVECTOR = 0x21
        };

        void* getMemoryNoHeader(lua_State* s, size_t size, AllocTypes type);

        template<class T, int N, int P>
        class HksDynamicVector
        {
        public:
            struct Chunk
            {
                Chunk(Chunk* prev) : m_items(m_data), m_next(0), m_prev(prev)
                {
                    prev->m_next = this;
                }

                T      m_data[N];
                T*     m_items;
                Chunk* m_next;
                Chunk* m_prev;
            };

            // Appends one slot and returns it; a new chunk is allocated when the current one is full.
            // src: PC_PDB_2019 0x141a54e70
            T& increment()
            {
                T* result = m_free;
                m_last = result;
                m_free = result + 1;
                if (m_free >= m_current->m_items + N)
                {
                    if (m_current->m_next)
                    {
                        m_current = m_current->m_next;
                    }
                    else
                    {
                        void* mem = getMemoryNoHeader(m_state, sizeof(Chunk), HKS_MEMTYPE_DYNAMICVECTOR);
                        Chunk* chunk = mem ? new (mem) Chunk(m_current) : 0;
                        m_capacity += N;
                        m_current = chunk;
                    }
                    m_free = m_current->m_items;
                }
                ++m_count;
                return *result;
            }

            lua_State* m_state;
            Chunk      m_firstChunk;
            Chunk*     m_head;
            Chunk*     m_current;
            T*         m_last;
            T*         m_free;
            int        m_count;
            int        m_capacity;
        };

        template hks::CodeGenerator::FunctionGenerationState& HksDynamicVector<hks::CodeGenerator::FunctionGenerationState, 4, 4>::increment();
    }
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_increment_FunctionGenerationState_4

// @f4 0x141a54f50  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:435
namespace ns_hkbInternal_hks_HksDynamicVector_increment_LoopState {
namespace hkbInternal
{
    struct lua_State;

    namespace hks { namespace CodeGenerator { class LoopState { public: uint64_t unk00; uint64_t unk08; uint64_t unk10; }; } }

    namespace hks
    {
        enum AllocTypes
        {
            HKS_MEMTYPE_DYNAMICVECTOR = 0x21
        };

        void* getMemoryNoHeader(lua_State* s, size_t size, AllocTypes type);

        template<class T, int N, int P>
        class HksDynamicVector
        {
        public:
            struct Chunk
            {
                Chunk(Chunk* prev) : m_items(m_data), m_next(0), m_prev(prev)
                {
                    prev->m_next = this;
                }

                T      m_data[N];
                T*     m_items;
                Chunk* m_next;
                Chunk* m_prev;
            };

            // Appends one slot and returns it; a new chunk is allocated when the current one is full.
            // src: PC_PDB_2019 0x141a54f50
            T& increment()
            {
                T* result = m_free;
                m_last = result;
                m_free = result + 1;
                if (m_free >= m_current->m_items + N)
                {
                    if (m_current->m_next)
                    {
                        m_current = m_current->m_next;
                    }
                    else
                    {
                        void* mem = getMemoryNoHeader(m_state, sizeof(Chunk), HKS_MEMTYPE_DYNAMICVECTOR);
                        Chunk* chunk = mem ? new (mem) Chunk(m_current) : 0;
                        m_capacity += N;
                        m_current = chunk;
                    }
                    m_free = m_current->m_items;
                }
                ++m_count;
                return *result;
            }

            lua_State* m_state;
            Chunk      m_firstChunk;
            Chunk*     m_head;
            Chunk*     m_current;
            T*         m_last;
            T*         m_free;
            int        m_count;
            int        m_capacity;
        };

        template hks::CodeGenerator::LoopState& HksDynamicVector<hks::CodeGenerator::LoopState, 4, 2>::increment();
    }
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_increment_LoopState

// @f4 0x141a55010  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:435
namespace ns_hkbInternal_hks_HksDynamicVector_increment_FunctionGenerationState_TypeInfo {
namespace hkbInternal
{
    struct lua_State;

    namespace hks { namespace CodeGenerator { namespace FunctionGenerationState { class TypeInfo { public: uint64_t unk00; uint64_t unk08; uint64_t unk10; }; } } }

    namespace hks
    {
        enum AllocTypes
        {
            HKS_MEMTYPE_DYNAMICVECTOR = 0x21
        };

        void* getMemoryNoHeader(lua_State* s, size_t size, AllocTypes type);

        template<class T, int N, int P>
        class HksDynamicVector
        {
        public:
            struct Chunk
            {
                Chunk(Chunk* prev) : m_items(m_data), m_next(0), m_prev(prev)
                {
                    prev->m_next = this;
                }

                T      m_data[N];
                T*     m_items;
                Chunk* m_next;
                Chunk* m_prev;
            };

            // Appends one slot and returns it; a new chunk is allocated when the current one is full.
            // src: PC_PDB_2019 0x141a55010
            T& increment()
            {
                T* result = m_free;
                m_last = result;
                m_free = result + 1;
                if (m_free >= m_current->m_items + N)
                {
                    if (m_current->m_next)
                    {
                        m_current = m_current->m_next;
                    }
                    else
                    {
                        void* mem = getMemoryNoHeader(m_state, sizeof(Chunk), HKS_MEMTYPE_DYNAMICVECTOR);
                        Chunk* chunk = mem ? new (mem) Chunk(m_current) : 0;
                        m_capacity += N;
                        m_current = chunk;
                    }
                    m_free = m_current->m_items;
                }
                ++m_count;
                return *result;
            }

            lua_State* m_state;
            Chunk      m_firstChunk;
            Chunk*     m_head;
            Chunk*     m_current;
            T*         m_last;
            T*         m_free;
            int        m_count;
            int        m_capacity;
        };

        template hks::CodeGenerator::FunctionGenerationState::TypeInfo& HksDynamicVector<hks::CodeGenerator::FunctionGenerationState::TypeInfo, 4, 2>::increment();
    }
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_increment_FunctionGenerationState_TypeInfo

// @f4 0x141a550d0  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:435
namespace ns_hkbInternal_hks_HksDynamicVector_increment_TypeInfo_16 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks { namespace CodeGenerator { namespace FunctionGenerationState { class TypeInfo { public: uint64_t unk00; uint64_t unk08; uint64_t unk10; }; } } }

    namespace hks
    {
        enum AllocTypes
        {
            HKS_MEMTYPE_DYNAMICVECTOR = 0x21
        };

        void* getMemoryNoHeader(lua_State* s, size_t size, AllocTypes type);

        template<class T, int N, int P>
        class HksDynamicVector
        {
        public:
            struct Chunk
            {
                Chunk(Chunk* prev) : m_items(m_data), m_next(0), m_prev(prev)
                {
                    prev->m_next = this;
                }

                T      m_data[N];
                T*     m_items;
                Chunk* m_next;
                Chunk* m_prev;
            };

            // Appends one slot and returns it; a new chunk is allocated when the current one is full.
            // src: PC_PDB_2019 0x141a550d0
            T& increment()
            {
                T* result = m_free;
                m_last = result;
                m_free = result + 1;
                if (m_free >= m_current->m_items + N)
                {
                    if (m_current->m_next)
                    {
                        m_current = m_current->m_next;
                    }
                    else
                    {
                        void* mem = getMemoryNoHeader(m_state, sizeof(Chunk), HKS_MEMTYPE_DYNAMICVECTOR);
                        Chunk* chunk = mem ? new (mem) Chunk(m_current) : 0;
                        m_capacity += N;
                        m_current = chunk;
                    }
                    m_free = m_current->m_items;
                }
                ++m_count;
                return *result;
            }

            lua_State* m_state;
            Chunk      m_firstChunk;
            Chunk*     m_head;
            Chunk*     m_current;
            T*         m_last;
            T*         m_free;
            int        m_count;
            int        m_capacity;
        };

        template hks::CodeGenerator::FunctionGenerationState::TypeInfo& HksDynamicVector<hks::CodeGenerator::FunctionGenerationState::TypeInfo, 16, 2>::increment();
    }
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_increment_TypeInfo_16

// @f4 0x141a551b0  Havok/script/vm/virtualmachine/compiler/hksbuffer.h:435
namespace ns_hkbInternal_hks_HksDynamicVector_increment_UpvalueDescription {
namespace hkbInternal
{
    struct lua_State;

    namespace hks { namespace CodeGenerator { class UpvalueDescription { public: uint64_t unk00; uint64_t unk08; }; } }

    namespace hks
    {
        enum AllocTypes
        {
            HKS_MEMTYPE_DYNAMICVECTOR = 0x21
        };

        void* getMemoryNoHeader(lua_State* s, size_t size, AllocTypes type);

        template<class T, int N, int P>
        class HksDynamicVector
        {
        public:
            struct Chunk
            {
                Chunk(Chunk* prev) : m_items(m_data), m_next(0), m_prev(prev)
                {
                    prev->m_next = this;
                }

                T      m_data[N];
                T*     m_items;
                Chunk* m_next;
                Chunk* m_prev;
            };

            // Appends one slot and returns it; a new chunk is allocated when the current one is full.
            // src: PC_PDB_2019 0x141a551b0
            T& increment()
            {
                T* result = m_free;
                m_last = result;
                m_free = result + 1;
                if (m_free >= m_current->m_items + N)
                {
                    if (m_current->m_next)
                    {
                        m_current = m_current->m_next;
                    }
                    else
                    {
                        void* mem = getMemoryNoHeader(m_state, sizeof(Chunk), HKS_MEMTYPE_DYNAMICVECTOR);
                        Chunk* chunk = mem ? new (mem) Chunk(m_current) : 0;
                        m_capacity += N;
                        m_current = chunk;
                    }
                    m_free = m_current->m_items;
                }
                ++m_count;
                return *result;
            }

            lua_State* m_state;
            Chunk      m_firstChunk;
            Chunk*     m_head;
            Chunk*     m_current;
            T*         m_last;
            T*         m_free;
            int        m_count;
            int        m_capacity;
        };

        template hks::CodeGenerator::UpvalueDescription& HksDynamicVector<hks::CodeGenerator::UpvalueDescription, 8, 2>::increment();
    }
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_increment_UpvalueDescription

// @f4 0x141a55410  Havok/script/vm/virtualmachine/string/InternString.h:92
namespace ns_hkbInternal_hks_InternString_init {
namespace hkbInternal { namespace hks {

struct InternString
{
    unsigned __int64 m_unk00;
    unsigned __int64 m_lengthbits;
    unsigned int m_hash;
    char m_data[30];

    // src: PC_PDB_2019 0x141a55410
    void init(unsigned __int64 length, unsigned int hash, char const* data);
};

}}

extern "C" void* memcpy(void* dest, const void* src, unsigned __int64 count);

// src: PC_PDB_2019 0x141a55410
void hkbInternal::hks::InternString::init(unsigned __int64 length, unsigned int hash, char const* data)
{
    m_hash = hash;
    m_lengthbits = length;
    memcpy(m_data, data, length);
    m_data[length] = 0;
}
}   // namespace ns_hkbInternal_hks_InternString_init

// @f4 0x141a55450  Havok/script/vm/virtualmachine/visitors/HeapVisitor.h:58
namespace ns_hkbInternal_hks_Visitor_Node_insert {
struct Node
{
    uint64_t obj;
    Node* left;
    Node* right;
};

struct TreeRoot
{
    uint64_t key;
    Node* left;
    Node* right;
};

void hkbInternal_hks_Visitor_Node_insert(TreeRoot* root, Node* n)
{
    uint64_t nodeKey = n->obj;
    Node* current = (Node*)root;

    for (;;)
    {
        uint64_t currentKey = current->obj;
        if (nodeKey < currentKey)
        {
            Node* left = current->left;
            if (left == 0)
            {
                current->left = n;
                return;
            }
            current = left;
        }
        else if (nodeKey > currentKey)
        {
            Node* right = current->right;
            if (right == 0)
            {
                current->right = n;
                return;
            }
            current = right;
        }
        else
        {
            return;
        }
    }
}
}   // namespace ns_hkbInternal_hks_Visitor_Node_insert

// @f4 0x141a55490  Havok/script/vm/virtualmachine/string/InternString.cpp:150
namespace ns_hkbInternal_hks_StringTable_insert {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct InternString;

struct StringTable
{
    InternString** data;
    uint8_t unknown008[4];
    uint32_t mask;
    uint8_t unknown010[8];
    void insert(InternString* datum, const uint32_t hash);
};

void StringTable::insert(InternString* datum, const uint32_t hash)
{
    uint32_t index = hash;
    while (data[index & mask] != 0)
        ++index;
    data[index & mask] = datum;
}
}   // namespace ns_hkbInternal_hks_StringTable_insert

// @f4 0x141a554d0  Havok/script/vm/virtualmachine/hksstruct.inl:88
namespace ns_hkbInternal_hks_StructInst_insert {
namespace hkbInternal {

struct lua_State;
namespace hks { class InternString; class HashTable; class GenericChunkHeader; class StructSlot; }

union HksValue { hks::InternString* str; void* ptr; unsigned long long raw; };
struct HksObject { unsigned int t; HksValue v; };

namespace hks {

class StructSlot {
public:
    InternString* m_name;
    unsigned short m_protoIndex;
    unsigned char m_type;
    unsigned char pad0b[6];
    unsigned char m_slotIndex;
    unsigned char pad12[6];
};

class StructProto {
public:
    unsigned long long m_numSlots;
    unsigned char pad[0x18];
    StructSlot m_slots[1];
};

class ChunkHeader { public: unsigned char pad[0x10]; };

class StructInst : public ChunkHeader {
public:
    void insert(lua_State* s, const HksObject* key, const HksObject* value);

    unsigned char pad10[8];
    StructProto* m_proto;
    unsigned char m_slotStorage[0x100];
};

class HashTable {
public:
    void insertString(lua_State* s, InternString* key, const HksObject* value);
    void tableInsert(lua_State* s, const HksObject* key, const HksObject* value);
};

class GarbageCollector {
public:
    unsigned char pad[0x60];
    int m_state;
    void writeBarrier(const GenericChunkHeader* header, const HksObject* value);
};

namespace StructUtil {
void throwTypeError(lua_State* s, const StructSlot* slot, const HksObject* value, const char* fmt, ...);
}

}

struct lua_State {
    unsigned char pad[0x10];
    hks::GarbageCollector* m_global;
};

namespace hks {

extern const char str_Type_check_failed[];
extern "C" HashTable* hkbInternal_hks_StructInst_ensureBackTableForStringInsert(StructInst* self, lua_State* s, unsigned a, unsigned b, InternString* key);
extern "C" HashTable* hkbInternal_hks_StructInst_ensureBackTableForInsert(StructInst* self, lua_State* s, unsigned a, unsigned b, const HksObject* key);
extern "C" void hkbInternal_hks_HashTable_insertString(HashTable* table, lua_State* s, InternString* key, const HksObject* value);
extern "C" void hkbInternal_hks_HashTable_tableInsert(HashTable* table, lua_State* s, const HksObject* key, const HksObject* value);
extern "C" void hkbInternal_hks_StructUtil_throwTypeError_lua_State(lua_State* s, const StructSlot* slot, const HksObject* value, const char* fmt, ...);
extern "C" void hkbInternal_hks_GarbageCollector_writeBarrier(GarbageCollector* gc, const GenericChunkHeader* header, const HksObject* value);

class ObjHeader { public: unsigned char pad[0x14]; unsigned short m_protoIndex; };
class ObjRef { public: unsigned char pad[0x18]; ObjHeader* m_header; };

// src: PC_PDB_2019 0x141a554d0
void StructInst::insert(lua_State* s, const HksObject* key, const HksObject* value)
{
    if ((key->t & 0xf) == 4) {
        StructProto* proto = m_proto;
        InternString* str = key->v.str;
        const StructSlot* slot = 0;
        for (unsigned long long i = 0; i < proto->m_numSlots; ++i) {
            if (proto->m_slots[i].m_name == str) {
                slot = &proto->m_slots[i];
                break;
            }
        }
        if (!slot) {
            HashTable* table = hkbInternal_hks_StructInst_ensureBackTableForStringInsert(this, s, 0, 1, str);
            hkbInternal_hks_HashTable_insertString(table, s, str, value);
            return;
        }
        unsigned int valueType = value->t & 0xf;
        if (valueType != 0 && slot->m_type != 0) {
            if (valueType != slot->m_type
                || (slot->m_type == 12 && ((ObjRef*)value->v.ptr)->m_header->m_protoIndex != slot->m_protoIndex))
                hkbInternal_hks_StructUtil_throwTypeError_lua_State(s, slot, value, str_Type_check_failed);
        }
        unsigned int idx = slot->m_slotIndex;
        unsigned char* typeBase = (unsigned char*)this + (idx & 7);
        typeBase[(idx & ~7ull) * 8 + 0x10] = (unsigned char)(value->t & 0xf);
        *(void**)((unsigned char*)this + 0x10 + (unsigned long long)slot->m_slotIndex * 8) = value->v.ptr;
        GarbageCollector* gc = (GarbageCollector*)((unsigned char*)s->m_global + 0x58);
        if (gc->m_state == 1)
            hkbInternal_hks_GarbageCollector_writeBarrier(gc, (const GenericChunkHeader*)this, value);
    } else {
        HashTable* table = hkbInternal_hks_StructInst_ensureBackTableForInsert(this, s, 0, 1, key);
        hkbInternal_hks_HashTable_tableInsert(table, s, key, value);
    }
}

}
}
}   // namespace ns_hkbInternal_hks_StructInst_insert

// @f4 0x141a55640  Havok/script/vm/virtualmachine/hksstruct.inl:156
void* hkbInternal_hks_StructInst_ensureBackTableForNumberInsert(void* self, void* a, uint32_t b, uint32_t c, float d);
void hkbInternal_hks_HashTable_insertNumber(void* result, void* a, float b, void* c);

void hkbInternal_hks_StructInst_insertNumber(void* self, void* a, float b, void* c)
{
    void* result = hkbInternal_hks_StructInst_ensureBackTableForNumberInsert(self, a, 0, 0, b);
    hkbInternal_hks_HashTable_insertNumber(result, a, b, c);
}

// @f4 0x141a55690  Havok/script/vm/virtualmachine/hksstruct.inl:161
namespace ns_hkbInternal_hks_StructInst_insertString {
namespace hkbInternal
{
struct lua_State;
struct HksObject;
namespace hks
{
class GenericChunkHeader;
class InternString;
class StructSlot;
struct HashTable;
class GarbageCollector;
namespace StructUtil {}
class StructInst;
}
}

namespace hkbInternal
{
namespace hks
{
struct HksGlobal;
}
struct HksObject
{
    uint32_t t;
    uint8_t pad04[4];
    uint64_t v;
};
struct lua_State
{
    uint8_t pad[0x10];
    hks::HksGlobal* m_global;
};
}

namespace hkbInternal
{
namespace hks
{
struct HashTable
{
    uint64_t count;
    uint8_t pad08[0x18];
    struct Entry
    {
        InternString* key;
        uint8_t pad[0x10];
    } entries[1];

    void insertString(lua_State* s, InternString* key, HksObject const* value);
};

class StructSlot
{
public:
    void* key;
    uint16_t typeCode;
    uint8_t type;
    uint8_t pad0b[6];
    uint8_t slotIndex;
};

struct TypeInfo
{
    uint8_t pad[0x14];
    uint16_t code;
};

class GarbageCollector
{
public:
    uint8_t pad[0x60];
    uint32_t flag;

    void writeBarrier(GenericChunkHeader const* source, HksObject const* value);
};

struct HksGlobal
{
    uint8_t pad[0x58];
    GarbageCollector collector;
};

namespace StructUtil
{
void throwTypeError(lua_State* s, StructSlot const* slot, HksObject const* value, char const* message, ...);
}

class StructInst
{
public:
    uint8_t pad[0x10];
    uint64_t slots[1];

    HashTable* ensureBackTableForStringInsert(lua_State* s, uint32_t a, uint32_t b, InternString* key);
    void insertString(lua_State* s, InternString* key, HksObject const* value);
};
}
}

// src: PC_PDB_2019 0x141a55690
void hkbInternal::hks::StructInst::insertString(hkbInternal::lua_State* s, hkbInternal::hks::InternString* key, hkbInternal::HksObject const* value)
{
    HashTable* table = *(HashTable**)((uint8_t*)this + 0x18);
    uint64_t count = table->count;
    uint64_t index = 0;

    if (count)
    {
        do
        {
            if (table->entries[index].key == key)
                goto found;
            ++index;
        } while (index < count);
    }

notfound:
    {
        HashTable* back = ensureBackTableForStringInsert(s, 0, 1, key);
        back->insertString(s, key, value);
        return;
    }

found:
    StructSlot* slot = (StructSlot*)&table->entries[index];
    if (!slot)
        goto notfound;

    uint32_t valueType = *(uint32_t*)value & 0xf;
    if (valueType)
    {
        uint8_t slotType = slot->type;
        if (slotType)
        {
            if (valueType != slotType)
            {
                err:
                StructUtil::throwTypeError(s, slot, value, "Type check failed:");
                goto after;
            }
            if (slotType == 0xc)
            {
                uint64_t data = *(uint64_t*)((uint8_t*)value + 8);
                TypeInfo* info = *(TypeInfo**)(data + 0x18);
                if (info->code != slot->typeCode)
                    goto err;
            }
        }
    }
after:

    uint32_t slotIndex = slot->slotIndex;
    uint64_t low = slotIndex & 7;
    uint64_t high = slotIndex & 0xfffffffffffffff8ULL;
    *(uint8_t*)((uint8_t*)this + 0x10 + high * 8 + low) = (uint8_t)(value->t & 0xf);
    *(uint64_t*)((uint8_t*)this + 0x10 + (uint64_t)slot->slotIndex * 8) = value->v;

    GarbageCollector* collector = (GarbageCollector*)((uint8_t*)s->m_global + 0x58);
    if (collector->flag == 1)
        collector->writeBarrier((GenericChunkHeader const*)this, value);
}
}   // namespace ns_hkbInternal_hks_StructInst_insertString

// @f4 0x141a557c0  Havok/script/vm/virtualmachine/string/InternString.h:199
namespace ns_hkbInternal_hks_StringTable_intern {
namespace hks {

struct lua_State;

extern "C" {
void* __fastcall hkbInternal_hks_StringTable_internHashed(void* st, lua_State* s, const char* str, size_t len, uint32_t hash);
}

static __forceinline uint32_t rot32(uint32_t x, uint32_t k) {
    return (x << k) | (x >> (32 - k));
}

static __forceinline uint32_t stringHash_inline(const char* str, size_t len) {
    uint32_t a, b, c;
    a = b = c = 0x6b6f7265u + static_cast<uint32_t>(len);
    size_t n = (len < 31) ? len : 31;

    if (n > 12) {
        a += reinterpret_cast<const uint32_t*>(str)[0];
        b += reinterpret_cast<const uint32_t*>(str)[1];
        c += reinterpret_cast<const uint32_t*>(str)[2];
        a -= c; a ^= rot32(c, 4);  c += b;
        b -= a; b ^= rot32(a, 6);  a += c;
        c -= b; c ^= rot32(b, 8);  b += a;
        a -= c; a ^= rot32(c, 16); c += b;
        b -= a; b ^= rot32(a, 19); a += c;
        c -= b; c ^= rot32(b, 4);  b += a;
        n -= 12;
        str += 12;
    }
    if (n > 12) {
        a += reinterpret_cast<const uint32_t*>(str)[0];
        b += reinterpret_cast<const uint32_t*>(str)[1];
        c += reinterpret_cast<const uint32_t*>(str)[2];
        a -= c; a ^= rot32(c, 4);  c += b;
        b -= a; b ^= rot32(a, 6);  a += c;
        c -= b; c ^= rot32(b, 8);  b += a;
        a -= c; a ^= rot32(c, 16); c += b;
        b -= a; b ^= rot32(a, 19); a += c;
        c -= b; c ^= rot32(b, 4);  b += a;
        n -= 12;
        str += 12;
    }

    const uint8_t* k8 = reinterpret_cast<const uint8_t*>(str);
    const uint32_t* k = reinterpret_cast<const uint32_t*>(str);
    switch (n) {
        case 12: c += k[2]; b += k[1]; a += k[0]; break;
        case 11: c += static_cast<uint32_t>(k8[10]) << 8;
        case 10: c += static_cast<uint32_t>(k8[9]) << 16;
        case 9:  c += static_cast<uint32_t>(k8[8]) << 24;
        case 8:  b += k[1]; a += k[0]; break;
        case 7:  b += static_cast<uint32_t>(k8[6]) << 8;
        case 6:  b += static_cast<uint32_t>(k8[5]) << 16;
        case 5:  b += static_cast<uint32_t>(k8[4]) << 24;
        case 4:  a += k[0]; break;
        case 3:  a += static_cast<uint32_t>(k8[2]) << 8;
        case 2:  a += static_cast<uint32_t>(k8[1]) << 16;
        case 1:  a += static_cast<uint32_t>(k8[0]) << 24; break;
        case 0:  return c;
    }

    c ^= b; c -= rot32(b, 14);
    a ^= c; a -= rot32(c, 11);
    b ^= a; b -= rot32(a, 25);
    c ^= b; c -= rot32(b, 16);
    a ^= c; a -= rot32(c, 4);
    b ^= a; b -= rot32(a, 14);
    c ^= b; c -= rot32(b, 24);
    return c;
}

struct StringTable {
    void* intern(lua_State* s, const char* str, size_t len);
};

// Hashes a string and interns it in this string table.
// src: PC_PDB_2019 0x141a557c0
void* StringTable::intern(lua_State* s, const char* data, size_t length) {
    return hkbInternal_hks_StringTable_internHashed(this, s, data, length, stringHash_inline(data, length));
}

} // namespace hks
}   // namespace ns_hkbInternal_hks_StringTable_intern

// @f4 0x141a55a10  Havok/script/vm/virtualmachine/State.h:464
namespace ns_hkbInternal_hks_intern_string {
namespace hkbInternal {
namespace hks {
class InternString;
struct lua_State;
class StringTable {};
struct GlobalState {
  char sharedState[0x1a8];
  StringTable strings;
};
extern InternString *hkbInternal_hks_StringTable_internHashed(StringTable *, lua_State *, const char *,
                                   size_t, unsigned);
struct lua_State {
  char threadState[16];
  GlobalState *global;
};
inline void mix(unsigned &a, unsigned &b, unsigned &c, const unsigned char *p) {
  const unsigned *w = reinterpret_cast<const unsigned *>(p);
  a += w[0];
  b += w[1];
  c += w[2];
  a -= c;
  a ^= _rotl(c, 4);
  c += b;
  b -= a;
  b ^= _rotl(a, 6);
  a += c;
  c -= b;
  c ^= _rotl(b, 8);
  b += a;
  a -= c;
  a ^= _rotl(c, 16);
  c += b;
  b -= a;
  b ^= _rotr(a, 13);
  a += c;
  c -= b;
  c ^= _rotl(b, 4);
  b += a;
}
__forceinline unsigned hashString(const char *s, size_t length) {
  const unsigned char *p = reinterpret_cast<const unsigned char *>(s);
  unsigned a, b, c;
  a = b = c = 0x6b6f7265U + static_cast<unsigned>(length);
  size_t remaining = length < 31 ? length : 31;
  if (remaining > 12) {
    mix(a, b, c, p);
    remaining -= 12;
    p += 12;
  }
  if (remaining > 12) {
    mix(a, b, c, p);
    remaining -= 12;
    p += 12;
  }
  const unsigned *w = reinterpret_cast<const unsigned *>(p);
  switch (remaining) {
  case 12:
    c += w[2];
    b += w[1];
    a += w[0];
    break;
  case 11:
    c += unsigned(p[10]) << 8;
  case 10:
    c += unsigned(p[9]) << 16;
  case 9:
    c += unsigned(p[8]) << 24;
  case 8:
    b += w[1];
    a += w[0];
    break;
  case 7:
    b += unsigned(p[6]) << 8;
  case 6:
    b += unsigned(p[5]) << 16;
  case 5:
    b += unsigned(p[4]) << 24;
  case 4:
    a += w[0];
    break;
  case 3:
    a += unsigned(p[2]) << 8;
  case 2:
    a += unsigned(p[1]) << 16;
  case 1:
    a += unsigned(p[0]) << 24;
    break;
  case 0:
    return c;
  }
  c ^= b;
  c -= _rotl(b, 14);
  a ^= c;
  a -= _rotl(c, 11);
  b ^= a;
  b -= _rotr(a, 7);
  c ^= b;
  c -= _rotl(b, 16);
  a ^= c;
  a -= _rotl(c, 4);
  b ^= a;
  b -= _rotl(a, 14);
  c ^= b;
  c -= _rotr(b, 8);
  return c;
}
// src: PC_PDB_2019 0x141a55a10
InternString *intern_string(lua_State *s, const char *ss, size_t len) {
  StringTable *table = &s->global->strings;
  return hkbInternal_hks_StringTable_internHashed(table, s, ss, len, hashString(ss, len));
}
} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_intern_string

// @f4 0x141a55df0  VC/math.h:525
namespace ns_ldexp {
// src: PC_PDB_2019 0x141a55df0

// The runtime's ldexp, imported.
extern "C" __declspec(dllimport) double __cdecl ldexp(double m, int e);

float ldexp(float _X, int _Y)
{
    return (float)ldexp((double)_X, _Y);
}
}   // namespace ns_ldexp

// @f4 0x141a55f20  Havok/script/vm/virtualmachine/lua_impl.inl:1136
// A Lua state: the call stack at +0x18, the API stack bounds at +0x48 and +0x58.
struct LuaState {
    void* unk00;
    void* unk08;
    void* unk10;
    void* m_callStack;  // 18
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    char* m_apistack;  // 48
    void* unk50;
    char* m_apistack_end;  // 58
};

extern "C" void hkbInternal_hks_CallStack_growApiStack(void* stack, LuaState* s, int extra);

// Reserves slots on the Lua API stack when the requested top is past its end.
int hkbInternal_lua_checkstack(LuaState* s, int extra)
{
    if (extra <= 0) return 1;
    long long count = extra;
    if (s->m_apistack + (count << 4) > s->m_apistack_end)
        hkbInternal_hks_CallStack_growApiStack(&s->m_callStack, s, extra);
    return 1;
}

// @f4 0x141a55f80  Havok/script/vm/virtualmachine/lua_impl.inl:1115
void hkbInternal_hksi_lua_getfield();

void hkbInternal_lua_getfield(void)
{
    hkbInternal_hksi_lua_getfield();
    return;
}

// @f4 0x141a55f90  Havok/script/vm/virtualmachine/lua_impl.inl:1171
namespace ns_hkbInternal_lua_getglobal {
void hkbInternal_hksi_lua_getglobal();

void hkbInternal_lua_getglobal(void)
{
    hkbInternal_hksi_lua_getglobal();
    return;
}
}   // namespace ns_hkbInternal_lua_getglobal

// @f4 0x141a55fa0  Havok/script/vm/virtualmachine/lua_impl.inl:1207
void hkbInternal_hksi_lua_getmetatable();

void hkbInternal_lua_getmetatable(void)
{
    hkbInternal_hksi_lua_getmetatable();
    return;
}

// @f4 0x141a55fb0  Havok/script/vm/virtualmachine/lua_impl.inl:1250
void hkbInternal_hksi_lua_gettable();

void hkbInternal_lua_gettable(void)
{
    hkbInternal_hksi_lua_gettable();
    return;
}

// @f4 0x141a55fc0  Havok/script/vm/virtualmachine/lua_impl.inl:784
namespace ns_hkbInternal_lua_gettop {
struct lua_State {
    uint8_t unk00[0x48];
    int64_t unk48;
    int64_t unk50;
};

int64_t hkbInternal_lua_gettop(lua_State* s)
{
    return (s->unk48 - s->unk50) >> 4;
}
}   // namespace ns_hkbInternal_lua_gettop

// @f4 0x141a55fd0  Havok/script/vm/virtualmachine/lua_impl.inl:941
void hkbInternal_hksi_lua_insert();

void hkbInternal_lua_insert(void)
{
    hkbInternal_hksi_lua_insert();
    return;
}

// @f4 0x141a55fe0  Havok/script/vm/virtualmachine/lua_impl.inl:169
void hkbInternal_hksi_lua_isboolean();

void hkbInternal_lua_isboolean(void)
{
    hkbInternal_hksi_lua_isboolean();
    return;
}

// @f4 0x141a55ff0  Havok/script/vm/virtualmachine/lua_impl.inl:237
void hkbInternal_hksi_lua_iscfunction();

void hkbInternal_lua_iscfunction(void)
{
    hkbInternal_hksi_lua_iscfunction();
    return;
}

// @f4 0x141a56000  Havok/script/vm/virtualmachine/lua_impl.inl:271
namespace ns_hkbInternal_lua_isfunction {
void hkbInternal_hksi_lua_isfunction();

void hkbInternal_lua_isfunction(void)
{
    hkbInternal_hksi_lua_isfunction();
    return;
}
}   // namespace ns_hkbInternal_lua_isfunction

// @f4 0x141a56010  Havok/script/vm/virtualmachine/lua_impl.inl:254
void hkbInternal_hksi_lua_isifunction();

void hkbInternal_lua_isifunction(void)
{
    hkbInternal_hksi_lua_isifunction();
    return;
}

// @f4 0x141a56020  Havok/script/vm/virtualmachine/lua_impl.inl:186
namespace ns_hkbInternal_lua_isnil {
void hkbInternal_hksi_lua_isnil();

void hkbInternal_lua_isnil(void)
{
    hkbInternal_hksi_lua_isnil();
    return;
}
}   // namespace ns_hkbInternal_lua_isnil

// @f4 0x141a56030  Havok/script/vm/virtualmachine/lua_impl.inl:374
void hkbInternal_hksi_lua_isnone();

void hkbInternal_lua_isnone(void)
{
    hkbInternal_hksi_lua_isnone();
    return;
}

// @f4 0x141a56040  Havok/script/vm/virtualmachine/lua_impl.inl:203
namespace ns_hkbInternal_lua_isnumber {
void hkbInternal_hksi_lua_isnumber();

void hkbInternal_lua_isnumber(void)
{
    hkbInternal_hksi_lua_isnumber();
    return;
}
}   // namespace ns_hkbInternal_lua_isnumber

// @f4 0x141a56050  Havok/script/vm/virtualmachine/lua_impl.inl:288
void hkbInternal_hksi_lua_isstring();

void hkbInternal_lua_isstring(void)
{
    hkbInternal_hksi_lua_isstring();
    return;
}

// @f4 0x141a56060  Havok/script/vm/virtualmachine/lua_impl.inl:305
namespace ns_hkbInternal_lua_istable {
void hkbInternal_hksi_lua_istable();

void hkbInternal_lua_istable(void)
{
    hkbInternal_hksi_lua_istable();
    return;
}
}   // namespace ns_hkbInternal_lua_istable

// @f4 0x141a56070  Havok/script/vm/virtualmachine/lua_impl.inl:341
void hkbInternal_hksi_lua_isthread();

void hkbInternal_lua_isthread(void)
{
    hkbInternal_hksi_lua_isthread();
    return;
}

// @f4 0x141a56080  Havok/script/vm/virtualmachine/lua_impl.inl:358
namespace ns_hkbInternal_lua_isuserdata {
void hkbInternal_hksi_lua_isuserdata();

void hkbInternal_lua_isuserdata(void)
{
    hkbInternal_hksi_lua_isuserdata();
    return;
}
}   // namespace ns_hkbInternal_lua_isuserdata

// @f4 0x141a56090  Havok/script/vm/virtualmachine/lua_impl.inl:1013
void hkbInternal_hksi_lua_lessthan();

void hkbInternal_lua_lessthan(void)
{
    hkbInternal_hksi_lua_lessthan();
    return;
}

// @f4 0x141a560a0  Havok/script/vm/virtualmachine/lua_impl.inl:1389
void hkbInternal_hksi_lua_next();

void hkbInternal_lua_next(void)
{
    hkbInternal_hksi_lua_next();
    return;
}

// @f4 0x141a560b0  Havok/script/vm/virtualmachine/lua_impl.inl:1407
void hkbInternal_hksi_lua_objlen();

void hkbInternal_lua_objlen(void)
{
    hkbInternal_hksi_lua_objlen();
    return;
}

// @f4 0x141a560c0  Havok/script/vm/virtualmachine/lua_impl.inl:829
namespace ns_hkbInternal_lua_pop {
namespace hkbInternal {
namespace hks { struct HksObject { uint32_t t; uint32_t pad; void* v; }; }
struct lua_State {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    hks::HksObject* m_top;   // 48
};
void lua_pop(lua_State* s, int n);
}

// src: PC_PDB_2019 0x141a560c0
void hkbInternal::lua_pop(lua_State* s, int n) {
    s->m_top -= n;
}
}   // namespace ns_hkbInternal_lua_pop

// @f4 0x141a560d0  Havok/script/vm/virtualmachine/lua_impl.inl:391
namespace ns_hkbInternal_lua_pushboolean {
struct lua_State;
struct Object2;

struct lua_State
{
    uint8_t pad0[0x48];
    Object2* m48; // +0x48
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};


void* hkbInternal_lua_pushboolean(lua_State* s, int b)
{
    Object2* value = s->m48;
    s->m48->m0 = 1;
    value->m8 = (b != 0);
    s->m48 = (Object2*)&value->m10;
    return &value->m10;
}
}   // namespace ns_hkbInternal_lua_pushboolean

// @f4 0x141a560f0  Havok/script/vm/virtualmachine/lua_impl.inl:439
namespace ns_hkbInternal_lua_pushinteger {
// Havok Script interpreter types. The shared headers do not declare them.
// src: PC_PDB_2019 0x141a560f0

namespace hkbInternal
{
union HksValue
{
    float m_number; // 0x00
    void* m_pointer;
    unsigned long long m_raw;
};

struct HksObject
{
    unsigned int t; // 0x00
    HksValue v;     // 0x08
};

namespace hks
{
struct ChunkHeader
{
    unsigned int m_type;  // 0x00
    unsigned int m_flags; // 0x04
    void* m_chunk;        // 0x08
};

class HksGlobal;

struct CallStack
{
    char m_data[48]; // 0x00
};

struct ApiStack
{
    HksObject* m_top; // 0x00
};
}

struct lua_State
{
    hks::ChunkHeader m_header;  // 0x00
    hks::HksGlobal* m_global;   // 0x10
    hks::CallStack m_callStack; // 0x18
    hks::ApiStack m_apistack;   // 0x48
};

enum HksObjectType
{
    HKS_OBJECT_TYPE_NUMBER = 3
};

void lua_pushinteger(lua_State* s, int n)
{
    HksObject* top = s->m_apistack.m_top;
    top->t = HKS_OBJECT_TYPE_NUMBER;
    top->v.m_number = (float)n;
    s->m_apistack.m_top = top + 1;
}
}
}   // namespace ns_hkbInternal_lua_pushinteger

// @f4 0x141a56110  Havok/script/vm/virtualmachine/lua_impl.inl:455
void hkbInternal_lua_pushlightuserdata(int64_t s,uint64_t p)
{
  uint32_t *value1;

  value1 = *(uint32_t **)(s + 0x48);
  *(uint64_t *)(value1 + 2) = p;
  *value1 = 2;
  *(uint32_t **)(s + 0x48) = value1 + 4;
  return;
}

// @f4 0x141a56130  Havok/script/vm/virtualmachine/lua_impl.inl:483
void hkbInternal_hksi_lua_pushlstring();

void hkbInternal_lua_pushlstring(void)
{
    hkbInternal_hksi_lua_pushlstring();
    return;
}

// @f4 0x141a56140  Havok/script/vm/virtualmachine/lua_impl.inl:471
namespace ns_hkbInternal_lua_pushlstring_forceinlined {
namespace hkbInternal {

struct HksObj {
    uint32_t t;
    void* v;
};

struct lua_State {
    uint8_t pad00[0x48];
    HksObj* top;
};

extern "C" {
HksObj __fastcall hkbInternal_hks_obj_newlstringhashed(lua_State* s, const char* str, size_t len, uint32_t hash);
}

static __forceinline uint32_t rot32(uint32_t x, uint32_t k) {
    return (x << k) | (x >> (32 - k));
}

static __forceinline uint32_t stringHash_inline(const char* str, size_t len) {
    uint32_t a, b, c;
    a = b = c = 0x6b6f7265u + static_cast<uint32_t>(len);
    size_t n = (len < 31) ? len : 31;

    if (n > 12) {
        a += reinterpret_cast<const uint32_t*>(str)[0];
        b += reinterpret_cast<const uint32_t*>(str)[1];
        c += reinterpret_cast<const uint32_t*>(str)[2];
        a -= c; a ^= rot32(c, 4);  c += b;
        b -= a; b ^= rot32(a, 6);  a += c;
        c -= b; c ^= rot32(b, 8);  b += a;
        a -= c; a ^= rot32(c, 16); c += b;
        b -= a; b ^= rot32(a, 19); a += c;
        c -= b; c ^= rot32(b, 4);  b += a;
        n -= 12;
        str += 12;
    }
    if (n > 12) {
        a += reinterpret_cast<const uint32_t*>(str)[0];
        b += reinterpret_cast<const uint32_t*>(str)[1];
        c += reinterpret_cast<const uint32_t*>(str)[2];
        a -= c; a ^= rot32(c, 4);  c += b;
        b -= a; b ^= rot32(a, 6);  a += c;
        c -= b; c ^= rot32(b, 8);  b += a;
        a -= c; a ^= rot32(c, 16); c += b;
        b -= a; b ^= rot32(a, 19); a += c;
        c -= b; c ^= rot32(b, 4);  b += a;
        n -= 12;
        str += 12;
    }

    const uint8_t* k8 = reinterpret_cast<const uint8_t*>(str);
    const uint32_t* k = reinterpret_cast<const uint32_t*>(str);
    switch (n) {
        case 12: c += k[2]; b += k[1]; a += k[0]; break;
        case 11: c += static_cast<uint32_t>(k8[10]) << 8;
        case 10: c += static_cast<uint32_t>(k8[9]) << 16;
        case 9:  c += static_cast<uint32_t>(k8[8]) << 24;
        case 8:  b += k[1]; a += k[0]; break;
        case 7:  b += static_cast<uint32_t>(k8[6]) << 8;
        case 6:  b += static_cast<uint32_t>(k8[5]) << 16;
        case 5:  b += static_cast<uint32_t>(k8[4]) << 24;
        case 4:  a += k[0]; break;
        case 3:  a += static_cast<uint32_t>(k8[2]) << 8;
        case 2:  a += static_cast<uint32_t>(k8[1]) << 16;
        case 1:  a += static_cast<uint32_t>(k8[0]) << 24; break;
        case 0:  return c;
    }

    c ^= b; c -= rot32(b, 14);
    a ^= c; a -= rot32(c, 11);
    b ^= a; b -= rot32(a, 25);
    c ^= b; c -= rot32(b, 16);
    a ^= c; a -= rot32(c, 4);
    b ^= a; b -= rot32(a, 14);
    c ^= b; c -= rot32(b, 24);
    return c;
}

// Hashes and interns a length-delimited string and pushes it onto the Lua stack.
// src: PC_PDB_2019 0x141a56140
void lua_pushlstring_forceinlined(lua_State* s, const char* str, size_t l) {
    HksObj obj = hkbInternal_hks_obj_newlstringhashed(s, str, l, stringHash_inline(str, l));
    HksObj* top = s->top;
    *top = obj;
    s->top = top + 1;
}

} // namespace hkbInternal
}   // namespace ns_hkbInternal_lua_pushlstring_forceinlined

// @f4 0x141a563e0  Havok/script/vm/virtualmachine/lua_impl.inl:423
namespace ns_hkbInternal_lua_pushnumber {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal
{
    struct StackValue
    {
        uint32_t type;
        uint8_t unknown004[4];
        float value;
        uint8_t unknown00c[4];
    };

    struct lua_State
    {
        uint8_t unknown000[0x48];
        StackValue* current;
    };
}

void hkbInternal_lua_pushnumber(hkbInternal::lua_State* s, float n)
{
    hkbInternal::StackValue* slot = s->current;
    slot->type = 3;
    slot->value = n;
    s->current = slot + 1;
}
}   // namespace ns_hkbInternal_lua_pushnumber

// @f4 0x141a56400  Havok/script/vm/virtualmachine/lua_impl.inl:503
namespace ns_hkbInternal_lua_pushstring {
namespace hkbInternal
{
    // Value slot of the Havok Script VM: type tag + payload.
    struct HksObject
    {
        unsigned int t;
        union
        {
            void* ptr;
            float number;
            int boolean;
        } v;
    };

    namespace hks
    {
        enum
        {
            TNIL = 0
        };

        class CallStack
        {
        public:
            void* m_records;
            void* m_lastrecord;
            void* m_current;
            const void* m_current_lua_pc;
            const void* m_hook_return_addr;
            int m_hook_level;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
            HksObject* alloc_top;
            HksObject* bottom;
        };
    }

    struct lua_State
    {
        void* m_next;
        void* m_flags;
        void* m_global;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
    };

    void hksi_lua_pushlstring(lua_State* s, const char* str, size_t l);

    inline void hks_pushnil(lua_State* L)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNIL;
        L->m_apistack.top = top + 1;
    }

    // Pushes the string (nil for a null pointer).
    // src: PC_PDB_2019 0x141a56400
    void lua_pushstring(lua_State* s, const char* str)
    {
        if (!str)
        {
            hks_pushnil(s);
        }
        else
        {
            hksi_lua_pushlstring(s, str, strlen(str));
        }
    }
}
}   // namespace ns_hkbInternal_lua_pushstring

// @f4 0x141a56430  Havok/script/vm/virtualmachine/lua_impl.inl:525
namespace ns_hkbInternal_lua_pushthread {
namespace hkbInternal
{
    struct lua_State;

    enum HksObjectType
    {
        TTHREAD = 8
    };

    struct HksObject
    {
        uint32_t t;
        union
        {
            void*      ptr;
            lua_State* thread;
        } v;
    };

    namespace hks
    {
        struct ChunkHeader
        {
            uint64_t m_next;
            uint64_t m_flags;
        };

        struct CallStack
        {
            uint64_t m_records;
            uint64_t m_lastrecord;
            uint64_t m_current;
            uint64_t m_current_lua_pc;
            uint64_t m_hook_return_addr;
            uint64_t m_hook_level;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
            HksObject* alloc_top;
            HksObject* bottom;
        };

        struct HksGlobal
        {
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
            uint64_t unk168;
            uint64_t unk170;
            uint64_t unk178;
            uint64_t unk180;
            uint64_t unk188;
            uint64_t unk190;
            uint64_t unk198;
            uint64_t unk1A0;
            uint64_t unk1A8;
            uint64_t unk1B0;
            uint64_t unk1B8;
            uint64_t unk1C0;
            uint64_t unk1C8;
            uint64_t unk1D0;
            uint64_t unk1D8;
            uint64_t unk1E0;
            uint64_t unk1E8;
            uint64_t unk1F0;
            uint64_t unk1F8;
            lua_State* m_root;
        };
    }

    struct lua_State : public hks::ChunkHeader
    {
        hks::HksGlobal* m_global;
        hks::CallStack  m_callStack;
        hks::ApiStack   m_apistack;
    };

    // Pushes the state itself as a thread value; returns whether it is the main thread.
    // src: PC_PDB_2019 0x141a56430
    int lua_pushthread(lua_State* s)
    {
        HksObject* top = s->m_apistack.top;
        top->v.thread = s;
        top->t = TTHREAD;
        int isMainThread = s->m_global->m_root == s;
        s->m_apistack.top = top + 1;
        return isMainThread;
    }
}
}   // namespace ns_hkbInternal_lua_pushthread

// @f4 0x141a56460  Havok/script/vm/virtualmachine/lua_impl.inl:847
namespace ns_hkbInternal_lua_pushvalue {
void hkbInternal_hksi_lua_pushvalue();

void hkbInternal_lua_pushvalue(void)
{
    hkbInternal_hksi_lua_pushvalue();
    return;
}
}   // namespace ns_hkbInternal_lua_pushvalue

// @f4 0x141a56470  Havok/script/vm/virtualmachine/lua_impl.inl:1051
void hkbInternal_hksi_lua_rawequal();

void hkbInternal_lua_rawequal(void)
{
    hkbInternal_hksi_lua_rawequal();
    return;
}

// @f4 0x141a56480  Havok/script/vm/virtualmachine/lua_impl.inl:1283
namespace ns_hkbInternal_lua_rawget {
void hkbInternal_hksi_lua_rawget();

void hkbInternal_lua_rawget(void)
{
    hkbInternal_hksi_lua_rawget();
    return;
}
}   // namespace ns_hkbInternal_lua_rawget

// @f4 0x141a56490  Havok/script/vm/virtualmachine/lua_impl.inl:1300
void hkbInternal_hksi_lua_rawgeti();

void hkbInternal_lua_rawgeti(void)
{
    hkbInternal_hksi_lua_rawgeti();
    return;
}

// @f4 0x141a564a0  Havok/script/vm/virtualmachine/lua_impl.inl:1318
void hkbInternal_hksi_lua_rawset();

void hkbInternal_lua_rawset(void)
{
    hkbInternal_hksi_lua_rawset();
    return;
}

// @f4 0x141a564b0  Havok/script/vm/virtualmachine/lua_impl.inl:1334
void hkbInternal_hksi_lua_rawseti();

void hkbInternal_lua_rawseti(void)
{
    hkbInternal_hksi_lua_rawseti();
    return;
}

// @f4 0x141a564c0  Havok/script/vm/virtualmachine/lua_impl.inl:888
namespace ns_hkbInternal_lua_remove {
namespace hkbInternal
{
struct hksInstruction;

union HksValue
{
    void* ptr;
};

struct HksObject
{
    unsigned t;
    HksValue v;
};

namespace hks
{
struct GenericChunkHeader
{
    uintptr_t flags;
};

struct ChunkHeader : GenericChunkHeader
{
    ChunkHeader* next;
};

struct HksGlobal;

class CallStack
{
public:
    struct ActivationRecord;
    ActivationRecord* m_records;
    ActivationRecord* m_lastrecord;
    ActivationRecord* m_current;
    const hksInstruction* m_current_lua_pc;
    const hksInstruction* m_hook_return_addr;
    int m_hook_level;
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
};
}

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

// Inferred helper name. A depth of one denotes the topmost value.
static inline int stackDepthAtIndex(lua_State* s, int index)
{
    if (index > 0)
        index = index - static_cast<int>(s->m_apistack.top - s->m_apistack.base) - 1;
    return -index;
}

// src: PC_PDB_2019 0x141a564c0
void lua_remove(lua_State* s, int index)
{
    HksObject* top = s->m_apistack.top;
    const int depth = stackDepthAtIndex(s, index);
    for (ptrdiff_t i = -depth; i < 0; ++i)
        top[i] = top[i + 1];
    s->m_apistack.top = top - 1;
}
}
}   // namespace ns_hkbInternal_lua_remove

// @f4 0x141a56530  Havok/script/vm/virtualmachine/lua_impl.inl:995
namespace ns_hkbInternal_lua_replace {
void hkbInternal_hksi_lua_replace();

void hkbInternal_lua_replace(void)
{
    hkbInternal_hksi_lua_replace();
    return;
}
}   // namespace ns_hkbInternal_lua_replace

// @f4 0x141a56540  Havok/script/vm/virtualmachine/lua_impl.inl:1095
void hkbInternal_hksi_lua_setfenv();

void hkbInternal_lua_setfenv(void)
{
    hkbInternal_hksi_lua_setfenv();
    return;
}

// @f4 0x141a56550  Havok/script/vm/virtualmachine/lua_impl.inl:1158
namespace ns_hkbInternal_lua_setfield {
void hkbInternal_hksi_lua_setfield();

void hkbInternal_lua_setfield(void)
{
    hkbInternal_hksi_lua_setfield();
    return;
}
}   // namespace ns_hkbInternal_lua_setfield

// @f4 0x141a56560  Havok/script/vm/virtualmachine/lua_impl.inl:1230
void hkbInternal_hksi_lua_setmetatable();

void hkbInternal_lua_setmetatable(void)
{
    hkbInternal_hksi_lua_setmetatable();
    return;
}

// @f4 0x141a56570  Havok/script/vm/virtualmachine/lua_impl.inl:1268
void hkbInternal_hksi_lua_settable();

void hkbInternal_lua_settable(void)
{
    hkbInternal_hksi_lua_settable();
    return;
}

// @f4 0x141a56580  Havok/script/vm/virtualmachine/lua_impl.inl:814
namespace ns_hkbInternal_lua_settop {
struct lua_State
{
    uint64_t m_flags;
    uint64_t m_next;
    uint64_t m_global;
    uint64_t m_callStack_m_records;
    uint64_t m_callStack_m_lastrecord;
    uint64_t m_callStack_m_current;
    uint64_t m_callStack_m_current_lua_pc;
    uint64_t m_callStack_m_hook_return_addr;
    uint64_t unk40;
    uint8_t* m_apistack_top;
    uint8_t* m_apistack_base;
};

void hkbInternal_lua_settop(lua_State* s, int32_t index)
{
    if (index >= 0)
    {
        uint8_t* cursor = s->m_apistack_top;
        uint8_t* target = s->m_apistack_base + ((int64_t)index << 4);

        if (cursor < target)
        {
            do
            {
                *(uint32_t*)cursor = 0;
                cursor += 0x10;
            } while (cursor < target);
        }

        s->m_apistack_top = target;
    }
    else
    {
        s->m_apistack_top += (int64_t)(index + 1) << 4;
    }
}
}   // namespace ns_hkbInternal_lua_settop

// @f4 0x141a565c0  Havok/script/vm/virtualmachine/lua_impl.inl:542
void hkbInternal_hksi_lua_toboolean();

void hkbInternal_lua_toboolean(void)
{
    hkbInternal_hksi_lua_toboolean();
    return;
}

// @f4 0x141a565d0  Havok/script/vm/virtualmachine/lua_impl.inl:576
namespace ns_hkbInternal_lua_tointeger {
void hkbInternal_hksi_lua_tointeger();

void hkbInternal_lua_tointeger(void)
{
    hkbInternal_hksi_lua_tointeger();
    return;
}
}   // namespace ns_hkbInternal_lua_tointeger

// @f4 0x141a565e0  Havok/script/vm/virtualmachine/lua_impl.inl:719
void hkbInternal_hksi_lua_tolstring();

void hkbInternal_lua_tolstring(void)
{
    hkbInternal_hksi_lua_tolstring();
    return;
}

// @f4 0x141a565f0  Havok/script/vm/virtualmachine/lua_impl.inl:559
void hkbInternal_hksi_lua_tonumber();

void hkbInternal_lua_tonumber(void)
{
    hkbInternal_hksi_lua_tonumber();
    return;
}

// @f4 0x141a56600  Havok/script/vm/virtualmachine/lua_impl.inl:753
void hkbInternal_hksi_lua_topointer();

void hkbInternal_lua_topointer(void)
{
    hkbInternal_hksi_lua_topointer();
    return;
}

// @f4 0x141a56610  Havok/script/vm/virtualmachine/lua_impl.inl:736
namespace ns_hkbInternal_lua_tostring {
void hkbInternal_hksi_lua_tostring();

void hkbInternal_lua_tostring(void)
{
    hkbInternal_hksi_lua_tostring();
    return;
}
}   // namespace ns_hkbInternal_lua_tostring

// @f4 0x141a56620  Havok/script/vm/virtualmachine/lua_impl.inl:770
void hkbInternal_hksi_lua_tothread();

void hkbInternal_lua_tothread(void)
{
    hkbInternal_hksi_lua_tothread();
    return;
}

// @f4 0x141a56630  Havok/script/vm/virtualmachine/lua_impl.inl:593
namespace ns_hkbInternal_lua_touserdata {
void hkbInternal_hksi_lua_touserdata();

void hkbInternal_lua_touserdata(void)
{
    hkbInternal_hksi_lua_touserdata();
    return;
}
}   // namespace ns_hkbInternal_lua_touserdata

// @f4 0x141a56640  Havok/script/vm/virtualmachine/lua_impl.inl:152
void hkbInternal_hksi_lua_type();

void hkbInternal_lua_type(void)
{
    hkbInternal_hksi_lua_type();
    return;
}

// @f4 0x141a56650  Havok/script/vm/virtualmachine/lua_impl.inl:1476
namespace ns_hkbInternal_lua_xmove {
struct lua_State
{
    uint8_t unk00[0x48];
    uint8_t* m_apistack_top;
};

void hkbInternal_lua_xmove(lua_State* from, lua_State* to, int count)
{
    if (from == to)
        return;

    uint8_t* destEnd = from->m_apistack_top;
    uint8_t* srcEnd = to->m_apistack_top;
    int64_t n = count;
    uint64_t bytes = (uint64_t)n << 4;

    uint8_t* source = destEnd - bytes;
    uint8_t* target = srcEnd;

    for (int64_t i = n; i != 0; --i)
    {
        *(uint64_t*)target = *(uint64_t*)source;
        *(uint64_t*)(target + 8) = *(uint64_t*)(source + 8);
        source += 0x10;
        target += 0x10;
    }

    to->m_apistack_top += bytes;
    from->m_apistack_top -= bytes;
}
}   // namespace ns_hkbInternal_lua_xmove

// @f4 0x141a566b0  Havok/script/vm/virtualmachine/metamethod.h:68
namespace ns_hkbInternal_hks_Metatable_make {
struct HksObject {
    uint32_t tag;
    uint32_t unk04;
    uint64_t value;
};

uint64_t hkbInternal_hks_Metatable_make(const HksObject* obj)
{
    uint32_t kind = obj->tag & 0xf;
    if (kind == 0)
        return 0;
    if (kind == 0xc)
        return obj->value | 1;
    return obj->value;
}
}   // namespace ns_hkbInternal_hks_Metatable_make

// @f4 0x141a566d0  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:845
namespace ns_hkbInternal_hks_GarbageCollector_markCClosure_resume {
namespace hkbInternal {

struct cclosure;

namespace hks {

struct ResumeData_CClosure {
    uint64_t pad;           // src: reasoned
    cclosure* closure;
    void* extra;
};

struct VisitData {
    uint64_t zero;          // src: reasoned
    ResumeData_CClosure entry;
};

union ResumeData_Entry {
    ResumeData_CClosure CClosure;
    char size[32];
};

class GarbageCollector {
public:
    void markClosure_resume(ResumeData_Entry* resumeState, uint64_t depthCount);

private:
    void markCClosure_common(cclosure* closure, VisitData* visitData, uint64_t depthCount);   // src: PDB
};

// src: PC_PDB_2019 0x141a566d0
void GarbageCollector::markClosure_resume(ResumeData_Entry* resumeState, uint64_t depthCount)
{
    VisitData visitData;
    visitData.zero = 0;
    visitData.entry = resumeState->CClosure;
    markCClosure_common(resumeState->CClosure.closure, &visitData, depthCount);
}

}
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_markCClosure_resume

// @f4 0x141a56710  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:758
namespace ns_hkbInternal_hks_GarbageCollector_markClosure_resume {
namespace hkbInternal {

struct HksClosure;

namespace hks {

struct ResumeData_Closure {
    uint64_t pad;           // src: reasoned
    HksClosure* closure;
    void* extra;
};

struct VisitData {
    uint64_t zero;          // src: reasoned
    ResumeData_Closure entry;
};

union ResumeData_Entry {
    ResumeData_Closure Closure;
    char size[32];
};

class GarbageCollector {
public:
    void markClosure_resume(ResumeData_Entry* resumeState, uint64_t depthCount);

private:
    void markClosure_common(HksClosure* closure, VisitData* visitData, uint64_t depthCount);   // src: PDB
};

// src: PC_PDB_2019 0x141a566d0
void GarbageCollector::markClosure_resume(ResumeData_Entry* resumeState, uint64_t depthCount)
{
    VisitData visitData;
    visitData.zero = 0;
    visitData.entry = resumeState->Closure;
    markClosure_common(resumeState->Closure.closure, &visitData, depthCount);
}

}
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_markClosure_resume

// @f4 0x141a56750  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:511
namespace ns_hkbInternal_hks_GarbageCollector_markState_resume {
namespace hkbInternal
{
struct lua_State;

namespace hks
{
struct VisitData_Header;
struct UpValue;

struct StateResumeData
{
    int type;
    lua_State* state;
    int phase;
    UpValue* nextUpvalue;
};

union ResumeData_Entry
{
    StateResumeData state;
};

struct VisitData_State
{
    VisitData_Header* parent;
    StateResumeData resume;
};

class GarbageCollector
{
    void markState_resume(ResumeData_Entry* entry, size_t depth);
    void markState_common(lua_State* state, VisitData_State* visit, size_t depth);
};

void GarbageCollector::markState_resume(ResumeData_Entry* resumeState, size_t depthCount)
{
    VisitData_State visitData = {nullptr, resumeState->state};
    markState_common(resumeState->state.state, &visitData, depthCount);
}
}
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_markState_resume

// @f4 0x141a567a0  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:924
namespace ns_hkbInternal_hks_GarbageCollector_markStruct_resume {
namespace hkbInternal
{
    union HksValue
    {
        void* ptr;
        float number;
        int boolean;
    };

    // Value slot of the Havok Script VM: type tag (low 4 bits) + payload.
    struct HksObject
    {
        unsigned int t;
        HksValue v;
    };

    struct lua_State;

    namespace hks
    {
        class StructInst;

        struct ResumeData_StructInst
        {
            size_t m_slot;
            StructInst* m_inst;
            size_t m_depth;
        };

        union ResumeData_Entry
        {
            ResumeData_StructInst StructInst;
            void* m_raw[4];
        };

        struct VisitData_StructInst
        {
            void* m_parent;
            ResumeData_StructInst m_resume;
        };

        class GarbageCollector
        {
        public:
            void markStruct_resume(ResumeData_Entry* resumeState, size_t depthCount);

        private:
            void markStruct_common(StructInst* inst, VisitData_StructInst* visitData, size_t depthCount);
        };

        // Resumes marking a struct instance from its saved traversal state.
        // src: PC_PDB_2019 0x141a567a0
        void GarbageCollector::markStruct_resume(ResumeData_Entry* resumeState, size_t depthCount)
        {
            VisitData_StructInst visitData;
            visitData.m_parent = 0;
            visitData.m_resume = resumeState->StructInst;
            markStruct_common(resumeState->StructInst.m_inst, &visitData, depthCount);
        }
    }
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_markStruct_resume

// @f4 0x141a567e0  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:1056
namespace ns_hkbInternal_hks_GarbageCollector_markTable_resume {
namespace hkbInternal
{
namespace hks
{
    struct HashTable;
    struct ResumeData_Table
    {
        void* continuation;
        HashTable* table;
        unsigned __int64 arrayCursor;
        int weak;
        unsigned int hashCursor;
    };
    union ResumeData_Entry
    {
        ResumeData_Table HashTable;
    };
    struct VisitData_Table
    {
        VisitData_Table* previous;
        ResumeData_Entry resume;
    };
    class GarbageCollector
    {
        void markTable_resume(ResumeData_Entry* resumeState, unsigned __int64 depthCount);
        void markTable_common(HashTable* table, VisitData_Table* visitData, unsigned __int64 depthCount);
        void markWeakTable(HashTable* table, VisitData_Table* visitData, unsigned __int64 depthCount);
    };

    // src: PC_PDB_2019 0x141a567e0
    void GarbageCollector::markTable_resume(ResumeData_Entry* resumeState, unsigned __int64 depthCount)
    {
        VisitData_Table visitData;
        visitData.previous = 0;
        visitData.resume = *resumeState;
        HashTable* table = resumeState->HashTable.table;
        if (resumeState->HashTable.weak)
            markWeakTable(table, &visitData, depthCount - 1);
        else
            markTable_common(table, &visitData, depthCount);
    }
}
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_markTable_resume

// @f4 0x141a56870  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:698
extern void hkbInternal_hks_GarbageCollector_markUserdata_common(uint64_t, uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_GarbageCollector_markUserdata_resume(uint64_t self,uint64_t *resumeState,uint64_t depthCount)
{
  uint64_t frame28[3];

  frame28[1] = *resumeState;
  frame28[2] = resumeState[1];
  frame28[0] = 0;
  hkbInternal_hks_GarbageCollector_markUserdata_common((uint64_t)(self), (uint64_t)(frame28[2]), (uint64_t)(frame28), (uint64_t)(depthCount));
  return;
}

// @f4 0x141a57000  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onAssignmentBodyEnd {
namespace hkbInternal { namespace hks {
class CompilerStateInterface;
class CompilerParseAcceptor
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v3a();
    virtual void v3b();
    virtual void v3c();
    virtual void v3d();
    virtual void v3e();
    virtual void v3f();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v4a();
    virtual void v4b();
    virtual void v4c();
    virtual void v4d();
    virtual void v4e();
    virtual void v4f();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v5a();
    virtual void v5b();
    virtual void v5c();
    virtual void v5d();
    virtual void v5e();
    virtual void v5f();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v6a();
    virtual void v6b();
    virtual void v6c();
    virtual void v6d();
    virtual void v6e();
    virtual void v6f();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v7a();
    virtual void v7b();
    virtual void v7c();
    virtual void v7d();
    virtual void v7e();
    virtual void onAssignmentBodyEnd(unsigned int arg1);
};
class Preprocessor : public CompilerParseAcceptor
{
public:
    enum ActionType { ACTION_TYPE_ASSIGNMENT_BODY_END = 0x7e };
    struct Action
    {
        Action() { unk10 = 0x400024; }
        void initUint(ActionType aeType, CompilerStateInterface* apState, unsigned int auiValue) throw();
        unsigned long long unk00;
        unsigned long long unk08;
        unsigned int unk10;
        unsigned int unk14;
        unsigned long long unk18;
        unsigned long long unk20;
        unsigned long long unk28;
    };
    void* m_state;
    CompilerStateInterface* m_stateInterface;
    CompilerParseAcceptor* m_nextAcceptor;
    virtual void onAssignmentBodyEnd(unsigned int arg1);
protected:
    int onIncomingAction(Action aAction) throw();
};
// src: PC_PDB_2019 0x141a57000
void Preprocessor::onAssignmentBodyEnd(unsigned int arg1)
{
    Action t;
    t.initUint(ACTION_TYPE_ASSIGNMENT_BODY_END, m_stateInterface, arg1);
    if (onIncomingAction(t))
        m_nextAcceptor->onAssignmentBodyEnd(arg1);
}
}}
}   // namespace ns_hkbInternal_hks_Preprocessor_onAssignmentBodyEnd

// @f4 0x141a57080  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
#pragma push_macro("VPAD1")
#pragma push_macro("VPAD25")
#pragma push_macro("VPAD5")
namespace ns_hkbInternal_hks_Preprocessor_onAssignmentBodyStart {
struct Action {
    uint8_t unk00[0x10];
    uint32_t m_token_m_id;
    uint8_t unk14[0x1c];
};

#define VPAD1(n) virtual void v_pad_##n() {}
#define VPAD5(n) VPAD1(n##0); VPAD1(n##1); VPAD1(n##2); VPAD1(n##3); VPAD1(n##4)
#define VPAD25(n) VPAD5(n##0); VPAD5(n##1); VPAD5(n##2); VPAD5(n##3); VPAD5(n##4)

struct CompilerParseAcceptor {
    VPAD25(0);
    VPAD25(1);
    VPAD25(2);
    VPAD25(3);
    VPAD25(4);
    VPAD1(125);
    virtual void OnCallback(); // 0x3f0 = 126 * 8
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

// src: PC_PDB_2019 0x141a57080
void target(Prep* self) {
    Action t;
    t.m_token_m_id = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x7d, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onAssignmentBodyStart
#pragma pop_macro("VPAD1")
#pragma pop_macro("VPAD25")
#pragma pop_macro("VPAD5")

// @f4 0x141a570f0  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onAssignmentEnd {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class InternString;
        class CompilerStateInterface;

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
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
            virtual void onAssignmentEnd(unsigned int arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONASSIGNMENTEND = 0x7a
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void initUint(ActionType type, CompilerStateInterface* stateInterface, unsigned int value);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onAssignmentEnd(unsigned int arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a570f0
        void Preprocessor::onAssignmentEnd(unsigned int arg1)
        {
            Action t;
            t.initUint(ACTION_ONASSIGNMENTEND, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onAssignmentEnd(arg1);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onAssignmentEnd

// @f4 0x141a57170  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onAssignmentNextEnd {
struct Action {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void v_pad_64() {}
    virtual void v_pad_65() {}
    virtual void v_pad_66() {}
    virtual void v_pad_67() {}
    virtual void v_pad_68() {}
    virtual void v_pad_69() {}
    virtual void v_pad_70() {}
    virtual void v_pad_71() {}
    virtual void v_pad_72() {}
    virtual void v_pad_73() {}
    virtual void v_pad_74() {}
    virtual void v_pad_75() {}
    virtual void v_pad_76() {}
    virtual void v_pad_77() {}
    virtual void v_pad_78() {}
    virtual void v_pad_79() {}
    virtual void v_pad_80() {}
    virtual void v_pad_81() {}
    virtual void v_pad_82() {}
    virtual void v_pad_83() {}
    virtual void v_pad_84() {}
    virtual void v_pad_85() {}
    virtual void v_pad_86() {}
    virtual void v_pad_87() {}
    virtual void v_pad_88() {}
    virtual void v_pad_89() {}
    virtual void v_pad_90() {}
    virtual void v_pad_91() {}
    virtual void v_pad_92() {}
    virtual void v_pad_93() {}
    virtual void v_pad_94() {}
    virtual void v_pad_95() {}
    virtual void v_pad_96() {}
    virtual void v_pad_97() {}
    virtual void v_pad_98() {}
    virtual void v_pad_99() {}
    virtual void v_pad_100() {}
    virtual void v_pad_101() {}
    virtual void v_pad_102() {}
    virtual void v_pad_103() {}
    virtual void v_pad_104() {}
    virtual void v_pad_105() {}
    virtual void v_pad_106() {}
    virtual void v_pad_107() {}
    virtual void v_pad_108() {}
    virtual void v_pad_109() {}
    virtual void v_pad_110() {}
    virtual void v_pad_111() {}
    virtual void v_pad_112() {}
    virtual void v_pad_113() {}
    virtual void v_pad_114() {}
    virtual void v_pad_115() {}
    virtual void v_pad_116() {}
    virtual void v_pad_117() {}
    virtual void v_pad_118() {}
    virtual void v_pad_119() {}
    virtual void v_pad_120() {}
    virtual void v_pad_121() {}
    virtual void v_pad_122() {}
    virtual void v_pad_123() {}
    virtual void v_pad_124() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x7c, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onAssignmentNextEnd

// @f4 0x141a571e0  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onAssignmentNextStart {
struct Action {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void v_pad_64() {}
    virtual void v_pad_65() {}
    virtual void v_pad_66() {}
    virtual void v_pad_67() {}
    virtual void v_pad_68() {}
    virtual void v_pad_69() {}
    virtual void v_pad_70() {}
    virtual void v_pad_71() {}
    virtual void v_pad_72() {}
    virtual void v_pad_73() {}
    virtual void v_pad_74() {}
    virtual void v_pad_75() {}
    virtual void v_pad_76() {}
    virtual void v_pad_77() {}
    virtual void v_pad_78() {}
    virtual void v_pad_79() {}
    virtual void v_pad_80() {}
    virtual void v_pad_81() {}
    virtual void v_pad_82() {}
    virtual void v_pad_83() {}
    virtual void v_pad_84() {}
    virtual void v_pad_85() {}
    virtual void v_pad_86() {}
    virtual void v_pad_87() {}
    virtual void v_pad_88() {}
    virtual void v_pad_89() {}
    virtual void v_pad_90() {}
    virtual void v_pad_91() {}
    virtual void v_pad_92() {}
    virtual void v_pad_93() {}
    virtual void v_pad_94() {}
    virtual void v_pad_95() {}
    virtual void v_pad_96() {}
    virtual void v_pad_97() {}
    virtual void v_pad_98() {}
    virtual void v_pad_99() {}
    virtual void v_pad_100() {}
    virtual void v_pad_101() {}
    virtual void v_pad_102() {}
    virtual void v_pad_103() {}
    virtual void v_pad_104() {}
    virtual void v_pad_105() {}
    virtual void v_pad_106() {}
    virtual void v_pad_107() {}
    virtual void v_pad_108() {}
    virtual void v_pad_109() {}
    virtual void v_pad_110() {}
    virtual void v_pad_111() {}
    virtual void v_pad_112() {}
    virtual void v_pad_113() {}
    virtual void v_pad_114() {}
    virtual void v_pad_115() {}
    virtual void v_pad_116() {}
    virtual void v_pad_117() {}
    virtual void v_pad_118() {}
    virtual void v_pad_119() {}
    virtual void v_pad_120() {}
    virtual void v_pad_121() {}
    virtual void v_pad_122() {}
    virtual void v_pad_123() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x7b, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onAssignmentNextStart

// @f4 0x141a57250  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onAssignmentStart {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class InternString;
        class CompilerStateInterface;

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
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
            virtual void onAssignmentStart(unsigned int arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONASSIGNMENTSTART = 0x79
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void initUint(ActionType type, CompilerStateInterface* stateInterface, unsigned int value);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onAssignmentStart(unsigned int arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a57250
        void Preprocessor::onAssignmentStart(unsigned int arg1)
        {
            Action t;
            t.initUint(ACTION_ONASSIGNMENTSTART, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onAssignmentStart(arg1);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onAssignmentStart

// @f4 0x141a572d0  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onBreak {
struct Action {
    uint8_t unk00[0x10];
    uint32_t m_token_m_id;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void v_pad_64() {}
    virtual void v_pad_65() {}
    virtual void v_pad_66() {}
    virtual void v_pad_67() {}
    virtual void v_pad_68() {}
    virtual void v_pad_69() {}
    virtual void v_pad_70() {}
    virtual void v_pad_71() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.m_token_m_id = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x47, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onBreak

// @f4 0x141a57340  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onConditionalEnd {
struct Action {
    uint8_t unk00[0x10];
    uint32_t m_token_m_id;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void v_pad_64() {}
    virtual void v_pad_65() {}
    virtual void v_pad_66() {}
    virtual void v_pad_67() {}
    virtual void v_pad_68() {}
    virtual void v_pad_69() {}
    virtual void v_pad_70() {}
    virtual void v_pad_71() {}
    virtual void v_pad_72() {}
    virtual void v_pad_73() {}
    virtual void v_pad_74() {}
    virtual void v_pad_75() {}
    virtual void v_pad_76() {}
    virtual void v_pad_77() {}
    virtual void v_pad_78() {}
    virtual void v_pad_79() {}
    virtual void v_pad_80() {}
    virtual void v_pad_81() {}
    virtual void v_pad_82() {}
    virtual void v_pad_83() {}
    virtual void v_pad_84() {}
    virtual void v_pad_85() {}
    virtual void v_pad_86() {}
    virtual void v_pad_87() {}
    virtual void v_pad_88() {}
    virtual void v_pad_89() {}
    virtual void v_pad_90() {}
    virtual void v_pad_91() {}
    virtual void v_pad_92() {}
    virtual void v_pad_93() {}
    virtual void v_pad_94() {}
    virtual void v_pad_95() {}
    virtual void v_pad_96() {}
    virtual void v_pad_97() {}
    virtual void v_pad_98() {}
    virtual void v_pad_99() {}
    virtual void v_pad_100() {}
    virtual void v_pad_101() {}
    virtual void v_pad_102() {}
    virtual void v_pad_103() {}
    virtual void v_pad_104() {}
    virtual void v_pad_105() {}
    virtual void v_pad_106() {}
    virtual void v_pad_107() {}
    virtual void v_pad_108() {}
    virtual void v_pad_109() {}
    virtual void v_pad_110() {}
    virtual void v_pad_111() {}
    virtual void v_pad_112() {}
    virtual void v_pad_113() {}
    virtual void v_pad_114() {}
    virtual void v_pad_115() {}
    virtual void v_pad_116() {}
    virtual void v_pad_117() {}
    virtual void v_pad_118() {}
    virtual void v_pad_119() {}
    virtual void v_pad_120() {}
    virtual void v_pad_121() {}
    virtual void v_pad_122() {}
    virtual void v_pad_123() {}
    virtual void v_pad_124() {}
    virtual void v_pad_125() {}
    virtual void v_pad_126() {}
    virtual void v_pad_127() {}
    virtual void v_pad_128() {}
    virtual void v_pad_129() {}
    virtual void v_pad_130() {}
    virtual void v_pad_131() {}
    virtual void v_pad_132() {}
    virtual void v_pad_133() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.m_token_m_id = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x85, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onConditionalEnd

// @f4 0x141a573b0  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onConditionalStart {
struct Action {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void v_pad_64() {}
    virtual void v_pad_65() {}
    virtual void v_pad_66() {}
    virtual void v_pad_67() {}
    virtual void v_pad_68() {}
    virtual void v_pad_69() {}
    virtual void v_pad_70() {}
    virtual void v_pad_71() {}
    virtual void v_pad_72() {}
    virtual void v_pad_73() {}
    virtual void v_pad_74() {}
    virtual void v_pad_75() {}
    virtual void v_pad_76() {}
    virtual void v_pad_77() {}
    virtual void v_pad_78() {}
    virtual void v_pad_79() {}
    virtual void v_pad_80() {}
    virtual void v_pad_81() {}
    virtual void v_pad_82() {}
    virtual void v_pad_83() {}
    virtual void v_pad_84() {}
    virtual void v_pad_85() {}
    virtual void v_pad_86() {}
    virtual void v_pad_87() {}
    virtual void v_pad_88() {}
    virtual void v_pad_89() {}
    virtual void v_pad_90() {}
    virtual void v_pad_91() {}
    virtual void v_pad_92() {}
    virtual void v_pad_93() {}
    virtual void v_pad_94() {}
    virtual void v_pad_95() {}
    virtual void v_pad_96() {}
    virtual void v_pad_97() {}
    virtual void v_pad_98() {}
    virtual void v_pad_99() {}
    virtual void v_pad_100() {}
    virtual void v_pad_101() {}
    virtual void v_pad_102() {}
    virtual void v_pad_103() {}
    virtual void v_pad_104() {}
    virtual void v_pad_105() {}
    virtual void v_pad_106() {}
    virtual void v_pad_107() {}
    virtual void v_pad_108() {}
    virtual void v_pad_109() {}
    virtual void v_pad_110() {}
    virtual void v_pad_111() {}
    virtual void v_pad_112() {}
    virtual void v_pad_113() {}
    virtual void v_pad_114() {}
    virtual void v_pad_115() {}
    virtual void v_pad_116() {}
    virtual void v_pad_117() {}
    virtual void v_pad_118() {}
    virtual void v_pad_119() {}
    virtual void v_pad_120() {}
    virtual void v_pad_121() {}
    virtual void v_pad_122() {}
    virtual void v_pad_123() {}
    virtual void v_pad_124() {}
    virtual void v_pad_125() {}
    virtual void v_pad_126() {}
    virtual void v_pad_127() {}
    virtual void v_pad_128() {}
    virtual void v_pad_129() {}
    virtual void v_pad_130() {}
    virtual void v_pad_131() {}
    virtual void v_pad_132() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x84, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onConditionalStart

// @f4 0x141a57420  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onConstructorEnd {
struct Action {
    uint8_t unk00[0x10];
    uint32_t m_token_m_id;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void v_pad_64() {}
    virtual void v_pad_65() {}
    virtual void v_pad_66() {}
    virtual void v_pad_67() {}
    virtual void v_pad_68() {}
    virtual void v_pad_69() {}
    virtual void v_pad_70() {}
    virtual void v_pad_71() {}
    virtual void v_pad_72() {}
    virtual void v_pad_73() {}
    virtual void v_pad_74() {}
    virtual void v_pad_75() {}
    virtual void v_pad_76() {}
    virtual void v_pad_77() {}
    virtual void v_pad_78() {}
    virtual void v_pad_79() {}
    virtual void v_pad_80() {}
    virtual void v_pad_81() {}
    virtual void v_pad_82() {}
    virtual void v_pad_83() {}
    virtual void v_pad_84() {}
    virtual void v_pad_85() {}
    virtual void v_pad_86() {}
    virtual void v_pad_87() {}
    virtual void v_pad_88() {}
    virtual void v_pad_89() {}
    virtual void v_pad_90() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.m_token_m_id = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x5a, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onConstructorEnd

// @f4 0x141a57490  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onConstructorListFieldEnd {
struct Action {
    uint8_t unk00[0x10];
    uint32_t m_token_m_id;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void v_pad_64() {}
    virtual void v_pad_65() {}
    virtual void v_pad_66() {}
    virtual void v_pad_67() {}
    virtual void v_pad_68() {}
    virtual void v_pad_69() {}
    virtual void v_pad_70() {}
    virtual void v_pad_71() {}
    virtual void v_pad_72() {}
    virtual void v_pad_73() {}
    virtual void v_pad_74() {}
    virtual void v_pad_75() {}
    virtual void v_pad_76() {}
    virtual void v_pad_77() {}
    virtual void v_pad_78() {}
    virtual void v_pad_79() {}
    virtual void v_pad_80() {}
    virtual void v_pad_81() {}
    virtual void v_pad_82() {}
    virtual void v_pad_83() {}
    virtual void v_pad_84() {}
    virtual void v_pad_85() {}
    virtual void v_pad_86() {}
    virtual void v_pad_87() {}
    virtual void v_pad_88() {}
    virtual void v_pad_89() {}
    virtual void v_pad_90() {}
    virtual void v_pad_91() {}
    virtual void v_pad_92() {}
    virtual void v_pad_93() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.m_token_m_id = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x5d, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onConstructorListFieldEnd

// @f4 0x141a57500  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onConstructorListFieldStart {
struct Action {
    uint8_t unk00[0x10];
    uint32_t m_token_m_id;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void v_pad_64() {}
    virtual void v_pad_65() {}
    virtual void v_pad_66() {}
    virtual void v_pad_67() {}
    virtual void v_pad_68() {}
    virtual void v_pad_69() {}
    virtual void v_pad_70() {}
    virtual void v_pad_71() {}
    virtual void v_pad_72() {}
    virtual void v_pad_73() {}
    virtual void v_pad_74() {}
    virtual void v_pad_75() {}
    virtual void v_pad_76() {}
    virtual void v_pad_77() {}
    virtual void v_pad_78() {}
    virtual void v_pad_79() {}
    virtual void v_pad_80() {}
    virtual void v_pad_81() {}
    virtual void v_pad_82() {}
    virtual void v_pad_83() {}
    virtual void v_pad_84() {}
    virtual void v_pad_85() {}
    virtual void v_pad_86() {}
    virtual void v_pad_87() {}
    virtual void v_pad_88() {}
    virtual void v_pad_89() {}
    virtual void v_pad_90() {}
    virtual void v_pad_91() {}
    virtual void v_pad_92() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.m_token_m_id = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x5c, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onConstructorListFieldStart

// @f4 0x141a57570  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onConstructorNextField {
struct Action {
    uint8_t unk00[0x10];
    uint32_t m_token_m_id;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void v_pad_64() {}
    virtual void v_pad_65() {}
    virtual void v_pad_66() {}
    virtual void v_pad_67() {}
    virtual void v_pad_68() {}
    virtual void v_pad_69() {}
    virtual void v_pad_70() {}
    virtual void v_pad_71() {}
    virtual void v_pad_72() {}
    virtual void v_pad_73() {}
    virtual void v_pad_74() {}
    virtual void v_pad_75() {}
    virtual void v_pad_76() {}
    virtual void v_pad_77() {}
    virtual void v_pad_78() {}
    virtual void v_pad_79() {}
    virtual void v_pad_80() {}
    virtual void v_pad_81() {}
    virtual void v_pad_82() {}
    virtual void v_pad_83() {}
    virtual void v_pad_84() {}
    virtual void v_pad_85() {}
    virtual void v_pad_86() {}
    virtual void v_pad_87() {}
    virtual void v_pad_88() {}
    virtual void v_pad_89() {}
    virtual void v_pad_90() {}
    virtual void v_pad_91() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.m_token_m_id = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x5b, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onConstructorNextField

// @f4 0x141a575e0  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onConstructorStart {
struct Action {
    uint8_t unk00[0x10];
    uint32_t m_token_m_id;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void v_pad_64() {}
    virtual void v_pad_65() {}
    virtual void v_pad_66() {}
    virtual void v_pad_67() {}
    virtual void v_pad_68() {}
    virtual void v_pad_69() {}
    virtual void v_pad_70() {}
    virtual void v_pad_71() {}
    virtual void v_pad_72() {}
    virtual void v_pad_73() {}
    virtual void v_pad_74() {}
    virtual void v_pad_75() {}
    virtual void v_pad_76() {}
    virtual void v_pad_77() {}
    virtual void v_pad_78() {}
    virtual void v_pad_79() {}
    virtual void v_pad_80() {}
    virtual void v_pad_81() {}
    virtual void v_pad_82() {}
    virtual void v_pad_83() {}
    virtual void v_pad_84() {}
    virtual void v_pad_85() {}
    virtual void v_pad_86() {}
    virtual void v_pad_87() {}
    virtual void v_pad_88() {}
    virtual void v_pad_89() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.m_token_m_id = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x59, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onConstructorStart

// @f4 0x141a57650  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:408
namespace ns_hkbInternal_hks_Preprocessor_onDefstruct {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class InternString;
        class CompilerStateInterface;

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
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
            virtual void onDefstruct(InternString* arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONDEFSTRUCT = 0x86
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void initString(ActionType type, CompilerStateInterface* stateInterface, InternString* str);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onDefstruct(InternString* arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a57650
        void Preprocessor::onDefstruct(InternString* arg1)
        {
            Action t;
            t.initString(ACTION_ONDEFSTRUCT, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onDefstruct(arg1);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onDefstruct

// @f4 0x141a576e0  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:408
namespace ns_hkbInternal_hks_Preprocessor_onDefstructBacktable {
struct Action {
    uint8_t unk00[0x10];
    uint32_t m_token_m_id;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void v_pad_64() {}
    virtual void v_pad_65() {}
    virtual void v_pad_66() {}
    virtual void v_pad_67() {}
    virtual void v_pad_68() {}
    virtual void v_pad_69() {}
    virtual void v_pad_70() {}
    virtual void v_pad_71() {}
    virtual void v_pad_72() {}
    virtual void v_pad_73() {}
    virtual void v_pad_74() {}
    virtual void v_pad_75() {}
    virtual void v_pad_76() {}
    virtual void v_pad_77() {}
    virtual void v_pad_78() {}
    virtual void v_pad_79() {}
    virtual void v_pad_80() {}
    virtual void v_pad_81() {}
    virtual void v_pad_82() {}
    virtual void v_pad_83() {}
    virtual void v_pad_84() {}
    virtual void v_pad_85() {}
    virtual void v_pad_86() {}
    virtual void v_pad_87() {}
    virtual void v_pad_88() {}
    virtual void v_pad_89() {}
    virtual void v_pad_90() {}
    virtual void v_pad_91() {}
    virtual void v_pad_92() {}
    virtual void v_pad_93() {}
    virtual void v_pad_94() {}
    virtual void v_pad_95() {}
    virtual void v_pad_96() {}
    virtual void v_pad_97() {}
    virtual void v_pad_98() {}
    virtual void v_pad_99() {}
    virtual void v_pad_100() {}
    virtual void v_pad_101() {}
    virtual void v_pad_102() {}
    virtual void v_pad_103() {}
    virtual void v_pad_104() {}
    virtual void v_pad_105() {}
    virtual void v_pad_106() {}
    virtual void v_pad_107() {}
    virtual void v_pad_108() {}
    virtual void v_pad_109() {}
    virtual void v_pad_110() {}
    virtual void v_pad_111() {}
    virtual void v_pad_112() {}
    virtual void v_pad_113() {}
    virtual void v_pad_114() {}
    virtual void v_pad_115() {}
    virtual void v_pad_116() {}
    virtual void v_pad_117() {}
    virtual void v_pad_118() {}
    virtual void v_pad_119() {}
    virtual void v_pad_120() {}
    virtual void v_pad_121() {}
    virtual void v_pad_122() {}
    virtual void v_pad_123() {}
    virtual void v_pad_124() {}
    virtual void v_pad_125() {}
    virtual void v_pad_126() {}
    virtual void v_pad_127() {}
    virtual void v_pad_128() {}
    virtual void v_pad_129() {}
    virtual void v_pad_130() {}
    virtual void v_pad_131() {}
    virtual void v_pad_132() {}
    virtual void v_pad_133() {}
    virtual void v_pad_134() {}
    virtual void v_pad_135() {}
    virtual void v_pad_136() {}
    virtual void v_pad_137() {}
    virtual void v_pad_138() {}
    virtual void v_pad_139() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.m_token_m_id = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x87, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onDefstructBacktable

// @f4 0x141a57750  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:408
namespace ns_hkbInternal_hks_Preprocessor_onDefstructDefSlot {
namespace hkbInternal { namespace hks {

class InternString;
struct CompilerToken
{
    uint32_t a;
    uint32_t a2;
    uint64_t b;
    CompilerToken() : a(0x400024) {}
};

class CompilerStateInterface
{
public:
    virtual void v0();
};

class CompilerParseAcceptor
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void onDefstructDefSlot(InternString* arg1, InternString* arg2);
};

class Preprocessor : public CompilerParseAcceptor
{
public:
    enum ActionType { ACTION_NONE };

    struct Action
    {
        void initStringString(ActionType type, CompilerStateInterface* stateInterface, InternString* arg1, InternString* arg2);

        ActionType m_type;
        uint32_t m_currentLine;
        uint32_t m_lastLine;
        CompilerToken m_token;
        char m_pad[0x30 - 0x20];
    };

protected:
    int onIncomingAction(Action action);
public:
    virtual void onDefstructDefSlot(InternString* arg1, InternString* arg2);

    void* m_state;
    CompilerStateInterface* m_stateInterface;
    CompilerParseAcceptor* m_nextAcceptor;
};

} }

// src: PC_PDB_2019 0x141a57750
void hkbInternal::hks::Preprocessor::onDefstructDefSlot(InternString* arg1, InternString* arg2)
{
    Action t;
    t.initStringString((ActionType)0x89, m_stateInterface, arg1, arg2);
    if (onIncomingAction(t))
        m_nextAcceptor->onDefstructDefSlot(arg1, arg2);
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onDefstructDefSlot

// @f4 0x141a577f0  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:408
namespace ns_hkbInternal_hks_Preprocessor_onDefstructEnd {
struct Action {
    uint8_t unk00[0x10];
    uint32_t m_token_m_id;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void v_pad_64() {}
    virtual void v_pad_65() {}
    virtual void v_pad_66() {}
    virtual void v_pad_67() {}
    virtual void v_pad_68() {}
    virtual void v_pad_69() {}
    virtual void v_pad_70() {}
    virtual void v_pad_71() {}
    virtual void v_pad_72() {}
    virtual void v_pad_73() {}
    virtual void v_pad_74() {}
    virtual void v_pad_75() {}
    virtual void v_pad_76() {}
    virtual void v_pad_77() {}
    virtual void v_pad_78() {}
    virtual void v_pad_79() {}
    virtual void v_pad_80() {}
    virtual void v_pad_81() {}
    virtual void v_pad_82() {}
    virtual void v_pad_83() {}
    virtual void v_pad_84() {}
    virtual void v_pad_85() {}
    virtual void v_pad_86() {}
    virtual void v_pad_87() {}
    virtual void v_pad_88() {}
    virtual void v_pad_89() {}
    virtual void v_pad_90() {}
    virtual void v_pad_91() {}
    virtual void v_pad_92() {}
    virtual void v_pad_93() {}
    virtual void v_pad_94() {}
    virtual void v_pad_95() {}
    virtual void v_pad_96() {}
    virtual void v_pad_97() {}
    virtual void v_pad_98() {}
    virtual void v_pad_99() {}
    virtual void v_pad_100() {}
    virtual void v_pad_101() {}
    virtual void v_pad_102() {}
    virtual void v_pad_103() {}
    virtual void v_pad_104() {}
    virtual void v_pad_105() {}
    virtual void v_pad_106() {}
    virtual void v_pad_107() {}
    virtual void v_pad_108() {}
    virtual void v_pad_109() {}
    virtual void v_pad_110() {}
    virtual void v_pad_111() {}
    virtual void v_pad_112() {}
    virtual void v_pad_113() {}
    virtual void v_pad_114() {}
    virtual void v_pad_115() {}
    virtual void v_pad_116() {}
    virtual void v_pad_117() {}
    virtual void v_pad_118() {}
    virtual void v_pad_119() {}
    virtual void v_pad_120() {}
    virtual void v_pad_121() {}
    virtual void v_pad_122() {}
    virtual void v_pad_123() {}
    virtual void v_pad_124() {}
    virtual void v_pad_125() {}
    virtual void v_pad_126() {}
    virtual void v_pad_127() {}
    virtual void v_pad_128() {}
    virtual void v_pad_129() {}
    virtual void v_pad_130() {}
    virtual void v_pad_131() {}
    virtual void v_pad_132() {}
    virtual void v_pad_133() {}
    virtual void v_pad_134() {}
    virtual void v_pad_135() {}
    virtual void v_pad_136() {}
    virtual void v_pad_137() {}
    virtual void v_pad_138() {}
    virtual void v_pad_139() {}
    virtual void v_pad_140() {}
    virtual void v_pad_141() {}
    virtual void v_pad_142() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.m_token_m_id = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x8a, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onDefstructEnd

// @f4 0x141a57860  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:408
namespace ns_hkbInternal_hks_Preprocessor_onDefstructMetaslot {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class InternString;
        class CompilerStateInterface;

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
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
            virtual void onDefstructMetaslot(InternString* arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONDEFSTRUCTMETASLOT = 0x88
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void initString(ActionType type, CompilerStateInterface* stateInterface, InternString* str);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onDefstructMetaslot(InternString* arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a57860
        void Preprocessor::onDefstructMetaslot(InternString* arg1)
        {
            Action t;
            t.initString(ACTION_ONDEFSTRUCTMETASLOT, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onDefstructMetaslot(arg1);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onDefstructMetaslot

// @f4 0x141a578f0  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onElseEnd {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class InternString;
        class CompilerStateInterface;

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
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
            virtual void onElseEnd();
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONELSEEND = 0xa
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void init(ActionType type, CompilerStateInterface* stateInterface);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onElseEnd();

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a578f0
        void Preprocessor::onElseEnd()
        {
            Action t;
            t.init(ACTION_ONELSEEND, m_stateInterface);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onElseEnd();
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onElseEnd

// @f4 0x141a57960  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onElseStart {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class InternString;
        class CompilerStateInterface;

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
        virtual void Slot001();
        virtual void Slot002();
        virtual void Slot003();
        virtual void Slot004();
        virtual void Slot005();
        virtual void Slot006();
        virtual void Slot007();
        virtual void Slot008();
        virtual void Slot009();
            virtual void onElseStart();
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONELSESTART = 0x9
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void init(ActionType type, CompilerStateInterface* stateInterface);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onElseStart();

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a57960
        void Preprocessor::onElseStart()
        {
            Action t;
            t.init(ACTION_ONELSESTART, m_stateInterface);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onElseStart();
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onElseStart

// @f4 0x141a579d0  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onElseifStart {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class InternString;
        class CompilerStateInterface;

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
        virtual void Slot001();
        virtual void Slot002();
        virtual void Slot003();
        virtual void Slot004();
        virtual void Slot005();
        virtual void Slot006();
        virtual void Slot007();
        virtual void Slot008();
            virtual void onElseifStart();
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONELSEIFSTART = 0x8
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void init(ActionType type, CompilerStateInterface* stateInterface);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onElseifStart();

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a579d0
        void Preprocessor::onElseifStart()
        {
            Action t;
            t.init(ACTION_ONELSEIFSTART, m_stateInterface);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onElseifStart();
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onElseifStart

// @f4 0x141a57a40  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onEnterBlock {
namespace hkbInternal {
namespace hks {

class lua_State;
class CompilerStateInterface;
class InternString;

class CompilerParseAcceptor
{
public:
    virtual ~CompilerParseAcceptor();
    virtual void onParseStart();
    virtual void onParseEnd();
    virtual void onEnterBlock(int arg1);
};

class Preprocessor : public CompilerParseAcceptor
{
public:
    enum ActionType
    {
        E_onParseStart = 0,
        E_onParseEnd = 1,
        E_onEnterBlock = 2,
    };

    struct Action
    {
        void initBool(ActionType type, CompilerStateInterface* state, int value);

        ActionType m_type;
        unsigned int m_currentLine;
        unsigned int m_lastLine;
        int m_arg1;
        int m_tokenId;
        unsigned __int64 m_tokenValue;
        unsigned int m_arg2;
        unsigned int m_pad;
        unsigned int m_arg3;
        unsigned int m_pad2;
    };

    virtual void onEnterBlock(int arg1);

protected:
    int onIncomingAction(Action action);

private:
    lua_State* m_state;
    CompilerStateInterface* m_stateInterface;
    CompilerParseAcceptor* m_nextAcceptor;
};

}
}

int hkbInternal_hks_Preprocessor_onIncomingAction(hkbInternal::hks::Preprocessor* obj, hkbInternal::hks::Preprocessor::Action action);

// src: PC_PDB_2019 0x141a57a40
void hkbInternal::hks::Preprocessor::onEnterBlock(int arg1)
{
    Action t;
    t.m_tokenId = 0x400024;
    t.initBool(E_onEnterBlock, m_stateInterface, arg1);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(this, t))
        m_nextAcceptor->onEnterBlock(arg1);
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onEnterBlock

// @f4 0x141a57ac0  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onExpressionDots {
struct Action {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void v_pad_64() {}
    virtual void v_pad_65() {}
    virtual void v_pad_66() {}
    virtual void v_pad_67() {}
    virtual void v_pad_68() {}
    virtual void v_pad_69() {}
    virtual void v_pad_70() {}
    virtual void v_pad_71() {}
    virtual void v_pad_72() {}
    virtual void v_pad_73() {}
    virtual void v_pad_74() {}
    virtual void v_pad_75() {}
    virtual void v_pad_76() {}
    virtual void v_pad_77() {}
    virtual void v_pad_78() {}
    virtual void v_pad_79() {}
    virtual void v_pad_80() {}
    virtual void v_pad_81() {}
    virtual void v_pad_82() {}
    virtual void v_pad_83() {}
    virtual void v_pad_84() {}
    virtual void v_pad_85() {}
    virtual void v_pad_86() {}
    virtual void v_pad_87() {}
    virtual void v_pad_88() {}
    virtual void v_pad_89() {}
    virtual void v_pad_90() {}
    virtual void v_pad_91() {}
    virtual void v_pad_92() {}
    virtual void v_pad_93() {}
    virtual void v_pad_94() {}
    virtual void v_pad_95() {}
    virtual void v_pad_96() {}
    virtual void v_pad_97() {}
    virtual void v_pad_98() {}
    virtual void v_pad_99() {}
    virtual void v_pad_100() {}
    virtual void v_pad_101() {}
    virtual void v_pad_102() {}
    virtual void v_pad_103() {}
    virtual void v_pad_104() {}
    virtual void v_pad_105() {}
    virtual void v_pad_106() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x6a, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onExpressionDots

// @f4 0x141a57b30  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onExpressionEnd {
struct Action {
    uint8_t unk00[0x10];
    uint32_t m_token_m_id;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void v_pad_64() {}
    virtual void v_pad_65() {}
    virtual void v_pad_66() {}
    virtual void v_pad_67() {}
    virtual void v_pad_68() {}
    virtual void v_pad_69() {}
    virtual void v_pad_70() {}
    virtual void v_pad_71() {}
    virtual void v_pad_72() {}
    virtual void v_pad_73() {}
    virtual void v_pad_74() {}
    virtual void v_pad_75() {}
    virtual void v_pad_76() {}
    virtual void v_pad_77() {}
    virtual void v_pad_78() {}
    virtual void v_pad_79() {}
    virtual void v_pad_80() {}
    virtual void v_pad_81() {}
    virtual void v_pad_82() {}
    virtual void v_pad_83() {}
    virtual void v_pad_84() {}
    virtual void v_pad_85() {}
    virtual void v_pad_86() {}
    virtual void v_pad_87() {}
    virtual void v_pad_88() {}
    virtual void v_pad_89() {}
    virtual void v_pad_90() {}
    virtual void v_pad_91() {}
    virtual void v_pad_92() {}
    virtual void v_pad_93() {}
    virtual void v_pad_94() {}
    virtual void v_pad_95() {}
    virtual void v_pad_96() {}
    virtual void v_pad_97() {}
    virtual void v_pad_98() {}
    virtual void v_pad_99() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.m_token_m_id = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x63, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onExpressionEnd

// @f4 0x141a57ba0  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onExpressionFalse {
struct Action {
    uint8_t unk00[0x10];
    uint32_t m_token_m_id;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void v_pad_64() {}
    virtual void v_pad_65() {}
    virtual void v_pad_66() {}
    virtual void v_pad_67() {}
    virtual void v_pad_68() {}
    virtual void v_pad_69() {}
    virtual void v_pad_70() {}
    virtual void v_pad_71() {}
    virtual void v_pad_72() {}
    virtual void v_pad_73() {}
    virtual void v_pad_74() {}
    virtual void v_pad_75() {}
    virtual void v_pad_76() {}
    virtual void v_pad_77() {}
    virtual void v_pad_78() {}
    virtual void v_pad_79() {}
    virtual void v_pad_80() {}
    virtual void v_pad_81() {}
    virtual void v_pad_82() {}
    virtual void v_pad_83() {}
    virtual void v_pad_84() {}
    virtual void v_pad_85() {}
    virtual void v_pad_86() {}
    virtual void v_pad_87() {}
    virtual void v_pad_88() {}
    virtual void v_pad_89() {}
    virtual void v_pad_90() {}
    virtual void v_pad_91() {}
    virtual void v_pad_92() {}
    virtual void v_pad_93() {}
    virtual void v_pad_94() {}
    virtual void v_pad_95() {}
    virtual void v_pad_96() {}
    virtual void v_pad_97() {}
    virtual void v_pad_98() {}
    virtual void v_pad_99() {}
    virtual void v_pad_100() {}
    virtual void v_pad_101() {}
    virtual void v_pad_102() {}
    virtual void v_pad_103() {}
    virtual void v_pad_104() {}
    virtual void v_pad_105() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.m_token_m_id = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x69, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onExpressionFalse

// @f4 0x141a57c10  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onExpressionIndexEnd {
struct Action {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void v_pad_64() {}
    virtual void v_pad_65() {}
    virtual void v_pad_66() {}
    virtual void v_pad_67() {}
    virtual void v_pad_68() {}
    virtual void v_pad_69() {}
    virtual void v_pad_70() {}
    virtual void v_pad_71() {}
    virtual void v_pad_72() {}
    virtual void v_pad_73() {}
    virtual void v_pad_74() {}
    virtual void v_pad_75() {}
    virtual void v_pad_76() {}
    virtual void v_pad_77() {}
    virtual void v_pad_78() {}
    virtual void v_pad_79() {}
    virtual void v_pad_80() {}
    virtual void v_pad_81() {}
    virtual void v_pad_82() {}
    virtual void v_pad_83() {}
    virtual void v_pad_84() {}
    virtual void v_pad_85() {}
    virtual void v_pad_86() {}
    virtual void v_pad_87() {}
    virtual void v_pad_88() {}
    virtual void v_pad_89() {}
    virtual void v_pad_90() {}
    virtual void v_pad_91() {}
    virtual void v_pad_92() {}
    virtual void v_pad_93() {}
    virtual void v_pad_94() {}
    virtual void v_pad_95() {}
    virtual void v_pad_96() {}
    virtual void v_pad_97() {}
    virtual void v_pad_98() {}
    virtual void v_pad_99() {}
    virtual void v_pad_100() {}
    virtual void v_pad_101() {}
    virtual void v_pad_102() {}
    virtual void v_pad_103() {}
    virtual void v_pad_104() {}
    virtual void v_pad_105() {}
    virtual void v_pad_106() {}
    virtual void v_pad_107() {}
    virtual void v_pad_108() {}
    virtual void v_pad_109() {}
    virtual void v_pad_110() {}
    virtual void v_pad_111() {}
    virtual void v_pad_112() {}
    virtual void v_pad_113() {}
    virtual void v_pad_114() {}
    virtual void v_pad_115() {}
    virtual void v_pad_116() {}
    virtual void v_pad_117() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x75, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onExpressionIndexEnd

// @f4 0x141a57c80  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onExpressionIndexStart {
struct Action {
    uint8_t unk00[0x10];
    uint32_t m_token_m_id;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void v_pad_64() {}
    virtual void v_pad_65() {}
    virtual void v_pad_66() {}
    virtual void v_pad_67() {}
    virtual void v_pad_68() {}
    virtual void v_pad_69() {}
    virtual void v_pad_70() {}
    virtual void v_pad_71() {}
    virtual void v_pad_72() {}
    virtual void v_pad_73() {}
    virtual void v_pad_74() {}
    virtual void v_pad_75() {}
    virtual void v_pad_76() {}
    virtual void v_pad_77() {}
    virtual void v_pad_78() {}
    virtual void v_pad_79() {}
    virtual void v_pad_80() {}
    virtual void v_pad_81() {}
    virtual void v_pad_82() {}
    virtual void v_pad_83() {}
    virtual void v_pad_84() {}
    virtual void v_pad_85() {}
    virtual void v_pad_86() {}
    virtual void v_pad_87() {}
    virtual void v_pad_88() {}
    virtual void v_pad_89() {}
    virtual void v_pad_90() {}
    virtual void v_pad_91() {}
    virtual void v_pad_92() {}
    virtual void v_pad_93() {}
    virtual void v_pad_94() {}
    virtual void v_pad_95() {}
    virtual void v_pad_96() {}
    virtual void v_pad_97() {}
    virtual void v_pad_98() {}
    virtual void v_pad_99() {}
    virtual void v_pad_100() {}
    virtual void v_pad_101() {}
    virtual void v_pad_102() {}
    virtual void v_pad_103() {}
    virtual void v_pad_104() {}
    virtual void v_pad_105() {}
    virtual void v_pad_106() {}
    virtual void v_pad_107() {}
    virtual void v_pad_108() {}
    virtual void v_pad_109() {}
    virtual void v_pad_110() {}
    virtual void v_pad_111() {}
    virtual void v_pad_112() {}
    virtual void v_pad_113() {}
    virtual void v_pad_114() {}
    virtual void v_pad_115() {}
    virtual void v_pad_116() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.m_token_m_id = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x74, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onExpressionIndexStart

// @f4 0x141a57cf0  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onExpressionIntLiteral {
// src: PC_PDB_2019 0x141a57cf0 (symbol map: hkbInternal::hks::Preprocessor::onExpressionIntLiteral(unsigned __int64, int);
//      Action::initUint64Tid, Preprocessor::onIncomingAction(Action) taking the action by value)

namespace hkbInternal {
namespace hks {

class CompilerStateInterface;

class CompilerParseAcceptor
{
public:
    virtual void Slot000() = 0;
    virtual void Slot001() = 0;
    virtual void Slot002() = 0;
    virtual void Slot003() = 0;
    virtual void Slot004() = 0;
    virtual void Slot005() = 0;
    virtual void Slot006() = 0;
    virtual void Slot007() = 0;
    virtual void Slot008() = 0;
    virtual void Slot009() = 0;
    virtual void Slot010() = 0;
    virtual void Slot011() = 0;
    virtual void Slot012() = 0;
    virtual void Slot013() = 0;
    virtual void Slot014() = 0;
    virtual void Slot015() = 0;
    virtual void Slot016() = 0;
    virtual void Slot017() = 0;
    virtual void Slot018() = 0;
    virtual void Slot019() = 0;
    virtual void Slot020() = 0;
    virtual void Slot021() = 0;
    virtual void Slot022() = 0;
    virtual void Slot023() = 0;
    virtual void Slot024() = 0;
    virtual void Slot025() = 0;
    virtual void Slot026() = 0;
    virtual void Slot027() = 0;
    virtual void Slot028() = 0;
    virtual void Slot029() = 0;
    virtual void Slot030() = 0;
    virtual void Slot031() = 0;
    virtual void Slot032() = 0;
    virtual void Slot033() = 0;
    virtual void Slot034() = 0;
    virtual void Slot035() = 0;
    virtual void Slot036() = 0;
    virtual void Slot037() = 0;
    virtual void Slot038() = 0;
    virtual void Slot039() = 0;
    virtual void Slot040() = 0;
    virtual void Slot041() = 0;
    virtual void Slot042() = 0;
    virtual void Slot043() = 0;
    virtual void Slot044() = 0;
    virtual void Slot045() = 0;
    virtual void Slot046() = 0;
    virtual void Slot047() = 0;
    virtual void Slot048() = 0;
    virtual void Slot049() = 0;
    virtual void Slot050() = 0;
    virtual void Slot051() = 0;
    virtual void Slot052() = 0;
    virtual void Slot053() = 0;
    virtual void Slot054() = 0;
    virtual void Slot055() = 0;
    virtual void Slot056() = 0;
    virtual void Slot057() = 0;
    virtual void Slot058() = 0;
    virtual void Slot059() = 0;
    virtual void Slot060() = 0;
    virtual void Slot061() = 0;
    virtual void Slot062() = 0;
    virtual void Slot063() = 0;
    virtual void Slot064() = 0;
    virtual void Slot065() = 0;
    virtual void Slot066() = 0;
    virtual void Slot067() = 0;
    virtual void Slot068() = 0;
    virtual void Slot069() = 0;
    virtual void Slot070() = 0;
    virtual void Slot071() = 0;
    virtual void Slot072() = 0;
    virtual void Slot073() = 0;
    virtual void Slot074() = 0;
    virtual void Slot075() = 0;
    virtual void Slot076() = 0;
    virtual void Slot077() = 0;
    virtual void Slot078() = 0;
    virtual void Slot079() = 0;
    virtual void Slot080() = 0;
    virtual void Slot081() = 0;
    virtual void Slot082() = 0;
    virtual void Slot083() = 0;
    virtual void Slot084() = 0;
    virtual void Slot085() = 0;
    virtual void Slot086() = 0;
    virtual void Slot087() = 0;
    virtual void Slot088() = 0;
    virtual void Slot089() = 0;
    virtual void Slot090() = 0;
    virtual void Slot091() = 0;
    virtual void Slot092() = 0;
    virtual void Slot093() = 0;
    virtual void Slot094() = 0;
    virtual void Slot095() = 0;
    virtual void Slot096() = 0;
    virtual void Slot097() = 0;
    virtual void Slot098() = 0;
    virtual void Slot099() = 0;
    virtual void Slot100() = 0;
    virtual void Slot101() = 0;
    virtual void Slot102() = 0;
    virtual void onExpressionIntLiteral(uint64_t value, int tid) = 0;
};

// src: PC_PDB_2019 0x141a57cf0
class Preprocessor : public CompilerParseAcceptor
{
public:
    enum ActionType
    {
        ACTION_EXPRESSION_INT_LITERAL = 0x66
    };

    struct Location
    {
        Location() : m_packed(0x400024) {}

        uint32_t m_packed;
        uint32_t unk04;
        uint64_t unk08;
    };

    struct Action
    {
        void initUint64Tid(ActionType type, CompilerStateInterface* state, uint64_t value, int tid);

        ActionType m_type;          // 00
        int m_line;                 // 04
        int m_column;               // 08
        Location m_where;  // 10
        uint64_t m_uint64;          // 20
        int m_tid;                  // 28
    };

    virtual void onExpressionIntLiteral(uint64_t value, int tid);

protected:
    int onIncomingAction(Action action);

    void* unk08;
    CompilerStateInterface* m_state;   // 10
    CompilerParseAcceptor* m_acceptor; // 18
};

void Preprocessor::onExpressionIntLiteral(uint64_t arg1, int arg2)
{
    Action t;
    t.initUint64Tid(ACTION_EXPRESSION_INT_LITERAL, m_state, arg1, arg2);
    if (onIncomingAction(t)) {
        m_acceptor->onExpressionIntLiteral(arg1, arg2);
    }
}

}  // namespace hks
}  // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_Preprocessor_onExpressionIntLiteral

// @f4 0x141a57d90  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onExpressionListNext {
struct Action {
    uint8_t unk00[0x10];
    uint32_t m_token_m_id;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void v_pad_64() {}
    virtual void v_pad_65() {}
    virtual void v_pad_66() {}
    virtual void v_pad_67() {}
    virtual void v_pad_68() {}
    virtual void v_pad_69() {}
    virtual void v_pad_70() {}
    virtual void v_pad_71() {}
    virtual void v_pad_72() {}
    virtual void v_pad_73() {}
    virtual void v_pad_74() {}
    virtual void v_pad_75() {}
    virtual void v_pad_76() {}
    virtual void v_pad_77() {}
    virtual void v_pad_78() {}
    virtual void v_pad_79() {}
    virtual void v_pad_80() {}
    virtual void v_pad_81() {}
    virtual void v_pad_82() {}
    virtual void v_pad_83() {}
    virtual void v_pad_84() {}
    virtual void v_pad_85() {}
    virtual void v_pad_86() {}
    virtual void v_pad_87() {}
    virtual void v_pad_88() {}
    virtual void v_pad_89() {}
    virtual void v_pad_90() {}
    virtual void v_pad_91() {}
    virtual void v_pad_92() {}
    virtual void v_pad_93() {}
    virtual void v_pad_94() {}
    virtual void v_pad_95() {}
    virtual void v_pad_96() {}
    virtual void v_pad_97() {}
    virtual void v_pad_98() {}
    virtual void v_pad_99() {}
    virtual void v_pad_100() {}
    virtual void v_pad_101() {}
    virtual void v_pad_102() {}
    virtual void v_pad_103() {}
    virtual void v_pad_104() {}
    virtual void v_pad_105() {}
    virtual void v_pad_106() {}
    virtual void v_pad_107() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.m_token_m_id = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x6b, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onExpressionListNext

// @f4 0x141a57e00  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onExpressionNil {
struct Action {
    uint8_t unk00[0x10];
    uint32_t m_token_m_id;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void v_pad_64() {}
    virtual void v_pad_65() {}
    virtual void v_pad_66() {}
    virtual void v_pad_67() {}
    virtual void v_pad_68() {}
    virtual void v_pad_69() {}
    virtual void v_pad_70() {}
    virtual void v_pad_71() {}
    virtual void v_pad_72() {}
    virtual void v_pad_73() {}
    virtual void v_pad_74() {}
    virtual void v_pad_75() {}
    virtual void v_pad_76() {}
    virtual void v_pad_77() {}
    virtual void v_pad_78() {}
    virtual void v_pad_79() {}
    virtual void v_pad_80() {}
    virtual void v_pad_81() {}
    virtual void v_pad_82() {}
    virtual void v_pad_83() {}
    virtual void v_pad_84() {}
    virtual void v_pad_85() {}
    virtual void v_pad_86() {}
    virtual void v_pad_87() {}
    virtual void v_pad_88() {}
    virtual void v_pad_89() {}
    virtual void v_pad_90() {}
    virtual void v_pad_91() {}
    virtual void v_pad_92() {}
    virtual void v_pad_93() {}
    virtual void v_pad_94() {}
    virtual void v_pad_95() {}
    virtual void v_pad_96() {}
    virtual void v_pad_97() {}
    virtual void v_pad_98() {}
    virtual void v_pad_99() {}
    virtual void v_pad_100() {}
    virtual void v_pad_101() {}
    virtual void v_pad_102() {}
    virtual void v_pad_103() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.m_token_m_id = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x67, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onExpressionNil

// @f4 0x141a57e70  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onExpressionNumber {
struct CompilerStateInterface;

struct CompilerParseAcceptor {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0() = 0;
    virtual void unkc8() = 0;
    virtual void unkd0() = 0;
    virtual void unkd8() = 0;
    virtual void unke0() = 0;
    virtual void unke8() = 0;
    virtual void unkf0() = 0;
    virtual void unkf8() = 0;
    virtual void unk100() = 0;
    virtual void unk108() = 0;
    virtual void unk110() = 0;
    virtual void unk118() = 0;
    virtual void unk120() = 0;
    virtual void unk128() = 0;
    virtual void unk130() = 0;
    virtual void unk138() = 0;
    virtual void unk140() = 0;
    virtual void unk148() = 0;
    virtual void unk150() = 0;
    virtual void unk158() = 0;
    virtual void unk160() = 0;
    virtual void unk168() = 0;
    virtual void unk170() = 0;
    virtual void unk178() = 0;
    virtual void unk180() = 0;
    virtual void unk188() = 0;
    virtual void unk190() = 0;
    virtual void unk198() = 0;
    virtual void unk1a0() = 0;
    virtual void unk1a8() = 0;
    virtual void unk1b0() = 0;
    virtual void unk1b8() = 0;
    virtual void unk1c0() = 0;
    virtual void unk1c8() = 0;
    virtual void unk1d0() = 0;
    virtual void unk1d8() = 0;
    virtual void unk1e0() = 0;
    virtual void unk1e8() = 0;
    virtual void unk1f0() = 0;
    virtual void unk1f8() = 0;
    virtual void unk200() = 0;
    virtual void unk208() = 0;
    virtual void unk210() = 0;
    virtual void unk218() = 0;
    virtual void unk220() = 0;
    virtual void unk228() = 0;
    virtual void unk230() = 0;
    virtual void unk238() = 0;
    virtual void unk240() = 0;
    virtual void unk248() = 0;
    virtual void unk250() = 0;
    virtual void unk258() = 0;
    virtual void unk260() = 0;
    virtual void unk268() = 0;
    virtual void unk270() = 0;
    virtual void unk278() = 0;
    virtual void unk280() = 0;
    virtual void unk288() = 0;
    virtual void unk290() = 0;
    virtual void unk298() = 0;
    virtual void unk2a0() = 0;
    virtual void unk2a8() = 0;
    virtual void unk2b0() = 0;
    virtual void unk2b8() = 0;
    virtual void unk2c0() = 0;
    virtual void unk2c8() = 0;
    virtual void unk2d0() = 0;
    virtual void unk2d8() = 0;
    virtual void unk2e0() = 0;
    virtual void unk2e8() = 0;
    virtual void unk2f0() = 0;
    virtual void unk2f8() = 0;
    virtual void unk300() = 0;
    virtual void unk308() = 0;
    virtual void unk310() = 0;
    virtual void unk318() = 0;
    virtual void unk320() = 0;
    virtual void unk328(float value) = 0;
};

struct Action {
    uint8_t unk00[0x10];
    uint32_t unk10;
    uint8_t unk14[0x0c];
    uint8_t unk20[0x10];
};

struct Preprocessor {
    uint8_t unk00[0x10];
    CompilerStateInterface* stateInterface;
    CompilerParseAcceptor* nextAcceptor;
};

void hkbInternal_hks_Preprocessor_Action_initNumber(Action* action, int actionType, CompilerStateInterface* stateInterface, float value);
int hkbInternal_hks_Preprocessor_onIncomingAction(Preprocessor* self, Action action);

void hkbInternal_hks_Preprocessor_onExpressionNumber(Preprocessor* self, float arg1)
{
    Action t;
    t.unk10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_initNumber(&t, 100, self->stateInterface, arg1);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t))
        self->nextAcceptor->unk328(arg1);
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onExpressionNumber

// @f4 0x141a57f00  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onExpressionStart {
struct Action {
    uint8_t unk00[0x10];
    uint32_t m_token_m_id;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void v_pad_64() {}
    virtual void v_pad_65() {}
    virtual void v_pad_66() {}
    virtual void v_pad_67() {}
    virtual void v_pad_68() {}
    virtual void v_pad_69() {}
    virtual void v_pad_70() {}
    virtual void v_pad_71() {}
    virtual void v_pad_72() {}
    virtual void v_pad_73() {}
    virtual void v_pad_74() {}
    virtual void v_pad_75() {}
    virtual void v_pad_76() {}
    virtual void v_pad_77() {}
    virtual void v_pad_78() {}
    virtual void v_pad_79() {}
    virtual void v_pad_80() {}
    virtual void v_pad_81() {}
    virtual void v_pad_82() {}
    virtual void v_pad_83() {}
    virtual void v_pad_84() {}
    virtual void v_pad_85() {}
    virtual void v_pad_86() {}
    virtual void v_pad_87() {}
    virtual void v_pad_88() {}
    virtual void v_pad_89() {}
    virtual void v_pad_90() {}
    virtual void v_pad_91() {}
    virtual void v_pad_92() {}
    virtual void v_pad_93() {}
    virtual void v_pad_94() {}
    virtual void v_pad_95() {}
    virtual void v_pad_96() {}
    virtual void v_pad_97() {}
    virtual void v_pad_98() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.m_token_m_id = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x62, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onExpressionStart

// @f4 0x141a57f70  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onExpressionString {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class InternString;
        class CompilerStateInterface;

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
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
            virtual void onExpressionString(InternString* arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONEXPRESSIONSTRING = 0x65
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void initString(ActionType type, CompilerStateInterface* stateInterface, InternString* str);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onExpressionString(InternString* arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a57f70
        void Preprocessor::onExpressionString(InternString* arg1)
        {
            Action t;
            t.initString(ACTION_ONEXPRESSIONSTRING, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onExpressionString(arg1);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onExpressionString

// @f4 0x141a58000  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onExpressionTrue {
struct Action {
    uint8_t unk00[0x10];
    uint32_t m_token_m_id;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void v_pad_64() {}
    virtual void v_pad_65() {}
    virtual void v_pad_66() {}
    virtual void v_pad_67() {}
    virtual void v_pad_68() {}
    virtual void v_pad_69() {}
    virtual void v_pad_70() {}
    virtual void v_pad_71() {}
    virtual void v_pad_72() {}
    virtual void v_pad_73() {}
    virtual void v_pad_74() {}
    virtual void v_pad_75() {}
    virtual void v_pad_76() {}
    virtual void v_pad_77() {}
    virtual void v_pad_78() {}
    virtual void v_pad_79() {}
    virtual void v_pad_80() {}
    virtual void v_pad_81() {}
    virtual void v_pad_82() {}
    virtual void v_pad_83() {}
    virtual void v_pad_84() {}
    virtual void v_pad_85() {}
    virtual void v_pad_86() {}
    virtual void v_pad_87() {}
    virtual void v_pad_88() {}
    virtual void v_pad_89() {}
    virtual void v_pad_90() {}
    virtual void v_pad_91() {}
    virtual void v_pad_92() {}
    virtual void v_pad_93() {}
    virtual void v_pad_94() {}
    virtual void v_pad_95() {}
    virtual void v_pad_96() {}
    virtual void v_pad_97() {}
    virtual void v_pad_98() {}
    virtual void v_pad_99() {}
    virtual void v_pad_100() {}
    virtual void v_pad_101() {}
    virtual void v_pad_102() {}
    virtual void v_pad_103() {}
    virtual void v_pad_104() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.m_token_m_id = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x68, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onExpressionTrue

// @f4 0x141a58070  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onField {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class InternString;
        class CompilerStateInterface;

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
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
            virtual void onField(InternString* arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONFIELD = 0x4c
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void initString(ActionType type, CompilerStateInterface* stateInterface, InternString* str);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onField(InternString* arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a58070
        void Preprocessor::onField(InternString* arg1)
        {
            Action t;
            t.initString(ACTION_ONFIELD, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onField(arg1);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onField

// @f4 0x141a58100  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onFieldSeparator {
struct Action {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void v_pad_64() {}
    virtual void v_pad_65() {}
    virtual void v_pad_66() {}
    virtual void v_pad_67() {}
    virtual void v_pad_68() {}
    virtual void v_pad_69() {}
    virtual void v_pad_70() {}
    virtual void v_pad_71() {}
    virtual void v_pad_72() {}
    virtual void v_pad_73() {}
    virtual void v_pad_74() {}
    virtual void v_pad_75() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x4b, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onFieldSeparator

// @f4 0x141a58170  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onForBody {
struct Action {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x14, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onForBody

// @f4 0x141a581e0  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onForBodyEnd {
struct Action {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x16, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onForBodyEnd

// @f4 0x141a58250  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onForBodyStart {
struct Action {
    uint8_t unk00[0x10];
    uint32_t m_token_m_id;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.m_token_m_id = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x15, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onForBodyStart

// @f4 0x141a582c0  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onForEnd {
struct Action {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x13, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onForEnd

// @f4 0x141a58330  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onForListEnd {
struct Action {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x22, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onForListEnd

// @f4 0x141a583a0  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onForListIterSourceEnd {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class InternString;
        class CompilerStateInterface;

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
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
            virtual void onForListIterSourceEnd(unsigned int arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONFORLISTITERSOURCEEND = 0x27
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void initUint(ActionType type, CompilerStateInterface* stateInterface, unsigned int value);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onForListIterSourceEnd(unsigned int arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a583a0
        void Preprocessor::onForListIterSourceEnd(unsigned int arg1)
        {
            Action t;
            t.initUint(ACTION_ONFORLISTITERSOURCEEND, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onForListIterSourceEnd(arg1);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onForListIterSourceEnd

// @f4 0x141a58420  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onForListIterSourceStart {
struct Action {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x26, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onForListIterSourceStart

// @f4 0x141a58490  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onForListIterator {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class InternString;
        class CompilerStateInterface;

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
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
            virtual void onForListIterator(InternString* arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONFORLISTITERATOR = 0x25
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void initString(ActionType type, CompilerStateInterface* stateInterface, InternString* str);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onForListIterator(InternString* arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a58490
        void Preprocessor::onForListIterator(InternString* arg1)
        {
            Action t;
            t.initString(ACTION_ONFORLISTITERATOR, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onForListIterator(arg1);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onForListIterator

// @f4 0x141a58520  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:408
namespace ns_hkbInternal_hks_Preprocessor_onForListIteratorTyped {
namespace hkbInternal { namespace hks {

class InternString;
struct CompilerToken
{
    uint32_t a;
    uint32_t a2;
    uint64_t b;
    CompilerToken() : a(0x400024) {}
};

class CompilerStateInterface
{
public:
    virtual void v0();
};

class CompilerParseAcceptor
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void onForListIteratorTyped(InternString* arg1, InternString* arg2);
};

class Preprocessor : public CompilerParseAcceptor
{
public:
    enum ActionType { ACTION_NONE };

    struct Action
    {
        void initStringString(ActionType type, CompilerStateInterface* stateInterface, InternString* arg1, InternString* arg2);

        ActionType m_type;
        uint32_t m_currentLine;
        uint32_t m_lastLine;
        CompilerToken m_token;
        char m_pad[0x30 - 0x20];
    };

protected:
    int onIncomingAction(Action action);
public:
    virtual void onForListIteratorTyped(InternString* arg1, InternString* arg2);

    void* m_state;
    CompilerStateInterface* m_stateInterface;
    CompilerParseAcceptor* m_nextAcceptor;
};

} }

// src: PC_PDB_2019 0x141a58520
void hkbInternal::hks::Preprocessor::onForListIteratorTyped(InternString* arg1, InternString* arg2)
{
    Action t;
    t.initStringString((ActionType)0x8e, m_stateInterface, arg1, arg2);
    if (onIncomingAction(t))
        m_nextAcceptor->onForListIteratorTyped(arg1, arg2);
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onForListIteratorTyped

// @f4 0x141a585c0  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onForListIteratorsEnd {
struct Action {
    uint8_t unk00[0x10];
    uint32_t m_token_m_id;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.m_token_m_id = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x24, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onForListIteratorsEnd

// @f4 0x141a58630  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onForListIteratorsStart {
struct Action {
    uint8_t unk00[0x10];
    uint32_t m_token_m_id;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.m_token_m_id = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x23, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onForListIteratorsStart

// @f4 0x141a586a0  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onForListStart {
struct Action {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x21, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onForListStart

// @f4 0x141a58710  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onForNumericDefaultStep {
struct Action {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x20, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onForNumericDefaultStep

// @f4 0x141a58780  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onForNumericEnd {
struct Action {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x18, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onForNumericEnd

// @f4 0x141a587f0  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onForNumericInitValueEnd {
struct Action {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x1b, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onForNumericInitValueEnd

// @f4 0x141a58860  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onForNumericInitValueStart {
struct Action {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x1a, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onForNumericInitValueStart

// @f4 0x141a588d0  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onForNumericIterator {
namespace hkbInternal {
namespace hks {

class InternString;

class CompilerParseAcceptor {
public:
    virtual void pre00() = 0;
    virtual void pre01() = 0;
    virtual void pre02() = 0;
    virtual void pre03() = 0;
    virtual void pre04() = 0;
    virtual void pre05() = 0;
    virtual void pre06() = 0;
    virtual void pre07() = 0;
    virtual void pre08() = 0;
    virtual void pre09() = 0;
    virtual void pre10() = 0;
    virtual void pre11() = 0;
    virtual void pre12() = 0;
    virtual void pre13() = 0;
    virtual void pre14() = 0;
    virtual void pre15() = 0;
    virtual void pre16() = 0;
    virtual void pre17() = 0;
    virtual void pre18() = 0;
    virtual void pre19() = 0;
    virtual void pre20() = 0;
    virtual void pre21() = 0;
    virtual void pre22() = 0;
    virtual void pre23() = 0;
    virtual void pre24() = 0;
    virtual void pre25() = 0;
    virtual void onForNumericIterator(InternString* arg1) = 0;
};

class Preprocessor : public CompilerParseAcceptor {
public:
    struct CompilerToken {
        int m_id;
        union {
            float m_number;
            void* m_string;
            unsigned __int64 m_literalInt;
        } u;
    };

    struct ActionArgs {
        union {
            struct { int arg1; } ArgBool;
            struct { unsigned int arg1; } ArgUint;
            struct { void* arg1; } ArgString;
            struct { void* arg1; void* arg2; } ArgStringString;
            struct { unsigned __int64 arg1; int arg2; } ArgUint64Tid;
        };
    };

    struct Action {
        int m_type;
        unsigned int m_currentLine;
        unsigned int m_lastLine;
        CompilerToken m_token;
        ActionArgs m_args;
    };
    struct __declspec(align(16)) AlignedAction {
        __m128 m_vec[3];
    };

    void* m_state;
    void* m_stateInterface;
    CompilerParseAcceptor* m_nextAcceptor;

    virtual void onForNumericIterator(InternString* arg1);
};

extern "C" {
void hkbInternal_hks_Preprocessor_Action_initString(void* action, int kind, void* state, void* name);
int hkbInternal_hks_Preprocessor_onIncomingAction(void* self, void* action);
}

void Preprocessor::onForNumericIterator(InternString* arg1) // src: PC_PDB_2019 0x141a588d0
{
    Action t;
    AlignedAction e;
    t.m_token.m_id = 0x400024;
    hkbInternal_hks_Preprocessor_Action_initString(&t, 0x19, m_stateInterface, arg1);
    // Copy the dispatch action into the callback's action object.
    const __m128 __unaligned* src = (const __m128 __unaligned*)&t;
    e.m_vec[0] = src[0];
    e.m_vec[1] = src[1];
    e.m_vec[2] = src[2];
    if (hkbInternal_hks_Preprocessor_onIncomingAction(this, &e) != 0)
        m_nextAcceptor->onForNumericIterator(arg1);
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_Preprocessor_onForNumericIterator

// @f4 0x141a58960  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:408
namespace ns_hkbInternal_hks_Preprocessor_onForNumericIteratorTyped {
struct Action
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t flags;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct CompilerParseAcceptor;

struct TargetVTable
{
    void* unk000[0x87];
    uint32_t (*unk438)(CompilerParseAcceptor* self, void* arg2, void* arg3);
};

struct CompilerParseAcceptor
{
    TargetVTable* vtable;
};

struct Preprocessor
{
    uint64_t unk00;
    uint64_t unk08;
    void* source;
    CompilerParseAcceptor* target;
};

void hkbInternal_hks_Preprocessor_Action_initStringString(Action* data, uint32_t code, void* source, void* arg2, void* arg3);
uint32_t hkbInternal_hks_Preprocessor_onIncomingAction(Preprocessor* context, Action data);

uint32_t hkbInternal_hks_Preprocessor_onForNumericIteratorTyped(Preprocessor* context, void* arg1, void* arg2)
{
    Action t;
    t.flags = 0x400024;
    hkbInternal_hks_Preprocessor_Action_initStringString(&t, 0x8d, context->source, arg1, arg2);

    uint32_t status = hkbInternal_hks_Preprocessor_onIncomingAction(context, t);
    if (status != 0)
    {
        CompilerParseAcceptor* target = context->target;
        status = target->vtable->unk438(target, arg1, arg2);
    }
    return status;
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onForNumericIteratorTyped

// @f4 0x141a58a00  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onForNumericLimitValueEnd {
struct Action {
    uint8_t unk00[0x10];
    uint32_t m_token_m_id;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.m_token_m_id = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x1d, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onForNumericLimitValueEnd

// @f4 0x141a58a70  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onForNumericLimitValueStart {
struct Action {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x1c, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onForNumericLimitValueStart

// @f4 0x141a58ae0  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onForNumericStart {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class InternString;
        class CompilerStateInterface;

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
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
            virtual void onForNumericStart(unsigned int arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONFORNUMERICSTART = 0x17
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void initUint(ActionType type, CompilerStateInterface* stateInterface, unsigned int value);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onForNumericStart(unsigned int arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a58ae0
        void Preprocessor::onForNumericStart(unsigned int arg1)
        {
            Action t;
            t.initUint(ACTION_ONFORNUMERICSTART, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onForNumericStart(arg1);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onForNumericStart

// @f4 0x141a58b60  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onForNumericStepValueEnd {
struct Action {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x1f, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onForNumericStepValueEnd

// @f4 0x141a58bd0  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onForNumericStepValueStart {
struct Action {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x1e, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onForNumericStepValueStart

// @f4 0x141a58c40  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onForStart {
struct Action {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x12, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onForStart

// @f4 0x141a58cb0  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onFunctionArglistEmpty {
struct Action {
    uint8_t unk00[0x10];
    uint32_t m_token_m_id;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.m_token_m_id = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x37, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onFunctionArglistEmpty

// @f4 0x141a58d20  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onFunctionArglistEnd {
struct Action {
    uint8_t unk00[0x10];
    uint32_t m_token_m_id;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.m_token_m_id = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x34, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onFunctionArglistEnd

// @f4 0x141a58d90  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onFunctionArglistStart {
struct Action {
    uint8_t unk00[0x10];
    uint32_t m_token_m_id;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.m_token_m_id = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x33, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onFunctionArglistStart

// @f4 0x141a58e00  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onFunctionArgumentsEmpty {
struct Action {
    uint8_t unk00[0x10];
    uint32_t m_token_m_id;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void v_pad_64() {}
    virtual void v_pad_65() {}
    virtual void v_pad_66() {}
    virtual void v_pad_67() {}
    virtual void v_pad_68() {}
    virtual void v_pad_69() {}
    virtual void v_pad_70() {}
    virtual void v_pad_71() {}
    virtual void v_pad_72() {}
    virtual void v_pad_73() {}
    virtual void v_pad_74() {}
    virtual void v_pad_75() {}
    virtual void v_pad_76() {}
    virtual void v_pad_77() {}
    virtual void v_pad_78() {}
    virtual void v_pad_79() {}
    virtual void v_pad_80() {}
    virtual void v_pad_81() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.m_token_m_id = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x51, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onFunctionArgumentsEmpty

// @f4 0x141a58e70  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onFunctionArgumentsEnd {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class InternString;
        class CompilerStateInterface;

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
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
            virtual void onFunctionArgumentsEnd(unsigned int arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONFUNCTIONARGUMENTSEND = 0x50
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void initUint(ActionType type, CompilerStateInterface* stateInterface, unsigned int value);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onFunctionArgumentsEnd(unsigned int arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a58e70
        void Preprocessor::onFunctionArgumentsEnd(unsigned int arg1)
        {
            Action t;
            t.initUint(ACTION_ONFUNCTIONARGUMENTSEND, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onFunctionArgumentsEnd(arg1);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onFunctionArgumentsEnd

// @f4 0x141a58ef0  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onFunctionArgumentsListEnd {
struct Action {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void v_pad_64() {}
    virtual void v_pad_65() {}
    virtual void v_pad_66() {}
    virtual void v_pad_67() {}
    virtual void v_pad_68() {}
    virtual void v_pad_69() {}
    virtual void v_pad_70() {}
    virtual void v_pad_71() {}
    virtual void v_pad_72() {}
    virtual void v_pad_73() {}
    virtual void v_pad_74() {}
    virtual void v_pad_75() {}
    virtual void v_pad_76() {}
    virtual void v_pad_77() {}
    virtual void v_pad_78() {}
    virtual void v_pad_79() {}
    virtual void v_pad_80() {}
    virtual void v_pad_81() {}
    virtual void v_pad_82() {}
    virtual void v_pad_83() {}
    virtual void v_pad_84() {}
    virtual void v_pad_85() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x55, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onFunctionArgumentsListEnd

// @f4 0x141a58f60  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onFunctionArgumentsListStart {
struct Action {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void v_pad_64() {}
    virtual void v_pad_65() {}
    virtual void v_pad_66() {}
    virtual void v_pad_67() {}
    virtual void v_pad_68() {}
    virtual void v_pad_69() {}
    virtual void v_pad_70() {}
    virtual void v_pad_71() {}
    virtual void v_pad_72() {}
    virtual void v_pad_73() {}
    virtual void v_pad_74() {}
    virtual void v_pad_75() {}
    virtual void v_pad_76() {}
    virtual void v_pad_77() {}
    virtual void v_pad_78() {}
    virtual void v_pad_79() {}
    virtual void v_pad_80() {}
    virtual void v_pad_81() {}
    virtual void v_pad_82() {}
    virtual void v_pad_83() {}
    virtual void v_pad_84() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x54, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onFunctionArgumentsListStart

// @f4 0x141a58fd0  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onFunctionArgumentsLiteral {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class InternString;
        class CompilerStateInterface;

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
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
            virtual void onFunctionArgumentsLiteral(InternString* arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONFUNCTIONARGUMENTSLITERAL = 0x53
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void initString(ActionType type, CompilerStateInterface* stateInterface, InternString* str);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onFunctionArgumentsLiteral(InternString* arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a58fd0
        void Preprocessor::onFunctionArgumentsLiteral(InternString* arg1)
        {
            Action t;
            t.initString(ACTION_ONFUNCTIONARGUMENTSLITERAL, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onFunctionArgumentsLiteral(arg1);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onFunctionArgumentsLiteral

// @f4 0x141a59060  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onFunctionArgumentsStart {
struct Action {
    uint8_t unk00[0x10];
    uint32_t m_token_m_id;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void v_pad_64() {}
    virtual void v_pad_65() {}
    virtual void v_pad_66() {}
    virtual void v_pad_67() {}
    virtual void v_pad_68() {}
    virtual void v_pad_69() {}
    virtual void v_pad_70() {}
    virtual void v_pad_71() {}
    virtual void v_pad_72() {}
    virtual void v_pad_73() {}
    virtual void v_pad_74() {}
    virtual void v_pad_75() {}
    virtual void v_pad_76() {}
    virtual void v_pad_77() {}
    virtual void v_pad_78() {}
    virtual void v_pad_79() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.m_token_m_id = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x4f, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onFunctionArgumentsStart

// @f4 0x141a590d0  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onFunctionArgumentsTable {
struct Action {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void v_pad_64() {}
    virtual void v_pad_65() {}
    virtual void v_pad_66() {}
    virtual void v_pad_67() {}
    virtual void v_pad_68() {}
    virtual void v_pad_69() {}
    virtual void v_pad_70() {}
    virtual void v_pad_71() {}
    virtual void v_pad_72() {}
    virtual void v_pad_73() {}
    virtual void v_pad_74() {}
    virtual void v_pad_75() {}
    virtual void v_pad_76() {}
    virtual void v_pad_77() {}
    virtual void v_pad_78() {}
    virtual void v_pad_79() {}
    virtual void v_pad_80() {}
    virtual void v_pad_81() {}
    virtual void v_pad_82() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x52, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onFunctionArgumentsTable

// @f4 0x141a59140  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onFunctionBodyEnd {
struct Action {
    uint8_t unk00[0x10];
    uint32_t m_token_m_id;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.m_token_m_id = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x39, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onFunctionBodyEnd

// @f4 0x141a591b0  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onFunctionBodyStart {
struct Action {
    uint8_t unk00[0x10];
    uint32_t m_token_m_id;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.m_token_m_id = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x38, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onFunctionBodyStart

// @f4 0x141a59220  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onFunctionBodystatEnd {
struct Action {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void v_pad_64() {}
    virtual void v_pad_65() {}
    virtual void v_pad_66() {}
    virtual void v_pad_67() {}
    virtual void v_pad_68() {}
    virtual void v_pad_69() {}
    virtual void v_pad_70() {}
    virtual void v_pad_71() {}
    virtual void v_pad_72() {}
    virtual void v_pad_73() {}
    virtual void v_pad_74() {}
    virtual void v_pad_75() {}
    virtual void v_pad_76() {}
    virtual void v_pad_77() {}
    virtual void v_pad_78() {}
    virtual void v_pad_79() {}
    virtual void v_pad_80() {}
    virtual void v_pad_81() {}
    virtual void v_pad_82() {}
    virtual void v_pad_83() {}
    virtual void v_pad_84() {}
    virtual void v_pad_85() {}
    virtual void v_pad_86() {}
    virtual void v_pad_87() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x57, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onFunctionBodystatEnd

// @f4 0x141a59290  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onFunctionBodystatStart {
struct Message
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct CompilerParseAcceptor
{
    virtual void unk000() = 0;
    virtual void unk008() = 0;
    virtual void unk010() = 0;
    virtual void unk018() = 0;
    virtual void unk020() = 0;
    virtual void unk028() = 0;
    virtual void unk030() = 0;
    virtual void unk038() = 0;
    virtual void unk040() = 0;
    virtual void unk048() = 0;
    virtual void unk050() = 0;
    virtual void unk058() = 0;
    virtual void unk060() = 0;
    virtual void unk068() = 0;
    virtual void unk070() = 0;
    virtual void unk078() = 0;
    virtual void unk080() = 0;
    virtual void unk088() = 0;
    virtual void unk090() = 0;
    virtual void unk098() = 0;
    virtual void unk0a0() = 0;
    virtual void unk0a8() = 0;
    virtual void unk0b0() = 0;
    virtual void unk0b8() = 0;
    virtual void unk0c0() = 0;
    virtual void unk0c8() = 0;
    virtual void unk0d0() = 0;
    virtual void unk0d8() = 0;
    virtual void unk0e0() = 0;
    virtual void unk0e8() = 0;
    virtual void unk0f0() = 0;
    virtual void unk0f8() = 0;
    virtual void unk100() = 0;
    virtual void unk108() = 0;
    virtual void unk110() = 0;
    virtual void unk118() = 0;
    virtual void unk120() = 0;
    virtual void unk128() = 0;
    virtual void unk130() = 0;
    virtual void unk138() = 0;
    virtual void unk140() = 0;
    virtual void unk148() = 0;
    virtual void unk150() = 0;
    virtual void unk158() = 0;
    virtual void unk160() = 0;
    virtual void unk168() = 0;
    virtual void unk170() = 0;
    virtual void unk178() = 0;
    virtual void unk180() = 0;
    virtual void unk188() = 0;
    virtual void unk190() = 0;
    virtual void unk198() = 0;
    virtual void unk1a0() = 0;
    virtual void unk1a8() = 0;
    virtual void unk1b0() = 0;
    virtual void unk1b8() = 0;
    virtual void unk1c0() = 0;
    virtual void unk1c8() = 0;
    virtual void unk1d0() = 0;
    virtual void unk1d8() = 0;
    virtual void unk1e0() = 0;
    virtual void unk1e8() = 0;
    virtual void unk1f0() = 0;
    virtual void unk1f8() = 0;
    virtual void unk200() = 0;
    virtual void unk208() = 0;
    virtual void unk210() = 0;
    virtual void unk218() = 0;
    virtual void unk220() = 0;
    virtual void unk228() = 0;
    virtual void unk230() = 0;
    virtual void unk238() = 0;
    virtual void unk240() = 0;
    virtual void unk248() = 0;
    virtual void unk250() = 0;
    virtual void unk258() = 0;
    virtual void unk260() = 0;
    virtual void unk268() = 0;
    virtual void unk270() = 0;
    virtual void unk278() = 0;
    virtual void unk280() = 0;
    virtual void unk288() = 0;
    virtual void unk290() = 0;
    virtual void unk298() = 0;
    virtual void unk2a0() = 0;
    virtual void unk2a8() = 0;
    virtual void unk2b0() = 0;
    virtual void unk2b8(uint32_t arg2, uint32_t arg3) = 0;
};

struct Preprocessor
{
    uint64_t unk00;
    uint64_t unk08;
    void* context;
    CompilerParseAcceptor* callback;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_initBoolUint(Message* message, uint32_t kind, void* context, uint32_t arg2, uint32_t arg3);
extern "C" int hkbInternal_hks_Preprocessor_onIncomingAction(Preprocessor* owner, Message message);

void hkbInternal_hks_Preprocessor_onFunctionBodystatStart(Preprocessor* owner, int arg1, uint32_t arg2)
{
    Message t;
    t.unk10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_initBoolUint(&t, 0x56, owner->context, arg1, arg2);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(owner, t))
        owner->callback->unk2b8(arg1, arg2);
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onFunctionBodystatStart

// @f4 0x141a59330  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onFunctionCall {
struct Action {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x3a, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onFunctionCall

// @f4 0x141a593a0  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onFunctionEnd {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class InternString;
        class CompilerStateInterface;

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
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
            virtual void onFunctionEnd(unsigned int arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONFUNCTIONEND = 0x2f
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void initUint(ActionType type, CompilerStateInterface* stateInterface, unsigned int value);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onFunctionEnd(unsigned int arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a593a0
        void Preprocessor::onFunctionEnd(unsigned int arg1)
        {
            Action t;
            t.initUint(ACTION_ONFUNCTIONEND, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onFunctionEnd(arg1);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onFunctionEnd

// @f4 0x141a59420  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onFunctionFirstName {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class InternString;
        class CompilerStateInterface;

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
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
            virtual void onFunctionFirstName(InternString* arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONFUNCTIONFIRSTNAME = 0x30
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void initString(ActionType type, CompilerStateInterface* stateInterface, InternString* str);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onFunctionFirstName(InternString* arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a59420
        void Preprocessor::onFunctionFirstName(InternString* arg1)
        {
            Action t;
            t.initString(ACTION_ONFUNCTIONFIRSTNAME, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onFunctionFirstName(arg1);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onFunctionFirstName

// @f4 0x141a594b0  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onFunctionNameField {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class InternString;
        class CompilerStateInterface;

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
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
            virtual void onFunctionNameField(InternString* arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONFUNCTIONNAMEFIELD = 0x31
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void initString(ActionType type, CompilerStateInterface* stateInterface, InternString* str);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onFunctionNameField(InternString* arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a594b0
        void Preprocessor::onFunctionNameField(InternString* arg1)
        {
            Action t;
            t.initString(ACTION_ONFUNCTIONNAMEFIELD, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onFunctionNameField(arg1);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onFunctionNameField

// @f4 0x141a59540  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onFunctionNameParsed {
struct Action {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void v_pad_64() {}
    virtual void v_pad_65() {}
    virtual void v_pad_66() {}
    virtual void v_pad_67() {}
    virtual void v_pad_68() {}
    virtual void v_pad_69() {}
    virtual void v_pad_70() {}
    virtual void v_pad_71() {}
    virtual void v_pad_72() {}
    virtual void v_pad_73() {}
    virtual void v_pad_74() {}
    virtual void v_pad_75() {}
    virtual void v_pad_76() {}
    virtual void v_pad_77() {}
    virtual void v_pad_78() {}
    virtual void v_pad_79() {}
    virtual void v_pad_80() {}
    virtual void v_pad_81() {}
    virtual void v_pad_82() {}
    virtual void v_pad_83() {}
    virtual void v_pad_84() {}
    virtual void v_pad_85() {}
    virtual void v_pad_86() {}
    virtual void v_pad_87() {}
    virtual void v_pad_88() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x58, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onFunctionNameParsed

// @f4 0x141a595b0  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onFunctionNeedsSelf {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class InternString;
        class CompilerStateInterface;

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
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
            virtual void onFunctionNeedsSelf(InternString* arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONFUNCTIONNEEDSSELF = 0x32
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void initString(ActionType type, CompilerStateInterface* stateInterface, InternString* str);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onFunctionNeedsSelf(InternString* arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a595b0
        void Preprocessor::onFunctionNeedsSelf(InternString* arg1)
        {
            Action t;
            t.initString(ACTION_ONFUNCTIONNEEDSSELF, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onFunctionNeedsSelf(arg1);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onFunctionNeedsSelf

// @f4 0x141a59640  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onFunctionParam {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class InternString;
        class CompilerStateInterface;

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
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
            virtual void onFunctionParam(InternString* arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONFUNCTIONPARAM = 0x35
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void initString(ActionType type, CompilerStateInterface* stateInterface, InternString* str);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onFunctionParam(InternString* arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a59640
        void Preprocessor::onFunctionParam(InternString* arg1)
        {
            Action t;
            t.initString(ACTION_ONFUNCTIONPARAM, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onFunctionParam(arg1);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onFunctionParam

// @f4 0x141a596d0  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:408
namespace ns_hkbInternal_hks_Preprocessor_onFunctionParamTyped {
// src: PC_PDB_2019 0x141a596d0
namespace hkbInternal { namespace hks {

class InternString;
class CompilerStateInterface;

class CompilerParseAcceptor
{
public:
    virtual ~CompilerParseAcceptor();
};

struct AcceptorSlots
{
    struct VTable
    {
        void* slots[137];
        void (*Callback)(AcceptorSlots* self, InternString* arg1, InternString* arg2); // +0x448
    };
    VTable* vtbl;
};

class Preprocessor : public CompilerParseAcceptor
{
public:
    enum ActionType { ACTION_onFunctionParamTyped = 0x8f };
    struct Action
    {
        void* m_data0;
        void* m_data8;
        int m_token;
        int m_pad14;
        void* m_data18;
        void* m_data20;
        void* m_data28;
        void initStringString(ActionType type, CompilerStateInterface* state, InternString* s1, InternString* s2);
    };

    virtual void onFunctionParamTyped(InternString* arg1, InternString* arg2);

    void* m_pad08;
    CompilerStateInterface* m_state;        // +0x10
    AcceptorSlots* m_acceptor;        // +0x18
protected:
    int onIncomingAction(Action a);
};

void Preprocessor::onFunctionParamTyped(InternString* arg1, InternString* arg2)
{
    Action t;
    t.m_token = 0x400024;
    t.initStringString(ACTION_onFunctionParamTyped, m_state, arg1, arg2);
    if (onIncomingAction(t))
        m_acceptor->vtbl->Callback(m_acceptor, arg1, arg2);
}

} }
}   // namespace ns_hkbInternal_hks_Preprocessor_onFunctionParamTyped

// @f4 0x141a59770  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onFunctionParamVararg {
struct Action {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x36, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onFunctionParamVararg

// @f4 0x141a597e0  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onFunctionStart {
struct Action {
    uint8_t unk00[0x10];
    uint32_t m_token_m_id;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.m_token_m_id = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x2e, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onFunctionStart

// @f4 0x141a59850  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onIfBranch {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class InternString;
        class CompilerStateInterface;

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
        virtual void Slot001();
        virtual void Slot002();
        virtual void Slot003();
        virtual void Slot004();
            virtual void onIfBranch();
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONIFBRANCH = 0x4
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void init(ActionType type, CompilerStateInterface* stateInterface);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onIfBranch();

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a59850
        void Preprocessor::onIfBranch()
        {
            Action t;
            t.init(ACTION_ONIFBRANCH, m_stateInterface);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onIfBranch();
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onIfBranch

// @f4 0x141a598c0  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onIfEnd {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class InternString;
        class CompilerStateInterface;

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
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
            virtual void onIfEnd();
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONIFEND = 0xb
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void init(ActionType type, CompilerStateInterface* stateInterface);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onIfEnd();

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a598c0
        void Preprocessor::onIfEnd()
        {
            Action t;
            t.init(ACTION_ONIFEND, m_stateInterface);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onIfEnd();
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onIfEnd

// @f4 0x141a59930  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onIfStart {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class InternString;
        class CompilerStateInterface;

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
        virtual void Slot001();
        virtual void Slot002();
        virtual void Slot003();
        virtual void Slot004();
        virtual void Slot005();
        virtual void Slot006();
        virtual void Slot007();
            virtual void onIfStart();
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONIFSTART = 0x7
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void init(ActionType type, CompilerStateInterface* stateInterface);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onIfStart();

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a59930
        void Preprocessor::onIfStart()
        {
            Action t;
            t.init(ACTION_ONIFSTART, m_stateInterface);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onIfStart();
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onIfStart

// @f4 0x141a599a0  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onIfThenEnd {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class InternString;
        class CompilerStateInterface;

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
        virtual void Slot001();
        virtual void Slot002();
        virtual void Slot003();
        virtual void Slot004();
        virtual void Slot005();
        virtual void Slot006();
            virtual void onIfThenEnd();
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONIFTHENEND = 0x6
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void init(ActionType type, CompilerStateInterface* stateInterface);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onIfThenEnd();

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a599a0
        void Preprocessor::onIfThenEnd()
        {
            Action t;
            t.init(ACTION_ONIFTHENEND, m_stateInterface);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onIfThenEnd();
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onIfThenEnd

// @f4 0x141a59a10  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onIfThenStart {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class InternString;
        class CompilerStateInterface;

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
        virtual void Slot001();
        virtual void Slot002();
        virtual void Slot003();
        virtual void Slot004();
        virtual void Slot005();
            virtual void onIfThenStart();
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONIFTHENSTART = 0x5
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void init(ActionType type, CompilerStateInterface* stateInterface);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onIfThenStart();

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a59a10
        void Preprocessor::onIfThenStart()
        {
            Action t;
            t.init(ACTION_ONIFTHENSTART, m_stateInterface);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onIfThenStart();
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onIfThenStart

// @f4 0x141a59a80  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onIndexEnd {
struct Action {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void v_pad_64() {}
    virtual void v_pad_65() {}
    virtual void v_pad_66() {}
    virtual void v_pad_67() {}
    virtual void v_pad_68() {}
    virtual void v_pad_69() {}
    virtual void v_pad_70() {}
    virtual void v_pad_71() {}
    virtual void v_pad_72() {}
    virtual void v_pad_73() {}
    virtual void v_pad_74() {}
    virtual void v_pad_75() {}
    virtual void v_pad_76() {}
    virtual void v_pad_77() {}
    virtual void v_pad_78() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x4e, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onIndexEnd

// @f4 0x141a59af0  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onIndexStart {
struct Action {
    uint8_t unk00[0x10];
    uint32_t m_token_m_id;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void v_pad_64() {}
    virtual void v_pad_65() {}
    virtual void v_pad_66() {}
    virtual void v_pad_67() {}
    virtual void v_pad_68() {}
    virtual void v_pad_69() {}
    virtual void v_pad_70() {}
    virtual void v_pad_71() {}
    virtual void v_pad_72() {}
    virtual void v_pad_73() {}
    virtual void v_pad_74() {}
    virtual void v_pad_75() {}
    virtual void v_pad_76() {}
    virtual void v_pad_77() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.m_token_m_id = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x4d, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onIndexStart

// @f4 0x141a59b60  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onInfixOperatorEnd {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class InternString;
        class CompilerStateInterface;

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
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
            virtual void onInfixOperatorEnd(unsigned int arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONINFIXOPERATOREND = 0x72
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void initBinOpr(ActionType type, CompilerStateInterface* stateInterface, unsigned int value);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onInfixOperatorEnd(unsigned int arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a59b60
        void Preprocessor::onInfixOperatorEnd(unsigned int arg1)
        {
            Action t;
            t.initBinOpr(ACTION_ONINFIXOPERATOREND, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onInfixOperatorEnd(arg1);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onInfixOperatorEnd

// @f4 0x141a59be0  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onInfixOperatorStart {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class InternString;
        class CompilerStateInterface;

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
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
            virtual void onInfixOperatorStart(unsigned int arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONINFIXOPERATORSTART = 0x71
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void initBinOpr(ActionType type, CompilerStateInterface* stateInterface, unsigned int value);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onInfixOperatorStart(unsigned int arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a59be0
        void Preprocessor::onInfixOperatorStart(unsigned int arg1)
        {
            Action t;
            t.initBinOpr(ACTION_ONINFIXOPERATORSTART, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onInfixOperatorStart(arg1);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onInfixOperatorStart

// @f4 0x141a59c60  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onLeaveBlock {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class InternString;
        class CompilerStateInterface;

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
        virtual void Slot001();
        virtual void Slot002();
        virtual void Slot003();
            virtual void onLeaveBlock();
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONLEAVEBLOCK = 0x3
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void init(ActionType type, CompilerStateInterface* stateInterface);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onLeaveBlock();

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a59c60
        void Preprocessor::onLeaveBlock()
        {
            Action t;
            t.init(ACTION_ONLEAVEBLOCK, m_stateInterface);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onLeaveBlock();
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onLeaveBlock

// @f4 0x141a59cd0  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onLocalDefAssignmentEnd {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class InternString;
        class CompilerStateInterface;

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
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
            virtual void onLocalDefAssignmentEnd(unsigned int arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONLOCALDEFASSIGNMENTEND = 0x42
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void initUint(ActionType type, CompilerStateInterface* stateInterface, unsigned int value);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onLocalDefAssignmentEnd(unsigned int arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a59cd0
        void Preprocessor::onLocalDefAssignmentEnd(unsigned int arg1)
        {
            Action t;
            t.initUint(ACTION_ONLOCALDEFASSIGNMENTEND, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onLocalDefAssignmentEnd(arg1);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onLocalDefAssignmentEnd

// @f4 0x141a59d50  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onLocalDefAssignmentStart {
struct Action {
    uint8_t unk00[0x10];
    uint32_t m_token_m_id;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void v_pad_64() {}
    virtual void v_pad_65() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.m_token_m_id = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x41, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onLocalDefAssignmentStart

// @f4 0x141a59dc0  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onLocalDefEnd {
struct Action {
    uint8_t unk00[0x10];
    uint32_t m_token_m_id;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.m_token_m_id = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x3f, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onLocalDefEnd

// @f4 0x141a59e30  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onLocalDefNoAssignment {
struct Action {
    uint8_t unk00[0x10];
    uint32_t m_token_m_id;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void v_pad_64() {}
    virtual void v_pad_65() {}
    virtual void v_pad_66() {}
    virtual void v_pad_67() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.m_token_m_id = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x43, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onLocalDefNoAssignment

// @f4 0x141a59ea0  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onLocalDefStart {
struct Action {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x3e, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onLocalDefStart

// @f4 0x141a59f10  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onLocalDefined {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class InternString;
        class CompilerStateInterface;

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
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
            virtual void onLocalDefined(InternString* arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONLOCALDEFINED = 0x40
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void initString(ActionType type, CompilerStateInterface* stateInterface, InternString* str);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onLocalDefined(InternString* arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a59f10
        void Preprocessor::onLocalDefined(InternString* arg1)
        {
            Action t;
            t.initString(ACTION_ONLOCALDEFINED, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onLocalDefined(arg1);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onLocalDefined

// @f4 0x141a59fa0  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:408
namespace ns_hkbInternal_hks_Preprocessor_onLocalDefinedTyped {
// src: PC_PDB_2019 0x141a59fa0
namespace hkbInternal { namespace hks {

class InternString;
class CompilerStateInterface;

class CompilerParseAcceptor
{
public:
    virtual ~CompilerParseAcceptor();
};

struct AcceptorSlots
{
    struct VTable
    {
        void* slots[138];
        void (*Callback)(AcceptorSlots* self, InternString* arg1, InternString* arg2); // +0x450
    };
    VTable* vtbl;
};

class Preprocessor : public CompilerParseAcceptor
{
public:
    enum ActionType { ACTION_onLocalDefinedTyped = 0x90 };
    struct Action
    {
        void* m_data0;
        void* m_data8;
        int m_token;
        int m_pad14;
        void* m_data18;
        void* m_data20;
        void* m_data28;
        void initStringString(ActionType type, CompilerStateInterface* state, InternString* s1, InternString* s2);
    };

    virtual void onLocalDefinedTyped(InternString* arg1, InternString* arg2);

    void* m_pad08;
    CompilerStateInterface* m_state;        // +0x10
    AcceptorSlots* m_acceptor;        // +0x18
protected:
    int onIncomingAction(Action a);
};

void Preprocessor::onLocalDefinedTyped(InternString* arg1, InternString* arg2)
{
    Action t;
    t.m_token = 0x400024;
    t.initStringString(ACTION_onLocalDefinedTyped, m_state, arg1, arg2);
    if (onIncomingAction(t))
        m_acceptor->vtbl->Callback(m_acceptor, arg1, arg2);
}

} }
}   // namespace ns_hkbInternal_hks_Preprocessor_onLocalDefinedTyped

// @f4 0x141a5a040  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onLocalFunctionEnd {
struct Action {
    uint8_t unk00[0x10];
    uint32_t m_token_m_id;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.m_token_m_id = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x3d, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onLocalFunctionEnd

// @f4 0x141a5a0b0  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onLocalFunctionName {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class InternString;
        class CompilerStateInterface;

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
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
            virtual void onLocalFunctionName(InternString* arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONLOCALFUNCTIONNAME = 0x3c
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void initString(ActionType type, CompilerStateInterface* stateInterface, InternString* str);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onLocalFunctionName(InternString* arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a5a0b0
        void Preprocessor::onLocalFunctionName(InternString* arg1)
        {
            Action t;
            t.initString(ACTION_ONLOCALFUNCTIONNAME, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onLocalFunctionName(arg1);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onLocalFunctionName

// @f4 0x141a5a140  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onLocalFunctionStart {
struct Action {
    uint8_t unk00[0x10];
    uint32_t m_token_m_id;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.m_token_m_id = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x3b, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onLocalFunctionStart

// @f4 0x141a5a1b0  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:408
namespace ns_hkbInternal_hks_Preprocessor_onMkStructEnd {
struct Action {
    uint8_t unk00[0x10];
    uint32_t m_token_m_id;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void v_pad_64() {}
    virtual void v_pad_65() {}
    virtual void v_pad_66() {}
    virtual void v_pad_67() {}
    virtual void v_pad_68() {}
    virtual void v_pad_69() {}
    virtual void v_pad_70() {}
    virtual void v_pad_71() {}
    virtual void v_pad_72() {}
    virtual void v_pad_73() {}
    virtual void v_pad_74() {}
    virtual void v_pad_75() {}
    virtual void v_pad_76() {}
    virtual void v_pad_77() {}
    virtual void v_pad_78() {}
    virtual void v_pad_79() {}
    virtual void v_pad_80() {}
    virtual void v_pad_81() {}
    virtual void v_pad_82() {}
    virtual void v_pad_83() {}
    virtual void v_pad_84() {}
    virtual void v_pad_85() {}
    virtual void v_pad_86() {}
    virtual void v_pad_87() {}
    virtual void v_pad_88() {}
    virtual void v_pad_89() {}
    virtual void v_pad_90() {}
    virtual void v_pad_91() {}
    virtual void v_pad_92() {}
    virtual void v_pad_93() {}
    virtual void v_pad_94() {}
    virtual void v_pad_95() {}
    virtual void v_pad_96() {}
    virtual void v_pad_97() {}
    virtual void v_pad_98() {}
    virtual void v_pad_99() {}
    virtual void v_pad_100() {}
    virtual void v_pad_101() {}
    virtual void v_pad_102() {}
    virtual void v_pad_103() {}
    virtual void v_pad_104() {}
    virtual void v_pad_105() {}
    virtual void v_pad_106() {}
    virtual void v_pad_107() {}
    virtual void v_pad_108() {}
    virtual void v_pad_109() {}
    virtual void v_pad_110() {}
    virtual void v_pad_111() {}
    virtual void v_pad_112() {}
    virtual void v_pad_113() {}
    virtual void v_pad_114() {}
    virtual void v_pad_115() {}
    virtual void v_pad_116() {}
    virtual void v_pad_117() {}
    virtual void v_pad_118() {}
    virtual void v_pad_119() {}
    virtual void v_pad_120() {}
    virtual void v_pad_121() {}
    virtual void v_pad_122() {}
    virtual void v_pad_123() {}
    virtual void v_pad_124() {}
    virtual void v_pad_125() {}
    virtual void v_pad_126() {}
    virtual void v_pad_127() {}
    virtual void v_pad_128() {}
    virtual void v_pad_129() {}
    virtual void v_pad_130() {}
    virtual void v_pad_131() {}
    virtual void v_pad_132() {}
    virtual void v_pad_133() {}
    virtual void v_pad_134() {}
    virtual void v_pad_135() {}
    virtual void v_pad_136() {}
    virtual void v_pad_137() {}
    virtual void v_pad_138() {}
    virtual void v_pad_139() {}
    virtual void v_pad_140() {}
    virtual void v_pad_141() {}
    virtual void v_pad_142() {}
    virtual void v_pad_143() {}
    virtual void v_pad_144() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.m_token_m_id = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x8c, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onMkStructEnd

// @f4 0x141a5a220  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:408
namespace ns_hkbInternal_hks_Preprocessor_onMkStructStart {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class InternString;
        class CompilerStateInterface;

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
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
            virtual void onMkStructStart(InternString* arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONMKSTRUCTSTART = 0x8b
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void initString(ActionType type, CompilerStateInterface* stateInterface, InternString* str);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onMkStructStart(InternString* arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a5a220
        void Preprocessor::onMkStructStart(InternString* arg1)
        {
            Action t;
            t.initString(ACTION_ONMKSTRUCTSTART, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onMkStructStart(arg1);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onMkStructStart

// @f4 0x141a5a2b0  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onParseEnd {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class InternString;
        class CompilerStateInterface;

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
        virtual void Slot001();
            virtual void onParseEnd();
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONPARSEEND = 0x1
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void init(ActionType type, CompilerStateInterface* stateInterface);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onParseEnd();

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a5a2b0
        void Preprocessor::onParseEnd()
        {
            Action t;
            t.init(ACTION_ONPARSEEND, m_stateInterface);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onParseEnd();
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onParseEnd

// @f4 0x141a5a320  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onParseStart {
namespace hkbInternal { namespace hks {
class CompilerStateInterface;
class CompilerParseAcceptor {
public:
    virtual ~CompilerParseAcceptor();
    virtual void onParseStart();
};
class Preprocessor : public CompilerParseAcceptor {
public:
    enum ActionType { ACTION_PARSE_START = 0 };
    struct Action {
        Action() : m_flags(0x400024) {}
        void init(ActionType type, CompilerStateInterface* state);
        uint64_t m_a, m_b;
        uint32_t m_flags;   // 10
        uint32_t m_pad14;
        uint64_t m_c, m_d, m_e;
    };
    virtual void onParseStart();
protected:
    int onIncomingAction(Action action);
public:
    uint64_t m_unk08;
    CompilerStateInterface* m_compilerState;   // 10
    CompilerParseAcceptor* m_next;             // 18
};
}}

// src: PC_PDB_2019 0x141a5a320
void hkbInternal::hks::Preprocessor::onParseStart() {
    Action t;
    t.init(ACTION_PARSE_START, m_compilerState);
    if (onIncomingAction(t))
        m_next->onParseStart();
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onParseStart

// @f4 0x141a5a390  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onPrefixIdent {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class InternString;
        class CompilerStateInterface;

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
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
            virtual void onPrefixIdent(InternString* arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONPREFIXIDENT = 0x4a
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void initString(ActionType type, CompilerStateInterface* stateInterface, InternString* str);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onPrefixIdent(InternString* arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a5a390
        void Preprocessor::onPrefixIdent(InternString* arg1)
        {
            Action t;
            t.initString(ACTION_ONPREFIXIDENT, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onPrefixIdent(arg1);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onPrefixIdent

// @f4 0x141a5a420  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onPrefixSubExpressionEnd {
struct Action {
    uint8_t unk00[0x10];
    uint32_t m_token_m_id;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void v_pad_64() {}
    virtual void v_pad_65() {}
    virtual void v_pad_66() {}
    virtual void v_pad_67() {}
    virtual void v_pad_68() {}
    virtual void v_pad_69() {}
    virtual void v_pad_70() {}
    virtual void v_pad_71() {}
    virtual void v_pad_72() {}
    virtual void v_pad_73() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.m_token_m_id = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x49, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onPrefixSubExpressionEnd

// @f4 0x141a5a490  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onPrefixSubExpressionStart {
namespace hkbInternal {

struct lua_State;

namespace hks {

class CompilerStateInterface;

class CompilerParseAcceptor {
public:
    virtual ~CompilerParseAcceptor();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void onPrefixSubExpressionStart();
};

class Preprocessor : public CompilerParseAcceptor {
public:
    enum ActionType {
    };

    struct Action {
        Action() : m_flags(0x400024) {}
        void init(ActionType type, CompilerStateInterface* stateInterface);

        void* unk00;      // +0x00
        void* unk08;      // +0x08
        uint32_t m_flags; // +0x10
        uint32_t unk14;   // +0x14
        void* unk18;      // +0x18
        void* unk20;      // +0x20
        void* unk28;      // +0x28
    };

    virtual void onPrefixSubExpressionStart();

protected:
    int onIncomingAction(Action action);

public:
    lua_State* m_state;                        // +0x08
    CompilerStateInterface* m_stateInterface;  // +0x10
    CompilerParseAcceptor* m_nextAcceptor;     // +0x18
};

// Queues a prefix sub-expression start action and forwards the event when it is accepted.
void Preprocessor::onPrefixSubExpressionStart() // src: PC_PDB_2019 0x141a5a490
{
    Action t;
    t.init(static_cast<ActionType>(0x48), m_stateInterface);
    if (onIncomingAction(t)) {
        m_nextAcceptor->onPrefixSubExpressionStart();
    }
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_Preprocessor_onPrefixSubExpressionStart

// @f4 0x141a5a500  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onPrimaryExpressionEnd {
struct Action {
    uint8_t unk00[0x10];
    uint32_t m_token_m_id;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void v_pad_64() {}
    virtual void v_pad_65() {}
    virtual void v_pad_66() {}
    virtual void v_pad_67() {}
    virtual void v_pad_68() {}
    virtual void v_pad_69() {}
    virtual void v_pad_70() {}
    virtual void v_pad_71() {}
    virtual void v_pad_72() {}
    virtual void v_pad_73() {}
    virtual void v_pad_74() {}
    virtual void v_pad_75() {}
    virtual void v_pad_76() {}
    virtual void v_pad_77() {}
    virtual void v_pad_78() {}
    virtual void v_pad_79() {}
    virtual void v_pad_80() {}
    virtual void v_pad_81() {}
    virtual void v_pad_82() {}
    virtual void v_pad_83() {}
    virtual void v_pad_84() {}
    virtual void v_pad_85() {}
    virtual void v_pad_86() {}
    virtual void v_pad_87() {}
    virtual void v_pad_88() {}
    virtual void v_pad_89() {}
    virtual void v_pad_90() {}
    virtual void v_pad_91() {}
    virtual void v_pad_92() {}
    virtual void v_pad_93() {}
    virtual void v_pad_94() {}
    virtual void v_pad_95() {}
    virtual void v_pad_96() {}
    virtual void v_pad_97() {}
    virtual void v_pad_98() {}
    virtual void v_pad_99() {}
    virtual void v_pad_100() {}
    virtual void v_pad_101() {}
    virtual void v_pad_102() {}
    virtual void v_pad_103() {}
    virtual void v_pad_104() {}
    virtual void v_pad_105() {}
    virtual void v_pad_106() {}
    virtual void v_pad_107() {}
    virtual void v_pad_108() {}
    virtual void v_pad_109() {}
    virtual void v_pad_110() {}
    virtual void v_pad_111() {}
    virtual void v_pad_112() {}
    virtual void v_pad_113() {}
    virtual void v_pad_114() {}
    virtual void v_pad_115() {}
    virtual void v_pad_116() {}
    virtual void v_pad_117() {}
    virtual void v_pad_118() {}
    virtual void v_pad_119() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.m_token_m_id = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x77, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onPrimaryExpressionEnd

// @f4 0x141a5a570  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onPrimaryExpressionStart {
struct Action {
    uint8_t unk00[0x10];
    uint32_t m_token_m_id;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void v_pad_64() {}
    virtual void v_pad_65() {}
    virtual void v_pad_66() {}
    virtual void v_pad_67() {}
    virtual void v_pad_68() {}
    virtual void v_pad_69() {}
    virtual void v_pad_70() {}
    virtual void v_pad_71() {}
    virtual void v_pad_72() {}
    virtual void v_pad_73() {}
    virtual void v_pad_74() {}
    virtual void v_pad_75() {}
    virtual void v_pad_76() {}
    virtual void v_pad_77() {}
    virtual void v_pad_78() {}
    virtual void v_pad_79() {}
    virtual void v_pad_80() {}
    virtual void v_pad_81() {}
    virtual void v_pad_82() {}
    virtual void v_pad_83() {}
    virtual void v_pad_84() {}
    virtual void v_pad_85() {}
    virtual void v_pad_86() {}
    virtual void v_pad_87() {}
    virtual void v_pad_88() {}
    virtual void v_pad_89() {}
    virtual void v_pad_90() {}
    virtual void v_pad_91() {}
    virtual void v_pad_92() {}
    virtual void v_pad_93() {}
    virtual void v_pad_94() {}
    virtual void v_pad_95() {}
    virtual void v_pad_96() {}
    virtual void v_pad_97() {}
    virtual void v_pad_98() {}
    virtual void v_pad_99() {}
    virtual void v_pad_100() {}
    virtual void v_pad_101() {}
    virtual void v_pad_102() {}
    virtual void v_pad_103() {}
    virtual void v_pad_104() {}
    virtual void v_pad_105() {}
    virtual void v_pad_106() {}
    virtual void v_pad_107() {}
    virtual void v_pad_108() {}
    virtual void v_pad_109() {}
    virtual void v_pad_110() {}
    virtual void v_pad_111() {}
    virtual void v_pad_112() {}
    virtual void v_pad_113() {}
    virtual void v_pad_114() {}
    virtual void v_pad_115() {}
    virtual void v_pad_116() {}
    virtual void v_pad_117() {}
    virtual void v_pad_118() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.m_token_m_id = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x76, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onPrimaryExpressionStart

// @f4 0x141a5a5e0  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onRecordFieldAssignment {
struct Action {
    uint8_t unk00[0x10];
    uint32_t m_token_m_id;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void v_pad_64() {}
    virtual void v_pad_65() {}
    virtual void v_pad_66() {}
    virtual void v_pad_67() {}
    virtual void v_pad_68() {}
    virtual void v_pad_69() {}
    virtual void v_pad_70() {}
    virtual void v_pad_71() {}
    virtual void v_pad_72() {}
    virtual void v_pad_73() {}
    virtual void v_pad_74() {}
    virtual void v_pad_75() {}
    virtual void v_pad_76() {}
    virtual void v_pad_77() {}
    virtual void v_pad_78() {}
    virtual void v_pad_79() {}
    virtual void v_pad_80() {}
    virtual void v_pad_81() {}
    virtual void v_pad_82() {}
    virtual void v_pad_83() {}
    virtual void v_pad_84() {}
    virtual void v_pad_85() {}
    virtual void v_pad_86() {}
    virtual void v_pad_87() {}
    virtual void v_pad_88() {}
    virtual void v_pad_89() {}
    virtual void v_pad_90() {}
    virtual void v_pad_91() {}
    virtual void v_pad_92() {}
    virtual void v_pad_93() {}
    virtual void v_pad_94() {}
    virtual void v_pad_95() {}
    virtual void v_pad_96() {}
    virtual void v_pad_97() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.m_token_m_id = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x61, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onRecordFieldAssignment

// @f4 0x141a5a650  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onRecordFieldEnd {
struct Action {
    uint8_t unk00[0x10];
    uint32_t m_token_m_id;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void v_pad_64() {}
    virtual void v_pad_65() {}
    virtual void v_pad_66() {}
    virtual void v_pad_67() {}
    virtual void v_pad_68() {}
    virtual void v_pad_69() {}
    virtual void v_pad_70() {}
    virtual void v_pad_71() {}
    virtual void v_pad_72() {}
    virtual void v_pad_73() {}
    virtual void v_pad_74() {}
    virtual void v_pad_75() {}
    virtual void v_pad_76() {}
    virtual void v_pad_77() {}
    virtual void v_pad_78() {}
    virtual void v_pad_79() {}
    virtual void v_pad_80() {}
    virtual void v_pad_81() {}
    virtual void v_pad_82() {}
    virtual void v_pad_83() {}
    virtual void v_pad_84() {}
    virtual void v_pad_85() {}
    virtual void v_pad_86() {}
    virtual void v_pad_87() {}
    virtual void v_pad_88() {}
    virtual void v_pad_89() {}
    virtual void v_pad_90() {}
    virtual void v_pad_91() {}
    virtual void v_pad_92() {}
    virtual void v_pad_93() {}
    virtual void v_pad_94() {}
    virtual void v_pad_95() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.m_token_m_id = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x5f, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onRecordFieldEnd

// @f4 0x141a5a6c0  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onRecordFieldIdent {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class InternString;
        class CompilerStateInterface;

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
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
            virtual void onRecordFieldIdent(InternString* arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONRECORDFIELDIDENT = 0x60
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void initString(ActionType type, CompilerStateInterface* stateInterface, InternString* str);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onRecordFieldIdent(InternString* arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a5a6c0
        void Preprocessor::onRecordFieldIdent(InternString* arg1)
        {
            Action t;
            t.initString(ACTION_ONRECORDFIELDIDENT, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onRecordFieldIdent(arg1);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onRecordFieldIdent

// @f4 0x141a5a750  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onRecordFieldStart {
struct Action {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void v_pad_64() {}
    virtual void v_pad_65() {}
    virtual void v_pad_66() {}
    virtual void v_pad_67() {}
    virtual void v_pad_68() {}
    virtual void v_pad_69() {}
    virtual void v_pad_70() {}
    virtual void v_pad_71() {}
    virtual void v_pad_72() {}
    virtual void v_pad_73() {}
    virtual void v_pad_74() {}
    virtual void v_pad_75() {}
    virtual void v_pad_76() {}
    virtual void v_pad_77() {}
    virtual void v_pad_78() {}
    virtual void v_pad_79() {}
    virtual void v_pad_80() {}
    virtual void v_pad_81() {}
    virtual void v_pad_82() {}
    virtual void v_pad_83() {}
    virtual void v_pad_84() {}
    virtual void v_pad_85() {}
    virtual void v_pad_86() {}
    virtual void v_pad_87() {}
    virtual void v_pad_88() {}
    virtual void v_pad_89() {}
    virtual void v_pad_90() {}
    virtual void v_pad_91() {}
    virtual void v_pad_92() {}
    virtual void v_pad_93() {}
    virtual void v_pad_94() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x5e, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onRecordFieldStart

// @f4 0x141a5a7c0  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onRepeatBodyEnd {
struct Action {
    uint8_t unk00[0x10];
    uint32_t m_token_m_id;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.m_token_m_id = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x2b, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onRepeatBodyEnd

// @f4 0x141a5a830  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onRepeatBodyStart {
struct Action {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x2a, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onRepeatBodyStart

// @f4 0x141a5a8a0  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onRepeatConditionalEnd {
struct Action {
    uint8_t unk00[0x10];
    uint32_t m_token_m_id;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.m_token_m_id = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x2d, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onRepeatConditionalEnd

// @f4 0x141a5a910  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onRepeatConditionalStart {
struct Action {
    uint8_t unk00[0x10];
    uint32_t m_token_m_id;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.m_token_m_id = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x2c, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onRepeatConditionalStart

// @f4 0x141a5a980  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onRepeatEnd {
struct Action {
    uint8_t unk00[0x10];
    uint32_t m_token_m_id;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.m_token_m_id = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x29, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onRepeatEnd

// @f4 0x141a5a9f0  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onRepeatStart {
struct Action {
    uint8_t unk00[0x10];
    uint32_t m_token_m_id;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.m_token_m_id = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x28, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onRepeatStart

// @f4 0x141a5aa60  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onReturnEmpty {
struct Action {
    uint8_t unk00[0x10];
    uint32_t m_token_m_id;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void v_pad_64() {}
    virtual void v_pad_65() {}
    virtual void v_pad_66() {}
    virtual void v_pad_67() {}
    virtual void v_pad_68() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.m_token_m_id = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x44, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onReturnEmpty

// @f4 0x141a5aad0  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onReturnListEnd {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class InternString;
        class CompilerStateInterface;

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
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
            virtual void onReturnListEnd(unsigned int arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONRETURNLISTEND = 0x46
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void initUint(ActionType type, CompilerStateInterface* stateInterface, unsigned int value);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onReturnListEnd(unsigned int arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a5aad0
        void Preprocessor::onReturnListEnd(unsigned int arg1)
        {
            Action t;
            t.initUint(ACTION_ONRETURNLISTEND, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onReturnListEnd(arg1);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onReturnListEnd

// @f4 0x141a5ab50  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onReturnListStart {
struct Action {
    uint8_t unk00[0x10];
    uint32_t m_token_m_id;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void v_pad_64() {}
    virtual void v_pad_65() {}
    virtual void v_pad_66() {}
    virtual void v_pad_67() {}
    virtual void v_pad_68() {}
    virtual void v_pad_69() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.m_token_m_id = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x45, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onReturnListStart

// @f4 0x141a5abc0  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onSelfCall {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class InternString;
        class CompilerStateInterface;

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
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
            virtual void onSelfCall(InternString* arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONSELFCALL = 0x78
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void initString(ActionType type, CompilerStateInterface* stateInterface, InternString* str);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onSelfCall(InternString* arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a5abc0
        void Preprocessor::onSelfCall(InternString* arg1)
        {
            Action t;
            t.initString(ACTION_ONSELFCALL, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onSelfCall(arg1);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onSelfCall

// @f4 0x141a5ac50  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onSimpleStatementEnd {
struct Action {
    uint8_t unk00[0x10];
    uint32_t m_token_m_id;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void v_pad_64() {}
    virtual void v_pad_65() {}
    virtual void v_pad_66() {}
    virtual void v_pad_67() {}
    virtual void v_pad_68() {}
    virtual void v_pad_69() {}
    virtual void v_pad_70() {}
    virtual void v_pad_71() {}
    virtual void v_pad_72() {}
    virtual void v_pad_73() {}
    virtual void v_pad_74() {}
    virtual void v_pad_75() {}
    virtual void v_pad_76() {}
    virtual void v_pad_77() {}
    virtual void v_pad_78() {}
    virtual void v_pad_79() {}
    virtual void v_pad_80() {}
    virtual void v_pad_81() {}
    virtual void v_pad_82() {}
    virtual void v_pad_83() {}
    virtual void v_pad_84() {}
    virtual void v_pad_85() {}
    virtual void v_pad_86() {}
    virtual void v_pad_87() {}
    virtual void v_pad_88() {}
    virtual void v_pad_89() {}
    virtual void v_pad_90() {}
    virtual void v_pad_91() {}
    virtual void v_pad_92() {}
    virtual void v_pad_93() {}
    virtual void v_pad_94() {}
    virtual void v_pad_95() {}
    virtual void v_pad_96() {}
    virtual void v_pad_97() {}
    virtual void v_pad_98() {}
    virtual void v_pad_99() {}
    virtual void v_pad_100() {}
    virtual void v_pad_101() {}
    virtual void v_pad_102() {}
    virtual void v_pad_103() {}
    virtual void v_pad_104() {}
    virtual void v_pad_105() {}
    virtual void v_pad_106() {}
    virtual void v_pad_107() {}
    virtual void v_pad_108() {}
    virtual void v_pad_109() {}
    virtual void v_pad_110() {}
    virtual void v_pad_111() {}
    virtual void v_pad_112() {}
    virtual void v_pad_113() {}
    virtual void v_pad_114() {}
    virtual void v_pad_115() {}
    virtual void v_pad_116() {}
    virtual void v_pad_117() {}
    virtual void v_pad_118() {}
    virtual void v_pad_119() {}
    virtual void v_pad_120() {}
    virtual void v_pad_121() {}
    virtual void v_pad_122() {}
    virtual void v_pad_123() {}
    virtual void v_pad_124() {}
    virtual void v_pad_125() {}
    virtual void v_pad_126() {}
    virtual void v_pad_127() {}
    virtual void v_pad_128() {}
    virtual void v_pad_129() {}
    virtual void v_pad_130() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.m_token_m_id = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x82, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onSimpleStatementEnd

// @f4 0x141a5acc0  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onSimpleStatementFuncall {
struct Action {
    uint8_t unk00[0x10];
    uint32_t m_token_m_id;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void v_pad_64() {}
    virtual void v_pad_65() {}
    virtual void v_pad_66() {}
    virtual void v_pad_67() {}
    virtual void v_pad_68() {}
    virtual void v_pad_69() {}
    virtual void v_pad_70() {}
    virtual void v_pad_71() {}
    virtual void v_pad_72() {}
    virtual void v_pad_73() {}
    virtual void v_pad_74() {}
    virtual void v_pad_75() {}
    virtual void v_pad_76() {}
    virtual void v_pad_77() {}
    virtual void v_pad_78() {}
    virtual void v_pad_79() {}
    virtual void v_pad_80() {}
    virtual void v_pad_81() {}
    virtual void v_pad_82() {}
    virtual void v_pad_83() {}
    virtual void v_pad_84() {}
    virtual void v_pad_85() {}
    virtual void v_pad_86() {}
    virtual void v_pad_87() {}
    virtual void v_pad_88() {}
    virtual void v_pad_89() {}
    virtual void v_pad_90() {}
    virtual void v_pad_91() {}
    virtual void v_pad_92() {}
    virtual void v_pad_93() {}
    virtual void v_pad_94() {}
    virtual void v_pad_95() {}
    virtual void v_pad_96() {}
    virtual void v_pad_97() {}
    virtual void v_pad_98() {}
    virtual void v_pad_99() {}
    virtual void v_pad_100() {}
    virtual void v_pad_101() {}
    virtual void v_pad_102() {}
    virtual void v_pad_103() {}
    virtual void v_pad_104() {}
    virtual void v_pad_105() {}
    virtual void v_pad_106() {}
    virtual void v_pad_107() {}
    virtual void v_pad_108() {}
    virtual void v_pad_109() {}
    virtual void v_pad_110() {}
    virtual void v_pad_111() {}
    virtual void v_pad_112() {}
    virtual void v_pad_113() {}
    virtual void v_pad_114() {}
    virtual void v_pad_115() {}
    virtual void v_pad_116() {}
    virtual void v_pad_117() {}
    virtual void v_pad_118() {}
    virtual void v_pad_119() {}
    virtual void v_pad_120() {}
    virtual void v_pad_121() {}
    virtual void v_pad_122() {}
    virtual void v_pad_123() {}
    virtual void v_pad_124() {}
    virtual void v_pad_125() {}
    virtual void v_pad_126() {}
    virtual void v_pad_127() {}
    virtual void v_pad_128() {}
    virtual void v_pad_129() {}
    virtual void v_pad_130() {}
    virtual void v_pad_131() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.m_token_m_id = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x83, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onSimpleStatementFuncall

// @f4 0x141a5ad30  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onSimpleStatementStart {
struct Action {
    uint8_t unk00[0x10];
    uint32_t m_token_m_id;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void v_pad_64() {}
    virtual void v_pad_65() {}
    virtual void v_pad_66() {}
    virtual void v_pad_67() {}
    virtual void v_pad_68() {}
    virtual void v_pad_69() {}
    virtual void v_pad_70() {}
    virtual void v_pad_71() {}
    virtual void v_pad_72() {}
    virtual void v_pad_73() {}
    virtual void v_pad_74() {}
    virtual void v_pad_75() {}
    virtual void v_pad_76() {}
    virtual void v_pad_77() {}
    virtual void v_pad_78() {}
    virtual void v_pad_79() {}
    virtual void v_pad_80() {}
    virtual void v_pad_81() {}
    virtual void v_pad_82() {}
    virtual void v_pad_83() {}
    virtual void v_pad_84() {}
    virtual void v_pad_85() {}
    virtual void v_pad_86() {}
    virtual void v_pad_87() {}
    virtual void v_pad_88() {}
    virtual void v_pad_89() {}
    virtual void v_pad_90() {}
    virtual void v_pad_91() {}
    virtual void v_pad_92() {}
    virtual void v_pad_93() {}
    virtual void v_pad_94() {}
    virtual void v_pad_95() {}
    virtual void v_pad_96() {}
    virtual void v_pad_97() {}
    virtual void v_pad_98() {}
    virtual void v_pad_99() {}
    virtual void v_pad_100() {}
    virtual void v_pad_101() {}
    virtual void v_pad_102() {}
    virtual void v_pad_103() {}
    virtual void v_pad_104() {}
    virtual void v_pad_105() {}
    virtual void v_pad_106() {}
    virtual void v_pad_107() {}
    virtual void v_pad_108() {}
    virtual void v_pad_109() {}
    virtual void v_pad_110() {}
    virtual void v_pad_111() {}
    virtual void v_pad_112() {}
    virtual void v_pad_113() {}
    virtual void v_pad_114() {}
    virtual void v_pad_115() {}
    virtual void v_pad_116() {}
    virtual void v_pad_117() {}
    virtual void v_pad_118() {}
    virtual void v_pad_119() {}
    virtual void v_pad_120() {}
    virtual void v_pad_121() {}
    virtual void v_pad_122() {}
    virtual void v_pad_123() {}
    virtual void v_pad_124() {}
    virtual void v_pad_125() {}
    virtual void v_pad_126() {}
    virtual void v_pad_127() {}
    virtual void v_pad_128() {}
    virtual void v_pad_129() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.m_token_m_id = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x81, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onSimpleStatementStart

// @f4 0x141a5ada0  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onSingleExpressionEnd {
struct Action {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void v_pad_64() {}
    virtual void v_pad_65() {}
    virtual void v_pad_66() {}
    virtual void v_pad_67() {}
    virtual void v_pad_68() {}
    virtual void v_pad_69() {}
    virtual void v_pad_70() {}
    virtual void v_pad_71() {}
    virtual void v_pad_72() {}
    virtual void v_pad_73() {}
    virtual void v_pad_74() {}
    virtual void v_pad_75() {}
    virtual void v_pad_76() {}
    virtual void v_pad_77() {}
    virtual void v_pad_78() {}
    virtual void v_pad_79() {}
    virtual void v_pad_80() {}
    virtual void v_pad_81() {}
    virtual void v_pad_82() {}
    virtual void v_pad_83() {}
    virtual void v_pad_84() {}
    virtual void v_pad_85() {}
    virtual void v_pad_86() {}
    virtual void v_pad_87() {}
    virtual void v_pad_88() {}
    virtual void v_pad_89() {}
    virtual void v_pad_90() {}
    virtual void v_pad_91() {}
    virtual void v_pad_92() {}
    virtual void v_pad_93() {}
    virtual void v_pad_94() {}
    virtual void v_pad_95() {}
    virtual void v_pad_96() {}
    virtual void v_pad_97() {}
    virtual void v_pad_98() {}
    virtual void v_pad_99() {}
    virtual void v_pad_100() {}
    virtual void v_pad_101() {}
    virtual void v_pad_102() {}
    virtual void v_pad_103() {}
    virtual void v_pad_104() {}
    virtual void v_pad_105() {}
    virtual void v_pad_106() {}
    virtual void v_pad_107() {}
    virtual void v_pad_108() {}
    virtual void v_pad_109() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x6d, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onSingleExpressionEnd

// @f4 0x141a5ae10  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onSingleExpressionStart {
struct Action {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void v_pad_64() {}
    virtual void v_pad_65() {}
    virtual void v_pad_66() {}
    virtual void v_pad_67() {}
    virtual void v_pad_68() {}
    virtual void v_pad_69() {}
    virtual void v_pad_70() {}
    virtual void v_pad_71() {}
    virtual void v_pad_72() {}
    virtual void v_pad_73() {}
    virtual void v_pad_74() {}
    virtual void v_pad_75() {}
    virtual void v_pad_76() {}
    virtual void v_pad_77() {}
    virtual void v_pad_78() {}
    virtual void v_pad_79() {}
    virtual void v_pad_80() {}
    virtual void v_pad_81() {}
    virtual void v_pad_82() {}
    virtual void v_pad_83() {}
    virtual void v_pad_84() {}
    virtual void v_pad_85() {}
    virtual void v_pad_86() {}
    virtual void v_pad_87() {}
    virtual void v_pad_88() {}
    virtual void v_pad_89() {}
    virtual void v_pad_90() {}
    virtual void v_pad_91() {}
    virtual void v_pad_92() {}
    virtual void v_pad_93() {}
    virtual void v_pad_94() {}
    virtual void v_pad_95() {}
    virtual void v_pad_96() {}
    virtual void v_pad_97() {}
    virtual void v_pad_98() {}
    virtual void v_pad_99() {}
    virtual void v_pad_100() {}
    virtual void v_pad_101() {}
    virtual void v_pad_102() {}
    virtual void v_pad_103() {}
    virtual void v_pad_104() {}
    virtual void v_pad_105() {}
    virtual void v_pad_106() {}
    virtual void v_pad_107() {}
    virtual void v_pad_108() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x6c, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onSingleExpressionStart

// @f4 0x141a5ae80  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onStatementEnd {
struct Action {
    uint8_t unk00[0x10];
    uint32_t m_token_m_id;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void v_pad_64() {}
    virtual void v_pad_65() {}
    virtual void v_pad_66() {}
    virtual void v_pad_67() {}
    virtual void v_pad_68() {}
    virtual void v_pad_69() {}
    virtual void v_pad_70() {}
    virtual void v_pad_71() {}
    virtual void v_pad_72() {}
    virtual void v_pad_73() {}
    virtual void v_pad_74() {}
    virtual void v_pad_75() {}
    virtual void v_pad_76() {}
    virtual void v_pad_77() {}
    virtual void v_pad_78() {}
    virtual void v_pad_79() {}
    virtual void v_pad_80() {}
    virtual void v_pad_81() {}
    virtual void v_pad_82() {}
    virtual void v_pad_83() {}
    virtual void v_pad_84() {}
    virtual void v_pad_85() {}
    virtual void v_pad_86() {}
    virtual void v_pad_87() {}
    virtual void v_pad_88() {}
    virtual void v_pad_89() {}
    virtual void v_pad_90() {}
    virtual void v_pad_91() {}
    virtual void v_pad_92() {}
    virtual void v_pad_93() {}
    virtual void v_pad_94() {}
    virtual void v_pad_95() {}
    virtual void v_pad_96() {}
    virtual void v_pad_97() {}
    virtual void v_pad_98() {}
    virtual void v_pad_99() {}
    virtual void v_pad_100() {}
    virtual void v_pad_101() {}
    virtual void v_pad_102() {}
    virtual void v_pad_103() {}
    virtual void v_pad_104() {}
    virtual void v_pad_105() {}
    virtual void v_pad_106() {}
    virtual void v_pad_107() {}
    virtual void v_pad_108() {}
    virtual void v_pad_109() {}
    virtual void v_pad_110() {}
    virtual void v_pad_111() {}
    virtual void v_pad_112() {}
    virtual void v_pad_113() {}
    virtual void v_pad_114() {}
    virtual void v_pad_115() {}
    virtual void v_pad_116() {}
    virtual void v_pad_117() {}
    virtual void v_pad_118() {}
    virtual void v_pad_119() {}
    virtual void v_pad_120() {}
    virtual void v_pad_121() {}
    virtual void v_pad_122() {}
    virtual void v_pad_123() {}
    virtual void v_pad_124() {}
    virtual void v_pad_125() {}
    virtual void v_pad_126() {}
    virtual void v_pad_127() {}
    virtual void v_pad_128() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.m_token_m_id = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x80, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onStatementEnd

// @f4 0x141a5aef0  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onStatementStart {
struct Action {
    uint8_t unk00[0x10];
    uint32_t m_token_m_id;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void v_pad_64() {}
    virtual void v_pad_65() {}
    virtual void v_pad_66() {}
    virtual void v_pad_67() {}
    virtual void v_pad_68() {}
    virtual void v_pad_69() {}
    virtual void v_pad_70() {}
    virtual void v_pad_71() {}
    virtual void v_pad_72() {}
    virtual void v_pad_73() {}
    virtual void v_pad_74() {}
    virtual void v_pad_75() {}
    virtual void v_pad_76() {}
    virtual void v_pad_77() {}
    virtual void v_pad_78() {}
    virtual void v_pad_79() {}
    virtual void v_pad_80() {}
    virtual void v_pad_81() {}
    virtual void v_pad_82() {}
    virtual void v_pad_83() {}
    virtual void v_pad_84() {}
    virtual void v_pad_85() {}
    virtual void v_pad_86() {}
    virtual void v_pad_87() {}
    virtual void v_pad_88() {}
    virtual void v_pad_89() {}
    virtual void v_pad_90() {}
    virtual void v_pad_91() {}
    virtual void v_pad_92() {}
    virtual void v_pad_93() {}
    virtual void v_pad_94() {}
    virtual void v_pad_95() {}
    virtual void v_pad_96() {}
    virtual void v_pad_97() {}
    virtual void v_pad_98() {}
    virtual void v_pad_99() {}
    virtual void v_pad_100() {}
    virtual void v_pad_101() {}
    virtual void v_pad_102() {}
    virtual void v_pad_103() {}
    virtual void v_pad_104() {}
    virtual void v_pad_105() {}
    virtual void v_pad_106() {}
    virtual void v_pad_107() {}
    virtual void v_pad_108() {}
    virtual void v_pad_109() {}
    virtual void v_pad_110() {}
    virtual void v_pad_111() {}
    virtual void v_pad_112() {}
    virtual void v_pad_113() {}
    virtual void v_pad_114() {}
    virtual void v_pad_115() {}
    virtual void v_pad_116() {}
    virtual void v_pad_117() {}
    virtual void v_pad_118() {}
    virtual void v_pad_119() {}
    virtual void v_pad_120() {}
    virtual void v_pad_121() {}
    virtual void v_pad_122() {}
    virtual void v_pad_123() {}
    virtual void v_pad_124() {}
    virtual void v_pad_125() {}
    virtual void v_pad_126() {}
    virtual void v_pad_127() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.m_token_m_id = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x7f, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onStatementStart

// @f4 0x141a5af60  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onSubexpressionEnd {
struct Action {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void v_pad_64() {}
    virtual void v_pad_65() {}
    virtual void v_pad_66() {}
    virtual void v_pad_67() {}
    virtual void v_pad_68() {}
    virtual void v_pad_69() {}
    virtual void v_pad_70() {}
    virtual void v_pad_71() {}
    virtual void v_pad_72() {}
    virtual void v_pad_73() {}
    virtual void v_pad_74() {}
    virtual void v_pad_75() {}
    virtual void v_pad_76() {}
    virtual void v_pad_77() {}
    virtual void v_pad_78() {}
    virtual void v_pad_79() {}
    virtual void v_pad_80() {}
    virtual void v_pad_81() {}
    virtual void v_pad_82() {}
    virtual void v_pad_83() {}
    virtual void v_pad_84() {}
    virtual void v_pad_85() {}
    virtual void v_pad_86() {}
    virtual void v_pad_87() {}
    virtual void v_pad_88() {}
    virtual void v_pad_89() {}
    virtual void v_pad_90() {}
    virtual void v_pad_91() {}
    virtual void v_pad_92() {}
    virtual void v_pad_93() {}
    virtual void v_pad_94() {}
    virtual void v_pad_95() {}
    virtual void v_pad_96() {}
    virtual void v_pad_97() {}
    virtual void v_pad_98() {}
    virtual void v_pad_99() {}
    virtual void v_pad_100() {}
    virtual void v_pad_101() {}
    virtual void v_pad_102() {}
    virtual void v_pad_103() {}
    virtual void v_pad_104() {}
    virtual void v_pad_105() {}
    virtual void v_pad_106() {}
    virtual void v_pad_107() {}
    virtual void v_pad_108() {}
    virtual void v_pad_109() {}
    virtual void v_pad_110() {}
    virtual void v_pad_111() {}
    virtual void v_pad_112() {}
    virtual void v_pad_113() {}
    virtual void v_pad_114() {}
    virtual void v_pad_115() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x73, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onSubexpressionEnd

// @f4 0x141a5afd0  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onSubexpressionStart {
struct Action {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void v_pad_18() {}
    virtual void v_pad_19() {}
    virtual void v_pad_20() {}
    virtual void v_pad_21() {}
    virtual void v_pad_22() {}
    virtual void v_pad_23() {}
    virtual void v_pad_24() {}
    virtual void v_pad_25() {}
    virtual void v_pad_26() {}
    virtual void v_pad_27() {}
    virtual void v_pad_28() {}
    virtual void v_pad_29() {}
    virtual void v_pad_30() {}
    virtual void v_pad_31() {}
    virtual void v_pad_32() {}
    virtual void v_pad_33() {}
    virtual void v_pad_34() {}
    virtual void v_pad_35() {}
    virtual void v_pad_36() {}
    virtual void v_pad_37() {}
    virtual void v_pad_38() {}
    virtual void v_pad_39() {}
    virtual void v_pad_40() {}
    virtual void v_pad_41() {}
    virtual void v_pad_42() {}
    virtual void v_pad_43() {}
    virtual void v_pad_44() {}
    virtual void v_pad_45() {}
    virtual void v_pad_46() {}
    virtual void v_pad_47() {}
    virtual void v_pad_48() {}
    virtual void v_pad_49() {}
    virtual void v_pad_50() {}
    virtual void v_pad_51() {}
    virtual void v_pad_52() {}
    virtual void v_pad_53() {}
    virtual void v_pad_54() {}
    virtual void v_pad_55() {}
    virtual void v_pad_56() {}
    virtual void v_pad_57() {}
    virtual void v_pad_58() {}
    virtual void v_pad_59() {}
    virtual void v_pad_60() {}
    virtual void v_pad_61() {}
    virtual void v_pad_62() {}
    virtual void v_pad_63() {}
    virtual void v_pad_64() {}
    virtual void v_pad_65() {}
    virtual void v_pad_66() {}
    virtual void v_pad_67() {}
    virtual void v_pad_68() {}
    virtual void v_pad_69() {}
    virtual void v_pad_70() {}
    virtual void v_pad_71() {}
    virtual void v_pad_72() {}
    virtual void v_pad_73() {}
    virtual void v_pad_74() {}
    virtual void v_pad_75() {}
    virtual void v_pad_76() {}
    virtual void v_pad_77() {}
    virtual void v_pad_78() {}
    virtual void v_pad_79() {}
    virtual void v_pad_80() {}
    virtual void v_pad_81() {}
    virtual void v_pad_82() {}
    virtual void v_pad_83() {}
    virtual void v_pad_84() {}
    virtual void v_pad_85() {}
    virtual void v_pad_86() {}
    virtual void v_pad_87() {}
    virtual void v_pad_88() {}
    virtual void v_pad_89() {}
    virtual void v_pad_90() {}
    virtual void v_pad_91() {}
    virtual void v_pad_92() {}
    virtual void v_pad_93() {}
    virtual void v_pad_94() {}
    virtual void v_pad_95() {}
    virtual void v_pad_96() {}
    virtual void v_pad_97() {}
    virtual void v_pad_98() {}
    virtual void v_pad_99() {}
    virtual void v_pad_100() {}
    virtual void v_pad_101() {}
    virtual void v_pad_102() {}
    virtual void v_pad_103() {}
    virtual void v_pad_104() {}
    virtual void v_pad_105() {}
    virtual void v_pad_106() {}
    virtual void v_pad_107() {}
    virtual void v_pad_108() {}
    virtual void v_pad_109() {}
    virtual void v_pad_110() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x6e, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onSubexpressionStart

// @f4 0x141a5b040  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onUnaryOperatorEnd {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class InternString;
        class CompilerStateInterface;

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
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
            virtual void onUnaryOperatorEnd(unsigned int arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONUNARYOPERATOREND = 0x70
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void initUnOpr(ActionType type, CompilerStateInterface* stateInterface, unsigned int value);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onUnaryOperatorEnd(unsigned int arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a5b040
        void Preprocessor::onUnaryOperatorEnd(unsigned int arg1)
        {
            Action t;
            t.initUnOpr(ACTION_ONUNARYOPERATOREND, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onUnaryOperatorEnd(arg1);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onUnaryOperatorEnd

// @f4 0x141a5b0c0  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onUnaryOperatorStart {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class InternString;
        class CompilerStateInterface;

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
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
            virtual void onUnaryOperatorStart(unsigned int arg1);
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONUNARYOPERATORSTART = 0x6f
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void initUnOpr(ActionType type, CompilerStateInterface* stateInterface, unsigned int value);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onUnaryOperatorStart(unsigned int arg1);

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a5b0c0
        void Preprocessor::onUnaryOperatorStart(unsigned int arg1)
        {
            Action t;
            t.initUnOpr(ACTION_ONUNARYOPERATORSTART, m_stateInterface, arg1);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onUnaryOperatorStart(arg1);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onUnaryOperatorStart

// @f4 0x141a5b180  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onWhileBodyEnd {
struct Action {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void v_pad_17() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x11, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onWhileBodyEnd

// @f4 0x141a5b1f0  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onWhileBodyStart {
struct Action {
    uint8_t unk00[0x10];
    uint32_t val10;
    uint8_t unk14[0x1c];
};

struct CompilerParseAcceptor {
    virtual void v_pad_0() {}
    virtual void v_pad_1() {}
    virtual void v_pad_2() {}
    virtual void v_pad_3() {}
    virtual void v_pad_4() {}
    virtual void v_pad_5() {}
    virtual void v_pad_6() {}
    virtual void v_pad_7() {}
    virtual void v_pad_8() {}
    virtual void v_pad_9() {}
    virtual void v_pad_10() {}
    virtual void v_pad_11() {}
    virtual void v_pad_12() {}
    virtual void v_pad_13() {}
    virtual void v_pad_14() {}
    virtual void v_pad_15() {}
    virtual void v_pad_16() {}
    virtual void OnCallback();
};

struct Prep {
    uint8_t unk00[0x10];
    void* p10;
    CompilerParseAcceptor* obj18;
};

extern "C" void hkbInternal_hks_Preprocessor_Action_init(Action* tok, uint32_t code, void* p);
extern "C" int32_t hkbInternal_hks_Preprocessor_onIncomingAction(Prep* self, Action tok);

void target(Prep* self) {
    Action t;
    t.val10 = 0x400024;
    hkbInternal_hks_Preprocessor_Action_init(&t, 0x10, self->p10);
    if (hkbInternal_hks_Preprocessor_onIncomingAction(self, t)) {
        self->obj18->OnCallback();
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onWhileBodyStart

// @f4 0x141a5b260  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onWhileConditionEnd {
namespace hkbInternal
{
	namespace hks
	{
		class CompilerStateInterface;

		class CodeGenerator
		{
		public:
			virtual void Unk00();
			virtual void Unk01();
			virtual void Unk02();
			virtual void Unk03();
			virtual void Unk04();
			virtual void Unk05();
			virtual void Unk06();
			virtual void Unk07();
			virtual void Unk08();
			virtual void Unk09();
			virtual void Unk0A();
			virtual void Unk0B();
			virtual void Unk0C();
			virtual void Unk0D();
			virtual void Unk0E();
			virtual void Unk0F();
			virtual void onWhileConditionEnd();  // 80
		};

		class Preprocessor
		{
		public:
			enum ActionType { ACTION_WHILE_CONDITION_END = 15 };

			struct Action
			{
				Action() : m_location(0x400024) {}
				void init(ActionType type, CompilerStateInterface* state);

				uint64_t m_type;      // 00
				uint64_t m_state;     // 08
				uint32_t m_location;  // 10
				uint32_t unk14;       // 14
				uint64_t unk18;       // 18
				uint64_t unk20;       // 20
				uint64_t unk28;       // 28
			};

			virtual void onWhileConditionEnd();

		protected:
			int onIncomingAction(Action t);

		public:
			uint64_t unk08;                   // 08
			CompilerStateInterface* m_state;  // 10
			CodeGenerator* m_next;            // 18
		};
	}
}

using namespace hkbInternal::hks;

// src: PC_PDB_2019 0x141a5b260
void Preprocessor::onWhileConditionEnd()
{
	Action t;
	t.init(ACTION_WHILE_CONDITION_END, m_state);
	if (onIncomingAction(t))
		m_next->onWhileConditionEnd();
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onWhileConditionEnd

// @f4 0x141a5b2d0  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onWhileConditionStart {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class InternString;
        class CompilerStateInterface;

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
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
            virtual void onWhileConditionStart();
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONWHILECONDITIONSTART = 0xe
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void init(ActionType type, CompilerStateInterface* stateInterface);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onWhileConditionStart();

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a5b2d0
        void Preprocessor::onWhileConditionStart()
        {
            Action t;
            t.init(ACTION_ONWHILECONDITIONSTART, m_stateInterface);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onWhileConditionStart();
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onWhileConditionStart

// @f4 0x141a5b340  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onWhileEnd {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class InternString;
        class CompilerStateInterface;

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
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
            virtual void onWhileEnd();
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONWHILEEND = 0xd
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void init(ActionType type, CompilerStateInterface* stateInterface);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onWhileEnd();

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a5b340
        void Preprocessor::onWhileEnd()
        {
            Action t;
            t.init(ACTION_ONWHILEEND, m_stateInterface);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onWhileEnd();
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onWhileEnd

// @f4 0x141a5b3b0  Havok/script/vm/virtualmachine/compiler/Preprocessor.h:407
namespace ns_hkbInternal_hks_Preprocessor_onWhileStart {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class InternString;
        class CompilerStateInterface;

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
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
            virtual void onWhileStart();
        };

        class Preprocessor : public CompilerParseAcceptor
        {
        public:
            enum ActionType
            {
                ACTION_ONWHILESTART = 0xc
            };

            struct Action
            {
                Action() : m_flags(0x400024) {}

                void init(ActionType type, CompilerStateInterface* stateInterface);

                uint64_t m_type;
                uint64_t m_data;
                uint32_t m_flags;
                uint32_t unk14;
                uint64_t unk18;
                uint64_t unk20;
                uint64_t unk28;
            };

            virtual void onWhileStart();

        protected:
            int onIncomingAction(Action action);

            lua_State*              m_state;
            CompilerStateInterface* m_stateInterface;
            CompilerParseAcceptor*  m_nextAcceptor;
        };

        // Offers the event to the preprocessor's actions; unless one consumes it, the next acceptor gets it.
        // src: PC_PDB_2019 0x141a5b3b0
        void Preprocessor::onWhileStart()
        {
            Action t;
            t.init(ACTION_ONWHILESTART, m_stateInterface);
            if (onIncomingAction(t))
            {
                m_nextAcceptor->onWhileStart();
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Preprocessor_onWhileStart
