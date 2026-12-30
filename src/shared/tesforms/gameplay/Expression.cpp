// Functions of shared/tesforms/gameplay/Expression in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include <stdlib.h>
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/ManagedObject.h"
#include "types/ExpressionOperand.h"

// @f4 0x1404c4980  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* Expression_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x1404c49a0  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool Expression_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::Expression_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x1404c49e0  shared/tesforms/gameplay/expression.cpp:183
struct IntField
{
    int value;
};

// Stores a new value in the field this object starts with.
void CExpression_SetError(IntField* self, int value)
{
    self->value = value;
}

// @f4 0x1404c49f0  shared/tesforms/gameplay/expression.cpp:167
struct Object
{
	volatile unsigned int u0;
	char pad04[0x500];
	volatile unsigned int u504;
	char pad508[0x100];
	volatile unsigned int u608;
};


Object* CExpression_ctor(Object* apThis)
{
	apThis->u504 = 0xffffffff;
	apThis->u608 = 0xffffffff;
	apThis->u0 = 0;
	return apThis;
}

// @f4 0x1404c4a20  shared/tesforms/gameplay/expression.cpp:175
// Does nothing (an empty override or callback).
void CExpression_dtor()
{
}

// @f4 0x1404c4a30  shared/tesforms/gameplay/expression.cpp:203
namespace ns_CExpression_InfixToPostfix {
enum EXPRESSION_OPERATORS {
  OpenGroup, CloseGroup, LogicalAnd, LogicalOr, LessEqual, Less, GreaterEqual,
  Greater, Equal, NotEqual, Subtract, Add, Multiply, Divide, Modulo, Negate,
  Operand
};

struct ExpressionOperator {
  EXPRESSION_OPERATORS token;
  signed char precedence;
  char spelling[3];
};

extern ExpressionOperator scriptOperators[];


template <class T, unsigned Capacity> struct Stack {
  T items[Capacity];
  int top;
  void clear() { top = -1; }
  bool empty() const { return top == -1; }
  bool full() const { return top + 1 == Capacity; }
  T pop() { return items[top--]; }
  void push(T value) { items[++top] = value; }
};

enum EXPRESSION_ERROR { Success = 0, StackOverflow = 2, MismatchedGroups = 5 };

class CExpression {
public:
  char *InfixToPostfix(char *apInfix, unsigned &auiSize);
  EXPRESSION_ERROR m_ExpressionError;
  char m_Infix[512], m_Postfix[512];
  Stack<EXPRESSION_OPERATORS, 64> m_charStack;
  Stack<ExpressionOperand, 32> m_operandStack;
};

extern unsigned int CExpression_GetNextToken(CExpression *self, char **appInput, char *apToken,
                                    EXPRESSION_OPERATORS &aeOperator, bool abEndian,
                                    char **apScriptData);

// src: PC_PDB_2019 0x1404c4a30
char *CExpression::InfixToPostfix(char *apInfix, unsigned &auiSize) {
  m_charStack.clear();
  m_operandStack.clear();
  m_ExpressionError = Success;
  char *start = m_Infix;
  *start = '(';
  char *input = start + 1;
  memcpy(input, apInfix, auiSize);
  input += auiSize;
  char *ifptr = m_Infix;
  *input++ = ')';
  *input = 0;
  char *output = m_Postfix;
  *output = 0;
  bool afterOperand = false;

  unsigned count;
  do {
    char token[64];
    EXPRESSION_OPERATORS eNewOperator = Operand;
    count = CExpression_GetNextToken(this, &ifptr, token, eNewOperator, false, 0);
    EXPRESSION_OPERATORS current;
    if (count) {
      current = eNewOperator;
      if (current < Operand) {
        switch (current) {
        case OpenGroup:
          if (m_charStack.full()) {
            m_ExpressionError = StackOverflow;
            return 0;
          }
          m_charStack.push(OpenGroup);
          break;
        case CloseGroup: {
          if (m_charStack.empty()) {
            m_ExpressionError = MismatchedGroups;
            return 0;
          }
          EXPRESSION_OPERATORS popped = m_charStack.pop();
          while (popped != OpenGroup) {
            *output++ = ' ';
            const char *op = scriptOperators[popped].spelling;
            size_t size = strlen(op);
            memcpy(output, op, size);
            output += size;
            popped = m_charStack.pop();
          }
          break;
        }
        case Subtract:
          if (!afterOperand)
            current = Negate;
          // Fall through to place the operator on the stack.
        default:
          if (!m_charStack.empty()) {
            const EXPRESSION_OPERATORS incoming = current;
            while (!m_charStack.empty()) {
              EXPRESSION_OPERATORS popped = m_charStack.pop();
              if (scriptOperators[popped].precedence <
                  scriptOperators[incoming].precedence) {
                m_charStack.push(popped);
                break;
              }
              *output++ = ' ';
              const char *op = scriptOperators[popped].spelling;
              size_t size = strlen(op);
              memcpy(output, op, size);
              output += size;
            }
          }
          if (m_charStack.full()) {
            m_ExpressionError = StackOverflow;
            return 0;
          }
          m_charStack.push(current);
          break;
        }
      } else {
        *output++ = ' ';
        memcpy(output, token, count);
        output += count;
      }
    } else {
      current = eNewOperator;
    }
    if (current == Operand)
      afterOperand = true;
    else if (current >= LogicalAnd && current <= Negate)
      afterOperand = false;
  } while (count);
  *output = 0;
  if (!m_charStack.empty()) {
    m_ExpressionError = MismatchedGroups;
    return 0;
  }
  auiSize = static_cast<unsigned>(output - m_Postfix);
  return m_Postfix;
}
}   // namespace ns_CExpression_InfixToPostfix

