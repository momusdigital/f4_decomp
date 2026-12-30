#include "f4_common.h"
#include <string.h>
#include <new>

// src: PC_PDB_2019 0x14208be80 (function name, parameter names, local names, the traits, machine and element layouts)
namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;
typedef unsigned long UInt32;
typedef long SInt32;
typedef unsigned char UByte;

struct AllocInfo
{
  AllocInfo(unsigned int statId) : StatId(statId) {}
  unsigned int StatId;
};

class MemoryHeap
{
public:
  virtual ~MemoryHeap();
  virtual void CreateArena(UPInt, void*) = 0;
  virtual void DestroyArena(UPInt) = 0;
  virtual bool ArenaIsEmpty(UPInt) = 0;
  virtual MemoryHeap* CreateHeap(const char*, const void*) = 0;
  virtual void SetLimitHandler(void*) = 0;
  virtual void SetLimit(UPInt) = 0;
  virtual void AddRef() = 0;
  virtual void Release() = 0;
  virtual void* AllocAligned(UPInt, UPInt, const AllocInfo*) = 0;
  virtual void* Alloc(UPInt, const AllocInfo*) = 0;
  virtual void* Realloc(void*, UPInt) = 0;
  virtual void Free(void*) = 0;
};

class Memory
{
public:
  static MemoryHeap* pGlobalHeap;
  static void Free(void* memory) { pGlobalHeap->Free(memory); }
};

template <int Tag>
class NewOverrideBase
{
public:
  static void operator delete(void* ptr) { Memory::Free(ptr); }
};

class String
{
public:
  struct InitStruct
  {
    virtual ~InitStruct() {}
    virtual void InitString(char* dest, UPInt size) const = 0;
  };
  String();
  ~String();
  const char* ToCStr() const;
  UPInt GetSize() const;
private:
  UPInt HeapTypeBits;
};

class StringDataPtr;

class MsgFormat;

// Q14: the library's formatting template, named here for the string conversion below
template <class T>
UPInt Format(String& result, const char* fmt, const T& v);

class Formatter
{
public:
  virtual ~Formatter();
  virtual void Parse(const StringDataPtr& str);
  virtual void Convert() = 0;
private:
  MsgFormat* pParentFmt;
  bool IsConverted;
};

class LongFormatter : public Formatter, public String::InitStruct
{
public:
  LongFormatter(unsigned int v);
  LongFormatter(UPInt v);
  virtual void Parse(const StringDataPtr& str);
  virtual void Convert();
  virtual void InitString(char* dest, UPInt size) const;
  const char* ToCStr() const { return ValueStr; }
  // the size of the converted text
  UPInt GetSize() const;
private:
  unsigned __int64 SignedValue : 1;
  unsigned __int64 PrefixAndPrecision : 63;
  const char* ValueStr;
  char Buff[44];
};

struct ArrayDefaultPolicy
{
  UPInt Capacity;
};

template <class T, int Tag, class Policy>
class ArrayLH
{
public:
  UPInt GetSize() const { return Size; }
  T& operator[](UPInt index) { return Data[index]; }
  const T& operator[](UPInt index) const { return Data[index]; }
private:
  T* Data;
  UPInt Size;
  Policy Growth;
};

template <class T>
class Ptr
{
public:
  T* GetPtr() const { return pObject; }
  T& operator*() const { return *pObject; }
  T* operator->() const { return pObject; }
private:
  T* pObject;
};

template <class Held>
class Pickable
{
public:
  Pickable() : pV(0) {}
  explicit Pickable(Held* ptr) : pV(ptr) {}
  Held* GetPtr() const { return pV; }
  Held& operator*() const { return *pV; }
  Held* operator->() const { return pV; }
private:
  Held* pV;
};

namespace Alg
{
UByte UpperBit(UPInt val);
}

template <class T, int Tag = 2>
struct AllocatorDH
{
  static void* Alloc(const void* pheapAddr, UPInt size)
  {
    AllocInfo info(Tag);
    return static_cast<MemoryHeap*>(const_cast<void*>(pheapAddr))->Alloc(size, &info);
  }
  static void Free(void* p) { Memory::Free(p); }
};

template <class C>
class FixedSizeHash
{
public:
  static UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
  {
    const UByte* data = static_cast<const UByte*>(data_in);
    UPInt h = seed;
    while (size > 0)
    {
      size--;
      h = (h * 65599) + static_cast<UPInt>(data[size]);
    }
    return h;
  }
  UPInt operator()(const C& data) const { return SDBM_Hash(&data, sizeof(C)); }
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
  HashsetCachedEntry(const HashsetCachedEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}
  HashsetCachedEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
  void SetCachedHash(UPInt hashValue) { HashValue = hashValue; }
  bool IsEmpty() const { return NextInChain == -2; }
  UPInt GetCachedHash(UPInt) const { return HashValue; }
  void Clear()
  {
    Value.~C();
    NextInChain = -2;
  }
  SPInt NextInChain;
  UPInt HashValue;
  C Value;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
  HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}
  HashsetCachedNodeEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
  HashsetCachedNodeEntry(const typename C::NodeRef& keyRef, SPInt next) : NextInChain(next), Value(keyRef) {}
  UPInt GetCachedHash(UPInt) const { return HashValue; }
  void SetCachedHash(UPInt hashValue) { HashValue = hashValue; }
  bool IsEmpty() const { return NextInChain == -2; }
  void Clear()
  {
    Value.~C();
    NextInChain = -2;
  }
  SPInt NextInChain;
  UPInt HashValue;
  C Value;
};

// Written after the library source; the copies kept by the game for the multiname sets are equal to these bodies
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
  HashSetBase() : pTable(0) {}
  ~HashSetBase()
  {
    if (pTable)
    {
      for (UPInt i = 0, n = pTable->SizeMask; i <= n; i++)
      {
        Entry* e = &E(i);
        if (!e->IsEmpty())
          e->Clear();
      }
      Allocator::Free(pTable);
      pTable = 0;
    }
  }
  void Clear()
  {
    if (pTable)
    {
      for (UPInt i = 0, n = pTable->SizeMask; i <= n; i++)
      {
        Entry* e = &E(i);
        if (!e->IsEmpty())
          e->Clear();
      }
      Allocator::Free(pTable);
      pTable = 0;
    }
  }
  template <class CRef>
  void Add(void* pmemAddr, const CRef& key)
  {
    UPInt hashValue = HashF()(key);
    add(pmemAddr, key, hashValue);
  }
  template <class K>
  const C* GetAlt(const K& key) const
  {
    SPInt index = findIndexAlt(key);
    return index >= 0 ? &E(index).Value : 0;
  }
  const C* Get(const C& key) const
  {
    SPInt index = findIndex(key);
    return index >= 0 ? &E(index).Value : 0;
  }
