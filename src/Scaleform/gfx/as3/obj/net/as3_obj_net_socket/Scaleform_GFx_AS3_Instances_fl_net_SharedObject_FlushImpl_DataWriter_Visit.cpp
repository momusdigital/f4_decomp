#include <intrin.h>
#include <stddef.h>
#include "enums/Scaleform_GFx_AS3.h"

namespace Scaleform {
struct MemoryHeap {
  struct Methods {
    void *operations[12];
    void (*Free)(MemoryHeap *, void *);
  } *methods;
};
extern MemoryHeap *Scaleform_Memory_pGlobalHeap;
class String {
  struct DataDesc {
    size_t Size;
    volatile long RefCount;
    char Data[1];
  };
  size_t HeapTypeBits;

public:
  struct InitStruct {
    virtual ~InitStruct() {}
    virtual void InitString(char *, size_t) const = 0;
  };
  String(const char *);
  String(const InitStruct &, size_t);
  ~String() {
    DataDesc *data = reinterpret_cast<DataDesc *>(HeapTypeBits & ~size_t(3));
    if (_InterlockedDecrement(&data->RefCount) == 0)
      Scaleform_Memory_pGlobalHeap->methods->Free(Scaleform_Memory_pGlobalHeap, data);
  }
};
class Formatter {
  class MsgFormat *pParentFmt;
  bool IsConverted;

public:
  virtual ~Formatter();
  virtual void Convert() = 0;
};
struct NumericBase {
  unsigned Precision : 5, Width : 5;
  char PrefixChar, SeparatorChar;
  unsigned char Flags;
  char *ValueStr;
};
class LongFormatter : public Formatter,
                      public String::InitStruct,
                      public NumericBase {
  unsigned Base;
  bool SignedValue, IsLongLong;
  __int64 Value;
  char Buff[29];

public:
  LongFormatter(long);
  virtual void Convert();
  virtual void InitString(char *, size_t) const;
};
class DoubleFormatter : public Formatter,
                        public String::InitStruct,
                        public NumericBase {
  int Type;
  double Value;
  size_t Len;
  char Buff[348];

public:
  DoubleFormatter(double);
  virtual void Convert();
  virtual void InitString(char *, size_t) const;
};

namespace GFx {
class SharedObjectVisitor {
public:
  virtual ~SharedObjectVisitor();
  virtual void Begin() = 0;
  virtual void PushObject(const String &) = 0;
  virtual void PushArray(const String &) = 0;
  virtual void AddProperty(const String &, const String &, int) = 0;
  virtual void PopObject() = 0;
  virtual void PopArray() = 0;
};
struct ASStringNode {
  const char *pData;
  void *pManager;
  ASStringNode *pLower;
  unsigned long RefCount;
  void ReleaseNode();
};
class ASString {
  ASStringNode *pNode;

public:
  explicit ASString(ASStringNode *node) : pNode(node) { ++pNode->RefCount; }
  ~ASString() {
    if (--pNode->RefCount == 0)
      pNode->ReleaseNode();
  }
  const char *ToCStr() const { return pNode->pData; }
};
namespace AS3 {
struct RefCountBaseGC {
  virtual ~RefCountBaseGC();
  void *pRCC;
  RefCountBaseGC *pNext;
  RefCountBaseGC *pPrev;
  unsigned long RefCount;
};
struct Slots {
  size_t FirstOwnSlotNum;
  Slots *Parent;
  struct {
    void *data;
    size_t size, capacity;
  } VArray;
  void *Set;
};
struct Traits : RefCountBaseGC, Slots {
  size_t FirstOwnSlotInd, FixedValueSlotNumber;
  unsigned MemSize;
  __int64 Flags;
  int TraitsType;
};
struct Object : RefCountBaseGC {
  Traits *pTraits;
};
struct Value {
  unsigned long Flags;
  union {
    class WeakProxy *pWeakProxy;
  } Bonus;
  union V1U {
    bool VBool;
    long VInt;
    unsigned long VUInt;
    ASStringNode *VStr;
    Object *VObj;
  };
  union V2U {
    Object *VObj;
    const Traits *pTraits;
  };
  struct VStruct {
    V1U _1;
    V2U _2;
  };
  union {
    double VNumber;
    VStruct VS;
  } value;
  enum Kind {
    Undefined,
    Boolean,
    Int,
    UInt,
    Number,
    StringKind = 10,
    ObjectKind = 12
  };
};
struct ObjectMap {
  struct Node {
    Object *key;
    Object *value;
  };
  struct Entry {
    __int64 Next;
    Node node;
  };
  struct Table {
    size_t EntryCount, SizeMask;
    Entry entries[1];
  } *pTable;
  struct NodeRef {
    Object *const &key;
    Object *const &value;
  };
  __forceinline __int64 findIndex(Object *key) const {
    if (!pTable)
      return -1;
    size_t mask = pTable->SizeMask;
    size_t bucket = reinterpret_cast<size_t>(key) & mask;
    __int64 index = bucket;
    Entry *e = &pTable->entries[index];
    if (e->Next == -2 ||
        (reinterpret_cast<size_t>(e->node.key) & pTable->SizeMask) != bucket)
      return -1;
    for (;;) {
      if ((reinterpret_cast<size_t>(e->node.key) & pTable->SizeMask) ==
              bucket &&
          e->node.key == key)
        return index;
      index = e->Next;
      if (index == -1)
        return -1;
      e = &pTable->entries[index];
    }
  }
  __forceinline Object **get(Object *key) const {
    __int64 index = findIndex(key);
    if (index < 0)
      return 0;
    Node *node = &pTable->entries[index].node;
    return node ? &node->value : 0;
  }
};
class DataWriter {
public:
  ObjectMap VisitedObjects;
  class VM *pVM;
  SharedObjectVisitor *pWriter;
  void Visit(const String &name, const Value &val);
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
using namespace Scaleform;
using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;
// The size getter receives the double formatter itself at this call site.
extern size_t Scaleform_DoubleFormatter_GetSize(const DoubleFormatter *);
extern size_t Scaleform_LongFormatter_GetSize(const LongFormatter *);
// The member walker receives the local writer as its first argument.
extern void Scaleform_GFx_AS3_Instances_fl_net_SharedObject_FlushImpl_DataWriter_VisitMembers(DataWriter *, Object *);
// The insertion receives the table address twice, then the node references and
// identity hash.
extern void Scaleform_HashSetBase_add_Object_IdentityHash(ObjectMap *, void *, const ObjectMap::NodeRef &,
                          size_t);
extern const char str_empty[];

// The writer is local to the flush routine and receives its object in the first
// argument. src: PC_PDB_2019 0x1421c8dd0
void DataWriter::Visit(const String &name, const Value &val) {
  switch (int(val.Flags & 31)) {
  case Value::Number: {
    DoubleFormatter f(val.value.VNumber);
    f.Convert();
    String sval(f, Scaleform_DoubleFormatter_GetSize(&f));
    pWriter->AddProperty(name, sval, 5);
    break;
  }
  case Value::Int: {
    LongFormatter f(val.value.VS._1.VInt);
    f.Convert();
    String sval(f, Scaleform_LongFormatter_GetSize(&f));
    pWriter->AddProperty(name, sval, 3);
    break;
  }
  case Value::UInt: {
    LongFormatter f(long(val.value.VS._1.VUInt));
    f.Convert();
    String sval(f, Scaleform_LongFormatter_GetSize(&f));
    pWriter->AddProperty(name, sval, 3);
    break;
  }
  case Value::StringKind: {
    String sval(ASString(val.value.VS._1.VStr).ToCStr());
    pWriter->AddProperty(name, sval, 6);
    break;
  }
  case Value::Undefined: {
    String sval(str_empty);
    pWriter->AddProperty(name, sval, 0);
    break;
  }
  case Value::Boolean: {
    String sval(val.value.VS._1.VBool ? "true" : "false");
    pWriter->AddProperty(name, sval, 2);
    break;
  }
  case Value::ObjectKind: {
    if (!val.value.VS._1.VObj) {
      String sval(str_empty);
      pWriter->AddProperty(name, sval, 1);
    } else {
      Object *pobj = val.value.VS._1.VObj;
      if (VisitedObjects.get(pobj))
        break;
      ObjectMap::NodeRef pair = {pobj, pobj};
      Scaleform_HashSetBase_add_Object_IdentityHash(&VisitedObjects, &VisitedObjects, pair,
                    reinterpret_cast<size_t>(pobj));
      if (pobj->pTraits->TraitsType == Scaleform::GFx::AS3::Traits_Array &&
          (static_cast<unsigned char>(
               ~(static_cast<unsigned char>(pobj->pTraits->Flags) >> 5)) &
           1)) {
        pWriter->PushArray(name);
        Scaleform_GFx_AS3_Instances_fl_net_SharedObject_FlushImpl_DataWriter_VisitMembers(this, pobj);
        pWriter->PopArray();
      } else {
        pWriter->PushObject(name);
        Scaleform_GFx_AS3_Instances_fl_net_SharedObject_FlushImpl_DataWriter_VisitMembers(this, pobj);
        pWriter->PopObject();
      }
    }
    break;
  }
  }
}
