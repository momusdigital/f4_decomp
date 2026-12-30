// src: Scaleform GFx 4.3.28 Src/GFx/AS3/Obj/Events/AS3_Obj_Events_EventDispatcher.cpp:825 (EventDispatcher::DispatchSingleEvent)
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/Events/AS3_Obj_Events_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
// this one function needs; type text after the verified addEventListener donor 0x142225860 in the same unit)
// src: PC_PDB_2019 0x142220bc0
#include <new.h>
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t UPInt;
typedef ptrdiff_t SPInt; }
namespace Scaleform {
typedef unsigned char UInt8;
typedef UInt8 UByte;
typedef unsigned short UInt16;
typedef long SInt32;
typedef unsigned long UInt32;
typedef unsigned __int64 UInt64; }
namespace Scaleform {
typedef double Double; }
namespace Scaleform {
enum StatBasicValues {
StatGroup_Default = 0,
StatGroup_Core = 16,
Stat_Mem = StatGroup_Default + 1,
Stat_Default_Mem = Stat_Mem + 1,
StatHeap_Start = StatGroup_Core,
Stat_MaxId = 64 << 6,
Stat_EntryCount = 512, HeapId_Default = 1 }; enum StatGroup {
StatGroup_Renderer = 1 << 6,
StatGroup_RenderGen = 2 << 6,
StatGroup_GFxFontCache = 3 << 6,
StatGroup_GFxMovieData = 4 << 6,
StatGroup_GFxMovieView = 5 << 6,
StatGroup_GFxRenderCache = 6 << 6,
StatGroup_GFxPlayer = 7 << 6,
StatGroup_GFxIME = 8 << 6,
StatGroup_GFxAmp = 9 << 6,
Stat_Image_Mem = Stat_Default_Mem + 1, Stat_String_Mem, Stat_Debug_Mem, Stat_DebugHUD_Mem,
Stat_DebugTracker_Mem, Stat_StatBag_Mem, }; }
namespace Scaleform { template<class T> struct ListNode { union { T* pPrev; void* pVoidPrev; }; union { T* pNext; void* pVoidNext; }; };
template<class T, class B = T> class List { private: ListNode<B> Root; }; }
namespace Scaleform { class SysAllocBase { };
class SysAllocPaged : public SysAllocBase { }; }
namespace Scaleform { struct AllocInfo { }; }
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap> { public: struct HeapDesc { }; struct LimitHandler { }; protected:
virtual ~MemoryHeap() ; public:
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
virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align) = 0;
virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info, int unused) = 0; }; }
namespace Scaleform { class Memory { public:
static MemoryHeap* pGlobalHeap;
static void* __stdcall AllocInHeap(MemoryHeap* heap, UPInt size) { return heap->Alloc(size); }
static void* __stdcall AllocAutoHeap(const void* p, UPInt size) { return pGlobalHeap->AllocAutoHeap(p, size, (UPInt)0); }
static void __stdcall Free(void* p) { pGlobalHeap->Free(p); } };
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr; template<int Stat>
class NewOverrideBase { public:
void* operator new(UPInt sz, Scaleform::MemoryHeap* heap) { void *p = Scaleform::Memory::AllocInHeap((heap),(sz)); return p; } void operator delete(void *p, Scaleform::MemoryHeap*) ;
}; }
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH { };
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH { };
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH { }; template<class T>
class ConstructorPOD { }; template<class T>
class ConstructorMov { };
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH : AllocatorBaseDH<SID>, ConstructorMov<T> {}; }
namespace Scaleform {
struct ArrayDefaultPolicy {
ArrayDefaultPolicy() : Capacity(0) {} private: UPInt Capacity; };
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase {
typedef T ValueType; ArrayDataBase()
: Data(0), Size(0), Policy() {} ValueType* Data; UPInt Size; SizePolicy Policy; };
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy> { };
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy> {
const MemoryHeap* pHeap; };
template<class T, class Allocator, class SizePolicy> struct ArrayDataCC :
ArrayDataBase<T, Allocator, SizePolicy> { };
template<class ArrayData> class ArrayBase { public:
typedef typename ArrayData::ValueType ValueType;
void* operator new(UPInt sz, Scaleform::MemoryHeap* heap) { void *p = Scaleform::Memory::AllocInHeap((heap),(sz)); return p; } void operator delete(void *p, Scaleform::MemoryHeap*) ;
UPInt GetSize() const { return Data.Size; }
ValueType& operator [] (UPInt index) {
return Data.Data[index]; }
void InsertAt(UPInt index, const ValueType& val = ValueType()); protected: ArrayData Data; };
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> > { };
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> > { };
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> > { }; }
namespace Scaleform { template<class T>
class ConstructorPagedPOD : public ConstructorPOD<T> { };
template<typename T>
class ConstructorPagedMovCC : public ConstructorMov<T> { };
template<typename T, int SID> struct AllocatorPagedCC : AllocatorBaseLH<SID>, ConstructorPagedMovCC<T> {};
template<class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator { public:
typedef T ValueType; private: UPInt Size; UPInt NumPages; UPInt MaxPages; T** Pages; };
template<typename T, int PageSh=6, int PtrPoolInc=64, int SID=Stat_Default_Mem>
class ArrayPagedCC :
public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T, SID> > { private:
ValueType DefaultValue; }; }
namespace Scaleform { template<class C> class IdentityHash { };
template<class C, class HashF = FixedSizeHash<C>,
class AltHashF = HashF,
class Allocator = AllocatorGH<C>,
class Entry = HashsetCachedEntry<C, HashF> > class HashSetBase { public:
HashSetBase() : pTable(0) { }
template<class CRef>
inline void Add(void* pmemAddr, const CRef& key) {
UPInt hashValue = HashF()(key);
add(pmemAddr, key, hashValue); } template<class K>
C* GetAlt(const K& key) {
SPInt index = findIndexAlt(key); if (index >= 0)
return &E(index).Value; return 0; } private: template<class K>
SPInt findIndexAlt(const K& key) const { if (pTable == 0) return -1;
UPInt hashValue = AltHashF()(key) & pTable->SizeMask;
return findIndexCore(key, hashValue); } template<class K>
SPInt findIndexCore(const K& key, UPInt hashValue) const {
UPInt index = hashValue;
const Entry* e = &E(index);
if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index)) return -1; while(1) {
if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key) { return index; }
index = e->NextInChain;
if (index == (UPInt)-1) break; e = &E(index); } return -1; }
template<class CRef>
void add(void* pmemAddr, const CRef& key, UPInt hashValue);
Entry& E(UPInt index) {
return *(((Entry*) (pTable + 1)) + index); }
const Entry& E(UPInt index) const {
return *(((Entry*) (pTable + 1)) + index); } struct TableType { UPInt EntryCount; UPInt SizeMask; }; TableType* pTable; };
template<class C, class HashF = FixedSizeHash<C>,
class AltHashF = HashF,
class Allocator = AllocatorGH<C>,
class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry> { public:
typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> BaseType;
template<class CRef>
inline void Add(const CRef& key) {
BaseType::Add(this, key); } };
template<class C, class HashF = FixedSizeHash<C>,
class AltHashF = HashF,
int SID = Stat_Default_Mem,
class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry> { };
template<class C, class U, class HashF> struct HashNode { C First; U Second; struct NodeRef { const C* pFirst; const U* pSecond;
NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) { }
inline UPInt GetHash() const { return HashF()(*pFirst); } }; template<class K>
bool operator == (const K& src) const { return (First == src); } template<class K>
static UPInt CalcHash(const K& data) { return HashF()(data); }
inline UPInt GetHash() const { return HashF()(First); } struct NodeHashF { template<class K>
UPInt operator()(const K& data) const { return data.GetHash(); } }; struct NodeAltHashF { template<class K>
UPInt operator()(const K& data) const { return HashNode<C,U,HashF>::CalcHash(data); } }; };
template<class C, class HashF>
class HashsetNodeEntry { public: SPInt NextInChain; C Value;
bool IsEmpty() const { return NextInChain == -2; }
UPInt GetCachedHash(UPInt maskValue) const { return HashF()(Value) & maskValue; } };
template<class C, class HashF>
class HashsetCachedNodeEntry { };
template<class C, class U,
class HashF = FixedSizeHash<C>,
class Allocator = AllocatorGH<C>,
class HashNode = Scaleform::HashNode<C,U,HashF>,
class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
class Container = HashSet<HashNode, typename HashNode::NodeHashF,
typename HashNode::NodeAltHashF, Allocator, Entry> > class Hash { public: Container mHash; public:
inline void Add(const C& key, const U& value) {
typename HashNode::NodeRef e(key, value); mHash.Add(e); }
inline U* Get(const C& key) {
HashNode* p = mHash.GetAlt(key);
return p ? &p->Second : 0; } };
template<class C, class U,
class HashF = FixedSizeHash<C>,
int SID = Stat_Default_Mem,
class HashNode = Scaleform::HashNode<C,U,HashF>,
class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> > class HashLH
: public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry> { };
template<class C, class U, class HashF = FixedSizeHash<C>, int StatId = Stat_Default_Mem>
class HashUncachedLH
: public HashLH<C, U, HashF, StatId, HashNode<C,U,HashF>,
HashsetNodeEntry<HashNode<C,U,HashF>, typename HashNode<C,U,HashF>::NodeHashF> > { };
template<class C, class U, int SID = Stat_Default_Mem, class HashF = IdentityHash<C> >
class HashIdentityLH
: public HashUncachedLH<C, U, HashF, SID> { }; }
namespace Scaleform { class WeakPtrProxy;
class RefCountImplCore { protected: int RefCount; public:
virtual ~RefCountImplCore(); };
class RefCountNTSImplCore { };
class RefCountImpl : public RefCountImplCore { };
class RefCountVImpl : public RefCountImplCore { };
class RefCountNTSImpl : public RefCountNTSImplCore { };
class RefCountWeakSupportImpl : public RefCountNTSImpl { };
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base { };
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat> { };
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat> { };
template<class C, int Stat>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Stat> { }; template<class C> class Ptr { protected: C *pObject; public:
inline operator C* () const { return pObject; } }; template<class C> class WeakPtr { private:
mutable Ptr<WeakPtrProxy> pProxy; }; }
namespace Scaleform { namespace GFx { enum StatMovieView {
StatMV_Default = StatGroup_GFxMovieView, StatMV_Mem,
StatMV_MovieClip_Mem,
StatMV_ActionScript_Mem,
StatMV_ASString_Mem, StatMV_Text_Mem, StatMV_XML_Mem, StatMV_Other_Mem, StatMV_VM, StatMV_VM_VM_Mem,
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
StatMV_VM_Tracer_Mem, StatMV_Tks, StatMV_Advance_Tks, StatMV_Action_Tks, StatMV_Seek_Tks,
StatMV_Timeline_Tks, StatMV_Input_Tks, StatMV_Mouse_Tks,
StatMV_ScriptCommunication_Tks,
StatMV_GetVariable_Tks,
StatMV_SetVariable_Tks, StatMV_Invoke_Tks,
StatMV_InvokeAction_Tks, StatMV_Display_Tks,
StatMV_FontThrash_Tks,
StatMV_GradientGen_Tks,
StatMV_FontMiss_Tks, StatMV_Counters, StatMV_Invoke_Cnt,
StatMV_MCAdvance_Cnt,
StatMV_Tessellate_Cnt }; }}
namespace Scaleform { namespace GFx { class ASString;
class ASStringManager; struct ASStringNode { const char* pData;
ASStringManager* pManager; union {
ASStringNode* pLower;
ASStringNode* pNextAlloc; }; UInt32 RefCount; UInt32 HashFlags; void AddRef() { RefCount++; } void Release() {
if (--RefCount == 0) ReleaseNode(); } void ReleaseNode(); };
struct ASStringNodeHolder {
ASStringNodeHolder(ASStringNode* pnode = 0): pNode(pnode) {}
ASStringNode* pNode; };
class ASConstString : protected ASStringNodeHolder { public:
explicit ASConstString(const ASString& other); public:
unsigned GetHashFlags() const { return pNode->HashFlags; }
ASStringNode* GetNode() const { return pNode; } };
class ASString : public ASConstString { public:
ASString(const ASString& src)
: ASConstString(src) { pNode->AddRef(); } ~ASString() { pNode->Release(); }
bool operator == (const ASString& str) const {
return pNode == str.pNode; } }; inline
ASConstString::ASConstString(const ASString& other)
: ASStringNodeHolder(other.GetNode()) { }
template<class Builtin_Type, unsigned Builtin_Count>
class ASStringBuiltinManagerT {
ASStringNodeHolder Builtins[Builtin_Count]; public:
const ASStringNodeHolder& GetBuiltinNodeHolder(Builtin_Type btype) const { return Builtins[btype]; }
const ASString& GetBuiltin(Builtin_Type btype) const { return (const ASString&)GetBuiltinNodeHolder(btype); } };
struct ASStringHashFunctor {
inline UPInt operator() (const ASString& str) const {
return str.GetHashFlags(); } };
template<class U, class BaseType>
class ASStringHashBase : public BaseType { }; template <class U>
class ASStringHash : public ASStringHashBase<U, HashUncachedLH<ASString, U, ASStringHashFunctor, StatMV_ASString_Mem> > { }; }}
namespace Scaleform { namespace GFx { namespace AS3 { enum BuiltinType { AS3Builtin_empty_,
AS3Builtin_undefined, AS3Builtin_null, AS3Builtin_void, AS3Builtin_true, AS3Builtin_false, AS3Builtin_boolean, AS3Builtin_number, AS3Builtin_string,
AS3Builtin_function, AS3Builtin_object, AS3Builtin_xml, AS3Builtin_unknown, AS3Builtin_hitArea, AS3Builtin_comma, AS3Builtin_zero, AS3Builtin_NaN,
AS3Builtin_Infinity,
AS3Builtin_minusInfinity_,
AS3Builtin_objPrefix,
AS3Builtin_squareBracketClose,
AS3Builtin_namespace, AS3Builtin_global, AS3Builtin_length,
AS3Builtin_toString, AS3Builtin_valueOf, AS3Builtin_Class, AS3Builtin_Date,
AS3Builtin_activate, AS3Builtin_added,
AS3Builtin_addedToStage, AS3Builtin_removed,
AS3Builtin_removedFromStage,
AS3Builtin_deactivate,
AS3Builtin_enterFrame,
AS3Builtin_frameConstructed,
AS3Builtin_exitFrame, AS3Builtin_timer,
AS3Builtin_timerComplete,
AS3Builtin_complete,
AS3Builtin_progress,
AS3Builtin_socketData, AS3Builtin_open, AS3Builtin_init, AS3Builtin_render, AS3Builtin_resize,
AS3Builtin_mouseCursorChange, AS3Builtin_click,
AS3Builtin_doubleClick,
AS3Builtin_mouseDown,
AS3Builtin_mouseMove,
AS3Builtin_mouseOut,
AS3Builtin_mouseOver, AS3Builtin_mouseUp,
AS3Builtin_mouseWheel, AS3Builtin_rollOut,
AS3Builtin_rollOver, AS3Builtin_keyDown, AS3Builtin_keyUp,
AS3Builtin_gamePadAnalogChange, AS3Builtin_update, AS3Builtin_status,
AS3Builtin_textInput, AS3Builtin_change, AS3Builtin_scroll,
AS3BuiltinConst_Count_ }; class StringManager
: public ASStringBuiltinManagerT<BuiltinType, AS3BuiltinConst_Count_> { }; }}} namespace Scaleform {
enum { Mem_Stat = GFx::StatMV_VM }; }
namespace Scaleform { namespace GFx { namespace AS3 { class Object; class Class; class VM; class VMAppDomain;
template<typename T>
class SPtr
{
public:
    typedef T ObjType;
    SPtr(ObjType* v = NULL) : pObject(v) { AddRef(); }
    SPtr(const SPtr<ObjType>& other) : pObject(other.pObject) { AddRef(); }
    ~SPtr() { Release(); }
    SPtr& operator = (const SPtr& other) { return Set(other); }
    SPtr& operator = (ObjType* p) { return SetPtr(p); }
    SPtr& SetPtr(ObjType* p)
    {
        if (p != pObject)
        {
            if (p) p->AddRef();
            Release();
            pObject = p;
        }
        return *this;
    }
    SPtr& Set(const SPtr& other)
    {
        if (&other != this)
        {
            other.AddRef();
            Release();
            pObject = other.pObject;
        }
        return *this;
    }
    ObjType* operator -> () const { return pObject; }
    ObjType& operator * () const { return *pObject; }
    ObjType* GetPtr() const { return pObject; }
    operator ObjType*() const { return pObject; }
private:
    void AddRef() const
    {
        if (pObject) pObject->AddRef();
    }
    void Release()
    {
        if (pObject)
        {
            if ((UPInt)pObject & 1)
                pObject = (ObjType*)((UPInt)pObject - 1);
            else
            {
                pObject->Release();
            }
        }
    }
    mutable ObjType* pObject;
};
namespace ClassTraits { class Traits; } namespace Abc { class MbiInd { }; } }}}
namespace Scaleform { class Key { public: enum Code { None = 0, A = 65, B, C, D, E, F, G, H, I, J, K, L, M, N, O, P, Q, R, S, T, U, V, W, X, Y, Z, Num0 = 48,
Num1, Num2, Num3, Num4, Num5, Num6, Num7, Num8, Num9, KP_0 = 96, KP_1, KP_2, KP_3, KP_4, KP_5, KP_6, KP_7, KP_8, KP_9, KP_Multiply, KP_Add, KP_Enter,
KP_Subtract, KP_Decimal, KP_Divide, F1 = 112, F2, F3, F4, F5, F6, F7, F8, F9, F10, F11, F12, F13, F14, F15, Backspace = 8, Tab, Clear = 12, Return, Shift = 16,
Control, Alt, Pause, CapsLock = 20, Escape = 27, Space = 32, PageUp, PageDown, End = 35, Home, Left, Up, Right, Down, PrintScreen = 44, Insert = 45, Delete,
Help, NumLock = 144, ScrollLock = 145, LeftShift = 160, RightShift, LeftControl, RightControl, LeftAlt, RightAlt, Semicolon = 186, Equal = 187, Comma = 188,
Minus = 189, Period = 190, Slash = 191, Bar = 192, BracketLeft = 219, Backslash = 220, BracketRight = 221, Quote = 222, OEM_AX = 0xE1, OEM_102 = 0xE2,
ICO_HELP = 0xE3, ICO_00 = 0xE4, KeyCount }; }; }
namespace Scaleform { namespace GFx {
class Event : public NewOverrideBase<Stat_Default_Mem> { public: enum EventType { Unknown, MouseMove, MouseDown, MouseUp, MouseWheel, KeyDown, KeyUp,
SceneResize, SetFocus, KillFocus, TouchBegin, TouchEnd, TouchMove, TouchTap, GestureBegin, Gesture, GestureEnd, GestureSimple, GamePadAnalog,
OrientationChanged, AppLifecycle, DoShowMouse, DoHideMouse, DoSetMouseCursor, EnableClipping, DisableClipping, Accelerometer, Geolocation, Status, Char, IME };
};
class KeyboardState : public RefCountBase<KeyboardState, Stat_Default_Mem> { public: class IListener { public:
virtual ~IListener() ; }; protected:
IListener* pListener; class KeyQueue { private:
enum { KeyQueueSize = 100 }; struct KeyRecord { UInt32 wcharCode; short code;
Event::EventType event; UByte ascii;
} Buffer[KeyQueueSize]; unsigned PutIdx; unsigned GetIdx; unsigned Count; public: } KeyQueue;
UByte Keymap[Key::KeyCount / 8 + 1]; }; }}
namespace Scaleform { namespace Render { template <class T> class Point { public: T x; T y; }; template <class T> class RectData { }; template <class T>
class Rect : public RectData<T> { };
typedef Point<float> PointF;
typedef Rect<float> RectF; template<>
class RectData<float> { public:
__declspec(align(16)) float x1; }; }}
namespace Scaleform { namespace Render { class Color { }; }}
namespace Scaleform { namespace Render {
template <typename T> class Matrix2x4Data { public:
static const unsigned Rows = 2; T M[Rows][4]; };
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T> { };
typedef Matrix2x4<float> Matrix2F; }}
namespace Scaleform { enum GStatRenderer {
StatRender_Default = StatGroup_Renderer, StatRender_Mem,
StatRender_MeshStaging_Mem,
StatRender_RenderPipeline_Mem,
StatRender_MeshCacheMgmt_Mem,
StatRender_Context_Mem,
StatRender_NodeData_Mem,
StatRender_TreeCache_Mem,
StatRender_TextureManager_Mem,
StatRender_MatrixPool_Mem,
StatRender_Text_Mem, StatRender_Font_Mem }; }
namespace Scaleform { namespace Render {
template <typename T> class Matrix3x4Data { public:
static const unsigned Rows = 3; T M[Rows][4]; };
template <typename T>
class Matrix3x4 : public Matrix3x4Data<T> { };
typedef Matrix3x4<float> Matrix3F; }}
namespace Scaleform { namespace Render {
template <typename T> class Matrix4x4Data { public:
static const unsigned Rows = 4; T M[Rows][4]; };
template <typename T>
class Matrix4x4 : public Matrix4x4Data<T> { };
typedef Matrix4x4<float> Matrix4F; }}
namespace Scaleform { namespace GFx {
using Render::Color;
using Render::RectF;
using Render::PointF;
using Render::Matrix2F;
template <UInt32 mask>
inline void G_SetFlag(UInt32& pvalue, bool state) {
(state) ? (pvalue |= mask) : (pvalue &= (~mask)); } }}
namespace Scaleform { namespace GFx { namespace AS3 { class Traits; class WeakProxy; namespace Instances { class Function;
class ThunkFunction; }
namespace Instances { namespace fl { class GlobalObject; class Namespace; } }
namespace InstanceTraits { class Traits; } struct ThunkInfo { }; enum StrongRefType { StrongRefValue }; class Value { public:
typedef Double Number; enum KindType { kUndefined = 0, kBoolean, kInt, kUInt, kNumber, kThunk, kMethodInd, kVTableInd, kInstanceTraits, kClassTraits, kString,
kNamespace, kObject, kClass, kFunction, kThunkFunction, kThunkClosure, kVTableIndClosure, }; public: inline
Value(const Value& other)
: Flags(other.Flags)
, Bonus(other.Bonus)
, value(other.value) { other.AddRef(); } ~Value() { Release(); }
Value() : Flags(kUndefined) { }
Value(const Value& other, StrongRefType); public:
bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
bool IsValidWeakRef() const; bool MakeWeakRef(); public:
enum { kindMask = 0x1F, valueTypeMask = 0x60, valueTypeOffset = 5, withMask = 0x100, weakRefMask = 0x200, artClassMask = 0x400, superCallMask = 0x800 }; inline
KindType GetKind() const {
return static_cast<KindType>(Flags & kindMask); } public:
static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
bool IsRefCounted() const { return IsRefCounted(GetKind()); }
void SetKind(KindType v) { Flags = (Flags & ~kindMask) | (static_cast<UInt32>(v)); }
void SetUndefined() { Release(); SetKind(kUndefined); } private:
void AddRefInternal() const;
void ReleaseInternal();
void AddRefWeakRef() const;
void ReleaseWeakRef(); inline void AddRef() const { if (IsRefCounted()) { if (IsWeakRef()) AddRefWeakRef(); else AddRefInternal(); } } inline void Release() {
if (IsRefCounted()) { if (IsWeakRef()) ReleaseWeakRef(); else ReleaseInternal(); } } private: union Extra {
Extra() : pWeakProxy(0) {}
Extra(WeakProxy* v) : pWeakProxy(v) {}
WeakProxy* pWeakProxy; }; union V1U { bool VBool; SInt32 VInt; UInt32 VUInt; ASStringNode* VStr; Object* VObj; Class* VClass;
Instances::Function* VFunct;
const ThunkInfo* VThunk;
Instances::ThunkFunction* VThunkFunct;
Instances::fl::Namespace* VNs;
InstanceTraits::Traits* ITr;
ClassTraits::Traits* CTr; }; union V2U { Object* VObj;
const Traits* pTraits; }; struct VStruct { V1U _1; V2U _2; }; union VU { public: VU() {}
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
VU(Object* p, const ThunkInfo& f) { VS._2.VObj = p; VS._1.VThunk = &f; }
VU(Object* p, SInt32 v) { VS._2.VObj = p; VS._1.VInt = v; }
VU(SInt32 v, const Traits& tr) {
VS._2.pTraits = &tr; VS._1.VInt = v; } public:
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
const Traits& GetTraits() const { return *VS._2.pTraits; } public: double VNumber; VStruct VS; }; private: UInt32 Flags; Extra Bonus; VU value; };
template <int Stat> class RefCountCollector;
typedef ArrayDH<Value> ValueArrayDH;
typedef ValueArrayDH ScopeStackType;
typedef ArrayLH<Instances::fl::GlobalObject*> TGlobalObjects;
bool StrictEqual(const Value& x, const Value& y); }}}
namespace Scaleform { namespace GFx { namespace AS3 { class AbsoluteIndex { }; }}}
namespace Scaleform {
class Log : public RefCountBase<Log, Stat_Default_Mem> { }; }
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat>
class RefCountBaseGC
{
    template<typename T> friend class SPtr;
    enum OperationGC { Operation_Release };
    enum Generation { Gen_NewBorn = 0, Gen_Young = 1, Gen_Old = 2, Gen_Max = Gen_Old };
    enum
    {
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
    enum States
    {
        State_InUse     = 0,
        State_InCycle   = 1,
        State_Garbage   = 2,
        State_Root      = 3,
        State_Removed   = 4,
        State_TempInUse = 5
    };
    union
    {
        void*   _pRCC;
        UPInt   pRCCRaw;
    };
    union
    {
        const RefCountBaseGC* pNext;
        const RefCountBaseGC* pNextRoot;
    };
    union
    {
        const RefCountBaseGC* pPrev;
        const RefCountBaseGC* pPrevRoot;
    };
    mutable UInt32 RefCount;
private:
    void ReleaseInternal() const;
public:
    void Increment() const { ++RefCount; }
    unsigned Decrement() const { return ((--RefCount) & Mask_RefCount); }
    bool IsRefCntZero() const { return (RefCount & Mask_RefCount) == 0; }
    void SetState(States c) const
    {
        RefCount = (RefCount & ~(Mask_State << Shift_State)) |
                   (((UInt32)c & Mask_State) << Shift_State);
    }
    void AddRef() const
    {
        Increment();
        SetState(State_InUse);
        RefCount &= ~Flag_ToBeFinalized;
    }
    void Release() const
    {
        if (IsRefCntZero())
            return;
        Decrement();
        ReleaseInternal();
    }
protected:
    virtual ~RefCountBaseGC() { }
    virtual void Finalize_GC() { }
    virtual void ForEachChild_GC() const = 0;
};
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat> { };
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType { }; }}}
namespace Scaleform { namespace GFx { namespace AS3 { class VMAbcFile; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc {
typedef ArrayLH_POD<UPInt, StatMV_VM_AbcFile_Mem> TOpCode;
typedef const TOpCode::ValueType* TOpCodeVTP;
class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem> { }; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { class SlotInfo { }; }}}
namespace Scaleform {
template<class T> class AutoPtr { public:
AutoPtr<T>& operator=(T* p);
T* operator->() const { return pObject; }
operator bool(void) const { return pObject != 0; } private: T* pObject; bool Owner; }; }
namespace Scaleform { namespace GFx { namespace AS3 {
enum BuiltinTraitsType { Traits_Unknown, Traits_Boolean, Traits_SInt, Traits_UInt, Traits_Number, Traits_String, Traits_Namespace, Traits_Array, Traits_Date,
Traits_Function, Traits_Dictionary,
Traits_Vector_object, Traits_QName, Traits_XML, Traits_XMLList, Traits_Activation, Traits_Catch,
Traits_DisplayObject_Begin,
Traits_DisplayObject = Traits_DisplayObject_Begin,
Traits_InteractiveObject, Traits_Shape, Traits_MorphShape, Traits_AVM1Movie, Traits_Bitmap,
Traits_SimpleButton,
Traits_DisplayObjectContainer, Traits_Sprite, Traits_MovieClip, Traits_Stage, Traits_Loader,
Traits_DisplayObject_End, Traits_ByteArray, Traits_Vector_int, Traits_Vector_uint, Traits_Vector_double, Traits_Vector_String }; namespace Instances {
namespace fl {
class GlobalObjectCPP; } }
class Object : public GASRefCountBase { public: struct DynAttrsKey { struct HashFunctor { }; };
typedef HashLH<DynAttrsKey, Value, DynAttrsKey::HashFunctor> DynAttrsType; public: virtual ~Object(); public:
const Traits& GetTraits() const { return *pTraits; } VM& GetVM() const;
BuiltinTraitsType GetTraitsType() const; protected:
struct UserDataHolder : public NewOverrideBase<StatMV_VM_Instance_Mem> { }; private:
SPtr<Traits> pTraits;
DynAttrsType DynAttrs;
UserDataHolder* pUserDataHolder; }; }}}
namespace Scaleform { namespace GFx { namespace AS3 {
class ASStringNodePtrHashFunc { }; class Slots { public:
typedef HashUncachedLH<Ptr<ASStringNode>, UInt32, ASStringNodePtrHashFunc, StatMV_VM_SlotInfoHash_Mem> SetType; private: struct Pair { };
typedef ArrayLH<Pair, StatMV_VM_SlotInfo_Mem> VArrayType;
UPInt FirstOwnSlotNum;
const Slots* Parent; VArrayType VArray; SetType Set; };
namespace ClassTraits { class ClassClass; class Function; }
class Traits : public GASRefCountBase, public Slots { public:
BuiltinTraitsType GetTraitsType() const { return TraitsType; }
virtual ASString GetName() const = 0; public:
bool IsInstanceTraits() const { return (Flags & IsClassMask) == 0; } public: VM& GetVM() const { return *pVM; } protected:
AbsoluteIndex FirstOwnSlotInd;
UPInt FixedValueSlotNumber; private: enum {
ArrayLikeOffset = 0,
ObjectTypeOffset = 1,
IsInterfaceOffset = 2, HasTailOffset = 3,
IsAbcObjectOffset = 4, IsClassOffset = 5, IsFinalOffset = 6, TmpBitOffset = 7, }; enum {
ArrayLikeMask = 1 << ArrayLikeOffset,
ObjectTypeMask = 1 << ObjectTypeOffset,
IsInterfaceMask = 1 << IsInterfaceOffset,
HasTailMask = 1 << HasTailOffset,
IsAbcObjectMask = 1 << IsAbcObjectOffset,
IsClassMask = 1 << IsClassOffset,
IsFinalMask = 1 << IsFinalOffset,
TmpBitMask = 1 << TmpBitOffset, }; unsigned MemSize;
mutable SPInt Flags;
BuiltinTraitsType TraitsType; VM* pVM; };
namespace ClassTraits {
class Traits : public AS3::Traits { }; } inline
BuiltinTraitsType Object::GetTraitsType() const {
return GetTraits().GetTraitsType(); } inline
VM& Object::GetVM() const {
return GetTraits().GetVM(); } }}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace InstanceTraits {
class Traits : public AS3::Traits { };
class CTraits : public Traits { }; }
class Instance : public AS3::Object { }; }}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances { namespace fl {
class Object : public Instance { }; }}
namespace ClassTraits { namespace fl {
class Object : public Traits { }; }} }}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace InstanceTraits { class Function; } }}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl {
class Namespace : public fl::Object { }; }} }}}
namespace Scaleform { namespace GFx { namespace AS3 { class FlashUI { public:
enum StateType {sError, sBreakpoint, sPreStep, sStep}; public:
virtual ~FlashUI() ; protected: StateType State; }; }}}
namespace Scaleform { namespace GFx { namespace AS3 { class VSBase { public:
typedef Value ValueType; protected:
ValueType* pCurrent; ValueType* pStack; };
class ValueStack : public VSBase { public: struct Page { }; private: Page* pCurrentPage; Page* pReserved; }; class VRFBase { public:
typedef Value ValueType; protected: UInt16 ReservedNum; ValueType* pRF; };
class ValueRegisterFile : public VRFBase { public: struct Page { }; private:
UInt16 MaxAllocatedPageSize; Page* pCurrentPage; Page* pReserved; }; }}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl { class Boolean; class Number; class int_; class uint; class String; class Array; class Catch; class QName; class Domain; }
namespace fl_vec { class Vector; class Vector_int; class Vector_uint;
class Vector_double;
class Vector_String; } namespace fl_system {
class ApplicationDomain; } }
typedef ValueRegisterFile RegistersType;
class CallFrame : public NewOverrideBase<StatMV_VM_CallFrame_Mem> { private: bool DiscardResult;
UPInt ScopeStackBaseInd;
mutable Abc::TOpCodeVTP CP;
RegistersType* pRegisterFile; MemoryHeap* pHeap; VMAbcFile* pFile;
Abc::MbiInd MBIIndex;
const ScopeStackType* pSavedScope;
const Traits* OriginationTraits;
ScopeStackType* pScopeStack;
Value* PrevInitialStackPos;
SPtr<Instances::fl::Namespace> DefXMLNamespace;
Value* PrevFirstStackPos; Value Invoker; };
class XMLSupport : public GASRefCountBase { };
namespace InstanceTraits { namespace fl { class GlobalObject; } }
class VM : public NewOverrideBase<StatMV_VM_VM_Mem> {
friend class MovieRoot; public: virtual ~VM(); public:
typedef ValueStack OpStackType;
typedef ArrayPagedCC<CallFrame, 6, 64, StatMV_VM_VM_Mem> CallStackType; public:
StringManager& GetStringManager() const {
return StringManagerRef; } public:
MemoryHeap* GetMemoryHeap() const { return MHeap; }
bool IsException() const { return HandleException; }
const Value& GetExceptionValue() const { return ExceptionObj; }
void IgnoreException() { HandleException = false; }
void OutputError(const Value& e);
void OutputAndIgnoreException() { IgnoreException(); OutputError(ExceptionObj); ExceptionObj.SetUndefined(); }
void ExecuteUnsafe(const Value& func, const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    ExecuteInternalUnsafe(func, _this, result, argc, argv);
}
private:
void ExecuteInternalUnsafe(const Value& func, const Value& _this, Value& result, unsigned argc, const Value* argv, bool result_on_stack = false);
public:
private: class GCGuard { }; private: bool InDestructor;
AS3::StringManager& StringManagerRef; GCGuard GC; FlashUI& UI; int InInitializer;
MemoryHeap* const MHeap;
SPtr<XMLSupport> XMLSupport_;
OpStackType OpStack;
RegistersType RegisterFile;
ScopeStackType ScopeStack;
bool HandleException; Value ExceptionObj;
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
Value GlobalObjectValue;
ArrayLH_POD<VMAbcFile*, StatMV_VM_VM_Mem> VMAbcFilesWeak; }; }}}
namespace Scaleform { namespace GFx {
class FileTypeConstants { }; }}
namespace Scaleform { namespace GFx { class MovieDefImpl; }}
namespace Scaleform { namespace GFx {
class State : public RefCountBase<State, Stat_Default_Mem> { };
class UserEventHandler : public State { };
class FSCommandHandler : public State { };
class ASSupport : public State { };
class StateBag : public FileTypeConstants { protected:
virtual StateBag* GetStateBagImpl() const ; }; }}
namespace Scaleform { namespace GFx {
template<class Derived> class LogBase { }; }}
namespace Scaleform { namespace Render {
namespace ContextImpl { class Context;
template <class C, class B> class ContextData_ImplMixin;
template <class C> class DisplayHandle; }
using ContextImpl::Context;
using ContextImpl::DisplayHandle; }}
namespace Scaleform { namespace Render { namespace ContextImpl { class RTHandle { }; template<class C>
class DisplayHandle : public RTHandle { }; class Entry { }; class Context { public:
typedef ContextImpl::Entry Entry; }; }}}
namespace Scaleform { namespace Render { class Viewport { public:
int BufferWidth, BufferHeight; int Left, Top; int Width, Height;
int ScissorLeft, ScissorTop;
int ScissorWidth, ScissorHeight; unsigned Flags; }; }}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry { };
class TreeContainer : public TreeNode { };
class TreeRoot : public TreeContainer { }; }}
namespace Scaleform { namespace GFx {
class ASMovieRootBase;
class Viewport : public Render::Viewport { public: float Scale; float AspectRatio; };
class MemoryContext : public RefCountBase<MemoryContext, Stat_Default_Mem> { };
class Value : public ListNode<Value> {
friend class MovieImpl; protected:
class ObjectInterface : public NewOverrideBase<StatMV_Other_Mem> { }; };
class ExternalInterface : public State { };
typedef Render::DisplayHandle<Render::TreeRoot> MovieDisplayHandle;
class Movie : public RefCountBase<Movie, StatMV_Other_Mem>, public StateBag { public:
Ptr<ASMovieRootBase> pASMovieRoot; enum ScaleModeType { SM_NoScale, SM_ShowAll, SM_ExactFit, SM_NoBorder }; };
class ExternalLibPtr { }; }}
namespace Scaleform { namespace GFx {
class LoadQueueEntry;
class MovieDefRootNode;
class ASMovieRootBase : public RefCountBase<ASMovieRootBase, StatMV_Other_Mem> { protected:
MovieImpl* pMovieImpl;
Ptr<ASSupport> pASSupport; UByte AVMVersion; public:
inline MovieImpl* GetMovieImpl() const { return pMovieImpl; } }; }}
namespace Scaleform { namespace GFx {
class AvmDisplayObjBase { };
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
public LogBase<DisplayObjectBase> { };
class CharacterHandle : public NewOverrideBase<StatMV_MovieClip_Mem> { };
class DisplayObject : public DisplayObjectBase { }; }}
namespace Scaleform { namespace GFx {
class StateBagImpl : public RefCountBase<StateBagImpl, Stat_Default_Mem>, public StateBag,
public LogBase<StateBagImpl> { }; }}
namespace Scaleform { namespace GFx {
class InteractiveObject : public DisplayObject { };
class AvmInteractiveObjBase : public AvmDisplayObjBase { }; }}
namespace Scaleform { namespace GFx {
class DisplayObjContainer : public InteractiveObject { }; }}
namespace Scaleform { namespace GFx {
class FontManagerStates : public RefCountBaseNTS<FontManagerStates, StatMV_Other_Mem>, public StateBag { }; }}
namespace Scaleform { namespace GFx {
class InputEventsQueueEntry { public: enum QueueEntryType { QE_Mouse, QE_Key, QE_Touch, QE_Gesture, QE_AnalogGamePad, QE_Accelerometer, QE_Geolocation,
QE_Status } t; struct MouseEntry { }; struct KeyEntry { };
struct GamePadAnalogEntry { }; struct TouchEntry { }; struct GestureEntry { };
struct AccelerometerEntry { };
struct GeolocationEntry { int IdGeo;
double Latitude, Longitude, Altitude;
double HAccuracy, VAccuracy, Speed, Heading, Timestamp; }; struct StatusEntry { }; union Entry {
MouseEntry mouseEntry; KeyEntry keyEntry;
TouchEntry touchEntry;
GestureEntry gestureEntry;
GamePadAnalogEntry gamepadAnalogEntry;
AccelerometerEntry accelerometerEntry;
GeolocationEntry geolocationEntry;
StatusEntry statusEntry; } u; };
class InputEventsQueue { public:
typedef InputEventsQueueEntry QueueEntry; protected: enum { Queue_Length = 100 };
QueueEntry Queue[Queue_Length]; UPInt StartPos; UPInt UsedEntries;
PointF LastMousePos[1];
UInt32 LastMousePosMask; }; class MouseState { protected:
mutable WeakPtr<InteractiveObject> TopmostEntity;
mutable WeakPtr<InteractiveObject> PrevTopmostEntity;
mutable WeakPtr<InteractiveObject> ActiveEntity;
mutable ArrayLH<WeakPtr<InteractiveObject> > MouseButtonDownEntities;
unsigned CurButtonsState;
unsigned PrevButtonsState;
PointF LastPosition;
unsigned mPresetCursorType; int WheelDelta; bool MouseMoved :1; }; class EventId { public: enum IdCode { Event_Invalid,
Event_Load = 0x000001,
Event_EnterFrame = 0x000002,
Event_Unload = 0x000004,
Event_MouseMove = 0x000008,
Event_MouseDown = 0x000010,
Event_MouseUp = 0x000020,
Event_KeyDown = 0x000040,
Event_KeyUp = 0x000080,
Event_Data = 0x000100,
Event_Initialize = 0x000200,
Event_Press = 0x000400,
Event_Release = 0x000800,
Event_ReleaseOutside = 0x001000,
Event_RollOver = 0x002000,
Event_RollOut = 0x004000,
Event_DragOver = 0x008000,
Event_DragOut = 0x010000,
Event_KeyPress = 0x020000,
Event_Construct = 0x040000,
Event_PressAux = 0x080000,
Event_ReleaseAux = 0x100000,
Event_ReleaseOutsideAux = 0x200000,
Event_DragOverAux = 0x400000,
Event_DragOutAux = 0x800000,
Event_AuxEventMask = 0xF80000,
Event_ButtonEventsMask = 0xFBFC00,
Event_LastCombined = Event_DragOutAux,
Event_NextAfterCombined = (Event_LastCombined << 1),
Event_LoadStart = Event_NextAfterCombined, Event_LoadError, Event_LoadProgress, Event_LoadInit, Event_SockClose, Event_SockConnect, Event_SockData,
Event_SockXML, Event_XMLLoad, Event_XMLData, Event_MouseOver, Event_MouseOut, Event_Click, Event_DoubleClick, Event_MouseWheel, Event_Added, Event_Removed,
Event_Activate, Event_Deactivate, Event_Render, Event_Resize,
Event_FrameConstructed, Event_ExitFrame, Event_TouchBegin, Event_TouchEnd, Event_TouchMove, Event_TouchTap, Event_TouchOver, Event_TouchOut,
Event_TouchRollOver, Event_TouchRollOut, Event_GestureBegin, Event_GestureEnd,
Event_GestureUpdate, Event_GestureAll,
Event_GamePadAnalogChange,
Event_AccelerometerUpdate,
Event_GeolocationUpdate, Event_Status, Event_End,
Event_COUNT = 20 + (Event_End - Event_NextAfterCombined) + 5 }; }; }}
namespace Scaleform { namespace Render { class ScreenToWorld { private: float Sx, Sy; float LastX, LastY; Matrix4F MatProj; Matrix3F MatView; Matrix3F MatWorld;
Matrix4F MatInvProj; }; }}
namespace Scaleform { namespace GFx {
class ASIntervalTimerIntf : public RefCountBase<ASIntervalTimerIntf, StatMV_ActionScript_Mem> { };
struct FocusGroupDescr {
ArrayDH<Ptr<InteractiveObject>, StatMV_Other_Mem> TabableArray;
mutable WeakPtr<InteractiveObject> LastFocused;
Ptr<CharacterHandle> ModalClip;
UInt32 LastFocusKeyCode;
RectF LastFocusedRect;
bool FocusRectShown; };
class MovieImpl : public Movie { public:
typedef Matrix2F Matrix; struct LevelInfo { };
struct ReturnValueHolder : public NewOverrideBase<StatMV_ActionScript_Mem> { }; class DragState { public:
InteractiveObject* pCharacter;
InteractiveObject* pTopmostEntity; bool LockCenter; PointF BoundLT; PointF BoundRB; PointF CenterDelta; };
struct StickyVarNode : public NewOverrideBase<StatMV_ActionScript_Mem> { }; enum FlagsType {
Flag_ViewportSet = 0x0001,
Flag_CachedLogFlag = 0x0002,
Flag_VerboseAction = 0x0004,
Flag_LogRootFilenames = 0x0008,
Flag_LogChildFilenames = 0x0010,
Flag_LogLongFilenames = 0x0020,
Flag_SuppressActionErrors = 0x0040,
Flag_NeedMouseUpdate = 0x0080,
Flag_LevelClipsChanged = 0x0100,
Flag_AdvanceCalled = 0x0200,
Flag_HasChanges = 0x0400,
Flag_NoInvisibleAdvanceFlag = 0x0800,
Flag_SetCursorTypeFuncOverloaded = 0x1000,
Flag_ContinueAnimation = 0x2000,
Flag_StageAutoOrients = 0x4000,
Flag_OnEventLoadProgressCalled = 0x8000,
Flag_DisableFocusAutoRelByClick = 0x010000,
Flag_BackgroundSetByTag = 0x020000,
Flag_MovieIsFocused = 0x040000,
Flag_OptimizedAdvanceListInvalid = 0x080000,
Flag_Paused = 0x100000,
Flag_ExitRequested = 0x200000,
Shift_DisableFocusAutoRelease = 22,
Shift_AlwaysEnableFocusArrowKeys = 24,
Shift_AlwaysEnableKeyboardPress = 26,
Shift_DisableFocusRolloverEvent = 28,
Shift_DisableFocusKeys = 30 };
LoadQueueEntry* pLoadQueueHead;
UInt32 LastLoadQueueEntryCnt;
void InvalidateOptAdvanceList() { G_SetFlag<Flag_OptimizedAdvanceListInvalid>(Flags, true); } public:
Value::ObjectInterface* pObjectInterface; MemoryHeap* pHeap;
Ptr<MovieDefImpl> pMainMovieDef;
InteractiveObject* pMainMovie;
ArrayLH<LevelInfo, StatMV_Other_Mem> MovieLevels;
List<MovieDefRootNode> RootMovieDefNodes;
Ptr<StateBagImpl> pStateBag;
Ptr<Render::TreeRoot> pRenderRoot;
MovieDisplayHandle hDisplayRoot;
Ptr<Render::TreeContainer> pTopMostRoot;
GFx::Viewport mViewport; float PixelScale;
float ViewScaleX, ViewScaleY;
float ViewOffsetX, ViewOffsetY;
ScaleModeType ViewScaleMode;
RectF VisibleFrameRect; RectF SafeRect;
Matrix ViewportMatrix;
Render::ScreenToWorld ScreenToWorld;
mutable Ptr<Log> pCachedLog;
Ptr<UserEventHandler> pUserEventHandler;
Ptr<FSCommandHandler> pFSCommandHandler;
Ptr<ExternalInterface> pExtIntfHandler;
Ptr<FontManagerStates> pFontManagerStates;
ExternalLibPtr* pXMLObjectManager; UInt64 TimeElapsed;
float TimeRemainder; float FrameTime;
unsigned ForceFrameCatchUp;
GFx::InputEventsQueue			InputEventsQueue;
Color BackgroundColor;
MouseState mMouseState[1];
unsigned MouseCursorCount; void* UserData;
KeyboardState KeyboardStates[1]; protected:
ReturnValueHolder* pRetValHolder; public:
UInt32 InstanceNameCount;
DragState CurrentDragStates[1];
ASStringHash<StickyVarNode*> StickyVariables;
ArrayLH<Ptr<InteractiveObject>, StatMV_Other_Mem> TopmostLevelCharacters;
UInt64 StartTickMs, PauseTickMs;
ArrayLH<Ptr<ASIntervalTimerIntf> ,StatMV_Other_Mem> IntervalTimers;
int LastIntervalTimerId;
Ptr<Render::TreeContainer> FocusRectContainerNode;
FocusGroupDescr FocusGroups[16];
unsigned FocusGroupsCnt;
UInt8 FocusGroupIndexes[16];
InteractiveObject* pPlayListHead;
InteractiveObject* pPlayListOptHead;
InteractiveObject* pUnloadListHead; UInt32 Flags; }; }}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances { namespace fl_events {
class Event : public Instances::fl::Object { public:
ASString Type;
SPtr<Instances::fl::Object> CurrentTarget;
SPtr<Instances::fl::Object> Target;
unsigned Phase;
bool Bubbles : 1;
bool Cancelable : 1;
bool DefaultPrevented : 1;
bool PropagationStopped : 1;
bool ImmPropagationStopped : 1;
bool WasDispatched : 1;
bool IsImmPropagationStopped() const { return ImmPropagationStopped; } };
class EventDispatcher : public Instances::fl::Object { public: struct Listener { unsigned Priority; Value mFunction;
Listener(unsigned p, const Value& v):Priority(p), mFunction(v) {} };
typedef ArrayLH<Listener> ListenersArray;
struct ListenersHash : ASStringHash<ListenersArray*> { };
struct EventDispatcherImpl : public NewOverrideBase<StatMV_ActionScript_Mem> {
ListenersHash CaptureListeners;
ListenersHash Listeners; enum {
Flag_EnterFrame = 0x1,
Flag_Activate = 0x2,
Flag_Deactivate = 0x4, Flag_Render = 0x8,
Flag_Resize				= 0x10,
Flag_FrameConstructed = 0x20,
Flag_ExitFrame = 0x40 }; UInt16 Flags;
UInt8 CaptureButtonHandlersCnt;
UInt8 ButtonHandlersCnt;
EventDispatcherImpl() : Flags(0),
CaptureButtonHandlersCnt(0), ButtonHandlersCnt(0) {} }; public:
void addEventListener(const Value& result, const ASString& type, const Value& listener, bool useCapture, SInt32 priority, bool useWeakReference);
protected:
bool DispatchSingleEvent(Instances::fl_events::Event* evtObj, bool useCapture);
public:
AS3::VM& VMRef;
AutoPtr<EventDispatcherImpl> pImpl; }; }} }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances {
namespace fl_display { class LoaderInfo; } }
namespace Instances { namespace fl_display {
class DisplayObject : public Instances::fl_events::EventDispatcher { public:
SPtr<LoaderInfo> pLoaderInfo;
Ptr<GFx::DisplayObject> pDispObj; }; }} }}}
namespace Scaleform { namespace GFx { namespace AS3 {
class MemoryContextImpl : public MemoryContext { };
class ASVM : public VM { protected:
MovieRoot* pMovieRoot; public:
MovieRoot* GetMovieRoot() const { return pMovieRoot; }
inline GFx::MovieImpl* GetMovieImpl() const; }; class EventChains { public:
typedef ArrayLH<WeakPtr<DisplayObject> > Chain; public:
void AddToChain(EventId::IdCode evtId, DisplayObject* obj); };
class MovieRoot : public ASMovieRootBase, public FlashUI,
public KeyboardState::IListener { protected:
struct MemContextPtr : public Ptr<MemoryContextImpl> { };
MemContextPtr MemContext; AutoPtr<ASVM> pAVM; public: enum ActionLevel { AL_Highest = 0, AL_High, AL_EnterFrame, AL_Frame,
AL_ControllerEvents, AL_Render, AL_Count_,
AL_Lowest = AL_Count_ - 1,
AL_Manual = AL_Count_, AL_Total };
Value ExternalIntfRetVal; protected:
unsigned NumAdvancesSinceCollection;
ASStringHash<Value>* pInvokeAliases; public:
struct ActionEntry : public NewOverrideBase<StatMV_ActionScript_Mem> { }; protected:
struct ActionQueueEntry {
ActionEntry* pActionRoot;
ActionEntry* pInsertEntry;
ActionEntry* pLastEntry; };
struct ActionQueueType {
ActionQueueEntry Entries[AL_Total]; int ModId;
ActionEntry* pFreeEntry;
unsigned FreeEntriesCount; MemoryHeap* pHeap; };
ActionQueueType ActionQueue;
EventChains mEventChains; public:
void AddToEventChain(EventId::IdCode evtId, DisplayObject* obj) {
mEventChains.AddToChain(evtId, obj); } };
GFx::MovieImpl* ASVM::GetMovieImpl() const {
return pMovieRoot->GetMovieImpl(); } }}}
namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances { namespace fl_events {
Value Scaleform_GFx_AS3_Value_ctor_Object(Object* v);
bool EventDispatcher::DispatchSingleEvent(Instances::fl_events::Event* evtObj, bool useCapture)
{
    if (!pImpl)
        return true;
    SPtr<EventDispatcher> saved(this);
    ASStringHash<ListenersArray*>& listeners = (useCapture) ? pImpl->CaptureListeners : pImpl->Listeners;
    ListenersArray** pplistenersArr = listeners.Get(evtObj->Type);
    bool rv = true;
    if (pplistenersArr)
    {
        evtObj->CurrentTarget = this;
        ListenersArray* plistenersArr  = *pplistenersArr;
        if (plistenersArr->GetSize() == 1)
        {
            const Value& func = (*plistenersArr)[0].mFunction;
            if (func.IsValidWeakRef())
            {
                Value _this;
                Value param = Scaleform_GFx_AS3_Value_ctor_Object(evtObj);
                Value result;
                GetVM().ExecuteUnsafe(
                    func.IsWeakRef() ? Value(func, StrongRefValue) : func,
                    _this, result, 1, &param);
                if (GetVM().IsException())
                {
                    GetVM().OutputAndIgnoreException();
                    rv = false;
                }
            }
        }
        else if (plistenersArr->GetSize() > 1)
        {
            UByte fixedarr[sizeof(Listener)*10];
            UByte* arr;
            if (plistenersArr->GetSize() <= 10)
            {
                arr = fixedarr;
            }
            else
            {
                arr = (UByte*)Scaleform::Memory::AllocAutoHeap(this, sizeof(Listener)*plistenersArr->GetSize());
            }
            UPInt n = plistenersArr->GetSize();
            Listener* copiedListeners = reinterpret_cast<Listener*>(arr);
            for(UPInt i = 0; i < n; ++i)
            {
                new (&copiedListeners[i]) Listener((*plistenersArr)[i]);
            }
            UPInt i = 0;
            for (; i < n; ++i)
            {
                const Value& func = copiedListeners[i].mFunction;
                if (func.IsValidWeakRef())
                {
                    Value _this;
                    Value result;
                    Value param = Scaleform_GFx_AS3_Value_ctor_Object(evtObj);
                    GetVM().ExecuteUnsafe(
                        func.IsWeakRef() ? Value(func, StrongRefValue) : func,
                        _this, result, 1, &param);
                    if (GetVM().IsException())
                    {
                        GetVM().OutputAndIgnoreException();
                        rv = false;
                    }
                    copiedListeners[i].~Listener();
                    if (evtObj->IsImmPropagationStopped() || !rv)
                        break;
                }
                else
                {
                    copiedListeners[i].~Listener();
                }
            }
            for (++i; i < n; ++i)
            {
                copiedListeners[i].~Listener();
            }
            if (arr != fixedarr)
                Scaleform::Memory::Free(arr);
        }
    }
    return rv;
}
} }}}}
