// Functions of Havok/behavior/script/hkbScriptInternal in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <string.h>
#include "enums/hkbInternal_hks.h"

// @f4 0x141a12390  Havok/script/vm/debugger/Debugger.cpp:350
namespace ns_hkbInternal_hks_Debugger_Register {
namespace hkbInternal
{
struct lua_State;

namespace hks
{
class Debugger;

struct HksGlobal
{
    char pad[0x498];
    class DebugInstance* m_debugInstance;   // 0x498
};

class DebugInstance
{
public:
    void OnRegister(lua_State* s);

    char pad00[0x40];
    DebugInstance* m_next;      // 0x40
private:
    friend class Debugger;
    DebugInstance(Debugger* debugger, lua_State* s);
    char pad48[0x508 - 0x48];
};

class Debugger
{
public:
    virtual void Slot0();
    void Register(lua_State* s);
    void* Allocate(void* p, unsigned __int64 oldSize, unsigned __int64 newSize);

    char pad08[0x548 - 8];
    DebugInstance* m_head;      // 0x548
};
}

struct lua_State
{
    char pad00[0x10];
    hks::HksGlobal* m_global;   // 0x10
};
}

namespace hkbInternal { namespace hks {

// src: PC_PDB_2019 0x141a12390
void Debugger::Register(lua_State* s)
{
    void* mem = Allocate(0, 0, sizeof(DebugInstance));
    DebugInstance* instance = mem ? new (mem) DebugInstance(this, s) : 0;
    s->m_global->m_debugInstance = instance;
    instance->m_next = m_head;
    m_head = instance;
    instance->OnRegister(s);
}

} }
}   // namespace ns_hkbInternal_hks_Debugger_Register

// @f4 0x141a12b60  Havok/script/vm/debugger/Debugger.cpp:147
namespace ns_hkbInternal_hks_Debugger_OnCFunctionCall {
namespace hkbInternal
{
struct hksInstruction;
struct HksObject;
struct lua_State;

namespace hks
{
class DebugInstance;
class Debugger;
struct cclosure;
struct HksGlobal;

// src: reasoned layout of the common script allocation header
class ChunkHeader
{
    ChunkHeader* m_next;
    uintptr_t m_gcMetadata;
};

class CallStack
{
    // src: ActivationRecord from the script visitor symbols, fields inferred from its role
    struct ActivationRecord
    {
        HksObject* m_base;
        HksObject* m_top;
        const hksInstruction* m_returnPC;
    };

    // src: reasoned names for the bounds and current frame of the call stack
    ActivationRecord* m_base;
    ActivationRecord* m_limit;
    ActivationRecord* m_current;

public:
    const hksInstruction* getPC(lua_State* state, int level) const; // src: PC_PDB_2019 0x141a07be0

    int getLevel() const // src: PC_PDB_2019
    {
        return static_cast<int>(m_current - m_base);
    }
};
}

struct lua_State
{
    // src: reasoned names for the script state and its embedded call stack
    hks::ChunkHeader m_header;
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
};

namespace hks
{
// src: PC_PDB_2019
class DebugInstance
{
    int m_savedObjects;
    int m_keepAliveObjects;

public:
    lua_State* m_activeState;
};

class Debugger
{
    // src: reasoned names for the unrecovered virtual slots preceding the C call callback
    virtual void UnidentifiedVirtual0();
    virtual void UnidentifiedVirtual1();
    virtual void UnidentifiedVirtual2();
    virtual void UnidentifiedVirtual3();
    virtual void UnidentifiedVirtual4();
    virtual void UnidentifiedVirtual5();
    virtual void UnidentifiedVirtual6();
    virtual void UnidentifiedVirtual7();
    virtual void UnidentifiedVirtual8();
    virtual bool CFunctionCallCallback(DebugInstance* instance, const cclosure* callee);

    // src: PC_PDB_2019
    enum RunMode
    {
        Stopped // src: reasoned name for the mode that skips the callback
    };

    const hksInstruction* m_entryPC;
    RunMode m_runMode;

    // src: reasoned name for the scope that temporarily sets the entry PC
    struct EntryPCGuard
    {
        Debugger* m_owner;

        ~EntryPCGuard()
        {
            if (m_owner)
                m_owner->m_entryPC = nullptr;
        }
    };

    int OnCFunctionCall(DebugInstance* instance, const cclosure* callee);
};

// src: PC_PDB_2019 0x141a12b60
int Debugger::OnCFunctionCall(DebugInstance* instance, const cclosure* callee)
{
    if (m_runMode != Stopped)
    {
        lua_State* state = instance->m_activeState;
        EntryPCGuard entryPC;
        if (m_entryPC == nullptr)
        {
            entryPC.m_owner = this;
            const CallStack& stack = state->m_callStack;
            const hksInstruction* pc = nullptr;
            const int level = stack.getLevel();
            if (level >= 0)
                pc = stack.getPC(state, level);
            const hksInstruction* const unknownPC =
                reinterpret_cast<const hksInstruction*>(static_cast<intptr_t>(-1));
            pc = pc == nullptr ? unknownPC : pc;
            m_entryPC = pc;
        }
        else
        {
            entryPC.m_owner = nullptr;
        }
        return CFunctionCallCallback(instance, callee);
    }
    return 0;
}
}
}
}   // namespace ns_hkbInternal_hks_Debugger_OnCFunctionCall

// @f4 0x141a132f0  Havok/script/vm/virtualmachine/debug/hooks.cpp:54
namespace ns_hkbInternal_hks_debug_hook_call {
namespace hkbInternal {

struct hksInstruction
{
    unsigned int code;
};

struct lua_State;

struct HksObject
{
    unsigned int t;
    void* v;
};

struct lua_Debug
{
    int event;                  // 0x00
    const char* name;           // 0x08
    const char* namewhat;       // 0x10
    const char* what;           // 0x18
    const char* source;         // 0x20
    int currentline;            // 0x28
    char pad2c[0x250 - 0x2c];
};

namespace hks {

struct ActivationRecord
{
    char pad[0x18];
};

struct CallStack
{
    void growApiStack(lua_State* s, int n);

    ActivationRecord* m_records;            // 0x00
    ActivationRecord* m_lastrecord;         // 0x08
    ActivationRecord* m_current;            // 0x10
    const hksInstruction* m_current_lua_pc; // 0x18
    const hksInstruction* m_hook_return_addr; // 0x20
    int m_hook_level;                       // 0x28
};

struct ApiStack
{
    HksObject* top;                     // 0x00
    HksObject* base;                    // 0x08
    HksObject* alloc_top;               // 0x10
    HksObject* bottom;                  // 0x18
};

struct DebugHook
{
    void (*m_callback)(lua_State* s, lua_Debug* ar);
    char pad08[0x14 - 8];
    bool m_inuse;                       // 0x14
};

}

struct lua_State
{
    char pad00[0x18];
    hks::CallStack m_callStack;         // 0x18
    hks::ApiStack m_apistack;           // 0x48
    char pad68[0xc8 - 0x68];
    hks::DebugHook m_debugHook;         // 0xc8
};

// scoped save/restore of the API stack top (as an offset from bottom, since the
// stack may be reallocated while the hook runs)
struct StackGuard
{
    hks::ApiStack& stack;
    ptrdiff_t top;
    StackGuard(hks::ApiStack& a) : stack(a), top(a.top - a.bottom) {}
    ~StackGuard() { stack.top = stack.bottom + top; }
};

int hksi_lua_getstack(lua_State* s, int level, lua_Debug* ar);

namespace hks {

// src: PC_PDB_2019 0x141a132f0
void debug_hook_call(lua_State* s, int event, const hksInstruction* PC, int line);

void debug_hook_call(lua_State* s, int event, const hksInstruction* PC, int line)
{
    lua_Debug record;
    s->m_debugHook.m_inuse = true;
    hksi_lua_getstack(s, 0, &record);
    record.event = event;
    record.currentline = line;
    s->m_callStack.m_hook_return_addr = PC;
    s->m_callStack.m_hook_level = (int)(s->m_callStack.m_current - s->m_callStack.m_records);
    {
        StackGuard guard(s->m_apistack);
        if (s->m_apistack.top + 20 > s->m_apistack.alloc_top)
            s->m_callStack.growApiStack(s, 20);
        s->m_debugHook.m_callback(s, &record);
    }
    s->m_callStack.m_hook_return_addr = 0;
    s->m_callStack.m_hook_level = -2;
    s->m_debugHook.m_inuse = false;
}

}

}
}   // namespace ns_hkbInternal_hks_debug_hook_call

// @f4 0x141a15d70  Havok/script/vm/luaplus/LuaObject.cpp:299
namespace ns_hkbInternal_LuaPlus_LuaObject_operator_index_char {
namespace hkbInternal {
struct HksObject {
    uint32_t t;
    uint32_t pad;
    void* v;
};
namespace LuaPlus {
class LuaState;
class LuaObject {
public:
    LuaObject(const LuaObject& src);
    ~LuaObject();
    LuaObject operator[](int index) const;
    LuaObject GetByType(int index) const;   // LuaObject::GetByType<int>
    LuaState* m_state;      // 00
    HksObject m_object;     // 08
    LuaObject* m_next;      // 18
    LuaObject* m_prev;      // 20
};
}
}

// src: PC_PDB_2019 0x141a15d70
hkbInternal::LuaPlus::LuaObject hkbInternal::LuaPlus::LuaObject::operator[](int index) const {
    return GetByType(index);
}
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_operator_index_char

// @f4 0x141a23b80  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1199
namespace ns_hkbInternal_hks_CodeGenerator_onLocalDefAssignmentStart {

namespace hkbInternal
{
struct lua_State;

namespace hks
{
struct StructProto;

enum HksObjectType
{
    TNONE = -1
};

template <class T, int N, int GROWTH>
class HksDynamicVector
{
public:
    struct Node
    {
        unsigned __int64 m_bufferStorage[N * sizeof(T) / 8];
        T* m_buffer;
        Node* m_nextNode;
        Node* m_prevNode;
    };

    class iterator
    {
    public:
        iterator(HksDynamicVector* container, Node* node, T* pos, unsigned int index)
            : m_container(container), m_iterNode(node), m_iterPos(pos), m_index(index)
        {
        }

        bool isValid() const { return m_iterPos != 0; }
        T* operator->() const { return m_iterPos; }
        T& operator*() const { return *m_iterPos; }

        iterator& operator++()
        {
            if (m_iterPos == m_iterNode->m_buffer + (N - 1))
            {
                m_iterNode = m_iterNode->m_nextNode;
                if (m_iterNode != 0)
                {
                    m_iterPos = m_iterNode->m_buffer;
                }
                else
                {
                    m_iterPos = 0;
                    m_iterNode = 0;
                }
            }
            else
            {
                ++m_iterPos;
            }

            ++m_index;
            if (m_iterPos == m_container->m_bufferNextPlace)
                m_iterPos = 0;
            return *this;
        }

