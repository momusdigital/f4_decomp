// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142091f30
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
  typedef double  Double;
}
inline void*   operator new        (Scaleform::UPInt n, void *ptr)   { return ptr; (n); }
inline void    operator delete     (void *ptr, void *ptr2)           ;
namespace Scaleform {
enum StatBasicValues {
  StatGroup_Default              = 0,
  StatGroup_Core                 = 16,
  Stat_Mem                       = StatGroup_Default + 1,
  Stat_Default_Mem               = Stat_Mem + 1,
  StatHeap_Start                 =  StatGroup_Core,
  Stat_MaxId         = 64 << 6,
  Stat_EntryCount    = 512,
  HeapId_Default     = 1
};
enum StatGroup {
  StatGroup_Renderer             = 1 << 6,
  StatGroup_RenderGen            = 2 << 6,
  StatGroup_GFxFontCache         = 3 << 6,
  StatGroup_GFxMovieData         = 4 << 6,
  StatGroup_GFxMovieView         = 5 << 6,
  StatGroup_GFxRenderCache       = 6 << 6,
  StatGroup_GFxPlayer            = 7 << 6,
  StatGroup_GFxIME               = 8 << 6,
  StatGroup_GFxAmp               = 9 << 6,
  Stat_Image_Mem = Stat_Default_Mem + 1,
  Stat_String_Mem,
  Stat_Debug_Mem,
    Stat_DebugHUD_Mem,
    Stat_DebugTracker_Mem,
    Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode {
};
}
namespace Scaleform {
class SysAllocBase {
};
class SysAllocPaged : public SysAllocBase {
};
}
namespace Scaleform {
struct AllocInfo {
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap> {
public:
  struct HeapDesc {
  };
  struct LimitHandler {
  };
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
  static MemoryHeap *Scaleform_Memory_pGlobalHeap;
  static void         __stdcall Free(void *p)                    { return Scaleform_Memory_pGlobalHeap->Free(p); }
};
struct MemAddressStub { };
template<int Stat>
class NewOverrideBase {
public:
       void operator delete(void *p) { ; Scaleform::Memory::Free((p)); }
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH {
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH {
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH {
};
template<class T>
class ConstructorPOD {
};
template<class T>
class ConstructorMov {
public:
  static void Construct(void* p, const T& source) {
    ::new(p) T(source);
  }
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy {
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase {
  typedef T                                           ValueType;
  void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
  ValueType*  Data;
  UPInt       Size;
  SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy> {
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy> {
  typedef ArrayDataBase<T, Allocator, SizePolicy>     BaseType;
  void PushBack(const ValueType& val) {
    BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
    Allocator::Construct(this->Data + this->Size - 1, val);
  }
  const MemoryHeap* pHeap;
};
template<class ArrayData> class ArrayBase {
public:
  typedef typename ArrayData::ValueType       ValueType;
  void    PushBack(const ValueType& val) {
    Data.PushBack(val);
  }
protected:
  ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> > {
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> > {
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> > {
};
}
namespace Scaleform {
template<typename T>
class ConstructorPagedMovCC : public ConstructorMov<T> {
};
template<typename T, int SID> struct AllocatorPagedCC : AllocatorBaseLH<SID>, ConstructorPagedMovCC<T> {};
template<class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator {
public:
  typedef T                                                   ValueType;
private:
  UPInt Size;
  UPInt NumPages;
  UPInt MaxPages;
  T**   Pages;
};
template<typename T, int PageSh=6, int PtrPoolInc=64, int SID=Stat_Default_Mem>
class ArrayPagedCC :
  public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T, SID> > {
private:
  ValueType DefaultValue;
};
}
namespace Scaleform {
template<class C>
class FixedSizeHash {
};
template<class C, class HashF>
class HashsetEntry {
};
template<class C, class HashF>
class HashsetCachedEntry {
};
template<class C, class HashF = FixedSizeHash<C>,
     class AltHashF = HashF,
     class Allocator = AllocatorGH<C>,
     class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase {
public:
  template<class CRef>
  void Set(void* pmemAddr, const CRef& key);
};
template<class C, class HashF = FixedSizeHash<C>,
     class AltHashF = HashF,
     class Allocator = AllocatorGH<C>,
     class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry> {
public:
  typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> BaseType;
  template<class CRef>
  void Set(const CRef& key) {
    BaseType::Set(this, key);
  }
};
template<class C, class HashF = FixedSizeHash<C>,
     class AltHashF = HashF,
     int SID = Stat_Default_Mem,
     class Entry = HashsetCachedEntry<C, HashF> >
class HashSetLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, Entry> {
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem >
class HashSetUncachedLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, HashsetEntry<C, HashF> > {
};
template<class C, class U, class HashF>
struct HashNode {
  struct NodeHashF {
  };
  struct NodeAltHashF {
  };
};
template<class C, class HashF>
class HashsetNodeEntry {
};
template<class C, class HashF>
class HashsetCachedNodeEntry {
};
template<class C, class U,
     class HashF = FixedSizeHash<C>,
     class Allocator = AllocatorGH<C>,
     class HashNode = Scaleform::HashNode<C,U,HashF>,
     class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
     class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
       typename HashNode::NodeAltHashF, Allocator,
       Entry> >
class Hash {
};
template<class C, class U,
     class HashF = FixedSizeHash<C>,
     int SID = Stat_Default_Mem,
     class HashNode = Scaleform::HashNode<C,U,HashF>,
     class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
  : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry> {
};
template<class C, class U, class HashF = FixedSizeHash<C>, int StatId = Stat_Default_Mem>
class HashUncachedLH
  : public HashLH<C, U, HashF, StatId, HashNode<C,U,HashF>,
          HashsetNodeEntry<HashNode<C,U,HashF>, typename HashNode<C,U,HashF>::NodeHashF> > {
};
}
namespace Scaleform {
class RefCountImplCore {
};
class RefCountNTSImplCore {
};
class RefCountImpl : public RefCountImplCore {
};
class RefCountNTSImpl : public RefCountNTSImplCore {
};
class RefCountWeakSupportImpl : public RefCountNTSImpl {
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base {
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat> {
};
template<class C, int Stat>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Stat> {
};
template<class C>
class Ptr {
protected:
  C   *pObject;
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView {
  StatMV_Default = StatGroup_GFxMovieView,
  StatMV_Mem,
   StatMV_MovieClip_Mem,
   StatMV_ActionScript_Mem,
     StatMV_ASString_Mem,
   StatMV_Text_Mem,
   StatMV_XML_Mem,
   StatMV_Other_Mem,
   StatMV_VM,
    StatMV_VM_VM_Mem,
    StatMV_VM_CallFrame_Mem,
    StatMV_VM_VTable_Mem,
    StatMV_VM_SlotInfo_Mem,
      StatMV_VM_SlotInfoHash_Mem,
    StatMV_VM_CTraits_Mem,
    StatMV_VM_Class_Mem,
    StatMV_VM_ITraits_Mem,
    StatMV_VM_Instance_Mem,
    StatMV_VM_AbcFile_Mem,
    StatMV_VM_AbcConstPool_Mem,
    StatMV_VM_VMAbcFile_Mem,
    StatMV_VM_Tracer_Mem,
  StatMV_Tks,
   StatMV_Advance_Tks,
    StatMV_Action_Tks,
     StatMV_Seek_Tks,
    StatMV_Timeline_Tks,
    StatMV_Input_Tks,
      StatMV_Mouse_Tks,
   StatMV_ScriptCommunication_Tks,
    StatMV_GetVariable_Tks,
    StatMV_SetVariable_Tks,
    StatMV_Invoke_Tks,
     StatMV_InvokeAction_Tks,
   StatMV_Display_Tks,
    StatMV_FontThrash_Tks,
    StatMV_GradientGen_Tks,
    StatMV_FontMiss_Tks,
  StatMV_Counters,
   StatMV_Invoke_Cnt,
   StatMV_MCAdvance_Cnt,
   StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace GFx {
class   ASStringManager;
struct ASStringNode {
  const char*         pData;
  ASStringManager*    pManager;
  union {
    ASStringNode*   pLower;
  };
  UInt32              RefCount;
  void    AddRef() {
    RefCount++;
  }
  void    Release();
};
struct ASStringNodeHolder {
};
class ASConstString : protected ASStringNodeHolder {
};
template<class Builtin_Type, unsigned Builtin_Count>
class ASStringBuiltinManagerT {
};
}}
namespace Scaleform { namespace GFx { namespace AS3 {
enum BuiltinType {
  AS3Builtin_empty_,
  AS3Builtin_undefined,
  AS3Builtin_null,
  AS3Builtin_void,
  AS3Builtin_true,
  AS3Builtin_false,
  AS3Builtin_boolean,
  AS3Builtin_number,
  AS3Builtin_string,
  AS3Builtin_function,
  AS3Builtin_object,
  AS3Builtin_xml,
  AS3Builtin_unknown,
  AS3Builtin_hitArea,
  AS3Builtin_comma,
  AS3Builtin_zero,
  AS3Builtin_NaN,
  AS3Builtin_Infinity,
  AS3Builtin_minusInfinity_,
  AS3Builtin_objPrefix,
  AS3Builtin_squareBracketClose,
  AS3Builtin_namespace,
  AS3Builtin_global,
  AS3Builtin_length,
  AS3Builtin_toString,
  AS3Builtin_valueOf,
  AS3Builtin_Class,
  AS3Builtin_Date,
  AS3Builtin_activate,
  AS3Builtin_added,
  AS3Builtin_addedToStage,
  AS3Builtin_removed,
  AS3Builtin_removedFromStage,
  AS3Builtin_deactivate,
  AS3Builtin_enterFrame,
  AS3Builtin_frameConstructed,
  AS3Builtin_exitFrame,
  AS3Builtin_timer,
  AS3Builtin_timerComplete,
  AS3Builtin_complete,
  AS3Builtin_progress,
  AS3Builtin_socketData,
  AS3Builtin_open,
  AS3Builtin_init,
  AS3Builtin_render,
	AS3Builtin_resize,
  AS3Builtin_mouseCursorChange,
  AS3Builtin_click,
  AS3Builtin_doubleClick,
  AS3Builtin_mouseDown,
  AS3Builtin_mouseMove,
  AS3Builtin_mouseOut,
  AS3Builtin_mouseOver,
  AS3Builtin_mouseUp,
  AS3Builtin_mouseWheel,
  AS3Builtin_rollOut,
  AS3Builtin_rollOver,
  AS3Builtin_keyDown,
  AS3Builtin_keyUp,
  AS3Builtin_gamePadAnalogChange,
  AS3Builtin_update,
	AS3Builtin_status,
  AS3Builtin_textInput,
  AS3Builtin_change,
  AS3Builtin_scroll,
  AS3BuiltinConst_Count_
};
class StringManager
  : public ASStringBuiltinManagerT<BuiltinType, AS3BuiltinConst_Count_> {
};
}}}
namespace Scaleform {
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3 {
class Object;
class Class;
class VM;
class VMAppDomain;
template <typename T>
class SPtr {
public:
  typedef T       ObjType;
public:
  ObjType*  GetPtr() const {
    return pObject;
  }
  operator ObjType*() const {
    return pObject;
  }
private:
  mutable ObjType* pObject;
};
namespace ClassTraits {
  class Traits;
}
struct ThunkInfo;
namespace Abc {
  typedef UPInt TCodeOffset;
  class MbiInd {
  };
}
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
namespace InstanceTraits {
  class Traits;
}
class Value {
public:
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
  enum ObjectTag {otInvalid = -1, otObject = 0, otClass = 2, otFunction = 4, otNamespace = 6, ObjectTagMask = 0x06};
public:
  inline
  Value(const Value& other)
  : Flags(other.Flags)
  , Bonus(other.Bonus)
  , value(other.value) {
    other.AddRef();
  }
  explicit Value(Object* v);
  explicit Value(Class* v);
  ~Value() {
    Release();
  }
public:
  inline
  Value(ClassTraits::Traits& tr, TraceNullType isNull)
    : Flags(kClassTraits)
    , value(tr) {
    SetTraceNullType(isNull);
    SetWith(false);
  }
public:
  inline
  void SetWith(bool v = true) {
    Flags = (Flags & ~withMask) | (-static_cast<SInt32>(v) & withMask);
  }
  inline
  void SetWeakRef(bool v = true) {
    Flags = (Flags & ~weakRefMask) | (-static_cast<SInt32>(v) & weakRefMask);
  }
  inline
  void SetArtificialClass(bool v = true) {
    Flags = (Flags & ~artClassMask) | (-static_cast<SInt32>(v) & artClassMask);
  }
  inline
  void SetTraceNullType(TraceNullType v) {
    Flags = (Flags & ~valueTypeMask) | (static_cast<UInt32>(v) << valueTypeOffset);
  }
public:
  Object* GetObjectA() const {
    return value.VS._1.VObj;
  }
public:
  bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
public:
  enum { kindMask = 0x1F, valueTypeMask = 0x60, valueTypeOffset = 5, withMask = 0x100, weakRefMask = 0x200, artClassMask = 0x400, superCallMask = 0x800 };
  inline
  KindType GetKind() const {
    return static_cast<KindType>(Flags & kindMask);
  }
  ObjectTag GetObjectTag() const;
  ASStringNode* GetStringNode() const {
    return value;
  }
  inline
  InstanceTraits::Traits& GetInstanceTraits() const {
    return *value.VS._1.ITr;
  }
  inline
  ClassTraits::Traits& GetClassTraits() const {
    return *value.VS._1.CTr;
  }
public:
  bool IsNull() const {
    const KindType k = GetKind();
    return (IsObject(k) || IsString(k)) && value.VS._1.VObj == 0;
  }
  static bool IsString(const KindType k) { return k == kString; }
  static bool IsClass(const KindType k) { return k == kClass; }
  bool IsClass() const { return IsClass(GetKind()); }
  static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
  static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
  bool IsRefCounted() const { return IsRefCounted(GetKind()); }
private:
  inline
  void AddRefString() const {
    value.VS._1.VStr->AddRef();
  }
  void AddRefObject() const;
  void AddRefClosure() const;
  void AddRefInternal() const;
  void ReleaseInternal();
  void AddRefWeakRef() const;
  void ReleaseWeakRef();
  inline
  void AddRef() const {
    if (IsRefCounted()) {
      if (IsWeakRef())
        AddRefWeakRef();
      else
        AddRefInternal();
    }
  }
  inline
  void Release() {
    if (IsRefCounted()) {
      if (IsWeakRef())
        ReleaseWeakRef();
      else
        ReleaseInternal();
    }
  }
private:
  inline
  void SetKind(KindType v) {
    Flags = (Flags & ~kindMask) | (static_cast<UInt32>(v));
  }
private:
  union Extra {
    Extra() : pWeakProxy(0) {}
    WeakProxy* pWeakProxy;
  };
  union V1U {
    ASStringNode* VStr;
    Object* VObj;
    Class* VClass;
    const ThunkInfo* VThunk;
    Instances::fl::Namespace* VNs;
    InstanceTraits::Traits* ITr;
    ClassTraits::Traits* CTr;
  };
  union V2U {
    Object* VObj;
  };
  struct VStruct {
    V1U _1;
    V2U _2;
  };
  union VU {
  public:
    VU(Object* v) { VS._1.VObj = v; }
    VU(ClassTraits::Traits& tr) { VS._1.CTr = &tr; }
  public:
    operator ASStringNode*() const { return VS._1.VStr; }
  public:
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
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
class AbsoluteIndex {
public:
  explicit AbsoluteIndex(SPInt ind)
  : Index(ind) {
  }
public:
  UInt32 Get() const {
    return static_cast<UInt32>(Index);
  }
protected:
  SPInt Index;
};
class GlobalSlotIndex {
public:
	explicit GlobalSlotIndex(AbsoluteIndex ind)
		: Index(ind.Get() + 1) {
	}
public:
	UInt32 Get() const {
		return Index;
	}
protected:
	UInt32 Index;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat> {
  friend class Value;
public:
  typedef class RefCountCollector<Stat> Collector;
  typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild );
private:
  enum {
    Flag_InRootList     = 0x80000000u,
    Mask_State          = 0x7,
    Shift_State         = 28,
    Flag_DeleteLast     = 0x8000000,
    Flag_HasWeakRef     = 0x4000000,
    Flag_HasFinalize    = 0x2000000,
    Flag_InList         = 0x1000000,
    Flag_DelayedRelease = 0x0800000,
    Flag_ToBeFinalized  = 0x0400000,
    Mask_RefCount       = 0x03FFFFF
  };
  enum States {
    State_InUse     = 0,
    State_InCycle   = 1,
    State_Garbage   = 2,
    State_Root      = 3,
    State_Removed   = 4,
    State_TempInUse = 5
  };
  union {
    mutable Collector*            _pRCC;
  };
  union {
  };
  union {
    mutable const RefCountBaseGC* pPrev;
  };
  mutable UInt32                    RefCount;
  void Increment() const {
    ++RefCount;
  }
  unsigned Decrement() const {
    return ((--RefCount) & Mask_RefCount);
  }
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
// src: Scaleform GFx 4.3.28 Src/Kernel/SF_RefCount.h
template <int Stat>
inline
void RefCountBaseGC<Stat>::Release() const {
  if (IsRefCntZero())
    return;
  Decrement();
  ReleaseInternal();
}
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class WeakProxy : public NewOverrideBase<Mem_Stat> {
public:
  void AddRef() const {
    ++RefCount;
  }
  void Release() const {
    if (--RefCount == 0)
      delete this;
  }
private:
  mutable int      RefCount;
};
class GASRefCountBase : public GASRefCountBaseType {
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc {
  typedef ArrayLH_POD<UPInt, StatMV_VM_AbcFile_Mem>  TOpCode;
typedef const TOpCode::ValueType*   TOpCodeVTP;
class File;
class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem> {
};
class Code : public NewOverrideBase<StatMV_VM_AbcFile_Mem> {
public:
  enum OpCode {
    op_nop = 0x02,
    op_throw = 0x03,
    op_getsuper = 0x04,
    op_setsuper = 0x05,
    op_dxns = 0x06,
    op_dxnslate = 0x07,
    op_kill = 0x08,
    op_label = 0x09,
    op_inclocal_ti = 0x0A,
    op_declocal_ti = 0x0B,
    op_ifnlt = 0x0C,
    op_ifnle = 0x0D,
    op_ifngt = 0x0E,
    op_ifnge = 0x0F,
    op_jump = 0x10,
    op_iftrue = 0x11,
    op_iffalse = 0x12,
    op_ifeq = 0x13,
    op_ifne = 0x14,
    op_iflt = 0x15,
    op_ifle = 0x16,
    op_ifgt = 0x17,
    op_ifge = 0x18,
    op_ifstricteq = 0x19,
    op_ifstrictne = 0x1A,
    op_lookupswitch = 0x1B,
    op_pushwith = 0x1C,
    op_popscope = 0x1D,
    op_nextname = 0x1E,
    op_hasnext = 0x1F,
    op_pushnull = 0x20,
    op_pushundefined = 0x21,
    op_not_tb = 0x22,
    op_nextvalue = 0x23,
    op_pushbyte = 0x24,
    op_pushshort = 0x25,
    op_pushtrue = 0x26,
    op_pushfalse = 0x27,
    op_pushnan = 0x28,
    op_pop = 0x29,
    op_dup = 0x2A,
    op_swap = 0x2B,
    op_pushstring = 0x2C,
    op_pushint = 0x2D,
    op_pushuint = 0x2E,
    op_pushdouble = 0x2F,
    op_pushscope = 0x30,
    op_pushnamespace = 0x31,
    op_hasnext2 = 0x32,
    op_iftrue_tb = 0x33,
    op_iffalse_tb = 0x34,
    op_increment_tu = 0x35,
    op_decrement_tu = 0x36,
    op_inclocal_tu = 0x37,
    op_declocal_tu = 0x38,
    op_lf64 = 0x39,
    op_si8 = 0x3A,
    op_si16 = 0x3B,
    op_si32 = 0x3C,
    op_sf32 = 0x3D,
    op_sf64 = 0x3E,
    op_negate_ti = 0x3F,
    op_newfunction = 0x40,
    op_call = 0x41,
    op_construct = 0x42,
    op_callmethod = 0x43,
    op_callstatic = 0x44,
    op_callsuper = 0x45,
    op_callproperty = 0x46,
    op_returnvoid = 0x47,
    op_returnvalue = 0x48,
    op_constructsuper = 0x49,
    op_constructprop = 0x4A,
    op_callproplex = 0x4C,
    op_callsupervoid = 0x4E,
    op_callpropvoid = 0x4F,
    op_sxi1 = 0x50,
    op_sxi8 = 0x51,
    op_sxi16 = 0x52,
    op_applytype = 0x53,
    op_negate_td = 0x54,
    op_newobject = 0x55,
    op_newarray = 0x56,
    op_newactivation = 0x57,
    op_newclass = 0x58,
    op_getdescendants = 0x59,
    op_newcatch = 0x5A,
    op_findpropstrict = 0x5D,
    op_findproperty = 0x5E,
    op_getlex = 0x60,
    op_setproperty = 0x61,
    op_getlocal = 0x62,
    op_setlocal = 0x63,
    op_getglobalscope = 0x64,
    op_getscopeobject = 0x65,
    op_getproperty = 0x66,
    op_getouterscope = 0x67,
    op_initproperty = 0x68,
    op_dup_nrc = 0x69,
    op_deleteproperty = 0x6A,
    op_pop_nrc = 0x6B,
    op_getslot = 0x6C,
    op_setslot = 0x6D,
    op_getglobalslot = 0x6E,
    op_setglobalslot = 0x6F,
    op_convert_s = 0x70,
    op_esc_xelem = 0x71,
    op_esc_xattr = 0x72,
    op_convert_i = 0x73,
    op_convert_u = 0x74,
    op_convert_d = 0x75,
    op_convert_b = 0x76,
    op_convert_o = 0x77,
    op_checkfilter = 0x78,
    op_add_ti = 0x79,
    op_subtract_ti = 0x7A,
    op_multiply_ti = 0x7B,
    op_add_td = 0x7C,
    op_subtract_td = 0x7D,
    op_multiply_td = 0x7E,
    op_divide_td = 0x7F,
    op_coerce = 0x80,
    op_coerce_a = 0x82,
    op_coerce_s = 0x85,
    op_astype = 0x86,
    op_astypelate = 0x87,
    op_ifnlt_ti = 0x8A,
    op_ifnle_ti = 0x8B,
    op_ifngt_ti = 0x8C,
    op_ifnge_ti = 0x8D,
    op_ifeq_ti = 0x8E,
    op_ifge_ti = 0x8F,
    op_negate = 0x90,
    op_increment = 0x91,
    op_inclocal = 0x92,
    op_decrement = 0x93,
    op_declocal = 0x94,
    op_typeof = 0x95,
    op_not = 0x96,
    op_bitnot = 0x97,
    op_increment_ti = 0x98,
    op_decrement_ti = 0x99,
    op_add_d = 0x9B,
    op_ifgt_ti = 0x9C,
    op_ifle_ti = 0x9D,
    op_iflt_ti = 0x9E,
    op_ifne_ti = 0x9F,
    op_add = 0xA0,
    op_subtract = 0xA1,
    op_multiply = 0xA2,
    op_divide = 0xA3,
    op_modulo = 0xA4,
    op_lshift = 0xA5,
    op_rshift = 0xA6,
    op_urshift = 0xA7,
    op_bitand = 0xA8,
    op_bitor = 0xA9,
    op_bitxor = 0xAA,
    op_equals = 0xAB,
    op_strictequals = 0xAC,
    op_lessthan = 0xAD,
    op_lessequals = 0xAE,
    op_greaterthan = 0xAF,
    op_greaterequals = 0xB0,
    op_instanceof = 0xB1,
    op_istype = 0xB2,
    op_istypelate = 0xB3,
    op_in = 0xB4,
    op_getabsobject = 0xB5,
    op_getabsslot = 0xB6,
    op_setabsslot = 0xB7,
    op_initabsslot = 0xB8,
    op_callsupermethod = 0xB9,
    op_callgetter = 0xBA,
    op_callsupergetter = 0xBB,
    op_ifgt_td = 0xBC,
    op_ifle_td = 0xBD,
    op_iflt_td = 0xBE,
    op_ifne_td = 0xBF,
    op_increment_i = 0xC0,
    op_decrement_i = 0xC1,
    op_inclocal_i = 0xC2,
    op_declocal_i = 0xC3,
    op_negate_i = 0xC4,
    op_add_i = 0xC5,
    op_subtract_i = 0xC6,
    op_multiply_i = 0xC7,
    op_ifnlt_td = 0xC8,
    op_ifnle_td = 0xC9,
    op_ifngt_td = 0xCA,
    op_ifnge_td = 0xCB,
    op_ifeq_td = 0xCC,
    op_ifge_td = 0xCD,
    op_callobject = 0xCE,
    op_getlocal0 = 0xD0,
    op_getlocal1 = 0xD1,
    op_getlocal2 = 0xD2,
    op_getlocal3 = 0xD3,
    op_setlocal0 = 0xD4,
    op_setlocal1 = 0xD5,
    op_setlocal2 = 0xD6,
    op_setlocal3 = 0xD7,
    op_debug = 0xEF,
    op_debugline = 0xF0,
    op_debugfile = 0xF1,
    op_0xF2 = 0xF2,
  };
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3 {
class VTable;
class SlotInfo {
};
}}}
namespace Scaleform {
template<class T> class AutoPtr {
private:
  T*   pObject;
  bool Owner;
};
}
namespace Scaleform { namespace GFx { namespace AS3 {
class NamespaceSet : public GASRefCountBase {
};
class Multiname {
private:
  Value Name;
};
enum BuiltinTraitsType {
  Traits_Unknown,
  Traits_Boolean,
  Traits_SInt,
  Traits_UInt,
  Traits_Number,
  Traits_String,
  Traits_Namespace,
  Traits_Array,
  Traits_ByteArray,
  Traits_Date,
  Traits_Function,
  Traits_Dictionary,
  Traits_Vector_int,
  Traits_Vector_uint,
  Traits_Vector_double,
  Traits_Vector_String,
  Traits_Vector_object,
  Traits_QName,
  Traits_XML,
  Traits_XMLList,
  Traits_Activation,
  Traits_Catch,
  Traits_DisplayObject_Begin,
  Traits_DisplayObject = Traits_DisplayObject_Begin,
  Traits_InteractiveObject,
  Traits_Shape,
  Traits_MorphShape,
  Traits_AVM1Movie,
  Traits_Bitmap,
  Traits_SimpleButton,
  Traits_DisplayObjectContainer,
  Traits_Sprite,
  Traits_MovieClip,
  Traits_Stage,
  Traits_Loader,
  Traits_DisplayObject_End
};
namespace Instances {
  namespace fl {
    class GlobalObjectCPP;
  }
}
const SlotInfo*
FindFixedSlot(VM& vm, const Traits& t, const Multiname& mn, UPInt& index, Object* obj);
class Object : public GASRefCountBase {
public:
  Traits& GetTraits() {
    return *pTraits;
  }
private:
  SPtr<Traits>    pTraits;
};
inline
void Value::AddRefObject() const {
  if (value.VS._1.VObj)
    value.VS._1.VObj->AddRef();
}
inline
void Value::AddRefClosure() const {
  if (value.VS._2.VObj)
    value.VS._2.VObj->AddRef();
}
class Class : public Object {
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
class ASStringNodePtrHashFunc {
};
class Slots {
public:
  typedef HashUncachedLH<Ptr<ASStringNode>, UInt32, ASStringNodePtrHashFunc, StatMV_VM_SlotInfoHash_Mem> SetType;
private:
  struct Pair {
  };
  typedef ArrayLH<Pair, StatMV_VM_SlotInfo_Mem> VArrayType;
  UPInt           FirstOwnSlotNum;
  const Slots*    Parent;
  VArrayType      VArray;
  SetType         Set;
};
class Traits : public GASRefCountBase, public Slots {
public:
  virtual bool IsGlobal() const;
public:
  bool HasConstructorSetup() const {
    return pConstructor.GetPtr() != 0;
  }
  Class& GetConstructor();
  Class& GetClass() {
    return GetConstructor();
  }
public:
  bool IsAbcObject() const { return (Flags & IsAbcObjectMask) != 0; }
protected:
  virtual void InitOnDemand() const;
protected:
  AbsoluteIndex       FirstOwnSlotInd;
  UPInt               FixedValueSlotNumber;
private:
  enum {
    ArrayLikeOffset = 0,
    ObjectTypeOffset = 1,
    IsInterfaceOffset = 2,
    HasTailOffset = 3,
    IsAbcObjectOffset = 4,
    IsClassOffset = 5,
    IsFinalOffset = 6,
    TmpBitOffset = 7,
  };
  enum {
    ArrayLikeMask = 1 << ArrayLikeOffset,
    ObjectTypeMask = 1 << ObjectTypeOffset,
    IsInterfaceMask = 1 << IsInterfaceOffset,
    HasTailMask = 1 << HasTailOffset,
    IsAbcObjectMask = 1 << IsAbcObjectOffset,
    IsClassMask = 1 << IsClassOffset,
    IsFinalMask = 1 << IsFinalOffset,
    TmpBitMask = 1 << TmpBitOffset,
  };
  unsigned            MemSize;
  mutable SPInt       Flags;
  BuiltinTraitsType   TraitsType;
  VM*                 pVM;
  SPtr<Class>         pConstructor;
  SPtr<const Traits>  pParent;
  mutable AutoPtr<VTable> pVTable;
  ScopeStackType      InitScope;
};
namespace ClassTraits {
  class Traits : public AS3::Traits {
  public:
    InstanceTraits::Traits& GetInstanceTraits() const {
      return *ITraits;
    }
    bool IsValid() const {
      return ITraits.GetPtr() != 0;
    }
  private:
    SPtr<InstanceTraits::Traits> ITraits;
  };
}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace InstanceTraits {
  class Traits : public AS3::Traits {
  };
  class CTraits : public Traits {
  };
  class RTraits : public Traits {
  };
}
class Instance : public AS3::Object {
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances { namespace fl {
  class Object : public Instance {
  };
}}
namespace ClassTraits { namespace fl {
  class Object : public Traits {
  };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace InstanceTraits {
  class Thunk : public CTraits {
  };
  class VTableInd : public CTraits {
  };
  class Function : public CTraits {
  };
}
namespace ClassTraits {
  class Function : public Traits {
  public:
    InstanceTraits::Thunk& GetThunkTraits() const {
      return *ThunkTraits;
    }
    InstanceTraits::VTableInd& GetVTableTraits() const {
      return *VTableTraits;
    }
  private:
    SPtr<InstanceTraits::Thunk>         ThunkTraits;
    SPtr<InstanceTraits::VTableInd>     VTableTraits;
  };
}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances { namespace fl {
  class Namespace : public GASRefCountBase {
  };
}}
namespace ClassTraits { namespace fl {
  class Namespace : public fl::Object {
  };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits {
  class ClassClass : public Traits {
  };
}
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
  struct Page {
  };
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
  struct Page {
  };
private:
  UInt16      MaxReservedPageSize;
  Page*       pCurrentPage;
  Page*       pReserved;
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
  namespace fl_system {
    class ApplicationDomain;
  }
}
template<class C, int SID = Stat_Default_Mem>
class AbcMultinameHash {
};
class VMFile : public GASRefCountBase {
public:
  VMAppDomain& GetAppDomain() const {
    return *AppDomain;
  }
  VM& GetVM() const {
    return VMRef;
  }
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
  friend class Tracer;
private:
  Ptr<Abc::File>  File;
  HashSetLH<SPtr<GASRefCountBase> >               AbsObjects;
};
typedef ValueRegisterFile RegistersType;
class CallFrame : public NewOverrideBase<StatMV_VM_CallFrame_Mem> {
public:
  VMAbcFile& GetFile() const {
    return *pFile;
  }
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
class XMLSupport : public GASRefCountBase {
};
namespace InstanceTraits {
  namespace fl {
    class GlobalObject;
  }
}
class VM : public NewOverrideBase<StatMV_VM_VM_Mem> {
public:
  virtual ~VM();
public:
  typedef ValueStack OpStackType;
  typedef ArrayPagedCC<CallFrame, 6, 64, StatMV_VM_VM_Mem> CallStackType;
public:
  Traits& GetValueTraits(const Value& v) const;
public:
  ClassTraits::fl::Object& GetClassTraitsObject() const {
    return *TraitsObject;
  }
  const ClassTraits::fl::Namespace& GetClassTraitsNamespace() const {
    return *TraitsNamespace;
  }
  const ClassTraits::Function& GetClassTraitsFunction() const {
    return *TraitsFunction;
  }
  const ClassTraits::fl::Boolean& GetClassTraitsBoolean() const {
    return *TraitsBoolean;
  }
  const ClassTraits::fl::Number& GetClassTraitsNumber() const {
    return *TraitsNumber;
  }
  const ClassTraits::fl::int_& GetClassTraitsSInt() const {
    return *TraitsInt;
  }
  const ClassTraits::fl::uint& GetClassTraitsUInt() const {
    return *TraitsUint;
  }
  const ClassTraits::fl::String& GetClassTraitsString() const {
    return *TraitsString;
  }
  InstanceTraits::Traits& GetITraitsVoid() const {
    return *TraitsVoid;
  }
public:
  Instances::fl::GlobalObjectCPP& GetGlobalObjectCPP() {
    return *GlobalObject;
  }
private:
  class GCGuard {
  };
private:
  bool                LoadingAbcFile;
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
  SPtr<Instances::fl::Namespace>          AS3Namespace;
  SPtr<Instances::fl::Namespace>          VectorNamespace;
  SPtr<Instances::fl::Namespace>          ProxyNamespace;
  SPtr<Instances::fl::Namespace>          XMLNamespace;
  SPtr<ClassTraits::ClassClass>               TraitsClassClass;
  SPtr<ClassTraits::fl::Object>               TraitsObject;
  SPtr<ClassTraits::fl::Namespace>            TraitsNamespace;
  SPtr<ClassTraits::Function>                 TraitsFunction;
  SPtr<ClassTraits::fl::Boolean>              TraitsBoolean;
  SPtr<ClassTraits::fl::Number>               TraitsNumber;
  SPtr<ClassTraits::fl::int_>                 TraitsInt;
  SPtr<ClassTraits::fl::uint>                 TraitsUint;
  SPtr<ClassTraits::fl::String>               TraitsString;
  SPtr<ClassTraits::fl::Array>                TraitsArray;
  SPtr<ClassTraits::fl::QName>                TraitsQName;
  SPtr<ClassTraits::fl::Catch>                TraitsCatch;
  SPtr<ClassTraits::fl_vec::Vector>           TraitsVector;
  SPtr<ClassTraits::fl_vec::Vector_int>       TraitsVector_int;
  SPtr<ClassTraits::fl_vec::Vector_uint>      TraitsVector_uint;
  SPtr<ClassTraits::fl_vec::Vector_double>    TraitsVector_Number;
  SPtr<ClassTraits::fl_vec::Vector_String>    TraitsVector_String;
  SPtr<ClassTraits::fl_system::ApplicationDomain>    TraitsApplicationDomain;
  SPtr<ClassTraits::fl::Domain>               TraitsDomain;
  SPtr<InstanceTraits::Traits>        TraitsNull;
  SPtr<InstanceTraits::Traits>        TraitsVoid;
  SPtr<InstanceTraits::Function>      NoFunctionTraits;
  SPtr<Instances::fl::Namespace>      DefXMLNamespace;
  SPtr<InstanceTraits::fl::GlobalObject>  TraitaGlobalObject;
  SPtr<Instances::fl::GlobalObjectCPP>    GlobalObject;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace TR {
  class State : public NewOverrideBase<Stat_Default_Mem> {
  public:
    void PushOp(const Value& v) {
      OpStack.PushBack(v);
    }
  private:
    Tracer*                             pTracer;
    Abc::TCodeOffset                    BCP;
    Abc::TCodeOffset                    OpcodeCP;
    ValueArrayDH                        Registers;
    ValueArrayDH                        OpStack;
  };
}
class Tracer : FlashUI {
public:
  VMAbcFile& GetFile() const {
    return CF.GetFile();
  }
  VM& GetVM() const {
    return GetFile().GetVM();
  }
private:
  bool EmitGetClassTraits(TR::State& st, AS3::Multiname as3_mn, bool objOnStack = false, bool altered = false);
  void EmitGetAbsSlot(TR::State& st, const UPInt index );
  bool EmitGetAbsObject(TR::State& st, const Value& value, bool objOnStack );
  void EmitGetAbsObject2(TR::State& st, const Value& value );
  void EmitPopPrevResult(TR::State& st);
private:
  void PushNewOpCode(Abc::Code::OpCode opcode, UPInt arg1);
private:
  bool                            Done;
  MemoryHeap*                     Heap;
  const CallFrame&                CF;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances { namespace fl {
  class GlobalObject : public Instances::fl::Object {
  };
  class GlobalObjectScript : public GlobalObject {
  };
}}
}}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase {
};
}}
namespace Scaleform {
namespace GFx {
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
             public LogBase<DisplayObjectBase> {
};
}}
namespace Scaleform { namespace GFx { namespace AS3 {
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
void Value::AddRefWeakRef() const {
  Bonus.pWeakProxy->AddRef();
}
void Value::ReleaseWeakRef() {
  Bonus.pWeakProxy->Release();
  Bonus.pWeakProxy = 0;
  value.VS._1.VObj = 0;
  value.VS._2.VObj = 0;
  SetWeakRef(false);
  SetKind(kUndefined);
}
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
Value::Value(Object* v)
: Flags(kObject)
, value(v) {
  if (v)
    v->AddRef();
}
Value::Value(Class* v)
: Flags(kClass)
, value(v) {
  if (v)
    v->AddRef();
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
  class int_ : public fl::Object {
  };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl {
  class uint : public fl::Object {
  };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl {
  class Number : public fl::Object {
  };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl {
  class Boolean : public fl::Object {
  };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl {
  class String : public fl::Object {
  };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
bool Tracer::EmitGetClassTraits(TR::State& st, AS3::Multiname as3_mn, bool objOnStack, bool altered) {
  using namespace Abc;
  VM& vm = GetVM();
  const ClassTraits::Traits* ctr = FindClassTraits(vm, as3_mn, GetFile().GetAppDomain());
  if (ctr == 0)
    return false;
  if (ctr->IsValid()) {
    InstanceTraits::Traits& itr = ctr->GetInstanceTraits();
    if (itr.HasConstructorSetup()) {
      Value value(&ctr->GetInstanceTraits().GetClass());
      if (EmitGetAbsObject(st, value, objOnStack )) {
        if (altered)
          value.SetArtificialClass();
        st.PushOp(value);
        return true;
      }
    }
    else if (itr.IsAbcObject()) {
      InstanceTraits::UserDefined& ud = static_cast<InstanceTraits::UserDefined&>(itr);
      AS3::Object& obj = ud.GetScript();
      UPInt slot_index = 0;
      const SlotInfo* si = AS3::FindFixedSlot(GetVM(), obj.GetTraits(), as3_mn, slot_index, &obj);
      if (si) {
        Value type(const_cast<ClassTraits::Traits&>(*ctr), Value::NullOrNot);
        if (altered)
          type.SetArtificialClass();
        st.PushOp(type);
        EmitGetAbsObject(st, Value(&obj), false );
        EmitGetAbsSlot(st, slot_index );
        return true;
      }
      else
        ((void)0);
    }
    else
      ((void)0);
  }
  else
    ((void)0);
  return false;
}
void Tracer::EmitGetAbsSlot(TR::State& st, const UPInt index ) {
  using namespace Abc;
  (st);
  const GlobalSlotIndex gsind = GlobalSlotIndex(AbsoluteIndex(index));
  PushNewOpCode(Code::op_getabsslot, gsind.Get());
}
bool Tracer::EmitGetAbsObject(TR::State& st, const Value& value, bool objOnStack ) {
  using namespace Abc;
  bool result = false;
  const Traits& tr = GetVM().GetValueTraits(value);
  if (value.IsClass() || tr.IsGlobal()) {
    if (objOnStack)
      EmitPopPrevResult(st);
    EmitGetAbsObject2(st, value );
    result = true;
  }
  return result;
}
void Tracer::EmitGetAbsObject2(TR::State& st, const Value& value ) {
  using namespace Abc;
  Value::ObjectTag tag = value.GetObjectTag();
  PushNewOpCode(
    Code::op_getabsobject,
    reinterpret_cast<UPInt>(value.GetObjectA()) + tag
    );
  (st);
  if (value.GetObjectA() != (Object*)&GetVM().GetGlobalObjectCPP())
    GetFile().AbsObjects.Set(value.GetObjectA());
}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
Class& Traits::GetConstructor() {
  if (!pConstructor.GetPtr()) {
    InitOnDemand();
  }
  return *pConstructor;
}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
Value::ObjectTag Value::GetObjectTag() const {
  switch (GetKind()) {
  case kFunction:
    return otFunction;
  case kObject:
    return otObject;
  case kClass:
    return otClass;
  case kNamespace:
    return otNamespace;
  default:
    break;
  }
  return otInvalid;
}
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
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
}}}
