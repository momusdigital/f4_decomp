// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_All.cpp (reduced with 9 verified byte-exact sibling bodies)
// src: PC_PDB_2019 0x1420912e0
// Note: __forceinline is Scaleform's SF_INLINE (Kernel/SF_Types.h:388) on Value(const Value&) (AS3_Value.h:298), Value::AddRef (AS3_Value.h:1510), Value::Release (AS3_Value.h:1549).
// Note: Only delta vs unmodified Scaleform GFx 4.3.28 is SF_AS3_NAME_IN_SLOTINFO off in SlotInfo (AS3_Slot.h:26, PC_PDB_2019).
// Note: 13 required same-TU .cpp sibling bodies tagged as second-body below (all byte-exact at their own addresses).
#include <xmmintrin.h>
typedef __int64 ptrdiff_t;
extern "C" int strcmp(const char* a, const char* b);
extern "C" void* memcpy(void* dst, const void* src, size_t count);
extern "C" double __cdecl Scaleform_GFx_NumberUtil_NaN(); // src: Scaleform GFx 4.3.28, GFx_ASUtils.cpp:678, NumberUtil::NaN (0x1421ae900 mislabeled POSITIVE_INFINITY)
extern "C" const unsigned char Scaleform_GFx_AS3_fl_VerifyErrorTI[]; // Scaleform::GFx::AS3::fl::VerifyErrorTI (not in symbol map)
namespace Scaleform {
typedef size_t UPInt;
typedef ptrdiff_t SPInt;
}
namespace Scaleform {
typedef unsigned char UInt8;
typedef unsigned short UInt16;
typedef long SInt32;
typedef unsigned long UInt32;
}
namespace Scaleform { typedef double Double; }
inline void* operator new (Scaleform::UPInt n, void *ptr) { return ptr; (n); }
inline void operator delete (void *ptr, void *ptr2) ;
namespace Scaleform {
enum StatBasicValues { Stat_Default_Mem = 2 };
enum StatGroup
{};
}
namespace Scaleform {
template<class T> struct ListNode { };
}
namespace Scaleform {
class SysAllocBase { };
class SysAllocPaged : public SysAllocBase { };
}
namespace Scaleform { struct AllocInfo { }; }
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
  virtual void SetLimitHandler(LimitHandler* handler) = 0;
  virtual void SetLimit(UPInt newLimit) = 0;
  virtual void AddRef() = 0;
  virtual void Release() = 0;
  virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
  virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
  virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
  virtual void Free(void* ptr) = 0;
};
}
namespace Scaleform {
class Memory {
public:
  static MemoryHeap *pGlobalHeap;
  static void __stdcall Free(void *p) { return pGlobalHeap->Free(p); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat> class NewOverrideBase {
public:
       void operator delete(void *p) { Scaleform::Memory::Free(p); }
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem> class AllocatorBaseLH { };
template<int SID = Stat_Default_Mem> class AllocatorBaseDH { };
template<class T> class ConstructorPOD { };
template<class T> class ConstructorMov {
public:
  static void Construct(void* p, const T& source) { ::new(p) T(source); }
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy { };
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase {
  typedef T ValueType;
  void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
  ValueType* Data;
  UPInt Size;
  SizePolicy Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy> { };
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy> {
  typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
  void PushBack(const ValueType& val) {
    BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
    Allocator::Construct(this->Data + this->Size - 1, val);
  }
  const MemoryHeap* pHeap;
};
template<class ArrayData> class ArrayBase {
public:
  typedef typename ArrayData::ValueType ValueType;
  UPInt GetSize() const { return Data.Size; }
  const ValueType& operator [] (UPInt index) const { return Data.Data[index]; }
  void PushBack(const ValueType& val) { Data.PushBack(val); }
protected:
  ArrayData Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> > { };
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> > { };
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> > { };
}
namespace Scaleform {
template<typename T> class ConstructorPagedMovCC : public ConstructorMov<T> { };
template<typename T, int SID> struct AllocatorPagedCC : AllocatorBaseLH<SID>, ConstructorPagedMovCC<T> {};
template<class T, int PageSh, int PtrPoolInc, class Allocator> class ArrayPagedBase : public Allocator {
public:
  typedef T ValueType;
private:
  UPInt Size;
  UPInt NumPages;
  UPInt MaxPages;
  T** Pages;
};
template<typename T, int PageSh=6, int PtrPoolInc=64, int SID=Stat_Default_Mem> class ArrayPagedCC :
  public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T, SID> > {
private:
  ValueType DefaultValue;
};
}
namespace Scaleform {
inline int __cdecl SFstrcmp(const char* dest, const char* src) { return strcmp(dest, src); }
}
namespace Scaleform {
class String {
protected:
  struct DataDesc { };
  union {
    DataDesc* pData;
    UPInt HeapTypeBits;
  };
};
}
namespace Scaleform {
template<class C> class FixedSizeHash { };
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
     class Container = HashSet<HashNode, typename HashNode::NodeHashF,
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
namespace Scaleform {
class RefCountImplCore {
protected:
  int RefCount;
public:
   virtual ~RefCountImplCore();
};
class RefCountNTSImplCore { };
class RefCountImpl : public RefCountImplCore { };
class RefCountNTSImpl : public RefCountNTSImplCore { };
class RefCountWeakSupportImpl : public RefCountNTSImpl { };
template<class Base, int StatType> class RefCountBaseStatImpl : public Base { };
template<class C, int Stat> class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat> { };
template<class C, int Stat>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Stat> { };
template<class C> class Ptr {
protected:
  C *pObject;
public:
  inline operator C* () const { return pObject; }
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView {
 StatMV_VM = 328, StatMV_VM_VM_Mem = 329, StatMV_VM_CallFrame_Mem = 330, StatMV_VM_VTable_Mem = 331,
 StatMV_VM_SlotInfo_Mem = 332, StatMV_VM_SlotInfoHash_Mem = 333, StatMV_VM_AbcFile_Mem = 338,
 StatMV_VM_AbcConstPool_Mem = 339, StatMV_VM_VMAbcFile_Mem = 340
};
}}
namespace Scaleform { namespace GFx {
class ASStringManager;
struct ASStringNode {
  const char* pData;
  ASStringManager* pManager;
  union {
    ASStringNode* pLower;
    ASStringNode* pNextAlloc;
  };
  UInt32 RefCount;
  void AddRef() { RefCount++; }
  void Release() {
    if (--RefCount == 0)
      ReleaseNode();
  }
  void ReleaseNode();
};
struct ASStringNodeHolder {
  ASStringNodeHolder(ASStringNode* pnode = 0): pNode(pnode) {}
  ASStringNode* pNode;
};
class ASConstString : protected ASStringNodeHolder {
public:
  explicit ASConstString(ASStringNode *pnode)
  : ASStringNodeHolder(pnode) { }
};
class ASString : public ASConstString {
public:
  explicit ASString(ASStringNode *pnode)
  : ASConstString(pnode) { pNode->AddRef(); }
  ~ASString() { pNode->Release(); }
  bool operator == (const char* str) const { return SFstrcmp(pNode->pData, str) == 0; }
};
template<class Builtin_Type, unsigned Builtin_Count> class ASStringBuiltinManagerT { };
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
  typedef T ObjType;
public:
  ~SPtr() { Release(); }
public:
  ObjType* GetPtr() const { return pObject; }
  operator ObjType*() const { return pObject; }
private:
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
struct TypeInfo { };
struct ThunkInfo;
namespace Abc {
  typedef UPInt TCodeOffset;
  typedef SInt32 SInd;
  class MbiInd { };
}
}}}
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
namespace Scaleform { namespace Render {
  template <typename T> class Matrix3x4Data { };
}}
namespace Scaleform {
namespace GFx {
  typedef Scaleform::Double Double;
}}
namespace Scaleform { namespace GFx {
namespace NumberUtil { }
}}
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
  ~CheckResult() { }
public:
  operator bool() const { return Result; }
private:
  bool Result;
};
class Value {
public:
  typedef Double Number;
  enum KindType {
    kUndefined = 0,
    kBoolean,
    kInt,
    kUInt,
    kNumber,
    kThunk,
    kMethodInd,
    kVTableInd,
    kInstanceTraits,
    kClassTraits,
    kString,
    kNamespace,
    kObject,
    kClass,
    kFunction,
    kThunkFunction,
    kThunkClosure,
    kVTableIndClosure,
  };
  enum TraceNullType {NotNull, Null, NullOrNot};
public:
  __forceinline
  Value(const Value& other)
  : Flags(other.Flags)
  , Bonus(other.Bonus)
  , value(other.value) { other.AddRef(); }
  inline Value() : Flags(kUndefined) { }
  inline explicit Value(Number v)
  : Flags(kNumber)
  , value(v) { }
  explicit Value(Object* v);
  ~Value() { Release(); }
public:
  inline Value(InstanceTraits::Traits& tr, TraceNullType isNull)
    : Flags(kInstanceTraits)
    , value(tr) {
    SetTraceNullType(isNull);
    SetWith(false);
  }
  inline Value(ClassTraits::Traits& tr, TraceNullType isNull)
    : Flags(kClassTraits)
    , value(tr) {
    SetTraceNullType(isNull);
    SetWith(false);
  }
public:
  void Assign(const Value& other);
public:
  Value& operator =(const Value& other) { Assign(other); return *this; }
public:
  inline void SetWith(bool v = true) {
    Flags = (Flags & ~withMask) | (-static_cast<SInt32>(v) & withMask);
  }
  inline void SetWeakRef(bool v = true) {
    Flags = (Flags & ~weakRefMask) | (-static_cast<SInt32>(v) & weakRefMask);
  }
  inline void SetArtificialClass(bool v = true) {
    Flags = (Flags & ~artClassMask) | (-static_cast<SInt32>(v) & artClassMask);
  }
  inline void SetTraceNullType(TraceNullType v) {
    Flags = (Flags & ~valueTypeMask) | (static_cast<UInt32>(v) << valueTypeOffset);
  }
public:
  Object* GetObjectA() const { return value.VS._1.VObj; }
public:
  static const Value& GetUndefined();
public:
  bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
public:
  enum { kindMask = 0x1F, valueTypeMask = 0x60, valueTypeOffset = 5, withMask = 0x100, weakRefMask = 0x200, artClassMask = 0x400, superCallMask = 0x800 };
  inline KindType GetKind() const {
    return static_cast<KindType>(Flags & kindMask);
  }
  ASStringNode* GetStringNode() const { return value; }
  bool GetWith() const { return (Flags & withMask) != 0; }
  inline InstanceTraits::Traits& GetInstanceTraits() const {
    return *value.VS._1.ITr;
  }
  inline ClassTraits::Traits& GetClassTraits() const {
    return *value.VS._1.CTr;
  }
public:
  bool IsNull() const {
    const KindType k = GetKind();
    return (IsObject(k) || IsString(k)) && value.VS._1.VObj == 0;
  }
  static bool IsString(const KindType k) { return k == kString; }
  static bool IsUndefined(const KindType k) { return k == kUndefined; }
  bool IsUndefined() const { return IsUndefined(GetKind()); }
  static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
  bool IsObject() const { return IsObject(GetKind()); }
  static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
  bool IsRefCounted() const { return IsRefCounted(GetKind()); }
  static bool IsTraits(const KindType k) { return k == kInstanceTraits || k == kClassTraits; }
  bool IsTraits() const { return IsTraits(GetKind()); }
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
  __forceinline
  void AddRef() const {
    if (IsRefCounted()) {
      if (IsWeakRef())
        AddRefWeakRef();
      else
        AddRefInternal();
    }
  }
  __forceinline
  void Release() {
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
  union Extra {
    Extra() : pWeakProxy(0) {}
    Extra(WeakProxy* v) : pWeakProxy(v) {}
    WeakProxy* pWeakProxy;
  };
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
  union V2U {
    Object* VObj;
    const Traits* pTraits;
  };
  struct VStruct {
    V1U _1;
    V2U _2;
  };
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
    double VNumber;
    VStruct VS;
  };
private:
  UInt32 Flags;
  Extra Bonus;
  VU value;
};
template <int Stat> class RefCountCollector;
typedef ArrayDH<Value> ValueArrayDH;
typedef ValueArrayDH ScopeStackType;
typedef ArrayLH<Instances::fl::GlobalObject*> TGlobalObjects;
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
class AbsoluteIndex {
public:
  explicit AbsoluteIndex(SPInt ind)
  : Index(ind) { }
public:
  bool operator <(UPInt other) { return Index < 0 ? true : (UPInt)Index < other; }
public:
  UInt32 Get() const { return static_cast<UInt32>(Index); }
  bool IsValid() const { return Index >= 0; }
protected:
  SPInt Index;
};
class GlobalSlotIndex {
public:
	explicit GlobalSlotIndex(AbsoluteIndex ind)
		: Index(ind.Get() + 1) { }
public:
	UInt32 Get() const { return Index; }
protected:
	UInt32 Index;
};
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
  union {
    mutable Collector* _pRCC;
    mutable UPInt pRCCRaw;
  };
  union {
    mutable const RefCountBaseGC* pNext;
    mutable const RefCountBaseGC* pNextRoot;
  };
  union {
    mutable const RefCountBaseGC* pPrev;
    mutable const RefCountBaseGC* pPrevRoot;
  };
  mutable UInt32 RefCount;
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
protected:
  virtual ~RefCountBaseGC();
  virtual void Finalize_GC() ;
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
  mutable int RefCount;
};
class GASRefCountBase : public GASRefCountBaseType { };
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc {
class NamespaceInfo { };
class NamespaceSetInfo { };
enum MultinameKindBits { MN_NS_Mask = 0x3, MN_NS_Runtime = 0x1, MN_NameLate = 0x4 };
enum MultinameKind
{};
class Multiname {
public:
  SInd Ind;
  SInd NextIndex;
  SInd NameIndex;
  MultinameKind Kind;
};
class StringView { };
class ConstPool : public NewOverrideBase<StatMV_VM_AbcConstPool_Mem> {
public:
  typedef ArrayLH_POD<SInt32, StatMV_VM_AbcConstPool_Mem> IntType;
  typedef ArrayLH_POD<UInt32, StatMV_VM_AbcConstPool_Mem> UIntType;
  typedef ArrayLH<Multiname, StatMV_VM_AbcConstPool_Mem> MultinamesType;
  typedef ArrayLH<StringView, StatMV_VM_AbcConstPool_Mem> StringsType;
  typedef ArrayLH<NamespaceInfo, StatMV_VM_AbcConstPool_Mem> NamespaceType;
  typedef ArrayLH_POD<NamespaceSetInfo, StatMV_VM_AbcConstPool_Mem> NamespaceSetType;
public:
  const Multiname& GetMultiname(UPInt ind) const { return const_multiname[ind]; }
private:
  UInt32 DoubleCount;
  const UInt8* Doubles;
  IntType ConstInt;
  UIntType ConstUInt;
  StringsType ConstStr;
  NamespaceType ConstNamespace;
  NamespaceSetType const_ns_set;
  MultinamesType const_multiname;
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3 {
  class VMAbcFile;
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc {
  typedef ArrayLH_POD<UPInt, StatMV_VM_AbcFile_Mem> TOpCode;
typedef const TOpCode::ValueType* TOpCodeVTP;
class TraitInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem> {
public:
  enum Type { tClass = 4 };
public:
  Type GetType() const { return static_cast<Type>(kind & 0xF); }
private:
  UInt8 kind;
};
class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem> { };
class Code : public NewOverrideBase<StatMV_VM_AbcFile_Mem> {
public:
  enum OpCode {
 op_nop = 0x2, op_pushundefined = 0x21, op_pushnan = 0x28, op_callmethod = 0x43, op_constructprop = 0x4a,
 op_setproperty = 0x61, op_getscopeobject = 0x65, op_getouterscope = 0x67, op_initproperty = 0x68,
 op_getabsslot = 0xb6
};
};
class File : public NewOverrideBase<StatMV_VM_AbcFile_Mem>, public RefCountImpl {
public:
  const ConstPool& GetConstPool() const { return Const_Pool; }
private:
  UInt32 DataSize;
  String Source;
  UInt16 MinorVersion;
  ConstPool Const_Pool;
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3 {
class VTable;
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Slot.h, SlotInfo
// src: PC_PDB_2019 (SF_AS3_NAME_IN_SLOTINFO off in Fallout 4; no Name member)
class SlotInfo {
public:
  enum BindingType { BT_ValueArray = 1, BT_ConstChar = 10, BT_Code = 11 };
public:
  bool IsCode() const { return GetBindingType() > BT_ConstChar; }
  bool IsMethod() const { return GetBindingType() == BT_Code; }
  bool IsClass() const;
public:
  const ClassTraits::Traits* GetDataType(VM& vm) const;
  bool IsClassType() const;
public:
  BindingType GetBindingType() const { return static_cast<BindingType>(BindType); }
  SInt32 GetValueInd() const { return static_cast<SInt32>(ValueInd); }
  AbsoluteIndex GetAValueInd() const { return AbsoluteIndex(ValueInd); }
private:
  SInt32 ReadOnly:2;
  SInt32 DontEnum:2;
  SInt32 DontDelete:2;
  SInt32 Internal:2;
  SInt32 CppBinding:2;
  SInt32 BindType:5;
  SInt32 ValueInd:17;
  SPtr<const Instances::fl::Namespace> pNs;
  mutable SPtr<const ClassTraits::Traits> CTraits;
  SPtr<VMAbcFile> File;
  const Abc::TraitInfo* TI;
};
}}}
namespace Scaleform {
template<class T> class AutoPtr {
private:
  T* pObject;
  bool Owner;
};
}
namespace Scaleform { namespace GFx { namespace AS3 {
class VMFile;
class NamespaceSet : public GASRefCountBase { };
class Multiname {
public:
  Multiname(VMFile& file, const Abc::Multiname& mn);
public:
  Abc::MultinameKind GetKind() const { return Kind; }
  Abc::MultinameKindBits getNamespaceBits() const { return (Abc::MultinameKindBits)(Kind & Abc::MN_NS_Mask); }
  bool IsNameLate() const { return (GetKind() & Abc::MN_NameLate) != 0; }
  bool IsRunTime() const { return getNamespaceBits() == Abc::MN_NS_Runtime || IsNameLate(); }
public:
  const Value& GetName() const { return Name; }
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
  PropRef(Object* _this, const SlotInfo* si, UPInt index)
  : pSI(si)
  , SlotIndex(index)
  , This(_this) { }
  PropRef(const Value& _this, const SlotInfo* si, UPInt index)
  : pSI(si)
  , SlotIndex(index)
  , This(_this) { }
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
  const Value& GetThis() const { return This; }
  UPInt GetSlotIndex() const { return SlotIndex; }
  const SlotInfo* GetAsSlotInfo() const { return pSI; }
  Value* GetAsValue() const { return reinterpret_cast<Value*>((UPInt)pValue & ~ValueFlagMask); }
  Object* GetAsObject() const { return reinterpret_cast<Object*>((UPInt)pValue & ~ObjectFlagMask); }
private:
  enum {SlotInfoFlagMask = 0, ValueFlagMask = 1U, ObjectFlagMask = 2U};
private:
  union {
    const SlotInfo* pSI;
    Value* pValue;
    Object* pObject;
  };
  UPInt SlotIndex;
  Value This;
};
enum BuiltinTraitsType
{};
namespace Instances {
  namespace fl { class GlobalObjectCPP; }
}
const SlotInfo*
FindFixedSlot(VM& vm, const Traits& t, const Multiname& mn, UPInt& index, Object* obj);
class Object : public GASRefCountBase {
public:
  Traits& GetTraits() { return *pTraits; }
private:
  SPtr<Traits> pTraits;
};
inline void Value::AddRefObject() const {
  if (value.VS._1.VObj)
    value.VS._1.VObj->AddRef();
}
inline void Value::AddRefClosure() const {
  if (value.VS._2.VObj)
    value.VS._2.VObj->AddRef();
}
void FindGOProperty(PropRef& result, VM& vm, const TGlobalObjects& go, const Multiname& mn, const ClassTraits::Traits* ctr);
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
class ASStringNodePtrHashFunc { };
class Slots {
public:
  typedef SlotInfo ValueType;
  typedef HashUncachedLH<Ptr<ASStringNode>, UInt32, ASStringNodePtrHashFunc, StatMV_VM_SlotInfoHash_Mem> SetType;
public:
  ASStringNode* GetSlotNameNode(AbsoluteIndex ind) const {
    if (ind < FirstOwnSlotNum) { return Parent->GetSlotNameNode(ind); }
    return VArray[ind.Get() - FirstOwnSlotNum].Key;
  }
  ASString GetSlotName(AbsoluteIndex ind) const { return ASString(GetSlotNameNode(ind)); }
private:
  struct Pair {
    Ptr<ASStringNode> Key;
    SPInt Prev;
    ValueType Value;
  };
  typedef ArrayLH<Pair, StatMV_VM_SlotInfo_Mem> VArrayType;
  UPInt FirstOwnSlotNum;
  const Slots* Parent;
  VArrayType VArray;
  SetType Set;
};
class Traits : public GASRefCountBase, public Slots {
public:
  virtual bool IsGlobal() const;
public:
  const Traits* GetParent() const { return pParent; }
public:
  bool IsInterface() const { return (Flags & IsInterfaceMask) != 0; }
  bool IsAbcObject() const { return (Flags & IsAbcObjectMask) != 0; }
public:
  VTable& GetVT() const;
  VMAppDomain& GetAppDomain() const;
protected:
  AbsoluteIndex FirstOwnSlotInd;
  UPInt FixedValueSlotNumber;
private:
  enum { IsInterfaceOffset = 2, IsAbcObjectOffset = 4 };
  enum { IsInterfaceMask = 1 << IsInterfaceOffset, IsAbcObjectMask = 1 << IsAbcObjectOffset };
  unsigned MemSize;
  mutable SPInt Flags;
  BuiltinTraitsType TraitsType;
  VM* pVM;
  SPtr<Class> pConstructor;
  SPtr<const Traits> pParent;
  mutable AutoPtr<VTable> pVTable;
  ScopeStackType InitScope;
};
namespace ClassTraits {
  class Traits : public AS3::Traits {
  public:
    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }
    bool IsValid() const { return ITraits.GetPtr() != 0; }
  private:
    SPtr<InstanceTraits::Traits> ITraits;
  };
}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace InstanceTraits {
  class Traits : public AS3::Traits { };
  class CTraits : public Traits { };
  class RTraits : public Traits { };
}
class Instance : public AS3::Object { };
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances { namespace fl {
  class Object : public Instance { };
}}
namespace ClassTraits { namespace fl {
  class Object : public Traits { };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace InstanceTraits { class Function; }
namespace InstanceTraits {
  class Thunk : public CTraits { };
  class MethodInd : public CTraits { };
  class VTableInd : public CTraits { };
  class ThunkFunction : public CTraits { };
}
namespace ClassTraits {
  class Function : public Traits {
  public:
    InstanceTraits::Thunk& GetThunkTraits() const { return *ThunkTraits; }
    InstanceTraits::VTableInd& GetVTableTraits() const { return *VTableTraits; }
  private:
    SPtr<InstanceTraits::Thunk> ThunkTraits;
    SPtr<InstanceTraits::ThunkFunction> ThunkFunctionTraits;
    SPtr<InstanceTraits::MethodInd> MethodIndTraits;
    SPtr<InstanceTraits::VTableInd> VTableTraits;
  };
}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances { namespace fl {
  class Namespace : public GASRefCountBase { };
}}
namespace ClassTraits { namespace fl {
  class Namespace : public fl::Object { };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { class ClassClass : public Traits { }; }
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
  ValueType* pCurrent;
  ValueType* pStack;
};
class ValueStack : public VSBase {
public:
  struct Page { };
private:
  Page* pCurrentPage;
  Page* pReserved;
};
class VRFBase {
public:
  typedef Value ValueType;
protected:
  UInt16 ReservedNum;
  ValueType* pRF;
};
class ValueRegisterFile : public VRFBase {
public:
  struct Page { };
private:
  UInt16 MaxReservedPageSize;
  Page* pCurrentPage;
  Page* pReserved;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits {
  namespace fl {
    class Boolean;
    class Number;
    class int_;
    class uint;
    class String;
    class Array;
    class Catch;
    class QName;
    class Domain;
  }
  namespace fl_vec {
    class Vector;
    class Vector_int;
    class Vector_uint;
    class Vector_double;
    class Vector_String;
  }
  namespace fl_system { class ApplicationDomain; }
}
template<class C, int SID = Stat_Default_Mem> class AbcMultinameHash { };
namespace TR { class State; }
class VMFile : public GASRefCountBase {
public:
  VMAppDomain& GetAppDomain() const { return *AppDomain; }
  VM& GetVM() const { return VMRef; }
private:
  typedef HashLH<Abc::MbiInd, SPtr<InstanceTraits::Traits>, FixedSizeHash<Abc::MbiInd>, StatMV_VM_VMAbcFile_Mem> TActivationTraitsCache;
  typedef HashSetUncachedLH<Ptr<ASStringNode>, ASStringNodePtrHashFunc, ASStringNodePtrHashFunc, StatMV_VM_VMAbcFile_Mem> TASStringNodeSet;
  VM& VMRef;
  SPtr<VMAppDomain> AppDomain;
  AbcMultinameHash<SPtr<Instances::fl::Namespace>, StatMV_VM_VMAbcFile_Mem> IntNamespaces;
  ArrayLH<SPtr<NamespaceSet>, StatMV_VM_VMAbcFile_Mem> IntNamespaceSets;
  ArrayLH<SPtr<ASStringNode>, StatMV_VM_VMAbcFile_Mem> IntStrings;
  TActivationTraitsCache ActivationTraitsCache;
  ArrayLH<SPtr<ClassTraits::Traits>, StatMV_VM_VMAbcFile_Mem> LoadedClasses;
  TASStringNodeSet ASStringNodeSet;
};
class VMAbcFile : public VMFile {
public:
  const Abc::File& GetAbcFile() const { return *File; }
private:
  Ptr<Abc::File> File;
};
typedef ValueRegisterFile RegistersType;
class CallFrame : public NewOverrideBase<StatMV_VM_CallFrame_Mem> {
public:
  const ScopeStackType& GetSavedScope() const { return *pSavedScope; }
  const Traits& GetOriginationTraits() const { return *OriginationTraits; }
  VMAbcFile& GetFile() const { return *pFile; }
private:
  bool DiscardResult;
  UPInt ScopeStackBaseInd;
  mutable Abc::TOpCodeVTP CP;
  RegistersType* pRegisterFile;
  MemoryHeap* pHeap;
  VMAbcFile* pFile;
  Abc::MbiInd MBIIndex;
  const ScopeStackType* pSavedScope;
  const Traits* OriginationTraits;
  ScopeStackType* pScopeStack;
  Value* PrevInitialStackPos;
  SPtr<Instances::fl::Namespace> DefXMLNamespace;
  Value* PrevFirstStackPos;
  Value Invoker;
};
class XMLSupport : public GASRefCountBase { };
namespace InstanceTraits {
  namespace fl { class GlobalObject; }
}
class VM : public NewOverrideBase<StatMV_VM_VM_Mem> {
  friend class Tracer;
  friend class TR::State;
public:
  virtual ~VM();
public:
  enum ErrorID { eClassNotFoundError = 1014 };
public:
  class Error {
  public:
    Error(VM::ErrorID id, VM& vm);
  private:
    VM::ErrorID ID;
    ASString Message;
  };
public:
  typedef ValueStack OpStackType;
  typedef ArrayPagedCC<CallFrame, 6, 64, StatMV_VM_VM_Mem> CallStackType;
public:
  Traits& GetValueTraits(const Value& v) const;
public:
  const TGlobalObjects& GetGlobalObjects() const { return GlobalObjects; }
public:
  const ClassTraits::ClassClass& GetClassTraitsClassClass() const { return *TraitsClassClass; }
  ClassTraits::fl::Object& GetClassTraitsObject() const { return *TraitsObject; }
  const ClassTraits::fl::Namespace& GetClassTraitsNamespace() const { return *TraitsNamespace; }
  const ClassTraits::Function& GetClassTraitsFunction() const { return *TraitsFunction; }
  const ClassTraits::fl::Boolean& GetClassTraitsBoolean() const { return *TraitsBoolean; }
  InstanceTraits::Traits& GetITraitsBoolean() const;
  const ClassTraits::fl::Number& GetClassTraitsNumber() const { return *TraitsNumber; }
  InstanceTraits::Traits& GetITraitsNumber() const;
  const ClassTraits::fl::int_& GetClassTraitsSInt() const { return *TraitsInt; }
  InstanceTraits::Traits& GetITraitsSInt() const;
  const ClassTraits::fl::uint& GetClassTraitsUInt() const { return *TraitsUint; }
  InstanceTraits::Traits& GetITraitsUInt() const;
  const ClassTraits::fl::String& GetClassTraitsString() const { return *TraitsString; }
  InstanceTraits::Traits& GetITraitsVoid() const { return *TraitsVoid; }
private:
  InstanceTraits::Traits& GetFunctReturnType(const Value& value, VMAppDomain& appDomain);
public:
  void ThrowVerifyError(const Error& e);
private:
  void ThrowErrorInternal(const Error& e, const TypeInfo& ti);
public:
  Instances::fl::GlobalObjectCPP& GetGlobalObjectCPP() { return *GlobalObject; }
private:
  class GCGuard { };
private:
  bool Initialized;
  AS3::StringManager& StringManagerRef;
  GCGuard GC;
  FlashUI& UI;
  int InInitializer;
  MemoryHeap* const MHeap;
  SPtr<XMLSupport> XMLSupport_;
  OpStackType OpStack;
  RegistersType RegisterFile;
  ScopeStackType ScopeStack;
  bool HandleException;
  Value ExceptionObj;
  TGlobalObjects GlobalObjects;
  CallStackType CallStack;
  SPtr<VMAppDomain> SystemDomain;
  SPtr<VMAppDomain> CurrentDomain;
  SPtr<Instances::fl::Namespace> PublicNamespace;
  SPtr<Instances::fl::Namespace> AS3Namespace;
  SPtr<Instances::fl::Namespace> VectorNamespace;
  SPtr<Instances::fl::Namespace> ProxyNamespace;
  SPtr<Instances::fl::Namespace> XMLNamespace;
  SPtr<ClassTraits::ClassClass> TraitsClassClass;
  SPtr<ClassTraits::fl::Object> TraitsObject;
  SPtr<ClassTraits::fl::Namespace> TraitsNamespace;
  SPtr<ClassTraits::Function> TraitsFunction;
  SPtr<ClassTraits::fl::Boolean> TraitsBoolean;
  SPtr<ClassTraits::fl::Number> TraitsNumber;
  SPtr<ClassTraits::fl::int_> TraitsInt;
  SPtr<ClassTraits::fl::uint> TraitsUint;
  SPtr<ClassTraits::fl::String> TraitsString;
  SPtr<ClassTraits::fl::Array> TraitsArray;
  SPtr<ClassTraits::fl::QName> TraitsQName;
  SPtr<ClassTraits::fl::Catch> TraitsCatch;
  SPtr<ClassTraits::fl_vec::Vector> TraitsVector;
  SPtr<ClassTraits::fl_vec::Vector_int> TraitsVector_int;
  SPtr<ClassTraits::fl_vec::Vector_uint> TraitsVector_uint;
  SPtr<ClassTraits::fl_vec::Vector_double> TraitsVector_Number;
  SPtr<ClassTraits::fl_vec::Vector_String> TraitsVector_String;
  SPtr<ClassTraits::fl_system::ApplicationDomain> TraitsApplicationDomain;
  SPtr<ClassTraits::fl::Domain> TraitsDomain;
  SPtr<InstanceTraits::Traits> TraitsNull;
  SPtr<InstanceTraits::Traits> TraitsVoid;
  SPtr<InstanceTraits::Function> NoFunctionTraits;
  SPtr<Instances::fl::Namespace> DefXMLNamespace;
  SPtr<InstanceTraits::fl::GlobalObject> TraitaGlobalObject;
  SPtr<Instances::fl::GlobalObjectCPP> GlobalObject;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace TR {
  class State : public NewOverrideBase<Stat_Default_Mem> {
    friend class AS3::Tracer;
  public:
    enum ScopeType {stScopeStack, stStoredScope, stGlobalObject};
  public:
    void PushOp(const Value& v) { OpStack.PushBack(v); }
  public:
    Tracer& GetTracer() const { return *pTracer; }
    ValueArrayDH& GetScopeStack() { return ScopeStack; }
  private:
    InstanceTraits::Traits& GetFunctType(const Value& value) const;
    Value::TraceNullType CanBeNull(const InstanceTraits::Traits& tr) const;
    CheckResult GetPropertyType(const Traits& obj_traits, const SlotInfo& si, Value& type ) const;
  private:
    VMAbcFile& GetFile() const;
    VM& GetVM() const;
  private:
    const Traits* GetValueTraits(const Value& v) const;
    const ScopeStackType& GetSavedScope() const;
    void FindProp(PropRef& result, const Multiname& mn, ScopeType& stype, UPInt& scope_index);
  private:
    Tracer* pTracer;
    Abc::TCodeOffset BCP;
    Abc::TCodeOffset OpcodeCP;
    ValueArrayDH Registers;
    ValueArrayDH OpStack;
    ValueArrayDH ScopeStack;
  };
}
class Tracer : FlashUI {
public:
  VMAbcFile& GetFile() const { return CF.GetFile(); }
  const ScopeStackType& GetSavedScope() const { return CF.GetSavedScope(); }
  const Traits& GetOriginationTraits() const { return CF.GetOriginationTraits(); }
  const Abc::File& GetAbcFile() const { return GetFile().GetAbcFile(); }
  VM& GetVM() const { return GetFile().GetVM(); }
  const Traits* GetValueTraits(const Value& v, const bool super_tr = false) const;
private:
  static bool IsOrigPropSetter(Abc::Code::OpCode opcode) {
    using namespace Abc;
    return opcode == Code::op_setproperty || opcode == Code::op_initproperty;
  }
private:
  bool EmitFindProperty(TR::State& st, const int mn_index, bool get_prop = false, const Abc::Code::OpCode consumer = Abc::Code::op_nop );
  bool EmitGetClassTraits(TR::State& st, AS3::Multiname as3_mn, bool objOnStack = false, bool altered = false);
  void EmitGetAbsSlot(TR::State& st, const UPInt index );
  bool EmitGetAbsObject(TR::State& st, const Value& value, bool objOnStack );
  bool EmitGetSlot(TR::State& st, const Value& value, const UPInt index, bool objOnStack = false);
  void EmitGetOuterScope(TR::State& st, const UPInt index);
private:
  InstanceTraits::Traits& GetNumberType() const { return GetVM().GetITraitsNumber(); }
  InstanceTraits::Traits& GetSIntType() const { return GetVM().GetITraitsSInt(); }
  InstanceTraits::Traits& GetUIntType() const { return GetVM().GetITraitsUInt(); }
  InstanceTraits::Traits& GetBooleanType() const { return GetVM().GetITraitsBoolean(); }
  InstanceTraits::Traits& GetVoidType() const { return GetVM().GetITraitsVoid(); }
public:
  bool IsNumericType(const Traits* tr) const;
  bool IsNotNullableType(const InstanceTraits::Traits* tr) const;
  Value::TraceNullType CanBeNull(const InstanceTraits::Traits& tr) const {
    return IsNotNullableType(&tr) ? Value::NotNull : Value::NullOrNot;
  }
private:
  void PushNewOpCode(Abc::Code::OpCode opcode);
  void PushNewOpCode(Abc::Code::OpCode opcode, UPInt arg1);
  void PushNewOpCode(Abc::Code::OpCode opcode, UPInt arg1, UPInt arg2);
private:
  bool Done;
  MemoryHeap* Heap;
  const CallFrame& CF;
};
namespace TR {
  inline const ScopeStackType& State::GetSavedScope() const {
    return GetTracer().GetSavedScope();
  }
  inline VMAbcFile& State::GetFile() const {
    return GetTracer().GetFile();
  }
  inline VM& State::GetVM() const {
    return GetTracer().GetVM();
  }
  inline Value::TraceNullType State::CanBeNull(const InstanceTraits::Traits& tr) const {
    return GetTracer().CanBeNull(tr);
  }
}
}}}
namespace Scaleform {
struct MemPoolImmediateFree { };
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP { };
}
namespace Scaleform { namespace GFx { namespace AS3 {
class VTable : public NewOverrideBase<StatMV_VM_VTable_Mem> {
public:
  const Value& GetRaw(AbsoluteIndex ind) const { return VTMethods[ind.Get()]; }
  Value GetValue(AbsoluteIndex ind) const;
private:
  typedef ArrayLH<Value, StatMV_VM_VTable_Mem> MethodsT;
  Traits* pTraits;
  MethodsT VTMethods;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances { namespace fl {
  class GlobalObject : public Instances::fl::Object { };
  class GlobalObjectScript : public GlobalObject { };
  class GlobalObjectCPP : public GlobalObject { };
}}
}}}
namespace Scaleform { namespace Render {
namespace ContextImpl { class Context; }
  using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry { };
class Context { };
}}}
namespace Scaleform { namespace GFx {
template<class Derived> class LogBase { };
}}
namespace Scaleform { namespace GFx { namespace AS3 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Value.cpp, Value::AddRefInternal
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
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Value.cpp, Value::AddRefWeakRef
// @f4-second-body 0x14207db50
void Value::AddRefWeakRef() const { Bonus.pWeakProxy->AddRef(); }
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Value.cpp, Value::ReleaseWeakRef
// @f4-second-body 0x1420c6b30
void Value::ReleaseWeakRef() {
  Bonus.pWeakProxy->Release();
  Bonus.pWeakProxy = 0;
  value.VS._1.VObj = 0;
  value.VS._2.VObj = 0;
  SetWeakRef(false);
  SetKind(kUndefined);
}
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Value.cpp, Value::ReleaseInternal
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
const ClassTraits::Traits*
FindClassTraits(VM& vm, const Multiname& mn, VMAppDomain& appDomain);
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Value.cpp, Value::Value(Object*)
// @f4-second-body 0x142065d50
Value::Value(Object* v)
: Flags(kObject)
, value(v) {
  if (v)
    v->AddRef();
}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Slot.cpp:166, SlotInfo::IsClass
// @f4-second-body 0x1420b3200
bool SlotInfo::IsClass() const {
  using namespace Abc;
  return BindType == BT_ValueArray || (TI && (TI->GetType() == TraitInfo::tClass));
}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace InstanceTraits {
  class UserDefined : public RTraits {
  public:
    Instances::fl::GlobalObjectScript& GetScript() const;
  };
}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl {
  class int_ : public fl::Object { };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl {
  class uint : public fl::Object { };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl {
  class Number : public fl::Object { };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl {
  class Boolean : public fl::Object { };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl {
  class String : public fl::Object { };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace TR {
  // src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Tracer.cpp:294, TR::State::GetPropertyType
  // @f4-second-body 0x1420aa6c0
  CheckResult State::GetPropertyType(const Traits& obj_traits, const SlotInfo& si, Value& type ) const {
    if (si.IsCode() && si.GetAValueInd().IsValid()) {
      if (si.GetBindingType() == SlotInfo::BT_Code) {
        InstanceTraits::Traits& tr = GetFunctType(obj_traits.GetVT().GetValue(si.GetAValueInd()));
        type = Value(tr, CanBeNull(tr) );
      }
      else {
        InstanceTraits::Traits& tr = GetVM().GetFunctReturnType(obj_traits.GetVT().GetRaw(si.GetAValueInd()), GetFile().GetAppDomain());
        type = Value(tr, CanBeNull(tr) );
      }
      return true;
    }
    VM& vm = GetVM();
    const ClassTraits::Traits* ctr = si.GetDataType(vm);
    if (ctr == 0) {
      vm.ThrowVerifyError(VM::Error(VM::eClassNotFoundError, vm
        ));
      return false;
    }
    if (si.IsClass() || si.IsClassType())
      type = Value(const_cast<ClassTraits::Traits&>(*ctr), Value::NotNull );
    else {
      InstanceTraits::Traits& itr = ctr->GetInstanceTraits();
      type = Value(itr, CanBeNull(itr) );
    }
    return true;
  }
  // src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Tracer.cpp:689, TR::State::FindProp
  // @f4-second-body 0x14209b7a0
  void State::FindProp(PropRef& result, const Multiname& mn, ScopeType& stype, UPInt& scope_index) {
    if (mn.IsRunTime() || mn.IsNameLate())
      return;
    VM& vm = GetVM();
    UPInt slot_index = 0;
    {
      for (UPInt i = GetScopeStack().GetSize(); i > 0; --i) {
        scope_index = i - 1;
        const Value& v = GetScopeStack()[scope_index];
        const Traits* tr = GetValueTraits(v);
        if (v.GetWith())
          return;
        if (tr && !tr->IsGlobal()) {
          const SlotInfo* si = FindFixedSlot(vm, *tr, mn, slot_index, 0);
          if (si) {
            stype = stScopeStack;
            result = PropRef(v, si, slot_index);
            return;
          }
        }
      }
    }
    {
      const ValueArrayDH& ss = GetSavedScope();
      for (UPInt i = ss.GetSize(); i > 0 ; --i) {
        scope_index = i - 1;
        const Value& v = ss[scope_index];
        const Traits& tr = vm.GetValueTraits(v);
        if (v.GetWith())
          return;
        const SlotInfo* si = FindFixedSlot(vm, tr, mn, slot_index, 0);
        if (si) {
          stype = stStoredScope;
          result = PropRef(v, si, slot_index);
          return;
        }
      }
    }
    if (!mn.GetName().IsTraits()) {
      const ClassTraits::Traits* ctr = FindClassTraits(vm, mn, GetFile().GetAppDomain());
      if (ctr) {
        if (ctr->IsValid()) {
          InstanceTraits::Traits& itr = ctr->GetInstanceTraits();
          AS3::Object* obj = 0;
          if (itr.IsAbcObject()) {
            InstanceTraits::UserDefined& ud = static_cast<InstanceTraits::UserDefined&>(itr);
            obj = &ud.GetScript();
          }
          else
            obj = &vm.GetGlobalObjectCPP();
          UPInt slot_index = 0;
          const SlotInfo* si = AS3::FindFixedSlot(vm, obj->GetTraits(), mn, slot_index, obj);
          if (si) {
            result = PropRef(obj, si, slot_index);
            stype = stGlobalObject;
            return;
          }
          else
            ((void)0);
        }
        else
          ((void)0);
      }
      FindGOProperty(result, vm, vm.GetGlobalObjects(), mn, ctr);
      if (result) {
        stype = stGlobalObject;
        return;
      }
    }
  }
}
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Tracer.cpp:7280, Tracer::EmitFindProperty
bool Tracer::EmitFindProperty(TR::State& st, const int mn_index, bool get_prop, const Abc::Code::OpCode consumer ) {
  using namespace Abc;
  using namespace TR;
  (consumer);
  const Abc::Multiname& mn = GetAbcFile().GetConstPool().GetMultiname(mn_index);
  AS3::Multiname as3_mn(GetFile(), mn);
  UPInt scope_ind = 0;
  State::ScopeType stype;
  if (as3_mn.IsRunTime() || as3_mn.IsNameLate())
    return false;
  PropRef prop;
  st.FindProp(prop, as3_mn, stype, scope_ind);
  if (prop) {
    if (prop.IsAsValue())
      return false;
    const UPInt slot_ind = prop.GetSlotIndex();
    const SlotInfo* si = prop.GetAsSlotInfo();
    bool alteredBehaviour = (!IsOrigPropSetter(consumer) && si->IsClass());
    const Traits* tr = GetValueTraits(prop.GetThis());
    switch (stype) {
    case State::stScopeStack:
    case State::stStoredScope:
      if (alteredBehaviour && EmitGetClassTraits(st, as3_mn, false, alteredBehaviour))
        return true;
      if (EmitGetAbsObject(st, prop.GetThis(), false)) { } else if (stype == State::stScopeStack) {
        PushNewOpCode(Code::op_getscopeobject, scope_ind);
      } else if (!EmitGetAbsObject(st, prop.GetThis(), false)) { EmitGetOuterScope(st, scope_ind); }
      if (!get_prop && consumer == Code::op_constructprop) {
        get_prop = true;
        alteredBehaviour = true;
      }
      if (get_prop) {
        if (si->IsCode()) {
          if (si->GetAValueInd().IsValid() && !tr->IsInterface()) {
            if (si->IsMethod()) {
              EmitGetAbsSlot(st, slot_ind);
              InstanceTraits::Traits& itr = st.GetFunctType(tr->GetVT().GetValue(si->GetAValueInd()));
              st.PushOp(Value(itr, CanBeNull(itr)));
            }
            else {
              const Code::OpCode opcode = Code::op_callmethod;
              PushNewOpCode(opcode, si->GetValueInd(), 0);
              InstanceTraits::Traits& itr = GetVM().GetFunctReturnType(tr->GetVT().GetValue(si->GetAValueInd()), tr->GetAppDomain());
              st.PushOp(Value(itr, CanBeNull(itr) ));
            }
            return true;
          }
        }
        EmitGetAbsSlot(st, slot_ind);
        {
          Value type;
          if (!st.GetPropertyType(*tr, *si, type ))
            return false;
          if (alteredBehaviour)
            type.SetArtificialClass();
          st.PushOp(type);
        }
      }
      else
        st.PushOp(prop.GetThis());
      return true;
    case State::stGlobalObject:
      if (alteredBehaviour && EmitGetClassTraits(st, as3_mn, false, alteredBehaviour))
        return true;
      if (get_prop) {
        if (!si->IsCode()) {
          const Value& _this = prop.GetThis();
          if (_this.IsObject() && _this.GetObjectA() == &GetVM().GetGlobalObjectCPP()) {
            const ASString name = tr->GetSlotName(AbsoluteIndex(slot_ind));
            enum en{nothing, undef, nan};
            en e = nothing;
            if (name == "undefined")
              e = undef;
            else if (name == "NaN")
              e = nan;
            if (e != nothing) {
              PushNewOpCode(e == undef ? Code::op_pushundefined : Code::op_pushnan);
              st.PushOp(e == undef ? Value::GetUndefined() : Value(::Scaleform_GFx_NumberUtil_NaN()));
              return true;
            }
          }
          if (EmitGetAbsObject(st, prop.GetThis(), false)) {
            {
              Value type;
              if (!st.GetPropertyType(*GetValueTraits(prop.GetThis()), *si, type ))
                return false;
              if (alteredBehaviour)
                type.SetArtificialClass();
              st.PushOp(type);
            }
            EmitGetAbsSlot(st, slot_ind);
            return true;
          }
        }
      }
      else {
        const Value& value = prop.GetThis();
        const bool rc = EmitGetSlot(st, value, slot_ind);
        if (rc) { st.PushOp(value); }
        return rc;
      }
      break;
    }
  }
  else if (get_prop) {
    if (EmitGetClassTraits(st, as3_mn))
      return true;
  }
  return false;
}
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Tracer.cpp:7577, Tracer::EmitGetAbsSlot
// Q14: inline on verbatim 4-line SDK .cpp helper fully inlined into target (no standalone VA in game)
inline void Tracer::EmitGetAbsSlot(TR::State& st, const UPInt index ) {
  using namespace Abc;
  (st);
  const GlobalSlotIndex gsind = GlobalSlotIndex(AbsoluteIndex(index));
  PushNewOpCode(Code::op_getabsslot, gsind.Get());
}
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Tracer.cpp:8868, Tracer::EmitGetOuterScope
// Q14: inline on verbatim 3-line SDK .cpp helper fully inlined into target (no standalone VA in game)
inline void Tracer::EmitGetOuterScope(TR::State& st, const UPInt index) {
  using namespace Abc;
  (st);
  PushNewOpCode(Code::op_getouterscope, index);
}
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Tracer.cpp:9015, Tracer::GetValueTraits
// @f4-second-body 0x1420ae730
const Traits* Tracer::GetValueTraits(const Value& v, const bool super_tr) const {
  const Traits* result = 0;
  if (super_tr)
    result = &GetOriginationTraits();
  if (result == 0) {
    switch (v.GetKind()) {
    case Value::kUndefined:
			result = &GetVoidType();
      break;
    case Value::kInstanceTraits:
      result = &v.GetInstanceTraits();
      break;
    case Value::kClassTraits:
      result = &v.GetClassTraits();
      break;
    default:
      result = &GetVM().GetValueTraits(v);
    }
    if (result && result == &GetVM().GetClassTraitsClassClass())
      result = &GetVM().GetClassTraitsObject();
  }
  if (super_tr && result)
    result = result->GetParent();
  return result;
}
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Tracer.cpp:9164, Tracer::IsNumericType
// @f4-second-body 0x1420b4720
bool Tracer::IsNumericType(const Traits* tr) const {
  return tr == &GetSIntType() ||
      tr == &GetUIntType() ||
      tr == &GetNumberType();
}
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Tracer.cpp:9179, Tracer::IsNotNullableType
// @f4-second-body 0x1420b43d0
bool Tracer::IsNotNullableType(const InstanceTraits::Traits* tr) const {
  return IsNumericType(tr) || tr == &GetBooleanType();
}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Value.cpp:223, Value::Assign
// @f4-second-body 0x142080fd0
void Value::Assign(const Value& other) {
  if (&other != this) {
    Release();
    SIMD::IS::PrefetchObj(&other);
    memcpy(this, &other, sizeof(Value));
    AddRef();
  }
}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace fl { }
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_VM.cpp:4913, VM::GetValueTraits
// @f4-second-body 0x1420ae7f0
Traits& VM::GetValueTraits(const Value& v) const {
  switch (v.GetKind()) {
  case Value::kUndefined:
    break;
  case Value::kBoolean:
    return GetClassTraitsBoolean().GetInstanceTraits();
  case Value::kInt:
    return GetClassTraitsSInt().GetInstanceTraits();
  case Value::kUInt:
    return GetClassTraitsUInt().GetInstanceTraits();
  case Value::kNumber:
    return GetClassTraitsNumber().GetInstanceTraits();
  case Value::kString:
    if (v.GetStringNode())
      return GetClassTraitsString().GetInstanceTraits();
    else
      return GetClassTraitsObject().GetInstanceTraits();
  case Value::kNamespace:
    return GetClassTraitsNamespace().GetInstanceTraits();
  case Value::kFunction:
  case Value::kObject:
  case Value::kClass:
  case Value::kThunkFunction:
    if (v.IsNull())
      return GetClassTraitsObject().GetInstanceTraits();
    else
      return v.GetObjectA()->GetTraits();
  case Value::kThunk:
  case Value::kThunkClosure:
    return GetClassTraitsFunction().GetThunkTraits();
  case Value::kVTableInd:
  case Value::kVTableIndClosure:
    return GetClassTraitsFunction().GetVTableTraits();
  case Value::kInstanceTraits:
    return v.GetInstanceTraits();
  case Value::kClassTraits:
    return v.GetClassTraits();
  case Value::kMethodInd:
    break;
  }
  return GetITraitsVoid();
}
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_VM.cpp:5683, VM::GetITraitsBoolean
// Q14: inline on verbatim 1-line SDK .cpp getter (fully inlined; exact match at 0x1420a70c0, shifted in symbol map)
inline InstanceTraits::Traits& VM::GetITraitsBoolean() const { return GetClassTraitsBoolean().GetInstanceTraits(); }
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_VM.cpp:5694, VM::GetITraitsNumber
// Q14: inline on verbatim 1-line SDK .cpp getter (fully inlined; exact match at 0x1420a7120, shifted in symbol map)
inline InstanceTraits::Traits& VM::GetITraitsNumber() const { return GetClassTraitsNumber().GetInstanceTraits(); }
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_VM.cpp:5704, VM::GetITraitsSInt
// Q14: inline on verbatim 1-line SDK .cpp getter (fully inlined; exact match at 0x1420a7140, shifted in symbol map)
inline InstanceTraits::Traits& VM::GetITraitsSInt() const { return GetClassTraitsSInt().GetInstanceTraits(); }
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_VM.cpp:5714, VM::GetITraitsUInt
// Q14: inline on verbatim 1-line SDK .cpp getter (fully inlined; exact match at 0x1420a7160, shifted in symbol map)
inline InstanceTraits::Traits& VM::GetITraitsUInt() const { return GetClassTraitsUInt().GetInstanceTraits(); }
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_VM.cpp:5869, VM::ThrowVerifyError
// Q14: inline on verbatim 1-line SDK .cpp helper (fully inlined; no standalone VA in game)
inline void VM::ThrowVerifyError(const Error& e) {
  ThrowErrorInternal(e, *reinterpret_cast<const TypeInfo*>(::Scaleform_GFx_AS3_fl_VerifyErrorTI));
}
}}}
