#include "f4_common.h"

// src: PC_PDB_2019 and the related generic-key assignment function.
namespace hkbInternal {
struct lua_State;
struct hksInstruction {
    unsigned int code;
};

namespace hks {
class HashTable;
class StructInst;
class InternString;
struct UserData;
struct Metatable;
struct cclosure;
}

union HksValue {
    hks::cclosure* cClosure;
    hks::InternString* str;
    hks::HashTable* table;
    hks::StructInst* tstruct;
    hks::UserData* userData;
    size_t bits;
};

struct HksObject {
    unsigned int t;
    HksValue v;
};

namespace hks {
struct GenericChunkHeader {
    unsigned __int64 m_flags;
};

struct ChunkHeader : GenericChunkHeader {
    ChunkHeader* m_next;
};

struct ApiStack {
    HksObject* top;
    HksObject* base;
    HksObject* alloc_top;
    HksObject* bottom;
};

struct CallStack {
    void* m_records;
    void* m_lastrecord;
    void* m_current;
    const hkbInternal::hksInstruction* m_current_lua_pc;
    const hkbInternal::hksInstruction* m_hook_return_addr;
    int m_hook_level;
    void growApiStack(::hkbInternal::lua_State*, int);
};

struct HksGcWeights {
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

struct ResumeStack {
    void* m_storage;
    int m_numEntries;
    unsigned int m_numAllocated;
};

struct GreyStack {
    HksObject* m_storage;
    unsigned __int64 m_numEntries;
    unsigned __int64 m_numAllocated;
};

struct RemarkStack {
    HashTable** m_storage;
    unsigned __int64 m_numAllocated;
    unsigned __int64 m_numEntries;
};

struct WeakStack {
    void* m_storage;
    int m_numEntries;
    unsigned int m_numAllocated;
};

struct GarbageCollector {
    int m_target;
    int m_stepsLeft;
    int m_stepLimit;
    HksGcWeights m_costs;
    int m_unit;
    void* m_jumpPoint;
    lua_State* m_mainState;
    lua_State* m_finalizerState;
    void* m_memory;
    int m_phase;
    ResumeStack m_resumeStack;
    GreyStack m_greyStack;
    RemarkStack m_remarkStack;
    WeakStack m_weakStack;
    int m_finalizing;
    HksObject m_safeTableValue;
    lua_State* m_startOfStateStackList;
    lua_State* m_endOfStateStackList;
    lua_State* m_currentState;
    HksObject m_safeValue;
    void* m_compiler;
    void* m_bytecodeReader;
    void* m_bytecodeWriter;
    int m_pauseMultiplier;
    int m_stepMultiplier;
    bool m_stopped;
    int (*m_gcPolicy)(lua_State*);
    unsigned __int64 m_pauseTriggerMemoryUsage;
    int m_stepTriggerCountdown;
    unsigned int m_stringTableIndex;
    unsigned int m_stringTableSize;
    UserData* m_lastBlackUD;
    UserData* m_activeUD;
};

struct ChunkList {
    ChunkHeader m_head;
};

struct HksMemoryManager {
    void* m_allocator;
    void* m_allocatorUd;
    int m_chunkColor;
    unsigned __int64 m_used;
    unsigned __int64 m_highwatermark;
    ChunkList m_allocationList;
    ChunkList m_sweepList;
    ChunkHeader* m_lastKeptChunk;
    lua_State* m_state;
};

struct StringTable {
    InternString** m_data;
    unsigned int m_count;
    unsigned int m_mask;
    void* m_pinnedStrings;
};

struct ProtoList {
    void* m_protoList;
    unsigned short m_protoSize;
    unsigned short m_protoAllocSize;
};

struct StaticStringCache {
    HksObject m_objects[41];
    HksObject& getStringObject(size_t index) { return m_objects[index]; }
};

struct HksGlobal {
    HksMemoryManager m_memory;
    GarbageCollector m_collector;
    StringTable m_stringTable;
    int m_bytecodeSharingMode;
    unsigned int m_tableVersionInitializer;
    HksObject m_registry;
    ProtoList m_protoList;
    HashTable* m_structProtoByName;
    ChunkList m_userDataList;
    lua_State* m_root;
    StaticStringCache m_staticStringCache;
};

class HashTable : public ChunkHeader {
public:
    Metatable* m_meta;
    unsigned int m_version;
    unsigned int m_mask;
    HashTable* m_hashPart;
    HksObject* m_arrayPart;
    unsigned int m_arraySize;
    void* m_freeNode;
    void* m_lastNode;
    HksObject getByString(HksObject key) const;
    void insertString(::hkbInternal::lua_State*, InternString*, HksObject const*);
};

class StructInst : public ChunkHeader {
public:
    HksValue m_slotStorage[2];
    Metatable* m_meta;
    Metatable* metatable() const { return m_meta; }
    HksObject getByString(HksObject key) const;
    void insertString(::hkbInternal::lua_State*, InternString*, HksObject const*);
};

struct UserData : ChunkHeader {
    HashTable* m_env;
    Metatable* m_meta;
    char m_data[8];
};

enum Metamethod {
    M_NEWINDEX = 2
};

enum Type {
    Nil = 0,
    String = 4,
    Table = 5,
    Userdata = 7,
    LuaFunction = 9,
    CFunction = 10,
    Structure = 12
};

inline int typeOf(HksObject object) { return object.t & 15; }
inline HashTable* asTable(HksObject object) { return object.v.table; }
inline StructInst* asStruct(HksObject object) { return object.v.tstruct; }
inline UserData* asUserData(HksObject object) { return object.v.userData; }

extern HksObject HKS_METATABLE_GET(const lua_State*, Metatable*, Metamethod);
extern void metamethodIndexError(lua_State*, int);
extern void vm_call_internal(lua_State*, void*, int, hkbInternal::hksInstruction const*);

}

struct lua_State : hks::ChunkHeader {
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

namespace hks {
inline Metatable* getMetatable(lua_State* state, HksObject const& object) {
    const int type = typeOf(object);
    switch (type) {
    case Table:
        return asTable(object)->m_meta;
    case Userdata:
        return asUserData(object)->m_meta;
    case Structure:
        return asStruct(object)->metatable();
    default: {
        HksGlobal* global = state->m_global;
        const size_t& index = size_t(type) + 27;
        HksObject& typeName = global->m_staticStringCache.getStringObject(index);
        HksObject meta;
        meta = global->m_registry.v.table->getByString(typeName);
        const unsigned int tag = meta.t & 15;
        size_t address = meta.v.bits;
        if (tag == Nil)
            address = 0;
        else if (tag == Structure)
            address |= 1;
        return reinterpret_cast<Metatable*>(address);
    }
    }
}
}

extern int hksi_luaL_error(lua_State*, const char*, ...);

}

extern "C" const char str_loop_in_settable[];

namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 0x141a31690
void settable_event_outofline_string(
    hkbInternal::lua_State* s,
    hkbInternal::HksObject table,
    hkbInternal::hks::InternString* key,
    hkbInternal::HksObject const* value,
    hkbInternal::hksInstruction const* PC,
    unsigned int counter)
{
    hkbInternal::HksObject res;
    if (hkbInternal::hks::typeOf(table) == hkbInternal::hks::Table) {
        hkbInternal::hks::HashTable* hashTable = hkbInternal::hks::asTable(table);
        hkbInternal::HksObject keyObj;
        keyObj.t = hkbInternal::hks::String;
        keyObj.v.str = key;
        hkbInternal::HksObject existing = hashTable->getByString(keyObj);
        if (hkbInternal::hks::typeOf(existing) != hkbInternal::hks::Nil) {
            hashTable->insertString(s, key, value);
            return;
        }
        res = hkbInternal::hks::HKS_METATABLE_GET(
            s, hashTable->m_meta, hkbInternal::hks::M_NEWINDEX);
        if (hkbInternal::hks::typeOf(res) == hkbInternal::hks::Nil) {
            hashTable->insertString(s, key, value);
            return;
        }
    } else if (hkbInternal::hks::typeOf(table) == hkbInternal::hks::Structure) {
        hkbInternal::hks::StructInst* structInst = hkbInternal::hks::asStruct(table);
        hkbInternal::HksObject keyObj;
        keyObj.t = hkbInternal::hks::String;
        keyObj.v.str = key;
        hkbInternal::HksObject existing = structInst->getByString(keyObj);
        if (hkbInternal::hks::typeOf(existing) != hkbInternal::hks::Nil) {
            structInst->insertString(s, key, value);
            return;
        }
        res = hkbInternal::hks::HKS_METATABLE_GET(
            s, structInst->metatable(), hkbInternal::hks::M_NEWINDEX);
        if (hkbInternal::hks::typeOf(res) == hkbInternal::hks::Nil) {
            structInst->insertString(s, key, value);
            return;
        }
    } else {
        hkbInternal::HksObject tableObject = table;
        hkbInternal::hks::Metatable* meta = hkbInternal::hks::getMetatable(s, tableObject);
        if (!meta)
            hkbInternal::hks::metamethodIndexError(s, tableObject.t & 15);
        res = hkbInternal::hks::HKS_METATABLE_GET(
            s, meta, hkbInternal::hks::M_NEWINDEX);
        if (hkbInternal::hks::typeOf(res) == hkbInternal::hks::Nil)
            hkbInternal::hks::metamethodIndexError(s, tableObject.t & 15);
    }

    const int methodType = hkbInternal::hks::typeOf(res);
    if (methodType == hkbInternal::hks::LuaFunction || methodType == hkbInternal::hks::CFunction) {
        hkbInternal::HksObject keyObj;
        keyObj.t = hkbInternal::hks::String;
        keyObj.v.str = key;
        hkbInternal::HksObject saved = *value;
        if (s->m_apistack.top + 4 > s->m_apistack.alloc_top)
            s->m_callStack.growApiStack(s, 4);
        hkbInternal::HksObject* top = s->m_apistack.top;
        HksObject args[4] = {res, table, keyObj, saved};
        top[0] = args[0];
        top[1] = args[1];
        top[2] = args[2];
        top[3] = args[3];
        s->m_apistack.top = top + 4;
        hkbInternal::hks::vm_call_internal(s, reinterpret_cast<void*>(3), 0, PC);
    } else {
        if (!counter)
            hkbInternal::hksi_luaL_error(s, str_loop_in_settable);
        if (methodType == hkbInternal::hks::Table && !hkbInternal::hks::asTable(res)->m_meta)
            hkbInternal::hks::asTable(res)->insertString(s, key, value);
        else if (methodType == hkbInternal::hks::Structure &&
                 !hkbInternal::hks::asStruct(res)->metatable())
            hkbInternal::hks::asStruct(res)->insertString(s, key, value);
        else
            settable_event_outofline_string(s, res, key, value, PC, counter - 1);
    }
}

}
}