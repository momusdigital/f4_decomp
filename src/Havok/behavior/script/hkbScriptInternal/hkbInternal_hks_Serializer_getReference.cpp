// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkbInternal::hks::Serializer::getReference (0x141a34330, 145 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?getReference@Serializer@hks@hkbInternal@@AEBA_KXZ
// signature:  private: unsigned __int64 __cdecl hkbInternal::hks::Serializer::getReference(void)const
// params:     (none)
// locals:     (none)  (names only: the PDB facts carry no local types)
// inlined:    (none recorded)
// callee:     0x141a0b8c0 hkbInternal::hks_obj_rawget
// lines:      12 statement groups from the dev PDB line table (1.10.155 rva 0x1a34320, identical)
//   +0x00..+0x05 serializer.cpp:638  2 ins  INLINED from serializer.cpp
//   +0x06..+0x26 serializer.cpp:639  9 ins  INLINED from serializer.cpp
//   +0x27..+0x41 serializer.cpp:640  7 ins  calls ?hks_obj_rawget@hkbInternal@@YAXPEAUlua_State@1@PEBUHksObjec  INLINED from serializer.cpp
//   +0x42..+0x64 serializer.cpp:641  11 ins  INLINED from serializer.cpp
//   +0x65..+0x69 serializer.cpp:642  1 ins  INLINED from serializer.cpp
//   +0x6a..+0x6f serializer.cpp:644  3 ins  INLINED from serializer.cpp
//   +0x70..+0x78 serializer.cpp:641  2 ins  INLINED from serializer.cpp
//   +0x79..+0x7d serializer.cpp:642  1 ins  INLINED from serializer.cpp
//   +0x7e..+0x83 serializer.cpp:644  3 ins  INLINED from serializer.cpp
//   +0x84..+0x85 serializer.cpp:641  0 ins  INLINED from serializer.cpp
//   +0x86..+0x8a serializer.cpp:642  1 ins  INLINED from serializer.cpp
//   +0x8b..+0x90 serializer.cpp:644  3 ins  INLINED from serializer.cpp
//   statement order: 638 639 640 641 642 644 641 642 644 641 642 644
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkbScriptInternal.obj  (module hkbScriptInternal.obj, compiler 17.0.60610.1, build_diff identical, tier high)
// source:     Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp
// flags:      -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH _UNICODE UNICODE
// class hdr:  Havok/script/vm/virtualmachine/serialization/serializer.h:20
// types:      35 defined here, 9 forward-declared, 7 enums
// packed:     hkbInternal::hks::HksClosure::MethodCache (pshpack1.h, library L0769)
// enums:      hkbInternal::HksBytecodeEndianness, hkbInternal::HksBytecodeSharingMode, hkbInternal::HksCompilerSettings::BytecodeSharingFormat, hkbInternal::HksCompilerSettings::IntLiteralOptions, hkbInternal::HksError, hkbInternal::hks::MemoryManager::ChunkColor, hkbInternal::lua_State::Status (no class record: taken as enums, 4 bytes; enumerators not in the facts)
// Every field below is at its PDB offset; the checks at the end generate no code.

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
    class Serializer;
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
namespace hkbInternal { namespace hks {
    // Havok/script/vm/virtualmachine/serialization/serializer.h:20  (size 0x48)
    class Serializer
    {
    public:
    private:
        unsigned __int64 getReference() const;   // the target
    public:
        hkbInternal::lua_State* m_state;   // 0x0
        void* m_reader;   // 0x8; function pointer of unrecorded signature
        void* m_writer;   // 0x10; function pointer of unrecorded signature
        void* m_readerData;   // 0x18
        void* m_writerData;   // 0x20
        unsigned __int64 m_reference;   // 0x28
        const char* m_buffer;   // 0x30
        unsigned __int64 m_bufferSize;   // 0x38
        unsigned __int64 m_bufferPos;   // 0x40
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
namespace hkbInternal {
    void hks_obj_rawget(hkbInternal::lua_State * s, hkbInternal::HksObject const * tbl, hkbInternal::HksObject const * key, hkbInternal::HksObject * ret);   // callee 0x141a0b8c0
}

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hkbInternal::hks::Serializer hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 72 ? 1 : -1];
typedef char hkl_off0_m_state[offsetof(hkl_t0, m_state) == 0 ? 1 : -1];
typedef char hkl_off0_m_reader[offsetof(hkl_t0, m_reader) == 8 ? 1 : -1];
typedef char hkl_off0_m_writer[offsetof(hkl_t0, m_writer) == 16 ? 1 : -1];
typedef char hkl_off0_m_readerData[offsetof(hkl_t0, m_readerData) == 24 ? 1 : -1];
typedef char hkl_off0_m_writerData[offsetof(hkl_t0, m_writerData) == 32 ? 1 : -1];
typedef char hkl_off0_m_reference[offsetof(hkl_t0, m_reference) == 40 ? 1 : -1];
typedef char hkl_off0_m_buffer[offsetof(hkl_t0, m_buffer) == 48 ? 1 : -1];
typedef char hkl_off0_m_bufferSize[offsetof(hkl_t0, m_bufferSize) == 56 ? 1 : -1];
typedef char hkl_off0_m_bufferPos[offsetof(hkl_t0, m_bufferPos) == 64 ? 1 : -1];
typedef hkbInternal::lua_State hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 232 ? 1 : -1];
typedef char hkl_off1_m_global[offsetof(hkl_t1, m_global) == 16 ? 1 : -1];
typedef char hkl_off1_m_callStack[offsetof(hkl_t1, m_callStack) == 24 ? 1 : -1];
typedef char hkl_off1_m_apistack[offsetof(hkl_t1, m_apistack) == 72 ? 1 : -1];
typedef char hkl_off1_pending[offsetof(hkl_t1, pending) == 104 ? 1 : -1];
typedef char hkl_off1_globals[offsetof(hkl_t1, globals) == 112 ? 1 : -1];
typedef char hkl_off1_m_cEnv[offsetof(hkl_t1, m_cEnv) == 128 ? 1 : -1];
typedef char hkl_off1_m_callsites[offsetof(hkl_t1, m_callsites) == 144 ? 1 : -1];
typedef char hkl_off1_m_numberOfCCalls[offsetof(hkl_t1, m_numberOfCCalls) == 152 ? 1 : -1];
typedef char hkl_off1_m_context[offsetof(hkl_t1, m_context) == 160 ? 1 : -1];
typedef char hkl_off1_m_name[offsetof(hkl_t1, m_name) == 168 ? 1 : -1];
typedef char hkl_off1_m_next[offsetof(hkl_t1, m_next) == 176 ? 1 : -1];
typedef char hkl_off1_m_nextStateStack[offsetof(hkl_t1, m_nextStateStack) == 184 ? 1 : -1];
typedef char hkl_off1_m_status[offsetof(hkl_t1, m_status) == 192 ? 1 : -1];
typedef char hkl_off1_m_error[offsetof(hkl_t1, m_error) == 196 ? 1 : -1];
typedef char hkl_off1_m_debugHook[offsetof(hkl_t1, m_debugHook) == 200 ? 1 : -1];
typedef hkbInternal::hks::ChunkHeader hkl_t2;
typedef char hkl_size2[sizeof(hkl_t2) == 16 ? 1 : -1];
typedef char hkl_off2_m_next[offsetof(hkl_t2, m_next) == 8 ? 1 : -1];
typedef hkbInternal::hks::GenericChunkHeader hkl_t3;
typedef char hkl_size3[sizeof(hkl_t3) == 8 ? 1 : -1];
typedef char hkl_off3_m_flags[offsetof(hkl_t3, m_flags) == 0 ? 1 : -1];
typedef hkbInternal::hks::HksGlobal hkl_t4;
typedef char hkl_size4[sizeof(hkl_t4) == 1448 ? 1 : -1];
typedef char hkl_off4_m_memory[offsetof(hkl_t4, m_memory) == 0 ? 1 : -1];
typedef char hkl_off4_m_collector[offsetof(hkl_t4, m_collector) == 88 ? 1 : -1];
typedef char hkl_off4_m_stringTable[offsetof(hkl_t4, m_stringTable) == 424 ? 1 : -1];
typedef char hkl_off4_m_bytecodeSharingMode[offsetof(hkl_t4, m_bytecodeSharingMode) == 448 ? 1 : -1];
typedef char hkl_off4_m_tableVersionInitializer[offsetof(hkl_t4, m_tableVersionInitializer) == 452 ? 1 : -1];
typedef char hkl_off4_m_registry[offsetof(hkl_t4, m_registry) == 456 ? 1 : -1];
typedef char hkl_off4_m_protoList[offsetof(hkl_t4, m_protoList) == 472 ? 1 : -1];
typedef char hkl_off4_m_structProtoByName[offsetof(hkl_t4, m_structProtoByName) == 488 ? 1 : -1];
typedef char hkl_off4_m_userDataList[offsetof(hkl_t4, m_userDataList) == 496 ? 1 : -1];
typedef char hkl_off4_m_root[offsetof(hkl_t4, m_root) == 512 ? 1 : -1];
typedef char hkl_off4_m_staticStringCache[offsetof(hkl_t4, m_staticStringCache) == 520 ? 1 : -1];
typedef char hkl_off4_m_debugger[offsetof(hkl_t4, m_debugger) == 1176 ? 1 : -1];
typedef char hkl_off4_m_profiler[offsetof(hkl_t4, m_profiler) == 1184 ? 1 : -1];
typedef char hkl_off4_m_runProfilerData[offsetof(hkl_t4, m_runProfilerData) == 1192 ? 1 : -1];
typedef char hkl_off4_m_compilerSettings[offsetof(hkl_t4, m_compilerSettings) == 1368 ? 1 : -1];
typedef char hkl_off4_m_panicFunction[offsetof(hkl_t4, m_panicFunction) == 1408 ? 1 : -1];
typedef char hkl_off4_m_luaplusObjectList[offsetof(hkl_t4, m_luaplusObjectList) == 1416 ? 1 : -1];
typedef char hkl_off4_m_heapAssertionFrequency[offsetof(hkl_t4, m_heapAssertionFrequency) == 1424 ? 1 : -1];
typedef char hkl_off4_m_heapAssertionCount[offsetof(hkl_t4, m_heapAssertionCount) == 1428 ? 1 : -1];
typedef char hkl_off4_m_logFunction[offsetof(hkl_t4, m_logFunction) == 1432 ? 1 : -1];
typedef char hkl_off4_m_bytecodeDumpEndianness[offsetof(hkl_t4, m_bytecodeDumpEndianness) == 1440 ? 1 : -1];
typedef hkbInternal::hks::MemoryManager hkl_t5;
typedef char hkl_size5[sizeof(hkl_t5) == 88 ? 1 : -1];
typedef char hkl_off5_m_allocator[offsetof(hkl_t5, m_allocator) == 0 ? 1 : -1];
typedef char hkl_off5_m_allocatorUd[offsetof(hkl_t5, m_allocatorUd) == 8 ? 1 : -1];
typedef char hkl_off5_m_chunkColor[offsetof(hkl_t5, m_chunkColor) == 16 ? 1 : -1];
typedef char hkl_off5_m_used[offsetof(hkl_t5, m_used) == 24 ? 1 : -1];
typedef char hkl_off5_m_highwatermark[offsetof(hkl_t5, m_highwatermark) == 32 ? 1 : -1];
typedef char hkl_off5_m_allocationList[offsetof(hkl_t5, m_allocationList) == 40 ? 1 : -1];
typedef char hkl_off5_m_sweepList[offsetof(hkl_t5, m_sweepList) == 56 ? 1 : -1];
typedef char hkl_off5_m_lastKeptChunk[offsetof(hkl_t5, m_lastKeptChunk) == 72 ? 1 : -1];
typedef char hkl_off5_m_state[offsetof(hkl_t5, m_state) == 80 ? 1 : -1];
typedef hkbInternal::hks::ChunkList hkl_t6;
typedef char hkl_size6[sizeof(hkl_t6) == 16 ? 1 : -1];
typedef char hkl_off6_m_head[offsetof(hkl_t6, m_head) == 0 ? 1 : -1];
typedef hkbInternal::hks::GarbageCollector hkl_t7;
typedef char hkl_size7[sizeof(hkl_t7) == 336 ? 1 : -1];
typedef char hkl_off7_m_target[offsetof(hkl_t7, m_target) == 0 ? 1 : -1];
typedef char hkl_off7_m_stepsLeft[offsetof(hkl_t7, m_stepsLeft) == 4 ? 1 : -1];
typedef char hkl_off7_m_stepLimit[offsetof(hkl_t7, m_stepLimit) == 8 ? 1 : -1];
typedef char hkl_off7_m_costs[offsetof(hkl_t7, m_costs) == 12 ? 1 : -1];
typedef char hkl_off7_m_unit[offsetof(hkl_t7, m_unit) == 60 ? 1 : -1];
typedef char hkl_off7_m_jumpPoint[offsetof(hkl_t7, m_jumpPoint) == 64 ? 1 : -1];
typedef char hkl_off7_m_mainState[offsetof(hkl_t7, m_mainState) == 72 ? 1 : -1];
typedef char hkl_off7_m_finalizerState[offsetof(hkl_t7, m_finalizerState) == 80 ? 1 : -1];
typedef char hkl_off7_m_memory[offsetof(hkl_t7, m_memory) == 88 ? 1 : -1];
typedef char hkl_off7_m_phase[offsetof(hkl_t7, m_phase) == 96 ? 1 : -1];
typedef char hkl_off7_m_resumeStack[offsetof(hkl_t7, m_resumeStack) == 104 ? 1 : -1];
typedef char hkl_off7_m_greyStack[offsetof(hkl_t7, m_greyStack) == 120 ? 1 : -1];
typedef char hkl_off7_m_remarkStack[offsetof(hkl_t7, m_remarkStack) == 144 ? 1 : -1];
typedef char hkl_off7_m_weakStack[offsetof(hkl_t7, m_weakStack) == 168 ? 1 : -1];
typedef char hkl_off7_m_finalizing[offsetof(hkl_t7, m_finalizing) == 184 ? 1 : -1];
typedef char hkl_off7_m_safeTableValue[offsetof(hkl_t7, m_safeTableValue) == 192 ? 1 : -1];
typedef char hkl_off7_m_startOfStateStackList[offsetof(hkl_t7, m_startOfStateStackList) == 208 ? 1 : -1];
typedef char hkl_off7_m_endOfStateStackList[offsetof(hkl_t7, m_endOfStateStackList) == 216 ? 1 : -1];
typedef char hkl_off7_m_currentState[offsetof(hkl_t7, m_currentState) == 224 ? 1 : -1];
typedef char hkl_off7_m_safeValue[offsetof(hkl_t7, m_safeValue) == 232 ? 1 : -1];
typedef char hkl_off7_m_compiler[offsetof(hkl_t7, m_compiler) == 248 ? 1 : -1];
typedef char hkl_off7_m_bytecodeReader[offsetof(hkl_t7, m_bytecodeReader) == 256 ? 1 : -1];
typedef char hkl_off7_m_bytecodeWriter[offsetof(hkl_t7, m_bytecodeWriter) == 264 ? 1 : -1];
typedef char hkl_off7_m_pauseMultiplier[offsetof(hkl_t7, m_pauseMultiplier) == 272 ? 1 : -1];
typedef char hkl_off7_m_stepMultiplier[offsetof(hkl_t7, m_stepMultiplier) == 276 ? 1 : -1];
typedef char hkl_off7_m_stopped[offsetof(hkl_t7, m_stopped) == 280 ? 1 : -1];
typedef char hkl_off7_m_gcPolicy[offsetof(hkl_t7, m_gcPolicy) == 288 ? 1 : -1];
typedef char hkl_off7_m_pauseTriggerMemoryUsage[offsetof(hkl_t7, m_pauseTriggerMemoryUsage) == 296 ? 1 : -1];
typedef char hkl_off7_m_stepTriggerCountdown[offsetof(hkl_t7, m_stepTriggerCountdown) == 304 ? 1 : -1];
typedef char hkl_off7_m_stringTableIndex[offsetof(hkl_t7, m_stringTableIndex) == 308 ? 1 : -1];
typedef char hkl_off7_m_stringTableSize[offsetof(hkl_t7, m_stringTableSize) == 312 ? 1 : -1];
typedef char hkl_off7_m_lastBlackUD[offsetof(hkl_t7, m_lastBlackUD) == 320 ? 1 : -1];
typedef char hkl_off7_m_activeUD[offsetof(hkl_t7, m_activeUD) == 328 ? 1 : -1];
typedef hkbInternal::hks::HksGcWeights hkl_t8;
typedef char hkl_size8[sizeof(hkl_t8) == 48 ? 1 : -1];
typedef char hkl_off8_m_removeString[offsetof(hkl_t8, m_removeString) == 0 ? 1 : -1];
typedef char hkl_off8_m_finalizeUserdataNoMM[offsetof(hkl_t8, m_finalizeUserdataNoMM) == 4 ? 1 : -1];
typedef char hkl_off8_m_finalizeUserdataGcMM[offsetof(hkl_t8, m_finalizeUserdataGcMM) == 8 ? 1 : -1];
typedef char hkl_off8_m_cleanCoroutine[offsetof(hkl_t8, m_cleanCoroutine) == 12 ? 1 : -1];
typedef char hkl_off8_m_removeWeak[offsetof(hkl_t8, m_removeWeak) == 16 ? 1 : -1];
typedef char hkl_off8_m_markObject[offsetof(hkl_t8, m_markObject) == 20 ? 1 : -1];
typedef char hkl_off8_m_traverseString[offsetof(hkl_t8, m_traverseString) == 24 ? 1 : -1];
typedef char hkl_off8_m_traverseUserdata[offsetof(hkl_t8, m_traverseUserdata) == 28 ? 1 : -1];
typedef char hkl_off8_m_traverseCoroutine[offsetof(hkl_t8, m_traverseCoroutine) == 32 ? 1 : -1];
typedef char hkl_off8_m_traverseWeakTable[offsetof(hkl_t8, m_traverseWeakTable) == 36 ? 1 : -1];
typedef char hkl_off8_m_freeChunk[offsetof(hkl_t8, m_freeChunk) == 40 ? 1 : -1];
typedef char hkl_off8_m_sweepTraverse[offsetof(hkl_t8, m_sweepTraverse) == 44 ? 1 : -1];
typedef hkbInternal::hks::GarbageCollector::ResumeStack hkl_t9;
typedef char hkl_size9[sizeof(hkl_t9) == 16 ? 1 : -1];
typedef char hkl_off9_m_storage[offsetof(hkl_t9, m_storage) == 0 ? 1 : -1];
typedef char hkl_off9_m_numEntries[offsetof(hkl_t9, m_numEntries) == 8 ? 1 : -1];
typedef char hkl_off9_m_numAllocated[offsetof(hkl_t9, m_numAllocated) == 12 ? 1 : -1];
typedef hkbInternal::hks::GarbageCollector::GreyStack hkl_t10;
typedef char hkl_size10[sizeof(hkl_t10) == 24 ? 1 : -1];
typedef char hkl_off10_m_storage[offsetof(hkl_t10, m_storage) == 0 ? 1 : -1];
typedef char hkl_off10_m_numEntries[offsetof(hkl_t10, m_numEntries) == 8 ? 1 : -1];
typedef char hkl_off10_m_numAllocated[offsetof(hkl_t10, m_numAllocated) == 16 ? 1 : -1];
typedef hkbInternal::hks::GarbageCollector::RemarkStack hkl_t11;
typedef char hkl_size11[sizeof(hkl_t11) == 24 ? 1 : -1];
typedef char hkl_off11_m_storage[offsetof(hkl_t11, m_storage) == 0 ? 1 : -1];
typedef char hkl_off11_m_numAllocated[offsetof(hkl_t11, m_numAllocated) == 8 ? 1 : -1];
typedef char hkl_off11_m_numEntries[offsetof(hkl_t11, m_numEntries) == 16 ? 1 : -1];
typedef hkbInternal::hks::GarbageCollector::WeakStack hkl_t12;
typedef char hkl_size12[sizeof(hkl_t12) == 16 ? 1 : -1];
typedef char hkl_off12_m_storage[offsetof(hkl_t12, m_storage) == 0 ? 1 : -1];
typedef char hkl_off12_m_numEntries[offsetof(hkl_t12, m_numEntries) == 8 ? 1 : -1];
typedef char hkl_off12_m_numAllocated[offsetof(hkl_t12, m_numAllocated) == 12 ? 1 : -1];
typedef hkbInternal::HksObject hkl_t13;
typedef char hkl_size13[sizeof(hkl_t13) == 16 ? 1 : -1];
typedef char hkl_off13_t[offsetof(hkl_t13, t) == 0 ? 1 : -1];
typedef char hkl_off13_v[offsetof(hkl_t13, v) == 8 ? 1 : -1];
typedef hkbInternal::HksValue hkl_t14;
typedef char hkl_size14[sizeof(hkl_t14) == 8 ? 1 : -1];
typedef char hkl_off14_cClosure[offsetof(hkl_t14, cClosure) == 0 ? 1 : -1];
typedef char hkl_off14_closure[offsetof(hkl_t14, closure) == 0 ? 1 : -1];
typedef char hkl_off14_userData[offsetof(hkl_t14, userData) == 0 ? 1 : -1];
typedef char hkl_off14_table[offsetof(hkl_t14, table) == 0 ? 1 : -1];
typedef char hkl_off14_tstruct[offsetof(hkl_t14, tstruct) == 0 ? 1 : -1];
typedef char hkl_off14_str[offsetof(hkl_t14, str) == 0 ? 1 : -1];
typedef char hkl_off14_thread[offsetof(hkl_t14, thread) == 0 ? 1 : -1];
typedef char hkl_off14_ptr[offsetof(hkl_t14, ptr) == 0 ? 1 : -1];
typedef char hkl_off14_number[offsetof(hkl_t14, number) == 0 ? 1 : -1];
typedef char hkl_off14_native[offsetof(hkl_t14, native) == 0 ? 1 : -1];
typedef char hkl_off14_boolean[offsetof(hkl_t14, boolean) == 0 ? 1 : -1];
typedef hkbInternal::hks::StringTable hkl_t15;
typedef char hkl_size15[sizeof(hkl_t15) == 24 ? 1 : -1];
typedef char hkl_off15_m_data[offsetof(hkl_t15, m_data) == 0 ? 1 : -1];
typedef char hkl_off15_m_count[offsetof(hkl_t15, m_count) == 8 ? 1 : -1];
typedef char hkl_off15_m_mask[offsetof(hkl_t15, m_mask) == 12 ? 1 : -1];
typedef char hkl_off15_m_pinnedStrings[offsetof(hkl_t15, m_pinnedStrings) == 16 ? 1 : -1];
typedef hkbInternal::hks::ProtoList hkl_t16;
typedef char hkl_size16[sizeof(hkl_t16) == 16 ? 1 : -1];
typedef char hkl_off16_m_protoList[offsetof(hkl_t16, m_protoList) == 0 ? 1 : -1];
typedef char hkl_off16_m_protoSize[offsetof(hkl_t16, m_protoSize) == 8 ? 1 : -1];
typedef char hkl_off16_m_protoAllocSize[offsetof(hkl_t16, m_protoAllocSize) == 10 ? 1 : -1];
typedef hkbInternal::hks::StaticStringCache hkl_t17;
typedef char hkl_size17[sizeof(hkl_t17) == 656 ? 1 : -1];
typedef char hkl_off17_m_objects[offsetof(hkl_t17, m_objects) == 0 ? 1 : -1];
typedef hkbInternal::hks::RuntimeProfileData hkl_t18;
typedef char hkl_size18[sizeof(hkl_t18) == 176 ? 1 : -1];
typedef char hkl_off18_stackDepth[offsetof(hkl_t18, stackDepth) == 0 ? 1 : -1];
typedef char hkl_off18_callbackDepth[offsetof(hkl_t18, callbackDepth) == 8 ? 1 : -1];
typedef char hkl_off18_lastTimer[offsetof(hkl_t18, lastTimer) == 16 ? 1 : -1];
typedef char hkl_off18_frameStats[offsetof(hkl_t18, frameStats) == 24 ? 1 : -1];
typedef char hkl_off18_gcStartTime[offsetof(hkl_t18, gcStartTime) == 104 ? 1 : -1];
typedef char hkl_off18_finalizerStartTime[offsetof(hkl_t18, finalizerStartTime) == 112 ? 1 : -1];
typedef char hkl_off18_compilerStartTime[offsetof(hkl_t18, compilerStartTime) == 120 ? 1 : -1];
typedef char hkl_off18_compilerStartGCTime[offsetof(hkl_t18, compilerStartGCTime) == 128 ? 1 : -1];
typedef char hkl_off18_compilerStartGCFinalizerTime[offsetof(hkl_t18, compilerStartGCFinalizerTime) == 136 ? 1 : -1];
typedef char hkl_off18_compilerCallbackStartTime[offsetof(hkl_t18, compilerCallbackStartTime) == 144 ? 1 : -1];
typedef char hkl_off18_compilerDepth[offsetof(hkl_t18, compilerDepth) == 152 ? 1 : -1];
typedef char hkl_off18_outFile[offsetof(hkl_t18, outFile) == 160 ? 1 : -1];
typedef char hkl_off18_rootState[offsetof(hkl_t18, rootState) == 168 ? 1 : -1];
typedef hkbInternal::hks::RuntimeProfileData::Stats hkl_t19;
typedef char hkl_size19[sizeof(hkl_t19) == 80 ? 1 : -1];
typedef char hkl_off19_hksTime[offsetof(hkl_t19, hksTime) == 0 ? 1 : -1];
typedef char hkl_off19_callbackTime[offsetof(hkl_t19, callbackTime) == 8 ? 1 : -1];
typedef char hkl_off19_gcTime[offsetof(hkl_t19, gcTime) == 16 ? 1 : -1];
typedef char hkl_off19_cFinalizerTime[offsetof(hkl_t19, cFinalizerTime) == 24 ? 1 : -1];
typedef char hkl_off19_compilerTime[offsetof(hkl_t19, compilerTime) == 32 ? 1 : -1];
typedef char hkl_off19_hkssTimeSamples[offsetof(hkl_t19, hkssTimeSamples) == 40 ? 1 : -1];
typedef char hkl_off19_callbackTimeSamples[offsetof(hkl_t19, callbackTimeSamples) == 44 ? 1 : -1];
typedef char hkl_off19_gcTimeSamples[offsetof(hkl_t19, gcTimeSamples) == 48 ? 1 : -1];
typedef char hkl_off19_compilerTimeSamples[offsetof(hkl_t19, compilerTimeSamples) == 52 ? 1 : -1];
typedef char hkl_off19_num_newuserdata[offsetof(hkl_t19, num_newuserdata) == 56 ? 1 : -1];
typedef char hkl_off19_num_tablerehash[offsetof(hkl_t19, num_tablerehash) == 60 ? 1 : -1];
typedef char hkl_off19_num_pushstring[offsetof(hkl_t19, num_pushstring) == 64 ? 1 : -1];
typedef char hkl_off19_num_pushcfunction[offsetof(hkl_t19, num_pushcfunction) == 68 ? 1 : -1];
typedef char hkl_off19_num_newtables[offsetof(hkl_t19, num_newtables) == 72 ? 1 : -1];
typedef hkbInternal::HksCompilerSettings hkl_t20;
typedef char hkl_size20[sizeof(hkl_t20) == 40 ? 1 : -1];
typedef char hkl_off20_m_emitStructCode[offsetof(hkl_t20, m_emitStructCode) == 0 ? 1 : -1];
typedef char hkl_off20_m_stripNames[offsetof(hkl_t20, m_stripNames) == 8 ? 1 : -1];
typedef char hkl_off20_m_emitGlobalMemoization[offsetof(hkl_t20, m_emitGlobalMemoization) == 16 ? 1 : -1];
typedef char hkl_off20__m_isHksGlobalMemoTestingMode[offsetof(hkl_t20, _m_isHksGlobalMemoTestingMode) == 20 ? 1 : -1];
typedef char hkl_off20_m_bytecodeSharingFormat[offsetof(hkl_t20, m_bytecodeSharingFormat) == 24 ? 1 : -1];
typedef char hkl_off20_m_enableIntLiterals[offsetof(hkl_t20, m_enableIntLiterals) == 28 ? 1 : -1];
typedef char hkl_off20_m_debugMap[offsetof(hkl_t20, m_debugMap) == 32 ? 1 : -1];
typedef hkbInternal::hks::CallStack hkl_t21;
typedef char hkl_size21[sizeof(hkl_t21) == 48 ? 1 : -1];
typedef char hkl_off21_m_records[offsetof(hkl_t21, m_records) == 0 ? 1 : -1];
typedef char hkl_off21_m_lastrecord[offsetof(hkl_t21, m_lastrecord) == 8 ? 1 : -1];
typedef char hkl_off21_m_current[offsetof(hkl_t21, m_current) == 16 ? 1 : -1];
typedef char hkl_off21_m_current_lua_pc[offsetof(hkl_t21, m_current_lua_pc) == 24 ? 1 : -1];
typedef char hkl_off21_m_hook_return_addr[offsetof(hkl_t21, m_hook_return_addr) == 32 ? 1 : -1];
typedef char hkl_off21_m_hook_level[offsetof(hkl_t21, m_hook_level) == 40 ? 1 : -1];
typedef hkbInternal::hks::CallStack::ActivationRecord hkl_t22;
typedef char hkl_size22[sizeof(hkl_t22) == 24 ? 1 : -1];
typedef char hkl_off22_m_base[offsetof(hkl_t22, m_base) == 0 ? 1 : -1];
typedef char hkl_off22_m_returnAddress[offsetof(hkl_t22, m_returnAddress) == 8 ? 1 : -1];
typedef char hkl_off22_m_tailCallDepth[offsetof(hkl_t22, m_tailCallDepth) == 16 ? 1 : -1];
typedef char hkl_off22_m_numVarargs[offsetof(hkl_t22, m_numVarargs) == 18 ? 1 : -1];
typedef char hkl_off22_m_numExpectedReturns[offsetof(hkl_t22, m_numExpectedReturns) == 20 ? 1 : -1];
typedef hkbInternal::hksInstruction hkl_t23;
typedef char hkl_size23[sizeof(hkl_t23) == 4 ? 1 : -1];
typedef char hkl_off23_code[offsetof(hkl_t23, code) == 0 ? 1 : -1];
typedef hkbInternal::hks::ApiStack hkl_t24;
typedef char hkl_size24[sizeof(hkl_t24) == 32 ? 1 : -1];
typedef char hkl_off24_top[offsetof(hkl_t24, top) == 0 ? 1 : -1];
typedef char hkl_off24_base[offsetof(hkl_t24, base) == 8 ? 1 : -1];
typedef char hkl_off24_alloc_top[offsetof(hkl_t24, alloc_top) == 16 ? 1 : -1];
typedef char hkl_off24_bottom[offsetof(hkl_t24, bottom) == 24 ? 1 : -1];
typedef hkbInternal::hks::UpValue hkl_t25;
typedef char hkl_size25[sizeof(hkl_t25) == 48 ? 1 : -1];
typedef char hkl_off25_m_storage[offsetof(hkl_t25, m_storage) == 16 ? 1 : -1];
typedef char hkl_off25_loc[offsetof(hkl_t25, loc) == 32 ? 1 : -1];
typedef char hkl_off25_m_next[offsetof(hkl_t25, m_next) == 40 ? 1 : -1];
typedef hkbInternal::hks::cclosure hkl_t26;
typedef char hkl_size26[sizeof(hkl_t26) == 64 ? 1 : -1];
typedef char hkl_off26_m_function[offsetof(hkl_t26, m_function) == 16 ? 1 : -1];
typedef char hkl_off26_m_env[offsetof(hkl_t26, m_env) == 24 ? 1 : -1];
typedef char hkl_off26_m_numUpvalues[offsetof(hkl_t26, m_numUpvalues) == 32 ? 1 : -1];
typedef char hkl_off26_m_flags[offsetof(hkl_t26, m_flags) == 34 ? 1 : -1];
typedef char hkl_off26_m_name[offsetof(hkl_t26, m_name) == 40 ? 1 : -1];
typedef char hkl_off26_m_upvalues[offsetof(hkl_t26, m_upvalues) == 48 ? 1 : -1];
typedef hkbInternal::hks::HksClosure hkl_t27;
typedef char hkl_size27[sizeof(hkl_t27) == 64 ? 1 : -1];
typedef char hkl_off27_m_method[offsetof(hkl_t27, m_method) == 16 ? 1 : -1];
typedef char hkl_off27_m_env[offsetof(hkl_t27, m_env) == 24 ? 1 : -1];
typedef char hkl_off27_m_mayHaveUpvalues[offsetof(hkl_t27, m_mayHaveUpvalues) == 32 ? 1 : -1];
typedef char hkl_off27_m_cache[offsetof(hkl_t27, m_cache) == 33 ? 1 : -1];
typedef char hkl_off27_m_upvalues[offsetof(hkl_t27, m_upvalues) == 56 ? 1 : -1];
typedef hkbInternal::hks::HksClosure::MethodCache hkl_t28;
typedef char hkl_size28[sizeof(hkl_t28) == 20 ? 1 : -1];
typedef char hkl_off28_consts[offsetof(hkl_t28, consts) == 0 ? 1 : -1];
typedef char hkl_off28_inst[offsetof(hkl_t28, inst) == 8 ? 1 : -1];
typedef char hkl_off28_m_numRegisters[offsetof(hkl_t28, m_numRegisters) == 16 ? 1 : -1];
typedef char hkl_off28_m_flags[offsetof(hkl_t28, m_flags) == 18 ? 1 : -1];
typedef char hkl_off28_num_params[offsetof(hkl_t28, num_params) == 19 ? 1 : -1];
typedef hkbInternal::hks::UserData hkl_t29;
typedef char hkl_size29[sizeof(hkl_t29) == 40 ? 1 : -1];
typedef char hkl_off29_m_env[offsetof(hkl_t29, m_env) == 16 ? 1 : -1];
typedef char hkl_off29_m_meta[offsetof(hkl_t29, m_meta) == 24 ? 1 : -1];
typedef char hkl_off29_m_data[offsetof(hkl_t29, m_data) == 32 ? 1 : -1];
typedef hkbInternal::hks::HashTable hkl_t30;
typedef char hkl_size30[sizeof(hkl_t30) == 72 ? 1 : -1];
typedef char hkl_off30_m_meta[offsetof(hkl_t30, m_meta) == 16 ? 1 : -1];
typedef char hkl_off30_m_version[offsetof(hkl_t30, m_version) == 24 ? 1 : -1];
typedef char hkl_off30_m_mask[offsetof(hkl_t30, m_mask) == 28 ? 1 : -1];
typedef char hkl_off30_m_hashPart[offsetof(hkl_t30, m_hashPart) == 32 ? 1 : -1];
typedef char hkl_off30_m_arrayPart[offsetof(hkl_t30, m_arrayPart) == 40 ? 1 : -1];
typedef char hkl_off30_m_arraySize[offsetof(hkl_t30, m_arraySize) == 48 ? 1 : -1];
typedef char hkl_off30_m_freeNode[offsetof(hkl_t30, m_freeNode) == 56 ? 1 : -1];
typedef char hkl_off30_m_lastNode[offsetof(hkl_t30, m_lastNode) == 64 ? 1 : -1];
typedef hkbInternal::hks::StructInst hkl_t31;
typedef char hkl_size31[sizeof(hkl_t31) == 32 ? 1 : -1];
typedef char hkl_off31_m_slotStorage[offsetof(hkl_t31, m_slotStorage) == 16 ? 1 : -1];
typedef hkbInternal::hks::InternString hkl_t32;
typedef char hkl_size32[sizeof(hkl_t32) == 56 ? 1 : -1];
typedef char hkl_off32_m_lengthbits[offsetof(hkl_t32, m_lengthbits) == 8 ? 1 : -1];
typedef char hkl_off32_m_hash[offsetof(hkl_t32, m_hash) == 16 ? 1 : -1];
typedef char hkl_off32_m_data[offsetof(hkl_t32, m_data) == 20 ? 1 : -1];
typedef hkbInternal::hks::CallSite hkl_t33;
typedef char hkl_size33[sizeof(hkl_t33) == 272 ? 1 : -1];
typedef char hkl_off33_m_jumpBuffer[offsetof(hkl_t33, m_jumpBuffer) == 0 ? 1 : -1];
typedef char hkl_off33_m_prev[offsetof(hkl_t33, m_prev) == 256 ? 1 : -1];
typedef hkbInternal::hks::DebugHook hkl_t34;
typedef char hkl_size34[sizeof(hkl_t34) == 32 ? 1 : -1];
typedef char hkl_off34_m_callback[offsetof(hkl_t34, m_callback) == 0 ? 1 : -1];
typedef char hkl_off34_m_mask[offsetof(hkl_t34, m_mask) == 8 ? 1 : -1];
typedef char hkl_off34_m_count[offsetof(hkl_t34, m_count) == 12 ? 1 : -1];
typedef char hkl_off34_m_counter[offsetof(hkl_t34, m_counter) == 16 ? 1 : -1];
typedef char hkl_off34_m_inuse[offsetof(hkl_t34, m_inuse) == 20 ? 1 : -1];
typedef char hkl_off34_m_prevPC[offsetof(hkl_t34, m_prevPC) == 24 ? 1 : -1];

namespace hkbInternal {
    static inline void* hksi_lua_touserdata(lua_State* s, int index)
    {
        HksObject* o = s->m_apistack.top + index;
        if (o >= s->m_apistack.base)
        {
            unsigned int t = o->t & 0xf;
            if (t == 7)
                return o->v.userData->m_data;
            else if (t == 2)
                return o->v.ptr;
        }
        return 0;
    }

    static inline void hksi_lua_pop(lua_State* s, int n)
    {
        s->m_apistack.top -= n;
    }
}

unsigned __int64 hkbInternal::hks::Serializer::getReference() const
{
    hkbInternal::lua_State* s = m_state;
    hkbInternal::HksObject* top = s->m_apistack.top;
    top[0] = top[-1];
    s->m_apistack.top = top + 1;
    hks_obj_rawget(m_state, m_state->m_apistack.base + 1, m_state->m_apistack.top - 1, m_state->m_apistack.top - 1);
    void* ref = hksi_lua_touserdata(m_state, -1);
    hksi_lua_pop(m_state, 1);
    return reinterpret_cast<unsigned __int64>(ref);
}
