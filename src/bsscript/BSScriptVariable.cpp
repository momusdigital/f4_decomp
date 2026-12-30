// Functions of bsscript/BSScriptVariable in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include "Setting.h"
#include <functional>
#include <string.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <atomic>
#include <stdlib.h>
#include "MemoryManager.h"
#include "shared/BlockTree.h"
#include "shared/FixedString.h"
#include "shared/TreeBlock.h"
#include "BSFixedString.h"
#include "shared/StringHandle.h"

// @f4 0x1426eee40  bsscript/BSScriptVariable.cpp:47
namespace ns_BSScript_Variable_SetToNone {
// src: PC_PDB_2019 0x1426eee40 (BSScript::Variable::SetToNone, BSScript/BSScriptVariable.cpp)

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T, RefCountPolicy>)
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}

    T* pObject;
};


namespace BSScript
{
    class Object;
    class Struct;
    class Array;

    // src: PC_PDB_2019
    class TypeInfo
    {
    public:
        enum RawType
        {
            kNone = 0,
            kObject = 1,
            kString = 2,
            kInt = 3,
            kFloat = 4,
            kBool = 5,
            kVar = 6,
            kStruct = 7,
            kNoneArray = 11,
            kVarArray = 17,
            kArraysEnd = 18
        };

        TypeInfo() : uiRawType(0) { eRawType = kNone; }

        RawType GetRawType() const;

        bool IsArray() const
        {
            unsigned int type = (unsigned int)uiRawType;
            if (type >= kNoneArray && type <= kVarArray)
                return true;
            return type >= kArraysEnd && (type & 1);
        }

        union
        {
            RawType eRawType;            // 00
            unsigned __int64 uiRawType;  // 00
        };
    };

    // src: PC_PDB_2019
    class Variable
    {
    public:
        Variable() : uiValue(0) {}
        ~Variable() { Cleanup(); }

        void FromObject(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& arObject);
        void FromStruct(const BSTSmartPointer<Struct, BSTSmartPointerIntrusiveRefCount>& arStruct);
        void FromString(const BSFixedString& arString);
        void FromVar(const Variable& arVar);
        void SetToNone() throw();

        void SetInt(int aiValue)
        {
            if (VarType.GetRawType() == TypeInfo::kInt)
                uiValue = aiValue;
        }

        void SetFloat(float afValue)
        {
            if (VarType.GetRawType() == TypeInfo::kFloat)
                uiValue = *(unsigned int*)&afValue;
        }

        void SetBool(bool abValue)
        {
            if (VarType.GetRawType() == TypeInfo::kBool)
                uiValue = abValue;
        }

        void ClearArray()
        {
            if (VarType.IsArray())
            {
                MemoryContextScope scope(0x12);
                Cleanup();
                new (&uiValue) BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount>();
            }
        }

        TypeInfo VarType;            // 00
        unsigned __int64 uiValue;    // 08

    private:
        void Cleanup() throw();
    };

    void Variable::SetToNone() throw()
    {
        if (VarType.IsArray())
        {
            ClearArray();
            return;
        }

        switch (VarType.GetRawType())
        {
        case TypeInfo::kObject:
            {
                BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> spObject;
                FromObject(spObject);
            }
            break;
        case TypeInfo::kStruct:
            {
                BSTSmartPointer<Struct, BSTSmartPointerIntrusiveRefCount> spStruct;
                FromStruct(spStruct);
            }
            break;
        case TypeInfo::kString:
            FromString(BSFixedString::QEmptyString());
            break;
        case TypeInfo::kInt:
            SetInt(0);
            break;
        case TypeInfo::kFloat:
            SetFloat(0.0f);
            break;
        case TypeInfo::kBool:
            SetBool(false);
            break;
        case TypeInfo::kVar:
            FromVar(Variable());
            break;
        }
    }
}
}   // namespace ns_BSScript_Variable_SetToNone

// @f4 0x1426ef000  bsscript/BSScriptVariable.cpp:92
namespace ns_BSScript_Variable_AsStringPointer {
class BSFixedString;
int32_t BSScript_TypeInfo_GetRawType(void* value);

// The payload at +8 when the value's type is 2, otherwise null.
void* BSScript_Variable_AsStringPointer(char* value)
{
    if (BSScript_TypeInfo_GetRawType(value) == 2) {
        return value + 8;
    }
    return 0;
}
}   // namespace ns_BSScript_Variable_AsStringPointer

// @f4 0x1426ef030  bsscript/BSScriptVariable.cpp:103
namespace ns_BSScript_Variable_AsStringReference {
extern char sInvalidStringValueC[];
int32_t BSScript_TypeInfo_GetRawType(void* value);

// The payload at +8 when the value has type 2 and a non-null payload, otherwise the shared empty value.
void* BSScript_Variable_AsStringReference(char* value)
{
    if (BSScript_TypeInfo_GetRawType(value) == 2 && *reinterpret_cast<void**>(value + 8)) {
        return value + 8;
    }
    return sInvalidStringValueC;
}
}   // namespace ns_BSScript_Variable_AsStringReference

// @f4 0x1426ef0f0  bsscript/BSScriptVariable.cpp:127
namespace ns_BSScript_Variable_AsObjectReference {
uint64_t BSScript_TypeInfo_GetRawType();

extern unsigned char pInvalidObjValueC[];

uint64_t BSScript_Variable_AsObjectReference(uint64_t self)
{
    const uint64_t callResult1 = BSScript_TypeInfo_GetRawType();
    if (static_cast<uint32_t>(callResult1) == 1) {
        return self + 0x8;
    }
    return reinterpret_cast<uintptr_t>(pInvalidObjValueC);
}
}   // namespace ns_BSScript_Variable_AsObjectReference

// @f4 0x1426ef120  bsscript/BSScriptVariable.cpp:138
namespace ns_BSScript_Variable_FromObject_BSScriptVariable {
extern __declspec(thread) uint32_t etMemContextS; // the calling thread's current memory context

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }

    uint32_t previous;
};

struct Object;

void BSScript_Object_IncRef(Object* object) throw(); // takes a reference

// A script variable.
struct Variable
{
    void BSScript_Variable_FromObject_BSScriptVariable(Object* const& object);

    uint32_t BSScript_TypeInfo_GetRawType() throw(); // the stored type's kind
    void     BSScript_Variable_Cleanup() throw(); // clears the value

    uint64_t          type;   // 0x00
    Object* object; // 0x08
};

// Stores the object when the variable holds an object type, taking a reference to it.
void Variable::BSScript_Variable_FromObject_BSScriptVariable(Object* const& apValue)
{
    if (BSScript_TypeInfo_GetRawType() == 1)
    {
        MemoryContextScope scope(0x12);
        BSScript_Variable_Cleanup();
        Object** slot = &object;
        if (slot)
        {
            *slot = apValue;
            if (apValue)
            {
                BSScript_Object_IncRef(apValue);
            }
        }
    }
}
}   // namespace ns_BSScript_Variable_FromObject_BSScriptVariable

// @f4 0x1426ef250  bsscript/BSScriptVariable.cpp:163
namespace ns_BSScript_Variable_AsStructReference {
uint64_t BSScript_TypeInfo_GetRawType();

extern unsigned char pInvalidStructValueC[];

uint64_t BSScript_Variable_AsStructReference(uint64_t self)
{
    const uint64_t callResult1 = BSScript_TypeInfo_GetRawType();
    if (static_cast<uint32_t>(callResult1) == 7) {
        return self + 0x8;
    }
    return reinterpret_cast<uintptr_t>(pInvalidStructValueC);
}
}   // namespace ns_BSScript_Variable_AsStructReference

// @f4 0x1426ef280  bsscript/BSScriptVariable.cpp:174
namespace ns_BSScript_Variable_FromStruct {
// src: PC_PDB_2019 0x1426ef280
// BSScript::Variable::FromStruct

struct TypeInfo {
    unsigned char reserved[8];
};

struct Struct {
    volatile long refCount;
};

struct StructPtr {
    Struct* pPtr;
};

struct Variable {
    TypeInfo VarType;
    uint64_t uiValue;
    void FromStruct(const StructPtr* apValue);
};

extern __declspec(thread) int etMemContextS[1];

extern "C" int BSScript_TypeInfo_GetRawType(const TypeInfo* self);
extern "C" void BSScript_Variable_Cleanup(Variable* self);

struct GuardHolder { int saved; };

void Variable::FromStruct(const StructPtr* apValue)
{
    if (BSScript_TypeInfo_GetRawType(&VarType) == 7) {
        GuardHolder holder;
        holder.saved = etMemContextS[0];
        etMemContextS[0] = 0x12;
        BSScript_Variable_Cleanup(this);
        if (&uiValue) {
            uiValue = reinterpret_cast<uint64_t>(apValue->pPtr);
            Struct* value = apValue->pPtr;
            if (value)
                _InterlockedIncrement(&value->refCount);
        }
        etMemContextS[0] = holder.saved;
    }
}
}   // namespace ns_BSScript_Variable_FromStruct

// @f4 0x1426ef310  bsscript/BSScriptVariable.cpp:187
namespace ns_BSScript_Variable_AsVar {
int BSScript_TypeInfo_GetRawType(void* arg, void* result);
void BSScript_Variable_Assign(void* result, const char* text);

extern const char InvalidVarValueC[];

struct SourceInfo {
    uint64_t reserved;
    const char* label;
};

struct ResultInfo {
    union {
        uint64_t whole;
        uint32_t part;
    };
    uint64_t second;
};

ResultInfo* BSScript_Variable_AsVar(SourceInfo* source, ResultInfo* result) {
    int code = BSScript_TypeInfo_GetRawType(source, result);
    const char* text;
    if (code == 6 && source->label != nullptr)
        text = source->label;
    else
        text = InvalidVarValueC;
    result->whole = 0;
    result->part = 0;
    result->second = 0;
    BSScript_Variable_Assign(result, text);
    return result;
}
}   // namespace ns_BSScript_Variable_AsVar