private:
  struct TableType
  {
    UPInt EntryCount;
    UPInt SizeMask;
  };
  enum { HashMinSize = 8 };
  template <class CRef>
  void add(void* pmemAddr, const CRef& key, UPInt hashValue)
  {
    CheckExpand(pmemAddr);
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    SPInt index = hashValue;
    Entry* naturalEntry = &(E(index));
    if (naturalEntry->IsEmpty())
      new (naturalEntry) Entry(key, -1);
    else
    {
      SPInt blankIndex = index;
      do
      {
        blankIndex = (blankIndex + 1) & pTable->SizeMask;
      } while (!E(blankIndex).IsEmpty());
      Entry* blankEntry = &E(blankIndex);
      if (naturalEntry->GetCachedHash(pTable->SizeMask) == static_cast<UPInt>(index))
      {
        new (blankEntry) Entry(*naturalEntry);
        naturalEntry->Value = key;
        naturalEntry->NextInChain = blankIndex;
      }
      else
      {
        SPInt collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
        for (;;)
        {
          Entry* e = &E(collidedIndex);
          if (e->NextInChain == index)
          {
            new (blankEntry) Entry(*naturalEntry);
            e->NextInChain = blankIndex;
            break;
          }
          collidedIndex = e->NextInChain;
        }
        naturalEntry->Value = key;
        naturalEntry->NextInChain = -1;
      }
    }
    naturalEntry->SetCachedHash(hashValue);
  }
  void CheckExpand(void* pmemAddr)
  {
    if (pTable == 0)
      setRawCapacity(pmemAddr, HashMinSize);
    else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4)
      setRawCapacity(pmemAddr, (pTable->SizeMask + 1) * 2);
  }
  // Q14: equal to the copies for the multiname sets, not verified for the string set
  void setRawCapacity(void* pheapAddr, UPInt newSize)
  {
    if (newSize == 0)
    {
      Clear();
      return;
    }
    if (newSize < HashMinSize)
      newSize = HashMinSize;
    else
    {
      int bits = Alg::UpperBit(newSize - 1) + 1;
      newSize = UPInt(1) << bits;
    }
    HashSetBase newHash;
    newHash.pTable = static_cast<TableType*>(Allocator::Alloc(pheapAddr, sizeof(TableType) + sizeof(Entry) * newSize));
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    UPInt i, n;
    for (i = 0; i < newSize; i++)
      newHash.E(i).NextInChain = -2;
    if (pTable)
    {
      for (i = 0, n = pTable->SizeMask; i <= n; i++)
      {
        Entry* e = &E(i);
        if (e->IsEmpty() == false)
        {
          newHash.Add(pheapAddr, e->Value);
          e->Clear();
        }
      }
      Allocator::Free(pTable);
    }
    pTable = newHash.pTable;
    newHash.pTable = 0;
  }
  SPInt findIndex(const C& key) const
  {
    if (pTable == 0)
      return -1;
    UPInt hashValue = HashF()(key);
    SPInt index = findIndexCore(key, hashValue & pTable->SizeMask);
    return index;
  }
  template <class K>
  SPInt findIndexAlt(const K& key) const
  {
    if (pTable == 0)
      return -1;
    UPInt hashValue = AltHashF()(key);
    SPInt index = findIndexCore(key, hashValue & pTable->SizeMask);
    return index;
  }
  template <class K>
  SPInt findIndexCore(const K& key, UPInt hashValue) const
  {
    UPInt index = hashValue;
    const Entry* e = &E(index);
    if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
      return -1;
    while (1)
    {
      if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
        return index;
      index = e->NextInChain;
      if (index == static_cast<UPInt>(-1))
        break;
      e = &E(index);
    }
    return -1;
  }
  Entry& E(UPInt index) { return *(reinterpret_cast<Entry*>(pTable + 1) + index); }
  const Entry& E(UPInt index) const { return *(reinterpret_cast<const Entry*>(pTable + 1) + index); }
  TableType* pTable;
};

template <class C, class HashF, class AltHashF, int Tag, class Entry>
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, Tag>, Entry>
{
public:
  typedef HashSetBase<C, HashF, AltHashF, AllocatorDH<C, Tag>, Entry> BaseType;
  HashSetDH(void* pheap) : pHeap(pheap) {}
  template <class CRef>
  void Add(const CRef& key) { BaseType::Add(pHeap, key); }
private:
  void* pHeap;
};

template <class C, class U, class HashF>
struct HashNode
{
  struct NodeRef
  {
    const C* pFirst;
    const U* pSecond;
    NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) {}
    UPInt GetHash() const { return HashF()(*pFirst); }
  };
  struct NodeHashF
  {
    template <class K>
    UPInt operator()(const K& data) const { return data.GetHash(); }
  };
  struct NodeAltHashF
  {
    template <class K>
    UPInt operator()(const K& data) const { return HashF()(data); }
  };
  HashNode(const HashNode& src) : First(src.First), Second(src.Second) {}
  HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}
  void operator=(const NodeRef& src)
  {
    First = *src.pFirst;
    Second = *src.pSecond;
  }
  void operator=(const HashNode& src)
  {
    First = src.First;
    Second = src.Second;
  }
  UPInt GetHash() const { return HashF()(First); }
  template <class K>
  bool operator==(const K& key) const { return First == key; }
  C First;
  U Second;
};

namespace GFx
{
class ASStringManager;

struct ASStringNode
{
  void AddRef() { ++RefCount; }
  void Release()
  {
    if (--RefCount == 0)
      ReleaseNode();
  }
  void ReleaseNode();
  const char* pData;
  ASStringManager* pManager;
  ASStringNode* pLower;
  UInt32 RefCount;
  UInt32 HashFlags;
  unsigned int Size;
};

struct ASStringNodeHolder
{
  ASStringNodeHolder(ASStringNode* node = 0) : pNode(node) {}
  ASStringNode* pNode;
};

class ASConstString : protected ASStringNodeHolder
{
public:
  explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}
  ASStringNode* GetNode() const { return pNode; }
  unsigned int GetSize() const { return pNode->Size; }
  bool IsEmpty() const { return GetSize() == 0; }
  UInt32 GetHash() const { return pNode->HashFlags & 0xFFFFFF; }
  bool operator==(const char* str) const { return strcmp(pNode->pData, str) == 0; }
  bool operator==(const ASConstString& str) const { return pNode == str.pNode; }
  inline bool IsNull() const;
  ASStringManager* GetManager() const { return pNode->pManager; }
  char operator[](unsigned int index) const { return pNode->pData[index]; }

protected:
  ASStringNode* SubstringNode(int start, int end) const;
};

class ASString : public ASConstString
{
public:
  explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
  ASString(const ASStringNodeHolder& node) : ASConstString(node.pNode) { pNode->AddRef(); }
  ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
  ~ASString() { pNode->Release(); }
  void operator=(const ASString& src) { AssignNode(src.pNode); }
  void AssignNode(ASStringNode* pnode)
  {
    pnode->AddRef();
    pNode->Release();
    pNode = pnode;
  }
  ASString Substring(int start, int end) const { return ASString(SubstringNode(start, end)); }
  ASString operator+(const char* pstr) const;
  ASString operator+(const ASString& str) const;
};

class ASStringManager
{
public:
  ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, UInt32 stringFlags);
  ASStringNode* CreateStringNode(const char* pstr, UPInt length);
  ASStringNode* GetNullStringNode() { return &NullStringNode; }
  ASString CreateEmptyString() { return ASString(&EmptyStringNode); }
  ASString CreateConstString(const char* pstr) { return ASString(CreateConstStringNode(pstr, strlen(pstr), 0)); }
  ASString CreateString(const char* pstr, UPInt length) { return ASString(CreateStringNode(pstr, length)); }
private:
  UPInt unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
  ASStringNode EmptyStringNode;
  ASStringNode NullStringNode;
};

inline bool ASConstString::IsNull() const
{
  return pNode == GetManager()->GetNullStringNode();
}

template <class Builtin, unsigned int Count>
class ASStringBuiltinManagerT
{
public:
  ASString GetBuiltin(Builtin type) const { return ASString(Builtins[type]); }
  ASString CreateEmptyString() const { return pStringManager->CreateEmptyString(); }
  ASString CreateConstString(const char* pstr) const { return pStringManager->CreateConstString(pstr); }
  ASString CreateString(const char* pstr, UPInt length) const { return pStringManager->CreateString(pstr, length); }
private:
  ASStringNodeHolder Builtins[Count];
  ASStringManager* pStringManager;
  const char** pStaticStrings;
};