        iterator& operator--()
        {
            if (m_iterPos == 0)
                return *this;

            if (m_iterPos == m_iterNode->m_buffer)
            {
                m_iterNode = m_iterNode->m_prevNode;
                if (m_iterNode != 0)
                {
                    m_iterPos = m_iterNode->m_buffer + (N - 1);
                }
                else
                {
                    m_iterPos = 0;
                    m_iterNode = 0;
                    return *this;
                }
            }
            else
            {
                --m_iterPos;
            }
            --m_index;
            return *this;
        }

        HksDynamicVector* m_container;
        Node* m_iterNode;
        T* m_iterPos;
        unsigned int m_index;
    };

    iterator beginForward()
    {
        return iterator(this, m_firstNode, m_firstNode->m_buffer, 0);
    }

    iterator beginReverse()
    {
        iterator it(this, m_currentNode, m_bufferNextPlace, m_size);
        --it;
        return iterator(it);
    }

    T& increment();

    void push_back(const T& item)
    {
        *m_bufferNextPlace = item;
        increment();
    }

    lua_State* const m_state;
    Node m_stackNode;
    Node* m_firstNode;
    Node* m_currentNode;
    T* m_bufferCurrentPlace;
    T* m_bufferNextPlace;
    unsigned int m_size;
    unsigned int m_storageSize;
};

template <class T, int N, int GROWTH>
class HksDynamicDestructVector : public HksDynamicVector<T, N, GROWTH>
{
public:
    ~HksDynamicDestructVector();
};

class CodeGenerator
{
public:
    class FunctionGenerationState
    {
    public:
        class TypeInfo
        {
        public:
            HksObjectType m_type;
            const StructProto* m_proto;
            int m_isStaticType;
        };

        class ExpListEntry
        {
        public:
            ExpListEntry(lua_State* state);

            HksDynamicVector<TypeInfo, 4, 2> m_listTyping;
            int m_hasTypeConstraints;
            HksDynamicVector<TypeInfo, 4, 2> m_typeConstraints;
        };

        bool hasTypeConstraints()
        {
            if (!m_assignmentLHSTypes.m_bufferCurrentPlace)
                return false;
            HksDynamicVector<TypeInfo, 4, 2>::iterator it = m_assignmentLHSTypes.beginForward();
            for (; it.isValid(); ++it)
                if (it->m_type != TNONE)
                    return true;
            return false;
        }

        lua_State* m_state;
        void* m_method;
        void* m_constantsHash;
        unsigned __int8 m_layout[0x17c0 - 0x18];
        HksDynamicDestructVector<ExpListEntry, 4, 2> m_expListStack;
        HksDynamicVector<TypeInfo, 4, 2> m_assignmentLHSTypes;
    };

    virtual void onLocalDefAssignmentStart();

    unsigned __int8 m_basePad[8];
    lua_State* m_state;

protected:
    FunctionGenerationState& getTopFun() const;
};

// src: PC_PDB_2019 0x141a23b80
void CodeGenerator::onLocalDefAssignmentStart()
{
    FunctionGenerationState* TopFun = &getTopFun();

    FunctionGenerationState::ExpListEntry* entry = &TopFun->m_expListStack.increment();
    if (entry != 0)
        new (entry) FunctionGenerationState::ExpListEntry(m_state);

    HksDynamicVector<FunctionGenerationState::TypeInfo, 4, 2>& types = TopFun->m_assignmentLHSTypes;
    if (TopFun->hasTypeConstraints())
    {
        FunctionGenerationState::ExpListEntry& currentEntry = *TopFun->m_expListStack.m_bufferCurrentPlace;
        if (types.m_bufferCurrentPlace != 0)
        {
            HksDynamicVector<FunctionGenerationState::TypeInfo, 4, 2>::iterator i = types.beginReverse();
            while (i.isValid())
            {
                currentEntry.m_typeConstraints.push_back(*i);
                --i;
            }
        }
        currentEntry.m_hasTypeConstraints = 1;
    }
}

} // namespace hks
} // namespace hkbInternal

}   // namespace ns_hkbInternal_hks_CodeGenerator_onLocalDefAssignmentStart

// @f4 0x141a241a0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:952
namespace ns_hkbInternal_hks_CodeGenerator_onFunctionArgumentsEnd {
// src: PC_PDB_2019 0x141a241a0 (function name and parameter)
// src: PDB 1.10.155 (class, struct, union, enumeration and member names, bases and layouts of the stand-in types;
// untouched ranges are gaps named by their offset)

namespace hkbInternal
{
    struct lua_State;
    struct HksObject;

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

    namespace hks
    {
        class StructProto;
        struct HashTable;
        class InternString;
        class StructInst;
        struct UserData;
        struct cclosure;
        struct HksClosure;
    }

    // src: PDB 1.10.155 (union members, the size, 0x8)
    union HksValue
    {
        hks::cclosure* cClosure;
        hks::HksClosure* closure;
        hks::UserData* userData;
        hks::HashTable* table;
        hks::StructInst* tstruct;
        hks::InternString* str;
        lua_State* thread;
        void* ptr;
        float number;
        unsigned int native;
        int boolean;
    };

    // src: PDB 1.10.155 (members, the size, 0x10)
    struct HksObject
    {
        unsigned int t;
        HksValue v;
    };

    namespace hks
    {

        // src: PDB 1.10.155 (enumerators)
        enum Opcode
        {
            HKS_OPCODE_GETFIELD = 0,
            HKS_OPCODE_TEST = 1,
            HKS_OPCODE_CALL_I = 2,
            HKS_OPCODE_CALL_C = 3,
            HKS_OPCODE_RETURN = 9,
            HKS_OPCODE_TFORLOOP = 14,
            HKS_OPCODE_JMP = 0x1c,
            HKS_OPCODE_CALL = 0x1e,
            HKS_OPCODE_FORPREP = 0x3e,
            HKS_OPCODE_FORLOOP = 0x3f
        };

        // src: PDB 1.10.155 (members, the size, 0x20)
        template <typename T, int kCapacity>
        class HksStaticVector
        {
        public:
            HksStaticVector()
                : m_data(reinterpret_cast<T*>(m_dataStorage)), m_currentPosition(m_data - 1)
            {
            }

            unsigned __int64 m_dataStorage[2];
            T* m_data;
            T* m_currentPosition;
        };

        template <typename T, int kNodeSize, int kGrowth>
        class HksDynamicVector
        {
        public:
            struct Node
            {
                T m_elements[kNodeSize];
                T* m_data;
                Node* m_next;
                Node* m_prev;
            };

            void decrement();

            lua_State* const m_state;
            Node m_stackNode;
            Node* m_firstNode;
            Node* m_currentNode;
            T* m_bufferCurrentPlace;
            T* m_bufferNextPlace;
            unsigned int m_size;
            unsigned int m_storageSize;
        };

        template <typename T, int kNodeSize, int kGrowth>
        class HksDynamicDestructVector : public HksDynamicVector<T, kNodeSize, kGrowth>
        {
        };

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
        };

        struct BinOperatorEnum
        {
        };

        struct UnOperatorEnum
        {
        };

        // src: PDB 1.10.155 (bases, the size, 0x9320)
        class CodeGenerator : public CompilerParseAcceptor, public BinOperatorEnum, public UnOperatorEnum
        {
        public:
            // src: PDB 1.10.155 (enumerators)
            enum ExpressionKind
            {
                VVOID = 0,
                VNIL = 1,
                VTRUE = 2,
                VFALSE = 3,
                VK = 4,
                VKNUM = 5,
                VLOCAL = 6,
                VUPVAL = 7,
                VGLOBAL = 8,
                VSLOT = 9,
                VINDEXED = 10,
                VJMP = 11,
                VRELOCABLE = 12,
                VNONRELOC = 13,
                VCALL = 14,
                VVARARG = 15,
                VINTRINSIC = 0x10
            };

            // src: PDB 1.10.155 (members at their offsets, the size, 0x70)
            class ExpDescription
            {
            public:
                ExpDescription(ExpressionKind kind, int info)
                    : m_kind(kind), m_trueExitsJumpList(-1), m_falseExitsJumpList(-1), m_inferredType(TNONE), m_inferredProto(0)
                {
                    switch (kind)
                    {
                    case VGLOBAL:
                    case VNONRELOC:
                    case VCALL:
                    case VVARARG:
                    case VINTRINSIC:
                        m_inferredType = TNONE;
                        break;
                    default:
                        break;
                    }
                    m_data.d.m_info = info;
                }

                ExpressionKind m_kind;
                union
                {
                    struct
                    {
                        int m_info;
                        int m_aux;
                        const StructProto* m_proto;
                        HksObject m_structIndex;
                        int m_intrinsicType;
                        unsigned int m_a;
                        unsigned int m_b;
                        unsigned int m_c;
                    } d;
                    float m_numericValue;
                } m_data;
                int m_trueExitsJumpList;
                int m_falseExitsJumpList;
                HksStaticVector<unsigned char, 16> m_structLookupChain;
                HksObjectType m_inferredType;
                const StructProto* m_inferredProto;
            };

            // src: PDB 1.10.155 (members at their offsets, the size, 0x1e10; untouched ranges are gaps)
            class FunctionGenerationState
            {
            public:
                unsigned char unknown000[0xc44];
                unsigned int m_firstFreeReg;
                unsigned char unknownc48[0x11c8];
            };

            virtual void onFunctionArgumentsEnd(const unsigned int firstLine);

        protected:
            HksDynamicDestructVector<ExpDescription, 8, 2>& getExpStack() const;
            FunctionGenerationState& getTopFun() const;
            int hasMultipleReturn(const ExpDescription& exp) const;
            void fixExpressionToNextRegister(ExpDescription& exp);
            unsigned int appendCodeABC(Opcode opcode, int a, int b, int c);
            void setLastInstructionLine(unsigned int line);

            unsigned char unknown010[0x9310];
        };