// @f4 0x1426ef470  bsscript/BSScriptVariable.cpp:217
namespace ns_BSScript_Variable_AsArrayReference {
extern unsigned char pInvalidArrayValueC[];

uint64_t BSScript_Variable_AsArrayReference(uint64_t self)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self);
    if (!(static_cast<uint32_t>(static_cast<uint64_t>(value1) - 0xb) <= 6)) {
        if (!(value1 < 0x12)) {
            if (!((static_cast<uint8_t>(value1) & 1) != 0)) {
                return reinterpret_cast<uintptr_t>(pInvalidArrayValueC);
            }
            return self + 0x8;
        }
        return reinterpret_cast<uintptr_t>(pInvalidArrayValueC);
    }
    return self + 0x8;
}
}   // namespace ns_BSScript_Variable_AsArrayReference

// @f4 0x1426ef4a0  bsscript/BSScriptVariable.cpp:228
namespace ns_BSScript_Variable_FromArray {
// Sets the thread's memory context for as long as it lives.
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPreviousContext(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount: the count is the object's first word)
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObject) { _InterlockedIncrement(reinterpret_cast<long*>(apObject)); }
};

// src: PC_PDB_2019 (BSTSmartPointer)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& arRhs) : pPtr(arRhs.pPtr)
    {
        if (arRhs.pPtr)
            RefManager::Acquire(arRhs.pPtr);
    }

    T* pPtr;
};

namespace BSScript
{
    class Array;

    // src: PC_PDB_2019 (BSScript::TypeInfo: one word, a raw type below kTypeCount or a complex type pointer whose low
    // bit marks an array of it)
    class TypeInfo
    {
    public:
        enum RawType : unsigned int
        {
            kNone = 0,
            kObject = 1,
            kString = 2,
            kInt = 3,
            kFloat = 4,
            kBool = 5,
            kVar = 6,
            kStruct = 7,
            kArrayObject = 11,
            kArrayString = 12,
            kArrayInt = 13,
            kArrayFloat = 14,
            kArrayBool = 15,
            kArrayVar = 16,
            kArrayStruct = 17,
            kTypeCount = 18,
        };

        bool IsArray() const
        {
            return (eRawType >= kArrayObject && eRawType <= kArrayStruct) || (eRawType >= kTypeCount && (uiData & 1) != 0);
        }

        union
        {
            RawType eRawType;
            uintptr_t uiData;
        };
    };

    // src: PC_PDB_2019 (BSScript::Variable: its type, then its value at 0x08)
    class Variable
    {
    public:
        void FromArray(const BSTSmartPointer<Array>& apValue);

    private:
        void Cleanup() throw();

        TypeInfo kVarType;    // 0x00
        void* pValue;         // 0x08
    };
}

// Makes an array variable hold the given array (other variables are left alone).
// src: PC_PDB_2019 0x1426ef4a0
void BSScript::Variable::FromArray(const BSTSmartPointer<Array>& apValue)
{
    if (kVarType.IsArray())
    {
        ScopedMemoryContext kContext(0x12);
        Cleanup();
        new (&pValue) BSTSmartPointer<Array>(apValue);
    }
}
}   // namespace ns_BSScript_Variable_FromArray

// @f4 0x1426f0740  bsscript/BSScriptVariable.cpp:684
namespace ns_BSScript_Variable_DumpToLogIfObjIs {
namespace BSScript {
class Object;
class Struct;
class Array;

struct TypeInfo {
    union {
        uint64_t raw;
        uint32_t kind;
    };

    TypeInfo(uint32_t rawType) : raw(0) { kind = rawType; }

    bool IsArray() const
    {
        uint32_t type = kind;
        return type - 11 <= 6 || (type >= 18 && (type & 1));
    }
};

class Variable;
}

extern BSScript::Object* pInvalidObjValueC;
extern BSScript::Struct* pInvalidStructValueC;
extern BSScript::Array* pInvalidArrayValueC;
extern BSScript::Variable InvalidVarValueC;

namespace BSScript {
class Variable {
public:
    TypeInfo type;
    union {
        Object* object;
        Struct* structure;
        Array* array;
        Variable* variable;
        uint64_t raw;
    } value;

    Variable() : type(0) { value.raw = 0; }

    uint32_t BSScript_TypeInfo_GetRawType() const;
    Variable& BSScript_Variable_Assign(const Variable& other);
    void BSScript_Variable_Cleanup();

    Object* const& GetObject() const { return BSScript_TypeInfo_GetRawType() == 1 ? value.object : pInvalidObjValueC; }
    Struct* const& GetStruct() const { return BSScript_TypeInfo_GetRawType() == 7 ? value.structure : pInvalidStructValueC; }
    Array* const& GetArray() const { return type.IsArray() ? value.array : pInvalidArrayValueC; }
    const Variable& GetVariable() const
    {
        return BSScript_TypeInfo_GetRawType() == 6 && value.variable ? *value.variable : InvalidVarValueC;
    }
};
}

struct ObjectCollection;
struct CollectContext;

typedef std::function<bool(const BSScript::Object&)> ObjectFilter;

void BSScript_ErrorLogger_PostError_std_function_void_cdecl_BSFixedString(ObjectCollection* collection, CollectContext* context, uint32_t flags);
void BSScript_Struct_DumpToLogIfObjIs(BSScript::Struct* structure, ObjectCollection* collection, const ObjectFilter& filter, CollectContext* context);
void BSScript_Array_DumpToLogIfObjIs(BSScript::Array* array, ObjectCollection* collection, const ObjectFilter& filter, CollectContext* context);

void BSScript_Variable_DumpToLogIfObjIs(const BSScript::Variable* variable, ObjectCollection* arLogger, const ObjectFilter& aPredicate, CollectContext* aNameGenerator)
{
    uint32_t type = variable->BSScript_TypeInfo_GetRawType();
    if (type == 1) {
        BSScript::Object* const& object = variable->GetObject();
        if (object && aPredicate(*object))
            BSScript_ErrorLogger_PostError_std_function_void_cdecl_BSFixedString(arLogger, aNameGenerator, 0);
    } else if (type == 7) {
        BSScript::Struct* const& structure = variable->GetStruct();
        if (structure)
            BSScript_Struct_DumpToLogIfObjIs(structure, arLogger, aPredicate, aNameGenerator);
    } else if (type == 6) {
        const BSScript::Variable& inner = variable->GetVariable();
        BSScript::Variable copy;
        copy.BSScript_Variable_Assign(inner);
        BSScript_Variable_DumpToLogIfObjIs(&copy, arLogger, aPredicate, aNameGenerator);
        copy.BSScript_Variable_Cleanup();
    } else if (variable->type.IsArray()) {
        BSScript::Array* const& array = variable->GetArray();
        if (array)
            BSScript_Array_DumpToLogIfObjIs(array, arLogger, aPredicate, aNameGenerator);
    }
}
}   // namespace ns_BSScript_Variable_DumpToLogIfObjIs

// @f4 0x1426f08c0  bsscript/BSScriptVariable.cpp:723
namespace ns_BSScript_Variable_ClearRefVariables {
// The type code the first check runs against.  src: reasoned name
struct Variable {
    uint32_t VarType_uData_eRawType;   // 0x00
    uint32_t pad004;
    void* uiValue;   // 0x08
    void ClearRefVariables();
};

// Resolves the descriptor's kind.  src: reasoned name
extern "C" int32_t BSScript_TypeInfo_GetRawType(Variable* self);
// Fills the temporary descriptor from the selected source.  src: reasoned name
extern "C" void BSScript_Variable_Assign(Variable* local, void* selected);
// Releases a descriptor.  src: reasoned name
extern "C" void BSScript_Variable_Cleanup(Variable* self);

// The fallback source block.  src: reasoned name
extern "C" char InvalidVarValueC[];

// A temporary descriptor: the kind (overlaid on a qword) and the pointer.  src: reasoned name
union TempValue {
    uint64_t qword;
    uint32_t type;
};

struct TempDescriptor {
    TempValue value;    // 0x00
    void* pointer;      // 0x08
};

// Processes the descriptor's kind and, for the six-kind case, resolves the source block
// through a temporary descriptor.  src: reasoned name
void Variable::ClearRefVariables()
{
    int32_t kind = BSScript_TypeInfo_GetRawType(this);
    uint32_t VarType_uData_eRawType = this->VarType_uData_eRawType;

    if ((uint32_t)(VarType_uData_eRawType - 0xb) <= 6)
        goto cleanup;
    if (VarType_uData_eRawType >= 0x12 && (VarType_uData_eRawType & 1) != 0)
        goto cleanup;

    if (kind == 1 || kind == 7)
        goto cleanup;
    if (kind != 6)
        return;

    {
        void* selected;
        if (BSScript_TypeInfo_GetRawType(this) == 6 && uiValue != NULL)
            selected = uiValue;
        else
            selected = InvalidVarValueC;

        TempDescriptor local;
        local.value.qword = 0;
        local.value.type = 0;
        local.pointer = NULL;

        BSScript_Variable_Assign((Variable*)&local, selected);
        ((Variable*)&local)->ClearRefVariables();
        BSScript_Variable_Cleanup((Variable*)&local);
    }
    return;

cleanup:
    BSScript_Variable_Cleanup(this);
}
}   // namespace ns_BSScript_Variable_ClearRefVariables