namespace AS3
{
class VM;
class VMAbcFile;
class VMAppDomain;
class Traits;
class VTable;
class Object;
class Value;
struct ThunkInfo;
struct TypeInfo;

UPInt SF_ECMA_dtostr(char* buffer, UPInt size, double value);

template <int Id>
class RefCountCollector;

template <int Id>
class RefCountBaseGC : public NewOverrideBase<Id>
{
public:
  enum States
  {
    State_InUse = 0
  };
  virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
  virtual ~RefCountBaseGC();
  virtual void Finalize_GC();
  void AddRef() const
  {
    Increment();
    SetState(State_InUse);
    RefCount &= ~0x400000u;
  }
  void Release() const
  {
    if (IsRefCntZero())
      return;
    Decrement();
    ReleaseInternal();
  }
private:
  bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
  void Increment() const { ++RefCount; }
  void Decrement() const { --RefCount; }
  void SetState(States state) const { RefCount = (RefCount & ~(7u << 28)) | ((static_cast<UInt32>(state) & 7u) << 28); }
  void ReleaseInternal() const;
  RefCountCollector<Id>* pRCC;
  const RefCountBaseGC<Id>* pNext;
  const RefCountBaseGC<Id>* pPrev;
  mutable UInt32 RefCount;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

template <class Pointee>
class SPtr
{
public:
  SPtr(Pointee* object = 0) : pObject(object) { AddRef(); }
  SPtr(const SPtr& source) : pObject(source.pObject) { AddRef(); }
  ~SPtr() { Release(); }
  SPtr& operator=(const SPtr& from)
  {
    if (&from != this)
    {
      from.AddRef();
      Release();
      pObject = from.pObject;
    }
    return *this;
  }
  SPtr& operator=(Pointee* object) { return SetPtr(object); }
  SPtr& SetPtr(Pointee* object)
  {
    if (object != pObject)
    {
      if (object)
        object->AddRef();
      Release();
      pObject = object;
    }
    return *this;
  }
  Pointee* GetPtr() const { return pObject; }
  Pointee& operator*() const { return *pObject; }
  Pointee* operator->() const { return pObject; }
  operator Pointee*() const { return pObject; }
private:
  void AddRef() const
  {
    if (pObject)
      pObject->AddRef();
  }
  void Release()
  {
    if (pObject)
    {
      if (reinterpret_cast<UPInt>(pObject) & 1)
        pObject = reinterpret_cast<Pointee*>(reinterpret_cast<UPInt>(pObject) - 1);
      else
        pObject->Release();
    }
  }
  Pointee* pObject;
};

class WeakProxy : public NewOverrideBase<328>
{
public:
  void AddRef() const { ++RefCount; }
  void Release() const
  {
    if (--RefCount == 0)
      delete this;
  }
  mutable int RefCount;
  GASRefCountBase* pObject;
};

class CheckResult
{
public:
  CheckResult(bool result) : Result(result) {}
  operator bool() const { return Result; }
  bool operator!() const { return !Result; }
private:
  bool Result;
};

class AbsoluteIndex
{
public:
  explicit AbsoluteIndex(SPInt ind) : Index(ind) {}
  bool operator<(UPInt other) const { return Index < 0 ? true : static_cast<UPInt>(Index) < other; }
  bool operator>(const AbsoluteIndex& other) const { return Index > other.Index; }
  AbsoluteIndex& operator--()
  {
    --Index;
    return *this;
  }
  AbsoluteIndex operator+(UPInt step) const { return AbsoluteIndex(Index + step); }
  UInt32 Get() const { return static_cast<UInt32>(Index); }
  SPInt GetRaw() const { return Index; }
  bool IsValid() const { return Index >= 0; }

protected:
  SPInt Index;
};

namespace Abc
{
enum NamespaceKind
{
  NS_Undefined = -1,
  NS_Public = 0
};

enum MultinameKind
{
  MN_QName = 0,
  MN_RTQName = 1,
  MN_Multiname = 2,
  MN_Attr = 8
};

class Multiname
{
public:
  MultinameKind GetKind() const { return Kind; }
  SInt32 GetNameInd() const { return NameIndex; }
  SInt32 GetNamespaceInd() const { return Ind; }
  SInt32 GetNamespaceSetInd() const { return Ind; }
  bool IsQName() const
  {
    const MultinameKind kind = static_cast<MultinameKind>(Kind & 3);
    return kind == MN_QName || kind == MN_RTQName;
  }
  bool IsRunTime() const { return (Kind & 3) == MN_RTQName; }
  bool IsMultiname() const { return (Kind & 3) == MN_Multiname; }
  bool IsAnyType() const { return Kind == MN_QName && NameIndex == 0 && Ind == 0; }
private:
  SInt32 Ind;
  SInt32 NextIndex;
  SInt32 NameIndex;
  MultinameKind Kind;
};

class TraitInfo
{
public:
  enum Type
  {
    tSlot = 0,
    tMethod = 1,
    tGetter = 2,
    tSetter = 3,
    tClass = 4,
    tFunction = 5,
    tConst = 6
  };
  Type GetType() const { return static_cast<Type>(kind & 0xF); }
private:
  UByte kind;
};

class ValueDetail;

class MethodInfo
{
public:
  UPInt GetParamCount() const { return ParamTypes.GetSize(); }
  UPInt GetOptionalParamCount() const { return OptionalParams.GetSize(); }
  SInt32 GetRetTypeInd() const { return RetTypeInd; }
  UInt32 GetParamTypeInd(UPInt ind) const { return ParamTypes[ind]; }
private:
  UInt32 Flags;
  SInt32 RetTypeInd;
  SInt32 NameInd;
  ArrayLH<UInt32, 338, ArrayDefaultPolicy> ParamTypes;
  ArrayLH<ValueDetail*, 338, ArrayDefaultPolicy> OptionalParams;
};

class Interfaces
{
public:
  UPInt GetSize() const { return Info.GetSize(); }
  SInt32 Get(UInt32 ind) const { return Info[ind]; }
private:
  ArrayLH<SInt32, 338, ArrayDefaultPolicy> Info;
};

class Instance
{
public:
  SInt32 GetMethodInfoInd() const { return InitMethod; }
  const Interfaces& GetInterfaces() const { return ImplInterfaces; }
private:
  ArrayLH<SInt32, 338, ArrayDefaultPolicy> ObjTraits;
  SInt32 InitMethod;
  UByte Flags;
  SInt32 NameInd;
  SInt32 SuperNameInd;
  SInt32 ProtectedNamespaceInd;
  Interfaces ImplInterfaces;
};

class ClassInfo
{
public:
  const Instance& GetInstanceInfo() const { return InstInfo; }
private:
  Instance InstInfo;
};

class ConstPool
{
public:
  const Multiname& GetMultiname(UPInt ind) const { return ConstMultiname[ind]; }
private:
  UInt32 DoubleCount;
  const UByte* Doubles;
  ArrayLH<SInt32, 339, ArrayDefaultPolicy> ConstInt;
  ArrayLH<UInt32, 339, ArrayDefaultPolicy> ConstUInt;
  ArrayLH<UPInt, 339, ArrayDefaultPolicy> ConstStr;
  ArrayLH<UPInt, 339, ArrayDefaultPolicy> ConstNamespace;
  ArrayLH<UPInt, 339, ArrayDefaultPolicy> ConstNsSet;
  ArrayLH<Multiname, 339, ArrayDefaultPolicy> ConstMultiname;
  UPInt AnyNs00, AnyNs08, AnyNs10;
};

class MethodTable
{
public:
  const MethodInfo& Get(SInt32 ind) const { return *Info[ind]; }
private:
  ArrayLH<MethodInfo*, 338, ArrayDefaultPolicy> Info;
};

class File
{
public:
  const ConstPool& GetConstPool() const { return Const_Pool; }
  const MethodTable& GetMethods() const { return Methods; }
private:
  UPInt unk00, unk08;
  UInt32 DataSize;
  UPInt Source;
  unsigned short MinorVersion;
  unsigned short MajorVersion;
  ConstPool Const_Pool;
  MethodTable Methods;
};
}

namespace ClassTraits
{
class Traits;
}

namespace InstanceTraits
{
class Traits;
}

namespace Instances
{
namespace fl
{
class Namespace : public GASRefCountBase
{
public:
  Abc::NamespaceKind GetKind() const { return static_cast<Abc::NamespaceKind>(Kind); }
  const ASString& GetUri() const { return Uri; }
  bool operator==(const Namespace& other) const { return Uri == other.Uri && Kind == other.Kind; }
private:
  SPInt Kind : 4;
  UPInt IsInterface : 1;
  VM& VMRef;
  ASString Uri;
};
}
}

class Value
{
public:
  enum KindType
  {
    kUndefined = 0,
    kBoolean = 1,
    kInt = 2,
    kUInt = 3,
    kNumber = 4,
    kThunk = 5,
    kMethodInd = 6,
    kVTableInd = 7,
    kInstanceTraits = 8,
    kClassTraits = 9,
    kString = 10,
    kNamespace = 11,
    kObject = 12,
    kClass = 13,
    kFunction = 14,
    kThunkFunction = 15,
    kThunkClosure = 16,
    kVTableIndClosure = 17
  };
  template <class Pointee>
  Value(Pickable<Pointee> v) : Flags(0), Bonus()
  {
    PickUnsafe(v);
  }
  Value() : Flags(0), Bonus() {}
  Value(SInt32 v, const Traits* traits, KindType kind) : Flags(kind), Bonus(), value(v, traits) {}
  Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value) { other.AddRef(); }
  ~Value() { Release(); }
  Value& operator=(const ASString& v)
  {
    Assign(v);
    return *this;
  }
  void Assign(const ASString& v);
  static bool IsString(const KindType kind) { return kind == kString; }
  bool IsString() const { return IsString(GetKind()); }
  bool IsObject() const { return IsObject(GetKind()); }
  static bool IsObject(const KindType kind) { return kind > kNamespace && kind < kThunkClosure; }
  static bool IsUndefined(const KindType kind) { return kind == kUndefined; }
  bool IsNull() const
  {
    const KindType kind = GetKind();
    return (IsObject(kind) || IsString(kind)) && value.VS._1.VObj == 0;
  }
  bool IsNullOrUndefined() const { return IsUndefined(GetKind()) || IsNull(); }
  bool IsMethodInd() const { return GetKind() == kMethodInd; }
  KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
  ASString AsString() const { return ASString(value); }
  const ThunkInfo& AsThunk() const { return value; }
  SInt32 AsInt() const { return value.VS._1.VInt; }
  const Traits& GetTraits() const { return *value.VS._2.pTraits; }
  CheckResult Convert2String(ASString& result) const;
  enum Hint
  {
    hintString = 2
  };
private:
  union Extra
  {
    Extra() : pWeakProxy(0) {}
    WeakProxy* pWeakProxy;
  };
  union V1U
  {
    bool VBool;
    SInt32 VInt;
    UInt32 VUInt;
    ASStringNode* VStr;
    Object* VObj;
    const ThunkInfo* VThunk;
    Instances::fl::Namespace* VNs;
  };
  union V2U
  {
    Object* VObj;
    const Traits* pTraits;
  };
  struct VStruct
  {
    V1U _1;
    V2U _2;
  };
  union VU
  {
    VU() {}
    VU(Object* object) { VS._1.VObj = object; }
    VU(ASStringNode* v) { VS._1.VStr = v; }
    VU(SInt32 v, const Traits* traits)
    {
      VS._1.VInt = v;
      VS._2.pTraits = traits;
    }
    operator ASStringNode*() const { return VS._1.VStr; }
    operator const ThunkInfo&() const { return *VS._1.VThunk; }
    double VNumber;
    VStruct VS;
  };
  static bool IsRefCounted(const KindType kind) { return kind > kClassTraits; }
  bool IsRefCounted() const { return IsRefCounted(GetKind()); }
  bool IsWeakRef() const { return (Flags & 0x200) != 0; }
  void SetKind(KindType kind) { Flags = (Flags & ~0x1f) | static_cast<UInt32>(kind); }
  void SetWeakRef(bool on) { Flags = (Flags & ~0x200) | (-static_cast<SInt32>(on) & 0x200); }
  template <class Pointee>
  void PickUnsafe(Pickable<Pointee> v)
  {
    SetKind(kObject);
    value = v.GetPtr();
  }
  void AddRefString() const { value.VS._1.VStr->AddRef(); }
  void AddRefObject() const;
  void AddRefClosure() const;
  void AddRefInternal() const
  {
    switch (GetKind())
    {
    case kString:
      AddRefString();
      break;
    case kNamespace:
    case kObject:
    case kClass:
    case kFunction:
    case kThunkFunction:
      AddRefObject();
      break;
    case kThunkClosure:
    case kVTableIndClosure:
      AddRefClosure();
      break;
    default:
      break;
    }
  }
  void AddRefWeakRef() const { Bonus.pWeakProxy->AddRef(); }
  void AddRef() const
  {
    if (IsRefCounted())
    {
      if (IsWeakRef())
        AddRefWeakRef();
      else
        AddRefInternal();
    }
  }
  void ReleaseInternal();
  void ReleaseWeakRef()
  {
    Bonus.pWeakProxy->Release();
    Bonus.pWeakProxy = 0;
    value.VS._1.VObj = 0;
    value.VS._2.VObj = 0;
    SetWeakRef(false);
    SetKind(kUndefined);
  }
  void Release()
  {
    if (IsRefCounted())
    {
      if (IsWeakRef())
        ReleaseWeakRef();
      else
        ReleaseInternal();
    }
  }
  UInt32 Flags;
  Extra Bonus;
  VU value;
};

class Object : public GASRefCountBase
{
public:
  virtual CheckResult SetProperty();
  virtual CheckResult GetProperty();
  virtual void GetDynamicProperty();
  virtual bool HasProperty();
  virtual void GetDescendants();
  virtual CheckResult DeleteProperty();
  virtual void Call();
  virtual CheckResult ExecutePropertyUnsafe();
  CheckResult GetDefaultValueUnsafe(Value& result, Value::Hint hint);
  inline VM& GetVM() const;
private:
  SPtr<Traits> pTraits;
  UPInt unk30, unk38;
};

inline void Value::AddRefObject() const
{
  if (value.VS._1.VObj)
    value.VS._1.VObj->AddRef();
}

inline void Value::AddRefClosure() const
{
  if (value.VS._2.VObj)
    value.VS._2.VObj->AddRef();
}

// src: PC_PDB_2019 0x1420810c0 (function name)
// @f4-second-body 0x1420810c0
void Value::Assign(const ASString& v)
{
  Release();
  if (v.IsNull())
  {
    value = static_cast<ASStringNode*>(0);
    SetKind(kObject);
  }
  else
  {
    SetKind(kString);
    value = v.GetNode();
    AddRefString();
  }
}

// src: PC_PDB_2019 0x1420c6890 (function name)
// @f4-second-body 0x1420c6890
// The reference the value holds let go (a pointer with its low bit set holds none: only the bit is cleared)
void Value::ReleaseInternal()
{
  switch (GetKind())
  {
  case kString:
    value.VS._1.VStr->Release();
    break;
  case kNamespace:
    {
      Instances::fl::Namespace* held = value.VS._1.VNs;
      if (reinterpret_cast<UPInt>(held) & 1)
        value.VS._1.VNs = reinterpret_cast<Instances::fl::Namespace*>(reinterpret_cast<UPInt>(held) - 1);
      else if (held)
        held->Release();
    }
    break;
  case kObject:
  case kClass:
  case kFunction:
  case kThunkFunction:
    {
      Object* held = value.VS._1.VObj;
      if (reinterpret_cast<UPInt>(held) & 1)
        value.VS._1.VObj = reinterpret_cast<Object*>(reinterpret_cast<UPInt>(held) - 1);
      else if (held)
        held->Release();
    }
    break;
  case kThunkClosure:
  case kVTableIndClosure:
    {
      Object* held = value.VS._2.VObj;
      if (reinterpret_cast<UPInt>(held) & 1)
        value.VS._2.VObj = reinterpret_cast<Object*>(reinterpret_cast<UPInt>(held) - 1);
      else if (held)
        held->Release();
    }
    break;
  default:
    break;
  }
}

struct ThunkInfo
{
  void (*Method)(const ThunkInfo&, VM&, const Value&, Value&, unsigned int, const Value*);
  const void** ArgType;
  const char* Name;
  const char* NamespaceName;
  UPInt NsKind : 4;
  UPInt CodeType_ : 2;
  UPInt MinArgNum_ : 3;
  UPInt MaxArgNum_ : 12;
  UPInt Ellipsis_ : 1;
  UPInt DefArgNum_ : 10;
  UPInt GetMinArgNum() const { return MinArgNum_; }
  UPInt GetMaxArgNum() const { return MaxArgNum_; }
};

namespace Instances
{
namespace fl
{
class XML : public Object
{
public:
  virtual void GetKind();
  virtual void ToString();
  virtual void ToXMLString();
  virtual void GetText();
  virtual void Matches();
  virtual void DeepCopy();
  virtual void GetChild();
  virtual void GetChildren();
  virtual void GetNumChildren();
  virtual void EnableElementCaching();
  virtual void AddInScopeNamespace();
  virtual CheckResult AppendChild(const Value& child);
private:
  ASString Text;
  SPtr<XML> Parent;
};

class XMLElement : public XML
{
public:
  void AddAttr(Namespace& ns, const ASString& n, const ASString& v);
};

class GlobalObjectCPP
{
public:
  ClassTraits::Traits* GetClassTraits(const ASString& name, const Namespace& ns);
};
}
}

class NamespaceSet : public GASRefCountBase
{
public:
  UPInt GetSize() const { return Namespaces.GetSize(); }
  const Instances::fl::Namespace& Get(UPInt ind) const { return *Namespaces[ind]; }
private:
  ArrayLH<SPtr<Instances::fl::Namespace>, 2, ArrayDefaultPolicy> Namespaces;
};

class VMFile : public GASRefCountBase
{
public:
  VMAppDomain& GetAppDomain() const { return *AppDomain; }
  ASString GetInternedString(UPInt ind);
  Instances::fl::Namespace& GetInternedNamespace(UPInt ind);
  NamespaceSet& GetInternedNamespaceSet(UPInt ind);
private:
  VM& VMRef;
  SPtr<VMAppDomain> AppDomain;
  UPInt unk38, unk40, unk48, unk50, unk58, unk60;
  UPInt unk68, unk70, unk78, unk80, unk88, unk90;
};

class VMAbcFile : public VMFile
{
public:
  const Abc::File& GetAbcFile() const { return *File; }
private:
  Ptr<Abc::File> File;
};

class Multiname
{
public:
  Multiname(VMFile& file, const Abc::Multiname& mn);
  Abc::MultinameKind GetKind() const { return static_cast<Abc::MultinameKind>(Kind & 3); }
  bool IsQName() const
  {
    const Abc::MultinameKind kind = GetKind();
    return kind == Abc::MN_QName || kind == Abc::MN_RTQName;
  }
  bool IsAnyType() const;
  Instances::fl::Namespace& GetNamespace() const { return static_cast<Instances::fl::Namespace&>(*Obj); }
  const NamespaceSet& GetNamespaceSet() const { return static_cast<const NamespaceSet&>(*Obj); }
  const Value& GetName() const { return Name; }
private:
  SInt32 Kind;
  SPtr<GASRefCountBase> Obj;
  Value Name;
};

// src: PC_PDB_2019 0x1420614a0 (function name)
// Q14: equal to the library function at its own address but for the condition of one jump
Multiname::Multiname(VMFile& file, const Abc::Multiname& mn) : Kind(mn.GetKind())
{
  if (!mn.IsAnyType())
  {
    Name = file.GetInternedString(mn.GetNameInd());
    if (Name.IsString())
    {
      const ASString str = Name.AsString();
      if (str.GetSize() > 0 && str[0] == '@')
      {
        Kind |= Abc::MN_Attr;
        Name = str.Substring(1, str.GetSize());
      }
    }
  }
  if (mn.IsQName() && !mn.IsRunTime())
  {
    if (mn.GetNamespaceInd() != 0)
      Obj = &file.GetInternedNamespace(mn.GetNamespaceInd());
  }
  else if (mn.IsMultiname())
    Obj = &file.GetInternedNamespaceSet(mn.GetNamespaceSetInd());
}

// src: PC_PDB_2019 0x1420b2d30 (function name)
// Q14: same work as the library function, not equal at its own address (register choice of the count)
bool Multiname::IsAnyType() const
{
  if (Name.IsNullOrUndefined())
    return true;
  if (Name.IsString())
  {
    const ASString name = Name.AsString();
    return name.IsEmpty() || name == "*";
  }
  return false;
}

template <class T, int Tag>
class MultinameHash
{
public:
  struct Key
  {
    ASString Name;
    SPtr<const Instances::fl::Namespace> pNs;
    Key(const ASString& name, const Instances::fl::Namespace& ns) : Name(name), pNs(&ns) {}
    bool operator==(const Key& other) const { return Name == other.Name && *pNs == *other.pNs; }
    struct HashFunctor
    {
      UPInt operator()(const Key& data) const
      {
        return static_cast<UInt32>(data.pNs->GetKind()) ^ (data.pNs->GetUri().GetHash() << 2) ^ data.Name.GetHash();
      }
    };
  };
  MultinameHash(MemoryHeap* heap) : Entries(heap) {}
  ~MultinameHash() { Entries.Clear(); }
  T* Get(const ASString& name, const Instances::fl::Namespace& ns)
  {
    const Key key(name, ns);
    const NodeType* node = Entries.GetAlt(key);
    if (node)
      return const_cast<T*>(&node->Second);
    return 0;
  }
  void Add(const ASString& name, const Instances::fl::Namespace& ns, const T& v)
  {
    Key key(name, ns);
    Entries.Add(typename NodeType::NodeRef(key, v));
  }
private:
  typedef HashNode<Key, T, typename Key::HashFunctor> NodeType;
  typedef HashSetDH<NodeType, typename NodeType::NodeHashF, typename NodeType::NodeAltHashF, Tag,
           HashsetCachedNodeEntry<NodeType, typename NodeType::NodeHashF> > HashType;
  HashType Entries;
};

class VMAppDomain : public GASRefCountBase
{
public:
  ClassTraits::Traits** GetClassTrait(const ASString& name, const Instances::fl::Namespace& ns)
  {
    ClassTraits::Traits** result = 0;
    if (ParentDomain)
      result = ParentDomain->GetClassTrait(name, ns);
    if (!result)
      result = ClassTraitsSet.Get(name, ns);
    return result;
  }
  void AddClassTrait(const ASString& name, const Instances::fl::Namespace& ns, ClassTraits::Traits* ctr)
  {
    ClassTraitsSet.Add(name, ns, ctr);
  }
private:
  VMAppDomain* ParentDomain;
  MultinameHash<ClassTraits::Traits*, 329> ClassTraitsSet;
};

enum BuiltinType
{
  // Q14: the two enumerators are named after the built-in strings they select
  AS3Builtin_true = 4,
  AS3Builtin_false = 5
};

class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
{
};

class SlotInfo
{
public:
  enum BindingType
  {
    BT_Unknown = 0,
    BT_ValueArray,
    BT_Value,
    BT_ObjectAS,
    BT_ObjectCpp,
    BT_Boolean,
    BT_Int,
    BT_UInt,
    BT_Number,
    BT_String,
    BT_ConstChar,
    BT_Code,
    BT_Get,
    BT_Set,
    BT_GetSet
  };
  BindingType GetBindingType() const { return static_cast<BindingType>(BindType); }
  AbsoluteIndex GetAValueInd() const { return AbsoluteIndex(GetValueInd()); }
  SInt32 GetValueInd() const { return ValueInd; }
  const Instances::fl::Namespace& GetNamespace() const { return *pNs; }
  const VMAbcFile& GetFile() const { return *File; }
  const Abc::TraitInfo* GetTraitInfo() const { return TI; }
  const ClassTraits::Traits* GetDataType(VM& vm) const;
  bool IsMethod() const { return GetBindingType() == BT_Code; }
  bool IsCode() const { return GetBindingType() > BT_ConstChar; }
  bool IsReadOnly() const { return ReadOnly != 0; }
  bool IsConst() const { return IsReadOnly() || (TI != 0 && TI->GetType() == Abc::TraitInfo::tConst); }
private:
  SInt32 ReadOnly : 2;
  SInt32 DontEnum : 2;
  SInt32 DontDelete : 2;
  SInt32 Internal : 2;
  SInt32 CppBinding : 2;
  SInt32 BindType : 5;
  SInt32 ValueInd : 17;
  SInt32 Padding01;
  SPtr<const Instances::fl::Namespace> pNs;
  SPtr<const ClassTraits::Traits> CTraits;
  SPtr<VMAbcFile> File;
  const Abc::TraitInfo* TI;
};

class Slots
{
public:
  UPInt GetSlotNum() const { return FirstOwnSlotNum + VArray.GetSize(); }
  const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const
  {
    if (ind < FirstOwnSlotNum)
      return Parent->GetSlotInfo(ind);
    return VArray[ind.Get() - FirstOwnSlotNum].Value;
  }
  ASStringNode* GetSlotNameNode(AbsoluteIndex ind) const
  {
    if (ind < FirstOwnSlotNum)
      return Parent->GetSlotNameNode(ind);
    return VArray[ind.Get() - FirstOwnSlotNum].Key;
  }
  class CIterator
  {
  public:
    CIterator(const Slots& slots, AbsoluteIndex index) : Index(index), pSlots(&slots) {}
    bool operator>(const CIterator& other) const { return pSlots == other.pSlots && Index > other.Index; }
    CIterator& operator--()
    {
      if (Index.IsValid())
        --Index;
      return *this;
    }
    const SlotInfo& GetSlotInfo() const { return pSlots->GetSlotInfo(Index); }
    ASString GetName() const { return ASString(pSlots->GetSlotNameNode(Index)); }
  private:
    AbsoluteIndex Index;
    const Slots* pSlots;
  };
  CIterator RBegin() const { return CIterator(*this, AbsoluteIndex(GetSlotNum() - 1)); }
  CIterator REnd() const { return CIterator(*this, AbsoluteIndex(-1)); }
private:
  struct Pair
  {
    SPtr<ASStringNode> Key;
    SPInt Prev;
    SlotInfo Value;
  };
  UPInt FirstOwnSlotNum;
  const Slots* Parent;
  ArrayLH<Pair, 332, ArrayDefaultPolicy> VArray;
  void* Set;
};

class VTable : public NewOverrideBase<331>
{
public:
  const Value& GetRaw(AbsoluteIndex ind) const { return VTMethods[ind.Get()]; }
  Value GetValue(AbsoluteIndex ind) const;
private:
  Traits* pTraits;
  ArrayLH<Value, 331, ArrayDefaultPolicy> VTMethods;
};

// src: PC_PDB_2019 0x1420ae590 (function name)
// Q14: same work as the library function, not verified at its own address
Value VTable::GetValue(AbsoluteIndex ind) const
{
  const Value& v = GetRaw(ind);
  return v.IsMethodInd() ? Value(ind.Get(), pTraits, Value::kVTableInd) : v;
}

class Traits : public GASRefCountBase, public Slots
{
public:
  enum QNameFormat
  {
    qnfWithColons = 0,
    qnfWithDot = 1
  };
  virtual void MakeObject();
  virtual void SetupSlotValues();
  virtual ASString GetQualifiedName(QNameFormat f = qnfWithColons) const;
  virtual void GetName();
  virtual VMAbcFile* GetFilePtr() const;
  VM& GetVM() const { return *pVM; }
  VTable& GetVT() const;
  const Traits* GetParent() const { return pParent; }
  VMAppDomain& GetAppDomain() const;
  bool IsUserDefined() const { return ((static_cast<UPInt>(Flags) >> 4) & 1) != 0; }
  bool IsClassTraits() const { return ((static_cast<UPInt>(Flags) >> 5) & 1) != 0; }
  bool IsInstanceTraits() const { return !IsClassTraits(); }
private:
  AbsoluteIndex FirstOwnSlotInd;
  UPInt FixedValueSlotNumber;
  unsigned int MemSize;
  SPInt Flags;
  int TraitsType;
  VM* pVM;
  SPtr<Object> pConstructor;
  SPtr<const Traits> pParent;
  VTable* pVTable;
  UPInt unkA0, unkA8, unkB0, unkB8, unkC0;
};

namespace InstanceTraits
{
class Traits : public AS3::Traits
{
public:
  UPInt GetInterfaceNum() const { return ImplInterfaces.GetSize(); }
  const Multiname& GetInterface(UPInt ind) const { return ImplInterfaces[ind]; }
  bool IsOfType(const Traits& other) const;
private:
  UPInt unkC8, unkD0;
  ArrayLH<Multiname, 2, ArrayDefaultPolicy> ImplInterfaces;
};

class UserDefined : public AS3::Traits
{
public:
  VMAbcFile& GetFile() const;
  const Abc::Instance& GetInstanceInfo() const { return pClassInfo->GetInstanceInfo(); }
private:
  UPInt unkC8, unkD0, unkD8;
  const Abc::ClassInfo* pClassInfo;
};

namespace fl
{
class XML : public InstanceTraits::Traits
{
public:
  Pickable<Instances::fl::XMLElement> MakeInstanceElement(InstanceTraits::Traits& t, Instances::fl::Namespace& ns,
                              const ASString& n, Instances::fl::XML* p = 0);
};
}
}

namespace ClassTraits
{
class Traits : public AS3::Traits
{
public:
  InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }
private:
  SPtr<InstanceTraits::Traits> ITraits;
};

class ClassClass : public Traits
{
};
}