        // src: PC_PDB_2019 0x141a241a0
        void CodeGenerator::onFunctionArgumentsEnd(const unsigned int firstLine)
        {
            HksDynamicDestructVector<ExpDescription, 8, 2>& expStack = getExpStack(); // Q14: the expression stack, kept for the bytes (the PDB lists no such local); calling the getter again for the decrement measured 437 B against 282 B and differs
            ExpDescription* exp = expStack.m_bufferCurrentPlace; // the popped argument expression: read before the decrement, used after it
            expStack.decrement();
            ExpDescription* func = getExpStack().m_bufferCurrentPlace; // the function expression below the popped one
            int info = func->m_data.d.m_info; // the function expression's register index
            int numArgs; // the argument count minus one (-1 after a multiple-return last argument)
            if (hasMultipleReturn(*exp))
            {
                numArgs = -1;
            }
            else
            {
                if (exp->m_kind != VVOID)
                    fixExpressionToNextRegister(*exp);
                numArgs = getTopFun().m_firstFreeReg - info - 1;
            }
            if (func->m_inferredType == TIFUNCTION)
            {
                new (func) ExpDescription(VCALL, appendCodeABC(HKS_OPCODE_CALL_I, info, numArgs + 1, 2));
            }
            else if (func->m_inferredType == TCFUNCTION)
            {
                new (func) ExpDescription(VCALL, appendCodeABC(HKS_OPCODE_CALL_C, info, numArgs + 1, 2));
            }
            else
            {
                new (func) ExpDescription(VCALL, appendCodeABC(HKS_OPCODE_CALL, info, numArgs + 1, 2));
            }

            setLastInstructionLine(firstLine);
            getTopFun().m_firstFreeReg = info + 1;
        }
    }
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onFunctionArgumentsEnd

// @f4 0x141a24480  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1061
namespace ns_hkbInternal_hks_CodeGenerator_onFunctionBodystatEnd {
namespace hkbInternal
{
    struct lua_State;

    enum HksObjectType
    {
        TANY = -2,
        TNONE = -1,
        TNIL = 0,
        TIFUNCTION = 9
    };

    namespace hks
    {
        class StructProto;
        struct Method;

        enum Opcode
        {
            OP_CLOSURE = 66,
            OP_DATA = 76
        };

        // Chunked vector: blocks of N elements in a linked list of nodes; the node holding the end is cached.
        template <typename T, int N, int M>
        class HksDynamicVector
        {
        public:
            struct Node
            {
                T m_elements[N];
                T* m_data;
                Node* m_next;
                Node* m_prev;
            };

            class iterator
            {
            public:
                T* get() const { return m_ptr; }

                T* next()
                {
                    if (m_ptr)
                    {
                        if (m_ptr == m_node->m_data + (N - 1))
                        {
                            m_node = m_node->m_next;
                            if (m_node)
                            {
                                m_ptr = m_node->m_data;
                                ++m_index;
                            }
                            else
                            {
                                m_ptr = 0;
                                m_node = 0;
                            }
                        }
                        else
                        {
                            ++m_ptr;
                            ++m_index;
                        }
                        if (m_ptr == m_vector->m_end)
                            m_ptr = 0;
                    }
                    return m_ptr;
                }

                HksDynamicVector* m_vector;
                Node* m_node;
                T* m_ptr;
                unsigned int m_index;
            };

            iterator getStartIterator()
            {
                iterator it;
                it.m_vector = this;
                if (m_top)
                {
                    it.m_node = m_head;
                    it.m_ptr = m_head->m_data;
                    it.m_index = 0;
                }
                else
                {
                    it.m_node = 0;
                    it.m_ptr = 0;
                    it.m_index = 0;
                }
                return it;
            }

            T& operator[](unsigned int index) const
            {
                const unsigned int block = index / N;
                const unsigned int offset = index % N;
                if (m_size / N == block)
                    return m_current->m_data[offset];
                Node* node = m_head;
                for (unsigned int i = 0; i < block; ++i)
                    node = node->m_next;
                return node->m_data[offset];
            }

            T& increment();
            void decrement();

            void push(const T& value)
            {
                *m_end = value;
                increment();
            }

            lua_State* m_state;
            Node m_firstNode;
            Node* m_head;
            Node* m_current;
            T* m_top;
            T* m_end;
            unsigned int m_size;
            unsigned int m_capacity;
        };

        template <typename T, int N, int M>
        class HksDynamicDestructVector : public HksDynamicVector<T, N, M>
        {
        };

        template <typename T, int N>
        class HksStaticVector
        {
        public:
            HksStaticVector() : m_data(m_storage), m_top(m_storage - 1) {}

            T m_storage[N];
            T* m_data;
            T* m_top;
        };

        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
        };

        struct BinOperatorEnum
        {
        };

        struct UnOperatorEnum
        {
        };

        class CodeGenerator : public CompilerParseAcceptor, public BinOperatorEnum, public UnOperatorEnum
        {
        public:
            enum ExpressionKind
            {
                EXP_VOID = 0,
                EXP_LOCAL = 6,
                EXP_RELOCABLE = 12
            };

            class ExpDescription
            {
            public:
                ExpDescription(ExpressionKind kind, int info, HksObjectType type, const StructProto* proto)
                    : m_kind(kind), m_trueExitsJumpList(-1), m_falseExitsJumpList(-1), m_inferredType(type), m_inferredProto(proto)
                {
                    m_data.m_s.m_info = info;
                }

                ExpressionKind m_kind;
                union
                {
                    struct
                    {
                        int m_info;
                        int m_aux;
                    } m_s;
                    void* m_ptr;
                    char m_raw[0x30];
                } m_data;
                int m_trueExitsJumpList;
                int m_falseExitsJumpList;
                HksStaticVector<unsigned char, 16> m_structLookupChain;
                HksObjectType m_inferredType;
                const StructProto* m_inferredProto;
            };

            class UpvalueDescription
            {
            public:
                void* m_name;
                int m_index;
                int m_isLocal;
            };

            class FunctionGenerationState
            {
            public:
                ~FunctionGenerationState();
                void popConstantsHash();

                lua_State* m_state;
                Method* m_method;
                char m_pad10[0xc50 - 0x10];
                HksDynamicVector<Method*, 8, 2> m_childMethods;
                char m_padcd8[0xe90 - 0xcd8];
                HksDynamicDestructVector<UpvalueDescription, 8, 2> m_upvalues;
                char m_padf58[0x1e10 - 0xf58];
            };

            virtual void onFunctionBodystatEnd();

        protected:
            ExpDescription& getTopExp() const;
            void closeFunction();
            unsigned int appendCodeABx(Opcode op, int a, unsigned int bx);

            lua_State* m_state;
            char m_pad18[0x560 - 0x18];
            HksDynamicDestructVector<FunctionGenerationState, 4, 4> m_fungenStack;
        };

        // src: PC_PDB_2019 0x141a24480
        void CodeGenerator::onFunctionBodystatEnd()
        {
            closeFunction();
            FunctionGenerationState& fs = *m_fungenStack.m_top;
            FunctionGenerationState& parent = m_fungenStack[m_fungenStack.m_size - 2];
            parent.m_childMethods.push(fs.m_method);
            m_fungenStack.decrement();
            new (&getTopExp()) ExpDescription(EXP_RELOCABLE, appendCodeABx(OP_CLOSURE, 0, parent.m_childMethods.m_size - 1), TIFUNCTION, 0);
            HksDynamicVector<UpvalueDescription, 8, 2>::iterator it = fs.m_upvalues.getStartIterator();
            for (UpvalueDescription* up = it.get(); up; up = it.next())
            {
                if (up->m_isLocal)
                    appendCodeABx(OP_DATA, 1, up->m_index);
                else
                    appendCodeABx(OP_DATA, 2, up->m_index);
            }
            fs.popConstantsHash();
            fs.~FunctionGenerationState();
        }
    }
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onFunctionBodystatEnd

// @f4 0x141a24660  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:579
namespace ns_hkbInternal_hks_CodeGenerator_onConstructorStart {
struct InlineBuffer16
{
  uint8_t storage[0x10];
  uint8_t *begin;
  uint8_t *last;

  InlineBuffer16()
  {
    begin = storage;
    last = storage - 1;
  }
};

struct ExpDescription
{
  uint32_t kind;
  uint32_t pad04;
  uint32_t info;
  uint8_t pad0c[0x2c];
  uint64_t unk38;
  InlineBuffer16 buf;
  uint32_t type;
  uint32_t pad64;
  uint64_t typeInfo;

  ExpDescription() : kind(0), unk38(0xffffffffffffffffULL)
  {
    typeInfo = 0;
    type = 0xffffffff;
    info = 0;
  }

  ExpDescription(uint32_t k, uint32_t i, uint32_t t, uint64_t ti)
    : kind(k), unk38(0xffffffffffffffffULL)
  {
    type = t;
    typeInfo = ti;
    info = i;
  }
};

struct ConstructorState
{
  ExpDescription exp;
  ExpDescription *topExp;
  uint64_t unk78;
  uint32_t m_pendingArrayStores;
  uint8_t pad84[0x4c];
  InlineBuffer16 buf;
  uint8_t padf0[0x10];
  uint32_t pc;
  uint32_t pad104;
  uint64_t m_structProto;

  ConstructorState(ExpDescription *top, uint32_t codePc)
    : topExp(top), unk78(0), m_pendingArrayStores(0), pc(codePc), m_structProto(0) {}
};

struct StructProto
{
  uint8_t pad00[0x14];
  uint16_t m_protoIndex;
};

struct CodeGenerator
{
  uint8_t pad00[0x28];
  int32_t flag28;
  uint8_t pad2c[0x24];
  uint8_t ctorStates[0x470];
  ConstructorState *currentCtor;
  uint8_t pad4c8[0x8e50];
  StructProto *structType;
};

extern ExpDescription *hkbInternal_hks_CodeGenerator_getTopExp(CodeGenerator *);
extern uint32_t hkbInternal_hks_CodeGenerator_appendCodeABC(CodeGenerator *, uint32_t, int32_t, int32_t, int32_t);
extern uint32_t hkbInternal_hks_CodeGenerator_appendCodeABx(CodeGenerator *, uint32_t, int32_t, uint32_t);
extern void hkbInternal_hks_CodeGenerator_fixExpressionToNextRegister(CodeGenerator *, ExpDescription *);
extern ConstructorState *hkbInternal_hks_HksDynamicVector_increment_ConstructorState(void *);

inline void *operator new(size_t, void *p) { return p; }
inline void operator delete(void *, void *) {}

void hkbInternal_hks_CodeGenerator_onConstructorStart(CodeGenerator *self)
{
  if (self->flag28 != 0 && self->structType != 0) {
    uint32_t pc = hkbInternal_hks_CodeGenerator_appendCodeABC(self, hkbInternal::hks::HKS_OPCODE_NEWSTRUCT, 0, 0, 0);
    hkbInternal_hks_CodeGenerator_appendCodeABx(self, 0x4c, 0, self->structType->m_protoIndex);
    ConstructorState *state = hkbInternal_hks_HksDynamicVector_increment_ConstructorState(self->ctorStates);
    if (state != 0) {
      new (state) ConstructorState(hkbInternal_hks_CodeGenerator_getTopExp(self), pc);
    }
    self->currentCtor->m_structProto = (uint64_t)self->structType;
    ExpDescription *top = hkbInternal_hks_CodeGenerator_getTopExp(self);
    if (top != 0) {
      new (top) ExpDescription(0xc, pc, 0xc, (uint64_t)self->structType);
    }
    self->structType = 0;
  }
  else {
    uint32_t pc = hkbInternal_hks_CodeGenerator_appendCodeABC(self, hkbInternal::hks::HKS_OPCODE_NEWTABLE, 0, 0, 0);
    ConstructorState *state = hkbInternal_hks_HksDynamicVector_increment_ConstructorState(self->ctorStates);
    if (state != 0) {
      new (state) ConstructorState(hkbInternal_hks_CodeGenerator_getTopExp(self), pc);
    }
    ExpDescription *top = hkbInternal_hks_CodeGenerator_getTopExp(self);
    if (top != 0) {
      new (top) ExpDescription(0xc, pc, 5, 0);
    }
  }
  hkbInternal_hks_CodeGenerator_fixExpressionToNextRegister(self, hkbInternal_hks_CodeGenerator_getTopExp(self));
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onConstructorStart

// @f4 0x141a25130  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:527
namespace ns_hkbInternal_hks_CodeGenerator_onExpressionDots {
namespace hkbInternal
{
namespace hks
{

// src: PC_PDB_2019 (enum name)
enum Opcode
{
    // src: reasoned name
    OP_VARARG = 0x43
};

// src: PC_PDB_2019 (class name)
template <class T, int N, int M>
class HksDynamicDestructVector
{
public:
    uint64_t unk000; uint64_t unk008; uint64_t unk010; uint64_t unk018; uint64_t unk020; uint64_t unk028;
    uint64_t unk030; uint64_t unk038; uint64_t unk040; uint64_t unk048; uint64_t unk050; uint64_t unk058;
    uint64_t unk060; uint64_t unk068; uint64_t unk070; uint64_t unk078; uint64_t unk080; uint64_t unk088;
    uint64_t unk090; uint64_t unk098; uint64_t unk0A0; uint64_t unk0A8; uint64_t unk0B0; uint64_t unk0B8;
    uint64_t unk0C0; uint64_t unk0C8; uint64_t unk0D0; uint64_t unk0D8; uint64_t unk0E0; uint64_t unk0E8;
    uint64_t unk0F0; uint64_t unk0F8; uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118;
    uint64_t unk120; uint64_t unk128; uint64_t unk130; uint64_t unk138; uint64_t unk140; uint64_t unk148;
    uint64_t unk150; uint64_t unk158; uint64_t unk160; uint64_t unk168; uint64_t unk170; uint64_t unk178;
    uint64_t unk180; uint64_t unk188; uint64_t unk190; uint64_t unk198; uint64_t unk1A0; uint64_t unk1A8;
    uint64_t unk1B0; uint64_t unk1B8; uint64_t unk1C0; uint64_t unk1C8; uint64_t unk1D0; uint64_t unk1D8;
    uint64_t unk1E0; uint64_t unk1E8; uint64_t unk1F0; uint64_t unk1F8; uint64_t unk200; uint64_t unk208;
    uint64_t unk210; uint64_t unk218; uint64_t unk220; uint64_t unk228; uint64_t unk230; uint64_t unk238;
    uint64_t unk240; uint64_t unk248; uint64_t unk250; uint64_t unk258; uint64_t unk260; uint64_t unk268;
    uint64_t unk270; uint64_t unk278; uint64_t unk280; uint64_t unk288; uint64_t unk290; uint64_t unk298;
    uint64_t unk2A0; uint64_t unk2A8; uint64_t unk2B0; uint64_t unk2B8; uint64_t unk2C0; uint64_t unk2C8;
    uint64_t unk2D0; uint64_t unk2D8; uint64_t unk2E0; uint64_t unk2E8; uint64_t unk2F0; uint64_t unk2F8;
    uint64_t unk300; uint64_t unk308; uint64_t unk310; uint64_t unk318; uint64_t unk320; uint64_t unk328;
    uint64_t unk330; uint64_t unk338; uint64_t unk340; uint64_t unk348; uint64_t unk350; uint64_t unk358;
    uint64_t unk360; uint64_t unk368; uint64_t unk370; uint64_t unk378; uint64_t unk380; uint64_t unk388;
    uint64_t unk390; uint64_t unk398; uint64_t unk3A0; uint64_t unk3A8;
    // src: reasoned name
    T* m_top;
};

// src: PC_PDB_2019 (class name)
class CodeGenerator
{
public:
    // src: reasoned name
    enum ExpressionKind
    {
        // src: reasoned name
        EXP_VARARG = 0xF
    };

    // src: reasoned name
    enum ExpressionType
    {
        // src: reasoned name
        EXPTYPE_ANY = -1
    };

    // src: reasoned name
    struct JumpList
    {
        JumpList()
            : m_first(m_buffer)
            , m_last(m_buffer - 1)
        {
        }

        char m_buffer[16];
        char* m_first;
        char* m_last;
    };

    // src: PC_PDB_2019 (class name)
    class ExpDescription
    {
    public:
        ExpDescription(ExpressionKind kind, int info, ExpressionType type)
            : m_kind(kind)
            , m_trueJumps(-1)
            , m_falseJumps(-1)
        {
            m_typeInfo = 0;
            m_type = type;
            m_info = info;
        }

        ExpressionKind m_kind;
        int32_t unk04;
        int32_t m_info;
        int32_t unk0C;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        int32_t m_trueJumps;
        int32_t m_falseJumps;
        JumpList m_jumps;
        ExpressionType m_type;
        int32_t unk64;
        uint64_t m_typeInfo;
    };

    // src: PC_PDB_2019 (class name)
    class FunctionGenerationState
    {
    public:
        uint64_t unk000; uint64_t unk008; uint64_t unk010; uint64_t unk018; uint64_t unk020; uint64_t unk028;
        uint64_t unk030; uint64_t unk038; uint64_t unk040; uint64_t unk048; uint64_t unk050; uint64_t unk058;
        uint64_t unk060; uint64_t unk068; uint64_t unk070; uint64_t unk078; uint64_t unk080; uint64_t unk088;
        uint64_t unk090; uint64_t unk098; uint64_t unk0A0; uint64_t unk0A8; uint64_t unk0B0; uint64_t unk0B8;
        uint64_t unk0C0; uint64_t unk0C8; uint64_t unk0D0; uint64_t unk0D8; uint64_t unk0E0; uint64_t unk0E8;
        uint64_t unk0F0; uint64_t unk0F8; uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118;
        uint64_t unk120; uint64_t unk128; uint64_t unk130; uint64_t unk138; uint64_t unk140; uint64_t unk148;
        uint64_t unk150; uint64_t unk158; uint64_t unk160; uint64_t unk168; uint64_t unk170; uint64_t unk178;
        uint64_t unk180; uint64_t unk188; uint64_t unk190; uint64_t unk198; uint64_t unk1A0; uint64_t unk1A8;
        uint64_t unk1B0; uint64_t unk1B8; uint64_t unk1C0; uint64_t unk1C8; uint64_t unk1D0; uint64_t unk1D8;
        uint64_t unk1E0; uint64_t unk1E8; uint64_t unk1F0; uint64_t unk1F8; uint64_t unk200; uint64_t unk208;
        uint64_t unk210; uint64_t unk218; uint64_t unk220; uint64_t unk228; uint64_t unk230; uint64_t unk238;
        uint64_t unk240; uint64_t unk248; uint64_t unk250; uint64_t unk258; uint64_t unk260; uint64_t unk268;
        uint64_t unk270; uint64_t unk278; uint64_t unk280; uint64_t unk288; uint64_t unk290; uint64_t unk298;
        uint64_t unk2A0; uint64_t unk2A8; uint64_t unk2B0; uint64_t unk2B8; uint64_t unk2C0; uint64_t unk2C8;
        uint64_t unk2D0; uint64_t unk2D8; uint64_t unk2E0; uint64_t unk2E8; uint64_t unk2F0; uint64_t unk2F8;
        uint64_t unk300; uint64_t unk308; uint64_t unk310; uint64_t unk318; uint64_t unk320; uint64_t unk328;
        uint64_t unk330; uint64_t unk338; uint64_t unk340; uint64_t unk348; uint64_t unk350; uint64_t unk358;
        uint64_t unk360; uint64_t unk368; uint64_t unk370; uint64_t unk378; uint64_t unk380; uint64_t unk388;
        uint64_t unk390; uint64_t unk398; uint64_t unk3A0; uint64_t unk3A8; uint64_t unk3B0; uint64_t unk3B8;
        uint64_t unk3C0; uint64_t unk3C8; uint64_t unk3D0; uint64_t unk3D8; uint64_t unk3E0; uint64_t unk3E8;
        uint64_t unk3F0; uint64_t unk3F8; uint64_t unk400; uint64_t unk408; uint64_t unk410; uint64_t unk418;
        uint64_t unk420; uint64_t unk428; uint64_t unk430; uint64_t unk438; uint64_t unk440; uint64_t unk448;
        uint64_t unk450; uint64_t unk458; uint64_t unk460; uint64_t unk468; uint64_t unk470; uint64_t unk478;
        uint64_t unk480; uint64_t unk488; uint64_t unk490; uint64_t unk498; uint64_t unk4A0; uint64_t unk4A8;
        uint64_t unk4B0; uint64_t unk4B8; uint64_t unk4C0; uint64_t unk4C8; uint64_t unk4D0; uint64_t unk4D8;
        uint64_t unk4E0; uint64_t unk4E8; uint64_t unk4F0; uint64_t unk4F8; uint64_t unk500; uint64_t unk508;
        uint64_t unk510; uint64_t unk518; uint64_t unk520; uint64_t unk528; uint64_t unk530; uint64_t unk538;
        uint64_t unk540; uint64_t unk548; uint64_t unk550; uint64_t unk558; uint64_t unk560; uint64_t unk568;
        uint64_t unk570; uint64_t unk578; uint64_t unk580; uint64_t unk588; uint64_t unk590; uint64_t unk598;
        uint64_t unk5A0; uint64_t unk5A8; uint64_t unk5B0; uint64_t unk5B8; uint64_t unk5C0; uint64_t unk5C8;
        uint64_t unk5D0; uint64_t unk5D8; uint64_t unk5E0; uint64_t unk5E8; uint64_t unk5F0; uint64_t unk5F8;
        uint64_t unk600; uint64_t unk608; uint64_t unk610; uint64_t unk618; uint64_t unk620; uint64_t unk628;
        uint64_t unk630; uint64_t unk638; uint64_t unk640; uint64_t unk648; uint64_t unk650; uint64_t unk658;
        uint64_t unk660; uint64_t unk668; uint64_t unk670; uint64_t unk678; uint64_t unk680; uint64_t unk688;
        uint64_t unk690; uint64_t unk698; uint64_t unk6A0; uint64_t unk6A8; uint64_t unk6B0; uint64_t unk6B8;
        uint64_t unk6C0; uint64_t unk6C8; uint64_t unk6D0; uint64_t unk6D8; uint64_t unk6E0; uint64_t unk6E8;
        uint64_t unk6F0; uint64_t unk6F8; uint64_t unk700; uint64_t unk708; uint64_t unk710; uint64_t unk718;
        uint64_t unk720; uint64_t unk728; uint64_t unk730; uint64_t unk738; uint64_t unk740; uint64_t unk748;
        uint64_t unk750; uint64_t unk758; uint64_t unk760; uint64_t unk768; uint64_t unk770; uint64_t unk778;
        uint64_t unk780; uint64_t unk788; uint64_t unk790; uint64_t unk798; uint64_t unk7A0; uint64_t unk7A8;
        uint64_t unk7B0; uint64_t unk7B8; uint64_t unk7C0; uint64_t unk7C8; uint64_t unk7D0; uint64_t unk7D8;
        uint64_t unk7E0; uint64_t unk7E8; uint64_t unk7F0; uint64_t unk7F8; uint64_t unk800; uint64_t unk808;
        uint64_t unk810; uint64_t unk818; uint64_t unk820; uint64_t unk828; uint64_t unk830; uint64_t unk838;
        uint64_t unk840; uint64_t unk848; uint64_t unk850; uint64_t unk858; uint64_t unk860; uint64_t unk868;
        uint64_t unk870; uint64_t unk878; uint64_t unk880; uint64_t unk888; uint64_t unk890; uint64_t unk898;
        uint64_t unk8A0; uint64_t unk8A8; uint64_t unk8B0; uint64_t unk8B8; uint64_t unk8C0; uint64_t unk8C8;
        uint64_t unk8D0; uint64_t unk8D8; uint64_t unk8E0; uint64_t unk8E8; uint64_t unk8F0; uint64_t unk8F8;
        uint64_t unk900; uint64_t unk908; uint64_t unk910; uint64_t unk918; uint64_t unk920; uint64_t unk928;
        uint64_t unk930; uint64_t unk938; uint64_t unk940; uint64_t unk948; uint64_t unk950; uint64_t unk958;
        uint64_t unk960; uint64_t unk968; uint64_t unk970; uint64_t unk978; uint64_t unk980; uint64_t unk988;
        uint64_t unk990; uint64_t unk998; uint64_t unk9A0; uint64_t unk9A8; uint64_t unk9B0; uint64_t unk9B8;
        uint64_t unk9C0; uint64_t unk9C8; uint64_t unk9D0; uint64_t unk9D8; uint64_t unk9E0; uint64_t unk9E8;
        uint64_t unk9F0; uint64_t unk9F8; uint64_t unkA00; uint64_t unkA08; uint64_t unkA10; uint64_t unkA18;
        uint64_t unkA20; uint64_t unkA28; uint64_t unkA30; uint64_t unkA38; uint64_t unkA40; uint64_t unkA48;
        uint64_t unkA50; uint64_t unkA58; uint64_t unkA60; uint64_t unkA68; uint64_t unkA70; uint64_t unkA78;
        uint64_t unkA80; uint64_t unkA88; uint64_t unkA90; uint64_t unkA98; uint64_t unkAA0; uint64_t unkAA8;
        uint64_t unkAB0; uint64_t unkAB8; uint64_t unkAC0; uint64_t unkAC8; uint64_t unkAD0; uint64_t unkAD8;
        uint64_t unkAE0; uint64_t unkAE8; uint64_t unkAF0; uint64_t unkAF8; uint64_t unkB00; uint64_t unkB08;
        uint64_t unkB10; uint64_t unkB18; uint64_t unkB20; uint64_t unkB28; uint64_t unkB30; uint64_t unkB38;
        uint64_t unkB40; uint64_t unkB48; uint64_t unkB50; uint64_t unkB58; uint64_t unkB60; uint64_t unkB68;
        uint64_t unkB70; uint64_t unkB78; uint64_t unkB80; uint64_t unkB88; uint64_t unkB90; uint64_t unkB98;
        uint64_t unkBA0; uint64_t unkBA8; uint64_t unkBB0; uint64_t unkBB8; uint64_t unkBC0; uint64_t unkBC8;
        uint64_t unkBD0; uint64_t unkBD8; uint64_t unkBE0; uint64_t unkBE8; uint64_t unkBF0; uint64_t unkBF8;
        uint64_t unkC00; uint64_t unkC08; uint64_t unkC10; uint64_t unkC18; uint64_t unkC20; uint64_t unkC28;
        uint64_t unkC30; uint64_t unkC38; uint64_t unkC40; uint64_t unkC48; uint64_t unkC50; uint64_t unkC58;
        uint64_t unkC60; uint64_t unkC68; uint64_t unkC70; uint64_t unkC78; uint64_t unkC80; uint64_t unkC88;
        uint64_t unkC90; uint64_t unkC98; uint64_t unkCA0; uint64_t unkCA8; uint64_t unkCB0; uint64_t unkCB8;
        uint64_t unkCC0; uint64_t unkCC8; uint64_t unkCD0; uint64_t unkCD8; uint64_t unkCE0; uint64_t unkCE8;
        uint64_t unkCF0; uint64_t unkCF8; uint64_t unkD00; uint64_t unkD08; uint64_t unkD10; uint64_t unkD18;
        uint64_t unkD20; uint64_t unkD28; uint64_t unkD30; uint64_t unkD38; uint64_t unkD40; uint64_t unkD48;
        uint64_t unkD50; uint64_t unkD58; uint64_t unkD60; uint64_t unkD68; uint64_t unkD70; uint64_t unkD78;
        uint64_t unkD80; uint64_t unkD88; uint64_t unkD90; uint64_t unkD98; uint64_t unkDA0; uint64_t unkDA8;
        uint64_t unkDB0; uint64_t unkDB8; uint64_t unkDC0; uint64_t unkDC8; uint64_t unkDD0; uint64_t unkDD8;
        uint64_t unkDE0; uint64_t unkDE8; uint64_t unkDF0; uint64_t unkDF8; uint64_t unkE00; uint64_t unkE08;
        uint64_t unkE10; uint64_t unkE18; uint64_t unkE20; uint64_t unkE28; uint64_t unkE30; uint64_t unkE38;
        uint64_t unkE40; uint64_t unkE48; uint64_t unkE50; uint64_t unkE58; uint64_t unkE60; uint64_t unkE68;
        uint64_t unkE70; uint64_t unkE78; uint64_t unkE80; uint64_t unkE88; uint64_t unkE90; uint64_t unkE98;
        uint64_t unkEA0; uint64_t unkEA8; uint64_t unkEB0; uint64_t unkEB8; uint64_t unkEC0; uint64_t unkEC8;
        uint64_t unkED0; uint64_t unkED8; uint64_t unkEE0; uint64_t unkEE8; uint64_t unkEF0; uint64_t unkEF8;
        uint64_t unkF00; uint64_t unkF08; uint64_t unkF10; uint64_t unkF18; uint64_t unkF20; uint64_t unkF28;
        uint64_t unkF30; uint64_t unkF38; uint64_t unkF40; uint64_t unkF48; uint64_t unkF50;
        // src: reasoned name
        uint8_t m_isVararg;
    };

    virtual ~CodeGenerator();
    // src: PC_PDB_2019 0x141a25130
    virtual void onExpressionDots();

protected:
    // src: PC_PDB_2019 0x141a26c70
    FunctionGenerationState& getTopFun() const;
    // src: PC_PDB_2019 0x141a26c50
    HksDynamicDestructVector<ExpDescription, 8, 2>& getExpStack() const;
    // src: PC_PDB_2019 0x141a272b0
    void checkCondition(int condition, const char* message);
    // src: PC_PDB_2019 0x141a26f80
    unsigned int appendCodeABC(Opcode opcode, int a, int b, int c);
};

// src: PC_PDB_2019 0x141a25130
void CodeGenerator::onExpressionDots()
{
    checkCondition(getTopFun().m_isVararg, "cannot use '...' outside a vararg function");
    new (getExpStack().m_top) ExpDescription(EXP_VARARG, appendCodeABC(OP_VARARG, 0, 1, 0), EXPTYPE_ANY);
    getTopFun().m_isVararg &= ~4;
}

}
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onExpressionDots

// @f4 0x141a2a3a0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:2352
namespace ns_hkbInternal_hks_CodeGenerator_initConstantStringExpression {
namespace hkbInternal { namespace hks {

class InternString;

template <class T, int N>
struct HksStaticVector
{
    HksStaticVector() throw() : m_end(&m_data[0]), m_last(&m_data[-1]) {}
    T m_data[N];
    T* m_end;
    T* m_last;
};

class CodeGenerator
{
public:
    class ExpDescription
    {
    public:
        explicit ExpDescription(unsigned int idx) throw()
            : kind(4), trueExit(-1), falseExit(-1), structLookupChain()
        {
            inferredProto = 0;
            inferredType = 4;
            dataIndex = idx;
        }

        int kind;                       // 0x00
        int pad04;
        unsigned int dataIndex;         // 0x08
        char pad0c[0x38 - 0x0c];
        int trueExit;                   // 0x38
        int falseExit;                  // 0x3c
        HksStaticVector<unsigned char, 16> structLookupChain;   // 0x40
        int inferredType;               // 0x60
        int pad64;
        void* inferredProto;            // 0x68
    };

protected:
    unsigned int resolveConstant(InternString* str);
    void initConstantStringExpression(ExpDescription& exp, InternString* str);
};

// src: PC_PDB_2019 0x141a2a3a0
void CodeGenerator::initConstantStringExpression(ExpDescription& exp, InternString* str)
{
    new (&exp) ExpDescription(resolveConstant(str));
}

}}
}   // namespace ns_hkbInternal_hks_CodeGenerator_initConstantStringExpression

// @f4 0x141a35fc0  Havok/script/vm/virtualmachine/visitors/HeapVisualizer.cpp:61
namespace ns_hkbInternal_hks_HeapVisualizer_ctor {
namespace hkbInternal {

struct lua_State;
struct HksFile;

typedef void* (*HksAllocFn)(void* ud, void* ptr, size_t osize, size_t nsize);

HksAllocFn hksi_lua_getallocf(lua_State* L, void** ud);
HksFile* hksf_fopen(const char* filename, const char* mode, HksAllocFn alloc, void* ud);
int hksi_luaL_error(lua_State* L, const char* fmt, ...);

extern const char str_w[];      // fopen mode
extern const char str_havokscriptheap[];      // header text

namespace hks {

class Visitor
{
public:
    Visitor(lua_State* L) : m_unused(0), m_L(L) {}
    virtual ~Visitor();
    void visit(lua_State* L);

    void* m_unused;         // 0x08
    lua_State* m_L;         // 0x10
};

class HeapVisualizer : public Visitor
{
public:
    HeapVisualizer(lua_State* L, const char* filename);

    HksFile* m_file;        // 0x18
    lua_State* m_root;      // 0x20

private:
    void write(const char* fmt, ...);
};

// src: PC_PDB_2019 0x141a35fc0
HeapVisualizer::HeapVisualizer(lua_State* L, const char* filename)
    : Visitor(L), m_root(L)
{
    void* allocatorUD;
    HksAllocFn allocator = hksi_lua_getallocf(L, &allocatorUD);
    m_file = hksf_fopen(filename, str_w, allocator, allocatorUD);
    if (!m_file)
    {
        hksi_luaL_error(m_root, "Error opening %s in HeapVisualizer", filename);
        return;
    }
    write(str_havokscriptheap);
    visit(m_root);
}

}}
}   // namespace ns_hkbInternal_hks_HeapVisualizer_ctor

// @f4 0x141a43840  Havok/script/vm/luaplus/luafunction.h:83
namespace ns_hkbInternal_LuaPlus_LuaFunction_void_operator_call_hkbScriptInternal {
namespace hkbInternal
{

// src: PDB 1.10.155
union HksValue
{
    void *ptr;
    float number;
    unsigned int native;
    int boolean;
};

// src: PDB 1.10.155
struct HksObject
{
    unsigned int t;
    HksValue v;
};

namespace hks
{

// src: PDB 1.10.155
struct GenericChunkHeader
{
    unsigned __int64 m_flags;
};

// src: PDB 1.10.155
struct ChunkHeader : GenericChunkHeader
{
    ChunkHeader *m_next;
};

// src: PDB 1.10.155
struct CallStack
{
    void *m_records;
    void *m_lastrecord;
    void *m_current;
    const void *m_current_lua_pc;
    const void *m_hook_return_addr;
    int m_hook_level;
};

// src: PDB 1.10.155
struct ApiStack
{
    HksObject *top;
    HksObject *base;
    HksObject *alloc_top;
    HksObject *bottom;
};

}

// src: PDB 1.10.155
struct lua_State : hks::ChunkHeader
{
    void *m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

int lua_pcall(lua_State *state, int nargs, int nresults, int errfunc);

namespace LuaPlus
{

// src: PDB 1.10.155
class LuaObject
{
public:
    ~LuaObject();

    lua_State *m_state;
    HksObject m_object;
    LuaObject *m_next;
    LuaObject *m_prev;
};

void ReportError(lua_State *state);

// src: PDB 1.10.155
template <typename RT>
class LuaFunction
{
public:
    template <typename T1>
    RT operator()(T1 p1);

    LuaObject m_functionObj;
};

// The inline forms of lua_gettop (0x141a55fc0) and lua_settop (0x141a56580) that this unit expands.
inline int hksi_lua_gettop(lua_State *state)
{
    return (int)(state->m_apistack.top - state->m_apistack.base);
}

inline void hksi_lua_settop(lua_State *state, int level)
{
    if (level >= 0)
    {
        HksObject *end = state->m_apistack.base + level;
        for (HksObject *object = state->m_apistack.top; object < end; ++object)
            object->t = 0;
        state->m_apistack.top = end;
    }
    else
    {
        state->m_apistack.top += level + 1;
    }
}

inline void PushObject(lua_State *state, const HksObject &object)
{
    HksObject *top = state->m_apistack.top;
    *top = object;
    state->m_apistack.top = top + 1;
}

// Restores the stack top on scope exit.
class LuaAutoBlock
{
public:
    LuaAutoBlock(lua_State *state) : m_state(state), m_stackTop(hksi_lua_gettop(state)) {}
    ~LuaAutoBlock() { hksi_lua_settop(m_state, m_stackTop); }

    lua_State *m_state;
    int m_stackTop;
};

// src: PC_PDB_2019 0x141a43840
template <>
template <>
void LuaFunction<void>::operator()<LuaObject>(LuaObject p1)
{
    lua_State *state = m_functionObj.m_state;
    LuaAutoBlock autoBlock(state);
    PushObject(m_functionObj.m_state, m_functionObj.m_object);
    PushObject(state, p1.m_object);
    if (lua_pcall(state, 1, 0, 0) != 0)
        ReportError(state);
}

}

}
}   // namespace ns_hkbInternal_LuaPlus_LuaFunction_void_operator_call_hkbScriptInternal

// @f4 0x141a439f0  Havok/script/vm/luaplus/luafunction.h:116
namespace ns_hkbInternal_LuaPlus_LuaFunction_void_operator_call_int_hkbScriptInternal_2 {
namespace hkbInternal
{
struct lua_State;

namespace hks
{
// src: PC_PDB_2019 hkbInternal::hks::GenericChunkHeader
class GenericChunkHeader
{
public:
    unsigned __int64 m_flags;
};

// src: PC_PDB_2019 hkbInternal::hks::ChunkHeader
class ChunkHeader : public GenericChunkHeader
{
public:
    ChunkHeader* m_next;
};

struct HksGlobal;
struct UpValue;
struct CallSite;
struct InternString;
struct cclosure;
struct HksClosure;
struct UserData;
struct HashTable;
struct StructInst;
}

struct hksInstruction;

// src: PC_PDB_2019 hkbInternal::HksValue
union HksValue
{
    hks::cclosure* cClosure;
    hks::HksClosure* closure;
    hks::UserData* userData;
    hks::HashTable* table;
    hks::StructInst* tstruct;
    hks::InternString* str;
    lua_State* thread;
    void* ptr;
    float number;
    unsigned int native;
    int boolean;
};

// src: PC_PDB_2019 hkbInternal::HksObject
struct HksObject
{
    unsigned int t;
    HksValue v;
};

namespace hks
{

// src: PC_PDB_2019 hkbInternal::hks::CallStack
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

// src: PC_PDB_2019 hkbInternal::hks::ApiStack
struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* alloc_top;
    HksObject* bottom;
};
}

// src: PC_PDB_2019 hkbInternal::lua_State (fields up to m_apistack)
struct lua_State : public hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

int lua_pcall(lua_State* L, int nargs, int nresults, int errfunc);

// src: reasoned (Lua API stack size)
inline int lua_gettop(lua_State* L)
{
    return (int)(L->m_apistack.top - L->m_apistack.base);
}

// src: reasoned (Lua API stack resize, new slots nil)
inline void lua_settop(lua_State* L, int idx)
{
    if (idx >= 0)
    {
        HksObject* newTop = L->m_apistack.base + idx;
        for (HksObject* o = L->m_apistack.top; o < newTop; ++o)
            o->t = 0;
        L->m_apistack.top = newTop;
    }
    else
    {
        L->m_apistack.top += idx + 1;
    }
}

namespace LuaPlus
{
// src: PC_PDB_2019 hkbInternal::LuaPlus::LuaState (empty: stands for lua_State)
class LuaState
{
};

void ReportError(lua_State* L);

// src: PC_PDB_2019 hkbInternal::LuaPlus::LuaObject
class LuaObject
{
public:
    ~LuaObject();
    lua_State* GetCState() const { return (lua_State*)m_state; } // src: reasoned (LuaState is the C state)
    void Push() const { Push(GetCState()); } // src: reasoned
    void Push(lua_State* L) const // src: reasoned
    {
        HksObject* top = L->m_apistack.top;
        *top = m_object;
        L->m_apistack.top = top + 1;
    }

    LuaState* m_state;
    HksObject m_object;
    LuaObject* m_next;
    LuaObject* m_prev;
};

// src: PC_PDB_2019 hkbInternal::LuaPlus::LuaAutoBlock
class LuaAutoBlock
{
public:
    LuaAutoBlock(lua_State* state) : m_state(state), m_top(lua_gettop(state)) {}
    ~LuaAutoBlock() { lua_settop(m_state, m_top); }

    lua_State* m_state;
    const int m_top;
};

// src: reasoned (LuaPlus call dispatch pushers)
namespace LPCD
{
inline void Push(lua_State* L, const LuaObject& value) { value.Push(L); }
inline void Push(lua_State* L, int value)
{
    HksObject* top = L->m_apistack.top;
    top->t = 3;
    top->v.number = (float)value;
    L->m_apistack.top = top + 1;
}
}

template <typename RT> class LuaFunction;

// src: PC_PDB_2019 hkbInternal::LuaPlus::LuaFunction<void>
template <> class LuaFunction<void>
{
public:
    template <typename P1, typename P2, typename P3>
    void operator()(P1 p1, P2 p2, P3 p3);

    LuaObject m_functionObj;
};

// src: PC_PDB_2019 0x141a439f0
template <>
void LuaFunction<void>::operator()<LuaObject, int, LuaObject>(LuaObject p1, int p2, LuaObject p3)
{
    lua_State* L = m_functionObj.GetCState();
    LuaAutoBlock autoBlock(L);
    m_functionObj.Push();
    LPCD::Push(L, p1);
    LPCD::Push(L, p2);
    LPCD::Push(L, p3);
    if (lua_pcall(L, 3, 0, 0))
        ReportError(L);
}
}
}
}   // namespace ns_hkbInternal_LuaPlus_LuaFunction_void_operator_call_int_hkbScriptInternal_2

// @f4 0x141a43b00  Havok/script/vm/luaplus/luafunction.h:99
namespace ns_hkbInternal_LuaPlus_LuaFunction_void_operator_call_hkbScriptInternal_2 {
namespace hkbInternal
{
struct lua_State;

namespace hks
{
// src: PC_PDB_2019 hkbInternal::hks::GenericChunkHeader
class GenericChunkHeader
{
public:
    unsigned __int64 m_flags;
};

// src: PC_PDB_2019 hkbInternal::hks::ChunkHeader
class ChunkHeader : public GenericChunkHeader
{
public:
    ChunkHeader* m_next;
};

struct HksGlobal;
struct UpValue;
struct CallSite;
struct InternString;
struct cclosure;
struct HksClosure;
struct UserData;
struct HashTable;
struct StructInst;
}

struct hksInstruction;

// src: PC_PDB_2019 hkbInternal::HksValue
union HksValue
{
    hks::cclosure* cClosure;
    hks::HksClosure* closure;
    hks::UserData* userData;
    hks::HashTable* table;
    hks::StructInst* tstruct;
    hks::InternString* str;
    lua_State* thread;
    void* ptr;
    float number;
    unsigned int native;
    int boolean;
};

// src: PC_PDB_2019 hkbInternal::HksObject
struct HksObject
{
    unsigned int t;
    HksValue v;
};

namespace hks
{

// src: PC_PDB_2019 hkbInternal::hks::CallStack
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

// src: PC_PDB_2019 hkbInternal::hks::ApiStack
struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* alloc_top;
    HksObject* bottom;
};
}

// src: PC_PDB_2019 hkbInternal::lua_State (fields up to m_apistack)
struct lua_State : public hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

int lua_pcall(lua_State* L, int nargs, int nresults, int errfunc);

// src: reasoned (Lua API stack size)
inline int lua_gettop(lua_State* L)
{
    return (int)(L->m_apistack.top - L->m_apistack.base);
}

// src: reasoned (Lua API stack resize, new slots nil)
inline void lua_settop(lua_State* L, int idx)
{
    if (idx >= 0)
    {
        HksObject* newTop = L->m_apistack.base + idx;
        for (HksObject* o = L->m_apistack.top; o < newTop; ++o)
            o->t = 0;
        L->m_apistack.top = newTop;
    }
    else
    {
        L->m_apistack.top += idx + 1;
    }
}

namespace LuaPlus
{
// src: PC_PDB_2019 hkbInternal::LuaPlus::LuaState (empty: stands for lua_State)
class LuaState
{
};

void ReportError(lua_State* L);

// src: PC_PDB_2019 hkbInternal::LuaPlus::LuaObject
class LuaObject
{
public:
    ~LuaObject();
    lua_State* GetCState() const { return (lua_State*)m_state; } // src: reasoned (LuaState is the C state)
    void Push() const { Push(GetCState()); } // src: reasoned
    void Push(lua_State* L) const // src: reasoned
    {
        HksObject* top = L->m_apistack.top;
        *top = m_object;
        L->m_apistack.top = top + 1;
    }

    LuaState* m_state;
    HksObject m_object;
    LuaObject* m_next;
    LuaObject* m_prev;
};

// src: PC_PDB_2019 hkbInternal::LuaPlus::LuaAutoBlock
class LuaAutoBlock
{
public:
    LuaAutoBlock(lua_State* state) : m_state(state), m_top(lua_gettop(state)) {}
    ~LuaAutoBlock() { lua_settop(m_state, m_top); }

    lua_State* m_state;
    const int m_top;
};

// src: reasoned (LuaPlus call dispatch pushers)
namespace LPCD
{
inline void Push(lua_State* L, const LuaObject& value) { value.Push(L); }
}

template <typename RT> class LuaFunction;

// src: PC_PDB_2019 hkbInternal::LuaPlus::LuaFunction<void>
template <> class LuaFunction<void>
{
public:
    template <typename P1, typename P2>
    void operator()(P1 p1, P2 p2);

    LuaObject m_functionObj;
};

// src: PC_PDB_2019 0x141a43b00
template <>
void LuaFunction<void>::operator()<LuaObject, LuaObject>(LuaObject p1, LuaObject p2)
{
    lua_State* L = m_functionObj.GetCState();
    LuaAutoBlock autoBlock(L);
    m_functionObj.Push();
    LPCD::Push(L, p1);
    LPCD::Push(L, p2);
    if (lua_pcall(L, 2, 0, 0))
        ReportError(L);
}
}
}
}   // namespace ns_hkbInternal_LuaPlus_LuaFunction_void_operator_call_hkbScriptInternal_2

// @f4 0x141a43c00  Havok/script/vm/luaplus/LuaObject.cpp:215
namespace ns_hkbInternal_LuaPlus_LuaObject_GetByType_int_1 {
namespace hkbInternal
{
    struct lua_State;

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
        class CallStack
        {
        public:
            void growApiStack(lua_State* s, int n);

            void* m_records;
            void* m_lastrecord;
            void* m_current;
            void* m_current_lua_pc;
            void* m_hook_return_addr;
            int m_hook_level;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
            HksObject* alloc_top;
            HksObject* bottom;
        };

        enum
        {
            TNIL = 0,
            TBOOLEAN = 1,
            TLIGHTUSERDATA = 2,
            TNUMBER = 3
        };
    }

    struct lua_State
    {
        void* m_global;
        void* m_cEnv;
        void* m_debugHook;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
    };

    // API stack pushes (hks inlines these).
    inline void hks_pushobject(lua_State* L, const HksObject& o)
    {
        HksObject* top = L->m_apistack.top;
        *top = o;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnumber(lua_State* L, float n)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNUMBER;
        top->v.number = n;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnil(lua_State* L)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNIL;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushboolean(lua_State* L, bool b)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TBOOLEAN;
        top->v.boolean = b != 0;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushlightuserdata(lua_State* L, void* p)
    {
        HksObject* top = L->m_apistack.top;
        top->v.ptr = p;
        top->t = hks::TLIGHTUSERDATA;
        L->m_apistack.top = top + 1;
    }

    void hksi_lua_pushlstring(lua_State* s, const char* str, size_t l);

    inline void hks_pushstring(lua_State* L, const char* s)
    {
        if (!s)
        {
            hks_pushnil(L);
        }
        else
        {
            hksi_lua_pushlstring(L, s, strlen(s));
        }
    }

    inline void hks_checkstack(lua_State* L, int n)
    {
        if (L->m_apistack.top + n > L->m_apistack.alloc_top)
        {
            L->m_callStack.growApiStack(L, n);
        }
    }

    HksObject hks_obj_gettable(lua_State* s, HksObject table, const HksObject* key);
    void hks_obj_rawget(lua_State* s, const HksObject* table, const HksObject* key, HksObject* result);

    namespace LuaPlus
    {
        class LuaState;

        class LuaObject
        {
        public:
            LuaObject(LuaState* state, int stackIndex);
            LuaObject(const LuaObject& src);
            ~LuaObject();

            lua_State* GetCState() const { return reinterpret_cast<lua_State*>(m_state); }

        private:
            template<typename KeyT, int N>
            LuaObject GetByType(const KeyT key) const;

        public:

            LuaState* m_state;
            HksObject m_object;
            LuaObject* m_next;
            LuaObject* m_prev;
        };
    }
}

namespace hkbInternal
{
    namespace LPCD
    {
        struct LuaNil
        {
        };

        inline void Push(lua_State* L, int value) { hks_pushnumber(L, static_cast<float>(value)); }
        inline void Push(lua_State* L, float value) { hks_pushnumber(L, value); }
        inline void Push(lua_State* L, bool value) { hks_pushboolean(L, value); }
        inline void Push(lua_State* L, void* value) { hks_pushlightuserdata(L, value); }
        inline void Push(lua_State* L, const char* value) { hks_pushstring(L, value); }
        inline void Push(lua_State* L, const LuaNil&) { hks_pushnil(L); }
        inline void Push(lua_State* L, const LuaPlus::LuaObject& value) { hks_pushobject(L, value.m_object); }
    }
}

// Returns this[key] (a raw get when N is 1).
// src: PC_PDB_2019 0x141a43c00
template<typename KeyT, int N>
hkbInternal::LuaPlus::LuaObject hkbInternal::LuaPlus::LuaObject::GetByType(const KeyT key) const
{
    lua_State* L = GetCState();
    hks_checkstack(L, 2);
    hks_pushobject(L, m_object);
    LPCD::Push(L, key);
    if (N)
    {
        hks_obj_rawget(L, L->m_apistack.top - 2, L->m_apistack.top - 1, L->m_apistack.top - 1);
    }
    else
    {
        L->m_apistack.top[-1] = hks_obj_gettable(L, L->m_apistack.top[-2], L->m_apistack.top - 1);
    }
    LuaObject obj(m_state, -1);
    L->m_apistack.top -= 2;
    return obj;
}

template hkbInternal::LuaPlus::LuaObject hkbInternal::LuaPlus::LuaObject::GetByType<const int, 1>(int key) const;
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_GetByType_int_1

// @f4 0x141a43e40  Havok/script/vm/luaplus/LuaObject.cpp:215
namespace ns_hkbInternal_LuaPlus_LuaObject_GetByType_hkbInternal_LuaPlus_LuaObject_0 {
namespace hkbInternal
{
    struct lua_State;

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
        class CallStack
        {
        public:
            void growApiStack(lua_State* s, int n);

            void* m_records;
            void* m_lastrecord;
            void* m_current;
            void* m_current_lua_pc;
            void* m_hook_return_addr;
            int m_hook_level;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
            HksObject* alloc_top;
            HksObject* bottom;
        };

        enum
        {
            TNIL = 0,
            TBOOLEAN = 1,
            TLIGHTUSERDATA = 2,
            TNUMBER = 3
        };
    }

    struct lua_State
    {
        void* m_global;
        void* m_cEnv;
        void* m_debugHook;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
    };

    // API stack pushes (hks inlines these).
    inline void hks_pushobject(lua_State* L, const HksObject& o)
    {
        HksObject* top = L->m_apistack.top;
        *top = o;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnumber(lua_State* L, float n)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNUMBER;
        top->v.number = n;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnil(lua_State* L)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNIL;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushboolean(lua_State* L, bool b)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TBOOLEAN;
        top->v.boolean = b != 0;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushlightuserdata(lua_State* L, void* p)
    {
        HksObject* top = L->m_apistack.top;
        top->v.ptr = p;
        top->t = hks::TLIGHTUSERDATA;
        L->m_apistack.top = top + 1;
    }

    void hksi_lua_pushlstring(lua_State* s, const char* str, size_t l);

    inline void hks_pushstring(lua_State* L, const char* s)
    {
        if (!s)
        {
            hks_pushnil(L);
        }
        else
        {
            hksi_lua_pushlstring(L, s, strlen(s));
        }
    }

    inline void hks_checkstack(lua_State* L, int n)
    {
        if (L->m_apistack.top + n > L->m_apistack.alloc_top)
        {
            L->m_callStack.growApiStack(L, n);
        }
    }

    HksObject hks_obj_gettable(lua_State* s, HksObject table, const HksObject* key);
    void hks_obj_rawget(lua_State* s, const HksObject* table, const HksObject* key, HksObject* result);

    namespace LuaPlus
    {
        class LuaState;

        class LuaObject
        {
        public:
            LuaObject(LuaState* state, int stackIndex);
            LuaObject(const LuaObject& src);
            ~LuaObject();

            lua_State* GetCState() const { return reinterpret_cast<lua_State*>(m_state); }

        private:
            template<typename KeyT, int N>
            LuaObject GetByType(const KeyT key) const;

        public:

            LuaState* m_state;
            HksObject m_object;
            LuaObject* m_next;
            LuaObject* m_prev;
        };
    }
}

namespace hkbInternal
{
    namespace LPCD
    {
        struct LuaNil
        {
        };

        inline void Push(lua_State* L, int value) { hks_pushnumber(L, static_cast<float>(value)); }
        inline void Push(lua_State* L, float value) { hks_pushnumber(L, value); }
        inline void Push(lua_State* L, bool value) { hks_pushboolean(L, value); }
        inline void Push(lua_State* L, void* value) { hks_pushlightuserdata(L, value); }
        inline void Push(lua_State* L, const char* value) { hks_pushstring(L, value); }
        inline void Push(lua_State* L, const LuaNil&) { hks_pushnil(L); }
        inline void Push(lua_State* L, const LuaPlus::LuaObject& value) { hks_pushobject(L, value.m_object); }
    }
}

// Returns this[key] (a raw get when N is 1).
// src: PC_PDB_2019 0x141a43e40
template<typename KeyT, int N>
hkbInternal::LuaPlus::LuaObject hkbInternal::LuaPlus::LuaObject::GetByType(const KeyT key) const
{
    lua_State* L = GetCState();
    hks_checkstack(L, 2);
    hks_pushobject(L, m_object);
    LPCD::Push(L, key);
    if (N)
    {
        hks_obj_rawget(L, L->m_apistack.top - 2, L->m_apistack.top - 1, L->m_apistack.top - 1);
    }
    else
    {
        const HksObject* keySlot = L->m_apistack.top - 1;
        L->m_apistack.top[-1] = hks_obj_gettable(L, L->m_apistack.top[-2], keySlot);
    }
    LuaObject obj(m_state, -1);
    L->m_apistack.top -= 2;
    return obj;
}

template hkbInternal::LuaPlus::LuaObject hkbInternal::LuaPlus::LuaObject::GetByType<const hkbInternal::LuaPlus::LuaObject&, 0>(const hkbInternal::LuaPlus::LuaObject& key) const;
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_GetByType_hkbInternal_LuaPlus_LuaObject_0

// @f4 0x141a48cb0  Havok/script/vm/virtualmachine/visitors/MemoryAllocationsByType.h:63
namespace ns_hkbInternal_hks_MemoryAllocationsByType_ctor {
namespace hkbInternal {
struct lua_State;
namespace hks {
// src: reasoned
class Visitor {
public:
    virtual ~Visitor() {}
    void* m_unused;
    lua_State* m_state;
    Visitor(lua_State* s) : m_unused(0), m_state(s) {}
    void visit(lua_State* s);
};

// src: PC_PDB_2019 0x141a48cb0
class MemoryAllocationsByType : public Visitor {
public:
    unsigned long long m_bytes[23];
    unsigned long long m_count[23];
    MemoryAllocationsByType(lua_State* s, const char* filename);
    virtual ~MemoryAllocationsByType() {}
private:
    void print(lua_State* s, const char* filename);
};

MemoryAllocationsByType::MemoryAllocationsByType(lua_State* s, const char* filename) : Visitor(s) {
    for (int i = 0; i < 23; ++i) {
        m_bytes[i] = 0;
        m_count[i] = 0;
    }
    visit(s);
    print(s, filename);
}
} }
}   // namespace ns_hkbInternal_hks_MemoryAllocationsByType_ctor

// @f4 0x141a4a890  Havok/script/vm/luaplus/luastate_dumpobject.cpp:184
namespace ns_hkbInternal_LuaPlus_SimpleList_hkbInternal_LuaPlus_KeyValue_dtor {
// src: PC_PDB_2019 0x141a4a890
// hkbInternal::LuaPlus::SimpleList<hkbInternal::LuaPlus::KeyValue>::~SimpleList

namespace hkbInternal {
namespace LuaPlus {

// 0x28-byte value; ~LuaObject is the shared symbol at 0x141a15c50.
class LuaObject {
public:
    ~LuaObject();
    unsigned char m_data[0x28];
};

struct KeyValue {
    LuaObject m_key;
    LuaObject m_value;
};

// src: Havok Content Tools 2012.1.0 (list node layout)
struct CNode {
    CNode* m_pNext;
    unsigned char m_pad[0x08];
    KeyValue m_item;
};

} // namespace LuaPlus
} // namespace hkbInternal

struct hkbInternal_LuaPlus_SimpleList_hkbInternal_LuaPlus_KeyValue_dtor {
    hkbInternal::LuaPlus::CNode* m_pHead;
    hkbInternal::LuaPlus::CNode* m_pTail;
    ~hkbInternal_LuaPlus_SimpleList_hkbInternal_LuaPlus_KeyValue_dtor();
};

hkbInternal_LuaPlus_SimpleList_hkbInternal_LuaPlus_KeyValue_dtor::~hkbInternal_LuaPlus_SimpleList_hkbInternal_LuaPlus_KeyValue_dtor()
{
    while (m_pHead) {
        hkbInternal::LuaPlus::CNode* node = m_pHead;
        m_pHead = m_pHead->m_pNext;
        delete node;
    }
    m_pHead = nullptr;
    m_pTail = nullptr;
}
}   // namespace ns_hkbInternal_LuaPlus_SimpleList_hkbInternal_LuaPlus_KeyValue_dtor

// @f4 0x141a4a910
namespace ns_hkbInternal_LuaPlus_SimpleList_CNode_dtor {
// Havok Script LuaPlus list types. The shared headers do not declare them.
// src: PC_PDB_2019 0x141a4a910

namespace hkbInternal
{
namespace LuaPlus
{
class LuaObject
{
public:
    ~LuaObject();

private:
    void* m_state; // 0x00
    int m_ref;     // 0x08
    int m_type;    // 0x0c
    void* m_owner; // 0x10
    void* m_meta;  // 0x18
    void* m_next;  // 0x20
};

struct KeyValue
{
    LuaObject m_key;   // 0x00
    LuaObject m_value; // 0x28
};

template <typename T>
class SimpleList
{
public:
    class CNode
    {
    public:
        ~CNode();

        CNode* m_pNext; // 0x00
        CNode* m_pPrev; // 0x08
        T m_element;    // 0x10
    };
};

template <typename T>
SimpleList<T>::CNode::~CNode()
{
}

template class SimpleList<KeyValue>::CNode;
}
}
}   // namespace ns_hkbInternal_LuaPlus_SimpleList_CNode_dtor

// @f4 0x141a4b770  Havok/script/vm/luaplus/luastate_dumpobject.cpp:197
namespace ns_hkbInternal_LuaPlus_SimpleList_hkbInternal_LuaPlus_KeyValue_AddTail {
void* AllocateDefaultAlignedBytes(unsigned __int64 size);
void DeallocateDefaultAlignedBytes(void* p);

namespace hkbInternal {
    namespace LuaPlus {
        // src: PC_PDB_2019 (class name).  Reasoned layout (0x28 bytes).
        class LuaObject {
        public:
            LuaObject(const LuaObject& src);
            ~LuaObject();

            void* pad[5];
        };

        // src: PC_PDB_2019 (struct and member names, layout)
        struct KeyValue {
            LuaObject key;    // 00
            LuaObject value;  // 28
        };

        // src: PC_PDB_2019 (class and member names, layout)
        template <typename T>
        class SimpleList {
        public:
            struct CNode {
                CNode(const T& data) : m_data(data) {}

                static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
                static void operator delete(void* p) { DeallocateDefaultAlignedBytes(p); }

                CNode* m_pNext;  // 00
                CNode* m_pPrev;  // 08
                T m_data;        // 10
            };

            void AddTail(T& element);

            CNode* m_pHead;  // 00
            CNode* m_pTail;  // 08
        };

        // src: PC_PDB_2019 0x141a4b770
        template <>
        void SimpleList<KeyValue>::AddTail(KeyValue& element)
        {
            CNode* pNode = new CNode(element);
            pNode->m_pPrev = m_pTail;
            pNode->m_pNext = NULL;
            if (m_pTail) {
                m_pTail->m_pNext = pNode;
                m_pTail = pNode;
            } else {
                m_pHead = pNode;
                m_pTail = pNode;
            }
        }
    }
}
}   // namespace ns_hkbInternal_LuaPlus_SimpleList_hkbInternal_LuaPlus_KeyValue_AddTail

// @f4 0x141a4be20  Havok/script/vm/luaplus/LuaTableIterator.h:50
namespace ns_hkbInternal_LuaPlus_LuaTableIterator_Next {
namespace hkbInternal {
struct HksObject {
    unsigned int t;
    union { void* pointer; double number; } v;
};
struct lua_State {
    char stateHeader[0x48];
    struct ApiStack { HksObject* top; HksObject* base; } m_apistack;
};
void hks_obj_next(lua_State*, const HksObject*, HksObject*, HksObject*);

namespace LuaPlus {
class LuaState {
public:
    lua_State* GetCState() { return reinterpret_cast<lua_State*>(this); }
};
class LuaStackObject {
public:
    LuaState* m_state;
    int m_stackIndex;
    LuaStackObject(LuaState* state, int index) : m_state(state), m_stackIndex(index) {}
};
class LuaObject {
public:
    LuaState* m_state;
    HksObject m_object;
    LuaObject* m_next;
    LuaObject* m_prev;
    LuaObject(LuaState*, int);
    ~LuaObject();
    LuaObject& operator=(const LuaObject&);

    void Push() const {
        LuaState* state = m_state;
        HksObject* top = state->GetCState()->m_apistack.top;
        *top++ = m_object;
        state->GetCState()->m_apistack.top = top;

    }
};

class LuaTableIterator {
    LuaObject m_table, m_key, m_value;
    bool m_finished;
public:
    void Next();
};

// src: PC_PDB_2019 0x141a4be20
void LuaTableIterator::Next() {
    LuaState* state = m_table.m_state;
    m_table.Push();
    LuaStackObject table(state, int(state->GetCState()->m_apistack.top - state->GetCState()->m_apistack.base));
    m_key.Push();
    HksObject* result = state->GetCState()->m_apistack.top;
    hks_obj_next(state->GetCState(), result - 2, result - 1, result);
    state->GetCState()->m_apistack.top = result + 1;
    int hasNext;
    if (!(result[-1].t & 15)) {
        state->GetCState()->m_apistack.top -= 2;
        hasNext = 0;
    } else {
        hasNext = 1;
    }
    m_finished = hasNext != 0;
    if (m_finished) {
        m_key = LuaObject(state, -2);
        m_value = LuaObject(state, -1);
        state->GetCState()->m_apistack.top -= 2;
    }
    HksObject* top = state->GetCState()->m_apistack.top;
    int tableIndex = table.m_stackIndex;
    if (tableIndex > 0)
        tableIndex = tableIndex - int(top - state->GetCState()->m_apistack.base) - 1;
    for (int i = tableIndex; i < 0; ++i)
        top[i] = top[i + 1];
    state->GetCState()->m_apistack.top = top - 1;
}
}
}
}   // namespace ns_hkbInternal_LuaPlus_LuaTableIterator_Next
