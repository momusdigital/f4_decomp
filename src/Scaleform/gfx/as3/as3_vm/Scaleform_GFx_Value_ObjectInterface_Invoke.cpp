// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_All.cpp (preprocessed with Shipping x64 defines; GFX_AS2_SUPPORT,
//      GFX_AS_ENABLE_GFXVALUE_CLEANUP, GFX_SOUND_FMOD, SF_ENABLE_SOCKETS, and video addon off; 1 mouse, 1 keyboard)
// src: PC_PDB_2019 0x1420b1d20 (Scaleform::GFx::Value::ObjectInterface::Invoke; omits the post-ASValue2GFxValue
//      vm->IsException() check added in GFx 4.3.28 AS3_GFxValueImpl.cpp:506-510, matching InvokeClosure:556;
//      SF_AS3_NAME_IN_SLOTINFO off in SlotInfo; BuiltinTraitsType omits Traits_ByteArray and
//      Traits_Vector_{int,uint,double,String}; MovieRoot omits MovieDefImpl::ReleaseNotifier base;
//      VM omits TraitsByteArray/AliasClass/ClassAlias)
// Note: 15 required same-TU .cpp sibling bodies tagged as second-body below (all 15 byte-exact at their own addresses).
// Note: All 10 unions in this file (named and anonymous) are verbatim from Scaleform GFx 4.3.28.
#include <emmintrin.h>
typedef __int64 ptrdiff_t;
inline void* operator new(size_t, void* p) { return p; }
inline void operator delete(void*, void*) {}
extern "C" void* memcpy(void* dst, const void* src, size_t count);
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform { typedef double  Double; }
namespace Scaleform {
enum StatBasicValues { Stat_Default_Mem = 2 };
enum StatGroup
{};
}
namespace Scaleform { namespace GFx {
enum StatMovieView {
 StatMV_ActionScript_Mem = 323, StatMV_ASString_Mem = 324, StatMV_Other_Mem = 327, StatMV_VM = 328,
 StatMV_VM_VM_Mem = 329, StatMV_VM_CallFrame_Mem = 330, StatMV_VM_SlotInfo_Mem = 332,
 StatMV_VM_SlotInfoHash_Mem = 333, StatMV_VM_Instance_Mem = 337, StatMV_VM_AbcFile_Mem = 338
};
}}
namespace Scaleform {
template<class T> struct ListNode { };
}
namespace Scaleform {
class SysAllocBase { };
class SysAllocPaged : public SysAllocBase { };
}
namespace Scaleform {
struct AllocInfo { unsigned StatId; AllocInfo(unsigned statId, const char*, unsigned) : StatId(statId) {} };
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap> {
public:
  struct HeapDesc { };
  struct LimitHandler { };
protected:
  virtual ~MemoryHeap() ;
public:
  virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
  virtual void DestroyArena(UPInt arena) = 0;
  virtual bool ArenaIsEmpty(UPInt arena) = 0;
  virtual MemoryHeap* CreateHeap(const char* name,
                  const HeapDesc& desc) = 0;
  virtual void    SetLimitHandler(LimitHandler* handler) = 0;
  virtual void    SetLimit(UPInt newLimit) = 0;
  virtual void    AddRef() = 0;
  virtual void    Release() = 0;
  virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
  virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
  virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
  virtual void    Free(void* ptr) = 0;
};
}
namespace Scaleform {
class Memory {
public:
  static MemoryHeap *pGlobalHeap;
  static void* __stdcall Alloc(UPInt size, const AllocInfo& info) { return pGlobalHeap->Alloc(size, &info); }
  static void* __stdcall Realloc(void *p, UPInt newSize) { return pGlobalHeap->Realloc(p, newSize); }
  static void         __stdcall Free(void *p)                    { return pGlobalHeap->Free(p); }
};
template<int Stat> class NewOverrideBase {
public:
       void operator delete(void *p) { Scaleform::Memory::Free(p); }
};
}
namespace Scaleform {
class RefCountImplCore {
protected:
  int    RefCount;
public:
   virtual ~RefCountImplCore();
};
class RefCountNTSImplCore { };
class RefCountImpl : public RefCountImplCore { };
class RefCountNTSImpl : public RefCountNTSImplCore { };
class RefCountWeakSupportImpl : public RefCountNTSImpl { };
template<class Base, int StatType> class RefCountBaseStatImpl : public Base { };
template<class C, int Stat> class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat> { };
template<class C> class Ptr {
protected:
  C   *pObject;
public:
  inline C* GetPtr() const               { return pObject; }
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem> class AllocatorBaseLH { };
template<int SID = Stat_Default_Mem> class AllocatorBaseDH { };
template<int SID = Stat_Default_Mem> class AllocatorBaseGH {
public:
  enum { StatId = SID };
  static void*   Alloc(const void*, UPInt size, const char*, unsigned) {
    return Memory::Alloc(size, AllocInfo(StatId, 0, 0));
  }
  static void*   Realloc(void *p, UPInt newSize, const char*, unsigned) { return Memory::Realloc(p, newSize); }
  static void Free(void *p) {
    if (p)
      Memory::Free(p);
  }
};
template<class T> class ConstructorPOD { };
template<class T> class ConstructorMov {
public:
  static void Construct(void* p) { ::new(p) T; }
  static void Construct(void* p, const T& source);
  static void ConstructArray(void* p, UPInt count) {
    UByte* pdata = (UByte*)p;
    for (UPInt i=0; i< count; ++i, pdata += sizeof(T))
      Construct(pdata);
  }
  static void Destruct(T* p);
  static void DestructArray(T* p, UPInt count);
  static bool IsMovable() { return true; }
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy {
  ArrayDefaultPolicy() : Capacity(0) {}
  UPInt GetMinCapacity() const { return 0; }
  UPInt GetGranularity() const { return 4; }
  bool  NeverShrinking() const { return 0; }
  UPInt GetCapacity()    const      { return Capacity; }
  void  SetCapacity(UPInt capacity) { Capacity = capacity; }
private:
  UPInt Capacity;
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase {
  typedef T                                           ValueType;
  ArrayDataBase() : Data(0), Size(0), Policy() {}
  ~ArrayDataBase() {
    Allocator::DestructArray(Data, Size);
    Allocator::Free(Data);
  }
  UPInt GetCapacity() const { return Policy.GetCapacity(); }
  void Reserve(const void* pheapAddr, UPInt newCapacity) {
    if (Policy.NeverShrinking() && newCapacity < GetCapacity())
      return;
    if (newCapacity < Policy.GetMinCapacity())
      newCapacity = Policy.GetMinCapacity();
    if (newCapacity == 0) {
      if (Data) {
        Allocator::Free(Data);
        Data = 0;
      }
      Policy.SetCapacity(0);
    }
    else {
      UPInt gran = Policy.GetGranularity();
      newCapacity = (newCapacity + gran - 1) / gran * gran;
      if (Data) {
        if (Allocator::IsMovable()) {
          Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity, "Src/Kernel/SF_Array.h", 137);
        }
        else {
          T* newData = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity, "Src/Kernel/SF_Array.h", 142);
          UPInt i, s;
          s = (Size < newCapacity) ? Size : newCapacity;
          for (i = 0; i < s; ++i) {
            Allocator::Construct(&newData[i], Data[i]);
            Allocator::Destruct(&Data[i]);
          }
          for (i = s; i < Size; ++i) { Allocator::Destruct(&Data[i]); }
          Allocator::Free(Data);
          Data = newData;
        }
      }
      else {
        Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity, "Src/Kernel/SF_Array.h", 161);
      }
      Policy.SetCapacity(newCapacity);
    }
  }
  void ResizeNoConstruct(const void* pheapAddr, UPInt newSize) {
    UPInt oldSize = Size;
    if (newSize < oldSize) {
      Allocator::DestructArray(Data + newSize, oldSize - newSize);
      if (newSize < (Policy.GetCapacity() >> 1)) { Reserve(pheapAddr, newSize); }
    }
    else if (newSize > Policy.GetCapacity()) { Reserve(pheapAddr, newSize + (newSize >> 2)); }
    Size = newSize;
  }
  ValueType*  Data;
  UPInt       Size;
  SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy> {
  typedef ArrayDataBase<T, Allocator, SizePolicy>     BaseType;
  ArrayData(int size)
    : BaseType() { Resize(size); }
  void Resize(UPInt newSize) {
    UPInt oldSize = this->Size;
    BaseType::ResizeNoConstruct(this, newSize);
    if(newSize > oldSize)
      Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
  }
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy> { const MemoryHeap* pHeap; };
template<class ArrayData> class ArrayBase {
public:
  typedef typename ArrayData::ValueType       ValueType;
  ArrayBase(int size)
    : Data(size) {}
  ValueType& operator [] (UPInt index) { return Data.Data[index]; }
protected:
  ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> > {
public:
  typedef ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >       BaseType;
  Array(int size) : BaseType(size) {}
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> > { };
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> > { };
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> > { };
}
namespace Scaleform { namespace GFx {
class KeyboardState : public RefCountBase<KeyboardState, Stat_Default_Mem> {
public:
  class IListener {
  public:
    virtual ~IListener() ;
  };
};
}}
namespace Scaleform {
template<class C, class HashF> class HashsetEntry { };
template<class C, class HashF = FixedSizeHash<C>,
     class AltHashF = HashF,
     class Allocator = AllocatorGH<C>,
     class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase { };
template<class C, class HashF = FixedSizeHash<C>,
     class AltHashF = HashF,
     class Allocator = AllocatorGH<C>,
     class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry> { };
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem >
class HashSetUncachedLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, HashsetEntry<C, HashF> > { };
template<class C, class U, class HashF> struct HashNode {
  struct NodeHashF { };
  struct NodeAltHashF { };
};
template<class C, class HashF> class HashsetNodeEntry { };
template<class C, class HashF> class HashsetCachedNodeEntry { };
template<class C, class U,
     class HashF = FixedSizeHash<C>,
     class Allocator = AllocatorGH<C>,
     class HashNode = Scaleform::HashNode<C,U,HashF>,
     class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
     class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
       typename HashNode::NodeAltHashF, Allocator,
       Entry> >
class Hash { };
template<class C, class U,
     class HashF = FixedSizeHash<C>,
     int SID = Stat_Default_Mem,
     class HashNode = Scaleform::HashNode<C,U,HashF>,
     class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
  : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry> { };
template<class C, class U, class HashF = FixedSizeHash<C>, int StatId = Stat_Default_Mem> class HashUncachedLH
  : public HashLH<C, U, HashF, StatId, HashNode<C,U,HashF>,
          HashsetNodeEntry<HashNode<C,U,HashF>, typename HashNode<C,U,HashF>::NodeHashF> > { };
}
namespace Scaleform { namespace GFx {
class   ASStringManager;
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ASString.h:51 (verbatim union)
struct ASStringNode {
  const char*         pData;
  ASStringManager*    pManager;
  union {
    ASStringNode*   pLower;
    ASStringNode*   pNextAlloc;
  };
  UInt32              RefCount;
  UInt32              HashFlags;
  unsigned            Size;
  ASStringManager*   GetManager() const { return pManager; }
  void    AddRef() { RefCount++; }
  void    Release() {
    if (--RefCount == 0)
      ReleaseNode();
  }
  void    ReleaseNode();
};
struct ASStringNodeHolder {
  ASStringNodeHolder(ASStringNode* pnode = 0): pNode(pnode) {}
  ASStringNode*  pNode;
};
class ASConstString : protected ASStringNodeHolder {
public:
  explicit ASConstString(ASStringNode *pnode)
  : ASStringNodeHolder(pnode) { }
public:
  unsigned    GetSize() const         { return pNode->Size; }
  bool        IsEmpty() const         { return pNode->Size == 0; }
  bool        IsNull() const;
  ASStringNode*       GetNode() const    { return pNode; }
  ASStringManager*    GetManager() const { return pNode->GetManager(); }
  ASStringNode*   SubstringNode(int start, int end) const;
public:
  char operator [] (unsigned index) const { return pNode->pData[index]; }
};
class ASString : public ASConstString {
public:
  explicit ASString(ASStringNode *pnode)
  : ASConstString(pnode) { pNode->AddRef(); }
  ~ASString() { pNode->Release(); }
  ASString    Substring(int start, int end) const { return ASString(SubstringNode(start, end)); }
};
template<class C> class ASStringNodeHashFunc { };
typedef HashSetUncachedLH<ASStringNode*,
              ASStringNodeHashFunc<ASStringNode*>,
              ASStringNodeHashFunc<ASStringNode*>,
              StatMV_ASString_Mem> ASStringNodeHash;
class ASStringManager : public RefCountBase<ASStringManager, StatMV_ASString_Mem> {
  ASStringNodeHash StringSet;
  MemoryHeap*      pHeap;
  struct StringNodePage { };
  struct TextPage { struct Entry { }; };
  ASStringNode*   pFreeStringNodes;
  StringNodePage* pStringNodePages;
  TextPage::Entry* pFreeTextBuffers;
  TextPage*       pTextBufferPages;
  ASStringNode    EmptyStringNode;
  ASStringNode    NullStringNode;
public:
  ASString   CreateString(const char *pstr) { return ASString(CreateStringNode(pstr)); }
  ASStringNode*  CreateStringNode(const char* pstr);
  ASStringNode* GetNullStringNode() { return &NullStringNode;  }
};
inline bool ASConstString::IsNull() const {
  return pNode == GetManager()->GetNullStringNode();
}
template<class Builtin_Type, unsigned Builtin_Count> class ASStringBuiltinManagerT {
  ASStringNodeHolder  Builtins[Builtin_Count];
  ASStringManager*    pStringManager;
public:
  ASString        CreateString(const char *pstr) const            { return pStringManager->CreateString(pstr); }
};
struct ASStringHashFunctor { };
template<class U, class BaseType> class ASStringHashBase : public BaseType { };
template <class U>
class ASStringHash : public ASStringHashBase<U, HashUncachedLH<ASString, U, ASStringHashFunctor, StatMV_ASString_Mem> > { };
}}
namespace Scaleform { namespace SIMD {
namespace SSE {
class InstructionSet {
public:
  static void Prefetch(const void * p, int offset) { return _mm_prefetch( (const char*)p + offset, 2 ); }
  template<class T> static void PrefetchObj( const T * obj ) {
    static const int cacheLineSize = 32;
    switch((sizeof(T)-1)/cacheLineSize) {
      default:
      case 7: Prefetch(obj, 7*cacheLineSize);
      case 6: Prefetch(obj, 6*cacheLineSize);
      case 5: Prefetch(obj, 5*cacheLineSize);
      case 4: Prefetch(obj, 4*cacheLineSize);
      case 3: Prefetch(obj, 3*cacheLineSize);
      case 2: Prefetch(obj, 2*cacheLineSize);
      case 1: Prefetch(obj, 1*cacheLineSize);
      case 0: Prefetch(obj, 0*cacheLineSize);
    }
  }
};
}
typedef SSE::InstructionSet IS;
}}
namespace Scaleform {
namespace GFx { class MovieImpl; }
}
namespace Scaleform { namespace GFx {
class FileTypeConstants { };
}}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem> { };
class ASSupport : public State { };
class StateBag : public FileTypeConstants {
protected:
  virtual StateBag* GetStateBagImpl() const ;
};
}}
namespace Scaleform {
namespace GFx {
class ASMovieRootBase;
class MemoryContext : public RefCountBase<MemoryContext, Stat_Default_Mem> { };
class Value {
protected:
  enum ValueTypeControl {
    VTC_ConvertBit      = 0x80,
    VTC_ManagedBit      = 0x40,
    VTC_OrphanedBit     = 0x20,
    VTC_TypeMask        = VTC_ConvertBit | 0x0F,
  };
  class ObjectInterface : public NewOverrideBase<StatMV_Other_Mem> {
  public:
    virtual ~ObjectInterface() ;
    bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, UPInt nargs, bool isdobj);
    MovieImpl*  GetMovieImpl() const { return pMovieRoot; }
  protected:
    MovieImpl*   pMovieRoot;
  };
public:
  enum ValueType
  {};
protected:
  ObjectInterface*     pObjectInterface;
  // src: Scaleform GFx 4.3.28, Src/GFx/GFx_Player.h:1339 (verbatim union)
  union ValueUnion {
    SInt32          IValue;
    UInt32          UIValue;
    double          NValue;
    bool            BValue;
    const char*     pString;
    const char**    pStringManaged;
    const wchar_t*  pStringW;
    void*           pData;
  };
  ValueType   Type;
  ValueUnion  mValue;
  UPInt       DataAux;
};
class Movie : public RefCountBase<Movie, StatMV_Other_Mem>, public StateBag {
public:
  Ptr<ASMovieRootBase> pASMovieRoot;
};
}}
namespace Scaleform {
namespace GFx {
class ASMovieRootBase : public RefCountBase<ASMovieRootBase, StatMV_Other_Mem> {
protected:
  MovieImpl*          pMovieImpl;
  Ptr<ASSupport>      pASSupport;
  UByte               AVMVersion;
};
}}
namespace Scaleform {
namespace GFx {
class AvmDisplayObjBase { };
}}
namespace Scaleform {
template<class T> class AutoPtr {
public:
  T* GetPtr()         const { return  pObject; }
private:
  T*   pObject;
  bool Owner;
};
}
namespace Scaleform {
template<typename T> class ConstructorPagedMovCC : public ConstructorMov<T> { };
template<typename T, int SID> struct AllocatorPagedCC : AllocatorBaseLH<SID>, ConstructorPagedMovCC<T> {};
template<class T, int PageSh, int PtrPoolInc, class Allocator> class ArrayPagedBase : public Allocator {
public:
  typedef T                                                   ValueType;
private:
  UPInt Size;
  UPInt NumPages;
  UPInt MaxPages;
  T**   Pages;
};
template<typename T, int PageSh=6, int PtrPoolInc=64, int SID=Stat_Default_Mem> class ArrayPagedCC :
  public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T, SID> > {
private:
  ValueType DefaultValue;
};
}
namespace Scaleform {
namespace GFx {
class MovieImpl : public Movie { };
}}
namespace Scaleform { namespace GFx { namespace AS3 {
enum BuiltinType { AS3BuiltinConst_Count_ = 65 };
class StringManager
  : public ASStringBuiltinManagerT<BuiltinType, AS3BuiltinConst_Count_> { };
}}}
namespace Scaleform { enum { Mem_Stat = GFx::StatMV_VM }; }
namespace Scaleform { namespace GFx { namespace AS3 {
class Object;
class Class;
class VM;
class VMAppDomain;
template <typename T> class SPtr {
public:
  typedef T       ObjType;
  typedef SPtr<T> SelfType;
public:
  SPtr(ObjType* v = 0)
    : pObject(v) { AddRef(); }
  ~SPtr() { Release(); }
public:
  SelfType& operator =(ObjType* p) { return SetPtr(p); }
public:
  SelfType& SetPtr(ObjType* p);
public:
  operator ObjType*() const { return pObject; }
private:
  void AddRef() const {
    if (pObject)
      pObject->AddRef();
  }
  void Release() {
    if (pObject) {
      if ((Scaleform::UPInt)pObject & 1)
        pObject = (ObjType*)((Scaleform::UPInt)pObject - 1);
      else { pObject->Release(); }
    }
  }
private:
  mutable ObjType* pObject;
};
namespace ClassTraits { class Traits; }
struct ThunkInfo;
namespace Abc { class MbiInd { }; }
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
class Traits;
class WeakProxy;
namespace Instances {
  class Function;
  class ThunkFunction;
}
namespace Instances {
  namespace fl {
    class GlobalObject;
    class Namespace;
  }
}
namespace InstanceTraits { class Traits; }
class CheckResult {
public:
  CheckResult(bool r)
    : Result(r) { }
public:
  operator bool() const { return Result; }
private:
  bool Result;
};
class Value {
public:
  typedef Double Number;
  enum KindType {
 kUndefined = 0, kClassTraits = 9, kString = 10, kNamespace = 11, kObject = 12, kClass = 13,
 kFunction = 14, kThunkFunction = 15, kThunkClosure = 16, kVTableIndClosure = 17
};
public:
  inline Value() : Flags(kUndefined) { }
  Value(const ASString& v);
  explicit Value(Object* v);
  ~Value() { Release(); }
public:
  void AssignUnsafe(const Value& other);
  void Assign(const ASString& v);
  void AssignUnsafe(Object* v);
public:
  Value& operator =(const ASString& v) { Assign(v); return *this; }
public:
  inline void SetWeakRef(bool v = true) {
    Flags = (Flags & ~weakRefMask) | (-static_cast<SInt32>(v) & weakRefMask);
  }
public:
  ASString AsString() const { return ASString(value); }
  Object* GetObject() const { return value.VS._1.VObj; }
public:
  static const Value& GetUndefined();
public:
  bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
public:
  enum { kindMask = 0x1f, weakRefMask = 0x200 };
  inline KindType GetKind() const {
    return static_cast<KindType>(Flags & kindMask);
  }
public:
  static bool IsString(const KindType k) { return k == kString; }
  bool IsString() const { return IsString(GetKind()); }
  static bool IsUndefined(const KindType k) { return k == kUndefined; }
  bool IsUndefined() const { return IsUndefined(GetKind()); }
  static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
  bool IsObject() const { return IsObject(GetKind()); }
  static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
  bool IsRefCounted() const { return IsRefCounted(GetKind()); }
private:
  inline void AddRefString() const {
    value.VS._1.VStr->AddRef();
  }
  void AddRefObject() const;
  void AddRefClosure() const;
  void AddRefInternal() const;
  void ReleaseInternal();
  void AddRefWeakRef() const;
  void ReleaseWeakRef();
  inline void AddRef() const {
    if (IsRefCounted()) {
      if (IsWeakRef())
        AddRefWeakRef();
      else
        AddRefInternal();
    }
  }
  inline void Release() {
    if (IsRefCounted()) {
      if (IsWeakRef())
        ReleaseWeakRef();
      else
        ReleaseInternal();
    }
  }
private:
  inline void SetKind(KindType v) {
    Flags = (Flags & ~kindMask) | (static_cast<UInt32>(v));
  }
private:
  // src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Value.h:1587 (verbatim union)
  union Extra {
    Extra() : pWeakProxy(0) {}
    Extra(WeakProxy* v) : pWeakProxy(v) {}
    WeakProxy* pWeakProxy;
  };
  // src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Value.h:1596 (verbatim union)
  union V1U {
    bool VBool;
    SInt32 VInt;
    UInt32 VUInt;
    ASStringNode* VStr;
    Object* VObj;
    Class* VClass;
    Instances::Function* VFunct;
    const ThunkInfo* VThunk;
    Instances::ThunkFunction* VThunkFunct;
    Instances::fl::Namespace* VNs;
    InstanceTraits::Traits* ITr;
    ClassTraits::Traits* CTr;
  };
  // src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Value.h:1613 (verbatim union)
  union V2U {
    Object* VObj;
    const Traits* pTraits;
  };
  struct VStruct {
    V1U _1;
    V2U _2;
  };
  // src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Value.h:1631 (verbatim union)
  union VU {
  public:
    VU() {}
    VU(bool v) { VS._1.VBool = v; }
    VU(SInt32 v) { VS._1.VInt = v; }
    VU(UInt32 v) { VS._1.VUInt = v; }
    VU(float v) { VNumber = v; }
    VU(Number v) { VNumber = v; }
    VU(ASStringNode* v) { VS._1.VStr = v; }
    VU(Object* v) { VS._1.VObj = v; }
    VU(Class* v) { VS._1.VClass = v; }
    VU(Instances::Function* v) { VS._1.VFunct = v; }
    VU(const ThunkInfo& v) { VS._1.VThunk = &v; }
    VU(Instances::ThunkFunction* v) { VS._1.VThunkFunct = v; }
    VU(Instances::fl::Namespace* v) { VS._1.VNs = v; }
    VU(InstanceTraits::Traits& tr) { VS._1.ITr = &tr; }
    VU(ClassTraits::Traits& tr) { VS._1.CTr = &tr; }
    VU(Object* p, const ThunkInfo& f) {
      VS._2.VObj = p;
      VS._1.VThunk = &f;
    }
    VU(Object* p, SInt32 v) {
      VS._2.VObj = p;
      VS._1.VInt = v;
    }
    VU(SInt32 v, const Traits& tr) {
      VS._2.pTraits = &tr;
      VS._1.VInt = v;
    }
  public:
    operator bool&() { return VS._1.VBool; }
    operator bool() const { return VS._1.VBool; }
    operator SInt32&() { return VS._1.VInt; }
    operator SInt32() const { return VS._1.VInt; }
    operator UInt32&() { return VS._1.VUInt; }
    operator UInt32() const { return VS._1.VUInt; }
    operator UPInt() const { return VS._1.VUInt; }
    operator Number&() { return VNumber; }
    operator Number() const { return VNumber; }
    operator ASStringNode*() const { return VS._1.VStr; }
    operator Object*() const { return VS._1.VObj; }
    operator Class*() const { return VS._1.VClass; }
    operator Instances::Function*() const { return VS._1.VFunct; }
    operator const ThunkInfo&() const { return *VS._1.VThunk; }
    operator Instances::ThunkFunction*() const { return VS._1.VThunkFunct; }
    operator Instances::fl::Namespace*() const { return VS._1.VNs; }
    Instances::Function* GetFunct() const { return VS._1.VFunct; }
    const ThunkInfo& GetThunkFunct() const { return *VS._1.VThunk; }
    const Traits& GetTraits() const { return *VS._2.pTraits; }
  public:
    double  VNumber;
    VStruct VS;
  };
private:
  UInt32  Flags;
  Extra   Bonus;
  VU      value;
};
template <int Stat> class RefCountCollector;
typedef ArrayDH<Value>  ValueArrayDH;
typedef ValueArrayDH    ScopeStackType;
typedef ArrayLH<Instances::fl::GlobalObject*> TGlobalObjects;
bool IsQNameObject(const Value& v);
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
class AbsoluteIndex { };
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem> class RefCountBaseGC : public NewOverrideBase<Stat> {
  friend class Value;
  template <typename T> friend class SPtr;
public:
  typedef class RefCountCollector<Stat> Collector;
  typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild );
private:
  enum { Mask_State = 0x7, Shift_State = 28, Flag_ToBeFinalized = 0x400000, Mask_RefCount = 0x3fffff };
  enum States { State_InUse = 0 };
  // src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_GC.h:132 (verbatim unions)
  union {
    mutable Collector*            _pRCC;
    mutable UPInt                 pRCCRaw;
  };
  union {
    mutable const RefCountBaseGC* pNext;
    mutable const RefCountBaseGC* pNextRoot;
  };
  union {
    mutable const RefCountBaseGC* pPrev;
    mutable const RefCountBaseGC* pPrevRoot;
  };
  mutable UInt32                    RefCount;
  void Increment() const { ++RefCount; }
  unsigned Decrement() const { return ((--RefCount) & Mask_RefCount); }
private:
  virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
  bool IsRefCntZero() const { return (RefCount & Mask_RefCount) == 0; }
  void SetState(States c) const {
    RefCount = (RefCount & ~(Mask_State << Shift_State)) |
          (((UInt32)c & Mask_State) << Shift_State);
  }
  void ReleaseInternal() const;
private:
  void AddRef() const {
    Increment();
    SetState(State_InUse);
    RefCount &= ~Flag_ToBeFinalized;
  }
private:
  void Release() const;
};
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_GC.h:578, RefCountBaseGC::Release
template <int Stat> inline void RefCountBaseGC<Stat>::Release() const {
  if (IsRefCntZero())
    return;
  Decrement();
  ReleaseInternal();
}
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class WeakProxy : public NewOverrideBase<Mem_Stat> {
public:
  void AddRef() const { ++RefCount; }
  void Release() const {
    if (--RefCount == 0)
      delete this;
  }
private:
  mutable int      RefCount;
};
class GASRefCountBase : public GASRefCountBaseType { };
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc {
enum MultinameKindBits { MN_NS_Multi = 0x2, MN_NameLate = 0x4, MN_Attr = 0x8 };
enum MultinameKind { MN_QName = 0 };
}}}}
namespace Scaleform { namespace GFx { namespace AS3 {
  class VMAbcFile;
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc {
  typedef ArrayLH_POD<UPInt, StatMV_VM_AbcFile_Mem>  TOpCode;
typedef const TOpCode::ValueType*   TOpCodeVTP;
}}}}
namespace Scaleform { namespace GFx { namespace AS3 {
class VTable;
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Slot.h:50, SlotInfo
// src: PC_PDB_2019 (SF_AS3_NAME_IN_SLOTINFO off in AS3_Slot.h:26; size 0x28, no Name member)
class SlotInfo {
public:
  enum ValTarget {
    valGet,
    valExecute,
  };
public:
  CheckResult GetSlotValueUnsafe(VM& vm, Value& value, const Value& _this, const VTable* vt, ValTarget vtt = valGet) const;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
class Multiname {
public:
  Multiname(Instances::fl::Namespace& ns, const Value& name = Value::GetUndefined());
public:
  Abc::MultinameKind GetKind() const { return Kind; }
  void SetAttr(bool flag = true) {
    Kind = static_cast<Abc::MultinameKind>((Kind & ~Abc::MN_Attr) | (-static_cast<int>(flag) & Abc::MN_Attr));
  }
protected:
  void SetRTNameUnsafe(const Value& nameVal);
private:
  void SetFromQName(const Value& nameVal);
  void PostProcessName(const bool fromQName);
private:
  void setKind(Abc::MultinameKind kind) { Kind = kind; }
private:
  Abc::MultinameKind Kind;
  SPtr<GASRefCountBase> Obj;
  Value Name;
};
class PropRef {
public:
  PropRef()
  : pSI(0)
  , SlotIndex(0) { }
public:
  operator bool() const { return IsFound(); }
  bool IsFound() const {
    return !(
      This.IsUndefined() ||
      (IsAsValue() && GetAsValue() == 0) ||
      (IsAsObject() && GetAsObject() == 0)
      );
  }
  bool IsAsValue() const { return ((UPInt)pValue & ValueFlagMask) != 0; }
  bool IsAsObject() const { return ((UPInt)pValue & ObjectFlagMask) != 0; }
  Value* GetAsValue() const { return reinterpret_cast<Value*>((UPInt)pValue & ~ValueFlagMask); }
  Object* GetAsObject() const { return reinterpret_cast<Object*>((UPInt)pValue & ~ObjectFlagMask); }
  CheckResult GetSlotValueUnsafe(VM& vm, Value& value, SlotInfo::ValTarget vtt = SlotInfo::valGet) const;
private:
  enum {SlotInfoFlagMask = 0, ValueFlagMask = 1U, ObjectFlagMask = 2U};
private:
  // src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.h:390 (verbatim union)
  union {
    const SlotInfo* pSI;
    Value*          pValue;
    Object*         pObject;
  };
  UPInt   SlotIndex;
  Value   This;
};
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.h:406, BuiltinTraitsType
// src: PC_PDB_2019 (Traits_ByteArray and Traits_Vector_{int,uint,double,String} absent; Traits_QName = 12)
enum BuiltinTraitsType { Traits_QName = 12 };
enum FindPropAttr {
  FindGet,
  FindSet,
  FindCall,
};
class Object : public GASRefCountBase {
public:
  struct DynAttrsKey { struct HashFunctor { }; };
  typedef HashLH<DynAttrsKey, Value, DynAttrsKey::HashFunctor> DynAttrsType;
public:
  Traits& GetTraits() { return *pTraits; }
public:
  void FindProperty(PropRef& result, const Multiname& mn, FindPropAttr attr = FindGet);
protected:
  struct UserDataHolder : public NewOverrideBase<StatMV_VM_Instance_Mem> { };
private:
  SPtr<Traits>    pTraits;
  DynAttrsType    DynAttrs;
  UserDataHolder* pUserDataHolder;
};
inline void Value::AddRefObject() const {
  if (value.VS._1.VObj)
    value.VS._1.VObj->AddRef();
}
inline void Value::AddRefClosure() const {
  if (value.VS._2.VObj)
    value.VS._2.VObj->AddRef();
}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
class ASStringNodePtrHashFunc { };
class Slots {
public:
  typedef HashUncachedLH<Ptr<ASStringNode>, UInt32, ASStringNodePtrHashFunc, StatMV_VM_SlotInfoHash_Mem> SetType;
private:
  struct Pair { };
  typedef ArrayLH<Pair, StatMV_VM_SlotInfo_Mem> VArrayType;
  UPInt           FirstOwnSlotNum;
  const Slots*    Parent;
  VArrayType      VArray;
  SetType         Set;
};
class Traits : public GASRefCountBase, public Slots {
public:
  BuiltinTraitsType GetTraitsType() const { return TraitsType; }
public:
  bool IsInstanceTraits() const { return (Flags & IsClassMask) == 0; }
protected:
  AbsoluteIndex       FirstOwnSlotInd;
  UPInt               FixedValueSlotNumber;
private:
  enum { IsClassOffset = 5 };
  enum { IsClassMask = 1 << IsClassOffset };
  unsigned            MemSize;
  mutable SPInt       Flags;
  BuiltinTraitsType   TraitsType;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
class Instance : public AS3::Object { };
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances { namespace fl {
  class Object : public Instance { };
}}
}}}
namespace Scaleform {
namespace GFx {
namespace AS3 {
class Stage;
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances { namespace fl {
  class Namespace : public GASRefCountBase { };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
class FlashUI {
public:
  enum StateType {sError, sBreakpoint, sPreStep, sStep};
public:
  virtual ~FlashUI() ;
protected:
  StateType State;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
class VSBase {
public:
  typedef Value ValueType;
protected:
  ValueType*  pCurrent;
  ValueType*  pStack;
};
class ValueStack : public VSBase {
public:
  struct Page { };
private:
  Page*   pCurrentPage;
  Page*   pReserved;
};
class VRFBase {
public:
  typedef Value ValueType;
protected:
  UInt16      ReservedNum;
  ValueType*  pRF;
};
class ValueRegisterFile : public VRFBase {
public:
  struct Page { };
private:
  UInt16      MaxReservedPageSize;
  Page*       pCurrentPage;
  Page*       pReserved;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
typedef ValueRegisterFile RegistersType;
class CallFrame : public NewOverrideBase<StatMV_VM_CallFrame_Mem> {
private:
  bool                        DiscardResult;
  UPInt                       ScopeStackBaseInd;
  mutable Abc::TOpCodeVTP     CP;
  RegistersType*              pRegisterFile;
  MemoryHeap*                 pHeap;
  VMAbcFile*                  pFile;
  Abc::MbiInd                 MBIIndex;
  const ScopeStackType*       pSavedScope;
  const Traits*               OriginationTraits;
  ScopeStackType*             pScopeStack;
  Value*                      PrevInitialStackPos;
  SPtr<Instances::fl::Namespace>  DefXMLNamespace;
  Value*                          PrevFirstStackPos;
  Value                           Invoker;
};
class XMLSupport : public GASRefCountBase { };
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_VM.h:1033, VM
// src: PC_PDB_2019 (no TraitsByteArray, AliasClass, or ClassAlias members)
class VM : public NewOverrideBase<StatMV_VM_VM_Mem> {
public:
  virtual ~VM();
public:
  typedef ValueStack OpStackType;
  typedef ArrayPagedCC<CallFrame, 6, 64, StatMV_VM_VM_Mem> CallStackType;
public:
  bool IsException() const { return HandleException; }
  void OutputAndIgnoreException();
public:
  Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace; }
private:
	void ExecuteInternalUnsafe(const Value& func, const Value& _this, Value& result, unsigned argc, const Value* argv, bool result_on_stack = false);
public:
  inline void ExecuteUnsafe(const Value& func, const Value& _this,
            Value& result, unsigned argc, const Value* argv) {
    ExecuteInternalUnsafe(func, _this, result, argc, argv);
  }
private:
  class GCGuard { };
private:
  bool                Initialized;
  AS3::StringManager& StringManagerRef;
  GCGuard             GC;
  FlashUI&            UI;
  int                 InInitializer;
  MemoryHeap* const   MHeap;
  SPtr<XMLSupport>    XMLSupport_;
  OpStackType         OpStack;
  RegistersType       RegisterFile;
  ScopeStackType      ScopeStack;
  bool                HandleException;
  Value               ExceptionObj;
  TGlobalObjects      GlobalObjects;
  CallStackType       CallStack;
  SPtr<VMAppDomain> SystemDomain;
  SPtr<VMAppDomain> CurrentDomain;
  SPtr<Instances::fl::Namespace>          PublicNamespace;
};
}}}
namespace Scaleform {
namespace GFx {
namespace AS3 {
class MemoryContextImpl : public MemoryContext { };
class ASVM : public VM { };
class EventChains { };
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_MovieRoot.h:411, MovieRoot
// src: PC_PDB_2019 (no MovieDefImpl::ReleaseNotifier base)
class MovieRoot :   public ASMovieRootBase,
          public FlashUI,
          public KeyboardState::IListener {
protected:
  struct MemContextPtr : public Ptr<MemoryContextImpl> { };
  MemContextPtr       MemContext;
  AutoPtr<ASVM>       pAVM;
public:
  enum ActionLevel { AL_Total = 7 };
  Value                   ExternalIntfRetVal;
protected:
  unsigned                NumAdvancesSinceCollection;
  ASStringHash<Value>*    pInvokeAliases;
public:
  struct ActionEntry : public NewOverrideBase<StatMV_ActionScript_Mem> { };
protected:
  struct ActionQueueEntry {
    ActionEntry*    pActionRoot;
    ActionEntry*    pInsertEntry;
    ActionEntry*    pLastEntry;
  };
  struct ActionQueueType {
    ActionQueueEntry    Entries[AL_Total];
    int                 ModId;
    ActionEntry*        pFreeEntry;
    unsigned            FreeEntriesCount;
    MemoryHeap*         pHeap;
  };
  ActionQueueType                 ActionQueue;
  EventChains                     mEventChains;
  Ptr<Stage>                      pStage;
  StringManager                   BuiltinsMgr;
public:
  inline AS3::StringManager* GetStringManager() { return &BuiltinsMgr; }
  void                GFxValue2ASValue(const GFx::Value& gfxVal, Value* pdestVal);
  void                ASValue2GFxValue(const Value& value, GFx::Value* pdestVal) const;
  ASVM*               GetAVM() const { return pAVM.GetPtr(); }
};
}}}
namespace Scaleform { namespace GFx {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_GFxValueImpl.cpp:458, Value::ObjectInterface::Invoke
bool GFx::Value::ObjectInterface::Invoke(void* pdata, GFx::Value* presult, const char* name,
                       const GFx::Value* pargs, UPInt nargs, bool isdobj) {
  (isdobj);
  AS3::MovieRoot* root = static_cast<AS3::MovieRoot*>(GetMovieImpl()->pASMovieRoot.GetPtr());
  AS3::VM*        vm   = root->GetAVM();
  AS3::Multiname  mn(vm->GetPublicNamespace(),
            root->GetStringManager()->CreateString(name));
  AS3::PropRef    prop;
  ((AS3::Object*)pdata)->FindProperty(prop, mn);
  if (!prop)
    return false;
  AS3::Value asfn;
  AS3::Value asresult;
  if (!prop.GetSlotValueUnsafe(*vm, asfn)) {
    vm->OutputAndIgnoreException();
    return false;
  }
  if (nargs) {
    Array<AS3::Value> args(static_cast<int>(nargs));
    for (UPInt i = 0; i< nargs; i++)
      root->GFxValue2ASValue(pargs[i], &args[i]);
    vm->ExecuteUnsafe(asfn, AS3::Value((AS3::Object*)pdata), asresult, static_cast<unsigned>(nargs), &args[0]);
  }
  else { vm->ExecuteUnsafe(asfn, AS3::Value((AS3::Object*)pdata), asresult, 0, 0); }
  if (vm->IsException()) {
    vm->OutputAndIgnoreException();
    return false;
  }
  if (presult)
    root->ASValue2GFxValue(asresult, presult);
  return true;
}
}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances { namespace fl {
  class QName : public Instances::fl::Object {
  public:
    const ASString& GetLocalName() const { return LocalName; }
  public:
    ASString        LocalName;
    SPtr<Namespace> Ns;
  };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.cpp:116, Value::AddRefInternal
// @f4-second-body 0x14207dae0
void Value::AddRefInternal() const {
  KindType k = GetKind();
  switch(k) {
  case kString:
    ((void)0);
    AddRefString();
    break;
  case kClass:
  case kFunction:
  case kThunkFunction:
  case kObject:
  case kNamespace:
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
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.cpp:154, Value::AddRefWeakRef
// @f4-second-body 0x14207db50
void Value::AddRefWeakRef() const { Bonus.pWeakProxy->AddRef(); }
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.cpp:160, Value::ReleaseWeakRef
// @f4-second-body 0x1420c6b30
void Value::ReleaseWeakRef() {
  Bonus.pWeakProxy->Release();
  Bonus.pWeakProxy = 0;
  value.VS._1.VObj = 0;
  value.VS._2.VObj = 0;
  SetWeakRef(false);
  SetKind(kUndefined);
}
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.cpp:174, Value::ReleaseInternal
// @f4-second-body 0x1420c6890
void Value::ReleaseInternal() {
  const Value::KindType kind = GetKind();
  switch(kind) {
  case kString:
    ((void)0);
    value.VS._1.VStr->Release();
    break;
  case kNamespace: {
      Instances::fl::Namespace* ns = value.VS._1.VNs;
      if ((UPInt)ns & 1)
        value.VS._1.VNs = (Instances::fl::Namespace*)((UPInt)ns - 1);
      else if (ns)
        ns->Release();
    }
    break;
  case kClass:
  case kFunction:
  case kThunkFunction:
  case kObject: {
      Object* obj = value.VS._1.VObj;
      if ((UPInt)obj & 1)
        value.VS._1.VObj = (Object*)((UPInt)obj - 1);
      else if (obj)
        obj->Release();
    }
    break;
  case kThunkClosure:
  case kVTableIndClosure: {
      Object* obj = value.VS._2.VObj;
      if ((UPInt)obj & 1)
        value.VS._2.VObj = (Object*)((UPInt)obj - 1);
      else if (obj)
        obj->Release();
    }
    break;
  default:
    ((void)0);
    break;
  }
}
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.cpp:471, Multiname::Multiname
// @f4-second-body 0x142061100
Multiname::Multiname(Instances::fl::Namespace& ns, const Value& name)
: Kind(Abc::MN_QName)
, Obj(&ns) { SetRTNameUnsafe(name); }
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.cpp:612, Multiname::SetFromQName
// @f4-second-body 0x1420cfcc0
void Multiname::SetFromQName(const Value& nameVal) {
  Instances::fl::QName* qn = static_cast<Instances::fl::QName*>(nameVal.GetObject());
  Name = qn->GetLocalName();
  PostProcessName(true);
  Obj = qn->Ns;
  setKind((Abc::MultinameKind)(GetKind() & ~Abc::MN_NameLate & ~Abc::MN_NS_Multi));
}
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.cpp:635, Multiname::SetRTNameUnsafe
// @f4-second-body 0x1420d1dc0
void Multiname::SetRTNameUnsafe(const Value& nameVal) {
  if (IsQNameObject(nameVal))
    SetFromQName(nameVal);
  else {
    Name.AssignUnsafe(nameVal);
    PostProcessName(false);
  }
}
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.cpp:653, Multiname::PostProcessName
// @f4-second-body 0x1420bee50
void Multiname::PostProcessName(const bool fromQName) {
  if (Name.IsString() && !fromQName) {
    const ASString name = Name.AsString();
    if (!name.IsEmpty() && name[0] == '@') {
      SetAttr();
      Name = name.Substring(1, name.GetSize());
    }
  }
}
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.cpp:1878, PropRef::GetSlotValueUnsafe
// @f4-second-body 0x1420ac830
CheckResult PropRef::GetSlotValueUnsafe(VM& vm, Value& value, SlotInfo::ValTarget vtt) const {
  bool result = true;
  switch ((UPInt)pValue & 3U) {
  case SlotInfoFlagMask:
    result = pSI->GetSlotValueUnsafe(vm, value, This, 0, vtt);
    break;
  case ValueFlagMask:
    value.AssignUnsafe(*GetAsValue());
    break;
  case ObjectFlagMask:
    value.AssignUnsafe(GetAsObject());
    break;
  default:
    break;
  }
  return result;
}
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.cpp:2146, Value::Value(Object*)
// @f4-second-body 0x142065d50
Value::Value(Object* v)
: Flags(kObject)
, value(v) {
  if (v)
    v->AddRef();
}
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.cpp:2171, Value::AssignUnsafe(Object*)
// @f4-second-body 0x142081560
void  Value::AssignUnsafe(Object* v) {
  SetKind(kObject);
  value = v;
  if (v)
    v->AddRef();
}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Value.cpp:61, Value::Value(const ASString&)
// @f4-second-body 0x142065bd0
Value::Value(const ASString& v)
: Flags(kString)
, value(v.GetNode()) {
  if (v.IsNull()) {
    value = (ASStringNode*)0;
    SetKind(kObject);
  }
  else
    AddRefString();
}
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Value.cpp:234, Value::AssignUnsafe(const Value&)
// @f4-second-body 0x142081400
void Value::AssignUnsafe(const Value& other) {
  if (&other != this) {
    SIMD::IS::PrefetchObj(&other);
    memcpy(this, &other, sizeof(Value));
    AddRef();
  }
}
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Value.cpp:246, Value::Assign(const ASString&)
// @f4-second-body 0x1420810c0
void Value::Assign(const ASString& v) {
  Release();
  if (v.IsNull()) {
    value = (ASStringNode*)0;
    SetKind(kObject);
  }
  else {
    SetKind(kString);
    value = v.GetNode();
    AddRefString();
  }
}
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Value.cpp:1572, IsQNameObject
// @f4-second-body 0x1420b5180
bool IsQNameObject(const Value& v) {
  bool result = false;
  if (v.IsObject() && v.GetObject()) {
    Traits& tr = v.GetObject()->GetTraits();
    if (tr.GetTraitsType() == Traits_QName && tr.IsInstanceTraits())
      result = true;
  }
  return result;
}
}}}