extern const TypeInfo Scaleform_GFx_AS3_fl_TypeErrorTI;

// Q14: the value containers of the machine, members named by offset where the debug information gives no name here
struct ValueStack
{
  Value* pCurrent;
  void* pCurrentPage;
  void* pReservedPage;
  MemoryHeap* pHeap;
};

struct ValueRegisterFile
{
  void* pPage;
  Value* pRF;
  UPInt ReservedNum;
  UPInt MaxReservedPageSize;
  MemoryHeap* pHeap;
};

struct ValueArrayDH
{
  ArrayLH<Value, 2, ArrayDefaultPolicy> Values;
  MemoryHeap* pHeap;
};

struct CallFrameArray
{
  UPInt unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
  UPInt unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
  UPInt unk80, unk88, unk90, unk98, unkA0, unkA8;
};

class VM
{
public:
  virtual ~VM();
  enum ErrorID
  {
    eConvertToPrimitiveError = 1050
  };
  class Error
  {
  public:
    Error(ErrorID id, VM& vm);
  private:
    ErrorID ID;
    ASString Message;
  };
  void ThrowTypeError(const Error& e) { ThrowErrorInternal(e, Scaleform_GFx_AS3_fl_TypeErrorTI); }
  StringManager& GetStringManager() const { return StringManagerRef; }
  MemoryHeap* GetMemoryHeap() const { return MHeap; }
  VMAppDomain& GetSystemDomain() const { return *SystemDomain; }
  Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace; }
  ClassTraits::ClassClass& GetClassTraitsClassClass() const { return *TraitsClassClass; }
  const ClassTraits::Traits* Resolve2ClassTraits(const ASString& name, const Instances::fl::Namespace& ns, VMAppDomain& appDomain)
  {
    ClassTraits::Traits* ctr = GetClassTraits(name, ns, appDomain);
    if (ctr == 0)
    {
      ctr = GlobalObject->GetClassTraits(name, ns);
      if (ctr)
        SystemDomain->AddClassTrait(name, ns, ctr);
    }
    return ctr;
  }