// @f4 0x1426f0cc0  bsscript/BSScriptVariable.cpp:787
namespace ns_BSScript_Variable_CountRefsToRef {
struct IComplexType {
  virtual ~IComplexType();
  virtual unsigned rawType() const = 0;
};
struct TypeInfo {
  union {
    unsigned code;
    uintptr_t bits;
  };
  bool isArray() const {
    return (code >= 11 && code <= 17) || (code >= 18 && (bits & 1));
  }
  unsigned rawType() const {
    if (code < 18)
      return code;
    const IComplexType *type = reinterpret_cast<const IComplexType *>(
        isArray() ? bits & ~uintptr_t(1) : bits);
    unsigned array = isArray();
    unsigned raw = type->rawType();
    return raw + (array ? 10 : 0);
  }
};
struct VisitedSet {
  struct Node {
    uintptr_t keys[6];
    Node *children[7];
    unsigned count;
  };
  char allocatorState[16];
  Node *root;
  Node *lookup(const uintptr_t &key) const {
    Node *node = root;
    while (node) {
      const unsigned size = node->count;
      unsigned low = 0, high = size;
      if (low < high) {
        do {
          const unsigned mid = (high + low) / 2;
          if (key <= node->keys[mid])
            high = mid;
          else
            low = mid + 1;
        } while (low < high);
        if (high < size && node->keys[high] == key)
          break;
      }
      node = node->children[high];
    }
    return node;
  }
  void BSTBTreePolicy_SetAtImpl_uint64_BSTScrapSet(const uintptr_t &, const uintptr_t &);
};
struct ScriptObject {
  unsigned BSScript_Object_CountRefsToRef(const void *, VisitedSet &, unsigned) const;
};
struct ScriptStruct {
  unsigned BSScript_Struct_CountRefsToRef(const void *, VisitedSet &, unsigned) const;
};
struct ScriptArray {
  unsigned BSScript_Array_CountRefsToRef(const void *, VisitedSet &, unsigned) const;
};
extern ScriptObject *pInvalidObjValueC;
extern ScriptStruct *pInvalidStructValueC;
extern ScriptArray *pInvalidArrayValueC;
struct Variable {
  TypeInfo type;
  union {
    const void *data;
    ScriptObject *object;
    ScriptStruct *record;
    ScriptArray *array;
  };
  unsigned BSScript_TypeInfo_GetRawType() const;
  bool isNone() const {
    unsigned raw = BSScript_TypeInfo_GetRawType();
    return !raw ||
           ((type.isArray() || raw == 1 || raw == 6 || raw == 7) && !data);
  }
    unsigned CountRefsToRef(const void *target, VisitedSet &visited, unsigned depth) const;
};
// src: Script variable reference traversal through objects, structures and
// arrays.
unsigned Variable::CountRefsToRef(const void *auiRef,
                       VisitedSet &arCountedRefs, unsigned auiRecursionLeft) const {
  const Variable &value = *this;
  unsigned count = 0;
  if (!value.isNone()) {
    unsigned raw = value.type.rawType();
    if (!value.type.isArray()) {
      if (raw == 1) {
        ScriptObject *const &entry =
            value.BSScript_TypeInfo_GetRawType() == 1 ? value.object : pInvalidObjValueC;
        uintptr_t key = reinterpret_cast<uintptr_t>(entry);
        if (entry == auiRef)
          count = 1;
        if (!arCountedRefs.lookup(key)) {
          arCountedRefs.BSTBTreePolicy_SetAtImpl_uint64_BSTScrapSet(key, key);
          count += entry->BSScript_Object_CountRefsToRef(auiRef, arCountedRefs, auiRecursionLeft);
        }
      } else if (raw == 7) {
        ScriptStruct *const &entry =
            value.BSScript_TypeInfo_GetRawType() == 7 ? value.record : pInvalidStructValueC;
        uintptr_t key = reinterpret_cast<uintptr_t>(entry);
        if (entry == auiRef)
          count = 1;
        if (!arCountedRefs.lookup(key)) {
          arCountedRefs.BSTBTreePolicy_SetAtImpl_uint64_BSTScrapSet(key, key);
          count += entry->BSScript_Struct_CountRefsToRef(auiRef, arCountedRefs, auiRecursionLeft);
        }
      }
    } else {
      ScriptArray *const &entry =
          value.type.isArray() ? value.array : pInvalidArrayValueC;
      uintptr_t key = reinterpret_cast<uintptr_t>(entry);
      if (entry == auiRef)
        count = 1;
      if (!arCountedRefs.lookup(key)) {
        arCountedRefs.BSTBTreePolicy_SetAtImpl_uint64_BSTScrapSet(key, key);
        count += entry->BSScript_Array_CountRefsToRef(auiRef, arCountedRefs, auiRecursionLeft);
      }
    }
  }
  return count;
}
}   // namespace ns_BSScript_Variable_CountRefsToRef

