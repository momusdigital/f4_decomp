// Functions of Havok/behavior/script/hkbScriptInternal in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include <new>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <cstring>
#include <atomic>
#include <type_traits>
#include <stdlib.h>
#include <xmmintrin.h>
#include <utility>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <pshpack1.h>
#include <poppack.h>
#include <stdarg.h>
#include <stdio.h>
#include "shared/CodeGenerator.h"
#include "enums/hkbInternal.h"
#include "enums/hkbInternal_hks.h"

// @f4 0x141a23ec0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1114
namespace ns_hkbInternal_hks_CodeGenerator_onBreak {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        enum Opcode
        {
            OP_CLOSE = 65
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
                iterator(HksDynamicVector* vector, Node* node, T* ptr, unsigned int index)
                    : m_vector(vector), m_node(node), m_ptr(ptr), m_index(index)
                {
                }

                T* get() const { return m_ptr; }

                T* prev()
                {
                    if (m_ptr)
                    {
                        if (m_ptr == m_node->m_data)
                        {
                            m_node = m_node->m_prev;
                            if (m_node)
                            {
                                m_ptr = m_node->m_data + (N - 1);
                                --m_index;
                            }
                            else
                            {
                                m_ptr = 0;
                                m_node = 0;
                            }
                        }
                        else
                        {
                            --m_ptr;
                            --m_index;
                        }
                    }
                    return m_ptr;
                }

                HksDynamicVector* m_vector;
                Node* m_node;
                T* m_ptr;
                unsigned int m_index;
            };

            iterator getEndIterator()
            {
                if (m_top)
                {
                    iterator it(this, m_current, m_end, m_size);
                    it.prev();
                    return it;
                }
                return iterator(this, 0, 0, 0);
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
            class BlockState
            {
            public:
                int m_breakList;
                int m_hasUpvalue;
                int m_isBreakable;
                unsigned short m_numActiveLocals;
            };

            class FunctionGenerationState
            {
            public:
                char m_header[0x260];
                HksDynamicDestructVector<BlockState, 16, 2> m_localBlocks;
            };

            virtual void onBreak();

        protected:
            FunctionGenerationState& getTopFun() const;
            unsigned int appendCodeABC(Opcode op, int a, int b, int c);
            unsigned int appendCodeJump();
            void concatJumpLists(int& list, int jump);
            void signalError(const char* message);
        };

        // src: PC_PDB_2019 0x141a23ec0
        // Lua 5.1 breakstat: walk the blocks outwards to the nearest breakable one, closing upvalues on the way.
        void CodeGenerator::onBreak()
        {
            HksDynamicVector<BlockState, 16, 2>::iterator i = getTopFun().m_localBlocks.getEndIterator();
            int upval = 0;
            while (i.get() && !i.get()->m_isBreakable)
            {
                upval |= i.get()->m_hasUpvalue;
                i.prev();
            }
            BlockState* bl = i.get();
            if (!bl)
            {
                signalError("Break instruction not allowed: no enclosing loop to break.");
                return;
            }
            if (upval)
                appendCodeABC(OP_CLOSE, bl->m_numActiveLocals, 0, 0);
            concatJumpLists(bl->m_breakList, appendCodeJump());
        }
    }
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onBreak

// @f4 0x141a24010  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:439
namespace ns_hkbInternal_hks_CodeGenerator_onPrefixSubExpressionStart {
namespace hkbInternal {
namespace hks {
class CodeGenerator {
public:
    virtual void onPrefixSubExpressionStart();
};
}
}

void hkbInternal::hks::CodeGenerator::onPrefixSubExpressionStart()
{
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onPrefixSubExpressionStart

// @f4 0x141a24020  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:444
namespace ns_hkbInternal_hks_CodeGenerator_onPrefixSubExpressionEnd {
extern uint64_t hkbInternal_hks_CodeGenerator_getTopExp(void);
extern void hkbInternal_hks_CodeGenerator_transformToRegister_hkbScriptInternal(uint64_t, uint64_t);

void hkbInternal_hks_CodeGenerator_onPrefixSubExpressionEnd(uint64_t self)
{
  uint64_t topExp;

  topExp = hkbInternal_hks_CodeGenerator_getTopExp();
  hkbInternal_hks_CodeGenerator_transformToRegister_hkbScriptInternal((uint64_t)(self), (uint64_t)(topExp));
  return;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onPrefixSubExpressionEnd

// @f4 0x141a24050  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:434
namespace ns_hkbInternal_hks_CodeGenerator_onPrefixIdent {
struct Object;

struct Object
{
    uint8_t pad0[0x3b0];
    void* m3b0; // +0x3b0
};

Object* hkbInternal_hks_CodeGenerator_getExpStack(void*, void*);
void hkbInternal_hks_CodeGenerator_resolveVariable(void*, void*, void*);

void hkbInternal_hks_CodeGenerator_onPrefixIdent(void* apArg1, void* name)
{
    hkbInternal_hks_CodeGenerator_resolveVariable(apArg1, name, (hkbInternal_hks_CodeGenerator_getExpStack(apArg1, name))->m3b0);
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onPrefixIdent

// @f4 0x141a24090  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:449
extern uint64_t hkbInternal_hks_CodeGenerator_getExpStack(uint64_t);
extern uint64_t hkbInternal_hks_CodeGenerator_getTopExp(void);
extern void hkbInternal_hks_CodeGenerator_fixExpressionToAnyRegister(uint64_t, uint64_t);
extern void hkbInternal_hks_HksDynamicVector_increment_ExpDescription_8(uint64_t);

void hkbInternal_hks_CodeGenerator_onFieldSeparator(uint64_t self)
{
  uint64_t value1;

  value1 = hkbInternal_hks_CodeGenerator_getTopExp();
  hkbInternal_hks_CodeGenerator_fixExpressionToAnyRegister((uint64_t)(self), (uint64_t)(value1));
  value1 = hkbInternal_hks_CodeGenerator_getExpStack((uint64_t)(self));
  hkbInternal_hks_HksDynamicVector_increment_ExpDescription_8((uint64_t)(value1));
  return;
}

// @f4 0x141a240d0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:455
namespace ns_hkbInternal_hks_CodeGenerator_onField {
extern uint64_t hkbInternal_hks_CodeGenerator_getExpStack(void);
extern uint64_t hkbInternal_hks_CodeGenerator_getTopExp(uint64_t);
extern void hkbInternal_hks_CodeGenerator_initConstantString(uint64_t, uint64_t, uint64_t);
extern void hkbInternal_hks_CodeGenerator_indexExpression(uint64_t, uint64_t, uint64_t);
extern void hkbInternal_hks_HksDynamicVector_decrement_ExpDescription(uint64_t);

void hkbInternal_hks_CodeGenerator_onField(uint64_t self,uint64_t sym)
{
  uint64_t value1;
  int64_t expStack;
  uint64_t topExp;

  expStack = hkbInternal_hks_CodeGenerator_getExpStack();
  value1 = *(uint64_t *)(expStack + 0x3b0);
  hkbInternal_hks_HksDynamicVector_decrement_ExpDescription((uint64_t)(expStack));
  hkbInternal_hks_CodeGenerator_initConstantString((uint64_t)(self), (uint64_t)(value1), (uint64_t)(sym));
  topExp = hkbInternal_hks_CodeGenerator_getTopExp((uint64_t)(self));
  hkbInternal_hks_CodeGenerator_indexExpression((uint64_t)(self), (uint64_t)(topExp), (uint64_t)(value1));
  return;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onField

// @f4 0x141a24140  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:703
namespace ns_hkbInternal_hks_CodeGenerator_onIndexStart {
namespace hkbInternal {
namespace hks {
class CodeGenerator {
public:
    virtual void onIndexStart();
};
}
}

void hkbInternal::hks::CodeGenerator::onIndexStart()
{
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onIndexStart

// @f4 0x141a24150  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:708
extern uint64_t hkbInternal_hks_CodeGenerator_getTopExp(void);
extern void hkbInternal_hks_CodeGenerator_resolveExpressionToValue(uint64_t, uint64_t);

void hkbInternal_hks_CodeGenerator_onIndexEnd(uint64_t self)
{
  uint64_t topExp;

  topExp = hkbInternal_hks_CodeGenerator_getTopExp();
  hkbInternal_hks_CodeGenerator_resolveExpressionToValue((uint64_t)(self), (uint64_t)(topExp));
  return;
}

// @f4 0x141a24180  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:876
namespace ns_hkbInternal_hks_CodeGenerator_onFunctionArgumentsStart {
extern uint64_t hkbInternal_hks_CodeGenerator_getExpStack(void);
extern void hkbInternal_hks_HksDynamicVector_increment_ExpDescription_8(uint64_t);

void hkbInternal_hks_CodeGenerator_onFunctionArgumentsStart(void)
{
  uint64_t expStack;

  expStack = hkbInternal_hks_CodeGenerator_getExpStack();
  hkbInternal_hks_HksDynamicVector_increment_ExpDescription_8((uint64_t)(expStack));
  return;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onFunctionArgumentsStart

// @f4 0x141a242c0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1093
namespace ns_hkbInternal_hks_CodeGenerator_onFunctionArgumentsEmpty {
struct Object;

struct Object
{
    int m0; // +0x0
};

Object* hkbInternal_hks_CodeGenerator_getTopExp();

void hkbInternal_hks_CodeGenerator_onFunctionArgumentsEmpty()
{
    hkbInternal_hks_CodeGenerator_getTopExp()->m0 = 0;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onFunctionArgumentsEmpty

// @f4 0x141a242e0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:918
namespace ns_hkbInternal_hks_CodeGenerator_onFunctionArgumentsTable {
namespace hkbInternal {
namespace hks {
class CodeGenerator {
public:
    virtual void onFunctionArgumentsTable();
};
}
}

void hkbInternal::hks::CodeGenerator::onFunctionArgumentsTable()
{
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onFunctionArgumentsTable

// @f4 0x141a242f0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:923
extern uint64_t hkbInternal_hks_CodeGenerator_getTopExp(void);
extern void hkbInternal_hks_CodeGenerator_initConstantStringExpression(uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_CodeGenerator_onFunctionArgumentsLiteral(uint64_t self,uint64_t str)
{
  uint64_t topExp;

  topExp = hkbInternal_hks_CodeGenerator_getTopExp();
  hkbInternal_hks_CodeGenerator_initConstantStringExpression((uint64_t)(self), (uint64_t)(topExp), (uint64_t)(str));
  return;
}

// @f4 0x141a24330  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1098
namespace ns_hkbInternal_hks_CodeGenerator_onFunctionArgumentsListStart {
extern uint64_t hkbInternal_hks_CodeGenerator_getTopFun(void);
extern void hkbInternal_hks_CodeGenerator_FunctionGenerationState_ExpListEntry_ctor(uint64_t, uint64_t);
extern uint64_t hkbInternal_hks_HksDynamicVector_increment_ExpListEntry(uint64_t);

void hkbInternal_hks_CodeGenerator_onFunctionArgumentsListStart(int64_t self)
{
  int64_t value1;

  value1 = hkbInternal_hks_CodeGenerator_getTopFun();
  value1 = hkbInternal_hks_HksDynamicVector_increment_ExpListEntry((uint64_t)(value1 + 0x17c0));
  if (value1 == 0) {
    return;
  }
  hkbInternal_hks_CodeGenerator_FunctionGenerationState_ExpListEntry_ctor((uint64_t)(value1), (uint64_t)(*(uint64_t *)(self + 0x10)));
  return;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onFunctionArgumentsListStart

// @f4 0x141a24370  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1103
extern uint64_t hkbInternal_hks_CodeGenerator_getTopFun(uint64_t);
extern uint64_t hkbInternal_hks_CodeGenerator_getTopExp(void);
extern void hkbInternal_hks_CodeGenerator_updateReturnCount(uint64_t, uint64_t, uint32_t);
extern void hkbInternal_hks_CodeGenerator_FunctionGenerationState_ExpListEntry_dtor(uint64_t);
extern void hkbInternal_hks_HksDynamicVector_decrement_ExpListEntry(uint64_t);

void hkbInternal_hks_CodeGenerator_onFunctionArgumentsListEnd(uint64_t self)
{
  uint64_t value1;
  int64_t topFun;

  value1 = hkbInternal_hks_CodeGenerator_getTopExp();
  hkbInternal_hks_CodeGenerator_updateReturnCount((uint64_t)(self), (uint64_t)(value1), (uint32_t)(0xffffffff));
  topFun = hkbInternal_hks_CodeGenerator_getTopFun((uint64_t)(self));
  value1 = *(uint64_t *)(topFun + 0x1d50);
  hkbInternal_hks_HksDynamicVector_decrement_ExpListEntry((uint64_t)(topFun + 0x17c0));
  hkbInternal_hks_CodeGenerator_FunctionGenerationState_ExpListEntry_dtor((uint64_t)(value1));
  return;
}

// @f4 0x141a243c0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:860
namespace ns_hkbInternal_hks_CodeGenerator_onFunctionBodystatStart {
extern uint8_t str_self[];
extern void hkbInternal_hks_CodeGenerator_FunctionGenerationState_ctor(uint64_t, uint64_t, uint64_t, uint64_t);
extern void hkbInternal_hks_CodeGenerator_FunctionGenerationState_pushConstantsHash(uint64_t);
extern uint64_t hkbInternal_hks_CodeGenerator_getTopFun(uint64_t);
extern void hkbInternal_hks_CodeGenerator_updateBlockVars(uint64_t, uint64_t);
extern void hkbInternal_hks_CodeGenerator_createLocalVariable_char(uint64_t, uint64_t, uint64_t, uint32_t, uint64_t);
extern uint64_t hkbInternal_hks_CodeGenerator_buildFunctionName(void);
extern void hkbInternal_hks_HksDynamicVector_increment_FunctionGenerationState_4(uint64_t);

void hkbInternal_hks_CodeGenerator_onFunctionBodystatStart(int64_t self,int needsSelf,uint32_t lineDefined)
{
  uint64_t value1;
  int64_t value2;

  value2 = *(int64_t *)(self + 0x7dd8);
  if (value2 != 0) {
    value1 = hkbInternal_hks_CodeGenerator_buildFunctionName();
    hkbInternal_hks_CodeGenerator_FunctionGenerationState_ctor((uint64_t)(value2), (uint64_t)(*(uint64_t *)(self + 0x10)), (uint64_t)(self), (uint64_t)(value1));
  }
  hkbInternal_hks_HksDynamicVector_increment_FunctionGenerationState_4((uint64_t)(self + 0x560));
  value2 = hkbInternal_hks_CodeGenerator_getTopFun((uint64_t)(self));
  *(uint32_t *)(value2 + 0xf5c) = lineDefined;
  value1 = hkbInternal_hks_CodeGenerator_getTopFun((uint64_t)(self));
  hkbInternal_hks_CodeGenerator_FunctionGenerationState_pushConstantsHash((uint64_t)(value1));
  if (needsSelf != 0) {
    hkbInternal_hks_CodeGenerator_createLocalVariable_char((uint64_t)(self), (uint64_t)(str_self), (uint64_t)(0), (uint32_t)(0xffffffff), (uint64_t)(0));
    hkbInternal_hks_CodeGenerator_updateBlockVars((uint64_t)(self), (uint64_t)(1));
  }
  return;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onFunctionBodystatStart

// @f4 0x141a24630  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1109
extern uint64_t hkbInternal_hks_CodeGenerator_getTopExp(void);
extern void hkbInternal_hks_CodeGenerator_fixExpressionToNextRegister(uint64_t, uint64_t);

void hkbInternal_hks_CodeGenerator_onFunctionCall(uint64_t self)
{
  uint64_t topExp;

  topExp = hkbInternal_hks_CodeGenerator_getTopExp();
  hkbInternal_hks_CodeGenerator_fixExpressionToNextRegister((uint64_t)(self), (uint64_t)(topExp));
  return;
}

// @f4 0x141a24880  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:630
namespace ns_hkbInternal_hks_CodeGenerator_onConstructorEnd {
struct Flags;
struct Instruction;

struct SourceObject
{
    uint64_t unk00;
    int unk08;
};

struct State
{
    int unk00;
    uint8_t unk004[0x6c];
    SourceObject* source;
    int unk78;
    int unk7c;
    int unk80;
    uint8_t unk084[0x7c];
    int unk100;
};

struct CodeGenerator
{
    uint8_t unk000[0x50];
    uint8_t unk050;
    uint8_t unk051[0x46f];
    State* state;
};

uint32_t hkbInternal_hks_CodeGenerator_hasMultipleReturn(CodeGenerator* owner, State* state);
void hkbInternal_hks_CodeGenerator_updateReturnCount(void*, Instruction*, uint32_t);
void hkbInternal_hks_CodeGenerator_flushList(CodeGenerator* owner, int first, int second, int third);
void hkbInternal_hks_CodeGenerator_fixExpressionToNextRegister(void*, void*);
Flags* hkbInternal_hks_CodeGenerator_getTopFunInst(void*, uint32_t);
uint32_t hkbInternal_hks_CodeGenerator_int2fb(void*, uint32_t);
uint32_t hkbInternal_hks_SET_INSN_ARGB(uint32_t, uint32_t);
void hkbInternal_hks_HksDynamicVector_decrement_ConstructorState(void* subobject);

void hkbInternal_hks_CodeGenerator_onConstructorEnd(CodeGenerator* owner)
{
    State* state = owner->state;
    if (state->unk80 != 0)
    {
        if (hkbInternal_hks_CodeGenerator_hasMultipleReturn(owner, state) != 0)
        {
            hkbInternal_hks_CodeGenerator_updateReturnCount(owner, reinterpret_cast<Instruction*>(state), -1);
            hkbInternal_hks_CodeGenerator_flushList(owner, state->source->unk08, state->unk7c, -1);
            --state->unk7c;
        }
        else
        {
            if (state->unk00 != 0)
                hkbInternal_hks_CodeGenerator_fixExpressionToNextRegister(owner, state);
            hkbInternal_hks_CodeGenerator_flushList(owner, state->source->unk08, state->unk7c, state->unk80);
        }
    }

    int* result = reinterpret_cast<int*>(hkbInternal_hks_CodeGenerator_getTopFunInst(owner, state->unk100));
    int first = hkbInternal_hks_CodeGenerator_int2fb(owner, state->unk7c);
    int stored = hkbInternal_hks_SET_INSN_ARGB(*result, first);
    *result = stored;

    uint64_t shifted = (uint64_t)(uint32_t)hkbInternal_hks_CodeGenerator_int2fb(owner, state->unk78) << 8;
    int combined = (int)((uint32_t)shifted ^ (uint32_t)stored);
    combined &= 0xff00;
    combined ^= stored;
    *result = combined;

    hkbInternal_hks_HksDynamicVector_decrement_ConstructorState(&owner->unk050);
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onConstructorEnd

// @f4 0x141a24980  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:608
namespace ns_hkbInternal_hks_CodeGenerator_onConstructorNextField {
struct CodeGenerator;
struct ConstructorState;
struct Object3;

struct CodeGenerator
{
    uint8_t pad0[0x4c0];
    ConstructorState* m4c0; // +0x4c0
};

struct ConstructorState
{
    int m0; // +0x0
    uint8_t pad4[0x6c];
    Object3* m70; // +0x70
    uint8_t pad78[0x4];
    int m7c; // +0x7c
    int m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

void hkbInternal_hks_CodeGenerator_fixExpressionToNextRegister(CodeGenerator*, void*);
void hkbInternal_hks_CodeGenerator_flushList(CodeGenerator*, int, int, int);

void hkbInternal_hks_CodeGenerator_onConstructorNextField(CodeGenerator* apArg1)
{
    void* value2 = apArg1->m4c0;
    if (apArg1->m4c0->m0 != 0)
    {
        ConstructorState* value = apArg1->m4c0;
        hkbInternal_hks_CodeGenerator_fixExpressionToNextRegister(apArg1, apArg1->m4c0);
        value->m0 = 0;
        if (value->m80 == 0x32)
        {
            hkbInternal_hks_CodeGenerator_flushList(apArg1, value->m70->m8, value->m7c, 0x32);
            value->m80 = 0;
        }
        value2 = value;
    }
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onConstructorNextField

// @f4 0x141a249f0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:662
namespace ns_hkbInternal_hks_CodeGenerator_onConstructorListFieldStart {
// addr: 0x141a249f0
// src: RTTI hks::CodeGenerator::checkConstructorListAssign / getExpStack / increment

void hkbInternal_hks_CodeGenerator_checkConstructorListAssign(void* self, const void* arg);
void* hkbInternal_hks_CodeGenerator_getExpStack(void* self);
void* hkbInternal_hks_HksDynamicVector_increment_ExpDescription_8(void* self);

struct ConstructorState
{
    char pad[0x108];
    const void* proto;
};

struct CodeGenerator
{
    char pad[0x4c0];
    ConstructorState* inner;
};

void* hkbInternal_hks_CodeGenerator_onConstructorListFieldStart(CodeGenerator* self)
{
    hkbInternal_hks_CodeGenerator_checkConstructorListAssign(self, self->inner->proto);
    return hkbInternal_hks_HksDynamicVector_increment_ExpDescription_8(hkbInternal_hks_CodeGenerator_getExpStack(self));
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onConstructorListFieldStart

// @f4 0x141a24a30  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:672
namespace ns_hkbInternal_hks_CodeGenerator_onConstructorListFieldEnd {
extern uint64_t hkbInternal_hks_CodeGenerator_getExpStack(uint64_t);
extern void hkbInternal_hks_CodeGenerator_checkLimit(uint64_t, uint64_t, uint64_t, uint64_t);
extern void hkbInternal_hks_CodeGenerator_ExpDescription_operator_assign(uint64_t, uint64_t);
extern void hkbInternal_hks_HksDynamicVector_decrement_ExpDescription(uint64_t);

void hkbInternal_hks_CodeGenerator_onConstructorListFieldEnd(int64_t self)
{
  int64_t value1;
  int64_t expStack;
  uint64_t expStack2;

  value1 = *(int64_t *)(self + 0x4c0);
  hkbInternal_hks_CodeGenerator_checkLimit((uint64_t)(self), (uint64_t)(*(uint32_t *)(value1 + 0x7c)), (uint64_t)(0x7fffffff), (uint64_t)("array items in a table constructor."));
  expStack = hkbInternal_hks_CodeGenerator_getExpStack((uint64_t)(self));
  hkbInternal_hks_CodeGenerator_ExpDescription_operator_assign((uint64_t)(value1), (uint64_t)(*(uint64_t *)(expStack + 0x3b0)));
  expStack2 = hkbInternal_hks_CodeGenerator_getExpStack((uint64_t)(self));
  hkbInternal_hks_HksDynamicVector_decrement_ExpDescription((uint64_t)(expStack2));
  *(int *)(value1 + 0x7c) = *(int *)(value1 + 0x7c) + 1;
  *(int *)(value1 + 0x80) = *(int *)(value1 + 0x80) + 1;
  return;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onConstructorListFieldEnd

// @f4 0x141a24aa0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:685
extern uint64_t hkbInternal_hks_CodeGenerator_getExpStack(uint64_t);
extern uint64_t hkbInternal_hks_CodeGenerator_getTopFun(void);
extern void hkbInternal_hks_HksDynamicVector_increment_ExpDescription_8(uint64_t);

void hkbInternal_hks_CodeGenerator_onRecordFieldStart(int64_t self)
{
  int64_t topFun;
  uint64_t expStack;

  topFun = hkbInternal_hks_CodeGenerator_getTopFun();
  *(uint32_t *)(*(int64_t *)(self + 0x4c0) + 0x84) = *(uint32_t *)(topFun + 0xc44);
  expStack = hkbInternal_hks_CodeGenerator_getExpStack((uint64_t)(self));
  hkbInternal_hks_HksDynamicVector_increment_ExpDescription_8((uint64_t)(expStack));
  return;
}

// @f4 0x141a24ae0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:742
namespace ns_hkbInternal_hks_CodeGenerator_onRecordFieldEnd {
// src: PC_PDB_2019 0x141a24ae0
// hkbInternal::hks::CodeGenerator::onRecordFieldEnd (hkbScriptInternal.cpp): emits the store of one `key = value`
// field of a table constructor, using the struct slot opcodes when the table is a typed struct.

namespace hkbInternal
{
namespace hks
{
    class StructProto;
    class StructSlot
    {
    public:
        unsigned char Pad00[0x11];
        unsigned char m_position;
    };

    class CompilerParseAcceptor
    {
    public:
        virtual ~CompilerParseAcceptor();
    };

    template <class T, int N, int G>
    class HksDynamicVector
    {
    public:
        void decrement();
    };

    template <class T, int N, int G>
    class HksDynamicDestructVector : public HksDynamicVector<T, N, G>
    {
    };

    enum Opcode
    {
        HKS_OPCODE_SETTABLE = 0x14,
        HKS_OPCODE_SETSLOTMT = 0x4c,
        HKS_OPCODE_SETSLOTN = 0x4d,
        HKS_OPCODE_SETSLOTI = 0x4e,
        HKS_OPCODE_SETSLOT = 0x4f,
        HKS_OPCODE_SETSLOTS = 0x50
    };

    enum
    {
        TSTRUCT = 0xc
    };

    class CodeGenerator : public CompilerParseAcceptor
    {
    public:
        enum StructAssignmentType
        {
            SAT_NIL = 0,
            SAT_INLINE = 1,
            SAT_TYPED = 2,
            SAT_NONE = 3,
            SAT_ERROR = 4
        };

        class ExpDescription
        {
        public:
            int m_kind;
            int m_pad04;
            int m_info;
        };

        class FunctionGenerationState
        {
        public:
            unsigned char Pad000[0xc44];
            int m_freeReg;
        };

        class ConstructorState
        {
        public:
            unsigned char Pad00[0x70];
            ExpDescription* m_table;
            int m_numPending;
            int m_pad7c;
            int m_pad80;
            int m_freeReg;
            int m_keyRK;
            int m_pad8c;
            ExpDescription m_key;
            unsigned char Pad9c[0x108 - 0x9c];
            const StructProto* m_structProto;
        };

        class StructResolutionChain
        {
        public:
            struct Link
            {
                const StructProto* m_proto;
                const StructSlot* m_slot;
                int m_index;
            };

            StructResolutionChain() : m_numLinks(1), m_type(-1), m_structProto(0), m_data(m_inline), m_top(m_data - 1) {}

            int m_numLinks;
            int m_type;
            const StructProto* m_structProto;
            Link m_inline[15];
            Link* m_data;
            Link* m_top;
        };

        class TypedProto
        {
        public:
            unsigned char Pad00[0x14];
            unsigned short m_typeId;
        };

        virtual void onRecordFieldEnd();

    protected:
        ExpDescription& getTopExp() const;
        FunctionGenerationState& getTopFun() const;
        HksDynamicDestructVector<ExpDescription, 8, 2>& getExpStack() const;
        unsigned int transformExpressionToRK(ExpDescription& arExp);
        StructAssignmentType checkStructSlotConstruct(const StructProto* apProto, const ExpDescription& arKey, const ExpDescription& arValue, StructResolutionChain& arChain);
        unsigned int appendCodeABC(Opcode aOp, int a, int b, int c);
        unsigned int appendCodeABx(Opcode aOp, int a, unsigned int bx);

        unsigned char Pad08[0x20];
        int m_structuresEnabled;  // m_settings
        unsigned char Pad2c[0x4c0 - 0x2c];
        ConstructorState* m_currentConstructor;  // m_tableConstructors top
    };

    void CodeGenerator::onRecordFieldEnd()
    {
        ConstructorState* cs = m_currentConstructor;
        unsigned int rkValue = transformExpressionToRK(getTopExp());
        if (m_structuresEnabled && cs->m_structProto)
        {
            StructResolutionChain chain;
            StructAssignmentType type = checkStructSlotConstruct(cs->m_structProto, cs->m_key, getTopExp(), chain);
            if (type != SAT_ERROR)
                --cs->m_numPending;
            if (type == SAT_NIL)
            {
                appendCodeABC(HKS_OPCODE_SETSLOTN, cs->m_table->m_info, 0, chain.m_data->m_slot->m_position);
            }
            else if (type == SAT_INLINE)
            {
                appendCodeABC(HKS_OPCODE_SETSLOTI, cs->m_table->m_info, chain.m_data->m_slot->m_position, rkValue);
            }
            else if (type == SAT_TYPED)
            {
                if (chain.m_type == TSTRUCT)
                {
                    appendCodeABC(HKS_OPCODE_SETSLOTS, cs->m_table->m_info, chain.m_data->m_slot->m_position, rkValue);
                    appendCodeABx(HKS_OPCODE_SETSLOTMT, 0, ((const TypedProto*)chain.m_structProto)->m_typeId);
                }
                else
                {
                    appendCodeABC(HKS_OPCODE_SETSLOT, cs->m_table->m_info, chain.m_data->m_slot->m_position, rkValue);
                    appendCodeABx(HKS_OPCODE_SETSLOTMT, 0, chain.m_type);
                }
            }
            else if (type == SAT_NONE || type == SAT_ERROR)
            {
                appendCodeABC(HKS_OPCODE_SETTABLE, cs->m_table->m_info, cs->m_keyRK, rkValue);
            }
        }
        else
        {
            appendCodeABC(HKS_OPCODE_SETTABLE, cs->m_table->m_info, cs->m_keyRK, rkValue);
        }
        getTopFun().m_freeReg = cs->m_freeReg;
        getExpStack().decrement();
    }
}
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onRecordFieldEnd

// @f4 0x141a24cb0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:692
namespace ns_hkbInternal_hks_CodeGenerator_onRecordFieldIdent {
struct CodeGenerator;
struct Object2;
struct Object3;

struct CodeGenerator
{
    uint8_t pad0[0x4c0];
    Object2* m4c0; // +0x4c0
};

struct Object2
{
    uint8_t pad0[0x78];
    int m78; // +0x78
    uint8_t pad7c[0x8c];
    void* m108; // +0x108
};

struct Object3
{
    uint8_t pad0[0x3b0];
    void* m3b0; // +0x3b0
};

Object3* hkbInternal_hks_CodeGenerator_getExpStack(CodeGenerator*);
void hkbInternal_hks_CodeGenerator_checkConstructorSlotAssign(CodeGenerator*, void*, void*);
void hkbInternal_hks_CodeGenerator_checkLimit(CodeGenerator*, int, int, const char*);
void hkbInternal_hks_CodeGenerator_initConstantString(CodeGenerator*, void*, void*);

void hkbInternal_hks_CodeGenerator_onRecordFieldIdent(CodeGenerator* apArg1, void* name)
{
    hkbInternal_hks_CodeGenerator_checkLimit(apArg1, apArg1->m4c0->m78, 0x7fffffff, "hash items in a table constructor.");
    hkbInternal_hks_CodeGenerator_checkConstructorSlotAssign(apArg1, apArg1->m4c0->m108, name);
    hkbInternal_hks_CodeGenerator_initConstantString(apArg1, hkbInternal_hks_CodeGenerator_getExpStack(apArg1)->m3b0, name);
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onRecordFieldIdent

// @f4 0x141a24d20  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:729
namespace ns_hkbInternal_hks_CodeGenerator_onRecordFieldAssignment {
namespace hkbInternal {
namespace hks {

class StructProto;

class CodeGenerator
{
public:
enum StructAssignmentType
{
    STRUCT_ASSIGNMENT_NONE = 0
};

// Layout modelled from the stack-local initialisation (not in the PDB dump).
class StructResolutionChain
{
public:
    struct Link
    {
        void* slot;
        int64_t index;
        int64_t extra;
    };

    StructResolutionChain() throw()
        : m_kind(1), m_index(-1), m_proto(0), m_end(m_links), m_begin(m_end - 1)
    {
    }

    int m_kind;                 // 0x00
    int m_index;                // 0x04
    const StructProto* m_proto; // 0x08
    Link m_links[15];           // 0x10
    Link* m_end;                // 0x178
    Link* m_begin;              // 0x180
};

    class ExpDescription
    {
    public:
        ExpDescription(int k, int i) throw()
            : kind(k), nameIndex(-1), pInlineEnd(&inlineBuffer[0]), pInlineBegin(&inlineBuffer[-1]),
              flags(-1), extra(0)
        {
            info = i;
        }
        ExpDescription& operator=(const ExpDescription& other);

        int kind;                       // 0x00
        int pad04;
        int info;                       // 0x08
        char pad0c[0x38 - 0x0c];
        int64_t nameIndex;              // 0x38
        char inlineBuffer[0x10];        // 0x40
        char* pInlineEnd;               // 0x50
        char* pInlineBegin;             // 0x58
        int flags;                      // 0x60
        int64_t extra;                  // 0x68
    };

    class ConstructorState
    {
    public:
        char pad00[0x78];
        int m_numRecords;               // 0x78
        char pad7c[0x88 - 0x7c];
        unsigned int m_keyReg;          // 0x88
        char pad8c[0x90 - 0x8c];
        ExpDescription m_key;           // 0x90
        char pad100[0x108 - 0x100];
        const StructProto* m_proto;     // 0x108
    };

    virtual void onRecordFieldAssignment();

protected:
    ExpDescription& getTopExp() const;
    StructAssignmentType checkStructSlotConstruct(const StructProto* proto, const ExpDescription& table,
                                                  const ExpDescription& key, StructResolutionChain& chain);
    unsigned int transformExpressionToRK(ExpDescription& e);

    char pad08[0x4c0 - 0x08];
    ConstructorState* m_topConstructor; // 0x4c0 (inside m_tableConstructors)
};

// src: PC_PDB_2019 0x141a24d20
void CodeGenerator::onRecordFieldAssignment()
{
    m_topConstructor->m_numRecords++;
    ConstructorState& cs = *m_topConstructor;
    cs.m_keyReg = transformExpressionToRK(getTopExp());
    m_topConstructor->m_key = getTopExp();
    StructResolutionChain chain;
    checkStructSlotConstruct(m_topConstructor->m_proto, getTopExp(), ExpDescription(0, 0), chain);
    getTopExp().kind = 0;
}

}}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onRecordFieldAssignment

// @f4 0x141a24e50  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:205
namespace ns_hkbInternal_hks_CodeGenerator_onExpressionStart {
// src: PC_PDB_2019 0x141a24e50
namespace hkbInternal {
namespace hks {
class CodeGenerator {
public:
    virtual void onExpressionEnd();
};
}
}

void hkbInternal::hks::CodeGenerator::onExpressionEnd()
{
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onExpressionStart

// @f4 0x141a24e60  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:210
namespace ns_hkbInternal_hks_CodeGenerator_onExpressionEnd {
// src: PC_PDB_2019 0x141a24e60
namespace hkbInternal {
namespace hks {
class CodeGenerator {
public:
    virtual void onExpressionEnd();
};
}
}

void hkbInternal::hks::CodeGenerator::onExpressionEnd()
{
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onExpressionEnd

// @f4 0x141a24e70  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:472
namespace ns_hkbInternal_hks_CodeGenerator_onExpressionNumber {
struct LocalObject;

struct Node
{
    uint64_t unk00;
    uint64_t unk08;
    Node* next;
    uint8_t* prev;
};

struct Object
{
    uint32_t kind;
    uint32_t unk04;
    float value;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    Node node;
    uint32_t state;
    uint32_t unk64;
    uint64_t unk68;
};
LocalObject* hkbInternal_hks_CodeGenerator_getExpStack(void*);

void hkbInternal_hks_CodeGenerator_onExpressionNumber(void* context, float n)
{
    Object* entry = reinterpret_cast<Object**>(hkbInternal_hks_CodeGenerator_getExpStack(context))[0x76];
    if (!entry)
        return;

    Node* node = &entry->node;
    entry->kind = 5;
    entry->unk38 = (uint64_t)-1;
    node->next = node;
    node->prev = (uint8_t*)node - 1;
    entry->state = 3;
    entry->unk68 = 0;
    entry->value = n;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onExpressionNumber

// @f4 0x141a24ed0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:477
namespace ns_hkbInternal_hks_CodeGenerator_onExpressionString {
namespace hkbInternal {
namespace hks {

class InternString;
template <typename T, int A, int B> class HksDynamicDestructVector;

class CodeGenerator {
public:
    class ExpDescription;

    virtual void onExpressionString(InternString* str);

protected:
    HksDynamicDestructVector<CodeGenerator::ExpDescription, 8, 2>& getExpStack() const;
    unsigned int resolveConstant(InternString* str);
};

// src: PC_PDB_2019 0x141a24ed0
void CodeGenerator::onExpressionString(InternString* str)
{
    char* exp = *reinterpret_cast<char**>(reinterpret_cast<char*>(&getExpStack()) + 0x3b0);
    if (exp != nullptr) {
        unsigned int constant = resolveConstant(str);
        char* head = exp + 0x40;
        *reinterpret_cast<int*>(exp) = 4;
        *reinterpret_cast<__int64*>(exp + 0x38) = -1;
        *reinterpret_cast<char**>(head + 0x10) = head;
        *reinterpret_cast<char**>(head + 0x18) = head - 1;
        *reinterpret_cast<__int64*>(exp + 0x68) = 0;
        *reinterpret_cast<int*>(exp + 0x60) = 4;
        *reinterpret_cast<unsigned int*>(exp + 8) = constant;
    }
}

}  // namespace hks
}  // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_CodeGenerator_onExpressionString

// @f4 0x141a24f50  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:482
namespace ns_hkbInternal_hks_CodeGenerator_onExpressionIntLiteral {
extern uint64_t hkbInternal_hks_NilValue;
extern uint64_t hkbInternal_hks_NilValue_v_cClosure;
extern char str_int_literals_not_enabled_in_compiler_opt;
extern char str_60_bit_literal_not_supported_without_HKS;

void hkbInternal_hks_CodeGenerator_checkCondition(void* object, uint32_t mask, const char* name);
void hkbInternal_hks_CodeGenerator_signalError_hkbScriptInternal(void* object, const char* name);
void* hkbInternal_hks_CodeGenerator_getExpStack(void* object);
uint32_t hkbInternal_hks_CodeGenerator_resolveConstant_HksObject(void* object, void* state);

struct HksObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t flags;
};

struct ExpDescription
{
    uint32_t kind;
    uint32_t unk04;
    uint32_t value;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t next;
    uint64_t prev;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint32_t code;
    uint32_t unk64;
    uint64_t unk68;
};

struct LocalCodeGenerator
{
    uint64_t unk00[0x8];
    uint32_t pad40;
    uint32_t options;
    uint64_t unk24[0x7a];
    ExpDescription* result;
};

class hkbInternal
{
public:
    class hks
    {
    public:
        class CodeGenerator
        {
        public:
            virtual void onExpressionIntLiteral(unsigned __int64 n, int tid);
        };
    };
};

// src: PC_PDB_2019 0x141a24f50
void hkbInternal::hks::CodeGenerator::onExpressionIntLiteral(unsigned __int64 n, int tid)
{
    LocalCodeGenerator* owner = (LocalCodeGenerator*)this;
    HksObject* object = (HksObject*)n;

    uint64_t ko[2];
    ko[0] = hkbInternal_hks_NilValue;
    ko[1] = hkbInternal_hks_NilValue_v_cClosure;

    if (tid == 0x400020)
    {
        hkbInternal_hks_CodeGenerator_checkCondition(owner, owner->options & 1, (const char*)&str_int_literals_not_enabled_in_compiler_opt);
        *(uint64_t*)&ko[1] = (uint64_t)object;
        *(uint32_t*)&ko[0] = 2;
    }
    else if (tid == 0x400021)
    {
        hkbInternal_hks_CodeGenerator_checkCondition(owner, owner->options & 2, (const char*)&str_int_literals_not_enabled_in_compiler_opt);
        hkbInternal_hks_CodeGenerator_signalError_hkbScriptInternal(owner, (const char*)&str_60_bit_literal_not_supported_without_HKS);
    }

    void* stack = hkbInternal_hks_CodeGenerator_getExpStack(owner);
    ExpDescription* result = *(ExpDescription**)((char*)stack + 0x3b0);
    if (result != 0)
    {
        uint32_t code = *(uint32_t*)&ko[0] & 0xf;
        uint32_t computed = hkbInternal_hks_CodeGenerator_resolveConstant_HksObject(owner, &ko);
        result->kind = 4;
        *(uint64_t*)((char*)result + 0x38) = 0xffffffffffffffff;
        uint64_t* list = (uint64_t*)((char*)result + 0x40);
        list[2] = (uint64_t)list;
        list[3] = (uint64_t)((char*)list - 1);
        *(uint64_t*)((char*)result + 0x68) = 0;
        *(uint32_t*)((char*)result + 0x60) = code;
        result->value = computed;
    }
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onExpressionIntLiteral

// @f4 0x141a25040  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:512
namespace ns_hkbInternal_hks_CodeGenerator_onExpressionNil {
struct InitTarget
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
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
    uint32_t unk60;
    uint32_t unk64;
    uint64_t unk68;
};

struct GlobalHolder
{
    uint8_t unk00[0x3b0];
    InitTarget* target;
};

GlobalHolder* hkbInternal_hks_CodeGenerator_getExpStack();

void hkbInternal_hks_CodeGenerator_onExpressionNil()
{
    GlobalHolder* holder = hkbInternal_hks_CodeGenerator_getExpStack();
    InitTarget* target = holder->target;
    if (target == 0)
        return;

    uint8_t* base = (uint8_t*)target + 0x40;
    target->unk00 = 1;
    target->unk38 = 0xffffffffffffffffULL;
    *(uint64_t*)(base + 0x10) = (uint64_t)base;
    *(uint64_t*)(base + 0x18) = (uint64_t)(base - 1);
    target->unk68 = 0;
    target->unk60 = 0;
    target->unk08 = 0;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onExpressionNil

// @f4 0x141a25090  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:517
namespace ns_hkbInternal_hks_CodeGenerator_onExpressionTrue {
struct Global;

struct Node
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x28];
    uint64_t unk38;
    uint8_t unk40[0x20];
    uint32_t unk60;
    uint32_t unk64;
    uint64_t unk68;
};

struct Global
{
    uint8_t unk00[0x3b0];
    Node* node;
};

Global* hkbInternal_hks_CodeGenerator_getExpStack();

void hkbInternal_hks_CodeGenerator_onExpressionTrue()
{
    Global* global = hkbInternal_hks_CodeGenerator_getExpStack();
    Node* node = global->node;
    if (node != 0)
    {
        uint8_t* inner = (uint8_t*)node + 0x40;
        node->unk00 = 2;
        node->unk38 = 0xffffffffffffffffULL;
        *(uint64_t*)(inner + 0x10) = (uint64_t)inner;
        *(uint64_t*)(inner + 0x18) = (uint64_t)inner - 1;
        node->unk60 = 1;
        node->unk68 = 0;
        node->unk08 = 0;
    }
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onExpressionTrue

// @f4 0x141a250e0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:522
namespace ns_hkbInternal_hks_CodeGenerator_onExpressionFalse {
struct Global
{
    uint8_t unk00[0x3b0];
    void* unk3b0;
};

struct Target
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint8_t unk0c[0x2c];
    uint64_t unk38;
    uint8_t unk40[0x10];
    void* unk50;
    void* unk58;
    uint8_t unk60[0x8];
    uint64_t unk68;
};

extern Global* hkbInternal_hks_CodeGenerator_getExpStack();

void hkbInternal_hks_CodeGenerator_onExpressionFalse()
{
    Global* global = hkbInternal_hks_CodeGenerator_getExpStack();
    Target* target = (Target*)global->unk3b0;
    if (target != 0)
    {
        uint8_t* base = (uint8_t*)target + 0x40;
        target->unk00 = 3;
        target->unk38 = 0xffffffffffffffff;
        *(void**)(base + 0x10) = base;
        *(void**)(base + 0x18) = base - 1;
        *(uint32_t*)((uint8_t*)target + 0x60) = 1;
        target->unk68 = 0;
        target->unk08 = 0;
    }
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onExpressionFalse

// @f4 0x141a251e0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:548
namespace ns_hkbInternal_hks_CodeGenerator_onExpressionListNext {
struct Key;
struct Target;

struct Object;
struct Holder;
struct Value;
struct Context;

struct ExpDescription {
    uint8_t unk00[0x60];
    int32_t code;
    void* payload;
};

struct Value {
    int32_t kind;
    int32_t unk04;
    void* object;
    int32_t flag;
    int32_t unk14;
};

struct Holder {
    uint8_t unk00[0x98];
    Value* value;
};

struct Context {
    uint8_t unk00[0x1d50];
    Holder* holder;
};
Key* hkbInternal_hks_CodeGenerator_getTopExp(void*);
void hkbInternal_hks_CodeGenerator_fixExpressionToNextRegister(void*, void*);
void hkbInternal_hks_CodeGenerator_emitExpressionListEntryTyping(Object* object, ExpDescription* item);
Target* hkbInternal_hks_CodeGenerator_getTopFun(Target*);
void hkbInternal_hks_HksDynamicVector_increment_TypeInfo(Holder* holder, Value* value);

static inline void writeValue(Object* object, Value params)
{
    Context* context = reinterpret_cast<Context*>(hkbInternal_hks_CodeGenerator_getTopFun(reinterpret_cast<Target*>(object)));
    Holder* holder = context->holder;
    Value* value = holder->value;
    *value = params;
    hkbInternal_hks_HksDynamicVector_increment_TypeInfo(holder, value);
}

void hkbInternal_hks_CodeGenerator_onExpressionListNext(Object* object)
{
    ExpDescription* item;
    Value params;

    item = reinterpret_cast<ExpDescription*>(hkbInternal_hks_CodeGenerator_getTopExp(object));
    hkbInternal_hks_CodeGenerator_fixExpressionToNextRegister(object, item);
    item = reinterpret_cast<ExpDescription*>(hkbInternal_hks_CodeGenerator_getTopExp(object));
    hkbInternal_hks_CodeGenerator_emitExpressionListEntryTyping(object, item);
    item = reinterpret_cast<ExpDescription*>(hkbInternal_hks_CodeGenerator_getTopExp(object));

    if (item->code != -1) {
        item = reinterpret_cast<ExpDescription*>(hkbInternal_hks_CodeGenerator_getTopExp(object));
        if (item->code == 12) {
            params.kind = 12;
            item = reinterpret_cast<ExpDescription*>(hkbInternal_hks_CodeGenerator_getTopExp(object));
            params.flag = 1;
            params.object = item->payload;
            writeValue(object, params);
        } else {
            item = reinterpret_cast<ExpDescription*>(hkbInternal_hks_CodeGenerator_getTopExp(object));
            params.kind = item->code;
            params.object = 0;
            params.flag = 1;
            writeValue(object, params);
        }
    } else {
        params.object = 0;
        params.kind = -1;
        params.flag = 0;
        writeValue(object, params);
    }
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onExpressionListNext

// @f4 0x141a252c0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:536
namespace ns_hkbInternal_hks_CodeGenerator_onSingleExpressionStart {
extern uint64_t hkbInternal_hks_CodeGenerator_getExpStack(void);
extern void hkbInternal_hks_HksDynamicVector_increment_ExpDescription_8(uint64_t);

void hkbInternal_hks_CodeGenerator_onSingleExpressionStart(void)
{
  uint64_t expStack;

  expStack = hkbInternal_hks_CodeGenerator_getExpStack();
  hkbInternal_hks_HksDynamicVector_increment_ExpDescription_8((uint64_t)(expStack));
  return;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onSingleExpressionStart

// @f4 0x141a252e0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:541
namespace ns_hkbInternal_hks_CodeGenerator_onSingleExpressionEnd {
struct Object {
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
    void* value;
};

Object* hkbInternal_hks_CodeGenerator_getExpStack(void* self);
void hkbInternal_hks_CodeGenerator_fixExpressionToNextRegister(void* self, void* value);
void hkbInternal_hks_HksDynamicVector_decrement_ExpDescription(Object* obj);

void hkbInternal_hks_CodeGenerator_onSingleExpressionEnd(void* self)
{
    Object* first = hkbInternal_hks_CodeGenerator_getExpStack(self);
    hkbInternal_hks_CodeGenerator_fixExpressionToNextRegister(self, first->value);
    Object* second = hkbInternal_hks_CodeGenerator_getExpStack(self);
    hkbInternal_hks_HksDynamicVector_decrement_ExpDescription(second);
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onSingleExpressionEnd

// @f4 0x141a25320  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:215
namespace ns_hkbInternal_hks_CodeGenerator_onSubexpressionStart {
// src: PC_PDB_2019 0x141a25320
namespace hkbInternal {
namespace hks {
class CodeGenerator {
public:
    virtual void onUnaryOperatorStart(unsigned int);
};
}
}

void hkbInternal::hks::CodeGenerator::onUnaryOperatorStart(unsigned int)
{
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onSubexpressionStart

// @f4 0x141a25330  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:220
namespace ns_hkbInternal_hks_CodeGenerator_onUnaryOperatorStart {
// src: PC_PDB_2019 0x141a25330
namespace hkbInternal {
namespace hks {
class CodeGenerator {
public:
    virtual void onUnaryOperatorStart(unsigned int);
};
}
}

void hkbInternal::hks::CodeGenerator::onUnaryOperatorStart(unsigned int)
{
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onUnaryOperatorStart

// @f4 0x141a25340  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:226
void hkbInternal_hks_CodeGenerator_emitPrefixCode();

void hkbInternal_hks_CodeGenerator_onUnaryOperatorEnd(void)
{
    hkbInternal_hks_CodeGenerator_emitPrefixCode();
    return;
}

// @f4 0x141a25350  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:231
namespace ns_hkbInternal_hks_CodeGenerator_onInfixOperatorStart {
extern uint64_t hkbInternal_hks_CodeGenerator_getExpStack(uint64_t);
extern uint64_t hkbInternal_hks_CodeGenerator_getTopExp(void);
extern void hkbInternal_hks_CodeGenerator_emitInfixCode(uint64_t, uint64_t, uint64_t);
extern void hkbInternal_hks_HksDynamicVector_increment_ExpDescription_8(uint64_t);

void hkbInternal_hks_CodeGenerator_onInfixOperatorStart(uint64_t self,uint32_t op)
{
  uint64_t value1;

  value1 = hkbInternal_hks_CodeGenerator_getTopExp();
  hkbInternal_hks_CodeGenerator_emitInfixCode((uint64_t)(self), (uint64_t)(op), (uint64_t)(value1));
  value1 = hkbInternal_hks_CodeGenerator_getExpStack((uint64_t)(self));
  hkbInternal_hks_HksDynamicVector_increment_ExpDescription_8((uint64_t)(value1));
  return;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onInfixOperatorStart

// @f4 0x141a253a0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:237
struct Key;
struct Object;
Object* hkbInternal_hks_CodeGenerator_getExpStack(void*);
void hkbInternal_hks_HksDynamicVector_decrement_ExpDescription(Object*);
Key* hkbInternal_hks_CodeGenerator_getTopExp(void*);
void hkbInternal_hks_CodeGenerator_emitPostfixCode(void* self, int value, void* arg, void* extra);

void hkbInternal_hks_CodeGenerator_onInfixOperatorEnd(void* self, int value)
{
    void* global = hkbInternal_hks_CodeGenerator_getExpStack(self);
    void* extra = *(void**)((uint8_t*)global + 0x3b0);
    hkbInternal_hks_HksDynamicVector_decrement_ExpDescription((Object*)global);
    void* arg = hkbInternal_hks_CodeGenerator_getTopExp(self);
    hkbInternal_hks_CodeGenerator_emitPostfixCode(self, value, arg, extra);
}

// @f4 0x141a25400  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:244
namespace ns_hkbInternal_hks_CodeGenerator_onSubexpressionEnd {
namespace hkbInternal {
namespace hks {
class CodeGenerator {
public:
    virtual void onSubexpressionEnd();
};
}
}

void hkbInternal::hks::CodeGenerator::onSubexpressionEnd()
{
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onSubexpressionEnd

// @f4 0x141a25410  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:713
namespace ns_hkbInternal_hks_CodeGenerator_onExpressionIndexStart {
extern uint64_t hkbInternal_hks_CodeGenerator_getExpStack(uint64_t);
extern uint64_t hkbInternal_hks_CodeGenerator_getTopExp(void);
extern void hkbInternal_hks_CodeGenerator_fixExpressionToAnyRegister(uint64_t, uint64_t);
extern void hkbInternal_hks_HksDynamicVector_increment_ExpDescription_8(uint64_t);

void hkbInternal_hks_CodeGenerator_onExpressionIndexStart(uint64_t self)
{
  uint64_t value1;

  value1 = hkbInternal_hks_CodeGenerator_getTopExp();
  hkbInternal_hks_CodeGenerator_fixExpressionToAnyRegister((uint64_t)(self), (uint64_t)(value1));
  value1 = hkbInternal_hks_CodeGenerator_getExpStack((uint64_t)(self));
  hkbInternal_hks_HksDynamicVector_increment_ExpDescription_8((uint64_t)(value1));
  return;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onExpressionIndexStart

// @f4 0x141a25450  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:721
namespace ns_hkbInternal_hks_CodeGenerator_onExpressionIndexEnd {
namespace hkbInternal {
namespace hks {

template <typename T, int N, int M>
class HksDynamicVector {
public:
    void decrement();

    T& top() {
        return *m_top;
    }

    T& pop() {
        T& elem = *m_top;
        decrement();
        return elem;
    }

    uint8_t m_pad[0x3b0];
    T* m_top;
};

template <typename T, int N, int M>
class HksDynamicDestructVector : public HksDynamicVector<T, N, M> {
};

class CodeGenerator {
public:
    class ExpDescription;

    virtual void onExpressionIndexEnd();

protected:
    HksDynamicDestructVector<ExpDescription, 8, 2>& getExpStack() const;
    void indexExpression(ExpDescription& table, ExpDescription& index);
};

// src: PC_PDB_2019 0x141a25450
void CodeGenerator::onExpressionIndexEnd() {
    ExpDescription& index = getExpStack().pop();
    indexExpression(getExpStack().top(), index);
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_CodeGenerator_onExpressionIndexEnd

// @f4 0x141a254a0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:424
struct Obj
{
    void hkbInternal_hks_CodeGenerator_onPrimaryExpressionStart();
};

void Obj::hkbInternal_hks_CodeGenerator_onPrimaryExpressionStart()
{
}

// @f4 0x141a254b0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:429
namespace ns_hkbInternal_hks_CodeGenerator_onPrimaryExpressionEnd {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::CodeGenerator), 37664 bytes
class CodeGenerator {
public:
    virtual void onPrimaryExpressionEnd();
};

}
}

// The base code generator ignores this callback.
// src: PC_PDB_2019 0x141a254b0
void hkbInternal::hks::CodeGenerator::onPrimaryExpressionEnd()
{
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onPrimaryExpressionEnd

// @f4 0x141a254c0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:463
namespace ns_hkbInternal_hks_CodeGenerator_onSelfCall {
struct Key;

struct ExpDescription
{
    uint8_t unk00[0x3f];
    char text[0x11];
    char* textEnd;
    char* textBegin;
    uint64_t unk60;
    uint64_t unk68;
};

void hkbInternal_hks_CodeGenerator_initConstantString(void* object, ExpDescription* scratch, void* arg);
Key* hkbInternal_hks_CodeGenerator_getTopExp(void*);
void hkbInternal_hks_CodeGenerator_applySelf(void* object, void* result, ExpDescription* scratch);

void hkbInternal_hks_CodeGenerator_onSelfCall(void* object, void* sym)
{
    ExpDescription exp;
    exp.textEnd = &exp.text[1];
    exp.textBegin = &exp.text[0];
    hkbInternal_hks_CodeGenerator_initConstantString(object, &exp, sym);
    void* result = hkbInternal_hks_CodeGenerator_getTopExp(object);
    hkbInternal_hks_CodeGenerator_applySelf(object, result, &exp);
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onSelfCall

// @f4 0x141a25520  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:268
namespace ns_hkbInternal_hks_CodeGenerator_onAssignmentStart {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    int m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x1138];
    uint8_t m1138; // +0x1138
    uint8_t pad1139[0x1ef];
    Object4* m1328; // +0x1328
};

struct Object3
{
    uint8_t pad0[0x1f8];
    void* __restrict m1f8; // +0x1f8
};

struct Object4
{
    int m0; // +0x0
};

void* hkbInternal_hks_CodeGenerator_getExpStack(void*);
Object2* hkbInternal_hks_CodeGenerator_getTopFun(void*) throw();
Object* hkbInternal_hks_CodeGenerator_getTopExp(void*) throw();
void* hkbInternal_hks_CodeGenerator_checkCondition(void*, int, const char*);
void* hkbInternal_hks_CodeGenerator_ExpDescription_operator_assign(void*, Object*);
void* hkbInternal_hks_HksDynamicVector_increment_ExpDescription_4(Object3*);
void hkbInternal_hks_HksDynamicVector_increment_ExpDescription_8(void*);

void hkbInternal_hks_CodeGenerator_onAssignmentStart(void* apArg1, unsigned int varsSoFar)
{
    Object* __restrict value3;
    void* value16;
    Object2* value15;
    Object* result;
    Object* result2;
    void* result3;
    Object2* __restrict result4;
    Object* result5;
    Object3* sub;
    void* result7;
    void* result6;
    void* result8;
    Object2* result9;
    Object2* result10;
    if (1 == varsSoFar)
    {
        int value5;
        result = hkbInternal_hks_CodeGenerator_getTopExp(apArg1);
        if (6 > result->m0) {
            value3 = result;
            L_31: ;
            value5 = 0;
        } else {
            result2 = hkbInternal_hks_CodeGenerator_getTopExp(apArg1);
            if (0xa < result2->m0)
            {
                value3 = result2;
                goto L_31;
            }
            value5 = 1;
        }
        result3 = hkbInternal_hks_CodeGenerator_checkCondition(apArg1, value5, "syntax error (non-variable on the right hand side of an assignment)");
        result4 = hkbInternal_hks_CodeGenerator_getTopFun(apArg1);
        sub = (Object3*)&result4->m1138;
        result5 = hkbInternal_hks_CodeGenerator_getTopExp(apArg1);
        result6 = hkbInternal_hks_CodeGenerator_ExpDescription_operator_assign((sub->m1f8), result5);
        result7 = hkbInternal_hks_HksDynamicVector_increment_ExpDescription_4(sub);
        result8 = hkbInternal_hks_CodeGenerator_getExpStack(apArg1);
        hkbInternal_hks_HksDynamicVector_increment_ExpDescription_8(result8);
        return;
    }
    result9 = hkbInternal_hks_CodeGenerator_getTopFun(apArg1);
    int value19;
    if ((&result9->m1328->m0)[0] < 6) {
        value16 = result9->m1328;
        value15 = result9;
        L_b6: ;
        value19 = 0;
    } else {
        result10 = hkbInternal_hks_CodeGenerator_getTopFun(apArg1);
        if (0xa < result10->m1328->m0)
        {
            value15 = result10;
            value16 = result10->m1328;
            goto L_b6;
        }
        value19 = 1;
    }
    hkbInternal_hks_CodeGenerator_checkCondition(apArg1, value19, "syntax error (non-variable on the right hand side of an assignment)");
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onAssignmentStart

// @f4 0x141a25600  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:290
namespace ns_hkbInternal_hks_CodeGenerator_onAssignmentEnd {
namespace hkbInternal {
struct lua_State;

struct HksCompilerSettings {
    char pad[40];
};

namespace hks {

struct Method;
struct StructProto;
struct StructSlot {
    char pad[1];
};

class CompilerParseAcceptor {
public:
    virtual ~CompilerParseAcceptor() {}
};

class BinOperatorEnum {
public:
    uint8_t pad0;
};

class UnOperatorEnum {
public:
    uint8_t pad0;
};

template <typename T, int N, int M>
class HksDynamicVector {
public:
    void decrement();
};

template <typename T, int N, int M>
class HksDynamicDestructVector {
public:
    char pad[1];
};

class CodeGenerator : public CompilerParseAcceptor, public BinOperatorEnum, public UnOperatorEnum {
public:
    struct ConstructorState {
        char pad[1];
    };
    struct NamePart {
        char pad[1];
    };
    class ExpDescription {
    public:
        ExpDescription(int t, int r)
            : type(t)
            , reg(r)
            , unk38(-1)
            , vecBegin(buf)
            , vecTop(buf - 1)
        {
            unk68 = 0;
            unk60 = -1;
        }

        int type;           // 0x00
        int pad04;          // 0x04
        int reg;            // 0x08
        char pad0c[0x2c];   // 0x0c
        int64_t unk38;      // 0x38
        char buf[0x10];     // 0x40
        char* vecBegin;     // 0x50
        char* vecTop;       // 0x58
        int unk60;          // 0x60
        int pad64;          // 0x64
        void* unk68;        // 0x68
    };

    class FunctionGenerationState {
    public:
        class TypeInfo {
        public:
            int unk00;
            int pad04;
            void* unk08;
        };

        class ExpListEntry {
        public:
            ~ExpListEntry();

            HksDynamicVector<TypeInfo, 4, 2> types; // 0x00
            char pad01[0x90 - 1];                   // 0x01
            TypeInfo* topType;                      // 0x90
        };

        char pad00[0xc44];                                          // 0x0000
        int unkC44;                                                 // 0x0c44
        char padC48[0x1138 - 0xc48];                                // 0x0c48
        HksDynamicVector<ExpDescription, 4, 2> expDescList;         // 0x1138
        char pad1139[0x1328 - 0x1138 - 1];                          // 0x1139
        ExpDescription* topExpDesc;                                 // 0x1328
        char pad1330[0x17c0 - 0x1330];                              // 0x1330
        HksDynamicVector<ExpListEntry, 4, 2> expList;               // 0x17c0
        char pad17c1[0x1d50 - 0x17c0 - 1];                          // 0x17c1
        ExpListEntry* topExpList;                                   // 0x1d50
    };

    virtual void onAssignmentEnd(unsigned int varsSoFar);

protected:
    FunctionGenerationState& getTopFun() const;
    void storeVariable(ExpDescription& dst, ExpDescription& src);

    uint8_t pad0a[6];                                                       // 0x0a
    lua_State* m_state;                                                     // 0x10
    CodeGenerator* m_next;                                                  // 0x18
    void* m_stateInterface;                                                 // 0x20
    HksCompilerSettings m_settings;                                         // 0x28
    HksDynamicDestructVector<ConstructorState, 4, 2> m_tableConstructors;   // 0x50
    char pad51[1240 - 80 - 1];
    HksDynamicVector<NamePart, 4, 2> m_functionNameStack;                   // 0x4d8
    char pad4d9[1376 - 1240 - 1];
    HksDynamicDestructVector<FunctionGenerationState, 4, 4> m_fungenStack;  // 0x560
    char pad561[32232 - 1376 - 1];
    int m_assignmentSkipStore;                                              // 0x7de8
    unsigned int m_assignmentNumExpressions;                                // 0x7dec
    Method* m_parseResult;                                                  // 0x7df0
    char m_structProto[32304 - 32248];                                      // 0x7df8
    StructSlot m_dummySlots[5352];                                          // 0x7e30
    const StructProto* m_mkStructProto;                                     // 0x9318
};

// src: PC_PDB_2019 0x141a25600
void CodeGenerator::onAssignmentEnd(unsigned int varsSoFar)
{
    if (!m_assignmentSkipStore) {
        ExpDescription exp(13, getTopFun().unkC44 - 1);
        FunctionGenerationState::ExpListEntry* entry = getTopFun().topExpList;
        exp.unk60 = entry->topType->unk00;
        exp.unk68 = entry->topType->unk08;
        storeVariable(*getTopFun().topExpDesc, exp);
        entry->types.decrement();
    }
    m_assignmentSkipStore = 0;
    getTopFun().expDescList.decrement();
    if (varsSoFar == 1) {
        FunctionGenerationState& topFun = getTopFun();
        FunctionGenerationState::ExpListEntry* entry = topFun.topExpList;
        topFun.expList.decrement();
        entry->~ExpListEntry();
    }
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_CodeGenerator_onAssignmentEnd

// @f4 0x141a25740  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:311
extern uint64_t hkbInternal_hks_CodeGenerator_getExpStack(void);
extern void hkbInternal_hks_HksDynamicVector_increment_ExpDescription_8(uint64_t);

void hkbInternal_hks_CodeGenerator_onAssignmentNextStart(void)
{
  uint64_t expStack;

  expStack = hkbInternal_hks_CodeGenerator_getExpStack();
  hkbInternal_hks_HksDynamicVector_increment_ExpDescription_8((uint64_t)(expStack));
  return;
}

// @f4 0x141a25760  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:317
namespace ns_hkbInternal_hks_CodeGenerator_onAssignmentNextEnd {
// src: PC_PDB_2019 0x141a25760 (symbol map: hkbInternal::hks::CodeGenerator::onAssignmentNextEnd(); getTopExp, getTopFun,
//      getExpStack, fixAssignmentConflicts, ExpDescription::operator=, HksDynamicVector increment/decrement)

namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 0x141a54bd0
template <class T, int A, int B>
class HksDynamicVector
{
public:
    T& increment();
    void decrement();

    void push(const T& value)
    {
        *m_next = value;
        increment();
    }

    uint8_t unk00[0x1f0];
    T* m_current;   // 1f0
    T* m_next;      // 1f8
    int m_size;     // 200
    int m_capacity; // 204
};

template <class T, int A, int B>
class HksDynamicDestructVector : public HksDynamicVector<T, A, B>
{
};

// src: PC_PDB_2019 0x141a25760
class CodeGenerator
{
public:
    class ExpDescription
    {
    public:
        ExpDescription& operator=(const ExpDescription& other);

        int m_kind;   // 00
    };

    class FunctionGenerationState
    {
    public:
        uint8_t unk00[0x1138];
        HksDynamicVector<ExpDescription, 4, 2> m_assignTargets;   // 1138
    };

    virtual void onAssignmentNextEnd();

protected:
    ExpDescription& getTopExp() const;
    FunctionGenerationState& getTopFun() const;
    HksDynamicDestructVector<ExpDescription, 8, 2>& getExpStack() const;
    void fixAssignmentConflicts();
};

void CodeGenerator::onAssignmentNextEnd()
{
    ExpDescription& e = getTopExp();
    if (e.m_kind == 6) {
        fixAssignmentConflicts();
    }
    getTopFun().m_assignTargets.push(e);
    getExpStack().decrement();
}

}  // namespace hks
}  // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_CodeGenerator_onAssignmentNextEnd

// @f4 0x141a257e0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:330
namespace ns_hkbInternal_hks_CodeGenerator_onAssignmentBodyStart {
extern uint64_t hkbInternal_hks_CodeGenerator_getTopFun(void);
extern void hkbInternal_hks_CodeGenerator_FunctionGenerationState_ExpListEntry_ctor(uint64_t, uint64_t);
extern uint64_t hkbInternal_hks_HksDynamicVector_increment_ExpListEntry(uint64_t);

void hkbInternal_hks_CodeGenerator_onAssignmentBodyStart(int64_t self)
{
  int64_t value1;

  value1 = hkbInternal_hks_CodeGenerator_getTopFun();
  value1 = hkbInternal_hks_HksDynamicVector_increment_ExpListEntry((uint64_t)(value1 + 0x17c0));
  if (value1 == 0) {
    return;
  }
  hkbInternal_hks_CodeGenerator_FunctionGenerationState_ExpListEntry_ctor((uint64_t)(value1), (uint64_t)(*(uint64_t *)(self + 0x10)));
  return;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onAssignmentBodyStart

// @f4 0x141a25820  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:335
namespace ns_hkbInternal_hks_CodeGenerator_onAssignmentBodyEnd {
namespace hkbInternal
{
    struct lua_State;

    enum HksObjectType
    {
        TANY = -2,
        TNONE = -1,
        TNIL = 0,
        TSTRUCT = 12
    };

    namespace hks
    {
        class StructProto;
        struct Method;

        enum Opcode
        {
            OP_MOVE = 7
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
                EXP_VOID = 0
            };

            class ExpDescription
            {
            public:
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

            class FunctionGenerationState
            {
            public:
                class TypeInfo
                {
                public:
                    TypeInfo() : m_type(TNONE), m_proto(0), m_known(0) {}
                    TypeInfo(HksObjectType type, const StructProto* proto) : m_type(type), m_proto(proto), m_known(1) {}

                    HksObjectType m_type;
                    const StructProto* m_proto;
                    int m_known;
                };

                class ExpListEntry
                {
                public:
                    HksDynamicVector<TypeInfo, 4, 2> m_types;
                    char m_padA8[0x158 - 0xa8];
                };

                char m_header[0xc44];
                unsigned int m_firstFreeReg;
                char m_padc48[0x1138 - 0xc48];
                HksDynamicDestructVector<ExpDescription, 4, 2> m_assignLHS;
                char m_pad1340[0x17c0 - 0x1340];
                HksDynamicDestructVector<ExpListEntry, 4, 2> m_expListStack;
            };

            virtual void onAssignmentBodyEnd(unsigned int numExpressions);

        protected:
            HksDynamicDestructVector<ExpDescription, 8, 2>& getExpStack() const;
            FunctionGenerationState& getTopFun() const;
            ExpDescription& getTopExp() const;
            int fixExpressionForAssignment(unsigned int numVariables, unsigned int numExpressions);
            void setOneReturn(ExpDescription& exp);
            void storeVariable(ExpDescription& var, ExpDescription& exp);

            lua_State* m_state;
            char m_pad18[0x7de8 - 0x18];
            int m_assignmentSkipStore;
            unsigned int m_assignmentNumExpressions;
        };

        // src: PC_PDB_2019 0x141a25820
        void CodeGenerator::onAssignmentBodyEnd(unsigned int numExpressions)
        {
            m_assignmentSkipStore = 0;
            const unsigned int numVariables = getTopFun().m_assignLHS.m_size;
            HksDynamicVector<FunctionGenerationState::TypeInfo, 4, 2>& types = getTopFun().m_expListStack.m_top->m_types;
            if (numExpressions != numVariables)
            {
                const int nilFill = fixExpressionForAssignment(numVariables, numExpressions);
                if (getTopExp().m_inferredType == TSTRUCT)
                    types.push(FunctionGenerationState::TypeInfo(TSTRUCT, getTopExp().m_inferredProto));
                else if (getTopExp().m_inferredType != TNONE)
                    types.push(FunctionGenerationState::TypeInfo(getTopExp().m_inferredType, 0));
                else
                    types.push(FunctionGenerationState::TypeInfo());
                if (numExpressions > numVariables)
                {
                    getTopFun().m_firstFreeReg -= numExpressions - numVariables;
                    for (unsigned int i = 0; i < numExpressions - numVariables; ++i)
                        types.decrement();
                }
                else
                {
                    for (unsigned int i = 0; i < numVariables - numExpressions; ++i)
                    {
                        if (nilFill)
                            types.push(FunctionGenerationState::TypeInfo(TNIL, 0));
                        else
                            types.push(FunctionGenerationState::TypeInfo());
                    }
                }
            }
            else
            {
                setOneReturn(getTopExp());
                storeVariable(*getTopFun().m_assignLHS.m_top, getTopExp());
                m_assignmentSkipStore = 1;
            }
            getExpStack().decrement();
        }
    }
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onAssignmentBodyEnd

// @f4 0x141a25a10  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:192
namespace ns_hkbInternal_hks_CodeGenerator_onStatementStart {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::CodeGenerator), 37664 bytes
class CodeGenerator {
public:
    virtual void onStatementStart();
};

}
}

// The base code generator ignores this callback.
// src: PC_PDB_2019 0x141a25a10
void hkbInternal::hks::CodeGenerator::onStatementStart()
{
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onStatementStart

// @f4 0x141a25a20  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:197
namespace ns_hkbInternal_hks_CodeGenerator_onStatementEnd {
struct Object;

struct Object
{
    uint8_t pad0[0xc44];
    int mc44; // +0xc44
    uint8_t padc48[0x240];
    int me88; // +0xe88
};

Object* hkbInternal_hks_CodeGenerator_getTopFun(void*);

Object* hkbInternal_hks_CodeGenerator_onStatementEnd(void* apArg1)
{
    Object* result = hkbInternal_hks_CodeGenerator_getTopFun(apArg1);
    Object* result2 = hkbInternal_hks_CodeGenerator_getTopFun(apArg1);
    result2->mc44 = result->me88;
    return result2;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onStatementEnd

// @f4 0x141a25a60  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:249
extern uint64_t hkbInternal_hks_CodeGenerator_getExpStack(void);
extern void hkbInternal_hks_HksDynamicVector_increment_ExpDescription_8(uint64_t);

void hkbInternal_hks_CodeGenerator_onSimpleStatementStart(void)
{
  uint64_t expStack;

  expStack = hkbInternal_hks_CodeGenerator_getExpStack();
  hkbInternal_hks_HksDynamicVector_increment_ExpDescription_8((uint64_t)(expStack));
  return;
}

// @f4 0x141a25a80  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:257
namespace ns_hkbInternal_hks_CodeGenerator_onSimpleStatementEnd {
extern uint64_t hkbInternal_hks_CodeGenerator_getExpStack(void);
extern void hkbInternal_hks_HksDynamicVector_decrement_ExpDescription(uint64_t);

void hkbInternal_hks_CodeGenerator_onSimpleStatementEnd(void)
{
  uint64_t expStack;

  expStack = hkbInternal_hks_CodeGenerator_getExpStack();
  hkbInternal_hks_HksDynamicVector_decrement_ExpDescription((uint64_t)(expStack));
  return;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onSimpleStatementEnd

// @f4 0x141a25aa0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:262
namespace ns_hkbInternal_hks_CodeGenerator_onSimpleStatementFuncall {
struct Key {
    uint64_t unk00;
    uint32_t index;
};

struct Flags {
    uint32_t flags;
};

Key* hkbInternal_hks_CodeGenerator_getTopExp(void* self);
Flags* hkbInternal_hks_CodeGenerator_getTopFunInst(void* self, uint32_t index);

void hkbInternal_hks_CodeGenerator_onSimpleStatementFuncall(void* self)
{
    Key* key = hkbInternal_hks_CodeGenerator_getTopExp(self);
    Flags* first = hkbInternal_hks_CodeGenerator_getTopFunInst(self, key->index);

    key = hkbInternal_hks_CodeGenerator_getTopExp(self);
    Flags* second = hkbInternal_hks_CodeGenerator_getTopFunInst(self, key->index);

    uint32_t flags = first->flags;
    flags &= 0xffff01ff;
    flags |= 0x100;
    second->flags = flags;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onSimpleStatementFuncall

// @f4 0x141a25b00  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:406
extern uint64_t hkbInternal_hks_CodeGenerator_getExpStack(void);
extern void hkbInternal_hks_HksDynamicVector_increment_ExpDescription_8(uint64_t);

void hkbInternal_hks_CodeGenerator_onConditionalStart(void)
{
  uint64_t expStack;

  expStack = hkbInternal_hks_CodeGenerator_getExpStack();
  hkbInternal_hks_HksDynamicVector_increment_ExpDescription_8((uint64_t)(expStack));
  return;
}

// @f4 0x141a25b20  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:411
namespace ns_hkbInternal_hks_CodeGenerator_onConditionalEnd {
extern uint64_t hkbInternal_hks_CodeGenerator_getExpStack(void);
extern uint64_t hkbInternal_hks_CodeGenerator_getTopFun(uint64_t);
extern void hkbInternal_hks_CodeGenerator_emitGoIfTrue(uint64_t, uint64_t);
extern void hkbInternal_hks_HksDynamicVector_decrement_ExpDescription(uint64_t);

void hkbInternal_hks_CodeGenerator_onConditionalEnd(uint64_t self)
{
  int *value1;
  int64_t value2;

  value2 = hkbInternal_hks_CodeGenerator_getExpStack();
  value1 = *(int **)(value2 + 0x3b0);
  hkbInternal_hks_HksDynamicVector_decrement_ExpDescription((uint64_t)(value2));
  if (*value1 == 1) {
    *value1 = 3;
  }
  hkbInternal_hks_CodeGenerator_emitGoIfTrue((uint64_t)(self), (uint64_t)(value1));
  value2 = hkbInternal_hks_CodeGenerator_getTopFun((uint64_t)(self));
  *(int *)(*(int64_t *)(value2 + 0x1798) + 0x14) = value1[0xf];
  return;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onConditionalEnd

// @f4 0x141a25b80  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator_struct.cpp:838
extern uint64_t hkbInternal_hks_s_compilerTypeName_2[];
extern uint8_t str_Only_number_is_allowed_as_a_type_for_num;

void hkbInternal_hks_CodeGenerator_resolveTypeDecoration(void* self, void* arg, int* outIndex, void* outValue);
void hkbInternal_hks_CodeGenerator_signalError_hkbScriptInternal_2(void* self, void* name, void* value);
void hkbInternal_hks_CodeGenerator_createLocalVariable_InternString(void* self, void* arg, int a3, int a4, void* value);

void hkbInternal_hks_CodeGenerator_onForNumericIteratorTyped(void* self, void* arg, void* value)
{
    int index = -1;
    uint64_t outValue;
    hkbInternal_hks_CodeGenerator_resolveTypeDecoration(self, value, &index, &outValue);

    int idx = index;
    if ((uint32_t)(idx + 1) > 1 && idx != 3)
        hkbInternal_hks_CodeGenerator_signalError_hkbScriptInternal_2(self, &str_Only_number_is_allowed_as_a_type_for_num, reinterpret_cast<void**>(hkbInternal_hks_s_compilerTypeName_2)[idx]);

    hkbInternal_hks_CodeGenerator_createLocalVariable_InternString(self, arg, 3, idx, (void*)outValue);
}

// @f4 0x141a25c20  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator_struct.cpp:830
namespace ns_hkbInternal_hks_CodeGenerator_onForListIteratorTyped {
// src: PC_PDB_2019 0x141a25c20
struct InternString;
struct StructProto;
struct Method { char pad[0xe]; unsigned short m_numLocals; };
struct FunctionGenerationState { char pad[0x1798]; Method* m_method; };
FunctionGenerationState& hkbInternal_hks_CodeGenerator_getTopFun(const CodeGenerator* cg);
void hkbInternal_hks_CodeGenerator_resolveTypeDecoration(CodeGenerator* cg, InternString* typestr, int* outType, const StructProto** outProto);
void hkbInternal_hks_CodeGenerator_createLocalVariable_InternString(CodeGenerator* cg, InternString* name, unsigned int reg, int type, const StructProto* proto);
void hkbInternal_hks_CodeGenerator_onForListIteratorTyped(CodeGenerator* self, InternString* name, InternString* typestr)
{
  int paramType = hkbInternal::TNONE;
  const StructProto* proto = 0;
  hkbInternal_hks_CodeGenerator_resolveTypeDecoration(self, typestr, &paramType, &proto);
  unsigned int reg = hkbInternal_hks_CodeGenerator_getTopFun(self).m_method->m_numLocals++;
  hkbInternal_hks_CodeGenerator_createLocalVariable_InternString(self, name, reg, paramType, proto);
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onForListIteratorTyped

// @f4 0x141a25ca0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator_struct.cpp:785
namespace ns_hkbInternal_hks_CodeGenerator_onFunctionParamTyped {
extern uint64_t hkbInternal_hks_CodeGenerator_getTopFun(uint64_t);
extern void hkbInternal_hks_CodeGenerator_resolveTypeDecoration(uint64_t, uint64_t, uint64_t, uint64_t);
extern void hkbInternal_hks_CodeGenerator_createLocalVariable_InternString(uint64_t, uint64_t, uint32_t, uint32_t, uint64_t);

void hkbInternal_hks_CodeGenerator_onFunctionParamTyped(uint64_t self,uint64_t name,uint64_t typestr)
{
  int64_t topFun;
  uint32_t paramType [2];
  uint64_t proto [2];

  paramType[0] = 0xffffffff;
  proto[0] = 0;
  hkbInternal_hks_CodeGenerator_resolveTypeDecoration((uint64_t)(self), (uint64_t)(typestr), (uint64_t)(paramType), (uint64_t)(proto));
  topFun = hkbInternal_hks_CodeGenerator_getTopFun((uint64_t)(self));
  hkbInternal_hks_CodeGenerator_createLocalVariable_InternString((uint64_t)(self), (uint64_t)(name), (uint32_t)(*(uint32_t *)(topFun + 0xf60)), (uint32_t)(paramType[0]), (uint64_t)(proto[0]));
  topFun = hkbInternal_hks_CodeGenerator_getTopFun((uint64_t)(self));
  *(int *)(topFun + 0xf60) = *(int *)(topFun + 0xf60) + 1;
  return;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onFunctionParamTyped

// @f4 0x141a25d20  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator_struct.cpp:811
namespace ns_hkbInternal_hks_CodeGenerator_onLocalDefinedTyped {
// src: PC_PDB_2019 0x141a25d20

namespace hkbInternal {

enum HksObjectType
{
    HKS_TNONE = -1,
    HKS_TSTRUCT = 12
};

namespace hks {

class InternString;
class StructProto;

template<class T, int N, int M>
class HksDynamicVector
{
public:
    T& increment();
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
            int m_isLocal;

            TypeInfo(HksObjectType type, const StructProto* proto)
                : m_type(type), m_proto(proto), m_isLocal(1)
            {
            }
        };

        uint8_t unk0000[0x17b0];
        unsigned int m_numActiveLocals;                         // +0x17b0
        uint8_t unk17b4[0x1d68 - 0x17b4];
        HksDynamicVector<TypeInfo, 4, 2> m_localTypes;          // +0x1d68
    };

    virtual void onLocalDefinedTyped(InternString* name, InternString* typestr);

protected:
    void resolveTypeDecoration(InternString* typestr, HksObjectType& type, const StructProto*& proto);
    FunctionGenerationState& getTopFun() const;
    void createLocalVariable(InternString* name, unsigned int index, HksObjectType type, const StructProto* proto);
};

void CodeGenerator::onLocalDefinedTyped(InternString* name, InternString* typestr)
{
    HksObjectType resolvedType = HKS_TNONE;
    const StructProto* resolvedProto;
    resolveTypeDecoration(typestr, resolvedType, resolvedProto);
    FunctionGenerationState& topFun = getTopFun();
    const HksObjectType paramType = resolvedType;
    const StructProto* const proto = resolvedProto;
    createLocalVariable(name, topFun.m_numActiveLocals, paramType, proto);
    if (paramType == HKS_TSTRUCT)
        getTopFun().m_localTypes.increment() = FunctionGenerationState::TypeInfo(paramType, proto);
    else
        getTopFun().m_localTypes.increment() = FunctionGenerationState::TypeInfo(paramType, 0);
    ++getTopFun().m_numActiveLocals;
}

} }
}   // namespace ns_hkbInternal_hks_CodeGenerator_onLocalDefinedTyped

// @f4 0x141a25e10  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator_struct.cpp:36
namespace ns_hkbInternal_hks_CodeGenerator_onDefstruct {
struct CodeGenerator;

struct CodeGenerator
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    uint8_t pad18[0x10];
    int m28; // +0x28
    uint8_t pad2c[0x7dcc];
    unsigned char m7df8; // +0x7df8
};

void hkbInternal_hks_StructProto_ctor(void*, void*, void*);
int hkbInternal_hks_StructUtil_resolveType(void*, void*);
void hkbInternal_hks_CodeGenerator_signalError_InternString_hkbScriptInternal(CodeGenerator*, const char*, void*);

void hkbInternal_hks_CodeGenerator_onDefstruct(CodeGenerator* apArg1, void* name)
{
    if (apArg1->m28 != 0)
    {
        if (hkbInternal_hks_StructUtil_resolveType(name, name) != -1)
        {
            hkbInternal_hks_CodeGenerator_signalError_InternString_hkbScriptInternal(apArg1, "Cannot use '%s' as a structure name.", name);
        }
        if (&apArg1->m7df8 != 0)
        {
            hkbInternal_hks_StructProto_ctor(&apArg1->m7df8, apArg1->m10, name);
        }
    }
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onDefstruct

// @f4 0x141a25e70  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator_struct.cpp:51
namespace ns_hkbInternal_hks_CodeGenerator_onDefstructBacktable {
extern void hkbInternal_hks_StructProto_enableBacking(void* arg);
void hkbInternal_hks_CodeGenerator_signalError_hkbScriptInternal(void*,void*);

struct CodeGenerator
{
    uint8_t unk00[0x28];
    int hasProxyTable;
    uint8_t unk2C[0x7DF8 - 0x2C];
    uint8_t proxyTableBlock[0x7E04 - 0x7DF8];
    int proxyTableDefined;
};

void hkbInternal_hks_CodeGenerator_onDefstructBacktable(CodeGenerator* parser)
{
    if (parser->hasProxyTable == 0)
        return;

    if (parser->proxyTableDefined == 0)
    {
        hkbInternal_hks_StructProto_enableBacking(parser->proxyTableBlock);
    }
    else
    {
        hkbInternal_hks_CodeGenerator_signalError_hkbScriptInternal(parser, (void*)("Duplicate 'proxytable' slot definition."));
    }
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onDefstructBacktable

// @f4 0x141a25ea0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator_struct.cpp:68
namespace ns_hkbInternal_hks_CodeGenerator_onDefstructMetaslot {
namespace hkbInternal
{
	struct lua_State;
	enum HksObjectType { TANY = 0, TTABLE = 5 };

	extern const char str_Invalid_type_name_s_for_meta_slot_Must_b[];
	extern const char str_Undefined_structure_type_s_in_slot_defin[];

	namespace hks
	{
		class InternString;

		class StructProto
		{
		public:
			void enableMeta(HksObjectType type);
			void enableMeta(const StructProto* proto);
			bool hasMeta() const { return m_metaSlot != 0; }
			uint64_t unk00;
			int m_metaSlot;           // 08
			int pad0C;
			uint64_t unk10;
			InternString* m_name;     // 18
		};

		namespace StructUtil
		{
			HksObjectType resolveType(InternString* name);
			const StructProto* findProto(lua_State* s, InternString* name);
		}

		class CodeGenerator
		{
		public:
			virtual void onDefstructMetaslot(InternString* typeName);
		protected:
			void signalError(const char* msg);
			void signalError(const char* msg, InternString* name);
		public:
			uint8_t unk08[8];
			lua_State* m_state;       // 10
			uint8_t unk18[0x10];
			int m_inStructDef;        // 28
			uint8_t unk2C[0x7DCC];
			StructProto m_currentProto;  // 7DF8
		};

		// src: PC_PDB_2019 0x141a25ea0
		void CodeGenerator::onDefstructMetaslot(InternString* typeName)
		{
			if (!m_inStructDef)
				return;
			if (m_currentProto.hasMeta())
				signalError("Duplicate 'meta' slot definition.");
			HksObjectType type = StructUtil::resolveType(typeName);
			if (type != ::hkbInternal::TNONE) {
				if (type == ::hkbInternal::TANY)
					type = TANY;
				else if (type != TTABLE)
					signalError(str_Invalid_type_name_s_for_meta_slot_Must_b, typeName);
				m_currentProto.enableMeta(type);
			} else {
				const StructProto* proto = StructUtil::findProto(m_state, typeName);
				if (!proto) {
					if (typeName == m_currentProto.m_name)
						proto = &m_currentProto;
					else
						signalError(str_Undefined_structure_type_s_in_slot_defin, typeName);
				}
				m_currentProto.enableMeta(proto);
			}
		}
	}
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onDefstructMetaslot

// @f4 0x141a25fa0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator_struct.cpp:112
namespace ns_hkbInternal_hks_CodeGenerator_onDefstructDefSlot {
namespace hkbInternal {

struct lua_State;

enum HksObjectType {
    TYPE_ANY = -2,
    TYPE_UNKNOWN = -1,
    TYPE_NIL = 0,
    TYPE_UI64 = 11,
    TYPE_STRUCT = 12
};

namespace hks {

class InternString;

class StructProto {
public:
    uint8_t pad00[0x18];
    InternString* m_name;

    int checkNewSlotName(InternString* name) const;
    int canAddSlot() const;
    void addSlot(InternString* name, HksObjectType type);
    void addSlot(InternString* name, const StructProto* proto);
};

namespace StructUtil {
HksObjectType resolveType(InternString* typeName);
const StructProto* findProto(lua_State* s, InternString* typeName);
} // namespace StructUtil

class CodeGenerator {
public:
    virtual ~CodeGenerator();
    uint8_t pad08[0x08];
    lua_State* m_state;           // +0x10
    uint8_t pad18[0x10];
    int m_inStruct;               // +0x28
    uint8_t pad2C[0x7DCC];
    StructProto m_currentProto;   // +0x7DF8

    virtual void onDefstructDefSlot(InternString* name, InternString* typeName);

protected:
    void signalError(const char* msg);
    void signalError(const char* fmt, InternString* arg);
};

// src: PC_PDB_2019 0x141a25fa0
void CodeGenerator::onDefstructDefSlot(InternString* name, InternString* typeName) {
    if (!m_inStruct) {
        return;
    }

    if (!m_currentProto.checkNewSlotName(name)) {
        signalError("Duplicate slot name.");
    }
    if (!m_currentProto.canAddSlot()) {
        signalError("Too many slots in the structure. Cannot add any more.");
    }

    HksObjectType type = StructUtil::resolveType(typeName);
    if (type != TYPE_UNKNOWN) {
        if (type == TYPE_ANY) {
            type = TYPE_NIL;
        } else if (type == TYPE_STRUCT) {
            signalError("Cannot use 'struct' as a type name. Must be a structure name.");
        } else if (type == TYPE_UI64) {
            signalError("Unable to store UI64 values in a structure.");
        }
        m_currentProto.addSlot(name, type);
    } else {
        const StructProto* proto = StructUtil::findProto(m_state, typeName);
        if (!proto) {
            if (typeName == m_currentProto.m_name) {
                proto = &m_currentProto;
            } else {
                signalError("Undefined structure type '%s' in slot definition.", typeName);
            }
        }
        m_currentProto.addSlot(name, proto);
    }
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_CodeGenerator_onDefstructDefSlot

// @f4 0x141a260d0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator_struct.cpp:167
extern uint64_t hkbInternal_hks_StructProto_isEqual(uint64_t, uint64_t);
extern uint64_t hkbInternal_hks_StructUtil_findProto_InternString(uint64_t, uint64_t);
extern void hkbInternal_hks_StructUtil_newStructProto(uint64_t, uint64_t);
extern uint64_t hkbInternal_hks_StructUtil_canAddAnotherProto(uint64_t);
extern void hkbInternal_hks_CodeGenerator_signalError_hkbScriptInternal(uint64_t, uint64_t);
extern void hkbInternal_hks_CodeGenerator_signalError_InternString_hkbScriptInternal(uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_CodeGenerator_onDefstructEnd(int64_t self)
{
  int value1;
  int64_t internString;

  if (*(int *)(self + 0x28) != 0) {
    if (((*(int64_t *)(self + 0x7df8) == 3) && (*(int *)(self + 0x7e00) == 0)) &&
       (*(int *)(self + 0x7e04) == 0)) {
      hkbInternal_hks_CodeGenerator_signalError_hkbScriptInternal((uint64_t)(self), (uint64_t)("Empty structure definitions are not allowed."));
    }
    internString = hkbInternal_hks_StructUtil_findProto_InternString((uint64_t)(*(uint64_t *)(self + 0x10)), (uint64_t)(*(uint64_t *)(self + 0x7e10)));
    if (internString != 0) {
      value1 = (int)hkbInternal_hks_StructProto_isEqual((uint64_t)(internString), (uint64_t)(self + 0x7df8));
      if (value1 != 0) {
        return;
      }
      hkbInternal_hks_CodeGenerator_signalError_InternString_hkbScriptInternal((uint64_t)(self), (uint64_t)("Structure \'%s\' already has a different definition."), (uint64_t)(*(uint64_t *)(self + 0x7e10)));
    }
    value1 = (int)hkbInternal_hks_StructUtil_canAddAnotherProto((uint64_t)(*(uint64_t *)(self + 0x10)));
    if (value1 == 0) {
      hkbInternal_hks_CodeGenerator_signalError_hkbScriptInternal((uint64_t)(self), (uint64_t)("Cannot define another structure in this VM: too many structure prototypes."));
    }
    hkbInternal_hks_StructUtil_newStructProto((uint64_t)(*(uint64_t *)(self + 0x10)), (uint64_t)(self + 0x7df8));
  }
  return;
}

// @f4 0x141a26190  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator_struct.cpp:204
namespace ns_hkbInternal_hks_CodeGenerator_onMkStructStart {
extern char str_Attempt_to_reference_an_undefined_struct[];

void* hkbInternal_hks_StructUtil_findProto_InternString(void* object);
void hkbInternal_hks_CodeGenerator_signalError_InternString_hkbScriptInternal(void* self, const char* name, void* arg);

struct CodeGenerator
{
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    char unk2c[0x92ec];
    void* unk9318;
};

void hkbInternal_hks_CodeGenerator_onMkStructStart(CodeGenerator* self, void* structName)
{
    if (self->unk28 == 0)
        return;

    void* result = hkbInternal_hks_StructUtil_findProto_InternString(self->unk10);
    if (result == 0)
        hkbInternal_hks_CodeGenerator_signalError_InternString_hkbScriptInternal(self, str_Attempt_to_reference_an_undefined_struct, structName);

    self->unk9318 = result;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onMkStructStart

// @f4 0x141a261f0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator_struct.cpp:219
namespace ns_hkbInternal_hks_CodeGenerator_onMkStructEnd {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::CodeGenerator), 37664 bytes
class CodeGenerator {
public:
    virtual void onMkStructEnd();
};

}
}

// The base code generator ignores this callback.
// src: PC_PDB_2019 0x141a261f0
void hkbInternal::hks::CodeGenerator::onMkStructEnd()
{
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_onMkStructEnd

// @f4 0x141a26200  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:3346
namespace ns_hkbInternal_hks_CodeGenerator_FunctionGenerationState_resolveUpvalue {
namespace hkbInternal
{
    struct lua_State;

    enum HksObjectType
    {
        TANY = -2,
        TNONE = -1,
        TNIL = 0
    };

    namespace hks
    {
        class InternString;
        class StructProto;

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

            iterator getStartIterator();
            T& increment();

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
        typename HksDynamicVector<T, N, M>::iterator HksDynamicVector<T, N, M>::getStartIterator()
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

        template <typename T, int N, int M>
        class HksDynamicDestructVector : public HksDynamicVector<T, N, M>
        {
        };

        template <typename T, int N>
        class HksStaticVector
        {
        public:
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
                EXP_LOCAL = 6
            };

            class ExpDescription
            {
            public:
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
                UpvalueDescription(InternString* name, int index, int isLocal)
                    : m_name(name), m_index(index), m_isLocal(isLocal)
                {
                }

                InternString* m_name;
                int m_index;
                int m_isLocal;
            };

            class FunctionGenerationState
            {
            public:
                unsigned int resolveUpvalue(InternString* name, ExpDescription& exp);

                char m_header[0xe90];
                HksDynamicDestructVector<UpvalueDescription, 8, 2> m_upvalues;
            };
        };

        // src: PC_PDB_2019 0x141a26200
        unsigned int CodeGenerator::FunctionGenerationState::resolveUpvalue(InternString* name, ExpDescription& exp)
        {
            HksDynamicVector<UpvalueDescription, 8, 2>::iterator it = m_upvalues.getStartIterator();
            for (UpvalueDescription* up = it.get(); up; up = it.next())
            {
                if (up->m_isLocal == (exp.m_kind == EXP_LOCAL) && up->m_index == exp.m_data.m_s.m_info)
                    return it.m_index;
            }
            new (m_upvalues.m_end) UpvalueDescription(name, exp.m_data.m_s.m_info, exp.m_kind == EXP_LOCAL);
            m_upvalues.increment();
            return m_upvalues.m_size - 1;
        }
    }
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_FunctionGenerationState_resolveUpvalue

// @f4 0x141a26430  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:3307
namespace ns_hkbInternal_hks_CodeGenerator_FunctionGenerationState_findLocalVar {
namespace hkbInternal
{
struct lua_State;

namespace hks
{
class InternString;

struct Method
{
    struct LocalInfo
    {
        InternString* name;
        int start_pc;
        int end_pc;
    };
};

template <typename T, int N, int M>
struct HksDynamicVectorNode
{
    T buffer[N];
    T* begin;
    HksDynamicVectorNode<T, N, M>* next;
    HksDynamicVectorNode<T, N, M>* prev;
};

template <typename T, int N, int M>
struct HksDynamicVector
{
    lua_State* m_state;
    HksDynamicVectorNode<T, N, M> m_stackNode;
    HksDynamicVectorNode<T, N, M>* m_firstNode;
    HksDynamicVectorNode<T, N, M>* m_currentNode;
    T* m_bufferCurrentPlace;
    T* m_bufferNextPlace;
    uint32_t m_size;
    uint32_t m_storageSize;

    T& operator[](unsigned int index)
    {
        unsigned int nodeIndex = index >> 4;
        unsigned int offset = index & 0xf;
        if ((m_size >> 4) == nodeIndex)
        {
            return m_currentNode->begin[offset];
        }
        else
        {
            HksDynamicVectorNode<T, N, M>* node = m_firstNode;
            for (unsigned int i = 0; i < nodeIndex; ++i)
            {
                node = node->next;
            }
            return node->begin[offset];
        }
    }
};

struct Block64
{
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint64_t f30;
    uint64_t f38;
};

struct Block512
{
    Block64 b0;
    Block64 b1;
    Block64 b2;
    Block64 b3;
    Block64 b4;
    Block64 b5;
    Block64 b6;
    Block64 b7;
};

class CodeGenerator
{
public:
    class FunctionGenerationState
    {
    public:
        Block512 blk000;
        Block512 blk200;
        Block512 blk400;
        Block512 blk600;
        Block512 blk800;
        Block512 blka00;
        Block64 blkc00;
        Block64 blkc40;
        Block64 blkc80;
        uint64_t unkcc0;
        uint64_t unkcc8;
        uint64_t unkcd0;
        HksDynamicVector<Method::LocalInfo, 16, 2> m_localVarsDebugInfo;
        HksDynamicVector<unsigned short, 16, 2> m_localVars;
        unsigned int m_numActiveLocals;

        int findLocalVar(InternString* name);
    };
};

// src: PC_PDB_2019 0x141a26430
int CodeGenerator::FunctionGenerationState::findLocalVar(InternString* name)
{
    for (int i = static_cast<int>(m_numActiveLocals) - 1; i >= 0; --i)
    {
        unsigned short localIdx = m_localVars[static_cast<unsigned int>(i)];
        if (m_localVarsDebugInfo[localIdx].name == name)
        {
            return i;
        }
    }
    return -1;
}
}
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_FunctionGenerationState_findLocalVar

// @f4 0x141a26500  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:82
namespace ns_hkbInternal_hks_CodeGenerator_FunctionGenerationState_ctor {
namespace hkbInternal {

struct lua_State;

struct HksObject {
    uint8_t unk00[0x10];
};

typedef uint32_t hksInstruction;

namespace hks {

struct HashTable;
struct InternString;

struct Method {
    struct LocalInfo {
        uint8_t unk00[0x10];
    };
};

template <typename T, int StackSize, int Scale>
class HksDynamicVector {
public:
    struct Node {
        uint64_t m_bufferStorage[(sizeof(T) * StackSize + sizeof(uint64_t) - 1) / sizeof(uint64_t)];
        T* m_buffer;
        Node* m_nextNode;
        Node* m_prevNode;

        __forceinline Node()
            : m_buffer(reinterpret_cast<T*>(m_bufferStorage)), m_nextNode(0), m_prevNode(0) {}
    };

    lua_State* m_state;
    Node m_stackNode;
    Node* m_firstNode;
    Node* m_currentNode;
    T* m_bufferCurrentPlace;
    T* m_bufferNextPlace;
    unsigned int m_size;
    unsigned int m_storageSize;

    __forceinline HksDynamicVector(lua_State* s)
        : m_state(s),
          m_stackNode(),
          m_firstNode(0),
          m_currentNode(0),
          m_bufferCurrentPlace(0),
          m_bufferNextPlace(0),
          m_size(0),
          m_storageSize(0) {
        m_firstNode = &m_stackNode;
        m_currentNode = &m_stackNode;
        m_bufferNextPlace = m_firstNode->m_buffer;
        m_storageSize = StackSize;
    }
};

template <typename T, int StackSize, int Scale>
class HksDynamicDestructVector : public HksDynamicVector<T, StackSize, Scale> {
public:
    __forceinline HksDynamicDestructVector(lua_State* s)
        : HksDynamicVector<T, StackSize, Scale>(s) {}
};

class CodeGenerator {
public:
    struct BlockState {
        uint8_t unk00[0x10];
    };
    struct UpvalueDescription {
        uint8_t unk00[0x10];
    };
    struct ExpDescription {
        uint8_t unk00[0x70];
    };
    struct LoopState {
        uint8_t unk00[0x18];
    };

    class FunctionGenerationState {
    public:
        struct TypeInfo {
            uint8_t unk00[0x18];
        };
        struct ExpListEntry {
            uint8_t unk00[0x158];
        };

        lua_State* m_state;
        Method* m_method;
        HashTable* m_constantsHash;
        HksDynamicVector<HksObject, 32, 2> m_constants;
        HksDynamicDestructVector<BlockState, 16, 2> m_localBlocks;
        HksDynamicVector<hksInstruction, 256, 2> m_instructions;
        HksDynamicVector<unsigned int, 256, 2> m_debugLineNumbers;
        InternString* m_name;
        int m_listJpc;
        unsigned int m_firstFreeReg;
        unsigned int m_maxStackSize;
        HksDynamicVector<Method*, 8, 2> m_childMethods;
        HksDynamicDestructVector<Method::LocalInfo, 16, 2> m_localVarsDebugInfo;
        HksDynamicVector<unsigned short, 16, 2> m_localVars;
        unsigned int m_numActiveLocals;
        HksDynamicDestructVector<UpvalueDescription, 8, 2> m_upvalues;
        unsigned char m_flags;
        unsigned int m_lineDefined;
        unsigned int m_numParams;
        unsigned int m_lastLineDefined;
        unsigned int m_forIteratorsCount;
        int m_lastJumpTarget;
        HksDynamicVector<TypeInfo, 16, 2> m_localVarsTyping;
        HksDynamicDestructVector<ExpDescription, 4, 2> m_assignLHS;
        HksDynamicDestructVector<ExpDescription, 8, 2> m_expressionStack;
        HksDynamicDestructVector<LoopState, 4, 2> m_loopStack;
        unsigned int m_localsLHSCount;
        CodeGenerator* m_owner;
        HksDynamicDestructVector<ExpListEntry, 4, 2> m_expListStack;
        HksDynamicVector<TypeInfo, 4, 2> m_assignmentLHSTypes;

        FunctionGenerationState(lua_State* s, CodeGenerator* codeGen, InternString* name);
    };
};

// src: PC_PDB_2019 0x141a26500
CodeGenerator::FunctionGenerationState::FunctionGenerationState(
    lua_State* s, CodeGenerator* codeGen, InternString* name)
    : m_state(s),
      m_method(0),
      m_constantsHash(0),
      m_constants(m_state),
      m_localBlocks(m_state),
      m_instructions(m_state),
      m_debugLineNumbers(m_state),
      m_name(name),
      m_listJpc(-1),
      m_firstFreeReg(0),
      m_maxStackSize(2),
      m_childMethods(m_state),
      m_localVarsDebugInfo(m_state),
      m_localVars(m_state),
      m_numActiveLocals(0),
      m_upvalues(m_state),
      m_flags(0),
      m_lineDefined(0),
      m_numParams(0),
      m_lastLineDefined(0),
      m_forIteratorsCount(0),
      m_lastJumpTarget(-1),
      m_localVarsTyping(m_state),
      m_assignLHS(m_state),
      m_expressionStack(m_state),
      m_loopStack(m_state),
      m_owner(codeGen),
      m_expListStack(m_state),
      m_assignmentLHSTypes(m_state) {}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_CodeGenerator_FunctionGenerationState_ctor

// @f4 0x141a26bd0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:96
namespace ns_hkbInternal_hks_CodeGenerator_FunctionGenerationState_pushConstantsHash {
// src: PC_PDB_2019 0x141a26bd0
struct HashTable;
struct lua_State {
  char pad0[0x18]; char callStack[0x30];
  char* top; char* base; char* limit;
};
void hkbInternal_hks_CallStack_growApiStack(void* callStack, lua_State* L, int n);
void hkbInternal_hksi_lua_createtable(lua_State* L, int narr, int nrec);
HashTable* hkbInternal_hks_obj_topointer(char* obj);
struct FunctionGenerationState {
  lua_State* m_state;
  void* m_method;
  HashTable* m_constantsHash;
  void pushConstantsHash();
};
void hkbInternal_hks_CodeGenerator_FunctionGenerationState_pushConstantsHash(FunctionGenerationState* self)
{
  lua_State* L = self->m_state;
  if (L->top + 0x10 > L->limit)
    hkbInternal_hks_CallStack_growApiStack(&L->callStack, L, 1);
  hkbInternal_hksi_lua_createtable(self->m_state, 0, 16);
  L = self->m_state;
  char* p = L->top - 0x10;
  if (p < L->base)
    self->m_constantsHash = 0;
  else
    self->m_constantsHash = hkbInternal_hks_obj_topointer(p);
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_FunctionGenerationState_pushConstantsHash

// @f4 0x141a26c40  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:103
namespace ns_hkbInternal_hks_CodeGenerator_FunctionGenerationState_popConstantsHash {
namespace hkbInternal
{
    struct HksObject
    {
        uint32_t t;
        uint32_t unk04;
        void*    v;
    };

    struct ApiStack
    {
        HksObject* top;
        HksObject* base;
        HksObject* alloc_top;
        HksObject* bottom;
    };

    struct lua_State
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
        ApiStack m_apistack;
    };

    namespace hks
    {
        struct Method;
        struct HashTable;

        class CodeGenerator
        {
        public:
            class FunctionGenerationState
            {
            public:
                void popConstantsHash();

                lua_State* m_state;
                Method*    m_method;
                HashTable* m_constantsHash;
            };
        };

        // The constants hash table sits on the top of the API stack; drop it.
        // src: PC_PDB_2019 0x141a26c40
        void CodeGenerator::FunctionGenerationState::popConstantsHash()
        {
            --m_state->m_apistack.top;
        }
    }
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_FunctionGenerationState_popConstantsHash

// @f4 0x141a26c50  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:3091
namespace ns_hkbInternal_hks_CodeGenerator_getExpStack {
extern uint64_t hkbInternal_hks_CodeGenerator_getTopFun(void);

int64_t hkbInternal_hks_CodeGenerator_getExpStack(void)
{
  int64_t topFun;

  topFun = hkbInternal_hks_CodeGenerator_getTopFun();
  return topFun + 0x1340;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_getExpStack

// @f4 0x141a26c70  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:3101
namespace ns_hkbInternal_hks_CodeGenerator_getTopFun {
struct CodeGenerator;

struct CodeGenerator
{
    uint8_t pad0[0x7dd0];
    void* m7dd0; // +0x7dd0
    void* getTopFun();
};


void*CodeGenerator::getTopFun()
{
    return m7dd0;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_getTopFun

// @f4 0x141a26c80  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:3111
namespace ns_hkbInternal_hks_CodeGenerator_getTopBlock {
struct CodeGenerator;
struct FunctionGenerationState;

struct CodeGenerator
{
    uint8_t pad0[0x7dd0];
    FunctionGenerationState* m7dd0; // +0x7dd0
    void* getTopBlock();
};

struct FunctionGenerationState
{
    uint8_t pad0[0x390];
    void* m390; // +0x390
};


void* CodeGenerator::getTopBlock()
{
    return m7dd0->m390;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_getTopBlock

// @f4 0x141a26ca0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:3106
namespace ns_hkbInternal_hks_CodeGenerator_getTopFunInst {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        struct Method;
        struct HashTable;

        template<class T, int N, int P>
        class HksDynamicVector
        {
        public:
            struct Chunk
            {
                T      m_data[N];
                T*     m_items;
                Chunk* m_next;
            };

            // Chunks hold N items; the last chunk is reached directly.
            T& operator[](unsigned index) const
            {
                unsigned chunkIndex = index / N;
                unsigned itemIndex = index % N;
                if ((m_lastIndex / N) == chunkIndex)
                {
                    return m_tail->m_items[itemIndex];
                }
                Chunk* chunk = m_head;
                for (unsigned i = 0; i < chunkIndex; ++i)
                {
                    chunk = chunk->m_next;
                }
                return chunk->m_items[itemIndex];
            }

            Chunk    m_firstChunk;
            uint64_t unk410;
            uint64_t unk418;
            Chunk*   m_head;
            Chunk*   m_tail;
            uint64_t unk430;
            uint64_t unk438;
            unsigned m_lastIndex;
        };

        class CodeGenerator
        {
        public:
            class FunctionGenerationState
            {
            public:
                lua_State* m_state;
                Method*    m_method;
                HashTable* m_constantsHash;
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
                uint64_t unk2A0;
                uint64_t unk2A8;
                uint64_t unk2B0;
                uint64_t unk2B8;
                uint64_t unk2C0;
                uint64_t unk2C8;
                uint64_t unk2D0;
                uint64_t unk2D8;
                uint64_t unk2E0;
                uint64_t unk2E8;
                uint64_t unk2F0;
                uint64_t unk2F8;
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
                uint64_t unk3A0;
                HksDynamicVector<unsigned int, 256, 2> m_instructions;
            };

        protected:
            FunctionGenerationState& getTopFun() const;
            unsigned int& getTopFunInst(unsigned int index) const;
        };

        // src: PC_PDB_2019 0x141a26ca0
        unsigned int& CodeGenerator::getTopFunInst(unsigned int index) const
        {
            return getTopFun().m_instructions[index];
        }
    }
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_getTopFunInst

// @f4 0x141a26d20  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:3096
namespace ns_hkbInternal_hks_CodeGenerator_getTopExp {
struct Object;

struct Object
{
    uint8_t pad0[0x3b0];
    void* m3b0; // +0x3b0
};

Object* hkbInternal_hks_CodeGenerator_getExpStack();

void* hkbInternal_hks_CodeGenerator_getTopExp()
{
    return hkbInternal_hks_CodeGenerator_getExpStack()->m3b0;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_getTopExp

// @f4 0x141a26d40  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:3117
namespace ns_hkbInternal_hks_CodeGenerator_enterBlock {
struct Target;

struct Owner;

struct BlockState {
    uint32_t m_breakList;
    uint32_t m_hasUpvals;
    uint32_t m_isBreakable;
    uint16_t m_numActVars;
};
Target* hkbInternal_hks_CodeGenerator_getTopFun(Target*);
BlockState* hkbInternal_hks_HksDynamicVector_increment_BlockState(void* array);

void hkbInternal_hks_CodeGenerator_enterBlock(void* owner, int isBreakable)
{
    BlockState* entry = hkbInternal_hks_HksDynamicVector_increment_BlockState((uint8_t*)hkbInternal_hks_CodeGenerator_getTopFun((Target*)owner) + 0x260);
    if (entry)
    {
        uint16_t field = *(uint16_t*)((uint8_t*)hkbInternal_hks_CodeGenerator_getTopFun((Target*)owner) + 0xe88);
        entry->m_breakList = 0xffffffff;
        entry->m_hasUpvals = 0;
        entry->m_numActVars = field;
        entry->m_isBreakable = isBreakable;
    }
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_enterBlock

// @f4 0x141a26db0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:3282
namespace ns_hkbInternal_hks_CodeGenerator_removeBlockVars {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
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

            unsigned int size() const { return m_size; }

            lua_State* m_state;
            Node m_firstNode;
            Node* m_head;
            Node* m_current;
            T* m_top;
            T* m_end;
            unsigned int m_size;
            unsigned int m_capacity;
        };

        struct Method
        {
            struct LocalInfo
            {
                void* m_name;
                int m_startpc;
                int m_endpc;
            };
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
            class FunctionGenerationState
            {
            public:
                char m_header[0x3a8];
                HksDynamicVector<unsigned int, 256, 2> m_code;
                char m_pad7f0[0xcd8 - 0x7f0];
                HksDynamicVector<Method::LocalInfo, 16, 2> m_localInfos;
                HksDynamicVector<unsigned short, 16, 2> m_activeLocals;
                unsigned int m_numActiveLocals;
            };

        protected:
            FunctionGenerationState& getTopFun() const;
            void removeBlockVars(unsigned int topRegister);
        };

        // src: PC_PDB_2019 0x141a26db0
        void CodeGenerator::removeBlockVars(unsigned int topRegister)
        {
            for (int i = getTopFun().m_numActiveLocals - topRegister - 1; i >= 0; --i)
            {
                const int pc = getTopFun().m_code.size();
                getTopFun().m_localInfos[getTopFun().m_activeLocals[topRegister + i]].m_endpc = pc;
            }
            getTopFun().m_numActiveLocals = topRegister;
        }
    }
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_removeBlockVars

// @f4 0x141a26ee0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:3124
namespace ns_hkbInternal_hks_CodeGenerator_leaveBlock {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x260];
    unsigned char m260; // +0x260
    uint8_t pad261[0x12f];
    Object2* m390; // +0x390
    uint8_t pad398[0x8ac];
    int mc44; // +0xc44
    uint8_t padc48[0x240];
    int me88; // +0xe88
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
    uint8_t pad8[0x4];
    unsigned short mc; // +0xc
};

Object* hkbInternal_hks_CodeGenerator_getTopFun(void*);
void* hkbInternal_hks_CodeGenerator_removeBlockVars(void*, int);
void* hkbInternal_hks_CodeGenerator_appendCodeABC(void*, int, int, int, int);
void hkbInternal_hks_CodeGenerator_patchJumpsToHere(void*, int);
void* hkbInternal_hks_HksDynamicVector_decrement_BlockState(void*);

struct CodeGenerator
{
    void leaveBlock();
};

// src: PC_PDB_2019 0x141a26ee0
void CodeGenerator::leaveBlock()
{
    Object* result = hkbInternal_hks_CodeGenerator_getTopFun(this);
    Object2* value2 = result->m390;
    hkbInternal_hks_HksDynamicVector_decrement_BlockState(&result->m260);
    hkbInternal_hks_CodeGenerator_removeBlockVars(this, value2->mc);
    if (value2->m4 != 0)
    {
        hkbInternal_hks_CodeGenerator_appendCodeABC(this, 0 + 0x41, value2->mc, 0, 0);
    }
    Object* result5 = hkbInternal_hks_CodeGenerator_getTopFun(this);
    Object* result6 = hkbInternal_hks_CodeGenerator_getTopFun(this);
    result6->mc44 = result5->me88;
    hkbInternal_hks_CodeGenerator_patchJumpsToHere(this, value2->m0);
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_leaveBlock

// @f4 0x141a26f80  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:3199
namespace ns_hkbInternal_hks_CodeGenerator_appendCodeABC {
// src: PC_PDB_2019 0x141a26f80
class CompilerStateInterface {
public:
  virtual unsigned int VSlot0();
  virtual unsigned int VSlot1();
  virtual unsigned int VSlot2();
  virtual unsigned int VSlot3();
  virtual unsigned int VSlot4();
  virtual unsigned int GetLine();
};
    struct CodeGenerator { char pad[0x20]; CompilerStateInterface* m_stateInterface;
    unsigned int appendCodeABC(unsigned int op, unsigned int a, unsigned int b, unsigned int c);
};
unsigned int hkbInternal_hks_CodeGenerator_appendCode(CodeGenerator* cg, unsigned int instr, unsigned int line);
unsigned int CodeGenerator::appendCodeABC(unsigned int op, unsigned int a, unsigned int b, unsigned int c)
{
  unsigned int instr = (unsigned int)((((unsigned long long)c << 8) & 0x1ff00u) | (((unsigned long long)op << 25) & 0xfe000000u) | (((unsigned long long)b << 17) & 0x3fe0000u) | (a & 0xffu));
  return hkbInternal_hks_CodeGenerator_appendCode(this, instr, m_stateInterface->GetLine());
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_appendCodeABC

// @f4 0x141a27000  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:3184
namespace ns_hkbInternal_hks_CodeGenerator_appendCodeABx {
// src: PC_PDB_2019 0x141a27000
namespace hkbInternal {
namespace hks {

enum Opcode { OP_UNUSED };

class CompilerStateInterface {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual unsigned int getLineNumber();
};

class CodeGenerator {
public:
    void* m_acceptor;
    void* m_operators;
    void* m_state;
    CodeGenerator* m_next;
    CompilerStateInterface* m_stateInterface;

protected:
    unsigned int appendCode(unsigned int instruction, unsigned int line);
    unsigned int appendCodeABx(Opcode op, int a, unsigned int bc);
};

unsigned int CodeGenerator::appendCodeABx(Opcode op, int a, unsigned int bc)
{
    return appendCode((unsigned int)(((unsigned long long)(unsigned int)op << 25) & 0xfe000000) | (a & 0xff) | (bc << 8), m_stateInterface->getLineNumber());
}

}
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_appendCodeABx

// @f4 0x141a27070  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:3192
namespace ns_hkbInternal_hks_CodeGenerator_appendCodeLiteral {
struct CompilerStateInterface {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual int unk28();
};

struct CodeGenerator {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    CompilerStateInterface* inner;
    void appendCodeLiteral(unsigned int index);
};

void hkbInternal_hks_CodeGenerator_appendCode(CodeGenerator* self, int index, int value);

void CodeGenerator::appendCodeLiteral(unsigned int val)
{
    int value = inner->unk28();
    hkbInternal_hks_CodeGenerator_appendCode(this, val, value);
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_appendCodeLiteral

// @f4 0x141a270b0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:3178
namespace ns_hkbInternal_hks_CodeGenerator_appendCodeAsBx {
// v04: appendCodeAsBx.  The middle field is formed as (c + 0xffff) << 8,
// which is (c - 1) << 8 modulo 2^32.
// src: PDB 1.10.155 0x141a270b0

namespace hkbInternal {
namespace hks {

class CodeStream
{
public:
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void Reserved4();
    virtual unsigned int GetPosition();
};

class CodeGenerator
{
protected:
    void* m_state;            // 0x00
    void* m_allocator;        // 0x08
    void* m_proto;            // 0x10
    void* m_function;         // 0x18
    CodeStream* m_codeStream; // 0x20

    unsigned int appendCode(unsigned int code, unsigned int position);

protected:
    unsigned int appendCodeAsBx(unsigned int a, int b, int c);
};

unsigned int CodeGenerator::appendCodeAsBx(unsigned int op, int a, int sBx)
{
    return appendCode((static_cast<unsigned long long>(op) << 25) & 0xfe000000
                          | (sBx + 0xffff) << 8 | (unsigned char)a,
                      m_codeStream->GetPosition());
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_CodeGenerator_appendCodeAsBx

// @f4 0x141a27120  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:3205
namespace ns_hkbInternal_hks_CodeGenerator_appendCodeNIL {
namespace hkbInternal
{
    struct lua_State;

    struct hksInstruction
    {
        unsigned int code;
    };

    namespace hks
    {
        enum Opcode
        {
            OP_LOADNIL = 26
        };

        unsigned int SET_INSN_ARGB(unsigned int insn, unsigned int b);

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

            T& operator[](unsigned int index) const;

            unsigned int size() const { return m_size; }

            lua_State* m_state;
            Node m_firstNode;
            Node* m_head;
            Node* m_current;
            T* m_top;
            T* m_end;
            unsigned int m_size;
            unsigned int m_capacity;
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
            class FunctionGenerationState
            {
            public:
                char m_header[0x3a8];
                HksDynamicVector<hksInstruction, 256, 2> m_instructions;
                char m_pad7f0[0xf6c - 0x7f0];
                int m_lastJumpTarget;
            };

        protected:
            FunctionGenerationState& getTopFun() const;
            unsigned int appendCodeABC(Opcode op, int a, int b, int c);
            void appendCodeNIL(unsigned int firstReg, unsigned int count);
        };

        // src: PC_PDB_2019 0x141a27120
        void CodeGenerator::appendCodeNIL(unsigned int firstReg, unsigned int count)
        {
            FunctionGenerationState& fs = getTopFun();
            const int pc = fs.m_instructions.size();
            if (pc > fs.m_lastJumpTarget && pc != 0)
            {
                hksInstruction& previous = fs.m_instructions[pc - 1];
                const unsigned int insn = previous.code;
                if ((unsigned char)((insn >> 25) & 0x7f) == OP_LOADNIL)
                {
                    const unsigned int pfrom = reinterpret_cast<const unsigned short&>(previous.code) & 0xff;
                    const unsigned int pto = (unsigned char)(insn >> 17);
                    if (pfrom <= firstReg && firstReg <= pto + 1)
                    {
                        if (firstReg + count - 1 > pto)
                            previous.code = SET_INSN_ARGB(insn, firstReg + count - 1);
                        return;
                    }
                }
            }
            appendCodeABC(OP_LOADNIL, firstReg, firstReg + count - 1, 0);
        }
    }
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_appendCodeNIL

// @f4 0x141a271f0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:3171
void hkbInternal_hks_CodeGenerator_appendCodeABC(void* arg0, int arg1, int arg2, int arg3, int arg4);

void hkbInternal_hks_CodeGenerator_appendReturn(void* self, int firstRegister, int numReturns)
{
    hkbInternal_hks_CodeGenerator_appendCodeABC(self, ::hkbInternal::hks::HKS_OPCODE_RETURN, firstRegister, numReturns + 1, 0);
}

// @f4 0x141a27220  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:3158
namespace ns_hkbInternal_hks_CodeGenerator_appendCode {
// hkbInternal::hks::CodeGenerator::appendCode
// src: PDB 1.10.155

namespace hkbInternal {

struct hksInstruction
{
    int type;
};

namespace hks {

template <class T, int Capacity, int Kind>
struct HksDynamicVector
{
    T* data;
    int size;
    int capacity;
    int kind;
    int growBy;
    int reserved1;
    int reserved2;
    int reserved3;
    int reserved4[5];
    T values[Capacity];
    T* current;
    int count;
    int pad;

    T& increment();
};

class CodeGenerator
{
public:
    class FunctionGenerationState
    {
    public:
        unsigned char prefix[0x3a8];
        HksDynamicVector<hkbInternal::hksInstruction, 256, 2> instructions;
        HksDynamicVector<unsigned int, 256, 2> operands;
    };

    int appendCode(unsigned int type, unsigned int operand);

protected:
    void dischargeCurrentJumps();
    FunctionGenerationState& getTopFun() const;
};

int CodeGenerator::appendCode(unsigned int inst, unsigned int lineNumber)
{
    dischargeCurrentJumps();
    int index = getTopFun().instructions.count;
    getTopFun().instructions.current->type = inst;
    getTopFun().instructions.increment();
    HksDynamicVector<unsigned int, 256, 2>& operands = getTopFun().operands;
    *operands.current = lineNumber;
    operands.increment();
    return index;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_CodeGenerator_appendCode

// @f4 0x141a272b0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:3083
namespace ns_hkbInternal_hks_CodeGenerator_checkCondition {
void hkbInternal_hks_CodeGenerator_signalError_hkbScriptInternal(void* self, void* arg);

void hkbInternal_hks_CodeGenerator_checkCondition(void* self, int test, void* message)
{
    if (test == 0)
        hkbInternal_hks_CodeGenerator_signalError_hkbScriptInternal(self, message);
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_checkCondition

// @f4 0x141a272d0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator_struct.cpp:238
namespace ns_hkbInternal_hks_CodeGenerator_resolveStructRead {
namespace hkbInternal
{
    struct lua_State;

    enum HksObjectType
    {
        TANY = -2,
        TNONE = -1,
        TNIL = 0,
        TSTRING = 4,
        TSTRUCT = 12
    };

    namespace hks
    {
        class InternString;

        enum Metamethod
        {
            HKS_METAMETHOD_INDEX = 1
        };

        class StructSlot
        {
        public:
            HksObjectType getType() const { const int type = m_type; return type == 0 ? TNONE : (HksObjectType)type; }

            InternString* m_name;
            unsigned short m_structId;
            unsigned char m_type;
            unsigned char m_position;
            int m_index;
            int m_slot10;
        };

        class StructProto
        {
        public:
            const StructSlot* findSlot(InternString* name) const;
            const StructSlot* findSlot(lua_State* state, Metamethod method) const;

            unsigned __int64 m_slotsSize;
            int m_hasMeta;
            int m_hasBacking;
            int m_isForward;
            unsigned short m_protoIndex;
            InternString* m_name;
            StructSlot m_slots[1];
        };

        namespace StructUtil
        {
            const StructProto* findProto(lua_State* state, unsigned int index);
        }

        template <typename T, int N>
        class HksStaticVector
        {
        public:
            unsigned int size() const { return (unsigned int)(m_top - m_data) + 1; }
            int canPush() const;
            int isFull() const { return m_top >= m_data && (unsigned int)(m_top - m_data) >= N - 1; }

            void push(const T& value)
            {
                ++m_top;
                *m_top = value;
            }

            void pop(unsigned __int64 count)
            {
                while (count--)
                    --m_top;
            }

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
            enum StructChainResult
            {
                SCR_FOUND = 0,
                SCR_UNKNOWN = 1,
                SCR_NOT_FOUND = 2
            };

            class StructResolutionChain
            {
            public:
                struct Entry
                {
                    Entry(const StructProto* proto, const StructSlot* slot, int isSlot) : m_proto(proto), m_slot(slot), m_isSlot(isSlot) {}

                    const StructProto* m_proto;
                    const StructSlot* m_slot;
                    int m_isSlot;
                };

                int m_isConsistentTypes;
                HksObjectType m_resultType;
                const StructProto* m_resultProto;
                HksStaticVector<Entry, 15> m_chain;
            };

        protected:
            StructChainResult resolveStructRead(const StructProto* proto, InternString* slotName, StructResolutionChain& chain, int strictCheck);
            lua_State* m_state;
        };

        // src: PC_PDB_2019 0x141a272d0
        CodeGenerator::StructChainResult CodeGenerator::resolveStructRead(const StructProto* proto, InternString* slotName, StructResolutionChain& chain, int strictCheck)
        {
            StructChainResult result = SCR_NOT_FOUND;
            const StructSlot* slot = 0;
            for (unsigned __int64 i = 0; i < proto->m_slotsSize; ++i)
            {
                if (proto->m_slots[i].m_name == slotName)
                {
                    slot = &proto->m_slots[i];
                    break;
                }
            }
            if (slot)
            {
                if (chain.m_chain.isFull())
                {
                    chain.m_resultType = TNONE;
                    return SCR_UNKNOWN;
                }
                chain.m_chain.push(StructResolutionChain::Entry(proto, slot, 0));
                const HksObjectType type = slot->getType();
                const StructProto* typeProto = 0;
                if (type == TSTRUCT)
                    typeProto = StructUtil::findProto(m_state, slot->m_structId);
                if (chain.m_resultType != TNONE)
                {
                    chain.m_isConsistentTypes = chain.m_isConsistentTypes && chain.m_resultType == type;
                    chain.m_isConsistentTypes = chain.m_isConsistentTypes && chain.m_resultProto == typeProto;
                }
                chain.m_resultProto = typeProto;
                chain.m_resultType = type;
                result = SCR_FOUND;
            }
            else
            {
                if (proto->m_hasBacking)
                {
                    chain.m_resultType = TNONE;
                    return SCR_UNKNOWN;
                }
                if (!proto->m_hasMeta)
                {
                    chain.m_resultType = TNONE;
                    return result;
                }
                chain.m_chain.push(StructResolutionChain::Entry(proto, 0, 0));
            }
            if (proto->m_hasMeta)
            {
                const StructSlot* metaSlot = &proto->m_slots[1];
                const unsigned __int64 savedSize = chain.m_chain.size();
                const int savedConsistent = chain.m_isConsistentTypes;
                const HksObjectType savedType = chain.m_resultType;
                const StructProto* savedProto = chain.m_resultProto;
                if (chain.m_chain.isFull())
                {
                    chain.m_resultType = TNONE;
                    return SCR_UNKNOWN;
                }
                chain.m_chain.push(StructResolutionChain::Entry(proto, metaSlot, 1));
                if (metaSlot->m_type != TSTRUCT)
                {
                    chain.m_resultType = TNONE;
                    return SCR_UNKNOWN;
                }
                lua_State* state = m_state;
                const StructProto* metaProto = StructUtil::findProto(state, metaSlot->m_structId);
                const StructSlot* indexSlot = metaProto->findSlot(state, HKS_METAMETHOD_INDEX);
                if (indexSlot)
                {
                    if (!chain.m_chain.canPush())
                    {
                        chain.m_resultType = TNONE;
                        return SCR_UNKNOWN;
                    }
                    chain.m_chain.push(StructResolutionChain::Entry(metaProto, indexSlot, 1));
                    if (indexSlot->m_type != TSTRUCT)
                    {
                        chain.m_resultType = TNONE;
                        return SCR_UNKNOWN;
                    }
                    const StructChainResult sub = resolveStructRead(StructUtil::findProto(m_state, indexSlot->m_structId), slotName, chain, strictCheck);
                    if (sub == SCR_FOUND)
                        return SCR_FOUND;
                    if (sub == SCR_UNKNOWN)
                        return SCR_UNKNOWN;
                    if (sub == SCR_NOT_FOUND)
                    {
                        chain.m_chain.pop(chain.m_chain.size() - savedSize);
                        chain.m_isConsistentTypes = savedConsistent;
                        chain.m_resultProto = savedProto;
                        chain.m_resultType = savedType;
                        return result;
                    }
                }
                else
                {
                    if (metaProto->m_hasBacking)
                    {
                        chain.m_resultType = TNONE;
                        return SCR_UNKNOWN;
                    }
                    chain.m_chain.pop(chain.m_chain.size() - savedSize);
                    chain.m_isConsistentTypes = savedConsistent;
                    chain.m_resultProto = savedProto;
                    chain.m_resultType = savedType;
                    return result;
                }
            }
            return result;
        }
    }
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_resolveStructRead

// @f4 0x141a276c0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator_struct.cpp:554
namespace ns_hkbInternal_hks_CodeGenerator_checkSlotAssign {
// Stand-ins for the Havok types this function touches, laid out at the offsets from the build's type records.
namespace hkbInternal {

namespace hks { class InternString; }

enum HksObjectType : int {
    HKS_NONE = 0,
    HKS_NUMBER = 1,
    HKS_TABLE = 12,
    HKS_INVALID = -1
};

struct HksObject {
    uint64_t m_typeBits;
    uint64_t m_value;
};

class StructProto {
public:
    unsigned char m_opaque[0x18];
    hks::InternString* m_name;
};

namespace hks {

class InternString {
public:
    unsigned char m_opaque[56];
};

template <class T, int N, int M>
class HksDynamicVector {
public:
    T& operator[](unsigned int index) const;
};

class CodeGenerator {
public:
    enum StructAssignmentType {
        ASSIGN_OK = 0,
        ASSIGN_POSSIBLE = 1,
        ASSIGN_BAD = 2
    };

    enum ExpressionKind {
        EXPR_INVALID = 0,
        EXPR_ANY = 1,
        EXPR_NUMBER = 2,
        EXPR_STRING = 3,
        EXPR_TABLE = 4,
        EXPR_ARRAY = 5
    };

    class ExpDescription {
    public:
        ExpressionKind m_kind;                  // +0x00
        unsigned char m_pad0[4];
        struct {
            uint32_t m_index;                   // +0x08
            unsigned char m_pad[44];
        } m_data;
        unsigned char m_pad1[0x28];
        HksObjectType m_inferredType;           // +0x60
        unsigned char m_pad2[4];
        const StructProto* m_inferredProto;     // +0x68
    };

    class StructResolutionChain {
    public:
        int m_isConsistentTypes;                // +0x00
        HksObjectType m_resultType;             // +0x04
        const StructProto* m_resultProto;       // +0x08
        unsigned char m_pad[376];
    };

    class FunctionGenerationState {
    public:
        unsigned char m_opaque[0x18];
        HksDynamicVector<HksObject, 32, 2> m_objects;
    };

protected:
    FunctionGenerationState& getTopFun() const;
    void signalError(const char* message, InternString* slotName, HksObjectType type);
    void signalError(const char* message, InternString* found, InternString* slotName, InternString* expected);

    StructAssignmentType checkSlotAssign(InternString* slotName, const ExpDescription& val, StructResolutionChain& chain);
};

extern const char str_Attempt_to_assign_a_value_of_invalid_typ[];
extern const char str_Attempt_to_assign_an_instance_of_s_to_sl[];

// src: PC_PDB_2019 0x141a276c0
CodeGenerator::StructAssignmentType CodeGenerator::checkSlotAssign(
    InternString* slotName, const ExpDescription& val, StructResolutionChain& chain)
{
    if (!chain.m_isConsistentTypes)
        return ASSIGN_BAD;

    const StructProto* proto = nullptr;
    HksObjectType type = HKS_NONE;

    switch (val.m_kind) {
    case EXPR_ANY:
        return ASSIGN_OK;
    case EXPR_NUMBER:
    case EXPR_STRING:
        type = HKS_NUMBER;
        break;
    case EXPR_TABLE: {
        const HksObject obj = getTopFun().m_objects[val.m_data.m_index];
        type = static_cast<HksObjectType>(obj.m_typeBits & 0xf);
        if (type == HKS_TABLE)
            proto = *reinterpret_cast<const StructProto* const*>(reinterpret_cast<const unsigned char*>(obj.m_value) + 0x18);
        break;
    }
    case EXPR_ARRAY:
        type = static_cast<HksObjectType>(3);
        break;
    default:
        type = val.m_inferredType;
        proto = val.m_inferredProto;
        break;
    }

    if (type == HKS_NONE)
        return ASSIGN_OK;

    if (chain.m_resultType == HKS_INVALID)
        return ASSIGN_POSSIBLE;

    if (type == HKS_INVALID)
        return static_cast<StructAssignmentType>(type + 3);

    if (chain.m_resultType != type)
        signalError(str_Attempt_to_assign_a_value_of_invalid_typ, slotName, chain.m_resultType);

    if (proto == chain.m_resultProto)
        return ASSIGN_POSSIBLE;

    InternString* foundName = proto->m_name;
    InternString* expectedName = chain.m_resultProto->m_name;
    signalError(str_Attempt_to_assign_an_instance_of_s_to_sl, foundName, slotName, expectedName);
    return ASSIGN_POSSIBLE;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_CodeGenerator_checkSlotAssign

// @f4 0x141a277d0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator_struct.cpp:724
extern void hkbInternal_hks_CodeGenerator_signalError_InternString_hkbScriptInternal(uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_CodeGenerator_checkConstructorListAssign(int64_t self,int64_t proto)
{
  if (((*(int *)(self + 0x28) == 0) || (proto == 0)) || (*(int *)(proto + 0xc) != 0)) {
    return;
  }
  hkbInternal_hks_CodeGenerator_signalError_InternString_hkbScriptInternal((uint64_t)(self), (uint64_t)("Attempt to assign to number indexes on instances of structure \'%s\' is not allowed."), (uint64_t)(*(uint64_t *)(proto + 0x18)));
  return;
}

// @f4 0x141a27800  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator_struct.cpp:630
namespace ns_hkbInternal_hks_CodeGenerator_checkStructSlotConstruct {
namespace hkbInternal {
struct lua_State;
namespace hks { class InternString; }
struct HksObject {
    size_t type;
    hks::InternString* string;
};
struct HksCompilerSettings { int m_emitStructCode; };
namespace hks {
class CompilerStateInterface;
enum HksValueType { Unknown = -1, Nil, String = 4, Struct = 12 };
class StructSlot {
public:
    InternString* m_name;
    unsigned short m_protoIndex;
    unsigned char m_type;
    int valueType() const {
        int type = m_type;
        if (type == Nil)
            type = Unknown;
        return type;
    }
};
class StructProto {
public:
    size_t m_slotsSize;
    int m_hasMeta, m_hasBacking, m_isForward;
    unsigned short m_protoIndex;
    InternString* m_name;
    const StructSlot* findSlot(InternString*) const;
};
namespace StructUtil { const StructProto* findProto(lua_State*, unsigned); }
template<class T, int N, int G> class HksDynamicVector {
public:
    T& operator[](unsigned) const;
};
class CompilerParseAcceptor { public: virtual ~CompilerParseAcceptor(); };
class BinOperatorEnum {};
class UnOperatorEnum {};
class CodeGenerator : public CompilerParseAcceptor, BinOperatorEnum, UnOperatorEnum {
    lua_State* m_state;
    CodeGenerator* m_next;
    CompilerStateInterface* m_stateInterface;
    HksCompilerSettings m_settings;
protected:
    enum StructAssignmentType { UnresolvedAssignment = 3, DynamicAssignment = 4 };
    enum ExpressionKind { NilLiteral = 1, TrueLiteral, FalseLiteral, Constant, NumberLiteral, Call = 12, VarArg };
    class ExpDescription {
    public:
        ExpressionKind m_kind;
        union { unsigned info; __int64 storage[6]; } m_data;
        char m_exitsAndChain[40];
        int m_inferredType;
    };
    class FunctionGenerationState {
    public:
        void *m_state, *m_method, *m_constantsHash;
        HksDynamicVector<HksObject,32,2> m_constants;
    };
    class StructResolutionChain {
    public:
        struct Entry { const StructProto* m_proto; const StructSlot* m_slot; int m_isAbortOnNil; };
        int m_isConsistentTypes, m_resultType;
        const StructProto* m_resultProto;
        Entry m_storage[15];
        Entry* m_data;
        Entry* m_currentPosition;
        void append(const StructProto* proto, const StructSlot* slot) {
            Entry entry = {proto, slot, 1};
            *++m_currentPosition = entry;
        }
    };
    FunctionGenerationState& getTopFun() const;
    void signalError(const char*);
    void signalError(const char*, InternString*);
    void signalError(const char*, InternString*, InternString*);
    StructAssignmentType checkSlotAssign(InternString*, const ExpDescription&, StructResolutionChain&);
    StructAssignmentType checkStructSlotConstruct(const StructProto*, const ExpDescription&, const ExpDescription&, StructResolutionChain&);
};
extern const char str_Attempt_to_assign_slot_s_on_instances_of[], str_Attempt_to_assign_to_non_string_indexes[], str_Attempt_to_assign_to_number_indexes_on_i[];

// src: PC_PDB_2019 0x141a27800
CodeGenerator::StructAssignmentType CodeGenerator::checkStructSlotConstruct(
    const StructProto* proto, const ExpDescription& indexExp, const ExpDescription& valExp, StructResolutionChain& chain) {
    if (!m_settings.m_emitStructCode || !proto)
        return DynamicAssignment;
    switch (indexExp.m_kind) {
    case NilLiteral:
        signalError("Table index is nil.");
        break;
    case Constant: {
        HksObject key = getTopFun().m_constants[indexExp.m_data.info];
        if ((key.type & 15) == String) {
            const StructSlot* slot = proto->findSlot(key.string);
            if (slot) {
                chain.m_isConsistentTypes = 1;
                chain.m_resultType = slot->valueType();
                if (chain.m_resultType == Struct)
                    chain.m_resultProto = StructUtil::findProto(m_state, slot->m_protoIndex);
                chain.append(proto, slot);
                return checkSlotAssign(key.string, valExp, chain);
            }
            if (proto->m_hasBacking)
                return DynamicAssignment;
            signalError(str_Attempt_to_assign_slot_s_on_instances_of, key.string, proto->m_name);
            break;
        } else {
            if (proto->m_hasBacking)
                return DynamicAssignment;
            signalError(str_Attempt_to_assign_to_non_string_indexes, proto->m_name);
            break;
        }
    }
    case TrueLiteral:
    case FalseLiteral:
    case NumberLiteral:
        if (proto->m_hasBacking)
            return DynamicAssignment;
        signalError(str_Attempt_to_assign_to_number_indexes_on_i, proto->m_name);
        break;
    case Call:
    case VarArg:
        if (indexExp.m_inferredType != String && indexExp.m_inferredType != Unknown) {
            if (proto->m_hasBacking)
                return DynamicAssignment;
            signalError(str_Attempt_to_assign_to_non_string_indexes, proto->m_name);
            break;
        }
        return UnresolvedAssignment;
    }
    return UnresolvedAssignment;
}
}
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_checkStructSlotConstruct

// @f4 0x141a27a00  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator_struct.cpp:502
namespace ns_hkbInternal_hks_CodeGenerator_checkConstructorSlotAssign {
// src: PC_PDB_2019 0x141a27a00
namespace hkbInternal {
namespace hks {
class InternString;
struct StructSlot { InternString* m_name; unsigned short pad[8]; };
struct StructProto {
  unsigned long long m_slotsSize;
  int m_hasMeta;
  int m_hasBacking;
  int m_isForward;
  unsigned short m_protoIndex;
  InternString* m_name;
  StructSlot m_slots[1];
};
class CodeGenerator {
public:
  char pad[0x28];
  int m_flag;
  void checkConstructorSlotAssign(const StructProto* proto, InternString* slotName);
protected:
  void signalError(const char* fmt, InternString* a, InternString* b);
};
extern const char str_Attempt_to_assign_slot_s_on_instances_of[];
void CodeGenerator::checkConstructorSlotAssign(const StructProto* proto, InternString* slotName)
{
  if (m_flag == 0 || !proto) return;
  const StructSlot* found = 0;
  for (unsigned long long i = 0; i < proto->m_slotsSize; i++) {
    if (proto->m_slots[i].m_name == slotName) { found = &proto->m_slots[i]; break; }
  }
  if (found) return;
  if (proto->m_hasBacking != 0) return;
  signalError(str_Attempt_to_assign_slot_s_on_instances_of, slotName, proto->m_name);
}
}
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_checkConstructorSlotAssign

// @f4 0x141a27a70  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator_struct.cpp:516
namespace ns_hkbInternal_hks_CodeGenerator_checkTypedAssign {
// src: PC_PDB_2019 0x141a27a70 (function name, parameter names and the local)
// src: PDB 1.10.155 (class, struct, union, member, enumeration and layout of the stand-in types; untouched
// ranges are gaps named by their offset)

// hkbInternal::hks::s_compilerTypeName (src: PDB 1.10.155), a const char*[16] the shared map does not name: entry i is the name of the type whose value is i - 2
extern const char* hkbInternal_hks_s_compilerTypeName[];

namespace hkbInternal
{
    // src: PDB 1.10.155 (enumeration, the enumerators)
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

    struct lua_State;

    namespace hks
    {
        struct HashTable;
        struct HksClosure;
        class InternString;
        struct StructInst;
        struct UserData;
        struct cclosure;
        class StructProto;

        // src: PDB 1.10.155 (members at their offsets, the size, 0x8)
        class GenericChunkHeader
        {
        public:
            unsigned __int64 m_flags;
        };

        // src: PDB 1.10.155 (base, members at their offsets, the size, 0x38)
        class InternString : public GenericChunkHeader
        {
        public:
            unsigned __int64 m_lengthbits;
            unsigned int m_hash;
            char m_data[30];
        };

        // src: PDB 1.10.155 (members at their offsets, the size, 0x38, gaps named by their offset)
        class StructProto
        {
        public:
            unsigned __int64 m_slotsSize;
            int m_hasMeta;
            int m_hasBacking;
            int m_isForward;
            unsigned short m_protoIndex;
            InternString* m_name;
            unsigned char unknown020[0x18];
        };

        // src: PDB 1.10.155 (class template, members at their offsets)
        template <typename StoreT, int StoreN>
        class HksStaticVector
        {
        public:
            StoreT m_storage[StoreN];
            StoreT* m_data;
            StoreT* m_top;
        };

    }

    namespace hks
    {
        // src: PDB 1.10.155 (base, the virtual destructor)
        class CompilerParseAcceptor
        {
        public:
            virtual ~CompilerParseAcceptor();
        };

        // src: PDB 1.10.155 (bases)
        struct BinOperatorEnum
        {
        };

        // src: PDB 1.10.155 (base)
        struct UnOperatorEnum
        {
        };

        // src: PDB 1.10.155 (bases, nested enumerations and class; further members of the class are not used here)
        class CodeGenerator : public CompilerParseAcceptor, public BinOperatorEnum, public UnOperatorEnum
        {
        public:
            // src: PDB 1.10.155 (enumeration, the enumerators)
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

            // src: PDB 1.10.155 (enumeration, the enumerators)
            enum IntrinsicType
            {
                HKS_NO_INTRINSIC = 0,
                HKS_INTRINSIC_INDEX = 1,
                HKS_INTRINSIC_INDEX_LITERAL = 2,
                HKS_INTRINSIC_NEWINDEX = 3,
                HKS_INTRINSIC_NEWINDEX_LITERAL = 4,
                HKS_INTRINSIC_SELF = 5,
                HKS_INTRINSIC_SELF_LITERAL = 6,
                HKS_INTRINSIC_SELF_PLACEHOLDER = 7
            };

            // src: PDB 1.10.155 (members at their offsets, the size, 0x70)
            class ExpDescription
            {
            public:
                ExpressionKind m_kind;
                // m_data, the union of the expression's fields (src: PDB 1.10.155): never read here, so a gap from the end of m_kind to m_trueExitsJumpList
                unsigned char unknown004[0x34];
                int m_trueExitsJumpList;
                int m_falseExitsJumpList;
                HksStaticVector<unsigned char, 16> m_structLookupChain;
                hkbInternal::HksObjectType m_inferredType;
                const hkbInternal::hks::StructProto* m_inferredProto;
            };

        protected:
            void signalError(const char* text);
            int checkTypedAssign(hkbInternal::HksObjectType varType, const hkbInternal::hks::StructProto* varProto,
                                 const ExpDescription& val);
        };
    }

    // src: PC_PDB_2019 0x141a05f50
    int hkss_stringPrint(char*, const unsigned __int64, const char*, ...);
}

// src: PC_PDB_2019 0x141a27a70
int hkbInternal::hks::CodeGenerator::checkTypedAssign(hkbInternal::HksObjectType varType,
                                                      const hkbInternal::hks::StructProto* varProto,
                                                      const ExpDescription& val)
{
    char buf[1024];

    if (varType == hkbInternal::TNIL)
        return 0;
    if (val.m_inferredType == hkbInternal::TNONE)
        return 1;
    if (val.m_inferredType == hkbInternal::TNIL)
        return 0;
    if (val.m_inferredType == varType)
    {
        if (varType != hkbInternal::TSTRUCT)
            return 0;
        if (val.m_inferredProto == varProto)
            return 0;
    }

    const char* inferredName = val.m_inferredType == hkbInternal::TSTRUCT ? val.m_inferredProto->m_name->m_data
                                                                           : "";
    const char* inferredKind = val.m_inferredType == hkbInternal::TSTRUCT
                                   ? "struct "
                                   : hkbInternal_hks_s_compilerTypeName[(int)val.m_inferredType + 2];
    const char* varName = varType == hkbInternal::TSTRUCT ? varProto->m_name->m_data : "";
    const char* varKind = varType == hkbInternal::TSTRUCT ? "struct " : hkbInternal_hks_s_compilerTypeName[(int)varType + 2];
    hkbInternal::hkss_stringPrint(buf, sizeof(buf), "Attempting to set local variable of type '%s%s' to type '%s%s'", varKind, varName, inferredKind, inferredName);
    signalError(buf);
    return 0;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_checkTypedAssign

// @f4 0x141a27b70  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator_struct.cpp:794
namespace ns_hkbInternal_hks_CodeGenerator_emitExpressionListEntryTyping {
namespace hkbInternal
{
    struct lua_State;

    enum HksObjectType
    {
        TANY = -2,
        TNONE = -1,
        TNIL = 0,
        TSTRUCT = 12
    };

    namespace hks
    {
        class StructProto;
        struct Method;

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

            void decrement();
            T& pop() { T* p = m_top; decrement(); return *p; }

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
                EXP_VOID = 0
            };

            class ExpDescription
            {
            public:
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

            class FunctionGenerationState
            {
            public:
                class TypeInfo
                {
                public:
                    HksObjectType m_type;
                    const StructProto* m_proto;
                    int m_known;
                };

                class ExpListEntry
                {
                public:
                    HksDynamicVector<TypeInfo, 4, 2> m_types;
                    int m_hasPending;
                    HksDynamicVector<TypeInfo, 4, 2> m_pending;
                };

                char m_header[0x17c0];
                HksDynamicDestructVector<ExpListEntry, 4, 2> m_expListStack;
            };

        protected:
            FunctionGenerationState& getTopFun() const;
            int checkTypedAssign(HksObjectType type, const StructProto* proto, const ExpDescription& exp);
            void emitTypeCheck(const FunctionGenerationState::TypeInfo& info, unsigned int reg);
            static FunctionGenerationState::TypeInfo copyTypeInfo(const FunctionGenerationState::TypeInfo* p) { return *p; }
            void emitExpressionListEntryTyping(const ExpDescription& topExp);
        };

        // src: PC_PDB_2019 0x141a27b70
        void CodeGenerator::emitExpressionListEntryTyping(const ExpDescription& topExp)
        {
            if (getTopFun().m_expListStack.m_top->m_hasPending)
            {
                FunctionGenerationState::TypeInfo t = copyTypeInfo(&getTopFun().m_expListStack.m_top->m_pending.pop());
                if (t.m_type != TNONE && checkTypedAssign(t.m_type, t.m_proto, topExp))
                    emitTypeCheck(t, topExp.m_data.m_s.m_info);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_emitExpressionListEntryTyping

// @f4 0x141a27c20  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator_struct.cpp:740
namespace ns_hkbInternal_hks_CodeGenerator_emitTypeCheck {
struct TypeInfo;
struct StructProto;

struct TypeInfo
{
    int m0;
    uint8_t pad4[0x4];
    StructProto* m8;
};

struct StructProto
{
    uint8_t pad0[0x14];
    unsigned short m14;
};

void hkbInternal_hks_CodeGenerator_appendCodeABx(void*, int, void*, int);

void hkbInternal_hks_CodeGenerator_emitTypeCheck(void* apArg1, TypeInfo* typeInfo, void* reg)
{
    if (typeInfo->m0 != 0xc)
    {
        if (((unsigned int)(typeInfo->m0 + 1)) <= 1)
        {
            return;
        }
        hkbInternal_hks_CodeGenerator_appendCodeABx(apArg1, 0x52, reg, typeInfo->m0);
        return;
    }
    hkbInternal_hks_CodeGenerator_appendCodeABx(apArg1, 0x53, reg, typeInfo->m8->m14);
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_emitTypeCheck

// @f4 0x141a27c60  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator_struct.cpp:752
namespace ns_hkbInternal_hks_CodeGenerator_resolveTypeDecoration {
struct Object;
struct Object2;
struct CodeGenerator;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
};

struct CodeGenerator
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    void resolveTypeDecoration(void* apArg2, Object2* apArg3, Object* apArg4);
};

void* hkbInternal_hks_StructUtil_findProto_InternString(void*, void*);
int hkbInternal_hks_StructUtil_resolveType(void*, void*, void*, void*);
void* hkbInternal_hks_CodeGenerator_signalError_hkbScriptInternal(void*, const char*);
int hkbInternal_hks_CodeGenerator_signalError_InternString_hkbScriptInternal(void*, const char*, void*);

void CodeGenerator::resolveTypeDecoration(void* typestr, Object2* resultType, Object* resultProto)
{
    int result = hkbInternal_hks_StructUtil_resolveType(typestr, typestr, resultType, resultProto);
    resultProto->m0 = 0;
    if (result != -2)
    {
        if (result != -1)
        {
            if (result != 0xc)
            {
                resultType->m0 = result;
                return;
            }
            hkbInternal_hks_CodeGenerator_signalError_hkbScriptInternal(this, "Type declaration 'struct' is not allowed.");
            return;
        }
        void* result3 = hkbInternal_hks_StructUtil_findProto_InternString(m10, typestr);
        if (result3 != 0)
        {
            resultType->m0 = 0xc;
            resultProto->m0 = result3;
            return;
        }
        hkbInternal_hks_CodeGenerator_signalError_InternString_hkbScriptInternal(this, "Type declaration '%s' does not match any built-in type or structure.", typestr);
    }
    else
    {
        resultType->m0 = 0xffffffff;
    }
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_resolveTypeDecoration

// @f4 0x141a27d10  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator_struct.cpp:224
namespace ns_hkbInternal_hks_CodeGenerator_signalSlotUnreadable {
extern void hkbInternal_hkss_stringPrint(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
extern void hkbInternal_hks_CodeGenerator_signalError_hkbScriptInternal(uint64_t, uint64_t);

void hkbInternal_hks_CodeGenerator_signalSlotUnreadable(uint64_t self,int64_t proto,int64_t slotName)
{
  uint8_t buf [1024];

  hkbInternal_hkss_stringPrint((uint64_t)(buf), (uint64_t)(0x400), (uint64_t)("Cannot index instances of \'%s\' with \'%s\'"), (uint64_t)(*(int64_t *)(proto + 0x18) + 0x14), (uint64_t)(slotName + 0x14));
  hkbInternal_hks_CodeGenerator_signalError_hkbScriptInternal((uint64_t)(self), (uint64_t)(buf));
  return;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_signalSlotUnreadable

// @f4 0x141a27d60  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator_struct.cpp:380
namespace ns_hkbInternal_hks_CodeGenerator_resolveStructWrite {
namespace hkbInternal {
struct lua_State;
enum HksObjectType { Unknown = -1, Nil = 0, Struct = 12 };
namespace hks {
class InternString;
class StructSlot {
public:
  InternString *m_name;
  unsigned short m_protoIndex;
  unsigned char m_type;
  int m_specialSlot;
  unsigned char m_slotIndex, m_slotPosIndex;
  HksObjectType valueType() const {
    int type = m_type;
    if (type == Nil)
      type = Unknown;
    return HksObjectType(type);
  }
};
enum Metamethod { MetaNewIndex = 2 };
class StructProto {
public:
  size_t m_slotsSize;
  int m_hasMeta, m_hasBacking, m_isForward;
  unsigned short m_protoIndex;
  InternString *m_name;
  StructSlot m_slots[1];
  const StructSlot *findSlot(lua_State *, Metamethod) const;
  const StructSlot *findSlot(InternString *name) const {
    for (size_t i = 0; i < m_slotsSize; ++i)
      if (m_slots[i].m_name == name)
        return &m_slots[i];
    return 0;
  }
};
namespace StructUtil {
const StructProto *findProto(lua_State *, unsigned);
}
template <class T, int N> class HksStaticVector {
public:
  unsigned __int64 m_dataStorage[(N * sizeof(T) + 7) / 8];
  T *m_data;
  T *m_currentPosition;
  int canPush() const {
    return m_currentPosition < m_data ||
           unsigned(m_currentPosition - m_data) < N - 1;
  }
  unsigned size() const { return unsigned(m_currentPosition - m_data) + 1; }
  void push(const T &entry) { *++m_currentPosition = entry; }
  void pop(size_t n) {
    while (n--) {
      m_currentPosition->~T();
      --m_currentPosition;
    }
  }
};
class CompilerParseAcceptor {
public:
  virtual ~CompilerParseAcceptor();
};
class BinOperatorEnum {};
class UnOperatorEnum {};
class CodeGenerator : public CompilerParseAcceptor,
                      BinOperatorEnum,
                      UnOperatorEnum {
  lua_State *m_state;

protected:
  enum StructChainResult { Resolved, Dynamic, Absent };
  class StructResolutionChain {
  public:
    struct Entry {
      const StructProto *m_proto;
      const StructSlot *m_slot;
      int m_isAbortOnNil;
    };
    int m_isConsistentTypes;
    HksObjectType m_resultType;
    const StructProto *m_resultProto;
    HksStaticVector<Entry, 15> m_chain;
    void append(const StructProto *proto, const StructSlot *slot,
                int abortOnNil) {
      Entry entry = {proto, slot, abortOnNil};
      m_chain.push(entry);
    }
    struct State {
      int consistent;
      HksObjectType type;
      size_t size;
      const StructProto *proto;
    };
    void save(State &s) const {
      s.size = m_chain.size();
      s.consistent = m_isConsistentTypes;
      s.type = m_resultType;
      s.proto = m_resultProto;
    }
    void restore(const State &s) {
      m_chain.pop(m_chain.size() - s.size);
      m_isConsistentTypes = s.consistent;
      m_resultProto = s.proto;
      m_resultType = s.type;
    }
  };
  StructChainResult resolveStructWrite(const StructProto *, InternString *,
                                       StructResolutionChain &);
};

// src: PC_PDB_2019 0x141a27d60
CodeGenerator::StructChainResult
CodeGenerator::resolveStructWrite(const StructProto *proto,
                                  InternString *slotName,
                                  StructResolutionChain &chain) {
  StructChainResult result = Absent;
  const StructSlot *slot = proto->findSlot(slotName);
  if (slot) {
    if (!chain.m_chain.canPush()) {
      return Dynamic;
    }
    chain.append(proto, slot, 0);
    HksObjectType type = slot->valueType();
    const StructProto *fieldProto = 0;
    if (type == Struct)
      fieldProto = StructUtil::findProto(m_state, slot->m_protoIndex);
    if (chain.m_resultType != Unknown &&
        (chain.m_resultType != type || chain.m_resultProto != fieldProto))
      return Dynamic;
    chain.m_resultProto = fieldProto;
    chain.m_resultType = type;
    result = Resolved;
  } else {
    if (proto->m_hasBacking) {
      return Dynamic;
    }
    if (!proto->m_hasMeta) {
      return Absent;
    }
    chain.append(proto, 0, 0);
  }
  if (proto->m_hasMeta) {
    StructResolutionChain::State saved;
    chain.save(saved);
    const StructSlot *meta = &proto->m_slots[1];
    if (!chain.m_chain.canPush()) {
      return Dynamic;
    }
    chain.append(proto, meta, 1);
    if (meta->m_type != Struct) {
      return Dynamic;
    }
    lua_State *state = m_state;
    const StructProto *metaProto =
        StructUtil::findProto(state, meta->m_protoIndex);
    const StructSlot *indexSlot = metaProto->findSlot(state, MetaNewIndex);
    if (indexSlot) {
      if (!chain.m_chain.canPush()) {
        return Dynamic;
      }
      chain.append(metaProto, indexSlot, 1);
      if (indexSlot->m_type != Struct) {
        return Dynamic;
      }
      const StructProto *indexProto =
          StructUtil::findProto(m_state, indexSlot->m_protoIndex);
      StructChainResult childResult =
          resolveStructWrite(indexProto, slotName, chain);
      if (childResult == Resolved)
        return childResult;
      if (childResult == Dynamic)
        return childResult;
      if (childResult == Absent)
        return Dynamic;

    } else {
      if (metaProto->m_hasBacking) {
        return Dynamic;
      }
      chain.restore(saved);
      return result;
    }
  }
  return result;
}
} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_CodeGenerator_resolveStructWrite

// @f4 0x141a280e0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:3368
namespace ns_hkbInternal_hks_CodeGenerator_resolveConstantNil {
struct StackObj20
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

Object* hkbInternal_hks_CodeGenerator_getTopFun(void*);
void hkbInternal_hks_CodeGenerator_resolveConstant_HksObject(void*, void*);

void hkbInternal_hks_CodeGenerator_resolveConstantNil(void* apArg1)
{
    StackObj20 key;
    void* value = hkbInternal_hks_CodeGenerator_getTopFun(apArg1)->m10;
    key.m0 = 5;
    key.m8 = value;
    hkbInternal_hks_CodeGenerator_resolveConstant_HksObject(apArg1, &key);
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_resolveConstantNil

// @f4 0x141a28120  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:3376
namespace ns_hkbInternal_hks_CodeGenerator_resolveConstantBool {
struct StackObj20
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    int m8; // +0x8
};

void hkbInternal_hks_CodeGenerator_resolveConstant_HksObject(void*, void*);

void hkbInternal_hks_CodeGenerator_resolveConstantBool(void* apArg1, int val)
{
    StackObj20 key;
    key.m8 = val;
    key.m0 = 1;
    hkbInternal_hks_CodeGenerator_resolveConstant_HksObject(apArg1, &key);
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_resolveConstantBool

// @f4 0x141a28150  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:3384
namespace ns_hkbInternal_hks_CodeGenerator_resolveConstant_float {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal
{
    struct HksObject
    {
        uint32_t type;
        uint8_t unknown004[0x4];
        float value;
    };

    namespace hks
    {
        class CodeGenerator
        {
        public:
            unsigned int resolveConstant(float value);
        protected:
            unsigned int resolveConstant(const HksObject* object);
        };
    }
}

unsigned int hkbInternal::hks::CodeGenerator::resolveConstant(float val)
{
    HksObject key;
    key.type = 3;
    key.value = val;
    return resolveConstant(&key);
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_resolveConstant_float

// @f4 0x141a28180  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:3392
namespace ns_hkbInternal_hks_CodeGenerator_resolveConstant_InternString {
struct StackObj20
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

void hkbInternal_hks_CodeGenerator_resolveConstant_HksObject(void*, void*);

void hkbInternal_hks_CodeGenerator_resolveConstant_InternString(void* apArg1, void* name)
{
    StackObj20 strKey;
    strKey.m8 = name;
    strKey.m0 = 4;
    hkbInternal_hks_CodeGenerator_resolveConstant_HksObject(apArg1, &strKey);
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_resolveConstant_InternString

// @f4 0x141a281b0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:3399
namespace ns_hkbInternal_hks_CodeGenerator_resolveConstant_HksObject {
namespace hkbInternal
{
struct lua_State;

struct HksObject
{
    unsigned int t;
    unsigned int pad04;
    uint64_t v;
};

namespace hks
{
class HashTable
{
public:
    HksObject getValue(const HksObject* key) const;
    void tableInsert(lua_State* state, const HksObject* key, const HksObject* value);
};

template <typename T, int N, int M>
struct HksDynamicVectorNode
{
    T buffer[N];
    T* begin;
    HksDynamicVectorNode<T, N, M>* next;
    HksDynamicVectorNode<T, N, M>* prev;
};

template <typename T, int N, int M>
class HksDynamicVector
{
public:
    lua_State* m_state;
    HksDynamicVectorNode<T, N, M> m_stackNode;
    HksDynamicVectorNode<T, N, M>* m_firstNode;
    HksDynamicVectorNode<T, N, M>* m_currentNode;
    T* m_bufferCurrentPlace;
    T* m_bufferNextPlace;
    unsigned int m_size;
    unsigned int m_storageSize;

    T& increment();

    unsigned int push_back(const T& val)
    {
        *m_bufferNextPlace = val;
        increment();
        return m_size - 1;
    }
};

class CodeGenerator
{
public:
    class FunctionGenerationState
    {
    public:
        lua_State* m_state;
        void* m_method;
        HashTable* m_constantsHash;
        HksDynamicVector<HksObject, 32, 2> m_constants;
    };

    uint64_t unk00;
    uint64_t unk08;
    lua_State* m_state;

protected:
    FunctionGenerationState& getTopFun() const;
    unsigned int resolveConstant(const HksObject* key);
};

// src: PC_PDB_2019 0x141a281b0
unsigned int CodeGenerator::resolveConstant(const HksObject* key)
{
    HksObject res = getTopFun().m_constantsHash->getValue(key);
    if ((res.t & 0xf) == 3)
    {
        return static_cast<unsigned int>(res.v);
    }

    unsigned int index;
    if ((key->t & 0xf) == 5)
    {
        res.t = 0;
        index = getTopFun().m_constants.push_back(res);
    }
    else
    {
        index = getTopFun().m_constants.push_back(*key);
    }

    HksObject indexObj;
    indexObj.t = 3;
    indexObj.v = index;
    getTopFun().m_constantsHash->tableInsert(m_state, key, &indexObj);
    return index;
}
}
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_resolveConstant_HksObject

// @f4 0x141a282a0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:3444
namespace ns_hkbInternal_hks_CodeGenerator_resolveMemoSlot {
// src: PC_PDB_2019 0x141a282a0
// A constant slot already recorded in the memo table maps straight to the
// evaluation stack index it was given. A new constant reserves two nil slots
// and records the first of them.

namespace hkbInternal
{

struct lua_State;

enum HksType
{
    HKS_TNIL = 0,
    HKS_TINT = 2,
    HKS_TMASK = 0xf
};

union HksValue
{
    void* p;
    bool b;
    double n;
    long long i;
    unsigned int u;
};

struct HksObject
{
    unsigned int t;
    HksValue v;
};

namespace hks
{

class HashTable
{
public:
    HksObject getValue(HksObject const* key) const;
    void tableInsert(lua_State* s, HksObject const* key, HksObject const* value);
};

// A vector that keeps its first elements in a node inside the object and grows
// through a chain of heap nodes.
template <typename T, int STACK_SIZE, int GROWTH>
class HksDynamicVector
{
public:
    // One link of the growth chain: the elements and the links that follow them.
    struct Node
    {
        T m_buffer[STACK_SIZE];  // 0x000
        T* m_bufferBegin;        // 0x200 elements start here
        Node* m_next;            // 0x208
        Node* m_prev;            // 0x210
    };

    T& increment();

    // Adds an element and answers the index it was given.
    unsigned int push(T const& value)
    {
        *m_bufferNextPlace = value;
        increment();
        return m_size - 1;
    }

    void* m_state;               // 0x000
    Node m_stackNode;            // 0x008
    Node* m_firstNode;           // 0x220
    Node* m_currentNode;         // 0x228
    T* m_bufferCurrentPlace;     // 0x230
    T* m_bufferNextPlace;        // 0x238
    unsigned int m_size;         // 0x240
    unsigned int m_storageSize;  // 0x244
};

class CodeGenerator
{
public:
    // The state of the function being generated.
    class FunctionGenerationState
    {
    public:
        void* m_unk00;                                  // 0x000
        void* m_unk08;                                  // 0x008
        HashTable* m_memoTable;                         // 0x010
        HksDynamicVector<HksObject, 32, 2> m_stack;     // 0x018
    };

protected:
    FunctionGenerationState& getTopFun() const;
    unsigned int resolveMemoSlot(unsigned int constantSlot);

private:
    void* m_unk00;       // 0x00
    void* m_unk08;       // 0x08
    lua_State* m_state;  // 0x10
};

unsigned int CodeGenerator::resolveMemoSlot(unsigned int constantSlot)
{
    FunctionGenerationState& topFun = getTopFun();

    HksObject lookupKey;
    lookupKey.v.i = constantSlot;
    lookupKey.t = HKS_TINT;

    {
        HksObject res = topFun.m_memoTable->getValue(&lookupKey);
        if ((res.t & HKS_TMASK) == HKS_TINT)
            return res.v.u;
    }

    HksObject nilValue;
    nilValue.t = HKS_TNIL;

    unsigned int slot = getTopFun().m_stack.push(nilValue);
    getTopFun().m_stack.push(nilValue);

    HksObject value;
    value.v.i = slot;
    HashTable* memoTable = topFun.m_memoTable;
    value.t = HKS_TINT;
    memoTable->tableInsert(m_state, &lookupKey, &value);
    return slot;
}

}

}
}   // namespace ns_hkbInternal_hks_CodeGenerator_resolveMemoSlot

// @f4 0x141a283b0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:3512
namespace ns_hkbInternal_hks_CodeGenerator_resolveVariable {
namespace hkbInternal {
namespace hks {
class InternString;
class StructProto;

template <class T, unsigned N> struct HksDynamicVector {
  struct Node {
    T storage[N];
    T *m_buffer;
    Node *m_nextNode, *m_prevNode;
  };
  void *m_state;
  Node m_stackNode;
  Node *m_firstNode, *m_currentNode;
  T *m_bufferCurrentPlace, *m_bufferNextPlace;
  unsigned m_size, m_storageSize;

  struct iterator {
    const HksDynamicVector *m_container;
    Node *m_iterNode;
    T *m_iterPos;
    unsigned m_index;

    iterator(const HksDynamicVector *owner, Node *node, T *pos, unsigned index)
        : m_container(owner), m_iterNode(node), m_iterPos(pos), m_index(index) {
    }
    iterator &operator--() {
      if (m_iterPos) {
        if (m_iterPos == m_iterNode->m_buffer) {
          if (m_iterNode->m_prevNode) {
            m_iterNode = m_iterNode->m_prevNode;
            m_iterPos = m_iterNode->m_buffer + (N - 1);
          } else {
            m_iterPos = 0;
            m_iterNode = 0;
            return *this;
          }
        } else {
          --m_iterPos;
        }
        --m_index;
      }
      return *this;
    }
    iterator &operator++() {
      if (m_iterPos) {
        if (m_iterPos == m_iterNode->m_buffer + (N - 1)) {
          if (m_iterNode->m_nextNode) {
            m_iterNode = m_iterNode->m_nextNode;
            m_iterPos = m_iterNode->m_buffer;
            ++m_index;
          } else {
            m_iterPos = 0;
            m_iterNode = 0;
          }
        } else {
          ++m_iterPos;
          ++m_index;
        }
        if (m_iterPos == m_container->m_bufferNextPlace) {
          m_iterNode = 0;
          m_iterPos = 0;
        }
      }
      return *this;
    }
  };
  iterator last() const {
    if (m_bufferCurrentPlace) {
      iterator it(this, m_currentNode, m_bufferNextPlace, m_size);
      --it;
      return it;
    }
    return iterator(this, 0, 0, 0);
  }
};

class CodeGenerator {
public:
  enum ExpressionKind { Unresolved, Upvalue = 7, Global = 8 };
  class ExpDescription {
  public:
    ExpressionKind m_kind;
    struct Payload {
      unsigned info;
      unsigned aux;
      const StructProto *tableProto;
      struct {
        int type;
        InternString *name;
      } key;
      int m_hasJump;
      char m_expressionState[12];
    } m_data;
    int m_trueExitsJumpList, m_falseExitsJumpList;
    struct LookupChain {
      unsigned char storage[16];
      unsigned char *data, *position;
      void clear() {
        data = storage;
        position = data - 1;
      }
    } m_structLookupChain;
    int m_inferredType;
    const StructProto *m_inferredProto;

    void initGlobal(unsigned constant) {
      m_kind = Global;
      m_trueExitsJumpList = m_falseExitsJumpList = -1;
      m_structLookupChain.clear();
      m_inferredProto = 0;
      m_inferredType = -1;
      m_data.info = constant;
    }
  };
  class FunctionGenerationState {
  public:
    char m_generationData[0x1e10];
    ExpressionKind resolveVariable(InternString *name, ExpDescription &exp,
                                   int isLocal);
    unsigned resolveUpvalue(InternString *name, ExpDescription &exp);
  };
  char m_parserState[0x560];
  HksDynamicVector<FunctionGenerationState, 4> m_fungenStack;

protected:
  unsigned resolveConstant(InternString *name);
  void resolveVariable(InternString *name, ExpDescription &exp);
};

// src: PC_PDB_2019 0x141a283b0
void CodeGenerator::resolveVariable(InternString *name, ExpDescription &exp) {
  exp.m_data.m_hasJump = 0;
  HksDynamicVector<FunctionGenerationState, 4>::iterator i =
      m_fungenStack.last();
  ExpressionKind kind = i.m_iterPos->resolveVariable(name, exp, 1);
  while (kind == Unresolved) {
    --i;
    if (!i.m_iterPos) {
      exp.initGlobal(resolveConstant(name));
      return;
    }
    kind = i.m_iterPos->resolveVariable(name, exp, 0);
  }
  if (m_fungenStack.m_bufferCurrentPlace != i.m_iterPos) {
    while ((++i).m_iterPos) {
      unsigned index = i.m_iterPos->resolveUpvalue(name, exp);
      exp.m_kind = Upvalue;
      exp.m_data.info = index;
    }
  }
}
}
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_resolveVariable

// @f4 0x141a28580  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:3013
unsigned int hkbInternal_hks_CodeGenerator_growStack(void*, int);
void hkbInternal_hks_CodeGenerator_transformToRegister_hkbScriptInternal(void*, void*);
void hkbInternal_hks_CodeGenerator_freeExpressionTemporary(void*, void*);
void hkbInternal_hks_CodeGenerator_transformJumpyToRegister(void*, void*, unsigned int);

void hkbInternal_hks_CodeGenerator_fixExpressionToNextRegister(void* apArg1, void* apArg2)
{
    hkbInternal_hks_CodeGenerator_transformToRegister_hkbScriptInternal(apArg1, apArg2);
    hkbInternal_hks_CodeGenerator_freeExpressionTemporary(apArg1, apArg2);
    unsigned int result = hkbInternal_hks_CodeGenerator_growStack(apArg1, 1);
    unsigned int index = result - 1;
    hkbInternal_hks_CodeGenerator_transformJumpyToRegister(apArg1, apArg2, index);
}

// @f4 0x141a285d0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:2742
namespace ns_hkbInternal_hks_CodeGenerator_flushList {
namespace hkbInternal
{
namespace hks
{

enum Opcode { OP_SETLIST = 0x40, OP_EXTRAARG = 0x4c };

class CodeGenerator
{
public:
    virtual void Slot00();

protected:
    class FunctionGenerationState
    {
    public:
        char pad00[0xc44];
        int m_freeRegister;             // 0xc44
    };

    FunctionGenerationState& getTopFun() const;
    unsigned int appendCodeABC(Opcode op, int a, int b, int c);
    unsigned int appendCodeABx(Opcode op, int a, unsigned int bx);
    void signalError(const char* msg);

    void flushList(unsigned int baseRegister, unsigned int numElements, int elemsToStore);
};

extern const char str_Attempt_to_initialize_a_table_with_too_m[];

// src: PC_PDB_2019 0x141a285d0
void CodeGenerator::flushList(unsigned int baseRegister, unsigned int numElements, int elemsToStore)
{
    unsigned int block = (numElements - 1) / 50 + 1;
    int count = elemsToStore;
    if (count == -1)
        count = 0;
    if (block <= 0x1ff)
    {
        appendCodeABC(OP_SETLIST, baseRegister, count, block);
    }
    else
    {
        if (block >= 0x1ffff)
            signalError(str_Attempt_to_initialize_a_table_with_too_m);
        appendCodeABC(OP_SETLIST, baseRegister, count, 0);
        appendCodeABx(OP_EXTRAARG, 0, block);
    }
    getTopFun().m_freeRegister = baseRegister + 1;
}

}
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_flushList

// @f4 0x141a286a0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:2716
namespace ns_hkbInternal_hks_CodeGenerator_hasMultipleReturn {
// src: PC_PDB_2019 0x141a286a0

namespace hkbInternal
{
namespace hks
{
class CodeGenerator
{
public:
    class ExpDescription
    {
    public:
        int m_type;
    };

protected:
    // True for the two expression types that can carry more than one return value.
    int hasMultipleReturn(const ExpDescription& desc) const;
};
}
}

int hkbInternal::hks::CodeGenerator::hasMultipleReturn(const ExpDescription& desc) const
{
    return desc.m_type == 14 || desc.m_type == 15;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_hasMultipleReturn

// @f4 0x141a286c0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:2698
namespace ns_hkbInternal_hks_CodeGenerator_updateReturnCount {
struct Flags;
struct Target;

struct ExpDescription {
    uint32_t opcode;
    uint32_t unk04;
    uint32_t arg;
};

struct Value {
    uint32_t value;
};

struct Global {
    uint8_t unk00[0xc44];
    uint32_t unkC44;
};
Flags* hkbInternal_hks_CodeGenerator_getTopFunInst(void*, uint32_t);
uint32_t hkbInternal_hks_SET_INSN_ARGB(uint32_t current, uint32_t index);
Target* hkbInternal_hks_CodeGenerator_getTopFun(Target*);
void hkbInternal_hks_CodeGenerator_growStack(void*, uint32_t);

void hkbInternal_hks_CodeGenerator_updateReturnCount(void* context, ExpDescription* exp, uint32_t numResults)
{
    uint32_t opcode = exp->opcode;
    if (opcode == 0xe) {
        Value* value = reinterpret_cast<Value*>(hkbInternal_hks_CodeGenerator_getTopFunInst(context, exp->arg));
        value->value = (value->value & 0xffff00ff) | ((uint32_t)((uint64_t)(numResults + 1) << 8) & 0xff00);
        return;
    }
    if (opcode == 0xf) {
        Value* value = reinterpret_cast<Value*>(hkbInternal_hks_CodeGenerator_getTopFunInst(context, exp->arg));
        uint32_t result = hkbInternal_hks_SET_INSN_ARGB(value->value, numResults + 1);
        value->value = result;
        Global* global = reinterpret_cast<Global*>(hkbInternal_hks_CodeGenerator_getTopFun(reinterpret_cast<Target*>(context)));
        value->value = ((global->unkC44 ^ result) & 0xff) ^ result;
        hkbInternal_hks_CodeGenerator_growStack(context, 1);
    }
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_updateReturnCount

// @f4 0x141a28760  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:3319
namespace ns_hkbInternal_hks_CodeGenerator_checkLimit {
void hkbInternal_hks_CodeGenerator_signalLimitExceeded(void* self, uint32_t index, void* value);

void hkbInternal_hks_CodeGenerator_checkLimit(void* self, uint32_t value, uint32_t limit, void* message)
{
    if (value > limit)
        hkbInternal_hks_CodeGenerator_signalLimitExceeded(self, limit, message);
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_checkLimit

// @f4 0x141a28780  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:3328
namespace ns_hkbInternal_hks_CodeGenerator_signalLimitExceeded {
namespace hkbInternal {
namespace hks {

class CodeGenerator_a28780;

struct FunctionGenerationState {
    uint8_t pad00[0xf5c];
    int line;
};

struct CompilerParseAcceptor {
    uint8_t pad00[8];
};

struct BinOperatorEnum {
    uint8_t pad00[1];
};

struct UnOperatorEnum {
    uint8_t pad00[1];
};

class CodeGenerator_a28780 {
public:
    void signalLimitExceeded(unsigned int limit, char const* what);

private:
    CompilerParseAcceptor base0;
    BinOperatorEnum base8;
    UnOperatorEnum base9;
    uint8_t pad0a[6];
    void* m_state;
    void* m_next;
    void* m_stateInterface;
    uint8_t pad38[0xf8];
    uint8_t pad130[0xc48];
    uint8_t pad778[0x7d98];
};

}
}

extern "C" int hkbInternal_hkss_stringPrint(char* buffer, size_t size, const char* format, ...);

namespace hkbInternal {
namespace hks {
FunctionGenerationState* hkbInternal_hks_CodeGenerator_getTopFun(const CodeGenerator_a28780* obj);
void hkbInternal_hks_CodeGenerator_signalError_hkbScriptInternal(CodeGenerator_a28780* obj, const char* message);
}
}

// src: PC_PDB_2019 0x141a28780
void hkbInternal::hks::CodeGenerator_a28780::signalLimitExceeded(unsigned int limit, char const* what)
{
    char msg[0x100];

    if (hkbInternal_hks_CodeGenerator_getTopFun(this)->line == 0)
        hkbInternal_hkss_stringPrint(msg, 0x100, "Main function has more than %i %s", limit, what);
    else
        hkbInternal_hkss_stringPrint(msg, 0x100, "Function at line %i has more than %i %s", hkbInternal_hks_CodeGenerator_getTopFun(this)->line, limit, what);

    hkbInternal_hks_CodeGenerator_signalError_hkbScriptInternal(this, msg);
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_signalLimitExceeded

// @f4 0x141a28820  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:2692
namespace ns_hkbInternal_hks_CodeGenerator_initConstantString {
// src: PC_PDB_2019 0x141a28820
struct InternString;
struct StaticVec16 {
  unsigned char data[16]; unsigned char* m_cur; unsigned char* m_last;
  void init() { m_cur = data; m_last = data - 1; }
};
struct ExpDescription {
  int m_kind; int pad4; unsigned int m_data; char pad0c[0x2c];
  int m_trueExitsJumpList; int m_falseExitsJumpList;
  StaticVec16 m_chain;
  int m_inferredType; int pad64; const void* m_inferredProto;
};
unsigned int hkbInternal_hks_CodeGenerator_resolveConstant_InternString(CodeGenerator* cg, InternString* name);
void hkbInternal_hks_CodeGenerator_initConstantString(CodeGenerator* self, ExpDescription* exp, InternString* name)
{
  if (!exp) return;
  unsigned int idx = hkbInternal_hks_CodeGenerator_resolveConstant_InternString(self, name);
  exp->m_kind = 4;
  exp->m_trueExitsJumpList = -1;
  exp->m_falseExitsJumpList = -1;
  exp->m_chain.init();
  exp->m_inferredProto = 0;
  exp->m_inferredType = hkbInternal::TSTRING;
  exp->m_data = idx;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_initConstantString

// @f4 0x141a28880  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:2678
int hkbInternal_hks_CodeGenerator_hasJumps(void* self, void* arg);
void hkbInternal_hks_CodeGenerator_fixExpressionToAnyRegister(void* self, void* arg);
void hkbInternal_hks_CodeGenerator_transformToRegister_hkbScriptInternal(void* self, void* arg);

void hkbInternal_hks_CodeGenerator_resolveExpressionToValue(void* self, void* arg)
{
    if (hkbInternal_hks_CodeGenerator_hasJumps(self, arg))
    {
        hkbInternal_hks_CodeGenerator_fixExpressionToAnyRegister(self, arg);
        return;
    }
    hkbInternal_hks_CodeGenerator_transformToRegister_hkbScriptInternal(self, arg);
}

// @f4 0x141a288d0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:2620
namespace ns_hkbInternal_hks_CodeGenerator_transformExpressionToRK {
namespace hkbInternal
{
    namespace hks
    {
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
                EXP_NIL = 1,
                EXP_TRUE = 2,
                EXP_FALSE = 3,
                EXP_CONSTANT = 4,
                EXP_NUMBER = 5
            };

            class ExpDescription
            {
            public:
                ExpressionKind m_kind;
                union
                {
                    struct
                    {
                        int m_info;
                        int m_aux;
                    } m_s;
                    float m_number;
                    const void* m_pointer;
                } m_data;
            };

            class FunctionGenerationState
            {
            public:
                char m_header[0x258];
                unsigned int m_numConstants;
            };

        protected:
            FunctionGenerationState& getTopFun() const;
            void resolveExpressionToValue(ExpDescription& exp);
            unsigned int resolveConstantNil();
            unsigned int resolveConstantBool(int b);
            unsigned int resolveConstant(float n);
            unsigned int fixExpressionToAnyRegister(ExpDescription& exp);
            unsigned int transformExpressionToRK(ExpDescription& exp);
        };

        // src: PC_PDB_2019 0x141a288d0
        unsigned int CodeGenerator::transformExpressionToRK(ExpDescription& exp)
        {
            resolveExpressionToValue(exp);
            const ExpressionKind kind = exp.m_kind;
            switch (kind)
            {
            case EXP_NIL:
            case EXP_TRUE:
            case EXP_FALSE:
            case EXP_NUMBER:
                if (getTopFun().m_numConstants <= 255)
                {
                    switch (kind)
                    {
                    case EXP_NIL: exp.m_data.m_s.m_info = resolveConstantNil(); break;
                    case EXP_NUMBER: exp.m_data.m_s.m_info = resolveConstant(exp.m_data.m_number); break;
                    default: exp.m_data.m_s.m_info = resolveConstantBool(kind == EXP_TRUE); break;
                    }
                    exp.m_kind = EXP_CONSTANT;
                    return exp.m_data.m_s.m_info | 0x100;
                }
                break;
            case EXP_CONSTANT:
                if (exp.m_data.m_s.m_info <= 255)
                    return exp.m_data.m_s.m_info | 0x100;
                break;
            default:
                break;
            }
            return fixExpressionToAnyRegister(exp);
        }

    }
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_transformExpressionToRK

// @f4 0x141a289a0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:3236
namespace ns_hkbInternal_hks_CodeGenerator_internLocalVariable {
namespace hkbInternal {
struct lua_State;

namespace hks {
class InternString;

struct Method {
    struct LocalInfo {
        InternString* name;
        unsigned int startPC;
        unsigned int endPC;
    };
};

template <class T, int BlockSize, int Growth> class HksDynamicVector {
public:
    T& increment();
    T& next() { return *nextEntry; }
    unsigned int size() const { return count; }

private:
    struct Block;
    lua_State* state;
    T inlineEntries[BlockSize];
    unsigned char blockHeader[0x18];
    Block* firstBlock;
    Block* currentBlock;
    T* lastEntry;
    T* nextEntry;
    unsigned int count;
    unsigned int capacity;
};

class CodeGenerator {
protected:
    class FunctionGenerationState {
    public:
        unsigned char precedingState[0xcd8];
        HksDynamicVector<Method::LocalInfo, 16, 2> locals;
    };

    FunctionGenerationState& getTopFun() const;
    unsigned int internLocalVariable(InternString* name);
};

// src: PC_PDB_2019 0x141a289a0
unsigned int CodeGenerator::internLocalVariable(InternString* name)
{
    FunctionGenerationState& function = getTopFun();
    Method::LocalInfo& local = function.locals.next();
    local.name = name;
    local.startPC = 0;
    local.endPC = 0;
    function.locals.increment();
    return function.locals.size() - 1;
}
}
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_internLocalVariable

// @f4 0x141a289f0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:3294
namespace ns_hkbInternal_hks_CodeGenerator_updateBlockVars {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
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

            unsigned int size() const { return m_size; }

            lua_State* m_state;
            Node m_firstNode;
            Node* m_head;
            Node* m_current;
            T* m_top;
            T* m_end;
            unsigned int m_size;
            unsigned int m_capacity;
        };

        struct Method
        {
            struct LocalInfo
            {
                void* m_name;
                int m_startpc;
                int m_endpc;
            };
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
            class FunctionGenerationState
            {
            public:
                char m_header[0x3a8];
                HksDynamicVector<unsigned int, 256, 2> m_code;
                char m_pad7f0[0xcd8 - 0x7f0];
                HksDynamicVector<Method::LocalInfo, 16, 2> m_localInfos;
                HksDynamicVector<unsigned short, 16, 2> m_activeLocals;
                unsigned int m_numActiveLocals;
            };

        protected:
            FunctionGenerationState& getTopFun() const;
            void updateBlockVars(unsigned int numvars);
        };

        // src: PC_PDB_2019 0x141a289f0
        void CodeGenerator::updateBlockVars(unsigned int numvars)
        {
            FunctionGenerationState& fs = getTopFun();
            const int pc = fs.m_code.size();
            for (unsigned int i = 0; i < numvars; ++i)
                fs.m_localInfos[fs.m_activeLocals[fs.m_numActiveLocals + i]].m_startpc = pc;
            fs.m_numActiveLocals += numvars;
        }
    }
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_updateBlockVars

// @f4 0x141a28ae0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:3248
namespace ns_hkbInternal_hks_CodeGenerator_createLocalVariable_char {
// src: PC_PDB_2019 0x141a28ae0
// hkbInternal::hks::CodeGenerator::createLocalVariable(const char*, unsigned int, HksObjectType, const StructProto*)


namespace hkbInternal
{

struct lua_State;

enum HksObjectType
{
	HKS_OBJECT_TYPE_NONE = 0
};

namespace hks
{

class InternString;
class StructProto;

class StringTable
{
public:
	InternString* internPinned(lua_State* apLuaState, const char* apName, unsigned long long auiLength);
};

class LuaContext
{
public:
	unsigned char m_auPad000[0x1a8];
	StringTable   m_stringTable;   // +0x1a8
};

class LuaState
{
public:
	unsigned char m_auPad00[0x10];
	LuaContext*   m_pContext;      // +0x10
};

class CodeGenerator
{
protected:
	void createLocalVariable(const char* apName, unsigned int auiOffset, HksObjectType aeType, const StructProto* apProto);
	void createLocalVariable(InternString* apInterned, unsigned int auiOffset, HksObjectType aeType, const StructProto* apProto);

public:
	unsigned char m_auPad00[0x10];
	LuaState*     m_pLuaState;     // +0x10
};

}
}

// The interned name is produced inline as the argument, so the receiver copy lands last.
void hkbInternal::hks::CodeGenerator::createLocalVariable(const char* name, unsigned int offset,
	HksObjectType eType, const StructProto* proto)
{
	unsigned long long uiLength = strlen(name);

	createLocalVariable(
		m_pLuaState->m_pContext->m_stringTable.internPinned((lua_State*)m_pLuaState, name, uiLength),
		offset, eType, proto);
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_createLocalVariable_char

// @f4 0x141a28b50  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:3254
namespace ns_hkbInternal_hks_CodeGenerator_createLocalVariable_InternString {
namespace hkbInternal
{

struct lua_State;

enum HksObjectType
{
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
    TSTRUCT = 12
};

namespace hks
{

class InternString;
class StructProto;

struct Method
{
    struct LocalInfo
    {
        InternString* name;
        int start_pc;
        int end_pc;
    };
};

template <typename T, int N, int M>
struct HksDynamicVectorNode
{
    T buffer[N];
    T* begin;
    HksDynamicVectorNode<T, N, M>* next;
    HksDynamicVectorNode<T, N, M>* prev;
};

// A vector stored as a chain of fixed-size nodes, the first of which lives inside the vector.
template <typename T, int N, int M>
class HksDynamicVector
{
public:
    lua_State* m_state;
    HksDynamicVectorNode<T, N, M> m_stackNode;
    HksDynamicVectorNode<T, N, M>* m_firstNode;
    HksDynamicVectorNode<T, N, M>* m_currentNode;
    T* m_bufferCurrentPlace;
    T* m_bufferNextPlace;
    unsigned int m_size;
    unsigned int m_storageSize;

    unsigned int size() const { return m_size; }

    T& increment();

    T& operator[](unsigned int index)
    {
        unsigned int nodeIndex = index >> 4;
        unsigned int offset = index & 0xf;
        if ((m_size >> 4) == nodeIndex)
        {
            return m_currentNode->begin[offset];
        }
        else
        {
            HksDynamicVectorNode<T, N, M>* node = m_firstNode;
            for (unsigned int i = 0; i < nodeIndex; ++i)
            {
                node = node->next;
            }
            return node->begin[offset];
        }
    }
};

struct Block64
{
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint64_t f30;
    uint64_t f38;
};

struct Block512
{
    Block64 b0;
    Block64 b1;
    Block64 b2;
    Block64 b3;
    Block64 b4;
    Block64 b5;
    Block64 b6;
    Block64 b7;
};

class CodeGenerator
{
public:
    class FunctionGenerationState
    {
    public:
        // What is known at compile time about the value a local holds.
        class TypeInfo
        {
        public:
            TypeInfo() : m_type(TNONE), m_proto(0), m_isKnown(0) {}

            HksObjectType m_type;
            const StructProto* m_proto;
            int m_isKnown;
        };

        Block512 blk000;
        Block512 blk200;
        Block512 blk400;
        Block512 blk600;
        Block512 blk800;
        Block512 blka00;
        Block64 blkc00;
        Block64 blkc40;
        Block64 blkc80;
        uint64_t unkcc0;
        uint64_t unkcc8;
        uint64_t unkcd0;
        HksDynamicVector<Method::LocalInfo, 16, 2> m_localVarsDebugInfo;
        HksDynamicVector<unsigned short, 16, 2> m_localVars;
        unsigned int m_numActiveLocals;
        Block64 blke90;
        Block64 blked0;
        Block64 blkf10;
        uint64_t unkf50;
        uint64_t unkf58;
        uint64_t unkf60;
        uint64_t unkf68;
        HksDynamicVector<TypeInfo, 16, 2> m_localTypes;
    };

protected:
    FunctionGenerationState& getTopFun() const;
    void checkLimit(unsigned int value, unsigned int limit, const char* what);
    unsigned int internLocalVariable(InternString* name);
    void createLocalVariable(InternString* name, unsigned int offset, HksObjectType eType, const StructProto* proto);
};

// Declares a local in the function being generated, 'offset' slots above the active ones: records its debug
// entry and what is known about its type.
// src: PC_PDB_2019 0x141a28b50
void CodeGenerator::createLocalVariable(InternString* name, unsigned int offset, HksObjectType eType,
    const StructProto* proto)
{
    FunctionGenerationState& fs = getTopFun();
    checkLimit(fs.m_numActiveLocals + 1 + offset, 200, "local variables");
    if (fs.m_localVars.size() <= fs.m_numActiveLocals + offset)
    {
        fs.m_localVars.increment();
        fs.m_localTypes.increment();
    }
    fs.m_localVars[fs.m_numActiveLocals + offset] = static_cast<unsigned short>(internLocalVariable(name));

    FunctionGenerationState::TypeInfo ti;
    if (eType != TNONE)
    {
        ti.m_type = eType;
        ti.m_isKnown = 1;
        if (eType == TSTRUCT)
        {
            ti.m_proto = proto;
        }
    }
    fs.m_localTypes[fs.m_numActiveLocals + offset] = ti;
}

}
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_createLocalVariable_InternString

// @f4 0x141a28ce0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:3005
namespace ns_hkbInternal_hks_CodeGenerator_growStack {
extern "C" unsigned int hkbInternal_hks_CodeGenerator_checkStackGrownBy(void*, unsigned int);
extern "C" void* hkbInternal_hks_CodeGenerator_getTopFun(void*);
unsigned int hkbInternal_hks_CodeGenerator_growStack(void* self, unsigned int count) {

    unsigned int grown = hkbInternal_hks_CodeGenerator_checkStackGrownBy(self, count);
    void* fun = hkbInternal_hks_CodeGenerator_getTopFun(self);
    *(unsigned int*)((char*)fun + 0xc44) = grown;
    return grown;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_growStack

// @f4 0x141a28d20  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:3041
namespace ns_hkbInternal_hks_CodeGenerator_transformJumpyToRegister {
namespace hkbInternal {
namespace hks {
class CodeGenerator;
}
}
namespace hkbInternal {
namespace hks {
class CodeGenerator {
public:
    class ExpDescription;
protected:
    void transformJumpyToRegister(hkbInternal::hks::CodeGenerator::ExpDescription & exp, unsigned int reg);
    void transformToRegister(hkbInternal::hks::CodeGenerator::ExpDescription &, unsigned int);
    unsigned int appendCodeJump();
    void concatJumpLists(int &, int);
    int emitCurrentLabel();
    int hasJumps(hkbInternal::hks::CodeGenerator::ExpDescription const &) const;
    void patchJumpsToHere(int);
    int checkNeedsValue(int);
    unsigned int emitLabelledLoadbool(unsigned int, int, int);
    void patchJumpListAux(int, int, unsigned int, int);
};
}
}

// src: PC_PDB_2019 0x141a28d20
void hkbInternal::hks::CodeGenerator::transformJumpyToRegister(hkbInternal::hks::CodeGenerator::ExpDescription & exp, unsigned int reg)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)&exp;
    int v1;
    int v2;
    int v3;
    int v4;

    ((hkbInternal::hks::CodeGenerator *)(self))->transformToRegister(*(hkbInternal::hks::CodeGenerator::ExpDescription *)(a1), reg);
    if (*(int *)a1 == 0xb) {
        ((hkbInternal::hks::CodeGenerator *)(self))->concatJumpLists(*(int *)((int *)(a1 + 0x38)), *(int *)(a1 + 8));
    }
    v1 = ((hkbInternal::hks::CodeGenerator *)(self))->hasJumps(*(hkbInternal::hks::CodeGenerator::ExpDescription const *)(a1));
    if (v1 == 0) goto LocalLAB;
    v3 = -1;
    v4 = -1;
    v1 = ((hkbInternal::hks::CodeGenerator *)(self))->checkNeedsValue(*(int *)(a1 + 0x38));
    if (v1 == 0) {
        v1 = ((hkbInternal::hks::CodeGenerator *)(self))->checkNeedsValue(*(int *)(a1 + 0x3c));
        if (v1 != 0) goto LAB;
    }
    else {
LAB:
        if (*(int *)a1 == 0xb) {
            v2 = -1;
        }
        else {
            v2 = ((hkbInternal::hks::CodeGenerator *)(self))->appendCodeJump();
        }
        v3 = ((hkbInternal::hks::CodeGenerator *)(self))->emitLabelledLoadbool(reg, 0, 1);
        v4 = ((hkbInternal::hks::CodeGenerator *)(self))->emitLabelledLoadbool(reg, 1, 0);
        ((hkbInternal::hks::CodeGenerator *)(self))->patchJumpsToHere(v2);
    }
    v1 = ((hkbInternal::hks::CodeGenerator *)(self))->emitCurrentLabel();
    ((hkbInternal::hks::CodeGenerator *)(self))->patchJumpListAux(*(int *)(a1 + 0x3c), v1, reg, v3);
    ((hkbInternal::hks::CodeGenerator *)(self))->patchJumpListAux(*(int *)(a1 + 0x38), v1, reg, v4);
LocalLAB:
    *(uint64_t *)(a1 + 0x38) = 0xffffffffffffffff;
    *(uint32_t *)(a1 + 8) = reg;
    *(uint32_t *)a1 = 0xd;
    return;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_transformJumpyToRegister

// @f4 0x141a28e40  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:2536
namespace ns_hkbInternal_hks_CodeGenerator_closeFunction {
namespace hkbInternal {
struct lua_State;
struct hksInstruction {
  unsigned code;
};
struct HksObject {
  unsigned t;
  size_t v;
};
namespace hks {
class InternString;
struct Method {
  template <class T> struct Array {
    unsigned size;
    T *data;
  };
  struct LocalInfo {
    InternString *name;
    int start_pc, end_pc;
  };
  struct DebugInfo {
    unsigned line_defined, last_line_defined;
    Array<unsigned> lineInfo;
    Array<InternString *> upvalInfo;
    InternString *source, *name;
    Array<LocalInfo> localInfo;
  };
  char gcHeader[16];
  unsigned short num_upvals, m_numRegisters;
  unsigned char num_params, m_flags;
  Array<hksInstruction> instructions;
  Array<HksObject> constants;
  Array<Method *> children;
  DebugInfo *m_debug;
};
template <class T, unsigned N> struct HksDynamicVector {
  struct Node {
    T m_bufferStorage[N];
    T *m_buffer;
    Node *m_nextNode;
    Node *m_prevNode;
  };
  lua_State *m_state;
  Node m_stackNode;
  Node *m_firstNode, *m_currentNode;
  T *m_bufferCurrentPlace, *m_bufferNextPlace;
  unsigned m_size, m_storageSize;
  __forceinline void copyOut(T *destination) const {
    const unsigned count = m_size;
    Node *node = m_firstNode;
    unsigned i = 0;
    while (count - i > N) {
      T *out = destination + i;
      const T *in = node->m_buffer;
      for (unsigned j = 0; j < N; ++j)
        out[j] = in[j];
      node = node->m_nextNode;
      i += N;
    }
    memcpy(destination + i, node->m_buffer, (count - i) * sizeof(T));
  }
};
struct UpvalueDescription {
  InternString *m_name;
  unsigned m_index;
  int m_isLocal;
};
struct FunctionGenerationState {
  lua_State *m_state;
  Method *m_method;
  void *m_constantsHash;
  HksDynamicVector<HksObject, 32> m_constants;
  char m_localBlocks[0x3a8 - 0x260];
  HksDynamicVector<hksInstruction, 256> m_instructions;
  HksDynamicVector<unsigned, 256> m_debugLineNumbers;
  InternString *m_name;
  int m_listJpc;
  unsigned m_firstFreeReg, m_maxStackSize;
  HksDynamicVector<Method *, 8> m_childMethods;
  HksDynamicVector<Method::LocalInfo, 16> m_localVarsDebugInfo;
  char m_localVars[0xe90 - 0xe20];
  HksDynamicVector<UpvalueDescription, 8> m_upvalues;
  unsigned char m_flags;
  unsigned m_lineDefined, m_numParams, m_lastLineDefined;
};
struct CompilerStateInterface;
struct StateMethods {
  void *earlierMethods[4];
  InternString *(*source)(CompilerStateInterface *);
};
struct CompilerStateInterface {
  StateMethods *methods;
};
class CodeGenerator {
public:
  char generatorHeader[16];
  lua_State *m_state;
  void *m_next;
  CompilerStateInterface *m_stateInterface;

protected:
  void closeFunction();
};
extern void hkbInternal_hks_CodeGenerator_removeBlockVars(void *self, unsigned int topRegister);
extern void hkbInternal_hks_CodeGenerator_appendReturn(void *self, unsigned int firstRegister, unsigned int numReturns);
extern void *hkbInternal_hks_CodeGenerator_getTopFun(void *self);
extern void *getMemory(void *s, unsigned __int64 size, int allocType);
extern void *getMemoryNoHeader(void *s, unsigned __int64 size, int allocType);
extern void hkbInternal_hks_HksDynamicVector_copyOut_hksInstruction(void *self, void *destination, unsigned __int64 destinationSize);
extern void hkbInternal_hks_HksDynamicVector_unsigned_int_256_2_copyOut(void *self, unsigned int *destination, unsigned __int64 destinationSize);
extern void hkbInternal_hks_HksDynamicVector_hkbInternal_HksObject_32_2_copyOut(void *self, void *destination, unsigned __int64 destinationSize);
extern void hkbInternal_hks_HksDynamicVector_copyOut_Method(void *self, void *destination, unsigned __int64 destinationSize);
// src: PC_PDB_2019 0x141a28e40
void CodeGenerator::closeFunction() {
  hkbInternal_hks_CodeGenerator_removeBlockVars(this, 0);
  hkbInternal_hks_CodeGenerator_appendReturn(this, 0, 0);
  FunctionGenerationState &state = *static_cast<FunctionGenerationState *>(hkbInternal_hks_CodeGenerator_getTopFun(this));
  Method *method = state.m_method = static_cast<Method *>(getMemory(m_state, sizeof(Method), ::hkbInternal::hks::Alloc_IFunction_Hdr));
  memset(&method->num_upvals, 0, sizeof(Method) - offsetof(Method, num_upvals));
  size_t debugSize = sizeof(Method::DebugInfo) + sizeof(unsigned) * size_t(state.m_debugLineNumbers.m_size) +
                     sizeof(Method::LocalInfo) * size_t(state.m_localVarsDebugInfo.m_size) +
                     sizeof(InternString *) * size_t(state.m_upvalues.m_size);
  method->m_debug = static_cast<Method::DebugInfo *>(getMemoryNoHeader(m_state, debugSize, ::hkbInternal::hks::Alloc_IFunction_DebugInfo));
  memset(method->m_debug, 0, sizeof(Method::DebugInfo));
  method->instructions.size = state.m_instructions.m_size;
  method->instructions.data = static_cast<hksInstruction *>(
      getMemoryNoHeader(m_state, method->instructions.size * sizeof(hksInstruction), 10));
  hkbInternal_hks_HksDynamicVector_copyOut_hksInstruction(&state.m_instructions, method->instructions.data, method->instructions.size);
  method->m_debug->lineInfo.size = state.m_debugLineNumbers.m_size;
  if (method->m_debug->lineInfo.size > 0) {
    method->m_debug->lineInfo.data = reinterpret_cast<unsigned *>(method->m_debug + 1);
    hkbInternal_hks_HksDynamicVector_unsigned_int_256_2_copyOut(&state.m_debugLineNumbers, method->m_debug->lineInfo.data, method->m_debug->lineInfo.size);
  }
  method->constants.size = state.m_constants.m_size;
  if (method->constants.size) {
    method->constants.data =
        static_cast<HksObject *>(getMemoryNoHeader(m_state, method->constants.size * sizeof(HksObject), 6));
    hkbInternal_hks_HksDynamicVector_hkbInternal_HksObject_32_2_copyOut(&state.m_constants, method->constants.data, method->constants.size);
  }
  unsigned children = state.m_childMethods.m_size;
  if (children) {
    method->children.data = static_cast<Method **>(getMemoryNoHeader(m_state, children * sizeof(Method *), ::hkbInternal::hks::Alloc_IFunction_Children));
    state.m_childMethods.copyOut(method->children.data);
  }
  method->children.size = children;
  method->m_debug->localInfo.size = state.m_localVarsDebugInfo.m_size;
  if (method->m_debug->localInfo.size > 0) {
    method->m_debug->localInfo.data = reinterpret_cast<Method::LocalInfo *>(
        reinterpret_cast<unsigned *>(method->m_debug + 1) + method->m_debug->lineInfo.size);
    hkbInternal_hks_HksDynamicVector_copyOut_Method(&state.m_localVarsDebugInfo, method->m_debug->localInfo.data,
                  method->m_debug->localInfo.size);
  }
  method->num_upvals = static_cast<unsigned short>(state.m_upvalues.m_size);
  method->m_debug->upvalInfo.size = state.m_upvalues.m_size;
  if (method->m_debug->upvalInfo.size > 0) {
    method->m_debug->upvalInfo.data = reinterpret_cast<InternString **>(
        reinterpret_cast<char *>(method->m_debug + 1) + method->m_debug->lineInfo.size * sizeof(unsigned) +
        method->m_debug->localInfo.size * sizeof(Method::LocalInfo));
    if (state.m_upvalues.m_bufferCurrentPlace) {
      HksDynamicVector<UpvalueDescription, 8>::Node *node = state.m_upvalues.m_firstNode;
      UpvalueDescription *it = node->m_buffer;
      for (unsigned i = 0; it;) {
        method->m_debug->upvalInfo.data[i] = it->m_name;
        if (it == node->m_buffer + 7) {
          if (node->m_nextNode) {
            node = node->m_nextNode;
            it = node->m_buffer;
            ++i;
          } else {
            it = 0;
            node = 0;
          }
        } else {
          ++it;
          ++i;
        }
        if (it == state.m_upvalues.m_bufferNextPlace)
          break;
      }
    }
  }
  method->num_params = static_cast<unsigned char>(state.m_numParams);
  method->m_flags = state.m_flags;
  method->m_debug->name = state.m_name;
  method->m_debug->line_defined = state.m_lineDefined;
  method->m_debug->last_line_defined = state.m_lastLineDefined;
  method->m_numRegisters = static_cast<unsigned short>(state.m_maxStackSize);
  method->m_debug->source = m_stateInterface->methods->source(m_stateInterface);
}
}
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_closeFunction

// @f4 0x141a291e0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:2656
namespace ns_hkbInternal_hks_CodeGenerator_fixExpressionToAnyRegister {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct ExpDescription;
struct Object2;

struct ExpDescription
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    int m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0xe88];
    unsigned int me88; // +0xe88
};

Object2* hkbInternal_hks_CodeGenerator_getTopFun(void*);
void* hkbInternal_hks_CodeGenerator_fixExpressionToNextRegister(void*, void*);
void* hkbInternal_hks_CodeGenerator_transformJumpyToRegister(void*, void*, int);
void* hkbInternal_hks_CodeGenerator_transformToRegister_hkbScriptInternal(void*, void*);
int hkbInternal_hks_CodeGenerator_hasJumps(void*, void*);

struct CodeGenerator
{
    int fixExpressionToAnyRegister(ExpDescription* exp);
};

// src: PC_PDB_2019 0x141a291e0
int CodeGenerator::fixExpressionToAnyRegister(ExpDescription* exp)
{
    hkbInternal_hks_CodeGenerator_transformToRegister_hkbScriptInternal(this, exp);
    if (exp->m0 == 0xd)
    {
        int result2 = hkbInternal_hks_CodeGenerator_hasJumps(this, exp);
        if (result2 == 0)
        {
            return exp->m8;
        }
        int value3 = exp->m8;
        Object2* result3 = hkbInternal_hks_CodeGenerator_getTopFun(this);
        if ((unsigned int)value3 >= result3->me88)
        {
            hkbInternal_hks_CodeGenerator_transformJumpyToRegister(this, exp, value3);
            return exp->m8;
        }
    }
    hkbInternal_hks_CodeGenerator_fixExpressionToNextRegister(this, exp);
    return exp->m8;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_fixExpressionToAnyRegister

// @f4 0x141a29270  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:2823
namespace ns_hkbInternal_hks_CodeGenerator_transformToRegister_hkbScriptInternal {
namespace hkbInternal {
struct lua_State;
enum HksObjectType { HKS_TYPE_NONE = -1, HKS_TYPE_STRING = 4 };
namespace hks {
class InternString;
class StructProto;
class CompilerStateInterface;
class cclosure;
class HksClosure;
class UserData;
class HashTable;
class StructInst;
} // namespace hks
// src: PC_PDB_2019 hkbInternal::HksValue
union HksValue {
    hks::cclosure *cClosure;
    hks::HksClosure *closure;
    hks::UserData *userData;
    hks::HashTable *table;
    hks::StructInst *tstruct;
    hks::InternString *str;
    lua_State *thread;
    void *ptr;
    float number;
    unsigned int native;
    int boolean;
};
// src: PC_PDB_2019 hkbInternal::HksObject
struct HksObject {
    unsigned int t;
    HksValue v;
};
// src: PC_PDB_2019 hkbInternal::HksCompilerSettings
struct HksCompilerSettings {
    enum BytecodeSharingFormat { SharingDefault };
    enum IntLiteralOptions { IntLiteralsDefault };
    int m_emitStructCode;
    const char **m_stripNames;
    int m_emitGlobalMemoization;
    int _m_isHksGlobalMemoTestingMode;
    BytecodeSharingFormat m_bytecodeSharingFormat;
    IntLiteralOptions m_enableIntLiterals;
    void (*m_debugMap)();
};
namespace hks {
// Numeric opcode names describe the emitted operation; their values follow the executable.
enum Opcode {
    OP_GETGLOBAL = 6,
    OP_GETTABLE = 12,
    OP_GETUPVAL = 38,
    OP_DATA = 76,
    OP_GETSLOT = 84,
    OP_GETSLOTCHAIN = 85,
    OP_GETGLOBAL_MEMO = 91
};
enum StructSlotType { SLOT_DEFAULT };
// src: PC_PDB_2019 hkbInternal::hks::StructSlot
class StructSlot {
  public:
    InternString *m_name;
    unsigned short m_protoIndex;
    unsigned char m_type;
    StructSlotType m_specialSlot;
    unsigned char m_slotIndex;
    unsigned char m_slotPosIndex;
};
// src: PC_PDB_2019 hkbInternal::hks::HksStaticVector
// The current position points at the last occupied element, before the buffer when empty.
template <class T, unsigned int Capacity> class HksStaticVector {
    unsigned __int64 m_dataStorage[(sizeof(T) * Capacity + 7) / 8];
    T *m_data;
    T *m_currentPosition;

  public:
    HksStaticVector()
        : m_data(reinterpret_cast<T *>(m_dataStorage)), m_currentPosition(m_data - 1) {}
    unsigned int getSize() const {
        return static_cast<unsigned int>(m_currentPosition - m_data) + 1;
    }
    const T &operator[](unsigned int index) const { return m_data[index]; }
};
// src: PC_PDB_2019 hkbInternal::hks::CodeGenerator
class CodeGenerator {
  public:
    // Expression kind names are inferred from the corresponding operations.
    enum ExpressionKind {
        EXP_LOCAL = 6,
        EXP_UPVALUE = 7,
        EXP_GLOBAL = 8,
        EXP_INDEXED_STRUCT = 9,
        EXP_INDEXED = 10,
        EXP_JUMP = 11,
        EXP_RELOCATABLE = 12,
        EXP_REGISTER = 13,
        EXP_CALL = 14,
        EXP_CALL_SECOND = 15,
        EXP_VARARG = 16
    };
    enum StructChainResult { CHAIN_RESOLVED = 0, CHAIN_FALLBACK = 1, CHAIN_UNREADABLE = 2 };
    // src: PC_PDB_2019 hkbInternal::hks::CodeGenerator::StructResolutionChain
    class StructResolutionChain {
      public:
        struct Entry {
            const StructProto *m_proto;
            const StructSlot *m_slot;
            int m_isAbortOnNil;
        };
        int m_isConsistentTypes;
        HksObjectType m_resultType;
        const StructProto *m_resultProto;
        HksStaticVector<Entry, 15> m_chain;
        StructResolutionChain()
            : m_isConsistentTypes(1), m_resultType(HKS_TYPE_NONE), m_resultProto(0) {}
    };
    // src: PC_PDB_2019 hkbInternal::hks::CodeGenerator::ExpDescription
    class ExpDescription {
      public:
        ExpressionKind m_kind;
        // The indexed payload names are inferred; its known field offsets are retained.
        union Data {
            int instruction;
            unsigned int registerIndex;
            struct Indexed {
                unsigned int tableRegister;
                unsigned int keyRegister;
                const StructProto *proto;
                HksObject key;
            } indexed;
            unsigned __int64 storage[6];
        } m_data;
        int m_trueExitsJumpList;
        int m_falseExitsJumpList;
        HksStaticVector<unsigned char, 16> m_structLookupChain;
        HksObjectType m_inferredType;
        const StructProto *m_inferredProto;
        HksObject getStructIndex() const { return m_data.indexed.key; }
    };

  protected:
    unsigned char m_parseAcceptorAndOperatorBases[16];
    lua_State *m_state;
    CodeGenerator *m_next;
    CompilerStateInterface *m_stateInterface;
    HksCompilerSettings m_settings;
    // Unused constructor/name/function stacks and remaining state retain their original extent.
    unsigned char m_remainingState[37584];
    unsigned int appendCodeABC(Opcode opcode, int a, int b, int c);
    unsigned int appendCodeABx(Opcode opcode, int a, unsigned int bx);
    StructChainResult resolveStructRead(const StructProto *proto, InternString *name,
                                        StructResolutionChain &chain, int allowNil);
    void signalSlotUnreadable(const StructProto *proto, InternString *name);
    unsigned int resolveMemoSlot(unsigned int global);
    void freeTempRegister(unsigned int reg);
    void setOneReturn(ExpDescription &exp);
    void transformToRegister(ExpDescription &exp);
};

// src: PC_PDB_2019 0x141a29270
void CodeGenerator::transformToRegister(ExpDescription &exp) {
    switch (exp.m_kind) {
    case EXP_LOCAL:
        exp.m_kind = EXP_REGISTER;
        break;
    case EXP_UPVALUE:
        exp.m_data.instruction = appendCodeABC(OP_GETUPVAL, 0, exp.m_data.registerIndex, 0);
        exp.m_kind = EXP_RELOCATABLE;
        break;
    case EXP_GLOBAL:
        if (!m_settings._m_isHksGlobalMemoTestingMode) {
            unsigned int global = exp.m_data.registerIndex;
            exp.m_data.instruction = appendCodeABx(
                m_settings.m_emitGlobalMemoization ? OP_GETGLOBAL_MEMO : OP_GETGLOBAL, 0, global);
            appendCodeABx(OP_DATA, 20, resolveMemoSlot(global));
        } else {
            exp.m_data.instruction = appendCodeABx(OP_GETGLOBAL, 0, exp.m_data.registerIndex);
        }
        exp.m_kind = EXP_RELOCATABLE;
        break;
    case EXP_INDEXED_STRUCT: {
        freeTempRegister(exp.m_data.indexed.tableRegister);
        freeTempRegister(exp.m_data.indexed.keyRegister);
        HksObject index = exp.getStructIndex();
        if ((index.t & 15) == HKS_TYPE_STRING) {
            StructResolutionChain chain;
            StructChainResult result =
                resolveStructRead(exp.m_data.indexed.proto, index.v.str, chain, 1);
            if (result == CHAIN_RESOLVED) {
                if (chain.m_chain.getSize() == 1) {
                    exp.m_data.instruction =
                        appendCodeABC(OP_GETSLOT, 0, exp.m_data.indexed.tableRegister,
                                      chain.m_chain[0].m_slot->m_slotPosIndex);
                } else {
                    exp.m_data.instruction =
                        appendCodeABC(OP_GETSLOTCHAIN, 0, exp.m_data.indexed.tableRegister,
                                      chain.m_chain.getSize() / 3);
                    for (unsigned int i = 0; i / 3 < chain.m_chain.getSize() / 3; i += 3) {
                        unsigned int lastSlot = chain.m_chain[i + 2].m_slot->m_slotPosIndex;
                        unsigned int firstSlot = 0;
                        if (chain.m_chain[i].m_slot)
                            firstSlot = chain.m_chain[i].m_slot->m_slotPosIndex;
                        appendCodeABx(OP_DATA, firstSlot, lastSlot);
                    }
                    appendCodeABx(OP_DATA,
                                  chain.m_chain[chain.m_chain.getSize() - 1].m_slot->m_slotPosIndex,
                                  0);
                }
            } else if (result == CHAIN_UNREADABLE) {
                signalSlotUnreadable(exp.m_data.indexed.proto, index.v.str);
            } else {
                exp.m_data.instruction =
                    appendCodeABC(OP_GETTABLE, 0, exp.m_data.indexed.tableRegister,
                                  exp.m_data.indexed.keyRegister);
                appendCodeABx(OP_DATA, 0, 0);
                appendCodeABx(OP_DATA, 0, 0);
            }
        } else {
            exp.m_data.instruction = appendCodeABC(OP_GETTABLE, 0, exp.m_data.indexed.tableRegister,
                                                   exp.m_data.indexed.keyRegister);
            appendCodeABx(OP_DATA, 0, 0);
            appendCodeABx(OP_DATA, 0, 0);
        }
        exp.m_kind = EXP_RELOCATABLE;
    } break;
    case EXP_INDEXED:
        freeTempRegister(exp.m_data.indexed.keyRegister);
        freeTempRegister(exp.m_data.indexed.tableRegister);
        exp.m_data.instruction = appendCodeABC(OP_GETTABLE, 0, exp.m_data.indexed.tableRegister,
                                               exp.m_data.indexed.keyRegister);
        appendCodeABx(OP_DATA, 0, 0);
        appendCodeABx(OP_DATA, 0, 0);
        exp.m_kind = EXP_RELOCATABLE;
        break;
    case EXP_CALL:
    case EXP_CALL_SECOND:
    case EXP_VARARG:
        setOneReturn(exp);
        break;
    default:
        break;
    }
}
static_assert(sizeof(HksObject) == 16, "object layout");
static_assert(sizeof(StructSlot) == 24, "slot layout");
static_assert(sizeof(CodeGenerator::StructResolutionChain) == 392, "chain layout");
static_assert(sizeof(CodeGenerator::ExpDescription) == 112, "expression layout");
static_assert(sizeof(CodeGenerator) == 37664, "generator layout");
} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_CodeGenerator_transformToRegister_hkbScriptInternal

// @f4 0x141a29680  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:2950
namespace ns_hkbInternal_hks_CodeGenerator_transformToRegister_uint {
// src: PC_PDB_2019 0x141a29680 hkbInternal::hks::CodeGenerator::transformToRegister
namespace hkbInternal {
namespace hks {
struct ExpDescription {
  int m_kind; int pad4;
  union { unsigned int m_data; float m_number; };
};
struct CodeGenerator { char pad[1]; };
unsigned int& hkbInternal_hks_CodeGenerator_getTopFunInst(CodeGenerator* cg, unsigned int pc);                 // getTopFunInst
unsigned int hkbInternal_hks_CodeGenerator_appendCodeABC(CodeGenerator* cg, int op, int a, int b, int c);      // appendCodeABC
unsigned int hkbInternal_hks_CodeGenerator_appendCodeABx(CodeGenerator* cg, int op, int a, unsigned int bx);   // appendCodeABx
void hkbInternal_hks_CodeGenerator_appendCodeNIL(CodeGenerator* cg, unsigned int from, unsigned int n);        // appendCodeNIL
unsigned int hkbInternal_hks_CodeGenerator_resolveConstant_float(CodeGenerator* cg, float n);                          // resolveConstant
void hkbInternal_hks_CodeGenerator_transformToRegister_hkbScriptInternal(CodeGenerator* cg, ExpDescription& e);                        // transformToRegister
void hkbInternal_hks_CodeGenerator_transformToRegister_uint(CodeGenerator* self, ExpDescription& exp, unsigned int reg)
{
  hkbInternal_hks_CodeGenerator_transformToRegister_hkbScriptInternal(self, exp);
  switch (exp.m_kind) {
  case 1:
    hkbInternal_hks_CodeGenerator_appendCodeNIL(self, reg, 1);
    break;
  case 2:
  case 3:
    hkbInternal_hks_CodeGenerator_appendCodeABC(self, ::hkbInternal::hks::HKS_OPCODE_LOADBOOL, reg, exp.m_kind == 2, 0);
    break;
  case 4:
    hkbInternal_hks_CodeGenerator_appendCodeABx(self, ::hkbInternal::hks::HKS_OPCODE_LOADK, reg, exp.m_data);
    break;
  case 5:
    hkbInternal_hks_CodeGenerator_appendCodeABx(self, ::hkbInternal::hks::HKS_OPCODE_LOADK, reg, hkbInternal_hks_CodeGenerator_resolveConstant_float(self, exp.m_number));
    break;
  case 12:
    *(unsigned char*)&hkbInternal_hks_CodeGenerator_getTopFunInst(self, exp.m_data) = (unsigned char)reg;
    break;
  case 13:
  case 16:
    if (reg != exp.m_data)
      hkbInternal_hks_CodeGenerator_appendCodeABC(self, ::hkbInternal::hks::HKS_OPCODE_MOVE, reg, exp.m_data, 0);
    break;
  default:
    return;
  }
  exp.m_data = reg;
  exp.m_kind = 13;
}
}
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_transformToRegister_uint

// @f4 0x141a297a0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:2813
extern uint64_t hkbInternal_hks_CodeGenerator_getTopFun(uint64_t);
extern void hkbInternal_hks_CodeGenerator_growStack(uint64_t, uint64_t);
extern void hkbInternal_hks_CodeGenerator_transformToRegister_uint(uint64_t, uint64_t, uint32_t);

void hkbInternal_hks_CodeGenerator_transformToAnyRegister(uint64_t self,int *exp)
{
  int64_t topFun;

  if (*exp != 0xd) {
    hkbInternal_hks_CodeGenerator_growStack((uint64_t)(self), (uint64_t)(1));
    topFun = hkbInternal_hks_CodeGenerator_getTopFun((uint64_t)(self));
    hkbInternal_hks_CodeGenerator_transformToRegister_uint((uint64_t)(self), (uint64_t)(exp), (uint32_t)(*(int *)(topFun + 0xc44) + -1));
  }
  return;
}

// @f4 0x141a297f0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:2768
namespace ns_hkbInternal_hks_CodeGenerator_freeTempRegister {
struct CodeGenerator
{
    uint8_t unk00[0xc44];
    int32_t counter;
    uint8_t unk1[0x240];
    uint32_t limit;
    void freeTempRegister(uint32_t index);
};

CodeGenerator* hkbInternal_hks_CodeGenerator_getTopFun(CodeGenerator* target);

void CodeGenerator::freeTempRegister(uint32_t reg)
{
    if (reg & 0x100)
        return;
    CodeGenerator* state = hkbInternal_hks_CodeGenerator_getTopFun(this);
    if (reg < state->limit)
        return;
    state = hkbInternal_hks_CodeGenerator_getTopFun(this);
    --state->counter;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_freeTempRegister

// @f4 0x141a29840  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:2778
namespace ns_hkbInternal_hks_CodeGenerator_freeExpressionTemporary {
// The Havok script compiler's expression description and code generator; the shared headers do not carry them yet.
namespace hkbInternal
{
namespace hks
{
class ExpDescription
{
public:
    uint32_t m_type;      // 0x00
    uint8_t m_unused04[4];// 0x04
    uint32_t m_register;  // 0x08
};

class CodeGenerator
{
protected:
    void freeTempRegister(uint32_t reg);
    void freeExpressionTemporary(ExpDescription& exp);
};
}
}

// src: PC_PDB_2019 0x141a29840
void hkbInternal::hks::CodeGenerator::freeExpressionTemporary(hkbInternal::hks::ExpDescription& exp)
{
    if (exp.m_type == 13)
        freeTempRegister(exp.m_register);
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_freeExpressionTemporary

// @f4 0x141a29860  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:2789
namespace ns_hkbInternal_hks_CodeGenerator_setOneReturn {
namespace hkbInternal
{
    namespace hks
    {
        unsigned int SET_INSN_ARGB(unsigned int insn, unsigned int b);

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
                EXP_NONRELOC = 12,
                EXP_VCALL = 13,
                EXP_VCALLOPEN = 14,
                EXP_VVARARGOPEN = 15
            };

            class ExpDescription
            {
            public:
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
                char m_structLookupChain[0x20];
                int m_inferredType;
                const void* m_inferredProto;
            };

        protected:
            unsigned int& getTopFunInst(unsigned int index) const;
            void setOneReturn(ExpDescription& exp);
        };

        // src: PC_PDB_2019 0x141a29860
        void CodeGenerator::setOneReturn(ExpDescription& exp)
        {
            if (exp.m_kind == EXP_VCALLOPEN)
            {
                exp.m_kind = EXP_VCALL;
                const unsigned int insn = getTopFunInst(exp.m_data.m_s.m_info);
                exp.m_data.m_s.m_info = reinterpret_cast<const unsigned short&>(insn) & 0xff;
            }
            else if (exp.m_kind == EXP_VVARARGOPEN)
            {
                int* __restrict infoPtr = &exp.m_data.m_s.m_info;
                unsigned int index = (unsigned int)*infoPtr;
                unsigned int* first = &getTopFunInst(index);
                unsigned int* second = &getTopFunInst((unsigned int)*infoPtr);
                *second = SET_INSN_ARGB(*first, 2);
                exp.m_kind = EXP_NONRELOC;
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_setOneReturn

// @f4 0x141a298f0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:2990
namespace ns_hkbInternal_hks_CodeGenerator_checkStackGrownBy {
struct FunctionGenerationState;

FunctionGenerationState* hkbInternal_hks_CodeGenerator_getTopFun(void* self);
void hkbInternal_hks_CodeGenerator_signalError_hkbScriptInternal(void* self, const char* message);
extern const char str_Function_or_expression_requires_too_many[];

namespace hkbInternal {
namespace hks {

struct CodeGenerator
{
    unsigned int checkStackGrownBy(unsigned int amount);
};

}

}

// src: PC_PDB_2019 0x141a298f0
unsigned int hkbInternal::hks::CodeGenerator::checkStackGrownBy(unsigned int count)
{
    unsigned int grown = count + *(unsigned int*)((char*)hkbInternal_hks_CodeGenerator_getTopFun(this) + 0xc44);
    if (grown > *(unsigned int*)((char*)hkbInternal_hks_CodeGenerator_getTopFun(this) + 0xc48))
    {
        if (grown >= 0xc8)
            hkbInternal_hks_CodeGenerator_signalError_hkbScriptInternal(this, str_Function_or_expression_requires_too_many);
        *(unsigned int*)((char*)hkbInternal_hks_CodeGenerator_getTopFun(this) + 0xc48) = grown;
    }
    return grown;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_checkStackGrownBy

// @f4 0x141a29960  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:2082
namespace ns_hkbInternal_hks_CodeGenerator_emitPrefixCode {
namespace hkbInternal { namespace hks {

enum Opcode
{
    OP_UNM = 0x35,
    OP_UNM2 = 0x37
};

class CodeGenerator
{
public:
    class ExpDescription
    {
    public:
        ExpDescription() throw()
            : kind(5), nameIndex(-1), pInlineEnd(&inlineBuffer[0]), pInlineBegin(&inlineBuffer[-1]),
              flags(3), extra(0)
        {
            numberValue = 0.0f;
        }

        int kind;                       // 0x00
        int pad04;
        float numberValue;              // 0x08
        char pad0c[0x38 - 0x0c];
        int64_t nameIndex;              // 0x38
        char inlineBuffer[0x10];        // 0x40
        char* pInlineEnd;               // 0x50
        char* pInlineBegin;             // 0x58
        int flags;                      // 0x60
        int64_t extra;                  // 0x68
    };


protected:
    ExpDescription& getTopExp() const throw();
    unsigned int fixExpressionToAnyRegister(ExpDescription& e) throw();
    int isNumeralExpression(const ExpDescription& e) const throw();
    void emitLogicalNot(ExpDescription& e) throw();
    void emithArithmethics(Opcode op, ExpDescription& a, ExpDescription& b) throw();
    void emitPrefixCode(unsigned int op);
};

// src: PC_PDB_2019 0x141a29960
void CodeGenerator::emitPrefixCode(unsigned int op)
{
    ExpDescription tmp;
    ExpDescription& top = getTopExp();
    switch (op)
    {
    case 0:
        if (!isNumeralExpression(top))
        {
            fixExpressionToAnyRegister(top);
            top.flags = -1;
        }
        emithArithmethics(OP_UNM, top, tmp);
        break;
    case 1:
        emitLogicalNot(top);
        break;
    case 2:
        fixExpressionToAnyRegister(top);
        emithArithmethics(OP_UNM2, top, tmp);
        break;
    }
}

}}
}   // namespace ns_hkbInternal_hks_CodeGenerator_emitPrefixCode

// @f4 0x141a29a40  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1959
namespace ns_hkbInternal_hks_CodeGenerator_emitInfixCode {
// src: PC_PDB_2019 0x141a29a40
// Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp: prepares the left operand of a binary operator before the
// right one is parsed (the Lua compiler's luaK_infix).

namespace hkbInternal
{
    // src: PC_PDB_2019 (hkbInternal::HksObjectType)
    enum HksObjectType
    {
        TANY = -2,
        TNONE = -1,
        TNIL = 0,
        TBOOLEAN = 1,
        TLIGHTUSERDATA = 2,
        TNUMBER = 3
    };

namespace hks
{
    // src: PC_PDB_2019 (hkbInternal::hks::BinOperatorEnum), operator order of the Lua parser
    enum BinOperator
    {
        OPR_ADD,
        OPR_SUB,
        OPR_MUL,
        OPR_DIV,
        OPR_MOD,
        OPR_POW,
        OPR_CONCAT,
        OPR_NE,
        OPR_EQ,
        OPR_LT,
        OPR_LE,
        OPR_GT,
        OPR_GE,
        OPR_AND,
        OPR_OR
    };

    class CodeGenerator
    {
    public:
        class ExpDescription
        {
        public:
            int m_kind;                     // 0x00
            union
            {
                double m_numberValue;
                unsigned char m_bytes[0x30];
            } m_data;                       // 0x08
            int m_trueExitsJumpList;        // 0x38
            int m_falseExitsJumpList;       // 0x3c
            unsigned char m_structLookupChain[0x20]; // 0x40
            HksObjectType m_inferredType;   // 0x60
        };

        void emitInfixCode(unsigned int op, ExpDescription& exp);

    protected:
        void fixExpressionToNextRegister(ExpDescription& exp);
        unsigned int transformExpressionToRK(ExpDescription& exp);
        int isNumeralExpression(const ExpDescription& exp) const;
        void emitGoIfTrue(ExpDescription& exp);
        void emitGoIfFalse(ExpDescription& exp);
    };

    void CodeGenerator::emitInfixCode(unsigned int op, ExpDescription& exp)
    {
        switch (op)
        {
        case OPR_AND:
            emitGoIfTrue(exp);
            break;
        case OPR_OR:
            emitGoIfFalse(exp);
            break;
        case OPR_CONCAT:
            fixExpressionToNextRegister(exp);
            break;
        case OPR_ADD:
        case OPR_SUB:
        case OPR_MUL:
        case OPR_DIV:
        case OPR_MOD:
        case OPR_POW:
            if (!isNumeralExpression(exp))
            {
                transformExpressionToRK(exp);
                if (exp.m_inferredType != TNUMBER)
                {
                    exp.m_inferredType = TNONE;
                }
            }
            break;
        default:
            transformExpressionToRK(exp);
            exp.m_inferredType = TNONE;
            break;
        }
    }
}
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_emitInfixCode

// @f4 0x141a29af0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1996
namespace ns_hkbInternal_hks_CodeGenerator_emitPostfixCode {
namespace hkbInternal
{
    enum HksObjectType
    {
        TNONE = -1,
        TSTRING = 4,
        TSTRUCT = 12
    };

    struct HksObject
    {
        int m_type;
        unsigned __int64 m_value;
    };

    struct hksInstruction
    {
        unsigned int code;
    };

    namespace hks
    {
        struct StructProto;

        enum Opcode
        {
            OP_EQ = 4,
            OP_ADD = 0x28,
            OP_SUB = 0x2a,
            OP_MUL = 0x2c,
            OP_DIV = 0x2e,
            OP_MOD = 0x30,
            OP_POW = 0x32,
            OP_LT = 0x38,
            OP_LE = 0x3a,
            OP_CONCAT = 0x3c
        };

        template <typename T, int N>
        class HksStaticVector
        {
        public:
            unsigned __int64 m_dataStorage[2];
            T* m_data;
            T* m_currentPosition;
        };

        template <class T, int N, int G>
        class HksDynamicVector
        {
        public:
            T& operator[](unsigned int index) const;
        };

        class CodeGenerator
        {
        public:
            enum ExpressionKind
            {
                VRELOCABLE = 12
            };

            class ExpDescription
            {
            public:
                ExpDescription& operator=(const ExpDescription& other);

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

            class FunctionGenerationState
            {
            public:
                // Fields before the instruction vector are not used by this function.
                unsigned char m_unknown000[0x3a8];
                HksDynamicVector<hksInstruction, 256, 2> m_instructions;
            };

        protected:
            FunctionGenerationState& getTopFun() const;
            void fixExpressionToNextRegister(ExpDescription& e);
            void resolveExpressionToValue(ExpDescription& e);
            void transformToRegister(ExpDescription& e);
            void freeExpressionTemporary(ExpDescription& e);
            void emitBooleanCode(Opcode op, int cond, ExpDescription& e1, ExpDescription& e2);
            void emithArithmethics(Opcode op, ExpDescription& e1, ExpDescription& e2);
            void concatJumpLists(int& list, int other);
            void emitPostfixCode(unsigned int op, ExpDescription& e1, ExpDescription& e2);
        };

        unsigned int SET_INSN_ARGB(unsigned int instruction, unsigned int b);
    }
}

// src: PC_PDB_2019 0x141a29af0
void hkbInternal::hks::CodeGenerator::emitPostfixCode(unsigned int op, ExpDescription& e1, ExpDescription& e2)
{
    struct InferredType { HksObjectType m_type; };
    struct InferredProto { const StructProto* m_proto; };
    InferredType inferredType;
    InferredProto inferredProto;
    switch (op)
    {
    case 13:
        inferredType.m_type = TNONE;
        inferredProto.m_proto = 0;
        if (e1.m_inferredType == e2.m_inferredType
            && (e1.m_inferredType != TSTRUCT || e1.m_inferredProto == e2.m_inferredProto))
        {
            inferredProto.m_proto = e1.m_inferredProto;
            inferredType.m_type = e1.m_inferredType;
        }
        transformToRegister(e2);
        concatJumpLists(e2.m_falseExitsJumpList, e1.m_falseExitsJumpList);
        e1 = e2;
        e1.m_inferredType = inferredType.m_type;
        e1.m_inferredProto = inferredProto.m_proto;
        break;
    case 14:
        inferredType.m_type = TNONE;
        inferredProto.m_proto = 0;
        if (e1.m_inferredType == e2.m_inferredType
            && (e1.m_inferredType != TSTRUCT || e1.m_inferredProto == e2.m_inferredProto))
        {
            inferredProto.m_proto = e1.m_inferredProto;
            inferredType.m_type = e1.m_inferredType;
        }
        transformToRegister(e2);
        concatJumpLists(e2.m_trueExitsJumpList, e1.m_trueExitsJumpList);
        e1 = e2;
        e1.m_inferredType = inferredType.m_type;
        e1.m_inferredProto = inferredProto.m_proto;
        break;
    case 6:
        resolveExpressionToValue(e2);
        if (e2.m_kind == VRELOCABLE
            && (unsigned char)((getTopFun().m_instructions[e2.m_data.d.m_info].code >> 25) & 0x7f) == OP_CONCAT)
        {
            freeExpressionTemporary(e1);
            getTopFun().m_instructions[e2.m_data.d.m_info].code =
                SET_INSN_ARGB(getTopFun().m_instructions[e2.m_data.d.m_info].code, e1.m_data.d.m_info);
            e1.m_kind = VRELOCABLE;
            e1.m_data.d.m_info = e2.m_data.d.m_info;
        }
        else
        {
            fixExpressionToNextRegister(e2);
            emithArithmethics(OP_CONCAT, e1, e2);
        }
        if (e1.m_inferredType == TSTRING && e2.m_inferredType == TSTRING)
            inferredType.m_type = TSTRING;
        else
            inferredType.m_type = TNONE;
        e1.m_inferredType = inferredType.m_type;
        break;
    case 0:
        emithArithmethics(OP_ADD, e1, e2);
        break;
    case 1:
        emithArithmethics(OP_SUB, e1, e2);
        break;
    case 2:
        emithArithmethics(OP_MUL, e1, e2);
        break;
    case 3:
        emithArithmethics(OP_DIV, e1, e2);
        break;
    case 4:
        emithArithmethics(OP_MOD, e1, e2);
        break;
    case 5:
        emithArithmethics(OP_POW, e1, e2);
        break;
    case 8:
        emitBooleanCode(OP_EQ, 1, e1, e2);
        break;
    case 7:
        emitBooleanCode(OP_EQ, 0, e1, e2);
        break;
    case 9:
        emitBooleanCode(OP_LT, 1, e1, e2);
        break;
    case 10:
        emitBooleanCode(OP_LE, 1, e1, e2);
        break;
    case 11:
        emitBooleanCode(OP_LT, 0, e1, e2);
        break;
    case 12:
        emitBooleanCode(OP_LE, 0, e1, e2);
        break;
    }
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_emitPostfixCode

// @f4 0x141a29dc0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:2109
namespace ns_hkbInternal_hks_CodeGenerator_isNumeralExpression {
struct ExpDescription;

struct ExpDescription
{
    int m0; // +0x0
    uint8_t pad4[0x34];
    int m38; // +0x38
    int m3c; // +0x3c
};


int hkbInternal_hks_CodeGenerator_isNumeralExpression(void* apArg1, ExpDescription* exp)
{
    if (exp->m0 == 5)
    {
        if (exp->m38 == -1)
        {
            if (exp->m3c == -1)
            {
                return 1;
            }
        }
    }
    return 0;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_isNumeralExpression

// @f4 0x141a29de0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:2115
namespace ns_hkbInternal_hks_CodeGenerator_emitLogicalNot {
namespace hkbInternal
{
	namespace hks
	{
		enum Opcode { OP_NOT = 0x36 };

		class CodeGenerator
		{
		public:
			enum ExpKind
			{
				EXP_NIL = 1,
				EXP_TRUE = 2,
				EXP_FALSE = 3,
				EXP_CONSTANT = 4,
				EXP_NUMBER = 5,
				EXP_JUMP = 11,
				EXP_RELOCATABLE = 12,
				EXP_NONRELOCATABLE = 13
			};

			class ExpDescription
			{
			public:
				ExpKind k;          // 00
				uint32_t pad04;     // 04
				int info;           // 08
				uint8_t unk0C[0x2C];
				int t;              // 38
				int f;              // 3C
				uint8_t unk40[0x20];
				int isConstant;     // 60
			};

			void emitLogicalNot(ExpDescription& exp);

		protected:
			void transformToRegister(ExpDescription& exp);
			void invertJump(ExpDescription& exp);
			void transformToAnyRegister(ExpDescription& exp);
			void freeExpressionTemporary(ExpDescription& exp);
			unsigned appendCodeABC(Opcode op, int a, int b, int c);
			void removeTestValues(int list);
		};

		// src: PC_PDB_2019 0x141a29de0
		void CodeGenerator::emitLogicalNot(ExpDescription& exp)
		{
			transformToRegister(exp);
			switch (exp.k) {
			case EXP_NIL:
			case EXP_FALSE:
				exp.k = EXP_TRUE;
				exp.isConstant = 1;
				break;
			case EXP_TRUE:
			case EXP_CONSTANT:
			case EXP_NUMBER:
				exp.k = EXP_FALSE;
				exp.isConstant = 1;
				break;
			case EXP_JUMP:
				invertJump(exp);
				break;
			case EXP_RELOCATABLE:
			case EXP_NONRELOCATABLE:
				transformToAnyRegister(exp);
				freeExpressionTemporary(exp);
				exp.info = appendCodeABC(OP_NOT, 0, exp.info, 0);
				exp.k = EXP_RELOCATABLE;
				exp.isConstant = 1;
				break;
			default:
				break;
			}
			const int temp = exp.t;
			exp.t = exp.f;
			exp.f = temp;
			removeTestValues(exp.f);
			removeTestValues(exp.t);
		}
	}
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_emitLogicalNot

// @f4 0x141a29ee0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:2161
namespace ns_hkbInternal_hks_CodeGenerator_emitBooleanCode {
namespace hkbInternal { namespace hks {

enum Opcode
{
    OP_DUMMY
};

class CodeGenerator
{
public:
    class ExpDescription
    {
    public:
        int kind;                       // 0x00
        int pad04;
        unsigned int dataIndex;         // 0x08
        char pad0c[0x60 - 0x0c];
        int inferredType;               // 0x60
    };

protected:
    unsigned int transformExpressionToRK(ExpDescription& e) throw();
    void freeExpressionTemporary(ExpDescription& e) throw();
    unsigned int emitBooleanJmp(Opcode op, int condition, unsigned int a, int b) throw();
    void emitBooleanCode(Opcode op, int condition, ExpDescription& e1, ExpDescription& e2);
};

// src: PC_PDB_2019 0x141a29ee0
void CodeGenerator::emitBooleanCode(Opcode op, int condition, ExpDescription& e1, ExpDescription& e2)
{
    unsigned int rk1 = transformExpressionToRK(e1);
    unsigned int rk2 = transformExpressionToRK(e2);
    freeExpressionTemporary(e2);
    freeExpressionTemporary(e1);
    if (condition == 0 && (unsigned int)(op - 4) > 1)
    {
        unsigned int t = rk1;
        rk1 = rk2;
        rk2 = t;
        condition = 1;
    }
    e1.dataIndex = emitBooleanJmp(op, condition, rk1, rk2);
    e1.kind = 0xb;
    e1.inferredType = 1;
}

}}
}   // namespace ns_hkbInternal_hks_CodeGenerator_emitBooleanCode

// @f4 0x141a29fa0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:2185
namespace ns_hkbInternal_hks_CodeGenerator_emitBooleanJmp {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

void hkbInternal_hks_CodeGenerator_appendCodeABC(void*, void*, void*, void*, int);
void hkbInternal_hks_CodeGenerator_appendCodeJump(void*);

struct CodeGenerator
{
    void emitBooleanJmp(void* op, void* a, void* b, int c);
};

// src: PC_PDB_2019 0x141a29fa0
void CodeGenerator::emitBooleanJmp(void* op, void* a, void* b, int c)
{
    hkbInternal_hks_CodeGenerator_appendCodeABC(this, op, a, b, c);
    hkbInternal_hks_CodeGenerator_appendCodeJump(this);
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_emitBooleanJmp

// @f4 0x141a29fd0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:2192
namespace ns_hkbInternal_hks_CodeGenerator_appendCodeJump {
struct Target;

struct State
{
    uint8_t unk00[0xc40];
    uint32_t unkc40;
};
Target* hkbInternal_hks_CodeGenerator_getTopFun(Target*);
uint32_t hkbInternal_hks_CodeGenerator_appendCodeAsBx(void* object, uint32_t count, uint32_t flags, int index);
void hkbInternal_hks_CodeGenerator_concatJumpLists(void* object, uint32_t* result, uint32_t previous);

uint32_t hkbInternal_hks_CodeGenerator_appendCodeJump(void* object)
{
    uint32_t previous = reinterpret_cast<State*>(hkbInternal_hks_CodeGenerator_getTopFun(reinterpret_cast<Target*>(object)))->unkc40;
    reinterpret_cast<State*>(hkbInternal_hks_CodeGenerator_getTopFun(reinterpret_cast<Target*>(object)))->unkc40 = 0xffffffffu;
    uint32_t j = hkbInternal_hks_CodeGenerator_appendCodeAsBx(object, hkbInternal::hks::HKS_OPCODE_JMP, 0, -1);
    hkbInternal_hks_CodeGenerator_concatJumpLists(object, &j, previous);
    return j;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_appendCodeJump

// @f4 0x141a2a040  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:2243
namespace ns_hkbInternal_hks_CodeGenerator_emithArithmethics {
namespace hkbInternal {
namespace hks {

enum Opcode { OP_ADD = 0x28, OP_SUB = 0x2a, OP_MUL = 0x2c, OP_DIV = 0x2e, OP_MOD = 0x30, OP_POW = 0x32,
              OP_UNM = 0x35, OP_LEN = 0x37, OP_CONCAT = 0x3c };

class CodeGenerator {
public:
    enum ExpressionKind { EXP_RELOCATABLE = 12 };

    class ExpDescription {
    public:
        ExpressionKind m_kind;
        int pad04;
        int m_info;
        uint8_t pad0c[0x60 - 0x0c];
        int m_inferredType;
    };

protected:
    void emithArithmethics(Opcode op, ExpDescription& e1, ExpDescription& e2);
    int constantFold(Opcode op, ExpDescription& e1, ExpDescription& e2);
    unsigned int transformExpressionToRK(ExpDescription& e);
    void freeExpressionTemporary(ExpDescription& e);
    unsigned int appendCodeABC(Opcode op, int a, int b, int c);
};

static const int TYPE_UNKNOWN = -1;
static const int TYPE_NUMBER = 3;
static const int TYPE_STRING = 4;
static const int TYPE_ANY = 13;

// src: PC_PDB_2019 0x141a2a040
void CodeGenerator::emithArithmethics(Opcode op, ExpDescription& e1, ExpDescription& e2)
{
    if (constantFold(op, e1, e2))
        return;

    unsigned int rkLeft;
    if ((op != OP_UNM) && (op != OP_LEN))
        rkLeft = transformExpressionToRK(e2);
    else
        rkLeft = 0;
    unsigned int rkRight = transformExpressionToRK(e1);
    if (rkRight > rkLeft) {
        freeExpressionTemporary(e1);
        freeExpressionTemporary(e2);
    } else {
        freeExpressionTemporary(e2);
        freeExpressionTemporary(e1);
    }
    e1.m_info = appendCodeABC(op, 0, rkRight, rkLeft);
    e1.m_kind = EXP_RELOCATABLE;

    switch (op) {
    case OP_ADD: case OP_SUB: case OP_MUL: case OP_DIV: case OP_MOD: case OP_POW: case OP_UNM:
        if (e1.m_inferredType != e2.m_inferredType || e1.m_inferredType != TYPE_NUMBER)
            e1.m_inferredType = TYPE_UNKNOWN;
        break;
    case OP_CONCAT:
        e1.m_inferredType = ((unsigned)(e1.m_inferredType - 3) <= 1 && (unsigned)(e2.m_inferredType - 3) <= 1) ? TYPE_STRING : TYPE_UNKNOWN;
        break;
    case OP_LEN:
        e1.m_inferredType = ((e1.m_inferredType - 4 & ~9) == 0 && e1.m_inferredType != TYPE_ANY) ? TYPE_NUMBER : TYPE_UNKNOWN;
        break;
    default:
        break;
    }
}

}
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_emithArithmethics

// @f4 0x141a2a370  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:2345
namespace ns_hkbInternal_hks_CodeGenerator_setLastInstructionLine {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xc20];
    Object2* mc20; // +0xc20
};

struct Object2
{
    int m0; // +0x0
};

Object* hkbInternal_hks_CodeGenerator_getTopFun(void*, int);

void hkbInternal_hks_CodeGenerator_setLastInstructionLine(void* apArg1, unsigned int line)
{
    ((hkbInternal_hks_CodeGenerator_getTopFun(apArg1, line))->mc20)->m0 = line;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_setLastInstructionLine

// @f4 0x141a2a400  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:2358
namespace ns_hkbInternal_hks_CodeGenerator_applySelf {
namespace hkbInternal {
namespace hks {
class InternString;
}
struct HksObject {
  int t;
  hks::InternString *string;
};
namespace hks {
class StructProto;
struct StructSlot {
  char m_slotData[17];
  unsigned char m_slotPosIndex;
};
enum Opcode { SELF = 8, DATA = 76, SELFSLOT = 86, SELFSLOTCHAIN = 87 };
template <class T, int N, int G> class HksDynamicVector {
public:
  T &operator[](unsigned) const;
};
class CodeGenerator {
protected:
  class ExpDescription {
  public:
    int m_kind;
    union {
      __int64 storage[6];
      unsigned info;
    } m_data;
    char m_exitsAndChain[40];
    int m_inferredType;
    const StructProto *m_inferredProto;
  };
  class FunctionGenerationState {
  public:
    void *m_state, *m_method, *m_constantsHash;
    HksDynamicVector<HksObject, 32, 2> m_constants;
    char m_generationState[3115];
    unsigned m_firstFreeReg;
  };
  class StructResolutionChain {
  public:
    struct Entry {
      const StructProto *m_proto;
      const StructSlot *m_slot;
      int m_isAbortOnNil;
    };
    int m_isConsistentTypes, m_resultType;
    const StructProto *m_resultProto;
    struct Entries {
      Entry storage[15];
      Entry *m_data, *m_currentPosition;
      Entries() : m_data(storage), m_currentPosition(storage - 1) {}
      unsigned size() const { return unsigned(m_currentPosition - m_data) + 1; }
    } entries;
    StructResolutionChain()
        : m_isConsistentTypes(1), m_resultType(-1), m_resultProto(0) {}
    unsigned size() const { return entries.size(); }
  };
  enum StructChainResult { Resolved, Dynamic, Absent };
  unsigned fixExpressionToAnyRegister(ExpDescription &);
  void freeExpressionTemporary(ExpDescription &);
  FunctionGenerationState &getTopFun() const;
  unsigned growStack(unsigned);
  unsigned transformExpressionToRK(ExpDescription &);
  StructChainResult resolveStructRead(const StructProto *, InternString *,
                                      StructResolutionChain &, int);
  void signalSlotUnreadable(const StructProto *, InternString *);
  unsigned appendCodeABC(Opcode, int, int, int);
  unsigned appendCodeABx(Opcode, int, unsigned);
  void applySelf(ExpDescription &, ExpDescription &);
};
// src: PC_PDB_2019 0x141a2a400
void CodeGenerator::applySelf(ExpDescription &exp, ExpDescription &key) {
  fixExpressionToAnyRegister(exp);
  freeExpressionTemporary(exp);
  unsigned base = getTopFun().m_firstFreeReg;
  growStack(2);
  unsigned index = transformExpressionToRK(key);
  if (exp.m_inferredType == ::hkbInternal::TSTRUCT && index >= 256 &&
      (getTopFun().m_constants[index & ~256u].t & 15) == 4) {
    HksObject name = getTopFun().m_constants[index & ~256u];
    StructResolutionChain chain;
    StructChainResult resolved =
        resolveStructRead(exp.m_inferredProto, name.string, chain, 1);
    if (resolved == Resolved) {
      if (chain.size() == 1)
        appendCodeABC(SELFSLOT, base, exp.m_data.info,
                      chain.entries.m_data[0].m_slot->m_slotPosIndex);
      else {
        appendCodeABC(SELFSLOTCHAIN, base, exp.m_data.info, chain.size() / 3);
        for (unsigned i = 0; i / 3 < chain.size() / 3; i += 3) {
          int last = chain.entries.m_data[i + 2].m_slot->m_slotPosIndex;
          int first = 0;
          if (chain.entries.m_data[i].m_slot)
            first = chain.entries.m_data[i].m_slot->m_slotPosIndex;
          appendCodeABx(DATA, first, last);
        }
        appendCodeABx(
            DATA, chain.entries.m_data[chain.size() - 1].m_slot->m_slotPosIndex,
            0);
      }
    } else if (resolved == Absent)
      signalSlotUnreadable(exp.m_inferredProto, name.string);
    else
      appendCodeABC(SELF, base, exp.m_data.info, index);
  } else
    appendCodeABC(SELF, base, exp.m_data.info, index);
  freeExpressionTemporary(key);
  exp.m_data.info = base;
  exp.m_kind = 13;
}
} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_CodeGenerator_applySelf

// @f4 0x141a2a6f0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:2451
namespace ns_hkbInternal_hks_CodeGenerator_indexExpression {
namespace hkbInternal {

struct HksObject {
    unsigned int t;
    union {
        int b;
        float n;
        void* p;
    } v;
};

namespace hks {

class StructProto;
class InternString;

template <class T, int N, int M>
struct HksDynamicVector {
    T* m_data;
    unsigned int m_size;
    unsigned int m_capacity;
    T& operator[](unsigned int i) const throw();
};

template <class T, int N>
struct HksStaticVector {
    T m_data[N];
    unsigned int m_size;
};

class CodeGenerator {
public:
    enum StructChainResult { kResolved = 0 };

    class ExpDescription {
    public:
        int m_kind;
        struct Data {
            int m_a;
            unsigned int m_rk;
            const StructProto* m_proto;
            HksObject m_object;
            char m_rest[0x38 - 0x28];
        } m_data;
        int m_trueExitsJumpList;
        int m_falseExitsJumpList;
        char m_structLookupChain[32];
        int m_inferredType;
        int m_pad;
        const StructProto* m_inferredProto;
    };

    class StructResolutionChain {
    public:
        int m_count;
        int m_slot;
        const StructProto* m_proto;
        char m_buffer[0x168];
        char* m_first;
        char* m_last;
        StructResolutionChain() : m_count(1), m_slot(-1), m_proto(0)
        {
            m_first = m_buffer;
            m_last = m_first - 0x18;
        }
    };

    class FunctionGenerationState {
    public:
        char pad[0x18];
        HksDynamicVector<HksObject, 32, 2> m_constants;
    };

    struct Settings {
        int m_flag;
        char pad[36];
    };

protected:
    void indexExpression(ExpDescription& tableExp, ExpDescription& keyExp) throw();
    unsigned int transformExpressionToRK(ExpDescription& exp) throw();
    FunctionGenerationState& getTopFun() const throw();
    StructChainResult resolveStructRead(const StructProto* proto, InternString* key, StructResolutionChain& chain, int depth) throw();

    char pad0[0x28];
    Settings m_settings;
};

// src: PC_PDB_2019 0x141a2a6f0
void CodeGenerator::indexExpression(ExpDescription& tableExp, ExpDescription& keyExp) throw()
{
    unsigned int rk = transformExpressionToRK(keyExp);
    tableExp.m_kind = 10;
    tableExp.m_data.m_rk = rk;

    if (!m_settings.m_flag)
        return;

    if (tableExp.m_inferredType == ::hkbInternal::TSTRUCT && keyExp.m_kind == 4) {
        HksObject o = getTopFun().m_constants[keyExp.m_data.m_a];
        tableExp.m_kind = 9;
        tableExp.m_data.m_object = o;
        tableExp.m_data.m_proto = tableExp.m_inferredProto;
        if ((o.t & 0xf) == 4) {
            StructResolutionChain chain;
            if (resolveStructRead(tableExp.m_inferredProto, (InternString*)o.v.p, chain, 0) == kResolved && chain.m_count != 0) {
                tableExp.m_inferredType = chain.m_slot;
                tableExp.m_inferredProto = chain.m_proto;
                return;
            }
        }
    } else if (tableExp.m_inferredType == ::hkbInternal::TSTRUCT && ((unsigned int)(keyExp.m_kind - 2) & ~3u) == 0 && keyExp.m_kind != 4) {
        tableExp.m_kind = 9;
        HksObject o;
        if (keyExp.m_kind == 2) {
            o.v.b = 1;
            o.t = 1;
        } else if (keyExp.m_kind == 3) {
            o.t = 1;
            o.v.b = 0;
        } else {
            o.t = 3;
            o.v.n = *(float*)&keyExp.m_data.m_a;
        }
        tableExp.m_data.m_object = o;
        tableExp.m_data.m_proto = tableExp.m_inferredProto;
    }
    tableExp.m_inferredType = ::hkbInternal::TNONE;
}

}
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_indexExpression

// @f4 0x141a2a880  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1910
namespace ns_hkbInternal_hks_CodeGenerator_fixAssignmentConflicts {
namespace hkbInternal
{
    struct lua_State;

    enum HksObjectType
    {
        TANY = -2,
        TNONE = -1,
        TNIL = 0
    };

    namespace hks
    {
        class StructProto;

        enum Opcode
        {
            OP_MOVE = 7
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

                T* prev()
                {
                    if (m_ptr)
                    {
                        if (m_ptr == m_node->m_data)
                        {
                            m_node = m_node->m_prev;
                            if (m_node)
                            {
                                m_ptr = m_node->m_data + (N - 1);
                                --m_index;
                            }
                            else
                            {
                                m_ptr = 0;
                                m_node = 0;
                            }
                        }
                        else
                        {
                            --m_ptr;
                            --m_index;
                        }
                    }
                    return m_ptr;
                }

                iterator() {}
                iterator(HksDynamicVector* vector, Node* node, T* ptr, unsigned int index)
                    : m_vector(vector), m_node(node), m_ptr(ptr), m_index(index)
                {
                }

                HksDynamicVector* m_vector;
                Node* m_node;
                T* m_ptr;
                unsigned int m_index;
            };

            iterator getEndIterator()
            {
                if (m_top)
                {
                    iterator it(this, m_current, m_end, m_size);
                    it.prev();
                    return it;
                }
                return iterator(this, 0, 0, 0);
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
                EXP_STRUCT_INDEXED = 9,
                EXP_INDEXED = 10
            };

            class ExpDescription
            {
            public:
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

            class FunctionGenerationState
            {
            public:
                char m_header[0xc44];
                unsigned int m_firstFreeReg;
                char m_padc48[0x1138 - 0xc48];
                HksDynamicDestructVector<ExpDescription, 4, 2> m_assignLHS;
            };

        protected:
            FunctionGenerationState& getTopFun() const;
            ExpDescription& getTopExp() const;
            unsigned int appendCodeABC(Opcode op, int a, int b, int c);
            unsigned int growStack(unsigned int count);
            void fixAssignmentConflicts();
        };

        // src: PC_PDB_2019 0x141a2a880
        void CodeGenerator::fixAssignmentConflicts()
        {
            const unsigned int extra = getTopFun().m_firstFreeReg;
            int conflict = 0;
            ExpDescription& v = getTopExp();
            HksDynamicVector<ExpDescription, 4, 2>::iterator i = getTopFun().m_assignLHS.getEndIterator();
            for (ExpDescription* lh = i.get(); lh; lh = i.prev())
            {
                if (lh->m_kind == EXP_INDEXED)
                {
                    if (lh->m_data.m_s.m_info == v.m_data.m_s.m_info)
                    {
                        lh->m_data.m_s.m_info = extra;
                        conflict = 1;
                    }
                    if (lh->m_data.m_s.m_aux == v.m_data.m_s.m_info)
                    {
                        lh->m_data.m_s.m_aux = extra;
                        conflict = 1;
                    }
                }
                else if (lh->m_kind == EXP_STRUCT_INDEXED)
                {
                    if (lh->m_data.m_s.m_info == v.m_data.m_s.m_info)
                    {
                        lh->m_data.m_s.m_info = extra;
                        conflict = 1;
                    }
                }
            }
            if (conflict)
            {
                appendCodeABC(OP_MOVE, extra, v.m_data.m_s.m_info, 0);
                growStack(1);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_fixAssignmentConflicts

// @f4 0x141a2a9f0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1895
namespace ns_hkbInternal_hks_CodeGenerator_fixReturnCount {
namespace hkbInternal
{
    namespace hks
    {
        unsigned int SET_INSN_ARGB(unsigned int insn, unsigned int b);

        class CodeGenerator
        {
        public:
            enum ExpressionKind
            {
                VRELOCABLE = 12,
                VNONRELOC = 13,
                VCALL = 14,
                VVARARG = 15
            };

            class ExpDescription
            {
            public:
                ExpressionKind m_kind;
                union
                {
                    struct
                    {
                        int m_info;
                        int m_aux;
                        const void* m_proto;
                        unsigned __int64 m_structIndex[2];
                        int m_intrinsicType;
                        unsigned int m_a;
                        unsigned int m_b;
                        unsigned int m_c;
                    } d;
                    float m_numericValue;
                } m_data;
                int m_trueExitsJumpList;
                int m_falseExitsJumpList;
                unsigned __int64 m_structLookupChain[4];
                int m_inferredType;
                const void* m_inferredProto;
            };

            class FunctionGenerationState
            {
            public:
                unsigned char unk00[0xc44];
                unsigned int m_firstFreeReg;
            };

        protected:
            FunctionGenerationState& getTopFun() const;
            // Q14: getTopFunInst is a read-only same-TU const helper; noalias lets the caller treat it as non-aliasing with exp.
            __declspec(noalias) unsigned int& getTopFunInst(unsigned int index) const;
            unsigned int growStack(unsigned int count);
            void fixReturnCount(ExpDescription& exp, unsigned int numResults);
        };

        // src: PC_PDB_2019 0x141a2a9f0
        void CodeGenerator::fixReturnCount(ExpDescription& exp, unsigned int numResults)
        {
            // Q14: __restrict on this together with noalias on getTopFunInst models the same-TU read-only modref of getTopFunInst.
            const CodeGenerator* __restrict self = this;
            if (exp.m_kind == VCALL)
            {
                // Q14: evaluate both instruction references before reading and patching ArgC.
                unsigned int& src = self->getTopFunInst(static_cast<unsigned int>(exp.m_data.d.m_info));
                unsigned int& dst = self->getTopFunInst(static_cast<unsigned int>(exp.m_data.d.m_info));
                dst = (src & ~0xff00u) | static_cast<unsigned int>((static_cast<unsigned __int64>(numResults + 1) << 8) & 0xff00u);
            }
            else if (exp.m_kind == VVARARG)
            {
                self->getTopFunInst(static_cast<unsigned int>(exp.m_data.d.m_info)) =
                    SET_INSN_ARGB(self->getTopFunInst(static_cast<unsigned int>(exp.m_data.d.m_info)), numResults + 1);
                // Q14: evaluate both instruction references before reading getTopFun() and patching ArgA.
                unsigned int& src = self->getTopFunInst(static_cast<unsigned int>(exp.m_data.d.m_info));
                unsigned int& dst = self->getTopFunInst(static_cast<unsigned int>(exp.m_data.d.m_info));
                dst = (src & ~0xffu) | (getTopFun().m_firstFreeReg & 0xffu);
                growStack(1);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_fixReturnCount

// @f4 0x141a2aae0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1807
namespace ns_hkbInternal_hks_CodeGenerator_fixExpressionForAssignment {
namespace hkbInternal {
namespace hks {
class StructProto;
template<class T, int Capacity, int Growth> class HksDynamicVector {
public:
    struct Node {
        T m_bufferStorage[Capacity];
        T *m_buffer;
        Node *m_nextNode, *m_prevNode;
    };
    void *m_state;
    Node m_stackNode;
    Node *m_firstNode, *m_currentNode;
    T *m_bufferCurrentPlace, *m_bufferNextPlace;
    unsigned m_size, m_storageSize;
    void decrement();
};
template<class T, int Capacity, int Growth>
class HksDynamicDestructVector : public HksDynamicVector<T, Capacity, Growth> {};

class CodeGenerator {
protected:
    class ExpDescription {
    public:
        enum Kind { VoidExpression = 0, VarArg = 15 };
        Kind m_kind;
    };
    class FunctionGenerationState {
    public:
        class TypeInfo {
        public:
            int m_type;
            const StructProto *m_proto;
            int m_isStaticType;
        };
        class ExpListEntry {
        public:
            HksDynamicVector<TypeInfo, 4, 2> m_listTyping;
            int m_hasTypeConstraints;
            HksDynamicVector<TypeInfo, 4, 2> m_typeConstraints;
        };
        char m_beforeFirstFreeReg[3140];
        unsigned m_firstFreeReg;
        char m_beforeExpListStack[6080 - 3144];
        HksDynamicDestructVector<ExpListEntry, 4, 2> m_expListStack;
    };
    ExpDescription &getTopExp() const;
    FunctionGenerationState &getTopFun() const;
    int hasMultipleReturn(const ExpDescription &) const;
    void emitTypeCheck(const FunctionGenerationState::TypeInfo &, unsigned);
    void fixReturnCount(ExpDescription &, unsigned);
    unsigned growStack(unsigned);
    void fixExpressionToNextRegister(ExpDescription &);
    void emitExpressionListEntryTyping(const ExpDescription &);
    void appendCodeNIL(unsigned, unsigned);
    int fixExpressionForAssignment(unsigned numAssignments, unsigned numExpressions);
};

// src: PC_PDB_2019 0x141a2aae0
int CodeGenerator::fixExpressionForAssignment(unsigned numAssignments, unsigned numExpressions) {
    ExpDescription &exp = getTopExp();
    int extra = int(numAssignments - numExpressions);
    if (hasMultipleReturn(exp)) {
        if (++extra < 0)
            extra = 0;
        FunctionGenerationState::ExpListEntry &entry = *getTopFun().m_expListStack.m_bufferCurrentPlace;
        if (entry.m_hasTypeConstraints) {
            HksDynamicVector<FunctionGenerationState::TypeInfo, 4, 2> &constraints = entry.m_typeConstraints;
            unsigned adjustment = 1;
            if (exp.m_kind == ExpDescription::VarArg)
                adjustment = 0;
            emitTypeCheck(*constraints.m_bufferCurrentPlace, getTopFun().m_firstFreeReg - adjustment);
            constraints.decrement();
            unsigned reg = getTopFun().m_firstFreeReg - adjustment + 1;
            fixReturnCount(exp, extra);
            if (extra > 1) {
                for (unsigned i = 0; i < unsigned(extra - 1); ++i) {
                    emitTypeCheck(*constraints.m_bufferCurrentPlace, reg++);
                    constraints.decrement();
                }
                growStack(extra - 1);
            }
        } else {
            fixReturnCount(exp, extra);
            if (extra > 1)
                growStack(extra - 1);
        }
    } else {
        if (exp.m_kind != ExpDescription::VoidExpression) {
            fixExpressionToNextRegister(exp);
            emitExpressionListEntryTyping(exp);
        }
        if (extra > 0) {
            unsigned first = getTopFun().m_firstFreeReg;
            growStack(extra);
            appendCodeNIL(first, extra);
            return 1;
        }
    }
    return 0;
}
}
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_fixExpressionForAssignment

// @f4 0x141a2ac70  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1640
namespace ns_hkbInternal_hks_CodeGenerator_storeVariable {
extern char str_Cannot_resolve_slot_s_in_instance_of_s_f[];

namespace hkbInternal
{

struct lua_State;

// src: PDB 1.10.155 (enumerator names and values of the stand-in enum)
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

struct cclosure;
struct HksClosure;
struct UserData;
struct HashTable;
class StructInst;
class InternString;

} // namespace hks

// src: PDB 1.10.155 (members at their offsets, the size)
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

// src: PDB 1.10.155 (members at their offsets, the size)
struct HksObject
{
    unsigned int t;
    HksValue v;
};

namespace hks
{

// src: PDB 1.10.155 (enumerator names and values of the stand-in enum)
enum Opcode
{
    HKS_OPCODE_GETFIELD = 0,
    HKS_OPCODE_TEST = 1,
    HKS_OPCODE_CALL_I = 2,
    HKS_OPCODE_CALL_C = 3,
    HKS_OPCODE_EQ = 4,
    HKS_OPCODE_EQ_BK = 5,
    HKS_OPCODE_GETGLOBAL = 6,
    HKS_OPCODE_MOVE = 7,
    HKS_OPCODE_SELF = 8,
    HKS_OPCODE_RETURN = 9,
    HKS_OPCODE_GETTABLE_S = 10,
    HKS_OPCODE_GETTABLE_N = 11,
    HKS_OPCODE_GETTABLE = 12,
    HKS_OPCODE_LOADBOOL = 13,
    HKS_OPCODE_TFORLOOP = 14,
    HKS_OPCODE_SETFIELD = 15,
    HKS_OPCODE_SETTABLE_S = 0x10,
    HKS_OPCODE_SETTABLE_S_BK = 0x11,
    HKS_OPCODE_SETTABLE_N = 0x12,
    HKS_OPCODE_SETTABLE_N_BK = 0x13,
    HKS_OPCODE_SETTABLE = 0x14,
    HKS_OPCODE_SETTABLE_BK = 0x15,
    HKS_OPCODE_TAILCALL_I = 0x16,
    HKS_OPCODE_TAILCALL_C = 0x17,
    HKS_OPCODE_TAILCALL_M = 0x18,
    HKS_OPCODE_LOADK = 0x19,
    HKS_OPCODE_LOADNIL = 0x1a,
    HKS_OPCODE_SETGLOBAL = 0x1b,
    HKS_OPCODE_JMP = 0x1c,
    HKS_OPCODE_CALL_M = 0x1d,
    HKS_OPCODE_CALL = 0x1e,
    HKS_OPCODE_INTRINSIC_INDEX = 0x1f,
    HKS_OPCODE_INTRINSIC_NEWINDEX = 0x20,
    HKS_OPCODE_INTRINSIC_SELF = 0x21,
    HKS_OPCODE_INTRINSIC_INDEX_LITERAL = 0x22,
    HKS_OPCODE_INTRINSIC_NEWINDEX_LITERAL = 0x23,
    HKS_OPCODE_INTRINSIC_SELF_LITERAL = 0x24,
    HKS_OPCODE_TAILCALL = 0x25,
    HKS_OPCODE_GETUPVAL = 0x26,
    HKS_OPCODE_SETUPVAL = 0x27,
    HKS_OPCODE_ADD = 0x28,
    HKS_OPCODE_ADD_BK = 0x29,
    HKS_OPCODE_SUB = 0x2a,
    HKS_OPCODE_SUB_BK = 0x2b,
    HKS_OPCODE_MUL = 0x2c,
    HKS_OPCODE_MUL_BK = 0x2d,
    HKS_OPCODE_DIV = 0x2e,
    HKS_OPCODE_DIV_BK = 0x2f,
    HKS_OPCODE_MOD = 0x30,
    HKS_OPCODE_MOD_BK = 0x31,
    HKS_OPCODE_POW = 0x32,
    HKS_OPCODE_POW_BK = 0x33,
    HKS_OPCODE_NEWTABLE = 0x34,
    HKS_OPCODE_UNM = 0x35,
    HKS_OPCODE_NOT = 0x36,
    HKS_OPCODE_LEN = 0x37,
    HKS_OPCODE_LT = 0x38,
    HKS_OPCODE_LT_BK = 0x39,
    HKS_OPCODE_LE = 0x3a,
    HKS_OPCODE_LE_BK = 0x3b,
    HKS_OPCODE_CONCAT = 0x3c,
    HKS_OPCODE_TESTSET = 0x3d,
    HKS_OPCODE_FORPREP = 0x3e,
    HKS_OPCODE_FORLOOP = 0x3f,
    HKS_OPCODE_SETLIST = 0x40,
    HKS_OPCODE_CLOSE = 0x41,
    HKS_OPCODE_CLOSURE = 0x42,
    HKS_OPCODE_VARARG = 0x43,
    HKS_OPCODE_TAILCALL_I_R1 = 0x44,
    HKS_OPCODE_CALL_I_R1 = 0x45,
    HKS_OPCODE_SETUPVAL_R1 = 0x46,
    HKS_OPCODE_TEST_R1 = 0x47,
    HKS_OPCODE_NOT_R1 = 0x48,
    HKS_OPCODE_GETFIELD_R1 = 0x49,
    HKS_OPCODE_SETFIELD_R1 = 0x4a,
    HKS_OPCODE_NEWSTRUCT = 0x4b,
    HKS_OPCODE_DATA = 0x4c,
    HKS_OPCODE_SETSLOTN = 0x4d,
    HKS_OPCODE_SETSLOTI = 0x4e,
    HKS_OPCODE_SETSLOT = 0x4f,
    HKS_OPCODE_SETSLOTS = 0x50,
    HKS_OPCODE_SETSLOTMT = 0x51,
    HKS_OPCODE_CHECKTYPE = 0x52,
    HKS_OPCODE_CHECKTYPES = 0x53,
    HKS_OPCODE_GETSLOT = 0x54,
    HKS_OPCODE_GETSLOTMT = 0x55,
    HKS_OPCODE_SELFSLOT = 0x56,
    HKS_OPCODE_SELFSLOTMT = 0x57,
    HKS_OPCODE_GETFIELD_MM = 0x58,
    HKS_OPCODE_CHECKTYPE_D = 0x59,
    HKS_OPCODE_GETSLOT_D = 0x5a,
    HKS_OPCODE_GETGLOBAL_MEM = 0x5b,
    HKS_OPCODE_MAX = 0x5c
};

class InternString;

// src: PDB 1.10.155 (enumerator names and values of the stand-in enum)
enum StructSlotType
{
    HKS_SLOT_NORMAL = 0,
    HKS_SLOT_META = 1,
    HKS_SLOT_BACKING = 2,
    HKS_SLOT_PADDING = 3
};

// src: PDB 1.10.155 (members at their offsets, the size)
class StructSlot
{
public:
    InternString* m_name;
    unsigned short m_protoIndex;
    unsigned char m_type;
    uint8_t unknown00b;
    StructSlotType m_specialSlot;
    unsigned char m_slotIndex;
    unsigned char m_slotPosIndex;
    uint8_t unknown012[6];
};

// src: PDB 1.10.155 (members at their offsets, the size)
class StructProto
{
public:
    unsigned __int64 m_slotsSize;
    int m_hasMeta;
    int m_hasBacking;
    int m_isForward;
    unsigned short m_protoIndex;
    uint8_t unknown016[2];
    InternString* m_name;
    StructSlot m_slots[1];
};

// src: PDB 1.10.155 (members at their offsets and the methods used, the size)
template <class TMapValue, int Capacity>
class HksStaticVector
{
public:
    HksStaticVector()
    {
        m_data = reinterpret_cast<TMapValue*>(m_dataStorage);
        m_currentPosition = m_data - 1;
    }

    unsigned int getSize() const { return (unsigned int)(m_currentPosition - m_data) + 1; }
    const TMapValue& operator[](unsigned int index) const { return m_data[index]; }

    unsigned __int64 m_dataStorage[(sizeof(TMapValue) * Capacity + 7) / 8];
    TMapValue* m_data;
    TMapValue* m_currentPosition;
};

// src: PDB 1.10.155 (the method used, the template arguments)
template <class TMapValue, int Capacity, int GrowthFactor>
class HksDynamicVector
{
public:
    TMapValue& operator[](unsigned int) const;
};

// src: PDB 1.10.155 (the class, its nested types and the methods used)
class CodeGenerator
{
public:
    // src: PDB 1.10.155 (enumerator names and values of the stand-in enum)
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

    // src: PDB 1.10.155 (enumerator names and values of the stand-in enum)
    enum IntrinsicType
    {
        HKS_NO_INTRINSIC = 0,
        HKS_INTRINSIC_INDEX = 1,
        HKS_INTRINSIC_INDEX_LITERAL = 2,
        HKS_INTRINSIC_NEWINDEX = 3,
        HKS_INTRINSIC_NEWINDEX_LITERAL = 4,
        HKS_INTRINSIC_SELF = 5,
        HKS_INTRINSIC_SELF_LITERAL = 6,
        HKS_INTRINSIC_SELF_PLACEHOLDER = 7
    };

    // src: PDB 1.10.155 (members at their offsets, the size)
    class ExpDescription
    {
    public:
        ExpressionKind m_kind;
        union
        {
            struct
            {
                int m_info;
                int m_aux;
                const StructProto* m_proto;
                HksObject m_structIndex;
                IntrinsicType m_intrinsicType;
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

    // src: PDB 1.10.155 (members at their offsets, the size)
    class FunctionGenerationState
    {
    public:
        // src: PDB 1.10.155 (members at their offsets, the size)
        class TypeInfo
        {
        public:
            HksObjectType m_type;
            const StructProto* m_proto;
            int m_isStaticType;
        };

        uint8_t unknown000[0xf70];
        HksDynamicVector<TypeInfo, 16, 2> m_localVarsTyping;
    };

    // src: PDB 1.10.155 (members at their offsets, the size)
    class StructResolutionChain
    {
    public:
        // src: PDB 1.10.155 (members at their offsets, the size)
        struct Entry
        {
            const StructProto* m_proto;
            const StructSlot* m_slot;
            int m_isAbortOnNil;
        };

        StructResolutionChain() : m_isConsistentTypes(1), m_resultType(TNONE), m_resultProto(0) {}

        int m_isConsistentTypes;
        HksObjectType m_resultType;
        const StructProto* m_resultProto;
        HksStaticVector<Entry, 15> m_chain;
    };

    // src: PDB 1.10.155 (enumerator names and values of the stand-in enum)
    enum StructChainResult
    {
        SLOT_FOUND = 0,
        SLOT_RUNTIME = 1,
        SLOT_UNREACHABLE = 2
    };

    // src: PDB 1.10.155 (enumerator names and values of the stand-in enum)
    enum StructAssignmentType
    {
        STRUCT_ASSIGN_NIL = 0,
        STRUCT_ASSIGN_NOTP = 1,
        STRUCT_ASSIGN_GEN = 2,
        STRUCT_ASSIGN_RUNTIME = 3,
        STRUCT_ASSIGN_BACKING = 4
    };

protected:
    void storeVariable(ExpDescription& var, ExpDescription& exp);

    FunctionGenerationState& getTopFun() const;
    unsigned int appendCodeABC(Opcode, int, int, int);
    unsigned int appendCodeABx(Opcode, int, unsigned int);
    StructAssignmentType checkSlotAssign(InternString*, const ExpDescription&, StructResolutionChain&);
    int checkTypedAssign(HksObjectType, const StructProto*, const ExpDescription&);
    void emitTypeCheck(const FunctionGenerationState::TypeInfo&, unsigned int);
    StructChainResult resolveStructWrite(const StructProto*, InternString*, StructResolutionChain&);
    unsigned int transformExpressionToRK(ExpDescription&);
    void transformJumpyToRegister(ExpDescription&, unsigned int);
    unsigned int fixExpressionToAnyRegister(ExpDescription&);
    void freeExpressionTemporary(ExpDescription&);
    void signalError(const char*, InternString*, InternString*);
};

// src: PC_PDB_2019 0x141a2ac70
void CodeGenerator::storeVariable(ExpDescription& var, ExpDescription& exp)
{
    switch (var.m_kind)
    {
    case VINDEXED:
        appendCodeABC(HKS_OPCODE_SETTABLE, var.m_data.d.m_info, var.m_data.d.m_aux, transformExpressionToRK(exp));
        break;
    case VSLOT:
    {
        unsigned int value = transformExpressionToRK(exp); // the transformed register, used by every store branch below (the PDB lists no such local)
        HksObject key = var.m_data.d.m_structIndex;
        if ((key.t & 0xf) == TSTRING)
        {
            StructResolutionChain chain;
            StructChainResult result = resolveStructWrite(var.m_data.d.m_proto, key.v.str, chain);
            if (result == SLOT_FOUND)
            {
                StructAssignmentType type = checkSlotAssign(key.v.str, exp, chain);
                if (type == STRUCT_ASSIGN_NIL && chain.m_chain.getSize() == 1)
                {
                    appendCodeABC(HKS_OPCODE_SETSLOTN, var.m_data.d.m_info, 0, chain.m_chain[0].m_slot->m_slotPosIndex);
                }
                else if (type == STRUCT_ASSIGN_NOTP && chain.m_chain.getSize() == 1)
                {
                    appendCodeABC(HKS_OPCODE_SETSLOTI, var.m_data.d.m_info, chain.m_chain[0].m_slot->m_slotPosIndex, value);
                }
                else if (type == STRUCT_ASSIGN_GEN && chain.m_chain.getSize() == 1)
                {
                    if (chain.m_resultType == TSTRUCT)
                    {
                        appendCodeABC(HKS_OPCODE_SETSLOTS, var.m_data.d.m_info, chain.m_chain[0].m_slot->m_slotPosIndex, value);
                        appendCodeABx(HKS_OPCODE_DATA, 0, chain.m_resultProto->m_protoIndex);
                    }
                    else
                    {
                        appendCodeABC(HKS_OPCODE_SETSLOT, var.m_data.d.m_info, chain.m_chain[0].m_slot->m_slotPosIndex, value);
                        appendCodeABx(HKS_OPCODE_DATA, 0, chain.m_resultType);
                    }
                }
                else if (type == STRUCT_ASSIGN_RUNTIME)
                {
                    appendCodeABC(HKS_OPCODE_SETTABLE, var.m_data.d.m_info, var.m_data.d.m_aux, value);
                }
                else
                {
                    appendCodeABC(HKS_OPCODE_SETSLOTMT, var.m_data.d.m_info, (chain.m_chain.getSize() / 3) | ((chain.m_resultType == TNONE ? 0 : chain.m_resultType) << 4), value);
                    if (chain.m_resultType == TSTRUCT)
                    {
                        appendCodeABx(HKS_OPCODE_DATA, 0, chain.m_resultProto->m_protoIndex);
                    }
                    for (unsigned int i = 0; i / 3 < chain.m_chain.getSize() / 3; i += 3)
                    {
                        int a = 0;
                        unsigned int bx = chain.m_chain[i + 2].m_slot->m_slotPosIndex;
                        const StructSlot* slot = chain.m_chain[i].m_slot;
                        if (slot)
                        {
                            a = slot->m_slotPosIndex;
                        }
                        appendCodeABx(HKS_OPCODE_DATA, a, bx);
                    }
                    appendCodeABx(HKS_OPCODE_DATA, chain.m_chain[chain.m_chain.getSize() - 1].m_slot->m_slotPosIndex, 0);
                }
            }
            else if (result == SLOT_RUNTIME)
            {
                appendCodeABC(HKS_OPCODE_SETTABLE, var.m_data.d.m_info, var.m_data.d.m_aux, value);
            }
            else
            {
                signalError(str_Cannot_resolve_slot_s_in_instance_of_s_f, key.v.str, var.m_data.d.m_proto->m_name);
            }
        }
        else
        {
            appendCodeABC(HKS_OPCODE_SETTABLE, var.m_data.d.m_info, var.m_data.d.m_aux, value);
        }
        break;
    }
    case VGLOBAL:
        appendCodeABx(HKS_OPCODE_SETGLOBAL, fixExpressionToAnyRegister(exp), var.m_data.d.m_info);
        break;
    case VUPVAL:
    {
        unsigned int reg = fixExpressionToAnyRegister(exp);
        if (var.m_inferredType != TNONE && checkTypedAssign(var.m_inferredType, var.m_inferredProto, exp))
        {
            FunctionGenerationState::TypeInfo typeInfo;
            typeInfo.m_type = var.m_inferredType;
            typeInfo.m_proto = var.m_inferredProto;
            typeInfo.m_isStaticType = 1;
            emitTypeCheck(typeInfo, reg);
        }
        appendCodeABC(HKS_OPCODE_SETUPVAL, reg, var.m_data.d.m_info, 0);
        break;
    }
    case VLOCAL:
    {
        freeExpressionTemporary(exp);
        transformJumpyToRegister(exp, var.m_data.d.m_info);
        const FunctionGenerationState::TypeInfo* __restrict localType = &getTopFun().m_localVarsTyping[var.m_data.d.m_info]; // Q14: address of the local's type record, kept for the bytes; __restrict makes the three-word copy read all three words before storing (1306 B either way, but without it the copy interleaves its loads and stores and differs in 18 bytes; the PDB lists no such local)
        FunctionGenerationState::TypeInfo t = *localType;
        if (t.m_isStaticType && checkTypedAssign(t.m_type, t.m_proto, exp))
        {
            emitTypeCheck(t, var.m_data.d.m_info);
        }
        return;
    }
    }
    freeExpressionTemporary(exp);
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_CodeGenerator_storeVariable

// @f4 0x141a2b190  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:1631
namespace ns_hkbInternal_hks_CodeGenerator_generateField {
// src: PC_PDB_2019 0x141a2b190
// Havok Script code generator: puts the table expression in a register, builds a constant-string key for the field
// name and turns the expression into an indexed access (table.name).

namespace hkbInternal
{
namespace hks
{
class InternString;

class CodeGenerator
{
public:
    class ExpDescription
    {
    public:
        ExpDescription() : m_pJumpListHead(m_jumpListSentinel), m_pJumpListEnd(m_jumpListSentinel - 1) {}

        uint8_t unk00[0x40];
        char m_jumpListSentinel[0x10];
        char* m_pJumpListHead;
        char* m_pJumpListEnd;
        uint8_t unk60[0x10];
    };

    void generateField(InternString* name, ExpDescription& exp);

protected:
    unsigned int fixExpressionToAnyRegister(ExpDescription& exp);
    void initConstantString(ExpDescription& exp, InternString* str);
    void indexExpression(ExpDescription& table, ExpDescription& key);
};

void CodeGenerator::generateField(InternString* name, ExpDescription& exp)
{
    fixExpressionToAnyRegister(exp);
    ExpDescription key;
    initConstantString(key, name);
    indexExpression(exp, key);
}
}
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_generateField

// @f4 0x141a2b210  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:3807
namespace ns_hkbInternal_hks_CodeGenerator_emitGoIfTrue {
struct ExpDescription
{
    int32_t kind;
    uint32_t unk04;
    int32_t unk08;
    uint8_t unk0c[0x2c];
    int32_t unk38;
    uint32_t unk3c;
};
void hkbInternal_hks_CodeGenerator_transformToRegister_hkbScriptInternal(void*,void*);
uint32_t hkbInternal_hks_CodeGenerator_appendCodeJump(void*);
int32_t hkbInternal_hks_CodeGenerator_emitJumpOnCondition(void* self, ExpDescription* args, uint32_t mode);
void hkbInternal_hks_CodeGenerator_invertJump(void* self, ExpDescription* args);
void hkbInternal_hks_CodeGenerator_concatJumpLists(void*,uint32_t*,uint32_t);
void hkbInternal_hks_CodeGenerator_patchJumpsToHere(void*,uint32_t);

void hkbInternal_hks_CodeGenerator_emitGoIfTrue(void* self, ExpDescription* exp)
{
    hkbInternal_hks_CodeGenerator_transformToRegister_hkbScriptInternal(self, exp);

    int32_t value;
    switch (exp->kind)
    {
    case 2:
    case 4:
    case 5:
        value = -1;
        break;
    case 3:
        value = hkbInternal_hks_CodeGenerator_appendCodeJump(self);
        break;
    case 11:
        hkbInternal_hks_CodeGenerator_invertJump(self, exp);
        value = exp->unk08;
        break;
    default:
        value = hkbInternal_hks_CodeGenerator_emitJumpOnCondition(self, exp, 0);
        break;
    }

    hkbInternal_hks_CodeGenerator_concatJumpLists(self, &exp->unk3c, value);
    hkbInternal_hks_CodeGenerator_patchJumpsToHere(self, exp->unk38);
    exp->unk38 = -1;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_emitGoIfTrue

// @f4 0x141a2b2a0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:3836
namespace ns_hkbInternal_hks_CodeGenerator_emitGoIfFalse {
namespace hkbInternal {
namespace hks {

class CodeGenerator {
public:
    class ExpDescription {
    public:
        enum Kind {
            KIND_NIL = 1,
            KIND_TRUE = 2,
            KIND_FALSE = 3,
            KIND_JUMP = 11
        };

        Kind m_kind;                // 00
        union {
            int m_info;
            double m_number;
            void* m_pointer;
        };                          // 08
        uint8_t unk10[0x38 - 0x10];
        int m_trueJumps;            // 38
        int m_falseJumps;           // 3C
    };

protected:
    void emitGoIfFalse(ExpDescription& e);

    void transformToRegister(ExpDescription& e);
    int emitJumpOnCondition(ExpDescription& e, int condition);
    unsigned int appendCodeJump();
    void concatJumpLists(int& list, int jump);
    void patchJumpsToHere(int list);
};

// src: PC_PDB_2019 0x141a2b2a0
void CodeGenerator::emitGoIfFalse(ExpDescription& exp)
{
    int jump;
    transformToRegister(exp);
    switch (exp.m_kind) {
    case ExpDescription::KIND_NIL:
    case ExpDescription::KIND_FALSE:
        jump = -1;
        break;
    case ExpDescription::KIND_TRUE:
        jump = appendCodeJump();
        break;
    case ExpDescription::KIND_JUMP:
        jump = exp.m_info;
        break;
    default:
        jump = emitJumpOnCondition(exp, 1);
        break;
    }
    concatJumpLists(exp.m_trueJumps, jump);
    patchJumpsToHere(exp.m_falseJumps);
    exp.m_falseJumps = -1;
}

}
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_emitGoIfFalse

// @f4 0x141a2b330  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:3862
namespace ns_hkbInternal_hks_CodeGenerator_emitJumpOnCondition {
namespace hkbInternal {

struct hksInstruction
{
    unsigned int word;
};

namespace hks {

enum Opcode
{
    OP_A = 1,
    OP_B = 0x3d
};

template <class T, int N, int M>
class HksDynamicVector
{
public:
    void decrement() throw();
    T* m_data;
    unsigned int m_size;
};

class CodeGenerator
{
public:
    class ExpDescription
    {
    public:
        int m_kind;                 // 0x00
        int pad04;
        int m_index;                // 0x08
    };

    class FunctionGenerationState
    {
    public:
        char pad0[0x3a8];
        HksDynamicVector<hksInstruction, 256, 2> m_instructions;    // 0x3a8
        char pad3b8[0x7f0 - 0x3a8 - sizeof(HksDynamicVector<hksInstruction, 256, 2>)];
        HksDynamicVector<unsigned int, 256, 2> m_lines;             // 0x7f0
    };

protected:
    FunctionGenerationState& getTopFun() const throw();
    unsigned int& getTopFunInst(unsigned int index) const throw();
    void transformToAnyRegister(ExpDescription& e) throw();
    void freeExpressionTemporary(ExpDescription& e) throw();
    unsigned int emitBooleanJmp(Opcode op, int a, unsigned int b, int c) throw();
    int emitJumpOnCondition(ExpDescription& exp, int cond);
};

// src: PC_PDB_2019 0x141a2b330
int CodeGenerator::emitJumpOnCondition(ExpDescription& exp, int cond)
{
    if (exp.m_kind == 12)
    {
        unsigned int inst = getTopFunInst(exp.m_index);
        unsigned char opcode = (unsigned char)((inst >> 25) & 0x7f);
        if (opcode == 0x36)
        {
            getTopFun().m_instructions.decrement();
            getTopFun().m_lines.decrement();
            return emitBooleanJmp(OP_A, (inst >> 17) & 0xff, 0, cond == 0);
        }
    }
    transformToAnyRegister(exp);
    freeExpressionTemporary(exp);
    return emitBooleanJmp(OP_B, 0xff, exp.m_index, cond);
}

} }
}   // namespace ns_hkbInternal_hks_CodeGenerator_emitJumpOnCondition

// @f4 0x141a2b400  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:2204
namespace ns_hkbInternal_hks_CodeGenerator_concatJumpLists {
namespace hkbInternal { namespace hks {

// Generates bytecode for one compiled Lua function.
class CodeGenerator {
protected:
    void concatJumpLists(int& list, int newJump);
    int getJumpTarget(unsigned pc);
    void setJumpTarget(unsigned pc, int target);

    uint8_t unk00[0x10];
};

// Appends the jump list newJump to the end of list.
// src: PC_PDB_2019 0x141a2b400
void CodeGenerator::concatJumpLists(int& list, int newJump)
{
    if (newJump == -1)
        return;
    if (list == -1) {
        list = newJump;
    } else {
        int pc = list;
        int next;
        while ((next = getJumpTarget(pc)) != -1)
            pc = next;
        setJumpTarget(pc, newJump);
    }
}

} }
}   // namespace ns_hkbInternal_hks_CodeGenerator_concatJumpLists

// @f4 0x141a2b510  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:3645
namespace ns_hkbInternal_hks_CodeGenerator_emitCurrentLabel {
struct Object;

struct Object
{
    uint8_t pad0[0x7e8];
    int m7e8; // +0x7e8
    uint8_t pad7ec[0x780];
    int mf6c; // +0xf6c
};

Object* hkbInternal_hks_CodeGenerator_getTopFun(void*);

int hkbInternal_hks_CodeGenerator_emitCurrentLabel(void* apArg1)
{
    Object* result = hkbInternal_hks_CodeGenerator_getTopFun(apArg1);
    Object* result2 = hkbInternal_hks_CodeGenerator_getTopFun(apArg1);
    result2->mf6c = result->m7e8;
    Object* result3 = hkbInternal_hks_CodeGenerator_getTopFun(apArg1);
    return result3->m7e8;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_emitCurrentLabel

// @f4 0x141a2b560  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:3652
namespace ns_hkbInternal_hks_CodeGenerator_isTestOpcode {
// src: PC_PDB_2019 0x141a2b560
//
// CodeGenerator::isTestOpcode: only a handful of the compiler's opcodes compare
// their operands and push a truth value, so the opcode is matched against that
// set.

namespace hkbInternal
{
namespace hks
{
enum Opcode
{
	kOpcode_Test1 = 1,
	kOpcode_Test4 = 4,
	kOpcode_Test5 = 5,
	kOpcode_Test14 = 14,
	kOpcode_Test56 = 56,
	kOpcode_Test57 = 57,
	kOpcode_Test58 = 58,
	kOpcode_Test59 = 59,
	kOpcode_Test61 = 61,
	kOpcode_Last = 0x3d
};

class CodeGenerator
{
public:
	int isTestOpcode(Opcode op) const;
};

int CodeGenerator::isTestOpcode(Opcode op) const
{
	return op == kOpcode_Test1 || op == kOpcode_Test4 || op == kOpcode_Test5 ||
	       op == kOpcode_Test14 || op == kOpcode_Test56 || op == kOpcode_Test57 ||
	       op == kOpcode_Test58 || op == kOpcode_Test59 || op == kOpcode_Test61;
}
}
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_isTestOpcode

// @f4 0x141a2b590  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:3659
namespace ns_hkbInternal_hks_CodeGenerator_getJumpControlInstruction {
namespace hkbInternal {

namespace hks {

enum Opcode : int;

class CodeGenerator {
protected:
    unsigned int* getJumpControlInstruction(unsigned int index);
    unsigned int& getTopFunInst(unsigned int index) const;
    int isTestOpcode(Opcode opcode) const;
};

// src: PC_PDB_2019 0x141a2b590
unsigned int* CodeGenerator::getJumpControlInstruction(unsigned int pc)
{
    if (pc >= 1) {
        const unsigned int preceding = getTopFunInst(pc - 1);
        const Opcode opcode = static_cast<Opcode>(static_cast<signed char>(preceding >> 25) & 0x7f);
        if (isTestOpcode(opcode))
            return &getTopFunInst(pc - 1);
    }
    return &getTopFunInst(pc);
}

}
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_getJumpControlInstruction

// @f4 0x141a2b5f0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:3672
namespace ns_hkbInternal_hks_CodeGenerator_invertJump {
namespace hkbInternal
{
    // Value slot of the Havok Script VM: type tag (low 4 bits) + payload.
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

    struct lua_State;

    namespace hks
    {
        enum
        {
            MASK_A = 0xff
        };

        class CodeGenerator
        {
        public:
            class ExpDescription
            {
            public:
                int m_kind;
                union
                {
                    unsigned int info;
                    void* ptr;
                } m_data;
            };

            void invertJump(ExpDescription& exp);

        protected:
            unsigned int* getJumpControlInstruction(unsigned int pc);
        };

        // Negates the condition of the test instruction controlling exp's jump (flips its A argument).
        // src: PC_PDB_2019 0x141a2b5f0
        void CodeGenerator::invertJump(ExpDescription& exp)
        {
            unsigned int* pc = getJumpControlInstruction(exp.m_data.info);
            const int a = static_cast<unsigned char>(*pc) == 0;
            *pc = (*pc & ~static_cast<unsigned int>(MASK_A)) | (a & MASK_A);
        }
    }
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_invertJump

// @f4 0x141a2b620  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:3681
namespace ns_hkbInternal_hks_CodeGenerator_getJumpTarget {
extern uint64_t hkbInternal_hks_CodeGenerator_getTopFunInst(void);

int hkbInternal_hks_CodeGenerator_getJumpTarget(uint64_t self,unsigned int pc)
{
  uint32_t *topFunInst;
  int value2;

  topFunInst = (uint32_t *)hkbInternal_hks_CodeGenerator_getTopFunInst();
  value2 = ((*topFunInst >> 8) & 0x1ffff) - 0xffff;
  if (value2 == -1) {
    return -1;
  }
  return pc + 1 + value2;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_getJumpTarget

// @f4 0x141a2b660  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:3697
namespace ns_hkbInternal_hks_CodeGenerator_patchTestsetToRegister {
// src: PC_PDB_2019 0x141a2b660
namespace hkbInternal {
namespace hks {
class CodeGenerator {
public:
  int patchTestsetToRegister(unsigned int node, unsigned int reg);
protected:
  unsigned int* getJumpControlInstruction(unsigned int node);
};
int CodeGenerator::patchTestsetToRegister(unsigned int node, unsigned int reg)
{
  unsigned int* p = getJumpControlInstruction(node);
  unsigned int i = *p;
  if (((unsigned char)(i >> 25) & 0x7f) != 0x3d)
    return 0;
  if (reg == 0xff || reg == (unsigned char)(i >> 17)) {
    unsigned long long b1 = ((unsigned char*)p)[1];
    *p = ((unsigned int)(b1 << 8) & 0x1ff00) | (unsigned char)(i >> 17) | 0x2000000;
    return 1;
  }
  *p = (i ^ reg) & 0xff ^ i;
  return 1;
}
}
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_patchTestsetToRegister

// @f4 0x141a2b6f0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:3718
extern uint32_t hkbInternal_hks_CodeGenerator_getJumpTarget(uint64_t, uint32_t);
extern void hkbInternal_hks_CodeGenerator_patchTestsetToRegister(uint64_t, uint32_t, uint64_t);

void hkbInternal_hks_CodeGenerator_removeTestValues(uint64_t self,int list)
{
  for (; list != -1; list = hkbInternal_hks_CodeGenerator_getJumpTarget((uint64_t)(self), (uint32_t)(list))) {
    hkbInternal_hks_CodeGenerator_patchTestsetToRegister((uint64_t)(self), (uint32_t)(list), (uint64_t)(0xff));
  }
  return;
}

// @f4 0x141a2b750  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:3728
namespace ns_hkbInternal_hks_CodeGenerator_hasJumps {
// src: PC_PDB_2019 0x141a2b750
// hkbInternal::hks::CodeGenerator::hasJumps
// Reports whether the two exit jump lists of an expression differ, which means the
// expression contains jumps.

namespace hkbInternal
{
namespace hks
{
    class CodeGenerator
    {
    public:
        class ExpDescription
        {
        public:
            int m_kind;                  // 0x00
            unsigned __int64 m_data[6];  // 0x08
            int m_trueExitsJumpList;     // 0x38
            int m_falseExitsJumpList;    // 0x3c
        };

    protected:
        int hasJumps(ExpDescription const& exp) const;
    };
}
}

int hkbInternal::hks::CodeGenerator::hasJumps(hkbInternal::hks::CodeGenerator::ExpDescription const& exp) const
{
    return exp.m_trueExitsJumpList != exp.m_falseExitsJumpList;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_hasJumps

// @f4 0x141a2b770  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:3793
namespace ns_hkbInternal_hks_CodeGenerator_patchJumpList {
struct Target;

struct CodeGenerator
{
    uint8_t unk000[0x7e8];
    int field7E8;
    void patchJumpList(int value, int compare);
};
Target* hkbInternal_hks_CodeGenerator_getTopFun(Target*);
void hkbInternal_hks_CodeGenerator_patchJumpsToHere(void*, uint32_t);
void hkbInternal_hks_CodeGenerator_patchJumpListAux(CodeGenerator* self, int value, int value2, int value3, int value4);

void CodeGenerator::patchJumpList(int list, int target)
{
    CodeGenerator* obj = reinterpret_cast<CodeGenerator*>(hkbInternal_hks_CodeGenerator_getTopFun(reinterpret_cast<Target*>(this)));
    if (target == obj->field7E8) {
        hkbInternal_hks_CodeGenerator_patchJumpsToHere(this, list);
    } else {
        hkbInternal_hks_CodeGenerator_patchJumpListAux(this, list, target, 0xff, target);
    }
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_patchJumpList

// @f4 0x141a2b7e0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:3759
namespace ns_hkbInternal_hks_CodeGenerator_patchJumpsToHere {
struct Object;

struct Object
{
    uint8_t pad0[0xc40];
    unsigned char mc40; // +0xc40
};

Object* hkbInternal_hks_CodeGenerator_getTopFun(void*);
void hkbInternal_hks_CodeGenerator_concatJumpLists(void*, void*, int);
void hkbInternal_hks_CodeGenerator_emitCurrentLabel(void*, int);

void hkbInternal_hks_CodeGenerator_patchJumpsToHere(void* apArg1, int list)
{
    hkbInternal_hks_CodeGenerator_emitCurrentLabel(apArg1, list);
    hkbInternal_hks_CodeGenerator_concatJumpLists(apArg1, &hkbInternal_hks_CodeGenerator_getTopFun(apArg1)->mc40, list);
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_patchJumpsToHere

// @f4 0x141a2b820  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:3736
namespace ns_hkbInternal_hks_CodeGenerator_checkNeedsValue {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal {
namespace hks {

class CodeGenerator
{
protected:
    unsigned int* getJumpControlInstruction(unsigned int index);
    int getJumpTarget(unsigned int index);
public:
    int checkNeedsValue(int index);
};

int CodeGenerator::checkNeedsValue(int list)
{
    while (list != -1)
    {
        unsigned int* instruction = getJumpControlInstruction(list);
        uint8_t control = ((*instruction >> 0x19) & 0x7f);
        if (control != 0x3d)
            return 1;
        list = getJumpTarget(list);
    }
    return 0;
}

}
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_checkNeedsValue

// @f4 0x141a2b880  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:3751
namespace ns_hkbInternal_hks_CodeGenerator_emitLabelledLoadbool {
namespace hkbInternal { namespace hks {
enum Opcode { OPCODE_LOADBOOL = 13 };
class CodeGenerator {
protected:
    int emitCurrentLabel();
    unsigned appendCodeABC(Opcode op, int a, int b, int c);
public:
    unsigned emitLabelledLoadbool(unsigned reg, int val, int jumpList);
};
}}

// src: PC_PDB_2019 0x141a2b880
unsigned hkbInternal::hks::CodeGenerator::emitLabelledLoadbool(unsigned reg, int val, int jumpList) {
    emitCurrentLabel();
    return appendCodeABC(OPCODE_LOADBOOL, reg, val != 0, jumpList);
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_emitLabelledLoadbool

// @f4 0x141a2b8e0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:3766
namespace ns_hkbInternal_hks_CodeGenerator_patchJumpListAux {
namespace hkbInternal {
namespace hks {

// Turns the parser's events into bytecode for the behavior Lua VM.  src: PC_PDB_2019
class CodeGenerator {
protected:
    void setJumpTarget(unsigned int pc, int target);
    int getJumpTarget(unsigned int pc);
    int patchTestsetToRegister(unsigned int pc, unsigned int reg);
    void patchJumpListAux(int list, int vtarget, unsigned int reg, int dtarget);
};

// Walks a list of pending jumps, sending each to vtarget when its test-and-set can deliver
// its value into reg and to dtarget otherwise.
// src: PC_PDB_2019 0x141a2b8e0
void CodeGenerator::patchJumpListAux(int list, int vtarget, unsigned int reg, int dtarget)
{
    while (list != -1) {
        int next = getJumpTarget(list);
        if (patchTestsetToRegister(list, reg))
            setJumpTarget(list, vtarget);
        else
            setJumpTarget(list, dtarget);
        list = next;
    }
}

}
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_patchJumpListAux

// @f4 0x141a2b970  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:3786
namespace ns_hkbInternal_hks_CodeGenerator_dischargeCurrentJumps {
// src: PC_PDB_2019 0x141a2b970
struct FunctionGenerationState { char pad0[0x7e8]; int m_a; char pad1[0xc40 - 0x7ec]; int m_pendingJumps; };
FunctionGenerationState& hkbInternal_hks_CodeGenerator_getTopFun(const CodeGenerator* cg);
void hkbInternal_hks_CodeGenerator_patchJumpListAux(CodeGenerator* cg, int a, int b, unsigned int c, int d);
void hkbInternal_hks_CodeGenerator_dischargeCurrentJumps(CodeGenerator* self)
{
  hkbInternal_hks_CodeGenerator_patchJumpListAux(self, hkbInternal_hks_CodeGenerator_getTopFun(self).m_pendingJumps, hkbInternal_hks_CodeGenerator_getTopFun(self).m_a, 0xff, hkbInternal_hks_CodeGenerator_getTopFun(self).m_a);
  hkbInternal_hks_CodeGenerator_getTopFun(self).m_pendingJumps = -1;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_dischargeCurrentJumps

// @f4 0x141a2b9f0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:3889
namespace ns_hkbInternal_hks_CodeGenerator_int2fb {
uint32_t hkbInternal_hks_CodeGenerator_int2fb(void* unused, uint32_t x)
{
    uint32_t result = 0;
    uint32_t v = x;

    if (v >= 0x10)
    {
        do
        {
            v = (v + 1) >> 1;
            ++result;
        } while (v >= 0x10);
    }

    if (v < 8)
        return v;

    return (result << 3) + 8 | (v - 8);
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_int2fb

// @f4 0x141a2ba30  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:3900
namespace ns_hkbInternal_hks_CodeGenerator_signalError_hkbScriptInternal {
struct CodeGenerator;
struct CompilerStateInterface;

struct CodeGenerator
{
    uint8_t pad0[0x20];
    CompilerStateInterface* m20; // +0x20
    void signalError();
};

struct CompilerStateInterface
{
    virtual void vf0();
    virtual void vf1();
};


void CodeGenerator::signalError()
{
    m20->vf1();
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_signalError_hkbScriptInternal

// @f4 0x141a2ba50  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:3905
extern void hkbInternal_hkss_stringPrint(uint64_t, uint64_t, uint64_t, uint64_t);
extern void hkbInternal_hks_CodeGenerator_signalError_hkbScriptInternal(uint64_t, uint64_t);

void hkbInternal_hks_CodeGenerator_signalError_InternString_hkbScriptInternal(uint64_t self,uint64_t fmt,int64_t s1)
{
  uint8_t buffer408 [1024];

  hkbInternal_hkss_stringPrint((uint64_t)(buffer408), (uint64_t)(0x400), (uint64_t)(fmt), (uint64_t)(s1 + 0x14));
  hkbInternal_hks_CodeGenerator_signalError_hkbScriptInternal((uint64_t)(self), (uint64_t)(buffer408));
  return;
}

// @f4 0x141a2ba90  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:3913
namespace ns_hkbInternal_hks_CodeGenerator_signalError_hkbScriptInternal_2 {
extern void hkbInternal_hkss_stringPrint(uint64_t, uint64_t, uint64_t, uint64_t);
extern void hkbInternal_hks_CodeGenerator_signalError_hkbScriptInternal(uint64_t, uint64_t);

void hkbInternal_hks_CodeGenerator_signalError_hkbScriptInternal_2(uint64_t self,uint64_t fmt,uint64_t s1)
{
  uint8_t tmp [1024];

  hkbInternal_hkss_stringPrint((uint64_t)(tmp), (uint64_t)(0x400), (uint64_t)(fmt), (uint64_t)(s1));
  hkbInternal_hks_CodeGenerator_signalError_hkbScriptInternal((uint64_t)(self), (uint64_t)(tmp));
  return;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_signalError_hkbScriptInternal_2

// @f4 0x141a2bad0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:3921
extern void hkbInternal_hkss_stringPrint(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
extern void hkbInternal_hks_CodeGenerator_signalError_hkbScriptInternal(uint64_t, uint64_t);

void hkbInternal_hks_CodeGenerator_signalError_InternString_hkbScriptInternal_2(uint64_t self,uint64_t fmt,int64_t s1,int64_t s2)
{
  uint8_t buffer408 [1024];

  hkbInternal_hkss_stringPrint((uint64_t)(buffer408), (uint64_t)(0x400), (uint64_t)(fmt), (uint64_t)(s1 + 0x14), (uint64_t)(s2 + 0x14));
  hkbInternal_hks_CodeGenerator_signalError_hkbScriptInternal((uint64_t)(self), (uint64_t)(buffer408));
  return;
}

// @f4 0x141a2bb20  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:3929
namespace ns_hkbInternal_hks_CodeGenerator_signalError_InternString_hkbScriptInternal_3 {
extern void hkbInternal_hkss_stringPrint(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
extern void hkbInternal_hks_CodeGenerator_signalError_hkbScriptInternal(uint64_t, uint64_t);

void hkbInternal_hks_CodeGenerator_signalError_InternString_hkbScriptInternal_3(uint64_t self,uint64_t fmt,int64_t s1,int64_t s2, int64_t s3)
{
  uint8_t tmp [1024];

  hkbInternal_hkss_stringPrint((uint64_t)(tmp), (uint64_t)(0x400), (uint64_t)(fmt), (uint64_t)(s1 + 0x14), (uint64_t)(s2 + 0x14), (uint64_t)(s3 + 0x14));
  hkbInternal_hks_CodeGenerator_signalError_hkbScriptInternal((uint64_t)(self), (uint64_t)(tmp));
  return;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_signalError_InternString_hkbScriptInternal_3

// @f4 0x141a2bb80  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:3937
namespace ns_hkbInternal_hks_CodeGenerator_signalError_HksObjectType {
struct LocalBuffer
{
    uint8_t data[0x400];
};

extern uint64_t hkbInternal_hks_s_compilerTypeName_2[];

void hkbInternal_hkss_stringPrint(LocalBuffer* buffer, uint32_t size, void* source, const char* suffix, uint64_t tag);
void hkbInternal_hks_CodeGenerator_signalError_hkbScriptInternal(void*,void*);

void hkbInternal_hks_CodeGenerator_signalError_HksObjectType(void* object, void* fmt, const char* s1, int objType)
{
    LocalBuffer tmp;
    uint64_t tag = hkbInternal_hks_s_compilerTypeName_2[(int64_t)objType];

    hkbInternal_hkss_stringPrint(&tmp, 0x400, fmt, s1 + 0x14, tag);
    hkbInternal_hks_CodeGenerator_signalError_hkbScriptInternal(object, (void*)&tmp);
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_signalError_HksObjectType

// @f4 0x141a2bbe0  Havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.cpp:812
namespace ns_hkbInternal_hks_CodeGenerator_buildFunctionName {
// src: PC_PDB_2019 0x141a2bbe0
namespace hkbInternal {
namespace hks {

class InternString {
public:
    char m_hdr[8];
    unsigned __int64 m_lengthbits;
    unsigned int m_hash;
    char m_data[36];
};

struct LuaImpl;

} // namespace hks

struct lua_State {
    char m_pad[16];
    hks::LuaImpl* m_impl;
};

namespace hks {

struct StringTable {
    InternString* internPinned(lua_State* state, const char* buffer, unsigned __int64 length);
};

struct LuaImpl {
    char m_pad[0x1a8];
    StringTable m_stringTable;
};

template <typename T, int A, int B>
class HksDynamicVector {
public:
    void reset();

    struct Chunk {
        char m_pad[0x40];
        T* m_data;
        Chunk* m_next;
    };

    char m_pad0[96];
    Chunk* m_first;
    Chunk* m_last;
    unsigned __int64 m_count;
    T* m_end;
    char m_pad1[16];
};

class CodeGenerator {
public:
    struct NamePart {
        InternString* m_name;
        int m_kind;
        int m_pad;
    };

    InternString* buildFunctionName();

private:
    char m_pad0[16];
    lua_State* m_state;
    char m_pad1[1240 - 24];
    HksDynamicVector<NamePart, 4, 2> m_functionNameStack;
};

InternString* CodeGenerator::buildFunctionName()
{
    char buffer[512];
    unsigned __int64 length = 0;
    HksDynamicVector<NamePart, 4, 2>* functionNameStack = &m_functionNameStack;

    if (functionNameStack->m_count != 0) {
        HksDynamicVector<NamePart, 4, 2>::Chunk* chunk = functionNameStack->m_first;
        NamePart* elem = chunk->m_data;
        if (elem != nullptr) {
            NamePart* end = functionNameStack->m_end;
            for (;;) {
                switch (elem->m_kind) {
                case 1:
                    buffer[length++] = '.';
                    break;
                case 2:
                    buffer[length++] = ':';
                    break;
                default:
                    break;
                }
                {
                    unsigned __int64 partLength = elem->m_name->m_lengthbits & 0x3fffffffffffffffULL;
                    unsigned __int64 copyLength = 0x200 - length;
                    if (partLength < copyLength)
                        copyLength = partLength;
                    memcpy(buffer + length, elem->m_name->m_data, copyLength);
                    length += copyLength;
                }
                if (elem == chunk->m_data + 3) {
                    chunk = chunk->m_next;
                    if (chunk != nullptr) {
                        elem = chunk->m_data;
                    } else {
                        elem = nullptr;
                        chunk = nullptr;
                    }
                } else {
                    ++elem;
                }
                if (elem == end)
                    break;
                if (elem == nullptr)
                    break;
            }
        }
    }

    functionNameStack->reset();

    buffer[length < 0x1ff ? length : 0x1ff] = 0;

    if (length != 0)
        return m_state->m_impl->m_stringTable.internPinned(m_state, buffer, length);

    return nullptr;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_CodeGenerator_buildFunctionName

// @f4 0x141a2bd50  Havok/script/vm/virtualmachine/compiler/CompilerStateInterface.cpp:41
namespace ns_hkbInternal_hks_SimpleCompilerState_signalError_CompilerToken {
// hkbInternal::hks::SimpleCompilerState::signalError(const char*, const CompilerToken&)
// src: PC_PDB_2019 0x141a2bd50 (Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp)
// Pushes "<source>:<line>: <message>" (plus " near '<token>'" for a real token) and raises a syntax error.

namespace hkbInternal
{
    struct lua_State;

    // src: Havok Script (lua_Debug, the Lua 5.1 activation record with Havok Script's extra fields)
    struct lua_Debug
    {
        int event;                   // 000
        const char* name;            // 008
        const char* namewhat;        // 010
        const char* what;            // 018
        const char* source;          // 020
        int currentline;             // 028
        int nups;                    // 02c
        int nparams;                 // 030
        int ishksfunc;               // 034
        int linedefined;             // 038
        int lastlinedefined;         // 03c
        char short_src[512];         // 040
        int callstack_level;         // 240
        int is_tail_call;            // 244
    };

    // src: reasoned (Havok Script error codes; the compiler raises -4)
    enum HksError
    {
        HKS_ERRSYNTAX = -4
    };

    void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);
    const char* hksi_lua_pushfstring(lua_State* s, const char* fmt, ...);
    void hksi_lua_concat(lua_State* s, int n);
    int hksi_hks_error(lua_State* s, HksError err);

namespace hks
{
    void fillInShortSource(char* out, size_t bufflen, const char* source);

    struct HksObject
    {
        unsigned int t;
        void* v;
    };

    // src: Havok Script (CallStack, reduced)
    class CallStack
    {
    public:
        void growApiStack(lua_State* s, int size);

        void* m_records;       // 00
        void* m_lastrecord;    // 08
        void* m_current;       // 10
        void* m_current_lua_pc;   // 18
        void* m_hook_return_addr; // 20
        int m_hook_level;         // 28
    };

    // src: Havok Script (ApiStack)
    struct ApiStack
    {
        HksObject* top;         // 00
        HksObject* base;        // 08
        HksObject* alloc_top;   // 10
        HksObject* bottom;      // 18
    };

    // src: Havok Script (InternString: header, then the characters at +0x14)
    class InternString
    {
    public:
        const char* getData() const { return m_data; }

        void* m_next;            // 00
        size_t m_lengthBits;     // 08
        unsigned int m_hash;     // 10
        char m_data[1];          // 14
    };

    class CompilerToken
    {
    public:
        int m_id;   // 00
        union
        {
            float m_number;
            InternString* m_string;
            unsigned __int64 m_literalInt;
        };          // 08
    };

    class CompilerLexer;

    // src: RTTI (vtable of SimpleCompilerState; slot names from the shared symbol map, 6 and 7 unnamed)
    class CompilerStateInterface
    {
    public:
        virtual ~CompilerStateInterface() {}
        virtual void signalError(const char* message, const CompilerToken& token) = 0;
        virtual void signalError(const char* message) = 0;
        virtual unsigned int getCurrentLine() = 0;
        virtual InternString* getSourceName() = 0;
        virtual unsigned int getLastLine() = 0;
        virtual void VirtualSlot06() = 0;
        virtual void VirtualSlot07() = 0;
        virtual CompilerLexer* getLexer() const = 0;
    };
}

    struct lua_State
    {
        void* m_header[2];            // 00
        void* m_global;               // 10
        hks::CallStack m_callStack;   // 18
        hks::ApiStack m_apistack;     // 48
    };

namespace hks
{
    inline void checkApiStack(lua_State* s, int n)
    {
        if (s->m_apistack.top + n > s->m_apistack.alloc_top)
            s->m_callStack.growApiStack(s, n);
    }

    class SimpleCompilerState : public CompilerStateInterface
    {
    public:
        virtual void signalError(const char* message, const CompilerToken& token);
        virtual void signalError(const char* message);
        virtual unsigned int getCurrentLine();
        virtual InternString* getSourceName();
        virtual unsigned int getLastLine();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual CompilerLexer* getLexer() const;
        virtual void pushTokenText(const CompilerToken& token);

        lua_State* m_state;                    // 08
        CompilerLexer* m_lexer;                // 10
        InternString* m_internedSourceName;    // 18
    };

    void SimpleCompilerState::signalError(const char* message, const CompilerToken& token)
    {
        checkApiStack(m_state, 4);
        lua_Debug db;
        db.source = getSourceName()->getData();
        fillInShortSource(db.short_src, sizeof(db.short_src), db.source);
        hksi_lua_pushfstring(m_state, "%s:%d: %s", db.short_src, getCurrentLine(), message);
        if (token.m_id > 0)
        {
            hksi_lua_pushlstring(m_state, " near '", 7);
            pushTokenText(token);
            hksi_lua_pushlstring(m_state, "'", 1);
            hksi_lua_concat(m_state, 4);
        }
        hksi_hks_error(m_state, HKS_ERRSYNTAX);
    }
}
}
}   // namespace ns_hkbInternal_hks_SimpleCompilerState_signalError_CompilerToken

// @f4 0x141a2be50  Havok/script/vm/virtualmachine/compiler/CompilerStateInterface.cpp:62
namespace ns_hkbInternal_hks_SimpleCompilerState_signalError_hkbScriptInternal {
typedef uint64_t (*Callback0R)(void);
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_SimpleCompilerState_signalError_hkbScriptInternal(int64_t *self,uint64_t message)
{
  int64_t value1;
  uint64_t value2;

  value1 = *self;
  value2 = ((Callback0R)(*(uint64_t *)(value1 + 0x38)))();
                     ((Callback3V)(*(uint64_t *)(value1 + 0x10)))((uint64_t)(self), (uint64_t)(message), (uint64_t)(value2));
  return;
}
}   // namespace ns_hkbInternal_hks_SimpleCompilerState_signalError_hkbScriptInternal

// @f4 0x141a2be90  Havok/script/vm/virtualmachine/compiler/CompilerStateInterface.cpp:67
namespace ns_hkbInternal_hks_SimpleCompilerState_getCurrentLine {
struct SimpleCompilerState;

struct SimpleCompilerState
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkbInternal_hks_CompilerLexer_getLineNumber(void*);

void hkbInternal_hks_SimpleCompilerState_getCurrentLine(SimpleCompilerState* apArg1)
{
    hkbInternal_hks_CompilerLexer_getLineNumber(apArg1->m10);
}
}   // namespace ns_hkbInternal_hks_SimpleCompilerState_getCurrentLine

// @f4 0x141a2bea0  Havok/script/vm/virtualmachine/compiler/CompilerStateInterface.cpp:72
namespace ns_hkbInternal_hks_SimpleCompilerState_getSourceName {
// src: PC_PDB_2019 0x141a2bea0
struct InternString;
struct lua_State;
struct StringTable;
struct CompilerLexer;
struct GlobalState { char pad[0x1a8]; char stringTable; };
struct LuaStateG { char pad[0x10]; GlobalState* m_global; };
const char* hkbInternal_hks_CompilerLexer_getSourceName(const CompilerLexer* lexer);
InternString* hkbInternal_hks_StringTable_internPinned(void* table, lua_State* L, const char* s, unsigned long long len);

struct SimpleCompilerState {
  virtual void v0();
  lua_State* m_state;
  CompilerLexer* m_lexer;
  InternString* m_internedSourceName;
  InternString* getSourceName();
};
InternString* hkbInternal_hks_SimpleCompilerState_getSourceName(SimpleCompilerState* self)
{
  if (!self->m_internedSourceName) {
    unsigned long long len = strlen(hkbInternal_hks_CompilerLexer_getSourceName(self->m_lexer));
    const char* name = hkbInternal_hks_CompilerLexer_getSourceName(self->m_lexer);
    lua_State* L = self->m_state;
    self->m_internedSourceName = hkbInternal_hks_StringTable_internPinned(&((LuaStateG*)L)->m_global->stringTable, L, name, len);
  }
  return self->m_internedSourceName;
}
}   // namespace ns_hkbInternal_hks_SimpleCompilerState_getSourceName

// @f4 0x141a2bf10  Havok/script/vm/virtualmachine/compiler/CompilerStateInterface.cpp:81
namespace ns_hkbInternal_hks_SimpleCompilerState_getLastLine {
struct SimpleCompilerState;
struct CompilerLexer;

struct SimpleCompilerState
{
    uint8_t pad0[0x10];
    CompilerLexer* m10; // +0x10
};

struct CompilerLexer
{
    uint8_t pad0[0x5c];
    int m5c; // +0x5c
};


int hkbInternal_hks_SimpleCompilerState_getLastLine(SimpleCompilerState* apArg1)
{
    return apArg1->m10->m5c;
}
}   // namespace ns_hkbInternal_hks_SimpleCompilerState_getLastLine

// @f4 0x141a2bf20  Havok/script/vm/virtualmachine/compiler/CompilerStateInterface.cpp:19
namespace ns_hkbInternal_hks_SimpleCompilerState_pushTokenText {
namespace hkbInternal {
struct lua_State;

void hksi_lua_pushlstring(lua_State* state, const char* text, size_t length);

namespace hks {
struct InternString;

class CompilerToken {
public:
    int m_id;
    int unk04;
    union {
        float m_number;
        InternString* m_string;
        uint64_t m_literalInt;
    };

    void toString(char* buffer, size_t size) const;
};

class HksCharacterBuffer {
public:
    const char* getBuffer() const;
};

class CompilerLexer {
public:
};

class CompilerStateInterface {
public:
    virtual ~CompilerStateInterface();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void pushTokenText(const CompilerToken& token);
};

class SimpleCompilerState : public CompilerStateInterface {
public:
    lua_State* m_state;
    CompilerLexer* m_lexer;
    InternString* m_internedSourceName;

    virtual void pushTokenText(const CompilerToken& token);
};
}
}

hkbInternal::hks::HksCharacterBuffer* hkbInternal_hks_CompilerLexer_getCurrentTokBuffer(hkbInternal::hks::CompilerLexer* lexer);
size_t hkbInternal_hks_HksCharacterBuffer_getDataLen(const hkbInternal::hks::HksCharacterBuffer* buffer);

// src: PC_PDB_2019 0x141a2bf20
void hkbInternal::hks::SimpleCompilerState::pushTokenText(const CompilerToken& token) {
    char outBuffer[129];
    switch (token.m_id) {
    case 0x40001f:
    case 0x400022:
    case 0x400023: {
        HksCharacterBuffer* tokBuffer = hkbInternal_hks_CompilerLexer_getCurrentTokBuffer(m_lexer);
        size_t length = hkbInternal_hks_HksCharacterBuffer_getDataLen(tokBuffer);
        const char* text = tokBuffer->getBuffer();
        hksi_lua_pushlstring(m_state, text, length);
        break;
    }
    default: {
        token.toString(outBuffer, 128);
        hksi_lua_pushlstring(m_state, outBuffer, strlen(outBuffer));
        break;
    }
    }
}
}   // namespace ns_hkbInternal_hks_SimpleCompilerState_pushTokenText

// @f4 0x141a2bfe0  Havok/script/vm/virtualmachine/compiler/Preprocessor.cpp:214
namespace ns_hkbInternal_hks_Preprocessor_PreprocessorStateProxy_pushTokenText {
namespace hkbInternal
{
struct hksInstruction;
union HksValue
{
    void* ptr;
    float number;
};
struct HksObject
{
    unsigned t;
    HksValue v;
};

namespace hks
{

class GenericChunkHeader
{
    uintptr_t flags;
};
class ChunkHeader : public GenericChunkHeader
{
    ChunkHeader* m_next;
};
class HksGlobal;
class CallStack
{
    struct ActivationRecord;
    ActivationRecord* records;
    ActivationRecord* last;
    ActivationRecord* current;
    const hksInstruction* currentPC;
    const hksInstruction* hookReturnAddress;
    int hookLevel;
};
struct ApiStack
{
    HksObject* top;
    HksObject* base;
};
class InternString : public GenericChunkHeader
{
    uint64_t lengthAndFlags;
    unsigned hash;
public:
    char text[1];
};
}

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

const char* hks_obj_tolstring(lua_State*, HksObject*, size_t*);
void hksi_lua_pushlstring(lua_State*, const char*, size_t);

inline void lua_pushstring(lua_State* state, const char* text)
{
    if (!text)
    {
        HksObject* top = state->m_apistack.top;
        top->t = 0;
        state->m_apistack.top = top + 1;
    }
    else
        hksi_lua_pushlstring(state, text, strlen(text));
}

namespace hks
{
class CompilerToken
{
public:
    int m_id;
    union
    {
        float m_number;
        InternString* m_string;
    };
    void toString(char*, size_t) const;
};

class SimpleCompilerState
{
public:
    virtual void pushTokenText(const CompilerToken&);
protected:
    lua_State* state;
};

class Preprocessor
{
public:
    class PreprocessorStateProxy : public SimpleCompilerState
    {
    public:
        virtual void pushTokenText(const CompilerToken& token);
    };
};

// src: PC_PDB_2019 0x141a2bfe0
void Preprocessor::PreprocessorStateProxy::pushTokenText(const CompilerToken& token)
{
    switch (token.m_id)
    {
    case 0x40001f:
    {
        lua_State* s = state;
        float value = token.m_number;
        HksObject* top = s->m_apistack.top;
        top->v.number = value;
        top->t = 3;
        s->m_apistack.top = top + 1;

        HksObject* number = state->m_apistack.top - 1;
        const char* text = number < state->m_apistack.base ? 0 : hks_obj_tolstring(state, number, 0);
        lua_pushstring(state, text);

        s = state;
        top = s->m_apistack.top;
        for (ptrdiff_t i = -2; i < 0; ++i)
            top[i] = top[i + 1];
        s->m_apistack.top = top - 1;
        break;
    }
    case 0x400022:
    case 0x400023:
        lua_pushstring(state, token.m_string->text);
        break;
    default:
        char outBuffer[144];
        token.toString(outBuffer, 128);
        lua_pushstring(state, outBuffer);
    }
}
}
}
}   // namespace ns_hkbInternal_hks_Preprocessor_PreprocessorStateProxy_pushTokenText

// @f4 0x141a2c140  Havok/script/vm/virtualmachine/compiler/Preprocessor.cpp:56
namespace ns_hkbInternal_hks_Preprocessor_ctor {
namespace hkbInternal {

struct HksCompilerSettings {
    uint64_t unk00;
    const char** stripNames;
    size_t getStripSize() const;
};

struct lua_State;

namespace hks {

class InternString;

struct StringTable {
    InternString* internPinned(hkbInternal::lua_State* L, const char* str, size_t len);
};

enum AllocTypes {
    ALLOC_STRIP_NAMES = 0x23
};

void* getMemoryNoHeader(hkbInternal::lua_State* L, size_t size, AllocTypes type);

class CompilerParseAcceptor;

class CompilerStateInterface {
public:
    virtual void vfunc0() = 0;
    virtual void vfunc1() = 0;
    virtual void vfunc2() = 0;
    virtual void vfunc3() = 0;
    virtual void vfunc4() = 0;
    virtual void vfunc5() = 0;
    virtual void vfunc6() = 0;
    virtual void vfunc7() = 0;
    virtual void* getState() = 0;
};

} // namespace hks

struct GlobalState {
    uint8_t pad00[0x1a8];
    hks::StringTable stringTable;
};

struct lua_State {
    uint8_t pad00[0x10];
    GlobalState* globalState;
};

namespace hks {

struct PreprocessorBuffer {
    uint8_t storage[0x1960];
    uint8_t* ptr;
    size_t size;
    size_t capacity;

    PreprocessorBuffer() : ptr(storage), size(0), capacity(0) {}
};

struct TokenStream {
    lua_State* state;
    PreprocessorBuffer buffer;
    PreprocessorBuffer* bufA;
    PreprocessorBuffer* bufB;
    void* unk10;
    uint8_t* cur;
    uint32_t unk20;
    uint32_t unk24;

    TokenStream(lua_State* L)
        : state(L), buffer(), unk10(nullptr), cur(nullptr), unk20(0), unk24(0) {
        bufA = &buffer;
        bufB = &buffer;
        cur = bufA->ptr;
        unk24 = 4;
    }
};

class StateProxyBase {
public:
    virtual void vfunc0() {}
    lua_State* state;
    void* unk10;
    void* unk18;

    StateProxyBase(lua_State* L)
        : state(L), unk10(nullptr), unk18(nullptr) {}
};

class Preprocessor {
public:
    class PreprocessorStateProxy : public StateProxyBase {
    public:
        virtual void vfunc0();
        Preprocessor* owner;

        PreprocessorStateProxy(lua_State* L, CompilerStateInterface* stateInterface)
            : StateProxyBase(L) {
            unk10 = stateInterface->getState();
        }
    };

    struct StripList {
        InternString** names;
        size_t count;
        void* unk10;

        StripList() : names(nullptr), count(0), unk10(nullptr) {}
    };

    virtual void vfunc0();

    lua_State* state;
    CompilerStateInterface* stateInterface;
    CompilerParseAcceptor* acceptor;
    PreprocessorStateProxy stateProxy;
    StripList stripList;
    TokenStream stream;

    Preprocessor(lua_State* L, CompilerParseAcceptor* acceptor, const HksCompilerSettings* settings, CompilerStateInterface* stateInterface);
};

// src: PC_PDB_2019 0x141a2c140
Preprocessor::Preprocessor(lua_State* L, CompilerParseAcceptor* acceptor, const HksCompilerSettings* settings, CompilerStateInterface* stateInterface)
    : state(L)
    , stateInterface(stateInterface)
    , acceptor(acceptor)
    , stateProxy(L, stateInterface)
    , stripList()
    , stream(L) {
    stateProxy.owner = this;
    size_t count = settings->getStripSize();
    stripList.count = count;
    if (count != 0) {
        stripList.names = reinterpret_cast<InternString**>(
            getMemoryNoHeader(L, count * sizeof(InternString*), ALLOC_STRIP_NAMES));
        for (size_t i = 0; i < count; ++i) {
            const char* name = settings->stripNames[i];
            size_t len = std::strlen(name);
            stripList.names[i] = L->globalState->stringTable.internPinned(L, name, len);
        }
    }
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_Preprocessor_ctor

// @f4 0x141a2c2b0  Havok/script/vm/virtualmachine/compiler/Preprocessor.cpp:74
namespace ns_hkbInternal_hks_Preprocessor_dtor {
struct Preprocessor
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* vtable20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* buffer;
    uint64_t bufferCount;
    uint64_t unk58;
    uint64_t unk60;
};

extern void* hkbInternal_hks_Preprocessor_vftable;
extern void* hkbInternal_hks_CompilerStateInterface_vftable;
extern void* hkbInternal_hks_CompilerParseAcceptor_vftable;

void hkbInternal_hks_MemoryManager_release(void* allocator, void* buffer, uint64_t byteCount, int tag);
void hkbInternal_hks_HksDynamicDestructVector_dtor_Preprocessor(void* object);

void hkbInternal_hks_Preprocessor_dtor(Preprocessor* self)
{
    void* buffer = self->buffer;
    self->vtable = &hkbInternal_hks_Preprocessor_vftable;
    if (buffer != 0)
    {
        void* allocator = *(void**)(self->unk08 + 0x10);
        hkbInternal_hks_MemoryManager_release(allocator, buffer, self->bufferCount << 3, 0x23);
        self->buffer = 0;
    }
    hkbInternal_hks_HksDynamicDestructVector_dtor_Preprocessor((uint8_t*)self + 0x60);
    self->vtable20 = &hkbInternal_hks_CompilerStateInterface_vftable;
    self->vtable = &hkbInternal_hks_CompilerParseAcceptor_vftable;
}
}   // namespace ns_hkbInternal_hks_Preprocessor_dtor

// @f4 0x141a2c320  Havok/script/vm/virtualmachine/compiler/Preprocessor.cpp:520
namespace ns_hkbInternal_hks_Preprocessor_getCompiledFunction {
struct Preprocessor;
struct CompilerParseAcceptor;

struct Preprocessor
{
    uint8_t pad0[0x18];
    CompilerParseAcceptor* m18; // +0x18
};

struct CompilerParseAcceptor
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
};


void hkbInternal_hks_Preprocessor_getCompiledFunction(Preprocessor* apArg1)
{
    apArg1->m18->vf146();
}
}   // namespace ns_hkbInternal_hks_Preprocessor_getCompiledFunction

// @f4 0x141a2c340  Havok/script/vm/virtualmachine/compiler/Preprocessor.cpp:206
namespace ns_hkbInternal_hks_Preprocessor_setStateInterface {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal {
namespace hks {

class CompilerStateInterface
{
};

class Context
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3a0();
    virtual void unknown3a8();
    virtual void unknown3b0();
    virtual void unknown3b8();
    virtual void unknown3c0();
    virtual void unknown3c8();
    virtual void unknown3d0();
    virtual void unknown3d8();
    virtual void unknown3e0();
    virtual void unknown3e8();
    virtual void unknown3f0();
    virtual void unknown3f8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual void unknown460();
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual void unknown498(CompilerStateInterface* state);
};

class Preprocessor
{
public:
    uint8_t unknown000[0x10];
    CompilerStateInterface* state;
    Context* context;
};

}
}

hkbInternal::hks::CompilerStateInterface* hkbInternal_hks_Preprocessor_setStateInterface(
    hkbInternal::hks::Preprocessor* object,
    hkbInternal::hks::CompilerStateInterface* newInterface)
{
    hkbInternal::hks::CompilerStateInterface* previous = object->state;
    object->state = newInterface;
    object->context->unknown498(newInterface);
    return previous;
}
}   // namespace ns_hkbInternal_hks_Preprocessor_setStateInterface

// @f4 0x141a2c370  Havok/script/vm/virtualmachine/compiler/Preprocessor.cpp:83
namespace ns_hkbInternal_hks_Preprocessor_Action_init {
typedef uint64_t (*Callback1R)(uint64_t);

void hkbInternal_hks_Preprocessor_Action_init(uint32_t *self,uint32_t type,int64_t *stateInterface)
{
  uint32_t value1;
  uint64_t *value2;

  *self = type;
  value1 = (uint32_t)(((Callback1R)(*(uint64_t *)(*stateInterface + 0x18)))((uint64_t)(stateInterface)));
  self[1] = value1;
  value1 = (uint32_t)(((Callback1R)(*(uint64_t *)(*stateInterface + 0x28)))((uint64_t)(stateInterface)));
  self[2] = value1;
  value2 = (uint64_t *)((Callback1R)(*(uint64_t *)(*stateInterface + 0x38)))((uint64_t)(stateInterface));
  *(uint64_t *)(self + 4) = *value2;
  *(uint64_t *)(self + 6) = value2[1];
  return;
}
}   // namespace ns_hkbInternal_hks_Preprocessor_Action_init

// @f4 0x141a2c3d0  Havok/script/vm/virtualmachine/compiler/Preprocessor.cpp:91
namespace ns_hkbInternal_hks_Preprocessor_Action_initBool {
typedef uint64_t (*Callback1R)(uint64_t);

void hkbInternal_hks_Preprocessor_Action_initBool(uint32_t *self,uint32_t type,int64_t *stateInterface,int arg1)
{
  uint64_t value1;
  uint32_t value2;
  uint64_t *value3;

  *self = type;
  value2 = (uint32_t)(((Callback1R)(*(uint64_t *)(*stateInterface + 0x18)))((uint64_t)(stateInterface)));
  self[1] = value2;
  value2 = (uint32_t)(((Callback1R)(*(uint64_t *)(*stateInterface + 0x28)))((uint64_t)(stateInterface)));
  self[2] = value2;
  value3 = (uint64_t *)((Callback1R)(*(uint64_t *)(*stateInterface + 0x38)))((uint64_t)(stateInterface));
  *(uint64_t *)(self + 4) = *value3;
  value1 = value3[1];
  self[8] = arg1;
  *(uint64_t *)(self + 6) = value1;
  return;
}
}   // namespace ns_hkbInternal_hks_Preprocessor_Action_initBool

// @f4 0x141a2c440  Havok/script/vm/virtualmachine/compiler/Preprocessor.cpp:100
namespace ns_hkbInternal_hks_Preprocessor_Action_initUint {
typedef uint64_t (*Callback1R)(uint64_t);

void hkbInternal_hks_Preprocessor_Action_initUint(uint32_t *self,uint32_t type,int64_t *stateInterface,uint32_t arg1)
{
  uint64_t value1;
  uint32_t value2;
  uint64_t *value3;

  *self = type;
  value2 = (uint32_t)(((Callback1R)(*(uint64_t *)(*stateInterface + 0x18)))((uint64_t)(stateInterface)));
  self[1] = value2;
  value2 = (uint32_t)(((Callback1R)(*(uint64_t *)(*stateInterface + 0x28)))((uint64_t)(stateInterface)));
  self[2] = value2;
  value3 = (uint64_t *)((Callback1R)(*(uint64_t *)(*stateInterface + 0x38)))((uint64_t)(stateInterface));
  *(uint64_t *)(self + 4) = *value3;
  value1 = value3[1];
  self[8] = arg1;
  *(uint64_t *)(self + 6) = value1;
  return;
}
}   // namespace ns_hkbInternal_hks_Preprocessor_Action_initUint

// @f4 0x141a2c4b0  Havok/script/vm/virtualmachine/compiler/Preprocessor.cpp:109
namespace ns_hkbInternal_hks_Preprocessor_Action_initString {
typedef uint64_t (*Callback1R)(uint64_t);

void hkbInternal_hks_Preprocessor_Action_initString(uint32_t *self,uint32_t type,int64_t *stateInterface,uint64_t arg1)
{
  uint64_t value1;
  uint32_t value2;
  uint64_t *value3;

  *self = type;
  value2 = (uint32_t)(((Callback1R)(*(uint64_t *)(*stateInterface + 0x18)))((uint64_t)(stateInterface)));
  self[1] = value2;
  value2 = (uint32_t)(((Callback1R)(*(uint64_t *)(*stateInterface + 0x28)))((uint64_t)(stateInterface)));
  self[2] = value2;
  value3 = (uint64_t *)((Callback1R)(*(uint64_t *)(*stateInterface + 0x38)))((uint64_t)(stateInterface));
  *(uint64_t *)(self + 4) = *value3;
  value1 = value3[1];
  *(uint64_t *)(self + 8) = arg1;
  *(uint64_t *)(self + 6) = value1;
  return;
}
}   // namespace ns_hkbInternal_hks_Preprocessor_Action_initString

// @f4 0x141a2c520  Havok/script/vm/virtualmachine/compiler/Preprocessor.cpp:118
namespace ns_hkbInternal_hks_Preprocessor_Action_initStringString {
// src: PC_PDB_2019 0x141a2c520
struct CompilerToken { unsigned long long a; unsigned long long b; };
class CompilerStateInterface {
public:
  virtual void VSlot0();
  virtual void VSlot1();
  virtual void VSlot2();
  virtual unsigned int Slot3();
  virtual void VSlot4();
  virtual unsigned int Slot5();
  virtual void VSlot6();
  virtual const CompilerToken* Slot7();
};
struct Action {
  unsigned int m_type; unsigned int m_currentLine; unsigned int m_lastLine; unsigned int pad;
  CompilerToken m_token; unsigned long long m_arg1; unsigned long long m_arg2;
    void initStringString(unsigned int type, CompilerStateInterface* si, unsigned long long arg1, unsigned long long arg2);
};
void Action::initStringString(unsigned int type, CompilerStateInterface* stateInterface, unsigned long long arg1, unsigned long long arg2)
{
  m_type = type;
  m_currentLine = stateInterface->Slot3();
  m_lastLine = stateInterface->Slot5();
  m_token = *stateInterface->Slot7();
  m_arg1 = arg1;
  m_arg2 = arg2;
}
}   // namespace ns_hkbInternal_hks_Preprocessor_Action_initStringString

// @f4 0x141a2c590  Havok/script/vm/virtualmachine/compiler/Preprocessor.cpp:128
namespace ns_hkbInternal_hks_Preprocessor_Action_initUint64Tid {
// src: PC_PDB_2019 0x141a2c590
struct CompilerToken { unsigned long long a; unsigned long long b; };
class CompilerStateInterface {
public:
  virtual void VSlot0();
  virtual void VSlot1();
  virtual void VSlot2();
  virtual unsigned int Slot3();
  virtual void VSlot4();
  virtual unsigned int Slot5();
  virtual void VSlot6();
  virtual const CompilerToken* Slot7();
};
struct Action {
  unsigned int m_type; unsigned int m_currentLine; unsigned int m_lastLine; unsigned int pad;
  CompilerToken m_token; unsigned long long m_arg1; unsigned int m_arg2;
    void initUint64Tid(unsigned int type, CompilerStateInterface* si, unsigned long long arg1, int arg2);
};
void Action::initUint64Tid(unsigned int type, CompilerStateInterface* stateInterface, unsigned long long arg1, int arg2)
{
  m_type = type;
  m_currentLine = stateInterface->Slot3();
  m_lastLine = stateInterface->Slot5();
  m_token = *stateInterface->Slot7();
  m_arg1 = arg1;
  m_arg2 = arg2;
}
}   // namespace ns_hkbInternal_hks_Preprocessor_Action_initUint64Tid

// @f4 0x141a2c600  Havok/script/vm/virtualmachine/compiler/Preprocessor.cpp:138
namespace ns_hkbInternal_hks_Preprocessor_Action_initBoolUint {
// src: PC_PDB_2019 0x141a2c600
namespace hkbInternal { namespace hks {
struct CompilerToken { unsigned long long a; unsigned long long b; };
class CompilerStateInterface {
public:
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual unsigned int getCurrentLine();
    virtual void v4();
    virtual unsigned int getLastLine();
    virtual void v6();
    virtual const CompilerToken* getToken();
};
struct Preprocessor {
    enum ActionType { T0 };
    struct Action {
        ActionType m_type;
        unsigned int m_currentLine;
        unsigned int m_lastLine;
        CompilerToken m_token;
        int m_arg1;
        unsigned int m_arg2;
        void initBoolUint(ActionType type, CompilerStateInterface* stateInterface, int arg1, unsigned int arg2);
    };
};
void Preprocessor::Action::initBoolUint(ActionType type, CompilerStateInterface* stateInterface, int arg1, unsigned int arg2) {
    m_type = type;
    m_currentLine = stateInterface->getCurrentLine();
    m_lastLine = stateInterface->getLastLine();
    m_token = *stateInterface->getToken();
    m_arg1 = arg1;
    m_arg2 = arg2;
}
}}
}   // namespace ns_hkbInternal_hks_Preprocessor_Action_initBoolUint

// @f4 0x141a2c670  Havok/script/vm/virtualmachine/compiler/Preprocessor.cpp:148
namespace ns_hkbInternal_hks_Preprocessor_Action_initNumber {
namespace hkbInternal { namespace hks {

struct CompilerToken
{
    uint64_t a;
    uint64_t b;
};

class CompilerStateInterface
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual uint32_t getCurrentLine();
    virtual void v4();
    virtual uint32_t getLastLine();
    virtual void v6();
    virtual const CompilerToken& getToken();
};

class Preprocessor
{
public:
    enum ActionType { ACTION_NONE };

    struct Action
    {
        void initNumber(ActionType type, CompilerStateInterface* stateInterface, float arg1);

        ActionType m_type;
        uint32_t m_currentLine;
        uint32_t m_lastLine;
        CompilerToken m_token;
        float m_number;
        char m_pad[0x30 - 0x24];
    };
};

} }

// src: PC_PDB_2019 0x141a2c670
void hkbInternal::hks::Preprocessor::Action::initNumber(ActionType type, CompilerStateInterface* stateInterface, float arg1)
{
    m_type = type;
    m_currentLine = stateInterface->getCurrentLine();
    m_lastLine = stateInterface->getLastLine();
    m_token = stateInterface->getToken();
    m_number = arg1;
}
}   // namespace ns_hkbInternal_hks_Preprocessor_Action_initNumber

// @f4 0x141a2c6e0  Havok/script/vm/virtualmachine/compiler/Preprocessor.cpp:157
namespace ns_hkbInternal_hks_Preprocessor_Action_initUnOpr {
typedef uint64_t (*Callback1R)(uint64_t);

void hkbInternal_hks_Preprocessor_Action_initUnOpr(uint32_t *self,uint32_t type,int64_t *stateInterface,uint32_t arg1)
{
  uint64_t value1;
  uint32_t value2;
  uint64_t *value3;

  *self = type;
  value2 = (uint32_t)(((Callback1R)(*(uint64_t *)(*stateInterface + 0x18)))((uint64_t)(stateInterface)));
  self[1] = value2;
  value2 = (uint32_t)(((Callback1R)(*(uint64_t *)(*stateInterface + 0x28)))((uint64_t)(stateInterface)));
  self[2] = value2;
  value3 = (uint64_t *)((Callback1R)(*(uint64_t *)(*stateInterface + 0x38)))((uint64_t)(stateInterface));
  *(uint64_t *)(self + 4) = *value3;
  value1 = value3[1];
  self[8] = arg1;
  *(uint64_t *)(self + 6) = value1;
  return;
}
}   // namespace ns_hkbInternal_hks_Preprocessor_Action_initUnOpr

// @f4 0x141a2c750  Havok/script/vm/virtualmachine/compiler/Preprocessor.cpp:166
namespace ns_hkbInternal_hks_Preprocessor_Action_initBinOpr {
typedef uint64_t (*Callback1R)(uint64_t);

void hkbInternal_hks_Preprocessor_Action_initBinOpr(uint32_t *self,uint32_t type,int64_t *stateInterface,uint32_t arg1)
{
  uint64_t value1;
  uint32_t value2;
  uint64_t *value3;

  *self = type;
  value2 = (uint32_t)(((Callback1R)(*(uint64_t *)(*stateInterface + 0x18)))((uint64_t)(stateInterface)));
  self[1] = value2;
  value2 = (uint32_t)(((Callback1R)(*(uint64_t *)(*stateInterface + 0x28)))((uint64_t)(stateInterface)));
  self[2] = value2;
  value3 = (uint64_t *)((Callback1R)(*(uint64_t *)(*stateInterface + 0x38)))((uint64_t)(stateInterface));
  *(uint64_t *)(self + 4) = *value3;
  value1 = value3[1];
  self[8] = arg1;
  *(uint64_t *)(self + 6) = value1;
  return;
}
}   // namespace ns_hkbInternal_hks_Preprocessor_Action_initBinOpr

// @f4 0x141a2c7c0  Havok/script/vm/virtualmachine/compiler/Preprocessor.cpp:175
namespace ns_hkbInternal_hks_Preprocessor_Action_dispatchAction {
// src: PC_PDB_2019 0x141a2c7c0 hkbInternal::hks::Preprocessor::Action::dispatchAction
namespace hkbInternal {
namespace hks {
struct CompilerToken { void* a; void* b; }; // src: reasoned (16 bytes, +0x10..+0x20 of Action)
class CompilerParseAcceptor {
public:
  virtual void Slot0(); // src: reasoned
  virtual void OnAction0(); // src: reasoned (action type 0)
  virtual void OnAction1(); // src: reasoned (action type 1)
  virtual void OnAction2(unsigned int); // src: reasoned (action type 2)
  virtual void OnAction3(); // src: reasoned (action type 3)
  virtual void OnAction4(); // src: reasoned (action type 4)
  virtual void OnAction5(); // src: reasoned (action type 5)
  virtual void OnAction6(); // src: reasoned (action type 6)
  virtual void OnAction7(); // src: reasoned (action type 7)
  virtual void OnAction8(); // src: reasoned (action type 8)
  virtual void OnAction9(); // src: reasoned (action type 9)
  virtual void OnAction10(); // src: reasoned (action type 10)
  virtual void OnAction11(); // src: reasoned (action type 11)
  virtual void OnAction12(); // src: reasoned (action type 12)
  virtual void OnAction13(); // src: reasoned (action type 13)
  virtual void OnAction14(); // src: reasoned (action type 14)
  virtual void OnAction15(); // src: reasoned (action type 15)
  virtual void OnAction16(); // src: reasoned (action type 16)
  virtual void OnAction17(); // src: reasoned (action type 17)
  virtual void OnAction18(); // src: reasoned (action type 18)
  virtual void OnAction19(); // src: reasoned (action type 19)
  virtual void OnAction20(); // src: reasoned (action type 20)
  virtual void OnAction21(); // src: reasoned (action type 21)
  virtual void OnAction22(); // src: reasoned (action type 22)
  virtual void OnAction23(unsigned int); // src: reasoned (action type 23)
  virtual void OnAction24(); // src: reasoned (action type 24)
  virtual void OnAction25(void*); // src: reasoned (action type 25)
  virtual void OnAction26(); // src: reasoned (action type 26)
  virtual void OnAction27(); // src: reasoned (action type 27)
  virtual void OnAction28(); // src: reasoned (action type 28)
  virtual void OnAction29(); // src: reasoned (action type 29)
  virtual void OnAction30(); // src: reasoned (action type 30)
  virtual void OnAction31(); // src: reasoned (action type 31)
  virtual void OnAction32(); // src: reasoned (action type 32)
  virtual void OnAction33(); // src: reasoned (action type 33)
  virtual void OnAction34(); // src: reasoned (action type 34)
  virtual void OnAction35(); // src: reasoned (action type 35)
  virtual void OnAction36(); // src: reasoned (action type 36)
  virtual void OnAction37(void*); // src: reasoned (action type 37)
  virtual void OnAction38(); // src: reasoned (action type 38)
  virtual void OnAction39(unsigned int); // src: reasoned (action type 39)
  virtual void OnAction40(); // src: reasoned (action type 40)
  virtual void OnAction41(); // src: reasoned (action type 41)
  virtual void OnAction42(); // src: reasoned (action type 42)
  virtual void OnAction43(); // src: reasoned (action type 43)
  virtual void OnAction44(); // src: reasoned (action type 44)
  virtual void OnAction45(); // src: reasoned (action type 45)
  virtual void OnAction46(); // src: reasoned (action type 46)
  virtual void OnAction47(unsigned int); // src: reasoned (action type 47)
  virtual void OnAction48(void*); // src: reasoned (action type 48)
  virtual void OnAction49(void*); // src: reasoned (action type 49)
  virtual void OnAction50(void*); // src: reasoned (action type 50)
  virtual void OnAction51(); // src: reasoned (action type 51)
  virtual void OnAction52(); // src: reasoned (action type 52)
  virtual void OnAction53(void*); // src: reasoned (action type 53)
  virtual void OnAction54(); // src: reasoned (action type 54)
  virtual void OnAction55(); // src: reasoned (action type 55)
  virtual void OnAction56(); // src: reasoned (action type 56)
  virtual void OnAction57(); // src: reasoned (action type 57)
  virtual void OnAction58(); // src: reasoned (action type 58)
  virtual void OnAction59(); // src: reasoned (action type 59)
  virtual void OnAction60(void*); // src: reasoned (action type 60)
  virtual void OnAction61(); // src: reasoned (action type 61)
  virtual void OnAction62(); // src: reasoned (action type 62)
  virtual void OnAction63(); // src: reasoned (action type 63)
  virtual void OnAction64(void*); // src: reasoned (action type 64)
  virtual void OnAction65(); // src: reasoned (action type 65)
  virtual void OnAction66(unsigned int); // src: reasoned (action type 66)
  virtual void OnAction67(); // src: reasoned (action type 67)
  virtual void OnAction68(); // src: reasoned (action type 68)
  virtual void OnAction69(); // src: reasoned (action type 69)
  virtual void OnAction70(unsigned int); // src: reasoned (action type 70)
  virtual void OnAction71(); // src: reasoned (action type 71)
  virtual void OnAction72(); // src: reasoned (action type 72)
  virtual void OnAction73(); // src: reasoned (action type 73)
  virtual void OnAction74(void*); // src: reasoned (action type 74)
  virtual void OnAction75(); // src: reasoned (action type 75)
  virtual void OnAction76(void*); // src: reasoned (action type 76)
  virtual void OnAction77(); // src: reasoned (action type 77)
  virtual void OnAction78(); // src: reasoned (action type 78)
  virtual void OnAction79(); // src: reasoned (action type 79)
  virtual void OnAction80(unsigned int); // src: reasoned (action type 80)
  virtual void OnAction81(); // src: reasoned (action type 81)
  virtual void OnAction82(); // src: reasoned (action type 82)
  virtual void OnAction83(void*); // src: reasoned (action type 83)
  virtual void OnAction84(); // src: reasoned (action type 84)
  virtual void OnAction85(); // src: reasoned (action type 85)
  virtual void OnAction86(unsigned int, unsigned int); // src: reasoned (action type 86)
  virtual void OnAction87(); // src: reasoned (action type 87)
  virtual void OnAction88(); // src: reasoned (action type 88)
  virtual void OnAction89(); // src: reasoned (action type 89)
  virtual void OnAction90(); // src: reasoned (action type 90)
  virtual void OnAction91(); // src: reasoned (action type 91)
  virtual void OnAction92(); // src: reasoned (action type 92)
  virtual void OnAction93(); // src: reasoned (action type 93)
  virtual void OnAction94(); // src: reasoned (action type 94)
  virtual void OnAction95(); // src: reasoned (action type 95)
  virtual void OnAction96(void*); // src: reasoned (action type 96)
  virtual void OnAction97(); // src: reasoned (action type 97)
  virtual void OnAction98(); // src: reasoned (action type 98)
  virtual void OnAction99(); // src: reasoned (action type 99)
  virtual void OnAction100(float); // src: reasoned (action type 100)
  virtual void OnAction101(void*); // src: reasoned (action type 101)
  virtual void OnAction102(void*, unsigned int); // src: reasoned (action type 102)
  virtual void OnAction103(); // src: reasoned (action type 103)
  virtual void OnAction104(); // src: reasoned (action type 104)
  virtual void OnAction105(); // src: reasoned (action type 105)
  virtual void OnAction106(); // src: reasoned (action type 106)
  virtual void OnAction107(); // src: reasoned (action type 107)
  virtual void OnAction108(); // src: reasoned (action type 108)
  virtual void OnAction109(); // src: reasoned (action type 109)
  virtual void OnAction110(); // src: reasoned (action type 110)
  virtual void OnAction111(unsigned int); // src: reasoned (action type 111)
  virtual void OnAction112(unsigned int); // src: reasoned (action type 112)
  virtual void OnAction113(unsigned int); // src: reasoned (action type 113)
  virtual void OnAction114(unsigned int); // src: reasoned (action type 114)
  virtual void OnAction115(); // src: reasoned (action type 115)
  virtual void OnAction116(); // src: reasoned (action type 116)
  virtual void OnAction117(); // src: reasoned (action type 117)
  virtual void OnAction118(); // src: reasoned (action type 118)
  virtual void OnAction119(); // src: reasoned (action type 119)
  virtual void OnAction120(void*); // src: reasoned (action type 120)
  virtual void OnAction121(unsigned int); // src: reasoned (action type 121)
  virtual void OnAction122(unsigned int); // src: reasoned (action type 122)
  virtual void OnAction123(); // src: reasoned (action type 123)
  virtual void OnAction124(); // src: reasoned (action type 124)
  virtual void OnAction125(); // src: reasoned (action type 125)
  virtual void OnAction126(unsigned int); // src: reasoned (action type 126)
  virtual void OnAction127(); // src: reasoned (action type 127)
  virtual void OnAction128(); // src: reasoned (action type 128)
  virtual void OnAction129(); // src: reasoned (action type 129)
  virtual void OnAction130(); // src: reasoned (action type 130)
  virtual void OnAction131(); // src: reasoned (action type 131)
  virtual void OnAction132(); // src: reasoned (action type 132)
  virtual void OnAction133(); // src: reasoned (action type 133)
  virtual void OnAction141(void*, void*); // src: reasoned (action type 141)
  virtual void OnAction142(void*, void*); // src: reasoned (action type 142)
  virtual void OnAction143(void*, void*); // src: reasoned (action type 143)
  virtual void OnAction144(void*, void*); // src: reasoned (action type 144)
  virtual void OnAction134(void*); // src: reasoned (action type 134)
  virtual void OnAction135(); // src: reasoned (action type 135)
  virtual void OnAction136(void*); // src: reasoned (action type 136)
  virtual void OnAction137(void*, void*); // src: reasoned (action type 137)
  virtual void OnAction138(); // src: reasoned (action type 138)
  virtual void OnAction139(void*); // src: reasoned (action type 139)
  virtual void OnAction140(); // src: reasoned (action type 140)
};
class Preprocessor {
public:
  enum ActionType { ACTION_FIRST = 0 }; // src: reasoned
  struct Action {
    ActionType m_type;
    unsigned int m_currentLine;
    unsigned int m_lastLine;
    CompilerToken m_token;
    union {
      struct { unsigned int a; unsigned int b; } u;
      struct { void* a; void* b; } p;
      struct { void* a; unsigned int b; } pi;
      float f;
    } m_args;
    void dispatchAction(CompilerParseAcceptor* acceptor);
  };
};
void Preprocessor::Action::dispatchAction(CompilerParseAcceptor* acceptor)
{
  switch (m_type) {
  case 0: acceptor->OnAction0(); break;
  case 1: acceptor->OnAction1(); break;
  case 2: acceptor->OnAction2(m_args.u.a); break;
  case 3: acceptor->OnAction3(); break;
  case 4: acceptor->OnAction4(); break;
  case 5: acceptor->OnAction5(); break;
  case 6: acceptor->OnAction6(); break;
  case 7: acceptor->OnAction7(); break;
  case 8: acceptor->OnAction8(); break;
  case 9: acceptor->OnAction9(); break;
  case 10: acceptor->OnAction10(); break;
  case 11: acceptor->OnAction11(); break;
  case 12: acceptor->OnAction12(); break;
  case 13: acceptor->OnAction13(); break;
  case 14: acceptor->OnAction14(); break;
  case 15: acceptor->OnAction15(); break;
  case 16: acceptor->OnAction16(); break;
  case 17: acceptor->OnAction17(); break;
  case 18: acceptor->OnAction18(); break;
  case 19: acceptor->OnAction19(); break;
  case 20: acceptor->OnAction20(); break;
  case 21: acceptor->OnAction21(); break;
  case 22: acceptor->OnAction22(); break;
  case 23: acceptor->OnAction23(m_args.u.a); break;
  case 24: acceptor->OnAction24(); break;
  case 25: acceptor->OnAction25(m_args.p.a); break;
  case 26: acceptor->OnAction26(); break;
  case 27: acceptor->OnAction27(); break;
  case 28: acceptor->OnAction28(); break;
  case 29: acceptor->OnAction29(); break;
  case 30: acceptor->OnAction30(); break;
  case 31: acceptor->OnAction31(); break;
  case 32: acceptor->OnAction32(); break;
  case 33: acceptor->OnAction33(); break;
  case 34: acceptor->OnAction34(); break;
  case 35: acceptor->OnAction35(); break;
  case 36: acceptor->OnAction36(); break;
  case 37: acceptor->OnAction37(m_args.p.a); break;
  case 38: acceptor->OnAction38(); break;
  case 39: acceptor->OnAction39(m_args.u.a); break;
  case 40: acceptor->OnAction40(); break;
  case 41: acceptor->OnAction41(); break;
  case 42: acceptor->OnAction42(); break;
  case 43: acceptor->OnAction43(); break;
  case 44: acceptor->OnAction44(); break;
  case 45: acceptor->OnAction45(); break;
  case 46: acceptor->OnAction46(); break;
  case 47: acceptor->OnAction47(m_args.u.a); break;
  case 48: acceptor->OnAction48(m_args.p.a); break;
  case 49: acceptor->OnAction49(m_args.p.a); break;
  case 50: acceptor->OnAction50(m_args.p.a); break;
  case 51: acceptor->OnAction51(); break;
  case 52: acceptor->OnAction52(); break;
  case 53: acceptor->OnAction53(m_args.p.a); break;
  case 54: acceptor->OnAction54(); break;
  case 55: acceptor->OnAction55(); break;
  case 56: acceptor->OnAction56(); break;
  case 57: acceptor->OnAction57(); break;
  case 58: acceptor->OnAction58(); break;
  case 59: acceptor->OnAction59(); break;
  case 60: acceptor->OnAction60(m_args.p.a); break;
  case 61: acceptor->OnAction61(); break;
  case 62: acceptor->OnAction62(); break;
  case 63: acceptor->OnAction63(); break;
  case 64: acceptor->OnAction64(m_args.p.a); break;
  case 65: acceptor->OnAction65(); break;
  case 66: acceptor->OnAction66(m_args.u.a); break;
  case 67: acceptor->OnAction67(); break;
  case 68: acceptor->OnAction68(); break;
  case 69: acceptor->OnAction69(); break;
  case 70: acceptor->OnAction70(m_args.u.a); break;
  case 71: acceptor->OnAction71(); break;
  case 72: acceptor->OnAction72(); break;
  case 73: acceptor->OnAction73(); break;
  case 74: acceptor->OnAction74(m_args.p.a); break;
  case 75: acceptor->OnAction75(); break;
  case 76: acceptor->OnAction76(m_args.p.a); break;
  case 77: acceptor->OnAction77(); break;
  case 78: acceptor->OnAction78(); break;
  case 79: acceptor->OnAction79(); break;
  case 80: acceptor->OnAction80(m_args.u.a); break;
  case 81: acceptor->OnAction81(); break;
  case 82: acceptor->OnAction82(); break;
  case 83: acceptor->OnAction83(m_args.p.a); break;
  case 84: acceptor->OnAction84(); break;
  case 85: acceptor->OnAction85(); break;
  case 86: acceptor->OnAction86(m_args.u.a, m_args.u.b); break;
  case 87: acceptor->OnAction87(); break;
  case 88: acceptor->OnAction88(); break;
  case 89: acceptor->OnAction89(); break;
  case 90: acceptor->OnAction90(); break;
  case 91: acceptor->OnAction91(); break;
  case 92: acceptor->OnAction92(); break;
  case 93: acceptor->OnAction93(); break;
  case 94: acceptor->OnAction94(); break;
  case 95: acceptor->OnAction95(); break;
  case 96: acceptor->OnAction96(m_args.p.a); break;
  case 97: acceptor->OnAction97(); break;
  case 98: acceptor->OnAction98(); break;
  case 99: acceptor->OnAction99(); break;
  case 100: acceptor->OnAction100(m_args.f); break;
  case 101: acceptor->OnAction101(m_args.p.a); break;
  case 102: acceptor->OnAction102(m_args.pi.a, m_args.pi.b); break;
  case 103: acceptor->OnAction103(); break;
  case 104: acceptor->OnAction104(); break;
  case 105: acceptor->OnAction105(); break;
  case 106: acceptor->OnAction106(); break;
  case 107: acceptor->OnAction107(); break;
  case 108: acceptor->OnAction108(); break;
  case 109: acceptor->OnAction109(); break;
  case 110: acceptor->OnAction110(); break;
  case 111: acceptor->OnAction111(m_args.u.a); break;
  case 112: acceptor->OnAction112(m_args.u.a); break;
  case 113: acceptor->OnAction113(m_args.u.a); break;
  case 114: acceptor->OnAction114(m_args.u.a); break;
  case 115: acceptor->OnAction115(); break;
  case 116: acceptor->OnAction116(); break;
  case 117: acceptor->OnAction117(); break;
  case 118: acceptor->OnAction118(); break;
  case 119: acceptor->OnAction119(); break;
  case 120: acceptor->OnAction120(m_args.p.a); break;
  case 121: acceptor->OnAction121(m_args.u.a); break;
  case 122: acceptor->OnAction122(m_args.u.a); break;
  case 123: acceptor->OnAction123(); break;
  case 124: acceptor->OnAction124(); break;
  case 125: acceptor->OnAction125(); break;
  case 126: acceptor->OnAction126(m_args.u.a); break;
  case 127: acceptor->OnAction127(); break;
  case 128: acceptor->OnAction128(); break;
  case 129: acceptor->OnAction129(); break;
  case 130: acceptor->OnAction130(); break;
  case 131: acceptor->OnAction131(); break;
  case 132: acceptor->OnAction132(); break;
  case 133: acceptor->OnAction133(); break;
  case 134: acceptor->OnAction134(m_args.p.a); break;
  case 135: acceptor->OnAction135(); break;
  case 136: acceptor->OnAction136(m_args.p.a); break;
  case 137: acceptor->OnAction137(m_args.p.a, m_args.p.b); break;
  case 138: acceptor->OnAction138(); break;
  case 139: acceptor->OnAction139(m_args.p.a); break;
  case 140: acceptor->OnAction140(); break;
  case 141: acceptor->OnAction141(m_args.p.a, m_args.p.b); break;
  case 142: acceptor->OnAction142(m_args.p.a, m_args.p.b); break;
  case 143: acceptor->OnAction143(m_args.p.a, m_args.p.b); break;
  case 144: acceptor->OnAction144(m_args.p.a, m_args.p.b); break;
  }
}
}
}
}   // namespace ns_hkbInternal_hks_Preprocessor_Action_dispatchAction

// @f4 0x141a2d210  Havok/script/vm/virtualmachine/compiler/Preprocessor.cpp:241
namespace ns_hkbInternal_hks_Preprocessor_StrippableAssertMatcher_match {
extern const int hkbInternal_hks_Preprocessor_StrippableAssertMatcher_s_matchAssertPrefix[6];
extern const int hkbInternal_hks_Preprocessor_StrippableAssertMatcher_s_matchAssertPostfix[4];

namespace hkbInternal
{
namespace hks
{
class InternString;
template <class T, int N, int Growth> class HksDynamicVector
{
  public:
    struct Node
    {
        unsigned __int64 m_bufferStorage[N * sizeof(T) / sizeof(unsigned __int64)];
        T *m_buffer;
        Node *m_nextNode;
        Node *m_prevNode;
    };
    void *m_state;
    Node m_stackNode;
    Node *m_firstNode;
    Node *m_currentNode;
    T *m_bufferCurrentPlace;
    T *m_bufferNextPlace;
    unsigned m_size, m_storageSize;

    __forceinline T &operator[](unsigned index) const
    {
        unsigned block = index / N;
        unsigned offset = index % N;
        if (m_size / N == block)
            return m_currentNode->m_buffer[offset];
        Node *node = m_firstNode;
        for (unsigned i = 0; i < block; ++i)
            node = node->m_nextNode;
        return node->m_buffer[offset];
    }
    struct iterator
    {
        HksDynamicVector *m_container;
        Node *m_iterNode;
        T *m_iterPos;
        unsigned m_index;
        unsigned index() const { return m_index; }
        iterator &operator++()
        {
            if (!m_iterPos)
                return *this;
            if (m_iterPos == m_iterNode->m_buffer + N - 1)
            {
                m_iterNode = m_iterNode->m_nextNode;
                if (m_iterNode)
                {
                    m_iterPos = m_iterNode->m_buffer;
                    ++m_index;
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
                ++m_index;
            }
            if (m_iterPos == m_container->m_bufferNextPlace)
            {
                m_iterPos = 0;
                m_iterNode = 0;
            }
            return *this;
        }
    };
    iterator begin()
    {
        iterator it;
        it.m_container = this;
        if (m_bufferCurrentPlace)
        {
            it.m_iterNode = m_firstNode;
            it.m_iterPos = it.m_iterNode->m_buffer;
            it.m_index = 0;
        }
        else
        {
            it.m_iterNode = 0;
            it.m_iterPos = 0;
            it.m_index = 0;
        }
        return it;
    }
};
namespace Preprocessor
{
enum MatchStatus
{
    NoMatch,
    Incomplete,
    Matched
};
enum ActionType
{
    NameToken = 74,
    OpenToken = 79,
    CloseToken = 80,
    EndToken = 128
};
struct Action
{
    ActionType m_type;
    unsigned m_currentLine, m_lastLine;
    unsigned __int64 m_token[2];
    InternString *name;
    void *data;
};
typedef HksDynamicVector<Action, 32, 2> Buffer;
extern Action &hkbInternal_hks_HksDynamicVector_operator_index_Action(const Buffer *self, unsigned index);
struct Statement
{
    Buffer m_buffer;
};
class StrippableAssertMatcher
{
  public:
    enum State
    {
        Initial,
        CheckPrefix,
        CheckBody,
        Failed,
        Complete
    };
    State m_state;
    MatchStatus match(Statement *stmt, InternString **stripNames, unsigned __int64 stripNamesSize);
};

// src: PC_PDB_2019 0x141a2d210
MatchStatus StrippableAssertMatcher::match(Statement *stmt, InternString **stripNames, unsigned __int64 stripNamesSize)
{
    Buffer &buffer = stmt->m_buffer;
    switch (m_state)
    {
    case Initial: {
        if (buffer.m_size < 6)
            return Incomplete;
        const Action &name = hkbInternal_hks_HksDynamicVector_operator_index_Action(&buffer, 3);
        if (name.m_type != NameToken)
        {
            m_state = Failed;
            return NoMatch;
        }
        bool found = false;
        for (unsigned __int64 i = 0; i < stripNamesSize; ++i)
        {
            if (name.name == stripNames[i])
            {
                found = true;
                break;
            }
        }
        if (!found)
        {
            m_state = Failed;
            return NoMatch;
        }
        m_state = CheckPrefix;
    }
    case CheckPrefix:
        for (unsigned __int64 i = 0; i < 6; ++i)
        {
            if (buffer[static_cast<unsigned>(i)].m_type != hkbInternal_hks_Preprocessor_StrippableAssertMatcher_s_matchAssertPrefix[i])
            {
                m_state = Failed;
                return NoMatch;
            }
        }
        m_state = CheckBody;
    case CheckBody: {
        if (buffer.m_bufferCurrentPlace->m_type != EndToken)
            return Incomplete;
        Buffer::iterator it = buffer.begin();
        while (it.index() != 5)
            ++it;
        ++it;
        unsigned __int64 depth = 1;
        while (depth)
        {
            if (!it.m_iterPos)
                return Incomplete;
            if (it.m_iterPos->m_type == OpenToken)
                ++depth;
            else if (it.m_iterPos->m_type == CloseToken)
                --depth;
            ++it;
        }
        if (static_cast<unsigned __int64>(it.index()) + sizeof(hkbInternal_hks_Preprocessor_StrippableAssertMatcher_s_matchAssertPostfix) / sizeof(int) != buffer.m_size)
        {
            m_state = Failed;
            return NoMatch;
        }
        for (unsigned __int64 i = 0; i < 4; ++i, ++it)
        {
            if (it.m_iterPos->m_type != hkbInternal_hks_Preprocessor_StrippableAssertMatcher_s_matchAssertPostfix[i])
            {
                m_state = Failed;
                return NoMatch;
            }
        }
        m_state = Complete;
        return Matched;
    }
    case Failed:
        return NoMatch;
    case Complete:
        return Matched;
    default:
        return NoMatch;
    }
}
}
}
}
}   // namespace ns_hkbInternal_hks_Preprocessor_StrippableAssertMatcher_match

// @f4 0x141a2d520  Havok/script/vm/virtualmachine/compiler/Preprocessor.cpp:381
namespace ns_hkbInternal_hks_Preprocessor_popUnmatchedStatement {
namespace hkbInternal {

namespace hks {

class InternString;

enum AllocTypes
{
    Alloc_Dynamic_Buffer = 0x21
};

class MemoryManager
{
public:
    void release(void* memory, size_t size, AllocTypes type);
};

class ChunkHeader
{
public:
    uint64_t m_flags;
    ChunkHeader* m_next;
};

struct HksGlobal
{
    MemoryManager m_memory;
};

} // namespace hks

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
};

namespace hks {

class CompilerStateInterface
{
public:
    virtual ~CompilerStateInterface();
};

class CompilerLexer;

class SimpleCompilerState : public CompilerStateInterface
{
public:
    lua_State* m_state;
    CompilerLexer* m_lexer;
    InternString* m_internedSourceName;
};

class CompilerToken
{
public:
    unsigned int m_id;
    InternString* m_string;
};

class CompilerParseAcceptor
{
public:
    virtual void reservedCallback000();
    virtual void reservedCallback001();
    virtual void reservedCallback002();
    virtual void reservedCallback003();
    virtual void reservedCallback004();
    virtual void reservedCallback005();
    virtual void reservedCallback006();
    virtual void reservedCallback007();
    virtual void reservedCallback008();
    virtual void reservedCallback009();
    virtual void reservedCallback010();
    virtual void reservedCallback011();
    virtual void reservedCallback012();
    virtual void reservedCallback013();
    virtual void reservedCallback014();
    virtual void reservedCallback015();
    virtual void reservedCallback016();
    virtual void reservedCallback017();
    virtual void reservedCallback018();
    virtual void reservedCallback019();
    virtual void reservedCallback020();
    virtual void reservedCallback021();
    virtual void reservedCallback022();
    virtual void reservedCallback023();
    virtual void reservedCallback024();
    virtual void reservedCallback025();
    virtual void reservedCallback026();
    virtual void reservedCallback027();
    virtual void reservedCallback028();
    virtual void reservedCallback029();
    virtual void reservedCallback030();
    virtual void reservedCallback031();
    virtual void reservedCallback032();
    virtual void reservedCallback033();
    virtual void reservedCallback034();
    virtual void reservedCallback035();
    virtual void reservedCallback036();
    virtual void reservedCallback037();
    virtual void reservedCallback038();
    virtual void reservedCallback039();
    virtual void reservedCallback040();
    virtual void reservedCallback041();
    virtual void reservedCallback042();
    virtual void reservedCallback043();
    virtual void reservedCallback044();
    virtual void reservedCallback045();
    virtual void reservedCallback046();
    virtual void reservedCallback047();
    virtual void reservedCallback048();
    virtual void reservedCallback049();
    virtual void reservedCallback050();
    virtual void reservedCallback051();
    virtual void reservedCallback052();
    virtual void reservedCallback053();
    virtual void reservedCallback054();
    virtual void reservedCallback055();
    virtual void reservedCallback056();
    virtual void reservedCallback057();
    virtual void reservedCallback058();
    virtual void reservedCallback059();
    virtual void reservedCallback060();
    virtual void reservedCallback061();
    virtual void reservedCallback062();
    virtual void reservedCallback063();
    virtual void reservedCallback064();
    virtual void reservedCallback065();
    virtual void reservedCallback066();
    virtual void reservedCallback067();
    virtual void reservedCallback068();
    virtual void reservedCallback069();
    virtual void reservedCallback070();
    virtual void reservedCallback071();
    virtual void reservedCallback072();
    virtual void reservedCallback073();
    virtual void reservedCallback074();
    virtual void reservedCallback075();
    virtual void reservedCallback076();
    virtual void reservedCallback077();
    virtual void reservedCallback078();
    virtual void reservedCallback079();
    virtual void reservedCallback080();
    virtual void reservedCallback081();
    virtual void reservedCallback082();
    virtual void reservedCallback083();
    virtual void reservedCallback084();
    virtual void reservedCallback085();
    virtual void reservedCallback086();
    virtual void reservedCallback087();
    virtual void reservedCallback088();
    virtual void reservedCallback089();
    virtual void reservedCallback090();
    virtual void reservedCallback091();
    virtual void reservedCallback092();
    virtual void reservedCallback093();
    virtual void reservedCallback094();
    virtual void reservedCallback095();
    virtual void reservedCallback096();
    virtual void reservedCallback097();
    virtual void reservedCallback098();
    virtual void reservedCallback099();
    virtual void reservedCallback100();
    virtual void reservedCallback101();
    virtual void reservedCallback102();
    virtual void reservedCallback103();
    virtual void reservedCallback104();
    virtual void reservedCallback105();
    virtual void reservedCallback106();
    virtual void reservedCallback107();
    virtual void reservedCallback108();
    virtual void reservedCallback109();
    virtual void reservedCallback110();
    virtual void reservedCallback111();
    virtual void reservedCallback112();
    virtual void reservedCallback113();
    virtual void reservedCallback114();
    virtual void reservedCallback115();
    virtual void reservedCallback116();
    virtual void reservedCallback117();
    virtual void reservedCallback118();
    virtual void reservedCallback119();
    virtual void reservedCallback120();
    virtual void reservedCallback121();
    virtual void reservedCallback122();
    virtual void reservedCallback123();
    virtual void reservedCallback124();
    virtual void reservedCallback125();
    virtual void reservedCallback126();
    virtual void reservedCallback127();
    virtual void reservedCallback128();
    virtual void reservedCallback129();
    virtual void reservedCallback130();
    virtual void reservedCallback131();
    virtual void reservedCallback132();
    virtual void reservedCallback133();
    virtual void reservedCallback134();
    virtual void reservedCallback135();
    virtual void reservedCallback136();
    virtual void reservedCallback137();
    virtual void reservedCallback138();
    virtual void reservedCallback139();
    virtual void reservedCallback140();
    virtual void reservedCallback141();
    virtual void reservedCallback142();
    virtual void reservedCallback143();
    virtual void reservedCallback144();
    virtual void reservedCallback145();
    virtual void reservedCallback146();
    virtual CompilerStateInterface* setStateInterface(CompilerStateInterface* stateInterface);
};

template <class T, int N, int M>
class HksDynamicVector
{
public:
    struct Node
    {
        uint64_t m_bufferStorage[N * sizeof(T) / sizeof(uint64_t)];
        T* m_buffer;
        Node* m_nextNode;
        Node* m_prevNode;
    };

    class iterator
    {
    public:
        iterator(const HksDynamicVector* vector, Node* node, T* element)
            : m_vector(vector), m_node(node), m_element(element)
        {
        }

        T* get() const { return m_element; }

        T* next()
        {
            if (m_element == m_node->m_buffer + (N - 1))
            {
                m_node = m_node->m_nextNode;
                if (m_node)
                {
                    m_element = m_node->m_buffer;
                }
                else
                {
                    invalidate();
                }
            }
            else
            {
                ++m_element;
            }
            if (m_element == m_vector->m_bufferNextPlace)
                invalidate();
            return m_element;
        }

    private:
        void invalidate()
        {
            m_element = nullptr;
            m_node = nullptr;
        }

        const HksDynamicVector* m_vector;
        Node* m_node;
        T* m_element;
    };

    ~HksDynamicVector()
    {
        Node* node = m_firstNode->m_nextNode;
        while (node)
        {
            Node* nextNode = node->m_nextNode;
            m_state->m_global->m_memory.release(node, sizeof(Node), Alloc_Dynamic_Buffer);
            node = nextNode;
        }
    }

    iterator getStartIterator()
    {
        if (!m_bufferCurrentPlace)
            return iterator(this, nullptr, nullptr);
        return iterator(this, m_firstNode, m_firstNode->m_buffer);
    }

    unsigned int size() const { return m_size; }
    T& top() const { return *m_bufferCurrentPlace; }

    T& operator[](unsigned int index) const
    {
        // Q14: Compute both indices before testing the current node, with the size quotient on the left.
        const unsigned int nodeIndex = index / N;
        const unsigned int itemIndex = index % N;
        if (m_size / N == nodeIndex)
            return m_currentNode->m_buffer[itemIndex];

        Node* node = m_firstNode;
        for (unsigned int i = 0; i < nodeIndex; ++i)
            node = node->m_nextNode;
        return node->m_buffer[itemIndex];
    }

    unsigned int push(const T& value)
    {
        const unsigned int index = m_size;
        *m_bufferNextPlace = value;
        increment();
        return index;
    }

    T& increment();
    void decrement();

    void destructDecrement()
    {
        top().~T();
        decrement();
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

template <class T, int N, int M>
class HksDynamicDestructVector : public HksDynamicVector<T, N, M>
{
public:
    ~HksDynamicDestructVector();
};

class Preprocessor : public CompilerParseAcceptor
{
public:
    enum ActionType
    {
        E_onStatementEnd = 0x80
    };

    struct Action
    {
        union Args
        {
            struct
            {
                int arg1;
            } ArgBool;
            struct
            {
                InternString* arg1;
            } ArgString;
            struct
            {
                InternString* arg1;
                InternString* arg2;
            } ArgStringString;
            uint64_t m_storage[2];
        };

        ActionType m_type;
        unsigned int m_currentLine;
        unsigned int m_lastLine;
        CompilerToken m_token;
        Args m_args;

        void dispatchAction(CompilerParseAcceptor* acceptor);
    };

    struct StrippableAssertMatcher
    {
        enum State
        {
            E_idle = 0
        };

        State m_state;
    };

    struct Statement
    {
        HksDynamicVector<Action, 32, 2> m_buffer;
        size_t m_skippedStatements;
        StrippableAssertMatcher m_assertMatcher;
    };

    class PreprocessorStateProxy : public SimpleCompilerState
    {
    public:
        Preprocessor* m_owner;
    };

protected:
    void popUnmatchedStatement();

    lua_State* m_state;
    CompilerStateInterface* m_stateInterface;
    CompilerParseAcceptor* m_nextAcceptor;
    PreprocessorStateProxy m_stateProxy;
    InternString** m_stripNames;
    uint64_t m_stripNamesSize;
    Action* m_currentlyDispatchingAction;
    HksDynamicDestructVector<Statement, 4, 1> m_statements;
};

static_assert(sizeof(Preprocessor) == 6664, "Preprocessor size must match the PC layout");

// src: PC_PDB_2019 0x141a2d520
void Preprocessor::popUnmatchedStatement()
{
    Statement& top = m_statements.top();
    if (m_statements.size() > 1)
    {
        Statement& parent = m_statements[m_statements.size() - 2];
        auto actions = top.m_buffer.getStartIterator();
        for (Action* action = actions.get(); action; action = actions.next())
        {
            parent.m_buffer.push(*action);
        }
        if (parent.m_buffer.top().m_type != E_onStatementEnd)
        {
            ++parent.m_skippedStatements;
        }
    }
    else
    {
        m_nextAcceptor->setStateInterface(&m_stateProxy);
        auto actions = top.m_buffer.getStartIterator();
        for (Action* action = actions.get(); action; action = actions.next())
        {
            m_currentlyDispatchingAction = action;
            action->dispatchAction(m_nextAcceptor);
        }
        m_nextAcceptor->setStateInterface(m_stateInterface);
    }
    m_statements.destructDecrement();
}

} // namespace hks

} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_Preprocessor_popUnmatchedStatement

// @f4 0x141a2d770  Havok/script/vm/virtualmachine/compiler/Preprocessor.cpp:420
namespace ns_hkbInternal_hks_Preprocessor_onIncomingAction {
// src: PC_PDB_2019 0x141a2d770

namespace hkbInternal {
namespace hks {

struct InternString;
struct Statement;

extern "C" Statement* hkbInternal_hks_HksDynamicVector_increment_Statement(void* vector);
extern "C" void hkbInternal_hks_HksDynamicVector_decrement_Preprocessor(void* vector);
extern "C" void* hkbInternal_hks_HksDynamicVector_increment_Action(void* vector);
extern "C" void hkbInternal_hks_HksDynamicVector_push_Preprocessor(void* vector, const void* action);
extern "C" void hkbInternal_hks_HksDynamicVector_dtor_Action(void* vector);
extern "C" unsigned int hkbInternal_hks_Preprocessor_StrippableAssertMatcher_match(void* matcher, Statement* stmt, InternString** names, unsigned __int64 count);
extern "C" void hkbInternal_hks_Preprocessor_popUnmatchedStatement(void* preprocessor);

class Preprocessor {
protected:
    struct Action {
        unsigned int m_type;
        unsigned int m_currentLine;
        unsigned int m_lastLine;
        unsigned int m_reserved0c;
        unsigned __int64 m_token[2];
        unsigned __int64 m_args[2];
    };

    int onIncomingAction(Action e);

    char m_base[8];
    void* m_state;
    char m_pad010[0x38];
    InternString** m_stripNames;
    unsigned __int64 m_stripNamesSize;
    char m_pad058[8];
    char m_statements[0x1990];
    Statement* m_currentStatement;
    char m_pad19f8[8];
    unsigned int m_statementCount;
    unsigned int m_pad1a04;
};

struct BlockHeader {
    char m_storage[0x600];
    void* m_link;
    void* m_f608;
    void* m_f610;
};

struct VectorView {
    char m_pad[0x638];
    void* m_writePtr;
};

struct Statement {
    void* m_state;
    char m_storage[0x600 - 8];
    void* m_link600;
    void* m_nextBlock;
    void* m_field610;
    void* m_field618;
    void* m_field620;
    void* m_block;
    void* m_lastSlot;
    void* m_writePtr;
    union {
        unsigned __int64 m_countCap;
        struct {
            unsigned int m_count;
            unsigned int m_capacity;
        };
    };
    unsigned __int64 m_size648;
    unsigned int m_matchState;
};

int Preprocessor::onIncomingAction(Action e)
{
    unsigned int type = e.m_type;

    if (type == 0x7f) {
        Statement* stmt = hkbInternal_hks_HksDynamicVector_increment_Statement(&m_statements);
        if (stmt) {
            BlockHeader* p = (BlockHeader*)((char*)stmt + 8);
            *(void**)((char*)p - 8) = m_state;
            p->m_link = p;
            void* zero = nullptr;
            p->m_f608 = zero;
            p->m_f610 = zero;
            (stmt)->m_writePtr = zero;
            stmt->m_countCap = 0;
            stmt->m_lastSlot = nullptr;
            stmt->m_field620 = p;
            stmt->m_block = p;
            void* q = p->m_link;
            stmt->m_capacity = 0x20;
            stmt->m_writePtr = q;
            std::atomic_signal_fence(std::memory_order_seq_cst);
            stmt->m_size648 = 0;
            stmt->m_matchState = 0;
        }
        Action* slot = (Action*)stmt->m_writePtr;
        *slot = e;
        hkbInternal_hks_HksDynamicVector_increment_Action(stmt);
        return 0;
    }

    if (type == 0x80) {
        if (m_statementCount <= 0)
            return 1;
        Statement* stmt = m_currentStatement;
        unsigned __int64 n = stmt->m_size648;
        if (n != 0) {
            stmt->m_size648 = n - 1;
            hkbInternal_hks_HksDynamicVector_push_Preprocessor(stmt, &e);
            return 0;
        }
        hkbInternal_hks_HksDynamicVector_push_Preprocessor(stmt, &e);
        unsigned int status = hkbInternal_hks_Preprocessor_StrippableAssertMatcher_match((char*)stmt + 0x650, stmt, m_stripNames, m_stripNamesSize);
        if (status <= 1) {
            hkbInternal_hks_Preprocessor_popUnmatchedStatement(this);
        } else if (status == 2) {
            hkbInternal_hks_HksDynamicVector_dtor_Action(m_currentStatement);
            hkbInternal_hks_HksDynamicVector_decrement_Preprocessor(&m_statements);
        }
        return 0;
    }

    if (m_statementCount == 0)
        return 1;
    Statement* stmt = m_currentStatement;
    if (stmt->m_size648 > 0) {
        hkbInternal_hks_HksDynamicVector_push_Preprocessor(stmt, &e);
        return 0;
    }
    hkbInternal_hks_HksDynamicVector_push_Preprocessor(stmt, &e);
    unsigned int status = hkbInternal_hks_Preprocessor_StrippableAssertMatcher_match((char*)stmt + 0x650, stmt, m_stripNames, m_stripNamesSize);
    if ((unsigned int)(status - 1) > 1) {
        if (status == 0)
            hkbInternal_hks_Preprocessor_popUnmatchedStatement(this);
    }
    return 0;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_Preprocessor_onIncomingAction

// @f4 0x141a2d980  Havok/script/vm/virtualmachine/utils.cpp:81
namespace ns_hkbInternal_hks_compareString {
// HavokScript: collation compare of two interned strings (embedded '\0' segments compared one by one).


namespace hkbInternal
{
namespace hks
{
    class GenericChunkHeader
    {
    public:
        unsigned __int64 m_header;
    };

    class InternString : public GenericChunkHeader
    {
    public:
        unsigned __int64 m_lengthbits;  // 0x08
        unsigned int m_hash;            // 0x10
        char m_data[30];                // 0x14
    };

    int compareString(InternString* o1, InternString* o2);
}
}

// src: PC_PDB_2019 0x141a2d980
int hkbInternal::hks::compareString(InternString* o1, InternString* o2)
{
    if (o1 == o2)
        return 0;

    const char* l = o1->m_data;
    const char* r = o2->m_data;
    size_t i1 = 0;
    size_t i2 = 0;
    int result = strcoll(l, r);
    while (result == 0 && i1 < (o1->m_lengthbits & 0x3fffffffffffffffull) && i2 < (o2->m_lengthbits & 0x3fffffffffffffffull))
    {
        i1 += strlen(l) + 1;
        i2 += strlen(r) + 1;
        l = o1->m_data + i1;
        r = o2->m_data + i2;
        if (i1 < (o1->m_lengthbits & 0x3fffffffffffffffull) && i2 < (o2->m_lengthbits & 0x3fffffffffffffffull))
            result = strcoll(l, r);
    }

    if (result != 0)
        return result > 0 ? 1 : -1;
    if (i1 == i2)
        return (o1->m_lengthbits & 0x3fffffffffffffffull) < (o2->m_lengthbits & 0x3fffffffffffffffull) ? -1 : 1;
    if (i1 > i2)
        return 1;
    return i1 < i2 ? -1 : 0;
}
}   // namespace ns_hkbInternal_hks_compareString

// @f4 0x141a2daf0  Havok/script/vm/virtualmachine/utils.cpp:57
extern double (*imp_strtod)(const char* str, char** endptr);
extern unsigned long (*imp_strtoul)(const char* str, char** endptr, int base);
extern int (*imp_isspace)(int ch);

int hkbInternal_hks_stringToNumber(const char* text, size_t length, float* out)
{
    char* end;
    double value = imp_strtod(text, &end);
    *out = (float)value;

    if (text == end)
        return 0;

    char c = *end;
    if (!((uint8_t)(c - 0x58) & 0xdf)) {
        unsigned long hex = imp_strtoul(text, &end, 16);
        *out = (float)(uint32_t)hex;
    }

    while (imp_isspace((uint8_t)*end))
        ++end;

    return text + length == end;
}

// @f4 0x141a2dbc0  Havok/script/vm/virtualmachine/utils.cpp:138
namespace ns_hkbInternal_hks_createHksClosure {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        struct HashTable;
        class UpValue;

        enum AllocTypes
        {
            HKS_ALLOC_CLOSURE = 4
        };

        void* getMemoryNoSweep(lua_State* L, unsigned __int64 size, AllocTypes type);

        // A compiled function prototype (only the fields read here).
        struct Method
        {
            char m_header[0x10];
            unsigned short m_numUpvals;     // 0x10
            unsigned short m_numRegs;       // 0x12
            unsigned char m_numParams;      // 0x14
            unsigned char m_flags;          // 0x15
            char m_pad16[0x0a];
            const void* m_instructions;     // 0x20
            char m_pad28[0x08];
            const void* m_constants;        // 0x30
        };

        struct HksClosure
        {
#pragma pack(push, 1)
            struct MethodCache
            {
                const void* m_consts;               // 0x21
                const void* m_inst;                 // 0x29
                unsigned short m_numRegs;           // 0x31
                unsigned char m_flags;              // 0x33
                unsigned char m_numParams;          // 0x34
            };
#pragma pack(pop)
            char m_header[0x10];
            Method* m_method;                       // 0x10
            HashTable* m_globals;                   // 0x18
            unsigned char m_mayHaveUpvalues;        // 0x20
            MethodCache m_cache;                    // 0x21
            UpValue* m_upvalues[1];                 // 0x38
        };

        // src: PC_PDB_2019 0x141a2dbc0
        HksClosure* createHksClosure(lua_State* s, Method* method, HashTable* globals)
        {
            const unsigned int numUpvals = method->m_numUpvals;
            HksClosure* closure = static_cast<HksClosure*>(getMemoryNoSweep(s, offsetof(HksClosure, m_upvalues) + numUpvals * sizeof(UpValue*), HKS_ALLOC_CLOSURE));
            closure->m_method = method;
            closure->m_mayHaveUpvalues = 0;
            closure->m_globals = globals;
            closure->m_cache.m_numRegs = method->m_numRegs;
            closure->m_cache.m_flags = method->m_flags;
            closure->m_cache.m_numParams = method->m_numParams;
            closure->m_cache.m_consts = method->m_constants;
            closure->m_cache.m_inst = method->m_instructions;
            for (unsigned int i = 0; i < numUpvals; ++i)
            {
                closure->m_upvalues[i] = 0;
            }
            return closure;
        }
    }
}
}   // namespace ns_hkbInternal_hks_createHksClosure

// @f4 0x141a2dc60  Havok/script/vm/virtualmachine/vm-core.cpp:129
namespace ns_hkbInternal_vm_intern_inext {
// src: PC_PDB_2019 0x141a2dc60
namespace hkbInternal {

struct HksObject
{
    unsigned int t;
    union
    {
        float n;
        void* p;
    } v;
};

namespace hks { struct ChunkHeader { void* m_next; unsigned __int64 m_flags; }; }

struct lua_State : public hks::ChunkHeader
{
    char pad10[0x38];
    HksObject* m_top;   // +0x48
    HksObject* m_base;  // +0x50
};

int luaL_checkinteger(lua_State* s, int narg);
void hks_obj_rawgeti(lua_State* s, const HksObject* t, int n, HksObject* result);

int vm_intern_inext(lua_State* s)
{
    int i = luaL_checkinteger(s, 2) + 1;
    HksObject* top = s->m_top;
    hks_obj_rawgeti(s, s->m_base, i, top);
    s->m_top = top + 1;
    HksObject* o = s->m_top - 1;
    if (o >= s->m_base && (o->t & 0xf) == 0)
        return 1;
    HksObject* p = s->m_top;
    p->t = 3;
    p->v.n = (float)i;
    s->m_top = p + 1;
    HksObject* src = s->m_top - 1;
    *(s->m_top - 3) = *src;
    s->m_top = src;
    return 2;
}

}
}   // namespace ns_hkbInternal_vm_intern_inext

// @f4 0x141a2dd10  Havok/script/vm/virtualmachine/vm-core.cpp:152
namespace ns_hkbInternal_vm_intern_next {
// src: PC_PDB_2019 0x141a2dd10

namespace hkbInternal {

struct HksObject {
    uint32_t t;
    uint32_t pad;
    uint64_t v;
};

namespace hks {
struct ApiStack {
    HksObject* top;
    HksObject* base;
    HksObject* alloc_top;
    HksObject* bottom;
};
} // namespace hks

struct lua_State {
    uint8_t pad00[0x48];
    hks::ApiStack m_apistack;
};

int vm_intern_next(lua_State* s);

} // namespace hkbInternal

extern "C" {
void hkbInternal_hksL_checktable(hkbInternal::lua_State* s, int narg);
void hkbInternal_hks_obj_next(hkbInternal::lua_State* s, const hkbInternal::HksObject* table, hkbInternal::HksObject* key, hkbInternal::HksObject* val);
}

static inline void hks_pushnil_n(hkbInternal::HksObject*& rpTop, int n) {
    hkbInternal::HksObject* p = rpTop;
    for (int i = 0; i < n; ++i) {
        p->t = 0;
        ++p;
    }
    rpTop = p;
}

// src: PC_PDB_2019 0x141a2dd10
int hkbInternal::vm_intern_next(hkbInternal::lua_State* s) {
    hkbInternal_hksL_checktable(s, 1);

    HksObject* targetTop = s->m_apistack.base + 2;
    for (HksObject* p = s->m_apistack.top; p < targetTop; ++p) {
        p->t = 0;
    }
    s->m_apistack.top = targetTop;

    hkbInternal_hks_obj_next(s, s->m_apistack.base, targetTop - 1, targetTop);
    s->m_apistack.top = targetTop + 1;

    if ((targetTop[-1].t & 0xf) == 0) {
        s->m_apistack.top -= 2;
        hks_pushnil_n(s->m_apistack.top, 2);
    }

    return 2;
}
}   // namespace ns_hkbInternal_vm_intern_next

// @f4 0x141a2ddb0  Havok/script/vm/virtualmachine/vm-core.cpp:164
// Same code as 0x1416dcfd0 (matched). Original name unknown.
int hkbInternal_hks_next_placeholder()
{
    return 0;
}

// @f4 0x141a2ddc0  Havok/script/vm/virtualmachine/vm-core.cpp:255
namespace ns_hkbInternal_hks_GetCurrentCallingEvironment {
// src: PC_PDB_2019 0x141a2ddc0
namespace hkbInternal { namespace hks {
struct HashTable;
struct CClosure { char header[24]; HashTable* env; };
struct LuaClosure { char header[24]; HashTable* env; };
struct CallSite { void* function; void* base; void* pc; };
}
struct HksObject {
    unsigned type;
    union { hks::HashTable* table; hks::CClosure* cClosure; hks::LuaClosure* closure; };
};
struct lua_State {
    char header[24];
    hks::CallSite* first;
    hks::CallSite* limit;
    hks::CallSite* current;
    char stackState[32];
    HksObject* base;
    char stackLimits[24];
    HksObject globals;
};
namespace hks {
HashTable* GetCurrentCallingEvironment(lua_State* s) {
    if (int(s->current - s->first) < 0) return s->globals.table;
    const HksObject caller = s->base[-1];
    if ((caller.type & 15) == 6) return caller.cClosure->env;
    return caller.closure->env;
}
} }
}   // namespace ns_hkbInternal_hks_GetCurrentCallingEvironment

// @f4 0x141a2de10  Havok/script/vm/virtualmachine/vm-core.cpp:1558
namespace ns_hkbInternal_hks_vm_resume {
extern const char str_C_stack_overflow_too_many_d_nested_C_fun[];

namespace hkbInternal {

struct lua_State;
struct hksInstruction;

struct HksObject {
    uint32_t t;
    void* ptr;
};

const char* hksi_lua_typename(lua_State* s, int t);
int hksi_luaL_error(lua_State* s, const char* fmt, ...);

namespace hks {

struct HksGlobal {
    uint8_t pad00[0x1c0];
    int32_t m_vmMode;
};

#pragma pack(push, 1)
struct HksClosure {
    uint8_t pad00[0x29];
    const hksInstruction* m_code;
    uint16_t m_maxStack;
};


#pragma pack(pop)

struct cclosure {
    uint8_t pad00[0x10];
    int (*m_function)(lua_State*);
};

void vm_resume(lua_State* s, void* nargs, int, const hksInstruction*);

struct CallStack {
    struct ActivationRecord {
        HksObject* m_base;
        const hksInstruction* m_returnAddress;
        int16_t m_tailCallDepth;
        int16_t m_numVarargs;
        int32_t m_numExpectedReturns;
    };

    ActivationRecord* m_records;
    ActivationRecord* m_lastrecord;
    ActivationRecord* m_current;
    uint8_t pad18[0x18];

    void growApiStack(lua_State* s, int size);
    HksObject* functionReturn(lua_State* s, int nresults, HksObject* first, bool luaCaller, HksClosure*& cl,
                              const hksInstruction*& pc);
    int getLevel() const { return (int)(m_current - m_records); }
    template <int N> HksObject* cFunctionReturn(lua_State* s, int nresults);
    template <int N> HksObject* functionCall(lua_State* s, int nresults, HksObject* func, HksObject* top,
                                             const hksInstruction* pc);

private:
    void grow(lua_State* s);
    ActivationRecord& pushRecord(lua_State* s)
    {
        ActivationRecord* record = m_current + 1;
        if (record == m_lastrecord) {
            grow(s);
            record = m_current + 1;
        }
        m_current = record;
        return *record;
    }
    friend void vm_resume(lua_State* s, void* nargs, int, const hksInstruction*);
};

struct ApiStack {
    HksObject* top;
    HksObject* base;
    HksObject* alloc_top;
    HksObject* bottom;
};

HksObject* non_function_call(lua_State* s, HksObject* func, HksObject* top);

}  // namespace hks

struct lua_State {
    uint8_t pad00[0x10];
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
    uint8_t pad68[0x30];
    int m_numberOfCCalls;
    uint8_t pad9c[0x24];
    int m_status;
};

}  // namespace hkbInternal

namespace hkbInternal {
namespace hks {

inline HksObject* CallStack::functionReturn(lua_State* s, int nresults, HksObject* first, bool luaCaller,
                                            HksClosure*& cl, const hksInstruction*& pc)
{
    ActivationRecord* record = m_current;
    unsigned int available = (unsigned int)(s->m_apistack.top - first);
    unsigned int n = nresults;
    if (available < n)
        n = available;
    unsigned int wanted = record->m_numExpectedReturns;
    unsigned int count = wanted;
    if (n < wanted)
        count = n;
    HksObject* dest = s->m_apistack.base - (record->m_numVarargs + 1);
    for (unsigned int i = 0; i < count; ++i)
        dest[i] = first[i];
    HksObject* base = record->m_base;
    HksClosure* closure = luaCaller ? (HksClosure*)base[-1].ptr : 0;
    HksObject* top;
    if (wanted != (unsigned int)-1) {
        if (luaCaller)
            top = base + closure->m_maxStack + record->m_numVarargs;
        else
            top = dest + wanted;
        for (HksObject* o = dest + count; o < top; ++o)
            o->t = 0;
    } else {
        top = dest + count;
    }
    cl = closure;
    pc = record->m_returnAddress;
    s->m_apistack.base = base;
    s->m_apistack.top = top;
    m_current = record - 1;
    return base;
}

}  // namespace hks
}  // namespace hkbInternal

int hkbInternal_hks_execute_0(hkbInternal::lua_State* s, const hkbInternal::hksInstruction* pc, int level);
int hkbInternal_hks_execute_1(hkbInternal::lua_State* s, const hkbInternal::hksInstruction* pc, int level);
int hkbInternal_hks_execute_2(hkbInternal::lua_State* s, const hkbInternal::hksInstruction* pc, int level);

namespace hkbInternal {
namespace hks {

static const int HKS_YIELD = -234325;

// src: PC_PDB_2019 0x141a2de10
void vm_resume(lua_State* s, void* nargs, int, const hksInstruction*)
{
    int status = s->m_status;
    s->m_status = 2;
    const hksInstruction* pc;
    CallStack* callStack;
    if (status == 1) {
        HksObject* top = s->m_apistack.top;
        HksObject* func = top - ((size_t)nargs + 1);
        ptrdiff_t funcIndex = func - s->m_apistack.bottom;
        int type = func->t & 0xf;
        switch (type) {
        case 9:
            goto luaCall;
        case 10:
            goto cCall;
        }
        s->m_apistack.top = non_function_call(s, func, top);
        func = s->m_apistack.bottom + funcIndex;
        type = func->t & 0xf;
        if (type == 9)
            goto luaCall;
        if (type != 10) {
            hksi_luaL_error(s, "Attempt to call a %s value", hksi_lua_typename(s, type));
            return;
        }
    cCall:
        {
            HksObject* cTop = s->m_apistack.top;
            cclosure* closure = (cclosure*)func->ptr;
            CallStack::ActivationRecord& record = s->m_callStack.pushRecord(s);
            record.m_base = s->m_apistack.base;
            record.m_tailCallDepth = 0;
            record.m_numVarargs = 0;
            record.m_numExpectedReturns = -1;
            record.m_returnAddress = 0;
            s->m_apistack.top = cTop;
            s->m_apistack.base = func + 1;
            if ((int)(s->m_apistack.alloc_top - cTop) < 20)
                s->m_callStack.growApiStack(s, 20);
            int (*function)(lua_State*) = closure->m_function;
            if (++s->m_numberOfCCalls > 0x80)
                hksi_luaL_error(s, str_C_stack_overflow_too_many_d_nested_C_fun, 0x80);
            int nresults = function(s);
            --s->m_numberOfCCalls;
            if (nresults == HKS_YIELD) {
                s->m_status = 3;
                return;
            }
            s->m_callStack.cFunctionReturn<0>(s, nresults);
            s->m_status = 1;
            return;
        }
    luaCall:
        callStack = &s->m_callStack;
        pc = ((HksClosure*)func->ptr)->m_code;
        callStack->functionCall<1>(s, -1, func, s->m_apistack.top, 0);
    } else {
        callStack = &s->m_callStack;
        HksClosure* cl;
        callStack->functionReturn(s, (int)(s->m_apistack.top - s->m_apistack.base), s->m_apistack.base, true, cl, pc);
    }

    int level = callStack->getLevel();
    int nresults = 0;
    int vmMode = s->m_global->m_vmMode;
    if (vmMode == 0)
        nresults = hkbInternal_hks_execute_0(s, pc, level);
    else if (vmMode == 1)
        nresults = hkbInternal_hks_execute_1(s, pc, level);
    else if (vmMode == 2)
        nresults = hkbInternal_hks_execute_2(s, pc, level);
    if (nresults == HKS_YIELD) {
        s->m_status = 3;
        return;
    }

    // Q14: CallStack::functionReturn(s, nresults, top - nresults, false, ...) written out: the game inlines it here
    {
        HksObject* top = s->m_apistack.top;
        CallStack::ActivationRecord* record = callStack->m_current;
        HksObject* first = top - nresults;
        unsigned int wanted = record->m_numExpectedReturns;
        unsigned int n = nresults;
        if ((unsigned int)(top - first) < n)
            n = (unsigned int)(top - first);
        unsigned int count = wanted;
        if (n < wanted)
            count = n;
        HksObject* dest = s->m_apistack.base - (record->m_numVarargs + 1);
        for (unsigned int i = 0; i < count; ++i)
            dest[i] = first[i];
        HksObject* base = record->m_base;
        HksObject* newTop;
        if (wanted != (unsigned int)-1) {
            newTop = dest + wanted;
            for (HksObject* o = dest + count; o < newTop; ++o)
                o->t = 0;
        } else {
            newTop = dest + count;
        }
        s->m_apistack.base = base;
        s->m_apistack.top = newTop;
        callStack->m_current = record - 1;
    }
    s->m_status = 1;
}

}  // namespace hks
}  // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_vm_resume

// @f4 0x141a2e200  Havok/script/vm/virtualmachine/vm-core.cpp:1870
namespace ns_hkbInternal_hks_runProtectedAndFixStack {
namespace hkbInternal {
struct lua_State;
struct hksInstruction;
namespace hks {
struct cclosure;
struct HksClosure;
struct UserData;
struct HashTable;
struct StructInst;
struct InternString;
} // namespace hks
union HksValue {
    hks::cclosure *cClosure;
    hks::HksClosure *closure;
    hks::UserData *userData;
    hks::HashTable *table;
    hks::StructInst *tstruct;
    hks::InternString *str;
    lua_State *thread;
    void *ptr;
    float number;
    unsigned native;
    int boolean;
};
struct HksObject {
    unsigned t;
    HksValue v;
};
namespace hks {
struct CallStack {
    struct ActivationRecord {
        HksObject *m_base;
        const hksInstruction *m_returnAddress;
        short m_tailCallDepth, m_numVarargs;
        int m_numExpectedReturns;
    };
    ActivationRecord *m_records, *m_lastrecord, *m_current;
    const hksInstruction *m_current_lua_pc, *m_hook_return_addr;
    int m_hook_level;
    void recoverFromError(lua_State *, int, HksObject *);
};
struct ApiStack {
    HksObject *top, *base, *alloc_top, *bottom;
};
} // namespace hks
namespace hks {
struct HksGlobal;
struct UpValue;
struct CallSite;
struct InternString;
struct DebugHook {
    void (*m_callback)();
    int m_mask, m_count, m_counter;
    bool m_inuse;
    const hksInstruction *m_prevPC;
};
} // namespace hks
struct lua_State {
    char gcObject[16];
    hks::HksGlobal *m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
    hks::UpValue *pending;
    HksObject globals, m_cEnv;
    hks::CallSite *m_callsites;
    int m_numberOfCCalls;
    void *m_context;
    hks::InternString *m_name;
    lua_State *m_next, *m_nextStateStack;
    int m_status, m_error;
    hks::DebugHook m_debugHook;
};
namespace hks {
typedef void (*ProtectedFunction)(lua_State *, void *, int, const hksInstruction *);
int runProtected(lua_State *, ProtectedFunction, void *, int);
// src: PC_PDB_2019 0x141a2e200
int runProtectedAndFixStack(lua_State *s, ProtectedFunction f, void *arg, int numResults) {
    CallStack &calls = s->m_callStack;
    int base = int(s->m_apistack.base - s->m_apistack.bottom);
    int top = int(s->m_apistack.top - s->m_apistack.bottom);
    int level = int(calls.m_current - calls.m_records);
    int depth = s->m_numberOfCCalls;
    bool inHook = s->m_debugHook.m_inuse;
    int status = runProtected(s, f, arg, numResults);
    if (status == 0) {
        HksObject *dest = s->m_apistack.bottom + top;
        HksObject *source = s->m_apistack.top - numResults;
        for (int i = 0; i < numResults; ++i)
            dest[i] = source[i];
        s->m_apistack.base = s->m_apistack.bottom + base;
        s->m_apistack.top = s->m_apistack.bottom + top + numResults;
        return 0;
    }
    HksObject *saved = s->m_apistack.bottom + top;
    s->m_numberOfCCalls = depth;
    calls.recoverFromError(s, level, saved);
    HksObject *error = s->m_apistack.top - 1;
    s->m_apistack.top = s->m_apistack.bottom + top;
    s->m_apistack.base = s->m_apistack.bottom + base;
    HksObject *slot = s->m_apistack.top;
    *slot = *error;
    s->m_apistack.top = slot + 1;
    if (s->m_debugHook.m_inuse && !inHook) {
        calls.m_hook_return_addr = 0;
        calls.m_hook_level = -2;
        s->m_debugHook.m_inuse = inHook;
    }
    return status;
}
} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_runProtectedAndFixStack

// @f4 0x141a2e3a0  Havok/script/vm/virtualmachine/vm-core.cpp:718
namespace ns_hkbInternal_hks_vm_call_internal {
// src: PC_PDB_2019 (hkbScriptInternal.obj, hkbInternal::hks::vm_call_internal @ 0x141a2e3a0)

namespace hkbInternal {

struct lua_State;
struct hksInstruction {
    unsigned int code;
};

enum HksObjectType {
    TNIL = 0,
    TIFUNCTION = 9,
    TCFUNCTION = 10
};

enum HksBytecodeSharingMode {
    HKS_BYTECODE_SHARING_OFF = 0,
    HKS_BYTECODE_SHARING_ON = 1,
    HKS_BYTECODE_SHARING_SECURE = 2
};

namespace hks {
struct cclosure;
struct HksClosure;
}

union HksValue {
    hks::cclosure* cClosure;
    hks::HksClosure* closure;
};

struct HksObject {
    unsigned int t;
    HksValue v;
};

const char* hksi_lua_typename(lua_State* s, int t);
int hksi_luaL_error(lua_State* s, const char* fmt, ...);

namespace hks {

struct cclosure {
    char pad00[0x10];
    int (*m_function)(lua_State*);
};

struct HksClosure {
    char pad00[0x21];
#pragma pack(push, 1)
    struct MethodCache {
        const HksObject* consts;
        const hksInstruction* inst;
        unsigned short m_numRegisters;
        unsigned char m_flags;
        unsigned char num_params;
    };
#pragma pack(pop)
    MethodCache m_cache;
};

struct HksGlobal {
    char pad00[0x1c0];
    HksBytecodeSharingMode m_bytecodeSharingMode;
};

struct ApiStack {
    HksObject* top;
    HksObject* base;
    HksObject* alloc_top;
    HksObject* bottom;
};

class CallStack {
public:
    struct ActivationRecord {
        HksObject* m_base;
        const hksInstruction* m_returnAddress;
        short m_tailCallDepth;
        short m_numVarargs;
        int m_numExpectedReturns;
    };

private:
    ActivationRecord* m_records;
    ActivationRecord* m_lastrecord;
    ActivationRecord* m_current;
    char pad18[0x18];

    void grow(lua_State* s);

    // src: PC_PDB_2019 (0x141a5c470)
    __forceinline ActivationRecord& pushRecord(lua_State* s) {
        ActivationRecord* next = m_current + 1;
        if (next == m_lastrecord) {
            grow(s);
            next = m_current + 1;
        }
        m_current = next;
        return *next;
    }

public:
    void growApiStack(lua_State* s, int n);

    template <bool B>
    HksObject* cFunctionReturn(lua_State* s, int numReturned);

    template <bool B>
    HksObject* functionCall(lua_State* s, int nresults, HksObject* func, HksObject* top, const hksInstruction* pc);

    // src: PC_PDB_2019 (0x141a4ee90)
    __forceinline HksObject* functionReturn(lua_State* s, int numReturned, HksObject* firstResult, bool isLua);

    friend void vm_call_internal(lua_State* s, void* nargs_ptr, int nresults, const hksInstruction* pc);
};

HksObject* non_function_call(lua_State* s, HksObject* func, HksObject* top);

} // namespace hks

struct lua_State {
    char pad00[0x10];
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
    char pad68[0x30];
    int m_numberOfCCalls;
};

namespace hks {

// src: PC_PDB_2019 (0x141a4ee90)
__forceinline HksObject* CallStack::functionReturn(lua_State* s, int numReturned, HksObject* firstResult, bool isLua) {
    ActivationRecord* rec = m_current;
    unsigned int expected = static_cast<unsigned int>(rec->m_numExpectedReturns);
    unsigned int available = static_cast<unsigned int>(s->m_apistack.top - firstResult);
    unsigned int actual = static_cast<unsigned int>(numReturned);
    if (available < actual) {
        actual = available;
    }
    unsigned int toCopy = (actual < expected) ? actual : expected;
    HksObject* dest = s->m_apistack.base - (rec->m_numVarargs + 1);
    for (unsigned int i = 0; i < toCopy; ++i) {
        dest[i] = firstResult[i];
    }
    HksObject* prevBase = rec->m_base;
    HksObject* newTop;
    if (expected != static_cast<unsigned int>(-1)) {
        if (isLua) {
            HksClosure* caller = (prevBase - 1)->v.closure;
            newTop = prevBase + caller->m_cache.m_numRegisters + rec->m_numVarargs;
        } else {
            newTop = dest + expected;
        }
        for (HksObject* cur = dest + toCopy; cur < newTop; ++cur) {
            cur->t = TNIL;
        }
    } else {
        newTop = dest + toCopy;
    }
    s->m_apistack.base = prevBase;
    s->m_apistack.top = newTop;
    m_current = rec - 1;
    return prevBase;
}

// src: PC_PDB_2019 (0x141a4cd70)
__forceinline int callCFunction(lua_State* s, const cclosure* c) {
    int (*fn)(lua_State*) = c->m_function;
    if (++s->m_numberOfCCalls > 128) {
        hksi_luaL_error(s, "C stack overflow: too many (%d) nested C function calls.\n", 128);
    }
    int ret = fn(s);
    --s->m_numberOfCCalls;
    return ret;
}

extern int hkbInternal_hks_execute_0(lua_State* s, const hksInstruction* pc, int callDepth);
extern int hkbInternal_hks_execute_1(lua_State* s, const hksInstruction* pc, int callDepth);
extern int hkbInternal_hks_execute_2(lua_State* s, const hksInstruction* pc, int callDepth);

void vm_call_internal(lua_State* s, void* nargs, int nresults, const hksInstruction* pc) {
    if (nresults > 0 && s->m_apistack.top + nresults > s->m_apistack.alloc_top) {
        s->m_callStack.growApiStack(s, nresults);
    }

    HksObject* top = s->m_apistack.top;
    HksObject* func = top - (reinterpret_cast<ptrdiff_t>(nargs) + 1);
    int type = func->t & 0xf;
    ptrdiff_t funcOffset = func - s->m_apistack.bottom;

    switch (type) {
    default: {
        s->m_apistack.top = non_function_call(s, func, top);
        func = s->m_apistack.bottom + funcOffset;
        type = static_cast<int>(func->t & 0xf);
        if (type == TIFUNCTION) {
            goto call_lua;
        }
        if (type == TCFUNCTION) {
            goto call_c;
        }
        hksi_luaL_error(s, "Attempt to call a %s value", hksi_lua_typename(s, type));
        break;
    }
    case TCFUNCTION:
    call_c: {
        HksObject* curTop = s->m_apistack.top;
        const cclosure* c = func->v.cClosure;
        CallStack::ActivationRecord& rec = s->m_callStack.pushRecord(s);
        rec.m_base = s->m_apistack.base;
        rec.m_tailCallDepth = 0;
        rec.m_numVarargs = 0;
        rec.m_numExpectedReturns = nresults;
        rec.m_returnAddress = pc;
        s->m_apistack.base = func + 1;
        s->m_apistack.top = curTop;
        if (static_cast<int>(s->m_apistack.alloc_top - curTop) < 20) {
            s->m_callStack.growApiStack(s, 20);
        }
        int numReturned = callCFunction(s, c);
        s->m_callStack.cFunctionReturn<false>(s, numReturned);
        break;
    }
    case TIFUNCTION:
    call_lua: {
        if (++s->m_numberOfCCalls > 128) {
            hksi_luaL_error(s, "C stack overflow: too many (%d) nested C function calls.\n", 128);
        }
        HksClosure* cl = func->v.closure;
        s->m_callStack.functionCall<true>(s, nresults, func, s->m_apistack.top, pc);
        const hksInstruction* inst = cl->m_cache.inst;
        HksBytecodeSharingMode mode = s->m_global->m_bytecodeSharingMode;
        int numReturned = 0;
        if (mode == HKS_BYTECODE_SHARING_OFF) {
            numReturned = hkbInternal_hks_execute_0(s, inst, 0);
        } else if (mode == HKS_BYTECODE_SHARING_ON) {
            numReturned = hkbInternal_hks_execute_1(s, inst, 0);
        } else if (mode == HKS_BYTECODE_SHARING_SECURE) {
            numReturned = hkbInternal_hks_execute_2(s, inst, 0);
        }
        s->m_callStack.functionReturn(s, numReturned, s->m_apistack.top - numReturned, false);
        --s->m_numberOfCCalls;
        break;
    }
    }
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_vm_call_internal

// @f4 0x141a2e6a0  Havok/script/vm/virtualmachine/compiler/compilerinterface.cpp:42
namespace ns_hkbInternal_hks_CompilerFuncInner {
// src: reasoned
class CompilerParseAcceptor {
public:
  virtual void VSlot0();
  virtual void VSlot1();
  virtual void VSlot2();
  virtual void VSlot3();
  virtual void VSlot4();
  virtual void VSlot5();
  virtual void VSlot6();
  virtual void VSlot7();
  virtual void VSlot8();
  virtual void VSlot9();
  virtual void VSlot10();
  virtual void VSlot11();
  virtual void VSlot12();
  virtual void VSlot13();
  virtual void VSlot14();
  virtual void VSlot15();
  virtual void VSlot16();
  virtual void VSlot17();
  virtual void VSlot18();
  virtual void VSlot19();
  virtual void VSlot20();
  virtual void VSlot21();
  virtual void VSlot22();
  virtual void VSlot23();
  virtual void VSlot24();
  virtual void VSlot25();
  virtual void VSlot26();
  virtual void VSlot27();
  virtual void VSlot28();
  virtual void VSlot29();
  virtual void VSlot30();
  virtual void VSlot31();
  virtual void VSlot32();
  virtual void VSlot33();
  virtual void VSlot34();
  virtual void VSlot35();
  virtual void VSlot36();
  virtual void VSlot37();
  virtual void VSlot38();
  virtual void VSlot39();
  virtual void VSlot40();
  virtual void VSlot41();
  virtual void VSlot42();
  virtual void VSlot43();
  virtual void VSlot44();
  virtual void VSlot45();
  virtual void VSlot46();
  virtual void VSlot47();
  virtual void VSlot48();
  virtual void VSlot49();
  virtual void VSlot50();
  virtual void VSlot51();
  virtual void VSlot52();
  virtual void VSlot53();
  virtual void VSlot54();
  virtual void VSlot55();
  virtual void VSlot56();
  virtual void VSlot57();
  virtual void VSlot58();
  virtual void VSlot59();
  virtual void VSlot60();
  virtual void VSlot61();
  virtual void VSlot62();
  virtual void VSlot63();
  virtual void VSlot64();
  virtual void VSlot65();
  virtual void VSlot66();
  virtual void VSlot67();
  virtual void VSlot68();
  virtual void VSlot69();
  virtual void VSlot70();
  virtual void VSlot71();
  virtual void VSlot72();
  virtual void VSlot73();
  virtual void VSlot74();
  virtual void VSlot75();
  virtual void VSlot76();
  virtual void VSlot77();
  virtual void VSlot78();
  virtual void VSlot79();
  virtual void VSlot80();
  virtual void VSlot81();
  virtual void VSlot82();
  virtual void VSlot83();
  virtual void VSlot84();
  virtual void VSlot85();
  virtual void VSlot86();
  virtual void VSlot87();
  virtual void VSlot88();
  virtual void VSlot89();
  virtual void VSlot90();
  virtual void VSlot91();
  virtual void VSlot92();
  virtual void VSlot93();
  virtual void VSlot94();
  virtual void VSlot95();
  virtual void VSlot96();
  virtual void VSlot97();
  virtual void VSlot98();
  virtual void VSlot99();
  virtual void VSlot100();
  virtual void VSlot101();
  virtual void VSlot102();
  virtual void VSlot103();
  virtual void VSlot104();
  virtual void VSlot105();
  virtual void VSlot106();
  virtual void VSlot107();
  virtual void VSlot108();
  virtual void VSlot109();
  virtual void VSlot110();
  virtual void VSlot111();
  virtual void VSlot112();
  virtual void VSlot113();
  virtual void VSlot114();
  virtual void VSlot115();
  virtual void VSlot116();
  virtual void VSlot117();
  virtual void VSlot118();
  virtual void VSlot119();
  virtual void VSlot120();
  virtual void VSlot121();
  virtual void VSlot122();
  virtual void VSlot123();
  virtual void VSlot124();
  virtual void VSlot125();
  virtual void VSlot126();
  virtual void VSlot127();
  virtual void VSlot128();
  virtual void VSlot129();
  virtual void VSlot130();
  virtual void VSlot131();
  virtual void VSlot132();
  virtual void VSlot133();
  virtual void VSlot134();
  virtual void VSlot135();
  virtual void VSlot136();
  virtual void VSlot137();
  virtual void VSlot138();
  virtual void VSlot139();
  virtual void VSlot140();
  virtual void VSlot141();
  virtual void VSlot142();
  virtual void VSlot143();
  virtual void VSlot144();
  virtual void VSlot145();
  virtual void* GetFunction();
};
struct Parser;
struct HksObject { int type; int pad; void* value; };
struct lua_State { char pad0[0x48]; HksObject* top; char pad1[0x28]; void* m_context; };
struct CompilerFuncData { Parser* parser; CompilerParseAcceptor* iface; };
void hkbInternal_hks_Parser_parse(Parser* p);
void* hkbInternal_hks_createHksClosure(lua_State* L, void* fn, void* ctx);
void hkbInternal_hks_CompilerFuncInner(lua_State* s, CompilerFuncData* arg)
{
  hkbInternal_hks_Parser_parse(arg->parser);
  void* fn = arg->iface->GetFunction();
  void* closure = hkbInternal_hks_createHksClosure(s, fn, s->m_context);
  HksObject o;
  o.value = closure;
  o.type = 9;
  HksObject* t = s->top;
  *t = o;
  s->top = t + 1;
}
}   // namespace ns_hkbInternal_hks_CompilerFuncInner

// @f4 0x141a2e710  Havok/script/vm/virtualmachine/compiler/compilerinterface.cpp:70
namespace ns_hkbInternal_hks_BytecodeLoaderFuncInner {
// Minimal stand-ins for the script VM types. Layouts and field names are from the
// Havok script runtime; // src: Havok Content Tools 2012.1.0
namespace hkbInternal {

struct lua_State;

namespace hks {

struct CallStack {
    // src: PC_PDB_2019 0x141a2e710
    char reserved[0x10];
    void growApiStack(lua_State* L, int count);
};

struct Method {
    char reserved[0x10];
    uint16_t numUpvalues;
};

struct HashTable;

struct StackValue {
    uint32_t tag;
    uint32_t padding;
    uint64_t value;
};

struct HksClosure {
    char reserved0[0x10];
    Method* method;
    char reserved1[0x20];
    void* upvalues[1];
};

struct UpvalData {
    StackValue value;
    StackValue* v;
    uint64_t reserved;
};

struct Upval {
    uint64_t flags;
    uint64_t reserved;
    UpvalData data;
};

enum AllocTypes {
    ALLOC_UPVALUE = 0x12
};

struct BytecodeReader {
    int readBytecode(const char* data);
    Method* getReadMethod();
};

void* getMemoryNoSweep(lua_State* L, size_t size, AllocTypes type);
HksClosure* createHksClosure(lua_State* L, Method* method, HashTable* env);

} // namespace hks

struct GlobalState {
    char reserved[0xb8];
    uint32_t gcState;
};

struct lua_State {
    char reserved0[0x10];
    GlobalState* global;
    hks::CallStack callStack;
    char reserved1[0x20];
    hks::StackValue* top;
    char reserved2[8];
    hks::StackValue* stackLast;
    char reserved3[0x18];
    hks::HashTable* env;
};

struct BytecodeLoaderArgs {
    hks::BytecodeReader* reader;
    const char* bytecode;
};

int hksi_lua_error(lua_State* L);

namespace hks {

// src: PC_PDB_2019 0x141a2e710
void BytecodeLoaderFuncInner(lua_State* s, BytecodeLoaderArgs* arg, int /*__formal*/, void* /*o*/)
{
    if (arg->reader->readBytecode(arg->bytecode) == 0)
        hksi_lua_error(s);

    if (s->top + 1 > s->stackLast)
        s->callStack.growApiStack(s, 1);

    hks::StackValue* slot = s->top;
    slot->tag = 0;
    s->top = slot + 1;

    hks::Method* method = arg->reader->getReadMethod();
    hks::HksClosure* closure = createHksClosure(s, method, s->env);

    hks::StackValue o;
    o.tag = 9;
    o.value = reinterpret_cast<uint64_t>(closure);
    *(hks::StackValue*)(s->top - 1) = o;

    int index = 0;
    if (index >= closure->method->numUpvalues)
        return;

    void** upvalues = closure->upvalues;
    do {
        hks::Upval* up = (hks::Upval*)getMemoryNoSweep(s, sizeof(hks::Upval), hks::ALLOC_UPVALUE);
        memset(&up->data, 0, sizeof(up->data));
        if (s->global->gcState == 1)
            up->flags |= 1;
        *upvalues = up;
        up->data.v = &up->data.value;

        method = closure->method;
        uint16_t count = method->numUpvalues;
        ++index;
        ++upvalues;
        if (index >= count)
            break;
    } while (true);
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_BytecodeLoaderFuncInner

// @f4 0x141a2e820  Havok/script/vm/virtualmachine/compiler/compilerinterface.cpp:115
extern void hkbInternal_hks_specialize_instruction_sequence(uint64_t, uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_optimize_method(uint64_t s,int64_t m)
{
  int index;
  int64_t index2;

  hkbInternal_hks_specialize_instruction_sequence((uint64_t)(s), (uint64_t)(*(uint64_t *)(m + 0x30)), (uint64_t)(*(uint64_t *)(m + 0x20)), (uint64_t)(*(uint32_t *)(m + 0x18)));
  index = 0;
  if (0 < *(int *)(m + 0x38)) {
    index2 = 0;
    do {
      hkbInternal_hks_optimize_method(s,*(uint64_t *)(*(int64_t *)(m + 0x40) + index2));
      index = index + 1;
      index2 = index2 + 8;
    } while (index < *(int *)(m + 0x38));
  }
  return;
}

// @f4 0x141a2e8a0  Havok/script/vm/virtualmachine/compiler/compilerinterface.cpp:216
namespace ns_hkbInternal_hks_CompilerFunc {
extern const char str_Attempting_to_load_bytecode_in_shared_mo[];
extern const char str_Only_inplace_referenced_bytecode_may_be[];
extern const char str_Attempt_to_load_source_code_into_a_secur[];

namespace hkbInternal {

struct lua_State;
struct hksInstruction;
struct BytecodeLoaderArgs;
typedef const char* (*LuaReader)(lua_State*, void*, size_t*); // src: reader callback signature

enum HksError {
    HKS_ERRSYNTAX = -4 // src: reasoned from the compile error paths
};

enum HksBytecodeSharingMode { // src: modding community
    HKS_BYTECODE_SHARING_OFF,
    HKS_BYTECODE_SHARING_ON,
    HKS_BYTECODE_SHARING_SECURE
};

struct HksCompilerSettings { // src: PC_PDB_2019 0x141a02dc0
    __declspec(nothrow) size_t getStripSize() const; // Q14: compilation errors are handled by the protected callback.

    std::aligned_storage<0x18, 8>::type options;
    HksBytecodeSharingMode bytecodeSharingMode;
};

int hksi_hks_error(lua_State*, HksError); // src: PC_PDB_2019 0x141a05240
void hksi_lua_pushlstring(lua_State*, const char*, size_t); // src: PC_PDB_2019 0x141a52750

namespace hks {

enum AllocTypes {
    ALLOC_COMPILER = 0x24 // src: reasoned from the compiler object allocation
};

struct Method;
class InternString;
class CompilerToken;

class MemoryManager { // src: PC_PDB_2019 0x141a064d0
public:
    void release(void*, size_t, AllocTypes);

private:
    std::aligned_storage<0x1c0, 8>::type allocatorState;
};

struct HksGlobal { // src: modding community
    MemoryManager memory;
    HksBytecodeSharingMode bytecodeSharingMode;
};

struct HksClosure { // src: modding community
    std::aligned_storage<0x10, 8>::type closureHeader;
    Method* method;
};

struct HksObject { // src: modding community
    int type;
    union {
        HksClosure* closure;
        double number;
    } value;
};

struct ApiStack { // src: modding community
    HksObject* top;
};

} // namespace hks

struct lua_State { // src: PC_PDB_2019 0x141a03210
    std::aligned_storage<0x10, 8>::type chunkHeader;
    hks::HksGlobal* global;
    std::aligned_storage<0x30, 8>::type callStack;
    hks::ApiStack apiStack;
};

namespace hks {

class LookaheadReader { // src: PC_PDB_2019 0x141a1b260
public:
    LookaheadReader(lua_State*, LuaReader, void*);
    int hasNextByte() const;
    char peekNextByte() const;
    static const char* reader(lua_State*, void*, size_t*);

private:
    lua_State* state;
    LuaReader read;
    void* userData;
    size_t consumed;

public:
    const char* buffer;
    size_t bufferSize;
};

class BytecodeReader { // src: PC_PDB_2019 0x141a198d0
public:
    __declspec(nothrow) BytecodeReader(lua_State*, LuaReader, void*, const char*, size_t, const HksCompilerSettings*); // Q14: compilation errors are handled by the protected callback.
    __declspec(nothrow) ~BytecodeReader(); // Q14: compilation errors are handled by the protected callback.

private:
    std::aligned_storage<0x90, 8>::type readerState;
};

class CompilerReader { // src: PC_PDB_2019 0x141a1e770
public:
    __declspec(nothrow) CompilerReader(lua_State*, LuaReader, void*); // Q14: compilation errors are handled by the protected callback.

private:
    lua_State* state;
    LuaReader read;
    void* userData;
    const char* current;
    const char* end;
    size_t lookahead;
};

class CompilerLexer;
class CompilerStateInterface { // src: RTTI
public:
    __declspec(nothrow) virtual ~CompilerStateInterface() {} // Q14: the compiler state uses protected callbacks.
    virtual void signalError(const char*, const CompilerToken&) = 0;
    virtual void signalError(const char*) = 0;
    virtual unsigned getCurrentLine() = 0;
    virtual InternString* getSourceName() = 0;
    virtual unsigned getLastLine() = 0;
    virtual void pushTokenText(const CompilerToken&) = 0;
    virtual CompilerLexer* getLexer() const = 0;
    virtual void setLexer(CompilerLexer*) = 0;
};

class SimpleCompilerState : public CompilerStateInterface { // src: RTTI
public:
    __declspec(nothrow) SimpleCompilerState(lua_State* s) : state(s), lexer(0), sourceName(0) {}

    void signalError(const char*, const CompilerToken&) override;
    void signalError(const char*) override;
    unsigned getCurrentLine() override;
    InternString* getSourceName() override;
    unsigned getLastLine() override;
    void pushTokenText(const CompilerToken&) override;
    CompilerLexer* getLexer() const override;
    void setLexer(CompilerLexer*) override;

private:
    lua_State* state;
    CompilerLexer* lexer;
    InternString* sourceName;
};

class HksCharacterBuffer { // src: PC_PDB_2019 0x141a1e600
public:
    __declspec(nothrow) ~HksCharacterBuffer(); // Q14: the compiler state uses protected callbacks.

private:
    lua_State* state;
    char* buffer;
    size_t length;
    size_t capacity;
};

class CompilerLexer { // src: PC_PDB_2019 0x141a1ebc0
public:
    __declspec(nothrow) CompilerLexer(lua_State*, CompilerReader, const char*, CompilerStateInterface*); // Q14: compilation errors are handled by the protected callback.

private:
    lua_State* state;
    HksCharacterBuffer tokenText;
    std::aligned_storage<0x70, 8>::type lexerState;
};

class CompilerParseAcceptor { // src: RTTI
public:
    __declspec(nothrow) virtual ~CompilerParseAcceptor(); // Q14: the compiler state uses protected callbacks.
};

class CodeGenerator : public CompilerParseAcceptor { // src: RTTI
public:
    __declspec(nothrow) CodeGenerator(lua_State*, CompilerStateInterface*, const HksCompilerSettings&); // Q14: compilation errors are handled by the protected callback.
    __declspec(nothrow) virtual ~CodeGenerator(); // Q14: the compiler state uses protected callbacks.

private:
    std::aligned_storage<0x9318, 8>::type generatorState;
};

class Preprocessor : public CompilerParseAcceptor { // src: RTTI
public:
    __declspec(nothrow) Preprocessor(lua_State*, CompilerParseAcceptor*, const HksCompilerSettings*, CompilerStateInterface*); // Q14: compilation errors are handled by the protected callback.
    __declspec(nothrow) virtual ~Preprocessor(); // Q14: the compiler state uses protected callbacks.

private:
    std::aligned_storage<0x1a00, 8>::type preprocessorState;
};

class Parser { // src: PC_PDB_2019 0x141a1ff60
public:
    __declspec(nothrow) Parser(lua_State*, CompilerLexer*, CompilerParseAcceptor*, CompilerStateInterface*); // Q14: compilation errors are handled by the protected callback.

private:
    std::aligned_storage<0x38, 8>::type parserState;
};

struct CompilerFuncArg { // src: PC_PDB_2019 0x141a484f0
    const HksCompilerSettings* settings;
    LuaReader reader;
    void* userData;
    const char* sourceName;
};

class CompilerFuncObject { // src: PC_PDB_2019 0x141a484f0
public:
    __forceinline CompilerFuncObject(lua_State* s, LookaheadReader& lookahead, CompilerFuncArg* arg)
        : reader(s, LookaheadReader::reader, &lookahead),
          state(s),
          lexer(s, reader, arg->sourceName, &state),
          generator(s, &state, *arg->settings),
          preprocessor(s, &generator, arg->settings, &state),
          acceptor(arg->settings->getStripSize() ? static_cast<CompilerParseAcceptor*>(&preprocessor) : &generator),
          parser(s, &lexer, acceptor, &state)
    {
    }

    __forceinline ~CompilerFuncObject() {}

    CompilerReader reader;
    SimpleCompilerState state;
    CompilerLexer lexer;
    CodeGenerator generator;
    Preprocessor preprocessor;
    CompilerParseAcceptor* acceptor;
    Parser parser;
};

} // namespace hks

struct BytecodeLoaderArgs { // src: PC_PDB_2019 0x141a2e710
    hks::BytecodeReader* reader;
    const char* sourceName;
};

namespace hks {

struct CompilerPasser { // src: reasoned from the protected compiler callback
    Parser* parser;
    CompilerParseAcceptor* acceptor;
};

union ProtectedCompilerArgs { // src: reasoned from the bytecode and text compilation paths
    BytecodeLoaderArgs bytecode;
    CompilerPasser source;
};

typedef void (*ProtectedFunc)(lua_State*, void*, int, const hksInstruction*);

void* getMemoryNoHeader(lua_State*, size_t, AllocTypes); // src: PC_PDB_2019 0x141a1b3a0
__declspec(nothrow) int runProtectedAndFixStack(lua_State*, ProtectedFunc, void*, int); // Q14: compilation errors are handled by the protected callback. // src: PC_PDB_2019 0x141a2e200
void BytecodeLoaderFuncInner(lua_State*, BytecodeLoaderArgs*, int, void*); // src: PC_PDB_2019 0x141a2e710
void hkbInternal_hks_CompilerFuncInner(lua_State*, void*, int, const hksInstruction*);
void hkbInternal_hks_optimize_method(lua_State*, Method*);

// src: PC_PDB_2019 0x141a2e8a0
void CompilerFunc(lua_State* s, CompilerFuncArg* arg, int, const hksInstruction*)
{
    ProtectedCompilerArgs passer;
    LookaheadReader lookahead(s, arg->reader, arg->userData);
    if (lookahead.hasNextByte() && lookahead.peekNextByte() == '\x1b') {
        const HksBytecodeSharingMode mode = s->global->bytecodeSharingMode;
        if (mode == HKS_BYTECODE_SHARING_OFF) {
            if (arg->settings->bytecodeSharingMode != HKS_BYTECODE_SHARING_OFF) {
                hksi_lua_pushlstring(s, str_Attempting_to_load_bytecode_in_shared_mo, 69);
                hksi_hks_error(s, HKS_ERRSYNTAX);
            }
        } else if (mode == HKS_BYTECODE_SHARING_SECURE) {
            if (arg->settings->bytecodeSharingMode != HKS_BYTECODE_SHARING_ON &&
                arg->settings->bytecodeSharingMode != HKS_BYTECODE_SHARING_SECURE) {
                hksi_lua_pushlstring(s, str_Only_inplace_referenced_bytecode_may_be, 73);
                hksi_hks_error(s, HKS_ERRSYNTAX);
            }
        }

        int status;
        {
            BytecodeReader reader(s, arg->reader, arg->userData, lookahead.buffer, lookahead.bufferSize, arg->settings);
            passer.bytecode.sourceName = arg->sourceName;
            passer.bytecode.reader = &reader;
            status = runProtectedAndFixStack(s, reinterpret_cast<ProtectedFunc>(BytecodeLoaderFuncInner), &passer.bytecode, 1);
        }
        if (status) {
            hksi_hks_error(s, static_cast<HksError>(status));
        }
        return;
    }

    if (s->global->bytecodeSharingMode == HKS_BYTECODE_SHARING_SECURE) {
        hksi_lua_pushlstring(s, str_Attempt_to_load_source_code_into_a_secur, 48);
        hksi_hks_error(s, HKS_ERRSYNTAX);
    }

    void* memory = getMemoryNoHeader(s, sizeof(CompilerFuncObject), ALLOC_COMPILER);
    CompilerFuncObject* object = new (memory) CompilerFuncObject(s, lookahead, arg);
    passer.source.parser = &object->parser;
    passer.source.acceptor = object->acceptor;
    const int status = runProtectedAndFixStack(s, hkbInternal_hks_CompilerFuncInner, &passer.source, 1);
    object->~CompilerFuncObject();
    s->global->memory.release(memory, sizeof(CompilerFuncObject), ALLOC_COMPILER);

    if (status) {
        hksi_hks_error(s, static_cast<HksError>(status));
    } else if (s->global->bytecodeSharingMode == HKS_BYTECODE_SHARING_OFF) {
        hkbInternal_hks_optimize_method(s, s->apiStack.top[-1].value.closure->method);
    }
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_CompilerFunc

// @f4 0x141a2ec00  Havok/script/vm/virtualmachine/compiler/CompilerLexer.cpp:845
uint32_t hkbInternal_hks_HighBitIsSet(uint8_t value)
{
    return ((uint32_t)(int8_t)value >> 7) & 1;
}

// @f4 0x141a2ec10  Havok/script/vm/virtualmachine/debug/vm-debug.cpp:149
namespace ns_hkbInternal_getPC {
struct LuaState
{
    uint8_t m_pad240[0x240];  // 0x000
    int     m_pc;             // 0x240
    int     m_field244;       // 0x244
};

void* hkbInternal_hks_CallStack_getPC(void* pCallStack, LuaState* pState, int pc);

void* hkbInternal_getPC(LuaState* s, LuaState* db)
{
    if (db->m_field244 != 0)
        return 0;
    return hkbInternal_hks_CallStack_getPC((char*)s + 0x18, s, db->m_pc);
}
}   // namespace ns_hkbInternal_getPC

// @f4 0x141a2ec40  Havok/script/vm/virtualmachine/debug/vm-debug.cpp:169
namespace ns_hkbInternal_getLuaLocal {
struct LocalInfo {
    uint64_t name;
    int32_t start_pc;
    int32_t end_pc;
};

struct DebugInfo {
    uint8_t pad0[0x38];
    int32_t count;
    uint8_t pad3C[0x4];
    LocalInfo* data;
};

struct Method {
    uint8_t pad0[0x20];
    uint8_t* base;
    uint8_t pad28[0x20];
    DebugInfo* locals;
};

namespace hkbInternal {

// src: PC_PDB_2019 0x141a2ec40
uint64_t getLuaLocal(Method* m, uint8_t* pc, int n)
{
    if (!pc)
        return 0;
    DebugInfo* info = m->locals;
    if (!info)
        return 0;
    int64_t count = info->count;
    if (n > (int32_t)count)
        return 0;
    int64_t index = (pc - m->base) >> 2;
    LocalInfo* locals = info->data;
    int found = 0;
    int64_t i = found;
    if (count > 0) {
        do {
            if (n <= 0)
                break;
            if (locals[i].start_pc <= (int32_t)index && locals[i].end_pc >= (int32_t)index)
                --n;
            if (n == 0)
                return locals[found].name + 0x14;
            ++found;
            ++i;
        } while (i < count);
    }
    return 0;
}

}
}   // namespace ns_hkbInternal_getLuaLocal

// @f4 0x141a2ecb0  Havok/script/vm/virtualmachine/debug/vm-debug.cpp:204
namespace ns_hkbInternal_getlocal {
// Minimal stand-ins for the script-state types (src: Havok Content Tools 2012.1.0).
struct lua_State;
struct lua_Debug;
struct HksFunction;
struct HksObject;
struct CallStack;

extern "C" {
bool hkbInternal_hks_CallStack_isLua(CallStack* self, lua_State* state, int level);
void* hkbInternal_getPC(lua_State* state, lua_Debug* ar);
HksFunction* hkbInternal_hks_CallStack_getLuaFunction(CallStack* self, lua_State* state, int level);
const char* hkbInternal_getLuaLocal(void* locals, void* pc, int n);
HksObject* hkbInternal_hks_CallStack_getBase(CallStack* self, lua_State* state, int level);
HksObject* hkbInternal_hks_CallStack_getTop(CallStack* self, lua_State* state, int level);
}

struct lua_Debug {
    uint8_t reserved[0x240];
    int level;
    int event;
};

struct CallStack {
    uint8_t* stackBegin;   // +0x00
    uint8_t reserved[8];
    uint8_t* stackEnd;     // +0x10
};

struct lua_State {
    uint8_t reserved[0x18];
    CallStack callStack;   // +0x18
};

struct HksFunction {
    uint8_t reserved[0x10];
    void* locals;          // +0x10
};

struct HksObject {
    uint64_t value;        // +0x00
    uint32_t type;         // +0x08
    uint32_t reserved;
};

namespace hkbInternal {

const char* getlocal(lua_State* s, lua_Debug* ar, int n) {  // src: PC_PDB_2019 0x141a2ecb0
    if (ar->event == 0) {
        const int level = ar->level;
        if (level >= 0) {
            if (level <= static_cast<int>((s->callStack.stackEnd - s->callStack.stackBegin) / 24)) {
                if (n > 0) {
                    if (hkbInternal_hks_CallStack_isLua(&s->callStack, s, level)) {
                        void* pc = hkbInternal_getPC(s, ar);
                        HksFunction* function = hkbInternal_hks_CallStack_getLuaFunction(&s->callStack, s, level);
                        const char* name = hkbInternal_getLuaLocal(function->locals, pc, n);
                        if (name)
                            return name;
                    }
                    HksObject* base = hkbInternal_hks_CallStack_getBase(&s->callStack, s, level);
                    HksObject* entry = base + (n - 1);
                    HksObject* top = hkbInternal_hks_CallStack_getTop(&s->callStack, s, level);
                    if (entry < top)
                        return "(*temporary)";
                }
            }
        }
    }
    return 0;
}

}
}   // namespace ns_hkbInternal_getlocal

// @f4 0x141a2edc0  Havok/script/vm/virtualmachine/debug/vm-debug.cpp:235
namespace ns_hkbInternal_getFunctionName {
namespace hkbInternal {
struct lua_State;
namespace hks {
struct GenericChunkHeader { unsigned long long m_flags; };
struct ChunkHeader : GenericChunkHeader { ChunkHeader *m_next; };
class InternString : public GenericChunkHeader {
public:
    unsigned long long m_lengthbits;
    unsigned m_hash;
    char m_data[30];
};
struct HksGlobal;
}
union HksValue { hks::InternString *str; };
struct HksObject {
    unsigned t;
    HksValue v;
    bool isString() const { return (t & 15) == 4; }
};
struct hksInstruction {
    unsigned code;
    static int getOpcode(unsigned code) { return static_cast<signed char>(code >> 25) & 127; }
    int opcode() const { return getOpcode(code); }
    int regA() const { return static_cast<unsigned char>(code); }
    int regB() const { return static_cast<unsigned char>(code >> 17); }
    int operandC() const { return (code >> 8) & 511; }
    int constantIndex() const { return (code >> 8) & 131071; }
};
namespace hks {
struct Method : ChunkHeader {
    template <typename T> struct Array {
        unsigned size;
        T *data;
    };
    struct LocalInfo;
    struct DebugInfo {
        unsigned line_defined, last_line_defined;
        Array<unsigned> lineInfo;
        Array<InternString *> upvalInfo;
        InternString *source, *name;
        Array<LocalInfo> localInfo;
    };
    unsigned short num_upvals, m_numRegisters;
    unsigned char num_params, m_flags;
    Array<const hksInstruction> instructions;
    Array<HksObject> constants;
    Array<Method *> children;
    DebugInfo *m_debug;
};
struct HksClosure : ChunkHeader {
    Method *m_method;
};
struct CallStack {
    const hksInstruction *getPC(lua_State *, int) const;
    int getTailCallDepth(int) const;
    bool isLua(lua_State *, int) const;
};
}
struct lua_State : hks::ChunkHeader {
    hks::HksGlobal *m_global;
    hks::CallStack m_callStack;
};
struct lua_Debug {
    int event;
    const char *name, *namewhat;
    const char *what, *source;
    int currentline, nups, nparams, ishksfunc, linedefined, lastlinedefined;
    char short_src[512];
    int callstack_level, is_tail_call;
};
}
using namespace hkbInternal;
using hkbInternal::hks::Method;
extern hks::HksClosure *hkbInternal_hks_CallStack_getLuaFunction(hks::CallStack *, lua_State *, int);
extern const char *hkbInternal_getLuaLocal(Method *, const hksInstruction *, int);
extern const char str_empty[], str_empty_23[], str_local[];
namespace {
enum Opcode {
    OP_GETFIELD = 0,
    OP_CALL_I = 2,
    OP_CALL_C = 3,
    OP_EQ = 4,
    OP_EQ_BK = 5,
    OP_GETGLOBAL = 6,
    OP_MOVE = 7,
    OP_SELF = 8,
    OP_GETTABLE_S = 10,
    OP_GETTABLE_N = 11,
    OP_GETTABLE = 12,
    OP_SETFIELD = 15,
    OP_SETTABLE_S = 16,
    OP_SETTABLE_S_BK = 17,
    OP_SETTABLE_N = 18,
    OP_SETTABLE_N_BK = 19,
    OP_SETTABLE = 20,
    OP_SETTABLE_BK = 21,
    OP_TAILCALL_I = 22,
    OP_TAILCALL_C = 23,
    OP_TAILCALL_M = 24,
    OP_SETGLOBAL = 27,
    OP_CALL_M = 29,
    OP_CALL = 30,
    OP_TAILCALL = 37,
    OP_GETUPVAL = 38,
    OP_ADD = 40,
    OP_ADD_BK = 41,
    OP_SUB = 42,
    OP_SUB_BK = 43,
    OP_MUL = 44,
    OP_MUL_BK = 45,
    OP_DIV = 46,
    OP_DIV_BK = 47,
    OP_MOD = 48,
    OP_MOD_BK = 49,
    OP_POW = 50,
    OP_POW_BK = 51,
    OP_UNM = 53,
    OP_TAILCALL_I_R1 = 68,
    OP_CALL_I_R1 = 69,
    OP_GETFIELD_R1 = 73,
    OP_SETFIELD_R1 = 74,
    OP_DATA = 76,
    OP_GETFIELD_MM = 88,
    OP_GETGLOBAL_MEM = 91,
};
}

extern const char str_upvalue[]; // "upvalue"
extern const char str_mul[]; // "__mul"
extern const char str_pow[]; // "__pow"
extern const char str_mod[]; // "__mod"
extern const char str_div[]; // "__div"
extern const char str_newindex[]; // "__newindex"
extern const char str_metamethod[]; // "metamethod"
extern const char str_stripped[]; // "(*stripped)"
extern const char str_index_2[]; // "__index"
extern const char str_field[]; // "field"
extern const char str_add_2[]; // "__add"
extern const char str_unm[]; // "__unm"
extern const char str_eq[]; // "__eq"
extern const char str_sub[]; // "__sub"
extern const char str_method[]; // "method"
extern const char str_global[]; // "global"

namespace hkbInternal {
// src: PC_PDB_2019 0x141a2edc0
void getFunctionName(lua_State *s, lua_Debug *db) {
    const int level = db->callstack_level;
    db->name = 0;
    db->namewhat = str_empty;
    if (level < 1 || db->is_tail_call) return;
    const hksInstruction *pc = s->m_callStack.getPC(s, level - 1);
    if (s->m_callStack.getTailCallDepth(level) || !s->m_callStack.isLua(s, level - 1) || !pc)
        return;
    hks::HksClosure *closure = hkbInternal_hks_CallStack_getLuaFunction(&s->m_callStack, s, level - 1);
    unsigned callerCode = pc->code;
    Method *method = closure->m_method;
    HksObject *constants = method->constants.data;
    while (static_cast<unsigned char>(hksInstruction::getOpcode(callerCode)) == OP_DATA && pc > method->instructions.data)
        callerCode = (--pc)->code;
    switch (hksInstruction::getOpcode(callerCode)) {
    case OP_CALL_I: case OP_CALL_C: case OP_CALL_M: case OP_CALL:
    case OP_CALL_I_R1: case OP_TAILCALL_I: case OP_TAILCALL_C:
    case OP_TAILCALL_M: case OP_TAILCALL: case OP_TAILCALL_I_R1: {
        int reg = static_cast<unsigned char>(callerCode);
        for (--pc; pc >= method->instructions.data && pc < method->instructions.data + method->instructions.size;) {
            hksInstruction instruction = *pc--;
            int op = instruction.opcode();
            if (op == OP_DATA || instruction.regA() != reg) continue;
            switch (op) {
            case OP_CALL_I: case OP_CALL_C: case OP_CALL_M: case OP_CALL: case OP_CALL_I_R1:
                return;
            case OP_MOVE:
                reg = instruction.regB();
                if (reg >= method->m_numRegisters) break;
                db->namewhat = str_local;
                db->name = method->m_debug && method->m_debug->localInfo.size ?
                    hkbInternal_getLuaLocal(method, pc + 2, reg + 1) : str_stripped;
                return;
            case OP_GETUPVAL: {
                if (method->m_debug) {
                    db->namewhat = str_upvalue;
                    Method::DebugInfo *debug = method->m_debug;
                    int upvalue = instruction.regB();
                    if (upvalue < int(debug->upvalInfo.size))
                        db->name = debug->upvalInfo.data[upvalue]->m_data;
                } else {
                    db->namewhat = str_upvalue;
                    db->name = str_stripped;
                }
                return;
            }
            case OP_GETGLOBAL: case OP_GETGLOBAL_MEM: {
                HksObject &value = constants[instruction.constantIndex()];
                if (value.isString()) {
                    db->namewhat = str_global;
                    db->name = value.v.str->m_data;
                }
                return;
            }
            case OP_SELF: {
                db->namewhat = str_method;
                int key = instruction.operandC();
                if (key >= 256)
                    db->name = constants[key & 255].v.str->m_data;
                return;
            }
            case OP_GETTABLE: case OP_GETTABLE_S: {
                db->namewhat = str_field;
                int key = instruction.operandC();
                if (key >= 256) {
                    HksObject &value = constants[key & 255];
                    db->name = value.isString() ? value.v.str->m_data : str_empty_23;
                }
                return;
            }
            case OP_GETFIELD: case OP_GETFIELD_R1: {
                int field = static_cast<unsigned char>(instruction.code >> 8);
                HksObject &value = constants[field];
                db->namewhat = str_field;
                if (value.isString()) db->name = value.v.str->m_data;
                else db->name = str_empty_23;
                return;
            }
            }
        }
        break;
    }
    case OP_EQ: case OP_EQ_BK:
        db->namewhat = str_metamethod;
        db->name = str_eq;
        break;
    case OP_ADD: case OP_ADD_BK:
        db->namewhat = str_metamethod;
        db->name = str_add_2;
        break;
    case OP_SUB: case OP_SUB_BK:
        db->namewhat = str_metamethod;
        db->name = str_sub;
        break;
    case OP_MUL: case OP_MUL_BK:
        db->namewhat = str_metamethod;
        db->name = str_mul;
        break;
    case OP_DIV: case OP_DIV_BK:
        db->namewhat = str_metamethod;
        db->name = str_div;
        break;
    case OP_MOD: case OP_MOD_BK:
        db->namewhat = str_metamethod;
        db->name = str_mod;
        break;
    case OP_POW: case OP_POW_BK:
        db->namewhat = str_metamethod;
        db->name = str_pow;
        break;
    case OP_UNM:
        db->namewhat = str_metamethod;
        db->name = str_unm;
        break;
    case OP_GETFIELD: case OP_GETGLOBAL: case OP_SELF: case OP_GETTABLE_S:
    case OP_GETTABLE_N: case OP_GETTABLE: case OP_GETFIELD_R1: case OP_GETFIELD_MM: case OP_GETGLOBAL_MEM:
        db->namewhat = str_metamethod;
        db->name = str_index_2;
        break;
    case OP_SETFIELD: case OP_SETTABLE_S: case OP_SETTABLE_S_BK: case OP_SETTABLE_N:
    case OP_SETTABLE_N_BK: case OP_SETTABLE: case OP_SETTABLE_BK: case OP_SETGLOBAL: case OP_SETFIELD_R1:
        db->namewhat = str_metamethod;
        db->name = str_newindex;
        break;
    }
}
}
}   // namespace ns_hkbInternal_getFunctionName

// @f4 0x141a2f280  Havok/script/vm/virtualmachine/debug/vm-debug.cpp:476
namespace ns_hkbInternal_lua_getinfo_cfunction {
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
// Nested header and stack field names are inferred.
class GenericChunkHeader
{
    uintptr_t flags;
};
class ChunkHeader : public GenericChunkHeader
{
    ChunkHeader* m_next;
};
class HksGlobal;
class CallStack
{
    struct ActivationRecord;
    // Guessed: only the size matters here.
    ActivationRecord* recordsBegin;
    ActivationRecord* recordsEnd;
    ActivationRecord* currentRecord;
    const hksInstruction* savedPc;
    const hksInstruction* hookPc;
    int depth;
};
struct ApiStack
{
    HksObject* top;

};
class InternString : public GenericChunkHeader
{
    uint64_t lengthAndFlags; // Guessed.
    unsigned hash; // Guessed.
public:
    char text[1]; // Variable-length, null-terminated string data.
};
}

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

// Field names inferred from the debug API.
struct lua_Debug
{
    int event;
    const char* name;
    const char* nameKind;
    const char* functionKind;
    const char* source;
    int currentLine;
    int upvalueCount;
    int parameterCount;
    int isVararg;
    int firstLine;
    int lastLine;
    char shortSource[512]; // Short source string written by hkss_stringCopy.
};

namespace hks
{
struct HashTable;
// Field names inferred from closure creation and debug queries.
struct cclosure : ChunkHeader
{
    int (*callback)(lua_State*);
    HashTable* environment;
    short upvalueCount;
    short flags;
    InternString* name;
};
}

extern "C" void hkbInternal_getFunctionName(lua_State*, lua_Debug*);
void hkss_stringCopy(char*, size_t, const char*);

// src: PC_PDB_2019 0x141a2f280
int lua_getinfo_cfunction(lua_State* s, hks::cclosure* function, lua_Debug* record, const char* what)
{
    int pushLines = 0;
    int pushFunction = 0;
    for (; *what; ++what)
    {
        switch (*what)
        {
        case 'n':
            hkbInternal_getFunctionName(s, record);
            if (function->name)
                record->name = function->name->text;
            if (!record->name)
                record->name = "(anonymous)";
            break;
        case 'S':
            record->source = "=[C]";
            record->functionKind = "C";
            record->firstLine = record->lastLine = -1;
            hkss_stringCopy(record->shortSource, sizeof(record->shortSource), "[C]");
            break;
        case 'l':
            record->currentLine = -1;
            break;
        case 'u':
            record->parameterCount = 0;
            record->upvalueCount = function->upvalueCount;
            record->isVararg = function->flags & 1;
            break;
        case 'f':
            pushFunction = 1;
            break;
        case 'L':
            pushLines = 1;
            break;
        default:
            return 0;
        }
    }
    if (pushFunction)
    {
        HksObject func;
        func.t = 10;
        func.v.ptr = function;
        HksObject* top = s->m_apistack.top;
        *top = func;
        s->m_apistack.top = top + 1;
    }
    if (pushLines)
    {
        HksObject* top = s->m_apistack.top;
        top->t = 0;
        s->m_apistack.top = top + 1;
    }
    return 1;
}
}
}   // namespace ns_hkbInternal_lua_getinfo_cfunction

// @f4 0x141a2f460  Havok/script/vm/virtualmachine/debug/vm-debug.cpp:631
namespace ns_hkbInternal_lua_getinfo_ifunction {
namespace hkbInternal {
struct lua_State;
struct hksInstruction {
  unsigned code;
};
namespace hks {
struct InternString {
  char header[20];
  char m_data[1];
};
struct Method {
  template <class T> struct Array {
    unsigned size;
    T *data;
  };
  struct DebugInfo {
    unsigned line_defined, last_line_defined;
    Array<unsigned> lineInfo;
    Array<InternString *> upvalInfo;
    InternString *source, *name;
  };
  char gcHeader[16];
  unsigned short num_upvals, m_numRegisters;
  unsigned char num_params, m_flags;
  Array<const hksInstruction> instructions;
  char constantsAndChildren[32];
  DebugInfo *m_debug;
};
struct HksClosure {
  char gcHeader[16];
  Method *m_method;
};
struct CallStack {
  char records[48];
  void growApiStack(lua_State *, int);
};
void fillInShortSource(char *, size_t, const char *);
} // namespace hks
struct HksObject {
  unsigned t;
  union {
    hks::HksClosure *closure;
    int boolean;
  } v;
};
struct lua_State {
  char objectAndGlobal[24];
  hks::CallStack m_callStack;
  struct ApiStack {
    HksObject *top, *base, *alloc_top, *bottom;
  } m_apistack;
};
struct lua_Debug {
  int event;
  const char *name, *namewhat, *what, *source;
  int currentline, nups, nparams, ishksfunc, linedefined, lastlinedefined;
  char short_src[512];
  int callstack_level, is_tail_call;
};
extern void hkbInternal_getFunctionName(lua_State *, lua_Debug *);
extern const hksInstruction *getPC(lua_State *, lua_Debug *);
void hksi_lua_createtable(lua_State *, int, int);
void hks_obj_rawseti(lua_State *, const HksObject *, int, const HksObject *);

// src: PC_PDB_2019 0x141a2f460
int lua_getinfo_ifunction(lua_State *s, hks::HksClosure *function,
                          lua_Debug *record, const char *what) {
  hks::Method *method = function->m_method;
  int pushLines = 0, pushFunction = 0;
  for (; *what; ++what) {
    switch (*what) {
    case 'n':
      hkbInternal_getFunctionName(s, record);
      if (method->m_debug) {
        if (method->m_debug->name)
          record->name = method->m_debug->name->m_data;
        if (!record->name)
          record->name = "(anonymous)";
      } else {
        record->name = "(*stripped)";
      }
      break;
    case 'l':
      record->currentline = -1;
      if (method && method->m_debug && method->m_debug->lineInfo.size &&
          record->callstack_level != -1) {
        hks::Method::DebugInfo *info = method->m_debug;
        const hksInstruction *pc = getPC(s, record);
        if (pc)
          record->currentline =
              info->lineInfo.data[pc - method->instructions.data];
        else
          record->currentline = info->lineInfo.data[0];
      }
      break;
    case 'S':
      if (method->m_debug) {
        record->what = method->m_debug->line_defined == 0 ? "main" : "Lua";
        record->source = method->m_debug->source->m_data;
        hks::fillInShortSource(record->short_src, sizeof(record->short_src),
                               record->source);
        record->linedefined = method->m_debug->line_defined;
        record->lastlinedefined = method->m_debug->last_line_defined;
      } else {
        record->what = "(*stripped)";
        record->source = "(*stripped)";
        hks::fillInShortSource(record->short_src, sizeof(record->short_src),
                               record->source);
        record->linedefined = record->lastlinedefined = -1;
      }
      break;
    case 'u':
      record->nups = method->num_upvals;
      record->nparams = method->num_params;
      record->ishksfunc = 0;
      break;
    case 'f':
      pushFunction = 1;
      break;
    case 'L':
      pushLines = 1;
      break;
    default:
      return 0;
    }
  }
  if (pushFunction) {
    HksObject funcObject;
    funcObject.t = 9;
    funcObject.v.closure = function;
    HksObject *top = s->m_apistack.top;
    *top = funcObject;
    s->m_apistack.top = top + 1;
  }
  if (pushLines) {
    if (s->m_apistack.top + 3 > s->m_apistack.alloc_top)
      s->m_callStack.growApiStack(s, 3);
    hksi_lua_createtable(s, 1, 1);
    if (method && method->m_debug)
      for (size_t i = 0; i < method->m_debug->lineInfo.size; ++i) {
        HksObject *value = s->m_apistack.top;
        value->v.boolean = 1;
        value->t = 1;
        s->m_apistack.top = value + 1;
        hks_obj_rawseti(s, s->m_apistack.top - 2,
                        method->m_debug->lineInfo.data[i],
                        s->m_apistack.top - 1);
        --s->m_apistack.top;
      }
  }
  return 1;
}
} // namespace hkbInternal
}   // namespace ns_hkbInternal_lua_getinfo_ifunction

// @f4 0x141a2f7c0  Havok/script/vm/virtualmachine/profile/InstructionProfiler.cpp:215
namespace ns_hkbInternal_hks_InstructionProfiler_initialize {
namespace hkbInternal
{
namespace hks
{
// Header and allocator field names are inferred from their accessors.
struct GenericChunkHeader
{
    uintptr_t flags;
};

struct ChunkHeader : GenericChunkHeader
{
    ChunkHeader* next;
};

struct MemoryManager
{
    void* (*allocator)(void*, void*, size_t, size_t);
    void* userData;
};

struct HksGlobal
{
    MemoryManager memory;
};
}

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
};

namespace hks
{
enum { HKS_OPCODE_GETTABLE = 12, OpcodeCount = 92, TypeCount = 14 };

// The opcode table contains a name and per-opcode properties (field names inferred).
struct OpcodeInfo
{
    const char* name;
    unsigned uiUnknown08; // meaning unknown
    unsigned uiUnknown0C; // meaning unknown
    uint64_t uiUnknown10; // meaning unknown
    unsigned uiUnknown18; // meaning unknown
    unsigned uiUnknown1C; // meaning unknown
    unsigned uiUnknown20; // meaning unknown
    unsigned uiUnknown24; // meaning unknown
    unsigned uiUnknown28; // meaning unknown
};

extern OpcodeInfo hkbInternal_hks_s_opcodeDesc_0_m_name[];

class IProfiler
{
public:
    explicit IProfiler(const char* name) : m_name(name) {}
    virtual ~IProfiler();
    const char* m_name; // Profiler field names are inferred.
};

class FrequencyProfiler : public IProfiler
{
public:
    explicit FrequencyProfiler(const char* name) : IProfiler(name), frequency(0) {}
    virtual ~FrequencyProfiler();
    uint64_t frequency;
};

class GettableProfiler : public IProfiler
{
public:
    struct NodeC;
    struct NodeB
    {
        NodeC* children[TypeCount]; // Field names inferred from NodeB::inc and NodeB::destroy.
        uint64_t metatableHits[TypeCount]; // Counted per indexed type when a metatable is found.

        NodeB()
        {
            for (int i = 0; i < TypeCount; ++i)
            {
                children[i] = 0;
                metatableHits[i] = 0;
            }
        }
    };

    explicit GettableProfiler(const char* name) : IProfiler(name) {}
    virtual ~GettableProfiler();
    NodeB counts;
};

struct InstructionProfiler
{
    IProfiler* m_opcodes[OpcodeCount];
    void initialize(lua_State* s);
};

// src: PC_PDB_2019 0x141a2f7c0
void InstructionProfiler::initialize(lua_State* s)
{
    for (int i = 0; i < OpcodeCount; ++i)
    {
        MemoryManager& memory = s->m_global->memory;
        if (i != HKS_OPCODE_GETTABLE)
        {
            void* storage = memory.allocator(memory.userData, 0, 0, sizeof(FrequencyProfiler));
            m_opcodes[i] = new (storage) FrequencyProfiler(hkbInternal_hks_s_opcodeDesc_0_m_name[i].name);
        }
        else
        {
            void* storage = memory.allocator(memory.userData, 0, 0, sizeof(GettableProfiler));
            m_opcodes[i] = new (storage) GettableProfiler(hkbInternal_hks_s_opcodeDesc_0_m_name[i].name);
        }
    }
}
}
}
}   // namespace ns_hkbInternal_hks_InstructionProfiler_initialize

// @f4 0x141a2f8d0  Havok/script/vm/virtualmachine/profile/InstructionProfiler.cpp:237
namespace ns_hkbInternal_hks_InstructionProfiler_destroy {
namespace hkbInternal {

struct lua_State;

namespace hks {

struct HksGlobal
{
    void* (*m_alloc)(void* userData, void* ptr, size_t oldSize, size_t newSize);     // 0x00
    void* m_allocUserData;          // 0x08
};

struct IProfiler
{
    virtual ~IProfiler();
    virtual void destroy(lua_State* s);     // 0x08
};

struct InstructionProfiler
{
    void destroy(lua_State* s);

    IProfiler* m_opcodes[92];
};

}

struct lua_State
{
    char pad00[0x10];
    hks::HksGlobal* m_global;       // 0x10
};

// src: PC_PDB_2019 0x141a2f8d0
void hks::InstructionProfiler::destroy(lua_State* s)
{
    for (int i = 0; i < 92; i++) {
        m_opcodes[i]->destroy(s);
        if (i != 12)
            s->m_global->m_alloc(s->m_global->m_allocUserData, m_opcodes[i], 0x18, 0);
        else
            s->m_global->m_alloc(s->m_global->m_allocUserData, m_opcodes[i], 0xf0, 0);
        m_opcodes[i] = 0;
    }
}
}
}   // namespace ns_hkbInternal_hks_InstructionProfiler_destroy

// @f4 0x141a2f970  Havok/script/vm/virtualmachine/profile/InstructionProfiler.cpp:279
namespace ns_hkbInternal_hks_InstructionProfiler_dump {
extern char str_Instruction_profile[];
extern int hkbInternal_hks_freq_comparison(const void* a, const void* b);

namespace hkbInternal
{
namespace hks
{

struct lua_State;

struct OpcodeProfiler
{
    virtual void vfunc0() = 0;
    virtual void vfunc1() = 0;
    virtual void vfunc2() = 0;
    virtual void dump(lua_State* s, void (*log)(lua_State*, const char*, ...)) = 0;
};

class InstructionProfiler
{
public:
    // src: PC_PDB_2019 0x141a2f970
    void dump(lua_State* s, void (*log)(lua_State*, const char*, ...));

    OpcodeProfiler* m_opcodes[92];
};

void InstructionProfiler::dump(lua_State* s, void (*log)(lua_State*, const char*, ...))
{
    log(s, str_Instruction_profile);

    OpcodeProfiler* sorted[92];
    for (int i = 0; i < 92; ++i)
    {
        sorted[i] = m_opcodes[i];
    }

    qsort(sorted, 92, sizeof(OpcodeProfiler*), hkbInternal_hks_freq_comparison);

    for (int i = 0; i < 92; ++i)
    {
        sorted[i]->dump(s, log);
    }
}

}
}
}   // namespace ns_hkbInternal_hks_InstructionProfiler_dump

// @f4 0x141a2fa40  Havok/script/vm/virtualmachine/Metatable.cpp:170
namespace ns_hkbInternal_hks_setMetaTable {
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

struct HashTable
{
    void tableInsert(lua_State* s, const HksObject* key, const HksObject* value);
};

struct StructInst
{
    void setMetaSlot(lua_State* s, const HksObject* meta);
};

struct HksGlobal
{
    char pad00[0x58];
    GarbageCollector m_collector;       // 0x58
    char pad_c4[0x1d0 - 0x58 - sizeof(GarbageCollector)];
    HashTable* m_typeMetaTable;         // 0x1d0
    char pad1d8[0x208 - 0x1d8];
    HksObject m_typeNames[1];           // 0x208
};

}

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
};

namespace hks {

struct Table5 : GenericChunkHeader
{
    void* m_meta;                       // 0x10
};

struct Table7 : GenericChunkHeader
{
    void* pad10;
    void* m_meta;                       // 0x18
};

inline void* metaPointer(const HksObject* meta)
{
    unsigned int type = meta->t & 0xf;
    if (type == 0)
        return 0;
    uintptr_t p = (uintptr_t)meta->v.p;
    if (type == 12)
        p |= 1;
    return (void*)p;
}

void setMetaTable(lua_State* s, const HksObject* o, const HksObject* meta);

// src: PC_PDB_2019 0x141a2fa40
void setMetaTable(lua_State* s, const HksObject* o, const HksObject* meta)
{
    int type = o->t & 0xf;
    switch (type)
    {
    case 5:
        ((Table5*)o->v.p)->m_meta = metaPointer(meta);
        break;
    case 7:
        ((Table7*)o->v.p)->m_meta = metaPointer(meta);
        break;
    case 12:
        ((StructInst*)o->v.p)->setMetaSlot(s, meta);
        {
            GarbageCollector* structGc = &s->m_global->m_collector;
            if (structGc->isMarking())
                structGc->writeBarrier((const GenericChunkHeader*)o->v.p, meta);
        }
        return;
    default:
        s->m_global->m_typeMetaTable->tableInsert(s, &s->m_global->m_typeNames[type + 27], meta);
        return;
    }
    GarbageCollector* gc = &s->m_global->m_collector;
    if (gc->isMarking())
        gc->writeBarrier((const GenericChunkHeader*)o->v.p, meta);
}

}
}
}   // namespace ns_hkbInternal_hks_setMetaTable

// @f4 0x141a2fb50  Havok/script/vm/virtualmachine/Metatable.cpp:59
namespace ns_hkbInternal_hks_non_function_call {
// src: PC_PDB_2019 0x141a2fb50
// hkbInternal::hks::non_function_call, ref: Lua 5.1.5 ldo.c:244 tryfuncTM (MIT)

namespace hkbInternal {

struct hksInstruction;
struct lua_State;

enum HksObjectType
{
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
    TSTRUCT = 12
};

namespace hks {

struct cclosure;
struct HksClosure;
struct UserData;
struct HashTable;
class StructInst;
class InternString;
struct Metatable;
struct HksGlobal;

enum Metamethod
{
    M_MODE = 0,
    M_INDEX = 1,
    M_NEWINDEX = 2,
    M_ADD = 3,
    M_SUB = 4,
    M_MUL = 5,
    M_DIV = 6,
    M_MOD = 7,
    M_POW = 8,
    M_CONCAT = 9,
    M_LEN = 10,
    M_UNM = 11,
    M_LE = 12,
    M_EQ = 13,
    M_LT = 14,
    M_GC = 15,
    M_CALL = 16,
    M_VIZ = 17,
    M_SELF = 18
};

enum StaticStringIndex
{
    STATIC_STRING_START_TYPE = 0x1b
};

class GenericChunkHeader
{
public:
    uint64_t m_flags;
};

class ChunkHeader : public GenericChunkHeader
{
public:
    ChunkHeader* m_next;
};

} // namespace hks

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

struct HksObject
{
    unsigned int t;
    HksValue v;
};

namespace hks {

class CallStack
{
public:
    void growApiStack(lua_State* s, int amount);

    void* m_records;
    void* m_lastrecord;
    void* m_current;
    const hksInstruction* m_current_lua_pc;
    const hksInstruction* m_hook_return_addr;
    int m_hook_level;
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* alloc_top;
    HksObject* bottom;
};

class StaticStringCache
{
public:
    HksObject m_objects[41];

    HksObject getRegister(int idx)
    {
        return m_objects[idx];
    }
};

struct HksGlobal
{
    uint8_t m_pad0[0x1c8];
    HksObject m_registry;
    uint8_t m_pad1[0x30];
    StaticStringCache m_staticStringCache;
};

struct Metatable
{
    static Metatable* make(const HksObject* obj)
    {
        unsigned int t = obj->t & 0xf;
        if (t == TNIL)
            return 0;
        if (t == TSTRUCT)
            return reinterpret_cast<Metatable*>(reinterpret_cast<uintptr_t>(obj->v.ptr) | 1);
        return reinterpret_cast<Metatable*>(obj->v.ptr);
    }
};

struct HashTable : public ChunkHeader
{
    Metatable* m_meta;

    HksObject getByString(HksObject key) const;
};

struct UserData : public ChunkHeader
{
    HashTable* m_env;
    Metatable* m_meta;
};

class StructInst : public ChunkHeader
{
public:
    // PDB declares m_slotStorage[2]; trailing slot 2 holds the metatable at +0x20.
    HksValue m_slotStorage[3];

    Metatable* getMetatable() const
    {
        return reinterpret_cast<Metatable*>(m_slotStorage[2].ptr);
    }
};

HksObject HKS_METATABLE_GET(const lua_State* s, Metatable* mt, Metamethod mm);

} // namespace hks

struct lua_State : public hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

namespace hks {

inline HksObjectType objType(HksObject o)
{
    return static_cast<HksObjectType>(o.t & 0xf);
}

inline HashTable* objTable(HksObject o)
{
    return o.v.table;
}

inline UserData* objUserData(HksObject o)
{
    return o.v.userData;
}

inline StructInst* objStruct(HksObject o)
{
    return o.v.tstruct;
}

inline Metatable* getmetatable(lua_State* s, const HksObject* obj)
{
    HksObjectType type = objType(*obj);
    switch (type)
    {
    case TTABLE:
        return objTable(*obj)->m_meta;
    case TUSERDATA:
        return objUserData(*obj)->m_meta;
    case TSTRUCT:
        return objStruct(*obj)->getMetatable();
    default:
    {
        HksObject mtObj;
        mtObj = s->m_global->m_registry.v.table->getByString(
            s->m_global->m_staticStringCache.getRegister(STATIC_STRING_START_TYPE + type));
        return Metatable::make(&mtObj);
    }
    }
}

HksObject* non_function_call(lua_State* s, HksObject* func, HksObject* arg_end)
{
    if (arg_end + 1 > s->m_apistack.alloc_top)
    {
        ptrdiff_t arg_end_off = arg_end - s->m_apistack.bottom;
        ptrdiff_t func_off = func - s->m_apistack.bottom;
        s->m_callStack.growApiStack(s, 1);
        arg_end = s->m_apistack.bottom + arg_end_off;
        func = s->m_apistack.bottom + func_off;
    }

    for (HksObject* p = arg_end - 1; p >= func; --p)
    {
        *(p + 1) = *p;
    }
    ++arg_end;

    Metatable* mt = getmetatable(s, func);
    if (mt)
    {
        HksObject tm = HKS_METATABLE_GET(s, mt, M_CALL);
        if (objType(tm) != TNIL)
            *func = tm;
    }

    return arg_end;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_non_function_call

// @f4 0x141a2fcd0  Havok/script/vm/virtualmachine/Metatable.cpp:196
namespace ns_hkbInternal_hks_call_meta_two {
struct HksObject {
    uint64_t first;
    uint64_t second;
};

struct lua_State {
    uint8_t unk00[0x18];
    void* array;
    uint8_t unk20[0x28];
    HksObject* cursor;
    uint8_t unk50[0x08];
    HksObject* m_apistack_alloc_top;
};

void hkbInternal_hks_CallStack_growApiStack(void* array, lua_State* stack, uint32_t count);
void hkbInternal_hksi_lua_call(lua_State* stack, uint32_t count, uint32_t index);

HksObject* hkbInternal_hks_call_meta_two(HksObject* result, lua_State* s,
                              const HksObject* __restrict func,
                              const HksObject* __restrict o,
                              const HksObject* __restrict key)
{
    uint64_t aFirst = func->first;
    uint64_t aSecond = func->second;
    uint64_t bFirst = o->first;
    uint64_t bSecond = o->second;
    uint64_t cFirst = key->first;
    uint64_t cSecond = key->second;

    if (s->cursor + 3 > s->m_apistack_alloc_top)
        hkbInternal_hks_CallStack_growApiStack(&s->array, s, 3);

    HksObject* cur = s->cursor;
    cur[0].first = aFirst;
    cur[1].first = bFirst;
    cur[2].first = cFirst;
    cur[0].second = aSecond;
    cur[1].second = bSecond;
    cur[2].second = cSecond;
    s->cursor = cur + 3;
    hkbInternal_hksi_lua_call(s, 2u, 2u - 1);

    HksObject* top = s->cursor;
    uint64_t lastFirst = (top - 1)->first;
    uint64_t lastSecond = (top - 1)->second;
    s->cursor -= 1;
    HksObject* __restrict out = result;
    out->first = lastFirst;
    out->second = lastSecond;
    return out;
}
}   // namespace ns_hkbInternal_hks_call_meta_two

// @f4 0x141a2fda0  Havok/script/vm/virtualmachine/Metatable.cpp:106
namespace ns_hkbInternal_hks_callBinaryHandler {
// src: PC_PDB_2019 0x141a2fda0

struct HksObject
{
    unsigned __int64 mWord0;
    unsigned __int64 mWord1;
};

struct lua_State
{
    unsigned __int64 mPad[9];
    HksObject* mStack;
};

struct HksInstruction;

extern "C" char str_operator_s_is_not_supported_for_s_s_s[0x30];
extern "C" char str_operator_s_is_not_supported_for_s_s[0x28];

inline bool hasValue(HksObject aValue) { return ((unsigned int)aValue.mWord0 & 0xf) != 0; }

extern "C" HksObject hkbInternal_hks_getBinaryHandler(lua_State* apState, const HksObject* apObject, unsigned int aMeta);
extern "C" const char* hkbInternal_hksi_lua_typename(lua_State* apState, unsigned int aType);
extern "C" int hkbInternal_hksi_luaL_error(lua_State* apState, const char* apFormat, ...);
extern "C" void hkbInternal_hks_vm_call_internal(lua_State* apState, void* apBase, int aCount, const HksInstruction* apInstruction);

// src: PC_PDB_2019 0x141a2fda0
void hkbInternal_hks_callBinaryHandler(lua_State* s, const HksObject* bv, const HksObject* cv, unsigned int event,
                   const char* op, const HksInstruction* pc)
{
    lua_State* L = s;
    const HksObject* left = bv;
    const HksObject* right = cv;
    unsigned int meta = event;

    HksObject found;
    {
        found = hkbInternal_hks_getBinaryHandler(L, left, meta);
        if (!hasValue(found))
            found = hkbInternal_hks_getBinaryHandler(L, right, meta);
        if (!hasValue(found))
        {
            if ((unsigned int)(meta - 0xa) > 1)
            {
                const char* rightType = hkbInternal_hksi_lua_typename(L, (unsigned int)right->mWord0 & 0xf);
                const char* leftType = hkbInternal_hksi_lua_typename(L, (unsigned int)left->mWord0 & 0xf);
                hkbInternal_hksi_luaL_error(L, str_operator_s_is_not_supported_for_s_s_s, op, leftType, op, rightType);
            }
            else
            {
                const char* leftType = hkbInternal_hksi_lua_typename(L, (unsigned int)left->mWord0 & 0xf);
                hkbInternal_hksi_luaL_error(L, str_operator_s_is_not_supported_for_s_s, op, op, leftType);
            }
        }
    }

    HksObject* stackBase = L->mStack;

    HksObject* dst = stackBase;
    HksObject leftObj = *left;
    HksObject rightObj = *right;
    dst[0] = found;
    dst[1] = leftObj;
    dst[2] = rightObj;
    unsigned int count = 2;
    L->mStack = stackBase + 3;
    hkbInternal_hks_vm_call_internal(L, (void*)(unsigned __int64)count, count - 1, pc);
}
}   // namespace ns_hkbInternal_hks_callBinaryHandler

// @f4 0x141a2fef0  Havok/script/vm/virtualmachine/Metatable.cpp:131
namespace ns_hkbInternal_hks_getrelhandler {
namespace hkbInternal
{
	struct lua_State;

	struct HksObject
	{
		uint32_t t;      // 00
		uint32_t pad04;  // 04
		uint64_t v;      // 08
	};

	inline int hks_obj_type(HksObject o) { return o.t & 0xF; }

	const char* hksi_lua_typename(lua_State* s, int t);
	int hksi_luaL_error(lua_State* s, const char* fmt, ...);

	namespace hks
	{
		enum Metamethod {};

		HksObject getcomphandler(lua_State* s, const HksObject* bv, const HksObject* cv, Metamethod event);
		HksObject getrelhandler(lua_State* s, const HksObject* bv, const HksObject* cv, Metamethod event, const char* op);

		// src: PC_PDB_2019 0x141a2fef0
		HksObject getrelhandler(lua_State* s, const HksObject* bv, const HksObject* cv, Metamethod event, const char* op)
		{
			HksObject tm;
			tm = getcomphandler(s, bv, cv, event);
			if (hks_obj_type(tm) == 0)
				hksi_luaL_error(s, "operator %s is not supported for %s %s %s", op, hksi_lua_typename(s, bv->t & 0xF), op, hksi_lua_typename(s, cv->t & 0xF));
			return tm;
		}
	}
}
}   // namespace ns_hkbInternal_hks_getrelhandler

// @f4 0x141a2ffa0  Havok/script/vm/virtualmachine/Metatable.cpp:143
namespace ns_hkbInternal_hks_getcomphandler {
namespace hkbInternal
{
	struct HksValue
	{
		union
		{
			int i;
			double n;
			void* ptr;
			unsigned int native;
		};
	};

	struct HksObject
	{
		unsigned int t;
		unsigned int pad;
		HksValue v;
	};

	struct lua_State;

	namespace hks
	{
		enum Metamethod
		{
			METAMETHOD_INVALID = 0
		};
	}

	// src: reasoned
	static bool hasType(HksObject obj)
	{
		return (obj.t & 0xF) != 0;
	}
}

extern hkbInternal::HksObject hkbInternal_hks_NilValue;

extern "C" hkbInternal::HksObject hkbInternal_hks_getBinaryHandler(hkbInternal::lua_State* s, hkbInternal::HksObject const* obj,
												hkbInternal::hks::Metamethod event);

namespace hkbInternal
{
	namespace hks
	{
		// src: PC_PDB_2019 0x141a2ffa0
		HksObject getcomphandler(lua_State* s, HksObject const* op1, HksObject const* op2, Metamethod event)
		{
			HksObject result;
			if (((op1->t ^ op2->t) & 0xF) != 0)
			{
				result = hkbInternal_hks_NilValue;
				return result;
			}

			HksObject handler1 = hkbInternal_hks_getBinaryHandler(s, op1, event);
			if (hasType(handler1))
			{
				HksObject handler2 = hkbInternal_hks_getBinaryHandler(s, op2, event);
				if (hasType(handler2) && ((handler1.t ^ handler2.t) & 0xF) == 0
					&& handler1.v.native == handler2.v.native)
				{
					result = handler1;
					return result;
				}
			}
			result = hkbInternal_hks_NilValue;
			return result;
		}
	}
}
}   // namespace ns_hkbInternal_hks_getcomphandler

// @f4 0x141a30090  Havok/script/vm/virtualmachine/Metatable.cpp:211
namespace ns_hkbInternal_hks_gettable_event_outofline_table {
namespace hkbInternal {

struct lua_State;
struct hksInstruction;
struct HksObject;

namespace hks {
struct HashTable;
struct Metatable;
struct ChunkHeader;
}

union HksValue
{
    hks::HashTable* table;
    void* ptr;
};

struct HksObject
{
    unsigned int t;
    HksValue v;
};

namespace hks {

enum Metamethod
{
    M_MODE = 0x0,
    M_INDEX = 0x1,
};

struct ChunkHeader
{
    unsigned __int64 m_flags;
    ChunkHeader* m_next;
};

// src: PDB 1.10.155
struct HashTable : ChunkHeader
{
    Metatable* m_meta;
    unsigned int m_version;
    unsigned int m_mask;
    void* m_hashPart;
    HksObject* m_arrayPart;
    unsigned int m_arraySize;
    void* m_freeNode;
    void* m_lastNode;
};

inline HashTable* GetHashTable(HksObject object)
{
    return object.v.table;
}

inline unsigned int TypeOf(HksObject object)
{
    return object.t & 0xF;
}

HksObject HKS_METATABLE_GET(const lua_State* s, Metatable* meta, Metamethod m);
HksObject gettable_event_outofline_tail(lua_State* s, HksObject table, const HksObject* key,
                                        const hksInstruction* PC, HksObject metamethod,
                                        unsigned int counter);

extern HksObject hkbInternal_hks_NilValue;

// src: PC_PDB_2019 0x141a30090
HksObject gettable_event_outofline_table(lua_State* s, HksObject table, const HksObject* key,
                                         const hksInstruction* PC, unsigned int counter)
{
    Metatable* meta = GetHashTable(table)->m_meta;
    if (meta == nullptr)
        return hkbInternal_hks_NilValue;

    HksObject metamethod = HKS_METATABLE_GET(s, meta, M_INDEX);
    if (TypeOf(metamethod) == 0)
        return hkbInternal_hks_NilValue;

    return gettable_event_outofline_tail(s, table, key, PC, metamethod, counter);
}

}  // namespace hks
}  // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_gettable_event_outofline_table

// @f4 0x141a30190  Havok/script/vm/virtualmachine/Metatable.cpp:236
namespace ns_hkbInternal_hks_gettable_event_outofline_struct {
struct lua_State;
struct hksInstruction;

struct StructObj
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* metatable;
};

struct HksObject
{
    uint32_t t;
    uint32_t pad;
    StructObj* v;
};

extern HksObject hkbInternal_hks_NilValue;

HksObject hkbInternal_hks_HKS_METATABLE_GET_hkbScriptInternal(const lua_State* s, void* mt, int mm);
HksObject hkbInternal_hks_gettable_event_outofline_tail(lua_State* s, HksObject table, const HksObject* key, const hksInstruction* PC, HksObject tm, unsigned int counter);

static inline StructObj* as_struct(HksObject obj)
{
    return obj.v;
}

static inline bool is_nil(HksObject obj)
{
    return (obj.t & 0xf) == 0;
}

HksObject hkbInternal_hks_gettable_event_outofline_struct(lua_State* s, HksObject table, const HksObject* key, const hksInstruction* PC, unsigned int counter)
{
    void* mt = as_struct(table)->metatable;
    if (!mt)
    {
        return hkbInternal_hks_NilValue;
    }

    HksObject tm = hkbInternal_hks_HKS_METATABLE_GET_hkbScriptInternal(s, mt, hkbInternal::hks::M_INDEX);
    if (is_nil(tm))
    {
        return hkbInternal_hks_NilValue;
    }

    return hkbInternal_hks_gettable_event_outofline_tail(s, table, key, PC, tm, counter);
}
}   // namespace ns_hkbInternal_hks_gettable_event_outofline_struct

// @f4 0x141a30290  Havok/script/vm/virtualmachine/Metatable.cpp:258
namespace ns_hkbInternal_hks_gettable_event_outofline_other {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        struct Metatable;
        struct InternString;

        enum ObjectType
        {
            TNIL = 0,
            TTABLE = 5,
            TUSERDATA = 7,
            TSTRUCT = 12
        };

        enum BuiltinString
        {
            FIRST_TYPE_NAME = 27
        };

        enum Metamethod
        {
            HKS_METAMETHOD_INDEX = 1
        };
    }

    union HksValue
    {
        float number;
        bool boolean;
        void* ptr;
        hks::InternString* str;
        struct HksTable* table;
        struct HksUserData* userdata;
        struct HksStructInst* structInst;
    };

    struct HksObject
    {
        unsigned int t;
        HksValue v;
    };

    struct hksInstruction
    {
        unsigned int code;
    };

    namespace hks
    {
        struct ChunkHeader
        {
            uint64_t m_header;
            uint64_t m_next;
        };

        class HashTable
        {
        public:
            HksObject getByString(HksObject key) const;
        };

        struct HksGlobal
        {
            uint8_t m_memoryAndGcState[0x1d0];
            HashTable* m_registry;
            uint8_t m_callbacks[0x30];
            HksObject m_builtinStrings[40];
        };

        HksObject HKS_METATABLE_GET(const lua_State* s, Metatable* mt, Metamethod method);
        HksObject gettable_event_outofline_tail(lua_State* s, HksObject table, const HksObject* key,
                                                const hksInstruction* PC, HksObject handler, unsigned int counter);
    }

    struct HksTable : public hks::ChunkHeader
    {
        hks::Metatable* m_meta;
    };

    struct HksUserData : public hks::ChunkHeader
    {
        uint64_t m_size;
        hks::Metatable* m_meta;
    };

    struct HksStructInst : public hks::ChunkHeader
    {
        uint64_t m_proto;
        uint64_t m_size;
        hks::Metatable* m_meta;
    };

    struct lua_State : public hks::ChunkHeader
    {
        hks::HksGlobal* m_global;
    };

    namespace hks
    {
        inline int hks_obj_type(HksObject obj) { return obj.t & 0xf; }
        inline HksTable* hks_obj_table(HksObject obj) { return obj.v.table; }
        inline HksUserData* hks_obj_userdata(HksObject obj) { return obj.v.userdata; }
        inline HksStructInst* hks_obj_struct(HksObject obj) { return obj.v.structInst; }
        inline bool hks_obj_isnil(HksObject obj) { return (obj.t & 0xf) == TNIL; }

        HksObject gettable_event_outofline_other(lua_State* s, HksObject table, const HksObject* key,
                                                 const hksInstruction* PC, unsigned int counter);
    }
}

// hks::metamethodIndexError: raises the 'attempt to index' error for a value of the given type.
void hkbInternal_hks_metamethodIndexError(hkbInternal::lua_State* s, int type);

namespace hkbInternal
{
namespace hks
{
inline Metatable* registryMetatable(const HksObject& entry)
{
    unsigned int entryType = entry.t & 0xf;
    Metatable* mt = (Metatable*)entry.v.ptr;
    if (entryType == TNIL)
        mt = 0;
    else if (entryType == TSTRUCT)
        mt = (Metatable*)((uintptr_t)mt | 1);
    return mt;
}

// src: PC_PDB_2019 0x141a30290
HksObject gettable_event_outofline_other(lua_State* s, HksObject table, const HksObject* key,
                                         const hksInstruction* PC, unsigned int counter)
{
    Metatable* mt;
    int type = hks_obj_type(table);
    switch (type)
    {
    case TTABLE:
        mt = hks_obj_table(table)->m_meta;
        break;
    case TUSERDATA:
        mt = hks_obj_userdata(table)->m_meta;
        break;
    case TSTRUCT:
        mt = hks_obj_struct(table)->m_meta;
        break;
    default:
        {
            HksGlobal* global = s->m_global;
            HksObject* builtinStrings = global->m_builtinStrings;
            HksObject entry;
            entry = global->m_registry->getByString(builtinStrings[FIRST_TYPE_NAME + type]);
            mt = registryMetatable(entry);
        }
        break;
    }
    if (!mt)
        hkbInternal_hks_metamethodIndexError(s, hks_obj_type(table));

    HksObject handler = HKS_METATABLE_GET(s, mt, HKS_METAMETHOD_INDEX);
    if (hks_obj_isnil(handler))
        hkbInternal_hks_metamethodIndexError(s, hks_obj_type(table));

    return gettable_event_outofline_tail(s, table, key, PC, handler, counter);
}
}
}
}   // namespace ns_hkbInternal_hks_gettable_event_outofline_other

// @f4 0x141a30430  Havok/script/vm/virtualmachine/Metatable.cpp:276
namespace ns_hkbInternal_hks_gettable_event_outofline_tail {

namespace hkbInternal {
struct lua_State;
struct hksInstruction { unsigned int code; };
int hksi_luaL_error(lua_State* state, const char* message, ...);

namespace hks {
class HashTable;
class StructInst;
}

enum HksObjectType {
    TNIL = 0,
    TTABLE = 5,
    TIFUNCTION = 9,
    TCFUNCTION = 10,
    TSTRUCT = 12
};

struct HksObject {
    unsigned int t;
    union {
        hks::HashTable* table;
        hks::StructInst* instance;
    } v;
};

static inline HksObjectType getType(HksObject value) { return static_cast<HksObjectType>(value.t & 15); }
static inline hks::HashTable* getTable(HksObject value) { return value.v.table; }
static inline hks::StructInst* getStruct(HksObject value) { return value.v.instance; }

namespace hks {
class HashTable {
public:
    HksObject getValue(const HksObject* key) const;
};

class StructInst {
public:
    HksObject getValue(const HksObject* key) const;
};

class CallStack {
public:
    struct ActivationRecord;
    ActivationRecord* records;
    ActivationRecord* end;
    ActivationRecord* current;
    const hksInstruction* savedPC;
    const hksInstruction* returnPC;
    int callLevel;

    void growApiStack(lua_State* state, int count);
};

struct ApiStack {
    HksObject* top;
    HksObject* base;
    HksObject* allocTop;
    HksObject* stack;
};

struct HksGlobal;
struct ChunkHeader {
    ChunkHeader* next;
    unsigned int flags;
};
}

struct lua_State : hks::ChunkHeader {
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

static_assert(sizeof(HksObject) == 16, "HksObject layout");
static_assert(offsetof(lua_State, m_apistack) == 72, "API stack offset");

namespace hks {
void vm_call_internal(lua_State* state, void* nargs, int nresults, const hksInstruction* pc);
HksObject gettable_event_outofline_table(lua_State*, HksObject, const HksObject*, const hksInstruction*, unsigned int);
HksObject gettable_event_outofline_struct(lua_State*, HksObject, const HksObject*, const hksInstruction*, unsigned int);
HksObject gettable_event_outofline_other(lua_State*, HksObject, const HksObject*, const hksInstruction*, unsigned int);

static inline bool readTable(HksObject& out, const HksObject& object, const HksObject* key)
{
    HksObject result = getTable(object)->getValue(key);
    if (getType(result) == TNIL) {
        return false;
    }
    out = result;
    return true;
}

static inline bool readStruct(HksObject& out, const HksObject& object, const HksObject* key)
{
    HksObject result = getStruct(object)->getValue(key);
    if (getType(result) == TNIL) {
        return false;
    }
    out = result;
    return true;
}

// Q14: Keep the three fallback calls in separate arms of one expression.
static inline void resolveIndex(HksObject& out, lua_State* state, HksObject object, const HksObject* key,
                                const hksInstruction* pc, unsigned int depth)
{
    getType(object) == TTABLE
        ? (readTable(out, object, key)
            ? (void)0
            : (void)(out = gettable_event_outofline_table(state, object, key, pc, depth)))
        : getType(object) == TSTRUCT
            ? (readStruct(out, object, key)
                ? (void)0
                : (void)(out = gettable_event_outofline_struct(state, object, key, pc, depth)))
            : (void)(out = gettable_event_outofline_other(state, object, key, pc, depth));
}

// src: PC_PDB_2019 0x141a30430
HksObject gettable_event_outofline_tail(lua_State* s, HksObject table, const HksObject* key,
                                        const hksInstruction* PC, HksObject h, unsigned int counter)
{
    if (getType(h) != TCFUNCTION && getType(h) != TIFUNCTION) {
        if (counter == 0)
            hksi_luaL_error(s, "loop in gettable");
        HksObject value;
        resolveIndex(value, s, h, key, PC, counter - 1);
        return value;
    }

    // Growing the API stack may invalidate the key pointer.
    const HksObject keyCopy = *key;
    if (s->m_apistack.top + 3 > s->m_apistack.allocTop)
        s->m_callStack.growApiStack(s, 3);
    HksObject* top = s->m_apistack.top;
    const HksObject methodCopy = h;

    // Q14: Copy the unaligned receiver as a whole before storing the function and key.
    __m128 receiver;
    memcpy(&receiver, &table, sizeof(receiver));
    memcpy(&top[1], &receiver, sizeof(receiver));
    top[0] = methodCopy;
    top[2] = keyCopy;
    s->m_apistack.top = top + 3;

    // The call takes two arguments, the receiver and the key, and produces one value.
    vm_call_internal(s, reinterpret_cast<void*>(2), 1, PC);
    HksObject result = s->m_apistack.top[-1];
    --s->m_apistack.top;
    return result;
}
} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_gettable_event_outofline_tail

// @f4 0x141a30680  Havok/script/vm/virtualmachine/Metatable.cpp:302
namespace ns_hkbInternal_hks_gettable_event_string_outofline_table {
struct lua_State;
struct hksInstruction;

struct Table
{
    uint64_t unk00;
    uint64_t unk08;
    void* metatable;
};

struct HksObject
{
    uint32_t t;
    uint32_t pad;
    Table* v;
};

extern HksObject hkbInternal_hks_NilValue;

HksObject hkbInternal_hks_HKS_METATABLE_GET_hkbScriptInternal(const lua_State* s, void* mt, int mm);
HksObject hkbInternal_hks_gettable_event_string_outofline_tail(lua_State* s, HksObject table, HksObject key, const hksInstruction* PC, HksObject tm, unsigned int counter);

static inline Table* as_table(HksObject obj)
{
    return obj.v;
}

static inline bool is_nil(HksObject obj)
{
    return (obj.t & 0xf) == 0;
}

HksObject hkbInternal_hks_gettable_event_string_outofline_table(lua_State* s, HksObject table, HksObject key, const hksInstruction* PC, unsigned int counter)
{
    void* mt = as_table(table)->metatable;
    if (!mt)
    {
        return hkbInternal_hks_NilValue;
    }

    HksObject tm = hkbInternal_hks_HKS_METATABLE_GET_hkbScriptInternal(s, mt, hkbInternal::hks::M_INDEX);
    if (is_nil(tm))
    {
        return hkbInternal_hks_NilValue;
    }

    return hkbInternal_hks_gettable_event_string_outofline_tail(s, table, key, PC, tm, counter);
}
}   // namespace ns_hkbInternal_hks_gettable_event_string_outofline_table

// @f4 0x141a30790  Havok/script/vm/virtualmachine/Metatable.cpp:327
namespace ns_hkbInternal_hks_gettable_event_string_outofline_struct {
// src: PC_PDB_2019 0x141a30790
// hkbInternal::hks::gettable_event_string_outofline_struct (Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp): a
// field read on a struct instance that missed; looks up the struct's __index metamethod and hands over to the
// out-of-line tail, or yields nil when there is none.

namespace hkbInternal {

struct lua_State;
struct hksInstruction;

namespace hks {
    struct Metatable;

    // src: PC_PDB_2019 (hks::StructInst, reduced: its metatable)
    struct StructInst
    {
        char unk00[0x20];
        Metatable* m_meta;   // 20
    };

    // src: reasoned (Lua's metamethod order: index first after the none entry)
    enum Metamethod
    {
        HKS_METAMETHOD_INDEX = 1
    };
}

// src: PC_PDB_2019 (HksValue, reduced)
union HksValue
{
    void* ptr;
    hks::StructInst* str;
};

// src: PC_PDB_2019 (HksObject: type tag and value)
struct HksObject
{
    unsigned int t;   // 00
    HksValue v;       // 08
};

namespace hks {
    HksObject HKS_METATABLE_GET(const lua_State* s, Metatable* mt, Metamethod mm);
    HksObject gettable_event_string_outofline_tail(lua_State* s, HksObject table, HksObject key, const hksInstruction* PC, HksObject tm, unsigned int counter);
    HksObject gettable_event_string_outofline_struct(lua_State* s, HksObject table, HksObject key, const hksInstruction* PC, unsigned int counter);
}

extern HksObject hkbInternal_hks_NilValue;   // the nil object

// The base type of an object (the low four bits of its tag).
inline unsigned int hksobj_type(HksObject o) { return o.t & 0xf; }
inline hks::StructInst* hksobj_struct(HksObject o) { return o.v.str; }

HksObject hks::gettable_event_string_outofline_struct(lua_State* s, HksObject table, HksObject key, const hksInstruction* PC, unsigned int counter)
{
    Metatable* mt = hksobj_struct(table)->m_meta;
    if (!mt)
        return hkbInternal_hks_NilValue;
    HksObject tm = HKS_METATABLE_GET(s, mt, HKS_METAMETHOD_INDEX);
    if (hksobj_type(tm) == 0)
        return hkbInternal_hks_NilValue;
    return gettable_event_string_outofline_tail(s, table, key, PC, tm, counter);
}

}  // hkbInternal
}   // namespace ns_hkbInternal_hks_gettable_event_string_outofline_struct

// @f4 0x141a308a0  Havok/script/vm/virtualmachine/Metatable.cpp:349
namespace ns_hkbInternal_hks_gettable_event_string_outofline_other {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        struct Metatable;
        struct InternString;

        enum ObjectType
        {
            TNIL = 0,
            TTABLE = 5,
            TUSERDATA = 7,
            TSTRUCT = 12
        };

        enum BuiltinString
        {
            FIRST_TYPE_NAME = 27
        };

        enum Metamethod
        {
            HKS_METAMETHOD_INDEX = 1
        };
    }

    union HksValue
    {
        float number;
        bool boolean;
        void* ptr;
        hks::InternString* str;
        struct HksTable* table;
        struct HksUserData* userdata;
        struct HksStructInst* structInst;
    };

    struct HksObject
    {
        unsigned int t;
        HksValue v;
    };

    struct hksInstruction
    {
        unsigned int code;
    };

    namespace hks
    {
        struct ChunkHeader
        {
            uint64_t m_header;
            uint64_t m_next;
        };

        class HashTable
        {
        public:
            HksObject getByString(HksObject key) const;
        };

        struct HksGlobal
        {
            uint8_t m_memoryAndGcState[0x1d0];
            HashTable* m_registry;
            uint8_t m_callbacks[0x30];
            HksObject m_builtinStrings[40];
        };

        HksObject HKS_METATABLE_GET(const lua_State* s, Metatable* mt, Metamethod method);
        HksObject gettable_event_string_outofline_tail(lua_State* s, HksObject table, HksObject key,
                                                       const hksInstruction* PC, HksObject handler, unsigned int counter);
    }

    struct HksTable : public hks::ChunkHeader
    {
        hks::Metatable* m_meta;
    };

    struct HksUserData : public hks::ChunkHeader
    {
        uint64_t m_size;
        hks::Metatable* m_meta;
    };

    struct HksStructInst : public hks::ChunkHeader
    {
        uint64_t m_proto;
        uint64_t m_size;
        hks::Metatable* m_meta;
    };

    struct lua_State : public hks::ChunkHeader
    {
        hks::HksGlobal* m_global;
    };

    namespace hks
    {
        inline int hks_obj_type(HksObject obj) { return obj.t & 0xf; }
        inline HksTable* hks_obj_table(HksObject obj) { return obj.v.table; }
        inline HksUserData* hks_obj_userdata(HksObject obj) { return obj.v.userdata; }
        inline HksStructInst* hks_obj_struct(HksObject obj) { return obj.v.structInst; }
        inline bool hks_obj_isnil(HksObject obj) { return (obj.t & 0xf) == TNIL; }

        HksObject gettable_event_string_outofline_other(lua_State* s, HksObject table, HksObject key,
                                                        const hksInstruction* PC, unsigned int counter);
    }
}

// hks::metamethodIndexError: raises the 'attempt to index' error for a value of the given type.
void hkbInternal_hks_metamethodIndexError(hkbInternal::lua_State* s, int type);

namespace hkbInternal
{
namespace hks
{
inline Metatable* registryMetatable(const HksObject& entry)
{
    unsigned int entryType = entry.t & 0xf;
    Metatable* mt = (Metatable*)entry.v.ptr;
    if (entryType == TNIL)
        mt = 0;
    else if (entryType == TSTRUCT)
        mt = (Metatable*)((uintptr_t)mt | 1);
    return mt;
}

// src: PC_PDB_2019 0x141a308a0 (the string-key form of gettable_event_outofline_other 0x141a30290)
HksObject gettable_event_string_outofline_other(lua_State* s, HksObject table, HksObject key,
                                                const hksInstruction* PC, unsigned int counter)
{
    Metatable* mt;
    int type = hks_obj_type(table);
    switch (type)
    {
    case TTABLE:
        mt = hks_obj_table(table)->m_meta;
        break;
    case TUSERDATA:
        mt = hks_obj_userdata(table)->m_meta;
        break;
    case TSTRUCT:
        mt = hks_obj_struct(table)->m_meta;
        break;
    default:
        {
            HksGlobal* global = s->m_global;
            HksObject* builtinStrings = global->m_builtinStrings;
            HksObject entry;
            entry = global->m_registry->getByString(builtinStrings[FIRST_TYPE_NAME + type]);
            mt = registryMetatable(entry);
        }
        break;
    }
    if (!mt)
        hkbInternal_hks_metamethodIndexError(s, hks_obj_type(table));

    HksObject handler = HKS_METATABLE_GET(s, mt, HKS_METAMETHOD_INDEX);
    if (hks_obj_isnil(handler))
        hkbInternal_hks_metamethodIndexError(s, hks_obj_type(table));

    return gettable_event_string_outofline_tail(s, table, key, PC, handler, counter);
}
}
}
}   // namespace ns_hkbInternal_hks_gettable_event_string_outofline_other

// @f4 0x141a30a50  Havok/script/vm/virtualmachine/Metatable.cpp:369
namespace ns_hkbInternal_hks_gettable_event_string_outofline_tail {
namespace hkbInternal {
struct lua_State;
struct hksInstruction;
namespace hks {
class HashTable;
class StructInst;
} // namespace hks
union HksValue {
  hks::HashTable *table;
  hks::StructInst *tstruct;
};
struct HksObject {
  unsigned t;
  HksValue v;
};
namespace hks {
class HashTable {
public:
  HksObject getByString(HksObject) const;
};
class StructInst {
public:
  HksObject getByString(HksObject) const;
};
struct CallStack {
  void *m_records, *m_lastrecord, *m_current;
  const hksInstruction *m_current_lua_pc, *m_hook_return_addr;
  int m_hook_level;
  void growApiStack(lua_State *, int);
};
struct ApiStack {
  HksObject *top, *base, *alloc_top, *bottom;
};
void vm_call_internal(lua_State *, void *, int, const hksInstruction *);
HksObject gettable_event_string_outofline_table(lua_State *, HksObject, HksObject,
                                                const hksInstruction *, unsigned);
HksObject gettable_event_string_outofline_struct(lua_State *, HksObject, HksObject,
                                                 const hksInstruction *, unsigned);
HksObject gettable_event_string_outofline_other(lua_State *, HksObject, HksObject,
                                                const hksInstruction *, unsigned);
} // namespace hks
struct lua_State {
  char objectAndGlobal[24];
  hks::CallStack m_callStack;
  hks::ApiStack m_apistack;
};
int hksi_luaL_error(lua_State *, const char *, ...);
namespace hks {
enum ObjectType { Table = 5, LuaFunction = 9, CFunction = 10, Structure = 12 };

inline HashTable *asTable(HksObject o) { return o.v.table; }
inline StructInst *asStruct(HksObject o) { return o.v.tstruct; }
inline unsigned typeOf(HksObject o) { return o.t & 15; }
__forceinline HksObject gettable_event_string(lua_State *s, HksObject table, HksObject key,
                                              const hksInstruction *PC, unsigned counter) {
  if (typeOf(table) == Table) {
    HksObject result = asTable(table)->getByString(key);
    if (result.t & 15)
      return result;
    return gettable_event_string_outofline_table(s, table, key, PC, counter);
  }
  if (typeOf(table) == Structure) {
    HksObject result = asStruct(table)->getByString(key);
    if (result.t & 15)
      return result;
    return gettable_event_string_outofline_struct(s, table, key, PC, counter);
  }
  return gettable_event_string_outofline_other(s, table, key, PC, counter);
}

static __forceinline void pushArgs(lua_State *s, const HksObject &h, HksObject table, HksObject key) {
  HksObject *top = s->m_apistack.top;
  HksObject method = h;
  top[0] = method;
  top[1] = table;
  top[2] = key;
  s->m_apistack.top = top + 3;
}

// src: PC_PDB_2019 0x141a30a50
HksObject gettable_event_string_outofline_tail(lua_State *s, HksObject table, HksObject key,
                                               const hksInstruction *PC, HksObject h, unsigned counter) {
  if (typeOf(h) == CFunction || typeOf(h) == LuaFunction) {
    if (s->m_apistack.top + 3 > s->m_apistack.alloc_top)
      s->m_callStack.growApiStack(s, 3);
    pushArgs(s, h, table, key);
    vm_call_internal(s, reinterpret_cast<void *>(2), 1, PC);
    HksObject result = s->m_apistack.top[-1];
    --s->m_apistack.top;
    return result;
  }
  if (!counter)
    hksi_luaL_error(s, "loop in gettable");
  return gettable_event_string(s, h, key, PC, counter - 1);
}
} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_gettable_event_string_outofline_tail

// @f4 0x141a30cc0  Havok/script/vm/virtualmachine/Metatable.cpp:392
namespace ns_hkbInternal_hks_gettable_event_number_outofline_table {
struct lua_State;
struct hksInstruction;

struct Table
{
    uint64_t unk00;
    uint64_t unk08;
    void* metatable;
};

struct HksObject
{
    uint32_t t;
    uint32_t pad;
    Table* v;
};

extern HksObject hkbInternal_hks_NilValue;

HksObject hkbInternal_hks_HKS_METATABLE_GET_hkbScriptInternal(const lua_State* s, void* mt, int mm);
HksObject hkbInternal_hks_gettable_event_number_outofline_tail(lua_State* s, HksObject table, float key, const hksInstruction* PC, HksObject tm, unsigned int counter);

static inline Table* as_table(HksObject obj)
{
    return obj.v;
}

static inline bool is_nil(HksObject obj)
{
    return (obj.t & 0xf) == 0;
}

HksObject hkbInternal_hks_gettable_event_number_outofline_table(lua_State* s, HksObject table, float key, const hksInstruction* PC, unsigned int counter)
{
    void* mt = as_table(table)->metatable;
    if (!mt)
    {
        return hkbInternal_hks_NilValue;
    }

    HksObject tm = hkbInternal_hks_HKS_METATABLE_GET_hkbScriptInternal(s, mt, hkbInternal::hks::M_INDEX);
    if (is_nil(tm))
    {
        return hkbInternal_hks_NilValue;
    }

    return hkbInternal_hks_gettable_event_number_outofline_tail(s, table, key, PC, tm, counter);
}
}   // namespace ns_hkbInternal_hks_gettable_event_number_outofline_table

// @f4 0x141a30dc0  Havok/script/vm/virtualmachine/Metatable.cpp:416
namespace ns_hkbInternal_hks_gettable_event_number_outofline_struct {
namespace hkbInternal {

union HksValue
{
    void* p;
    float n;
    uint64_t raw;
};

struct HksObject
{
    uint32_t t;
    HksValue v;                 // 0x08
};

extern HksObject hkbInternal_hks_NilValue;   // the nil object

struct lua_State;
struct hksInstruction
{
    unsigned int code;
};

namespace hks {

struct Metatable;
enum Metamethod { MM_INDEX = 1 };

struct ChunkHeader
{
    char header[0x10];
};

struct StructObject : ChunkHeader
{
    char pad10[0x10];
    Metatable* m_meta;          // 0x20
};

inline bool isNil(HksObject o) { return (o.t & 0xf) == 0; }

inline Metatable* getMeta(HksObject o) { return ((StructObject*)o.v.p)->m_meta; }

HksObject HKS_METATABLE_GET(const lua_State* s, Metatable* mt, Metamethod mm);
HksObject gettable_event_number_outofline_tail(lua_State* s, HksObject table, float key,
                                               const hksInstruction* PC, HksObject mm, unsigned int counter);

// src: PC_PDB_2019 0x141a30dc0
HksObject gettable_event_number_outofline_struct(lua_State* s, HksObject table, float key,
                                                 const hksInstruction* PC, unsigned int counter)
{
    Metatable* mt = getMeta(table);
    if (!mt)
        return hkbInternal_hks_NilValue;
    HksObject mm = HKS_METATABLE_GET(s, mt, MM_INDEX);
    if (isNil(mm))
        return hkbInternal_hks_NilValue;
    return gettable_event_number_outofline_tail(s, table, key, PC, mm, counter);
}

}}
}   // namespace ns_hkbInternal_hks_gettable_event_number_outofline_struct

// @f4 0x141a30ec0  Havok/script/vm/virtualmachine/Metatable.cpp:438
namespace ns_hkbInternal_hks_gettable_event_number_outofline_other {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        struct Metatable;
        struct InternString;

        enum ObjectType
        {
            TNIL = 0,
            TTABLE = 5,
            TUSERDATA = 7,
            TSTRUCT = 12
        };

        enum BuiltinString
        {
            FIRST_TYPE_NAME = 27
        };

        enum Metamethod
        {
            HKS_METAMETHOD_INDEX = 1
        };
    }

    union HksValue
    {
        float number;
        bool boolean;
        void* ptr;
        hks::InternString* str;
        struct HksTable* table;
        struct HksUserData* userdata;
        struct HksStructInst* structInst;
    };

    struct HksObject
    {
        unsigned int t;
        HksValue v;
    };

    struct hksInstruction
    {
        unsigned int code;
    };

    namespace hks
    {
        struct ChunkHeader
        {
            uint64_t m_header;
            uint64_t m_next;
        };

        class HashTable
        {
        public:
            HksObject getByString(HksObject key) const;
        };

        struct HksGlobal
        {
            uint8_t m_memoryAndGcState[0x1d0];
            HashTable* m_registry;
            uint8_t m_callbacks[0x30];
            HksObject m_builtinStrings[40];
        };

        HksObject HKS_METATABLE_GET(const lua_State* s, Metatable* mt, Metamethod method);
        HksObject gettable_event_number_outofline_tail(lua_State* s, HksObject table, float key,
                                                       const hksInstruction* PC, HksObject handler, unsigned int counter);
    }

    struct HksTable : public hks::ChunkHeader
    {
        hks::Metatable* m_meta;
    };

    struct HksUserData : public hks::ChunkHeader
    {
        uint64_t m_size;
        hks::Metatable* m_meta;
    };

    struct HksStructInst : public hks::ChunkHeader
    {
        uint64_t m_proto;
        uint64_t m_size;
        hks::Metatable* m_meta;
    };

    struct lua_State : public hks::ChunkHeader
    {
        hks::HksGlobal* m_global;
    };

    namespace hks
    {
        inline int hks_obj_type(HksObject obj) { return obj.t & 0xf; }
        inline HksTable* hks_obj_table(HksObject obj) { return obj.v.table; }
        inline HksUserData* hks_obj_userdata(HksObject obj) { return obj.v.userdata; }
        inline HksStructInst* hks_obj_struct(HksObject obj) { return obj.v.structInst; }
        inline bool hks_obj_isnil(HksObject obj) { return (obj.t & 0xf) == TNIL; }

        HksObject gettable_event_number_outofline_other(lua_State* s, HksObject table, float key,
                                                        const hksInstruction* PC, unsigned int counter);
    }
}

// hks::metamethodIndexError: raises the 'attempt to index' error for a value of the given type.
void hkbInternal_hks_metamethodIndexError(hkbInternal::lua_State* s, int type);

namespace hkbInternal
{
namespace hks
{
inline Metatable* registryMetatable(const HksObject& entry)
{
    unsigned int entryType = entry.t & 0xf;
    Metatable* mt = (Metatable*)entry.v.ptr;
    if (entryType == TNIL)
        mt = 0;
    else if (entryType == TSTRUCT)
        mt = (Metatable*)((uintptr_t)mt | 1);
    return mt;
}

// src: PC_PDB_2019 0x141a30ec0 (the number-key form of gettable_event_outofline_other 0x141a30290)
HksObject gettable_event_number_outofline_other(lua_State* s, HksObject table, float key,
                                                const hksInstruction* PC, unsigned int counter)
{
    Metatable* mt;
    int type = hks_obj_type(table);
    switch (type)
    {
    case TTABLE:
        mt = hks_obj_table(table)->m_meta;
        break;
    case TUSERDATA:
        mt = hks_obj_userdata(table)->m_meta;
        break;
    case TSTRUCT:
        mt = hks_obj_struct(table)->m_meta;
        break;
    default:
        {
            HksGlobal* global = s->m_global;
            HksObject* builtinStrings = global->m_builtinStrings;
            HksObject entry;
            entry = global->m_registry->getByString(builtinStrings[FIRST_TYPE_NAME + type]);
            mt = registryMetatable(entry);
        }
        break;
    }
    if (!mt)
        hkbInternal_hks_metamethodIndexError(s, hks_obj_type(table));

    HksObject handler = HKS_METATABLE_GET(s, mt, HKS_METAMETHOD_INDEX);
    if (hks_obj_isnil(handler))
        hkbInternal_hks_metamethodIndexError(s, hks_obj_type(table));

    return gettable_event_number_outofline_tail(s, table, key, PC, handler, counter);
}
}
}
}   // namespace ns_hkbInternal_hks_gettable_event_number_outofline_other

// @f4 0x141a31060  Havok/script/vm/virtualmachine/Metatable.cpp:456
namespace ns_hkbInternal_hks_gettable_event_number_outofline_tail {
namespace hkbInternal {

enum HksObjectType {
    HKS_TNIL = 0,
    HKS_TNUMBER = 3,
    HKS_TTABLE = 5,
    HKS_TIFUNCTION = 9,
    HKS_TCFUNCTION = 10,
    HKS_TSTRUCT = 12
};

struct hksInstruction {
    unsigned int code;
};

struct lua_State;

namespace hks {
struct HashTable;
struct StructInst;
}

union HksValue {
    float number;
    void* ptr;
    hks::HashTable* table;
    hks::StructInst* structInst;
    unsigned __int64 raw;
};

struct HksObject {
    HksObject() {}
    unsigned int t;
    HksValue v;
};

int hksi_luaL_error(lua_State* s, const char* fmt, ...);

namespace hks {

struct HashTable {
    HksObject getByNumber(float key) const;
};

struct StructInst {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    HashTable* m_proxy;
};

struct CallStack {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;

    void growApiStack(lua_State* s, int needed);
};

struct ApiStack {
    HksObject* top;
    HksObject* base;
    HksObject* alloc_top;
    HksObject* bottom;
};

void vm_call_internal(lua_State* s, void* nargs, int nresults, const hksInstruction* PC);

HksObject gettable_event_number_outofline_table(lua_State* s, HksObject table, float key,
                                                const hksInstruction* PC, unsigned int counter);
HksObject gettable_event_number_outofline_struct(lua_State* s, HksObject table, float key,
                                                 const hksInstruction* PC, unsigned int counter);
HksObject gettable_event_number_outofline_other(lua_State* s, HksObject table, float key,
                                                const hksInstruction* PC, unsigned int counter);

HksObject gettable_event_number_outofline_tail(lua_State* s, HksObject table, float key,
                                               const hksInstruction* PC, HksObject h, unsigned int counter);

} // namespace hks

struct lua_State {
    void* chunkHeader0;
    void* chunkHeader1;
    void* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

} // namespace hkbInternal

extern hkbInternal::HksObject hkbInternal_hks_NilValue;

namespace hkbInternal {
namespace hks {

__forceinline HksObjectType getType(HksObject o) { return (HksObjectType)(o.t & 0xf); }
__forceinline bool isCFunction(HksObject o) { return getType(o) == HKS_TCFUNCTION; }
__forceinline bool isLuaFunction(HksObject o) { return getType(o) == HKS_TIFUNCTION; }
__forceinline bool isFunction(HksObject o) { return isCFunction(o) || isLuaFunction(o); }
__forceinline bool isTable(HksObject o) { return getType(o) == HKS_TTABLE; }
__forceinline bool isStruct(HksObject o) { return getType(o) == HKS_TSTRUCT; }
__forceinline bool isNil(const HksObject& o) { return (o.t & 0xf) == HKS_TNIL; }
__forceinline bool isNilVal(HksObject o) { return (o.t & 0xf) == HKS_TNIL; }
__forceinline HashTable* getTable(HksObject o) { return o.v.table; }
__forceinline StructInst* getStruct(HksObject o) { return o.v.structInst; }

__forceinline HksObject getStructByNumber(HksObject o, float key) {
    HashTable* proxy = getStruct(o)->m_proxy;
    if (proxy) {
        return proxy->getByNumber(key);
    }
    return hkbInternal_hks_NilValue;
}

__forceinline HksObject gettable_event_number(lua_State* s, HksObject t, float key, const hksInstruction* PC, unsigned int counter) {
    HksObject out;
    if (isTable(t)) {
        HksObject res = getTable(t)->getByNumber(key);
        if (!isNil(res)) {
            out = res;
        } else {
            res = gettable_event_number_outofline_table(s, t, key, PC, counter);
            out = res;
        }
    } else if (isStruct(t)) {
        HksObject res = getStructByNumber(t, key);
        if (!isNilVal(res)) {
            out = res;
        } else {
            out = gettable_event_number_outofline_struct(s, t, key, PC, counter);
        }
    } else {
        out = gettable_event_number_outofline_other(s, t, key, PC, counter);
    }
    return out;
}

__forceinline void pushCall(lua_State* s, HksObject f, HksObject p1, HksObject p2) {
    HksObject* top = s->m_apistack.top;
    HksObject obj;
    obj = f;
    top[0] = obj;
    top[1] = p1;
    top[2] = p2;
    s->m_apistack.top = top + 3;
}

__forceinline HksObject makeNumber(float f) {
    HksObject o;
    o.t = HKS_TNUMBER;
    o.v.number = f;
    return o;
}

} // namespace hks
} // namespace hkbInternal

// src: PC_PDB_2019 0x141a31060
hkbInternal::HksObject hkbInternal::hks::gettable_event_number_outofline_tail(
    hkbInternal::lua_State* s, hkbInternal::HksObject table, float key,
    const hkbInternal::hksInstruction* PC, hkbInternal::HksObject h, unsigned int counter)
{
    if (isFunction(h)) {
        if (s->m_apistack.top + 3 > s->m_apistack.alloc_top) {
            s->m_callStack.growApiStack(s, 3);
        }
        pushCall(s, h, table, makeNumber(key));
        vm_call_internal(s, reinterpret_cast<void*>(2), 1, PC);
        HksObject* curTop = s->m_apistack.top;
        HksObject result = curTop[-1];
        s->m_apistack.top = curTop - 1;
        return result;
    }

    if (counter == 0) {
        hksi_luaL_error(s, "loop in gettable");
    }
    HksObject r;
    r = gettable_event_number(s, h, key, PC, counter - 1);
    return r;
}
}   // namespace ns_hkbInternal_hks_gettable_event_number_outofline_tail

// @f4 0x141a312e0  Havok/script/vm/virtualmachine/Metatable.cpp:481
namespace ns_hkbInternal_hks_settable_event_outofline {
namespace hkbInternal {
struct lua_State;
struct hksInstruction;
namespace hks {
class InternString;
class HashTable;
class StructInst;
struct UserData;
struct Metatable;
} // namespace hks
struct HksObject {
  unsigned t;
  union {
    hks::InternString *string;
    hks::HashTable *table;
    hks::StructInst *instance;
    hks::UserData *userData;
    hks::Metatable *meta;
    size_t bits;
  } v;
};
namespace hks {
enum Metamethod { NewIndex = 2 };
enum Type {
  Nil = 0,
  String = 4,
  Table = 5,
  Userdata = 7,
  LuaFunction = 9,
  CFunction = 10,
  Structure = 12
};
inline int typeOf(HksObject o) { return o.t & 15; }
class HashTable {
public:
  char objectHeader[16];
  Metatable *m_meta;
  HksObject getByString(HksObject key) const;
  HksObject getValue(const HksObject *) const;
  void tableInsert(lua_State *, const HksObject *, const HksObject *);
};
class StructInst {
public:
  char objectHeader[16];
  size_t m_slotStorage[2];
  Metatable *m_meta;
  Metatable *metatable() const { return m_meta; }
  HksObject getByString(HksObject key) const;
  HksObject getValue(const HksObject *) const;
  void insert(lua_State *, const HksObject *, const HksObject *);
};
struct UserData {
  char objectHeader[16];
  HashTable *m_env;
  Metatable *m_meta;
};
struct CallStack {
  void *m_records;
  void *m_lastrecord;
  void *m_current;
  const hksInstruction *m_current_lua_pc;
  const hksInstruction *m_hook_return_addr;
  int m_hook_level;
  void growApiStack(lua_State *, int);
};
struct ApiStack {
  HksObject *top, *base, *alloc_top, *bottom;
};
struct StaticStringCache {
  HksObject m_objects[41];
  HksObject &getStringObject(size_t index) { return m_objects[index]; }
};
struct HksGlobal {
  char memoryAndCollectors[456];
  HksObject m_registry;
  char protoListAndStates[48];
  StaticStringCache m_staticStringCache;
};
extern HksObject HKS_METATABLE_GET(const lua_State *, Metatable *, Metamethod);
extern void hkbInternal_hks_metamethodIndexError(lua_State *, int);
extern void vm_call_internal(lua_State *, void *, int, const hksInstruction *);
} // namespace hks
struct lua_State {
  char objectHeader[16];
  hks::HksGlobal *m_global;
  hks::CallStack m_callStack;
  hks::ApiStack m_apistack;
};
extern int hksi_luaL_error(lua_State *, const char *, ...);
namespace hks {
inline HashTable *asTable(HksObject o) { return o.v.table; }
inline StructInst *asStruct(HksObject o) { return o.v.instance; }
inline UserData *asUserData(HksObject o) { return o.v.userData; }
inline Metatable *getMetatable(lua_State *s, const HksObject &o) {
  const int type = typeOf(o);
  switch (type) {
  case Table:
    return asTable(o)->m_meta;
  case Userdata:
    return asUserData(o)->m_meta;
  case Structure:
    return asStruct(o)->metatable();
  default: {
    HksGlobal *global = s->m_global;
    const size_t &index = size_t(type) + 27;
    HksObject &typeName = global->m_staticStringCache.getStringObject(index);
    HksObject mt;
    mt = global->m_registry.v.table->getByString(typeName);
    const unsigned tag = mt.t & 15;
    size_t address = mt.v.bits;
    if (tag == Nil)
      address = 0;
    else if (tag == Structure)
      address |= 1;
    return reinterpret_cast<Metatable *>(address);
  }
  }
}
// src: PC_PDB_2019 0x141a312e0
void settable_event_outofline(lua_State *s, HksObject table,
                              const HksObject *key, const HksObject *value,
                              const hksInstruction *PC, unsigned counter) {
  HksObject res;
  if (typeOf(table) == Table) {
    HashTable *h = asTable(table);
    {
      HksObject existing = h->getValue(key);
      if ((existing.t & 15) != Nil) {
        h->tableInsert(s, key, value);
        return;
      }
    }
    res = HKS_METATABLE_GET(s, h->m_meta, NewIndex);
    if (typeOf(res) == Nil) {
      h->tableInsert(s, key, value);
      return;
    }
  } else if (typeOf(table) == Structure) {
    StructInst *h = asStruct(table);
    {
      HksObject existing = h->getValue(key);
      if ((existing.t & 15) != Nil) {
        h->insert(s, key, value);
        return;
      }
    }
    res = HKS_METATABLE_GET(s, h->metatable(), NewIndex);
    if (typeOf(res) == Nil) {
      h->insert(s, key, value);
      return;
    }
  } else {
    HksObject tableObject = table;
    Metatable *mt = getMetatable(s, tableObject);
    if (!mt)
      hkbInternal_hks_metamethodIndexError(s, tableObject.t & 15);
    res = HKS_METATABLE_GET(s, mt, NewIndex);
    if (typeOf(res) == Nil)
      hkbInternal_hks_metamethodIndexError(s, tableObject.t & 15);
  }
  int methodType = typeOf(res);
  if (methodType == LuaFunction || methodType == CFunction) {
    HksObject keyObj = *key;
    HksObject saved = *value;
    if (s->m_apistack.top + 4 > s->m_apistack.alloc_top)
      s->m_callStack.growApiStack(s, 4);
    HksObject *top = s->m_apistack.top;
    HksObject args[4] = {res, table, keyObj, saved};
    top[0] = args[0];
    top[1] = args[1];
    top[2] = args[2];
    top[3] = args[3];
    s->m_apistack.top = top + 4;
    vm_call_internal(s, reinterpret_cast<void *>(3), 0, PC);
  } else {
    if (!counter)
      hksi_luaL_error(s, "loop in settable");
    if (methodType == Table && !asTable(res)->m_meta)
      asTable(res)->tableInsert(s, key, value);
    else if (methodType == Structure && !asStruct(res)->metatable())
      asStruct(res)->insert(s, key, value);
    else
      settable_event_outofline(s, res, key, value, PC, counter - 1);
  }
}
} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_settable_event_outofline

// @f4 0x141a31a70  Havok/script/vm/virtualmachine/Metatable.cpp:665
namespace ns_hkbInternal_hks_settable_event_outofline_number {
namespace hkbInternal {

enum HksObjectType {
    HKS_TNIL = 0,
    HKS_TNUMBER = 3,
    HKS_TTABLE = 5,
    HKS_TUSERDATA = 7,
    HKS_TIFUNCTION = 9,
    HKS_TCFUNCTION = 10,
    HKS_TSTRUCT = 12
};

struct hksInstruction {
    unsigned int code;
};

struct lua_State;

namespace hks {
struct HashTable;
struct StructInst;
struct Metatable;
struct UserData;
enum Metamethod { HKS_METAMETHOD_INDEX = 1, HKS_METAMETHOD_NEWINDEX = 2 };
}

union HksValue {
    float number;
    void* ptr;
    hks::HashTable* table;
    hks::StructInst* structInst;
    hks::UserData* userData;
    unsigned __int64 raw;
};

struct HksObject {
    HksObject() {}
    unsigned int t;
    HksValue v;
};

int hksi_luaL_error(lua_State* s, const char* fmt, ...);

namespace hks {

struct HashTable {
    void* unk00;
    void* unk08;
    Metatable* m_meta;   // 10

    HksObject getByNumber(float key) const;
    HksObject getByString(HksObject key) const;
    void insertNumber(lua_State* s, float key, const HksObject* value);
};

struct UserData {
    void* unk00;
    void* unk08;
    void* unk10;
    Metatable* m_meta;   // 18
};

struct StructInst {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    Metatable* m_meta;   // 20
    HashTable* m_proxy;  // 28

    void insertNumber(lua_State* s, float key, const HksObject* value);
    HashTable* ensureBackTableForNumberInsert(lua_State* s, unsigned int arraySize, unsigned int hashSize, float key);
};

struct CallStack {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;

    void growApiStack(lua_State* s, int needed);
};

struct ApiStack {
    HksObject* top;
    HksObject* base;
    HksObject* alloc_top;
    HksObject* bottom;
};

struct HksGlobal {
    __int64 unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    __int64 unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    __int64 unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
    __int64 unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8;
    __int64 unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    __int64 unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    __int64 unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8;
    __int64 unk1c0, unk1c8;
    HashTable* m_registry;   // 1d0
    __int64 unk1d8, unk1e0, unk1e8, unk1f0, unk1f8, unk200;
    HksObject m_strings[0x30]; // 208
};

HksObject HKS_METATABLE_GET(const lua_State* s, Metatable* mt, Metamethod m);
void vm_call_internal(lua_State* s, void* nargs, int nresults, const hksInstruction* PC);
void settable_event_outofline_number(lua_State* s, HksObject table, float key, const HksObject* value,
                                     const hksInstruction* PC, unsigned int counter);

} // namespace hks

struct lua_State {
    void* chunkHeader0;
    void* chunkHeader1;
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

} // namespace hkbInternal

extern hkbInternal::HksObject hkbInternal_hks_NilValue;
void hkbInternal_hks_metamethodIndexError(hkbInternal::lua_State* s, int type);

namespace hkbInternal {
namespace hks {

__forceinline HksObjectType getType(HksObject o) { return (HksObjectType)(o.t & 0xf); }
__forceinline bool isCFunction(HksObject o) { return getType(o) == HKS_TCFUNCTION; }
__forceinline bool isLuaFunction(HksObject o) { return getType(o) == HKS_TIFUNCTION; }
__forceinline bool isFunction(HksObject o) { return isCFunction(o) || isLuaFunction(o); }
__forceinline bool isTable(HksObject o) { return getType(o) == HKS_TTABLE; }
__forceinline bool isStruct(HksObject o) { return getType(o) == HKS_TSTRUCT; }
__forceinline bool isNil(const HksObject& o) { return (o.t & 0xf) == HKS_TNIL; }
__forceinline bool isNilVal(HksObject o) { return (o.t & 0xf) == HKS_TNIL; }
__forceinline HashTable* getTable(HksObject o) { return o.v.table; }
__forceinline StructInst* getStruct(HksObject o) { return o.v.structInst; }
__forceinline UserData* getUserData(HksObject o) { return o.v.userData; }

__forceinline HksObject getStructByNumber(StructInst* si, float key) {
    HashTable* proxy = si->m_proxy;
    if (proxy) {
        return proxy->getByNumber(key);
    }
    return hkbInternal_hks_NilValue;
}

__forceinline HksObject getTypeString(HksGlobal* g, int type) { HksObject* names = g->m_strings; return names[type + 0x1b]; }

__forceinline Metatable* getMetatable(lua_State* s, const HksObject& o) {
    int type = getType(o);
    switch (type) {
    case HKS_TTABLE:
        return getTable(o)->m_meta;
    case HKS_TUSERDATA:
        return getUserData(o)->m_meta;
    case HKS_TSTRUCT:
        return getStruct(o)->m_meta;
    default: {
        HksGlobal* g = s->m_global;
        HksObject res;
        res = g->m_registry->getByString(getTypeString(g, type));
        Metatable* mt = (Metatable*)res.v.ptr;
        int rt = res.t & 0xf;
        if (rt == HKS_TNIL)
            mt = 0;
        else if (rt == HKS_TSTRUCT)
            mt = (Metatable*)((unsigned __int64)mt | 1);
        return mt;
    }
    }
}

__forceinline HksObject makeNumber(float f) {
    HksObject o;
    o.t = HKS_TNUMBER;
    o.v.number = f;
    return o;
}

// Writes the callee and its three arguments into four consecutive stack slots.
__forceinline void pushArgs(HksObject* top, HksObject f, HksObject p1, HksObject p2, HksObject p3) {
    top[0] = f;
    top[1] = p1;
    top[2] = p2;
    top[3] = p3;
}

// The value is copied before the stack may be reallocated; it can point into the stack.
__forceinline void callMeta(lua_State* s, HksObject f, const HksObject& p1, HksObject p2, HksObject p3, const hksInstruction* PC) {
    HksObject v;
    v = p3;
    if (s->m_apistack.top + 4 > s->m_apistack.alloc_top) {
        s->m_callStack.growApiStack(s, 4);
    }
    HksObject* top = s->m_apistack.top;
    pushArgs(top, f, p1, p2, v);
    s->m_apistack.top = top + 4;
    vm_call_internal(s, reinterpret_cast<void*>(3), 0, PC);
}

} // namespace hks
} // namespace hkbInternal

// src: PC_PDB_2019 0x141a31a70
void hkbInternal::hks::settable_event_outofline_number(hkbInternal::lua_State* s, hkbInternal::HksObject table, float key,
                                                       const hkbInternal::HksObject* value,
                                                       const hkbInternal::hksInstruction* PC, unsigned int counter)
{
    HksObject h;
    if (isTable(table)) {
        HashTable* t = getTable(table);
        {
            HksObject res = t->getByNumber(key);
            if (!isNil(res)) {
                t->insertNumber(s, key, value);
                return;
            }
        }
        h = HKS_METATABLE_GET(s, t->m_meta, HKS_METAMETHOD_NEWINDEX);
        if (isNilVal(h)) {
            t->insertNumber(s, key, value);
            return;
        }
    } else if (isStruct(table)) {
        StructInst* si = getStruct(table);
        if (isNil(getStructByNumber(si, key))) {
            h = HKS_METATABLE_GET(s, si->m_meta, HKS_METAMETHOD_NEWINDEX);
            if (isNilVal(h)) {
                si->insertNumber(s, key, value);
                return;
            }
        } else {
            si->ensureBackTableForNumberInsert(s, 0, 0, key)->insertNumber(s, key, value);
            return;
        }
    } else {
        HksObject tableObject = table;
        Metatable* mt = getMetatable(s, tableObject);
        if (!mt)
            hkbInternal_hks_metamethodIndexError(s, getType(tableObject));
        h = HKS_METATABLE_GET(s, mt, HKS_METAMETHOD_NEWINDEX);
        if (isNilVal(h))
            hkbInternal_hks_metamethodIndexError(s, getType(tableObject));
    }

    int tt = getType(h);
    if (tt != HKS_TIFUNCTION && tt != HKS_TCFUNCTION) {
        if (counter == 0) {
            hksi_luaL_error(s, "loop in settable");
        }
        if (tt == HKS_TTABLE) {
            if (!getTable(h)->m_meta) {
                getTable(h)->insertNumber(s, key, value);
                return;
            }
        } else if (tt == HKS_TSTRUCT) {
            if (!getStruct(h)->m_meta) {
                getStruct(h)->ensureBackTableForNumberInsert(s, 0, 0, key)->insertNumber(s, key, value);
                return;
            }
        }
        settable_event_outofline_number(s, h, key, value, PC, counter - 1);
        return;
    }
    callMeta(s, h, table, makeNumber(key), *value, PC);
}
}   // namespace ns_hkbInternal_hks_settable_event_outofline_number

// @f4 0x141a31e90  Havok/script/vm/virtualmachine/kernel/interpreter.cpp:278
namespace ns_hkbInternal_hks_specialize_getfield_for_struct {
namespace hkbInternal
{
    typedef unsigned int hksInstruction;   // src: reasoned (SET_INSN_OPCODE takes and returns unsigned int)

    namespace hks
    {
        struct InternString;
        struct cclosure;
        struct HksClosure;
        struct UserData;
        struct HashTable;
        class StructInst;

        // src: PC_PDB_2019 hkbInternal::hks::StructSlotType (type of StructSlot::m_specialSlot; values not needed here)
        enum StructSlotType { };

        // src: PC_PDB_2019 0x141a4c450
        unsigned int SET_INSN_OPCODE(unsigned int op, unsigned int newOpcode);
    }
    struct lua_State;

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
        // src: PC_PDB_2019 hkbInternal::hks::StructSlot
        class StructSlot
        {
        public:
            InternString* m_name;
            unsigned short m_protoIndex;
            unsigned char m_type;
            StructSlotType m_specialSlot;
            unsigned char m_slotIndex;
            unsigned char m_slotPosIndex;
        };

        // src: PC_PDB_2019 hkbInternal::hks::StructProto
        class StructProto
        {
        public:
            // src: PC_PDB_2019 0x141a4edb0 (out-of-line copy; inline here)
            const StructSlot* findSlot(const InternString* name) const
            {
                for (unsigned __int64 i = 0; i < m_slotsSize; ++i)   // src: reasoned (slot index)
                {
                    if (m_slots[i].m_name == name)
                        return &m_slots[i];
                }
                return 0;
            }

            unsigned __int64 m_slotsSize;
            int m_hasMeta;
            int m_hasBacking;
            int m_isForward;
            unsigned short m_protoIndex;
            InternString* m_name;
            StructSlot m_slots[1];
        };

        // src: PC_PDB_2019 hkbInternal::hks::GenericChunkHeader
        struct GenericChunkHeader
        {
            unsigned __int64 m_flags;
        };

        // src: PC_PDB_2019 hkbInternal::hks::ChunkHeader
        struct ChunkHeader : public GenericChunkHeader
        {
            ChunkHeader* m_next;
        };

        // src: PC_PDB_2019 hkbInternal::hks::StructInst
        class StructInst : public ChunkHeader
        {
        public:
            // src: reasoned (slot storage entry 1 holds the prototype, as StructInst::getByString reads it)
            StructProto* getProto() const { return (StructProto*)m_slotStorage[1].ptr; }

            HksValue m_slotStorage[2];
        };

        // src: reasoned (value of an object, read from a copy of it)
        static inline StructInst* getStruct(HksObject o) { return o.v.tstruct; }
        // src: reasoned (string value of an object, read from a copy of it)
        static inline InternString* getString(HksObject o) { return o.v.str; }

        // src: PC_PDB_2019 0x141a31e90
        // Rewrites a field read on a structure into the struct-slot form when the key names a slot,
        // keeping the original instruction (with its new opcode) in the third word.
        void specialize_getfield_for_struct(hksInstruction* pc, HksObject structure, HksObject key)
        {
            const StructProto* proto = getStruct(structure)->getProto();   // src: reasoned (prototype of the structure)
            unsigned short protoIndex = proto->m_protoIndex;                // src: reasoned (prototype index)
            const StructSlot* slot = proto->findSlot(getString(key));       // src: reasoned (slot named by the key)
            if (!slot)
            {
                *pc = SET_INSN_OPCODE(*pc, 0x58);
                return;
            }
            unsigned int pos = slot->m_slotPosIndex;           // src: reasoned (slot position); Q14: read before the operands, as the game orders it
            unsigned int a = (unsigned short)*pc & 0xff;       // src: reasoned (operand A); Q14: the game reads it as the low half before the whole word
            hksInstruction insn = *pc;                         // src: reasoned (original instruction)
            unsigned int c = (unsigned char)(insn >> 17);      // src: reasoned (operand C)
            pc[2] = insn;
            hksInstruction specialized = SET_INSN_OPCODE(insn, 0x58);   // src: reasoned (saved instruction with its new opcode); Q14: temporary stored after the first word
            pc[0] = (0x59u << 25) | ((unsigned int)protoIndex << 8) | c;
            pc[2] = specialized;
            pc[1] = (hksInstruction)((0x5aull << 25) | (((unsigned __int64)c << 17) & 0x3fe0000) | (((unsigned __int64)pos << 8) & 0x1ff00) | a);   // Q14: 64-bit operand shifts, as the game does them
        }
    }
}
}   // namespace ns_hkbInternal_hks_specialize_getfield_for_struct

// @f4 0x141a31fb0  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:1350
unsigned hkbInternal_hks_remarkStackCompare(const unsigned* left, const unsigned* right)
{
    return *left - *right;
}

// @f4 0x141a31fc0  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:1570
namespace ns_hkbInternal_hks_swap_state_contents {
// src: PC_PDB_2019 0x141a31fc0

namespace hkbInternal
{
namespace hks
{

// Six pointers a script state keeps together.
struct StateBlockA
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
};

struct StateBlockB
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

struct State
{
    void*        unk00;      // 0x00
    void*        unk08;      // 0x08
    void*        unk10;      // 0x10
    StateBlockA  m_blockA;   // 0x18
    StateBlockB  m_blockB;   // 0x48
    void*        unk68;      // 0x68
    void*        unk70;      // 0x70
    void*        unk78;      // 0x78
    void*        unk80;      // 0x80
    void*        unk88;      // 0x88
    void*        unk90;      // 0x90
    void*        unk98;      // 0x98
    void*        unka0;      // 0xa0
    void*        unka8;      // 0xa8
};

void swap_state_contents(State* a, State* b)
{
    std::swap(a->m_blockA, b->m_blockA);
    std::swap(a->m_blockB, b->m_blockB);
    std::swap(a->unk68, b->unk68);
    std::swap(a->unka8, b->unka8);
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_swap_state_contents

// @f4 0x141a320b0  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:1814
void hkbInternal_hks_RemoveLuaPlusReferencesToCoroutine(int64_t s)
{
  int64_t value1;
  int64_t *value2;

  value1 = *(int64_t *)(*(int64_t *)(s + 0x10) + 0x200);
  for (value2 = *(int64_t **)(*(int64_t *)(s + 0x10) + 0x588); value2 != (int64_t *)0x0;
      value2 = (int64_t *)value2[3]) {
    if (*value2 == s) {
      *value2 = value1;
    }
  }
  return;
}

// @f4 0x141a320e0  Havok/script/vm/virtualmachine/memory/GarbageCollector.cpp:1908
namespace ns_hkbInternal_hks_methodAndChildrenMarker {
struct Method
{
    uint64_t flags;
    uint8_t unk08[0x30];
    uint32_t count;
    uint32_t unk3c;
    Method** items;
};

void hkbInternal_hks_methodAndChildrenMarker(void* L, Method* m)
{
    m->flags |= 1;
    for (uint32_t i = 0; i < m->count; ++i)
    {
        m->items[i]->flags |= 1;
        hkbInternal_hks_methodAndChildrenMarker(L, m->items[i]);
    }
}
}   // namespace ns_hkbInternal_hks_methodAndChildrenMarker

// @f4 0x141a32150  Havok/script/vm/virtualmachine/Metatable.cpp:54
extern uint64_t hkbInternal_hksi_lua_typename(void);
extern void hkbInternal_hksi_luaL_error(uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_metamethodIndexError(uint64_t s)
{
  uint64_t value1;

  value1 = hkbInternal_hksi_lua_typename();
  hkbInternal_hksi_luaL_error((uint64_t)(s), (uint64_t)("attempt to index a %s value"), (uint64_t)(value1));
  return;
}

// @f4 0x141a32180  Havok/script/vm/virtualmachine/Metatable.cpp:96
namespace ns_hkbInternal_hks_getBinaryHandler {
namespace hkbInternal {

namespace hks {
struct GlobalTable;
}

struct lua_State;
struct HksObject {
    uint64_t type;
    void* value;
};

struct lua_State {
    char reserved[0x10];
    hks::GlobalTable* global;        // +0x10
};

namespace hks {

struct Metatable;

enum Metamethod {
    MM_ADD,
    MM_SUB,
    MM_MUL,
    MM_DIV,
    MM_MOD,
    MM_POW,
    MM_CONCAT,
    MM_EQ,
    MM_LT,
    MM_LE,
    MM_INDEX,
    MM_NEWINDEX,
    MM_CALL
};

struct HashTable {
    HksObject getByString(HksObject key) const;   // 0x141a1baa0
};

HksObject HKS_METATABLE_GET(const lua_State* s, Metatable* mt, Metamethod event);   // 0x141a07250

HksObject getBinaryHandler(lua_State* s, HksObject op, Metamethod event);

struct GlobalTable {
    char reserved[0x1d0];
    HashTable* strings;              // +0x1d0
    char gap[0x30];
    HksObject typeMetatables[16];    // +0x208
};

struct TableValue {
    char reserved[0x10];
    Metatable* metatable;            // +0x10
};

struct UserDataValue {
    char reserved[0x18];
    Metatable* metatable;            // +0x18
};

struct StructValue {
    char reserved[0x20];
    Metatable* metatable;            // +0x20
};

}   // namespace hks
}   // namespace hkbInternal

template<typename Holder>
static inline hkbInternal::hks::Metatable* metaFrom(hkbInternal::HksObject value)
{
    const __m128 raw = _mm_load_ps(reinterpret_cast<const float*>(&value));
    return reinterpret_cast<Holder*>(reinterpret_cast<void*>(
        _mm_cvtsi128_si64(_mm_srli_si128(_mm_castps_si128(raw), 8))))->metatable;
}
template<int Slot>
static inline hkbInternal::hks::Metatable* metaSlot(hkbInternal::HksObject value)
{
    const __m128 raw = _mm_loadu_ps(&value);
    return reinterpret_cast<hkbInternal::hks::Metatable*>(reinterpret_cast<void*>(
        _mm_cvtsi128_si64(_mm_srli_si128(_mm_castps_si128(raw), 8))));
}
extern unsigned __int64 hkbInternal_hks_NilValue;
extern void* hkbInternal_hks_NilValue_v_cClosure;

// src: PC_PDB_2019 0x141a32180
hkbInternal::HksObject hkbInternal::hks::getBinaryHandler(lua_State* s, HksObject op, Metamethod event)
{
    HksObject result;
    Metatable* mt;

    const __m128 raw = _mm_loadu_ps(reinterpret_cast<const float*>(&op));
    const __m128i bits = _mm_castps_si128(raw);
    const int type = _mm_cvtsi128_si32(bits) & 0xf;
    switch (type) {
    case 5:
        mt = metaFrom<hkbInternal::hks::TableValue>(op);
        break;
    case 7:
        mt = metaFrom<hkbInternal::hks::UserDataValue>(op);
        break;
    case 0xc:
        mt = metaFrom<hkbInternal::hks::StructValue>(op);
        break;
    default: {
        GlobalTable* global = s->global;
        HksObject* metatables = global->typeMetatables;
        HksObject found;
        HksObject key = metatables[type + 27];
        found = global->strings->getByString(key);
        void* pointer = found.value;
        if ((static_cast<uint32_t>(found.type) & 0xf) == 0) {
            pointer = 0;
        } else if ((static_cast<uint32_t>(found.type) & 0xf) == 0xc) {
            pointer = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(pointer) | 1);
        }
        mt = reinterpret_cast<Metatable*>(pointer);
        break;
    }
    }

    if (!mt) {
        result.type = hkbInternal_hks_NilValue;
        result.value = hkbInternal_hks_NilValue_v_cClosure;
    } else {
        result = HKS_METATABLE_GET(s, mt, event);
    }
    return result;
}
}   // namespace ns_hkbInternal_hks_getBinaryHandler

// @f4 0x141a32290  Havok/script/vm/virtualmachine/optimizer/bytecodeoptimizer.cpp:19
namespace ns_hkbInternal_hks_identifyLeaders {
namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 0x141a32290
void identifyLeaders(int numInstructions, const uint32_t* instructions, uint32_t* iProperties)
{
    for (int i = 0; i < numInstructions; ++i)
        iProperties[i] = 0;

    for (int index = 0, pc = 0; index < numInstructions; ++pc, ++index) // Q14: Keep a separate 32-bit bytecode index.
    {
        const uint8_t opcode = static_cast<uint8_t>(instructions[index] >> 25); // Q14: Keep the opcode mask in the dispatch.
        switch (opcode & 0x7f)
        {
        case 13:
            if (((instructions[index] >> 8) & 0xff) != 0)
            {
                iProperties[index + 1] = 1;
                iProperties[index + 2] = 1;
            }
            break;
        case 1: case 4: case 5: case 14:
        case 56: case 57: case 58: case 59: case 61:
            iProperties[index + 1] = 1;
            iProperties[index + 2] = 1;
            break;
        case 28: case 62: case 63:
        {
            iProperties[index + 1] = 1;
            const int& current = pc; // Q14: Keep the program counter from widening.
            const int encodedOffset = (instructions[index] >> 8) & 0x1ffff;
            iProperties[static_cast<int64_t>(encodedOffset) + current - 0xfffe] = 1;
            break;
        }
        }
    }
}

}
}
}   // namespace ns_hkbInternal_hks_identifyLeaders

// @f4 0x141a323b0  Havok/script/vm/virtualmachine/profile/InstructionProfiler.cpp:267
namespace ns_hkbInternal_hks_freq_comparison {
// addr: 0x141a323b0
// src: reasoned from the disassembly with address-suffixed stand-in types

struct IProfiler
{
    virtual uint64_t unk00();
    virtual uint64_t destroy();
    virtual uint64_t profile();
    virtual uint64_t dump();
    virtual uint64_t getKey();
};

struct RefWrapper
{
    IProfiler* object;
};

uint32_t hkbInternal_hks_freq_comparison(RefWrapper* a, RefWrapper* b)
{
    IProfiler* objA = b ? a->object : a->object;
    uint64_t keyB = b->object->getKey();
    return (uint32_t)(keyB - objA->getKey());
}
}   // namespace ns_hkbInternal_hks_freq_comparison

// @f4 0x141a323f0  Havok/script/vm/virtualmachine/serialization/Serializer.cpp:524
namespace ns_hkbInternal_hks_Serializer_read {
// src: PC_PDB_2019 0x141a323f0
// Reads the requested number of bytes into the destination, refilling the
// read buffer through the stream when it runs out.

typedef unsigned __int64 UPInt;

extern "C" void* __cdecl memcpy(void* apDestination, const void* apSource, size_t auiSize);

namespace hkbInternal
{
namespace hks
{
    class Serializer
    {
    public:
        void read(void* destination, UPInt numBytes);
    private:
        void renewReadBuffer(void);
    public:
    private:
        char m_pad0[0x30];
        const char* m_buffer;      // 0x30
        UPInt m_bufferSize;        // 0x38
        UPInt m_bufferPos;         // 0x40
    };
}
}

void hkbInternal::hks::Serializer::read(void* destination, UPInt numBytes)
{
    UPInt uiPos = m_bufferPos;
    if (uiPos + numBytes <= m_bufferSize)
    {
        m_bufferPos = uiPos + numBytes;
        ::memcpy(destination, m_buffer + uiPos, numBytes);
        return;
    }

    UPInt uiDone = 0;
    do
    {
        if (m_bufferPos == m_bufferSize)
            renewReadBuffer();

        UPInt uiAvailable = m_bufferSize - m_bufferPos;
        if (numBytes < uiAvailable)
            uiAvailable = numBytes;

        uiDone += uiAvailable;
        ::memcpy(destination, m_buffer + m_bufferPos, uiDone);
        m_bufferPos += uiDone;
        destination = (char*)destination + uiDone;
    } while (uiDone < numBytes);
}
}   // namespace ns_hkbInternal_hks_Serializer_read

// @f4 0x141a324a0  Havok/script/vm/virtualmachine/serialization/Serializer.cpp:584
namespace ns_hkbInternal_hks_Serializer_readCharacter {
namespace hkbInternal { namespace hks { class Serializer { public: const char* nextCharacter(); }; }}

const char* hkbInternal_hks_Serializer_readCharacter(void*, hkbInternal::hks::Serializer* data, size_t* size)
{
    *size = 1;
    return data->nextCharacter();
}
}   // namespace ns_hkbInternal_hks_Serializer_readCharacter

// @f4 0x141a324c0  Havok/script/vm/virtualmachine/serialization/Serializer.cpp:592
namespace ns_hkbInternal_hks_Serializer_nextCharacter {
// src: PC_PDB_2019 0x141a324c0
namespace hkbInternal { namespace hks {
class Serializer {
public:
    void* m_state; void* m_reader; void* m_writer; void* m_readerData; void* m_writerData;
    unsigned long long m_reference;
    const char* m_buffer;
    unsigned long long m_bufferSize;
    unsigned long long m_bufferPos;
    const char* nextCharacter();
private:
    void renewReadBuffer();
};
const char* Serializer::nextCharacter() {
    if (m_bufferPos == m_bufferSize) renewReadBuffer();
    return m_buffer + m_bufferPos++;
}
}}
}   // namespace ns_hkbInternal_hks_Serializer_nextCharacter

// @f4 0x141a32500  Havok/script/vm/virtualmachine/serialization/Serializer.cpp:603
namespace ns_hkbInternal_hks_Serializer_renewReadBuffer {
typedef uint64_t (*Callback3R)(uint64_t, uint64_t, uint64_t);
extern void hkbInternal_hksi_luaL_error(uint64_t, uint64_t);

void hkbInternal_hks_Serializer_renewReadBuffer(uint64_t *self)
{
  int64_t value1;

  value1 = ((Callback3R)(self[1]))((uint64_t)(*self), (uint64_t)(self[3]), (uint64_t)(self + 7));
  self[8] = 0;
  self[6] = value1;
  if (value1 == 0) {
    hkbInternal_hksi_luaL_error((uint64_t)(*self), (uint64_t)("Error reading from buffer"));
    return;
  }
  return;
}
}   // namespace ns_hkbInternal_hks_Serializer_renewReadBuffer

// @f4 0x141a32550  Havok/script/vm/virtualmachine/serialization/Serializer.cpp:615
namespace ns_hkbInternal_hks_Serializer_write {
typedef uint64_t (*Callback4R)(uint64_t, uint64_t, uint64_t, uint64_t);
extern void hkbInternal_hksi_luaL_error(uint64_t, uint64_t);

void hkbInternal_hks_Serializer_write(uint64_t *self,uint64_t source,uint64_t numBytes)
{
  int value1;

  value1 = (int32_t)(((Callback4R)(self[2]))((uint64_t)(*self), (uint64_t)(source), (uint64_t)(numBytes), (uint64_t)(self[4])));
  if (value1 == 0) {
    return;
  }
  hkbInternal_hksi_luaL_error((uint64_t)(*self), (uint64_t)("Error writing to file"));
  return;
}
}   // namespace ns_hkbInternal_hks_Serializer_write

// @f4 0x141a32590  Havok/script/vm/virtualmachine/serialization/Serializer.cpp:35
namespace ns_hkbInternal_hks_Serializer_unpersistNext {
namespace hkbInternal {
namespace hks {
struct cclosure;
class HashTable;
} // namespace hks
union HksValue {
  hks::cclosure *cClosure;
  hks::HashTable *table;
  void *ptr;
  float number;
  int boolean;
};
struct HksObject {
  unsigned t;
  HksValue v;
};
namespace hks {
struct HksGlobal {
  char collectorAndCompilerState[456];
  HksObject m_registry;
};
struct cclosure {
  char chunkHeader[16];
  void *m_function;
  HashTable *m_env;
  short m_numUpvalues, m_flags;
  const void *m_name;
  HksObject m_upvalues[1];
};
struct ApiStack {
  HksObject *top, *base, *alloc_top, *bottom;
};
} // namespace hks
struct lua_State {
  char chunkHeader[16];
  hks::HksGlobal *m_global;
  char m_callStack[48];
  hks::ApiStack m_apistack;
  void *pending;
  HksObject globals, m_cEnv;
};
void hksi_luaL_checkstack(lua_State *, int, const char *);
int hksi_luaL_error(lua_State *, const char *, ...);
void hksi_lua_call(lua_State *, int, int);
HksObject hks_obj_gettable(lua_State *, HksObject table, const HksObject *key);

// @f4-second-body 0x141a518c0
void hksi_lua_gettable(lua_State *s, int index) {
  const int registryIndex = -10000, environmentIndex = -10001,
            globalsIndex = -10002;
  const HksObject *table;
  if (index > registryIndex) {
    table =
        index > 0 ? s->m_apistack.base + index - 1 : s->m_apistack.top + index;
  } else if (index == registryIndex) {
    table = &s->m_global->m_registry;
  } else if (index == globalsIndex) {
    table = &s->globals;
  } else {
    if (index == environmentIndex) {
      s->m_cEnv.v.table = s->m_apistack.base[-1].v.cClosure->m_env;
      s->m_cEnv.t = 5;
      table = &s->m_cEnv;
    } else {
      table = &s->m_apistack.base[-1]
                   .v.cClosure->m_upvalues[globalsIndex - 1 - index];
    }
  }
  s->m_apistack.top[-1] = hks_obj_gettable(s, *table, s->m_apistack.top - 1);
}

namespace hks {
class Serializer {
  lua_State *m_state;
  void *m_reader, *m_writer, *m_readerData, *m_writerData;
  size_t m_reference;
  const char *m_buffer;
  size_t m_bufferSize, m_bufferPos;
  void read(void *, size_t);
  int readInt();
  void unpersistNext();
  void unpersistReference();
  void unpersistNil();
  void unpersistBoolean();
  void unpersistLightUserData();
  void unpersistNumber();
  void unpersistString();
  void unpersistTable();
  void unpersistFunction();
  void unpersistUserdata();
  void unpersistThread();
};

// src: PC_PDB_2019 0x141a32590
void Serializer::unpersistNext() {
  int tag;
  size_t pos = m_bufferPos;
  if (pos + sizeof(tag) <= m_bufferSize) {
    m_bufferPos = pos + sizeof(tag);
    memcpy(&tag, m_buffer + pos, sizeof(tag));
  } else {
    int value;
    read(&value, sizeof(value));
    tag = value;
  }
  hksi_luaL_checkstack(m_state, 5, 0);
  switch (tag) {
  case 14:
    return unpersistReference();
  case 15:
    unpersistNext();
    hksi_lua_gettable(m_state, 1);
    return;
  case 16:
    unpersistNext();
    readInt();
    return hksi_lua_call(m_state, 0, 1);
  case 0:
    return unpersistNil();
  case 1:
    return unpersistBoolean();
  case 2:
    return unpersistLightUserData();
  case 3:
    return unpersistNumber();
  case 4:
    return unpersistString();
  case 5:
    return unpersistTable();
  case 6:
    return unpersistFunction();
  case 7:
    return unpersistUserdata();
  case 8:
    return unpersistThread();
  default:
    hksi_luaL_error(m_state, "Error parsing file");
  }
}
} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_Serializer_unpersistNext

// @f4 0x141a32790  Havok/script/vm/virtualmachine/serialization/Serializer.cpp:145
void hkbInternal_hks_Serializer_unpersistNil(int64_t *self)
{
  int64_t value1;
  uint32_t *value2;

  value1 = *self;
  value2 = *(uint32_t **)(value1 + 0x48);
  *value2 = 0;
  *(uint32_t **)(value1 + 0x48) = value2 + 4;
  return;
}

// @f4 0x141a327b0  Havok/script/vm/virtualmachine/serialization/Serializer.cpp:150
namespace ns_hkbInternal_hks_Serializer_unpersistBoolean {
// src: PC_PDB_2019 0x141a327b0
namespace hkbInternal {
struct HksObject { unsigned int t; unsigned long long v; };
struct lua_State { char pad[0x48]; HksObject* top; };
namespace hks {
class Serializer {
public:
  lua_State* m_state;
  char pad[0x28];
  char* m_base;
  unsigned long long m_end;
  unsigned long long m_pos;
  void unpersistBoolean();
private:
  void read(void* p, unsigned long long n);
};
void Serializer::unpersistBoolean()
{
  int v;
  unsigned long long pos = m_pos;
  if (pos + 4 <= m_end) {
    m_pos = pos + 4;
    v = *(int*)(m_base + pos);
  } else {
    int tmp;
    read(&tmp, 4);
    v = tmp;
  }
  lua_State* L = m_state;
  HksObject* t = L->top;
  *(int*)&t->v = (v != 0);
  t->t = 1;
  L->top = t + 1;
}
}
}
}   // namespace ns_hkbInternal_hks_Serializer_unpersistBoolean

// @f4 0x141a32820  Havok/script/vm/virtualmachine/serialization/Serializer.cpp:156
namespace ns_hkbInternal_hks_Serializer_unpersistLightUserData {
struct Serializer;
struct lua_State;
struct Object3;

struct Serializer
{
    lua_State* m0; // +0x0
    void* unpersistLightUserData();
};

struct lua_State
{
    uint8_t pad0[0x48];
    Object3* m_apistack_top; // +0x48
};

struct Object3
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    unsigned char m10; // +0x10
};

void hkbInternal_hks_Serializer_read(void*, void*, int);

void* Serializer::unpersistLightUserData()
{
    void* userData;
    hkbInternal_hks_Serializer_read(this, &userData, 8);
    lua_State* value = m0;
    Object3* value2 = m0->m_apistack_top;
    m0->m_apistack_top->m8 = userData;
    value2->m0 = 2;
    value->m_apistack_top = (Object3*)&value2->m10;
    return &value2->m10;
}
}   // namespace ns_hkbInternal_hks_Serializer_unpersistLightUserData

// @f4 0x141a32870  Havok/script/vm/virtualmachine/serialization/Serializer.cpp:163
namespace ns_hkbInternal_hks_Serializer_unpersistNumber {
// src: PC_PDB_2019 0x141a32870
namespace hkbInternal {
struct TValue { int type; int pad; float n; int pad2; };
struct lua_State { char pad[0x48]; TValue* top; };
namespace hks {
class Serializer {
public:
    lua_State* m_state;
    char pad[0x40];
private:
    void read(void* buf, unsigned long long size);
public:
    void unpersistNumber();
};
void Serializer::unpersistNumber() {
    float num;
    read(&num, 4);
    lua_State* L = m_state;
    float n = num;
    TValue* t = L->top;
    t->type = 3;
    t->n = n;
    L->top = t + 1;
}
}}
}   // namespace ns_hkbInternal_hks_Serializer_unpersistNumber

// @f4 0x141a328c0  Havok/script/vm/virtualmachine/serialization/Serializer.cpp:170
namespace ns_hkbInternal_hks_Serializer_unpersistString {
namespace hkbInternal {
struct lua_State;
struct luaL_Buffer {
    char* p;
    int lvl;
    lua_State* L;
    char buffer[512];
};
void luaL_addsize(luaL_Buffer* B, size_t n);
void hksi_luaL_buffinit(lua_State* L, luaL_Buffer* B);
char* hksi_luaL_prepbuffer(luaL_Buffer* B);
void hksi_luaL_pushresult(luaL_Buffer* B);

namespace hks {
class Serializer {
private:
    lua_State* m_state;
    void* m_reader;
    void* m_writer;
    void* m_readerData;
    void* m_writerData;
    unsigned __int64 m_reference;
    const char* m_buffer;
    unsigned __int64 m_bufferSize;
    unsigned __int64 m_bufferPos;

    void unpersistString();
    void createUnpersistReference();
    void read(void* dst, unsigned __int64 n);
    unsigned __int64 readSize()
    {
        unsigned __int64 v;
        unsigned __int64 pos = m_bufferPos;
        unsigned __int64 end = pos + sizeof(v);
        if (end <= m_bufferSize) {
            m_bufferPos = end;
            v = *(const unsigned __int64*)(m_buffer + pos);
        } else {
            read(&v, sizeof(v));
        }
        return v;
    }
};

// src: PC_PDB_2019 0x141a328c0
void Serializer::unpersistString()
{
    luaL_Buffer buffer;
    unsigned __int64 len = readSize();
    hksi_luaL_buffinit(m_state, &buffer);
    for (unsigned __int64 i = 0; i < len; i += 512) {
        char* dst = hksi_luaL_prepbuffer(&buffer);
        unsigned __int64 n = len - i;
        if (n > 512)
            n = 512;
        read(dst, n);
        luaL_addsize(&buffer, n);
    }
    hksi_luaL_pushresult(&buffer);
    createUnpersistReference();
}
}
}
}   // namespace ns_hkbInternal_hks_Serializer_unpersistString

// @f4 0x141a329a0  Havok/script/vm/virtualmachine/serialization/Serializer.cpp:189
namespace ns_hkbInternal_hks_Serializer_unpersistTable {
namespace hkbInternal {

struct lua_State;
struct HksObject;

void __cdecl hksi_lua_createtable(lua_State* state, int narr, int nrec);
int __cdecl hks_obj_setmetatable(lua_State* state, const HksObject* object, const HksObject* table);
void __cdecl hks_obj_rawset(lua_State* state, const HksObject* table, const HksObject* key, const HksObject* value);

struct HksObject {
    unsigned int m_tag;
    unsigned char m_padding[12];
};

struct lua_State {
    unsigned char m_padding[0x48];
    uint64_t m_top;
    uint64_t m_stack;
};

namespace hks {

// The script serializer reads a persisted table and restores its entries onto the Lua stack.
class Serializer {
public:
    void unpersistTable();  // src: PC_PDB_2019 0x141a329a0

private:
    uint64_t readKsSize() {
        const uint64_t pos = m_bufferPos;
        const uint64_t end = pos + sizeof(uint64_t);
        if (end <= m_bufferSize) {
            m_bufferPos = end;
            return *reinterpret_cast<const uint64_t*>(m_buffer + pos);
        } else {
            uint64_t value;
            read(&value, sizeof(value));
            return value;
        }
    }

    void read(void* dst, uint64_t size);
    void unpersistNext();
    void createUnpersistReference();

    lua_State* m_state;
    void* m_reader;
    void* m_writer;
    void* m_readerData;
    void* m_writerData;
    uint64_t m_reference;
    const char* m_buffer;
    uint64_t m_bufferSize;
    uint64_t m_bufferPos;
};

void Serializer::unpersistTable()
{
    uint64_t arraySize = readKsSize();
    uint64_t recordSize = readKsSize();
    hksi_lua_createtable(m_state, (int)recordSize, (int)arraySize);

    createUnpersistReference();
    unpersistNext();

    lua_State* state = m_state;
    uint64_t top = state->m_top;
    if (top - 0x20 >= state->m_stack) {
        hks_obj_setmetatable(state,
                             reinterpret_cast<const HksObject*>(top - 0x20),
                             reinterpret_cast<const HksObject*>(top - 0x10));
        state->m_top -= 0x10;
    }

    for (;;) {
        unpersistNext();
        lua_State* cur = m_state;
        uint64_t curTop = cur->m_top;
        HksObject* key = reinterpret_cast<HksObject*>(curTop - 0x10);
        if (reinterpret_cast<uint64_t>(key) >= cur->m_stack && (key->m_tag & 0xf) == 0) {
            cur->m_top -= 0x10;
            break;
        }
        unpersistNext();
        lua_State* cur2 = m_state;
        uint64_t t2 = cur2->m_top;
        hks_obj_rawset(cur2,
                       reinterpret_cast<const HksObject*>(t2 - 0x30),
                       reinterpret_cast<const HksObject*>(t2 - 0x20),
                       reinterpret_cast<const HksObject*>(t2 - 0x10));
        cur2->m_top -= 0x20;
    }
}

}  // namespace hks
}  // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_Serializer_unpersistTable

// @f4 0x141a32ab0  Havok/script/vm/virtualmachine/serialization/Serializer.cpp:219
namespace ns_hkbInternal_hks_Serializer_unpersistMethod {
namespace hkbInternal
{
    struct lua_State;
    struct HksCompilerSettings;
    struct HksGlobal;

    namespace hks
    {
        class Serializer
        {
        public:
            lua_State* m_state;
            void* m_reader;
            void* m_writer;
            void* m_readerData;
            void* m_writerData;
            unsigned __int64 m_reference;
            const char* m_buffer;
            unsigned __int64 m_bufferSize;
            unsigned __int64 m_bufferPos;

            unsigned int readUInt()
            {
                unsigned __int64 pos = m_bufferPos;
                unsigned __int64 nextPos = pos + 4;
                if (nextPos <= m_bufferSize)
                {
                    m_bufferPos = nextPos;
                    return *(const unsigned int*)(m_buffer + pos);
                }
                unsigned int value;
                read(&value, 4);
                return value;
            }

            void unpersistReference();
            void createUnpersistReference();
            void unpersistMethod();

        private:
            void read(void* data, unsigned __int64 size);
        };
    }

    struct HksCompilerSettings
    {
        int m_emitStructCode;
        const char** m_stripNames;
        int m_emitGlobalMemoization;
        int _m_isHksGlobalMemoTestingMode;
        int m_bytecodeSharingFormat;
        int m_enableIntLiterals;
        int (*m_debugMap)(const char*, int);
    };

    struct lua_State
    {
        char pad00[0x10];
        HksGlobal* m_global;
    };

    struct HksGlobal
    {
        char pad000[0x1c0];
        int m_bytecodeSharingMode;
        char pad1c4[0x394];
        HksCompilerSettings m_compilerSettings;
    };

    int hksi_hks_load(
        lua_State* state,
        const HksCompilerSettings& settings,
        const char* (*reader)(lua_State*, void*, unsigned __int64*),
        void* readerData,
        const char* chunkName);

    int hksi_luaL_error(lua_State* state, const char* format, ...);
}

extern "C" const char* hkbInternal_hks_Serializer_readCharacter(hkbInternal::lua_State* state, void* data, unsigned __int64* size);

// src: PC_PDB_2019 0x141a32ab0
void hkbInternal::hks::Serializer::unpersistMethod()
{
    unsigned int methodType = readUInt();

    if (methodType == 14)
    {
        unpersistReference();
    }
    else
    {
        HksCompilerSettings compilerSettings = m_state->m_global->m_compilerSettings;
        if (m_state->m_global->m_bytecodeSharingMode != ::hkbInternal::HKS_BYTECODE_SHARING_OFF)
            compilerSettings.m_bytecodeSharingFormat = 2;

        if (hksi_hks_load(m_state, compilerSettings, hkbInternal_hks_Serializer_readCharacter, this, "HksReload") != 0)
            hksi_luaL_error(m_state, "Error reloading function");

        createUnpersistReference();
    }
}
}   // namespace ns_hkbInternal_hks_Serializer_unpersistMethod

// @f4 0x141a32bb0  Havok/script/vm/virtualmachine/serialization/Serializer.cpp:254
namespace ns_hkbInternal_hks_Serializer_unpersistFunction {
namespace hkbInternal
{
    namespace hks
    {
        struct HksClosure;
    }

    // src: PC_PDB_2019 (hkbInternal::HksObject: type tag + value)
    struct HksObject
    {
        unsigned int t;
        union
        {
            void* ptr;
            struct hks::HksClosure* closure;
        } v;
    };

    namespace hks
    {
        struct HashTable;
        struct HksClosure;
        class UpValue;

        // src: PC_PDB_2019 (hks::Method, reduced)
        struct Method;

        // The function prototype object on the stack (reduced: its method)
        struct MethodHolder
        {
            char pad00[0x10];
            Method* m_method;    // 10
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
        };
    }

    struct lua_State
    {
        char pad00[0x48];
        hks::ApiStack m_apistack;   // 48
        char pad58[0x18];
        HksObject globals;          // 70
    };

    int hks_obj_setfenv(lua_State* s, const HksObject* obj, const HksObject* env);

    namespace hks
    {
        HksClosure* createHksClosure(lua_State* s, Method* method, HashTable* env);

        // src: PC_PDB_2019 (hkbInternal::hks::Serializer)
        class Serializer
        {
        public:
            void unpersistFunction();

        private:
            void unpersistMethod();
            void unpersistNext();
            void createUnpersistReference();
            UpValue* unpersistUpValue(HksClosure* closure, int index, lua_State* thread);
            void read(void* buffer, unsigned __int64 size);

            template <class T>
            T readValue()
            {
                T value;
                unsigned __int64 pos = m_bufferPos;
                if (pos + sizeof(T) <= m_bufferSize)
                {
                    m_bufferPos = pos + sizeof(T);
                    value = *(const T*)(m_buffer + pos);
                }
                else
                {
                    read(&value, sizeof(T));
                }
                return value;
            }

            lua_State* m_state;                 // 00
            void* m_reader;                     // 08
            void* m_writer;                     // 10
            void* m_readerData;                 // 18
            void* m_writerData;                 // 20
            unsigned __int64 m_reference;       // 28
            const char* m_buffer;               // 30
            unsigned __int64 m_bufferSize;      // 38
            unsigned __int64 m_bufferPos;       // 40
        };

        // src: PC_PDB_2019 0x141a32bb0
        void Serializer::unpersistFunction()
        {
            unpersistMethod();
            HksClosure* closure = createHksClosure(m_state,
                ((MethodHolder*)m_state->m_apistack.top[-1].v.ptr)->m_method, (HashTable*)m_state->globals.v.ptr);
            {
                lua_State* s = m_state;
                HksObject funcObj;
                funcObj.t = 9;
                funcObj.v.closure = closure;
                HksObject* top = s->m_apistack.top;
                *top = funcObj;
                s->m_apistack.top = top + 1;
            }
            {
                lua_State* s = m_state;
                HksObject* top = s->m_apistack.top;
                HksObject* p = top - 2;
                p[0] = p[1];
                p[1] = p[2];
                s->m_apistack.top = top - 1;
            }
            createUnpersistReference();
            unpersistNext();
            {
                lua_State* s = m_state;
                const HksObject* o = s->m_apistack.top - 1;
                if (o >= s->m_apistack.base && (o->t & 0xf) == 0)
                {
                    m_state->m_apistack.top -= 1;
                    lua_State* s2 = m_state;
                    HksObject* top = s2->m_apistack.top;
                    *top = s2->globals;
                    s2->m_apistack.top = top + 1;
                }
            }
            {
                lua_State* s = m_state;
                HksObject* top = s->m_apistack.top;
                if (top - 2 >= s->m_apistack.base)
                    hks_obj_setfenv(s, top - 2, top - 1);
                s->m_apistack.top -= 1;
            }
            HksClosure* func = m_state->m_apistack.top[-1].v.closure;
            int nups = readValue<int>();
            for (int i = 0; i < nups; i++)
                unpersistUpValue(func, i, 0);
        }
    }
}
}   // namespace ns_hkbInternal_hks_Serializer_unpersistFunction

// @f4 0x141a32d30  Havok/script/vm/virtualmachine/serialization/Serializer.cpp:300
namespace ns_hkbInternal_hks_Serializer_unpersistUserdata {
namespace hkbInternal {

struct HksObject { uint64_t type; uint64_t value; };

struct lua_State
{
    char pad[0x48];
    HksObject* top;             // 0x48
    HksObject* stack;           // 0x50
};

void* hksi_lua_newuserdata(lua_State* L, uint64_t size);
int hks_obj_setmetatable(lua_State* L, const HksObject* obj, const HksObject* metatable);

namespace hks {

class Serializer
{
public:
    void unpersistUserdata();

private:
    void read(void* dest, uint64_t size);
    void unpersistNext();
    void createUnpersistReference();

    lua_State* m_state;         // 0x00
    void* m_reader;             // 0x08
    void* m_writer;             // 0x10
    void* m_readerData;         // 0x18
    void* m_writerData;         // 0x20
    uint64_t m_reference;       // 0x28
    const char* m_buffer;       // 0x30
    uint64_t m_bufferSize;      // 0x38
    uint64_t m_bufferPos;       // 0x40
};

// src: PC_PDB_2019 0x141a32d30
void Serializer::unpersistUserdata()
{
    uint64_t size;
    if (m_bufferPos + sizeof(size) <= m_bufferSize)
    {
        uint64_t pos = m_bufferPos;
        m_bufferPos += sizeof(size);
        size = *(const uint64_t*)(m_buffer + pos);
    }
    else
    {
        uint64_t tmp;
        read(&tmp, sizeof(tmp));
        size = tmp;
    }
    void* data = hksi_lua_newuserdata(m_state, size);
    createUnpersistReference();
    read(data, size);
    unpersistNext();
    lua_State* L = m_state;
    HksObject* top = L->top;
    if (top - 2 >= L->stack)
    {
        hks_obj_setmetatable(L, top - 2, top - 1);
        L->top -= 1;
    }
}

}
}
}   // namespace ns_hkbInternal_hks_Serializer_unpersistUserdata

// @f4 0x141a32de0  Havok/script/vm/virtualmachine/serialization/Serializer.cpp:413
namespace ns_hkbInternal_hks_Serializer_unpersistThread {
namespace hkbInternal
{
    struct lua_State;

    struct HksObject
    {
        unsigned int t;
        void* v;
    };

    struct hksInstruction
    {
        unsigned int code;
    };

    lua_State* hksi_lua_newthread(lua_State* s);
    const char* hks_obj_tolstring(lua_State* s, HksObject* obj, size_t* len);
    void hksi_hks_setname(lua_State* s, const char* name);
    void hksi_luaL_checkstack(lua_State* s, int size, const char* msg);

    namespace hks
    {
        enum
        {
            TLIGHTUSERDATA = 2,
            TUSERDATA = 7,
            TYPE_MASK = 0xf
        };

        struct Method
        {
            uint8_t pad00[0x20];
            const hksInstruction* m_code;
        };

        struct HksClosure
        {
            uint8_t pad00[0x10];
            Method* m_method;
        };

        class UpValue
        {
        public:
            uint8_t pad00[0x20];
            HksObject* m_storage;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
            HksObject* alloc_top;
            HksObject* bottom;
        };

        class CallStack
        {
        public:
            struct ActivationRecord
            {
                HksObject* m_base;
                const hksInstruction* m_returnAddress;
                short m_tailCallDepth;
                short m_numVarargs;
                int m_numExpectedReturns;
            };

            void growApiStack(lua_State* s, int newSize);
            HksClosure* getLuaFunction(lua_State* s, int level);

            ActivationRecord* push(lua_State* s)
            {
                ActivationRecord* record = m_current + 1;
                if (record == m_lastrecord)
                {
                    grow(s);
                    record = m_current + 1;
                }
                m_current = record;
                return record;
            }

        private:
            void grow(lua_State* s);

            ActivationRecord* m_records;
            ActivationRecord* m_lastrecord;
            ActivationRecord* m_current;
            const hksInstruction* m_current_lua_pc;
            const hksInstruction* m_hook_return_addr;
            int m_hook_level;
        };
    }

    struct lua_State
    {
        uint8_t pad00[0x10];
        void* m_global;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
        uint8_t pad68[0x98 - 0x68];
        int m_field98;
        uint8_t pad9c[0xc0 - 0x9c];
        int m_fieldc0;
        int m_fieldc4;
    };

    namespace hks
    {
        // The data of the userdata on top of the stack, or null.
        inline void* ToUserData(lua_State* s)
        {
            HksObject* object = s->m_apistack.top - 1;
            if (object < s->m_apistack.base)
                return 0;
            unsigned int type = object->t & TYPE_MASK;
            if (type == TUSERDATA)
                return static_cast<char*>(object->v) + 0x20;
            if (type == TLIGHTUSERDATA)
                return object->v;
            return 0;
        }

        class Serializer
        {
        public:
            void unpersistThread();

        private:
            void createUnpersistReference();
            void unpersistNext();
            UpValue* unpersistUpValue(HksClosure* closure, int index, lua_State* thread);
            void read(void* buffer, size_t size);

            template <class T>
            T readValue()
            {
                size_t position = m_bufferPos;
                size_t next = position + sizeof(T);
                if (next <= m_bufferSize)
                {
                    m_bufferPos = next;
                    return *reinterpret_cast<const T*>(m_buffer + position);
                }
                T value;
                read(&value, sizeof(T));
                return value;
            }

            template <class T>
            void skip()
            {
                size_t next = m_bufferPos + sizeof(T);
                if (next <= m_bufferSize)
                {
                    m_bufferPos = next;
                    return;
                }
                T value;
                read(&value, sizeof(T));
            }

            lua_State* m_state;
            void* m_reader;
            void* m_writer;
            void* m_readerData;
            void* m_writerData;
            size_t m_reference;
            const char* m_buffer;
            size_t m_bufferSize;
            size_t m_bufferPos;
        };
    }
}

// src: PC_PDB_2019 0x141a32de0
// Restores a coroutine: its name, status, stack values, call frames and open upvalues.
void hkbInternal::hks::Serializer::unpersistThread()
{
    lua_State* thread = hksi_lua_newthread(m_state);
    createUnpersistReference();

    unpersistNext();
    HksObject* name = m_state->m_apistack.top - 1;
    hksi_hks_setname(thread, name < m_state->m_apistack.base ? 0 : hks_obj_tolstring(m_state, name, 0));
    --m_state->m_apistack.top;

    read(&thread->m_fieldc0, sizeof(int));
    read(&thread->m_fieldc4, sizeof(int));
    read(&thread->m_field98, sizeof(int));

    // The stack values, moved over to the thread.
    size_t numValues = readValue<size_t>();
    hksi_luaL_checkstack(m_state, static_cast<int>(numValues), 0);
    for (size_t i = 0; i < numValues; ++i)
        unpersistNext();
    int count = static_cast<int>(numValues);
    if (count > 0 && thread->m_apistack.top + count > thread->m_apistack.alloc_top)
        thread->m_callStack.growApiStack(thread, count);
    lua_State* from = m_state;
    if (from != thread)
    {
        HksObject* source = from->m_apistack.top - count;
        HksObject* destination = thread->m_apistack.top;
        for (__int64 i = count; i; --i)
            *destination++ = *source++;
        thread->m_apistack.top += count;
        from->m_apistack.top -= count;
    }
    thread->m_apistack.base = thread->m_apistack.top - readValue<int>();

    // The call frames.
    int numRecords = readValue<int>();
    for (int i = 0; i < numRecords; ++i)
    {
        CallStack::ActivationRecord* record = thread->m_callStack.push(thread);
        int baseIndex = readValue<int>();
        int pcIndex = readValue<int>();
        read(&record->m_tailCallDepth, sizeof(short));
        read(&record->m_numVarargs, sizeof(short));
        read(&record->m_numExpectedReturns, sizeof(int));
        record->m_base = thread->m_apistack.bottom + baseIndex;
        if (pcIndex == -1)
            record->m_returnAddress = 0;
        else
            record->m_returnAddress =
                thread->m_callStack.getLuaFunction(thread, i - 1)->m_method->m_code + pcIndex;
    }
    skip<int>();

    // The open upvalues.
    int numUpValues = readValue<int>();
    for (int i = 0; i < numUpValues; ++i)
    {
        UpValue* upValue = unpersistUpValue(0, 0, thread);
        unpersistNext();
        size_t offset = reinterpret_cast<size_t>(ToUserData(m_state));
        upValue->m_storage = thread->m_apistack.bottom + offset;
        --m_state->m_apistack.top;
    }
    skip<int>();
}
}   // namespace ns_hkbInternal_hks_Serializer_unpersistThread

// @f4 0x141a33220  Havok/script/vm/virtualmachine/serialization/Serializer.cpp:28
namespace ns_hkbInternal_hks_Serializer_unpersistReference {
namespace hkbInternal
{
	struct HksObject { uint64_t t; uint64_t v; };

	struct lua_State
	{
		uint8_t unk00[0x48];
		HksObject* m_top;       // 48
		struct Global { uint8_t unk00[0x10]; HksObject m_registry; }* m_global;  // 50
	};

	void hks_obj_rawgeti(lua_State* s, const HksObject* t, int n, HksObject* res);

	namespace hks
	{
		class Serializer
		{
		public:
			void unpersistReference();
		private:
			void read(void* dst, size_t size);
			template <class T> T read()
			{
				T value;
				size_t newPos = m_pos + sizeof(T);
				if (newPos <= m_size) {
					size_t pos = m_pos;
					m_pos = newPos;
					value = *reinterpret_cast<const T*>(m_buffer + pos);
				} else {
					read(&value, sizeof(T));
				}
				return value;
			}

			lua_State* m_state;     // 00
			uint8_t unk08[0x28];
			const char* m_buffer;   // 30
			size_t m_size;          // 38
			size_t m_pos;           // 40
		};

		// src: PC_PDB_2019 0x141a33220
		void Serializer::unpersistReference()
		{
			int ref = static_cast<int>(read<int64_t>());
			lua_State* s = m_state;
			HksObject* top = s->m_top;
			hks_obj_rawgeti(s, &s->m_global->m_registry, ref, top);
			s->m_top = top + 1;
		}
	}
}
}   // namespace ns_hkbInternal_hks_Serializer_unpersistReference

// @f4 0x141a332a0  Havok/script/vm/virtualmachine/serialization/Serializer.cpp:340
#pragma push_macro("hksi_lua_pop")
namespace ns_hkbInternal_hks_Serializer_unpersistUpValue {
namespace hkbInternal {
struct lua_State;
struct HksObject {
  unsigned t;
  union {
    void *pointer;
    size_t integer;
  } v;
};
namespace hks {
class GenericChunkHeader {
public:
  size_t mark, gcLink;
};
class UpValue : public GenericChunkHeader {
public:
  HksObject m_storage;
  HksObject *loc;
  UpValue *m_next;
};
struct UserData {
  char header[32];
  char m_data[8];
};
struct HksClosure : public GenericChunkHeader {
  char closureData[0x28];
  UpValue *m_upvalues[1];
};
struct GarbageCollector {
  char collectionSettings[0x60];
  int m_phase;
  void writeBarrier(const GenericChunkHeader *, const HksObject *);
};
struct GlobalState {
  char memory[0x58];
  GarbageCollector collector;
};
} // namespace hks
struct lua_State : public hks::GenericChunkHeader {
  hks::GlobalState *m_global;
  char callStack[0x30];
  HksObject *top, *base, *allocTop, *bottom;
  hks::UpValue *pending;
};
extern void hksi_luaL_checkstack(lua_State *, int, const char *);
extern int hksi_luaL_error(lua_State *, const char *, ...);
inline void hksi_lua_settop(lua_State *L, int idx) {
  if (idx >= 0) {
    while (L->top < L->base + idx) {
      L->top->t = 0;
      ++L->top;
    }
    L->top = L->base + idx;
  } else {
    L->top += idx + 1;
  }
}
#define hksi_lua_pop(L, n) hksi_lua_settop((L), -(n) - 1)
inline void *hksi_lua_touserdata(lua_State *L, int idx) {
  HksObject *o = L->top + idx;
  if (o >= L->base) {
    if ((o->t & 15) == 7)
      return static_cast<hks::UserData *>(o->v.pointer)->m_data;
    if ((o->t & 15) == 2)
      return o->v.pointer;
  }
  return 0;
}
namespace hks {
enum AllocTypes {};
extern void *getMemoryNoSweep(lua_State *, size_t, AllocTypes);
class Serializer {
  lua_State *m_state;
  void *m_reader;
  void *m_writer;
  void *m_readerData;
  void *m_writerData;
  size_t m_reference;
  char *m_buffer;
  size_t m_bufferSize, m_bufferPos;
  void read(void *, size_t);
  void createUnpersistReference();
  void unpersistNext();
  void unpersistReference();
  UpValue *unpersistUpValue(HksClosure *, int, lua_State *);
  int readTag() {
    if (m_bufferPos + sizeof(int) <= m_bufferSize) {
      size_t pos = m_bufferPos;
      m_bufferPos += sizeof(int);
      return *reinterpret_cast<int *>(m_buffer + pos);
    }
    int tag;
    read(&tag, sizeof(tag));
    return tag;
  }
};
// src: PC_PDB_2019 0x141a332a0
UpValue *Serializer::unpersistUpValue(HksClosure *cl, int upvalueIndex,
                                      lua_State *L) {
  hksi_luaL_checkstack(m_state, 4, 0);
  const int tag = readTag();
  UpValue *up = 0;
  switch (tag) {
  case 18: {
    up = static_cast<UpValue *>(
        getMemoryNoSweep(m_state, sizeof(UpValue), static_cast<AllocTypes>(18)));
    up->m_storage.t = 0;
    up->loc = &up->m_storage;
    up->m_next = 0;
    if (m_state->m_global->collector.m_phase == 1)
      up->mark |= 1;
    if (cl)
      cl->m_upvalues[upvalueIndex] = up;
    if (L) {
      up->m_next = L->pending;
      L->pending = up;
    }
    lua_State *state = m_state;
    HksObject *slot = state->top;
    slot->v.pointer = up;
    slot->t = 2;
    state->top = slot + 1;
    createUnpersistReference();
    --m_state->top;
    unpersistNext();
    HksObject value = m_state->top[-1];
    --m_state->top;
    up->m_storage = value;
    GarbageCollector &gc = m_state->m_global->collector;
    if (gc.m_phase == 1)
      gc.writeBarrier(up, &up->m_storage);
    break;
  }
  case 14: {
    unpersistReference();
    up = static_cast<UpValue *>(hksi_lua_touserdata(m_state, -1));
    hksi_lua_pop(m_state, 1);
    if (cl) {
      cl->m_upvalues[upvalueIndex] = up;
      GarbageCollector &gc = m_state->m_global->collector;
      if (gc.m_phase == 1)
        gc.writeBarrier(cl, up->loc);
    }
    if (L) {
      up->m_next = L->pending;
      L->pending = up;
      GarbageCollector &gc = m_state->m_global->collector;
      if (gc.m_phase == 1)
        gc.writeBarrier(L, up->loc);
    }
    break;
  }
  default:
    hksi_luaL_error(m_state, "Error parsing file - unexpected tag - %d", tag);
    break;
  }
  return up;
}
} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_Serializer_unpersistUpValue
#pragma pop_macro("hksi_lua_pop")

// @f4 0x141a334c0  Havok/script/vm/virtualmachine/serialization/Serializer.cpp:927
#pragma push_macro("LUA_ENVIRONINDEX")
#pragma push_macro("LUA_GLOBALSINDEX")
#pragma push_macro("LUA_REGISTRYINDEX")
namespace ns_hkbInternal_hks_Serializer_persistTop {
namespace hkbInternal
{
struct hksInstruction;

struct HksClosure;

union HksValue
{
    void* pUnknown00; // meaning unknown
    HksClosure* closure; // meaning guessed
    int iUnknown00; // boolean value, meaning guessed
};

struct HksObject
{
    unsigned t;
    HksValue v;
};

namespace hks
{
class GenericChunkHeader
{
    uintptr_t uiUnknown00; // meaning unknown
};
class ChunkHeader : public GenericChunkHeader
{
    ChunkHeader* m_next;
};
struct HksGlobal
{
    char cUnknown000[0x1c8]; // meaning unknown
    HksObject registry; // meaning guessed
};
class CallStack
{
    struct ActivationRecord;
    ActivationRecord* pUnknown00; // meaning unknown
    ActivationRecord* pUnknown08; // meaning unknown
    ActivationRecord* pUnknown10; // meaning unknown
    const hksInstruction* pUnknown18; // meaning unknown
    const hksInstruction* pUnknown20; // meaning unknown
    int iUnknown28; // meaning unknown
};
struct ApiStack
{
    HksObject* pUnknown00; // top, meaning guessed
    HksObject* pUnknown08; // base, meaning guessed
    HksObject* pUnknown10; // allocated end, meaning guessed
};
}

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
    void* pUnknown60; // meaning unknown
    void* pUnknown68; // meaning unknown
    HksObject globals; // meaning guessed
    HksObject environment; // scratch for the environment pseudo-index, meaning guessed
};

struct HksClosure : hks::ChunkHeader
{
    void* pUnknown10; // meaning unknown
    void* pUnknown18; // environment table, meaning guessed
    void* pUnknown20; // meaning unknown
    void* pUnknown28; // meaning unknown
    HksObject upvalues[1]; // meaning guessed
};

#define LUA_REGISTRYINDEX (-10000)
#define LUA_ENVIRONINDEX (-10001)
#define LUA_GLOBALSINDEX (-10002)

void hksi_luaL_checkstack(lua_State*, int, const char*);
HksObject hks_obj_gettable(lua_State*, HksObject, const HksObject*);
int hksi_luaL_getmetafield(lua_State*, int, const char*);
const char* hksi_lua_typename(lua_State*, int);
int hksi_luaL_error(lua_State*, const char*, ...);
void hksi_lua_call(lua_State*, int, int);

extern "C" const char str_Error_saving_s_it_has_a_false_persist_va[];

// @f4-second-body 0x141a540c0
inline int hksi_lua_type(lua_State* s, int index)
{
    const HksObject* o;
    if (index > LUA_REGISTRYINDEX)
    {
        if (index > 0)
        {
            o = s->m_apistack.pUnknown08 + index - 1;
            if (o >= s->m_apistack.pUnknown00)
                return -1;
        }
        else if (index < 0)
        {
            o = s->m_apistack.pUnknown00 + index;
            if (o < s->m_apistack.pUnknown08)
                return -1;
        }
        else
            return -1;
    }
    else if (index == LUA_REGISTRYINDEX)
        o = &s->m_global->registry;
    else if (index == LUA_GLOBALSINDEX)
        o = &s->globals;
    else if (index == LUA_ENVIRONINDEX)
    {
        o = &s->environment;
        s->environment.t = 5;
        s->environment.v.pUnknown00 = s->m_apistack.pUnknown08[-1].v.closure->pUnknown18;
    }
    else
        o = &s->m_apistack.pUnknown08[-1].v.closure->upvalues[LUA_GLOBALSINDEX - index - 1];
    int type = 6;
    int tag = o->t & 15;
    if ((unsigned)(tag - 9) > 1)
        type = tag;
    return type;
}

// @f4-second-body 0x141a51a30
inline int hksi_lua_isboolean(lua_State* s, int index)
{
    const HksObject* o;
    if (index > LUA_REGISTRYINDEX)
    {
        if (index > 0)
        {
            o = s->m_apistack.pUnknown08 + index - 1;
            if (o >= s->m_apistack.pUnknown00)
                return 0;
        }
        else if (index < 0)
        {
            o = s->m_apistack.pUnknown00 + index;
            if (o < s->m_apistack.pUnknown08)
                return 0;
        }
        else
            return 0;
    }
    else if (index == LUA_REGISTRYINDEX)
        o = &s->m_global->registry;
    else if (index == LUA_GLOBALSINDEX)
        o = &s->globals;
    else if (index == LUA_ENVIRONINDEX)
    {
        o = &s->environment;
        s->environment.t = 5;
        s->environment.v.pUnknown00 = s->m_apistack.pUnknown08[-1].v.closure->pUnknown18;
    }
    else
        o = &s->m_apistack.pUnknown08[-1].v.closure->upvalues[LUA_GLOBALSINDEX - index - 1];
    return (unsigned char)(o->t & 15) == 1;
}

// @f4-second-body 0x141a51c10
inline int hksi_lua_isfunction(lua_State* s, int index)
{
    const HksObject* o;
    if (index > LUA_REGISTRYINDEX)
    {
        if (index > 0)
        {
            o = s->m_apistack.pUnknown08 + index - 1;
            if (o >= s->m_apistack.pUnknown00)
                return 0;
        }
        else if (index < 0)
        {
            o = s->m_apistack.pUnknown00 + index;
            if (o < s->m_apistack.pUnknown08)
                return 0;
        }
        else
            return 0;
    }
    else if (index == LUA_REGISTRYINDEX)
        o = &s->m_global->registry;
    else if (index == LUA_GLOBALSINDEX)
        o = &s->globals;
    else if (index == LUA_ENVIRONINDEX)
    {
        o = &s->environment;
        s->environment.t = 5;
        s->environment.v.pUnknown00 = s->m_apistack.pUnknown08[-1].v.closure->pUnknown18;
    }
    else
        o = &s->m_apistack.pUnknown08[-1].v.closure->upvalues[LUA_GLOBALSINDEX - index - 1];
    if ((unsigned)((o->t & 15) - 9) > 1)
        return 0;
    return 1;
}

// @f4-second-body 0x141a53a50
inline int hksi_lua_toboolean(lua_State* s, int index)
{
    const HksObject* o;
    if (index > LUA_REGISTRYINDEX)
    {
        if (index > 0)
        {
            o = s->m_apistack.pUnknown08 + index - 1;
            if (o >= s->m_apistack.pUnknown00)
                return 0;
        }
        else if (index < 0)
        {
            o = s->m_apistack.pUnknown00 + index;
            if (o < s->m_apistack.pUnknown08)
                return 0;
        }
        else
            return 0;
    }
    else if (index == LUA_REGISTRYINDEX)
        o = &s->m_global->registry;
    else if (index == LUA_GLOBALSINDEX)
        o = &s->globals;
    else if (index == LUA_ENVIRONINDEX)
    {
        o = &s->environment;
        s->environment.t = 5;
        s->environment.v.pUnknown00 = s->m_apistack.pUnknown08[-1].v.closure->pUnknown18;
    }
    else
        o = &s->m_apistack.pUnknown08[-1].v.closure->upvalues[LUA_GLOBALSINDEX - index - 1];
    unsigned tag = o->t & 15;
    if (tag == 0)
        return 0;
    if (tag == 1 && o->v.iUnknown00 == 0)
        return 0;
    return 1;
}

// @f4-second-body 0x141a52cf0
inline void hksi_lua_pushvalue(lua_State* s, int index)
{
    const HksObject* o;
    if (index > LUA_REGISTRYINDEX)
    {
        if (index > 0)
            o = s->m_apistack.pUnknown08 + index - 1;
        else
            o = s->m_apistack.pUnknown00 + index;
    }
    else if (index == LUA_REGISTRYINDEX)
        o = &s->m_global->registry;
    else if (index == LUA_GLOBALSINDEX)
        o = &s->globals;
    else if (index == LUA_ENVIRONINDEX)
    {
        o = &s->environment;
        s->environment.t = 5;
        s->environment.v.pUnknown00 = s->m_apistack.pUnknown08[-1].v.closure->pUnknown18;
    }
    else
        o = &s->m_apistack.pUnknown08[-1].v.closure->upvalues[LUA_GLOBALSINDEX - index - 1];
    HksObject* top = s->m_apistack.pUnknown00;
    *top = *o;
    s->m_apistack.pUnknown00 = top + 1;
}

// @f4-second-body 0x141a518c0
inline void hksi_lua_gettable(lua_State* s, int index)
{
    const HksObject* o;
    if (index > LUA_REGISTRYINDEX)
    {
        if (index > 0)
            o = s->m_apistack.pUnknown08 + index - 1;
        else
            o = s->m_apistack.pUnknown00 + index;
    }
    else if (index == LUA_REGISTRYINDEX)
        o = &s->m_global->registry;
    else if (index == LUA_GLOBALSINDEX)
        o = &s->globals;
    else if (index == LUA_ENVIRONINDEX)
    {
        o = &s->environment;
        s->environment.t = 5;
        s->environment.v.pUnknown00 = s->m_apistack.pUnknown08[-1].v.closure->pUnknown18;
    }
    else
        o = &s->m_apistack.pUnknown08[-1].v.closure->upvalues[LUA_GLOBALSINDEX - index - 1];
    s->m_apistack.pUnknown00[-1] = hks_obj_gettable(s, *o, s->m_apistack.pUnknown00 - 1);
}

// @f4-second-body 0x141a51e00
inline int hksi_lua_isnil(lua_State* s, int index)
{
    const HksObject* o;
    if (index > LUA_REGISTRYINDEX)
    {
        if (index > 0)
        {
            o = s->m_apistack.pUnknown08 + index - 1;
            if (o >= s->m_apistack.pUnknown00)
                return 0;
        }
        else if (index < 0)
        {
            o = s->m_apistack.pUnknown00 + index;
            if (o < s->m_apistack.pUnknown08)
                return 0;
        }
        else
            return 0;
    }
    else if (index == LUA_REGISTRYINDEX)
        o = &s->m_global->registry;
    else if (index == LUA_GLOBALSINDEX)
        o = &s->globals;
    else if (index == LUA_ENVIRONINDEX)
    {
        o = &s->environment;
        s->environment.t = 5;
        s->environment.v.pUnknown00 = s->m_apistack.pUnknown08[-1].v.closure->pUnknown18;
    }
    else
        o = &s->m_apistack.pUnknown08[-1].v.closure->upvalues[LUA_GLOBALSINDEX - index - 1];
    if (o->t & 15)
        return 0;
    return 1;
}

// @f4-second-body 0x141a526e0
inline void hksi_lua_pop(lua_State* s, int count)
{
    s->m_apistack.pUnknown00 -= count;
}

namespace hks
{
typedef unsigned __int64 function(lua_State*, void*, void*, unsigned __int64);

class Serializer
{
    void persistTop();

    lua_State* m_state;
    function* m_reader;
    function* m_writer;
    void* m_readerData;
    void* m_writerData;
    unsigned __int64 m_reference;
    const char* m_buffer;
    unsigned __int64 m_bufferSize;
    unsigned __int64 m_bufferPos;

    void write(const void*, unsigned __int64);
    void persistBoolean();
    void persistLightUserData();
    void persistNumber();
    void persistString();
    void persistTable();
    void persistFunction();
    void persistUserdata();
    void persistThread();
    void persistReference(unsigned __int64);
    unsigned __int64 getReference() const;
    void createPersistReference();
};

// src: PC_PDB_2019 0x141a334c0
void Serializer::persistTop()
{
    hksi_luaL_checkstack(m_state, 4, nullptr);
    unsigned __int64 reference = getReference();
    if (reference)
    {
        persistReference(reference);
        return;
    }

    hksi_lua_pushvalue(m_state, -1);
    hksi_lua_gettable(m_state, 1);
    if (hksi_lua_isnil(m_state, -1))
    {
        hksi_lua_pop(m_state, 1);
    }
    else
    {
        int tag = 15;
        write(&tag, 4);
        persistTop();
        hksi_lua_pop(m_state, 1);
        return;
    }

    if (hksi_luaL_getmetafield(m_state, -1, "__persist"))
    {
        int isBoolean = hksi_lua_isboolean(m_state, -1);
        if (isBoolean && !hksi_lua_toboolean(m_state, -1))
        {
            lua_State* state = m_state;
            hksi_luaL_error(state, str_Error_saving_s_it_has_a_false_persist_va, hksi_lua_typename(state, hksi_lua_type(state, -2)));
        }
        if (hksi_lua_isfunction(m_state, -1))
        {
            hksi_lua_pushvalue(m_state, -2);
            hksi_lua_call(m_state, 1, 1);
            int tag = 16;
            write(&tag, 4);
            persistTop();
            hksi_lua_pop(m_state, 1);
            tag = 17;
            write(&tag, 4);
            return;
        }
        if (!isBoolean)
        {
            lua_State* state = m_state;
            hksi_luaL_error(state, "Unexpected type (%s) for __persist value.",
                hksi_lua_typename(state, hksi_lua_type(state, -1)));
        }
        hksi_lua_pop(m_state, 1);
    }

    int type = hksi_lua_type(m_state, -1);
    write(&type, 4);

    switch (type)
    {
    case 0:
        return;
    case 1:
        persistBoolean();
        break;
    case 2:
        persistLightUserData();
        break;
    case 3:
        persistNumber();
        break;
    case 4:
        createPersistReference();
        persistString();
        break;
    case 5:
        createPersistReference();
        persistTable();
        break;
    case 6:
        persistFunction();
        break;
    case 7:
        createPersistReference();
        persistUserdata();
        break;
    case 8:
        createPersistReference();
        persistThread();
        break;
    }
}

}
}
}   // namespace ns_hkbInternal_hks_Serializer_persistTop
#pragma pop_macro("LUA_ENVIRONINDEX")
#pragma pop_macro("LUA_GLOBALSINDEX")
#pragma pop_macro("LUA_REGISTRYINDEX")

// @f4 0x141a33880  Havok/script/vm/virtualmachine/serialization/Serializer.cpp:674
namespace ns_hkbInternal_hks_Serializer_persistBoolean {
namespace hkbInternal
{
struct lua_State;

namespace hks
{
struct HksObject
{
    unsigned int taggedType;
    union
    {
        int boolean;
        void* pointer;
    } value;
};

class Serializer
{
    lua_State* state;
    void persistBoolean();
    void write(const void* data, size_t size);
};

inline int topAsBoolean(const lua_State* state)
{
    const unsigned char* lua = reinterpret_cast<const unsigned char*>(state);
    const HksObject* value = *reinterpret_cast<const HksObject* const*>(lua + 0x48) - 1;
    if (value < *reinterpret_cast<const HksObject* const*>(lua + 0x50))
        return 0;

    const unsigned int type = value->taggedType & 0xf;
    if (type == 0 || (type == 1 && value->value.boolean == 0))
        return 0;
    return 1;
}

// src: local symbol registry
void Serializer::persistBoolean()
{
    const int value = topAsBoolean(state);
    write(&value, sizeof(value));
}
}
}
}   // namespace ns_hkbInternal_hks_Serializer_persistBoolean

// @f4 0x141a338d0  Havok/script/vm/virtualmachine/serialization/Serializer.cpp:680
namespace ns_hkbInternal_hks_Serializer_persistLightUserData {
struct ScriptValue {
    uint32_t type;
    uint32_t unk04;
    void* payload;
};

struct lua_State {
    uint8_t unk00[0x48];
    void* stackTop;
    void* stackBase;
};

struct Serializer {
    lua_State* m_state;
    void persistLightUserData();
};

void hkbInternal_hks_Serializer_write(Serializer* context, void** value, uint32_t size);

void Serializer::persistLightUserData()
{
    lua_State* stack = m_state;
    ScriptValue* value = (ScriptValue*)((uint8_t*)stack->stackTop - 0x10);
    void* result;

    if (value >= stack->stackBase) {
        uint32_t type = value->type & 0xf;
        if (type == 7)
            result = (uint8_t*)value->payload + 0x20;
        else if (type == 2)
            result = value->payload;
        else
            result = 0;
    } else {
        result = 0;
    }

    void* local = result;
    hkbInternal_hks_Serializer_write(this, &local, 8);
}
}   // namespace ns_hkbInternal_hks_Serializer_persistLightUserData

// @f4 0x141a33930  Havok/script/vm/virtualmachine/serialization/Serializer.cpp:686
namespace ns_hkbInternal_hks_Serializer_persistNumber {
struct ScriptContext;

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
    uint64_t m_apistack_top;
    uint64_t m_apistack_base;
};

struct Serializer
{
    lua_State* inner;
    void persistNumber();
};

float hkbInternal_hks_obj_tonumber(lua_State* inner, uint64_t value);
void hkbInternal_hks_Serializer_write(ScriptContext*,void**,uint32_t);

void Serializer::persistNumber()
{
    lua_State* inner = this->inner;
    uint64_t adjusted = inner->m_apistack_top - 0x10;
    float value;
    if (adjusted < inner->m_apistack_base)
        value = 0.0f;
    else
        value = hkbInternal_hks_obj_tonumber(inner, adjusted);
    hkbInternal_hks_Serializer_write((ScriptContext*)this, (void**)&value, 4);
}
}   // namespace ns_hkbInternal_hks_Serializer_persistNumber

// @f4 0x141a33980  Havok/script/vm/virtualmachine/serialization/Serializer.cpp:711
namespace ns_hkbInternal_hks_Serializer_persistString {
namespace hkbInternal {

struct HksObject {
    uint32_t t;
    uint32_t pad04;
    void* value;
};

struct lua_State {
    uint8_t pad00[0x48];
    HksObject* top;
    HksObject* base;
};

const char* hks_obj_tolstring(lua_State* L, HksObject* obj, unsigned __int64* len);

namespace hks {

class Serializer {
public:
    void persistString();

private:
    void write(const void* data, unsigned __int64 size);

    lua_State* m_state;
};

// src: PC_PDB_2019 0x141a33980
void Serializer::persistString() {
    unsigned __int64 length;
    const char* string;
    HksObject* top = m_state->top - 1;
    if (top < m_state->base) {
        string = 0;
    } else {
        string = hks_obj_tolstring(m_state, top, &length);
    }
    write(&length, sizeof(length));
    write(string, length);
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_Serializer_persistString

// @f4 0x141a339f0  Havok/script/vm/virtualmachine/serialization/Serializer.cpp:719
namespace ns_hkbInternal_hks_Serializer_persistTable {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?persistTable@Serializer@hks@hkbInternal@@AEAAXXZ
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
	enum HksBytecodeEndianness {};
}
namespace hkbInternal {
	enum HksBytecodeSharingMode {};
}
namespace hkbInternal {
	enum HksError {};
}
namespace hkbInternal { namespace hks {
	class Serializer
	{
	public:
	private:
		void persistTable();
		void write(void const * source, unsigned __int64 numBytes);
		void persistTop();
	public:
		hkbInternal::lua_State* m_state;
		void* m_reader;
		void* m_writer;
		void* m_readerData;
		void* m_writerData;
		unsigned __int64 m_reference;
		const char* m_buffer;
		unsigned __int64 m_bufferSize;
		unsigned __int64 m_bufferPos;
	};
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
namespace hkbInternal { namespace hks {
	struct HashTable : public hkbInternal::hks::ChunkHeader
	{
		class Node;
		hkbInternal::hks::Metatable* m_meta;
		unsigned int m_version;
		unsigned int m_mask;
		hkbInternal::hks::HashTable::Node* m_hashPart;
		hkbInternal::HksObject* m_arrayPart;
		unsigned int m_arraySize;
		hkbInternal::hks::HashTable::Node* m_freeNode;
		hkbInternal::hks::HashTable::Node* m_lastNode;
	};
}}
namespace hkbInternal {
	int hks_obj_getmetatable(hkbInternal::lua_State * s, hkbInternal::HksObject const * obj, hkbInternal::HksObject * ret);
}
namespace hkbInternal {
	void hks_obj_next(hkbInternal::lua_State * s, hkbInternal::HksObject const * tbl, hkbInternal::HksObject * key, hkbInternal::HksObject * retval);
}
inline int hksApiNext(hkbInternal::lua_State* s)
{
    hkbInternal::HksObject* p = s->m_apistack.top;
    hkbInternal::hks_obj_next(s, p - 2, p - 1, p);
    s->m_apistack.top = p + 1;
    if ((p[-1].t & 0xf) == 0)
    {
        s->m_apistack.top -= 2;
        return 0;
    }
    return 1;
}
void hkbInternal::hks::Serializer::persistTable()
{
    using namespace hkbInternal;
    hks::HashTable* tbl = m_state->m_apistack.top[-1].v.table;
    unsigned __int64 hashSize = tbl->m_mask + 1;
    unsigned __int64 arraySize = tbl->m_arraySize;
    write(&hashSize, 8);
    write(&arraySize, 8);
    lua_State* t = m_state;
    HksObject* top = t->m_apistack.top;
    if (top - 1 >= t->m_apistack.base && hks_obj_getmetatable(t, top - 1, top))
    {
        t->m_apistack.top = top + 1;
    }
    else
    {
        lua_State* u = m_state;
        HksObject* q = u->m_apistack.top;
        q->t = 0;
        u->m_apistack.top = q + 1;
    }
    persistTop();
    m_state->m_apistack.top -= 1;
    {
        lua_State* u = m_state;
        HksObject* q = u->m_apistack.top;
        q->t = 0;
        u->m_apistack.top = q + 1;
    }
    while (hksApiNext(m_state))
    {
        lua_State* u = m_state;
        HksObject* q = u->m_apistack.top;
        *q = q[-2];
        u->m_apistack.top = q + 1;
        persistTop();
        m_state->m_apistack.top -= 1;
        persistTop();
        m_state->m_apistack.top -= 1;
    }
    {
        lua_State* u = m_state;
        HksObject* q = u->m_apistack.top;
        q->t = 0;
        u->m_apistack.top = q + 1;
    }
    persistTop();
    m_state->m_apistack.top -= 1;
}
}   // namespace ns_hkbInternal_hks_Serializer_persistTable

// @f4 0x141a33b60  Havok/script/vm/virtualmachine/serialization/Serializer.cpp:760
namespace ns_hkbInternal_hks_Serializer_persistMethod {
struct LuaFunction {
    void* unk00;
    void* unk08;
    void* unk10;
};

struct HksObject {
    uint32_t type;
    uint32_t unk04;
    void* value;
};

struct lua_State {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    HksObject* stackTop;
};

struct Serializer {
    lua_State* state;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void persistMethod();
};

extern const char str_Error_saving_lua_function[];

void* hkbInternal_hks_Serializer_getReference(Serializer* context, LuaFunction* function,
                    HksObject* slot, lua_State* state);
void hkbInternal_hks_Serializer_persistReference(Serializer* context, void* result);
void hkbInternal_hks_Serializer_createPersistReference(Serializer* context);
void hkbInternal_hks_Serializer_write(Serializer* context, uint32_t* code, int count);
int hkbInternal_hksi_lua_dump(lua_State* state, void* first, void* second);
void hkbInternal_hksi_luaL_error(lua_State* state, const char* message);

void Serializer::persistMethod()
{
    lua_State* state = this->state;
    HksObject* slot = state->stackTop;
    LuaFunction* function = static_cast<LuaFunction*>(slot[-1].value);
    void* payload = function->unk10;
    slot->type = 2;
    slot->value = payload;
    state->stackTop = slot + 1;

    void* result = hkbInternal_hks_Serializer_getReference(this, function, slot, state);
    if (result != 0) {
        this->state->stackTop -= 1;
        hkbInternal_hks_Serializer_persistReference(this, result);
    } else {
        hkbInternal_hks_Serializer_createPersistReference(this);
        uint32_t tag;
        uint32_t* codePtr = &tag;
        this->state->stackTop -= 1;
        tag = 0x11;
        hkbInternal_hks_Serializer_write(this, codePtr, 4);
        if (hkbInternal_hksi_lua_dump(this->state, unk10, unk20) != 0)
            hkbInternal_hksi_luaL_error(this->state, str_Error_saving_lua_function);
    }
}
}   // namespace ns_hkbInternal_hks_Serializer_persistMethod

// @f4 0x141a33c10  Havok/script/vm/virtualmachine/serialization/Serializer.cpp:793
namespace ns_hkbInternal_hks_Serializer_persistFunction {
// hkbInternal::hks::Serializer::persistFunction
// src: PC_PDB_2019 0x141a33c10

namespace hkbInternal {

struct lua_State;
struct HksObject;
struct HksProto;
struct HksClosure;

int hksi_luaL_error(lua_State* state, const char* message, ...);
void hks_obj_getfenv(lua_State* state, const HksObject* object, HksObject* result);
int hks_obj_equal(lua_State* state, const HksObject* left, const HksObject* right);

namespace hks {

class UpValue;

class Serializer {
public:
    void persistFunction();

private:
    void persistMethod();
    void createPersistReference();
    void persistTop();
    void write(const void* data, unsigned long long size);
    void persistUpValue(UpValue* upvalue);

    lua_State* state;   // +0x00
};

}   // namespace hks
}   // namespace hkbInternal

extern "C" const char str_Cannot_save_a_C_function_The_function_ad[];

namespace hkbInternal {

struct HksProto {
    unsigned char pad00[0x10];
    unsigned short numUpvalues;   // +0x10
};

struct HksClosure {
    unsigned char pad00[0x10];
    HksProto* proto;              // +0x10
    unsigned char pad18[0x20];
    hks::UpValue* upvalues[1];    // +0x38
};

struct HksObject {
    unsigned int type;            // +0x00
    unsigned int pad04;           // +0x04
    union {
        void* pointer;
        HksClosure* function;
    } value;                      // +0x08
};

struct lua_State {
    unsigned char pad00[0x48];
    HksObject* top;               // +0x48
    HksObject* base;              // +0x50
    unsigned char pad58[0x18];
    HksObject global;             // +0x70
};

inline bool hksi_lua_iscfunction(lua_State* state)
{
    const HksObject* object = state->top - 1;
    return object >= state->base && (object->type & 0xf) == 0xa;
}

inline int hksi_lua_equal_global(lua_State* L)
{
    const HksObject* object = L->top - 1;
    if (object < L->base)
        return 0;
    return hks_obj_equal(L, object, &L->global);
}

inline void hksi_lua_pushnil(lua_State* L)
{
    HksObject* top = L->top;
    top->type = 0;
    L->top = top + 1;
}

namespace hks {

void Serializer::persistFunction()
{
    if (hksi_lua_iscfunction(state)) {
        HksClosure* closure = state->top[-1].value.function;
        hksi_luaL_error(state, str_Cannot_save_a_C_function_The_function_ad, closure->proto);
    }

    persistMethod();
    createPersistReference();

    {
        lua_State* L = state;
        HksObject* top = L->top;
        if (top - 1 < L->base)
            top->type = 0;
        else
            hks_obj_getfenv(L, top - 1, top);
        L->top = top + 1;
    }

    if (hksi_lua_equal_global(state)) {
        state->top--;
        hksi_lua_pushnil(state);
    }

    persistTop();

    state->top--;
    HksClosure* closure = state->top[-1].value.function;
    int count = closure->proto->numUpvalues;
    write(&count, 4);
    for (int i = 0; i < count; ++i)
        persistUpValue(closure->upvalues[i]);
}

}   // namespace hks
}   // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_Serializer_persistFunction

// @f4 0x141a33d50  Havok/script/vm/virtualmachine/serialization/Serializer.cpp:692
namespace ns_hkbInternal_hks_Serializer_persistUserdata {
namespace hkbInternal {

// src: PC_PDB_2019 hkbInternal::UserData (a full userdata: header, then the payload)
struct UserData {
    uint64_t header[4];
    uint8_t data[1];
};

// src: PC_PDB_2019 hkbInternal::HksObject (one 16-byte script stack slot: type tag, value)
struct HksObject {
    uint32_t t;
    uint32_t pad04;
    void* v;
};

// src: PC_PDB_2019 hkbInternal::lua_State (script state: the API stack top/base are what the serializer walks)
struct lua_State {
    uint64_t pad00[9];
    HksObject* top;
    HksObject* base;
};

uint64_t hks_obj_objlen(lua_State* state, const HksObject* obj);
int hks_obj_getmetatable(lua_State* state, const HksObject* obj, HksObject* out);

// Length of the object on top of the API stack (0 when the stack is empty).
static inline uint64_t hks_objlen_top(lua_State* state) {
    const HksObject* o = state->top - 1;
    if (o < state->base) {
        return 0;
    }
    return hks_obj_objlen(state, o);
}

// Payload of the object on top of the API stack: a full userdata yields its payload (after the
// 0x20-byte header), a light userdata its pointer, anything else or an empty stack yields null.
// Q14: the empty stack leaves through its own return, the type arms through the one local.
static inline void* hks_touserdata_top(lua_State* state) {
    const HksObject* o = state->top - 1;
    if (o < state->base) {
        return 0;
    }
    uint32_t type = o->t & 0xf;
    void* data;
    if (type == 7) {
        data = static_cast<UserData*>(o->v)->data;
    } else if (type == 2) {
        data = o->v;
    } else {
        data = 0;
    }
    return data;
}

// Pushes the metatable of the object on top of the API stack; 1 when there was one, else 0.
static inline int hks_getmetatable_top(lua_State* state) {
    HksObject* top = state->top;
    const HksObject* o = top - 1;
    if (o >= state->base && hks_obj_getmetatable(state, o, top)) {
        state->top = top + 1;
        return 1;
    }
    return 0;
}

static inline void hks_pushnil(lua_State* state) {
    HksObject* slot = state->top;
    slot->t = 0;
    state->top = slot + 1;
}

namespace hks {

// src: PC_PDB_2019 hkbInternal::hks::Serializer
class Serializer {
private:
    void write(const void* data, uint64_t size);
    void persistTop();
    void persistUserdata();

    lua_State* m_state;
    void* m_reader;
    void* m_writer;
    void* m_readerData;
    void* m_writerData;
    uint64_t m_reference;
    const char* m_buffer;
    uint64_t m_bufferSize;
    uint64_t m_bufferPos;
};

// src: PC_PDB_2019 0x141a33d50
void Serializer::persistUserdata() {
    uint64_t size = hks_objlen_top(m_state);
    void* data = hks_touserdata_top(m_state);
    write(&size, sizeof(size));
    write(data, size);
    // Q14: the metatable is asked for with the state loaded before the call, the nil is pushed
    // with the state read again after it.
    if (!hks_getmetatable_top(m_state)) {
        hks_pushnil(m_state);
    }
    persistTop();
    m_state->top--;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_Serializer_persistUserdata

// @f4 0x141a33e40  Havok/script/vm/virtualmachine/serialization/Serializer.cpp:832
#pragma push_macro("LUA_ENVIRONINDEX")
#pragma push_macro("LUA_GLOBALSINDEX")
#pragma push_macro("LUA_REGISTRYINDEX")
namespace ns_hkbInternal_hks_Serializer_persistThread {
namespace hkbInternal
{
struct lua_State;
namespace hks
{
struct HksClosure;
class UpValue;
}
enum HksError
{
    HKS_NO_ERROR = 0,
    LUA_ERRSYNTAX = -4,
    LUA_ERRFILE = -5,
    LUA_ERRRUN = -100,
    LUA_ERRMEM = -200,
    LUA_ERRERR = -300,
    HKS_THROWING_ERROR = -500,
    HKS_GC_YIELD = 1,
};
struct hksInstruction
{
    unsigned int uiUnknown00;
};
union HksValue
{
    void* ptr;
    lua_State* thread;
    hks::HksClosure* closure;
};
struct HksObject
{
    unsigned int t;
    HksValue v;
};

int hksi_luaL_error(lua_State*, const char*, ...);
const char* hksi_hks_getname(lua_State*);
void hksi_lua_pushlstring(lua_State*, const char*, size_t);

namespace hks
{
class InternString;
struct HashTable;
struct Method
{
    unsigned char unknown000[0x18];
    template <class T>
    struct Array
    {
        unsigned __int64 unknown000;
        T* m_data;
    };
    Array<const hksInstruction> instructions;
    unsigned char unknown028[0x20];
    void* m_debug;
};
class GenericChunkHeader
{
    unsigned __int64 m_flags;
};
class ChunkHeader : public GenericChunkHeader
{
    ChunkHeader* m_next;
};
struct HksClosure : public ChunkHeader
{
public:
    Method* m_method;
    HashTable* m_env;
    unsigned char m_mayHaveUpvalues;
    unsigned char unknown021[0x17];
    UpValue* m_upvalues[1];
};
class UpValue : public ChunkHeader
{
public:
    HksObject m_storage;
    HksObject* loc;
    UpValue* m_next;
};
struct HksGlobal
{
public:
    unsigned char unknown000[0x1c8];
    HksObject m_registry;
    unsigned char unknown1d8[0x5a8 - 0x1d8];
};
class CallStack
{
public:
    struct ActivationRecord
    {
        HksObject* m_base;
        const hksInstruction* m_returnAddress;
        short m_tailCallDepth;
        short m_numVarargs;
        int m_numExpectedReturns;
    };
    ActivationRecord* m_records;
    ActivationRecord* m_lastrecord;
    ActivationRecord* m_current;
    const hksInstruction* m_current_lua_pc;
    const hksInstruction* m_hook_return_addr;
    int m_hook_level;

    int getLevel() const { return static_cast<int>(m_current - m_records); }
    HksClosure* getLuaFunction(lua_State*, int) const; // hkbInternal::hks::CallStack::getLuaFunction
};
struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* alloc_top;
    HksObject* bottom;

    // Q14: model a counted pop using a local cursor. This updates the top once
    // and leaves the popped slots intact. Direct subtraction in the item loop
    // gives the same stack value but selects RAX instead of RCX twice.
    void pop(int count)
    {
        HksObject* cursor = top;
        for (int n = 0; n < count; ++n)
            --cursor;
        top = cursor;
    }
};
struct CallSite;

class Serializer
{
    lua_State* m_state;
    const char* (*m_reader)(lua_State*, void*, unsigned __int64*);
    int (*m_writer)(lua_State*, const void*, unsigned __int64, void*);
    void* m_readerData;
    void* m_writerData;
    unsigned __int64 m_reference;
    const char* m_buffer;
    unsigned __int64 m_bufferSize;
    unsigned __int64 m_bufferPos;

    void write(const void*, unsigned __int64);
    void persistTop();
    void persistUpValue(UpValue*);
    void persistThread();
};
}

struct lua_State : hks::ChunkHeader
{
    enum Status
    {
        NEW = 1,
        RUNNING = 2,
        YIELDED = 3,
        DEAD_ERROR = 4,
    };
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
    hks::UpValue* pending;
    HksObject globals;
    HksObject m_cEnv;
    hks::CallSite* m_callsites;
    int m_numberOfCCalls;
    void* m_context;
    hks::InternString* m_name;
    lua_State* m_next;
    lua_State* m_nextStateStack;
    Status m_status;
    HksError m_error;
    unsigned char unknown0c8[0x20];
};

// @f4-second-body 0x141a56400
inline void lua_pushstring(lua_State* s, const char* str)
{
    if (str == 0)
    {
        HksObject* slot = s->m_apistack.top;
        slot->t = 0;
        s->m_apistack.top = slot + 1;
    }
    else
        hksi_lua_pushlstring(s, str, strlen(str));
}

// @f4-second-body 0x141a51320
inline void hksi_hks_obj_push(lua_State* s, const HksObject* value)
{
    HksObject* slot = s->m_apistack.top;
    *slot = *value;
    s->m_apistack.top = slot + 1;
}

#define LUA_REGISTRYINDEX (-10000)
#define LUA_ENVIRONINDEX (-10001)
#define LUA_GLOBALSINDEX (-10002)

// @f4-second-body 0x141a53f30
inline lua_State* hksi_lua_tothread(lua_State* s, int index)
{
    HksObject* o;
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
            return 0;
    }
    else if (index == LUA_REGISTRYINDEX)
        o = &s->m_global->m_registry;
    else if (index == LUA_GLOBALSINDEX)
        o = &s->globals;
    else if (index == LUA_ENVIRONINDEX)
    {
        void* env = s->m_apistack.base[-1].v.closure->m_env;
        o = &s->m_cEnv;
        s->m_cEnv.t = 5;
        s->m_cEnv.v.ptr = env;
    }
    else
    {
        const int upvalueIndex = LUA_GLOBALSINDEX - index - 1;
        hks::HksClosure* closure = s->m_apistack.base[-1].v.closure;
        o = reinterpret_cast<HksObject*>(closure) + upvalueIndex + 3;
    }
    lua_State* r;
    if ((o->t & 15) == 8)
        r = o->v.thread;
    else
        r = 0;
    return r;
}

// @f4-second-body 0x141a526e0
inline void hksi_lua_pop(lua_State* s, int count)
{
    s->m_apistack.top -= count;
}

// @f4-second-body 0x141a56110
inline void lua_pushlightuserdata(lua_State* s, void* p)
{
    HksObject* slot = s->m_apistack.top;
    slot->v.ptr = p;
    slot->t = 2;
    s->m_apistack.top = slot + 1;
}

// src: PC_PDB_2019 0x141a33e40
void hks::Serializer::persistThread()
{
    lua_State* s = m_state;
    lua_State* thread = hksi_lua_tothread(s, -1);
    if (thread == s)
        hksi_luaL_error(s, "Cannot save the current state");
    if (thread->m_status == lua_State::RUNNING)
        hksi_luaL_error(m_state, "Cannot save a running state");

    lua_pushstring(m_state, hksi_hks_getname(thread));
    persistTop();
    hksi_lua_pop(m_state, 1);

    write(&thread->m_status, 4);
    write(&thread->m_error, 4);
    write(&thread->m_numberOfCCalls, 4);

    const unsigned __int64 numStackItems = thread->m_apistack.top - thread->m_apistack.bottom;
    write(&numStackItems, 8);
    for (unsigned __int64 i = 0; i < numStackItems; ++i)
    {
        hksi_hks_obj_push(m_state, &thread->m_apistack.bottom[i]);
        persistTop();
        m_state->m_apistack.pop(1);
    }

    const int top = static_cast<int>(thread->m_apistack.top - thread->m_apistack.base);
    write(&top, 4);

    const int callstackSize = thread->m_callStack.getLevel() + 1;
    write(&callstackSize, 4);
    for (int i = 0; i <= thread->m_callStack.getLevel(); ++i)
    {
        CallStack::ActivationRecord* record = &thread->m_callStack.m_records[i];
        const hksInstruction* returnAddress = record->m_returnAddress;
        int offset;
        int base;
        if (returnAddress)
        {
            offset = static_cast<int>(returnAddress - thread->m_callStack.getLuaFunction(thread, i - 1)->m_method->instructions.m_data);
            base = static_cast<int>(record->m_base - thread->m_apistack.bottom); // Q14: keep the base calculation in both branches to preserve the instruction order.
        }
        else
        {
            offset = -1;
            base = static_cast<int>(record->m_base - thread->m_apistack.bottom);
        }
        int baseCopy = base; // Q14: write a copy so the computed base need not be address-taken.
        write(&baseCopy, 4);
        write(&offset, 4);
        write(&record->m_tailCallDepth, 2);
        write(&record->m_numVarargs, 2);
        write(&record->m_numExpectedReturns, 4);
    }

    const int fence = 0x11;
    write(&fence, 4);

    int numUpValues = 0;
    for (UpValue* uv = thread->pending; uv; uv = uv->m_next)
        ++numUpValues;
    write(&numUpValues, 4);
    for (UpValue* uv = thread->pending; uv; uv = uv->m_next)
    {
        persistUpValue(uv);
        lua_pushlightuserdata(m_state, reinterpret_cast<void*>(uv->loc - thread->m_apistack.bottom));
        persistTop();
        hksi_lua_pop(m_state, 1);
    }
    write(&fence, 4);
}
}
}   // namespace ns_hkbInternal_hks_Serializer_persistThread
#pragma pop_macro("LUA_ENVIRONINDEX")
#pragma pop_macro("LUA_GLOBALSINDEX")
#pragma pop_macro("LUA_REGISTRYINDEX")

// @f4 0x141a34220  Havok/script/vm/virtualmachine/serialization/Serializer.cpp:316
namespace ns_hkbInternal_hks_Serializer_persistUpValue {
struct ScriptContext;

struct lua_State {
    uint8_t unk00[0x48];
    uint8_t* top;
};

struct Serializer {
    lua_State* stack;
};

struct HksObject {
    uint64_t unk00;
    uint64_t unk08;
};

struct UpValue {
    uint8_t unk00[0x20];
    HksObject* loc;
};

void* hkbInternal_hks_Serializer_getReference(Serializer* context);
void hkbInternal_hks_Serializer_persistReference(Serializer* context, void* value);
void hkbInternal_hks_Serializer_createPersistReference(Serializer* context);
void hkbInternal_hks_Serializer_write(ScriptContext*,void**,uint32_t);
void hkbInternal_hks_Serializer_persistTop(Serializer* context);

void hkbInternal_hks_Serializer_persistUpValue(Serializer* context, UpValue* arg)
{
    lua_State* stack = context->stack;
    uint8_t* top = stack->top;
    *(void**)(top + 8) = arg;
    *(uint32_t*)top = 2;
    stack->top = top + 0x10;

    void* result = hkbInternal_hks_Serializer_getReference(context);
    if (result != 0) {
        hkbInternal_hks_Serializer_persistReference(context, result);
        context->stack->top -= 0x10;
        return;
    }

    hkbInternal_hks_Serializer_createPersistReference(context);
    int type = 0x12;
    hkbInternal_hks_Serializer_write((ScriptContext*)context, (void**)&type, 4);

    HksObject* value = arg->loc;
    lua_State* stack2 = context->stack;
    uint8_t* dest = stack2->top;
    *(uint64_t*)dest = value->unk00;
    *(uint64_t*)(dest + 8) = value->unk08;
    stack2->top = dest + 0x10;

    hkbInternal_hks_Serializer_persistTop(context);
    context->stack->top -= 0x20;
}
}   // namespace ns_hkbInternal_hks_Serializer_persistUpValue

// @f4 0x141a342e0  Havok/script/vm/virtualmachine/serialization/Serializer.cpp:630
// addr: 0x141a342e0
// src: reasoned from disassembly

void hkbInternal_hks_Serializer_write(void* self, const void* data, unsigned __int64 size);

void hkbInternal_hks_Serializer_persistReference(void* self, unsigned __int64 value)
{
    int tag = 14;
    hkbInternal_hks_Serializer_write(self, &tag, 4);
    hkbInternal_hks_Serializer_write(self, &value, 8);
}

// @f4 0x141a343d0  Havok/script/vm/virtualmachine/serialization/Serializer.cpp:648
namespace ns_hkbInternal_hks_Serializer_createPersistReference {
struct HksObject {
    uint32_t type;
    uint32_t unk04;
    uint64_t id;
};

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
    HksObject* current;
    HksObject* limit;
};

struct Serializer {
    lua_State* store;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t counter;
    void createPersistReference();
};

extern const char str_A_reference_to_s_already_exists[];

extern "C" void* hkbInternal_hks_Serializer_getReference(Serializer* context);
extern "C" char* hkbInternal_hks_obj_tolstring(lua_State* store, HksObject* record, int flag);
extern "C" void hkbInternal_hksi_luaL_error(lua_State* store, const char* format, char* name);
extern "C" void hkbInternal_hks_obj_rawset(lua_State* store, HksObject* dest, HksObject* src, HksObject* srcEnd);

void Serializer::createPersistReference()
{
    if (hkbInternal_hks_Serializer_getReference(this) != 0)
    {
        lua_State* store = this->store;
        HksObject* current = store->current;
        HksObject* previous = (HksObject*)((char*)current - 0x10);
        char* name = (previous < store->limit) ? 0 : hkbInternal_hks_obj_tolstring(store, previous, 0);
        hkbInternal_hksi_luaL_error(this->store, str_A_reference_to_s_already_exists, name);
    }

    lua_State* store = this->store;
    HksObject* current = store->current;
    current[0] = current[-1];
    store->current = current + 1;

    uint64_t counter = this->counter;
    ++counter;
    this->counter = counter;
    lua_State* store2 = this->store;
    HksObject* slot = store2->current;
    slot->id = counter;
    slot->type = 2;
    store2->current = slot + 1;

    lua_State* store3 = this->store;
    HksObject* end = store3->current;
    HksObject* limit = store3->limit;
    hkbInternal_hks_obj_rawset(store3, limit + 1, end - 2, end - 1);
    store3->current -= 2;
}
}   // namespace ns_hkbInternal_hks_Serializer_createPersistReference

// @f4 0x141a34490  Havok/script/vm/virtualmachine/serialization/Serializer.cpp:663
namespace ns_hkbInternal_hks_Serializer_createUnpersistReference {
namespace hkbInternal
{
    struct HksValue
    {
        void* p;
    };

    struct HksObject
    {
        unsigned int t;
        HksValue v;
    };

    struct ApiStack
    {
        HksObject* top;
        HksObject* base;
    };

    struct lua_State
    {
        char pad[0x48];
        ApiStack m_apistack;
    };

    void hks_obj_rawseti(lua_State* L, const HksObject* t, int i, const HksObject* v);

    namespace hks
    {
        class Serializer
        {
        public:
            lua_State* m_state;                 // 0x00
            void* m_reader;
            void* m_writer;
            void* m_readerData;
            void* m_writerData;
            unsigned __int64 m_reference;       // 0x28
            const char* m_buffer;
            unsigned __int64 m_bufferSize;
            unsigned __int64 m_bufferPos;

            void createUnpersistReference();
        };

        // src: PC_PDB_2019 0x141a34490
        void Serializer::createUnpersistReference()
        {
            lua_State* L = m_state;
            HksObject* top = L->m_apistack.top;
            *top = top[-1];
            L->m_apistack.top = top + 1;
            unsigned __int64 ref = m_reference + 1;
            m_reference = ref;
            lua_State* L2 = m_state;
            hks_obj_rawseti(L2, L2->m_apistack.base + 1, (int)ref, L2->m_apistack.top - 1);
            L2->m_apistack.top -= 1;
        }
    }
}
}   // namespace ns_hkbInternal_hks_Serializer_createUnpersistReference

// @f4 0x141a344f0  Havok/script/vm/virtualmachine/serialization/Serializer.cpp:501
namespace ns_hkbInternal_hks_Serializer_persist {
namespace hkbInternal
{
struct lua_State;

namespace hks
{
struct cclosure;
struct HksClosure;
struct UserData;
struct HashTable;
struct StructInst;
struct InternString;
}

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

struct HksObject
{
	unsigned int t;
	HksValue v;
};

namespace hks
{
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
	char _pad0[0x48];
	hks::ApiStack m_apistack;
};

void hksi_lua_createtable(lua_State* s, int narr, int nrec);

namespace hks
{
class Serializer
{
public:
	struct Header
	{
		unsigned char m_tag[4];
		unsigned int m_version;
	};

	void persist();
	void write(const void* data, unsigned int size);
	void persistTop();

	lua_State* m_state;
	const char* (*m_reader)(lua_State*, void*, unsigned __int64*);
	int (*m_writer)(lua_State*, const void*, unsigned __int64, void*);
	void* m_readerData;
	void* m_writerData;
	unsigned __int64 m_reference;
	const char* m_buffer;
	unsigned __int64 m_bufferSize;
	unsigned __int64 m_bufferPos;
};
}
}

void hkbInternal_hksi_lua_createtable(hkbInternal::lua_State* s, int narr, int nrec);
void hkbInternal_hks_Serializer_write(hkbInternal::hks::Serializer* self, const void* data, unsigned int size);
void hkbInternal_hks_Serializer_persistTop(hkbInternal::hks::Serializer* self);

// src: PC_PDB_2019 0x141a344f0
void hkbInternal::hks::Serializer::persist()
{
	hksi_lua_createtable(m_state, 0, 8);

	lua_State* state = m_state;
	HksObject* top = state->m_apistack.top;
	HksObject saved = top[-1];
	__int64 n = static_cast<int>(top - state->m_apistack.base) - 1;
	if (n > 1)
	{
		HksObject* dst = top - 1;
		__int64 i = n - 1;
		do
		{
			HksObject* prev = dst - 1;
			*dst = *prev;
			dst = prev;
			--i;
		}
		while (i != 0);
	}
	top[-n] = saved;
	state->m_apistack.top = top;

	Header header;
	header.m_tag[0] = 'K';
	header.m_tag[1] = 'O';
	header.m_tag[2] = 'R';
	header.m_tag[3] = 'E';
	header.m_version = 4;
	hkbInternal_hks_Serializer_write(this, &header, 8);
	hkbInternal_hks_Serializer_persistTop(this);
}
}   // namespace ns_hkbInternal_hks_Serializer_persist

// @f4 0x141a345b0  Havok/script/vm/virtualmachine/serialization/Serializer.cpp:113
namespace ns_hkbInternal_hks_Serializer_unpersist {
namespace hkbInternal
{
    struct HksObject
    {
        uint32_t t;
        uint32_t pad;
        void* v;
    };

    namespace hks
    {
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
        uint64_t unk00;
        uint64_t unk08;
        void* m_global;
        uint64_t m_callStack[6];
        hks::ApiStack m_apistack;
    };

    void hksi_lua_createtable(lua_State* L, int narr, int nrec);
    int hksi_luaL_error(lua_State* L, const char* fmt, ...);

    inline void hksi_lua_remove(lua_State* L, int index)
    {
        HksObject* top = L->m_apistack.top;
        __int64 fromTop = index - (int)(top - L->m_apistack.base);
        if (fromTop < 0)
        {
            HksObject* p = top + fromTop;
            __int64 count = -fromTop;
            count &= 0x0fffffffffffffffLL;
            count += count;
            __movsq((unsigned __int64*)p, (const unsigned __int64*)(p + 1), (size_t)count);
        }
        L->m_apistack.top = top - 1;
    }

    namespace hks
    {
        class Serializer
        {
        public:
            void unpersist();

        private:
            void read(void* buffer, unsigned __int64 size);
            void unpersistNext();

            lua_State* m_state;
            void* m_reader;
            void* m_writer;
            void* m_readerData;
            void* m_writerData;
            unsigned __int64 m_reference;
            const char* m_buffer;
            unsigned __int64 m_bufferSize;
            unsigned __int64 m_bufferPos;
        };
    }
}

extern char str_File_header_is_not_valid_Tag_is_c_c_c_c[];
extern char str_File_was_saved_with_version_d_but_the_ru[];

// src: PC_PDB_2019 0x141a345b0
void hkbInternal::hks::Serializer::unpersist()
{
    hksi_lua_createtable(m_state, 8, 0);

    struct
    {
        unsigned char tag[4];
        int version;
    } header;
    read(&header, sizeof(header));

    if (header.tag[0] != 'K' || header.tag[1] != 'O' || header.tag[2] != 'R' || header.tag[3] != 'E')
        hksi_luaL_error(m_state, str_File_header_is_not_valid_Tag_is_c_c_c_c, header.tag[0], header.tag[1], header.tag[2], header.tag[3]);
    if (header.version != 4)
        hksi_luaL_error(m_state, str_File_was_saved_with_version_d_but_the_ru, header.version, 4);

    unpersistNext();
    hksi_lua_remove(m_state, 1);
}
}   // namespace ns_hkbInternal_hks_Serializer_unpersist

// @f4 0x141a346f0  Havok/script/vm/virtualmachine/string/InternString.cpp:56
extern uint64_t hkbInternal_hks_InternString_getStringMemory(uint64_t, uint64_t);

int64_t hkbInternal_hks_create_node(uint64_t s,uint64_t data,int64_t length,uint32_t hash)
{
  int64_t stringMemory;

  stringMemory = hkbInternal_hks_InternString_getStringMemory((uint64_t)(s), (uint64_t)(length));
  *(int64_t *)(stringMemory + 8) = length;
  *(uint32_t *)(stringMemory + 0x10) = hash;
  memcpy((void *)(stringMemory + 0x14), (const void *)(data), (size_t)(length));
  *(uint8_t *)(stringMemory + 0x14 + length) = 0;
  return stringMemory;
}

// @f4 0x141a34760  Havok/script/vm/virtualmachine/visitors/HeapVisitor.cpp:18
namespace ns_hkbInternal_hks_Visitor_reset {
namespace hkbInternal {

// The allocator hook of a script state: frees when the new size is zero.
typedef void* (*ScriptAllocator)(void* userData, void* memory, size_t oldSize, size_t newSize);

struct GlobalState {
    ScriptAllocator allocator;
    void* userData;
};

struct lua_State {
    void* unk00;
    void* unk08;
    GlobalState* global;
};

namespace hks {

    class Visitor {
    public:
        struct Node {
            void destroy(lua_State* L);

            // One level of destroy(): free both children, then this node.
            void DestroyTree(lua_State* L)
            {
                if (left) {
                    left->destroy(L);
                    left = 0;
                }
                if (right) {
                    right->destroy(L);
                    right = 0;
                }
                GlobalState* g = L->global;
                g->allocator(g->userData, this, sizeof(Node), 0);
            }

            void* key;
            Node* left;
            Node* right;
        };

        virtual void reset();

        Node* visited;
        lua_State* m_state;
    };

    // src: PC_PDB_2019 0x141a34760
    void Visitor::reset()
    {
        if (visited) {
            visited->DestroyTree(m_state);
            visited = 0;
        }
    }

}  // namespace hks

}  // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_Visitor_reset

// @f4 0x141a347f0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.cpp:27
void hkbInternal_hks_Visitor_visit_item_hkbInternal_lua_State();

void hkbInternal_hks_Visitor_visit(void)
{
    hkbInternal_hks_Visitor_visit_item_hkbInternal_lua_State();
    return;
}

// @f4 0x141a34800  Havok/script/vm/virtualmachine/visitors/HeapVisitor.cpp:32
namespace ns_hkbInternal_hks_Visitor_visit_children_lua_State {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_HksGlobal(uint64_t, uint64_t);
extern void hkbInternal_hks_Visitor_visit_item_hkbInternal_lua_State(uint64_t, uint64_t);
extern void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_InternString(uint64_t, uint64_t);
extern void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_UpValue(uint64_t, uint64_t);

void hkbInternal_hks_Visitor_visit_children_lua_State(int64_t *self,int64_t obj)
{
  hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_HksGlobal((uint64_t)(self), (uint64_t)(*(uint64_t *)(obj + 0x10)));
  ((Callback2V)(*(uint64_t *)(*self + 0x1c0)))((uint64_t)(self), (uint64_t)(obj + 0x18));
  ((Callback2V)(*(uint64_t *)(*self + 0x2f8)))((uint64_t)(self), (uint64_t)(obj + 0x18));
  ((Callback2V)(*(uint64_t *)(*self + 0x88)))((uint64_t)(self), (uint64_t)(obj + 0x18));
  ((Callback2V)(*(uint64_t *)(*self + 0x430)))((uint64_t)(self), (uint64_t)(obj + 0x18));
  ((Callback2V)(*(uint64_t *)(*self + 0x1f8)))((uint64_t)(self), (uint64_t)(obj + 0x48));
  ((Callback2V)(*(uint64_t *)(*self + 0x330)))((uint64_t)(self), (uint64_t)(obj + 0x48));
  ((Callback2V)(*(uint64_t *)(*self + 0xc0)))((uint64_t)(self), (uint64_t)(obj + 0x48));
  ((Callback2V)(*(uint64_t *)(*self + 0x468)))((uint64_t)(self), (uint64_t)(obj + 0x48));
  hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_UpValue((uint64_t)(self), (uint64_t)(*(uint64_t *)(obj + 0x68)));
  ((Callback2V)(*(uint64_t *)(*self + 0x1f0)))((uint64_t)(self), (uint64_t)(obj + 0x70));
  ((Callback2V)(*(uint64_t *)(*self + 0x328)))((uint64_t)(self), (uint64_t)(obj + 0x70));
  ((Callback2V)(*(uint64_t *)(*self + 0xb8)))((uint64_t)(self), (uint64_t)(obj + 0x70));
  ((Callback2V)(*(uint64_t *)(*self + 0x460)))((uint64_t)(self), (uint64_t)(obj + 0x70));
  hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_InternString((uint64_t)(self), (uint64_t)(*(uint64_t *)(obj + 0xa8)));
  hkbInternal_hks_Visitor_visit_item_hkbInternal_lua_State((uint64_t)(self), (uint64_t)(*(uint64_t *)(obj + 0xb0)));
  return;
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_lua_State

// @f4 0x141a34920  Havok/script/vm/virtualmachine/visitors/HeapVisitor.cpp:43
namespace ns_hkbInternal_hks_Visitor_visit_children_UpValue {
struct UpValue;
struct Visitor;

struct UpValue
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    void* loc; // +0x20
};

struct Visitor
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23(void*);
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62(void*);
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101(void*);
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140(void*);
};


void hkbInternal_hks_Visitor_visit_children_UpValue(Visitor* apArg1, UpValue* obj)
{
    void* value2 = obj->loc;
    if (obj->loc == &obj->m10)
    {
        void* value = obj->loc;
        apArg1->vf62(obj->loc);
        apArg1->vf101(value);
        apArg1->vf23(value);
        apArg1->vf140(value);
        value2 = value;
    }
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_UpValue

// @f4 0x141a34990  Havok/script/vm/virtualmachine/visitors/HeapVisitor.cpp:58
namespace ns_hkbInternal_hks_Visitor_visit_children_InternString {
namespace hkbInternal {
namespace hks {

class InternString;

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void visit_children(InternString* obj);
};

}
}

// The base visitor does not descend into interned strings.
// src: PC_PDB_2019 0x141a34990
void hkbInternal::hks::Visitor::visit_children(InternString* obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_InternString

// @f4 0x141a349a0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.cpp:63
namespace ns_hkbInternal_hks_Visitor_visit_children_HashTable {
namespace hkbInternal {
struct HksObject {
    unsigned t;
    union { float number; void *object; } v;
    static unsigned type(HksObject value) { return value.t & 15; }
};
namespace hks {
class StructInst;
struct HashTable {
    struct Node { HksObject m_key, m_value; };
    void *chunkHeader[2];
    uintptr_t m_meta;
    unsigned m_version, m_mask;
    Node *m_hashPart;
    HksObject *m_arrayPart;
    unsigned m_arraySize;
};
class Visitor {
    typedef void (*VisitObject)(Visitor *, HksObject &);
    struct Operations {
        void *beforeChildren[23];
        VisitObject children;
        void *beforeTarget[38];
        VisitObject target;
        void *beforePre[38];
        VisitObject pre;
        void *beforePost[38];
        VisitObject post;
    } *ops;
protected:
    template <class T> void visit_item(T *);
    __forceinline void visit_item(HksObject &item) {
        ops->target(this, item);
        ops->pre(this, item);
        ops->children(this, item);
        ops->post(this, item);
    }
    // The four indirect calls use the same visitor table, represented here by its active slots.
    void visit_children(HashTable *obj);
};

// src: PC_PDB_2019 0x141a349a0
void Visitor::visit_children(HashTable *obj) {
    for (unsigned i = 0; i < obj->m_arraySize; ++i) {
        if (HksObject::type(obj->m_arrayPart[i])) {
            HksObject key;
            key.v.number = static_cast<float>(i + 1);
            key.t = 3;
            HksObject val = obj->m_arrayPart[i];
            visit_item(key);
            visit_item(val);
        }
    }
    for (unsigned i = 0; i < obj->m_mask + 1; ++i) {
        if (HksObject::type(obj->m_hashPart[i].m_value)) {
            const HksObject &entryKey = obj->m_hashPart[i].m_key;
            HksObject key = entryKey;
            HksObject val = obj->m_hashPart[i].m_value;
            visit_item(key);
            visit_item(val);
        }
    }
    if (obj->m_meta) {
        if (obj->m_meta & 1)
            visit_item(reinterpret_cast<StructInst *>(obj->m_meta & ~uintptr_t(1)));
        else
            visit_item(reinterpret_cast<HashTable *>(obj->m_meta));
    }
}
}
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_HashTable

// @f4 0x141a34bd0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.cpp:131
namespace ns_hkbInternal_hks_Visitor_visit_children_UserData {
struct UserData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t first;
    uint64_t second;
};

void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_HashTable(uint64_t target, uint64_t value);
void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_StructInst(uint64_t target, uint64_t value);
void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_UserData(uint64_t target, uint64_t value);

void hkbInternal_hks_Visitor_visit_children_UserData(uint64_t target, UserData* obj)
{
    uint64_t first = obj->first;
    hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_HashTable(target, first);

    uint64_t second = obj->second;
    if (second != 0) {
        if ((second & 1) != 0)
            hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_StructInst(target, second & 0xfffffffffffffffe);
        else
            hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_HashTable(target, second);
    }

    hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_UserData(target, obj->unk08);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_UserData

// @f4 0x141a34c30  Havok/script/vm/virtualmachine/visitors/HeapVisitor.cpp:138
namespace ns_hkbInternal_hks_Visitor_visit_children_cclosure {
struct cclosure;
struct Object2;

struct cclosure
{
    uint8_t pad0[0x18u];
    void* __restrict m18; // +0x18
    short m20; // +0x20
    uint32_t pad24; // +0x24
    uint32_t pad28; // +0x28
    uint32_t pad2c; // +0x2c
    uint32_t m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23(void*);
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62(void*);
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101(void*);
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140(void*);
};

void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_HashTable(void*, void*);

void hkbInternal_hks_Visitor_visit_children_cclosure(Object2* apArg1, cclosure* obj)
{
    hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_HashTable(apArg1, obj->m18);
    int value8;
    value8 = 0;
    if (0 < (&obj->m20)[0])
    {
        int cur = 0;
        void* value3;
        do
        {
            uintptr_t base = (uintptr_t)obj + 0x30;
            uint8_t* elem = (uint8_t*)(base + ((uintptr_t)cur << 4));
            value3 = elem;
            apArg1->vf62(elem);
            apArg1->vf101(elem);
            apArg1->vf23(elem);
            apArg1->vf140(elem);
            cur = 1 + cur;
        } while ((cur) < obj->m20);
        value8 = cur;
    }
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_cclosure

// @f4 0x141a34cd0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.cpp:150
namespace ns_hkbInternal_hks_Visitor_visit_children_HksClosure {
namespace hkbInternal
{
	namespace hks
	{
		struct Method
		{
			uint8_t unk00[0x10];
			uint16_t m_numUpvals;  // 10
		};
		struct HashTable;
		class UpValue;

		struct HksClosure
		{
			uint8_t unk00[0x10];
			Method* m_method;      // 10
			HashTable* m_env;      // 18
			uint8_t unk20;         // 20
			uint8_t m_bytes[0x17]; // 21
			UpValue* m_upvals[1];  // 38
		};

		class Visitor
		{
		public:
			virtual void Unk000();
			virtual void Unk001();
			virtual void Unk002();
			virtual void Unk003();
			virtual void Unk004();
			virtual void Unk005();
			virtual void Unk006();
			virtual void Unk007();
			virtual void Unk008();
			virtual void Unk009();
			virtual void Unk010();
			virtual void Unk011();
			virtual void Unk012();
			virtual void Unk013();
			virtual void Unk014();
			virtual void Unk015();
			virtual void Unk016();
			virtual void Unk017();
			virtual void Unk018();
			virtual void Unk019();
			virtual void Unk020();
			virtual void visit_cbyte0(const uint8_t* p);
			virtual void Unk022();
			virtual void Unk023();
			virtual void Unk024();
			virtual void Unk025();
			virtual void Unk026();
			virtual void Unk027();
			virtual void Unk028();
			virtual void Unk029();
			virtual void Unk030();
			virtual void Unk031();
			virtual void Unk032();
			virtual void Unk033();
			virtual void Unk034();
			virtual void Unk035();
			virtual void Unk036();
			virtual void Unk037();
			virtual void Unk038();
			virtual void Unk039();
			virtual void Unk040();
			virtual void Unk041();
			virtual void Unk042();
			virtual void Unk043();
			virtual void Unk044();
			virtual void Unk045();
			virtual void Unk046();
			virtual void Unk047();
			virtual void Unk048();
			virtual void Unk049();
			virtual void Unk050();
			virtual void Unk051();
			virtual void Unk052();
			virtual void Unk053();
			virtual void Unk054();
			virtual void Unk055();
			virtual void Unk056();
			virtual void Unk057();
			virtual void Unk058();
			virtual void Unk059();
			virtual void visit_cbyte1(const uint8_t* p);
			virtual void Unk061();
			virtual void Unk062();
			virtual void Unk063();
			virtual void Unk064();
			virtual void Unk065();
			virtual void Unk066();
			virtual void Unk067();
			virtual void Unk068();
			virtual void Unk069();
			virtual void Unk070();
			virtual void Unk071();
			virtual void Unk072();
			virtual void Unk073();
			virtual void Unk074();
			virtual void Unk075();
			virtual void Unk076();
			virtual void Unk077();
			virtual void Unk078();
			virtual void Unk079();
			virtual void Unk080();
			virtual void Unk081();
			virtual void Unk082();
			virtual void Unk083();
			virtual void Unk084();
			virtual void Unk085();
			virtual void Unk086();
			virtual void Unk087();
			virtual void Unk088();
			virtual void Unk089();
			virtual void Unk090();
			virtual void Unk091();
			virtual void Unk092();
			virtual void Unk093();
			virtual void Unk094();
			virtual void Unk095();
			virtual void Unk096();
			virtual void Unk097();
			virtual void Unk098();
			virtual void visit_cbyte2(const uint8_t* p);
			virtual void Unk100();
			virtual void Unk101();
			virtual void Unk102();
			virtual void Unk103();
			virtual void Unk104();
			virtual void Unk105();
			virtual void Unk106();
			virtual void Unk107();
			virtual void Unk108();
			virtual void Unk109();
			virtual void Unk110();
			virtual void Unk111();
			virtual void Unk112();
			virtual void Unk113();
			virtual void Unk114();
			virtual void Unk115();
			virtual void Unk116();
			virtual void Unk117();
			virtual void Unk118();
			virtual void Unk119();
			virtual void Unk120();
			virtual void Unk121();
			virtual void Unk122();
			virtual void Unk123();
			virtual void Unk124();
			virtual void Unk125();
			virtual void Unk126();
			virtual void Unk127();
			virtual void Unk128();
			virtual void Unk129();
			virtual void Unk130();
			virtual void Unk131();
			virtual void Unk132();
			virtual void Unk133();
			virtual void Unk134();
			virtual void Unk135();
			virtual void Unk136();
			virtual void Unk137();
			virtual void visit_cbyte3(const uint8_t* p);
			virtual void visit_children(HksClosure* obj);

		protected:
			template <class T> void visit_item(T* item);
		};

		// src: PC_PDB_2019 0x141a34cd0
		void Visitor::visit_children(HksClosure* obj)
		{
			visit_item(obj->m_method);
			visit_item(obj->m_env);
			visit_cbyte1(obj->m_bytes);
			visit_cbyte2(obj->m_bytes);
			visit_cbyte0(obj->m_bytes);
			visit_cbyte3(obj->m_bytes);
			UpValue** upvals = obj->m_upvals;
			for (int i = 0; i < obj->m_method->m_numUpvals; ++i, ++upvals)
				visit_item(*upvals);
		}
	}
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_HksClosure

// @f4 0x141a34d90  Havok/script/vm/virtualmachine/visitors/HeapVisitor.cpp:164
namespace ns_hkbInternal_hks_Visitor_visit_children_Method {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
namespace hkbInternal
{
namespace hks
{

struct Visitor;
struct Object2;

struct Visitor
{
    void visit_children(Object2* obj);
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void* vf18(void*);
    virtual void* vf19(void*);
    virtual void* vf20(void*);
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void* vf57(void*);
    virtual void* vf58(void*);
    virtual void* vf59(void*);
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void* vf96(void*);
    virtual void* vf97(void*);
    virtual void* vf98(void*);
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void* vf135(void*);
    virtual void* vf136(void*);
    virtual void* vf137(void*);
};

struct Object2
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
    uint8_t pad19[0xf];
    unsigned char m28; // +0x28
    uint8_t pad29[0xf];
    unsigned char m38; // +0x38
    uint8_t pad39[0xf];
    void* m48; // +0x48
};

void* hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_Method_DebugInfo(Visitor*, void*);

// src: PC_PDB_2019 0x141a34d90
void Visitor::visit_children(Object2* obj)
{
    this->vf59(&obj->m18);
    this->vf98(&obj->m18);
    this->vf20(&obj->m18);
    this->vf137(&obj->m18);
    this->vf58(&obj->m28);
    this->vf97(&obj->m28);
    this->vf19(&obj->m28);
    this->vf136(&obj->m28);
    this->vf57(&obj->m38);
    this->vf96(&obj->m38);
    this->vf18(&obj->m38);
    this->vf135(&obj->m38);
    if (obj->m48 != 0)
    {
        hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_Method_DebugInfo(this, obj->m48);
    }
}
}
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_Method

// @f4 0x141a34e90  Havok/script/vm/virtualmachine/visitors/HeapVisitor.cpp:175
namespace ns_hkbInternal_hks_Visitor_visit_children_WeakStack_Entry {
struct WeakStack_Entry;

struct WeakStack_Entry
{
    uint8_t pad0[0x8];
    void* m_table; // +0x8
};

void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_HashTable(void*, void*);

void hkbInternal_hks_Visitor_visit_children_WeakStack_Entry(void* apArg1, WeakStack_Entry* obj)
{
    hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_HashTable(apArg1, obj->m_table);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_WeakStack_Entry

// @f4 0x141a34ea0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.cpp:180
namespace ns_hkbInternal_hks_Visitor_visit_children_WeakStack {
struct WeakStack_Entry {
    uint64_t unk00;
    uint64_t m_table;
};

struct Node {
    uintptr_t key;
    Node* left;
    Node* right;
};

struct WeakStack {
    WeakStack_Entry* m_storage;
    int m_numEntries;
};

class Visitor {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100(WeakStack_Entry* item);
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230(WeakStack_Entry* item);
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual void unk2b8();
    virtual void unk2c0();
    virtual void unk2c8();
    virtual void unk2d0();
    virtual void unk2d8();
    virtual void unk2e0();
    virtual void unk2e8();
    virtual void unk2f0();
    virtual void unk2f8();
    virtual void unk300();
    virtual void unk308();
    virtual void unk310();
    virtual void unk318();
    virtual void unk320();
    virtual void unk328();
    virtual void unk330();
    virtual void unk338();
    virtual void unk340();
    virtual void unk348();
    virtual void unk350();
    virtual void unk358();
    virtual void unk360();
    virtual void unk368(WeakStack_Entry* item);
    virtual void unk370();
    virtual void unk378();
    virtual void unk380();
    virtual void unk388();
    virtual void unk390();
    virtual void unk398();
    virtual void unk3a0();
    virtual void unk3a8();
    virtual void unk3b0();
    virtual void unk3b8();
    virtual void unk3c0();
    virtual void unk3c8();
    virtual void unk3d0();
    virtual void unk3d8();
    virtual void unk3e0();
    virtual void unk3e8();
    virtual void unk3f0();
    virtual void unk3f8();
    virtual void unk400();
    virtual void unk408();
    virtual void unk410();
    virtual void unk418();
    virtual void unk420();
    virtual void unk428();
    virtual void unk430();
    virtual void unk438();
    virtual void unk440();
    virtual void unk448();
    virtual void unk450();
    virtual void unk458();
    virtual void unk460();
    virtual void unk468();
    virtual void unk470();
    virtual void unk478();
    virtual void unk480();
    virtual void unk488();
    virtual void unk490();
    virtual void unk498();
    virtual void unk4a0(WeakStack_Entry* item);

    Node* node;
};

bool hkbInternal_hks_Visitor_Node_contains(Node* node, WeakStack_Entry* item);
void hkbInternal_hks_Visitor_addToVisitedList(Visitor* manager, WeakStack_Entry* item);

void hkbInternal_hks_Visitor_visit_children_WeakStack(Visitor* manager, WeakStack* obj)
{
    for (int index = 0; index < obj->m_numEntries; index++) {
        WeakStack_Entry* item = &obj->m_storage[index];
        manager->unk230(item);
        if (item != 0) {
            Node* node = manager->node;
            bool found = false;
            if (node != 0) {
                uintptr_t key = node->key;
                if ((uintptr_t)item < key && node->left != 0)
                    found = hkbInternal_hks_Visitor_Node_contains(node->left, item);
                else if ((uintptr_t)item > key && node->right != 0)
                    found = hkbInternal_hks_Visitor_Node_contains(node->right, item);
                else
                    found = ((uintptr_t)item == key);
            }
            if (!found) {
                hkbInternal_hks_Visitor_addToVisitedList(manager, item);
                manager->unk368(item);
                manager->unk100(item);
                manager->unk4a0(item);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_WeakStack

// @f4 0x141a34fa0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.cpp:188
namespace ns_hkbInternal_hks_Visitor_visit_children_GreyStack {
struct GreyStack {
    uint8_t* m_storage;
    uint64_t m_numEntries;
};

struct Visitor {
    virtual void unk000();
    virtual void unk008();
    virtual void unk010();
    virtual void unk018();
    virtual void unk020();
    virtual void unk028();
    virtual void unk030();
    virtual void unk038();
    virtual void unk040();
    virtual void unk048();
    virtual void unk050();
    virtual void unk058();
    virtual void unk060();
    virtual void unk068();
    virtual void unk070();
    virtual void unk078();
    virtual void unk080();
    virtual void unk088();
    virtual void unk090();
    virtual void unk098();
    virtual void unk0a0();
    virtual void unk0a8();
    virtual void unk0b0();
    virtual void unk0b8(void* item);
    virtual void unk0c0();
    virtual void unk0c8();
    virtual void unk0d0();
    virtual void unk0d8();
    virtual void unk0e0();
    virtual void unk0e8();
    virtual void unk0f0();
    virtual void unk0f8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0(void* item);
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual void unk2b8();
    virtual void unk2c0();
    virtual void unk2c8();
    virtual void unk2d0();
    virtual void unk2d8();
    virtual void unk2e0();
    virtual void unk2e8();
    virtual void unk2f0();
    virtual void unk2f8();
    virtual void unk300();
    virtual void unk308();
    virtual void unk310();
    virtual void unk318();
    virtual void unk320();
    virtual void unk328(void* item);
    virtual void unk330();
    virtual void unk338();
    virtual void unk340();
    virtual void unk348();
    virtual void unk350();
    virtual void unk358();
    virtual void unk360();
    virtual void unk368();
    virtual void unk370();
    virtual void unk378();
    virtual void unk380();
    virtual void unk388();
    virtual void unk390();
    virtual void unk398();
    virtual void unk3a0();
    virtual void unk3a8();
    virtual void unk3b0();
    virtual void unk3b8();
    virtual void unk3c0();
    virtual void unk3c8();
    virtual void unk3d0();
    virtual void unk3d8();
    virtual void unk3e0();
    virtual void unk3e8();
    virtual void unk3f0();
    virtual void unk3f8();
    virtual void unk400();
    virtual void unk408();
    virtual void unk410();
    virtual void unk418();
    virtual void unk420();
    virtual void unk428();
    virtual void unk430();
    virtual void unk438();
    virtual void unk440();
    virtual void unk448();
    virtual void unk450();
    virtual void unk458();
    virtual void unk460(void* item);
};

void hkbInternal_hks_Visitor_visit_children_GreyStack(Visitor* processor, GreyStack* obj)
{
    for (uint64_t i = 0; i < obj->m_numEntries; ++i)
    {
        void* item = obj->m_storage + i * 0x10;
        processor->unk1f0(item);
        processor->unk328(item);
        processor->unk0b8(item);
        processor->unk460(item);
    }
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_GreyStack

// @f4 0x141a35040  Havok/script/vm/virtualmachine/visitors/HeapVisitor.cpp:94
namespace ns_hkbInternal_hks_Visitor_visit_children_StructInst {
// Note: Visitor virtual slots visit_children 10 and 21, target 78, pre 117 and post 156 have no PDB name; their types were inferred by elimination from the other 39-type sets. The code only calls slots 23, 62, 101 and 140, which carry PDB names.
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?visit_children@Visitor@hks@hkbInternal@@MEAAXPEAVStructInst@23@@Z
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
	struct ResumeData_Userdata;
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
	class Visitor;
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
namespace hkbInternal { struct lua_State; struct hksInstruction; }
namespace hkbInternal { namespace hks {
	struct ResumeData_Closure;
	struct ResumeData_CClosure;
	struct ResumeData_State;
	struct ResumeData_Table;
	struct WeakStack_Entry;
	struct cclosure;
	class GarbageCollector { public: struct ResumeStack; struct GreyStack; struct RemarkStack; struct WeakStack; };
	class CallStack { public: struct ActivationRecord; };
	struct HksClosure { struct MethodCache; };
	struct Method
	{
		struct DebugInfo;
		struct LocalInfo;
		template<class T> struct Array;
	};
	class Visitor
	{
	public:
		class Node;
		virtual void reset();
		virtual ~Visitor();
	protected:
		virtual void visit_children(lua_State *);
		virtual void visit_children(UpValue *);
		virtual void visit_children(InternString *);
		virtual void visit_children(HashTable *);
		virtual void visit_children(UserData *);
		virtual void visit_children(cclosure *);
		virtual void visit_children(HksClosure *);
		virtual void visit_children(Method *);
		virtual void visit_children(WeakStack_Entry *);
		virtual void visit_children(GarbageCollector::WeakStack &);
		virtual void visit_children(GarbageCollector::GreyStack &);
		virtual void visit_children(StructInst *);
		virtual void visit_children(HksGlobal *);
		virtual void visit_children(LuaPlus::LuaObject *);
		virtual void visit_children(MemoryManager &);
		virtual void visit_children(GarbageCollector &);
		virtual void visit_children(ApiStack &);
		virtual void visit_children(HksObject &);
		virtual void visit_children(StringTable &);
		virtual void visit_children(HksClosure::MethodCache &);
		virtual void visit_children(Method::Array<hkbInternal::hksInstruction const > &);
		virtual void visit_children(Method::Array<HksObject> &);
		virtual void visit_children(Method::Array<Method *> &);
		virtual void visit_children(CallStack &);
		virtual void visit_children(CallStack::ActivationRecord &);
		virtual void visit_children(GarbageCollector::ResumeStack &);
		virtual void visit_children(ResumeData_Entry &);
		virtual void visit_children(ResumeData_State &);
		virtual void visit_children(ResumeData_CClosure &);
		virtual void visit_children(ResumeData_Closure &);
		virtual void visit_children(ResumeData_Table &);
		virtual void visit_children(ResumeData_Userdata &);
		virtual void visit_children(Method::DebugInfo *);
		virtual void visit_children(Method::Array<unsigned int> &);
		virtual void visit_children(Method::Array<InternString *> &);
		virtual void visit_children(Method::Array<Method::LocalInfo> &);
		virtual void visit_children(Method::LocalInfo &);
		virtual void visit_children(StructProto * &);
		virtual void visit_children(ProtoList &);
		virtual void target(LuaPlus::LuaObject *);
		virtual void target(StructProto * &);
		virtual void target(InternString *);
		virtual void target(HashTable *);
		virtual void target(StructInst *);
		virtual void target(UserData *);
		virtual void target(cclosure *);
		virtual void target(Method *);
		virtual void target(WeakStack_Entry *);
		virtual void target(lua_State *);
		virtual void target(GarbageCollector::WeakStack &);
		virtual void target(Method::LocalInfo &);
		virtual void target(HksGlobal *);
		virtual void target(UpValue *);
		virtual void target(Method::DebugInfo *);
		virtual void target(GarbageCollector &);
		virtual void target(ApiStack &);
		virtual void target(HksObject &);
		virtual void target(StringTable &);
		virtual void target(HksClosure::MethodCache &);
		virtual void target(Method::Array<Method *> &);
		virtual void target(CallStack::ActivationRecord &);
		virtual void target(Method::Array<HksObject> &);
		virtual void target(MemoryManager &);
		virtual void target(GarbageCollector::GreyStack &);
		virtual void target(CallStack &);
		virtual void target(ResumeData_Entry &);
		virtual void target(ResumeData_State &);
		virtual void target(GarbageCollector::ResumeStack &);
		virtual void target(ResumeData_Table &);
		virtual void target(ResumeData_CClosure &);
		virtual void target(ResumeData_Userdata &);
		virtual void target(HksClosure *);
		virtual void target(Method::Array<unsigned int> &);
		virtual void target(Method::Array<InternString *> &);
		virtual void target(Method::Array<Method::LocalInfo> &);
		virtual void target(ProtoList &);
		virtual void target(Method::Array<hkbInternal::hksInstruction const > &);
		virtual void target(ResumeData_Closure &);
		virtual void pre(LuaPlus::LuaObject *);
		virtual void pre(StructProto * &);
		virtual void pre(InternString *);
		virtual void pre(HashTable *);
		virtual void pre(StructInst *);
		virtual void pre(UserData *);
		virtual void pre(cclosure *);
		virtual void pre(Method *);
		virtual void pre(WeakStack_Entry *);
		virtual void pre(lua_State *);
		virtual void pre(GarbageCollector::WeakStack &);
		virtual void pre(Method::LocalInfo &);
		virtual void pre(HksGlobal *);
		virtual void pre(UpValue *);
		virtual void pre(Method::DebugInfo *);
		virtual void pre(GarbageCollector &);
		virtual void pre(ApiStack &);
		virtual void pre(HksObject &);
		virtual void pre(StringTable &);
		virtual void pre(HksClosure::MethodCache &);
		virtual void pre(Method::Array<Method *> &);
		virtual void pre(CallStack::ActivationRecord &);
		virtual void pre(Method::Array<HksObject> &);
		virtual void pre(MemoryManager &);
		virtual void pre(GarbageCollector::GreyStack &);
		virtual void pre(CallStack &);
		virtual void pre(ResumeData_Entry &);
		virtual void pre(ResumeData_State &);
		virtual void pre(GarbageCollector::ResumeStack &);
		virtual void pre(ResumeData_Table &);
		virtual void pre(ResumeData_CClosure &);
		virtual void pre(ResumeData_Userdata &);
		virtual void pre(HksClosure *);
		virtual void pre(Method::Array<unsigned int> &);
		virtual void pre(Method::Array<InternString *> &);
		virtual void pre(Method::Array<Method::LocalInfo> &);
		virtual void pre(ProtoList &);
		virtual void pre(Method::Array<hkbInternal::hksInstruction const > &);
		virtual void pre(ResumeData_Closure &);
		virtual void post(LuaPlus::LuaObject *);
		virtual void post(StructProto * &);
		virtual void post(InternString *);
		virtual void post(HashTable *);
		virtual void post(StructInst *);
		virtual void post(UserData *);
		virtual void post(cclosure *);
		virtual void post(Method *);
		virtual void post(WeakStack_Entry *);
		virtual void post(lua_State *);
		virtual void post(GarbageCollector::WeakStack &);
		virtual void post(Method::LocalInfo &);
		virtual void post(HksGlobal *);
		virtual void post(UpValue *);
		virtual void post(Method::DebugInfo *);
		virtual void post(GarbageCollector &);
		virtual void post(ApiStack &);
		virtual void post(HksObject &);
		virtual void post(StringTable &);
		virtual void post(HksClosure::MethodCache &);
		virtual void post(Method::Array<Method *> &);
		virtual void post(CallStack::ActivationRecord &);
		virtual void post(Method::Array<HksObject> &);
		virtual void post(MemoryManager &);
		virtual void post(GarbageCollector::GreyStack &);
		virtual void post(CallStack &);
		virtual void post(ResumeData_Entry &);
		virtual void post(ResumeData_State &);
		virtual void post(GarbageCollector::ResumeStack &);
		virtual void post(ResumeData_Table &);
		virtual void post(ResumeData_CClosure &);
		virtual void post(ResumeData_Userdata &);
		virtual void post(HksClosure *);
		virtual void post(Method::Array<unsigned int> &);
		virtual void post(Method::Array<InternString *> &);
		virtual void post(Method::Array<Method::LocalInfo> &);
		virtual void post(ProtoList &);
		virtual void post(Method::Array<hkbInternal::hksInstruction const > &);
		virtual void post(ResumeData_Closure &);
		template<class T> void visit_item(T* obj);
	public:
		hkbInternal::hks::Visitor::Node* visited;
		hkbInternal::lua_State* m_state;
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
	struct HashTable : public hkbInternal::hks::ChunkHeader
	{
		class Node;
		hkbInternal::hks::Metatable* m_meta;
		unsigned int m_version;
		unsigned int m_mask;
		hkbInternal::hks::HashTable::Node* m_hashPart;
		hkbInternal::HksObject* m_arrayPart;
		unsigned int m_arraySize;
		hkbInternal::hks::HashTable::Node* m_freeNode;
		hkbInternal::hks::HashTable::Node* m_lastNode;
	};
}}
namespace hkbInternal { namespace hks {
	class StructInst : public hkbInternal::hks::ChunkHeader
	{
	public:
		hkbInternal::HksValue m_slotStorage[2];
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
	enum StructSlotType {};
	class StructSlot
	{
	public:
		hkbInternal::hks::InternString* m_name;
		unsigned short m_protoIndex;
		unsigned char m_type;
		hkbInternal::hks::StructSlotType m_specialSlot;
		unsigned char m_slotIndex;
		unsigned char m_slotPosIndex;
	};
	class StructProto
	{
	public:
		unsigned __int64 m_slotsSize;
		int m_hasMeta;
		int m_hasBacking;
		int m_isForward;
		unsigned short m_protoIndex;
		hkbInternal::hks::InternString* m_name;
		hkbInternal::hks::StructSlot m_slots[1];
	};
}}
namespace hkbInternal { namespace hks {
static inline HksObject getSlotValue(const StructInst* obj, const StructSlot& slot)
{
    unsigned __int64 pos = slot.m_slotPosIndex;
    unsigned __int64 lo = pos & 7;
    unsigned __int64 hi = pos & ~7ull;
    HksObject r;
    r.t = ((const unsigned char*)obj + lo)[0x10 + hi * 8] & 0xf;
    r.v.ptr = obj->m_slotStorage[pos].ptr;
    return r;
}
void Visitor::visit_children(StructInst* obj)
{
    const StructProto* proto = (const StructProto*)obj->m_slotStorage[1].ptr;
    for (unsigned __int64 i = 0; i < proto->m_slotsSize; ++i)
    {
        const StructSlot& slot = proto->m_slots[(unsigned char)i];
        if (slot.m_specialSlot == ::hkbInternal::hks::HKS_SLOT_NORMAL)
        {
            HksObject val = getSlotValue(obj, slot);
            if ((val.t & 0xf) != 0)
            {
                HksObject key;
                key.t = 4;
                key.v.str = slot.m_name;
                target(key); pre(key); visit_children(key); post(key);
                target(val); pre(val); visit_children(val); post(val);
            }
        }
    }
    if (proto->m_hasBacking)
    {
        HashTable* t = obj->m_slotStorage[3].table;
        if (t)
            visit_item(t);
    }
    if (proto->m_hasMeta)
    {
        void* m = obj->m_slotStorage[proto->m_slots[1].m_slotPosIndex].ptr;
        if (m)
        {
            if ((unsigned __int64)m & 1)
                visit_item((StructInst*)((unsigned __int64)m & ~1ull));
            else
                visit_item(m);
        }
    }
}
}}
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_StructInst

// @f4 0x141a351d0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.cpp:196
namespace ns_hkbInternal_hks_Visitor_visit_children_HksGlobal {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Visitor;
struct HksGlobal;

struct Visitor
{
    void visit_children(HksGlobal* obj);
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(void*);
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void* vf22(void*);
    virtual void* vf23(void*);
    virtual void vf24();
    virtual void* vf25(void*);
    virtual void* vf26(void*);
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void* vf41(void*);
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void* vf61(void*);
    virtual void* vf62(void*);
    virtual void vf63();
    virtual void* vf64(void*);
    virtual void* vf65(void*);
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void* vf80(void*);
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void* vf100(void*);
    virtual void* vf101(void*);
    virtual void vf102();
    virtual void* vf103(void*);
    virtual void* vf104(void*);
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void* vf119(void*);
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void* vf139(void*);
    virtual void* vf140(void*);
    virtual void vf141();
    virtual void* vf142(void*);
    virtual void* vf143(void*);
};

struct HksGlobal
{
    uint8_t pad0[0x58];
    unsigned char m58; // +0x58
    uint8_t pad59[0x14f];
    unsigned char m1a8; // +0x1a8
    uint8_t pad1a9[0x1f];
    unsigned char m1c8; // +0x1c8
    uint8_t pad1c9[0xf];
    unsigned char m1d8; // +0x1d8
    uint8_t pad1d9[0x9];
    unsigned short m1e2; // +0x1e2
    uint8_t pad1e4[0x4];
    void* m1e8; // +0x1e8
    uint8_t pad1f0[0x8];
    void* m1f8; // +0x1f8
    void* m200; // +0x200
    uint8_t pad208[0x380];
    void* m588; // +0x588
};

void* hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_HashTable(Visitor*, void*);
void* hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_UserData(Visitor*, void*);
void* hkbInternal_hks_Visitor_visit_item_hkbInternal_lua_State(Visitor*, void*);
void hkbInternal_hks_Visitor_visit_item_hkbInternal_LuaPlus_LuaObject(Visitor*, void*);

// src: PC_PDB_2019 0x141a351d0
void Visitor::visit_children(HksGlobal* obj)
{
    this->vf65(obj);
    this->vf104(obj);
    this->vf26(obj);
    this->vf143(obj);
    this->vf64(&obj->m58);
    this->vf103(&obj->m58);
    this->vf25(&obj->m58);
    this->vf142(&obj->m58);
    this->vf61(&obj->m1a8);
    this->vf100(&obj->m1a8);
    this->vf22(&obj->m1a8);
    this->vf139(&obj->m1a8);
    this->vf62(&obj->m1c8);
    this->vf101(&obj->m1c8);
    this->vf23(&obj->m1c8);
    this->vf140(&obj->m1c8);
    hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_UserData(this, obj->m1f8);
    hkbInternal_hks_Visitor_visit_item_hkbInternal_lua_State(this, obj->m200);
    hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_HashTable(this, obj->m1e8);
    if (obj->m1e2 > 0)
    {
        this->vf41(&obj->m1d8);
        this->vf80(&obj->m1d8);
        this->vf2(&obj->m1d8);
        this->vf119(&obj->m1d8);
    }
    hkbInternal_hks_Visitor_visit_item_hkbInternal_LuaPlus_LuaObject(this, obj->m588);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_HksGlobal

// @f4 0x141a353a0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.cpp:231
namespace ns_hkbInternal_hks_Visitor_visit_children_LuaPlus {
struct LuaObject;
struct Visitor;

struct LuaObject
{
    void* m_state; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    void* m_next; // +0x18
    void* m_prev; // +0x20
};

struct Visitor
{
    virtual void reset();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23(void*);
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62(void*);
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101(void*);
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140(void*);
};

void hkbInternal_hks_Visitor_visit_item_hkbInternal_lua_State(void*, void*);
void hkbInternal_hks_Visitor_visit_item_hkbInternal_LuaPlus_LuaObject(void*, void*);

void hkbInternal_hks_Visitor_visit_children_LuaPlus(Visitor* apArg1, LuaObject* obj)
{
    hkbInternal_hks_Visitor_visit_item_hkbInternal_lua_State(apArg1, obj->m_state);
    apArg1->vf62(&obj->m8);
    apArg1->vf101(&obj->m8);
    apArg1->vf23(&obj->m8);
    apArg1->vf140(&obj->m8);
    hkbInternal_hks_Visitor_visit_item_hkbInternal_LuaPlus_LuaObject(apArg1, obj->m_next);
    hkbInternal_hks_Visitor_visit_item_hkbInternal_LuaPlus_LuaObject(apArg1, obj->m_prev);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_LuaPlus

// @f4 0x141a35430  Havok/script/vm/virtualmachine/visitors/HeapVisitor.cpp:241
namespace ns_hkbInternal_hks_Visitor_visit_children_MemoryManager {
namespace hkbInternal {
namespace hks {

class MemoryManager;

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void visit_children(MemoryManager& obj);
};

}
}

// The base visitor does not descend into the memory manager.
// src: PC_PDB_2019 0x141a35430
void hkbInternal::hks::Visitor::visit_children(MemoryManager& obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_MemoryManager

// @f4 0x141a35440  Havok/script/vm/virtualmachine/visitors/HeapVisitor.cpp:246
namespace ns_hkbInternal_hks_Visitor_visit_children_GarbageCollector {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void hkbInternal_hks_Visitor_visit_item_hkbInternal_lua_State(uint64_t, uint64_t);

void hkbInternal_hks_Visitor_visit_children_GarbageCollector(int64_t *self,int64_t obj)
{
  hkbInternal_hks_Visitor_visit_item_hkbInternal_lua_State((uint64_t)(self), (uint64_t)(*(uint64_t *)(obj + 0x48)));
  ((Callback2V)(*(uint64_t *)(*self + 0x1b0)))((uint64_t)(self), (uint64_t)(obj + 0x68));
  ((Callback2V)(*(uint64_t *)(*self + 0x2e8)))((uint64_t)(self), (uint64_t)(obj + 0x68));
  ((Callback2V)(*(uint64_t *)(*self + 0x78)))((uint64_t)(self), (uint64_t)(obj + 0x68));
  ((Callback2V)(*(uint64_t *)(*self + 0x420)))((uint64_t)(self), (uint64_t)(obj + 0x68));
  ((Callback2V)(*(uint64_t *)(*self + 0x228)))((uint64_t)(self), (uint64_t)(obj + 0xa8));
  ((Callback2V)(*(uint64_t *)(*self + 0x360)))((uint64_t)(self), (uint64_t)(obj + 0xa8));
  ((Callback2V)(*(uint64_t *)(*self + 0xf8)))((uint64_t)(self), (uint64_t)(obj + 0xa8));
  ((Callback2V)(*(uint64_t *)(*self + 0x498)))((uint64_t)(self), (uint64_t)(obj + 0xa8));
  ((Callback2V)(*(uint64_t *)(*self + 0x220)))((uint64_t)(self), (uint64_t)(obj + 0x78));
  ((Callback2V)(*(uint64_t *)(*self + 0x358)))((uint64_t)(self), (uint64_t)(obj + 0x78));
  ((Callback2V)(*(uint64_t *)(*self + 0xf0)))((uint64_t)(self), (uint64_t)(obj + 0x78));
  ((Callback2V)(*(uint64_t *)(*self + 0x490)))((uint64_t)(self), (uint64_t)(obj + 0x78));
  ((Callback2V)(*(uint64_t *)(*self + 0x1f0)))((uint64_t)(self), (uint64_t)(obj + 0xc0));
  ((Callback2V)(*(uint64_t *)(*self + 0x328)))((uint64_t)(self), (uint64_t)(obj + 0xc0));
  ((Callback2V)(*(uint64_t *)(*self + 0xb8)))((uint64_t)(self), (uint64_t)(obj + 0xc0));
  ((Callback2V)(*(uint64_t *)(*self + 0x460)))((uint64_t)(self), (uint64_t)(obj + 0xc0));
  ((Callback2V)(*(uint64_t *)(*self + 0x1f0)))((uint64_t)(self), (uint64_t)(obj + 0xe8));
  ((Callback2V)(*(uint64_t *)(*self + 0x328)))((uint64_t)(self), (uint64_t)(obj + 0xe8));
  ((Callback2V)(*(uint64_t *)(*self + 0xb8)))((uint64_t)(self), (uint64_t)(obj + 0xe8));
                     ((Callback2V)(*(uint64_t *)(*self + 0x460)))((uint64_t)(self), (uint64_t)(obj + 0xe8));
  return;
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_GarbageCollector

// @f4 0x141a355e0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.cpp:261
typedef void (*Callback2V)(uint64_t, uint64_t);

void hkbInternal_hks_Visitor_visit_children_ApiStack(int64_t *self,int64_t *obj)
{
  int64_t value1;

  value1 = obj[3];
  if (value1 != *obj) {
    do {
      ((Callback2V)(*(uint64_t *)(*self + 0x1f0)))((uint64_t)(self), (uint64_t)(value1));
      ((Callback2V)(*(uint64_t *)(*self + 0x328)))((uint64_t)(self), (uint64_t)(value1));
      ((Callback2V)(*(uint64_t *)(*self + 0xb8)))((uint64_t)(self), (uint64_t)(value1));
      ((Callback2V)(*(uint64_t *)(*self + 0x460)))((uint64_t)(self), (uint64_t)(value1));
      value1 = value1 + 0x10;
    } while (value1 != *obj);
  }
  return;
}

// @f4 0x141a35660  Havok/script/vm/virtualmachine/visitors/HeapVisitor.cpp:271
namespace ns_hkbInternal_hks_Visitor_visit_children_HksObject {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?visit_children@Visitor@hks@hkbInternal@@MEAAXAEAUHksObject@3@@Z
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
	class Visitor;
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
	class Visitor
	{
	public:
		class Node;
		virtual ~Visitor();
	protected:
		virtual void visit_children(hkbInternal::HksObject & obj);
		template<class T> void visit_item(T* obj);
	public:
		hkbInternal::hks::Visitor::Node* visited;
		hkbInternal::lua_State* m_state;
	};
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
namespace hkbInternal { namespace hks {
	struct cclosure : public hkbInternal::hks::ChunkHeader
	{
		void* m_function;
		hkbInternal::hks::HashTable* m_env;
		short m_numUpvalues;
		short m_flags;
		hkbInternal::hks::InternString* m_name;
		hkbInternal::HksObject m_upvalues[1];
	};
}}
namespace hkbInternal { namespace hks {
	struct HksClosure : public hkbInternal::hks::ChunkHeader
	{
		struct MethodCache;
		struct MethodCache
		{
			const hkbInternal::HksObject* consts;
			const hkbInternal::hksInstruction* inst;
			unsigned short m_numRegisters;
			unsigned char m_flags;
			unsigned char num_params;
		};
		hkbInternal::hks::Method* m_method;
		hkbInternal::hks::HashTable* m_env;
		unsigned char m_mayHaveUpvalues;
		hkbInternal::hks::HksClosure::MethodCache m_cache;
		hkbInternal::hks::UpValue* m_upvalues[1];
	};
}}
namespace hkbInternal { namespace hks {
	struct UserData : public hkbInternal::hks::ChunkHeader
	{
		hkbInternal::hks::HashTable* m_env;
		hkbInternal::hks::Metatable* m_meta;
		char m_data[8];
	};
}}
namespace hkbInternal { namespace hks {
	struct HashTable : public hkbInternal::hks::ChunkHeader
	{
		class Node;
		hkbInternal::hks::Metatable* m_meta;
		unsigned int m_version;
		unsigned int m_mask;
		hkbInternal::hks::HashTable::Node* m_hashPart;
		hkbInternal::HksObject* m_arrayPart;
		unsigned int m_arraySize;
		hkbInternal::hks::HashTable::Node* m_freeNode;
		hkbInternal::hks::HashTable::Node* m_lastNode;
	};
}}
namespace hkbInternal { namespace hks {
	class StructInst : public hkbInternal::hks::ChunkHeader
	{
	public:
		hkbInternal::HksValue m_slotStorage[2];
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
void Visitor::visit_children(HksObject& obj)
{
    switch ((int)obj.t & 0xf)
    {
    case 4:
        visit_item(obj.v.str);
        break;
    case 5:
        visit_item(obj.v.table);
        break;
    case 12:
        visit_item(obj.v.tstruct);
        break;
    case 7:
        visit_item(obj.v.userData);
        break;
    case 8:
        visit_item(obj.v.thread);
        break;
    case 9:
        visit_item(obj.v.closure);
        break;
    case 10:
        visit_item(obj.v.cClosure);
        break;
    default:
        break;
    }
}
}}
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_HksObject

// @f4 0x141a35700  Havok/script/vm/virtualmachine/visitors/HeapVisitor.cpp:300
namespace ns_hkbInternal_hks_Visitor_visit_children_StringTable {
struct InternString
{
    uint64_t dummy;
};

struct StringTable
{
    InternString** m_data;
    uint32_t m_count;
    uint32_t m_mask;
};

void hkbInternal_hks_Visitor_addToVisitedList(int64_t a1, uint64_t a2);
uint64_t hkbInternal_hks_Visitor_Node_contains(uint64_t* a1, uint64_t a2);

struct Node
{
    const void* obj;
    Node* left;
    Node* right;
};

struct Visitor
{
    void** vtbl;
    Node* visited;

    void visit_children(StringTable& obj) const;
};

void Visitor::visit_children(StringTable& obj) const
{
    for (uint32_t i = 0; i < obj.m_mask + 1; ++i)
    {
        if (obj.m_data[obj.m_mask & i] != 0)
        {
            InternString* s = obj.m_data[obj.m_mask & i];
            ((void (*)(const Visitor*, const void*))vtbl[0x268 / 8])(this, s);
            if (s != 0)
            {
                Node* node = visited;
                if (node != 0)
                {
                    const void* val = node->obj;
                    char found;
                    if (s < val && node->left != 0)
                    {
                        found = (char)hkbInternal_hks_Visitor_Node_contains((uint64_t*)node->left, (uint64_t)s);
                    }
                    else if (s > val && node->right != 0)
                    {
                        found = (char)hkbInternal_hks_Visitor_Node_contains((uint64_t*)node->right, (uint64_t)s);
                    }
                    else
                    {
                        found = (s == val);
                    }
                    if (found != 0)
                    {
                        continue;
                    }
                }
                hkbInternal_hks_Visitor_addToVisitedList((int64_t)this, (uint64_t)s);
                ((void (*)(const Visitor*, const void*))vtbl[0x3a0 / 8])(this, s);
                ((void (*)(const Visitor*, const void*))vtbl[0x130 / 8])(this, s);
                ((void (*)(const Visitor*, const void*))vtbl[0x4d8 / 8])(this, s);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_StringTable

// @f4 0x141a35810  Havok/script/vm/virtualmachine/visitors/HeapVisitor.cpp:313
namespace ns_hkbInternal_hks_Visitor_visit_children_MethodCache {
namespace hkbInternal {

// src: PC_PDB_2019 (hkbInternal::HksObject)
struct HksObject {
    uint8_t m_data[16];
};

namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Method)
class Method {
public:
    // src: PC_PDB_2019 (hkbInternal::hks::Method::Array<T>), 16 bytes
    template <class T>
    class Array {
    public:
        uint8_t m_data[16];
    };
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void visit_children(Method::Array<hkbInternal::HksObject>& obj);
};

}
}

// The base visitor does not descend into arrays.
// src: PC_PDB_2019 0x141a35810
void hkbInternal::hks::Visitor::visit_children(hkbInternal::hks::Method::Array<hkbInternal::HksObject>& obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_MethodCache

// @f4 0x141a35820  Havok/script/vm/virtualmachine/visitors/HeapVisitor.cpp:320
namespace ns_hkbInternal_hks_Visitor_visit_children_hksInstruction {
namespace hkbInternal {

struct hksInstruction;

namespace hks {

struct Method {
    template <class T>
    struct Array;
};

struct Visitor {
    virtual void visit_children(Method::Array<const hkbInternal::hksInstruction>& obj);
};

} // namespace hks
} // namespace hkbInternal

// src: PC_PDB_2019 0x141a35820
void hkbInternal::hks::Visitor::visit_children(
    hkbInternal::hks::Method::Array<const hkbInternal::hksInstruction>&)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_hksInstruction

// @f4 0x141a35830  Havok/script/vm/virtualmachine/visitors/HeapVisitor.cpp:326
namespace ns_hkbInternal_hks_Visitor_visit_children_Array_HksObject {
// src: PC_PDB_2019 0x141a35830
// hkbInternal::hks::Visitor::visit_children, virtual function slot 19.
// The default implementation visits nothing.

namespace hkbInternal {

struct HksObject;

namespace hks {

namespace Method {

// src: PC_PDB_2019 (hkbInternal::hks::Method::Array<T>, 16 bytes: size at +0, data at +8)
template <class T>
struct Array {
    unsigned int size;
    T* data;
};

} // namespace Method

class Visitor {
protected:
    virtual void visit_children(Method::Array<hkbInternal::HksObject>& obj);
};

void Visitor::visit_children(Method::Array<hkbInternal::HksObject>& obj) {}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_Array_HksObject

// @f4 0x141a35840  Havok/script/vm/virtualmachine/visitors/HeapVisitor.cpp:332
namespace ns_hkbInternal_hks_Visitor_visit_children_Method_Array {
typedef uint64_t code_t(...);

void hkbInternal_hks_Visitor_addToVisitedList(int64_t a1, uint64_t a2);
uint64_t hkbInternal_hks_Visitor_Node_contains(uint64_t *a1, uint64_t a2);

void hkbInternal_hks_Visitor_visit_children_Method_Array(int64_t *self, uint32_t *obj)
{
    uint64_t u1;
    uint64_t *pu2;
    uint64_t u3;
    char c4;
    uint32_t u6;

    u6 = 0;
    if (*obj <= u6)
    {
        return;
    }
    do
    {
        u1 = *(uint64_t *)(*(int64_t *)(obj + 2) + (uint64_t)u6 * 8);
        (**(code_t **)(*self + 0x238))(self, u1);
        if (u1 != 0)
        {
            pu2 = (uint64_t *)self[1];
            if (pu2 != (uint64_t *)0x0)
            {
                u3 = *pu2;
                if ((u1 < u3) && (pu2[1] != 0))
                {
                    c4 = (char)(hkbInternal_hks_Visitor_Node_contains((uint64_t *)(pu2[1]), u1));
                }
                else if ((u1 > u3) && (pu2[2] != 0))
                {
                    c4 = (char)(hkbInternal_hks_Visitor_Node_contains((uint64_t *)(pu2[2]), u1));
                }
                else
                {
                    c4 = u1 == u3;
                }
                if (c4 != '\0')
                {
                    goto LAB;
                }
            }
            hkbInternal_hks_Visitor_addToVisitedList((int64_t)(self), u1);
            (**(code_t **)(*self + 0x370))(self, u1);
            (**(code_t **)(*self + 0x108))(self, u1);
            (**(code_t **)(*self + 0x4a8))(self, u1);
        }
LAB:
        ++u6;
    } while (u6 < *obj);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_Method_Array

// @f4 0x141a35930  Havok/script/vm/virtualmachine/visitors/HeapVisitor.cpp:343
typedef void (*Callback2V)(uint64_t, uint64_t);

void hkbInternal_hks_Visitor_visit_children_CallStack(int64_t *self,uint64_t *obj)
{
  uint64_t value1;

  value1 = *obj;
  if (value1 < obj[2]) {
    do {
      ((Callback2V)(*(uint64_t *)(*self + 0x1b8)))((uint64_t)(self), (uint64_t)(value1));
      ((Callback2V)(*(uint64_t *)(*self + 0x2f0)))((uint64_t)(self), (uint64_t)(value1));
      ((Callback2V)(*(uint64_t *)(*self + 0x80)))((uint64_t)(self), (uint64_t)(value1));
      ((Callback2V)(*(uint64_t *)(*self + 0x428)))((uint64_t)(self), (uint64_t)(value1));
      value1 = value1 + 0x18;
    } while (value1 < obj[2]);
  }
  return;
}

// @f4 0x141a359b0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.cpp:354
namespace ns_hkbInternal_hks_Visitor_visit_children_ActivationRecord {
namespace hkbInternal {
namespace hks {

struct CallStack {
    struct ActivationRecord {
        // src: PC_PDB_2019 0x141a359b0
    };
};

class Visitor {
public:
    virtual void visit_children(CallStack::ActivationRecord&);
};

} // namespace hks
} // namespace hkbInternal

// src: PC_PDB_2019 0x141a359b0
void hkbInternal::hks::Visitor::visit_children(CallStack::ActivationRecord&) {}
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_ActivationRecord

// @f4 0x141a359c0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.cpp:358
typedef void (*Callback2V)(uint64_t, uint64_t);

void hkbInternal_hks_Visitor_visit_children_ResumeStack(int64_t *self,int64_t *obj)
{
  int index;
  int64_t value2;

  index = 0;
  if (0 < (int)obj[1]) {
    do {
      value2 = (int64_t)index * 0x20 + *obj;
      ((Callback2V)(*(uint64_t *)(*self + 0x1a8)))((uint64_t)(self), (uint64_t)(value2));
      ((Callback2V)(*(uint64_t *)(*self + 0x2e0)))((uint64_t)(self), (uint64_t)(value2));
      ((Callback2V)(*(uint64_t *)(*self + 0x70)))((uint64_t)(self), (uint64_t)(value2));
      ((Callback2V)(*(uint64_t *)(*self + 0x418)))((uint64_t)(self), (uint64_t)(value2));
      index = index + 1;
    } while (index < (int)obj[1]);
  }
  return;
}

// @f4 0x141a35a50  Havok/script/vm/virtualmachine/visitors/HeapVisitor.cpp:369
void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_ResumeData_CClosure(void* self);
void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_ResumeData_Closure(void* self);
void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_ResumeData_State(void* self);
void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_ResumeData_Table(void* self);
void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_ResumeData_Userdata(void* self);

void hkbInternal_hks_Visitor_visit_children_ResumeData_Entry(void* self, int* mode)
{
    switch (*mode)
    {
    case 5:  hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_ResumeData_Table(self); break;
    case 7:  hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_ResumeData_Userdata(self); break;
    case 8:  hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_ResumeData_State(self); break;
    case 9:  hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_ResumeData_Closure(self); break;
    case 10: hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_ResumeData_CClosure(self); break;
    }
}

// @f4 0x141a35a90  Havok/script/vm/virtualmachine/visitors/HeapVisitor.cpp:382
namespace ns_hkbInternal_hks_Visitor_visit_children_ResumeData_State {
struct ResumeData_State;

struct ResumeData_State
{
    uint8_t pad0[0x8];
    void* m_state; // +0x8
    uint8_t pad10[0x8];
    void* m_pending; // +0x18
};

void hkbInternal_hks_Visitor_visit_item_hkbInternal_lua_State(void*, void*);
void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_UpValue(void*, void*);

void hkbInternal_hks_Visitor_visit_children_ResumeData_State(void* apArg1, ResumeData_State* obj)
{
    hkbInternal_hks_Visitor_visit_item_hkbInternal_lua_State(apArg1, obj->m_state);
    hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_UpValue(apArg1, obj->m_pending);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_ResumeData_State

// @f4 0x141a35ad0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.cpp:388
namespace ns_hkbInternal_hks_Visitor_visit_children_ResumeData_Table {
struct ResumeData_Table;

struct ResumeData_Table
{
    uint8_t pad0[0x8];
    void* m_table; // +0x8
};

void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_HashTable(void*, void*);

void hkbInternal_hks_Visitor_visit_children_ResumeData_Table(void* apArg1, ResumeData_Table* obj)
{
    hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_HashTable(apArg1, obj->m_table);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_ResumeData_Table

// @f4 0x141a35ae0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.cpp:393
namespace ns_hkbInternal_hks_Visitor_visit_children_ResumeData_Closure {
struct ResumeData_Closure;

struct ResumeData_Closure
{
    uint8_t pad0[0x8];
    void* m_closure; // +0x8
};

void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_HksClosure(void*, void*);

void hkbInternal_hks_Visitor_visit_children_ResumeData_Closure(void* apArg1, ResumeData_Closure* obj)
{
    hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_HksClosure(apArg1, obj->m_closure);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_ResumeData_Closure

// @f4 0x141a35af0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.cpp:398
namespace ns_hkbInternal_hks_Visitor_visit_children_ResumeData_CClosure {
struct ResumeData_CClosure;

struct ResumeData_CClosure
{
    uint8_t pad0[0x8];
    void* m_cclosure; // +0x8
};

void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_cclosure(void*, void*);

void hkbInternal_hks_Visitor_visit_children_ResumeData_CClosure(void* apArg1, ResumeData_CClosure* obj)
{
    hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_cclosure(apArg1, obj->m_cclosure);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_ResumeData_CClosure

// @f4 0x141a35b00  Havok/script/vm/virtualmachine/visitors/HeapVisitor.cpp:403
namespace ns_hkbInternal_hks_Visitor_visit_children_ResumeData_Userdata {
struct ResumeData_Userdata;

struct ResumeData_Userdata
{
    uint8_t pad0[0x8];
    void* m_data; // +0x8
};

void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_UserData(void*, void*);

void hkbInternal_hks_Visitor_visit_children_ResumeData_Userdata(void* apArg1, ResumeData_Userdata* obj)
{
    hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_UserData(apArg1, obj->m_data);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_ResumeData_Userdata

// @f4 0x141a35b10  Havok/script/vm/virtualmachine/visitors/HeapVisitor.cpp:408
namespace ns_hkbInternal_hks_Visitor_visit_children_DebugInfo {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_InternString(uint64_t, uint64_t);

void hkbInternal_hks_Visitor_visit_children_DebugInfo(int64_t *self,int64_t obj)
{
  ((Callback2V)(*(uint64_t *)(*self + 0x170)))((uint64_t)(self), (uint64_t)(obj + 8));
  ((Callback2V)(*(uint64_t *)(*self + 0x2a8)))((uint64_t)(self), (uint64_t)(obj + 8));
  ((Callback2V)(*(uint64_t *)(*self + 0x38)))((uint64_t)(self), (uint64_t)(obj + 8));
  ((Callback2V)(*(uint64_t *)(*self + 0x3e0)))((uint64_t)(self), (uint64_t)(obj + 8));
  ((Callback2V)(*(uint64_t *)(*self + 0x168)))((uint64_t)(self), (uint64_t)(obj + 0x18));
  ((Callback2V)(*(uint64_t *)(*self + 0x2a0)))((uint64_t)(self), (uint64_t)(obj + 0x18));
  ((Callback2V)(*(uint64_t *)(*self + 0x30)))((uint64_t)(self), (uint64_t)(obj + 0x18));
  ((Callback2V)(*(uint64_t *)(*self + 0x3d8)))((uint64_t)(self), (uint64_t)(obj + 0x18));
  hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_InternString((uint64_t)(self), (uint64_t)(*(uint64_t *)(obj + 0x28)));
  ((Callback2V)(*(uint64_t *)(*self + 0x160)))((uint64_t)(self), (uint64_t)(obj + 0x38));
  ((Callback2V)(*(uint64_t *)(*self + 0x298)))((uint64_t)(self), (uint64_t)(obj + 0x38));
  ((Callback2V)(*(uint64_t *)(*self + 0x28)))((uint64_t)(self), (uint64_t)(obj + 0x38));
                     ((Callback2V)(*(uint64_t *)(*self + 0x3d0)))((uint64_t)(self), (uint64_t)(obj + 0x38));
  return;
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_DebugInfo

// @f4 0x141a35c00  Havok/script/vm/virtualmachine/visitors/HeapVisitor.cpp:416
namespace ns_hkbInternal_hks_Visitor_visit_children_uint {
// src: PC_PDB_2019 0x141a35c00
// hkbInternal::hks::Visitor::visit_children, virtual function slot 7.
// The default implementation visits nothing.

namespace hkbInternal {

namespace hks {

namespace Method {

// src: PC_PDB_2019 (hkbInternal::hks::Method::Array<T>, 16 bytes: size at +0, data at +8)
template <class T>
struct Array {
    unsigned int size;
    T* data;
};

} // namespace Method

class Visitor {
protected:
    virtual void visit_children(Method::Array<unsigned int>& obj);
};

void Visitor::visit_children(Method::Array<unsigned int>& obj) {}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_uint

// @f4 0x141a35c10  Havok/script/vm/virtualmachine/visitors/HeapVisitor.cpp:445
namespace ns_hkbInternal_hks_Visitor_visit_children_Array_InternString {
typedef uint64_t code_t(...);

void hkbInternal_hks_Visitor_addToVisitedList(int64_t a1, uint64_t a2);
uint64_t hkbInternal_hks_Visitor_Node_contains(uint64_t *a1, uint64_t a2);

void hkbInternal_hks_Visitor_visit_children_InternString(int64_t *self, uint32_t *obj)
{
    uint64_t u1;
    uint64_t *pu2;
    uint64_t u3;
    char c4;
    uint32_t u6;

    u6 = 0;
    if (*obj <= u6)
    {
        return;
    }
    do
    {
        u1 = *(uint64_t *)(*(int64_t *)(obj + 2) + (uint64_t)u6 * 8);
        (**(code_t **)(*self + 0x268))(self, u1);
        if (u1 != 0)
        {
            pu2 = (uint64_t *)self[1];
            if (pu2 != (uint64_t *)0x0)
            {
                u3 = *pu2;
                if ((u1 < u3) && (pu2[1] != 0))
                {
                    c4 = (char)(hkbInternal_hks_Visitor_Node_contains((uint64_t *)(pu2[1]), u1));
                }
                else if ((u1 > u3) && (pu2[2] != 0))
                {
                    c4 = (char)(hkbInternal_hks_Visitor_Node_contains((uint64_t *)(pu2[2]), u1));
                }
                else
                {
                    c4 = u1 == u3;
                }
                if (c4 != '\0')
                {
                    goto LAB;
                }
            }
            hkbInternal_hks_Visitor_addToVisitedList((int64_t)(self), u1);
            (**(code_t **)(*self + 0x3a0))(self, u1);
            (**(code_t **)(*self + 0x130))(self, u1);
            (**(code_t **)(*self + 0x4d8))(self, u1);
        }
LAB:
        ++u6;
    } while (u6 < *obj);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_Array_InternString

// @f4 0x141a35d00  Havok/script/vm/virtualmachine/visitors/HeapVisitor.cpp:454
namespace ns_hkbInternal_hks_Visitor_visit_children_Array_LocalInfo {
struct ItemList {
    uint32_t count;
    uint32_t unk04;
    void* items;
};

struct Visitor {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* item);
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158(void* item);
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290(void* item);
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual void unk2b8();
    virtual void unk2c0();
    virtual void unk2c8();
    virtual void unk2d0();
    virtual void unk2d8();
    virtual void unk2e0();
    virtual void unk2e8();
    virtual void unk2f0();
    virtual void unk2f8();
    virtual void unk300();
    virtual void unk308();
    virtual void unk310();
    virtual void unk318();
    virtual void unk320();
    virtual void unk328();
    virtual void unk330();
    virtual void unk338();
    virtual void unk340();
    virtual void unk348();
    virtual void unk350();
    virtual void unk358();
    virtual void unk360();
    virtual void unk368();
    virtual void unk370();
    virtual void unk378();
    virtual void unk380();
    virtual void unk388();
    virtual void unk390();
    virtual void unk398();
    virtual void unk3a0();
    virtual void unk3a8();
    virtual void unk3b0();
    virtual void unk3b8();
    virtual void unk3c0();
    virtual void unk3c8(void* item);
};

void hkbInternal_hks_Visitor_visit_children_Array_LocalInfo(Visitor* processor, ItemList* obj)
{
    for (uint32_t i = 0; i < obj->count; ++i) {
        void* item = (uint8_t*)obj->items + ((uint64_t)i << 4);
        processor->unk158(item);
        processor->unk290(item);
        processor->unk20(item);
        processor->unk3c8(item);
    }
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_Array_LocalInfo

// @f4 0x141a35d90  Havok/script/vm/virtualmachine/visitors/HeapVisitor.cpp:463
namespace ns_hkbInternal_hks_Visitor_visit_children_Method_LocalInfo {
struct LocalInfo;

struct LocalInfo
{
    void* name; // +0x0
};

void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_InternString(void*, void*);

void hkbInternal_hks_Visitor_visit_children_Method_LocalInfo(void* apArg1, LocalInfo* obj)
{
    hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_InternString(apArg1, obj->name);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_Method_LocalInfo

// @f4 0x141a35da0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.cpp:423
namespace ns_hkbInternal_hks_Visitor_visit_children_StructProto {
namespace hkbInternal {
namespace hks {

class InternString;
struct lua_State;

struct StructSlot {
    InternString* m_object;
    unsigned __int64 m_pad[2];
};

class StructProto {
public:
    unsigned __int64 m_slotsSize;
    int m_hasMeta;
    int m_hasBacking;
    int m_isForward;
    unsigned short m_protoIndex;
    InternString* m_name;
    StructSlot m_slots[1];
};

class Visitor {
public:
    struct Node {
        void* m_value;
        Node* m_left;
        Node* m_right;
        bool contains(const void* key);
    };

    static bool containsNode(const Node* node, const void* key) {
        if (reinterpret_cast<uintptr_t>(key) < reinterpret_cast<uintptr_t>(node->m_value) && node->m_left)
            return node->m_left->contains(key);
        if (reinterpret_cast<uintptr_t>(key) > reinterpret_cast<uintptr_t>(node->m_value) && node->m_right)
            return node->m_right->contains(key);
        return key == node->m_value;
    }

    virtual void vf0() = 0;
    virtual void vf1() = 0;
    virtual void vf2() = 0;
    virtual void vf3() = 0;
    virtual void vf4() = 0;
    virtual void vf5() = 0;
    virtual void vf6() = 0;
    virtual void vf7() = 0;
    virtual void vf8() = 0;
    virtual void vf9() = 0;
    virtual void vf10() = 0;
    virtual void vf11() = 0;
    virtual void vf12() = 0;
    virtual void vf13() = 0;
    virtual void vf14() = 0;
    virtual void vf15() = 0;
    virtual void vf16() = 0;
    virtual void vf17() = 0;
    virtual void vf18() = 0;
    virtual void vf19() = 0;
    virtual void vf20() = 0;
    virtual void vf21() = 0;
    virtual void vf22() = 0;
    virtual void vf23() = 0;
    virtual void vf24() = 0;
    virtual void vf25() = 0;
    virtual void vf26() = 0;
    virtual void vf27() = 0;
    virtual void vf28() = 0;
    virtual void vf29() = 0;
    virtual void vf30() = 0;
    virtual void vf31() = 0;
    virtual void vf32() = 0;
    virtual void vf33() = 0;
    virtual void vf34() = 0;
    virtual void vf35() = 0;
    virtual void vf36() = 0;
    virtual void vf37() = 0;
    virtual void slot38(const void* key) = 0;  // 0x130
    virtual void vf39() = 0;
    virtual void vf40() = 0;
    virtual void vf41() = 0;
    virtual void vf42() = 0;
    virtual void vf43() = 0;
    virtual void vf44() = 0;
    virtual void vf45() = 0;
    virtual void vf46() = 0;
    virtual void vf47() = 0;
    virtual void vf48() = 0;
    virtual void vf49() = 0;
    virtual void vf50() = 0;
    virtual void vf51() = 0;
    virtual void vf52() = 0;
    virtual void vf53() = 0;
    virtual void vf54() = 0;
    virtual void vf55() = 0;
    virtual void vf56() = 0;
    virtual void vf57() = 0;
    virtual void vf58() = 0;
    virtual void vf59() = 0;
    virtual void vf60() = 0;
    virtual void vf61() = 0;
    virtual void vf62() = 0;
    virtual void vf63() = 0;
    virtual void vf64() = 0;
    virtual void vf65() = 0;
    virtual void vf66() = 0;
    virtual void vf67() = 0;
    virtual void vf68() = 0;
    virtual void vf69() = 0;
    virtual void vf70() = 0;
    virtual void vf71() = 0;
    virtual void vf72() = 0;
    virtual void vf73() = 0;
    virtual void vf74() = 0;
    virtual void vf75() = 0;
    virtual void vf76() = 0;
    virtual void slot77(const void* key) = 0;  // 0x268
    virtual void vf78() = 0;
    virtual void vf79() = 0;
    virtual void vf80() = 0;
    virtual void vf81() = 0;
    virtual void vf82() = 0;
    virtual void vf83() = 0;
    virtual void vf84() = 0;
    virtual void vf85() = 0;
    virtual void vf86() = 0;
    virtual void vf87() = 0;
    virtual void vf88() = 0;
    virtual void vf89() = 0;
    virtual void vf90() = 0;
    virtual void vf91() = 0;
    virtual void vf92() = 0;
    virtual void vf93() = 0;
    virtual void vf94() = 0;
    virtual void vf95() = 0;
    virtual void vf96() = 0;
    virtual void vf97() = 0;
    virtual void vf98() = 0;
    virtual void vf99() = 0;
    virtual void vf100() = 0;
    virtual void vf101() = 0;
    virtual void vf102() = 0;
    virtual void vf103() = 0;
    virtual void vf104() = 0;
    virtual void vf105() = 0;
    virtual void vf106() = 0;
    virtual void vf107() = 0;
    virtual void vf108() = 0;
    virtual void vf109() = 0;
    virtual void vf110() = 0;
    virtual void vf111() = 0;
    virtual void vf112() = 0;
    virtual void vf113() = 0;
    virtual void vf114() = 0;
    virtual void vf115() = 0;
    virtual void slot116(const void* key) = 0; // 0x3a0
    virtual void vf117() = 0;
    virtual void vf118() = 0;
    virtual void vf119() = 0;
    virtual void vf120() = 0;
    virtual void vf121() = 0;
    virtual void vf122() = 0;
    virtual void vf123() = 0;
    virtual void vf124() = 0;
    virtual void vf125() = 0;
    virtual void vf126() = 0;
    virtual void vf127() = 0;
    virtual void vf128() = 0;
    virtual void vf129() = 0;
    virtual void vf130() = 0;
    virtual void vf131() = 0;
    virtual void vf132() = 0;
    virtual void vf133() = 0;
    virtual void vf134() = 0;
    virtual void vf135() = 0;
    virtual void vf136() = 0;
    virtual void vf137() = 0;
    virtual void vf138() = 0;
    virtual void vf139() = 0;
    virtual void vf140() = 0;
    virtual void vf141() = 0;
    virtual void vf142() = 0;
    virtual void vf143() = 0;
    virtual void vf144() = 0;
    virtual void vf145() = 0;
    virtual void vf146() = 0;
    virtual void vf147() = 0;
    virtual void vf148() = 0;
    virtual void vf149() = 0;
    virtual void vf150() = 0;
    virtual void vf151() = 0;
    virtual void vf152() = 0;
    virtual void vf153() = 0;
    virtual void vf154() = 0;
    virtual void slot155(const void* key) = 0; // 0x4d8

protected:
    virtual void visit_children(StructProto*& obj);

    template <class T>
    void visit_item(T* item) {
        slot77(item);
        if (!item) return;
        if (visited && containsNode(visited, item)) return;
        addToVisitedList(item);
        slot116(item);
        slot38(item);
        slot155(item);
    }

    void addToVisitedList(const void* key);
    Node* visited;      // +8
    lua_State* m_state; // +16
};

} // namespace hks
} // namespace hkbInternal

// src: PC_PDB_2019 0x141a35da0
void hkbInternal::hks::Visitor::visit_children(hkbInternal::hks::StructProto*& obj) {
    visit_item(obj->m_name);
    for (unsigned __int64 i = 0; i < obj->m_slotsSize; ++i) {
        visit_item(obj->m_slots[(unsigned char)i].m_object);
    }
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_StructProto

// @f4 0x141a35eb0  Havok/script/vm/virtualmachine/visitors/HeapVisitor.cpp:436
namespace ns_hkbInternal_hks_Visitor_visit_children_ProtoList {
namespace hkbInternal {
namespace hks {

struct StructProto;
struct lua_State;

struct ProtoList {
    StructProto** m_protoList;
    unsigned short m_protoSize;
    unsigned short m_protoAllocSize;
};

class Visitor {
public:
    struct Node {
        void* m_value;
        Node* m_left;
        Node* m_right;
        bool contains(const void* key);
    };

    static bool containsNode(const Node* node, const void* key) {
        if (reinterpret_cast<uintptr_t>(key) < reinterpret_cast<uintptr_t>(node->m_value) && node->m_left)
            return node->m_left->contains(key);
        if (reinterpret_cast<uintptr_t>(key) > reinterpret_cast<uintptr_t>(node->m_value) && node->m_right)
            return node->m_right->contains(key);
        return key == node->m_value;
    }

    virtual void vf0() = 0;
    virtual void vf1() = 0;
    virtual void vf2() = 0;
    virtual void slot3(void** item) = 0;  // 0x18
    virtual void vf4() = 0;
    virtual void vf5() = 0;
    virtual void vf6() = 0;
    virtual void vf7() = 0;
    virtual void vf8() = 0;
    virtual void vf9() = 0;
    virtual void vf10() = 0;
    virtual void vf11() = 0;
    virtual void vf12() = 0;
    virtual void vf13() = 0;
    virtual void vf14() = 0;
    virtual void vf15() = 0;
    virtual void vf16() = 0;
    virtual void vf17() = 0;
    virtual void vf18() = 0;
    virtual void vf19() = 0;
    virtual void vf20() = 0;
    virtual void vf21() = 0;
    virtual void vf22() = 0;
    virtual void vf23() = 0;
    virtual void vf24() = 0;
    virtual void vf25() = 0;
    virtual void vf26() = 0;
    virtual void vf27() = 0;
    virtual void vf28() = 0;
    virtual void vf29() = 0;
    virtual void vf30() = 0;
    virtual void vf31() = 0;
    virtual void vf32() = 0;
    virtual void vf33() = 0;
    virtual void vf34() = 0;
    virtual void vf35() = 0;
    virtual void vf36() = 0;
    virtual void vf37() = 0;
    virtual void vf38() = 0;
    virtual void vf39() = 0;
    virtual void vf40() = 0;
    virtual void vf41() = 0;
    virtual void slot42(void** item) = 0;  // 0x150
    virtual void vf43() = 0;
    virtual void vf44() = 0;
    virtual void vf45() = 0;
    virtual void vf46() = 0;
    virtual void vf47() = 0;
    virtual void vf48() = 0;
    virtual void vf49() = 0;
    virtual void vf50() = 0;
    virtual void vf51() = 0;
    virtual void vf52() = 0;
    virtual void vf53() = 0;
    virtual void vf54() = 0;
    virtual void vf55() = 0;
    virtual void vf56() = 0;
    virtual void vf57() = 0;
    virtual void vf58() = 0;
    virtual void vf59() = 0;
    virtual void vf60() = 0;
    virtual void vf61() = 0;
    virtual void vf62() = 0;
    virtual void vf63() = 0;
    virtual void vf64() = 0;
    virtual void vf65() = 0;
    virtual void vf66() = 0;
    virtual void vf67() = 0;
    virtual void vf68() = 0;
    virtual void vf69() = 0;
    virtual void vf70() = 0;
    virtual void vf71() = 0;
    virtual void vf72() = 0;
    virtual void vf73() = 0;
    virtual void vf74() = 0;
    virtual void vf75() = 0;
    virtual void vf76() = 0;
    virtual void vf77() = 0;
    virtual void vf78() = 0;
    virtual void vf79() = 0;
    virtual void vf80() = 0;
    virtual void slot81(void** item) = 0;  // 0x288
    virtual void vf82() = 0;
    virtual void vf83() = 0;
    virtual void vf84() = 0;
    virtual void vf85() = 0;
    virtual void vf86() = 0;
    virtual void vf87() = 0;
    virtual void vf88() = 0;
    virtual void vf89() = 0;
    virtual void vf90() = 0;
    virtual void vf91() = 0;
    virtual void vf92() = 0;
    virtual void vf93() = 0;
    virtual void vf94() = 0;
    virtual void vf95() = 0;
    virtual void vf96() = 0;
    virtual void vf97() = 0;
    virtual void vf98() = 0;
    virtual void vf99() = 0;
    virtual void vf100() = 0;
    virtual void vf101() = 0;
    virtual void vf102() = 0;
    virtual void vf103() = 0;
    virtual void vf104() = 0;
    virtual void vf105() = 0;
    virtual void vf106() = 0;
    virtual void vf107() = 0;
    virtual void vf108() = 0;
    virtual void vf109() = 0;
    virtual void vf110() = 0;
    virtual void vf111() = 0;
    virtual void vf112() = 0;
    virtual void vf113() = 0;
    virtual void vf114() = 0;
    virtual void vf115() = 0;
    virtual void vf116() = 0;
    virtual void vf117() = 0;
    virtual void vf118() = 0;
    virtual void vf119() = 0;
    virtual void slot120(void** item) = 0;  // 0x3c0

protected:
    virtual void visit_children(ProtoList& obj);

    void visit_item(void** pitem) {
        slot42(pitem);
        void* item = *pitem;
        if (!item) return;
        if (visited && containsNode(visited, item)) return;
        addToVisitedList(item);
        slot81(pitem);
        slot3(pitem);
        slot120(pitem);
    }

    void addToVisitedList(const void* key);
    Node* visited;      // +8
    lua_State* m_state; // +16
};

} // namespace hks
} // namespace hkbInternal

// src: PC_PDB_2019 0x141a35eb0
void hkbInternal::hks::Visitor::visit_children(hkbInternal::hks::ProtoList& obj) {
    for (uint64_t i = 0; i < obj.m_protoSize; ++i) {
        void* item = obj.m_protoList[i];
        visit_item(&item);
    }
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_ProtoList

// @f4 0x141a36070  Havok/script/vm/virtualmachine/visitors/HeapVisualizer.cpp:80
extern uint8_t hkbInternal_hks_Visitor_vftable[];
extern uint8_t hkbInternal_hks_HeapVisualizer_vftable[];
extern void hkbInternal_hksf_fclose(uint64_t, uint8_t);
extern void hkbInternal_hks_Visitor_reset(uint64_t);
extern void hkbInternal_hks_HeapVisualizer_write(uint64_t, uint64_t);

void hkbInternal_hks_HeapVisualizer_dtor(uint64_t *self)
{
  *self = reinterpret_cast<uint64_t>(hkbInternal_hks_HeapVisualizer_vftable);
  hkbInternal_hks_HeapVisualizer_write((uint64_t)(self), (uint64_t)("</havokscriptheap>\n"));
  hkbInternal_hksf_fclose((uint64_t)(self[3]), (uint8_t)(1));
  *self = reinterpret_cast<uint64_t>(hkbInternal_hks_Visitor_vftable);
  hkbInternal_hks_Visitor_reset((uint64_t)(self));
  return;
}

// @f4 0x141a360c0  Havok/script/vm/virtualmachine/visitors/HeapVisualizer.cpp:86
namespace ns_hkbInternal_hks_HeapVisualizer_pre_lua_State {
namespace hkbInternal
{
	struct HksObject
	{
		unsigned int t;
		unsigned int pad04;
		void* ptr;
	};

	// Whether a value is a garbage-collected object (no symbol yet).
	bool hkbInternal_hks_heavy(const HksObject* apObject);

	struct HksGlobal
	{
		unsigned char pad00[0x1d0];
		void* m_registry;
	};

	struct lua_State
	{
		unsigned char pad00[0x10];
		HksGlobal* m_global;
		unsigned char pad18[0x48 - 0x18];
		HksObject* m_top;
		unsigned char pad50[0x60 - 0x50];
		HksObject* m_base;
		unsigned char pad68[0x78 - 0x68];
		void* m_globalTable;
	};

	const char* hksi_hks_getname(lua_State* s);

	namespace hks
	{
		class HeapVisualizer
		{
		public:
			virtual void pre(lua_State* obj);

		private:
			void print_object_start(void* apObject, const char* apType);
			void write(const char* apFormat, ...);
			void print_link(void* apTarget, const char* apName);
			void print_field_link(int aiIndex, void* apTarget, bool abWeak);
		};
	}
}

// src: PC_PDB_2019 0x141a360c0
void hkbInternal::hks::HeapVisualizer::pre(lua_State* obj)
{
	print_object_start(obj, "lua_State");
	write("\t\t<name>%s</name>\n", hksi_hks_getname(obj));
	print_link(obj->m_global->m_registry, "Registry");
	print_link(obj->m_globalTable, "Global Table");
	int index = 1;
	for (HksObject* slot = obj->m_base; slot < obj->m_top; ++slot)
	{
		if (hkbInternal_hks_heavy(slot))
		{
			print_field_link(index, slot->ptr, false);
			++index;
		}
	}
	write("\t</object>\n");
}
}   // namespace ns_hkbInternal_hks_HeapVisualizer_pre_lua_State

// @f4 0x141a36350  Havok/script/vm/virtualmachine/visitors/HeapVisualizer.cpp:151
namespace ns_hkbInternal_hks_HeapVisualizer_pre_UserData {
// src: PC_PDB_2019 0x141a36350
extern const char str_size_lld_size[];
extern const char str_object_2[];
namespace hkbInternal {
struct HksObject { unsigned int t; unsigned long long v; };
namespace hks {
class ChunkHeader { public: unsigned long long m_bits; void* m_next; };
class HashTable;
struct UserData : ChunkHeader { HashTable* m_env; };
}
struct lua_State { char pad[0x70]; HksObject globals; };
namespace hks {
class HeapVisualizer {
public:
  char pad[0x18]; void* m_file; lua_State* m_root;
  friend void hkbInternal_hks_HeapVisualizer_pre_UserData(HeapVisualizer* self, UserData* obj);
private:
  void print_object_start(void* p, const char* name);
  void write(const char* fmt, ...);
  void print_link(void* p, const char* name);
};
void hkbInternal_hks_HeapVisualizer_pre_UserData(HeapVisualizer* self, UserData* obj)
{
  self->print_object_start(obj, "UserData");
  self->write(str_size_lld_size, (obj->m_bits >> 10) - 0x20);
  HashTable* env = obj->m_env;
  if (env != (HashTable*)self->m_root->globals.v)
    self->print_link(env, "environment");
  self->write(str_object_2);
}
}
}
}   // namespace ns_hkbInternal_hks_HeapVisualizer_pre_UserData

// @f4 0x141a363d0  Havok/script/vm/virtualmachine/visitors/HeapVisualizer.cpp:164
namespace ns_hkbInternal_hks_HeapVisualizer_pre_cclosure {
extern unsigned char str_object_2[];
extern unsigned char str_environment[];
extern unsigned char str_c_function[];
extern unsigned char str_upvalues_d_upvalues[];
void hkbInternal_hks_HeapVisualizer_write(__int64, __int64);
void hkbInternal_hks_HeapVisualizer_write(__int64, __int64, int);
void hkbInternal_hks_HeapVisualizer_print_object_start(__int64, __int64, __int64);
void hkbInternal_hks_HeapVisualizer_print_field_link(__int64, int, __int64, int);
void hkbInternal_hks_HeapVisualizer_print_link(__int64, __int64, __int64);
unsigned char hkbInternal_hks_heavy(__int64);

void hkbInternal_hks_HeapVisualizer_pre_cclosure(__int64 obj, __int64 obj2)
{
    __int64 cursor;
    unsigned int value;
    hkbInternal_hks_HeapVisualizer_print_object_start(obj, obj2, (__int64)str_c_function);
    hkbInternal_hks_HeapVisualizer_write(obj, (__int64)str_upvalues_d_upvalues, (int)(unsigned int)*(short*)(obj2 + 0x20));
    unsigned int index = 0;
    if ((short)(unsigned short)index < (short)*(unsigned short*)(obj2 + 0x20)) {
        cursor = obj2 + 48;
        do {
            if (cursor != 0) {
                if (hkbInternal_hks_heavy(cursor) != 0) {
                    hkbInternal_hks_HeapVisualizer_print_field_link(obj, index + 1, *(__int64*)(cursor + 8), 0);
                }
            }
            value = *(short*)(obj2 + 0x20);
            ++index;
            cursor += 16;
        } while ((int)index < (int)value);
    }
    __int64 value2 = *(__int64*)(obj2 + 0x18);
    if (value2 != *(__int64*)((char*)*(__int64*)(obj + 0x20) + 0x78)) {
        hkbInternal_hks_HeapVisualizer_print_link(obj, value2, (__int64)str_environment);
    }
    hkbInternal_hks_HeapVisualizer_write(obj, (__int64)str_object_2);
}
}   // namespace ns_hkbInternal_hks_HeapVisualizer_pre_cclosure

// @f4 0x141a36570  Havok/script/vm/virtualmachine/visitors/HeapVisualizer.cpp:213
namespace ns_hkbInternal_hks_HeapVisualizer_pre_Method {
namespace hkbInternal {
namespace hks {
class HeapVisualizer;
struct Method;
}
}
namespace hkbInternal {
namespace hks {
class HeapVisualizer {
protected:
    virtual void pre(hkbInternal::hks::Method * obj);
private:
    void write(char const *, ...);
    void print_object_start(void *, char const *);
    void print_field_link(int, void *, bool);
    void print_label(char const *);
};
}
}

// src: PC_PDB_2019 0x141a36570
void hkbInternal::hks::HeapVisualizer::pre(hkbInternal::hks::Method * obj)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)obj;
    int64_t v1;
    uint32_t v2;
    char *v3;
    char *v5;

    ((hkbInternal::hks::HeapVisualizer *)(self))->print_object_start((void *)(a1), (char const *)("Method"));
    v1 = *(int64_t *)(a1 + 0x48);
    v5 = "unnamed";
    v3 = "unknown";
    if (v1 != 0) {
        v5 = (char *)(*(int64_t *)(v1 + 0x30) + 0x14);
        v3 = (char *)(*(int64_t *)(v1 + 0x28) + 0x14);
    }
    ((hkbInternal::hks::HeapVisualizer *)(self))->write((char const *)("\t\t<name>%s</name>\n"), v5);
    ((hkbInternal::hks::HeapVisualizer *)(self))->write((char const *)("\t\t<source>"));
    ((hkbInternal::hks::HeapVisualizer *)(self))->print_label((char const *)(v3));
    ((hkbInternal::hks::HeapVisualizer *)(self))->write((char const *)("</source>\n"));
    for (v2 = 0; v2 < *(uint32_t *)(a1 + 0x38); v2 = v2 + 1) {
        ((hkbInternal::hks::HeapVisualizer *)(self))->print_field_link((int)(uint64_t)v2 + 3, (void *)(*(uint8_t **)(*(int64_t *)(a1 + 0x40) + (uint64_t)v2 * 8)), false);
    }
    ((hkbInternal::hks::HeapVisualizer *)(self))->write((char const *)("\t</object>\n"));
    return;
}
}   // namespace ns_hkbInternal_hks_HeapVisualizer_pre_Method

// @f4 0x141a36650  Havok/script/vm/virtualmachine/visitors/HeapVisualizer.cpp:242
namespace ns_hkbInternal_hks_HeapVisualizer_write {
namespace hkbInternal
{
    struct HksFile;
    struct lua_State;

    int hksf_vfprint(HksFile* file, const char* fmt, char* args);

    namespace hks
    {
        class Visitor
        {
        public:
            void* unk00[3];
        };

        class HeapVisualizer : public Visitor
        {
        public:
            HksFile* m_file;
            lua_State* m_root;

        private:
            void write(const char* fmt, ...);
        };

        // src: PC_PDB_2019 0x141a36650
        void HeapVisualizer::write(const char* fmt, ...)
        {
            va_list args;
            va_start(args, fmt);
            hksf_vfprint(m_file, fmt, args);
            va_end(args);
        }
    }
}
}   // namespace ns_hkbInternal_hks_HeapVisualizer_write

// @f4 0x141a36680  Havok/script/vm/virtualmachine/visitors/HeapVisualizer.cpp:36
void hkbInternal_hks_HeapVisualizer_write(void*, const char*, void*, void*);

void hkbInternal_hks_HeapVisualizer_print_object_start(void* apArg1, void* apArg2, void* apArg3)
{
    hkbInternal_hks_HeapVisualizer_write(apArg1, "\011<object address=\"%p\" type=\"%s\" >\012", apArg2, apArg3);
}

// @f4 0x141a366a0  Havok/script/vm/virtualmachine/visitors/HeapVisualizer.cpp:41
namespace ns_hkbInternal_hks_HeapVisualizer_print_field_link {
extern const char str_link_field_d_destination_p_weak_s[];

void hkbInternal_hks_HeapVisualizer_write(void* context, const char* format, int value, void* arg, const char* boolText);

void hkbInternal_hks_HeapVisualizer_print_field_link(void* context, int f, void* to, bool weak)
{
    const char* boolText = weak ? "true" : "false";
    hkbInternal_hks_HeapVisualizer_write(context, str_link_field_d_destination_p_weak_s, f, to, boolText);
}
}   // namespace ns_hkbInternal_hks_HeapVisualizer_print_field_link

// @f4 0x141a366e0  Havok/script/vm/virtualmachine/visitors/HeapVisualizer.cpp:47
void hkbInternal_hks_HeapVisualizer_write(void*, const char*, void*, void*);

void hkbInternal_hks_HeapVisualizer_print_link(void* apArg1, void* apArg2, void* apArg3)
{
    hkbInternal_hks_HeapVisualizer_write(apArg1, "\011\011<link destination=\"%p\" label=\"%s\" />\012", apArg2, apArg3);
}

// @f4 0x141a36700  Havok/script/vm/virtualmachine/visitors/HeapVisualizer.cpp:53
namespace ns_hkbInternal_hks_HeapVisualizer_print_label {
extern void hkbInternal_hks_fillInShortSource(uint64_t, uint64_t, uint64_t);
extern void hkbInternal_hks_HeapVisualizer_write(uint64_t, uint64_t);

void hkbInternal_hks_HeapVisualizer_print_label(uint64_t self,uint64_t str)
{
  uint8_t buff [512];

  hkbInternal_hks_fillInShortSource((uint64_t)(buff), (uint64_t)(0x200), (uint64_t)(str));
  hkbInternal_hks_HeapVisualizer_write((uint64_t)(self), (uint64_t)(buff));
  return;
}
}   // namespace ns_hkbInternal_hks_HeapVisualizer_print_label

// @f4 0x141a36740  Havok/script/vm/virtualmachine/visitors/HeapVisualizer.cpp:30
bool hkbInternal_hks_heavy(const uint32_t& value)
{
    uint32_t masked = value & 0xf;
    if (masked - 4 <= 6 || masked == 0xc)
        return true;
    return false;
}

// @f4 0x141a368f0  Havok/script/vm/virtualmachine/hksobject_struct.cpp:47
namespace ns_hkbInternal_hks_obj_rawsetslot_assignment_1 {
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

}

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
};

namespace hks {

struct StructProto
{
    char pad[0x14];
    unsigned short id;
};

struct StructObj
{
    char pad[0x18];
    StructProto* proto;
};

class StructSlot
{
public:
    char pad[8];
    unsigned short protoId;
    unsigned char type;
    char pad2[13];
};

struct StructLayout
{
    char header[0x20];
    StructSlot slots[1];
};

struct StructInst : ChunkHeader
{
    void* firstValue;
    StructLayout* layout;
};

namespace StructUtil
{
    void throwTypeError(lua_State* s, const StructSlot* slot, const HksObject* value, const char* fmt, ...);
}

}


template <int N>
void _hks_obj_rawsetslot_assignment(lua_State* s, hks::StructInst* st, const HksObject* value, unsigned int slotIndex, unsigned int slotName, unsigned int slotPosIndex);

// src: PC_PDB_2019 0x141a368f0
template <>
void _hks_obj_rawsetslot_assignment<1>(lua_State* s, hks::StructInst* st, const HksObject* value, unsigned int slotIndex, unsigned int slotName, unsigned int slotPosIndex)
{
    const hks::StructSlot* slot = &st->layout->slots[slotIndex];
    unsigned int valueType = value->t & 0xf;
    if (valueType != 0)
    {
        unsigned char slotType = slot->type;
        if (slotType != 0 &&
            (valueType != slotType ||
             (slotType == 0xc && ((const hks::StructObj*)value->v.p)->proto->id != slot->protoId)))
            hks::StructUtil::throwTypeError(s, slot, value, "Assignment check in hks_rawsetslot failed:");
    }
    size_t pos = slotPosIndex;
    unsigned char* tags = (unsigned char*)&st->firstValue + (pos & 7) + (pos & ~(size_t)7) * 8;
    tags[0] = (unsigned char)(value->t & 0xf);
    (&st->firstValue)[pos] = value->v.p;
    hks::GarbageCollector* gc = &s->m_global->m_collector;
    if (gc->isMarking())
        gc->writeBarrier(st, value);
}

}
}   // namespace ns_hkbInternal_hks_obj_rawsetslot_assignment_1

// @f4 0x141a369c0  Havok/script/vm/virtualmachine/hksobject_struct.cpp:47
extern void hkbInternal_hks_StructUtil_throwTypeError_lua_State(uint64_t, uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_obj_rawsetslot_assignment_0(uint64_t s,int64_t st,uint32_t *value,uint64_t slotIndex, uint64_t slotName,uint32_t slotPosIndex)
{
  int64_t value1;
  uint8_t value2;

  value1 = *(int64_t *)(st + 0x18) + 0x20 + (slotIndex & 0xffffffff) * 0x18;
  if ((((*value & 0xf) != 0) && (value2 = *(uint8_t *)(value1 + 10), value2 != 0)) &&
     (((*value & 0xf) != (uint32_t)value2 ||
      ((value2 == 0xc &&
       (*(short *)(*(int64_t *)(*(int64_t *)(value + 2) + 0x18) + 0x14) != *(short *)(value1 + 8)
       )))))) {
    hkbInternal_hks_StructUtil_throwTypeError_lua_State((uint64_t)(s), (uint64_t)(value1), (uint64_t)(value), (uint64_t)("Assignment check in hks_rawsetslot failed:"));
  }
  *(uint8_t *)((uint64_t)(slotPosIndex & 7) + st + 0x10 +
           ((uint64_t)slotPosIndex & 0xfffffffffffffff8) * 8) = (uint8_t)*value & 0xf;
  *(uint64_t *)(st + 0x10 + (uint64_t)slotPosIndex * 8) = *(uint64_t *)(value + 2);
  return;
}

// @f4 0x141a36a70  Havok/script/vm/virtualmachine/vm-aux.cpp:491
void hkbInternal_hks_hksi_prepareLError();

void hkbInternal_hks_prepareLError(void)
{
    hkbInternal_hks_hksi_prepareLError();
    return;
}

// @f4 0x141a36a80  Havok/script/vm/virtualmachine/vm-aux.cpp:472
namespace ns_hkbInternal_hks_hksi_prepareLError {
// src: PC_PDB_2019 0x141a36a80

namespace hkbInternal
{
struct lua_State;

void hksi_luaL_where(lua_State* s, int level);
const char* hksi_lua_pushvfstring(lua_State* s, const char* fmt, char* argp);
void hksi_lua_pushlstring(lua_State* s, const char* str, unsigned __int64 length);
void hksi_hks_traceback(lua_State* s, lua_State* next, int first, int count);
void hksi_lua_concat(lua_State* s, int count);

namespace hks
{
void hksi_prepareLError(lua_State* s, const char* fmt, const char* extraMessage, char* argp);
}
}

extern const char str_empty_12;

void hkbInternal::hks::hksi_prepareLError(hkbInternal::lua_State* s, const char* fmt,
    const char* extraMessage, char* argp)
{
    int level = 4;
    hkbInternal::hksi_luaL_where(s, 0);
    hkbInternal::hksi_lua_pushvfstring(s, fmt, argp);
    if (extraMessage)
    {
        hkbInternal::hksi_lua_pushlstring(s, extraMessage, strlen(extraMessage));
        level = 5;
    }
    hkbInternal::hksi_lua_pushlstring(s, &str_empty_12, 1);
    hkbInternal::hksi_hks_traceback(s, s, 0, 10);
    hkbInternal::hksi_lua_concat(s, level);
}
}   // namespace ns_hkbInternal_hks_hksi_prepareLError

// @f4 0x141a36b40  Havok/script/vm/virtualmachine/hksstruct.cpp:1214
namespace ns_hkbInternal_hks_StructUtil_throwTypeError_hkbScriptInternal {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast
namespace hkbInternal {
    struct lua_State;
    enum HksError {};
    int hkss_stringPrint(char*, unsigned __int64, char const*, ...);
    int hksi_hks_error(lua_State* s, HksError errorCode);
}
namespace hkbInternal { namespace hks {
    void hksi_prepareLError(lua_State* s, char const* fmt, char const* extraMessage, char* argp);
    class InternString
    {
    public:
        char m_pad[0x14u];
        char m_data[1];
    };
    class StructProto
    {
    public:
        char m_pad[0x18];
        InternString* m_name;
    };
    struct TypeNameTable
    {
        char m_hdr[0x10];
        const char* m_names[16];
    };
    extern TypeNameTable hkbInternal_hks_s_compilerTypeName;
    namespace StructUtil
    {
        void throwTypeError(lua_State* s, int expectedType, StructProto* expectedProto, int actualType, StructProto* actualProto, const char* fmt, char* argp);
        void throwTypeError(lua_State* s, int expectedType, StructProto* __restrict expectedProto, int actualType, StructProto* actualProto, const char* fmt, char* argp)
        {
            if (expectedType != ::hkbInternal::TNIL)
            {
                if (actualType != ::hkbInternal::TNIL)
                {
                    unsigned __int64 n;
                    char extra[512];
                    if (expectedType == actualType)
                    {
                        if (expectedType != ::hkbInternal::TSTRUCT || expectedProto == actualProto)
                            return;
                        n = hkss_stringPrint(extra, 512, " (expected instance of '%s'", (char*)expectedProto->m_name + 0x14);
                    }
                    else if (expectedType == ::hkbInternal::TSTRUCT)
                        n = hkss_stringPrint(extra, 512, " (expected instance of '%s'", (char*)expectedProto->m_name + 0x14);
                    else
                        n = hkss_stringPrint(extra, 512, " (expected '%s'", hkbInternal_hks_s_compilerTypeName.m_names[(unsigned __int64)(__int64)expectedType]);
                    char* end = extra + 512;
                    char* p = extra + (unsigned __int64)n;
                    if (actualType == ::hkbInternal::TSTRUCT)
                        hkss_stringPrint(p, end - p, ", but got instance of '%s')", (char*)actualProto->m_name + 0x14);
                    else
                        hkss_stringPrint(p, end - p, ", but got '%s')", hkbInternal_hks_s_compilerTypeName.m_names[actualType]);
                    hksi_prepareLError(s, fmt, extra, argp);
                    hksi_hks_error(s, (HksError)-100);
                }
            }
        }
    }
}}
}   // namespace ns_hkbInternal_hks_StructUtil_throwTypeError_hkbScriptInternal

// @f4 0x141a36d60  Havok/script/vm/virtualmachine/kstable/table.cpp:208
extern unsigned char s_log_2[];

uint32_t hkbInternal_hks_log2ceil(uint32_t value)
{
    uint32_t result = 0;
    value--;
    if (value >= 0x100)
    {
        do
        {
            value >>= 8;
            result += 8;
        } while (value >= 0x100);
    }
    return s_log_2[value] + result;
}

// @f4 0x141a36e40  Havok/script/vm/virtualmachine/kstable/table.cpp:250
int hkbInternal_hks_HASH_INTEGER(int a, int b) { return a & b; }

// @f4 0x141a36e50  Havok/script/vm/virtualmachine/kstable/table.cpp:255
namespace ns_hkbInternal_hks_HASH_NUMBER {
namespace hkbInternal {
namespace hks {

// Folds two integers into the running script hash.
unsigned int hkbInternal_hks_HASH_INTEGER(unsigned int hash, unsigned int value);

// The hash of a real number: the value is truncated to an integer and folded into the running hash.
// src: PC_PDB_2019 0x141a36e50
unsigned int HASH_NUMBER(unsigned int mask, float num)
{
    return hkbInternal_hks_HASH_INTEGER(mask, (unsigned int)(int)num);
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_HASH_NUMBER

// @f4 0x141a36e60  Havok/script/vm/virtualmachine/kstable/table.cpp:260
namespace ns_hkbInternal_hks_GENERIC_HASH {
uint32_t hkbInternal_hks_GENERIC_HASH(uint32_t mask, uint64_t key)
{
    uint32_t hash = static_cast<uint32_t>(key >> 3);
    hash *= 0x9e3779b1;
    return hash & mask;
}
}   // namespace ns_hkbInternal_hks_GENERIC_HASH

// @f4 0x141a36e80  Havok/script/vm/virtualmachine/kstable/table.cpp:273
uint64_t hkbInternal_hks_STRING_HASH(uint64_t mask, uint64_t value)
{
    return (((value >> 3) ^ value) >> 5 ^ value) & mask;
}

// @f4 0x141a36ea0  Havok/script/vm/virtualmachine/kstable/table.cpp:279
namespace ns_hkbInternal_hks_HASH_HKS_OBJECT {
// src: PC_PDB_2019 0x141a36ea0
// Hashes a script object with the caller's mask, dispatching on its type tag.

unsigned int hkbInternal_hks_HASH_NUMBER(unsigned int mask, float value);
unsigned int hkbInternal_hks_GENERIC_HASH(unsigned int mask, const void* value, unsigned int kind);
unsigned int hkbInternal_hks_STRING_HASH(unsigned int mask, const void* value);

union HksValue
{
    const void* pointer;
    float number;
};

struct HksObject
{
    unsigned int type;
    unsigned int unused;
    HksValue value;
};

__forceinline unsigned int choose(unsigned int mask, const HksObject* object, unsigned int kind)
{
    if (kind != 0)
    {
        const void* value = object->value.pointer;
        if (--kind != 0)
            return hkbInternal_hks_GENERIC_HASH(mask, value, kind);
        return hkbInternal_hks_STRING_HASH(mask, value);
    }
    return hkbInternal_hks_HASH_NUMBER(mask, object->value.number);
}

unsigned int hkbInternal_hks_HASH_HKS_OBJECT(unsigned int mask, const HksObject* object)
{
    return choose(mask, object, (object->type & 0x0f) - 3);
}
}   // namespace ns_hkbInternal_hks_HASH_HKS_OBJECT

// @f4 0x141a36ed0  Havok/script/vm/virtualmachine/kstable/table.cpp:297
namespace ns_hkbInternal_hks_HASH_HKS_REGISTER {
extern "C" unsigned int hkbInternal_hks_HASH_NUMBER(float first, float second);
extern "C" unsigned int hkbInternal_hks_GENERIC_HASH(void* context, void* payload);
extern "C" unsigned int hkbInternal_hks_STRING_HASH(void* context, void* payload);

unsigned int hkbInternal_hks_HASH_HKS_REGISTER(void* mask, const __m128* object)
{
    __m128 raw = _mm_loadu_ps((const float*)object);
    __m128i bits = _mm_castps_si128(raw);
    int type = _mm_cvtsi128_si32(bits) & 0xF;

    switch (type)
    {
    case 3:
        {
            float number = *(const float*)((const uint8_t*)object + 8);
            return hkbInternal_hks_HASH_NUMBER(number, number);
        }
    case 4:
        return hkbInternal_hks_STRING_HASH(mask, (void*)(uintptr_t)_mm_cvtsi128_si64(_mm_srli_si128(bits, 8)));
    default:
        return hkbInternal_hks_GENERIC_HASH(mask, (void*)(uintptr_t)_mm_cvtsi128_si64(_mm_srli_si128(bits, 8)));
    }
}
}   // namespace ns_hkbInternal_hks_HASH_HKS_REGISTER

// @f4 0x141a36f10  Havok/script/vm/virtualmachine/lib/lib-base.cpp:282
namespace ns_hkbInternal_hks_base_dofile {
struct State;

struct lua_State {
    uint8_t unk00[0x48];
    uint8_t* begin;
    uint8_t* end;
};
void* hkbInternal_luaL_checklstring(State*,uint32_t,uint32_t);
int hkbInternal_luaL_loadfile(lua_State* self, void* data);
void hkbInternal_lua_error(lua_State* self);
void hkbInternal_lua_call(lua_State* self, int index, int count);

int64_t hkbInternal_hks_base_dofile(lua_State* s)
{
    void* data = 0;
    int64_t count = (s->begin - s->end) >> 4;
    if ((int)count > 0)
    {
        data = hkbInternal_luaL_checklstring((State*)s, 1, 0);
        uint8_t* p = s->begin;
        uint8_t* end = s->end;
        while (p < end)
        {
            *(int*)p = 0;
            p += 0x10;
        }
        s->begin = end;
    }

    if (hkbInternal_luaL_loadfile(s, data))
        hkbInternal_lua_error(s);

    hkbInternal_lua_call(s, 0, -1);

    return (s->begin - s->end) >> 4;
}
}   // namespace ns_hkbInternal_hks_base_dofile

// @f4 0x141a36fb0  Havok/script/vm/virtualmachine/lib/lib-base.cpp:301
namespace ns_hkbInternal_hks_base_loadfile {
namespace hkbInternal
{
    struct lua_State;

    const char* luaL_optlstring(lua_State* s, int arg, const char* def, size_t* len);
    int luaL_error(lua_State* s, const char* message, ...);

    int hkbInternal_luaL_loadfile(lua_State* s, const char* text);
}

namespace hkbInternal
{
    namespace hks
    {
        struct ChunkHeader
        {
            uint64_t m_chunkId;
            uint64_t m_chunkSize;
        };

        struct CallStack
        {
            uint64_t unk00;
            uint64_t unk08;
            uint64_t unk10;
            uint64_t unk18;
            uint64_t unk20;
            uint64_t unk28;
        };

        struct HksObject
        {
            uint32_t type;
            uint32_t meta;
            uint64_t value;
        };

        struct ApiStack
        {
            HksObject* top;
        };
    }

    struct lua_State
    {
        hks::ChunkHeader base;
        void* m_global;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
    };

    namespace hks
    {
        int base_loadfile(lua_State* s);
    }
}

// src: PC_PDB_2019 0x141a36fb0
int hkbInternal::hks::base_loadfile(hkbInternal::lua_State* s)
{
    const char* text = hkbInternal::luaL_optlstring(s, 1, 0, 0);
    if (text == 0)
        return hkbInternal::luaL_error(s, "Filename not provided to loadfile(). The Havok Script VM does not support getting the name from STDIN.");

    if (hkbInternal::hkbInternal_luaL_loadfile(s, text) != 0)
    {
        hkbInternal::hks::HksObject* top = s->m_apistack.top;
        hkbInternal::hks::HksObject* next = top + 1;
        top->type = 0;
        s->m_apistack.top = next;

        std::swap(next[-1], next[-2]);

        s->m_apistack.top = next;
        return 2;
    }
    return 1;
}
}   // namespace ns_hkbInternal_hks_base_loadfile

// @f4 0x141a37040  Havok/script/vm/virtualmachine/lib/lib-base.cpp:690
namespace ns_hkbInternal_hks_base_loadstring {
namespace hkbInternal {

struct lua_State {
    uint64_t pad00;
    uint64_t pad08;
    uint64_t pad10;
    uint64_t pad18;
    uint64_t pad20;
    uint64_t pad28;
    uint64_t pad30;
    uint64_t pad38;
    uint64_t pad40;
    struct Slot* top;
};

struct Slot {
    unsigned int type;
    unsigned int pad4;
    uint64_t value;
};

const char* luaL_checklstring(lua_State* L, int n, uint64_t* len);
const char* luaL_optlstring(lua_State* L, int n, const char* def, uint64_t* len);
int luaL_loadbuffer(lua_State* L, const char* buf, uint64_t size, const char* name);

namespace hks {

// src: PC_PDB_2019 0x141a37040
int base_loadstring(lua_State* s)
{
    uint64_t len = 0;
    const char* text = luaL_checklstring(s, 1, &len);
    const char* name = luaL_optlstring(s, 2, text, 0);
    if (luaL_loadbuffer(s, text, len, name) != 0)
    {
        Slot* p = s->top;
        p->type = 0;
        Slot* hi = p + 1;
        s->top = hi;
        uint64_t* w = (uint64_t*)hi;
        uint64_t a = w[-4];
        uint64_t d = w[-1];
        uint64_t c = w[-2];
        w[-2] = a;
        uint64_t b = w[-3];
        w[-1] = b;
        w[-4] = c;
        w[-3] = d;
        s->top = hi;
        return 2;
    }
    return 1;
}

}
}
}   // namespace ns_hkbInternal_hks_base_loadstring

// @f4 0x141a370f0  Havok/script/vm/virtualmachine/lib/lib-base.cpp:402
namespace ns_hkbInternal_hks_base_print {
namespace hkbInternal {
typedef struct {
    unsigned __int64 value;
    unsigned __int64 type;
} HksObject;
typedef struct {
    char pad0[0x48];
    unsigned char* top;
    unsigned char* base;
    char pad1[0x18];
    HksObject globals;
} lua_State;

void hksi_lua_pushlstring(lua_State*, char const*, unsigned __int64);
HksObject hks_obj_getfield(lua_State*, HksObject, HksObject);
void hksi_lua_pushvalue(lua_State*, int);
char const* hks_obj_tolstring(lua_State*, HksObject*, unsigned __int64*);
int luaL_argerror(lua_State*, int, char const*);
extern "C" void hkbInternal_lua_call(lua_State*, int, int);
extern "C" {
extern char str_tostring[];
extern char str_s[];
extern char str_empty_25[];
extern char str_empty_12[];
extern char str_tostring_did_not_return_a_string_to_prin[];
extern void (*const imp_printf)(char const*, ...);
}

namespace hks {
// src: PC_PDB_2019 0x141a370f0
int base_print(lua_State* s) {
    int index = 1;
    int count = (int)((s->top - s->base) >> 4);
    if (count >= index) {
        do {
            HksObject key = s->globals;
            hksi_lua_pushlstring(s, str_tostring, 8);
            HksObject current = *(HksObject*)(s->top - 0x10);
            HksObject value = hks_obj_getfield(s, key, current);
            unsigned char* top = s->top;
            *(HksObject*)(top - 0x10) = value;
            s->top = top;
            hksi_lua_pushvalue(s, index);
            hkbInternal_lua_call(s, 1, 1);
            unsigned char* item = s->top - 0x10;
            if (item < s->base)
                goto argerror;
            char const* text = hks_obj_tolstring(s, (HksObject*)item, 0);
            if (!text)
                goto argerror;
            imp_printf(str_s, text);
            if (index < count)
                imp_printf(str_empty_25);
            ++index;
        } while (index <= count);
    }
    imp_printf(str_empty_12);
    return 0;
argerror:
    return luaL_argerror(s, index, str_tostring_did_not_return_a_string_to_prin);
}
}
}
}   // namespace ns_hkbInternal_hks_base_print

// @f4 0x141a37220  Havok/script/vm/virtualmachine/lib/lib-base.cpp:64
namespace ns_hkbInternal_hks_base_newproxy {
// Havok Script (hks) base library: newproxy, after Lua 5.1's lbaselib.c, with the hks stack inlines.
namespace hkbInternal
{
    struct HksObject
    {
        uint32_t t;
        uint32_t pad;
        union
        {
            void* v;
            int b;
        };
    };

    struct lua_State
    {
        uint8_t pad0000[0x48];
        HksObject* m_top;    // 0x48
        HksObject* m_base;   // 0x50
    };

    enum
    {
        LUA_TNIL = 0,
        LUA_TBOOLEAN = 1,
        LUA_TLIGHTUSERDATA = 2,
        LUA_TUSERDATA = 7
    };

    void* lua_newuserdata(lua_State* L, size_t sz);
    void lua_createtable(lua_State* L, int narr, int nrec);
    int hks_obj_getmetatable(lua_State* L, const HksObject* o, HksObject* res);
    int hks_obj_setmetatable(lua_State* L, const HksObject* o, const HksObject* mt);

    __forceinline int hksi_lua_gettop(lua_State* L)
    {
        return (int)(L->m_top - L->m_base);
    }

    __forceinline void hksi_lua_settop(lua_State* L, int idx)
    {
        HksObject* newtop = L->m_base + idx;
        for (HksObject* top = L->m_top; top < newtop; ++top)
            top->t = LUA_TNIL;
        L->m_top = newtop;
    }

    __forceinline int hksi_lua_isboolean(lua_State* L, int idx)
    {
        const HksObject* o = L->m_base + (idx - 1);
        if (o >= L->m_top)
            return 0;
        if ((o->t & 0xf) != LUA_TBOOLEAN)
            return 0;
        return 1;
    }

    __forceinline int hksi_lua_toboolean(lua_State* L, int idx)
    {
        const HksObject* o = L->m_base + (idx - 1);
        if (o >= L->m_top)
            return 0;
        int t = o->t & 0xf;
        return !(t == LUA_TNIL || (t == LUA_TBOOLEAN && o->b == 0));
    }

    __forceinline int hksi_lua_isuserdata(lua_State* L, int idx)
    {
        const HksObject* o = L->m_base + (idx - 1);
        if (o >= L->m_top)
            return 0;
        int t = o->t & 0xf;
        return t == LUA_TUSERDATA || t == LUA_TLIGHTUSERDATA;
    }

    __forceinline int hksi_lua_getmetatable(lua_State* L, int idx)
    {
        const HksObject* o = L->m_base + (idx - 1);
        if (o >= L->m_top)
            return 0;
        HksObject* top = L->m_top;
        if (!hks_obj_getmetatable(L, o, top))
            return 0;
        L->m_top = top + 1;
        return 1;
    }

    __forceinline void hksi_lua_setmetatable(lua_State* L, int idx)
    {
        HksObject* top = L->m_top;
        const HksObject* o = L->m_base + (idx - 1);
        if (o >= top)
            return;
        hks_obj_setmetatable(L, o, top - 1);
        L->m_top -= 1;
    }

    __forceinline void hksi_lua_remove(lua_State* L, int idx)
    {
        HksObject* top = L->m_top;
        if (idx > 0)
            idx = idx - (int)(top - L->m_base) - 1;   // as an index from the top
        ptrdiff_t n = idx;
        if (idx < 0)
        {
            HksObject* p = top + n;
            __movsq((unsigned __int64*)p, (unsigned __int64*)(p + 1), ((size_t)(-n) << 4) >> 3);
        }
        L->m_top = top - 1;
    }
}

// src: PC_PDB_2019 0x141a37220
int hkbInternal_hks_base_newproxy(hkbInternal::lua_State* s)   // newproxy
{
    using namespace hkbInternal;
    if (hksi_lua_gettop(s) > 0)
    {
        hksi_lua_settop(s, 1);
        lua_newuserdata(s, 1);   // create proxy
        if (hksi_lua_isboolean(s, 1))
        {
            if (!hksi_lua_toboolean(s, 1))
                goto done;   // no metatable
            lua_createtable(s, 5, 5);   // a new metatable
            hksi_lua_setmetatable(s, 2);
        }
        else if (hksi_lua_isuserdata(s, 1) && hksi_lua_getmetatable(s, 1))
            hksi_lua_setmetatable(s, 2);
done:
        hksi_lua_remove(s, 1);
        return 1;
    }
    lua_newuserdata(s, 1);   // create proxy
    return 1;
}
}   // namespace ns_hkbInternal_hks_base_newproxy

// @f4 0x141a37380  Havok/script/vm/virtualmachine/lib/lib-base.cpp:95
namespace ns_hkbInternal_hks_base_setfenv {
// src: PC_PDB_2019 0x141a37380 hkbInternal::hks::base_setfenv
namespace hkbInternal {
struct HksObject { unsigned int t; unsigned long long v; };
struct lua_State { char pad[0x48]; HksObject* m_top; HksObject* m_base; };
struct lua_Debug { char data[0x250]; }; // src: reasoned (frame size)
void luaL_checkany(lua_State* s, int narg);
void hkbInternal_luaL_checktype(lua_State* s, int narg, int t);          // luaL_checktype
float hks_obj_tonumber(lua_State* s, const HksObject* o);
int luaL_checkinteger(lua_State* s, int narg);
void luaL_argcheck(lua_State* s, int cond, int narg, const char* msg);
int hkbInternal_lua_getstack(lua_State* s, int level, lua_Debug* ar);  // lua_getstack (folded symbol)
int hkbInternal_lua_getinfo(lua_State* s, const char* what, lua_Debug* ar); // lua_getinfo (folded symbol)
int luaL_error(lua_State* s, const char* fmt, ...);
int hks_obj_setfenv(lua_State* s, const HksObject* o, const HksObject* env);
namespace hks {
#pragma float_control(except, off)
#pragma float_control(precise, off)
static inline int lua_type1(lua_State* s)
{
  HksObject* o = s->m_base;
  return o < s->m_top ? (int)(o->t & 0xf) : -1;
}
static inline float lua_tonumber1(lua_State* s)
{
  HksObject* o = s->m_base;
  return o < s->m_top ? hks_obj_tonumber(s, o) : 0.0f;
}
int base_setfenv(lua_State* s)
{
  luaL_checkany(s, 1);
  hkbInternal_luaL_checktype(s, 2, 5);
  HksObject* newTop = s->m_base + 2;
  for (HksObject* p = s->m_top; p < newTop; p++) p->t = 0;
  s->m_top = newTop;
  if (lua_type1(s) == 3) {
    float f = lua_tonumber1(s);
    if (f == 0.0f) {
      HksObject* top = s->m_top;
      top->v = (unsigned long long)s;
      top->t = 8;
      s->m_top = top + 1;
      HksObject* p = s->m_top;
      *(p - 3) = *(p - 1);
      s->m_top = p - 1;
      if (s->m_top - 2 >= s->m_base) hks_obj_setfenv(s, s->m_top - 2, s->m_top - 1);
      s->m_top--;
      return 0;
    }
    int level = luaL_checkinteger(s, 1);
    luaL_argcheck(s, level >= 0, 1, "level must be non-negative");
    lua_Debug db;
    if (hkbInternal_lua_getstack(s, level, &db) == 0)
      return luaL_error(s, "Invalid level %d", level);
    hkbInternal_lua_getinfo(s, "f", &db);
    HksObject* t = s->m_top - 1;
    *s->m_base = *t;
    s->m_top = t;
  }
  if (s->m_base < s->m_top) hks_obj_setfenv(s, s->m_base, s->m_top - 1);
  s->m_top--;
  return 1;
}
}
}
}   // namespace ns_hkbInternal_hks_base_setfenv

// @f4 0x141a37530  Havok/script/vm/virtualmachine/lib/lib-base.cpp:128
namespace ns_hkbInternal_hks_base_getfenv {
extern char str_f_2;
extern char str_no_function_environment_for_tail_call_at;

struct HksObject {
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
};

struct lua_State {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    HksObject* m_apistack_top;
    HksObject* m_apistack_base;
};

struct Debug {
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
};

int hkbInternal_hks_obj_isnumber(lua_State* state, const HksObject* object);
float hkbInternal_hks_obj_tonumber(lua_State* state, const HksObject* object);
void hkbInternal_luaL_argcheck(lua_State* state, int condition, int argument, const char* message);
int hkbInternal_lua_getstack(lua_State* state, int level, Debug* debug);
int hkbInternal_luaL_error(lua_State* state, const char* format, ...);
int hkbInternal_lua_getinfo(lua_State* state, const char* what, Debug* debug);
void hkbInternal_hks_obj_getfenv(lua_State* state, const HksObject* source, HksObject* target);

// src: PC_PDB_2019 0x141a37530
namespace hkbInternal { namespace hks {
int base_getfenv(lua_State* state);
}}

int hkbInternal::hks::base_getfenv(lua_State* s)
{
    Debug db;
    int level = 0;

    int count = static_cast<int>(s->m_apistack_top - s->m_apistack_base);
    if (count > 0)
    {
        if (s->m_apistack_base >= s->m_apistack_top)
            goto noNumber;
        if (!hkbInternal_hks_obj_isnumber(s, s->m_apistack_base))
            goto noNumber;

        if (s->m_apistack_base >= s->m_apistack_top)
            level = 0;
        else
            level = static_cast<int>(hkbInternal_hks_obj_tonumber(s, s->m_apistack_base));

        HksObject* start = s->m_apistack_top;
        HksObject* finish = s->m_apistack_base;
        while (start < finish)
        {
            start->unk00 = 0;
            ++start;
        }
        s->m_apistack_top = finish;

        if (level == 0)
        {
            finish->unk08 = s;
            finish->unk00 = 8;
            s->m_apistack_top = finish + 1;
            goto pushResult;
        }

        hkbInternal_luaL_argcheck(s, level >= 0, 1, "level must be non-negative");
        if (!hkbInternal_lua_getstack(s, level, &db))
            return hkbInternal_luaL_error(s, "invalid level %d", level);
        hkbInternal_lua_getinfo(s, &str_f_2, &db);

        HksObject* last = s->m_apistack_top - 1;
        if (last < s->m_apistack_base)
            goto pushResult;
        if ((last->unk00 & 0xf) != 0)
            goto pushResult;
        return hkbInternal_luaL_error(s, &str_no_function_environment_for_tail_call_at, level);

    noNumber:
        {
            HksObject* base = s->m_apistack_base;
            HksObject* top = s->m_apistack_top;
            if (top > base && (base->unk00 & 0xf) == 9)
                goto pushResult;
            HksObject* scan = top;
            while (scan < base)
            {
                scan->unk00 = 0;
                ++scan;
            }
            HksObject* slot = base;
            slot->unk08 = s;
            slot->unk00 = 8;
            s->m_apistack_top = slot + 1;
            goto pushResult;
        }
    }
    else
    {
        if (!hkbInternal_lua_getstack(s, 1, &db))
            return hkbInternal_luaL_error(s, "Invalid level");
        hkbInternal_lua_getinfo(s, &str_f_2, &db);
    }

pushResult:
    {
        HksObject* base = s->m_apistack_base;
        HksObject* top = s->m_apistack_top;
        if (base >= top)
        {
            HksObject* slot = top;
            slot->unk00 = 0;
            s->m_apistack_top = slot + 1;
        }
        else
        {
            hkbInternal_hks_obj_getfenv(s, base, top);
            s->m_apistack_top = top + 1;
        }
    }
    return 1;
}
}   // namespace ns_hkbInternal_hks_base_getfenv

// @f4 0x141a37720  Havok/script/vm/virtualmachine/lib/lib-base.cpp:180
namespace ns_hkbInternal_hks_base_getmetatable {
namespace hkbInternal {

enum HksObjectType
{
    TANY = 0xFFFFFFFE,
    TNONE = 0xFFFFFFFF,
    TNIL = 0x0,
    TBOOLEAN = 0x1,
    TLIGHTUSERDATA = 0x2,
    TNUMBER = 0x3,
    TSTRING = 0x4,
    TTABLE = 0x5,
    TFUNCTION = 0x6,
    TUSERDATA = 0x7,
    TTHREAD = 0x8,
    TIFUNCTION = 0x9,
    TCFUNCTION = 0xA,
    TUI64 = 0xB,
    TSTRUCT = 0xC,
    NUM_TYPE_OBJECTS = 0xE
};

struct lua_State;

namespace hks {
struct cclosure;
struct HksGlobal;
struct HashTable;
struct InternString;
struct StructInst;
struct UserData;
}

union HksValue
{
    hks::cclosure *cClosure;
    hks::HashTable *table;
    hks::InternString *str;
    hks::UserData *userData;
    hks::StructInst *tstruct;
    lua_State *thread;
    void *ptr;
    float number;
    unsigned int native;
    int boolean;
};

struct HksObject
{
    unsigned int t;
    HksValue v;
};

namespace hks {

struct ApiStack
{
    HksObject *top;
    HksObject *base;
    HksObject *alloc_top;
    HksObject *bottom;
};

struct CallStack
{
    struct ActivationRecord
    {
        HksObject *m_base;
        const void *m_returnAddress;
        __int16 m_tailCallDepth;
        __int16 m_numVarargs;
        int m_numExpectedReturns;
    };

    ActivationRecord *m_records;
    ActivationRecord *m_lastrecord;
    ActivationRecord *m_current;
    const void *m_current_lua_pc;
    const void *m_hook_return_addr;
    int m_hook_level;
};

struct GenericChunkHeader
{
    unsigned __int64 m_flags;
};

struct ChunkHeader : GenericChunkHeader
{
    ChunkHeader *m_next;
};

}

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal *m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

int hks_obj_getmetatable(lua_State *s, const HksObject *obj, HksObject *ret);
HksObject hks_obj_getfield(lua_State *s, HksObject table, HksObject key);
void luaL_checkany(lua_State *s, int narg);
void hksi_lua_pushlstring(lua_State *s, const char *str, unsigned __int64 len);

namespace hks {

// src: PC_PDB_2019 0x141a37720
int base_getmetatable(lua_State *s)
{
    luaL_checkany(s, 1);
    HksObject *base = s->m_apistack.base;
    HksObject *top = s->m_apistack.top;
    if (base < top && hks_obj_getmetatable(s, base, top))
    {
        s->m_apistack.top = top + 1;
        HksObject metatable = s->m_apistack.top[-1];
        hksi_lua_pushlstring(s, "__metatable", 11);
        HksObject value = hks_obj_getfield(s, metatable, s->m_apistack.top[-1]);
        // Q14: __restrict on the popped top pointer keeps the pop/push arithmetic in rcx
        HksObject * __restrict popped = s->m_apistack.top;
        s->m_apistack.top = popped - 1;
        HksObject *dst = s->m_apistack.top;
        *dst = value;
        s->m_apistack.top = dst + 1;
        HksObject *slot = s->m_apistack.top - 1;
        if (slot < s->m_apistack.base)
            return 1;
        if ((slot->t & 0xF) == TNIL)
        {
            s->m_apistack.top = slot;
            return 1;
        }
        return 1;
    }
    HksObject *pushed = s->m_apistack.top;
    pushed->t = TNIL;
    s->m_apistack.top = pushed + 1;
    return 1;
}

}
}
}   // namespace ns_hkbInternal_hks_base_getmetatable

// @f4 0x141a37820  Havok/script/vm/virtualmachine/lib/lib-base.cpp:198
namespace ns_hkbInternal_hks_base_setmetatable {
namespace hkbInternal {

struct HksObject { uint32_t type; uint32_t pad; uint64_t value; };

struct lua_State
{
    char pad[0x48];
    HksObject* top;             // 0x48
    HksObject* stack;           // 0x50
};

int hks_obj_setmetatable(lua_State* L, const HksObject* obj, const HksObject* metatable);
void luaL_argcheck(lua_State* L, int cond, int arg, const char* msg);
int luaL_error(lua_State* L, const char* fmt, ...);
int luaL_getmetafield(lua_State* L, int obj, const char* name);
void hksL_checktable(lua_State* L, int idx);

extern const char str_nil_or_table_struct_expected[];
extern const char str_metatable[];
extern const char str_cannot_change_the_metatable[];

namespace hks {

static inline bool istable(lua_State* L, int idx)
{
    HksObject* o = L->stack + (idx - 1);
    return o < L->top && ((o->type & 0xf) == 5 || (o->type & 0xf) == 0xc);
}
static inline bool isstruct(lua_State* L, int idx)
{
    HksObject* o = L->stack + (idx - 1);
    return o < L->top && (o->type & 0xf) == 0xc;
}
static inline bool isnil(lua_State* L, int idx)
{
    HksObject* o = L->stack + (idx - 1);
    return o < L->top && (o->type & 0xf) == 0;
}

// src: PC_PDB_2019 0x141a37820
int base_setmetatable(lua_State* s)
{
    hksL_checktable(s, 1);
    luaL_argcheck(s, istable(s, 2) || isstruct(s, 2) || isnil(s, 2), 2, str_nil_or_table_struct_expected);
    if (luaL_getmetafield(s, 1, str_metatable))
        return luaL_error(s, str_cannot_change_the_metatable);
    HksObject* newtop = s->stack + 2;
    HksObject* t = s->top;
    while (t < newtop)
    {
        t->type = 0;
        t++;
    }
    s->top = newtop;
    if (s->stack < newtop)
    {
        hks_obj_setmetatable(s, s->stack, newtop - 1);
        s->top--;
    }
    return 1;
}

}
}
}   // namespace ns_hkbInternal_hks_base_setmetatable

// @f4 0x141a37910  Havok/script/vm/virtualmachine/lib/lib-base.cpp:220
namespace ns_hkbInternal_hks_base_collectgarbage {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: base_collectgarbage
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
		hkbInternal::HksObject* __restrict alloc_top;
		hkbInternal::HksObject* bottom;
	};
}}
namespace hkbInternal { namespace hks {
	class CallStack
	{
	public:
		struct ActivationRecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_records;
		hkbInternal::hks::CallStack::ActivationRecord* m_current;
		hkbInternal::hks::CallStack::ActivationRecord* m_lastrecord;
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
		unsigned int m_mask;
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
	int luaL_checkoption(hkbInternal::lua_State * s, int narg, char const * def, char const * const * const lst);
	int luaL_optinteger(hkbInternal::lua_State * s, int narg, int d);
	int lua_gc(hkbInternal::lua_State * s, int what, int data);
}
extern char const * const s_gcnames[];
extern const int s_gctypes[];
// ref: Lua 5.1.5 lbaselib.c luaB_collectgarbage (MIT), the base of Havok Script
namespace hkbInternal { namespace hks {
int base_collectgarbage(hkbInternal::lua_State* s)
{
	int o = hkbInternal::luaL_checkoption(s, 1, "collect", s_gcnames);
	int ex = hkbInternal::luaL_optinteger(s, 2, -1);
	int res = hkbInternal::lua_gc(s, s_gctypes[o], ex);
	switch (s_gctypes[o])
	{
	case 3:
	{
		HksObject* t = s->m_apistack.top;
		float v = (float)res + (float)hkbInternal::lua_gc(s, 4, 0) * 0.0009765625f;
		t = s->m_apistack.top;
		t->t = 3;
		t->v.number = v;
		s->m_apistack.top = t + 1;
		return 1;
	}
	case 0x5:
	{
		HksObject* t = s->m_apistack.top;
		t->t = 1;
		t->v.boolean = res != 0;
		s->m_apistack.top = t + 1;
		return 1;
	}
	default:
	{
		HksObject* t = s->m_apistack.top;
		t->t = 3;
		t->v.number = (float)res;
		s->m_apistack.top = t + 1;
		return 1;
	}
	}
}
}}
}   // namespace ns_hkbInternal_hks_base_collectgarbage

// @f4 0x141a37a20  Havok/script/vm/virtualmachine/lib/lib-base.cpp:243
namespace ns_hkbInternal_hks_base_error {
namespace hkbInternal {

struct HksObject {
    unsigned int t;
    unsigned int pad;
    long long v;
};

struct ApiStack {
    HksObject* m_top;
    HksObject* m_bottom;
    HksObject* m_max;
    HksObject* m_base;
};

struct lua_State {
    char m_header[0x48];
    ApiStack m_apistack;
};

}  // namespace hkbInternal

using namespace hkbInternal;

extern "C" { extern const char str_ndProcessThread[]; }
int hkbInternal_luaL_optinteger(lua_State* s, int aiArg, int aiDefault);
void hkbInternal_luaL_where(lua_State* s, int aiLevel);
HksObject hkbInternal_hks_obj_newlstringhashed(lua_State* s, const char* apStr, unsigned long long auiLen, unsigned int auiHash);
void hkbInternal_hks_traceback(lua_State* s, lua_State* s2, int aiLevel, int aiMax);
void hkbInternal_lua_concat(lua_State* s, int aiNum);
int hkbInternal_lua_error(lua_State* s);

namespace hkbInternal { namespace hks {

// src: PC_PDB_2019 0x141a37a20
int base_error(lua_State* s);

} }

// src: PC_PDB_2019 0x141a37a20
int hkbInternal::hks::base_error(lua_State* s)
{
    int level = hkbInternal_luaL_optinteger(s, 2, 1);
    HksObject* newTop = s->m_apistack.m_bottom + 1;
    for (HksObject* p = s->m_apistack.m_top; p < newTop; ++p)
        p->t = 0;
    s->m_apistack.m_top = newTop;
    if (level > 0 && s->m_apistack.m_bottom < newTop && (s->m_apistack.m_bottom->t & 0xf) - 3 <= 1) {
        hkbInternal_luaL_where(s, level);
        HksObject* top = s->m_apistack.m_top;
        HksObject moved = top[-1];
        long long count = (int)(top - s->m_apistack.m_bottom);
        HksObject* p = top;
        if (count > 1) {
            long long i = count - 1;
            do { p[-1] = p[-2]; --p; } while (--i);
        }
        (top - count)[0] = moved;
        s->m_apistack.m_top = top;
        HksObject str = hkbInternal_hks_obj_newlstringhashed(s, &str_ndProcessThread[0x10], 1, 0x6b36abba);
        HksObject* pushTop = s->m_apistack.m_top;
        *pushTop = str;
        s->m_apistack.m_top = pushTop + 1;
        hkbInternal_hks_traceback(s, s, level - 1, 10);
        hkbInternal_lua_concat(s, 4);
    }
    return hkbInternal_lua_error(s);
}
}   // namespace ns_hkbInternal_hks_base_error

// @f4 0x141a37b80  Havok/script/vm/virtualmachine/lib/lib-base.cpp:260
namespace ns_hkbInternal_hks_base_pcall {
namespace hkbInternal
{
	struct HksObject
	{
		int t;
		int pad04;
		union
		{
			void* v;
			int b;
		};
	};

	struct lua_State
	{
		unsigned char pad00[0x48];
		HksObject* m_top;
		HksObject* m_base;
	};

	void luaL_checkany(lua_State* s, int narg);

	// hksi_lua_pcall (the map names this address lua_pushvfstring; identical code was folded there).
	int lua_pcall(lua_State* s, int nargs, int nresults, int errfunc);

	__forceinline int lua_gettop(lua_State* s)
	{
		return static_cast<int>(s->m_top - s->m_base);
	}

	__forceinline void lua_pushboolean(lua_State* s, int b)
	{
		HksObject* top = s->m_top;
		top->t = 1;
		top->b = (b != 0);
		s->m_top = top + 1;
	}

	// The inline form of lua_insert(s, 1).
	__forceinline void InsertAtBottom(lua_State* s)
	{
		HksObject* top = s->m_top;
		HksObject* p = top - 1;
		HksObject value = *p;
		__int64 n = lua_gettop(s);
		for (__int64 i = n; i > 1; --i)
		{
			HksObject* q = p - 1;
			*p = *q;
			p = q;
		}
		top[-n] = value;
		s->m_top = top;
	}

	namespace hks
	{
		int base_pcall(lua_State* s);
	}
}

// src: PC_PDB_2019 0x141a37b80
int hkbInternal::hks::base_pcall(lua_State* s)
{
	const int nargs = lua_gettop(s) - 1;
	luaL_checkany(s, 1);
	const int status = lua_pcall(s, nargs, -1, 0);
	int ok = (status == 0);
	lua_pushboolean(s, ok);
	InsertAtBottom(s);
	return lua_gettop(s);
}
}   // namespace ns_hkbInternal_hks_base_pcall

// @f4 0x141a37c50  Havok/script/vm/virtualmachine/lib/lib-base.cpp:270
namespace ns_hkbInternal_hks_base_xpcall {
namespace hkbInternal
{
struct hksInstruction;

union HksValue
{
    void* ptr;
    int boolean;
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

class ChunkHeader : public GenericChunkHeader
{
public:
    ChunkHeader* m_next;
};

struct HksGlobal;

class CallStack
{
public:
    struct ActivationRecord;
    ActivationRecord* records;
    ActivationRecord* end;
    ActivationRecord* current;
    const hksInstruction* currentPC;
    const hksInstruction* hookReturnAddress;
    int hookLevel;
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

enum { kNilType = 0, kBooleanType = 1 };

void luaL_checkany(lua_State* s, int index);
int lua_pcall(lua_State* s, int nargs, int nresults, int errfunc);

namespace hks
{
// src: PC_PDB_2019 0x141a37c50
int base_xpcall(lua_State* s)
{
    luaL_checkany(s, 2);
    HksObject* end = s->m_apistack.base + 2;
    for (HksObject* slot = s->m_apistack.top; slot < end; ++slot)
        slot->t = kNilType;
    s->m_apistack.top = end;

    int count = static_cast<int>(end - s->m_apistack.base);
    HksObject handler = end[-1];
    for (int i = 1; i < count; ++i)
        end[-i] = end[-i - 1];
    end[-count] = handler;
    s->m_apistack.top = end;

    int success = lua_pcall(s, 0, -1, 1) == 0;
    HksObject* top = s->m_apistack.top;
    top->t = kBooleanType;
    top->v.boolean = success != 0;
    s->m_apistack.top = ++top;
    *s->m_apistack.base = top[-1];
    s->m_apistack.top = --top;
    return static_cast<int>(top - s->m_apistack.base);
}
}
}
}   // namespace ns_hkbInternal_hks_base_xpcall

// @f4 0x141a37d60  Havok/script/vm/virtualmachine/lib/lib-base.cpp:329
namespace ns_hkbInternal_hks_base_load_reader {
namespace hkbInternal {

struct HksObject {
	int type;
	char pad[0xc];
};

struct HksGlobal {
	char pad[0x1c8];
	HksObject registry;
};

struct lua_State {
	char pad0[0x10];
	HksGlobal* global;
	char pad1[0x30];
	HksObject* top;
	HksObject* stack;
};

struct ReaderData {
	int writeIndex;
	int readIndex;
};

void hks_obj_rawgeti(lua_State*, const HksObject*, int, HksObject*);
const char* hks_obj_tolstring(lua_State*, HksObject*, size_t*);
void hks_obj_rawseti(lua_State*, const HksObject*, int, const HksObject*);
int luaL_error(lua_State*, const char*, ...);

inline int lua_type(lua_State* L, int idx)
{
	HksObject* o = L->top + idx;
	if (o < L->stack)
		return 6;
	int t = o->type & 0xf;
	return (unsigned)(t - 9) > 1 ? t : 6;
}

inline const char* lua_tolstring(lua_State* L, int idx, size_t* len)
{
	HksObject* o = L->top + idx;
	if (o < L->stack)
		return NULL;
	return hks_obj_tolstring(L, o, len);
}

} // namespace hkbInternal

extern "C" {
void hkbInternal_luaL_checkstack(hkbInternal::lua_State*, int, const char*);
void hkbInternal_lua_call(hkbInternal::lua_State*, int, int);
}

namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 0x141a37d60
const char* base_load_reader(lua_State* L, const ReaderData* data, size_t* size)
{
	hkbInternal_luaL_checkstack(L, 2, "too many nested functions");

	HksObject* top = L->top;
	hks_obj_rawgeti(L, &L->global->registry, data->readIndex, top);
	L->top = top + 1;
	hkbInternal_lua_call(L, 0, 1);

	int type = lua_type(L, -1);
	switch (type) {
	case 0:
		*size = 0;
		return NULL;
	case 4: {
		const char* str = lua_tolstring(L, -1, size);
		hks_obj_rawseti(L, &L->global->registry, data->writeIndex, L->top - 1);
		L->top -= 1;
		return str;
	}
	default:
		luaL_error(L, "reader function must return a string");
		return NULL;
	}
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_base_load_reader

// @f4 0x141a37e70  Havok/script/vm/virtualmachine/lib/lib-base.cpp:364
namespace ns_hkbInternal_hks_base_load {
struct HksObject
{
    uint32_t kind;
    uint32_t unk04;
    uint64_t payload;
};

struct lua_State
{
    uint64_t m_flags;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    HksObject* cursor;
    HksObject* input;
};

struct Pair
{
    uint32_t first;
    uint32_t second;
};

extern "C" char str_load[];
extern "C" char str_empty[];

extern "C" void* hkbInternal_luaL_optlstring(lua_State* state, uint32_t mode, const char* name, uint32_t flags);
extern "C" void hkbInternal_luaL_checktype(lua_State* state, uint32_t first, uint32_t second);
extern "C" void hkbInternal_hksi_lua_pushlstring(lua_State* state, const char* text, uint32_t flags);
extern "C" uint32_t hkbInternal_luaL_ref(lua_State* state, int32_t index);
extern "C" void hkbInternal_hks_base_load_reader();
extern "C" uint32_t hkbInternal_lua_load(lua_State* state, void (*callback)(), Pair* pair, void* context);
extern "C" void hkbInternal_luaL_unref(lua_State* state, int32_t index, uint32_t value);

// src: PC_PDB_2019 0x141a37e70
uint32_t hkbInternal_hks_base_load(lua_State* state)
{
    void* context = hkbInternal_luaL_optlstring(state, 2, str_load, 0);
    hkbInternal_luaL_checktype(state, 1, 6);
    hkbInternal_hksi_lua_pushlstring(state, str_empty, 0);

    Pair pair;
    pair.first = hkbInternal_luaL_ref(state, -10000);
    HksObject* source = state->input;
    HksObject* dest = state->cursor;
    *dest = *source;
    state->cursor = dest + 1;
    pair.second = hkbInternal_luaL_ref(state, -10000);

    uint32_t result = hkbInternal_lua_load(state, hkbInternal_hks_base_load_reader, &pair, context);
    hkbInternal_luaL_unref(state, -10000, pair.first);
    hkbInternal_luaL_unref(state, -10000, pair.second);

    if (result == 0)
        return result + 1;

    HksObject* top = state->cursor;
    top->kind = 0;
    state->cursor = top + 1;
    HksObject* p = top + 1;
    uint64_t a0 = *(uint64_t*)&p[-2].kind;
    uint64_t a1 = p[-2].payload;
    uint64_t b1 = p[-1].payload;
    uint64_t b0 = *(uint64_t*)&p[-1].kind;
    *(uint64_t*)&p[-1].kind = a0;
    *(uint64_t*)&p[-1].payload = a1;
    *(uint64_t*)&p[-2].kind = b0;
    *(uint64_t*)&p[-2].payload = b1;
    state->cursor = p;
    return 2;
}
}   // namespace ns_hkbInternal_hks_base_load

// @f4 0x141a37fa0  Havok/script/vm/virtualmachine/lib/lib-base.cpp:439
void hkbInternal_hksL_checktable(void*, int);
void hkbInternal_vm_intern_next(void*);

void hkbInternal_hks_base_next(void* apArg1)
{
    hkbInternal_hksL_checktable(apArg1, 1);
    hkbInternal_vm_intern_next(apArg1);
}

// @f4 0x141a37fd0  Havok/script/vm/virtualmachine/lib/lib-base.cpp:445
namespace ns_hkbInternal_hks_base_pairs {
// Havok Script base library: the pairs() helper for tables.
// src: PDB 1.10.155 (hkbInternal::hks::base_pairs)
//
// The shared headers do not define the Havok Script state yet, so this unit
// carries the small part of it the function touches (accepted, flagged).

namespace hkbInternal
{
    // A tagged Lua value. This build keeps the tag word first.
    struct TValue
    {
        int tt;
        int padding;
        void* value;
    };

    // A C closure; its upvalue array begins at offset 0x30.
    struct CClosure
    {
        unsigned char prefix[0x30];
        TValue upvalue[1];
    };

    struct lua_State
    {
        unsigned char prefix[0x48];
        TValue* top;   // 0x48
        TValue* base;  // 0x50
    };

    enum
    {
        LUA_TNIL = 0,
        LUA_REGISTRYINDEX = -10000,
        LUA_GLOBALSINDEX = -10002
    };

    // Validates that the argument at the given index is a table.
    void hksL_checktable(lua_State* L, int index);

    inline CClosure* clvalue(const TValue* object)
    {
        return static_cast<CClosure*>(object->value);
    }

    inline TValue* index2adr(lua_State* L, int idx)
    {
        if (idx > 0)
            return L->base + (idx - 1);
        if (idx > LUA_REGISTRYINDEX)
            return L->top + idx;
        idx = LUA_GLOBALSINDEX - idx;
        return &clvalue(L->base - 1)->upvalue[idx - 1];
    }

    inline void lua_pushvalue(lua_State* L, int idx)
    {
        TValue* source = index2adr(L, idx);
        TValue* top = L->top;
        *top = *source;
        L->top = top + 1;
    }

    inline void lua_pushnil(lua_State* L)
    {
        TValue* top = L->top;
        top->tt = LUA_TNIL;
        L->top = top + 1;
    }
}

int hkbInternal_hks_base_pairs(hkbInternal::lua_State* s)
{
    hkbInternal::hksL_checktable(s, 1);
    hkbInternal::lua_pushvalue(s, hkbInternal::LUA_GLOBALSINDEX - 1);
    hkbInternal::lua_pushvalue(s, 1);
    hkbInternal::lua_pushnil(s);
    return 3;
}
}   // namespace ns_hkbInternal_hks_base_pairs

// @f4 0x141a38040  Havok/script/vm/virtualmachine/lib/lib-base.cpp:455
namespace ns_hkbInternal_hks_base_hpairs {
namespace hkbInternal {

struct HksClosure;

union HksValue {
    HksClosure* cClosure;
    void* ptr;
    uint64_t u64;
};

struct HksObject {
    int t;
    HksValue v;
};

struct HksClosure {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    HksObject m_upvalues[1];
};

struct ApiStack {
    HksObject* top;
    HksObject* base;
};

struct lua_State {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    ApiStack m_apistack;
};

void hksL_checktable(lua_State* s, int narg);

inline void pushobject(lua_State* s, const HksObject* obj) {
    HksObject* top = s->m_apistack.top;
    *top = *obj;
    s->m_apistack.top = top + 1;
}

inline void pushnil(lua_State* s) {
    HksObject* top = s->m_apistack.top;
    top->t = 0;
    top++;
    s->m_apistack.top = top;
    top[-1].v.ptr = 0;
}

namespace hks {

// src: PC_PDB_2019 0x141a38040
int base_hpairs(lua_State* s) {
    hksL_checktable(s, 1);
    pushobject(s, &s->m_apistack.base[-1].v.cClosure->m_upvalues[0]);
    pushobject(s, &s->m_apistack.base[0]);
    pushnil(s);
    return 3;
}

}
}
}   // namespace ns_hkbInternal_hks_base_hpairs

// @f4 0x141a380b0  Havok/script/vm/virtualmachine/lib/lib-base.cpp:468
namespace ns_hkbInternal_hks_base_ipairs {
// src: PC_PDB_2019 0x141a380b0

namespace hkbInternal
{
    union HksValue
    {
        void*        p;
        double       n;
        int          i;
        unsigned int u;
    };

    struct HksObject
    {
        unsigned int t;     // +0x00
        HksValue     v;     // +0x08
    };

    struct ApiStack
    {
        HksObject* top;         // +0x00
        HksObject* base;        // +0x08
        HksObject* alloc_top;   // +0x10
        HksObject* bottom;      // +0x18
    };

    struct lua_State
    {
        char      m_unknown[0x48];
        ApiStack  m_apistack;   // +0x48
    };

    // 0x141a109f0
    void hksL_checktable(lua_State* s, int n);

    namespace hks
    {
        // Pushes the ipairs iterator, the table and 0, and reports three results.
        int base_ipairs(lua_State* s)      // 0x141a380b0
        {
            hkbInternal::hksL_checktable(s, 1);

            ApiStack&  st = s->m_apistack;
            const HksObject* fn = (const HksObject*)((const char*)st.base[-1].v.p + 0x30);

            HksObject* p = st.top;
            *p = *fn;
            st.top = p + 1;

            HksObject* t = st.top;
            t[0] = *st.base;
            t[1].v.i = 0;
            t[1].t = 3;
            st.top = t + 2;
            return 3;
        }
    }
}
}   // namespace ns_hkbInternal_hks_base_ipairs

// @f4 0x141a38120  Havok/script/vm/virtualmachine/lib/lib-base.cpp:478
namespace ns_hkbInternal_hks_base_type {
// src: PC_PDB_2019 0x141a38120
namespace hkbInternal {
struct HksObject { unsigned long long a; unsigned long long b; };
struct HksGlobal { char pad[0x208]; HksObject m_names[64]; };
struct lua_State {
  char pad0[0x10]; HksGlobal* m_global; char pad1[0x30]; HksObject* m_top; HksObject* m_base;
};
int luaL_argerror(lua_State* s, int narg, const char* msg);
namespace hks {
int base_type(lua_State* s)
{
  int type = *(unsigned int*)s->m_base & 0xf;
  if (type == -1)
    luaL_argerror(s, 1, "value expected");
  const HksObject* name = &s->m_global->m_names[type + 0x1b];
  HksObject* top = s->m_top;
  top->a = name->a;
  top->b = name->b;
  s->m_top = top + 1;
  return 1;
}
}
}
}   // namespace ns_hkbInternal_hks_base_type

// @f4 0x141a38190  Havok/script/vm/virtualmachine/lib/lib-base.cpp:505
namespace ns_hkbInternal_hks_base_istable {
extern "C" void hkbInternal_luaL_checkany(void* s, int kind);

struct HksObject
{
    int v_number;
    uint8_t pad08[4];
    int flags;
    uint8_t pad10[4];
};

struct lua_State
{
    uint8_t pad00[0x48];
    HksObject* top;
    HksObject* end;
};

// src: PC_PDB_2019 0x141a38190
int base_istable(lua_State* s)
{
    hkbInternal_luaL_checkany(s, 1);

    HksObject* current = s->end;
    HksObject* base = s->top;

    int tokenType;
    if (current >= base) {
        tokenType = -1;
    } else {
        int kind = current->v_number & 0xf;
        int adjusted = kind - 9;
        tokenType = (unsigned int)adjusted > 1 ? kind : 6;
    }

    HksObject* destination = base - 1;
    s->top = destination;

    if (tokenType == 5 || tokenType == 0xc) {
        destination->flags = 1;
        destination->v_number = 1;
        s->top = destination + 1;
        return 1;
    }

    destination->flags = 0;
    destination->v_number = 1;
    s->top = destination + 1;
    return 1;
}
}   // namespace ns_hkbInternal_hks_base_istable

// @f4 0x141a38220  Havok/script/vm/virtualmachine/lib/lib-base.cpp:525
namespace ns_hkbInternal_hks_base_unpack {
namespace hkbInternal {

struct lua_State;

struct HksObject {
	int type;
	char pad[0xc];
};

namespace hks {
struct CallStack {
	void growApiStack(hkbInternal::lua_State*, int);
};
}

struct lua_State {
	char pad0[0x18];
	hks::CallStack callStack;
	char pad1[0x2f];
	HksObject* top;
	const HksObject* base;
	HksObject* limit;
};

void hksL_checktable(lua_State*, int);
int luaL_optinteger(lua_State*, int, int);
size_t hks_obj_objlen(lua_State*, const HksObject*);
int luaL_error(lua_State*, const char*, ...);
void hks_obj_rawgeti(lua_State*, const HksObject*, int, HksObject*);

inline int objlen_at_base(lua_State* s)
{
	if (s->base >= s->top)
		return 0;
	return (int)hks_obj_objlen(s, s->base);
}

namespace hks {

// src: PC_PDB_2019 0x141a38220
int base_unpack(hkbInternal::lua_State* s)
{
	hksL_checktable(s, 1);
	int i = luaL_optinteger(s, 2, 1);
	int j = luaL_optinteger(s, 3, objlen_at_base(s));
	if (i > j)
		return 0;
	int n = j - i + 1;
	if (n > 0) {
		if (s->top + n > s->limit)
			s->callStack.growApiStack(s, n);
		while (i <= j) {
			HksObject* top = s->top;
			hks_obj_rawgeti(s, s->base, i, top);
			s->top = top + 1;
			++i;
		}
		return n;
	}
	return luaL_error(s, "too many results to unpack");
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_base_unpack

// @f4 0x141a38330  Havok/script/vm/virtualmachine/lib/lib-base.cpp:552
namespace ns_hkbInternal_hks_base_assert {
struct lua_State;
struct HksObject;

struct lua_State
{
    uint8_t pad0[0x48];
    void* m48; // +0x48
    HksObject* m50; // +0x50
};

struct HksObject
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    int m8; // +0x8
};

int hkbInternal_hks_debugbreakpoint(void*, void*);
void* hkbInternal_luaL_checkany(void*, int);
__int64 hkbInternal_luaL_error(void*, void*);
void* hkbInternal_luaL_optlstring(void*, int, const char*, int);

__int64 hkbInternal_hks_base_assert(lua_State* s)
{
    int value2;
    void* result;
    void* result2;
    int result3;
    result = hkbInternal_luaL_checkany(s, 1);
    if (s->m50 < s->m48)
    {
        if ((s->m50->m0 & 0xf) != 0)
        {
            if (!((s->m50->m0 & 0xf) == 1 && s->m50->m8 == 0))
            {
                value2 = 1;
                goto L_3b;
            }
        }
    }
    value2 = 0;
    L_3b: ;
    result2 = hkbInternal_luaL_optlstring(s, 0 + 2, "assertion failed", 0);
    if (value2 == 0)
    {
        result3 = hkbInternal_hks_debugbreakpoint(s, result2);
        if (result3 == 0)
        {
            return hkbInternal_luaL_error(s, result2);
        }
    }
    return ((uint8_t*)s->m48 - (uint8_t*)s->m50) >> 4;
}
}   // namespace ns_hkbInternal_hks_base_assert

// @f4 0x141a38580  Havok/script/vm/virtualmachine/lib/lib-base.cpp:617
namespace ns_hkbInternal_hks_base_tostring {
extern uint64_t hkbInternal_luaL_callmeta(uint64_t, uint64_t, uint64_t);
extern void hkbInternal_luaL_checkany(uint64_t, uint64_t);
extern void hkbInternal_hksL_tostring(uint64_t, uint64_t);

uint64_t hkbInternal_hks_base_tostring(int64_t s)
{
  int callmeta;
  uint32_t *value2;
  uint32_t *value3;

  hkbInternal_luaL_checkany((uint64_t)(s), (uint64_t)(1));
  value3 = (uint32_t *)(*(int64_t *)(s + 0x50) + 0x10);
  for (value2 = *(uint32_t **)(s + 0x48); value2 < value3; value2 = value2 + 4) {
    *value2 = 0;
  }
  *(uint32_t **)(s + 0x48) = value3;
  callmeta = (int)hkbInternal_luaL_callmeta((uint64_t)(s), (uint64_t)(1), (uint64_t)("__tostring"));
  if (callmeta == 0) {
    hkbInternal_hksL_tostring((uint64_t)(s), (uint64_t)(1));
  }
  return 1;
}
}   // namespace ns_hkbInternal_hks_base_tostring

// @f4 0x141a38600  Havok/script/vm/virtualmachine/lib/lib-base.cpp:633
namespace ns_hkbInternal_hks_base_rawequal {
struct lua_State;
struct Object2;
struct Object3;

struct lua_State
{
    uint8_t pad0[0x48];
    void* m48;
    Object2* m50;
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10;
};

struct Object3
{
    int m0;
    uint8_t pad4[0x4];
    int m8;
    uint8_t padc[0x4];
    unsigned char m10;
};

int hkbInternal_hks_obj_rawequal(void*, void*, void*);
void hkbInternal_luaL_checkany(void*, int);

int hkbInternal_hks_base_rawequal(lua_State* s)
{
    hkbInternal_luaL_checkany(s, 1);
    hkbInternal_luaL_checkany(s, 2);
    int value3;
    void* value4;
    if (s->m50 < s->m48)
    {
        value3 = 0;
        value4 = s->m50;
    }
    else
    {
        value3 = 1;
        value4 = 0;
    }
    void* value5;
    int value6;
    if ((void*)&s->m50->m10 < s->m48)
    {
        value5 = &s->m50->m10;
        value6 = 0;
    }
    else
    {
        value6 = 1;
        value5 = 0;
    }
    int value9;
    Object3* value10;
    if (value3 == 0 && value6 == 0)
    {
        void* value7 = s->m48;
        int result3 = hkbInternal_hks_obj_rawequal(s, value4, value5);
        value9 = result3;
        value10 = (Object3*)value7;
    }
    else
    {
        value9 = 0;
        value10 = (Object3*)s->m48;
    }
    (&value10->m0)[0] = 1;
    value10->m8 = (value9 != 0);
    s->m48 = &value10->m10;
    return 1;
}
}   // namespace ns_hkbInternal_hks_base_rawequal

// @f4 0x141a386b0  Havok/script/vm/virtualmachine/lib/lib-base.cpp:642
namespace ns_hkbInternal_hks_base_rawget {
namespace hkbInternal {

struct HksObject
{
    uint32_t t;
    uint32_t pad;
    void* value;
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* alloced;
    HksObject* bottom;
};

struct lua_State
{
    char header[0x18];
    char callStack[0x30];
    ApiStack m_apistack;
};

void hksL_checktable(lua_State* s, int narg);
void luaL_checkany(lua_State* s, int narg);
void hks_obj_rawget(lua_State* s, const HksObject* table, const HksObject* key, HksObject* result);

namespace hks {

// src: PC_PDB_2019 0x141a386b0
int base_rawget(lua_State* s)
{
    hksL_checktable(s, 1);
    luaL_checkany(s, 2);
    HksObject* newTop = s->m_apistack.base + 2;
    for (HksObject* p = s->m_apistack.top; p < newTop; ++p)
        p->t = 0;
    s->m_apistack.top = newTop;
    hks_obj_rawget(s, s->m_apistack.base, newTop - 1, newTop - 1);
    return 1;
}

}
}
}   // namespace ns_hkbInternal_hks_base_rawget

// @f4 0x141a38720  Havok/script/vm/virtualmachine/lib/lib-base.cpp:651
namespace ns_hkbInternal_hks_base_rawset {
struct lua_State
{
    uint64_t m_flags;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint8_t* unk48;
    uint8_t* unk50;
};

void hkbInternal_hksL_checktable(lua_State* node, int value);
void hkbInternal_luaL_checkany(lua_State* node, int value);
void hkbInternal_hks_obj_rawset(lua_State* node, uint8_t* a, uint8_t* b, uint8_t* c);

int hkbInternal_hks_base_rawset(lua_State* s)
{
    hkbInternal_hksL_checktable(s, 1);
    hkbInternal_luaL_checkany(s, 2);
    hkbInternal_luaL_checkany(s, 3);

    uint8_t* end = s->unk50 + 0x30;
    uint8_t* cur = s->unk48;
    if (cur < end) {
        do {
            *(uint32_t*)cur = 0;
            cur += 0x10;
        } while (cur < end);
    }

    uint8_t* c = end - 0x10;
    uint8_t* b = end - 0x20;
    s->unk48 = end;
    uint8_t* a = end - 0x30;
    hkbInternal_hks_obj_rawset(s, a, b, c);
    s->unk48 -= 0x20;
    return 0;
}
}   // namespace ns_hkbInternal_hks_base_rawset

// @f4 0x141a387a0  Havok/script/vm/virtualmachine/lib/lib-base.cpp:661
namespace ns_hkbInternal_hks_base_select {
extern const char str_index_out_of_bound[];

extern "C" void hkbInternal_luaL_checkany(void* s, int n);
extern "C" int hkbInternal_hks_obj_isnumber(void* s, const void* obj);
extern "C" float hkbInternal_hks_obj_tonumber(void* s, const void* obj);
extern "C" int hkbInternal_luaL_error(void* s, const char* message);

namespace hkbInternal {
namespace hks {

struct HksStackValue
{
    uint32_t type;
    uint8_t pad04[4];
    float number;
    uint8_t pad0c[4];
};

struct HksState
{
    uint8_t pad00[0x48];
    HksStackValue* top;
    HksStackValue* base;
};

// src: PC_PDB_2019 0x141a387a0
int base_select(void* s)
{
    HksState* state = (HksState*)s;
    int count = (int)(((uint8_t*)state->top - (uint8_t*)state->base) >> 4);

    hkbInternal_luaL_checkany(s, 1);

    if (state->base < state->top && hkbInternal_hks_obj_isnumber(s, state->base) != 0)
    {
        float value;
        if (state->base >= state->top)
            value = 0.0f;
        else
            value = hkbInternal_hks_obj_tonumber(s, state->base);

        int index = (int)value;
        if (index < 0)
            index += count;

        if (index <= 0)
            return hkbInternal_luaL_error(s, str_index_out_of_bound);

        int remaining = count - index;
        return remaining > 0 ? remaining : 0;
    }

    HksStackValue* slot = state->top;
    int typeValue = count - 1;
    slot->type = 3;
    slot->number = (float)typeValue;
    state->top = slot + 1;
    return 1;
}

}
}
}   // namespace ns_hkbInternal_hks_base_select

// @f4 0x141a38870  Havok/script/vm/virtualmachine/lib/lib-base.cpp:738
namespace ns_hkbInternal_hks_registerGlobalFunctionWithClosure {
typedef uint64_t vfunc_t(...);

namespace hkbInternal {
struct HksObject;
struct lua_State;
}
namespace hkbInternal { void hks_obj_settable(hkbInternal::lua_State *, hkbInternal::HksObject const *, hkbInternal::HksObject const *, hkbInternal::HksObject const *); }
namespace hkbInternal { void hksi_lua_pushlstring(hkbInternal::lua_State *, char const *, unsigned __int64); }
void hkbInternal_hks_registerGlobalFunctionWithClosure(uint8_t *a1,vfunc_t *a2,char *a3, vfunc_t *a4,char *a5);

void hkbInternal_hks_pushcclosure(uint8_t *, vfunc_t *, int, char *, int, int);

void hkbInternal_hks_registerGlobalFunctionWithClosure(uint8_t *s,vfunc_t *global,char *name, vfunc_t *upvalue,char *upvname)
{
    uint32_t *v1;
    uint64_t _Var2;

    if (name == (char *)0x0) {
        v1 = *(uint32_t **)(s + 0x48);
        *v1 = 0;
        *(uint32_t **)(s + 0x48) = v1 + 4;
    }
    else {
        _Var2 = strlen(name);
        hkbInternal::hksi_lua_pushlstring((hkbInternal::lua_State *)(s), (char const *)(name), _Var2);
    }
    hkbInternal_hks_pushcclosure(s,upvalue,0,upvname,1,0);
    hkbInternal_hks_pushcclosure(s,global,1,name,1,0);
    hkbInternal::hks_obj_settable((hkbInternal::lua_State *)(s), (hkbInternal::HksObject const *)((uint8_t *)(s + 0x70)), (hkbInternal::HksObject const *)((uint8_t *)(*(int64_t *)(s + 0x48) + -0x20)), (hkbInternal::HksObject const *)((uint8_t *)(*(int64_t *)(s + 0x48) + -0x10)));
    *(int64_t *)(s + 0x48) = *(int64_t *)(s + 0x48) + -0x20;
    return;
}
}   // namespace ns_hkbInternal_hks_registerGlobalFunctionWithClosure

// @f4 0x141a38950  Havok/script/vm/virtualmachine/lib/lib-coroutine.cpp:21
namespace ns_hkbInternal_hks_coroutine_create {
// hkbInternal::hks::coroutine_create (lib-coroutine.cpp), ref: Lua 5.1.5 lbaselib.c luaB_cocreate (MIT), the base of Havok Script
namespace hkbInternal {
    struct lua_State;
    struct HksObject { unsigned int t; unsigned int pad; unsigned __int64 v; };
    struct ApiStack { HksObject* top; HksObject* base; HksObject* alloc_top; HksObject* bottom; };
    struct lua_State { char pad[0x48]; ApiStack m_apistack; };
    void luaL_argcheck(hkbInternal::lua_State * s, int cond, int narg, const char * extramsg);
    lua_State* lua_newthread(lua_State * s);
}
namespace hkbInternal { namespace hks {

inline bool hkl_isfunction(lua_State* L, int idx)
{
    HksObject* o = L->m_apistack.base + (idx - 1);
    if (o >= L->m_apistack.top) return false;
    if ((o->t & 0xf) - 9u > 1u) return false;
    return true;
}

inline bool hkl_iscfunction(lua_State* L, int idx)
{
    HksObject* o = L->m_apistack.base + (idx - 1);
    if (o >= L->m_apistack.top) return false;
    if ((o->t & 0xf) == 10) return true;
    return false;
}

int coroutine_create(lua_State* s)
{
    luaL_argcheck(s,
        hkl_isfunction(s, 1) && !hkl_iscfunction(s, 1),
        1, "Lua function expected");
    lua_State* nl = lua_newthread(s);
    HksObject* t = s->m_apistack.top;
    *t = *s->m_apistack.base;
    HksObject* n = t + 1;
    s->m_apistack.top = n;
    if (s != nl) {
        *nl->m_apistack.top++ = *(n - 1);
        --s->m_apistack.top;
    }
    return 1;
}
}}
}   // namespace ns_hkbInternal_hks_coroutine_create

// @f4 0x141a38a00  Havok/script/vm/virtualmachine/lib/lib-coroutine.cpp:30
namespace ns_hkbInternal_hks_coroutine_resume_helper {
namespace hkbInternal {

struct HksObject {
    long long a;
    long long b;
};

struct lua_State;

namespace hks {

struct CallStack {
    char m_pad[0x30];
    void growApiStack(lua_State* s, int n);
};

int coroutine_resume_helper(lua_State* s, lua_State* co, int narg);

}  // namespace hks

struct lua_State {
    char m_header[0x18];
    hks::CallStack m_callStack;
    HksObject* m_top;
    HksObject* m_bottom;
    HksObject* m_max;
    HksObject* m_base;
    char m_pad[0xc0 - 0x68];
    int m_status;
};

int lua_resume(lua_State* L, int narg);
void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);

namespace hks {

// src: PC_PDB_2019 0x141a38a00
int coroutine_resume_helper(lua_State* s, lua_State* co, int narg)
{
    if (narg > 0 && co->m_top + (long long)narg > co->m_max)
        co->m_callStack.growApiStack(co, narg);

    if (co->m_status == 2) {
        hksi_lua_pushlstring(s, "cannot resume running coroutine", 31);
        return -1;
    }
    if (co->m_status == 4 || (co->m_status == 1 && (int)(co->m_top - co->m_bottom) == 0)) {
        hksi_lua_pushlstring(s, "cannot resume a dead coroutine", 30);
        return -1;
    }
    if (s != co) {
        HksObject* from = s->m_top - narg;
        HksObject* to = co->m_top;
        for (long long i = narg; i != 0; i--) {
            *to++ = *from++;
        }
        co->m_top += narg;
        s->m_top -= narg;
    }
    int status = lua_resume(co, narg);
    if ((status + 2) & ~2) {
        if (co != s) {
            HksObject* src = co->m_top;
            HksObject* dst = s->m_top;
            *dst = src[-1];
            s->m_top++;
            co->m_top--;
        }
        return -1;
    }
    int nres = (int)(co->m_top - co->m_bottom);
    if (narg > 0 && s->m_top + narg > s->m_max)
        s->m_callStack.growApiStack(s, narg);
    if (co != s) {
        HksObject* from = co->m_top - nres;
        HksObject* to = s->m_top;
        for (long long i = nres; i != 0; i--) {
            *to++ = *from++;
        }
        s->m_top += nres;
        co->m_top -= nres;
    }
    return nres;
}

}  // namespace hks
}  // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_coroutine_resume_helper

// @f4 0x141a38be0  Havok/script/vm/virtualmachine/lib/lib-coroutine.cpp:77
namespace ns_hkbInternal_hks_coroutine_resume {
namespace hkbInternal
{
union HksValue
{
    void* ptr;
    int b;
    float n;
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
struct hksInstruction;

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

enum { TBOOLEAN = 1, TTHREAD = 8 };

void luaL_argcheck(lua_State* s, int cond, int narg, const char* msg);   // src: PC_PDB_2019 0x141a0f440
// src: PC_PDB_2019 0x141a519b0 (body equal to the game out-of-line copy)
inline void hksi_lua_insert(lua_State* s, int idx)
{
    HksObject* top = s->m_apistack.top;
    const int n = idx > 0 ? static_cast<int>(top - s->m_apistack.base) - idx + 1 : -idx;
    const HksObject tmp = top[-1];
    for (int i = 1; i < n; ++i)
        top[-i] = top[-i - 1];
    *(top - n) = tmp;
    s->m_apistack.top = top;
}

namespace hks
{
int coroutine_resume_helper(lua_State* s, lua_State* co, int narg);       // src: PC_PDB_2019 0x141a38a00

// src: PC_PDB_2019 0x141a38be0
int coroutine_resume(lua_State* s)
{
    HksObject* base = s->m_apistack.base;
    lua_State* co;
    if (base < s->m_apistack.top && (base->t & 0xf) == TTHREAD)
        co = static_cast<lua_State*>(base->v.ptr);
    else
        co = 0;
    luaL_argcheck(s, co != 0, 1, "a thread expected");
    const int r = coroutine_resume_helper(s, co, static_cast<int>(s->m_apistack.top - s->m_apistack.base) - 1);
    if (r < 0)
    {
        HksObject* top = s->m_apistack.top;
        top->t = TBOOLEAN;
        top->v.b = 0;
        s->m_apistack.top = top + 1;
        hksi_lua_insert(s, -2);
        return 2;
    }
    HksObject* top = s->m_apistack.top;
    top->t = TBOOLEAN;
    top->v.b = 1;
    s->m_apistack.top = top + 1;
    hksi_lua_insert(s, -1 - r);
    return r + 1;
}
}
}
}   // namespace ns_hkbInternal_hks_coroutine_resume

// @f4 0x141a38cd0  Havok/script/vm/virtualmachine/lib/lib-coroutine.cpp:97
struct Node200
{
    char pad[0x200];
    void* owner;
};

struct StackEntry
{
    int state;
    char pad[4];
    void* owner;
};

struct StackOwner
{
    char pad0[0x10];
    Node200* node;
    char pad1[0x30];
    StackEntry* current;
};

int hkbInternal_hks_coroutine_running(StackOwner* self)
{
    StackEntry* entry = self->current;
    entry->owner = self;
    entry->state = 8;
    Node200* node = self->node;
    int eq = 0;
    eq = (node->owner == self);
    StackEntry* next = entry + 1;
    self->current = next;
    if (eq)
    {
        entry = next - 1;
        entry->state = 0;
        self->current = entry + 1;
    }
    return 1;
}

// @f4 0x141a38d20  Havok/script/vm/virtualmachine/lib/lib-coroutine.cpp:108
struct ThreadState
{
    uint8_t unk00[0x48];
    uint64_t unk48;
    uint64_t unk50;
    uint8_t unk58[0xc0 - 0x58];
    uint32_t state;
};

const char* hkbInternal_hks_threadGetStatus(const void* self, ThreadState* thread)
{
    if (self == thread)
        return "running";

    switch (thread->state)
    {
    case 1:
    {
        int64_t diff = (int64_t)(thread->unk48 - thread->unk50);
        const char* dead = "dead";
        const char* suspended = "suspended";
        return (int)(diff >> 4) != 0 ? suspended : dead;
    }
    case 2:
        return "normal";
    case 3:
        return "suspended";
    case 4:
        return "dead";
    default:
        return 0;
    }
}

// @f4 0x141a38d90  Havok/script/vm/virtualmachine/lib/lib-coroutine.cpp:138
namespace ns_hkbInternal_hks_coroutine_status {
namespace hkbInternal {

struct HksObject
{
    uint32_t t;
    uint32_t pad;
    void* value;
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* alloced;
    HksObject* bottom;
};

struct lua_State
{
    char header[0x18];
    char callStack[0x30];
    ApiStack m_apistack;
};

void luaL_checktype(lua_State* s, int narg, int t);
void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);

namespace hks {

const char* threadGetStatus(lua_State* s, lua_State* thread);

inline lua_State* tothread(lua_State* s, int idx)
{
    HksObject* o = s->m_apistack.base + (idx - 1);
    if (o >= s->m_apistack.top)
        return 0;
    return (o->t & 0xf) == 8 ? (lua_State*)o->value : 0;
}

// src: PC_PDB_2019 0x141a38d90
int coroutine_status(lua_State* s)
{
    luaL_checktype(s, 1, 8);
    lua_State* co = tothread(s, 1);
    HksObject* top = s->m_apistack.top;
    const char* status = threadGetStatus(s, co);
    if (!status)
    {
        HksObject* next = top + 1;
        top->t = 0;
        s->m_apistack.top = next;
        return 1;
    }
    hksi_lua_pushlstring(s, status, strlen(status));
    return 1;
}

}
}
}   // namespace ns_hkbInternal_hks_coroutine_status

// @f4 0x141a38e20  Havok/script/vm/virtualmachine/lib/lib-coroutine.cpp:152
namespace ns_hkbInternal_hks_wrap_resume {
namespace hkbInternal {
    struct lua_State;

    struct TValue {
        uint32_t tt;
        union {
            void* ptr;
            lua_State* thread;
            struct Closure* closure;
        } v;
    };

    struct Closure {
        uint8_t pad[0x30];
        TValue upvalue;
    };

    struct lua_State {
        uint8_t pad[0x48];
        TValue* top;
        TValue* base;
    };
}

int hkbInternal_hks_coroutine_resume_helper(hkbInternal::lua_State* s, hkbInternal::lua_State* co, ptrdiff_t narg);
void hkbInternal_lua_error(hkbInternal::lua_State* s);

namespace hkbInternal {
    namespace hks {
        // src: PC_PDB_2019 0x141a38e20
        int wrap_resume(lua_State* s) {
            TValue* base = s->base;
            TValue& upval = base[-1].v.closure->upvalue;
            lua_State* co = ((upval.tt & 0xf) == 8) ? upval.v.thread : nullptr;
            int res = hkbInternal_hks_coroutine_resume_helper(s, co, s->top - base);
            if (res < 0) {
                hkbInternal_lua_error(s);
            }
            return res;
        }
    }
}
}   // namespace ns_hkbInternal_hks_wrap_resume

// @f4 0x141a38e80  Havok/script/vm/virtualmachine/lib/lib-coroutine.cpp:165
namespace ns_hkbInternal_hks_coroutine_wrap {
struct lua_State
{
    uint64_t unk00;
};

extern const char str_wrap_resume[];

extern "C" void hkbInternal_hks_coroutine_create(lua_State* context);
extern "C" void hkbInternal_hks_wrap_resume();
extern "C" void hkbInternal_hks_pushcclosure(lua_State* context, void (*callback)(), uint32_t count, const char* name, uint32_t unk20, uint32_t unk28);

int hkbInternal_hks_coroutine_wrap(lua_State* s)
{
    hkbInternal_hks_coroutine_create(s);
    hkbInternal_hks_pushcclosure(s, hkbInternal_hks_wrap_resume, 1, str_wrap_resume, 1, 0);
    return 1;
}
}   // namespace ns_hkbInternal_hks_coroutine_wrap

// @f4 0x141a38ed0  Havok/script/vm/virtualmachine/lib/lib-coroutine.cpp:172
namespace ns_hkbInternal_hks_coroutine_yield {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct StackValue
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct lua_State
{
    uint8_t unknown000[0x48];
    StackValue* stackTop;
    StackValue* stackBottom;
};

int hkbInternal_lua_yield(lua_State* state, int64_t count);

int hkbInternal_hks_coroutine_yield(lua_State* s)
{
    return hkbInternal_lua_yield(s, s->stackTop - s->stackBottom);
}
}   // namespace ns_hkbInternal_hks_coroutine_yield

// @f4 0x141a38ef0  Havok/script/vm/virtualmachine/lib/lib-coroutine.cpp:177
namespace ns_hkbInternal_hks_coroutine_setname {
struct lua_State;

struct HksObject
{
    uint32_t tag;
    uint32_t unk04;
    lua_State* coroutine;
};

struct lua_State
{
    uint8_t unk00[0x48];
    HksObject* end;
    HksObject* position;
};

const char* hkbInternal_luaL_checklstring(lua_State* state, int index, uint64_t* length);
void hkbInternal_hks_setname(lua_State* state, const char* name);

int hkbInternal_hks_coroutine_setname(lua_State* s)
{
    lua_State* coroutine = s;

    if (s->position < s->end && (s->position->tag & 0xf) == 8) {
        HksObject* position = s->position;
        HksObject* end = s->end;

        if (!(position >= end) && (position->tag & 0xf) == 8)
            coroutine = position->coroutine;
        else
            coroutine = 0;

        int offset = -(int)(end - position);
        for (; offset < 0; ++offset)
            end[offset] = end[offset + 1];

        s->end = end - 1;
    }

    const char* name = hkbInternal_luaL_checklstring(s, -1, 0);
    hkbInternal_hks_setname(coroutine, name);
    return 0;
}
}   // namespace ns_hkbInternal_hks_coroutine_setname

// @f4 0x141a38fa0  Havok/script/vm/virtualmachine/lib/lib-coroutine.cpp:189
namespace ns_hkbInternal_hks_coroutine_getname {
namespace hkbInternal {
struct lua_State;
struct TValue {
    union {
        int tt;
        unsigned char type;
    };
    lua_State* thread;
};
struct lua_State {
    char header[0x48];
    TValue* top;
    TValue* base;
};
const char* hks_getname(lua_State* s);
void luaL_argcheck(lua_State* s, int cond, int arg, const char* msg);
void hksi_lua_pushlstring(lua_State* s, const char* str, unsigned long long len);

namespace hks {
// src: PC_PDB_2019 0x141a38fa0
int coroutine_getname(lua_State* s)
{
    lua_State* co = s;
    if ((int)(s->top - s->base) > 0) {
        TValue* o = s->base;
        luaL_argcheck(s, o >= s->top ? 0 : (o->type & 0xf) == 8, 1, "coroutine expected");
        o = s->base;
        TValue* top = s->top;
        co = (o < top && (o->tt & 0xf) == 8) ? o->thread : 0;
        long long idx = -(int)(top - o);
        for (long long i = idx; i < 0; i++)
            top[i] = top[i + 1];
        s->top = top - 1;
    }
    const char* name = hks_getname(co);
    if (!name) {
        TValue* t = s->top;
        t->tt = 0;
        s->top = t + 1;
        return 1;
    }
    hksi_lua_pushlstring(s, name, strlen(name));
    return 1;
}
}
}
}   // namespace ns_hkbInternal_hks_coroutine_getname

// @f4 0x141a390c0  Havok/script/vm/virtualmachine/lib/lib-debug.cpp:30
namespace ns_hkbInternal_hks_debug_print {
namespace hkbInternal
{
struct lua_State;

// One script value slot: sixteen bytes.
struct TValue
{
    void* m_first;
    void* m_second;
};

int hks_debugprint(lua_State* L, int level);
}

// src: REASONED (no name in the shared symbol map; reports the value-stack size)
int hkbInternal_hks_debug_print(hkbInternal::lua_State* s)
{
    hkbInternal::TValue* pEnd = *(hkbInternal::TValue**)((char*)s + 0x48);
    hkbInternal::TValue* pBegin = *(hkbInternal::TValue**)((char*)s + 0x50);
    return hkbInternal::hks_debugprint(s, (int)(pEnd - pBegin));
}
}   // namespace ns_hkbInternal_hks_debug_print

// @f4 0x141a390e0  Havok/script/vm/virtualmachine/lib/lib-debug.cpp:36
namespace ns_hkbInternal_hks_debug_c_breakpoint {
namespace hkbInternal { namespace hks {
// src: PC_PDB_2019 0x141a390e0
int debug_c_breakpoint() { __debugbreak(); return 0; }
} }
}   // namespace ns_hkbInternal_hks_debug_c_breakpoint

// @f4 0x141a390f0  Havok/script/vm/virtualmachine/lib/lib-debug.cpp:43
namespace ns_hkbInternal_hks_debug_setfenv {
namespace hkbInternal
{
	struct HksObject { uint64_t raw[2]; };

	struct lua_State
	{
		uint8_t unk00[0x48];
		HksObject* m_top;   // 48
		HksObject* m_base;  // 50

		void hkbInternal_luaL_checktype(int idx, int type);  // check argument type
		int hkbInternal_hks_debug_setfenv();
	};

	int hks_obj_setfenv(lua_State* s, const HksObject* obj, const HksObject* env);

	// src: reasoned - sets the environment table on top of the stack for the value below it, popping the table;
	// returns whether it was applied.
	int lua_State::hkbInternal_hks_debug_setfenv()
	{
		if (static_cast<int>(m_top - m_base) < 2)
			return 0;
		hkbInternal_luaL_checktype(-1, 5);
		const HksObject* obj = m_top - 2;
		const int result = obj >= m_base ? hks_obj_setfenv(this, obj, m_top - 1) : 0;
		m_top--;
		return result != 0;
	}
}
}   // namespace ns_hkbInternal_hks_debug_setfenv

// @f4 0x141a39170  Havok/script/vm/virtualmachine/lib/lib-debug.cpp:64
namespace ns_hkbInternal_hks_debug_setfname {
namespace hkbInternal {

struct HksObject
{
    uint64_t value;     // 0x00
    uint64_t type;      // 0x08
};

struct lua_State
{
    char pad00[0x48];
    HksObject* top;     // 0x48
    HksObject* base;    // 0x50
};

const char* luaL_checklstring(lua_State* L, int narg, uint64_t* len);

}

void hkbInternal_luaL_checktype(hkbInternal::lua_State* L, int narg, int type);
void hkbInternal_hks_setfname(hkbInternal::lua_State* L, const char* name);

// src: PC_PDB_2019 0x141a39170
int hkbInternal_hks_debug_setfname(hkbInternal::lua_State* s)
{
    hkbInternal_luaL_checktype(s, 1, 6);
    const char* name = hkbInternal::luaL_checklstring(s, 2, 0);
    hkbInternal::HksObject* top = s->top;
    *top = *s->base;
    s->top = top + 1;
    hkbInternal_hks_setfname(s, name);
    return 0;
}
}   // namespace ns_hkbInternal_hks_debug_setfname

// @f4 0x141a391d0  Havok/script/vm/virtualmachine/lib/lib-debug.cpp:73
extern void hkbInternal_hks_obj_getfenv(uint64_t, uint64_t, uint64_t);

uint64_t hkbInternal_hks_debug_getfenv(int64_t s)
{
  uint32_t *value1;

  value1 = *(uint32_t **)(s + 0x48);
  if ((int)(((int64_t)value1 - (int64_t)*(uint32_t **)(s + 0x50)) >> 4) < 1){
    return 0;
  }
  if (value1 + -4 < *(uint32_t **)(s + 0x50)) {
    *value1 = 0;
  }
  else {
    hkbInternal_hks_obj_getfenv((uint64_t)(s), (uint64_t)(value1 + -4), (uint64_t)(value1));
  }
  *(uint32_t **)(s + 0x48) = value1 + 4;
  return 1;
}

// @f4 0x141a39240  Havok/script/vm/virtualmachine/lib/lib-debug.cpp:85
namespace ns_hkbInternal_hks_debug_getinfo {
namespace hkbInternal {
struct HksObject {
    int t;
    union { void* object; float number; } v;
};
struct lua_State {
    char callState[72];
    struct ApiStack { HksObject *top, *base; } m_apistack;
};
struct lua_Debug {
    int event;
    const char *name, *namewhat, *what, *source;
    int currentline, nups, nparams, ishksfunc, linedefined, lastlinedefined;
    char short_src[512];
    int callstack_level, is_tail_call;
};

int hksi_lua_type(lua_State*, int);
lua_State* hksi_lua_tothread(lua_State*, int);
const char* luaL_optlstring(lua_State*, int, const char*, unsigned __int64*);
int hksi_lua_isnumber(lua_State*, int);
int hksi_lua_tointeger(lua_State*, int);
int lua_getstack(lua_State*, int, lua_Debug*);
int hksi_lua_isfunction(lua_State*, int);
void hksi_lua_pushvalue(lua_State*, int);
int hkss_stringPrint(char*, unsigned __int64, const char*, ...);
int lua_getinfo(lua_State*, const char*, lua_Debug*);
int luaL_error(lua_State*, const char*, ...);
int luaL_argerror(lua_State*, int, const char*);
void lua_createtable(lua_State*, int, int);
void hksi_lua_pushlstring(lua_State*, const char*, unsigned __int64);
void hksi_lua_setfield(lua_State*, int, const char*);

static inline void setTop(lua_State* s, int index) {
    if (index >= 0) {
        HksObject* end = s->m_apistack.base + index;
        for (HksObject* slot = s->m_apistack.top; slot < end; ++slot)
            slot->t = 0;
        s->m_apistack.top = end;
    } else {
        s->m_apistack.top += index + 1;
    }
}

static inline void moveResults(lua_State* from, lua_State* to, int count) {
    if (from == to) return;
    HksObject* source = from->m_apistack.top - count;
    HksObject* dest = to->m_apistack.top;
    for (ptrdiff_t i = count; i != 0; --i) *dest++ = *source++;
    to->m_apistack.top += count;
    from->m_apistack.top -= count;
}

static inline void pushNil(lua_State* s) {
    HksObject* slot = s->m_apistack.top;
    slot->t = 0;
    s->m_apistack.top = slot + 1;
}
static inline void setStringField(lua_State* s, const char* key, const char* value) {
    if (!value) pushNil(s);
    else hksi_lua_pushlstring(s, value, strlen(value));
    hksi_lua_setfield(s, -2, key);
}
static inline void setNumberField(lua_State* s, const char* key, float value) {
    HksObject* slot = s->m_apistack.top;
    slot->t = 3;
    slot->v.number = value;
    s->m_apistack.top = slot + 1;
    hksi_lua_setfield(s, -2, key);
}
}

using namespace hkbInternal;

static inline lua_State* getThread(lua_State* s, int& index) {
    lua_State* thread = s;
    index = 1;
    if (hksi_lua_type(thread, index) == 8) {
        thread = hksi_lua_tothread(thread, 1);
        index = 2;
    }
    return thread;
}

int hkbInternal_hks_debug_getinfo(lua_State* s) {
    int arg;
    lua_State* thread = getThread(s, arg);
    const char* options = luaL_optlstring(s, arg + 1, "nSluf", 0);
    setTop(s, arg);
    int previous = static_cast<int>(thread->m_apistack.top - thread->m_apistack.base);
    lua_Debug ar;
    char query[16];
    if (hksi_lua_isnumber(s, arg)) {
        if (!lua_getstack(thread, hksi_lua_tointeger(s, arg), &ar)) {
            pushNil(s);
            return 1;
        }
        hkss_stringPrint(query, sizeof(query), "%s", options);
    } else if (hksi_lua_isfunction(s, arg)) {
        hksi_lua_pushvalue(s, arg);
        moveResults(s, thread, 1);
        hkss_stringPrint(query, sizeof(query), ">%s", options);
    } else {
        return luaL_argerror(s, arg, "function or level expected");
    }

    for (const char* p = (query[0] == '>' ? query + 1 : query); *p; ++p) {
        switch (*p) {
        case 'L': case 'S': case 'f': case 'l': case 'n': case 'u': break;
        default: return luaL_argerror(s, arg + 2, "invalid option");
        }
    }
    if (!lua_getinfo(thread, query, &ar))
        return luaL_error(s, "couldn't get debug info");
    int results = static_cast<int>(thread->m_apistack.top - thread->m_apistack.base) - previous;
    moveResults(thread, s, results);
    lua_createtable(s, 0, 0);
    for (const char* p = query; *p; ++p) {
        switch (*p) {
        case 'n':
            setStringField(s, "name", ar.name);
            setStringField(s, "namewhat", ar.namewhat);
            break;
        case 'S':
            setStringField(s, "source", ar.source);
            setStringField(s, "short_src", ar.short_src);
            setNumberField(s, "linedefined", static_cast<float>(ar.linedefined));
            setNumberField(s, "lastlinedefined", static_cast<float>(ar.lastlinedefined));
            setStringField(s, "what", ar.what);
            break;
        case 'l': setNumberField(s, "currentline", static_cast<float>(ar.currentline)); break;
        case 'u': setNumberField(s, "nups", static_cast<float>(ar.nups)); break;
        case 'L': {
            HksObject* slot = s->m_apistack.top;
            *slot = slot[-2];
            s->m_apistack.top = slot + 1;
            hksi_lua_setfield(s, -2, "activelines");
            break;
        }
        case 'f':
            hksi_lua_pushvalue(s, -1 - results);
            hksi_lua_setfield(s, -2, "func");
            break;
        }
    }
    return 1;
}
}   // namespace ns_hkbInternal_hks_debug_getinfo

// @f4 0x141a397d0  Havok/script/vm/virtualmachine/lib/lib-debug.cpp:227
namespace ns_hkbInternal_hks_debug_getlocal {
// Havok Script (hks) debug library: getlocal, after Lua 5.1's ldblib.c, with the hks stack inlines.
namespace hkbInternal
{
    struct HksObject
    {
        uint32_t t;
        uint32_t pad;
        void* v;
    };

    struct lua_State
    {
        uint8_t pad0000[0x48];
        HksObject* m_top;    // 0x48
        HksObject* m_base;   // 0x50
    };

    struct lua_Debug
    {
        uint64_t m_data[0x4a];   // 0x250 bytes
    };

    enum
    {
        LUA_TNONE = -1,
        LUA_TFUNCTION = 6,
        LUA_TTHREAD = 8,
        LUA_TIFUNCTION = 9,
        LUA_TCFUNCTION = 10
    };

    int luaL_checkinteger(lua_State* L, int narg);
    int lua_getstack(lua_State* L, int level, lua_Debug* ar);
    const char* lua_getlocal(lua_State* L, lua_Debug* ar, int n);
    int luaL_argerror(lua_State* L, int narg, const char* extramsg);
    void hksi_lua_pushlstring(lua_State* L, const char* s, size_t l);

    __forceinline int hksi_lua_type(lua_State* L, int idx)
    {
        const HksObject* o = L->m_base + (idx - 1);
        if (o >= L->m_top)
            return LUA_TNONE;
        int t = o->t & 0xf;
        if (t == LUA_TIFUNCTION || t == LUA_TCFUNCTION)
            return LUA_TFUNCTION;
        return t;
    }

    __forceinline lua_State* hksi_lua_tothread(lua_State* L, int idx)
    {
        const HksObject* o = L->m_base + (idx - 1);
        if (o >= L->m_top)
            return 0;
        if ((o->t & 0xf) != LUA_TTHREAD)
            return 0;
        return (lua_State*)o->v;
    }

    __forceinline lua_State* getthread(lua_State* L, int* arg)
    {
        *arg = hksi_lua_type(L, 1) == LUA_TTHREAD;
        if (*arg)
            return hksi_lua_tothread(L, 1);
        return L;   // function will operate over current thread
    }

    __forceinline void hksi_lua_xmove1(lua_State* from, lua_State* to)
    {
        if (from == to)
            return;
        const HksObject* src = &from->m_top[-1];
        HksObject* dst = to->m_top;
        *dst = *src;
        to->m_top += 1;
        from->m_top -= 1;
    }

    // swap the two top values
    __forceinline void hksi_lua_insert2(lua_State* L)
    {
        HksObject* __restrict top = L->m_top;
        HksObject c = *(top + (-1));
        top[-1] = top[-2];
        top[-2] = c;
        L->m_top = top;
    }
}

extern const char str_level_out_of_range[];   // "level out of range"

// src: PC_PDB_2019 0x141a397d0
int hkbInternal_hks_debug_getlocal(hkbInternal::lua_State* s)   // db_getlocal
{
    using namespace hkbInternal;
    int arg;
    lua_State* L1 = getthread(s, &arg);
    lua_Debug ar;
    int level = luaL_checkinteger(s, arg + 1);
    int n = luaL_checkinteger(s, arg + 2);
    if (level < 0)
        return 0;
    if (!lua_getstack(L1, level, &ar))   // out of range?
        return luaL_argerror(s, arg + 1, str_level_out_of_range);
    const char* name = lua_getlocal(L1, &ar, n);
    if (!name)
        return 0;
    hksi_lua_xmove1(L1, s);
    hksi_lua_pushlstring(s, name, strlen(name));
    hksi_lua_insert2(s);
    return 2;
}
}   // namespace ns_hkbInternal_hks_debug_getlocal