private:
  friend class XMLSupportImpl;
  ClassTraits::Traits* GetClassTraits(const ASString& name, const Instances::fl::Namespace& ns, VMAppDomain& appDomain)
  {
    ClassTraits::Traits** ctr = appDomain.GetClassTrait(name, ns);
    if (ctr == 0)
      return 0;
    return *ctr;
  }
  InstanceTraits::Traits& GetFunctReturnType(const Value& v, VMAppDomain& appDomain);
  void ThrowErrorInternal(const Error& e, const TypeInfo& ti);
  InstanceTraits::Traits& GetFunctReturnType(const ThunkInfo& func, VMAppDomain& appDomain);
  const ClassTraits::Traits* Resolve2ClassTraits(VMFile& file, const Abc::Multiname& mn);
  bool Initialized;
  bool InDestructor;
  bool LoadingAbcFile;
  StringManager& StringManagerRef;
  void* GC;
  void* UI;
  int InInitializer;
  MemoryHeap* MHeap;
  void* XMLSupport_;
  ValueStack OpStack;
  ValueRegisterFile RegisterFile;
  ValueArrayDH ScopeStack;
  bool HandleException;
  Value ExceptionObj;
  ArrayLH<Object*, 2, ArrayDefaultPolicy> GlobalObjects;
  CallFrameArray CallStack;
  SPtr<VMAppDomain> SystemDomain;
  SPtr<VMAppDomain> CurrentDomain;
  SPtr<Instances::fl::Namespace> PublicNamespace;
  SPtr<Instances::fl::Namespace> AS3Namespace, VectorNamespace, ProxyNamespace, XMLNamespace;
  SPtr<ClassTraits::ClassClass> TraitsClassClass;
  SPtr<ClassTraits::Traits> TraitsObject;
  SPtr<ClassTraits::Traits> TraitsNamespace, TraitsFunction, TraitsBoolean, TraitsNumber, TraitsInt;
  SPtr<ClassTraits::Traits> TraitsUint, TraitsString, TraitsArray, TraitsQName, TraitsCatch;
  SPtr<ClassTraits::Traits> TraitsVector, TraitsVector_int, TraitsVector_uint, TraitsVector_Number, TraitsVector_String;
  SPtr<ClassTraits::Traits> TraitsApplicationDomain, TraitsDomain;
  SPtr<InstanceTraits::Traits> TraitsNull, TraitsVoid, NoFunctionTraits;
  SPtr<Instances::fl::Namespace> DefXMLNamespace;
  SPtr<InstanceTraits::Traits> TraitaGlobalObject;
  Instances::fl::GlobalObjectCPP* GlobalObject;
};