// @f4 0x1426f1290  bsscript/BSScriptVariable.cpp:407
namespace ns_BSScriptVariable_lambda_e0c11438_operator_call {
struct NamedHandle {
    void* name;
};

struct FixedNameString;

extern const char str_Variable_object_type_s_is_unknown_data_w[];
const char* BSFixedString_QString(void* name);
int BSsprintf_char_uint64(char* buffer, size_t bufferSize, const char* format, ...);
void BSFixedString_operator_shl(FixedNameString* out, const char* text);

// Formats the handle's name into a fixed string
// src: reasoned name
void BSScriptVariable_lambda_e0c11438_operator_call(NamedHandle* handle, FixedNameString* arsError)
{
    char serrorText[0x400];
    BSsprintf_char_uint64(serrorText, sizeof(serrorText), str_Variable_object_type_s_is_unknown_data_w, BSFixedString_QString(handle->name));
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptVariable_lambda_e0c11438_operator_call

// @f4 0x1426f12f0  bsscript/BSScriptVariable.cpp:428
namespace ns_BSScriptVariable_lambda_4db643e3_operator_call {
extern "C" int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);
extern "C" void* BSFixedString_QString(void* self);
extern "C" void* BSFixedString_operator_shl(void* self, const char* str);
extern "C" const char str_Variable_struct_type_s_is_unknown_data_w[];

struct BSScriptVariable_lambda_4db643e3_operator_call_Struct
{
    void* unk00;
};

extern "C" void* BSScriptVariable_lambda_4db643e3_operator_call(BSScriptVariable_lambda_4db643e3_operator_call_Struct* self, void* arsError)
{
    char serrorText[0x400];
    void* name = BSFixedString_QString(self->unk00);
    BSsprintf_char_uint64(serrorText, 0x400, str_Variable_struct_type_s_is_unknown_data_w, name);
    return BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptVariable_lambda_4db643e3_operator_call

// @f4 0x1426f1350  bsscript/BSScriptVariable.cpp:458
namespace ns_BSScriptVariable_lambda_312354d4_operator_call {
extern char str_Array_handle_0x_016I64X_is_missing_from[];
int __stdcall FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
void BSFixedString_operator_shl(void*, const char*);

void BSScriptVariable_lambda_312354d4_operator_call(void* apArg1, void* arsError)
{
    void* v1 = *(void**)apArg1;
    void* v2 = *(void**)v1;
    char serrorText[1024];
    FormatTextBuffer(serrorText, sizeof(serrorText), str_Array_handle_0x_016I64X_is_missing_from, v2);
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptVariable_lambda_312354d4_operator_call

// @f4 0x1426f13b0  bsscript/BSScriptVariable.cpp:499
namespace ns_BSScriptVariable_lambda_37f85511_operator_call {
extern char str_Object_handle_0x_016I64X_is_missing_from[];
int __stdcall FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
void BSFixedString_operator_shl(void*, const char*);

void BSScriptVariable_lambda_37f85511_operator_call(void* apArg1, void* arsError)
{
    void* v1 = *(void**)apArg1;
    void* v2 = *(void**)v1;
    char serrorText[1024];
    FormatTextBuffer(serrorText, sizeof(serrorText), str_Object_handle_0x_016I64X_is_missing_from, v2);
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptVariable_lambda_37f85511_operator_call

// @f4 0x1426f1410  bsscript/BSScriptVariable.cpp:529
namespace ns_BSScriptVariable_lambda_659ba9f0_operator_call {
extern char str_Struct_handle_0x_016I64X_is_missing_from[];
int __stdcall FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
void BSFixedString_operator_shl(void*, const char*);

void BSScriptVariable_lambda_659ba9f0_operator_call(void* apArg1, void* arsError)
{
    void* v1 = *(void**)apArg1;
    void* v2 = *(void**)v1;
    char serrorText[1024];
    FormatTextBuffer(serrorText, sizeof(serrorText), str_Struct_handle_0x_016I64X_is_missing_from, v2);
    BSFixedString_operator_shl(arsError, serrorText);
}
}   // namespace ns_BSScriptVariable_lambda_659ba9f0_operator_call

// @f4 0x1426f1450  bscore/bstbtree.h:359
namespace ns_BSTBTreePolicy_ClearEachImpl_uint64_BSTScrapSet {
extern void BSTBTreePolicy_ClearNode_uint64_BSTScrapSet(void* self, void* a2, void* arg, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearEachImpl_uint64_BSTScrapSet(void* self, void* arFunctor, bool abFreeMemory)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    BSTBTreePolicy_ClearNode_uint64_BSTScrapSet(self, base + 0x10, arFunctor, abFreeMemory);
    if (abFreeMemory) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearEachImpl_uint64_BSTScrapSet

// @f4 0x1426f14b0  bscore/bstbtree.h:1145
namespace ns_BSTBTreePolicy_ClearNode_uint64_BSTScrapSet {
struct TreeNode;

struct TreeOwner {
    char field_00[0xc];
    int total;
    char field_10[8];
    TreeNode* free_list;
};

struct TreeNode {
    char field_00[0x30];
    TreeNode* children[7];
    unsigned int count;
};

extern void BSTObjectArenaScrapAlloc_Deallocate(TreeOwner* owner, TreeNode* node);

// Recursively releases a node and its children, either freeing or recycling it.
void BSTBTreePolicy_ClearNode_uint64_BSTScrapSet(TreeOwner* owner, TreeNode** appNode, void* arFunctor, bool abFreeMemory)
{
    TreeNode* node = *appNode;
    if (node != 0) {
        unsigned int count = node->count;
        if (count != 0) {
            TreeNode** child = node->children;
            do {
                BSTBTreePolicy_ClearNode_uint64_BSTScrapSet(owner, child, arFunctor, abFreeMemory);
                ++child;
                --count;
            } while (count != 0);
            BSTBTreePolicy_ClearNode_uint64_BSTScrapSet(owner, child, arFunctor, abFreeMemory);
        }
        if (abFreeMemory) {
            BSTObjectArenaScrapAlloc_Deallocate(owner, node);
            owner->total -= 6;
        } else {
            node->children[0] = owner->free_list;
            node->count = 0;
            owner->free_list = node;
        }
    }
    *appNode = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearNode_uint64_BSTScrapSet

// @f4 0x1426f1590  bscore/bstbtree.h:531
struct BSTObjectArenaScrapAlloc;
template <class Key> struct BSTScrapSet {
  struct Entry {
    Key key;
    Entry() {}
    Entry(const Entry &other) : key(other.key) {}
  };
};
template <class Key, class Value, class Entry, class Allocator,
          unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<unsigned __int64, unsigned __int64,
                       BSTScrapSet<unsigned __int64>::Entry,
                       BSTObjectArenaScrapAlloc, 128, false>
    UInt64ScrapTree;

template <>
class BSTBTreePolicy<unsigned __int64, unsigned __int64,
                     BSTScrapSet<unsigned __int64>::Entry,
                     BSTObjectArenaScrapAlloc, 128, false> {
  typedef unsigned __int64 Key;
  typedef BSTScrapSet<Key>::Entry Entry;
  enum { Half = 3, Capacity = 2 * Half };
  struct Node {
    Entry keys[Capacity];
    Node *children[Capacity + 1];
    unsigned size;
    void BSTBTreePolicy_ShiftRight_uint64_BSTScrapSet(unsigned, unsigned);
    void BSTBTreePolicy_MoveToNode_uint64_BSTScrapSet(unsigned, Node *, unsigned, unsigned);
  };
  struct EntryAccum {
    Entry entry;
    Node *right;
    void AdoptNodeEntry(Node *, unsigned);
  };
  struct NoOpFunctor {};
  template <class Functor> struct PreviousValueInvokedDetect {
    Functor *visitor;
    unsigned countAdded;
  };
  Node *NewNode();
  template <class Visitor>
  bool InsertEntry(Node *, unsigned &, EntryAccum &, const Key &, const Key &,
                   Visitor &, bool);
};

// src: PDB, BSTBTreePolicy::InsertEntry for the unsigned __int64 scrap set.
template <>
bool UInt64ScrapTree::InsertEntry(
    Node *node, unsigned &split, EntryAccum &result, const Key &key,
    const Key &value, PreviousValueInvokedDetect<NoOpFunctor> &existing,
    bool unique) {
  const unsigned size = node->size;
  unsigned lo = 0, hi = size;
  while (lo < hi) {
    const unsigned mid = (lo + hi) >> 1;
    if (key <= node->keys[mid].key)
      hi = mid;
    else
      lo = mid + 1;
  }
  if (hi < size && node->keys[hi].key == key) {
    if (!unique) {
      existing.countAdded = 0;
      return true;
    }
    existing.countAdded = 0;
    return false;
  }
  EntryAccum incoming;
  incoming.right = 0;
  Node *child = node->children[hi];
  if (child) {
    bool ok = InsertEntry(child, split, incoming, key, value, existing, unique);
    if (!split)
      return ok;
  } else {
    incoming.entry.key = key;
    split = 1;
  }
  if (size < Capacity) {
    node->BSTBTreePolicy_ShiftRight_uint64_BSTScrapSet(hi, size);
    new (node->keys + hi) Entry(incoming.entry);
    node->children[hi + 1] = incoming.right;
    node->size = size + 1;
    split = 0;
    return true;
  }
  Node *right = NewNode();
  if (hi < Half) {
    result.AdoptNodeEntry(node, Half - 1);
    const unsigned moveCount = Half - 1 - hi;
    if (moveCount) {
      size_t bytes = moveCount * sizeof(Entry);
      memmove_s(node->keys + hi + 1, bytes, node->keys + hi, bytes);
      bytes = moveCount * sizeof(Node *);
      memmove_s(node->children + 2 + hi, bytes, node->children + 1 + hi, bytes);
    }
    new (node->keys + hi) Entry(incoming.entry);
    node->children[hi + 1] = incoming.right;
    memcpy_s(right->keys, Half * sizeof(Entry), node->keys + Half,
             Half * sizeof(Entry));
    memcpy_s(right->children + 1, Half * sizeof(Node *),
             node->children + Half + 1, Half * sizeof(Node *));
  } else {
    unsigned dest = 0;
    const unsigned shift = hi - Half;
    if (shift) {
      result.AdoptNodeEntry(node, Half);
      const unsigned prefix = shift - 1;
      right->BSTBTreePolicy_MoveToNode_uint64_BSTScrapSet(0, node, Half + 1, prefix);
      new (right->keys + prefix) Entry(incoming.entry);
      right->children[prefix + 1] = incoming.right;
      dest = shift;
    } else {
      result.entry.key = incoming.entry.key;
      result.right = incoming.right;
    }
    if (dest < Half)
      right->BSTBTreePolicy_MoveToNode_uint64_BSTScrapSet(dest, node, Half + dest, Half - dest);
  }
  node->size = Half;
  right->size = Half;
  right->children[0] = result.right;
  result.right = right;
  return true;
}

// @f4 0x1426f1870  bscore/bstbtree.h:461
namespace ns_BSTBTreePolicy_InsertEntry_uint64_BSTScrapSet {
// Stand-ins (Q5 flagged until include/ has these).
struct Node {
    void* f00;            // +0x00
    char pad08[0x28];     // +0x08 .. +0x2f (Q4 debt)
    Node* f30;    // +0x30
    void* f38;            // +0x38
    char pad40[0x28];     // +0x40 .. +0x67 (Q4 debt)
    int f68;              // +0x68
};

struct Cls {
    char pad00[0x08];     // Q4 debt
    int f8;               // +0x08
    int fc;               // +0x0c
    char pad10[0x08];     // Q4 debt
    Node* f18;   // +0x18
};

struct LocalA {
    void* f0;
    void* f8;
};

struct LocalS {
    uint64_t f0;
    int f8;
};

extern bool BSTBTreePolicy_InsertEntry_uint64_PreviousValueInvokedDetect(Cls*, Node*, int*, LocalA*, void*, void*, LocalS*, bool);
extern void* BSTObjectArenaScrapAlloc_Allocate(Cls*, int);

bool BSTBTreePolicy_InsertEntry_uint64_BSTScrapSet(Cls* self, Node** arpNode, void* arKey, void* arValue, uint64_t arPreviousValue, bool abRequireUnique)
{
    Node* cur = *arpNode;
    LocalA accum;
    accum.f8 = 0;
    int status = 0;
    LocalS pvhid;
    pvhid.f0 = arPreviousValue;
    pvhid.f8 = 1;
    bool ok = BSTBTreePolicy_InsertEntry_uint64_PreviousValueInvokedDetect(self, cur, &status, &accum, arKey, arValue, &pvhid, abRequireUnique);
    if (status != 0) {
        Node* n = self->f18;
        if (n != 0) {
            self->f18 = n->f30;
        } else {
            n = (Node*)BSTObjectArenaScrapAlloc_Allocate(self, 0x80);
            self->fc += 6;
        }
        n->f68 = 1;
        n->f30 = cur;
        n->f00 = accum.f0;
        n->f38 = accum.f8;
        *arpNode = n;
    }
    self->f8 += pvhid.f8;
    return ok;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_uint64_BSTScrapSet

// @f4 0x1426f1950  bscore/bstbtree.h:507
namespace ns_BSTBTreePolicy_InsertEntryAtRoot_uint64_BSTScrapSet {
struct Node {
    char field_00[0x30];
    Node* next;
    char field_38[0x30];
    uint32_t field_68;
};

struct Pool {
    char field_00[0xc];
    uint32_t count;
    Node* root;
    Node* freeList;
};

Node* BSTObjectArenaScrapAlloc_Allocate(Pool* pool, uint32_t size);
bool BSTBTreePolicy_InsertEntry_uint64_BSTScrapSet(Pool* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool BSTBTreePolicy_InsertEntryAtRoot_uint64_BSTScrapSet(Pool* pool, void* arKey, void* arValue, void* arPreviousValue, bool abRequireUnique)
{
    if (!pool->root) {
        Node* node = pool->freeList;
        if (node) {
            pool->freeList = node->next;
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
            pool->count += 6;
        }
        node->field_68 = 0;
        pool->root = node;
        node->next = 0;
    }
    return BSTBTreePolicy_InsertEntry_uint64_BSTScrapSet(pool, &pool->root, arKey, arValue, arPreviousValue, abRequireUnique);
}
}   // namespace ns_BSTBTreePolicy_InsertEntryAtRoot_uint64_BSTScrapSet

// @f4 0x1426f19f0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_std_function_void_cdecl_BSFixedString {
extern char BSScript_Internal_CachedErrorMessageImpl_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_std_function_void_cdecl_BSFixedString(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_std_function_void_cdecl_BSFixedString

// @f4 0x1426f1a70  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_312354d4 {
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Slot16();
    virtual void Slot17();
    virtual void CreateStruct();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void BindNativeMethod();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Slot25();
    virtual void Slot26();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void GetSavePatcherInterface();
    virtual void RegisterForLogEvent();
    virtual void UnregisterForLogEvent();
    virtual void RegisterForStatsEvent();
    virtual void UnregisterForStatsEvent();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
public:
    void PostErrorToLogger(char* text, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_312354d4_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_312354d4_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_312354d4

// @f4 0x1426f1af0  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_37f85511 {
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Slot16();
    virtual void Slot17();
    virtual void CreateStruct();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void BindNativeMethod();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Slot25();
    virtual void Slot26();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void GetSavePatcherInterface();
    virtual void RegisterForLogEvent();
    virtual void UnregisterForLogEvent();
    virtual void RegisterForStatsEvent();
    virtual void UnregisterForStatsEvent();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
public:
    void PostErrorToLogger(char* text, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_37f85511_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_37f85511_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_37f85511

// @f4 0x1426f1b70  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_4db643e3 {
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Slot16();
    virtual void Slot17();
    virtual void CreateStruct();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void BindNativeMethod();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Slot25();
    virtual void Slot26();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void GetSavePatcherInterface();
    virtual void RegisterForLogEvent();
    virtual void UnregisterForLogEvent();
    virtual void RegisterForStatsEvent();
    virtual void UnregisterForStatsEvent();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
public:
    void PostErrorToLogger(char* text, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_4db643e3_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_4db643e3_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_4db643e3

// @f4 0x1426f1bf0  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_659ba9f0 {
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Slot16();
    virtual void Slot17();
    virtual void CreateStruct();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void BindNativeMethod();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Slot25();
    virtual void Slot26();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void GetSavePatcherInterface();
    virtual void RegisterForLogEvent();
    virtual void UnregisterForLogEvent();
    virtual void RegisterForStatsEvent();
    virtual void UnregisterForStatsEvent();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
public:
    void PostErrorToLogger(char* text, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_659ba9f0_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_659ba9f0_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_659ba9f0

// @f4 0x1426f1c70  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_e0c11438 {
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Slot16();
    virtual void Slot17();
    virtual void CreateStruct();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void BindNativeMethod();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Slot25();
    virtual void Slot26();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void GetSavePatcherInterface();
    virtual void RegisterForLogEvent();
    virtual void UnregisterForLogEvent();
    virtual void RegisterForStatsEvent();
    virtual void UnregisterForStatsEvent();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
public:
    void PostErrorToLogger(char* text, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_e0c11438_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_e0c11438_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_e0c11438

// @f4 0x1426f1cf0  bscore/bstbtree.h:966
// addr: 0x140063c60
// src: reasoned from disassembly
class TESObjectREFR;

struct NoOpSearchFunctor
{
};

// Node of the b-tree: up to 6 keys and 7 child pointers, the key count at the end.
struct BTreeSearchNode
{
    TESObjectREFR * m_keys[6];
    BTreeSearchNode * m_children[7];
    unsigned int m_uiCount;
};

// Descends the tree from apNode following the key arKey refers to, binary
// searching each level; true if a key compares equal, false at a null child.
bool BSTBTreePolicy_Search_uint64(BTreeSearchNode const * apNode, TESObjectREFR * const & arKey, NoOpSearchFunctor & arFunctor)
{
    BTreeSearchNode const * pNode = apNode;
    bool bResult = false;
    for (;;)
    {
        unsigned int uiCount = pNode->m_uiCount;
        unsigned int uiLow = 0;
        unsigned int uiHigh = uiCount;
        if (uiCount)
        {
            TESObjectREFR * pKey = arKey;
            while (uiLow < uiHigh)
            {
                unsigned int uiMid = (uiLow + uiHigh) >> 1;
                if (pKey <= pNode->m_keys[uiMid])
                    uiHigh = uiMid;
                else
                    uiLow = uiMid + 1;
            }
            if (uiHigh < uiCount && pNode->m_keys[uiHigh] == pKey)
            {
                bResult = true;
                break;
            }
        }
        pNode = pNode->m_children[uiHigh];
        if (!pNode)
            break;
    }
    return bResult;
}

// @f4 0x1426f1d70  bscore/bstbtree.h:251
namespace ns_BSTBTreePolicy_SetAtImpl_uint64_NoOpFunctor {
struct Arg;
void BSTBTreePolicy_InsertEntryAtRoot_uint64_BSTScrapSet(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void BSTBTreePolicy_SetAtImpl_uint64_NoOpFunctor(Arg* a, Arg* arKey, Arg* arValue, Arg* arPreviousValue)
{
    BSTBTreePolicy_InsertEntryAtRoot_uint64_BSTScrapSet(a, arKey, arValue, arPreviousValue, false);
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_uint64_NoOpFunctor

// @f4 0x1426f1d90  bscore/bstbtree.h:1212
namespace ns_BSTBTree_ctor_uint64_BSTScrapSet {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTree_ctor_uint64_BSTScrapSet(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTBTree_ctor_uint64_BSTScrapSet

// @f4 0x1426f1de0  bscore/bstbtree.h:212
namespace ns_BSTBTreePolicy_ctor_uint64_BSTScrapSet {
// One block handed out by the allocator.
struct PooledBlock {
    uint8_t unk00[0x30];
    void* next;     // 30
    uint8_t unk38[0x30];
    uint32_t count; // 68
};

// An allocator that keeps a current block.
struct BlockAllocator {
    uint64_t lock;                 // 00
    uint32_t used;                 // 08
    uint32_t state;                // 0c
    PooledBlock* current; // 10
    void* freeList;                // 18
};

void BSTObjectArenaScrapAllocBase_ctor(BlockAllocator* allocator);
PooledBlock* BSTObjectArenaScrapAlloc_Allocate(BlockAllocator* allocator, uint32_t size);

// Constructor: initializes the allocator and takes its first block; its name is not known yet.
BlockAllocator* BSTBTreePolicy_ctor_uint64_BSTScrapSet(BlockAllocator* allocator)
{
    BSTObjectArenaScrapAllocBase_ctor(allocator);
    allocator->state = 6;
    allocator->used = 0;
    allocator->current = 0;
    allocator->freeList = 0;
    PooledBlock* block = BSTObjectArenaScrapAlloc_Allocate(allocator, 0x80);
    block->count = 0;
    block->next = 0;
    allocator->current = block;
    return allocator;
}
}   // namespace ns_BSTBTreePolicy_ctor_uint64_BSTScrapSet

// @f4 0x1426f1e30  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_uint64_BSTScrapSet {
struct BTreeNode;

// A node pool for a six-slot search tree.
struct BTree {
    void* memory;             // 0x00
    uint32_t count;           // 0x08
    uint32_t slots;           // 0x0C
    BTreeNode* root;          // 0x10
    BTreeNode* freeList;      // 0x18
};

// One tree node: six keys, six child links, its parent and its count.
struct BTreeNode {
    uint64_t keys[6];         // 0x00
    BTreeNode* children[6];   // 0x30
    BTreeNode* parent;        // 0x60
    uint32_t count;           // 0x68
    uint32_t flags;           // 0x6C
    uint64_t unk70;           // 0x70
    uint64_t unk78;           // 0x78
};

void BSTObjectArenaScrapAllocBase_ctor(BTree* self);
void* BSTObjectArenaScrapAlloc_Allocate(BTree* self, uint32_t bytes);

BTree* BSTHashMapBase_ctor_uint64_BSTScrapSet(BTree* self)
{
    BSTObjectArenaScrapAllocBase_ctor(self);
    self->slots = 6;
    self->count = 0;
    self->root = 0;
    self->freeList = 0;
    BTreeNode* node = (BTreeNode*)BSTObjectArenaScrapAlloc_Allocate(self, 0x80);
    node->count = 0;
    node->children[0] = 0;
    self->root = node;
    return self;
}
}   // namespace ns_BSTHashMapBase_ctor_uint64_BSTScrapSet

// @f4 0x1426f1e80  bscore/bstscrapset.h:48
namespace ns_BSTScrapSet_unsigned_int64_ctor {
struct ScratchHeap;
struct WorkBlock
{
    void*& Next()
    {
        const size_t nextOffset = 0x30;
        return *reinterpret_cast<void**>(reinterpret_cast<char*>(this) + nextOffset);
    }

    uint32_t& Used()
    {
        const size_t usedOffset = 0x68;
        return *reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(this) + usedOffset);
    }
};

struct WorkPool
{
    ScratchHeap* heap;
    uint32_t size;
    uint32_t blockCapacity;
    WorkBlock* first;
    WorkBlock* last;
};

WorkPool* BSTObjectArenaScrapAllocBase_ctor(WorkPool* pool);
WorkBlock* BSTObjectArenaScrapAlloc_Allocate(WorkPool* pool, uint32_t bytes);

WorkPool* BSTScrapSet_unsigned_int64_ctor(WorkPool* pool)
{
    BSTObjectArenaScrapAllocBase_ctor(pool);
    pool->blockCapacity = 6;
    pool->size = 0;
    pool->first = 0;
    pool->last = 0;
    WorkBlock* first = BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
    first->Used() = 0;
    first->Next() = 0;
    pool->first = first;
    return pool;
}
}   // namespace ns_BSTScrapSet_unsigned_int64_ctor

// @f4 0x1426f1f10  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_312354d4_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_312354d4_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_312354d4_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_312354d4_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_312354d4_ctor

// @f4 0x1426f1f50  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_37f85511_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_37f85511_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_37f85511_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_37f85511_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_37f85511_ctor

// @f4 0x1426f1f90  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4db643e3_ctor {
// vftable of BSScript::Internal::CachedErrorMessageImpl<lambda>.  src: RTTI
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_4db643e3_vftable[];

// BSFixedString default constructor.
void BSFixedString_ctor(FixedString* string);

// BSScript::Internal::CachedErrorMessageImpl<lambda>: base, the lambda's capture, the cached string.
struct ErrorMessage {
    const void* const* vftable;   // 00
    void* capture;                // 08
    FixedString cached;  // 10

    ErrorMessage* BSScript_Internal_CachedErrorMessageImpl_lambda_4db643e3_ctor(void* lambdaCapture);
};
// ICachedErrorMessage constructor.
void BSScript_ICachedErrorMessage_ctor(ErrorMessage* message);

// src: RTTI - CachedErrorMessageImpl<lambda> constructor.
ErrorMessage* ErrorMessage::BSScript_Internal_CachedErrorMessageImpl_lambda_4db643e3_ctor(void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(this);
    capture = aFunctor;
    vftable = BSScript_Internal_CachedErrorMessageImpl_lambda_4db643e3_vftable;
    BSFixedString_ctor(&cached);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4db643e3_ctor

// @f4 0x1426f1fd0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_659ba9f0_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_659ba9f0_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_659ba9f0_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_659ba9f0_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_659ba9f0_ctor

// @f4 0x1426f2010  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_e0c11438_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_e0c11438_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_e0c11438_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_e0c11438_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_e0c11438_ctor

// @f4 0x1426f2050  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_ctor(void** apThis, void* aFunctor)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = aFunctor;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_vftable;
	BSFixedString_ctor(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_ctor

// @f4 0x1426f20e0  bscore/bstbtree.h:237
namespace ns_BSTBTreePolicy_dtor_uint64_BSTScrapSet {
struct Node {
    uint8_t unk00[0x30];
    union {
        void* children[7];
        Node* next;
    };
    uint32_t count;
};

struct Tree;
extern "C" void BSTBTreePolicy_ClearNode_uint64_BSTScrapSet(Tree* self, void** child, void* scratch, bool flag);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(Tree* self, void* node);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(Tree* self);

struct Tree {
    uint64_t unk00;
    uint32_t size;
    int32_t cap;
    Node* root;
    Node* freeList;

    void BSTBTreePolicy_dtor_uint64_BSTScrapSet();
};

void Tree::BSTBTreePolicy_dtor_uint64_BSTScrapSet() {
    Node* r = root;
    if (r != nullptr) {
        uint32_t n = r->count;
        if (n != 0) {
            void** p = r->children;
            uint32_t scratch;
            do {
                BSTBTreePolicy_ClearNode_uint64_BSTScrapSet(this, p, &scratch, true);
                ++p;
            } while (--n != 0);
            BSTBTreePolicy_ClearNode_uint64_BSTScrapSet(this, p, &scratch, true);
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, r);
        cap -= 6;
    }
    root = nullptr;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    for (Node* cur = freeList; cur != nullptr; ) {
        Node* p = cur;
        cur = cur->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, p);
    }
    size = 0;
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTBTreePolicy_dtor_uint64_BSTScrapSet

// @f4 0x1426f21c0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_312354d4_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_312354d4_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_312354d4_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_312354d4_dtor

// @f4 0x1426f21e0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_37f85511_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_37f85511_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_37f85511_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_37f85511_dtor

// @f4 0x1426f2200
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4db643e3_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_4db643e3_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_4db643e3_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4db643e3_dtor

// @f4 0x1426f2220
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_659ba9f0_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_659ba9f0_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_659ba9f0_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_659ba9f0_dtor

// @f4 0x1426f2240
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_e0c11438_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_e0c11438_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_e0c11438_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_e0c11438_dtor

// @f4 0x1426f2260
namespace ns_BSScript_Internal_CachedErrorMessageImpl_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_dtor

// @f4 0x1426f2350  VC/functional:515
namespace ns_std_Func_class_operator_call_bool_Object {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void _Copy();
	virtual void _Move();
	virtual void _Do_call();
};

void std_Func_class_operator_call_bool_Object(char* apThis)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->_Do_call();
}
}   // namespace ns_std_Func_class_operator_call_bool_Object

// @f4 0x1426f2390
namespace ns_BSTSmartPointer_scalar_deleting_dtor_Array {
// Releases the object held by a smart pointer and reports the release to the
// allocation tracker.  The tracker is bypassed while its state is 2.

extern "C" {
void BSScript_Array_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* tracker, void* state);
void MemoryManager_Deallocate(void* tracker, void* ptr, void* tag);
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
}

extern "C" long _InterlockedDecrement(volatile long* value);

struct Array {
    long uiRefCount;
};

struct ManagedPointer {
    Array* object;

    ManagedPointer* BSTSmartPointer_scalar_deleting_dtor_Array(unsigned int flags);
};

ManagedPointer* ManagedPointer::BSTSmartPointer_scalar_deleting_dtor_Array(unsigned int flags) {
    Array* object = this->object;
    if (object) {
        if (_InterlockedDecrement(&object->uiRefCount) == 0) {
            BSScript_Array_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
        }
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_scalar_deleting_dtor_Array

// @f4 0x1426f2430
namespace ns_BSTSmartPointer_scalar_deleting_dtor_Struct {
// Releases the object held by a smart pointer and reports the release to the
// allocation tracker.  The tracker is bypassed while its state is 2.

extern "C" {
void BSScript_Struct_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* tracker, void* state);
void MemoryManager_Deallocate(void* tracker, void* ptr, void* tag);
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
}

extern "C" long _InterlockedDecrement(volatile long* value);

struct Struct {
    long uiRefCount;
};

struct ManagedPointer {
    Struct* object;

    ManagedPointer* BSTSmartPointer_scalar_deleting_dtor_Struct(unsigned int flags);
};

ManagedPointer* ManagedPointer::BSTSmartPointer_scalar_deleting_dtor_Struct(unsigned int flags) {
    Struct* object = this->object;
    if (object) {
        if (_InterlockedDecrement(&object->uiRefCount) == 0) {
            BSScript_Struct_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
        }
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_scalar_deleting_dtor_Struct

// @f4 0x1426f24d0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_312354d4 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_312354d4 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_312354d4* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_312354d4* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_312354d4* CachedErrorMessageImpl_312354d4::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_312354d4

// @f4 0x1426f2540
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_37f85511 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_37f85511 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_37f85511* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_37f85511* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_37f85511* CachedErrorMessageImpl_37f85511::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_37f85511

// @f4 0x1426f25b0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_4db643e3 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_4db643e3 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_4db643e3* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_4db643e3* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_4db643e3* CachedErrorMessageImpl_4db643e3::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_4db643e3

// @f4 0x1426f2620
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_659ba9f0 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_659ba9f0 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_659ba9f0* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_659ba9f0* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_659ba9f0* CachedErrorMessageImpl_659ba9f0::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_659ba9f0

// @f4 0x1426f2690
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_e0c11438 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_e0c11438 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_e0c11438* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_e0c11438* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_e0c11438* CachedErrorMessageImpl_e0c11438::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_e0c11438

// @f4 0x1426f2700
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_function {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_StdFunction {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_StdFunction* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_StdFunction* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<std::function<void(BSFixedString&)>>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_StdFunction* CachedErrorMessageImpl_StdFunction::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_function

// @f4 0x1426f2770
namespace ns_BSTScrapSet_Entry_scalar_deleting_dtor_uint64 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScrapSet_Entry_scalar_deleting_dtor_uint64(void* apArg1, unsigned char apArg2)
{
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
}   // namespace ns_BSTScrapSet_Entry_scalar_deleting_dtor_uint64

// @f4 0x1426f27e0  bscore/bstbtree.h:151
namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_uint64_BSTScrapSet {
extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* destination, uint64_t destinationSize, const void* source, uint64_t byteCount);

struct Output
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct SourceTable
{
    uint64_t unknown000[6];
    uint64_t unknown030[2];
};

void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_uint64_BSTScrapSet(Output* output, SourceTable* apNode, uint32_t auiIndex)
{
    memcpy_s(output, 8, &apNode->unknown000[auiIndex], 8);
    output->unknown008 = apNode->unknown030[auiIndex + 1];
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_uint64_BSTScrapSet

// @f4 0x1426f2830  bscore/bstbtree.h:401
namespace ns_BSTBTreePolicy_ClearImpl_uint64_BSTScrapSet {
struct PooledTreeNode {
    uint64_t keys[6];
    PooledTreeNode* children[7];
    uint32_t keyCount;
};

struct PooledSearchTree {
    void* allocatorState;
    uint32_t size;
    uint32_t capacity;
    PooledTreeNode* root;
    PooledTreeNode* freeNodes;

    void Clear(bool releaseCachedNodes);
};

extern void BSTBTreePolicy_ClearNode_uint64_BSTScrapSet(PooledSearchTree* tree, PooledTreeNode** root,
                         uint32_t* scratch, bool releaseNodes);
extern void BSTObjectArenaScrapAlloc_Deallocate(PooledSearchTree* tree, PooledTreeNode* node);

// src: reasoned name from recursive tree clearing and cached-node release.
void PooledSearchTree::Clear(bool releaseCachedNodes) {
    uint32_t scratch;
    BSTBTreePolicy_ClearNode_uint64_BSTScrapSet(this, &root, &scratch, releaseCachedNodes);
    if (releaseCachedNodes) {
        PooledTreeNode* node = freeNodes;
        while (node) {
            PooledTreeNode* removed = node;
            node = node->children[0];
            BSTObjectArenaScrapAlloc_Deallocate(this, removed);
        }
    }
    size = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearImpl_uint64_BSTScrapSet

// @f4 0x1426f2890  bscore/bstbtree.h:1122
void BSTObjectArenaScrapAlloc_Deallocate(void);

void BSTBTreePolicy_DeleteNode_uint64_BSTScrapSet(void* apArg1, void* apArg2, uint8_t apArg3)
{
    void* obj = apArg1;
    if (apArg3 != 0)
    {
        BSTObjectArenaScrapAlloc_Deallocate();
        *((int32_t*)((uintptr_t)obj + 0xc)) -= 6;
    }
    else
    {
        void* value = *((void**)((uintptr_t)obj + 0x18));
        *((int32_t*)((uintptr_t)apArg2 + 0x68)) = 0;
        *((void**)((uintptr_t)apArg2 + 0x30)) = value;
        *((void**)((uintptr_t)obj + 0x18)) = apArg2;
    }
}

// @f4 0x1426f28d0  bsscript/BSScriptTypeInfo.h:137
namespace ns_BSScript_TypeInfo_GetArrayRawType {
namespace BSScript
{
    // src: PC_PDB_2019 (BSScript::IComplexType: its raw type in vtable slot 1)
    class IComplexType
    {
    public:
        virtual ~IComplexType();
        virtual int GetRawType() const;
    };

    // src: PC_PDB_2019 (BSScript::TypeInfo: one word, a raw type below kTypeCount or a complex type pointer whose low bit
    // marks an array of it)
    class TypeInfo
    {
    public:
        enum RawType : unsigned int
        {
            kNone = 0,
            kObject = 1,
            kString = 2,
            kInt = 3,
            kFloat = 4,
            kBool = 5,
            kVar = 6,
            kStruct = 7,
            kArrayObject = 11,
            kArrayString = 12,
            kArrayInt = 13,
            kArrayFloat = 14,
            kArrayBool = 15,
            kArrayVar = 16,
            kArrayStruct = 17,
            kTypeCount = 18,
        };

        enum
        {
            kArrayOffset = kArrayObject - kObject,
        };

        bool IsArray() const
        {
            return (eRawType >= kArrayObject && eRawType <= kArrayStruct) || (eRawType >= kTypeCount && (uiData & 1) != 0);
        }

        IComplexType* GetComplexType() const
        {
            return reinterpret_cast<IComplexType*>(IsArray() ? uiData & ~(uintptr_t)1 : uiData);
        }

        RawType GetRawType() const
        {
            if (eRawType < kTypeCount)
                return eRawType;
            return (RawType)(GetComplexType()->GetRawType() + (IsArray() ? kArrayOffset : 0));
        }

        static RawType GetElementType(RawType aeType)
        {
            return (unsigned int)(aeType - kArrayObject) <= kArrayStruct - kArrayObject ? (RawType)(aeType - kArrayOffset) : aeType;
        }

        RawType GetArrayRawType() const;

        union
        {
            RawType eRawType;
            uintptr_t uiData;
        };
    };

    // The raw type of the elements of an array type (kNone when it is not an array).
    // src: PC_PDB_2019 0x1426f28d0
    TypeInfo::RawType TypeInfo::GetArrayRawType() const
    {
        return IsArray() ? GetElementType(GetRawType()) : kNone;
    }
}
}   // namespace ns_BSScript_TypeInfo_GetArrayRawType

// @f4 0x1426f2960  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_312354d4_GetErrorMsg {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
extern void BSFixedString_operator_assign(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty();
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern const char str_empty[];
extern const char str_Array_handle_0x_016I64X_is_missing_from[];

// Lazily formatted script error message, cached in a BSFixedString.  src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda_312354d41c9d53b3e3cca87bbffefe1f>
class CachedErrorMessage {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    const uint64_t** capture;
    BSFixedString message;
};

// src: RTTI (virtual slot 1 of CachedErrorMessageImpl<lambda_312354d4...>; format "Array handle 0x%016I64X is missing from the array table -...")
void CachedErrorMessage::GetMessage(BSFixedString* arMessage)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_QEmptyString_empty.BSFixedString::BSFixedString(str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (message == BSFixedString_QEmptyString_empty) {
        char buffer[0x400];
        FormatTextBuffer(buffer, 0x400, str_Array_handle_0x_016I64X_is_missing_from, **capture);
        message = buffer;
    }
    BSFixedString_operator_assign(arMessage, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_312354d4_GetErrorMsg

// @f4 0x1426f2a10  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_37f85511_GetErrorMsg {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
extern void BSFixedString_operator_assign(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty();
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern const char str_empty[];
extern const char str_Object_handle_0x_016I64X_is_missing_from[];

// Lazily formatted script error message, cached in a BSFixedString.  src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda_37f85511682b6eea3f9aa523eb769f40>
class CachedErrorMessage {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    const uint64_t** capture;
    BSFixedString message;
};

// src: RTTI (virtual slot 1 of CachedErrorMessageImpl<lambda_37f85511...>; format "Object handle 0x%016I64X is missing from the object table...")
void CachedErrorMessage::GetMessage(BSFixedString* arMessage)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_QEmptyString_empty.BSFixedString::BSFixedString(str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (message == BSFixedString_QEmptyString_empty) {
        char buffer[0x400];
        FormatTextBuffer(buffer, 0x400, str_Object_handle_0x_016I64X_is_missing_from, **capture);
        message = buffer;
    }
    BSFixedString_operator_assign(arMessage, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_37f85511_GetErrorMsg

// @f4 0x1426f2b70  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_659ba9f0_GetErrorMsg {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
extern void BSFixedString_operator_assign(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty();
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern const char str_empty[];
extern const char str_Struct_handle_0x_016I64X_is_missing_from[];

// Lazily formatted script error message, cached in a BSFixedString.  src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda_659ba9f00f15e9e5bf969b0686b6d7f5>
class CachedErrorMessage {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    const uint64_t** capture;
    BSFixedString message;
};

// src: RTTI (virtual slot 1 of CachedErrorMessageImpl<lambda_659ba9f0...>; format "Struct handle 0x%016I64X is missing from the struct table...")
void CachedErrorMessage::GetMessage(BSFixedString* arMessage)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_QEmptyString_empty.BSFixedString::BSFixedString(str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (message == BSFixedString_QEmptyString_empty) {
        char buffer[0x400];
        FormatTextBuffer(buffer, 0x400, str_Struct_handle_0x_016I64X_is_missing_from, **capture);
        message = buffer;
    }
    BSFixedString_operator_assign(arMessage, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_659ba9f0_GetErrorMsg

// @f4 0x1426f2cd0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_GetErrorMsg {
struct BSFixedString {
    const char* data;
    bool operator==(const BSFixedString& rhs) const { return data == rhs.data; }
};

struct Provider {
    void (**vtbl)(...);
    void GetMsg(BSFixedString* dst) {
        reinterpret_cast<void (*)(Provider*, BSFixedString*)>(vtbl[2])(this, dst);
    }
};

struct Holder {
    uint8_t pad0[0x18];
    Provider* provider;
};

extern "C" {
    extern uint32_t BSFixedString_QEmptyString_local_static_guard;
    extern BSFixedString BSFixedString_QEmptyString_empty;
    extern const char str_empty[];
    extern void (__cdecl *imp_Xbad_function_call_std_YAXXZ)();
    void atexit_BSFixedString_QEmptyString_empty();
    int atexit(void (*fn)());
    BSFixedString* BSFixedString_ctor_char(BSFixedString* self, const char* s);
    BSFixedString* BSFixedString_operator_assign(BSFixedString* self, const BSFixedString& rhs);
}

__declspec(noreturn) static inline void NoreturnCall() {
    imp_Xbad_function_call_std_YAXXZ();
}

struct CachedErrorMessageImpl {
    void* vtbl;
    Holder* holder;
    BSFixedString cachedMsg;
    void GetErrorMsg(BSFixedString* arMessage) const;
};

// Formats and caches the error message string from the provider on first query.
// src: PC_PDB_2019 0x1426f2cd0
void CachedErrorMessageImpl::GetErrorMsg(BSFixedString* arMessage) const {
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, str_empty);
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (cachedMsg == BSFixedString_QEmptyString_empty) {
        Provider* p = holder->provider;
        if (!p) {
            NoreturnCall();
        }
        p->GetMsg(const_cast<BSFixedString*>(&cachedMsg));
    }
    BSFixedString_operator_assign(arMessage, cachedMsg);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_GetErrorMsg

// @f4 0x1426f2d90  bscore/bstbtree.h:952
namespace ns_BSTBTreePolicy_MoveToNode_uint64_BSTScrapSet {
// Copies a run of elements to the destination, then the matching run seven elements further on.
void BSTBTreePolicy_MoveToNode_uint64_BSTScrapSet(uint64_t* apDestNode, uint32_t auiDestIndex, const uint64_t* apSourceNode, uint32_t auiSourceIndex, uint32_t auiCount)
{
    if (auiCount != 0) {
        size_t bytes = auiCount * sizeof(uint64_t);
        size_t to = auiDestIndex;
        size_t from = auiSourceIndex;
        memcpy_s(&apDestNode[to], bytes, &apSourceNode[from], bytes);
        memcpy_s(&apDestNode[to + 7], bytes, &apSourceNode[from + 7], bytes);
    }
}
}   // namespace ns_BSTBTreePolicy_MoveToNode_uint64_BSTScrapSet

// @f4 0x1426f2e10  bscore/bstbtree.h:1100
namespace ns_BSTBTreePolicy_NewNode_uint64_BSTScrapSet {
extern void* BSTObjectArenaScrapAlloc_Allocate(void* pool, uint32_t size);

void* BSTBTreePolicy_NewNode_uint64_BSTScrapSet(void* pool)
{
    uint8_t* node = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(pool) + 0x18);
    if (node != nullptr) {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(pool) + 0x18) =
            *reinterpret_cast<void**>(node + 0x30);
    } else {
        node = static_cast<uint8_t*>(BSTObjectArenaScrapAlloc_Allocate(pool, 0x80));
        *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pool) + 0xc) += 6;
    }
    *reinterpret_cast<void**>(node + 0x30) = nullptr;
    *reinterpret_cast<uint32_t*>(node + 0x68) = 0;
    return node;
}
}   // namespace ns_BSTBTreePolicy_NewNode_uint64_BSTScrapSet

// @f4 0x1426f2e70  bscore/bstbtree.h:347
namespace ns_BSTBTreePolicy_QContainsKeyImpl_uint64 {
struct BTreeNode
{
    uint64_t keys[6];
    BTreeNode* children[7];
    uint32_t count;
};

struct BTreeSet
{
    uint64_t unk00;
    uint64_t unk08;
    BTreeNode* root;
};
bool BSTBTreePolicy_QContainsKeyImpl_uint64(BTreeSet* set, const uint64_t& arKey)
{
    if (set->root)
    {
        bool found = false;
        BTreeNode* node = set->root;
        do
        {
            uint32_t count = node->count;
            uint32_t lo = 0;
            uint32_t hi = count;
            while (lo < hi)
            {
                uint32_t mid = (lo + hi) >> 1;
                if (arKey <= node->keys[mid])
                    hi = mid;
                else
                    lo = mid + 1;
            }
            if (hi < count && node->keys[hi] == arKey)
            {
                found = true;
                break;
            }
            node = node->children[hi];
        } while (node);
        return found;
    }
    return false;
}
}   // namespace ns_BSTBTreePolicy_QContainsKeyImpl_uint64

// @f4 0x1426f2f60  bscore/bstbtree.h:259
namespace ns_BSTBTreePolicy_SetAtImpl_uint64_BSTScrapSet {
struct BTreeNode {
    uint64_t keys[6];
    BTreeNode* children[7];
    uint32_t count;
};

struct BTree {
    void* field_0;
    uint32_t size;
    uint32_t nodeCount;
    BTreeNode* root;
    BTreeNode* freeList;
};

struct BTreeSplit {
    uint64_t key;
    BTreeNode* right;
};

struct BTreeInsertState {
    bool* owner;
    uint32_t added;
};

BTreeNode* BSTObjectArenaScrapAlloc_Allocate(BTree* tree, uint32_t size);
bool BSTBTreePolicy_InsertEntry_uint64_PreviousValueInvokedDetect(BTree* tree, BTreeNode* node, int* split, BTreeSplit* result, const uint64_t* key, void* value,
                   BTreeInsertState* state, bool replace);

bool BSTBTreePolicy_SetAtImpl_uint64_BSTScrapSet(BTree* tree, const uint64_t* arKey, void* arValue)
{
    if (!tree->root) {
        BTreeNode* node = tree->freeList;
        if (node) {
            tree->freeList = node->children[0];
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
            tree->nodeCount += 6;
        }
        node->count = 0;
        tree->root = node;
        node->children[0] = 0;
    }
    BTreeNode* root = tree->root;
    bool seen;
    BTreeSplit result;
    result.right = 0;
    int split = 0;
    BTreeInsertState state = { &seen, 1 };
    bool added = BSTBTreePolicy_InsertEntry_uint64_PreviousValueInvokedDetect(tree, root, &split, &result, arKey, arValue, &state, false);
    if (split) {
        BTreeNode* node = tree->freeList;
        if (node) {
            tree->freeList = node->children[0];
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
            tree->nodeCount += 6;
        }
        node->count = 1;
        node->children[0] = root;
        node->keys[0] = result.key;
        node->children[1] = result.right;
        tree->root = node;
    }
    tree->size += state.added;
    return added;
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_uint64_BSTScrapSet

// @f4 0x1426f30d0  bscore/bstbtree.h:883
namespace ns_BSTBTreePolicy_ShiftRight_uint64_BSTScrapSet {
// Shifts the slots above index up by one in both 64-bit arrays.
void BSTBTreePolicy_ShiftRight_uint64_BSTScrapSet(uint64_t* apNode, uint32_t auiStart, uint32_t auiEnd)
{
    uint32_t count = auiEnd - auiStart;
    if (count == 0)
        return;

    memmove_s(apNode + auiStart + 1, count * sizeof(uint64_t), apNode + auiStart, count * sizeof(uint64_t));
    memmove_s(apNode + auiStart + 8, count * sizeof(uint64_t), apNode + auiStart + 7, count * sizeof(uint64_t));
}
}   // namespace ns_BSTBTreePolicy_ShiftRight_uint64_BSTScrapSet

// @f4 0x142b47680  bsscript/BSScriptVariable.cpp:33
namespace ns_init_BSScript_InvalidVarValueC {
void atexit_atonexit(void (*)());
void atexit_BSScript_InvalidVarValueC();

void init_BSScript_InvalidVarValueC()
{
    atexit_atonexit(atexit_BSScript_InvalidVarValueC);
}
}   // namespace ns_init_BSScript_InvalidVarValueC

// @f4 0x142b47690  bsscript/BSScriptVariable.cpp:32
namespace ns_init_BSScript_pInvalidArrayValueC {
void atexit_atonexit(void (*)());
void atexit_BSScript_pInvalidArrayValueC();

void init_BSScript_pInvalidArrayValueC()
{
    atexit_atonexit(atexit_BSScript_pInvalidArrayValueC);
}
}   // namespace ns_init_BSScript_pInvalidArrayValueC

// @f4 0x142b476a0  bsscript/BSScriptVariable.cpp:30
namespace ns_init_BSScript_pInvalidObjValueC {
void atexit_atonexit(void (*)());
void atexit_BSScript_pInvalidObjValueC();

void init_BSScript_pInvalidObjValueC()
{
    atexit_atonexit(atexit_BSScript_pInvalidObjValueC);
}
}   // namespace ns_init_BSScript_pInvalidObjValueC

// @f4 0x142b476b0  bsscript/BSScriptVariable.cpp:31
namespace ns_init_BSScript_pInvalidStructValueC {
void atexit_atonexit(void (*)());
void atexit_BSScript_pInvalidStructValueC();

void init_BSScript_pInvalidStructValueC()
{
    atexit_atonexit(atexit_BSScript_pInvalidStructValueC);
}
}   // namespace ns_init_BSScript_pInvalidStructValueC

// @f4 0x142b476c0  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BSScriptVariable {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BSScriptVariable;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BSScriptVariable();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BSScriptVariable()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BSScriptVariable, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BSScriptVariable);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BSScriptVariable

// @f4 0x142b476f0  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BSScriptVariable {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BSScriptVariable[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BSScriptVariable();

void init_BSScript_Constants_sEmptyStateNameC_BSScriptVariable()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BSScriptVariable, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BSScriptVariable);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BSScriptVariable

// @f4 0x142b47720  bsscript/BSScriptVariable.cpp:29
namespace ns_init_BSScript_sInvalidStringValueC {
extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char str_empty[];
extern unsigned char BSFixedString_QEmptyString_empty[];
extern unsigned char sInvalidStringValueC[];
void BSFixedString_ctor_char(void*, void*);
void BSFixedString_ctor_2(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();
void atexit_BSScript_sInvalidStringValueC();

void init_BSScript_sInvalidStringValueC()
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
        BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    BSFixedString_ctor_2(sInvalidStringValueC, BSFixedString_QEmptyString_empty);
    atexit_atonexit(atexit_BSScript_sInvalidStringValueC);
}
}   // namespace ns_init_BSScript_sInvalidStringValueC

// @f4 0x142b47780  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BSScriptVariable {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BSScriptVariable;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BSScriptVariable();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BSScriptVariable()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BSScriptVariable, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BSScriptVariable);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BSScriptVariable

// @f4 0x142b477b0  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BSScriptVariable {
class BSFixedString;

extern BSFixedString sStateVarNameC_BSScriptVariable;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BSScriptVariable();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BSScriptVariable()
{
    BSFixedString_ctor_char(&sStateVarNameC_BSScriptVariable, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BSScriptVariable);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BSScriptVariable

// @f4 0x142b477e0  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptVariable {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BSScriptVariable[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptVariable();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptVariable()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BSScriptVariable, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptVariable);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptVariable

// @f4 0x142c07210
namespace ns_atexit_BSScript_InvalidVarValueC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char InvalidVarValueC;
void BSScript_Variable_Cleanup(void *object);

void atexit_BSScript_InvalidVarValueC() { BSScript_Variable_Cleanup(&InvalidVarValueC); }
}   // namespace ns_atexit_BSScript_InvalidVarValueC

// @f4 0x142c07220
namespace ns_atexit_BSScript_pInvalidArrayValueC {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

class Shared_BSScript_Array_dtor
{
public:
    ~Shared_BSScript_Array_dtor() throw();

    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }

    volatile long refCount;     // 0x00
};

extern Shared_BSScript_Array_dtor* pInvalidArrayValueC;

void atexit_BSScript_pInvalidArrayValueC()
{
    Shared_BSScript_Array_dtor* p = pInvalidArrayValueC;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
        delete p;
}
}   // namespace ns_atexit_BSScript_pInvalidArrayValueC

// @f4 0x142c07280
namespace ns_atexit_BSScript_pInvalidObjValueC {
struct ScriptObject;
struct MemoryManager;

extern ScriptObject* pInvalidObjValueC;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

uint32_t BSScript_Object_DecRef(ScriptObject* object);
void BSScript_Object_dtor(ScriptObject* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* object, bool aligned);

void atexit_BSScript_pInvalidObjValueC()
{
    ScriptObject* object = pInvalidObjValueC;
    if (object && BSScript_Object_DecRef(object) == 0)
    {
        BSScript_Object_dtor(object);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
}
}   // namespace ns_atexit_BSScript_pInvalidObjValueC

// @f4 0x142c072e0
namespace ns_atexit_BSScript_pInvalidStructValueC {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed
struct Shared {
    long references;  // 00
};
extern Shared* pInvalidStructValueC;
void BSScript_Struct_dtor(Shared* object);

// Drops the reference held at 0x14671e5e8; on the last one destroys the object (BSScript_Struct_dtor) and frees it on the engine heap.
void atexit_BSScript_pInvalidStructValueC()
{
    Shared* object = pInvalidStructValueC;
    if (object && _InterlockedDecrement(&object->references) == 0) {
        BSScript_Struct_dtor(object);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
}
}   // namespace ns_atexit_BSScript_pInvalidStructValueC

// @f4 0x142c07340
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BSScriptVariable;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BSScriptVariable() { BSFixedString_dtor(&sBaseObjectNameC_BSScriptVariable); }

// @f4 0x142c07350
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BSScriptVariable {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BSScriptVariable;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BSScriptVariable() { BSFixedString_dtor(&sEmptyStateNameC_BSScriptVariable); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BSScriptVariable

// @f4 0x142c07360
namespace ns_atexit_BSScript_sInvalidStringValueC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sInvalidStringValueC;
void BSFixedString_dtor(void *object);

void atexit_BSScript_sInvalidStringValueC() { BSFixedString_dtor(&sInvalidStringValueC); }
}   // namespace ns_atexit_BSScript_sInvalidStringValueC

// @f4 0x142c07370
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BSScriptVariable {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BSScriptVariable;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BSScriptVariable() { BSFixedString_dtor(&sSelfVarNameC_BSScriptVariable); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BSScriptVariable

// @f4 0x142c07380
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BSScriptVariable {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BSScriptVariable;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BSScriptVariable() { BSFixedString_dtor(&sStateVarNameC_BSScriptVariable); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BSScriptVariable

// @f4 0x142c07390
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptVariable {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BSScriptVariable;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptVariable() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BSScriptVariable); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptVariable
