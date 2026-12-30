// src: PC_PDB_2019 0x141a0c880
// hkbInternal::hks::StructProto::undumpPrototypes (4132 bytes)

#include "hkPlanarPrelude.h"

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
    class BytecodeReader;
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
    class StructSlot;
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
namespace hkbInternal { namespace hks {
    enum AllocTypes {};   // enumerators are not in the PDB facts
}}
namespace hkbInternal { namespace hks {
    enum StructSlotType {};   // enumerators are not in the PDB facts
}}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/hksstruct.h:112  (size 0x18)
    class StructSlot
    {
    public:
        hkbInternal::hks::InternString* m_name;   // 0x0
        unsigned short m_protoIndex;   // 0x8
        unsigned char m_type;   // 0xa
        hkbInternal::hks::StructSlotType m_specialSlot;   // 0xc
        unsigned char m_slotIndex;   // 0x10
        unsigned char m_slotPosIndex;   // 0x11
    };
}}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/hksstruct.h:216  (size 0x38)
    class StructProto
    {
    public:
        static int undumpPrototypes(hkbInternal::lua_State * s, int storagePlace, hkbInternal::hks::BytecodeReader * bytecodeReader);
        static int isEqualForLoading(hkbInternal::lua_State * s, int storagePlace, hkbInternal::hks::StructProto const * vmProto, hkbInternal::hks::StructProto const * loadedProto);
        unsigned __int64 m_slotsSize;   // 0x0
        int m_hasMeta;   // 0x8
        int m_hasBacking;   // 0xc
        int m_isForward;   // 0x10
        unsigned short m_protoIndex;   // 0x14
        hkbInternal::hks::InternString* m_name;   // 0x18
        hkbInternal::hks::StructSlot m_slots[1];   // 0x20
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
    // Havok/script/vm/virtualmachine/string/internstring.h:39  (size 0x38)
    class InternString : public hkbInternal::hks::GenericChunkHeader
    {
    public:
        unsigned __int64 m_lengthbits;   // 0x8
        unsigned int m_hash;   // 0x10
        char m_data[30];   // 0x14
    };
}}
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
        void growApiStack(hkbInternal::lua_State * s, int extra);
        hkbInternal::hks::CallStack::ActivationRecord* m_records;   // 0x0
        hkbInternal::hks::CallStack::ActivationRecord* m_lastrecord;   // 0x8
        hkbInternal::hks::CallStack::ActivationRecord* m_current;   // 0x10
        const hkbInternal::hksInstruction* m_current_lua_pc;   // 0x18
        const hkbInternal::hksInstruction* m_hook_return_addr;   // 0x20
        int m_hook_level;   // 0x28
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
        void release(void * unused, unsigned __int64 size, hkbInternal::hks::AllocTypes AllocType);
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
        InternString* internPinned(lua_State* s, const char* data, unsigned __int64 len);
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
    #include <pshpack1.h>
        // Havok/script/vm/virtualmachine/kernel/closure.h:137  (size 0x14)
        struct MethodCache
        {
            const hkbInternal::HksObject* consts;   // 0x0
            const hkbInternal::hksInstruction* inst;   // 0x8
            unsigned short m_numRegisters;   // 0x10
            unsigned char m_flags;   // 0x12
            unsigned char num_params;   // 0x13
        };
    #include <poppack.h>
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
    // Havok/script/vm/virtualmachine/state.h:33  (size 0x110)
    struct CallSite
    {
        _SETJMP_FLOAT128 m_jumpBuffer[16];   // 0x0
        hkbInternal::hks::CallSite* m_prev;   // 0x100
        unsigned char pad_0108[0x8];
    };
}}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/compiler/bytecodereader.h:32  (size 0x90)
    class BytecodeReader
    {
    public:
        class Reader;
        // Havok/script/vm/virtualmachine/compiler/bytecodereader.h:68  (size 0x58)
        class Reader
        {
        public:
            enum StreamState {};   // enumerators are not in the PDB facts
            friend class hkbInternal::hks::StructProto;
            friend struct ReaderAccess;
        protected:
            int readString(hkbInternal::hks::InternString * & destination);
            int readSize(unsigned __int64 & destination);
            int readVars(char* destination, unsigned __int64 size, unsigned __int64 align);
            template <int T> int readBytes(char* destination, unsigned __int64 size);
            void getMore();
            void signalError(const char* msg);
        public:
            hkbInternal::hks::BytecodeReader* m_owner;   // 0x0
            hkbInternal::lua_State* m_state;   // 0x8
            void* m_reader;   // 0x10; function pointer of unrecorded signature
            void* m_readerData;   // 0x18
            unsigned __int64 m_bytesRemaining;   // 0x20
            const char* m_bufferPos;   // 0x28
            hkbInternal::hks::BytecodeReader::Reader::StreamState m_streamState;   // 0x30
            int m_endianSwap;   // 0x34
            unsigned int m_sizeTSize;   // 0x38
            char* m_stringbuffer;   // 0x40
            unsigned __int64 m_stringbuffersize;   // 0x48
            unsigned __int64 m_offset;   // 0x50
        };
        hkbInternal::lua_State* m_state;   // 0x0
        hkbInternal::hks::BytecodeReader* m_next;   // 0x8
        hkbInternal::hks::BytecodeReader::Reader m_reader;   // 0x10
        unsigned int m_ccallDepth;   // 0x68
        const char* m_chunkName;   // 0x70
        hkbInternal::hks::Method* m_method;   // 0x78
        const hkbInternal::HksCompilerSettings* m_compilerSettings;   // 0x80
        char m_formatVersion;   // 0x88
        int m_prototypesDataPlace;   // 0x8c
    };
}}
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/kernel/method.h:13  (size 0x50)
    struct Method : public hkbInternal::hks::ChunkHeader
    {
        struct DebugInfo;
        template <class T> struct Array { unsigned __int64 size; T* data; };
        // member template Array: instances differ (hkbInternal::hks::Method::Array<hkbInternal::hksInstruction const >; hkbInternal::hks::Method::Array<hkbInternal::HksObject>; hkbInternal::hks::Method::Array<hkbInternal::hks::Method *>)
        unsigned short num_upvals;   // 0x10
        unsigned short m_numRegisters;   // 0x12
        unsigned char num_params;   // 0x14
        unsigned char m_flags;   // 0x15
        hkbInternal::hks::Method::Array<hkbInternal::hksInstruction const > instructions;   // 0x18
        hkbInternal::hks::Method::Array<hkbInternal::HksObject> constants;   // 0x28
        hkbInternal::hks::Method::Array<hkbInternal::hks::Method *> children;   // 0x38
        hkbInternal::hks::Method::DebugInfo* m_debug;   // 0x48
    };
}}
namespace hkbInternal {
    void hksi_lua_pushlstring(hkbInternal::lua_State * s, char const * str, unsigned __int64 l);
}
namespace hkbInternal {
    void * hksi_lua_newuserdata(hkbInternal::lua_State * s, unsigned __int64 size);
}
namespace hkbInternal {
    void hksi_lua_rawset(hkbInternal::lua_State * s, int index);
}
namespace hkbInternal {
    int hksi_lua_next(hkbInternal::lua_State * s, int index);
}
namespace hkbInternal { namespace hks { namespace StructUtil {
    hkbInternal::hks::StructProto const * findProto(hkbInternal::lua_State * s, hkbInternal::hks::InternString * name);
}}}
namespace hkbInternal {
    void hks_obj_rawget(hkbInternal::lua_State * s, hkbInternal::HksObject const * tbl, hkbInternal::HksObject const * key, hkbInternal::HksObject * ret);
}
namespace hkbInternal {
    void hks_obj_rawset(hkbInternal::lua_State * s, hkbInternal::HksObject const * tbl, hkbInternal::HksObject const * key, hkbInternal::HksObject const * value);
}
namespace hkbInternal { namespace hks {
    void * getMemoryNoHeader(hkbInternal::lua_State * s, unsigned __int64 size, hkbInternal::hks::AllocTypes allocType);
}}
extern "C" int hkbInternal_hks_BytecodeReader_Reader_readInt(hkbInternal::hks::BytecodeReader::Reader* self, int & destination);
extern "C" void const * hkbInternal_hks_obj_topointer(hkbInternal::HksObject const * obj);

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hkbInternal::hks::StructProto hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 56 ? 1 : -1];
typedef char hkl_off0_m_slotsSize[offsetof(hkl_t0, m_slotsSize) == 0 ? 1 : -1];
typedef char hkl_off0_m_hasMeta[offsetof(hkl_t0, m_hasMeta) == 8 ? 1 : -1];
typedef char hkl_off0_m_hasBacking[offsetof(hkl_t0, m_hasBacking) == 12 ? 1 : -1];
typedef char hkl_off0_m_isForward[offsetof(hkl_t0, m_isForward) == 16 ? 1 : -1];
typedef char hkl_off0_m_protoIndex[offsetof(hkl_t0, m_protoIndex) == 20 ? 1 : -1];
typedef char hkl_off0_m_name[offsetof(hkl_t0, m_name) == 24 ? 1 : -1];
typedef char hkl_off0_m_slots[offsetof(hkl_t0, m_slots) == 32 ? 1 : -1];
typedef hkbInternal::hks::InternString hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 56 ? 1 : -1];
typedef char hkl_off1_m_lengthbits[offsetof(hkl_t1, m_lengthbits) == 8 ? 1 : -1];
typedef char hkl_off1_m_hash[offsetof(hkl_t1, m_hash) == 16 ? 1 : -1];
typedef char hkl_off1_m_data[offsetof(hkl_t1, m_data) == 20 ? 1 : -1];
typedef hkbInternal::hks::GenericChunkHeader hkl_t2;
typedef char hkl_size2[sizeof(hkl_t2) == 8 ? 1 : -1];
typedef char hkl_off2_m_flags[offsetof(hkl_t2, m_flags) == 0 ? 1 : -1];
typedef hkbInternal::hks::StructSlot hkl_t3;
typedef char hkl_size3[sizeof(hkl_t3) == 24 ? 1 : -1];
typedef char hkl_off3_m_name[offsetof(hkl_t3, m_name) == 0 ? 1 : -1];
typedef char hkl_off3_m_protoIndex[offsetof(hkl_t3, m_protoIndex) == 8 ? 1 : -1];
typedef char hkl_off3_m_type[offsetof(hkl_t3, m_type) == 10 ? 1 : -1];
typedef char hkl_off3_m_specialSlot[offsetof(hkl_t3, m_specialSlot) == 12 ? 1 : -1];
typedef char hkl_off3_m_slotIndex[offsetof(hkl_t3, m_slotIndex) == 16 ? 1 : -1];
typedef char hkl_off3_m_slotPosIndex[offsetof(hkl_t3, m_slotPosIndex) == 17 ? 1 : -1];
typedef hkbInternal::lua_State hkl_t4;
typedef char hkl_size4[sizeof(hkl_t4) == 232 ? 1 : -1];
typedef char hkl_off4_m_global[offsetof(hkl_t4, m_global) == 16 ? 1 : -1];
typedef char hkl_off4_m_callStack[offsetof(hkl_t4, m_callStack) == 24 ? 1 : -1];
typedef char hkl_off4_m_apistack[offsetof(hkl_t4, m_apistack) == 72 ? 1 : -1];
typedef char hkl_off4_pending[offsetof(hkl_t4, pending) == 104 ? 1 : -1];
typedef char hkl_off4_globals[offsetof(hkl_t4, globals) == 112 ? 1 : -1];
typedef char hkl_off4_m_cEnv[offsetof(hkl_t4, m_cEnv) == 128 ? 1 : -1];
typedef char hkl_off4_m_callsites[offsetof(hkl_t4, m_callsites) == 144 ? 1 : -1];
typedef char hkl_off4_m_numberOfCCalls[offsetof(hkl_t4, m_numberOfCCalls) == 152 ? 1 : -1];
typedef char hkl_off4_m_context[offsetof(hkl_t4, m_context) == 160 ? 1 : -1];
typedef char hkl_off4_m_name[offsetof(hkl_t4, m_name) == 168 ? 1 : -1];
typedef char hkl_off4_m_next[offsetof(hkl_t4, m_next) == 176 ? 1 : -1];
typedef char hkl_off4_m_nextStateStack[offsetof(hkl_t4, m_nextStateStack) == 184 ? 1 : -1];
typedef char hkl_off4_m_status[offsetof(hkl_t4, m_status) == 192 ? 1 : -1];
typedef char hkl_off4_m_error[offsetof(hkl_t4, m_error) == 196 ? 1 : -1];
typedef char hkl_off4_m_debugHook[offsetof(hkl_t4, m_debugHook) == 200 ? 1 : -1];
typedef hkbInternal::hks::ChunkHeader hkl_t5;
typedef char hkl_size5[sizeof(hkl_t5) == 16 ? 1 : -1];
typedef char hkl_off5_m_next[offsetof(hkl_t5, m_next) == 8 ? 1 : -1];
typedef hkbInternal::hks::HksGlobal hkl_t6;
typedef char hkl_size6[sizeof(hkl_t6) == 1448 ? 1 : -1];
typedef char hkl_off6_m_memory[offsetof(hkl_t6, m_memory) == 0 ? 1 : -1];
typedef char hkl_off6_m_collector[offsetof(hkl_t6, m_collector) == 88 ? 1 : -1];
typedef char hkl_off6_m_stringTable[offsetof(hkl_t6, m_stringTable) == 424 ? 1 : -1];
typedef char hkl_off6_m_bytecodeSharingMode[offsetof(hkl_t6, m_bytecodeSharingMode) == 448 ? 1 : -1];
typedef char hkl_off6_m_tableVersionInitializer[offsetof(hkl_t6, m_tableVersionInitializer) == 452 ? 1 : -1];
typedef char hkl_off6_m_registry[offsetof(hkl_t6, m_registry) == 456 ? 1 : -1];
typedef char hkl_off6_m_protoList[offsetof(hkl_t6, m_protoList) == 472 ? 1 : -1];
typedef char hkl_off6_m_structProtoByName[offsetof(hkl_t6, m_structProtoByName) == 488 ? 1 : -1];
typedef char hkl_off6_m_userDataList[offsetof(hkl_t6, m_userDataList) == 496 ? 1 : -1];
typedef char hkl_off6_m_root[offsetof(hkl_t6, m_root) == 512 ? 1 : -1];
typedef char hkl_off6_m_staticStringCache[offsetof(hkl_t6, m_staticStringCache) == 520 ? 1 : -1];
typedef char hkl_off6_m_debugger[offsetof(hkl_t6, m_debugger) == 1176 ? 1 : -1];
typedef char hkl_off6_m_profiler[offsetof(hkl_t6, m_profiler) == 1184 ? 1 : -1];
typedef char hkl_off6_m_runProfilerData[offsetof(hkl_t6, m_runProfilerData) == 1192 ? 1 : -1];
typedef char hkl_off6_m_compilerSettings[offsetof(hkl_t6, m_compilerSettings) == 1368 ? 1 : -1];
typedef char hkl_off6_m_panicFunction[offsetof(hkl_t6, m_panicFunction) == 1408 ? 1 : -1];
typedef char hkl_off6_m_luaplusObjectList[offsetof(hkl_t6, m_luaplusObjectList) == 1416 ? 1 : -1];
typedef char hkl_off6_m_heapAssertionFrequency[offsetof(hkl_t6, m_heapAssertionFrequency) == 1424 ? 1 : -1];
typedef char hkl_off6_m_heapAssertionCount[offsetof(hkl_t6, m_heapAssertionCount) == 1428 ? 1 : -1];
typedef char hkl_off6_m_logFunction[offsetof(hkl_t6, m_logFunction) == 1432 ? 1 : -1];
typedef char hkl_off6_m_bytecodeDumpEndianness[offsetof(hkl_t6, m_bytecodeDumpEndianness) == 1440 ? 1 : -1];
typedef hkbInternal::hks::MemoryManager hkl_t7;
typedef char hkl_size7[sizeof(hkl_t7) == 88 ? 1 : -1];
typedef char hkl_off7_m_allocator[offsetof(hkl_t7, m_allocator) == 0 ? 1 : -1];
typedef char hkl_off7_m_allocatorUd[offsetof(hkl_t7, m_allocatorUd) == 8 ? 1 : -1];
typedef char hkl_off7_m_chunkColor[offsetof(hkl_t7, m_chunkColor) == 16 ? 1 : -1];
typedef char hkl_off7_m_used[offsetof(hkl_t7, m_used) == 24 ? 1 : -1];
typedef char hkl_off7_m_highwatermark[offsetof(hkl_t7, m_highwatermark) == 32 ? 1 : -1];
typedef char hkl_off7_m_allocationList[offsetof(hkl_t7, m_allocationList) == 40 ? 1 : -1];
typedef char hkl_off7_m_sweepList[offsetof(hkl_t7, m_sweepList) == 56 ? 1 : -1];
typedef char hkl_off7_m_lastKeptChunk[offsetof(hkl_t7, m_lastKeptChunk) == 72 ? 1 : -1];
typedef char hkl_off7_m_state[offsetof(hkl_t7, m_state) == 80 ? 1 : -1];
typedef hkbInternal::hks::ChunkList hkl_t8;
typedef char hkl_size8[sizeof(hkl_t8) == 16 ? 1 : -1];
typedef char hkl_off8_m_head[offsetof(hkl_t8, m_head) == 0 ? 1 : -1];
typedef hkbInternal::hks::GarbageCollector hkl_t9;
typedef char hkl_size9[sizeof(hkl_t9) == 336 ? 1 : -1];
typedef char hkl_off9_m_target[offsetof(hkl_t9, m_target) == 0 ? 1 : -1];
typedef char hkl_off9_m_stepsLeft[offsetof(hkl_t9, m_stepsLeft) == 4 ? 1 : -1];
typedef char hkl_off9_m_stepLimit[offsetof(hkl_t9, m_stepLimit) == 8 ? 1 : -1];
typedef char hkl_off9_m_costs[offsetof(hkl_t9, m_costs) == 12 ? 1 : -1];
typedef char hkl_off9_m_unit[offsetof(hkl_t9, m_unit) == 60 ? 1 : -1];
typedef char hkl_off9_m_jumpPoint[offsetof(hkl_t9, m_jumpPoint) == 64 ? 1 : -1];
typedef char hkl_off9_m_mainState[offsetof(hkl_t9, m_mainState) == 72 ? 1 : -1];
typedef char hkl_off9_m_finalizerState[offsetof(hkl_t9, m_finalizerState) == 80 ? 1 : -1];
typedef char hkl_off9_m_memory[offsetof(hkl_t9, m_memory) == 88 ? 1 : -1];
typedef char hkl_off9_m_phase[offsetof(hkl_t9, m_phase) == 96 ? 1 : -1];
typedef char hkl_off9_m_resumeStack[offsetof(hkl_t9, m_resumeStack) == 104 ? 1 : -1];
typedef char hkl_off9_m_greyStack[offsetof(hkl_t9, m_greyStack) == 120 ? 1 : -1];
typedef char hkl_off9_m_remarkStack[offsetof(hkl_t9, m_remarkStack) == 144 ? 1 : -1];
typedef char hkl_off9_m_weakStack[offsetof(hkl_t9, m_weakStack) == 168 ? 1 : -1];
typedef char hkl_off9_m_finalizing[offsetof(hkl_t9, m_finalizing) == 184 ? 1 : -1];
typedef char hkl_off9_m_safeTableValue[offsetof(hkl_t9, m_safeTableValue) == 192 ? 1 : -1];
typedef char hkl_off9_m_startOfStateStackList[offsetof(hkl_t9, m_startOfStateStackList) == 208 ? 1 : -1];
typedef char hkl_off9_m_endOfStateStackList[offsetof(hkl_t9, m_endOfStateStackList) == 216 ? 1 : -1];
typedef char hkl_off9_m_currentState[offsetof(hkl_t9, m_currentState) == 224 ? 1 : -1];
typedef char hkl_off9_m_safeValue[offsetof(hkl_t9, m_safeValue) == 232 ? 1 : -1];
typedef char hkl_off9_m_compiler[offsetof(hkl_t9, m_compiler) == 248 ? 1 : -1];
typedef char hkl_off9_m_bytecodeReader[offsetof(hkl_t9, m_bytecodeReader) == 256 ? 1 : -1];
typedef char hkl_off9_m_bytecodeWriter[offsetof(hkl_t9, m_bytecodeWriter) == 264 ? 1 : -1];
typedef char hkl_off9_m_pauseMultiplier[offsetof(hkl_t9, m_pauseMultiplier) == 272 ? 1 : -1];
typedef char hkl_off9_m_stepMultiplier[offsetof(hkl_t9, m_stepMultiplier) == 276 ? 1 : -1];
typedef char hkl_off9_m_stopped[offsetof(hkl_t9, m_stopped) == 280 ? 1 : -1];
typedef char hkl_off9_m_gcPolicy[offsetof(hkl_t9, m_gcPolicy) == 288 ? 1 : -1];
typedef char hkl_off9_m_pauseTriggerMemoryUsage[offsetof(hkl_t9, m_pauseTriggerMemoryUsage) == 296 ? 1 : -1];
typedef char hkl_off9_m_stepTriggerCountdown[offsetof(hkl_t9, m_stepTriggerCountdown) == 304 ? 1 : -1];
typedef char hkl_off9_m_stringTableIndex[offsetof(hkl_t9, m_stringTableIndex) == 308 ? 1 : -1];
typedef char hkl_off9_m_stringTableSize[offsetof(hkl_t9, m_stringTableSize) == 312 ? 1 : -1];
typedef char hkl_off9_m_lastBlackUD[offsetof(hkl_t9, m_lastBlackUD) == 320 ? 1 : -1];
typedef char hkl_off9_m_activeUD[offsetof(hkl_t9, m_activeUD) == 328 ? 1 : -1];
typedef hkbInternal::hks::HksGcWeights hkl_t10;
typedef char hkl_size10[sizeof(hkl_t10) == 48 ? 1 : -1];
typedef char hkl_off10_m_removeString[offsetof(hkl_t10, m_removeString) == 0 ? 1 : -1];
typedef char hkl_off10_m_finalizeUserdataNoMM[offsetof(hkl_t10, m_finalizeUserdataNoMM) == 4 ? 1 : -1];
typedef char hkl_off10_m_finalizeUserdataGcMM[offsetof(hkl_t10, m_finalizeUserdataGcMM) == 8 ? 1 : -1];
typedef char hkl_off10_m_cleanCoroutine[offsetof(hkl_t10, m_cleanCoroutine) == 12 ? 1 : -1];
typedef char hkl_off10_m_removeWeak[offsetof(hkl_t10, m_removeWeak) == 16 ? 1 : -1];
typedef char hkl_off10_m_markObject[offsetof(hkl_t10, m_markObject) == 20 ? 1 : -1];
typedef char hkl_off10_m_traverseString[offsetof(hkl_t10, m_traverseString) == 24 ? 1 : -1];
typedef char hkl_off10_m_traverseUserdata[offsetof(hkl_t10, m_traverseUserdata) == 28 ? 1 : -1];
typedef char hkl_off10_m_traverseCoroutine[offsetof(hkl_t10, m_traverseCoroutine) == 32 ? 1 : -1];
typedef char hkl_off10_m_traverseWeakTable[offsetof(hkl_t10, m_traverseWeakTable) == 36 ? 1 : -1];
typedef char hkl_off10_m_freeChunk[offsetof(hkl_t10, m_freeChunk) == 40 ? 1 : -1];
typedef char hkl_off10_m_sweepTraverse[offsetof(hkl_t10, m_sweepTraverse) == 44 ? 1 : -1];
typedef hkbInternal::hks::GarbageCollector::ResumeStack hkl_t11;
typedef char hkl_size11[sizeof(hkl_t11) == 16 ? 1 : -1];
typedef char hkl_off11_m_storage[offsetof(hkl_t11, m_storage) == 0 ? 1 : -1];
typedef char hkl_off11_m_numEntries[offsetof(hkl_t11, m_numEntries) == 8 ? 1 : -1];
typedef char hkl_off11_m_numAllocated[offsetof(hkl_t11, m_numAllocated) == 12 ? 1 : -1];
typedef hkbInternal::hks::GarbageCollector::GreyStack hkl_t12;
typedef char hkl_size12[sizeof(hkl_t12) == 24 ? 1 : -1];
typedef char hkl_off12_m_storage[offsetof(hkl_t12, m_storage) == 0 ? 1 : -1];
typedef char hkl_off12_m_numEntries[offsetof(hkl_t12, m_numEntries) == 8 ? 1 : -1];
typedef char hkl_off12_m_numAllocated[offsetof(hkl_t12, m_numAllocated) == 16 ? 1 : -1];
typedef hkbInternal::hks::GarbageCollector::RemarkStack hkl_t13;
typedef char hkl_size13[sizeof(hkl_t13) == 24 ? 1 : -1];
typedef char hkl_off13_m_storage[offsetof(hkl_t13, m_storage) == 0 ? 1 : -1];
typedef char hkl_off13_m_numAllocated[offsetof(hkl_t13, m_numAllocated) == 8 ? 1 : -1];
typedef char hkl_off13_m_numEntries[offsetof(hkl_t13, m_numEntries) == 16 ? 1 : -1];
typedef hkbInternal::hks::GarbageCollector::WeakStack hkl_t14;
typedef char hkl_size14[sizeof(hkl_t14) == 16 ? 1 : -1];
typedef char hkl_off14_m_storage[offsetof(hkl_t14, m_storage) == 0 ? 1 : -1];
typedef char hkl_off14_m_numEntries[offsetof(hkl_t14, m_numEntries) == 8 ? 1 : -1];
typedef char hkl_off14_m_numAllocated[offsetof(hkl_t14, m_numAllocated) == 12 ? 1 : -1];
typedef hkbInternal::HksObject hkl_t15;
typedef char hkl_size15[sizeof(hkl_t15) == 16 ? 1 : -1];
typedef char hkl_off15_t[offsetof(hkl_t15, t) == 0 ? 1 : -1];
typedef char hkl_off15_v[offsetof(hkl_t15, v) == 8 ? 1 : -1];
typedef hkbInternal::HksValue hkl_t16;
typedef char hkl_size16[sizeof(hkl_t16) == 8 ? 1 : -1];
typedef char hkl_off16_cClosure[offsetof(hkl_t16, cClosure) == 0 ? 1 : -1];
typedef char hkl_off16_closure[offsetof(hkl_t16, closure) == 0 ? 1 : -1];
typedef char hkl_off16_userData[offsetof(hkl_t16, userData) == 0 ? 1 : -1];
typedef char hkl_off16_table[offsetof(hkl_t16, table) == 0 ? 1 : -1];
typedef char hkl_off16_tstruct[offsetof(hkl_t16, tstruct) == 0 ? 1 : -1];
typedef char hkl_off16_str[offsetof(hkl_t16, str) == 0 ? 1 : -1];
typedef char hkl_off16_thread[offsetof(hkl_t16, thread) == 0 ? 1 : -1];
typedef char hkl_off16_ptr[offsetof(hkl_t16, ptr) == 0 ? 1 : -1];
typedef char hkl_off16_number[offsetof(hkl_t16, number) == 0 ? 1 : -1];
typedef char hkl_off16_native[offsetof(hkl_t16, native) == 0 ? 1 : -1];
typedef char hkl_off16_boolean[offsetof(hkl_t16, boolean) == 0 ? 1 : -1];
typedef hkbInternal::hks::StringTable hkl_t17;
typedef char hkl_size17[sizeof(hkl_t17) == 24 ? 1 : -1];
typedef char hkl_off17_m_data[offsetof(hkl_t17, m_data) == 0 ? 1 : -1];
typedef char hkl_off17_m_count[offsetof(hkl_t17, m_count) == 8 ? 1 : -1];
typedef char hkl_off17_m_mask[offsetof(hkl_t17, m_mask) == 12 ? 1 : -1];
typedef char hkl_off17_m_pinnedStrings[offsetof(hkl_t17, m_pinnedStrings) == 16 ? 1 : -1];
typedef hkbInternal::hks::ProtoList hkl_t18;
typedef char hkl_size18[sizeof(hkl_t18) == 16 ? 1 : -1];
typedef char hkl_off18_m_protoList[offsetof(hkl_t18, m_protoList) == 0 ? 1 : -1];
typedef char hkl_off18_m_protoSize[offsetof(hkl_t18, m_protoSize) == 8 ? 1 : -1];
typedef char hkl_off18_m_protoAllocSize[offsetof(hkl_t18, m_protoAllocSize) == 10 ? 1 : -1];
typedef hkbInternal::hks::StaticStringCache hkl_t19;
typedef char hkl_size19[sizeof(hkl_t19) == 656 ? 1 : -1];
typedef char hkl_off19_m_objects[offsetof(hkl_t19, m_objects) == 0 ? 1 : -1];
typedef hkbInternal::hks::RuntimeProfileData hkl_t20;
typedef char hkl_size20[sizeof(hkl_t20) == 176 ? 1 : -1];
typedef char hkl_off20_stackDepth[offsetof(hkl_t20, stackDepth) == 0 ? 1 : -1];
typedef char hkl_off20_callbackDepth[offsetof(hkl_t20, callbackDepth) == 8 ? 1 : -1];
typedef char hkl_off20_lastTimer[offsetof(hkl_t20, lastTimer) == 16 ? 1 : -1];
typedef char hkl_off20_frameStats[offsetof(hkl_t20, frameStats) == 24 ? 1 : -1];
typedef char hkl_off20_gcStartTime[offsetof(hkl_t20, gcStartTime) == 104 ? 1 : -1];
typedef char hkl_off20_finalizerStartTime[offsetof(hkl_t20, finalizerStartTime) == 112 ? 1 : -1];
typedef char hkl_off20_compilerStartTime[offsetof(hkl_t20, compilerStartTime) == 120 ? 1 : -1];
typedef char hkl_off20_compilerStartGCTime[offsetof(hkl_t20, compilerStartGCTime) == 128 ? 1 : -1];
typedef char hkl_off20_compilerStartGCFinalizerTime[offsetof(hkl_t20, compilerStartGCFinalizerTime) == 136 ? 1 : -1];
typedef char hkl_off20_compilerCallbackStartTime[offsetof(hkl_t20, compilerCallbackStartTime) == 144 ? 1 : -1];
typedef char hkl_off20_compilerDepth[offsetof(hkl_t20, compilerDepth) == 152 ? 1 : -1];
typedef char hkl_off20_outFile[offsetof(hkl_t20, outFile) == 160 ? 1 : -1];
typedef char hkl_off20_rootState[offsetof(hkl_t20, rootState) == 168 ? 1 : -1];
typedef hkbInternal::hks::RuntimeProfileData::Stats hkl_t21;
typedef char hkl_size21[sizeof(hkl_t21) == 80 ? 1 : -1];
typedef char hkl_off21_hksTime[offsetof(hkl_t21, hksTime) == 0 ? 1 : -1];
typedef char hkl_off21_callbackTime[offsetof(hkl_t21, callbackTime) == 8 ? 1 : -1];
typedef char hkl_off21_gcTime[offsetof(hkl_t21, gcTime) == 16 ? 1 : -1];
typedef char hkl_off21_cFinalizerTime[offsetof(hkl_t21, cFinalizerTime) == 24 ? 1 : -1];
typedef char hkl_off21_compilerTime[offsetof(hkl_t21, compilerTime) == 32 ? 1 : -1];
typedef char hkl_off21_hkssTimeSamples[offsetof(hkl_t21, hkssTimeSamples) == 40 ? 1 : -1];
typedef char hkl_off21_callbackTimeSamples[offsetof(hkl_t21, callbackTimeSamples) == 44 ? 1 : -1];
typedef char hkl_off21_gcTimeSamples[offsetof(hkl_t21, gcTimeSamples) == 48 ? 1 : -1];
typedef char hkl_off21_compilerTimeSamples[offsetof(hkl_t21, compilerTimeSamples) == 52 ? 1 : -1];
typedef char hkl_off21_num_newuserdata[offsetof(hkl_t21, num_newuserdata) == 56 ? 1 : -1];
typedef char hkl_off21_num_tablerehash[offsetof(hkl_t21, num_tablerehash) == 60 ? 1 : -1];
typedef char hkl_off21_num_pushstring[offsetof(hkl_t21, num_pushstring) == 64 ? 1 : -1];
typedef char hkl_off21_num_pushcfunction[offsetof(hkl_t21, num_pushcfunction) == 68 ? 1 : -1];
typedef char hkl_off21_num_newtables[offsetof(hkl_t21, num_newtables) == 72 ? 1 : -1];
typedef hkbInternal::HksCompilerSettings hkl_t22;
typedef char hkl_size22[sizeof(hkl_t22) == 40 ? 1 : -1];
typedef char hkl_off22_m_emitStructCode[offsetof(hkl_t22, m_emitStructCode) == 0 ? 1 : -1];
typedef char hkl_off22_m_stripNames[offsetof(hkl_t22, m_stripNames) == 8 ? 1 : -1];
typedef char hkl_off22_m_emitGlobalMemoization[offsetof(hkl_t22, m_emitGlobalMemoization) == 16 ? 1 : -1];
typedef char hkl_off22__m_isHksGlobalMemoTestingMode[offsetof(hkl_t22, _m_isHksGlobalMemoTestingMode) == 20 ? 1 : -1];
typedef char hkl_off22_m_bytecodeSharingFormat[offsetof(hkl_t22, m_bytecodeSharingFormat) == 24 ? 1 : -1];
typedef char hkl_off22_m_enableIntLiterals[offsetof(hkl_t22, m_enableIntLiterals) == 28 ? 1 : -1];
typedef char hkl_off22_m_debugMap[offsetof(hkl_t22, m_debugMap) == 32 ? 1 : -1];
typedef hkbInternal::hks::CallStack hkl_t23;
typedef char hkl_size23[sizeof(hkl_t23) == 48 ? 1 : -1];
typedef char hkl_off23_m_records[offsetof(hkl_t23, m_records) == 0 ? 1 : -1];
typedef char hkl_off23_m_lastrecord[offsetof(hkl_t23, m_lastrecord) == 8 ? 1 : -1];
typedef char hkl_off23_m_current[offsetof(hkl_t23, m_current) == 16 ? 1 : -1];
typedef char hkl_off23_m_current_lua_pc[offsetof(hkl_t23, m_current_lua_pc) == 24 ? 1 : -1];
typedef char hkl_off23_m_hook_return_addr[offsetof(hkl_t23, m_hook_return_addr) == 32 ? 1 : -1];
typedef char hkl_off23_m_hook_level[offsetof(hkl_t23, m_hook_level) == 40 ? 1 : -1];
typedef hkbInternal::hks::CallStack::ActivationRecord hkl_t24;
typedef char hkl_size24[sizeof(hkl_t24) == 24 ? 1 : -1];
typedef char hkl_off24_m_base[offsetof(hkl_t24, m_base) == 0 ? 1 : -1];
typedef char hkl_off24_m_returnAddress[offsetof(hkl_t24, m_returnAddress) == 8 ? 1 : -1];
typedef char hkl_off24_m_tailCallDepth[offsetof(hkl_t24, m_tailCallDepth) == 16 ? 1 : -1];
typedef char hkl_off24_m_numVarargs[offsetof(hkl_t24, m_numVarargs) == 18 ? 1 : -1];
typedef char hkl_off24_m_numExpectedReturns[offsetof(hkl_t24, m_numExpectedReturns) == 20 ? 1 : -1];
typedef hkbInternal::hksInstruction hkl_t25;
typedef char hkl_size25[sizeof(hkl_t25) == 4 ? 1 : -1];
typedef char hkl_off25_code[offsetof(hkl_t25, code) == 0 ? 1 : -1];
typedef hkbInternal::hks::ApiStack hkl_t26;
typedef char hkl_size26[sizeof(hkl_t26) == 32 ? 1 : -1];
typedef char hkl_off26_top[offsetof(hkl_t26, top) == 0 ? 1 : -1];
typedef char hkl_off26_base[offsetof(hkl_t26, base) == 8 ? 1 : -1];
typedef char hkl_off26_alloc_top[offsetof(hkl_t26, alloc_top) == 16 ? 1 : -1];
typedef char hkl_off26_bottom[offsetof(hkl_t26, bottom) == 24 ? 1 : -1];
typedef hkbInternal::hks::UpValue hkl_t27;
typedef char hkl_size27[sizeof(hkl_t27) == 48 ? 1 : -1];
typedef char hkl_off27_m_storage[offsetof(hkl_t27, m_storage) == 16 ? 1 : -1];
typedef char hkl_off27_loc[offsetof(hkl_t27, loc) == 32 ? 1 : -1];
typedef char hkl_off27_m_next[offsetof(hkl_t27, m_next) == 40 ? 1 : -1];
typedef hkbInternal::hks::cclosure hkl_t28;
typedef char hkl_size28[sizeof(hkl_t28) == 64 ? 1 : -1];
typedef char hkl_off28_m_function[offsetof(hkl_t28, m_function) == 16 ? 1 : -1];
typedef char hkl_off28_m_env[offsetof(hkl_t28, m_env) == 24 ? 1 : -1];
typedef char hkl_off28_m_numUpvalues[offsetof(hkl_t28, m_numUpvalues) == 32 ? 1 : -1];
typedef char hkl_off28_m_flags[offsetof(hkl_t28, m_flags) == 34 ? 1 : -1];
typedef char hkl_off28_m_name[offsetof(hkl_t28, m_name) == 40 ? 1 : -1];
typedef char hkl_off28_m_upvalues[offsetof(hkl_t28, m_upvalues) == 48 ? 1 : -1];
typedef hkbInternal::hks::HksClosure hkl_t29;
typedef char hkl_size29[sizeof(hkl_t29) == 64 ? 1 : -1];
typedef char hkl_off29_m_method[offsetof(hkl_t29, m_method) == 16 ? 1 : -1];
typedef char hkl_off29_m_env[offsetof(hkl_t29, m_env) == 24 ? 1 : -1];
typedef char hkl_off29_m_mayHaveUpvalues[offsetof(hkl_t29, m_mayHaveUpvalues) == 32 ? 1 : -1];
typedef char hkl_off29_m_cache[offsetof(hkl_t29, m_cache) == 33 ? 1 : -1];
typedef char hkl_off29_m_upvalues[offsetof(hkl_t29, m_upvalues) == 56 ? 1 : -1];
typedef hkbInternal::hks::HksClosure::MethodCache hkl_t30;
typedef char hkl_size30[sizeof(hkl_t30) == 20 ? 1 : -1];
typedef char hkl_off30_consts[offsetof(hkl_t30, consts) == 0 ? 1 : -1];
typedef char hkl_off30_inst[offsetof(hkl_t30, inst) == 8 ? 1 : -1];
typedef char hkl_off30_m_numRegisters[offsetof(hkl_t30, m_numRegisters) == 16 ? 1 : -1];
typedef char hkl_off30_m_flags[offsetof(hkl_t30, m_flags) == 18 ? 1 : -1];
typedef char hkl_off30_num_params[offsetof(hkl_t30, num_params) == 19 ? 1 : -1];
typedef hkbInternal::hks::UserData hkl_t31;
typedef char hkl_size31[sizeof(hkl_t31) == 40 ? 1 : -1];
typedef char hkl_off31_m_env[offsetof(hkl_t31, m_env) == 16 ? 1 : -1];
typedef char hkl_off31_m_meta[offsetof(hkl_t31, m_meta) == 24 ? 1 : -1];
typedef char hkl_off31_m_data[offsetof(hkl_t31, m_data) == 32 ? 1 : -1];
typedef hkbInternal::hks::HashTable hkl_t32;
typedef char hkl_size32[sizeof(hkl_t32) == 72 ? 1 : -1];
typedef char hkl_off32_m_meta[offsetof(hkl_t32, m_meta) == 16 ? 1 : -1];
typedef char hkl_off32_m_version[offsetof(hkl_t32, m_version) == 24 ? 1 : -1];
typedef char hkl_off32_m_mask[offsetof(hkl_t32, m_mask) == 28 ? 1 : -1];
typedef char hkl_off32_m_hashPart[offsetof(hkl_t32, m_hashPart) == 32 ? 1 : -1];
typedef char hkl_off32_m_arrayPart[offsetof(hkl_t32, m_arrayPart) == 40 ? 1 : -1];
typedef char hkl_off32_m_arraySize[offsetof(hkl_t32, m_arraySize) == 48 ? 1 : -1];
typedef char hkl_off32_m_freeNode[offsetof(hkl_t32, m_freeNode) == 56 ? 1 : -1];
typedef char hkl_off32_m_lastNode[offsetof(hkl_t32, m_lastNode) == 64 ? 1 : -1];
typedef hkbInternal::hks::StructInst hkl_t33;
typedef char hkl_size33[sizeof(hkl_t33) == 32 ? 1 : -1];
typedef char hkl_off33_m_slotStorage[offsetof(hkl_t33, m_slotStorage) == 16 ? 1 : -1];
typedef hkbInternal::hks::CallSite hkl_t34;
typedef char hkl_size34[sizeof(hkl_t34) == 272 ? 1 : -1];
typedef char hkl_off34_m_jumpBuffer[offsetof(hkl_t34, m_jumpBuffer) == 0 ? 1 : -1];
typedef char hkl_off34_m_prev[offsetof(hkl_t34, m_prev) == 256 ? 1 : -1];
typedef hkbInternal::hks::DebugHook hkl_t35;
typedef char hkl_size35[sizeof(hkl_t35) == 32 ? 1 : -1];
typedef char hkl_off35_m_callback[offsetof(hkl_t35, m_callback) == 0 ? 1 : -1];
typedef char hkl_off35_m_mask[offsetof(hkl_t35, m_mask) == 8 ? 1 : -1];
typedef char hkl_off35_m_count[offsetof(hkl_t35, m_count) == 12 ? 1 : -1];
typedef char hkl_off35_m_counter[offsetof(hkl_t35, m_counter) == 16 ? 1 : -1];
typedef char hkl_off35_m_inuse[offsetof(hkl_t35, m_inuse) == 20 ? 1 : -1];
typedef char hkl_off35_m_prevPC[offsetof(hkl_t35, m_prevPC) == 24 ? 1 : -1];
typedef hkbInternal::hks::BytecodeReader hkl_t36;
typedef char hkl_size36[sizeof(hkl_t36) == 144 ? 1 : -1];
typedef char hkl_off36_m_state[offsetof(hkl_t36, m_state) == 0 ? 1 : -1];
typedef char hkl_off36_m_next[offsetof(hkl_t36, m_next) == 8 ? 1 : -1];
typedef char hkl_off36_m_reader[offsetof(hkl_t36, m_reader) == 16 ? 1 : -1];
typedef char hkl_off36_m_ccallDepth[offsetof(hkl_t36, m_ccallDepth) == 104 ? 1 : -1];
typedef char hkl_off36_m_chunkName[offsetof(hkl_t36, m_chunkName) == 112 ? 1 : -1];
typedef char hkl_off36_m_method[offsetof(hkl_t36, m_method) == 120 ? 1 : -1];
typedef char hkl_off36_m_compilerSettings[offsetof(hkl_t36, m_compilerSettings) == 128 ? 1 : -1];
typedef char hkl_off36_m_formatVersion[offsetof(hkl_t36, m_formatVersion) == 136 ? 1 : -1];
typedef char hkl_off36_m_prototypesDataPlace[offsetof(hkl_t36, m_prototypesDataPlace) == 140 ? 1 : -1];
typedef hkbInternal::hks::BytecodeReader::Reader hkl_t37;
typedef char hkl_size37[sizeof(hkl_t37) == 88 ? 1 : -1];
typedef char hkl_off37_m_owner[offsetof(hkl_t37, m_owner) == 0 ? 1 : -1];
typedef char hkl_off37_m_state[offsetof(hkl_t37, m_state) == 8 ? 1 : -1];
typedef char hkl_off37_m_reader[offsetof(hkl_t37, m_reader) == 16 ? 1 : -1];
typedef char hkl_off37_m_readerData[offsetof(hkl_t37, m_readerData) == 24 ? 1 : -1];
typedef char hkl_off37_m_bytesRemaining[offsetof(hkl_t37, m_bytesRemaining) == 32 ? 1 : -1];
typedef char hkl_off37_m_bufferPos[offsetof(hkl_t37, m_bufferPos) == 40 ? 1 : -1];
typedef char hkl_off37_m_streamState[offsetof(hkl_t37, m_streamState) == 48 ? 1 : -1];
typedef char hkl_off37_m_endianSwap[offsetof(hkl_t37, m_endianSwap) == 52 ? 1 : -1];
typedef char hkl_off37_m_sizeTSize[offsetof(hkl_t37, m_sizeTSize) == 56 ? 1 : -1];
typedef char hkl_off37_m_stringbuffer[offsetof(hkl_t37, m_stringbuffer) == 64 ? 1 : -1];
typedef char hkl_off37_m_stringbuffersize[offsetof(hkl_t37, m_stringbuffersize) == 72 ? 1 : -1];
typedef char hkl_off37_m_offset[offsetof(hkl_t37, m_offset) == 80 ? 1 : -1];
typedef hkbInternal::hks::Method hkl_t38;
typedef char hkl_size38[sizeof(hkl_t38) == 80 ? 1 : -1];
typedef char hkl_off38_num_upvals[offsetof(hkl_t38, num_upvals) == 16 ? 1 : -1];
typedef char hkl_off38_m_numRegisters[offsetof(hkl_t38, m_numRegisters) == 18 ? 1 : -1];
typedef char hkl_off38_num_params[offsetof(hkl_t38, num_params) == 20 ? 1 : -1];
typedef char hkl_off38_m_flags[offsetof(hkl_t38, m_flags) == 21 ? 1 : -1];
typedef char hkl_off38_instructions[offsetof(hkl_t38, instructions) == 24 ? 1 : -1];
typedef char hkl_off38_constants[offsetof(hkl_t38, constants) == 40 ? 1 : -1];
typedef char hkl_off38_children[offsetof(hkl_t38, children) == 56 ? 1 : -1];
typedef char hkl_off38_m_debug[offsetof(hkl_t38, m_debug) == 72 ? 1 : -1];


namespace hkbInternal { namespace hks {
struct ReaderAccess
{
    static inline int callReadVars(BytecodeReader::Reader* self, char* destination, unsigned __int64 size, unsigned __int64 align)
    {
        return self->readVars(destination, size, align);
    }
};

// @f4-second-body 0x141a46500
template <int allowEof>
int BytecodeReader::Reader::readBytes(char* destination, unsigned __int64 size)
{
    if (m_bytesRemaining >= size)
    {
        memcpy(destination, m_bufferPos, size);
        m_bytesRemaining -= size;
        m_bufferPos += size;
        m_offset += size;
        return 1;
    }
    if (size)
    {
        while (true)
        {
            unsigned __int64 chunk = m_bytesRemaining;
            if (chunk)
            {
                if (chunk > size)
                    chunk = size;
                memcpy(destination, m_bufferPos, chunk);
                m_bytesRemaining -= chunk;
                m_bufferPos += chunk;
                m_offset += chunk;
                destination += chunk;
                size -= chunk;
                if (!size)
                    break;
            }
            getMore();
            if (m_streamState == 1)
            {
                signalError("unexpected end");
                return 0;
            }
            if (!size)
                break;
        }
    }
    return 1;
}

// @f4-second-body 0x141a1ae60
int BytecodeReader::Reader::readVars(char* destination, unsigned __int64 byteCount, unsigned __int64 varSize)
{
    if (readBytes<1>(destination, byteCount))
    {
        if (m_endianSwap)
        {
            switch (varSize)
            {
            case 1:
                break;
            case 2:
                for (unsigned __int64 i = 0; i < byteCount; i += 2, destination += 2)
                {
                    char t = destination[0]; destination[0] = destination[1]; destination[1] = t;
                }
                break;
            case 4:
                for (unsigned __int64 i = 0; i < byteCount; i += 4, destination += 4)
                {
                    char t = destination[0]; destination[0] = destination[3]; destination[3] = t;
                    t = destination[1]; destination[1] = destination[2]; destination[2] = t;
                }
                break;
            case 8:
                for (unsigned __int64 i = 0; i < byteCount; i += 8, destination += 8)
                {
                    char t = destination[0]; destination[0] = destination[7]; destination[7] = t;
                    t = destination[1]; destination[1] = destination[6]; destination[6] = t;
                    t = destination[2]; destination[2] = destination[5]; destination[5] = t;
                    t = destination[3]; destination[3] = destination[4]; destination[4] = t;
                }
                break;
            default:
                signalError("bad size");
                return 0;
            }
        }
        return 1;
    }
    return 0;
}
// @f4-second-body 0x141a1b000
int BytecodeReader::Reader::readSize(unsigned __int64& destination)
{
    if (m_sizeTSize == 4)
    {
        unsigned int tmp;
        int ret = readVars((char*)&tmp, 4, 4);
        destination = tmp;
        return ret;
    }
    else
    {
        unsigned __int64 tmp;
        int ret = readVars((char*)&tmp, m_sizeTSize, m_sizeTSize);
        destination = tmp;
        return ret;
    }
}

// @f4-second-body 0x141a1b080
int BytecodeReader::Reader::readString(InternString*& destination)
{
    unsigned __int64 len;
    int ok = readSize(len);
    if (ok && len == 0)
    {
        destination = 0;
        return 1;
    }
    if (len > m_stringbuffersize)
    {
        if (m_stringbuffer)
            m_state->m_global->m_memory.release(m_stringbuffer, m_stringbuffersize, (AllocTypes)12);
        m_stringbuffersize = len + 16;
        m_stringbuffer = (char*)getMemoryNoHeader(m_state, m_stringbuffersize, (AllocTypes)12);
    }
    if (ok)
    {
        ok = ok && readBytes<1>(m_stringbuffer, len);
        if (ok)
            destination = m_state->m_global->m_stringTable.internPinned(m_state, m_stringbuffer, len - 1);
    }
    return ok;
}
}}

