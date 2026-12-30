#include "MemoryManager.h"
#include <new>
#include <string.h>
namespace BGSMod {
namespace Filter {
enum OP {
  FloatLiteral,
  IntLiteral,
  StringLiteral,
  And = 64,
  Or,
  Not,
  Open,
  Close,
  Equal = 128,
  NotEqual,
  Less,
  LessEqual,
  Greater,
  GreaterEqual,
  Range,
  End = 255
};
enum ScanResult { Found, Empty, Invalid };
class Data {
public:
  unsigned uiLength;
  explicit Data(unsigned n) : uiLength(n) {}
};
template <class T, unsigned N> struct Stack {
  unsigned uiCount;
  T StackA[N];
  Stack() : uiCount(0) {}
  void Push(T op) {
    StackA[uiCount] = op;
    ++uiCount;
  }
  T Pop() { return StackA[--uiCount]; }
};
inline bool IsSpace(char c) { return c == ' ' || c == '\t'; }
inline ScanResult Scan(const char *source, char *dest, const char *&next) {
  ScanResult result = Empty;
  unsigned count = 0;
  if (source) {
    while (*source && IsSpace(*source))
      ++source;
    char c = *source++;
    while (c) {
      if (IsSpace(c))
        break;
      if ((c == '(' || c == ')') && count) {
        --source;
        break;
      }
      dest[count++] = c;
      result = Found;
      if (c == '(' || c == ')')
        break;
      c = *source++;
    }
  }
  dest[count] = 0;
  next = result == Found ? source : 0;
  return result;
}
inline OP LogicOp(const char *s) {
  if (!s[1])
    switch (*s) {
    case '!':
      return Not;
    case '&':
      return And;
    case '|':
      return Or;
    case '(':
      return Open;
    case ')':
      return Close;
    }
  return End;
}
inline OP CompareOp(const char *s) {
  switch (s[1]) {
  case 0:
    switch (s[0]) {
    case '<':
      return Less;
    case '=':
      return Equal;
    case '>':
      return Greater;
    }
    break;
  case '<':
    if (*s == '>')
      return Range;
    break;
  case '=':
    switch (*s) {
    case '<':
      return LessEqual;
    case '>':
      return GreaterEqual;
    }
    break;
  case '>':
    if (*s == '<')
      return NotEqual;
    break;
  }
  return End;
}
template <unsigned N> class Compiler {
  char pBuffer[N];
  unsigned uiLength;
  void Push(OP op) {
    if (uiLength < N) {
      *reinterpret_cast<short *>(pBuffer + uiLength) = static_cast<short>(op);
      uiLength += sizeof(short);
    }
  }
  bool Push(const char *);
  bool Push(OP, const char *);
  const char *ScanAndType(const char *, char *, OP &);
  void Flush(Stack<OP, 64> &logicStack) {
    while (logicStack.uiCount) {
      OP op = logicStack.Pop();
      if (op != Open && op != Close && op != End)
        Push(op);
      if (op != Not && op != Close)
        break;
    }
  }

public:
  const Data *Run(const char *apString);
};
// src: PC_PDB_2019 0x14004f6f0
template <> const Data *Compiler<2048>::Run(const char *apString) {
  Stack<OP, 64> logicStack;
  char opA[128], tmpA[128], operand0A[128], operand1A[128];
  ScanResult result;
  uiLength = 0;
  for (result = Scan(apString, operand0A, apString); result == Found;
       result = Scan(apString, operand0A, apString)) {
    OP logic = LogicOp(operand0A);
    if (logic != End) {
      logicStack.Push(logic);
      continue;
    }
    OP eoperand0Type;
    ScanAndType(operand0A, tmpA, eoperand0Type);
    if (eoperand0Type != StringLiteral)
      continue;
    result = Scan(apString, opA, apString);
    if (result != Found)
      continue;
    result = Scan(apString, operand1A, apString);
    if (result == Found) {
      OP op = CompareOp(opA);
      if (op == End)
        continue;
      Push(operand0A);
      OP scannedType;
      const char *next = ScanAndType(operand1A, tmpA, scannedType);
      OP eoperand1Type = scannedType;
      if (eoperand1Type == End)
        result = Invalid;
      else {
        Push(eoperand1Type, tmpA);
        if (op == Range) {
          if (next) {
            OP eoperand2Type;
            ScanAndType(apString, tmpA, eoperand2Type);
            if (eoperand1Type == eoperand2Type)
              Push(eoperand2Type, tmpA);
            else
              result = Invalid;
          } else
            result = Invalid;
        }
      }
      Push(op);
    }
    if (result != Invalid)
      Flush(logicStack);
  }
  if (result != Invalid)
    Flush(logicStack);
  if (uiLength) {
    unsigned length = uiLength;
    Data *data = new (MemoryManager::Instance().Allocate(
        sizeof(Data) + length, 0, false)) Data(length);
    memcpy_s(data + 1, data->uiLength, pBuffer, data->uiLength);
    return data;
  }
  return 0;
}
} // namespace Filter
} // namespace BGSMod