// @f4 0x1404c4d40  shared/tesforms/gameplay/expression.cpp:369
namespace ns_CExpression_GetNextToken {
enum EXPRESSION_OPERATORS : int
{
    EO_OPEN_GROUP,
    EO_CLOSE_GROUP,
    EO_LOGICAL_AND,
    EO_LOGICAL_OR,
    EO_LESS_EQUAL,
    EO_LESS,
    EO_GREATER_EQUAL,
    EO_GREATER,
    EO_EQUAL,
    EO_NOT_EQUAL,
    EO_SUBTRACT,
    EO_ADD,
    EO_MULTIPLY,
    EO_DIVIDE,
    EO_MODULO,
    EO_NEGATE,
    EO_OPERAND,
    EO_COUNT = EO_OPERAND
};

enum EXPRESSION_ERROR : int
{
    EE_NONE = 0,
    EE_STACK_OVERFLOW = 2,
    EE_BAD_OPERATOR = 5
};

struct ExpressionOperator
{
    EXPRESSION_OPERATORS eOperator;
    signed char cPrecedence;
    char pSpelling[3];
};

extern ExpressionOperator scriptOperators[EO_COUNT];


template <class T, unsigned int Capacity>
struct Stack
{
    T Items[Capacity];
    int iTop;
};

class CExpression
{
public:
    unsigned int GetNextToken(char** appInput, char* apToken, EXPRESSION_OPERATORS& aeOperator, bool abEndian, char** apScriptData);

private:
    EXPRESSION_ERROR m_ExpressionError;
    char m_Infix[512];
    char m_Postfix[512];
    Stack<EXPRESSION_OPERATORS, 64> m_charStack;
    Stack<ExpressionOperand, 32> m_operandStack;
};

// src: PC_PDB_2019 0x1404c4d40
unsigned int CExpression::GetNextToken(char** appInput, char* apToken, EXPRESSION_OPERATORS& aeOperator, bool abEndian, char** apScriptData)
{
    char* pInput = *appInput;
    char* pToken = apToken;
    bool bOperatorAllowed = true;
    aeOperator = EO_OPERAND;

    while (*pInput && *pInput < '!')
    {
        ++pInput;
        if (abEndian && apScriptData)
            ++*apScriptData;
    }

    while (*pInput)
    {
        char cCurrent = *pInput;
        unsigned short usCode = *reinterpret_cast<const unsigned short*>(pInput + 1);
        if (cCurrent == 'X' && ((usCode >= 0x1000 && usCode <= 0x1331) || (usCode >= 0x100 && usCode <= 0x308)))
        {
            short sLength = *reinterpret_cast<const short*>(pInput + 3) + 5;
            memcpy(pToken, pInput, sLength);
            pToken += sLength;
            pInput += sLength;
            break;
        }
        else if (cCurrent == 'G' || cCurrent == 'Z' || cCurrent == 'f' || cCurrent == 'l' || cCurrent == 'r' || cCurrent == 's')
        {
            for (int i = 0; i < 3; ++i)
                pToken[i] = pInput[i];
            pToken += 3;
            pInput += 3;
            if (cCurrent != 'r')
                break;
            bOperatorAllowed = false;
        }
        else if (cCurrent == 'n')
        {
            // Q14: this 5-byte copy is written out; the indexed loop used for the other copies gives other byte registers here.
            *pToken++ = *pInput++;
            *pToken++ = *pInput++;
            *pToken++ = *pInput++;
            *pToken++ = *pInput++;
            *pToken++ = *pInput++;
            break;
        }
        else if (cCurrent == 'z')
        {
            for (int i = 0; i < 9; ++i)
                pToken[i] = pInput[i];
            pToken += 9;
            pInput += 9;
            break;
        }
        else if (cCurrent == '"')
        {
            ++pInput;
            *pToken++ = '"';
            while (*pInput && *pInput != '"')
                *pToken++ = *pInput++;
            if (*pInput == '"')
                *pToken++ = *pInput++;
            break;
        }
        else if (cCurrent == ' ' || cCurrent == '\t')
        {
            break;
        }
        else
        {
            bool bPartial = false;
            bool bMatch = true;
            unsigned int uiOperator = 0;
            for (; uiOperator < EO_COUNT; ++uiOperator)
            {
                const char* pSpelling = scriptOperators[uiOperator].pSpelling;
                bMatch = true;
                for (unsigned int j = 0; *pSpelling; ++j)
                {
                    if (*pSpelling != pInput[j])
                    {
                        bMatch = false;
                        break;
                    }
                    ++pSpelling;
                    bPartial = true;
                }
                if (bMatch)
                    break;
            }
            aeOperator = (EXPRESSION_OPERATORS)uiOperator;
            if (bMatch)
            {
                if (bOperatorAllowed)
                {
                    for (const char* pSpelling = scriptOperators[aeOperator].pSpelling; *pSpelling; ++pSpelling)
                    {
                        *pToken++ = *pSpelling;
                        ++pInput;
                    }
                }
                else
                {
                    aeOperator = EO_OPERAND;
                }
                break;
            }
            if (bPartial)
                m_ExpressionError = EE_BAD_OPERATOR;
            *pToken++ = cCurrent;
            bOperatorAllowed = false;
            ++pInput;
        }
    }

    *pToken = '\0';
    *appInput = pInput;
    return (unsigned int)(pToken - apToken);
}
}   // namespace ns_CExpression_GetNextToken