// @f4-second-body 0x141a1afc0
extern "C" int hkbInternal_hks_BytecodeReader_Reader_readInt(hkbInternal::hks::BytecodeReader::Reader* self, int& destination)
{
    return hkbInternal::hks::ReaderAccess::callReadVars(self, (char*)&destination, 4, 4);
}

namespace hkbInternal {


static inline HksObject* hks_index2addr(lua_State* s, int index)
{
    if (index > -10000)
    {
        if (index > 0)
            return s->m_apistack.base + index - 1;
        else
            return s->m_apistack.top + index;
    }
    else if (index == -10000)
    {
        return &s->m_global->m_registry;
    }
    else if (index == -10002)
    {
        return &s->globals;
    }
    else if (index == -10001)
    {
        hks::HashTable* env = s->m_apistack.base[-1].v.cClosure->m_env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v.table = env;
        return &s->m_cEnv;
    }
    else
    {
        int n = -10003 - index;
        return &s->m_apistack.base[-1].v.cClosure->m_upvalues[n];
    }
}

static inline void hks_rawget(lua_State* s, int index)
{
    HksObject* t = hks_index2addr(s, index);
    hks_obj_rawget(s, t, s->m_apistack.top - 1, s->m_apistack.top - 1);
}

static inline void hks_rawset(lua_State* s, int index)
{
    HksObject* t = hks_index2addr(s, index);
    hks_obj_rawset(s, t, s->m_apistack.top - 2, s->m_apistack.top - 1);
    s->m_apistack.top -= 2;
}

static inline void* hks_touserdata(lua_State* s, int index)
{
    const HksObject* o = hks_index2addr(s, index);
    if (o < s->m_apistack.base)
        return 0;
    if ((o->t & 0xf) == 7)
        return o->v.userData->m_data;
    if ((o->t & 0xf) == 2)
        return o->v.ptr;
    return 0;
}

static __forceinline const void* hks_topointer(lua_State* s, int index)
{
    const HksObject* o = hks_index2addr(s, index);
    if (o < s->m_apistack.base)
        return 0;
    int type = (int)(o->t & 0xf);
    switch (type)
    {
    case 2:
    case 7:
        if (type == 7)
            return o->v.userData->m_data;
        else if (type == 2)
            return o->v.ptr;
        else
            return 0;
    case 5:
    case 8:
    case 9:
    case 10:
    case 12:
        return o->v.ptr;
    default:
        return 0;
    }
}

static inline void hks_pushboolean(lua_State* s, int b)
{
    HksObject* top = s->m_apistack.top;
    top->v.boolean = b;
    top->t = 1;
    s->m_apistack.top = top + 1;
}

static inline const void* hks_topointer_obj(lua_State* s, int index)
{
    const HksObject* o = hks_index2addr(s, index);
    if (o < s->m_apistack.base)
        return 0;
    return hkbInternal_hks_obj_topointer(o);
}

static inline void hks_pushnil(lua_State* s)
{
    HksObject* top = s->m_apistack.top;
    top->t = 0;
    s->m_apistack.top = top + 1;
}

static inline void hks_pushlightuserdata(lua_State* s, void* p)
{
    HksObject* top = s->m_apistack.top;
    top->v.ptr = p;
    top->t = 2;
    s->m_apistack.top = top + 1;
}

static inline void hks_pushobject(lua_State* s, const HksObject& o)
{
    HksObject* top = s->m_apistack.top;
    *top = o;
    s->m_apistack.top = top + 1;
}

static inline void hks_pushvalue(lua_State* s, int index)
{
    const HksObject* o = hks_index2addr(s, index);
    HksObject* top = s->m_apistack.top;
    *top = *o;
    s->m_apistack.top = top + 1;
}


static inline void* hks_realloc_proto_list(lua_State* s, hks::StructProto**& oldList, unsigned short& allocSize, hks::AllocTypes allocType)
{
    void* newList = hks::getMemoryNoHeader(s, allocSize * 2 * sizeof(hks::StructProto*), allocType);
    memcpy(newList, oldList, allocSize * sizeof(hks::StructProto*));
    s->m_global->m_memory.release(oldList, allocSize * sizeof(hks::StructProto*), allocType);
    return newList;
}

static inline void hks_checkstack(lua_State* s, int extra)
{
    if (s->m_apistack.top + extra > s->m_apistack.alloc_top)
        s->m_callStack.growApiStack(s, extra);
}

static inline void hks_settop(lua_State* s, int idx)
{
    if (idx >= 0)
    {
        HksObject* newTop = s->m_apistack.base + idx;
        while (s->m_apistack.top < newTop)
        {
            s->m_apistack.top->t = 0;
            s->m_apistack.top++;
        }
        s->m_apistack.top = newTop;
    }
    else
    {
        s->m_apistack.top += idx + 1;
    }
}

static inline void hks_pop(lua_State* s, int n)
{
    hks_settop(s, -(n) - 1);
}

// src: PC_PDB_2019 0x141a0c880
extern const char str_Header_mismatch_when_loading_prototype_d[];
extern const char str_Too_many_structures_defined[];

int hks::StructProto::undumpPrototypes(lua_State* s, int storagePlace, hks::BytecodeReader* bytecodeReader)
{
    hks_checkstack(s, 10);

    hks::BytecodeReader::Reader* reader = &bytecodeReader->m_reader;

    int format = 0;
    if (hkbInternal_hks_BytecodeReader_Reader_readInt(reader, format))
    {
        int success = 1;
        if (format != 1)
        {
            hksi_lua_pushlstring(s, str_Header_mismatch_when_loading_prototype_d, 51);
            return 0;
        }

        while (success)
        {
            hks::InternString* protoName = 0;
            success = success && reader->readString(protoName);
            if (!protoName)
                break;

            StructProto* proto;
            unsigned __int64 protoIndex = 0;
            success = success && reader->readSize(protoIndex);
            int protoHasMeta = 0;
            success = success && hkbInternal_hks_BytecodeReader_Reader_readInt(reader, protoHasMeta);
            int protoHasBacking = 0;
            success = success && hkbInternal_hks_BytecodeReader_Reader_readInt(reader, protoHasBacking);
            unsigned __int64 protoSlotsSize = 0;
            success = success && reader->readSize(protoSlotsSize);
            if (!success)
                return 0;

            hks_pushlightuserdata(s, (void*)protoIndex);
            unsigned __int64 size = sizeof(StructProto) - sizeof(StructSlot) + protoSlotsSize * sizeof(StructSlot);
            proto = (StructProto*)hksi_lua_newuserdata(s, size);
            hksi_lua_rawset(s, storagePlace);

            memset(proto, 0, size);

            proto->m_protoIndex = (unsigned short)protoIndex;
            proto->m_hasMeta = protoHasMeta;
            proto->m_name = protoName;
            proto->m_slotsSize = protoSlotsSize;
            proto->m_hasBacking = protoHasBacking;

            for (unsigned __int64 i = 0; i < protoSlotsSize; ++i)
            {
                StructSlot& slot = proto->m_slots[i];
                success = success && reader->readString(slot.m_name);
                unsigned __int64 slotIndex = 0;
                success = success && reader->readSize(slotIndex);
                slot.m_protoIndex = (unsigned short)slotIndex;
                int slotType = 0;
                success = success && hkbInternal_hks_BytecodeReader_Reader_readInt(reader, slotType);
                slot.m_type = (unsigned char)slotType;
                int specialSlot = 0;
                success = success && hkbInternal_hks_BytecodeReader_Reader_readInt(reader, specialSlot);
                slot.m_specialSlot = (StructSlotType)specialSlot;
                slot.m_slotIndex = (unsigned char)i;
                unsigned __int64 slotPosIndex = 0;
                success = success && reader->readSize(slotPosIndex);
                slot.m_slotPosIndex = (unsigned char)slotPosIndex;
            }
        }

    if (!success)
        return success;

    hks_pushnil(s);
    if (hksi_lua_next(s, storagePlace))
    {
        do
        {
        const StructProto* loadedProto = (const StructProto*)hks_topointer(s, -1);
        const StructProto* vmProto = StructUtil::findProto(s, loadedProto->m_name);
        if (!isEqualForLoading(s, storagePlace, vmProto, loadedProto))
            return 0;
        hks_pop(s, 1);
        } while (hksi_lua_next(s, storagePlace));
    }

    {
        HksGlobal* global = s->m_global;
        unsigned short protoListSize = global->m_protoList.m_protoSize;
        hks::HashTable* protoTable = global->m_structProtoByName;
        hks_pushnil(s);
        if (hksi_lua_next(s, storagePlace))
        {
            unsigned short nextProtoIndex = protoListSize + 1;
            do
            {
                HksObject* top = s->m_apistack.top;
                HksObject* base = s->m_apistack.base;
                const void* oldPtr = (top - 2 < base ? 0 : hkbInternal_hks_obj_topointer(top - 2));
                unsigned short oldIndex = (unsigned short)(unsigned __int64)oldPtr;
            StructProto* loadedProto = (StructProto*)(top - 1 < base ? 0 : hkbInternal_hks_obj_topointer(top - 1));
            const StructProto* vmProto = StructUtil::findProto(s, loadedProto->m_name);
            if (vmProto)
            {
                HksObject tableObj;
                tableObj.v.table = protoTable;
                tableObj.t = 5;
                hks_pushobject(s, tableObj);
                hks_pushlightuserdata(s, (void*)(unsigned __int64)oldIndex);
                HksObject strObj;
                strObj.v.str = vmProto->m_name;
                strObj.t = 4;
                hks_pushobject(s, strObj);
                hks_obj_rawget(s, s->m_apistack.top - 3, s->m_apistack.top - 1, s->m_apistack.top - 1);
                hks_obj_rawset(s, s->m_apistack.top - 3, s->m_apistack.top - 2, s->m_apistack.top - 1);
                hks_pop(s, 3);
                loadedProto->m_protoIndex = vmProto->m_protoIndex;
            }
            else
            {
                if (nextProtoIndex >= 1024)
                {
                    hksi_lua_pushlstring(s, str_Too_many_structures_defined, 28);
                    return 0;
                }
                if (global->m_protoList.m_protoAllocSize == protoListSize)
                {
                    StructProto** nl = (StructProto**)hks_realloc_proto_list(s, global->m_protoList.m_protoList, global->m_protoList.m_protoAllocSize, (hks::AllocTypes)19);
                    global->m_protoList.m_protoAllocSize *= 2;
                    global->m_protoList.m_protoList = nl;
                }
                unsigned __int64 size = sizeof(StructProto) + (loadedProto->m_slotsSize - 1) * sizeof(StructSlot);
                StructProto* newProto = (StructProto*)hksi_lua_newuserdata(s, size);
                memcpy(newProto, loadedProto, size);
                newProto->m_protoIndex = nextProtoIndex;
                HksObject tableObj;
                tableObj.v.table = protoTable;
                tableObj.t = 5;
                hks_pushobject(s, tableObj);
                hks_pushlightuserdata(s, (void*)(unsigned __int64)oldIndex);
                hks_pushvalue(s, -3);
                hks_obj_rawset(s, s->m_apistack.top - 3, s->m_apistack.top - 2, s->m_apistack.top - 1);
                hks_pop(s, 4);
                global->m_protoList.m_protoList[protoListSize] = newProto;
                loadedProto->m_protoIndex = nextProtoIndex;
                ++protoListSize; ++nextProtoIndex;
            }
            hks_pop(s, 1);
            } while (hksi_lua_next(s, storagePlace));
        }

        {
            HksGlobal* g = s->m_global;
            hks_pushnil(s);
            while (hksi_lua_next(s, storagePlace))
            {
                const StructProto* loadedProto = (const StructProto*)hks_topointer_obj(s, -1);
                unsigned short idx = loadedProto->m_protoIndex;
                if (idx - 1 >= g->m_protoList.m_protoSize)
                {
                    StructProto* vmProto = g->m_protoList.m_protoList[idx - 1];
                    for (unsigned __int64 i = 0; i < vmProto->m_slotsSize; ++i)
                    {
                        StructSlot& slot = vmProto->m_slots[i];
                        if (slot.m_type == 12)
                        {
                            hks_pushlightuserdata(s, (void*)(unsigned __int64)slot.m_protoIndex);
                            hks_rawget(s, storagePlace);
                            HksObject* top = s->m_apistack.top;
                            const StructProto* p = (const StructProto*)(top - 1 < s->m_apistack.base ? 0 : hkbInternal_hks_obj_topointer(top - 1));
                            s->m_apistack.top = top - 1;
                            slot.m_protoIndex = p->m_protoIndex;
                        }
                    }
                }
                hks_pop(s, 1);
            }
        }

        hks_pushnil(s);
        while (hksi_lua_next(s, storagePlace))
        {
            const StructProto* proto = (const StructProto*)hks_topointer(s, -1);
            hks_pushvalue(s, -2);
            hks_pushlightuserdata(s, (void*)(unsigned __int64)proto->m_protoIndex);
            hks_rawset(s, storagePlace);
            hks_pop(s, 1);
        }

        {
            HksObject tableObj;
            tableObj.v.table = s->m_global->m_structProtoByName;
            tableObj.t = 5;
            hks_pushobject(s, tableObj);
            int tableIndex = (int)(s->m_apistack.top - s->m_apistack.base);
            hks_pushnil(s);
            while (hksi_lua_next(s, storagePlace))
            {
                void* key = hks_touserdata(s, -2);
                unsigned short idx = (unsigned short)(unsigned __int64)key;
                hks_pushlightuserdata(s, (void*)(unsigned __int64)idx);
                hks_rawget(s, tableIndex);
                const StructProto* p = (const StructProto*)hks_topointer(s, -1);
                InternString* name = p->m_name;
                HksObject strObj;
                strObj.v.str = name;
                strObj.t = 4;
                hks_pushobject(s, strObj);
                hks_pushboolean(s, 1);
                hks_rawset(s, tableIndex);
                hks_pop(s, 2);
            }
            hks_pop(s, 1);
        }

        HksGlobal* g2 = s->m_global;
        {
            HksObject tableObj;
            tableObj.v.table = g2->m_structProtoByName;
            tableObj.t = 5;
            hks::ApiStack& st = s->m_apistack;
            HksObject* top = st.top;
            *top = tableObj;
            st.top = top + 1;
            int tableIndex = (int)(st.top - st.base);
            HksObject* top2 = st.top;
            top2->t = 0;
            st.top = top2 + 1;
            while (hksi_lua_next(s, storagePlace))
            {
                const void* key = hks_topointer(s, -2);
                unsigned short idx = (unsigned short)(unsigned __int64)key;
                hks_pushlightuserdata(s, (void*)(unsigned __int64)idx);
                hks_rawget(s, tableIndex);
                hks_pushlightuserdata(s, (void*)(unsigned __int64)idx);
                hks_pushnil(s);
                hks_rawset(s, tableIndex);
                const StructProto* p = (const StructProto*)hks_topointer(s, -1);
                InternString* name = p->m_name;
                HksObject strObj;
                strObj.v.str = name;
                strObj.t = 4;
                hks_pushobject(s, strObj);
                hks_pushvalue(s, -2);
                hks_rawset(s, tableIndex);
                hks_pop(s, 2);
            }
        }
        g2->m_protoList.m_protoSize = protoListSize;
        hks_pop(s, 1);
    }
        return 1;
    }
    return 0;
}

}