inline VM& Object::GetVM() const
{
  return pTraits->GetVM();
}

inline VMAppDomain& Traits::GetAppDomain() const
{
  const VMAbcFile* file = GetFilePtr();
  if (file)
    return file->GetAppDomain();
  return GetVM().GetSystemDomain();
}

// src: PC_PDB_2019 0x1420a6700 (function name)
// Q14: a shortened stand-in body, not verified at its own address: function objects, thunk functions and plain method
// indices are left out; it shows that the value is only read
InstanceTraits::Traits& VM::GetFunctReturnType(const Value& v, VMAppDomain& appDomain)
{
  const Value::KindType kind = v.GetKind();
  switch (kind)
  {
  case Value::kThunk:
  case Value::kThunkClosure:
    return GetFunctReturnType(v.AsThunk(), appDomain);
  case Value::kVTableInd:
  case Value::kVTableIndClosure:
    {
      const Value& f = v.GetTraits().GetVT().GetRaw(AbsoluteIndex(v.AsInt()));
      if (f.IsMethodInd())
      {
        VMAbcFile& file = *f.GetTraits().GetFilePtr();
        const ClassTraits::Traits* ctr = Resolve2ClassTraits(file, file.GetAbcFile().GetConstPool().GetMultiname(file.GetAbcFile().GetMethods().Get(f.AsInt()).GetRetTypeInd()));
        if (ctr)
          return ctr->GetInstanceTraits();
      }
      else
        return GetFunctReturnType(f.AsThunk(), appDomain);
    }
    break;
  default:
    break;
  }
  return TraitsObject->GetInstanceTraits();
}

// src: PC_PDB_2019 0x142087920 (function name)
// Q14: the body is a stand-in written from the function's behaviour, not verified at its own address; it shows that the
// value is only read
CheckResult Value::Convert2String(ASString& result) const
{
  ASStringManager& mng = *result.GetManager();
  switch (GetKind())
  {
  case kUndefined:
    result = mng.CreateConstString("undefined");
    break;
  case kBoolean:
    result = mng.CreateConstString(value.VS._1.VBool ? "true" : "false");
    break;
  case kInt:
    {
      const SInt32 number = value.VS._1.VInt;
      String str;
      Format(str, "{0}", number);
      result = mng.CreateString(str.ToCStr(), str.GetSize());
    }
    break;
  case kUInt:
    {
      const UInt32 number = value.VS._1.VUInt;
      String str;
      Format(str, "{0}", number);
      result = mng.CreateString(str.ToCStr(), str.GetSize());
    }
    break;
  case kNumber:
    {
      char buffer[40];
      const UPInt size = SF_ECMA_dtostr(buffer, sizeof(buffer), value.VNumber);
      result = mng.CreateString(buffer, size);
    }
    break;
  case kThunk:
  case kVTableInd:
  case kThunkClosure:
  case kVTableIndClosure:
    result = mng.CreateConstString("function Function() {}");
    break;
  case kInstanceTraits:
  case kClassTraits:
    result = mng.CreateEmptyString();
    break;
  case kString:
    if (IsNull())
      result = mng.CreateConstString("null");
    else
      result = AsString();
    break;
  case kNamespace:
    result = value.VS._1.VNs->GetUri();
    break;
  case kObject:
  case kClass:
  case kFunction:
  case kThunkFunction:
    if (IsNull())
      result = mng.CreateConstString("null");
    else
    {
      Value v;
      if (!value.VS._1.VObj->GetDefaultValueUnsafe(v, hintString))
        return false;
      if (v.IsObject())
      {
        VM& vm = value.VS._1.VObj->GetVM();
        vm.ThrowTypeError(VM::Error(VM::eConvertToPrimitiveError, vm));
        return false;
      }
      return v.Convert2String(result);
    }
    break;
  default:
    break;
  }
  return true;
}

class XMLSupport : public GASRefCountBase
{
public:
  virtual void Reserved18();
  virtual void Reserved20();
  virtual void Reserved28();
  virtual void Reserved30();
  virtual void Reserved38();
  virtual void Reserved40();
  virtual void Reserved48();
  virtual void Reserved50();
  virtual InstanceTraits::fl::XML& GetITraitsXML() const;
private:
  bool Enabled;
};

class XMLSupportImpl : public XMLSupport
{
private:
  static ASString GetQualifiedName(const Instances::fl::Namespace& ns, const ASString& name, Traits::QNameFormat f = Traits::qnfWithColons);
  void DescribeMetaData(VM& vm, Instances::fl::XMLElement& xml, const VMAbcFile& file, const Abc::TraitInfo& ti) const;
  void DescribeTraits(VM& vm, Instances::fl::XMLElement& xml, const Traits& tr) const;
  VM& VMRef;
  SPtr<ClassTraits::Traits> TraitsXML;
  SPtr<ClassTraits::Traits> TraitsXMLList;
};

// src: PC_PDB_2019 0x1420ab1d0 (function name)
// @f4-second-body 0x1420ab1d0
ASString XMLSupportImpl::GetQualifiedName(const Instances::fl::Namespace& ns, const ASString& name, Traits::QNameFormat f)
{
  if (ns.GetUri().IsEmpty())
    return name;

  if (f == Traits::qnfWithColons)
    return ns.GetUri() + "::" + name;
  return ns.GetUri() + "." + name;
}

// src: PC_PDB_2019 0x14208be80
void XMLSupportImpl::DescribeTraits(VM& vm, Instances::fl::XMLElement& xml, const Traits& tr) const
{
  StringManager& sm = vm.GetStringManager();
  Instances::fl::Namespace& ns = vm.GetPublicNamespace();
  const ASString _true = sm.GetBuiltin(AS3Builtin_true);
  const ASString _false = sm.GetBuiltin(AS3Builtin_false);
  const ASString _type = sm.CreateConstString("type");
  const ASString _optional = sm.CreateConstString("optional");
  const ASString _parameter = sm.CreateConstString("parameter");
  const ASString _index = sm.CreateConstString("index");

  const Traits* parent = tr.IsClassTraits() ? &vm.GetClassTraitsClassClass() : tr.GetParent();
  InstanceTraits::fl::XML& itr_xml = GetITraitsXML();

  if (parent)
  {
    const ASString _ec = sm.CreateConstString("extendsClass");
    do
    {
      Pickable<Instances::fl::XMLElement> extends = itr_xml.MakeInstanceElement(itr_xml, ns, _ec);
      if (!xml.AppendChild(Value(extends)))
        return;
      extends->AddAttr(ns, _type, parent->GetQualifiedName());
      parent = parent->GetParent();
    } while (parent);
  }

  if (tr.IsInstanceTraits())
  {
    const ASString _ii = sm.CreateConstString("implementsInterface");
    HashSetDH<ASString, FixedSizeHash<ASString>, FixedSizeHash<ASString>, 2,
              HashsetCachedEntry<ASString, FixedSizeHash<ASString> > > hii(vm.GetMemoryHeap());
    const Traits* itr = &tr;
    ASString name = sm.CreateEmptyString();
    do
    {
      if (itr->IsUserDefined())
      {
        const InstanceTraits::UserDefined& ud = static_cast<const InstanceTraits::UserDefined&>(*itr);
        const Abc::Interfaces& ii = ud.GetInstanceInfo().GetInterfaces();
        const Abc::ConstPool& cp = ud.GetFile().GetAbcFile().GetConstPool();
        const UPInt isize = ii.GetSize();
        for (UPInt i = 0; i < isize; ++i)
        {
          const Multiname mn(ud.GetFile(), cp.GetMultiname(ii.Get(static_cast<UInt32>(i))));
          if (mn.GetName().Convert2String(name) && hii.Get(name) == 0)
          {
            hii.Add(name);
            Pickable<Instances::fl::XMLElement> implements = itr_xml.MakeInstanceElement(itr_xml, ns, _ii);
            if (!xml.AppendChild(Value(implements)))
              return;
            const Instances::fl::Namespace* pns = 0;
            if (mn.IsQName())
              pns = &mn.GetNamespace();
            else
            {
              const NamespaceSet& nss = mn.GetNamespaceSet();
              const UPInt nss_size = nss.GetSize();
              for (UPInt j = 0; j < nss_size; ++j)
              {
                const Instances::fl::Namespace& cur_ns = nss.Get(j);
                if (vm.Resolve2ClassTraits(name, cur_ns, ud.GetFile().GetAppDomain()))
                {
                  pns = &cur_ns;
                  break;
                }
              }
            }
            if (pns == 0)
              pns = &ns;
            implements->AddAttr(ns, _type, GetQualifiedName(*pns, name));
          }
        }
      }
      else
      {
        const InstanceTraits::Traits& bitr = static_cast<const InstanceTraits::Traits&>(*itr);
        const UPInt isize = bitr.GetInterfaceNum();
        for (UPInt i = 0; i < isize; ++i)
        {
          if (bitr.GetInterface(i).GetName().Convert2String(name) && hii.Get(name) == 0)
          {
            hii.Add(name);
            Pickable<Instances::fl::XMLElement> implements = itr_xml.MakeInstanceElement(itr_xml, ns, _ii);
            if (!xml.AppendChild(Value(implements)))
              return;
            implements->AddAttr(ns, _type, GetQualifiedName(bitr.GetInterface(i).GetNamespace(), name));
          }
        }
      }
      itr = itr->GetParent();
    } while (itr);
  }

  if (tr.IsUserDefined() && tr.IsInstanceTraits())
  {
    const InstanceTraits::UserDefined& ud = static_cast<const InstanceTraits::UserDefined&>(tr);
    VMAbcFile& file = ud.GetFile();
    const Abc::MethodInfo& mi = file.GetAbcFile().GetMethods().Get(ud.GetInstanceInfo().GetMethodInfoInd());
    const UPInt param_num = mi.GetParamCount();
    if (param_num > 0)
    {
      const UPInt req_param_num = param_num - mi.GetOptionalParamCount();
      const ASString _constructor = sm.CreateConstString("constructor");
      Pickable<Instances::fl::XMLElement> constructor = itr_xml.MakeInstanceElement(itr_xml, ns, _constructor);
      if (!xml.AppendChild(Value(constructor)))
        return;
      for (UPInt i = 0; i < param_num; ++i)
      {
        const Multiname mn(file, file.GetAbcFile().GetConstPool().GetMultiname(mi.GetParamTypeInd(i)));
        const ASString type = mn.IsAnyType()
          ? sm.CreateConstString("*")
          : GetQualifiedName(mn.GetNamespace(), mn.GetName().AsString());
        LongFormatter f(i + 1);
        Pickable<Instances::fl::XMLElement> param = itr_xml.MakeInstanceElement(itr_xml, ns, _parameter);
        if (!constructor->AppendChild(Value(param)))
          return;
        f.Convert();
        param->AddAttr(ns, _index, vm.GetStringManager().CreateString(f.ToCStr(), f.GetSize()));
        param->AddAttr(ns, _type, type);
        param->AddAttr(ns, _optional, i >= req_param_num ? _true : _false);
      }
    }
  }

  {
    const ASString _access = sm.CreateConstString("access");
    const ASString _accessor = sm.CreateConstString("accessor");
    const ASString _method = sm.CreateConstString("method");
    const ASString _declaredBy = sm.CreateConstString("declaredBy");
    const ASString _const = sm.CreateConstString("constant");
    const ASString _var = sm.CreateConstString("variable");
    const ASString _returnType = sm.CreateConstString("returnType");
    const ASString _uri = sm.CreateConstString("uri");
    const ASString _name = sm.CreateConstString("name");

    MultinameHash<bool, 2> handled(vm.GetMemoryHeap());
    for (Slots::CIterator it = tr.RBegin(); it > tr.REnd(); --it)
    {
      const SlotInfo& si = it.GetSlotInfo();
      if (si.GetNamespace() == ns)
      {
        const ASString name = it.GetName();
        if (handled.Get(name, si.GetNamespace()) != 0)
          continue;

        handled.Add(name, si.GetNamespace(), true);
        const SlotInfo::BindingType bt = si.GetBindingType();
        Pickable<Instances::fl::XMLElement> elem;
        if (si.IsCode())
        {
          elem = itr_xml.MakeInstanceElement(itr_xml, ns, si.IsMethod() ? _method : _accessor);
          if (!xml.AppendChild(Value(elem)))
            return;
          elem->AddAttr(ns, _name, name);
          if (!si.IsMethod())
          {
            const char* access = 0;
            switch (bt)
            {
            case SlotInfo::BT_Get:
              access = "readonly";
              break;
            case SlotInfo::BT_Set:
              access = "writeonly";
              break;
            case SlotInfo::BT_GetSet:
              access = "readwrite";
              break;
            default:
              break;
            }
            const ASString _access_name = sm.CreateConstString(access);
            elem->AddAttr(ns, _access, _access_name);
          }
          if (!si.GetNamespace().GetUri().IsEmpty())
            elem->AddAttr(ns, _uri, si.GetNamespace().GetUri());
          // Q14: the method value and what is read through it live in their own block
          {
            const Value func = tr.GetVT().GetValue(si.GetAValueInd() + (bt == SlotInfo::BT_Set ? 1 : 0));
            const Value::KindType kind = func.GetKind();
            const InstanceTraits::Traits& rtr = vm.GetFunctReturnType(func, tr.GetAppDomain());
            ASString type = rtr.IsOfType(vm.GetClassTraitsClassClass().GetInstanceTraits())
              ? sm.CreateConstString("*")
              : rtr.GetQualifiedName();
            if (kind == Value::kVTableInd)
            {
              const Value& method = func.GetTraits().GetVT().GetRaw(AbsoluteIndex(func.AsInt()));
              const SInt32 method_ind = method.AsInt();
              const Traits& method_tr = method.GetTraits();
              VMAbcFile& file = *method_tr.GetFilePtr();
              if (bt == SlotInfo::BT_Set)
              {
                const Abc::MethodInfo& mi = file.GetAbcFile().GetMethods().Get(method_ind);
                const Multiname mn(file, file.GetAbcFile().GetConstPool().GetMultiname(mi.GetParamTypeInd(0)));
                type = mn.IsAnyType()
                  ? sm.CreateConstString("*")
                  : GetQualifiedName(mn.GetNamespace(), mn.GetName().AsString());
              }
              elem->AddAttr(ns, si.IsMethod() ? _returnType : _type, type);
              elem->AddAttr(ns, _declaredBy, method_tr.GetQualifiedName());
              if (si.IsMethod())
              {
                const SInt32 ind = method.AsInt();
                VMAbcFile& mfile = *method_tr.GetFilePtr();
                const Abc::File& abc_file = mfile.GetAbcFile();
                const Abc::MethodInfo& mi = abc_file.GetMethods().Get(ind);
                const UPInt param_num = mi.GetParamCount();
                const UPInt req_param_num = param_num - mi.GetOptionalParamCount();
                for (UPInt i = 0; i < param_num; ++i)
                {
                  LongFormatter f(i + 1);
                  Pickable<Instances::fl::XMLElement> param = itr_xml.MakeInstanceElement(itr_xml, ns, _parameter);
                  if (!elem->AppendChild(Value(param)))
                    return;
                  f.Convert();
                  param->AddAttr(ns, _index, vm.GetStringManager().CreateString(f.ToCStr(), f.GetSize()));
                  const Multiname mn(mfile, abc_file.GetConstPool().GetMultiname(mi.GetParamTypeInd(i)));
                  if (mn.IsAnyType())
                    param->AddAttr(ns, _type, sm.CreateConstString("*"));
                  else
                    param->AddAttr(ns, _type, GetQualifiedName(mn.GetNamespace(), mn.GetName().AsString()));
                  param->AddAttr(ns, _optional, i >= req_param_num ? _true : _false);
                }
              }
              if (si.GetTraitInfo())
                DescribeMetaData(vm, *elem, file, *si.GetTraitInfo());
            }
            else
            {
              elem->AddAttr(ns, si.IsMethod() ? _returnType : _type, type);
              if (si.IsMethod())
              {
                const ThunkInfo& thunk = func.AsThunk();
                if (thunk.GetMinArgNum() != 0 || thunk.GetMaxArgNum() != 0xFFF)
                {
                  const unsigned int arg_num = static_cast<unsigned int>(thunk.GetMaxArgNum() == 0xFFF ? thunk.GetMinArgNum() : thunk.GetMaxArgNum());
                  for (unsigned int i = 0; i < arg_num; ++i)
                  {
                    LongFormatter f(i + 1);
                    Pickable<Instances::fl::XMLElement> param = itr_xml.MakeInstanceElement(itr_xml, ns, _parameter);
                    if (!elem->AppendChild(Value(param)))
                      return;
                    f.Convert();
                    param->AddAttr(ns, _index, vm.GetStringManager().CreateString(f.ToCStr(), f.GetSize()));
                    param->AddAttr(ns, _optional, i >= func.AsThunk().GetMinArgNum() ? _true : _false);
                  }
                }
              }
            }
          }
        }
        else
        {
          elem = itr_xml.MakeInstanceElement(itr_xml, ns, si.IsConst() ? _const : _var);
          if (!xml.AppendChild(Value(elem)))
            return;
          elem->AddAttr(ns, _name, name);
          const ClassTraits::Traits* ctr = si.GetDataType(vm);
          if (ctr)
            elem->AddAttr(ns, _type, ctr->GetQualifiedName());
          if (!si.GetNamespace().GetUri().IsEmpty())
            elem->AddAttr(ns, _uri, si.GetNamespace().GetUri());
          if (si.GetTraitInfo())
            DescribeMetaData(vm, *elem, si.GetFile(), *si.GetTraitInfo());
        }
      }
    }
  }

  if (tr.IsClassTraits())
  {
    const ASString _factory = sm.CreateConstString("factory");
    Pickable<Instances::fl::XMLElement> factory = itr_xml.MakeInstanceElement(itr_xml, ns, _factory, &xml);
    if (!xml.AppendChild(Value(factory)))
      return;
    factory->AddAttr(ns, _type, tr.GetQualifiedName());
    DescribeTraits(vm, *factory, static_cast<const ClassTraits::Traits&>(tr).GetInstanceTraits());
  }
}
}
}
}