// @f4 0x1404c5090  shared/tesforms/gameplay/expression.cpp:580
extern "C" char scriptOperators_0_pOperator_0[16][8];
extern "C" int (__cdecl* imp_strncmp)(const char*, const char*, size_t);

int CExpression_GetOperator(void* unused, const char* name)
{
    size_t length = strlen(name);
    for (int index = 0; index < 16; ++index) {
        if (imp_strncmp(scriptOperators_0_pOperator_0[index], name, length) == 0)
            return index;
    }
    return 16;
}

// @f4 0x1404c5cc0  shared/tesforms/gameplay/expression.cpp:73
namespace ns_TESScript_IsAnInteger {
// src: PC_PDB_2019 0x1404c5cc0
namespace TESScript
{
    bool IsAnInteger(char* apStr)
    {
        bool valid = false;
        if (apStr)
        {
            const char first = *apStr++;
            if ((first >= '0' && first <= '9') || first == '-')
            {
                char ch = *apStr;
                if (ch || first != '-')
                {
                    ++apStr;
                    valid = true;
                    while (valid && ch)
                    {
                        if (ch < '0' || ch > '9')
                            valid = false;
                        ch = *apStr++;
                    }
                }
            }
        }
        return valid;
    }
}
}   // namespace ns_TESScript_IsAnInteger

// @f4 0x1404c5d20  shared/tesforms/gameplay/expression.cpp:118
namespace ns_TESScript_IsAFloat {
namespace TESScript
{
// src: PC_PDB_2019 0x1404c5d20
bool IsAFloat(char* apStr)
{
    bool valid = false;
    if (apStr && ((*apStr >= '0' && *apStr <= '9') || *apStr == '-' || *apStr == '.') &&
        (apStr[1] || (*apStr != '-' && *apStr != '.'))) {
        valid = true;
        bool previousWasPoint = *apStr == '.';
        char current = apStr[1];
        apStr += 2;
        while (current && valid) {
            if ((current >= '0' && current <= '9') || (current == '.' && !previousWasPoint)) {
                previousWasPoint = current == '.';
                current = *apStr++;
            } else {
                valid = false;
            }
        }
    }
    return valid;
}
}
}   // namespace ns_TESScript_IsAFloat

// @f4 0x1404c5da0  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* Expression_lambda_32e4c7b1_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1404c5db0  bsmain/BSQueuedResourceCollection.h:216
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool Expression_lambda_32e4c7b1_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, item, key);
    }
    return false;
}

// @f4 0x1404c5e30  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Expression_lambda_1b4be2d0_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool Expression_lambda_1b4be2d0_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_Expression_lambda_1b4be2d0_operator_call

// @f4 0x1404c5ec0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Expression_lambda_28ce16ee_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool Expression_lambda_28ce16ee_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_Expression_lambda_28ce16ee_operator_call

// @f4 0x1404c5f10  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Expression_lambda_28ce16ee_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x1404c5f90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Expression_lambda_3e4351c0_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool Expression_lambda_3e4351c0_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_Expression_lambda_3e4351c0_operator_call

// @f4 0x1404c5fb0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool Expression_lambda_3e4351c0_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}

// @f4 0x1429d0bf0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Expression {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Expression();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Expression()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Expression);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Expression

// @f4 0x1429d0c00  bsresource/bsresourcestreamer.h:162
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Expression();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Expression()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Expression);
}

// @f4 0x1429d0c10  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_Expression[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_Expression()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_Expression, 0);
}

// @f4 0x142b6c100
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Expression()
{
}

// @f4 0x142b6c110
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Expression {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Expression()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Expression
